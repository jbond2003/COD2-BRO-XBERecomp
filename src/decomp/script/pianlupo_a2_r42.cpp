// script / PIANLUPO mission section, agent 2 round 42: pianlupo level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// Bro_pianlupo__event6_rockhider (00619710): calls the script interface's GScr_GetEntArray ("ev6_rockhider"), Scr_HashName ("piano_lupo::event6_rockhider"), the script interface's GScr_GetEntVar, the script interface's GScr_GetEntArray ("ev8_rockpile"), the script interface's GScr_SetEntFlag400, the script interface's GScr_GetEntArray ("ev8_tunnel_crushed1"), the script interface's GScr_GetEntArray ("ev8_tunnel_crushed2"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's Scr_EntSetModel ("c_1stInfsic_01") (2 times), the script interface's GScr_UseAnimTree ("piano_lupo_gets_crushed") (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_Delete (2 times), the script interface's GScr_GetEntArray ("ev6_rockhider"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Bro_pianlupo__event6_rockhider(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00619710 push 0xFFFFFFFF
    Push(c, 0x3547EAu);  // 00619712 push 0x3547EA
    c.eax = R32(c.fs_base);  // 00619717 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061971D push eax
    W32(c.fs_base, c.esp);  // 0061971E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00619725 sub esp, 0x24
    Push(c, c.ebx);  // 00619728 push ebx
    Push(c, c.ebp);  // 00619729 push ebp
    Push(c, c.esi);  // 0061972A push esi
    Push(c, c.edi);  // 0061972B push edi
    Push(c, 0x80F96Cu);  // 0061972C push 0x80F96C
    c.ecx = c.esp + 0x14u;  // 00619731 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061973A);  // 00619735 call 0x0011EB50
    Push(c, 0x0u);  // 0061973A push 0x00
    Push(c, 0x0u);  // 0061973C push 0x00
    Push(c, 0x0u);  // 0061973E push 0x00
    c.eax = c.esp + 0x1Cu;  // 00619740 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00619744 push 0xD786B4C
    Push(c, c.eax);  // 00619749 push eax
    W32(c.esp + 0x50u, 0x0u);  // 0061974A mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x9221C4u), 0x00619758);  // 00619752 call [0x009221C4]
    c.ecx = c.esp + 0x2Cu;  // 00619758 lea ecx, [esp+0x2C]
    Push(c, 0x80F94Cu);  // 0061975C push 0x80F94C
    Push(c, c.ecx);  // 00619761 push ecx
    c.esi = c.eax;  // 00619762 mov esi, eax
    CallAt(c, 0x0011D890, 0x00619769);  // 00619764 call 0x0011D890
    c.eax = R32(c.eax);  // 00619769 mov eax, [eax]
    Push(c, c.eax);  // 0061976B push eax
    Push(c, 0xE2A210CFu);  // 0061976C push 0xE2A210CF
    Push(c, c.esi);  // 00619771 push esi
    CallAt(c, R32(0x9221C0u), 0x00619778);  // 00619772 call [0x009221C0]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00619778 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x28u;  // 0061977B add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 0061977E lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebx);  // 00619782 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x0061978B);  // 00619786 call 0x0011D640
    Push(c, 0x80F3ACu);  // 0061978B push 0x80F3AC
    c.ecx = c.esp + 0x14u;  // 00619790 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00619799);  // 00619794 call 0x0011EB50
    Push(c, 0x0u);  // 00619799 push 0x00
    Push(c, 0x0u);  // 0061979B push 0x00
    Push(c, 0x0u);  // 0061979D push 0x00
    c.edx = c.esp + 0x1Cu;  // 0061979F lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006197A3 push 0xD786B4C
    Push(c, c.edx);  // 006197A8 push edx
    W32(c.esp + 0x50u, 0x1u);  // 006197A9 mov dword ptr [esp+0x50], 0x01
    CallAt(c, R32(0x9221C4u), 0x006197B7);  // 006197B1 call [0x009221C4]
    Push(c, c.eax);  // 006197B7 push eax
    CallAt(c, R32(0x922568u), 0x006197BE);  // 006197B8 call [0x00922568]
    c.esp = c.esp + 0x18u;  // 006197BE add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006197C1 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebx);  // 006197C5 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x006197CE);  // 006197C9 call 0x0011D640
    Push(c, 0x80F938u);  // 006197CE push 0x80F938
    c.ecx = c.esp + 0x14u;  // 006197D3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006197DC);  // 006197D7 call 0x0011EB50
    Push(c, 0x0u);  // 006197DC push 0x00
    Push(c, 0x0u);  // 006197DE push 0x00
    Push(c, 0x0u);  // 006197E0 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006197E2 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006197E6 push 0xD786B4C
    Push(c, c.eax);  // 006197EB push eax
    W32(c.esp + 0x50u, 0x2u);  // 006197EC mov dword ptr [esp+0x50], 0x02
    CallAt(c, R32(0x9221C4u), 0x006197FA);  // 006197F4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006197FA add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006197FD lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 00619801 mov ebp, eax
    W32(c.esp + 0x3Cu, c.ebx);  // 00619803 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x0061980C);  // 00619807 call 0x0011D640
    Push(c, 0x80F924u);  // 0061980C push 0x80F924
    c.ecx = c.esp + 0x14u;  // 00619811 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061981A);  // 00619815 call 0x0011EB50
    Push(c, 0x0u);  // 0061981A push 0x00
    Push(c, 0x0u);  // 0061981C push 0x00
    Push(c, 0x0u);  // 0061981E push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00619820 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00619824 push 0xD786B4C
    Push(c, c.ecx);  // 00619829 push ecx
    W32(c.esp + 0x50u, 0x3u);  // 0061982A mov dword ptr [esp+0x50], 0x03
    CallAt(c, R32(0x9221C4u), 0x00619838);  // 00619832 call [0x009221C4]
    c.edi = c.eax;  // 00619838 mov edi, eax
    c.esp = c.esp + 0x14u;  // 0061983A add esp, 0x14
    W32(c.esp + 0x18u, c.edi);  // 0061983D mov [esp+0x18], edi
    c.ecx = c.esp + 0x10u;  // 00619841 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebx);  // 00619845 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x0061984E);  // 00619849 call 0x0011D640
    Push(c, 0x83AB98u);  // 0061984E push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 00619853 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061985C);  // 00619857 call 0x0011EB50
    c.edx = c.esp + 0x28u;  // 0061985C lea edx, [esp+0x28]
    Push(c, c.ebp);  // 00619860 push ebp
    Push(c, c.edx);  // 00619861 push edx
    W32(c.esp + 0x44u, 0x4u);  // 00619862 mov dword ptr [esp+0x44], 0x04
    CallAt(c, R32(0x922B20u), 0x00619870);  // 0061986A call [0x00922B20]
    c.ecx = R32(c.eax);  // 00619870 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 00619872 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00619876 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 00619879 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0061987D mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00619880 push 0x00
    c.ecx = c.esp + 0x28u;  // 00619882 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00619886 push ecx
    c.edx = c.esp + 0x20u;  // 00619887 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0061988B push edx
    W32(c.esp + 0x38u, c.eax);  // 0061988C mov [esp+0x38], eax
    CallAt(c, R32(0x9222F0u), 0x00619896);  // 00619890 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00619896 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00619899 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0061989D mov esi, eax
    W32(c.esp + 0x3Cu, c.ebx);  // 0061989F mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x006198A8);  // 006198A3 call 0x0011D640
    Push(c, 0x83AB98u);  // 006198A8 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 006198AD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006198B6);  // 006198B1 call 0x0011EB50
    c.eax = c.esp + 0x28u;  // 006198B6 lea eax, [esp+0x28]
    Push(c, c.edi);  // 006198BA push edi
    Push(c, c.eax);  // 006198BB push eax
    W32(c.esp + 0x44u, 0x5u);  // 006198BC mov dword ptr [esp+0x44], 0x05
    CallAt(c, R32(0x922B20u), 0x006198CA);  // 006198C4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006198CA mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 006198CC mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 006198D0 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 006198D3 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 006198D7 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 006198DA push 0x00
    c.ecx = c.esp + 0x28u;  // 006198DC lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006198E0 push ecx
    c.edx = c.esp + 0x20u;  // 006198E1 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006198E5 push edx
    W32(c.esp + 0x38u, c.eax);  // 006198E6 mov [esp+0x38], eax
    CallAt(c, R32(0x9222F0u), 0x006198F0);  // 006198EA call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006198F0 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006198F3 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 006198F7 mov edi, eax
    W32(c.esp + 0x3Cu, c.ebx);  // 006198F9 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x00619902);  // 006198FD call 0x0011D640
    c.eax = c.esp + 0x28u;  // 00619902 lea eax, [esp+0x28]
    Push(c, c.ebp);  // 00619906 push ebp
    Push(c, c.eax);  // 00619907 push eax
    CallAt(c, R32(0x922BA0u), 0x0061990E);  // 00619908 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0061990E mov edx, [eax]
    Push(c, c.ecx);  // 00619910 push ecx
    c.ecx = c.esp;  // 00619911 mov ecx, esp
    W32(c.ecx, c.edx);  // 00619913 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00619915 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00619918 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0061991B mov [ecx+0x04], edx
    Push(c, c.esi);  // 0061991E push esi
    W32(c.ecx + 0x8u, c.eax);  // 0061991F mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x00619928);  // 00619922 call [0x00922BA4]
    c.ecx = R32(c.esp + 0x28u);  // 00619928 mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 0061992C push ecx
    c.edx = c.esp + 0x3Cu;  // 0061992D lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00619931 push edx
    CallAt(c, R32(0x922BA0u), 0x00619938);  // 00619932 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00619938 mov edx, [eax]
    c.esp = c.esp + 0xCu;  // 0061993A add esp, 0x0C
    c.ecx = c.esp;  // 0061993D mov ecx, esp
    W32(c.ecx, c.edx);  // 0061993F mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00619941 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00619944 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00619947 mov [ecx+0x04], edx
    Push(c, c.edi);  // 0061994A push edi
    W32(c.ecx + 0x8u, c.eax);  // 0061994B mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x00619954);  // 0061994E call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00619954 add esp, 0x10
    Push(c, 0x80CFF4u);  // 00619957 push 0x80CFF4
    c.ecx = c.esp + 0x14u;  // 0061995C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00619965);  // 00619960 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 00619965 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00619969 push ecx
    Push(c, c.esi);  // 0061996A push esi
    W32(c.esp + 0x44u, 0x6u);  // 0061996B mov dword ptr [esp+0x44], 0x06
    CallAt(c, R32(0x922674u), 0x00619979);  // 00619973 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 00619979 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0061997C lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebx);  // 00619980 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x00619989);  // 00619984 call 0x0011D640
    Push(c, 0x80CFF4u);  // 00619989 push 0x80CFF4
    c.ecx = c.esp + 0x14u;  // 0061998E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00619997);  // 00619992 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 00619997 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0061999B push edx
    Push(c, c.edi);  // 0061999C push edi
    W32(c.esp + 0x44u, 0x7u);  // 0061999D mov dword ptr [esp+0x44], 0x07
    CallAt(c, R32(0x922674u), 0x006199AB);  // 006199A5 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 006199AB add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006199AE lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebx);  // 006199B2 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x006199BB);  // 006199B6 call 0x0011D640
    Push(c, 0x80E4D0u);  // 006199BB push 0x80E4D0
    c.ecx = c.esp + 0x14u;  // 006199C0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006199C9);  // 006199C4 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 006199C9 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006199CD push eax
    Push(c, c.esi);  // 006199CE push esi
    W32(c.esp + 0x44u, 0x8u);  // 006199CF mov dword ptr [esp+0x44], 0x08
    CallAt(c, R32(0x9225F0u), 0x006199DD);  // 006199D7 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006199DD add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006199E0 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebx);  // 006199E4 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x006199ED);  // 006199E8 call 0x0011D640
    Push(c, 0x80E4D0u);  // 006199ED push 0x80E4D0
    c.ecx = c.esp + 0x14u;  // 006199F2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006199FB);  // 006199F6 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 006199FB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006199FF push ecx
    Push(c, c.edi);  // 00619A00 push edi
    W32(c.esp + 0x44u, 0x9u);  // 00619A01 mov dword ptr [esp+0x44], 0x09
    CallAt(c, R32(0x9225F0u), 0x00619A0F);  // 00619A09 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00619A0F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00619A12 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebx);  // 00619A16 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x00619A1F);  // 00619A1A call 0x0011D640
    Push(c, 0x10u);  // 00619A1F push 0x10
    CallAt(c, R32(0x922928u), 0x00619A27);  // 00619A21 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00619A27 add esp, 0x04
    ua = c.eax;
    c.ebp = 0x607C10u;  // 00619A2C mov ebp, 0x607C10
    if (ua != 0) {  // 00619A31 jz 0x00619A48
        W32(c.eax, 0x7F4A1Cu);  // 00619A33 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.ebp);  // 00619A39 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00619A3C mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1u);  // 00619A3F mov dword ptr [eax+0x0C], 0x01
        goto loc_00619A4A;  // 00619A46 jmp 0x00619A4A
    }
    c.eax = 0u;  // 00619A48 xor eax, eax
loc_00619A4A:
    Push(c, 0x0u);  // 00619A4A push 0x00
    Push(c, c.eax);  // 00619A4C push eax
    Push(c, c.esi);  // 00619A4D push esi
    Push(c, 0x0u);  // 00619A4E push 0x00
    Push(c, 0x0u);  // 00619A50 push 0x00
    Push(c, 0x0u);  // 00619A52 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00619A5A);  // 00619A54 call [0x0092216C]
    Push(c, 0x3F000000u);  // 00619A5A push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00619A64);  // 00619A5F call 0x0011E4F0
    Push(c, 0x10u);  // 00619A64 push 0x10
    CallAt(c, R32(0x922928u), 0x00619A6C);  // 00619A66 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 00619A6C add esp, 0x20
    if (c.eax != 0) {  // 00619A71 jz 0x00619A88
        W32(c.eax, 0x7F4A1Cu);  // 00619A73 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.ebp);  // 00619A79 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 00619A7C mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x2u);  // 00619A7F mov dword ptr [eax+0x0C], 0x02
        goto loc_00619A8A;  // 00619A86 jmp 0x00619A8A
    }
    c.eax = 0u;  // 00619A88 xor eax, eax
loc_00619A8A:
    Push(c, 0x0u);  // 00619A8A push 0x00
    Push(c, c.eax);  // 00619A8C push eax
    Push(c, c.edi);  // 00619A8D push edi
    Push(c, 0x0u);  // 00619A8E push 0x00
    Push(c, 0x0u);  // 00619A90 push 0x00
    Push(c, 0x0u);  // 00619A92 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00619A9A);  // 00619A94 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00619A9A mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00619A9F add esp, 0x18
    if (c.eax != 0) {  // 00619AA4 jz 0x00619AAB
        c.ecx = c.eax + 0x4u;  // 00619AA6 lea ecx, [eax+0x04]
        goto loc_00619AAD;  // 00619AA9 jmp 0x00619AAD
    }
    c.ecx = 0u;  // 00619AAB xor ecx, ecx
loc_00619AAD:
    c.edx = R32(c.ecx);  // 00619AAD mov edx, [ecx]
    c.eax = 0x3297B441u;  // 00619AAF mov eax, 0x3297B441
    Push(c, c.eax);  // 00619AB4 push eax
    Push(c, c.ecx);  // 00619AB5 push ecx
    c.eax = c.esp;  // 00619AB6 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00619AB8 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 00619ABC mov [eax], edx
    CallAt(c, 0x0011E570, 0x00619AC3);  // 00619ABE call 0x0011E570
    Push(c, c.esi);  // 00619AC3 push esi
    CallAt(c, R32(0x922540u), 0x00619ACA);  // 00619AC4 call [0x00922540]
    Push(c, c.edi);  // 00619ACA push edi
    CallAt(c, R32(0x922540u), 0x00619AD1);  // 00619ACB call [0x00922540]
    c.esp = c.esp + 0x10u;  // 00619AD1 add esp, 0x10
    Push(c, 0x80F96Cu);  // 00619AD4 push 0x80F96C
    c.ecx = c.esp + 0x18u;  // 00619AD9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00619AE2);  // 00619ADD call 0x0011EB50
    Push(c, 0x0u);  // 00619AE2 push 0x00
    Push(c, 0x0u);  // 00619AE4 push 0x00
    Push(c, 0x0u);  // 00619AE6 push 0x00
    c.eax = c.esp + 0x20u;  // 00619AE8 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00619AEC push 0xD786B4C
    Push(c, c.eax);  // 00619AF1 push eax
    W32(c.esp + 0x50u, 0xAu);  // 00619AF2 mov dword ptr [esp+0x50], 0x0A
    CallAt(c, R32(0x9221C4u), 0x00619B00);  // 00619AFA call [0x009221C4]
    Push(c, 0xCu);  // 00619B00 push 0x0C
    c.esi = c.eax;  // 00619B02 mov esi, eax
    CallAt(c, R32(0x922928u), 0x00619B0A);  // 00619B04 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00619B0A add esp, 0x18
    if (c.eax != 0) {  // 00619B0F jz 0x00619B23
        W32(c.eax, 0x7F5BA0u);  // 00619B11 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 00619B17 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 00619B1E mov [eax+0x08], esi
        goto loc_00619B25;  // 00619B21 jmp 0x00619B25
    }
    c.eax = 0u;  // 00619B23 xor eax, eax
loc_00619B25:
    Push(c, 0x0u);  // 00619B25 push 0x00
    Push(c, c.eax);  // 00619B27 push eax
    Push(c, c.esi);  // 00619B28 push esi
    Push(c, 0x0u);  // 00619B29 push 0x00
    Push(c, 0x0u);  // 00619B2B push 0x00
    Push(c, 0x0u);  // 00619B2D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00619B35);  // 00619B2F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00619B35 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 00619B38 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebx);  // 00619B3C mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x00619B45);  // 00619B40 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 00619B45 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 00619B49 pop edi
    c.esi = Pop(c);  // 00619B4A pop esi
    c.ebp = Pop(c);  // 00619B4B pop ebp
    W32(c.fs_base, c.ecx);  // 00619B4C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00619B53 pop ebx
    c.esp = c.esp + 0x30u;  // 00619B54 add esp, 0x30
    return Ret(c);  // 00619B57 ret
}

// BroLvl_pianlupo_CheckWeaponSlots (00625CE0): calls DynArray_ReserveString_PROLOGUE, DynArray_ReserveString_PROLOGUE ("grenade"), DynArray_ReserveString_PROLOGUE ("pistol"), DynArray_ReserveString_PROLOGUE ("primaryb"), DynArray_ReserveString_PROLOGUE ("primary"), DynArray_ReserveString_PROLOGUE, the script interface's GScr_PlayerGetWeaponSlotWeapon, DynArray_ReserveString_PROLOGUE, DynArray_Resize4_PROLOGUE, the script interface's GScr_PlayerGetWeaponSlotAmmo, DynArray_ReserveString_PROLOGUE, DynArray_Resize4_PROLOGUE, the script interface's GScr_PlayerGetWeaponSlotClipAmmo, the script interface's GScr_PlayerTakeAllWeapons, Scr_WaitTill, DynArray_ReserveString_PROLOGUE (2 times), the script interface's GScr_CheckWeaponSlot, DynArray_Resize4_PROLOGUE, DynArray_ReserveString_PROLOGUE, the script interface's GScr_PlayerSetWeaponSlotAmmo, DynArray_Resize4_PROLOGUE, DynArray_ReserveString_PROLOGUE, the script interface's GScr_PlayerSetWeaponSlotClipAmmo, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc ("primary"), the script interface's Scr_CreateThread, Scr_Free (4 times) (notify hashes 0xFFFFFFFF, 0x483CDFE0); sets to 1 the byte +0x50 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_CheckWeaponSlots(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00625CE0 push 0xFFFFFFFF
    Push(c, 0x355311u);  // 00625CE2 push 0x355311
    c.eax = R32(c.fs_base);  // 00625CE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00625CED push eax
    W32(c.fs_base, c.esp);  // 00625CEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00625CF5 sub esp, 0x38
    Push(c, c.ebx);  // 00625CF8 push ebx
    Push(c, c.ebp);  // 00625CF9 push ebp
    Push(c, c.esi);  // 00625CFA push esi
    Push(c, c.edi);  // 00625CFB push edi
    c.edi = 0u;  // 00625CFC xor edi, edi
    W32(c.esp + 0x18u, c.edi);  // 00625CFE mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 00625D02 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 00625D06 mov [esp+0x20], edi
    Push(c, 0x7u);  // 00625D0A push 0x07
    Push(c, 0x4u);  // 00625D0C push 0x04
    c.ecx = c.esp + 0x20u;  // 00625D0E lea ecx, [esp+0x20]
    W32(c.esp + 0x58u, c.edi);  // 00625D12 mov [esp+0x58], edi
    CallAt(c, 0x0045C2E0, 0x00625D1B);  // 00625D16 call 0x0045C2E0
    c.esi = R32(c.esp + 0x18u);  // 00625D1B mov esi, [esp+0x18]
    c.ecx = c.esi + 0xCu;  // 00625D1F lea ecx, [esi+0x0C]
    Push(c, 0x82B690u);  // 00625D22 push 0x82B690
    CallAt(c, 0x0011DD20, 0x00625D2C);  // 00625D27 call 0x0011DD20
    if (R32(c.esp + 0x20u) > 0x2u) {  // 00625D31 jbe 0x00625D38
        c.ecx = c.esi + 0x8u;  // 00625D33 lea ecx, [esi+0x08]
        goto loc_00625D4C;  // 00625D36 jmp 0x00625D4C
    }
    Push(c, 0x6u);  // 00625D38 push 0x06
    Push(c, 0x3u);  // 00625D3A push 0x03
    c.ecx = c.esp + 0x20u;  // 00625D3C lea ecx, [esp+0x20]
    CallAt(c, 0x0045C2E0, 0x00625D45);  // 00625D40 call 0x0045C2E0
    c.ecx = R32(c.esp + 0x18u);  // 00625D45 mov ecx, [esp+0x18]
    c.ecx = c.ecx + 0x8u;  // 00625D49 add ecx, 0x08
loc_00625D4C:
    Push(c, 0x82B698u);  // 00625D4C push 0x82B698
    CallAt(c, 0x0011DD20, 0x00625D56);  // 00625D51 call 0x0011DD20
    c.eax = R32(c.esp + 0x20u);  // 00625D56 mov eax, [esp+0x20]
    c.esi = 0x1u;  // 00625D5A mov esi, 0x01
    if (c.eax <= c.esi) {  // 00625D61 jnbe 0x00625D70
        Push(c, 0x5u);  // 00625D63 push 0x05
        Push(c, 0x2u);  // 00625D65 push 0x02
        c.ecx = c.esp + 0x20u;  // 00625D67 lea ecx, [esp+0x20]
        CallAt(c, 0x0045C2E0, 0x00625D70);  // 00625D6B call 0x0045C2E0
    }
    c.ecx = R32(c.esp + 0x18u);  // 00625D70 mov ecx, [esp+0x18]
    c.ecx = c.ecx + 0x4u;  // 00625D74 add ecx, 0x04
    Push(c, 0x836824u);  // 00625D77 push 0x836824
    CallAt(c, 0x0011DD20, 0x00625D81);  // 00625D7C call 0x0011DD20
    if (R32(c.esp + 0x20u) <= c.edi) {  // 00625D85 jnbe 0x00625D93
        Push(c, 0x4u);  // 00625D87 push 0x04
        Push(c, c.esi);  // 00625D89 push esi
        c.ecx = c.esp + 0x20u;  // 00625D8A lea ecx, [esp+0x20]
        CallAt(c, 0x0045C2E0, 0x00625D93);  // 00625D8E call 0x0045C2E0
    }
    c.ecx = R32(c.esp + 0x18u);  // 00625D93 mov ecx, [esp+0x18]
    Push(c, 0x836830u);  // 00625D97 push 0x836830
    CallAt(c, 0x0011DD20, 0x00625DA1);  // 00625D9C call 0x0011DD20
    W32(c.esp + 0x24u, c.edi);  // 00625DA1 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 00625DA5 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 00625DA9 mov [esp+0x2C], edi
    W32(c.esp + 0x3Cu, c.edi);  // 00625DAD mov [esp+0x3C], edi
    W32(c.esp + 0x40u, c.edi);  // 00625DB1 mov [esp+0x40], edi
    W32(c.esp + 0x44u, c.edi);  // 00625DB5 mov [esp+0x44], edi
    W32(c.esp + 0x30u, c.edi);  // 00625DB9 mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 00625DBD mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 00625DC1 mov [esp+0x38], edi
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 00625DC5 mov byte ptr [esp+0x50], 0x03
    c.ebx = c.ebx;  // 00625DCA lea ebx, [ebx]
loc_00625DD0:
    c.eax = R32(c.esp + 0x2Cu);  // 00625DD0 mov eax, [esp+0x2C]
    c.ebp = c.esi - 0x1u;  // 00625DD4 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 00625DD9 jnb 0x00625DE4
        c.eax = R32(c.esp + 0x24u);  // 00625DDB mov eax, [esp+0x24]
        c.ebx = c.edi + c.eax * 1;  // 00625DDF lea ebx, [edi+eax*1]
        goto loc_00625DF9;  // 00625DE2 jmp 0x00625DF9
    }
    c.ecx = c.esi + 0x3u;  // 00625DE4 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00625DE7 push ecx
    Push(c, c.esi);  // 00625DE8 push esi
    c.ecx = c.esp + 0x2Cu;  // 00625DE9 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045C2E0, 0x00625DF2);  // 00625DED call 0x0045C2E0
    c.edx = R32(c.esp + 0x24u);  // 00625DF2 mov edx, [esp+0x24]
    c.ebx = c.edi + c.edx * 1;  // 00625DF6 lea ebx, [edi+edx*1]
loc_00625DF9:
    if (c.ebp < R32(c.esp + 0x20u)) {  // 00625DFD jnb 0x00625E08
        c.eax = R32(c.esp + 0x18u);  // 00625DFF mov eax, [esp+0x18]
        c.ebp = c.edi + c.eax * 1;  // 00625E03 lea ebp, [edi+eax*1]
        goto loc_00625E1D;  // 00625E06 jmp 0x00625E1D
    }
    c.ecx = c.esi + 0x3u;  // 00625E08 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00625E0B push ecx
    Push(c, c.esi);  // 00625E0C push esi
    c.ecx = c.esp + 0x20u;  // 00625E0D lea ecx, [esp+0x20]
    CallAt(c, 0x0045C2E0, 0x00625E16);  // 00625E11 call 0x0045C2E0
    c.edx = R32(c.esp + 0x18u);  // 00625E16 mov edx, [esp+0x18]
    c.ebp = c.edi + c.edx * 1;  // 00625E1A lea ebp, [edi+edx*1]
loc_00625E1D:
    c.eax = c.ebp;  // 00625E1D mov eax, ebp
    Push(c, c.ebx);  // 00625E1F push ebx
    Push(c, c.eax);  // 00625E20 push eax
    c.eax = R32(0x921F18u);  // 00625E21 mov eax, [0x00921F18]
    Push(c, c.eax);  // 00625E26 push eax
    CallAt(c, R32(0x922860u), 0x00625E2D);  // 00625E27 call [0x00922860]
    c.eax = R32(c.esp + 0x2Cu);  // 00625E2D mov eax, [esp+0x2C]
    c.ebx = c.esi - 0x1u;  // 00625E31 lea ebx, [esi-0x01]
    c.esp = c.esp + 0xCu;  // 00625E34 add esp, 0x0C
    if (c.ebx >= c.eax) {  // 00625E39 jb 0x00625E50
        c.ecx = c.esi + 0x3u;  // 00625E3B lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00625E3E push ecx
        Push(c, c.esi);  // 00625E3F push esi
        c.ecx = c.esp + 0x20u;  // 00625E40 lea ecx, [esp+0x20]
        CallAt(c, 0x0045C2E0, 0x00625E49);  // 00625E44 call 0x0045C2E0
        c.edx = R32(c.esp + 0x18u);  // 00625E49 mov edx, [esp+0x18]
        c.ebp = c.edi + c.edx * 1;  // 00625E4D lea ebp, [edi+edx*1]
    }
    if (c.ebx < R32(c.esp + 0x44u)) {  // 00625E54 jnb 0x00625E5F
        c.eax = R32(c.esp + 0x3Cu);  // 00625E56 mov eax, [esp+0x3C]
        c.ebx = c.edi + c.eax * 1;  // 00625E5A lea ebx, [edi+eax*1]
        goto loc_00625E74;  // 00625E5D jmp 0x00625E74
    }
    c.ecx = c.esi + 0x3u;  // 00625E5F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00625E62 push ecx
    Push(c, c.esi);  // 00625E63 push esi
    c.ecx = c.esp + 0x44u;  // 00625E64 lea ecx, [esp+0x44]
    CallAt(c, 0x0045CAD0, 0x00625E6D);  // 00625E68 call 0x0045CAD0
    c.edx = R32(c.esp + 0x3Cu);  // 00625E6D mov edx, [esp+0x3C]
    c.ebx = c.edi + c.edx * 1;  // 00625E71 lea ebx, [edi+edx*1]
loc_00625E74:
    c.eax = R32(0x921F18u);  // 00625E74 mov eax, [0x00921F18]
    Push(c, c.ebp);  // 00625E79 push ebp
    Push(c, c.eax);  // 00625E7A push eax
    CallAt(c, R32(0x922868u), 0x00625E81);  // 00625E7B call [0x00922868]
    W32(c.ebx, c.eax);  // 00625E81 mov [ebx], eax
    c.eax = R32(c.esp + 0x28u);  // 00625E83 mov eax, [esp+0x28]
    c.ebx = c.esi - 0x1u;  // 00625E87 lea ebx, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 00625E8A add esp, 0x08
    if (c.ebx >= c.eax) {  // 00625E8F jb 0x00625EA6
        c.ecx = c.esi + 0x3u;  // 00625E91 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00625E94 push ecx
        Push(c, c.esi);  // 00625E95 push esi
        c.ecx = c.esp + 0x20u;  // 00625E96 lea ecx, [esp+0x20]
        CallAt(c, 0x0045C2E0, 0x00625E9F);  // 00625E9A call 0x0045C2E0
        c.edx = R32(c.esp + 0x18u);  // 00625E9F mov edx, [esp+0x18]
        c.ebp = c.edi + c.edx * 1;  // 00625EA3 lea ebp, [edi+edx*1]
    }
    if (c.ebx < R32(c.esp + 0x38u)) {  // 00625EAA jnb 0x00625EB5
        c.eax = R32(c.esp + 0x30u);  // 00625EAC mov eax, [esp+0x30]
        c.ebx = c.edi + c.eax * 1;  // 00625EB0 lea ebx, [edi+eax*1]
        goto loc_00625ECA;  // 00625EB3 jmp 0x00625ECA
    }
    c.ecx = c.esi + 0x3u;  // 00625EB5 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00625EB8 push ecx
    Push(c, c.esi);  // 00625EB9 push esi
    c.ecx = c.esp + 0x38u;  // 00625EBA lea ecx, [esp+0x38]
    CallAt(c, 0x0045CAD0, 0x00625EC3);  // 00625EBE call 0x0045CAD0
    c.edx = R32(c.esp + 0x30u);  // 00625EC3 mov edx, [esp+0x30]
    c.ebx = c.edi + c.edx * 1;  // 00625EC7 lea ebx, [edi+edx*1]
loc_00625ECA:
    c.eax = R32(0x921F18u);  // 00625ECA mov eax, [0x00921F18]
    Push(c, c.ebp);  // 00625ECF push ebp
    Push(c, c.eax);  // 00625ED0 push eax
    CallAt(c, R32(0x922870u), 0x00625ED7);  // 00625ED1 call [0x00922870]
    c.esp = c.esp + 0x8u;  // 00625ED7 add esp, 0x08
    c.esi = c.esi + 1u;  // 00625EDA inc esi
    W32(c.ebx, c.eax);  // 00625EDB mov [ebx], eax
    c.eax = 0u;  // 00625EDD xor eax, eax
    c.edi = c.edi + 0x4u;  // 00625EDF add edi, 0x04
    c.ecx = c.esi - 0x1u;  // 00625EE2 lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(0x4u)) ? 1u : 0u);  // 00625EE8 setl al
    if (c.eax != 0) goto loc_00625DD0;  // 00625EED jnz 0x00625DD0
    c.edx = R32(0x921F18u);  // 00625EF3 mov edx, [0x00921F18]
    Push(c, c.edx);  // 00625EF9 push edx
    CallAt(c, R32(0x9227D0u), 0x00625F00);  // 00625EFA call [0x009227D0]
    c.eax = R32(0x921F04u);  // 00625F00 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00625F05 add esp, 0x04
    if (c.eax != 0) {  // 00625F0A jz 0x00625F11
        c.ecx = c.eax + 0x4u;  // 00625F0C lea ecx, [eax+0x04]
        goto loc_00625F13;  // 00625F0F jmp 0x00625F13
    }
    c.ecx = 0u;  // 00625F11 xor ecx, ecx
loc_00625F13:
    c.eax = 0x9894741Eu;  // 00625F13 mov eax, 0x9894741E
    Push(c, c.eax);  // 00625F18 push eax
    Push(c, c.ecx);  // 00625F19 push ecx
    c.ecx = R32(c.ecx);  // 00625F1A mov ecx, [ecx]
    c.eax = c.esp;  // 00625F1C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00625F1E mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00625F22 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00625F29);  // 00625F24 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00625F29 add esp, 0x08
    c.edi = 0u;  // 00625F2C xor edi, edi
    c.esi = 0x1u;  // 00625F2E mov esi, 0x01
loc_00625F33:
    c.eax = R32(c.esp + 0x2Cu);  // 00625F33 mov eax, [esp+0x2C]
    c.ebp = c.esi - 0x1u;  // 00625F37 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 00625F3C jnb 0x00625F47
        c.edx = R32(c.esp + 0x24u);  // 00625F3E mov edx, [esp+0x24]
        c.ebx = c.edi + c.edx * 1;  // 00625F42 lea ebx, [edi+edx*1]
        goto loc_00625F5C;  // 00625F45 jmp 0x00625F5C
    }
    c.eax = c.esi + 0x3u;  // 00625F47 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00625F4A push eax
    Push(c, c.esi);  // 00625F4B push esi
    c.ecx = c.esp + 0x2Cu;  // 00625F4C lea ecx, [esp+0x2C]
    CallAt(c, 0x0045C2E0, 0x00625F55);  // 00625F50 call 0x0045C2E0
    c.ecx = R32(c.esp + 0x24u);  // 00625F55 mov ecx, [esp+0x24]
    c.ebx = c.edi + c.ecx * 1;  // 00625F59 lea ebx, [edi+ecx*1]
loc_00625F5C:
    if (c.ebp < R32(c.esp + 0x20u)) {  // 00625F60 jnb 0x00625F6B
        c.edx = R32(c.esp + 0x18u);  // 00625F62 mov edx, [esp+0x18]
        c.ebp = c.edi + c.edx * 1;  // 00625F66 lea ebp, [edi+edx*1]
        goto loc_00625F80;  // 00625F69 jmp 0x00625F80
    }
    c.eax = c.esi + 0x3u;  // 00625F6B lea eax, [esi+0x03]
    Push(c, c.eax);  // 00625F6E push eax
    Push(c, c.esi);  // 00625F6F push esi
    c.ecx = c.esp + 0x20u;  // 00625F70 lea ecx, [esp+0x20]
    CallAt(c, 0x0045C2E0, 0x00625F79);  // 00625F74 call 0x0045C2E0
    c.ecx = R32(c.esp + 0x18u);  // 00625F79 mov ecx, [esp+0x18]
    c.ebp = c.edi + c.ecx * 1;  // 00625F7D lea ebp, [edi+ecx*1]
loc_00625F80:
    c.edx = R32(0x921F18u);  // 00625F80 mov edx, [0x00921F18]
    c.eax = c.ebp;  // 00625F86 mov eax, ebp
    Push(c, c.ebx);  // 00625F88 push ebx
    Push(c, c.eax);  // 00625F89 push eax
    Push(c, c.edx);  // 00625F8A push edx
    CallAt(c, R32(0x922864u), 0x00625F91);  // 00625F8B call [0x00922864]
    c.eax = R32(c.esp + 0x50u);  // 00625F91 mov eax, [esp+0x50]
    c.ebx = c.esi - 0x1u;  // 00625F95 lea ebx, [esi-0x01]
    c.esp = c.esp + 0xCu;  // 00625F98 add esp, 0x0C
    if (c.ebx >= c.eax) {  // 00625F9D jb 0x00625FAD
        c.edx = c.esi + 0x3u;  // 00625F9F lea edx, [esi+0x03]
        Push(c, c.edx);  // 00625FA2 push edx
        Push(c, c.esi);  // 00625FA3 push esi
        c.ecx = c.esp + 0x44u;  // 00625FA4 lea ecx, [esp+0x44]
        CallAt(c, 0x0045CAD0, 0x00625FAD);  // 00625FA8 call 0x0045CAD0
    }
    c.eax = R32(c.esp + 0x3Cu);  // 00625FAD mov eax, [esp+0x3C]
    c.ecx = c.edi + c.eax * 1;  // 00625FB1 lea ecx, [edi+eax*1]
    ua = c.ebx; ub = R32(c.esp + 0x20u);
    W32(c.esp + 0x10u, c.ecx);  // 00625FB8 mov [esp+0x10], ecx
    if (ua >= ub) {  // 00625FBC jb 0x00625FD3
        c.edx = c.esi + 0x3u;  // 00625FBE lea edx, [esi+0x03]
        Push(c, c.edx);  // 00625FC1 push edx
        Push(c, c.esi);  // 00625FC2 push esi
        c.ecx = c.esp + 0x20u;  // 00625FC3 lea ecx, [esp+0x20]
        CallAt(c, 0x0045C2E0, 0x00625FCC);  // 00625FC7 call 0x0045C2E0
        c.eax = R32(c.esp + 0x18u);  // 00625FCC mov eax, [esp+0x18]
        c.ebp = c.edi + c.eax * 1;  // 00625FD0 lea ebp, [edi+eax*1]
    }
    c.ecx = R32(c.esp + 0x10u);  // 00625FD3 mov ecx, [esp+0x10]
    c.ecx = R32(c.ecx);  // 00625FD7 mov ecx, [ecx]
    c.edx = R32(0x921F18u);  // 00625FD9 mov edx, [0x00921F18]
    Push(c, c.ecx);  // 00625FDF push ecx
    c.eax = c.ebp;  // 00625FE0 mov eax, ebp
    Push(c, c.eax);  // 00625FE2 push eax
    Push(c, c.edx);  // 00625FE3 push edx
    CallAt(c, R32(0x92286Cu), 0x00625FEA);  // 00625FE4 call [0x0092286C]
    c.eax = R32(c.esp + 0x44u);  // 00625FEA mov eax, [esp+0x44]
    c.esp = c.esp + 0xCu;  // 00625FEE add esp, 0x0C
    if (c.ebx >= c.eax) {  // 00625FF3 jb 0x00626003
        c.edx = c.esi + 0x3u;  // 00625FF5 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00625FF8 push edx
        Push(c, c.esi);  // 00625FF9 push esi
        c.ecx = c.esp + 0x38u;  // 00625FFA lea ecx, [esp+0x38]
        CallAt(c, 0x0045CAD0, 0x00626003);  // 00625FFE call 0x0045CAD0
    }
    c.eax = R32(c.esp + 0x30u);  // 00626003 mov eax, [esp+0x30]
    c.ecx = c.edi + c.eax * 1;  // 00626007 lea ecx, [edi+eax*1]
    ua = c.ebx; ub = R32(c.esp + 0x20u);
    W32(c.esp + 0x10u, c.ecx);  // 0062600E mov [esp+0x10], ecx
    if (ua >= ub) {  // 00626012 jb 0x00626029
        c.edx = c.esi + 0x3u;  // 00626014 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00626017 push edx
        Push(c, c.esi);  // 00626018 push esi
        c.ecx = c.esp + 0x20u;  // 00626019 lea ecx, [esp+0x20]
        CallAt(c, 0x0045C2E0, 0x00626022);  // 0062601D call 0x0045C2E0
        c.eax = R32(c.esp + 0x18u);  // 00626022 mov eax, [esp+0x18]
        c.ebp = c.edi + c.eax * 1;  // 00626026 lea ebp, [edi+eax*1]
    }
    c.ecx = R32(c.esp + 0x10u);  // 00626029 mov ecx, [esp+0x10]
    c.eax = R32(c.ecx);  // 0062602D mov eax, [ecx]
    c.edx = R32(0x921F18u);  // 0062602F mov edx, [0x00921F18]
    Push(c, c.eax);  // 00626035 push eax
    Push(c, c.ebp);  // 00626036 push ebp
    Push(c, c.edx);  // 00626037 push edx
    CallAt(c, R32(0x922874u), 0x0062603E);  // 00626038 call [0x00922874]
    c.esp = c.esp + 0xCu;  // 0062603E add esp, 0x0C
    c.esi = c.esi + 1u;  // 00626041 inc esi
    c.ecx = 0u;  // 00626042 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 00626044 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00626047 add edi, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x4u)) ? 1u : 0u);  // 0062604D setl cl
    c.eax = c.ecx;  // 00626050 mov eax, ecx
    if (c.eax != 0) goto loc_00625F33;  // 00626054 jnz 0x00625F33
    c.eax = R32(0x921F04u);  // 0062605A mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00626061 jz 0x00626068
        c.eax = c.eax + 0x4u;  // 00626063 add eax, 0x04
        goto loc_0062606A;  // 00626066 jmp 0x0062606A
    }
    c.eax = 0u;  // 00626068 xor eax, eax
loc_0062606A:
    c.eax = R32(c.eax);  // 0062606A mov eax, [eax]
    Push(c, 0x483CDFE0u);  // 0062606C push 0x483CDFE0
    Push(c, c.eax);  // 00626071 push eax
    CallAt(c, R32(0x9221A4u), 0x00626078);  // 00626072 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00626078 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0062607D add esp, 0x08
    if (c.eax != 0) {  // 00626082 jz 0x00626089
        c.esi = c.eax + 0x4u;  // 00626084 lea esi, [eax+0x04]
        goto loc_0062608B;  // 00626087 jmp 0x0062608B
    }
    c.esi = 0u;  // 00626089 xor esi, esi
loc_0062608B:
    Push(c, 0x836830u);  // 0062608B push 0x836830
    c.ecx = c.esp + 0x14u;  // 00626090 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00626099);  // 00626094 call 0x0011EB50
    c.ebx = c.eax;  // 00626099 mov ebx, eax
    c.edi = R32(c.esi);  // 0062609B mov edi, [esi]
    Push(c, 0x10u);  // 0062609D push 0x10
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 0062609F mov byte ptr [esp+0x54], 0x04
    CallAt(c, R32(0x922928u), 0x006260AA);  // 006260A4 call [0x00922928]
    c.esi = c.eax;  // 006260AA mov esi, eax
    c.esp = c.esp + 0x4u;  // 006260AC add esp, 0x04
    W32(c.esp + 0x14u, c.esi);  // 006260AF mov [esp+0x14], esi
    if (c.esi != 0) {  // 006260B5 jz 0x006260D7
        W32(c.esi, 0x7F4A40u);  // 006260B7 mov dword ptr [esi], 0x7F4A40
        W32(c.esi + 0x4u, 0x607600u);  // 006260BD mov dword ptr [esi+0x04], 0x607600
        Push(c, c.ebx);  // 006260C4 push ebx
        c.ecx = c.esi + 0xCu;  // 006260C5 lea ecx, [esi+0x0C]
        W8(c.esp + 0x54u, uint8_t(0x6u));  // 006260C8 mov byte ptr [esp+0x54], 0x06
        W32(c.esi + 0x8u, c.edi);  // 006260CD mov [esi+0x08], edi
        CallAt(c, 0x0011D5E0, 0x006260D5);  // 006260D0 call 0x0011D5E0
        goto loc_006260D9;  // 006260D5 jmp 0x006260D9
    }
    c.esi = 0u;  // 006260D7 xor esi, esi
loc_006260D9:
    Push(c, 0x0u);  // 006260D9 push 0x00
    Push(c, c.esi);  // 006260DB push esi
    Push(c, c.edi);  // 006260DC push edi
    Push(c, 0x0u);  // 006260DD push 0x00
    Push(c, 0x0u);  // 006260DF push 0x00
    Push(c, 0x0u);  // 006260E1 push 0x00
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 006260E3 mov byte ptr [esp+0x68], 0x04
    CallAt(c, R32(0x92216Cu), 0x006260EE);  // 006260E8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006260EE add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006260F1 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 006260F5 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D640, 0x006260FF);  // 006260FA call 0x0011D640
    c.eax = R32(c.esp + 0x30u);  // 006260FF mov eax, [esp+0x30]
    ua = c.eax;
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 00626105 mov byte ptr [esp+0x50], 0x02
    if (ua != 0) {  // 0062610A jz 0x00626115
        Push(c, c.eax);  // 0062610C push eax
        CallAt(c, 0x002F5E10, 0x00626112);  // 0062610D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00626112 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x3Cu);  // 00626115 mov eax, [esp+0x3C]
    ua = c.eax;
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 0062611B mov byte ptr [esp+0x50], 0x01
    if (ua != 0) {  // 00626120 jz 0x0062612B
        Push(c, c.eax);  // 00626122 push eax
        CallAt(c, 0x002F5E10, 0x00626128);  // 00626123 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00626128 add esp, 0x04
    }
    c.ebx = R32(c.esp + 0x24u);  // 0062612B mov ebx, [esp+0x24]
    ua = c.ebx;
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 00626131 mov byte ptr [esp+0x50], 0x00
    if (ua == 0) goto loc_0062615C;  // 00626136 jz 0x0062615C
    c.edx = R32(c.esp + 0x2Cu);  // 00626138 mov edx, [esp+0x2C]
    c.edi = c.ebx + c.edx * 4;  // 0062613C lea edi, [ebx+edx*4]
    ua = c.ebx; ub = c.edi;
    c.esi = c.ebx;  // 00626141 mov esi, ebx
    if (ua == ub) goto loc_00626153;  // 00626143 jz 0x00626153
loc_00626145:
    c.ecx = c.esi;  // 00626145 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0062614C);  // 00626147 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 0062614C add esi, 0x04
    if (c.esi != c.edi) goto loc_00626145;  // 00626151 jnz 0x00626145
loc_00626153:
    Push(c, c.ebx);  // 00626153 push ebx
    CallAt(c, 0x002F5E10, 0x00626159);  // 00626154 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00626159 add esp, 0x04
loc_0062615C:
    c.ebx = R32(c.esp + 0x18u);  // 0062615C mov ebx, [esp+0x18]
    ua = c.ebx;
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 00626162 mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua == 0) goto loc_00626197;  // 0062616A jz 0x00626197
    c.eax = R32(c.esp + 0x20u);  // 0062616C mov eax, [esp+0x20]
    c.edi = c.ebx + c.eax * 4;  // 00626170 lea edi, [ebx+eax*4]
    ua = c.ebx; ub = c.edi;
    c.esi = c.ebx;  // 00626175 mov esi, ebx
    if (ua == ub) goto loc_0062618E;  // 00626177 jz 0x0062618E
    c.esp = c.esp;  // 00626179 lea esp, [esp]
loc_00626180:
    c.ecx = c.esi;  // 00626180 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00626187);  // 00626182 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 00626187 add esi, 0x04
    if (c.esi != c.edi) goto loc_00626180;  // 0062618C jnz 0x00626180
loc_0062618E:
    Push(c, c.ebx);  // 0062618E push ebx
    CallAt(c, 0x002F5E10, 0x00626194);  // 0062618F call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00626194 add esp, 0x04
loc_00626197:
    c.ecx = R32(c.esp + 0x48u);  // 00626197 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 0062619B pop edi
    c.esi = Pop(c);  // 0062619C pop esi
    c.ebp = Pop(c);  // 0062619D pop ebp
    W32(c.fs_base, c.ecx);  // 0062619E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006261A5 pop ebx
    c.esp = c.esp + 0x44u;  // 006261A6 add esp, 0x44
    return Ret(c);  // 006261A9 ret
}

// BroLvl_pianlupo_Event6CavePuffs (0062D360): calls Scr_GetEntArray ("ev6_cave1_puffs"), PtrVector_Assign_PROLOGUE_45C270, BroScr_StartMortarGroupNearEntCall_8, PtrVector_Assign_PROLOGUE_45C270, BroScr_StartMortarGroupNearEntCall_8, the script interface's GScr_GetEntArray ("ev6b_talk"), Scr_WaitTill, the script interface's Scr_QueueNotify, Scr_GetEntArray ("ev6_cave2_puffs"), PtrVector_Assign_PROLOGUE_45C270, BroScr_StartMortarGroupNearEntCall_8, PtrVector_Assign_PROLOGUE_45C270, BroScr_StartMortarGroupNearEntCall_8, ScrWait_NotifyName ("remove 6b planes"), the script interface's Scr_QueueNotify, ScrWait_NotifyName ("event 6 fight over"), Scr_GetEntArray ("ev6_cave3_puffs"), PtrVector_Assign_PROLOGUE_45C270, BroScr_StartMortarGroupNearEntCall_8, PtrVector_Assign_PROLOGUE_45C270, BroScr_StartMortarGroupNearEntCall_8, Scr_Free (notify hashes 0xFFFFFFFF, 0x276E5B66, 0x276E5B65); sets to 1 the byte +0x30 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_Event6CavePuffs(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0062D360 push 0xFFFFFFFF
    Push(c, 0x355A9Bu);  // 0062D362 push 0x355A9B
    c.eax = R32(c.fs_base);  // 0062D367 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062D36D push eax
    W32(c.fs_base, c.esp);  // 0062D36E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0062D375 sub esp, 0x10
    Push(c, c.ebx);  // 0062D378 push ebx
    c.ebx = 0u;  // 0062D379 xor ebx, ebx
    c.eax = 0u;  // 0062D37B xor eax, eax
    Push(c, c.esi);  // 0062D37D push esi
    W32(c.esp + 0xCu, c.eax);  // 0062D37E mov [esp+0x0C], eax
    W32(c.esp + 0x10u, c.ebx);  // 0062D382 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0062D386 mov [esp+0x14], ebx
    c.ecx = R32(c.esp + 0x2Cu);  // 0062D38A mov ecx, [esp+0x2C]
    ua = c.ecx; ub = 0x1u;
    W32(c.esp + 0x20u, c.ebx);  // 0062D391 mov [esp+0x20], ebx
    if (ua != ub) goto loc_0062D6C8;  // 0062D395 jnz 0x0062D6C8
    Push(c, 0x810F50u);  // 0062D39B push 0x810F50
    c.ecx = c.esp + 0x30u;  // 0062D3A0 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0062D3A9);  // 0062D3A4 call 0x0011EB50
    Push(c, c.ebx);  // 0062D3A9 push ebx
    c.ecx = c.esp + 0x10u;  // 0062D3AA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0062D3AE push ecx
    c.eax = 0xD786B4Cu;  // 0062D3AF mov eax, 0xD786B4C
    Push(c, c.eax);  // 0062D3B4 push eax
    c.edx = c.esp + 0x38u;  // 0062D3B5 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0062D3B9 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0062D3BA mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x0062D3C4);  // 0062D3BF call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0062D3C4 add esp, 0x10
    c.ecx = c.esp + 0x2Cu;  // 0062D3C7 lea ecx, [esp+0x2C]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0062D3CB mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x0062D3D4);  // 0062D3CF call 0x0011D640
    LoadSS(c, 0, R32(0x83EBF4u));  // 0062D3D4 movss xmm0, dword ptr [0x0083EBF4]
    Push(c, c.ecx);  // 0062D3DC push ecx
    c.eax = c.esp;  // 0062D3DD mov eax, esp
    W32(c.eax, 0x1u);  // 0062D3DF mov dword ptr [eax], 0x01
    W32(c.esp + 0x30u, c.esp);  // 0062D3E5 mov [esp+0x30], esp
    c.eax = 0xA76E94F8u;  // 0062D3E9 mov eax, 0xA76E94F8
    Push(c, c.eax);  // 0062D3EE push eax
    c.eax = 0x276E5B66u;  // 0062D3EF mov eax, 0x276E5B66
    Push(c, c.eax);  // 0062D3F4 push eax
    Push(c, c.ecx);  // 0062D3F5 push ecx
    c.eax = c.esp;  // 0062D3F6 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0062D3F8 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0062D3FC movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x3Cu, c.esp);  // 0062D404 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 0062D408 push ecx
    c.eax = c.esp;  // 0062D409 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0062D40B mov [esp+0x40], esp
    W32(c.eax, c.xmm[0].u[0]);  // 0062D40F movss [eax], xmm0
    c.esp = c.esp - 0xCu;  // 0062D413 sub esp, 0x0C
    c.ecx = c.esp;  // 0062D416 mov ecx, esp
    c.eax = c.esp + 0x2Cu;  // 0062D418 lea eax, [esp+0x2C]
    W32(c.esp + 0x4Cu, c.esp);  // 0062D41C mov [esp+0x4C], esp
    Push(c, c.eax);  // 0062D420 push eax
    W32(c.ecx, c.ebx);  // 0062D421 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0062D423 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0062D426 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0062D42E);  // 0062D429 call 0x0045C270
    Push(c, c.ecx);  // 0062D42E push ecx
    c.ecx = R32(0x921F04u);  // 0062D42F mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x7F8u);  // 0062D435 mov edx, [ecx+0x7F8]
    c.eax = c.esp;  // 0062D43B mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 0062D43D mov [esp+0x50], esp
    W32(c.eax, c.edx);  // 0062D441 mov [eax], edx
    CallAt(c, 0x00174760, 0x0062D448);  // 0062D443 call 0x00174760
    LoadSS(c, 0, R32(0x83EBF4u));  // 0062D448 movss xmm0, dword ptr [0x0083EBF4]
    c.esp = c.esp + 0x20u;  // 0062D450 add esp, 0x20
    c.eax = c.esp;  // 0062D453 mov eax, esp
    W32(c.eax, 0x1u);  // 0062D455 mov dword ptr [eax], 0x01
    W32(c.esp + 0x30u, c.esp);  // 0062D45B mov [esp+0x30], esp
    c.eax = 0xA76E94FBu;  // 0062D45F mov eax, 0xA76E94FB
    Push(c, c.eax);  // 0062D464 push eax
    c.eax = 0x276E5B66u;  // 0062D465 mov eax, 0x276E5B66
    Push(c, c.eax);  // 0062D46A push eax
    Push(c, c.ecx);  // 0062D46B push ecx
    c.eax = c.esp;  // 0062D46C mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0062D46E movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0062D472 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x3Cu, c.esp);  // 0062D47A mov [esp+0x3C], esp
    Push(c, c.ecx);  // 0062D47E push ecx
    c.eax = c.esp;  // 0062D47F mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0062D481 mov [esp+0x40], esp
    W32(c.eax, c.xmm[0].u[0]);  // 0062D485 movss [eax], xmm0
    c.esp = c.esp - 0xCu;  // 0062D489 sub esp, 0x0C
    c.ecx = c.esp;  // 0062D48C mov ecx, esp
    c.eax = c.esp + 0x2Cu;  // 0062D48E lea eax, [esp+0x2C]
    W32(c.esp + 0x4Cu, c.esp);  // 0062D492 mov [esp+0x4C], esp
    Push(c, c.eax);  // 0062D496 push eax
    W32(c.ecx, c.ebx);  // 0062D497 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0062D499 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0062D49C mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0062D4A4);  // 0062D49F call 0x0045C270
    Push(c, c.ecx);  // 0062D4A4 push ecx
    W32(c.esp + 0x50u, c.esp);  // 0062D4A5 mov [esp+0x50], esp
    c.eax = c.esp;  // 0062D4A9 mov eax, esp
    c.ecx = R32(0x921F04u);  // 0062D4AB mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x7F8u);  // 0062D4B1 mov edx, [ecx+0x7F8]
    W32(c.eax, c.edx);  // 0062D4B7 mov [eax], edx
    CallAt(c, 0x00174760, 0x0062D4BE);  // 0062D4B9 call 0x00174760
    c.esp = c.esp + 0x24u;  // 0062D4BE add esp, 0x24
    Push(c, 0x80F2ECu);  // 0062D4C1 push 0x80F2EC
    c.ecx = c.esp + 0x30u;  // 0062D4C6 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0062D4CF);  // 0062D4CA call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 0062D4CF mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0062D4D4 push eax
    Push(c, c.ecx);  // 0062D4D5 push ecx
    W32(c.esp + 0x10u, c.esp);  // 0062D4D6 mov [esp+0x10], esp
    c.esi = c.esp;  // 0062D4DA mov esi, esp
    Push(c, c.ebx);  // 0062D4DC push ebx
    Push(c, c.ebx);  // 0062D4DD push ebx
    Push(c, c.ebx);  // 0062D4DE push ebx
    c.eax = c.esp + 0x40u;  // 0062D4DF lea eax, [esp+0x40]
    Push(c, 0xD786B4Cu);  // 0062D4E3 push 0xD786B4C
    Push(c, c.eax);  // 0062D4E8 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 0062D4E9 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9221C4u), 0x0062D4F4);  // 0062D4EE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0062D4F4 add esp, 0x14
    W32(c.esi, c.eax);  // 0062D4F7 mov [esi], eax
    CallAt(c, 0x0011E570, 0x0062D4FE);  // 0062D4F9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0062D4FE add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0062D501 lea ecx, [esp+0x2C]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0062D505 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x0062D50E);  // 0062D509 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0062D50E mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 0062D515 jz 0x0062D51C
        c.eax = c.eax + 0x4u;  // 0062D517 add eax, 0x04
        goto loc_0062D51E;  // 0062D51A jmp 0x0062D51E
    }
    c.eax = 0u;  // 0062D51C xor eax, eax
loc_0062D51E:
    c.eax = R32(c.eax);  // 0062D51E mov eax, [eax]
    Push(c, 0x276E5B66u);  // 0062D520 push 0x276E5B66
    Push(c, c.eax);  // 0062D525 push eax
    CallAt(c, R32(0x9221A4u), 0x0062D52C);  // 0062D526 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0062D52C add esp, 0x08
    Push(c, 0x810F40u);  // 0062D52F push 0x810F40
    c.ecx = c.esp + 0x30u;  // 0062D534 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0062D53D);  // 0062D538 call 0x0011EB50
    Push(c, c.ebx);  // 0062D53D push ebx
    c.ecx = c.esp + 0x10u;  // 0062D53E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0062D542 push ecx
    c.eax = 0xD786B4Cu;  // 0062D543 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0062D548 push eax
    c.edx = c.esp + 0x38u;  // 0062D549 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0062D54D push edx
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 0062D54E mov byte ptr [esp+0x30], 0x03
    CallAt(c, 0x0011F5D0, 0x0062D558);  // 0062D553 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0062D558 add esp, 0x10
    c.ecx = c.esp + 0x2Cu;  // 0062D55B lea ecx, [esp+0x2C]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0062D55F mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x0062D568);  // 0062D563 call 0x0011D640
    LoadSS(c, 0, R32(0x83EBF4u));  // 0062D568 movss xmm0, dword ptr [0x0083EBF4]
    Push(c, c.ecx);  // 0062D570 push ecx
    c.eax = c.esp;  // 0062D571 mov eax, esp
    W32(c.eax, 0x1u);  // 0062D573 mov dword ptr [eax], 0x01
    W32(c.esp + 0x30u, c.esp);  // 0062D579 mov [esp+0x30], esp
    c.eax = 0xA76E94F8u;  // 0062D57D mov eax, 0xA76E94F8
    Push(c, c.eax);  // 0062D582 push eax
    c.eax = 0x276E5B65u;  // 0062D583 mov eax, 0x276E5B65
    Push(c, c.eax);  // 0062D588 push eax
    Push(c, c.ecx);  // 0062D589 push ecx
    c.eax = c.esp;  // 0062D58A mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0062D58C movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0062D590 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x3Cu, c.esp);  // 0062D598 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 0062D59C push ecx
    c.eax = c.esp;  // 0062D59D mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0062D59F mov [esp+0x40], esp
    W32(c.eax, c.xmm[0].u[0]);  // 0062D5A3 movss [eax], xmm0
    c.esp = c.esp - 0xCu;  // 0062D5A7 sub esp, 0x0C
    c.ecx = c.esp;  // 0062D5AA mov ecx, esp
    c.eax = c.esp + 0x2Cu;  // 0062D5AC lea eax, [esp+0x2C]
    W32(c.esp + 0x4Cu, c.esp);  // 0062D5B0 mov [esp+0x4C], esp
    Push(c, c.eax);  // 0062D5B4 push eax
    W32(c.ecx, c.ebx);  // 0062D5B5 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0062D5B7 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0062D5BA mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0062D5C2);  // 0062D5BD call 0x0045C270
    Push(c, c.ecx);  // 0062D5C2 push ecx
    c.ecx = R32(0x921F04u);  // 0062D5C3 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x7F8u);  // 0062D5C9 mov edx, [ecx+0x7F8]
    c.eax = c.esp;  // 0062D5CF mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 0062D5D1 mov [esp+0x50], esp
    W32(c.eax, c.edx);  // 0062D5D5 mov [eax], edx
    CallAt(c, 0x00174760, 0x0062D5DC);  // 0062D5D7 call 0x00174760
    LoadSS(c, 0, R32(0x83EBF4u));  // 0062D5DC movss xmm0, dword ptr [0x0083EBF4]
    c.esp = c.esp + 0x20u;  // 0062D5E4 add esp, 0x20
    c.eax = c.esp;  // 0062D5E7 mov eax, esp
    W32(c.eax, 0x1u);  // 0062D5E9 mov dword ptr [eax], 0x01
    W32(c.esp + 0x30u, c.esp);  // 0062D5EF mov [esp+0x30], esp
    c.eax = 0xA76E94FBu;  // 0062D5F3 mov eax, 0xA76E94FB
    Push(c, c.eax);  // 0062D5F8 push eax
    c.eax = 0x276E5B65u;  // 0062D5F9 mov eax, 0x276E5B65
    Push(c, c.eax);  // 0062D5FE push eax
    Push(c, c.ecx);  // 0062D5FF push ecx
    c.eax = c.esp;  // 0062D600 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0062D602 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0062D606 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x3Cu, c.esp);  // 0062D60E mov [esp+0x3C], esp
    Push(c, c.ecx);  // 0062D612 push ecx
    c.eax = c.esp;  // 0062D613 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0062D615 mov [esp+0x40], esp
    c.esp = c.esp - 0xCu;  // 0062D619 sub esp, 0x0C
    W32(c.eax, c.xmm[0].u[0]);  // 0062D61C movss [eax], xmm0
    c.ecx = c.esp;  // 0062D620 mov ecx, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0062D622 mov [esp+0x4C], esp
    W32(c.ecx, c.ebx);  // 0062D626 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0062D628 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0062D62B mov [ecx+0x08], ebx
    c.eax = c.esp + 0x2Cu;  // 0062D62E lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0062D632 push eax
    CallAt(c, 0x0045C270, 0x0062D638);  // 0062D633 call 0x0045C270
    Push(c, c.ecx);  // 0062D638 push ecx
    c.ecx = R32(0x921F04u);  // 0062D639 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x7F8u);  // 0062D63F mov edx, [ecx+0x7F8]
    c.eax = c.esp;  // 0062D645 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 0062D647 mov [esp+0x50], esp
    W32(c.eax, c.edx);  // 0062D64B mov [eax], edx
    CallAt(c, 0x00174760, 0x0062D652);  // 0062D64D call 0x00174760
    c.eax = R32(0x921F04u);  // 0062D652 mov eax, [0x00921F04]
    c.esp = c.esp + 0x24u;  // 0062D657 add esp, 0x24
    if (c.eax != c.ebx) {  // 0062D65C jz 0x0062D663
        c.ecx = c.eax + 0x4u;  // 0062D65E lea ecx, [eax+0x04]
        goto loc_0062D665;  // 0062D661 jmp 0x0062D665
    }
    c.ecx = 0u;  // 0062D663 xor ecx, ecx
loc_0062D665:
    Push(c, 0x80DE9Cu);  // 0062D665 push 0x80DE9C
    Push(c, c.ecx);  // 0062D66A push ecx
    c.ecx = R32(c.ecx);  // 0062D66B mov ecx, [ecx]
    c.eax = c.esp;  // 0062D66D mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0062D66F mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0062D673 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0062D67A);  // 0062D675 call 0x0011E750
    c.eax = R32(0x921F04u);  // 0062D67A mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0062D67F add esp, 0x08
    if (c.eax != c.ebx) {  // 0062D684 jz 0x0062D68B
        c.eax = c.eax + 0x4u;  // 0062D686 add eax, 0x04
        goto loc_0062D68D;  // 0062D689 jmp 0x0062D68D
    }
    c.eax = 0u;  // 0062D68B xor eax, eax
loc_0062D68D:
    c.eax = R32(c.eax);  // 0062D68D mov eax, [eax]
    Push(c, 0x276E5B65u);  // 0062D68F push 0x276E5B65
    Push(c, c.eax);  // 0062D694 push eax
    CallAt(c, R32(0x9221A4u), 0x0062D69B);  // 0062D695 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0062D69B mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0062D6A0 add esp, 0x08
    if (c.eax != c.ebx) {  // 0062D6A5 jz 0x0062D6AC
        c.eax = c.eax + 0x4u;  // 0062D6A7 add eax, 0x04
        goto loc_0062D6AE;  // 0062D6AA jmp 0x0062D6AE
    }
    c.eax = 0u;  // 0062D6AC xor eax, eax
loc_0062D6AE:
    c.edx = R32(c.eax);  // 0062D6AE mov edx, [eax]
    Push(c, 0x810F2Cu);  // 0062D6B0 push 0x810F2C
    Push(c, c.ecx);  // 0062D6B5 push ecx
    c.ecx = c.esp;  // 0062D6B6 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0062D6B8 mov [esp+0x34], esp
    W32(c.ecx, c.edx);  // 0062D6BC mov [ecx], edx
    CallAt(c, 0x0011E750, 0x0062D6C3);  // 0062D6BE call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0062D6C3 add esp, 0x08
    goto loc_0062D6D1;  // 0062D6C6 jmp 0x0062D6D1
loc_0062D6C8:
    if (c.ecx != 0x2u) goto loc_0062D7FB;  // 0062D6CB jnz 0x0062D7FB
loc_0062D6D1:
    Push(c, 0x810F1Cu);  // 0062D6D1 push 0x810F1C
    c.ecx = c.esp + 0x30u;  // 0062D6D6 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0062D6DF);  // 0062D6DA call 0x0011EB50
    Push(c, c.ebx);  // 0062D6DF push ebx
    c.ecx = c.esp + 0x10u;  // 0062D6E0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0062D6E4 push ecx
    c.eax = 0xD786B4Cu;  // 0062D6E5 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0062D6EA push eax
    c.edx = c.esp + 0x38u;  // 0062D6EB lea edx, [esp+0x38]
    Push(c, c.edx);  // 0062D6EF push edx
    W8(c.esp + 0x30u, uint8_t(0x4u));  // 0062D6F0 mov byte ptr [esp+0x30], 0x04
    CallAt(c, 0x0011F5D0, 0x0062D6FA);  // 0062D6F5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0062D6FA add esp, 0x10
    c.ecx = c.esp + 0x2Cu;  // 0062D6FD lea ecx, [esp+0x2C]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0062D701 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x0062D70A);  // 0062D705 call 0x0011D640
    LoadSS(c, 0, R32(0x83EBF4u));  // 0062D70A movss xmm0, dword ptr [0x0083EBF4]
    Push(c, c.ecx);  // 0062D712 push ecx
    c.eax = c.esp;  // 0062D713 mov eax, esp
    W32(c.eax, 0x1u);  // 0062D715 mov dword ptr [eax], 0x01
    W32(c.esp + 0xCu, c.esp);  // 0062D71B mov [esp+0x0C], esp
    c.eax = 0xA76E94F8u;  // 0062D71F mov eax, 0xA76E94F8
    Push(c, c.eax);  // 0062D724 push eax
    c.eax = 0x276E5B64u;  // 0062D725 mov eax, 0x276E5B64
    Push(c, c.eax);  // 0062D72A push eax
    Push(c, c.ecx);  // 0062D72B push ecx
    c.eax = c.esp;  // 0062D72C mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0062D72E movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0062D732 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x18u, c.esp);  // 0062D73A mov [esp+0x18], esp
    Push(c, c.ecx);  // 0062D73E push ecx
    c.eax = c.esp;  // 0062D73F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0062D741 mov [esp+0x1C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 0062D745 movss [eax], xmm0
    c.esp = c.esp - 0xCu;  // 0062D749 sub esp, 0x0C
    c.ecx = c.esp;  // 0062D74C mov ecx, esp
    c.eax = c.esp + 0x2Cu;  // 0062D74E lea eax, [esp+0x2C]
    W32(c.esp + 0x28u, c.esp);  // 0062D752 mov [esp+0x28], esp
    Push(c, c.eax);  // 0062D756 push eax
    W32(c.ecx, c.ebx);  // 0062D757 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0062D759 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0062D75C mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0062D764);  // 0062D75F call 0x0045C270
    Push(c, c.ecx);  // 0062D764 push ecx
    c.ecx = R32(0x921F04u);  // 0062D765 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x7F8u);  // 0062D76B mov edx, [ecx+0x7F8]
    c.eax = c.esp;  // 0062D771 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0062D773 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 0062D777 mov [eax], edx
    CallAt(c, 0x00174760, 0x0062D77E);  // 0062D779 call 0x00174760
    LoadSS(c, 0, R32(0x83EBF4u));  // 0062D77E movss xmm0, dword ptr [0x0083EBF4]
    c.esp = c.esp + 0x20u;  // 0062D786 add esp, 0x20
    c.eax = c.esp;  // 0062D789 mov eax, esp
    W32(c.eax, 0x1u);  // 0062D78B mov dword ptr [eax], 0x01
    W32(c.esp + 0xCu, c.esp);  // 0062D791 mov [esp+0x0C], esp
    c.eax = 0xA76E94FBu;  // 0062D795 mov eax, 0xA76E94FB
    Push(c, c.eax);  // 0062D79A push eax
    c.eax = 0x276E5B64u;  // 0062D79B mov eax, 0x276E5B64
    Push(c, c.eax);  // 0062D7A0 push eax
    Push(c, c.ecx);  // 0062D7A1 push ecx
    c.eax = c.esp;  // 0062D7A2 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0062D7A4 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0062D7A8 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x18u, c.esp);  // 0062D7B0 mov [esp+0x18], esp
    Push(c, c.ecx);  // 0062D7B4 push ecx
    c.eax = c.esp;  // 0062D7B5 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0062D7B7 mov [esp+0x1C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 0062D7BB movss [eax], xmm0
    c.esp = c.esp - 0xCu;  // 0062D7BF sub esp, 0x0C
    c.ecx = c.esp;  // 0062D7C2 mov ecx, esp
    c.eax = c.esp + 0x2Cu;  // 0062D7C4 lea eax, [esp+0x2C]
    W32(c.esp + 0x28u, c.esp);  // 0062D7C8 mov [esp+0x28], esp
    Push(c, c.eax);  // 0062D7CC push eax
    W32(c.ecx, c.ebx);  // 0062D7CD mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0062D7CF mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0062D7D2 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0062D7DA);  // 0062D7D5 call 0x0045C270
    Push(c, c.ecx);  // 0062D7DA push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 0062D7DB mov [esp+0x2C], esp
    c.eax = c.esp;  // 0062D7DF mov eax, esp
    c.ecx = R32(0x921F04u);  // 0062D7E1 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x7F8u);  // 0062D7E7 mov edx, [ecx+0x7F8]
    W32(c.eax, c.edx);  // 0062D7ED mov [eax], edx
    CallAt(c, 0x00174760, 0x0062D7F4);  // 0062D7EF call 0x00174760
    c.eax = R32(c.esp + 0x30u);  // 0062D7F4 mov eax, [esp+0x30]
    c.esp = c.esp + 0x24u;  // 0062D7F8 add esp, 0x24
loc_0062D7FB:
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0062D7FD mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != ub) {  // 0062D805 jz 0x0062D810
        Push(c, c.eax);  // 0062D807 push eax
        CallAt(c, 0x002F5E10, 0x0062D80D);  // 0062D808 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0062D80D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 0062D810 mov ecx, [esp+0x18]
    c.esi = Pop(c);  // 0062D814 pop esi
    W32(c.fs_base, c.ecx);  // 0062D815 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062D81C pop ebx
    c.esp = c.esp + 0x1Cu;  // 0062D81D add esp, 0x1C
    return Ret(c);  // 0062D820 ret
}

// BroLvl_pianlupo_Ev6SceneAnim (00632560): calls BroLvl_piano_lupo_SetupCutsceneActors, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("ev6_sceneanim_L"), the script interface's GScr_GetEntArray ("ev6_sceneanim_R"), the script interface's G_CreateCodNote ("event6"), Scr_WaitTill, the script interface's GScr_PlayLoopSound, Scr_WaitTill, the script interface's GScr_PlayLoopSound, Scr_WaitTill, the script interface's G_StartCodNote, the script interface's GScr_GetEntArray ("capt_james"), Scr_WaitFrames, the script interface's GScr_StopSound (2 times), Scr_WaitTill, the script interface's GScr_GetEntArray ("capt_james"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Unlink, the script interface's Scr_QueueNotify (3 times), BroLvl_piano_lupo_SetupCutsceneActors, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_MVT_10_SquadMoveI"), Scr_Wait, Bro_pianlupo__CheckPoint_7 (notify hashes 0xFFFFFFFF, 0xD7E78ABD, 0x3F000000, 0x5B1AF321, 0x25635B90, 0xF95C2FCF, 0x9666B665, 0xFC720CDE, 0xD52CC6B7, 0x397E0273, 0x3FC00000, 0x3F800000); threads of BroScr_LetterboxFadeOn, BroLvl_piano_lupo_Event6CavePuffs; in an SEH frame, its script strings released
void BroLvl_pianlupo_Ev6SceneAnim(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00632560 push 0xFFFFFFFF
    Push(c, 0x356197u);  // 00632562 push 0x356197
    c.eax = R32(c.fs_base);  // 00632567 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0063256D push eax
    W32(c.fs_base, c.esp);  // 0063256E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00632575 sub esp, 0x08
    Push(c, c.ebx);  // 00632578 push ebx
    Push(c, c.ebp);  // 00632579 push ebp
    Push(c, c.esi);  // 0063257A push esi
    Push(c, c.edi);  // 0063257B push edi
    Push(c, c.ecx);  // 0063257C push ecx
    c.eax = c.esp;  // 0063257D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0063257F mov [esp+0x14], esp
    Push(c, c.ecx);  // 00632583 push ecx
    W8(c.eax, uint8_t(0x0u));  // 00632584 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 00632587 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00632589 mov [esp+0x18], esp
    W32(c.eax, 0x1u);  // 0063258D mov dword ptr [eax], 0x01
    CallAt(c, 0x00613190, 0x00632598);  // 00632593 call 0x00613190
    c.eax = R32(0x921F04u);  // 00632598 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0063259D add esp, 0x08
    if (c.eax != 0) {  // 006325A2 jz 0x006325A9
        c.eax = c.eax + 0x4u;  // 006325A4 add eax, 0x04
        goto loc_006325AB;  // 006325A7 jmp 0x006325AB
    }
    c.eax = 0u;  // 006325A9 xor eax, eax
loc_006325AB:
    c.eax = R32(c.eax);  // 006325AB mov eax, [eax]
    Push(c, 0xD7E78ABDu);  // 006325AD push 0xD7E78ABD
    Push(c, c.eax);  // 006325B2 push eax
    CallAt(c, R32(0x9221A4u), 0x006325B9);  // 006325B3 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006325B9 add esp, 0x08
    Push(c, 0x811488u);  // 006325BC push 0x811488
    c.ecx = c.esp + 0x14u;  // 006325C1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006325CA);  // 006325C5 call 0x0011EB50
    Push(c, 0x0u);  // 006325CA push 0x00
    Push(c, 0x0u);  // 006325CC push 0x00
    Push(c, 0x0u);  // 006325CE push 0x00
    c.eax = c.esp + 0x1Cu;  // 006325D0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006325D4 push 0xD786B4C
    Push(c, c.eax);  // 006325D9 push eax
    W32(c.esp + 0x34u, 0x0u);  // 006325DA mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x006325E8);  // 006325E2 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 006325E8 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006325EB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006325EE lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006325F2 mov esi, eax
    W32(c.esp + 0x20u, c.ebp);  // 006325F4 mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x006325FD);  // 006325F8 call 0x0011D640
    Push(c, 0x811478u);  // 006325FD push 0x811478
    c.ecx = c.esp + 0x14u;  // 00632602 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063260B);  // 00632606 call 0x0011EB50
    Push(c, 0x0u);  // 0063260B push 0x00
    Push(c, 0x0u);  // 0063260D push 0x00
    Push(c, 0x0u);  // 0063260F push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00632611 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00632615 push 0xD786B4C
    Push(c, c.ecx);  // 0063261A push ecx
    W32(c.esp + 0x34u, 0x1u);  // 0063261B mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x00632629);  // 00632623 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00632629 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063262C lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00632630 mov edi, eax
    W32(c.esp + 0x20u, c.ebp);  // 00632632 mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x0063263B);  // 00632636 call 0x0011D640
    Push(c, 0x7FCF40u);  // 0063263B push 0x7FCF40
    c.ecx = c.esp + 0x14u;  // 00632640 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00632649);  // 00632644 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 00632649 mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x20u, 0x2u);  // 0063264F mov dword ptr [esp+0x20], 0x02
    if (ua != 0) {  // 00632657 jz 0x0063265E
        c.eax = c.eax + 0x6u;  // 00632659 add eax, 0x06
        goto loc_00632660;  // 0063265C jmp 0x00632660
    }
    c.eax = 0u;  // 0063265E xor eax, eax
loc_00632660:
    Push(c, 0x1u);  // 00632660 push 0x01
    Push(c, 0x3F000000u);  // 00632662 push 0x3F000000
    Push(c, 0x3F000000u);  // 00632667 push 0x3F000000
    Push(c, 0x5B1AF321u);  // 0063266C push 0x5B1AF321
    Push(c, c.eax);  // 00632671 push eax
    CallAt(c, R32(0x922A30u), 0x00632678);  // 00632672 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 00632678 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063267B lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 0063267F mov ebx, eax
    W32(c.esp + 0x20u, c.ebp);  // 00632681 mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x0063268A);  // 00632685 call 0x0011D640
    c.ecx = R32(0x921F04u);  // 0063268A mov ecx, [0x00921F04]
    if (c.ecx != 0) {  // 00632692 jz 0x00632699
        c.ecx = c.ecx + 0x4u;  // 00632694 add ecx, 0x04
        goto loc_0063269B;  // 00632697 jmp 0x0063269B
    }
    c.ecx = 0u;  // 00632699 xor ecx, ecx
loc_0063269B:
    c.edx = R32(c.ecx);  // 0063269B mov edx, [ecx]
    c.eax = 0x5B1AF321u;  // 0063269D mov eax, 0x5B1AF321
    Push(c, c.eax);  // 006326A2 push eax
    Push(c, c.ecx);  // 006326A3 push ecx
    c.eax = c.esp;  // 006326A4 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006326A6 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 006326AA mov [eax], edx
    CallAt(c, 0x0011E570, 0x006326B1);  // 006326AC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006326B1 add esp, 0x08
    Push(c, 0x81146Cu);  // 006326B4 push 0x81146C
    c.ecx = c.esp + 0x14u;  // 006326B9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006326C2);  // 006326BD call 0x0011EB50
    Push(c, 0x0u);  // 006326C2 push 0x00
    Push(c, 0x0u);  // 006326C4 push 0x00
    Push(c, 0x25635B90u);  // 006326C6 push 0x25635B90
    c.eax = c.esp + 0x1Cu;  // 006326CB lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006326CF push eax
    Push(c, c.edi);  // 006326D0 push edi
    W32(c.esp + 0x34u, 0x3u);  // 006326D1 mov dword ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221E4u), 0x006326DF);  // 006326D9 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 006326DF add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006326E2 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 006326E6 mov ebp, eax
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006326E8 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006326F5);  // 006326F0 call 0x0011D640
    c.eax = 0x25635B90u;  // 006326F5 mov eax, 0x25635B90
    Push(c, c.eax);  // 006326FA push eax
    Push(c, c.ecx);  // 006326FB push ecx
    c.eax = c.esp;  // 006326FC mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006326FE mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 00632702 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00632709);  // 00632704 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00632709 add esp, 0x08
    Push(c, 0x811460u);  // 0063270C push 0x811460
    c.ecx = c.esp + 0x14u;  // 00632711 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063271A);  // 00632715 call 0x0011EB50
    Push(c, 0x0u);  // 0063271A push 0x00
    Push(c, 0x0u);  // 0063271C push 0x00
    Push(c, 0x25635B90u);  // 0063271E push 0x25635B90
    c.ecx = c.esp + 0x1Cu;  // 00632723 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00632727 push ecx
    Push(c, c.esi);  // 00632728 push esi
    W32(c.esp + 0x34u, 0x4u);  // 00632729 mov dword ptr [esp+0x34], 0x04
    CallAt(c, R32(0x9221E4u), 0x00632737);  // 00632731 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00632737 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063273A lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0063273E mov edi, eax
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00632740 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0063274D);  // 00632748 call 0x0011D640
    c.eax = 0x25635B90u;  // 0063274D mov eax, 0x25635B90
    Push(c, c.eax);  // 00632752 push eax
    Push(c, c.ecx);  // 00632753 push ecx
    c.eax = c.esp;  // 00632754 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00632756 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0063275A mov [eax], esi
    CallAt(c, 0x0011E570, 0x00632761);  // 0063275C call 0x0011E570
    Push(c, 0x0u);  // 00632761 push 0x00
    Push(c, 0xF95C2FCFu);  // 00632763 push 0xF95C2FCF
    Push(c, c.ebx);  // 00632768 push ebx
    CallAt(c, R32(0x922A34u), 0x0063276F);  // 00632769 call [0x00922A34]
    c.esp = c.esp + 0x14u;  // 0063276F add esp, 0x14
    Push(c, 0x810E60u);  // 00632772 push 0x810E60
    c.ecx = c.esp + 0x14u;  // 00632777 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00632780);  // 0063277B call 0x0011EB50
    Push(c, 0x0u);  // 00632780 push 0x00
    Push(c, 0x0u);  // 00632782 push 0x00
    Push(c, 0x0u);  // 00632784 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00632786 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063278A push 0xD786B4C
    Push(c, c.edx);  // 0063278F push edx
    W32(c.esp + 0x34u, 0x5u);  // 00632790 mov dword ptr [esp+0x34], 0x05
    CallAt(c, R32(0x9221C4u), 0x0063279E);  // 00632798 call [0x009221C4]
    Push(c, 0x0u);  // 0063279E push 0x00
    CallAt(c, 0x0011E540, 0x006327A5);  // 006327A0 call 0x0011E540
    c.eax = R32(0x921F04u);  // 006327A5 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x95Cu);  // 006327AA mov ecx, [eax+0x95C]
    Push(c, c.ecx);  // 006327B0 push ecx
    CallAt(c, R32(0x922214u), 0x006327B7);  // 006327B1 call [0x00922214]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006327B7 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 006327BA add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 006327BD lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.ebx);  // 006327C1 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x006327CA);  // 006327C5 call 0x0011D640
    Push(c, c.edi);  // 006327CA push edi
    CallAt(c, R32(0x9221ECu), 0x006327D1);  // 006327CB call [0x009221EC]
    Push(c, c.ebp);  // 006327D1 push ebp
    CallAt(c, R32(0x9221ECu), 0x006327D8);  // 006327D2 call [0x009221EC]
    c.eax = R32(0x921F04u);  // 006327D8 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 006327DD add esp, 0x08
    if (c.eax != 0) {  // 006327E2 jz 0x006327E9
        c.ecx = c.eax + 0x4u;  // 006327E4 lea ecx, [eax+0x04]
        goto loc_006327EB;  // 006327E7 jmp 0x006327EB
    }
    c.ecx = 0u;  // 006327E9 xor ecx, ecx
loc_006327EB:
    c.edx = R32(c.ecx);  // 006327EB mov edx, [ecx]
    c.eax = 0xF95C2FCFu;  // 006327ED mov eax, 0xF95C2FCF
    Push(c, c.eax);  // 006327F2 push eax
    Push(c, c.ecx);  // 006327F3 push ecx
    c.eax = c.esp;  // 006327F4 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006327F6 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 006327FA mov [eax], edx
    CallAt(c, 0x0011E570, 0x00632801);  // 006327FC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00632801 add esp, 0x08
    Push(c, 0x810E60u);  // 00632804 push 0x810E60
    c.ecx = c.esp + 0x14u;  // 00632809 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00632812);  // 0063280D call 0x0011EB50
    Push(c, 0x0u);  // 00632812 push 0x00
    Push(c, 0x0u);  // 00632814 push 0x00
    Push(c, 0x0u);  // 00632816 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00632818 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063281C push 0xD786B4C
    Push(c, c.eax);  // 00632821 push eax
    W32(c.esp + 0x34u, 0x6u);  // 00632822 mov dword ptr [esp+0x34], 0x06
    CallAt(c, R32(0x9221C4u), 0x00632830);  // 0063282A call [0x009221C4]
    Push(c, 0xCu);  // 00632830 push 0x0C
    c.esi = c.eax;  // 00632832 mov esi, eax
    CallAt(c, R32(0x922928u), 0x0063283A);  // 00632834 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0063283A add esp, 0x18
    if (c.eax != 0) {  // 0063283F jz 0x00632853
        W32(c.eax, 0x7F5BA0u);  // 00632841 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6108E0u);  // 00632847 mov dword ptr [eax+0x04], 0x6108E0
        W32(c.eax + 0x8u, c.esi);  // 0063284E mov [eax+0x08], esi
        goto loc_00632855;  // 00632851 jmp 0x00632855
    }
    c.eax = 0u;  // 00632853 xor eax, eax
loc_00632855:
    Push(c, 0x0u);  // 00632855 push 0x00
    Push(c, c.eax);  // 00632857 push eax
    Push(c, c.esi);  // 00632858 push esi
    Push(c, 0x0u);  // 00632859 push 0x00
    Push(c, 0x0u);  // 0063285B push 0x00
    Push(c, 0x0u);  // 0063285D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00632865);  // 0063285F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00632865 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00632868 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.ebx);  // 0063286C mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x00632875);  // 00632870 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00632875 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063287C jz 0x00632883
        c.eax = c.eax + 0x4u;  // 0063287E add eax, 0x04
        goto loc_00632885;  // 00632881 jmp 0x00632885
    }
    c.eax = 0u;  // 00632883 xor eax, eax
loc_00632885:
    c.eax = R32(c.eax);  // 00632885 mov eax, [eax]
    Push(c, 0x9666B665u);  // 00632887 push 0x9666B665
    Push(c, c.eax);  // 0063288C push eax
    CallAt(c, R32(0x9221A4u), 0x00632893);  // 0063288D call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00632893 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00632898 add esp, 0x08
    if (c.eax != 0) {  // 0063289D jz 0x006328A4
        c.eax = c.eax + 0x4u;  // 0063289F add eax, 0x04
        goto loc_006328A6;  // 006328A2 jmp 0x006328A6
    }
    c.eax = 0u;  // 006328A4 xor eax, eax
loc_006328A6:
    LoadSS(c, 0, R32(0x83EB20u));  // 006328A6 movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 006328AE mov esi, [eax]
    Push(c, 0x14u);  // 006328B0 push 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006328B2 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x006328BE);  // 006328B8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006328BE add esp, 0x04
    if (c.eax != 0) {  // 006328C3 jz 0x006328E2
        c.ecx = R32(c.esp + 0x10u);  // 006328C5 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4BE4u);  // 006328C9 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 006328CF mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 006328D6 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 006328D9 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 006328DC mov byte ptr [eax+0x10], 0x00
        goto loc_006328E4;  // 006328E0 jmp 0x006328E4
    }
    c.eax = 0u;  // 006328E2 xor eax, eax
loc_006328E4:
    Push(c, 0x0u);  // 006328E4 push 0x00
    Push(c, c.eax);  // 006328E6 push eax
    Push(c, c.esi);  // 006328E7 push esi
    Push(c, 0x0u);  // 006328E8 push 0x00
    Push(c, 0x0u);  // 006328EA push 0x00
    Push(c, 0x0u);  // 006328EC push 0x00
    CallAt(c, R32(0x92216Cu), 0x006328F4);  // 006328EE call [0x0092216C]
    c.edx = R32(0x921F04u);  // 006328F4 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x7F8u);  // 006328FA mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 00632900 push eax
    CallAt(c, R32(0x92250Cu), 0x00632907);  // 00632901 call [0x0092250C]
    c.eax = R32(0x921F04u);  // 00632907 mov eax, [0x00921F04]
    c.esp = c.esp + 0x1Cu;  // 0063290C add esp, 0x1C
    if (c.eax != 0) {  // 00632911 jz 0x00632918
        c.eax = c.eax + 0x4u;  // 00632913 add eax, 0x04
        goto loc_0063291A;  // 00632916 jmp 0x0063291A
    }
    c.eax = 0u;  // 00632918 xor eax, eax
loc_0063291A:
    c.eax = R32(c.eax);  // 0063291A mov eax, [eax]
    Push(c, 0xFC720CDEu);  // 0063291C push 0xFC720CDE
    Push(c, c.eax);  // 00632921 push eax
    CallAt(c, R32(0x9221A4u), 0x00632928);  // 00632922 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00632928 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0063292D add esp, 0x08
    if (c.eax != 0) {  // 00632932 jz 0x00632939
        c.eax = c.eax + 0x4u;  // 00632934 add eax, 0x04
        goto loc_0063293B;  // 00632937 jmp 0x0063293B
    }
    c.eax = 0u;  // 00632939 xor eax, eax
loc_0063293B:
    c.eax = R32(c.eax);  // 0063293B mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0063293D push 0xD52CC6B7
    Push(c, c.eax);  // 00632942 push eax
    CallAt(c, R32(0x9221A4u), 0x00632949);  // 00632943 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00632949 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0063294E add esp, 0x08
    if (c.eax != 0) {  // 00632953 jz 0x0063295A
        c.eax = c.eax + 0x4u;  // 00632955 add eax, 0x04
        goto loc_0063295C;  // 00632958 jmp 0x0063295C
    }
    c.eax = 0u;  // 0063295A xor eax, eax
loc_0063295C:
    c.eax = R32(c.eax);  // 0063295C mov eax, [eax]
    Push(c, 0x397E0273u);  // 0063295E push 0x397E0273
    Push(c, c.eax);  // 00632963 push eax
    CallAt(c, R32(0x9221A4u), 0x0063296A);  // 00632964 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 0063296A add esp, 0x04
    c.eax = c.esp;  // 0063296D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0063296F mov [esp+0x14], esp
    Push(c, c.ecx);  // 00632973 push ecx
    W8(c.eax, uint8_t(0x0u));  // 00632974 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 00632977 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00632979 mov [esp+0x18], esp
    W32(c.eax, 0x0u);  // 0063297D mov dword ptr [eax], 0x00
    CallAt(c, 0x00613190, 0x00632988);  // 00632983 call 0x00613190
    c.eax = R32(0x921F04u);  // 00632988 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0063298D add esp, 0x08
    if (c.eax != 0) {  // 00632992 jz 0x00632999
        c.eax = c.eax + 0x4u;  // 00632994 add eax, 0x04
        goto loc_0063299B;  // 00632997 jmp 0x0063299B
    }
    c.eax = 0u;  // 00632999 xor eax, eax
loc_0063299B:
    c.esi = R32(c.eax);  // 0063299B mov esi, [eax]
    Push(c, 0x10u);  // 0063299D push 0x10
    CallAt(c, R32(0x922928u), 0x006329A5);  // 0063299F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006329A5 add esp, 0x04
    if (c.eax != 0) {  // 006329AA jz 0x006329C5
        W32(c.eax, 0x7F4A1Cu);  // 006329AC mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x62D360u);  // 006329B2 mov dword ptr [eax+0x04], 0x62D360
        W32(c.eax + 0x8u, c.esi);  // 006329B9 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1u);  // 006329BC mov dword ptr [eax+0x0C], 0x01
        goto loc_006329C7;  // 006329C3 jmp 0x006329C7
    }
    c.eax = 0u;  // 006329C5 xor eax, eax
loc_006329C7:
    Push(c, 0x0u);  // 006329C7 push 0x00
    Push(c, c.eax);  // 006329C9 push eax
    Push(c, c.esi);  // 006329CA push esi
    Push(c, 0x0u);  // 006329CB push 0x00
    Push(c, 0x0u);  // 006329CD push 0x00
    Push(c, 0x0u);  // 006329CF push 0x00
    CallAt(c, R32(0x92216Cu), 0x006329D7);  // 006329D1 call [0x0092216C]
    Push(c, 0x3FC00000u);  // 006329D7 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x006329E1);  // 006329DC call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 006329E1 add esp, 0x1C
    Push(c, 0x80B804u);  // 006329E4 push 0x80B804
    c.ecx = c.esp + 0x18u;  // 006329E9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006329F2);  // 006329ED call 0x0011EB50
    c.eax = R32(0x921F04u);  // 006329F2 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 006329F7 mov eax, [eax+0x880]
    Push(c, 0x0u);  // 006329FD push 0x00
    Push(c, 0x0u);  // 006329FF push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00632A01 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00632A05 push ecx
    Push(c, c.eax);  // 00632A06 push eax
    W32(c.esp + 0x30u, 0x7u);  // 00632A07 mov dword ptr [esp+0x30], 0x07
    CallAt(c, R32(0x92220Cu), 0x00632A15);  // 00632A0F call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00632A15 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00632A18 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.ebx);  // 00632A1C mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x00632A25);  // 00632A20 call 0x0011D640
    Push(c, 0x3F800000u);  // 00632A25 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00632A2F);  // 00632A2A call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00632A2F mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00632A34 add esp, 0x04
    if (c.eax != 0) {  // 00632A39 jz 0x00632A40
        c.eax = c.eax + 0x4u;  // 00632A3B add eax, 0x04
        goto loc_00632A42;  // 00632A3E jmp 0x00632A42
    }
    c.eax = 0u;  // 00632A40 xor eax, eax
loc_00632A42:
    c.edx = R32(c.eax);  // 00632A42 mov edx, [eax]
    Push(c, c.ecx);  // 00632A44 push ecx
    c.ecx = c.esp;  // 00632A45 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00632A47 mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 00632A4B mov [ecx], edx
    CallAt(c, 0x00607FD0, 0x00632A52);  // 00632A4D call 0x00607FD0
    c.ecx = R32(c.esp + 0x1Cu);  // 00632A52 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00632A56 add esp, 0x04
    c.edi = Pop(c);  // 00632A59 pop edi
    c.esi = Pop(c);  // 00632A5A pop esi
    c.ebp = Pop(c);  // 00632A5B pop ebp
    W32(c.fs_base, c.ecx);  // 00632A5C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00632A63 pop ebx
    c.esp = c.esp + 0x14u;  // 00632A64 add esp, 0x14
    return Ret(c);  // 00632A67 ret
}

// BroLvl_pianlupo_ArtilleryEvent (00633C30): calls Scr_Wait (2 times), the script interface's Scr_QueueNotify, ScrField_script_delay_min_IsDefined, ScrField_script_delay_max_IsDefined, ScrField_script_delay_min, ScrField_script_delay_max, ScrField_6C6AD902_IsDefined_PIANLUPO (2 times), ScrIface_Jump9E8, ScriptKeyTable_GetArray, PtrVector_Assign_PROLOGUE_45C270, ScrIface_Jump9E8, ScriptKeyTable_GetArray, PtrVector_Assign_PROLOGUE_45C270, DynArray_Shuffle, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Shuffle, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomFloatRange, Scr_Wait, Scr_HashName ("done_firing"), the script interface's Scr_QueueNotify, Scr_HashName ("artillery event over"), the script interface's Scr_QueueNotify, Scr_Free (2 times) (notify hashes 0xFFFFFFFF, 0x3F000000, 0x41E00000, 0xCE166F92, 0x6C6AD902, 0x828396C6, 0x8D3BA799); sets to 1 the bytes +0x4C, +0x8E8, +0x890 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_ArtilleryEvent(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00633C30 push 0xFFFFFFFF
    Push(c, 0x3562E1u);  // 00633C32 push 0x3562E1
    c.eax = R32(c.fs_base);  // 00633C37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00633C3D push eax
    W32(c.fs_base, c.esp);  // 00633C3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00633C45 sub esp, 0x34
    Push(c, c.ebx);  // 00633C48 push ebx
    Push(c, c.ebp);  // 00633C49 push ebp
    c.ebp = 0u;  // 00633C4A xor ebp, ebp
    Push(c, c.esi);  // 00633C4C push esi
    Push(c, c.edi);  // 00633C4D push edi
    W32(c.esp + 0x2Cu, c.ebp);  // 00633C4E mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 00633C52 mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 00633C56 mov [esp+0x34], ebp
    W32(c.esp + 0x4Cu, c.ebp);  // 00633C5A mov [esp+0x4C], ebp
    W32(c.esp + 0x38u, c.ebp);  // 00633C5E mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 00633C62 mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 00633C66 mov [esp+0x40], ebp
    c.ecx = R32(0x921F04u);  // 00633C6A mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x9B4u);  // 00633C70 mov eax, [ecx+0x9B4]
    c.edx = 0u;  // 00633C76 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 00633C7A setnle dl
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00633C7D mov byte ptr [esp+0x4C], 0x01
    c.eax = c.edx;  // 00633C82 mov eax, edx
    if (c.eax == c.ebp) goto loc_00633CB6;  // 00633C86 jz 0x00633CB6
    goto loc_00633C90;  // 00633C88 jmp 0x00633C90
loc_00633C90:
    Push(c, 0x3F000000u);  // 00633C90 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00633C9A);  // 00633C95 call 0x0011E4F0
    c.ecx = R32(0x921F04u);  // 00633C9A mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x9B4u);  // 00633CA0 mov eax, [ecx+0x9B4]
    c.edx = 0u;  // 00633CA6 xor edx, edx
    c.esp = c.esp + 0x4u;  // 00633CA8 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 00633CAD setnle dl
    c.eax = c.edx;  // 00633CB0 mov eax, edx
    if (c.eax != c.ebp) goto loc_00633C90;  // 00633CB4 jnz 0x00633C90
loc_00633CB6:
    Push(c, 0x41E00000u);  // 00633CB6 push 0x41E00000
    W8(c.ecx + 0x8E8u, uint8_t(0x1u));  // 00633CBB mov byte ptr [ecx+0x8E8], 0x01
    CallAt(c, 0x0011E4F0, 0x00633CC7);  // 00633CC2 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00633CC7 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00633CCC add esp, 0x04
    if (c.eax != c.ebp) {  // 00633CD1 jz 0x00633CD8
        c.eax = c.eax + 0x4u;  // 00633CD3 add eax, 0x04
        goto loc_00633CDA;  // 00633CD6 jmp 0x00633CDA
    }
    c.eax = 0u;  // 00633CD8 xor eax, eax
loc_00633CDA:
    c.eax = R32(c.eax);  // 00633CDA mov eax, [eax]
    Push(c, 0xCE166F92u);  // 00633CDC push 0xCE166F92
    Push(c, c.eax);  // 00633CE1 push eax
    CallAt(c, R32(0x9221A4u), 0x00633CE8);  // 00633CE2 call [0x009221A4]
    c.ebx = R32(c.esp + 0x5Cu);  // 00633CE8 mov ebx, [esp+0x5C]
    c.esp = c.esp + 0x4u;  // 00633CEC add esp, 0x04
    c.eax = c.esp;  // 00633CEF mov eax, esp
    W32(c.eax, c.ebx);  // 00633CF1 mov [eax], ebx
    c.eax = c.esp + 0x17u;  // 00633CF3 lea eax, [esp+0x17]
    W32(c.esp + 0x2Cu, c.esp);  // 00633CF7 mov [esp+0x2C], esp
    Push(c, c.eax);  // 00633CFB push eax
    CallAt(c, 0x00190540, 0x00633D01);  // 00633CFC call 0x00190540
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00633D01 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00633D03 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_00633D52;  // 00633D08 jz 0x00633D52
    Push(c, c.ecx);  // 00633D0A push ecx
    c.eax = c.esp;  // 00633D0B mov eax, esp
    c.ecx = c.esp + 0x17u;  // 00633D0D lea ecx, [esp+0x17]
    W32(c.esp + 0x2Cu, c.esp);  // 00633D11 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 00633D15 push ecx
    W32(c.eax, c.ebx);  // 00633D16 mov [eax], ebx
    CallAt(c, 0x0018FB60, 0x00633D1D);  // 00633D18 call 0x0018FB60
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00633D1D mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00633D1F add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_00633D52;  // 00633D24 jz 0x00633D52
    Push(c, c.ecx);  // 00633D26 push ecx
    c.eax = c.esp;  // 00633D27 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00633D29 mov [esp+0x2C], esp
    W32(c.eax, c.ebx);  // 00633D2D mov [eax], ebx
    CallAt(c, 0x001904F0, 0x00633D34);  // 00633D2F call 0x001904F0
    c.edx = R32(c.eax);  // 00633D34 mov edx, [eax]
    c.eax = c.esp;  // 00633D36 mov eax, esp
    W32(c.esp + 0x18u, c.edx);  // 00633D38 mov [esp+0x18], edx
    W32(c.esp + 0x2Cu, c.esp);  // 00633D3C mov [esp+0x2C], esp
    W32(c.eax, c.ebx);  // 00633D40 mov [eax], ebx
    CallAt(c, 0x0018FB10, 0x00633D47);  // 00633D42 call 0x0018FB10
    c.eax = R32(c.eax);  // 00633D47 mov eax, [eax]
    c.esp = c.esp + 0x4u;  // 00633D49 add esp, 0x04
    W32(c.esp + 0x1Cu, c.eax);  // 00633D4C mov [esp+0x1C], eax
    goto loc_00633DC0;  // 00633D50 jmp 0x00633DC0
loc_00633D52:
    Push(c, c.ecx);  // 00633D52 push ecx
    c.eax = c.esp;  // 00633D53 mov eax, esp
    c.esi = c.esp + 0x17u;  // 00633D55 lea esi, [esp+0x17]
    W32(c.esp + 0x2Cu, c.esp);  // 00633D59 mov [esp+0x2C], esp
    W32(c.eax, c.ebx);  // 00633D5D mov [eax], ebx
    CallAt(c, 0x0062FC10, 0x00633D64);  // 00633D5F call 0x0062FC10
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00633D64 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00633D66 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 00633D6B jz 0x00633DA4
        LoadSS(c, 0, R32(0x83EB20u));  // 00633D6D movss xmm0, dword ptr [0x0083EB20]
        c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x40u)));  // 00633D75 cvtsi2ss xmm1, [esp+0x40]
        c.xmm[2] = c.xmm[0];  // 00633D7B movaps xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[1].f[0];  // 00633D7E divss xmm2, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EAF4u));  // 00633D82 mulss xmm1, [0x0083EAF4]
        W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 00633D8A movss [esp+0x14], xmm2
        c.ecx = R32(c.esp + 0x14u);  // 00633D90 mov ecx, [esp+0x14]
        W32(c.esp + 0x24u, c.ecx);  // 00633D94 mov [esp+0x24], ecx
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 00633D98 divss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 00633D9C addss xmm0, [esp+0x24]
        goto loc_00633DBA;  // 00633DA2 jmp 0x00633DBA
    }
    LoadSS(c, 0, R32(0x83EB58u));  // 00633DA4 movss xmm0, dword ptr [0x0083EB58]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00633DAC movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00633DB2 movss xmm0, dword ptr [0x0083EC9C]
loc_00633DBA:
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00633DBA movss [esp+0x1C], xmm0
loc_00633DC0:
    Push(c, c.ecx);  // 00633DC0 push ecx
    c.eax = c.esp;  // 00633DC1 mov eax, esp
    c.esi = c.esp + 0x17u;  // 00633DC3 lea esi, [esp+0x17]
    W32(c.esp + 0x2Cu, c.esp);  // 00633DC7 mov [esp+0x2C], esp
    W32(c.eax, c.ebx);  // 00633DCB mov [eax], ebx
    CallAt(c, 0x0062FC10, 0x00633DD2);  // 00633DCD call 0x0062FC10
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00633DD2 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00633DD4 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 00633DD9 jz 0x00633E03
        Push(c, c.ebx);  // 00633DDB push ebx
        CallAt(c, 0x0011DB20, 0x00633DE1);  // 00633DDC call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00633DE1 add esp, 0x04
        if (c.eax == c.ebp) {  // 00633DE6 jnz 0x00633DED
            c.eax = 0x922E94u;  // 00633DE8 mov eax, 0x922E94
        }
        Push(c, 0x6C6AD902u);  // 00633DED push 0x6C6AD902
        c.ecx = c.eax;  // 00633DF2 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x00633DF9);  // 00633DF4 call 0x0045CD50
        Push(c, c.eax);  // 00633DF9 push eax
        c.ecx = c.esp + 0x3Cu;  // 00633DFA lea ecx, [esp+0x3C]
        CallAt(c, 0x0045C270, 0x00633E03);  // 00633DFE call 0x0045C270
    }
    Push(c, c.ebx);  // 00633E03 push ebx
    CallAt(c, 0x0011DB20, 0x00633E09);  // 00633E04 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00633E09 add esp, 0x04
    if (c.eax == c.ebp) {  // 00633E0E jnz 0x00633E15
        c.eax = 0x922E94u;  // 00633E10 mov eax, 0x922E94
    }
    Push(c, 0x828396C6u);  // 00633E15 push 0x828396C6
    c.ecx = c.eax;  // 00633E1A mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00633E21);  // 00633E1C call 0x0045CD50
    Push(c, c.eax);  // 00633E21 push eax
    c.ecx = c.esp + 0x30u;  // 00633E22 lea ecx, [esp+0x30]
    CallAt(c, 0x0045C270, 0x00633E2B);  // 00633E26 call 0x0045C270
    if (R32(c.esp + 0x30u) == c.ebp) goto loc_0063403C;  // 00633E2F jz 0x0063403C
    if (R32(c.esp + 0x3Cu) != c.ebp) {  // 00633E39 jz 0x00633E48
        c.edx = c.esp + 0x38u;  // 00633E3B lea edx, [esp+0x38]
        Push(c, c.edx);  // 00633E3F push edx
        CallAt(c, 0x001A95E0, 0x00633E45);  // 00633E40 call 0x001A95E0
        c.esp = c.esp + 0x4u;  // 00633E45 add esp, 0x04
    }
    W32(c.esp + 0x20u, c.ebp);  // 00633E48 mov [esp+0x20], ebp
    c.esp = c.esp;  // 00633E4C lea esp, [esp]
loc_00633E50:
    Push(c, c.ebx);  // 00633E50 push ebx
    CallAt(c, 0x0011DB20, 0x00633E56);  // 00633E51 call 0x0011DB20
    c.esi = c.eax;  // 00633E56 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00633E58 add esp, 0x04
    if (c.esi == c.ebp) {  // 00633E5D jnz 0x00633E64
        c.esi = 0x922E94u;  // 00633E5F mov esi, 0x922E94
    }
    Push(c, 0x8D3BA799u);  // 00633E64 push 0x8D3BA799
    c.ecx = c.esi;  // 00633E69 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00633E70);  // 00633E6B call 0x0011DB70
    if (c.eax == c.ebp) {  // 00633E72 jnz 0x00633E86
        c.eax = R32(0x922EC0u);  // 00633E74 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00633E79 push eax
        Push(c, 0x8D3BA799u);  // 00633E7A push 0x8D3BA799
        c.ecx = c.esi;  // 00633E7F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00633E86);  // 00633E81 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00633E86 mov eax, [eax]
    c.edx = R32(c.esp + 0x20u);  // 00633E88 mov edx, [esp+0x20]
    c.ecx = 0u;  // 00633E8C xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 00633E90 setl cl
    c.eax = c.ecx;  // 00633E93 mov eax, ecx
    if (c.eax == c.ebp) goto loc_0063403C;  // 00633E97 jz 0x0063403C
    c.edx = c.esp + 0x2Cu;  // 00633E9D lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00633EA1 push edx
    CallAt(c, 0x001A95E0, 0x00633EA7);  // 00633EA2 call 0x001A95E0
    c.edx = R32(c.esp + 0x38u);  // 00633EA7 mov edx, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 00633EAB add esp, 0x04
    c.edi = 0u;  // 00633EAE xor edi, edi
    ua = c.edx; ub = c.ebp;
    W32(c.esp + 0x18u, c.ebp);  // 00633EB2 mov [esp+0x18], ebp
    if (int32_t(ua) <= int32_t(ub)) goto loc_00634033;  // 00633EB6 jle 0x00634033
    c.esp = c.esp;  // 00633EBC lea esp, [esp]
loc_00633EC0:
    if (R32(c.esp + 0x3Cu) == c.ebp) goto loc_00633F87;  // 00633EC4 jz 0x00633F87
    c.ecx = R32(c.esp + 0x40u);  // 00633ECA mov ecx, [esp+0x40]
    c.eax = R32(c.esp + 0x18u);  // 00633ECE mov eax, [esp+0x18]
    c.eax = c.eax + c.ecx;  // 00633ED2 add eax, ecx
    if (int32_t(c.eax) < int32_t(c.edi)) {  // 00633ED6 jnl 0x00633EDC
        W32(c.esp + 0x18u, c.edi);  // 00633ED8 mov [esp+0x18], edi
    }
    c.eax = R32(0x921F04u);  // 00633EDC mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 00633EE3 jz 0x00633EEE
        c.eax = c.eax + 0x4u;  // 00633EE5 add eax, 0x04
        W32(c.esp + 0x24u, c.eax);  // 00633EE8 mov [esp+0x24], eax
        goto loc_00633EF2;  // 00633EEC jmp 0x00633EF2
    }
    W32(c.esp + 0x24u, c.ebp);  // 00633EEE mov [esp+0x24], ebp
loc_00633EF2:
    c.esi = R32(c.esp + 0x18u);  // 00633EF2 mov esi, [esp+0x18]
    c.esi = c.esi - c.edi;  // 00633EF6 sub esi, edi
    if (c.esi >= c.ecx) {  // 00633EFA jb 0x00633F11
        c.edx = c.esi + 0x4u;  // 00633EFC lea edx, [esi+0x04]
        Push(c, c.edx);  // 00633EFF push edx
        c.eax = c.esi + 0x1u;  // 00633F00 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00633F03 push eax
        c.ecx = c.esp + 0x40u;  // 00633F04 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x00633F0D);  // 00633F08 call 0x00015A90
        c.edx = R32(c.esp + 0x34u);  // 00633F0D mov edx, [esp+0x34]
    }
    ua = c.edi; ub = c.edx;
    c.ecx = R32(c.esp + 0x38u);  // 00633F13 mov ecx, [esp+0x38]
    c.ebx = c.ecx + c.esi * 4;  // 00633F17 lea ebx, [ecx+esi*4]
    if (ua >= ub) {  // 00633F1A jb 0x00633F2D
        c.eax = c.edi + 0x1u;  // 00633F1C lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 00633F1F lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00633F22 push ecx
        Push(c, c.eax);  // 00633F23 push eax
        c.ecx = c.esp + 0x34u;  // 00633F24 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x00633F2D);  // 00633F28 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x2Cu);  // 00633F2D mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x24u);  // 00633F31 mov eax, [esp+0x24]
    c.esi = R32(c.eax);  // 00633F35 mov esi, [eax]
    Push(c, 0x18u);  // 00633F37 push 0x18
    c.ebp = c.edx + c.edi * 4;  // 00633F39 lea ebp, [edx+edi*4]
    CallAt(c, R32(0x922928u), 0x00633F42);  // 00633F3C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00633F42 add esp, 0x04
    if (c.eax != 0) {  // 00633F47 jz 0x00633F6F
        W32(c.eax, 0x80E578u);  // 00633F49 mov dword ptr [eax], 0x80E578
        W32(c.eax + 0x4u, 0x61A430u);  // 00633F4F mov dword ptr [eax+0x04], 0x61A430
        W32(c.eax + 0x8u, c.esi);  // 00633F56 mov [eax+0x08], esi
        c.ecx = R32(c.ebp);  // 00633F59 mov ecx, [ebp]
        W32(c.eax + 0xCu, c.ecx);  // 00633F5C mov [eax+0x0C], ecx
        c.edx = R32(c.ebx);  // 00633F5F mov edx, [ebx]
        W32(c.eax + 0x10u, c.edx);  // 00633F61 mov [eax+0x10], edx
        c.ecx = R32(0x922EBCu);  // 00633F64 mov ecx, [0x00922EBC]
        W32(c.eax + 0x14u, c.ecx);  // 00633F6A mov [eax+0x14], ecx
        goto loc_00633F71;  // 00633F6D jmp 0x00633F71
    }
    c.eax = 0u;  // 00633F6F xor eax, eax
loc_00633F71:
    Push(c, 0x0u);  // 00633F71 push 0x00
    Push(c, c.eax);  // 00633F73 push eax
    Push(c, c.esi);  // 00633F74 push esi
    Push(c, 0x0u);  // 00633F75 push 0x00
    Push(c, 0x0u);  // 00633F77 push 0x00
    Push(c, 0x0u);  // 00633F79 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00633F81);  // 00633F7B call [0x0092216C]
    c.ebx = R32(c.esp + 0x6Cu);  // 00633F81 mov ebx, [esp+0x6C]
    goto loc_00634000;  // 00633F85 jmp 0x00634000
loc_00633F87:
    c.eax = R32(0x921F04u);  // 00633F87 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 00633F8E jz 0x00633F95
        c.esi = c.eax + 0x4u;  // 00633F90 lea esi, [eax+0x04]
        goto loc_00633F97;  // 00633F93 jmp 0x00633F97
    }
    c.esi = 0u;  // 00633F95 xor esi, esi
loc_00633F97:
    if (c.edi >= c.edx) {  // 00633F99 jb 0x00633FAC
        c.eax = c.edi + 0x1u;  // 00633F9B lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 00633F9E lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00633FA1 push ecx
        Push(c, c.eax);  // 00633FA2 push eax
        c.ecx = c.esp + 0x34u;  // 00633FA3 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x00633FAC);  // 00633FA7 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x2Cu);  // 00633FAC mov edx, [esp+0x2C]
    c.esi = R32(c.esi);  // 00633FB0 mov esi, [esi]
    Push(c, 0x18u);  // 00633FB2 push 0x18
    c.ebp = c.edx + c.edi * 4;  // 00633FB4 lea ebp, [edx+edi*4]
    CallAt(c, R32(0x922928u), 0x00633FBD);  // 00633FB7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00633FBD add esp, 0x04
    if (c.eax != 0) {  // 00633FC2 jz 0x00633FEE
        W32(c.eax, 0x80E578u);  // 00633FC4 mov dword ptr [eax], 0x80E578
        W32(c.eax + 0x4u, 0x61A430u);  // 00633FCA mov dword ptr [eax+0x04], 0x61A430
        W32(c.eax + 0x8u, c.esi);  // 00633FD1 mov [eax+0x08], esi
        c.ecx = R32(c.ebp);  // 00633FD4 mov ecx, [ebp]
        W32(c.eax + 0xCu, c.ecx);  // 00633FD7 mov [eax+0x0C], ecx
        c.edx = R32(0x922E84u);  // 00633FDA mov edx, [0x00922E84]
        W32(c.eax + 0x10u, c.edx);  // 00633FE0 mov [eax+0x10], edx
        c.ecx = R32(0x922EBCu);  // 00633FE3 mov ecx, [0x00922EBC]
        W32(c.eax + 0x14u, c.ecx);  // 00633FE9 mov [eax+0x14], ecx
        goto loc_00633FF0;  // 00633FEC jmp 0x00633FF0
    }
    c.eax = 0u;  // 00633FEE xor eax, eax
loc_00633FF0:
    Push(c, 0x0u);  // 00633FF0 push 0x00
    Push(c, c.eax);  // 00633FF2 push eax
    Push(c, c.esi);  // 00633FF3 push esi
    Push(c, 0x0u);  // 00633FF4 push 0x00
    Push(c, 0x0u);  // 00633FF6 push 0x00
    Push(c, 0x0u);  // 00633FF8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00634000);  // 00633FFA call [0x0092216C]
loc_00634000:
    c.edx = R32(c.esp + 0x34u);  // 00634000 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x2Cu);  // 00634004 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 00634008 add esp, 0x18
    Push(c, c.edx);  // 0063400B push edx
    Push(c, c.eax);  // 0063400C push eax
    CallAt(c, R32(0x922238u), 0x00634013);  // 0063400D call [0x00922238]
    FstpF(c, c.esp + 0x30u);  // 00634013 fstp [esp+0x30]
    c.ecx = R32(c.esp + 0x30u);  // 00634017 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 0063401B push ecx
    CallAt(c, 0x0011E4F0, 0x00634021);  // 0063401C call 0x0011E4F0
    c.edx = R32(c.esp + 0x40u);  // 00634021 mov edx, [esp+0x40]
    c.esp = c.esp + 0xCu;  // 00634025 add esp, 0x0C
    c.edi = c.edi + 1u;  // 00634028 inc edi
    c.ebp = 0u;  // 00634029 xor ebp, ebp
    if (int32_t(c.edi) < int32_t(c.edx)) goto loc_00633EC0;  // 0063402D jl 0x00633EC0
loc_00634033:
    W32(c.esp + 0x20u, R32(c.esp + 0x20u) + 1u);  // 00634033 inc [esp+0x20]
    goto loc_00633E50;  // 00634037 jmp 0x00633E50
loc_0063403C:
    c.edx = R32(0x921F04u);  // 0063403C mov edx, [0x00921F04]
    c.eax = c.esp + 0x54u;  // 00634042 lea eax, [esp+0x54]
    Push(c, 0x8115CCu);  // 00634046 push 0x8115CC
    Push(c, c.eax);  // 0063404B push eax
    W8(c.edx + 0x890u, uint8_t(0x1u));  // 0063404C mov byte ptr [edx+0x890], 0x01
    CallAt(c, 0x0011D890, 0x00634058);  // 00634053 call 0x0011D890
    c.eax = R32(c.eax);  // 00634058 mov eax, [eax]
    Push(c, c.eax);  // 0063405A push eax
    Push(c, c.ebx);  // 0063405B push ebx
    CallAt(c, R32(0x9221A4u), 0x00634062);  // 0063405C call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00634062 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 00634067 add esp, 0x10
    if (c.eax != c.ebp) {  // 0063406C jz 0x00634073
        c.esi = c.eax + 0x4u;  // 0063406E lea esi, [eax+0x04]
        goto loc_00634075;  // 00634071 jmp 0x00634075
    }
    c.esi = 0u;  // 00634073 xor esi, esi
loc_00634075:
    c.ecx = c.esp + 0x54u;  // 00634075 lea ecx, [esp+0x54]
    Push(c, 0x80E3B4u);  // 00634079 push 0x80E3B4
    Push(c, c.ecx);  // 0063407E push ecx
    CallAt(c, 0x0011D890, 0x00634084);  // 0063407F call 0x0011D890
    c.eax = R32(c.eax);  // 00634084 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00634086 mov ecx, [esi]
    Push(c, c.eax);  // 00634088 push eax
    Push(c, c.ecx);  // 00634089 push ecx
    CallAt(c, R32(0x9221A4u), 0x00634090);  // 0063408A call [0x009221A4]
    c.eax = R32(c.esp + 0x48u);  // 00634090 mov eax, [esp+0x48]
    c.esp = c.esp + 0x10u;  // 00634094 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 00634099 mov byte ptr [esp+0x4C], 0x00
    if (ua != ub) {  // 0063409E jz 0x006340A9
        Push(c, c.eax);  // 006340A0 push eax
        CallAt(c, 0x002F5E10, 0x006340A6);  // 006340A1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006340A6 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 006340A9 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 006340AF mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua != ub) {  // 006340B7 jz 0x006340C2
        Push(c, c.eax);  // 006340B9 push eax
        CallAt(c, 0x002F5E10, 0x006340BF);  // 006340BA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006340BF add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 006340C2 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 006340C6 pop edi
    c.esi = Pop(c);  // 006340C7 pop esi
    c.ebp = Pop(c);  // 006340C8 pop ebp
    W32(c.fs_base, c.ecx);  // 006340C9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006340D0 pop ebx
    c.esp = c.esp + 0x40u;  // 006340D1 add esp, 0x40
    return Ret(c);  // 006340D4 ret
}

// BroLvl_pianlupo_Wait_QueueNotify_done_firing (00633C8A): calls Scr_Wait (2 times), the script interface's Scr_QueueNotify, ScrField_script_delay_min_IsDefined, ScrField_script_delay_max_IsDefined, ScrField_script_delay_min, ScrField_script_delay_max, ScrField_6C6AD902_IsDefined_PIANLUPO (2 times), ScrIface_Jump9E8, ScriptKeyTable_GetArray, PtrVector_Assign_PROLOGUE_45C270, ScrIface_Jump9E8, ScriptKeyTable_GetArray, PtrVector_Assign_PROLOGUE_45C270, DynArray_Shuffle, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Shuffle, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomFloatRange, Scr_Wait, Scr_HashName ("done_firing"), the script interface's Scr_QueueNotify, Scr_HashName ("artillery event over"), the script interface's Scr_QueueNotify, Scr_Free (2 times) (notify hashes 0x3F000000, 0x41E00000, 0xCE166F92, 0x6C6AD902, 0x828396C6, 0x8D3BA799, 0xFFFFFFFF); sets to 1 the bytes +0x8E8, +0x890 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_Wait_QueueNotify_done_firing(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ebx = c.ebx;  // 00633C8A lea ebx, [ebx]
loc_00633C90:
    Push(c, 0x3F000000u);  // 00633C90 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00633C9A);  // 00633C95 call 0x0011E4F0
    c.ecx = R32(0x921F04u);  // 00633C9A mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x9B4u);  // 00633CA0 mov eax, [ecx+0x9B4]
    c.edx = 0u;  // 00633CA6 xor edx, edx
    c.esp = c.esp + 0x4u;  // 00633CA8 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 00633CAD setnle dl
    c.eax = c.edx;  // 00633CB0 mov eax, edx
    if (c.eax != c.ebp) goto loc_00633C90;  // 00633CB4 jnz 0x00633C90
    Push(c, 0x41E00000u);  // 00633CB6 push 0x41E00000
    W8(c.ecx + 0x8E8u, uint8_t(0x1u));  // 00633CBB mov byte ptr [ecx+0x8E8], 0x01
    CallAt(c, 0x0011E4F0, 0x00633CC7);  // 00633CC2 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00633CC7 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00633CCC add esp, 0x04
    if (c.eax != c.ebp) {  // 00633CD1 jz 0x00633CD8
        c.eax = c.eax + 0x4u;  // 00633CD3 add eax, 0x04
        goto loc_00633CDA;  // 00633CD6 jmp 0x00633CDA
    }
    c.eax = 0u;  // 00633CD8 xor eax, eax
loc_00633CDA:
    c.eax = R32(c.eax);  // 00633CDA mov eax, [eax]
    Push(c, 0xCE166F92u);  // 00633CDC push 0xCE166F92
    Push(c, c.eax);  // 00633CE1 push eax
    CallAt(c, R32(0x9221A4u), 0x00633CE8);  // 00633CE2 call [0x009221A4]
    c.ebx = R32(c.esp + 0x5Cu);  // 00633CE8 mov ebx, [esp+0x5C]
    c.esp = c.esp + 0x4u;  // 00633CEC add esp, 0x04
    c.eax = c.esp;  // 00633CEF mov eax, esp
    W32(c.eax, c.ebx);  // 00633CF1 mov [eax], ebx
    c.eax = c.esp + 0x17u;  // 00633CF3 lea eax, [esp+0x17]
    W32(c.esp + 0x2Cu, c.esp);  // 00633CF7 mov [esp+0x2C], esp
    Push(c, c.eax);  // 00633CFB push eax
    CallAt(c, 0x00190540, 0x00633D01);  // 00633CFC call 0x00190540
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00633D01 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00633D03 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_00633D52;  // 00633D08 jz 0x00633D52
    Push(c, c.ecx);  // 00633D0A push ecx
    c.eax = c.esp;  // 00633D0B mov eax, esp
    c.ecx = c.esp + 0x17u;  // 00633D0D lea ecx, [esp+0x17]
    W32(c.esp + 0x2Cu, c.esp);  // 00633D11 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 00633D15 push ecx
    W32(c.eax, c.ebx);  // 00633D16 mov [eax], ebx
    CallAt(c, 0x0018FB60, 0x00633D1D);  // 00633D18 call 0x0018FB60
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00633D1D mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00633D1F add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_00633D52;  // 00633D24 jz 0x00633D52
    Push(c, c.ecx);  // 00633D26 push ecx
    c.eax = c.esp;  // 00633D27 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00633D29 mov [esp+0x2C], esp
    W32(c.eax, c.ebx);  // 00633D2D mov [eax], ebx
    CallAt(c, 0x001904F0, 0x00633D34);  // 00633D2F call 0x001904F0
    c.edx = R32(c.eax);  // 00633D34 mov edx, [eax]
    c.eax = c.esp;  // 00633D36 mov eax, esp
    W32(c.esp + 0x18u, c.edx);  // 00633D38 mov [esp+0x18], edx
    W32(c.esp + 0x2Cu, c.esp);  // 00633D3C mov [esp+0x2C], esp
    W32(c.eax, c.ebx);  // 00633D40 mov [eax], ebx
    CallAt(c, 0x0018FB10, 0x00633D47);  // 00633D42 call 0x0018FB10
    c.eax = R32(c.eax);  // 00633D47 mov eax, [eax]
    c.esp = c.esp + 0x4u;  // 00633D49 add esp, 0x04
    W32(c.esp + 0x1Cu, c.eax);  // 00633D4C mov [esp+0x1C], eax
    goto loc_00633DC0;  // 00633D50 jmp 0x00633DC0
loc_00633D52:
    Push(c, c.ecx);  // 00633D52 push ecx
    c.eax = c.esp;  // 00633D53 mov eax, esp
    c.esi = c.esp + 0x17u;  // 00633D55 lea esi, [esp+0x17]
    W32(c.esp + 0x2Cu, c.esp);  // 00633D59 mov [esp+0x2C], esp
    W32(c.eax, c.ebx);  // 00633D5D mov [eax], ebx
    CallAt(c, 0x0062FC10, 0x00633D64);  // 00633D5F call 0x0062FC10
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00633D64 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00633D66 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 00633D6B jz 0x00633DA4
        LoadSS(c, 0, R32(0x83EB20u));  // 00633D6D movss xmm0, dword ptr [0x0083EB20]
        c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x40u)));  // 00633D75 cvtsi2ss xmm1, [esp+0x40]
        c.xmm[2] = c.xmm[0];  // 00633D7B movaps xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[1].f[0];  // 00633D7E divss xmm2, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EAF4u));  // 00633D82 mulss xmm1, [0x0083EAF4]
        W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 00633D8A movss [esp+0x14], xmm2
        c.ecx = R32(c.esp + 0x14u);  // 00633D90 mov ecx, [esp+0x14]
        W32(c.esp + 0x24u, c.ecx);  // 00633D94 mov [esp+0x24], ecx
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 00633D98 divss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 00633D9C addss xmm0, [esp+0x24]
        goto loc_00633DBA;  // 00633DA2 jmp 0x00633DBA
    }
    LoadSS(c, 0, R32(0x83EB58u));  // 00633DA4 movss xmm0, dword ptr [0x0083EB58]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00633DAC movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00633DB2 movss xmm0, dword ptr [0x0083EC9C]
loc_00633DBA:
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00633DBA movss [esp+0x1C], xmm0
loc_00633DC0:
    Push(c, c.ecx);  // 00633DC0 push ecx
    c.eax = c.esp;  // 00633DC1 mov eax, esp
    c.esi = c.esp + 0x17u;  // 00633DC3 lea esi, [esp+0x17]
    W32(c.esp + 0x2Cu, c.esp);  // 00633DC7 mov [esp+0x2C], esp
    W32(c.eax, c.ebx);  // 00633DCB mov [eax], ebx
    CallAt(c, 0x0062FC10, 0x00633DD2);  // 00633DCD call 0x0062FC10
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00633DD2 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00633DD4 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 00633DD9 jz 0x00633E03
        Push(c, c.ebx);  // 00633DDB push ebx
        CallAt(c, 0x0011DB20, 0x00633DE1);  // 00633DDC call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00633DE1 add esp, 0x04
        if (c.eax == c.ebp) {  // 00633DE6 jnz 0x00633DED
            c.eax = 0x922E94u;  // 00633DE8 mov eax, 0x922E94
        }
        Push(c, 0x6C6AD902u);  // 00633DED push 0x6C6AD902
        c.ecx = c.eax;  // 00633DF2 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x00633DF9);  // 00633DF4 call 0x0045CD50
        Push(c, c.eax);  // 00633DF9 push eax
        c.ecx = c.esp + 0x3Cu;  // 00633DFA lea ecx, [esp+0x3C]
        CallAt(c, 0x0045C270, 0x00633E03);  // 00633DFE call 0x0045C270
    }
    Push(c, c.ebx);  // 00633E03 push ebx
    CallAt(c, 0x0011DB20, 0x00633E09);  // 00633E04 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00633E09 add esp, 0x04
    if (c.eax == c.ebp) {  // 00633E0E jnz 0x00633E15
        c.eax = 0x922E94u;  // 00633E10 mov eax, 0x922E94
    }
    Push(c, 0x828396C6u);  // 00633E15 push 0x828396C6
    c.ecx = c.eax;  // 00633E1A mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00633E21);  // 00633E1C call 0x0045CD50
    Push(c, c.eax);  // 00633E21 push eax
    c.ecx = c.esp + 0x30u;  // 00633E22 lea ecx, [esp+0x30]
    CallAt(c, 0x0045C270, 0x00633E2B);  // 00633E26 call 0x0045C270
    if (R32(c.esp + 0x30u) == c.ebp) goto loc_0063403C;  // 00633E2F jz 0x0063403C
    if (R32(c.esp + 0x3Cu) != c.ebp) {  // 00633E39 jz 0x00633E48
        c.edx = c.esp + 0x38u;  // 00633E3B lea edx, [esp+0x38]
        Push(c, c.edx);  // 00633E3F push edx
        CallAt(c, 0x001A95E0, 0x00633E45);  // 00633E40 call 0x001A95E0
        c.esp = c.esp + 0x4u;  // 00633E45 add esp, 0x04
    }
    W32(c.esp + 0x20u, c.ebp);  // 00633E48 mov [esp+0x20], ebp
    c.esp = c.esp;  // 00633E4C lea esp, [esp]
loc_00633E50:
    Push(c, c.ebx);  // 00633E50 push ebx
    CallAt(c, 0x0011DB20, 0x00633E56);  // 00633E51 call 0x0011DB20
    c.esi = c.eax;  // 00633E56 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00633E58 add esp, 0x04
    if (c.esi == c.ebp) {  // 00633E5D jnz 0x00633E64
        c.esi = 0x922E94u;  // 00633E5F mov esi, 0x922E94
    }
    Push(c, 0x8D3BA799u);  // 00633E64 push 0x8D3BA799
    c.ecx = c.esi;  // 00633E69 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00633E70);  // 00633E6B call 0x0011DB70
    if (c.eax == c.ebp) {  // 00633E72 jnz 0x00633E86
        c.eax = R32(0x922EC0u);  // 00633E74 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00633E79 push eax
        Push(c, 0x8D3BA799u);  // 00633E7A push 0x8D3BA799
        c.ecx = c.esi;  // 00633E7F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00633E86);  // 00633E81 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00633E86 mov eax, [eax]
    c.edx = R32(c.esp + 0x20u);  // 00633E88 mov edx, [esp+0x20]
    c.ecx = 0u;  // 00633E8C xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 00633E90 setl cl
    c.eax = c.ecx;  // 00633E93 mov eax, ecx
    if (c.eax == c.ebp) goto loc_0063403C;  // 00633E97 jz 0x0063403C
    c.edx = c.esp + 0x2Cu;  // 00633E9D lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00633EA1 push edx
    CallAt(c, 0x001A95E0, 0x00633EA7);  // 00633EA2 call 0x001A95E0
    c.edx = R32(c.esp + 0x38u);  // 00633EA7 mov edx, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 00633EAB add esp, 0x04
    c.edi = 0u;  // 00633EAE xor edi, edi
    ua = c.edx; ub = c.ebp;
    W32(c.esp + 0x18u, c.ebp);  // 00633EB2 mov [esp+0x18], ebp
    if (int32_t(ua) <= int32_t(ub)) goto loc_00634033;  // 00633EB6 jle 0x00634033
    c.esp = c.esp;  // 00633EBC lea esp, [esp]
loc_00633EC0:
    if (R32(c.esp + 0x3Cu) == c.ebp) goto loc_00633F87;  // 00633EC4 jz 0x00633F87
    c.ecx = R32(c.esp + 0x40u);  // 00633ECA mov ecx, [esp+0x40]
    c.eax = R32(c.esp + 0x18u);  // 00633ECE mov eax, [esp+0x18]
    c.eax = c.eax + c.ecx;  // 00633ED2 add eax, ecx
    if (int32_t(c.eax) < int32_t(c.edi)) {  // 00633ED6 jnl 0x00633EDC
        W32(c.esp + 0x18u, c.edi);  // 00633ED8 mov [esp+0x18], edi
    }
    c.eax = R32(0x921F04u);  // 00633EDC mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 00633EE3 jz 0x00633EEE
        c.eax = c.eax + 0x4u;  // 00633EE5 add eax, 0x04
        W32(c.esp + 0x24u, c.eax);  // 00633EE8 mov [esp+0x24], eax
        goto loc_00633EF2;  // 00633EEC jmp 0x00633EF2
    }
    W32(c.esp + 0x24u, c.ebp);  // 00633EEE mov [esp+0x24], ebp
loc_00633EF2:
    c.esi = R32(c.esp + 0x18u);  // 00633EF2 mov esi, [esp+0x18]
    c.esi = c.esi - c.edi;  // 00633EF6 sub esi, edi
    if (c.esi >= c.ecx) {  // 00633EFA jb 0x00633F11
        c.edx = c.esi + 0x4u;  // 00633EFC lea edx, [esi+0x04]
        Push(c, c.edx);  // 00633EFF push edx
        c.eax = c.esi + 0x1u;  // 00633F00 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00633F03 push eax
        c.ecx = c.esp + 0x40u;  // 00633F04 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x00633F0D);  // 00633F08 call 0x00015A90
        c.edx = R32(c.esp + 0x34u);  // 00633F0D mov edx, [esp+0x34]
    }
    ua = c.edi; ub = c.edx;
    c.ecx = R32(c.esp + 0x38u);  // 00633F13 mov ecx, [esp+0x38]
    c.ebx = c.ecx + c.esi * 4;  // 00633F17 lea ebx, [ecx+esi*4]
    if (ua >= ub) {  // 00633F1A jb 0x00633F2D
        c.eax = c.edi + 0x1u;  // 00633F1C lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 00633F1F lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00633F22 push ecx
        Push(c, c.eax);  // 00633F23 push eax
        c.ecx = c.esp + 0x34u;  // 00633F24 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x00633F2D);  // 00633F28 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x2Cu);  // 00633F2D mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x24u);  // 00633F31 mov eax, [esp+0x24]
    c.esi = R32(c.eax);  // 00633F35 mov esi, [eax]
    Push(c, 0x18u);  // 00633F37 push 0x18
    c.ebp = c.edx + c.edi * 4;  // 00633F39 lea ebp, [edx+edi*4]
    CallAt(c, R32(0x922928u), 0x00633F42);  // 00633F3C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00633F42 add esp, 0x04
    if (c.eax != 0) {  // 00633F47 jz 0x00633F6F
        W32(c.eax, 0x80E578u);  // 00633F49 mov dword ptr [eax], 0x80E578
        W32(c.eax + 0x4u, 0x61A430u);  // 00633F4F mov dword ptr [eax+0x04], 0x61A430
        W32(c.eax + 0x8u, c.esi);  // 00633F56 mov [eax+0x08], esi
        c.ecx = R32(c.ebp);  // 00633F59 mov ecx, [ebp]
        W32(c.eax + 0xCu, c.ecx);  // 00633F5C mov [eax+0x0C], ecx
        c.edx = R32(c.ebx);  // 00633F5F mov edx, [ebx]
        W32(c.eax + 0x10u, c.edx);  // 00633F61 mov [eax+0x10], edx
        c.ecx = R32(0x922EBCu);  // 00633F64 mov ecx, [0x00922EBC]
        W32(c.eax + 0x14u, c.ecx);  // 00633F6A mov [eax+0x14], ecx
        goto loc_00633F71;  // 00633F6D jmp 0x00633F71
    }
    c.eax = 0u;  // 00633F6F xor eax, eax
loc_00633F71:
    Push(c, 0x0u);  // 00633F71 push 0x00
    Push(c, c.eax);  // 00633F73 push eax
    Push(c, c.esi);  // 00633F74 push esi
    Push(c, 0x0u);  // 00633F75 push 0x00
    Push(c, 0x0u);  // 00633F77 push 0x00
    Push(c, 0x0u);  // 00633F79 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00633F81);  // 00633F7B call [0x0092216C]
    c.ebx = R32(c.esp + 0x6Cu);  // 00633F81 mov ebx, [esp+0x6C]
    goto loc_00634000;  // 00633F85 jmp 0x00634000
loc_00633F87:
    c.eax = R32(0x921F04u);  // 00633F87 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 00633F8E jz 0x00633F95
        c.esi = c.eax + 0x4u;  // 00633F90 lea esi, [eax+0x04]
        goto loc_00633F97;  // 00633F93 jmp 0x00633F97
    }
    c.esi = 0u;  // 00633F95 xor esi, esi
loc_00633F97:
    if (c.edi >= c.edx) {  // 00633F99 jb 0x00633FAC
        c.eax = c.edi + 0x1u;  // 00633F9B lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 00633F9E lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00633FA1 push ecx
        Push(c, c.eax);  // 00633FA2 push eax
        c.ecx = c.esp + 0x34u;  // 00633FA3 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x00633FAC);  // 00633FA7 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x2Cu);  // 00633FAC mov edx, [esp+0x2C]
    c.esi = R32(c.esi);  // 00633FB0 mov esi, [esi]
    Push(c, 0x18u);  // 00633FB2 push 0x18
    c.ebp = c.edx + c.edi * 4;  // 00633FB4 lea ebp, [edx+edi*4]
    CallAt(c, R32(0x922928u), 0x00633FBD);  // 00633FB7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00633FBD add esp, 0x04
    if (c.eax != 0) {  // 00633FC2 jz 0x00633FEE
        W32(c.eax, 0x80E578u);  // 00633FC4 mov dword ptr [eax], 0x80E578
        W32(c.eax + 0x4u, 0x61A430u);  // 00633FCA mov dword ptr [eax+0x04], 0x61A430
        W32(c.eax + 0x8u, c.esi);  // 00633FD1 mov [eax+0x08], esi
        c.ecx = R32(c.ebp);  // 00633FD4 mov ecx, [ebp]
        W32(c.eax + 0xCu, c.ecx);  // 00633FD7 mov [eax+0x0C], ecx
        c.edx = R32(0x922E84u);  // 00633FDA mov edx, [0x00922E84]
        W32(c.eax + 0x10u, c.edx);  // 00633FE0 mov [eax+0x10], edx
        c.ecx = R32(0x922EBCu);  // 00633FE3 mov ecx, [0x00922EBC]
        W32(c.eax + 0x14u, c.ecx);  // 00633FE9 mov [eax+0x14], ecx
        goto loc_00633FF0;  // 00633FEC jmp 0x00633FF0
    }
    c.eax = 0u;  // 00633FEE xor eax, eax
loc_00633FF0:
    Push(c, 0x0u);  // 00633FF0 push 0x00
    Push(c, c.eax);  // 00633FF2 push eax
    Push(c, c.esi);  // 00633FF3 push esi
    Push(c, 0x0u);  // 00633FF4 push 0x00
    Push(c, 0x0u);  // 00633FF6 push 0x00
    Push(c, 0x0u);  // 00633FF8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00634000);  // 00633FFA call [0x0092216C]
loc_00634000:
    c.edx = R32(c.esp + 0x34u);  // 00634000 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x2Cu);  // 00634004 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 00634008 add esp, 0x18
    Push(c, c.edx);  // 0063400B push edx
    Push(c, c.eax);  // 0063400C push eax
    CallAt(c, R32(0x922238u), 0x00634013);  // 0063400D call [0x00922238]
    FstpF(c, c.esp + 0x30u);  // 00634013 fstp [esp+0x30]
    c.ecx = R32(c.esp + 0x30u);  // 00634017 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 0063401B push ecx
    CallAt(c, 0x0011E4F0, 0x00634021);  // 0063401C call 0x0011E4F0
    c.edx = R32(c.esp + 0x40u);  // 00634021 mov edx, [esp+0x40]
    c.esp = c.esp + 0xCu;  // 00634025 add esp, 0x0C
    c.edi = c.edi + 1u;  // 00634028 inc edi
    c.ebp = 0u;  // 00634029 xor ebp, ebp
    if (int32_t(c.edi) < int32_t(c.edx)) goto loc_00633EC0;  // 0063402D jl 0x00633EC0
loc_00634033:
    W32(c.esp + 0x20u, R32(c.esp + 0x20u) + 1u);  // 00634033 inc [esp+0x20]
    goto loc_00633E50;  // 00634037 jmp 0x00633E50
loc_0063403C:
    c.edx = R32(0x921F04u);  // 0063403C mov edx, [0x00921F04]
    c.eax = c.esp + 0x54u;  // 00634042 lea eax, [esp+0x54]
    Push(c, 0x8115CCu);  // 00634046 push 0x8115CC
    Push(c, c.eax);  // 0063404B push eax
    W8(c.edx + 0x890u, uint8_t(0x1u));  // 0063404C mov byte ptr [edx+0x890], 0x01
    CallAt(c, 0x0011D890, 0x00634058);  // 00634053 call 0x0011D890
    c.eax = R32(c.eax);  // 00634058 mov eax, [eax]
    Push(c, c.eax);  // 0063405A push eax
    Push(c, c.ebx);  // 0063405B push ebx
    CallAt(c, R32(0x9221A4u), 0x00634062);  // 0063405C call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00634062 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 00634067 add esp, 0x10
    if (c.eax != c.ebp) {  // 0063406C jz 0x00634073
        c.esi = c.eax + 0x4u;  // 0063406E lea esi, [eax+0x04]
        goto loc_00634075;  // 00634071 jmp 0x00634075
    }
    c.esi = 0u;  // 00634073 xor esi, esi
loc_00634075:
    c.ecx = c.esp + 0x54u;  // 00634075 lea ecx, [esp+0x54]
    Push(c, 0x80E3B4u);  // 00634079 push 0x80E3B4
    Push(c, c.ecx);  // 0063407E push ecx
    CallAt(c, 0x0011D890, 0x00634084);  // 0063407F call 0x0011D890
    c.eax = R32(c.eax);  // 00634084 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00634086 mov ecx, [esi]
    Push(c, c.eax);  // 00634088 push eax
    Push(c, c.ecx);  // 00634089 push ecx
    CallAt(c, R32(0x9221A4u), 0x00634090);  // 0063408A call [0x009221A4]
    c.eax = R32(c.esp + 0x48u);  // 00634090 mov eax, [esp+0x48]
    c.esp = c.esp + 0x10u;  // 00634094 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 00634099 mov byte ptr [esp+0x4C], 0x00
    if (ua != ub) {  // 0063409E jz 0x006340A9
        Push(c, c.eax);  // 006340A0 push eax
        CallAt(c, 0x002F5E10, 0x006340A6);  // 006340A1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006340A6 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 006340A9 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 006340AF mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua != ub) {  // 006340B7 jz 0x006340C2
        Push(c, c.eax);  // 006340B9 push eax
        CallAt(c, 0x002F5E10, 0x006340BF);  // 006340BA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006340BF add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 006340C2 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 006340C6 pop edi
    c.esi = Pop(c);  // 006340C7 pop esi
    c.ebp = Pop(c);  // 006340C8 pop ebp
    W32(c.fs_base, c.ecx);  // 006340C9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006340D0 pop ebx
    c.esp = c.esp + 0x40u;  // 006340D1 add esp, 0x40
    return Ret(c);  // 006340D4 ret
}

// Bro_pianlupo__event5_ruins_spawn1 (006363B0): calls the script interface's GScr_GetEntArray ("ev5_ruins_spawn_trig1"), Scr_HashName ("piano_lupo::event5_ruins_spawn1"), the script interface's GScr_GetEntVar, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_MVT_05_MoveIn"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_GetEntArray ("ev5_ruins_spawners1"), DynArray_Resize, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_7e4, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_BLO_TAC_11_SpreadOutF"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_HAW_DEN_Watchout"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_DEN_BLO_Watchthatf"), the script interface's GScr_GetEntArray ("ev5_ruins_spawn_trig1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; threads of BroLvl_piano_lupo_Event5FarDrones, BroLvl_piano_lupo_Event5RuinsWave2, BroLvl_piano_lupo_Event5RuinsWave2Trigger; in an SEH frame, its script strings released
void Bro_pianlupo__event5_ruins_spawn1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006363B0 push 0xFFFFFFFF
    Push(c, 0x356387u);  // 006363B2 push 0x356387
    c.eax = R32(c.fs_base);  // 006363B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006363BD push eax
    W32(c.fs_base, c.esp);  // 006363BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 006363C5 sub esp, 0x18
    Push(c, c.ebx);  // 006363C8 push ebx
    Push(c, c.ebp);  // 006363C9 push ebp
    Push(c, c.esi);  // 006363CA push esi
    Push(c, c.edi);  // 006363CB push edi
    Push(c, 0x80E3CCu);  // 006363CC push 0x80E3CC
    c.ecx = c.esp + 0x14u;  // 006363D1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006363DA);  // 006363D5 call 0x0011EB50
    c.ebx = 0u;  // 006363DA xor ebx, ebx
    Push(c, c.ebx);  // 006363DC push ebx
    Push(c, c.ebx);  // 006363DD push ebx
    Push(c, c.ebx);  // 006363DE push ebx
    c.eax = c.esp + 0x1Cu;  // 006363DF lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006363E3 push 0xD786B4C
    Push(c, c.eax);  // 006363E8 push eax
    W32(c.esp + 0x44u, c.ebx);  // 006363E9 mov [esp+0x44], ebx
    CallAt(c, R32(0x9221C4u), 0x006363F3);  // 006363ED call [0x009221C4]
    c.ecx = c.esp + 0x2Cu;  // 006363F3 lea ecx, [esp+0x2C]
    Push(c, 0x811684u);  // 006363F7 push 0x811684
    Push(c, c.ecx);  // 006363FC push ecx
    c.esi = c.eax;  // 006363FD mov esi, eax
    CallAt(c, 0x0011D890, 0x00636404);  // 006363FF call 0x0011D890
    c.eax = R32(c.eax);  // 00636404 mov eax, [eax]
    Push(c, c.eax);  // 00636406 push eax
    Push(c, 0xE2A210CFu);  // 00636407 push 0xE2A210CF
    Push(c, c.esi);  // 0063640C push esi
    CallAt(c, R32(0x9221C0u), 0x00636413);  // 0063640D call [0x009221C0]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00636413 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x28u;  // 00636416 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 00636419 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 0063641D mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x00636426);  // 00636421 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00636426 mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 0063642D jz 0x00636434
        c.eax = c.eax + 0x4u;  // 0063642F add eax, 0x04
        goto loc_00636436;  // 00636432 jmp 0x00636436
    }
    c.eax = 0u;  // 00636434 xor eax, eax
loc_00636436:
    c.esi = R32(c.eax);  // 00636436 mov esi, [eax]
    Push(c, 0xCu);  // 00636438 push 0x0C
    CallAt(c, R32(0x922928u), 0x00636440);  // 0063643A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00636440 add esp, 0x04
    if (c.eax != c.ebx) {  // 00636445 jz 0x00636459
        W32(c.eax, 0x7F5BA0u);  // 00636447 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60DDA0u);  // 0063644D mov dword ptr [eax+0x04], 0x60DDA0
        W32(c.eax + 0x8u, c.esi);  // 00636454 mov [eax+0x08], esi
        goto loc_0063645B;  // 00636457 jmp 0x0063645B
    }
    c.eax = 0u;  // 00636459 xor eax, eax
loc_0063645B:
    Push(c, c.ebx);  // 0063645B push ebx
    Push(c, c.eax);  // 0063645C push eax
    Push(c, c.esi);  // 0063645D push esi
    Push(c, c.ebx);  // 0063645E push ebx
    Push(c, c.ebx);  // 0063645F push ebx
    Push(c, c.ebx);  // 00636460 push ebx
    CallAt(c, R32(0x92216Cu), 0x00636467);  // 00636461 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00636467 add esp, 0x18
    Push(c, 0x810A1Cu);  // 0063646A push 0x810A1C
    c.ecx = c.esp + 0x14u;  // 0063646F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00636478);  // 00636473 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00636478 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0063647E mov eax, [edx+0x880]
    Push(c, c.ebx);  // 00636484 push ebx
    Push(c, c.ebx);  // 00636485 push ebx
    c.ecx = c.esp + 0x18u;  // 00636486 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0063648A push ecx
    c.edi = 0x1u;  // 0063648B mov edi, 0x01
    Push(c, c.eax);  // 00636490 push eax
    W32(c.esp + 0x40u, c.edi);  // 00636491 mov [esp+0x40], edi
    CallAt(c, R32(0x92220Cu), 0x0063649B);  // 00636495 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0063649B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0063649E lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 006364A2 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x006364AB);  // 006364A6 call 0x0011D640
    W32(c.esp + 0x1Cu, c.ebx);  // 006364AB mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 006364AF mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006364B3 mov [esp+0x24], ebx
    c.edx = R32(0x921F04u);  // 006364B7 mov edx, [0x00921F04]
    W32(c.edx + 0x938u, c.ebx);  // 006364BD mov [edx+0x938], ebx
    c.eax = R32(0x921F04u);  // 006364C3 mov eax, [0x00921F04]
    W32(c.eax + 0x85Cu, c.ebx);  // 006364C8 mov [eax+0x85C], ebx
    c.eax = R32(0x921F04u);  // 006364CE mov eax, [0x00921F04]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x30u, 0x2u);  // 006364D5 mov dword ptr [esp+0x30], 0x02
    if (ua != ub) {  // 006364DD jz 0x006364E4
        c.eax = c.eax + 0x4u;  // 006364DF add eax, 0x04
        goto loc_006364E6;  // 006364E2 jmp 0x006364E6
    }
    c.eax = 0u;  // 006364E4 xor eax, eax
loc_006364E6:
    c.esi = R32(c.eax);  // 006364E6 mov esi, [eax]
    Push(c, 0xCu);  // 006364E8 push 0x0C
    CallAt(c, R32(0x922928u), 0x006364F0);  // 006364EA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006364F0 add esp, 0x04
    if (c.eax != c.ebx) {  // 006364F5 jz 0x00636509
        W32(c.eax, 0x7F5BA0u);  // 006364F7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x632170u);  // 006364FD mov dword ptr [eax+0x04], 0x632170
        W32(c.eax + 0x8u, c.esi);  // 00636504 mov [eax+0x08], esi
        goto loc_0063650B;  // 00636507 jmp 0x0063650B
    }
    c.eax = 0u;  // 00636509 xor eax, eax
loc_0063650B:
    Push(c, c.ebx);  // 0063650B push ebx
    Push(c, c.eax);  // 0063650C push eax
    Push(c, c.esi);  // 0063650D push esi
    Push(c, c.ebx);  // 0063650E push ebx
    Push(c, c.ebx);  // 0063650F push ebx
    Push(c, c.ebx);  // 00636510 push ebx
    CallAt(c, R32(0x92216Cu), 0x00636517);  // 00636511 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00636517 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0063651C add esp, 0x18
    if (c.eax != c.ebx) {  // 00636521 jz 0x00636528
        c.eax = c.eax + 0x4u;  // 00636523 add eax, 0x04
        goto loc_0063652A;  // 00636526 jmp 0x0063652A
    }
    c.eax = 0u;  // 00636528 xor eax, eax
loc_0063652A:
    c.esi = R32(c.eax);  // 0063652A mov esi, [eax]
    Push(c, 0xCu);  // 0063652C push 0x0C
    CallAt(c, R32(0x922928u), 0x00636534);  // 0063652E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00636534 add esp, 0x04
    if (c.eax != c.ebx) {  // 00636539 jz 0x0063654D
        W32(c.eax, 0x7F5BA0u);  // 0063653B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x631E00u);  // 00636541 mov dword ptr [eax+0x04], 0x631E00
        W32(c.eax + 0x8u, c.esi);  // 00636548 mov [eax+0x08], esi
        goto loc_0063654F;  // 0063654B jmp 0x0063654F
    }
    c.eax = 0u;  // 0063654D xor eax, eax
loc_0063654F:
    Push(c, c.ebx);  // 0063654F push ebx
    Push(c, c.eax);  // 00636550 push eax
    Push(c, c.esi);  // 00636551 push esi
    Push(c, c.ebx);  // 00636552 push ebx
    Push(c, c.ebx);  // 00636553 push ebx
    Push(c, c.ebx);  // 00636554 push ebx
    CallAt(c, R32(0x92216Cu), 0x0063655B);  // 00636555 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0063655B add esp, 0x18
    Push(c, 0x811670u);  // 0063655E push 0x811670
    c.ecx = c.esp + 0x14u;  // 00636563 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063656C);  // 00636567 call 0x0011EB50
    Push(c, c.ebx);  // 0063656C push ebx
    c.ecx = c.esp + 0x20u;  // 0063656D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00636571 push ecx
    c.eax = 0xD786B4Cu;  // 00636572 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00636577 push eax
    c.edx = c.esp + 0x1Cu;  // 00636578 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0063657C push edx
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 0063657D mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011F5D0, 0x00636587);  // 00636582 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00636587 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0063658A lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 0063658E mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x00636598);  // 00636593 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 00636598 mov ecx, [esp+0x24]
    c.eax = 0u;  // 0063659C xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006365A0 setnle al
    if (c.eax == c.ebx) goto loc_00636693;  // 006365A5 jz 0x00636693
    goto loc_006365B0;  // 006365AB jmp 0x006365B0
loc_006365B0:
    c.ebp = c.edi - 0x1u;  // 006365B0 lea ebp, [edi-0x01]
    if (c.ebp < c.ecx) {  // 006365B5 jnb 0x006365BF
        c.eax = R32(c.esp + 0x1Cu);  // 006365B7 mov eax, [esp+0x1C]
        c.eax = c.eax + c.ebx;  // 006365BB add eax, ebx
        goto loc_006365D4;  // 006365BD jmp 0x006365D4
    }
    c.ecx = c.edi + 0x3u;  // 006365BF lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 006365C2 push ecx
    Push(c, c.edi);  // 006365C3 push edi
    c.ecx = c.esp + 0x24u;  // 006365C4 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006365CD);  // 006365C8 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 006365CD mov edx, [esp+0x1C]
    c.eax = c.ebx + c.edx * 1;  // 006365D1 lea eax, [ebx+edx*1]
loc_006365D4:
    c.eax = R32(c.eax);  // 006365D4 mov eax, [eax]
    Push(c, 0x0u);  // 006365D6 push 0x00
    Push(c, c.eax);  // 006365D8 push eax
    CallAt(c, R32(0x922520u), 0x006365DF);  // 006365D9 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006365DF add esp, 0x08
    Push(c, 0x7F6000u);  // 006365E2 push 0x7F6000
    Push(c, c.ecx);  // 006365E7 push ecx
    c.esi = c.eax;  // 006365E8 mov esi, eax
    c.eax = c.esp;  // 006365EA mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006365EC mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 006365F0 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006365F7);  // 006365F2 call 0x0011E750
    Push(c, 0x40800000u);  // 006365F7 push 0x40800000
    Push(c, c.esi);  // 006365FC push esi
    CallAt(c, R32(0x922DF4u), 0x00636603);  // 006365FD call [0x00922DF4]
    Push(c, 0x461C4000u);  // 00636603 push 0x461C4000
    Push(c, c.esi);  // 00636608 push esi
    CallAt(c, R32(0x922D0Cu), 0x0063660F);  // 00636609 call [0x00922D0C]
    c.eax = R32(c.esp + 0x3Cu);  // 0063660F mov eax, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 00636613 add esp, 0x18
    if (c.ebp < c.eax) {  // 00636618 jnb 0x00636623
        c.eax = R32(c.esp + 0x1Cu);  // 0063661A mov eax, [esp+0x1C]
        c.ebp = c.ebx + c.eax * 1;  // 0063661E lea ebp, [ebx+eax*1]
        goto loc_00636638;  // 00636621 jmp 0x00636638
    }
    c.ecx = c.edi + 0x3u;  // 00636623 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 00636626 push ecx
    Push(c, c.edi);  // 00636627 push edi
    c.ecx = c.esp + 0x24u;  // 00636628 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00636631);  // 0063662C call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 00636631 mov edx, [esp+0x1C]
    c.ebp = c.ebx + c.edx * 1;  // 00636635 lea ebp, [ebx+edx*1]
loc_00636638:
    Push(c, 0x10u);  // 00636638 push 0x10
    CallAt(c, R32(0x922928u), 0x00636640);  // 0063663A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00636640 add esp, 0x04
    if (c.eax != 0) {  // 00636645 jz 0x0063665F
        W32(c.eax, 0x7F4A28u);  // 00636647 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x613800u);  // 0063664D mov dword ptr [eax+0x04], 0x613800
        W32(c.eax + 0x8u, c.esi);  // 00636654 mov [eax+0x08], esi
        c.ecx = R32(c.ebp);  // 00636657 mov ecx, [ebp]
        W32(c.eax + 0xCu, c.ecx);  // 0063665A mov [eax+0x0C], ecx
        goto loc_00636661;  // 0063665D jmp 0x00636661
    }
    c.eax = 0u;  // 0063665F xor eax, eax
loc_00636661:
    Push(c, 0x0u);  // 00636661 push 0x00
    Push(c, c.eax);  // 00636663 push eax
    Push(c, c.esi);  // 00636664 push esi
    Push(c, 0x0u);  // 00636665 push 0x00
    Push(c, 0x0u);  // 00636667 push 0x00
    Push(c, 0x0u);  // 00636669 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00636671);  // 0063666B call [0x0092216C]
    c.ecx = R32(c.esp + 0x3Cu);  // 00636671 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 00636675 add esp, 0x18
    c.edi = c.edi + 1u;  // 00636678 inc edi
    c.eax = 0u;  // 00636679 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 0063667B add ebx, 0x04
    c.edx = c.edi - 0x1u;  // 0063667E lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00636683 setl al
    if (c.eax != 0) goto loc_006365B0;  // 00636688 jnz 0x006365B0
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0063668E or ebp, 0xFFFFFFFF
    c.ebx = 0u;  // 00636691 xor ebx, ebx
loc_00636693:
    Push(c, 0x40400000u);  // 00636693 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0063669D);  // 00636698 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0063669D add esp, 0x04
    Push(c, 0x811654u);  // 006366A0 push 0x811654
    c.ecx = c.esp + 0x14u;  // 006366A5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006366AE);  // 006366A9 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 006366AE mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x854u);  // 006366B3 mov eax, [eax+0x854]
    Push(c, c.ebx);  // 006366B9 push ebx
    Push(c, c.ebx);  // 006366BA push ebx
    c.ecx = c.esp + 0x18u;  // 006366BB lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006366BF push ecx
    Push(c, c.eax);  // 006366C0 push eax
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 006366C1 mov byte ptr [esp+0x40], 0x04
    CallAt(c, R32(0x92220Cu), 0x006366CC);  // 006366C6 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006366CC add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006366CF lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 006366D3 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x006366DD);  // 006366D8 call 0x0011D640
    Push(c, 0x40400000u);  // 006366DD push 0x40400000
    CallAt(c, 0x0011E4F0, 0x006366E7);  // 006366E2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006366E7 add esp, 0x04
    Push(c, 0x81163Cu);  // 006366EA push 0x81163C
    c.ecx = c.esp + 0x14u;  // 006366EF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006366F8);  // 006366F3 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 006366F8 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 006366FE mov eax, [edx+0x880]
    Push(c, c.ebx);  // 00636704 push ebx
    Push(c, c.ebx);  // 00636705 push ebx
    c.ecx = c.esp + 0x18u;  // 00636706 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0063670A push ecx
    Push(c, c.eax);  // 0063670B push eax
    W8(c.esp + 0x40u, uint8_t(0x5u));  // 0063670C mov byte ptr [esp+0x40], 0x05
    CallAt(c, R32(0x92220Cu), 0x00636717);  // 00636711 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00636717 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0063671A lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 0063671E mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x00636728);  // 00636723 call 0x0011D640
    Push(c, 0x40A00000u);  // 00636728 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00636732);  // 0063672D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00636732 add esp, 0x04
    Push(c, 0x811624u);  // 00636735 push 0x811624
    c.ecx = c.esp + 0x14u;  // 0063673A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00636743);  // 0063673E call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00636743 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 00636749 mov eax, [edx+0x960]
    Push(c, c.ebx);  // 0063674F push ebx
    Push(c, c.ebx);  // 00636750 push ebx
    c.ecx = c.esp + 0x18u;  // 00636751 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00636755 push ecx
    Push(c, c.eax);  // 00636756 push eax
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 00636757 mov byte ptr [esp+0x40], 0x06
    CallAt(c, R32(0x92220Cu), 0x00636762);  // 0063675C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00636762 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00636765 lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 00636769 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x00636773);  // 0063676E call 0x0011D640
    Push(c, 0x80E3CCu);  // 00636773 push 0x80E3CC
    c.ecx = c.esp + 0x18u;  // 00636778 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00636781);  // 0063677C call 0x0011EB50
    Push(c, c.ebx);  // 00636781 push ebx
    Push(c, c.ebx);  // 00636782 push ebx
    Push(c, c.ebx);  // 00636783 push ebx
    c.edx = c.esp + 0x20u;  // 00636784 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00636788 push 0xD786B4C
    Push(c, c.edx);  // 0063678D push edx
    W8(c.esp + 0x44u, uint8_t(0x7u));  // 0063678E mov byte ptr [esp+0x44], 0x07
    CallAt(c, R32(0x9221C4u), 0x00636799);  // 00636793 call [0x009221C4]
    Push(c, 0xCu);  // 00636799 push 0x0C
    c.esi = c.eax;  // 0063679B mov esi, eax
    CallAt(c, R32(0x922928u), 0x006367A3);  // 0063679D call [0x00922928]
    c.esp = c.esp + 0x18u;  // 006367A3 add esp, 0x18
    if (c.eax != c.ebx) {  // 006367A8 jz 0x006367BC
        W32(c.eax, 0x7F5BA0u);  // 006367AA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 006367B0 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 006367B7 mov [eax+0x08], esi
        goto loc_006367BE;  // 006367BA jmp 0x006367BE
    }
    c.eax = 0u;  // 006367BC xor eax, eax
loc_006367BE:
    Push(c, c.ebx);  // 006367BE push ebx
    Push(c, c.eax);  // 006367BF push eax
    Push(c, c.esi);  // 006367C0 push esi
    Push(c, c.ebx);  // 006367C1 push ebx
    Push(c, c.ebx);  // 006367C2 push ebx
    Push(c, c.ebx);  // 006367C3 push ebx
    CallAt(c, R32(0x92216Cu), 0x006367CA);  // 006367C4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006367CA add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 006367CD lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 006367D1 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x006367DB);  // 006367D6 call 0x0011D640
    c.eax = R32(c.esp + 0x1Cu);  // 006367DB mov eax, [esp+0x1C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x30u, c.ebp);  // 006367E1 mov [esp+0x30], ebp
    if (ua != ub) {  // 006367E5 jz 0x006367F0
        Push(c, c.eax);  // 006367E7 push eax
        CallAt(c, 0x002F5E10, 0x006367ED);  // 006367E8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006367ED add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 006367F0 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 006367F4 pop edi
    c.esi = Pop(c);  // 006367F5 pop esi
    c.ebp = Pop(c);  // 006367F6 pop ebp
    W32(c.fs_base, c.ecx);  // 006367F7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006367FE pop ebx
    c.esp = c.esp + 0x24u;  // 006367FF add esp, 0x24
    return Ret(c);  // 00636802 ret
}

// Bro_pianlupo__event5_stuka_bomb_run (0063C500): calls the script interface's GScr_GetEntArray ("ev5_stuka_run"), Scr_HashName ("piano_lupo::event5_stuka_bomb_run"), the script interface's GScr_GetEntVar, the script interface's GScr_GetEntArray ("jesse393"), the script interface's GScr_Delete, BroLvl_piano_lupo_VehicleEventThread ("stuka_hill_bomber1", "event5_stukabomb1", "stuka"), Scr_Wait, BroLvl_piano_lupo_VehicleEventThread ("stuka_hill_bomber2", "event5_stukabomb2", "stuka"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_DEN_INA_02_Incoming"), Scr_Wait, BroLvl_piano_lupo_VehicleEventThread ("stuka_hill_bomber3", "event5_stukabomb3", "stuka"), Scr_Wait, BroLvl_piano_lupo_VehicleEventThread ("stuka_hill_bomber4", "event5_stukabomb4", "stuka"), the script interface's GScr_GetEntArray ("ev5_stuka_run"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Bro_pianlupo__event5_stuka_bomb_run(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0063C500 push 0xFFFFFFFF
    Push(c, 0x356B45u);  // 0063C502 push 0x356B45
    c.eax = R32(c.fs_base);  // 0063C507 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0063C50D push eax
    W32(c.fs_base, c.esp);  // 0063C50E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0063C515 sub esp, 0x14
    Push(c, c.esi);  // 0063C518 push esi
    Push(c, c.edi);  // 0063C519 push edi
    Push(c, 0x811C8Cu);  // 0063C51A push 0x811C8C
    c.ecx = c.esp + 0xCu;  // 0063C51F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0063C528);  // 0063C523 call 0x0011EB50
    Push(c, 0x0u);  // 0063C528 push 0x00
    Push(c, 0x0u);  // 0063C52A push 0x00
    Push(c, 0x0u);  // 0063C52C push 0x00
    c.eax = c.esp + 0x14u;  // 0063C52E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0063C532 push 0xD786B4C
    Push(c, c.eax);  // 0063C537 push eax
    W32(c.esp + 0x38u, 0x0u);  // 0063C538 mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9221C4u), 0x0063C546);  // 0063C540 call [0x009221C4]
    c.ecx = c.esp + 0x24u;  // 0063C546 lea ecx, [esp+0x24]
    Push(c, 0x811C68u);  // 0063C54A push 0x811C68
    Push(c, c.ecx);  // 0063C54F push ecx
    c.esi = c.eax;  // 0063C550 mov esi, eax
    CallAt(c, 0x0011D890, 0x0063C557);  // 0063C552 call 0x0011D890
    c.eax = R32(c.eax);  // 0063C557 mov eax, [eax]
    Push(c, c.eax);  // 0063C559 push eax
    Push(c, 0xE2A210CFu);  // 0063C55A push 0xE2A210CF
    Push(c, c.esi);  // 0063C55F push esi
    CallAt(c, R32(0x9221C0u), 0x0063C566);  // 0063C560 call [0x009221C0]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0063C566 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x28u;  // 0063C569 add esp, 0x28
    c.ecx = c.esp + 0x8u;  // 0063C56C lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 0063C570 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0063C579);  // 0063C574 call 0x0011D640
    Push(c, 0x811C5Cu);  // 0063C579 push 0x811C5C
    c.ecx = c.esp + 0xCu;  // 0063C57E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0063C587);  // 0063C582 call 0x0011EB50
    Push(c, 0x0u);  // 0063C587 push 0x00
    Push(c, 0x0u);  // 0063C589 push 0x00
    Push(c, 0x0u);  // 0063C58B push 0x00
    c.edx = c.esp + 0x14u;  // 0063C58D lea edx, [esp+0x14]
    Push(c, 0xEE2890D4u);  // 0063C591 push 0xEE2890D4
    Push(c, c.edx);  // 0063C596 push edx
    W32(c.esp + 0x38u, 0x1u);  // 0063C597 mov dword ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221C4u), 0x0063C5A5);  // 0063C59F call [0x009221C4]
    Push(c, c.eax);  // 0063C5A5 push eax
    CallAt(c, R32(0x922540u), 0x0063C5AC);  // 0063C5A6 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0063C5AC add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0063C5AF lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 0063C5B3 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0063C5BC);  // 0063C5B7 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0063C5BC mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063C5C3 jz 0x0063C5CA
        c.edi = c.eax + 0x4u;  // 0063C5C5 lea edi, [eax+0x04]
        goto loc_0063C5CC;  // 0063C5C8 jmp 0x0063C5CC
    }
    c.edi = 0u;  // 0063C5CA xor edi, edi
loc_0063C5CC:
    Push(c, c.ecx);  // 0063C5CC push ecx
    W32(c.esp + 0x14u, c.esp);  // 0063C5CD mov [esp+0x14], esp
    c.eax = c.esp;  // 0063C5D1 mov eax, esp
    Push(c, c.ecx);  // 0063C5D3 push ecx
    c.ecx = c.esp;  // 0063C5D4 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0063C5D6 mov [esp+0x18], esp
    Push(c, 0x811B04u);  // 0063C5DA push 0x811B04
    W32(c.eax, 0x3u);  // 0063C5DF mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x0063C5EA);  // 0063C5E5 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063C5EA mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063C5EF mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063C5F5 push eax
    Push(c, c.ecx);  // 0063C5F6 push ecx
    Push(c, c.ecx);  // 0063C5F7 push ecx
    c.ecx = c.esp;  // 0063C5F8 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0063C5FA mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 0063C5FE push 0x922E90
    W32(c.esp + 0x3Cu, 0x2u);  // 0063C603 mov dword ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011D5E0, 0x0063C610);  // 0063C60B call 0x0011D5E0
    c.xmm[0] = X86Xmm{};  // 0063C610 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0063C613 push ecx
    c.eax = c.esp;  // 0063C614 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0063C616 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 0063C61A push ecx
    W32(c.eax, 0x2710u);  // 0063C61B mov dword ptr [eax], 0x2710
    W32(c.esp + 0x30u, c.esp);  // 0063C621 mov [esp+0x30], esp
    c.eax = c.esp;  // 0063C625 mov eax, esp
    Push(c, c.ecx);  // 0063C627 push ecx
    c.ecx = c.esp;  // 0063C628 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0063C62A mov [esp+0x34], esp
    Push(c, 0x811C48u);  // 0063C62E push 0x811C48
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 0063C633 mov byte ptr [esp+0x48], 0x03
    W32(c.eax, c.xmm[0].u[0]);  // 0063C638 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0063C641);  // 0063C63C call 0x0011EB50
    Push(c, c.ecx);  // 0063C641 push ecx
    c.ecx = c.esp;  // 0063C642 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0063C644 mov [esp+0x3C], esp
    Push(c, 0x7F4970u);  // 0063C648 push 0x7F4970
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 0063C64D mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011EB50, 0x0063C657);  // 0063C652 call 0x0011EB50
    c.edx = R32(c.edi);  // 0063C657 mov edx, [edi]
    Push(c, c.ecx);  // 0063C659 push ecx
    c.eax = c.esp;  // 0063C65A mov eax, esp
    W32(c.eax, c.edx);  // 0063C65C mov [eax], edx
    c.eax = c.esp + 0x40u;  // 0063C65E lea eax, [esp+0x40]
    W32(c.esp + 0x40u, c.esp);  // 0063C662 mov [esp+0x40], esp
    Push(c, c.eax);  // 0063C666 push eax
    W32(c.esp + 0x50u, c.esi);  // 0063C667 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063C670);  // 0063C66B call 0x006397F0
    Push(c, 0x3F000000u);  // 0063C670 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0063C67A);  // 0063C675 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0063C67A mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 0063C67F add esp, 0x30
    if (c.eax != 0) {  // 0063C684 jz 0x0063C68B
        c.edi = c.eax + 0x4u;  // 0063C686 lea edi, [eax+0x04]
        goto loc_0063C68D;  // 0063C689 jmp 0x0063C68D
    }
    c.edi = 0u;  // 0063C68B xor edi, edi
loc_0063C68D:
    Push(c, c.ecx);  // 0063C68D push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063C68E mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063C692 mov eax, esp
    Push(c, c.ecx);  // 0063C694 push ecx
    c.ecx = c.esp;  // 0063C695 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063C697 mov [esp+0x20], esp
    Push(c, 0x811ADCu);  // 0063C69B push 0x811ADC
    W32(c.eax, 0x3u);  // 0063C6A0 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x0063C6AB);  // 0063C6A6 call 0x0011EB50
    c.ecx = R32(0x922EA4u);  // 0063C6AB mov ecx, [0x00922EA4]
    c.edx = R32(0x922EBCu);  // 0063C6B1 mov edx, [0x00922EBC]
    Push(c, c.ecx);  // 0063C6B7 push ecx
    Push(c, c.edx);  // 0063C6B8 push edx
    Push(c, c.ecx);  // 0063C6B9 push ecx
    c.ecx = c.esp;  // 0063C6BA mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063C6BC mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063C6C0 push 0x922E90
    W32(c.esp + 0x3Cu, 0x5u);  // 0063C6C5 mov dword ptr [esp+0x3C], 0x05
    CallAt(c, 0x0011D5E0, 0x0063C6D2);  // 0063C6CD call 0x0011D5E0
    c.xmm[0] = X86Xmm{};  // 0063C6D2 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0063C6D5 push ecx
    c.eax = c.esp;  // 0063C6D6 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0063C6D8 mov [esp+0x28], esp
    Push(c, c.ecx);  // 0063C6DC push ecx
    W32(c.eax, 0x2710u);  // 0063C6DD mov dword ptr [eax], 0x2710
    W32(c.esp + 0x2Cu, c.esp);  // 0063C6E3 mov [esp+0x2C], esp
    c.eax = c.esp;  // 0063C6E7 mov eax, esp
    Push(c, c.ecx);  // 0063C6E9 push ecx
    c.ecx = c.esp;  // 0063C6EA mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063C6EC mov [esp+0x30], esp
    Push(c, 0x811C34u);  // 0063C6F0 push 0x811C34
    W8(c.esp + 0x48u, uint8_t(0x6u));  // 0063C6F5 mov byte ptr [esp+0x48], 0x06
    W32(c.eax, c.xmm[0].u[0]);  // 0063C6FA movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0063C703);  // 0063C6FE call 0x0011EB50
    Push(c, c.ecx);  // 0063C703 push ecx
    c.ecx = c.esp;  // 0063C704 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0063C706 mov [esp+0x2C], esp
    Push(c, 0x7F4970u);  // 0063C70A push 0x7F4970
    W8(c.esp + 0x4Cu, uint8_t(0x7u));  // 0063C70F mov byte ptr [esp+0x4C], 0x07
    CallAt(c, 0x0011EB50, 0x0063C719);  // 0063C714 call 0x0011EB50
    Push(c, c.ecx);  // 0063C719 push ecx
    c.ecx = R32(c.edi);  // 0063C71A mov ecx, [edi]
    c.eax = c.esp;  // 0063C71C mov eax, esp
    c.edx = c.esp + 0x40u;  // 0063C71E lea edx, [esp+0x40]
    W32(c.esp + 0x40u, c.esp);  // 0063C722 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063C726 push edx
    W32(c.eax, c.ecx);  // 0063C727 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063C729 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063C732);  // 0063C72D call 0x006397F0
    Push(c, 0x40000000u);  // 0063C732 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0063C73C);  // 0063C737 call 0x0011E4F0
    c.esp = c.esp + 0x30u;  // 0063C73C add esp, 0x30
    Push(c, 0x811C1Cu);  // 0063C73F push 0x811C1C
    c.ecx = c.esp + 0xCu;  // 0063C744 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0063C74D);  // 0063C748 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0063C74D mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x960u);  // 0063C752 mov eax, [eax+0x960]
    Push(c, 0x0u);  // 0063C758 push 0x00
    Push(c, 0x0u);  // 0063C75A push 0x00
    c.ecx = c.esp + 0x10u;  // 0063C75C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0063C760 push ecx
    Push(c, c.eax);  // 0063C761 push eax
    W32(c.esp + 0x34u, 0x8u);  // 0063C762 mov dword ptr [esp+0x34], 0x08
    CallAt(c, R32(0x92220Cu), 0x0063C770);  // 0063C76A call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0063C770 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0063C773 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 0063C777 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0063C780);  // 0063C77B call 0x0011D640
    Push(c, 0x40400000u);  // 0063C780 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0063C78A);  // 0063C785 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0063C78A mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 0063C78F add esp, 0x04
    if (c.eax != 0) {  // 0063C794 jz 0x0063C79B
        c.edi = c.eax + 0x4u;  // 0063C796 lea edi, [eax+0x04]
        goto loc_0063C79D;  // 0063C799 jmp 0x0063C79D
    }
    c.edi = 0u;  // 0063C79B xor edi, edi
loc_0063C79D:
    Push(c, c.ecx);  // 0063C79D push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063C79E mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063C7A2 mov eax, esp
    Push(c, c.ecx);  // 0063C7A4 push ecx
    c.ecx = c.esp;  // 0063C7A5 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063C7A7 mov [esp+0x20], esp
    Push(c, 0x811AC8u);  // 0063C7AB push 0x811AC8
    W32(c.eax, 0x3u);  // 0063C7B0 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x0063C7BB);  // 0063C7B6 call 0x0011EB50
    c.edx = R32(0x922EA4u);  // 0063C7BB mov edx, [0x00922EA4]
    c.eax = R32(0x922EBCu);  // 0063C7C1 mov eax, [0x00922EBC]
    Push(c, c.edx);  // 0063C7C6 push edx
    Push(c, c.eax);  // 0063C7C7 push eax
    Push(c, c.ecx);  // 0063C7C8 push ecx
    c.ecx = c.esp;  // 0063C7C9 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063C7CB mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063C7CF push 0x922E90
    W32(c.esp + 0x3Cu, 0x9u);  // 0063C7D4 mov dword ptr [esp+0x3C], 0x09
    CallAt(c, 0x0011D5E0, 0x0063C7E1);  // 0063C7DC call 0x0011D5E0
    c.xmm[0] = X86Xmm{};  // 0063C7E1 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0063C7E4 push ecx
    c.eax = c.esp;  // 0063C7E5 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0063C7E7 mov [esp+0x28], esp
    Push(c, c.ecx);  // 0063C7EB push ecx
    W32(c.eax, 0x2710u);  // 0063C7EC mov dword ptr [eax], 0x2710
    W32(c.esp + 0x2Cu, c.esp);  // 0063C7F2 mov [esp+0x2C], esp
    c.eax = c.esp;  // 0063C7F6 mov eax, esp
    Push(c, c.ecx);  // 0063C7F8 push ecx
    c.ecx = c.esp;  // 0063C7F9 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063C7FB mov [esp+0x30], esp
    Push(c, 0x811C08u);  // 0063C7FF push 0x811C08
    W8(c.esp + 0x48u, uint8_t(0xAu));  // 0063C804 mov byte ptr [esp+0x48], 0x0A
    W32(c.eax, c.xmm[0].u[0]);  // 0063C809 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0063C812);  // 0063C80D call 0x0011EB50
    Push(c, c.ecx);  // 0063C812 push ecx
    c.ecx = c.esp;  // 0063C813 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0063C815 mov [esp+0x2C], esp
    Push(c, 0x7F4970u);  // 0063C819 push 0x7F4970
    W8(c.esp + 0x4Cu, uint8_t(0xBu));  // 0063C81E mov byte ptr [esp+0x4C], 0x0B
    CallAt(c, 0x0011EB50, 0x0063C828);  // 0063C823 call 0x0011EB50
    Push(c, c.ecx);  // 0063C828 push ecx
    c.ecx = R32(c.edi);  // 0063C829 mov ecx, [edi]
    c.eax = c.esp;  // 0063C82B mov eax, esp
    c.edx = c.esp + 0x40u;  // 0063C82D lea edx, [esp+0x40]
    W32(c.esp + 0x40u, c.esp);  // 0063C831 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063C835 push edx
    W32(c.eax, c.ecx);  // 0063C836 mov [eax], ecx
    W32(c.esp + 0x50u, c.esi);  // 0063C838 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063C841);  // 0063C83C call 0x006397F0
    Push(c, 0x3F000000u);  // 0063C841 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0063C84B);  // 0063C846 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0063C84B mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 0063C850 add esp, 0x30
    if (c.eax != 0) {  // 0063C855 jz 0x0063C85C
        c.edi = c.eax + 0x4u;  // 0063C857 lea edi, [eax+0x04]
        goto loc_0063C85E;  // 0063C85A jmp 0x0063C85E
    }
    c.edi = 0u;  // 0063C85C xor edi, edi
loc_0063C85E:
    Push(c, c.ecx);  // 0063C85E push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063C85F mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063C863 mov eax, esp
    Push(c, c.ecx);  // 0063C865 push ecx
    c.ecx = c.esp;  // 0063C866 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063C868 mov [esp+0x20], esp
    Push(c, 0x811AF0u);  // 0063C86C push 0x811AF0
    W32(c.eax, 0x3u);  // 0063C871 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x0063C87C);  // 0063C877 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063C87C mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063C881 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063C887 push eax
    Push(c, c.ecx);  // 0063C888 push ecx
    Push(c, c.ecx);  // 0063C889 push ecx
    c.ecx = c.esp;  // 0063C88A mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063C88C mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063C890 push 0x922E90
    W32(c.esp + 0x3Cu, 0xCu);  // 0063C895 mov dword ptr [esp+0x3C], 0x0C
    CallAt(c, 0x0011D5E0, 0x0063C8A2);  // 0063C89D call 0x0011D5E0
    c.xmm[0] = X86Xmm{};  // 0063C8A2 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0063C8A5 push ecx
    c.eax = c.esp;  // 0063C8A6 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0063C8A8 mov [esp+0x28], esp
    Push(c, c.ecx);  // 0063C8AC push ecx
    W32(c.eax, 0x2710u);  // 0063C8AD mov dword ptr [eax], 0x2710
    W32(c.esp + 0x2Cu, c.esp);  // 0063C8B3 mov [esp+0x2C], esp
    c.eax = c.esp;  // 0063C8B7 mov eax, esp
    Push(c, c.ecx);  // 0063C8B9 push ecx
    c.ecx = c.esp;  // 0063C8BA mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063C8BC mov [esp+0x30], esp
    Push(c, 0x811BF4u);  // 0063C8C0 push 0x811BF4
    W8(c.esp + 0x48u, uint8_t(0xDu));  // 0063C8C5 mov byte ptr [esp+0x48], 0x0D
    W32(c.eax, c.xmm[0].u[0]);  // 0063C8CA movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0063C8D3);  // 0063C8CE call 0x0011EB50
    Push(c, c.ecx);  // 0063C8D3 push ecx
    c.ecx = c.esp;  // 0063C8D4 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0063C8D6 mov [esp+0x2C], esp
    Push(c, 0x7F4970u);  // 0063C8DA push 0x7F4970
    W8(c.esp + 0x4Cu, uint8_t(0xEu));  // 0063C8DF mov byte ptr [esp+0x4C], 0x0E
    CallAt(c, 0x0011EB50, 0x0063C8E9);  // 0063C8E4 call 0x0011EB50
    c.edx = R32(c.edi);  // 0063C8E9 mov edx, [edi]
    Push(c, c.ecx);  // 0063C8EB push ecx
    c.eax = c.esp;  // 0063C8EC mov eax, esp
    W32(c.eax, c.edx);  // 0063C8EE mov [eax], edx
    c.eax = c.esp + 0x40u;  // 0063C8F0 lea eax, [esp+0x40]
    W32(c.esp + 0x40u, c.esp);  // 0063C8F4 mov [esp+0x40], esp
    Push(c, c.eax);  // 0063C8F8 push eax
    W32(c.esp + 0x50u, c.esi);  // 0063C8F9 mov [esp+0x50], esi
    CallAt(c, 0x006397F0, 0x0063C902);  // 0063C8FD call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0063C902 add esp, 0x2C
    Push(c, 0x811C8Cu);  // 0063C905 push 0x811C8C
    c.ecx = c.esp + 0x10u;  // 0063C90A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0063C913);  // 0063C90E call 0x0011EB50
    Push(c, 0x0u);  // 0063C913 push 0x00
    Push(c, 0x0u);  // 0063C915 push 0x00
    Push(c, 0x0u);  // 0063C917 push 0x00
    c.ecx = c.esp + 0x18u;  // 0063C919 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0063C91D push 0xD786B4C
    Push(c, c.ecx);  // 0063C922 push ecx
    W32(c.esp + 0x38u, 0xFu);  // 0063C923 mov dword ptr [esp+0x38], 0x0F
    CallAt(c, R32(0x9221C4u), 0x0063C931);  // 0063C92B call [0x009221C4]
    Push(c, 0xCu);  // 0063C931 push 0x0C
    c.edi = c.eax;  // 0063C933 mov edi, eax
    CallAt(c, R32(0x922928u), 0x0063C93B);  // 0063C935 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0063C93B add esp, 0x18
    if (c.eax != 0) {  // 0063C940 jz 0x0063C954
        W32(c.eax, 0x7F5BA0u);  // 0063C942 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 0063C948 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.edi);  // 0063C94F mov [eax+0x08], edi
        goto loc_0063C956;  // 0063C952 jmp 0x0063C956
    }
    c.eax = 0u;  // 0063C954 xor eax, eax
loc_0063C956:
    Push(c, 0x0u);  // 0063C956 push 0x00
    Push(c, c.eax);  // 0063C958 push eax
    Push(c, c.edi);  // 0063C959 push edi
    Push(c, 0x0u);  // 0063C95A push 0x00
    Push(c, 0x0u);  // 0063C95C push 0x00
    Push(c, 0x0u);  // 0063C95E push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063C966);  // 0063C960 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0063C966 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 0063C969 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.esi);  // 0063C96D mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0063C976);  // 0063C971 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 0063C976 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 0063C97A pop edi
    W32(c.fs_base, c.ecx);  // 0063C97B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0063C982 pop esi
    c.esp = c.esp + 0x20u;  // 0063C983 add esp, 0x20
    return Ret(c);  // 0063C986 ret
}

// BroLvl_pianlupo_Event6BunkerChunks (006414B0): calls the script interface's GScr_FindZone ("piano_lupo_zone13"), Scr_WaitOnObject, the script interface's GScr_GetEntArray ("ev6_bunker"), the script interface's GScr_GetEntArray ("ev6_bunker_d"), the script interface's GScr_SetEntFlag400, the script interface's GScr_GetEntArray ("ev6_bunker_chunk1"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("ev6_bunker_chunk2"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("ev6_bunker_chunk3"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("ev6_bunker_chunk4"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("ev6_bunker_chunk5"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("ev6_bunker_chunk6"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("ev6_bunker_chunk7"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("ev6_bunker_blow", "trigger"), ScrWait_NotifyName, Scr_HashName ("objective 16 complete"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev6_bunker_blow_fx"), ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_VectorToAngles, the script interface's Scr_AnglesToForward, the script interface's Ent_PlaySoundWithNotify ("bunker_wall_exp"), the script interface's GScr_PlaySound ("bunker_bust"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's GScr_SetEntFlag400, the script interface's Ent_ClearFlag400 (notify hashes 0xFFFFFFFF, 0x461C4000, 0x40000000, 0x3F19999A); in an SEH frame, its script strings released
void BroLvl_pianlupo_Event6BunkerChunks(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006414B0 push 0xFFFFFFFF
    Push(c, 0x35712Du);  // 006414B2 push 0x35712D
    c.eax = R32(c.fs_base);  // 006414B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006414BD push eax
    W32(c.fs_base, c.esp);  // 006414BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x6Cu;  // 006414C5 sub esp, 0x6C
    Push(c, c.ebx);  // 006414C8 push ebx
    Push(c, c.ebp);  // 006414C9 push ebp
    Push(c, c.esi);  // 006414CA push esi
    Push(c, c.edi);  // 006414CB push edi
    Push(c, 0x812118u);  // 006414CC push 0x812118
    c.ecx = c.esp + 0x14u;  // 006414D1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006414DA);  // 006414D5 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 006414DA lea eax, [esp+0x10]
    Push(c, c.eax);  // 006414DE push eax
    W32(c.esp + 0x88u, 0x0u);  // 006414DF mov dword ptr [esp+0x88], 0x00
    CallAt(c, R32(0x922494u), 0x006414F0);  // 006414EA call [0x00922494]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006414F0 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 006414F3 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 006414F6 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 006414FA mov edi, eax
    W32(c.esp + 0x84u, c.esi);  // 006414FC mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x00641508);  // 00641503 call 0x0011D640
    Push(c, c.edi);  // 00641508 push edi
    CallAt(c, 0x0011E780, 0x0064150E);  // 00641509 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 0064150E add esp, 0x04
    Push(c, 0x8122B4u);  // 00641511 push 0x8122B4
    c.ecx = c.esp + 0x14u;  // 00641516 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0064151F);  // 0064151A call 0x0011EB50
    Push(c, 0x0u);  // 0064151F push 0x00
    Push(c, 0x0u);  // 00641521 push 0x00
    Push(c, 0x0u);  // 00641523 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00641525 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00641529 push 0xD786B4C
    Push(c, c.ecx);  // 0064152E push ecx
    W32(c.esp + 0x98u, 0x1u);  // 0064152F mov dword ptr [esp+0x98], 0x01
    CallAt(c, R32(0x9221C4u), 0x00641540);  // 0064153A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00641540 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00641543 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 00641547 mov [esp+0x18], eax
    W32(c.esp + 0x84u, c.esi);  // 0064154B mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x00641557);  // 00641552 call 0x0011D640
    Push(c, 0x8122A4u);  // 00641557 push 0x8122A4
    c.ecx = c.esp + 0x14u;  // 0064155C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00641565);  // 00641560 call 0x0011EB50
    Push(c, 0x0u);  // 00641565 push 0x00
    Push(c, 0x0u);  // 00641567 push 0x00
    Push(c, 0x0u);  // 00641569 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0064156B lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0064156F push 0xD786B4C
    Push(c, c.edx);  // 00641574 push edx
    W32(c.esp + 0x98u, 0x2u);  // 00641575 mov dword ptr [esp+0x98], 0x02
    CallAt(c, R32(0x9221C4u), 0x00641586);  // 00641580 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00641586 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00641589 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 0064158D mov ebx, eax
    W32(c.esp + 0x84u, c.esi);  // 0064158F mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x0064159B);  // 00641596 call 0x0011D640
    Push(c, c.ebx);  // 0064159B push ebx
    CallAt(c, R32(0x922568u), 0x006415A2);  // 0064159C call [0x00922568]
    c.esp = c.esp + 0x4u;  // 006415A2 add esp, 0x04
    Push(c, 0x812290u);  // 006415A5 push 0x812290
    c.ecx = c.esp + 0x14u;  // 006415AA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006415B3);  // 006415AE call 0x0011EB50
    Push(c, 0x0u);  // 006415B3 push 0x00
    Push(c, 0x0u);  // 006415B5 push 0x00
    Push(c, 0x0u);  // 006415B7 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006415B9 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006415BD push 0xD786B4C
    Push(c, c.eax);  // 006415C2 push eax
    W32(c.esp + 0x98u, 0x3u);  // 006415C3 mov dword ptr [esp+0x98], 0x03
    CallAt(c, R32(0x9221C4u), 0x006415D4);  // 006415CE call [0x009221C4]
    Push(c, c.eax);  // 006415D4 push eax
    CallAt(c, R32(0x922540u), 0x006415DB);  // 006415D5 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 006415DB add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006415DE lea ecx, [esp+0x10]
    W32(c.esp + 0x84u, c.esi);  // 006415E2 mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006415EE);  // 006415E9 call 0x0011D640
    Push(c, 0x81227Cu);  // 006415EE push 0x81227C
    c.ecx = c.esp + 0x14u;  // 006415F3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006415FC);  // 006415F7 call 0x0011EB50
    W32(c.esp + 0x84u, 0x4u);  // 006415FC mov dword ptr [esp+0x84], 0x04
    Push(c, 0x0u);  // 00641607 push 0x00
    Push(c, 0x0u);  // 00641609 push 0x00
    Push(c, 0x0u);  // 0064160B push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0064160D lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00641611 push 0xD786B4C
    Push(c, c.ecx);  // 00641616 push ecx
    CallAt(c, R32(0x9221C4u), 0x0064161D);  // 00641617 call [0x009221C4]
    Push(c, c.eax);  // 0064161D push eax
    CallAt(c, R32(0x922540u), 0x00641624);  // 0064161E call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00641624 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00641627 lea ecx, [esp+0x10]
    W32(c.esp + 0x84u, c.esi);  // 0064162B mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x00641637);  // 00641632 call 0x0011D640
    Push(c, 0x812268u);  // 00641637 push 0x812268
    c.ecx = c.esp + 0x14u;  // 0064163C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00641645);  // 00641640 call 0x0011EB50
    Push(c, 0x0u);  // 00641645 push 0x00
    Push(c, 0x0u);  // 00641647 push 0x00
    Push(c, 0x0u);  // 00641649 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0064164B lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0064164F push 0xD786B4C
    Push(c, c.edx);  // 00641654 push edx
    W32(c.esp + 0x98u, 0x5u);  // 00641655 mov dword ptr [esp+0x98], 0x05
    CallAt(c, R32(0x9221C4u), 0x00641666);  // 00641660 call [0x009221C4]
    Push(c, c.eax);  // 00641666 push eax
    CallAt(c, R32(0x922540u), 0x0064166D);  // 00641667 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0064166D add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00641670 lea ecx, [esp+0x10]
    W32(c.esp + 0x84u, c.esi);  // 00641674 mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x00641680);  // 0064167B call 0x0011D640
    Push(c, 0x812254u);  // 00641680 push 0x812254
    c.ecx = c.esp + 0x14u;  // 00641685 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0064168E);  // 00641689 call 0x0011EB50
    Push(c, 0x0u);  // 0064168E push 0x00
    Push(c, 0x0u);  // 00641690 push 0x00
    Push(c, 0x0u);  // 00641692 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00641694 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00641698 push 0xD786B4C
    Push(c, c.eax);  // 0064169D push eax
    W32(c.esp + 0x98u, 0x6u);  // 0064169E mov dword ptr [esp+0x98], 0x06
    CallAt(c, R32(0x9221C4u), 0x006416AF);  // 006416A9 call [0x009221C4]
    Push(c, c.eax);  // 006416AF push eax
    CallAt(c, R32(0x922540u), 0x006416B6);  // 006416B0 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 006416B6 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006416B9 lea ecx, [esp+0x10]
    W32(c.esp + 0x84u, c.esi);  // 006416BD mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006416C9);  // 006416C4 call 0x0011D640
    Push(c, 0x812240u);  // 006416C9 push 0x812240
    c.ecx = c.esp + 0x14u;  // 006416CE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006416D7);  // 006416D2 call 0x0011EB50
    Push(c, 0x0u);  // 006416D7 push 0x00
    Push(c, 0x0u);  // 006416D9 push 0x00
    Push(c, 0x0u);  // 006416DB push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006416DD lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006416E1 push 0xD786B4C
    Push(c, c.ecx);  // 006416E6 push ecx
    W32(c.esp + 0x98u, 0x7u);  // 006416E7 mov dword ptr [esp+0x98], 0x07
    CallAt(c, R32(0x9221C4u), 0x006416F8);  // 006416F2 call [0x009221C4]
    Push(c, c.eax);  // 006416F8 push eax
    CallAt(c, R32(0x922540u), 0x006416FF);  // 006416F9 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 006416FF add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00641702 lea ecx, [esp+0x10]
    W32(c.esp + 0x84u, c.esi);  // 00641706 mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x00641712);  // 0064170D call 0x0011D640
    Push(c, 0x81222Cu);  // 00641712 push 0x81222C
    c.ecx = c.esp + 0x14u;  // 00641717 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00641720);  // 0064171B call 0x0011EB50
    Push(c, 0x0u);  // 00641720 push 0x00
    Push(c, 0x0u);  // 00641722 push 0x00
    Push(c, 0x0u);  // 00641724 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00641726 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0064172A push 0xD786B4C
    Push(c, c.edx);  // 0064172F push edx
    W32(c.esp + 0x98u, 0x8u);  // 00641730 mov dword ptr [esp+0x98], 0x08
    CallAt(c, R32(0x9221C4u), 0x00641741);  // 0064173B call [0x009221C4]
    Push(c, c.eax);  // 00641741 push eax
    CallAt(c, R32(0x922540u), 0x00641748);  // 00641742 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00641748 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0064174B lea ecx, [esp+0x10]
    W32(c.esp + 0x84u, c.esi);  // 0064174F mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x0064175B);  // 00641756 call 0x0011D640
    Push(c, 0x812218u);  // 0064175B push 0x812218
    c.ecx = c.esp + 0x14u;  // 00641760 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00641769);  // 00641764 call 0x0011EB50
    Push(c, 0x0u);  // 00641769 push 0x00
    Push(c, 0x0u);  // 0064176B push 0x00
    Push(c, 0x0u);  // 0064176D push 0x00
    c.eax = c.esp + 0x1Cu;  // 0064176F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00641773 push 0xD786B4C
    Push(c, c.eax);  // 00641778 push eax
    W32(c.esp + 0x98u, 0x9u);  // 00641779 mov dword ptr [esp+0x98], 0x09
    CallAt(c, R32(0x9221C4u), 0x0064178A);  // 00641784 call [0x009221C4]
    Push(c, c.eax);  // 0064178A push eax
    CallAt(c, R32(0x922540u), 0x00641791);  // 0064178B call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00641791 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00641794 lea ecx, [esp+0x10]
    W32(c.esp + 0x84u, c.esi);  // 00641798 mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006417A4);  // 0064179F call 0x0011D640
    Push(c, 0x8105A8u);  // 006417A4 push 0x8105A8
    c.ecx = c.esp + 0x14u;  // 006417A9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006417B2);  // 006417AD call 0x0011EB50
    Push(c, 0x83AA58u);  // 006417B2 push 0x83AA58
    Push(c, c.ecx);  // 006417B7 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 006417B8 mov [esp+0x1C], esp
    c.edi = c.esp;  // 006417BC mov edi, esp
    Push(c, 0x0u);  // 006417BE push 0x00
    Push(c, 0x0u);  // 006417C0 push 0x00
    Push(c, 0x0u);  // 006417C2 push 0x00
    c.ecx = c.esp + 0x24u;  // 006417C4 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 006417C8 push 0xD786B4C
    Push(c, c.ecx);  // 006417CD push ecx
    W32(c.esp + 0xA0u, 0xAu);  // 006417CE mov dword ptr [esp+0xA0], 0x0A
    CallAt(c, R32(0x9221C4u), 0x006417DF);  // 006417D9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006417DF add esp, 0x14
    W32(c.edi, c.eax);  // 006417E2 mov [edi], eax
    CallAt(c, 0x0011E750, 0x006417E9);  // 006417E4 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006417E9 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006417EC lea ecx, [esp+0x10]
    W32(c.esp + 0x84u, c.esi);  // 006417F0 mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006417FC);  // 006417F7 call 0x0011D640
    c.eax = R32(0x921F04u);  // 006417FC mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00641803 jz 0x0064180A
        c.edi = c.eax + 0x4u;  // 00641805 lea edi, [eax+0x04]
        goto loc_0064180C;  // 00641808 jmp 0x0064180C
    }
    c.edi = 0u;  // 0064180A xor edi, edi
loc_0064180C:
    c.edx = c.esp + 0x14u;  // 0064180C lea edx, [esp+0x14]
    Push(c, 0x812200u);  // 00641810 push 0x812200
    Push(c, c.edx);  // 00641815 push edx
    CallAt(c, 0x0011D890, 0x0064181B);  // 00641816 call 0x0011D890
    c.eax = R32(c.eax);  // 0064181B mov eax, [eax]
    c.ecx = R32(c.edi);  // 0064181D mov ecx, [edi]
    Push(c, c.eax);  // 0064181F push eax
    Push(c, c.ecx);  // 00641820 push ecx
    CallAt(c, R32(0x9221A4u), 0x00641827);  // 00641821 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00641827 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0064182C add esp, 0x10
    if (c.eax != 0) {  // 00641831 jz 0x00641838
        c.eax = c.eax + 0x4u;  // 00641833 add eax, 0x04
        goto loc_0064183A;  // 00641836 jmp 0x0064183A
    }
    c.eax = 0u;  // 00641838 xor eax, eax
loc_0064183A:
    c.edi = R32(c.eax);  // 0064183A mov edi, [eax]
    Push(c, 0xCu);  // 0064183C push 0x0C
    CallAt(c, R32(0x922928u), 0x00641844);  // 0064183E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00641844 add esp, 0x04
    if (c.eax != 0) {  // 00641849 jz 0x0064185D
        W32(c.eax, 0x7F5BA0u);  // 0064184B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x63E250u);  // 00641851 mov dword ptr [eax+0x04], 0x63E250
        W32(c.eax + 0x8u, c.edi);  // 00641858 mov [eax+0x08], edi
        goto loc_0064185F;  // 0064185B jmp 0x0064185F
    }
    c.eax = 0u;  // 0064185D xor eax, eax
loc_0064185F:
    Push(c, 0x0u);  // 0064185F push 0x00
    Push(c, c.eax);  // 00641861 push eax
    Push(c, c.edi);  // 00641862 push edi
    Push(c, 0x0u);  // 00641863 push 0x00
    Push(c, 0x0u);  // 00641865 push 0x00
    Push(c, 0x0u);  // 00641867 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064186F);  // 00641869 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064186F add esp, 0x18
    Push(c, 0x8121ECu);  // 00641872 push 0x8121EC
    c.ecx = c.esp + 0x14u;  // 00641877 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00641880);  // 0064187B call 0x0011EB50
    Push(c, 0x0u);  // 00641880 push 0x00
    Push(c, 0x0u);  // 00641882 push 0x00
    Push(c, 0x0u);  // 00641884 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00641886 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0064188A push 0xD786B4C
    Push(c, c.eax);  // 0064188F push eax
    W32(c.esp + 0x98u, 0xBu);  // 00641890 mov dword ptr [esp+0x98], 0x0B
    CallAt(c, R32(0x9221C4u), 0x006418A1);  // 0064189B call [0x009221C4]
    c.edi = c.eax;  // 006418A1 mov edi, eax
    c.esp = c.esp + 0x14u;  // 006418A3 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006418A6 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.edi);  // 006418AA mov [esp+0x14], edi
    W32(c.esp + 0x84u, c.esi);  // 006418AE mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006418BA);  // 006418B5 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006418BA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006418BE push ecx
    c.ecx = c.esp + 0x18u;  // 006418BF lea ecx, [esp+0x18]
    CallAt(c, 0x00119E50, 0x006418C8);  // 006418C3 call 0x00119E50
    Push(c, 0x0u);  // 006418C8 push 0x00
    Push(c, 0x0u);  // 006418CA push 0x00
    Push(c, 0x0u);  // 006418CC push 0x00
    Push(c, 0xD786B4Cu);  // 006418CE push 0xD786B4C
    Push(c, c.eax);  // 006418D3 push eax
    W32(c.esp + 0x98u, 0xCu);  // 006418D4 mov dword ptr [esp+0x98], 0x0C
    CallAt(c, R32(0x9221C4u), 0x006418E5);  // 006418DF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006418E5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006418E8 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 006418EC mov ebp, eax
    W32(c.esp + 0x84u, c.esi);  // 006418EE mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006418FA);  // 006418F5 call 0x0011D640
    c.edx = c.esp + 0x58u;  // 006418FA lea edx, [esp+0x58]
    Push(c, c.edi);  // 006418FE push edi
    Push(c, c.edx);  // 006418FF push edx
    CallAt(c, R32(0x922B20u), 0x00641906);  // 00641900 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00641906 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00641908 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0064190B mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 0064190E mov [esp+0x30], ecx
    c.ecx = c.esp + 0x6Cu;  // 00641912 lea ecx, [esp+0x6C]
    Push(c, c.ebp);  // 00641916 push ebp
    Push(c, c.ecx);  // 00641917 push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 00641918 mov [esp+0x3C], edx
    W32(c.esp + 0x40u, c.eax);  // 0064191C mov [esp+0x40], eax
    CallAt(c, R32(0x922B20u), 0x00641926);  // 00641920 call [0x00922B20]
    c.edx = R32(c.eax);  // 00641926 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00641928 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0064192B mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x8u);  // 0064192F mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 00641932 movss xmm2, dword ptr [esp+0x2C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x38u);  // 00641938 subss xmm2, [esp+0x38]
    W32(c.esp + 0x30u, c.ecx);  // 0064193E mov [esp+0x30], ecx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00641942 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x3Cu);  // 00641948 subss xmm1, [esp+0x3C]
    W32(c.esp + 0x34u, c.edx);  // 0064194E mov [esp+0x34], edx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00641952 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 00641958 subss xmm0, [esp+0x40]
    c.eax = c.esp + 0x44u;  // 0064195E lea eax, [esp+0x44]
    Push(c, c.eax);  // 00641962 push eax
    c.ecx = c.esp + 0x30u;  // 00641963 lea ecx, [esp+0x30]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00641967 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0064196D movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 00641975 push ecx
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 00641976 movss [esp+0x4C], xmm2
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 0064197C movss [esp+0x50], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00641982 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00641988 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0064198E movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922284u), 0x0064199A);  // 00641994 call [0x00922284]
    c.edx = R32(c.esp + 0x34u);  // 0064199A mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 0064199E mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x3Cu);  // 006419A2 mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(0x922EB8u));  // 006419A6 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x58u, c.edx);  // 006419AE mov [esp+0x58], edx
    c.edx = c.esp + 0x58u;  // 006419B2 lea edx, [esp+0x58]
    W32(c.esp + 0x5Cu, c.eax);  // 006419B6 mov [esp+0x5C], eax
    Push(c, c.edx);  // 006419BA push edx
    c.eax = c.esp + 0x38u;  // 006419BB lea eax, [esp+0x38]
    Push(c, c.eax);  // 006419BF push eax
    W32(c.esp + 0x68u, c.ecx);  // 006419C0 mov [esp+0x68], ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006419C4 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006419CA movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006419D0 movss [esp+0x44], xmm0
    CallAt(c, R32(0x922290u), 0x006419DC);  // 006419D6 call [0x00922290]
    c.esp = c.esp + 0x20u;  // 006419DC add esp, 0x20
    Push(c, 0x80ABECu);  // 006419DF push 0x80ABEC
    c.ecx = c.esp + 0x14u;  // 006419E4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006419ED);  // 006419E8 call 0x0011EB50
    c.ecx = R32(c.esp + 0x1Cu);  // 006419ED mov ecx, [esp+0x1C]
    c.edx = R32(c.esp + 0x20u);  // 006419F1 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x24u);  // 006419F5 mov eax, [esp+0x24]
    Push(c, 0x0u);  // 006419F9 push 0x00
    W32(c.esp + 0x38u, c.ecx);  // 006419FB mov [esp+0x38], ecx
    Push(c, 0x0u);  // 006419FF push 0x00
    c.ecx = c.esp + 0x3Cu;  // 00641A01 lea ecx, [esp+0x3C]
    W32(c.esp + 0x40u, c.edx);  // 00641A05 mov [esp+0x40], edx
    Push(c, c.ecx);  // 00641A09 push ecx
    c.edx = c.esp + 0x1Cu;  // 00641A0A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00641A0E push edx
    Push(c, c.edi);  // 00641A0F push edi
    W32(c.esp + 0x98u, 0xDu);  // 00641A10 mov dword ptr [esp+0x98], 0x0D
    W32(c.esp + 0x50u, c.eax);  // 00641A1B mov [esp+0x50], eax
    CallAt(c, R32(0x9221E0u), 0x00641A25);  // 00641A1F call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 00641A25 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00641A28 lea ecx, [esp+0x10]
    W32(c.esp + 0x84u, c.esi);  // 00641A2C mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x00641A38);  // 00641A33 call 0x0011D640
    Push(c, 0x810FB8u);  // 00641A38 push 0x810FB8
    c.ecx = c.esp + 0x14u;  // 00641A3D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00641A46);  // 00641A41 call 0x0011EB50
    Push(c, 0x0u);  // 00641A46 push 0x00
    Push(c, 0x0u);  // 00641A48 push 0x00
    Push(c, 0x0u);  // 00641A4A push 0x00
    c.eax = c.esp + 0x1Cu;  // 00641A4C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00641A50 push eax
    Push(c, c.edi);  // 00641A51 push edi
    W32(c.esp + 0x98u, 0xEu);  // 00641A52 mov dword ptr [esp+0x98], 0x0E
    CallAt(c, R32(0x9221DCu), 0x00641A63);  // 00641A5D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00641A63 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00641A66 lea ecx, [esp+0x10]
    W32(c.esp + 0x84u, c.esi);  // 00641A6A mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x00641A76);  // 00641A71 call 0x0011D640
    c.ecx = R32(0x921F04u);  // 00641A76 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x7F8u);  // 00641A7C mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 00641A82 push edx
    c.eax = c.esp + 0x74u;  // 00641A83 lea eax, [esp+0x74]
    Push(c, c.eax);  // 00641A87 push eax
    CallAt(c, R32(0x922B20u), 0x00641A8E);  // 00641A88 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00641A8E mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 00641A90 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 00641A94 mov edx, [eax+0x04]
    Push(c, 0x461C4000u);  // 00641A97 push 0x461C4000
    c.ecx = c.esp + 0x58u;  // 00641A9C lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00641AA0 push ecx
    W32(c.esp + 0x60u, c.edx);  // 00641AA1 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 00641AA5 mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 00641AA8 push 0x40000000
    Push(c, 0x3F19999Au);  // 00641AAD push 0x3F19999A
    W32(c.esp + 0x6Cu, c.eax);  // 00641AB2 mov [esp+0x6C], eax
    CallAt(c, R32(0x922444u), 0x00641ABC);  // 00641AB6 call [0x00922444]
    c.edx = R32(c.esp + 0x30u);  // 00641ABC mov edx, [esp+0x30]
    Push(c, c.edx);  // 00641AC0 push edx
    CallAt(c, R32(0x922568u), 0x00641AC7);  // 00641AC1 call [0x00922568]
    Push(c, c.ebx);  // 00641AC7 push ebx
    CallAt(c, R32(0x922564u), 0x00641ACE);  // 00641AC8 call [0x00922564]
    c.ecx = R32(c.esp + 0x9Cu);  // 00641ACE mov ecx, [esp+0x9C]
    c.esp = c.esp + 0x20u;  // 00641AD5 add esp, 0x20
    W32(c.fs_base, c.ecx);  // 00641AD8 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00641ADF pop edi
    c.esi = Pop(c);  // 00641AE0 pop esi
    c.ebp = Pop(c);  // 00641AE1 pop ebp
    c.ebx = Pop(c);  // 00641AE2 pop ebx
    c.esp = c.esp + 0x78u;  // 00641AE3 add esp, 0x78
    return Ret(c);  // 00641AE6 ret
}

// BroLvl_pianlupo_VehicleMountGuys (00657C50): calls the script interface's ScrSentient_SetFloat_18, the script interface's GScr_GetNode ("targetname"), the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("goal"), the script interface's GScr_GetTagAngles ("tag_enter_driver", "tag_enter_passenger", "tag_popout"), the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's GScr_LinkToTagWithOffset ("tag_passenger2", "tag_driver", "tag_passenger"), the script interface's ScrEnt_SetAnimname ("ai_driver"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlayLoopSound ("PNO_Jeep_Away"), Scr_WaitTill, the script interface's GScr_StopSound, the script interface's ScrEnt_SetAnimname ("ai_passenger"), the script interface's ScrEnt_SetAnimname ("ai_passenger2"), Scr_StartThread_ent_ent_f_f_PIANLUPO; sets to 1 the byte +0x64 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_VehicleMountGuys(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00657C50 push 0xFFFFFFFF
    Push(c, 0x358208u);  // 00657C52 push 0x358208
    c.eax = R32(c.fs_base);  // 00657C57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00657C5D push eax
    W32(c.fs_base, c.esp);  // 00657C5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00657C65 sub esp, 0x3C
    Push(c, c.ebx);  // 00657C68 push ebx
    Push(c, c.ebp);  // 00657C69 push ebp
    Push(c, c.esi);  // 00657C6A push esi
    Push(c, c.edi);  // 00657C6B push edi
    c.esi = R32(c.esp + 0x5Cu);  // 00657C6C mov esi, [esp+0x5C]
    Push(c, 0x40800000u);  // 00657C70 push 0x40800000
    c.ebx = 0u;  // 00657C75 xor ebx, ebx
    Push(c, c.esi);  // 00657C77 push esi
    W32(c.esp + 0x5Cu, c.ebx);  // 00657C78 mov [esp+0x5C], ebx
    CallAt(c, R32(0x922DF4u), 0x00657C82);  // 00657C7C call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 00657C82 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00657C85 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00657C8A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00657C93);  // 00657C8E call 0x0011EB50
    Push(c, c.ebx);  // 00657C93 push ebx
    Push(c, c.ebx);  // 00657C94 push ebx
    c.eax = c.esp + 0x18u;  // 00657C95 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00657C99 push eax
    c.ecx = c.esp + 0x70u;  // 00657C9A lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 00657C9E push ecx
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 00657C9F mov byte ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9221CCu), 0x00657CAA);  // 00657CA4 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00657CAA add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x14u, c.eax);  // 00657CB0 mov [esp+0x14], eax
    if (ua == ub) {  // 00657CB4 jnz 0x00657CBA
        W32(c.esp + 0x14u, c.ebx);  // 00657CB6 mov [esp+0x14], ebx
    }
    c.ecx = c.esp + 0x10u;  // 00657CBA lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 00657CBE mov byte ptr [esp+0x54], 0x00
    CallAt(c, 0x0011D640, 0x00657CC8);  // 00657CC3 call 0x0011D640
    c.edx = c.esp + 0x14u;  // 00657CC8 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00657CCC push edx
    Push(c, c.esi);  // 00657CCD push esi
    CallAt(c, R32(0x922688u), 0x00657CD4);  // 00657CCE call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00657CD4 add esp, 0x08
    Push(c, 0x83AD18u);  // 00657CD7 push 0x83AD18
    Push(c, c.ecx);  // 00657CDC push ecx
    c.eax = c.esp;  // 00657CDD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00657CDF mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00657CE3 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00657CEA);  // 00657CE5 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00657CEA add esp, 0x08
    Push(c, c.ebx);  // 00657CED push ebx
    c.ecx = c.esp + 0x60u;  // 00657CEE lea ecx, [esp+0x60]
    CallAt(c, 0x0011D5D0, 0x00657CF7);  // 00657CF2 call 0x0011D5D0
    c.ebp = R32(c.esp + 0x68u);  // 00657CF7 mov ebp, [esp+0x68]
    ua = c.ebp; ub = 0xCC200ADEu;
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00657D01 mov byte ptr [esp+0x54], 0x02
    if (ua == ub) {  // 00657D06 jnz 0x00657D1E
        Push(c, 0x7F5C48u);  // 00657D08 push 0x7F5C48
        c.ecx = c.esp + 0x60u;  // 00657D0D lea ecx, [esp+0x60]
        CallAt(c, 0x0011DD20, 0x00657D16);  // 00657D11 call 0x0011DD20
        c.ebx = R32(0x8C9E90u);  // 00657D16 mov ebx, [0x008C9E90]
        goto loc_00657D58;  // 00657D1C jmp 0x00657D58
    }
    if (c.ebp == 0x8F60E25Cu) {  // 00657D24 jnz 0x00657D3C
        Push(c, 0x7F5C34u);  // 00657D26 push 0x7F5C34
        c.ecx = c.esp + 0x60u;  // 00657D2B lea ecx, [esp+0x60]
        CallAt(c, 0x0011DD20, 0x00657D34);  // 00657D2F call 0x0011DD20
        c.ebx = R32(0x8C9F08u);  // 00657D34 mov ebx, [0x008C9F08]
        goto loc_00657D58;  // 00657D3A jmp 0x00657D58
    }
    if (c.ebp != 0x26C750FBu) goto loc_00657D58;  // 00657D42 jnz 0x00657D58
    Push(c, 0x839FD4u);  // 00657D44 push 0x839FD4
    c.ecx = c.esp + 0x60u;  // 00657D49 lea ecx, [esp+0x60]
    CallAt(c, 0x0011DD20, 0x00657D52);  // 00657D4D call 0x0011DD20
    c.ebx = R32(0x8C9ECCu);  // 00657D52 mov ebx, [0x008C9ECC]
loc_00657D58:
    LoadSS(c, 0, R32(0x922EB8u));  // 00657D58 movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(c.esp + 0x60u);  // 00657D60 mov edi, [esp+0x60]
    c.eax = c.esp + 0x5Cu;  // 00657D64 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 00657D68 push eax
    c.ecx = c.esp + 0x20u;  // 00657D69 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00657D6D push ecx
    Push(c, c.edi);  // 00657D6E push edi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00657D6F movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00657D75 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00657D7B movss [esp+0x30], xmm0
    CallAt(c, R32(0x922620u), 0x00657D87);  // 00657D81 call [0x00922620]
    c.edx = R32(c.esp + 0x28u);  // 00657D87 mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 00657D8B mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x30u);  // 00657D8F mov ecx, [esp+0x30]
    LoadSS(c, 0, R32(0x922EB8u));  // 00657D93 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x34u, c.edx);  // 00657D9B mov [esp+0x34], edx
    c.edx = c.esp + 0x68u;  // 00657D9F lea edx, [esp+0x68]
    W32(c.esp + 0x38u, c.eax);  // 00657DA3 mov [esp+0x38], eax
    Push(c, c.edx);  // 00657DA7 push edx
    c.eax = c.esp + 0x2Cu;  // 00657DA8 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00657DAC push eax
    Push(c, c.edi);  // 00657DAD push edi
    W32(c.esp + 0x48u, c.ecx);  // 00657DAE mov [esp+0x48], ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00657DB2 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00657DB8 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00657DBE movss [esp+0x3C], xmm0
    CallAt(c, R32(0x92261Cu), 0x00657DCA);  // 00657DC4 call [0x0092261C]
    c.ecx = R32(c.esp + 0x34u);  // 00657DCA mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 00657DCE mov edx, [esp+0x38]
    c.eax = R32(c.esp + 0x3Cu);  // 00657DD2 mov eax, [esp+0x3C]
    Push(c, c.ebx);  // 00657DD6 push ebx
    W32(c.esp + 0x50u, c.ecx);  // 00657DD7 mov [esp+0x50], ecx
    c.ecx = c.esp + 0x44u;  // 00657DDB lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00657DDF push ecx
    W32(c.esp + 0x58u, c.edx);  // 00657DE0 mov [esp+0x58], edx
    c.edx = c.esp + 0x54u;  // 00657DE4 lea edx, [esp+0x54]
    Push(c, c.edx);  // 00657DE8 push edx
    Push(c, 0x54E3B2B6u);  // 00657DE9 push 0x54E3B2B6
    Push(c, c.esi);  // 00657DEE push esi
    W32(c.esp + 0x68u, c.eax);  // 00657DEF mov [esp+0x68], eax
    CallAt(c, R32(0x9224C0u), 0x00657DF9);  // 00657DF3 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 00657DF9 add esp, 0x2C
    c.eax = 0x54E3B2B6u;  // 00657DFC mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00657E01 push eax
    Push(c, c.ecx);  // 00657E02 push ecx
    c.eax = c.esp;  // 00657E03 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 00657E05 mov [esp+0x70], esp
    W32(c.eax, c.esi);  // 00657E09 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00657E10);  // 00657E0B call 0x0011E570
    c.eax = R32(0x921F04u);  // 00657E10 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x944u);  // 00657E15 mov ecx, [eax+0x944]
    c.esp = c.esp + 0x8u;  // 00657E1B add esp, 0x08
    c.ecx = c.ecx + 1u;  // 00657E1E inc ecx
    ua = c.ebp; ub = 0x26C750FBu;
    W32(c.eax + 0x944u, c.ecx);  // 00657E25 mov [eax+0x944], ecx
    c.ecx = c.esp + 0x5Cu;  // 00657E2B lea ecx, [esp+0x5C]
    if (ua == ub) {  // 00657E2F jnz 0x00657E42
        Push(c, 0x7F5C08u);  // 00657E31 push 0x7F5C08
        CallAt(c, 0x0011DD20, 0x00657E3B);  // 00657E36 call 0x0011DD20
        c.ebx = 0x2E207818u;  // 00657E3B mov ebx, 0x2E207818
        goto loc_00657E6A;  // 00657E40 jmp 0x00657E6A
    }
    if (c.ebp == 0xCC200ADEu) {  // 00657E48 jnz 0x00657E5B
        Push(c, 0x7F5C28u);  // 00657E4A push 0x7F5C28
        CallAt(c, 0x0011DD20, 0x00657E54);  // 00657E4F call 0x0011DD20
        c.ebx = 0xF1BB6FDu;  // 00657E54 mov ebx, 0xF1BB6FD
        goto loc_00657E6A;  // 00657E59 jmp 0x00657E6A
    }
    Push(c, 0x7F5C18u);  // 00657E5B push 0x7F5C18
    CallAt(c, 0x0011DD20, 0x00657E65);  // 00657E60 call 0x0011DD20
    c.ebx = 0x517103C1u;  // 00657E65 mov ebx, 0x517103C1
loc_00657E6A:
    c.xmm[0] = X86Xmm{};  // 00657E6A xorps xmm0, xmm0
    c.ebp = 0u;  // 00657E6D xor ebp, ebp
    Push(c, c.ebp);  // 00657E6F push ebp
    c.eax = c.esp + 0x20u;  // 00657E70 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00657E74 push eax
    c.ecx = c.esp + 0x48u;  // 00657E75 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00657E79 push ecx
    c.edx = c.esp + 0x68u;  // 00657E7A lea edx, [esp+0x68]
    Push(c, c.edx);  // 00657E7E push edx
    Push(c, c.edi);  // 00657E7F push edi
    Push(c, c.esi);  // 00657E80 push esi
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00657E81 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00657E87 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00657E8D movss [esp+0x3C], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00657E93 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00657E99 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00657E9F movss [esp+0x60], xmm0
    CallAt(c, R32(0x9224F4u), 0x00657EAB);  // 00657EA5 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 00657EAB add esp, 0x18
    if (c.ebx != 0xF1BB6FDu) goto loc_00657F93;  // 00657EB4 jnz 0x00657F93
    Push(c, 0x812E74u);  // 00657EBA push 0x812E74
    c.ecx = c.esp + 0x6Cu;  // 00657EBF lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x00657EC8);  // 00657EC3 call 0x0011EB50
    Push(c, c.ecx);  // 00657EC8 push ecx
    c.eax = c.esp + 0x6Cu;  // 00657EC9 lea eax, [esp+0x6C]
    c.ecx = c.esp;  // 00657ECD mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00657ECF mov [esp+0x14], esp
    Push(c, c.eax);  // 00657ED3 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 00657ED4 mov byte ptr [esp+0x5C], 0x03
    CallAt(c, 0x0011D5E0, 0x00657EDE);  // 00657ED9 call 0x0011D5E0
    Push(c, c.esi);  // 00657EDE push esi
    CallAt(c, R32(0x922C44u), 0x00657EE5);  // 00657EDF call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00657EE5 add esp, 0x08
    c.ecx = c.esp + 0x68u;  // 00657EE8 lea ecx, [esp+0x68]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00657EEC mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00657EF6);  // 00657EF1 call 0x0011D640
    c.ebx = R32(0x922EC0u);  // 00657EF6 mov ebx, [0x00922EC0]
    Push(c, 0x18u);  // 00657EFC push 0x18
    CallAt(c, R32(0x922928u), 0x00657F04);  // 00657EFE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00657F04 add esp, 0x04
    if (c.eax != c.ebp) {  // 00657F09 jz 0x00657F26
        W32(c.eax, 0x7FFBE4u);  // 00657F0B mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x64F000u);  // 00657F11 mov dword ptr [eax+0x04], 0x64F000
        W32(c.eax + 0x8u, c.esi);  // 00657F18 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00657F1B mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.ebp);  // 00657F1E mov [eax+0x10], ebp
        W32(c.eax + 0x14u, c.ebx);  // 00657F21 mov [eax+0x14], ebx
        goto loc_00657F28;  // 00657F24 jmp 0x00657F28
    }
    c.eax = 0u;  // 00657F26 xor eax, eax
loc_00657F28:
    Push(c, c.ebp);  // 00657F28 push ebp
    Push(c, c.eax);  // 00657F29 push eax
    Push(c, c.esi);  // 00657F2A push esi
    Push(c, c.ebp);  // 00657F2B push ebp
    Push(c, c.ebp);  // 00657F2C push ebp
    Push(c, c.ebp);  // 00657F2D push ebp
    CallAt(c, R32(0x92216Cu), 0x00657F34);  // 00657F2E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00657F34 add esp, 0x18
    Push(c, 0x812E64u);  // 00657F37 push 0x812E64
    c.ecx = c.esp + 0x6Cu;  // 00657F3C lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x00657F45);  // 00657F40 call 0x0011EB50
    Push(c, c.ebp);  // 00657F45 push ebp
    Push(c, c.ebp);  // 00657F46 push ebp
    Push(c, 0x25635B90u);  // 00657F47 push 0x25635B90
    c.ecx = c.esp + 0x74u;  // 00657F4C lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 00657F50 push ecx
    Push(c, c.edi);  // 00657F51 push edi
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 00657F52 mov byte ptr [esp+0x68], 0x04
    CallAt(c, R32(0x9221E4u), 0x00657F5D);  // 00657F57 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00657F5D add esp, 0x14
    c.ecx = c.esp + 0x68u;  // 00657F60 lea ecx, [esp+0x68]
    c.esi = c.eax;  // 00657F64 mov esi, eax
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00657F66 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00657F70);  // 00657F6B call 0x0011D640
    c.eax = 0x25635B90u;  // 00657F70 mov eax, 0x25635B90
    Push(c, c.eax);  // 00657F75 push eax
    Push(c, c.ecx);  // 00657F76 push ecx
    c.eax = c.esp;  // 00657F77 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 00657F79 mov [esp+0x70], esp
    W32(c.eax, c.edi);  // 00657F7D mov [eax], edi
    CallAt(c, 0x0011E570, 0x00657F84);  // 00657F7F call 0x0011E570
    Push(c, c.esi);  // 00657F84 push esi
    CallAt(c, R32(0x9221ECu), 0x00657F8B);  // 00657F85 call [0x009221EC]
    c.esp = c.esp + 0xCu;  // 00657F8B add esp, 0x0C
    goto loc_00658077;  // 00657F8E jmp 0x00658077
loc_00657F93:
    if (c.ebx == 0x517103C1u) {  // 00657F99 jnz 0x00657FFD
        Push(c, 0x812E54u);  // 00657F9B push 0x812E54
        c.ecx = c.esp + 0x6Cu;  // 00657FA0 lea ecx, [esp+0x6C]
        CallAt(c, 0x0011EB50, 0x00657FA9);  // 00657FA4 call 0x0011EB50
        Push(c, c.ecx);  // 00657FA9 push ecx
        c.edx = c.esp + 0x6Cu;  // 00657FAA lea edx, [esp+0x6C]
        c.ecx = c.esp;  // 00657FAE mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 00657FB0 mov [esp+0x14], esp
        Push(c, c.edx);  // 00657FB4 push edx
        W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 00657FB5 mov byte ptr [esp+0x5C], 0x05
        CallAt(c, 0x0011D5E0, 0x00657FBF);  // 00657FBA call 0x0011D5E0
        Push(c, c.esi);  // 00657FBF push esi
        CallAt(c, R32(0x922C44u), 0x00657FC6);  // 00657FC0 call [0x00922C44]
        c.esp = c.esp + 0x8u;  // 00657FC6 add esp, 0x08
        c.ecx = c.esp + 0x68u;  // 00657FC9 lea ecx, [esp+0x68]
        W8(c.esp + 0x54u, uint8_t(0x2u));  // 00657FCD mov byte ptr [esp+0x54], 0x02
        CallAt(c, 0x0011D640, 0x00657FD7);  // 00657FD2 call 0x0011D640
        c.eax = R32(0x922EC0u);  // 00657FD7 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x68u;  // 00657FDC lea ecx, [esp+0x68]
        Push(c, c.ecx);  // 00657FE0 push ecx
        W32(c.esp + 0x6Cu, c.eax);  // 00657FE1 mov [esp+0x6C], eax
        c.edx = c.esp + 0x14u;  // 00657FE5 lea edx, [esp+0x14]
        Push(c, c.edx);  // 00657FE9 push edx
        c.eax = c.esp + 0x68u;  // 00657FEA lea eax, [esp+0x68]
        Push(c, c.eax);  // 00657FEE push eax
        Push(c, c.ecx);  // 00657FEF push ecx
        W32(c.esp + 0x28u, c.esp);  // 00657FF0 mov [esp+0x28], esp
        c.eax = c.esp;  // 00657FF4 mov eax, esp
        Push(c, 0x64FAE0u);  // 00657FF6 push 0x64FAE0
        goto loc_00658065;  // 00657FFB jmp 0x00658065
    }
    if (c.ebx != 0x2E207818u) goto loc_00658077;  // 00658003 jnz 0x00658077
    Push(c, 0x812E44u);  // 00658005 push 0x812E44
    c.ecx = c.esp + 0x6Cu;  // 0065800A lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x00658013);  // 0065800E call 0x0011EB50
    Push(c, c.ecx);  // 00658013 push ecx
    c.edx = c.esp + 0x6Cu;  // 00658014 lea edx, [esp+0x6C]
    c.ecx = c.esp;  // 00658018 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0065801A mov [esp+0x1C], esp
    Push(c, c.edx);  // 0065801E push edx
    W8(c.esp + 0x5Cu, uint8_t(0x6u));  // 0065801F mov byte ptr [esp+0x5C], 0x06
    CallAt(c, 0x0011D5E0, 0x00658029);  // 00658024 call 0x0011D5E0
    Push(c, c.esi);  // 00658029 push esi
    CallAt(c, R32(0x922C44u), 0x00658030);  // 0065802A call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00658030 add esp, 0x08
    c.ecx = c.esp + 0x68u;  // 00658033 lea ecx, [esp+0x68]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00658037 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00658041);  // 0065803C call 0x0011D640
    c.eax = R32(0x922EC0u);  // 00658041 mov eax, [0x00922EC0]
    c.ecx = c.esp + 0x68u;  // 00658046 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0065804A push ecx
    W32(c.esp + 0x6Cu, c.eax);  // 0065804B mov [esp+0x6C], eax
    c.edx = c.esp + 0x14u;  // 0065804F lea edx, [esp+0x14]
    Push(c, c.edx);  // 00658053 push edx
    c.eax = c.esp + 0x68u;  // 00658054 lea eax, [esp+0x68]
    Push(c, c.eax);  // 00658058 push eax
    Push(c, c.ecx);  // 00658059 push ecx
    W32(c.esp + 0x28u, c.esp);  // 0065805A mov [esp+0x28], esp
    c.eax = c.esp;  // 0065805E mov eax, esp
    Push(c, 0x6506F0u);  // 00658060 push 0x6506F0
loc_00658065:
    Push(c, c.ebp);  // 00658065 push ebp
    Push(c, c.ebp);  // 00658066 push ebp
    Push(c, c.ebp);  // 00658067 push ebp
    Push(c, c.ebp);  // 00658068 push ebp
    W32(c.eax, c.esi);  // 00658069 mov [eax], esi
    W32(c.esp + 0x34u, c.ebp);  // 0065806B mov [esp+0x34], ebp
    CallAt(c, 0x00660240, 0x00658074);  // 0065806F call 0x00660240
    c.esp = c.esp + 0x24u;  // 00658074 add esp, 0x24
loc_00658077:
    c.ecx = c.esp + 0x5Cu;  // 00658077 lea ecx, [esp+0x5C]
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 0065807B mov byte ptr [esp+0x54], 0x00
    CallAt(c, 0x0011D640, 0x00658085);  // 00658080 call 0x0011D640
    c.ecx = c.esp + 0x64u;  // 00658085 lea ecx, [esp+0x64]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 00658089 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00658096);  // 00658091 call 0x0011D640
    c.ecx = R32(c.esp + 0x4Cu);  // 00658096 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 0065809A pop edi
    c.esi = Pop(c);  // 0065809B pop esi
    c.ebp = Pop(c);  // 0065809C pop ebp
    W32(c.fs_base, c.ecx);  // 0065809D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006580A4 pop ebx
    c.esp = c.esp + 0x48u;  // 006580A5 add esp, 0x48
    return Ret(c);  // 006580A8 ret
}

// Bro_pianlupo__event5_river_init (00658270): calls the script interface's GScr_GetEntArray ("ev5_river_start"), Scr_HashName ("piano_lupo::event5_river_init"), the script interface's GScr_GetEntVar, the script interface's GScr_GetEntArray ("jesse436"), the script interface's GScr_Delete, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev5_river_start"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0xE2A210CF, 0xEE2890D4, 0xD70E427F); sets to 1 the byte +0x951 of an object it holds (the level object for a notify); threads of BroLvl_piano_lupo_Event5FlakPuffs, BroLvl_piano_lupo_Ev5DeadGuy; in an SEH frame, its script strings released
void Bro_pianlupo__event5_river_init(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00658270 push 0xFFFFFFFF
    Push(c, 0x35824Cu);  // 00658272 push 0x35824C
    c.eax = R32(c.fs_base);  // 00658277 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0065827D push eax
    W32(c.fs_base, c.esp);  // 0065827E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00658285 sub esp, 0x0C
    Push(c, c.esi);  // 00658288 push esi
    Push(c, 0x811420u);  // 00658289 push 0x811420
    c.ecx = c.esp + 0x8u;  // 0065828E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00658297);  // 00658292 call 0x0011EB50
    Push(c, 0x0u);  // 00658297 push 0x00
    Push(c, 0x0u);  // 00658299 push 0x00
    Push(c, 0x0u);  // 0065829B push 0x00
    c.eax = c.esp + 0x10u;  // 0065829D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 006582A1 push 0xD786B4C
    Push(c, c.eax);  // 006582A6 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 006582A7 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x006582B5);  // 006582AF call [0x009221C4]
    c.ecx = c.esp + 0x20u;  // 006582B5 lea ecx, [esp+0x20]
    Push(c, 0x812E9Cu);  // 006582B9 push 0x812E9C
    Push(c, c.ecx);  // 006582BE push ecx
    c.esi = c.eax;  // 006582BF mov esi, eax
    CallAt(c, 0x0011D890, 0x006582C6);  // 006582C1 call 0x0011D890
    c.eax = R32(c.eax);  // 006582C6 mov eax, [eax]
    Push(c, c.eax);  // 006582C8 push eax
    Push(c, 0xE2A210CFu);  // 006582C9 push 0xE2A210CF
    Push(c, c.esi);  // 006582CE push esi
    CallAt(c, R32(0x9221C0u), 0x006582D5);  // 006582CF call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 006582D5 add esp, 0x28
    c.ecx = c.esp + 0x4u;  // 006582D8 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006582DC mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006582E9);  // 006582E4 call 0x0011D640
    Push(c, 0x812E90u);  // 006582E9 push 0x812E90
    c.ecx = c.esp + 0x8u;  // 006582EE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006582F7);  // 006582F2 call 0x0011EB50
    Push(c, 0x0u);  // 006582F7 push 0x00
    Push(c, 0x0u);  // 006582F9 push 0x00
    Push(c, 0x0u);  // 006582FB push 0x00
    c.edx = c.esp + 0x10u;  // 006582FD lea edx, [esp+0x10]
    Push(c, 0xEE2890D4u);  // 00658301 push 0xEE2890D4
    Push(c, c.edx);  // 00658306 push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 00658307 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x00658315);  // 0065830F call [0x009221C4]
    Push(c, c.eax);  // 00658315 push eax
    CallAt(c, R32(0x922540u), 0x0065831C);  // 00658316 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0065831C add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 0065831F lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00658323 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00658330);  // 0065832B call 0x0011D640
    c.eax = R32(0x921F04u);  // 00658330 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00658337 jz 0x0065833E
        c.eax = c.eax + 0x4u;  // 00658339 add eax, 0x04
        goto loc_00658340;  // 0065833C jmp 0x00658340
    }
    c.eax = 0u;  // 0065833E xor eax, eax
loc_00658340:
    c.eax = R32(c.eax);  // 00658340 mov eax, [eax]
    Push(c, 0xD70E427Fu);  // 00658342 push 0xD70E427F
    Push(c, c.eax);  // 00658347 push eax
    CallAt(c, R32(0x9221A4u), 0x0065834E);  // 00658348 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0065834E mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00658353 add esp, 0x08
    if (c.eax != 0) {  // 00658358 jz 0x0065835F
        c.eax = c.eax + 0x4u;  // 0065835A add eax, 0x04
        goto loc_00658361;  // 0065835D jmp 0x00658361
    }
    c.eax = 0u;  // 0065835F xor eax, eax
loc_00658361:
    c.esi = R32(c.eax);  // 00658361 mov esi, [eax]
    Push(c, 0xCu);  // 00658363 push 0x0C
    CallAt(c, R32(0x922928u), 0x0065836B);  // 00658365 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065836B add esp, 0x04
    if (c.eax != 0) {  // 00658370 jz 0x00658384
        W32(c.eax, 0x7F5BA0u);  // 00658372 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x644640u);  // 00658378 mov dword ptr [eax+0x04], 0x644640
        W32(c.eax + 0x8u, c.esi);  // 0065837F mov [eax+0x08], esi
        goto loc_00658386;  // 00658382 jmp 0x00658386
    }
    c.eax = 0u;  // 00658384 xor eax, eax
loc_00658386:
    Push(c, 0x0u);  // 00658386 push 0x00
    Push(c, c.eax);  // 00658388 push eax
    Push(c, c.esi);  // 00658389 push esi
    Push(c, 0x0u);  // 0065838A push 0x00
    Push(c, 0x0u);  // 0065838C push 0x00
    Push(c, 0x0u);  // 0065838E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00658396);  // 00658390 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00658396 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0065839B add esp, 0x18
    if (c.eax != 0) {  // 006583A0 jz 0x006583A7
        c.eax = c.eax + 0x4u;  // 006583A2 add eax, 0x04
        goto loc_006583A9;  // 006583A5 jmp 0x006583A9
    }
    c.eax = 0u;  // 006583A7 xor eax, eax
loc_006583A9:
    c.esi = R32(c.eax);  // 006583A9 mov esi, [eax]
    Push(c, 0xCu);  // 006583AB push 0x0C
    CallAt(c, R32(0x922928u), 0x006583B3);  // 006583AD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006583B3 add esp, 0x04
    if (c.eax != 0) {  // 006583B8 jz 0x006583CC
        W32(c.eax, 0x7F5BA0u);  // 006583BA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6207F0u);  // 006583C0 mov dword ptr [eax+0x04], 0x6207F0
        W32(c.eax + 0x8u, c.esi);  // 006583C7 mov [eax+0x08], esi
        goto loc_006583CE;  // 006583CA jmp 0x006583CE
    }
    c.eax = 0u;  // 006583CC xor eax, eax
loc_006583CE:
    Push(c, 0x0u);  // 006583CE push 0x00
    Push(c, c.eax);  // 006583D0 push eax
    Push(c, c.esi);  // 006583D1 push esi
    Push(c, 0x0u);  // 006583D2 push 0x00
    Push(c, 0x0u);  // 006583D4 push 0x00
    Push(c, 0x0u);  // 006583D6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006583DE);  // 006583D8 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006583DE mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006583E3 add esp, 0x18
    if (c.eax != 0) {  // 006583E8 jz 0x006583EF
        c.eax = c.eax + 0x4u;  // 006583EA add eax, 0x04
        goto loc_006583F1;  // 006583ED jmp 0x006583F1
    }
    c.eax = 0u;  // 006583EF xor eax, eax
loc_006583F1:
    c.esi = R32(c.eax);  // 006583F1 mov esi, [eax]
    Push(c, 0xCu);  // 006583F3 push 0x0C
    CallAt(c, R32(0x922928u), 0x006583FB);  // 006583F5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006583FB add esp, 0x04
    if (c.eax != 0) {  // 00658400 jz 0x00658414
        W32(c.eax, 0x7F5BA0u);  // 00658402 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6580B0u);  // 00658408 mov dword ptr [eax+0x04], 0x6580B0
        W32(c.eax + 0x8u, c.esi);  // 0065840F mov [eax+0x08], esi
        goto loc_00658416;  // 00658412 jmp 0x00658416
    }
    c.eax = 0u;  // 00658414 xor eax, eax
loc_00658416:
    Push(c, 0x0u);  // 00658416 push 0x00
    Push(c, c.eax);  // 00658418 push eax
    Push(c, c.esi);  // 00658419 push esi
    Push(c, 0x0u);  // 0065841A push 0x00
    Push(c, 0x0u);  // 0065841C push 0x00
    Push(c, 0x0u);  // 0065841E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00658426);  // 00658420 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00658426 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0065842B add esp, 0x18
    if (c.eax != 0) {  // 00658430 jz 0x00658437
        c.eax = c.eax + 0x4u;  // 00658432 add eax, 0x04
        goto loc_00658439;  // 00658435 jmp 0x00658439
    }
    c.eax = 0u;  // 00658437 xor eax, eax
loc_00658439:
    c.esi = R32(c.eax);  // 00658439 mov esi, [eax]
    Push(c, 0xCu);  // 0065843B push 0x0C
    CallAt(c, R32(0x922928u), 0x00658443);  // 0065843D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00658443 add esp, 0x04
    if (c.eax != 0) {  // 00658448 jz 0x0065845C
        W32(c.eax, 0x7F5BA0u);  // 0065844A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x63D4A0u);  // 00658450 mov dword ptr [eax+0x04], 0x63D4A0
        W32(c.eax + 0x8u, c.esi);  // 00658457 mov [eax+0x08], esi
        goto loc_0065845E;  // 0065845A jmp 0x0065845E
    }
    c.eax = 0u;  // 0065845C xor eax, eax
loc_0065845E:
    Push(c, 0x0u);  // 0065845E push 0x00
    Push(c, c.eax);  // 00658460 push eax
    Push(c, c.esi);  // 00658461 push esi
    Push(c, 0x0u);  // 00658462 push 0x00
    Push(c, 0x0u);  // 00658464 push 0x00
    Push(c, 0x0u);  // 00658466 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065846E);  // 00658468 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0065846E mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00658473 add esp, 0x18
    if (c.eax != 0) {  // 00658478 jz 0x0065847F
        c.eax = c.eax + 0x4u;  // 0065847A add eax, 0x04
        goto loc_00658481;  // 0065847D jmp 0x00658481
    }
    c.eax = 0u;  // 0065847F xor eax, eax
loc_00658481:
    c.esi = R32(c.eax);  // 00658481 mov esi, [eax]
    Push(c, 0xCu);  // 00658483 push 0x0C
    CallAt(c, R32(0x922928u), 0x0065848B);  // 00658485 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065848B add esp, 0x04
    if (c.eax != 0) {  // 00658490 jz 0x006584A4
        W32(c.eax, 0x7F5BA0u);  // 00658492 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x620980u);  // 00658498 mov dword ptr [eax+0x04], 0x620980
        W32(c.eax + 0x8u, c.esi);  // 0065849F mov [eax+0x08], esi
        goto loc_006584A6;  // 006584A2 jmp 0x006584A6
    }
    c.eax = 0u;  // 006584A4 xor eax, eax
loc_006584A6:
    Push(c, 0x0u);  // 006584A6 push 0x00
    Push(c, c.eax);  // 006584A8 push eax
    Push(c, c.esi);  // 006584A9 push esi
    Push(c, 0x0u);  // 006584AA push 0x00
    Push(c, 0x0u);  // 006584AC push 0x00
    Push(c, 0x0u);  // 006584AE push 0x00
    CallAt(c, R32(0x92216Cu), 0x006584B6);  // 006584B0 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006584B6 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006584BB add esp, 0x18
    if (c.eax != 0) {  // 006584C0 jz 0x006584C7
        c.eax = c.eax + 0x4u;  // 006584C2 add eax, 0x04
        goto loc_006584C9;  // 006584C5 jmp 0x006584C9
    }
    c.eax = 0u;  // 006584C7 xor eax, eax
loc_006584C9:
    c.esi = R32(c.eax);  // 006584C9 mov esi, [eax]
    Push(c, 0xCu);  // 006584CB push 0x0C
    CallAt(c, R32(0x922928u), 0x006584D3);  // 006584CD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006584D3 add esp, 0x04
    if (c.eax != 0) {  // 006584D8 jz 0x006584EC
        W32(c.eax, 0x7F5BA0u);  // 006584DA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x620660u);  // 006584E0 mov dword ptr [eax+0x04], 0x620660
        W32(c.eax + 0x8u, c.esi);  // 006584E7 mov [eax+0x08], esi
        goto loc_006584EE;  // 006584EA jmp 0x006584EE
    }
    c.eax = 0u;  // 006584EC xor eax, eax
loc_006584EE:
    Push(c, 0x0u);  // 006584EE push 0x00
    Push(c, c.eax);  // 006584F0 push eax
    Push(c, c.esi);  // 006584F1 push esi
    Push(c, 0x0u);  // 006584F2 push 0x00
    Push(c, 0x0u);  // 006584F4 push 0x00
    Push(c, 0x0u);  // 006584F6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006584FE);  // 006584F8 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006584FE mov eax, [0x00921F04]
    W8(c.eax + 0x951u, uint8_t(0x1u));  // 00658503 mov byte ptr [eax+0x951], 0x01
    c.eax = R32(0x921F04u);  // 0065850A mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0065850F add esp, 0x18
    if (c.eax != 0) {  // 00658514 jz 0x0065851B
        c.ecx = c.eax + 0x4u;  // 00658516 lea ecx, [eax+0x04]
        goto loc_0065851D;  // 00658519 jmp 0x0065851D
    }
    c.ecx = 0u;  // 0065851B xor ecx, ecx
loc_0065851D:
    c.eax = 0xC5377526u;  // 0065851D mov eax, 0xC5377526
    Push(c, c.eax);  // 00658522 push eax
    Push(c, c.ecx);  // 00658523 push ecx
    c.ecx = R32(c.ecx);  // 00658524 mov ecx, [ecx]
    c.eax = c.esp;  // 00658526 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00658528 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0065852C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00658533);  // 0065852E call 0x0011E570
    c.eax = R32(0x921F04u);  // 00658533 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00658538 add esp, 0x08
    if (c.eax != 0) {  // 0065853D jz 0x00658544
        c.eax = c.eax + 0x4u;  // 0065853F add eax, 0x04
        goto loc_00658546;  // 00658542 jmp 0x00658546
    }
    c.eax = 0u;  // 00658544 xor eax, eax
loc_00658546:
    c.esi = R32(c.eax);  // 00658546 mov esi, [eax]
    Push(c, 0xCu);  // 00658548 push 0x0C
    CallAt(c, R32(0x922928u), 0x00658550);  // 0065854A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00658550 add esp, 0x04
    if (c.eax != 0) {  // 00658555 jz 0x00658569
        W32(c.eax, 0x7F5BA0u);  // 00658557 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60EE00u);  // 0065855D mov dword ptr [eax+0x04], 0x60EE00
        W32(c.eax + 0x8u, c.esi);  // 00658564 mov [eax+0x08], esi
        goto loc_0065856B;  // 00658567 jmp 0x0065856B
    }
    c.eax = 0u;  // 00658569 xor eax, eax
loc_0065856B:
    Push(c, 0x0u);  // 0065856B push 0x00
    Push(c, c.eax);  // 0065856D push eax
    Push(c, c.esi);  // 0065856E push esi
    Push(c, 0x0u);  // 0065856F push 0x00
    Push(c, 0x0u);  // 00658571 push 0x00
    Push(c, 0x0u);  // 00658573 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065857B);  // 00658575 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0065857B mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00658580 add esp, 0x18
    if (c.eax != 0) {  // 00658585 jz 0x0065858C
        c.eax = c.eax + 0x4u;  // 00658587 add eax, 0x04
        goto loc_0065858E;  // 0065858A jmp 0x0065858E
    }
    c.eax = 0u;  // 0065858C xor eax, eax
loc_0065858E:
    c.esi = R32(c.eax);  // 0065858E mov esi, [eax]
    Push(c, 0xCu);  // 00658590 push 0x0C
    CallAt(c, R32(0x922928u), 0x00658598);  // 00658592 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00658598 add esp, 0x04
    if (c.eax != 0) {  // 0065859D jz 0x006585B1
        W32(c.eax, 0x7F5BA0u);  // 0065859F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x62ACE0u);  // 006585A5 mov dword ptr [eax+0x04], 0x62ACE0
        W32(c.eax + 0x8u, c.esi);  // 006585AC mov [eax+0x08], esi
        goto loc_006585B3;  // 006585AF jmp 0x006585B3
    }
    c.eax = 0u;  // 006585B1 xor eax, eax
loc_006585B3:
    Push(c, 0x0u);  // 006585B3 push 0x00
    Push(c, c.eax);  // 006585B5 push eax
    Push(c, c.esi);  // 006585B6 push esi
    Push(c, 0x0u);  // 006585B7 push 0x00
    Push(c, 0x0u);  // 006585B9 push 0x00
    Push(c, 0x0u);  // 006585BB push 0x00
    CallAt(c, R32(0x92216Cu), 0x006585C3);  // 006585BD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006585C3 add esp, 0x18
    Push(c, 0x811420u);  // 006585C6 push 0x811420
    c.ecx = c.esp + 0xCu;  // 006585CB lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006585D4);  // 006585CF call 0x0011EB50
    Push(c, 0x0u);  // 006585D4 push 0x00
    Push(c, 0x0u);  // 006585D6 push 0x00
    Push(c, 0x0u);  // 006585D8 push 0x00
    c.edx = c.esp + 0x14u;  // 006585DA lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 006585DE push 0xD786B4C
    Push(c, c.edx);  // 006585E3 push edx
    W32(c.esp + 0x2Cu, 0x2u);  // 006585E4 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221C4u), 0x006585F2);  // 006585EC call [0x009221C4]
    Push(c, 0xCu);  // 006585F2 push 0x0C
    c.esi = c.eax;  // 006585F4 mov esi, eax
    CallAt(c, R32(0x922928u), 0x006585FC);  // 006585F6 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 006585FC add esp, 0x18
    if (c.eax != 0) {  // 00658601 jz 0x00658615
        W32(c.eax, 0x7F5BA0u);  // 00658603 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 00658609 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 00658610 mov [eax+0x08], esi
        goto loc_00658617;  // 00658613 jmp 0x00658617
    }
    c.eax = 0u;  // 00658615 xor eax, eax
loc_00658617:
    Push(c, 0x0u);  // 00658617 push 0x00
    Push(c, c.eax);  // 00658619 push eax
    Push(c, c.esi);  // 0065861A push esi
    Push(c, 0x0u);  // 0065861B push 0x00
    Push(c, 0x0u);  // 0065861D push 0x00
    Push(c, 0x0u);  // 0065861F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00658627);  // 00658621 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00658627 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0065862A lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0065862E mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0065863B);  // 00658636 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0065863B mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0065863F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00658646 pop esi
    c.esp = c.esp + 0x18u;  // 00658647 add esp, 0x18
    return Ret(c);  // 0065864A ret
}

// BroLvl_pianlupo_Ev5WoundedAndMangin (006592F0): calls the script interface's GScr_GetEntArray ("ev5_wounded1"), the script interface's GScr_GetEntArray ("ev5_wounded2"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's Scr_EntSetModel ("c_82ndInf_02") (2 times), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Delete (2 times), the script interface's GScr_GetEntArray ("ev5_naval_guy"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrEnt_SetAnimname ("mangin"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev5_mangin_org"), the script interface's GScr_LinkTo, the script interface's Ent_SetSightFlags, the script interface's Actor_SetAllowedStances, the script interface's GScr_FindZone ("piano_lupo_zone11a"), Scr_WaitOnObject, the script interface's GScr_GetEntArray ("ev6_start_trig", "trigger"), ScrWait_NotifyName, the script interface's GScr_Delete (3 times); threads of BroScr_MagicBulletShield; in an SEH frame, its script strings released
void BroLvl_pianlupo_Ev5WoundedAndMangin(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006592F0 push 0xFFFFFFFF
    Push(c, 0x358380u);  // 006592F2 push 0x358380
    c.eax = R32(c.fs_base);  // 006592F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006592FD push eax
    W32(c.fs_base, c.esp);  // 006592FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 00659305 sub esp, 0x2C
    Push(c, c.ebx);  // 00659308 push ebx
    Push(c, c.ebp);  // 00659309 push ebp
    Push(c, c.esi);  // 0065930A push esi
    Push(c, c.edi);  // 0065930B push edi
    Push(c, 0x813098u);  // 0065930C push 0x813098
    c.ecx = c.esp + 0x14u;  // 00659311 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065931A);  // 00659315 call 0x0011EB50
    Push(c, 0x0u);  // 0065931A push 0x00
    Push(c, 0x0u);  // 0065931C push 0x00
    Push(c, 0x0u);  // 0065931E push 0x00
    c.eax = c.esp + 0x1Cu;  // 00659320 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00659324 push 0xD786B4C
    Push(c, c.eax);  // 00659329 push eax
    W32(c.esp + 0x58u, 0x0u);  // 0065932A mov dword ptr [esp+0x58], 0x00
    CallAt(c, R32(0x9221C4u), 0x00659338);  // 00659332 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00659338 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0065933B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0065933E lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 00659342 mov ebp, eax
    W32(c.esp + 0x44u, c.ebx);  // 00659344 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x0065934D);  // 00659348 call 0x0011D640
    Push(c, 0x813088u);  // 0065934D push 0x813088
    c.ecx = c.esp + 0x14u;  // 00659352 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065935B);  // 00659356 call 0x0011EB50
    Push(c, 0x0u);  // 0065935B push 0x00
    Push(c, 0x0u);  // 0065935D push 0x00
    Push(c, 0x0u);  // 0065935F push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00659361 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00659365 push 0xD786B4C
    Push(c, c.ecx);  // 0065936A push ecx
    W32(c.esp + 0x58u, 0x1u);  // 0065936B mov dword ptr [esp+0x58], 0x01
    CallAt(c, R32(0x9221C4u), 0x00659379);  // 00659373 call [0x009221C4]
    c.edi = c.eax;  // 00659379 mov edi, eax
    c.esp = c.esp + 0x14u;  // 0065937B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0065937E lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.edi);  // 00659382 mov [esp+0x14], edi
    W32(c.esp + 0x44u, c.ebx);  // 00659386 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x0065938F);  // 0065938A call 0x0011D640
    Push(c, 0x83AB98u);  // 0065938F push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 00659394 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065939D);  // 00659398 call 0x0011EB50
    c.edx = c.esp + 0x30u;  // 0065939D lea edx, [esp+0x30]
    Push(c, c.ebp);  // 006593A1 push ebp
    Push(c, c.edx);  // 006593A2 push edx
    W32(c.esp + 0x4Cu, 0x2u);  // 006593A3 mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x922B20u), 0x006593B1);  // 006593AB call [0x00922B20]
    c.ecx = R32(c.eax);  // 006593B1 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 006593B3 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006593B7 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 006593BA mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 006593BE mov eax, [eax+0x08]
    Push(c, 0x0u);  // 006593C1 push 0x00
    c.ecx = c.esp + 0x30u;  // 006593C3 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006593C7 push ecx
    c.edx = c.esp + 0x20u;  // 006593C8 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006593CC push edx
    W32(c.esp + 0x40u, c.eax);  // 006593CD mov [esp+0x40], eax
    CallAt(c, R32(0x9222F0u), 0x006593D7);  // 006593D1 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006593D7 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006593DA lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006593DE mov esi, eax
    W32(c.esp + 0x44u, c.ebx);  // 006593E0 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x006593E9);  // 006593E4 call 0x0011D640
    Push(c, 0x83AB98u);  // 006593E9 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 006593EE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006593F7);  // 006593F2 call 0x0011EB50
    c.eax = c.esp + 0x30u;  // 006593F7 lea eax, [esp+0x30]
    Push(c, c.edi);  // 006593FB push edi
    Push(c, c.eax);  // 006593FC push eax
    W32(c.esp + 0x4Cu, 0x3u);  // 006593FD mov dword ptr [esp+0x4C], 0x03
    CallAt(c, R32(0x922B20u), 0x0065940B);  // 00659405 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0065940B mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0065940D mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00659411 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 00659414 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 00659418 mov eax, [eax+0x08]
    W32(c.esp + 0x34u, c.eax);  // 0065941B mov [esp+0x34], eax
    Push(c, 0x0u);  // 0065941F push 0x00
    c.ecx = c.esp + 0x30u;  // 00659421 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00659425 push ecx
    c.edx = c.esp + 0x20u;  // 00659426 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0065942A push edx
    CallAt(c, R32(0x9222F0u), 0x00659431);  // 0065942B call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00659431 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00659434 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00659438 mov edi, eax
    W32(c.esp + 0x44u, c.ebx);  // 0065943A mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x00659443);  // 0065943E call 0x0011D640
    Push(c, 0x812C40u);  // 00659443 push 0x812C40
    c.ecx = c.esp + 0x14u;  // 00659448 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00659451);  // 0065944C call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00659451 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00659455 push eax
    Push(c, c.esi);  // 00659456 push esi
    W32(c.esp + 0x4Cu, 0x4u);  // 00659457 mov dword ptr [esp+0x4C], 0x04
    CallAt(c, R32(0x922674u), 0x00659465);  // 0065945F call [0x00922674]
    c.esp = c.esp + 0x8u;  // 00659465 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00659468 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebx);  // 0065946C mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x00659475);  // 00659470 call 0x0011D640
    Push(c, 0x812C40u);  // 00659475 push 0x812C40
    c.ecx = c.esp + 0x14u;  // 0065947A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00659483);  // 0065947E call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 00659483 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00659487 push ecx
    Push(c, c.edi);  // 00659488 push edi
    W32(c.esp + 0x4Cu, 0x5u);  // 00659489 mov dword ptr [esp+0x4C], 0x05
    CallAt(c, R32(0x922674u), 0x00659497);  // 00659491 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 00659497 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0065949A lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebx);  // 0065949E mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x006594A7);  // 006594A2 call 0x0011D640
    c.edx = c.esp + 0x30u;  // 006594A7 lea edx, [esp+0x30]
    Push(c, c.ebp);  // 006594AB push ebp
    Push(c, c.edx);  // 006594AC push edx
    CallAt(c, R32(0x922BA0u), 0x006594B3);  // 006594AD call [0x00922BA0]
    c.edx = R32(c.eax);  // 006594B3 mov edx, [eax]
    Push(c, c.ecx);  // 006594B5 push ecx
    c.ecx = c.esp;  // 006594B6 mov ecx, esp
    W32(c.ecx, c.edx);  // 006594B8 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 006594BA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006594BD mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 006594C0 mov [ecx+0x04], edx
    Push(c, c.esi);  // 006594C3 push esi
    W32(c.ecx + 0x8u, c.eax);  // 006594C4 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x006594CD);  // 006594C7 call [0x00922BA4]
    c.ecx = R32(c.esp + 0x24u);  // 006594CD mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 006594D1 push ecx
    c.edx = c.esp + 0x44u;  // 006594D2 lea edx, [esp+0x44]
    Push(c, c.edx);  // 006594D6 push edx
    CallAt(c, R32(0x922BA0u), 0x006594DD);  // 006594D7 call [0x00922BA0]
    c.edx = R32(c.eax);  // 006594DD mov edx, [eax]
    c.esp = c.esp + 0xCu;  // 006594DF add esp, 0x0C
    c.ecx = c.esp;  // 006594E2 mov ecx, esp
    W32(c.ecx, c.edx);  // 006594E4 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 006594E6 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006594E9 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 006594EC mov [ecx+0x04], edx
    Push(c, c.edi);  // 006594EF push edi
    W32(c.ecx + 0x8u, c.eax);  // 006594F0 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x006594F9);  // 006594F3 call [0x00922BA4]
    Push(c, 0x10u);  // 006594F9 push 0x10
    CallAt(c, R32(0x922928u), 0x00659501);  // 006594FB call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00659501 add esp, 0x14
    if (c.eax != 0) {  // 00659506 jz 0x00659521
        W32(c.eax, 0x7F4A1Cu);  // 00659508 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x64CA50u);  // 0065950E mov dword ptr [eax+0x04], 0x64CA50
        W32(c.eax + 0x8u, c.esi);  // 00659515 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x0u);  // 00659518 mov dword ptr [eax+0x0C], 0x00
        goto loc_00659523;  // 0065951F jmp 0x00659523
    }
    c.eax = 0u;  // 00659521 xor eax, eax
loc_00659523:
    Push(c, 0x0u);  // 00659523 push 0x00
    Push(c, c.eax);  // 00659525 push eax
    Push(c, c.esi);  // 00659526 push esi
    Push(c, 0x0u);  // 00659527 push 0x00
    Push(c, 0x0u);  // 00659529 push 0x00
    Push(c, 0x0u);  // 0065952B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00659533);  // 0065952D call [0x0092216C]
    Push(c, 0x10u);  // 00659533 push 0x10
    CallAt(c, R32(0x922928u), 0x0065953B);  // 00659535 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0065953B add esp, 0x1C
    if (c.eax != 0) {  // 00659540 jz 0x0065955B
        W32(c.eax, 0x7F4A1Cu);  // 00659542 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x64CA50u);  // 00659548 mov dword ptr [eax+0x04], 0x64CA50
        W32(c.eax + 0x8u, c.edi);  // 0065954F mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x1u);  // 00659552 mov dword ptr [eax+0x0C], 0x01
        goto loc_0065955D;  // 00659559 jmp 0x0065955D
    }
    c.eax = 0u;  // 0065955B xor eax, eax
loc_0065955D:
    Push(c, 0x0u);  // 0065955D push 0x00
    Push(c, c.eax);  // 0065955F push eax
    Push(c, c.edi);  // 00659560 push edi
    Push(c, 0x0u);  // 00659561 push 0x00
    Push(c, 0x0u);  // 00659563 push 0x00
    Push(c, 0x0u);  // 00659565 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065956D);  // 00659567 call [0x0092216C]
    Push(c, c.ebp);  // 0065956D push ebp
    CallAt(c, R32(0x922540u), 0x00659574);  // 0065956E call [0x00922540]
    c.ecx = R32(c.esp + 0x30u);  // 00659574 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 00659578 push ecx
    CallAt(c, R32(0x922540u), 0x0065957F);  // 00659579 call [0x00922540]
    c.edx = R32(0x921F04u);  // 0065957F mov edx, [0x00921F04]
    c.esp = c.esp + 0x20u;  // 00659585 add esp, 0x20
    Push(c, 0x80F0A0u);  // 00659588 push 0x80F0A0
    c.ecx = c.esp + 0x18u;  // 0065958D lea ecx, [esp+0x18]
    W32(c.edx + 0x8B4u, c.esi);  // 00659591 mov [edx+0x8B4], esi
    CallAt(c, 0x0011EB50, 0x0065959C);  // 00659597 call 0x0011EB50
    Push(c, 0x0u);  // 0065959C push 0x00
    Push(c, 0x0u);  // 0065959E push 0x00
    Push(c, 0x0u);  // 006595A0 push 0x00
    c.eax = c.esp + 0x20u;  // 006595A2 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006595A6 push 0xD786B4C
    Push(c, c.eax);  // 006595AB push eax
    W32(c.esp + 0x58u, 0x6u);  // 006595AC mov dword ptr [esp+0x58], 0x06
    CallAt(c, R32(0x9221C4u), 0x006595BA);  // 006595B4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006595BA add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006595BD lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 006595C1 mov ebp, eax
    W32(c.esp + 0x44u, c.ebx);  // 006595C3 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x006595CC);  // 006595C7 call 0x0011D640
    Push(c, 0x0u);  // 006595CC push 0x00
    Push(c, c.ebp);  // 006595CE push ebp
    CallAt(c, R32(0x922520u), 0x006595D5);  // 006595CF call [0x00922520]
    c.ecx = R32(0x921F04u);  // 006595D5 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 006595DB add esp, 0x08
    W32(c.ecx + 0x95Cu, c.eax);  // 006595DE mov [ecx+0x95C], eax
    c.edx = R32(0x921F04u);  // 006595E4 mov edx, [0x00921F04]
    Push(c, 0x7F6000u);  // 006595EA push 0x7F6000
    Push(c, c.ecx);  // 006595EF push ecx
    c.ecx = R32(c.edx + 0x95Cu);  // 006595F0 mov ecx, [edx+0x95C]
    c.eax = c.esp;  // 006595F6 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006595F8 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006595FC mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00659603);  // 006595FE call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00659603 add esp, 0x08
    Push(c, 0x80F098u);  // 00659606 push 0x80F098
    c.ecx = c.esp + 0x18u;  // 0065960B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00659614);  // 0065960F call 0x0011EB50
    c.ebp = R32(0x921F04u);  // 00659614 mov ebp, [0x00921F04]
    Push(c, c.ecx);  // 0065961A push ecx
    c.edx = c.esp + 0x18u;  // 0065961B lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0065961F mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00659621 mov [esp+0x24], esp
    Push(c, c.edx);  // 00659625 push edx
    W32(c.esp + 0x4Cu, 0x7u);  // 00659626 mov dword ptr [esp+0x4C], 0x07
    c.ebp = c.ebp + 0x95Cu;  // 0065962E add ebp, 0x95C
    CallAt(c, 0x0011D5E0, 0x00659639);  // 00659634 call 0x0011D5E0
    c.eax = R32(c.ebp);  // 00659639 mov eax, [ebp]
    Push(c, c.eax);  // 0065963C push eax
    CallAt(c, R32(0x922C44u), 0x00659643);  // 0065963D call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00659643 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00659646 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebx);  // 0065964A mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x00659653);  // 0065964E call 0x0011D640
    c.eax = R32(0x922EC0u);  // 00659653 mov eax, [0x00922EC0]
    c.ecx = R32(0x921F04u);  // 00659658 mov ecx, [0x00921F04]
    LoadSS(c, 0, R32(0x922EACu));  // 0065965E movss xmm0, dword ptr [0x00922EAC]
    c.ebp = R32(c.ecx + 0x95Cu);  // 00659666 mov ebp, [ecx+0x95C]
    Push(c, 0x1Cu);  // 0065966C push 0x1C
    W32(c.esp + 0x24u, c.eax);  // 0065966E mov [esp+0x24], eax
    W32(c.esp + 0x20u, c.eax);  // 00659672 mov [esp+0x20], eax
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00659676 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.eax);  // 0065967C mov [esp+0x18], eax
    CallAt(c, R32(0x922928u), 0x00659686);  // 00659680 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00659686 add esp, 0x04
    if (c.eax != 0) {  // 0065968B jz 0x006596BB
        c.edx = R32(c.esp + 0x14u);  // 0065968D mov edx, [esp+0x14]
        c.ecx = R32(c.esp + 0x10u);  // 00659691 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F49F8u);  // 00659695 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 0065969B mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.ebp);  // 006596A2 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.edx);  // 006596A5 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x1Cu);  // 006596A8 mov edx, [esp+0x1C]
        W32(c.eax + 0x10u, c.ecx);  // 006596AC mov [eax+0x10], ecx
        c.ecx = R32(c.esp + 0x20u);  // 006596AF mov ecx, [esp+0x20]
        W32(c.eax + 0x14u, c.edx);  // 006596B3 mov [eax+0x14], edx
        W32(c.eax + 0x18u, c.ecx);  // 006596B6 mov [eax+0x18], ecx
        goto loc_006596BD;  // 006596B9 jmp 0x006596BD
    }
    c.eax = 0u;  // 006596BB xor eax, eax
loc_006596BD:
    Push(c, 0x0u);  // 006596BD push 0x00
    Push(c, c.eax);  // 006596BF push eax
    Push(c, c.ebp);  // 006596C0 push ebp
    Push(c, 0x0u);  // 006596C1 push 0x00
    Push(c, 0x0u);  // 006596C3 push 0x00
    Push(c, 0x0u);  // 006596C5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006596CD);  // 006596C7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006596CD add esp, 0x18
    Push(c, 0x81055Cu);  // 006596D0 push 0x81055C
    c.ecx = c.esp + 0x18u;  // 006596D5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006596DE);  // 006596D9 call 0x0011EB50
    Push(c, 0x0u);  // 006596DE push 0x00
    Push(c, 0x0u);  // 006596E0 push 0x00
    Push(c, 0x0u);  // 006596E2 push 0x00
    c.edx = c.esp + 0x20u;  // 006596E4 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006596E8 push 0xD786B4C
    Push(c, c.edx);  // 006596ED push edx
    W32(c.esp + 0x58u, 0x8u);  // 006596EE mov dword ptr [esp+0x58], 0x08
    CallAt(c, R32(0x9221C4u), 0x006596FC);  // 006596F6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006596FC add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006596FF lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 00659703 mov ebp, eax
    W32(c.esp + 0x44u, c.ebx);  // 00659705 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x0065970E);  // 00659709 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0065970E mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x95Cu);  // 00659713 mov eax, [eax+0x95C]
    Push(c, c.ebp);  // 00659719 push ebp
    Push(c, c.eax);  // 0065971A push eax
    CallAt(c, R32(0x9224FCu), 0x00659721);  // 0065971B call [0x009224FC]
    c.ecx = R32(0x921F04u);  // 00659721 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x95Cu);  // 00659727 mov eax, [ecx+0x95C]
    Push(c, 0x1u);  // 0065972D push 0x01
    Push(c, 0x1u);  // 0065972F push 0x01
    Push(c, 0x1u);  // 00659731 push 0x01
    Push(c, c.eax);  // 00659733 push eax
    CallAt(c, R32(0x9223A0u), 0x0065973A);  // 00659734 call [0x009223A0]
    c.edx = R32(0x921F04u);  // 0065973A mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 00659740 mov eax, [edx+0x95C]
    Push(c, 0xC1165808u);  // 00659746 push 0xC1165808
    Push(c, 0xC1165808u);  // 0065974B push 0xC1165808
    Push(c, 0xC1165808u);  // 00659750 push 0xC1165808
    Push(c, c.eax);  // 00659755 push eax
    CallAt(c, R32(0x922710u), 0x0065975C);  // 00659756 call [0x00922710]
    c.esp = c.esp + 0x28u;  // 0065975C add esp, 0x28
    Push(c, 0x811D9Cu);  // 0065975F push 0x811D9C
    c.ecx = c.esp + 0x18u;  // 00659764 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0065976D);  // 00659768 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 0065976D lea eax, [esp+0x14]
    Push(c, c.eax);  // 00659771 push eax
    W32(c.esp + 0x48u, 0x9u);  // 00659772 mov dword ptr [esp+0x48], 0x09
    CallAt(c, R32(0x922494u), 0x00659780);  // 0065977A call [0x00922494]
    Push(c, c.eax);  // 00659780 push eax
    CallAt(c, 0x0011E780, 0x00659786);  // 00659781 call 0x0011E780
    c.esp = c.esp + 0x8u;  // 00659786 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00659789 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebx);  // 0065978D mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x00659796);  // 00659791 call 0x0011D640
    Push(c, 0x811D8Cu);  // 00659796 push 0x811D8C
    c.ecx = c.esp + 0x1Cu;  // 0065979B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006597A4);  // 0065979F call 0x0011EB50
    Push(c, 0x83AA58u);  // 006597A4 push 0x83AA58
    Push(c, c.ecx);  // 006597A9 push ecx
    W32(c.esp + 0x28u, c.esp);  // 006597AA mov [esp+0x28], esp
    c.ebp = c.esp;  // 006597AE mov ebp, esp
    Push(c, 0x0u);  // 006597B0 push 0x00
    Push(c, 0x0u);  // 006597B2 push 0x00
    Push(c, 0x0u);  // 006597B4 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 006597B6 lea ecx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 006597BA push 0xD786B4C
    Push(c, c.ecx);  // 006597BF push ecx
    W32(c.esp + 0x60u, 0xAu);  // 006597C0 mov dword ptr [esp+0x60], 0x0A
    CallAt(c, R32(0x9221C4u), 0x006597CE);  // 006597C8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006597CE add esp, 0x14
    W32(c.ebp, c.eax);  // 006597D1 mov [ebp], eax
    CallAt(c, 0x0011E750, 0x006597D9);  // 006597D4 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006597D9 add esp, 0x08
    W32(c.esp + 0x44u, c.ebx);  // 006597DC mov [esp+0x44], ebx
    c.ecx = c.esp + 0x18u;  // 006597E0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x006597E9);  // 006597E4 call 0x0011D640
    Push(c, c.esi);  // 006597E9 push esi
    CallAt(c, R32(0x922540u), 0x006597F0);  // 006597EA call [0x00922540]
    Push(c, c.edi);  // 006597F0 push edi
    CallAt(c, R32(0x922540u), 0x006597F7);  // 006597F1 call [0x00922540]
    c.edx = R32(0x921F04u);  // 006597F7 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x958u);  // 006597FD mov eax, [edx+0x958]
    Push(c, c.eax);  // 00659803 push eax
    CallAt(c, R32(0x922540u), 0x0065980A);  // 00659804 call [0x00922540]
    c.ecx = R32(c.esp + 0x48u);  // 0065980A mov ecx, [esp+0x48]
    c.esp = c.esp + 0xCu;  // 0065980E add esp, 0x0C
    c.edi = Pop(c);  // 00659811 pop edi
    c.esi = Pop(c);  // 00659812 pop esi
    c.ebp = Pop(c);  // 00659813 pop ebp
    W32(c.fs_base, c.ecx);  // 00659814 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0065981B pop ebx
    c.esp = c.esp + 0x38u;  // 0065981C add esp, 0x38
    return Ret(c);  // 0065981F ret
}

// BroLvl_pianlupo_HandleSkipto (0065C800): calls Scr_Wait, ScrCall_GScr_GetCvar ("skipto"), the script interface's ScrIface_Alloc ("event2"), ScrCall_GScr_GetCvar ("skipto"), the script interface's ScrIface_Alloc ("event3"), the script interface's Scr_CreateThread, ScrCall_GScr_GetCvar ("skipto"), ScrCall_GScr_GetCvar ("event4", "skipto"), ScrCall_GScr_GetCvar ("event5", "skipto"), ScrCall_GScr_GetCvar ("event5_ruins", "skipto"), ScrCall_GScr_GetCvar ("event5_river", "skipto"), ScrCall_GScr_GetCvar ("event5_end", "skipto"), ScrCall_GScr_GetCvar ("event6_igc", "skipto"), ScrCall_GScr_GetCvar ("event6", "skipto"), ScrCall_GScr_GetCvar ("event6_battle", "skipto"), ScrCall_GScr_GetCvar ("event6_end", "skipto"), ScrCall_GScr_GetCvar ("event8", "skipto"), ScrCall_GScr_GetCvar ("event8_battle", "skipto"), Scr_StartThreadFunctor1 ("event8_end"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Unlink; sets to 1 the bytes +0x9B0, +0x9B0, +0x9B0, +0x9B0, +0x9B0, +0x9B0, +0x9B0, +0x9B0, +0x9B0, +0x9B0, +0x9B0, +0x9B0, +0x9B0, +0x9B0 of an object it holds (the level object for a notify); threads of BroLvl_piano_lupo_Event3Start, BroLvl_piano_lupo_SkipToMusicZfar, BroLvl_piano_lupo_SkipToEvent5, BroLvl_piano_lupo_SkipToZone11, BroLvl_piano_lupo_SkipToEvent5End, BroLvl_piano_lupo_SkipToEvent6, BroLvl_piano_lupo_Event6MoveIntoCaves, BroLvl_piano_lupo_SkipToEvent6Battle, BroLvl_piano_lupo_SkipToEvent6PostBattle, BroLvl_piano_lupo_SkipToEvent8, BroLvl_piano_lupo_SkipToEvent8Battle, BroLvl_piano_lupo_Event8BunkerMgPods, BroScr_LetterboxFadeOn; in an SEH frame, its script strings released
void BroLvl_pianlupo_HandleSkipto(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0065C800 push 0xFFFFFFFF
    Push(c, 0x3585D4u);  // 0065C802 push 0x3585D4
    c.eax = R32(c.fs_base);  // 0065C807 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0065C80D push eax
    W32(c.fs_base, c.esp);  // 0065C80E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0065C815 push ecx
    Push(c, c.ebx);  // 0065C816 push ebx
    Push(c, c.esi);  // 0065C817 push esi
    Push(c, 0x3F000000u);  // 0065C818 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0065C822);  // 0065C81D call 0x0011E4F0
    c.eax = c.esp + 0xCu;  // 0065C822 lea eax, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 0065C826 push 0x7F4CCC
    Push(c, c.eax);  // 0065C82B push eax
    CallAt(c, 0x0011A6B0, 0x0065C831);  // 0065C82C call 0x0011A6B0
    Push(c, 0x7F8A20u);  // 0065C831 push 0x7F8A20
    Push(c, c.eax);  // 0065C836 push eax
    W32(c.esp + 0x28u, 0x0u);  // 0065C837 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D7C0, 0x0065C844);  // 0065C83F call 0x0011D7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 0065C844 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0065C847 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0065C84A lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0065C84E mov bl, al
    W32(c.esp + 0x14u, c.esi);  // 0065C850 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0065C859);  // 0065C854 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0065C85B jz 0x0065C898
        c.ecx = R32(0x921F04u);  // 0065C85D mov ecx, [0x00921F04]
        W8(c.ecx + 0x9B0u, uint8_t(0x1u));  // 0065C863 mov byte ptr [ecx+0x9B0], 0x01
        c.edx = R32(0x921F04u);  // 0065C86A mov edx, [0x00921F04]
        c.esi = R32(c.edx + 0x4u);  // 0065C870 mov esi, [edx+0x04]
        Push(c, 0xCu);  // 0065C873 push 0x0C
        CallAt(c, R32(0x922928u), 0x0065C87B);  // 0065C875 call [0x00922928]
        c.esp = c.esp + 0x4u;  // 0065C87B add esp, 0x04
        if (c.eax == 0) goto loc_0065C907;  // 0065C880 jz 0x0065C907
        W32(c.eax, 0x7F5BA0u);  // 0065C886 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x65BBE0u);  // 0065C88C mov dword ptr [eax+0x04], 0x65BBE0
        W32(c.eax + 0x8u, c.esi);  // 0065C893 mov [eax+0x08], esi
        goto loc_0065C909;  // 0065C896 jmp 0x0065C909
    }
    c.eax = c.esp + 0x8u;  // 0065C898 lea eax, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 0065C89C push 0x7F4CCC
    Push(c, c.eax);  // 0065C8A1 push eax
    CallAt(c, 0x0011A6B0, 0x0065C8A7);  // 0065C8A2 call 0x0011A6B0
    Push(c, 0x7FCF48u);  // 0065C8A7 push 0x7FCF48
    Push(c, c.eax);  // 0065C8AC push eax
    W32(c.esp + 0x24u, 0x1u);  // 0065C8AD mov dword ptr [esp+0x24], 0x01
    CallAt(c, 0x0011D7C0, 0x0065C8BA);  // 0065C8B5 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0065C8BA add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0065C8BD lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0065C8C1 mov bl, al
    W32(c.esp + 0x14u, c.esi);  // 0065C8C3 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0065C8CC);  // 0065C8C7 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0065C91E;  // 0065C8CE jz 0x0065C91E
    c.ecx = R32(0x921F04u);  // 0065C8D0 mov ecx, [0x00921F04]
    W8(c.ecx + 0x9B0u, uint8_t(0x1u));  // 0065C8D6 mov byte ptr [ecx+0x9B0], 0x01
    c.edx = R32(0x921F04u);  // 0065C8DD mov edx, [0x00921F04]
    c.esi = R32(c.edx + 0x4u);  // 0065C8E3 mov esi, [edx+0x04]
    Push(c, 0xCu);  // 0065C8E6 push 0x0C
    CallAt(c, R32(0x922928u), 0x0065C8EE);  // 0065C8E8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065C8EE add esp, 0x04
    if (c.eax == 0) goto loc_0065C907;  // 0065C8F3 jz 0x0065C907
    W32(c.eax, 0x7F5BA0u);  // 0065C8F5 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x63F7D0u);  // 0065C8FB mov dword ptr [eax+0x04], 0x63F7D0
    W32(c.eax + 0x8u, c.esi);  // 0065C902 mov [eax+0x08], esi
    goto loc_0065C909;  // 0065C905 jmp 0x0065C909
loc_0065C907:
    c.eax = 0u;  // 0065C907 xor eax, eax
loc_0065C909:
    Push(c, 0x0u);  // 0065C909 push 0x00
    Push(c, c.eax);  // 0065C90B push eax
    Push(c, c.esi);  // 0065C90C push esi
    Push(c, 0x0u);  // 0065C90D push 0x00
    Push(c, 0x0u);  // 0065C90F push 0x00
    Push(c, 0x0u);  // 0065C911 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065C919);  // 0065C913 call [0x0092216C]
    goto loc_0065CD72;  // 0065C919 jmp 0x0065CD72
loc_0065C91E:
    c.eax = c.esp + 0x8u;  // 0065C91E lea eax, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 0065C922 push 0x7F4CCC
    Push(c, c.eax);  // 0065C927 push eax
    CallAt(c, 0x0011A6B0, 0x0065C92D);  // 0065C928 call 0x0011A6B0
    Push(c, 0x802230u);  // 0065C92D push 0x802230
    Push(c, c.eax);  // 0065C932 push eax
    W32(c.esp + 0x24u, 0x2u);  // 0065C933 mov dword ptr [esp+0x24], 0x02
    CallAt(c, 0x0011D7C0, 0x0065C940);  // 0065C93B call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0065C940 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0065C943 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0065C947 mov bl, al
    W32(c.esp + 0x14u, c.esi);  // 0065C949 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0065C952);  // 0065C94D call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0065C954 jz 0x0065C97F
        c.ecx = R32(0x921F04u);  // 0065C956 mov ecx, [0x00921F04]
        W8(c.ecx + 0x9B0u, uint8_t(0x1u));  // 0065C95C mov byte ptr [ecx+0x9B0], 0x01
        c.edx = R32(0x921F04u);  // 0065C963 mov edx, [0x00921F04]
        Push(c, c.ecx);  // 0065C969 push ecx
        c.ecx = R32(c.edx + 0x4u);  // 0065C96A mov ecx, [edx+0x04]
        c.eax = c.esp;  // 0065C96D mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 0065C96F mov [esp+0x0C], esp
        W32(c.eax, c.ecx);  // 0065C973 mov [eax], ecx
        Push(c, 0x645B80u);  // 0065C975 push 0x645B80
        goto loc_0065CD65;  // 0065C97A jmp 0x0065CD65
    }
    c.edx = c.esp + 0x8u;  // 0065C97F lea edx, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 0065C983 push 0x7F4CCC
    Push(c, c.edx);  // 0065C988 push edx
    CallAt(c, 0x0011A6B0, 0x0065C98E);  // 0065C989 call 0x0011A6B0
    Push(c, 0x802210u);  // 0065C98E push 0x802210
    Push(c, c.eax);  // 0065C993 push eax
    W32(c.esp + 0x24u, 0x3u);  // 0065C994 mov dword ptr [esp+0x24], 0x03
    CallAt(c, 0x0011D7C0, 0x0065C9A1);  // 0065C99C call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0065C9A1 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0065C9A4 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0065C9A8 mov bl, al
    W32(c.esp + 0x14u, c.esi);  // 0065C9AA mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0065C9B3);  // 0065C9AE call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0065C9B5 jz 0x0065C9D4
        c.eax = R32(0x921F04u);  // 0065C9B7 mov eax, [0x00921F04]
        Push(c, c.ecx);  // 0065C9BC push ecx
        W8(c.eax + 0x9B0u, uint8_t(0x1u));  // 0065C9BD mov byte ptr [eax+0x9B0], 0x01
        W32(c.esp + 0xCu, c.esp);  // 0065C9C4 mov [esp+0x0C], esp
        c.eax = c.esp;  // 0065C9C8 mov eax, esp
        Push(c, 0x646350u);  // 0065C9CA push 0x646350
        goto loc_0065CD5A;  // 0065C9CF jmp 0x0065CD5A
    }
    c.eax = c.esp + 0x8u;  // 0065C9D4 lea eax, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 0065C9D8 push 0x7F4CCC
    Push(c, c.eax);  // 0065C9DD push eax
    CallAt(c, 0x0011A6B0, 0x0065C9E3);  // 0065C9DE call 0x0011A6B0
    Push(c, 0x81333Cu);  // 0065C9E3 push 0x81333C
    Push(c, c.eax);  // 0065C9E8 push eax
    W32(c.esp + 0x24u, 0x4u);  // 0065C9E9 mov dword ptr [esp+0x24], 0x04
    CallAt(c, 0x0011D7C0, 0x0065C9F6);  // 0065C9F1 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0065C9F6 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0065C9F9 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0065C9FD mov bl, al
    W32(c.esp + 0x14u, c.esi);  // 0065C9FF mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0065CA08);  // 0065CA03 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0065CA0A jz 0x0065CA35
        c.ecx = R32(0x921F04u);  // 0065CA0C mov ecx, [0x00921F04]
        W8(c.ecx + 0x9B0u, uint8_t(0x1u));  // 0065CA12 mov byte ptr [ecx+0x9B0], 0x01
        c.edx = R32(0x921F04u);  // 0065CA19 mov edx, [0x00921F04]
        Push(c, c.ecx);  // 0065CA1F push ecx
        c.ecx = R32(c.edx + 0x4u);  // 0065CA20 mov ecx, [edx+0x04]
        c.eax = c.esp;  // 0065CA23 mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 0065CA25 mov [esp+0x0C], esp
        W32(c.eax, c.ecx);  // 0065CA29 mov [eax], ecx
        Push(c, 0x646B10u);  // 0065CA2B push 0x646B10
        goto loc_0065CD65;  // 0065CA30 jmp 0x0065CD65
    }
    c.edx = c.esp + 0x8u;  // 0065CA35 lea edx, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 0065CA39 push 0x7F4CCC
    Push(c, c.edx);  // 0065CA3E push edx
    CallAt(c, 0x0011A6B0, 0x0065CA44);  // 0065CA3F call 0x0011A6B0
    Push(c, 0x81332Cu);  // 0065CA44 push 0x81332C
    Push(c, c.eax);  // 0065CA49 push eax
    W32(c.esp + 0x24u, 0x5u);  // 0065CA4A mov dword ptr [esp+0x24], 0x05
    CallAt(c, 0x0011D7C0, 0x0065CA57);  // 0065CA52 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0065CA57 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0065CA5A lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0065CA5E mov bl, al
    W32(c.esp + 0x14u, c.esi);  // 0065CA60 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0065CA69);  // 0065CA64 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0065CA6B jz 0x0065CA8A
        c.eax = R32(0x921F04u);  // 0065CA6D mov eax, [0x00921F04]
        Push(c, c.ecx);  // 0065CA72 push ecx
        W8(c.eax + 0x9B0u, uint8_t(0x1u));  // 0065CA73 mov byte ptr [eax+0x9B0], 0x01
        W32(c.esp + 0xCu, c.esp);  // 0065CA7A mov [esp+0x0C], esp
        c.eax = c.esp;  // 0065CA7E mov eax, esp
        Push(c, 0x612960u);  // 0065CA80 push 0x612960
        goto loc_0065CD5A;  // 0065CA85 jmp 0x0065CD5A
    }
    c.eax = c.esp + 0x8u;  // 0065CA8A lea eax, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 0065CA8E push 0x7F4CCC
    Push(c, c.eax);  // 0065CA93 push eax
    CallAt(c, 0x0011A6B0, 0x0065CA99);  // 0065CA94 call 0x0011A6B0
    Push(c, 0x813320u);  // 0065CA99 push 0x813320
    Push(c, c.eax);  // 0065CA9E push eax
    W32(c.esp + 0x24u, 0x6u);  // 0065CA9F mov dword ptr [esp+0x24], 0x06
    CallAt(c, 0x0011D7C0, 0x0065CAAC);  // 0065CAA7 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0065CAAC add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0065CAAF lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0065CAB3 mov bl, al
    W32(c.esp + 0x14u, c.esi);  // 0065CAB5 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0065CABE);  // 0065CAB9 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0065CAC0 jz 0x0065CAEB
        c.ecx = R32(0x921F04u);  // 0065CAC2 mov ecx, [0x00921F04]
        W8(c.ecx + 0x9B0u, uint8_t(0x1u));  // 0065CAC8 mov byte ptr [ecx+0x9B0], 0x01
        c.edx = R32(0x921F04u);  // 0065CACF mov edx, [0x00921F04]
        Push(c, c.ecx);  // 0065CAD5 push ecx
        c.ecx = R32(c.edx + 0x4u);  // 0065CAD6 mov ecx, [edx+0x04]
        c.eax = c.esp;  // 0065CAD9 mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 0065CADB mov [esp+0x0C], esp
        W32(c.eax, c.ecx);  // 0065CADF mov [eax], ecx
        Push(c, 0x647280u);  // 0065CAE1 push 0x647280
        goto loc_0065CD65;  // 0065CAE6 jmp 0x0065CD65
    }
    c.edx = c.esp + 0x8u;  // 0065CAEB lea edx, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 0065CAEF push 0x7F4CCC
    Push(c, c.edx);  // 0065CAF4 push edx
    CallAt(c, 0x0011A6B0, 0x0065CAFA);  // 0065CAF5 call 0x0011A6B0
    Push(c, 0x813314u);  // 0065CAFA push 0x813314
    Push(c, c.eax);  // 0065CAFF push eax
    W32(c.esp + 0x24u, 0x7u);  // 0065CB00 mov dword ptr [esp+0x24], 0x07
    CallAt(c, 0x0011D7C0, 0x0065CB0D);  // 0065CB08 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0065CB0D add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0065CB10 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0065CB14 mov bl, al
    W32(c.esp + 0x14u, c.esi);  // 0065CB16 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0065CB1F);  // 0065CB1A call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0065CB21 jz 0x0065CB40
        c.eax = R32(0x921F04u);  // 0065CB23 mov eax, [0x00921F04]
        Push(c, c.ecx);  // 0065CB28 push ecx
        W8(c.eax + 0x9B0u, uint8_t(0x1u));  // 0065CB29 mov byte ptr [eax+0x9B0], 0x01
        W32(c.esp + 0xCu, c.esp);  // 0065CB30 mov [esp+0x0C], esp
        c.eax = c.esp;  // 0065CB34 mov eax, esp
        Push(c, 0x653D50u);  // 0065CB36 push 0x653D50
        goto loc_0065CD5A;  // 0065CB3B jmp 0x0065CD5A
    }
    c.eax = c.esp + 0x8u;  // 0065CB40 lea eax, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 0065CB44 push 0x7F4CCC
    Push(c, c.eax);  // 0065CB49 push eax
    CallAt(c, 0x0011A6B0, 0x0065CB4F);  // 0065CB4A call 0x0011A6B0
    Push(c, 0x7FCF40u);  // 0065CB4F push 0x7FCF40
    Push(c, c.eax);  // 0065CB54 push eax
    W32(c.esp + 0x24u, 0x8u);  // 0065CB55 mov dword ptr [esp+0x24], 0x08
    CallAt(c, 0x0011D7C0, 0x0065CB62);  // 0065CB5D call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0065CB62 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0065CB65 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0065CB69 mov bl, al
    W32(c.esp + 0x14u, c.esi);  // 0065CB6B mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0065CB74);  // 0065CB6F call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0065CB76 jz 0x0065CBA1
        c.ecx = R32(0x921F04u);  // 0065CB78 mov ecx, [0x00921F04]
        W8(c.ecx + 0x9B0u, uint8_t(0x1u));  // 0065CB7E mov byte ptr [ecx+0x9B0], 0x01
        c.edx = R32(0x921F04u);  // 0065CB85 mov edx, [0x00921F04]
        Push(c, c.ecx);  // 0065CB8B push ecx
        c.ecx = R32(c.edx + 0x4u);  // 0065CB8C mov ecx, [edx+0x04]
        c.eax = c.esp;  // 0065CB8F mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 0065CB91 mov [esp+0x0C], esp
        W32(c.eax, c.ecx);  // 0065CB95 mov [eax], ecx
        Push(c, 0x6547C0u);  // 0065CB97 push 0x6547C0
        goto loc_0065CD65;  // 0065CB9C jmp 0x0065CD65
    }
    c.edx = c.esp + 0x8u;  // 0065CBA1 lea edx, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 0065CBA5 push 0x7F4CCC
    Push(c, c.edx);  // 0065CBAA push edx
    CallAt(c, 0x0011A6B0, 0x0065CBB0);  // 0065CBAB call 0x0011A6B0
    Push(c, 0x813304u);  // 0065CBB0 push 0x813304
    Push(c, c.eax);  // 0065CBB5 push eax
    W32(c.esp + 0x24u, 0x9u);  // 0065CBB6 mov dword ptr [esp+0x24], 0x09
    CallAt(c, 0x0011D7C0, 0x0065CBC3);  // 0065CBBE call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0065CBC3 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0065CBC6 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0065CBCA mov bl, al
    W32(c.esp + 0x14u, c.esi);  // 0065CBCC mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0065CBD5);  // 0065CBD0 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0065CBD7 jz 0x0065CBF6
        c.eax = R32(0x921F04u);  // 0065CBD9 mov eax, [0x00921F04]
        Push(c, c.ecx);  // 0065CBDE push ecx
        W8(c.eax + 0x9B0u, uint8_t(0x1u));  // 0065CBDF mov byte ptr [eax+0x9B0], 0x01
        W32(c.esp + 0xCu, c.esp);  // 0065CBE6 mov [esp+0x0C], esp
        c.eax = c.esp;  // 0065CBEA mov eax, esp
        Push(c, 0x641AF0u);  // 0065CBEC push 0x641AF0
        goto loc_0065CD5A;  // 0065CBF1 jmp 0x0065CD5A
    }
    c.eax = c.esp + 0x8u;  // 0065CBF6 lea eax, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 0065CBFA push 0x7F4CCC
    Push(c, c.eax);  // 0065CBFF push eax
    CallAt(c, 0x0011A6B0, 0x0065CC05);  // 0065CC00 call 0x0011A6B0
    Push(c, 0x8132F8u);  // 0065CC05 push 0x8132F8
    Push(c, c.eax);  // 0065CC0A push eax
    W32(c.esp + 0x24u, 0xAu);  // 0065CC0B mov dword ptr [esp+0x24], 0x0A
    CallAt(c, 0x0011D7C0, 0x0065CC18);  // 0065CC13 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0065CC18 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0065CC1B lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0065CC1F mov bl, al
    W32(c.esp + 0x14u, c.esi);  // 0065CC21 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0065CC2A);  // 0065CC25 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0065CC2C jz 0x0065CC57
        c.ecx = R32(0x921F04u);  // 0065CC2E mov ecx, [0x00921F04]
        W8(c.ecx + 0x9B0u, uint8_t(0x1u));  // 0065CC34 mov byte ptr [ecx+0x9B0], 0x01
        c.edx = R32(0x921F04u);  // 0065CC3B mov edx, [0x00921F04]
        Push(c, c.ecx);  // 0065CC41 push ecx
        c.ecx = R32(c.edx + 0x4u);  // 0065CC42 mov ecx, [edx+0x04]
        c.eax = c.esp;  // 0065CC45 mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 0065CC47 mov [esp+0x0C], esp
        W32(c.eax, c.ecx);  // 0065CC4B mov [eax], ecx
        Push(c, 0x63FCE0u);  // 0065CC4D push 0x63FCE0
        goto loc_0065CD65;  // 0065CC52 jmp 0x0065CD65
    }
    c.edx = c.esp + 0x8u;  // 0065CC57 lea edx, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 0065CC5B push 0x7F4CCC
    Push(c, c.edx);  // 0065CC60 push edx
    CallAt(c, 0x0011A6B0, 0x0065CC66);  // 0065CC61 call 0x0011A6B0
    Push(c, 0x7FCF38u);  // 0065CC66 push 0x7FCF38
    Push(c, c.eax);  // 0065CC6B push eax
    W32(c.esp + 0x24u, 0xBu);  // 0065CC6C mov dword ptr [esp+0x24], 0x0B
    CallAt(c, 0x0011D7C0, 0x0065CC79);  // 0065CC74 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0065CC79 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0065CC7C lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0065CC80 mov bl, al
    W32(c.esp + 0x14u, c.esi);  // 0065CC82 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0065CC8B);  // 0065CC86 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0065CC8D jz 0x0065CCAC
        c.eax = R32(0x921F04u);  // 0065CC8F mov eax, [0x00921F04]
        Push(c, c.ecx);  // 0065CC94 push ecx
        W8(c.eax + 0x9B0u, uint8_t(0x1u));  // 0065CC95 mov byte ptr [eax+0x9B0], 0x01
        W32(c.esp + 0xCu, c.esp);  // 0065CC9C mov [esp+0x0C], esp
        c.eax = c.esp;  // 0065CCA0 mov eax, esp
        Push(c, 0x61A7F0u);  // 0065CCA2 push 0x61A7F0
        goto loc_0065CD5A;  // 0065CCA7 jmp 0x0065CD5A
    }
    c.eax = c.esp + 0x8u;  // 0065CCAC lea eax, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 0065CCB0 push 0x7F4CCC
    Push(c, c.eax);  // 0065CCB5 push eax
    CallAt(c, 0x0011A6B0, 0x0065CCBB);  // 0065CCB6 call 0x0011A6B0
    Push(c, 0x8132E8u);  // 0065CCBB push 0x8132E8
    Push(c, c.eax);  // 0065CCC0 push eax
    W32(c.esp + 0x24u, 0xCu);  // 0065CCC1 mov dword ptr [esp+0x24], 0x0C
    CallAt(c, 0x0011D7C0, 0x0065CCCE);  // 0065CCC9 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0065CCCE add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0065CCD1 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0065CCD5 mov bl, al
    W32(c.esp + 0x14u, c.esi);  // 0065CCD7 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0065CCE0);  // 0065CCDB call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0065CCE2 jz 0x0065CD0A
        c.ecx = R32(0x921F04u);  // 0065CCE4 mov ecx, [0x00921F04]
        W8(c.ecx + 0x9B0u, uint8_t(0x1u));  // 0065CCEA mov byte ptr [ecx+0x9B0], 0x01
        c.edx = R32(0x921F04u);  // 0065CCF1 mov edx, [0x00921F04]
        Push(c, c.ecx);  // 0065CCF7 push ecx
        c.ecx = R32(c.edx + 0x4u);  // 0065CCF8 mov ecx, [edx+0x04]
        c.eax = c.esp;  // 0065CCFB mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 0065CCFD mov [esp+0x0C], esp
        W32(c.eax, c.ecx);  // 0065CD01 mov [eax], ecx
        Push(c, 0x6553A0u);  // 0065CD03 push 0x6553A0
        goto loc_0065CD65;  // 0065CD08 jmp 0x0065CD65
    }
    c.edx = c.esp + 0x8u;  // 0065CD0A lea edx, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 0065CD0E push 0x7F4CCC
    Push(c, c.edx);  // 0065CD13 push edx
    CallAt(c, 0x0011A6B0, 0x0065CD19);  // 0065CD14 call 0x0011A6B0
    Push(c, 0x8132DCu);  // 0065CD19 push 0x8132DC
    Push(c, c.eax);  // 0065CD1E push eax
    W32(c.esp + 0x24u, 0xDu);  // 0065CD1F mov dword ptr [esp+0x24], 0x0D
    CallAt(c, 0x0011D7C0, 0x0065CD2C);  // 0065CD27 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0065CD2C add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0065CD2F lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0065CD33 mov bl, al
    W32(c.esp + 0x14u, c.esi);  // 0065CD35 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0065CD3E);  // 0065CD39 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0065CD75;  // 0065CD40 jz 0x0065CD75
    c.eax = R32(0x921F04u);  // 0065CD42 mov eax, [0x00921F04]
    Push(c, c.ecx);  // 0065CD47 push ecx
    W8(c.eax + 0x9B0u, uint8_t(0x1u));  // 0065CD48 mov byte ptr [eax+0x9B0], 0x01
    W32(c.esp + 0xCu, c.esp);  // 0065CD4F mov [esp+0x0C], esp
    c.eax = c.esp;  // 0065CD53 mov eax, esp
    Push(c, 0x6564D0u);  // 0065CD55 push 0x6564D0
loc_0065CD5A:
    c.ecx = R32(0x921F04u);  // 0065CD5A mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x4u);  // 0065CD60 mov edx, [ecx+0x04]
    W32(c.eax, c.edx);  // 0065CD63 mov [eax], edx
loc_0065CD65:
    Push(c, 0x0u);  // 0065CD65 push 0x00
    Push(c, 0x0u);  // 0065CD67 push 0x00
    Push(c, 0x0u);  // 0065CD69 push 0x00
    Push(c, 0x0u);  // 0065CD6B push 0x00
    CallAt(c, 0x0011A910, 0x0065CD72);  // 0065CD6D call 0x0011A910
loc_0065CD72:
    c.esp = c.esp + 0x18u;  // 0065CD72 add esp, 0x18
loc_0065CD75:
    c.eax = R32(0x921F04u);  // 0065CD75 mov eax, [0x00921F04]
    if (uint32_t(R8(c.eax + 0x9B0u)) != 0x1u) {  // 0065CD81 jz 0x0065CD8C
        if (uint32_t(R8(c.eax + 0x848u)) != 0x1u) goto loc_0065CDF1;  // 0065CD8A jnz 0x0065CDF1
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 0065CD8C movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax + 0x4u);  // 0065CD94 mov esi, [eax+0x04]
    Push(c, 0x14u);  // 0065CD97 push 0x14
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0065CD99 movss [esp+0x0C], xmm0
    CallAt(c, R32(0x922928u), 0x0065CDA5);  // 0065CD9F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065CDA5 add esp, 0x04
    if (c.eax != 0) {  // 0065CDAA jz 0x0065CDC9
        c.ecx = R32(c.esp + 0x8u);  // 0065CDAC mov ecx, [esp+0x08]
        W32(c.eax, 0x7F4BE4u);  // 0065CDB0 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 0065CDB6 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 0065CDBD mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0065CDC0 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 0065CDC3 mov byte ptr [eax+0x10], 0x00
        goto loc_0065CDCB;  // 0065CDC7 jmp 0x0065CDCB
    }
    c.eax = 0u;  // 0065CDC9 xor eax, eax
loc_0065CDCB:
    Push(c, 0x0u);  // 0065CDCB push 0x00
    Push(c, c.eax);  // 0065CDCD push eax
    Push(c, c.esi);  // 0065CDCE push esi
    Push(c, 0x0u);  // 0065CDCF push 0x00
    Push(c, 0x0u);  // 0065CDD1 push 0x00
    Push(c, 0x0u);  // 0065CDD3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065CDDB);  // 0065CDD5 call [0x0092216C]
    c.edx = R32(0x921F04u);  // 0065CDDB mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x7F8u);  // 0065CDE1 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 0065CDE7 push eax
    CallAt(c, R32(0x92250Cu), 0x0065CDEE);  // 0065CDE8 call [0x0092250C]
    c.esp = c.esp + 0x1Cu;  // 0065CDEE add esp, 0x1C
loc_0065CDF1:
    c.ecx = R32(c.esp + 0xCu);  // 0065CDF1 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 0065CDF5 pop esi
    W32(c.fs_base, c.ecx);  // 0065CDF6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0065CDFD pop ebx
    c.esp = c.esp + 0x10u;  // 0065CDFE add esp, 0x10
    return Ret(c);  // 0065CE01 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00619710) { decomp::Bro_pianlupo__event6_rockhider(ctx); }
DECOMP_FUNC(00625CE0) { decomp::BroLvl_pianlupo_CheckWeaponSlots(ctx); }
DECOMP_FUNC(0062D360) { decomp::BroLvl_pianlupo_Event6CavePuffs(ctx); }
DECOMP_FUNC(00632560) { decomp::BroLvl_pianlupo_Ev6SceneAnim(ctx); }
DECOMP_FUNC(00633C30) { decomp::BroLvl_pianlupo_ArtilleryEvent(ctx); }
DECOMP_FUNC(00633C8A) { decomp::BroLvl_pianlupo_Wait_QueueNotify_done_firing(ctx); }
DECOMP_FUNC(006363B0) { decomp::Bro_pianlupo__event5_ruins_spawn1(ctx); }
DECOMP_FUNC(0063C500) { decomp::Bro_pianlupo__event5_stuka_bomb_run(ctx); }
DECOMP_FUNC(006414B0) { decomp::BroLvl_pianlupo_Event6BunkerChunks(ctx); }
DECOMP_FUNC(00657C50) { decomp::BroLvl_pianlupo_VehicleMountGuys(ctx); }
DECOMP_FUNC(00658270) { decomp::Bro_pianlupo__event5_river_init(ctx); }
DECOMP_FUNC(006592F0) { decomp::BroLvl_pianlupo_Ev5WoundedAndMangin(ctx); }
DECOMP_FUNC(0065C800) { decomp::BroLvl_pianlupo_HandleSkipto(ctx); }
