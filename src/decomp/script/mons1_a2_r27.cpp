// script / MONS1 mission section, agent 2 round 27: mons1 level script functions that do not reach a script wait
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

// BroLvl_mons1_ReleaseStringArg10 (006D2D50): (a script string by value at [esp+0x10]) released: a tail jump to 0x11D640
void BroLvl_mons1_ReleaseStringArg10(X86Context& c) {
    c.ecx = c.esp + 0x10u;  // 006D2D50 lea ecx, [esp+0x10]
    return Jump(c, 0x0011D640);  // 006D2D54 jmp 0x0011D640
}

// BroLvl_mons1_ReleaseStringArg2C (006D2D60): (a script string by value at [esp+0x2C]) released: a tail jump to 0x11D640
void BroLvl_mons1_ReleaseStringArg2C(X86Context& c) {
    c.ecx = c.esp + 0x2Cu;  // 006D2D60 lea ecx, [esp+0x2C]
    return Jump(c, 0x0011D640);  // 006D2D64 jmp 0x0011D640
}

// BroLvl_mons1_ReleaseStringArg20 (006D2DC0): (a script string by value at [esp+0x20]) released: a tail jump to 0x11D640
void BroLvl_mons1_ReleaseStringArg20(X86Context& c) {
    c.ecx = c.esp + 0x20u;  // 006D2DC0 lea ecx, [esp+0x20]
    return Jump(c, 0x0011D640);  // 006D2DC4 jmp 0x0011D640
}

// BroLvl_mons1_PlayKfzTree1Impact (006D3600): calls the script interface's GScr_PlayLoopSound ("MONS1_Event4_IMP_KFZ_TREE_1"); in an SEH frame, its script strings released
void BroLvl_mons1_PlayKfzTree1Impact(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D3600 push 0xFFFFFFFF
    Push(c, 0x35F84Cu);  // 006D3602 push 0x35F84C
    c.eax = R32(c.fs_base);  // 006D3607 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D360D push eax
    W32(c.fs_base, c.esp);  // 006D360E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D3615 push ecx
    Push(c, 0x819AF0u);  // 006D3616 push 0x819AF0
    c.ecx = c.esp + 0x4u;  // 006D361B lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x006D3624);  // 006D361F call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006D3624 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x988u);  // 006D3629 mov eax, [eax+0x988]
    Push(c, 0x0u);  // 006D362F push 0x00
    Push(c, 0x1u);  // 006D3631 push 0x01
    Push(c, 0x25635B90u);  // 006D3633 push 0x25635B90
    c.ecx = c.esp + 0xCu;  // 006D3638 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006D363C push ecx
    Push(c, c.eax);  // 006D363D push eax
    W32(c.esp + 0x20u, 0x0u);  // 006D363E mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9221E4u), 0x006D364C);  // 006D3646 call [0x009221E4]
    c.edx = R32(0x921FDCu);  // 006D364C mov edx, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 006D3652 add esp, 0x14
    c.ecx = c.esp;  // 006D3655 lea ecx, [esp]
    W32(c.edx + 0xA20u, c.eax);  // 006D3658 mov [edx+0xA20], eax
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006D365E mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D366B);  // 006D3666 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006D366B mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006D366F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D3676 add esp, 0x10
    return Ret(c);  // 006D3679 ret
}

// BroLvl_mons1_PlayKfz222FenceImpact (006D3680): calls the script interface's GScr_PlayLoopSound ("MONS1_Event3_Imp_kfz222_fence"); in an SEH frame, its script strings released
void BroLvl_mons1_PlayKfz222FenceImpact(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D3680 push 0xFFFFFFFF
    Push(c, 0x35F85Eu);  // 006D3682 push 0x35F85E
    c.eax = R32(c.fs_base);  // 006D3687 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D368D push eax
    W32(c.fs_base, c.esp);  // 006D368E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D3695 push ecx
    Push(c, 0x819B0Cu);  // 006D3696 push 0x819B0C
    c.ecx = c.esp + 0x4u;  // 006D369B lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x006D36A4);  // 006D369F call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006D36A4 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9A0u);  // 006D36A9 mov eax, [eax+0x9A0]
    Push(c, 0x0u);  // 006D36AF push 0x00
    Push(c, 0x1u);  // 006D36B1 push 0x01
    Push(c, 0x25635B90u);  // 006D36B3 push 0x25635B90
    c.ecx = c.esp + 0xCu;  // 006D36B8 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006D36BC push ecx
    Push(c, c.eax);  // 006D36BD push eax
    W32(c.esp + 0x20u, 0x0u);  // 006D36BE mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9221E4u), 0x006D36CC);  // 006D36C6 call [0x009221E4]
    c.edx = R32(0x921FDCu);  // 006D36CC mov edx, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 006D36D2 add esp, 0x14
    c.ecx = c.esp;  // 006D36D5 lea ecx, [esp]
    W32(c.edx + 0x924u, c.eax);  // 006D36D8 mov [edx+0x924], eax
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006D36DE mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D36EB);  // 006D36E6 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006D36EB mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006D36EF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D36F6 add esp, 0x10
    return Ret(c);  // 006D36F9 ret
}

// BroLvl_mons1_PlayKfzTree2Impact (006D3700): calls the script interface's GScr_PlayLoopSound ("MONS1_Event4_IMP_KFZ_TREE_2"), the script interface's GScr_PlayLoopSound ("MONS1_Event3_Imp_kfz222_fence"); in an SEH frame, its script strings released
void BroLvl_mons1_PlayKfzTree2Impact(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D3700 push 0xFFFFFFFF
    Push(c, 0x35F878u);  // 006D3702 push 0x35F878
    c.eax = R32(c.fs_base);  // 006D3707 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D370D push eax
    W32(c.fs_base, c.esp);  // 006D370E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006D3715 sub esp, 0x08
    Push(c, 0x819B2Cu);  // 006D3718 push 0x819B2C
    c.ecx = c.esp + 0x4u;  // 006D371D lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x006D3726);  // 006D3721 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006D3726 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA74u);  // 006D372B mov eax, [eax+0xA74]
    Push(c, 0x0u);  // 006D3731 push 0x00
    Push(c, 0x1u);  // 006D3733 push 0x01
    Push(c, 0x25635B90u);  // 006D3735 push 0x25635B90
    c.ecx = c.esp + 0xCu;  // 006D373A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006D373E push ecx
    Push(c, c.eax);  // 006D373F push eax
    W32(c.esp + 0x24u, 0x0u);  // 006D3740 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221E4u), 0x006D374E);  // 006D3748 call [0x009221E4]
    c.edx = R32(0x921FDCu);  // 006D374E mov edx, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 006D3754 add esp, 0x14
    c.ecx = c.esp;  // 006D3757 lea ecx, [esp]
    W32(c.edx + 0x888u, c.eax);  // 006D375A mov [edx+0x888], eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006D3760 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D376D);  // 006D3768 call 0x0011D640
    Push(c, 0x819B0Cu);  // 006D376D push 0x819B0C
    c.ecx = c.esp + 0x8u;  // 006D3772 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006D377B);  // 006D3776 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006D377B mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA74u);  // 006D3780 mov eax, [eax+0xA74]
    Push(c, 0x0u);  // 006D3786 push 0x00
    Push(c, 0x1u);  // 006D3788 push 0x01
    Push(c, 0x25635B90u);  // 006D378A push 0x25635B90
    c.ecx = c.esp + 0x10u;  // 006D378F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006D3793 push ecx
    Push(c, c.eax);  // 006D3794 push eax
    W32(c.esp + 0x24u, 0x1u);  // 006D3795 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9221E4u), 0x006D37A3);  // 006D379D call [0x009221E4]
    c.edx = R32(0x921FDCu);  // 006D37A3 mov edx, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 006D37A9 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 006D37AC lea ecx, [esp+0x04]
    W32(c.edx + 0x854u, c.eax);  // 006D37B0 mov [edx+0x854], eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006D37B6 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D37C3);  // 006D37BE call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 006D37C3 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 006D37C7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 006D37CE add esp, 0x14
    return Ret(c);  // 006D37D1 ret
}

// BroLvl_mons1_PlayKfzTree3Impact (006D37E0): calls the script interface's GScr_PlayLoopSound ("MONS1_Event4_IMP_KFZ_TREE_3"); in an SEH frame, its script strings released
void BroLvl_mons1_PlayKfzTree3Impact(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D37E0 push 0xFFFFFFFF
    Push(c, 0x35F88Au);  // 006D37E2 push 0x35F88A
    c.eax = R32(c.fs_base);  // 006D37E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D37ED push eax
    W32(c.fs_base, c.esp);  // 006D37EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D37F5 push ecx
    Push(c, 0x819B48u);  // 006D37F6 push 0x819B48
    c.ecx = c.esp + 0x4u;  // 006D37FB lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x006D3804);  // 006D37FF call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006D3804 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x8B0u);  // 006D3809 mov eax, [eax+0x8B0]
    Push(c, 0x0u);  // 006D380F push 0x00
    Push(c, 0x1u);  // 006D3811 push 0x01
    Push(c, 0x25635B90u);  // 006D3813 push 0x25635B90
    c.ecx = c.esp + 0xCu;  // 006D3818 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006D381C push ecx
    Push(c, c.eax);  // 006D381D push eax
    W32(c.esp + 0x20u, 0x0u);  // 006D381E mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9221E4u), 0x006D382C);  // 006D3826 call [0x009221E4]
    c.edx = R32(0x921FDCu);  // 006D382C mov edx, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 006D3832 add esp, 0x14
    c.ecx = c.esp;  // 006D3835 lea ecx, [esp]
    W32(c.edx + 0xA70u, c.eax);  // 006D3838 mov [edx+0xA70], eax
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006D383E mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D384B);  // 006D3846 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006D384B mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006D384F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D3856 add esp, 0x10
    return Ret(c);  // 006D3859 ret
}

// BroLvl_mons1_ClearJeep1FakeFlag400 (006D4270): calls the script interface's GScr_GetEntArray ("jeep1_fake"), the script interface's GScr_GetEntArray ("jeep2_fake"), the script interface's GScr_GetEntArray ("jeep3_fake"), the script interface's Ent_ClearFlag400 (3 times), the script interface's GScr_GetEntArray ("jeep_clip"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, the script interface's GScr_GetEntArray ("jeep1_fake_fx"), the script interface's GScr_GetEntArray ("jeep2_fake_fx"), the script interface's GScr_GetEntArray ("jeep3_fake_fx"), the script interface's GScr_PlaySound ("fire_fuel_plume_md_a"), the script interface's GScr_PlaySound ("smk_mist_plume_md_grey_a"), the script interface's GScr_PlaySound ("smk_thick_plume_medium_black_a"); in an SEH frame, its script strings released
void BroLvl_mons1_ClearJeep1FakeFlag400(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D4270 push 0xFFFFFFFF
    Push(c, 0x35F98Eu);  // 006D4272 push 0x35F98E
    c.eax = R32(c.fs_base);  // 006D4277 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D427D push eax
    W32(c.fs_base, c.esp);  // 006D427E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 006D4285 sub esp, 0x2C
    Push(c, c.ebx);  // 006D4288 push ebx
    Push(c, c.ebp);  // 006D4289 push ebp
    Push(c, c.esi);  // 006D428A push esi
    Push(c, c.edi);  // 006D428B push edi
    Push(c, 0x819C90u);  // 006D428C push 0x819C90
    c.ecx = c.esp + 0x14u;  // 006D4291 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D429A);  // 006D4295 call 0x0011EB50
    Push(c, 0x0u);  // 006D429A push 0x00
    Push(c, 0x0u);  // 006D429C push 0x00
    Push(c, 0x0u);  // 006D429E push 0x00
    c.eax = c.esp + 0x1Cu;  // 006D42A0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006D42A4 push 0xD786B4C
    Push(c, c.eax);  // 006D42A9 push eax
    W32(c.esp + 0x58u, 0x0u);  // 006D42AA mov dword ptr [esp+0x58], 0x00
    CallAt(c, R32(0x9221C4u), 0x006D42B8);  // 006D42B2 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006D42B8 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006D42BB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006D42BE lea ecx, [esp+0x10]
    c.edi = c.eax;  // 006D42C2 mov edi, eax
    W32(c.esp + 0x44u, c.esi);  // 006D42C4 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x006D42CD);  // 006D42C8 call 0x0011D640
    Push(c, 0x819C84u);  // 006D42CD push 0x819C84
    c.ecx = c.esp + 0x14u;  // 006D42D2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D42DB);  // 006D42D6 call 0x0011EB50
    Push(c, 0x0u);  // 006D42DB push 0x00
    Push(c, 0x0u);  // 006D42DD push 0x00
    Push(c, 0x0u);  // 006D42DF push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006D42E1 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006D42E5 push 0xD786B4C
    Push(c, c.ecx);  // 006D42EA push ecx
    W32(c.esp + 0x58u, 0x1u);  // 006D42EB mov dword ptr [esp+0x58], 0x01
    CallAt(c, R32(0x9221C4u), 0x006D42F9);  // 006D42F3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D42F9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006D42FC lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006D4300 mov ebx, eax
    W32(c.esp + 0x44u, c.esi);  // 006D4302 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x006D430B);  // 006D4306 call 0x0011D640
    Push(c, 0x819C78u);  // 006D430B push 0x819C78
    c.ecx = c.esp + 0x14u;  // 006D4310 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D4319);  // 006D4314 call 0x0011EB50
    Push(c, 0x0u);  // 006D4319 push 0x00
    Push(c, 0x0u);  // 006D431B push 0x00
    Push(c, 0x0u);  // 006D431D push 0x00
    c.edx = c.esp + 0x1Cu;  // 006D431F lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006D4323 push 0xD786B4C
    Push(c, c.edx);  // 006D4328 push edx
    W32(c.esp + 0x58u, 0x2u);  // 006D4329 mov dword ptr [esp+0x58], 0x02
    CallAt(c, R32(0x9221C4u), 0x006D4337);  // 006D4331 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D4337 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006D433A lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 006D433E mov ebp, eax
    W32(c.esp + 0x44u, c.esi);  // 006D4340 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x006D4349);  // 006D4344 call 0x0011D640
    Push(c, c.edi);  // 006D4349 push edi
    CallAt(c, R32(0x922564u), 0x006D4350);  // 006D434A call [0x00922564]
    Push(c, c.ebx);  // 006D4350 push ebx
    CallAt(c, R32(0x922564u), 0x006D4357);  // 006D4351 call [0x00922564]
    Push(c, c.ebp);  // 006D4357 push ebp
    CallAt(c, R32(0x922564u), 0x006D435E);  // 006D4358 call [0x00922564]
    c.esp = c.esp + 0xCu;  // 006D435E add esp, 0x0C
    Push(c, 0x819C6Cu);  // 006D4361 push 0x819C6C
    c.ecx = c.esp + 0x14u;  // 006D4366 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D436F);  // 006D436A call 0x0011EB50
    Push(c, 0x0u);  // 006D436F push 0x00
    Push(c, 0x0u);  // 006D4371 push 0x00
    Push(c, 0x0u);  // 006D4373 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006D4375 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006D4379 push 0xD786B4C
    Push(c, c.eax);  // 006D437E push eax
    W32(c.esp + 0x58u, 0x3u);  // 006D437F mov dword ptr [esp+0x58], 0x03
    CallAt(c, R32(0x9221C4u), 0x006D438D);  // 006D4387 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D438D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006D4390 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 006D4394 mov edi, eax
    W32(c.esp + 0x44u, c.esi);  // 006D4396 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x006D439F);  // 006D439A call 0x0011D640
    Push(c, c.edi);  // 006D439F push edi
    c.ecx = c.esp + 0x34u;  // 006D43A0 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006D43A4 push ecx
    CallAt(c, R32(0x922B20u), 0x006D43AB);  // 006D43A5 call [0x00922B20]
    c.edx = R32(c.eax);  // 006D43AB mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006D43AD mov ecx, [eax+0x04]
    Push(c, 0x0u);  // 006D43B0 push 0x00
    W32(c.esp + 0x24u, c.edx);  // 006D43B2 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 006D43B6 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 006D43B9 movss xmm2, dword ptr [esp+0x24]
    Push(c, 0x0u);  // 006D43BF push 0x00
    Push(c, 0x3E4CCCCDu);  // 006D43C1 push 0x3E4CCCCD
    c.eax = c.esp + 0x38u;  // 006D43C6 lea eax, [esp+0x38]
    W32(c.esp + 0x34u, c.edx);  // 006D43CA mov [esp+0x34], edx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 006D43CE movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 006D43D4 addss xmm0, [0x0083EB9C]
    Push(c, c.eax);  // 006D43DC push eax
    W32(c.esp + 0x34u, c.ecx);  // 006D43DD mov [esp+0x34], ecx
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 006D43E1 movss xmm1, dword ptr [esp+0x34]
    Push(c, c.edi);  // 006D43E7 push edi
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 006D43E8 movss [esp+0x40], xmm2
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 006D43EE movss [esp+0x44], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006D43F4 movss [esp+0x48], xmm0
    CallAt(c, R32(0x922794u), 0x006D4400);  // 006D43FA call [0x00922794]
    c.esp = c.esp + 0x1Cu;  // 006D4400 add esp, 0x1C
    Push(c, 0x819C5Cu);  // 006D4403 push 0x819C5C
    c.ecx = c.esp + 0x14u;  // 006D4408 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D4411);  // 006D440C call 0x0011EB50
    Push(c, 0x0u);  // 006D4411 push 0x00
    Push(c, 0x0u);  // 006D4413 push 0x00
    Push(c, 0x0u);  // 006D4415 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006D4417 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006D441B push 0xD786B4C
    Push(c, c.ecx);  // 006D4420 push ecx
    W32(c.esp + 0x58u, 0x4u);  // 006D4421 mov dword ptr [esp+0x58], 0x04
    CallAt(c, R32(0x9221C4u), 0x006D442F);  // 006D4429 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D442F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006D4432 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 006D4436 mov edi, eax
    W32(c.esp + 0x44u, c.esi);  // 006D4438 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x006D4441);  // 006D443C call 0x0011D640
    Push(c, 0x819C4Cu);  // 006D4441 push 0x819C4C
    c.ecx = c.esp + 0x14u;  // 006D4446 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D444F);  // 006D444A call 0x0011EB50
    Push(c, 0x0u);  // 006D444F push 0x00
    Push(c, 0x0u);  // 006D4451 push 0x00
    Push(c, 0x0u);  // 006D4453 push 0x00
    c.edx = c.esp + 0x1Cu;  // 006D4455 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006D4459 push 0xD786B4C
    Push(c, c.edx);  // 006D445E push edx
    W32(c.esp + 0x58u, 0x5u);  // 006D445F mov dword ptr [esp+0x58], 0x05
    CallAt(c, R32(0x9221C4u), 0x006D446D);  // 006D4467 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D446D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006D4470 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006D4474 mov ebx, eax
    W32(c.esp + 0x44u, c.esi);  // 006D4476 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x006D447F);  // 006D447A call 0x0011D640
    Push(c, 0x819C3Cu);  // 006D447F push 0x819C3C
    c.ecx = c.esp + 0x14u;  // 006D4484 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D448D);  // 006D4488 call 0x0011EB50
    Push(c, 0x0u);  // 006D448D push 0x00
    Push(c, 0x0u);  // 006D448F push 0x00
    Push(c, 0x0u);  // 006D4491 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006D4493 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006D4497 push 0xD786B4C
    Push(c, c.eax);  // 006D449C push eax
    W32(c.esp + 0x58u, 0x6u);  // 006D449D mov dword ptr [esp+0x58], 0x06
    CallAt(c, R32(0x9221C4u), 0x006D44AB);  // 006D44A5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D44AB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006D44AE lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 006D44B2 mov ebp, eax
    W32(c.esp + 0x44u, c.esi);  // 006D44B4 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x006D44BD);  // 006D44B8 call 0x0011D640
    Push(c, 0x819C24u);  // 006D44BD push 0x819C24
    c.ecx = c.esp + 0x14u;  // 006D44C2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D44CB);  // 006D44C6 call 0x0011EB50
    W32(c.esp + 0x44u, 0x7u);  // 006D44CB mov dword ptr [esp+0x44], 0x07
    Push(c, 0x0u);  // 006D44D3 push 0x00
    Push(c, 0x0u);  // 006D44D5 push 0x00
    Push(c, 0x0u);  // 006D44D7 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006D44D9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006D44DD push ecx
    Push(c, c.edi);  // 006D44DE push edi
    CallAt(c, R32(0x9221DCu), 0x006D44E5);  // 006D44DF call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006D44E5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006D44E8 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.esi);  // 006D44EC mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x006D44F5);  // 006D44F0 call 0x0011D640
    Push(c, 0x819C08u);  // 006D44F5 push 0x819C08
    c.ecx = c.esp + 0x14u;  // 006D44FA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D4503);  // 006D44FE call 0x0011EB50
    Push(c, 0x0u);  // 006D4503 push 0x00
    Push(c, 0x0u);  // 006D4505 push 0x00
    Push(c, 0x0u);  // 006D4507 push 0x00
    c.edx = c.esp + 0x1Cu;  // 006D4509 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006D450D push edx
    Push(c, c.ebx);  // 006D450E push ebx
    W32(c.esp + 0x58u, 0x8u);  // 006D450F mov dword ptr [esp+0x58], 0x08
    CallAt(c, R32(0x9221DCu), 0x006D451D);  // 006D4517 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006D451D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006D4520 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.esi);  // 006D4524 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x006D452D);  // 006D4528 call 0x0011D640
    Push(c, 0x7FFDD0u);  // 006D452D push 0x7FFDD0
    c.ecx = c.esp + 0x18u;  // 006D4532 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006D453B);  // 006D4536 call 0x0011EB50
    Push(c, 0x0u);  // 006D453B push 0x00
    Push(c, 0x0u);  // 006D453D push 0x00
    Push(c, 0x0u);  // 006D453F push 0x00
    c.eax = c.esp + 0x20u;  // 006D4541 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006D4545 push eax
    Push(c, c.ebp);  // 006D4546 push ebp
    W32(c.esp + 0x58u, 0x9u);  // 006D4547 mov dword ptr [esp+0x58], 0x09
    CallAt(c, R32(0x9221DCu), 0x006D4555);  // 006D454F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006D4555 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006D4558 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.esi);  // 006D455C mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x006D4565);  // 006D4560 call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 006D4565 mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 006D4569 pop edi
    c.esi = Pop(c);  // 006D456A pop esi
    c.ebp = Pop(c);  // 006D456B pop ebp
    c.ebx = Pop(c);  // 006D456C pop ebx
    W32(c.fs_base, c.ecx);  // 006D456D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x38u;  // 006D4574 add esp, 0x38
    return Ret(c);  // 006D4577 ret
}

// BroLvl_mons1_MoveBarnDoorLeft (006D5600): calls the script interface's GScr_GetEntArray ("event11_barnDoor_left"), the script interface's GScr_GetEntArray ("event11_barnDoor_right"), the script interface's GScr_MoveTo (2 times), the script interface's ScrEnt_SetAngles (2 times); in an SEH frame, its script strings released
void BroLvl_mons1_MoveBarnDoorLeft(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D5600 push 0xFFFFFFFF
    Push(c, 0x35FAA5u);  // 006D5602 push 0x35FAA5
    c.eax = R32(c.fs_base);  // 006D5607 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D560D push eax
    W32(c.fs_base, c.esp);  // 006D560E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006D5615 sub esp, 0x08
    Push(c, c.esi);  // 006D5618 push esi
    Push(c, c.edi);  // 006D5619 push edi
    Push(c, 0x819EC8u);  // 006D561A push 0x819EC8
    c.ecx = c.esp + 0xCu;  // 006D561F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006D5628);  // 006D5623 call 0x0011EB50
    Push(c, 0x0u);  // 006D5628 push 0x00
    Push(c, 0x0u);  // 006D562A push 0x00
    Push(c, 0x0u);  // 006D562C push 0x00
    c.eax = c.esp + 0x14u;  // 006D562E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 006D5632 push 0xD786B4C
    Push(c, c.eax);  // 006D5637 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 006D5638 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x006D5646);  // 006D5640 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D5646 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006D5649 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 006D564D mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006D564F mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D565C);  // 006D5657 call 0x0011D640
    Push(c, 0x819EB0u);  // 006D565C push 0x819EB0
    c.ecx = c.esp + 0x10u;  // 006D5661 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006D566A);  // 006D5665 call 0x0011EB50
    Push(c, 0x0u);  // 006D566A push 0x00
    Push(c, 0x0u);  // 006D566C push 0x00
    Push(c, 0x0u);  // 006D566E push 0x00
    c.ecx = c.esp + 0x18u;  // 006D5670 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006D5674 push 0xD786B4C
    Push(c, c.ecx);  // 006D5679 push ecx
    W32(c.esp + 0x2Cu, 0x1u);  // 006D567A mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x006D5688);  // 006D5682 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D5688 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006D568B lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 006D568F mov edi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006D5691 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D569E);  // 006D5699 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006D569E mov edx, [0x00921FDC]
    Push(c, 0x0u);  // 006D56A4 push 0x00
    Push(c, 0x0u);  // 006D56A6 push 0x00
    Push(c, 0x3E800000u);  // 006D56A8 push 0x3E800000
    c.edx = c.edx + 0xA04u;  // 006D56AD add edx, 0xA04
    Push(c, c.edx);  // 006D56B3 push edx
    Push(c, c.esi);  // 006D56B4 push esi
    CallAt(c, R32(0x922794u), 0x006D56BB);  // 006D56B5 call [0x00922794]
    c.eax = R32(0x921FDCu);  // 006D56BB mov eax, [0x00921FDC]
    Push(c, 0x0u);  // 006D56C0 push 0x00
    Push(c, 0x0u);  // 006D56C2 push 0x00
    Push(c, 0x3E800000u);  // 006D56C4 push 0x3E800000
    c.eax = c.eax + 0x890u;  // 006D56C9 add eax, 0x890
    Push(c, c.eax);  // 006D56CE push eax
    Push(c, c.edi);  // 006D56CF push edi
    CallAt(c, R32(0x922794u), 0x006D56D6);  // 006D56D0 call [0x00922794]
    c.ecx = R32(0x921FDCu);  // 006D56D6 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x9D8u;  // 006D56DC add ecx, 0x9D8
    c.eax = R32(c.ecx);  // 006D56E2 mov eax, [ecx]
    c.esp = c.esp + 0x1Cu;  // 006D56E4 add esp, 0x1C
    c.edx = c.esp;  // 006D56E7 mov edx, esp
    W32(c.edx, c.eax);  // 006D56E9 mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 006D56EB mov eax, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 006D56EE mov ecx, [ecx+0x08]
    W32(c.edx + 0x4u, c.eax);  // 006D56F1 mov [edx+0x04], eax
    Push(c, c.esi);  // 006D56F4 push esi
    W32(c.edx + 0x8u, c.ecx);  // 006D56F5 mov [edx+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x006D56FE);  // 006D56F8 call [0x00922BA4]
    c.edx = R32(0x921FDCu);  // 006D56FE mov edx, [0x00921FDC]
    c.edx = c.edx + 0xAA4u;  // 006D5704 add edx, 0xAA4
    c.ecx = R32(c.edx);  // 006D570A mov ecx, [edx]
    c.esp = c.esp + 0x4u;  // 006D570C add esp, 0x04
    c.eax = c.esp;  // 006D570F mov eax, esp
    W32(c.eax, c.ecx);  // 006D5711 mov [eax], ecx
    c.ecx = R32(c.edx + 0x4u);  // 006D5713 mov ecx, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 006D5716 mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.ecx);  // 006D5719 mov [eax+0x04], ecx
    Push(c, c.edi);  // 006D571C push edi
    W32(c.eax + 0x8u, c.edx);  // 006D571D mov [eax+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x006D5726);  // 006D5720 call [0x00922BA4]
    c.ecx = R32(c.esp + 0x20u);  // 006D5726 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 006D572A add esp, 0x10
    c.edi = Pop(c);  // 006D572D pop edi
    W32(c.fs_base, c.ecx);  // 006D572E mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D5735 pop esi
    c.esp = c.esp + 0x14u;  // 006D5736 add esp, 0x14
    return Ret(c);  // 006D5739 ret
}

// BroLvl_mons1_CheckpointRailWeapons (006D6840): calls ScrCall_GScr_GetCvar ("checkpoint"), the script interface's GScr_PlayerTakeAllWeapons ("chk_rail"), the script interface's GScr_PlayerGiveWeapon ("m1garand"), the script interface's GScr_PlayerGiveWeapon ("thompson"), the script interface's GScr_PlayerGiveWeapon ("fraggrenade"), the script interface's GScr_PlayerSwitchToWeapon ("thompson"); sets the level object's byte +0x0B; in an SEH frame, its script strings released
void BroLvl_mons1_CheckpointRailWeapons(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006D6840 push 0xFFFFFFFF
    Push(c, 0x35FC46u);  // 006D6842 push 0x35FC46
    c.eax = R32(c.fs_base);  // 006D6847 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D684D push eax
    W32(c.fs_base, c.esp);  // 006D684E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006D6855 sub esp, 0x0C
    Push(c, c.ebx);  // 006D6858 push ebx
    c.ebx = 0u;  // 006D6859 xor ebx, ebx
    W32(c.esp + 0xCu, c.ebx);  // 006D685B mov [esp+0x0C], ebx
    c.eax = R32(0x921FDCu);  // 006D685F mov eax, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x848u)));  // 006D6864 mov al, byte ptr [eax+0x848]
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 006D686C push esi
    if (ua != 0) {  // 006D686D jz 0x006D689D
        c.ecx = c.esp + 0xCu;  // 006D686F lea ecx, [esp+0x0C]
        Push(c, 0x8353B8u);  // 006D6873 push 0x8353B8
        Push(c, c.ecx);  // 006D6878 push ecx
        CallAt(c, 0x0011A6B0, 0x006D687E);  // 006D6879 call 0x0011A6B0
        W32(c.esp + 0x24u, c.ebx);  // 006D687E mov [esp+0x24], ebx
        Push(c, 0x81A080u);  // 006D6882 push 0x81A080
        c.ebx = 0x1u;  // 006D6887 mov ebx, 0x01
        Push(c, c.eax);  // 006D688C push eax
        W32(c.esp + 0x20u, c.ebx);  // 006D688D mov [esp+0x20], ebx
        CallAt(c, 0x0011D7C0, 0x006D6896);  // 006D6891 call 0x0011D7C0
        c.esp = c.esp + 0x10u;  // 006D6896 add esp, 0x10
        if ((c.eax & 0xFF) != 0) goto loc_006D68B2;  // 006D689B jnz 0x006D68B2
    }
    c.edx = R32(0x921FDCu);  // 006D689D mov edx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x848u)));  // 006D68A3 mov al, byte ptr [edx+0x848]
    ua = (c.eax & 0xFF);
    W8(c.esp + 0xBu, uint8_t(0x0u));  // 006D68AB mov byte ptr [esp+0x0B], 0x00
    if (ua != 0) goto loc_006D68B7;  // 006D68B0 jnz 0x006D68B7
loc_006D68B2:
    W8(c.esp + 0xBu, uint8_t(0x1u));  // 006D68B2 mov byte ptr [esp+0x0B], 0x01
loc_006D68B7:
    c.esi = c.esi | 0xFFFFFFFFu;  // 006D68B7 or esi, 0xFFFFFFFF
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x1Cu, c.esi);  // 006D68BD mov [esp+0x1C], esi
    if ((ua & ub) != 0) {  // 006D68C1 jz 0x006D68CC
        c.ecx = c.esp + 0xCu;  // 006D68C3 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011D640, 0x006D68CC);  // 006D68C7 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xBu)));  // 006D68CC mov al, byte ptr [esp+0x0B]
    if ((c.eax & 0xFF) != 0) {  // 006D68D2 jz 0x006D69C6
        c.eax = R32(0x921FFCu);  // 006D68D8 mov eax, [0x00921FFC]
        Push(c, c.eax);  // 006D68DD push eax
        CallAt(c, R32(0x9227D0u), 0x006D68E4);  // 006D68DE call [0x009227D0]
        c.esp = c.esp + 0x4u;  // 006D68E4 add esp, 0x04
        Push(c, 0x7F88C0u);  // 006D68E7 push 0x7F88C0
        c.ecx = c.esp + 0x10u;  // 006D68EC lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x006D68F5);  // 006D68F0 call 0x0011EB50
        c.edx = R32(0x921FFCu);  // 006D68F5 mov edx, [0x00921FFC]
        c.ecx = c.esp + 0xCu;  // 006D68FB lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 006D68FF push ecx
        Push(c, c.edx);  // 006D6900 push edx
        W32(c.esp + 0x24u, 0x1u);  // 006D6901 mov dword ptr [esp+0x24], 0x01
        CallAt(c, R32(0x9227C4u), 0x006D690F);  // 006D6909 call [0x009227C4]
        c.esp = c.esp + 0x8u;  // 006D690F add esp, 0x08
        c.ecx = c.esp + 0xCu;  // 006D6912 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 006D6916 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x006D691F);  // 006D691A call 0x0011D640
        Push(c, 0x7F88CCu);  // 006D691F push 0x7F88CC
        c.ecx = c.esp + 0x10u;  // 006D6924 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x006D692D);  // 006D6928 call 0x0011EB50
        c.ecx = R32(0x921FFCu);  // 006D692D mov ecx, [0x00921FFC]
        c.eax = c.esp + 0xCu;  // 006D6933 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 006D6937 push eax
        Push(c, c.ecx);  // 006D6938 push ecx
        W32(c.esp + 0x24u, 0x2u);  // 006D6939 mov dword ptr [esp+0x24], 0x02
        CallAt(c, R32(0x9227C4u), 0x006D6947);  // 006D6941 call [0x009227C4]
        c.esp = c.esp + 0x8u;  // 006D6947 add esp, 0x08
        c.ecx = c.esp + 0xCu;  // 006D694A lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 006D694E mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x006D6957);  // 006D6952 call 0x0011D640
        Push(c, 0x839978u);  // 006D6957 push 0x839978
        c.ecx = c.esp + 0x10u;  // 006D695C lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x006D6965);  // 006D6960 call 0x0011EB50
        c.eax = R32(0x921FFCu);  // 006D6965 mov eax, [0x00921FFC]
        c.edx = c.esp + 0xCu;  // 006D696A lea edx, [esp+0x0C]
        Push(c, c.edx);  // 006D696E push edx
        Push(c, c.eax);  // 006D696F push eax
        W32(c.esp + 0x24u, 0x3u);  // 006D6970 mov dword ptr [esp+0x24], 0x03
        CallAt(c, R32(0x9227C4u), 0x006D697E);  // 006D6978 call [0x009227C4]
        c.esp = c.esp + 0x8u;  // 006D697E add esp, 0x08
        c.ecx = c.esp + 0xCu;  // 006D6981 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 006D6985 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x006D698E);  // 006D6989 call 0x0011D640
        Push(c, 0x7F88CCu);  // 006D698E push 0x7F88CC
        c.ecx = c.esp + 0x14u;  // 006D6993 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x006D699C);  // 006D6997 call 0x0011EB50
        c.edx = R32(0x921FFCu);  // 006D699C mov edx, [0x00921FFC]
        c.ecx = c.esp + 0x10u;  // 006D69A2 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 006D69A6 push ecx
        Push(c, c.edx);  // 006D69A7 push edx
        W32(c.esp + 0x24u, 0x4u);  // 006D69A8 mov dword ptr [esp+0x24], 0x04
        CallAt(c, R32(0x9227E0u), 0x006D69B6);  // 006D69B0 call [0x009227E0]
        c.esp = c.esp + 0x8u;  // 006D69B6 add esp, 0x08
        c.ecx = c.esp + 0x10u;  // 006D69B9 lea ecx, [esp+0x10]
        W32(c.esp + 0x1Cu, c.esi);  // 006D69BD mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x006D69C6);  // 006D69C1 call 0x0011D640
    }
    c.ecx = R32(c.esp + 0x14u);  // 006D69C6 mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 006D69CA pop esi
    c.ebx = Pop(c);  // 006D69CB pop ebx
    W32(c.fs_base, c.ecx);  // 006D69CC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 006D69D3 add esp, 0x18
    return Ret(c);  // 006D69D6 ret
}

// LevelScript_mons1_AnimHandle_GetSet (006D9CD0): calls BroScr_AnimHandle_GetSet, a tail jump to LevelScript_mons1_AnimHandles_generic_human, a tail jump to LevelScript_mons1_AnimHandles_mons1_drones, a tail jump to BroLvl_mons1_StaticByKey, a tail jump to LevelScript_mons1_AnimHandles_mons1_flak88, a tail jump to LevelScript_mons1_AnimHandles_mons1_jeep_passenger_dummies, a tail jump to LevelScript_mons1_AnimHandles_mons1_millers, a tail jump to LevelScript_mons1_AnimHandles_drone_ai, a tail jump to LevelScript_mons1_AnimHandles_gmctruck, a tail jump to LevelScript_mons1_AnimHandles_sdkfz222, a tail jump to LevelScript_mons1_AnimHandles_mons1_jeep_gunner_dummies, a tail jump to LevelScript_mons1_AnimHandles_mons1_vehicle, a tail jump to LevelScript_mons1_AnimHandles_mons1_jeep_drivergunner_dummies, a tail jump to LevelScript_mons1_AnimHandles_mons1_worldanims, a tail jump to LevelScript_mons1_AnimHandles_willyjeep, a tail jump to LevelScript_mons1_AnimHandles_mons1_kubel_dummies
void LevelScript_mons1_AnimHandle_GetSet(X86Context& c) {
    Push(c, c.ebx);  // 006D9CD0 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 006D9CD1 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 006D9CD5 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 006D9CD6 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 006D9CDA push esi
    c.esi = R32(c.esp + 0x1Cu);  // 006D9CDB mov esi, [esp+0x1C]
    Push(c, c.edi);  // 006D9CDF push edi
    c.edi = R32(c.esp + 0x1Cu);  // 006D9CE0 mov edi, [esp+0x1C]
    Push(c, c.esi);  // 006D9CE4 push esi
    Push(c, c.edi);  // 006D9CE5 push edi
    Push(c, c.ebx);  // 006D9CE6 push ebx
    Push(c, c.ebp);  // 006D9CE7 push ebp
    CallAt(c, 0x00124AB0, 0x006D9CED);  // 006D9CE8 call 0x00124AB0
    c.esp = c.esp + 0x10u;  // 006D9CED add esp, 0x10
    if (c.eax != 0) {  // 006D9CF2 jz 0x006D9CFE
        c.edi = Pop(c);  // 006D9CF4 pop edi
        c.esi = Pop(c);  // 006D9CF5 pop esi
        c.ebp = Pop(c);  // 006D9CF6 pop ebp
        c.eax = 0x1u;  // 006D9CF7 mov eax, 0x01
        c.ebx = Pop(c);  // 006D9CFC pop ebx
        return Ret(c);  // 006D9CFD ret
    }
    if (c.ebp <= 0x8178DB28u) {  // 006D9D04 jnbe 0x006D9DCA
        if (c.ebp != 0x8178DB28u) {  // 006D9D0A jz 0x006D9DBB
            if (c.ebp <= 0x3DC099A7u) {  // 006D9D16 jnbe 0x006D9D72
                if (c.ebp != 0x3DC099A7u) {  // 006D9D18 jz 0x006D9D63
                    if (c.ebp != 0x19760728u) {  // 006D9D20 jz 0x006D9D54
                        if (c.ebp != 0x3827864Cu) {  // 006D9D28 jz 0x006D9D45
                            if (c.ebp != 0x3B8FE918u) goto loc_006D9E40;  // 006D9D30 jnz 0x006D9E40
                            c.ecx = c.edi;  // 006D9D36 mov ecx, edi
                            c.edi = Pop(c);  // 006D9D38 pop edi
                            c.edx = c.esi;  // 006D9D39 mov edx, esi
                            c.esi = Pop(c);  // 006D9D3B pop esi
                            c.ebp = Pop(c);  // 006D9D3C pop ebp
                            c.eax = c.ebx;  // 006D9D3D mov eax, ebx
                            c.ebx = Pop(c);  // 006D9D3F pop ebx
                            return Jump(c, 0x006D82E0);  // 006D9D40 jmp 0x006D82E0
                        }
                        c.eax = c.edi;  // 006D9D45 mov eax, edi
                        c.edi = Pop(c);  // 006D9D47 pop edi
                        c.edx = c.esi;  // 006D9D48 mov edx, esi
                        c.esi = Pop(c);  // 006D9D4A pop esi
                        c.ebp = Pop(c);  // 006D9D4B pop ebp
                        c.ecx = c.ebx;  // 006D9D4C mov ecx, ebx
                        c.ebx = Pop(c);  // 006D9D4E pop ebx
                        return Jump(c, 0x006D8FE0);  // 006D9D4F jmp 0x006D8FE0
                    }
                    c.eax = c.edi;  // 006D9D54 mov eax, edi
                    c.edi = Pop(c);  // 006D9D56 pop edi
                    c.edx = c.esi;  // 006D9D57 mov edx, esi
                    c.esi = Pop(c);  // 006D9D59 pop esi
                    c.ebp = Pop(c);  // 006D9D5A pop ebp
                    c.ecx = c.ebx;  // 006D9D5B mov ecx, ebx
                    c.ebx = Pop(c);  // 006D9D5D pop ebx
                    return Jump(c, 0x006D80F0);  // 006D9D5E jmp 0x006D80F0
                }
                c.eax = c.edi;  // 006D9D63 mov eax, edi
                c.edi = Pop(c);  // 006D9D65 pop edi
                c.edx = c.esi;  // 006D9D66 mov edx, esi
                c.esi = Pop(c);  // 006D9D68 pop esi
                c.ebp = Pop(c);  // 006D9D69 pop ebp
                c.ecx = c.ebx;  // 006D9D6A mov ecx, ebx
                c.ebx = Pop(c);  // 006D9D6C pop ebx
                return Jump(c, 0x006D9C90);  // 006D9D6D jmp 0x006D9C90
            }
            if (c.ebp != 0x58D3F375u) {  // 006D9D78 jz 0x006D9DAC
                if (c.ebp != 0x72C1C9D6u) {  // 006D9D80 jz 0x006D9D9D
                    if (c.ebp != 0x737BC940u) goto loc_006D9E40;  // 006D9D88 jnz 0x006D9E40
                    c.eax = c.edi;  // 006D9D8E mov eax, edi
                    c.edi = Pop(c);  // 006D9D90 pop edi
                    c.edx = c.esi;  // 006D9D91 mov edx, esi
                    c.esi = Pop(c);  // 006D9D93 pop esi
                    c.ebp = Pop(c);  // 006D9D94 pop ebp
                    c.ecx = c.ebx;  // 006D9D95 mov ecx, ebx
                    c.ebx = Pop(c);  // 006D9D97 pop ebx
                    return Jump(c, 0x006D95A0);  // 006D9D98 jmp 0x006D95A0
                }
                c.eax = c.edi;  // 006D9D9D mov eax, edi
                c.edi = Pop(c);  // 006D9D9F pop edi
                c.edx = c.esi;  // 006D9DA0 mov edx, esi
                c.esi = Pop(c);  // 006D9DA2 pop esi
                c.ebp = Pop(c);  // 006D9DA3 pop ebp
                c.ecx = c.ebx;  // 006D9DA4 mov ecx, ebx
                c.ebx = Pop(c);  // 006D9DA6 pop ebx
                return Jump(c, 0x006D94E0);  // 006D9DA7 jmp 0x006D94E0
            }
            c.eax = c.edi;  // 006D9DAC mov eax, edi
            c.edi = Pop(c);  // 006D9DAE pop edi
            c.edx = c.esi;  // 006D9DAF mov edx, esi
            c.esi = Pop(c);  // 006D9DB1 pop esi
            c.ebp = Pop(c);  // 006D9DB2 pop ebp
            c.ecx = c.ebx;  // 006D9DB3 mov ecx, ebx
            c.ebx = Pop(c);  // 006D9DB5 pop ebx
            return Jump(c, 0x006D7B70);  // 006D9DB6 jmp 0x006D7B70
        }
        c.eax = c.edi;  // 006D9DBB mov eax, edi
        c.edi = Pop(c);  // 006D9DBD pop edi
        c.edx = c.esi;  // 006D9DBE mov edx, esi
        c.esi = Pop(c);  // 006D9DC0 pop esi
        c.ebp = Pop(c);  // 006D9DC1 pop ebp
        c.ecx = c.ebx;  // 006D9DC2 mov ecx, ebx
        c.ebx = Pop(c);  // 006D9DC4 pop ebx
        return Jump(c, 0x006D7CF0);  // 006D9DC5 jmp 0x006D7CF0
    }
    if (c.ebp <= 0xDDAFB0F7u) {  // 006D9DD0 jnbe 0x006D9E28
        if (c.ebp != 0xDDAFB0F7u) {  // 006D9DD2 jz 0x006D9E19
            if (c.ebp != 0xAA835206u) {  // 006D9DDA jz 0x006D9E0A
                if (c.ebp != 0xC0F60A05u) {  // 006D9DE2 jz 0x006D9DFB
                    if (c.ebp != 0xD05DCDF3u) goto loc_006D9E40;  // 006D9DEA jnz 0x006D9E40
                    c.ecx = c.edi;  // 006D9DEC mov ecx, edi
                    c.edi = Pop(c);  // 006D9DEE pop edi
                    c.edx = c.esi;  // 006D9DEF mov edx, esi
                    c.esi = Pop(c);  // 006D9DF1 pop esi
                    c.ebp = Pop(c);  // 006D9DF2 pop ebp
                    c.eax = c.ebx;  // 006D9DF3 mov eax, ebx
                    c.ebx = Pop(c);  // 006D9DF5 pop ebx
                    return Jump(c, 0x006D8190);  // 006D9DF6 jmp 0x006D8190
                }
                c.eax = c.edi;  // 006D9DFB mov eax, edi
                c.edi = Pop(c);  // 006D9DFD pop edi
                c.edx = c.esi;  // 006D9DFE mov edx, esi
                c.esi = Pop(c);  // 006D9E00 pop esi
                c.ebp = Pop(c);  // 006D9E01 pop ebp
                c.ecx = c.ebx;  // 006D9E02 mov ecx, ebx
                c.ebx = Pop(c);  // 006D9E04 pop ebx
                return Jump(c, 0x006D7D60);  // 006D9E05 jmp 0x006D7D60
            }
            c.eax = c.edi;  // 006D9E0A mov eax, edi
            c.edi = Pop(c);  // 006D9E0C pop edi
            c.edx = c.esi;  // 006D9E0D mov edx, esi
            c.esi = Pop(c);  // 006D9E0F pop esi
            c.ebp = Pop(c);  // 006D9E10 pop ebp
            c.ecx = c.ebx;  // 006D9E11 mov ecx, ebx
            c.ebx = Pop(c);  // 006D9E13 pop ebx
            return Jump(c, 0x006D79E0);  // 006D9E14 jmp 0x006D79E0
        }
        c.ecx = c.edi;  // 006D9E19 mov ecx, edi
        c.edi = Pop(c);  // 006D9E1B pop edi
        c.edx = c.esi;  // 006D9E1C mov edx, esi
        c.esi = Pop(c);  // 006D9E1E pop esi
        c.ebp = Pop(c);  // 006D9E1F pop ebp
        c.eax = c.ebx;  // 006D9E20 mov eax, ebx
        c.ebx = Pop(c);  // 006D9E22 pop ebx
        return Jump(c, 0x006D9240);  // 006D9E23 jmp 0x006D9240
    }
    if (c.ebp == 0xDE6E72CBu) goto loc_006D9E65;  // 006D9E2E jz 0x006D9E65
    if (c.ebp == 0xDFA4EC83u) goto loc_006D9E56;  // 006D9E36 jz 0x006D9E56
    if (c.ebp == 0xE7D75643u) goto loc_006D9E47;  // 006D9E3E jz 0x006D9E47
loc_006D9E40:
    c.edi = Pop(c);  // 006D9E40 pop edi
    c.esi = Pop(c);  // 006D9E41 pop esi
    c.ebp = Pop(c);  // 006D9E42 pop ebp
    c.eax = 0u;  // 006D9E43 xor eax, eax
    c.ebx = Pop(c);  // 006D9E45 pop ebx
    return Ret(c);  // 006D9E46 ret
loc_006D9E47:
    c.eax = c.edi;  // 006D9E47 mov eax, edi
    c.edi = Pop(c);  // 006D9E49 pop edi
    c.edx = c.esi;  // 006D9E4A mov edx, esi
    c.esi = Pop(c);  // 006D9E4C pop esi
    c.ebp = Pop(c);  // 006D9E4D pop ebp
    c.ecx = c.ebx;  // 006D9E4E mov ecx, ebx
    c.ebx = Pop(c);  // 006D9E50 pop ebx
    return Jump(c, 0x006D7A10);  // 006D9E51 jmp 0x006D7A10
loc_006D9E56:
    c.ecx = c.edi;  // 006D9E56 mov ecx, edi
    c.edi = Pop(c);  // 006D9E58 pop edi
    c.edx = c.esi;  // 006D9E59 mov edx, esi
    c.esi = Pop(c);  // 006D9E5B pop esi
    c.ebp = Pop(c);  // 006D9E5C pop ebp
    c.eax = c.ebx;  // 006D9E5D mov eax, ebx
    c.ebx = Pop(c);  // 006D9E5F pop ebx
    return Jump(c, 0x006D99B0);  // 006D9E60 jmp 0x006D99B0
loc_006D9E65:
    c.eax = c.edi;  // 006D9E65 mov eax, edi
    c.edi = Pop(c);  // 006D9E67 pop edi
    c.edx = c.esi;  // 006D9E68 mov edx, esi
    c.esi = Pop(c);  // 006D9E6A pop esi
    c.ebp = Pop(c);  // 006D9E6B pop ebp
    c.ecx = c.ebx;  // 006D9E6C mov ecx, ebx
    c.ebx = Pop(c);  // 006D9E6E pop ebx
    return Jump(c, 0x006D9550);  // 006D9E6F jmp 0x006D9550
}

// LevelScript_mons1_AnimHandle_Lookup (006D9EA0): calls BroScr_AnimHandle_Lookup, LevelScript_mons1_AnimHandles_generic_human, LevelScript_mons1_AnimHandles_mons1_drones, BroLvl_mons1_StaticByKey, LevelScript_mons1_AnimHandles_mons1_flak88, LevelScript_mons1_AnimHandles_mons1_jeep_passenger_dummies, LevelScript_mons1_AnimHandles_mons1_millers, LevelScript_mons1_AnimHandles_drone_ai, LevelScript_mons1_AnimHandles_gmctruck, LevelScript_mons1_AnimHandles_sdkfz222, LevelScript_mons1_AnimHandles_mons1_jeep_gunner_dummies, LevelScript_mons1_AnimHandles_mons1_vehicle, LevelScript_mons1_AnimHandles_mons1_jeep_drivergunner_dummies, LevelScript_mons1_AnimHandles_mons1_worldanims, LevelScript_mons1_AnimHandles_willyjeep, LevelScript_mons1_AnimHandles_mons1_kubel_dummies
void LevelScript_mons1_AnimHandle_Lookup(X86Context& c) {
    Push(c, c.ecx);  // 006D9EA0 push ecx
    Push(c, c.esi);  // 006D9EA1 push esi
    c.esi = R32(c.esp + 0xCu);  // 006D9EA2 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 006D9EA6 push edi
    c.edi = R32(c.esp + 0x14u);  // 006D9EA7 mov edi, [esp+0x14]
    Push(c, c.edi);  // 006D9EAB push edi
    Push(c, c.esi);  // 006D9EAC push esi
    CallAt(c, 0x00124BE0, 0x006D9EB2);  // 006D9EAD call 0x00124BE0
    c.esp = c.esp + 0x8u;  // 006D9EB2 add esp, 0x08
    if (c.eax != 0) goto loc_006DA04C;  // 006D9EB7 jnz 0x006DA04C
    if (c.esi <= 0x8178DB28u) {  // 006D9EC3 jnbe 0x006D9F99
        if (c.esi != 0x8178DB28u) {  // 006D9EC9 jz 0x006D9F88
            if (c.esi <= 0x3DC099A7u) {  // 006D9ED5 jnbe 0x006D9F39
                if (c.esi != 0x3DC099A7u) {  // 006D9ED7 jz 0x006D9F28
                    if (c.esi != 0x19760728u) {  // 006D9EDF jz 0x006D9F17
                        if (c.esi != 0x3827864Cu) {  // 006D9EE7 jz 0x006D9F06
                            if (c.esi != 0x3B8FE918u) goto loc_006DA017;  // 006D9EEF jnz 0x006DA017
                            c.edx = 0u;  // 006D9EF5 xor edx, edx
                            c.ecx = c.esp + 0x8u;  // 006D9EF7 lea ecx, [esp+0x08]
                            c.eax = c.edi;  // 006D9EFB mov eax, edi
                            CallAt(c, 0x006D82E0, 0x006D9F02);  // 006D9EFD call 0x006D82E0
                            c.edi = Pop(c);  // 006D9F02 pop edi
                            c.esi = Pop(c);  // 006D9F03 pop esi
                            c.ecx = Pop(c);  // 006D9F04 pop ecx
                            return Ret(c);  // 006D9F05 ret
                        }
                        c.edx = 0u;  // 006D9F06 xor edx, edx
                        c.eax = c.esp + 0x8u;  // 006D9F08 lea eax, [esp+0x08]
                        c.ecx = c.edi;  // 006D9F0C mov ecx, edi
                        CallAt(c, 0x006D8FE0, 0x006D9F13);  // 006D9F0E call 0x006D8FE0
                        c.edi = Pop(c);  // 006D9F13 pop edi
                        c.esi = Pop(c);  // 006D9F14 pop esi
                        c.ecx = Pop(c);  // 006D9F15 pop ecx
                        return Ret(c);  // 006D9F16 ret
                    }
                    c.edx = 0u;  // 006D9F17 xor edx, edx
                    c.eax = c.esp + 0x8u;  // 006D9F19 lea eax, [esp+0x08]
                    c.ecx = c.edi;  // 006D9F1D mov ecx, edi
                    CallAt(c, 0x006D80F0, 0x006D9F24);  // 006D9F1F call 0x006D80F0
                    c.edi = Pop(c);  // 006D9F24 pop edi
                    c.esi = Pop(c);  // 006D9F25 pop esi
                    c.ecx = Pop(c);  // 006D9F26 pop ecx
                    return Ret(c);  // 006D9F27 ret
                }
                c.edx = 0u;  // 006D9F28 xor edx, edx
                c.eax = c.esp + 0x8u;  // 006D9F2A lea eax, [esp+0x08]
                c.ecx = c.edi;  // 006D9F2E mov ecx, edi
                CallAt(c, 0x006D9C90, 0x006D9F35);  // 006D9F30 call 0x006D9C90
                c.edi = Pop(c);  // 006D9F35 pop edi
                c.esi = Pop(c);  // 006D9F36 pop esi
                c.ecx = Pop(c);  // 006D9F37 pop ecx
                return Ret(c);  // 006D9F38 ret
            }
            if (c.esi != 0x58D3F375u) {  // 006D9F3F jz 0x006D9F77
                if (c.esi != 0x72C1C9D6u) {  // 006D9F47 jz 0x006D9F66
                    if (c.esi != 0x737BC940u) goto loc_006DA017;  // 006D9F4F jnz 0x006DA017
                    c.edx = 0u;  // 006D9F55 xor edx, edx
                    c.eax = c.esp + 0x8u;  // 006D9F57 lea eax, [esp+0x08]
                    c.ecx = c.edi;  // 006D9F5B mov ecx, edi
                    CallAt(c, 0x006D95A0, 0x006D9F62);  // 006D9F5D call 0x006D95A0
                    c.edi = Pop(c);  // 006D9F62 pop edi
                    c.esi = Pop(c);  // 006D9F63 pop esi
                    c.ecx = Pop(c);  // 006D9F64 pop ecx
                    return Ret(c);  // 006D9F65 ret
                }
                c.edx = 0u;  // 006D9F66 xor edx, edx
                c.eax = c.esp + 0x8u;  // 006D9F68 lea eax, [esp+0x08]
                c.ecx = c.edi;  // 006D9F6C mov ecx, edi
                CallAt(c, 0x006D94E0, 0x006D9F73);  // 006D9F6E call 0x006D94E0
                c.edi = Pop(c);  // 006D9F73 pop edi
                c.esi = Pop(c);  // 006D9F74 pop esi
                c.ecx = Pop(c);  // 006D9F75 pop ecx
                return Ret(c);  // 006D9F76 ret
            }
            c.edx = 0u;  // 006D9F77 xor edx, edx
            c.eax = c.esp + 0x8u;  // 006D9F79 lea eax, [esp+0x08]
            c.ecx = c.edi;  // 006D9F7D mov ecx, edi
            CallAt(c, 0x006D7B70, 0x006D9F84);  // 006D9F7F call 0x006D7B70
            c.edi = Pop(c);  // 006D9F84 pop edi
            c.esi = Pop(c);  // 006D9F85 pop esi
            c.ecx = Pop(c);  // 006D9F86 pop ecx
            return Ret(c);  // 006D9F87 ret
        }
        c.edx = 0u;  // 006D9F88 xor edx, edx
        c.eax = c.esp + 0x8u;  // 006D9F8A lea eax, [esp+0x08]
        c.ecx = c.edi;  // 006D9F8E mov ecx, edi
        CallAt(c, 0x006D7CF0, 0x006D9F95);  // 006D9F90 call 0x006D7CF0
        c.edi = Pop(c);  // 006D9F95 pop edi
        c.esi = Pop(c);  // 006D9F96 pop esi
        c.ecx = Pop(c);  // 006D9F97 pop ecx
        return Ret(c);  // 006D9F98 ret
    }
    if (c.esi <= 0xDDAFB0F7u) {  // 006D9F9F jnbe 0x006D9FFF
        if (c.esi != 0xDDAFB0F7u) {  // 006D9FA1 jz 0x006D9FEE
            if (c.esi != 0xAA835206u) {  // 006D9FA9 jz 0x006D9FDD
                if (c.esi != 0xC0F60A05u) {  // 006D9FB1 jz 0x006D9FCC
                    if (c.esi != 0xD05DCDF3u) goto loc_006DA017;  // 006D9FB9 jnz 0x006DA017
                    c.edx = 0u;  // 006D9FBB xor edx, edx
                    c.ecx = c.esp + 0x8u;  // 006D9FBD lea ecx, [esp+0x08]
                    c.eax = c.edi;  // 006D9FC1 mov eax, edi
                    CallAt(c, 0x006D8190, 0x006D9FC8);  // 006D9FC3 call 0x006D8190
                    c.edi = Pop(c);  // 006D9FC8 pop edi
                    c.esi = Pop(c);  // 006D9FC9 pop esi
                    c.ecx = Pop(c);  // 006D9FCA pop ecx
                    return Ret(c);  // 006D9FCB ret
                }
                c.edx = 0u;  // 006D9FCC xor edx, edx
                c.eax = c.esp + 0x8u;  // 006D9FCE lea eax, [esp+0x08]
                c.ecx = c.edi;  // 006D9FD2 mov ecx, edi
                CallAt(c, 0x006D7D60, 0x006D9FD9);  // 006D9FD4 call 0x006D7D60
                c.edi = Pop(c);  // 006D9FD9 pop edi
                c.esi = Pop(c);  // 006D9FDA pop esi
                c.ecx = Pop(c);  // 006D9FDB pop ecx
                return Ret(c);  // 006D9FDC ret
            }
            c.edx = 0u;  // 006D9FDD xor edx, edx
            c.eax = c.esp + 0x8u;  // 006D9FDF lea eax, [esp+0x08]
            c.ecx = c.edi;  // 006D9FE3 mov ecx, edi
            CallAt(c, 0x006D79E0, 0x006D9FEA);  // 006D9FE5 call 0x006D79E0
            c.edi = Pop(c);  // 006D9FEA pop edi
            c.esi = Pop(c);  // 006D9FEB pop esi
            c.ecx = Pop(c);  // 006D9FEC pop ecx
            return Ret(c);  // 006D9FED ret
        }
        c.edx = 0u;  // 006D9FEE xor edx, edx
        c.ecx = c.esp + 0x8u;  // 006D9FF0 lea ecx, [esp+0x08]
        c.eax = c.edi;  // 006D9FF4 mov eax, edi
        CallAt(c, 0x006D9240, 0x006D9FFB);  // 006D9FF6 call 0x006D9240
        c.edi = Pop(c);  // 006D9FFB pop edi
        c.esi = Pop(c);  // 006D9FFC pop esi
        c.ecx = Pop(c);  // 006D9FFD pop ecx
        return Ret(c);  // 006D9FFE ret
    }
    if (c.esi == 0xDE6E72CBu) goto loc_006DA03F;  // 006DA005 jz 0x006DA03F
    if (c.esi == 0xDFA4EC83u) goto loc_006DA02E;  // 006DA00D jz 0x006DA02E
    if (c.esi == 0xE7D75643u) goto loc_006DA01D;  // 006DA015 jz 0x006DA01D
loc_006DA017:
    c.edi = Pop(c);  // 006DA017 pop edi
    c.eax = 0u;  // 006DA018 xor eax, eax
    c.esi = Pop(c);  // 006DA01A pop esi
    c.ecx = Pop(c);  // 006DA01B pop ecx
    return Ret(c);  // 006DA01C ret
loc_006DA01D:
    c.edx = 0u;  // 006DA01D xor edx, edx
    c.eax = c.esp + 0x8u;  // 006DA01F lea eax, [esp+0x08]
    c.ecx = c.edi;  // 006DA023 mov ecx, edi
    CallAt(c, 0x006D7A10, 0x006DA02A);  // 006DA025 call 0x006D7A10
    c.edi = Pop(c);  // 006DA02A pop edi
    c.esi = Pop(c);  // 006DA02B pop esi
    c.ecx = Pop(c);  // 006DA02C pop ecx
    return Ret(c);  // 006DA02D ret
loc_006DA02E:
    c.edx = 0u;  // 006DA02E xor edx, edx
    c.ecx = c.esp + 0x8u;  // 006DA030 lea ecx, [esp+0x08]
    c.eax = c.edi;  // 006DA034 mov eax, edi
    CallAt(c, 0x006D99B0, 0x006DA03B);  // 006DA036 call 0x006D99B0
    c.edi = Pop(c);  // 006DA03B pop edi
    c.esi = Pop(c);  // 006DA03C pop esi
    c.ecx = Pop(c);  // 006DA03D pop ecx
    return Ret(c);  // 006DA03E ret
loc_006DA03F:
    c.edx = 0u;  // 006DA03F xor edx, edx
    c.eax = c.esp + 0x8u;  // 006DA041 lea eax, [esp+0x08]
    c.ecx = c.edi;  // 006DA045 mov ecx, edi
    CallAt(c, 0x006D9550, 0x006DA04C);  // 006DA047 call 0x006D9550
loc_006DA04C:
    c.edi = Pop(c);  // 006DA04C pop edi
    c.esi = Pop(c);  // 006DA04D pop esi
    c.ecx = Pop(c);  // 006DA04E pop ecx
    return Ret(c);  // 006DA04F ret
}

// BroLvl_mons1_IsLevelAnimTreeName (006DA050): calls the script interface's _strncpy ("drone_ai", "flak88", "flakvierling", "flakvierling_base" ...)
void BroLvl_mons1_IsLevelAnimTreeName(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x5Cu;  // 006DA050 sub esp, 0x5C
    c.eax = R32(c.esp + 0x60u);  // 006DA053 mov eax, [esp+0x60]
    ua = c.eax; ub = 0x17u;
    W32(c.esp, 0x81A338u);  // 006DA05A mov dword ptr [esp], 0x81A338
    W32(c.esp + 0x4u, 0x7F49D4u);  // 006DA061 mov dword ptr [esp+0x04], 0x7F49D4
    W32(c.esp + 0x8u, 0x7F49C4u);  // 006DA069 mov dword ptr [esp+0x08], 0x7F49C4
    W32(c.esp + 0xCu, 0x7F49B0u);  // 006DA071 mov dword ptr [esp+0x0C], 0x7F49B0
    W32(c.esp + 0x10u, 0x83A894u);  // 006DA079 mov dword ptr [esp+0x10], 0x83A894
    W32(c.esp + 0x14u, 0x7F659Cu);  // 006DA081 mov dword ptr [esp+0x14], 0x7F659C
    W32(c.esp + 0x18u, 0x7F49A8u);  // 006DA089 mov dword ptr [esp+0x18], 0x7F49A8
    W32(c.esp + 0x1Cu, 0x81A328u);  // 006DA091 mov dword ptr [esp+0x1C], 0x81A328
    W32(c.esp + 0x20u, 0x8134B8u);  // 006DA099 mov dword ptr [esp+0x20], 0x8134B8
    W32(c.esp + 0x24u, 0x81A308u);  // 006DA0A1 mov dword ptr [esp+0x24], 0x81A308
    W32(c.esp + 0x28u, 0x81A2ECu);  // 006DA0A9 mov dword ptr [esp+0x28], 0x81A2EC
    W32(c.esp + 0x2Cu, 0x81A2CCu);  // 006DA0B1 mov dword ptr [esp+0x2C], 0x81A2CC
    W32(c.esp + 0x30u, 0x81A2B8u);  // 006DA0B9 mov dword ptr [esp+0x30], 0x81A2B8
    W32(c.esp + 0x34u, 0x81A2A8u);  // 006DA0C1 mov dword ptr [esp+0x34], 0x81A2A8
    W32(c.esp + 0x38u, 0x81A294u);  // 006DA0C9 mov dword ptr [esp+0x38], 0x81A294
    W32(c.esp + 0x3Cu, 0x81A284u);  // 006DA0D1 mov dword ptr [esp+0x3C], 0x81A284
    W32(c.esp + 0x40u, 0x81A270u);  // 006DA0D9 mov dword ptr [esp+0x40], 0x81A270
    W32(c.esp + 0x44u, 0x7F499Cu);  // 006DA0E1 mov dword ptr [esp+0x44], 0x7F499C
    W32(c.esp + 0x48u, 0x81A264u);  // 006DA0E9 mov dword ptr [esp+0x48], 0x81A264
    W32(c.esp + 0x4Cu, 0x7F4970u);  // 006DA0F1 mov dword ptr [esp+0x4C], 0x7F4970
    W32(c.esp + 0x50u, 0x7F4960u);  // 006DA0F9 mov dword ptr [esp+0x50], 0x7F4960
    W32(c.esp + 0x54u, 0x7F4954u);  // 006DA101 mov dword ptr [esp+0x54], 0x7F4954
    W32(c.esp + 0x58u, 0x7F4948u);  // 006DA109 mov dword ptr [esp+0x58], 0x7F4948
    if (int32_t(ua) < int32_t(ub)) {  // 006DA111 jnl 0x006DA133
        c.ecx = R32(c.esp + 0x68u);  // 006DA113 mov ecx, [esp+0x68]
        c.edx = R32(c.esp + c.eax * 4);  // 006DA117 mov edx, [esp+eax*4]
        c.eax = R32(c.esp + 0x64u);  // 006DA11A mov eax, [esp+0x64]
        Push(c, c.ecx);  // 006DA11E push ecx
        Push(c, c.edx);  // 006DA11F push edx
        Push(c, c.eax);  // 006DA120 push eax
        CallAt(c, R32(0x922160u), 0x006DA127);  // 006DA121 call [0x00922160]
        c.esp = c.esp + 0xCu;  // 006DA127 add esp, 0x0C
        SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 006DA12C setnz al
        c.esp = c.esp + 0x5Cu;  // 006DA12F add esp, 0x5C
        return Ret(c);  // 006DA132 ret
    }
    SetLow8(c.eax, 0u);  // 006DA133 xor al, al
    c.esp = c.esp + 0x5Cu;  // 006DA135 add esp, 0x5C
    return Ret(c);  // 006DA138 ret
}

// BroLvl_mons1_DeleteAndRenameJeep3 (006DA500): calls the script interface's GScr_Delete, the script interface's ScrEnt_SetTargetname ("jeep3"); in an SEH frame, its script strings released
void BroLvl_mons1_DeleteAndRenameJeep3(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DA500 push 0xFFFFFFFF
    Push(c, 0x35FDA6u);  // 006DA502 push 0x35FDA6
    c.eax = R32(c.fs_base);  // 006DA507 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DA50D push eax
    W32(c.fs_base, c.esp);  // 006DA50E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006DA515 sub esp, 0x08
    c.eax = R32(0x921FDCu);  // 006DA518 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x88Cu);  // 006DA51D mov eax, [eax+0x88C]
    Push(c, c.esi);  // 006DA523 push esi
    Push(c, c.eax);  // 006DA524 push eax
    CallAt(c, R32(0x922540u), 0x006DA52B);  // 006DA525 call [0x00922540]
    c.eax = R32(0x921FDCu);  // 006DA52B mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA8Cu);  // 006DA530 mov ecx, [eax+0xA8C]
    c.esp = c.esp + 0x4u;  // 006DA536 add esp, 0x04
    W32(c.eax + 0x88Cu, c.ecx);  // 006DA539 mov [eax+0x88C], ecx
    Push(c, 0x81A43Cu);  // 006DA53F push 0x81A43C
    c.ecx = c.esp + 0x8u;  // 006DA544 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006DA54D);  // 006DA548 call 0x0011EB50
    c.esi = R32(0x921FDCu);  // 006DA54D mov esi, [0x00921FDC]
    Push(c, c.ecx);  // 006DA553 push ecx
    c.edx = c.esp + 0x8u;  // 006DA554 lea edx, [esp+0x08]
    c.ecx = c.esp;  // 006DA558 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 006DA55A mov [esp+0x0C], esp
    Push(c, c.edx);  // 006DA55E push edx
    W32(c.esp + 0x1Cu, 0x0u);  // 006DA55F mov dword ptr [esp+0x1C], 0x00
    c.esi = c.esi + 0x88Cu;  // 006DA567 add esi, 0x88C
    CallAt(c, 0x0011D5E0, 0x006DA572);  // 006DA56D call 0x0011D5E0
    c.eax = R32(c.esi);  // 006DA572 mov eax, [esi]
    Push(c, c.eax);  // 006DA574 push eax
    CallAt(c, R32(0x922B54u), 0x006DA57B);  // 006DA575 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006DA57B add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 006DA57E lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006DA582 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DA58F);  // 006DA58A call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 006DA58F mov ecx, [0x00921FDC]
    W32(c.ecx + 0xA8Cu, 0x0u);  // 006DA595 mov dword ptr [ecx+0xA8C], 0x00
    c.ecx = R32(c.esp + 0xCu);  // 006DA59F mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 006DA5A3 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006DA5AA pop esi
    c.esp = c.esp + 0x14u;  // 006DA5AB add esp, 0x14
    return Ret(c);  // 006DA5AE ret
}

// BroLvl_mons1_MoveToArgs (006DACE0): calls the script interface's GScr_MoveTo
void BroLvl_mons1_MoveToArgs(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 006DACE0 mov eax, [esp+0x14]
    c.edx = R32(c.esp + 0x4u);  // 006DACE4 mov edx, [esp+0x04]
    Push(c, 0x0u);  // 006DACE8 push 0x00
    Push(c, 0x0u);  // 006DACEA push 0x00
    Push(c, c.eax);  // 006DACEC push eax
    c.ecx = c.esp + 0x14u;  // 006DACED lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006DACF1 push ecx
    Push(c, c.edx);  // 006DACF2 push edx
    CallAt(c, R32(0x922794u), 0x006DACF9);  // 006DACF3 call [0x00922794]
    c.esp = c.esp + 0x14u;  // 006DACF9 add esp, 0x14
    return Ret(c);  // 006DACFC ret
}

// BroLvl_mons1_AnglesTowards (006DAD00): calls the script interface's Scr_VectorToAngles, the script interface's ScrEnt_GetAngles (2 times), the script interface's GScr_RotateTo
void BroLvl_mons1_AnglesTowards(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 006DAD00 sub esp, 0x30
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 006DAD03 movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 006DAD09 subss xmm0, [esp+0x38]
    W32(c.esp, c.xmm[0].u[0]);  // 006DAD0F movss [esp], xmm0
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 006DAD14 movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x3Cu);  // 006DAD1A subss xmm0, [esp+0x3C]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 006DAD20 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 006DAD26 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 006DAD2C subss xmm0, [esp+0x40]
    Push(c, c.esi);  // 006DAD32 push esi
    c.eax = c.esp + 0x4u;  // 006DAD33 lea eax, [esp+0x04]
    Push(c, c.eax);  // 006DAD37 push eax
    c.ecx = c.esp + 0x4Cu;  // 006DAD38 lea ecx, [esp+0x4C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006DAD3C movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006DAD42 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 006DAD4A push ecx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006DAD4B movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006DAD51 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 006DAD57 movss [esp+0x58], xmm0
    CallAt(c, R32(0x922284u), 0x006DAD63);  // 006DAD5D call [0x00922284]
    c.edx = R32(c.esp + 0x50u);  // 006DAD63 mov edx, [esp+0x50]
    c.esi = R32(c.esp + 0x40u);  // 006DAD67 mov esi, [esp+0x40]
    c.eax = R32(c.esp + 0x54u);  // 006DAD6B mov eax, [esp+0x54]
    c.ecx = R32(c.esp + 0x58u);  // 006DAD6F mov ecx, [esp+0x58]
    W32(c.esp + 0x44u, c.edx);  // 006DAD73 mov [esp+0x44], edx
    c.edx = c.esp + 0x24u;  // 006DAD77 lea edx, [esp+0x24]
    Push(c, c.esi);  // 006DAD7B push esi
    Push(c, c.edx);  // 006DAD7C push edx
    W32(c.esp + 0x50u, c.eax);  // 006DAD7D mov [esp+0x50], eax
    W32(c.esp + 0x54u, c.ecx);  // 006DAD81 mov [esp+0x54], ecx
    CallAt(c, R32(0x922BA0u), 0x006DAD8B);  // 006DAD85 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006DAD8B mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006DAD8D mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006DAD90 mov eax, [eax+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 006DAD93 mov [esp+0x14], ecx
    c.ecx = c.esp + 0x38u;  // 006DAD97 lea ecx, [esp+0x38]
    Push(c, c.esi);  // 006DAD9B push esi
    Push(c, c.ecx);  // 006DAD9C push ecx
    W32(c.esp + 0x20u, c.edx);  // 006DAD9D mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.eax);  // 006DADA1 mov [esp+0x24], eax
    CallAt(c, R32(0x922BA0u), 0x006DADAB);  // 006DADA5 call [0x00922BA0]
    c.edx = R32(c.eax);  // 006DADAB mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006DADAD mov ecx, [eax+0x04]
    Push(c, 0x0u);  // 006DADB0 push 0x00
    W32(c.esp + 0x64u, c.edx);  // 006DADB2 mov [esp+0x64], edx
    c.edx = R32(c.eax + 0x8u);  // 006DADB6 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x70u);  // 006DADB9 mov eax, [esp+0x70]
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 006DADBD movss xmm0, dword ptr [esp+0x64]
    Push(c, 0x0u);  // 006DADC3 push 0x00
    W32(c.esp + 0x6Cu, c.ecx);  // 006DADC5 mov [esp+0x6C], ecx
    Push(c, c.eax);  // 006DADC9 push eax
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006DADCA movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 006DADD0 movss xmm0, dword ptr [esp+0x64]
    c.ecx = c.esp + 0x34u;  // 006DADD6 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006DADDA push ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006DADDB movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 006DADE1 movss xmm0, dword ptr [esp+0x34]
    Push(c, c.esi);  // 006DADE7 push esi
    W32(c.esp + 0x7Cu, c.edx);  // 006DADE8 mov [esp+0x7C], edx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006DADEC movss [esp+0x44], xmm0
    CallAt(c, R32(0x9227A8u), 0x006DADF8);  // 006DADF2 call [0x009227A8]
    c.esp = c.esp + 0x2Cu;  // 006DADF8 add esp, 0x2C
    c.esi = Pop(c);  // 006DADFB pop esi
    c.esp = c.esp + 0x30u;  // 006DADFC add esp, 0x30
    return Ret(c);  // 006DADFF ret
}

// BroLvl_mons1_TraceSurfaceType (006DAE00): calls the script interface's GScr_TraceSurfaceType; in an SEH frame, its script strings released
void BroLvl_mons1_TraceSurfaceType(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DAE00 push 0xFFFFFFFF
    Push(c, 0x35FE78u);  // 006DAE02 push 0x35FE78
    c.eax = R32(c.fs_base);  // 006DAE07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DAE0D push eax
    W32(c.fs_base, c.esp);  // 006DAE0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 006DAE15 sub esp, 0x30
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 006DAE18 movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EEACu));  // 006DAE1E addss xmm0, [0x0083EEAC]
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 006DAE26 movss xmm1, dword ptr [esp+0x48]
    LoadSS(c, 2, R32(c.esp + 0x4Cu));  // 006DAE2C movss xmm2, dword ptr [esp+0x4C]
    Push(c, c.esi);  // 006DAE32 push esi
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006DAE33 movss [esp+0x54], xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBECu);  // 006DAE39 subss xmm0, [0x0083EBEC]
    Push(c, c.edi);  // 006DAE41 push edi
    c.esi = 0u;  // 006DAE42 xor esi, esi
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006DAE44 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006DAE4A movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 006DAE52 push esi
    c.ecx = c.esp + 0x38u;  // 006DAE53 lea ecx, [esp+0x38]
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 006DAE57 movss [esp+0x54], xmm1
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 006DAE5D movss [esp+0x58], xmm2
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 006DAE63 movss [esp+0x0C], xmm1
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 006DAE69 movss [esp+0x10], xmm2
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006DAE6F movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006DAE75 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006DAE7B movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.esi);  // 006DAE81 mov [esp+0x28], esi
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006DAE85 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006DAE8B movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006DAE91 movss [esp+0x34], xmm0
    CallAt(c, 0x0011D5D0, 0x006DAE9C);  // 006DAE97 call 0x0011D5D0
    c.eax = c.esp + 0x8u;  // 006DAE9C lea eax, [esp+0x08]
    Push(c, c.eax);  // 006DAEA0 push eax
    c.ecx = c.esp + 0x54u;  // 006DAEA1 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 006DAEA5 push ecx
    c.edx = c.esp + 0x1Cu;  // 006DAEA6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006DAEAA push edx
    W32(c.esp + 0x4Cu, c.esi);  // 006DAEAB mov [esp+0x4C], esi
    CallAt(c, R32(0x922418u), 0x006DAEB5);  // 006DAEAF call [0x00922418]
    c.eax = R32(c.esp + 0x24u);  // 006DAEB5 mov eax, [esp+0x24]
    c.esi = R32(c.esp + 0x54u);  // 006DAEB9 mov esi, [esp+0x54]
    c.ecx = R32(c.esp + 0x28u);  // 006DAEBD mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 006DAEC1 mov edx, [esp+0x2C]
    c.edi = c.esi;  // 006DAEC5 mov edi, esi
    W32(c.edi, c.eax);  // 006DAEC7 mov [edi], eax
    W32(c.edi + 0x4u, c.ecx);  // 006DAEC9 mov [edi+0x04], ecx
    W32(c.esp + 0x60u, c.ecx);  // 006DAECC mov [esp+0x60], ecx
    c.esp = c.esp + 0xCu;  // 006DAED0 add esp, 0x0C
    c.ecx = c.esp + 0x34u;  // 006DAED3 lea ecx, [esp+0x34]
    W32(c.esp + 0x50u, c.eax);  // 006DAED7 mov [esp+0x50], eax
    W32(c.esp + 0x58u, c.edx);  // 006DAEDB mov [esp+0x58], edx
    W32(c.edi + 0x8u, c.edx);  // 006DAEDF mov [edi+0x08], edx
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 006DAEE2 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DAEEF);  // 006DAEEA call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 006DAEEF mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 006DAEF3 pop edi
    c.eax = c.esi;  // 006DAEF4 mov eax, esi
    c.esi = Pop(c);  // 006DAEF6 pop esi
    W32(c.fs_base, c.ecx);  // 006DAEF7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x3Cu;  // 006DAEFE add esp, 0x3C
    return Ret(c);  // 006DAF01 ret
}

// BroLvl_mons1_RandomIntInRanges (006DB360): calls the script interface's Scr_RandomInt, the script interface's Scr_RandomIntRange
void BroLvl_mons1_RandomIntInRanges(X86Context& c) {
    Push(c, 0x64u);  // 006DB360 push 0x64
    CallAt(c, R32(0x92222Cu), 0x006DB368);  // 006DB362 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 006DB368 add esp, 0x04
    if (int32_t(c.eax) < int32_t(0x46u)) {  // 006DB36E jnl 0x006DB37B
        c.ecx = R32(c.esp + 0xCu);  // 006DB370 mov ecx, [esp+0x0C]
        c.eax = R32(c.esp + 0x4u);  // 006DB374 mov eax, [esp+0x04]
        W32(c.eax, c.ecx);  // 006DB378 mov [eax], ecx
        return Ret(c);  // 006DB37A ret
    }
    Push(c, 0x3Cu);  // 006DB37B push 0x3C
    Push(c, 0x28u);  // 006DB37D push 0x28
    CallAt(c, R32(0x922234u), 0x006DB385);  // 006DB37F call [0x00922234]
    c.ecx = R32(c.esp + 0x10u);  // 006DB385 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 006DB389 mov edx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 006DB38D add esp, 0x08
    if (int32_t(c.edx) > int32_t(c.ecx)) {  // 006DB392 jle 0x006DB39D
        c.ecx = c.ecx - c.eax;  // 006DB394 sub ecx, eax
        c.eax = R32(c.esp + 0x4u);  // 006DB396 mov eax, [esp+0x04]
        W32(c.eax, c.ecx);  // 006DB39A mov [eax], ecx
        return Ret(c);  // 006DB39C ret
    }
    c.ecx = c.ecx + c.eax;  // 006DB39D add ecx, eax
    c.eax = R32(c.esp + 0x4u);  // 006DB39F mov eax, [esp+0x04]
    W32(c.eax, c.ecx);  // 006DB3A3 mov [eax], ecx
    return Ret(c);  // 006DB3A5 ret
}

// BroLvl_mons1_GetMillDoors (006DD740): calls the script interface's GScr_GetEntArray ("event5_mill_backDoor"), the script interface's GScr_GetEntArray ("event5_mill_frontDoor"), the script interface's GScr_GetEntArray ("event5_mill_sideDoor"), the script interface's GScr_ConnectPaths (3 times), the script interface's GScr_RotatePitch, the script interface's Ent_RotateYaw (2 times); in an SEH frame, its script strings released
void BroLvl_mons1_GetMillDoors(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DD740 push 0xFFFFFFFF
    Push(c, 0x360159u);  // 006DD742 push 0x360159
    c.eax = R32(c.fs_base);  // 006DD747 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DD74D push eax
    W32(c.fs_base, c.esp);  // 006DD74E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006DD755 sub esp, 0x08
    Push(c, c.ebx);  // 006DD758 push ebx
    Push(c, c.esi);  // 006DD759 push esi
    Push(c, c.edi);  // 006DD75A push edi
    Push(c, 0x81A788u);  // 006DD75B push 0x81A788
    c.ecx = c.esp + 0x10u;  // 006DD760 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006DD769);  // 006DD764 call 0x0011EB50
    Push(c, 0x0u);  // 006DD769 push 0x00
    Push(c, 0x0u);  // 006DD76B push 0x00
    Push(c, 0x0u);  // 006DD76D push 0x00
    c.eax = c.esp + 0x18u;  // 006DD76F lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006DD773 push 0xD786B4C
    Push(c, c.eax);  // 006DD778 push eax
    W32(c.esp + 0x30u, 0x0u);  // 006DD779 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x006DD787);  // 006DD781 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006DD787 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006DD78A lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 006DD78E mov esi, eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006DD790 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DD79D);  // 006DD798 call 0x0011D640
    Push(c, 0x81A770u);  // 006DD79D push 0x81A770
    c.ecx = c.esp + 0x10u;  // 006DD7A2 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006DD7AB);  // 006DD7A6 call 0x0011EB50
    Push(c, 0x0u);  // 006DD7AB push 0x00
    Push(c, 0x0u);  // 006DD7AD push 0x00
    Push(c, 0x0u);  // 006DD7AF push 0x00
    c.ecx = c.esp + 0x18u;  // 006DD7B1 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006DD7B5 push 0xD786B4C
    Push(c, c.ecx);  // 006DD7BA push ecx
    W32(c.esp + 0x30u, 0x1u);  // 006DD7BB mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221C4u), 0x006DD7C9);  // 006DD7C3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006DD7C9 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006DD7CC lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 006DD7D0 mov edi, eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006DD7D2 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DD7DF);  // 006DD7DA call 0x0011D640
    Push(c, 0x81A758u);  // 006DD7DF push 0x81A758
    c.ecx = c.esp + 0x14u;  // 006DD7E4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006DD7ED);  // 006DD7E8 call 0x0011EB50
    Push(c, 0x0u);  // 006DD7ED push 0x00
    Push(c, 0x0u);  // 006DD7EF push 0x00
    Push(c, 0x0u);  // 006DD7F1 push 0x00
    c.edx = c.esp + 0x1Cu;  // 006DD7F3 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006DD7F7 push 0xD786B4C
    Push(c, c.edx);  // 006DD7FC push edx
    W32(c.esp + 0x30u, 0x2u);  // 006DD7FD mov dword ptr [esp+0x30], 0x02
    CallAt(c, R32(0x9221C4u), 0x006DD80B);  // 006DD805 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006DD80B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006DD80E lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006DD812 mov ebx, eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006DD814 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DD821);  // 006DD81C call 0x0011D640
    Push(c, c.esi);  // 006DD821 push esi
    CallAt(c, R32(0x922574u), 0x006DD828);  // 006DD822 call [0x00922574]
    Push(c, c.edi);  // 006DD828 push edi
    CallAt(c, R32(0x922574u), 0x006DD82F);  // 006DD829 call [0x00922574]
    Push(c, c.ebx);  // 006DD82F push ebx
    CallAt(c, R32(0x922574u), 0x006DD836);  // 006DD830 call [0x00922574]
    Push(c, 0x0u);  // 006DD836 push 0x00
    Push(c, 0x3E800000u);  // 006DD838 push 0x3E800000
    Push(c, 0x3ECCCCCDu);  // 006DD83D push 0x3ECCCCCD
    Push(c, 0xC2B40000u);  // 006DD842 push 0xC2B40000
    Push(c, c.esi);  // 006DD847 push esi
    CallAt(c, R32(0x9227ACu), 0x006DD84E);  // 006DD848 call [0x009227AC]
    Push(c, 0x0u);  // 006DD84E push 0x00
    Push(c, 0x0u);  // 006DD850 push 0x00
    Push(c, 0x3E800000u);  // 006DD852 push 0x3E800000
    Push(c, 0xC2B40000u);  // 006DD857 push 0xC2B40000
    Push(c, c.edi);  // 006DD85C push edi
    CallAt(c, R32(0x9227B0u), 0x006DD863);  // 006DD85D call [0x009227B0]
    Push(c, 0x0u);  // 006DD863 push 0x00
    Push(c, 0x0u);  // 006DD865 push 0x00
    Push(c, 0x3E800000u);  // 006DD867 push 0x3E800000
    Push(c, 0xC2B40000u);  // 006DD86C push 0xC2B40000
    Push(c, c.ebx);  // 006DD871 push ebx
    CallAt(c, R32(0x9227B0u), 0x006DD878);  // 006DD872 call [0x009227B0]
    c.esp = c.esp + 0x48u;  // 006DD878 add esp, 0x48
    c.edi = Pop(c);  // 006DD87B pop edi
    c.esi = Pop(c);  // 006DD87C pop esi
    c.ecx = R32(c.esp + 0xCu);  // 006DD87D mov ecx, [esp+0x0C]
    c.ebx = Pop(c);  // 006DD881 pop ebx
    W32(c.fs_base, c.ecx);  // 006DD882 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 006DD889 add esp, 0x14
    return Ret(c);  // 006DD88C ret
}

// BroLvl_mons1_GetAnglesAndOrigin (006DE1C0): calls the script interface's ScrEnt_GetAngles (2 times), the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_VectorToAngles
void BroLvl_mons1_GetAnglesAndOrigin(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x48u;  // 006DE1C0 sub esp, 0x48
    Push(c, c.esi);  // 006DE1C3 push esi
    c.esi = R32(c.esp + 0x54u);  // 006DE1C4 mov esi, [esp+0x54]
    c.eax = c.esp + 0x28u;  // 006DE1C8 lea eax, [esp+0x28]
    Push(c, c.esi);  // 006DE1CC push esi
    Push(c, c.eax);  // 006DE1CD push eax
    CallAt(c, R32(0x922BA0u), 0x006DE1D4);  // 006DE1CE call [0x00922BA0]
    c.edx = R32(c.eax + 0x4u);  // 006DE1D4 mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 006DE1D7 mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 006DE1D9 mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.edx);  // 006DE1DC mov [esp+0x28], edx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 006DE1E0 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EF1Cu));  // 006DE1E6 addss xmm0, [0x0083EF1C]
    W32(c.esp + 0x24u, c.ecx);  // 006DE1EE mov [esp+0x24], ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006DE1F2 movss [esp+0x0C], xmm0
    c.ecx = R32(c.esp + 0xCu);  // 006DE1F8 mov ecx, [esp+0x0C]
    W32(c.esp + 0x14u, c.ecx);  // 006DE1FC mov [esp+0x14], ecx
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 006DE200 movss xmm1, dword ptr [esp+0x14]
    c.esp = c.esp + 0x8u;  // 006DE206 add esp, 0x08
    fa = c.xmm[1].f[0]; fb = F(0x83EB60u);
    W32(c.esp + 0x24u, c.eax);  // 006DE210 mov [esp+0x24], eax
    if (fa > fb) {  // 006DE214 jbe 0x006DE21D
        c.eax = 0x1u;  // 006DE216 mov eax, 0x01
        goto loc_006DE21F;  // 006DE21B jmp 0x006DE21F
    }
    c.eax = 0u;  // 006DE21D xor eax, eax
loc_006DE21F:
    c.xmm[1] = X86Xmm{};  // 006DE21F xorps xmm1, xmm1
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 006DE222 cvtsi2ss xmm2, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 006DE229 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006DE22D jnp 0x006DE239
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 006DE22F subss xmm0, [0x0083EBCC]
        goto loc_006DE26A;  // 006DE237 jmp 0x006DE26A
    }
    LoadSS(c, 2, R32(0x83EBD0u));  // 006DE239 movss xmm2, dword ptr [0x0083EBD0]
    W32(c.esp + 0xCu, c.ecx);  // 006DE241 mov [esp+0x0C], ecx
    if (c.xmm[2].f[0] > F(c.esp + 0xCu)) {  // 006DE24A jbe 0x006DE253
        c.eax = 0x1u;  // 006DE24C mov eax, 0x01
        goto loc_006DE255;  // 006DE251 jmp 0x006DE255
    }
    c.eax = 0u;  // 006DE253 xor eax, eax
loc_006DE255:
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 006DE255 cvtsi2ss xmm2, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 006DE25C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006DE270;  // 006DE260 jnp 0x006DE270
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBCCu));  // 006DE262 addss xmm0, [0x0083EBCC]
loc_006DE26A:
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 006DE26A movss [esp+0x04], xmm0
loc_006DE270:
    c.ecx = c.esp + 0x28u;  // 006DE270 lea ecx, [esp+0x28]
    Push(c, c.esi);  // 006DE274 push esi
    Push(c, c.ecx);  // 006DE275 push ecx
    CallAt(c, R32(0x922BA0u), 0x006DE27C);  // 006DE276 call [0x00922BA0]
    c.ecx = R32(c.eax + 0x4u);  // 006DE27C mov ecx, [eax+0x04]
    c.edx = R32(c.eax);  // 006DE27F mov edx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 006DE281 mov [esp+0x28], ecx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 006DE285 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EF1Cu);  // 006DE28B subss xmm0, [0x0083EF1C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006DE293 movss [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 006DE299 mov ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edx);  // 006DE29D mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 006DE2A1 mov edx, [eax+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 006DE2A4 mov [esp+0x14], ecx
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 006DE2A8 movss xmm1, dword ptr [esp+0x14]
    c.esp = c.esp + 0x8u;  // 006DE2AE add esp, 0x08
    fa = c.xmm[1].f[0]; fb = F(0x83EB60u);
    W32(c.esp + 0x24u, c.edx);  // 006DE2B8 mov [esp+0x24], edx
    if (fa > fb) {  // 006DE2BC jbe 0x006DE2C5
        c.eax = 0x1u;  // 006DE2BE mov eax, 0x01
        goto loc_006DE2C7;  // 006DE2C3 jmp 0x006DE2C7
    }
    c.eax = 0u;  // 006DE2C5 xor eax, eax
loc_006DE2C7:
    c.xmm[1] = X86Xmm{};  // 006DE2C7 xorps xmm1, xmm1
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 006DE2CA cvtsi2ss xmm2, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 006DE2D1 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006DE2D5 jnp 0x006DE2E1
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 006DE2D7 subss xmm0, [0x0083EBCC]
        goto loc_006DE312;  // 006DE2DF jmp 0x006DE312
    }
    LoadSS(c, 2, R32(0x83EBD0u));  // 006DE2E1 movss xmm2, dword ptr [0x0083EBD0]
    W32(c.esp + 0xCu, c.ecx);  // 006DE2E9 mov [esp+0x0C], ecx
    if (c.xmm[2].f[0] > F(c.esp + 0xCu)) {  // 006DE2F2 jbe 0x006DE2FB
        c.eax = 0x1u;  // 006DE2F4 mov eax, 0x01
        goto loc_006DE2FD;  // 006DE2F9 jmp 0x006DE2FD
    }
    c.eax = 0u;  // 006DE2FB xor eax, eax
loc_006DE2FD:
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 006DE2FD cvtsi2ss xmm2, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 006DE304 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006DE318;  // 006DE308 jnp 0x006DE318
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBCCu));  // 006DE30A addss xmm0, [0x0083EBCC]
loc_006DE312:
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 006DE312 movss [esp+0x08], xmm0
loc_006DE318:
    c.eax = c.esp + 0x34u;  // 006DE318 lea eax, [esp+0x34]
    Push(c, c.esi);  // 006DE31C push esi
    Push(c, c.eax);  // 006DE31D push eax
    CallAt(c, R32(0x922B20u), 0x006DE324);  // 006DE31E call [0x00922B20]
    c.ecx = R32(c.eax);  // 006DE324 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006DE326 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006DE329 mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 006DE32C mov [esp+0x24], ecx
    c.ecx = R32(c.esp + 0x60u);  // 006DE330 mov ecx, [esp+0x60]
    W32(c.esp + 0x28u, c.edx);  // 006DE334 mov [esp+0x28], edx
    Push(c, c.ecx);  // 006DE338 push ecx
    c.edx = c.esp + 0x4Cu;  // 006DE339 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 006DE33D push edx
    W32(c.esp + 0x34u, c.eax);  // 006DE33E mov [esp+0x34], eax
    CallAt(c, R32(0x922B20u), 0x006DE348);  // 006DE342 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006DE348 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006DE34A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006DE34D mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.ecx);  // 006DE350 mov [esp+0x20], ecx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 006DE354 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x2Cu);  // 006DE35A subss xmm0, [esp+0x2C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006DE360 movss [esp+0x38], xmm0
    W32(c.esp + 0x24u, c.edx);  // 006DE366 mov [esp+0x24], edx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 006DE36A movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x30u);  // 006DE370 subss xmm0, [esp+0x30]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006DE376 movss [esp+0x3C], xmm0
    W32(c.esp + 0x28u, c.eax);  // 006DE37C mov [esp+0x28], eax
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 006DE380 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x34u);  // 006DE386 subss xmm0, [esp+0x34]
    c.ecx = c.esp + 0x38u;  // 006DE38C lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006DE390 push ecx
    c.edx = c.esp + 0x24u;  // 006DE391 lea edx, [esp+0x24]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006DE395 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006DE39B movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 006DE3A3 push edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006DE3A4 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006DE3AA movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006DE3B0 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922284u), 0x006DE3BC);  // 006DE3B6 call [0x00922284]
    c.ecx = R32(c.esp + 0x2Cu);  // 006DE3BC mov ecx, [esp+0x2C]
    c.eax = R32(c.esp + 0x28u);  // 006DE3C0 mov eax, [esp+0x28]
    c.edx = R32(c.esp + 0x30u);  // 006DE3C4 mov edx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 006DE3C8 add esp, 0x18
    W32(c.esp + 0x2Cu, c.ecx);  // 006DE3CB mov [esp+0x2C], ecx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 006DE3CF movss xmm0, dword ptr [esp+0x2C]
    fa = c.xmm[0].f[0]; fb = F(0x83EB60u);
    W32(c.esp + 0x28u, c.eax);  // 006DE3DC mov [esp+0x28], eax
    W32(c.esp + 0x30u, c.edx);  // 006DE3E0 mov [esp+0x30], edx
    c.esi = Pop(c);  // 006DE3E4 pop esi
    if (fa > fb) {  // 006DE3E5 jbe 0x006DE3EF
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 006DE3E7 subss xmm0, [0x0083EBCC]
    }
    c.eax = R32(c.esp);  // 006DE3EF mov eax, [esp]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 006DE3F2 movss [esp+0x08], xmm0
    c.ecx = R32(c.esp + 0x8u);  // 006DE3F8 mov ecx, [esp+0x08]
    W32(c.esp, c.eax);  // 006DE3FC mov [esp], eax
    LoadSS(c, 0, R32(c.esp));  // 006DE3FF movss xmm0, dword ptr [esp]
    W32(c.esp + 0x8u, c.ecx);  // 006DE404 mov [esp+0x08], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x8u)) {  // 006DE40D jbe 0x006DE416
        c.eax = 0x1u;  // 006DE40F mov eax, 0x01
        goto loc_006DE418;  // 006DE414 jmp 0x006DE418
    }
    c.eax = 0u;  // 006DE416 xor eax, eax
loc_006DE418:
    c.xmm[0] = X86Xmm{};  // 006DE418 xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006DE41B cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006DE422 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006DE462;  // 006DE426 jnp 0x006DE462
    c.edx = R32(c.esp + 0x4u);  // 006DE428 mov edx, [esp+0x04]
    W32(c.esp + 0x8u, c.ecx);  // 006DE42C mov [esp+0x08], ecx
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 006DE430 movss xmm1, dword ptr [esp+0x08]
    W32(c.esp + 0x4u, c.edx);  // 006DE436 mov [esp+0x04], edx
    if (c.xmm[1].f[0] > F(c.esp + 0x4u)) {  // 006DE43F jbe 0x006DE448
        c.eax = 0x1u;  // 006DE441 mov eax, 0x01
        goto loc_006DE44A;  // 006DE446 jmp 0x006DE44A
    }
    c.eax = 0u;  // 006DE448 xor eax, eax
loc_006DE44A:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006DE44A cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006DE451 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006DE462;  // 006DE455 jnp 0x006DE462
    c.eax = R32(c.esp + 0x4Cu);  // 006DE457 mov eax, [esp+0x4C]
    W8(c.eax, uint8_t(0x1u));  // 006DE45B mov byte ptr [eax], 0x01
    c.esp = c.esp + 0x48u;  // 006DE45E add esp, 0x48
    return Ret(c);  // 006DE461 ret
loc_006DE462:
    c.eax = R32(c.esp + 0x4Cu);  // 006DE462 mov eax, [esp+0x4C]
    W8(c.eax, uint8_t(0x0u));  // 006DE466 mov byte ptr [eax], 0x00
    c.esp = c.esp + 0x48u;  // 006DE469 add esp, 0x48
    return Ret(c);  // 006DE46C ret
}

// BroLvl_mons1_NotifyNewRotateThink (006DEC20): calls Scr_HashName ("new_rotate_think"), the script interface's Scr_QueueNotify, Scr_EndOnString ("new_rotate_think"), the script interface's ScrEnt_GetAngles, the script interface's GScr_RotateTo
void BroLvl_mons1_NotifyNewRotateThink(X86Context& c) {
    c.esp = c.esp - 0x28u;  // 006DEC20 sub esp, 0x28
    Push(c, c.esi);  // 006DEC23 push esi
    c.eax = c.esp + 0x4u;  // 006DEC24 lea eax, [esp+0x04]
    Push(c, 0x81A924u);  // 006DEC28 push 0x81A924
    Push(c, c.eax);  // 006DEC2D push eax
    CallAt(c, 0x0011D890, 0x006DEC33);  // 006DEC2E call 0x0011D890
    c.eax = R32(c.eax);  // 006DEC33 mov eax, [eax]
    c.esi = R32(c.esp + 0x38u);  // 006DEC35 mov esi, [esp+0x38]
    Push(c, c.eax);  // 006DEC39 push eax
    Push(c, c.esi);  // 006DEC3A push esi
    CallAt(c, R32(0x9221A4u), 0x006DEC41);  // 006DEC3B call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 006DEC41 add esp, 0x10
    Push(c, 0x81A924u);  // 006DEC44 push 0x81A924
    Push(c, c.ecx);  // 006DEC49 push ecx
    c.eax = c.esp;  // 006DEC4A mov eax, esp
    W32(c.eax, c.esi);  // 006DEC4C mov [eax], esi
    CallAt(c, 0x0011D930, 0x006DEC53);  // 006DEC4E call 0x0011D930
    c.ecx = c.esp + 0x28u;  // 006DEC53 lea ecx, [esp+0x28]
    Push(c, c.esi);  // 006DEC57 push esi
    Push(c, c.ecx);  // 006DEC58 push ecx
    CallAt(c, R32(0x922BA0u), 0x006DEC5F);  // 006DEC59 call [0x00922BA0]
    c.edx = R32(c.eax);  // 006DEC5F mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006DEC61 mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 006DEC64 movss xmm0, dword ptr [esp+0x44]
    Push(c, 0x0u);  // 006DEC6A push 0x00
    W32(c.esp + 0x1Cu, c.edx);  // 006DEC6C mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x8u);  // 006DEC70 mov edx, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 006DEC73 addss xmm0, [esp+0x1C]
    c.eax = R32(c.esp + 0x54u);  // 006DEC79 mov eax, [esp+0x54]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006DEC7D movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 006DEC83 movss xmm0, dword ptr [esp+0x4C]
    Push(c, 0x0u);  // 006DEC89 push 0x00
    W32(c.esp + 0x24u, c.ecx);  // 006DEC8B mov [esp+0x24], ecx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 006DEC8F addss xmm0, [esp+0x24]
    Push(c, c.eax);  // 006DEC95 push eax
    c.ecx = c.esp + 0x30u;  // 006DEC96 lea ecx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006DEC9A movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 006DECA0 movss xmm0, dword ptr [esp+0x58]
    Push(c, c.ecx);  // 006DECA6 push ecx
    W32(c.esp + 0x30u, c.edx);  // 006DECA7 mov [esp+0x30], edx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 006DECAB addss xmm0, [esp+0x30]
    Push(c, c.esi);  // 006DECB1 push esi
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006DECB2 movss [esp+0x40], xmm0
    CallAt(c, R32(0x9227A8u), 0x006DECBE);  // 006DECB8 call [0x009227A8]
    c.esp = c.esp + 0x24u;  // 006DECBE add esp, 0x24
    c.esi = Pop(c);  // 006DECC1 pop esi
    c.esp = c.esp + 0x28u;  // 006DECC2 add esp, 0x28
    return Ret(c);  // 006DECC5 ret
}

// BroLvl_mons1_SwapSquadLodModels_2 (006DF060): calls the script interface's GScr_IsAlive, the script interface's GScr_SetModel ("c_hawkeur1_lod0"), the script interface's GScr_IsAlive, the script interface's GScr_SetModel ("c_brookeur1_lod0"), the script interface's GScr_IsAlive, the script interface's GScr_SetModel ("c_kellyeur1_lod0"), the script interface's GScr_IsAlive, the script interface's GScr_SetModel ("c_schmiteur2_lod0"), the script interface's GScr_IsAlive, the script interface's GScr_SetModel ("c_hawkeur1"), the script interface's GScr_IsAlive, the script interface's GScr_SetModel ("c_brookeur1"), the script interface's GScr_IsAlive, the script interface's GScr_SetModel ("c_kellyeur1"), the script interface's GScr_IsAlive, the script interface's GScr_SetModel ("c_schmiteur2"); in an SEH frame, its script strings released
void BroLvl_mons1_SwapSquadLodModels_2(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006DF060 push 0xFFFFFFFF
    Push(c, 0x36032Du);  // 006DF062 push 0x36032D
    c.eax = R32(c.fs_base);  // 006DF067 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DF06D push eax
    W32(c.fs_base, c.esp);  // 006DF06E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006DF075 push ecx
    c.eax = R32(0x921FDCu);  // 006DF076 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x938u);  // 006DF07B mov ecx, [eax+0x938]
    Push(c, c.ebx);  // 006DF081 push ebx
    Push(c, c.ebp);  // 006DF082 push ebp
    c.ebp = R32(c.eax + 0x858u);  // 006DF083 mov ebp, [eax+0x858]
    Push(c, c.esi);  // 006DF089 push esi
    c.esi = R32(c.eax + 0xA78u);  // 006DF08A mov esi, [eax+0xA78]
    Push(c, c.edi);  // 006DF090 push edi
    c.edi = R32(c.eax + 0x9FCu);  // 006DF091 mov edi, [eax+0x9FC]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x24u)));  // 006DF097 mov al, byte ptr [esp+0x24]
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x10u, c.ecx);  // 006DF09D mov [esp+0x10], ecx
    Push(c, c.esi);  // 006DF0A1 push esi
    if (ua == 0) goto loc_006DF21A;  // 006DF0A2 jz 0x006DF21A
    CallAt(c, R32(0x922214u), 0x006DF0AE);  // 006DF0A8 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006DF0AE add esp, 0x04
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006DF0B1 or ebx, 0xFFFFFFFF
    if (c.eax == 0) goto loc_006DF105;  // 006DF0B6 jz 0x006DF105
    Push(c, c.esi);  // 006DF0B8 push esi
    CallAt(c, R32(0x922210u), 0x006DF0BF);  // 006DF0B9 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006DF0BF add esp, 0x04
    if (c.eax == 0) goto loc_006DF105;  // 006DF0C4 jz 0x006DF105
    Push(c, 0x81A99Cu);  // 006DF0C6 push 0x81A99C
    c.ecx = c.esp + 0x28u;  // 006DF0CB lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006DF0D4);  // 006DF0CF call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006DF0D4 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA00u);  // 006DF0DA mov eax, [edx+0xA00]
    Push(c, c.eax);  // 006DF0E0 push eax
    c.eax = c.esp + 0x28u;  // 006DF0E1 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006DF0E5 push eax
    Push(c, c.esi);  // 006DF0E6 push esi
    W32(c.esp + 0x28u, 0x0u);  // 006DF0E7 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x922548u), 0x006DF0F5);  // 006DF0EF call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006DF0F5 add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 006DF0F8 lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.ebx);  // 006DF0FC mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x006DF105);  // 006DF100 call 0x0011D640
loc_006DF105:
    Push(c, c.edi);  // 006DF105 push edi
    CallAt(c, R32(0x922214u), 0x006DF10C);  // 006DF106 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006DF10C add esp, 0x04
    if (c.eax == 0) goto loc_006DF160;  // 006DF111 jz 0x006DF160
    Push(c, c.edi);  // 006DF113 push edi
    CallAt(c, R32(0x922210u), 0x006DF11A);  // 006DF114 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006DF11A add esp, 0x04
    if (c.eax == 0) goto loc_006DF160;  // 006DF11F jz 0x006DF160
    Push(c, 0x81A988u);  // 006DF121 push 0x81A988
    c.ecx = c.esp + 0x28u;  // 006DF126 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006DF12F);  // 006DF12A call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 006DF12F mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA00u);  // 006DF135 mov eax, [ecx+0xA00]
    Push(c, c.eax);  // 006DF13B push eax
    c.edx = c.esp + 0x28u;  // 006DF13C lea edx, [esp+0x28]
    Push(c, c.edx);  // 006DF140 push edx
    Push(c, c.edi);  // 006DF141 push edi
    W32(c.esp + 0x28u, 0x1u);  // 006DF142 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x922548u), 0x006DF150);  // 006DF14A call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006DF150 add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 006DF153 lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.ebx);  // 006DF157 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x006DF160);  // 006DF15B call 0x0011D640
loc_006DF160:
    Push(c, c.ebp);  // 006DF160 push ebp
    CallAt(c, R32(0x922214u), 0x006DF167);  // 006DF161 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006DF167 add esp, 0x04
    if (c.eax == 0) goto loc_006DF1BA;  // 006DF16C jz 0x006DF1BA
    Push(c, c.ebp);  // 006DF16E push ebp
    CallAt(c, R32(0x922210u), 0x006DF175);  // 006DF16F call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006DF175 add esp, 0x04
    if (c.eax == 0) goto loc_006DF1BA;  // 006DF17A jz 0x006DF1BA
    Push(c, 0x81A974u);  // 006DF17C push 0x81A974
    c.ecx = c.esp + 0x28u;  // 006DF181 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006DF18A);  // 006DF185 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006DF18A mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA00u);  // 006DF18F mov eax, [eax+0xA00]
    Push(c, c.eax);  // 006DF195 push eax
    c.ecx = c.esp + 0x28u;  // 006DF196 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006DF19A push ecx
    Push(c, c.ebp);  // 006DF19B push ebp
    W32(c.esp + 0x28u, 0x2u);  // 006DF19C mov dword ptr [esp+0x28], 0x02
    CallAt(c, R32(0x922548u), 0x006DF1AA);  // 006DF1A4 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006DF1AA add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 006DF1AD lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.ebx);  // 006DF1B1 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x006DF1BA);  // 006DF1B5 call 0x0011D640
loc_006DF1BA:
    c.esi = R32(c.esp + 0x10u);  // 006DF1BA mov esi, [esp+0x10]
    Push(c, c.esi);  // 006DF1BE push esi
    CallAt(c, R32(0x922214u), 0x006DF1C5);  // 006DF1BF call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006DF1C5 add esp, 0x04
    if (c.eax == 0) goto loc_006DF38B;  // 006DF1CA jz 0x006DF38B
    Push(c, c.esi);  // 006DF1D0 push esi
    CallAt(c, R32(0x922210u), 0x006DF1D7);  // 006DF1D1 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006DF1D7 add esp, 0x04
    if (c.eax == 0) goto loc_006DF38B;  // 006DF1DC jz 0x006DF38B
    Push(c, 0x81A960u);  // 006DF1E2 push 0x81A960
    c.ecx = c.esp + 0x28u;  // 006DF1E7 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006DF1F0);  // 006DF1EB call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006DF1F0 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA00u);  // 006DF1F6 mov eax, [edx+0xA00]
    Push(c, c.eax);  // 006DF1FC push eax
    c.eax = c.esp + 0x28u;  // 006DF1FD lea eax, [esp+0x28]
    Push(c, c.eax);  // 006DF201 push eax
    Push(c, c.esi);  // 006DF202 push esi
    W32(c.esp + 0x28u, 0x3u);  // 006DF203 mov dword ptr [esp+0x28], 0x03
    CallAt(c, R32(0x922548u), 0x006DF211);  // 006DF20B call [0x00922548]
    c.ecx = c.esp + 0x30u;  // 006DF211 lea ecx, [esp+0x30]
    goto loc_006DF37F;  // 006DF215 jmp 0x006DF37F
loc_006DF21A:
    CallAt(c, R32(0x922214u), 0x006DF220);  // 006DF21A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006DF220 add esp, 0x04
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006DF223 or ebx, 0xFFFFFFFF
    if (c.eax == 0) goto loc_006DF277;  // 006DF228 jz 0x006DF277
    Push(c, c.esi);  // 006DF22A push esi
    CallAt(c, R32(0x922210u), 0x006DF231);  // 006DF22B call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006DF231 add esp, 0x04
    if (c.eax == 0) goto loc_006DF277;  // 006DF236 jz 0x006DF277
    Push(c, 0x81A954u);  // 006DF238 push 0x81A954
    c.ecx = c.esp + 0x28u;  // 006DF23D lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006DF246);  // 006DF241 call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 006DF246 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x9E8u);  // 006DF24C mov eax, [ecx+0x9E8]
    Push(c, c.eax);  // 006DF252 push eax
    c.edx = c.esp + 0x28u;  // 006DF253 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006DF257 push edx
    Push(c, c.esi);  // 006DF258 push esi
    W32(c.esp + 0x28u, 0x4u);  // 006DF259 mov dword ptr [esp+0x28], 0x04
    CallAt(c, R32(0x922548u), 0x006DF267);  // 006DF261 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006DF267 add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 006DF26A lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.ebx);  // 006DF26E mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x006DF277);  // 006DF272 call 0x0011D640
loc_006DF277:
    Push(c, c.edi);  // 006DF277 push edi
    CallAt(c, R32(0x922214u), 0x006DF27E);  // 006DF278 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006DF27E add esp, 0x04
    if (c.eax == 0) goto loc_006DF2D1;  // 006DF283 jz 0x006DF2D1
    Push(c, c.edi);  // 006DF285 push edi
    CallAt(c, R32(0x922210u), 0x006DF28C);  // 006DF286 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006DF28C add esp, 0x04
    if (c.eax == 0) goto loc_006DF2D1;  // 006DF291 jz 0x006DF2D1
    Push(c, 0x7F7238u);  // 006DF293 push 0x7F7238
    c.ecx = c.esp + 0x28u;  // 006DF298 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006DF2A1);  // 006DF29C call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006DF2A1 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9E8u);  // 006DF2A6 mov eax, [eax+0x9E8]
    Push(c, c.eax);  // 006DF2AC push eax
    c.ecx = c.esp + 0x28u;  // 006DF2AD lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006DF2B1 push ecx
    Push(c, c.edi);  // 006DF2B2 push edi
    W32(c.esp + 0x28u, 0x5u);  // 006DF2B3 mov dword ptr [esp+0x28], 0x05
    CallAt(c, R32(0x922548u), 0x006DF2C1);  // 006DF2BB call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006DF2C1 add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 006DF2C4 lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.ebx);  // 006DF2C8 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x006DF2D1);  // 006DF2CC call 0x0011D640
loc_006DF2D1:
    Push(c, c.ebp);  // 006DF2D1 push ebp
    CallAt(c, R32(0x922214u), 0x006DF2D8);  // 006DF2D2 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006DF2D8 add esp, 0x04
    if (c.eax == 0) goto loc_006DF32C;  // 006DF2DD jz 0x006DF32C
    Push(c, c.ebp);  // 006DF2DF push ebp
    CallAt(c, R32(0x922210u), 0x006DF2E6);  // 006DF2E0 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006DF2E6 add esp, 0x04
    if (c.eax == 0) goto loc_006DF32C;  // 006DF2EB jz 0x006DF32C
    Push(c, 0x7F722Cu);  // 006DF2ED push 0x7F722C
    c.ecx = c.esp + 0x28u;  // 006DF2F2 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006DF2FB);  // 006DF2F6 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006DF2FB mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9E8u);  // 006DF301 mov eax, [edx+0x9E8]
    Push(c, c.eax);  // 006DF307 push eax
    c.eax = c.esp + 0x28u;  // 006DF308 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006DF30C push eax
    Push(c, c.ebp);  // 006DF30D push ebp
    W32(c.esp + 0x28u, 0x6u);  // 006DF30E mov dword ptr [esp+0x28], 0x06
    CallAt(c, R32(0x922548u), 0x006DF31C);  // 006DF316 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006DF31C add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 006DF31F lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.ebx);  // 006DF323 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x006DF32C);  // 006DF327 call 0x0011D640
loc_006DF32C:
    c.esi = R32(c.esp + 0x10u);  // 006DF32C mov esi, [esp+0x10]
    Push(c, c.esi);  // 006DF330 push esi
    CallAt(c, R32(0x922214u), 0x006DF337);  // 006DF331 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006DF337 add esp, 0x04
    if (c.eax == 0) goto loc_006DF38B;  // 006DF33C jz 0x006DF38B
    Push(c, c.esi);  // 006DF33E push esi
    CallAt(c, R32(0x922210u), 0x006DF345);  // 006DF33F call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006DF345 add esp, 0x04
    if (c.eax == 0) goto loc_006DF38B;  // 006DF34A jz 0x006DF38B
    Push(c, 0x81A944u);  // 006DF34C push 0x81A944
    c.ecx = c.esp + 0x14u;  // 006DF351 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006DF35A);  // 006DF355 call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 006DF35A mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x990u);  // 006DF360 mov eax, [ecx+0x990]
    Push(c, c.eax);  // 006DF366 push eax
    c.edx = c.esp + 0x14u;  // 006DF367 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006DF36B push edx
    Push(c, c.esi);  // 006DF36C push esi
    W32(c.esp + 0x28u, 0x7u);  // 006DF36D mov dword ptr [esp+0x28], 0x07
    CallAt(c, R32(0x922548u), 0x006DF37B);  // 006DF375 call [0x00922548]
    c.ecx = c.esp + 0x1Cu;  // 006DF37B lea ecx, [esp+0x1C]
loc_006DF37F:
    c.esp = c.esp + 0xCu;  // 006DF37F add esp, 0x0C
    W32(c.esp + 0x1Cu, c.ebx);  // 006DF382 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x006DF38B);  // 006DF386 call 0x0011D640
loc_006DF38B:
    c.ecx = R32(c.esp + 0x14u);  // 006DF38B mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 006DF38F pop edi
    c.esi = Pop(c);  // 006DF390 pop esi
    c.ebp = Pop(c);  // 006DF391 pop ebp
    c.ebx = Pop(c);  // 006DF392 pop ebx
    W32(c.fs_base, c.ecx);  // 006DF393 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006DF39A add esp, 0x10
    return Ret(c);  // 006DF39D ret
}

// BroLvl_mons1_GetPlayerMaxHealthCvar (006DF3A0): calls the script interface's GScr_GetCvarInt ("g_player_maxhealth")
void BroLvl_mons1_GetPlayerMaxHealthCvar(X86Context& c) {
    Push(c, 0x832FF8u);  // 006DF3A0 push 0x832FF8
    CallAt(c, R32(0x9222DCu), 0x006DF3AB);  // 006DF3A5 call [0x009222DC]
    c.ecx = R32(0x922EC0u);  // 006DF3AB mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x4u;  // 006DF3B1 add esp, 0x04
    if (c.eax != c.ecx) {  // 006DF3B6 jz 0x006DF3BC
        if (int32_t(c.eax) > 0) goto loc_006DF3C1;  // 006DF3BA jnle 0x006DF3C1
    }
    c.eax = 0x258u;  // 006DF3BC mov eax, 0x258
loc_006DF3C1:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006DF3C1 cvtsi2ss xmm0, eax
    c.eax = R32(c.esp + 0x4u);  // 006DF3C5 mov eax, [esp+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 006DF3C9 mulss xmm0, [0x0083EB24]
    W32(c.eax, c.xmm[0].u[0]);  // 006DF3D1 movss [eax], xmm0
    return Ret(c);  // 006DF3D5 ret
}

// BroLvl_mons1_SetSentientInt34 (006DF620): calls the script interface's ScrSentient_SetInt_34 (4 times), a tail jump to the script interface's ScrSentient_SetInt_34
void BroLvl_mons1_SetSentientInt34(X86Context& c) {
    c.eax = R32(0x921FDCu);  // 006DF620 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA78u);  // 006DF625 mov ecx, [eax+0xA78]
    Push(c, c.ebx);  // 006DF62B push ebx
    Push(c, c.ecx);  // 006DF62C push ecx
    CallAt(c, R32(0x922214u), 0x006DF633);  // 006DF62D call [0x00922214]
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x10u)));  // 006DF633 mov bl, byte ptr [esp+0x10]
    c.esp = c.esp + 0x4u;  // 006DF637 add esp, 0x04
    if (c.eax != 0) {  // 006DF63C jz 0x006DF657
        c.eax = R32(0x921FDCu);  // 006DF63E mov eax, [0x00921FDC]
        c.ecx = R32(c.eax + 0xA78u);  // 006DF643 mov ecx, [eax+0xA78]
        c.edx = (c.ebx & 0xFF);  // 006DF649 movzx edx, bl
        Push(c, c.edx);  // 006DF64C push edx
        Push(c, c.ecx);  // 006DF64D push ecx
        CallAt(c, R32(0x922E14u), 0x006DF654);  // 006DF64E call [0x00922E14]
        c.esp = c.esp + 0x8u;  // 006DF654 add esp, 0x08
    }
    c.edx = R32(0x921FDCu);  // 006DF657 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9FCu);  // 006DF65D mov eax, [edx+0x9FC]
    Push(c, c.eax);  // 006DF663 push eax
    CallAt(c, R32(0x922214u), 0x006DF66A);  // 006DF664 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006DF66A add esp, 0x04
    if (c.eax != 0) {  // 006DF66F jz 0x006DF68B
        c.edx = R32(0x921FDCu);  // 006DF671 mov edx, [0x00921FDC]
        c.eax = R32(c.edx + 0x9FCu);  // 006DF677 mov eax, [edx+0x9FC]
        c.ecx = (c.ebx & 0xFF);  // 006DF67D movzx ecx, bl
        Push(c, c.ecx);  // 006DF680 push ecx
        Push(c, c.eax);  // 006DF681 push eax
        CallAt(c, R32(0x922E14u), 0x006DF688);  // 006DF682 call [0x00922E14]
        c.esp = c.esp + 0x8u;  // 006DF688 add esp, 0x08
    }
    c.ecx = R32(0x921FDCu);  // 006DF68B mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x938u);  // 006DF691 mov edx, [ecx+0x938]
    Push(c, c.edx);  // 006DF697 push edx
    CallAt(c, R32(0x922214u), 0x006DF69E);  // 006DF698 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006DF69E add esp, 0x04
    if (c.eax != 0) {  // 006DF6A3 jz 0x006DF6BF
        c.ecx = R32(0x921FDCu);  // 006DF6A5 mov ecx, [0x00921FDC]
        c.edx = R32(c.ecx + 0x938u);  // 006DF6AB mov edx, [ecx+0x938]
        c.eax = (c.ebx & 0xFF);  // 006DF6B1 movzx eax, bl
        Push(c, c.eax);  // 006DF6B4 push eax
        Push(c, c.edx);  // 006DF6B5 push edx
        CallAt(c, R32(0x922E14u), 0x006DF6BC);  // 006DF6B6 call [0x00922E14]
        c.esp = c.esp + 0x8u;  // 006DF6BC add esp, 0x08
    }
    c.eax = R32(0x921FDCu);  // 006DF6BF mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x858u);  // 006DF6C4 mov ecx, [eax+0x858]
    Push(c, c.ecx);  // 006DF6CA push ecx
    CallAt(c, R32(0x922214u), 0x006DF6D1);  // 006DF6CB call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006DF6D1 add esp, 0x04
    if (c.eax != 0) {  // 006DF6D6 jz 0x006DF6F1
        c.eax = R32(0x921FDCu);  // 006DF6D8 mov eax, [0x00921FDC]
        c.ecx = R32(c.eax + 0x858u);  // 006DF6DD mov ecx, [eax+0x858]
        c.edx = (c.ebx & 0xFF);  // 006DF6E3 movzx edx, bl
        Push(c, c.edx);  // 006DF6E6 push edx
        Push(c, c.ecx);  // 006DF6E7 push ecx
        CallAt(c, R32(0x922E14u), 0x006DF6EE);  // 006DF6E8 call [0x00922E14]
        c.esp = c.esp + 0x8u;  // 006DF6EE add esp, 0x08
    }
    c.edx = R32(0x921FDCu);  // 006DF6F1 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA60u);  // 006DF6F7 mov eax, [edx+0xA60]
    Push(c, c.eax);  // 006DF6FD push eax
    CallAt(c, R32(0x922214u), 0x006DF704);  // 006DF6FE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006DF704 add esp, 0x04
    if (c.eax != 0) {  // 006DF709 jz 0x006DF729
        c.ecx = (c.ebx & 0xFF);  // 006DF70B movzx ecx, bl
        c.ebx = Pop(c);  // 006DF70E pop ebx
        W32(c.esp + 0x8u, c.ecx);  // 006DF70F mov [esp+0x08], ecx
        c.edx = R32(0x921FDCu);  // 006DF713 mov edx, [0x00921FDC]
        c.eax = R32(c.edx + 0xA60u);  // 006DF719 mov eax, [edx+0xA60]
        W32(c.esp + 0x4u, c.eax);  // 006DF71F mov [esp+0x04], eax
        return Jump(c, R32(0x922E14u));  // 006DF723 jmp [0x00922E14]
    }
    c.ebx = Pop(c);  // 006DF729 pop ebx
    return Ret(c);  // 006DF72A ret
}

// BroLvl_mons1_SwapSquadLodModels (006E1360): calls the script interface's GScr_IsAlive, the script interface's GScr_SetModel ("c_hawkeur1_lod0"), the script interface's GScr_IsAlive, the script interface's GScr_SetModel ("c_brookeur1_lod0"), the script interface's GScr_IsAlive, the script interface's GScr_SetModel ("c_kellyeur1_lod0"), the script interface's GScr_IsAlive, the script interface's GScr_SetModel ("c_schmiteur2_lod0"), the script interface's GScr_IsAlive, the script interface's GScr_SetModel ("c_hawkeur1"), the script interface's GScr_IsAlive, the script interface's GScr_SetModel ("c_brookeur1"), the script interface's GScr_IsAlive, the script interface's GScr_SetModel ("c_kellyeur1"), the script interface's GScr_IsAlive, the script interface's GScr_SetModel ("c_schmiteur2"); in an SEH frame, its script strings released
void BroLvl_mons1_SwapSquadLodModels(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006E1360 push 0xFFFFFFFF
    Push(c, 0x360469u);  // 006E1362 push 0x360469
    c.eax = R32(c.fs_base);  // 006E1367 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E136D push eax
    W32(c.fs_base, c.esp);  // 006E136E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006E1375 push ecx
    c.eax = R32(0x921FDCu);  // 006E1376 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x938u);  // 006E137B mov ecx, [eax+0x938]
    Push(c, c.ebx);  // 006E1381 push ebx
    Push(c, c.ebp);  // 006E1382 push ebp
    c.ebp = R32(c.eax + 0x858u);  // 006E1383 mov ebp, [eax+0x858]
    Push(c, c.esi);  // 006E1389 push esi
    c.esi = R32(c.eax + 0xA78u);  // 006E138A mov esi, [eax+0xA78]
    Push(c, c.edi);  // 006E1390 push edi
    c.edi = R32(c.eax + 0x9FCu);  // 006E1391 mov edi, [eax+0x9FC]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x24u)));  // 006E1397 mov al, byte ptr [esp+0x24]
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x10u, c.ecx);  // 006E139D mov [esp+0x10], ecx
    Push(c, c.esi);  // 006E13A1 push esi
    if (ua == 0) goto loc_006E151A;  // 006E13A2 jz 0x006E151A
    CallAt(c, R32(0x922214u), 0x006E13AE);  // 006E13A8 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E13AE add esp, 0x04
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006E13B1 or ebx, 0xFFFFFFFF
    if (c.eax == 0) goto loc_006E1405;  // 006E13B6 jz 0x006E1405
    Push(c, c.esi);  // 006E13B8 push esi
    CallAt(c, R32(0x922210u), 0x006E13BF);  // 006E13B9 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006E13BF add esp, 0x04
    if (c.eax == 0) goto loc_006E1405;  // 006E13C4 jz 0x006E1405
    Push(c, 0x81A99Cu);  // 006E13C6 push 0x81A99C
    c.ecx = c.esp + 0x28u;  // 006E13CB lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006E13D4);  // 006E13CF call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006E13D4 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x958u);  // 006E13DA mov eax, [edx+0x958]
    Push(c, c.eax);  // 006E13E0 push eax
    c.eax = c.esp + 0x28u;  // 006E13E1 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006E13E5 push eax
    Push(c, c.esi);  // 006E13E6 push esi
    W32(c.esp + 0x28u, 0x0u);  // 006E13E7 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x922548u), 0x006E13F5);  // 006E13EF call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006E13F5 add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 006E13F8 lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.ebx);  // 006E13FC mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x006E1405);  // 006E1400 call 0x0011D640
loc_006E1405:
    Push(c, c.edi);  // 006E1405 push edi
    CallAt(c, R32(0x922214u), 0x006E140C);  // 006E1406 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E140C add esp, 0x04
    if (c.eax == 0) goto loc_006E1460;  // 006E1411 jz 0x006E1460
    Push(c, c.edi);  // 006E1413 push edi
    CallAt(c, R32(0x922210u), 0x006E141A);  // 006E1414 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006E141A add esp, 0x04
    if (c.eax == 0) goto loc_006E1460;  // 006E141F jz 0x006E1460
    Push(c, 0x81A988u);  // 006E1421 push 0x81A988
    c.ecx = c.esp + 0x28u;  // 006E1426 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006E142F);  // 006E142A call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 006E142F mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x958u);  // 006E1435 mov eax, [ecx+0x958]
    Push(c, c.eax);  // 006E143B push eax
    c.edx = c.esp + 0x28u;  // 006E143C lea edx, [esp+0x28]
    Push(c, c.edx);  // 006E1440 push edx
    Push(c, c.edi);  // 006E1441 push edi
    W32(c.esp + 0x28u, 0x1u);  // 006E1442 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x922548u), 0x006E1450);  // 006E144A call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006E1450 add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 006E1453 lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.ebx);  // 006E1457 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x006E1460);  // 006E145B call 0x0011D640
loc_006E1460:
    Push(c, c.ebp);  // 006E1460 push ebp
    CallAt(c, R32(0x922214u), 0x006E1467);  // 006E1461 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E1467 add esp, 0x04
    if (c.eax == 0) goto loc_006E14BA;  // 006E146C jz 0x006E14BA
    Push(c, c.ebp);  // 006E146E push ebp
    CallAt(c, R32(0x922210u), 0x006E1475);  // 006E146F call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006E1475 add esp, 0x04
    if (c.eax == 0) goto loc_006E14BA;  // 006E147A jz 0x006E14BA
    Push(c, 0x81A974u);  // 006E147C push 0x81A974
    c.ecx = c.esp + 0x28u;  // 006E1481 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006E148A);  // 006E1485 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006E148A mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x958u);  // 006E148F mov eax, [eax+0x958]
    Push(c, c.eax);  // 006E1495 push eax
    c.ecx = c.esp + 0x28u;  // 006E1496 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006E149A push ecx
    Push(c, c.ebp);  // 006E149B push ebp
    W32(c.esp + 0x28u, 0x2u);  // 006E149C mov dword ptr [esp+0x28], 0x02
    CallAt(c, R32(0x922548u), 0x006E14AA);  // 006E14A4 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006E14AA add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 006E14AD lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.ebx);  // 006E14B1 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x006E14BA);  // 006E14B5 call 0x0011D640
loc_006E14BA:
    c.esi = R32(c.esp + 0x10u);  // 006E14BA mov esi, [esp+0x10]
    Push(c, c.esi);  // 006E14BE push esi
    CallAt(c, R32(0x922214u), 0x006E14C5);  // 006E14BF call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E14C5 add esp, 0x04
    if (c.eax == 0) goto loc_006E168B;  // 006E14CA jz 0x006E168B
    Push(c, c.esi);  // 006E14D0 push esi
    CallAt(c, R32(0x922210u), 0x006E14D7);  // 006E14D1 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006E14D7 add esp, 0x04
    if (c.eax == 0) goto loc_006E168B;  // 006E14DC jz 0x006E168B
    Push(c, 0x81A960u);  // 006E14E2 push 0x81A960
    c.ecx = c.esp + 0x28u;  // 006E14E7 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006E14F0);  // 006E14EB call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006E14F0 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x958u);  // 006E14F6 mov eax, [edx+0x958]
    Push(c, c.eax);  // 006E14FC push eax
    c.eax = c.esp + 0x28u;  // 006E14FD lea eax, [esp+0x28]
    Push(c, c.eax);  // 006E1501 push eax
    Push(c, c.esi);  // 006E1502 push esi
    W32(c.esp + 0x28u, 0x3u);  // 006E1503 mov dword ptr [esp+0x28], 0x03
    CallAt(c, R32(0x922548u), 0x006E1511);  // 006E150B call [0x00922548]
    c.ecx = c.esp + 0x30u;  // 006E1511 lea ecx, [esp+0x30]
    goto loc_006E167F;  // 006E1515 jmp 0x006E167F
loc_006E151A:
    CallAt(c, R32(0x922214u), 0x006E1520);  // 006E151A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E1520 add esp, 0x04
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006E1523 or ebx, 0xFFFFFFFF
    if (c.eax == 0) goto loc_006E1577;  // 006E1528 jz 0x006E1577
    Push(c, c.esi);  // 006E152A push esi
    CallAt(c, R32(0x922210u), 0x006E1531);  // 006E152B call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006E1531 add esp, 0x04
    if (c.eax == 0) goto loc_006E1577;  // 006E1536 jz 0x006E1577
    Push(c, 0x81A954u);  // 006E1538 push 0x81A954
    c.ecx = c.esp + 0x28u;  // 006E153D lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006E1546);  // 006E1541 call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 006E1546 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x9E8u);  // 006E154C mov eax, [ecx+0x9E8]
    Push(c, c.eax);  // 006E1552 push eax
    c.edx = c.esp + 0x28u;  // 006E1553 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006E1557 push edx
    Push(c, c.esi);  // 006E1558 push esi
    W32(c.esp + 0x28u, 0x4u);  // 006E1559 mov dword ptr [esp+0x28], 0x04
    CallAt(c, R32(0x922548u), 0x006E1567);  // 006E1561 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006E1567 add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 006E156A lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.ebx);  // 006E156E mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x006E1577);  // 006E1572 call 0x0011D640
loc_006E1577:
    Push(c, c.edi);  // 006E1577 push edi
    CallAt(c, R32(0x922214u), 0x006E157E);  // 006E1578 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E157E add esp, 0x04
    if (c.eax == 0) goto loc_006E15D1;  // 006E1583 jz 0x006E15D1
    Push(c, c.edi);  // 006E1585 push edi
    CallAt(c, R32(0x922210u), 0x006E158C);  // 006E1586 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006E158C add esp, 0x04
    if (c.eax == 0) goto loc_006E15D1;  // 006E1591 jz 0x006E15D1
    Push(c, 0x7F7238u);  // 006E1593 push 0x7F7238
    c.ecx = c.esp + 0x28u;  // 006E1598 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006E15A1);  // 006E159C call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006E15A1 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9E8u);  // 006E15A6 mov eax, [eax+0x9E8]
    Push(c, c.eax);  // 006E15AC push eax
    c.ecx = c.esp + 0x28u;  // 006E15AD lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006E15B1 push ecx
    Push(c, c.edi);  // 006E15B2 push edi
    W32(c.esp + 0x28u, 0x5u);  // 006E15B3 mov dword ptr [esp+0x28], 0x05
    CallAt(c, R32(0x922548u), 0x006E15C1);  // 006E15BB call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006E15C1 add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 006E15C4 lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.ebx);  // 006E15C8 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x006E15D1);  // 006E15CC call 0x0011D640
loc_006E15D1:
    Push(c, c.ebp);  // 006E15D1 push ebp
    CallAt(c, R32(0x922214u), 0x006E15D8);  // 006E15D2 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E15D8 add esp, 0x04
    if (c.eax == 0) goto loc_006E162C;  // 006E15DD jz 0x006E162C
    Push(c, c.ebp);  // 006E15DF push ebp
    CallAt(c, R32(0x922210u), 0x006E15E6);  // 006E15E0 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006E15E6 add esp, 0x04
    if (c.eax == 0) goto loc_006E162C;  // 006E15EB jz 0x006E162C
    Push(c, 0x7F722Cu);  // 006E15ED push 0x7F722C
    c.ecx = c.esp + 0x28u;  // 006E15F2 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006E15FB);  // 006E15F6 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006E15FB mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9E8u);  // 006E1601 mov eax, [edx+0x9E8]
    Push(c, c.eax);  // 006E1607 push eax
    c.eax = c.esp + 0x28u;  // 006E1608 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006E160C push eax
    Push(c, c.ebp);  // 006E160D push ebp
    W32(c.esp + 0x28u, 0x6u);  // 006E160E mov dword ptr [esp+0x28], 0x06
    CallAt(c, R32(0x922548u), 0x006E161C);  // 006E1616 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006E161C add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 006E161F lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.ebx);  // 006E1623 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x006E162C);  // 006E1627 call 0x0011D640
loc_006E162C:
    c.esi = R32(c.esp + 0x10u);  // 006E162C mov esi, [esp+0x10]
    Push(c, c.esi);  // 006E1630 push esi
    CallAt(c, R32(0x922214u), 0x006E1637);  // 006E1631 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E1637 add esp, 0x04
    if (c.eax == 0) goto loc_006E168B;  // 006E163C jz 0x006E168B
    Push(c, c.esi);  // 006E163E push esi
    CallAt(c, R32(0x922210u), 0x006E1645);  // 006E163F call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006E1645 add esp, 0x04
    if (c.eax == 0) goto loc_006E168B;  // 006E164A jz 0x006E168B
    Push(c, 0x81A944u);  // 006E164C push 0x81A944
    c.ecx = c.esp + 0x14u;  // 006E1651 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E165A);  // 006E1655 call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 006E165A mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x990u);  // 006E1660 mov eax, [ecx+0x990]
    Push(c, c.eax);  // 006E1666 push eax
    c.edx = c.esp + 0x14u;  // 006E1667 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006E166B push edx
    Push(c, c.esi);  // 006E166C push esi
    W32(c.esp + 0x28u, 0x7u);  // 006E166D mov dword ptr [esp+0x28], 0x07
    CallAt(c, R32(0x922548u), 0x006E167B);  // 006E1675 call [0x00922548]
    c.ecx = c.esp + 0x1Cu;  // 006E167B lea ecx, [esp+0x1C]
loc_006E167F:
    c.esp = c.esp + 0xCu;  // 006E167F add esp, 0x0C
    W32(c.esp + 0x1Cu, c.ebx);  // 006E1682 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x006E168B);  // 006E1686 call 0x0011D640
loc_006E168B:
    c.ecx = R32(c.esp + 0x14u);  // 006E168B mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 006E168F pop edi
    c.esi = Pop(c);  // 006E1690 pop esi
    c.ebp = Pop(c);  // 006E1691 pop ebp
    c.ebx = Pop(c);  // 006E1692 pop ebx
    W32(c.fs_base, c.ecx);  // 006E1693 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006E169A add esp, 0x10
    return Ret(c);  // 006E169D ret
}

// BroLvl_mons1_LocationalTraceSurface (006E16A0): calls the script interface's GScr_LocationalTraceSurface; in an SEH frame, its script strings released
void BroLvl_mons1_LocationalTraceSurface(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006E16A0 push 0xFFFFFFFF
    Push(c, 0x36047Bu);  // 006E16A2 push 0x36047B
    c.eax = R32(c.fs_base);  // 006E16A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E16AD push eax
    W32(c.fs_base, c.esp);  // 006E16AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 006E16B5 sub esp, 0x30
    LoadSS(c, 0, R32(0x922EB8u));  // 006E16B8 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 006E16C0 push esi
    c.esi = 0u;  // 006E16C1 xor esi, esi
    Push(c, c.esi);  // 006E16C3 push esi
    c.ecx = c.esp + 0x34u;  // 006E16C4 lea ecx, [esp+0x34]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006E16C8 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006E16CE movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006E16D4 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.esi);  // 006E16DA mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006E16DE movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006E16E4 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006E16EA movss [esp+0x30], xmm0
    CallAt(c, 0x0011D5D0, 0x006E16F5);  // 006E16F0 call 0x0011D5D0
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 006E16F5 movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EEACu));  // 006E16FB addss xmm0, [0x0083EEAC]
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 006E1703 movss xmm1, dword ptr [esp+0x4C]
    LoadSS(c, 2, R32(c.esp + 0x48u));  // 006E1709 movss xmm2, dword ptr [esp+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB9Cu);  // 006E170F subss xmm0, [0x0083EB9C]
    Push(c, c.esi);  // 006E1717 push esi
    Push(c, c.esi);  // 006E1718 push esi
    c.eax = c.esp + 0xCu;  // 006E1719 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006E171D push eax
    c.ecx = c.esp + 0x54u;  // 006E171E lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 006E1722 push ecx
    c.edx = c.esp + 0x20u;  // 006E1723 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006E1727 push edx
    W32(c.esp + 0x50u, c.esi);  // 006E1728 mov [esp+0x50], esi
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 006E172C movss [esp+0x18], xmm2
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 006E1732 movss [esp+0x1C], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006E1738 movss [esp+0x20], xmm0
    CallAt(c, R32(0x922414u), 0x006E1744);  // 006E173E call [0x00922414]
    c.esi = R32(c.esp + 0x58u);  // 006E1744 mov esi, [esp+0x58]
    c.ecx = R32(c.esp + 0x28u);  // 006E1748 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 006E174C mov edx, [esp+0x2C]
    c.eax = c.esi;  // 006E1750 mov eax, esi
    W32(c.eax, c.ecx);  // 006E1752 mov [eax], ecx
    c.ecx = R32(c.esp + 0x30u);  // 006E1754 mov ecx, [esp+0x30]
    W32(c.eax + 0x4u, c.edx);  // 006E1758 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 006E175B mov [eax+0x08], ecx
    c.esp = c.esp + 0x14u;  // 006E175E add esp, 0x14
    c.ecx = c.esp + 0x30u;  // 006E1761 lea ecx, [esp+0x30]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 006E1765 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E1772);  // 006E176D call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 006E1772 mov ecx, [esp+0x34]
    c.eax = c.esi;  // 006E1776 mov eax, esi
    c.esi = Pop(c);  // 006E1778 pop esi
    W32(c.fs_base, c.ecx);  // 006E1779 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x3Cu;  // 006E1780 add esp, 0x3C
    return Ret(c);  // 006E1783 ret
}

// BroLvl_mons1_DeathEndOrigin (006E2850): calls Scr_EndOnString ("death"), the script interface's ScrEnt_GetOrigin, 0x6DAE00, the script interface's ScrEnt_SetOrigin
void BroLvl_mons1_DeathEndOrigin(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 006E2850 sub esp, 0x0C
    Push(c, c.esi);  // 006E2853 push esi
    c.esi = R32(c.esp + 0x14u);  // 006E2854 mov esi, [esp+0x14]
    Push(c, 0x831F60u);  // 006E2858 push 0x831F60
    Push(c, c.ecx);  // 006E285D push ecx
    c.eax = c.esp;  // 006E285E mov eax, esp
    W32(c.eax, c.esi);  // 006E2860 mov [eax], esi
    CallAt(c, 0x0011D930, 0x006E2867);  // 006E2862 call 0x0011D930
    c.eax = c.esp + 0xCu;  // 006E2867 lea eax, [esp+0x0C]
    Push(c, c.esi);  // 006E286B push esi
    Push(c, c.eax);  // 006E286C push eax
    CallAt(c, R32(0x922B20u), 0x006E2873);  // 006E286D call [0x00922B20]
    c.edx = R32(c.eax);  // 006E2873 mov edx, [eax]
    c.esp = c.esp + 0x4u;  // 006E2875 add esp, 0x04
    c.ecx = c.esp;  // 006E2878 mov ecx, esp
    W32(c.ecx, c.edx);  // 006E287A mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 006E287C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006E287F mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 006E2882 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 006E2885 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 006E2886 mov [ecx+0x08], eax
    c.eax = c.esp;  // 006E2889 mov eax, esp
    c.ecx = c.esp + 0x14u;  // 006E288B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006E288F push ecx
    W32(c.eax, c.esi);  // 006E2890 mov [eax], esi
    CallAt(c, 0x006DAE00, 0x006E2897);  // 006E2892 call 0x006DAE00
    c.ecx = R32(c.eax);  // 006E2897 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 006E2899 add esp, 0x08
    c.edx = c.esp;  // 006E289C mov edx, esp
    W32(c.edx, c.ecx);  // 006E289E mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 006E28A0 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006E28A3 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 006E28A6 mov [edx+0x04], ecx
    Push(c, c.esi);  // 006E28A9 push esi
    W32(c.edx + 0x8u, c.eax);  // 006E28AA mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x006E28B3);  // 006E28AD call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 006E28B3 add esp, 0x10
    c.esi = Pop(c);  // 006E28B6 pop esi
    c.esp = c.esp + 0xCu;  // 006E28B7 add esp, 0x0C
    return Ret(c);  // 006E28BA ret
}

// BroLvl_mons1_DeathEndAliveCheck (006E2BF0): calls Scr_EndOnString ("death"), the script interface's GScr_IsAlive, BroScr_PutGunInHand, the script interface's ScrActor_SetFloat_82c, the script interface's ScrActor_SetInt_7e8, the script interface's ScrSentient_SetInt_30, the script interface's ScrActor_SetFloat_d4, the script interface's ScrEnt_SetHealth, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's GScr_Unlink, ScrCall_ScrEnt_GetTarget, ScrCall_ScrEnt_GetTarget ("targetname"), the script interface's GScr_GetNode, the script interface's GScr_SetGoalPosFromNode, BroScr_IsValidHandle, BroScr_GetNodeRadius, the script interface's ScrSentient_SetFloat_18 (3 times), the script interface's ScrEnt_GetOrigin, the script interface's GScr_SetGoalPos; sets the level object's byte +0x48; in an SEH frame, its script strings released
void BroLvl_mons1_DeathEndAliveCheck(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006E2BF0 push 0xFFFFFFFF
    Push(c, 0x360647u);  // 006E2BF2 push 0x360647
    c.eax = R32(c.fs_base);  // 006E2BF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E2BFD push eax
    W32(c.fs_base, c.esp);  // 006E2BFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 006E2C05 sub esp, 0x24
    Push(c, c.ebx);  // 006E2C08 push ebx
    Push(c, c.esi);  // 006E2C09 push esi
    c.esi = R32(c.esp + 0x3Cu);  // 006E2C0A mov esi, [esp+0x3C]
    Push(c, c.edi);  // 006E2C0E push edi
    Push(c, 0x831F60u);  // 006E2C0F push 0x831F60
    Push(c, c.ecx);  // 006E2C14 push ecx
    c.eax = c.esp;  // 006E2C15 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006E2C17 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 006E2C1B mov [eax], esi
    CallAt(c, 0x0011D930, 0x006E2C22);  // 006E2C1D call 0x0011D930
    Push(c, c.esi);  // 006E2C22 push esi
    CallAt(c, R32(0x922210u), 0x006E2C29);  // 006E2C23 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 006E2C29 add esp, 0x0C
    if (c.eax == 0) goto loc_006E2E3C;  // 006E2C2E jz 0x006E2E3C
    c.eax = 0x7151174u;  // 006E2C34 mov eax, 0x7151174
    Push(c, c.eax);  // 006E2C39 push eax
    Push(c, c.ecx);  // 006E2C3A push ecx
    c.eax = c.esp;  // 006E2C3B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006E2C3D mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 006E2C41 mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x006E2C48);  // 006E2C43 call 0x001AD3F0
    Push(c, 0x495BBA00u);  // 006E2C48 push 0x495BBA00
    Push(c, c.esi);  // 006E2C4D push esi
    CallAt(c, R32(0x922C8Cu), 0x006E2C54);  // 006E2C4E call [0x00922C8C]
    Push(c, 0x0u);  // 006E2C54 push 0x00
    Push(c, c.esi);  // 006E2C56 push esi
    CallAt(c, R32(0x922D14u), 0x006E2C5D);  // 006E2C57 call [0x00922D14]
    Push(c, 0x0u);  // 006E2C5D push 0x00
    Push(c, c.esi);  // 006E2C5F push esi
    CallAt(c, R32(0x922E0Cu), 0x006E2C66);  // 006E2C60 call [0x00922E0C]
    Push(c, 0x3D99999Au);  // 006E2C66 push 0x3D99999A
    Push(c, c.esi);  // 006E2C6B push esi
    CallAt(c, R32(0x922C5Cu), 0x006E2C72);  // 006E2C6C call [0x00922C5C]
    Push(c, 0x64u);  // 006E2C72 push 0x64
    Push(c, c.esi);  // 006E2C74 push esi
    CallAt(c, R32(0x922B94u), 0x006E2C7B);  // 006E2C75 call [0x00922B94]
    Push(c, c.esi);  // 006E2C7B push esi
    CallAt(c, 0x0011DB20, 0x006E2C81);  // 006E2C7C call 0x0011DB20
    c.edi = c.eax;  // 006E2C81 mov edi, eax
    c.esp = c.esp + 0x34u;  // 006E2C83 add esp, 0x34
    if (c.edi == 0) {  // 006E2C88 jnz 0x006E2C8F
        c.edi = 0x922E94u;  // 006E2C8A mov edi, 0x922E94
    }
    Push(c, 0x32BC4Bu);  // 006E2C8F push 0x32BC4B
    c.ecx = c.edi;  // 006E2C94 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x006E2C9B);  // 006E2C96 call 0x0011DB70
    if (c.eax == 0) {  // 006E2C9D jnz 0x006E2CAC
        Push(c, c.eax);  // 006E2C9F push eax
        Push(c, 0x32BC4Bu);  // 006E2CA0 push 0x32BC4B
        c.ecx = c.edi;  // 006E2CA5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x006E2CAC);  // 006E2CA7 call 0x0011EA10
    }
    c.ecx = R32(0x922E84u);  // 006E2CAC mov ecx, [0x00922E84]
    Push(c, 0x922E90u);  // 006E2CB2 push 0x922E90
    Push(c, c.esi);  // 006E2CB7 push esi
    W32(c.eax, c.ecx);  // 006E2CB8 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x006E2CBF);  // 006E2CBA call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006E2CBF add esp, 0x04
    if (c.eax == 0) {  // 006E2CC4 jnz 0x006E2CCB
        c.eax = 0x922E94u;  // 006E2CC6 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 006E2CCB push 0x1B231515
    c.ecx = c.eax;  // 006E2CD0 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006E2CD7);  // 006E2CD2 call 0x00458DA0
    c.ecx = c.eax;  // 006E2CD7 mov ecx, eax
    CallAt(c, 0x0011D600, 0x006E2CDE);  // 006E2CD9 call 0x0011D600
    Push(c, c.esi);  // 006E2CDE push esi
    CallAt(c, R32(0x92250Cu), 0x006E2CE5);  // 006E2CDF call [0x0092250C]
    c.esp = c.esp + 0x4u;  // 006E2CE5 add esp, 0x04
    c.edx = c.esp + 0x10u;  // 006E2CE8 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006E2CEC push edx
    c.ecx = c.esp + 0x44u;  // 006E2CED lea ecx, [esp+0x44]
    CallAt(c, 0x00119E50, 0x006E2CF6);  // 006E2CF1 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x10u;  // 006E2CF9 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006E2CFD setnz bl
    CallAt(c, 0x0011D640, 0x006E2D05);  // 006E2D00 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006E2D07 jz 0x006E2E01
        Push(c, 0x82DDA8u);  // 006E2D0D push 0x82DDA8
        c.ecx = c.esp + 0x14u;  // 006E2D12 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x006E2D1B);  // 006E2D16 call 0x0011EB50
        c.eax = c.esp + 0x14u;  // 006E2D1B lea eax, [esp+0x14]
        Push(c, c.eax);  // 006E2D1F push eax
        c.ecx = c.esp + 0x44u;  // 006E2D20 lea ecx, [esp+0x44]
        W32(c.esp + 0x3Cu, 0x0u);  // 006E2D24 mov dword ptr [esp+0x3C], 0x00
        CallAt(c, 0x00119E50, 0x006E2D31);  // 006E2D2C call 0x00119E50
        Push(c, 0x0u);  // 006E2D31 push 0x00
        Push(c, 0x0u);  // 006E2D33 push 0x00
        c.ecx = c.esp + 0x18u;  // 006E2D35 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 006E2D39 push ecx
        Push(c, c.eax);  // 006E2D3A push eax
        W8(c.esp + 0x48u, uint8_t(0x1u));  // 006E2D3B mov byte ptr [esp+0x48], 0x01
        CallAt(c, R32(0x9221CCu), 0x006E2D46);  // 006E2D40 call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 006E2D46 add esp, 0x10
        ua = c.eax; ub = 0xFFFFFFFFu;
        W32(c.esp + 0xCu, c.eax);  // 006E2D4C mov [esp+0x0C], eax
        if (ua == ub) {  // 006E2D50 jnz 0x006E2D5A
            W32(c.esp + 0xCu, 0x0u);  // 006E2D52 mov dword ptr [esp+0x0C], 0x00
        }
        c.ecx = c.esp + 0x14u;  // 006E2D5A lea ecx, [esp+0x14]
        W8(c.esp + 0x38u, uint8_t(0x0u));  // 006E2D5E mov byte ptr [esp+0x38], 0x00
        CallAt(c, 0x0011D640, 0x006E2D68);  // 006E2D63 call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 006E2D68 lea ecx, [esp+0x10]
        W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 006E2D6C mov dword ptr [esp+0x38], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x006E2D79);  // 006E2D74 call 0x0011D640
        c.eax = R32(c.esp + 0xCu);  // 006E2D79 mov eax, [esp+0x0C]
        if (c.eax == 0) goto loc_006E2E3C;  // 006E2D7F jz 0x006E2E3C
        if (c.eax == 0xFFFFFFFFu) goto loc_006E2E3C;  // 006E2D88 jz 0x006E2E3C
        c.edx = c.esp + 0xCu;  // 006E2D8E lea edx, [esp+0x0C]
        Push(c, c.edx);  // 006E2D92 push edx
        Push(c, c.esi);  // 006E2D93 push esi
        CallAt(c, R32(0x922688u), 0x006E2D9A);  // 006E2D94 call [0x00922688]
        c.eax = R32(c.esp + 0x14u);  // 006E2D9A mov eax, [esp+0x14]
        Push(c, c.eax);  // 006E2D9E push eax
        c.ecx = c.esp + 0x4Cu;  // 006E2D9F lea ecx, [esp+0x4C]
        Push(c, c.ecx);  // 006E2DA3 push ecx
        CallAt(c, 0x0018B200, 0x006E2DA9);  // 006E2DA4 call 0x0018B200
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006E2DA9 mov cl, byte ptr [eax]
        c.esp = c.esp + 0x10u;  // 006E2DAB add esp, 0x10
        if ((c.ecx & 0xFF) != 0) {  // 006E2DB0 jz 0x006E2DE0
            c.edx = R32(c.esp + 0xCu);  // 006E2DB2 mov edx, [esp+0x0C]
            Push(c, c.edx);  // 006E2DB6 push edx
            c.eax = c.esp + 0x44u;  // 006E2DB7 lea eax, [esp+0x44]
            Push(c, c.eax);  // 006E2DBB push eax
            CallAt(c, 0x0018B1E0, 0x006E2DC1);  // 006E2DBC call 0x0018B1E0
            c.ecx = R32(c.eax);  // 006E2DC1 mov ecx, [eax]
            Push(c, c.ecx);  // 006E2DC3 push ecx
            Push(c, c.esi);  // 006E2DC4 push esi
            CallAt(c, R32(0x922DF4u), 0x006E2DCB);  // 006E2DC5 call [0x00922DF4]
            c.esp = c.esp + 0x10u;  // 006E2DCB add esp, 0x10
            c.ecx = R32(c.esp + 0x30u);  // 006E2DCE mov ecx, [esp+0x30]
            W32(c.fs_base, c.ecx);  // 006E2DD2 mov fs:[0x00000000], ecx
            c.edi = Pop(c);  // 006E2DD9 pop edi
            c.esi = Pop(c);  // 006E2DDA pop esi
            c.ebx = Pop(c);  // 006E2DDB pop ebx
            c.esp = c.esp + 0x30u;  // 006E2DDC add esp, 0x30
            return Ret(c);  // 006E2DDF ret
        }
        Push(c, 0x43000000u);  // 006E2DE0 push 0x43000000
        Push(c, c.esi);  // 006E2DE5 push esi
        CallAt(c, R32(0x922DF4u), 0x006E2DEC);  // 006E2DE6 call [0x00922DF4]
        c.esp = c.esp + 0x8u;  // 006E2DEC add esp, 0x08
        c.ecx = R32(c.esp + 0x30u);  // 006E2DEF mov ecx, [esp+0x30]
        W32(c.fs_base, c.ecx);  // 006E2DF3 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 006E2DFA pop edi
        c.esi = Pop(c);  // 006E2DFB pop esi
        c.ebx = Pop(c);  // 006E2DFC pop ebx
        c.esp = c.esp + 0x30u;  // 006E2DFD add esp, 0x30
        return Ret(c);  // 006E2E00 ret
    }
    Push(c, 0x43800000u);  // 006E2E01 push 0x43800000
    Push(c, c.esi);  // 006E2E06 push esi
    CallAt(c, R32(0x922DF4u), 0x006E2E0D);  // 006E2E07 call [0x00922DF4]
    c.edx = c.esp + 0x2Cu;  // 006E2E0D lea edx, [esp+0x2C]
    Push(c, c.esi);  // 006E2E11 push esi
    Push(c, c.edx);  // 006E2E12 push edx
    CallAt(c, R32(0x922B20u), 0x006E2E19);  // 006E2E13 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006E2E19 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 006E2E1B mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 006E2E1F mov edx, [eax+0x04]
    c.ecx = c.esp + 0x28u;  // 006E2E22 lea ecx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.edx);  // 006E2E26 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 006E2E2A mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006E2E2D push ecx
    Push(c, c.esi);  // 006E2E2E push esi
    W32(c.esp + 0x38u, c.eax);  // 006E2E2F mov [esp+0x38], eax
    CallAt(c, R32(0x922684u), 0x006E2E39);  // 006E2E33 call [0x00922684]
    c.esp = c.esp + 0x18u;  // 006E2E39 add esp, 0x18
loc_006E2E3C:
    c.ecx = R32(c.esp + 0x30u);  // 006E2E3C mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 006E2E40 pop edi
    c.esi = Pop(c);  // 006E2E41 pop esi
    W32(c.fs_base, c.ecx);  // 006E2E42 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006E2E49 pop ebx
    c.esp = c.esp + 0x30u;  // 006E2E4A add esp, 0x30
    return Ret(c);  // 006E2E4D ret
}

// BroLvl_mons1_SwapSquadLodModels_3 (006E3C40): calls the script interface's GScr_IsAlive, the script interface's GScr_SetModel ("c_hawkeur1_lod0"), the script interface's GScr_IsAlive, the script interface's GScr_SetModel ("c_brookeur1_lod0"), the script interface's GScr_IsAlive, the script interface's GScr_SetModel ("c_kellyeur1_lod0"), the script interface's GScr_IsAlive, the script interface's GScr_SetModel ("c_schmiteur2_lod0"), the script interface's GScr_IsAlive, the script interface's GScr_SetModel ("c_hawkeur1"), the script interface's GScr_IsAlive, the script interface's GScr_SetModel ("c_brookeur1"), the script interface's GScr_IsAlive, the script interface's GScr_SetModel ("c_kellyeur1"), the script interface's GScr_IsAlive, the script interface's GScr_SetModel ("c_schmiteur2"); in an SEH frame, its script strings released
void BroLvl_mons1_SwapSquadLodModels_3(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006E3C40 push 0xFFFFFFFF
    Push(c, 0x3607F1u);  // 006E3C42 push 0x3607F1
    c.eax = R32(c.fs_base);  // 006E3C47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E3C4D push eax
    W32(c.fs_base, c.esp);  // 006E3C4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006E3C55 push ecx
    c.eax = R32(0x921FDCu);  // 006E3C56 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x938u);  // 006E3C5B mov ecx, [eax+0x938]
    Push(c, c.ebx);  // 006E3C61 push ebx
    Push(c, c.ebp);  // 006E3C62 push ebp
    c.ebp = R32(c.eax + 0x858u);  // 006E3C63 mov ebp, [eax+0x858]
    Push(c, c.esi);  // 006E3C69 push esi
    c.esi = R32(c.eax + 0xA78u);  // 006E3C6A mov esi, [eax+0xA78]
    Push(c, c.edi);  // 006E3C70 push edi
    c.edi = R32(c.eax + 0x9FCu);  // 006E3C71 mov edi, [eax+0x9FC]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x24u)));  // 006E3C77 mov al, byte ptr [esp+0x24]
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x10u, c.ecx);  // 006E3C7D mov [esp+0x10], ecx
    Push(c, c.esi);  // 006E3C81 push esi
    if (ua == 0) goto loc_006E3DFA;  // 006E3C82 jz 0x006E3DFA
    CallAt(c, R32(0x922214u), 0x006E3C8E);  // 006E3C88 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E3C8E add esp, 0x04
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006E3C91 or ebx, 0xFFFFFFFF
    if (c.eax == 0) goto loc_006E3CE5;  // 006E3C96 jz 0x006E3CE5
    Push(c, c.esi);  // 006E3C98 push esi
    CallAt(c, R32(0x922210u), 0x006E3C9F);  // 006E3C99 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006E3C9F add esp, 0x04
    if (c.eax == 0) goto loc_006E3CE5;  // 006E3CA4 jz 0x006E3CE5
    Push(c, 0x81A99Cu);  // 006E3CA6 push 0x81A99C
    c.ecx = c.esp + 0x28u;  // 006E3CAB lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006E3CB4);  // 006E3CAF call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006E3CB4 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9D0u);  // 006E3CBA mov eax, [edx+0x9D0]
    Push(c, c.eax);  // 006E3CC0 push eax
    c.eax = c.esp + 0x28u;  // 006E3CC1 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006E3CC5 push eax
    Push(c, c.esi);  // 006E3CC6 push esi
    W32(c.esp + 0x28u, 0x0u);  // 006E3CC7 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x922548u), 0x006E3CD5);  // 006E3CCF call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006E3CD5 add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 006E3CD8 lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.ebx);  // 006E3CDC mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x006E3CE5);  // 006E3CE0 call 0x0011D640
loc_006E3CE5:
    Push(c, c.edi);  // 006E3CE5 push edi
    CallAt(c, R32(0x922214u), 0x006E3CEC);  // 006E3CE6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E3CEC add esp, 0x04
    if (c.eax == 0) goto loc_006E3D40;  // 006E3CF1 jz 0x006E3D40
    Push(c, c.edi);  // 006E3CF3 push edi
    CallAt(c, R32(0x922210u), 0x006E3CFA);  // 006E3CF4 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006E3CFA add esp, 0x04
    if (c.eax == 0) goto loc_006E3D40;  // 006E3CFF jz 0x006E3D40
    Push(c, 0x81A988u);  // 006E3D01 push 0x81A988
    c.ecx = c.esp + 0x28u;  // 006E3D06 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006E3D0F);  // 006E3D0A call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 006E3D0F mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x9D0u);  // 006E3D15 mov eax, [ecx+0x9D0]
    Push(c, c.eax);  // 006E3D1B push eax
    c.edx = c.esp + 0x28u;  // 006E3D1C lea edx, [esp+0x28]
    Push(c, c.edx);  // 006E3D20 push edx
    Push(c, c.edi);  // 006E3D21 push edi
    W32(c.esp + 0x28u, 0x1u);  // 006E3D22 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x922548u), 0x006E3D30);  // 006E3D2A call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006E3D30 add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 006E3D33 lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.ebx);  // 006E3D37 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x006E3D40);  // 006E3D3B call 0x0011D640
loc_006E3D40:
    Push(c, c.ebp);  // 006E3D40 push ebp
    CallAt(c, R32(0x922214u), 0x006E3D47);  // 006E3D41 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E3D47 add esp, 0x04
    if (c.eax == 0) goto loc_006E3D9A;  // 006E3D4C jz 0x006E3D9A
    Push(c, c.ebp);  // 006E3D4E push ebp
    CallAt(c, R32(0x922210u), 0x006E3D55);  // 006E3D4F call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006E3D55 add esp, 0x04
    if (c.eax == 0) goto loc_006E3D9A;  // 006E3D5A jz 0x006E3D9A
    Push(c, 0x81A974u);  // 006E3D5C push 0x81A974
    c.ecx = c.esp + 0x28u;  // 006E3D61 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006E3D6A);  // 006E3D65 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006E3D6A mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9D0u);  // 006E3D6F mov eax, [eax+0x9D0]
    Push(c, c.eax);  // 006E3D75 push eax
    c.ecx = c.esp + 0x28u;  // 006E3D76 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006E3D7A push ecx
    Push(c, c.ebp);  // 006E3D7B push ebp
    W32(c.esp + 0x28u, 0x2u);  // 006E3D7C mov dword ptr [esp+0x28], 0x02
    CallAt(c, R32(0x922548u), 0x006E3D8A);  // 006E3D84 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006E3D8A add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 006E3D8D lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.ebx);  // 006E3D91 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x006E3D9A);  // 006E3D95 call 0x0011D640
loc_006E3D9A:
    c.esi = R32(c.esp + 0x10u);  // 006E3D9A mov esi, [esp+0x10]
    Push(c, c.esi);  // 006E3D9E push esi
    CallAt(c, R32(0x922214u), 0x006E3DA5);  // 006E3D9F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E3DA5 add esp, 0x04
    if (c.eax == 0) goto loc_006E3F6B;  // 006E3DAA jz 0x006E3F6B
    Push(c, c.esi);  // 006E3DB0 push esi
    CallAt(c, R32(0x922210u), 0x006E3DB7);  // 006E3DB1 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006E3DB7 add esp, 0x04
    if (c.eax == 0) goto loc_006E3F6B;  // 006E3DBC jz 0x006E3F6B
    Push(c, 0x81A960u);  // 006E3DC2 push 0x81A960
    c.ecx = c.esp + 0x28u;  // 006E3DC7 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006E3DD0);  // 006E3DCB call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006E3DD0 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9D0u);  // 006E3DD6 mov eax, [edx+0x9D0]
    Push(c, c.eax);  // 006E3DDC push eax
    c.eax = c.esp + 0x28u;  // 006E3DDD lea eax, [esp+0x28]
    Push(c, c.eax);  // 006E3DE1 push eax
    Push(c, c.esi);  // 006E3DE2 push esi
    W32(c.esp + 0x28u, 0x3u);  // 006E3DE3 mov dword ptr [esp+0x28], 0x03
    CallAt(c, R32(0x922548u), 0x006E3DF1);  // 006E3DEB call [0x00922548]
    c.ecx = c.esp + 0x30u;  // 006E3DF1 lea ecx, [esp+0x30]
    goto loc_006E3F5F;  // 006E3DF5 jmp 0x006E3F5F
loc_006E3DFA:
    CallAt(c, R32(0x922214u), 0x006E3E00);  // 006E3DFA call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E3E00 add esp, 0x04
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006E3E03 or ebx, 0xFFFFFFFF
    if (c.eax == 0) goto loc_006E3E57;  // 006E3E08 jz 0x006E3E57
    Push(c, c.esi);  // 006E3E0A push esi
    CallAt(c, R32(0x922210u), 0x006E3E11);  // 006E3E0B call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006E3E11 add esp, 0x04
    if (c.eax == 0) goto loc_006E3E57;  // 006E3E16 jz 0x006E3E57
    Push(c, 0x81A954u);  // 006E3E18 push 0x81A954
    c.ecx = c.esp + 0x28u;  // 006E3E1D lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006E3E26);  // 006E3E21 call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 006E3E26 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x9E8u);  // 006E3E2C mov eax, [ecx+0x9E8]
    Push(c, c.eax);  // 006E3E32 push eax
    c.edx = c.esp + 0x28u;  // 006E3E33 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006E3E37 push edx
    Push(c, c.esi);  // 006E3E38 push esi
    W32(c.esp + 0x28u, 0x4u);  // 006E3E39 mov dword ptr [esp+0x28], 0x04
    CallAt(c, R32(0x922548u), 0x006E3E47);  // 006E3E41 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006E3E47 add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 006E3E4A lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.ebx);  // 006E3E4E mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x006E3E57);  // 006E3E52 call 0x0011D640
loc_006E3E57:
    Push(c, c.edi);  // 006E3E57 push edi
    CallAt(c, R32(0x922214u), 0x006E3E5E);  // 006E3E58 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E3E5E add esp, 0x04
    if (c.eax == 0) goto loc_006E3EB1;  // 006E3E63 jz 0x006E3EB1
    Push(c, c.edi);  // 006E3E65 push edi
    CallAt(c, R32(0x922210u), 0x006E3E6C);  // 006E3E66 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006E3E6C add esp, 0x04
    if (c.eax == 0) goto loc_006E3EB1;  // 006E3E71 jz 0x006E3EB1
    Push(c, 0x7F7238u);  // 006E3E73 push 0x7F7238
    c.ecx = c.esp + 0x28u;  // 006E3E78 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006E3E81);  // 006E3E7C call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006E3E81 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9E8u);  // 006E3E86 mov eax, [eax+0x9E8]
    Push(c, c.eax);  // 006E3E8C push eax
    c.ecx = c.esp + 0x28u;  // 006E3E8D lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006E3E91 push ecx
    Push(c, c.edi);  // 006E3E92 push edi
    W32(c.esp + 0x28u, 0x5u);  // 006E3E93 mov dword ptr [esp+0x28], 0x05
    CallAt(c, R32(0x922548u), 0x006E3EA1);  // 006E3E9B call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006E3EA1 add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 006E3EA4 lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.ebx);  // 006E3EA8 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x006E3EB1);  // 006E3EAC call 0x0011D640
loc_006E3EB1:
    Push(c, c.ebp);  // 006E3EB1 push ebp
    CallAt(c, R32(0x922214u), 0x006E3EB8);  // 006E3EB2 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E3EB8 add esp, 0x04
    if (c.eax == 0) goto loc_006E3F0C;  // 006E3EBD jz 0x006E3F0C
    Push(c, c.ebp);  // 006E3EBF push ebp
    CallAt(c, R32(0x922210u), 0x006E3EC6);  // 006E3EC0 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006E3EC6 add esp, 0x04
    if (c.eax == 0) goto loc_006E3F0C;  // 006E3ECB jz 0x006E3F0C
    Push(c, 0x7F722Cu);  // 006E3ECD push 0x7F722C
    c.ecx = c.esp + 0x28u;  // 006E3ED2 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006E3EDB);  // 006E3ED6 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006E3EDB mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9E8u);  // 006E3EE1 mov eax, [edx+0x9E8]
    Push(c, c.eax);  // 006E3EE7 push eax
    c.eax = c.esp + 0x28u;  // 006E3EE8 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006E3EEC push eax
    Push(c, c.ebp);  // 006E3EED push ebp
    W32(c.esp + 0x28u, 0x6u);  // 006E3EEE mov dword ptr [esp+0x28], 0x06
    CallAt(c, R32(0x922548u), 0x006E3EFC);  // 006E3EF6 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006E3EFC add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 006E3EFF lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.ebx);  // 006E3F03 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x006E3F0C);  // 006E3F07 call 0x0011D640
loc_006E3F0C:
    c.esi = R32(c.esp + 0x10u);  // 006E3F0C mov esi, [esp+0x10]
    Push(c, c.esi);  // 006E3F10 push esi
    CallAt(c, R32(0x922214u), 0x006E3F17);  // 006E3F11 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E3F17 add esp, 0x04
    if (c.eax == 0) goto loc_006E3F6B;  // 006E3F1C jz 0x006E3F6B
    Push(c, c.esi);  // 006E3F1E push esi
    CallAt(c, R32(0x922210u), 0x006E3F25);  // 006E3F1F call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006E3F25 add esp, 0x04
    if (c.eax == 0) goto loc_006E3F6B;  // 006E3F2A jz 0x006E3F6B
    Push(c, 0x81A944u);  // 006E3F2C push 0x81A944
    c.ecx = c.esp + 0x14u;  // 006E3F31 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E3F3A);  // 006E3F35 call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 006E3F3A mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x990u);  // 006E3F40 mov eax, [ecx+0x990]
    Push(c, c.eax);  // 006E3F46 push eax
    c.edx = c.esp + 0x14u;  // 006E3F47 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006E3F4B push edx
    Push(c, c.esi);  // 006E3F4C push esi
    W32(c.esp + 0x28u, 0x7u);  // 006E3F4D mov dword ptr [esp+0x28], 0x07
    CallAt(c, R32(0x922548u), 0x006E3F5B);  // 006E3F55 call [0x00922548]
    c.ecx = c.esp + 0x1Cu;  // 006E3F5B lea ecx, [esp+0x1C]
loc_006E3F5F:
    c.esp = c.esp + 0xCu;  // 006E3F5F add esp, 0x0C
    W32(c.esp + 0x1Cu, c.ebx);  // 006E3F62 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x006E3F6B);  // 006E3F66 call 0x0011D640
loc_006E3F6B:
    c.ecx = R32(c.esp + 0x14u);  // 006E3F6B mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 006E3F6F pop edi
    c.esi = Pop(c);  // 006E3F70 pop esi
    c.ebp = Pop(c);  // 006E3F71 pop ebp
    c.ebx = Pop(c);  // 006E3F72 pop ebx
    W32(c.fs_base, c.ecx);  // 006E3F73 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006E3F7A add esp, 0x10
    return Ret(c);  // 006E3F7D ret
}

// BroLvl_mons1_MuzzleFlashUntilDeath (006E4030): calls Scr_EndOnString ("death"), the script interface's GScr_GetTagOrigin ("tag_flash"), the script interface's Scr_Distance, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_IsAlive, the script interface's ScrEnt_GetOrigin, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_DoDamage, ScrCall_GScr_GetEntScriptObject_2; in an SEH frame, its script strings released
void BroLvl_mons1_MuzzleFlashUntilDeath(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006E4030 push 0xFFFFFFFF
    Push(c, 0x360815u);  // 006E4032 push 0x360815
    c.eax = R32(c.fs_base);  // 006E4037 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E403D push eax
    W32(c.fs_base, c.esp);  // 006E403E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 006E4045 sub esp, 0x38
    Push(c, c.esi);  // 006E4048 push esi
    Push(c, 0x831F60u);  // 006E4049 push 0x831F60
    Push(c, c.ecx);  // 006E404E push ecx
    c.ecx = R32(c.esp + 0x54u);  // 006E404F mov ecx, [esp+0x54]
    c.eax = c.esp;  // 006E4053 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006E4055 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 006E4059 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x006E4060);  // 006E405B call 0x0011D930
    c.esp = c.esp + 0x8u;  // 006E4060 add esp, 0x08
    Push(c, 0x8389C0u);  // 006E4063 push 0x8389C0
    c.ecx = c.esp + 0x8u;  // 006E4068 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006E4071);  // 006E406C call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 006E4071 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x4Cu);  // 006E4079 mov ecx, [esp+0x4C]
    c.edx = c.esp + 0x4u;  // 006E407D lea edx, [esp+0x04]
    Push(c, c.edx);  // 006E4081 push edx
    c.eax = c.esp + 0x10u;  // 006E4082 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006E4086 push eax
    Push(c, c.ecx);  // 006E4087 push ecx
    W32(c.esp + 0x50u, 0x0u);  // 006E4088 mov dword ptr [esp+0x50], 0x00
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006E4090 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006E4096 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006E409C movss [esp+0x20], xmm0
    CallAt(c, R32(0x92261Cu), 0x006E40A8);  // 006E40A2 call [0x0092261C]
    c.edx = R32(c.esp + 0x18u);  // 006E40A8 mov edx, [esp+0x18]
    c.eax = R32(c.esp + 0x1Cu);  // 006E40AC mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 006E40B0 mov ecx, [esp+0x20]
    W32(c.esp + 0x24u, c.edx);  // 006E40B4 mov [esp+0x24], edx
    c.edx = c.esp + 0x5Cu;  // 006E40B8 lea edx, [esp+0x5C]
    W32(c.esp + 0x28u, c.eax);  // 006E40BC mov [esp+0x28], eax
    Push(c, c.edx);  // 006E40C0 push edx
    c.eax = c.esp + 0x28u;  // 006E40C1 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006E40C5 push eax
    W32(c.esp + 0x34u, c.ecx);  // 006E40C6 mov [esp+0x34], ecx
    CallAt(c, R32(0x922268u), 0x006E40D0);  // 006E40CA call [0x00922268]
    c.esp = c.esp + 0x14u;  // 006E40D0 add esp, 0x14
    FstpF(c, c.esp + 0x8u);  // 006E40D3 fstp [esp+0x08]
    c.ecx = c.esp + 0x4u;  // 006E40D7 lea ecx, [esp+0x04]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 006E40DB mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E40E8);  // 006E40E3 call 0x0011D640
    c.ecx = R32(c.esp + 0x4Cu);  // 006E40E8 mov ecx, [esp+0x4C]
    Push(c, c.ecx);  // 006E40EC push ecx
    CallAt(c, 0x0011DB20, 0x006E40F2);  // 006E40ED call 0x0011DB20
    c.esi = c.eax;  // 006E40F2 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E40F4 add esp, 0x04
    if (c.esi == 0) {  // 006E40F9 jnz 0x006E4100
        c.esi = 0x922E94u;  // 006E40FB mov esi, 0x922E94
    }
    Push(c, 0x9EA0B5F9u);  // 006E4100 push 0x9EA0B5F9
    c.ecx = c.esi;  // 006E4105 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E410C);  // 006E4107 call 0x0011DB70
    if (c.eax == 0) {  // 006E410E jnz 0x006E412F
        LoadSS(c, 0, R32(0x922EACu));  // 006E4110 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 006E4118 movss [esp+0x04], xmm0
        c.edx = R32(c.esp + 0x4u);  // 006E411E mov edx, [esp+0x04]
        Push(c, c.edx);  // 006E4122 push edx
        Push(c, 0x9EA0B5F9u);  // 006E4123 push 0x9EA0B5F9
        c.ecx = c.esi;  // 006E4128 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E412F);  // 006E412A call 0x0011EA10
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 006E412F movss xmm0, dword ptr [esp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.eax);  // 006E4135 divss xmm0, [eax]
    c.eax = R32(c.esp + 0x4Cu);  // 006E4139 mov eax, [esp+0x4C]
    Push(c, c.eax);  // 006E413D push eax
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 006E413E movss [esp+0x08], xmm0
    CallAt(c, 0x0011DB20, 0x006E4149);  // 006E4144 call 0x0011DB20
    c.esi = c.eax;  // 006E4149 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E414B add esp, 0x04
    if (c.esi == 0) {  // 006E4150 jnz 0x006E4157
        c.esi = 0x922E94u;  // 006E4152 mov esi, 0x922E94
    }
    Push(c, 0x5F27F1A7u);  // 006E4157 push 0x5F27F1A7
    c.ecx = c.esi;  // 006E415C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E4163);  // 006E415E call 0x0011DB70
    if (c.eax == 0) {  // 006E4165 jnz 0x006E4186
        LoadSS(c, 0, R32(0x922EACu));  // 006E4167 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 006E416F movss [esp+0x08], xmm0
        c.ecx = R32(c.esp + 0x8u);  // 006E4175 mov ecx, [esp+0x08]
        Push(c, c.ecx);  // 006E4179 push ecx
        Push(c, 0x5F27F1A7u);  // 006E417A push 0x5F27F1A7
        c.ecx = c.esi;  // 006E417F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E4186);  // 006E4181 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 006E4186 mov eax, [eax]
    c.edx = R32(c.esp + 0x4u);  // 006E4188 mov edx, [esp+0x04]
    c.ecx = R32(c.esp + 0x4Cu);  // 006E418C mov ecx, [esp+0x4C]
    W32(c.esp + 0x8u, c.eax);  // 006E4190 mov [esp+0x08], eax
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 006E4194 movss xmm0, dword ptr [esp+0x08]
    W32(c.esp + 0x4u, c.edx);  // 006E419A mov [esp+0x04], edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x4u));  // 006E419E mulss xmm0, [esp+0x04]
    Push(c, c.ecx);  // 006E41A4 push ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006E41A5 movss [esp+0x0C], xmm0
    CallAt(c, 0x0011DB20, 0x006E41B0);  // 006E41AB call 0x0011DB20
    c.esi = c.eax;  // 006E41B0 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E41B2 add esp, 0x04
    if (c.esi == 0) {  // 006E41B7 jnz 0x006E41BE
        c.esi = 0x922E94u;  // 006E41B9 mov esi, 0x922E94
    }
    Push(c, 0xF866EE80u);  // 006E41BE push 0xF866EE80
    c.ecx = c.esi;  // 006E41C3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E41CA);  // 006E41C5 call 0x0011DB70
    if (c.eax == 0) {  // 006E41CC jnz 0x006E41DB
        Push(c, c.eax);  // 006E41CE push eax
        Push(c, 0xF866EE80u);  // 006E41CF push 0xF866EE80
        c.ecx = c.esi;  // 006E41D4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E41DB);  // 006E41D6 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 006E41DB mov eax, [eax]
    Push(c, c.eax);  // 006E41DD push eax
    CallAt(c, R32(0x922210u), 0x006E41E4);  // 006E41DE call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006E41E4 add esp, 0x04
    if (c.eax != 0) {  // 006E41E9 jz 0x006E426A
        c.edx = R32(c.esp + 0x4Cu);  // 006E41EB mov edx, [esp+0x4C]
        Push(c, c.edx);  // 006E41EF push edx
        c.eax = c.esp + 0x34u;  // 006E41F0 lea eax, [esp+0x34]
        Push(c, c.eax);  // 006E41F4 push eax
        CallAt(c, R32(0x922B20u), 0x006E41FB);  // 006E41F5 call [0x00922B20]
        c.ecx = R32(c.eax);  // 006E41FB mov ecx, [eax]
        W32(c.esp + 0x2Cu, c.ecx);  // 006E41FD mov [esp+0x2C], ecx
        c.edx = R32(c.eax + 0x4u);  // 006E4201 mov edx, [eax+0x04]
        c.ecx = R32(c.esp + 0x54u);  // 006E4204 mov ecx, [esp+0x54]
        W32(c.esp + 0x30u, c.edx);  // 006E4208 mov [esp+0x30], edx
        c.eax = R32(c.eax + 0x8u);  // 006E420C mov eax, [eax+0x08]
        Push(c, c.ecx);  // 006E420F push ecx
        W32(c.esp + 0x38u, c.eax);  // 006E4210 mov [esp+0x38], eax
        CallAt(c, 0x0011DB20, 0x006E4219);  // 006E4214 call 0x0011DB20
        c.esi = c.eax;  // 006E4219 mov esi, eax
        c.esp = c.esp + 0xCu;  // 006E421B add esp, 0x0C
        if (c.esi == 0) {  // 006E4220 jnz 0x006E4227
            c.esi = 0x922E94u;  // 006E4222 mov esi, 0x922E94
        }
        Push(c, 0xF866EE80u);  // 006E4227 push 0xF866EE80
        c.ecx = c.esi;  // 006E422C mov ecx, esi
        CallAt(c, 0x0011DB70, 0x006E4233);  // 006E422E call 0x0011DB70
        if (c.eax == 0) {  // 006E4235 jnz 0x006E4244
            Push(c, c.eax);  // 006E4237 push eax
            Push(c, 0xF866EE80u);  // 006E4238 push 0xF866EE80
            c.ecx = c.esi;  // 006E423D mov ecx, esi
            CallAt(c, 0x0011EA10, 0x006E4244);  // 006E423F call 0x0011EA10
        }
        c.ecx = R32(c.esp + 0x8u);  // 006E4244 mov ecx, [esp+0x08]
        c.edx = c.esp + 0x24u;  // 006E4248 lea edx, [esp+0x24]
        Push(c, c.edx);  // 006E424C push edx
        c.edx = R32(c.eax);  // 006E424D mov edx, [eax]
        Push(c, c.ecx);  // 006E424F push ecx
        Push(c, c.edx);  // 006E4250 push edx
        CallAt(c, R32(0x922558u), 0x006E4257);  // 006E4251 call [0x00922558]
        c.esp = c.esp + 0xCu;  // 006E4257 add esp, 0x0C
        c.ecx = R32(c.esp + 0x3Cu);  // 006E425A mov ecx, [esp+0x3C]
        W32(c.fs_base, c.ecx);  // 006E425E mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 006E4265 pop esi
        c.esp = c.esp + 0x44u;  // 006E4266 add esp, 0x44
        return Ret(c);  // 006E4269 ret
    }
    Push(c, 0xF866EE80u);  // 006E426A push 0xF866EE80
    c.ecx = c.esp + 0x50u;  // 006E426F lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB30, 0x006E4278);  // 006E4273 call 0x0011EB30
    c.ecx = R32(c.esp + 0x3Cu);  // 006E4278 mov ecx, [esp+0x3C]
    W32(c.fs_base, c.ecx);  // 006E427C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006E4283 pop esi
    c.esp = c.esp + 0x44u;  // 006E4284 add esp, 0x44
    return Ret(c);  // 006E4287 ret
}

// BroLvl_mons1_DeathEndKeyTable (006E4290): calls Scr_EndOnString ("death"), ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_RandomFloatRange
void BroLvl_mons1_DeathEndKeyTable(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x34u;  // 006E4290 sub esp, 0x34
    Push(c, c.esi);  // 006E4293 push esi
    Push(c, c.edi);  // 006E4294 push edi
    c.edi = R32(c.esp + 0x44u);  // 006E4295 mov edi, [esp+0x44]
    Push(c, 0x831F60u);  // 006E4299 push 0x831F60
    Push(c, c.ecx);  // 006E429E push ecx
    c.eax = c.esp;  // 006E429F mov eax, esp
    W32(c.eax, c.edi);  // 006E42A1 mov [eax], edi
    CallAt(c, 0x0011D930, 0x006E42A8);  // 006E42A3 call 0x0011D930
    Push(c, c.edi);  // 006E42A8 push edi
    CallAt(c, 0x0011DB20, 0x006E42AE);  // 006E42A9 call 0x0011DB20
    c.esi = c.eax;  // 006E42AE mov esi, eax
    c.esp = c.esp + 0xCu;  // 006E42B0 add esp, 0x0C
    if (c.esi == 0) {  // 006E42B5 jnz 0x006E42BC
        c.esi = 0x922E94u;  // 006E42B7 mov esi, 0x922E94
    }
    Push(c, 0xF866EE80u);  // 006E42BC push 0xF866EE80
    c.ecx = c.esi;  // 006E42C1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E42C8);  // 006E42C3 call 0x0011DB70
    if (c.eax == 0) {  // 006E42CA jnz 0x006E42E1
        W32(c.esp + 0x44u, c.eax);  // 006E42CC mov [esp+0x44], eax
        c.eax = c.esp + 0x44u;  // 006E42D0 lea eax, [esp+0x44]
        Push(c, c.eax);  // 006E42D4 push eax
        Push(c, 0xF866EE80u);  // 006E42D5 push 0xF866EE80
        c.ecx = c.esi;  // 006E42DA mov ecx, esi
        CallAt(c, 0x00458E10, 0x006E42E1);  // 006E42DC call 0x00458E10
    }
    c.ecx = R32(c.eax);  // 006E42E1 mov ecx, [eax]
    Push(c, c.ecx);  // 006E42E3 push ecx
    c.edx = c.esp + 0x28u;  // 006E42E4 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006E42E8 push edx
    CallAt(c, R32(0x922B20u), 0x006E42EF);  // 006E42E9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006E42EF mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 006E42F1 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 006E42F5 mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 006E42F8 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 006E42FC mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 006E42FF lea ecx, [esp+0x38]
    Push(c, c.edi);  // 006E4303 push edi
    Push(c, c.ecx);  // 006E4304 push ecx
    W32(c.esp + 0x24u, c.eax);  // 006E4305 mov [esp+0x24], eax
    CallAt(c, R32(0x922B20u), 0x006E430F);  // 006E4309 call [0x00922B20]
    c.edx = R32(c.eax);  // 006E430F mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 006E4311 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 006E4315 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 006E4318 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 006E431C mov edx, [eax+0x08]
    c.eax = c.esp + 0x1Cu;  // 006E431F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006E4323 push eax
    c.ecx = c.esp + 0x2Cu;  // 006E4324 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006E4328 push ecx
    W32(c.esp + 0x38u, c.edx);  // 006E4329 mov [esp+0x38], edx
    CallAt(c, R32(0x922268u), 0x006E4333);  // 006E432D call [0x00922268]
    FstpF(c, c.esp + 0x20u);  // 006E4333 fstp [esp+0x20]
    Push(c, c.edi);  // 006E4337 push edi
    CallAt(c, 0x0011DB20, 0x006E433D);  // 006E4338 call 0x0011DB20
    c.esi = c.eax;  // 006E433D mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 006E433F add esp, 0x1C
    if (c.esi == 0) {  // 006E4344 jnz 0x006E434B
        c.esi = 0x922E94u;  // 006E4346 mov esi, 0x922E94
    }
    Push(c, 0x79C08CA6u);  // 006E434B push 0x79C08CA6
    c.ecx = c.esi;  // 006E4350 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E4357);  // 006E4352 call 0x0011DB70
    if (c.eax == 0) {  // 006E4359 jnz 0x006E437A
        LoadSS(c, 0, R32(0x922EACu));  // 006E435B movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006E4363 movss [esp+0x44], xmm0
        c.edx = R32(c.esp + 0x44u);  // 006E4369 mov edx, [esp+0x44]
        Push(c, c.edx);  // 006E436D push edx
        Push(c, 0x79C08CA6u);  // 006E436E push 0x79C08CA6
        c.ecx = c.esi;  // 006E4373 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E437A);  // 006E4375 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 006E437A mov eax, [eax]
    LoadSS(c, 0, R32(0x83EB9Cu));  // 006E437C movss xmm0, dword ptr [0x0083EB9C]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x8u);  // 006E4384 divss xmm0, [esp+0x08]
    W32(c.esp + 0x44u, c.eax);  // 006E438A mov [esp+0x44], eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 006E438E mulss xmm0, [esp+0x44]
    Push(c, 0x3F800000u);  // 006E4394 push 0x3F800000
    Push(c, 0x0u);  // 006E4399 push 0x00
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006E439B movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922238u), 0x006E43A7);  // 006E43A1 call [0x00922238]
    c.ecx = R32(c.esp + 0x4Cu);  // 006E43A7 mov ecx, [esp+0x4C]
    FstpF(c, c.esp + 0x10u);  // 006E43AB fstp [esp+0x10]
    c.edx = R32(c.esp + 0x10u);  // 006E43AF mov edx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.ecx);  // 006E43B3 mov [esp+0x4C], ecx
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 006E43B7 movss xmm0, dword ptr [esp+0x4C]
    c.esp = c.esp + 0x8u;  // 006E43BD add esp, 0x08
    W32(c.esp + 0x8u, c.edx);  // 006E43C0 mov [esp+0x08], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x8u)) {  // 006E43C9 jbe 0x006E43D2
        c.eax = 0x1u;  // 006E43CB mov eax, 0x01
        goto loc_006E43D4;  // 006E43D0 jmp 0x006E43D4
    }
    c.eax = 0u;  // 006E43D2 xor eax, eax
loc_006E43D4:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006E43D4 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006E43DF lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.eax = R32(c.esp + 0x40u);  // 006E43E3 mov eax, [esp+0x40]
    if (EvenParity(ua & ub)) {  // 006E43E7 jnp 0x006E43F2
        W8(c.eax, uint8_t(0x1u));  // 006E43E9 mov byte ptr [eax], 0x01
        c.edi = Pop(c);  // 006E43EC pop edi
        c.esi = Pop(c);  // 006E43ED pop esi
        c.esp = c.esp + 0x34u;  // 006E43EE add esp, 0x34
        return Ret(c);  // 006E43F1 ret
    }
    c.edi = Pop(c);  // 006E43F2 pop edi
    W8(c.eax, uint8_t(0x0u));  // 006E43F3 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 006E43F6 pop esi
    c.esp = c.esp + 0x34u;  // 006E43F7 add esp, 0x34
    return Ret(c);  // 006E43FA ret
}

// BroLvl_mons1_GuyFireFromStance (006E4400): calls Scr_EndOnString ("death"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_GetTagOrigin ("tag_flash"), the script interface's Client_GetStance, the script interface's ScrEnt_GetOrigin ("stand"), ScrCall_ScrEnt_GetOrigin ("crouch"), ScrCall_ScrEnt_GetOrigin, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, the script interface's GScr_LocationalTraceSurface, the script interface's Scr_Distance; in an SEH frame, its script strings released
void BroLvl_mons1_GuyFireFromStance(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 006E4400 push 0xFFFFFFFF
    Push(c, 0x360837u);  // 006E4402 push 0x360837
    c.eax = R32(c.fs_base);  // 006E4407 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E440D push eax
    W32(c.fs_base, c.esp);  // 006E440E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 006E4415 sub esp, 0x58
    Push(c, c.esi);  // 006E4418 push esi
    Push(c, c.edi);  // 006E4419 push edi
    c.edi = R32(c.esp + 0x74u);  // 006E441A mov edi, [esp+0x74]
    Push(c, 0x831F60u);  // 006E441E push 0x831F60
    Push(c, c.ecx);  // 006E4423 push ecx
    c.eax = c.esp;  // 006E4424 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006E4426 mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 006E442A mov [eax], edi
    CallAt(c, 0x0011D930, 0x006E4431);  // 006E442C call 0x0011D930
    c.esi = R32(c.esp + 0x80u);  // 006E4431 mov esi, [esp+0x80]
    Push(c, c.esi);  // 006E4438 push esi
    CallAt(c, R32(0x922214u), 0x006E443F);  // 006E4439 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 006E443F add esp, 0x0C
    if (c.eax == 0) {  // 006E4444 jnz 0x006E447D
        Push(c, c.edi);  // 006E4446 push edi
        CallAt(c, 0x0011DB20, 0x006E444C);  // 006E4447 call 0x0011DB20
        c.esi = c.eax;  // 006E444C mov esi, eax
        c.esp = c.esp + 0x4u;  // 006E444E add esp, 0x04
        if (c.esi == 0) {  // 006E4453 jnz 0x006E445A
            c.esi = 0x922E94u;  // 006E4455 mov esi, 0x922E94
        }
        Push(c, 0xF866EE80u);  // 006E445A push 0xF866EE80
        c.ecx = c.esi;  // 006E445F mov ecx, esi
        CallAt(c, 0x0011DB70, 0x006E4466);  // 006E4461 call 0x0011DB70
        if (c.eax == 0) {  // 006E4468 jnz 0x006E4477
            Push(c, c.eax);  // 006E446A push eax
            Push(c, 0xF866EE80u);  // 006E446B push 0xF866EE80
            c.ecx = c.esi;  // 006E4470 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x006E4477);  // 006E4472 call 0x0011EA10
        }
        c.esi = R32(c.eax);  // 006E4477 mov esi, [eax]
        W32(c.esp + 0x78u, c.esi);  // 006E4479 mov [esp+0x78], esi
    }
    Push(c, 0x8389C0u);  // 006E447D push 0x8389C0
    c.ecx = c.esp + 0x78u;  // 006E4482 lea ecx, [esp+0x78]
    CallAt(c, 0x0011EB50, 0x006E448B);  // 006E4486 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 006E448B movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x74u;  // 006E4493 lea eax, [esp+0x74]
    Push(c, c.eax);  // 006E4497 push eax
    c.ecx = c.esp + 0x1Cu;  // 006E4498 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006E449C push ecx
    Push(c, c.edi);  // 006E449D push edi
    W32(c.esp + 0x74u, 0x0u);  // 006E449E mov dword ptr [esp+0x74], 0x00
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006E44A6 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006E44AC movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006E44B2 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x006E44BE);  // 006E44B8 call [0x0092261C]
    c.ecx = R32(c.esp + 0x2Cu);  // 006E44BE mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x24u);  // 006E44C2 mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 006E44C6 mov eax, [esp+0x28]
    W32(c.esp + 0x38u, c.ecx);  // 006E44CA mov [esp+0x38], ecx
    c.edi = c.edi | 0xFFFFFFFFu;  // 006E44CE or edi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 006E44D1 add esp, 0x0C
    c.ecx = c.esp + 0x74u;  // 006E44D4 lea ecx, [esp+0x74]
    W32(c.esp + 0x24u, c.edx);  // 006E44D8 mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.eax);  // 006E44DC mov [esp+0x28], eax
    W32(c.esp + 0x68u, c.edi);  // 006E44E0 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x006E44E9);  // 006E44E4 call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 006E44E9 movss xmm0, dword ptr [0x00922EB8]
    ua = c.esi; ub = R32(0x921FFCu);
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006E44F7 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006E44FD movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006E4503 movss [esp+0x14], xmm0
    if (ua != ub) goto loc_006E465A;  // 006E4509 jnz 0x006E465A
    Push(c, 0x0u);  // 006E450F push 0x00
    c.ecx = c.esp + 0x78u;  // 006E4511 lea ecx, [esp+0x78]
    CallAt(c, 0x0011D5D0, 0x006E451A);  // 006E4515 call 0x0011D5D0
    c.eax = R32(0x921FFCu);  // 006E451A mov eax, [0x00921FFC]
    c.edx = c.esp + 0x74u;  // 006E451F lea edx, [esp+0x74]
    Push(c, c.edx);  // 006E4523 push edx
    Push(c, c.eax);  // 006E4524 push eax
    W32(c.esp + 0x70u, 0x1u);  // 006E4525 mov dword ptr [esp+0x70], 0x01
    CallAt(c, R32(0x922600u), 0x006E4533);  // 006E452D call [0x00922600]
    c.ecx = c.esp + 0x7Cu;  // 006E4533 lea ecx, [esp+0x7C]
    Push(c, 0x83680Cu);  // 006E4537 push 0x83680C
    Push(c, c.ecx);  // 006E453C push ecx
    CallAt(c, 0x0011D7C0, 0x006E4542);  // 006E453D call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 006E4542 add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 006E4547 jz 0x006E458B
        c.edx = c.esp + 0x30u;  // 006E4549 lea edx, [esp+0x30]
        Push(c, c.esi);  // 006E454D push esi
        Push(c, c.edx);  // 006E454E push edx
        CallAt(c, R32(0x922B20u), 0x006E4555);  // 006E454F call [0x00922B20]
        c.ecx = R32(c.eax);  // 006E4555 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 006E4557 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 006E455A mov eax, [eax+0x08]
        W32(c.esp + 0x28u, c.eax);  // 006E455D mov [esp+0x28], eax
        LoadSS(c, 0, R32(c.esp + 0x28u));  // 006E4561 movss xmm0, dword ptr [esp+0x28]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 006E4567 addss xmm0, [0x007E5BF0]
        W32(c.esp + 0x20u, c.ecx);  // 006E456F mov [esp+0x20], ecx
        LoadSS(c, 2, R32(c.esp + 0x20u));  // 006E4573 movss xmm2, dword ptr [esp+0x20]
        W32(c.esp + 0x24u, c.edx);  // 006E4579 mov [esp+0x24], edx
        LoadSS(c, 1, R32(c.esp + 0x24u));  // 006E457D movss xmm1, dword ptr [esp+0x24]
        c.esp = c.esp + 0x8u;  // 006E4583 add esp, 0x08
        goto loc_006E4621;  // 006E4586 jmp 0x006E4621
    }
    c.ecx = c.esp + 0x74u;  // 006E458B lea ecx, [esp+0x74]
    Push(c, 0x83AE7Cu);  // 006E458F push 0x83AE7C
    Push(c, c.ecx);  // 006E4594 push ecx
    CallAt(c, 0x0011D7C0, 0x006E459A);  // 006E4595 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006E459A add esp, 0x08
    ua = (c.eax & 0xFF);
    c.ecx = c.esp + 0x78u;  // 006E459F lea ecx, [esp+0x78]
    if (ua != 0) {  // 006E45A3 jz 0x006E4601
        c.edx = c.esp + 0x30u;  // 006E45A5 lea edx, [esp+0x30]
        Push(c, c.edx);  // 006E45A9 push edx
        CallAt(c, 0x00119DA0, 0x006E45AF);  // 006E45AA call 0x00119DA0
        LoadSS(c, 1, R32(c.eax + 0x4u));  // 006E45AF movss xmm1, dword ptr [eax+0x04]
        LoadSS(c, 0, R32(c.eax + 0x8u));  // 006E45B4 movss xmm0, dword ptr [eax+0x08]
        LoadSS(c, 2, R32(c.eax));  // 006E45B9 movss xmm2, dword ptr [eax]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ECD8u));  // 006E45BD addss xmm0, [0x0083ECD8]
        W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 006E45C5 movss [esp+0x1C], xmm1
        c.ecx = R32(c.esp + 0x1Cu);  // 006E45CB mov ecx, [esp+0x1C]
        W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 006E45CF movss [esp+0x18], xmm2
        c.eax = R32(c.esp + 0x18u);  // 006E45D5 mov eax, [esp+0x18]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006E45D9 movss [esp+0x20], xmm0
        c.edx = R32(c.esp + 0x20u);  // 006E45DF mov edx, [esp+0x20]
        W32(c.esp + 0x10u, c.ecx);  // 006E45E3 mov [esp+0x10], ecx
        c.ecx = c.esp + 0x74u;  // 006E45E7 lea ecx, [esp+0x74]
        W32(c.esp + 0xCu, c.eax);  // 006E45EB mov [esp+0x0C], eax
        W32(c.esp + 0x14u, c.edx);  // 006E45EF mov [esp+0x14], edx
        W32(c.esp + 0x68u, c.edi);  // 006E45F3 mov [esp+0x68], edi
        CallAt(c, 0x0011D640, 0x006E45FC);  // 006E45F7 call 0x0011D640
        goto loc_006E46C1;  // 006E45FC jmp 0x006E46C1
    }
    c.eax = c.esp + 0x30u;  // 006E4601 lea eax, [esp+0x30]
    Push(c, c.eax);  // 006E4605 push eax
    CallAt(c, 0x00119DA0, 0x006E460B);  // 006E4606 call 0x00119DA0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 006E460B movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EF04u));  // 006E4610 addss xmm0, [0x0083EF04]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 006E4618 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.eax));  // 006E461D movss xmm2, dword ptr [eax]
loc_006E4621:
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 006E4621 movss [esp+0x18], xmm2
    c.ecx = R32(c.esp + 0x18u);  // 006E4627 mov ecx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 006E462B movss [esp+0x1C], xmm1
    c.edx = R32(c.esp + 0x1Cu);  // 006E4631 mov edx, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006E4635 movss [esp+0x20], xmm0
    c.eax = R32(c.esp + 0x20u);  // 006E463B mov eax, [esp+0x20]
    W32(c.esp + 0xCu, c.ecx);  // 006E463F mov [esp+0x0C], ecx
    c.ecx = c.esp + 0x74u;  // 006E4643 lea ecx, [esp+0x74]
    W32(c.esp + 0x10u, c.edx);  // 006E4647 mov [esp+0x10], edx
    W32(c.esp + 0x14u, c.eax);  // 006E464B mov [esp+0x14], eax
    W32(c.esp + 0x68u, c.edi);  // 006E464F mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x006E4658);  // 006E4653 call 0x0011D640
    goto loc_006E46C1;  // 006E4658 jmp 0x006E46C1
loc_006E465A:
    c.ecx = c.esp + 0x30u;  // 006E465A lea ecx, [esp+0x30]
    Push(c, c.esi);  // 006E465E push esi
    Push(c, c.ecx);  // 006E465F push ecx
    CallAt(c, R32(0x922B20u), 0x006E4666);  // 006E4660 call [0x00922B20]
    c.edx = R32(c.eax);  // 006E4666 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006E4668 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 006E466B mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x8u);  // 006E466F mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 006E4672 movss xmm2, dword ptr [esp+0x20]
    W32(c.esp + 0x28u, c.edx);  // 006E4678 mov [esp+0x28], edx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 006E467C movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 006E4682 addss xmm0, [0x007E5BF0]
    W32(c.esp + 0x24u, c.ecx);  // 006E468A mov [esp+0x24], ecx
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 006E468E movss xmm1, dword ptr [esp+0x24]
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 006E4694 movss [esp+0x20], xmm2
    c.eax = R32(c.esp + 0x20u);  // 006E469A mov eax, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 006E469E movss [esp+0x24], xmm1
    c.ecx = R32(c.esp + 0x24u);  // 006E46A4 mov ecx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006E46A8 movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 006E46AE mov edx, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 006E46B2 add esp, 0x08
    W32(c.esp + 0xCu, c.eax);  // 006E46B5 mov [esp+0x0C], eax
    W32(c.esp + 0x10u, c.ecx);  // 006E46B9 mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.edx);  // 006E46BD mov [esp+0x14], edx
loc_006E46C1:
    c.eax = c.esp + 0xCu;  // 006E46C1 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006E46C5 push eax
    c.ecx = c.esp + 0x28u;  // 006E46C6 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006E46CA push ecx
    CallAt(c, R32(0x922268u), 0x006E46D1);  // 006E46CB call [0x00922268]
    LoadSS(c, 0, R32(0x922EB8u));  // 006E46D1 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x8u;  // 006E46D9 add esp, 0x08
    FstpF(c, c.esp + 0x78u);  // 006E46DC fstp [esp+0x78]
    Push(c, 0x0u);  // 006E46E0 push 0x00
    c.ecx = c.esp + 0x60u;  // 006E46E2 lea ecx, [esp+0x60]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006E46E6 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006E46EC movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006E46F2 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, 0x0u);  // 006E46F8 mov dword ptr [esp+0x50], 0x00
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006E4700 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 006E4706 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 006E470C movss [esp+0x5C], xmm0
    CallAt(c, 0x0011D5D0, 0x006E4717);  // 006E4712 call 0x0011D5D0
    c.edx = R32(0x922E84u);  // 006E4717 mov edx, [0x00922E84]
    Push(c, c.edx);  // 006E471D push edx
    Push(c, 0x0u);  // 006E471E push 0x00
    c.eax = c.esp + 0x14u;  // 006E4720 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006E4724 push eax
    c.ecx = c.esp + 0x30u;  // 006E4725 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006E4729 push ecx
    c.edx = c.esp + 0x4Cu;  // 006E472A lea edx, [esp+0x4C]
    Push(c, c.edx);  // 006E472E push edx
    W32(c.esp + 0x7Cu, 0x2u);  // 006E472F mov dword ptr [esp+0x7C], 0x02
    CallAt(c, R32(0x922414u), 0x006E473D);  // 006E4737 call [0x00922414]
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 006E473D movss xmm1, dword ptr [esp+0x54]
    LoadSS(c, 0, R32(0x922EB8u));  // 006E4743 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x14u;  // 006E474B add esp, 0x14
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006E4751 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006E4775;  // 006E4755 jp 0x006E4775
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 006E4757 movss xmm1, dword ptr [esp+0x44]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006E4760 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006E4775;  // 006E4764 jp 0x006E4775
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 006E4766 movss xmm1, dword ptr [esp+0x48]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006E476F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006E47AA;  // 006E4773 jnp 0x006E47AA
loc_006E4775:
    c.eax = c.esp + 0x40u;  // 006E4775 lea eax, [esp+0x40]
    Push(c, c.eax);  // 006E4779 push eax
    c.ecx = c.esp + 0x28u;  // 006E477A lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006E477E push ecx
    CallAt(c, R32(0x922268u), 0x006E4785);  // 006E477F call [0x00922268]
    x87_push(c, double(F(c.esp + 0x80u)));  // 006E4785 fld [esp+0x80]
    c.esi = R32(c.esp + 0x78u);  // 006E478C mov esi, [esp+0x78]
    c.esp = c.esp + 0x8u;  // 006E4790 add esp, 0x08
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006E4793 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006E4795 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 006E4797 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ecx = c.esp + 0x5Cu;  // 006E479B lea ecx, [esp+0x5C]
    W32(c.esp + 0x68u, c.edi);  // 006E479F mov [esp+0x68], edi
    if (EvenParity(ua & ub)) goto loc_006E47B6;  // 006E47A3 jp 0x006E47B6
    W8(c.esi, uint8_t(0x1u));  // 006E47A5 mov byte ptr [esi], 0x01
    goto loc_006E47B9;  // 006E47A8 jmp 0x006E47B9
loc_006E47AA:
    c.esi = R32(c.esp + 0x70u);  // 006E47AA mov esi, [esp+0x70]
    W32(c.esp + 0x68u, c.edi);  // 006E47AE mov [esp+0x68], edi
    c.ecx = c.esp + 0x5Cu;  // 006E47B2 lea ecx, [esp+0x5C]
loc_006E47B6:
    W8(c.esi, uint8_t(0x0u));  // 006E47B6 mov byte ptr [esi], 0x00
loc_006E47B9:
    CallAt(c, 0x0011D640, 0x006E47BE);  // 006E47B9 call 0x0011D640
    c.ecx = R32(c.esp + 0x60u);  // 006E47BE mov ecx, [esp+0x60]
    c.edi = Pop(c);  // 006E47C2 pop edi
    c.eax = c.esi;  // 006E47C3 mov eax, esi
    W32(c.fs_base, c.ecx);  // 006E47C5 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006E47CC pop esi
    c.esp = c.esp + 0x64u;  // 006E47CD add esp, 0x64
    return Ret(c);  // 006E47D0 ret
}

// BroLvl_mons1_KeyTableFlagCheck (006E5170): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set
void BroLvl_mons1_KeyTableFlagCheck(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006E5170 mov eax, [esp+0x04]
    Push(c, c.esi);  // 006E5174 push esi
    Push(c, c.eax);  // 006E5175 push eax
    CallAt(c, 0x0011DB20, 0x006E517B);  // 006E5176 call 0x0011DB20
    c.esi = c.eax;  // 006E517B mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E517D add esp, 0x04
    if (c.esi == 0) {  // 006E5182 jnz 0x006E5189
        c.esi = 0x922E94u;  // 006E5184 mov esi, 0x922E94
    }
    Push(c, 0xB8CA1C8Cu);  // 006E5189 push 0xB8CA1C8C
    c.ecx = c.esi;  // 006E518E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E5195);  // 006E5190 call 0x0011DB70
    if (c.eax == 0) {  // 006E5197 jnz 0x006E51B3
        c.eax = R32(0x922EC0u);  // 006E5199 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006E519E push eax
        Push(c, 0xB8CA1C8Cu);  // 006E519F push 0xB8CA1C8C
        c.ecx = c.esi;  // 006E51A4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E51AB);  // 006E51A6 call 0x0011EA10
        c.ecx = R32(c.esp + 0xCu);  // 006E51AB mov ecx, [esp+0x0C]
        W32(c.eax, c.ecx);  // 006E51AF mov [eax], ecx
        c.esi = Pop(c);  // 006E51B1 pop esi
        return Ret(c);  // 006E51B2 ret
    }
    c.edx = R32(c.esp + 0xCu);  // 006E51B3 mov edx, [esp+0x0C]
    W32(c.eax, c.edx);  // 006E51B7 mov [eax], edx
    c.esi = Pop(c);  // 006E51B9 pop esi
    return Ret(c);  // 006E51BA ret
}

// BroLvl_mons1_AnglesToSpine1 (006E58B0): calls the script interface's ScrEnt_GetOrigin, the script interface's Scr_VectorToAngles, the script interface's Scr_RandomFloatRange, Scr_StartThread_ent_vec_f_str_PROLOGUE ("Bip01 Spine1"); threads of BroScr_DeathPhysicsLaunch_2FromTag; in an SEH frame, its script strings released
void BroLvl_mons1_AnglesToSpine1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006E58B0 push 0xFFFFFFFF
    Push(c, 0x360912u);  // 006E58B2 push 0x360912
    c.eax = R32(c.fs_base);  // 006E58B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E58BD push eax
    W32(c.fs_base, c.esp);  // 006E58BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 006E58C5 sub esp, 0x24
    Push(c, c.esi);  // 006E58C8 push esi
    c.esi = R32(c.esp + 0x38u);  // 006E58C9 mov esi, [esp+0x38]
    c.eax = c.esp + 0x1Cu;  // 006E58CD lea eax, [esp+0x1C]
    Push(c, c.esi);  // 006E58D1 push esi
    Push(c, c.eax);  // 006E58D2 push eax
    CallAt(c, R32(0x922B20u), 0x006E58D9);  // 006E58D3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006E58D9 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006E58DB mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006E58DE mov eax, [eax+0x08]
    W32(c.esp + 0xCu, c.ecx);  // 006E58E1 mov [esp+0x0C], ecx
    LoadSS(c, 2, R32(c.esp + 0xCu));  // 006E58E5 movss xmm2, dword ptr [esp+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x44u);  // 006E58EB subss xmm2, [esp+0x44]
    W32(c.esp + 0x10u, c.edx);  // 006E58F1 mov [esp+0x10], edx
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 006E58F5 movss xmm1, dword ptr [esp+0x10]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x48u);  // 006E58FB subss xmm1, [esp+0x48]
    W32(c.esp + 0x14u, c.eax);  // 006E5901 mov [esp+0x14], eax
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 006E5905 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x4Cu);  // 006E590B subss xmm0, [esp+0x4C]
    c.ecx = c.esp + 0x18u;  // 006E5911 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006E5915 push ecx
    c.edx = c.esp + 0x10u;  // 006E5916 lea edx, [esp+0x10]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006E591A movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006E5920 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 006E5928 push edx
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 006E5929 movss [esp+0x20], xmm2
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 006E592F movss [esp+0x24], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006E5935 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006E593B movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006E5941 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922284u), 0x006E594D);  // 006E5947 call [0x00922284]
    c.eax = R32(c.esp + 0x14u);  // 006E594D mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x18u);  // 006E5951 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 006E5955 mov edx, [esp+0x1C]
    W32(c.esp + 0x4Cu, c.eax);  // 006E5959 mov [esp+0x4C], eax
    c.eax = R32(c.esp + 0x5Cu);  // 006E595D mov eax, [esp+0x5C]
    W32(c.esp + 0x50u, c.ecx);  // 006E5961 mov [esp+0x50], ecx
    c.ecx = R32(c.esp + 0x58u);  // 006E5965 mov ecx, [esp+0x58]
    Push(c, c.eax);  // 006E5969 push eax
    Push(c, c.ecx);  // 006E596A push ecx
    W32(c.esp + 0x5Cu, c.edx);  // 006E596B mov [esp+0x5C], edx
    CallAt(c, R32(0x922238u), 0x006E5975);  // 006E596F call [0x00922238]
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 006E5975 movss xmm0, dword ptr [esp+0x58]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006E597B movss [esp+0x20], xmm0
    c.xmm[0] = X86Xmm{};  // 006E5981 xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x20u);  // 006E5984 mov eax, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006E5988 movss [esp+0x24], xmm0
    c.ecx = R32(c.esp + 0x24u);  // 006E598E mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 006E5992 add esp, 0x18
    FstpF(c, c.esp + 0x4u);  // 006E5995 fstp [esp+0x04]
    c.edx = R32(c.esp + 0x4u);  // 006E5999 mov edx, [esp+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 006E599D mov [esp+0x44], ecx
    Push(c, 0x7F6214u);  // 006E59A1 push 0x7F6214
    c.ecx = c.esp + 0x50u;  // 006E59A6 lea ecx, [esp+0x50]
    W32(c.esp + 0x40u, c.edx);  // 006E59AA mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 006E59AE mov [esp+0x44], eax
    CallAt(c, 0x0011EB50, 0x006E59B7);  // 006E59B2 call 0x0011EB50
    LoadSS(c, 0, R32(0x7F8A14u));  // 006E59B7 movss xmm0, dword ptr [0x007F8A14]
    Push(c, c.eax);  // 006E59BF push eax
    c.edx = c.esp + 0x3Cu;  // 006E59C0 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006E59C4 push edx
    c.eax = c.esp + 0x44u;  // 006E59C5 lea eax, [esp+0x44]
    Push(c, c.eax);  // 006E59C9 push eax
    Push(c, c.ecx);  // 006E59CA push ecx
    c.eax = c.esp;  // 006E59CB mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 006E59CD mov [esp+0x58], esp
    Push(c, 0x132BB0u);  // 006E59D1 push 0x132BB0
    Push(c, 0x0u);  // 006E59D6 push 0x00
    Push(c, 0x0u);  // 006E59D8 push 0x00
    Push(c, 0x0u);  // 006E59DA push 0x00
    Push(c, 0x0u);  // 006E59DC push 0x00
    W32(c.esp + 0x54u, 0x0u);  // 006E59DE mov dword ptr [esp+0x54], 0x00
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 006E59E6 movss [esp+0x5C], xmm0
    W32(c.eax, c.esi);  // 006E59EC mov [eax], esi
    CallAt(c, 0x0045B220, 0x006E59F3);  // 006E59EE call 0x0045B220
    c.esp = c.esp + 0x24u;  // 006E59F3 add esp, 0x24
    c.ecx = c.esp + 0x4Cu;  // 006E59F6 lea ecx, [esp+0x4C]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 006E59FA mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E5A07);  // 006E5A02 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 006E5A07 mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 006E5A0B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006E5A12 pop esi
    c.esp = c.esp + 0x30u;  // 006E5A13 add esp, 0x30
    return Ret(c);  // 006E5A16 ret
}

// BroLvl_mons1_OriginAnglesToSpine1 (006E5A20): calls the script interface's ScrEnt_GetOrigin, 0x6E58B0
void BroLvl_mons1_OriginAnglesToSpine1(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 006E5A20 mov eax, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 006E5A24 sub esp, 0x0C
    Push(c, c.eax);  // 006E5A27 push eax
    c.ecx = c.esp + 0x4u;  // 006E5A28 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 006E5A2C push ecx
    CallAt(c, R32(0x922B20u), 0x006E5A33);  // 006E5A2D call [0x00922B20]
    c.edx = R32(c.esp + 0x24u);  // 006E5A33 mov edx, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 006E5A37 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 006E5A3B add esp, 0x08
    Push(c, c.edx);  // 006E5A3E push edx
    Push(c, c.ecx);  // 006E5A3F push ecx
    c.ecx = R32(c.eax);  // 006E5A40 mov ecx, [eax]
    c.esp = c.esp - 0xCu;  // 006E5A42 sub esp, 0x0C
    c.edx = c.esp;  // 006E5A45 mov edx, esp
    W32(c.edx, c.ecx);  // 006E5A47 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 006E5A49 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006E5A4C mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 006E5A4F mov [edx+0x04], ecx
    Push(c, c.ecx);  // 006E5A52 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 006E5A53 mov ecx, [esp+0x28]
    W32(c.edx + 0x8u, c.eax);  // 006E5A57 mov [edx+0x08], eax
    c.eax = c.esp;  // 006E5A5A mov eax, esp
    W32(c.eax, c.ecx);  // 006E5A5C mov [eax], ecx
    CallAt(c, 0x006E58B0, 0x006E5A63);  // 006E5A5E call 0x006E58B0
    c.esp = c.esp + 0x24u;  // 006E5A63 add esp, 0x24
    return Ret(c);  // 006E5A66 ret
}

// BroLvl_mons1_IsAliveSentient (006E5A70): calls the script interface's GScr_IsAlive, the script interface's GScr_IsSentient, Scr_StartThread_ent_ent_ent_MONS1; threads of BroScr_TryReload
void BroLvl_mons1_IsAliveSentient(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 006E5A70 sub esp, 0x08
    Push(c, c.esi);  // 006E5A73 push esi
    c.esi = R32(c.esp + 0x10u);  // 006E5A74 mov esi, [esp+0x10]
    Push(c, c.esi);  // 006E5A78 push esi
    CallAt(c, R32(0x922214u), 0x006E5A7F);  // 006E5A79 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E5A7F add esp, 0x04
    if (c.eax == 0) goto loc_006E5ADC;  // 006E5A84 jz 0x006E5ADC
    Push(c, c.esi);  // 006E5A86 push esi
    CallAt(c, R32(0x922210u), 0x006E5A8D);  // 006E5A87 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006E5A8D add esp, 0x04
    if (c.eax == 0) goto loc_006E5ADC;  // 006E5A92 jz 0x006E5ADC
    Push(c, c.esi);  // 006E5A94 push esi
    CallAt(c, R32(0x922220u), 0x006E5A9B);  // 006E5A95 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006E5A9B add esp, 0x04
    if (c.eax == 0) goto loc_006E5ADC;  // 006E5AA0 jz 0x006E5ADC
    LoadSS(c, 0, R32(0x83EB20u));  // 006E5AA2 movss xmm0, dword ptr [0x0083EB20]
    c.eax = c.esp + 0x4u;  // 006E5AAA lea eax, [esp+0x04]
    Push(c, c.eax);  // 006E5AAE push eax
    c.ecx = c.esp + 0xCu;  // 006E5AAF lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006E5AB3 push ecx
    Push(c, c.ecx);  // 006E5AB4 push ecx
    c.eax = c.esp;  // 006E5AB5 mov eax, esp
    Push(c, 0x1C99F0u);  // 006E5AB7 push 0x1C99F0
    Push(c, 0x0u);  // 006E5ABC push 0x00
    Push(c, 0x0u);  // 006E5ABE push 0x00
    Push(c, 0x0u);  // 006E5AC0 push 0x00
    Push(c, 0x0u);  // 006E5AC2 push 0x00
    W32(c.esp + 0x24u, 0x0u);  // 006E5AC4 mov dword ptr [esp+0x24], 0x00
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006E5ACC movss [esp+0x28], xmm0
    W32(c.eax, c.esi);  // 006E5AD2 mov [eax], esi
    CallAt(c, 0x0073B200, 0x006E5AD9);  // 006E5AD4 call 0x0073B200
    c.esp = c.esp + 0x20u;  // 006E5AD9 add esp, 0x20
loc_006E5ADC:
    c.esi = Pop(c);  // 006E5ADC pop esi
    c.esp = c.esp + 0x8u;  // 006E5ADD add esp, 0x08
    return Ret(c);  // 006E5AE0 ret
}

// BroLvl_mons1_JeepArrayKeys (006E6320): calls DynArray_Resize ("jeep"), ScrIface_Jump9E8, ScriptKeyTable_GetString, DynArray_Resize, the script interface's ScrEnt_SetTargetname, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetString, DynArray_Resize, the script interface's ScrEnt_SetTargetname, DynArray_Resize, ScrField_Slot_F203DF5E, DynArray_Resize, the script interface's ScrEnt_SetAnimname; in an SEH frame, its script strings released
void BroLvl_mons1_JeepArrayKeys(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006E6320 push 0xFFFFFFFF
    Push(c, 0x3609A4u);  // 006E6322 push 0x3609A4
    c.eax = R32(c.fs_base);  // 006E6327 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E632D push eax
    W32(c.fs_base, c.esp);  // 006E632E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006E6335 sub esp, 0x08
    Push(c, c.ebx);  // 006E6338 push ebx
    Push(c, c.ebp);  // 006E6339 push ebp
    Push(c, c.esi);  // 006E633A push esi
    Push(c, c.edi);  // 006E633B push edi
    c.eax = R32(0x921FDCu);  // 006E633C mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA6Cu);  // 006E6341 mov eax, [eax+0xA6C]
    c.ebx = 0u;  // 006E6347 xor ebx, ebx
    c.ecx = 0u;  // 006E6349 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 006E634D setnle cl
    W32(c.esp + 0x20u, c.ebx);  // 006E6350 mov [esp+0x20], ebx
    c.eax = c.ecx;  // 006E6354 mov eax, ecx
    if (c.eax == c.ebx) goto loc_006E651A;  // 006E6358 jz 0x006E651A
    c.esi = 0x1u;  // 006E635E mov esi, 0x01
loc_006E6363:
    c.edx = c.esp + 0x28u;  // 006E6363 lea edx, [esp+0x28]
    Push(c, 0x7F82A4u);  // 006E6367 push 0x7F82A4
    Push(c, c.edx);  // 006E636C push edx
    CallAt(c, 0x0011D7C0, 0x006E6372);  // 006E636D call 0x0011D7C0
    c.edi = R32(0x921FDCu);  // 006E6372 mov edi, [0x00921FDC]
    c.edi = c.edi + 0xA64u;  // 006E6378 add edi, 0xA64
    c.esp = c.esp + 0x8u;  // 006E637E add esp, 0x08
    ua = (c.eax & 0xFF);
    c.eax = R32(c.edi + 0x8u);  // 006E6383 mov eax, [edi+0x08]
    c.ebp = c.esi - 0x1u;  // 006E6386 lea ebp, [esi-0x01]
    if (ua != 0) {  // 006E6389 jz 0x006E6403
        if (c.ebp >= c.eax) {  // 006E638D jb 0x006E639B
            c.eax = c.esi + 0x3u;  // 006E638F lea eax, [esi+0x03]
            Push(c, c.eax);  // 006E6392 push eax
            Push(c, c.esi);  // 006E6393 push esi
            c.ecx = c.edi;  // 006E6394 mov ecx, edi
            CallAt(c, 0x00015A90, 0x006E639B);  // 006E6396 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 006E639B mov eax, [edi]
        c.eax = c.eax + c.ebx;  // 006E639D add eax, ebx
        c.eax = R32(c.eax);  // 006E639F mov eax, [eax]
        Push(c, c.eax);  // 006E63A1 push eax
        CallAt(c, 0x0011DB20, 0x006E63A7);  // 006E63A2 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006E63A7 add esp, 0x04
        if (c.eax == 0) {  // 006E63AC jnz 0x006E63B3
            c.eax = 0x922E94u;  // 006E63AE mov eax, 0x922E94
        }
        Push(c, 0x8D368A8Cu);  // 006E63B3 push 0x8D368A8C
        c.ecx = c.eax;  // 006E63B8 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x006E63BF);  // 006E63BA call 0x00458DA0
        c.edi = R32(0x921FDCu);  // 006E63BF mov edi, [0x00921FDC]
        c.edi = c.edi + 0xA64u;  // 006E63C5 add edi, 0xA64
        W32(c.esp + 0x10u, c.eax);  // 006E63CB mov [esp+0x10], eax
        if (c.ebp >= R32(c.edi + 0x8u)) {  // 006E63D2 jb 0x006E63E0
            c.ecx = c.esi + 0x3u;  // 006E63D4 lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 006E63D7 push ecx
            Push(c, c.esi);  // 006E63D8 push esi
            c.ecx = c.edi;  // 006E63D9 mov ecx, edi
            CallAt(c, 0x00015A90, 0x006E63E0);  // 006E63DB call 0x00015A90
        }
        c.edx = R32(c.esp + 0x10u);  // 006E63E0 mov edx, [esp+0x10]
        c.edi = R32(c.edi);  // 006E63E4 mov edi, [edi]
        Push(c, c.ecx);  // 006E63E6 push ecx
        c.ecx = c.esp;  // 006E63E7 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006E63E9 mov [esp+0x18], esp
        Push(c, c.edx);  // 006E63ED push edx
        c.edi = c.edi + c.ebx;  // 006E63EE add edi, ebx
        CallAt(c, 0x0011D5E0, 0x006E63F5);  // 006E63F0 call 0x0011D5E0
        c.eax = R32(c.edi);  // 006E63F5 mov eax, [edi]
        Push(c, c.eax);  // 006E63F7 push eax
        CallAt(c, R32(0x922B54u), 0x006E63FE);  // 006E63F8 call [0x00922B54]
        goto loc_006E64F3;  // 006E63FE jmp 0x006E64F3
    }
    if (c.ebp >= c.eax) {  // 006E6405 jb 0x006E6413
        c.ecx = c.esi + 0x3u;  // 006E6407 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006E640A push ecx
        Push(c, c.esi);  // 006E640B push esi
        c.ecx = c.edi;  // 006E640C mov ecx, edi
        CallAt(c, 0x00015A90, 0x006E6413);  // 006E640E call 0x00015A90
    }
    c.eax = R32(c.edi);  // 006E6413 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 006E6415 add eax, ebx
    c.eax = R32(c.eax);  // 006E6417 mov eax, [eax]
    Push(c, c.eax);  // 006E6419 push eax
    CallAt(c, 0x0011DB20, 0x006E641F);  // 006E641A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006E641F add esp, 0x04
    if (c.eax == 0) {  // 006E6424 jnz 0x006E642B
        c.eax = 0x922E94u;  // 006E6426 mov eax, 0x922E94
    }
    Push(c, 0xCF846B4Au);  // 006E642B push 0xCF846B4A
    c.ecx = c.eax;  // 006E6430 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006E6437);  // 006E6432 call 0x00458DA0
    c.edi = R32(0x921FDCu);  // 006E6437 mov edi, [0x00921FDC]
    c.edi = c.edi + 0xA64u;  // 006E643D add edi, 0xA64
    W32(c.esp + 0x10u, c.eax);  // 006E6443 mov [esp+0x10], eax
    if (c.ebp >= R32(c.edi + 0x8u)) {  // 006E644A jb 0x006E6458
        c.edx = c.esi + 0x3u;  // 006E644C lea edx, [esi+0x03]
        Push(c, c.edx);  // 006E644F push edx
        Push(c, c.esi);  // 006E6450 push esi
        c.ecx = c.edi;  // 006E6451 mov ecx, edi
        CallAt(c, 0x00015A90, 0x006E6458);  // 006E6453 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x10u);  // 006E6458 mov eax, [esp+0x10]
    c.edi = R32(c.edi);  // 006E645C mov edi, [edi]
    Push(c, c.ecx);  // 006E645E push ecx
    c.ecx = c.esp;  // 006E645F mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006E6461 mov [esp+0x18], esp
    Push(c, c.eax);  // 006E6465 push eax
    c.edi = c.edi + c.ebx;  // 006E6466 add edi, ebx
    CallAt(c, 0x0011D5E0, 0x006E646D);  // 006E6468 call 0x0011D5E0
    c.ecx = R32(c.edi);  // 006E646D mov ecx, [edi]
    Push(c, c.ecx);  // 006E646F push ecx
    CallAt(c, R32(0x922B54u), 0x006E6476);  // 006E6470 call [0x00922B54]
    c.edi = R32(0x921FDCu);  // 006E6476 mov edi, [0x00921FDC]
    c.eax = R32(c.edi + 0xA6Cu);  // 006E647C mov eax, [edi+0xA6C]
    c.edi = c.edi + 0xA64u;  // 006E6482 add edi, 0xA64
    c.esp = c.esp + 0x8u;  // 006E6488 add esp, 0x08
    if (c.ebp >= c.eax) {  // 006E648D jb 0x006E649B
        c.edx = c.esi + 0x3u;  // 006E648F lea edx, [esi+0x03]
        Push(c, c.edx);  // 006E6492 push edx
        Push(c, c.esi);  // 006E6493 push esi
        c.ecx = c.edi;  // 006E6494 mov ecx, edi
        CallAt(c, 0x00015A90, 0x006E649B);  // 006E6496 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 006E649B mov eax, [edi]
    Push(c, c.ecx);  // 006E649D push ecx
    c.eax = c.eax + c.ebx;  // 006E649E add eax, ebx
    c.eax = R32(c.eax);  // 006E64A0 mov eax, [eax]
    c.ecx = c.esp;  // 006E64A2 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006E64A4 mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 006E64A8 mov [ecx], eax
    CallAt(c, 0x0012DB50, 0x006E64AF);  // 006E64AA call 0x0012DB50
    c.edi = R32(0x921FDCu);  // 006E64AF mov edi, [0x00921FDC]
    c.edi = c.edi + 0xA64u;  // 006E64B5 add edi, 0xA64
    W32(c.esp + 0x14u, c.eax);  // 006E64BB mov [esp+0x14], eax
    c.eax = R32(c.edi + 0x8u);  // 006E64BF mov eax, [edi+0x08]
    c.esp = c.esp + 0x4u;  // 006E64C2 add esp, 0x04
    if (c.ebp >= c.eax) {  // 006E64C7 jb 0x006E64D5
        c.ecx = c.esi + 0x3u;  // 006E64C9 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006E64CC push ecx
        Push(c, c.esi);  // 006E64CD push esi
        c.ecx = c.edi;  // 006E64CE mov ecx, edi
        CallAt(c, 0x00015A90, 0x006E64D5);  // 006E64D0 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x10u);  // 006E64D5 mov edx, [esp+0x10]
    c.edi = R32(c.edi);  // 006E64D9 mov edi, [edi]
    Push(c, c.ecx);  // 006E64DB push ecx
    c.ecx = c.esp;  // 006E64DC mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006E64DE mov [esp+0x18], esp
    Push(c, c.edx);  // 006E64E2 push edx
    c.edi = c.edi + c.ebx;  // 006E64E3 add edi, ebx
    CallAt(c, 0x0011D5E0, 0x006E64EA);  // 006E64E5 call 0x0011D5E0
    c.eax = R32(c.edi);  // 006E64EA mov eax, [edi]
    Push(c, c.eax);  // 006E64EC push eax
    CallAt(c, R32(0x922C44u), 0x006E64F3);  // 006E64ED call [0x00922C44]
loc_006E64F3:
    c.ecx = R32(0x921FDCu);  // 006E64F3 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA6Cu);  // 006E64F9 mov eax, [ecx+0xA6C]
    c.esp = c.esp + 0x8u;  // 006E64FF add esp, 0x08
    c.esi = c.esi + 1u;  // 006E6502 inc esi
    c.ecx = 0u;  // 006E6503 xor ecx, ecx
    c.ebx = c.ebx + 0x4u;  // 006E6505 add ebx, 0x04
    c.edx = c.esi - 0x1u;  // 006E6508 lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 006E650D setl cl
    c.eax = c.ecx;  // 006E6510 mov eax, ecx
    if (c.eax != 0) goto loc_006E6363;  // 006E6514 jnz 0x006E6363
loc_006E651A:
    c.ecx = c.esp + 0x28u;  // 006E651A lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006E651E mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E652B);  // 006E6526 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 006E652B mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 006E652F pop edi
    c.esi = Pop(c);  // 006E6530 pop esi
    c.ebp = Pop(c);  // 006E6531 pop ebp
    W32(c.fs_base, c.ecx);  // 006E6532 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006E6539 pop ebx
    c.esp = c.esp + 0x14u;  // 006E653A add esp, 0x14
    return Ret(c);  // 006E653D ret
}

// BroLvl_mons1_OriginVecArray (006E6710): calls the script interface's ScrEnt_GetOrigin, DynArray_Reserve12_PROLOGUE, ScrCall_ScrEnt_GetTarget (2 times), the script interface's GScr_GetEntArray, the script interface's GScr_Delete (2 times), Vec3Vector_Assign_PROLOGUE, Scr_Free; sets the level object's bytes +0x10, +0x4C; in an SEH frame, its script strings released
void BroLvl_mons1_OriginVecArray(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006E6710 push 0xFFFFFFFF
    Push(c, 0x360A03u);  // 006E6712 push 0x360A03
    c.eax = R32(c.fs_base);  // 006E6717 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E671D push eax
    W32(c.fs_base, c.esp);  // 006E671E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 006E6725 sub esp, 0x34
    Push(c, c.ebx);  // 006E6728 push ebx
    c.ebx = 0u;  // 006E6729 xor ebx, ebx
    Push(c, c.esi);  // 006E672B push esi
    W32(c.esp + 0x14u, c.ebx);  // 006E672C mov [esp+0x14], ebx
    c.esi = 0u;  // 006E6730 xor esi, esi
    Push(c, c.edi);  // 006E6732 push edi
    W32(c.esp + 0x1Cu, c.ebx);  // 006E6733 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 006E6737 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.esi);  // 006E673B mov [esp+0x24], esi
    c.edi = R32(c.esp + 0x54u);  // 006E673F mov edi, [esp+0x54]
    Push(c, c.edi);  // 006E6743 push edi
    W32(c.esp + 0x4Cu, 0x1u);  // 006E6744 mov dword ptr [esp+0x4C], 0x01
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 006E674C mov byte ptr [esp+0x10], 0x01
    CallAt(c, R32(0x922214u), 0x006E6757);  // 006E6751 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E6757 add esp, 0x04
    if (c.eax == 0) goto loc_006E6852;  // 006E675C jz 0x006E6852
    Push(c, c.ebp);  // 006E6762 push ebp
    goto loc_006E6770;  // 006E6763 jmp 0x006E6770
loc_006E6765:
    c.esi = R32(c.esp + 0x28u);  // 006E6765 mov esi, [esp+0x28]
    c.esp = c.esp;  // 006E6769 lea esp, [esp]
loc_006E6770:
    c.eax = c.esp + 0x38u;  // 006E6770 lea eax, [esp+0x38]
    Push(c, c.edi);  // 006E6774 push edi
    Push(c, c.eax);  // 006E6775 push eax
    CallAt(c, R32(0x922B20u), 0x006E677C);  // 006E6776 call [0x00922B20]
    c.ecx = R32(c.eax + 0x8u);  // 006E677C mov ecx, [eax+0x08]
    c.ebp = R32(c.eax);  // 006E677F mov ebp, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 006E6781 mov ebx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 006E6784 add esp, 0x08
    c.edx = c.esi + 0x4u;  // 006E6787 lea edx, [esi+0x04]
    Push(c, c.edx);  // 006E678A push edx
    c.eax = c.esi + 0x1u;  // 006E678B lea eax, [esi+0x01]
    W32(c.esp + 0x38u, c.ecx);  // 006E678E mov [esp+0x38], ecx
    Push(c, c.eax);  // 006E6792 push eax
    c.ecx = c.esp + 0x28u;  // 006E6793 lea ecx, [esp+0x28]
    CallAt(c, 0x0045CDE0, 0x006E679C);  // 006E6797 call 0x0045CDE0
    c.edx = R32(c.esp + 0x20u);  // 006E679C mov edx, [esp+0x20]
    c.ecx = c.esi + c.esi * 2;  // 006E67A0 lea ecx, [esi+esi*2]
    c.eax = c.edx + c.ecx * 4;  // 006E67A3 lea eax, [edx+ecx*4]
    c.ecx = R32(c.esp + 0x34u);  // 006E67A6 mov ecx, [esp+0x34]
    W32(c.eax, c.ebp);  // 006E67AA mov [eax], ebp
    W32(c.eax + 0x4u, c.ebx);  // 006E67AC mov [eax+0x04], ebx
    c.edx = c.esp + 0x14u;  // 006E67AF lea edx, [esp+0x14]
    W32(c.eax + 0x8u, c.ecx);  // 006E67B3 mov [eax+0x08], ecx
    Push(c, c.edx);  // 006E67B6 push edx
    c.ecx = c.esp + 0x5Cu;  // 006E67B7 lea ecx, [esp+0x5C]
    CallAt(c, 0x00119E50, 0x006E67C0);  // 006E67BB call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x14u;  // 006E67C3 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 006E67C7 setz bl
    CallAt(c, 0x0011D640, 0x006E67CF);  // 006E67CA call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_006E683D;  // 006E67D1 jnz 0x006E683D
    c.eax = c.esp + 0x18u;  // 006E67D3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006E67D7 push eax
    c.ecx = c.esp + 0x5Cu;  // 006E67D8 lea ecx, [esp+0x5C]
    c.esi = c.edi;  // 006E67DC mov esi, edi
    CallAt(c, 0x00119E50, 0x006E67E3);  // 006E67DE call 0x00119E50
    Push(c, 0x0u);  // 006E67E3 push 0x00
    Push(c, 0x0u);  // 006E67E5 push 0x00
    Push(c, 0x0u);  // 006E67E7 push 0x00
    Push(c, 0xD786B4Cu);  // 006E67E9 push 0xD786B4C
    Push(c, c.eax);  // 006E67EE push eax
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 006E67EF mov byte ptr [esp+0x60], 0x02
    CallAt(c, R32(0x9221C4u), 0x006E67FA);  // 006E67F4 call [0x009221C4]
    c.edi = c.eax;  // 006E67FA mov edi, eax
    c.esp = c.esp + 0x14u;  // 006E67FC add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006E67FF lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.edi);  // 006E6803 mov [esp+0x58], edi
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 006E6807 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x006E6811);  // 006E680C call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 006E6811 mov al, byte ptr [esp+0x10]
    if ((c.eax & 0xFF) != 0) {  // 006E6817 jz 0x006E681F
        W8(c.esp + 0x10u, uint8_t((c.ebx & 0xFF)));  // 006E6819 mov byte ptr [esp+0x10], bl
        goto loc_006E6829;  // 006E681D jmp 0x006E6829
    }
    Push(c, c.esi);  // 006E681F push esi
    CallAt(c, R32(0x922540u), 0x006E6826);  // 006E6820 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006E6826 add esp, 0x04
loc_006E6829:
    Push(c, c.edi);  // 006E6829 push edi
    CallAt(c, R32(0x922214u), 0x006E6830);  // 006E682A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E6830 add esp, 0x04
    if (c.eax != 0) goto loc_006E6765;  // 006E6835 jnz 0x006E6765
    goto loc_006E684F;  // 006E683B jmp 0x006E684F
loc_006E683D:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 006E683D mov al, byte ptr [esp+0x10]
    if ((c.eax & 0xFF) != 0) goto loc_006E684F;  // 006E6843 jnz 0x006E684F
    Push(c, c.edi);  // 006E6845 push edi
    CallAt(c, R32(0x922540u), 0x006E684C);  // 006E6846 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006E684C add esp, 0x04
loc_006E684F:
    c.ebx = 0u;  // 006E684F xor ebx, ebx
    c.ebp = Pop(c);  // 006E6851 pop ebp
loc_006E6852:
    c.esi = R32(c.esp + 0x50u);  // 006E6852 mov esi, [esp+0x50]
    c.ecx = c.esp + 0x1Cu;  // 006E6856 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006E685A push ecx
    c.ecx = c.esi;  // 006E685B mov ecx, esi
    W32(c.esi, c.ebx);  // 006E685D mov [esi], ebx
    W32(c.esi + 0x4u, c.ebx);  // 006E685F mov [esi+0x04], ebx
    W32(c.esi + 0x8u, c.ebx);  // 006E6862 mov [esi+0x08], ebx
    CallAt(c, 0x0045C410, 0x006E686A);  // 006E6865 call 0x0045C410
    c.eax = R32(c.esp + 0x1Cu);  // 006E686A mov eax, [esp+0x1C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x18u, 0x1u);  // 006E6870 mov dword ptr [esp+0x18], 0x01
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 006E6878 mov byte ptr [esp+0x48], 0x00
    if (ua != ub) {  // 006E687D jz 0x006E6888
        Push(c, c.eax);  // 006E687F push eax
        CallAt(c, 0x002F5E10, 0x006E6885);  // 006E6880 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006E6885 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x40u);  // 006E6888 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 006E688C pop edi
    c.eax = c.esi;  // 006E688D mov eax, esi
    c.esi = Pop(c);  // 006E688F pop esi
    c.ebx = Pop(c);  // 006E6890 pop ebx
    W32(c.fs_base, c.ecx);  // 006E6891 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x40u;  // 006E6898 add esp, 0x40
    return Ret(c);  // 006E689B ret
}

// BroLvl_mons1_FreeAndReleaseTail (006E7140): calls Scr_Free; in an SEH frame, its script strings released
void BroLvl_mons1_FreeAndReleaseTail(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006E7140 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006E7146 push 0xFFFFFFFF
    Push(c, 0x360A39u);  // 006E7148 push 0x360A39
    Push(c, c.eax);  // 006E714D push eax
    W32(c.fs_base, c.esp);  // 006E714E mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x14u);  // 006E7155 mov eax, [esp+0x14]
    ua = c.eax;
    W32(c.esp + 0x8u, 0x0u);  // 006E715B mov dword ptr [esp+0x08], 0x00
    if (ua != 0) {  // 006E7163 jz 0x006E716E
        Push(c, c.eax);  // 006E7165 push eax
        CallAt(c, 0x002F5E10, 0x006E716B);  // 006E7166 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006E716B add esp, 0x04
    }
    c.ecx = c.esp + 0x38u;  // 006E716E lea ecx, [esp+0x38]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 006E7172 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E717F);  // 006E717A call 0x0011D640
    c.ecx = R32(c.esp);  // 006E717F mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 006E7182 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 006E7189 add esp, 0x0C
    return Ret(c);  // 006E718C ret
}

// BroLvl_mons1_Event3RailTreeburstEnts (006E7280): calls Scr_GetEntArray ("event3_rail_treeburst_ents"), DynArray_Resize (2 times), the script interface's Ent_UseBy, Scr_Free; sets the level object's byte +0x2C; in an SEH frame, its script strings released
void BroLvl_mons1_Event3RailTreeburstEnts(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006E7280 push 0xFFFFFFFF
    Push(c, 0x360A65u);  // 006E7282 push 0x360A65
    c.eax = R32(c.fs_base);  // 006E7287 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E728D push eax
    W32(c.fs_base, c.esp);  // 006E728E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006E7295 sub esp, 0x10
    Push(c, c.ebx);  // 006E7298 push ebx
    Push(c, 0x81AD04u);  // 006E7299 push 0x81AD04
    c.ecx = c.esp + 0x8u;  // 006E729E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006E72A7);  // 006E72A2 call 0x0011EB50
    c.ebx = 0u;  // 006E72A7 xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 006E72A9 mov [esp+0x1C], ebx
    W32(c.esp + 0x8u, c.ebx);  // 006E72AD mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 006E72B1 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006E72B5 mov [esp+0x10], ebx
    Push(c, c.ebx);  // 006E72B9 push ebx
    c.ecx = c.esp + 0xCu;  // 006E72BA lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006E72BE push ecx
    c.eax = 0x2D36ED4Eu;  // 006E72BF mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006E72C4 push eax
    c.edx = c.esp + 0x10u;  // 006E72C5 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006E72C9 push edx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006E72CA mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011F5D0, 0x006E72D4);  // 006E72CF call 0x0011F5D0
    c.ecx = R32(c.esp + 0x20u);  // 006E72D4 mov ecx, [esp+0x20]
    c.eax = 0u;  // 006E72D8 xor eax, eax
    c.esp = c.esp + 0x10u;  // 006E72DA add esp, 0x10
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006E72DF setnle al
    if (c.eax == c.ebx) goto loc_006E7377;  // 006E72E4 jz 0x006E7377
    Push(c, c.ebp);  // 006E72EA push ebp
    Push(c, c.esi);  // 006E72EB push esi
    Push(c, c.edi);  // 006E72EC push edi
    c.edi = 0u;  // 006E72ED xor edi, edi
    c.esi = 0x1u;  // 006E72EF mov esi, 0x01
loc_006E72F4:
    c.ebp = c.esi - 0x1u;  // 006E72F4 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006E72F9 jnb 0x006E7303
        c.eax = R32(c.esp + 0x14u);  // 006E72FB mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 006E72FF add eax, edi
        goto loc_006E7318;  // 006E7301 jmp 0x006E7318
    }
    c.ecx = c.esi + 0x3u;  // 006E7303 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006E7306 push ecx
    Push(c, c.esi);  // 006E7307 push esi
    c.ecx = c.esp + 0x1Cu;  // 006E7308 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006E7311);  // 006E730C call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 006E7311 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 006E7315 lea eax, [edi+edx*1]
loc_006E7318:
    c.eax = R32(c.eax);  // 006E7318 mov eax, [eax]
    Push(c, c.eax);  // 006E731A push eax
    CallAt(c, R32(0x922214u), 0x006E7321);  // 006E731B call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E7321 add esp, 0x04
    if (c.eax == 0) goto loc_006E735E;  // 006E7326 jz 0x006E735E
    if (c.ebp < R32(c.esp + 0x1Cu)) {  // 006E732C jnb 0x006E7337
        c.ecx = R32(c.esp + 0x14u);  // 006E732E mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 006E7332 lea eax, [edi+ecx*1]
        goto loc_006E734B;  // 006E7335 jmp 0x006E734B
    }
    c.edx = c.esi + 0x3u;  // 006E7337 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006E733A push edx
    Push(c, c.esi);  // 006E733B push esi
    c.ecx = c.esp + 0x1Cu;  // 006E733C lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006E7345);  // 006E7340 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 006E7345 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 006E7349 add eax, edi
loc_006E734B:
    c.ecx = R32(0x921FFCu);  // 006E734B mov ecx, [0x00921FFC]
    c.eax = R32(c.eax);  // 006E7351 mov eax, [eax]
    Push(c, c.ecx);  // 006E7353 push ecx
    Push(c, c.eax);  // 006E7354 push eax
    CallAt(c, R32(0x92252Cu), 0x006E735B);  // 006E7355 call [0x0092252C]
    c.esp = c.esp + 0x8u;  // 006E735B add esp, 0x08
loc_006E735E:
    c.ecx = R32(c.esp + 0x1Cu);  // 006E735E mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 006E7362 inc esi
    c.eax = 0u;  // 006E7363 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006E7365 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006E7368 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006E736D setl al
    if (c.eax != c.ebx) goto loc_006E72F4;  // 006E7372 jnz 0x006E72F4
    c.edi = Pop(c);  // 006E7374 pop edi
    c.esi = Pop(c);  // 006E7375 pop esi
    c.ebp = Pop(c);  // 006E7376 pop ebp
loc_006E7377:
    c.eax = R32(c.esp + 0x8u);  // 006E7377 mov eax, [esp+0x08]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 006E737B mov byte ptr [esp+0x1C], bl
    ua = c.eax; ub = c.ebx;
    c.ebx = Pop(c);  // 006E7381 pop ebx
    if (ua != ub) {  // 006E7382 jz 0x006E738D
        Push(c, c.eax);  // 006E7384 push eax
        CallAt(c, 0x002F5E10, 0x006E738A);  // 006E7385 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006E738A add esp, 0x04
    }
    c.ecx = c.esp;  // 006E738D lea ecx, [esp]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006E7390 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E739D);  // 006E7398 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006E739D mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 006E73A1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 006E73A8 add esp, 0x1C
    return Ret(c);  // 006E73AB ret
}

// BroLvl_mons1_ArrayThreads (006E73B0): calls DynArray_Resize (5 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; threads of BroLvl_mons1_PlayerCrashSpot; in an SEH frame, its script strings released
void BroLvl_mons1_ArrayThreads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006E73B0 push 0xFFFFFFFF
    Push(c, 0x360A77u);  // 006E73B2 push 0x360A77
    c.eax = R32(c.fs_base);  // 006E73B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E73BD push eax
    W32(c.fs_base, c.esp);  // 006E73BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006E73C5 sub esp, 0x0C
    Push(c, c.ebx);  // 006E73C8 push ebx
    Push(c, c.ebp);  // 006E73C9 push ebp
    Push(c, c.edi);  // 006E73CA push edi
    c.edi = 0u;  // 006E73CB xor edi, edi
    W32(c.esp + 0xCu, c.edi);  // 006E73CD mov [esp+0x0C], edi
    W32(c.esp + 0x10u, c.edi);  // 006E73D1 mov [esp+0x10], edi
    W32(c.esp + 0x14u, c.edi);  // 006E73D5 mov [esp+0x14], edi
    Push(c, 0x4u);  // 006E73D9 push 0x04
    Push(c, 0x1u);  // 006E73DB push 0x01
    c.ecx = c.esp + 0x14u;  // 006E73DD lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.edi);  // 006E73E1 mov [esp+0x28], edi
    CallAt(c, 0x00015A90, 0x006E73EA);  // 006E73E5 call 0x00015A90
    c.eax = R32(0x921FDCu);  // 006E73EA mov eax, [0x00921FDC]
    c.ebp = R32(c.esp + 0x14u);  // 006E73EF mov ebp, [esp+0x14]
    ua = c.ebp; ub = 0x1u;
    c.ecx = R32(c.eax + 0xA78u);  // 006E73F6 mov ecx, [eax+0xA78]
    c.ebx = R32(c.esp + 0xCu);  // 006E73FC mov ebx, [esp+0x0C]
    W32(c.ebx, c.ecx);  // 006E7400 mov [ebx], ecx
    if (ua <= ub) {  // 006E7402 jnbe 0x006E7419
        Push(c, 0x5u);  // 006E7404 push 0x05
        Push(c, 0x2u);  // 006E7406 push 0x02
        c.ecx = c.esp + 0x14u;  // 006E7408 lea ecx, [esp+0x14]
        CallAt(c, 0x00015A90, 0x006E7411);  // 006E740C call 0x00015A90
        c.ebx = R32(c.esp + 0xCu);  // 006E7411 mov ebx, [esp+0x0C]
        c.ebp = R32(c.esp + 0x14u);  // 006E7415 mov ebp, [esp+0x14]
    }
    ua = c.ebp; ub = 0x2u;
    c.edx = R32(0x921FDCu);  // 006E741C mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9FCu);  // 006E7422 mov eax, [edx+0x9FC]
    W32(c.ebx + 0x4u, c.eax);  // 006E7428 mov [ebx+0x04], eax
    if (ua <= ub) {  // 006E742B jnbe 0x006E7442
        Push(c, 0x6u);  // 006E742D push 0x06
        Push(c, 0x3u);  // 006E742F push 0x03
        c.ecx = c.esp + 0x14u;  // 006E7431 lea ecx, [esp+0x14]
        CallAt(c, 0x00015A90, 0x006E743A);  // 006E7435 call 0x00015A90
        c.ebx = R32(c.esp + 0xCu);  // 006E743A mov ebx, [esp+0x0C]
        c.ebp = R32(c.esp + 0x14u);  // 006E743E mov ebp, [esp+0x14]
    }
    ua = c.ebp; ub = 0x3u;
    c.ecx = R32(0x921FDCu);  // 006E7445 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x858u);  // 006E744B mov edx, [ecx+0x858]
    W32(c.ebx + 0x8u, c.edx);  // 006E7451 mov [ebx+0x08], edx
    if (ua <= ub) {  // 006E7454 jnbe 0x006E746B
        Push(c, 0x7u);  // 006E7456 push 0x07
        Push(c, 0x4u);  // 006E7458 push 0x04
        c.ecx = c.esp + 0x14u;  // 006E745A lea ecx, [esp+0x14]
        CallAt(c, 0x00015A90, 0x006E7463);  // 006E745E call 0x00015A90
        c.ebx = R32(c.esp + 0xCu);  // 006E7463 mov ebx, [esp+0x0C]
        c.ebp = R32(c.esp + 0x14u);  // 006E7467 mov ebp, [esp+0x14]
    }
    ua = c.ebp; ub = 0x4u;
    c.eax = R32(0x921FDCu);  // 006E746E mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA60u);  // 006E7473 mov ecx, [eax+0xA60]
    W32(c.ebx + 0xCu, c.ecx);  // 006E7479 mov [ebx+0x0C], ecx
    if (ua <= ub) {  // 006E747C jnbe 0x006E7493
        Push(c, 0x8u);  // 006E747E push 0x08
        Push(c, 0x5u);  // 006E7480 push 0x05
        c.ecx = c.esp + 0x14u;  // 006E7482 lea ecx, [esp+0x14]
        CallAt(c, 0x00015A90, 0x006E748B);  // 006E7486 call 0x00015A90
        c.ebx = R32(c.esp + 0xCu);  // 006E748B mov ebx, [esp+0x0C]
        c.ebp = R32(c.esp + 0x14u);  // 006E748F mov ebp, [esp+0x14]
    }
    c.edx = R32(0x921FDCu);  // 006E7493 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x938u);  // 006E7499 mov eax, [edx+0x938]
    W32(c.ebx + 0x10u, c.eax);  // 006E749F mov [ebx+0x10], eax
    c.ecx = R32(0x921FDCu);  // 006E74A2 mov ecx, [0x00921FDC]
    Push(c, c.esi);  // 006E74A8 push esi
    W32(c.ecx + 0x95Cu, c.edi);  // 006E74A9 mov [ecx+0x95C], edi
    c.esi = R32(0x921FFCu);  // 006E74AF mov esi, [0x00921FFC]
    Push(c, 0xCu);  // 006E74B5 push 0x0C
    CallAt(c, R32(0x922928u), 0x006E74BD);  // 006E74B7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006E74BD add esp, 0x04
    if (c.eax != c.edi) {  // 006E74C2 jz 0x006E74D6
        W32(c.eax, 0x7F5BA0u);  // 006E74C4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DB740u);  // 006E74CA mov dword ptr [eax+0x04], 0x6DB740
        W32(c.eax + 0x8u, c.esi);  // 006E74D1 mov [eax+0x08], esi
        goto loc_006E74D8;  // 006E74D4 jmp 0x006E74D8
    }
    c.eax = 0u;  // 006E74D6 xor eax, eax
loc_006E74D8:
    Push(c, c.edi);  // 006E74D8 push edi
    Push(c, c.eax);  // 006E74D9 push eax
    Push(c, c.esi);  // 006E74DA push esi
    Push(c, c.edi);  // 006E74DB push edi
    Push(c, c.edi);  // 006E74DC push edi
    Push(c, c.edi);  // 006E74DD push edi
    CallAt(c, R32(0x92216Cu), 0x006E74E4);  // 006E74DE call [0x0092216C]
    c.eax = 0u;  // 006E74E4 xor eax, eax
    c.esp = c.esp + 0x18u;  // 006E74E6 add esp, 0x18
    c.esi = 0u;  // 006E74E9 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.edi)) ? 1u : 0u);  // 006E74ED setnle al
    if (c.eax == c.edi) goto loc_006E7558;  // 006E74F2 jz 0x006E7558
loc_006E74F4:
    if (c.esi >= c.ebp) {  // 006E74F6 jb 0x006E7511
        c.eax = c.esi + 0x1u;  // 006E74F8 lea eax, [esi+0x01]
        c.edx = c.eax + 0x3u;  // 006E74FB lea edx, [eax+0x03]
        Push(c, c.edx);  // 006E74FE push edx
        Push(c, c.eax);  // 006E74FF push eax
        c.ecx = c.esp + 0x18u;  // 006E7500 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x006E7509);  // 006E7504 call 0x00015A90
        c.ebx = R32(c.esp + 0x10u);  // 006E7509 mov ebx, [esp+0x10]
        c.ebp = R32(c.esp + 0x18u);  // 006E750D mov ebp, [esp+0x18]
    }
    c.edi = R32(c.ebx + c.esi * 4);  // 006E7511 mov edi, [ebx+esi*4]
    Push(c, 0xCu);  // 006E7514 push 0x0C
    CallAt(c, R32(0x922928u), 0x006E751C);  // 006E7516 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006E751C add esp, 0x04
    if (c.eax != 0) {  // 006E7521 jz 0x006E7535
        W32(c.eax, 0x7F5BA0u);  // 006E7523 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DB740u);  // 006E7529 mov dword ptr [eax+0x04], 0x6DB740
        W32(c.eax + 0x8u, c.edi);  // 006E7530 mov [eax+0x08], edi
        goto loc_006E7537;  // 006E7533 jmp 0x006E7537
    }
    c.eax = 0u;  // 006E7535 xor eax, eax
loc_006E7537:
    Push(c, 0x0u);  // 006E7537 push 0x00
    Push(c, c.eax);  // 006E7539 push eax
    Push(c, c.edi);  // 006E753A push edi
    Push(c, 0x0u);  // 006E753B push 0x00
    Push(c, 0x0u);  // 006E753D push 0x00
    Push(c, 0x0u);  // 006E753F push 0x00
    CallAt(c, R32(0x92216Cu), 0x006E7547);  // 006E7541 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006E7547 add esp, 0x18
    c.esi = c.esi + 1u;  // 006E754A inc esi
    c.eax = 0u;  // 006E754B xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 006E754F setl al
    if (c.eax != 0) goto loc_006E74F4;  // 006E7554 jnz 0x006E74F4
    c.edi = 0u;  // 006E7556 xor edi, edi
loc_006E7558:
    ua = c.ebx; ub = c.edi;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006E755A mov dword ptr [esp+0x24], 0xFFFFFFFF
    c.esi = Pop(c);  // 006E7562 pop esi
    if (ua != ub) {  // 006E7563 jz 0x006E756E
        Push(c, c.ebx);  // 006E7565 push ebx
        CallAt(c, 0x002F5E10, 0x006E756B);  // 006E7566 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006E756B add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 006E756E mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 006E7572 pop edi
    c.ebp = Pop(c);  // 006E7573 pop ebp
    c.ebx = Pop(c);  // 006E7574 pop ebx
    W32(c.fs_base, c.ecx);  // 006E7575 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 006E757C add esp, 0x18
    return Ret(c);  // 006E757F ret
}

// BroLvl_mons1_EntArrayLoop (006E7580): calls Scr_GetEntArray, DynArray_Resize (2 times), the script interface's GScr_Delete, Scr_Free; sets the level object's byte +0x28; in an SEH frame, its script strings released
void BroLvl_mons1_EntArrayLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006E7580 push 0xFFFFFFFF
    Push(c, 0x360A91u);  // 006E7582 push 0x360A91
    c.eax = R32(c.fs_base);  // 006E7587 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E758D push eax
    W32(c.fs_base, c.esp);  // 006E758E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006E7595 sub esp, 0x0C
    Push(c, c.ebx);  // 006E7598 push ebx
    c.ebx = 0u;  // 006E7599 xor ebx, ebx
    W32(c.esp + 0x18u, c.ebx);  // 006E759B mov [esp+0x18], ebx
    W32(c.esp + 0x4u, c.ebx);  // 006E759F mov [esp+0x04], ebx
    W32(c.esp + 0x8u, c.ebx);  // 006E75A3 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 006E75A7 mov [esp+0x0C], ebx
    Push(c, c.ebx);  // 006E75AB push ebx
    c.ecx = c.esp + 0x8u;  // 006E75AC lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006E75B0 push ecx
    c.eax = 0x2D36ED4Eu;  // 006E75B1 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006E75B6 push eax
    c.edx = c.esp + 0x30u;  // 006E75B7 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006E75BB push edx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 006E75BC mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011F5D0, 0x006E75C6);  // 006E75C1 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x1Cu);  // 006E75C6 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 006E75CA xor eax, eax
    c.esp = c.esp + 0x10u;  // 006E75CC add esp, 0x10
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006E75D1 setnle al
    if (c.eax == c.ebx) goto loc_006E7662;  // 006E75D6 jz 0x006E7662
    Push(c, c.ebp);  // 006E75DC push ebp
    Push(c, c.esi);  // 006E75DD push esi
    Push(c, c.edi);  // 006E75DE push edi
    c.edi = 0u;  // 006E75DF xor edi, edi
    c.esi = 0x1u;  // 006E75E1 mov esi, 0x01
loc_006E75E6:
    c.ebp = c.esi - 0x1u;  // 006E75E6 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006E75EB jnb 0x006E75F5
        c.eax = R32(c.esp + 0x10u);  // 006E75ED mov eax, [esp+0x10]
        c.eax = c.eax + c.edi;  // 006E75F1 add eax, edi
        goto loc_006E760A;  // 006E75F3 jmp 0x006E760A
    }
    c.ecx = c.esi + 0x3u;  // 006E75F5 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006E75F8 push ecx
    Push(c, c.esi);  // 006E75F9 push esi
    c.ecx = c.esp + 0x18u;  // 006E75FA lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x006E7603);  // 006E75FE call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 006E7603 mov edx, [esp+0x10]
    c.eax = c.edi + c.edx * 1;  // 006E7607 lea eax, [edi+edx*1]
loc_006E760A:
    c.eax = R32(c.eax);  // 006E760A mov eax, [eax]
    Push(c, c.eax);  // 006E760C push eax
    CallAt(c, R32(0x922214u), 0x006E7613);  // 006E760D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E7613 add esp, 0x04
    if (c.eax == 0) goto loc_006E7649;  // 006E7618 jz 0x006E7649
    if (c.ebp < R32(c.esp + 0x18u)) {  // 006E761E jnb 0x006E7629
        c.ecx = R32(c.esp + 0x10u);  // 006E7620 mov ecx, [esp+0x10]
        c.eax = c.edi + c.ecx * 1;  // 006E7624 lea eax, [edi+ecx*1]
        goto loc_006E763D;  // 006E7627 jmp 0x006E763D
    }
    c.edx = c.esi + 0x3u;  // 006E7629 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006E762C push edx
    Push(c, c.esi);  // 006E762D push esi
    c.ecx = c.esp + 0x18u;  // 006E762E lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x006E7637);  // 006E7632 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 006E7637 mov eax, [esp+0x10]
    c.eax = c.eax + c.edi;  // 006E763B add eax, edi
loc_006E763D:
    c.eax = R32(c.eax);  // 006E763D mov eax, [eax]
    Push(c, c.eax);  // 006E763F push eax
    CallAt(c, R32(0x922540u), 0x006E7646);  // 006E7640 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006E7646 add esp, 0x04
loc_006E7649:
    c.ecx = R32(c.esp + 0x18u);  // 006E7649 mov ecx, [esp+0x18]
    c.esi = c.esi + 1u;  // 006E764D inc esi
    c.eax = 0u;  // 006E764E xor eax, eax
    c.edi = c.edi + 0x4u;  // 006E7650 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006E7653 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006E7658 setl al
    if (c.eax != c.ebx) goto loc_006E75E6;  // 006E765D jnz 0x006E75E6
    c.edi = Pop(c);  // 006E765F pop edi
    c.esi = Pop(c);  // 006E7660 pop esi
    c.ebp = Pop(c);  // 006E7661 pop ebp
loc_006E7662:
    c.eax = R32(c.esp + 0x4u);  // 006E7662 mov eax, [esp+0x04]
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 006E7666 mov byte ptr [esp+0x18], bl
    ua = c.eax; ub = c.ebx;
    c.ebx = Pop(c);  // 006E766C pop ebx
    if (ua != ub) {  // 006E766D jz 0x006E7678
        Push(c, c.eax);  // 006E766F push eax
        CallAt(c, 0x002F5E10, 0x006E7675);  // 006E7670 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006E7675 add esp, 0x04
    }
    c.ecx = c.esp + 0x20u;  // 006E7678 lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006E767C mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E7689);  // 006E7684 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 006E7689 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 006E768D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 006E7694 add esp, 0x18
    return Ret(c);  // 006E7697 ret
}

// BroLvl_mons1_Waterwheel (006E77C0): calls Scr_StartThread_ent_str_str_f_f_b_MONS1_73ABB0 ("waterwheel", "pitch", "stop_mill"); sets the level object's bytes +0x2C, +0x37, +0x28; in an SEH frame, its script strings released
void BroLvl_mons1_Waterwheel(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006E77C0 push 0xFFFFFFFF
    Push(c, 0x360AE7u);  // 006E77C2 push 0x360AE7
    c.eax = R32(c.fs_base);  // 006E77C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E77CD push eax
    W32(c.fs_base, c.esp);  // 006E77CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 006E77D5 sub esp, 0x18
    Push(c, c.esi);  // 006E77D8 push esi
    Push(c, c.edi);  // 006E77D9 push edi
    Push(c, 0x81AD5Cu);  // 006E77DA push 0x81AD5C
    c.ecx = c.esp + 0x1Cu;  // 006E77DF lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006E77E8);  // 006E77E3 call 0x0011EB50
    c.esi = c.eax;  // 006E77E8 mov esi, eax
    Push(c, 0x81AC44u);  // 006E77EA push 0x81AC44
    c.ecx = c.esp + 0x18u;  // 006E77EF lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, 0x0u);  // 006E77F3 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011EB50, 0x006E7800);  // 006E77FB call 0x0011EB50
    c.edi = c.eax;  // 006E7800 mov edi, eax
    Push(c, 0x81AD50u);  // 006E7802 push 0x81AD50
    c.ecx = c.esp + 0x14u;  // 006E7807 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006E780B mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011EB50, 0x006E7815);  // 006E7810 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB5Cu));  // 006E7815 movss xmm0, dword ptr [0x0083EB5C]
    Push(c, c.esi);  // 006E781D push esi
    c.ecx = c.esp + 0xFu;  // 006E781E lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 006E7822 push ecx
    c.edx = c.esp + 0x14u;  // 006E7823 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006E7827 push edx
    Push(c, c.edi);  // 006E7828 push edi
    Push(c, c.eax);  // 006E7829 push eax
    Push(c, c.ecx);  // 006E782A push ecx
    c.ecx = R32(c.esp + 0x48u);  // 006E782B mov ecx, [esp+0x48]
    c.eax = c.esp;  // 006E782F mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006E7831 mov [esp+0x34], esp
    Push(c, 0x6E4EE0u);  // 006E7835 push 0x6E4EE0
    Push(c, 0x0u);  // 006E783A push 0x00
    Push(c, 0x0u);  // 006E783C push 0x00
    Push(c, 0x0u);  // 006E783E push 0x00
    Push(c, 0x0u);  // 006E7840 push 0x00
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006E7842 mov byte ptr [esp+0x54], 0x02
    W8(c.esp + 0x37u, uint8_t(0x1u));  // 006E7847 mov byte ptr [esp+0x37], 0x01
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006E784C movss [esp+0x38], xmm0
    W32(c.eax, c.ecx);  // 006E7852 mov [eax], ecx
    CallAt(c, 0x0073ABB0, 0x006E7859);  // 006E7854 call 0x0073ABB0
    c.esp = c.esp + 0x2Cu;  // 006E7859 add esp, 0x2C
    c.ecx = c.esp + 0x10u;  // 006E785C lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 006E7860 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D640, 0x006E786A);  // 006E7865 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006E786A lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 006E786E mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x006E7878);  // 006E7873 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006E7878 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006E787C mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E7889);  // 006E7884 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 006E7889 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 006E788D pop edi
    W32(c.fs_base, c.ecx);  // 006E788E mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006E7895 pop esi
    c.esp = c.esp + 0x24u;  // 006E7896 add esp, 0x24
    return Ret(c);  // 006E7899 ret
}

// BroLvl_mons1_RollThread (006E78A0): calls Scr_StartThread_ent_str_str_f_f_b_MONS1_73ABB0 ("roll", "stop_mill"); sets the level object's byte +0x4C; in an SEH frame, its script strings released
void BroLvl_mons1_RollThread(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006E78A0 push 0xFFFFFFFF
    Push(c, 0x360B01u);  // 006E78A2 push 0x360B01
    c.eax = R32(c.fs_base);  // 006E78A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E78AD push eax
    W32(c.fs_base, c.esp);  // 006E78AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006E78B5 sub esp, 0x14
    Push(c, c.esi);  // 006E78B8 push esi
    Push(c, 0x81AC38u);  // 006E78B9 push 0x81AC38
    c.ecx = c.esp + 0x14u;  // 006E78BE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E78C7);  // 006E78C2 call 0x0011EB50
    c.esi = c.eax;  // 006E78C7 mov esi, eax
    Push(c, 0x81AD50u);  // 006E78C9 push 0x81AD50
    c.ecx = c.esp + 0x10u;  // 006E78CE lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0x0u);  // 006E78D2 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x006E78DF);  // 006E78DA call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB5Cu));  // 006E78DF movss xmm0, dword ptr [0x0083EB5C]
    Push(c, 0x922E90u);  // 006E78E7 push 0x922E90
    c.ecx = c.esp + 0xBu;  // 006E78EC lea ecx, [esp+0x0B]
    Push(c, c.ecx);  // 006E78F0 push ecx
    c.edx = c.esp + 0x10u;  // 006E78F1 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006E78F5 push edx
    Push(c, c.esi);  // 006E78F6 push esi
    Push(c, c.eax);  // 006E78F7 push eax
    Push(c, c.ecx);  // 006E78F8 push ecx
    c.ecx = R32(c.esp + 0x40u);  // 006E78F9 mov ecx, [esp+0x40]
    c.eax = c.esp;  // 006E78FD mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006E78FF mov [esp+0x2C], esp
    Push(c, 0x6E4EE0u);  // 006E7903 push 0x6E4EE0
    Push(c, 0x0u);  // 006E7908 push 0x00
    Push(c, 0x0u);  // 006E790A push 0x00
    Push(c, 0x0u);  // 006E790C push 0x00
    Push(c, 0x0u);  // 006E790E push 0x00
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 006E7910 mov byte ptr [esp+0x4C], 0x01
    W8(c.esp + 0x33u, uint8_t(0x0u));  // 006E7915 mov byte ptr [esp+0x33], 0x00
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006E791A movss [esp+0x34], xmm0
    W32(c.eax, c.ecx);  // 006E7920 mov [eax], ecx
    CallAt(c, 0x0073ABB0, 0x006E7927);  // 006E7922 call 0x0073ABB0
    c.esp = c.esp + 0x2Cu;  // 006E7927 add esp, 0x2C
    c.ecx = c.esp + 0xCu;  // 006E792A lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 006E792E mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x006E7938);  // 006E7933 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006E7938 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006E793C mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E7949);  // 006E7944 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 006E7949 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 006E794D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006E7954 pop esi
    c.esp = c.esp + 0x20u;  // 006E7955 add esp, 0x20
    return Ret(c);  // 006E7958 ret
}

// BroLvl_mons1_YawThread (006E7960): calls Scr_StartThread_ent_str_str_f_f_b_MONS1_73ABB0 ("yaw", "stop_mill"); in an SEH frame, its script strings released
void BroLvl_mons1_YawThread(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006E7960 push 0xFFFFFFFF
    Push(c, 0x360B1Bu);  // 006E7962 push 0x360B1B
    c.eax = R32(c.fs_base);  // 006E7967 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E796D push eax
    W32(c.fs_base, c.esp);  // 006E796E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006E7975 sub esp, 0x14
    Push(c, c.esi);  // 006E7978 push esi
    Push(c, 0x81AC40u);  // 006E7979 push 0x81AC40
    c.ecx = c.esp + 0x14u;  // 006E797E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E7987);  // 006E7982 call 0x0011EB50
    c.esi = c.eax;  // 006E7987 mov esi, eax
    Push(c, 0x81AD50u);  // 006E7989 push 0x81AD50
    c.ecx = c.esp + 0x10u;  // 006E798E lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0x0u);  // 006E7992 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x006E799F);  // 006E799A call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB5Cu));  // 006E799F movss xmm0, dword ptr [0x0083EB5C]
    Push(c, 0x922E90u);  // 006E79A7 push 0x922E90
    SetLow8(c.ecx, 0x1u);  // 006E79AC mov cl, 0x01
    W8(c.esp + 0x24u, uint8_t((c.ecx & 0xFF)));  // 006E79AE mov byte ptr [esp+0x24], cl
    W8(c.esp + 0xBu, uint8_t((c.ecx & 0xFF)));  // 006E79B2 mov byte ptr [esp+0x0B], cl
    c.ecx = c.esp + 0xBu;  // 006E79B6 lea ecx, [esp+0x0B]
    Push(c, c.ecx);  // 006E79BA push ecx
    c.edx = c.esp + 0x10u;  // 006E79BB lea edx, [esp+0x10]
    Push(c, c.edx);  // 006E79BF push edx
    Push(c, c.esi);  // 006E79C0 push esi
    Push(c, c.eax);  // 006E79C1 push eax
    Push(c, c.ecx);  // 006E79C2 push ecx
    c.ecx = R32(c.esp + 0x40u);  // 006E79C3 mov ecx, [esp+0x40]
    c.eax = c.esp;  // 006E79C7 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006E79C9 mov [esp+0x2C], esp
    Push(c, 0x6E4EE0u);  // 006E79CD push 0x6E4EE0
    Push(c, 0x0u);  // 006E79D2 push 0x00
    Push(c, 0x0u);  // 006E79D4 push 0x00
    Push(c, 0x0u);  // 006E79D6 push 0x00
    Push(c, 0x0u);  // 006E79D8 push 0x00
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006E79DA movss [esp+0x34], xmm0
    W32(c.eax, c.ecx);  // 006E79E0 mov [eax], ecx
    CallAt(c, 0x0073ABB0, 0x006E79E7);  // 006E79E2 call 0x0073ABB0
    c.esp = c.esp + 0x2Cu;  // 006E79E7 add esp, 0x2C
    c.ecx = c.esp + 0xCu;  // 006E79EA lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 006E79EE mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x006E79F8);  // 006E79F3 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006E79F8 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006E79FC mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E7A09);  // 006E7A04 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 006E7A09 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 006E7A0D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006E7A14 pop esi
    c.esp = c.esp + 0x20u;  // 006E7A15 add esp, 0x20
    return Ret(c);  // 006E7A18 ret
}

// BroLvl_mons1_HereComesThread (006E7A20): calls Scr_StartThread_ent_str_str_f_f_b_MONS1_73ABB0 (",d1BMON_E05LAC_SMI_Herecomest", "yaw", "stop_mill"); sets the level object's byte +0x4C; in an SEH frame, its script strings released
void BroLvl_mons1_HereComesThread(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006E7A20 push 0xFFFFFFFF
    Push(c, 0x360B35u);  // 006E7A22 push 0x360B35
    c.eax = R32(c.fs_base);  // 006E7A27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E7A2D push eax
    W32(c.fs_base, c.esp);  // 006E7A2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006E7A35 sub esp, 0x14
    LoadSS(c, 0, R32(0x81AD68u));  // 006E7A38 movss xmm0, dword ptr [0x0081AD68]
    Push(c, c.esi);  // 006E7A40 push esi
    Push(c, 0x81AC40u);  // 006E7A41 push 0x81AC40
    c.ecx = c.esp + 0x14u;  // 006E7A46 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006E7A4A movss [esp+0x0C], xmm0
    CallAt(c, 0x0011EB50, 0x006E7A55);  // 006E7A50 call 0x0011EB50
    c.esi = c.eax;  // 006E7A55 mov esi, eax
    Push(c, 0x81AD50u);  // 006E7A57 push 0x81AD50
    c.ecx = c.esp + 0x10u;  // 006E7A5C lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0x0u);  // 006E7A60 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x006E7A6D);  // 006E7A68 call 0x0011EB50
    Push(c, 0x922E90u);  // 006E7A6D push 0x922E90
    c.ecx = c.esp + 0xBu;  // 006E7A72 lea ecx, [esp+0x0B]
    Push(c, c.ecx);  // 006E7A76 push ecx
    c.edx = c.esp + 0x10u;  // 006E7A77 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006E7A7B push edx
    Push(c, c.esi);  // 006E7A7C push esi
    Push(c, c.eax);  // 006E7A7D push eax
    Push(c, c.ecx);  // 006E7A7E push ecx
    c.ecx = R32(c.esp + 0x40u);  // 006E7A7F mov ecx, [esp+0x40]
    c.eax = c.esp;  // 006E7A83 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006E7A85 mov [esp+0x2C], esp
    Push(c, 0x6E4EE0u);  // 006E7A89 push 0x6E4EE0
    Push(c, 0x0u);  // 006E7A8E push 0x00
    Push(c, 0x0u);  // 006E7A90 push 0x00
    Push(c, 0x0u);  // 006E7A92 push 0x00
    Push(c, 0x0u);  // 006E7A94 push 0x00
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 006E7A96 mov byte ptr [esp+0x4C], 0x01
    W8(c.esp + 0x33u, uint8_t(0x0u));  // 006E7A9B mov byte ptr [esp+0x33], 0x00
    W32(c.eax, c.ecx);  // 006E7AA0 mov [eax], ecx
    CallAt(c, 0x0073ABB0, 0x006E7AA7);  // 006E7AA2 call 0x0073ABB0
    c.esp = c.esp + 0x2Cu;  // 006E7AA7 add esp, 0x2C
    c.ecx = c.esp + 0xCu;  // 006E7AAA lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 006E7AAE mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x006E7AB8);  // 006E7AB3 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006E7AB8 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006E7ABC mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E7AC9);  // 006E7AC4 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 006E7AC9 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 006E7ACD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006E7AD4 pop esi
    c.esp = c.esp + 0x20u;  // 006E7AD5 add esp, 0x20
    return Ret(c);  // 006E7AD8 ret
}

// BroLvl_mons1_Event5MortarRunTreeburst (006E8330): calls Scr_GetEntArray ("event5_mortarRun_treeburst_ents"), DynArray_Resize, ScrObj_GetString_B18, DynArray_Resize ("trigger_multiple"), DynArray_Resize, the script interface's Ent_UseBy, Scr_Free; sets the level object's byte +0x34; in an SEH frame, its script strings released
void BroLvl_mons1_Event5MortarRunTreeburst(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006E8330 push 0xFFFFFFFF
    Push(c, 0x360C0Au);  // 006E8332 push 0x360C0A
    c.eax = R32(c.fs_base);  // 006E8337 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E833D push eax
    W32(c.fs_base, c.esp);  // 006E833E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 006E8345 sub esp, 0x18
    Push(c, c.edi);  // 006E8348 push edi
    c.edi = 0u;  // 006E8349 xor edi, edi
    Push(c, 0x81ADCCu);  // 006E834B push 0x81ADCC
    c.ecx = c.esp + 0xCu;  // 006E8350 lea ecx, [esp+0x0C]
    W32(c.esp + 0x8u, c.edi);  // 006E8354 mov [esp+0x08], edi
    CallAt(c, 0x0011EB50, 0x006E835D);  // 006E8358 call 0x0011EB50
    W32(c.esp + 0x24u, c.edi);  // 006E835D mov [esp+0x24], edi
    W32(c.esp + 0x10u, c.edi);  // 006E8361 mov [esp+0x10], edi
    W32(c.esp + 0x14u, c.edi);  // 006E8365 mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.edi);  // 006E8369 mov [esp+0x18], edi
    Push(c, c.edi);  // 006E836D push edi
    c.ecx = c.esp + 0x14u;  // 006E836E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006E8372 push ecx
    c.eax = 0x2D36ED4Eu;  // 006E8373 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006E8378 push eax
    c.edx = c.esp + 0x14u;  // 006E8379 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006E837D push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 006E837E mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x006E8388);  // 006E8383 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x28u);  // 006E8388 mov ecx, [esp+0x28]
    c.eax = 0u;  // 006E838C xor eax, eax
    c.esp = c.esp + 0x10u;  // 006E838E add esp, 0x10
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 006E8393 setnle al
    if (c.eax == c.edi) goto loc_006E84AF;  // 006E8398 jz 0x006E84AF
    Push(c, c.ebx);  // 006E839E push ebx
    Push(c, c.ebp);  // 006E839F push ebp
    Push(c, c.esi);  // 006E83A0 push esi
    c.esi = 0x1u;  // 006E83A1 mov esi, 0x01
loc_006E83A6:
    c.ebp = c.esi - 0x1u;  // 006E83A6 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006E83AB jnb 0x006E83B6
        c.eax = R32(c.esp + 0x1Cu);  // 006E83AD mov eax, [esp+0x1C]
        c.ecx = c.edi + c.eax * 1;  // 006E83B1 lea ecx, [edi+eax*1]
        goto loc_006E83CB;  // 006E83B4 jmp 0x006E83CB
    }
    c.ecx = c.esi + 0x3u;  // 006E83B6 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006E83B9 push ecx
    Push(c, c.esi);  // 006E83BA push esi
    c.ecx = c.esp + 0x24u;  // 006E83BB lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006E83C4);  // 006E83BF call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 006E83C4 mov edx, [esp+0x1C]
    c.ecx = c.edi + c.edx * 1;  // 006E83C8 lea ecx, [edi+edx*1]
loc_006E83CB:
    c.eax = c.esp + 0x18u;  // 006E83CB lea eax, [esp+0x18]
    Push(c, c.eax);  // 006E83CF push eax
    CallAt(c, 0x00119D00, 0x006E83D5);  // 006E83D0 call 0x00119D00
    c.edx = R32(c.esp + 0x10u);  // 006E83D5 mov edx, [esp+0x10]
    c.edx = c.edx | 0x1u;  // 006E83D9 or edx, 0x01
    Push(c, 0x832270u);  // 006E83DC push 0x832270
    Push(c, c.eax);  // 006E83E1 push eax
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 006E83E2 mov byte ptr [esp+0x38], 0x02
    W32(c.esp + 0x18u, c.edx);  // 006E83E7 mov [esp+0x18], edx
    CallAt(c, 0x0011D7C0, 0x006E83F0);  // 006E83EB call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006E83F0 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006E842E;  // 006E83F5 jz 0x006E842E
    if (c.ebp < R32(c.esp + 0x24u)) {  // 006E83FB jnb 0x006E8406
        c.ecx = R32(c.esp + 0x1Cu);  // 006E83FD mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 006E8401 lea eax, [edi+ecx*1]
        goto loc_006E841A;  // 006E8404 jmp 0x006E841A
    }
    c.edx = c.esi + 0x3u;  // 006E8406 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006E8409 push edx
    Push(c, c.esi);  // 006E840A push esi
    c.ecx = c.esp + 0x24u;  // 006E840B lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006E8414);  // 006E840F call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 006E8414 mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 006E8418 add eax, edi
loc_006E841A:
    c.ecx = R32(c.eax);  // 006E841A mov ecx, [eax]
    Push(c, c.ecx);  // 006E841C push ecx
    CallAt(c, R32(0x922214u), 0x006E8423);  // 006E841D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E8423 add esp, 0x04
    if (c.eax == 0) goto loc_006E842E;  // 006E8428 jz 0x006E842E
    SetLow8(c.ebx, 0x1u);  // 006E842A mov bl, 0x01
    goto loc_006E8430;  // 006E842C jmp 0x006E8430
loc_006E842E:
    SetLow8(c.ebx, 0u);  // 006E842E xor bl, bl
loc_006E8430:
    ua = uint32_t(R8(c.esp + 0x10u)); ub = 0x1u;
    W32(c.esp + 0x30u, 0x1u);  // 006E8435 mov dword ptr [esp+0x30], 0x01
    if ((ua & ub) != 0) {  // 006E843D jz 0x006E8453
        c.eax = R32(c.esp + 0x10u);  // 006E843F mov eax, [esp+0x10]
        c.eax = c.eax & 0xFFFFFFFEu;  // 006E8443 and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x18u;  // 006E8446 lea ecx, [esp+0x18]
        W32(c.esp + 0x10u, c.eax);  // 006E844A mov [esp+0x10], eax
        CallAt(c, 0x0011D640, 0x006E8453);  // 006E844E call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_006E848E;  // 006E8455 jz 0x006E848E
    if (c.ebp < R32(c.esp + 0x24u)) {  // 006E845B jnb 0x006E8466
        c.edx = R32(c.esp + 0x1Cu);  // 006E845D mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 006E8461 lea eax, [edi+edx*1]
        goto loc_006E847B;  // 006E8464 jmp 0x006E847B
    }
    c.eax = c.esi + 0x3u;  // 006E8466 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006E8469 push eax
    Push(c, c.esi);  // 006E846A push esi
    c.ecx = c.esp + 0x24u;  // 006E846B lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006E8474);  // 006E846F call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 006E8474 mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 006E8478 lea eax, [edi+ecx*1]
loc_006E847B:
    c.edx = R32(0x921FFCu);  // 006E847B mov edx, [0x00921FFC]
    c.eax = R32(c.eax);  // 006E8481 mov eax, [eax]
    Push(c, c.edx);  // 006E8483 push edx
    Push(c, c.eax);  // 006E8484 push eax
    CallAt(c, R32(0x92252Cu), 0x006E848B);  // 006E8485 call [0x0092252C]
    c.esp = c.esp + 0x8u;  // 006E848B add esp, 0x08
loc_006E848E:
    c.ecx = R32(c.esp + 0x24u);  // 006E848E mov ecx, [esp+0x24]
    c.esi = c.esi + 1u;  // 006E8492 inc esi
    c.edx = 0u;  // 006E8493 xor edx, edx
    c.eax = c.esi - 0x1u;  // 006E8495 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006E8498 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 006E849D setl dl
    c.eax = c.edx;  // 006E84A0 mov eax, edx
    if (c.eax != 0) goto loc_006E83A6;  // 006E84A4 jnz 0x006E83A6
    c.esi = Pop(c);  // 006E84AA pop esi
    c.ebp = Pop(c);  // 006E84AB pop ebp
    c.edi = 0u;  // 006E84AC xor edi, edi
    c.ebx = Pop(c);  // 006E84AE pop ebx
loc_006E84AF:
    c.eax = R32(c.esp + 0x10u);  // 006E84AF mov eax, [esp+0x10]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 006E84B5 mov byte ptr [esp+0x24], 0x00
    c.edi = Pop(c);  // 006E84BA pop edi
    if (ua != ub) {  // 006E84BB jz 0x006E84C6
        Push(c, c.eax);  // 006E84BD push eax
        CallAt(c, 0x002F5E10, 0x006E84C3);  // 006E84BE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006E84C3 add esp, 0x04
    }
    c.ecx = c.esp + 0x4u;  // 006E84C6 lea ecx, [esp+0x04]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006E84CA mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E84D7);  // 006E84D2 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 006E84D7 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 006E84DB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x24u;  // 006E84E2 add esp, 0x24
    return Ret(c);  // 006E84E5 ret
}

// BroLvl_mons1_Event6MillHoles (006E8EA0): calls the script interface's GScr_GetEntArray ("event6_millHole_1a"), DynArray_Resize, the script interface's GScr_GetEntArray ("event6_millHole_1b"), DynArray_Resize, the script interface's GScr_GetEntArray ("event6_millHole_1c"), DynArray_Resize, the script interface's GScr_GetEntArray ("event6_millHole_2"), DynArray_Resize, the script interface's GScr_GetEntArray ("event6_millHole_3"), DynArray_Resize, the script interface's GScr_GetEntArray ("event6_millHole_4"), DynArray_Resize (2 times), the script interface's GScr_Delete, Scr_Free; sets the level object's byte +0x3C; in an SEH frame, its script strings released
void BroLvl_mons1_Event6MillHoles(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006E8EA0 push 0xFFFFFFFF
    Push(c, 0x360D2Cu);  // 006E8EA2 push 0x360D2C
    c.eax = R32(c.fs_base);  // 006E8EA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E8EAD push eax
    W32(c.fs_base, c.esp);  // 006E8EAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006E8EB5 sub esp, 0x10
    Push(c, c.ebx);  // 006E8EB8 push ebx
    Push(c, c.ebp);  // 006E8EB9 push ebp
    c.ebx = 0u;  // 006E8EBA xor ebx, ebx
    Push(c, c.esi);  // 006E8EBC push esi
    Push(c, c.edi);  // 006E8EBD push edi
    W32(c.esp + 0x14u, c.ebx);  // 006E8EBE mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 006E8EC2 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 006E8EC6 mov [esp+0x1C], ebx
    Push(c, 0x81AF30u);  // 006E8ECA push 0x81AF30
    c.ecx = c.esp + 0x14u;  // 006E8ECF lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebx);  // 006E8ED3 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x006E8EDC);  // 006E8ED7 call 0x0011EB50
    Push(c, c.ebx);  // 006E8EDC push ebx
    Push(c, c.ebx);  // 006E8EDD push ebx
    Push(c, c.ebx);  // 006E8EDE push ebx
    c.eax = c.esp + 0x1Cu;  // 006E8EDF lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006E8EE3 push 0xD786B4C
    Push(c, c.eax);  // 006E8EE8 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 006E8EE9 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221C4u), 0x006E8EF4);  // 006E8EEE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006E8EF4 add esp, 0x14
    Push(c, 0x4u);  // 006E8EF7 push 0x04
    Push(c, 0x1u);  // 006E8EF9 push 0x01
    c.ecx = c.esp + 0x1Cu;  // 006E8EFB lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 006E8EFF mov esi, eax
    CallAt(c, 0x00015A90, 0x006E8F06);  // 006E8F01 call 0x00015A90
    c.ebp = R32(c.esp + 0x14u);  // 006E8F06 mov ebp, [esp+0x14]
    c.ecx = c.esp + 0x10u;  // 006E8F0A lea ecx, [esp+0x10]
    W32(c.ebp, c.esi);  // 006E8F0E mov [ebp], esi
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 006E8F11 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x006E8F1A);  // 006E8F15 call 0x0011D640
    Push(c, 0x81AF1Cu);  // 006E8F1A push 0x81AF1C
    c.ecx = c.esp + 0x14u;  // 006E8F1F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E8F28);  // 006E8F23 call 0x0011EB50
    Push(c, c.ebx);  // 006E8F28 push ebx
    Push(c, c.ebx);  // 006E8F29 push ebx
    Push(c, c.ebx);  // 006E8F2A push ebx
    c.ecx = c.esp + 0x1Cu;  // 006E8F2B lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006E8F2F push 0xD786B4C
    Push(c, c.ecx);  // 006E8F34 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 006E8F35 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9221C4u), 0x006E8F40);  // 006E8F3A call [0x009221C4]
    c.edi = R32(c.esp + 0x30u);  // 006E8F40 mov edi, [esp+0x30]
    c.esp = c.esp + 0x14u;  // 006E8F44 add esp, 0x14
    ua = c.edi; ub = 0x1u;
    c.esi = c.eax;  // 006E8F4A mov esi, eax
    if (ua <= ub) {  // 006E8F4C jnbe 0x006E8F63
        Push(c, 0x5u);  // 006E8F4E push 0x05
        Push(c, 0x2u);  // 006E8F50 push 0x02
        c.ecx = c.esp + 0x1Cu;  // 006E8F52 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x006E8F5B);  // 006E8F56 call 0x00015A90
        c.ebp = R32(c.esp + 0x14u);  // 006E8F5B mov ebp, [esp+0x14]
        c.edi = R32(c.esp + 0x1Cu);  // 006E8F5F mov edi, [esp+0x1C]
    }
    c.ecx = c.esp + 0x10u;  // 006E8F63 lea ecx, [esp+0x10]
    W32(c.ebp + 0x4u, c.esi);  // 006E8F67 mov [ebp+0x04], esi
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 006E8F6A mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x006E8F73);  // 006E8F6E call 0x0011D640
    Push(c, 0x81AF08u);  // 006E8F73 push 0x81AF08
    c.ecx = c.esp + 0x14u;  // 006E8F78 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E8F81);  // 006E8F7C call 0x0011EB50
    Push(c, c.ebx);  // 006E8F81 push ebx
    Push(c, c.ebx);  // 006E8F82 push ebx
    Push(c, c.ebx);  // 006E8F83 push ebx
    c.edx = c.esp + 0x1Cu;  // 006E8F84 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006E8F88 push 0xD786B4C
    Push(c, c.edx);  // 006E8F8D push edx
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 006E8F8E mov byte ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9221C4u), 0x006E8F99);  // 006E8F93 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006E8F99 add esp, 0x14
    ua = c.edi; ub = 0x2u;
    c.esi = c.eax;  // 006E8F9F mov esi, eax
    if (ua <= ub) {  // 006E8FA1 jnbe 0x006E8FB8
        Push(c, 0x6u);  // 006E8FA3 push 0x06
        Push(c, 0x3u);  // 006E8FA5 push 0x03
        c.ecx = c.esp + 0x1Cu;  // 006E8FA7 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x006E8FB0);  // 006E8FAB call 0x00015A90
        c.ebp = R32(c.esp + 0x14u);  // 006E8FB0 mov ebp, [esp+0x14]
        c.edi = R32(c.esp + 0x1Cu);  // 006E8FB4 mov edi, [esp+0x1C]
    }
    c.ecx = c.esp + 0x10u;  // 006E8FB8 lea ecx, [esp+0x10]
    W32(c.ebp + 0x8u, c.esi);  // 006E8FBC mov [ebp+0x08], esi
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 006E8FBF mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x006E8FC8);  // 006E8FC3 call 0x0011D640
    Push(c, 0x81AEF4u);  // 006E8FC8 push 0x81AEF4
    c.ecx = c.esp + 0x14u;  // 006E8FCD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E8FD6);  // 006E8FD1 call 0x0011EB50
    Push(c, c.ebx);  // 006E8FD6 push ebx
    Push(c, c.ebx);  // 006E8FD7 push ebx
    Push(c, c.ebx);  // 006E8FD8 push ebx
    c.eax = c.esp + 0x1Cu;  // 006E8FD9 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006E8FDD push 0xD786B4C
    Push(c, c.eax);  // 006E8FE2 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 006E8FE3 mov byte ptr [esp+0x3C], 0x04
    CallAt(c, R32(0x9221C4u), 0x006E8FEE);  // 006E8FE8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006E8FEE add esp, 0x14
    ua = c.edi; ub = 0x3u;
    c.esi = c.eax;  // 006E8FF4 mov esi, eax
    if (ua <= ub) {  // 006E8FF6 jnbe 0x006E900D
        Push(c, 0x7u);  // 006E8FF8 push 0x07
        Push(c, 0x4u);  // 006E8FFA push 0x04
        c.ecx = c.esp + 0x1Cu;  // 006E8FFC lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x006E9005);  // 006E9000 call 0x00015A90
        c.ebp = R32(c.esp + 0x14u);  // 006E9005 mov ebp, [esp+0x14]
        c.edi = R32(c.esp + 0x1Cu);  // 006E9009 mov edi, [esp+0x1C]
    }
    c.ecx = c.esp + 0x10u;  // 006E900D lea ecx, [esp+0x10]
    W32(c.ebp + 0xCu, c.esi);  // 006E9011 mov [ebp+0x0C], esi
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 006E9014 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x006E901D);  // 006E9018 call 0x0011D640
    Push(c, 0x81AEE0u);  // 006E901D push 0x81AEE0
    c.ecx = c.esp + 0x14u;  // 006E9022 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E902B);  // 006E9026 call 0x0011EB50
    Push(c, c.ebx);  // 006E902B push ebx
    Push(c, c.ebx);  // 006E902C push ebx
    Push(c, c.ebx);  // 006E902D push ebx
    c.ecx = c.esp + 0x1Cu;  // 006E902E lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006E9032 push 0xD786B4C
    Push(c, c.ecx);  // 006E9037 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 006E9038 mov byte ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x9221C4u), 0x006E9043);  // 006E903D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006E9043 add esp, 0x14
    ua = c.edi; ub = 0x4u;
    c.esi = c.eax;  // 006E9049 mov esi, eax
    if (ua <= ub) {  // 006E904B jnbe 0x006E9062
        Push(c, 0x8u);  // 006E904D push 0x08
        Push(c, 0x5u);  // 006E904F push 0x05
        c.ecx = c.esp + 0x1Cu;  // 006E9051 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x006E905A);  // 006E9055 call 0x00015A90
        c.ebp = R32(c.esp + 0x14u);  // 006E905A mov ebp, [esp+0x14]
        c.edi = R32(c.esp + 0x1Cu);  // 006E905E mov edi, [esp+0x1C]
    }
    c.ecx = c.esp + 0x10u;  // 006E9062 lea ecx, [esp+0x10]
    W32(c.ebp + 0x10u, c.esi);  // 006E9066 mov [ebp+0x10], esi
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 006E9069 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x006E9072);  // 006E906D call 0x0011D640
    Push(c, 0x81AECCu);  // 006E9072 push 0x81AECC
    c.ecx = c.esp + 0x14u;  // 006E9077 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E9080);  // 006E907B call 0x0011EB50
    Push(c, c.ebx);  // 006E9080 push ebx
    Push(c, c.ebx);  // 006E9081 push ebx
    Push(c, c.ebx);  // 006E9082 push ebx
    c.edx = c.esp + 0x1Cu;  // 006E9083 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006E9087 push 0xD786B4C
    Push(c, c.edx);  // 006E908C push edx
    W8(c.esp + 0x3Cu, uint8_t(0x6u));  // 006E908D mov byte ptr [esp+0x3C], 0x06
    CallAt(c, R32(0x9221C4u), 0x006E9098);  // 006E9092 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006E9098 add esp, 0x14
    ua = c.edi; ub = 0x5u;
    c.esi = c.eax;  // 006E909E mov esi, eax
    if (ua <= ub) {  // 006E90A0 jnbe 0x006E90B7
        Push(c, 0x9u);  // 006E90A2 push 0x09
        Push(c, 0x6u);  // 006E90A4 push 0x06
        c.ecx = c.esp + 0x1Cu;  // 006E90A6 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x006E90AF);  // 006E90AA call 0x00015A90
        c.ebp = R32(c.esp + 0x14u);  // 006E90AF mov ebp, [esp+0x14]
        c.edi = R32(c.esp + 0x1Cu);  // 006E90B3 mov edi, [esp+0x1C]
    }
    c.ecx = c.esp + 0x10u;  // 006E90B7 lea ecx, [esp+0x10]
    W32(c.ebp + 0x14u, c.esi);  // 006E90BB mov [ebp+0x14], esi
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 006E90BE mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x006E90C7);  // 006E90C2 call 0x0011D640
    c.eax = 0u;  // 006E90C7 xor eax, eax
    c.esi = 0u;  // 006E90C9 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebx)) ? 1u : 0u);  // 006E90CD setnle al
    if (c.eax == c.ebx) goto loc_006E910B;  // 006E90D2 jz 0x006E910B
loc_006E90D4:
    if (c.esi >= c.edi) {  // 006E90D6 jb 0x006E90F1
        c.eax = c.esi + 0x1u;  // 006E90D8 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 006E90DB lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006E90DE push ecx
        Push(c, c.eax);  // 006E90DF push eax
        c.ecx = c.esp + 0x1Cu;  // 006E90E0 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x006E90E9);  // 006E90E4 call 0x00015A90
        c.ebp = R32(c.esp + 0x14u);  // 006E90E9 mov ebp, [esp+0x14]
        c.edi = R32(c.esp + 0x1Cu);  // 006E90ED mov edi, [esp+0x1C]
    }
    c.eax = R32(c.ebp + c.esi * 4);  // 006E90F1 mov eax, [ebp+esi*4]
    Push(c, c.eax);  // 006E90F5 push eax
    CallAt(c, R32(0x922540u), 0x006E90FC);  // 006E90F6 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006E90FC add esp, 0x04
    c.esi = c.esi + 1u;  // 006E90FF inc esi
    c.eax = 0u;  // 006E9100 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 006E9104 setl al
    if (c.eax != c.ebx) goto loc_006E90D4;  // 006E9109 jnz 0x006E90D4
loc_006E910B:
    ua = c.ebp; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006E910D mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != ub) {  // 006E9115 jz 0x006E9120
        Push(c, c.ebp);  // 006E9117 push ebp
        CallAt(c, 0x002F5E10, 0x006E911D);  // 006E9118 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006E911D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 006E9120 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 006E9124 pop edi
    c.esi = Pop(c);  // 006E9125 pop esi
    c.ebp = Pop(c);  // 006E9126 pop ebp
    c.ebx = Pop(c);  // 006E9127 pop ebx
    W32(c.fs_base, c.ecx);  // 006E9128 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 006E912F add esp, 0x1C
    return Ret(c);  // 006E9132 ret
}

// BroLvl_mons1_SnyderTargetnameLoop (006E9140): calls DynArray_Resize, ScrCall_ScrEnt_GetTargetname, DynArray_Resize ("snyder"), DynArray_Resize (3 times); in an SEH frame, its script strings released
void BroLvl_mons1_SnyderTargetnameLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006E9140 mov eax, fs:[0x00000000]
    c.ecx = R32(0x921FDCu);  // 006E9146 mov ecx, [0x00921FDC]
    Push(c, 0xFFFFFFFFu);  // 006E914C push 0xFFFFFFFF
    Push(c, 0x360D3Eu);  // 006E914E push 0x360D3E
    Push(c, c.eax);  // 006E9153 push eax
    W32(c.fs_base, c.esp);  // 006E9154 mov fs:[0x00000000], esp
    c.eax = R32(c.ecx + 0xA6Cu);  // 006E915B mov eax, [ecx+0xA6C]
    c.esp = c.esp - 0x8u;  // 006E9161 sub esp, 0x08
    Push(c, c.ebx);  // 006E9164 push ebx
    Push(c, c.ebp);  // 006E9165 push ebp
    c.ebp = R32(0x922EC0u);  // 006E9166 mov ebp, [0x00922EC0]
    c.edx = 0u;  // 006E916C xor edx, edx
    Push(c, c.esi);  // 006E916E push esi
    c.esi = 0u;  // 006E916F xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 006E9173 setnle dl
    Push(c, c.edi);  // 006E9176 push edi
    c.eax = c.edx;  // 006E9177 mov eax, edx
    if (c.eax == 0) goto loc_006E91F7;  // 006E917B jz 0x006E91F7
    c.ecx = c.ecx;  // 006E917D lea ecx, [ecx]
loc_006E9180:
    c.eax = R32(c.ecx + 0xA6Cu);  // 006E9180 mov eax, [ecx+0xA6C]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0xA64u;  // 006E9188 lea edi, [ecx+0xA64]
    if (ua < ub) {  // 006E918E jnb 0x006E9197
        c.eax = R32(c.edi);  // 006E9190 mov eax, [edi]
        c.ecx = c.eax + c.esi * 4;  // 006E9192 lea ecx, [eax+esi*4]
        goto loc_006E91AB;  // 006E9195 jmp 0x006E91AB
    }
    c.eax = c.esi + 0x1u;  // 006E9197 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006E919A lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006E919D push ecx
    Push(c, c.eax);  // 006E919E push eax
    c.ecx = c.edi;  // 006E919F mov ecx, edi
    CallAt(c, 0x00015A90, 0x006E91A6);  // 006E91A1 call 0x00015A90
    c.edx = R32(c.edi);  // 006E91A6 mov edx, [edi]
    c.ecx = c.edx + c.esi * 4;  // 006E91A8 lea ecx, [edx+esi*4]
loc_006E91AB:
    c.eax = c.esp + 0x14u;  // 006E91AB lea eax, [esp+0x14]
    Push(c, c.eax);  // 006E91AF push eax
    CallAt(c, 0x00119EF0, 0x006E91B5);  // 006E91B0 call 0x00119EF0
    Push(c, 0x81A9BCu);  // 006E91B5 push 0x81A9BC
    Push(c, c.eax);  // 006E91BA push eax
    W32(c.esp + 0x28u, 0x0u);  // 006E91BB mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D7C0, 0x006E91C8);  // 006E91C3 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006E91C8 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006E91CB lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006E91CF mov bl, al
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006E91D1 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E91DE);  // 006E91D9 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = R32(0x921FDCu);  // 006E91E0 mov ecx, [0x00921FDC]
    if (ua == 0) {  // 006E91E6 jnz 0x006E91F5
        c.eax = R32(c.ecx + 0xA6Cu);  // 006E91E8 mov eax, [ecx+0xA6C]
        c.esi = c.esi + 1u;  // 006E91EE inc esi
        if (int32_t(c.esi) < int32_t(c.eax)) goto loc_006E9180;  // 006E91F1 jl 0x006E9180
        goto loc_006E91F7;  // 006E91F3 jmp 0x006E91F7
    }
    c.ebp = c.esi;  // 006E91F5 mov ebp, esi
loc_006E91F7:
    c.eax = R32(c.ecx + 0xA6Cu);  // 006E91F7 mov eax, [ecx+0xA6C]
    ua = c.eax;
    c.esi = c.ecx + 0xA64u;  // 006E91FF lea esi, [ecx+0xA64]
    if (int32_t(ua) == 0) {  // 006E9205 jnbe 0x006E9218
        Push(c, 0x4u);  // 006E9207 push 0x04
        Push(c, 0x1u);  // 006E9209 push 0x01
        c.ecx = c.esi;  // 006E920B mov ecx, esi
        CallAt(c, 0x00015A90, 0x006E9212);  // 006E920D call 0x00015A90
        c.ecx = R32(0x921FDCu);  // 006E9212 mov ecx, [0x00921FDC]
    }
    c.esi = R32(c.esi);  // 006E9218 mov esi, [esi]
    c.edx = R32(c.esi);  // 006E921A mov edx, [esi]
    c.eax = R32(c.ecx + 0xA6Cu);  // 006E921C mov eax, [ecx+0xA6C]
    ua = c.ebp; ub = c.eax;
    c.esi = c.ecx + 0xA64u;  // 006E9224 lea esi, [ecx+0xA64]
    W32(c.esp + 0x10u, c.edx);  // 006E922A mov [esp+0x10], edx
    if (ua >= ub) {  // 006E922E jb 0x006E9245
        c.eax = c.ebp + 0x4u;  // 006E9230 lea eax, [ebp+0x04]
        Push(c, c.eax);  // 006E9233 push eax
        c.ecx = c.ebp + 0x1u;  // 006E9234 lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 006E9237 push ecx
        c.ecx = c.esi;  // 006E9238 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006E923F);  // 006E923A call 0x00015A90
        c.ecx = R32(0x921FDCu);  // 006E923F mov ecx, [0x00921FDC]
    }
    c.eax = R32(c.esi);  // 006E9245 mov eax, [esi]
    c.edi = c.ebp * 4;  // 006E9247 lea edi, [ebp*4]
    c.ebx = R32(c.eax + c.edi * 1);  // 006E924E mov ebx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006E9251 add eax, edi
    c.eax = R32(c.ecx + 0xA6Cu);  // 006E9253 mov eax, [ecx+0xA6C]
    ua = c.eax;
    c.esi = c.ecx + 0xA64u;  // 006E925B lea esi, [ecx+0xA64]
    if (int32_t(ua) == 0) {  // 006E9261 jnbe 0x006E926E
        Push(c, 0x4u);  // 006E9263 push 0x04
        Push(c, 0x1u);  // 006E9265 push 0x01
        c.ecx = c.esi;  // 006E9267 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006E926E);  // 006E9269 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006E926E mov esi, [esi]
    W32(c.esi, c.ebx);  // 006E9270 mov [esi], ebx
    c.esi = R32(0x921FDCu);  // 006E9272 mov esi, [0x00921FDC]
    c.eax = R32(c.esi + 0xA6Cu);  // 006E9278 mov eax, [esi+0xA6C]
    c.esi = c.esi + 0xA64u;  // 006E927E add esi, 0xA64
    if (c.ebp < c.eax) {  // 006E9286 jnb 0x006E92A5
        c.esi = R32(c.esi);  // 006E9288 mov esi, [esi]
        c.edx = R32(c.esp + 0x10u);  // 006E928A mov edx, [esp+0x10]
        c.esi = c.esi + c.edi;  // 006E928E add esi, edi
        c.edi = Pop(c);  // 006E9290 pop edi
        W32(c.esi, c.edx);  // 006E9291 mov [esi], edx
        c.esi = Pop(c);  // 006E9293 pop esi
        c.ebp = Pop(c);  // 006E9294 pop ebp
        c.ebx = Pop(c);  // 006E9295 pop ebx
        c.ecx = R32(c.esp + 0x8u);  // 006E9296 mov ecx, [esp+0x08]
        W32(c.fs_base, c.ecx);  // 006E929A mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x14u;  // 006E92A1 add esp, 0x14
        return Ret(c);  // 006E92A4 ret
    }
    c.eax = c.ebp + 0x4u;  // 006E92A5 lea eax, [ebp+0x04]
    Push(c, c.eax);  // 006E92A8 push eax
    c.ebp = c.ebp + 1u;  // 006E92A9 inc ebp
    Push(c, c.ebp);  // 006E92AA push ebp
    c.ecx = c.esi;  // 006E92AB mov ecx, esi
    CallAt(c, 0x00015A90, 0x006E92B2);  // 006E92AD call 0x00015A90
    c.esi = R32(c.esi);  // 006E92B2 mov esi, [esi]
    c.ecx = R32(c.esp + 0x10u);  // 006E92B4 mov ecx, [esp+0x10]
    c.esi = c.esi + c.edi;  // 006E92B8 add esi, edi
    c.edi = Pop(c);  // 006E92BA pop edi
    W32(c.esi, c.ecx);  // 006E92BB mov [esi], ecx
    c.ecx = R32(c.esp + 0x14u);  // 006E92BD mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 006E92C1 pop esi
    c.ebp = Pop(c);  // 006E92C2 pop ebp
    c.ebx = Pop(c);  // 006E92C3 pop ebx
    W32(c.fs_base, c.ecx);  // 006E92C4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 006E92CB add esp, 0x14
    return Ret(c);  // 006E92CE ret
}

// BroLvl_mons1_CopyEntArrayLoop (006EB0D0): calls PtrVector_Assign_PROLOGUE_45C270, DynArray_Resize, the script interface's ScrEnt_GetOrigin (3 times), DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, Scr_Free; in an SEH frame, its script strings released
void BroLvl_mons1_CopyEntArrayLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 006EB0D0 push 0xFFFFFFFF
    Push(c, 0x360E65u);  // 006EB0D2 push 0x360E65
    c.eax = R32(c.fs_base);  // 006EB0D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EB0DD push eax
    W32(c.fs_base, c.esp);  // 006EB0DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x6Cu;  // 006EB0E5 sub esp, 0x6C
    Push(c, c.ebx);  // 006EB0E8 push ebx
    Push(c, c.ebp);  // 006EB0E9 push ebp
    Push(c, c.esi);  // 006EB0EA push esi
    Push(c, c.edi);  // 006EB0EB push edi
    c.ecx = R32(0x921FDCu);  // 006EB0EC mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x90u;  // 006EB0F2 lea eax, [esp+0x90]
    c.ebx = 0u;  // 006EB0F9 xor ebx, ebx
    Push(c, c.eax);  // 006EB0FB push eax
    c.ecx = c.ecx + 0x9A4u;  // 006EB0FC add ecx, 0x9A4
    W32(c.esp + 0x88u, c.ebx);  // 006EB102 mov [esp+0x88], ebx
    CallAt(c, 0x0045C270, 0x006EB10E);  // 006EB109 call 0x0045C270
    c.edi = R32(0x921FDCu);  // 006EB10E mov edi, [0x00921FDC]
    c.eax = R32(c.edi + 0x9ACu);  // 006EB114 mov eax, [edi+0x9AC]
    c.ecx = 0u;  // 006EB11A xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 006EB11E setnle cl
    c.eax = c.ecx;  // 006EB121 mov eax, ecx
    if (c.eax == c.ebx) goto loc_006EB270;  // 006EB125 jz 0x006EB270
    c.esi = 0x1u;  // 006EB12B mov esi, 0x01
loc_006EB130:
    c.eax = R32(c.edi + 0x9ACu);  // 006EB130 mov eax, [edi+0x9AC]
    c.edi = c.edi + 0x9A4u;  // 006EB136 add edi, 0x9A4
    c.ebp = c.esi - 0x1u;  // 006EB13C lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 006EB141 jb 0x006EB14F
        c.edx = c.esi + 0x3u;  // 006EB143 lea edx, [esi+0x03]
        Push(c, c.edx);  // 006EB146 push edx
        Push(c, c.esi);  // 006EB147 push esi
        c.ecx = c.edi;  // 006EB148 mov ecx, edi
        CallAt(c, 0x00015A90, 0x006EB14F);  // 006EB14A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 006EB14F mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 006EB151 add eax, ebx
    c.eax = R32(c.eax);  // 006EB153 mov eax, [eax]
    Push(c, c.eax);  // 006EB155 push eax
    c.ecx = c.esp + 0x50u;  // 006EB156 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 006EB15A push ecx
    CallAt(c, R32(0x922B20u), 0x006EB161);  // 006EB15B call [0x00922B20]
    c.edx = R32(c.eax);  // 006EB161 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006EB163 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 006EB166 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 006EB16A mov edx, [eax+0x08]
    c.eax = R32(0x921FFCu);  // 006EB16D mov eax, [0x00921FFC]
    W32(c.esp + 0x34u, c.ecx);  // 006EB172 mov [esp+0x34], ecx
    Push(c, c.eax);  // 006EB176 push eax
    c.ecx = c.esp + 0x64u;  // 006EB177 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 006EB17B push ecx
    W32(c.esp + 0x40u, c.edx);  // 006EB17C mov [esp+0x40], edx
    CallAt(c, R32(0x922B20u), 0x006EB186);  // 006EB180 call [0x00922B20]
    c.edx = R32(c.eax);  // 006EB186 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006EB188 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 006EB18B mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x8u);  // 006EB18F mov edx, [eax+0x08]
    c.eax = R32(0x921FFCu);  // 006EB192 mov eax, [0x00921FFC]
    W32(c.esp + 0x30u, c.ecx);  // 006EB197 mov [esp+0x30], ecx
    Push(c, c.eax);  // 006EB19B push eax
    c.ecx = c.esp + 0x78u;  // 006EB19C lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 006EB1A0 push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 006EB1A1 mov [esp+0x3C], edx
    CallAt(c, R32(0x922B20u), 0x006EB1AB);  // 006EB1A5 call [0x00922B20]
    c.edx = R32(c.eax);  // 006EB1AB mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006EB1AD mov ecx, [eax+0x04]
    c.edi = R32(0x921FDCu);  // 006EB1B0 mov edi, [0x00921FDC]
    W32(c.esp + 0x28u, c.edx);  // 006EB1B6 mov [esp+0x28], edx
    c.edx = R32(c.eax + 0x8u);  // 006EB1BA mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 006EB1BD movss xmm0, dword ptr [esp+0x28]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006EB1C3 movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006EB1C9 movss xmm0, dword ptr [esp+0x38]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006EB1CF movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 006EB1D5 movss xmm0, dword ptr [esp+0x48]
    c.edi = c.edi + 0x9A4u;  // 006EB1DB add edi, 0x9A4
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006EB1E1 movss [esp+0x54], xmm0
    c.eax = R32(c.edi + 0x8u);  // 006EB1E7 mov eax, [edi+0x08]
    c.esp = c.esp + 0x18u;  // 006EB1EA add esp, 0x18
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x14u, c.ecx);  // 006EB1EF mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.edx);  // 006EB1F3 mov [esp+0x18], edx
    if (ua >= ub) {  // 006EB1F7 jb 0x006EB205
        c.eax = c.esi + 0x3u;  // 006EB1F9 lea eax, [esi+0x03]
        Push(c, c.eax);  // 006EB1FC push eax
        Push(c, c.esi);  // 006EB1FD push esi
        c.ecx = c.edi;  // 006EB1FE mov ecx, edi
        CallAt(c, 0x00015A90, 0x006EB205);  // 006EB200 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 006EB205 mov edi, [edi]
    c.ecx = R32(c.edi + c.ebx * 1);  // 006EB207 mov ecx, [edi+ebx*1]
    c.edi = c.edi + c.ebx;  // 006EB20A add edi, ebx
    Push(c, c.ecx);  // 006EB20C push ecx
    c.edx = c.esp + 0x74u;  // 006EB20D lea edx, [esp+0x74]
    Push(c, c.edx);  // 006EB211 push edx
    CallAt(c, R32(0x922B20u), 0x006EB218);  // 006EB212 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006EB218 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 006EB21A mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 006EB21E mov edx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 006EB221 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 006EB225 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x3Cu;  // 006EB228 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 006EB22C push ecx
    c.edx = c.esp + 0x4Cu;  // 006EB22D lea edx, [esp+0x4C]
    Push(c, c.edx);  // 006EB231 push edx
    W32(c.esp + 0x58u, c.eax);  // 006EB232 mov [esp+0x58], eax
    CallAt(c, R32(0x922268u), 0x006EB23C);  // 006EB236 call [0x00922268]
    x87_push(c, double(F(c.esp + 0xACu)));  // 006EB23C fld [esp+0xAC]
    c.esp = c.esp + 0x10u;  // 006EB243 add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006EB246 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006EB248 fstp st0
    if (da >= db) goto loc_006EB2AE;  // 006EB24A jnb 0x006EB2AE
    c.edi = R32(0x921FDCu);  // 006EB24C mov edi, [0x00921FDC]
    c.eax = R32(c.edi + 0x9ACu);  // 006EB252 mov eax, [edi+0x9AC]
    c.esi = c.esi + 1u;  // 006EB258 inc esi
    c.edx = 0u;  // 006EB259 xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 006EB25B add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 006EB25E lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 006EB263 setl dl
    c.eax = c.edx;  // 006EB266 mov eax, edx
    if (c.eax != 0) goto loc_006EB130;  // 006EB26A jnz 0x006EB130
loc_006EB270:
    c.esi = R32(c.esp + 0x8Cu);  // 006EB270 mov esi, [esp+0x8C]
    W8(c.esi, uint8_t(0x0u));  // 006EB277 mov byte ptr [esi], 0x00
loc_006EB27A:
    c.eax = R32(c.esp + 0x90u);  // 006EB27A mov eax, [esp+0x90]
    ua = c.eax;
    W32(c.esp + 0x84u, 0xFFFFFFFFu);  // 006EB283 mov dword ptr [esp+0x84], 0xFFFFFFFF
    if (ua != 0) {  // 006EB28E jz 0x006EB299
        Push(c, c.eax);  // 006EB290 push eax
        CallAt(c, 0x002F5E10, 0x006EB296);  // 006EB291 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EB296 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x7Cu);  // 006EB299 mov ecx, [esp+0x7C]
    c.edi = Pop(c);  // 006EB29D pop edi
    c.eax = c.esi;  // 006EB29E mov eax, esi
    c.esi = Pop(c);  // 006EB2A0 pop esi
    c.ebp = Pop(c);  // 006EB2A1 pop ebp
    c.ebx = Pop(c);  // 006EB2A2 pop ebx
    W32(c.fs_base, c.ecx);  // 006EB2A3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x78u;  // 006EB2AA add esp, 0x78
    return Ret(c);  // 006EB2AD ret
loc_006EB2AE:
    c.esi = R32(c.esp + 0x8Cu);  // 006EB2AE mov esi, [esp+0x8C]
    W8(c.esi, uint8_t(0x1u));  // 006EB2B5 mov byte ptr [esi], 0x01
    goto loc_006EB27A;  // 006EB2B8 jmp 0x006EB27A
}

// BroLvl_mons1_SetGoalNodeLoop (006EB2C0): calls the script interface's GScr_SetGoalNode, DynArray_Resize, the script interface's GScr_IsSentient, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's GScr_SetGoalEntity, Scr_Free; in an SEH frame, its script strings released
void BroLvl_mons1_SetGoalNodeLoop(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006EB2C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006EB2C6 push 0xFFFFFFFF
    Push(c, 0x360E77u);  // 006EB2C8 push 0x360E77
    Push(c, c.eax);  // 006EB2CD push eax
    W32(c.fs_base, c.esp);  // 006EB2CE mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 006EB2D5 push ebx
    Push(c, c.ebp);  // 006EB2D6 push ebp
    Push(c, c.esi);  // 006EB2D7 push esi
    Push(c, c.edi);  // 006EB2D8 push edi
    c.ecx = R32(c.esp + 0x30u);  // 006EB2D9 mov ecx, [esp+0x30]
    c.eax = c.esp + 0x34u;  // 006EB2DD lea eax, [esp+0x34]
    Push(c, c.eax);  // 006EB2E1 push eax
    c.ebx = 0u;  // 006EB2E2 xor ebx, ebx
    Push(c, c.ecx);  // 006EB2E4 push ecx
    W32(c.esp + 0x20u, c.ebx);  // 006EB2E5 mov [esp+0x20], ebx
    CallAt(c, R32(0x922618u), 0x006EB2EF);  // 006EB2E9 call [0x00922618]
    c.edx = R32(c.esp + 0x34u);  // 006EB2EF mov edx, [esp+0x34]
    c.ebp = R32(c.esp + 0x2Cu);  // 006EB2F3 mov ebp, [esp+0x2C]
    c.eax = 0u;  // 006EB2F7 xor eax, eax
    c.esp = c.esp + 0x8u;  // 006EB2F9 add esp, 0x08
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 006EB2FE setnle al
    if (c.eax == c.ebx) goto loc_006EB3C1;  // 006EB303 jz 0x006EB3C1
    c.esi = 0x1u;  // 006EB309 mov esi, 0x01
    c.edi = c.edi;  // 006EB30E mov edi, edi
loc_006EB310:
    c.ecx = R32(c.esp + 0x2Cu);  // 006EB310 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 006EB314 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006EB319 jb 0x006EB32D
        c.edx = c.esi + 0x3u;  // 006EB31B lea edx, [esi+0x03]
        Push(c, c.edx);  // 006EB31E push edx
        Push(c, c.esi);  // 006EB31F push esi
        c.ecx = c.esp + 0x2Cu;  // 006EB320 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006EB329);  // 006EB324 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 006EB329 mov ebp, [esp+0x24]
    }
    c.edi = c.ebx + c.ebp * 1;  // 006EB32D lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 006EB330 mov eax, edi
    c.eax = R32(c.eax);  // 006EB332 mov eax, [eax]
    Push(c, c.eax);  // 006EB334 push eax
    CallAt(c, R32(0x922220u), 0x006EB33B);  // 006EB335 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006EB33B add esp, 0x04
    if (c.eax == 0) goto loc_006EB3A5;  // 006EB340 jz 0x006EB3A5
    c.ecx = R32(c.esp + 0x2Cu);  // 006EB342 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 006EB346 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006EB34B jb 0x006EB362
        c.eax = c.esi + 0x3u;  // 006EB34D lea eax, [esi+0x03]
        Push(c, c.eax);  // 006EB350 push eax
        Push(c, c.esi);  // 006EB351 push esi
        c.ecx = c.esp + 0x2Cu;  // 006EB352 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006EB35B);  // 006EB356 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 006EB35B mov ebp, [esp+0x24]
        c.edi = c.ebx + c.ebp * 1;  // 006EB35F lea edi, [ebx+ebp*1]
    }
    c.eax = c.edi;  // 006EB362 mov eax, edi
    c.eax = R32(c.eax);  // 006EB364 mov eax, [eax]
    Push(c, c.eax);  // 006EB366 push eax
    CallAt(c, R32(0x922210u), 0x006EB36D);  // 006EB367 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006EB36D add esp, 0x04
    if (c.eax == 0) goto loc_006EB3A5;  // 006EB372 jz 0x006EB3A5
    c.ecx = R32(c.esp + 0x2Cu);  // 006EB374 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 006EB378 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006EB37D jb 0x006EB394
        c.ecx = c.esi + 0x3u;  // 006EB37F lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006EB382 push ecx
        Push(c, c.esi);  // 006EB383 push esi
        c.ecx = c.esp + 0x2Cu;  // 006EB384 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006EB38D);  // 006EB388 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 006EB38D mov ebp, [esp+0x24]
        c.edi = c.ebx + c.ebp * 1;  // 006EB391 lea edi, [ebx+ebp*1]
    }
    c.edx = R32(c.esp + 0x30u);  // 006EB394 mov edx, [esp+0x30]
    c.edi = R32(c.edi);  // 006EB398 mov edi, [edi]
    Push(c, c.edx);  // 006EB39A push edx
    Push(c, c.edi);  // 006EB39B push edi
    CallAt(c, R32(0x92268Cu), 0x006EB3A2);  // 006EB39C call [0x0092268C]
    c.esp = c.esp + 0x8u;  // 006EB3A2 add esp, 0x08
loc_006EB3A5:
    c.edx = R32(c.esp + 0x2Cu);  // 006EB3A5 mov edx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 006EB3A9 inc esi
    c.ecx = 0u;  // 006EB3AA xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 006EB3AC lea eax, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 006EB3AF add ebx, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 006EB3B4 setl cl
    c.eax = c.ecx;  // 006EB3B7 mov eax, ecx
    if (c.eax != 0) goto loc_006EB310;  // 006EB3BB jnz 0x006EB310
loc_006EB3C1:
    ua = c.ebp;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006EB3C3 mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 006EB3CB jz 0x006EB3D6
        Push(c, c.ebp);  // 006EB3CD push ebp
        CallAt(c, 0x002F5E10, 0x006EB3D3);  // 006EB3CE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EB3D3 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 006EB3D6 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 006EB3DA pop edi
    c.esi = Pop(c);  // 006EB3DB pop esi
    c.ebp = Pop(c);  // 006EB3DC pop ebp
    W32(c.fs_base, c.ecx);  // 006EB3DD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006EB3E4 pop ebx
    c.esp = c.esp + 0xCu;  // 006EB3E5 add esp, 0x0C
    return Ret(c);  // 006EB3E8 ret
}

// BroLvl_mons1_AlliesAliveLoop (006EB4F0): calls the script interface's GScr_GetAI ("allies"), DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrActor_SetInt_7e8, Scr_Free; sets the level object's byte +0x24; in an SEH frame, its script strings released
void BroLvl_mons1_AlliesAliveLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006EB4F0 push 0xFFFFFFFF
    Push(c, 0x360E91u);  // 006EB4F2 push 0x360E91
    c.eax = R32(c.fs_base);  // 006EB4F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EB4FD push eax
    W32(c.fs_base, c.esp);  // 006EB4FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006EB505 sub esp, 0x10
    Push(c, c.ebx);  // 006EB508 push ebx
    c.ebx = 0u;  // 006EB509 xor ebx, ebx
    W32(c.esp + 0x8u, c.ebx);  // 006EB50B mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 006EB50F mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006EB513 mov [esp+0x10], ebx
    Push(c, 0x832084u);  // 006EB517 push 0x832084
    c.ecx = c.esp + 0x8u;  // 006EB51C lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, c.ebx);  // 006EB520 mov [esp+0x20], ebx
    CallAt(c, 0x0011EB50, 0x006EB529);  // 006EB524 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 006EB529 lea eax, [esp+0x04]
    Push(c, c.eax);  // 006EB52D push eax
    c.ecx = c.esp + 0xCu;  // 006EB52E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006EB532 push ecx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 006EB533 mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9223D0u), 0x006EB53E);  // 006EB538 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 006EB53E add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 006EB541 lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 006EB545 mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x006EB54E);  // 006EB549 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006EB54E mov ecx, [esp+0x10]
    c.eax = 0u;  // 006EB552 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006EB556 setnle al
    if (c.eax == c.ebx) goto loc_006EB5F2;  // 006EB55B jz 0x006EB5F2
    Push(c, c.ebp);  // 006EB561 push ebp
    Push(c, c.esi);  // 006EB562 push esi
    Push(c, c.edi);  // 006EB563 push edi
    c.edi = 0u;  // 006EB564 xor edi, edi
    c.esi = 0x1u;  // 006EB566 mov esi, 0x01
    goto loc_006EB570;  // 006EB56B jmp 0x006EB570
loc_006EB570:
    c.ebp = c.esi - 0x1u;  // 006EB570 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006EB575 jnb 0x006EB580
        c.edx = R32(c.esp + 0x14u);  // 006EB577 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 006EB57B lea eax, [edi+edx*1]
        goto loc_006EB595;  // 006EB57E jmp 0x006EB595
    }
    c.eax = c.esi + 0x3u;  // 006EB580 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006EB583 push eax
    Push(c, c.esi);  // 006EB584 push esi
    c.ecx = c.esp + 0x1Cu;  // 006EB585 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006EB58E);  // 006EB589 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 006EB58E mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 006EB592 lea eax, [edi+ecx*1]
loc_006EB595:
    c.eax = R32(c.eax);  // 006EB595 mov eax, [eax]
    Push(c, c.eax);  // 006EB597 push eax
    CallAt(c, R32(0x922210u), 0x006EB59E);  // 006EB598 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006EB59E add esp, 0x04
    if (c.eax == 0) goto loc_006EB5D7;  // 006EB5A3 jz 0x006EB5D7
    if (c.ebp < R32(c.esp + 0x1Cu)) {  // 006EB5A9 jnb 0x006EB5B4
        c.edx = R32(c.esp + 0x14u);  // 006EB5AB mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 006EB5AF lea eax, [edi+edx*1]
        goto loc_006EB5C9;  // 006EB5B2 jmp 0x006EB5C9
    }
    c.eax = c.esi + 0x3u;  // 006EB5B4 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006EB5B7 push eax
    Push(c, c.esi);  // 006EB5B8 push esi
    c.ecx = c.esp + 0x1Cu;  // 006EB5B9 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006EB5C2);  // 006EB5BD call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 006EB5C2 mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 006EB5C6 lea eax, [edi+ecx*1]
loc_006EB5C9:
    c.edx = R32(c.eax);  // 006EB5C9 mov edx, [eax]
    Push(c, 0x1u);  // 006EB5CB push 0x01
    Push(c, c.edx);  // 006EB5CD push edx
    CallAt(c, R32(0x922D14u), 0x006EB5D4);  // 006EB5CE call [0x00922D14]
    c.esp = c.esp + 0x8u;  // 006EB5D4 add esp, 0x08
loc_006EB5D7:
    c.ecx = R32(c.esp + 0x1Cu);  // 006EB5D7 mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 006EB5DB inc esi
    c.edx = 0u;  // 006EB5DC xor edx, edx
    c.eax = c.esi - 0x1u;  // 006EB5DE lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006EB5E1 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 006EB5E6 setl dl
    c.eax = c.edx;  // 006EB5E9 mov eax, edx
    if (c.eax != c.ebx) goto loc_006EB570;  // 006EB5ED jnz 0x006EB570
    c.edi = Pop(c);  // 006EB5EF pop edi
    c.esi = Pop(c);  // 006EB5F0 pop esi
    c.ebp = Pop(c);  // 006EB5F1 pop ebp
loc_006EB5F2:
    c.eax = R32(c.esp + 0x8u);  // 006EB5F2 mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006EB5F8 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 006EB600 pop ebx
    if (ua != ub) {  // 006EB601 jz 0x006EB60C
        Push(c, c.eax);  // 006EB603 push eax
        CallAt(c, 0x002F5E10, 0x006EB609);  // 006EB604 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EB609 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 006EB60C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 006EB610 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 006EB617 add esp, 0x1C
    return Ret(c);  // 006EB61A ret
}

// BroLvl_mons1_AlliesAliveLoopTail (006EB56D): calls DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrActor_SetInt_7e8, Scr_Free; in an SEH frame, its script strings released
void BroLvl_mons1_AlliesAliveLoopTail(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 006EB56D lea ecx, [ecx]
loc_006EB570:
    c.ebp = c.esi - 0x1u;  // 006EB570 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006EB575 jnb 0x006EB580
        c.edx = R32(c.esp + 0x14u);  // 006EB577 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 006EB57B lea eax, [edi+edx*1]
        goto loc_006EB595;  // 006EB57E jmp 0x006EB595
    }
    c.eax = c.esi + 0x3u;  // 006EB580 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006EB583 push eax
    Push(c, c.esi);  // 006EB584 push esi
    c.ecx = c.esp + 0x1Cu;  // 006EB585 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006EB58E);  // 006EB589 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 006EB58E mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 006EB592 lea eax, [edi+ecx*1]
loc_006EB595:
    c.eax = R32(c.eax);  // 006EB595 mov eax, [eax]
    Push(c, c.eax);  // 006EB597 push eax
    CallAt(c, R32(0x922210u), 0x006EB59E);  // 006EB598 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006EB59E add esp, 0x04
    if (c.eax == 0) goto loc_006EB5D7;  // 006EB5A3 jz 0x006EB5D7
    if (c.ebp < R32(c.esp + 0x1Cu)) {  // 006EB5A9 jnb 0x006EB5B4
        c.edx = R32(c.esp + 0x14u);  // 006EB5AB mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 006EB5AF lea eax, [edi+edx*1]
        goto loc_006EB5C9;  // 006EB5B2 jmp 0x006EB5C9
    }
    c.eax = c.esi + 0x3u;  // 006EB5B4 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006EB5B7 push eax
    Push(c, c.esi);  // 006EB5B8 push esi
    c.ecx = c.esp + 0x1Cu;  // 006EB5B9 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006EB5C2);  // 006EB5BD call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 006EB5C2 mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 006EB5C6 lea eax, [edi+ecx*1]
loc_006EB5C9:
    c.edx = R32(c.eax);  // 006EB5C9 mov edx, [eax]
    Push(c, 0x1u);  // 006EB5CB push 0x01
    Push(c, c.edx);  // 006EB5CD push edx
    CallAt(c, R32(0x922D14u), 0x006EB5D4);  // 006EB5CE call [0x00922D14]
    c.esp = c.esp + 0x8u;  // 006EB5D4 add esp, 0x08
loc_006EB5D7:
    c.ecx = R32(c.esp + 0x1Cu);  // 006EB5D7 mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 006EB5DB inc esi
    c.edx = 0u;  // 006EB5DC xor edx, edx
    c.eax = c.esi - 0x1u;  // 006EB5DE lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006EB5E1 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 006EB5E6 setl dl
    c.eax = c.edx;  // 006EB5E9 mov eax, edx
    if (c.eax != c.ebx) goto loc_006EB570;  // 006EB5ED jnz 0x006EB570
    c.edi = Pop(c);  // 006EB5EF pop edi
    c.esi = Pop(c);  // 006EB5F0 pop esi
    c.ebp = Pop(c);  // 006EB5F1 pop ebp
    c.eax = R32(c.esp + 0x8u);  // 006EB5F2 mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006EB5F8 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 006EB600 pop ebx
    if (ua != ub) {  // 006EB601 jz 0x006EB60C
        Push(c, c.eax);  // 006EB603 push eax
        CallAt(c, 0x002F5E10, 0x006EB609);  // 006EB604 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EB609 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 006EB60C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 006EB610 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 006EB617 add esp, 0x1C
    return Ret(c);  // 006EB61A ret
}

// BroLvl_mons1_Event6BridgePieces (006ECE00): calls Scr_GetEntArray ("event6_bridgePieces"), DynArray_Resize, the script interface's GScr_Delete, Scr_Free; sets the level object's byte +0x2C; in an SEH frame, its script strings released
void BroLvl_mons1_Event6BridgePieces(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006ECE00 push 0xFFFFFFFF
    Push(c, 0x360FE1u);  // 006ECE02 push 0x360FE1
    c.eax = R32(c.fs_base);  // 006ECE07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006ECE0D push eax
    W32(c.fs_base, c.esp);  // 006ECE0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006ECE15 sub esp, 0x10
    Push(c, c.ebx);  // 006ECE18 push ebx
    c.ebx = 0u;  // 006ECE19 xor ebx, ebx
    W32(c.esp + 0x8u, c.ebx);  // 006ECE1B mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 006ECE1F mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006ECE23 mov [esp+0x10], ebx
    Push(c, 0x81AE0Cu);  // 006ECE27 push 0x81AE0C
    c.ecx = c.esp + 0x8u;  // 006ECE2C lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, c.ebx);  // 006ECE30 mov [esp+0x20], ebx
    CallAt(c, 0x0011EB50, 0x006ECE39);  // 006ECE34 call 0x0011EB50
    Push(c, c.ebx);  // 006ECE39 push ebx
    c.ecx = c.esp + 0xCu;  // 006ECE3A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006ECE3E push ecx
    c.eax = 0x2D36ED4Eu;  // 006ECE3F mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006ECE44 push eax
    c.edx = c.esp + 0x10u;  // 006ECE45 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006ECE49 push edx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006ECE4A mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011F5D0, 0x006ECE54);  // 006ECE4F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006ECE54 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006ECE57 lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 006ECE5B mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x006ECE64);  // 006ECE5F call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006ECE64 mov ecx, [esp+0x10]
    if (int32_t(c.ecx) <= int32_t(c.ebx)) goto loc_006ECEC2;  // 006ECE6A jle 0x006ECEC2
    c.eax = 0u;  // 006ECE6C xor eax, eax
    Push(c, c.esi);  // 006ECE6E push esi
    c.esi = 0u;  // 006ECE6F xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006ECE73 setnle al
    if (c.eax == c.ebx) goto loc_006ECEC1;  // 006ECE78 jz 0x006ECEC1
    c.ebx = c.ebx;  // 006ECE7A lea ebx, [ebx]
loc_006ECE80:
    if (c.esi < c.ecx) {  // 006ECE82 jnb 0x006ECE8D
        c.eax = R32(c.esp + 0xCu);  // 006ECE84 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 006ECE88 lea eax, [eax+esi*4]
        goto loc_006ECEA5;  // 006ECE8B jmp 0x006ECEA5
    }
    c.eax = c.esi + 0x1u;  // 006ECE8D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006ECE90 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006ECE93 push ecx
    Push(c, c.eax);  // 006ECE94 push eax
    c.ecx = c.esp + 0x14u;  // 006ECE95 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x006ECE9E);  // 006ECE99 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 006ECE9E mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 006ECEA2 lea eax, [edx+esi*4]
loc_006ECEA5:
    c.eax = R32(c.eax);  // 006ECEA5 mov eax, [eax]
    Push(c, c.eax);  // 006ECEA7 push eax
    CallAt(c, R32(0x922540u), 0x006ECEAE);  // 006ECEA8 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 006ECEAE mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 006ECEB2 add esp, 0x04
    c.esi = c.esi + 1u;  // 006ECEB5 inc esi
    c.eax = 0u;  // 006ECEB6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006ECEBA setl al
    if (c.eax != c.ebx) goto loc_006ECE80;  // 006ECEBF jnz 0x006ECE80
loc_006ECEC1:
    c.esi = Pop(c);  // 006ECEC1 pop esi
loc_006ECEC2:
    c.eax = R32(c.esp + 0x8u);  // 006ECEC2 mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006ECEC8 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    if (ua != ub) {  // 006ECED0 jz 0x006ECEDB
        Push(c, c.eax);  // 006ECED2 push eax
        CallAt(c, 0x002F5E10, 0x006ECED8);  // 006ECED3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006ECED8 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x14u);  // 006ECEDB mov ecx, [esp+0x14]
    c.ebx = Pop(c);  // 006ECEDF pop ebx
    W32(c.fs_base, c.ecx);  // 006ECEE0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 006ECEE7 add esp, 0x1C
    return Ret(c);  // 006ECEEA ret
}

// BroLvl_mons1_ThrowAIs_FromSpot (006ED4F0): calls the script interface's GScr_GetAI ("ThrowAIs_FromSpot(): teamname '", "' is invalid!  Use 'axis', 'allies', or 'all'.", "axis", "allies" ...), DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Scr_DistanceSquared, DynArray_Resize, Scr_StartThread_ent_vec_f_f_PROLOGUE, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, Scr_Free; sets the level object's bytes +0x80, +0x7C; in an SEH frame, its script strings released
void BroLvl_mons1_ThrowAIs_FromSpot(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 006ED4F0 push 0xFFFFFFFF
    Push(c, 0x361051u);  // 006ED4F2 push 0x361051
    c.eax = R32(c.fs_base);  // 006ED4F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006ED4FD push eax
    W32(c.fs_base, c.esp);  // 006ED4FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x64u;  // 006ED505 sub esp, 0x64
    Push(c, c.ebx);  // 006ED508 push ebx
    Push(c, c.ebp);  // 006ED509 push ebp
    Push(c, c.esi);  // 006ED50A push esi
    Push(c, c.edi);  // 006ED50B push edi
    c.eax = R32(c.esp + 0x94u);  // 006ED50C mov eax, [esp+0x94]
    W32(c.esp + 0x94u, c.eax);  // 006ED513 mov [esp+0x94], eax
    LoadSS(c, 0, R32(c.esp + 0x94u));  // 006ED51A movss xmm0, dword ptr [esp+0x94]
    c.ebx = 0u;  // 006ED523 xor ebx, ebx
    W32(c.esp + 0x14u, c.eax);  // 006ED525 mov [esp+0x14], eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 006ED529 mulss xmm0, [esp+0x14]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006ED52F movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EB5Cu));  // 006ED535 movss xmm0, dword ptr [0x0083EB5C]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006ED53D movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83F09Cu));  // 006ED543 movss xmm0, dword ptr [0x0083F09C]
    W32(c.esp + 0x7Cu, c.ebx);  // 006ED54B mov [esp+0x7C], ebx
    W32(c.esp + 0x94u, c.ebx);  // 006ED54F mov [esp+0x94], ebx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006ED556 movss [esp+0x20], xmm0
    W32(c.esp + 0x50u, c.ebx);  // 006ED55C mov [esp+0x50], ebx
    W32(c.esp + 0x54u, c.ebx);  // 006ED560 mov [esp+0x54], ebx
    W32(c.esp + 0x58u, c.ebx);  // 006ED564 mov [esp+0x58], ebx
    Push(c, 0x81B0C4u);  // 006ED568 push 0x81B0C4
    c.ecx = c.esp + 0x18u;  // 006ED56D lea ecx, [esp+0x18]
    W8(c.esp + 0x80u, uint8_t(0x1u));  // 006ED571 mov byte ptr [esp+0x80], 0x01
    CallAt(c, 0x0011EB50, 0x006ED57E);  // 006ED579 call 0x0011EB50
    c.eax = c.esp + 0x98u;  // 006ED57E lea eax, [esp+0x98]
    Push(c, c.eax);  // 006ED585 push eax
    c.ecx = c.esp + 0x18u;  // 006ED586 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006ED58A push ecx
    c.edx = c.esp + 0x20u;  // 006ED58B lea edx, [esp+0x20]
    Push(c, c.edx);  // 006ED58F push edx
    W8(c.esp + 0x88u, uint8_t(0x2u));  // 006ED590 mov byte ptr [esp+0x88], 0x02
    CallAt(c, 0x0011E340, 0x006ED59D);  // 006ED598 call 0x0011E340
    Push(c, 0x81B094u);  // 006ED59D push 0x81B094
    Push(c, c.eax);  // 006ED5A2 push eax
    c.eax = c.esp + 0x24u;  // 006ED5A3 lea eax, [esp+0x24]
    Push(c, c.eax);  // 006ED5A7 push eax
    W8(c.esp + 0x94u, uint8_t(0x3u));  // 006ED5A8 mov byte ptr [esp+0x94], 0x03
    CallAt(c, 0x0011EEC0, 0x006ED5B5);  // 006ED5B0 call 0x0011EEC0
    c.esp = c.esp + 0x18u;  // 006ED5B5 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 006ED5B8 lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x6u));  // 006ED5BC mov byte ptr [esp+0x7C], 0x06
    CallAt(c, 0x0011D640, 0x006ED5C6);  // 006ED5C1 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006ED5C6 lea ecx, [esp+0x14]
    W8(c.esp + 0x7Cu, uint8_t(0x5u));  // 006ED5CA mov byte ptr [esp+0x7C], 0x05
    CallAt(c, 0x0011D640, 0x006ED5D4);  // 006ED5CF call 0x0011D640
    c.ecx = c.esp + 0x98u;  // 006ED5D4 lea ecx, [esp+0x98]
    Push(c, 0x83208Cu);  // 006ED5DB push 0x83208C
    Push(c, c.ecx);  // 006ED5E0 push ecx
    CallAt(c, 0x0011D7C0, 0x006ED5E6);  // 006ED5E1 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006ED5E6 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_006ED623;  // 006ED5EB jnz 0x006ED623
    c.edx = c.esp + 0x98u;  // 006ED5ED lea edx, [esp+0x98]
    Push(c, 0x832084u);  // 006ED5F4 push 0x832084
    Push(c, c.edx);  // 006ED5F9 push edx
    CallAt(c, 0x0011D7C0, 0x006ED5FF);  // 006ED5FA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006ED5FF add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_006ED623;  // 006ED604 jnz 0x006ED623
    c.eax = c.esp + 0x98u;  // 006ED606 lea eax, [esp+0x98]
    Push(c, 0x83BD34u);  // 006ED60D push 0x83BD34
    Push(c, c.eax);  // 006ED612 push eax
    CallAt(c, 0x0011D7C0, 0x006ED618);  // 006ED613 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006ED618 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006ED7F3;  // 006ED61D jz 0x006ED7F3
loc_006ED623:
    W32(c.esp + 0x2Cu, c.ebx);  // 006ED623 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 006ED627 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 006ED62B mov [esp+0x34], ebx
    c.ecx = c.esp + 0x98u;  // 006ED62F lea ecx, [esp+0x98]
    Push(c, c.ecx);  // 006ED636 push ecx
    c.edx = c.esp + 0x30u;  // 006ED637 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006ED63B push edx
    W8(c.esp + 0x84u, uint8_t(0x7u));  // 006ED63C mov byte ptr [esp+0x84], 0x07
    CallAt(c, R32(0x9223D0u), 0x006ED64A);  // 006ED644 call [0x009223D0]
    c.ecx = R32(c.esp + 0x3Cu);  // 006ED64A mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 006ED64E add esp, 0x08
    if (int32_t(c.ecx) <= int32_t(c.ebx)) goto loc_006ED7DD;  // 006ED653 jle 0x006ED7DD
    c.eax = 0u;  // 006ED659 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006ED65D setnle al
    if (c.eax == c.ebx) goto loc_006ED7DD;  // 006ED662 jz 0x006ED7DD
    c.eax = R32(c.esp + 0x1Cu);  // 006ED668 mov eax, [esp+0x1C]
    W32(c.esp + 0x1Cu, c.eax);  // 006ED66C mov [esp+0x1C], eax
    c.edi = 0u;  // 006ED670 xor edi, edi
    c.esi = 0x1u;  // 006ED672 mov esi, 0x01
loc_006ED677:
    c.ebp = c.esi - 0x1u;  // 006ED677 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006ED67C jnb 0x006ED687
        c.ecx = R32(c.esp + 0x2Cu);  // 006ED67E mov ecx, [esp+0x2C]
        c.eax = c.edi + c.ecx * 1;  // 006ED682 lea eax, [edi+ecx*1]
        goto loc_006ED69B;  // 006ED685 jmp 0x006ED69B
    }
    c.edx = c.esi + 0x3u;  // 006ED687 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006ED68A push edx
    Push(c, c.esi);  // 006ED68B push esi
    c.ecx = c.esp + 0x34u;  // 006ED68C lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006ED695);  // 006ED690 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 006ED695 mov eax, [esp+0x2C]
    c.eax = c.eax + c.edi;  // 006ED699 add eax, edi
loc_006ED69B:
    c.ecx = R32(c.eax);  // 006ED69B mov ecx, [eax]
    Push(c, c.ecx);  // 006ED69D push ecx
    c.edx = c.esp + 0x60u;  // 006ED69E lea edx, [esp+0x60]
    Push(c, c.edx);  // 006ED6A2 push edx
    CallAt(c, R32(0x922B20u), 0x006ED6A9);  // 006ED6A3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006ED6A9 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 006ED6AB mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 006ED6AF mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 006ED6B2 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 006ED6B6 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x90u;  // 006ED6B9 lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 006ED6C0 push ecx
    c.edx = c.esp + 0x44u;  // 006ED6C1 lea edx, [esp+0x44]
    Push(c, c.edx);  // 006ED6C5 push edx
    W32(c.esp + 0x50u, c.eax);  // 006ED6C6 mov [esp+0x50], eax
    CallAt(c, R32(0x92226Cu), 0x006ED6D0);  // 006ED6CA call [0x0092226C]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 006ED6D0 fld [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 006ED6D4 add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006ED6D7 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006ED6D9 fstp st0
    if (da > db) {  // 006ED6DB jbe 0x006ED6E4
        c.eax = 0x1u;  // 006ED6DD mov eax, 0x01
        goto loc_006ED6E6;  // 006ED6E2 jmp 0x006ED6E6
    }
    c.eax = 0u;  // 006ED6E4 xor eax, eax
loc_006ED6E6:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006ED6E6 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006ED6F1 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006ED7C1;  // 006ED6F5 jnp 0x006ED7C1
    c.edx = R32(c.esp + 0x94u);  // 006ED6FB mov edx, [esp+0x94]
    c.eax = 0u;  // 006ED702 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(0x5u)) ? 1u : 0u);  // 006ED707 setl al
    if (c.eax == c.ebx) goto loc_006ED770;  // 006ED70C jz 0x006ED770
    if (c.ebp < R32(c.esp + 0x34u)) {  // 006ED712 jnb 0x006ED71C
        c.eax = R32(c.esp + 0x2Cu);  // 006ED714 mov eax, [esp+0x2C]
        c.eax = c.eax + c.edi;  // 006ED718 add eax, edi
        goto loc_006ED731;  // 006ED71A jmp 0x006ED731
    }
    c.ecx = c.esi + 0x3u;  // 006ED71C lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006ED71F push ecx
    Push(c, c.esi);  // 006ED720 push esi
    c.ecx = c.esp + 0x34u;  // 006ED721 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006ED72A);  // 006ED725 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 006ED72A mov edx, [esp+0x2C]
    c.eax = c.edi + c.edx * 1;  // 006ED72E lea eax, [edi+edx*1]
loc_006ED731:
    c.ecx = c.esp + 0x20u;  // 006ED731 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006ED735 push ecx
    c.edx = c.esp + 0x28u;  // 006ED736 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006ED73A push edx
    c.edx = R32(c.eax);  // 006ED73B mov edx, [eax]
    c.ecx = c.esp + 0x90u;  // 006ED73D lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 006ED744 push ecx
    Push(c, c.ecx);  // 006ED745 push ecx
    c.ecx = c.esp;  // 006ED746 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 006ED748 mov [esp+0x38], esp
    Push(c, 0x6E58B0u);  // 006ED74C push 0x6E58B0
    Push(c, c.ebx);  // 006ED751 push ebx
    Push(c, c.ebx);  // 006ED752 push ebx
    Push(c, c.ebx);  // 006ED753 push ebx
    Push(c, c.ebx);  // 006ED754 push ebx
    W32(c.ecx, c.edx);  // 006ED755 mov [ecx], edx
    CallAt(c, 0x0045B440, 0x006ED75C);  // 006ED757 call 0x0045B440
    c.eax = R32(c.esp + 0xB8u);  // 006ED75C mov eax, [esp+0xB8]
    c.esp = c.esp + 0x24u;  // 006ED763 add esp, 0x24
    c.eax = c.eax + 1u;  // 006ED766 inc eax
    W32(c.esp + 0x94u, c.eax);  // 006ED767 mov [esp+0x94], eax
    goto loc_006ED7C1;  // 006ED76E jmp 0x006ED7C1
loc_006ED770:
    c.ebp = R32(c.esp + 0x84u);  // 006ED770 mov ebp, [esp+0x84]
    c.eax = c.esp + 0x68u;  // 006ED777 lea eax, [esp+0x68]
    Push(c, c.ebp);  // 006ED77B push ebp
    Push(c, c.eax);  // 006ED77C push eax
    CallAt(c, R32(0x922B20u), 0x006ED783);  // 006ED77D call [0x00922B20]
    c.ecx = R32(c.eax);  // 006ED783 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 006ED785 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006ED789 mov edx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 006ED78C mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 006ED790 mov eax, [eax+0x08]
    Push(c, c.ebp);  // 006ED793 push ebp
    W32(c.esp + 0x58u, c.eax);  // 006ED794 mov [esp+0x58], eax
    CallAt(c, R32(0x922B90u), 0x006ED79E);  // 006ED798 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 006ED79E add eax, 0x32
    W32(c.esp + 0x34u, c.eax);  // 006ED7A1 mov [esp+0x34], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 006ED7A5 fild [esp+0x34]
    c.ecx = c.esp + 0x50u;  // 006ED7A9 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 006ED7AD push ecx
    FstpF(c, c.esp + 0x38u);  // 006ED7AE fstp [esp+0x38]
    c.edx = R32(c.esp + 0x38u);  // 006ED7B2 mov edx, [esp+0x38]
    Push(c, c.edx);  // 006ED7B6 push edx
    Push(c, c.ebp);  // 006ED7B7 push ebp
    CallAt(c, R32(0x922558u), 0x006ED7BE);  // 006ED7B8 call [0x00922558]
    c.esp = c.esp + 0x18u;  // 006ED7BE add esp, 0x18
loc_006ED7C1:
    c.ecx = R32(c.esp + 0x34u);  // 006ED7C1 mov ecx, [esp+0x34]
    c.esi = c.esi + 1u;  // 006ED7C5 inc esi
    c.edx = 0u;  // 006ED7C6 xor edx, edx
    c.eax = c.esi - 0x1u;  // 006ED7C8 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006ED7CB add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 006ED7D0 setl dl
    c.eax = c.edx;  // 006ED7D3 mov eax, edx
    if (c.eax != c.ebx) goto loc_006ED677;  // 006ED7D7 jnz 0x006ED677
loc_006ED7DD:
    c.eax = R32(c.esp + 0x2Cu);  // 006ED7DD mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x7Cu, uint8_t(0x5u));  // 006ED7E3 mov byte ptr [esp+0x7C], 0x05
    if (ua == ub) goto loc_006ED7F3;  // 006ED7E8 jz 0x006ED7F3
    Push(c, c.eax);  // 006ED7EA push eax
    CallAt(c, 0x002F5E10, 0x006ED7F0);  // 006ED7EB call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 006ED7F0 add esp, 0x04
loc_006ED7F3:
    c.ecx = c.esp + 0x10u;  // 006ED7F3 lea ecx, [esp+0x10]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 006ED7F7 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x006ED801);  // 006ED7FC call 0x0011D640
    c.ecx = c.esp + 0x98u;  // 006ED801 lea ecx, [esp+0x98]
    W32(c.esp + 0x7Cu, 0xFFFFFFFFu);  // 006ED808 mov dword ptr [esp+0x7C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006ED815);  // 006ED810 call 0x0011D640
    c.ecx = R32(c.esp + 0x74u);  // 006ED815 mov ecx, [esp+0x74]
    c.edi = Pop(c);  // 006ED819 pop edi
    c.esi = Pop(c);  // 006ED81A pop esi
    c.ebp = Pop(c);  // 006ED81B pop ebp
    W32(c.fs_base, c.ecx);  // 006ED81C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006ED823 pop ebx
    c.esp = c.esp + 0x70u;  // 006ED824 add esp, 0x70
    return Ret(c);  // 006ED827 ret
}

// BroLvl_mons1_ThrowAIsFromOrigin (006ED830): calls the script interface's ScrEnt_GetOrigin, BroLvl_mons1_ThrowAIs_FromSpot; sets the level object's byte +0x24; in an SEH frame, its script strings released
void BroLvl_mons1_ThrowAIsFromOrigin(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006ED830 push 0xFFFFFFFF
    Push(c, 0x36106Bu);  // 006ED832 push 0x36106B
    c.eax = R32(c.fs_base);  // 006ED837 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006ED83D push eax
    W32(c.fs_base, c.esp);  // 006ED83E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006ED845 sub esp, 0x10
    Push(c, c.ecx);  // 006ED848 push ecx
    c.eax = c.esp + 0x30u;  // 006ED849 lea eax, [esp+0x30]
    c.ecx = c.esp;  // 006ED84D mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 006ED84F mov [esp+0x04], esp
    Push(c, c.eax);  // 006ED853 push eax
    W32(c.esp + 0x20u, 0x0u);  // 006ED854 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D5E0, 0x006ED861);  // 006ED85C call 0x0011D5E0
    c.ecx = R32(c.esp + 0x28u);  // 006ED861 mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 006ED865 push ecx
    c.edx = c.esp + 0xCu;  // 006ED866 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006ED86A push edx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 006ED86B mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x922B20u), 0x006ED876);  // 006ED870 call [0x00922B20]
    c.ecx = R32(c.esp + 0x34u);  // 006ED876 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 006ED87A add esp, 0x08
    Push(c, c.ecx);  // 006ED87D push ecx
    c.ecx = R32(c.eax);  // 006ED87E mov ecx, [eax]
    c.esp = c.esp - 0xCu;  // 006ED880 sub esp, 0x0C
    c.edx = c.esp;  // 006ED883 mov edx, esp
    W32(c.edx, c.ecx);  // 006ED885 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 006ED887 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006ED88A mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 006ED88D mov [edx+0x04], ecx
    Push(c, c.ecx);  // 006ED890 push ecx
    c.ecx = R32(c.esp + 0x38u);  // 006ED891 mov ecx, [esp+0x38]
    W32(c.edx + 0x8u, c.eax);  // 006ED895 mov [edx+0x08], eax
    c.eax = c.esp;  // 006ED898 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006ED89A mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 006ED89E mov [eax], ecx
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 006ED8A0 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x006ED4F0, 0x006ED8AA);  // 006ED8A5 call 0x006ED4F0
    c.esp = c.esp + 0x18u;  // 006ED8AA add esp, 0x18
    c.ecx = c.esp + 0x2Cu;  // 006ED8AD lea ecx, [esp+0x2C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006ED8B1 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006ED8BE);  // 006ED8B9 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006ED8BE mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 006ED8C2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 006ED8C9 add esp, 0x1C
    return Ret(c);  // 006ED8CC ret
}

// BroLvl_mons1_AliveLoopA (006EE120): calls DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's Ent_SetSightFlags, Scr_Free; in an SEH frame, its script strings released
void BroLvl_mons1_AliveLoopA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006EE120 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006EE126 push 0xFFFFFFFF
    Push(c, 0x3610FBu);  // 006EE128 push 0x3610FB
    Push(c, c.eax);  // 006EE12D push eax
    W32(c.fs_base, c.esp);  // 006EE12E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 006EE135 push ebx
    Push(c, c.ebp);  // 006EE136 push ebp
    Push(c, c.esi);  // 006EE137 push esi
    Push(c, c.edi);  // 006EE138 push edi
    c.edx = R32(c.esp + 0x2Cu);  // 006EE139 mov edx, [esp+0x2C]
    c.ebp = R32(c.esp + 0x24u);  // 006EE13D mov ebp, [esp+0x24]
    c.ebx = 0u;  // 006EE141 xor ebx, ebx
    c.eax = 0u;  // 006EE143 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 006EE147 setnle al
    W32(c.esp + 0x18u, c.ebx);  // 006EE14A mov [esp+0x18], ebx
    if (c.eax == c.ebx) goto loc_006EE1DC;  // 006EE150 jz 0x006EE1DC
    c.esi = 0x1u;  // 006EE156 mov esi, 0x01
    goto loc_006EE160;  // 006EE15B jmp 0x006EE160
loc_006EE160:
    c.ecx = R32(c.esp + 0x2Cu);  // 006EE160 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 006EE164 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006EE169 jb 0x006EE17D
        c.eax = c.esi + 0x3u;  // 006EE16B lea eax, [esi+0x03]
        Push(c, c.eax);  // 006EE16E push eax
        Push(c, c.esi);  // 006EE16F push esi
        c.ecx = c.esp + 0x2Cu;  // 006EE170 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006EE179);  // 006EE174 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 006EE179 mov ebp, [esp+0x24]
    }
    c.edi = c.ebx + c.ebp * 1;  // 006EE17D lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 006EE180 mov eax, edi
    c.eax = R32(c.eax);  // 006EE182 mov eax, [eax]
    Push(c, c.eax);  // 006EE184 push eax
    CallAt(c, R32(0x922210u), 0x006EE18B);  // 006EE185 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006EE18B add esp, 0x04
    if (c.eax != 0) {  // 006EE190 jz 0x006EE1C6
        c.ecx = R32(c.esp + 0x2Cu);  // 006EE192 mov ecx, [esp+0x2C]
        c.eax = c.esi - 0x1u;  // 006EE196 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 006EE19B jb 0x006EE1B2
            c.ecx = c.esi + 0x3u;  // 006EE19D lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 006EE1A0 push ecx
            Push(c, c.esi);  // 006EE1A1 push esi
            c.ecx = c.esp + 0x2Cu;  // 006EE1A2 lea ecx, [esp+0x2C]
            CallAt(c, 0x00015A90, 0x006EE1AB);  // 006EE1A6 call 0x00015A90
            c.ebp = R32(c.esp + 0x24u);  // 006EE1AB mov ebp, [esp+0x24]
            c.edi = c.ebx + c.ebp * 1;  // 006EE1AF lea edi, [ebx+ebp*1]
        }
        c.eax = R32(c.esp + 0x30u);  // 006EE1B2 mov eax, [esp+0x30]
        c.edi = R32(c.edi);  // 006EE1B6 mov edi, [edi]
        Push(c, 0x0u);  // 006EE1B8 push 0x00
        Push(c, c.eax);  // 006EE1BA push eax
        Push(c, c.eax);  // 006EE1BB push eax
        Push(c, c.edi);  // 006EE1BC push edi
        CallAt(c, R32(0x9223A0u), 0x006EE1C3);  // 006EE1BD call [0x009223A0]
        c.esp = c.esp + 0x10u;  // 006EE1C3 add esp, 0x10
    }
    c.edi = R32(c.esp + 0x2Cu);  // 006EE1C6 mov edi, [esp+0x2C]
    c.esi = c.esi + 1u;  // 006EE1CA inc esi
    c.eax = 0u;  // 006EE1CB xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 006EE1CD add ebx, 0x04
    c.edx = c.esi - 0x1u;  // 006EE1D0 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 006EE1D5 setl al
    if (c.eax != 0) goto loc_006EE160;  // 006EE1DA jnz 0x006EE160
loc_006EE1DC:
    ua = c.ebp;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006EE1DE mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 006EE1E6 jz 0x006EE1F1
        Push(c, c.ebp);  // 006EE1E8 push ebp
        CallAt(c, 0x002F5E10, 0x006EE1EE);  // 006EE1E9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EE1EE add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 006EE1F1 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 006EE1F5 pop edi
    c.esi = Pop(c);  // 006EE1F6 pop esi
    c.ebp = Pop(c);  // 006EE1F7 pop ebp
    W32(c.fs_base, c.ecx);  // 006EE1F8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006EE1FF pop ebx
    c.esp = c.esp + 0xCu;  // 006EE200 add esp, 0x0C
    return Ret(c);  // 006EE203 ret
}

// BroLvl_mons1_AliveLoopATail (006EE15D): calls DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's Ent_SetSightFlags, Scr_Free; in an SEH frame, its script strings released
void BroLvl_mons1_AliveLoopATail(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = c.ecx;  // 006EE15D lea ecx, [ecx]
loc_006EE160:
    c.ecx = R32(c.esp + 0x2Cu);  // 006EE160 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 006EE164 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006EE169 jb 0x006EE17D
        c.eax = c.esi + 0x3u;  // 006EE16B lea eax, [esi+0x03]
        Push(c, c.eax);  // 006EE16E push eax
        Push(c, c.esi);  // 006EE16F push esi
        c.ecx = c.esp + 0x2Cu;  // 006EE170 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006EE179);  // 006EE174 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 006EE179 mov ebp, [esp+0x24]
    }
    c.edi = c.ebx + c.ebp * 1;  // 006EE17D lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 006EE180 mov eax, edi
    c.eax = R32(c.eax);  // 006EE182 mov eax, [eax]
    Push(c, c.eax);  // 006EE184 push eax
    CallAt(c, R32(0x922210u), 0x006EE18B);  // 006EE185 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006EE18B add esp, 0x04
    if (c.eax != 0) {  // 006EE190 jz 0x006EE1C6
        c.ecx = R32(c.esp + 0x2Cu);  // 006EE192 mov ecx, [esp+0x2C]
        c.eax = c.esi - 0x1u;  // 006EE196 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 006EE19B jb 0x006EE1B2
            c.ecx = c.esi + 0x3u;  // 006EE19D lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 006EE1A0 push ecx
            Push(c, c.esi);  // 006EE1A1 push esi
            c.ecx = c.esp + 0x2Cu;  // 006EE1A2 lea ecx, [esp+0x2C]
            CallAt(c, 0x00015A90, 0x006EE1AB);  // 006EE1A6 call 0x00015A90
            c.ebp = R32(c.esp + 0x24u);  // 006EE1AB mov ebp, [esp+0x24]
            c.edi = c.ebx + c.ebp * 1;  // 006EE1AF lea edi, [ebx+ebp*1]
        }
        c.eax = R32(c.esp + 0x30u);  // 006EE1B2 mov eax, [esp+0x30]
        c.edi = R32(c.edi);  // 006EE1B6 mov edi, [edi]
        Push(c, 0x0u);  // 006EE1B8 push 0x00
        Push(c, c.eax);  // 006EE1BA push eax
        Push(c, c.eax);  // 006EE1BB push eax
        Push(c, c.edi);  // 006EE1BC push edi
        CallAt(c, R32(0x9223A0u), 0x006EE1C3);  // 006EE1BD call [0x009223A0]
        c.esp = c.esp + 0x10u;  // 006EE1C3 add esp, 0x10
    }
    c.edi = R32(c.esp + 0x2Cu);  // 006EE1C6 mov edi, [esp+0x2C]
    c.esi = c.esi + 1u;  // 006EE1CA inc esi
    c.eax = 0u;  // 006EE1CB xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 006EE1CD add ebx, 0x04
    c.edx = c.esi - 0x1u;  // 006EE1D0 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 006EE1D5 setl al
    if (c.eax != 0) goto loc_006EE160;  // 006EE1DA jnz 0x006EE160
    ua = c.ebp;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006EE1DE mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 006EE1E6 jz 0x006EE1F1
        Push(c, c.ebp);  // 006EE1E8 push ebp
        CallAt(c, 0x002F5E10, 0x006EE1EE);  // 006EE1E9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EE1EE add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 006EE1F1 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 006EE1F5 pop edi
    c.esi = Pop(c);  // 006EE1F6 pop esi
    c.ebp = Pop(c);  // 006EE1F7 pop ebp
    W32(c.fs_base, c.ecx);  // 006EE1F8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006EE1FF pop ebx
    c.esp = c.esp + 0xCu;  // 006EE200 add esp, 0x0C
    return Ret(c);  // 006EE203 ret
}

// BroLvl_mons1_FreeAndLeaveTail (006F0000): calls Scr_Free; in an SEH frame, its script strings released
void BroLvl_mons1_FreeAndLeaveTail(X86Context& c) {
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006F0000 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (!c.zf) {  // 006F0008 jz 0x006F0013 (the flags of the code before the entry)
        Push(c, c.eax);  // 006F000A push eax
        CallAt(c, 0x002F5E10, 0x006F0010);  // 006F000B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F0010 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 006F0013 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 006F0017 pop edi
    c.esi = Pop(c);  // 006F0018 pop esi
    W32(c.fs_base, c.ecx);  // 006F0019 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F0020 pop ebx
    c.esp = c.esp + 0x1Cu;  // 006F0021 add esp, 0x1C
    return Ret(c);  // 006F0024 ret
}

// BroLvl_mons1_InitDebugCvars (006F3330): calls ScrCall_GScr_GetCvar ("skipto"), the script interface's GScr_SetCvar ("skipto"), the script interface's GScr_SetCvar ("enemy_radar"), ScrCall_GScr_GetCvar ("artist"), the script interface's GScr_SetCvar ("artist"), ScrCall_GScr_GetCvar ("skip_intro"), the script interface's GScr_SetCvar ("skip_intro"), ScrCall_GScr_GetCvar ("enable_flickit"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_mons1_FlickitRagdollTest; in an SEH frame, its script strings released
void BroLvl_mons1_InitDebugCvars(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006F3330 push 0xFFFFFFFF
    Push(c, 0x361738u);  // 006F3332 push 0x361738
    c.eax = R32(c.fs_base);  // 006F3337 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F333D push eax
    W32(c.fs_base, c.esp);  // 006F333E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006F3345 push ecx
    Push(c, c.ebx);  // 006F3346 push ebx
    Push(c, c.esi);  // 006F3347 push esi
    c.eax = c.esp + 0x8u;  // 006F3348 lea eax, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 006F334C push 0x7F4CCC
    Push(c, c.eax);  // 006F3351 push eax
    CallAt(c, 0x0011A6B0, 0x006F3357);  // 006F3352 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 006F3357 push 0x82DFEB
    Push(c, c.eax);  // 006F335C push eax
    W32(c.esp + 0x24u, 0x0u);  // 006F335D mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D7C0, 0x006F336A);  // 006F3365 call 0x0011D7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 006F336A or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 006F336D add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006F3370 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006F3374 mov bl, al
    W32(c.esp + 0x14u, c.esi);  // 006F3376 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006F337F);  // 006F337A call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006F3381 jz 0x006F3396
        Push(c, 0x82E098u);  // 006F3383 push 0x82E098
        Push(c, 0x7F4CCCu);  // 006F3388 push 0x7F4CCC
        CallAt(c, R32(0x9222E4u), 0x006F3393);  // 006F338D call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 006F3393 add esp, 0x08
    }
    Push(c, 0x82E058u);  // 006F3396 push 0x82E058
    Push(c, 0x83B5B0u);  // 006F339B push 0x83B5B0
    CallAt(c, R32(0x9222E4u), 0x006F33A6);  // 006F33A0 call [0x009222E4]
    c.ecx = c.esp + 0x10u;  // 006F33A6 lea ecx, [esp+0x10]
    Push(c, 0x7F4CC4u);  // 006F33AA push 0x7F4CC4
    Push(c, c.ecx);  // 006F33AF push ecx
    CallAt(c, 0x0011A6B0, 0x006F33B5);  // 006F33B0 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 006F33B5 push 0x82DFEB
    Push(c, c.eax);  // 006F33BA push eax
    W32(c.esp + 0x2Cu, 0x1u);  // 006F33BB mov dword ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D7C0, 0x006F33C8);  // 006F33C3 call 0x0011D7C0
    c.esp = c.esp + 0x18u;  // 006F33C8 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 006F33CB lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006F33CF mov bl, al
    W32(c.esp + 0x14u, c.esi);  // 006F33D1 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006F33DA);  // 006F33D5 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006F33DC jz 0x006F33F1
        Push(c, 0x82E098u);  // 006F33DE push 0x82E098
        Push(c, 0x7F4CC4u);  // 006F33E3 push 0x7F4CC4
        CallAt(c, R32(0x9222E4u), 0x006F33EE);  // 006F33E8 call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 006F33EE add esp, 0x08
    }
    c.edx = c.esp + 0x8u;  // 006F33F1 lea edx, [esp+0x08]
    Push(c, 0x81B344u);  // 006F33F5 push 0x81B344
    Push(c, c.edx);  // 006F33FA push edx
    CallAt(c, 0x0011A6B0, 0x006F3400);  // 006F33FB call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 006F3400 push 0x82DFEB
    Push(c, c.eax);  // 006F3405 push eax
    W32(c.esp + 0x24u, 0x2u);  // 006F3406 mov dword ptr [esp+0x24], 0x02
    CallAt(c, 0x0011D7C0, 0x006F3413);  // 006F340E call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 006F3413 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006F3416 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006F341A mov bl, al
    W32(c.esp + 0x14u, c.esi);  // 006F341C mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006F3425);  // 006F3420 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006F3427 jz 0x006F343C
        Push(c, 0x82E098u);  // 006F3429 push 0x82E098
        Push(c, 0x81B344u);  // 006F342E push 0x81B344
        CallAt(c, R32(0x9222E4u), 0x006F3439);  // 006F3433 call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 006F3439 add esp, 0x08
    }
    c.eax = R32(0x921FDCu);  // 006F343C mov eax, [0x00921FDC]
    c.ecx = c.esp + 0x8u;  // 006F3441 lea ecx, [esp+0x08]
    Push(c, 0x81B334u);  // 006F3445 push 0x81B334
    Push(c, c.ecx);  // 006F344A push ecx
    W8(c.eax + 0xA9Cu, uint8_t(0x0u));  // 006F344B mov byte ptr [eax+0xA9C], 0x00
    CallAt(c, 0x0011A6B0, 0x006F3457);  // 006F3452 call 0x0011A6B0
    Push(c, 0x82E058u);  // 006F3457 push 0x82E058
    Push(c, c.eax);  // 006F345C push eax
    W32(c.esp + 0x24u, 0x3u);  // 006F345D mov dword ptr [esp+0x24], 0x03
    CallAt(c, 0x0011D7C0, 0x006F346A);  // 006F3465 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 006F346A add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006F346D lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006F3471 mov bl, al
    W32(c.esp + 0x14u, c.esi);  // 006F3473 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006F347C);  // 006F3477 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006F34C8;  // 006F347E jz 0x006F34C8
    c.eax = R32(0x921FDCu);  // 006F3480 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006F3487 jz 0x006F348E
        c.eax = c.eax + 0x4u;  // 006F3489 add eax, 0x04
        goto loc_006F3490;  // 006F348C jmp 0x006F3490
    }
    c.eax = 0u;  // 006F348E xor eax, eax
loc_006F3490:
    c.esi = R32(c.eax);  // 006F3490 mov esi, [eax]
    Push(c, 0xCu);  // 006F3492 push 0x0C
    CallAt(c, R32(0x922928u), 0x006F349A);  // 006F3494 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006F349A add esp, 0x04
    if (c.eax != 0) {  // 006F349F jz 0x006F34B3
        W32(c.eax, 0x7F5BA0u);  // 006F34A1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6F2960u);  // 006F34A7 mov dword ptr [eax+0x04], 0x6F2960
        W32(c.eax + 0x8u, c.esi);  // 006F34AE mov [eax+0x08], esi
        goto loc_006F34B5;  // 006F34B1 jmp 0x006F34B5
    }
    c.eax = 0u;  // 006F34B3 xor eax, eax
loc_006F34B5:
    Push(c, 0x0u);  // 006F34B5 push 0x00
    Push(c, c.eax);  // 006F34B7 push eax
    Push(c, c.esi);  // 006F34B8 push esi
    Push(c, 0x0u);  // 006F34B9 push 0x00
    Push(c, 0x0u);  // 006F34BB push 0x00
    Push(c, 0x0u);  // 006F34BD push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F34C5);  // 006F34BF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006F34C5 add esp, 0x18
loc_006F34C8:
    c.ecx = R32(c.esp + 0xCu);  // 006F34C8 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 006F34CC pop esi
    c.ebx = Pop(c);  // 006F34CD pop ebx
    W32(c.fs_base, c.ecx);  // 006F34CE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006F34D5 add esp, 0x10
    return Ret(c);  // 006F34D8 ret
}

// BroLvl_mons1_DelaneySpot (006F5910): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8 ("targetname"), ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_GetNode ("delaney_spot"), the script interface's ScrActor_GetInt_1308, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrActor_SetInt_1308, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets the level object's byte +0x34; in an SEH frame, its script strings released
void BroLvl_mons1_DelaneySpot(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006F5910 push 0xFFFFFFFF
    Push(c, 0x3619AFu);  // 006F5912 push 0x3619AF
    c.eax = R32(c.fs_base);  // 006F5917 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F591D push eax
    W32(c.fs_base, c.esp);  // 006F591E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006F5925 push ecx
    c.eax = R32(0x922EC0u);  // 006F5926 mov eax, [0x00922EC0]
    Push(c, c.ebx);  // 006F592B push ebx
    Push(c, c.esi);  // 006F592C push esi
    Push(c, c.edi);  // 006F592D push edi
    c.edi = R32(c.esp + 0x24u);  // 006F592E mov edi, [esp+0x24]
    if (c.edi != c.eax) {  // 006F5934 jz 0x006F597B
        c.eax = R32(0x921FDCu);  // 006F5936 mov eax, [0x00921FDC]
        c.eax = R32(c.eax + 0xA78u);  // 006F593B mov eax, [eax+0xA78]
        Push(c, c.eax);  // 006F5941 push eax
        CallAt(c, 0x0011DB20, 0x006F5947);  // 006F5942 call 0x0011DB20
        c.esi = c.eax;  // 006F5947 mov esi, eax
        c.esp = c.esp + 0x4u;  // 006F5949 add esp, 0x04
        if (c.esi == 0) {  // 006F594E jnz 0x006F5955
            c.esi = 0x922E94u;  // 006F5950 mov esi, 0x922E94
        }
        Push(c, 0xA58909FBu);  // 006F5955 push 0xA58909FB
        c.ecx = c.esi;  // 006F595A mov ecx, esi
        CallAt(c, 0x0011DB70, 0x006F5961);  // 006F595C call 0x0011DB70
        if (c.eax == 0) {  // 006F5963 jnz 0x006F5977
            c.eax = R32(0x922EC0u);  // 006F5965 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 006F596A push eax
            Push(c, 0xA58909FBu);  // 006F596B push 0xA58909FB
            c.ecx = c.esi;  // 006F5970 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x006F5977);  // 006F5972 call 0x0011EA10
        }
        W32(c.eax, c.edi);  // 006F5977 mov [eax], edi
        goto loc_006F59BF;  // 006F5979 jmp 0x006F59BF
    }
    c.ecx = R32(0x921FDCu);  // 006F597B mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA78u);  // 006F5981 mov eax, [ecx+0xA78]
    Push(c, c.eax);  // 006F5987 push eax
    CallAt(c, 0x0011DB20, 0x006F598D);  // 006F5988 call 0x0011DB20
    c.esi = c.eax;  // 006F598D mov esi, eax
    c.esp = c.esp + 0x4u;  // 006F598F add esp, 0x04
    if (c.esi == 0) {  // 006F5994 jnz 0x006F599B
        c.esi = 0x922E94u;  // 006F5996 mov esi, 0x922E94
    }
    Push(c, 0xA58909FBu);  // 006F599B push 0xA58909FB
    c.ecx = c.esi;  // 006F59A0 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006F59A7);  // 006F59A2 call 0x0011DB70
    if (c.eax == 0) {  // 006F59A9 jnz 0x006F59BD
        c.eax = R32(0x922EC0u);  // 006F59AB mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006F59B0 push eax
        Push(c, 0xA58909FBu);  // 006F59B1 push 0xA58909FB
        c.ecx = c.esi;  // 006F59B6 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006F59BD);  // 006F59B8 call 0x0011EA10
    }
    W32(c.eax, R32(c.eax) + 1u);  // 006F59BD inc [eax]
loc_006F59BF:
    Push(c, 0x82DDA8u);  // 006F59BF push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 006F59C4 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006F59CD);  // 006F59C8 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006F59CD mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 006F59D3 mov eax, [edx+0xA78]
    Push(c, c.eax);  // 006F59D9 push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 006F59DA mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011DB20, 0x006F59E7);  // 006F59E2 call 0x0011DB20
    c.esi = c.eax;  // 006F59E7 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006F59E9 add esp, 0x04
    if (c.esi == 0) {  // 006F59EE jnz 0x006F59F5
        c.esi = 0x922E94u;  // 006F59F0 mov esi, 0x922E94
    }
    Push(c, 0xA58909FBu);  // 006F59F5 push 0xA58909FB
    c.ecx = c.esi;  // 006F59FA mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006F5A01);  // 006F59FC call 0x0011DB70
    if (c.eax == 0) {  // 006F5A03 jnz 0x006F5A17
        c.eax = R32(0x922EC0u);  // 006F5A05 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006F5A0A push eax
        Push(c, 0xA58909FBu);  // 006F5A0B push 0xA58909FB
        c.ecx = c.esi;  // 006F5A10 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006F5A17);  // 006F5A12 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 006F5A17 mov eax, [eax]
    Push(c, c.eax);  // 006F5A19 push eax
    c.ecx = c.esp + 0x10u;  // 006F5A1A lea ecx, [esp+0x10]
    Push(c, 0x81B5B4u);  // 006F5A1E push 0x81B5B4
    Push(c, c.ecx);  // 006F5A23 push ecx
    CallAt(c, 0x0011A7D0, 0x006F5A29);  // 006F5A24 call 0x0011A7D0
    Push(c, 0x0u);  // 006F5A29 push 0x00
    Push(c, 0x0u);  // 006F5A2B push 0x00
    c.edx = c.esp + 0x38u;  // 006F5A2D lea edx, [esp+0x38]
    Push(c, c.edx);  // 006F5A31 push edx
    Push(c, c.eax);  // 006F5A32 push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 006F5A33 mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221CCu), 0x006F5A3E);  // 006F5A38 call [0x009221CC]
    c.ebx = c.eax;  // 006F5A3E mov ebx, eax
    c.esp = c.esp + 0x1Cu;  // 006F5A40 add esp, 0x1C
    if (c.ebx == 0xFFFFFFFFu) {  // 006F5A46 jnz 0x006F5A4A
        c.ebx = 0u;  // 006F5A48 xor ebx, ebx
    }
    c.ecx = c.esp + 0xCu;  // 006F5A4A lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 006F5A4E mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x006F5A58);  // 006F5A53 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 006F5A58 lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006F5A5C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F5A69);  // 006F5A64 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006F5A69 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA78u);  // 006F5A6E mov ecx, [eax+0xA78]
    Push(c, c.ecx);  // 006F5A74 push ecx
    CallAt(c, R32(0x922D20u), 0x006F5A7B);  // 006F5A75 call [0x00922D20]
    c.edx = R32(0x921FDCu);  // 006F5A7B mov edx, [0x00921FDC]
    c.edi = c.eax;  // 006F5A81 mov edi, eax
    c.eax = R32(c.edx + 0xA78u);  // 006F5A83 mov eax, [edx+0xA78]
    Push(c, c.eax);  // 006F5A89 push eax
    CallAt(c, 0x0011DB20, 0x006F5A8F);  // 006F5A8A call 0x0011DB20
    c.esi = c.eax;  // 006F5A8F mov esi, eax
    c.esp = c.esp + 0x8u;  // 006F5A91 add esp, 0x08
    if (c.esi == 0) {  // 006F5A96 jnz 0x006F5A9D
        c.esi = 0x922E94u;  // 006F5A98 mov esi, 0x922E94
    }
    Push(c, 0xAC9B3DFBu);  // 006F5A9D push 0xAC9B3DFB
    c.ecx = c.esi;  // 006F5AA2 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006F5AA9);  // 006F5AA4 call 0x0011DB70
    if (c.eax == 0) {  // 006F5AAB jnz 0x006F5ABF
        c.eax = R32(0x922EC0u);  // 006F5AAD mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006F5AB2 push eax
        Push(c, 0xAC9B3DFBu);  // 006F5AB3 push 0xAC9B3DFB
        c.ecx = c.esi;  // 006F5AB8 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006F5ABF);  // 006F5ABA call 0x0011EA10
    }
    W32(c.eax, c.edi);  // 006F5ABF mov [eax], edi
    c.eax = R32(0x921FDCu);  // 006F5AC1 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA78u);  // 006F5AC6 mov ecx, [eax+0xA78]
    Push(c, 0x0u);  // 006F5ACC push 0x00
    Push(c, c.ecx);  // 006F5ACE push ecx
    CallAt(c, R32(0x922D24u), 0x006F5AD5);  // 006F5ACF call [0x00922D24]
    c.edx = R32(0x921FDCu);  // 006F5AD5 mov edx, [0x00921FDC]
    c.esi = R32(c.edx + 0xA78u);  // 006F5ADB mov esi, [edx+0xA78]
    Push(c, 0x10u);  // 006F5AE1 push 0x10
    CallAt(c, R32(0x922928u), 0x006F5AE9);  // 006F5AE3 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 006F5AE9 add esp, 0x0C
    if (c.eax != 0) {  // 006F5AEE jz 0x006F5B05
        W32(c.eax, 0x7F4AACu);  // 006F5AF0 mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x6DF3E0u);  // 006F5AF6 mov dword ptr [eax+0x04], 0x6DF3E0
        W32(c.eax + 0x8u, c.esi);  // 006F5AFD mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 006F5B00 mov [eax+0x0C], ebx
        goto loc_006F5B07;  // 006F5B03 jmp 0x006F5B07
    }
    c.eax = 0u;  // 006F5B05 xor eax, eax
loc_006F5B07:
    Push(c, 0x0u);  // 006F5B07 push 0x00
    Push(c, c.eax);  // 006F5B09 push eax
    Push(c, c.esi);  // 006F5B0A push esi
    Push(c, 0x0u);  // 006F5B0B push 0x00
    Push(c, 0x0u);  // 006F5B0D push 0x00
    Push(c, 0x0u);  // 006F5B0F push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F5B17);  // 006F5B11 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 006F5B17 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 006F5B1C mov eax, [eax+0xA78]
    Push(c, c.eax);  // 006F5B22 push eax
    CallAt(c, 0x0011DB20, 0x006F5B28);  // 006F5B23 call 0x0011DB20
    c.esi = c.eax;  // 006F5B28 mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 006F5B2A add esp, 0x1C
    if (c.esi == 0) {  // 006F5B2F jnz 0x006F5B36
        c.esi = 0x922E94u;  // 006F5B31 mov esi, 0x922E94
    }
    Push(c, 0xA587F48Au);  // 006F5B36 push 0xA587F48A
    c.ecx = c.esi;  // 006F5B3B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006F5B42);  // 006F5B3D call 0x0011DB70
    if (c.eax == 0) {  // 006F5B44 jnz 0x006F5B53
        Push(c, c.eax);  // 006F5B46 push eax
        Push(c, 0xA587F48Au);  // 006F5B47 push 0xA587F48A
        c.ecx = c.esi;  // 006F5B4C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006F5B53);  // 006F5B4E call 0x0011EA10
    }
    W32(c.eax, c.ebx);  // 006F5B53 mov [eax], ebx
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x28u)));  // 006F5B55 mov al, byte ptr [esp+0x28]
    ua = (c.eax & 0xFF);
    Push(c, 0x10u);  // 006F5B5B push 0x10
    if (ua == 0) goto loc_006F5B8D;  // 006F5B5D jz 0x006F5B8D
    c.ecx = R32(0x921FDCu);  // 006F5B5F mov ecx, [0x00921FDC]
    c.esi = R32(c.ecx + 0xA78u);  // 006F5B65 mov esi, [ecx+0xA78]
loc_006F5B6B:
    CallAt(c, R32(0x922928u), 0x006F5B71);  // 006F5B6B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006F5B71 add esp, 0x04
    if (c.eax == 0) goto loc_006F5B9B;  // 006F5B76 jz 0x006F5B9B
    W32(c.eax, 0x7F4AACu);  // 006F5B78 mov dword ptr [eax], 0x7F4AAC
    W32(c.eax + 0x4u, 0x6F11D0u);  // 006F5B7E mov dword ptr [eax+0x04], 0x6F11D0
    W32(c.eax + 0x8u, c.esi);  // 006F5B85 mov [eax+0x08], esi
    W32(c.eax + 0xCu, c.ebx);  // 006F5B88 mov [eax+0x0C], ebx
    goto loc_006F5B9D;  // 006F5B8B jmp 0x006F5B9D
loc_006F5B8D:
    c.edx = R32(0x921FDCu);  // 006F5B8D mov edx, [0x00921FDC]
    c.esi = R32(c.edx + 0xA78u);  // 006F5B93 mov esi, [edx+0xA78]
    goto loc_006F5B6B;  // 006F5B99 jmp 0x006F5B6B
loc_006F5B9B:
    c.eax = 0u;  // 006F5B9B xor eax, eax
loc_006F5B9D:
    Push(c, 0x0u);  // 006F5B9D push 0x00
    Push(c, c.eax);  // 006F5B9F push eax
    Push(c, c.esi);  // 006F5BA0 push esi
    Push(c, 0x0u);  // 006F5BA1 push 0x00
    Push(c, 0x0u);  // 006F5BA3 push 0x00
    Push(c, 0x0u);  // 006F5BA5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F5BAD);  // 006F5BA7 call [0x0092216C]
    c.ecx = R32(c.esp + 0x28u);  // 006F5BAD mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 006F5BB1 add esp, 0x18
    c.edi = Pop(c);  // 006F5BB4 pop edi
    c.esi = Pop(c);  // 006F5BB5 pop esi
    W32(c.fs_base, c.ecx);  // 006F5BB6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F5BBD pop ebx
    c.esp = c.esp + 0x10u;  // 006F5BBE add esp, 0x10
    return Ret(c);  // 006F5BC1 ret
}

// BroLvl_mons1_Start_JeepCrashFlash (006F60D0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_SetHealth, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrEnt_SetAnimname ("ai_driver"), the script interface's GScr_GetTagOrigin ("tag_driver"), the script interface's GScr_GetTagAngles ("tag_driver"), the script interface's GScr_LinkToTagWithOffset ("tag_driver"), the script interface's GScr_SetEntFlag4000000, the script interface's ScrEnt_SetAnimname ("ai_passenger"), the script interface's GScr_GetTagOrigin ("tag_passenger"), the script interface's GScr_GetTagAngles ("tag_passenger"), the script interface's GScr_LinkToTagWithOffset ("tag_passenger"), the script interface's GScr_SetEntFlag4000000, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_mons1_JeepCrashFlash; in an SEH frame, its script strings released
void BroLvl_mons1_Start_JeepCrashFlash(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006F60D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006F60D6 push 0xFFFFFFFF
    Push(c, 0x361A55u);  // 006F60D8 push 0x361A55
    Push(c, c.eax);  // 006F60DD push eax
    c.eax = R32(0x921FDCu);  // 006F60DE mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 006F60E3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 006F60EA sub esp, 0x20
    Push(c, c.ebx);  // 006F60ED push ebx
    Push(c, c.esi);  // 006F60EE push esi
    c.esi = R32(c.eax + 0x9CCu);  // 006F60EF mov esi, [eax+0x9CC]
    Push(c, c.edi);  // 006F60F5 push edi
    Push(c, 0xCu);  // 006F60F6 push 0x0C
    CallAt(c, R32(0x922928u), 0x006F60FE);  // 006F60F8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006F60FE add esp, 0x04
    if (c.eax != 0) {  // 006F6103 jz 0x006F6117
        W32(c.eax, 0x7F5BA0u);  // 006F6105 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D4220u);  // 006F610B mov dword ptr [eax+0x04], 0x6D4220
        W32(c.eax + 0x8u, c.esi);  // 006F6112 mov [eax+0x08], esi
        goto loc_006F6119;  // 006F6115 jmp 0x006F6119
    }
    c.eax = 0u;  // 006F6117 xor eax, eax
loc_006F6119:
    Push(c, 0x0u);  // 006F6119 push 0x00
    Push(c, c.eax);  // 006F611B push eax
    Push(c, c.esi);  // 006F611C push esi
    Push(c, 0x0u);  // 006F611D push 0x00
    Push(c, 0x0u);  // 006F611F push 0x00
    Push(c, 0x0u);  // 006F6121 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F6129);  // 006F6123 call [0x0092216C]
    c.ecx = R32(0x921FDCu);  // 006F6129 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x9CCu);  // 006F612F mov edx, [ecx+0x9CC]
    Push(c, 0x989680u);  // 006F6135 push 0x989680
    Push(c, c.edx);  // 006F613A push edx
    CallAt(c, R32(0x922B94u), 0x006F6141);  // 006F613B call [0x00922B94]
    c.eax = R32(0x921FDCu);  // 006F6141 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9CCu);  // 006F6146 mov eax, [eax+0x9CC]
    Push(c, c.eax);  // 006F614C push eax
    CallAt(c, 0x0011DB20, 0x006F6152);  // 006F614D call 0x0011DB20
    c.esp = c.esp + 0x24u;  // 006F6152 add esp, 0x24
    if (c.eax == 0) {  // 006F6157 jnz 0x006F615E
        c.eax = 0x922E94u;  // 006F6159 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F615E push 0x2D315AF3
    c.ecx = c.eax;  // 006F6163 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F616A);  // 006F6165 call 0x0045CD50
    c.esi = c.eax;  // 006F616A mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006F616C mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 006F6171 jnbe 0x006F617E
        Push(c, 0x4u);  // 006F6173 push 0x04
        Push(c, 0x1u);  // 006F6175 push 0x01
        c.ecx = c.esi;  // 006F6177 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F617E);  // 006F6179 call 0x00015A90
    }
    c.ecx = R32(0x921FDCu);  // 006F617E mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x9CCu);  // 006F6184 mov eax, [ecx+0x9CC]
    c.esi = R32(c.esi);  // 006F618A mov esi, [esi]
    c.ebx = R32(c.esi);  // 006F618C mov ebx, [esi]
    Push(c, c.eax);  // 006F618E push eax
    CallAt(c, 0x0011DB20, 0x006F6194);  // 006F618F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F6194 add esp, 0x04
    if (c.eax == 0) {  // 006F6199 jnz 0x006F61A0
        c.eax = 0x922E94u;  // 006F619B mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F61A0 push 0x2D315AF3
    c.ecx = c.eax;  // 006F61A5 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F61AC);  // 006F61A7 call 0x0045CD50
    c.esi = c.eax;  // 006F61AC mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 006F61B2 jnbe 0x006F61BF
        Push(c, 0x5u);  // 006F61B4 push 0x05
        Push(c, 0x2u);  // 006F61B6 push 0x02
        c.ecx = c.esi;  // 006F61B8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F61BF);  // 006F61BA call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F61BF mov eax, [esi]
    c.esi = R32(c.eax + 0x4u);  // 006F61C1 mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 006F61C4 add eax, 0x04
    Push(c, 0x812E74u);  // 006F61C7 push 0x812E74
    c.ecx = c.esp + 0x10u;  // 006F61CC lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006F61D5);  // 006F61D0 call 0x0011EB50
    Push(c, c.ecx);  // 006F61D5 push ecx
    c.edx = c.esp + 0x10u;  // 006F61D6 lea edx, [esp+0x10]
    c.ecx = c.esp;  // 006F61DA mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006F61DC mov [esp+0x14], esp
    Push(c, c.edx);  // 006F61E0 push edx
    W32(c.esp + 0x3Cu, 0x0u);  // 006F61E1 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D5E0, 0x006F61EE);  // 006F61E9 call 0x0011D5E0
    Push(c, c.ebx);  // 006F61EE push ebx
    CallAt(c, R32(0x922C44u), 0x006F61F5);  // 006F61EF call [0x00922C44]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006F61F5 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 006F61F8 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 006F61FB lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.edi);  // 006F61FF mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x006F6208);  // 006F6203 call 0x0011D640
    Push(c, 0x7F5C28u);  // 006F6208 push 0x7F5C28
    c.ecx = c.esp + 0x10u;  // 006F620D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006F6216);  // 006F6211 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006F6216 mov eax, [0x00921FDC]
    LoadSS(c, 0, R32(0x922EB8u));  // 006F621B movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax + 0x9CCu);  // 006F6223 mov eax, [eax+0x9CC]
    c.ecx = c.esp + 0xCu;  // 006F6229 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006F622D push ecx
    c.edx = c.esp + 0x18u;  // 006F622E lea edx, [esp+0x18]
    Push(c, c.edx);  // 006F6232 push edx
    Push(c, c.eax);  // 006F6233 push eax
    W32(c.esp + 0x40u, 0x1u);  // 006F6234 mov dword ptr [esp+0x40], 0x01
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006F623C movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006F6242 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006F6248 movss [esp+0x28], xmm0
    CallAt(c, R32(0x92261Cu), 0x006F6254);  // 006F624E call [0x0092261C]
    c.esp = c.esp + 0xCu;  // 006F6254 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 006F6257 lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.edi);  // 006F625B mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x006F6264);  // 006F625F call 0x0011D640
    Push(c, 0x7F5C28u);  // 006F6264 push 0x7F5C28
    c.ecx = c.esp + 0x10u;  // 006F6269 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006F6272);  // 006F626D call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006F6272 mov eax, [0x00921FDC]
    LoadSS(c, 0, R32(0x922EB8u));  // 006F6277 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax + 0x9CCu);  // 006F627F mov eax, [eax+0x9CC]
    c.ecx = c.esp + 0xCu;  // 006F6285 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006F6289 push ecx
    c.edx = c.esp + 0x18u;  // 006F628A lea edx, [esp+0x18]
    Push(c, c.edx);  // 006F628E push edx
    Push(c, c.eax);  // 006F628F push eax
    W32(c.esp + 0x40u, 0x2u);  // 006F6290 mov dword ptr [esp+0x40], 0x02
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006F6298 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006F629E movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006F62A4 movss [esp+0x28], xmm0
    CallAt(c, R32(0x922620u), 0x006F62B0);  // 006F62AA call [0x00922620]
    c.esp = c.esp + 0xCu;  // 006F62B0 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 006F62B3 lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.edi);  // 006F62B7 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x006F62C0);  // 006F62BB call 0x0011D640
    Push(c, 0x7F5C28u);  // 006F62C0 push 0x7F5C28
    c.ecx = c.esp + 0x10u;  // 006F62C5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006F62CE);  // 006F62C9 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006F62CE xorps xmm0, xmm0
    c.eax = R32(0x921FDCu);  // 006F62D1 mov eax, [0x00921FDC]
    Push(c, 0x0u);  // 006F62D6 push 0x00
    c.ecx = c.esp + 0x18u;  // 006F62D8 lea ecx, [esp+0x18]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006F62DC movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006F62E2 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006F62E8 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006F62EE movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006F62F4 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006F62FA movss [esp+0x2C], xmm0
    c.eax = R32(c.eax + 0x9CCu);  // 006F6300 mov eax, [eax+0x9CC]
    W32(c.esp + 0x38u, 0x3u);  // 006F6306 mov dword ptr [esp+0x38], 0x03
    Push(c, c.ecx);  // 006F630E push ecx
    c.edx = c.esp + 0x28u;  // 006F630F lea edx, [esp+0x28]
    Push(c, c.edx);  // 006F6313 push edx
    c.ecx = c.esp + 0x18u;  // 006F6314 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006F6318 push ecx
    Push(c, c.eax);  // 006F6319 push eax
    Push(c, c.ebx);  // 006F631A push ebx
    CallAt(c, R32(0x9224F4u), 0x006F6321);  // 006F631B call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006F6321 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 006F6324 lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.edi);  // 006F6328 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x006F6331);  // 006F632C call 0x0011D640
    Push(c, c.ebx);  // 006F6331 push ebx
    CallAt(c, R32(0x922A40u), 0x006F6338);  // 006F6332 call [0x00922A40]
    c.esp = c.esp + 0x4u;  // 006F6338 add esp, 0x04
    Push(c, 0x812E54u);  // 006F633B push 0x812E54
    c.ecx = c.esp + 0x10u;  // 006F6340 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006F6349);  // 006F6344 call 0x0011EB50
    Push(c, c.ecx);  // 006F6349 push ecx
    c.edx = c.esp + 0x10u;  // 006F634A lea edx, [esp+0x10]
    c.ecx = c.esp;  // 006F634E mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006F6350 mov [esp+0x14], esp
    Push(c, c.edx);  // 006F6354 push edx
    W32(c.esp + 0x3Cu, 0x4u);  // 006F6355 mov dword ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011D5E0, 0x006F6362);  // 006F635D call 0x0011D5E0
    Push(c, c.esi);  // 006F6362 push esi
    CallAt(c, R32(0x922C44u), 0x006F6369);  // 006F6363 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006F6369 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 006F636C lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.edi);  // 006F6370 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x006F6379);  // 006F6374 call 0x0011D640
    Push(c, 0x7F5C18u);  // 006F6379 push 0x7F5C18
    c.ecx = c.esp + 0x10u;  // 006F637E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006F6387);  // 006F6382 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006F6387 mov eax, [0x00921FDC]
    LoadSS(c, 0, R32(0x922EB8u));  // 006F638C movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax + 0x9CCu);  // 006F6394 mov eax, [eax+0x9CC]
    c.ecx = c.esp + 0xCu;  // 006F639A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006F639E push ecx
    c.edx = c.esp + 0x24u;  // 006F639F lea edx, [esp+0x24]
    Push(c, c.edx);  // 006F63A3 push edx
    Push(c, c.eax);  // 006F63A4 push eax
    W32(c.esp + 0x40u, 0x5u);  // 006F63A5 mov dword ptr [esp+0x40], 0x05
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006F63AD movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006F63B3 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006F63B9 movss [esp+0x34], xmm0
    CallAt(c, R32(0x92261Cu), 0x006F63C5);  // 006F63BF call [0x0092261C]
    c.esp = c.esp + 0xCu;  // 006F63C5 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 006F63C8 lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.edi);  // 006F63CC mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x006F63D5);  // 006F63D0 call 0x0011D640
    Push(c, 0x7F5C18u);  // 006F63D5 push 0x7F5C18
    c.ecx = c.esp + 0x10u;  // 006F63DA lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006F63E3);  // 006F63DE call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006F63E3 mov eax, [0x00921FDC]
    LoadSS(c, 0, R32(0x922EB8u));  // 006F63E8 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax + 0x9CCu);  // 006F63F0 mov eax, [eax+0x9CC]
    c.ecx = c.esp + 0xCu;  // 006F63F6 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006F63FA push ecx
    c.edx = c.esp + 0x24u;  // 006F63FB lea edx, [esp+0x24]
    Push(c, c.edx);  // 006F63FF push edx
    Push(c, c.eax);  // 006F6400 push eax
    W32(c.esp + 0x40u, 0x6u);  // 006F6401 mov dword ptr [esp+0x40], 0x06
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006F6409 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006F640F movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006F6415 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922620u), 0x006F6421);  // 006F641B call [0x00922620]
    c.esp = c.esp + 0xCu;  // 006F6421 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 006F6424 lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.edi);  // 006F6428 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x006F6431);  // 006F642C call 0x0011D640
    Push(c, 0x7F5C18u);  // 006F6431 push 0x7F5C18
    c.ecx = c.esp + 0x10u;  // 006F6436 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006F643F);  // 006F643A call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006F643F xorps xmm0, xmm0
    W32(c.esp + 0x34u, 0x7u);  // 006F6442 mov dword ptr [esp+0x34], 0x07
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006F644A movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006F6450 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006F6456 movss [esp+0x28], xmm0
    c.eax = R32(0x921FDCu);  // 006F645C mov eax, [0x00921FDC]
    Push(c, 0x0u);  // 006F6461 push 0x00
    c.ecx = c.esp + 0x24u;  // 006F6463 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006F6467 push ecx
    c.edx = c.esp + 0x1Cu;  // 006F6468 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006F646C push edx
    c.ecx = c.esp + 0x18u;  // 006F646D lea ecx, [esp+0x18]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006F6471 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006F6477 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006F647D movss [esp+0x28], xmm0
    c.eax = R32(c.eax + 0x9CCu);  // 006F6483 mov eax, [eax+0x9CC]
    Push(c, c.ecx);  // 006F6489 push ecx
    Push(c, c.eax);  // 006F648A push eax
    Push(c, c.esi);  // 006F648B push esi
    CallAt(c, R32(0x9224F4u), 0x006F6492);  // 006F648C call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006F6492 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 006F6495 lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.edi);  // 006F6499 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x006F64A2);  // 006F649D call 0x0011D640
    Push(c, c.esi);  // 006F64A2 push esi
    CallAt(c, R32(0x922A40u), 0x006F64A9);  // 006F64A3 call [0x00922A40]
    Push(c, 0xCu);  // 006F64A9 push 0x0C
    CallAt(c, R32(0x922928u), 0x006F64B1);  // 006F64AB call [0x00922928]
    c.esp = c.esp + 0x8u;  // 006F64B1 add esp, 0x08
    if (c.eax != 0) {  // 006F64B6 jz 0x006F64CA
        W32(c.eax, 0x7F5BA0u);  // 006F64B8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6EB7B0u);  // 006F64BE mov dword ptr [eax+0x04], 0x6EB7B0
        W32(c.eax + 0x8u, c.esi);  // 006F64C5 mov [eax+0x08], esi
        goto loc_006F64CC;  // 006F64C8 jmp 0x006F64CC
    }
    c.eax = 0u;  // 006F64CA xor eax, eax
loc_006F64CC:
    Push(c, 0x0u);  // 006F64CC push 0x00
    Push(c, c.eax);  // 006F64CE push eax
    Push(c, c.esi);  // 006F64CF push esi
    Push(c, 0x0u);  // 006F64D0 push 0x00
    Push(c, 0x0u);  // 006F64D2 push 0x00
    Push(c, 0x0u);  // 006F64D4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F64DC);  // 006F64D6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x44u);  // 006F64DC mov ecx, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 006F64E0 add esp, 0x18
    c.edi = Pop(c);  // 006F64E3 pop edi
    c.esi = Pop(c);  // 006F64E4 pop esi
    W32(c.fs_base, c.ecx);  // 006F64E5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F64EC pop ebx
    c.esp = c.esp + 0x2Cu;  // 006F64ED add esp, 0x2C
    return Ret(c);  // 006F64F0 ret
}

// BroLvl_mons1_PlayEventSounds (006F76D0): calls ScrIface_Jump9E8 ("MONS1_Event3_IMP_bullet_helmet"), ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_PlayLoopSound, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_PlayLoopSound, the script interface's GScr_PlayLoopSound ("MONS1_Event4_IMP_Jeep2_Jeep1"), the script interface's GScr_PlayLoopSound ("Mons1_event1_skid_dirt"), the script interface's GScr_PlayLoopSound ("Mons1_event3_Jeep_GearGrind"), the script interface's GScr_PlayLoopSound ("Mons1_event1_skid_dirt"); in an SEH frame, its script strings released
void BroLvl_mons1_PlayEventSounds(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006F76D0 push 0xFFFFFFFF
    Push(c, 0x361C07u);  // 006F76D2 push 0x361C07
    c.eax = R32(c.fs_base);  // 006F76D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F76DD push eax
    W32(c.fs_base, c.esp);  // 006F76DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006F76E5 sub esp, 0x08
    Push(c, c.esi);  // 006F76E8 push esi
    Push(c, c.edi);  // 006F76E9 push edi
    Push(c, 0x81B78Cu);  // 006F76EA push 0x81B78C
    c.ecx = c.esp + 0xCu;  // 006F76EF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006F76F8);  // 006F76F3 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006F76F8 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA3Cu);  // 006F76FD mov eax, [eax+0xA3C]
    Push(c, c.eax);  // 006F7703 push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 006F7704 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011DB20, 0x006F7711);  // 006F770C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7711 add esp, 0x04
    if (c.eax == 0) {  // 006F7716 jnz 0x006F771D
        c.eax = 0x922E94u;  // 006F7718 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F771D push 0x2D315AF3
    c.ecx = c.eax;  // 006F7722 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7729);  // 006F7724 call 0x0045CD50
    c.esi = c.eax;  // 006F7729 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 006F772F jnbe 0x006F773C
        Push(c, 0x5u);  // 006F7731 push 0x05
        Push(c, 0x2u);  // 006F7733 push 0x02
        c.ecx = c.esi;  // 006F7735 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F773C);  // 006F7737 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F773C mov eax, [esi]
    Push(c, 0x0u);  // 006F773E push 0x00
    Push(c, 0x1u);  // 006F7740 push 0x01
    c.eax = c.eax + 0x4u;  // 006F7742 add eax, 0x04
    c.eax = R32(c.eax);  // 006F7745 mov eax, [eax]
    Push(c, 0x25635B90u);  // 006F7747 push 0x25635B90
    c.ecx = c.esp + 0x14u;  // 006F774C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006F7750 push ecx
    Push(c, c.eax);  // 006F7751 push eax
    CallAt(c, R32(0x9221E4u), 0x006F7758);  // 006F7752 call [0x009221E4]
    c.edx = R32(0x921FDCu);  // 006F7758 mov edx, [0x00921FDC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006F775E or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006F7761 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006F7764 lea ecx, [esp+0x08]
    W32(c.edx + 0xA24u, c.eax);  // 006F7768 mov [edx+0xA24], eax
    W32(c.esp + 0x18u, c.esi);  // 006F776E mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006F7777);  // 006F7772 call 0x0011D640
    Push(c, 0x81B778u);  // 006F7777 push 0x81B778
    c.ecx = c.esp + 0xCu;  // 006F777C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006F7785);  // 006F7780 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006F7785 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA3Cu);  // 006F778A mov eax, [eax+0xA3C]
    Push(c, c.eax);  // 006F7790 push eax
    W32(c.esp + 0x1Cu, 0x1u);  // 006F7791 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011DB20, 0x006F779E);  // 006F7799 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F779E add esp, 0x04
    if (c.eax == 0) {  // 006F77A3 jnz 0x006F77AA
        c.eax = 0x922E94u;  // 006F77A5 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F77AA push 0x2D315AF3
    c.ecx = c.eax;  // 006F77AF mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F77B6);  // 006F77B1 call 0x0045CD50
    c.edi = c.eax;  // 006F77B6 mov edi, eax
    if (R32(c.edi + 0x8u) <= 0x1u) {  // 006F77BC jnbe 0x006F77C9
        Push(c, 0x5u);  // 006F77BE push 0x05
        Push(c, 0x2u);  // 006F77C0 push 0x02
        c.ecx = c.edi;  // 006F77C2 mov ecx, edi
        CallAt(c, 0x00015A90, 0x006F77C9);  // 006F77C4 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 006F77C9 mov eax, [edi]
    Push(c, 0x0u);  // 006F77CB push 0x00
    Push(c, 0x1u);  // 006F77CD push 0x01
    c.eax = c.eax + 0x4u;  // 006F77CF add eax, 0x04
    c.eax = R32(c.eax);  // 006F77D2 mov eax, [eax]
    Push(c, 0x25635B90u);  // 006F77D4 push 0x25635B90
    c.ecx = c.esp + 0x14u;  // 006F77D9 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006F77DD push ecx
    Push(c, c.eax);  // 006F77DE push eax
    CallAt(c, R32(0x9221E4u), 0x006F77E5);  // 006F77DF call [0x009221E4]
    c.edx = R32(0x921FDCu);  // 006F77E5 mov edx, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 006F77EB add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006F77EE lea ecx, [esp+0x08]
    W32(c.edx + 0xA7Cu, c.eax);  // 006F77F2 mov [edx+0xA7C], eax
    W32(c.esp + 0x18u, c.esi);  // 006F77F8 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006F7801);  // 006F77FC call 0x0011D640
    Push(c, 0x81B758u);  // 006F7801 push 0x81B758
    c.ecx = c.esp + 0xCu;  // 006F7806 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006F780F);  // 006F780A call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006F780F mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9CCu);  // 006F7814 mov eax, [eax+0x9CC]
    Push(c, 0x0u);  // 006F781A push 0x00
    Push(c, 0x1u);  // 006F781C push 0x01
    Push(c, 0x25635B90u);  // 006F781E push 0x25635B90
    c.ecx = c.esp + 0x14u;  // 006F7823 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006F7827 push ecx
    Push(c, c.eax);  // 006F7828 push eax
    W32(c.esp + 0x2Cu, 0x2u);  // 006F7829 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221E4u), 0x006F7837);  // 006F7831 call [0x009221E4]
    c.edx = R32(0x921FDCu);  // 006F7837 mov edx, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 006F783D add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006F7840 lea ecx, [esp+0x08]
    W32(c.edx + 0xA34u, c.eax);  // 006F7844 mov [edx+0xA34], eax
    W32(c.esp + 0x18u, c.esi);  // 006F784A mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006F7853);  // 006F784E call 0x0011D640
    Push(c, 0x81B740u);  // 006F7853 push 0x81B740
    c.ecx = c.esp + 0xCu;  // 006F7858 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006F7861);  // 006F785C call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006F7861 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA3Cu);  // 006F7866 mov eax, [eax+0xA3C]
    Push(c, 0x0u);  // 006F786C push 0x00
    Push(c, 0x1u);  // 006F786E push 0x01
    Push(c, 0x25635B90u);  // 006F7870 push 0x25635B90
    c.ecx = c.esp + 0x14u;  // 006F7875 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006F7879 push ecx
    Push(c, c.eax);  // 006F787A push eax
    W32(c.esp + 0x2Cu, 0x3u);  // 006F787B mov dword ptr [esp+0x2C], 0x03
    CallAt(c, R32(0x9221E4u), 0x006F7889);  // 006F7883 call [0x009221E4]
    c.edx = R32(0x921FDCu);  // 006F7889 mov edx, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 006F788F add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006F7892 lea ecx, [esp+0x08]
    W32(c.edx + 0x930u, c.eax);  // 006F7896 mov [edx+0x930], eax
    W32(c.esp + 0x18u, c.esi);  // 006F789C mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006F78A5);  // 006F78A0 call 0x0011D640
    Push(c, 0x81B724u);  // 006F78A5 push 0x81B724
    c.ecx = c.esp + 0xCu;  // 006F78AA lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006F78B3);  // 006F78AE call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006F78B3 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA3Cu);  // 006F78B8 mov eax, [eax+0xA3C]
    Push(c, 0x0u);  // 006F78BE push 0x00
    Push(c, 0x1u);  // 006F78C0 push 0x01
    Push(c, 0x25635B90u);  // 006F78C2 push 0x25635B90
    c.ecx = c.esp + 0x14u;  // 006F78C7 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006F78CB push ecx
    Push(c, c.eax);  // 006F78CC push eax
    W32(c.esp + 0x2Cu, 0x4u);  // 006F78CD mov dword ptr [esp+0x2C], 0x04
    CallAt(c, R32(0x9221E4u), 0x006F78DB);  // 006F78D5 call [0x009221E4]
    c.edx = R32(0x921FDCu);  // 006F78DB mov edx, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 006F78E1 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006F78E4 lea ecx, [esp+0x08]
    W32(c.edx + 0x880u, c.eax);  // 006F78E8 mov [edx+0x880], eax
    W32(c.esp + 0x18u, c.esi);  // 006F78EE mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006F78F7);  // 006F78F2 call 0x0011D640
    Push(c, 0x81B740u);  // 006F78F7 push 0x81B740
    c.ecx = c.esp + 0x10u;  // 006F78FC lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006F7905);  // 006F7900 call 0x0011EB50
    W32(c.esp + 0x18u, 0x5u);  // 006F7905 mov dword ptr [esp+0x18], 0x05
    c.eax = R32(0x921FDCu);  // 006F790D mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA3Cu);  // 006F7912 mov eax, [eax+0xA3C]
    Push(c, 0x0u);  // 006F7918 push 0x00
    Push(c, 0x1u);  // 006F791A push 0x01
    Push(c, 0x25635B90u);  // 006F791C push 0x25635B90
    c.ecx = c.esp + 0x18u;  // 006F7921 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006F7925 push ecx
    Push(c, c.eax);  // 006F7926 push eax
    CallAt(c, R32(0x9221E4u), 0x006F792D);  // 006F7927 call [0x009221E4]
    c.edx = R32(0x921FDCu);  // 006F792D mov edx, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 006F7933 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006F7936 lea ecx, [esp+0x0C]
    W32(c.edx + 0xAB8u, c.eax);  // 006F793A mov [edx+0xAB8], eax
    W32(c.esp + 0x18u, c.esi);  // 006F7940 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006F7949);  // 006F7944 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006F7949 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 006F794D pop edi
    W32(c.fs_base, c.ecx);  // 006F794E mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006F7955 pop esi
    c.esp = c.esp + 0x14u;  // 006F7956 add esp, 0x14
    return Ret(c);  // 006F7959 ret
}

// BroLvl_mons1_KeyArrayThreadsTail (006F7FD9): calls ScrIface_Jump9E8, ScriptKeyTable_GetArray, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_IsSentient, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_Delete (2 times)
void BroLvl_mons1_KeyArrayThreadsTail(X86Context& c) {
    c.esp = c.esp;  // 006F7FD9 lea esp, [esp]
loc_006F7FE0:
    c.ecx = R32(0x921FDCu);  // 006F7FE0 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA3Cu);  // 006F7FE6 mov eax, [ecx+0xA3C]
    Push(c, c.eax);  // 006F7FEC push eax
    CallAt(c, 0x0011DB20, 0x006F7FF2);  // 006F7FED call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7FF2 add esp, 0x04
    if (c.eax == 0) {  // 006F7FF7 jnz 0x006F7FFE
        c.eax = 0x922E94u;  // 006F7FF9 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7FFE push 0x2D315AF3
    c.ecx = c.eax;  // 006F8003 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F800A);  // 006F8005 call 0x0045CD50
    c.ecx = R32(c.eax + 0x8u);  // 006F800A mov ecx, [eax+0x08]
    c.edx = c.edi - 0x1u;  // 006F800D lea edx, [edi-0x01]
    if (int32_t(c.edx) >= int32_t(c.ecx)) goto loc_006F8119;  // 006F8012 jnl 0x006F8119
    c.eax = R32(0x921FDCu);  // 006F8018 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA3Cu);  // 006F801D mov eax, [eax+0xA3C]
    Push(c, c.eax);  // 006F8023 push eax
    CallAt(c, 0x0011DB20, 0x006F8029);  // 006F8024 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F8029 add esp, 0x04
    if (c.eax == 0) {  // 006F802E jnz 0x006F8035
        c.eax = 0x922E94u;  // 006F8030 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F8035 push 0x2D315AF3
    c.ecx = c.eax;  // 006F803A mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F8041);  // 006F803C call 0x0045CD50
    c.esi = c.eax;  // 006F8041 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006F8043 mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 006F8046 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 006F804B jb 0x006F8059
        c.ecx = c.edi + 0x3u;  // 006F804D lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 006F8050 push ecx
        Push(c, c.edi);  // 006F8051 push edi
        c.ecx = c.esi;  // 006F8052 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F8059);  // 006F8054 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F8059 mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 006F805B mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 006F805E add eax, ebx
    Push(c, c.edx);  // 006F8060 push edx
    CallAt(c, R32(0x922214u), 0x006F8067);  // 006F8061 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F8067 add esp, 0x04
    if (c.eax == 0) goto loc_006F8110;  // 006F806C jz 0x006F8110
    c.eax = R32(0x921FDCu);  // 006F8072 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA3Cu);  // 006F8077 mov eax, [eax+0xA3C]
    Push(c, c.eax);  // 006F807D push eax
    CallAt(c, 0x0011DB20, 0x006F8083);  // 006F807E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F8083 add esp, 0x04
    if (c.eax == 0) {  // 006F8088 jnz 0x006F808F
        c.eax = 0x922E94u;  // 006F808A mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F808F push 0x2D315AF3
    c.ecx = c.eax;  // 006F8094 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F809B);  // 006F8096 call 0x0045CD50
    c.esi = c.eax;  // 006F809B mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 006F80A0 jb 0x006F80AE
        c.ecx = c.edi + 0x3u;  // 006F80A2 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 006F80A5 push ecx
        Push(c, c.edi);  // 006F80A6 push edi
        c.ecx = c.esi;  // 006F80A7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F80AE);  // 006F80A9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F80AE mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 006F80B0 add eax, ebx
    c.eax = R32(c.eax);  // 006F80B2 mov eax, [eax]
    Push(c, c.eax);  // 006F80B4 push eax
    CallAt(c, R32(0x922220u), 0x006F80BB);  // 006F80B5 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006F80BB add esp, 0x04
    if (c.eax != 0) goto loc_006F8110;  // 006F80C0 jnz 0x006F8110
    c.edx = R32(0x921FDCu);  // 006F80C2 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA3Cu);  // 006F80C8 mov eax, [edx+0xA3C]
    Push(c, c.eax);  // 006F80CE push eax
    CallAt(c, 0x0011DB20, 0x006F80D4);  // 006F80CF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F80D4 add esp, 0x04
    if (c.eax == 0) {  // 006F80D9 jnz 0x006F80E0
        c.eax = 0x922E94u;  // 006F80DB mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F80E0 push 0x2D315AF3
    c.ecx = c.eax;  // 006F80E5 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F80EC);  // 006F80E7 call 0x0045CD50
    c.esi = c.eax;  // 006F80EC mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 006F80F1 jb 0x006F80FF
        c.eax = c.edi + 0x3u;  // 006F80F3 lea eax, [edi+0x03]
        Push(c, c.eax);  // 006F80F6 push eax
        Push(c, c.edi);  // 006F80F7 push edi
        c.ecx = c.esi;  // 006F80F8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F80FF);  // 006F80FA call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F80FF mov eax, [esi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 006F8101 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 006F8104 add eax, ebx
    Push(c, c.ecx);  // 006F8106 push ecx
    CallAt(c, R32(0x922540u), 0x006F810D);  // 006F8107 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006F810D add esp, 0x04
loc_006F8110:
    c.edi = c.edi + 1u;  // 006F8110 inc edi
    c.ebx = c.ebx + 0x4u;  // 006F8111 add ebx, 0x04
    goto loc_006F7FE0;  // 006F8114 jmp 0x006F7FE0
loc_006F8119:
    c.edx = R32(0x921FDCu);  // 006F8119 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x974u);  // 006F811F mov eax, [edx+0x974]
    Push(c, c.eax);  // 006F8125 push eax
    CallAt(c, R32(0x922540u), 0x006F812C);  // 006F8126 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006F812C add esp, 0x04
    c.edi = Pop(c);  // 006F812F pop edi
    c.esi = Pop(c);  // 006F8130 pop esi
    c.ebp = Pop(c);  // 006F8131 pop ebp
    c.ebx = Pop(c);  // 006F8132 pop ebx
    c.ecx = Pop(c);  // 006F8133 pop ecx
    return Ret(c);  // 006F8134 ret
}

// BroLvl_mons1_RemoveAndStartThread (006F9200): calls PtrArray_RemoveValue, Scr_StartThread_ent_arrent_i_PROLOGUE, Scr_StartThread_ent_ent_i_PROLOGUE, Scr_StartThread_ent_vec_str_MONS1_73C130, Scr_StartThread_ent_f_PROLOGUE
void BroLvl_mons1_RemoveAndStartThread(X86Context& c) {
    Push(c, c.ecx);  // 006F9200 push ecx
    Push(c, c.ecx);  // 006F9201 push ecx
    c.ecx = R32(0x921FDCu);  // 006F9202 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0xA78u);  // 006F9208 mov edx, [ecx+0xA78]
    c.eax = c.esp;  // 006F920E mov eax, esp
    W32(c.eax, c.edx);  // 006F9210 mov [eax], edx
    c.eax = R32(0x921FDCu);  // 006F9212 mov eax, [0x00921FDC]
    c.eax = c.eax + 0xA64u;  // 006F9217 add eax, 0xA64
    Push(c, c.eax);  // 006F921C push eax
    CallAt(c, 0x0019BA60, 0x006F9222);  // 006F921D call 0x0019BA60
    c.eax = R32(0x921FDCu);  // 006F9222 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006F9227 add esp, 0x08
    if (c.eax != 0) {  // 006F922C jz 0x006F9233
        c.ecx = c.eax + 0x4u;  // 006F922E lea ecx, [eax+0x04]
        goto loc_006F9235;  // 006F9231 jmp 0x006F9235
    }
    c.ecx = 0u;  // 006F9233 xor ecx, ecx
loc_006F9235:
    c.edx = c.esp;  // 006F9235 lea edx, [esp]
    Push(c, c.edx);  // 006F9238 push edx
    c.eax = c.eax + 0xA64u;  // 006F9239 add eax, 0xA64
    Push(c, c.eax);  // 006F923E push eax
    Push(c, c.ecx);  // 006F923F push ecx
    c.ecx = R32(c.ecx);  // 006F9240 mov ecx, [ecx]
    c.eax = c.esp;  // 006F9242 mov eax, esp
    Push(c, 0x6EDC30u);  // 006F9244 push 0x6EDC30
    Push(c, 0x0u);  // 006F9249 push 0x00
    Push(c, 0x0u);  // 006F924B push 0x00
    Push(c, 0x0u);  // 006F924D push 0x00
    Push(c, 0x0u);  // 006F924F push 0x00
    W32(c.esp + 0x20u, 0x90000u);  // 006F9251 mov dword ptr [esp+0x20], 0x90000
    W32(c.eax, c.ecx);  // 006F9259 mov [eax], ecx
    CallAt(c, 0x0045E0C0, 0x006F9260);  // 006F925B call 0x0045E0C0
    c.eax = R32(0x921FDCu);  // 006F9260 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x20u;  // 006F9265 add esp, 0x20
    if (c.eax != 0) {  // 006F926A jz 0x006F9271
        c.ecx = c.eax + 0x4u;  // 006F926C lea ecx, [eax+0x04]
        goto loc_006F9273;  // 006F926F jmp 0x006F9273
    }
    c.ecx = 0u;  // 006F9271 xor ecx, ecx
loc_006F9273:
    c.edx = c.esp;  // 006F9273 lea edx, [esp]
    Push(c, c.edx);  // 006F9276 push edx
    c.eax = c.eax + 0xA78u;  // 006F9277 add eax, 0xA78
    Push(c, c.eax);  // 006F927C push eax
    Push(c, c.ecx);  // 006F927D push ecx
    c.ecx = R32(c.ecx);  // 006F927E mov ecx, [ecx]
    c.eax = c.esp;  // 006F9280 mov eax, esp
    Push(c, 0x6D6820u);  // 006F9282 push 0x6D6820
    Push(c, 0x0u);  // 006F9287 push 0x00
    Push(c, 0x0u);  // 006F9289 push 0x00
    Push(c, 0x0u);  // 006F928B push 0x00
    Push(c, 0x0u);  // 006F928D push 0x00
    W32(c.esp + 0x20u, 0x90000u);  // 006F928F mov dword ptr [esp+0x20], 0x90000
    W32(c.eax, c.ecx);  // 006F9297 mov [eax], ecx
    CallAt(c, 0x0045AD90, 0x006F929E);  // 006F9299 call 0x0045AD90
    c.eax = R32(0x921FDCu);  // 006F929E mov eax, [0x00921FDC]
    c.esp = c.esp + 0x20u;  // 006F92A3 add esp, 0x20
    if (c.eax != 0) {  // 006F92A8 jz 0x006F92AF
        c.ecx = c.eax + 0x4u;  // 006F92AA lea ecx, [eax+0x04]
        goto loc_006F92B1;  // 006F92AD jmp 0x006F92B1
    }
    c.ecx = 0u;  // 006F92AF xor ecx, ecx
loc_006F92B1:
    LoadSS(c, 0, R32(0x83EDC8u));  // 006F92B1 movss xmm0, dword ptr [0x0083EDC8]
    c.edx = c.esp;  // 006F92B9 lea edx, [esp]
    Push(c, c.edx);  // 006F92BC push edx
    c.eax = c.eax + 0xA64u;  // 006F92BD add eax, 0xA64
    Push(c, c.eax);  // 006F92C2 push eax
    Push(c, c.ecx);  // 006F92C3 push ecx
    c.ecx = R32(c.ecx);  // 006F92C4 mov ecx, [ecx]
    c.eax = c.esp;  // 006F92C6 mov eax, esp
    Push(c, 0x6F27B0u);  // 006F92C8 push 0x6F27B0
    Push(c, 0x0u);  // 006F92CD push 0x00
    Push(c, 0x0u);  // 006F92CF push 0x00
    Push(c, 0x0u);  // 006F92D1 push 0x00
    Push(c, 0x0u);  // 006F92D3 push 0x00
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006F92D5 movss [esp+0x20], xmm0
    W32(c.eax, c.ecx);  // 006F92DB mov [eax], ecx
    CallAt(c, 0x0073C130, 0x006F92E2);  // 006F92DD call 0x0073C130
    LoadSS(c, 0, R32(0x83EDC8u));  // 006F92E2 movss xmm0, dword ptr [0x0083EDC8]
    c.esp = c.esp + 0x20u;  // 006F92EA add esp, 0x20
    c.edx = c.esp;  // 006F92ED lea edx, [esp]
    Push(c, c.edx);  // 006F92F0 push edx
    Push(c, c.ecx);  // 006F92F1 push ecx
    c.ecx = R32(0x921FDCu);  // 006F92F2 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0xA78u);  // 006F92F8 mov edx, [ecx+0xA78]
    c.eax = c.esp;  // 006F92FE mov eax, esp
    Push(c, 0x6DF810u);  // 006F9300 push 0x6DF810
    Push(c, 0x0u);  // 006F9305 push 0x00
    Push(c, 0x0u);  // 006F9307 push 0x00
    Push(c, 0x0u);  // 006F9309 push 0x00
    Push(c, 0x0u);  // 006F930B push 0x00
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006F930D movss [esp+0x1C], xmm0
    W32(c.eax, c.edx);  // 006F9313 mov [eax], edx
    CallAt(c, 0x0045A920, 0x006F931A);  // 006F9315 call 0x0045A920
    c.esp = c.esp + 0x20u;  // 006F931A add esp, 0x20
    return Ret(c);  // 006F931D ret
}

// Bro_mons1_flakgun__GuyPain (006FA660): calls ScrField_0032BC4B_IsDefined_MONS1, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, 0x6E2E50, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, Scr_StartThreadFunctor1
void Bro_mons1_flakgun__GuyPain(X86Context& c) {
    Push(c, c.esi);  // 006FA660 push esi
    Push(c, c.edi);  // 006FA661 push edi
    c.edi = R32(c.esp + 0xCu);  // 006FA662 mov edi, [esp+0x0C]
    Push(c, c.ecx);  // 006FA666 push ecx
    c.eax = c.esp;  // 006FA667 mov eax, esp
    c.esi = c.esp + 0x10u;  // 006FA669 lea esi, [esp+0x10]
    W32(c.eax, c.edi);  // 006FA66D mov [eax], edi
    CallAt(c, 0x006E0720, 0x006FA674);  // 006FA66F call 0x006E0720
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 006FA674 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 006FA676 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 006FA67B jz 0x006FA71B
        Push(c, c.edi);  // 006FA681 push edi
        CallAt(c, 0x0011DB20, 0x006FA687);  // 006FA682 call 0x0011DB20
        c.esi = c.eax;  // 006FA687 mov esi, eax
        c.esp = c.esp + 0x4u;  // 006FA689 add esp, 0x04
        if (c.esi == 0) {  // 006FA68E jnz 0x006FA695
            c.esi = 0x922E94u;  // 006FA690 mov esi, 0x922E94
        }
        Push(c, 0x32BC4Bu);  // 006FA695 push 0x32BC4B
        c.ecx = c.esi;  // 006FA69A mov ecx, esi
        CallAt(c, 0x0011DB70, 0x006FA6A1);  // 006FA69C call 0x0011DB70
        if (c.eax == 0) {  // 006FA6A3 jnz 0x006FA6BA
            W32(c.esp + 0xCu, c.eax);  // 006FA6A5 mov [esp+0x0C], eax
            c.eax = c.esp + 0xCu;  // 006FA6A9 lea eax, [esp+0x0C]
            Push(c, c.eax);  // 006FA6AD push eax
            Push(c, 0x32BC4Bu);  // 006FA6AE push 0x32BC4B
            c.ecx = c.esi;  // 006FA6B3 mov ecx, esi
            CallAt(c, 0x00458E10, 0x006FA6BA);  // 006FA6B5 call 0x00458E10
        }
        c.edx = R32(c.eax);  // 006FA6BA mov edx, [eax]
        Push(c, c.ecx);  // 006FA6BC push ecx
        c.ecx = c.esp;  // 006FA6BD mov ecx, esp
        W32(c.ecx, c.edx);  // 006FA6BF mov [ecx], edx
        CallAt(c, 0x006E2E50, 0x006FA6C6);  // 006FA6C1 call 0x006E2E50
        Push(c, c.edi);  // 006FA6C6 push edi
        CallAt(c, 0x0011DB20, 0x006FA6CC);  // 006FA6C7 call 0x0011DB20
        c.esi = c.eax;  // 006FA6CC mov esi, eax
        c.esp = c.esp + 0x8u;  // 006FA6CE add esp, 0x08
        if (c.esi == 0) {  // 006FA6D3 jnz 0x006FA6DA
            c.esi = 0x922E94u;  // 006FA6D5 mov esi, 0x922E94
        }
        Push(c, 0x32BC4Bu);  // 006FA6DA push 0x32BC4B
        c.ecx = c.esi;  // 006FA6DF mov ecx, esi
        CallAt(c, 0x0011DB70, 0x006FA6E6);  // 006FA6E1 call 0x0011DB70
        if (c.eax == 0) {  // 006FA6E8 jnz 0x006FA6FF
            W32(c.esp + 0xCu, c.eax);  // 006FA6EA mov [esp+0x0C], eax
            c.eax = c.esp + 0xCu;  // 006FA6EE lea eax, [esp+0x0C]
            Push(c, c.eax);  // 006FA6F2 push eax
            Push(c, 0x32BC4Bu);  // 006FA6F3 push 0x32BC4B
            c.ecx = c.esi;  // 006FA6F8 mov ecx, esi
            CallAt(c, 0x00458E10, 0x006FA6FF);  // 006FA6FA call 0x00458E10
        }
        c.edx = R32(c.eax);  // 006FA6FF mov edx, [eax]
        Push(c, c.ecx);  // 006FA701 push ecx
        c.ecx = c.esp;  // 006FA702 mov ecx, esp
        Push(c, 0x6F3670u);  // 006FA704 push 0x6F3670
        Push(c, 0x0u);  // 006FA709 push 0x00
        Push(c, 0x0u);  // 006FA70B push 0x00
        Push(c, 0x0u);  // 006FA70D push 0x00
        Push(c, 0x0u);  // 006FA70F push 0x00
        W32(c.ecx, c.edx);  // 006FA711 mov [ecx], edx
        CallAt(c, 0x0011A910, 0x006FA718);  // 006FA713 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 006FA718 add esp, 0x18
    }
    c.edi = Pop(c);  // 006FA71B pop edi
    c.esi = Pop(c);  // 006FA71C pop esi
    return Ret(c);  // 006FA71D ret
}

// BroLvl_mons1_FriendlyChainTriggers (006FA900): calls Scr_GetEntArray ("trigger_friendlychain"), DynArray_Resize, ScrField_hce29c482_IsDefined, DynArray_Resize, ScrCall_ScrEnt_GetScriptNoteworthy, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; sets the level object's byte +0x40; threads of BroLvl_mons1_DeleteOnTrigger; in an SEH frame, its script strings released
void BroLvl_mons1_FriendlyChainTriggers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006FA900 push 0xFFFFFFFF
    Push(c, 0x361E5Bu);  // 006FA902 push 0x361E5B
    c.eax = R32(c.fs_base);  // 006FA907 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006FA90D push eax
    W32(c.fs_base, c.esp);  // 006FA90E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 006FA915 sub esp, 0x18
    Push(c, c.ebx);  // 006FA918 push ebx
    Push(c, c.ebp);  // 006FA919 push ebp
    Push(c, c.esi);  // 006FA91A push esi
    Push(c, c.edi);  // 006FA91B push edi
    c.edi = 0u;  // 006FA91C xor edi, edi
    W32(c.esp + 0x1Cu, c.edi);  // 006FA91E mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 006FA922 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 006FA926 mov [esp+0x24], edi
    Push(c, 0x839E3Cu);  // 006FA92A push 0x839E3C
    c.ecx = c.esp + 0x18u;  // 006FA92F lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.edi);  // 006FA933 mov [esp+0x34], edi
    CallAt(c, 0x0011EB50, 0x006FA93C);  // 006FA937 call 0x0011EB50
    Push(c, c.edi);  // 006FA93C push edi
    c.ecx = c.esp + 0x20u;  // 006FA93D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006FA941 push ecx
    c.eax = 0xA106E9BDu;  // 006FA942 mov eax, 0xA106E9BD
    Push(c, c.eax);  // 006FA947 push eax
    c.edx = c.esp + 0x20u;  // 006FA948 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006FA94C push edx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 006FA94D mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011F5D0, 0x006FA957);  // 006FA952 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006FA957 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006FA95A lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 006FA95E mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x006FA968);  // 006FA963 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 006FA968 mov ecx, [esp+0x24]
    c.eax = 0u;  // 006FA96C xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 006FA970 setnle al
    if (c.eax == c.edi) goto loc_006FAA79;  // 006FA975 jz 0x006FAA79
    c.esi = 0x1u;  // 006FA97B mov esi, 0x01
loc_006FA980:
    c.ebp = c.esi - 0x1u;  // 006FA980 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006FA985 jnb 0x006FA98F
        c.eax = R32(c.esp + 0x1Cu);  // 006FA987 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 006FA98B add eax, edi
        goto loc_006FA9A4;  // 006FA98D jmp 0x006FA9A4
    }
    c.ecx = c.esi + 0x3u;  // 006FA98F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006FA992 push ecx
    Push(c, c.esi);  // 006FA993 push esi
    c.ecx = c.esp + 0x24u;  // 006FA994 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006FA99D);  // 006FA998 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 006FA99D mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 006FA9A1 lea eax, [edi+edx*1]
loc_006FA9A4:
    c.eax = R32(c.eax);  // 006FA9A4 mov eax, [eax]
    Push(c, c.ecx);  // 006FA9A6 push ecx
    c.ecx = c.esp;  // 006FA9A7 mov ecx, esp
    W32(c.ecx, c.eax);  // 006FA9A9 mov [ecx], eax
    c.ecx = c.esp + 0x17u;  // 006FA9AB lea ecx, [esp+0x17]
    W32(c.esp + 0x1Cu, c.esp);  // 006FA9AF mov [esp+0x1C], esp
    Push(c, c.ecx);  // 006FA9B3 push ecx
    CallAt(c, 0x0018F8D0, 0x006FA9B9);  // 006FA9B4 call 0x0018F8D0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006FA9B9 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 006FA9BB add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_006FAA02;  // 006FA9C0 jnz 0x006FAA02
    if (c.ebp < R32(c.esp + 0x24u)) {  // 006FA9C6 jnb 0x006FA9D1
        c.edx = R32(c.esp + 0x1Cu);  // 006FA9C8 mov edx, [esp+0x1C]
        c.ecx = c.edi + c.edx * 1;  // 006FA9CC lea ecx, [edi+edx*1]
        goto loc_006FA9E5;  // 006FA9CF jmp 0x006FA9E5
    }
    c.eax = c.esi + 0x3u;  // 006FA9D1 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006FA9D4 push eax
    Push(c, c.esi);  // 006FA9D5 push esi
    c.ecx = c.esp + 0x24u;  // 006FA9D6 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006FA9DF);  // 006FA9DA call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 006FA9DF mov ecx, [esp+0x1C]
    c.ecx = c.ecx + c.edi;  // 006FA9E3 add ecx, edi
loc_006FA9E5:
    c.edx = c.esp + 0x14u;  // 006FA9E5 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006FA9E9 push edx
    CallAt(c, 0x0011A0D0, 0x006FA9EF);  // 006FA9EA call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x14u;  // 006FA9F2 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006FA9F6 setnz bl
    CallAt(c, 0x0011D640, 0x006FA9FE);  // 006FA9F9 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006FAA5D;  // 006FAA00 jz 0x006FAA5D
loc_006FAA02:
    if (c.ebp < R32(c.esp + 0x24u)) {  // 006FAA06 jnb 0x006FAA10
        c.eax = R32(c.esp + 0x1Cu);  // 006FAA08 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 006FAA0C add eax, edi
        goto loc_006FAA25;  // 006FAA0E jmp 0x006FAA25
    }
    c.ecx = c.esi + 0x3u;  // 006FAA10 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006FAA13 push ecx
    Push(c, c.esi);  // 006FAA14 push esi
    c.ecx = c.esp + 0x24u;  // 006FAA15 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006FAA1E);  // 006FAA19 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 006FAA1E mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 006FAA22 lea eax, [edi+edx*1]
loc_006FAA25:
    c.ebp = R32(c.eax);  // 006FAA25 mov ebp, [eax]
    Push(c, 0xCu);  // 006FAA27 push 0x0C
    CallAt(c, R32(0x922928u), 0x006FAA2F);  // 006FAA29 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006FAA2F add esp, 0x04
    if (c.eax != 0) {  // 006FAA34 jz 0x006FAA48
        W32(c.eax, 0x7F5BA0u);  // 006FAA36 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6FA720u);  // 006FAA3C mov dword ptr [eax+0x04], 0x6FA720
        W32(c.eax + 0x8u, c.ebp);  // 006FAA43 mov [eax+0x08], ebp
        goto loc_006FAA4A;  // 006FAA46 jmp 0x006FAA4A
    }
    c.eax = 0u;  // 006FAA48 xor eax, eax
loc_006FAA4A:
    Push(c, 0x0u);  // 006FAA4A push 0x00
    Push(c, c.eax);  // 006FAA4C push eax
    Push(c, c.ebp);  // 006FAA4D push ebp
    Push(c, 0x0u);  // 006FAA4E push 0x00
    Push(c, 0x0u);  // 006FAA50 push 0x00
    Push(c, 0x0u);  // 006FAA52 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006FAA5A);  // 006FAA54 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006FAA5A add esp, 0x18
loc_006FAA5D:
    c.ecx = R32(c.esp + 0x24u);  // 006FAA5D mov ecx, [esp+0x24]
    c.esi = c.esi + 1u;  // 006FAA61 inc esi
    c.edx = 0u;  // 006FAA62 xor edx, edx
    c.eax = c.esi - 0x1u;  // 006FAA64 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006FAA67 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 006FAA6C setl dl
    c.eax = c.edx;  // 006FAA6F mov eax, edx
    if (c.eax != 0) goto loc_006FA980;  // 006FAA73 jnz 0x006FA980
loc_006FAA79:
    c.eax = R32(c.esp + 0x1Cu);  // 006FAA79 mov eax, [esp+0x1C]
    ua = c.eax;
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 006FAA7F mov dword ptr [esp+0x30], 0xFFFFFFFF
    if (ua != 0) {  // 006FAA87 jz 0x006FAA92
        Push(c, c.eax);  // 006FAA89 push eax
        CallAt(c, 0x002F5E10, 0x006FAA8F);  // 006FAA8A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006FAA8F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 006FAA92 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 006FAA96 pop edi
    c.esi = Pop(c);  // 006FAA97 pop esi
    c.ebp = Pop(c);  // 006FAA98 pop ebp
    W32(c.fs_base, c.ecx);  // 006FAA99 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006FAAA0 pop ebx
    c.esp = c.esp + 0x24u;  // 006FAAA1 add esp, 0x24
    return Ret(c);  // 006FAAA4 ret
}

// BroLvl_mons1_StartFriendlyChainThread (006FAAB0): calls 0x6D72A0, Scr_StartThreadFunctor1
void BroLvl_mons1_StartFriendlyChainThread(X86Context& c) {
    CallAt(c, 0x006D72A0, 0x006FAAB5);  // 006FAAB0 call 0x006D72A0
    c.eax = R32(0x921FDCu);  // 006FAAB5 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006FAABC jz 0x006FAAC3
        c.eax = c.eax + 0x4u;  // 006FAABE add eax, 0x04
        goto loc_006FAAC5;  // 006FAAC1 jmp 0x006FAAC5
    }
    c.eax = 0u;  // 006FAAC3 xor eax, eax
loc_006FAAC5:
    c.eax = R32(c.eax);  // 006FAAC5 mov eax, [eax]
    Push(c, c.ecx);  // 006FAAC7 push ecx
    c.ecx = c.esp;  // 006FAAC8 mov ecx, esp
    Push(c, 0x6FA900u);  // 006FAACA push 0x6FA900
    Push(c, 0x0u);  // 006FAACF push 0x00
    Push(c, 0x0u);  // 006FAAD1 push 0x00
    Push(c, 0x0u);  // 006FAAD3 push 0x00
    Push(c, 0x0u);  // 006FAAD5 push 0x00
    W32(c.ecx, c.eax);  // 006FAAD7 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x006FAADE);  // 006FAAD9 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006FAADE add esp, 0x18
    return Ret(c);  // 006FAAE1 ret
}

// BroLvl_mons1_RegisterDroneIntroAnims (006FAAF0): calls StringMap_Index_PROLOGUE_461120 ("mons1_drone_intro")
void BroLvl_mons1_RegisterDroneIntroAnims(X86Context& c) {
    Push(c, c.ecx);  // 006FAAF0 push ecx
    c.ecx = R32(0x921FDCu);  // 006FAAF1 mov ecx, [0x00921FDC]
    Push(c, 0x81BB98u);  // 006FAAF7 push 0x81BB98
    c.eax = c.esp + 0x4u;  // 006FAAFC lea eax, [esp+0x04]
    Push(c, c.eax);  // 006FAB00 push eax
    c.ecx = c.ecx + 0x238u;  // 006FAB01 add ecx, 0x238
    W32(c.esp + 0x8u, 0xF938F246u);  // 006FAB07 mov dword ptr [esp+0x08], 0xF938F246
    CallAt(c, 0x00461120, 0x006FAB14);  // 006FAB0F call 0x00461120
    c.ecx = c.eax;  // 006FAB14 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006FAB1B);  // 006FAB16 call 0x0011DD20
    c.ecx = Pop(c);  // 006FAB1B pop ecx
    return Ret(c);  // 006FAB1C ret
}

// BroLvl_mons1_DeleteLoopTail (006FD43D): calls DynArray_Resize, the script interface's GScr_Delete, Scr_Free (2 times); in an SEH frame, its script strings released
void BroLvl_mons1_DeleteLoopTail(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 006FD43D lea ecx, [ecx]
loc_006FD440:
    if (c.esi < c.edi) {  // 006FD442 jnb 0x006FD44D
        c.eax = R32(c.esp + 0x30u);  // 006FD444 mov eax, [esp+0x30]
        c.eax = c.eax + c.esi * 4;  // 006FD448 lea eax, [eax+esi*4]
        goto loc_006FD469;  // 006FD44B jmp 0x006FD469
    }
    c.eax = c.esi + 0x1u;  // 006FD44D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006FD450 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006FD453 push ecx
    Push(c, c.eax);  // 006FD454 push eax
    c.ecx = c.esp + 0x38u;  // 006FD455 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x006FD45E);  // 006FD459 call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 006FD45E mov edx, [esp+0x30]
    c.edi = R32(c.esp + 0x38u);  // 006FD462 mov edi, [esp+0x38]
    c.eax = c.edx + c.esi * 4;  // 006FD466 lea eax, [edx+esi*4]
loc_006FD469:
    c.eax = R32(c.eax);  // 006FD469 mov eax, [eax]
    Push(c, c.eax);  // 006FD46B push eax
    CallAt(c, R32(0x922540u), 0x006FD472);  // 006FD46C call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006FD472 add esp, 0x04
    c.esi = c.esi + 1u;  // 006FD475 inc esi
    c.eax = 0u;  // 006FD476 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 006FD47A setl al
    if (c.eax != 0) goto loc_006FD440;  // 006FD47F jnz 0x006FD440
    c.eax = R32(c.esp + 0x30u);  // 006FD481 mov eax, [esp+0x30]
    ua = c.eax;
    W8(c.esp + 0xA0u, uint8_t(0x0u));  // 006FD487 mov byte ptr [esp+0xA0], 0x00
    if (ua != 0) {  // 006FD48F jz 0x006FD49A
        Push(c, c.eax);  // 006FD491 push eax
        CallAt(c, 0x002F5E10, 0x006FD497);  // 006FD492 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006FD497 add esp, 0x04
    }
    ua = c.ebp;
    W32(c.esp + 0xA0u, 0xFFFFFFFFu);  // 006FD49C mov dword ptr [esp+0xA0], 0xFFFFFFFF
    if (ua == 0) goto loc_006FD4CA;  // 006FD4A7 jz 0x006FD4CA
    c.edi = c.ebp + c.ebx * 4;  // 006FD4A9 lea edi, [ebp+ebx*4]
    ua = c.ebp; ub = c.edi;
    c.esi = c.ebp;  // 006FD4AF mov esi, ebp
    if (ua == ub) goto loc_006FD4C1;  // 006FD4B1 jz 0x006FD4C1
loc_006FD4B3:
    c.ecx = c.esi;  // 006FD4B3 mov ecx, esi
    CallAt(c, 0x0011D640, 0x006FD4BA);  // 006FD4B5 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 006FD4BA add esi, 0x04
    if (c.esi != c.edi) goto loc_006FD4B3;  // 006FD4BF jnz 0x006FD4B3
loc_006FD4C1:
    Push(c, c.ebp);  // 006FD4C1 push ebp
    CallAt(c, 0x002F5E10, 0x006FD4C7);  // 006FD4C2 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 006FD4C7 add esp, 0x04
loc_006FD4CA:
    c.ecx = R32(c.esp + 0x98u);  // 006FD4CA mov ecx, [esp+0x98]
    c.edi = Pop(c);  // 006FD4D1 pop edi
    c.esi = Pop(c);  // 006FD4D2 pop esi
    c.ebp = Pop(c);  // 006FD4D3 pop ebp
    W32(c.fs_base, c.ecx);  // 006FD4D4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006FD4DB pop ebx
    c.esp = c.esp + 0x94u;  // 006FD4DC add esp, 0x94
    return Ret(c);  // 006FD4E2 ret
}

// BroLvl_mons1_HashMapFindOrInsert (006FFFD0): calls HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2
void BroLvl_mons1_HashMapFindOrInsert(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 006FFFD0 sub esp, 0x10
    Push(c, c.ebx);  // 006FFFD3 push ebx
    Push(c, c.esi);  // 006FFFD4 push esi
    c.esi = R32(0x921FDCu);  // 006FFFD5 mov esi, [0x00921FDC]
    Push(c, c.edi);  // 006FFFDB push edi
    c.eax = c.esp + 0xCu;  // 006FFFDC lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006FFFE0 push eax
    c.ecx = c.esp + 0x18u;  // 006FFFE1 lea ecx, [esp+0x18]
    c.esi = c.esi + 0x8E0u;  // 006FFFE5 add esi, 0x8E0
    Push(c, c.ecx);  // 006FFFEB push ecx
    c.edi = 0x9F8C6B71u;  // 006FFFEC mov edi, 0x9F8C6B71
    c.ecx = c.esi;  // 006FFFF1 mov ecx, esi
    W32(c.esp + 0x14u, c.edi);  // 006FFFF3 mov [esp+0x14], edi
    CallAt(c, 0x0045E6D0, 0x006FFFFC);  // 006FFFF7 call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 006FFFFC mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00700003 jnz 0x00700026
        c.edx = R32(0x922EC0u);  // 00700005 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x14u;  // 0070000B lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070000F push eax
        c.ecx = c.esp + 0x10u;  // 00700010 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00700014 push ecx
        c.ecx = c.esi;  // 00700015 mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 00700017 mov [esp+0x1C], edi
        W32(c.esp + 0x20u, c.edx);  // 0070001B mov [esp+0x20], edx
        CallAt(c, 0x004608A0, 0x00700024);  // 0070001F call 0x004608A0
        c.eax = R32(c.eax);  // 00700024 mov eax, [eax]
    }
    c.edi = 0u;  // 00700026 xor edi, edi
    W32(c.eax + 0xCu, c.edi);  // 00700028 mov [eax+0x0C], edi
    c.esi = R32(0x921FDCu);  // 0070002B mov esi, [0x00921FDC]
    c.edx = c.esp + 0x14u;  // 00700031 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00700035 push edx
    c.eax = c.esp + 0x10u;  // 00700036 lea eax, [esp+0x10]
    c.esi = c.esi + 0x8E0u;  // 0070003A add esi, 0x8E0
    c.ebx = 0x5F8C6B71u;  // 00700040 mov ebx, 0x5F8C6B71
    Push(c, c.eax);  // 00700045 push eax
    c.ecx = c.esi;  // 00700046 mov ecx, esi
    W32(c.esp + 0x1Cu, c.ebx);  // 00700048 mov [esp+0x1C], ebx
    CallAt(c, 0x0045E6D0, 0x00700051);  // 0070004C call 0x0045E6D0
    c.eax = R32(c.esp + 0xCu);  // 00700051 mov eax, [esp+0x0C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00700058 jnz 0x0070007B
        c.ecx = R32(0x922EC0u);  // 0070005A mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x14u;  // 00700060 lea edx, [esp+0x14]
        Push(c, c.edx);  // 00700064 push edx
        c.eax = c.esp + 0x10u;  // 00700065 lea eax, [esp+0x10]
        W32(c.esp + 0x1Cu, c.ecx);  // 00700069 mov [esp+0x1C], ecx
        Push(c, c.eax);  // 0070006D push eax
        c.ecx = c.esi;  // 0070006E mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 00700070 mov [esp+0x1C], ebx
        CallAt(c, 0x004608A0, 0x00700079);  // 00700074 call 0x004608A0
        c.eax = R32(c.eax);  // 00700079 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.edi);  // 0070007B mov [eax+0x0C], edi
    c.esi = R32(0x921FDCu);  // 0070007E mov esi, [0x00921FDC]
    c.ecx = c.esp + 0x14u;  // 00700084 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00700088 push ecx
    c.edx = c.esp + 0x10u;  // 00700089 lea edx, [esp+0x10]
    c.esi = c.esi + 0x8E0u;  // 0070008D add esi, 0x8E0
    c.ebx = 0x1F8C6B71u;  // 00700093 mov ebx, 0x1F8C6B71
    Push(c, c.edx);  // 00700098 push edx
    c.ecx = c.esi;  // 00700099 mov ecx, esi
    W32(c.esp + 0x1Cu, c.ebx);  // 0070009B mov [esp+0x1C], ebx
    CallAt(c, 0x0045E6D0, 0x007000A4);  // 0070009F call 0x0045E6D0
    c.eax = R32(c.esp + 0xCu);  // 007000A4 mov eax, [esp+0x0C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 007000AB jnz 0x007000CD
        c.eax = R32(0x922EC0u);  // 007000AD mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x14u;  // 007000B2 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 007000B6 push ecx
        c.edx = c.esp + 0x10u;  // 007000B7 lea edx, [esp+0x10]
        Push(c, c.edx);  // 007000BB push edx
        c.ecx = c.esi;  // 007000BC mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 007000BE mov [esp+0x1C], ebx
        W32(c.esp + 0x20u, c.eax);  // 007000C2 mov [esp+0x20], eax
        CallAt(c, 0x004608A0, 0x007000CB);  // 007000C6 call 0x004608A0
        c.eax = R32(c.eax);  // 007000CB mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.edi);  // 007000CD mov [eax+0x0C], edi
    c.esi = R32(0x921FDCu);  // 007000D0 mov esi, [0x00921FDC]
    c.eax = c.esp + 0x14u;  // 007000D6 lea eax, [esp+0x14]
    Push(c, c.eax);  // 007000DA push eax
    c.ecx = c.esp + 0x10u;  // 007000DB lea ecx, [esp+0x10]
    c.esi = c.esi + 0x8E0u;  // 007000DF add esi, 0x8E0
    Push(c, c.ecx);  // 007000E5 push ecx
    c.ebx = 0x1A3FB5E9u;  // 007000E6 mov ebx, 0x1A3FB5E9
    c.ecx = c.esi;  // 007000EB mov ecx, esi
    W32(c.esp + 0x1Cu, c.ebx);  // 007000ED mov [esp+0x1C], ebx
    CallAt(c, 0x0045E6D0, 0x007000F6);  // 007000F1 call 0x0045E6D0
    c.eax = R32(c.esp + 0xCu);  // 007000F6 mov eax, [esp+0x0C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 007000FD jnz 0x00700120
        c.edx = R32(0x922EC0u);  // 007000FF mov edx, [0x00922EC0]
        c.eax = c.esp + 0x14u;  // 00700105 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00700109 push eax
        c.ecx = c.esp + 0x10u;  // 0070010A lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0070010E push ecx
        c.ecx = c.esi;  // 0070010F mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 00700111 mov [esp+0x1C], ebx
        W32(c.esp + 0x20u, c.edx);  // 00700115 mov [esp+0x20], edx
        CallAt(c, 0x004608A0, 0x0070011E);  // 00700119 call 0x004608A0
        c.eax = R32(c.eax);  // 0070011E mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.edi);  // 00700120 mov [eax+0x0C], edi
    c.esi = R32(0x921FDCu);  // 00700123 mov esi, [0x00921FDC]
    c.edx = c.esp + 0x14u;  // 00700129 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0070012D push edx
    c.eax = c.esp + 0x10u;  // 0070012E lea eax, [esp+0x10]
    c.esi = c.esi + 0x8E0u;  // 00700132 add esi, 0x8E0
    c.ebx = 0x5A3FB5E9u;  // 00700138 mov ebx, 0x5A3FB5E9
    Push(c, c.eax);  // 0070013D push eax
    c.ecx = c.esi;  // 0070013E mov ecx, esi
    W32(c.esp + 0x1Cu, c.ebx);  // 00700140 mov [esp+0x1C], ebx
    CallAt(c, 0x0045E6D0, 0x00700149);  // 00700144 call 0x0045E6D0
    c.eax = R32(c.esp + 0xCu);  // 00700149 mov eax, [esp+0x0C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00700150 jnz 0x00700173
        c.ecx = R32(0x922EC0u);  // 00700152 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x14u;  // 00700158 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0070015C push edx
        c.eax = c.esp + 0x10u;  // 0070015D lea eax, [esp+0x10]
        W32(c.esp + 0x1Cu, c.ecx);  // 00700161 mov [esp+0x1C], ecx
        Push(c, c.eax);  // 00700165 push eax
        c.ecx = c.esi;  // 00700166 mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 00700168 mov [esp+0x1C], ebx
        CallAt(c, 0x004608A0, 0x00700171);  // 0070016C call 0x004608A0
        c.eax = R32(c.eax);  // 00700171 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.edi);  // 00700173 mov [eax+0x0C], edi
    c.esi = R32(0x921FDCu);  // 00700176 mov esi, [0x00921FDC]
    c.ecx = c.esp + 0x14u;  // 0070017C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00700180 push ecx
    c.edx = c.esp + 0x10u;  // 00700181 lea edx, [esp+0x10]
    c.esi = c.esi + 0x8E0u;  // 00700185 add esi, 0x8E0
    c.ebx = 0x9A3FB5E8u;  // 0070018B mov ebx, 0x9A3FB5E8
    Push(c, c.edx);  // 00700190 push edx
    c.ecx = c.esi;  // 00700191 mov ecx, esi
    W32(c.esp + 0x1Cu, c.ebx);  // 00700193 mov [esp+0x1C], ebx
    CallAt(c, 0x0045E6D0, 0x0070019C);  // 00700197 call 0x0045E6D0
    c.eax = R32(c.esp + 0xCu);  // 0070019C mov eax, [esp+0x0C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 007001A3 jnz 0x007001C5
        c.eax = R32(0x922EC0u);  // 007001A5 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x14u;  // 007001AA lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 007001AE push ecx
        c.edx = c.esp + 0x10u;  // 007001AF lea edx, [esp+0x10]
        Push(c, c.edx);  // 007001B3 push edx
        c.ecx = c.esi;  // 007001B4 mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 007001B6 mov [esp+0x1C], ebx
        W32(c.esp + 0x20u, c.eax);  // 007001BA mov [esp+0x20], eax
        CallAt(c, 0x004608A0, 0x007001C3);  // 007001BE call 0x004608A0
        c.eax = R32(c.eax);  // 007001C3 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.edi);  // 007001C5 mov [eax+0x0C], edi
    c.edi = Pop(c);  // 007001C8 pop edi
    c.esi = Pop(c);  // 007001C9 pop esi
    c.ebx = Pop(c);  // 007001CA pop ebx
    c.esp = c.esp + 0x10u;  // 007001CB add esp, 0x10
    return Ret(c);  // 007001CE ret
}

// BroLvl_mons1_HashTargetnameState (007001D0): calls ScrCall_ScrEnt_GetTargetname, Scr_HashScriptString ("_state"), HashMap_Index_PROLOGUE_14 (2 times), the script interface's GScr_Delete; sets the level object's bytes +0x20, +0x20; in an SEH frame, its script strings released
void BroLvl_mons1_HashTargetnameState(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 007001D0 push 0xFFFFFFFF
    Push(c, 0x3623F6u);  // 007001D2 push 0x3623F6
    c.eax = R32(c.fs_base);  // 007001D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007001DD push eax
    W32(c.fs_base, c.esp);  // 007001DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 007001E5 sub esp, 0x18
    c.eax = c.esp;  // 007001E8 lea eax, [esp]
    Push(c, c.eax);  // 007001EB push eax
    c.ecx = c.esp + 0x2Cu;  // 007001EC lea ecx, [esp+0x2C]
    CallAt(c, 0x00119EF0, 0x007001F5);  // 007001F0 call 0x00119EF0
    Push(c, 0x81BEF8u);  // 007001F5 push 0x81BEF8
    c.ecx = c.esp + 0x8u;  // 007001FA lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, 0x0u);  // 007001FE mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x0070020B);  // 00700206 call 0x0011EB50
    c.eax = R32(c.esp);  // 0070020B mov eax, [esp]
    ua = c.eax;
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00700210 mov byte ptr [esp+0x20], 0x01
    c.ecx = c.esp + 0x4u;  // 00700215 lea ecx, [esp+0x04]
    if (ua == 0) goto loc_007002CA;  // 00700219 jz 0x007002CA
    Push(c, c.ecx);  // 0070021F push ecx
    c.edx = c.esp + 0x4u;  // 00700220 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00700224 push edx
    c.eax = c.esp + 0x14u;  // 00700225 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00700229 push eax
    CallAt(c, 0x0011E340, 0x0070022F);  // 0070022A call 0x0011E340
    c.ecx = c.esp + 0x10u;  // 0070022F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00700233 push ecx
    c.edx = c.esp + 0x10u;  // 00700234 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00700238 push edx
    c.eax = c.esp + 0x24u;  // 00700239 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0070023D push eax
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 0070023E mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011E340, 0x00700248);  // 00700243 call 0x0011E340
    Push(c, c.eax);  // 00700248 push eax
    c.ecx = c.esp + 0x30u;  // 00700249 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0070024D push ecx
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 0070024E mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011D8B0, 0x00700258);  // 00700253 call 0x0011D8B0
    c.edx = R32(c.eax);  // 00700258 mov edx, [eax]
    c.esp = c.esp + 0x20u;  // 0070025A add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 0070025D lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.edx);  // 00700261 mov [esp+0x08], edx
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 00700265 mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D640, 0x0070026F);  // 0070026A call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 0070026F mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x8u;  // 00700275 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00700279 push eax
    c.ecx = c.ecx + 0x8E0u;  // 0070027A add ecx, 0x8E0
    CallAt(c, 0x00460F80, 0x00700285);  // 00700280 call 0x00460F80
    c.eax = R32(c.eax);  // 00700285 mov eax, [eax]
    if (c.eax == R32(0x922EC0u)) goto loc_007002B8;  // 0070028D jz 0x007002B8
    c.ecx = c.esp + 0x8u;  // 0070028F lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00700293 push ecx
    c.ecx = R32(0x921FDCu);  // 00700294 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x8E0u;  // 0070029A add ecx, 0x8E0
    CallAt(c, 0x00460F80, 0x007002A5);  // 007002A0 call 0x00460F80
    if (R32(c.eax) == 0x0u) goto loc_007002B8;  // 007002A8 jz 0x007002B8
    c.edx = R32(c.esp + 0x28u);  // 007002AA mov edx, [esp+0x28]
    Push(c, c.edx);  // 007002AE push edx
    CallAt(c, R32(0x922540u), 0x007002B5);  // 007002AF call [0x00922540]
    c.esp = c.esp + 0x4u;  // 007002B5 add esp, 0x04
loc_007002B8:
    c.ecx = c.esp + 0xCu;  // 007002B8 lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 007002BC mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D640, 0x007002C6);  // 007002C1 call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 007002C6 lea ecx, [esp+0x04]
loc_007002CA:
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 007002CA mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x007002D4);  // 007002CF call 0x0011D640
    c.ecx = c.esp;  // 007002D4 lea ecx, [esp]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 007002D7 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007002E4);  // 007002DF call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 007002E4 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 007002E8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x24u;  // 007002EF add esp, 0x24
    return Ret(c);  // 007002F2 ret
}

// BroLvl_mons1_HashTargetnameStateB (00700300): calls ScrCall_ScrEnt_GetTargetname, Scr_HashScriptString ("_state"), HashMap_Index_PROLOGUE_14 (2 times); sets the level object's bytes +0x20, +0x20; in an SEH frame, its script strings released
void BroLvl_mons1_HashTargetnameStateB(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00700300 push 0xFFFFFFFF
    Push(c, 0x362420u);  // 00700302 push 0x362420
    c.eax = R32(c.fs_base);  // 00700307 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0070030D push eax
    W32(c.fs_base, c.esp);  // 0070030E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00700315 sub esp, 0x18
    c.eax = c.esp;  // 00700318 lea eax, [esp]
    Push(c, c.eax);  // 0070031B push eax
    c.ecx = c.esp + 0x2Cu;  // 0070031C lea ecx, [esp+0x2C]
    CallAt(c, 0x00119EF0, 0x00700325);  // 00700320 call 0x00119EF0
    Push(c, 0x81BEF8u);  // 00700325 push 0x81BEF8
    c.ecx = c.esp + 0x8u;  // 0070032A lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, 0x0u);  // 0070032E mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x0070033B);  // 00700336 call 0x0011EB50
    c.eax = R32(c.esp);  // 0070033B mov eax, [esp]
    ua = c.eax;
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00700340 mov byte ptr [esp+0x20], 0x01
    c.ecx = c.esp + 0x4u;  // 00700345 lea ecx, [esp+0x04]
    if (ua != 0) {  // 00700349 jz 0x007003ED
        Push(c, c.ecx);  // 0070034F push ecx
        c.edx = c.esp + 0x4u;  // 00700350 lea edx, [esp+0x04]
        Push(c, c.edx);  // 00700354 push edx
        c.eax = c.esp + 0x14u;  // 00700355 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00700359 push eax
        CallAt(c, 0x0011E340, 0x0070035F);  // 0070035A call 0x0011E340
        c.ecx = c.esp + 0x10u;  // 0070035F lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00700363 push ecx
        c.edx = c.esp + 0x10u;  // 00700364 lea edx, [esp+0x10]
        Push(c, c.edx);  // 00700368 push edx
        c.eax = c.esp + 0x24u;  // 00700369 lea eax, [esp+0x24]
        Push(c, c.eax);  // 0070036D push eax
        W8(c.esp + 0x38u, uint8_t(0x2u));  // 0070036E mov byte ptr [esp+0x38], 0x02
        CallAt(c, 0x0011E340, 0x00700378);  // 00700373 call 0x0011E340
        Push(c, c.eax);  // 00700378 push eax
        c.ecx = c.esp + 0x30u;  // 00700379 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0070037D push ecx
        W8(c.esp + 0x40u, uint8_t(0x3u));  // 0070037E mov byte ptr [esp+0x40], 0x03
        CallAt(c, 0x0011D8B0, 0x00700388);  // 00700383 call 0x0011D8B0
        c.edx = R32(c.eax);  // 00700388 mov edx, [eax]
        c.esp = c.esp + 0x20u;  // 0070038A add esp, 0x20
        c.ecx = c.esp + 0x10u;  // 0070038D lea ecx, [esp+0x10]
        W32(c.esp + 0x8u, c.edx);  // 00700391 mov [esp+0x08], edx
        W8(c.esp + 0x20u, uint8_t(0x2u));  // 00700395 mov byte ptr [esp+0x20], 0x02
        CallAt(c, 0x0011D640, 0x0070039F);  // 0070039A call 0x0011D640
        c.ecx = R32(0x921FDCu);  // 0070039F mov ecx, [0x00921FDC]
        c.eax = c.esp + 0x8u;  // 007003A5 lea eax, [esp+0x08]
        Push(c, c.eax);  // 007003A9 push eax
        c.ecx = c.ecx + 0x8E0u;  // 007003AA add ecx, 0x8E0
        CallAt(c, 0x00460F80, 0x007003B5);  // 007003B0 call 0x00460F80
        c.eax = R32(c.eax);  // 007003B5 mov eax, [eax]
        if (c.eax != R32(0x922EC0u)) {  // 007003BD jz 0x007003DB
            c.ecx = c.esp + 0x8u;  // 007003BF lea ecx, [esp+0x08]
            Push(c, c.ecx);  // 007003C3 push ecx
            c.ecx = R32(0x921FDCu);  // 007003C4 mov ecx, [0x00921FDC]
            c.ecx = c.ecx + 0x8E0u;  // 007003CA add ecx, 0x8E0
            CallAt(c, 0x00460F80, 0x007003D5);  // 007003D0 call 0x00460F80
            W32(c.eax, 0x1u);  // 007003D5 mov dword ptr [eax], 0x01
        }
        c.ecx = c.esp + 0xCu;  // 007003DB lea ecx, [esp+0x0C]
        W8(c.esp + 0x20u, uint8_t(0x1u));  // 007003DF mov byte ptr [esp+0x20], 0x01
        CallAt(c, 0x0011D640, 0x007003E9);  // 007003E4 call 0x0011D640
        c.ecx = c.esp + 0x4u;  // 007003E9 lea ecx, [esp+0x04]
    }
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 007003ED mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x007003F7);  // 007003F2 call 0x0011D640
    c.ecx = c.esp;  // 007003F7 lea ecx, [esp]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 007003FA mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00700407);  // 00700402 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00700407 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 0070040B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x24u;  // 00700412 add esp, 0x24
    return Ret(c);  // 00700415 ret
}

// BroLvl_mons1_KeyTableGetOrAdd4FCDC42E (007029E0): calls ScrIface_Jump9E8, KeyTable_GetOrAdd4FCDC42E, ScrIface_Jump9E8, KeyTable_GetOrAdd4FCDC42E, ScrIface_Jump9E8, KeyTable_GetOrAdd4FCDC42E, ScrIface_Jump9E8, KeyTable_GetOrAdd4FCDC42E, ScrIface_Jump9E8, KeyTable_GetOrAdd4FCDC42E, ScrIface_Jump9E8, KeyTable_GetOrAdd4FCDC42E, ScrIface_Jump9E8, KeyTable_GetOrAdd4FCDC42E
void BroLvl_mons1_KeyTableGetOrAdd4FCDC42E(X86Context& c) {
    c.eax = R32(0x921FDCu);  // 007029E0 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x4u);  // 007029E5 mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 007029E8 push ecx
    CallAt(c, 0x0011DB20, 0x007029EE);  // 007029E9 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007029EE add esp, 0x04
    if (c.eax == 0) {  // 007029F3 jnz 0x007029FA
        c.eax = 0x922E94u;  // 007029F5 mov eax, 0x922E94
    }
    Push(c, 0x6E28ADC5u);  // 007029FA push 0x6E28ADC5
    c.ecx = c.eax + 0x14u;  // 007029FF lea ecx, [eax+0x14]
    CallAt(c, 0x0011D0D0, 0x00702A07);  // 00702A02 call 0x0011D0D0
    c.edx = R32(0x8CB7BCu);  // 00702A07 mov edx, [0x008CB7BC]
    W32(c.eax, c.edx);  // 00702A0D mov [eax], edx
    c.eax = R32(0x921FDCu);  // 00702A0F mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x4u);  // 00702A14 mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 00702A17 push ecx
    CallAt(c, 0x0011DB20, 0x00702A1D);  // 00702A18 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00702A1D add esp, 0x04
    if (c.eax == 0) {  // 00702A22 jnz 0x00702A29
        c.eax = 0x922E94u;  // 00702A24 mov eax, 0x922E94
    }
    Push(c, 0x6A3BC91u);  // 00702A29 push 0x6A3BC91
    c.ecx = c.eax + 0x14u;  // 00702A2E lea ecx, [eax+0x14]
    CallAt(c, 0x0011D0D0, 0x00702A36);  // 00702A31 call 0x0011D0D0
    c.edx = R32(0x8CB7D4u);  // 00702A36 mov edx, [0x008CB7D4]
    W32(c.eax, c.edx);  // 00702A3C mov [eax], edx
    c.eax = R32(0x921FDCu);  // 00702A3E mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x4u);  // 00702A43 mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 00702A46 push ecx
    CallAt(c, 0x0011DB20, 0x00702A4C);  // 00702A47 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00702A4C add esp, 0x04
    if (c.eax == 0) {  // 00702A51 jnz 0x00702A58
        c.eax = 0x922E94u;  // 00702A53 mov eax, 0x922E94
    }
    Push(c, 0x6A3BC92u);  // 00702A58 push 0x6A3BC92
    c.ecx = c.eax + 0x14u;  // 00702A5D lea ecx, [eax+0x14]
    CallAt(c, 0x0011D0D0, 0x00702A65);  // 00702A60 call 0x0011D0D0
    c.edx = R32(0x8CB7E0u);  // 00702A65 mov edx, [0x008CB7E0]
    W32(c.eax, c.edx);  // 00702A6B mov [eax], edx
    c.eax = R32(0x921FDCu);  // 00702A6D mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x4u);  // 00702A72 mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 00702A75 push ecx
    CallAt(c, 0x0011DB20, 0x00702A7B);  // 00702A76 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00702A7B add esp, 0x04
    if (c.eax == 0) {  // 00702A80 jnz 0x00702A87
        c.eax = 0x922E94u;  // 00702A82 mov eax, 0x922E94
    }
    Push(c, 0x6A3BC93u);  // 00702A87 push 0x6A3BC93
    c.ecx = c.eax + 0x14u;  // 00702A8C lea ecx, [eax+0x14]
    CallAt(c, 0x0011D0D0, 0x00702A94);  // 00702A8F call 0x0011D0D0
    c.edx = R32(0x8CB7ECu);  // 00702A94 mov edx, [0x008CB7EC]
    W32(c.eax, c.edx);  // 00702A9A mov [eax], edx
    c.eax = R32(0x921FDCu);  // 00702A9C mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x4u);  // 00702AA1 mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 00702AA4 push ecx
    CallAt(c, 0x0011DB20, 0x00702AAA);  // 00702AA5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00702AAA add esp, 0x04
    if (c.eax == 0) {  // 00702AAF jnz 0x00702AB6
        c.eax = 0x922E94u;  // 00702AB1 mov eax, 0x922E94
    }
    Push(c, 0xD4E0AAF2u);  // 00702AB6 push 0xD4E0AAF2
    c.ecx = c.eax + 0x14u;  // 00702ABB lea ecx, [eax+0x14]
    CallAt(c, 0x0011D0D0, 0x00702AC3);  // 00702ABE call 0x0011D0D0
    c.edx = R32(0x8CB780u);  // 00702AC3 mov edx, [0x008CB780]
    W32(c.eax, c.edx);  // 00702AC9 mov [eax], edx
    c.eax = R32(0x921FDCu);  // 00702ACB mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x4u);  // 00702AD0 mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 00702AD3 push ecx
    CallAt(c, 0x0011DB20, 0x00702AD9);  // 00702AD4 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00702AD9 add esp, 0x04
    if (c.eax == 0) {  // 00702ADE jnz 0x00702AE5
        c.eax = 0x922E94u;  // 00702AE0 mov eax, 0x922E94
    }
    Push(c, 0xD4E0AAF1u);  // 00702AE5 push 0xD4E0AAF1
    c.ecx = c.eax + 0x14u;  // 00702AEA lea ecx, [eax+0x14]
    CallAt(c, 0x0011D0D0, 0x00702AF2);  // 00702AED call 0x0011D0D0
    c.edx = R32(0x8CB798u);  // 00702AF2 mov edx, [0x008CB798]
    W32(c.eax, c.edx);  // 00702AF8 mov [eax], edx
    c.eax = R32(0x921FDCu);  // 00702AFA mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x4u);  // 00702AFF mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 00702B02 push ecx
    CallAt(c, 0x0011DB20, 0x00702B08);  // 00702B03 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00702B08 add esp, 0x04
    if (c.eax == 0) {  // 00702B0D jnz 0x00702B14
        c.eax = 0x922E94u;  // 00702B0F mov eax, 0x922E94
    }
    Push(c, 0xD4E0AAF0u);  // 00702B14 push 0xD4E0AAF0
    c.ecx = c.eax + 0x14u;  // 00702B19 lea ecx, [eax+0x14]
    CallAt(c, 0x0011D0D0, 0x00702B21);  // 00702B1C call 0x0011D0D0
    c.edx = R32(0x8CB78Cu);  // 00702B21 mov edx, [0x008CB78C]
    W32(c.eax, c.edx);  // 00702B27 mov [eax], edx
    return Ret(c);  // 00702B29 ret
}

// BroLvl_mons1_DebugDronesCvar (00705FF0): calls ScrCall_GScr_GetCvar ("debug_drones"), the script interface's GScr_SetCvar ("debug_drones"), 0x7029E0; in an SEH frame, its script strings released
void BroLvl_mons1_DebugDronesCvar(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00705FF0 push 0xFFFFFFFF
    Push(c, 0x362736u);  // 00705FF2 push 0x362736
    c.eax = R32(c.fs_base);  // 00705FF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00705FFD push eax
    W32(c.fs_base, c.esp);  // 00705FFE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00706005 push ecx
    Push(c, c.ebx);  // 00706006 push ebx
    c.eax = c.esp + 0x4u;  // 00706007 lea eax, [esp+0x04]
    Push(c, 0x81C30Cu);  // 0070600B push 0x81C30C
    Push(c, c.eax);  // 00706010 push eax
    CallAt(c, 0x0011A6B0, 0x00706016);  // 00706011 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 00706016 push 0x82DFEB
    Push(c, c.eax);  // 0070601B push eax
    W32(c.esp + 0x20u, 0x0u);  // 0070601C mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D7C0, 0x00706029);  // 00706024 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00706029 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0070602C lea ecx, [esp+0x04]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00706030 mov bl, al
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00706032 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0070603F);  // 0070603A call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 00706041 pop ebx
    if (ua != 0) {  // 00706042 jz 0x00706057
        Push(c, 0x82E098u);  // 00706044 push 0x82E098
        Push(c, 0x81C30Cu);  // 00706049 push 0x81C30C
        CallAt(c, R32(0x9222E4u), 0x00706054);  // 0070604E call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 00706054 add esp, 0x08
    }
    CallAt(c, 0x007029E0, 0x0070605C);  // 00706057 call 0x007029E0
    c.ecx = R32(c.esp + 0x4u);  // 0070605C mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00706060 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00706067 add esp, 0x10
    return Ret(c);  // 0070606A ret
}

// BroLvl_mons1_FlakgunGuyDeathTargets (00706100): calls ScrCall_ScrEnt_GetTarget (2 times), Scr_GetEntArray, DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's GScr_SetEntVar, Scr_HashName ("mons1_flakgun::GuyDeath"), the script interface's GScr_SetEntVar, Scr_HashName ("mons1_flakgun::GuyPain"), the script interface's GScr_SetEntVar, Scr_StartThread_ent_ent_PROLOGUE, ScrField_0032BC4B_MONS1, the script interface's ScrSentient_SetInt_30, the script interface's ScrActor_SetInt_1378, the script interface's ScrActor_SetFloat_82c, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, BroScr_PutGunInHand, Scr_StartThread_ent_ent_i_PROLOGUE, Scr_StartThread_ent_ent_PROLOGUE, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, Scr_Free (notify hashes 0xFFFFFFFF, 0xCE270885, 0x47800000, 0x5E241A2A, 0xEECCCF88); sets the level object's byte +0x48; in an SEH frame, its script strings released
void BroLvl_mons1_FlakgunGuyDeathTargets(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00706100 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00706106 push 0xFFFFFFFF
    Push(c, 0x36276Au);  // 00706108 push 0x36276A
    Push(c, c.eax);  // 0070610D push eax
    W32(c.fs_base, c.esp);  // 0070610E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00706115 sub esp, 0x20
    Push(c, c.ebx);  // 00706118 push ebx
    c.ebx = R32(c.esp + 0x34u);  // 00706119 mov ebx, [esp+0x34]
    Push(c, c.ebp);  // 0070611D push ebp
    Push(c, c.esi);  // 0070611E push esi
    Push(c, c.edi);  // 0070611F push edi
    Push(c, c.ebx);  // 00706120 push ebx
    CallAt(c, R32(0x922214u), 0x00706127);  // 00706121 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00706127 add esp, 0x04
    if (c.eax == 0) goto loc_007063C5;  // 0070612C jz 0x007063C5
    c.eax = c.esp + 0x14u;  // 00706132 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00706136 push eax
    c.ecx = c.esp + 0x44u;  // 00706137 lea ecx, [esp+0x44]
    CallAt(c, 0x00119E50, 0x00706140);  // 0070613B call 0x00119E50
    c.ecx = R32(c.eax);  // 00706140 mov ecx, [eax]
    c.ebp = 0u;  // 00706142 xor ebp, ebp
    ua = c.ecx; ub = c.ebp;
    c.ecx = c.esp + 0x14u;  // 00706146 lea ecx, [esp+0x14]
    W8(c.esp + 0x13u, uint8_t((ua == ub) ? 1u : 0u));  // 0070614A setz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x00706154);  // 0070614F call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00706154 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) goto loc_007063C5;  // 0070615A jnz 0x007063C5
    W32(c.esp + 0x24u, c.ebp);  // 00706160 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 00706164 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 00706168 mov [esp+0x2C], ebp
    c.ecx = c.esp + 0x14u;  // 0070616C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00706170 push ecx
    c.ecx = c.esp + 0x44u;  // 00706171 lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.ebp);  // 00706175 mov [esp+0x3C], ebp
    CallAt(c, 0x00119E50, 0x0070617E);  // 00706179 call 0x00119E50
    Push(c, c.ebp);  // 0070617E push ebp
    c.edx = c.esp + 0x28u;  // 0070617F lea edx, [esp+0x28]
    Push(c, c.edx);  // 00706183 push edx
    c.ecx = 0xD786B4Cu;  // 00706184 mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 00706189 push ecx
    Push(c, c.eax);  // 0070618A push eax
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0070618B mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011F5D0, 0x00706195);  // 00706190 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00706195 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00706198 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 0070619C mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x007061A6);  // 007061A1 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 007061A6 mov ecx, [esp+0x2C]
    c.edi = 0u;  // 007061AA xor edi, edi
    c.eax = 0u;  // 007061AC xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 007061B0 setnle al
    W32(c.esp + 0x14u, c.edi);  // 007061B3 mov [esp+0x14], edi
    if (c.eax == c.ebp) goto loc_0070636E;  // 007061B9 jz 0x0070636E
loc_007061C0:
    c.eax = 0u;  // 007061C0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(0x2u)) ? 1u : 0u);  // 007061C5 setnle al
    if (c.eax != c.ebp) goto loc_00706356;  // 007061CA jnz 0x00706356
    if (c.edi >= c.ecx) {  // 007061D2 jb 0x007061E5
        c.ecx = c.edi + 0x4u;  // 007061D4 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 007061D7 push ecx
        c.edx = c.edi + 0x1u;  // 007061D8 lea edx, [edi+0x01]
        Push(c, c.edx);  // 007061DB push edx
        c.ecx = c.esp + 0x2Cu;  // 007061DC lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x007061E5);  // 007061E0 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x24u);  // 007061E5 mov eax, [esp+0x24]
    c.eax = c.eax + c.edi * 4;  // 007061E9 lea eax, [eax+edi*4]
    c.eax = R32(c.eax);  // 007061EC mov eax, [eax]
    Push(c, c.ebp);  // 007061EE push ebp
    Push(c, c.eax);  // 007061EF push eax
    CallAt(c, R32(0x922520u), 0x007061F6);  // 007061F0 call [0x00922520]
    c.esi = c.eax;  // 007061F6 mov esi, eax
    Push(c, c.esi);  // 007061F8 push esi
    CallAt(c, R32(0x922214u), 0x007061FF);  // 007061F9 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 007061FF add esp, 0x0C
    if (c.eax == 0) goto loc_00706356;  // 00706204 jz 0x00706356
    c.eax = R32(c.esp + 0x44u);  // 0070620A mov eax, [esp+0x44]
    if (c.eax != R32(0x922EB4u)) {  // 00706214 jz 0x00706226
        Push(c, c.eax);  // 00706216 push eax
        Push(c, 0x6730AE8u);  // 00706217 push 0x6730AE8
        Push(c, c.esi);  // 0070621C push esi
        CallAt(c, R32(0x9221BCu), 0x00706223);  // 0070621D call [0x009221BC]
        c.esp = c.esp + 0xCu;  // 00706223 add esp, 0x0C
    }
    c.ecx = c.esp + 0x18u;  // 00706226 lea ecx, [esp+0x18]
    Push(c, 0x81C334u);  // 0070622A push 0x81C334
    Push(c, c.ecx);  // 0070622F push ecx
    CallAt(c, 0x0011D890, 0x00706235);  // 00706230 call 0x0011D890
    c.eax = R32(c.eax);  // 00706235 mov eax, [eax]
    Push(c, c.eax);  // 00706237 push eax
    Push(c, 0x6730AE8u);  // 00706238 push 0x6730AE8
    Push(c, c.esi);  // 0070623D push esi
    CallAt(c, R32(0x9221BCu), 0x00706244);  // 0070623E call [0x009221BC]
    c.edx = c.esp + 0x30u;  // 00706244 lea edx, [esp+0x30]
    Push(c, 0x81C31Cu);  // 00706248 push 0x81C31C
    Push(c, c.edx);  // 0070624D push edx
    CallAt(c, 0x0011D890, 0x00706253);  // 0070624E call 0x0011D890
    c.eax = R32(c.eax);  // 00706253 mov eax, [eax]
    Push(c, c.eax);  // 00706255 push eax
    Push(c, 0xCE270885u);  // 00706256 push 0xCE270885
    Push(c, c.esi);  // 0070625B push esi
    CallAt(c, R32(0x9221BCu), 0x00706262);  // 0070625C call [0x009221BC]
    c.esp = c.esp + 0x28u;  // 00706262 add esp, 0x28
    c.eax = c.esp + 0x40u;  // 00706265 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00706269 push eax
    Push(c, c.ecx);  // 0070626A push ecx
    c.eax = c.esp;  // 0070626B mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0070626D mov [esp+0x28], esp
    Push(c, 0x6FA490u);  // 00706271 push 0x6FA490
    Push(c, c.ebp);  // 00706276 push ebp
    Push(c, c.ebp);  // 00706277 push ebp
    Push(c, c.ebp);  // 00706278 push ebp
    Push(c, c.ebp);  // 00706279 push ebp
    W32(c.eax, c.esi);  // 0070627A mov [eax], esi
    CallAt(c, 0x0045A6D0, 0x00706281);  // 0070627C call 0x0045A6D0
    c.esp = c.esp + 0x18u;  // 00706281 add esp, 0x18
    c.eax = c.esp;  // 00706284 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00706286 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0070628A mov [eax], esi
    CallAt(c, 0x006E06D0, 0x00706291);  // 0070628C call 0x006E06D0
    Push(c, 0x1u);  // 00706291 push 0x01
    Push(c, c.esi);  // 00706293 push esi
    W32(c.eax, c.ebx);  // 00706294 mov [eax], ebx
    CallAt(c, R32(0x922E0Cu), 0x0070629C);  // 00706296 call [0x00922E0C]
    Push(c, c.ebp);  // 0070629C push ebp
    Push(c, c.esi);  // 0070629D push esi
    CallAt(c, R32(0x922D94u), 0x007062A4);  // 0070629E call [0x00922D94]
    Push(c, 0x47800000u);  // 007062A4 push 0x47800000
    Push(c, c.esi);  // 007062A9 push esi
    CallAt(c, R32(0x922C8Cu), 0x007062B0);  // 007062AA call [0x00922C8C]
    Push(c, c.ebx);  // 007062B0 push ebx
    CallAt(c, 0x0011DB20, 0x007062B6);  // 007062B1 call 0x0011DB20
    c.esp = c.esp + 0x20u;  // 007062B6 add esp, 0x20
    if (c.eax == c.ebp) {  // 007062BB jnz 0x007062C2
        c.eax = 0x922E94u;  // 007062BD mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 007062C2 push 0x5E241A2A
    c.ecx = c.eax;  // 007062C7 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x007062CE);  // 007062C9 call 0x0045CD50
    c.ebp = c.eax;  // 007062CE mov ebp, eax
    if (c.edi >= R32(c.ebp + 0x8u)) {  // 007062D3 jb 0x007062E4
        c.ecx = c.edi + 0x4u;  // 007062D5 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 007062D8 push ecx
        c.edx = c.edi + 0x1u;  // 007062D9 lea edx, [edi+0x01]
        Push(c, c.edx);  // 007062DC push edx
        c.ecx = c.ebp;  // 007062DD mov ecx, ebp
        CallAt(c, 0x00015A90, 0x007062E4);  // 007062DF call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 007062E4 mov eax, [ebp]
    c.ecx = c.edi * 4;  // 007062E7 lea ecx, [edi*4]
    c.eax = c.eax + c.ecx;  // 007062EE add eax, ecx
    W32(c.eax, c.esi);  // 007062F0 mov [eax], esi
    c.eax = 0x36B1A5u;  // 007062F2 mov eax, 0x36B1A5
    Push(c, c.eax);  // 007062F7 push eax
    Push(c, c.ecx);  // 007062F8 push ecx
    c.eax = c.esp;  // 007062F9 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 007062FB mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 007062FF mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x00706306);  // 00706301 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 00706306 add esp, 0x08
    c.eax = c.esp + 0x14u;  // 00706309 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0070630D push eax
    c.ecx = c.esp + 0x44u;  // 0070630E lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00706312 push ecx
    Push(c, c.ecx);  // 00706313 push ecx
    c.eax = c.esp;  // 00706314 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00706316 mov [esp+0x2C], esp
    Push(c, 0x702B30u);  // 0070631A push 0x702B30
    Push(c, 0x0u);  // 0070631F push 0x00
    Push(c, 0x0u);  // 00706321 push 0x00
    Push(c, 0x0u);  // 00706323 push 0x00
    Push(c, 0x0u);  // 00706325 push 0x00
    W32(c.eax, c.esi);  // 00706327 mov [eax], esi
    CallAt(c, 0x0045AD90, 0x0070632E);  // 00706329 call 0x0045AD90
    c.esp = c.esp + 0x20u;  // 0070632E add esp, 0x20
    c.edx = c.esp + 0x40u;  // 00706331 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00706335 push edx
    Push(c, c.ecx);  // 00706336 push ecx
    c.eax = c.esp;  // 00706337 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00706339 mov [esp+0x28], esp
    Push(c, 0x7031E0u);  // 0070633D push 0x7031E0
    Push(c, 0x0u);  // 00706342 push 0x00
    Push(c, 0x0u);  // 00706344 push 0x00
    Push(c, 0x0u);  // 00706346 push 0x00
    Push(c, 0x0u);  // 00706348 push 0x00
    W32(c.eax, c.esi);  // 0070634A mov [eax], esi
    CallAt(c, 0x0045A6D0, 0x00706351);  // 0070634C call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 00706351 add esp, 0x1C
    c.ebp = 0u;  // 00706354 xor ebp, ebp
loc_00706356:
    c.ecx = R32(c.esp + 0x2Cu);  // 00706356 mov ecx, [esp+0x2C]
    c.edi = c.edi + 1u;  // 0070635A inc edi
    c.eax = 0u;  // 0070635B xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 0070635F setl al
    W32(c.esp + 0x14u, c.edi);  // 00706362 mov [esp+0x14], edi
    if (c.eax != c.ebp) goto loc_007061C0;  // 00706368 jnz 0x007061C0
loc_0070636E:
    Push(c, 0xCu);  // 0070636E push 0x0C
    CallAt(c, R32(0x922928u), 0x00706376);  // 00706370 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00706376 add esp, 0x04
    if (c.eax != c.ebp) {  // 0070637B jz 0x0070638F
        W32(c.eax, 0x7F5BA0u);  // 0070637D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6FA560u);  // 00706383 mov dword ptr [eax+0x04], 0x6FA560
        W32(c.eax + 0x8u, c.ebx);  // 0070638A mov [eax+0x08], ebx
        goto loc_00706391;  // 0070638D jmp 0x00706391
    }
    c.eax = 0u;  // 0070638F xor eax, eax
loc_00706391:
    Push(c, c.ebp);  // 00706391 push ebp
    Push(c, c.eax);  // 00706392 push eax
    Push(c, c.ebx);  // 00706393 push ebx
    Push(c, c.ebp);  // 00706394 push ebp
    Push(c, c.ebp);  // 00706395 push ebp
    Push(c, c.ebp);  // 00706396 push ebp
    CallAt(c, R32(0x92216Cu), 0x0070639D);  // 00706397 call [0x0092216C]
    Push(c, 0xEECCCF88u);  // 0070639D push 0xEECCCF88
    Push(c, c.ebx);  // 007063A2 push ebx
    CallAt(c, R32(0x9221A4u), 0x007063A9);  // 007063A3 call [0x009221A4]
    c.eax = R32(c.esp + 0x44u);  // 007063A9 mov eax, [esp+0x44]
    c.esp = c.esp + 0x20u;  // 007063AD add esp, 0x20
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 007063B2 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua == ub) goto loc_007063C5;  // 007063BA jz 0x007063C5
    Push(c, c.eax);  // 007063BC push eax
    CallAt(c, 0x002F5E10, 0x007063C2);  // 007063BD call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 007063C2 add esp, 0x04
loc_007063C5:
    c.ecx = R32(c.esp + 0x30u);  // 007063C5 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 007063C9 pop edi
    c.esi = Pop(c);  // 007063CA pop esi
    c.ebp = Pop(c);  // 007063CB pop ebp
    W32(c.fs_base, c.ecx);  // 007063CC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007063D3 pop ebx
    c.esp = c.esp + 0x2Cu;  // 007063D4 add esp, 0x2C
    return Ret(c);  // 007063D7 ret
}

// BroLvl_mons1_DebugSquadRadiusCvar (007082C0): calls 0x6D72A0, ScrCall_GScr_GetCvar ("debug_squad_radius"), the script interface's GScr_SetCvar ("debug_squad_radius"), ScrCall_GScr_GetCvar ("debug_squad_overall_radius"), the script interface's GScr_SetCvar ("debug_squad_overall_radius"), HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_mons1_DebugSquadRadiusCvar(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007082C0 push 0xFFFFFFFF
    Push(c, 0x362970u);  // 007082C2 push 0x362970
    c.eax = R32(c.fs_base);  // 007082C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007082CD push eax
    W32(c.fs_base, c.esp);  // 007082CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 007082D5 sub esp, 0x10
    Push(c, c.ebx);  // 007082D8 push ebx
    Push(c, c.esi);  // 007082D9 push esi
    CallAt(c, 0x006D72A0, 0x007082DF);  // 007082DA call 0x006D72A0
    c.eax = c.esp + 0x8u;  // 007082DF lea eax, [esp+0x08]
    Push(c, 0x81C444u);  // 007082E3 push 0x81C444
    Push(c, c.eax);  // 007082E8 push eax
    CallAt(c, 0x0011A6B0, 0x007082EE);  // 007082E9 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 007082EE push 0x82DFEB
    Push(c, c.eax);  // 007082F3 push eax
    W32(c.esp + 0x30u, 0x0u);  // 007082F4 mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D7C0, 0x00708301);  // 007082FC call 0x0011D7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 00708301 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00708304 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00708307 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0070830B mov bl, al
    W32(c.esp + 0x20u, c.esi);  // 0070830D mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x00708316);  // 00708311 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00708318 jz 0x0070832D
        Push(c, 0x82E098u);  // 0070831A push 0x82E098
        Push(c, 0x81C444u);  // 0070831F push 0x81C444
        CallAt(c, R32(0x9222E4u), 0x0070832A);  // 00708324 call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 0070832A add esp, 0x08
    }
    c.ecx = c.esp + 0x8u;  // 0070832D lea ecx, [esp+0x08]
    Push(c, 0x81AFE0u);  // 00708331 push 0x81AFE0
    Push(c, c.ecx);  // 00708336 push ecx
    CallAt(c, 0x0011A6B0, 0x0070833C);  // 00708337 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 0070833C push 0x82DFEB
    Push(c, c.eax);  // 00708341 push eax
    W32(c.esp + 0x30u, 0x1u);  // 00708342 mov dword ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D7C0, 0x0070834F);  // 0070834A call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0070834F add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00708352 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00708356 mov bl, al
    W32(c.esp + 0x20u, c.esi);  // 00708358 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x00708361);  // 0070835C call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00708363 jz 0x00708378
        Push(c, 0x82E098u);  // 00708365 push 0x82E098
        Push(c, 0x81AFE0u);  // 0070836A push 0x81AFE0
        CallAt(c, R32(0x9222E4u), 0x00708375);  // 0070836F call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 00708375 add esp, 0x08
    }
    c.esi = R32(0x921FDCu);  // 00708378 mov esi, [0x00921FDC]
    c.edx = c.esp + 0x8u;  // 0070837E lea edx, [esp+0x08]
    Push(c, c.edx);  // 00708382 push edx
    c.eax = c.esp + 0x14u;  // 00708383 lea eax, [esp+0x14]
    c.esi = c.esi + 0x32Cu;  // 00708387 add esi, 0x32C
    Push(c, c.eax);  // 0070838D push eax
    c.ecx = c.esi;  // 0070838E mov ecx, esi
    W32(c.esp + 0x10u, 0xFC8EDA7Au);  // 00708390 mov dword ptr [esp+0x10], 0xFC8EDA7A
    CallAt(c, 0x0045E6D0, 0x0070839D);  // 00708398 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0070839D mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 007083A4 jnz 0x007083CB
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 007083A6 mov cl, byte ptr [0x00922ED0]
        c.edx = c.esp + 0x10u;  // 007083AC lea edx, [esp+0x10]
        Push(c, c.edx);  // 007083B0 push edx
        c.eax = c.esp + 0xCu;  // 007083B1 lea eax, [esp+0x0C]
        W8(c.esp + 0x18u, uint8_t((c.ecx & 0xFF)));  // 007083B5 mov byte ptr [esp+0x18], cl
        Push(c, c.eax);  // 007083B9 push eax
        c.ecx = c.esi;  // 007083BA mov ecx, esi
        W32(c.esp + 0x18u, 0xFC8EDA7Au);  // 007083BC mov dword ptr [esp+0x18], 0xFC8EDA7A
        CallAt(c, 0x004608A0, 0x007083C9);  // 007083C4 call 0x004608A0
        c.eax = R32(c.eax);  // 007083C9 mov eax, [eax]
    }
    W8(c.eax + 0xCu, uint8_t(0x0u));  // 007083CB mov byte ptr [eax+0x0C], 0x00
    c.eax = R32(0x921FDCu);  // 007083CF mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 007083D6 jz 0x007083DD
        c.eax = c.eax + 0x4u;  // 007083D8 add eax, 0x04
        goto loc_007083DF;  // 007083DB jmp 0x007083DF
    }
    c.eax = 0u;  // 007083DD xor eax, eax
loc_007083DF:
    c.esi = R32(c.eax);  // 007083DF mov esi, [eax]
    Push(c, 0xCu);  // 007083E1 push 0x0C
    CallAt(c, R32(0x922928u), 0x007083E9);  // 007083E3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007083E9 add esp, 0x04
    if (c.eax != 0) {  // 007083EE jz 0x00708402
        W32(c.eax, 0x7F5BA0u);  // 007083F0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6FA900u);  // 007083F6 mov dword ptr [eax+0x04], 0x6FA900
        W32(c.eax + 0x8u, c.esi);  // 007083FD mov [eax+0x08], esi
        goto loc_00708404;  // 00708400 jmp 0x00708404
    }
    c.eax = 0u;  // 00708402 xor eax, eax
loc_00708404:
    Push(c, 0x0u);  // 00708404 push 0x00
    Push(c, c.eax);  // 00708406 push eax
    Push(c, c.esi);  // 00708407 push esi
    Push(c, 0x0u);  // 00708408 push 0x00
    Push(c, 0x0u);  // 0070840A push 0x00
    Push(c, 0x0u);  // 0070840C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00708414);  // 0070840E call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00708414 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00708419 add esp, 0x18
    if (c.eax != 0) {  // 0070841E jz 0x00708425
        c.eax = c.eax + 0x4u;  // 00708420 add eax, 0x04
        goto loc_00708427;  // 00708423 jmp 0x00708427
    }
    c.eax = 0u;  // 00708425 xor eax, eax
loc_00708427:
    c.esi = R32(c.eax);  // 00708427 mov esi, [eax]
    Push(c, 0xCu);  // 00708429 push 0x0C
    CallAt(c, R32(0x922928u), 0x00708431);  // 0070842B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00708431 add esp, 0x04
    if (c.eax != 0) {  // 00708436 jz 0x0070844A
        W32(c.eax, 0x7F5BA0u);  // 00708438 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7072D0u);  // 0070843E mov dword ptr [eax+0x04], 0x7072D0
        W32(c.eax + 0x8u, c.esi);  // 00708445 mov [eax+0x08], esi
        goto loc_0070844C;  // 00708448 jmp 0x0070844C
    }
    c.eax = 0u;  // 0070844A xor eax, eax
loc_0070844C:
    Push(c, 0x0u);  // 0070844C push 0x00
    Push(c, c.eax);  // 0070844E push eax
    Push(c, c.esi);  // 0070844F push esi
    Push(c, 0x0u);  // 00708450 push 0x00
    Push(c, 0x0u);  // 00708452 push 0x00
    Push(c, 0x0u);  // 00708454 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0070845C);  // 00708456 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0070845C mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00708461 add esp, 0x18
    if (c.eax != 0) {  // 00708466 jz 0x0070846D
        c.eax = c.eax + 0x4u;  // 00708468 add eax, 0x04
        goto loc_0070846F;  // 0070846B jmp 0x0070846F
    }
    c.eax = 0u;  // 0070846D xor eax, eax
loc_0070846F:
    c.esi = R32(c.eax);  // 0070846F mov esi, [eax]
    Push(c, 0xCu);  // 00708471 push 0x0C
    CallAt(c, R32(0x922928u), 0x00708479);  // 00708473 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00708479 add esp, 0x04
    if (c.eax != 0) {  // 0070847E jz 0x00708492
        W32(c.eax, 0x7F5BA0u);  // 00708480 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E3F80u);  // 00708486 mov dword ptr [eax+0x04], 0x6E3F80
        W32(c.eax + 0x8u, c.esi);  // 0070848D mov [eax+0x08], esi
        goto loc_00708494;  // 00708490 jmp 0x00708494
    }
    c.eax = 0u;  // 00708492 xor eax, eax
loc_00708494:
    Push(c, 0x0u);  // 00708494 push 0x00
    Push(c, c.eax);  // 00708496 push eax
    Push(c, c.esi);  // 00708497 push esi
    Push(c, 0x0u);  // 00708498 push 0x00
    Push(c, 0x0u);  // 0070849A push 0x00
    Push(c, 0x0u);  // 0070849C push 0x00
    CallAt(c, R32(0x92216Cu), 0x007084A4);  // 0070849E call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 007084A4 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 007084A9 add esp, 0x18
    if (c.eax != 0) {  // 007084AE jz 0x007084B5
        c.eax = c.eax + 0x4u;  // 007084B0 add eax, 0x04
        goto loc_007084B7;  // 007084B3 jmp 0x007084B7
    }
    c.eax = 0u;  // 007084B5 xor eax, eax
loc_007084B7:
    c.esi = R32(c.eax);  // 007084B7 mov esi, [eax]
    Push(c, 0xCu);  // 007084B9 push 0x0C
    CallAt(c, R32(0x922928u), 0x007084C1);  // 007084BB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007084C1 add esp, 0x04
    if (c.eax != 0) {  // 007084C6 jz 0x007084DA
        W32(c.eax, 0x7F5BA0u);  // 007084C8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E8990u);  // 007084CE mov dword ptr [eax+0x04], 0x6E8990
        W32(c.eax + 0x8u, c.esi);  // 007084D5 mov [eax+0x08], esi
        goto loc_007084DC;  // 007084D8 jmp 0x007084DC
    }
    c.eax = 0u;  // 007084DA xor eax, eax
loc_007084DC:
    Push(c, 0x0u);  // 007084DC push 0x00
    Push(c, c.eax);  // 007084DE push eax
    Push(c, c.esi);  // 007084DF push esi
    Push(c, 0x0u);  // 007084E0 push 0x00
    Push(c, 0x0u);  // 007084E2 push 0x00
    Push(c, 0x0u);  // 007084E4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007084EC);  // 007084E6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 007084EC mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 007084F0 add esp, 0x18
    c.esi = Pop(c);  // 007084F3 pop esi
    c.ebx = Pop(c);  // 007084F4 pop ebx
    W32(c.fs_base, c.ecx);  // 007084F5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 007084FC add esp, 0x1C
    return Ret(c);  // 007084FF ret
}

// BroLvl_mons1_RegisterAnimSet (00709530): calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2
void BroLvl_mons1_RegisterAnimSet(X86Context& c) {
    Push(c, c.ebp);  // 00709530 push ebp
    c.ebp = c.esp;  // 00709531 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 00709533 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 00709536 sub esp, 0x10
    c.ecx = R32(0x921FDCu);  // 00709539 mov ecx, [0x00921FDC]
    Push(c, c.ebx);  // 0070953F push ebx
    Push(c, c.ebp);  // 00709540 push ebp
    Push(c, c.esi);  // 00709541 push esi
    Push(c, c.edi);  // 00709542 push edi
    c.eax = c.esp + 0x10u;  // 00709543 lea eax, [esp+0x10]
    c.ebx = 0x6124AF8Au;  // 00709547 mov ebx, 0x6124AF8A
    c.edi = 0x3B127885u;  // 0070954C mov edi, 0x3B127885
    Push(c, c.eax);  // 00709551 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00709552 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 00709558 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 0070955C mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x00709565);  // 00709560 call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 00709565 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00709569 push ecx
    c.esi = c.eax;  // 0070956A mov esi, eax
    c.edx = c.esp + 0x14u;  // 0070956C lea edx, [esp+0x14]
    Push(c, c.edx);  // 00709570 push edx
    c.ecx = c.esi;  // 00709571 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00709578);  // 00709573 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00709578 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 0070957C mov ecx, [esi+0x08]
    c.ebp = 0u;  // 0070957F xor ebp, ebp
    if (c.eax == c.ecx) {  // 00709583 jnz 0x007095A0
        c.eax = c.esp + 0x18u;  // 00709585 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00709589 push eax
        c.ecx = c.esp + 0x14u;  // 0070958A lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070958E push ecx
        c.ecx = c.esi;  // 0070958F mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00709591 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00709595 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070959E);  // 00709599 call 0x004608A0
        c.eax = R32(c.eax);  // 0070959E mov eax, [eax]
    }
    c.edx = R32(0x8CBDBCu);  // 007095A0 mov edx, [0x008CBDBC]
    W32(c.eax + 0xCu, c.edx);  // 007095A6 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 007095A9 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 007095AF lea eax, [esp+0x18]
    c.ebx = 0x875EBFCBu;  // 007095B3 mov ebx, 0x875EBFCB
    Push(c, c.eax);  // 007095B8 push eax
    c.ecx = c.ecx + 0x19Cu;  // 007095B9 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 007095BF mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 007095C3 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x007095CC);  // 007095C7 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 007095CC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007095D0 push ecx
    c.esi = c.eax;  // 007095D1 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 007095D3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 007095D7 push edx
    c.ecx = c.esi;  // 007095D8 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x007095DF);  // 007095DA call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 007095DF mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 007095E6 jnz 0x00709603
        c.eax = c.esp + 0x18u;  // 007095E8 lea eax, [esp+0x18]
        Push(c, c.eax);  // 007095EC push eax
        c.ecx = c.esp + 0x14u;  // 007095ED lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 007095F1 push ecx
        c.ecx = c.esi;  // 007095F2 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 007095F4 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 007095F8 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00709601);  // 007095FC call 0x004608A0
        c.eax = R32(c.eax);  // 00709601 mov eax, [eax]
    }
    c.edx = R32(0x8CBDB0u);  // 00709603 mov edx, [0x008CBDB0]
    W32(c.eax + 0xCu, c.edx);  // 00709609 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070960C mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 00709612 lea eax, [esp+0x18]
    c.ebx = 0x4B59E8C9u;  // 00709616 mov ebx, 0x4B59E8C9
    Push(c, c.eax);  // 0070961B push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070961C add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00709622 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00709626 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070962F);  // 0070962A call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070962F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00709633 push ecx
    c.esi = c.eax;  // 00709634 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00709636 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070963A push edx
    c.ecx = c.esi;  // 0070963B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00709642);  // 0070963D call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00709642 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00709649 jnz 0x00709666
        c.eax = c.esp + 0x18u;  // 0070964B lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070964F push eax
        c.ecx = c.esp + 0x14u;  // 00709650 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00709654 push ecx
        c.ecx = c.esi;  // 00709655 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00709657 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070965B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00709664);  // 0070965F call 0x004608A0
        c.eax = R32(c.eax);  // 00709664 mov eax, [eax]
    }
    c.edx = R32(0x8CBDC8u);  // 00709666 mov edx, [0x008CBDC8]
    W32(c.eax + 0xCu, c.edx);  // 0070966C mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070966F mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 00709675 lea eax, [esp+0x18]
    c.ebx = 0x6ADB1EDDu;  // 00709679 mov ebx, 0x6ADB1EDD
    Push(c, c.eax);  // 0070967E push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070967F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00709685 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00709689 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00709692);  // 0070968D call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00709692 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00709696 push ecx
    c.esi = c.eax;  // 00709697 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00709699 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070969D push edx
    c.ecx = c.esi;  // 0070969E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x007096A5);  // 007096A0 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 007096A5 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 007096AC jnz 0x007096C9
        c.eax = c.esp + 0x18u;  // 007096AE lea eax, [esp+0x18]
        Push(c, c.eax);  // 007096B2 push eax
        c.ecx = c.esp + 0x14u;  // 007096B3 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 007096B7 push ecx
        c.ecx = c.esi;  // 007096B8 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 007096BA mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 007096BE mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x007096C7);  // 007096C2 call 0x004608A0
        c.eax = R32(c.eax);  // 007096C7 mov eax, [eax]
    }
    c.edx = R32(0x8CBDD4u);  // 007096C9 mov edx, [0x008CBDD4]
    W32(c.eax + 0xCu, c.edx);  // 007096CF mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 007096D2 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 007096D8 lea eax, [esp+0x18]
    c.ebx = 0xED1F0CD3u;  // 007096DC mov ebx, 0xED1F0CD3
    Push(c, c.eax);  // 007096E1 push eax
    c.ecx = c.ecx + 0x19Cu;  // 007096E2 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 007096E8 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 007096EC mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x007096F5);  // 007096F0 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 007096F5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007096F9 push ecx
    c.esi = c.eax;  // 007096FA mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 007096FC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00709700 push edx
    c.ecx = c.esi;  // 00709701 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00709708);  // 00709703 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00709708 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070970F jnz 0x0070972C
        c.eax = c.esp + 0x18u;  // 00709711 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00709715 push eax
        c.ecx = c.esp + 0x14u;  // 00709716 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070971A push ecx
        c.ecx = c.esi;  // 0070971B mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070971D mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00709721 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070972A);  // 00709725 call 0x004608A0
        c.eax = R32(c.eax);  // 0070972A mov eax, [eax]
    }
    c.edx = R32(0x8CB9E4u);  // 0070972C mov edx, [0x008CB9E4]
    W32(c.eax + 0xCu, c.edx);  // 00709732 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 00709735 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070973B lea eax, [esp+0x18]
    c.ebx = 0x2AD4FAu;  // 0070973F mov ebx, 0x2AD4FA
    Push(c, c.eax);  // 00709744 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00709745 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070974B mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070974F mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00709758);  // 00709753 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00709758 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070975C push ecx
    c.esi = c.eax;  // 0070975D mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070975F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00709763 push edx
    c.ecx = c.esi;  // 00709764 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070976B);  // 00709766 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070976B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00709772 jnz 0x0070978F
        c.eax = c.esp + 0x18u;  // 00709774 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00709778 push eax
        c.ecx = c.esp + 0x14u;  // 00709779 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070977D push ecx
        c.ecx = c.esi;  // 0070977E mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00709780 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00709784 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070978D);  // 00709788 call 0x004608A0
        c.eax = R32(c.eax);  // 0070978D mov eax, [eax]
    }
    c.edx = R32(0x8CB9D8u);  // 0070978F mov edx, [0x008CB9D8]
    W32(c.eax + 0xCu, c.edx);  // 00709795 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 00709798 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070979E lea eax, [esp+0x18]
    c.ebx = 0xDEAF0BEu;  // 007097A2 mov ebx, 0xDEAF0BE
    Push(c, c.eax);  // 007097A7 push eax
    c.ecx = c.ecx + 0x19Cu;  // 007097A8 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 007097AE mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 007097B2 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x007097BB);  // 007097B6 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 007097BB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007097BF push ecx
    c.esi = c.eax;  // 007097C0 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 007097C2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 007097C6 push edx
    c.ecx = c.esi;  // 007097C7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x007097CE);  // 007097C9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 007097CE mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 007097D5 jnz 0x007097F2
        c.eax = c.esp + 0x18u;  // 007097D7 lea eax, [esp+0x18]
        Push(c, c.eax);  // 007097DB push eax
        c.ecx = c.esp + 0x14u;  // 007097DC lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 007097E0 push ecx
        c.ecx = c.esi;  // 007097E1 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 007097E3 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 007097E7 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x007097F0);  // 007097EB call 0x004608A0
        c.eax = R32(c.eax);  // 007097F0 mov eax, [eax]
    }
    c.edx = R32(0x8CB9F0u);  // 007097F2 mov edx, [0x008CB9F0]
    W32(c.eax + 0xCu, c.edx);  // 007097F8 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 007097FB mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 00709801 lea eax, [esp+0x18]
    c.ebx = 0xBCB81035u;  // 00709805 mov ebx, 0xBCB81035
    Push(c, c.eax);  // 0070980A push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070980B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00709811 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00709815 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070981E);  // 00709819 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070981E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00709822 push ecx
    c.esi = c.eax;  // 00709823 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00709825 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00709829 push edx
    c.ecx = c.esi;  // 0070982A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00709831);  // 0070982C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00709831 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00709838 jnz 0x00709866
        c.eax = c.esp + 0x18u;  // 0070983A lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070983E push eax
        c.ecx = c.esp + 0x14u;  // 0070983F lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00709843 push ecx
        c.ecx = c.esi;  // 00709844 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00709846 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070984A mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00709853);  // 0070984E call 0x004608A0
        c.eax = R32(c.eax);  // 00709853 mov eax, [eax]
        c.edx = R32(0x8CB9FCu);  // 00709855 mov edx, [0x008CB9FC]
        W32(c.eax + 0xCu, c.edx);  // 0070985B mov [eax+0x0C], edx
        c.edi = Pop(c);  // 0070985E pop edi
        c.esi = Pop(c);  // 0070985F pop esi
        c.ebp = Pop(c);  // 00709860 pop ebp
        c.ebx = Pop(c);  // 00709861 pop ebx
        c.esp = c.ebp;  // 00709862 mov esp, ebp
        c.ebp = Pop(c);  // 00709864 pop ebp
        return Ret(c);  // 00709865 ret
    }
    c.ecx = R32(0x8CB9FCu);  // 00709866 mov ecx, [0x008CB9FC]
    c.edi = Pop(c);  // 0070986C pop edi
    W32(c.eax + 0xCu, c.ecx);  // 0070986D mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 00709870 pop esi
    c.ebp = Pop(c);  // 00709871 pop ebp
    c.ebx = Pop(c);  // 00709872 pop ebx
    c.esp = c.ebp;  // 00709873 mov esp, ebp
    c.ebp = Pop(c);  // 00709875 pop ebp
    return Ret(c);  // 00709876 ret
}

// BroLvl_mons1_RegisterHereTheyComeDialog (00709880): calls HashMap_Index_PROLOGUE_464110 ("MON_E05L10_KEL_HereTheyCo"), StringMap_Index_PROLOGUE_461120
void BroLvl_mons1_RegisterHereTheyComeDialog(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00709880 sub esp, 0x08
    Push(c, 0x81C554u);  // 00709883 push 0x81C554
    c.eax = c.esp + 0x4u;  // 00709888 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0070988C push eax
    c.ecx = c.esp + 0xCu;  // 0070988D lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00709891 push ecx
    c.ecx = R32(0x921FDCu);  // 00709892 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x124u;  // 00709898 add ecx, 0x124
    W32(c.esp + 0xCu, 0xFA4F77A1u);  // 0070989E mov dword ptr [esp+0x0C], 0xFA4F77A1
    W32(c.esp + 0x10u, 0x6833DF9u);  // 007098A6 mov dword ptr [esp+0x10], 0x6833DF9
    CallAt(c, 0x00464110, 0x007098B3);  // 007098AE call 0x00464110
    c.ecx = c.eax;  // 007098B3 mov ecx, eax
    CallAt(c, 0x00461120, 0x007098BA);  // 007098B5 call 0x00461120
    c.ecx = c.eax;  // 007098BA mov ecx, eax
    CallAt(c, 0x0011DD20, 0x007098C1);  // 007098BC call 0x0011DD20
    c.esp = c.esp + 0x8u;  // 007098C1 add esp, 0x08
    return Ret(c);  // 007098C4 ret
}

// BroLvl_mons1_InitDialogue_2 (007098D0): calls HashMap_Index_PROLOGUE_464110 ("MON_E05L06_BLO_WereClearW"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("MON_E06L09_SMI_WeGotCompa"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2
void BroLvl_mons1_InitDialogue_2(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 007098D0 sub esp, 0x10
    Push(c, c.ebx);  // 007098D3 push ebx
    Push(c, c.esi);  // 007098D4 push esi
    Push(c, c.edi);  // 007098D5 push edi
    Push(c, 0x81C570u);  // 007098D6 push 0x81C570
    c.eax = c.esp + 0x10u;  // 007098DB lea eax, [esp+0x10]
    Push(c, c.eax);  // 007098DF push eax
    c.ecx = c.esp + 0x1Cu;  // 007098E0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007098E4 push ecx
    c.ecx = R32(0x921FDCu);  // 007098E5 mov ecx, [0x00921FDC]
    c.edi = 0x1C593687u;  // 007098EB mov edi, 0x1C593687
    c.ecx = c.ecx + 0x124u;  // 007098F0 add ecx, 0x124
    W32(c.esp + 0x18u, 0x5A7CDAFFu);  // 007098F6 mov dword ptr [esp+0x18], 0x5A7CDAFF
    W32(c.esp + 0x20u, c.edi);  // 007098FE mov [esp+0x20], edi
    CallAt(c, 0x00464110, 0x00709907);  // 00709902 call 0x00464110
    c.ecx = c.eax;  // 00709907 mov ecx, eax
    CallAt(c, 0x00461120, 0x0070990E);  // 00709909 call 0x00461120
    c.ecx = c.eax;  // 0070990E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00709915);  // 00709910 call 0x0011DD20
    c.ecx = R32(0x921FDCu);  // 00709915 mov ecx, [0x00921FDC]
    Push(c, 0x81A858u);  // 0070991B push 0x81A858
    c.edx = c.esp + 0x18u;  // 00709920 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00709924 push edx
    c.eax = c.esp + 0x14u;  // 00709925 lea eax, [esp+0x14]
    c.ebx = 0xB54128F5u;  // 00709929 mov ebx, 0xB54128F5
    Push(c, c.eax);  // 0070992E push eax
    c.ecx = c.ecx + 0x124u;  // 0070992F add ecx, 0x124
    W32(c.esp + 0x20u, c.ebx);  // 00709935 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 00709939 mov [esp+0x18], edi
    CallAt(c, 0x00464110, 0x00709942);  // 0070993D call 0x00464110
    c.ecx = c.eax;  // 00709942 mov ecx, eax
    CallAt(c, 0x00461120, 0x00709949);  // 00709944 call 0x00461120
    c.ecx = c.eax;  // 00709949 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00709950);  // 0070994B call 0x0011DD20
    c.ecx = c.esp + 0x14u;  // 00709950 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00709954 push ecx
    c.ecx = R32(0x921FDCu);  // 00709955 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x1D8u;  // 0070995B add ecx, 0x1D8
    W32(c.esp + 0x10u, c.ebx);  // 00709961 mov [esp+0x10], ebx
    W32(c.esp + 0x18u, c.edi);  // 00709965 mov [esp+0x18], edi
    CallAt(c, 0x004641E0, 0x0070996E);  // 00709969 call 0x004641E0
    c.esi = c.eax;  // 0070996E mov esi, eax
    c.edx = c.esp + 0xCu;  // 00709970 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00709974 push edx
    c.eax = c.esp + 0x18u;  // 00709975 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00709979 push eax
    c.ecx = c.esi;  // 0070997A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00709981);  // 0070997C call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 00709981 mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00709988 jnz 0x007099A9
        c.ecx = c.esp + 0x14u;  // 0070998A lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070998E push ecx
        c.edx = c.esp + 0x10u;  // 0070998F lea edx, [esp+0x10]
        Push(c, c.edx);  // 00709993 push edx
        c.ecx = c.esi;  // 00709994 mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 00709996 mov [esp+0x1C], ebx
        W32(c.esp + 0x20u, 0x0u);  // 0070999A mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x007099A7);  // 007099A2 call 0x004608A0
        c.eax = R32(c.eax);  // 007099A7 mov eax, [eax]
    }
    c.ecx = R32(0x8CBDE0u);  // 007099A9 mov ecx, [0x008CBDE0]
    W32(c.eax + 0xCu, c.ecx);  // 007099AF mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 007099B2 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x14u;  // 007099B8 lea edx, [esp+0x14]
    c.ebx = 0xBFCE6DBu;  // 007099BC mov ebx, 0xBFCE6DB
    Push(c, c.edx);  // 007099C1 push edx
    c.ecx = c.ecx + 0x1D8u;  // 007099C2 add ecx, 0x1D8
    W32(c.esp + 0x10u, c.ebx);  // 007099C8 mov [esp+0x10], ebx
    W32(c.esp + 0x18u, c.edi);  // 007099CC mov [esp+0x18], edi
    CallAt(c, 0x004641E0, 0x007099D5);  // 007099D0 call 0x004641E0
    c.esi = c.eax;  // 007099D5 mov esi, eax
    c.eax = c.esp + 0xCu;  // 007099D7 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 007099DB push eax
    c.ecx = c.esp + 0x18u;  // 007099DC lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007099E0 push ecx
    c.ecx = c.esi;  // 007099E1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x007099E8);  // 007099E3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 007099E8 mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 007099EF jnz 0x00709A20
        c.edx = c.esp + 0x14u;  // 007099F1 lea edx, [esp+0x14]
        Push(c, c.edx);  // 007099F5 push edx
        c.eax = c.esp + 0x10u;  // 007099F6 lea eax, [esp+0x10]
        Push(c, c.eax);  // 007099FA push eax
        c.ecx = c.esi;  // 007099FB mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 007099FD mov [esp+0x1C], ebx
        W32(c.esp + 0x20u, 0x0u);  // 00709A01 mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x00709A0E);  // 00709A09 call 0x004608A0
        c.eax = R32(c.eax);  // 00709A0E mov eax, [eax]
        c.ecx = R32(0x8CBD8Cu);  // 00709A10 mov ecx, [0x008CBD8C]
        c.edi = Pop(c);  // 00709A16 pop edi
        c.esi = Pop(c);  // 00709A17 pop esi
        W32(c.eax + 0xCu, c.ecx);  // 00709A18 mov [eax+0x0C], ecx
        c.ebx = Pop(c);  // 00709A1B pop ebx
        c.esp = c.esp + 0x10u;  // 00709A1C add esp, 0x10
        return Ret(c);  // 00709A1F ret
    }
    c.edx = R32(0x8CBD8Cu);  // 00709A20 mov edx, [0x008CBD8C]
    c.edi = Pop(c);  // 00709A26 pop edi
    c.esi = Pop(c);  // 00709A27 pop esi
    W32(c.eax + 0xCu, c.edx);  // 00709A28 mov [eax+0x0C], edx
    c.ebx = Pop(c);  // 00709A2B pop ebx
    c.esp = c.esp + 0x10u;  // 00709A2C add esp, 0x10
    return Ret(c);  // 00709A2F ret
}

// BroLvl_mons1_RegisterSdkfz222Anims (0070EA40): calls StringMap_Index_PROLOGUE_461120 ("sdkfz222"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2
void BroLvl_mons1_RegisterSdkfz222Anims(X86Context& c) {
    Push(c, c.ebp);  // 0070EA40 push ebp
    c.ebp = c.esp;  // 0070EA41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0070EA43 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 0070EA46 sub esp, 0x10
    c.ecx = R32(0x921FDCu);  // 0070EA49 mov ecx, [0x00921FDC]
    Push(c, c.ebx);  // 0070EA4F push ebx
    Push(c, c.ebp);  // 0070EA50 push ebp
    Push(c, c.esi);  // 0070EA51 push esi
    Push(c, c.edi);  // 0070EA52 push edi
    Push(c, 0x81A264u);  // 0070EA53 push 0x81A264
    c.eax = c.esp + 0x14u;  // 0070EA58 lea eax, [esp+0x14]
    c.edi = 0x1C0EBu;  // 0070EA5C mov edi, 0x1C0EB
    Push(c, c.eax);  // 0070EA61 push eax
    c.ecx = c.ecx + 0x238u;  // 0070EA62 add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 0070EA68 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x0070EA71);  // 0070EA6C call 0x00461120
    c.ecx = c.eax;  // 0070EA71 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070EA78);  // 0070EA73 call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 0070EA78 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070EA7C push ecx
    c.ecx = R32(0x921FDCu);  // 0070EA7D mov ecx, [0x00921FDC]
    c.ebx = 0x58DBAE78u;  // 0070EA83 mov ebx, 0x58DBAE78
    c.ecx = c.ecx + 0x19Cu;  // 0070EA88 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 0070EA8E mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 0070EA92 mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x0070EA9B);  // 0070EA96 call 0x004641E0
    c.esi = c.eax;  // 0070EA9B mov esi, eax
    c.edx = c.esp + 0x18u;  // 0070EA9D lea edx, [esp+0x18]
    Push(c, c.edx);  // 0070EAA1 push edx
    c.eax = c.esp + 0x14u;  // 0070EAA2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0070EAA6 push eax
    c.ecx = c.esi;  // 0070EAA7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070EAAE);  // 0070EAA9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0070EAAE mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 0070EAB2 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 0070EAB5 xor ebp, ebp
    if (c.eax == c.ecx) {  // 0070EAB9 jnz 0x0070EAD6
        c.ecx = c.esp + 0x18u;  // 0070EABB lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0070EABF push ecx
        c.edx = c.esp + 0x14u;  // 0070EAC0 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0070EAC4 push edx
        c.ecx = c.esi;  // 0070EAC5 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070EAC7 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070EACB mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070EAD4);  // 0070EACF call 0x004608A0
        c.eax = R32(c.eax);  // 0070EAD4 mov eax, [eax]
    }
    c.ecx = R32(0x8CB96Cu);  // 0070EAD6 mov ecx, [0x008CB96C]
    W32(c.eax + 0xCu, c.ecx);  // 0070EADC mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070EADF mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070EAE5 lea edx, [esp+0x18]
    c.ebx = 0x8D62D3B1u;  // 0070EAE9 mov ebx, 0x8D62D3B1
    Push(c, c.edx);  // 0070EAEE push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070EAEF add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070EAF5 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070EAF9 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070EB02);  // 0070EAFD call 0x004641E0
    c.esi = c.eax;  // 0070EB02 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070EB04 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070EB08 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070EB09 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070EB0D push ecx
    c.ecx = c.esi;  // 0070EB0E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070EB15);  // 0070EB10 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070EB15 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070EB1C jnz 0x0070EB39
        c.edx = c.esp + 0x18u;  // 0070EB1E lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070EB22 push edx
        c.eax = c.esp + 0x14u;  // 0070EB23 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070EB27 push eax
        c.ecx = c.esi;  // 0070EB28 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070EB2A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070EB2E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070EB37);  // 0070EB32 call 0x004608A0
        c.eax = R32(c.eax);  // 0070EB37 mov eax, [eax]
    }
    c.ecx = R32(0x8CB99Cu);  // 0070EB39 mov ecx, [0x008CB99C]
    W32(c.eax + 0xCu, c.ecx);  // 0070EB3F mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070EB42 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070EB48 lea edx, [esp+0x18]
    c.ebx = 0xDB2B6D68u;  // 0070EB4C mov ebx, 0xDB2B6D68
    Push(c, c.edx);  // 0070EB51 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070EB52 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070EB58 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070EB5C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070EB65);  // 0070EB60 call 0x004641E0
    c.esi = c.eax;  // 0070EB65 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070EB67 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070EB6B push eax
    c.ecx = c.esp + 0x1Cu;  // 0070EB6C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070EB70 push ecx
    c.ecx = c.esi;  // 0070EB71 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070EB78);  // 0070EB73 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070EB78 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070EB7F jnz 0x0070EB9C
        c.edx = c.esp + 0x18u;  // 0070EB81 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070EB85 push edx
        c.eax = c.esp + 0x14u;  // 0070EB86 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070EB8A push eax
        c.ecx = c.esi;  // 0070EB8B mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070EB8D mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070EB91 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070EB9A);  // 0070EB95 call 0x004608A0
        c.eax = R32(c.eax);  // 0070EB9A mov eax, [eax]
    }
    c.ecx = R32(0x8CB9C0u);  // 0070EB9C mov ecx, [0x008CB9C0]
    W32(c.eax + 0xCu, c.ecx);  // 0070EBA2 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070EBA5 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070EBAB lea edx, [esp+0x18]
    c.ebx = 0x8D8968BCu;  // 0070EBAF mov ebx, 0x8D8968BC
    Push(c, c.edx);  // 0070EBB4 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070EBB5 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070EBBB mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070EBBF mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070EBC8);  // 0070EBC3 call 0x004641E0
    c.esi = c.eax;  // 0070EBC8 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070EBCA lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070EBCE push eax
    c.ecx = c.esp + 0x1Cu;  // 0070EBCF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070EBD3 push ecx
    c.ecx = c.esi;  // 0070EBD4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070EBDB);  // 0070EBD6 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070EBDB mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070EBE2 jnz 0x0070EBFF
        c.edx = c.esp + 0x18u;  // 0070EBE4 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070EBE8 push edx
        c.eax = c.esp + 0x14u;  // 0070EBE9 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070EBED push eax
        c.ecx = c.esi;  // 0070EBEE mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070EBF0 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070EBF4 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070EBFD);  // 0070EBF8 call 0x004608A0
        c.eax = R32(c.eax);  // 0070EBFD mov eax, [eax]
    }
    c.ecx = R32(0x8CB9A8u);  // 0070EBFF mov ecx, [0x008CB9A8]
    W32(c.eax + 0xCu, c.ecx);  // 0070EC05 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070EC08 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070EC0E lea edx, [esp+0x18]
    c.ebx = 0x555537BDu;  // 0070EC12 mov ebx, 0x555537BD
    Push(c, c.edx);  // 0070EC17 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070EC18 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070EC1E mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070EC22 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070EC2B);  // 0070EC26 call 0x004641E0
    c.esi = c.eax;  // 0070EC2B mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070EC2D lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070EC31 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070EC32 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070EC36 push ecx
    c.ecx = c.esi;  // 0070EC37 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070EC3E);  // 0070EC39 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070EC3E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070EC45 jnz 0x0070EC62
        c.edx = c.esp + 0x18u;  // 0070EC47 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070EC4B push edx
        c.eax = c.esp + 0x14u;  // 0070EC4C lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070EC50 push eax
        c.ecx = c.esi;  // 0070EC51 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070EC53 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070EC57 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070EC60);  // 0070EC5B call 0x004608A0
        c.eax = R32(c.eax);  // 0070EC60 mov eax, [eax]
    }
    c.ecx = R32(0x8CB984u);  // 0070EC62 mov ecx, [0x008CB984]
    W32(c.eax + 0xCu, c.ecx);  // 0070EC68 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070EC6B mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070EC71 lea edx, [esp+0x18]
    c.ebx = 0x2C6D4BC0u;  // 0070EC75 mov ebx, 0x2C6D4BC0
    Push(c, c.edx);  // 0070EC7A push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070EC7B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070EC81 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070EC85 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070EC8E);  // 0070EC89 call 0x004641E0
    c.esi = c.eax;  // 0070EC8E mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070EC90 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070EC94 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070EC95 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070EC99 push ecx
    c.ecx = c.esi;  // 0070EC9A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070ECA1);  // 0070EC9C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070ECA1 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070ECA8 jnz 0x0070ECC5
        c.edx = c.esp + 0x18u;  // 0070ECAA lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070ECAE push edx
        c.eax = c.esp + 0x14u;  // 0070ECAF lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070ECB3 push eax
        c.ecx = c.esi;  // 0070ECB4 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070ECB6 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070ECBA mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070ECC3);  // 0070ECBE call 0x004608A0
        c.eax = R32(c.eax);  // 0070ECC3 mov eax, [eax]
    }
    c.ecx = R32(0x8CB9B4u);  // 0070ECC5 mov ecx, [0x008CB9B4]
    W32(c.eax + 0xCu, c.ecx);  // 0070ECCB mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070ECCE mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070ECD4 lea edx, [esp+0x18]
    c.ebx = 0x32AA25u;  // 0070ECD8 mov ebx, 0x32AA25
    Push(c, c.edx);  // 0070ECDD push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070ECDE add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070ECE4 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070ECE8 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070ECF1);  // 0070ECEC call 0x004641E0
    c.esi = c.eax;  // 0070ECF1 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070ECF3 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070ECF7 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070ECF8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070ECFC push ecx
    c.ecx = c.esi;  // 0070ECFD mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070ED04);  // 0070ECFF call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070ED04 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070ED0B jnz 0x0070ED28
        c.edx = c.esp + 0x18u;  // 0070ED0D lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070ED11 push edx
        c.eax = c.esp + 0x14u;  // 0070ED12 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070ED16 push eax
        c.ecx = c.esi;  // 0070ED17 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070ED19 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070ED1D mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070ED26);  // 0070ED21 call 0x004608A0
        c.eax = R32(c.eax);  // 0070ED26 mov eax, [eax]
    }
    c.ecx = R32(0x8CB990u);  // 0070ED28 mov ecx, [0x008CB990]
    W32(c.eax + 0xCu, c.ecx);  // 0070ED2E mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070ED31 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070ED37 lea edx, [esp+0x18]
    c.ebx = 0x39D8DD3Cu;  // 0070ED3B mov ebx, 0x39D8DD3C
    Push(c, c.edx);  // 0070ED40 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070ED41 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070ED47 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070ED4B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070ED54);  // 0070ED4F call 0x004641E0
    c.esi = c.eax;  // 0070ED54 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070ED56 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070ED5A push eax
    c.ecx = c.esp + 0x1Cu;  // 0070ED5B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070ED5F push ecx
    c.ecx = c.esi;  // 0070ED60 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070ED67);  // 0070ED62 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070ED67 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070ED6E jnz 0x0070ED9C
        c.edx = c.esp + 0x18u;  // 0070ED70 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070ED74 push edx
        c.eax = c.esp + 0x14u;  // 0070ED75 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070ED79 push eax
        c.ecx = c.esi;  // 0070ED7A mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070ED7C mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070ED80 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070ED89);  // 0070ED84 call 0x004608A0
        c.eax = R32(c.eax);  // 0070ED89 mov eax, [eax]
        c.ecx = R32(0x8CB9CCu);  // 0070ED8B mov ecx, [0x008CB9CC]
        W32(c.eax + 0xCu, c.ecx);  // 0070ED91 mov [eax+0x0C], ecx
        c.edi = Pop(c);  // 0070ED94 pop edi
        c.esi = Pop(c);  // 0070ED95 pop esi
        c.ebp = Pop(c);  // 0070ED96 pop ebp
        c.ebx = Pop(c);  // 0070ED97 pop ebx
        c.esp = c.ebp;  // 0070ED98 mov esp, ebp
        c.ebp = Pop(c);  // 0070ED9A pop ebp
        return Ret(c);  // 0070ED9B ret
    }
    c.edx = R32(0x8CB9CCu);  // 0070ED9C mov edx, [0x008CB9CC]
    c.edi = Pop(c);  // 0070EDA2 pop edi
    W32(c.eax + 0xCu, c.edx);  // 0070EDA3 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 0070EDA6 pop esi
    c.ebp = Pop(c);  // 0070EDA7 pop ebp
    c.ebx = Pop(c);  // 0070EDA8 pop ebx
    c.esp = c.ebp;  // 0070EDA9 mov esp, ebp
    c.ebp = Pop(c);  // 0070EDAB pop ebp
    return Ret(c);  // 0070EDAC ret
}

// BroLvl_mons1_RegisterGmcTruckAnims (0070EDB0): calls StringMap_Index_PROLOGUE_461120 ("gmctruck"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2
void BroLvl_mons1_RegisterGmcTruckAnims(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0070EDB0 sub esp, 0x10
    c.ecx = R32(0x921FDCu);  // 0070EDB3 mov ecx, [0x00921FDC]
    Push(c, c.esi);  // 0070EDB9 push esi
    Push(c, 0x7F659Cu);  // 0070EDBA push 0x7F659C
    c.eax = c.esp + 0x8u;  // 0070EDBF lea eax, [esp+0x08]
    Push(c, c.eax);  // 0070EDC3 push eax
    c.ecx = c.ecx + 0x238u;  // 0070EDC4 add ecx, 0x238
    W32(c.esp + 0xCu, 0x778D80Bu);  // 0070EDCA mov dword ptr [esp+0x0C], 0x778D80B
    CallAt(c, 0x00461120, 0x0070EDD7);  // 0070EDD2 call 0x00461120
    c.ecx = c.eax;  // 0070EDD7 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070EDDE);  // 0070EDD9 call 0x0011DD20
    c.ecx = c.esp + 0x4u;  // 0070EDDE lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0070EDE2 push ecx
    c.ecx = R32(0x921FDCu);  // 0070EDE3 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x19Cu;  // 0070EDE9 add ecx, 0x19C
    W32(c.esp + 0x10u, 0xB737B0FCu);  // 0070EDEF mov dword ptr [esp+0x10], 0xB737B0FC
    W32(c.esp + 0x8u, 0x778D80Bu);  // 0070EDF7 mov dword ptr [esp+0x08], 0x778D80B
    CallAt(c, 0x004641E0, 0x0070EE04);  // 0070EDFF call 0x004641E0
    c.esi = c.eax;  // 0070EE04 mov esi, eax
    c.edx = c.esp + 0xCu;  // 0070EE06 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0070EE0A push edx
    c.eax = c.esp + 0x8u;  // 0070EE0B lea eax, [esp+0x08]
    Push(c, c.eax);  // 0070EE0F push eax
    c.ecx = c.esi;  // 0070EE10 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070EE17);  // 0070EE12 call 0x0045E6D0
    c.eax = R32(c.esp + 0x4u);  // 0070EE17 mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070EE1E jnz 0x0070EE43
        c.ecx = c.esp + 0xCu;  // 0070EE20 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0070EE24 push ecx
        c.edx = c.esp + 0x8u;  // 0070EE25 lea edx, [esp+0x08]
        Push(c, c.edx);  // 0070EE29 push edx
        c.ecx = c.esi;  // 0070EE2A mov ecx, esi
        W32(c.esp + 0x14u, 0xB737B0FCu);  // 0070EE2C mov dword ptr [esp+0x14], 0xB737B0FC
        W32(c.esp + 0x18u, 0x0u);  // 0070EE34 mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x0070EE41);  // 0070EE3C call 0x004608A0
        c.eax = R32(c.eax);  // 0070EE41 mov eax, [eax]
    }
    c.ecx = R32(0x8CB7F8u);  // 0070EE43 mov ecx, [0x008CB7F8]
    W32(c.eax + 0xCu, c.ecx);  // 0070EE49 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070EE4C mov ecx, [0x00921FDC]
    c.edx = c.esp + 0xCu;  // 0070EE52 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0070EE56 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070EE57 add ecx, 0x19C
    W32(c.esp + 0x8u, 0x351DE5u);  // 0070EE5D mov dword ptr [esp+0x08], 0x351DE5
    W32(c.esp + 0x10u, 0x778D80Bu);  // 0070EE65 mov dword ptr [esp+0x10], 0x778D80B
    CallAt(c, 0x004641E0, 0x0070EE72);  // 0070EE6D call 0x004641E0
    c.esi = c.eax;  // 0070EE72 mov esi, eax
    c.eax = c.esp + 0x4u;  // 0070EE74 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0070EE78 push eax
    c.ecx = c.esp + 0x10u;  // 0070EE79 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070EE7D push ecx
    c.ecx = c.esi;  // 0070EE7E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070EE85);  // 0070EE80 call 0x0045E6D0
    c.eax = R32(c.esp + 0xCu);  // 0070EE85 mov eax, [esp+0x0C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070EE8C jnz 0x0070EEBF
        c.edx = c.esp + 0xCu;  // 0070EE8E lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0070EE92 push edx
        c.eax = c.esp + 0x8u;  // 0070EE93 lea eax, [esp+0x08]
        Push(c, c.eax);  // 0070EE97 push eax
        c.ecx = c.esi;  // 0070EE98 mov ecx, esi
        W32(c.esp + 0x14u, 0x351DE5u);  // 0070EE9A mov dword ptr [esp+0x14], 0x351DE5
        W32(c.esp + 0x18u, 0x0u);  // 0070EEA2 mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x0070EEAF);  // 0070EEAA call 0x004608A0
        c.eax = R32(c.eax);  // 0070EEAF mov eax, [eax]
        c.ecx = R32(0x8CB804u);  // 0070EEB1 mov ecx, [0x008CB804]
        W32(c.eax + 0xCu, c.ecx);  // 0070EEB7 mov [eax+0x0C], ecx
        c.esi = Pop(c);  // 0070EEBA pop esi
        c.esp = c.esp + 0x10u;  // 0070EEBB add esp, 0x10
        return Ret(c);  // 0070EEBE ret
    }
    c.edx = R32(0x8CB804u);  // 0070EEBF mov edx, [0x008CB804]
    W32(c.eax + 0xCu, c.edx);  // 0070EEC5 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 0070EEC8 pop esi
    c.esp = c.esp + 0x10u;  // 0070EEC9 add esp, 0x10
    return Ret(c);  // 0070EECC ret
}

// BroLvl_mons1_KeyTableCrashCheck (00719C70): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_TerminateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_TerminateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_GetCurrentThreadHandle, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_GetCurrentThreadHandle, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's GScr_SetAnimKnobAll, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's GScr_SetAnimKnobAll, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's GScr_SetAnimKnobAll, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's GScr_SetAnimKnobAll, ScrIface_NotifyName ("crash"); in an SEH frame, its script strings released
void BroLvl_mons1_KeyTableCrashCheck(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00719C70 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00719C76 push 0xFFFFFFFF
    Push(c, 0x3634DAu);  // 00719C78 push 0x3634DA
    Push(c, c.eax);  // 00719C7D push eax
    W32(c.fs_base, c.esp);  // 00719C7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00719C85 sub esp, 0x08
    Push(c, c.esi);  // 00719C88 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 00719C89 mov esi, [esp+0x1C]
    Push(c, c.edi);  // 00719C8D push edi
    Push(c, c.esi);  // 00719C8E push esi
    CallAt(c, 0x0011DB20, 0x00719C94);  // 00719C8F call 0x0011DB20
    c.edi = c.eax;  // 00719C94 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00719C96 add esp, 0x04
    if (c.edi == 0) {  // 00719C9B jnz 0x00719CA2
        c.edi = 0x922E94u;  // 00719C9D mov edi, 0x922E94
    }
    Push(c, 0x4FCF92F3u);  // 00719CA2 push 0x4FCF92F3
    c.ecx = c.edi;  // 00719CA7 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00719CAE);  // 00719CA9 call 0x0011DB70
    if (c.eax == 0) {  // 00719CB0 jnz 0x00719CBF
        Push(c, c.eax);  // 00719CB2 push eax
        Push(c, 0x4FCF92F3u);  // 00719CB3 push 0x4FCF92F3
        c.ecx = c.edi;  // 00719CB8 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00719CBF);  // 00719CBA call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00719CBF mov eax, [eax]
    Push(c, c.eax);  // 00719CC1 push eax
    CallAt(c, R32(0x9221A0u), 0x00719CC8);  // 00719CC2 call [0x009221A0]
    Push(c, c.esi);  // 00719CC8 push esi
    CallAt(c, 0x0011DB20, 0x00719CCE);  // 00719CC9 call 0x0011DB20
    c.edi = c.eax;  // 00719CCE mov edi, eax
    c.esp = c.esp + 0x8u;  // 00719CD0 add esp, 0x08
    if (c.edi == 0) {  // 00719CD5 jnz 0x00719CDC
        c.edi = 0x922E94u;  // 00719CD7 mov edi, 0x922E94
    }
    Push(c, 0xB8B83CDCu);  // 00719CDC push 0xB8B83CDC
    c.ecx = c.edi;  // 00719CE1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00719CE8);  // 00719CE3 call 0x0011DB70
    if (c.eax == 0) {  // 00719CEA jnz 0x00719CF9
        Push(c, c.eax);  // 00719CEC push eax
        Push(c, 0xB8B83CDCu);  // 00719CED push 0xB8B83CDC
        c.ecx = c.edi;  // 00719CF2 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00719CF9);  // 00719CF4 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00719CF9 mov eax, [eax]
    Push(c, c.eax);  // 00719CFB push eax
    CallAt(c, R32(0x9221A0u), 0x00719D02);  // 00719CFC call [0x009221A0]
    Push(c, c.esi);  // 00719D02 push esi
    CallAt(c, 0x0011DB20, 0x00719D08);  // 00719D03 call 0x0011DB20
    c.edi = c.eax;  // 00719D08 mov edi, eax
    c.esp = c.esp + 0x8u;  // 00719D0A add esp, 0x08
    if (c.edi == 0) {  // 00719D0F jnz 0x00719D16
        c.edi = 0x922E94u;  // 00719D11 mov edi, 0x922E94
    }
    Push(c, c.ebx);  // 00719D16 push ebx
    Push(c, 0x4FCF92F3u);  // 00719D17 push 0x4FCF92F3
    c.ecx = c.edi;  // 00719D1C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00719D23);  // 00719D1E call 0x0011DB70
    c.ebx = c.eax;  // 00719D23 mov ebx, eax
    if (c.ebx == 0) {  // 00719D27 jnz 0x00719D38
        Push(c, c.eax);  // 00719D29 push eax
        Push(c, 0x4FCF92F3u);  // 00719D2A push 0x4FCF92F3
        c.ecx = c.edi;  // 00719D2F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00719D36);  // 00719D31 call 0x0011EA10
        c.ebx = c.eax;  // 00719D36 mov ebx, eax
    }
    CallAt(c, R32(0x92219Cu), 0x00719D3E);  // 00719D38 call [0x0092219C]
    Push(c, c.esi);  // 00719D3E push esi
    W32(c.ebx, c.eax);  // 00719D3F mov [ebx], eax
    CallAt(c, 0x0011DB20, 0x00719D46);  // 00719D41 call 0x0011DB20
    c.ebx = c.eax;  // 00719D46 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00719D48 add esp, 0x04
    if (c.ebx == 0) {  // 00719D4D jnz 0x00719D54
        c.ebx = 0x922E94u;  // 00719D4F mov ebx, 0x922E94
    }
    Push(c, 0xB8B83CDCu);  // 00719D54 push 0xB8B83CDC
    c.ecx = c.ebx;  // 00719D59 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x00719D60);  // 00719D5B call 0x0011DB70
    c.edi = c.eax;  // 00719D60 mov edi, eax
    if (c.edi == 0) {  // 00719D64 jnz 0x00719D75
        Push(c, c.eax);  // 00719D66 push eax
        Push(c, 0xB8B83CDCu);  // 00719D67 push 0xB8B83CDC
        c.ecx = c.ebx;  // 00719D6C mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x00719D73);  // 00719D6E call 0x0011EA10
        c.edi = c.eax;  // 00719D73 mov edi, eax
    }
    CallAt(c, R32(0x92219Cu), 0x00719D7B);  // 00719D75 call [0x0092219C]
    W32(c.edi, c.eax);  // 00719D7B mov [edi], eax
    c.eax = c.esp + 0xCu;  // 00719D7D lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00719D81 push eax
    c.ecx = c.esp + 0x28u;  // 00719D82 lea ecx, [esp+0x28]
    CallAt(c, 0x0011A170, 0x00719D8B);  // 00719D86 call 0x0011A170
    Push(c, c.eax);  // 00719D8B push eax
    c.ecx = c.esp + 0x14u;  // 00719D8C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00719D90 push ecx
    W32(c.esp + 0x24u, 0x0u);  // 00719D91 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D8B0, 0x00719D9E);  // 00719D99 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00719D9E mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00719DA4 add esp, 0x08
    Push(c, c.eax);  // 00719DA7 push eax
    c.ecx = c.ecx + 0x238u;  // 00719DA8 add ecx, 0x238
    CallAt(c, 0x00461120, 0x00719DB3);  // 00719DAE call 0x00461120
    Push(c, c.eax);  // 00719DB3 push eax
    Push(c, c.esi);  // 00719DB4 push esi
    CallAt(c, R32(0x9225F0u), 0x00719DBB);  // 00719DB5 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00719DBB add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00719DBE lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00719DC2 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00719DCF);  // 00719DCA call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 00719DCF mov eax, [esp+0x28]
    ua = c.eax; ub = 0x7u;
    c.ebx = Pop(c);  // 00719DD6 pop ebx
    if (ua > ub) goto loc_00719FBA;  // 00719DD7 jnbe 0x00719FBA
    switch (R32(c.eax * 4 + 0x719FCCu)) {  // 00719DDD jmp [eax*4+0x719FCC]
    case 0x719DE4u: goto loc_00719DE4;
    case 0x719DFBu: goto loc_00719DFB;
    case 0x719E63u: goto loc_00719E63;
    case 0x719E70u: goto loc_00719E70;
    case 0x719E7Au: goto loc_00719E7A;
    case 0x719E84u: goto loc_00719E84;
    case 0x719EECu: goto loc_00719EEC;
    case 0x719F54u: goto loc_00719F54;
    default: return Jump(c, R32(c.eax * 4 + 0x719FCCu));
    }
loc_00719DE4:
    c.edx = c.esp + 0x20u;  // 00719DE4 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00719DE8 push edx
    c.eax = c.esp + 0x28u;  // 00719DE9 lea eax, [esp+0x28]
    W32(c.esp + 0x24u, 0x58DBAE78u);  // 00719DED mov dword ptr [esp+0x24], 0x58DBAE78
    Push(c, c.eax);  // 00719DF5 push eax
    goto loc_00719EFE;  // 00719DF6 jmp 0x00719EFE
loc_00719DFB:
    W32(c.esp + 0x20u, 0x8D62D3B1u);  // 00719DFB mov dword ptr [esp+0x20], 0x8D62D3B1
loc_00719E03:
    c.eax = c.esp + 0x20u;  // 00719E03 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00719E07 push eax
    c.ecx = c.esp + 0x28u;  // 00719E08 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00719E0C push ecx
    c.ecx = R32(0x921FDCu);  // 00719E0D mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x19Cu;  // 00719E13 add ecx, 0x19C
    W32(c.esp + 0x2Cu, 0x1C0EBu);  // 00719E19 mov dword ptr [esp+0x2C], 0x1C0EB
    CallAt(c, 0x004641E0, 0x00719E26);  // 00719E21 call 0x004641E0
    c.ecx = c.eax;  // 00719E26 mov ecx, eax
    CallAt(c, 0x00461030, 0x00719E2D);  // 00719E28 call 0x00461030
    c.edx = R32(0x8CB978u);  // 00719E2D mov edx, [0x008CB978]
    c.eax = R32(c.eax);  // 00719E33 mov eax, [eax]
    Push(c, 0x1u);  // 00719E35 push 0x01
    Push(c, 0x3F800000u);  // 00719E37 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 00719E3C push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 00719E41 push 0x3F800000
    Push(c, c.edx);  // 00719E46 push edx
    Push(c, c.eax);  // 00719E47 push eax
    Push(c, c.esi);  // 00719E48 push esi
    CallAt(c, R32(0x9225C8u), 0x00719E4F);  // 00719E49 call [0x009225C8]
    c.esp = c.esp + 0x1Cu;  // 00719E4F add esp, 0x1C
    c.edi = Pop(c);  // 00719E52 pop edi
    c.esi = Pop(c);  // 00719E53 pop esi
    c.ecx = R32(c.esp + 0x8u);  // 00719E54 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00719E58 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00719E5F add esp, 0x14
    return Ret(c);  // 00719E62 ret
loc_00719E63:
    W32(c.esp + 0x20u, 0xDB2B6D68u);  // 00719E63 mov dword ptr [esp+0x20], 0xDB2B6D68
    goto loc_00719EF4;  // 00719E6B jmp 0x00719EF4
loc_00719E70:
    W32(c.esp + 0x20u, 0x8D8968BCu);  // 00719E70 mov dword ptr [esp+0x20], 0x8D8968BC
    goto loc_00719E03;  // 00719E78 jmp 0x00719E03
loc_00719E7A:
    W32(c.esp + 0x20u, 0x555537BDu);  // 00719E7A mov dword ptr [esp+0x20], 0x555537BD
    goto loc_00719EF4;  // 00719E82 jmp 0x00719EF4
loc_00719E84:
    c.eax = c.esp + 0x20u;  // 00719E84 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00719E88 push eax
    c.ecx = c.esp + 0x28u;  // 00719E89 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00719E8D push ecx
    c.ecx = R32(0x921FDCu);  // 00719E8E mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x19Cu;  // 00719E94 add ecx, 0x19C
    W32(c.esp + 0x28u, 0x2C6D4BC0u);  // 00719E9A mov dword ptr [esp+0x28], 0x2C6D4BC0
    W32(c.esp + 0x2Cu, 0x1C0EBu);  // 00719EA2 mov dword ptr [esp+0x2C], 0x1C0EB
    CallAt(c, 0x004641E0, 0x00719EAF);  // 00719EAA call 0x004641E0
    c.ecx = c.eax;  // 00719EAF mov ecx, eax
    CallAt(c, 0x00461030, 0x00719EB6);  // 00719EB1 call 0x00461030
    c.edx = R32(0x8CB978u);  // 00719EB6 mov edx, [0x008CB978]
    c.eax = R32(c.eax);  // 00719EBC mov eax, [eax]
    Push(c, 0x1u);  // 00719EBE push 0x01
    Push(c, 0x3F800000u);  // 00719EC0 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 00719EC5 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 00719ECA push 0x3F800000
    Push(c, c.edx);  // 00719ECF push edx
    Push(c, c.eax);  // 00719ED0 push eax
    Push(c, c.esi);  // 00719ED1 push esi
    CallAt(c, R32(0x9225C8u), 0x00719ED8);  // 00719ED2 call [0x009225C8]
    c.esp = c.esp + 0x1Cu;  // 00719ED8 add esp, 0x1C
    c.edi = Pop(c);  // 00719EDB pop edi
    c.esi = Pop(c);  // 00719EDC pop esi
    c.ecx = R32(c.esp + 0x8u);  // 00719EDD mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00719EE1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00719EE8 add esp, 0x14
    return Ret(c);  // 00719EEB ret
loc_00719EEC:
    W32(c.esp + 0x20u, 0x32AA25u);  // 00719EEC mov dword ptr [esp+0x20], 0x32AA25
loc_00719EF4:
    c.ecx = c.esp + 0x20u;  // 00719EF4 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00719EF8 push ecx
    c.edx = c.esp + 0x28u;  // 00719EF9 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00719EFD push edx
loc_00719EFE:
    c.ecx = R32(0x921FDCu);  // 00719EFE mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x19Cu;  // 00719F04 add ecx, 0x19C
    W32(c.esp + 0x2Cu, 0x1C0EBu);  // 00719F0A mov dword ptr [esp+0x2C], 0x1C0EB
    CallAt(c, 0x004641E0, 0x00719F17);  // 00719F12 call 0x004641E0
    c.ecx = c.eax;  // 00719F17 mov ecx, eax
    CallAt(c, 0x00461030, 0x00719F1E);  // 00719F19 call 0x00461030
    c.ecx = R32(0x8CB978u);  // 00719F1E mov ecx, [0x008CB978]
    c.edx = R32(c.eax);  // 00719F24 mov edx, [eax]
    Push(c, 0x1u);  // 00719F26 push 0x01
    Push(c, 0x3F800000u);  // 00719F28 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 00719F2D push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 00719F32 push 0x3F800000
    Push(c, c.ecx);  // 00719F37 push ecx
    Push(c, c.edx);  // 00719F38 push edx
    Push(c, c.esi);  // 00719F39 push esi
    CallAt(c, R32(0x9225C8u), 0x00719F40);  // 00719F3A call [0x009225C8]
    c.esp = c.esp + 0x1Cu;  // 00719F40 add esp, 0x1C
    c.edi = Pop(c);  // 00719F43 pop edi
    c.esi = Pop(c);  // 00719F44 pop esi
    c.ecx = R32(c.esp + 0x8u);  // 00719F45 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00719F49 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00719F50 add esp, 0x14
    return Ret(c);  // 00719F53 ret
loc_00719F54:
    c.eax = c.esp + 0x24u;  // 00719F54 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00719F58 push eax
    c.ecx = c.esp + 0xCu;  // 00719F59 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00719F5D push ecx
    c.ecx = R32(0x921FDCu);  // 00719F5E mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x19Cu;  // 00719F64 add ecx, 0x19C
    W32(c.esp + 0x2Cu, 0x39D8DD3Cu);  // 00719F6A mov dword ptr [esp+0x2C], 0x39D8DD3C
    W32(c.esp + 0x10u, 0x1C0EBu);  // 00719F72 mov dword ptr [esp+0x10], 0x1C0EB
    CallAt(c, 0x004641E0, 0x00719F7F);  // 00719F7A call 0x004641E0
    c.ecx = c.eax;  // 00719F7F mov ecx, eax
    CallAt(c, 0x00461030, 0x00719F86);  // 00719F81 call 0x00461030
    c.edx = R32(0x8CB978u);  // 00719F86 mov edx, [0x008CB978]
    c.eax = R32(c.eax);  // 00719F8C mov eax, [eax]
    Push(c, 0x1u);  // 00719F8E push 0x01
    Push(c, 0x3F800000u);  // 00719F90 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 00719F95 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 00719F9A push 0x3F800000
    Push(c, c.edx);  // 00719F9F push edx
    Push(c, c.eax);  // 00719FA0 push eax
    Push(c, c.esi);  // 00719FA1 push esi
    CallAt(c, R32(0x9225C8u), 0x00719FA8);  // 00719FA2 call [0x009225C8]
    c.ecx = c.esp + 0x3Cu;  // 00719FA8 lea ecx, [esp+0x3C]
    Push(c, 0x837BECu);  // 00719FAC push 0x837BEC
    Push(c, c.ecx);  // 00719FB1 push ecx
    CallAt(c, 0x0011A780, 0x00719FB7);  // 00719FB2 call 0x0011A780
    c.esp = c.esp + 0x24u;  // 00719FB7 add esp, 0x24
loc_00719FBA:
    c.ecx = R32(c.esp + 0x10u);  // 00719FBA mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00719FBE pop edi
    c.esi = Pop(c);  // 00719FBF pop esi
    W32(c.fs_base, c.ecx);  // 00719FC0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00719FC7 add esp, 0x14
    return Ret(c);  // 00719FCA ret
}

// BroLvl_mons1_DeathEndKeyTableB (0071A2E0): calls Scr_EndOnString ("death"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_TerminateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_TerminateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_GetCurrentThreadHandle, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_GetCurrentThreadHandle, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's GScr_SetFlaggedAnimKnobAll
void BroLvl_mons1_DeathEndKeyTableB(X86Context& c) {
    Push(c, c.ebx);  // 0071A2E0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0071A2E1 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 0071A2E5 push esi
    Push(c, c.edi);  // 0071A2E6 push edi
    Push(c, 0x831F60u);  // 0071A2E7 push 0x831F60
    Push(c, c.ecx);  // 0071A2EC push ecx
    c.eax = c.esp;  // 0071A2ED mov eax, esp
    W32(c.eax, c.ebx);  // 0071A2EF mov [eax], ebx
    CallAt(c, 0x0011D930, 0x0071A2F6);  // 0071A2F1 call 0x0011D930
    Push(c, c.ebx);  // 0071A2F6 push ebx
    CallAt(c, 0x0011DB20, 0x0071A2FC);  // 0071A2F7 call 0x0011DB20
    c.esi = c.eax;  // 0071A2FC mov esi, eax
    c.esp = c.esp + 0xCu;  // 0071A2FE add esp, 0x0C
    if (c.esi == 0) {  // 0071A303 jnz 0x0071A30A
        c.esi = 0x922E94u;  // 0071A305 mov esi, 0x922E94
    }
    Push(c, 0x4FCF92F3u);  // 0071A30A push 0x4FCF92F3
    c.ecx = c.esi;  // 0071A30F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0071A316);  // 0071A311 call 0x0011DB70
    if (c.eax == 0) {  // 0071A318 jnz 0x0071A327
        Push(c, c.eax);  // 0071A31A push eax
        Push(c, 0x4FCF92F3u);  // 0071A31B push 0x4FCF92F3
        c.ecx = c.esi;  // 0071A320 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0071A327);  // 0071A322 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0071A327 mov eax, [eax]
    Push(c, c.eax);  // 0071A329 push eax
    CallAt(c, R32(0x9221A0u), 0x0071A330);  // 0071A32A call [0x009221A0]
    Push(c, c.ebx);  // 0071A330 push ebx
    CallAt(c, 0x0011DB20, 0x0071A336);  // 0071A331 call 0x0011DB20
    c.esi = c.eax;  // 0071A336 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0071A338 add esp, 0x08
    if (c.esi == 0) {  // 0071A33D jnz 0x0071A344
        c.esi = 0x922E94u;  // 0071A33F mov esi, 0x922E94
    }
    Push(c, 0xB8B83CDCu);  // 0071A344 push 0xB8B83CDC
    c.ecx = c.esi;  // 0071A349 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0071A350);  // 0071A34B call 0x0011DB70
    if (c.eax == 0) {  // 0071A352 jnz 0x0071A361
        Push(c, c.eax);  // 0071A354 push eax
        Push(c, 0xB8B83CDCu);  // 0071A355 push 0xB8B83CDC
        c.ecx = c.esi;  // 0071A35A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0071A361);  // 0071A35C call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 0071A361 mov ecx, [eax]
    Push(c, c.ecx);  // 0071A363 push ecx
    CallAt(c, R32(0x9221A0u), 0x0071A36A);  // 0071A364 call [0x009221A0]
    Push(c, c.ebx);  // 0071A36A push ebx
    CallAt(c, 0x0011DB20, 0x0071A370);  // 0071A36B call 0x0011DB20
    c.esi = c.eax;  // 0071A370 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0071A372 add esp, 0x08
    if (c.esi == 0) {  // 0071A377 jnz 0x0071A37E
        c.esi = 0x922E94u;  // 0071A379 mov esi, 0x922E94
    }
    Push(c, 0x4FCF92F3u);  // 0071A37E push 0x4FCF92F3
    c.ecx = c.esi;  // 0071A383 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0071A38A);  // 0071A385 call 0x0011DB70
    c.edi = c.eax;  // 0071A38A mov edi, eax
    if (c.edi == 0) {  // 0071A38E jnz 0x0071A39F
        Push(c, c.eax);  // 0071A390 push eax
        Push(c, 0x4FCF92F3u);  // 0071A391 push 0x4FCF92F3
        c.ecx = c.esi;  // 0071A396 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0071A39D);  // 0071A398 call 0x0011EA10
        c.edi = c.eax;  // 0071A39D mov edi, eax
    }
    CallAt(c, R32(0x92219Cu), 0x0071A3A5);  // 0071A39F call [0x0092219C]
    Push(c, c.ebx);  // 0071A3A5 push ebx
    W32(c.edi, c.eax);  // 0071A3A6 mov [edi], eax
    CallAt(c, 0x0011DB20, 0x0071A3AD);  // 0071A3A8 call 0x0011DB20
    c.esi = c.eax;  // 0071A3AD mov esi, eax
    c.esp = c.esp + 0x4u;  // 0071A3AF add esp, 0x04
    if (c.esi == 0) {  // 0071A3B4 jnz 0x0071A3BB
        c.esi = 0x922E94u;  // 0071A3B6 mov esi, 0x922E94
    }
    Push(c, 0xB8B83CDCu);  // 0071A3BB push 0xB8B83CDC
    c.ecx = c.esi;  // 0071A3C0 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0071A3C7);  // 0071A3C2 call 0x0011DB70
    c.edi = c.eax;  // 0071A3C7 mov edi, eax
    if (c.edi == 0) {  // 0071A3CB jnz 0x0071A3DC
        Push(c, c.eax);  // 0071A3CD push eax
        Push(c, 0xB8B83CDCu);  // 0071A3CE push 0xB8B83CDC
        c.ecx = c.esi;  // 0071A3D3 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0071A3DA);  // 0071A3D5 call 0x0011EA10
        c.edi = c.eax;  // 0071A3DA mov edi, eax
    }
    CallAt(c, R32(0x92219Cu), 0x0071A3E2);  // 0071A3DC call [0x0092219C]
    W32(c.edi, c.eax);  // 0071A3E2 mov [edi], eax
    c.eax = R32(c.esp + 0x14u);  // 0071A3E4 mov eax, [esp+0x14]
    if (c.eax == 0) {  // 0071A3EA jnz 0x0071A448
        c.ecx = R32(0x921FDCu);  // 0071A3EC mov ecx, [0x00921FDC]
        c.edx = c.esp + 0x10u;  // 0071A3F2 lea edx, [esp+0x10]
        Push(c, c.edx);  // 0071A3F6 push edx
        c.eax = c.esp + 0x18u;  // 0071A3F7 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0071A3FB push eax
        c.ecx = c.ecx + 0x19Cu;  // 0071A3FC add ecx, 0x19C
        W32(c.esp + 0x18u, 0xB737B0FCu);  // 0071A402 mov dword ptr [esp+0x18], 0xB737B0FC
        W32(c.esp + 0x1Cu, 0x778D80Bu);  // 0071A40A mov dword ptr [esp+0x1C], 0x778D80B
        CallAt(c, 0x004641E0, 0x0071A417);  // 0071A412 call 0x004641E0
        c.ecx = c.eax;  // 0071A417 mov ecx, eax
        CallAt(c, 0x00461030, 0x0071A41E);  // 0071A419 call 0x00461030
        c.ecx = R32(0x8CB810u);  // 0071A41E mov ecx, [0x008CB810]
        c.edx = R32(c.eax);  // 0071A424 mov edx, [eax]
        Push(c, 0x1u);  // 0071A426 push 0x01
        Push(c, 0x3F800000u);  // 0071A428 push 0x3F800000
        Push(c, 0x3E4CCCCDu);  // 0071A42D push 0x3E4CCCCD
        Push(c, 0x3F800000u);  // 0071A432 push 0x3F800000
        Push(c, c.ecx);  // 0071A437 push ecx
        Push(c, c.edx);  // 0071A438 push edx
        Push(c, 0x83C3B286u);  // 0071A439 push 0x83C3B286
        Push(c, c.ebx);  // 0071A43E push ebx
        CallAt(c, R32(0x9225E4u), 0x0071A445);  // 0071A43F call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 0071A445 add esp, 0x20
    }
    c.edi = Pop(c);  // 0071A448 pop edi
    c.esi = Pop(c);  // 0071A449 pop esi
    c.ebx = Pop(c);  // 0071A44A pop ebx
    return Ret(c);  // 0071A44B ret
}

// BroLvl_mons1_InitDronesAndIntro (0071D7D0): calls 0x709C20, 0x70AD70, 0x70A3D0, 0x70B8C0, 0x70BF50, 0x70C990, 0x70D310, 0x70D3C0, 0x70D470, 0x70D650, BroLvl_mons1_InitDialogue, 0x709530, HashMap_Index_PROLOGUE_464110 ("MON_E05L10_KEL_HereTheyCo"), StringMap_Index_PROLOGUE_461120, BroLvl_mons1_InitDialogue_2, StringMap_Index_PROLOGUE_461120 ("mons1_wounded"), StringMap_Index_PROLOGUE_461120 ("mons1_drone_intro"), 0x709A30, 0x709B90, BroLvl_mons1_SetupDrones_2, BroLvl_mons1_SetupDrones, 0x70E220, 0x70EA40, 0x70EDB0, 0x70EED0, 0x70EF80, StringMap_Index_PROLOGUE_461120 ("MONS1_river")
void BroLvl_mons1_InitDronesAndIntro(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 0071D7D0 sub esp, 0x08
    CallAt(c, 0x00709C20, 0x0071D7D8);  // 0071D7D3 call 0x00709C20
    CallAt(c, 0x0070AD70, 0x0071D7DD);  // 0071D7D8 call 0x0070AD70
    CallAt(c, 0x0070A3D0, 0x0071D7E2);  // 0071D7DD call 0x0070A3D0
    CallAt(c, 0x0070B8C0, 0x0071D7E7);  // 0071D7E2 call 0x0070B8C0
    CallAt(c, 0x0070BF50, 0x0071D7EC);  // 0071D7E7 call 0x0070BF50
    CallAt(c, 0x0070C990, 0x0071D7F1);  // 0071D7EC call 0x0070C990
    CallAt(c, 0x0070D310, 0x0071D7F6);  // 0071D7F1 call 0x0070D310
    CallAt(c, 0x0070D3C0, 0x0071D7FB);  // 0071D7F6 call 0x0070D3C0
    CallAt(c, 0x0070D470, 0x0071D800);  // 0071D7FB call 0x0070D470
    CallAt(c, 0x0070D650, 0x0071D805);  // 0071D800 call 0x0070D650
    CallAt(c, 0x00708F00, 0x0071D80A);  // 0071D805 call 0x00708F00
    CallAt(c, 0x00709530, 0x0071D80F);  // 0071D80A call 0x00709530
    Push(c, 0x81C554u);  // 0071D80F push 0x81C554
    c.eax = c.esp + 0x4u;  // 0071D814 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0071D818 push eax
    c.ecx = c.esp + 0xCu;  // 0071D819 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0071D81D push ecx
    c.ecx = R32(0x921FDCu);  // 0071D81E mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x124u;  // 0071D824 add ecx, 0x124
    W32(c.esp + 0xCu, 0xFA4F77A1u);  // 0071D82A mov dword ptr [esp+0x0C], 0xFA4F77A1
    W32(c.esp + 0x10u, 0x6833DF9u);  // 0071D832 mov dword ptr [esp+0x10], 0x6833DF9
    CallAt(c, 0x00464110, 0x0071D83F);  // 0071D83A call 0x00464110
    c.ecx = c.eax;  // 0071D83F mov ecx, eax
    CallAt(c, 0x00461120, 0x0071D846);  // 0071D841 call 0x00461120
    c.ecx = c.eax;  // 0071D846 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0071D84D);  // 0071D848 call 0x0011DD20
    CallAt(c, 0x007098D0, 0x0071D852);  // 0071D84D call 0x007098D0
    c.ecx = R32(0x921FDCu);  // 0071D852 mov ecx, [0x00921FDC]
    Push(c, 0x81BBACu);  // 0071D858 push 0x81BBAC
    c.edx = c.esp + 0x8u;  // 0071D85D lea edx, [esp+0x08]
    Push(c, c.edx);  // 0071D861 push edx
    c.ecx = c.ecx + 0x238u;  // 0071D862 add ecx, 0x238
    W32(c.esp + 0xCu, 0x2827C24Au);  // 0071D868 mov dword ptr [esp+0x0C], 0x2827C24A
    CallAt(c, 0x00461120, 0x0071D875);  // 0071D870 call 0x00461120
    c.ecx = c.eax;  // 0071D875 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0071D87C);  // 0071D877 call 0x0011DD20
    c.ecx = R32(0x921FDCu);  // 0071D87C mov ecx, [0x00921FDC]
    Push(c, 0x81BB98u);  // 0071D882 push 0x81BB98
    c.eax = c.esp + 0x8u;  // 0071D887 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0071D88B push eax
    c.ecx = c.ecx + 0x238u;  // 0071D88C add ecx, 0x238
    W32(c.esp + 0xCu, 0xF938F246u);  // 0071D892 mov dword ptr [esp+0x0C], 0xF938F246
    CallAt(c, 0x00461120, 0x0071D89F);  // 0071D89A call 0x00461120
    c.ecx = c.eax;  // 0071D89F mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0071D8A6);  // 0071D8A1 call 0x0011DD20
    CallAt(c, 0x00709A30, 0x0071D8AB);  // 0071D8A6 call 0x00709A30
    CallAt(c, 0x00709B90, 0x0071D8B0);  // 0071D8AB call 0x00709B90
    CallAt(c, 0x0070D7D0, 0x0071D8B5);  // 0071D8B0 call 0x0070D7D0
    CallAt(c, 0x0070DE00, 0x0071D8BA);  // 0071D8B5 call 0x0070DE00
    CallAt(c, 0x0070E220, 0x0071D8BF);  // 0071D8BA call 0x0070E220
    CallAt(c, 0x0070EA40, 0x0071D8C4);  // 0071D8BF call 0x0070EA40
    CallAt(c, 0x0070EDB0, 0x0071D8C9);  // 0071D8C4 call 0x0070EDB0
    CallAt(c, 0x0070EED0, 0x0071D8CE);  // 0071D8C9 call 0x0070EED0
    CallAt(c, 0x0070EF80, 0x0071D8D3);  // 0071D8CE call 0x0070EF80
    Push(c, 0x81C7E4u);  // 0071D8D3 push 0x81C7E4
    c.ecx = c.esp + 0x8u;  // 0071D8D8 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0071D8DC push ecx
    c.ecx = R32(0x921FDCu);  // 0071D8DD mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x8B4u;  // 0071D8E3 add ecx, 0x8B4
    W32(c.esp + 0xCu, 0xA1C99B39u);  // 0071D8E9 mov dword ptr [esp+0x0C], 0xA1C99B39
    CallAt(c, 0x00461120, 0x0071D8F6);  // 0071D8F1 call 0x00461120
    c.ecx = c.eax;  // 0071D8F6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0071D8FD);  // 0071D8F8 call 0x0011DD20
    c.esp = c.esp + 0x8u;  // 0071D8FD add esp, 0x08
    return Ret(c);  // 0071D900 ret
}

// BroLvl_mons1_TurnLeftTriggers (00720550): calls Scr_GetEntArray ("turn_left"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_GetEntArray ("turn_right"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; sets the level object's byte +0x34; threads of BroLvl_mons1_JeepsCrash; in an SEH frame, its script strings released
void BroLvl_mons1_TurnLeftTriggers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00720550 push 0xFFFFFFFF
    Push(c, 0x363B4Du);  // 00720552 push 0x363B4D
    c.eax = R32(c.fs_base);  // 00720557 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0072055D push eax
    W32(c.fs_base, c.esp);  // 0072055E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00720565 sub esp, 0x10
    Push(c, c.ebx);  // 00720568 push ebx
    c.ebx = 0u;  // 00720569 xor ebx, ebx
    Push(c, c.esi);  // 0072056B push esi
    Push(c, c.edi);  // 0072056C push edi
    W32(c.esp + 0x10u, c.ebx);  // 0072056D mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00720571 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00720575 mov [esp+0x18], ebx
    Push(c, 0x81C9F4u);  // 00720579 push 0x81C9F4
    c.ecx = c.esp + 0x10u;  // 0072057E lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebx);  // 00720582 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x0072058B);  // 00720586 call 0x0011EB50
    Push(c, c.ebx);  // 0072058B push ebx
    c.ecx = c.esp + 0x14u;  // 0072058C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00720590 push ecx
    c.eax = 0xD786B4Cu;  // 00720591 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00720596 push eax
    c.edx = c.esp + 0x18u;  // 00720597 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0072059B push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0072059C mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x007205A6);  // 007205A1 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 007205A6 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 007205A9 lea ecx, [esp+0x0C]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 007205AD mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x007205B6);  // 007205B1 call 0x0011D640
    c.eax = R32(c.esp + 0x18u);  // 007205B6 mov eax, [esp+0x18]
    c.ecx = 0u;  // 007205BA xor ecx, ecx
    c.esi = 0u;  // 007205BC xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 007205C0 setnle cl
    if (c.ecx == c.ebx) goto loc_00720637;  // 007205C5 jz 0x00720637
loc_007205C7:
    if (c.esi < c.eax) {  // 007205C9 jnb 0x007205D4
        c.eax = R32(c.esp + 0x10u);  // 007205CB mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 007205CF lea eax, [eax+esi*4]
        goto loc_007205EC;  // 007205D2 jmp 0x007205EC
    }
    c.eax = c.esi + 0x1u;  // 007205D4 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 007205D7 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 007205DA push ecx
    Push(c, c.eax);  // 007205DB push eax
    c.ecx = c.esp + 0x18u;  // 007205DC lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x007205E5);  // 007205E0 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 007205E5 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 007205E9 lea eax, [edx+esi*4]
loc_007205EC:
    c.edi = R32(c.eax);  // 007205EC mov edi, [eax]
    Push(c, 0x10u);  // 007205EE push 0x10
    CallAt(c, R32(0x922928u), 0x007205F6);  // 007205F0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007205F6 add esp, 0x04
    if (c.eax != c.ebx) {  // 007205FB jz 0x00720616
        W32(c.eax, 0x7F4A1Cu);  // 007205FD mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x7182A0u);  // 00720603 mov dword ptr [eax+0x04], 0x7182A0
        W32(c.eax + 0x8u, c.edi);  // 0072060A mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x28u);  // 0072060D mov dword ptr [eax+0x0C], 0x28
        goto loc_00720618;  // 00720614 jmp 0x00720618
    }
    c.eax = 0u;  // 00720616 xor eax, eax
loc_00720618:
    Push(c, c.ebx);  // 00720618 push ebx
    Push(c, c.eax);  // 00720619 push eax
    Push(c, c.edi);  // 0072061A push edi
    Push(c, c.ebx);  // 0072061B push ebx
    Push(c, c.ebx);  // 0072061C push ebx
    Push(c, c.ebx);  // 0072061D push ebx
    CallAt(c, R32(0x92216Cu), 0x00720624);  // 0072061E call [0x0092216C]
    c.eax = R32(c.esp + 0x30u);  // 00720624 mov eax, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 00720628 add esp, 0x18
    c.esi = c.esi + 1u;  // 0072062B inc esi
    c.ecx = 0u;  // 0072062C xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00720630 setl cl
    if (c.ecx != c.ebx) goto loc_007205C7;  // 00720635 jnz 0x007205C7
loc_00720637:
    Push(c, 0x81C9E8u);  // 00720637 push 0x81C9E8
    c.ecx = c.esp + 0x10u;  // 0072063C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00720645);  // 00720640 call 0x0011EB50
    Push(c, c.ebx);  // 00720645 push ebx
    c.ecx = c.esp + 0x14u;  // 00720646 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0072064A push ecx
    c.eax = 0xD786B4Cu;  // 0072064B mov eax, 0xD786B4C
    Push(c, c.eax);  // 00720650 push eax
    c.edx = c.esp + 0x18u;  // 00720651 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00720655 push edx
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 00720656 mov byte ptr [esp+0x34], 0x02
    CallAt(c, 0x0011F5D0, 0x00720660);  // 0072065B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00720660 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00720663 lea ecx, [esp+0x0C]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00720667 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x00720670);  // 0072066B call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00720670 mov ecx, [esp+0x18]
    c.eax = 0u;  // 00720674 xor eax, eax
    c.esi = 0u;  // 00720676 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0072067A setnle al
    if (c.eax == c.ebx) goto loc_007206F1;  // 0072067F jz 0x007206F1
loc_00720681:
    if (c.esi < c.ecx) {  // 00720683 jnb 0x0072068E
        c.eax = R32(c.esp + 0x10u);  // 00720685 mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 00720689 lea eax, [eax+esi*4]
        goto loc_007206A6;  // 0072068C jmp 0x007206A6
    }
    c.eax = c.esi + 0x1u;  // 0072068E lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00720691 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00720694 push ecx
    Push(c, c.eax);  // 00720695 push eax
    c.ecx = c.esp + 0x18u;  // 00720696 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0072069F);  // 0072069A call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 0072069F mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 007206A3 lea eax, [edx+esi*4]
loc_007206A6:
    c.edi = R32(c.eax);  // 007206A6 mov edi, [eax]
    Push(c, 0x10u);  // 007206A8 push 0x10
    CallAt(c, R32(0x922928u), 0x007206B0);  // 007206AA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007206B0 add esp, 0x04
    if (c.eax != c.ebx) {  // 007206B5 jz 0x007206D0
        W32(c.eax, 0x7F4A1Cu);  // 007206B7 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x7182A0u);  // 007206BD mov dword ptr [eax+0x04], 0x7182A0
        W32(c.eax + 0x8u, c.edi);  // 007206C4 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x29u);  // 007206C7 mov dword ptr [eax+0x0C], 0x29
        goto loc_007206D2;  // 007206CE jmp 0x007206D2
    }
    c.eax = 0u;  // 007206D0 xor eax, eax
loc_007206D2:
    Push(c, c.ebx);  // 007206D2 push ebx
    Push(c, c.eax);  // 007206D3 push eax
    Push(c, c.edi);  // 007206D4 push edi
    Push(c, c.ebx);  // 007206D5 push ebx
    Push(c, c.ebx);  // 007206D6 push ebx
    Push(c, c.ebx);  // 007206D7 push ebx
    CallAt(c, R32(0x92216Cu), 0x007206DE);  // 007206D8 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 007206DE mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 007206E2 add esp, 0x18
    c.esi = c.esi + 1u;  // 007206E5 inc esi
    c.eax = 0u;  // 007206E6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 007206EA setl al
    if (c.eax != c.ebx) goto loc_00720681;  // 007206EF jnz 0x00720681
loc_007206F1:
    c.eax = R32(c.esp + 0x10u);  // 007206F1 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 007206F7 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 007206FF jz 0x0072070A
        Push(c, c.eax);  // 00720701 push eax
        CallAt(c, 0x002F5E10, 0x00720707);  // 00720702 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00720707 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0072070A mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 0072070E pop edi
    c.esi = Pop(c);  // 0072070F pop esi
    W32(c.fs_base, c.ecx);  // 00720710 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00720717 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00720718 add esp, 0x1C
    return Ret(c);  // 0072071B ret
}

// BroLvl_mons1_JeepFireBackTriggers (00720720): calls Scr_GetEntArray ("jeep_fire_back"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_GetEntArray ("jeep_fire_right"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; sets the level object's byte +0x34; threads of BroLvl_mons1_JeepsCrash_2; in an SEH frame, its script strings released
void BroLvl_mons1_JeepFireBackTriggers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00720720 push 0xFFFFFFFF
    Push(c, 0x363B6Fu);  // 00720722 push 0x363B6F
    c.eax = R32(c.fs_base);  // 00720727 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0072072D push eax
    W32(c.fs_base, c.esp);  // 0072072E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00720735 sub esp, 0x10
    Push(c, c.ebx);  // 00720738 push ebx
    c.ebx = 0u;  // 00720739 xor ebx, ebx
    Push(c, c.esi);  // 0072073B push esi
    Push(c, c.edi);  // 0072073C push edi
    W32(c.esp + 0x10u, c.ebx);  // 0072073D mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00720741 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00720745 mov [esp+0x18], ebx
    Push(c, 0x81CA10u);  // 00720749 push 0x81CA10
    c.ecx = c.esp + 0x10u;  // 0072074E lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebx);  // 00720752 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x0072075B);  // 00720756 call 0x0011EB50
    Push(c, c.ebx);  // 0072075B push ebx
    c.ecx = c.esp + 0x14u;  // 0072075C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00720760 push ecx
    c.eax = 0xD786B4Cu;  // 00720761 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00720766 push eax
    c.edx = c.esp + 0x18u;  // 00720767 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0072076B push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0072076C mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x00720776);  // 00720771 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00720776 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00720779 lea ecx, [esp+0x0C]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0072077D mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x00720786);  // 00720781 call 0x0011D640
    c.eax = R32(c.esp + 0x18u);  // 00720786 mov eax, [esp+0x18]
    c.ecx = 0u;  // 0072078A xor ecx, ecx
    c.esi = 0u;  // 0072078C xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00720790 setnle cl
    if (c.ecx == c.ebx) goto loc_00720807;  // 00720795 jz 0x00720807
loc_00720797:
    if (c.esi < c.eax) {  // 00720799 jnb 0x007207A4
        c.eax = R32(c.esp + 0x10u);  // 0072079B mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 0072079F lea eax, [eax+esi*4]
        goto loc_007207BC;  // 007207A2 jmp 0x007207BC
    }
    c.eax = c.esi + 0x1u;  // 007207A4 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 007207A7 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 007207AA push ecx
    Push(c, c.eax);  // 007207AB push eax
    c.ecx = c.esp + 0x18u;  // 007207AC lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x007207B5);  // 007207B0 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 007207B5 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 007207B9 lea eax, [edx+esi*4]
loc_007207BC:
    c.edi = R32(c.eax);  // 007207BC mov edi, [eax]
    Push(c, 0x10u);  // 007207BE push 0x10
    CallAt(c, R32(0x922928u), 0x007207C6);  // 007207C0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007207C6 add esp, 0x04
    if (c.eax != c.ebx) {  // 007207CB jz 0x007207E6
        W32(c.eax, 0x7F4A1Cu);  // 007207CD mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x718D50u);  // 007207D3 mov dword ptr [eax+0x04], 0x718D50
        W32(c.eax + 0x8u, c.edi);  // 007207DA mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x16u);  // 007207DD mov dword ptr [eax+0x0C], 0x16
        goto loc_007207E8;  // 007207E4 jmp 0x007207E8
    }
    c.eax = 0u;  // 007207E6 xor eax, eax
loc_007207E8:
    Push(c, c.ebx);  // 007207E8 push ebx
    Push(c, c.eax);  // 007207E9 push eax
    Push(c, c.edi);  // 007207EA push edi
    Push(c, c.ebx);  // 007207EB push ebx
    Push(c, c.ebx);  // 007207EC push ebx
    Push(c, c.ebx);  // 007207ED push ebx
    CallAt(c, R32(0x92216Cu), 0x007207F4);  // 007207EE call [0x0092216C]
    c.eax = R32(c.esp + 0x30u);  // 007207F4 mov eax, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 007207F8 add esp, 0x18
    c.esi = c.esi + 1u;  // 007207FB inc esi
    c.ecx = 0u;  // 007207FC xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00720800 setl cl
    if (c.ecx != c.ebx) goto loc_00720797;  // 00720805 jnz 0x00720797
loc_00720807:
    Push(c, 0x81CA00u);  // 00720807 push 0x81CA00
    c.ecx = c.esp + 0x10u;  // 0072080C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00720815);  // 00720810 call 0x0011EB50
    Push(c, c.ebx);  // 00720815 push ebx
    c.ecx = c.esp + 0x14u;  // 00720816 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0072081A push ecx
    c.eax = 0xD786B4Cu;  // 0072081B mov eax, 0xD786B4C
    Push(c, c.eax);  // 00720820 push eax
    c.edx = c.esp + 0x18u;  // 00720821 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00720825 push edx
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 00720826 mov byte ptr [esp+0x34], 0x02
    CallAt(c, 0x0011F5D0, 0x00720830);  // 0072082B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00720830 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00720833 lea ecx, [esp+0x0C]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00720837 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x00720840);  // 0072083B call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00720840 mov ecx, [esp+0x18]
    c.eax = 0u;  // 00720844 xor eax, eax
    c.esi = 0u;  // 00720846 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0072084A setnle al
    if (c.eax == c.ebx) goto loc_007208C1;  // 0072084F jz 0x007208C1
loc_00720851:
    if (c.esi < c.ecx) {  // 00720853 jnb 0x0072085E
        c.eax = R32(c.esp + 0x10u);  // 00720855 mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 00720859 lea eax, [eax+esi*4]
        goto loc_00720876;  // 0072085C jmp 0x00720876
    }
    c.eax = c.esi + 0x1u;  // 0072085E lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00720861 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00720864 push ecx
    Push(c, c.eax);  // 00720865 push eax
    c.ecx = c.esp + 0x18u;  // 00720866 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0072086F);  // 0072086A call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 0072086F mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 00720873 lea eax, [edx+esi*4]
loc_00720876:
    c.edi = R32(c.eax);  // 00720876 mov edi, [eax]
    Push(c, 0x10u);  // 00720878 push 0x10
    CallAt(c, R32(0x922928u), 0x00720880);  // 0072087A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00720880 add esp, 0x04
    if (c.eax != c.ebx) {  // 00720885 jz 0x007208A0
        W32(c.eax, 0x7F4A1Cu);  // 00720887 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x718D50u);  // 0072088D mov dword ptr [eax+0x04], 0x718D50
        W32(c.eax + 0x8u, c.edi);  // 00720894 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x18u);  // 00720897 mov dword ptr [eax+0x0C], 0x18
        goto loc_007208A2;  // 0072089E jmp 0x007208A2
    }
    c.eax = 0u;  // 007208A0 xor eax, eax
loc_007208A2:
    Push(c, c.ebx);  // 007208A2 push ebx
    Push(c, c.eax);  // 007208A3 push eax
    Push(c, c.edi);  // 007208A4 push edi
    Push(c, c.ebx);  // 007208A5 push ebx
    Push(c, c.ebx);  // 007208A6 push ebx
    Push(c, c.ebx);  // 007208A7 push ebx
    CallAt(c, R32(0x92216Cu), 0x007208AE);  // 007208A8 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 007208AE mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 007208B2 add esp, 0x18
    c.esi = c.esi + 1u;  // 007208B5 inc esi
    c.eax = 0u;  // 007208B6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 007208BA setl al
    if (c.eax != c.ebx) goto loc_00720851;  // 007208BF jnz 0x00720851
loc_007208C1:
    c.eax = R32(c.esp + 0x10u);  // 007208C1 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 007208C7 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 007208CF jz 0x007208DA
        Push(c, c.eax);  // 007208D1 push eax
        CallAt(c, 0x002F5E10, 0x007208D7);  // 007208D2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007208D7 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 007208DA mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 007208DE pop edi
    c.esi = Pop(c);  // 007208DF pop esi
    W32(c.fs_base, c.ecx);  // 007208E0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007208E7 pop ebx
    c.esp = c.esp + 0x1Cu;  // 007208E8 add esp, 0x1C
    return Ret(c);  // 007208EB ret
}

// BroLvl_mons1_NotifyPlayBg2 (00725F60): calls Scr_HashName ("play bg 2"), the script interface's Scr_QueueNotify, the script interface's Ent_SetFlag100000, the script interface's Ent_UseBy, Scr_StartThreadFunctor1 (3 times), the script interface's GameApi_SetFlag95F4B4; threads of BroLvl_mons1_BombBridgeStuka, BroLvl_mons1_BombTruckStuka
void BroLvl_mons1_NotifyPlayBg2(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00725F60 push ecx
    c.eax = R32(0x921FDCu);  // 00725F61 mov eax, [0x00921FDC]
    ua = c.eax;
    Push(c, c.esi);  // 00725F68 push esi
    if (ua != 0) {  // 00725F69 jz 0x00725F70
        c.esi = c.eax + 0x4u;  // 00725F6B lea esi, [eax+0x04]
        goto loc_00725F72;  // 00725F6E jmp 0x00725F72
    }
    c.esi = 0u;  // 00725F70 xor esi, esi
loc_00725F72:
    c.eax = c.esp + 0x4u;  // 00725F72 lea eax, [esp+0x04]
    Push(c, 0x81CEA8u);  // 00725F76 push 0x81CEA8
    Push(c, c.eax);  // 00725F7B push eax
    CallAt(c, 0x0011D890, 0x00725F81);  // 00725F7C call 0x0011D890
    c.ecx = R32(c.eax);  // 00725F81 mov ecx, [eax]
    c.edx = R32(c.esi);  // 00725F83 mov edx, [esi]
    Push(c, c.ecx);  // 00725F85 push ecx
    Push(c, c.edx);  // 00725F86 push edx
    CallAt(c, R32(0x9221A4u), 0x00725F8D);  // 00725F87 call [0x009221A4]
    c.eax = R32(0x921FFCu);  // 00725F8D mov eax, [0x00921FFC]
    Push(c, 0x0u);  // 00725F92 push 0x00
    Push(c, c.eax);  // 00725F94 push eax
    CallAt(c, R32(0x92281Cu), 0x00725F9B);  // 00725F95 call [0x0092281C]
    c.ecx = R32(0x921FFCu);  // 00725F9B mov ecx, [0x00921FFC]
    c.edx = R32(0x921FDCu);  // 00725FA1 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9CCu);  // 00725FA7 mov eax, [edx+0x9CC]
    Push(c, c.ecx);  // 00725FAD push ecx
    Push(c, c.eax);  // 00725FAE push eax
    CallAt(c, R32(0x92252Cu), 0x00725FB5);  // 00725FAF call [0x0092252C]
    c.ecx = R32(0x921FDCu);  // 00725FB5 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x9CCu);  // 00725FBB mov edx, [ecx+0x9CC]
    c.esp = c.esp + 0x1Cu;  // 00725FC1 add esp, 0x1C
    c.eax = c.esp;  // 00725FC4 mov eax, esp
    Push(c, 0x6D49D0u);  // 00725FC6 push 0x6D49D0
    Push(c, 0x0u);  // 00725FCB push 0x00
    Push(c, 0x0u);  // 00725FCD push 0x00
    Push(c, 0x0u);  // 00725FCF push 0x00
    Push(c, 0x0u);  // 00725FD1 push 0x00
    W32(c.eax, c.edx);  // 00725FD3 mov [eax], edx
    CallAt(c, 0x0011A910, 0x00725FDA);  // 00725FD5 call 0x0011A910
    c.eax = R32(0x921FDCu);  // 00725FDA mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00725FDF add esp, 0x18
    if (c.eax != 0) {  // 00725FE4 jz 0x00725FEB
        c.ecx = c.eax + 0x4u;  // 00725FE6 lea ecx, [eax+0x04]
        goto loc_00725FED;  // 00725FE9 jmp 0x00725FED
    }
    c.ecx = 0u;  // 00725FEB xor ecx, ecx
loc_00725FED:
    Push(c, c.ecx);  // 00725FED push ecx
    c.ecx = R32(c.ecx);  // 00725FEE mov ecx, [ecx]
    c.eax = c.esp;  // 00725FF0 mov eax, esp
    Push(c, 0x724D00u);  // 00725FF2 push 0x724D00
    Push(c, 0x0u);  // 00725FF7 push 0x00
    Push(c, 0x0u);  // 00725FF9 push 0x00
    Push(c, 0x0u);  // 00725FFB push 0x00
    Push(c, 0x0u);  // 00725FFD push 0x00
    W32(c.eax, c.ecx);  // 00725FFF mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00726006);  // 00726001 call 0x0011A910
    c.eax = R32(0x921FDCu);  // 00726006 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072600B add esp, 0x18
    if (c.eax != 0) {  // 00726010 jz 0x00726017
        c.eax = c.eax + 0x4u;  // 00726012 add eax, 0x04
        goto loc_00726019;  // 00726015 jmp 0x00726019
    }
    c.eax = 0u;  // 00726017 xor eax, eax
loc_00726019:
    c.edx = R32(c.eax);  // 00726019 mov edx, [eax]
    Push(c, c.ecx);  // 0072601B push ecx
    c.ecx = c.esp;  // 0072601C mov ecx, esp
    Push(c, 0x71F120u);  // 0072601E push 0x71F120
    Push(c, 0x0u);  // 00726023 push 0x00
    Push(c, 0x0u);  // 00726025 push 0x00
    Push(c, 0x0u);  // 00726027 push 0x00
    Push(c, 0x0u);  // 00726029 push 0x00
    W32(c.ecx, c.edx);  // 0072602B mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00726032);  // 0072602D call 0x0011A910
    Push(c, 0x0u);  // 00726032 push 0x00
    CallAt(c, R32(0x922208u), 0x0072603A);  // 00726034 call [0x00922208]
    c.esp = c.esp + 0x1Cu;  // 0072603A add esp, 0x1C
    c.esi = Pop(c);  // 0072603D pop esi
    c.ecx = Pop(c);  // 0072603E pop ecx
    return Ret(c);  // 0072603F ret
}

// BroLvl_mons1_Checkpoint88s (007267E0): calls the script interface's GScr_SaveCheckpoint ("chk_88s"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc (2 times), the script interface's Scr_CreateThread, the script interface's ScrSentient_SetFloat_18, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrSentient_SetFloat_18, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x40800000, 0xA0E48473); threads of BroLvl_mons1_Event11_88Controller, BroLvl_mons1_Event11Alley1; in an SEH frame, its script strings released
void BroLvl_mons1_Checkpoint88s(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 007267E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 007267E6 push 0xFFFFFFFF
    Push(c, 0x364091u);  // 007267E8 push 0x364091
    Push(c, c.eax);  // 007267ED push eax
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x14u)));  // 007267EE mov al, byte ptr [esp+0x14]
    ua = (c.eax & 0xFF);
    W32(c.fs_base, c.esp);  // 007267F4 mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 007267FB push ebx
    Push(c, c.ebp);  // 007267FC push ebp
    Push(c, c.esi);  // 007267FD push esi
    Push(c, c.edi);  // 007267FE push edi
    if (ua == 0) goto loc_007268CD;  // 007267FF jz 0x007268CD
    Push(c, 0x81CF48u);  // 00726805 push 0x81CF48
    c.ecx = c.esp + 0x28u;  // 0072680A lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00726813);  // 0072680E call 0x0011EB50
    c.eax = R32(c.esp + 0x24u);  // 00726813 mov eax, [esp+0x24]
    c.edi = 0u;  // 00726817 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.edi);  // 0072681B mov [esp+0x18], edi
    if (ua != ub) {  // 0072681F jz 0x00726826
        c.eax = c.eax + 0x6u;  // 00726821 add eax, 0x06
        goto loc_00726828;  // 00726824 jmp 0x00726828
    }
    c.eax = 0u;  // 00726826 xor eax, eax
loc_00726828:
    Push(c, c.eax);  // 00726828 push eax
    CallAt(c, R32(0x922320u), 0x0072682F);  // 00726829 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 0072682F add esp, 0x04
    c.ecx = c.esp + 0x24u;  // 00726832 lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00726836 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00726843);  // 0072683E call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00726843 mov eax, [0x00921FDC]
    if (c.eax != c.edi) {  // 0072684A jz 0x00726851
        c.eax = c.eax + 0x4u;  // 0072684C add eax, 0x04
        goto loc_00726853;  // 0072684F jmp 0x00726853
    }
    c.eax = 0u;  // 00726851 xor eax, eax
loc_00726853:
    c.esi = R32(c.eax);  // 00726853 mov esi, [eax]
    Push(c, 0x10u);  // 00726855 push 0x10
    CallAt(c, R32(0x922928u), 0x0072685D);  // 00726857 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072685D add esp, 0x04
    if (c.eax != c.edi) {  // 00726862 jz 0x00726879
        W32(c.eax, 0x7F4A1Cu);  // 00726864 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x7213A0u);  // 0072686A mov dword ptr [eax+0x04], 0x7213A0
        W32(c.eax + 0x8u, c.esi);  // 00726871 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00726874 mov [eax+0x0C], edi
        goto loc_0072687B;  // 00726877 jmp 0x0072687B
    }
    c.eax = 0u;  // 00726879 xor eax, eax
loc_0072687B:
    Push(c, c.edi);  // 0072687B push edi
    Push(c, c.eax);  // 0072687C push eax
    Push(c, c.esi);  // 0072687D push esi
    Push(c, c.edi);  // 0072687E push edi
    Push(c, c.edi);  // 0072687F push edi
    Push(c, c.edi);  // 00726880 push edi
    CallAt(c, R32(0x92216Cu), 0x00726887);  // 00726881 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00726887 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072688C add esp, 0x18
    if (c.eax != c.edi) {  // 00726891 jz 0x00726898
        c.eax = c.eax + 0x4u;  // 00726893 add eax, 0x04
        goto loc_0072689A;  // 00726896 jmp 0x0072689A
    }
    c.eax = 0u;  // 00726898 xor eax, eax
loc_0072689A:
    c.esi = R32(c.eax);  // 0072689A mov esi, [eax]
    Push(c, 0xCu);  // 0072689C push 0x0C
    CallAt(c, R32(0x922928u), 0x007268A4);  // 0072689E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007268A4 add esp, 0x04
    if (c.eax != c.edi) {  // 007268A9 jz 0x007268C3
        Push(c, c.edi);  // 007268AB push edi
        Push(c, c.eax);  // 007268AC push eax
        Push(c, c.esi);  // 007268AD push esi
        Push(c, c.edi);  // 007268AE push edi
        Push(c, c.edi);  // 007268AF push edi
        W32(c.eax, 0x7F5BA0u);  // 007268B0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7251C0u);  // 007268B6 mov dword ptr [eax+0x04], 0x7251C0
        W32(c.eax + 0x8u, c.esi);  // 007268BD mov [eax+0x08], esi
        Push(c, c.edi);  // 007268C0 push edi
        goto loc_00726913;  // 007268C1 jmp 0x00726913
    }
    Push(c, c.edi);  // 007268C3 push edi
    c.eax = 0u;  // 007268C4 xor eax, eax
    Push(c, c.eax);  // 007268C6 push eax
    Push(c, c.esi);  // 007268C7 push esi
    Push(c, c.edi);  // 007268C8 push edi
    Push(c, c.edi);  // 007268C9 push edi
    Push(c, c.edi);  // 007268CA push edi
    goto loc_00726913;  // 007268CB jmp 0x00726913
loc_007268CD:
    c.eax = R32(0x921FDCu);  // 007268CD mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 007268D4 jz 0x007268DB
        c.eax = c.eax + 0x4u;  // 007268D6 add eax, 0x04
        goto loc_007268DD;  // 007268D9 jmp 0x007268DD
    }
    c.eax = 0u;  // 007268DB xor eax, eax
loc_007268DD:
    c.esi = R32(c.eax);  // 007268DD mov esi, [eax]
    Push(c, 0x10u);  // 007268DF push 0x10
    CallAt(c, R32(0x922928u), 0x007268E7);  // 007268E1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007268E7 add esp, 0x04
    if (c.eax != 0) {  // 007268EC jz 0x00726907
        W32(c.eax, 0x7F4A1Cu);  // 007268EE mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x7213A0u);  // 007268F4 mov dword ptr [eax+0x04], 0x7213A0
        W32(c.eax + 0x8u, c.esi);  // 007268FB mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x3u);  // 007268FE mov dword ptr [eax+0x0C], 0x03
        goto loc_00726909;  // 00726905 jmp 0x00726909
    }
    c.eax = 0u;  // 00726907 xor eax, eax
loc_00726909:
    Push(c, 0x0u);  // 00726909 push 0x00
    Push(c, c.eax);  // 0072690B push eax
    Push(c, c.esi);  // 0072690C push esi
    Push(c, 0x0u);  // 0072690D push 0x00
    Push(c, 0x0u);  // 0072690F push 0x00
    Push(c, 0x0u);  // 00726911 push 0x00
loc_00726913:
    CallAt(c, R32(0x92216Cu), 0x00726919);  // 00726913 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00726919 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA78u);  // 0072691E mov ecx, [eax+0xA78]
    c.esp = c.esp + 0x18u;  // 00726924 add esp, 0x18
    Push(c, 0x40800000u);  // 00726927 push 0x40800000
    Push(c, c.ecx);  // 0072692C push ecx
    CallAt(c, R32(0x922DF4u), 0x00726933);  // 0072692D call [0x00922DF4]
    c.eax = R32(0x921FDCu);  // 00726933 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA6Cu);  // 00726938 mov ecx, [eax+0xA6C]
    c.esp = c.esp + 0x8u;  // 0072693E add esp, 0x08
    if (int32_t(c.ecx) <= 0) goto loc_007269CE;  // 00726943 jle 0x007269CE
    c.ebp = 0u;  // 00726949 xor ebp, ebp
    c.esi = 0x1u;  // 0072694B mov esi, 0x01
loc_00726950:
    c.edi = c.eax + 0xA64u;  // 00726950 lea edi, [eax+0xA64]
    c.eax = R32(c.edi + 0x8u);  // 00726956 mov eax, [edi+0x08]
    c.ebx = c.esi - 0x1u;  // 00726959 lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 0072695E jb 0x0072696C
        c.edx = c.esi + 0x3u;  // 00726960 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00726963 push edx
        Push(c, c.esi);  // 00726964 push esi
        c.ecx = c.edi;  // 00726965 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0072696C);  // 00726967 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0072696C mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 0072696E add eax, ebp
    c.eax = R32(c.eax);  // 00726970 mov eax, [eax]
    Push(c, c.eax);  // 00726972 push eax
    CallAt(c, R32(0x922210u), 0x00726979);  // 00726973 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00726979 add esp, 0x04
    if (c.eax != 0) {  // 0072697E jz 0x007269B8
        c.edi = R32(0x921FDCu);  // 00726980 mov edi, [0x00921FDC]
        c.eax = R32(c.edi + 0xA6Cu);  // 00726986 mov eax, [edi+0xA6C]
        c.edi = c.edi + 0xA64u;  // 0072698C add edi, 0xA64
        if (c.ebx >= c.eax) {  // 00726994 jb 0x007269A2
            c.eax = c.esi + 0x3u;  // 00726996 lea eax, [esi+0x03]
            Push(c, c.eax);  // 00726999 push eax
            Push(c, c.esi);  // 0072699A push esi
            c.ecx = c.edi;  // 0072699B mov ecx, edi
            CallAt(c, 0x00015A90, 0x007269A2);  // 0072699D call 0x00015A90
        }
        c.eax = R32(c.edi);  // 007269A2 mov eax, [edi]
        c.ecx = R32(c.eax + c.ebp * 1);  // 007269A4 mov ecx, [eax+ebp*1]
        c.eax = c.eax + c.ebp;  // 007269A7 add eax, ebp
        Push(c, 0x40800000u);  // 007269A9 push 0x40800000
        Push(c, c.ecx);  // 007269AE push ecx
        CallAt(c, R32(0x922DF4u), 0x007269B5);  // 007269AF call [0x00922DF4]
        c.esp = c.esp + 0x8u;  // 007269B5 add esp, 0x08
    }
    c.eax = R32(0x921FDCu);  // 007269B8 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA6Cu);  // 007269BD mov ecx, [eax+0xA6C]
    c.esi = c.esi + 1u;  // 007269C3 inc esi
    c.edx = c.esi - 0x1u;  // 007269C4 lea edx, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 007269C7 add ebp, 0x04
    if (int32_t(c.edx) < int32_t(c.ecx)) goto loc_00726950;  // 007269CC jl 0x00726950
loc_007269CE:
    W8(c.eax + 0x260u, uint8_t(0x0u));  // 007269CE mov byte ptr [eax+0x260], 0x00
    c.eax = R32(0x921FDCu);  // 007269D5 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x4u);  // 007269DA mov ecx, [eax+0x04]
    Push(c, 0xA0E48473u);  // 007269DD push 0xA0E48473
    Push(c, c.ecx);  // 007269E2 push ecx
    CallAt(c, R32(0x9221A4u), 0x007269E9);  // 007269E3 call [0x009221A4]
    c.ecx = R32(c.esp + 0x18u);  // 007269E9 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 007269ED add esp, 0x08
    c.edi = Pop(c);  // 007269F0 pop edi
    c.esi = Pop(c);  // 007269F1 pop esi
    c.ebp = Pop(c);  // 007269F2 pop ebp
    W32(c.fs_base, c.ecx);  // 007269F3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007269FA pop ebx
    c.esp = c.esp + 0xCu;  // 007269FB add esp, 0x0C
    return Ret(c);  // 007269FE ret
}

// BroLvl_mons1_StartLevelThreads (00726F40): calls Scr_StartThreadFunctor1, 0x6EC8C0, Scr_StartThread_ent_b_PROLOGUE; sets the level object's byte +0x1F
void BroLvl_mons1_StartLevelThreads(X86Context& c) {
    Push(c, c.ecx);  // 00726F40 push ecx
    c.eax = R32(0x921FDCu);  // 00726F41 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 00726F48 jz 0x00726F4F
        c.ecx = c.eax + 0x4u;  // 00726F4A lea ecx, [eax+0x04]
        goto loc_00726F51;  // 00726F4D jmp 0x00726F51
    }
    c.ecx = 0u;  // 00726F4F xor ecx, ecx
loc_00726F51:
    Push(c, c.ecx);  // 00726F51 push ecx
    c.ecx = R32(c.ecx);  // 00726F52 mov ecx, [ecx]
    c.eax = c.esp;  // 00726F54 mov eax, esp
    Push(c, 0x6FA900u);  // 00726F56 push 0x6FA900
    Push(c, 0x0u);  // 00726F5B push 0x00
    Push(c, 0x0u);  // 00726F5D push 0x00
    Push(c, 0x0u);  // 00726F5F push 0x00
    Push(c, 0x0u);  // 00726F61 push 0x00
    W32(c.eax, c.ecx);  // 00726F63 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00726F6A);  // 00726F65 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 00726F6A add esp, 0x14
    c.eax = c.esp;  // 00726F6D mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 00726F6F mov byte ptr [eax], 0x00
    CallAt(c, 0x006EC8C0, 0x00726F77);  // 00726F72 call 0x006EC8C0
    c.eax = R32(0x921FDCu);  // 00726F77 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 00726F7C add esp, 0x04
    if (c.eax != 0) {  // 00726F81 jz 0x00726F88
        c.eax = c.eax + 0x4u;  // 00726F83 add eax, 0x04
        goto loc_00726F8A;  // 00726F86 jmp 0x00726F8A
    }
    c.eax = 0u;  // 00726F88 xor eax, eax
loc_00726F8A:
    c.eax = R32(c.eax);  // 00726F8A mov eax, [eax]
    c.edx = c.esp + 0x3u;  // 00726F8C lea edx, [esp+0x03]
    Push(c, c.edx);  // 00726F90 push edx
    Push(c, c.ecx);  // 00726F91 push ecx
    c.ecx = c.esp;  // 00726F92 mov ecx, esp
    Push(c, 0x7267E0u);  // 00726F94 push 0x7267E0
    Push(c, 0x0u);  // 00726F99 push 0x00
    Push(c, 0x0u);  // 00726F9B push 0x00
    Push(c, 0x0u);  // 00726F9D push 0x00
    Push(c, 0x0u);  // 00726F9F push 0x00
    W8(c.esp + 0x1Fu, uint8_t(0x1u));  // 00726FA1 mov byte ptr [esp+0x1F], 0x01
    W32(c.ecx, c.eax);  // 00726FA6 mov [ecx], eax
    CallAt(c, 0x0045B810, 0x00726FAD);  // 00726FA8 call 0x0045B810
    c.esp = c.esp + 0x20u;  // 00726FAD add esp, 0x20
    return Ret(c);  // 00726FB0 ret
}

// BroLvl_mons1_Start_Event9PiperCubCrash_Etc (00729A20): calls 0x6D72A0, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, 0x6D6580 ("ss_54"), 0x6ECEF0, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_mons1_Event9PiperCubCrash, BroLvl_mons1_DelaneySpot
void BroLvl_mons1_Start_Event9PiperCubCrash_Etc(X86Context& c) {
    Push(c, c.ecx);  // 00729A20 push ecx
    Push(c, c.esi);  // 00729A21 push esi
    CallAt(c, 0x006D72A0, 0x00729A27);  // 00729A22 call 0x006D72A0
    c.eax = R32(0x921FDCu);  // 00729A27 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 00729A2E jz 0x00729A35
        c.eax = c.eax + 0x4u;  // 00729A30 add eax, 0x04
        goto loc_00729A37;  // 00729A33 jmp 0x00729A37
    }
    c.eax = 0u;  // 00729A35 xor eax, eax
loc_00729A37:
    c.esi = R32(c.eax);  // 00729A37 mov esi, [eax]
    Push(c, 0xCu);  // 00729A39 push 0x0C
    CallAt(c, R32(0x922928u), 0x00729A41);  // 00729A3B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00729A41 add esp, 0x04
    if (c.eax != 0) {  // 00729A46 jz 0x00729A5A
        W32(c.eax, 0x7F5BA0u);  // 00729A48 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6FA900u);  // 00729A4E mov dword ptr [eax+0x04], 0x6FA900
        W32(c.eax + 0x8u, c.esi);  // 00729A55 mov [eax+0x08], esi
        goto loc_00729A5C;  // 00729A58 jmp 0x00729A5C
    }
    c.eax = 0u;  // 00729A5A xor eax, eax
loc_00729A5C:
    Push(c, 0x0u);  // 00729A5C push 0x00
    Push(c, c.eax);  // 00729A5E push eax
    Push(c, c.esi);  // 00729A5F push esi
    Push(c, 0x0u);  // 00729A60 push 0x00
    Push(c, 0x0u);  // 00729A62 push 0x00
    Push(c, 0x0u);  // 00729A64 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00729A6C);  // 00729A66 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00729A6C mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00729A71 add esp, 0x18
    if (c.eax != 0) {  // 00729A76 jz 0x00729A7D
        c.eax = c.eax + 0x4u;  // 00729A78 add eax, 0x04
        goto loc_00729A7F;  // 00729A7B jmp 0x00729A7F
    }
    c.eax = 0u;  // 00729A7D xor eax, eax
loc_00729A7F:
    c.esi = R32(c.eax);  // 00729A7F mov esi, [eax]
    Push(c, 0xCu);  // 00729A81 push 0x0C
    CallAt(c, R32(0x922928u), 0x00729A89);  // 00729A83 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00729A89 add esp, 0x04
    if (c.eax != 0) {  // 00729A8E jz 0x00729AA2
        W32(c.eax, 0x7F5BA0u);  // 00729A90 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x71ABC0u);  // 00729A96 mov dword ptr [eax+0x04], 0x71ABC0
        W32(c.eax + 0x8u, c.esi);  // 00729A9D mov [eax+0x08], esi
        goto loc_00729AA4;  // 00729AA0 jmp 0x00729AA4
    }
    c.eax = 0u;  // 00729AA2 xor eax, eax
loc_00729AA4:
    Push(c, 0x0u);  // 00729AA4 push 0x00
    Push(c, c.eax);  // 00729AA6 push eax
    Push(c, c.esi);  // 00729AA7 push esi
    Push(c, 0x0u);  // 00729AA8 push 0x00
    Push(c, 0x0u);  // 00729AAA push 0x00
    Push(c, 0x0u);  // 00729AAC push 0x00
    CallAt(c, R32(0x92216Cu), 0x00729AB4);  // 00729AAE call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00729AB4 add esp, 0x14
    c.ecx = c.esp;  // 00729AB7 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00729AB9 mov [esp+0x08], esp
    Push(c, 0x81D240u);  // 00729ABD push 0x81D240
    CallAt(c, 0x0011EB50, 0x00729AC7);  // 00729AC2 call 0x0011EB50
    CallAt(c, 0x006D6580, 0x00729ACC);  // 00729AC7 call 0x006D6580
    c.ecx = R32(0x921FFCu);  // 00729ACC mov ecx, [0x00921FFC]
    c.eax = c.esp;  // 00729AD2 mov eax, esp
    W32(c.eax, c.ecx);  // 00729AD4 mov [eax], ecx
    c.edx = R32(0x921FDCu);  // 00729AD6 mov edx, [0x00921FDC]
    c.edx = c.edx + 0xA64u;  // 00729ADC add edx, 0xA64
    W32(c.esp + 0x8u, c.esp);  // 00729AE2 mov [esp+0x08], esp
    Push(c, c.edx);  // 00729AE6 push edx
    CallAt(c, 0x006ECEF0, 0x00729AEC);  // 00729AE7 call 0x006ECEF0
    c.eax = R32(0x921FDCu);  // 00729AEC mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00729AF1 add esp, 0x08
    if (c.eax != 0) {  // 00729AF6 jz 0x00729AFD
        c.eax = c.eax + 0x4u;  // 00729AF8 add eax, 0x04
        goto loc_00729AFF;  // 00729AFB jmp 0x00729AFF
    }
    c.eax = 0u;  // 00729AFD xor eax, eax
loc_00729AFF:
    c.esi = R32(c.eax);  // 00729AFF mov esi, [eax]
    Push(c, 0x14u);  // 00729B01 push 0x14
    CallAt(c, R32(0x922928u), 0x00729B09);  // 00729B03 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00729B09 add esp, 0x04
    if (c.eax != 0) {  // 00729B0E jz 0x00729B2D
        W32(c.eax, 0x8023C8u);  // 00729B10 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x6F5910u);  // 00729B16 mov dword ptr [eax+0x04], 0x6F5910
        W32(c.eax + 0x8u, c.esi);  // 00729B1D mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x5Bu);  // 00729B20 mov dword ptr [eax+0x0C], 0x5B
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 00729B27 mov byte ptr [eax+0x10], 0x00
        goto loc_00729B2F;  // 00729B2B jmp 0x00729B2F
    }
    c.eax = 0u;  // 00729B2D xor eax, eax
loc_00729B2F:
    Push(c, 0x0u);  // 00729B2F push 0x00
    Push(c, c.eax);  // 00729B31 push eax
    Push(c, c.esi);  // 00729B32 push esi
    Push(c, 0x0u);  // 00729B33 push 0x00
    Push(c, 0x0u);  // 00729B35 push 0x00
    Push(c, 0x0u);  // 00729B37 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00729B3F);  // 00729B39 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00729B3F mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00729B44 add esp, 0x18
    if (c.eax != 0) {  // 00729B49 jz 0x00729B50
        c.eax = c.eax + 0x4u;  // 00729B4B add eax, 0x04
        goto loc_00729B52;  // 00729B4E jmp 0x00729B52
    }
    c.eax = 0u;  // 00729B50 xor eax, eax
loc_00729B52:
    c.esi = R32(c.eax);  // 00729B52 mov esi, [eax]
    Push(c, 0xCu);  // 00729B54 push 0x0C
    CallAt(c, R32(0x922928u), 0x00729B5C);  // 00729B56 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00729B5C add esp, 0x04
    if (c.eax != 0) {  // 00729B61 jz 0x00729B75
        W32(c.eax, 0x7F5BA0u);  // 00729B63 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x729200u);  // 00729B69 mov dword ptr [eax+0x04], 0x729200
        W32(c.eax + 0x8u, c.esi);  // 00729B70 mov [eax+0x08], esi
        goto loc_00729B77;  // 00729B73 jmp 0x00729B77
    }
    c.eax = 0u;  // 00729B75 xor eax, eax
loc_00729B77:
    Push(c, 0x0u);  // 00729B77 push 0x00
    Push(c, c.eax);  // 00729B79 push eax
    Push(c, c.esi);  // 00729B7A push esi
    Push(c, 0x0u);  // 00729B7B push 0x00
    Push(c, 0x0u);  // 00729B7D push 0x00
    Push(c, 0x0u);  // 00729B7F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00729B87);  // 00729B81 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00729B87 add esp, 0x18
    c.esi = Pop(c);  // 00729B8A pop esi
    c.ecx = Pop(c);  // 00729B8B pop ecx
    return Ret(c);  // 00729B8C ret
}

// BroLvl_mons1_TargetVehicleNode (00735460): calls ScrCall_ScrEnt_GetTarget ("targetname"), the script interface's GScr_GetVehicleNode, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrIface_Alloc, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_StartThread_ent_ent_f_f_PIANLUPO; sets the level object's byte +0x44; threads of BroLvl_mons1_Event1IntroVehicles, BroLvl_mons1_JeepCrashSmithDeath; in an SEH frame, its script strings released
void BroLvl_mons1_TargetVehicleNode(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00735460 push 0xFFFFFFFF
    Push(c, 0x364D52u);  // 00735462 push 0x364D52
    c.eax = R32(c.fs_base);  // 00735467 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073546D push eax
    W32(c.fs_base, c.esp);  // 0073546E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00735475 sub esp, 0x1C
    Push(c, c.ebx);  // 00735478 push ebx
    Push(c, c.ebp);  // 00735479 push ebp
    Push(c, c.esi);  // 0073547A push esi
    Push(c, c.edi);  // 0073547B push edi
    Push(c, 0x82DDA8u);  // 0073547C push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00735481 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0073548A);  // 00735485 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 0073548A lea eax, [esp+0x18]
    c.edi = 0u;  // 0073548E xor edi, edi
    Push(c, c.eax);  // 00735490 push eax
    c.ecx = c.esp + 0x44u;  // 00735491 lea ecx, [esp+0x44]
    W32(c.esp + 0x38u, c.edi);  // 00735495 mov [esp+0x38], edi
    CallAt(c, 0x00119E50, 0x0073549E);  // 00735499 call 0x00119E50
    Push(c, c.edi);  // 0073549E push edi
    Push(c, c.edi);  // 0073549F push edi
    c.ecx = c.esp + 0x18u;  // 007354A0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007354A4 push ecx
    Push(c, c.eax);  // 007354A5 push eax
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 007354A6 mov byte ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9221D0u), 0x007354B1);  // 007354AB call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 007354B1 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 007354B4 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 007354B8 mov [esp+0x14], eax
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 007354BC mov byte ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D640, 0x007354C6);  // 007354C1 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007354C6 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 007354CA mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007354D7);  // 007354D2 call 0x0011D640
    c.ebp = R32(c.esp + 0x40u);  // 007354D7 mov ebp, [esp+0x40]
    Push(c, c.ebp);  // 007354DB push ebp
    CallAt(c, 0x0011DB20, 0x007354E1);  // 007354DC call 0x0011DB20
    c.esi = c.eax;  // 007354E1 mov esi, eax
    c.esp = c.esp + 0x4u;  // 007354E3 add esp, 0x04
    if (c.esi == c.edi) {  // 007354E8 jnz 0x007354EF
        c.esi = 0x922E94u;  // 007354EA mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 007354EF push 0xFD2768EA
    c.ecx = c.esi;  // 007354F4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007354FB);  // 007354F6 call 0x0011DB70
    if (c.eax == c.edi) {  // 007354FD jnz 0x0073550D
        Push(c, 0xFFFFFFFFu);  // 007354FF push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 00735501 push 0xFD2768EA
        c.ecx = c.esi;  // 00735506 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0073550D);  // 00735508 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x14u);  // 0073550D mov edx, [esp+0x14]
    W32(c.eax, c.edx);  // 00735511 mov [eax], edx
    c.eax = c.esp + 0x14u;  // 00735513 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00735517 push eax
    Push(c, c.ebp);  // 00735518 push ebp
    CallAt(c, R32(0x92287Cu), 0x0073551F);  // 00735519 call [0x0092287C]
    Push(c, c.ebp);  // 0073551F push ebp
    CallAt(c, R32(0x922880u), 0x00735526);  // 00735520 call [0x00922880]
    SetLow8(c.ebx, uint32_t(R8(0x922ED0u)));  // 00735526 mov bl, byte ptr [0x00922ED0]
    Push(c, 0x10u);  // 0073552C push 0x10
    CallAt(c, R32(0x922928u), 0x00735534);  // 0073552E call [0x00922928]
    c.esp = c.esp + 0x10u;  // 00735534 add esp, 0x10
    if (c.eax != c.edi) {  // 00735539 jz 0x00735550
        W32(c.eax, 0x7F4ADCu);  // 0073553B mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x732A80u);  // 00735541 mov dword ptr [eax+0x04], 0x732A80
        W32(c.eax + 0x8u, c.ebp);  // 00735548 mov [eax+0x08], ebp
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 0073554B mov byte ptr [eax+0x0C], bl
        goto loc_00735552;  // 0073554E jmp 0x00735552
    }
    c.eax = 0u;  // 00735550 xor eax, eax
loc_00735552:
    Push(c, c.edi);  // 00735552 push edi
    Push(c, c.eax);  // 00735553 push eax
    Push(c, c.ebp);  // 00735554 push ebp
    Push(c, c.edi);  // 00735555 push edi
    Push(c, c.edi);  // 00735556 push edi
    Push(c, c.edi);  // 00735557 push edi
    CallAt(c, R32(0x92216Cu), 0x0073555E);  // 00735558 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0073555E add esp, 0x18
    c.ebx = 0u;  // 00735561 xor ebx, ebx
loc_00735563:
    Push(c, c.ebp);  // 00735563 push ebp
    CallAt(c, 0x0011DB20, 0x00735569);  // 00735564 call 0x0011DB20
    c.esi = c.eax;  // 00735569 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0073556B add esp, 0x04
    if (c.esi == c.edi) {  // 00735570 jnz 0x00735577
        c.esi = 0x922E94u;  // 00735572 mov esi, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 00735577 push 0x2D315AF3
    c.ecx = c.esi;  // 0073557C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00735583);  // 0073557E call 0x0011DB70
    if (c.eax == c.edi) {  // 00735585 jnz 0x007355B4
        W32(c.esp + 0x20u, c.edi);  // 00735587 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.edi);  // 0073558B mov [esp+0x24], edi
        W32(c.esp + 0x28u, c.edi);  // 0073558F mov [esp+0x28], edi
        c.ecx = c.esp + 0x20u;  // 00735593 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 00735597 push ecx
        Push(c, 0x2D315AF3u);  // 00735598 push 0x2D315AF3
        c.ecx = c.esi;  // 0073559D mov ecx, esi
        W32(c.esp + 0x3Cu, 0x2u);  // 0073559F mov dword ptr [esp+0x3C], 0x02
        CallAt(c, 0x0045CC80, 0x007355AC);  // 007355A7 call 0x0045CC80
        W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 007355AC mov dword ptr [esp+0x34], 0xFFFFFFFF
    }
    c.eax = R32(c.eax);  // 007355B4 mov eax, [eax]
    c.eax = R32(c.eax + 0x8u);  // 007355B6 mov eax, [eax+0x08]
    c.edx = 0u;  // 007355B9 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 007355BD setl dl
    c.eax = c.edx;  // 007355C0 mov eax, edx
    if (c.eax == c.edi) goto loc_00735732;  // 007355C4 jz 0x00735732
    if (c.ebx != c.edi) goto loc_0073563F;  // 007355CC jnz 0x0073563F
    c.edi = R32(0x922EC0u);  // 007355CE mov edi, [0x00922EC0]
    Push(c, c.ebp);  // 007355D4 push ebp
    CallAt(c, 0x0011DB20, 0x007355DA);  // 007355D5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007355DA add esp, 0x04
    if (c.eax == 0) {  // 007355DF jnz 0x007355E6
        c.eax = 0x922E94u;  // 007355E1 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 007355E6 push 0x2D315AF3
    c.ecx = c.eax;  // 007355EB mov ecx, eax
    CallAt(c, 0x0045CD50, 0x007355F2);  // 007355ED call 0x0045CD50
    c.esi = c.eax;  // 007355F2 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 007355F4 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 007355F9 jnbe 0x00735606
        Push(c, 0x4u);  // 007355FB push 0x04
        Push(c, 0x1u);  // 007355FD push 0x01
        c.ecx = c.esi;  // 007355FF mov ecx, esi
        CallAt(c, 0x00015A90, 0x00735606);  // 00735601 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00735606 mov esi, [esi]
    c.esi = R32(c.esi);  // 00735608 mov esi, [esi]
    Push(c, 0x18u);  // 0073560A push 0x18
    CallAt(c, R32(0x922928u), 0x00735612);  // 0073560C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00735612 add esp, 0x04
    if (c.eax == 0) goto loc_00735622;  // 00735617 jz 0x00735622
    W32(c.eax + 0x4u, 0x713110u);  // 00735619 mov dword ptr [eax+0x04], 0x713110
    goto loc_00735699;  // 00735620 jmp 0x00735699
loc_00735622:
    c.eax = 0u;  // 00735622 xor eax, eax
loc_00735624:
    Push(c, 0x0u);  // 00735624 push 0x00
    Push(c, c.eax);  // 00735626 push eax
    Push(c, c.esi);  // 00735627 push esi
    Push(c, 0x0u);  // 00735628 push 0x00
    Push(c, 0x0u);  // 0073562A push 0x00
    Push(c, 0x0u);  // 0073562C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00735634);  // 0073562E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00735634 add esp, 0x18
    c.edi = 0u;  // 00735637 xor edi, edi
    c.ebx = c.ebx + 1u;  // 00735639 inc ebx
    goto loc_00735563;  // 0073563A jmp 0x00735563
loc_0073563F:
    if (c.ebx != 0x1u) goto loc_007356B4;  // 00735642 jnz 0x007356B4
    c.edi = R32(0x922EC0u);  // 00735644 mov edi, [0x00922EC0]
    Push(c, c.ebp);  // 0073564A push ebp
    CallAt(c, 0x0011DB20, 0x00735650);  // 0073564B call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00735650 add esp, 0x04
    if (c.eax == 0) {  // 00735655 jnz 0x0073565C
        c.eax = 0x922E94u;  // 00735657 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 0073565C push 0x2D315AF3
    c.ecx = c.eax;  // 00735661 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00735668);  // 00735663 call 0x0045CD50
    c.esi = c.eax;  // 00735668 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 0073566E jnbe 0x0073567B
        Push(c, 0x5u);  // 00735670 push 0x05
        Push(c, 0x2u);  // 00735672 push 0x02
        c.ecx = c.esi;  // 00735674 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0073567B);  // 00735676 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0073567B mov eax, [esi]
    c.esi = R32(c.eax + 0x4u);  // 0073567D mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 00735680 add eax, 0x04
    Push(c, 0x18u);  // 00735683 push 0x18
    CallAt(c, R32(0x922928u), 0x0073568B);  // 00735685 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073568B add esp, 0x04
    if (c.eax == 0) goto loc_00735622;  // 00735690 jz 0x00735622
    W32(c.eax + 0x4u, 0x70F6C0u);  // 00735692 mov dword ptr [eax+0x04], 0x70F6C0
loc_00735699:
    W32(c.eax, 0x7FFBE4u);  // 00735699 mov dword ptr [eax], 0x7FFBE4
    W32(c.eax + 0x8u, c.esi);  // 0073569F mov [eax+0x08], esi
    W32(c.eax + 0xCu, c.ebp);  // 007356A2 mov [eax+0x0C], ebp
    W32(c.eax + 0x10u, 0x11u);  // 007356A5 mov dword ptr [eax+0x10], 0x11
    W32(c.eax + 0x14u, c.edi);  // 007356AC mov [eax+0x14], edi
    goto loc_00735624;  // 007356AF jmp 0x00735624
loc_007356B4:
    if (c.ebx == 0x2u) {  // 007356B7 jnz 0x0073572C
        c.eax = R32(0x922EC0u);  // 007356B9 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 007356BE lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 007356C2 push ecx
        c.edx = c.esp + 0x14u;  // 007356C3 lea edx, [esp+0x14]
        W32(c.esp + 0x1Cu, c.eax);  // 007356C7 mov [esp+0x1C], eax
        Push(c, c.edx);  // 007356CB push edx
        c.eax = c.esp + 0x48u;  // 007356CC lea eax, [esp+0x48]
        Push(c, c.eax);  // 007356D0 push eax
        Push(c, c.ebp);  // 007356D1 push ebp
        W32(c.esp + 0x20u, 0x1u);  // 007356D2 mov dword ptr [esp+0x20], 0x01
        CallAt(c, 0x0011DB20, 0x007356DF);  // 007356DA call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 007356DF add esp, 0x04
        if (c.eax == c.edi) {  // 007356E4 jnz 0x007356EB
            c.eax = 0x922E94u;  // 007356E6 mov eax, 0x922E94
        }
        Push(c, 0x2D315AF3u);  // 007356EB push 0x2D315AF3
        c.ecx = c.eax;  // 007356F0 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x007356F7);  // 007356F2 call 0x0045CD50
        c.esi = c.eax;  // 007356F7 mov esi, eax
        if (R32(c.esi + 0x8u) <= 0x2u) {  // 007356FD jnbe 0x0073570A
            Push(c, 0x6u);  // 007356FF push 0x06
            Push(c, 0x3u);  // 00735701 push 0x03
            c.ecx = c.esi;  // 00735703 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0073570A);  // 00735705 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0073570A mov eax, [esi]
        c.edx = R32(c.eax + 0x8u);  // 0073570C mov edx, [eax+0x08]
        Push(c, c.ecx);  // 0073570F push ecx
        c.ecx = c.esp;  // 00735710 mov ecx, esp
        W32(c.esp + 0x2Cu, c.esp);  // 00735712 mov [esp+0x2C], esp
        Push(c, 0x715B00u);  // 00735716 push 0x715B00
        Push(c, c.edi);  // 0073571B push edi
        Push(c, c.edi);  // 0073571C push edi
        c.eax = c.eax + 0x8u;  // 0073571D add eax, 0x08
        Push(c, c.edi);  // 00735720 push edi
        Push(c, c.edi);  // 00735721 push edi
        W32(c.ecx, c.edx);  // 00735722 mov [ecx], edx
        CallAt(c, 0x00660240, 0x00735729);  // 00735724 call 0x00660240
        c.esp = c.esp + 0x24u;  // 00735729 add esp, 0x24
    }
    c.ebx = c.ebx + 1u;  // 0073572C inc ebx
    goto loc_00735563;  // 0073572D jmp 0x00735563
loc_00735732:
    c.ecx = R32(c.esp + 0x2Cu);  // 00735732 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 00735736 pop edi
    c.esi = Pop(c);  // 00735737 pop esi
    c.ebp = Pop(c);  // 00735738 pop ebp
    W32(c.fs_base, c.ecx);  // 00735739 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00735740 pop ebx
    c.esp = c.esp + 0x28u;  // 00735741 add esp, 0x28
    return Ret(c);  // 00735744 ret
}

// BroLvl_mons1_StartFromCheckpointCvar (00738250): calls ScrCall_GScr_GetCvar ("checkpoint"), Scr_HashScriptString, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThreadFunctor1, the script interface's GScr_RestorePlayerLoadout; sets the level object's bytes +0x848, +0x848, +0x848, +0x848, +0x848, +0x848, +0x848, +0x848, +0x848, +0x848, +0x260; threads of BroLvl_mons1_SkipToEvent5MortarRun, BroLvl_mons1_Event9WarpToNode, BroLvl_mons1_Event11WarpToNode; in an SEH frame, its script strings released
void BroLvl_mons1_StartFromCheckpointCvar(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00738250 push 0xFFFFFFFF
    Push(c, 0x3650C5u);  // 00738252 push 0x3650C5
    c.eax = R32(c.fs_base);  // 00738257 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073825D push eax
    W32(c.fs_base, c.esp);  // 0073825E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00738265 sub esp, 0x0C
    c.eax = R32(0x921FDCu);  // 00738268 mov eax, [0x00921FDC]
    Push(c, c.esi);  // 0073826D push esi
    c.ecx = c.esp + 0x4u;  // 0073826E lea ecx, [esp+0x04]
    Push(c, 0x8353B8u);  // 00738272 push 0x8353B8
    Push(c, c.ecx);  // 00738277 push ecx
    W8(c.eax + 0x848u, uint8_t(0x0u));  // 00738278 mov byte ptr [eax+0x848], 0x00
    CallAt(c, 0x0011A6B0, 0x00738284);  // 0073827F call 0x0011A6B0
    c.edx = c.esp + 0xCu;  // 00738284 lea edx, [esp+0x0C]
    Push(c, 0x82E098u);  // 00738288 push 0x82E098
    Push(c, c.edx);  // 0073828D push edx
    W32(c.esp + 0x28u, 0x0u);  // 0073828E mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D7C0, 0x0073829B);  // 00738296 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0073829B add esp, 0x10
    if ((c.eax & 0xFF) != 0) goto loc_00738585;  // 007382A0 jnz 0x00738585
    c.eax = c.esp + 0x4u;  // 007382A6 lea eax, [esp+0x04]
    Push(c, c.eax);  // 007382AA push eax
    c.ecx = c.esp + 0xCu;  // 007382AB lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 007382AF push ecx
    CallAt(c, 0x0011D8B0, 0x007382B5);  // 007382B0 call 0x0011D8B0
    c.eax = R32(c.esp + 0x10u);  // 007382B5 mov eax, [esp+0x10]
    c.esp = c.esp + 0x8u;  // 007382B9 add esp, 0x08
    if (c.eax != 0xD3C88A4Eu) goto loc_0073831A;  // 007382C1 jnz 0x0073831A
    c.edx = R32(0x921FDCu);  // 007382C3 mov edx, [0x00921FDC]
    W8(c.edx + 0x848u, uint8_t(0x1u));  // 007382C9 mov byte ptr [edx+0x848], 0x01
    c.eax = R32(0x921FDCu);  // 007382D0 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 007382D7 jz 0x007382DE
        c.eax = c.eax + 0x4u;  // 007382D9 add eax, 0x04
        goto loc_007382E0;  // 007382DC jmp 0x007382E0
    }
    c.eax = 0u;  // 007382DE xor eax, eax
loc_007382E0:
    c.esi = R32(c.eax);  // 007382E0 mov esi, [eax]
    Push(c, 0xCu);  // 007382E2 push 0x0C
    CallAt(c, R32(0x922928u), 0x007382EA);  // 007382E4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007382EA add esp, 0x04
    if (c.eax != 0) {  // 007382EF jz 0x00738303
        W32(c.eax, 0x7F5BA0u);  // 007382F1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x738170u);  // 007382F7 mov dword ptr [eax+0x04], 0x738170
        W32(c.eax + 0x8u, c.esi);  // 007382FE mov [eax+0x08], esi
        goto loc_00738305;  // 00738301 jmp 0x00738305
    }
    c.eax = 0u;  // 00738303 xor eax, eax
loc_00738305:
    Push(c, 0x0u);  // 00738305 push 0x00
    Push(c, c.eax);  // 00738307 push eax
    Push(c, c.esi);  // 00738308 push esi
    Push(c, 0x0u);  // 00738309 push 0x00
    Push(c, 0x0u);  // 0073830B push 0x00
    Push(c, 0x0u);  // 0073830D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00738315);  // 0073830F call [0x0092216C]
    goto loc_00738566;  // 00738315 jmp 0x00738566
loc_0073831A:
    if (c.eax == 0xD3C72AEEu) {  // 0073831F jnz 0x0073835D
        c.eax = R32(0x921FDCu);  // 00738321 mov eax, [0x00921FDC]
        W8(c.eax + 0x848u, uint8_t(0x1u));  // 00738326 mov byte ptr [eax+0x848], 0x01
        c.eax = R32(0x921FDCu);  // 0073832D mov eax, [0x00921FDC]
        if (c.eax != 0) {  // 00738334 jz 0x0073834A
            Push(c, c.ecx);  // 00738336 push ecx
            W32(c.esp + 0x10u, c.esp);  // 00738337 mov [esp+0x10], esp
            c.ecx = c.esp;  // 0073833B mov ecx, esp
            c.eax = c.eax + 0x4u;  // 0073833D add eax, 0x04
            Push(c, 0x7353A0u);  // 00738340 push 0x7353A0
            goto loc_00738555;  // 00738345 jmp 0x00738555
        }
        Push(c, c.ecx);  // 0073834A push ecx
        W32(c.esp + 0x10u, c.esp);  // 0073834B mov [esp+0x10], esp
        c.ecx = c.esp;  // 0073834F mov ecx, esp
        c.eax = 0u;  // 00738351 xor eax, eax
        Push(c, 0x7353A0u);  // 00738353 push 0x7353A0
        goto loc_00738555;  // 00738358 jmp 0x00738555
    }
    if (c.eax == 0x78E55DEBu) {  // 00738362 jnz 0x007383A0
        c.eax = R32(0x921FDCu);  // 00738364 mov eax, [0x00921FDC]
        W8(c.eax + 0x848u, uint8_t(0x1u));  // 00738369 mov byte ptr [eax+0x848], 0x01
        c.eax = R32(0x921FDCu);  // 00738370 mov eax, [0x00921FDC]
        if (c.eax != 0) {  // 00738377 jz 0x0073838D
            Push(c, c.ecx);  // 00738379 push ecx
            W32(c.esp + 0x10u, c.esp);  // 0073837A mov [esp+0x10], esp
            c.ecx = c.esp;  // 0073837E mov ecx, esp
            c.eax = c.eax + 0x4u;  // 00738380 add eax, 0x04
            Push(c, 0x730BD0u);  // 00738383 push 0x730BD0
            goto loc_00738555;  // 00738388 jmp 0x00738555
        }
        Push(c, c.ecx);  // 0073838D push ecx
        W32(c.esp + 0x10u, c.esp);  // 0073838E mov [esp+0x10], esp
        c.ecx = c.esp;  // 00738392 mov ecx, esp
        c.eax = 0u;  // 00738394 xor eax, eax
        Push(c, 0x730BD0u);  // 00738396 push 0x730BD0
        goto loc_00738555;  // 0073839B jmp 0x00738555
    }
    if (c.eax == 0x5E316603u) {  // 007383A5 jnz 0x007383E3
        c.eax = R32(0x921FDCu);  // 007383A7 mov eax, [0x00921FDC]
        W8(c.eax + 0x848u, uint8_t(0x1u));  // 007383AC mov byte ptr [eax+0x848], 0x01
        c.eax = R32(0x921FDCu);  // 007383B3 mov eax, [0x00921FDC]
        if (c.eax != 0) {  // 007383BA jz 0x007383D0
            Push(c, c.ecx);  // 007383BC push ecx
            W32(c.esp + 0x10u, c.esp);  // 007383BD mov [esp+0x10], esp
            c.ecx = c.esp;  // 007383C1 mov ecx, esp
            c.eax = c.eax + 0x4u;  // 007383C3 add eax, 0x04
            Push(c, 0x72F630u);  // 007383C6 push 0x72F630
            goto loc_00738555;  // 007383CB jmp 0x00738555
        }
        Push(c, c.ecx);  // 007383D0 push ecx
        W32(c.esp + 0x10u, c.esp);  // 007383D1 mov [esp+0x10], esp
        c.ecx = c.esp;  // 007383D5 mov ecx, esp
        c.eax = 0u;  // 007383D7 xor eax, eax
        Push(c, 0x72F630u);  // 007383D9 push 0x72F630
        goto loc_00738555;  // 007383DE jmp 0x00738555
    }
    if (c.eax == 0x78E55DE8u) {  // 007383E8 jnz 0x00738426
        c.eax = R32(0x921FDCu);  // 007383EA mov eax, [0x00921FDC]
        W8(c.eax + 0x848u, uint8_t(0x1u));  // 007383EF mov byte ptr [eax+0x848], 0x01
        c.eax = R32(0x921FDCu);  // 007383F6 mov eax, [0x00921FDC]
        if (c.eax != 0) {  // 007383FD jz 0x00738413
            Push(c, c.ecx);  // 007383FF push ecx
            W32(c.esp + 0x10u, c.esp);  // 00738400 mov [esp+0x10], esp
            c.ecx = c.esp;  // 00738404 mov ecx, esp
            c.eax = c.eax + 0x4u;  // 00738406 add eax, 0x04
            Push(c, 0x72EB10u);  // 00738409 push 0x72EB10
            goto loc_00738555;  // 0073840E jmp 0x00738555
        }
        Push(c, c.ecx);  // 00738413 push ecx
        W32(c.esp + 0x10u, c.esp);  // 00738414 mov [esp+0x10], esp
        c.ecx = c.esp;  // 00738418 mov ecx, esp
        c.eax = 0u;  // 0073841A xor eax, eax
        Push(c, 0x72EB10u);  // 0073841C push 0x72EB10
        goto loc_00738555;  // 00738421 jmp 0x00738555
    }
    if (c.eax == 0x78E55DE9u) {  // 0073842B jnz 0x00738469
        c.eax = R32(0x921FDCu);  // 0073842D mov eax, [0x00921FDC]
        W8(c.eax + 0x848u, uint8_t(0x1u));  // 00738432 mov byte ptr [eax+0x848], 0x01
        c.eax = R32(0x921FDCu);  // 00738439 mov eax, [0x00921FDC]
        if (c.eax != 0) {  // 00738440 jz 0x00738456
            Push(c, c.ecx);  // 00738442 push ecx
            W32(c.esp + 0x10u, c.esp);  // 00738443 mov [esp+0x10], esp
            c.ecx = c.esp;  // 00738447 mov ecx, esp
            c.eax = c.eax + 0x4u;  // 00738449 add eax, 0x04
            Push(c, 0x72D990u);  // 0073844C push 0x72D990
            goto loc_00738555;  // 00738451 jmp 0x00738555
        }
        Push(c, c.ecx);  // 00738456 push ecx
        W32(c.esp + 0x10u, c.esp);  // 00738457 mov [esp+0x10], esp
        c.ecx = c.esp;  // 0073845B mov ecx, esp
        c.eax = 0u;  // 0073845D xor eax, eax
        Push(c, 0x72D990u);  // 0073845F push 0x72D990
        goto loc_00738555;  // 00738464 jmp 0x00738555
    }
    if (c.eax == 0x78E55DEEu) {  // 0073846E jnz 0x007384AC
        c.eax = R32(0x921FDCu);  // 00738470 mov eax, [0x00921FDC]
        W8(c.eax + 0x848u, uint8_t(0x1u));  // 00738475 mov byte ptr [eax+0x848], 0x01
        c.eax = R32(0x921FDCu);  // 0073847C mov eax, [0x00921FDC]
        if (c.eax != 0) {  // 00738483 jz 0x00738499
            Push(c, c.ecx);  // 00738485 push ecx
            W32(c.esp + 0x10u, c.esp);  // 00738486 mov [esp+0x10], esp
            c.ecx = c.esp;  // 0073848A mov ecx, esp
            c.eax = c.eax + 0x4u;  // 0073848C add eax, 0x04
            Push(c, 0x72B220u);  // 0073848F push 0x72B220
            goto loc_00738555;  // 00738494 jmp 0x00738555
        }
        Push(c, c.ecx);  // 00738499 push ecx
        W32(c.esp + 0x10u, c.esp);  // 0073849A mov [esp+0x10], esp
        c.ecx = c.esp;  // 0073849E mov ecx, esp
        c.eax = 0u;  // 007384A0 xor eax, eax
        Push(c, 0x72B220u);  // 007384A2 push 0x72B220
        goto loc_00738555;  // 007384A7 jmp 0x00738555
    }
    if (c.eax == 0x79355DCEu) {  // 007384B1 jnz 0x007384E9
        c.eax = R32(0x921FDCu);  // 007384B3 mov eax, [0x00921FDC]
        W8(c.eax + 0x848u, uint8_t(0x1u));  // 007384B8 mov byte ptr [eax+0x848], 0x01
        c.eax = R32(0x921FDCu);  // 007384BF mov eax, [0x00921FDC]
        if (c.eax != 0) {  // 007384C6 jz 0x007384D9
            Push(c, c.ecx);  // 007384C8 push ecx
            W32(c.esp + 0x10u, c.esp);  // 007384C9 mov [esp+0x10], esp
            c.ecx = c.esp;  // 007384CD mov ecx, esp
            c.eax = c.eax + 0x4u;  // 007384CF add eax, 0x04
            Push(c, 0x729B90u);  // 007384D2 push 0x729B90
            goto loc_00738555;  // 007384D7 jmp 0x00738555
        }
        Push(c, c.ecx);  // 007384D9 push ecx
        W32(c.esp + 0x10u, c.esp);  // 007384DA mov [esp+0x10], esp
        c.ecx = c.esp;  // 007384DE mov ecx, esp
        c.eax = 0u;  // 007384E0 xor eax, eax
        Push(c, 0x729B90u);  // 007384E2 push 0x729B90
        goto loc_00738555;  // 007384E7 jmp 0x00738555
    }
    if (c.eax == 0x169F676Bu) {  // 007384EE jnz 0x00738526
        c.eax = R32(0x921FDCu);  // 007384F0 mov eax, [0x00921FDC]
        W8(c.eax + 0x848u, uint8_t(0x1u));  // 007384F5 mov byte ptr [eax+0x848], 0x01
        c.eax = R32(0x921FDCu);  // 007384FC mov eax, [0x00921FDC]
        if (c.eax != 0) {  // 00738503 jz 0x00738516
            Push(c, c.ecx);  // 00738505 push ecx
            W32(c.esp + 0x10u, c.esp);  // 00738506 mov [esp+0x10], esp
            c.ecx = c.esp;  // 0073850A mov ecx, esp
            c.eax = c.eax + 0x4u;  // 0073850C add eax, 0x04
            Push(c, 0x727650u);  // 0073850F push 0x727650
            goto loc_00738555;  // 00738514 jmp 0x00738555
        }
        Push(c, c.ecx);  // 00738516 push ecx
        W32(c.esp + 0x10u, c.esp);  // 00738517 mov [esp+0x10], esp
        c.ecx = c.esp;  // 0073851B mov ecx, esp
        c.eax = 0u;  // 0073851D xor eax, eax
        Push(c, 0x727650u);  // 0073851F push 0x727650
        goto loc_00738555;  // 00738524 jmp 0x00738555
    }
    if (c.eax != 0xD3EDB4E0u) goto loc_00738569;  // 0073852B jnz 0x00738569
    c.eax = R32(0x921FDCu);  // 0073852D mov eax, [0x00921FDC]
    W8(c.eax + 0x848u, uint8_t(0x1u));  // 00738532 mov byte ptr [eax+0x848], 0x01
    c.eax = R32(0x921FDCu);  // 00738539 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 00738540 jz 0x00738547
        c.eax = c.eax + 0x4u;  // 00738542 add eax, 0x04
        goto loc_00738549;  // 00738545 jmp 0x00738549
    }
    c.eax = 0u;  // 00738547 xor eax, eax
loc_00738549:
    Push(c, c.ecx);  // 00738549 push ecx
    W32(c.esp + 0x10u, c.esp);  // 0073854A mov [esp+0x10], esp
    c.ecx = c.esp;  // 0073854E mov ecx, esp
    Push(c, 0x724A30u);  // 00738550 push 0x724A30
loc_00738555:
    c.edx = R32(c.eax);  // 00738555 mov edx, [eax]
    Push(c, 0x0u);  // 00738557 push 0x00
    Push(c, 0x0u);  // 00738559 push 0x00
    Push(c, 0x0u);  // 0073855B push 0x00
    Push(c, 0x0u);  // 0073855D push 0x00
    W32(c.ecx, c.edx);  // 0073855F mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00738566);  // 00738561 call 0x0011A910
loc_00738566:
    c.esp = c.esp + 0x18u;  // 00738566 add esp, 0x18
loc_00738569:
    c.eax = R32(0x921FDCu);  // 00738569 mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x848u)));  // 0073856E mov cl, byte ptr [eax+0x848]
    if ((c.ecx & 0xFF) == 0) goto loc_00738585;  // 00738576 jz 0x00738585
    W8(c.eax + 0x260u, uint8_t(0x1u));  // 00738578 mov byte ptr [eax+0x260], 0x01
    CallAt(c, R32(0x922324u), 0x00738585);  // 0073857F call [0x00922324]
loc_00738585:
    c.ecx = c.esp + 0x4u;  // 00738585 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00738589 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00738596);  // 00738591 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00738596 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0073859A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007385A1 pop esi
    c.esp = c.esp + 0x18u;  // 007385A2 add esp, 0x18
    return Ret(c);  // 007385A5 ret
}

// LevelScript_mons1_Main (00739420): calls Scr_Alloc, 0x73CF80, Scr_Alloc, anim_wad_Anim_Ctor_PROLOGUE, the script interface's GScr_GetLevelEnt8Handle, the script interface's GScr_GetPlayerHandle, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread ("InternalMain", "entrypoint.inl"); threads of LevelScript_mons1_InternalMain; in an SEH frame, its script strings released
void LevelScript_mons1_Main(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00739420 push 0xFFFFFFFF
    Push(c, 0x365181u);  // 00739422 push 0x365181
    c.eax = R32(c.fs_base);  // 00739427 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073942D push eax
    W32(c.fs_base, c.esp);  // 0073942E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00739435 push ecx
    Push(c, 0x4u);  // 00739436 push 0x04
    Push(c, 0xABCu);  // 00739438 push 0xABC
    CallAt(c, 0x002FB3D0, 0x00739442);  // 0073943D call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 00739442 add esp, 0x08
    W32(c.esp, c.eax);  // 00739445 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0073944A mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00739452 jz 0x0073945D
        c.ecx = c.eax;  // 00739454 mov ecx, eax
        CallAt(c, 0x0073CF80, 0x0073945B);  // 00739456 call 0x0073CF80
        goto loc_0073945F;  // 0073945B jmp 0x0073945F
    }
    c.eax = 0u;  // 0073945D xor eax, eax
loc_0073945F:
    Push(c, c.esi);  // 0073945F push esi
    Push(c, 0x4u);  // 00739460 push 0x04
    Push(c, 0x19Cu);  // 00739462 push 0x19C
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00739467 mov dword ptr [esp+0x18], 0xFFFFFFFF
    W32(0x921FE4u, c.eax);  // 0073946F mov [0x00921FE4], eax
    W32(0x921FDCu, c.eax);  // 00739474 mov [0x00921FDC], eax
    W32(0x922EF8u, c.eax);  // 00739479 mov [0x00922EF8], eax
    W32(0x922EE0u, c.eax);  // 0073947E mov [0x00922EE0], eax
    CallAt(c, 0x002FB3D0, 0x00739488);  // 00739483 call 0x002FB3D0
    c.esi = c.eax;  // 00739488 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0073948A add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 0073948D mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x1u);  // 00739493 mov dword ptr [esp+0x10], 0x01
    if (ua != 0) {  // 0073949B jz 0x007394AE
        c.ecx = c.esi;  // 0073949D mov ecx, esi
        CallAt(c, 0x0045D710, 0x007394A4);  // 0073949F call 0x0045D710
        W32(c.esi, 0x81BB60u);  // 007394A4 mov dword ptr [esi], 0x81BB60
        c.eax = c.esi;  // 007394AA mov eax, esi
        goto loc_007394B0;  // 007394AC jmp 0x007394B0
    }
    c.eax = 0u;  // 007394AE xor eax, eax
loc_007394B0:
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 007394B0 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921FE8u, c.eax);  // 007394B8 mov [0x00921FE8], eax
    W32(0x921FE0u, c.eax);  // 007394BD mov [0x00921FE0], eax
    W32(0x922EFCu, c.eax);  // 007394C2 mov [0x00922EFC], eax
    W32(0x922EE4u, c.eax);  // 007394C7 mov [0x00922EE4], eax
    CallAt(c, R32(0x9229ECu), 0x007394D2);  // 007394CC call [0x009229EC]
    c.ecx = R32(0x921FE4u);  // 007394D2 mov ecx, [0x00921FE4]
    W32(c.ecx + 0x4u, c.eax);  // 007394D8 mov [ecx+0x04], eax
    CallAt(c, R32(0x9229F0u), 0x007394E1);  // 007394DB call [0x009229F0]
    Push(c, 0xCu);  // 007394E1 push 0x0C
    W32(0x922EECu, c.eax);  // 007394E3 mov [0x00922EEC], eax
    W32(0x9236DCu, c.eax);  // 007394E8 mov [0x009236DC], eax
    W32(0x921FFCu, c.eax);  // 007394ED mov [0x00921FFC], eax
    CallAt(c, R32(0x922928u), 0x007394F8);  // 007394F2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007394F8 add esp, 0x04
    ua = c.eax;
    c.esi = Pop(c);  // 007394FD pop esi
    if (ua == 0) goto loc_00739525;  // 007394FE jz 0x00739525
    c.ecx = R32(0x921FE4u);  // 00739500 mov ecx, [0x00921FE4]
    if (c.ecx != 0) {  // 00739508 jz 0x0073950F
        c.ecx = c.ecx + 0x4u;  // 0073950A add ecx, 0x04
        goto loc_00739511;  // 0073950D jmp 0x00739511
    }
    c.ecx = 0u;  // 0073950F xor ecx, ecx
loc_00739511:
    W32(c.eax, 0x7F5BA0u);  // 00739511 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x739410u);  // 00739517 mov dword ptr [eax+0x04], 0x739410
    c.edx = R32(c.ecx);  // 0073951E mov edx, [ecx]
    W32(c.eax + 0x8u, c.edx);  // 00739520 mov [eax+0x08], edx
    goto loc_00739527;  // 00739523 jmp 0x00739527
loc_00739525:
    c.eax = 0u;  // 00739525 xor eax, eax
loc_00739527:
    c.ecx = R32(0x921FE4u);  // 00739527 mov ecx, [0x00921FE4]
    c.ecx = R32(c.ecx + 0x4u);  // 0073952D mov ecx, [ecx+0x04]
    Push(c, 0x1u);  // 00739530 push 0x01
    Push(c, c.eax);  // 00739532 push eax
    Push(c, c.ecx);  // 00739533 push ecx
    Push(c, 0x7F8B1Cu);  // 00739534 push 0x7F8B1C
    Push(c, 0x0u);  // 00739539 push 0x00
    Push(c, 0x7F8B0Cu);  // 0073953B push 0x7F8B0C
    CallAt(c, R32(0x92216Cu), 0x00739546);  // 00739540 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00739546 mov ecx, [esp+0x1C]
    W32(0x9229D8u, c.eax);  // 0073954A mov [0x009229D8], eax
    W32(c.fs_base, c.ecx);  // 0073954F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00739556 add esp, 0x28
    return Ret(c);  // 00739559 ret
}

// AeThreadFunctor6_ent_ent_b_str_ent_str_MONS1_Ctor (00739950): calls ; sets the level object's byte +0x14; in an SEH frame, its script strings released (ret 0x1C)
void AeThreadFunctor6_ent_ent_b_str_ent_str_MONS1_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00739950 push 0xFFFFFFFF
    Push(c, 0x3651A3u);  // 00739952 push 0x3651A3
    c.eax = R32(c.fs_base);  // 00739957 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073995D push eax
    W32(c.fs_base, c.esp);  // 0073995E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00739965 push ecx
    Push(c, c.esi);  // 00739966 push esi
    c.esi = c.ecx;  // 00739967 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00739969 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0073996D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00739971 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 00739975 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 00739978 mov eax, [esp+0x20]
    W32(c.esi, 0x81A348u);  // 0073997C mov dword ptr [esi], 0x81A348
    c.edx = R32(c.ecx);  // 00739982 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 00739984 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 00739987 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 00739989 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0073998D mov [esi+0x0C], ecx
    c.ecx = R32(c.esp + 0x28u);  // 00739990 mov ecx, [esp+0x28]
    SetLow8(c.eax, uint32_t(R8(c.edx)));  // 00739994 mov al, byte ptr [edx]
    Push(c, c.ecx);  // 00739996 push ecx
    c.ecx = c.esi + 0x14u;  // 00739997 lea ecx, [esi+0x14]
    W32(c.esp + 0x14u, 0x0u);  // 0073999A mov dword ptr [esp+0x14], 0x00
    W8(c.esi + 0x10u, uint8_t((c.eax & 0xFF)));  // 007399A2 mov byte ptr [esi+0x10], al
    CallAt(c, 0x0011D5E0, 0x007399AA);  // 007399A5 call 0x0011D5E0
    c.edx = R32(c.esp + 0x2Cu);  // 007399AA mov edx, [esp+0x2C]
    c.ecx = R32(c.esp + 0x30u);  // 007399AE mov ecx, [esp+0x30]
    c.eax = R32(c.edx);  // 007399B2 mov eax, [edx]
    Push(c, c.ecx);  // 007399B4 push ecx
    c.ecx = c.esi + 0x1Cu;  // 007399B5 lea ecx, [esi+0x1C]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 007399B8 mov byte ptr [esp+0x14], 0x01
    W32(c.esi + 0x18u, c.eax);  // 007399BD mov [esi+0x18], eax
    CallAt(c, 0x0011D5E0, 0x007399C5);  // 007399C0 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 007399C5 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 007399C9 mov eax, esi
    c.esi = Pop(c);  // 007399CB pop esi
    W32(c.fs_base, c.ecx);  // 007399CC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 007399D3 add esp, 0x10
    return Ret(c, 0x1C);  // 007399D6 ret 0x1C
}

// AeThreadFunctor6_ent_ent_b_str_ent_str_MONS1_Invoke (007399E0): calls a call through [esi+0x04]; in an SEH frame, its script strings released
void AeThreadFunctor6_ent_ent_b_str_ent_str_MONS1_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007399E0 push 0xFFFFFFFF
    Push(c, 0x3652C8u);  // 007399E2 push 0x3652C8
    c.eax = R32(c.fs_base);  // 007399E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007399ED push eax
    W32(c.fs_base, c.esp);  // 007399EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007399F5 sub esp, 0x08
    Push(c, c.esi);  // 007399F8 push esi
    c.esi = c.ecx;  // 007399F9 mov esi, ecx
    Push(c, c.ecx);  // 007399FB push ecx
    c.eax = c.esi + 0x1Cu;  // 007399FC lea eax, [esi+0x1C]
    c.ecx = c.esp;  // 007399FF mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00739A01 mov [esp+0x08], esp
    Push(c, c.eax);  // 00739A05 push eax
    CallAt(c, 0x0011D5E0, 0x00739A0B);  // 00739A06 call 0x0011D5E0
    Push(c, c.ecx);  // 00739A0B push ecx
    c.ecx = R32(c.esi + 0x18u);  // 00739A0C mov ecx, [esi+0x18]
    W32(c.esp + 0x10u, c.esp);  // 00739A0F mov [esp+0x10], esp
    c.eax = c.esp;  // 00739A13 mov eax, esp
    Push(c, c.ecx);  // 00739A15 push ecx
    W32(c.eax, c.ecx);  // 00739A16 mov [eax], ecx
    c.edx = c.esi + 0x14u;  // 00739A18 lea edx, [esi+0x14]
    c.ecx = c.esp;  // 00739A1B mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00739A1D mov [esp+0x14], esp
    Push(c, c.edx);  // 00739A21 push edx
    W32(c.esp + 0x24u, 0x0u);  // 00739A22 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x00739A2F);  // 00739A2A call 0x0011D5E0
    c.eax = 0u;  // 00739A2F xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x10u)));  // 00739A31 mov al, byte ptr [esi+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00739A34 mov dword ptr [esp+0x20], 0xFFFFFFFF
    Push(c, c.eax);  // 00739A3C push eax
    Push(c, c.ecx);  // 00739A3D push ecx
    c.ecx = R32(c.esi + 0xCu);  // 00739A3E mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 00739A41 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00739A43 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00739A47 mov [eax], ecx
    c.edx = R32(c.esi + 0x8u);  // 00739A49 mov edx, [esi+0x08]
    Push(c, c.ecx);  // 00739A4C push ecx
    c.eax = c.esp;  // 00739A4D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00739A4F mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 00739A53 mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x00739A58);  // 00739A55 call [esi+0x04]
    c.ecx = R32(c.esp + 0x24u);  // 00739A58 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 00739A5C add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00739A5F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00739A66 pop esi
    c.esp = c.esp + 0x14u;  // 00739A67 add esp, 0x14
    return Ret(c);  // 00739A6A ret
}

// AeThreadFunctor4_ent_ent_ent_str_Invoke_MONS1 (00739AE0): calls a call through [esi+0x04]
void AeThreadFunctor4_ent_ent_ent_str_Invoke_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 00739AE0 push ecx
    Push(c, c.esi);  // 00739AE1 push esi
    c.esi = c.ecx;  // 00739AE2 mov esi, ecx
    Push(c, c.ecx);  // 00739AE4 push ecx
    c.eax = c.esi + 0x14u;  // 00739AE5 lea eax, [esi+0x14]
    c.ecx = c.esp;  // 00739AE8 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00739AEA mov [esp+0x08], esp
    Push(c, c.eax);  // 00739AEE push eax
    CallAt(c, 0x0011D5E0, 0x00739AF4);  // 00739AEF call 0x0011D5E0
    Push(c, c.ecx);  // 00739AF4 push ecx
    c.ecx = R32(c.esi + 0x10u);  // 00739AF5 mov ecx, [esi+0x10]
    c.eax = c.esp;  // 00739AF8 mov eax, esp
    W32(c.eax, c.ecx);  // 00739AFA mov [eax], ecx
    c.edx = R32(c.esi + 0xCu);  // 00739AFC mov edx, [esi+0x0C]
    W32(c.esp + 0xCu, c.esp);  // 00739AFF mov [esp+0x0C], esp
    Push(c, c.ecx);  // 00739B03 push ecx
    c.eax = c.esp;  // 00739B04 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00739B06 mov [esp+0x10], esp
    Push(c, c.ecx);  // 00739B0A push ecx
    W32(c.eax, c.edx);  // 00739B0B mov [eax], edx
    c.ecx = R32(c.esi + 0x8u);  // 00739B0D mov ecx, [esi+0x08]
    c.eax = c.esp;  // 00739B10 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00739B12 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00739B16 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x00739B1B);  // 00739B18 call [esi+0x04]
    c.esp = c.esp + 0x10u;  // 00739B1B add esp, 0x10
    c.esi = Pop(c);  // 00739B1E pop esi
    c.ecx = Pop(c);  // 00739B1F pop ecx
    return Ret(c);  // 00739B20 ret
}

// AeThreadFunctor10_vt0081a360_MONS1_Ctor (00739B30): calls ; sets the level object's byte +0x14; in an SEH frame, its script strings released (ret 0x2C)
void AeThreadFunctor10_vt0081a360_MONS1_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00739B30 push 0xFFFFFFFF
    Push(c, 0x365359u);  // 00739B32 push 0x365359
    c.eax = R32(c.fs_base);  // 00739B37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00739B3D push eax
    W32(c.fs_base, c.esp);  // 00739B3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00739B45 push ecx
    Push(c, c.esi);  // 00739B46 push esi
    c.esi = c.ecx;  // 00739B47 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00739B49 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 00739B4D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00739B51 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 00739B55 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 00739B58 mov eax, [esp+0x20]
    W32(c.esi, 0x81A360u);  // 00739B5C mov dword ptr [esi], 0x81A360
    c.edx = R32(c.ecx);  // 00739B62 mov edx, [ecx]
    Push(c, c.eax);  // 00739B64 push eax
    c.ecx = c.esi + 0xCu;  // 00739B65 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 00739B68 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 00739B70 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x00739B78);  // 00739B73 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 00739B78 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 00739B7C push ecx
    c.ecx = c.esi + 0x10u;  // 00739B7D lea ecx, [esi+0x10]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 00739B80 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x00739B8A);  // 00739B85 call 0x0011D5E0
    c.edx = R32(c.esp + 0x28u);  // 00739B8A mov edx, [esp+0x28]
    c.eax = R32(c.edx);  // 00739B8E mov eax, [edx]
    c.ecx = R32(c.esp + 0x2Cu);  // 00739B90 mov ecx, [esp+0x2C]
    W32(c.esi + 0x14u, c.eax);  // 00739B94 mov [esi+0x14], eax
    c.edx = R32(c.ecx);  // 00739B97 mov edx, [ecx]
    c.eax = R32(c.esp + 0x30u);  // 00739B99 mov eax, [esp+0x30]
    Push(c, c.eax);  // 00739B9D push eax
    c.ecx = c.esi + 0x1Cu;  // 00739B9E lea ecx, [esi+0x1C]
    W8(c.esp + 0x14u, uint8_t(0x2u));  // 00739BA1 mov byte ptr [esp+0x14], 0x02
    W32(c.esi + 0x18u, c.edx);  // 00739BA6 mov [esi+0x18], edx
    CallAt(c, 0x0011D5E0, 0x00739BAE);  // 00739BA9 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x34u);  // 00739BAE mov ecx, [esp+0x34]
    c.edx = R32(c.ecx);  // 00739BB2 mov edx, [ecx]
    c.eax = R32(c.esp + 0x38u);  // 00739BB4 mov eax, [esp+0x38]
    W32(c.esi + 0x20u, c.edx);  // 00739BB8 mov [esi+0x20], edx
    c.ecx = R32(c.eax);  // 00739BBB mov ecx, [eax]
    c.edx = R32(c.esp + 0x3Cu);  // 00739BBD mov edx, [esp+0x3C]
    W32(c.esi + 0x24u, c.ecx);  // 00739BC1 mov [esi+0x24], ecx
    Push(c, c.edx);  // 00739BC4 push edx
    c.ecx = c.esi + 0x28u;  // 00739BC5 lea ecx, [esi+0x28]
    W8(c.esp + 0x14u, uint8_t(0x3u));  // 00739BC8 mov byte ptr [esp+0x14], 0x03
    CallAt(c, 0x0011D5E0, 0x00739BD2);  // 00739BCD call 0x0011D5E0
    c.eax = R32(c.esp + 0x40u);  // 00739BD2 mov eax, [esp+0x40]
    c.ecx = R32(c.eax);  // 00739BD6 mov ecx, [eax]
    W32(c.esi + 0x2Cu, c.ecx);  // 00739BD8 mov [esi+0x2C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 00739BDB mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00739BDF mov eax, esi
    c.esi = Pop(c);  // 00739BE1 pop esi
    W32(c.fs_base, c.ecx);  // 00739BE2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00739BE9 add esp, 0x10
    return Ret(c, 0x2C);  // 00739BEC ret 0x2C
}

// AeThreadFunctor10_vt0081a360_MONS1_Invoke (00739BF0): calls a call through [esi+0x04]; sets the level object's byte +0x40; in an SEH frame, its script strings released
void AeThreadFunctor10_vt0081a360_MONS1_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00739BF0 push 0xFFFFFFFF
    Push(c, 0x3651C8u);  // 00739BF2 push 0x3651C8
    c.eax = R32(c.fs_base);  // 00739BF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00739BFD push eax
    W32(c.fs_base, c.esp);  // 00739BFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00739C05 sub esp, 0x10
    Push(c, c.esi);  // 00739C08 push esi
    c.esi = c.ecx;  // 00739C09 mov esi, ecx
    c.eax = R32(c.esi + 0x2Cu);  // 00739C0B mov eax, [esi+0x2C]
    Push(c, c.eax);  // 00739C0E push eax
    Push(c, c.ecx);  // 00739C0F push ecx
    c.edx = c.esi + 0x28u;  // 00739C10 lea edx, [esi+0x28]
    c.ecx = c.esp;  // 00739C13 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00739C15 mov [esp+0x0C], esp
    Push(c, c.edx);  // 00739C19 push edx
    CallAt(c, 0x0011D5E0, 0x00739C1F);  // 00739C1A call 0x0011D5E0
    c.eax = R32(c.esi + 0x24u);  // 00739C1F mov eax, [esi+0x24]
    c.ecx = R32(c.esi + 0x20u);  // 00739C22 mov ecx, [esi+0x20]
    Push(c, c.eax);  // 00739C25 push eax
    Push(c, c.ecx);  // 00739C26 push ecx
    Push(c, c.ecx);  // 00739C27 push ecx
    c.edx = c.esi + 0x1Cu;  // 00739C28 lea edx, [esi+0x1C]
    c.ecx = c.esp;  // 00739C2B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00739C2D mov [esp+0x1C], esp
    Push(c, c.edx);  // 00739C31 push edx
    W32(c.esp + 0x34u, 0x0u);  // 00739C32 mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D5E0, 0x00739C3F);  // 00739C3A call 0x0011D5E0
    c.eax = R32(c.esi + 0x18u);  // 00739C3F mov eax, [esi+0x18]
    c.ecx = R32(c.esi + 0x14u);  // 00739C42 mov ecx, [esi+0x14]
    Push(c, c.eax);  // 00739C45 push eax
    Push(c, c.ecx);  // 00739C46 push ecx
    Push(c, c.ecx);  // 00739C47 push ecx
    c.edx = c.esi + 0x10u;  // 00739C48 lea edx, [esi+0x10]
    c.ecx = c.esp;  // 00739C4B mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00739C4D mov [esp+0x2C], esp
    Push(c, c.edx);  // 00739C51 push edx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00739C52 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D5E0, 0x00739C5C);  // 00739C57 call 0x0011D5E0
    Push(c, c.ecx);  // 00739C5C push ecx
    c.eax = c.esi + 0xCu;  // 00739C5D lea eax, [esi+0x0C]
    c.ecx = c.esp;  // 00739C60 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00739C62 mov [esp+0x34], esp
    Push(c, c.eax);  // 00739C66 push eax
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 00739C67 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D5E0, 0x00739C71);  // 00739C6C call 0x0011D5E0
    Push(c, c.ecx);  // 00739C71 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 00739C72 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 00739C75 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00739C77 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 00739C7B mov [eax], ecx
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00739C7D mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x00739C88);  // 00739C85 call [esi+0x04]
    c.ecx = R32(c.esp + 0x3Cu);  // 00739C88 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x28u;  // 00739C8C add esp, 0x28
    W32(c.fs_base, c.ecx);  // 00739C8F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00739C96 pop esi
    c.esp = c.esp + 0x1Cu;  // 00739C97 add esp, 0x1C
    return Ret(c);  // 00739C9A ret
}

// AeThreadFunctor5_ent_str_hash_f_f_MONS1_Ctor (00739CA0): only script string and memory bookkeeping: ScriptString_Copy; in an SEH frame, its script strings released (ret 0x18)
void AeThreadFunctor5_ent_str_hash_f_f_MONS1_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00739CA0 push 0xFFFFFFFF
    Push(c, 0x365378u);  // 00739CA2 push 0x365378
    c.eax = R32(c.fs_base);  // 00739CA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00739CAD push eax
    W32(c.fs_base, c.esp);  // 00739CAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00739CB5 push ecx
    Push(c, c.esi);  // 00739CB6 push esi
    c.esi = c.ecx;  // 00739CB7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00739CB9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 00739CBD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00739CC1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 00739CC5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 00739CC8 mov eax, [esp+0x20]
    W32(c.esi, 0x81A36Cu);  // 00739CCC mov dword ptr [esi], 0x81A36C
    c.edx = R32(c.ecx);  // 00739CD2 mov edx, [ecx]
    Push(c, c.eax);  // 00739CD4 push eax
    c.ecx = c.esi + 0xCu;  // 00739CD5 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 00739CD8 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 00739CE0 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x00739CE8);  // 00739CE3 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 00739CE8 mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 00739CEC mov edx, [ecx]
    c.eax = R32(c.esp + 0x28u);  // 00739CEE mov eax, [esp+0x28]
    W32(c.esi + 0x10u, c.edx);  // 00739CF2 mov [esi+0x10], edx
    c.ecx = R32(c.eax);  // 00739CF5 mov ecx, [eax]
    c.edx = R32(c.esp + 0x2Cu);  // 00739CF7 mov edx, [esp+0x2C]
    W32(c.esi + 0x14u, c.ecx);  // 00739CFB mov [esi+0x14], ecx
    c.eax = R32(c.edx);  // 00739CFE mov eax, [edx]
    c.ecx = R32(c.esp + 0x8u);  // 00739D00 mov ecx, [esp+0x08]
    W32(c.esi + 0x18u, c.eax);  // 00739D04 mov [esi+0x18], eax
    c.eax = c.esi;  // 00739D07 mov eax, esi
    c.esi = Pop(c);  // 00739D09 pop esi
    W32(c.fs_base, c.ecx);  // 00739D0A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00739D11 add esp, 0x10
    return Ret(c, 0x18);  // 00739D14 ret 0x18
}

// AeThreadFunctor5_ent_str_hash_f_f_Invoke_MONS1 (00739D20): calls a call through [esi+0x04]
void AeThreadFunctor5_ent_str_hash_f_f_Invoke_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 00739D20 push ecx
    Push(c, c.esi);  // 00739D21 push esi
    c.esi = c.ecx;  // 00739D22 mov esi, ecx
    c.eax = R32(c.esi + 0x18u);  // 00739D24 mov eax, [esi+0x18]
    c.ecx = R32(c.esi + 0x14u);  // 00739D27 mov ecx, [esi+0x14]
    c.edx = R32(c.esi + 0x10u);  // 00739D2A mov edx, [esi+0x10]
    Push(c, c.eax);  // 00739D2D push eax
    Push(c, c.ecx);  // 00739D2E push ecx
    Push(c, c.edx);  // 00739D2F push edx
    Push(c, c.ecx);  // 00739D30 push ecx
    c.eax = c.esi + 0xCu;  // 00739D31 lea eax, [esi+0x0C]
    c.ecx = c.esp;  // 00739D34 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00739D36 mov [esp+0x14], esp
    Push(c, c.eax);  // 00739D3A push eax
    CallAt(c, 0x0011D5E0, 0x00739D40);  // 00739D3B call 0x0011D5E0
    Push(c, c.ecx);  // 00739D40 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 00739D41 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 00739D44 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00739D46 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00739D4A mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x00739D4F);  // 00739D4C call [esi+0x04]
    c.esp = c.esp + 0x14u;  // 00739D4F add esp, 0x14
    c.esi = Pop(c);  // 00739D52 pop esi
    c.ecx = Pop(c);  // 00739D53 pop ecx
    return Ret(c);  // 00739D54 ret
}

// AeThreadFunctor6_ent_str_str_f_b_str_MONS1_Ctor (00739D60): calls ; sets the level object's byte +0x14; in an SEH frame, its script strings released (ret 0x1C)
void AeThreadFunctor6_ent_str_str_f_b_str_MONS1_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00739D60 push 0xFFFFFFFF
    Push(c, 0x3651FEu);  // 00739D62 push 0x3651FE
    c.eax = R32(c.fs_base);  // 00739D67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00739D6D push eax
    W32(c.fs_base, c.esp);  // 00739D6E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00739D75 push ecx
    Push(c, c.esi);  // 00739D76 push esi
    c.esi = c.ecx;  // 00739D77 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00739D79 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 00739D7D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00739D81 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 00739D85 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 00739D88 mov eax, [esp+0x20]
    W32(c.esi, 0x81A378u);  // 00739D8C mov dword ptr [esi], 0x81A378
    c.edx = R32(c.ecx);  // 00739D92 mov edx, [ecx]
    Push(c, c.eax);  // 00739D94 push eax
    c.ecx = c.esi + 0xCu;  // 00739D95 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 00739D98 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 00739DA0 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x00739DA8);  // 00739DA3 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 00739DA8 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 00739DAC push ecx
    c.ecx = c.esi + 0x10u;  // 00739DAD lea ecx, [esi+0x10]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 00739DB0 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x00739DBA);  // 00739DB5 call 0x0011D5E0
    c.edx = R32(c.esp + 0x28u);  // 00739DBA mov edx, [esp+0x28]
    c.eax = R32(c.edx);  // 00739DBE mov eax, [edx]
    c.ecx = R32(c.esp + 0x2Cu);  // 00739DC0 mov ecx, [esp+0x2C]
    W32(c.esi + 0x14u, c.eax);  // 00739DC4 mov [esi+0x14], eax
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 00739DC7 mov dl, byte ptr [ecx]
    c.eax = R32(c.esp + 0x30u);  // 00739DC9 mov eax, [esp+0x30]
    Push(c, c.eax);  // 00739DCD push eax
    c.ecx = c.esi + 0x1Cu;  // 00739DCE lea ecx, [esi+0x1C]
    W8(c.esp + 0x14u, uint8_t(0x2u));  // 00739DD1 mov byte ptr [esp+0x14], 0x02
    W8(c.esi + 0x18u, uint8_t((c.edx & 0xFF)));  // 00739DD6 mov byte ptr [esi+0x18], dl
    CallAt(c, 0x0011D5E0, 0x00739DDE);  // 00739DD9 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 00739DDE mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00739DE2 mov eax, esi
    c.esi = Pop(c);  // 00739DE4 pop esi
    W32(c.fs_base, c.ecx);  // 00739DE5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00739DEC add esp, 0x10
    return Ret(c, 0x1C);  // 00739DEF ret 0x1C
}

// AeThreadFunctor6_ent_str_str_f_b_str_MONS1_Invoke (00739E00): calls a call through [esi+0x04]; sets the level object's byte +0x30; in an SEH frame, its script strings released
void AeThreadFunctor6_ent_str_str_f_b_str_MONS1_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00739E00 push 0xFFFFFFFF
    Push(c, 0x365220u);  // 00739E02 push 0x365220
    c.eax = R32(c.fs_base);  // 00739E07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00739E0D push eax
    W32(c.fs_base, c.esp);  // 00739E0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00739E15 sub esp, 0x0C
    Push(c, c.esi);  // 00739E18 push esi
    c.esi = c.ecx;  // 00739E19 mov esi, ecx
    Push(c, c.ecx);  // 00739E1B push ecx
    c.eax = c.esi + 0x1Cu;  // 00739E1C lea eax, [esi+0x1C]
    c.ecx = c.esp;  // 00739E1F mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00739E21 mov [esp+0x08], esp
    Push(c, c.eax);  // 00739E25 push eax
    CallAt(c, 0x0011D5E0, 0x00739E2B);  // 00739E26 call 0x0011D5E0
    c.edx = R32(c.esi + 0x14u);  // 00739E2B mov edx, [esi+0x14]
    c.ecx = 0u;  // 00739E2E xor ecx, ecx
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x18u)));  // 00739E30 mov cl, byte ptr [esi+0x18]
    c.eax = c.esi + 0x10u;  // 00739E33 lea eax, [esi+0x10]
    W32(c.esp + 0x1Cu, 0x0u);  // 00739E36 mov dword ptr [esp+0x1C], 0x00
    Push(c, c.ecx);  // 00739E3E push ecx
    Push(c, c.edx);  // 00739E3F push edx
    Push(c, c.ecx);  // 00739E40 push ecx
    c.ecx = c.esp;  // 00739E41 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00739E43 mov [esp+0x18], esp
    Push(c, c.eax);  // 00739E47 push eax
    CallAt(c, 0x0011D5E0, 0x00739E4D);  // 00739E48 call 0x0011D5E0
    Push(c, c.ecx);  // 00739E4D push ecx
    c.edx = c.esi + 0xCu;  // 00739E4E lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 00739E51 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00739E53 mov [esp+0x20], esp
    Push(c, c.edx);  // 00739E57 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00739E58 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D5E0, 0x00739E62);  // 00739E5D call 0x0011D5E0
    Push(c, c.ecx);  // 00739E62 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 00739E63 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 00739E66 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00739E68 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00739E6C mov [eax], ecx
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00739E6E mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x00739E79);  // 00739E76 call [esi+0x04]
    c.ecx = R32(c.esp + 0x28u);  // 00739E79 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 00739E7D add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00739E80 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00739E87 pop esi
    c.esp = c.esp + 0x18u;  // 00739E88 add esp, 0x18
    return Ret(c);  // 00739E8B ret
}

// AeThreadFunctor4_ent_str_TracerSweepAttributes_hash_MONS1_Ctor (00739E90): only script string and memory bookkeeping: ScriptString_Copy; in an SEH frame, its script strings released (ret 0x14)
void AeThreadFunctor4_ent_str_TracerSweepAttributes_hash_MONS1_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00739E90 push 0xFFFFFFFF
    Push(c, 0x365378u);  // 00739E92 push 0x365378
    c.eax = R32(c.fs_base);  // 00739E97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00739E9D push eax
    W32(c.fs_base, c.esp);  // 00739E9E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00739EA5 push ecx
    Push(c, c.esi);  // 00739EA6 push esi
    c.esi = c.ecx;  // 00739EA7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00739EA9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 00739EAD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00739EB1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 00739EB5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 00739EB8 mov eax, [esp+0x20]
    W32(c.esi, 0x81A384u);  // 00739EBC mov dword ptr [esi], 0x81A384
    c.edx = R32(c.ecx);  // 00739EC2 mov edx, [ecx]
    Push(c, c.eax);  // 00739EC4 push eax
    c.ecx = c.esi + 0xCu;  // 00739EC5 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 00739EC8 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 00739ED0 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x00739ED8);  // 00739ED3 call 0x0011D5E0
    c.edx = R32(c.esp + 0x24u);  // 00739ED8 mov edx, [esp+0x24]
    c.eax = R32(c.edx);  // 00739EDC mov eax, [edx]
    c.ecx = c.esi + 0x10u;  // 00739EDE lea ecx, [esi+0x10]
    W32(c.ecx, c.eax);  // 00739EE1 mov [ecx], eax
    c.eax = R32(c.edx + 0x4u);  // 00739EE3 mov eax, [edx+0x04]
    W32(c.ecx + 0x4u, c.eax);  // 00739EE6 mov [ecx+0x04], eax
    c.eax = R32(c.edx + 0x8u);  // 00739EE9 mov eax, [edx+0x08]
    W32(c.ecx + 0x8u, c.eax);  // 00739EEC mov [ecx+0x08], eax
    c.eax = R32(c.edx + 0xCu);  // 00739EEF mov eax, [edx+0x0C]
    W32(c.ecx + 0xCu, c.eax);  // 00739EF2 mov [ecx+0x0C], eax
    c.eax = R32(c.edx + 0x10u);  // 00739EF5 mov eax, [edx+0x10]
    W32(c.ecx + 0x10u, c.eax);  // 00739EF8 mov [ecx+0x10], eax
    c.edx = R32(c.edx + 0x14u);  // 00739EFB mov edx, [edx+0x14]
    c.eax = R32(c.esp + 0x28u);  // 00739EFE mov eax, [esp+0x28]
    W32(c.ecx + 0x14u, c.edx);  // 00739F02 mov [ecx+0x14], edx
    c.ecx = R32(c.eax);  // 00739F05 mov ecx, [eax]
    W32(c.esi + 0x28u, c.ecx);  // 00739F07 mov [esi+0x28], ecx
    c.ecx = R32(c.esp + 0x8u);  // 00739F0A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00739F0E mov eax, esi
    c.esi = Pop(c);  // 00739F10 pop esi
    W32(c.fs_base, c.ecx);  // 00739F11 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00739F18 add esp, 0x10
    return Ret(c, 0x14);  // 00739F1B ret 0x14
}

// AeThreadFunctor4_ent_str_TracerSweepAttributes_hash_Invoke_MONS1 (00739F20): calls a call through [esi+0x04]
void AeThreadFunctor4_ent_str_TracerSweepAttributes_hash_Invoke_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 00739F20 push ecx
    Push(c, c.esi);  // 00739F21 push esi
    c.esi = c.ecx;  // 00739F22 mov esi, ecx
    c.eax = R32(c.esi + 0x28u);  // 00739F24 mov eax, [esi+0x28]
    Push(c, c.eax);  // 00739F27 push eax
    c.esp = c.esp - 0x18u;  // 00739F28 sub esp, 0x18
    c.ecx = c.esi + 0x10u;  // 00739F2B lea ecx, [esi+0x10]
    c.eax = R32(c.ecx);  // 00739F2E mov eax, [ecx]
    c.edx = c.esp;  // 00739F30 mov edx, esp
    W32(c.edx, c.eax);  // 00739F32 mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 00739F34 mov eax, [ecx+0x04]
    W32(c.edx + 0x4u, c.eax);  // 00739F37 mov [edx+0x04], eax
    c.eax = R32(c.ecx + 0x8u);  // 00739F3A mov eax, [ecx+0x08]
    W32(c.edx + 0x8u, c.eax);  // 00739F3D mov [edx+0x08], eax
    c.eax = R32(c.ecx + 0xCu);  // 00739F40 mov eax, [ecx+0x0C]
    W32(c.edx + 0xCu, c.eax);  // 00739F43 mov [edx+0x0C], eax
    c.eax = R32(c.ecx + 0x10u);  // 00739F46 mov eax, [ecx+0x10]
    c.ecx = R32(c.ecx + 0x14u);  // 00739F49 mov ecx, [ecx+0x14]
    W32(c.edx + 0x10u, c.eax);  // 00739F4C mov [edx+0x10], eax
    Push(c, c.ecx);  // 00739F4F push ecx
    W32(c.edx + 0x14u, c.ecx);  // 00739F50 mov [edx+0x14], ecx
    c.edx = c.esi + 0xCu;  // 00739F53 lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 00739F56 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00739F58 mov [esp+0x24], esp
    Push(c, c.edx);  // 00739F5C push edx
    CallAt(c, 0x0011D5E0, 0x00739F62);  // 00739F5D call 0x0011D5E0
    Push(c, c.ecx);  // 00739F62 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 00739F63 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 00739F66 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00739F68 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00739F6C mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x00739F71);  // 00739F6E call [esi+0x04]
    c.esp = c.esp + 0x24u;  // 00739F71 add esp, 0x24
    c.esi = Pop(c);  // 00739F74 pop esi
    c.ecx = Pop(c);  // 00739F75 pop ecx
    return Ret(c);  // 00739F76 ret
}

// AeThreadFunctor7_ent_str_str_i_f_ent_b_MONS1_Ctor (00739F80): calls ; sets the level object's byte +0x14; in an SEH frame, its script strings released (ret 0x20)
void AeThreadFunctor7_ent_str_str_i_f_ent_b_MONS1_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00739F80 push 0xFFFFFFFF
    Push(c, 0x365243u);  // 00739F82 push 0x365243
    c.eax = R32(c.fs_base);  // 00739F87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00739F8D push eax
    W32(c.fs_base, c.esp);  // 00739F8E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00739F95 push ecx
    Push(c, c.esi);  // 00739F96 push esi
    c.esi = c.ecx;  // 00739F97 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00739F99 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 00739F9D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00739FA1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 00739FA5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 00739FA8 mov eax, [esp+0x20]
    W32(c.esi, 0x81A390u);  // 00739FAC mov dword ptr [esi], 0x81A390
    c.edx = R32(c.ecx);  // 00739FB2 mov edx, [ecx]
    Push(c, c.eax);  // 00739FB4 push eax
    c.ecx = c.esi + 0xCu;  // 00739FB5 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 00739FB8 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 00739FC0 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x00739FC8);  // 00739FC3 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 00739FC8 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 00739FCC push ecx
    c.ecx = c.esi + 0x10u;  // 00739FCD lea ecx, [esi+0x10]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 00739FD0 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x00739FDA);  // 00739FD5 call 0x0011D5E0
    c.edx = R32(c.esp + 0x28u);  // 00739FDA mov edx, [esp+0x28]
    c.eax = R32(c.edx);  // 00739FDE mov eax, [edx]
    c.ecx = R32(c.esp + 0x2Cu);  // 00739FE0 mov ecx, [esp+0x2C]
    W32(c.esi + 0x14u, c.eax);  // 00739FE4 mov [esi+0x14], eax
    c.edx = R32(c.ecx);  // 00739FE7 mov edx, [ecx]
    c.eax = R32(c.esp + 0x30u);  // 00739FE9 mov eax, [esp+0x30]
    W32(c.esi + 0x18u, c.edx);  // 00739FED mov [esi+0x18], edx
    c.ecx = R32(c.eax);  // 00739FF0 mov ecx, [eax]
    c.edx = R32(c.esp + 0x34u);  // 00739FF2 mov edx, [esp+0x34]
    W32(c.esi + 0x1Cu, c.ecx);  // 00739FF6 mov [esi+0x1C], ecx
    SetLow8(c.eax, uint32_t(R8(c.edx)));  // 00739FF9 mov al, byte ptr [edx]
    c.ecx = R32(c.esp + 0x8u);  // 00739FFB mov ecx, [esp+0x08]
    W8(c.esi + 0x20u, uint8_t((c.eax & 0xFF)));  // 00739FFF mov byte ptr [esi+0x20], al
    c.eax = c.esi;  // 0073A002 mov eax, esi
    c.esi = Pop(c);  // 0073A004 pop esi
    W32(c.fs_base, c.ecx);  // 0073A005 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073A00C add esp, 0x10
    return Ret(c, 0x20);  // 0073A00F ret 0x20
}

// AeThreadFunctor7_ent_str_str_i_f_ent_b_MONS1_Invoke (0073A020): calls a call through [esi+0x04]; in an SEH frame, its script strings released
void AeThreadFunctor7_ent_str_str_i_f_ent_b_MONS1_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073A020 push 0xFFFFFFFF
    Push(c, 0x3652C8u);  // 0073A022 push 0x3652C8
    c.eax = R32(c.fs_base);  // 0073A027 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073A02D push eax
    W32(c.fs_base, c.esp);  // 0073A02E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0073A035 sub esp, 0x08
    Push(c, c.esi);  // 0073A038 push esi
    c.esi = c.ecx;  // 0073A039 mov esi, ecx
    c.eax = 0u;  // 0073A03B xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x20u)));  // 0073A03D mov al, byte ptr [esi+0x20]
    Push(c, c.eax);  // 0073A040 push eax
    Push(c, c.ecx);  // 0073A041 push ecx
    c.ecx = R32(c.esi + 0x1Cu);  // 0073A042 mov ecx, [esi+0x1C]
    c.eax = c.esp;  // 0073A045 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0073A047 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0073A04B mov [eax], ecx
    c.edx = R32(c.esi + 0x18u);  // 0073A04D mov edx, [esi+0x18]
    c.eax = R32(c.esi + 0x14u);  // 0073A050 mov eax, [esi+0x14]
    Push(c, c.edx);  // 0073A053 push edx
    Push(c, c.eax);  // 0073A054 push eax
    Push(c, c.ecx);  // 0073A055 push ecx
    c.edx = c.esi + 0x10u;  // 0073A056 lea edx, [esi+0x10]
    c.ecx = c.esp;  // 0073A059 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0073A05B mov [esp+0x18], esp
    Push(c, c.edx);  // 0073A05F push edx
    CallAt(c, 0x0011D5E0, 0x0073A065);  // 0073A060 call 0x0011D5E0
    Push(c, c.ecx);  // 0073A065 push ecx
    c.eax = c.esi + 0xCu;  // 0073A066 lea eax, [esi+0x0C]
    c.ecx = c.esp;  // 0073A069 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0073A06B mov [esp+0x20], esp
    Push(c, c.eax);  // 0073A06F push eax
    W32(c.esp + 0x30u, 0x0u);  // 0073A070 mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D5E0, 0x0073A07D);  // 0073A078 call 0x0011D5E0
    Push(c, c.ecx);  // 0073A07D push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0073A07E mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0073A081 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0073A083 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0073A087 mov [eax], ecx
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 0073A089 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x0073A094);  // 0073A091 call [esi+0x04]
    c.ecx = R32(c.esp + 0x28u);  // 0073A094 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x1Cu;  // 0073A098 add esp, 0x1C
    W32(c.fs_base, c.ecx);  // 0073A09B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0073A0A2 pop esi
    c.esp = c.esp + 0x14u;  // 0073A0A3 add esp, 0x14
    return Ret(c);  // 0073A0A6 ret
}

// AeThreadFunctor5_vt0081a3c0_MONS1_Ctor (0073A1A0): only script string and memory bookkeeping: ScriptString_Copy; in an SEH frame, its script strings released (ret 0x18)
void AeThreadFunctor5_vt0081a3c0_MONS1_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073A1A0 push 0xFFFFFFFF
    Push(c, 0x365378u);  // 0073A1A2 push 0x365378
    c.eax = R32(c.fs_base);  // 0073A1A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073A1AD push eax
    W32(c.fs_base, c.esp);  // 0073A1AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073A1B5 push ecx
    Push(c, c.esi);  // 0073A1B6 push esi
    c.esi = c.ecx;  // 0073A1B7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073A1B9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0073A1BD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073A1C1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0073A1C5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0073A1C8 mov eax, [esp+0x20]
    W32(c.esi, 0x81A3C0u);  // 0073A1CC mov dword ptr [esi], 0x81A3C0
    c.edx = R32(c.ecx);  // 0073A1D2 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 0073A1D4 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 0073A1D7 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 0073A1D9 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0073A1DD mov [esi+0x0C], ecx
    Push(c, c.edx);  // 0073A1E0 push edx
    c.ecx = c.esi + 0x10u;  // 0073A1E1 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 0073A1E4 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x0073A1F1);  // 0073A1EC call 0x0011D5E0
    c.eax = R32(c.esp + 0x28u);  // 0073A1F1 mov eax, [esp+0x28]
    c.ecx = R32(c.eax);  // 0073A1F5 mov ecx, [eax]
    c.edx = R32(c.esp + 0x2Cu);  // 0073A1F7 mov edx, [esp+0x2C]
    W32(c.esi + 0x14u, c.ecx);  // 0073A1FB mov [esi+0x14], ecx
    c.eax = R32(c.edx);  // 0073A1FE mov eax, [edx]
    c.ecx = R32(c.esp + 0x8u);  // 0073A200 mov ecx, [esp+0x08]
    W32(c.esi + 0x18u, c.eax);  // 0073A204 mov [esi+0x18], eax
    c.eax = c.esi;  // 0073A207 mov eax, esi
    c.esi = Pop(c);  // 0073A209 pop esi
    W32(c.fs_base, c.ecx);  // 0073A20A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073A211 add esp, 0x10
    return Ret(c, 0x18);  // 0073A214 ret 0x18
}

// AeThreadFunctor5_vt0081a3c0_Invoke_MONS1 (0073A220): calls a call through [esi+0x04]
void AeThreadFunctor5_vt0081a3c0_Invoke_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 0073A220 push ecx
    Push(c, c.esi);  // 0073A221 push esi
    c.esi = c.ecx;  // 0073A222 mov esi, ecx
    c.eax = R32(c.esi + 0x18u);  // 0073A224 mov eax, [esi+0x18]
    c.ecx = R32(c.esi + 0x14u);  // 0073A227 mov ecx, [esi+0x14]
    Push(c, c.eax);  // 0073A22A push eax
    Push(c, c.ecx);  // 0073A22B push ecx
    Push(c, c.ecx);  // 0073A22C push ecx
    c.edx = c.esi + 0x10u;  // 0073A22D lea edx, [esi+0x10]
    c.ecx = c.esp;  // 0073A230 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0073A232 mov [esp+0x10], esp
    Push(c, c.edx);  // 0073A236 push edx
    CallAt(c, 0x0011D5E0, 0x0073A23C);  // 0073A237 call 0x0011D5E0
    Push(c, c.ecx);  // 0073A23C push ecx
    c.ecx = R32(c.esi + 0xCu);  // 0073A23D mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 0073A240 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0073A242 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0073A246 mov [eax], ecx
    c.edx = R32(c.esi + 0x8u);  // 0073A248 mov edx, [esi+0x08]
    Push(c, c.ecx);  // 0073A24B push ecx
    c.eax = c.esp;  // 0073A24C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0073A24E mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0073A252 mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x0073A257);  // 0073A254 call [esi+0x04]
    c.esp = c.esp + 0x14u;  // 0073A257 add esp, 0x14
    c.esi = Pop(c);  // 0073A25A pop esi
    c.ecx = Pop(c);  // 0073A25B pop ecx
    return Ret(c);  // 0073A25C ret
}

// AeThreadFunctor6_vt0081a3cc_MONS1_Ctor (0073A260): no calls: works on its arguments and the words they point to (ret 0x1C)
void AeThreadFunctor6_vt0081a3cc_MONS1_Ctor(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 0073A260 mov edx, [esp+0x08]
    c.eax = c.ecx;  // 0073A264 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 0073A266 mov ecx, [esp+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 0073A26A mov [eax+0x04], ecx
    W32(c.eax, 0x81A3CCu);  // 0073A26D mov dword ptr [eax], 0x81A3CC
    c.ecx = R32(c.edx);  // 0073A273 mov ecx, [edx]
    W32(c.eax + 0x8u, c.ecx);  // 0073A275 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0xCu);  // 0073A278 mov ecx, [esp+0x0C]
    Push(c, c.esi);  // 0073A27C push esi
    c.esi = R32(c.ecx);  // 0073A27D mov esi, [ecx]
    c.edx = c.eax + 0xCu;  // 0073A27F lea edx, [eax+0x0C]
    W32(c.edx, c.esi);  // 0073A282 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 0073A284 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 0073A287 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 0073A28A mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 0073A28D mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x14u);  // 0073A290 mov ecx, [esp+0x14]
    c.esi = R32(c.ecx);  // 0073A294 mov esi, [ecx]
    c.edx = c.eax + 0x18u;  // 0073A296 lea edx, [eax+0x18]
    W32(c.edx, c.esi);  // 0073A299 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 0073A29B mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 0073A29E mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 0073A2A1 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 0073A2A4 mov [edx+0x08], ecx
    c.edx = R32(c.esp + 0x18u);  // 0073A2A7 mov edx, [esp+0x18]
    c.ecx = R32(c.edx);  // 0073A2AB mov ecx, [edx]
    c.edx = R32(c.esp + 0x1Cu);  // 0073A2AD mov edx, [esp+0x1C]
    W32(c.eax + 0x24u, c.ecx);  // 0073A2B1 mov [eax+0x24], ecx
    c.ecx = R32(c.edx);  // 0073A2B4 mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 0073A2B6 mov edx, [esp+0x20]
    W32(c.eax + 0x28u, c.ecx);  // 0073A2BA mov [eax+0x28], ecx
    c.ecx = R32(c.edx);  // 0073A2BD mov ecx, [edx]
    W32(c.eax + 0x2Cu, c.ecx);  // 0073A2BF mov [eax+0x2C], ecx
    c.esi = Pop(c);  // 0073A2C2 pop esi
    return Ret(c, 0x1C);  // 0073A2C3 ret 0x1C
}

// AeThreadFunctor6_vt0081a3cc_Invoke_MONS1 (0073A2D0): calls a call through [ecx+0x04]
void AeThreadFunctor6_vt0081a3cc_Invoke_MONS1(X86Context& c) {
    c.eax = R32(c.ecx + 0x2Cu);  // 0073A2D0 mov eax, [ecx+0x2C]
    c.edx = R32(c.ecx + 0x28u);  // 0073A2D3 mov edx, [ecx+0x28]
    Push(c, c.esi);  // 0073A2D6 push esi
    Push(c, c.eax);  // 0073A2D7 push eax
    c.eax = R32(c.ecx + 0x24u);  // 0073A2D8 mov eax, [ecx+0x24]
    Push(c, c.edx);  // 0073A2DB push edx
    Push(c, c.eax);  // 0073A2DC push eax
    c.edx = c.ecx + 0x18u;  // 0073A2DD lea edx, [ecx+0x18]
    c.esi = R32(c.edx);  // 0073A2E0 mov esi, [edx]
    c.esp = c.esp - 0xCu;  // 0073A2E2 sub esp, 0x0C
    c.eax = c.esp;  // 0073A2E5 mov eax, esp
    W32(c.eax, c.esi);  // 0073A2E7 mov [eax], esi
    c.esi = R32(c.edx + 0x4u);  // 0073A2E9 mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 0073A2EC mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.esi);  // 0073A2EF mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.edx);  // 0073A2F2 mov [eax+0x08], edx
    c.eax = c.ecx + 0xCu;  // 0073A2F5 lea eax, [ecx+0x0C]
    c.esi = R32(c.eax);  // 0073A2F8 mov esi, [eax]
    c.esp = c.esp - 0xCu;  // 0073A2FA sub esp, 0x0C
    c.edx = c.esp;  // 0073A2FD mov edx, esp
    W32(c.edx, c.esi);  // 0073A2FF mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 0073A301 mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0073A304 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.esi);  // 0073A307 mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.eax);  // 0073A30A mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x8u);  // 0073A30D mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0073A310 push ecx
    c.eax = c.esp;  // 0073A311 mov eax, esp
    W32(c.eax, c.edx);  // 0073A313 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0073A318);  // 0073A315 call [ecx+0x04]
    c.esp = c.esp + 0x28u;  // 0073A318 add esp, 0x28
    c.esi = Pop(c);  // 0073A31B pop esi
    return Ret(c);  // 0073A31C ret
}

// AeThreadFunctor7_ent_str_str_RespawnerAttributes_i_str_str_MONS1_Ctor (0073A320): calls 0x52BA50; sets the level object's byte +0x14; in an SEH frame, its script strings released (ret 0x20)
void AeThreadFunctor7_ent_str_str_RespawnerAttributes_i_str_str_MONS1_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073A320 push 0xFFFFFFFF
    Push(c, 0x365287u);  // 0073A322 push 0x365287
    c.eax = R32(c.fs_base);  // 0073A327 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073A32D push eax
    W32(c.fs_base, c.esp);  // 0073A32E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073A335 push ecx
    Push(c, c.esi);  // 0073A336 push esi
    c.esi = c.ecx;  // 0073A337 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073A339 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0073A33D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073A341 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0073A345 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0073A348 mov eax, [esp+0x20]
    W32(c.esi, 0x81A3D8u);  // 0073A34C mov dword ptr [esi], 0x81A3D8
    c.edx = R32(c.ecx);  // 0073A352 mov edx, [ecx]
    Push(c, c.eax);  // 0073A354 push eax
    c.ecx = c.esi + 0xCu;  // 0073A355 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 0073A358 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 0073A360 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x0073A368);  // 0073A363 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 0073A368 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 0073A36C push ecx
    c.ecx = c.esi + 0x10u;  // 0073A36D lea ecx, [esi+0x10]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0073A370 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x0073A37A);  // 0073A375 call 0x0011D5E0
    c.edx = R32(c.esp + 0x28u);  // 0073A37A mov edx, [esp+0x28]
    Push(c, c.edx);  // 0073A37E push edx
    c.ecx = c.esi + 0x14u;  // 0073A37F lea ecx, [esi+0x14]
    W8(c.esp + 0x14u, uint8_t(0x2u));  // 0073A382 mov byte ptr [esp+0x14], 0x02
    CallAt(c, 0x0052BA50, 0x0073A38C);  // 0073A387 call 0x0052BA50
    c.eax = R32(c.esp + 0x2Cu);  // 0073A38C mov eax, [esp+0x2C]
    c.ecx = R32(c.eax);  // 0073A390 mov ecx, [eax]
    c.edx = R32(c.esp + 0x30u);  // 0073A392 mov edx, [esp+0x30]
    W32(c.esi + 0xF4u, c.ecx);  // 0073A396 mov [esi+0xF4], ecx
    Push(c, c.edx);  // 0073A39C push edx
    c.ecx = c.esi + 0xF8u;  // 0073A39D lea ecx, [esi+0xF8]
    W8(c.esp + 0x14u, uint8_t(0x3u));  // 0073A3A3 mov byte ptr [esp+0x14], 0x03
    CallAt(c, 0x0011D5E0, 0x0073A3AD);  // 0073A3A8 call 0x0011D5E0
    c.eax = R32(c.esp + 0x34u);  // 0073A3AD mov eax, [esp+0x34]
    Push(c, c.eax);  // 0073A3B1 push eax
    c.ecx = c.esi + 0xFCu;  // 0073A3B2 lea ecx, [esi+0xFC]
    W8(c.esp + 0x14u, uint8_t(0x4u));  // 0073A3B8 mov byte ptr [esp+0x14], 0x04
    CallAt(c, 0x0011D5E0, 0x0073A3C2);  // 0073A3BD call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 0073A3C2 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0073A3C6 mov eax, esi
    c.esi = Pop(c);  // 0073A3C8 pop esi
    W32(c.fs_base, c.ecx);  // 0073A3C9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073A3D0 add esp, 0x10
    return Ret(c, 0x20);  // 0073A3D3 ret 0x20
}

// AeThreadFunctor4_ent_str_ent_str_MONS1_Invoke (0073A460): calls a call through [esi+0x04]; in an SEH frame, its script strings released
void AeThreadFunctor4_ent_str_ent_str_MONS1_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073A460 push 0xFFFFFFFF
    Push(c, 0x3652C8u);  // 0073A462 push 0x3652C8
    c.eax = R32(c.fs_base);  // 0073A467 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073A46D push eax
    W32(c.fs_base, c.esp);  // 0073A46E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0073A475 sub esp, 0x08
    Push(c, c.esi);  // 0073A478 push esi
    c.esi = c.ecx;  // 0073A479 mov esi, ecx
    Push(c, c.ecx);  // 0073A47B push ecx
    c.eax = c.esi + 0x14u;  // 0073A47C lea eax, [esi+0x14]
    c.ecx = c.esp;  // 0073A47F mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0073A481 mov [esp+0x08], esp
    Push(c, c.eax);  // 0073A485 push eax
    CallAt(c, 0x0011D5E0, 0x0073A48B);  // 0073A486 call 0x0011D5E0
    Push(c, c.ecx);  // 0073A48B push ecx
    c.ecx = R32(c.esi + 0x10u);  // 0073A48C mov ecx, [esi+0x10]
    W32(c.esp + 0x10u, c.esp);  // 0073A48F mov [esp+0x10], esp
    c.eax = c.esp;  // 0073A493 mov eax, esp
    Push(c, c.ecx);  // 0073A495 push ecx
    W32(c.eax, c.ecx);  // 0073A496 mov [eax], ecx
    c.edx = c.esi + 0xCu;  // 0073A498 lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 0073A49B mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0073A49D mov [esp+0x14], esp
    Push(c, c.edx);  // 0073A4A1 push edx
    W32(c.esp + 0x24u, 0x0u);  // 0073A4A2 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x0073A4AF);  // 0073A4AA call 0x0011D5E0
    Push(c, c.ecx);  // 0073A4AF push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0073A4B0 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0073A4B3 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0073A4B5 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0073A4B9 mov [eax], ecx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0073A4BB mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x0073A4C6);  // 0073A4C3 call [esi+0x04]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073A4C6 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 0073A4CA add esp, 0x10
    W32(c.fs_base, c.ecx);  // 0073A4CD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0073A4D4 pop esi
    c.esp = c.esp + 0x14u;  // 0073A4D5 add esp, 0x14
    return Ret(c);  // 0073A4D8 ret
}

// AeThreadFunctor5_ent_vec_vec_vec_str_MONS1_Ctor (0073A4E0): only script string and memory bookkeeping: ScriptString_Copy; in an SEH frame, its script strings released (ret 0x18)
void AeThreadFunctor5_ent_vec_vec_vec_str_MONS1_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073A4E0 push 0xFFFFFFFF
    Push(c, 0x365378u);  // 0073A4E2 push 0x365378
    c.eax = R32(c.fs_base);  // 0073A4E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073A4ED push eax
    W32(c.fs_base, c.esp);  // 0073A4EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073A4F5 push ecx
    Push(c, c.esi);  // 0073A4F6 push esi
    c.esi = c.ecx;  // 0073A4F7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073A4F9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0073A4FD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073A501 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0073A505 mov [esi+0x04], eax
    W32(c.esi, 0x81A3F0u);  // 0073A508 mov dword ptr [esi], 0x81A3F0
    c.edx = R32(c.ecx);  // 0073A50E mov edx, [ecx]
    c.ecx = R32(c.esp + 0x20u);  // 0073A510 mov ecx, [esp+0x20]
    W32(c.esi + 0x8u, c.edx);  // 0073A514 mov [esi+0x08], edx
    c.edx = R32(c.ecx);  // 0073A517 mov edx, [ecx]
    c.eax = c.esi + 0xCu;  // 0073A519 lea eax, [esi+0x0C]
    W32(c.eax, c.edx);  // 0073A51C mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 0073A51E mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 0073A521 mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 0073A524 mov ecx, [ecx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 0073A527 mov [eax+0x08], ecx
    c.eax = R32(c.esp + 0x24u);  // 0073A52A mov eax, [esp+0x24]
    c.ecx = R32(c.eax);  // 0073A52E mov ecx, [eax]
    c.edx = c.esi + 0x18u;  // 0073A530 lea edx, [esi+0x18]
    W32(c.edx, c.ecx);  // 0073A533 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0073A535 mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 0073A538 mov [edx+0x04], ecx
    c.eax = R32(c.eax + 0x8u);  // 0073A53B mov eax, [eax+0x08]
    W32(c.edx + 0x8u, c.eax);  // 0073A53E mov [edx+0x08], eax
    c.edx = R32(c.esp + 0x28u);  // 0073A541 mov edx, [esp+0x28]
    c.eax = R32(c.edx);  // 0073A545 mov eax, [edx]
    c.ecx = c.esi + 0x24u;  // 0073A547 lea ecx, [esi+0x24]
    W32(c.ecx, c.eax);  // 0073A54A mov [ecx], eax
    c.eax = R32(c.edx + 0x4u);  // 0073A54C mov eax, [edx+0x04]
    W32(c.ecx + 0x4u, c.eax);  // 0073A54F mov [ecx+0x04], eax
    c.edx = R32(c.edx + 0x8u);  // 0073A552 mov edx, [edx+0x08]
    c.eax = R32(c.esp + 0x2Cu);  // 0073A555 mov eax, [esp+0x2C]
    W32(c.ecx + 0x8u, c.edx);  // 0073A559 mov [ecx+0x08], edx
    Push(c, c.eax);  // 0073A55C push eax
    c.ecx = c.esi + 0x30u;  // 0073A55D lea ecx, [esi+0x30]
    W32(c.esp + 0x14u, 0x0u);  // 0073A560 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x0073A56D);  // 0073A568 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 0073A56D mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0073A571 mov eax, esi
    c.esi = Pop(c);  // 0073A573 pop esi
    W32(c.fs_base, c.ecx);  // 0073A574 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073A57B add esp, 0x10
    return Ret(c, 0x18);  // 0073A57E ret 0x18
}

// AeThreadFunctor5_ent_vec_vec_vec_str_Invoke_MONS1 (0073A590): calls a call through [esi+0x04]
void AeThreadFunctor5_ent_vec_vec_vec_str_Invoke_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 0073A590 push ecx
    Push(c, c.esi);  // 0073A591 push esi
    c.esi = c.ecx;  // 0073A592 mov esi, ecx
    Push(c, c.ecx);  // 0073A594 push ecx
    c.eax = c.esi + 0x30u;  // 0073A595 lea eax, [esi+0x30]
    c.ecx = c.esp;  // 0073A598 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0073A59A mov [esp+0x08], esp
    Push(c, c.eax);  // 0073A59E push eax
    CallAt(c, 0x0011D5E0, 0x0073A5A4);  // 0073A59F call 0x0011D5E0
    c.esp = c.esp - 0xCu;  // 0073A5A4 sub esp, 0x0C
    c.ecx = c.esi + 0x24u;  // 0073A5A7 lea ecx, [esi+0x24]
    c.eax = R32(c.ecx);  // 0073A5AA mov eax, [ecx]
    c.edx = c.esp;  // 0073A5AC mov edx, esp
    W32(c.edx, c.eax);  // 0073A5AE mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 0073A5B0 mov eax, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 0073A5B3 mov ecx, [ecx+0x08]
    W32(c.edx + 0x4u, c.eax);  // 0073A5B6 mov [edx+0x04], eax
    W32(c.edx + 0x8u, c.ecx);  // 0073A5B9 mov [edx+0x08], ecx
    c.esp = c.esp - 0xCu;  // 0073A5BC sub esp, 0x0C
    c.edx = c.esi + 0x18u;  // 0073A5BF lea edx, [esi+0x18]
    c.ecx = R32(c.edx);  // 0073A5C2 mov ecx, [edx]
    c.eax = c.esp;  // 0073A5C4 mov eax, esp
    W32(c.eax, c.ecx);  // 0073A5C6 mov [eax], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0073A5C8 mov ecx, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 0073A5CB mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.ecx);  // 0073A5CE mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.edx);  // 0073A5D1 mov [eax+0x08], edx
    c.eax = c.esi + 0xCu;  // 0073A5D4 lea eax, [esi+0x0C]
    c.edx = R32(c.eax);  // 0073A5D7 mov edx, [eax]
    c.esp = c.esp - 0xCu;  // 0073A5D9 sub esp, 0x0C
    c.ecx = c.esp;  // 0073A5DC mov ecx, esp
    W32(c.ecx, c.edx);  // 0073A5DE mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0073A5E0 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0073A5E3 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0073A5E6 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 0073A5E9 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 0073A5EA mov [ecx+0x08], eax
    c.ecx = R32(c.esi + 0x8u);  // 0073A5ED mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0073A5F0 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0073A5F2 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0073A5F6 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0073A5FB);  // 0073A5F8 call [esi+0x04]
    c.esp = c.esp + 0x2Cu;  // 0073A5FB add esp, 0x2C
    c.esi = Pop(c);  // 0073A5FE pop esi
    c.ecx = Pop(c);  // 0073A5FF pop ecx
    return Ret(c);  // 0073A600 ret
}

// AeThreadFunctor6_ent_ent_i_b_str_str_MONS1_Ctor (0073A610): calls ; sets the level object's byte +0x14; in an SEH frame, its script strings released (ret 0x1C)
void AeThreadFunctor6_ent_ent_i_b_str_str_MONS1_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073A610 push 0xFFFFFFFF
    Push(c, 0x3652B3u);  // 0073A612 push 0x3652B3
    c.eax = R32(c.fs_base);  // 0073A617 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073A61D push eax
    W32(c.fs_base, c.esp);  // 0073A61E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073A625 push ecx
    Push(c, c.esi);  // 0073A626 push esi
    c.esi = c.ecx;  // 0073A627 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073A629 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0073A62D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073A631 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0073A635 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0073A638 mov eax, [esp+0x20]
    W32(c.esi, 0x81A3FCu);  // 0073A63C mov dword ptr [esi], 0x81A3FC
    c.edx = R32(c.ecx);  // 0073A642 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 0073A644 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 0073A647 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 0073A649 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0073A64D mov [esi+0x0C], ecx
    c.eax = R32(c.edx);  // 0073A650 mov eax, [edx]
    c.ecx = R32(c.esp + 0x28u);  // 0073A652 mov ecx, [esp+0x28]
    W32(c.esi + 0x10u, c.eax);  // 0073A656 mov [esi+0x10], eax
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 0073A659 mov dl, byte ptr [ecx]
    c.eax = R32(c.esp + 0x2Cu);  // 0073A65B mov eax, [esp+0x2C]
    Push(c, c.eax);  // 0073A65F push eax
    c.ecx = c.esi + 0x18u;  // 0073A660 lea ecx, [esi+0x18]
    W32(c.esp + 0x14u, 0x0u);  // 0073A663 mov dword ptr [esp+0x14], 0x00
    W8(c.esi + 0x14u, uint8_t((c.edx & 0xFF)));  // 0073A66B mov byte ptr [esi+0x14], dl
    CallAt(c, 0x0011D5E0, 0x0073A673);  // 0073A66E call 0x0011D5E0
    c.ecx = R32(c.esp + 0x30u);  // 0073A673 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 0073A677 push ecx
    c.ecx = c.esi + 0x1Cu;  // 0073A678 lea ecx, [esi+0x1C]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0073A67B mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x0073A685);  // 0073A680 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 0073A685 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0073A689 mov eax, esi
    c.esi = Pop(c);  // 0073A68B pop esi
    W32(c.fs_base, c.ecx);  // 0073A68C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073A693 add esp, 0x10
    return Ret(c, 0x1C);  // 0073A696 ret 0x1C
}

// AeThreadFunctor6_ent_ent_i_b_str_str_MONS1_Invoke (0073A6A0): calls a call through [esi+0x04]; in an SEH frame, its script strings released
void AeThreadFunctor6_ent_ent_i_b_str_str_MONS1_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073A6A0 push 0xFFFFFFFF
    Push(c, 0x3652C8u);  // 0073A6A2 push 0x3652C8
    c.eax = R32(c.fs_base);  // 0073A6A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073A6AD push eax
    W32(c.fs_base, c.esp);  // 0073A6AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0073A6B5 sub esp, 0x08
    Push(c, c.esi);  // 0073A6B8 push esi
    c.esi = c.ecx;  // 0073A6B9 mov esi, ecx
    Push(c, c.ecx);  // 0073A6BB push ecx
    c.eax = c.esi + 0x1Cu;  // 0073A6BC lea eax, [esi+0x1C]
    c.ecx = c.esp;  // 0073A6BF mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0073A6C1 mov [esp+0x08], esp
    Push(c, c.eax);  // 0073A6C5 push eax
    CallAt(c, 0x0011D5E0, 0x0073A6CB);  // 0073A6C6 call 0x0011D5E0
    Push(c, c.ecx);  // 0073A6CB push ecx
    c.edx = c.esi + 0x18u;  // 0073A6CC lea edx, [esi+0x18]
    c.ecx = c.esp;  // 0073A6CF mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0073A6D1 mov [esp+0x10], esp
    Push(c, c.edx);  // 0073A6D5 push edx
    W32(c.esp + 0x20u, 0x0u);  // 0073A6D6 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D5E0, 0x0073A6E3);  // 0073A6DE call 0x0011D5E0
    c.ecx = R32(c.esi + 0x10u);  // 0073A6E3 mov ecx, [esi+0x10]
    c.edx = R32(c.esi + 0xCu);  // 0073A6E6 mov edx, [esi+0x0C]
    c.eax = 0u;  // 0073A6E9 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x14u)));  // 0073A6EB mov al, byte ptr [esi+0x14]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0073A6EE mov dword ptr [esp+0x1C], 0xFFFFFFFF
    Push(c, c.eax);  // 0073A6F6 push eax
    Push(c, c.ecx);  // 0073A6F7 push ecx
    Push(c, c.ecx);  // 0073A6F8 push ecx
    c.eax = c.esp;  // 0073A6F9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0073A6FB mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0073A6FF push ecx
    W32(c.eax, c.edx);  // 0073A700 mov [eax], edx
    c.ecx = R32(c.esi + 0x8u);  // 0073A702 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0073A705 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0073A707 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0073A70B mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0073A710);  // 0073A70D call [esi+0x04]
    c.ecx = R32(c.esp + 0x24u);  // 0073A710 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 0073A714 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 0073A717 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0073A71E pop esi
    c.esp = c.esp + 0x14u;  // 0073A71F add esp, 0x14
    return Ret(c);  // 0073A722 ret
}

// AeThreadFunctor5_ent_f_str_b_f_Invoke_MONS1 (0073A7D0): calls a call through [esi+0x04]
void AeThreadFunctor5_ent_f_str_b_f_Invoke_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 0073A7D0 push ecx
    Push(c, c.esi);  // 0073A7D1 push esi
    c.esi = c.ecx;  // 0073A7D2 mov esi, ecx
    c.eax = R32(c.esi + 0x18u);  // 0073A7D4 mov eax, [esi+0x18]
    c.ecx = 0u;  // 0073A7D7 xor ecx, ecx
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x14u)));  // 0073A7D9 mov cl, byte ptr [esi+0x14]
    Push(c, c.eax);  // 0073A7DC push eax
    c.edx = c.esi + 0x10u;  // 0073A7DD lea edx, [esi+0x10]
    Push(c, c.ecx);  // 0073A7E0 push ecx
    Push(c, c.ecx);  // 0073A7E1 push ecx
    c.ecx = c.esp;  // 0073A7E2 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0073A7E4 mov [esp+0x10], esp
    Push(c, c.edx);  // 0073A7E8 push edx
    CallAt(c, 0x0011D5E0, 0x0073A7EE);  // 0073A7E9 call 0x0011D5E0
    c.eax = R32(c.esi + 0xCu);  // 0073A7EE mov eax, [esi+0x0C]
    Push(c, c.eax);  // 0073A7F1 push eax
    Push(c, c.ecx);  // 0073A7F2 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0073A7F3 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0073A7F6 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0073A7F8 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0073A7FC mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0073A801);  // 0073A7FE call [esi+0x04]
    c.esp = c.esp + 0x14u;  // 0073A801 add esp, 0x14
    c.esi = Pop(c);  // 0073A804 pop esi
    c.ecx = Pop(c);  // 0073A805 pop ecx
    return Ret(c);  // 0073A806 ret
}

// AeThreadFunctor5_ent_ent_f_f_b_Invoke_MONS1 (0073A810): calls a call through [ecx+0x04]
void AeThreadFunctor5_ent_ent_f_f_b_Invoke_MONS1(X86Context& c) {
    c.edx = R32(c.ecx + 0x14u);  // 0073A810 mov edx, [ecx+0x14]
    c.eax = 0u;  // 0073A813 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x18u)));  // 0073A815 mov al, byte ptr [ecx+0x18]
    Push(c, c.eax);  // 0073A818 push eax
    c.eax = R32(c.ecx + 0x10u);  // 0073A819 mov eax, [ecx+0x10]
    Push(c, c.edx);  // 0073A81C push edx
    c.edx = R32(c.ecx + 0xCu);  // 0073A81D mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0073A820 push eax
    Push(c, c.ecx);  // 0073A821 push ecx
    c.eax = c.esp;  // 0073A822 mov eax, esp
    W32(c.eax, c.edx);  // 0073A824 mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 0073A826 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0073A829 push ecx
    c.eax = c.esp;  // 0073A82A mov eax, esp
    W32(c.eax, c.edx);  // 0073A82C mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0073A831);  // 0073A82E call [ecx+0x04]
    c.esp = c.esp + 0x14u;  // 0073A831 add esp, 0x14
    return Ret(c);  // 0073A834 ret
}

// AeThreadFunctor7_ent_str_str_RespawnerAttributes_i_str_str_MONS1_Invoke (0073A860): calls 0x52BA50, a call through [esi+0x04]; sets the level object's byte +0x110; in an SEH frame, its script strings released
void AeThreadFunctor7_ent_str_str_RespawnerAttributes_i_str_str_MONS1_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073A860 push 0xFFFFFFFF
    Push(c, 0x365300u);  // 0073A862 push 0x365300
    c.eax = R32(c.fs_base);  // 0073A867 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073A86D push eax
    W32(c.fs_base, c.esp);  // 0073A86E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0073A875 sub esp, 0x14
    Push(c, c.esi);  // 0073A878 push esi
    c.esi = c.ecx;  // 0073A879 mov esi, ecx
    Push(c, c.ecx);  // 0073A87B push ecx
    c.eax = c.esi + 0xFCu;  // 0073A87C lea eax, [esi+0xFC]
    c.ecx = c.esp;  // 0073A882 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0073A884 mov [esp+0x08], esp
    Push(c, c.eax);  // 0073A888 push eax
    CallAt(c, 0x0011D5E0, 0x0073A88E);  // 0073A889 call 0x0011D5E0
    Push(c, c.ecx);  // 0073A88E push ecx
    c.edx = c.esi + 0xF8u;  // 0073A88F lea edx, [esi+0xF8]
    c.ecx = c.esp;  // 0073A895 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0073A897 mov [esp+0x10], esp
    Push(c, c.edx);  // 0073A89B push edx
    W32(c.esp + 0x2Cu, 0x0u);  // 0073A89C mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D5E0, 0x0073A8A9);  // 0073A8A4 call 0x0011D5E0
    c.eax = R32(c.esi + 0xF4u);  // 0073A8A9 mov eax, [esi+0xF4]
    Push(c, c.eax);  // 0073A8AF push eax
    c.esp = c.esp - 0xE0u;  // 0073A8B0 sub esp, 0xE0
    c.edx = c.esi + 0x14u;  // 0073A8B6 lea edx, [esi+0x14]
    c.ecx = c.esp;  // 0073A8B9 mov ecx, esp
    W32(c.esp + 0xF8u, c.esp);  // 0073A8BB mov [esp+0xF8], esp
    Push(c, c.edx);  // 0073A8C2 push edx
    W8(c.esp + 0x110u, uint8_t(0x1u));  // 0073A8C3 mov byte ptr [esp+0x110], 0x01
    CallAt(c, 0x0052BA50, 0x0073A8D0);  // 0073A8CB call 0x0052BA50
    Push(c, c.ecx);  // 0073A8D0 push ecx
    c.eax = c.esi + 0x10u;  // 0073A8D1 lea eax, [esi+0x10]
    c.ecx = c.esp;  // 0073A8D4 mov ecx, esp
    W32(c.esp + 0x100u, c.esp);  // 0073A8D6 mov [esp+0x100], esp
    Push(c, c.eax);  // 0073A8DD push eax
    W8(c.esp + 0x114u, uint8_t(0x2u));  // 0073A8DE mov byte ptr [esp+0x114], 0x02
    CallAt(c, 0x0011D5E0, 0x0073A8EB);  // 0073A8E6 call 0x0011D5E0
    Push(c, c.ecx);  // 0073A8EB push ecx
    c.edx = c.esi + 0xCu;  // 0073A8EC lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 0073A8EF mov ecx, esp
    W32(c.esp + 0x108u, c.esp);  // 0073A8F1 mov [esp+0x108], esp
    Push(c, c.edx);  // 0073A8F8 push edx
    W8(c.esp + 0x118u, uint8_t(0x3u));  // 0073A8F9 mov byte ptr [esp+0x118], 0x03
    CallAt(c, 0x0011D5E0, 0x0073A906);  // 0073A901 call 0x0011D5E0
    Push(c, c.ecx);  // 0073A906 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0073A907 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0073A90A mov eax, esp
    W32(c.esp + 0x10Cu, c.esp);  // 0073A90C mov [esp+0x10C], esp
    W32(c.eax, c.ecx);  // 0073A913 mov [eax], ecx
    W32(c.esp + 0x118u, 0xFFFFFFFFu);  // 0073A915 mov dword ptr [esp+0x118], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x0073A923);  // 0073A920 call [esi+0x04]
    c.ecx = R32(c.esp + 0x110u);  // 0073A923 mov ecx, [esp+0x110]
    c.esp = c.esp + 0xF8u;  // 0073A92A add esp, 0xF8
    W32(c.fs_base, c.ecx);  // 0073A930 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0073A937 pop esi
    c.esp = c.esp + 0x20u;  // 0073A938 add esp, 0x20
    return Ret(c);  // 0073A93B ret
}

// Scr_StartThread_vt0081a360_MONS1 (0073AA70): calls the script interface's ScrIface_Alloc, AeThreadFunctor10_vt0081a360_MONS1_Ctor, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Scr_StartThread_vt0081a360_MONS1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073AA70 push 0xFFFFFFFF
    Push(c, 0x36531Bu);  // 0073AA72 push 0x36531B
    c.eax = R32(c.fs_base);  // 0073AA77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073AA7D push eax
    W32(c.fs_base, c.esp);  // 0073AA7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073AA85 push ecx
    Push(c, 0x30u);  // 0073AA86 push 0x30
    CallAt(c, R32(0x922928u), 0x0073AA8E);  // 0073AA88 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073AA8E add esp, 0x04
    W32(c.esp, c.eax);  // 0073AA91 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0073AA96 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0073AA9E jz 0x0073AAE0
        c.ecx = R32(c.esp + 0x4Cu);  // 0073AAA0 mov ecx, [esp+0x4C]
        c.edx = R32(c.esp + 0x48u);  // 0073AAA4 mov edx, [esp+0x48]
        Push(c, c.ecx);  // 0073AAA8 push ecx
        c.ecx = R32(c.esp + 0x48u);  // 0073AAA9 mov ecx, [esp+0x48]
        Push(c, c.edx);  // 0073AAAD push edx
        c.edx = R32(c.esp + 0x48u);  // 0073AAAE mov edx, [esp+0x48]
        Push(c, c.ecx);  // 0073AAB2 push ecx
        c.ecx = R32(c.esp + 0x48u);  // 0073AAB3 mov ecx, [esp+0x48]
        Push(c, c.edx);  // 0073AAB7 push edx
        c.edx = R32(c.esp + 0x48u);  // 0073AAB8 mov edx, [esp+0x48]
        Push(c, c.ecx);  // 0073AABC push ecx
        c.ecx = R32(c.esp + 0x48u);  // 0073AABD mov ecx, [esp+0x48]
        Push(c, c.edx);  // 0073AAC1 push edx
        c.edx = R32(c.esp + 0x48u);  // 0073AAC2 mov edx, [esp+0x48]
        Push(c, c.ecx);  // 0073AAC6 push ecx
        c.ecx = R32(c.esp + 0x48u);  // 0073AAC7 mov ecx, [esp+0x48]
        Push(c, c.edx);  // 0073AACB push edx
        Push(c, c.ecx);  // 0073AACC push ecx
        c.ecx = R32(c.esp + 0x48u);  // 0073AACD mov ecx, [esp+0x48]
        c.edx = c.esp + 0x4Cu;  // 0073AAD1 lea edx, [esp+0x4C]
        Push(c, c.edx);  // 0073AAD5 push edx
        Push(c, c.ecx);  // 0073AAD6 push ecx
        c.ecx = c.eax;  // 0073AAD7 mov ecx, eax
        CallAt(c, 0x00739B30, 0x0073AADE);  // 0073AAD9 call 0x00739B30
        goto loc_0073AAE2;  // 0073AADE jmp 0x0073AAE2
    }
    c.eax = 0u;  // 0073AAE0 xor eax, eax
loc_0073AAE2:
    c.edx = R32(c.esp + 0x14u);  // 0073AAE2 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0073AAE6 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0073AAEA push edx
    c.edx = R32(c.esp + 0x20u);  // 0073AAEB mov edx, [esp+0x20]
    Push(c, c.eax);  // 0073AAEF push eax
    c.eax = R32(c.esp + 0x30u);  // 0073AAF0 mov eax, [esp+0x30]
    Push(c, c.eax);  // 0073AAF4 push eax
    c.eax = R32(c.esp + 0x24u);  // 0073AAF5 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0073AAF9 push ecx
    Push(c, c.edx);  // 0073AAFA push edx
    Push(c, c.eax);  // 0073AAFB push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0073AAFC mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0073AB0A);  // 0073AB04 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073AB0A mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0073AB0E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0073AB15 add esp, 0x28
    return Ret(c);  // 0073AB18 ret
}

// Scr_StartThread_ent_str_TracerSweepAttributes_hash_MONS1 (0073AC50): calls the script interface's ScrIface_Alloc, AeThreadFunctor4_ent_str_TracerSweepAttributes_hash_MONS1_Ctor, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Scr_StartThread_ent_str_TracerSweepAttributes_hash_MONS1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073AC50 push 0xFFFFFFFF
    Push(c, 0x36531Bu);  // 0073AC52 push 0x36531B
    c.eax = R32(c.fs_base);  // 0073AC57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073AC5D push eax
    W32(c.fs_base, c.esp);  // 0073AC5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073AC65 push ecx
    Push(c, 0x2Cu);  // 0073AC66 push 0x2C
    CallAt(c, R32(0x922928u), 0x0073AC6E);  // 0073AC68 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073AC6E add esp, 0x04
    W32(c.esp, c.eax);  // 0073AC71 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0073AC76 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0073AC7E jz 0x0073ACA2
        c.ecx = R32(c.esp + 0x34u);  // 0073AC80 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 0073AC84 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 0073AC88 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0073AC89 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0073AC8D push edx
        Push(c, c.ecx);  // 0073AC8E push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0073AC8F mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 0073AC93 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0073AC97 push edx
        Push(c, c.ecx);  // 0073AC98 push ecx
        c.ecx = c.eax;  // 0073AC99 mov ecx, eax
        CallAt(c, 0x00739E90, 0x0073ACA0);  // 0073AC9B call 0x00739E90
        goto loc_0073ACA4;  // 0073ACA0 jmp 0x0073ACA4
    }
    c.eax = 0u;  // 0073ACA2 xor eax, eax
loc_0073ACA4:
    c.edx = R32(c.esp + 0x14u);  // 0073ACA4 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0073ACA8 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0073ACAC push edx
    c.edx = R32(c.esp + 0x20u);  // 0073ACAD mov edx, [esp+0x20]
    Push(c, c.eax);  // 0073ACB1 push eax
    c.eax = R32(c.esp + 0x30u);  // 0073ACB2 mov eax, [esp+0x30]
    Push(c, c.eax);  // 0073ACB6 push eax
    c.eax = R32(c.esp + 0x24u);  // 0073ACB7 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0073ACBB push ecx
    Push(c, c.edx);  // 0073ACBC push edx
    Push(c, c.eax);  // 0073ACBD push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0073ACBE mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0073ACCC);  // 0073ACC6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073ACCC mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0073ACD0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0073ACD7 add esp, 0x28
    return Ret(c);  // 0073ACDA ret
}

// Scr_StartThread_ent_str_str_RespawnerAttributes_i_str_str_MONS1 (0073AEA0): calls the script interface's ScrIface_Alloc, AeThreadFunctor7_ent_str_str_RespawnerAttributes_i_str_str_MONS1_Ctor, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Scr_StartThread_ent_str_str_RespawnerAttributes_i_str_str_MONS1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073AEA0 push 0xFFFFFFFF
    Push(c, 0x36531Bu);  // 0073AEA2 push 0x36531B
    c.eax = R32(c.fs_base);  // 0073AEA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073AEAD push eax
    W32(c.fs_base, c.esp);  // 0073AEAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073AEB5 push ecx
    Push(c, 0x100u);  // 0073AEB6 push 0x100
    CallAt(c, R32(0x922928u), 0x0073AEC1);  // 0073AEBB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073AEC1 add esp, 0x04
    W32(c.esp, c.eax);  // 0073AEC4 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0073AEC9 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0073AED1 jz 0x0073AF04
        c.ecx = R32(c.esp + 0x40u);  // 0073AED3 mov ecx, [esp+0x40]
        c.edx = R32(c.esp + 0x3Cu);  // 0073AED7 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 0073AEDB push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 0073AEDC mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 0073AEE0 push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0073AEE1 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 0073AEE5 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 0073AEE6 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 0073AEEA push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0073AEEB mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 0073AEEF push ecx
        Push(c, c.edx);  // 0073AEF0 push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0073AEF1 mov edx, [esp+0x3C]
        c.ecx = c.esp + 0x40u;  // 0073AEF5 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 0073AEF9 push ecx
        Push(c, c.edx);  // 0073AEFA push edx
        c.ecx = c.eax;  // 0073AEFB mov ecx, eax
        CallAt(c, 0x0073A320, 0x0073AF02);  // 0073AEFD call 0x0073A320
        goto loc_0073AF06;  // 0073AF02 jmp 0x0073AF06
    }
    c.eax = 0u;  // 0073AF04 xor eax, eax
loc_0073AF06:
    c.ecx = R32(c.esp + 0x14u);  // 0073AF06 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0073AF0A mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0073AF0E push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0073AF0F mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0073AF13 push eax
    c.eax = R32(c.esp + 0x28u);  // 0073AF14 mov eax, [esp+0x28]
    Push(c, c.edx);  // 0073AF18 push edx
    c.edx = R32(c.esp + 0x24u);  // 0073AF19 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0073AF1D push eax
    Push(c, c.ecx);  // 0073AF1E push ecx
    Push(c, c.edx);  // 0073AF1F push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0073AF20 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0073AF2E);  // 0073AF28 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073AF2E mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0073AF32 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0073AF39 add esp, 0x28
    return Ret(c);  // 0073AF3C ret
}

// AeThreadFunctor6_ent_ent_b_str_ent_str_MONS1_Dtor (0073B280): only script string and memory bookkeeping: ScriptString_Release; in an SEH frame, its script strings released
void AeThreadFunctor6_ent_ent_b_str_ent_str_MONS1_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073B280 push 0xFFFFFFFF
    Push(c, 0x3651A3u);  // 0073B282 push 0x3651A3
    c.eax = R32(c.fs_base);  // 0073B287 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073B28D push eax
    W32(c.fs_base, c.esp);  // 0073B28E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073B295 push ecx
    Push(c, c.esi);  // 0073B296 push esi
    c.esi = c.ecx;  // 0073B297 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073B299 mov [esp+0x04], esi
    c.ecx = c.esi + 0x1Cu;  // 0073B29D lea ecx, [esi+0x1C]
    W32(c.esp + 0x10u, 0x1u);  // 0073B2A0 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x0073B2AD);  // 0073B2A8 call 0x0011D640
    c.ecx = c.esi + 0x14u;  // 0073B2AD lea ecx, [esi+0x14]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0073B2B0 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0073B2BA);  // 0073B2B5 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0073B2BA mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0073B2BE mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0073B2C4 pop esi
    W32(c.fs_base, c.ecx);  // 0073B2C5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073B2CC add esp, 0x10
    return Ret(c);  // 0073B2CF ret
}

// AeThreadFunctor10_vt0081a360_MONS1_Dtor (0073B310): calls ; sets the level object's byte +0x10; in an SEH frame, its script strings released
void AeThreadFunctor10_vt0081a360_MONS1_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073B310 push 0xFFFFFFFF
    Push(c, 0x365359u);  // 0073B312 push 0x365359
    c.eax = R32(c.fs_base);  // 0073B317 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073B31D push eax
    W32(c.fs_base, c.esp);  // 0073B31E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073B325 push ecx
    Push(c, c.esi);  // 0073B326 push esi
    c.esi = c.ecx;  // 0073B327 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073B329 mov [esp+0x04], esi
    c.ecx = c.esi + 0x28u;  // 0073B32D lea ecx, [esi+0x28]
    W32(c.esp + 0x10u, 0x3u);  // 0073B330 mov dword ptr [esp+0x10], 0x03
    CallAt(c, 0x0011D640, 0x0073B33D);  // 0073B338 call 0x0011D640
    c.ecx = c.esi + 0x1Cu;  // 0073B33D lea ecx, [esi+0x1C]
    W8(c.esp + 0x10u, uint8_t(0x2u));  // 0073B340 mov byte ptr [esp+0x10], 0x02
    CallAt(c, 0x0011D640, 0x0073B34A);  // 0073B345 call 0x0011D640
    c.ecx = c.esi + 0x10u;  // 0073B34A lea ecx, [esi+0x10]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0073B34D mov byte ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x0073B357);  // 0073B352 call 0x0011D640
    c.ecx = c.esi + 0xCu;  // 0073B357 lea ecx, [esi+0x0C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0073B35A mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0073B364);  // 0073B35F call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0073B364 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0073B368 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0073B36E pop esi
    W32(c.fs_base, c.ecx);  // 0073B36F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073B376 add esp, 0x10
    return Ret(c);  // 0073B379 ret
}

// AeThreadFunctor6_ent_str_str_f_b_str_MONS1_Dtor (0073B3F0): calls ; sets the level object's byte +0x10; in an SEH frame, its script strings released
void AeThreadFunctor6_ent_str_str_f_b_str_MONS1_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073B3F0 push 0xFFFFFFFF
    Push(c, 0x3651FEu);  // 0073B3F2 push 0x3651FE
    c.eax = R32(c.fs_base);  // 0073B3F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073B3FD push eax
    W32(c.fs_base, c.esp);  // 0073B3FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073B405 push ecx
    Push(c, c.esi);  // 0073B406 push esi
    c.esi = c.ecx;  // 0073B407 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073B409 mov [esp+0x04], esi
    c.ecx = c.esi + 0x1Cu;  // 0073B40D lea ecx, [esi+0x1C]
    W32(c.esp + 0x10u, 0x2u);  // 0073B410 mov dword ptr [esp+0x10], 0x02
    CallAt(c, 0x0011D640, 0x0073B41D);  // 0073B418 call 0x0011D640
    c.ecx = c.esi + 0x10u;  // 0073B41D lea ecx, [esi+0x10]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0073B420 mov byte ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x0073B42A);  // 0073B425 call 0x0011D640
    c.ecx = c.esi + 0xCu;  // 0073B42A lea ecx, [esi+0x0C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0073B42D mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0073B437);  // 0073B432 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0073B437 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0073B43B mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0073B441 pop esi
    W32(c.fs_base, c.ecx);  // 0073B442 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073B449 add esp, 0x10
    return Ret(c);  // 0073B44C ret
}

// AeThreadFunctor7_ent_str_str_RespawnerAttributes_i_str_str_MONS1_Dtor (0073B5C0): calls 0x52B970; sets the level object's byte +0x10; in an SEH frame, its script strings released
void AeThreadFunctor7_ent_str_str_RespawnerAttributes_i_str_str_MONS1_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073B5C0 push 0xFFFFFFFF
    Push(c, 0x365287u);  // 0073B5C2 push 0x365287
    c.eax = R32(c.fs_base);  // 0073B5C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073B5CD push eax
    W32(c.fs_base, c.esp);  // 0073B5CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073B5D5 push ecx
    Push(c, c.esi);  // 0073B5D6 push esi
    c.esi = c.ecx;  // 0073B5D7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073B5D9 mov [esp+0x04], esi
    c.ecx = c.esi + 0xFCu;  // 0073B5DD lea ecx, [esi+0xFC]
    W32(c.esp + 0x10u, 0x4u);  // 0073B5E3 mov dword ptr [esp+0x10], 0x04
    CallAt(c, 0x0011D640, 0x0073B5F0);  // 0073B5EB call 0x0011D640
    c.ecx = c.esi + 0xF8u;  // 0073B5F0 lea ecx, [esi+0xF8]
    W8(c.esp + 0x10u, uint8_t(0x3u));  // 0073B5F6 mov byte ptr [esp+0x10], 0x03
    CallAt(c, 0x0011D640, 0x0073B600);  // 0073B5FB call 0x0011D640
    c.ecx = c.esi + 0x14u;  // 0073B600 lea ecx, [esi+0x14]
    W8(c.esp + 0x10u, uint8_t(0x2u));  // 0073B603 mov byte ptr [esp+0x10], 0x02
    CallAt(c, 0x0052B970, 0x0073B60D);  // 0073B608 call 0x0052B970
    c.ecx = c.esi + 0x10u;  // 0073B60D lea ecx, [esi+0x10]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0073B610 mov byte ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x0073B61A);  // 0073B615 call 0x0011D640
    c.ecx = c.esi + 0xCu;  // 0073B61A lea ecx, [esi+0x0C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0073B61D mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0073B627);  // 0073B622 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0073B627 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0073B62B mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0073B631 pop esi
    W32(c.fs_base, c.ecx);  // 0073B632 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073B639 add esp, 0x10
    return Ret(c);  // 0073B63C ret
}

// AeThreadFunctor5_ent_vec_vec_vec_str_MONS1_Dtor (0073B6D0): only script string and memory bookkeeping: ScriptString_Release; in an SEH frame, its script strings released
void AeThreadFunctor5_ent_vec_vec_vec_str_MONS1_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073B6D0 push 0xFFFFFFFF
    Push(c, 0x365378u);  // 0073B6D2 push 0x365378
    c.eax = R32(c.fs_base);  // 0073B6D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073B6DD push eax
    W32(c.fs_base, c.esp);  // 0073B6DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073B6E5 push ecx
    Push(c, c.esi);  // 0073B6E6 push esi
    c.esi = c.ecx;  // 0073B6E7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073B6E9 mov [esp+0x04], esi
    c.ecx = c.esi + 0x30u;  // 0073B6ED lea ecx, [esi+0x30]
    W32(c.esp + 0x10u, 0x0u);  // 0073B6F0 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0073B6FD);  // 0073B6F8 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0073B6FD mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0073B701 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0073B707 pop esi
    W32(c.fs_base, c.ecx);  // 0073B708 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073B70F add esp, 0x10
    return Ret(c);  // 0073B712 ret
}

// AeThreadFunctor6_ent_ent_i_b_str_str_MONS1_Dtor (0073B740): only script string and memory bookkeeping: ScriptString_Release; in an SEH frame, its script strings released
void AeThreadFunctor6_ent_ent_i_b_str_str_MONS1_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073B740 push 0xFFFFFFFF
    Push(c, 0x3652B3u);  // 0073B742 push 0x3652B3
    c.eax = R32(c.fs_base);  // 0073B747 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073B74D push eax
    W32(c.fs_base, c.esp);  // 0073B74E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073B755 push ecx
    Push(c, c.esi);  // 0073B756 push esi
    c.esi = c.ecx;  // 0073B757 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073B759 mov [esp+0x04], esi
    c.ecx = c.esi + 0x1Cu;  // 0073B75D lea ecx, [esi+0x1C]
    W32(c.esp + 0x10u, 0x1u);  // 0073B760 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x0073B76D);  // 0073B768 call 0x0011D640
    c.ecx = c.esi + 0x18u;  // 0073B76D lea ecx, [esi+0x18]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0073B770 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0073B77A);  // 0073B775 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0073B77A mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0073B77E mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0073B784 pop esi
    W32(c.fs_base, c.ecx);  // 0073B785 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073B78C add esp, 0x10
    return Ret(c);  // 0073B78F ret
}

// AeThreadFunctor3_ent_arrent_b_MONS1_Ctor (0073BA60): calls PtrVector_Assign_PROLOGUE_45C270; in an SEH frame, its script strings released (ret 0x10)
void AeThreadFunctor3_ent_arrent_b_MONS1_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073BA60 push 0xFFFFFFFF
    Push(c, 0x365378u);  // 0073BA62 push 0x365378
    c.eax = R32(c.fs_base);  // 0073BA67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073BA6D push eax
    W32(c.fs_base, c.esp);  // 0073BA6E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073BA75 push ecx
    Push(c, c.esi);  // 0073BA76 push esi
    c.esi = c.ecx;  // 0073BA77 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073BA79 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 0073BA7D mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 0073BA81 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 0073BA85 mov [esi+0x04], ecx
    W32(c.esi, 0x81B100u);  // 0073BA88 mov dword ptr [esi], 0x81B100
    c.ecx = R32(c.edx);  // 0073BA8E mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 0073BA90 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 0073BA94 mov [esi+0x08], ecx
    c.eax = 0u;  // 0073BA97 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 0073BA99 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 0073BA9C push edx
    W32(c.esp + 0x14u, c.eax);  // 0073BA9D mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 0073BAA1 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0073BAA3 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0073BAA6 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0073BAAE);  // 0073BAA9 call 0x0045C270
    c.eax = R32(c.esp + 0x24u);  // 0073BAAE mov eax, [esp+0x24]
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0073BAB2 mov cl, byte ptr [eax]
    W8(c.esi + 0x18u, uint8_t((c.ecx & 0xFF)));  // 0073BAB4 mov byte ptr [esi+0x18], cl
    c.ecx = R32(c.esp + 0x8u);  // 0073BAB7 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0073BABB mov eax, esi
    c.esi = Pop(c);  // 0073BABD pop esi
    W32(c.fs_base, c.ecx);  // 0073BABE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073BAC5 add esp, 0x10
    return Ret(c, 0x10);  // 0073BAC8 ret 0x10
}

// AeThreadFunctor5_ent_arrent_b_f_f_MONS1_Ctor (0073BAD0): calls PtrVector_Assign_PROLOGUE_45C270; in an SEH frame, its script strings released (ret 0x18)
void AeThreadFunctor5_ent_arrent_b_f_f_MONS1_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073BAD0 push 0xFFFFFFFF
    Push(c, 0x365378u);  // 0073BAD2 push 0x365378
    c.eax = R32(c.fs_base);  // 0073BAD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073BADD push eax
    W32(c.fs_base, c.esp);  // 0073BADE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073BAE5 push ecx
    Push(c, c.esi);  // 0073BAE6 push esi
    c.esi = c.ecx;  // 0073BAE7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073BAE9 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 0073BAED mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 0073BAF1 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 0073BAF5 mov [esi+0x04], ecx
    W32(c.esi, 0x81B10Cu);  // 0073BAF8 mov dword ptr [esi], 0x81B10C
    c.ecx = R32(c.edx);  // 0073BAFE mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 0073BB00 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 0073BB04 mov [esi+0x08], ecx
    c.eax = 0u;  // 0073BB07 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 0073BB09 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 0073BB0C push edx
    W32(c.esp + 0x14u, c.eax);  // 0073BB0D mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 0073BB11 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0073BB13 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0073BB16 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0073BB1E);  // 0073BB19 call 0x0045C270
    c.eax = R32(c.esp + 0x24u);  // 0073BB1E mov eax, [esp+0x24]
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0073BB22 mov cl, byte ptr [eax]
    c.edx = R32(c.esp + 0x28u);  // 0073BB24 mov edx, [esp+0x28]
    W8(c.esi + 0x18u, uint8_t((c.ecx & 0xFF)));  // 0073BB28 mov byte ptr [esi+0x18], cl
    c.eax = R32(c.edx);  // 0073BB2B mov eax, [edx]
    c.ecx = R32(c.esp + 0x2Cu);  // 0073BB2D mov ecx, [esp+0x2C]
    W32(c.esi + 0x1Cu, c.eax);  // 0073BB31 mov [esi+0x1C], eax
    c.edx = R32(c.ecx);  // 0073BB34 mov edx, [ecx]
    c.ecx = R32(c.esp + 0x8u);  // 0073BB36 mov ecx, [esp+0x08]
    W32(c.esi + 0x20u, c.edx);  // 0073BB3A mov [esi+0x20], edx
    c.eax = c.esi;  // 0073BB3D mov eax, esi
    c.esi = Pop(c);  // 0073BB3F pop esi
    W32(c.fs_base, c.ecx);  // 0073BB40 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073BB47 add esp, 0x10
    return Ret(c, 0x18);  // 0073BB4A ret 0x18
}

// AeThreadFunctor4_ent_arrent_b_f_MONS1_Ctor (0073BB50): calls PtrVector_Assign_PROLOGUE_45C270; in an SEH frame, its script strings released (ret 0x14)
void AeThreadFunctor4_ent_arrent_b_f_MONS1_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073BB50 push 0xFFFFFFFF
    Push(c, 0x365378u);  // 0073BB52 push 0x365378
    c.eax = R32(c.fs_base);  // 0073BB57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073BB5D push eax
    W32(c.fs_base, c.esp);  // 0073BB5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073BB65 push ecx
    Push(c, c.esi);  // 0073BB66 push esi
    c.esi = c.ecx;  // 0073BB67 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073BB69 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 0073BB6D mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 0073BB71 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 0073BB75 mov [esi+0x04], ecx
    W32(c.esi, 0x81B118u);  // 0073BB78 mov dword ptr [esi], 0x81B118
    c.ecx = R32(c.edx);  // 0073BB7E mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 0073BB80 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 0073BB84 mov [esi+0x08], ecx
    c.eax = 0u;  // 0073BB87 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 0073BB89 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 0073BB8C push edx
    W32(c.esp + 0x14u, c.eax);  // 0073BB8D mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 0073BB91 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0073BB93 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0073BB96 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0073BB9E);  // 0073BB99 call 0x0045C270
    c.eax = R32(c.esp + 0x24u);  // 0073BB9E mov eax, [esp+0x24]
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0073BBA2 mov cl, byte ptr [eax]
    c.edx = R32(c.esp + 0x28u);  // 0073BBA4 mov edx, [esp+0x28]
    W8(c.esi + 0x18u, uint8_t((c.ecx & 0xFF)));  // 0073BBA8 mov byte ptr [esi+0x18], cl
    c.eax = R32(c.edx);  // 0073BBAB mov eax, [edx]
    c.ecx = R32(c.esp + 0x8u);  // 0073BBAD mov ecx, [esp+0x08]
    W32(c.esi + 0x1Cu, c.eax);  // 0073BBB1 mov [esi+0x1C], eax
    c.eax = c.esi;  // 0073BBB4 mov eax, esi
    c.esi = Pop(c);  // 0073BBB6 pop esi
    W32(c.fs_base, c.ecx);  // 0073BBB7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073BBBE add esp, 0x10
    return Ret(c, 0x14);  // 0073BBC1 ret 0x14
}

// AeThreadFunctor4_ent_arrent_ent_pathnode_Invoke_MONS1 (0073BD00): calls PtrVector_Assign_PROLOGUE_45C270, a call through [esi+0x04]
void AeThreadFunctor4_ent_arrent_ent_pathnode_Invoke_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 0073BD00 push ecx
    Push(c, c.esi);  // 0073BD01 push esi
    c.esi = c.ecx;  // 0073BD02 mov esi, ecx
    c.eax = R32(c.esi + 0x1Cu);  // 0073BD04 mov eax, [esi+0x1C]
    Push(c, c.eax);  // 0073BD07 push eax
    Push(c, c.ecx);  // 0073BD08 push ecx
    c.ecx = R32(c.esi + 0x18u);  // 0073BD09 mov ecx, [esi+0x18]
    c.eax = c.esp;  // 0073BD0C mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0073BD0E mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0073BD12 mov [eax], ecx
    c.esp = c.esp - 0xCu;  // 0073BD14 sub esp, 0x0C
    c.ecx = c.esp;  // 0073BD17 mov ecx, esp
    c.eax = 0u;  // 0073BD19 xor eax, eax
    c.edx = c.esi + 0xCu;  // 0073BD1B lea edx, [esi+0x0C]
    W32(c.esp + 0x18u, c.esp);  // 0073BD1E mov [esp+0x18], esp
    Push(c, c.edx);  // 0073BD22 push edx
    W32(c.ecx, c.eax);  // 0073BD23 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0073BD25 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0073BD28 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0073BD30);  // 0073BD2B call 0x0045C270
    Push(c, c.ecx);  // 0073BD30 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0073BD31 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0073BD34 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0073BD36 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0073BD3A mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0073BD3F);  // 0073BD3C call [esi+0x04]
    c.esp = c.esp + 0x18u;  // 0073BD3F add esp, 0x18
    c.esi = Pop(c);  // 0073BD42 pop esi
    c.ecx = Pop(c);  // 0073BD43 pop ecx
    return Ret(c);  // 0073BD44 ret
}

// AeThreadFunctor3_ent_arrent_b_Invoke_MONS1 (0073BD50): calls PtrVector_Assign_PROLOGUE_45C270, a call through [esi+0x04]
void AeThreadFunctor3_ent_arrent_b_Invoke_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 0073BD50 push ecx
    Push(c, c.esi);  // 0073BD51 push esi
    c.esi = c.ecx;  // 0073BD52 mov esi, ecx
    c.eax = 0u;  // 0073BD54 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x18u)));  // 0073BD56 mov al, byte ptr [esi+0x18]
    c.edx = c.esi + 0xCu;  // 0073BD59 lea edx, [esi+0x0C]
    Push(c, c.eax);  // 0073BD5C push eax
    c.esp = c.esp - 0xCu;  // 0073BD5D sub esp, 0x0C
    c.ecx = c.esp;  // 0073BD60 mov ecx, esp
    c.eax = 0u;  // 0073BD62 xor eax, eax
    W32(c.esp + 0x14u, c.esp);  // 0073BD64 mov [esp+0x14], esp
    Push(c, c.edx);  // 0073BD68 push edx
    W32(c.ecx, c.eax);  // 0073BD69 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0073BD6B mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0073BD6E mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0073BD76);  // 0073BD71 call 0x0045C270
    Push(c, c.ecx);  // 0073BD76 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0073BD77 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0073BD7A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0073BD7C mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0073BD80 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0073BD85);  // 0073BD82 call [esi+0x04]
    c.esp = c.esp + 0x14u;  // 0073BD85 add esp, 0x14
    c.esi = Pop(c);  // 0073BD88 pop esi
    c.ecx = Pop(c);  // 0073BD89 pop ecx
    return Ret(c);  // 0073BD8A ret
}

// AeThreadFunctor5_ent_arrent_b_f_f_Invoke_MONS1 (0073BD90): calls PtrVector_Assign_PROLOGUE_45C270, a call through [esi+0x04]
void AeThreadFunctor5_ent_arrent_b_f_f_Invoke_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 0073BD90 push ecx
    Push(c, c.esi);  // 0073BD91 push esi
    c.esi = c.ecx;  // 0073BD92 mov esi, ecx
    c.eax = R32(c.esi + 0x20u);  // 0073BD94 mov eax, [esi+0x20]
    c.ecx = R32(c.esi + 0x1Cu);  // 0073BD97 mov ecx, [esi+0x1C]
    c.edx = 0u;  // 0073BD9A xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x18u)));  // 0073BD9C mov dl, byte ptr [esi+0x18]
    Push(c, c.eax);  // 0073BD9F push eax
    Push(c, c.ecx);  // 0073BDA0 push ecx
    c.eax = 0u;  // 0073BDA1 xor eax, eax
    Push(c, c.edx);  // 0073BDA3 push edx
    c.esp = c.esp - 0xCu;  // 0073BDA4 sub esp, 0x0C
    c.ecx = c.esp;  // 0073BDA7 mov ecx, esp
    W32(c.ecx, c.eax);  // 0073BDA9 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0073BDAB mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0073BDAE mov [ecx+0x08], eax
    c.eax = c.esi + 0xCu;  // 0073BDB1 lea eax, [esi+0x0C]
    W32(c.esp + 0x1Cu, c.esp);  // 0073BDB4 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0073BDB8 push eax
    CallAt(c, 0x0045C270, 0x0073BDBE);  // 0073BDB9 call 0x0045C270
    Push(c, c.ecx);  // 0073BDBE push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0073BDBF mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0073BDC2 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0073BDC4 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0073BDC8 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0073BDCD);  // 0073BDCA call [esi+0x04]
    c.esp = c.esp + 0x1Cu;  // 0073BDCD add esp, 0x1C
    c.esi = Pop(c);  // 0073BDD0 pop esi
    c.ecx = Pop(c);  // 0073BDD1 pop ecx
    return Ret(c);  // 0073BDD2 ret
}

// AeThreadFunctor4_ent_arrent_b_f_Invoke_MONS1 (0073BDE0): calls PtrVector_Assign_PROLOGUE_45C270, a call through [esi+0x04]
void AeThreadFunctor4_ent_arrent_b_f_Invoke_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 0073BDE0 push ecx
    Push(c, c.esi);  // 0073BDE1 push esi
    c.esi = c.ecx;  // 0073BDE2 mov esi, ecx
    c.eax = R32(c.esi + 0x1Cu);  // 0073BDE4 mov eax, [esi+0x1C]
    c.ecx = 0u;  // 0073BDE7 xor ecx, ecx
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x18u)));  // 0073BDE9 mov cl, byte ptr [esi+0x18]
    Push(c, c.eax);  // 0073BDEC push eax
    c.eax = 0u;  // 0073BDED xor eax, eax
    c.edx = c.esi + 0xCu;  // 0073BDEF lea edx, [esi+0x0C]
    Push(c, c.ecx);  // 0073BDF2 push ecx
    c.esp = c.esp - 0xCu;  // 0073BDF3 sub esp, 0x0C
    c.ecx = c.esp;  // 0073BDF6 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0073BDF8 mov [esp+0x18], esp
    Push(c, c.edx);  // 0073BDFC push edx
    W32(c.ecx, c.eax);  // 0073BDFD mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0073BDFF mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0073BE02 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0073BE0A);  // 0073BE05 call 0x0045C270
    Push(c, c.ecx);  // 0073BE0A push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0073BE0B mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0073BE0E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0073BE10 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0073BE14 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0073BE19);  // 0073BE16 call [esi+0x04]
    c.esp = c.esp + 0x18u;  // 0073BE19 add esp, 0x18
    c.esi = Pop(c);  // 0073BE1C pop esi
    c.ecx = Pop(c);  // 0073BE1D pop ecx
    return Ret(c);  // 0073BE1E ret
}

// BroLvl_mons1_Level_Ctor (0073CF80): calls util_wad_Level_Ctor_PROLOGUE, HashMap_Ctor_PROLOGUE, HashMap_Ctor_PROLOGUE_4; sets the level object's byte +0x20; in an SEH frame, its script strings released
void BroLvl_mons1_Level_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073CF80 push 0xFFFFFFFF
    Push(c, 0x365406u);  // 0073CF82 push 0x365406
    c.eax = R32(c.fs_base);  // 0073CF87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073CF8D push eax
    W32(c.fs_base, c.esp);  // 0073CF8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0073CF95 sub esp, 0x08
    Push(c, c.esi);  // 0073CF98 push esi
    c.esi = c.ecx;  // 0073CF99 mov esi, ecx
    Push(c, c.edi);  // 0073CF9B push edi
    W32(c.esp + 0xCu, c.esi);  // 0073CF9C mov [esp+0x0C], esi
    CallAt(c, 0x00465BD0, 0x0073CFA5);  // 0073CFA0 call 0x00465BD0
    W32(c.esi, 0x81D404u);  // 0073CFA5 mov dword ptr [esi], 0x81D404
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0073CFAB mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x840u, uint8_t((c.eax & 0xFF)));  // 0073CFB0 mov byte ptr [esi+0x840], al
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0073CFB6 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x848u, uint8_t((c.ecx & 0xFF)));  // 0073CFBC mov byte ptr [esi+0x848], cl
    c.edi = 0u;  // 0073CFC2 xor edi, edi
    W32(c.esi + 0x84Cu, c.edi);  // 0073CFC4 mov [esi+0x84C], edi
    c.edx = R32(0x922EC0u);  // 0073CFCA mov edx, [0x00922EC0]
    W32(c.esi + 0x850u, c.edx);  // 0073CFD0 mov [esi+0x850], edx
    c.eax = R32(0x922EC0u);  // 0073CFD6 mov eax, [0x00922EC0]
    W32(c.esi + 0x854u, c.eax);  // 0073CFDB mov [esi+0x854], eax
    W32(c.esi + 0x858u, c.edi);  // 0073CFE1 mov [esi+0x858], edi
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0073CFE7 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x85Cu, uint8_t((c.ecx & 0xFF)));  // 0073CFED mov byte ptr [esi+0x85C], cl
    c.edx = R32(0x922EC0u);  // 0073CFF3 mov edx, [0x00922EC0]
    W32(c.esi + 0x860u, c.edx);  // 0073CFF9 mov [esi+0x860], edx
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0073CFFF mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x864u, uint8_t((c.eax & 0xFF)));  // 0073D004 mov byte ptr [esi+0x864], al
    W32(c.esi + 0x868u, c.edi);  // 0073D00A mov [esi+0x868], edi
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0073D010 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x870u, uint8_t((c.ecx & 0xFF)));  // 0073D016 mov byte ptr [esi+0x870], cl
    c.edx = R32(0x922EC0u);  // 0073D01C mov edx, [0x00922EC0]
    W32(c.esi + 0x874u, c.edx);  // 0073D022 mov [esi+0x874], edx
    W32(c.esi + 0x878u, c.edi);  // 0073D028 mov [esi+0x878], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0073D02E mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x87Cu, uint8_t((c.eax & 0xFF)));  // 0073D033 mov byte ptr [esi+0x87C], al
    c.ecx = R32(0x922EC0u);  // 0073D039 mov ecx, [0x00922EC0]
    W32(c.esi + 0x880u, c.ecx);  // 0073D03F mov [esi+0x880], ecx
    W32(c.esi + 0x884u, c.edi);  // 0073D045 mov [esi+0x884], edi
    c.edx = R32(0x922EC0u);  // 0073D04B mov edx, [0x00922EC0]
    W32(c.esi + 0x888u, c.edx);  // 0073D051 mov [esi+0x888], edx
    W32(c.esi + 0x88Cu, c.edi);  // 0073D057 mov [esi+0x88C], edi
    LoadSS(c, 0, R32(0x922EB8u));  // 0073D05D movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x890u, c.xmm[0].u[0]);  // 0073D065 movss [esi+0x890], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0073D06D movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x894u, c.xmm[0].u[0]);  // 0073D075 movss [esi+0x894], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0073D07D movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x898u, c.xmm[0].u[0]);  // 0073D085 movss [esi+0x898], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0073D08D movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x89Cu, c.xmm[0].u[0]);  // 0073D095 movss [esi+0x89C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0073D09D movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x8A0u, c.xmm[0].u[0]);  // 0073D0A5 movss [esi+0x8A0], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0073D0AD movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x8A4u, c.xmm[0].u[0]);  // 0073D0B5 movss [esi+0x8A4], xmm0
    LoadSS(c, 0, R32(0x922EACu));  // 0073D0BD movss xmm0, dword ptr [0x00922EAC]
    c.eax = c.esp + 0xBu;  // 0073D0C5 lea eax, [esp+0x0B]
    Push(c, c.eax);  // 0073D0C9 push eax
    c.edx = c.esp + 0xFu;  // 0073D0CA lea edx, [esp+0x0F]
    W32(c.esi + 0x8ACu, c.xmm[0].u[0]);  // 0073D0CE movss [esi+0x8AC], xmm0
    c.ecx = c.esi + 0x8B4u;  // 0073D0D6 lea ecx, [esi+0x8B4]
    Push(c, c.edx);  // 0073D0DC push edx
    W32(c.esp + 0x20u, c.edi);  // 0073D0DD mov [esp+0x20], edi
    W32(c.esi + 0x8B0u, c.edi);  // 0073D0E1 mov [esi+0x8B0], edi
    CallAt(c, 0x0045F8B0, 0x0073D0EC);  // 0073D0E7 call 0x0045F8B0
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0073D0EC mov al, byte ptr [0x00922ED0]
    c.ecx = c.esp + 0xBu;  // 0073D0F1 lea ecx, [esp+0x0B]
    Push(c, c.ecx);  // 0073D0F5 push ecx
    c.edx = c.esp + 0xFu;  // 0073D0F6 lea edx, [esp+0x0F]
    Push(c, c.edx);  // 0073D0FA push edx
    c.ecx = c.esi + 0x8E0u;  // 0073D0FB lea ecx, [esi+0x8E0]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0073D101 mov byte ptr [esp+0x20], 0x01
    W8(c.esi + 0x8DCu, uint8_t((c.eax & 0xFF)));  // 0073D106 mov byte ptr [esi+0x8DC], al
    CallAt(c, 0x0045FA30, 0x0073D111);  // 0073D10C call 0x0045FA30
    c.eax = R32(0x922EC0u);  // 0073D111 mov eax, [0x00922EC0]
    W32(c.esi + 0x90Cu, c.eax);  // 0073D116 mov [esi+0x90C], eax
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0073D11C mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x914u, uint8_t((c.ecx & 0xFF)));  // 0073D122 mov byte ptr [esi+0x914], cl
    W32(c.esi + 0x918u, c.edi);  // 0073D128 mov [esi+0x918], edi
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0073D12E mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x91Cu, uint8_t((c.edx & 0xFF)));  // 0073D134 mov byte ptr [esi+0x91C], dl
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0073D13A mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x91Du, uint8_t((c.eax & 0xFF)));  // 0073D13F mov byte ptr [esi+0x91D], al
    c.ecx = R32(0x922EC0u);  // 0073D145 mov ecx, [0x00922EC0]
    W32(c.esi + 0x920u, c.ecx);  // 0073D14B mov [esi+0x920], ecx
    c.edx = R32(0x922EC0u);  // 0073D151 mov edx, [0x00922EC0]
    W32(c.esi + 0x924u, c.edx);  // 0073D157 mov [esi+0x924], edx
    W32(c.esi + 0x928u, c.edi);  // 0073D15D mov [esi+0x928], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0073D163 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x92Cu, uint8_t((c.eax & 0xFF)));  // 0073D168 mov byte ptr [esi+0x92C], al
    c.ecx = R32(0x922EC0u);  // 0073D16E mov ecx, [0x00922EC0]
    W32(c.esi + 0x930u, c.ecx);  // 0073D174 mov [esi+0x930], ecx
    c.edx = R32(0x922EC0u);  // 0073D17A mov edx, [0x00922EC0]
    W32(c.esi + 0x934u, c.edx);  // 0073D180 mov [esi+0x934], edx
    W32(c.esi + 0x938u, c.edi);  // 0073D186 mov [esi+0x938], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0073D18C mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x93Cu, uint8_t((c.eax & 0xFF)));  // 0073D191 mov byte ptr [esi+0x93C], al
    W32(c.esi + 0x948u, c.edi);  // 0073D197 mov [esi+0x948], edi
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0073D19D mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x94Cu, uint8_t((c.ecx & 0xFF)));  // 0073D1A3 mov byte ptr [esi+0x94C], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0073D1A9 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x94Du, uint8_t((c.edx & 0xFF)));  // 0073D1AF mov byte ptr [esi+0x94D], dl
    W32(c.esi + 0x950u, c.edi);  // 0073D1B5 mov [esi+0x950], edi
    c.eax = R32(0x922EC0u);  // 0073D1BB mov eax, [0x00922EC0]
    W32(c.esi + 0x95Cu, c.eax);  // 0073D1C0 mov [esi+0x95C], eax
    W32(c.esi + 0x964u, c.edi);  // 0073D1C6 mov [esi+0x964], edi
    W32(c.esi + 0x968u, c.edi);  // 0073D1CC mov [esi+0x968], edi
    W32(c.esi + 0x96Cu, c.edi);  // 0073D1D2 mov [esi+0x96C], edi
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0073D1D8 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x970u, uint8_t((c.ecx & 0xFF)));  // 0073D1DE mov byte ptr [esi+0x970], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0073D1E4 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x971u, uint8_t((c.edx & 0xFF)));  // 0073D1EA mov byte ptr [esi+0x971], dl
    W32(c.esi + 0x974u, c.edi);  // 0073D1F0 mov [esi+0x974], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0073D1F6 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x980u, uint8_t((c.eax & 0xFF)));  // 0073D1FB mov byte ptr [esi+0x980], al
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0073D201 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x981u, uint8_t((c.ecx & 0xFF)));  // 0073D207 mov byte ptr [esi+0x981], cl
    W32(c.esi + 0x988u, c.edi);  // 0073D20D mov [esi+0x988], edi
    c.edx = R32(0x922EC0u);  // 0073D213 mov edx, [0x00922EC0]
    W32(c.esi + 0x994u, c.edx);  // 0073D219 mov [esi+0x994], edx
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0073D21F mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x99Cu, uint8_t((c.eax & 0xFF)));  // 0073D224 mov byte ptr [esi+0x99C], al
    W32(c.esi + 0x9A0u, c.edi);  // 0073D22A mov [esi+0x9A0], edi
    W32(c.esi + 0x9A4u, c.edi);  // 0073D230 mov [esi+0x9A4], edi
    W32(c.esi + 0x9A8u, c.edi);  // 0073D236 mov [esi+0x9A8], edi
    W32(c.esi + 0x9ACu, c.edi);  // 0073D23C mov [esi+0x9AC], edi
    LoadSS(c, 0, R32(0x922EACu));  // 0073D242 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x9B0u, c.xmm[0].u[0]);  // 0073D24A movss [esi+0x9B0], xmm0
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0073D252 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x9B4u, uint8_t((c.ecx & 0xFF)));  // 0073D258 mov byte ptr [esi+0x9B4], cl
    W32(c.esi + 0x9B8u, c.edi);  // 0073D25E mov [esi+0x9B8], edi
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0073D264 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x9BCu, uint8_t((c.edx & 0xFF)));  // 0073D26A mov byte ptr [esi+0x9BC], dl
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0073D270 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x9C4u, uint8_t((c.eax & 0xFF)));  // 0073D275 mov byte ptr [esi+0x9C4], al
    c.ecx = R32(0x922EC0u);  // 0073D27B mov ecx, [0x00922EC0]
    W32(c.esi + 0x9C8u, c.ecx);  // 0073D281 mov [esi+0x9C8], ecx
    W32(c.esi + 0x9CCu, c.edi);  // 0073D287 mov [esi+0x9CC], edi
    W32(c.esi + 0x9D4u, c.edi);  // 0073D28D mov [esi+0x9D4], edi
    LoadSS(c, 0, R32(0x922EB8u));  // 0073D293 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x9D8u, c.xmm[0].u[0]);  // 0073D29B movss [esi+0x9D8], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0073D2A3 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x9DCu, c.xmm[0].u[0]);  // 0073D2AB movss [esi+0x9DC], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0073D2B3 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x9E0u, c.xmm[0].u[0]);  // 0073D2BB movss [esi+0x9E0], xmm0
    W32(c.esi + 0x9ECu, c.edi);  // 0073D2C3 mov [esi+0x9EC], edi
    c.edx = R32(0x922EC0u);  // 0073D2C9 mov edx, [0x00922EC0]
    W32(c.esi + 0x9F4u, c.edx);  // 0073D2CF mov [esi+0x9F4], edx
    W32(c.esi + 0x9FCu, c.edi);  // 0073D2D5 mov [esi+0x9FC], edi
    LoadSS(c, 0, R32(0x922EB8u));  // 0073D2DB movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0xA04u, c.xmm[0].u[0]);  // 0073D2E3 movss [esi+0xA04], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0073D2EB movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0xA08u, c.xmm[0].u[0]);  // 0073D2F3 movss [esi+0xA08], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0073D2FB movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0xA0Cu, c.xmm[0].u[0]);  // 0073D303 movss [esi+0xA0C], xmm0
    c.eax = R32(0x922EC0u);  // 0073D30B mov eax, [0x00922EC0]
    W32(c.esi + 0xA14u, c.eax);  // 0073D310 mov [esi+0xA14], eax
    c.ecx = R32(0x922EC0u);  // 0073D316 mov ecx, [0x00922EC0]
    W32(c.esi + 0xA18u, c.ecx);  // 0073D31C mov [esi+0xA18], ecx
    c.edx = R32(0x922EC0u);  // 0073D322 mov edx, [0x00922EC0]
    W32(c.esi + 0xA1Cu, c.edx);  // 0073D328 mov [esi+0xA1C], edx
    c.eax = R32(0x922EC0u);  // 0073D32E mov eax, [0x00922EC0]
    W32(c.esi + 0xA20u, c.eax);  // 0073D333 mov [esi+0xA20], eax
    c.ecx = R32(0x922EC0u);  // 0073D339 mov ecx, [0x00922EC0]
    W32(c.esi + 0xA24u, c.ecx);  // 0073D33F mov [esi+0xA24], ecx
    c.edx = R32(0x922EC0u);  // 0073D345 mov edx, [0x00922EC0]
    W32(c.esi + 0xA28u, c.edx);  // 0073D34B mov [esi+0xA28], edx
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0073D351 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0xA30u, uint8_t((c.eax & 0xFF)));  // 0073D356 mov byte ptr [esi+0xA30], al
    c.ecx = R32(0x922EC0u);  // 0073D35C mov ecx, [0x00922EC0]
    W32(c.esi + 0xA34u, c.ecx);  // 0073D362 mov [esi+0xA34], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0073D368 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0xA38u, uint8_t((c.edx & 0xFF)));  // 0073D36E mov byte ptr [esi+0xA38], dl
    W32(c.esi + 0xA3Cu, c.edi);  // 0073D374 mov [esi+0xA3C], edi
    c.eax = R32(0x922EC0u);  // 0073D37A mov eax, [0x00922EC0]
    W32(c.esi + 0xA44u, c.eax);  // 0073D37F mov [esi+0xA44], eax
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0073D385 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0xA48u, uint8_t((c.ecx & 0xFF)));  // 0073D38B mov byte ptr [esi+0xA48], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0073D391 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0xA58u, uint8_t((c.edx & 0xFF)));  // 0073D397 mov byte ptr [esi+0xA58], dl
    c.eax = R32(0x922EC0u);  // 0073D39D mov eax, [0x00922EC0]
    W32(c.esi + 0xA5Cu, c.eax);  // 0073D3A2 mov [esi+0xA5C], eax
    W32(c.esi + 0xA60u, c.edi);  // 0073D3A8 mov [esi+0xA60], edi
    W32(c.esi + 0xA64u, c.edi);  // 0073D3AE mov [esi+0xA64], edi
    W32(c.esi + 0xA68u, c.edi);  // 0073D3B4 mov [esi+0xA68], edi
    W32(c.esi + 0xA6Cu, c.edi);  // 0073D3BA mov [esi+0xA6C], edi
    c.ecx = R32(0x922EC0u);  // 0073D3C0 mov ecx, [0x00922EC0]
    W32(c.esi + 0xA70u, c.ecx);  // 0073D3C6 mov [esi+0xA70], ecx
    W32(c.esi + 0xA74u, c.edi);  // 0073D3CC mov [esi+0xA74], edi
    W32(c.esi + 0xA78u, c.edi);  // 0073D3D2 mov [esi+0xA78], edi
    c.edx = R32(0x922EC0u);  // 0073D3D8 mov edx, [0x00922EC0]
    W32(c.esi + 0xA7Cu, c.edx);  // 0073D3DE mov [esi+0xA7C], edx
    W32(c.esi + 0xA80u, c.edi);  // 0073D3E4 mov [esi+0xA80], edi
    W32(c.esi + 0xA84u, c.edi);  // 0073D3EA mov [esi+0xA84], edi
    W32(c.esi + 0xA88u, c.edi);  // 0073D3F0 mov [esi+0xA88], edi
    W32(c.esi + 0xA8Cu, c.edi);  // 0073D3F6 mov [esi+0xA8C], edi
    W32(c.esi + 0xA90u, c.edi);  // 0073D3FC mov [esi+0xA90], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0073D402 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0xA94u, uint8_t((c.eax & 0xFF)));  // 0073D407 mov byte ptr [esi+0xA94], al
    c.ecx = R32(0x922EC0u);  // 0073D40D mov ecx, [0x00922EC0]
    W32(c.esi + 0xA98u, c.ecx);  // 0073D413 mov [esi+0xA98], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0073D419 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0xA9Cu, uint8_t((c.edx & 0xFF)));  // 0073D41F mov byte ptr [esi+0xA9C], dl
    c.eax = R32(0x922EC0u);  // 0073D425 mov eax, [0x00922EC0]
    W32(c.esi + 0xAA0u, c.eax);  // 0073D42A mov [esi+0xAA0], eax
    LoadSS(c, 0, R32(0x922EB8u));  // 0073D430 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0xAA4u, c.xmm[0].u[0]);  // 0073D438 movss [esi+0xAA4], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0073D440 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0xAA8u, c.xmm[0].u[0]);  // 0073D448 movss [esi+0xAA8], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0073D450 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0xAACu, c.xmm[0].u[0]);  // 0073D458 movss [esi+0xAAC], xmm0
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0073D460 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0xAB0u, uint8_t((c.ecx & 0xFF)));  // 0073D466 mov byte ptr [esi+0xAB0], cl
    c.edx = R32(0x922EC0u);  // 0073D46C mov edx, [0x00922EC0]
    c.ecx = R32(c.esp + 0x10u);  // 0073D472 mov ecx, [esp+0x10]
    W32(c.esi + 0xAB8u, c.edx);  // 0073D476 mov [esi+0xAB8], edx
    c.edi = Pop(c);  // 0073D47C pop edi
    c.eax = c.esi;  // 0073D47D mov eax, esi
    c.esi = Pop(c);  // 0073D47F pop esi
    W32(c.fs_base, c.ecx);  // 0073D480 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0073D487 add esp, 0x14
    return Ret(c);  // 0073D48A ret
}

// BroLvl_mons1_ResetLevelVector (0073D490): the words 0x921FF0, 0x921FF4 and 0x921FF8 set to the float at 0x922EB8
void BroLvl_mons1_ResetLevelVector(X86Context& c) {
    LoadSS(c, 0, R32(0x922EB8u));  // 0073D490 movss xmm0, dword ptr [0x00922EB8]
    W32(0x921FF0u, c.xmm[0].u[0]);  // 0073D498 movss [0x00921FF0], xmm0
    W32(0x921FF4u, c.xmm[0].u[0]);  // 0073D4A0 movss [0x00921FF4], xmm0
    W32(0x921FF8u, c.xmm[0].u[0]);  // 0073D4A8 movss [0x00921FF8], xmm0
    return Ret(c);  // 0073D4B0 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006D2D50) { decomp::BroLvl_mons1_ReleaseStringArg10(ctx); }
DECOMP_FUNC(006D2D60) { decomp::BroLvl_mons1_ReleaseStringArg2C(ctx); }
DECOMP_FUNC(006D2DC0) { decomp::BroLvl_mons1_ReleaseStringArg20(ctx); }
DECOMP_FUNC(006D3600) { decomp::BroLvl_mons1_PlayKfzTree1Impact(ctx); }
DECOMP_FUNC(006D3680) { decomp::BroLvl_mons1_PlayKfz222FenceImpact(ctx); }
DECOMP_FUNC(006D3700) { decomp::BroLvl_mons1_PlayKfzTree2Impact(ctx); }
DECOMP_FUNC(006D37E0) { decomp::BroLvl_mons1_PlayKfzTree3Impact(ctx); }
DECOMP_FUNC(006D4270) { decomp::BroLvl_mons1_ClearJeep1FakeFlag400(ctx); }
DECOMP_FUNC(006D5600) { decomp::BroLvl_mons1_MoveBarnDoorLeft(ctx); }
DECOMP_FUNC(006D6840) { decomp::BroLvl_mons1_CheckpointRailWeapons(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// LevelScript_mons1_AnimHandles_mons1_worldanims (006D7A10): no calls: works on its arguments and the words they point to
static void LevelScript_mons1_AnimHandles_mons1_worldanims(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (c.ecx > 0x14E9BCDBu) goto loc_006D7ABF;  // 006D7A16 jnbe 0x006D7ABF
    if (c.ecx == 0x14E9BCDBu) goto loc_006D7AA4;  // 006D7A1C jz 0x006D7AA4
    c.ecx = c.ecx + 0xEB16432Cu;  // 006D7A22 add ecx, 0xEB16432C
    if (c.ecx > 0x6u) goto loc_006D7B2D;  // 006D7A2B jnbe 0x006D7B2D
    switch (R32(c.ecx * 4 + 0x6D7B4Cu)) {  // 006D7A31 jmp [ecx*4+0x6D7B4C]
    case 0x6D7A89u: goto loc_006D7A89;
    case 0x6D7B2Du: goto loc_006D7B2D;
    case 0x6D7A38u: goto loc_006D7A38;
    case 0x6D7A53u: goto loc_006D7A53;
    case 0x6D7A6Eu: goto loc_006D7A6E;
    default: return Jump(c, R32(c.ecx * 4 + 0x6D7B4Cu));
    }
loc_006D7A38:
    if (c.eax != 0) {  // 006D7A3A jz 0x006D7A4A
        c.ecx = R32(0x8CB744u);  // 006D7A3C mov ecx, [0x008CB744]
        W32(c.eax, c.ecx);  // 006D7A42 mov [eax], ecx
        c.eax = R32(0x8CB744u);  // 006D7A44 mov eax, [0x008CB744]
        return Ret(c);  // 006D7A49 ret
    }
    W32(0x8CB744u, c.edx);  // 006D7A4A mov [0x008CB744], edx
    c.eax = c.edx;  // 006D7A50 mov eax, edx
    return Ret(c);  // 006D7A52 ret
loc_006D7A53:
    if (c.eax != 0) {  // 006D7A55 jz 0x006D7A65
        c.edx = R32(0x8CB750u);  // 006D7A57 mov edx, [0x008CB750]
        W32(c.eax, c.edx);  // 006D7A5D mov [eax], edx
        c.eax = R32(0x8CB750u);  // 006D7A5F mov eax, [0x008CB750]
        return Ret(c);  // 006D7A64 ret
    }
    W32(0x8CB750u, c.edx);  // 006D7A65 mov [0x008CB750], edx
    c.eax = c.edx;  // 006D7A6B mov eax, edx
    return Ret(c);  // 006D7A6D ret
loc_006D7A6E:
    if (c.eax != 0) {  // 006D7A70 jz 0x006D7A80
        c.ecx = R32(0x8CB75Cu);  // 006D7A72 mov ecx, [0x008CB75C]
        W32(c.eax, c.ecx);  // 006D7A78 mov [eax], ecx
        c.eax = R32(0x8CB75Cu);  // 006D7A7A mov eax, [0x008CB75C]
        return Ret(c);  // 006D7A7F ret
    }
    W32(0x8CB75Cu, c.edx);  // 006D7A80 mov [0x008CB75C], edx
    c.eax = c.edx;  // 006D7A86 mov eax, edx
    return Ret(c);  // 006D7A88 ret
loc_006D7A89:
    if (c.eax != 0) {  // 006D7A8B jz 0x006D7A9B
        c.edx = R32(0x8CB774u);  // 006D7A8D mov edx, [0x008CB774]
        W32(c.eax, c.edx);  // 006D7A93 mov [eax], edx
        c.eax = R32(0x8CB774u);  // 006D7A95 mov eax, [0x008CB774]
        return Ret(c);  // 006D7A9A ret
    }
    W32(0x8CB774u, c.edx);  // 006D7A9B mov [0x008CB774], edx
    c.eax = c.edx;  // 006D7AA1 mov eax, edx
    return Ret(c);  // 006D7AA3 ret
loc_006D7AA4:
    if (c.eax != 0) {  // 006D7AA6 jz 0x006D7AB6
        c.ecx = R32(0x8CB768u);  // 006D7AA8 mov ecx, [0x008CB768]
        W32(c.eax, c.ecx);  // 006D7AAE mov [eax], ecx
        c.eax = R32(0x8CB768u);  // 006D7AB0 mov eax, [0x008CB768]
        return Ret(c);  // 006D7AB5 ret
    }
    W32(0x8CB768u, c.edx);  // 006D7AB6 mov [0x008CB768], edx
    c.eax = c.edx;  // 006D7ABC mov eax, edx
    return Ret(c);  // 006D7ABE ret
loc_006D7ABF:
    if (c.ecx <= 0x14E9BCDFu) {  // 006D7AC5 jnbe 0x006D7B25
        if (c.ecx != 0x14E9BCDFu) {  // 006D7AC7 jz 0x006D7B0A
            ua = c.ecx; ub = 0x14E9BCDDu;
            c.ecx = c.ecx - 0x14E9BCDDu;  // 006D7AC9 sub ecx, 0x14E9BCDD
            if (ua != ub) {  // 006D7ACF jz 0x006D7AEF
                c.ecx = c.ecx - 1u;  // 006D7AD1 dec ecx
                if (c.ecx != 0) goto loc_006D7B2D;  // 006D7AD2 jnz 0x006D7B2D
                if (c.eax != 0) {  // 006D7AD6 jz 0x006D7AE6
                    c.edx = R32(0x8CB72Cu);  // 006D7AD8 mov edx, [0x008CB72C]
                    W32(c.eax, c.edx);  // 006D7ADE mov [eax], edx
                    c.eax = R32(0x8CB72Cu);  // 006D7AE0 mov eax, [0x008CB72C]
                    return Ret(c);  // 006D7AE5 ret
                }
                W32(0x8CB72Cu, c.edx);  // 006D7AE6 mov [0x008CB72C], edx
                c.eax = c.edx;  // 006D7AEC mov eax, edx
                return Ret(c);  // 006D7AEE ret
            }
            if (c.eax != 0) {  // 006D7AF1 jz 0x006D7B01
                c.ecx = R32(0x8CB720u);  // 006D7AF3 mov ecx, [0x008CB720]
                W32(c.eax, c.ecx);  // 006D7AF9 mov [eax], ecx
                c.eax = R32(0x8CB720u);  // 006D7AFB mov eax, [0x008CB720]
                return Ret(c);  // 006D7B00 ret
            }
            W32(0x8CB720u, c.edx);  // 006D7B01 mov [0x008CB720], edx
            c.eax = c.edx;  // 006D7B07 mov eax, edx
            return Ret(c);  // 006D7B09 ret
        }
        if (c.eax != 0) {  // 006D7B0C jz 0x006D7B1C
            c.edx = R32(0x8CB738u);  // 006D7B0E mov edx, [0x008CB738]
            W32(c.eax, c.edx);  // 006D7B14 mov [eax], edx
            c.eax = R32(0x8CB738u);  // 006D7B16 mov eax, [0x008CB738]
            return Ret(c);  // 006D7B1B ret
        }
        W32(0x8CB738u, c.edx);  // 006D7B1C mov [0x008CB738], edx
        c.eax = c.edx;  // 006D7B22 mov eax, edx
        return Ret(c);  // 006D7B24 ret
    }
    if (c.ecx == 0x48520893u) goto loc_006D7B30;  // 006D7B2B jz 0x006D7B30
loc_006D7B2D:
    c.eax = 0u;  // 006D7B2D xor eax, eax
    return Ret(c);  // 006D7B2F ret
loc_006D7B30:
    if (c.eax != 0) {  // 006D7B32 jz 0x006D7B42
        c.ecx = R32(0x8CB714u);  // 006D7B34 mov ecx, [0x008CB714]
        W32(c.eax, c.ecx);  // 006D7B3A mov [eax], ecx
        c.eax = R32(0x8CB714u);  // 006D7B3C mov eax, [0x008CB714]
        return Ret(c);  // 006D7B41 ret
    }
    W32(0x8CB714u, c.edx);  // 006D7B42 mov [0x008CB714], edx
    c.eax = c.edx;  // 006D7B48 mov eax, edx
    return Ret(c);  // 006D7B4A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(006D7A10) { decomp::exact::LevelScript_mons1_AnimHandles_mons1_worldanims(ctx); }
namespace decomp::exact {
// LevelScript_mons1_AnimHandles_mons1_jeep_gunner_dummies (006D7D60): no calls: works on its arguments and the words they point to
static void LevelScript_mons1_AnimHandles_mons1_jeep_gunner_dummies(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (c.ecx <= 0x7430EBF8u) {  // 006D7D66 jnbe 0x006D7F4E
        if (c.ecx != 0x7430EBF8u) {  // 006D7D6C jz 0x006D7F33
            if (c.ecx <= 0x3E302F1Cu) {  // 006D7D78 jnbe 0x006D7E7F
                if (c.ecx != 0x3E302F1Cu) {  // 006D7D7E jz 0x006D7E64
                    if (c.ecx <= 0x200B231Cu) {  // 006D7D8A jnbe 0x006D7E1A
                        if (c.ecx != 0x200B231Cu) {  // 006D7D90 jz 0x006D7DFF
                            if (c.ecx != 0x2618256u) {  // 006D7D98 jz 0x006D7DE4
                                if (c.ecx != 0x163A17E1u) {  // 006D7DA0 jz 0x006D7DC9
                                    if (c.ecx != 0x200B2302u) goto loc_006D80AF;  // 006D7DA8 jnz 0x006D80AF
                                    if (c.eax != 0) {  // 006D7DB0 jz 0x006D7DC0
                                        c.ecx = R32(0x8CB918u);  // 006D7DB2 mov ecx, [0x008CB918]
                                        W32(c.eax, c.ecx);  // 006D7DB8 mov [eax], ecx
                                        c.eax = R32(0x8CB918u);  // 006D7DBA mov eax, [0x008CB918]
                                        return Ret(c);  // 006D7DBF ret
                                    }
                                    W32(0x8CB918u, c.edx);  // 006D7DC0 mov [0x008CB918], edx
                                    c.eax = c.edx;  // 006D7DC6 mov eax, edx
                                    return Ret(c);  // 006D7DC8 ret
                                }
                                if (c.eax != 0) {  // 006D7DCB jz 0x006D7DDB
                                    c.edx = R32(0x8CB8D0u);  // 006D7DCD mov edx, [0x008CB8D0]
                                    W32(c.eax, c.edx);  // 006D7DD3 mov [eax], edx
                                    c.eax = R32(0x8CB8D0u);  // 006D7DD5 mov eax, [0x008CB8D0]
                                    return Ret(c);  // 006D7DDA ret
                                }
                                W32(0x8CB8D0u, c.edx);  // 006D7DDB mov [0x008CB8D0], edx
                                c.eax = c.edx;  // 006D7DE1 mov eax, edx
                                return Ret(c);  // 006D7DE3 ret
                            }
                            if (c.eax != 0) {  // 006D7DE6 jz 0x006D7DF6
                                c.ecx = R32(0x8CB888u);  // 006D7DE8 mov ecx, [0x008CB888]
                                W32(c.eax, c.ecx);  // 006D7DEE mov [eax], ecx
                                c.eax = R32(0x8CB888u);  // 006D7DF0 mov eax, [0x008CB888]
                                return Ret(c);  // 006D7DF5 ret
                            }
                            W32(0x8CB888u, c.edx);  // 006D7DF6 mov [0x008CB888], edx
                            c.eax = c.edx;  // 006D7DFC mov eax, edx
                            return Ret(c);  // 006D7DFE ret
                        }
                        if (c.eax != 0) {  // 006D7E01 jz 0x006D7E11
                            c.edx = R32(0x8CB924u);  // 006D7E03 mov edx, [0x008CB924]
                            W32(c.eax, c.edx);  // 006D7E09 mov [eax], edx
                            c.eax = R32(0x8CB924u);  // 006D7E0B mov eax, [0x008CB924]
                            return Ret(c);  // 006D7E10 ret
                        }
                        W32(0x8CB924u, c.edx);  // 006D7E11 mov [0x008CB924], edx
                        c.eax = c.edx;  // 006D7E17 mov eax, edx
                        return Ret(c);  // 006D7E19 ret
                    }
                    if (c.ecx != 0x20636EAFu) {  // 006D7E20 jz 0x006D7E49
                        if (c.ecx != 0x2A3A17E1u) goto loc_006D80AF;  // 006D7E28 jnz 0x006D80AF
                        if (c.eax != 0) {  // 006D7E30 jz 0x006D7E40
                            c.ecx = R32(0x8CB900u);  // 006D7E32 mov ecx, [0x008CB900]
                            W32(c.eax, c.ecx);  // 006D7E38 mov [eax], ecx
                            c.eax = R32(0x8CB900u);  // 006D7E3A mov eax, [0x008CB900]
                            return Ret(c);  // 006D7E3F ret
                        }
                        W32(0x8CB900u, c.edx);  // 006D7E40 mov [0x008CB900], edx
                        c.eax = c.edx;  // 006D7E46 mov eax, edx
                        return Ret(c);  // 006D7E48 ret
                    }
                    if (c.eax != 0) {  // 006D7E4B jz 0x006D7E5B
                        c.edx = R32(0x8CB90Cu);  // 006D7E4D mov edx, [0x008CB90C]
                        W32(c.eax, c.edx);  // 006D7E53 mov [eax], edx
                        c.eax = R32(0x8CB90Cu);  // 006D7E55 mov eax, [0x008CB90C]
                        return Ret(c);  // 006D7E5A ret
                    }
                    W32(0x8CB90Cu, c.edx);  // 006D7E5B mov [0x008CB90C], edx
                    c.eax = c.edx;  // 006D7E61 mov eax, edx
                    return Ret(c);  // 006D7E63 ret
                }
                if (c.eax != 0) {  // 006D7E66 jz 0x006D7E76
                    c.ecx = R32(0x8CB8B8u);  // 006D7E68 mov ecx, [0x008CB8B8]
                    W32(c.eax, c.ecx);  // 006D7E6E mov [eax], ecx
                    c.eax = R32(0x8CB8B8u);  // 006D7E70 mov eax, [0x008CB8B8]
                    return Ret(c);  // 006D7E75 ret
                }
                W32(0x8CB8B8u, c.edx);  // 006D7E76 mov [0x008CB8B8], edx
                c.eax = c.edx;  // 006D7E7C mov eax, edx
                return Ret(c);  // 006D7E7E ret
            }
            if (c.ecx <= 0x66022405u) {  // 006D7E85 jnbe 0x006D7EEE
                if (c.ecx != 0x66022405u) {  // 006D7E87 jz 0x006D7ED3
                    if (c.ecx != 0x3E30571Cu) {  // 006D7E8F jz 0x006D7EB8
                        if (c.ecx != 0x4C3051D4u) goto loc_006D80AF;  // 006D7E97 jnz 0x006D80AF
                        if (c.eax != 0) {  // 006D7E9F jz 0x006D7EAF
                            c.edx = R32(0x8CB894u);  // 006D7EA1 mov edx, [0x008CB894]
                            W32(c.eax, c.edx);  // 006D7EA7 mov [eax], edx
                            c.eax = R32(0x8CB894u);  // 006D7EA9 mov eax, [0x008CB894]
                            return Ret(c);  // 006D7EAE ret
                        }
                        W32(0x8CB894u, c.edx);  // 006D7EAF mov [0x008CB894], edx
                        c.eax = c.edx;  // 006D7EB5 mov eax, edx
                        return Ret(c);  // 006D7EB7 ret
                    }
                    if (c.eax != 0) {  // 006D7EBA jz 0x006D7ECA
                        c.ecx = R32(0x8CB8E8u);  // 006D7EBC mov ecx, [0x008CB8E8]
                        W32(c.eax, c.ecx);  // 006D7EC2 mov [eax], ecx
                        c.eax = R32(0x8CB8E8u);  // 006D7EC4 mov eax, [0x008CB8E8]
                        return Ret(c);  // 006D7EC9 ret
                    }
                    W32(0x8CB8E8u, c.edx);  // 006D7ECA mov [0x008CB8E8], edx
                    c.eax = c.edx;  // 006D7ED0 mov eax, edx
                    return Ret(c);  // 006D7ED2 ret
                }
                if (c.eax != 0) {  // 006D7ED5 jz 0x006D7EE5
                    c.edx = R32(0x8CB828u);  // 006D7ED7 mov edx, [0x008CB828]
                    W32(c.eax, c.edx);  // 006D7EDD mov [eax], edx
                    c.eax = R32(0x8CB828u);  // 006D7EDF mov eax, [0x008CB828]
                    return Ret(c);  // 006D7EE4 ret
                }
                W32(0x8CB828u, c.edx);  // 006D7EE5 mov [0x008CB828], edx
                c.eax = c.edx;  // 006D7EEB mov eax, edx
                return Ret(c);  // 006D7EED ret
            }
            ua = c.ecx; ub = 0x66022406u;
            c.ecx = c.ecx - 0x66022406u;  // 006D7EEE sub ecx, 0x66022406
            if (ua != ub) {  // 006D7EF4 jz 0x006D7F18
                c.ecx = c.ecx - 1u;  // 006D7EF6 dec ecx
                if (c.ecx != 0) goto loc_006D80AF;  // 006D7EF7 jnz 0x006D80AF
                if (c.eax != 0) {  // 006D7EFF jz 0x006D7F0F
                    c.ecx = R32(0x8CB840u);  // 006D7F01 mov ecx, [0x008CB840]
                    W32(c.eax, c.ecx);  // 006D7F07 mov [eax], ecx
                    c.eax = R32(0x8CB840u);  // 006D7F09 mov eax, [0x008CB840]
                    return Ret(c);  // 006D7F0E ret
                }
                W32(0x8CB840u, c.edx);  // 006D7F0F mov [0x008CB840], edx
                c.eax = c.edx;  // 006D7F15 mov eax, edx
                return Ret(c);  // 006D7F17 ret
            }
            if (c.eax != 0) {  // 006D7F1A jz 0x006D7F2A
                c.edx = R32(0x8CB834u);  // 006D7F1C mov edx, [0x008CB834]
                W32(c.eax, c.edx);  // 006D7F22 mov [eax], edx
                c.eax = R32(0x8CB834u);  // 006D7F24 mov eax, [0x008CB834]
                return Ret(c);  // 006D7F29 ret
            }
            W32(0x8CB834u, c.edx);  // 006D7F2A mov [0x008CB834], edx
            c.eax = c.edx;  // 006D7F30 mov eax, edx
            return Ret(c);  // 006D7F32 ret
        }
        if (c.eax != 0) {  // 006D7F35 jz 0x006D7F45
            c.ecx = R32(0x8CB870u);  // 006D7F37 mov ecx, [0x008CB870]
            W32(c.eax, c.ecx);  // 006D7F3D mov [eax], ecx
            c.eax = R32(0x8CB870u);  // 006D7F3F mov eax, [0x008CB870]
            return Ret(c);  // 006D7F44 ret
        }
        W32(0x8CB870u, c.edx);  // 006D7F45 mov [0x008CB870], edx
        c.eax = c.edx;  // 006D7F4B mov eax, edx
        return Ret(c);  // 006D7F4D ret
    }
    if (c.ecx <= 0xC09F09C9u) {  // 006D7F54 jnbe 0x006D8034
        if (c.ecx != 0xC09F09C9u) {  // 006D7F5A jz 0x006D8019
            if (c.ecx <= 0x948F8C16u) {  // 006D7F66 jnbe 0x006D7FCF
                if (c.ecx != 0x948F8C16u) {  // 006D7F68 jz 0x006D7FB4
                    if (c.ecx != 0x91F180B9u) {  // 006D7F70 jz 0x006D7F99
                        if (c.ecx != 0x948F8C08u) goto loc_006D80AF;  // 006D7F78 jnz 0x006D80AF
                        if (c.eax != 0) {  // 006D7F80 jz 0x006D7F90
                            c.edx = R32(0x8CB8ACu);  // 006D7F82 mov edx, [0x008CB8AC]
                            W32(c.eax, c.edx);  // 006D7F88 mov [eax], edx
                            c.eax = R32(0x8CB8ACu);  // 006D7F8A mov eax, [0x008CB8AC]
                            return Ret(c);  // 006D7F8F ret
                        }
                        W32(0x8CB8ACu, c.edx);  // 006D7F90 mov [0x008CB8AC], edx
                        c.eax = c.edx;  // 006D7F96 mov eax, edx
                        return Ret(c);  // 006D7F98 ret
                    }
                    if (c.eax != 0) {  // 006D7F9B jz 0x006D7FAB
                        c.ecx = R32(0x8CB84Cu);  // 006D7F9D mov ecx, [0x008CB84C]
                        W32(c.eax, c.ecx);  // 006D7FA3 mov [eax], ecx
                        c.eax = R32(0x8CB84Cu);  // 006D7FA5 mov eax, [0x008CB84C]
                        return Ret(c);  // 006D7FAA ret
                    }
                    W32(0x8CB84Cu, c.edx);  // 006D7FAB mov [0x008CB84C], edx
                    c.eax = c.edx;  // 006D7FB1 mov eax, edx
                    return Ret(c);  // 006D7FB3 ret
                }
                if (c.eax != 0) {  // 006D7FB6 jz 0x006D7FC6
                    c.edx = R32(0x8CB8DCu);  // 006D7FB8 mov edx, [0x008CB8DC]
                    W32(c.eax, c.edx);  // 006D7FBE mov [eax], edx
                    c.eax = R32(0x8CB8DCu);  // 006D7FC0 mov eax, [0x008CB8DC]
                    return Ret(c);  // 006D7FC5 ret
                }
                W32(0x8CB8DCu, c.edx);  // 006D7FC6 mov [0x008CB8DC], edx
                c.eax = c.edx;  // 006D7FCC mov eax, edx
                return Ret(c);  // 006D7FCE ret
            }
            if (c.ecx != 0xA93D9EF3u) {  // 006D7FD5 jz 0x006D7FFE
                if (c.ecx != 0xC05D7A2Cu) goto loc_006D80AF;  // 006D7FDD jnz 0x006D80AF
                if (c.eax != 0) {  // 006D7FE5 jz 0x006D7FF5
                    c.ecx = R32(0x8CB864u);  // 006D7FE7 mov ecx, [0x008CB864]
                    W32(c.eax, c.ecx);  // 006D7FED mov [eax], ecx
                    c.eax = R32(0x8CB864u);  // 006D7FEF mov eax, [0x008CB864]
                    return Ret(c);  // 006D7FF4 ret
                }
                W32(0x8CB864u, c.edx);  // 006D7FF5 mov [0x008CB864], edx
                c.eax = c.edx;  // 006D7FFB mov eax, edx
                return Ret(c);  // 006D7FFD ret
            }
            if (c.eax != 0) {  // 006D8000 jz 0x006D8010
                c.edx = R32(0x8CB930u);  // 006D8002 mov edx, [0x008CB930]
                W32(c.eax, c.edx);  // 006D8008 mov [eax], edx
                c.eax = R32(0x8CB930u);  // 006D800A mov eax, [0x008CB930]
                return Ret(c);  // 006D800F ret
            }
            W32(0x8CB930u, c.edx);  // 006D8010 mov [0x008CB930], edx
            c.eax = c.edx;  // 006D8016 mov eax, edx
            return Ret(c);  // 006D8018 ret
        }
        if (c.eax != 0) {  // 006D801B jz 0x006D802B
            c.ecx = R32(0x8CB8A0u);  // 006D801D mov ecx, [0x008CB8A0]
            W32(c.eax, c.ecx);  // 006D8023 mov [eax], ecx
            c.eax = R32(0x8CB8A0u);  // 006D8025 mov eax, [0x008CB8A0]
            return Ret(c);  // 006D802A ret
        }
        W32(0x8CB8A0u, c.edx);  // 006D802B mov [0x008CB8A0], edx
        c.eax = c.edx;  // 006D8031 mov eax, edx
        return Ret(c);  // 006D8033 ret
    }
    if (c.ecx <= 0xC605F893u) {  // 006D803A jnbe 0x006D809F
        if (c.ecx != 0xC605F893u) {  // 006D803C jz 0x006D8084
            if (c.ecx != 0xC6009863u) {  // 006D8044 jz 0x006D8069
                if (c.ecx != 0xC602EB09u) goto loc_006D80AF;  // 006D804C jnz 0x006D80AF
                if (c.eax != 0) {  // 006D8050 jz 0x006D8060
                    c.edx = R32(0x8CB858u);  // 006D8052 mov edx, [0x008CB858]
                    W32(c.eax, c.edx);  // 006D8058 mov [eax], edx
                    c.eax = R32(0x8CB858u);  // 006D805A mov eax, [0x008CB858]
                    return Ret(c);  // 006D805F ret
                }
                W32(0x8CB858u, c.edx);  // 006D8060 mov [0x008CB858], edx
                c.eax = c.edx;  // 006D8066 mov eax, edx
                return Ret(c);  // 006D8068 ret
            }
            if (c.eax != 0) {  // 006D806B jz 0x006D807B
                c.ecx = R32(0x8CB87Cu);  // 006D806D mov ecx, [0x008CB87C]
                W32(c.eax, c.ecx);  // 006D8073 mov [eax], ecx
                c.eax = R32(0x8CB87Cu);  // 006D8075 mov eax, [0x008CB87C]
                return Ret(c);  // 006D807A ret
            }
            W32(0x8CB87Cu, c.edx);  // 006D807B mov [0x008CB87C], edx
            c.eax = c.edx;  // 006D8081 mov eax, edx
            return Ret(c);  // 006D8083 ret
        }
        if (c.eax != 0) {  // 006D8086 jz 0x006D8096
            c.edx = R32(0x8CB8C4u);  // 006D8088 mov edx, [0x008CB8C4]
            W32(c.eax, c.edx);  // 006D808E mov [eax], edx
            c.eax = R32(0x8CB8C4u);  // 006D8090 mov eax, [0x008CB8C4]
            return Ret(c);  // 006D8095 ret
        }
        W32(0x8CB8C4u, c.edx);  // 006D8096 mov [0x008CB8C4], edx
        c.eax = c.edx;  // 006D809C mov eax, edx
        return Ret(c);  // 006D809E ret
    }
    if (c.ecx == 0xC60AF893u) goto loc_006D80CD;  // 006D80A5 jz 0x006D80CD
    if (c.ecx == 0xDF3DBDCBu) goto loc_006D80B2;  // 006D80AD jz 0x006D80B2
loc_006D80AF:
    c.eax = 0u;  // 006D80AF xor eax, eax
    return Ret(c);  // 006D80B1 ret
loc_006D80B2:
    if (c.eax != 0) {  // 006D80B4 jz 0x006D80C4
        c.ecx = R32(0x8CB81Cu);  // 006D80B6 mov ecx, [0x008CB81C]
        W32(c.eax, c.ecx);  // 006D80BC mov [eax], ecx
        c.eax = R32(0x8CB81Cu);  // 006D80BE mov eax, [0x008CB81C]
        return Ret(c);  // 006D80C3 ret
    }
    W32(0x8CB81Cu, c.edx);  // 006D80C4 mov [0x008CB81C], edx
    c.eax = c.edx;  // 006D80CA mov eax, edx
    return Ret(c);  // 006D80CC ret
loc_006D80CD:
    if (c.eax != 0) {  // 006D80CF jz 0x006D80DF
        c.edx = R32(0x8CB8F4u);  // 006D80D1 mov edx, [0x008CB8F4]
        W32(c.eax, c.edx);  // 006D80D7 mov [eax], edx
        c.eax = R32(0x8CB8F4u);  // 006D80D9 mov eax, [0x008CB8F4]
        return Ret(c);  // 006D80DE ret
    }
    W32(0x8CB8F4u, c.edx);  // 006D80DF mov [0x008CB8F4], edx
    c.eax = c.edx;  // 006D80E5 mov eax, edx
    return Ret(c);  // 006D80E7 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(006D7D60) { decomp::exact::LevelScript_mons1_AnimHandles_mons1_jeep_gunner_dummies(ctx); }
DECOMP_FUNC(006D9CD0) { decomp::LevelScript_mons1_AnimHandle_GetSet(ctx); }
DECOMP_FUNC(006D9EA0) { decomp::LevelScript_mons1_AnimHandle_Lookup(ctx); }
DECOMP_FUNC(006DA050) { decomp::BroLvl_mons1_IsLevelAnimTreeName(ctx); }
DECOMP_FUNC(006DA500) { decomp::BroLvl_mons1_DeleteAndRenameJeep3(ctx); }
DECOMP_FUNC(006DACE0) { decomp::BroLvl_mons1_MoveToArgs(ctx); }
DECOMP_FUNC(006DAD00) { decomp::BroLvl_mons1_AnglesTowards(ctx); }
DECOMP_FUNC(006DAE00) { decomp::BroLvl_mons1_TraceSurfaceType(ctx); }
DECOMP_FUNC(006DB360) { decomp::BroLvl_mons1_RandomIntInRanges(ctx); }
DECOMP_FUNC(006DD740) { decomp::BroLvl_mons1_GetMillDoors(ctx); }
DECOMP_FUNC(006DE1C0) { decomp::BroLvl_mons1_GetAnglesAndOrigin(ctx); }
DECOMP_FUNC(006DEC20) { decomp::BroLvl_mons1_NotifyNewRotateThink(ctx); }
DECOMP_FUNC(006DF060) { decomp::BroLvl_mons1_SwapSquadLodModels_2(ctx); }
DECOMP_FUNC(006DF3A0) { decomp::BroLvl_mons1_GetPlayerMaxHealthCvar(ctx); }
DECOMP_FUNC(006DF620) { decomp::BroLvl_mons1_SetSentientInt34(ctx); }
DECOMP_FUNC(006E1360) { decomp::BroLvl_mons1_SwapSquadLodModels(ctx); }
DECOMP_FUNC(006E16A0) { decomp::BroLvl_mons1_LocationalTraceSurface(ctx); }
DECOMP_FUNC(006E2850) { decomp::BroLvl_mons1_DeathEndOrigin(ctx); }
DECOMP_FUNC(006E2BF0) { decomp::BroLvl_mons1_DeathEndAliveCheck(ctx); }
DECOMP_FUNC(006E3C40) { decomp::BroLvl_mons1_SwapSquadLodModels_3(ctx); }
DECOMP_FUNC(006E4030) { decomp::BroLvl_mons1_MuzzleFlashUntilDeath(ctx); }
DECOMP_FUNC(006E4290) { decomp::BroLvl_mons1_DeathEndKeyTable(ctx); }
DECOMP_FUNC(006E4400) { decomp::BroLvl_mons1_GuyFireFromStance(ctx); }
DECOMP_FUNC(006E5170) { decomp::BroLvl_mons1_KeyTableFlagCheck(ctx); }
DECOMP_FUNC(006E58B0) { decomp::BroLvl_mons1_AnglesToSpine1(ctx); }
DECOMP_FUNC(006E5A20) { decomp::BroLvl_mons1_OriginAnglesToSpine1(ctx); }
DECOMP_FUNC(006E5A70) { decomp::BroLvl_mons1_IsAliveSentient(ctx); }
DECOMP_FUNC(006E6320) { decomp::BroLvl_mons1_JeepArrayKeys(ctx); }
DECOMP_FUNC(006E6710) { decomp::BroLvl_mons1_OriginVecArray(ctx); }
DECOMP_FUNC(006E7140) { decomp::BroLvl_mons1_FreeAndReleaseTail(ctx); }
DECOMP_FUNC(006E7280) { decomp::BroLvl_mons1_Event3RailTreeburstEnts(ctx); }
DECOMP_FUNC(006E73B0) { decomp::BroLvl_mons1_ArrayThreads(ctx); }
DECOMP_FUNC(006E7580) { decomp::BroLvl_mons1_EntArrayLoop(ctx); }
DECOMP_FUNC(006E77C0) { decomp::BroLvl_mons1_Waterwheel(ctx); }
DECOMP_FUNC(006E78A0) { decomp::BroLvl_mons1_RollThread(ctx); }
DECOMP_FUNC(006E7960) { decomp::BroLvl_mons1_YawThread(ctx); }
DECOMP_FUNC(006E7A20) { decomp::BroLvl_mons1_HereComesThread(ctx); }
DECOMP_FUNC(006E8330) { decomp::BroLvl_mons1_Event5MortarRunTreeburst(ctx); }
DECOMP_FUNC(006E8EA0) { decomp::BroLvl_mons1_Event6MillHoles(ctx); }
DECOMP_FUNC(006E9140) { decomp::BroLvl_mons1_SnyderTargetnameLoop(ctx); }
DECOMP_FUNC(006EB0D0) { decomp::BroLvl_mons1_CopyEntArrayLoop(ctx); }
DECOMP_FUNC(006EB2C0) { decomp::BroLvl_mons1_SetGoalNodeLoop(ctx); }
DECOMP_FUNC(006EB4F0) { decomp::BroLvl_mons1_AlliesAliveLoop(ctx); }
DECOMP_FUNC(006EB56D) { decomp::BroLvl_mons1_AlliesAliveLoopTail(ctx); }
DECOMP_FUNC(006ECE00) { decomp::BroLvl_mons1_Event6BridgePieces(ctx); }
DECOMP_FUNC(006ED4F0) { decomp::BroLvl_mons1_ThrowAIs_FromSpot(ctx); }
DECOMP_FUNC(006ED830) { decomp::BroLvl_mons1_ThrowAIsFromOrigin(ctx); }
DECOMP_FUNC(006EE120) { decomp::BroLvl_mons1_AliveLoopA(ctx); }
DECOMP_FUNC(006EE15D) { decomp::BroLvl_mons1_AliveLoopATail(ctx); }
DECOMP_FUNC(006F0000) { decomp::BroLvl_mons1_FreeAndLeaveTail(ctx); }
DECOMP_FUNC(006F3330) { decomp::BroLvl_mons1_InitDebugCvars(ctx); }
DECOMP_FUNC(006F5910) { decomp::BroLvl_mons1_DelaneySpot(ctx); }
DECOMP_FUNC(006F60D0) { decomp::BroLvl_mons1_Start_JeepCrashFlash(ctx); }
DECOMP_FUNC(006F76D0) { decomp::BroLvl_mons1_PlayEventSounds(ctx); }
DECOMP_FUNC(006F7FD9) { decomp::BroLvl_mons1_KeyArrayThreadsTail(ctx); }
DECOMP_FUNC(006F9200) { decomp::BroLvl_mons1_RemoveAndStartThread(ctx); }
DECOMP_FUNC(006FA660) { decomp::Bro_mons1_flakgun__GuyPain(ctx); }
DECOMP_FUNC(006FA900) { decomp::BroLvl_mons1_FriendlyChainTriggers(ctx); }
DECOMP_FUNC(006FAAB0) { decomp::BroLvl_mons1_StartFriendlyChainThread(ctx); }
DECOMP_FUNC(006FAAF0) { decomp::BroLvl_mons1_RegisterDroneIntroAnims(ctx); }
DECOMP_FUNC(006FD43D) { decomp::BroLvl_mons1_DeleteLoopTail(ctx); }
DECOMP_FUNC(006FFFD0) { decomp::BroLvl_mons1_HashMapFindOrInsert(ctx); }
DECOMP_FUNC(007001D0) { decomp::BroLvl_mons1_HashTargetnameState(ctx); }
DECOMP_FUNC(00700300) { decomp::BroLvl_mons1_HashTargetnameStateB(ctx); }
DECOMP_FUNC(007029E0) { decomp::BroLvl_mons1_KeyTableGetOrAdd4FCDC42E(ctx); }
DECOMP_FUNC(00705FF0) { decomp::BroLvl_mons1_DebugDronesCvar(ctx); }
DECOMP_FUNC(00706100) { decomp::BroLvl_mons1_FlakgunGuyDeathTargets(ctx); }
DECOMP_FUNC(007082C0) { decomp::BroLvl_mons1_DebugSquadRadiusCvar(ctx); }
DECOMP_FUNC(00709530) { decomp::BroLvl_mons1_RegisterAnimSet(ctx); }
DECOMP_FUNC(00709880) { decomp::BroLvl_mons1_RegisterHereTheyComeDialog(ctx); }
DECOMP_FUNC(007098D0) { decomp::BroLvl_mons1_InitDialogue_2(ctx); }
DECOMP_FUNC(0070EA40) { decomp::BroLvl_mons1_RegisterSdkfz222Anims(ctx); }
DECOMP_FUNC(0070EDB0) { decomp::BroLvl_mons1_RegisterGmcTruckAnims(ctx); }
DECOMP_FUNC(00719C70) { decomp::BroLvl_mons1_KeyTableCrashCheck(ctx); }
DECOMP_FUNC(0071A2E0) { decomp::BroLvl_mons1_DeathEndKeyTableB(ctx); }
DECOMP_FUNC(0071D7D0) { decomp::BroLvl_mons1_InitDronesAndIntro(ctx); }
DECOMP_FUNC(00720550) { decomp::BroLvl_mons1_TurnLeftTriggers(ctx); }
DECOMP_FUNC(00720720) { decomp::BroLvl_mons1_JeepFireBackTriggers(ctx); }
DECOMP_FUNC(00725F60) { decomp::BroLvl_mons1_NotifyPlayBg2(ctx); }
DECOMP_FUNC(007267E0) { decomp::BroLvl_mons1_Checkpoint88s(ctx); }
DECOMP_FUNC(00726F40) { decomp::BroLvl_mons1_StartLevelThreads(ctx); }
DECOMP_FUNC(00729A20) { decomp::BroLvl_mons1_Start_Event9PiperCubCrash_Etc(ctx); }
DECOMP_FUNC(00735460) { decomp::BroLvl_mons1_TargetVehicleNode(ctx); }
DECOMP_FUNC(00738250) { decomp::BroLvl_mons1_StartFromCheckpointCvar(ctx); }
DECOMP_FUNC(00739420) { decomp::LevelScript_mons1_Main(ctx); }
DECOMP_FUNC(00739950) { decomp::AeThreadFunctor6_ent_ent_b_str_ent_str_MONS1_Ctor(ctx); }
DECOMP_FUNC(007399E0) { decomp::AeThreadFunctor6_ent_ent_b_str_ent_str_MONS1_Invoke(ctx); }
DECOMP_FUNC(00739AE0) { decomp::AeThreadFunctor4_ent_ent_ent_str_Invoke_MONS1(ctx); }
DECOMP_FUNC(00739B30) { decomp::AeThreadFunctor10_vt0081a360_MONS1_Ctor(ctx); }
DECOMP_FUNC(00739BF0) { decomp::AeThreadFunctor10_vt0081a360_MONS1_Invoke(ctx); }
DECOMP_FUNC(00739CA0) { decomp::AeThreadFunctor5_ent_str_hash_f_f_MONS1_Ctor(ctx); }
DECOMP_FUNC(00739D20) { decomp::AeThreadFunctor5_ent_str_hash_f_f_Invoke_MONS1(ctx); }
DECOMP_FUNC(00739D60) { decomp::AeThreadFunctor6_ent_str_str_f_b_str_MONS1_Ctor(ctx); }
DECOMP_FUNC(00739E00) { decomp::AeThreadFunctor6_ent_str_str_f_b_str_MONS1_Invoke(ctx); }
DECOMP_FUNC(00739E90) { decomp::AeThreadFunctor4_ent_str_TracerSweepAttributes_hash_MONS1_Ctor(ctx); }
DECOMP_FUNC(00739F20) { decomp::AeThreadFunctor4_ent_str_TracerSweepAttributes_hash_Invoke_MONS1(ctx); }
DECOMP_FUNC(00739F80) { decomp::AeThreadFunctor7_ent_str_str_i_f_ent_b_MONS1_Ctor(ctx); }
DECOMP_FUNC(0073A020) { decomp::AeThreadFunctor7_ent_str_str_i_f_ent_b_MONS1_Invoke(ctx); }
DECOMP_FUNC(0073A1A0) { decomp::AeThreadFunctor5_vt0081a3c0_MONS1_Ctor(ctx); }
DECOMP_FUNC(0073A220) { decomp::AeThreadFunctor5_vt0081a3c0_Invoke_MONS1(ctx); }
DECOMP_FUNC(0073A260) { decomp::AeThreadFunctor6_vt0081a3cc_MONS1_Ctor(ctx); }
DECOMP_FUNC(0073A2D0) { decomp::AeThreadFunctor6_vt0081a3cc_Invoke_MONS1(ctx); }
DECOMP_FUNC(0073A320) { decomp::AeThreadFunctor7_ent_str_str_RespawnerAttributes_i_str_str_MONS1_Ctor(ctx); }
DECOMP_FUNC(0073A460) { decomp::AeThreadFunctor4_ent_str_ent_str_MONS1_Invoke(ctx); }
DECOMP_FUNC(0073A4E0) { decomp::AeThreadFunctor5_ent_vec_vec_vec_str_MONS1_Ctor(ctx); }
DECOMP_FUNC(0073A590) { decomp::AeThreadFunctor5_ent_vec_vec_vec_str_Invoke_MONS1(ctx); }
DECOMP_FUNC(0073A610) { decomp::AeThreadFunctor6_ent_ent_i_b_str_str_MONS1_Ctor(ctx); }
DECOMP_FUNC(0073A6A0) { decomp::AeThreadFunctor6_ent_ent_i_b_str_str_MONS1_Invoke(ctx); }
DECOMP_FUNC(0073A7D0) { decomp::AeThreadFunctor5_ent_f_str_b_f_Invoke_MONS1(ctx); }
DECOMP_FUNC(0073A810) { decomp::AeThreadFunctor5_ent_ent_f_f_b_Invoke_MONS1(ctx); }
DECOMP_FUNC(0073A860) { decomp::AeThreadFunctor7_ent_str_str_RespawnerAttributes_i_str_str_MONS1_Invoke(ctx); }
DECOMP_FUNC(0073AA70) { decomp::Scr_StartThread_vt0081a360_MONS1(ctx); }
DECOMP_FUNC(0073AC50) { decomp::Scr_StartThread_ent_str_TracerSweepAttributes_hash_MONS1(ctx); }
DECOMP_FUNC(0073AEA0) { decomp::Scr_StartThread_ent_str_str_RespawnerAttributes_i_str_str_MONS1(ctx); }
DECOMP_FUNC(0073B280) { decomp::AeThreadFunctor6_ent_ent_b_str_ent_str_MONS1_Dtor(ctx); }
DECOMP_FUNC(0073B310) { decomp::AeThreadFunctor10_vt0081a360_MONS1_Dtor(ctx); }
DECOMP_FUNC(0073B3F0) { decomp::AeThreadFunctor6_ent_str_str_f_b_str_MONS1_Dtor(ctx); }
DECOMP_FUNC(0073B5C0) { decomp::AeThreadFunctor7_ent_str_str_RespawnerAttributes_i_str_str_MONS1_Dtor(ctx); }
DECOMP_FUNC(0073B6D0) { decomp::AeThreadFunctor5_ent_vec_vec_vec_str_MONS1_Dtor(ctx); }
DECOMP_FUNC(0073B740) { decomp::AeThreadFunctor6_ent_ent_i_b_str_str_MONS1_Dtor(ctx); }
DECOMP_FUNC(0073BA60) { decomp::AeThreadFunctor3_ent_arrent_b_MONS1_Ctor(ctx); }
DECOMP_FUNC(0073BAD0) { decomp::AeThreadFunctor5_ent_arrent_b_f_f_MONS1_Ctor(ctx); }
DECOMP_FUNC(0073BB50) { decomp::AeThreadFunctor4_ent_arrent_b_f_MONS1_Ctor(ctx); }
DECOMP_FUNC(0073BD00) { decomp::AeThreadFunctor4_ent_arrent_ent_pathnode_Invoke_MONS1(ctx); }
DECOMP_FUNC(0073BD50) { decomp::AeThreadFunctor3_ent_arrent_b_Invoke_MONS1(ctx); }
DECOMP_FUNC(0073BD90) { decomp::AeThreadFunctor5_ent_arrent_b_f_f_Invoke_MONS1(ctx); }
DECOMP_FUNC(0073BDE0) { decomp::AeThreadFunctor4_ent_arrent_b_f_Invoke_MONS1(ctx); }
DECOMP_FUNC(0073CF80) { decomp::BroLvl_mons1_Level_Ctor(ctx); }
DECOMP_FUNC(0073D490) { decomp::BroLvl_mons1_ResetLevelVector(ctx); }
