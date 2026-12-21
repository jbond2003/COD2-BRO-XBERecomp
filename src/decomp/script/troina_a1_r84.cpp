// script / TROINA mission section, agent 1 round 84: troina level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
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

// BroLvl_troina_Event3MgNest_WaitOnObjectLoop_68A7C0 (0068A7C0): the texts trig_kelly_kick, event3_mg_nest_gunner, mg_nest_guys, event3_mg_nest_gunner_guy, event3_mg42, event3_mg42_target, player_can_run, targetname, event3_mg42_hawkins_2, SQD_HAW_SUP_09_SquadCover, day_977, SQD_KEL_MVT_04_LetsGo, day_865, event3_mg42_kelly_target, dirt_squib, Bullet_Dirt_01, mg42_shoot, jl20, event3_mg_nest_a, stop magic bullet shield, mg_gunner_dead, blockade_germans_dead, blockade_germans; calls Scr_WaitOnObject, ScriptString_FromText, ScriptString_Release, BroScr_TriggerOff, ScriptString_Copy, Scr_Wait, Scr_WaitTill, FUN_006767c0, Scr_HashName, BroLvl_troina_SetMgBurstTimesA, BroLvl_troina_SetMgBurstTimesB, ScrField_script_burst_max, ScrField_script_burst_min, ScrField_script_delay_max, ScrField_script_delay_min, BroScr_Exploder, BroLvl_troina_WaitLoop_67A560, BroScr_TriggerOn; the script interface's 0x9221C4, 0x922520, 0x922C1C, 0x922B54, 0x922DF4, 0x922D24, 0x922C5C, 0x922928, 0x92216C, 0x92255C, 0x922660, 0x92265C, 0x9221A4, 0x9221CC, 0x922688, 0x92220C, 0x9224F4, 0x9221E0, 0x9221DC, 0x92250C, 0x922D14, 0x922210, 0x92268C, 0x922D74, 0x922E0C, 0x922730; a loop; an SEH frame
void BroLvl_troina_Event3MgNest_WaitOnObjectLoop_68A7C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0068A7C0 push 0xFFFFFFFF
    Push(c, 0x35B12Bu);  // 0068A7C2 push 0x35B12B
    c.eax = R32(c.fs_base);  // 0068A7C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0068A7CD push eax
    W32(c.fs_base, c.esp);  // 0068A7CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 0068A7D5 sub esp, 0x58
    c.eax = R32(0x921F4Cu);  // 0068A7D8 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x960u);  // 0068A7DD mov ecx, [eax+0x960]
    Push(c, c.ebx);  // 0068A7E3 push ebx
    Push(c, c.ebp);  // 0068A7E4 push ebp
    Push(c, c.esi);  // 0068A7E5 push esi
    Push(c, c.edi);  // 0068A7E6 push edi
    Push(c, c.ecx);  // 0068A7E7 push ecx
    CallAt(c, 0x0011E780, 0x0068A7ED);  // 0068A7E8 call 0x0011E780
    LoadSS(c, 0, R32(0x922EB8u));  // 0068A7ED movss xmm0, dword ptr [0x00922EB8]
    c.ebx = 0u;  // 0068A7F5 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 0068A7F7 add esp, 0x04
    W32(c.esp + 0x10u, c.ebx);  // 0068A7FA mov [esp+0x10], ebx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0068A7FE movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0068A804 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0068A80A movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0068A810 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0068A816 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0068A81C movss [esp+0x40], xmm0
    W32(c.esp + 0x5Cu, c.ebx);  // 0068A822 mov [esp+0x5C], ebx
    W32(c.esp + 0x60u, c.ebx);  // 0068A826 mov [esp+0x60], ebx
    W32(c.esp + 0x64u, c.ebx);  // 0068A82A mov [esp+0x64], ebx
    Push(c, 0x8157FCu);  // 0068A82E push 0x8157FC
    c.ecx = c.esp + 0x18u;  // 0068A833 lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, c.ebx);  // 0068A837 mov [esp+0x74], ebx
    CallAt(c, 0x0011EB50, 0x0068A840);  // 0068A83B call 0x0011EB50
    Push(c, c.ebx);  // 0068A840 push ebx
    Push(c, c.ebx);  // 0068A841 push ebx
    Push(c, c.ebx);  // 0068A842 push ebx
    c.edx = c.esp + 0x20u;  // 0068A843 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0068A847 push 0xD786B4C
    Push(c, c.edx);  // 0068A84C push edx
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0068A84D mov byte ptr [esp+0x84], 0x01
    CallAt(c, R32(0x9221C4u), 0x0068A85B);  // 0068A855 call [0x009221C4]
    c.esi = c.eax;  // 0068A85B mov esi, eax
    c.esp = c.esp + 0x14u;  // 0068A85D add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0068A860 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.esi);  // 0068A864 mov [esp+0x28], esi
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0068A868 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0068A871);  // 0068A86C call 0x0011D640
    Push(c, c.ecx);  // 0068A871 push ecx
    c.eax = c.esp;  // 0068A872 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0068A874 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0068A878 mov [eax], esi
    CallAt(c, 0x0019B830, 0x0068A87F);  // 0068A87A call 0x0019B830
    c.esp = c.esp + 0x4u;  // 0068A87F add esp, 0x04
    Push(c, 0x8157E4u);  // 0068A882 push 0x8157E4
    c.ecx = c.esp + 0x18u;  // 0068A887 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0068A890);  // 0068A88B call 0x0011EB50
    Push(c, c.ebx);  // 0068A890 push ebx
    Push(c, c.ebx);  // 0068A891 push ebx
    Push(c, c.ebx);  // 0068A892 push ebx
    c.eax = c.esp + 0x20u;  // 0068A893 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0068A897 push 0xD786B4C
    Push(c, c.eax);  // 0068A89C push eax
    W8(c.esp + 0x84u, uint8_t(0x2u));  // 0068A89D mov byte ptr [esp+0x84], 0x02
    CallAt(c, R32(0x9221C4u), 0x0068A8AB);  // 0068A8A5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0068A8AB add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0068A8AE lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0068A8B2 mov esi, eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0068A8B4 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0068A8BD);  // 0068A8B8 call 0x0011D640
    Push(c, c.ebx);  // 0068A8BD push ebx
    Push(c, c.esi);  // 0068A8BE push esi
    CallAt(c, R32(0x922520u), 0x0068A8C5);  // 0068A8BF call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0068A8C5 add esp, 0x08
    Push(c, 0x8157D4u);  // 0068A8C8 push 0x8157D4
    c.ecx = c.esp + 0x18u;  // 0068A8CD lea ecx, [esp+0x18]
    c.edi = c.eax;  // 0068A8D1 mov edi, eax
    CallAt(c, 0x0011EB50, 0x0068A8D8);  // 0068A8D3 call 0x0011EB50
    Push(c, c.ecx);  // 0068A8D8 push ecx
    c.edx = c.esp + 0x18u;  // 0068A8D9 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0068A8DD mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0068A8DF mov [esp+0x28], esp
    Push(c, c.edx);  // 0068A8E3 push edx
    W8(c.esp + 0x78u, uint8_t(0x3u));  // 0068A8E4 mov byte ptr [esp+0x78], 0x03
    CallAt(c, 0x0011D5E0, 0x0068A8EE);  // 0068A8E9 call 0x0011D5E0
    Push(c, c.edi);  // 0068A8EE push edi
    CallAt(c, R32(0x922C1Cu), 0x0068A8F5);  // 0068A8EF call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0068A8F5 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0068A8F8 lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0068A8FC mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0068A905);  // 0068A900 call 0x0011D640
    Push(c, 0x8157B8u);  // 0068A905 push 0x8157B8
    c.ecx = c.esp + 0x18u;  // 0068A90A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0068A913);  // 0068A90E call 0x0011EB50
    Push(c, c.ecx);  // 0068A913 push ecx
    c.eax = c.esp + 0x18u;  // 0068A914 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 0068A918 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0068A91A mov [esp+0x28], esp
    Push(c, c.eax);  // 0068A91E push eax
    W8(c.esp + 0x78u, uint8_t(0x4u));  // 0068A91F mov byte ptr [esp+0x78], 0x04
    CallAt(c, 0x0011D5E0, 0x0068A929);  // 0068A924 call 0x0011D5E0
    Push(c, c.edi);  // 0068A929 push edi
    CallAt(c, R32(0x922B54u), 0x0068A930);  // 0068A92A call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0068A930 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0068A933 lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0068A937 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0068A940);  // 0068A93B call 0x0011D640
    Push(c, 0x3E99999Au);  // 0068A940 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x0068A94A);  // 0068A945 call 0x0011E4F0
    Push(c, 0x42000000u);  // 0068A94A push 0x42000000
    Push(c, c.edi);  // 0068A94F push edi
    CallAt(c, R32(0x922DF4u), 0x0068A956);  // 0068A950 call [0x00922DF4]
    Push(c, c.ebx);  // 0068A956 push ebx
    Push(c, c.edi);  // 0068A957 push edi
    CallAt(c, R32(0x922D24u), 0x0068A95E);  // 0068A958 call [0x00922D24]
    Push(c, 0x3F800000u);  // 0068A95E push 0x3F800000
    Push(c, c.edi);  // 0068A963 push edi
    CallAt(c, R32(0x922C5Cu), 0x0068A96A);  // 0068A964 call [0x00922C5C]
    c.ecx = R32(0x921F4Cu);  // 0068A96A mov ecx, [0x00921F4C]
    Push(c, 0xCu);  // 0068A970 push 0x0C
    W32(c.ecx + 0x8D0u, c.edi);  // 0068A972 mov [ecx+0x8D0], edi
    CallAt(c, R32(0x922928u), 0x0068A97E);  // 0068A978 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 0068A97E add esp, 0x20
    if (c.eax != c.ebx) {  // 0068A983 jz 0x0068A997
        W32(c.eax, 0x7F5BA0u);  // 0068A985 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 0068A98B mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.edi);  // 0068A992 mov [eax+0x08], edi
        goto loc_0068A999;  // 0068A995 jmp 0x0068A999
    }
    c.eax = 0u;  // 0068A997 xor eax, eax
loc_0068A999:
    Push(c, c.ebx);  // 0068A999 push ebx
    Push(c, c.eax);  // 0068A99A push eax
    Push(c, c.edi);  // 0068A99B push edi
    Push(c, c.ebx);  // 0068A99C push ebx
    Push(c, c.ebx);  // 0068A99D push ebx
    Push(c, c.ebx);  // 0068A99E push ebx
    CallAt(c, R32(0x92216Cu), 0x0068A9A5);  // 0068A99F call [0x0092216C]
    Push(c, c.ebx);  // 0068A9A5 push ebx
    Push(c, c.edi);  // 0068A9A6 push edi
    CallAt(c, R32(0x92255Cu), 0x0068A9AD);  // 0068A9A7 call [0x0092255C]
    c.esp = c.esp + 0x20u;  // 0068A9AD add esp, 0x20
    Push(c, 0x813824u);  // 0068A9B0 push 0x813824
    c.ecx = c.esp + 0x18u;  // 0068A9B5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0068A9BE);  // 0068A9B9 call 0x0011EB50
    Push(c, c.ebx);  // 0068A9BE push ebx
    Push(c, c.ebx);  // 0068A9BF push ebx
    Push(c, c.ebx);  // 0068A9C0 push ebx
    c.edx = c.esp + 0x20u;  // 0068A9C1 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0068A9C5 push 0xD786B4C
    Push(c, c.edx);  // 0068A9CA push edx
    W8(c.esp + 0x84u, uint8_t(0x5u));  // 0068A9CB mov byte ptr [esp+0x84], 0x05
    CallAt(c, R32(0x9221C4u), 0x0068A9D9);  // 0068A9D3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0068A9D9 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0068A9DC lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0068A9E0 mov esi, eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0068A9E2 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0068A9EB);  // 0068A9E6 call 0x0011D640
    Push(c, 0x42700000u);  // 0068A9EB push 0x42700000
    Push(c, c.esi);  // 0068A9F0 push esi
    CallAt(c, R32(0x922660u), 0x0068A9F7);  // 0068A9F1 call [0x00922660]
    Push(c, 0x42700000u);  // 0068A9F7 push 0x42700000
    Push(c, c.esi);  // 0068A9FC push esi
    CallAt(c, R32(0x92265Cu), 0x0068AA03);  // 0068A9FD call [0x0092265C]
    c.eax = R32(0x921F4Cu);  // 0068AA03 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0068AA08 add esp, 0x10
    Push(c, 0x814240u);  // 0068AA0B push 0x814240
    c.ecx = c.esp + 0x18u;  // 0068AA10 lea ecx, [esp+0x18]
    W32(c.eax + 0x968u, c.esi);  // 0068AA14 mov [eax+0x968], esi
    CallAt(c, 0x0011EB50, 0x0068AA1F);  // 0068AA1A call 0x0011EB50
    Push(c, c.ebx);  // 0068AA1F push ebx
    Push(c, c.ebx);  // 0068AA20 push ebx
    Push(c, c.ebx);  // 0068AA21 push ebx
    c.ecx = c.esp + 0x20u;  // 0068AA22 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0068AA26 push 0xD786B4C
    Push(c, c.ecx);  // 0068AA2B push ecx
    W8(c.esp + 0x84u, uint8_t(0x6u));  // 0068AA2C mov byte ptr [esp+0x84], 0x06
    CallAt(c, R32(0x9221C4u), 0x0068AA3A);  // 0068AA34 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0068AA3A add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0068AA3D lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0068AA41 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0068AA4A);  // 0068AA45 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0068AA4A mov eax, [0x00921F4C]
    if (uint32_t(R8(c.eax + 0x8CCu)) == (c.ebx & 0xFF)) {  // 0068AA55 jnz 0x0068AA76
        c.edx = R32(c.eax + 0x4u);  // 0068AA57 mov edx, [eax+0x04]
        c.ecx = 0xF358040u;  // 0068AA5A mov ecx, 0xF358040
        Push(c, c.ecx);  // 0068AA5F push ecx
        Push(c, c.ecx);  // 0068AA60 push ecx
        c.ecx = c.esp;  // 0068AA61 mov ecx, esp
        W32(c.esp + 0x2Cu, c.esp);  // 0068AA63 mov [esp+0x2C], esp
        W32(c.ecx, c.edx);  // 0068AA67 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0068AA6E);  // 0068AA69 call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 0068AA6E mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 0068AA73 add esp, 0x08
    }
    if (c.eax != c.ebx) {  // 0068AA78 jz 0x0068AA7F
        c.eax = c.eax + 0x4u;  // 0068AA7A add eax, 0x04
        goto loc_0068AA81;  // 0068AA7D jmp 0x0068AA81
    }
    c.eax = 0u;  // 0068AA7F xor eax, eax
loc_0068AA81:
    c.eax = R32(c.eax);  // 0068AA81 mov eax, [eax]
    Push(c, c.ecx);  // 0068AA83 push ecx
    c.ecx = c.esp;  // 0068AA84 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0068AA86 mov [esp+0x28], esp
    W32(c.ecx, c.eax);  // 0068AA8A mov [ecx], eax
    CallAt(c, 0x006767C0, 0x0068AA91);  // 0068AA8C call 0x006767C0
    c.eax = R32(0x921F4Cu);  // 0068AA91 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0068AA96 add esp, 0x04
    if (c.eax != c.ebx) {  // 0068AA9B jz 0x0068AAA2
        c.esi = c.eax + 0x4u;  // 0068AA9D lea esi, [eax+0x04]
        goto loc_0068AAA4;  // 0068AAA0 jmp 0x0068AAA4
    }
    c.esi = 0u;  // 0068AAA2 xor esi, esi
loc_0068AAA4:
    c.ecx = c.esp + 0x24u;  // 0068AAA4 lea ecx, [esp+0x24]
    Push(c, 0x814824u);  // 0068AAA8 push 0x814824
    Push(c, c.ecx);  // 0068AAAD push ecx
    CallAt(c, 0x0011D890, 0x0068AAB3);  // 0068AAAE call 0x0011D890
    c.eax = R32(c.eax);  // 0068AAB3 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0068AAB5 mov ecx, [esi]
    Push(c, c.eax);  // 0068AAB7 push eax
    Push(c, c.ecx);  // 0068AAB8 push ecx
    CallAt(c, R32(0x9221A4u), 0x0068AABF);  // 0068AAB9 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 0068AABF mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0068AAC4 add esp, 0x10
    if (c.eax != c.ebx) {  // 0068AAC9 jz 0x0068AAD0
        c.eax = c.eax + 0x4u;  // 0068AACB add eax, 0x04
        goto loc_0068AAD2;  // 0068AACE jmp 0x0068AAD2
    }
    c.eax = 0u;  // 0068AAD0 xor eax, eax
loc_0068AAD2:
    c.esi = R32(c.eax);  // 0068AAD2 mov esi, [eax]
    Push(c, 0xCu);  // 0068AAD4 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068AADC);  // 0068AAD6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068AADC add esp, 0x04
    if (c.eax != c.ebx) {  // 0068AAE1 jz 0x0068AAF5
        W32(c.eax, 0x7F5BA0u);  // 0068AAE3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6700F0u);  // 0068AAE9 mov dword ptr [eax+0x04], 0x6700F0
        W32(c.eax + 0x8u, c.esi);  // 0068AAF0 mov [eax+0x08], esi
        goto loc_0068AAF7;  // 0068AAF3 jmp 0x0068AAF7
    }
    c.eax = 0u;  // 0068AAF5 xor eax, eax
loc_0068AAF7:
    Push(c, c.ebx);  // 0068AAF7 push ebx
    Push(c, c.eax);  // 0068AAF8 push eax
    Push(c, c.esi);  // 0068AAF9 push esi
    Push(c, c.ebx);  // 0068AAFA push ebx
    Push(c, c.ebx);  // 0068AAFB push ebx
    Push(c, c.ebx);  // 0068AAFC push ebx
    CallAt(c, R32(0x92216Cu), 0x0068AB03);  // 0068AAFD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0068AB03 add esp, 0x18
    Push(c, 0x82DDA8u);  // 0068AB06 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0068AB0B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0068AB14);  // 0068AB0F call 0x0011EB50
    Push(c, 0x8157A0u);  // 0068AB14 push 0x8157A0
    c.ecx = c.esp + 0x18u;  // 0068AB19 lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t(0x7u));  // 0068AB1D mov byte ptr [esp+0x74], 0x07
    CallAt(c, 0x0011EB50, 0x0068AB27);  // 0068AB22 call 0x0011EB50
    Push(c, c.ebx);  // 0068AB27 push ebx
    Push(c, c.ebx);  // 0068AB28 push ebx
    c.edx = c.esp + 0x20u;  // 0068AB29 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0068AB2D push edx
    c.eax = c.esp + 0x20u;  // 0068AB2E lea eax, [esp+0x20]
    Push(c, c.eax);  // 0068AB32 push eax
    W8(c.esp + 0x80u, uint8_t(0x8u));  // 0068AB33 mov byte ptr [esp+0x80], 0x08
    CallAt(c, R32(0x9221CCu), 0x0068AB41);  // 0068AB3B call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068AB41 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) c.eax = c.ebx;  // 0068AB47 cmovz eax, ebx (flags of 0068AB44 cmp eax, 0xFFFFFFFF)
    c.ecx = c.esp + 0x14u;  // 0068AB4A lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 0068AB4E mov [esp+0x10], eax
    W8(c.esp + 0x70u, uint8_t(0x7u));  // 0068AB52 mov byte ptr [esp+0x70], 0x07
    CallAt(c, 0x0011D640, 0x0068AB5C);  // 0068AB57 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0068AB5C lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0068AB60 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0068AB69);  // 0068AB64 call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 0068AB69 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x8E8u);  // 0068AB6F mov eax, [ecx+0x8E8]
    c.edx = c.esp + 0x10u;  // 0068AB75 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0068AB79 push edx
    Push(c, c.eax);  // 0068AB7A push eax
    CallAt(c, R32(0x922688u), 0x0068AB81);  // 0068AB7B call [0x00922688]
    c.eax = R32(0x921F4Cu);  // 0068AB81 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8E8u);  // 0068AB86 mov ecx, [eax+0x8E8]
    Push(c, c.ebx);  // 0068AB8C push ebx
    Push(c, c.ecx);  // 0068AB8D push ecx
    CallAt(c, R32(0x922D24u), 0x0068AB94);  // 0068AB8E call [0x00922D24]
    c.edx = R32(0x921F4Cu);  // 0068AB94 mov edx, [0x00921F4C]
    W8(c.edx + 0x89Cu, uint8_t(0x1u));  // 0068AB9A mov byte ptr [edx+0x89C], 0x01
    c.eax = R32(0x921F4Cu);  // 0068ABA1 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0068ABA6 add esp, 0x10
    if (c.eax != c.ebx) {  // 0068ABAB jz 0x0068ABB2
        c.eax = c.eax + 0x4u;  // 0068ABAD add eax, 0x04
        goto loc_0068ABB4;  // 0068ABB0 jmp 0x0068ABB4
    }
    c.eax = 0u;  // 0068ABB2 xor eax, eax
loc_0068ABB4:
    c.esi = R32(c.eax);  // 0068ABB4 mov esi, [eax]
    Push(c, 0xCu);  // 0068ABB6 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068ABBE);  // 0068ABB8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068ABBE add esp, 0x04
    if (c.eax != c.ebx) {  // 0068ABC3 jz 0x0068ABD7
        W32(c.eax, 0x7F5BA0u);  // 0068ABC5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x66B5D0u);  // 0068ABCB mov dword ptr [eax+0x04], 0x66B5D0
        W32(c.eax + 0x8u, c.esi);  // 0068ABD2 mov [eax+0x08], esi
        goto loc_0068ABD9;  // 0068ABD5 jmp 0x0068ABD9
    }
    c.eax = 0u;  // 0068ABD7 xor eax, eax
loc_0068ABD9:
    Push(c, c.ebx);  // 0068ABD9 push ebx
    Push(c, c.eax);  // 0068ABDA push eax
    Push(c, c.esi);  // 0068ABDB push esi
    Push(c, c.ebx);  // 0068ABDC push ebx
    Push(c, c.ebx);  // 0068ABDD push ebx
    Push(c, c.ebx);  // 0068ABDE push ebx
    CallAt(c, R32(0x92216Cu), 0x0068ABE5);  // 0068ABDF call [0x0092216C]
    Push(c, 0x40000000u);  // 0068ABE5 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0068ABEF);  // 0068ABEA call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0068ABEF add esp, 0x1C
    Push(c, 0x80A908u);  // 0068ABF2 push 0x80A908
    c.ecx = c.esp + 0x1Cu;  // 0068ABF7 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0068AC00);  // 0068ABFB call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 0068AC00 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8E8u);  // 0068AC05 mov eax, [eax+0x8E8]
    Push(c, c.ebx);  // 0068AC0B push ebx
    Push(c, 0x3A873F32u);  // 0068AC0C push 0x3A873F32
    c.ecx = c.esp + 0x20u;  // 0068AC11 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0068AC15 push ecx
    Push(c, c.eax);  // 0068AC16 push eax
    W8(c.esp + 0x80u, uint8_t(0x9u));  // 0068AC17 mov byte ptr [esp+0x80], 0x09
    CallAt(c, R32(0x92220Cu), 0x0068AC25);  // 0068AC1F call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0068AC25 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0068AC28 lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0068AC2C mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0068AC35);  // 0068AC30 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0068AC35 mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 0068AC3C jz 0x0068AC43
        c.ecx = c.eax + 0x4u;  // 0068AC3E lea ecx, [eax+0x04]
        goto loc_0068AC45;  // 0068AC41 jmp 0x0068AC45
    }
    c.ecx = 0u;  // 0068AC43 xor ecx, ecx
loc_0068AC45:
    LoadSS(c, 0, R32(0x83EAF4u));  // 0068AC45 movss xmm0, dword ptr [0x0083EAF4]
    Push(c, c.ecx);  // 0068AC4D push ecx
    c.eax = c.esp;  // 0068AC4E mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0068AC50 mov [esp+0x28], esp
    W32(c.eax, c.xmm[0].u[0]);  // 0068AC54 movss [eax], xmm0
    c.edx = R32(c.ecx);  // 0068AC58 mov edx, [ecx]
    Push(c, c.ecx);  // 0068AC5A push ecx
    c.eax = c.esp;  // 0068AC5B mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0068AC5D mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 0068AC61 mov [eax], edx
    CallAt(c, 0x006650B0, 0x0068AC68);  // 0068AC63 call 0x006650B0
    c.esp = c.esp + 0x8u;  // 0068AC68 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0068AC6B push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0068AC70 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0068AC79);  // 0068AC74 call 0x0011EB50
    Push(c, 0x815798u);  // 0068AC79 push 0x815798
    c.ecx = c.esp + 0x1Cu;  // 0068AC7E lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0xAu));  // 0068AC82 mov byte ptr [esp+0x74], 0x0A
    CallAt(c, 0x0011EB50, 0x0068AC8C);  // 0068AC87 call 0x0011EB50
    Push(c, c.ebx);  // 0068AC8C push ebx
    Push(c, c.ebx);  // 0068AC8D push ebx
    c.eax = c.esp + 0x1Cu;  // 0068AC8E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0068AC92 push eax
    c.ecx = c.esp + 0x24u;  // 0068AC93 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0068AC97 push ecx
    W8(c.esp + 0x80u, uint8_t(0xBu));  // 0068AC98 mov byte ptr [esp+0x80], 0x0B
    CallAt(c, R32(0x9221CCu), 0x0068ACA6);  // 0068ACA0 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068ACA6 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) c.eax = c.ebx;  // 0068ACAC cmovz eax, ebx (flags of 0068ACA9 cmp eax, 0xFFFFFFFF)
    c.ecx = c.esp + 0x18u;  // 0068ACAF lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 0068ACB3 mov [esp+0x10], eax
    W8(c.esp + 0x70u, uint8_t(0xAu));  // 0068ACB7 mov byte ptr [esp+0x70], 0x0A
    CallAt(c, 0x0011D640, 0x0068ACC1);  // 0068ACBC call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0068ACC1 lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0068ACC5 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0068ACCE);  // 0068ACC9 call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 0068ACCE mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x898u);  // 0068ACD4 mov eax, [edx+0x898]
    c.ecx = c.esp + 0x10u;  // 0068ACDA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0068ACDE push ecx
    Push(c, c.eax);  // 0068ACDF push eax
    CallAt(c, R32(0x922688u), 0x0068ACE6);  // 0068ACE0 call [0x00922688]
    c.edx = R32(0x921F4Cu);  // 0068ACE6 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x898u);  // 0068ACEC mov eax, [edx+0x898]
    Push(c, c.ebx);  // 0068ACF2 push ebx
    Push(c, c.eax);  // 0068ACF3 push eax
    CallAt(c, R32(0x922D24u), 0x0068ACFA);  // 0068ACF4 call [0x00922D24]
    c.ecx = R32(0x921F4Cu);  // 0068ACFA mov ecx, [0x00921F4C]
    c.esi = R32(c.ecx + 0x898u);  // 0068AD00 mov esi, [ecx+0x898]
    Push(c, 0xCu);  // 0068AD06 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068AD0E);  // 0068AD08 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 0068AD0E add esp, 0x14
    ua = c.eax; ub = c.ebx;
    c.ebp = 0x66B7B0u;  // 0068AD13 mov ebp, 0x66B7B0
    if (ua != ub) {  // 0068AD18 jz 0x0068AD28
        W32(c.eax, 0x7F5BA0u);  // 0068AD1A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 0068AD20 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 0068AD23 mov [eax+0x08], esi
        goto loc_0068AD2A;  // 0068AD26 jmp 0x0068AD2A
    }
    c.eax = 0u;  // 0068AD28 xor eax, eax
loc_0068AD2A:
    Push(c, c.ebx);  // 0068AD2A push ebx
    Push(c, c.eax);  // 0068AD2B push eax
    Push(c, c.esi);  // 0068AD2C push esi
    Push(c, c.ebx);  // 0068AD2D push ebx
    Push(c, c.ebx);  // 0068AD2E push ebx
    Push(c, c.ebx);  // 0068AD2F push ebx
    CallAt(c, R32(0x92216Cu), 0x0068AD36);  // 0068AD30 call [0x0092216C]
    Push(c, 0x3F800000u);  // 0068AD36 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0068AD40);  // 0068AD3B call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0068AD40 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x1Cu;  // 0068AD45 add esp, 0x1C
    if (c.eax != c.ebx) {  // 0068AD4A jz 0x0068AD51
        c.eax = c.eax + 0x4u;  // 0068AD4C add eax, 0x04
        goto loc_0068AD53;  // 0068AD4F jmp 0x0068AD53
    }
    c.eax = 0u;  // 0068AD51 xor eax, eax
loc_0068AD53:
    c.eax = R32(c.eax);  // 0068AD53 mov eax, [eax]
    Push(c, 0x98D837A2u);  // 0068AD55 push 0x98D837A2
    Push(c, c.eax);  // 0068AD5A push eax
    CallAt(c, R32(0x9221A4u), 0x0068AD61);  // 0068AD5B call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0068AD61 add esp, 0x08
    Push(c, 0x815780u);  // 0068AD64 push 0x815780
    c.ecx = c.esp + 0x1Cu;  // 0068AD69 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0068AD72);  // 0068AD6D call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0068AD72 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0068AD78 mov eax, [edx+0x8E8]
    Push(c, c.ebx);  // 0068AD7E push ebx
    Push(c, 0x3A873F32u);  // 0068AD7F push 0x3A873F32
    c.ecx = c.esp + 0x20u;  // 0068AD84 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0068AD88 push ecx
    Push(c, c.eax);  // 0068AD89 push eax
    W8(c.esp + 0x80u, uint8_t(0xCu));  // 0068AD8A mov byte ptr [esp+0x80], 0x0C
    CallAt(c, R32(0x92220Cu), 0x0068AD98);  // 0068AD92 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0068AD98 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0068AD9B lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0068AD9F mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0068ADA8);  // 0068ADA3 call 0x0011D640
    LoadSS(c, 0, R32(0x83EE2Cu));  // 0068ADA8 movss xmm0, dword ptr [0x0083EE2C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0068ADB0 movss [esp+0x44], xmm0
    c.xmm[0] = X86Xmm{};  // 0068ADB6 xorps xmm0, xmm0
    c.edx = R32(c.esp + 0x44u);  // 0068ADB9 mov edx, [esp+0x44]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0068ADBD movss [esp+0x4C], xmm0
    c.ecx = R32(c.esp + 0x4Cu);  // 0068ADC3 mov ecx, [esp+0x4C]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0068ADC7 movss [esp+0x48], xmm0
    c.eax = R32(c.esp + 0x48u);  // 0068ADCD mov eax, [esp+0x48]
    W32(c.esp + 0x34u, c.ecx);  // 0068ADD1 mov [esp+0x34], ecx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0068ADD5 movss [esp+0x4C], xmm0
    c.ecx = R32(c.esp + 0x4Cu);  // 0068ADDB mov ecx, [esp+0x4C]
    W32(c.esp + 0x2Cu, c.edx);  // 0068ADDF mov [esp+0x2C], edx
    W32(c.esp + 0x30u, c.eax);  // 0068ADE3 mov [esp+0x30], eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0068ADE7 movss [esp+0x44], xmm0
    c.edx = R32(c.esp + 0x44u);  // 0068ADED mov edx, [esp+0x44]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0068ADF1 movss [esp+0x48], xmm0
    c.eax = R32(c.esp + 0x48u);  // 0068ADF7 mov eax, [esp+0x48]
    W32(c.esp + 0x40u, c.ecx);  // 0068ADFB mov [esp+0x40], ecx
    Push(c, 0x815778u);  // 0068ADFF push 0x815778
    c.ecx = c.esp + 0x1Cu;  // 0068AE04 lea ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, c.edx);  // 0068AE08 mov [esp+0x3C], edx
    W32(c.esp + 0x40u, c.eax);  // 0068AE0C mov [esp+0x40], eax
    CallAt(c, 0x0011EB50, 0x0068AE15);  // 0068AE10 call 0x0011EB50
    Push(c, c.ebx);  // 0068AE15 push ebx
    Push(c, c.ebx);  // 0068AE16 push ebx
    Push(c, c.ebx);  // 0068AE17 push ebx
    c.edx = c.esp + 0x24u;  // 0068AE18 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0068AE1C push 0xD786B4C
    Push(c, c.edx);  // 0068AE21 push edx
    W8(c.esp + 0x84u, uint8_t(0xDu));  // 0068AE22 mov byte ptr [esp+0x84], 0x0D
    CallAt(c, R32(0x9221C4u), 0x0068AE30);  // 0068AE2A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0068AE30 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0068AE33 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0068AE37 mov esi, eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0068AE39 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0068AE42);  // 0068AE3D call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0068AE42 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x840u);  // 0068AE47 mov eax, [eax+0x840]
    Push(c, c.ebx);  // 0068AE4D push ebx
    c.ecx = c.esp + 0x3Cu;  // 0068AE4E lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0068AE52 push ecx
    c.edx = c.esp + 0x34u;  // 0068AE53 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0068AE57 push edx
    Push(c, 0x922E90u);  // 0068AE58 push 0x922E90
    Push(c, c.eax);  // 0068AE5D push eax
    Push(c, c.esi);  // 0068AE5E push esi
    CallAt(c, R32(0x9224F4u), 0x0068AE65);  // 0068AE5F call [0x009224F4]
    Push(c, 0x3F800000u);  // 0068AE65 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0068AE6F);  // 0068AE6A call 0x0011E4F0
    LoadSS(c, 0, R32(0x83EE2Cu));  // 0068AE6F movss xmm0, dword ptr [0x0083EE2C]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0068AE77 movss [esp+0x60], xmm0
    c.xmm[0] = X86Xmm{};  // 0068AE7D xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x60u);  // 0068AE80 mov eax, [esp+0x60]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0068AE84 movss [esp+0x64], xmm0
    c.ecx = R32(c.esp + 0x64u);  // 0068AE8A mov ecx, [esp+0x64]
    c.esp = c.esp + 0x1Cu;  // 0068AE8E add esp, 0x1C
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0068AE91 movss [esp+0x4C], xmm0
    W32(c.esp + 0x2Cu, c.eax);  // 0068AE97 mov [esp+0x2C], eax
    c.edx = R32(c.esp + 0x4Cu);  // 0068AE9B mov edx, [esp+0x4C]
    W32(c.esp + 0x30u, c.ecx);  // 0068AE9F mov [esp+0x30], ecx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0068AEA3 movss [esp+0x48], xmm0
    c.ecx = R32(c.esp + 0x48u);  // 0068AEA9 mov ecx, [esp+0x48]
    W32(c.esp + 0x34u, c.edx);  // 0068AEAD mov [esp+0x34], edx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0068AEB1 movss [esp+0x44], xmm0
    c.eax = R32(c.esp + 0x44u);  // 0068AEB7 mov eax, [esp+0x44]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0068AEBB movss [esp+0x4C], xmm0
    c.edx = R32(c.esp + 0x4Cu);  // 0068AEC1 mov edx, [esp+0x4C]
    W32(c.esp + 0x3Cu, c.ecx);  // 0068AEC5 mov [esp+0x3C], ecx
    Push(c, 0x81575Cu);  // 0068AEC9 push 0x81575C
    c.ecx = c.esp + 0x1Cu;  // 0068AECE lea ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, c.eax);  // 0068AED2 mov [esp+0x3C], eax
    W32(c.esp + 0x44u, c.edx);  // 0068AED6 mov [esp+0x44], edx
    CallAt(c, 0x0011EB50, 0x0068AEDF);  // 0068AEDA call 0x0011EB50
    Push(c, c.ebx);  // 0068AEDF push ebx
    Push(c, c.ebx);  // 0068AEE0 push ebx
    Push(c, c.ebx);  // 0068AEE1 push ebx
    c.eax = c.esp + 0x24u;  // 0068AEE2 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0068AEE6 push 0xD786B4C
    Push(c, c.eax);  // 0068AEEB push eax
    W8(c.esp + 0x84u, uint8_t(0xEu));  // 0068AEEC mov byte ptr [esp+0x84], 0x0E
    CallAt(c, R32(0x9221C4u), 0x0068AEFA);  // 0068AEF4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0068AEFA add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0068AEFD lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0068AF01 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0068AF0A);  // 0068AF05 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0068AF0A mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 0068AF11 jz 0x0068AF18
        c.eax = c.eax + 0x4u;  // 0068AF13 add eax, 0x04
        goto loc_0068AF1A;  // 0068AF16 jmp 0x0068AF1A
    }
    c.eax = 0u;  // 0068AF18 xor eax, eax
loc_0068AF1A:
    c.edx = R32(c.eax);  // 0068AF1A mov edx, [eax]
    Push(c, c.ecx);  // 0068AF1C push ecx
    c.ecx = c.esp;  // 0068AF1D mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0068AF1F mov [esp+0x28], esp
    W32(c.ecx, c.edx);  // 0068AF23 mov [ecx], edx
    CallAt(c, 0x00665130, 0x0068AF2A);  // 0068AF25 call 0x00665130
    LoadSS(c, 0, R32(0x83F124u));  // 0068AF2A movss xmm0, dword ptr [0x0083F124]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0068AF32 movss [esp+0x18], xmm0
loc_0068AF38:
    c.eax = R32(c.esp + 0x18u);  // 0068AF38 mov eax, [esp+0x18]
    c.xmm[1] = X86Xmm{};  // 0068AF3C xorps xmm1, xmm1
    W32(c.esp + 0x28u, c.eax);  // 0068AF3F mov [esp+0x28], eax
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0068AF43 movss xmm0, dword ptr [esp+0x28]
    c.esp = c.esp + 0x4u;  // 0068AF49 add esp, 0x04
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 0068AF4F jbe 0x0068AF58
        c.eax = 0x1u;  // 0068AF51 mov eax, 0x01
        goto loc_0068AF5A;  // 0068AF56 jmp 0x0068AF5A
    }
    c.eax = 0u;  // 0068AF58 xor eax, eax
loc_0068AF5A:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0068AF5A cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 0068AF61 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0068AF65 jnp 0x0068B0EF
        Push(c, 0x815750u);  // 0068AF6B push 0x815750
        c.ecx = c.esp + 0x1Cu;  // 0068AF70 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x0068AF79);  // 0068AF74 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0068AF79 xorps xmm0, xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0068AF7C movss [esp+0x44], xmm0
        c.ecx = R32(c.esp + 0x44u);  // 0068AF82 mov ecx, [esp+0x44]
        Push(c, c.ebx);  // 0068AF86 push ebx
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0068AF87 movss [esp+0x4C], xmm0
        c.edx = R32(c.esp + 0x4Cu);  // 0068AF8D mov edx, [esp+0x4C]
        LoadSS(c, 0, R32(0x83EB20u));  // 0068AF91 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esp + 0x54u, c.ecx);  // 0068AF99 mov [esp+0x54], ecx
        Push(c, c.ebx);  // 0068AF9D push ebx
        c.ecx = c.esp + 0x58u;  // 0068AF9E lea ecx, [esp+0x58]
        W32(c.esp + 0x5Cu, c.edx);  // 0068AFA2 mov [esp+0x5C], edx
        Push(c, c.ecx);  // 0068AFA6 push ecx
        c.edx = c.esp + 0x24u;  // 0068AFA7 lea edx, [esp+0x24]
        W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0068AFAB movss [esp+0x58], xmm0
        c.eax = R32(c.esp + 0x58u);  // 0068AFB1 mov eax, [esp+0x58]
        Push(c, c.edx);  // 0068AFB5 push edx
        Push(c, c.esi);  // 0068AFB6 push esi
        W8(c.esp + 0x84u, uint8_t(0xFu));  // 0068AFB7 mov byte ptr [esp+0x84], 0x0F
        W32(c.esp + 0x6Cu, c.eax);  // 0068AFBF mov [esp+0x6C], eax
        CallAt(c, R32(0x9221E0u), 0x0068AFC9);  // 0068AFC3 call [0x009221E0]
        c.esp = c.esp + 0x14u;  // 0068AFC9 add esp, 0x14
        c.ecx = c.esp + 0x18u;  // 0068AFCC lea ecx, [esp+0x18]
        W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0068AFD0 mov byte ptr [esp+0x70], bl
        CallAt(c, 0x0011D640, 0x0068AFD9);  // 0068AFD4 call 0x0011D640
        Push(c, 0x815740u);  // 0068AFD9 push 0x815740
        c.ecx = c.esp + 0x20u;  // 0068AFDE lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x0068AFE7);  // 0068AFE2 call 0x0011EB50
        Push(c, c.ebx);  // 0068AFE7 push ebx
        Push(c, c.ebx);  // 0068AFE8 push ebx
        Push(c, c.ebx);  // 0068AFE9 push ebx
        c.eax = c.esp + 0x28u;  // 0068AFEA lea eax, [esp+0x28]
        Push(c, c.eax);  // 0068AFEE push eax
        Push(c, c.esi);  // 0068AFEF push esi
        W8(c.esp + 0x84u, uint8_t(0x10u));  // 0068AFF0 mov byte ptr [esp+0x84], 0x10
        CallAt(c, R32(0x9221DCu), 0x0068AFFE);  // 0068AFF8 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 0068AFFE add esp, 0x14
        c.ecx = c.esp + 0x1Cu;  // 0068B001 lea ecx, [esp+0x1C]
        W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0068B005 mov byte ptr [esp+0x70], bl
        CallAt(c, 0x0011D640, 0x0068B00E);  // 0068B009 call 0x0011D640
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 0068B00E movss xmm0, dword ptr [esp+0x14]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ED2Cu);  // 0068B014 subss xmm0, [0x0083ED2C]
        Push(c, c.ecx);  // 0068B01C push ecx
        c.ecx = R32(0x921F4Cu);  // 0068B01D mov ecx, [0x00921F4C]
        c.edx = R32(c.ecx + 0x968u);  // 0068B023 mov edx, [ecx+0x968]
        c.eax = c.esp;  // 0068B029 mov eax, esp
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0068B02B movss [esp+0x18], xmm0
        W32(c.eax, c.edx);  // 0068B031 mov [eax], edx
        CallAt(c, 0x00193310, 0x0068B038);  // 0068B033 call 0x00193310
        c.xmm[0] = X86Xmm{};  // 0068B038 xorps xmm0, xmm0
        W32(c.eax, c.xmm[0].u[0]);  // 0068B03B movss [eax], xmm0
        c.ecx = R32(0x921F4Cu);  // 0068B03F mov ecx, [0x00921F4C]
        c.edx = R32(c.ecx + 0x968u);  // 0068B045 mov edx, [ecx+0x968]
        c.eax = c.esp;  // 0068B04B mov eax, esp
        W32(c.eax, c.edx);  // 0068B04D mov [eax], edx
        CallAt(c, 0x00194630, 0x0068B054);  // 0068B04F call 0x00194630
        c.xmm[0] = X86Xmm{};  // 0068B054 xorps xmm0, xmm0
        W32(c.eax, c.xmm[0].u[0]);  // 0068B057 movss [eax], xmm0
        c.ecx = R32(0x921F4Cu);  // 0068B05B mov ecx, [0x00921F4C]
        c.edx = R32(c.ecx + 0x968u);  // 0068B061 mov edx, [ecx+0x968]
        c.eax = c.esp;  // 0068B067 mov eax, esp
        W32(c.eax, c.edx);  // 0068B069 mov [eax], edx
        CallAt(c, 0x0018FB10, 0x0068B070);  // 0068B06B call 0x0018FB10
        LoadSS(c, 0, R32(0x83EB24u));  // 0068B070 movss xmm0, dword ptr [0x0083EB24]
        W32(c.eax, c.xmm[0].u[0]);  // 0068B078 movss [eax], xmm0
        c.ecx = R32(0x921F4Cu);  // 0068B07C mov ecx, [0x00921F4C]
        c.edx = R32(c.ecx + 0x968u);  // 0068B082 mov edx, [ecx+0x968]
        c.eax = c.esp;  // 0068B088 mov eax, esp
        W32(c.eax, c.edx);  // 0068B08A mov [eax], edx
        CallAt(c, 0x001904F0, 0x0068B091);  // 0068B08C call 0x001904F0
        LoadSS(c, 0, R32(0x83EB24u));  // 0068B091 movss xmm0, dword ptr [0x0083EB24]
        c.esp = c.esp + 0x4u;  // 0068B099 add esp, 0x04
        Push(c, 0x813A54u);  // 0068B09C push 0x813A54
        c.ecx = c.esp + 0x24u;  // 0068B0A1 lea ecx, [esp+0x24]
        W32(c.eax, c.xmm[0].u[0]);  // 0068B0A5 movss [eax], xmm0
        CallAt(c, 0x0011EB50, 0x0068B0AE);  // 0068B0A9 call 0x0011EB50
        c.eax = R32(0x921F4Cu);  // 0068B0AE mov eax, [0x00921F4C]
        c.eax = R32(c.eax + 0x968u);  // 0068B0B3 mov eax, [eax+0x968]
        Push(c, c.ebx);  // 0068B0B9 push ebx
        Push(c, c.ebx);  // 0068B0BA push ebx
        Push(c, c.ebx);  // 0068B0BB push ebx
        c.ecx = c.esp + 0x2Cu;  // 0068B0BC lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0068B0C0 push ecx
        Push(c, c.eax);  // 0068B0C1 push eax
        W8(c.esp + 0x84u, uint8_t(0x11u));  // 0068B0C2 mov byte ptr [esp+0x84], 0x11
        CallAt(c, R32(0x9221DCu), 0x0068B0D0);  // 0068B0CA call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 0068B0D0 add esp, 0x14
        c.ecx = c.esp + 0x20u;  // 0068B0D3 lea ecx, [esp+0x20]
        W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0068B0D7 mov byte ptr [esp+0x70], bl
        CallAt(c, 0x0011D640, 0x0068B0E0);  // 0068B0DB call 0x0011D640
        Push(c, 0x3E19999Au);  // 0068B0E0 push 0x3E19999A
        CallAt(c, 0x0011E4F0, 0x0068B0EA);  // 0068B0E5 call 0x0011E4F0
        goto loc_0068AF38;  // 0068B0EA jmp 0x0068AF38
    }
    Push(c, c.esi);  // 0068B0EF push esi
    CallAt(c, R32(0x92250Cu), 0x0068B0F6);  // 0068B0F0 call [0x0092250C]
    c.esp = c.esp + 0x4u;  // 0068B0F6 add esp, 0x04
    Push(c, 0x82DDA8u);  // 0068B0F9 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0068B0FE lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0068B107);  // 0068B102 call 0x0011EB50
    Push(c, 0x815738u);  // 0068B107 push 0x815738
    c.ecx = c.esp + 0x24u;  // 0068B10C lea ecx, [esp+0x24]
    W8(c.esp + 0x74u, uint8_t(0x12u));  // 0068B110 mov byte ptr [esp+0x74], 0x12
    CallAt(c, 0x0011EB50, 0x0068B11A);  // 0068B115 call 0x0011EB50
    Push(c, c.ebx);  // 0068B11A push ebx
    Push(c, c.ebx);  // 0068B11B push ebx
    c.edx = c.esp + 0x24u;  // 0068B11C lea edx, [esp+0x24]
    Push(c, c.edx);  // 0068B120 push edx
    c.eax = c.esp + 0x2Cu;  // 0068B121 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0068B125 push eax
    W8(c.esp + 0x80u, uint8_t(0x13u));  // 0068B126 mov byte ptr [esp+0x80], 0x13
    CallAt(c, R32(0x9221CCu), 0x0068B134);  // 0068B12E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068B134 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) c.eax = c.ebx;  // 0068B13A cmovz eax, ebx (flags of 0068B137 cmp eax, 0xFFFFFFFF)
    c.ecx = c.esp + 0x20u;  // 0068B13D lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, c.eax);  // 0068B141 mov [esp+0x10], eax
    W8(c.esp + 0x70u, uint8_t(0x12u));  // 0068B145 mov byte ptr [esp+0x70], 0x12
    CallAt(c, 0x0011D640, 0x0068B14F);  // 0068B14A call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0068B14F lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0068B153 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0068B15C);  // 0068B157 call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 0068B15C mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x854u);  // 0068B162 mov eax, [ecx+0x854]
    c.edx = c.esp + 0x10u;  // 0068B168 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0068B16C push edx
    Push(c, c.eax);  // 0068B16D push eax
    CallAt(c, R32(0x922688u), 0x0068B174);  // 0068B16E call [0x00922688]
    c.eax = R32(0x921F4Cu);  // 0068B174 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x854u);  // 0068B179 mov ecx, [eax+0x854]
    Push(c, c.ebx);  // 0068B17F push ebx
    Push(c, c.ecx);  // 0068B180 push ecx
    CallAt(c, R32(0x922D24u), 0x0068B187);  // 0068B181 call [0x00922D24]
    c.edx = R32(0x921F4Cu);  // 0068B187 mov edx, [0x00921F4C]
    c.esi = R32(c.edx + 0x854u);  // 0068B18D mov esi, [edx+0x854]
    Push(c, 0xCu);  // 0068B193 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068B19B);  // 0068B195 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 0068B19B add esp, 0x14
    if (c.eax != c.ebx) {  // 0068B1A0 jz 0x0068B1B0
        W32(c.eax, 0x7F5BA0u);  // 0068B1A2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 0068B1A8 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 0068B1AB mov [eax+0x08], esi
        goto loc_0068B1B2;  // 0068B1AE jmp 0x0068B1B2
    }
    c.eax = 0u;  // 0068B1B0 xor eax, eax
loc_0068B1B2:
    Push(c, c.ebx);  // 0068B1B2 push ebx
    Push(c, c.eax);  // 0068B1B3 push eax
    Push(c, c.esi);  // 0068B1B4 push esi
    Push(c, c.ebx);  // 0068B1B5 push ebx
    Push(c, c.ebx);  // 0068B1B6 push ebx
    Push(c, c.ebx);  // 0068B1B7 push ebx
    CallAt(c, R32(0x92216Cu), 0x0068B1BE);  // 0068B1B8 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 0068B1BE mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x884u)));  // 0068B1C3 mov cl, byte ptr [eax+0x884]
    c.esp = c.esp + 0x18u;  // 0068B1C9 add esp, 0x18
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) {  // 0068B1CE jnz 0x0068B1EA
        c.eax = R32(c.eax + 0x4u);  // 0068B1D0 mov eax, [eax+0x04]
        c.ecx = 0x173E5E95u;  // 0068B1D3 mov ecx, 0x173E5E95
        Push(c, c.ecx);  // 0068B1D8 push ecx
        Push(c, c.ecx);  // 0068B1D9 push ecx
        c.ecx = c.esp;  // 0068B1DA mov ecx, esp
        W32(c.esp + 0x2Cu, c.esp);  // 0068B1DC mov [esp+0x2C], esp
        W32(c.ecx, c.eax);  // 0068B1E0 mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0068B1E7);  // 0068B1E2 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0068B1E7 add esp, 0x08
    }
    Push(c, 0x815724u);  // 0068B1EA push 0x815724
    c.ecx = c.esp + 0x24u;  // 0068B1EF lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0068B1F8);  // 0068B1F3 call 0x0011EB50
    Push(c, c.ebx);  // 0068B1F8 push ebx
    Push(c, c.ebx);  // 0068B1F9 push ebx
    Push(c, c.ebx);  // 0068B1FA push ebx
    c.ecx = c.esp + 0x2Cu;  // 0068B1FB lea ecx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 0068B1FF push 0xD786B4C
    Push(c, c.ecx);  // 0068B204 push ecx
    W8(c.esp + 0x84u, uint8_t(0x14u));  // 0068B205 mov byte ptr [esp+0x84], 0x14
    CallAt(c, R32(0x9221C4u), 0x0068B213);  // 0068B20D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0068B213 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 0068B216 lea ecx, [esp+0x20]
    c.esi = c.eax;  // 0068B21A mov esi, eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0068B21C mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0068B225);  // 0068B220 call 0x0011D640
    Push(c, c.ebx);  // 0068B225 push ebx
    Push(c, c.esi);  // 0068B226 push esi
    CallAt(c, R32(0x922520u), 0x0068B22D);  // 0068B227 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0068B22D add esp, 0x08
    Push(c, 0x8157D4u);  // 0068B230 push 0x8157D4
    c.ecx = c.esp + 0x24u;  // 0068B235 lea ecx, [esp+0x24]
    c.esi = c.eax;  // 0068B239 mov esi, eax
    CallAt(c, 0x0011EB50, 0x0068B240);  // 0068B23B call 0x0011EB50
    Push(c, c.ecx);  // 0068B240 push ecx
    c.edx = c.esp + 0x24u;  // 0068B241 lea edx, [esp+0x24]
    c.ecx = c.esp;  // 0068B245 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0068B247 mov [esp+0x28], esp
    Push(c, c.edx);  // 0068B24B push edx
    W8(c.esp + 0x78u, uint8_t(0x15u));  // 0068B24C mov byte ptr [esp+0x78], 0x15
    CallAt(c, 0x0011D5E0, 0x0068B256);  // 0068B251 call 0x0011D5E0
    Push(c, c.esi);  // 0068B256 push esi
    CallAt(c, R32(0x922C1Cu), 0x0068B25D);  // 0068B257 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0068B25D add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0068B260 lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0068B264 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0068B26D);  // 0068B268 call 0x0011D640
    Push(c, 0xCu);  // 0068B26D push 0x0C
    CallAt(c, R32(0x922928u), 0x0068B275);  // 0068B26F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068B275 add esp, 0x04
    if (c.eax != c.ebx) {  // 0068B27A jz 0x0068B28E
        W32(c.eax, 0x7F5BA0u);  // 0068B27C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 0068B282 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.esi);  // 0068B289 mov [eax+0x08], esi
        goto loc_0068B290;  // 0068B28C jmp 0x0068B290
    }
    c.eax = 0u;  // 0068B28E xor eax, eax
loc_0068B290:
    Push(c, c.ebx);  // 0068B290 push ebx
    Push(c, c.eax);  // 0068B291 push eax
    Push(c, c.esi);  // 0068B292 push esi
    Push(c, c.ebx);  // 0068B293 push ebx
    Push(c, c.ebx);  // 0068B294 push ebx
    Push(c, c.ebx);  // 0068B295 push ebx
    CallAt(c, R32(0x92216Cu), 0x0068B29C);  // 0068B296 call [0x0092216C]
    Push(c, c.ebx);  // 0068B29C push ebx
    Push(c, c.esi);  // 0068B29D push esi
    CallAt(c, R32(0x922D14u), 0x0068B2A4);  // 0068B29E call [0x00922D14]
    c.ecx = R32(0x921F4Cu);  // 0068B2A4 mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x20u;  // 0068B2AA add esp, 0x20
    if (c.ecx != c.ebx) {  // 0068B2AF jz 0x0068B2B6
        c.ecx = c.ecx + 0x4u;  // 0068B2B1 add ecx, 0x04
        goto loc_0068B2B8;  // 0068B2B4 jmp 0x0068B2B8
    }
    c.ecx = 0u;  // 0068B2B6 xor ecx, ecx
loc_0068B2B8:
    c.eax = 0x42540B79u;  // 0068B2B8 mov eax, 0x42540B79
    Push(c, c.eax);  // 0068B2BD push eax
    Push(c, c.ecx);  // 0068B2BE push ecx
    c.ecx = R32(c.ecx);  // 0068B2BF mov ecx, [ecx]
    c.eax = c.esp;  // 0068B2C1 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0068B2C3 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0068B2C7 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0068B2CE);  // 0068B2C9 call 0x0011E570
    c.edx = c.esp + 0x2Cu;  // 0068B2CE lea edx, [esp+0x2C]
    Push(c, 0x7F64F4u);  // 0068B2D2 push 0x7F64F4
    Push(c, c.edx);  // 0068B2D7 push edx
    CallAt(c, 0x0011D890, 0x0068B2DD);  // 0068B2D8 call 0x0011D890
    c.eax = R32(c.eax);  // 0068B2DD mov eax, [eax]
    Push(c, c.eax);  // 0068B2DF push eax
    Push(c, c.edi);  // 0068B2E0 push edi
    CallAt(c, R32(0x9221A4u), 0x0068B2E7);  // 0068B2E1 call [0x009221A4]
    c.eax = c.esp + 0x3Cu;  // 0068B2E7 lea eax, [esp+0x3C]
    Push(c, 0x7F64F4u);  // 0068B2EB push 0x7F64F4
    Push(c, c.eax);  // 0068B2F0 push eax
    CallAt(c, 0x0011D890, 0x0068B2F6);  // 0068B2F1 call 0x0011D890
    c.eax = R32(c.eax);  // 0068B2F6 mov eax, [eax]
    Push(c, c.eax);  // 0068B2F8 push eax
    Push(c, c.esi);  // 0068B2F9 push esi
    CallAt(c, R32(0x9221A4u), 0x0068B300);  // 0068B2FA call [0x009221A4]
    Push(c, 0x1u);  // 0068B300 push 0x01
    Push(c, c.edi);  // 0068B302 push edi
    CallAt(c, R32(0x92255Cu), 0x0068B309);  // 0068B303 call [0x0092255C]
    c.eax = R32(0x921F4Cu);  // 0068B309 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x30u;  // 0068B30E add esp, 0x30
    if (c.eax != c.ebx) {  // 0068B313 jz 0x0068B31A
        c.eax = c.eax + 0x4u;  // 0068B315 add eax, 0x04
        goto loc_0068B31C;  // 0068B318 jmp 0x0068B31C
    }
    c.eax = 0u;  // 0068B31A xor eax, eax
loc_0068B31C:
    Push(c, c.ecx);  // 0068B31C push ecx
    c.ecx = c.esp;  // 0068B31D mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0068B31F mov [esp+0x28], esp
    W32(c.ecx, 0x8u);  // 0068B323 mov dword ptr [ecx], 0x08
    c.edx = R32(c.eax);  // 0068B329 mov edx, [eax]
    Push(c, c.ecx);  // 0068B32B push ecx
    c.ecx = c.esp;  // 0068B32C mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0068B32E mov [esp+0x2C], esp
    W32(c.ecx, c.edx);  // 0068B332 mov [ecx], edx
    CallAt(c, 0x001A9BF0, 0x0068B339);  // 0068B334 call 0x001A9BF0
    c.eax = R32(0x921F4Cu);  // 0068B339 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0068B33E add esp, 0x08
    if (c.eax != c.ebx) {  // 0068B343 jz 0x0068B34A
        c.eax = c.eax + 0x4u;  // 0068B345 add eax, 0x04
        goto loc_0068B34C;  // 0068B348 jmp 0x0068B34C
    }
    c.eax = 0u;  // 0068B34A xor eax, eax
loc_0068B34C:
    c.ebp = R32(c.eax);  // 0068B34C mov ebp, [eax]
    Push(c, 0xCu);  // 0068B34E push 0x0C
    CallAt(c, R32(0x922928u), 0x0068B356);  // 0068B350 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068B356 add esp, 0x04
    if (c.eax != c.ebx) {  // 0068B35B jz 0x0068B36F
        W32(c.eax, 0x7F5BA0u);  // 0068B35D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x670770u);  // 0068B363 mov dword ptr [eax+0x04], 0x670770
        W32(c.eax + 0x8u, c.ebp);  // 0068B36A mov [eax+0x08], ebp
        goto loc_0068B371;  // 0068B36D jmp 0x0068B371
    }
    c.eax = 0u;  // 0068B36F xor eax, eax
loc_0068B371:
    Push(c, c.ebx);  // 0068B371 push ebx
    Push(c, c.eax);  // 0068B372 push eax
    Push(c, c.ebp);  // 0068B373 push ebp
    Push(c, c.ebx);  // 0068B374 push ebx
    Push(c, c.ebx);  // 0068B375 push ebx
    Push(c, c.ebx);  // 0068B376 push ebx
    CallAt(c, R32(0x92216Cu), 0x0068B37D);  // 0068B377 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 0068B37D mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0068B382 add esp, 0x18
    if (c.eax != c.ebx) {  // 0068B387 jz 0x0068B38E
        c.ebp = c.eax + 0x4u;  // 0068B389 lea ebp, [eax+0x04]
        goto loc_0068B390;  // 0068B38C jmp 0x0068B390
    }
    c.ebp = 0u;  // 0068B38E xor ebp, ebp
loc_0068B390:
    Push(c, c.ecx);  // 0068B390 push ecx
    c.ecx = c.esp;  // 0068B391 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0068B393 mov [esp+0x28], esp
    Push(c, 0x813D98u);  // 0068B397 push 0x813D98
    CallAt(c, 0x0011EB50, 0x0068B3A1);  // 0068B39C call 0x0011EB50
    Push(c, c.ecx);  // 0068B3A1 push ecx
    W32(c.esp + 0x28u, c.esp);  // 0068B3A2 mov [esp+0x28], esp
    c.eax = c.esp;  // 0068B3A6 mov eax, esp
    Push(c, c.ecx);  // 0068B3A8 push ecx
    c.ecx = c.esp;  // 0068B3A9 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0068B3AB mov [esp+0x2C], esp
    Push(c, 0x8157D4u);  // 0068B3AF push 0x8157D4
    W8(c.esp + 0x80u, uint8_t(0x16u));  // 0068B3B4 mov byte ptr [esp+0x80], 0x16
    W32(c.eax, 0x2u);  // 0068B3BC mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0068B3C7);  // 0068B3C2 call 0x0011EB50
    Push(c, c.ecx);  // 0068B3C7 push ecx
    c.ecx = R32(c.ebp);  // 0068B3C8 mov ecx, [ebp]
    c.eax = c.esp;  // 0068B3CB mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0068B3CD mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0068B3D1 mov [eax], ecx
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 0068B3D3 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0067A560, 0x0068B3DF);  // 0068B3DA call 0x0067A560
    Push(c, c.edi);  // 0068B3DF push edi
    CallAt(c, R32(0x922210u), 0x0068B3E6);  // 0068B3E0 call [0x00922210]
    c.esp = c.esp + 0x14u;  // 0068B3E6 add esp, 0x14
    if (c.eax != 0) {  // 0068B3EB jz 0x0068B435
        c.edx = R32(0x921F4Cu);  // 0068B3ED mov edx, [0x00921F4C]
        c.eax = R32(c.edx + 0x7F8u);  // 0068B3F3 mov eax, [edx+0x7F8]
        Push(c, c.eax);  // 0068B3F9 push eax
        Push(c, c.edi);  // 0068B3FA push edi
        CallAt(c, R32(0x92268Cu), 0x0068B401);  // 0068B3FB call [0x0092268C]
        c.ecx = R32(0x921F4Cu);  // 0068B401 mov ecx, [0x00921F4C]
        c.edx = R32(c.ecx + 0x7F8u);  // 0068B407 mov edx, [ecx+0x7F8]
        c.esp = c.esp + 0x4u;  // 0068B40D add esp, 0x04
        c.eax = c.esp;  // 0068B410 mov eax, esp
        Push(c, c.edi);  // 0068B412 push edi
        W32(c.eax, c.edx);  // 0068B413 mov [eax], edx
        CallAt(c, R32(0x922D74u), 0x0068B41B);  // 0068B415 call [0x00922D74]
        Push(c, c.ebx);  // 0068B41B push ebx
        Push(c, c.edi);  // 0068B41C push edi
        CallAt(c, R32(0x922E0Cu), 0x0068B423);  // 0068B41D call [0x00922E0C]
        Push(c, c.ebx);  // 0068B423 push ebx
        Push(c, c.edi);  // 0068B424 push edi
        CallAt(c, R32(0x922D14u), 0x0068B42B);  // 0068B425 call [0x00922D14]
        Push(c, c.edi);  // 0068B42B push edi
        CallAt(c, R32(0x922730u), 0x0068B432);  // 0068B42C call [0x00922730]
        c.esp = c.esp + 0x1Cu;  // 0068B432 add esp, 0x1C
    }
    Push(c, c.esi);  // 0068B435 push esi
    CallAt(c, R32(0x922210u), 0x0068B43C);  // 0068B436 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0068B43C add esp, 0x04
    if (c.eax != 0) {  // 0068B441 jz 0x0068B459
        c.eax = R32(0x921F4Cu);  // 0068B443 mov eax, [0x00921F4C]
        c.eax = R32(c.eax + 0x7F8u);  // 0068B448 mov eax, [eax+0x7F8]
        Push(c, c.eax);  // 0068B44E push eax
        Push(c, c.esi);  // 0068B44F push esi
        CallAt(c, R32(0x92268Cu), 0x0068B456);  // 0068B450 call [0x0092268C]
        c.esp = c.esp + 0x8u;  // 0068B456 add esp, 0x08
    }
    c.eax = R32(0x921F4Cu);  // 0068B459 mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 0068B460 jz 0x0068B467
        c.eax = c.eax + 0x4u;  // 0068B462 add eax, 0x04
        goto loc_0068B469;  // 0068B465 jmp 0x0068B469
    }
    c.eax = 0u;  // 0068B467 xor eax, eax
loc_0068B469:
    c.eax = R32(c.eax);  // 0068B469 mov eax, [eax]
    Push(c, 0x7383A8FCu);  // 0068B46B push 0x7383A8FC
    Push(c, c.eax);  // 0068B470 push eax
    CallAt(c, R32(0x9221A4u), 0x0068B477);  // 0068B471 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 0068B477 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0068B47C add esp, 0x08
    if (c.eax != c.ebx) {  // 0068B481 jz 0x0068B488
        c.esi = c.eax + 0x4u;  // 0068B483 lea esi, [eax+0x04]
        goto loc_0068B48A;  // 0068B486 jmp 0x0068B48A
    }
    c.esi = 0u;  // 0068B488 xor esi, esi
loc_0068B48A:
    Push(c, c.ecx);  // 0068B48A push ecx
    c.ecx = c.esp;  // 0068B48B mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0068B48D mov [esp+0x28], esp
    Push(c, 0x813D98u);  // 0068B491 push 0x813D98
    CallAt(c, 0x0011EB50, 0x0068B49B);  // 0068B496 call 0x0011EB50
    Push(c, c.ecx);  // 0068B49B push ecx
    W32(c.esp + 0x28u, c.esp);  // 0068B49C mov [esp+0x28], esp
    c.eax = c.esp;  // 0068B4A0 mov eax, esp
    Push(c, c.ecx);  // 0068B4A2 push ecx
    c.ecx = c.esp;  // 0068B4A3 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0068B4A5 mov [esp+0x2C], esp
    Push(c, 0x8157D4u);  // 0068B4A9 push 0x8157D4
    W8(c.esp + 0x80u, uint8_t(0x17u));  // 0068B4AE mov byte ptr [esp+0x80], 0x17
    W32(c.eax, 0x1u);  // 0068B4B6 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0068B4C1);  // 0068B4BC call 0x0011EB50
    Push(c, c.ecx);  // 0068B4C1 push ecx
    c.ecx = R32(c.esi);  // 0068B4C2 mov ecx, [esi]
    c.eax = c.esp;  // 0068B4C4 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0068B4C6 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0068B4CA mov [eax], ecx
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 0068B4CC mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0067A560, 0x0068B4D8);  // 0068B4D3 call 0x0067A560
    c.edx = R32(0x921F4Cu);  // 0068B4D8 mov edx, [0x00921F4C]
    W8(c.edx + 0x8D9u, uint8_t(0x1u));  // 0068B4DE mov byte ptr [edx+0x8D9], 0x01
    c.eax = R32(0x921F4Cu);  // 0068B4E5 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0068B4EA add esp, 0x10
    if (c.eax != c.ebx) {  // 0068B4EF jz 0x0068B4F6
        c.eax = c.eax + 0x4u;  // 0068B4F1 add eax, 0x04
        goto loc_0068B4F8;  // 0068B4F4 jmp 0x0068B4F8
    }
    c.eax = 0u;  // 0068B4F6 xor eax, eax
loc_0068B4F8:
    c.eax = R32(c.eax);  // 0068B4F8 mov eax, [eax]
    Push(c, 0xCE7546E0u);  // 0068B4FA push 0xCE7546E0
    Push(c, c.eax);  // 0068B4FF push eax
    CallAt(c, R32(0x9221A4u), 0x0068B506);  // 0068B500 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 0068B506 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0068B50B add esp, 0x08
    if (c.eax != c.ebx) {  // 0068B510 jz 0x0068B517
        c.eax = c.eax + 0x4u;  // 0068B512 add eax, 0x04
        goto loc_0068B519;  // 0068B515 jmp 0x0068B519
    }
    c.eax = 0u;  // 0068B517 xor eax, eax
loc_0068B519:
    c.esi = R32(c.eax);  // 0068B519 mov esi, [eax]
    Push(c, 0xCu);  // 0068B51B push 0x0C
    CallAt(c, R32(0x922928u), 0x0068B523);  // 0068B51D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068B523 add esp, 0x04
    if (c.eax != c.ebx) {  // 0068B528 jz 0x0068B53C
        W32(c.eax, 0x7F5BA0u);  // 0068B52A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x66C130u);  // 0068B530 mov dword ptr [eax+0x04], 0x66C130
        W32(c.eax + 0x8u, c.esi);  // 0068B537 mov [eax+0x08], esi
        goto loc_0068B53E;  // 0068B53A jmp 0x0068B53E
    }
    c.eax = 0u;  // 0068B53C xor eax, eax
loc_0068B53E:
    Push(c, c.ebx);  // 0068B53E push ebx
    Push(c, c.eax);  // 0068B53F push eax
    Push(c, c.esi);  // 0068B540 push esi
    Push(c, c.ebx);  // 0068B541 push ebx
    Push(c, c.ebx);  // 0068B542 push ebx
    Push(c, c.ebx);  // 0068B543 push ebx
    CallAt(c, R32(0x92216Cu), 0x0068B54A);  // 0068B544 call [0x0092216C]
    Push(c, 0x3DCCCCCDu);  // 0068B54A push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0068B554);  // 0068B54F call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0068B554 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x1Cu;  // 0068B559 add esp, 0x1C
    if (c.eax != c.ebx) {  // 0068B55E jz 0x0068B565
        c.esi = c.eax + 0x4u;  // 0068B560 lea esi, [eax+0x04]
        goto loc_0068B567;  // 0068B563 jmp 0x0068B567
    }
    c.esi = 0u;  // 0068B565 xor esi, esi
loc_0068B567:
    Push(c, c.ecx);  // 0068B567 push ecx
    c.ecx = c.esp;  // 0068B568 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0068B56A mov [esp+0x28], esp
    Push(c, 0x813D70u);  // 0068B56E push 0x813D70
    CallAt(c, 0x0011EB50, 0x0068B578);  // 0068B573 call 0x0011EB50
    Push(c, c.ecx);  // 0068B578 push ecx
    W32(c.esp + 0x28u, c.esp);  // 0068B579 mov [esp+0x28], esp
    c.eax = c.esp;  // 0068B57D mov eax, esp
    Push(c, c.ecx);  // 0068B57F push ecx
    c.ecx = c.esp;  // 0068B580 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0068B582 mov [esp+0x2C], esp
    Push(c, 0x814254u);  // 0068B586 push 0x814254
    W8(c.esp + 0x80u, uint8_t(0x18u));  // 0068B58B mov byte ptr [esp+0x80], 0x18
    W32(c.eax, 0x1u);  // 0068B593 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0068B59E);  // 0068B599 call 0x0011EB50
    Push(c, c.ecx);  // 0068B59E push ecx
    c.ecx = R32(c.esi);  // 0068B59F mov ecx, [esi]
    c.eax = c.esp;  // 0068B5A1 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0068B5A3 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0068B5A7 mov [eax], ecx
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 0068B5A9 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0067A560, 0x0068B5B5);  // 0068B5B0 call 0x0067A560
    c.eax = R32(0x921F4Cu);  // 0068B5B5 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0068B5BA add esp, 0x10
    if (c.eax != c.ebx) {  // 0068B5BF jz 0x0068B5C6
        c.eax = c.eax + 0x4u;  // 0068B5C1 add eax, 0x04
        goto loc_0068B5C8;  // 0068B5C4 jmp 0x0068B5C8
    }
    c.eax = 0u;  // 0068B5C6 xor eax, eax
loc_0068B5C8:
    c.eax = R32(c.eax);  // 0068B5C8 mov eax, [eax]
    Push(c, 0x4BEBA305u);  // 0068B5CA push 0x4BEBA305
    Push(c, c.eax);  // 0068B5CF push eax
    CallAt(c, R32(0x9221A4u), 0x0068B5D6);  // 0068B5D0 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 0068B5D6 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0068B5DB add esp, 0x08
    if (c.eax != c.ebx) {  // 0068B5E0 jz 0x0068B5E7
        c.eax = c.eax + 0x4u;  // 0068B5E2 add eax, 0x04
        goto loc_0068B5E9;  // 0068B5E5 jmp 0x0068B5E9
    }
    c.eax = 0u;  // 0068B5E7 xor eax, eax
loc_0068B5E9:
    c.esi = R32(c.eax);  // 0068B5E9 mov esi, [eax]
    Push(c, 0xCu);  // 0068B5EB push 0x0C
    CallAt(c, R32(0x922928u), 0x0068B5F3);  // 0068B5ED call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068B5F3 add esp, 0x04
    if (c.eax != c.ebx) {  // 0068B5F8 jz 0x0068B60C
        W32(c.eax, 0x7F5BA0u);  // 0068B5FA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x689FF0u);  // 0068B600 mov dword ptr [eax+0x04], 0x689FF0
        W32(c.eax + 0x8u, c.esi);  // 0068B607 mov [eax+0x08], esi
        goto loc_0068B60E;  // 0068B60A jmp 0x0068B60E
    }
    c.eax = 0u;  // 0068B60C xor eax, eax
loc_0068B60E:
    Push(c, c.ebx);  // 0068B60E push ebx
    Push(c, c.eax);  // 0068B60F push eax
    Push(c, c.esi);  // 0068B610 push esi
    Push(c, c.ebx);  // 0068B611 push ebx
    Push(c, c.ebx);  // 0068B612 push ebx
    Push(c, c.ebx);  // 0068B613 push ebx
    CallAt(c, R32(0x92216Cu), 0x0068B61A);  // 0068B614 call [0x0092216C]
    c.edx = R32(c.esp + 0x40u);  // 0068B61A mov edx, [esp+0x40]
    c.esp = c.esp + 0x14u;  // 0068B61E add esp, 0x14
    c.eax = c.esp;  // 0068B621 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0068B623 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 0068B627 mov [eax], edx
    CallAt(c, 0x0019B940, 0x0068B62E);  // 0068B629 call 0x0019B940
    c.ecx = R32(c.esp + 0x6Cu);  // 0068B62E mov ecx, [esp+0x6C]
    c.esp = c.esp + 0x4u;  // 0068B632 add esp, 0x04
    c.edi = Pop(c);  // 0068B635 pop edi
    c.esi = Pop(c);  // 0068B636 pop esi
    c.ebp = Pop(c);  // 0068B637 pop ebp
    W32(c.fs_base, c.ecx);  // 0068B638 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0068B63F pop ebx
    c.esp = c.esp + 0x64u;  // 0068B640 add esp, 0x64
    return Ret(c);  // 0068B643 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0068A7C0) { decomp::BroLvl_troina_Event3MgNest_WaitOnObjectLoop_68A7C0(ctx); }
