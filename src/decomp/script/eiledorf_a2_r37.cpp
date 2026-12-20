// script / EILEDORF mission section, agent 2 round 37: eiledorf level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_eiledorf_EndOn_WaitTill_SQD_KEL_MVT_04_LetsGo (0073E6A0): calls the script interface's Scr_EndOn, Scr_WaitTill, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_KEL_MVT_04_LetsGo"), Scr_WaitTill, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_SMI_MVT_06_MoveIt"), Scr_WaitTill; in an SEH frame, its script strings released
void BroLvl_eiledorf_EndOn_WaitTill_SQD_KEL_MVT_04_LetsGo(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0073E6A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0073E6A6 push 0xFFFFFFFF
    Push(c, 0x3655D4u);  // 0073E6A8 push 0x3655D4
    Push(c, c.eax);  // 0073E6AD push eax
    c.eax = R32(0x922030u);  // 0073E6AE mov eax, [0x00922030]
    W32(c.fs_base, c.esp);  // 0073E6B3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0073E6BA sub esp, 0x08
    if (c.eax != 0) {  // 0073E6BF jz 0x0073E6C6
        c.eax = c.eax + 0x4u;  // 0073E6C1 add eax, 0x04
        goto loc_0073E6C8;  // 0073E6C4 jmp 0x0073E6C8
    }
    c.eax = 0u;  // 0073E6C6 xor eax, eax
loc_0073E6C8:
    c.eax = R32(c.eax);  // 0073E6C8 mov eax, [eax]
    Push(c, 0x42F9BDE5u);  // 0073E6CA push 0x42F9BDE5
    Push(c, c.eax);  // 0073E6CF push eax
    CallAt(c, R32(0x922188u), 0x0073E6D6);  // 0073E6D0 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0073E6D6 add esp, 0x08
    c.eax = 0x32304Cu;  // 0073E6D9 mov eax, 0x32304C
    Push(c, c.eax);  // 0073E6DE push eax
    Push(c, c.ecx);  // 0073E6DF push ecx
    c.ecx = R32(0x922030u);  // 0073E6E0 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x848u);  // 0073E6E6 mov edx, [ecx+0x848]
    c.eax = c.esp;  // 0073E6EC mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0073E6EE mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 0073E6F2 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0073E6F9);  // 0073E6F4 call 0x0011E570
    Push(c, 0x40A00000u);  // 0073E6F9 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0073E703);  // 0073E6FE call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0073E703 add esp, 0x0C
    Push(c, 0x815780u);  // 0073E706 push 0x815780
    c.ecx = c.esp + 0x4u;  // 0073E70B lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0073E714);  // 0073E70F call 0x0011EB50
    c.eax = R32(0x922030u);  // 0073E714 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x848u);  // 0073E719 mov eax, [eax+0x848]
    Push(c, 0x0u);  // 0073E71F push 0x00
    Push(c, 0xF7458E42u);  // 0073E721 push 0xF7458E42
    c.ecx = c.esp + 0x8u;  // 0073E726 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0073E72A push ecx
    Push(c, c.eax);  // 0073E72B push eax
    W32(c.esp + 0x20u, 0x0u);  // 0073E72C mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x0073E73A);  // 0073E734 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0073E73A add esp, 0x10
    c.ecx = c.esp;  // 0073E73D lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0073E740 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0073E74D);  // 0073E748 call 0x0011D640
    c.edx = R32(0x922030u);  // 0073E74D mov edx, [0x00922030]
    c.eax = 0xF7458E42u;  // 0073E753 mov eax, 0xF7458E42
    Push(c, c.eax);  // 0073E758 push eax
    Push(c, c.ecx);  // 0073E759 push ecx
    c.ecx = R32(c.edx + 0x848u);  // 0073E75A mov ecx, [edx+0x848]
    c.eax = c.esp;  // 0073E760 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0073E762 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 0073E766 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0073E76D);  // 0073E768 call 0x0011E570
    Push(c, 0x40A00000u);  // 0073E76D push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0073E777);  // 0073E772 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0073E777 add esp, 0x0C
    Push(c, 0x81E06Cu);  // 0073E77A push 0x81E06C
    c.ecx = c.esp + 0x8u;  // 0073E77F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0073E788);  // 0073E783 call 0x0011EB50
    c.edx = R32(0x922030u);  // 0073E788 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 0073E78E mov eax, [edx+0x908]
    Push(c, 0x0u);  // 0073E794 push 0x00
    Push(c, 0xF7458E42u);  // 0073E796 push 0xF7458E42
    c.ecx = c.esp + 0xCu;  // 0073E79B lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0073E79F push ecx
    Push(c, c.eax);  // 0073E7A0 push eax
    W32(c.esp + 0x20u, 0x1u);  // 0073E7A1 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x92220Cu), 0x0073E7AF);  // 0073E7A9 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0073E7AF add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0073E7B2 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0073E7B6 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0073E7C3);  // 0073E7BE call 0x0011D640
    c.edx = R32(0x922030u);  // 0073E7C3 mov edx, [0x00922030]
    c.eax = 0xF7458E42u;  // 0073E7C9 mov eax, 0xF7458E42
    Push(c, c.eax);  // 0073E7CE push eax
    Push(c, c.ecx);  // 0073E7CF push ecx
    c.ecx = R32(c.edx + 0x908u);  // 0073E7D0 mov ecx, [edx+0x908]
    c.eax = c.esp;  // 0073E7D6 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0073E7D8 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 0073E7DC mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0073E7E3);  // 0073E7DE call 0x0011E570
    c.ecx = R32(c.esp + 0x10u);  // 0073E7E3 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0073E7E7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0073E7EE add esp, 0x1C
    return Ret(c);  // 0073E7F1 ret
}

// BroLvl_eilendorf_WaterExplosionA (00741770): calls the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, ScrWait_NotifyName ("ExplosionA"), the script interface's ScrEnt_SetOrigin, the script interface's GScr_PlaySound ("artillery_water"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_eilendorf_WaterExplosionA(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00741770 push 0xFFFFFFFF
    Push(c, 0x365A5Eu);  // 00741772 push 0x365A5E
    c.eax = R32(c.fs_base);  // 00741777 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074177D push eax
    W32(c.fs_base, c.esp);  // 0074177E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00741785 sub esp, 0x34
    Push(c, c.esi);  // 00741788 push esi
    Push(c, 0x83AB88u);  // 00741789 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 0074178E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00741797);  // 00741792 call 0x0011EB50
    c.eax = R32(0x922030u);  // 00741797 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x908u);  // 0074179C mov ecx, [eax+0x908]
    Push(c, c.ecx);  // 007417A2 push ecx
    c.edx = c.esp + 0x24u;  // 007417A3 lea edx, [esp+0x24]
    Push(c, c.edx);  // 007417A7 push edx
    W32(c.esp + 0x48u, 0x0u);  // 007417A8 mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x922B20u), 0x007417B6);  // 007417B0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 007417B6 mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 007417B8 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x4u);  // 007417BC mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 007417BF mov [esp+0x14], edx
    c.eax = R32(c.eax + 0x8u);  // 007417C3 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 007417C6 push 0x00
    c.ecx = c.esp + 0x14u;  // 007417C8 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007417CC push ecx
    c.edx = c.esp + 0x14u;  // 007417CD lea edx, [esp+0x14]
    Push(c, c.edx);  // 007417D1 push edx
    W32(c.esp + 0x24u, c.eax);  // 007417D2 mov [esp+0x24], eax
    CallAt(c, R32(0x9222F0u), 0x007417DC);  // 007417D6 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 007417DC add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 007417DF lea ecx, [esp+0x04]
    c.esi = c.eax;  // 007417E3 mov esi, eax
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 007417E5 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007417F2);  // 007417ED call 0x0011D640
    Push(c, 0x81E960u);  // 007417F2 push 0x81E960
    Push(c, c.ecx);  // 007417F7 push ecx
    c.ecx = R32(0x922030u);  // 007417F8 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x908u);  // 007417FE mov edx, [ecx+0x908]
    c.eax = c.esp;  // 00741804 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00741806 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0074180A mov [eax], edx
    CallAt(c, 0x0011E750, 0x00741811);  // 0074180C call 0x0011E750
    LoadSS(c, 0, R32(0x81E95Cu));  // 00741811 movss xmm0, dword ptr [0x0081E95C]
    Push(c, c.ecx);  // 00741819 push ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0074181A movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x81E958u));  // 00741820 movss xmm0, dword ptr [0x0081E958]
    c.ecx = R32(c.esp + 0x14u);  // 00741828 mov ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0074182C movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x81E954u));  // 00741832 movss xmm0, dword ptr [0x0081E954]
    c.edx = R32(c.esp + 0x18u);  // 0074183A mov edx, [esp+0x18]
    c.eax = c.esp;  // 0074183E mov eax, esp
    W32(c.eax, c.ecx);  // 00741840 mov [eax], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00741842 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 00741848 mov ecx, [esp+0x1C]
    W32(c.eax + 0x4u, c.edx);  // 0074184C mov [eax+0x04], edx
    Push(c, c.esi);  // 0074184F push esi
    W32(c.eax + 0x8u, c.ecx);  // 00741850 mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x00741859);  // 00741853 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 00741859 add esp, 0x10
    Push(c, 0x7F7ABCu);  // 0074185C push 0x7F7ABC
    c.ecx = c.esp + 0x8u;  // 00741861 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0074186A);  // 00741865 call 0x0011EB50
    Push(c, 0x0u);  // 0074186A push 0x00
    Push(c, 0x0u);  // 0074186C push 0x00
    Push(c, 0x0u);  // 0074186E push 0x00
    c.edx = c.esp + 0x10u;  // 00741870 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00741874 push edx
    Push(c, c.esi);  // 00741875 push esi
    W32(c.esp + 0x54u, 0x1u);  // 00741876 mov dword ptr [esp+0x54], 0x01
    CallAt(c, R32(0x9221DCu), 0x00741884);  // 0074187E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00741884 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00741887 lea ecx, [esp+0x04]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0074188B mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00741898);  // 00741893 call 0x0011D640
    c.eax = c.esp + 0x2Cu;  // 00741898 lea eax, [esp+0x2C]
    Push(c, c.esi);  // 0074189C push esi
    Push(c, c.eax);  // 0074189D push eax
    CallAt(c, R32(0x922B20u), 0x007418A4);  // 0074189E call [0x00922B20]
    c.ecx = R32(c.eax);  // 007418A4 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 007418A6 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 007418AA mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 007418AD mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 007418B1 mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.eax);  // 007418B4 mov [esp+0x24], eax
    Push(c, 0x44800000u);  // 007418B8 push 0x44800000
    c.ecx = c.esp + 0x20u;  // 007418BD lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 007418C1 push ecx
    Push(c, 0x40400000u);  // 007418C2 push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 007418C7 push 0x3F0CCCCD
    CallAt(c, R32(0x922444u), 0x007418D2);  // 007418CC call [0x00922444]
    Push(c, 0x41A00000u);  // 007418D2 push 0x41A00000
    CallAt(c, 0x0011E4F0, 0x007418DC);  // 007418D7 call 0x0011E4F0
    Push(c, c.esi);  // 007418DC push esi
    CallAt(c, R32(0x922540u), 0x007418E3);  // 007418DD call [0x00922540]
    c.ecx = R32(c.esp + 0x58u);  // 007418E3 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x20u;  // 007418E7 add esp, 0x20
    W32(c.fs_base, c.ecx);  // 007418EA mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007418F1 pop esi
    c.esp = c.esp + 0x40u;  // 007418F2 add esp, 0x40
    return Ret(c);  // 007418F5 ret
}

// BroLvl_eilendorf_WaterExplosionA_EILEDORF_741900 (00741900): calls the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, ScrWait_NotifyName ("ExplosionB"), the script interface's ScrEnt_SetOrigin, the script interface's GScr_PlaySound ("artillery_water"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, the script interface's GScr_Delete; in an SEH frame, its script strings released (the same code as BroLvl_eilendorf_WaterExplosionA, 0x00741770, of EILEDORF)
void BroLvl_eilendorf_WaterExplosionA_EILEDORF_741900(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00741900 push 0xFFFFFFFF
    Push(c, 0x365A78u);  // 00741902 push 0x365A78
    c.eax = R32(c.fs_base);  // 00741907 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074190D push eax
    W32(c.fs_base, c.esp);  // 0074190E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00741915 sub esp, 0x34
    Push(c, c.esi);  // 00741918 push esi
    Push(c, 0x83AB88u);  // 00741919 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 0074191E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00741927);  // 00741922 call 0x0011EB50
    c.eax = R32(0x922030u);  // 00741927 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x908u);  // 0074192C mov ecx, [eax+0x908]
    Push(c, c.ecx);  // 00741932 push ecx
    c.edx = c.esp + 0x24u;  // 00741933 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00741937 push edx
    W32(c.esp + 0x48u, 0x0u);  // 00741938 mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x922B20u), 0x00741946);  // 00741940 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00741946 mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 00741948 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x4u);  // 0074194C mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 0074194F mov [esp+0x14], edx
    c.eax = R32(c.eax + 0x8u);  // 00741953 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00741956 push 0x00
    c.ecx = c.esp + 0x14u;  // 00741958 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0074195C push ecx
    c.edx = c.esp + 0x14u;  // 0074195D lea edx, [esp+0x14]
    Push(c, c.edx);  // 00741961 push edx
    W32(c.esp + 0x24u, c.eax);  // 00741962 mov [esp+0x24], eax
    CallAt(c, R32(0x9222F0u), 0x0074196C);  // 00741966 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0074196C add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0074196F lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00741973 mov esi, eax
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00741975 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00741982);  // 0074197D call 0x0011D640
    Push(c, 0x81E974u);  // 00741982 push 0x81E974
    Push(c, c.ecx);  // 00741987 push ecx
    c.ecx = R32(0x922030u);  // 00741988 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x908u);  // 0074198E mov edx, [ecx+0x908]
    c.eax = c.esp;  // 00741994 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00741996 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0074199A mov [eax], edx
    CallAt(c, 0x0011E750, 0x007419A1);  // 0074199C call 0x0011E750
    LoadSS(c, 0, R32(0x81E970u));  // 007419A1 movss xmm0, dword ptr [0x0081E970]
    Push(c, c.ecx);  // 007419A9 push ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 007419AA movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x81E96Cu));  // 007419B0 movss xmm0, dword ptr [0x0081E96C]
    c.ecx = R32(c.esp + 0x14u);  // 007419B8 mov ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 007419BC movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x81E954u));  // 007419C2 movss xmm0, dword ptr [0x0081E954]
    c.edx = R32(c.esp + 0x18u);  // 007419CA mov edx, [esp+0x18]
    c.eax = c.esp;  // 007419CE mov eax, esp
    W32(c.eax, c.ecx);  // 007419D0 mov [eax], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 007419D2 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 007419D8 mov ecx, [esp+0x1C]
    W32(c.eax + 0x4u, c.edx);  // 007419DC mov [eax+0x04], edx
    Push(c, c.esi);  // 007419DF push esi
    W32(c.eax + 0x8u, c.ecx);  // 007419E0 mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x007419E9);  // 007419E3 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 007419E9 add esp, 0x10
    Push(c, 0x7F7ABCu);  // 007419EC push 0x7F7ABC
    c.ecx = c.esp + 0x8u;  // 007419F1 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007419FA);  // 007419F5 call 0x0011EB50
    Push(c, 0x0u);  // 007419FA push 0x00
    Push(c, 0x0u);  // 007419FC push 0x00
    Push(c, 0x0u);  // 007419FE push 0x00
    c.edx = c.esp + 0x10u;  // 00741A00 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00741A04 push edx
    Push(c, c.esi);  // 00741A05 push esi
    W32(c.esp + 0x54u, 0x1u);  // 00741A06 mov dword ptr [esp+0x54], 0x01
    CallAt(c, R32(0x9221DCu), 0x00741A14);  // 00741A0E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00741A14 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00741A17 lea ecx, [esp+0x04]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00741A1B mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00741A28);  // 00741A23 call 0x0011D640
    c.eax = c.esp + 0x2Cu;  // 00741A28 lea eax, [esp+0x2C]
    Push(c, c.esi);  // 00741A2C push esi
    Push(c, c.eax);  // 00741A2D push eax
    CallAt(c, R32(0x922B20u), 0x00741A34);  // 00741A2E call [0x00922B20]
    c.ecx = R32(c.eax);  // 00741A34 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00741A36 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00741A3A mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 00741A3D mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 00741A41 mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.eax);  // 00741A44 mov [esp+0x24], eax
    Push(c, 0x44800000u);  // 00741A48 push 0x44800000
    c.ecx = c.esp + 0x20u;  // 00741A4D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00741A51 push ecx
    Push(c, 0x40400000u);  // 00741A52 push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 00741A57 push 0x3F0CCCCD
    CallAt(c, R32(0x922444u), 0x00741A62);  // 00741A5C call [0x00922444]
    Push(c, 0x41A00000u);  // 00741A62 push 0x41A00000
    CallAt(c, 0x0011E4F0, 0x00741A6C);  // 00741A67 call 0x0011E4F0
    Push(c, c.esi);  // 00741A6C push esi
    CallAt(c, R32(0x922540u), 0x00741A73);  // 00741A6D call [0x00922540]
    c.ecx = R32(c.esp + 0x58u);  // 00741A73 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x20u;  // 00741A77 add esp, 0x20
    W32(c.fs_base, c.ecx);  // 00741A7A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00741A81 pop esi
    c.esp = c.esp + 0x40u;  // 00741A82 add esp, 0x40
    return Ret(c);  // 00741A85 ret
}

// BroLvl_eilendorf_WaterExplosionA_EILEDORF_741A90 (00741A90): calls the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, ScrWait_NotifyName ("ExplosionC"), the script interface's ScrEnt_SetOrigin, the script interface's GScr_PlaySound ("artillery_water"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, the script interface's GScr_Delete; in an SEH frame, its script strings released (the same code as BroLvl_eilendorf_WaterExplosionA, 0x00741770, of EILEDORF)
void BroLvl_eilendorf_WaterExplosionA_EILEDORF_741A90(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00741A90 push 0xFFFFFFFF
    Push(c, 0x365A92u);  // 00741A92 push 0x365A92
    c.eax = R32(c.fs_base);  // 00741A97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00741A9D push eax
    W32(c.fs_base, c.esp);  // 00741A9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00741AA5 sub esp, 0x34
    Push(c, c.esi);  // 00741AA8 push esi
    Push(c, 0x83AB88u);  // 00741AA9 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 00741AAE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00741AB7);  // 00741AB2 call 0x0011EB50
    c.eax = R32(0x922030u);  // 00741AB7 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x908u);  // 00741ABC mov ecx, [eax+0x908]
    Push(c, c.ecx);  // 00741AC2 push ecx
    c.edx = c.esp + 0x24u;  // 00741AC3 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00741AC7 push edx
    W32(c.esp + 0x48u, 0x0u);  // 00741AC8 mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x922B20u), 0x00741AD6);  // 00741AD0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00741AD6 mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 00741AD8 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x4u);  // 00741ADC mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 00741ADF mov [esp+0x14], edx
    c.eax = R32(c.eax + 0x8u);  // 00741AE3 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00741AE6 push 0x00
    c.ecx = c.esp + 0x14u;  // 00741AE8 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00741AEC push ecx
    c.edx = c.esp + 0x14u;  // 00741AED lea edx, [esp+0x14]
    Push(c, c.edx);  // 00741AF1 push edx
    W32(c.esp + 0x24u, c.eax);  // 00741AF2 mov [esp+0x24], eax
    CallAt(c, R32(0x9222F0u), 0x00741AFC);  // 00741AF6 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00741AFC add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00741AFF lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00741B03 mov esi, eax
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00741B05 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00741B12);  // 00741B0D call 0x0011D640
    Push(c, 0x81E988u);  // 00741B12 push 0x81E988
    Push(c, c.ecx);  // 00741B17 push ecx
    c.ecx = R32(0x922030u);  // 00741B18 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x908u);  // 00741B1E mov edx, [ecx+0x908]
    c.eax = c.esp;  // 00741B24 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00741B26 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 00741B2A mov [eax], edx
    CallAt(c, 0x0011E750, 0x00741B31);  // 00741B2C call 0x0011E750
    LoadSS(c, 0, R32(0x81E984u));  // 00741B31 movss xmm0, dword ptr [0x0081E984]
    Push(c, c.ecx);  // 00741B39 push ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00741B3A movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x81E980u));  // 00741B40 movss xmm0, dword ptr [0x0081E980]
    c.ecx = R32(c.esp + 0x14u);  // 00741B48 mov ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00741B4C movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x81E954u));  // 00741B52 movss xmm0, dword ptr [0x0081E954]
    c.edx = R32(c.esp + 0x18u);  // 00741B5A mov edx, [esp+0x18]
    c.eax = c.esp;  // 00741B5E mov eax, esp
    W32(c.eax, c.ecx);  // 00741B60 mov [eax], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00741B62 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 00741B68 mov ecx, [esp+0x1C]
    W32(c.eax + 0x4u, c.edx);  // 00741B6C mov [eax+0x04], edx
    Push(c, c.esi);  // 00741B6F push esi
    W32(c.eax + 0x8u, c.ecx);  // 00741B70 mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x00741B79);  // 00741B73 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 00741B79 add esp, 0x10
    Push(c, 0x7F7ABCu);  // 00741B7C push 0x7F7ABC
    c.ecx = c.esp + 0x8u;  // 00741B81 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00741B8A);  // 00741B85 call 0x0011EB50
    Push(c, 0x0u);  // 00741B8A push 0x00
    Push(c, 0x0u);  // 00741B8C push 0x00
    Push(c, 0x0u);  // 00741B8E push 0x00
    c.edx = c.esp + 0x10u;  // 00741B90 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00741B94 push edx
    Push(c, c.esi);  // 00741B95 push esi
    W32(c.esp + 0x54u, 0x1u);  // 00741B96 mov dword ptr [esp+0x54], 0x01
    CallAt(c, R32(0x9221DCu), 0x00741BA4);  // 00741B9E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00741BA4 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00741BA7 lea ecx, [esp+0x04]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00741BAB mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00741BB8);  // 00741BB3 call 0x0011D640
    c.eax = c.esp + 0x2Cu;  // 00741BB8 lea eax, [esp+0x2C]
    Push(c, c.esi);  // 00741BBC push esi
    Push(c, c.eax);  // 00741BBD push eax
    CallAt(c, R32(0x922B20u), 0x00741BC4);  // 00741BBE call [0x00922B20]
    c.ecx = R32(c.eax);  // 00741BC4 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00741BC6 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00741BCA mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 00741BCD mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 00741BD1 mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.eax);  // 00741BD4 mov [esp+0x24], eax
    Push(c, 0x44800000u);  // 00741BD8 push 0x44800000
    c.ecx = c.esp + 0x20u;  // 00741BDD lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00741BE1 push ecx
    Push(c, 0x40400000u);  // 00741BE2 push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 00741BE7 push 0x3F0CCCCD
    CallAt(c, R32(0x922444u), 0x00741BF2);  // 00741BEC call [0x00922444]
    Push(c, 0x41A00000u);  // 00741BF2 push 0x41A00000
    CallAt(c, 0x0011E4F0, 0x00741BFC);  // 00741BF7 call 0x0011E4F0
    Push(c, c.esi);  // 00741BFC push esi
    CallAt(c, R32(0x922540u), 0x00741C03);  // 00741BFD call [0x00922540]
    c.ecx = R32(c.esp + 0x58u);  // 00741C03 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x20u;  // 00741C07 add esp, 0x20
    W32(c.fs_base, c.ecx);  // 00741C0A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00741C11 pop esi
    c.esp = c.esp + 0x40u;  // 00741C12 add esp, 0x40
    return Ret(c);  // 00741C15 ret
}

// BroLvl_eilendorf_WaterExplosionA_EILEDORF_741C20 (00741C20): calls the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, ScrWait_NotifyName ("ExplosionD"), the script interface's ScrEnt_SetOrigin, the script interface's GScr_PlaySound ("artillery_water"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, the script interface's GScr_Delete; in an SEH frame, its script strings released (the same code as BroLvl_eilendorf_WaterExplosionA, 0x00741770, of EILEDORF)
void BroLvl_eilendorf_WaterExplosionA_EILEDORF_741C20(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00741C20 push 0xFFFFFFFF
    Push(c, 0x365AACu);  // 00741C22 push 0x365AAC
    c.eax = R32(c.fs_base);  // 00741C27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00741C2D push eax
    W32(c.fs_base, c.esp);  // 00741C2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00741C35 sub esp, 0x34
    Push(c, c.esi);  // 00741C38 push esi
    Push(c, 0x83AB88u);  // 00741C39 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 00741C3E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00741C47);  // 00741C42 call 0x0011EB50
    c.eax = R32(0x922030u);  // 00741C47 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x908u);  // 00741C4C mov ecx, [eax+0x908]
    Push(c, c.ecx);  // 00741C52 push ecx
    c.edx = c.esp + 0x24u;  // 00741C53 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00741C57 push edx
    W32(c.esp + 0x48u, 0x0u);  // 00741C58 mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x922B20u), 0x00741C66);  // 00741C60 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00741C66 mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 00741C68 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x4u);  // 00741C6C mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 00741C6F mov [esp+0x14], edx
    c.eax = R32(c.eax + 0x8u);  // 00741C73 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00741C76 push 0x00
    c.ecx = c.esp + 0x14u;  // 00741C78 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00741C7C push ecx
    c.edx = c.esp + 0x14u;  // 00741C7D lea edx, [esp+0x14]
    Push(c, c.edx);  // 00741C81 push edx
    W32(c.esp + 0x24u, c.eax);  // 00741C82 mov [esp+0x24], eax
    CallAt(c, R32(0x9222F0u), 0x00741C8C);  // 00741C86 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00741C8C add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00741C8F lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00741C93 mov esi, eax
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00741C95 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00741CA2);  // 00741C9D call 0x0011D640
    Push(c, 0x81E99Cu);  // 00741CA2 push 0x81E99C
    Push(c, c.ecx);  // 00741CA7 push ecx
    c.ecx = R32(0x922030u);  // 00741CA8 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x908u);  // 00741CAE mov edx, [ecx+0x908]
    c.eax = c.esp;  // 00741CB4 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00741CB6 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 00741CBA mov [eax], edx
    CallAt(c, 0x0011E750, 0x00741CC1);  // 00741CBC call 0x0011E750
    LoadSS(c, 0, R32(0x81E998u));  // 00741CC1 movss xmm0, dword ptr [0x0081E998]
    Push(c, c.ecx);  // 00741CC9 push ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00741CCA movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x81E994u));  // 00741CD0 movss xmm0, dword ptr [0x0081E994]
    c.ecx = R32(c.esp + 0x14u);  // 00741CD8 mov ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00741CDC movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x81E954u));  // 00741CE2 movss xmm0, dword ptr [0x0081E954]
    c.edx = R32(c.esp + 0x18u);  // 00741CEA mov edx, [esp+0x18]
    c.eax = c.esp;  // 00741CEE mov eax, esp
    W32(c.eax, c.ecx);  // 00741CF0 mov [eax], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00741CF2 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 00741CF8 mov ecx, [esp+0x1C]
    W32(c.eax + 0x4u, c.edx);  // 00741CFC mov [eax+0x04], edx
    Push(c, c.esi);  // 00741CFF push esi
    W32(c.eax + 0x8u, c.ecx);  // 00741D00 mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x00741D09);  // 00741D03 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 00741D09 add esp, 0x10
    Push(c, 0x7F7ABCu);  // 00741D0C push 0x7F7ABC
    c.ecx = c.esp + 0x8u;  // 00741D11 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00741D1A);  // 00741D15 call 0x0011EB50
    Push(c, 0x0u);  // 00741D1A push 0x00
    Push(c, 0x0u);  // 00741D1C push 0x00
    Push(c, 0x0u);  // 00741D1E push 0x00
    c.edx = c.esp + 0x10u;  // 00741D20 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00741D24 push edx
    Push(c, c.esi);  // 00741D25 push esi
    W32(c.esp + 0x54u, 0x1u);  // 00741D26 mov dword ptr [esp+0x54], 0x01
    CallAt(c, R32(0x9221DCu), 0x00741D34);  // 00741D2E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00741D34 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00741D37 lea ecx, [esp+0x04]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00741D3B mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00741D48);  // 00741D43 call 0x0011D640
    c.eax = c.esp + 0x2Cu;  // 00741D48 lea eax, [esp+0x2C]
    Push(c, c.esi);  // 00741D4C push esi
    Push(c, c.eax);  // 00741D4D push eax
    CallAt(c, R32(0x922B20u), 0x00741D54);  // 00741D4E call [0x00922B20]
    c.ecx = R32(c.eax);  // 00741D54 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00741D56 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00741D5A mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 00741D5D mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 00741D61 mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.eax);  // 00741D64 mov [esp+0x24], eax
    Push(c, 0x44800000u);  // 00741D68 push 0x44800000
    c.ecx = c.esp + 0x20u;  // 00741D6D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00741D71 push ecx
    Push(c, 0x40400000u);  // 00741D72 push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 00741D77 push 0x3F0CCCCD
    CallAt(c, R32(0x922444u), 0x00741D82);  // 00741D7C call [0x00922444]
    Push(c, 0x41A00000u);  // 00741D82 push 0x41A00000
    CallAt(c, 0x0011E4F0, 0x00741D8C);  // 00741D87 call 0x0011E4F0
    Push(c, c.esi);  // 00741D8C push esi
    CallAt(c, R32(0x922540u), 0x00741D93);  // 00741D8D call [0x00922540]
    c.ecx = R32(c.esp + 0x58u);  // 00741D93 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x20u;  // 00741D97 add esp, 0x20
    W32(c.fs_base, c.ecx);  // 00741D9A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00741DA1 pop esi
    c.esp = c.esp + 0x40u;  // 00741DA2 add esp, 0x40
    return Ret(c);  // 00741DA5 ret
}

// BroLvl_eiledorf_DynArray_Resize_PlaySound_cemetery_mist (00747468): calls DynArray_Resize ("cemetery_mist"), the script interface's GScr_PlaySound, Scr_WaitTill, DynArray_Resize, the script interface's GScr_Delete, Scr_Free; in an SEH frame, its script strings released
void BroLvl_eiledorf_DynArray_Resize_PlaySound_cemetery_mist(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 00747468 lea esp, [esp]
loc_00747470:
    Push(c, 0x81ED4Cu);  // 00747470 push 0x81ED4C
    c.ecx = c.esp + 0xCu;  // 00747475 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0074747E);  // 00747479 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x18u);
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 00747482 mov byte ptr [esp+0x24], 0x02
    if (ua < ub) {  // 00747487 jnb 0x00747492
        c.eax = R32(c.esp + 0x10u);  // 00747489 mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 0074748D lea eax, [eax+esi*4]
        goto loc_007474AA;  // 00747490 jmp 0x007474AA
    }
    c.eax = c.esi + 0x1u;  // 00747492 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00747495 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00747498 push ecx
    Push(c, c.eax);  // 00747499 push eax
    c.ecx = c.esp + 0x18u;  // 0074749A lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x007474A3);  // 0074749E call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 007474A3 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 007474A7 lea eax, [edx+esi*4]
loc_007474AA:
    c.eax = R32(c.eax);  // 007474AA mov eax, [eax]
    Push(c, c.ebx);  // 007474AC push ebx
    Push(c, c.ebx);  // 007474AD push ebx
    Push(c, c.ebx);  // 007474AE push ebx
    c.ecx = c.esp + 0x14u;  // 007474AF lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007474B3 push ecx
    Push(c, c.eax);  // 007474B4 push eax
    CallAt(c, R32(0x9221DCu), 0x007474BB);  // 007474B5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007474BB add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 007474BE lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 007474C2 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x007474CB);  // 007474C6 call 0x0011D640
    c.edx = R32(c.esp + 0x18u);  // 007474CB mov edx, [esp+0x18]
    c.esi = c.esi + 1u;  // 007474CF inc esi
    c.eax = 0u;  // 007474D0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 007474D4 setl al
    if (c.eax != c.ebx) goto loc_00747470;  // 007474D9 jnz 0x00747470
    c.eax = R32(0x922030u);  // 007474DB mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 007474E2 jz 0x007474E9
        c.ecx = c.eax + 0x4u;  // 007474E4 lea ecx, [eax+0x04]
        goto loc_007474EB;  // 007474E7 jmp 0x007474EB
    }
    c.ecx = 0u;  // 007474E9 xor ecx, ecx
loc_007474EB:
    c.edx = R32(c.ecx);  // 007474EB mov edx, [ecx]
    c.eax = 0x7AE89998u;  // 007474ED mov eax, 0x7AE89998
    Push(c, c.eax);  // 007474F2 push eax
    Push(c, c.ecx);  // 007474F3 push ecx
    c.eax = c.esp;  // 007474F4 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007474F6 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 007474FA mov [eax], edx
    CallAt(c, 0x0011E570, 0x00747501);  // 007474FC call 0x0011E570
    c.ecx = R32(c.esp + 0x20u);  // 00747501 mov ecx, [esp+0x20]
    c.eax = 0u;  // 00747505 xor eax, eax
    c.esp = c.esp + 0x8u;  // 00747507 add esp, 0x08
    c.esi = 0u;  // 0074750A xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0074750E setnle al
    if (c.eax == c.ebx) goto loc_00747556;  // 00747513 jz 0x00747556
loc_00747515:
    if (c.esi < c.ecx) {  // 00747517 jnb 0x00747522
        c.eax = R32(c.esp + 0x10u);  // 00747519 mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 0074751D lea eax, [eax+esi*4]
        goto loc_0074753A;  // 00747520 jmp 0x0074753A
    }
    c.eax = c.esi + 0x1u;  // 00747522 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00747525 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00747528 push ecx
    Push(c, c.eax);  // 00747529 push eax
    c.ecx = c.esp + 0x18u;  // 0074752A lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00747533);  // 0074752E call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00747533 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 00747537 lea eax, [edx+esi*4]
loc_0074753A:
    c.eax = R32(c.eax);  // 0074753A mov eax, [eax]
    Push(c, c.eax);  // 0074753C push eax
    CallAt(c, R32(0x922540u), 0x00747543);  // 0074753D call [0x00922540]
    c.ecx = R32(c.esp + 0x1Cu);  // 00747543 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00747547 add esp, 0x04
    c.esi = c.esi + 1u;  // 0074754A inc esi
    c.eax = 0u;  // 0074754B xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0074754F setl al
    if (c.eax != c.ebx) goto loc_00747515;  // 00747554 jnz 0x00747515
loc_00747556:
    c.eax = R32(c.esp + 0x10u);  // 00747556 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0074755C mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 00747564 jz 0x0074756F
        Push(c, c.eax);  // 00747566 push eax
        CallAt(c, 0x002F5E10, 0x0074756C);  // 00747567 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0074756C add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0074756F mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 00747573 pop esi
    W32(c.fs_base, c.ecx);  // 00747574 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0074757B pop ebx
    c.esp = c.esp + 0x20u;  // 0074757C add esp, 0x20
    return Ret(c);  // 0074757F ret
}

// BroLvl_eiledorf_EndOn_CopyEntArray_mg_german1 (0074B9E0): calls the script interface's Scr_EndOn, BroLvl_eiledorf_CopyEntArray ("mg_german1"), the script interface's GScr_GetNode ("targetname", "south_trench_chain1_no_mg"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetNode ("south_trench_chain1"), the script interface's GScr_SetGoalNode, Scr_Wait; sets to 1 the byte +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eiledorf_EndOn_CopyEntArray_mg_german1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0074B9E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0074B9E6 push 0xFFFFFFFF
    Push(c, 0x3666AAu);  // 0074B9E8 push 0x3666AA
    Push(c, c.eax);  // 0074B9ED push eax
    c.eax = R32(0x922030u);  // 0074B9EE mov eax, [0x00922030]
    W32(c.fs_base, c.esp);  // 0074B9F3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0074B9FA sub esp, 0x20
    Push(c, c.ebx);  // 0074B9FD push ebx
    c.ebx = 0u;  // 0074B9FE xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 0074BA02 push esi
    if (ua != ub) {  // 0074BA03 jz 0x0074BA0A
        c.eax = c.eax + 0x4u;  // 0074BA05 add eax, 0x04
        goto loc_0074BA0C;  // 0074BA08 jmp 0x0074BA0C
    }
    c.eax = 0u;  // 0074BA0A xor eax, eax
loc_0074BA0C:
    c.eax = R32(c.eax);  // 0074BA0C mov eax, [eax]
    Push(c, 0xDB96A860u);  // 0074BA0E push 0xDB96A860
    Push(c, c.eax);  // 0074BA13 push eax
    CallAt(c, R32(0x922188u), 0x0074BA1A);  // 0074BA14 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0074BA1A add esp, 0x08
    c.esi = c.esi | 0xFFFFFFFFu;  // 0074BA1D or esi, 0xFFFFFFFF
loc_0074BA20:
    Push(c, c.ecx);  // 0074BA20 push ecx
    c.ecx = c.esp;  // 0074BA21 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0074BA23 mov [esp+0x24], esp
    Push(c, 0x81F0CCu);  // 0074BA27 push 0x81F0CC
    CallAt(c, 0x0011EB50, 0x0074BA31);  // 0074BA2C call 0x0011EB50
    c.eax = c.esp + 0x28u;  // 0074BA31 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0074BA35 push eax
    CallAt(c, 0x00749740, 0x0074BA3B);  // 0074BA36 call 0x00749740
    c.eax = R32(c.eax);  // 0074BA3B mov eax, [eax]
    c.ecx = 0u;  // 0074BA3D xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 0074BA3F add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x1u)) ? 1u : 0u);  // 0074BA45 setl cl
    Push(c, 0x82DDA8u);  // 0074BA48 push 0x82DDA8
    c.eax = c.ecx;  // 0074BA4D mov eax, ecx
    if (c.eax != c.ebx) {  // 0074BA51 jz 0x0074BABC
        c.ecx = c.esp + 0x14u;  // 0074BA53 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0074BA5C);  // 0074BA57 call 0x0011EB50
        Push(c, 0x81F0B0u);  // 0074BA5C push 0x81F0B0
        c.ecx = c.esp + 0x10u;  // 0074BA61 lea ecx, [esp+0x10]
        W32(c.esp + 0x34u, c.ebx);  // 0074BA65 mov [esp+0x34], ebx
        CallAt(c, 0x0011EB50, 0x0074BA6E);  // 0074BA69 call 0x0011EB50
        Push(c, c.ebx);  // 0074BA6E push ebx
        Push(c, c.ebx);  // 0074BA6F push ebx
        c.edx = c.esp + 0x18u;  // 0074BA70 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0074BA74 push edx
        c.eax = c.esp + 0x18u;  // 0074BA75 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0074BA79 push eax
        W8(c.esp + 0x40u, uint8_t(0x1u));  // 0074BA7A mov byte ptr [esp+0x40], 0x01
        CallAt(c, R32(0x9221CCu), 0x0074BA85);  // 0074BA7F call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 0074BA85 add esp, 0x10
        ua = c.eax; ub = c.esi;
        W32(c.esp + 0x8u, c.eax);  // 0074BA8A mov [esp+0x08], eax
        if (ua == ub) {  // 0074BA8E jnz 0x0074BA94
            W32(c.esp + 0x8u, c.ebx);  // 0074BA90 mov [esp+0x08], ebx
        }
        c.edx = R32(0x922044u);  // 0074BA94 mov edx, [0x00922044]
        c.ecx = c.esp + 0x8u;  // 0074BA9A lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0074BA9E push ecx
        Push(c, c.edx);  // 0074BA9F push edx
        CallAt(c, R32(0x922618u), 0x0074BAA6);  // 0074BAA0 call [0x00922618]
        c.esp = c.esp + 0x8u;  // 0074BAA6 add esp, 0x08
        c.ecx = c.esp + 0xCu;  // 0074BAA9 lea ecx, [esp+0x0C]
        W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0074BAAD mov byte ptr [esp+0x30], bl
        CallAt(c, 0x0011D640, 0x0074BAB6);  // 0074BAB1 call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 0074BAB6 lea ecx, [esp+0x10]
        goto loc_0074BB27;  // 0074BABA jmp 0x0074BB27
    }
    c.ecx = c.esp + 0x20u;  // 0074BABC lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0074BAC5);  // 0074BAC0 call 0x0011EB50
    Push(c, 0x81F09Cu);  // 0074BAC5 push 0x81F09C
    c.ecx = c.esp + 0x1Cu;  // 0074BACA lea ecx, [esp+0x1C]
    W32(c.esp + 0x34u, 0x2u);  // 0074BACE mov dword ptr [esp+0x34], 0x02
    CallAt(c, 0x0011EB50, 0x0074BADB);  // 0074BAD6 call 0x0011EB50
    Push(c, c.ebx);  // 0074BADB push ebx
    Push(c, c.ebx);  // 0074BADC push ebx
    c.eax = c.esp + 0x24u;  // 0074BADD lea eax, [esp+0x24]
    Push(c, c.eax);  // 0074BAE1 push eax
    c.ecx = c.esp + 0x24u;  // 0074BAE2 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0074BAE6 push ecx
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 0074BAE7 mov byte ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9221CCu), 0x0074BAF2);  // 0074BAEC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074BAF2 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x14u, c.eax);  // 0074BAF7 mov [esp+0x14], eax
    if (ua == ub) {  // 0074BAFB jnz 0x0074BB01
        W32(c.esp + 0x14u, c.ebx);  // 0074BAFD mov [esp+0x14], ebx
    }
    c.eax = R32(0x922044u);  // 0074BB01 mov eax, [0x00922044]
    c.edx = c.esp + 0x14u;  // 0074BB06 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0074BB0A push edx
    Push(c, c.eax);  // 0074BB0B push eax
    CallAt(c, R32(0x922618u), 0x0074BB12);  // 0074BB0C call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0074BB12 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0074BB15 lea ecx, [esp+0x18]
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 0074BB19 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x0074BB23);  // 0074BB1E call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0074BB23 lea ecx, [esp+0x1C]
loc_0074BB27:
    W32(c.esp + 0x30u, c.esi);  // 0074BB27 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0074BB30);  // 0074BB2B call 0x0011D640
    Push(c, 0x40000000u);  // 0074BB30 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0074BB3A);  // 0074BB35 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0074BB3A add esp, 0x04
    goto loc_0074BA20;  // 0074BB3D jmp 0x0074BA20
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0073E6A0) { decomp::BroLvl_eiledorf_EndOn_WaitTill_SQD_KEL_MVT_04_LetsGo(ctx); }
DECOMP_FUNC(00741770) { decomp::BroLvl_eilendorf_WaterExplosionA(ctx); }
DECOMP_FUNC(00741900) { decomp::BroLvl_eilendorf_WaterExplosionA_EILEDORF_741900(ctx); }
DECOMP_FUNC(00741A90) { decomp::BroLvl_eilendorf_WaterExplosionA_EILEDORF_741A90(ctx); }
DECOMP_FUNC(00741C20) { decomp::BroLvl_eilendorf_WaterExplosionA_EILEDORF_741C20(ctx); }
DECOMP_FUNC(00747468) { decomp::BroLvl_eiledorf_DynArray_Resize_PlaySound_cemetery_mist(ctx); }
DECOMP_FUNC(0074B9E0) { decomp::BroLvl_eiledorf_EndOn_CopyEntArray_mg_german1(ctx); }
