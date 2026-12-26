// script / GELA mission section, agent 2 round 35: gela level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_gela_WaitTill_PlaySound_vehicle_explode (005BA6D0): calls Scr_WaitTill, the script interface's GScr_PlaySound ("vehicle_explode"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage; in an SEH frame, its script strings released
void BroLvl_gela_WaitTill_PlaySound_vehicle_explode(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BA6D0 push 0xFFFFFFFF
    Push(c, 0x34EC8Au);  // 005BA6D2 push 0x34EC8A
    c.eax = R32(c.fs_base);  // 005BA6D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BA6DD push eax
    W32(c.fs_base, c.esp);  // 005BA6DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 005BA6E5 sub esp, 0x28
    Push(c, c.esi);  // 005BA6E8 push esi
    c.esi = R32(c.esp + 0x3Cu);  // 005BA6E9 mov esi, [esp+0x3C]
    c.eax = 0x6730AE8u;  // 005BA6ED mov eax, 0x6730AE8
    Push(c, c.eax);  // 005BA6F2 push eax
    Push(c, c.ecx);  // 005BA6F3 push ecx
    c.eax = c.esp;  // 005BA6F4 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005BA6F6 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 005BA6FA mov [eax], esi
    CallAt(c, 0x0011E570, 0x005BA701);  // 005BA6FC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005BA701 add esp, 0x08
    Push(c, 0x7F4E40u);  // 005BA704 push 0x7F4E40
    c.ecx = c.esp + 0x40u;  // 005BA709 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x005BA712);  // 005BA70D call 0x0011EB50
    Push(c, 0x0u);  // 005BA712 push 0x00
    Push(c, 0x0u);  // 005BA714 push 0x00
    Push(c, 0x0u);  // 005BA716 push 0x00
    c.eax = c.esp + 0x48u;  // 005BA718 lea eax, [esp+0x48]
    Push(c, c.eax);  // 005BA71C push eax
    Push(c, c.esi);  // 005BA71D push esi
    W32(c.esp + 0x48u, 0x0u);  // 005BA71E mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x9221DCu), 0x005BA72C);  // 005BA726 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BA72C add esp, 0x14
    c.ecx = c.esp + 0x3Cu;  // 005BA72F lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 005BA733 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BA740);  // 005BA73B call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 005BA740 lea ecx, [esp+0x20]
    Push(c, c.esi);  // 005BA744 push esi
    Push(c, c.ecx);  // 005BA745 push ecx
    CallAt(c, R32(0x922B20u), 0x005BA74C);  // 005BA746 call [0x00922B20]
    c.edx = R32(c.eax);  // 005BA74C mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005BA74E mov ecx, [eax+0x04]
    W32(c.esp + 0x10u, c.edx);  // 005BA751 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x8u);  // 005BA755 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 005BA758 movss xmm0, dword ptr [esp+0x10]
    Push(c, 0x43480000u);  // 005BA75E push 0x43480000
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005BA763 movss [esp+0x20], xmm0
    W32(c.esp + 0x18u, c.ecx);  // 005BA769 mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 005BA76D movss xmm0, dword ptr [esp+0x18]
    Push(c, 0x43C80000u);  // 005BA773 push 0x43C80000
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005BA778 movss [esp+0x28], xmm0
    W32(c.esp + 0x20u, c.edx);  // 005BA77E mov [esp+0x20], edx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 005BA782 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 005BA788 addss xmm0, [0x007E5BF0]
    c.eax = c.esp + 0x24u;  // 005BA790 lea eax, [esp+0x24]
    Push(c, 0x44480000u);  // 005BA794 push 0x44480000
    Push(c, c.eax);  // 005BA799 push eax
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005BA79A movss [esp+0x34], xmm0
    CallAt(c, R32(0x922428u), 0x005BA7A6);  // 005BA7A0 call [0x00922428]
    c.ecx = R32(c.esp + 0x44u);  // 005BA7A6 mov ecx, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 005BA7AA add esp, 0x18
    W32(c.fs_base, c.ecx);  // 005BA7AD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005BA7B4 pop esi
    c.esp = c.esp + 0x34u;  // 005BA7B5 add esp, 0x34
    return Ret(c);  // 005BA7B8 ret
}

// BroLvl_gela_EndOnString_RandomInt_stop_searchlights (005BB010): calls Scr_EndOnString ("stop searchlights"), the script interface's Scr_RandomInt, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_RotateTo, Scr_Wait, the script interface's GScr_RotateTo, Scr_Wait
void BroLvl_gela_EndOnString_RandomInt_stop_searchlights(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921EBCu);  // 005BB010 mov eax, [0x00921EBC]
    c.esp = c.esp - 0x18u;  // 005BB015 sub esp, 0x18
    ua = c.eax;
    Push(c, c.esi);  // 005BB01A push esi
    Push(c, c.edi);  // 005BB01B push edi
    if (ua != 0) {  // 005BB01C jz 0x005BB023
        c.ecx = c.eax + 0x4u;  // 005BB01E lea ecx, [eax+0x04]
        goto loc_005BB025;  // 005BB021 jmp 0x005BB025
    }
    c.ecx = 0u;  // 005BB023 xor ecx, ecx
loc_005BB025:
    Push(c, 0x808AF4u);  // 005BB025 push 0x808AF4
    Push(c, c.ecx);  // 005BB02A push ecx
    c.ecx = R32(c.ecx);  // 005BB02B mov ecx, [ecx]
    c.eax = c.esp;  // 005BB02D mov eax, esp
    W32(c.eax, c.ecx);  // 005BB02F mov [eax], ecx
    CallAt(c, 0x0011D930, 0x005BB036);  // 005BB031 call 0x0011D930
    Push(c, 0x2u);  // 005BB036 push 0x02
    CallAt(c, R32(0x92222Cu), 0x005BB03E);  // 005BB038 call [0x0092222C]
    Push(c, 0x40400000u);  // 005BB03E push 0x40400000
    c.esi = c.eax;  // 005BB043 mov esi, eax
    CallAt(c, R32(0x922230u), 0x005BB04B);  // 005BB045 call [0x00922230]
    FstpF(c, c.esp + 0xCu);  // 005BB04B fstp [esp+0x0C]
    c.esp = c.esp + 0xCu;  // 005BB04F add esp, 0x0C
    CallAt(c, 0x0011E4F0, 0x005BB057);  // 005BB052 call 0x0011E4F0
    c.edi = R32(c.esp + 0x28u);  // 005BB057 mov edi, [esp+0x28]
loc_005BB05B:
    c.esp = c.esp + 0x4u;  // 005BB05B add esp, 0x04
    ua = c.esi;
    Push(c, 0x40400000u);  // 005BB060 push 0x40400000
    Push(c, 0x40400000u);  // 005BB065 push 0x40400000
    Push(c, 0x41000000u);  // 005BB06A push 0x41000000
    if (ua == 0) {  // 005BB06F jnz 0x005BB0AE
        LoadSS(c, 0, R32(0x808AF0u));  // 005BB071 movss xmm0, dword ptr [0x00808AF0]
        c.edx = c.esp + 0x14u;  // 005BB079 lea edx, [esp+0x14]
        Push(c, c.edx);  // 005BB07D push edx
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005BB07E movss [esp+0x18], xmm0
        c.xmm[0] = X86Xmm{};  // 005BB084 xorps xmm0, xmm0
        Push(c, c.edi);  // 005BB087 push edi
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005BB088 movss [esp+0x20], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005BB08E movss [esp+0x24], xmm0
        CallAt(c, R32(0x9227A8u), 0x005BB09A);  // 005BB094 call [0x009227A8]
        c.esp = c.esp + 0x14u;  // 005BB09A add esp, 0x14
        Push(c, 0x41040000u);  // 005BB09D push 0x41040000
        c.esi = 0x1u;  // 005BB0A2 mov esi, 0x01
        CallAt(c, 0x0011E4F0, 0x005BB0AC);  // 005BB0A7 call 0x0011E4F0
        goto loc_005BB05B;  // 005BB0AC jmp 0x005BB05B
    }
    LoadSS(c, 0, R32(0x83F09Cu));  // 005BB0AE movss xmm0, dword ptr [0x0083F09C]
    c.eax = c.esp + 0x20u;  // 005BB0B6 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005BB0BA push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005BB0BB movss [esp+0x24], xmm0
    c.xmm[0] = X86Xmm{};  // 005BB0C1 xorps xmm0, xmm0
    Push(c, c.edi);  // 005BB0C4 push edi
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005BB0C5 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005BB0CB movss [esp+0x30], xmm0
    CallAt(c, R32(0x9227A8u), 0x005BB0D7);  // 005BB0D1 call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 005BB0D7 add esp, 0x14
    Push(c, 0x41040000u);  // 005BB0DA push 0x41040000
    c.esi = 0u;  // 005BB0DF xor esi, esi
    CallAt(c, 0x0011E4F0, 0x005BB0E6);  // 005BB0E1 call 0x0011E4F0
    goto loc_005BB05B;  // 005BB0E6 jmp 0x005BB05B
}

// BroLvl_gela_EndOnString_RandomFloat_stop_tracers (005BB1D0): calls Scr_EndOnString ("stop tracers"), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_PlaySound ("tracer_flak_distant"), the script interface's Scr_RandomFloatRange, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_gela_EndOnString_RandomFloat_stop_tracers(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005BB1D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005BB1D6 push 0xFFFFFFFF
    Push(c, 0x34ED22u);  // 005BB1D8 push 0x34ED22
    Push(c, c.eax);  // 005BB1DD push eax
    c.eax = R32(0x921EBCu);  // 005BB1DE mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005BB1E3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005BB1EA sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 005BB1EF push esi
    if (ua != 0) {  // 005BB1F0 jz 0x005BB1F7
        c.eax = c.eax + 0x4u;  // 005BB1F2 add eax, 0x04
        goto loc_005BB1F9;  // 005BB1F5 jmp 0x005BB1F9
    }
    c.eax = 0u;  // 005BB1F7 xor eax, eax
loc_005BB1F9:
    c.eax = R32(c.eax);  // 005BB1F9 mov eax, [eax]
    Push(c, 0x808B08u);  // 005BB1FB push 0x808B08
    Push(c, c.ecx);  // 005BB200 push ecx
    c.ecx = c.esp;  // 005BB201 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005BB203 mov [esp+0x10], esp
    W32(c.ecx, c.eax);  // 005BB207 mov [ecx], eax
    CallAt(c, 0x0011D930, 0x005BB20E);  // 005BB209 call 0x0011D930
    Push(c, 0x3FC00000u);  // 005BB20E push 0x3FC00000
    CallAt(c, R32(0x922230u), 0x005BB219);  // 005BB213 call [0x00922230]
    FstpF(c, c.esp + 0x8u);  // 005BB219 fstp [esp+0x08]
    c.esp = c.esp + 0x8u;  // 005BB21D add esp, 0x08
    CallAt(c, 0x0011E4F0, 0x005BB225);  // 005BB220 call 0x0011E4F0
    c.esi = R32(c.esp + 0x20u);  // 005BB225 mov esi, [esp+0x20]
loc_005BB229:
    c.esp = c.esp + 0x4u;  // 005BB229 add esp, 0x04
    Push(c, 0x7F7E30u);  // 005BB22C push 0x7F7E30
    c.ecx = c.esp + 0x8u;  // 005BB231 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005BB23A);  // 005BB235 call 0x0011EB50
    Push(c, 0x0u);  // 005BB23A push 0x00
    Push(c, 0x0u);  // 005BB23C push 0x00
    Push(c, 0x0u);  // 005BB23E push 0x00
    c.ecx = c.esp + 0x10u;  // 005BB240 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005BB244 push ecx
    Push(c, c.esi);  // 005BB245 push esi
    W32(c.esp + 0x28u, 0x0u);  // 005BB246 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221DCu), 0x005BB254);  // 005BB24E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BB254 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005BB257 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005BB25B mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BB268);  // 005BB263 call 0x0011D640
    Push(c, 0x40A00000u);  // 005BB268 push 0x40A00000
    Push(c, 0x40200000u);  // 005BB26D push 0x40200000
    CallAt(c, R32(0x922238u), 0x005BB278);  // 005BB272 call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 005BB278 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 005BB27C add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x005BB284);  // 005BB27F call 0x0011E4F0
    goto loc_005BB229;  // 005BB284 jmp 0x005BB229
}

// BroLvl_gela_RandomFloatRange_Wait_mf_cone_25_45_w (005BE765): calls the script interface's Scr_RandomFloatRange, Scr_Wait, the script interface's GScr_PlaySound ("mf_cone_25_45_w"), Scr_Wait, the script interface's GScr_PlaySound ("mf_cone_25_45_w"), Scr_Wait, the script interface's GScr_PlaySound ("mf_cone_25_45_w")
void BroLvl_gela_RandomFloatRange_Wait_mf_cone_25_45_w(X86Context& c) {
    c.esp = c.esp;  // 005BE765 lea esp, [esp]
    c.esp = c.esp;  // 005BE76C lea esp, [esp]
loc_005BE770:
    Push(c, 0x40A00000u);  // 005BE770 push 0x40A00000
    Push(c, 0x3FC00000u);  // 005BE775 push 0x3FC00000
    CallAt(c, R32(0x922238u), 0x005BE780);  // 005BE77A call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 005BE780 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 005BE784 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x005BE78C);  // 005BE787 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BE78C add esp, 0x04
    Push(c, 0x808D3Cu);  // 005BE78F push 0x808D3C
    c.ecx = c.esp + 0x40u;  // 005BE794 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x005BE79D);  // 005BE798 call 0x0011EB50
    Push(c, 0x0u);  // 005BE79D push 0x00
    Push(c, 0x0u);  // 005BE79F push 0x00
    Push(c, 0x0u);  // 005BE7A1 push 0x00
    c.ecx = c.esp + 0x48u;  // 005BE7A3 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005BE7A7 push ecx
    Push(c, c.esi);  // 005BE7A8 push esi
    W32(c.esp + 0x48u, 0x3u);  // 005BE7A9 mov dword ptr [esp+0x48], 0x03
    CallAt(c, R32(0x9221DCu), 0x005BE7B7);  // 005BE7B1 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BE7B7 add esp, 0x14
    c.ecx = c.esp + 0x3Cu;  // 005BE7BA lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, c.ebp);  // 005BE7BE mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x005BE7C7);  // 005BE7C2 call 0x0011D640
    Push(c, 0x3E051EB8u);  // 005BE7C7 push 0x3E051EB8
    CallAt(c, 0x0011E4F0, 0x005BE7D1);  // 005BE7CC call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BE7D1 add esp, 0x04
    Push(c, 0x808D3Cu);  // 005BE7D4 push 0x808D3C
    c.ecx = c.esp + 0x10u;  // 005BE7D9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005BE7E2);  // 005BE7DD call 0x0011EB50
    Push(c, 0x0u);  // 005BE7E2 push 0x00
    Push(c, 0x0u);  // 005BE7E4 push 0x00
    Push(c, 0x0u);  // 005BE7E6 push 0x00
    c.edx = c.esp + 0x18u;  // 005BE7E8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005BE7EC push edx
    Push(c, c.esi);  // 005BE7ED push esi
    W32(c.esp + 0x48u, 0x4u);  // 005BE7EE mov dword ptr [esp+0x48], 0x04
    CallAt(c, R32(0x9221DCu), 0x005BE7FC);  // 005BE7F6 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BE7FC add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005BE7FF lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.ebp);  // 005BE803 mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x005BE80C);  // 005BE807 call 0x0011D640
    Push(c, 0x3E051EB8u);  // 005BE80C push 0x3E051EB8
    CallAt(c, 0x0011E4F0, 0x005BE816);  // 005BE811 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BE816 add esp, 0x04
    Push(c, 0x808D3Cu);  // 005BE819 push 0x808D3C
    c.ecx = c.esp + 0x14u;  // 005BE81E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005BE827);  // 005BE822 call 0x0011EB50
    Push(c, 0x0u);  // 005BE827 push 0x00
    Push(c, 0x0u);  // 005BE829 push 0x00
    Push(c, 0x0u);  // 005BE82B push 0x00
    c.eax = c.esp + 0x1Cu;  // 005BE82D lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005BE831 push eax
    Push(c, c.esi);  // 005BE832 push esi
    W32(c.esp + 0x48u, c.edi);  // 005BE833 mov [esp+0x48], edi
    CallAt(c, R32(0x9221DCu), 0x005BE83D);  // 005BE837 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BE83D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005BE840 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.ebp);  // 005BE844 mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x005BE84D);  // 005BE848 call 0x0011D640
    goto loc_005BE770;  // 005BE84D jmp 0x005BE770
}

// BroLvl_gela_EndOnString_RandomFloat_stop_tracers_5BEE60 (005BEE60): calls Scr_EndOnString ("stop tracers"), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_PlaySound ("tracer_flak_distant"), the script interface's Scr_RandomFloatRange, Scr_Wait; in an SEH frame, its script strings released (the same code as BroLvl_gela_EndOnString_RandomFloat_stop_tracers, 0x005BB1D0, of GELA)
void BroLvl_gela_EndOnString_RandomFloat_stop_tracers_5BEE60(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005BEE60 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005BEE66 push 0xFFFFFFFF
    Push(c, 0x34F099u);  // 005BEE68 push 0x34F099
    Push(c, c.eax);  // 005BEE6D push eax
    c.eax = R32(0x921EBCu);  // 005BEE6E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005BEE73 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005BEE7A sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 005BEE7F push esi
    if (ua != 0) {  // 005BEE80 jz 0x005BEE87
        c.eax = c.eax + 0x4u;  // 005BEE82 add eax, 0x04
        goto loc_005BEE89;  // 005BEE85 jmp 0x005BEE89
    }
    c.eax = 0u;  // 005BEE87 xor eax, eax
loc_005BEE89:
    c.eax = R32(c.eax);  // 005BEE89 mov eax, [eax]
    Push(c, 0x808B08u);  // 005BEE8B push 0x808B08
    Push(c, c.ecx);  // 005BEE90 push ecx
    c.ecx = c.esp;  // 005BEE91 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005BEE93 mov [esp+0x10], esp
    W32(c.ecx, c.eax);  // 005BEE97 mov [ecx], eax
    CallAt(c, 0x0011D930, 0x005BEE9E);  // 005BEE99 call 0x0011D930
    Push(c, 0x3FC00000u);  // 005BEE9E push 0x3FC00000
    CallAt(c, R32(0x922230u), 0x005BEEA9);  // 005BEEA3 call [0x00922230]
    FstpF(c, c.esp + 0x8u);  // 005BEEA9 fstp [esp+0x08]
    c.esp = c.esp + 0x8u;  // 005BEEAD add esp, 0x08
    CallAt(c, 0x0011E4F0, 0x005BEEB5);  // 005BEEB0 call 0x0011E4F0
    c.esi = R32(c.esp + 0x20u);  // 005BEEB5 mov esi, [esp+0x20]
loc_005BEEB9:
    c.esp = c.esp + 0x4u;  // 005BEEB9 add esp, 0x04
    Push(c, 0x7F7E30u);  // 005BEEBC push 0x7F7E30
    c.ecx = c.esp + 0x8u;  // 005BEEC1 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005BEECA);  // 005BEEC5 call 0x0011EB50
    Push(c, 0x0u);  // 005BEECA push 0x00
    Push(c, 0x0u);  // 005BEECC push 0x00
    Push(c, 0x0u);  // 005BEECE push 0x00
    c.ecx = c.esp + 0x10u;  // 005BEED0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005BEED4 push ecx
    Push(c, c.esi);  // 005BEED5 push esi
    W32(c.esp + 0x28u, 0x0u);  // 005BEED6 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221DCu), 0x005BEEE4);  // 005BEEDE call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BEEE4 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005BEEE7 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005BEEEB mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BEEF8);  // 005BEEF3 call 0x0011D640
    Push(c, 0x40A00000u);  // 005BEEF8 push 0x40A00000
    Push(c, 0x40200000u);  // 005BEEFD push 0x40200000
    CallAt(c, R32(0x922238u), 0x005BEF08);  // 005BEF02 call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 005BEF08 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 005BEF0C add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x005BEF14);  // 005BEF0F call 0x0011E4F0
    goto loc_005BEEB9;  // 005BEF14 jmp 0x005BEEB9
}

// BroLvl_gela_FireALoop (005BEFB0): calls Scr_EndOnString ("fire_A_stop"), the script interface's GScr_PlaySound ("mf_star_10_30_w"), the script interface's GScr_PlaySound ("thompson_fire"), Scr_WaitTill; in an SEH frame, its script strings released
void BroLvl_gela_FireALoop(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BEFB0 push 0xFFFFFFFF
    Push(c, 0x34F0B3u);  // 005BEFB2 push 0x34F0B3
    c.eax = R32(c.fs_base);  // 005BEFB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BEFBD push eax
    W32(c.fs_base, c.esp);  // 005BEFBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005BEFC5 sub esp, 0x08
    Push(c, c.ebx);  // 005BEFC8 push ebx
    Push(c, c.esi);  // 005BEFC9 push esi
    Push(c, c.edi);  // 005BEFCA push edi
    Push(c, 0x808E18u);  // 005BEFCB push 0x808E18
    Push(c, c.ecx);  // 005BEFD0 push ecx
    c.ecx = R32(0x921EBCu);  // 005BEFD1 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x864u);  // 005BEFD7 mov edx, [ecx+0x864]
    c.eax = c.esp;  // 005BEFDD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005BEFDF mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 005BEFE3 mov [eax], edx
    CallAt(c, 0x0011D930, 0x005BEFEA);  // 005BEFE5 call 0x0011D930
    c.esi = R32(c.esp + 0x2Cu);  // 005BEFEA mov esi, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 005BEFEE add esp, 0x08
    c.edi = 0x4FC2CD46u;  // 005BEFF1 mov edi, 0x4FC2CD46
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005BEFF6 or ebx, 0xFFFFFFFF
    c.esp = c.esp;  // 005BEFF9 lea esp, [esp]
loc_005BF000:
    Push(c, 0x808CD8u);  // 005BF000 push 0x808CD8
    c.ecx = c.esp + 0x28u;  // 005BF005 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005BF00E);  // 005BF009 call 0x0011EB50
    Push(c, 0x0u);  // 005BF00E push 0x00
    Push(c, 0x0u);  // 005BF010 push 0x00
    Push(c, 0x0u);  // 005BF012 push 0x00
    c.eax = c.esp + 0x30u;  // 005BF014 lea eax, [esp+0x30]
    Push(c, c.eax);  // 005BF018 push eax
    Push(c, c.esi);  // 005BF019 push esi
    W32(c.esp + 0x30u, 0x0u);  // 005BF01A mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221DCu), 0x005BF028);  // 005BF022 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BF028 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 005BF02B lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.ebx);  // 005BF02F mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x005BF038);  // 005BF033 call 0x0011D640
    Push(c, 0x808E08u);  // 005BF038 push 0x808E08
    c.ecx = c.esp + 0x10u;  // 005BF03D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005BF046);  // 005BF041 call 0x0011EB50
    Push(c, 0x0u);  // 005BF046 push 0x00
    Push(c, 0x0u);  // 005BF048 push 0x00
    Push(c, 0x4FC2CD46u);  // 005BF04A push 0x4FC2CD46
    c.ecx = c.esp + 0x18u;  // 005BF04F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005BF053 push ecx
    Push(c, c.esi);  // 005BF054 push esi
    W32(c.esp + 0x30u, 0x1u);  // 005BF055 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221DCu), 0x005BF063);  // 005BF05D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BF063 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005BF066 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.ebx);  // 005BF06A mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x005BF073);  // 005BF06E call 0x0011D640
    Push(c, c.edi);  // 005BF073 push edi
    Push(c, c.ecx);  // 005BF074 push ecx
    c.eax = c.esp;  // 005BF075 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005BF077 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 005BF07B mov [eax], esi
    CallAt(c, 0x0011E570, 0x005BF082);  // 005BF07D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005BF082 add esp, 0x08
    goto loc_005BF000;  // 005BF085 jmp 0x005BF000
}

// BroLvl_gela_PlaySoundWithNotify_WaitTill_BAN_BLO_Thatshowwedoiti (005BF5B0): calls the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_Thatshowwedoiti"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_MVT_02_HustleItUp"); in an SEH frame, its script strings released
void BroLvl_gela_PlaySoundWithNotify_WaitTill_BAN_BLO_Thatshowwedoiti(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BF5B0 push 0xFFFFFFFF
    Push(c, 0x34F15Fu);  // 005BF5B2 push 0x34F15F
    c.eax = R32(c.fs_base);  // 005BF5B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BF5BD push eax
    W32(c.fs_base, c.esp);  // 005BF5BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005BF5C5 sub esp, 0x08
    Push(c, 0x808EB0u);  // 005BF5C8 push 0x808EB0
    c.ecx = c.esp + 0x4u;  // 005BF5CD lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x005BF5D6);  // 005BF5D1 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005BF5D6 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x848u);  // 005BF5DB mov eax, [eax+0x848]
    Push(c, 0x0u);  // 005BF5E1 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005BF5E3 push 0x9BCFE79F
    c.ecx = c.esp + 0x8u;  // 005BF5E8 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005BF5EC push ecx
    Push(c, c.eax);  // 005BF5ED push eax
    W32(c.esp + 0x20u, 0x0u);  // 005BF5EE mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x005BF5FC);  // 005BF5F6 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005BF5FC add esp, 0x10
    c.ecx = c.esp;  // 005BF5FF lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005BF602 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BF60F);  // 005BF60A call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005BF60F mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005BF615 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005BF61A push eax
    Push(c, c.ecx);  // 005BF61B push ecx
    c.ecx = R32(c.edx + 0x848u);  // 005BF61C mov ecx, [edx+0x848]
    c.eax = c.esp;  // 005BF622 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005BF624 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 005BF628 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005BF62F);  // 005BF62A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005BF62F add esp, 0x08
    Push(c, 0x80889Cu);  // 005BF632 push 0x80889C
    c.ecx = c.esp + 0x8u;  // 005BF637 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005BF640);  // 005BF63B call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005BF640 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005BF646 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005BF64C push 0x00
    Push(c, 0x9BCFE79Fu);  // 005BF64E push 0x9BCFE79F
    c.ecx = c.esp + 0xCu;  // 005BF653 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005BF657 push ecx
    Push(c, c.eax);  // 005BF658 push eax
    W32(c.esp + 0x20u, 0x1u);  // 005BF659 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x92220Cu), 0x005BF667);  // 005BF661 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005BF667 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005BF66A lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005BF66E mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BF67B);  // 005BF676 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005BF67B mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 005BF67F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 005BF686 add esp, 0x14
    return Ret(c);  // 005BF689 ret
}

// BroLvl_gela_ScrWait_NotifyName_ScrEnt_GetScriptNoteworthy_trigger (005C0030): calls ScrWait_NotifyName ("trigger"), ScrCall_ScrEnt_GetScriptNoteworthy (2 times), Scr_Wait ("delete"), the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_gela_ScrWait_NotifyName_ScrEnt_GetScriptNoteworthy_trigger(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005C0030 push 0xFFFFFFFF
    Push(c, 0x34F217u);  // 005C0032 push 0x34F217
    c.eax = R32(c.fs_base);  // 005C0037 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C003D push eax
    W32(c.fs_base, c.esp);  // 005C003E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005C0045 sub esp, 0x08
    Push(c, c.ebx);  // 005C0048 push ebx
    Push(c, c.esi);  // 005C0049 push esi
    c.esi = R32(c.esp + 0x20u);  // 005C004A mov esi, [esp+0x20]
    Push(c, 0x83AA58u);  // 005C004E push 0x83AA58
    Push(c, c.ecx);  // 005C0053 push ecx
    c.eax = c.esp;  // 005C0054 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005C0056 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 005C005A mov [eax], esi
    CallAt(c, 0x0011E750, 0x005C0061);  // 005C005C call 0x0011E750
    c.esp = c.esp + 0x8u;  // 005C0061 add esp, 0x08
    c.eax = c.esp + 0x8u;  // 005C0064 lea eax, [esp+0x08]
    Push(c, c.eax);  // 005C0068 push eax
    c.ecx = c.esp + 0x24u;  // 005C0069 lea ecx, [esp+0x24]
    CallAt(c, 0x0011A0D0, 0x005C0072);  // 005C006D call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x8u;  // 005C0075 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 005C0079 setnz bl
    CallAt(c, 0x0011D640, 0x005C0081);  // 005C007C call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_005C00D4;  // 005C0083 jz 0x005C00D4
    c.ecx = c.esp + 0xCu;  // 005C0085 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C0089 push ecx
    c.ecx = c.esp + 0x24u;  // 005C008A lea ecx, [esp+0x24]
    CallAt(c, 0x0011A0D0, 0x005C0093);  // 005C008E call 0x0011A0D0
    Push(c, 0x7F513Cu);  // 005C0093 push 0x7F513C
    Push(c, c.eax);  // 005C0098 push eax
    W32(c.esp + 0x20u, 0x0u);  // 005C0099 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D7C0, 0x005C00A6);  // 005C00A1 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005C00A6 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005C00A9 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005C00AD mov bl, al
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005C00AF mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C00BC);  // 005C00B7 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_005C00D4;  // 005C00BE jz 0x005C00D4
    Push(c, 0x3F800000u);  // 005C00C0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005C00CA);  // 005C00C5 call 0x0011E4F0
    Push(c, c.esi);  // 005C00CA push esi
    CallAt(c, R32(0x922540u), 0x005C00D1);  // 005C00CB call [0x00922540]
    c.esp = c.esp + 0x8u;  // 005C00D1 add esp, 0x08
loc_005C00D4:
    c.ecx = R32(c.esp + 0x10u);  // 005C00D4 mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 005C00D8 pop esi
    W32(c.fs_base, c.ecx);  // 005C00D9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005C00E0 pop ebx
    c.esp = c.esp + 0x14u;  // 005C00E1 add esp, 0x14
    return Ret(c);  // 005C00E4 ret
}

// BroLvl_gela_EndOnString_RandomInt_stop_searchlights_5C0D90 (005C0D90): calls Scr_EndOnString ("stop searchlights"), the script interface's Scr_RandomInt, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_RotateTo, Scr_Wait, the script interface's GScr_RotateTo, Scr_Wait (the same code as BroLvl_gela_EndOnString_RandomInt_stop_searchlights, 0x005BB010, of GELA)
void BroLvl_gela_EndOnString_RandomInt_stop_searchlights_5C0D90(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921EBCu);  // 005C0D90 mov eax, [0x00921EBC]
    c.esp = c.esp - 0x18u;  // 005C0D95 sub esp, 0x18
    ua = c.eax;
    Push(c, c.esi);  // 005C0D9A push esi
    Push(c, c.edi);  // 005C0D9B push edi
    if (ua != 0) {  // 005C0D9C jz 0x005C0DA3
        c.ecx = c.eax + 0x4u;  // 005C0D9E lea ecx, [eax+0x04]
        goto loc_005C0DA5;  // 005C0DA1 jmp 0x005C0DA5
    }
    c.ecx = 0u;  // 005C0DA3 xor ecx, ecx
loc_005C0DA5:
    Push(c, 0x808AF4u);  // 005C0DA5 push 0x808AF4
    Push(c, c.ecx);  // 005C0DAA push ecx
    c.ecx = R32(c.ecx);  // 005C0DAB mov ecx, [ecx]
    c.eax = c.esp;  // 005C0DAD mov eax, esp
    W32(c.eax, c.ecx);  // 005C0DAF mov [eax], ecx
    CallAt(c, 0x0011D930, 0x005C0DB6);  // 005C0DB1 call 0x0011D930
    Push(c, 0x2u);  // 005C0DB6 push 0x02
    CallAt(c, R32(0x92222Cu), 0x005C0DBE);  // 005C0DB8 call [0x0092222C]
    Push(c, 0x40400000u);  // 005C0DBE push 0x40400000
    c.esi = c.eax;  // 005C0DC3 mov esi, eax
    CallAt(c, R32(0x922230u), 0x005C0DCB);  // 005C0DC5 call [0x00922230]
    FstpF(c, c.esp + 0xCu);  // 005C0DCB fstp [esp+0x0C]
    c.esp = c.esp + 0xCu;  // 005C0DCF add esp, 0x0C
    CallAt(c, 0x0011E4F0, 0x005C0DD7);  // 005C0DD2 call 0x0011E4F0
    c.edi = R32(c.esp + 0x28u);  // 005C0DD7 mov edi, [esp+0x28]
loc_005C0DDB:
    c.esp = c.esp + 0x4u;  // 005C0DDB add esp, 0x04
    ua = c.esi;
    Push(c, 0x40400000u);  // 005C0DE0 push 0x40400000
    Push(c, 0x40400000u);  // 005C0DE5 push 0x40400000
    Push(c, 0x41000000u);  // 005C0DEA push 0x41000000
    if (ua == 0) {  // 005C0DEF jnz 0x005C0E2E
        LoadSS(c, 0, R32(0x808AF0u));  // 005C0DF1 movss xmm0, dword ptr [0x00808AF0]
        c.edx = c.esp + 0x14u;  // 005C0DF9 lea edx, [esp+0x14]
        Push(c, c.edx);  // 005C0DFD push edx
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005C0DFE movss [esp+0x18], xmm0
        c.xmm[0] = X86Xmm{};  // 005C0E04 xorps xmm0, xmm0
        Push(c, c.edi);  // 005C0E07 push edi
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005C0E08 movss [esp+0x20], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005C0E0E movss [esp+0x24], xmm0
        CallAt(c, R32(0x9227A8u), 0x005C0E1A);  // 005C0E14 call [0x009227A8]
        c.esp = c.esp + 0x14u;  // 005C0E1A add esp, 0x14
        Push(c, 0x41040000u);  // 005C0E1D push 0x41040000
        c.esi = 0x1u;  // 005C0E22 mov esi, 0x01
        CallAt(c, 0x0011E4F0, 0x005C0E2C);  // 005C0E27 call 0x0011E4F0
        goto loc_005C0DDB;  // 005C0E2C jmp 0x005C0DDB
    }
    LoadSS(c, 0, R32(0x83F09Cu));  // 005C0E2E movss xmm0, dword ptr [0x0083F09C]
    c.eax = c.esp + 0x20u;  // 005C0E36 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005C0E3A push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005C0E3B movss [esp+0x24], xmm0
    c.xmm[0] = X86Xmm{};  // 005C0E41 xorps xmm0, xmm0
    Push(c, c.edi);  // 005C0E44 push edi
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005C0E45 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005C0E4B movss [esp+0x30], xmm0
    CallAt(c, R32(0x9227A8u), 0x005C0E57);  // 005C0E51 call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 005C0E57 add esp, 0x14
    Push(c, 0x41040000u);  // 005C0E5A push 0x41040000
    c.esi = 0u;  // 005C0E5F xor esi, esi
    CallAt(c, 0x0011E4F0, 0x005C0E66);  // 005C0E61 call 0x0011E4F0
    goto loc_005C0DDB;  // 005C0E66 jmp 0x005C0DDB
}

// BroLvl_gela_EndOnString_RandomFloat_stop_tracers_5C0F50 (005C0F50): calls Scr_EndOnString ("stop tracers"), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_PlaySound ("tracer_flak_distant"), the script interface's Scr_RandomFloatRange, Scr_Wait; in an SEH frame, its script strings released (the same code as BroLvl_gela_EndOnString_RandomFloat_stop_tracers, 0x005BB1D0, of GELA)
void BroLvl_gela_EndOnString_RandomFloat_stop_tracers_5C0F50(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005C0F50 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005C0F56 push 0xFFFFFFFF
    Push(c, 0x34F327u);  // 005C0F58 push 0x34F327
    Push(c, c.eax);  // 005C0F5D push eax
    c.eax = R32(0x921EBCu);  // 005C0F5E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005C0F63 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005C0F6A sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 005C0F6F push esi
    if (ua != 0) {  // 005C0F70 jz 0x005C0F77
        c.eax = c.eax + 0x4u;  // 005C0F72 add eax, 0x04
        goto loc_005C0F79;  // 005C0F75 jmp 0x005C0F79
    }
    c.eax = 0u;  // 005C0F77 xor eax, eax
loc_005C0F79:
    c.eax = R32(c.eax);  // 005C0F79 mov eax, [eax]
    Push(c, 0x808B08u);  // 005C0F7B push 0x808B08
    Push(c, c.ecx);  // 005C0F80 push ecx
    c.ecx = c.esp;  // 005C0F81 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005C0F83 mov [esp+0x10], esp
    W32(c.ecx, c.eax);  // 005C0F87 mov [ecx], eax
    CallAt(c, 0x0011D930, 0x005C0F8E);  // 005C0F89 call 0x0011D930
    Push(c, 0x3FC00000u);  // 005C0F8E push 0x3FC00000
    CallAt(c, R32(0x922230u), 0x005C0F99);  // 005C0F93 call [0x00922230]
    FstpF(c, c.esp + 0x8u);  // 005C0F99 fstp [esp+0x08]
    c.esp = c.esp + 0x8u;  // 005C0F9D add esp, 0x08
    CallAt(c, 0x0011E4F0, 0x005C0FA5);  // 005C0FA0 call 0x0011E4F0
    c.esi = R32(c.esp + 0x20u);  // 005C0FA5 mov esi, [esp+0x20]
loc_005C0FA9:
    c.esp = c.esp + 0x4u;  // 005C0FA9 add esp, 0x04
    Push(c, 0x7F7E30u);  // 005C0FAC push 0x7F7E30
    c.ecx = c.esp + 0x8u;  // 005C0FB1 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C0FBA);  // 005C0FB5 call 0x0011EB50
    Push(c, 0x0u);  // 005C0FBA push 0x00
    Push(c, 0x0u);  // 005C0FBC push 0x00
    Push(c, 0x0u);  // 005C0FBE push 0x00
    c.ecx = c.esp + 0x10u;  // 005C0FC0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005C0FC4 push ecx
    Push(c, c.esi);  // 005C0FC5 push esi
    W32(c.esp + 0x28u, 0x0u);  // 005C0FC6 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221DCu), 0x005C0FD4);  // 005C0FCE call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005C0FD4 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005C0FD7 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005C0FDB mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C0FE8);  // 005C0FE3 call 0x0011D640
    Push(c, 0x40A00000u);  // 005C0FE8 push 0x40A00000
    Push(c, 0x40200000u);  // 005C0FED push 0x40200000
    CallAt(c, R32(0x922238u), 0x005C0FF8);  // 005C0FF2 call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 005C0FF8 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 005C0FFC add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x005C1004);  // 005C0FFF call 0x0011E4F0
    goto loc_005C0FA9;  // 005C1004 jmp 0x005C0FA9
}

// BroLvl_gela_WaitTriggerOff_Wait_trig_evnt10_StreetA_2 (005C51F0): calls BroLvl_gela_WaitTriggerOff ("trig_evnt10_StreetA_2"), Scr_Wait, BroLvl_gela_DelayedTriggerOff ("trig_evnt10_kcheck1030"), ScrCall_SendGameMessageBoldCStr_LIBEATOR ("Sarge - Secure the house."), BroLvl_gela_SetFriendlyChain, BroLvl_gela_WaitTriggerOff ("trig_evnt10_HouseA_1"), BroLvl_gela_SetFriendlyChain, BroLvl_gela_WaitTriggerOff ("trig_evnt10_HouseA_2"), ScrCall_SendGameMessageBoldCStr_GELA ("<Squadmate> - Building across the street! Look out!"), Scr_Wait, BroLvl_gela_DelayedTriggerOff ("trig_evnt10_kcheck1035"), ScrCall_SendGameMessageBoldCStr_GELA ("Sarge - Through the window! Get in the next building!"), BroLvl_gela_SetFriendlyChain
void BroLvl_gela_WaitTriggerOff_Wait_trig_evnt10_StreetA_2(X86Context& c) {
    Push(c, c.ecx);  // 005C51F0 push ecx
    Push(c, c.ecx);  // 005C51F1 push ecx
    c.ecx = c.esp;  // 005C51F2 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C51F4 mov [esp+0x04], esp
    Push(c, 0x809AD8u);  // 005C51F8 push 0x809AD8
    CallAt(c, 0x0011EB50, 0x005C5202);  // 005C51FD call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005C5207);  // 005C5202 call 0x005BD600
    Push(c, 0x3DCCCCCDu);  // 005C5207 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005C5211);  // 005C520C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C5211 add esp, 0x04
    c.ecx = c.esp;  // 005C5214 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C5216 mov [esp+0x04], esp
    Push(c, 0x809AC0u);  // 005C521A push 0x809AC0
    CallAt(c, 0x0011EB50, 0x005C5224);  // 005C521F call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005C5229);  // 005C5224 call 0x005C30F0
    Push(c, 0x809AA4u);  // 005C5229 push 0x809AA4
    CallAt(c, 0x005B45B0, 0x005C5233);  // 005C522E call 0x005B45B0
    c.esp = c.esp + 0x4u;  // 005C5233 add esp, 0x04
    c.ecx = c.esp;  // 005C5236 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C5238 mov [esp+0x04], esp
    Push(c, 0x809A9Cu);  // 005C523C push 0x809A9C
    CallAt(c, 0x0011EB50, 0x005C5246);  // 005C5241 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C524B);  // 005C5246 call 0x005BD570
    c.ecx = c.esp;  // 005C524B mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C524D mov [esp+0x04], esp
    Push(c, 0x809A84u);  // 005C5251 push 0x809A84
    CallAt(c, 0x0011EB50, 0x005C525B);  // 005C5256 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005C5260);  // 005C525B call 0x005BD600
    c.ecx = c.esp;  // 005C5260 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C5262 mov [esp+0x04], esp
    Push(c, 0x809A7Cu);  // 005C5266 push 0x809A7C
    CallAt(c, 0x0011EB50, 0x005C5270);  // 005C526B call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C5275);  // 005C5270 call 0x005BD570
    c.ecx = c.esp;  // 005C5275 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C5277 mov [esp+0x04], esp
    Push(c, 0x809A64u);  // 005C527B push 0x809A64
    CallAt(c, 0x0011EB50, 0x005C5285);  // 005C5280 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005C528A);  // 005C5285 call 0x005BD600
    Push(c, 0x809A30u);  // 005C528A push 0x809A30
    CallAt(c, 0x006025B0, 0x005C5294);  // 005C528F call 0x006025B0
    Push(c, 0x3DCCCCCDu);  // 005C5294 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005C529E);  // 005C5299 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 005C529E add esp, 0x08
    c.ecx = c.esp;  // 005C52A1 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C52A3 mov [esp+0x04], esp
    Push(c, 0x809A18u);  // 005C52A7 push 0x809A18
    CallAt(c, 0x0011EB50, 0x005C52B1);  // 005C52AC call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005C52B6);  // 005C52B1 call 0x005C30F0
    Push(c, 0x8099E0u);  // 005C52B6 push 0x8099E0
    CallAt(c, 0x006025B0, 0x005C52C0);  // 005C52BB call 0x006025B0
    c.esp = c.esp + 0x4u;  // 005C52C0 add esp, 0x04
    c.ecx = c.esp;  // 005C52C3 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C52C5 mov [esp+0x04], esp
    Push(c, 0x8099D8u);  // 005C52C9 push 0x8099D8
    CallAt(c, 0x0011EB50, 0x005C52D3);  // 005C52CE call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C52D8);  // 005C52D3 call 0x005BD570
    c.esp = c.esp + 0x8u;  // 005C52D8 add esp, 0x08
    return Ret(c);  // 005C52DB ret
}

// Scr_StartThread_ent_GELA_5 (005CF800): calls the script interface's GScr_GetEntArray ("parker"), the script interface's GScr_ForceSpawn, Scr_WaitFrames, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_SetGoalEntity; threads of BroScr_MagicBulletShieldDefault; in an SEH frame, its script strings released
void Scr_StartThread_ent_GELA_5(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005CF800 push 0xFFFFFFFF
    Push(c, 0x3501EBu);  // 005CF802 push 0x3501EB
    c.eax = R32(c.fs_base);  // 005CF807 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005CF80D push eax
    W32(c.fs_base, c.esp);  // 005CF80E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005CF815 push ecx
    Push(c, c.esi);  // 005CF816 push esi
    Push(c, 0x80AF54u);  // 005CF817 push 0x80AF54
    c.ecx = c.esp + 0x8u;  // 005CF81C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005CF825);  // 005CF820 call 0x0011EB50
    Push(c, 0x0u);  // 005CF825 push 0x00
    Push(c, 0x0u);  // 005CF827 push 0x00
    Push(c, 0x0u);  // 005CF829 push 0x00
    c.eax = c.esp + 0x10u;  // 005CF82B lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 005CF82F push 0xD786B4C
    Push(c, c.eax);  // 005CF834 push eax
    W32(c.esp + 0x24u, 0x0u);  // 005CF835 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x005CF843);  // 005CF83D call [0x009221C4]
    Push(c, 0x0u);  // 005CF843 push 0x00
    Push(c, c.eax);  // 005CF845 push eax
    CallAt(c, R32(0x922520u), 0x005CF84C);  // 005CF846 call [0x00922520]
    c.ecx = R32(0x921EBCu);  // 005CF84C mov ecx, [0x00921EBC]
    W32(c.ecx + 0x88Cu, c.eax);  // 005CF852 mov [ecx+0x88C], eax
    c.esp = c.esp + 0x1Cu;  // 005CF858 add esp, 0x1C
    c.ecx = c.esp + 0x4u;  // 005CF85B lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005CF85F mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005CF86C);  // 005CF867 call 0x0011D640
    Push(c, 0x0u);  // 005CF86C push 0x00
    CallAt(c, 0x0011E540, 0x005CF873);  // 005CF86E call 0x0011E540
    c.edx = R32(0x921EBCu);  // 005CF873 mov edx, [0x00921EBC]
    c.esi = R32(c.edx + 0x88Cu);  // 005CF879 mov esi, [edx+0x88C]
    Push(c, 0xCu);  // 005CF87F push 0x0C
    CallAt(c, R32(0x922928u), 0x005CF887);  // 005CF881 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005CF887 add esp, 0x08
    if (c.eax != 0) {  // 005CF88C jz 0x005CF8A0
        W32(c.eax, 0x7F5BA0u);  // 005CF88E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 005CF894 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.esi);  // 005CF89B mov [eax+0x08], esi
        goto loc_005CF8A2;  // 005CF89E jmp 0x005CF8A2
    }
    c.eax = 0u;  // 005CF8A0 xor eax, eax
loc_005CF8A2:
    Push(c, 0x0u);  // 005CF8A2 push 0x00
    Push(c, c.eax);  // 005CF8A4 push eax
    Push(c, c.esi);  // 005CF8A5 push esi
    Push(c, 0x0u);  // 005CF8A6 push 0x00
    Push(c, 0x0u);  // 005CF8A8 push 0x00
    Push(c, 0x0u);  // 005CF8AA push 0x00
    CallAt(c, R32(0x92216Cu), 0x005CF8B2);  // 005CF8AC call [0x0092216C]
    c.eax = R32(0x921ED0u);  // 005CF8B2 mov eax, [0x00921ED0]
    c.ecx = R32(0x921EBCu);  // 005CF8B7 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x88Cu);  // 005CF8BD mov edx, [ecx+0x88C]
    Push(c, c.eax);  // 005CF8C3 push eax
    Push(c, c.edx);  // 005CF8C4 push edx
    CallAt(c, R32(0x92268Cu), 0x005CF8CB);  // 005CF8C5 call [0x0092268C]
    c.ecx = R32(c.esp + 0x28u);  // 005CF8CB mov ecx, [esp+0x28]
    c.esp = c.esp + 0x20u;  // 005CF8CF add esp, 0x20
    c.esi = Pop(c);  // 005CF8D2 pop esi
    W32(c.fs_base, c.ecx);  // 005CF8D3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005CF8DA add esp, 0x10
    return Ret(c);  // 005CF8DD ret
}

// BroLvl_gela_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270 (005D5740): calls DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, 0x5C7850, Scr_Free; sets to 1 the bytes +0x28, +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005D5740 push 0xFFFFFFFF
    Push(c, 0x350975u);  // 005D5742 push 0x350975
    c.eax = R32(c.fs_base);  // 005D5747 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D574D push eax
    W32(c.fs_base, c.esp);  // 005D574E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005D5755 sub esp, 0x10
    Push(c, c.ebx);  // 005D5758 push ebx
    Push(c, c.esi);  // 005D5759 push esi
    c.ebx = 0u;  // 005D575A xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 005D575C mov [esp+0x20], ebx
    W32(c.esp + 0xCu, c.ebx);  // 005D5760 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 005D5764 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 005D5768 mov [esp+0x14], ebx
    Push(c, 0x4u);  // 005D576C push 0x04
    Push(c, 0x1u);  // 005D576E push 0x01
    c.ecx = c.esp + 0x14u;  // 005D5770 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 005D5774 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x00015A90, 0x005D577E);  // 005D5779 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 005D577E mov eax, [esp+0x2C]
    c.esi = R32(c.esp + 0xCu);  // 005D5782 mov esi, [esp+0x0C]
    c.esp = c.esp - 0xCu;  // 005D5786 sub esp, 0x0C
    c.ecx = c.esp;  // 005D5789 mov ecx, esp
    W32(c.esi, c.eax);  // 005D578B mov [esi], eax
    c.edx = c.esp + 0x18u;  // 005D578D lea edx, [esp+0x18]
    W32(c.esp + 0x38u, c.esp);  // 005D5791 mov [esp+0x38], esp
    Push(c, c.edx);  // 005D5795 push edx
    W32(c.ecx, c.ebx);  // 005D5796 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 005D5798 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 005D579B mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x005D57A3);  // 005D579E call 0x0045C270
    c.eax = R32(0x922EB4u);  // 005D57A3 mov eax, [0x00922EB4]
    Push(c, c.eax);  // 005D57A8 push eax
    Push(c, c.ecx);  // 005D57A9 push ecx
    c.edx = c.esp + 0x3Cu;  // 005D57AA lea edx, [esp+0x3C]
    c.ecx = c.esp;  // 005D57AE mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D57B0 mov [esp+0x1C], esp
    Push(c, c.edx);  // 005D57B4 push edx
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 005D57B5 mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D5E0, 0x005D57BF);  // 005D57BA call 0x0011D5E0
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 005D57BF mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x005C7850, 0x005D57C9);  // 005D57C4 call 0x005C7850
    Push(c, c.esi);  // 005D57C9 push esi
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005D57CA mov byte ptr [esp+0x38], bl
    CallAt(c, 0x002F5E10, 0x005D57D3);  // 005D57CE call 0x002F5E10
    c.esp = c.esp + 0x18u;  // 005D57D3 add esp, 0x18
    c.ecx = c.esp + 0x28u;  // 005D57D6 lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 005D57DA mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005D57E7);  // 005D57E2 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 005D57E7 mov ecx, [esp+0x18]
    c.esi = Pop(c);  // 005D57EB pop esi
    W32(c.fs_base, c.ecx);  // 005D57EC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D57F3 pop ebx
    c.esp = c.esp + 0x1Cu;  // 005D57F4 add esp, 0x1C
    return Ret(c);  // 005D57F7 ret
}

// BroLvl_gela_Call (005DBFA0): calls 0x5D09E0; in an SEH frame, its script strings released
void BroLvl_gela_Call(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005DBFA0 push 0xFFFFFFFF
    Push(c, 0x351036u);  // 005DBFA2 push 0x351036
    c.eax = R32(c.fs_base);  // 005DBFA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DBFAD push eax
    W32(c.fs_base, c.esp);  // 005DBFAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005DBFB5 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 005DBFB6 movss xmm0, dword ptr [0x00922EAC]
    c.edx = R32(c.esp + 0x28u);  // 005DBFBE mov edx, [esp+0x28]
    c.eax = 0u;  // 005DBFC2 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005DBFC4 mov al, byte ptr [0x00922ED0]
    W32(c.esp, c.xmm[0].u[0]);  // 005DBFC9 movss [esp], xmm0
    c.ecx = R32(c.esp);  // 005DBFCE mov ecx, [esp]
    W32(c.esp + 0xCu, 0x0u);  // 005DBFD1 mov dword ptr [esp+0x0C], 0x00
    Push(c, c.eax);  // 005DBFD9 push eax
    Push(c, c.ecx);  // 005DBFDA push ecx
    Push(c, c.ecx);  // 005DBFDB push ecx
    c.eax = c.esp;  // 005DBFDC mov eax, esp
    W32(c.eax, c.edx);  // 005DBFDE mov [eax], edx
    c.eax = R32(c.esp + 0x30u);  // 005DBFE0 mov eax, [esp+0x30]
    W32(c.esp + 0xCu, c.esp);  // 005DBFE4 mov [esp+0x0C], esp
    Push(c, c.eax);  // 005DBFE8 push eax
    Push(c, c.ecx);  // 005DBFE9 push ecx
    c.edx = c.esp + 0x34u;  // 005DBFEA lea edx, [esp+0x34]
    c.ecx = c.esp;  // 005DBFEE mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 005DBFF0 mov [esp+0x3C], esp
    Push(c, c.edx);  // 005DBFF4 push edx
    CallAt(c, 0x0011D5E0, 0x005DBFFA);  // 005DBFF5 call 0x0011D5E0
    c.eax = R32(c.esp + 0x30u);  // 005DBFFA mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x28u);  // 005DBFFE mov edx, [esp+0x28]
    Push(c, c.eax);  // 005DC002 push eax
    Push(c, c.ecx);  // 005DC003 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 005DC004 mov ecx, [esp+0x34]
    c.eax = c.esp;  // 005DC008 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 005DC00A mov [esp+0x44], esp
    Push(c, c.ecx);  // 005DC00E push ecx
    W32(c.eax, c.ecx);  // 005DC00F mov [eax], ecx
    c.eax = c.esp;  // 005DC011 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005DC013 mov [esp+0x48], esp
    W32(c.eax, c.edx);  // 005DC017 mov [eax], edx
    CallAt(c, 0x005D09E0, 0x005DC01E);  // 005DC019 call 0x005D09E0
    c.esp = c.esp + 0x20u;  // 005DC01E add esp, 0x20
    c.ecx = c.esp + 0x20u;  // 005DC021 lea ecx, [esp+0x20]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 005DC025 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005DC032);  // 005DC02D call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 005DC032 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005DC036 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005DC03D add esp, 0x10
    return Ret(c);  // 005DC040 ret
}

// BroLvl_gela_KickDoor_5DD960 (005DD960): calls BroLvl_gela_KickDoor; sets to 1 the byte +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_KickDoor_5DD960(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005DD960 push 0xFFFFFFFF
    Push(c, 0x35117Au);  // 005DD962 push 0x35117A
    c.eax = R32(c.fs_base);  // 005DD967 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DD96D push eax
    W32(c.fs_base, c.esp);  // 005DD96E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005DD975 sub esp, 0x08
    c.eax = 0x1u;  // 005DD978 mov eax, 0x01
    Push(c, c.eax);  // 005DD97D push eax
    Push(c, c.ecx);  // 005DD97E push ecx
    c.ecx = c.esp;  // 005DD97F mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005DD981 mov [esp+0x08], esp
    Push(c, 0x0u);  // 005DD985 push 0x00
    W32(c.esp + 0x1Cu, 0x1u);  // 005DD987 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5D0, 0x005DD994);  // 005DD98F call 0x0011D5D0
    c.edx = R32(c.esp + 0x30u);  // 005DD994 mov edx, [esp+0x30]
    Push(c, c.ecx);  // 005DD998 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 005DD999 mov ecx, [esp+0x30]
    c.eax = c.esp;  // 005DD99D mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005DD99F mov [esp+0x10], esp
    c.esp = c.esp - 0xCu;  // 005DD9A3 sub esp, 0x0C
    W8(c.eax, uint8_t(0x0u));  // 005DD9A6 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 005DD9A9 mov eax, esp
    W32(c.eax, c.ecx);  // 005DD9AB mov [eax], ecx
    c.ecx = R32(c.esp + 0x44u);  // 005DD9AD mov ecx, [esp+0x44]
    W32(c.eax + 0x4u, c.edx);  // 005DD9B1 mov [eax+0x04], edx
    Push(c, c.ecx);  // 005DD9B4 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 005DD9B5 mov [eax+0x08], ecx
    c.edx = c.esp + 0x3Cu;  // 005DD9B8 lea edx, [esp+0x3C]
    c.ecx = c.esp;  // 005DD9BC mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 005DD9BE mov [esp+0x40], esp
    Push(c, c.edx);  // 005DD9C2 push edx
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 005DD9C3 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D5E0, 0x005DD9CD);  // 005DD9C8 call 0x0011D5E0
    Push(c, c.ecx);  // 005DD9CD push ecx
    c.eax = c.esp + 0x3Cu;  // 005DD9CE lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 005DD9D2 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005DD9D4 mov [esp+0x24], esp
    Push(c, c.eax);  // 005DD9D8 push eax
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 005DD9D9 mov byte ptr [esp+0x34], 0x03
    CallAt(c, 0x0011D5E0, 0x005DD9E3);  // 005DD9DE call 0x0011D5E0
    Push(c, c.ecx);  // 005DD9E3 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 005DD9E4 mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 005DD9E8 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005DD9EA mov [esp+0x48], esp
    W32(c.eax, c.ecx);  // 005DD9EE mov [eax], ecx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 005DD9F0 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x005D5F20, 0x005DD9FA);  // 005DD9F5 call 0x005D5F20
    c.esp = c.esp + 0x24u;  // 005DD9FA add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 005DD9FD lea ecx, [esp+0x1C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 005DDA01 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x005DDA0B);  // 005DDA06 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 005DDA0B lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005DDA0F mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005DDA1C);  // 005DDA17 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005DDA1C mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 005DDA20 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 005DDA27 add esp, 0x14
    return Ret(c);  // 005DDA2A ret
}

// BroLvl_gela_KickDoor_5DDB00 (005DDB00): calls BroLvl_gela_KickDoor; sets to 1 the byte +0x30 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_KickDoor_5DDB00(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005DDB00 push 0xFFFFFFFF
    Push(c, 0x3511CEu);  // 005DDB02 push 0x3511CE
    c.eax = R32(c.fs_base);  // 005DDB07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DDB0D push eax
    W32(c.fs_base, c.esp);  // 005DDB0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005DDB15 push ecx
    c.eax = 0x1u;  // 005DDB16 mov eax, 0x01
    Push(c, c.eax);  // 005DDB1B push eax
    Push(c, c.ecx);  // 005DDB1C push ecx
    c.ecx = c.esp;  // 005DDB1D mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005DDB1F mov [esp+0x08], esp
    Push(c, 0x0u);  // 005DDB23 push 0x00
    W32(c.esp + 0x18u, 0x1u);  // 005DDB25 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5D0, 0x005DDB32);  // 005DDB2D call 0x0011D5D0
    c.eax = R32(c.esp + 0x34u);  // 005DDB32 mov eax, [esp+0x34]
    c.edx = R32(c.esp + 0x28u);  // 005DDB36 mov edx, [esp+0x28]
    Push(c, c.eax);  // 005DDB3A push eax
    c.eax = R32(c.esp + 0x30u);  // 005DDB3B mov eax, [esp+0x30]
    c.esp = c.esp - 0xCu;  // 005DDB3F sub esp, 0x0C
    c.ecx = c.esp;  // 005DDB42 mov ecx, esp
    W32(c.ecx, c.edx);  // 005DDB44 mov [ecx], edx
    c.edx = R32(c.esp + 0x40u);  // 005DDB46 mov edx, [esp+0x40]
    W32(c.ecx + 0x4u, c.eax);  // 005DDB4A mov [ecx+0x04], eax
    Push(c, c.ecx);  // 005DDB4D push ecx
    W32(c.ecx + 0x8u, c.edx);  // 005DDB4E mov [ecx+0x08], edx
    c.eax = c.esp + 0x38u;  // 005DDB51 lea eax, [esp+0x38]
    c.ecx = c.esp;  // 005DDB55 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 005DDB57 mov [esp+0x48], esp
    Push(c, c.eax);  // 005DDB5B push eax
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 005DDB5C mov byte ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D5E0, 0x005DDB66);  // 005DDB61 call 0x0011D5E0
    Push(c, c.ecx);  // 005DDB66 push ecx
    c.edx = c.esp + 0x38u;  // 005DDB67 lea edx, [esp+0x38]
    c.ecx = c.esp;  // 005DDB6B mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 005DDB6D mov [esp+0x40], esp
    Push(c, c.edx);  // 005DDB71 push edx
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 005DDB72 mov byte ptr [esp+0x30], 0x03
    CallAt(c, 0x0011D5E0, 0x005DDB7C);  // 005DDB77 call 0x0011D5E0
    Push(c, c.ecx);  // 005DDB7C push ecx
    c.ecx = R32(c.esp + 0x38u);  // 005DDB7D mov ecx, [esp+0x38]
    c.eax = c.esp;  // 005DDB81 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 005DDB83 mov [esp+0x50], esp
    W32(c.eax, c.ecx);  // 005DDB87 mov [eax], ecx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 005DDB89 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x005D5F20, 0x005DDB93);  // 005DDB8E call 0x005D5F20
    c.esp = c.esp + 0x24u;  // 005DDB93 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 005DDB96 lea ecx, [esp+0x18]
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 005DDB9A mov byte ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D640, 0x005DDBA4);  // 005DDB9F call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 005DDBA4 lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 005DDBA8 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005DDBB5);  // 005DDBB0 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 005DDBB5 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005DDBB9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005DDBC0 add esp, 0x10
    return Ret(c);  // 005DDBC3 ret
}

// BroLvl_gela_KickDoor (005DDBD0): calls BroLvl_gela_KickDoor; sets to 1 the byte +0x2C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_KickDoor(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005DDBD0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005DDBD6 push 0xFFFFFFFF
    Push(c, 0x3511F8u);  // 005DDBD8 push 0x3511F8
    Push(c, c.eax);  // 005DDBDD push eax
    W32(c.fs_base, c.esp);  // 005DDBDE mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x2Cu);  // 005DDBE5 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 005DDBE9 push eax
    Push(c, c.ecx);  // 005DDBEA push ecx
    c.ecx = c.esp;  // 005DDBEB mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 005DDBED mov [esp+0x34], esp
    Push(c, 0x0u);  // 005DDBF1 push 0x00
    W32(c.esp + 0x14u, 0x1u);  // 005DDBF3 mov dword ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5D0, 0x005DDC00);  // 005DDBFB call 0x0011D5D0
    c.ecx = R32(c.esp + 0x30u);  // 005DDC00 mov ecx, [esp+0x30]
    c.eax = R32(c.esp + 0x24u);  // 005DDC04 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 005DDC08 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 005DDC09 mov ecx, [esp+0x2C]
    c.esp = c.esp - 0xCu;  // 005DDC0D sub esp, 0x0C
    c.edx = c.esp;  // 005DDC10 mov edx, esp
    W32(c.edx, c.eax);  // 005DDC12 mov [edx], eax
    c.eax = R32(c.esp + 0x3Cu);  // 005DDC14 mov eax, [esp+0x3C]
    W32(c.edx + 0x4u, c.ecx);  // 005DDC18 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 005DDC1B push ecx
    W32(c.edx + 0x8u, c.eax);  // 005DDC1C mov [edx+0x08], eax
    c.edx = c.esp + 0x34u;  // 005DDC1F lea edx, [esp+0x34]
    c.ecx = c.esp;  // 005DDC23 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 005DDC25 mov [esp+0x44], esp
    Push(c, c.edx);  // 005DDC29 push edx
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 005DDC2A mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D5E0, 0x005DDC34);  // 005DDC2F call 0x0011D5E0
    Push(c, c.ecx);  // 005DDC34 push ecx
    c.eax = c.esp + 0x34u;  // 005DDC35 lea eax, [esp+0x34]
    c.ecx = c.esp;  // 005DDC39 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 005DDC3B mov [esp+0x3C], esp
    Push(c, c.eax);  // 005DDC3F push eax
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 005DDC40 mov byte ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011D5E0, 0x005DDC4A);  // 005DDC45 call 0x0011D5E0
    Push(c, c.ecx);  // 005DDC4A push ecx
    c.ecx = R32(c.esp + 0x34u);  // 005DDC4B mov ecx, [esp+0x34]
    c.eax = c.esp;  // 005DDC4F mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 005DDC51 mov [esp+0x50], esp
    W32(c.eax, c.ecx);  // 005DDC55 mov [eax], ecx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 005DDC57 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x005D5F20, 0x005DDC61);  // 005DDC5C call 0x005D5F20
    c.esp = c.esp + 0x24u;  // 005DDC61 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 005DDC64 lea ecx, [esp+0x14]
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 005DDC68 mov byte ptr [esp+0x08], 0x00
    CallAt(c, 0x0011D640, 0x005DDC72);  // 005DDC6D call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005DDC72 lea ecx, [esp+0x18]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 005DDC76 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005DDC83);  // 005DDC7E call 0x0011D640
    c.ecx = R32(c.esp);  // 005DDC83 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 005DDC86 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 005DDC8D add esp, 0x0C
    return Ret(c);  // 005DDC90 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005BA6D0) { decomp::BroLvl_gela_WaitTill_PlaySound_vehicle_explode(ctx); }
DECOMP_FUNC(005BB010) { decomp::BroLvl_gela_EndOnString_RandomInt_stop_searchlights(ctx); }
DECOMP_FUNC(005BB1D0) { decomp::BroLvl_gela_EndOnString_RandomFloat_stop_tracers(ctx); }
DECOMP_FUNC(005BE765) { decomp::BroLvl_gela_RandomFloatRange_Wait_mf_cone_25_45_w(ctx); }
DECOMP_FUNC(005BEE60) { decomp::BroLvl_gela_EndOnString_RandomFloat_stop_tracers_5BEE60(ctx); }
DECOMP_FUNC(005BEFB0) { decomp::BroLvl_gela_FireALoop(ctx); }
DECOMP_FUNC(005BF5B0) { decomp::BroLvl_gela_PlaySoundWithNotify_WaitTill_BAN_BLO_Thatshowwedoiti(ctx); }
DECOMP_FUNC(005C0030) { decomp::BroLvl_gela_ScrWait_NotifyName_ScrEnt_GetScriptNoteworthy_trigger(ctx); }
DECOMP_FUNC(005C0D90) { decomp::BroLvl_gela_EndOnString_RandomInt_stop_searchlights_5C0D90(ctx); }
DECOMP_FUNC(005C0F50) { decomp::BroLvl_gela_EndOnString_RandomFloat_stop_tracers_5C0F50(ctx); }
DECOMP_FUNC(005C51F0) { decomp::BroLvl_gela_WaitTriggerOff_Wait_trig_evnt10_StreetA_2(ctx); }
DECOMP_FUNC(005CF800) { decomp::Scr_StartThread_ent_GELA_5(ctx); }
DECOMP_FUNC(005D5740) { decomp::BroLvl_gela_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270(ctx); }
DECOMP_FUNC(005DBFA0) { decomp::BroLvl_gela_Call(ctx); }
DECOMP_FUNC(005DD960) { decomp::BroLvl_gela_KickDoor_5DD960(ctx); }
DECOMP_FUNC(005DDB00) { decomp::BroLvl_gela_KickDoor_5DDB00(ctx); }
DECOMP_FUNC(005DDBD0) { decomp::BroLvl_gela_KickDoor(ctx); }
