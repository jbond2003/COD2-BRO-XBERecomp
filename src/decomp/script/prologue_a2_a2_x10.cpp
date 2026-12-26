// script/prologue_a2: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_prologue_EndOn_DynArray_Reserve12_PROLOGUE_event2_ceiling_dust (0042A820): calls the script interface's Scr_EndOn, DynArray_Reserve12_PROLOGUE (7 times), Scr_GetEntArray ("event2_ceiling_dust"), DynArray_Shuffle12, the script interface's GScr_Spawn ("script_origin"), DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_SetOrigin, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's Scr_QueueNotify, DynArray_Shuffle, the script interface's Scr_RandomInt (2 times), DynArray_Resize ("dust_ceiling_lg", "dust_ceiling_md", "dust_ceiling_sm"), the script interface's GScr_PlaySound, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's Scr_RandomFloat, Scr_Wait (notify hashes 0xFFFFFFFF, 0x62B86D47, 0x3FC00000, 0x3DBF66F5, 0x3E800000, 0x40400000); sets to 1 the bytes +0x4C, +0x48, +0x48 of an object it holds (the level object for a notify); threads of BroScr_ShellIncomingThenImpact_2; in an SEH frame, its script strings released
void BroLvl_prologue_EndOn_DynArray_Reserve12_PROLOGUE_event2_ceiling_dust(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0042A820 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0042A826 push 0xFFFFFFFF
    Push(c, 0x33BBB0u);  // 0042A828 push 0x33BBB0
    Push(c, c.eax);  // 0042A82D push eax
    c.eax = R32(0x921CBCu);  // 0042A82E mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 0042A833 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 0042A83A sub esp, 0x30
    Push(c, c.ebx);  // 0042A83D push ebx
    Push(c, c.ebp);  // 0042A83E push ebp
    Push(c, c.esi);  // 0042A83F push esi
    c.esi = 0u;  // 0042A840 xor esi, esi
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 0042A844 push edi
    if (ua != ub) {  // 0042A845 jz 0x0042A84C
        c.eax = c.eax + 0x4u;  // 0042A847 add eax, 0x04
        goto loc_0042A84E;  // 0042A84A jmp 0x0042A84E
    }
    c.eax = 0u;  // 0042A84C xor eax, eax
loc_0042A84E:
    c.eax = R32(c.eax);  // 0042A84E mov eax, [eax]
    Push(c, 0x62B86D47u);  // 0042A850 push 0x62B86D47
    Push(c, c.eax);  // 0042A855 push eax
    CallAt(c, R32(0x922188u), 0x0042A85C);  // 0042A856 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0042A85C add esp, 0x08
    W32(c.esp + 0x1Cu, c.esi);  // 0042A85F mov [esp+0x1C], esi
    W32(c.esp + 0x20u, c.esi);  // 0042A863 mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.esi);  // 0042A867 mov [esp+0x24], esi
    LoadSS(c, 0, R32(0x7F619Cu));  // 0042A86B movss xmm0, dword ptr [0x007F619C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0042A873 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F4D5Cu));  // 0042A879 movss xmm0, dword ptr [0x007F4D5C]
    Push(c, 0x4u);  // 0042A881 push 0x04
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0042A883 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x7F6198u));  // 0042A889 movss xmm0, dword ptr [0x007F6198]
    Push(c, 0x1u);  // 0042A891 push 0x01
    c.ecx = c.esp + 0x24u;  // 0042A893 lea ecx, [esp+0x24]
    W32(c.esp + 0x50u, c.esi);  // 0042A897 mov [esp+0x50], esi
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0042A89B movss [esp+0x44], xmm0
    CallAt(c, 0x0045CDE0, 0x0042A8A6);  // 0042A8A1 call 0x0045CDE0
    c.eax = R32(c.esp + 0x1Cu);  // 0042A8A6 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x34u);  // 0042A8AA mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 0042A8AE mov edx, [esp+0x38]
    LoadSS(c, 0, R32(0x7F6194u));  // 0042A8B2 movss xmm0, dword ptr [0x007F6194]
    W32(c.eax, c.ecx);  // 0042A8BA mov [eax], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0042A8BC mov ecx, [esp+0x3C]
    W32(c.eax + 0x4u, c.edx);  // 0042A8C0 mov [eax+0x04], edx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0042A8C3 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F6190u));  // 0042A8C9 movss xmm0, dword ptr [0x007F6190]
    W32(c.eax + 0x8u, c.ecx);  // 0042A8D1 mov [eax+0x08], ecx
    ua = R32(c.esp + 0x24u); ub = 0x1u;
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0042A8D9 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F618Cu));  // 0042A8DF movss xmm0, dword ptr [0x007F618C]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0042A8E7 movss [esp+0x3C], xmm0
    if (ua <= ub) {  // 0042A8ED jnbe 0x0042A8FC
        Push(c, 0x5u);  // 0042A8EF push 0x05
        Push(c, 0x2u);  // 0042A8F1 push 0x02
        c.ecx = c.esp + 0x24u;  // 0042A8F3 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0042A8FC);  // 0042A8F7 call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0042A8FC mov eax, [esp+0x1C]
    c.edx = R32(c.esp + 0x34u);  // 0042A900 mov edx, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 0042A904 mov ecx, [esp+0x38]
    LoadSS(c, 0, R32(0x7F6188u));  // 0042A908 movss xmm0, dword ptr [0x007F6188]
    c.eax = c.eax + 0xCu;  // 0042A910 add eax, 0x0C
    W32(c.eax, c.edx);  // 0042A913 mov [eax], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0042A915 mov edx, [esp+0x3C]
    W32(c.eax + 0x4u, c.ecx);  // 0042A919 mov [eax+0x04], ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0042A91C movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F6184u));  // 0042A922 movss xmm0, dword ptr [0x007F6184]
    W32(c.eax + 0x8u, c.edx);  // 0042A92A mov [eax+0x08], edx
    ua = R32(c.esp + 0x24u); ub = 0x2u;
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0042A932 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F6180u));  // 0042A938 movss xmm0, dword ptr [0x007F6180]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0042A940 movss [esp+0x3C], xmm0
    c.ebx = 0x3u;  // 0042A946 mov ebx, 0x03
    if (ua <= ub) {  // 0042A94B jnbe 0x0042A959
        Push(c, 0x6u);  // 0042A94D push 0x06
        Push(c, c.ebx);  // 0042A94F push ebx
        c.ecx = c.esp + 0x24u;  // 0042A950 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0042A959);  // 0042A954 call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0042A959 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x34u);  // 0042A95D mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 0042A961 mov edx, [esp+0x38]
    LoadSS(c, 0, R32(0x7F617Cu));  // 0042A965 movss xmm0, dword ptr [0x007F617C]
    c.eax = c.eax + 0x18u;  // 0042A96D add eax, 0x18
    W32(c.eax, c.ecx);  // 0042A970 mov [eax], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0042A972 mov ecx, [esp+0x3C]
    W32(c.eax + 0x4u, c.edx);  // 0042A976 mov [eax+0x04], edx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0042A979 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F6178u));  // 0042A97F movss xmm0, dword ptr [0x007F6178]
    W32(c.eax + 0x8u, c.ecx);  // 0042A987 mov [eax+0x08], ecx
    ua = R32(c.esp + 0x24u); ub = c.ebx;
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0042A98E movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F6180u));  // 0042A994 movss xmm0, dword ptr [0x007F6180]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0042A99C movss [esp+0x3C], xmm0
    if (ua <= ub) {  // 0042A9A2 jnbe 0x0042A9B1
        Push(c, 0x7u);  // 0042A9A4 push 0x07
        Push(c, 0x4u);  // 0042A9A6 push 0x04
        c.ecx = c.esp + 0x24u;  // 0042A9A8 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0042A9B1);  // 0042A9AC call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0042A9B1 mov eax, [esp+0x1C]
    c.edx = R32(c.esp + 0x34u);  // 0042A9B5 mov edx, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 0042A9B9 mov ecx, [esp+0x38]
    LoadSS(c, 0, R32(0x7F6194u));  // 0042A9BD movss xmm0, dword ptr [0x007F6194]
    c.eax = c.eax + 0x24u;  // 0042A9C5 add eax, 0x24
    W32(c.eax, c.edx);  // 0042A9C8 mov [eax], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0042A9CA mov edx, [esp+0x3C]
    W32(c.eax + 0x4u, c.ecx);  // 0042A9CE mov [eax+0x04], ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0042A9D1 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F6174u));  // 0042A9D7 movss xmm0, dword ptr [0x007F6174]
    W32(c.eax + 0x8u, c.edx);  // 0042A9DF mov [eax+0x08], edx
    ua = R32(c.esp + 0x24u); ub = 0x4u;
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0042A9E7 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F6170u));  // 0042A9ED movss xmm0, dword ptr [0x007F6170]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0042A9F5 movss [esp+0x3C], xmm0
    if (ua <= ub) {  // 0042A9FB jnbe 0x0042AA0A
        Push(c, 0x8u);  // 0042A9FD push 0x08
        Push(c, 0x5u);  // 0042A9FF push 0x05
        c.ecx = c.esp + 0x24u;  // 0042AA01 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0042AA0A);  // 0042AA05 call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0042AA0A mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x34u);  // 0042AA0E mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 0042AA12 mov edx, [esp+0x38]
    LoadSS(c, 0, R32(0x7F616Cu));  // 0042AA16 movss xmm0, dword ptr [0x007F616C]
    c.eax = c.eax + 0x30u;  // 0042AA1E add eax, 0x30
    W32(c.eax, c.ecx);  // 0042AA21 mov [eax], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0042AA23 mov ecx, [esp+0x3C]
    W32(c.eax + 0x4u, c.edx);  // 0042AA27 mov [eax+0x04], edx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0042AA2A movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F6168u));  // 0042AA30 movss xmm0, dword ptr [0x007F6168]
    W32(c.eax + 0x8u, c.ecx);  // 0042AA38 mov [eax+0x08], ecx
    ua = R32(c.esp + 0x24u); ub = 0x5u;
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0042AA40 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F6164u));  // 0042AA46 movss xmm0, dword ptr [0x007F6164]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0042AA4E movss [esp+0x3C], xmm0
    if (ua <= ub) {  // 0042AA54 jnbe 0x0042AA63
        Push(c, 0x9u);  // 0042AA56 push 0x09
        Push(c, 0x6u);  // 0042AA58 push 0x06
        c.ecx = c.esp + 0x24u;  // 0042AA5A lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0042AA63);  // 0042AA5E call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0042AA63 mov eax, [esp+0x1C]
    c.edx = R32(c.esp + 0x34u);  // 0042AA67 mov edx, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 0042AA6B mov ecx, [esp+0x38]
    LoadSS(c, 0, R32(0x7F6160u));  // 0042AA6F movss xmm0, dword ptr [0x007F6160]
    c.eax = c.eax + 0x3Cu;  // 0042AA77 add eax, 0x3C
    W32(c.eax, c.edx);  // 0042AA7A mov [eax], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0042AA7C mov edx, [esp+0x3C]
    W32(c.eax + 0x4u, c.ecx);  // 0042AA80 mov [eax+0x04], ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0042AA83 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F615Cu));  // 0042AA89 movss xmm0, dword ptr [0x007F615C]
    W32(c.eax + 0x8u, c.edx);  // 0042AA91 mov [eax+0x08], edx
    ua = R32(c.esp + 0x24u); ub = 0x6u;
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0042AA99 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F6158u));  // 0042AA9F movss xmm0, dword ptr [0x007F6158]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0042AAA7 movss [esp+0x3C], xmm0
    if (ua <= ub) {  // 0042AAAD jnbe 0x0042AABC
        Push(c, 0xAu);  // 0042AAAF push 0x0A
        Push(c, 0x7u);  // 0042AAB1 push 0x07
        c.ecx = c.esp + 0x24u;  // 0042AAB3 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0042AABC);  // 0042AAB7 call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0042AABC mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x34u);  // 0042AAC0 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 0042AAC4 mov edx, [esp+0x38]
    W32(c.eax + 0x48u, c.ecx);  // 0042AAC8 mov [eax+0x48], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0042AACB mov ecx, [esp+0x3C]
    c.eax = c.eax + 0x48u;  // 0042AACF add eax, 0x48
    W32(c.eax + 0x4u, c.edx);  // 0042AAD2 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 0042AAD5 mov [eax+0x08], ecx
    W32(c.esp + 0x28u, c.esi);  // 0042AAD8 mov [esp+0x28], esi
    W32(c.esp + 0x2Cu, c.esi);  // 0042AADC mov [esp+0x2C], esi
    W32(c.esp + 0x30u, c.esi);  // 0042AAE0 mov [esp+0x30], esi
    Push(c, 0x7F6144u);  // 0042AAE4 push 0x7F6144
    c.ecx = c.esp + 0x18u;  // 0042AAE9 lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0042AAED mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011EB50, 0x0042AAF7);  // 0042AAF2 call 0x0011EB50
    Push(c, c.esi);  // 0042AAF7 push esi
    c.edx = c.esp + 0x2Cu;  // 0042AAF8 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0042AAFC push edx
    c.eax = 0xD786B4Cu;  // 0042AAFD mov eax, 0xD786B4C
    Push(c, c.eax);  // 0042AB02 push eax
    c.eax = c.esp + 0x20u;  // 0042AB03 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0042AB07 push eax
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 0042AB08 mov byte ptr [esp+0x58], 0x02
    CallAt(c, 0x0011F5D0, 0x0042AB12);  // 0042AB0D call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0042AB12 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0042AB15 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0042AB19 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x0042AB23);  // 0042AB1E call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0042AB23 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0042AB27 push ecx
    CallAt(c, 0x001A97C0, 0x0042AB2D);  // 0042AB28 call 0x001A97C0
    c.esp = c.esp + 0x4u;  // 0042AB2D add esp, 0x04
    Push(c, 0x83AB88u);  // 0042AB30 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 0042AB35 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0042AB3E);  // 0042AB39 call 0x0011EB50
    LoadSS(c, 0, R32(0x7F619Cu));  // 0042AB3E movss xmm0, dword ptr [0x007F619C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0042AB46 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F4D5Cu));  // 0042AB4C movss xmm0, dword ptr [0x007F4D5C]
    Push(c, c.esi);  // 0042AB54 push esi
    c.edx = c.esp + 0x38u;  // 0042AB55 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0042AB59 push edx
    c.eax = c.esp + 0x1Cu;  // 0042AB5A lea eax, [esp+0x1C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0042AB5E movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6198u));  // 0042AB64 movss xmm0, dword ptr [0x007F6198]
    Push(c, c.eax);  // 0042AB6C push eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0042AB6D mov byte ptr [esp+0x54], bl
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0042AB71 movss [esp+0x48], xmm0
    CallAt(c, R32(0x9222F0u), 0x0042AB7D);  // 0042AB77 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0042AB7D add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 0042AB80 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 0042AB84 mov ebp, eax
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0042AB86 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x0042AB90);  // 0042AB8B call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 0042AB90 mov ecx, [esp+0x24]
    c.ecx = c.ecx + 0xFFFFFFF9u;  // 0042AB94 add ecx, 0xFFFFFFF9
    W32(c.esp + 0x18u, c.ecx);  // 0042AB97 mov [esp+0x18], ecx
    Push(c, c.esi);  // 0042AB9B push esi
    c.ecx = c.esp + 0x14u;  // 0042AB9C lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x0042ABA5);  // 0042ABA0 call 0x0011D5D0
    c.eax = R32(c.esp + 0x24u);  // 0042ABA5 mov eax, [esp+0x24]
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 0042ABA9 mov byte ptr [esp+0x48], 0x04
    // 0042ABAE mov edi, edi (filler)
loc_0042ABB0:
    c.ebx = 0u;  // 0042ABB0 xor ebx, ebx
    if (int32_t(c.eax) <= 0) goto loc_0042ABB0;  // 0042ABB4 jle 0x0042ABB0
    c.esi = 0u;  // 0042ABB6 xor esi, esi
    W32(c.esp + 0x14u, c.esi);  // 0042ABB8 mov [esp+0x14], esi
    goto loc_0042ABC2;  // 0042ABBC jmp 0x0042ABC2
loc_0042ABBE:
    c.esi = R32(c.esp + 0x14u);  // 0042ABBE mov esi, [esp+0x14]
loc_0042ABC2:
    if (c.ebx >= c.eax) {  // 0042ABC4 jb 0x0042ABD7
        c.eax = c.ebx + 0x1u;  // 0042ABC6 lea eax, [ebx+0x01]
        c.ecx = c.eax + 0x3u;  // 0042ABC9 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0042ABCC push ecx
        Push(c, c.eax);  // 0042ABCD push eax
        c.ecx = c.esp + 0x24u;  // 0042ABCE lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0042ABD7);  // 0042ABD2 call 0x0045CDE0
    }
    c.edx = R32(c.esp + 0x1Cu);  // 0042ABD7 mov edx, [esp+0x1C]
    c.eax = c.esi + c.edx * 1;  // 0042ABDB lea eax, [esi+edx*1]
    c.edx = R32(c.eax);  // 0042ABDE mov edx, [eax]
    c.esp = c.esp - 0xCu;  // 0042ABE0 sub esp, 0x0C
    c.ecx = c.esp;  // 0042ABE3 mov ecx, esp
    W32(c.ecx, c.edx);  // 0042ABE5 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0042ABE7 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0042ABEA mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0042ABED mov [ecx+0x04], edx
    Push(c, c.ebp);  // 0042ABF0 push ebp
    W32(c.ecx + 0x8u, c.eax);  // 0042ABF1 mov [ecx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x0042ABFA);  // 0042ABF4 call [0x00922B24]
    Push(c, 0x10u);  // 0042ABFA push 0x10
    CallAt(c, R32(0x922928u), 0x0042AC02);  // 0042ABFC call [0x00922928]
    c.esp = c.esp + 0x14u;  // 0042AC02 add esp, 0x14
    if (c.eax != 0) {  // 0042AC07 jz 0x0042AC22
        W32(c.eax, 0x7F4B00u);  // 0042AC09 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x171450u);  // 0042AC0F mov dword ptr [eax+0x04], 0x171450
        W32(c.eax + 0x8u, c.ebp);  // 0042AC16 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, 0xD4F7F8B4u);  // 0042AC19 mov dword ptr [eax+0x0C], 0xD4F7F8B4
        goto loc_0042AC24;  // 0042AC20 jmp 0x0042AC24
    }
    c.eax = 0u;  // 0042AC22 xor eax, eax
loc_0042AC24:
    Push(c, 0x0u);  // 0042AC24 push 0x00
    Push(c, c.eax);  // 0042AC26 push eax
    Push(c, c.ebp);  // 0042AC27 push ebp
    Push(c, 0x0u);  // 0042AC28 push 0x00
    Push(c, 0x0u);  // 0042AC2A push 0x00
    Push(c, 0x0u);  // 0042AC2C push 0x00
    CallAt(c, R32(0x92216Cu), 0x0042AC34);  // 0042AC2E call [0x0092216C]
    Push(c, 0x3FC00000u);  // 0042AC34 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0042AC3E);  // 0042AC39 call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 0042AC3E mov eax, [0x00921CBC]
    c.esp = c.esp + 0x1Cu;  // 0042AC43 add esp, 0x1C
    if (c.eax != 0) {  // 0042AC48 jz 0x0042AC4F
        c.eax = c.eax + 0x4u;  // 0042AC4A add eax, 0x04
        goto loc_0042AC51;  // 0042AC4D jmp 0x0042AC51
    }
    c.eax = 0u;  // 0042AC4F xor eax, eax
loc_0042AC51:
    c.ecx = R32(c.eax);  // 0042AC51 mov ecx, [eax]
    Push(c, 0x3DBF66F5u);  // 0042AC53 push 0x3DBF66F5
    Push(c, c.ecx);  // 0042AC58 push ecx
    CallAt(c, R32(0x9221A4u), 0x0042AC5F);  // 0042AC59 call [0x009221A4]
    c.edx = c.esp + 0x30u;  // 0042AC5F lea edx, [esp+0x30]
    Push(c, c.edx);  // 0042AC63 push edx
    CallAt(c, 0x001A95E0, 0x0042AC69);  // 0042AC64 call 0x001A95E0
    Push(c, 0x7u);  // 0042AC69 push 0x07
    CallAt(c, R32(0x92222Cu), 0x0042AC71);  // 0042AC6B call [0x0092222C]
    c.ecx = R32(c.esp + 0x28u);  // 0042AC71 mov ecx, [esp+0x28]
    c.edi = c.eax;  // 0042AC75 mov edi, eax
    c.edi = c.edi + c.ecx;  // 0042AC77 add edi, ecx
    c.esp = c.esp + 0x10u;  // 0042AC79 add esp, 0x10
    c.esi = 0u;  // 0042AC7C xor esi, esi
    if (int32_t(c.edi) <= 0) goto loc_0042AD14;  // 0042AC80 jle 0x0042AD14
loc_0042AC86:
    Push(c, 0x2u);  // 0042AC86 push 0x02
    CallAt(c, R32(0x92222Cu), 0x0042AC8E);  // 0042AC88 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0042AC8E add esp, 0x04
    if (c.eax == 0) {  // 0042AC93 jnz 0x0042AC9C
        Push(c, 0x7F6134u);  // 0042AC95 push 0x7F6134
        goto loc_0042ACAD;  // 0042AC9A jmp 0x0042ACAD
    }
    if (c.eax == 0x1u) {  // 0042AC9F jnz 0x0042ACA8
        Push(c, 0x7F6124u);  // 0042ACA1 push 0x7F6124
        goto loc_0042ACAD;  // 0042ACA6 jmp 0x0042ACAD
    }
    Push(c, 0x7F6114u);  // 0042ACA8 push 0x7F6114
loc_0042ACAD:
    c.ecx = c.esp + 0x14u;  // 0042ACAD lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x0042ACB6);  // 0042ACB1 call 0x0011DD20
    if (c.esi < R32(c.esp + 0x30u)) {  // 0042ACBA jnb 0x0042ACC5
        c.eax = R32(c.esp + 0x28u);  // 0042ACBC mov eax, [esp+0x28]
        c.eax = c.eax + c.esi * 4;  // 0042ACC0 lea eax, [eax+esi*4]
        goto loc_0042ACDD;  // 0042ACC3 jmp 0x0042ACDD
    }
    c.eax = c.esi + 0x1u;  // 0042ACC5 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0042ACC8 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0042ACCB push ecx
    Push(c, c.eax);  // 0042ACCC push eax
    c.ecx = c.esp + 0x30u;  // 0042ACCD lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0042ACD6);  // 0042ACD1 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 0042ACD6 mov edx, [esp+0x28]
    c.eax = c.edx + c.esi * 4;  // 0042ACDA lea eax, [edx+esi*4]
loc_0042ACDD:
    c.edx = R32(c.eax);  // 0042ACDD mov edx, [eax]
    Push(c, 0x0u);  // 0042ACDF push 0x00
    Push(c, 0x0u);  // 0042ACE1 push 0x00
    Push(c, 0x0u);  // 0042ACE3 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0042ACE5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0042ACE9 push ecx
    Push(c, c.edx);  // 0042ACEA push edx
    CallAt(c, R32(0x9221DCu), 0x0042ACF1);  // 0042ACEB call [0x009221DC]
    Push(c, 0x3E800000u);  // 0042ACF1 push 0x3E800000
    CallAt(c, R32(0x922230u), 0x0042ACFC);  // 0042ACF6 call [0x00922230]
    FstpF(c, c.esp + 0x14u);  // 0042ACFC fstp [esp+0x14]
    c.esp = c.esp + 0x14u;  // 0042AD00 add esp, 0x14
    CallAt(c, 0x0011E4F0, 0x0042AD08);  // 0042AD03 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0042AD08 add esp, 0x04
    c.esi = c.esi + 1u;  // 0042AD0B inc esi
    if (int32_t(c.esi) < int32_t(c.edi)) goto loc_0042AC86;  // 0042AD0E jl 0x0042AC86
loc_0042AD14:
    Push(c, 0x40400000u);  // 0042AD14 push 0x40400000
    CallAt(c, R32(0x922230u), 0x0042AD1F);  // 0042AD19 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0042AD1F fadd [0x0083EB20]
    FstpF(c, c.esp);  // 0042AD25 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0042AD2D);  // 0042AD28 call 0x0011E4F0
    c.edx = R32(c.esp + 0x18u);  // 0042AD2D mov edx, [esp+0x18]
    c.eax = R32(c.esp + 0x28u);  // 0042AD31 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 0042AD35 add esp, 0x04
    c.ebx = c.ebx + 1u;  // 0042AD38 inc ebx
    c.edx = c.edx + 0xCu;  // 0042AD39 add edx, 0x0C
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x14u, c.edx);  // 0042AD3E mov [esp+0x14], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0042ABBE;  // 0042AD42 jl 0x0042ABBE
    goto loc_0042ABB0;  // 0042AD48 jmp 0x0042ABB0
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0042A820) { decomp::exact::BroLvl_prologue_EndOn_DynArray_Reserve12_PROLOGUE_event2_ceiling_dust(ctx); }
