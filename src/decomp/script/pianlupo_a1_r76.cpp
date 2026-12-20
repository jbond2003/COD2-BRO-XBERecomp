// script / PIANLUPO mission section, agent 1 round 76: pianlupo level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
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

// BroLvl_piano_lupo_WaitNotify_603E20 (00603E20): the texts trigger, fence_break; calls ScrWait_NotifyName, ScrHandle_GetString2B50, ScriptString_Release, ScriptString_FromText, ScrHandle_GetString2B48; the script interface's 0x9221C4, 0x9221DC, 0x922540; an SEH frame
void BroLvl_piano_lupo_WaitNotify_603E20(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00603E20 push 0xFFFFFFFF
    Push(c, 0x353092u);  // 00603E22 push 0x353092
    c.eax = R32(c.fs_base);  // 00603E27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00603E2D push eax
    W32(c.fs_base, c.esp);  // 00603E2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00603E35 sub esp, 0x08
    Push(c, c.esi);  // 00603E38 push esi
    Push(c, 0x83AA58u);  // 00603E39 push 0x83AA58
    Push(c, c.ecx);  // 00603E3E push ecx
    c.ecx = R32(c.esp + 0x24u);  // 00603E3F mov ecx, [esp+0x24]
    c.eax = c.esp;  // 00603E43 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00603E45 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00603E49 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00603E50);  // 00603E4B call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00603E50 add esp, 0x08
    c.edx = c.esp + 0x4u;  // 00603E53 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00603E57 push edx
    c.ecx = c.esp + 0x20u;  // 00603E58 lea ecx, [esp+0x20]
    CallAt(c, 0x00119EF0, 0x00603E61);  // 00603E5C call 0x00119EF0
    Push(c, 0x0u);  // 00603E61 push 0x00
    Push(c, 0x0u);  // 00603E63 push 0x00
    Push(c, 0x0u);  // 00603E65 push 0x00
    Push(c, 0xEE2890D4u);  // 00603E67 push 0xEE2890D4
    Push(c, c.eax);  // 00603E6C push eax
    W32(c.esp + 0x28u, 0x0u);  // 00603E6D mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x00603E7B);  // 00603E75 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00603E7B add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00603E7E lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00603E82 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00603E84 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00603E91);  // 00603E8C call 0x0011D640
    Push(c, 0x80DE20u);  // 00603E91 push 0x80DE20
    c.ecx = c.esp + 0x8u;  // 00603E96 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00603E9F);  // 00603E9A call 0x0011EB50
    Push(c, 0x0u);  // 00603E9F push 0x00
    Push(c, 0x0u);  // 00603EA1 push 0x00
    Push(c, 0x0u);  // 00603EA3 push 0x00
    c.eax = c.esp + 0x10u;  // 00603EA5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00603EA9 push eax
    Push(c, c.esi);  // 00603EAA push esi
    W32(c.esp + 0x28u, 0x1u);  // 00603EAB mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221DCu), 0x00603EB9);  // 00603EB3 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00603EB9 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00603EBC lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00603EC0 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00603ECD);  // 00603EC8 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00603ECD lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00603ED1 push ecx
    c.ecx = c.esp + 0x20u;  // 00603ED2 lea ecx, [esp+0x20]
    CallAt(c, 0x00119E50, 0x00603EDB);  // 00603ED6 call 0x00119E50
    Push(c, 0x0u);  // 00603EDB push 0x00
    Push(c, 0x0u);  // 00603EDD push 0x00
    Push(c, 0x0u);  // 00603EDF push 0x00
    Push(c, 0xD786B4Cu);  // 00603EE1 push 0xD786B4C
    Push(c, c.eax);  // 00603EE6 push eax
    W32(c.esp + 0x28u, 0x2u);  // 00603EE7 mov dword ptr [esp+0x28], 0x02
    CallAt(c, R32(0x9221C4u), 0x00603EF5);  // 00603EEF call [0x009221C4]
    Push(c, c.eax);  // 00603EF5 push eax
    CallAt(c, R32(0x922540u), 0x00603EFC);  // 00603EF6 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00603EFC add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 00603EFF lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00603F03 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00603F10);  // 00603F0B call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00603F10 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00603F14 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00603F1B pop esi
    c.esp = c.esp + 0x14u;  // 00603F1C add esp, 0x14
    return Ret(c);  // 00603F1F ret
}

// BroLvl_piano_lupo_WaitTillLoop_604019 (00604019): a piece of FUN_00603f20 (+0xF9); the texts ev6_track_swicher1, BG_PIANO_EXT_2, ev6_track_swicher2, BG_Piano_Stukas; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, BroScr_MusicStopThenPlay; the script interface's 0x9221C4; a loop; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_WaitTillLoop_604019(X86Context& c) {
    c.esp = c.esp;  // 00604019 lea esp, [esp]
loc_00604020:
    Push(c, 0x80DE60u);  // 00604020 push 0x80DE60
    c.ecx = c.esp + 0x14u;  // 00604025 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060402E);  // 00604029 call 0x0011EB50
    Push(c, 0x0u);  // 0060402E push 0x00
    Push(c, 0x0u);  // 00604030 push 0x00
    Push(c, 0x0u);  // 00604032 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00604034 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00604038 push 0xD786B4C
    Push(c, c.eax);  // 0060403D push eax
    W32(c.esp + 0x40u, 0x0u);  // 0060403E mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9221C4u), 0x0060404C);  // 00604046 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060404C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060404F lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00604053 mov esi, eax
    W32(c.esp + 0x2Cu, c.edi);  // 00604055 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x0060405E);  // 00604059 call 0x0011D640
    Push(c, c.ebx);  // 0060405E push ebx
    Push(c, c.ecx);  // 0060405F push ecx
    c.eax = c.esp;  // 00604060 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00604062 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 00604066 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0060406D);  // 00604068 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0060406D add esp, 0x08
    Push(c, 0x80DE50u);  // 00604070 push 0x80DE50
    c.ecx = c.esp + 0x18u;  // 00604075 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0060407E);  // 00604079 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 0060407E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00604082 push ecx
    W32(c.esp + 0x30u, 0x1u);  // 00604083 mov dword ptr [esp+0x30], 0x01
    CallAt(c, 0x00182650, 0x00604090);  // 0060408B call 0x00182650
    c.esp = c.esp + 0x4u;  // 00604090 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 00604093 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.edi);  // 00604097 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006040A0);  // 0060409B call 0x0011D640
    Push(c, 0x80DE3Cu);  // 006040A0 push 0x80DE3C
    c.ecx = c.esp + 0x1Cu;  // 006040A5 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006040AE);  // 006040A9 call 0x0011EB50
    Push(c, 0x0u);  // 006040AE push 0x00
    Push(c, 0x0u);  // 006040B0 push 0x00
    Push(c, 0x0u);  // 006040B2 push 0x00
    c.edx = c.esp + 0x24u;  // 006040B4 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 006040B8 push 0xD786B4C
    Push(c, c.edx);  // 006040BD push edx
    W32(c.esp + 0x40u, 0x2u);  // 006040BE mov dword ptr [esp+0x40], 0x02
    CallAt(c, R32(0x9221C4u), 0x006040CC);  // 006040C6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006040CC add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006040CF lea ecx, [esp+0x18]
    c.esi = c.eax;  // 006040D3 mov esi, eax
    W32(c.esp + 0x2Cu, c.edi);  // 006040D5 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006040DE);  // 006040D9 call 0x0011D640
    Push(c, c.ebp);  // 006040DE push ebp
    Push(c, c.ecx);  // 006040DF push ecx
    c.eax = c.esp;  // 006040E0 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006040E2 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 006040E6 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006040ED);  // 006040E8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006040ED add esp, 0x08
    Push(c, 0x80DE2Cu);  // 006040F0 push 0x80DE2C
    c.ecx = c.esp + 0x20u;  // 006040F5 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006040FE);  // 006040F9 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 006040FE lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00604102 push eax
    W32(c.esp + 0x30u, 0x3u);  // 00604103 mov dword ptr [esp+0x30], 0x03
    CallAt(c, 0x00182650, 0x00604110);  // 0060410B call 0x00182650
    c.esp = c.esp + 0x4u;  // 00604110 add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 00604113 lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.edi);  // 00604117 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x00604120);  // 0060411B call 0x0011D640
    goto loc_00604020;  // 00604120 jmp 0x00604020
}

// BroLvl_piano_lupo_Event8BunkerLines_WaitNotifyLoop_604710 (00604710): a piece of BroLvl_piano_lupo_Event8BunkerLines (+0x180); the texts targetname, ev8_bunker_mg_node, goal, ev8_bunker_mg; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, Scr_Wait; the script interface's 0x922188, 0x9221CC, 0x922688, 0x9221C4, 0x92272C; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_Event8BunkerLines_WaitNotifyLoop_604710(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00604710 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00604716 push 0xFFFFFFFF
    Push(c, 0x35314Eu);  // 00604718 push 0x35314E
    Push(c, c.eax);  // 0060471D push eax
    c.eax = R32(0x921F04u);  // 0060471E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 00604723 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0060472A sub esp, 0x10
    if (c.eax != 0) {  // 0060472F jz 0x00604736
        c.eax = c.eax + 0x4u;  // 00604731 add eax, 0x04
        goto loc_00604738;  // 00604734 jmp 0x00604738
    }
    c.eax = 0u;  // 00604736 xor eax, eax
loc_00604738:
    c.eax = R32(c.eax);  // 00604738 mov eax, [eax]
    Push(c, 0x9AB264E4u);  // 0060473A push 0x9AB264E4
    Push(c, c.eax);  // 0060473F push eax
    CallAt(c, R32(0x922188u), 0x00604746);  // 00604740 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00604746 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00604749 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0060474E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00604757);  // 00604752 call 0x0011EB50
    Push(c, 0x80DF10u);  // 00604757 push 0x80DF10
    c.ecx = c.esp + 0x8u;  // 0060475C lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0x0u);  // 00604760 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x0060476D);  // 00604768 call 0x0011EB50
    Push(c, 0x0u);  // 0060476D push 0x00
    Push(c, 0x0u);  // 0060476F push 0x00
    c.eax = c.esp + 0x10u;  // 00604771 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00604775 push eax
    c.ecx = c.esp + 0x10u;  // 00604776 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0060477A push ecx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0060477B mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221CCu), 0x00604786);  // 00604780 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00604786 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp, c.eax);  // 0060478C mov [esp], eax
    if (ua == ub) {  // 0060478F jnz 0x00604798
        W32(c.esp, 0x0u);  // 00604791 mov dword ptr [esp], 0x00
    }
    c.edx = R32(0x921F04u);  // 00604798 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0060479E mov eax, [edx+0x880]
    c.ecx = c.esp;  // 006047A4 lea ecx, [esp]
    Push(c, c.ecx);  // 006047A7 push ecx
    Push(c, c.eax);  // 006047A8 push eax
    CallAt(c, R32(0x922688u), 0x006047AF);  // 006047A9 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006047AF add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 006047B2 lea ecx, [esp+0x04]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 006047B6 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x006047C0);  // 006047BB call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 006047C0 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006047C4 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006047D1);  // 006047CC call 0x0011D640
    c.edx = R32(0x921F04u);  // 006047D1 mov edx, [0x00921F04]
    Push(c, 0x83AD18u);  // 006047D7 push 0x83AD18
    Push(c, c.ecx);  // 006047DC push ecx
    c.ecx = R32(c.edx + 0x880u);  // 006047DD mov ecx, [edx+0x880]
    c.eax = c.esp;  // 006047E3 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006047E5 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 006047E9 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006047F0);  // 006047EB call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006047F0 add esp, 0x08
    goto loc_00604800;  // 006047F3 jmp 0x00604800
loc_00604800:
    Push(c, 0x80DF00u);  // 00604800 push 0x80DF00
    c.ecx = c.esp + 0x10u;  // 00604805 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0060480E);  // 00604809 call 0x0011EB50
    Push(c, 0x0u);  // 0060480E push 0x00
    Push(c, 0x0u);  // 00604810 push 0x00
    Push(c, 0x0u);  // 00604812 push 0x00
    c.edx = c.esp + 0x18u;  // 00604814 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00604818 push 0xD786B4C
    Push(c, c.edx);  // 0060481D push edx
    W32(c.esp + 0x2Cu, 0x2u);  // 0060481E mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221C4u), 0x0060482C);  // 00604826 call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 0060482C mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x880u);  // 00604832 mov ecx, [ecx+0x880]
    Push(c, c.eax);  // 00604838 push eax
    Push(c, c.ecx);  // 00604839 push ecx
    CallAt(c, R32(0x92272Cu), 0x00604840);  // 0060483A call [0x0092272C]
    c.esp = c.esp + 0x1Cu;  // 00604840 add esp, 0x1C
    c.ecx = c.esp + 0xCu;  // 00604843 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00604847 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00604854);  // 0060484F call 0x0011D640
    Push(c, 0x40400000u);  // 00604854 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0060485E);  // 00604859 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0060485E add esp, 0x04
    goto loc_00604800;  // 00604861 jmp 0x00604800
}

// BroLvl_piano_lupo_WaitTillLoop_6058D0 (006058D0): a piece of FUN_006056e0 (+0x1F0); calls Scr_WaitTill, Scr_Wait; the script interface's 0x922188, 0x9221A4; a loop
void BroLvl_piano_lupo_WaitTillLoop_6058D0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921F04u);  // 006058D0 mov eax, [0x00921F04]
    ua = c.eax;
    Push(c, c.esi);  // 006058D7 push esi
    Push(c, c.edi);  // 006058D8 push edi
    if (ua != 0) {  // 006058D9 jz 0x006058E0
        c.eax = c.eax + 0x4u;  // 006058DB add eax, 0x04
        goto loc_006058E2;  // 006058DE jmp 0x006058E2
    }
    c.eax = 0u;  // 006058E0 xor eax, eax
loc_006058E2:
    c.eax = R32(c.eax);  // 006058E2 mov eax, [eax]
    Push(c, 0x5EB15302u);  // 006058E4 push 0x5EB15302
    Push(c, c.eax);  // 006058E9 push eax
    CallAt(c, R32(0x922188u), 0x006058F0);  // 006058EA call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006058F0 add esp, 0x08
    c.esi = 0u;  // 006058F3 xor esi, esi
    c.edi = 0x275FB965u;  // 006058F5 mov edi, 0x275FB965
    c.ebx = c.ebx;  // 006058FA lea ebx, [ebx]
loc_00605900:
    c.eax = R32(0x921F04u);  // 00605900 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00605907 jz 0x0060590E
        c.ecx = c.eax + 0x4u;  // 00605909 lea ecx, [eax+0x04]
        goto loc_00605910;  // 0060590C jmp 0x00605910
    }
    c.ecx = 0u;  // 0060590E xor ecx, ecx
loc_00605910:
    Push(c, c.edi);  // 00605910 push edi
    Push(c, c.ecx);  // 00605911 push ecx
    c.ecx = R32(c.ecx);  // 00605912 mov ecx, [ecx]
    c.eax = c.esp;  // 00605914 mov eax, esp
    W32(c.eax, c.ecx);  // 00605916 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0060591D);  // 00605918 call 0x0011E570
    c.eax = R32(0x921F04u);  // 0060591D mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00605922 add esp, 0x08
    if (c.esi != 0) goto loc_00605956;  // 00605927 jnz 0x00605956
    if (c.eax != 0) {  // 0060592B jz 0x00605932
        c.eax = c.eax + 0x4u;  // 0060592D add eax, 0x04
        goto loc_00605934;  // 00605930 jmp 0x00605934
    }
    c.eax = 0u;  // 00605932 xor eax, eax
loc_00605934:
    c.edx = R32(c.eax);  // 00605934 mov edx, [eax]
    Push(c, 0x8C36767Fu);  // 00605936 push 0x8C36767F
    Push(c, c.edx);  // 0060593B push edx
    CallAt(c, R32(0x9221A4u), 0x00605942);  // 0060593C call [0x009221A4]
    Push(c, 0x41700000u);  // 00605942 push 0x41700000
    c.esi = 0x1u;  // 00605947 mov esi, 0x01
    CallAt(c, 0x0011E4F0, 0x00605951);  // 0060594C call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00605951 add esp, 0x0C
    goto loc_00605900;  // 00605954 jmp 0x00605900
loc_00605956:
    if (c.eax != 0) {  // 00605958 jz 0x00605971
        c.eax = c.eax + 0x4u;  // 0060595A add eax, 0x04
        c.eax = R32(c.eax);  // 0060595D mov eax, [eax]
        Push(c, 0x8C36757Fu);  // 0060595F push 0x8C36757F
        Push(c, c.eax);  // 00605964 push eax
        CallAt(c, R32(0x9221A4u), 0x0060596B);  // 00605965 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 0060596B add esp, 0x08
        c.edi = Pop(c);  // 0060596E pop edi
        c.esi = Pop(c);  // 0060596F pop esi
        return Ret(c);  // 00605970 ret
    }
    c.eax = 0u;  // 00605971 xor eax, eax
    c.eax = R32(c.eax);  // 00605973 mov eax, [eax]
    Push(c, 0x8C36757Fu);  // 00605975 push 0x8C36757F
    Push(c, c.eax);  // 0060597A push eax
    CallAt(c, R32(0x9221A4u), 0x00605981);  // 0060597B call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00605981 add esp, 0x08
    c.edi = Pop(c);  // 00605984 pop edi
    c.esi = Pop(c);  // 00605985 pop esi
    return Ret(c);  // 00605986 ret
}

// BroLvl_piano_lupo_WaitLoop_607220 (00607220): the texts stop trail fx, smk_trail_thick_lg_black_loop; calls Scr_EndOnString, Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x922B90, 0x9221DC, 0x9221F4; a loop; an SEH frame
void BroLvl_piano_lupo_WaitLoop_607220(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00607220 push 0xFFFFFFFF
    Push(c, 0x353508u);  // 00607222 push 0x353508
    c.eax = R32(c.fs_base);  // 00607227 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060722D push eax
    W32(c.fs_base, c.esp);  // 0060722E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00607235 push ecx
    Push(c, c.esi);  // 00607236 push esi
    c.esi = R32(c.esp + 0x18u);  // 00607237 mov esi, [esp+0x18]
    Push(c, c.edi);  // 0060723B push edi
    Push(c, 0x80E354u);  // 0060723C push 0x80E354
    Push(c, c.ecx);  // 00607241 push ecx
    c.eax = c.esp;  // 00607242 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00607244 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00607248 mov [eax], esi
    CallAt(c, 0x0011D930, 0x0060724F);  // 0060724A call 0x0011D930
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x28u)));  // 0060724F mov al, byte ptr [esp+0x28]
    c.esp = c.esp + 0x8u;  // 00607253 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006072A1;  // 00607258 jz 0x006072A1
    Push(c, c.esi);  // 0060725A push esi
    CallAt(c, R32(0x922B90u), 0x00607261);  // 0060725B call [0x00922B90]
    Push(c, c.esi);  // 00607261 push esi
    c.edi = c.eax;  // 00607262 mov edi, eax
    CallAt(c, R32(0x922B90u), 0x0060726A);  // 00607264 call [0x00922B90]
    c.ecx = 0u;  // 0060726A xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 0060726C add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edi)) ? 1u : 0u);  // 00607271 setl cl
    c.eax = c.ecx;  // 00607274 mov eax, ecx
    if (c.eax != 0) goto loc_006072A1;  // 00607278 jnz 0x006072A1
    c.ebx = c.ebx;  // 0060727A lea ebx, [ebx]
loc_00607280:
    Push(c, 0x3DCCCCCDu);  // 00607280 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0060728A);  // 00607285 call 0x0011E4F0
    Push(c, c.esi);  // 0060728A push esi
    CallAt(c, R32(0x922B90u), 0x00607291);  // 0060728B call [0x00922B90]
    c.edx = 0u;  // 00607291 xor edx, edx
    c.esp = c.esp + 0x8u;  // 00607293 add esp, 0x08
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.edi)) ? 1u : 0u);  // 00607298 setl dl
    c.eax = c.edx;  // 0060729B mov eax, edx
    if (c.eax == 0) goto loc_00607280;  // 0060729F jz 0x00607280
loc_006072A1:
    Push(c, 0x80E334u);  // 006072A1 push 0x80E334
    c.ecx = c.esp + 0x20u;  // 006072A6 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006072AF);  // 006072AA call 0x0011EB50
    Push(c, 0x0u);  // 006072AF push 0x00
    Push(c, 0x0u);  // 006072B1 push 0x00
    Push(c, 0x0u);  // 006072B3 push 0x00
    c.eax = c.esp + 0x28u;  // 006072B5 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006072B9 push eax
    Push(c, c.esi);  // 006072BA push esi
    W32(c.esp + 0x28u, 0x0u);  // 006072BB mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221DCu), 0x006072C9);  // 006072C3 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006072C9 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 006072CC lea ecx, [esp+0x1C]
    c.edi = c.eax;  // 006072D0 mov edi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006072D2 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006072DF);  // 006072DA call 0x0011D640
    Push(c, c.esi);  // 006072DF push esi
    CallAt(c, R32(0x922B90u), 0x006072E6);  // 006072E0 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 006072E6 add esp, 0x04
    if (int32_t(c.eax) <= 0) goto loc_00607308;  // 006072EB jle 0x00607308
    c.ecx = c.ecx;  // 006072ED lea ecx, [ecx]
loc_006072F0:
    Push(c, 0x3DCCCCCDu);  // 006072F0 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006072FA);  // 006072F5 call 0x0011E4F0
    Push(c, c.esi);  // 006072FA push esi
    CallAt(c, R32(0x922B90u), 0x00607301);  // 006072FB call [0x00922B90]
    c.esp = c.esp + 0x8u;  // 00607301 add esp, 0x08
    if (int32_t(c.eax) > 0) goto loc_006072F0;  // 00607306 jnle 0x006072F0
loc_00607308:
    Push(c, c.edi);  // 00607308 push edi
    CallAt(c, R32(0x9221F4u), 0x0060730F);  // 00607309 call [0x009221F4]
    c.ecx = R32(c.esp + 0x10u);  // 0060730F mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 00607313 add esp, 0x04
    c.edi = Pop(c);  // 00607316 pop edi
    W32(c.fs_base, c.ecx);  // 00607317 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0060731E pop esi
    c.esp = c.esp + 0x10u;  // 0060731F add esp, 0x10
    return Ret(c);  // 00607322 ret
}

// BroLvl_piano_lupo_WaitTillLoop_60B090 (0060B090): a piece of FUN_0060af70 (+0x120); the texts tag_driver; calls ScriptString_FromText, Scr_WaitTill; the script interface's 0x922188, 0x92261C, 0x922620, 0x9224C0; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_WaitTillLoop_60B090(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0060B090 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0060B096 push 0xFFFFFFFF
    Push(c, 0x35386Au);  // 0060B098 push 0x35386A
    Push(c, c.eax);  // 0060B09D push eax
    c.eax = R32(0x921F04u);  // 0060B09E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0060B0A3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0060B0AA sub esp, 0x34
    ua = c.eax;
    Push(c, c.esi);  // 0060B0AF push esi
    Push(c, c.edi);  // 0060B0B0 push edi
    if (ua != 0) {  // 0060B0B1 jz 0x0060B0B8
        c.eax = c.eax + 0x4u;  // 0060B0B3 add eax, 0x04
        goto loc_0060B0BA;  // 0060B0B6 jmp 0x0060B0BA
    }
    c.eax = 0u;  // 0060B0B8 xor eax, eax
loc_0060B0BA:
    c.eax = R32(c.eax);  // 0060B0BA mov eax, [eax]
    Push(c, 0x99DA5545u);  // 0060B0BC push 0x99DA5545
    Push(c, c.eax);  // 0060B0C1 push eax
    CallAt(c, R32(0x922188u), 0x0060B0C8);  // 0060B0C2 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0060B0C8 add esp, 0x08
    Push(c, 0x7F5C28u);  // 0060B0CB push 0x7F5C28
    c.ecx = c.esp + 0xCu;  // 0060B0D0 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0060B0D9);  // 0060B0D4 call 0x0011EB50
    c.esi = R32(c.esp + 0x4Cu);  // 0060B0D9 mov esi, [esp+0x4C]
    W32(c.esp + 0x44u, 0x0u);  // 0060B0DD mov dword ptr [esp+0x44], 0x00
    c.edi = 0x54E3B2B6u;  // 0060B0E5 mov edi, 0x54E3B2B6
    c.ebx = c.ebx;  // 0060B0EA lea ebx, [ebx]
loc_0060B0F0:
    c.eax = R32(0x921F04u);  // 0060B0F0 mov eax, [0x00921F04]
    LoadSS(c, 0, R32(0x922EB8u));  // 0060B0F5 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax + 0x990u);  // 0060B0FD mov eax, [eax+0x990]
    c.ecx = c.esp + 0x8u;  // 0060B103 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0060B107 push ecx
    c.edx = c.esp + 0x10u;  // 0060B108 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0060B10C push edx
    Push(c, c.eax);  // 0060B10D push eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0060B10E movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0060B114 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0060B11A movss [esp+0x20], xmm0
    CallAt(c, R32(0x92261Cu), 0x0060B126);  // 0060B120 call [0x0092261C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0060B126 mov ecx, [esp+0x1C]
    c.eax = R32(c.esp + 0x18u);  // 0060B12A mov eax, [esp+0x18]
    c.edx = R32(c.esp + 0x20u);  // 0060B12E mov edx, [esp+0x20]
    LoadSS(c, 0, R32(0x922EB8u));  // 0060B132 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x40u, c.ecx);  // 0060B13A mov [esp+0x40], ecx
    W32(c.esp + 0x3Cu, c.eax);  // 0060B13E mov [esp+0x3C], eax
    c.eax = R32(0x921F04u);  // 0060B142 mov eax, [0x00921F04]
    W32(c.esp + 0x44u, c.edx);  // 0060B147 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x990u);  // 0060B14B mov eax, [eax+0x990]
    c.ecx = c.esp + 0x14u;  // 0060B151 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0060B155 push ecx
    c.edx = c.esp + 0x28u;  // 0060B156 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0060B15A push edx
    Push(c, c.eax);  // 0060B15B push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0060B15C movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0060B162 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0060B168 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922620u), 0x0060B174);  // 0060B16E call [0x00922620]
    c.eax = R32(c.esp + 0x30u);  // 0060B174 mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x34u);  // 0060B178 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 0060B17C mov edx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.eax);  // 0060B180 mov [esp+0x3C], eax
    c.eax = R32(0x8C9F74u);  // 0060B184 mov eax, [0x008C9F74]
    Push(c, c.eax);  // 0060B189 push eax
    W32(c.esp + 0x44u, c.ecx);  // 0060B18A mov [esp+0x44], ecx
    c.ecx = c.esp + 0x40u;  // 0060B18E lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0060B192 push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 0060B193 mov [esp+0x4C], edx
    c.edx = c.esp + 0x50u;  // 0060B197 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0060B19B push edx
    Push(c, 0x54E3B2B6u);  // 0060B19C push 0x54E3B2B6
    Push(c, c.esi);  // 0060B1A1 push esi
    CallAt(c, R32(0x9224C0u), 0x0060B1A8);  // 0060B1A2 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0060B1A8 add esp, 0x2C
    Push(c, c.edi);  // 0060B1AB push edi
    Push(c, c.ecx);  // 0060B1AC push ecx
    c.eax = c.esp;  // 0060B1AD mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 0060B1AF mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 0060B1B3 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0060B1BA);  // 0060B1B5 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0060B1BA add esp, 0x08
    goto loc_0060B0F0;  // 0060B1BD jmp 0x0060B0F0
}

// BroLvl_piano_lupo_WaitTill_60C130 (0060C130): calls Scr_WaitTill; the script interface's 0x922CB8, 0x922CC0, 0x922DF0, 0x922D48, 0x922CBC, 0x922CC4, 0x922DF4, 0x922D4C
void BroLvl_piano_lupo_WaitTill_60C130(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0060C130 sub esp, 0x0C
    Push(c, c.esi);  // 0060C133 push esi
    c.esi = R32(c.esp + 0x14u);  // 0060C134 mov esi, [esp+0x14]
    Push(c, c.edi);  // 0060C138 push edi
    Push(c, c.esi);  // 0060C139 push esi
    CallAt(c, R32(0x922CB8u), 0x0060C140);  // 0060C13A call [0x00922CB8]
    FstpF(c, c.esp + 0xCu);  // 0060C140 fstp [esp+0x0C]
    Push(c, c.esi);  // 0060C144 push esi
    CallAt(c, R32(0x922CC0u), 0x0060C14B);  // 0060C145 call [0x00922CC0]
    FstpF(c, c.esp + 0x14u);  // 0060C14B fstp [esp+0x14]
    Push(c, c.esi);  // 0060C14F push esi
    CallAt(c, R32(0x922DF0u), 0x0060C156);  // 0060C150 call [0x00922DF0]
    FstpF(c, c.esp + 0x1Cu);  // 0060C156 fstp [esp+0x1C]
    Push(c, c.esi);  // 0060C15A push esi
    CallAt(c, R32(0x922D48u), 0x0060C161);  // 0060C15B call [0x00922D48]
    Push(c, 0x0u);  // 0060C161 push 0x00
    Push(c, c.esi);  // 0060C163 push esi
    c.edi = c.eax;  // 0060C164 mov edi, eax
    CallAt(c, R32(0x922CBCu), 0x0060C16C);  // 0060C166 call [0x00922CBC]
    Push(c, 0x0u);  // 0060C16C push 0x00
    Push(c, c.esi);  // 0060C16E push esi
    CallAt(c, R32(0x922CC4u), 0x0060C175);  // 0060C16F call [0x00922CC4]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0060C175 fild [esp+0x40]
    FstpF(c, c.esp + 0x40u);  // 0060C179 fstp [esp+0x40]
    c.eax = R32(c.esp + 0x40u);  // 0060C17D mov eax, [esp+0x40]
    Push(c, c.eax);  // 0060C181 push eax
    Push(c, c.esi);  // 0060C182 push esi
    CallAt(c, R32(0x922DF4u), 0x0060C189);  // 0060C183 call [0x00922DF4]
    Push(c, 0x1u);  // 0060C189 push 0x01
    Push(c, c.esi);  // 0060C18B push esi
    CallAt(c, R32(0x922D4Cu), 0x0060C192);  // 0060C18C call [0x00922D4C]
    c.eax = R32(0x921F04u);  // 0060C192 mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 0060C197 add esp, 0x30
    if (c.eax != 0) {  // 0060C19C jz 0x0060C1A3
        c.ecx = c.eax + 0x4u;  // 0060C19E lea ecx, [eax+0x04]
        goto loc_0060C1A5;  // 0060C1A1 jmp 0x0060C1A5
    }
    c.ecx = 0u;  // 0060C1A3 xor ecx, ecx
loc_0060C1A5:
    c.edx = R32(c.esp + 0x1Cu);  // 0060C1A5 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 0060C1A9 push edx
    Push(c, c.ecx);  // 0060C1AA push ecx
    c.ecx = R32(c.ecx);  // 0060C1AB mov ecx, [ecx]
    c.eax = c.esp;  // 0060C1AD mov eax, esp
    W32(c.eax, c.ecx);  // 0060C1AF mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0060C1B6);  // 0060C1B1 call 0x0011E570
    c.edx = R32(c.esp + 0x10u);  // 0060C1B6 mov edx, [esp+0x10]
    Push(c, c.edx);  // 0060C1BA push edx
    Push(c, c.esi);  // 0060C1BB push esi
    CallAt(c, R32(0x922CBCu), 0x0060C1C2);  // 0060C1BC call [0x00922CBC]
    c.eax = R32(c.esp + 0x1Cu);  // 0060C1C2 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 0060C1C6 push eax
    Push(c, c.esi);  // 0060C1C7 push esi
    CallAt(c, R32(0x922CC4u), 0x0060C1CE);  // 0060C1C8 call [0x00922CC4]
    c.ecx = R32(c.esp + 0x28u);  // 0060C1CE mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 0060C1D2 push ecx
    Push(c, c.esi);  // 0060C1D3 push esi
    CallAt(c, R32(0x922DF4u), 0x0060C1DA);  // 0060C1D4 call [0x00922DF4]
    Push(c, c.edi);  // 0060C1DA push edi
    Push(c, c.esi);  // 0060C1DB push esi
    CallAt(c, R32(0x922D4Cu), 0x0060C1E2);  // 0060C1DC call [0x00922D4C]
    c.esp = c.esp + 0x28u;  // 0060C1E2 add esp, 0x28
    c.edi = Pop(c);  // 0060C1E5 pop edi
    c.esi = Pop(c);  // 0060C1E6 pop esi
    c.esp = c.esp + 0xCu;  // 0060C1E7 add esp, 0x0C
    return Ret(c);  // 0060C1EA ret
}

// BroLvl_piano_lupo_WaitTill_60D3F0 (0060D3F0): the texts ev4_cleanup, PIA_E04L18_HAW_MoveOntoTh; calls ScriptString_FromText, Scr_WaitTill, ScriptString_Release; the script interface's 0x9221C4, 0x92220C; an SEH frame
void BroLvl_piano_lupo_WaitTill_60D3F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0060D3F0 push 0xFFFFFFFF
    Push(c, 0x353B2Cu);  // 0060D3F2 push 0x353B2C
    c.eax = R32(c.fs_base);  // 0060D3F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060D3FD push eax
    W32(c.fs_base, c.esp);  // 0060D3FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0060D405 sub esp, 0x0C
    Push(c, c.ebx);  // 0060D408 push ebx
    Push(c, c.esi);  // 0060D409 push esi
    Push(c, 0x80EA08u);  // 0060D40A push 0x80EA08
    c.ecx = c.esp + 0xCu;  // 0060D40F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0060D418);  // 0060D413 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 0060D418 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0060D41D push eax
    Push(c, c.ecx);  // 0060D41E push ecx
    W32(c.esp + 0x18u, c.esp);  // 0060D41F mov [esp+0x18], esp
    c.esi = c.esp;  // 0060D423 mov esi, esp
    Push(c, 0x0u);  // 0060D425 push 0x00
    Push(c, 0x0u);  // 0060D427 push 0x00
    Push(c, 0x0u);  // 0060D429 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0060D42B lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060D42F push 0xD786B4C
    Push(c, c.eax);  // 0060D434 push eax
    W32(c.esp + 0x38u, 0x0u);  // 0060D435 mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9221C4u), 0x0060D443);  // 0060D43D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060D443 add esp, 0x14
    W32(c.esi, c.eax);  // 0060D446 mov [esi], eax
    CallAt(c, 0x0011E570, 0x0060D44D);  // 0060D448 call 0x0011E570
    c.esi = c.esi | 0xFFFFFFFFu;  // 0060D44D or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0060D450 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0060D453 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 0060D457 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0060D460);  // 0060D45B call 0x0011D640
    Push(c, 0x80E9ECu);  // 0060D460 push 0x80E9EC
    c.ecx = c.esp + 0x10u;  // 0060D465 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0060D46E);  // 0060D469 call 0x0011EB50
    c.ecx = R32(0x921F04u);  // 0060D46E mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x880u);  // 0060D474 mov eax, [ecx+0x880]
    Push(c, 0x0u);  // 0060D47A push 0x00
    Push(c, 0xD43E19BDu);  // 0060D47C push 0xD43E19BD
    c.edx = c.esp + 0x14u;  // 0060D481 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0060D485 push edx
    Push(c, c.eax);  // 0060D486 push eax
    W32(c.esp + 0x2Cu, 0x1u);  // 0060D487 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x92220Cu), 0x0060D495);  // 0060D48F call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0060D495 add esp, 0x10
    ua = c.eax; ub = c.esi;
    c.ecx = c.esp + 0xCu;  // 0060D49A lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0060D49E setnz bl
    W32(c.esp + 0x1Cu, c.esi);  // 0060D4A1 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0060D4AA);  // 0060D4A5 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0060D4AC jz 0x0060D4D1
        c.eax = 0x87C3B29Fu;  // 0060D4AE mov eax, 0x87C3B29F
        Push(c, c.eax);  // 0060D4B3 push eax
        Push(c, c.ecx);  // 0060D4B4 push ecx
        c.ecx = R32(0x921F04u);  // 0060D4B5 mov ecx, [0x00921F04]
        c.edx = R32(c.ecx + 0x880u);  // 0060D4BB mov edx, [ecx+0x880]
        c.eax = c.esp;  // 0060D4C1 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0060D4C3 mov [esp+0x18], esp
        W32(c.eax, c.edx);  // 0060D4C7 mov [eax], edx
        CallAt(c, 0x0011E570, 0x0060D4CE);  // 0060D4C9 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0060D4CE add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x14u);  // 0060D4D1 mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 0060D4D5 pop esi
    W32(c.fs_base, c.ecx);  // 0060D4D6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0060D4DD pop ebx
    c.esp = c.esp + 0x18u;  // 0060D4DE add esp, 0x18
    return Ret(c);  // 0060D4E1 ret
}

// BroLvl_piano_lupo_WaitNotify_60E210 (0060E210): a piece of FUN_0060dda0 (+0x470); the texts ev5_tank_dead, targetname, ev5_end_tank_node, goal; calls ScrWait_NotifyName, ScriptString_FromText, ScriptString_Release; the script interface's 0x922188, 0x9221CC, 0x922688, 0x922540; an SEH frame
void BroLvl_piano_lupo_WaitNotify_60E210(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0060E210 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0060E216 push 0xFFFFFFFF
    Push(c, 0x353C18u);  // 0060E218 push 0x353C18
    Push(c, c.eax);  // 0060E21D push eax
    W32(c.fs_base, c.esp);  // 0060E21E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0060E225 sub esp, 0x0C
    Push(c, c.esi);  // 0060E228 push esi
    c.esi = R32(c.esp + 0x20u);  // 0060E229 mov esi, [esp+0x20]
    Push(c, 0x6730AE8u);  // 0060E22D push 0x6730AE8
    Push(c, c.esi);  // 0060E232 push esi
    CallAt(c, R32(0x922188u), 0x0060E239);  // 0060E233 call [0x00922188]
    c.eax = R32(0x921F04u);  // 0060E239 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0060E23E add esp, 0x08
    if (c.eax != 0) {  // 0060E243 jz 0x0060E24A
        c.ecx = c.eax + 0x4u;  // 0060E245 lea ecx, [eax+0x04]
        goto loc_0060E24C;  // 0060E248 jmp 0x0060E24C
    }
    c.ecx = 0u;  // 0060E24A xor ecx, ecx
loc_0060E24C:
    Push(c, 0x80EB58u);  // 0060E24C push 0x80EB58
    Push(c, c.ecx);  // 0060E251 push ecx
    c.ecx = R32(c.ecx);  // 0060E252 mov ecx, [ecx]
    c.eax = c.esp;  // 0060E254 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0060E256 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0060E25A mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0060E261);  // 0060E25C call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0060E261 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0060E264 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0060E269 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0060E272);  // 0060E26D call 0x0011EB50
    Push(c, 0x80EB44u);  // 0060E272 push 0x80EB44
    c.ecx = c.esp + 0x8u;  // 0060E277 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0x0u);  // 0060E27B mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x0060E288);  // 0060E283 call 0x0011EB50
    Push(c, 0x0u);  // 0060E288 push 0x00
    Push(c, 0x0u);  // 0060E28A push 0x00
    c.edx = c.esp + 0x10u;  // 0060E28C lea edx, [esp+0x10]
    Push(c, c.edx);  // 0060E290 push edx
    c.eax = c.esp + 0x10u;  // 0060E291 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0060E295 push eax
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0060E296 mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221CCu), 0x0060E2A1);  // 0060E29B call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0060E2A1 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 0060E2A7 mov [esp+0x20], eax
    if (ua == ub) {  // 0060E2AB jnz 0x0060E2B5
        W32(c.esp + 0x20u, 0x0u);  // 0060E2AD mov dword ptr [esp+0x20], 0x00
    }
    c.ecx = c.esp + 0x20u;  // 0060E2B5 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0060E2B9 push ecx
    Push(c, c.esi);  // 0060E2BA push esi
    CallAt(c, R32(0x922688u), 0x0060E2C1);  // 0060E2BB call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0060E2C1 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 0060E2C4 lea ecx, [esp+0x04]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0060E2C8 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x0060E2D2);  // 0060E2CD call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0060E2D2 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0060E2D6 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060E2E3);  // 0060E2DE call 0x0011D640
    Push(c, 0x83AD18u);  // 0060E2E3 push 0x83AD18
    Push(c, c.ecx);  // 0060E2E8 push ecx
    c.eax = c.esp;  // 0060E2E9 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0060E2EB mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0060E2EF mov [eax], esi
    CallAt(c, 0x0011E750, 0x0060E2F6);  // 0060E2F1 call 0x0011E750
    Push(c, c.esi);  // 0060E2F6 push esi
    CallAt(c, R32(0x922540u), 0x0060E2FD);  // 0060E2F7 call [0x00922540]
    c.ecx = R32(c.esp + 0x1Cu);  // 0060E2FD mov ecx, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 0060E301 add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 0060E304 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0060E30B pop esi
    c.esp = c.esp + 0x18u;  // 0060E30C add esp, 0x18
    return Ret(c);  // 0060E30F ret
}

// BroLvl_piano_lupo_WaitLoop_611130 (00611130): the texts ev6_bunker_tank_targ1, ev6_bunker_tank_targ2; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x922188, 0x9221C4, 0x92222C, 0x9228CC, 0x922234, 0x9228D4; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_WaitLoop_611130(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00611130 push 0xFFFFFFFF
    Push(c, 0x353F10u);  // 00611132 push 0x353F10
    c.eax = R32(c.fs_base);  // 00611137 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061113D push eax
    W32(c.fs_base, c.esp);  // 0061113E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00611145 sub esp, 0x18
    Push(c, c.ebx);  // 00611148 push ebx
    Push(c, c.ebp);  // 00611149 push ebp
    Push(c, c.esi);  // 0061114A push esi
    c.esi = R32(c.esp + 0x34u);  // 0061114B mov esi, [esp+0x34]
    Push(c, 0x6730AE8u);  // 0061114F push 0x6730AE8
    Push(c, c.esi);  // 00611154 push esi
    CallAt(c, R32(0x922188u), 0x0061115B);  // 00611155 call [0x00922188]
    Push(c, 0x201E84Fu);  // 0061115B push 0x201E84F
    Push(c, c.esi);  // 00611160 push esi
    CallAt(c, R32(0x922188u), 0x00611167);  // 00611161 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 00611167 add esp, 0x10
    Push(c, 0x80EF60u);  // 0061116A push 0x80EF60
    c.ecx = c.esp + 0x38u;  // 0061116F lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x00611178);  // 00611173 call 0x0011EB50
    Push(c, 0x0u);  // 00611178 push 0x00
    Push(c, 0x0u);  // 0061117A push 0x00
    Push(c, 0x0u);  // 0061117C push 0x00
    c.eax = c.esp + 0x40u;  // 0061117E lea eax, [esp+0x40]
    Push(c, 0xD786B4Cu);  // 00611182 push 0xD786B4C
    Push(c, c.eax);  // 00611187 push eax
    W32(c.esp + 0x40u, 0x0u);  // 00611188 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9221C4u), 0x00611196);  // 00611190 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00611196 add esp, 0x14
    c.ecx = c.esp + 0x34u;  // 00611199 lea ecx, [esp+0x34]
    c.ebx = c.eax;  // 0061119D mov ebx, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0061119F mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006111AC);  // 006111A7 call 0x0011D640
    Push(c, 0x80EF48u);  // 006111AC push 0x80EF48
    c.ecx = c.esp + 0x38u;  // 006111B1 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x006111BA);  // 006111B5 call 0x0011EB50
    Push(c, 0x0u);  // 006111BA push 0x00
    Push(c, 0x0u);  // 006111BC push 0x00
    Push(c, 0x0u);  // 006111BE push 0x00
    c.ecx = c.esp + 0x40u;  // 006111C0 lea ecx, [esp+0x40]
    Push(c, 0xD786B4Cu);  // 006111C4 push 0xD786B4C
    Push(c, c.ecx);  // 006111C9 push ecx
    W32(c.esp + 0x40u, 0x1u);  // 006111CA mov dword ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221C4u), 0x006111D8);  // 006111D2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006111D8 add esp, 0x14
    c.ecx = c.esp + 0x34u;  // 006111DB lea ecx, [esp+0x34]
    c.ebp = c.eax;  // 006111DF mov ebp, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 006111E1 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006111EE);  // 006111E9 call 0x0011D640
    c.edi = c.edi;  // 006111EE mov edi, edi
loc_006111F0:
    Push(c, 0x2u);  // 006111F0 push 0x02
    CallAt(c, R32(0x92222Cu), 0x006111F8);  // 006111F2 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 006111F8 add esp, 0x04
    if (c.eax != 0) goto loc_00611248;  // 006111FD jnz 0x00611248
    c.xmm[0] = X86Xmm{};  // 006111FF xorps xmm0, xmm0
    c.edx = c.esp + 0xCu;  // 00611202 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00611206 push edx
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00611207 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0061120D movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00611213 movss [esp+0x18], xmm0
    Push(c, c.ebx);  // 00611219 push ebx
loc_0061121A:
    Push(c, c.esi);  // 0061121A push esi
    CallAt(c, R32(0x9228CCu), 0x00611221);  // 0061121B call [0x009228CC]
    Push(c, 0xCu);  // 00611221 push 0x0C
    Push(c, 0x8u);  // 00611223 push 0x08
    CallAt(c, R32(0x922234u), 0x0061122B);  // 00611225 call [0x00922234]
    c.esp = c.esp + 0x10u;  // 0061122B add esp, 0x10
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0061122E cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00611232 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0061123C);  // 00611237 call 0x0011E4F0
    Push(c, c.esi);  // 0061123C push esi
    CallAt(c, R32(0x9228D4u), 0x00611243);  // 0061123D call [0x009228D4]
    c.esp = c.esp + 0x8u;  // 00611243 add esp, 0x08
    goto loc_006111F0;  // 00611246 jmp 0x006111F0
loc_00611248:
    if (c.eax != 0x1u) goto loc_006111F0;  // 0061124B jnz 0x006111F0
    c.xmm[0] = X86Xmm{};  // 0061124D xorps xmm0, xmm0
    c.eax = c.esp + 0x18u;  // 00611250 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00611254 push eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00611255 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0061125B movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00611261 movss [esp+0x24], xmm0
    Push(c, c.ebp);  // 00611267 push ebp
    goto loc_0061121A;  // 00611268 jmp 0x0061121A
}

// BroLvl_piano_lupo_WaitLoop_611F10 (00611F10): the texts player_is_ads, player_is_not_ads; calls Scr_Wait, ScrIface_Jump9E8, KeyTable_Set, Scr_HashName; the script interface's 0x922810, 0x9221A4; a loop; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_WaitLoop_611F10(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00611F10 sub esp, 0x10
    Push(c, c.esi);  // 00611F13 push esi
loc_00611F14:
    c.eax = R32(0x921F04u);  // 00611F14 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x7F8u);  // 00611F19 mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 00611F1F push eax
    CallAt(c, R32(0x922810u), 0x00611F26);  // 00611F20 call [0x00922810]
    c.esp = c.esp + 0x4u;  // 00611F26 add esp, 0x04
    if (c.eax != 0) {  // 00611F2B jz 0x00611F8C
        Push(c, 0x3E99999Au);  // 00611F2D push 0x3E99999A
        CallAt(c, 0x0011E4F0, 0x00611F37);  // 00611F32 call 0x0011E4F0
        c.ecx = R32(0x921F04u);  // 00611F37 mov ecx, [0x00921F04]
        c.edx = R32(c.ecx + 0x4u);  // 00611F3D mov edx, [ecx+0x04]
        Push(c, c.edx);  // 00611F40 push edx
        CallAt(c, 0x0011DB20, 0x00611F46);  // 00611F41 call 0x0011DB20
        c.esp = c.esp + 0x8u;  // 00611F46 add esp, 0x08
        if (c.eax == 0) {  // 00611F4B jnz 0x00611F52
            c.eax = 0x922E94u;  // 00611F4D mov eax, 0x922E94
        }
        W8(c.esp + 0x4u, uint8_t(0x1u));  // 00611F52 mov byte ptr [esp+0x04], 0x01
        c.ecx = R32(c.esp + 0x4u);  // 00611F57 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 00611F5B push ecx
        Push(c, 0x11452C7u);  // 00611F5C push 0x11452C7
        c.ecx = c.eax;  // 00611F61 mov ecx, eax
        CallAt(c, 0x0011EA10, 0x00611F68);  // 00611F63 call 0x0011EA10
        c.eax = R32(0x921F04u);  // 00611F68 mov eax, [0x00921F04]
        if (c.eax != 0) {  // 00611F6F jz 0x00611F7F
            c.esi = c.eax + 0x4u;  // 00611F71 lea esi, [eax+0x04]
            Push(c, 0x80EFECu);  // 00611F74 push 0x80EFEC
            c.edx = c.esp + 0x10u;  // 00611F79 lea edx, [esp+0x10]
            goto loc_00611FD6;  // 00611F7D jmp 0x00611FD6
        }
        c.esi = 0u;  // 00611F7F xor esi, esi
        Push(c, 0x80EFECu);  // 00611F81 push 0x80EFEC
        c.edx = c.esp + 0x10u;  // 00611F86 lea edx, [esp+0x10]
        goto loc_00611FD6;  // 00611F8A jmp 0x00611FD6
    }
    c.edx = R32(0x921F04u);  // 00611F8C mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x4u);  // 00611F92 mov eax, [edx+0x04]
    Push(c, c.eax);  // 00611F95 push eax
    CallAt(c, 0x0011DB20, 0x00611F9B);  // 00611F96 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00611F9B add esp, 0x04
    if (c.eax == 0) {  // 00611FA0 jnz 0x00611FA7
        c.eax = 0x922E94u;  // 00611FA2 mov eax, 0x922E94
    }
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 00611FA7 mov byte ptr [esp+0x08], 0x00
    c.ecx = R32(c.esp + 0x8u);  // 00611FAC mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00611FB0 push ecx
    Push(c, 0x11452C7u);  // 00611FB1 push 0x11452C7
    c.ecx = c.eax;  // 00611FB6 mov ecx, eax
    CallAt(c, 0x0011EA10, 0x00611FBD);  // 00611FB8 call 0x0011EA10
    c.eax = R32(0x921F04u);  // 00611FBD mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00611FC4 jz 0x00611FCB
        c.esi = c.eax + 0x4u;  // 00611FC6 lea esi, [eax+0x04]
        goto loc_00611FCD;  // 00611FC9 jmp 0x00611FCD
    }
    c.esi = 0u;  // 00611FCB xor esi, esi
loc_00611FCD:
    Push(c, 0x80EFD8u);  // 00611FCD push 0x80EFD8
    c.edx = c.esp + 0x14u;  // 00611FD2 lea edx, [esp+0x14]
loc_00611FD6:
    Push(c, c.edx);  // 00611FD6 push edx
    CallAt(c, 0x0011D890, 0x00611FDC);  // 00611FD7 call 0x0011D890
    c.eax = R32(c.eax);  // 00611FDC mov eax, [eax]
    c.ecx = R32(c.esi);  // 00611FDE mov ecx, [esi]
    Push(c, c.eax);  // 00611FE0 push eax
    Push(c, c.ecx);  // 00611FE1 push ecx
    CallAt(c, R32(0x9221A4u), 0x00611FE8);  // 00611FE2 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00611FE8 add esp, 0x10
    Push(c, 0x3DCCCCCDu);  // 00611FEB push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00611FF5);  // 00611FF0 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00611FF5 add esp, 0x04
    goto loc_00611F14;  // 00611FF8 jmp 0x00611F14
}

// BroLvl_piano_lupo_Event5RuinsWave3Trigger_WaitTill_613B50 (00613B50): a piece of BroLvl_piano_lupo_Event5RuinsWave3Trigger (+0x1B0); the texts stop_wave3, got past wave 3, finished spawning; calls Scr_EndOnString, Scr_WaitTill, Scr_HashName, ScrWait_NotifyName, Scr_StartThread_ent_ent_PROLOGUE; the script interface's 0x9221A4, 0x922520, 0x922DF4, 0x922D0C
void BroLvl_piano_lupo_Event5RuinsWave3Trigger_WaitTill_613B50(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921F04u);  // 00613B50 mov eax, [0x00921F04]
    ua = c.eax;
    Push(c, c.esi);  // 00613B57 push esi
    if (ua != 0) {  // 00613B58 jz 0x00613B5F
        c.ecx = c.eax + 0x4u;  // 00613B5A lea ecx, [eax+0x04]
        goto loc_00613B61;  // 00613B5D jmp 0x00613B61
    }
    c.ecx = 0u;  // 00613B5F xor ecx, ecx
loc_00613B61:
    Push(c, 0x80F180u);  // 00613B61 push 0x80F180
    Push(c, c.ecx);  // 00613B66 push ecx
    c.ecx = R32(c.ecx);  // 00613B67 mov ecx, [ecx]
    c.eax = c.esp;  // 00613B69 mov eax, esp
    W32(c.eax, c.ecx);  // 00613B6B mov [eax], ecx
    CallAt(c, 0x0011D930, 0x00613B72);  // 00613B6D call 0x0011D930
    c.edx = R32(c.esp + 0x10u);  // 00613B72 mov edx, [esp+0x10]
    c.esp = c.esp + 0x8u;  // 00613B76 add esp, 0x08
    c.eax = 0x6730AE8u;  // 00613B79 mov eax, 0x6730AE8
    Push(c, c.eax);  // 00613B7E push eax
    Push(c, c.ecx);  // 00613B7F push ecx
    c.eax = c.esp;  // 00613B80 mov eax, esp
    W32(c.eax, c.edx);  // 00613B82 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00613B89);  // 00613B84 call 0x0011E570
    c.eax = R32(0x921F04u);  // 00613B89 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x91Cu);  // 00613B8E mov ecx, [eax+0x91C]
    c.esp = c.esp + 0x8u;  // 00613B94 add esp, 0x08
    c.ecx = c.ecx + 1u;  // 00613B97 inc ecx
    W32(c.eax + 0x91Cu, c.ecx);  // 00613B98 mov [eax+0x91C], ecx
    c.ecx = R32(0x921F04u);  // 00613B9E mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x91Cu);  // 00613BA4 mov eax, [ecx+0x91C]
    c.edx = 0u;  // 00613BAA xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(0x4u)) ? 1u : 0u);  // 00613BAF setnle dl
    c.eax = c.edx;  // 00613BB2 mov eax, edx
    if (c.eax != 0) {  // 00613BB6 jz 0x00613BDB
        c.eax = c.esp + 0x8u;  // 00613BB8 lea eax, [esp+0x08]
        Push(c, 0x80F170u);  // 00613BBC push 0x80F170
        Push(c, c.eax);  // 00613BC1 push eax
        c.esi = c.ecx + 0x4u;  // 00613BC2 lea esi, [ecx+0x04]
        CallAt(c, 0x0011D890, 0x00613BCA);  // 00613BC5 call 0x0011D890
        c.ecx = R32(c.eax);  // 00613BCA mov ecx, [eax]
        c.edx = R32(c.esi);  // 00613BCC mov edx, [esi]
        Push(c, c.ecx);  // 00613BCE push ecx
        Push(c, c.edx);  // 00613BCF push edx
        CallAt(c, R32(0x9221A4u), 0x00613BD6);  // 00613BD0 call [0x009221A4]
        c.esp = c.esp + 0x10u;  // 00613BD6 add esp, 0x10
        c.esi = Pop(c);  // 00613BD9 pop esi
        return Ret(c);  // 00613BDA ret
    }
    c.eax = R32(c.esp + 0xCu);  // 00613BDB mov eax, [esp+0x0C]
    Push(c, 0x0u);  // 00613BDF push 0x00
    Push(c, c.eax);  // 00613BE1 push eax
    CallAt(c, R32(0x922520u), 0x00613BE8);  // 00613BE2 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00613BE8 add esp, 0x08
    Push(c, 0x7F6000u);  // 00613BEB push 0x7F6000
    c.esi = c.eax;  // 00613BF0 mov esi, eax
    Push(c, c.ecx);  // 00613BF2 push ecx
    c.eax = c.esp;  // 00613BF3 mov eax, esp
    W32(c.eax, c.esi);  // 00613BF5 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00613BFC);  // 00613BF7 call 0x0011E750
    Push(c, 0x40800000u);  // 00613BFC push 0x40800000
    Push(c, c.esi);  // 00613C01 push esi
    CallAt(c, R32(0x922DF4u), 0x00613C08);  // 00613C02 call [0x00922DF4]
    Push(c, 0x461C4000u);  // 00613C08 push 0x461C4000
    Push(c, c.esi);  // 00613C0D push esi
    CallAt(c, R32(0x922D0Cu), 0x00613C14);  // 00613C0E call [0x00922D0C]
    c.esp = c.esp + 0x18u;  // 00613C14 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 00613C17 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00613C1B push ecx
    Push(c, c.ecx);  // 00613C1C push ecx
    c.eax = c.esp;  // 00613C1D mov eax, esp
    Push(c, 0x613B50u);  // 00613C1F push 0x613B50
    Push(c, 0x0u);  // 00613C24 push 0x00
    Push(c, 0x0u);  // 00613C26 push 0x00
    Push(c, 0x0u);  // 00613C28 push 0x00
    Push(c, 0x0u);  // 00613C2A push 0x00
    W32(c.eax, c.esi);  // 00613C2C mov [eax], esi
    CallAt(c, 0x0045A6D0, 0x00613C33);  // 00613C2E call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 00613C33 add esp, 0x1C
    c.esi = Pop(c);  // 00613C36 pop esi
    return Ret(c);  // 00613C37 ret
}

// BroLvl_piano_lupo_Wait_626DD0 (00626DD0): calls Scr_Wait, DynArray_Resize, ScriptString_Copy, BroScr_AnimSingleAtNode, Scr_Free, ScriptString_Release; an SEH frame
void BroLvl_piano_lupo_Wait_626DD0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00626DD0 push 0xFFFFFFFF
    Push(c, 0x355419u);  // 00626DD2 push 0x355419
    c.eax = R32(c.fs_base);  // 00626DD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00626DDD push eax
    W32(c.fs_base, c.esp);  // 00626DDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00626DE5 sub esp, 0x0C
    Push(c, c.ebx);  // 00626DE8 push ebx
    Push(c, c.esi);  // 00626DE9 push esi
    c.ecx = R32(c.esp + 0x38u);  // 00626DEA mov ecx, [esp+0x38]
    c.ebx = 0u;  // 00626DEE xor ebx, ebx
    W32(c.esp + 0x38u, c.ecx);  // 00626DF0 mov [esp+0x38], ecx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00626DF4 movss xmm0, dword ptr [esp+0x38]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00626E01 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x1Cu, c.ebx);  // 00626E05 mov [esp+0x1C], ebx
    if (EvenParity(ua & ub)) {  // 00626E09 jnp 0x00626E14
        Push(c, c.ecx);  // 00626E0B push ecx
        CallAt(c, 0x0011E4F0, 0x00626E11);  // 00626E0C call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00626E11 add esp, 0x04
    }
    W32(c.esp + 0x8u, c.ebx);  // 00626E14 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00626E18 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00626E1C mov [esp+0x10], ebx
    Push(c, 0x4u);  // 00626E20 push 0x04
    Push(c, 0x1u);  // 00626E22 push 0x01
    c.ecx = c.esp + 0x10u;  // 00626E24 lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 00626E28 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x00015A90, 0x00626E32);  // 00626E2D call 0x00015A90
    c.eax = R32(c.esp + 0x8u);  // 00626E32 mov eax, [esp+0x08]
    c.esi = R32(c.esp + 0x24u);  // 00626E36 mov esi, [esp+0x24]
    c.edx = R32(c.esp + 0x30u);  // 00626E3A mov edx, [esp+0x30]
    Push(c, c.ecx);  // 00626E3E push ecx
    W32(c.eax, c.esi);  // 00626E3F mov [eax], esi
    c.eax = c.esp;  // 00626E41 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00626E43 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 00626E47 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00626E48 mov ecx, [esp+0x3C]
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 00626E4C mov byte ptr [eax], bl
    c.eax = c.esp;  // 00626E4E mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00626E50 mov [esp+0x40], esp
    Push(c, c.edx);  // 00626E54 push edx
    Push(c, c.ecx);  // 00626E55 push ecx
    W32(c.eax, c.ecx);  // 00626E56 mov [eax], ecx
    c.eax = c.esp + 0x3Cu;  // 00626E58 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 00626E5C mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 00626E5E mov [esp+0x48], esp
    Push(c, c.eax);  // 00626E62 push eax
    CallAt(c, 0x0011D5E0, 0x00626E68);  // 00626E63 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 00626E68 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 00626E6C push ecx
    c.edx = c.esp + 0x1Cu;  // 00626E6D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00626E71 push edx
    Push(c, c.ecx);  // 00626E72 push ecx
    c.eax = c.esp;  // 00626E73 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 00626E75 mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 00626E79 mov [eax], esi
    CallAt(c, 0x001784C0, 0x00626E80);  // 00626E7B call 0x001784C0
    c.eax = R32(c.esp + 0x24u);  // 00626E80 mov eax, [esp+0x24]
    c.esp = c.esp + 0x1Cu;  // 00626E84 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 00626E89 mov byte ptr [esp+0x1C], bl
    if (ua != ub) {  // 00626E8D jz 0x00626E98
        Push(c, c.eax);  // 00626E8F push eax
        CallAt(c, 0x002F5E10, 0x00626E95);  // 00626E90 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00626E95 add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 00626E98 lea ecx, [esp+0x2C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00626E9C mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00626EA9);  // 00626EA4 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00626EA9 mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 00626EAD pop esi
    W32(c.fs_base, c.ecx);  // 00626EAE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00626EB5 pop ebx
    c.esp = c.esp + 0x18u;  // 00626EB6 add esp, 0x18
    return Ret(c);  // 00626EB9 ret
}

// BroLvl_piano_lupo_Wait_627030 (00627030): calls Scr_Wait, DynArray_Resize, ScriptString_Copy, BroScr_AnimSingleAtEnt, Scr_Free, ScriptString_Release; an SEH frame
void BroLvl_piano_lupo_Wait_627030(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00627030 push 0xFFFFFFFF
    Push(c, 0x355457u);  // 00627032 push 0x355457
    c.eax = R32(c.fs_base);  // 00627037 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062703D push eax
    W32(c.fs_base, c.esp);  // 0062703E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00627045 sub esp, 0x0C
    Push(c, c.ebx);  // 00627048 push ebx
    Push(c, c.esi);  // 00627049 push esi
    c.ecx = R32(c.esp + 0x38u);  // 0062704A mov ecx, [esp+0x38]
    c.ebx = 0u;  // 0062704E xor ebx, ebx
    W32(c.esp + 0x38u, c.ecx);  // 00627050 mov [esp+0x38], ecx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00627054 movss xmm0, dword ptr [esp+0x38]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00627061 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x1Cu, c.ebx);  // 00627065 mov [esp+0x1C], ebx
    if (EvenParity(ua & ub)) {  // 00627069 jnp 0x00627074
        Push(c, c.ecx);  // 0062706B push ecx
        CallAt(c, 0x0011E4F0, 0x00627071);  // 0062706C call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00627071 add esp, 0x04
    }
    W32(c.esp + 0x8u, c.ebx);  // 00627074 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00627078 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0062707C mov [esp+0x10], ebx
    Push(c, 0x4u);  // 00627080 push 0x04
    Push(c, 0x1u);  // 00627082 push 0x01
    c.ecx = c.esp + 0x10u;  // 00627084 lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 00627088 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x00015A90, 0x00627092);  // 0062708D call 0x00015A90
    c.eax = R32(c.esp + 0x8u);  // 00627092 mov eax, [esp+0x08]
    c.esi = R32(c.esp + 0x24u);  // 00627096 mov esi, [esp+0x24]
    c.edx = R32(c.esp + 0x30u);  // 0062709A mov edx, [esp+0x30]
    Push(c, c.ecx);  // 0062709E push ecx
    W32(c.eax, c.esi);  // 0062709F mov [eax], esi
    c.eax = c.esp;  // 006270A1 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006270A3 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 006270A7 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 006270A8 mov ecx, [esp+0x3C]
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 006270AC mov byte ptr [eax], bl
    c.eax = c.esp;  // 006270AE mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006270B0 mov [esp+0x40], esp
    Push(c, c.ecx);  // 006270B4 push ecx
    W32(c.eax, c.ecx);  // 006270B5 mov [eax], ecx
    c.eax = c.esp;  // 006270B7 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006270B9 mov [esp+0x44], esp
    Push(c, c.ecx);  // 006270BD push ecx
    W32(c.eax, c.edx);  // 006270BE mov [eax], edx
    c.eax = c.esp + 0x3Cu;  // 006270C0 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 006270C4 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 006270C6 mov [esp+0x48], esp
    Push(c, c.eax);  // 006270CA push eax
    CallAt(c, 0x0011D5E0, 0x006270D0);  // 006270CB call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 006270D0 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 006270D4 push ecx
    c.edx = c.esp + 0x1Cu;  // 006270D5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006270D9 push edx
    Push(c, c.ecx);  // 006270DA push ecx
    c.eax = c.esp;  // 006270DB mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 006270DD mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 006270E1 mov [eax], esi
    CallAt(c, 0x00178710, 0x006270E8);  // 006270E3 call 0x00178710
    c.eax = R32(c.esp + 0x24u);  // 006270E8 mov eax, [esp+0x24]
    c.esp = c.esp + 0x1Cu;  // 006270EC add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 006270F1 mov byte ptr [esp+0x1C], bl
    if (ua != ub) {  // 006270F5 jz 0x00627100
        Push(c, c.eax);  // 006270F7 push eax
        CallAt(c, 0x002F5E10, 0x006270FD);  // 006270F8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006270FD add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 00627100 lea ecx, [esp+0x2C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00627104 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00627111);  // 0062710C call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00627111 mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 00627115 pop esi
    W32(c.fs_base, c.ecx);  // 00627116 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062711D pop ebx
    c.esp = c.esp + 0x18u;  // 0062711E add esp, 0x18
    return Ret(c);  // 00627121 ret
}

// BroLvl_piano_lupo_Ev5TankBlowup_Wait_62A850 (0062A850): the texts ev5_tank_blowup, smk_thick_plume_md_black_a, v_m13_d1; calls Scr_Wait, BroLvl_pianlupo_DynArray_ReserveString_PROLOGUE_FindZone, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9221C4, 0x9221DC, 0x922548, 0x922540; an SEH frame
void BroLvl_piano_lupo_Ev5TankBlowup_Wait_62A850(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0062A850 push 0xFFFFFFFF
    Push(c, 0x355855u);  // 0062A852 push 0x355855
    c.eax = R32(c.fs_base);  // 0062A857 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062A85D push eax
    W32(c.fs_base, c.esp);  // 0062A85E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0062A865 sub esp, 0x08
    Push(c, c.esi);  // 0062A868 push esi
    Push(c, 0x41000000u);  // 0062A869 push 0x41000000
    CallAt(c, 0x0011E4F0, 0x0062A873);  // 0062A86E call 0x0011E4F0
    c.eax = c.esp;  // 0062A873 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0062A875 mov [esp+0x08], esp
    W32(c.eax, 0x3u);  // 0062A879 mov dword ptr [eax], 0x03
    CallAt(c, 0x00627AB0, 0x0062A884);  // 0062A87F call 0x00627AB0
    c.esp = c.esp + 0x4u;  // 0062A884 add esp, 0x04
    Push(c, 0x810D10u);  // 0062A887 push 0x810D10
    c.ecx = c.esp + 0x8u;  // 0062A88C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0062A895);  // 0062A890 call 0x0011EB50
    Push(c, 0x0u);  // 0062A895 push 0x00
    Push(c, 0x0u);  // 0062A897 push 0x00
    Push(c, 0x0u);  // 0062A899 push 0x00
    c.eax = c.esp + 0x10u;  // 0062A89B lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0062A89F push 0xD786B4C
    Push(c, c.eax);  // 0062A8A4 push eax
    W32(c.esp + 0x28u, 0x0u);  // 0062A8A5 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x0062A8B3);  // 0062A8AD call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0062A8B3 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0062A8B6 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0062A8BA mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0062A8BC mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062A8C9);  // 0062A8C4 call 0x0011D640
    Push(c, 0x810CF4u);  // 0062A8C9 push 0x810CF4
    c.ecx = c.esp + 0x8u;  // 0062A8CE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0062A8D7);  // 0062A8D2 call 0x0011EB50
    Push(c, 0x0u);  // 0062A8D7 push 0x00
    Push(c, 0x0u);  // 0062A8D9 push 0x00
    Push(c, 0x0u);  // 0062A8DB push 0x00
    c.ecx = c.esp + 0x10u;  // 0062A8DD lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0062A8E1 push ecx
    Push(c, c.esi);  // 0062A8E2 push esi
    W32(c.esp + 0x28u, 0x1u);  // 0062A8E3 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221DCu), 0x0062A8F1);  // 0062A8EB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062A8F1 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0062A8F4 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0062A8F8 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062A905);  // 0062A900 call 0x0011D640
    Push(c, 0x7FDA48u);  // 0062A905 push 0x7FDA48
    c.ecx = c.esp + 0xCu;  // 0062A90A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0062A913);  // 0062A90E call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0062A913 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x844u);  // 0062A919 mov eax, [edx+0x844]
    Push(c, c.eax);  // 0062A91F push eax
    c.eax = c.esp + 0xCu;  // 0062A920 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0062A924 push eax
    Push(c, c.esi);  // 0062A925 push esi
    W32(c.esp + 0x20u, 0x2u);  // 0062A926 mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x922548u), 0x0062A934);  // 0062A92E call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0062A934 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 0062A937 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0062A93B mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062A948);  // 0062A943 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0062A948 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0062A94F jz 0x0062A956
        c.ecx = c.eax + 0x4u;  // 0062A951 lea ecx, [eax+0x04]
        goto loc_0062A958;  // 0062A954 jmp 0x0062A958
    }
    c.ecx = 0u;  // 0062A956 xor ecx, ecx
loc_0062A958:
    c.eax = 0x41159FEFu;  // 0062A958 mov eax, 0x41159FEF
    Push(c, c.eax);  // 0062A95D push eax
    Push(c, c.ecx);  // 0062A95E push ecx
    c.ecx = R32(c.ecx);  // 0062A95F mov ecx, [ecx]
    c.eax = c.esp;  // 0062A961 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0062A963 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0062A967 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0062A96E);  // 0062A969 call 0x0011E570
    Push(c, c.esi);  // 0062A96E push esi
    CallAt(c, R32(0x922540u), 0x0062A975);  // 0062A96F call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 0062A975 mov ecx, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 0062A979 add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 0062A97C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0062A983 pop esi
    c.esp = c.esp + 0x14u;  // 0062A984 add esp, 0x14
    return Ret(c);  // 0062A987 ret
}

// BroLvl_piano_lupo_Ev3SkiptoVehicles_RunOn_63C120 (0063C120): a piece of BroLvl_piano_lupo_Ev3SkiptoVehicles (+0xA10); the texts ev5_m13, ev6_dead_tank_skipto, m13_d; calls ScriptString_FromText, ScriptString_Copy, BroLvl_piano_lupo_VehicleEventThread; an SEH frame
void BroLvl_piano_lupo_Ev3SkiptoVehicles_RunOn_63C120(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0063C120 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0063C126 push 0xFFFFFFFF
    Push(c, 0x356A57u);  // 0063C128 push 0x356A57
    Push(c, c.eax);  // 0063C12D push eax
    c.eax = R32(0x921F04u);  // 0063C12E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0063C133 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0063C13A sub esp, 0x10
    ua = c.eax;
    Push(c, c.esi);  // 0063C13F push esi
    if (ua != 0) {  // 0063C140 jz 0x0063C147
        c.esi = c.eax + 0x4u;  // 0063C142 lea esi, [eax+0x04]
        goto loc_0063C149;  // 0063C145 jmp 0x0063C149
    }
    c.esi = 0u;  // 0063C147 xor esi, esi
loc_0063C149:
    Push(c, c.ecx);  // 0063C149 push ecx
    W32(c.esp + 0x8u, c.esp);  // 0063C14A mov [esp+0x08], esp
    c.eax = c.esp;  // 0063C14E mov eax, esp
    Push(c, c.ecx);  // 0063C150 push ecx
    c.ecx = c.esp;  // 0063C151 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0063C153 mov [esp+0x0C], esp
    Push(c, 0x811BC4u);  // 0063C157 push 0x811BC4
    W32(c.eax, 0x6u);  // 0063C15C mov dword ptr [eax], 0x06
    CallAt(c, 0x0011EB50, 0x0063C167);  // 0063C162 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063C167 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063C16C mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063C172 push eax
    Push(c, c.ecx);  // 0063C173 push ecx
    Push(c, c.ecx);  // 0063C174 push ecx
    c.ecx = c.esp;  // 0063C175 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0063C177 mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 0063C17B push 0x922E90
    W32(c.esp + 0x34u, 0x0u);  // 0063C180 mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D5E0, 0x0063C18D);  // 0063C188 call 0x0011D5E0
    c.xmm[0] = X86Xmm{};  // 0063C18D xorps xmm0, xmm0
    Push(c, c.ecx);  // 0063C190 push ecx
    c.eax = c.esp;  // 0063C191 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0063C193 mov [esp+0x24], esp
    Push(c, c.ecx);  // 0063C197 push ecx
    W32(c.eax, 0x2710u);  // 0063C198 mov dword ptr [eax], 0x2710
    W32(c.esp + 0x28u, c.esp);  // 0063C19E mov [esp+0x28], esp
    c.eax = c.esp;  // 0063C1A2 mov eax, esp
    Push(c, c.ecx);  // 0063C1A4 push ecx
    c.ecx = c.esp;  // 0063C1A5 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0063C1A7 mov [esp+0x2C], esp
    Push(c, 0x811BACu);  // 0063C1AB push 0x811BAC
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0063C1B0 mov byte ptr [esp+0x40], 0x01
    W32(c.eax, c.xmm[0].u[0]);  // 0063C1B5 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0063C1BE);  // 0063C1B9 call 0x0011EB50
    Push(c, c.ecx);  // 0063C1BE push ecx
    c.ecx = c.esp;  // 0063C1BF mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0063C1C1 mov [esp+0x34], esp
    Push(c, 0x811950u);  // 0063C1C5 push 0x811950
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 0063C1CA mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011EB50, 0x0063C1D4);  // 0063C1CF call 0x0011EB50
    c.edx = R32(c.esi);  // 0063C1D4 mov edx, [esi]
    Push(c, c.ecx);  // 0063C1D6 push ecx
    c.eax = c.esp;  // 0063C1D7 mov eax, esp
    W32(c.eax, c.edx);  // 0063C1D9 mov [eax], edx
    c.eax = c.esp + 0x38u;  // 0063C1DB lea eax, [esp+0x38]
    W32(c.esp + 0x38u, c.esp);  // 0063C1DF mov [esp+0x38], esp
    Push(c, c.eax);  // 0063C1E3 push eax
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 0063C1E4 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x006397F0, 0x0063C1F1);  // 0063C1EC call 0x006397F0
    c.ecx = R32(c.esp + 0x40u);  // 0063C1F1 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x2Cu;  // 0063C1F5 add esp, 0x2C
    W32(c.fs_base, c.ecx);  // 0063C1F8 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0063C1FF pop esi
    c.esp = c.esp + 0x1Cu;  // 0063C200 add esp, 0x1C
    return Ret(c);  // 0063C203 ret
}

// BroLvl_piano_lupo_WaitTillLoop_64EC40 (0064EC40): calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, Scr_WaitTill; the script interface's 0x922AC0, 0x922AB8, 0x9224C0; a loop; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_WaitTillLoop_64EC40(X86Context& c) {
    Push(c, c.ebp);  // 0064EC40 push ebp
    c.ebp = c.esp;  // 0064EC41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0064EC43 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x4Cu;  // 0064EC46 sub esp, 0x4C
    Push(c, c.ebx);  // 0064EC49 push ebx
    Push(c, c.esi);  // 0064EC4A push esi
    Push(c, c.edi);  // 0064EC4B push edi
    c.edi = R32(c.ebp + 0xCu);  // 0064EC4C mov edi, [ebp+0x0C]
    W32(c.esp + 0x14u, 0x9BC993AAu);  // 0064EC4F mov dword ptr [esp+0x14], 0x9BC993AA
    W32(c.esp + 0x10u, 0xDC26914Eu);  // 0064EC57 mov dword ptr [esp+0x10], 0xDC26914E
    c.ebx = 0xA47B3577u;  // 0064EC5F mov ebx, 0xA47B3577
loc_0064EC64:
    c.ecx = R32(0x921F04u);  // 0064EC64 mov ecx, [0x00921F04]
    c.eax = c.esp + 0x10u;  // 0064EC6A lea eax, [esp+0x10]
    Push(c, c.eax);  // 0064EC6E push eax
    c.ecx = c.ecx + 0x19Cu;  // 0064EC6F add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0064EC7A);  // 0064EC75 call 0x004641E0
    c.ecx = c.esp + 0x14u;  // 0064EC7A lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0064EC7E push ecx
    c.esi = c.eax;  // 0064EC7F mov esi, eax
    c.edx = c.esp + 0x10u;  // 0064EC81 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0064EC85 push edx
    c.ecx = c.esi;  // 0064EC86 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0064EC8D);  // 0064EC88 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0064EC8D mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 0064EC90 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 0064EC96 jnz 0x0064ECBF
        c.eax = c.esp + 0x18u;  // 0064EC98 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0064EC9C push eax
        c.ecx = c.esp + 0x24u;  // 0064EC9D lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0064ECA1 push ecx
        c.ecx = c.esi;  // 0064ECA2 mov ecx, esi
        W32(c.esp + 0x20u, 0x9BC993AAu);  // 0064ECA4 mov dword ptr [esp+0x20], 0x9BC993AA
        W32(c.esp + 0x24u, 0x0u);  // 0064ECAC mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x0064ECB9);  // 0064ECB4 call 0x004608A0
        c.eax = R32(c.eax);  // 0064ECB9 mov eax, [eax]
        W32(c.esp + 0xCu, c.eax);  // 0064ECBB mov [esp+0x0C], eax
    }
    c.esi = R32(c.eax + 0xCu);  // 0064ECBF mov esi, [eax+0x0C]
    c.edx = c.esp + 0x40u;  // 0064ECC2 lea edx, [esp+0x40]
    Push(c, c.edi);  // 0064ECC6 push edi
    Push(c, c.edx);  // 0064ECC7 push edx
    CallAt(c, R32(0x922AC0u), 0x0064ECCE);  // 0064ECC8 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0064ECCE mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 0064ECD0 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064ECD4 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0064ECD7 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0064ECDB mov eax, [eax+0x08]
    c.ecx = c.esp + 0x54u;  // 0064ECDE lea ecx, [esp+0x54]
    Push(c, c.edi);  // 0064ECE2 push edi
    Push(c, c.ecx);  // 0064ECE3 push ecx
    W32(c.esp + 0x40u, c.eax);  // 0064ECE4 mov [esp+0x40], eax
    CallAt(c, R32(0x922AB8u), 0x0064ECEE);  // 0064ECE8 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0064ECEE mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 0064ECF0 mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 0064ECF4 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 0064ECF7 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 0064ECFB mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 0064ECFE mov eax, [0x00921F04]
    Push(c, c.esi);  // 0064ED03 push esi
    W32(c.esp + 0x50u, c.edx);  // 0064ED04 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x95Cu);  // 0064ED08 mov eax, [eax+0x95C]
    c.ecx = c.esp + 0x3Cu;  // 0064ED0E lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0064ED12 push ecx
    c.edx = c.esp + 0x4Cu;  // 0064ED13 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0064ED17 push edx
    Push(c, 0xA47B3577u);  // 0064ED18 push 0xA47B3577
    Push(c, c.eax);  // 0064ED1D push eax
    CallAt(c, R32(0x9224C0u), 0x0064ED24);  // 0064ED1E call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0064ED24 add esp, 0x24
    Push(c, c.ebx);  // 0064ED27 push ebx
    Push(c, c.ecx);  // 0064ED28 push ecx
    c.ecx = R32(0x921F04u);  // 0064ED29 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x95Cu);  // 0064ED2F mov edx, [ecx+0x95C]
    c.eax = c.esp;  // 0064ED35 mov eax, esp
    W32(c.eax, c.edx);  // 0064ED37 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0064ED3E);  // 0064ED39 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0064ED3E add esp, 0x08
    goto loc_0064EC64;  // 0064ED41 jmp 0x0064EC64
}

// BroLvl_pianlupo_RunOn_62F9B0 (0062F9B0): calls DynArray_Resize, ScriptString_Copy, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReachEnt, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_oran_RunOn_473790, 0x00473790, of ORAN)
void BroLvl_pianlupo_RunOn_62F9B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0062F9B0 push 0xFFFFFFFF
    Push(c, 0x355D6Fu);  // 0062F9B2 push 0x355D6F
    c.eax = R32(c.fs_base);  // 0062F9B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062F9BD push eax
    W32(c.fs_base, c.esp);  // 0062F9BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0062F9C5 sub esp, 0x0C
    Push(c, c.ebx);  // 0062F9C8 push ebx
    Push(c, c.esi);  // 0062F9C9 push esi
    Push(c, c.edi);  // 0062F9CA push edi
    c.ebx = 0u;  // 0062F9CB xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 0062F9CD mov [esp+0x20], ebx
    W32(c.esp + 0xCu, c.ebx);  // 0062F9D1 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0062F9D5 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0062F9D9 mov [esp+0x14], ebx
    Push(c, 0x4u);  // 0062F9DD push 0x04
    Push(c, 0x1u);  // 0062F9DF push 0x01
    c.ecx = c.esp + 0x14u;  // 0062F9E1 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0062F9E5 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x00015A90, 0x0062F9EF);  // 0062F9EA call 0x00015A90
    c.esi = R32(c.esp + 0x28u);  // 0062F9EF mov esi, [esp+0x28]
    c.edi = R32(c.esp + 0xCu);  // 0062F9F3 mov edi, [esp+0x0C]
    c.edx = R32(c.esp + 0x34u);  // 0062F9F7 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 0062F9FB push ecx
    W32(c.edi, c.esi);  // 0062F9FC mov [edi], esi
    c.ecx = R32(0x922E84u);  // 0062F9FE mov ecx, [0x00922E84]
    c.eax = c.esp;  // 0062FA04 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0062FA06 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 0062FA0A push ecx
    W32(c.eax, c.ecx);  // 0062FA0B mov [eax], ecx
    c.eax = c.esp;  // 0062FA0D mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0062FA0F mov [esp+0x30], esp
    Push(c, c.ecx);  // 0062FA13 push ecx
    W32(c.eax, c.edx);  // 0062FA14 mov [eax], edx
    c.eax = c.esp + 0x3Cu;  // 0062FA16 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 0062FA1A mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0062FA1C mov [esp+0x34], esp
    Push(c, c.eax);  // 0062FA20 push eax
    CallAt(c, 0x0011D5E0, 0x0062FA26);  // 0062FA21 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 0062FA26 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 0062FA2A push ecx
    c.esp = c.esp - 0xCu;  // 0062FA2B sub esp, 0x0C
    c.ecx = c.esp;  // 0062FA2E mov ecx, esp
    c.edx = c.esp + 0x28u;  // 0062FA30 lea edx, [esp+0x28]
    W32(c.esp + 0x50u, c.esp);  // 0062FA34 mov [esp+0x50], esp
    Push(c, c.edx);  // 0062FA38 push edx
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 0062FA39 mov byte ptr [esp+0x40], 0x02
    W32(c.ecx, c.ebx);  // 0062FA3E mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0062FA40 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0062FA43 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0062FA4B);  // 0062FA46 call 0x0045C270
    Push(c, c.ecx);  // 0062FA4B push ecx
    c.eax = c.esp;  // 0062FA4C mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0062FA4E mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0062FA52 mov [eax], esi
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0062FA54 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0016CF80, 0x0062FA5E);  // 0062FA59 call 0x0016CF80
    Push(c, c.edi);  // 0062FA5E push edi
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0062FA5F mov byte ptr [esp+0x44], bl
    CallAt(c, 0x002F5E10, 0x0062FA68);  // 0062FA63 call 0x002F5E10
    c.esp = c.esp + 0x24u;  // 0062FA68 add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 0062FA6B lea ecx, [esp+0x30]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0062FA6F mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062FA7C);  // 0062FA77 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 0062FA7C mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 0062FA80 pop edi
    c.esi = Pop(c);  // 0062FA81 pop esi
    W32(c.fs_base, c.ecx);  // 0062FA82 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062FA89 pop ebx
    c.esp = c.esp + 0x18u;  // 0062FA8A add esp, 0x18
    return Ret(c);  // 0062FA8D ret
}

// BroLvl_piano_lupo_WaitTillLoop_604179_PIANLUPO (00604179): a piece of FUN_00603f20 (+0xF9); the texts ev6_track_swicher1, BG_PIANO_EXT_2, ev6_track_swicher2, BG_Piano_Stukas; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, BroScr_MusicStopThenPlay; the script interface's 0x9221C4; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_piano_lupo_WaitTillLoop_604019, 0x00604019, of PIANLUPO)
void BroLvl_piano_lupo_WaitTillLoop_604179_PIANLUPO(X86Context& c) {
    c.esp = c.esp;  // 00604179 lea esp, [esp]
loc_00604180:
    Push(c, 0x80DE88u);  // 00604180 push 0x80DE88
    c.ecx = c.esp + 0x14u;  // 00604185 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060418E);  // 00604189 call 0x0011EB50
    Push(c, 0x0u);  // 0060418E push 0x00
    Push(c, 0x0u);  // 00604190 push 0x00
    Push(c, 0x0u);  // 00604192 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00604194 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00604198 push 0xD786B4C
    Push(c, c.eax);  // 0060419D push eax
    W32(c.esp + 0x40u, 0x0u);  // 0060419E mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9221C4u), 0x006041AC);  // 006041A6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006041AC add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006041AF lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006041B3 mov esi, eax
    W32(c.esp + 0x2Cu, c.edi);  // 006041B5 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006041BE);  // 006041B9 call 0x0011D640
    Push(c, c.ebx);  // 006041BE push ebx
    Push(c, c.ecx);  // 006041BF push ecx
    c.eax = c.esp;  // 006041C0 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006041C2 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 006041C6 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006041CD);  // 006041C8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006041CD add esp, 0x08
    Push(c, 0x80DE2Cu);  // 006041D0 push 0x80DE2C
    c.ecx = c.esp + 0x18u;  // 006041D5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006041DE);  // 006041D9 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 006041DE lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006041E2 push ecx
    W32(c.esp + 0x30u, 0x1u);  // 006041E3 mov dword ptr [esp+0x30], 0x01
    CallAt(c, 0x00182650, 0x006041F0);  // 006041EB call 0x00182650
    c.esp = c.esp + 0x4u;  // 006041F0 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 006041F3 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.edi);  // 006041F7 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x00604200);  // 006041FB call 0x0011D640
    Push(c, 0x80DE74u);  // 00604200 push 0x80DE74
    c.ecx = c.esp + 0x1Cu;  // 00604205 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0060420E);  // 00604209 call 0x0011EB50
    Push(c, 0x0u);  // 0060420E push 0x00
    Push(c, 0x0u);  // 00604210 push 0x00
    Push(c, 0x0u);  // 00604212 push 0x00
    c.edx = c.esp + 0x24u;  // 00604214 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00604218 push 0xD786B4C
    Push(c, c.edx);  // 0060421D push edx
    W32(c.esp + 0x40u, 0x2u);  // 0060421E mov dword ptr [esp+0x40], 0x02
    CallAt(c, R32(0x9221C4u), 0x0060422C);  // 00604226 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060422C add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0060422F lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00604233 mov esi, eax
    W32(c.esp + 0x2Cu, c.edi);  // 00604235 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x0060423E);  // 00604239 call 0x0011D640
    Push(c, c.ebp);  // 0060423E push ebp
    Push(c, c.ecx);  // 0060423F push ecx
    c.eax = c.esp;  // 00604240 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00604242 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 00604246 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0060424D);  // 00604248 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0060424D add esp, 0x08
    Push(c, 0x80DE50u);  // 00604250 push 0x80DE50
    c.ecx = c.esp + 0x20u;  // 00604255 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0060425E);  // 00604259 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 0060425E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00604262 push eax
    W32(c.esp + 0x30u, 0x3u);  // 00604263 mov dword ptr [esp+0x30], 0x03
    CallAt(c, 0x00182650, 0x00604270);  // 0060426B call 0x00182650
    c.esp = c.esp + 0x4u;  // 00604270 add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 00604273 lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.edi);  // 00604277 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x00604280);  // 0060427B call 0x0011D640
    goto loc_00604180;  // 00604280 jmp 0x00604180
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00603E20) { decomp::BroLvl_piano_lupo_WaitNotify_603E20(ctx); }
DECOMP_FUNC(00604019) { decomp::BroLvl_piano_lupo_WaitTillLoop_604019(ctx); }
DECOMP_FUNC(00604710) { decomp::BroLvl_piano_lupo_Event8BunkerLines_WaitNotifyLoop_604710(ctx); }
DECOMP_FUNC(006058D0) { decomp::BroLvl_piano_lupo_WaitTillLoop_6058D0(ctx); }
DECOMP_FUNC(00607220) { decomp::BroLvl_piano_lupo_WaitLoop_607220(ctx); }
DECOMP_FUNC(0060B090) { decomp::BroLvl_piano_lupo_WaitTillLoop_60B090(ctx); }
DECOMP_FUNC(0060C130) { decomp::BroLvl_piano_lupo_WaitTill_60C130(ctx); }
DECOMP_FUNC(0060D3F0) { decomp::BroLvl_piano_lupo_WaitTill_60D3F0(ctx); }
DECOMP_FUNC(0060E210) { decomp::BroLvl_piano_lupo_WaitNotify_60E210(ctx); }
DECOMP_FUNC(00611130) { decomp::BroLvl_piano_lupo_WaitLoop_611130(ctx); }
DECOMP_FUNC(00611F10) { decomp::BroLvl_piano_lupo_WaitLoop_611F10(ctx); }
DECOMP_FUNC(00613B50) { decomp::BroLvl_piano_lupo_Event5RuinsWave3Trigger_WaitTill_613B50(ctx); }
DECOMP_FUNC(00626DD0) { decomp::BroLvl_piano_lupo_Wait_626DD0(ctx); }
DECOMP_FUNC(00627030) { decomp::BroLvl_piano_lupo_Wait_627030(ctx); }
DECOMP_FUNC(0062A850) { decomp::BroLvl_piano_lupo_Ev5TankBlowup_Wait_62A850(ctx); }
DECOMP_FUNC(0063C120) { decomp::BroLvl_piano_lupo_Ev3SkiptoVehicles_RunOn_63C120(ctx); }
DECOMP_FUNC(0064EC40) { decomp::BroLvl_piano_lupo_WaitTillLoop_64EC40(ctx); }
DECOMP_FUNC(0062F9B0) { decomp::BroLvl_pianlupo_RunOn_62F9B0(ctx); }
DECOMP_FUNC(00604179) { decomp::BroLvl_piano_lupo_WaitTillLoop_604179_PIANLUPO(ctx); }
