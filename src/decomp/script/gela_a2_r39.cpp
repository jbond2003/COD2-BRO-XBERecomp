// script / GELA mission section, agent 2 round 39: gela level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_gela_EndOn_Wait_SQD_HAW_SIT_14_SecondFloo (005C0770): calls the script interface's Scr_EndOn, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_SIT_14_SecondFloo"), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_KEL_SPD_09_StayLow"), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_KEL_Keepyourfr"), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_KEL_BLO_Getdown"), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_KEL_ENE_11_ThereTheyA"), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_BLO_MVT_01_GetTheLead"), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_SUP_05_KeepUpTheF"); in an SEH frame, its script strings released
void BroLvl_gela_EndOn_Wait_SQD_HAW_SIT_14_SecondFloo(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005C0770 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005C0776 push 0xFFFFFFFF
    Push(c, 0x34F2BFu);  // 005C0778 push 0x34F2BF
    Push(c, c.eax);  // 005C077D push eax
    c.eax = R32(0x921EBCu);  // 005C077E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005C0783 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005C078A sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 005C078F push esi
    if (ua != 0) {  // 005C0790 jz 0x005C0797
        c.eax = c.eax + 0x4u;  // 005C0792 add eax, 0x04
        goto loc_005C0799;  // 005C0795 jmp 0x005C0799
    }
    c.eax = 0u;  // 005C0797 xor eax, eax
loc_005C0799:
    c.eax = R32(c.eax);  // 005C0799 mov eax, [eax]
    Push(c, 0xD5091239u);  // 005C079B push 0xD5091239
    Push(c, c.eax);  // 005C07A0 push eax
    CallAt(c, R32(0x922188u), 0x005C07A7);  // 005C07A1 call [0x00922188]
    Push(c, 0x40400000u);  // 005C07A7 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005C07B1);  // 005C07AC call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 005C07B1 add esp, 0x0C
    Push(c, 0x80895Cu);  // 005C07B4 push 0x80895C
    c.ecx = c.esp + 0x8u;  // 005C07B9 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C07C2);  // 005C07BD call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005C07C2 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005C07C7 mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005C07CD push 0x00
    Push(c, 0x0u);  // 005C07CF push 0x00
    c.ecx = c.esp + 0xCu;  // 005C07D1 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C07D5 push ecx
    Push(c, c.eax);  // 005C07D6 push eax
    W32(c.esp + 0x24u, 0x0u);  // 005C07D7 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92220Cu), 0x005C07E5);  // 005C07DF call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005C07E5 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005C07E8 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C07EB lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C07EF mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C07F8);  // 005C07F3 call 0x0011D640
    Push(c, 0x3F800000u);  // 005C07F8 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005C0803);  // 005C07FD call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C0803 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005C0809 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C0811);  // 005C080C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C0811 add esp, 0x04
    Push(c, 0x809168u);  // 005C0814 push 0x809168
    c.ecx = c.esp + 0x8u;  // 005C0819 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C0822);  // 005C081D call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C0822 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005C0828 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005C082E push 0x00
    Push(c, 0x0u);  // 005C0830 push 0x00
    c.ecx = c.esp + 0xCu;  // 005C0832 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C0836 push ecx
    Push(c, c.eax);  // 005C0837 push eax
    W32(c.esp + 0x24u, 0x1u);  // 005C0838 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x005C0846);  // 005C0840 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C0846 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C0849 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C084D mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C0856);  // 005C0851 call 0x0011D640
    Push(c, 0x3F800000u);  // 005C0856 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005C0861);  // 005C085B call [0x00922230]
    { uint32_t ea = (uint32_t)(0x8090E4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C0861 fadd [0x008090E4]
    FstpF(c, c.esp);  // 005C0867 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C086F);  // 005C086A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C086F add esp, 0x04
    Push(c, 0x809150u);  // 005C0872 push 0x809150
    c.ecx = c.esp + 0x8u;  // 005C0877 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C0880);  // 005C087B call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C0880 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005C0886 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005C088C push 0x00
    Push(c, 0x0u);  // 005C088E push 0x00
    c.ecx = c.esp + 0xCu;  // 005C0890 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C0894 push ecx
    Push(c, c.eax);  // 005C0895 push eax
    W32(c.esp + 0x24u, 0x2u);  // 005C0896 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x92220Cu), 0x005C08A4);  // 005C089E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C08A4 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C08A7 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C08AB mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C08B4);  // 005C08AF call 0x0011D640
    Push(c, 0x3F800000u);  // 005C08B4 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005C08BF);  // 005C08B9 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C08BF fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005C08C5 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C08CD);  // 005C08C8 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C08CD add esp, 0x04
    Push(c, 0x80913Cu);  // 005C08D0 push 0x80913C
    c.ecx = c.esp + 0x8u;  // 005C08D5 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C08DE);  // 005C08D9 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C08DE mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005C08E4 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005C08EA push 0x00
    Push(c, 0x0u);  // 005C08EC push 0x00
    c.ecx = c.esp + 0xCu;  // 005C08EE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C08F2 push ecx
    Push(c, c.eax);  // 005C08F3 push eax
    W32(c.esp + 0x24u, 0x3u);  // 005C08F4 mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x92220Cu), 0x005C0902);  // 005C08FC call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C0902 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C0905 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C0909 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C0912);  // 005C090D call 0x0011D640
    Push(c, 0x3F800000u);  // 005C0912 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005C091D);  // 005C0917 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x8090E4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C091D fadd [0x008090E4]
    FstpF(c, c.esp);  // 005C0923 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C092B);  // 005C0926 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C092B add esp, 0x04
    Push(c, 0x8090C8u);  // 005C092E push 0x8090C8
    c.ecx = c.esp + 0x8u;  // 005C0933 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C093C);  // 005C0937 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C093C mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005C0942 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005C0948 push 0x00
    Push(c, 0x0u);  // 005C094A push 0x00
    c.ecx = c.esp + 0xCu;  // 005C094C lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C0950 push ecx
    Push(c, c.eax);  // 005C0951 push eax
    W32(c.esp + 0x24u, 0x4u);  // 005C0952 mov dword ptr [esp+0x24], 0x04
    CallAt(c, R32(0x92220Cu), 0x005C0960);  // 005C095A call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C0960 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C0963 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C0967 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C0970);  // 005C096B call 0x0011D640
    Push(c, 0x3F800000u);  // 005C0970 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005C097B);  // 005C0975 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C097B fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005C0981 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C0989);  // 005C0984 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C0989 add esp, 0x04
    Push(c, 0x7F5964u);  // 005C098C push 0x7F5964
    c.ecx = c.esp + 0x8u;  // 005C0991 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C099A);  // 005C0995 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C099A mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005C09A0 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005C09A6 push 0x00
    Push(c, 0x0u);  // 005C09A8 push 0x00
    c.ecx = c.esp + 0xCu;  // 005C09AA lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C09AE push ecx
    Push(c, c.eax);  // 005C09AF push eax
    W32(c.esp + 0x24u, 0x5u);  // 005C09B0 mov dword ptr [esp+0x24], 0x05
    CallAt(c, R32(0x92220Cu), 0x005C09BE);  // 005C09B8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C09BE add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C09C1 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C09C5 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C09CE);  // 005C09C9 call 0x0011D640
    Push(c, 0x3F800000u);  // 005C09CE push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005C09D9);  // 005C09D3 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x8090E4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C09D9 fadd [0x008090E4]
    FstpF(c, c.esp);  // 005C09DF fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C09E7);  // 005C09E2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C09E7 add esp, 0x04
    Push(c, 0x809120u);  // 005C09EA push 0x809120
    c.ecx = c.esp + 0xCu;  // 005C09EF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005C09F8);  // 005C09F3 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C09F8 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005C09FE mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005C0A04 push 0x00
    W32(c.esp + 0x18u, 0x6u);  // 005C0A06 mov dword ptr [esp+0x18], 0x06
    Push(c, 0x0u);  // 005C0A0E push 0x00
    c.ecx = c.esp + 0x10u;  // 005C0A10 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005C0A14 push ecx
    Push(c, c.eax);  // 005C0A15 push eax
    CallAt(c, R32(0x92220Cu), 0x005C0A1C);  // 005C0A16 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C0A1C add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005C0A1F lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 005C0A23 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C0A2C);  // 005C0A27 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 005C0A2C mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 005C0A30 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005C0A37 pop esi
    c.esp = c.esp + 0x14u;  // 005C0A38 add esp, 0x14
    return Ret(c);  // 005C0A3B ret
}

// BroLvl_gela_Event8TunnelBattle (005C3EF0): calls the script interface's GScr_GetEntArray ("trig_evnt08_tunnel_stopper"), Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE ("event8_end_battle1"), the script interface's Scr_QueueNotify, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, the script interface's GScr_ConnectPaths, BroLvl_gela_SetFriendlyChain, the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_MVT_09_PrepareToM"), the script interface's GScr_GetEntArray ("event08_tunnel_battle_chain"), the script interface's GScr_Delete (notify hashes 0xFFFFFFFF, 0xA93EF4D9, 0x3A83126F); threads of BroScr_StopManagerEntsByName_3; in an SEH frame, its script strings released
void BroLvl_gela_Event8TunnelBattle(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C3EF0 push 0xFFFFFFFF
    Push(c, 0x34F5E7u);  // 005C3EF2 push 0x34F5E7
    c.eax = R32(c.fs_base);  // 005C3EF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C3EFD push eax
    W32(c.fs_base, c.esp);  // 005C3EFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 005C3F05 sub esp, 0x30
    Push(c, c.esi);  // 005C3F08 push esi
    Push(c, c.edi);  // 005C3F09 push edi
    Push(c, 0x80966Cu);  // 005C3F0A push 0x80966C
    c.ecx = c.esp + 0xCu;  // 005C3F0F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005C3F18);  // 005C3F13 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 005C3F18 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005C3F1D push eax
    Push(c, c.ecx);  // 005C3F1E push ecx
    W32(c.esp + 0x18u, c.esp);  // 005C3F1F mov [esp+0x18], esp
    c.esi = c.esp;  // 005C3F23 mov esi, esp
    Push(c, 0x0u);  // 005C3F25 push 0x00
    Push(c, 0x0u);  // 005C3F27 push 0x00
    Push(c, 0x0u);  // 005C3F29 push 0x00
    c.eax = c.esp + 0x1Cu;  // 005C3F2B lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005C3F2F push 0xD786B4C
    Push(c, c.eax);  // 005C3F34 push eax
    W32(c.esp + 0x5Cu, 0x0u);  // 005C3F35 mov dword ptr [esp+0x5C], 0x00
    CallAt(c, R32(0x9221C4u), 0x005C3F43);  // 005C3F3D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005C3F43 add esp, 0x14
    W32(c.esi, c.eax);  // 005C3F46 mov [esi], eax
    CallAt(c, 0x0011E570, 0x005C3F4D);  // 005C3F48 call 0x0011E570
    c.edi = c.edi | 0xFFFFFFFFu;  // 005C3F4D or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 005C3F50 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 005C3F53 lea ecx, [esp+0x08]
    W32(c.esp + 0x40u, c.edi);  // 005C3F57 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x005C3F60);  // 005C3F5B call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005C3F60 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005C3F67 jz 0x005C3F6E
        c.esi = c.eax + 0x4u;  // 005C3F69 lea esi, [eax+0x04]
        goto loc_005C3F70;  // 005C3F6C jmp 0x005C3F70
    }
    c.esi = 0u;  // 005C3F6E xor esi, esi
loc_005C3F70:
    Push(c, 0x809658u);  // 005C3F70 push 0x809658
    c.ecx = c.esp + 0xCu;  // 005C3F75 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005C3F7E);  // 005C3F79 call 0x0011EB50
    Push(c, c.eax);  // 005C3F7E push eax
    Push(c, c.ecx);  // 005C3F7F push ecx
    c.ecx = R32(c.esi);  // 005C3F80 mov ecx, [esi]
    c.eax = c.esp;  // 005C3F82 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005C3F84 mov [esp+0x18], esp
    Push(c, 0x13C0D0u);  // 005C3F88 push 0x13C0D0
    Push(c, 0x0u);  // 005C3F8D push 0x00
    Push(c, 0x0u);  // 005C3F8F push 0x00
    Push(c, 0x0u);  // 005C3F91 push 0x00
    Push(c, 0x0u);  // 005C3F93 push 0x00
    W32(c.esp + 0x5Cu, 0x1u);  // 005C3F95 mov dword ptr [esp+0x5C], 0x01
    W32(c.eax, c.ecx);  // 005C3F9D mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x005C3FA4);  // 005C3F9F call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 005C3FA4 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 005C3FA7 lea ecx, [esp+0x08]
    W32(c.esp + 0x40u, c.edi);  // 005C3FAB mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x005C3FB4);  // 005C3FAF call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005C3FB4 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005C3FBB jz 0x005C3FC2
        c.eax = c.eax + 0x4u;  // 005C3FBD add eax, 0x04
        goto loc_005C3FC4;  // 005C3FC0 jmp 0x005C3FC4
    }
    c.eax = 0u;  // 005C3FC2 xor eax, eax
loc_005C3FC4:
    c.eax = R32(c.eax);  // 005C3FC4 mov eax, [eax]
    Push(c, 0xA93EF4D9u);  // 005C3FC6 push 0xA93EF4D9
    Push(c, c.eax);  // 005C3FCB push eax
    CallAt(c, R32(0x9221A4u), 0x005C3FD2);  // 005C3FCC call [0x009221A4]
    c.edx = R32(0x921EBCu);  // 005C3FD2 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8CCu);  // 005C3FD8 mov eax, [edx+0x8CC]
    Push(c, c.eax);  // 005C3FDE push eax
    c.ecx = c.esp + 0x38u;  // 005C3FDF lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005C3FE3 push ecx
    CallAt(c, R32(0x922B20u), 0x005C3FEA);  // 005C3FE4 call [0x00922B20]
    c.edx = R32(c.eax);  // 005C3FEA mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005C3FEC mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 005C3FEF mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 005C3FF3 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 005C3FF6 movss xmm2, dword ptr [esp+0x24]
    c.eax = R32(0x921EBCu);  // 005C3FFC mov eax, [0x00921EBC]
    Push(c, 0x0u);  // 005C4001 push 0x00
    Push(c, 0x0u);  // 005C4003 push 0x00
    W32(c.esp + 0x30u, c.ecx);  // 005C4005 mov [esp+0x30], ecx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 005C4009 movss xmm1, dword ptr [esp+0x30]
    W32(c.esp + 0x34u, c.edx);  // 005C400F mov [esp+0x34], edx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 005C4013 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EC28u);  // 005C4019 subss xmm0, [0x0083EC28]
    Push(c, 0x3A83126Fu);  // 005C4021 push 0x3A83126F
    c.ecx = c.esp + 0x3Cu;  // 005C4026 lea ecx, [esp+0x3C]
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 005C402A movss [esp+0x3C], xmm2
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 005C4030 movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005C4036 movss [esp+0x44], xmm0
    c.eax = R32(c.eax + 0x8CCu);  // 005C403C mov eax, [eax+0x8CC]
    Push(c, c.ecx);  // 005C4042 push ecx
    Push(c, c.eax);  // 005C4043 push eax
    CallAt(c, R32(0x922794u), 0x005C404A);  // 005C4044 call [0x00922794]
    c.edx = R32(0x921EBCu);  // 005C404A mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8CCu);  // 005C4050 mov eax, [edx+0x8CC]
    Push(c, c.eax);  // 005C4056 push eax
    CallAt(c, R32(0x922574u), 0x005C405D);  // 005C4057 call [0x00922574]
    c.esp = c.esp + 0x24u;  // 005C405D add esp, 0x24
    c.ecx = c.esp;  // 005C4060 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005C4062 mov [esp+0x14], esp
    Push(c, 0x809384u);  // 005C4066 push 0x809384
    CallAt(c, 0x0011EB50, 0x005C4070);  // 005C406B call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C4075);  // 005C4070 call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005C4075 add esp, 0x04
    Push(c, 0x80963Cu);  // 005C4078 push 0x80963C
    c.ecx = c.esp + 0xCu;  // 005C407D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005C4086);  // 005C4081 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005C4086 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005C408B mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005C4091 push 0x00
    Push(c, 0x0u);  // 005C4093 push 0x00
    c.ecx = c.esp + 0x10u;  // 005C4095 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005C4099 push ecx
    Push(c, c.eax);  // 005C409A push eax
    W32(c.esp + 0x50u, 0x2u);  // 005C409B mov dword ptr [esp+0x50], 0x02
    CallAt(c, R32(0x92220Cu), 0x005C40A9);  // 005C40A3 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C40A9 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005C40AC lea ecx, [esp+0x08]
    W32(c.esp + 0x40u, c.edi);  // 005C40B0 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x005C40B9);  // 005C40B4 call 0x0011D640
    Push(c, 0x809620u);  // 005C40B9 push 0x809620
    c.ecx = c.esp + 0x10u;  // 005C40BE lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005C40C7);  // 005C40C2 call 0x0011EB50
    Push(c, 0x0u);  // 005C40C7 push 0x00
    Push(c, 0x0u);  // 005C40C9 push 0x00
    Push(c, 0x0u);  // 005C40CB push 0x00
    c.edx = c.esp + 0x18u;  // 005C40CD lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005C40D1 push 0xD786B4C
    Push(c, c.edx);  // 005C40D6 push edx
    W32(c.esp + 0x54u, 0x3u);  // 005C40D7 mov dword ptr [esp+0x54], 0x03
    CallAt(c, R32(0x9221C4u), 0x005C40E5);  // 005C40DF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005C40E5 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005C40E8 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005C40EC mov esi, eax
    W32(c.esp + 0x40u, c.edi);  // 005C40EE mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x005C40F7);  // 005C40F2 call 0x0011D640
    Push(c, c.esi);  // 005C40F7 push esi
    CallAt(c, R32(0x922540u), 0x005C40FE);  // 005C40F8 call [0x00922540]
    c.ecx = R32(c.esp + 0x3Cu);  // 005C40FE mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x4u;  // 005C4102 add esp, 0x04
    c.edi = Pop(c);  // 005C4105 pop edi
    W32(c.fs_base, c.ecx);  // 005C4106 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005C410D pop esi
    c.esp = c.esp + 0x3Cu;  // 005C410E add esp, 0x3C
    return Ret(c);  // 005C4111 ret
}

// BroLvl_gela_SuppressLines_2 (005C9280): calls the script interface's Ent_Set29C, BroLvl_prologue_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40, the script interface's Ent_Set29C, the script interface's GScr_PlaySound ("artillery_water"), the script interface's GScr_PlaySound ("vehicle_explode"), Scr_WaitFrames, the script interface's GScr_SetEntFlag400, the script interface's Scr_QueueNotify, the script interface's Scr_RandomInt, the script interface's GScr_PlaySoundWithNotify ("SQD_DEN_SUP_06_LetEmHaveI"), the script interface's GScr_PlaySoundWithNotify ("SQD_BLO_SUP_01_DontLetUp"), the script interface's GScr_PlaySoundWithNotify ("SQD_BLO_SPD_04_HeadsDown"), Scr_Wait, the script interface's GScr_FreeSound (notify hashes 0xFFFFFFFF, 0x8989EF2C, 0x40000000); in an SEH frame, its script strings released
void BroLvl_gela_SuppressLines_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005C9280 push 0xFFFFFFFF
    Push(c, 0x34FB31u);  // 005C9282 push 0x34FB31
    c.eax = R32(c.fs_base);  // 005C9287 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C928D push eax
    W32(c.fs_base, c.esp);  // 005C928E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 005C9295 sub esp, 0x18
    c.eax = R32(0x922EC0u);  // 005C9298 mov eax, [0x00922EC0]
    Push(c, c.ebx);  // 005C929D push ebx
    Push(c, c.esi);  // 005C929E push esi
    c.esi = R32(c.esp + 0x30u);  // 005C929F mov esi, [esp+0x30]
    Push(c, c.edi);  // 005C92A3 push edi
    Push(c, 0x1u);  // 005C92A4 push 0x01
    Push(c, c.esi);  // 005C92A6 push esi
    c.edi = 0xBB8u;  // 005C92A7 mov edi, 0xBB8
    W32(c.esp + 0x14u, c.eax);  // 005C92AC mov [esp+0x14], eax
    W32(c.esp + 0x24u, 0x0u);  // 005C92B0 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92255Cu), 0x005C92BE);  // 005C92B8 call [0x0092255C]
    c.esp = c.esp + 0x8u;  // 005C92BE add esp, 0x08
    c.ebx = 0xCE270885u;  // 005C92C1 mov ebx, 0xCE270885
loc_005C92C6:
    c.ecx = c.esp + 0x1Cu;  // 005C92C6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005C92CA push ecx
    c.edx = c.esp + 0x10u;  // 005C92CB lea edx, [esp+0x10]
    Push(c, c.edx);  // 005C92CF push edx
    Push(c, c.ebx);  // 005C92D0 push ebx
    Push(c, c.ecx);  // 005C92D1 push ecx
    c.eax = c.esp;  // 005C92D2 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005C92D4 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 005C92D8 mov [eax], esi
    CallAt(c, 0x0045CF40, 0x005C92DF);  // 005C92DA call 0x0045CF40
    c.edi = c.edi - R32(c.esp + 0x1Cu);  // 005C92DF sub edi, [esp+0x1C]
    c.eax = 0u;  // 005C92E3 xor eax, eax
    c.esp = c.esp + 0x10u;  // 005C92E5 add esp, 0x10
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(0x3E9u)) ? 1u : 0u);  // 005C92EE setnle al
    if (c.eax != 0) goto loc_005C92C6;  // 005C92F3 jnz 0x005C92C6
    Push(c, c.eax);  // 005C92F5 push eax
    Push(c, c.esi);  // 005C92F6 push esi
    CallAt(c, R32(0x92255Cu), 0x005C92FD);  // 005C92F7 call [0x0092255C]
    c.esp = c.esp + 0x8u;  // 005C92FD add esp, 0x08
    Push(c, 0x7F7ABCu);  // 005C9300 push 0x7F7ABC
    c.ecx = c.esp + 0x10u;  // 005C9305 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005C930E);  // 005C9309 call 0x0011EB50
    Push(c, 0x0u);  // 005C930E push 0x00
    Push(c, 0x0u);  // 005C9310 push 0x00
    Push(c, 0x0u);  // 005C9312 push 0x00
    c.eax = c.esp + 0x18u;  // 005C9314 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005C9318 push eax
    Push(c, c.esi);  // 005C9319 push esi
    W32(c.esp + 0x40u, 0x0u);  // 005C931A mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9221DCu), 0x005C9328);  // 005C9322 call [0x009221DC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005C9328 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005C932B add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005C932E lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.edi);  // 005C9332 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x005C933B);  // 005C9336 call 0x0011D640
    Push(c, 0x7F4E40u);  // 005C933B push 0x7F4E40
    c.ecx = c.esp + 0x10u;  // 005C9340 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005C9349);  // 005C9344 call 0x0011EB50
    Push(c, 0x0u);  // 005C9349 push 0x00
    Push(c, 0x0u);  // 005C934B push 0x00
    Push(c, 0x0u);  // 005C934D push 0x00
    c.ecx = c.esp + 0x18u;  // 005C934F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005C9353 push ecx
    Push(c, c.esi);  // 005C9354 push esi
    W32(c.esp + 0x40u, 0x1u);  // 005C9355 mov dword ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221DCu), 0x005C9363);  // 005C935D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005C9363 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005C9366 lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 005C936A mov ebx, eax
    W32(c.esp + 0x2Cu, c.edi);  // 005C936C mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x005C9375);  // 005C9370 call 0x0011D640
    Push(c, 0x0u);  // 005C9375 push 0x00
    CallAt(c, 0x0011E540, 0x005C937C);  // 005C9377 call 0x0011E540
    Push(c, c.esi);  // 005C937C push esi
    CallAt(c, R32(0x922568u), 0x005C9383);  // 005C937D call [0x00922568]
    Push(c, 0x8989EF2Cu);  // 005C9383 push 0x8989EF2C
    Push(c, c.esi);  // 005C9388 push esi
    CallAt(c, R32(0x9221A4u), 0x005C938F);  // 005C9389 call [0x009221A4]
    Push(c, 0x7u);  // 005C938F push 0x07
    CallAt(c, R32(0x92222Cu), 0x005C9397);  // 005C9391 call [0x0092222C]
    c.esp = c.esp + 0x14u;  // 005C9397 add esp, 0x14
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 005C939A sub eax, 0x00
    if (ua != ub) {  // 005C939D jz 0x005C9419
        c.eax = c.eax - 1u;  // 005C939F dec eax
        if (c.eax != 0) {  // 005C93A0 jz 0x005C93E1
            c.eax = c.eax - 1u;  // 005C93A2 dec eax
            if (c.eax != 0) goto loc_005C945B;  // 005C93A3 jnz 0x005C945B
            Push(c, 0x80A464u);  // 005C93A9 push 0x80A464
            c.ecx = c.esp + 0x14u;  // 005C93AE lea ecx, [esp+0x14]
            CallAt(c, 0x0011EB50, 0x005C93B7);  // 005C93B2 call 0x0011EB50
            c.edx = R32(0x921EBCu);  // 005C93B7 mov edx, [0x00921EBC]
            c.eax = R32(c.edx + 0x8B8u);  // 005C93BD mov eax, [edx+0x8B8]
            Push(c, 0x0u);  // 005C93C3 push 0x00
            Push(c, 0x0u);  // 005C93C5 push 0x00
            c.ecx = c.esp + 0x18u;  // 005C93C7 lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 005C93CB push ecx
            Push(c, c.eax);  // 005C93CC push eax
            W32(c.esp + 0x3Cu, 0x4u);  // 005C93CD mov dword ptr [esp+0x3C], 0x04
            CallAt(c, R32(0x92220Cu), 0x005C93DB);  // 005C93D5 call [0x0092220C]
            c.ecx = c.esp + 0x20u;  // 005C93DB lea ecx, [esp+0x20]
            goto loc_005C944F;  // 005C93DF jmp 0x005C944F
        }
        Push(c, 0x80A448u);  // 005C93E1 push 0x80A448
        c.ecx = c.esp + 0x18u;  // 005C93E6 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x005C93EF);  // 005C93EA call 0x0011EB50
        c.edx = R32(0x921EBCu);  // 005C93EF mov edx, [0x00921EBC]
        c.eax = R32(c.edx + 0x848u);  // 005C93F5 mov eax, [edx+0x848]
        Push(c, 0x0u);  // 005C93FB push 0x00
        Push(c, 0x0u);  // 005C93FD push 0x00
        c.ecx = c.esp + 0x1Cu;  // 005C93FF lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 005C9403 push ecx
        Push(c, c.eax);  // 005C9404 push eax
        W32(c.esp + 0x3Cu, 0x3u);  // 005C9405 mov dword ptr [esp+0x3C], 0x03
        CallAt(c, R32(0x92220Cu), 0x005C9413);  // 005C940D call [0x0092220C]
        c.ecx = c.esp + 0x24u;  // 005C9413 lea ecx, [esp+0x24]
        goto loc_005C944F;  // 005C9417 jmp 0x005C944F
    }
    Push(c, 0x80A42Cu);  // 005C9419 push 0x80A42C
    c.ecx = c.esp + 0x1Cu;  // 005C941E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005C9427);  // 005C9422 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C9427 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005C942D mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005C9433 push 0x00
    Push(c, 0x0u);  // 005C9435 push 0x00
    c.ecx = c.esp + 0x20u;  // 005C9437 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005C943B push ecx
    Push(c, c.eax);  // 005C943C push eax
    W32(c.esp + 0x3Cu, 0x2u);  // 005C943D mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x92220Cu), 0x005C944B);  // 005C9445 call [0x0092220C]
    c.ecx = c.esp + 0x28u;  // 005C944B lea ecx, [esp+0x28]
loc_005C944F:
    c.esp = c.esp + 0x10u;  // 005C944F add esp, 0x10
    W32(c.esp + 0x2Cu, c.edi);  // 005C9452 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x005C945B);  // 005C9456 call 0x0011D640
loc_005C945B:
    Push(c, 0x40000000u);  // 005C945B push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005C9465);  // 005C9460 call 0x0011E4F0
    Push(c, c.ebx);  // 005C9465 push ebx
    CallAt(c, R32(0x9221F4u), 0x005C946C);  // 005C9466 call [0x009221F4]
    c.ecx = R32(c.esp + 0x2Cu);  // 005C946C mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 005C9470 add esp, 0x08
    c.edi = Pop(c);  // 005C9473 pop edi
    c.esi = Pop(c);  // 005C9474 pop esi
    W32(c.fs_base, c.ecx);  // 005C9475 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005C947C pop ebx
    c.esp = c.esp + 0x24u;  // 005C947D add esp, 0x24
    return Ret(c);  // 005C9480 ret
}

// BroLvl_gela_Event2DeleteDenley (005CB7C0): calls the script interface's GScr_GetNode ("targetname", "nod_event02_igc_denly_delete"), the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("goal"), the script interface's GScr_Delete, Scr_WaitFrames, Scr_GetEntArray ("clear_squad_array"), Scr_WaitFrames, DynArray_Resize (4 times); sets to 1 the byte +0x2C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_Event2DeleteDenley(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005CB7C0 push 0xFFFFFFFF
    Push(c, 0x34FE1Fu);  // 005CB7C2 push 0x34FE1F
    c.eax = R32(c.fs_base);  // 005CB7C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005CB7CD push eax
    W32(c.fs_base, c.esp);  // 005CB7CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005CB7D5 sub esp, 0x10
    Push(c, c.esi);  // 005CB7D8 push esi
    Push(c, 0x82DDA8u);  // 005CB7D9 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 005CB7DE lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005CB7E7);  // 005CB7E2 call 0x0011EB50
    Push(c, 0x80A830u);  // 005CB7E7 push 0x80A830
    c.ecx = c.esp + 0x8u;  // 005CB7EC lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, 0x0u);  // 005CB7F0 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011EB50, 0x005CB7FD);  // 005CB7F8 call 0x0011EB50
    Push(c, 0x0u);  // 005CB7FD push 0x00
    Push(c, 0x0u);  // 005CB7FF push 0x00
    c.eax = c.esp + 0x10u;  // 005CB801 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005CB805 push eax
    c.ecx = c.esp + 0x10u;  // 005CB806 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005CB80A push ecx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 005CB80B mov byte ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221CCu), 0x005CB816);  // 005CB810 call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005CB816 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005CB819 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0xCu, c.eax);  // 005CB81E mov [esp+0x0C], eax
    if (ua == ub) {  // 005CB822 jnz 0x005CB82C
        W32(c.esp + 0xCu, 0x0u);  // 005CB824 mov dword ptr [esp+0x0C], 0x00
    }
    c.ecx = c.esp + 0x4u;  // 005CB82C lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 005CB830 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x005CB83A);  // 005CB835 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 005CB83A lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 005CB83E mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005CB847);  // 005CB842 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CB847 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8B8u);  // 005CB84D mov eax, [edx+0x8B8]
    c.ecx = c.esp + 0xCu;  // 005CB853 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005CB857 push ecx
    Push(c, c.eax);  // 005CB858 push eax
    CallAt(c, R32(0x922688u), 0x005CB85F);  // 005CB859 call [0x00922688]
    c.edx = R32(0x921EBCu);  // 005CB85F mov edx, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005CB865 add esp, 0x08
    Push(c, 0x83AD18u);  // 005CB868 push 0x83AD18
    Push(c, c.ecx);  // 005CB86D push ecx
    c.ecx = R32(c.edx + 0x8B8u);  // 005CB86E mov ecx, [edx+0x8B8]
    c.eax = c.esp;  // 005CB874 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005CB876 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 005CB87A mov [eax], ecx
    CallAt(c, 0x0011E750, 0x005CB881);  // 005CB87C call 0x0011E750
    c.edx = R32(0x921EBCu);  // 005CB881 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8B8u);  // 005CB887 mov eax, [edx+0x8B8]
    Push(c, c.eax);  // 005CB88D push eax
    CallAt(c, R32(0x922540u), 0x005CB894);  // 005CB88E call [0x00922540]
    Push(c, 0x0u);  // 005CB894 push 0x00
    CallAt(c, 0x0011E540, 0x005CB89B);  // 005CB896 call 0x0011E540
    c.esp = c.esp + 0x10u;  // 005CB89B add esp, 0x10
    Push(c, 0x80A2ECu);  // 005CB89E push 0x80A2EC
    c.ecx = c.esp + 0x14u;  // 005CB8A3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CB8AC);  // 005CB8A7 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005CB8AC mov ecx, [0x00921EBC]
    Push(c, 0x0u);  // 005CB8B2 push 0x00
    c.ecx = c.ecx + 0x8ACu;  // 005CB8B4 add ecx, 0x8AC
    Push(c, c.ecx);  // 005CB8BA push ecx
    c.eax = 0x2D36ED4Eu;  // 005CB8BB mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005CB8C0 push eax
    c.edx = c.esp + 0x1Cu;  // 005CB8C1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005CB8C5 push edx
    W32(c.esp + 0x2Cu, 0x2u);  // 005CB8C6 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011F5D0, 0x005CB8D3);  // 005CB8CE call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005CB8D3 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CB8D6 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.esi);  // 005CB8DA mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005CB8E3);  // 005CB8DE call 0x0011D640
    Push(c, 0x0u);  // 005CB8E3 push 0x00
    CallAt(c, 0x0011E540, 0x005CB8EA);  // 005CB8E5 call 0x0011E540
    c.esi = R32(0x921EBCu);  // 005CB8EA mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005CB8F0 mov eax, [esi+0x8B4]
    c.esi = c.esi + 0x8ACu;  // 005CB8F6 add esi, 0x8AC
    c.esp = c.esp + 0x4u;  // 005CB8FC add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 005CB901 jnbe 0x005CB90E
        Push(c, 0x4u);  // 005CB903 push 0x04
        Push(c, 0x1u);  // 005CB905 push 0x01
        c.ecx = c.esi;  // 005CB907 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CB90E);  // 005CB909 call 0x00015A90
    }
    c.eax = R32(0x921EBCu);  // 005CB90E mov eax, [0x00921EBC]
    c.esi = R32(c.esi);  // 005CB913 mov esi, [esi]
    c.ecx = R32(c.eax + 0x864u);  // 005CB915 mov ecx, [eax+0x864]
    W32(c.esi, c.ecx);  // 005CB91B mov [esi], ecx
    c.esi = R32(0x921EBCu);  // 005CB91D mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005CB923 mov eax, [esi+0x8B4]
    c.esi = c.esi + 0x8ACu;  // 005CB929 add esi, 0x8AC
    if (c.eax <= 0x1u) {  // 005CB932 jnbe 0x005CB93F
        Push(c, 0x5u);  // 005CB934 push 0x05
        Push(c, 0x2u);  // 005CB936 push 0x02
        c.ecx = c.esi;  // 005CB938 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CB93F);  // 005CB93A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005CB93F mov eax, [esi]
    c.edx = R32(0x921EBCu);  // 005CB941 mov edx, [0x00921EBC]
    c.ecx = R32(c.edx + 0x848u);  // 005CB947 mov ecx, [edx+0x848]
    c.eax = c.eax + 0x4u;  // 005CB94D add eax, 0x04
    W32(c.eax, c.ecx);  // 005CB950 mov [eax], ecx
    c.esi = R32(0x921EBCu);  // 005CB952 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005CB958 mov eax, [esi+0x8B4]
    c.esi = c.esi + 0x8ACu;  // 005CB95E add esi, 0x8AC
    if (c.eax <= 0x2u) {  // 005CB967 jnbe 0x005CB974
        Push(c, 0x6u);  // 005CB969 push 0x06
        Push(c, 0x3u);  // 005CB96B push 0x03
        c.ecx = c.esi;  // 005CB96D mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CB974);  // 005CB96F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005CB974 mov eax, [esi]
    c.edx = R32(0x921EBCu);  // 005CB976 mov edx, [0x00921EBC]
    c.ecx = R32(c.edx + 0x840u);  // 005CB97C mov ecx, [edx+0x840]
    c.eax = c.eax + 0x8u;  // 005CB982 add eax, 0x08
    W32(c.eax, c.ecx);  // 005CB985 mov [eax], ecx
    c.eax = R32(0x921EBCu);  // 005CB987 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005CB98C mov ecx, [eax+0x8B4]
    ua = c.ecx; ub = 0x3u;
    c.esi = c.eax + 0x8ACu;  // 005CB995 lea esi, [eax+0x8AC]
    if (ua > ub) {  // 005CB99B jbe 0x005CB9BA
        c.esi = R32(c.esi);  // 005CB99D mov esi, [esi]
        c.edx = R32(c.eax + 0x8A4u);  // 005CB99F mov edx, [eax+0x8A4]
        c.esi = c.esi + 0xCu;  // 005CB9A5 add esi, 0x0C
        W32(c.esi, c.edx);  // 005CB9A8 mov [esi], edx
        c.ecx = R32(c.esp + 0x14u);  // 005CB9AA mov ecx, [esp+0x14]
        W32(c.fs_base, c.ecx);  // 005CB9AE mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 005CB9B5 pop esi
        c.esp = c.esp + 0x1Cu;  // 005CB9B6 add esp, 0x1C
        return Ret(c);  // 005CB9B9 ret
    }
    Push(c, 0x7u);  // 005CB9BA push 0x07
    Push(c, 0x4u);  // 005CB9BC push 0x04
    c.ecx = c.esi;  // 005CB9BE mov ecx, esi
    CallAt(c, 0x00015A90, 0x005CB9C5);  // 005CB9C0 call 0x00015A90
    c.esi = R32(c.esi);  // 005CB9C5 mov esi, [esi]
    c.eax = R32(0x921EBCu);  // 005CB9C7 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8A4u);  // 005CB9CC mov ecx, [eax+0x8A4]
    c.esi = c.esi + 0xCu;  // 005CB9D2 add esi, 0x0C
    W32(c.esi, c.ecx);  // 005CB9D5 mov [esi], ecx
    c.ecx = R32(c.esp + 0x14u);  // 005CB9D7 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 005CB9DB mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005CB9E2 pop esi
    c.esp = c.esp + 0x1Cu;  // 005CB9E3 add esp, 0x1C
    return Ret(c);  // 005CB9E6 ret
}

// BroLvl_gela_QueueNotify_GetNode_targetname (005D3CE0): calls the script interface's Scr_QueueNotify, the script interface's GScr_GetNode ("targetname", "tillman_end_dialogue"), the script interface's GScr_GetNode ("targetname", "hawkins_end_dialogue"), the script interface's ScrSentient_SetFloat_18 (2 times), Scr_WaitFrames, the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("goal"), the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("goal"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0xBD2158A0, 0x40A00000, 0xE120B7B9); sets to 1 the byte +0x2C of an object it holds (the level object for a notify); threads of BroLvl_gela_ObjectiveThread, BroLvl_gela_EndScene; in an SEH frame, its script strings released
void BroLvl_gela_QueueNotify_GetNode_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005D3CE0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005D3CE6 push 0xFFFFFFFF
    Push(c, 0x350785u);  // 005D3CE8 push 0x350785
    Push(c, c.eax);  // 005D3CED push eax
    c.eax = R32(0x921EBCu);  // 005D3CEE mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005D3CF3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005D3CFA sub esp, 0x10
    ua = c.eax;
    Push(c, c.esi);  // 005D3CFF push esi
    if (ua != 0) {  // 005D3D00 jz 0x005D3D07
        c.eax = c.eax + 0x4u;  // 005D3D02 add eax, 0x04
        goto loc_005D3D09;  // 005D3D05 jmp 0x005D3D09
    }
    c.eax = 0u;  // 005D3D07 xor eax, eax
loc_005D3D09:
    c.eax = R32(c.eax);  // 005D3D09 mov eax, [eax]
    Push(c, 0xBD2158A0u);  // 005D3D0B push 0xBD2158A0
    Push(c, c.eax);  // 005D3D10 push eax
    CallAt(c, R32(0x9221A4u), 0x005D3D17);  // 005D3D11 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005D3D17 add esp, 0x08
    Push(c, 0x82DDA8u);  // 005D3D1A push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 005D3D1F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005D3D28);  // 005D3D23 call 0x0011EB50
    Push(c, 0x80B554u);  // 005D3D28 push 0x80B554
    c.ecx = c.esp + 0x8u;  // 005D3D2D lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, 0x0u);  // 005D3D31 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011EB50, 0x005D3D3E);  // 005D3D39 call 0x0011EB50
    Push(c, 0x0u);  // 005D3D3E push 0x00
    Push(c, 0x0u);  // 005D3D40 push 0x00
    c.eax = c.esp + 0x10u;  // 005D3D42 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005D3D46 push eax
    c.ecx = c.esp + 0x10u;  // 005D3D47 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005D3D4B push ecx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 005D3D4C mov byte ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221CCu), 0x005D3D57);  // 005D3D51 call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005D3D57 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005D3D5A add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0xCu, c.eax);  // 005D3D5F mov [esp+0x0C], eax
    if (ua == ub) {  // 005D3D63 jnz 0x005D3D6D
        W32(c.esp + 0xCu, 0x0u);  // 005D3D65 mov dword ptr [esp+0x0C], 0x00
    }
    c.ecx = c.esp + 0x4u;  // 005D3D6D lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 005D3D71 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x005D3D7B);  // 005D3D76 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 005D3D7B lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 005D3D7F mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005D3D88);  // 005D3D83 call 0x0011D640
    Push(c, 0x82DDA8u);  // 005D3D88 push 0x82DDA8
    c.ecx = c.esp + 0x8u;  // 005D3D8D lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005D3D96);  // 005D3D91 call 0x0011EB50
    Push(c, 0x80B53Cu);  // 005D3D96 push 0x80B53C
    c.ecx = c.esp + 0xCu;  // 005D3D9B lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, 0x2u);  // 005D3D9F mov dword ptr [esp+0x20], 0x02
    CallAt(c, 0x0011EB50, 0x005D3DAC);  // 005D3DA7 call 0x0011EB50
    Push(c, 0x0u);  // 005D3DAC push 0x00
    Push(c, 0x0u);  // 005D3DAE push 0x00
    c.edx = c.esp + 0xCu;  // 005D3DB0 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005D3DB4 push edx
    c.eax = c.esp + 0x14u;  // 005D3DB5 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005D3DB9 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 005D3DBA mov byte ptr [esp+0x2C], 0x03
    CallAt(c, R32(0x9221CCu), 0x005D3DC5);  // 005D3DBF call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005D3DC5 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x10u, c.eax);  // 005D3DCA mov [esp+0x10], eax
    if (ua == ub) {  // 005D3DCE jnz 0x005D3DD8
        W32(c.esp + 0x10u, 0x0u);  // 005D3DD0 mov dword ptr [esp+0x10], 0x00
    }
    c.ecx = c.esp + 0x8u;  // 005D3DD8 lea ecx, [esp+0x08]
    W8(c.esp + 0x1Cu, uint8_t(0x2u));  // 005D3DDC mov byte ptr [esp+0x1C], 0x02
    CallAt(c, 0x0011D640, 0x005D3DE6);  // 005D3DE1 call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 005D3DE6 lea ecx, [esp+0x04]
    W32(c.esp + 0x1Cu, c.esi);  // 005D3DEA mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005D3DF3);  // 005D3DEE call 0x0011D640
    c.ecx = R32(0x921EBCu);  // 005D3DF3 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x844u);  // 005D3DF9 mov edx, [ecx+0x844]
    Push(c, 0x40A00000u);  // 005D3DFF push 0x40A00000
    Push(c, c.edx);  // 005D3E04 push edx
    CallAt(c, R32(0x922DF4u), 0x005D3E0B);  // 005D3E05 call [0x00922DF4]
    c.eax = R32(0x921EBCu);  // 005D3E0B mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x864u);  // 005D3E10 mov ecx, [eax+0x864]
    Push(c, 0x40A00000u);  // 005D3E16 push 0x40A00000
    Push(c, c.ecx);  // 005D3E1B push ecx
    CallAt(c, R32(0x922DF4u), 0x005D3E22);  // 005D3E1C call [0x00922DF4]
    Push(c, 0x1u);  // 005D3E22 push 0x01
    CallAt(c, 0x0011E540, 0x005D3E29);  // 005D3E24 call 0x0011E540
    c.edx = R32(0x921EBCu);  // 005D3E29 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x844u);  // 005D3E2F mov eax, [edx+0x844]
    c.ecx = c.esp + 0x20u;  // 005D3E35 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005D3E39 push ecx
    Push(c, c.eax);  // 005D3E3A push eax
    CallAt(c, R32(0x922688u), 0x005D3E41);  // 005D3E3B call [0x00922688]
    c.edx = R32(0x921EBCu);  // 005D3E41 mov edx, [0x00921EBC]
    c.esp = c.esp + 0x1Cu;  // 005D3E47 add esp, 0x1C
    Push(c, 0x83AD18u);  // 005D3E4A push 0x83AD18
    Push(c, c.ecx);  // 005D3E4F push ecx
    c.ecx = R32(c.edx + 0x844u);  // 005D3E50 mov ecx, [edx+0x844]
    c.eax = c.esp;  // 005D3E56 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005D3E58 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 005D3E5C mov [eax], ecx
    CallAt(c, 0x0011E750, 0x005D3E63);  // 005D3E5E call 0x0011E750
    c.edx = R32(0x921EBCu);  // 005D3E63 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005D3E69 mov eax, [edx+0x864]
    c.ecx = c.esp + 0x18u;  // 005D3E6F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005D3E73 push ecx
    Push(c, c.eax);  // 005D3E74 push eax
    CallAt(c, R32(0x922688u), 0x005D3E7B);  // 005D3E75 call [0x00922688]
    c.edx = R32(0x921EBCu);  // 005D3E7B mov edx, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005D3E81 add esp, 0x10
    Push(c, 0x83AD18u);  // 005D3E84 push 0x83AD18
    Push(c, c.ecx);  // 005D3E89 push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005D3E8A mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005D3E90 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005D3E92 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 005D3E96 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x005D3E9D);  // 005D3E98 call 0x0011E750
    c.eax = R32(0x921EBCu);  // 005D3E9D mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005D3EA2 add esp, 0x08
    if (c.eax != 0) {  // 005D3EA7 jz 0x005D3EAE
        c.eax = c.eax + 0x4u;  // 005D3EA9 add eax, 0x04
        goto loc_005D3EB0;  // 005D3EAC jmp 0x005D3EB0
    }
    c.eax = 0u;  // 005D3EAE xor eax, eax
loc_005D3EB0:
    c.edx = R32(c.eax);  // 005D3EB0 mov edx, [eax]
    Push(c, 0xE120B7B9u);  // 005D3EB2 push 0xE120B7B9
    Push(c, c.edx);  // 005D3EB7 push edx
    CallAt(c, R32(0x9221A4u), 0x005D3EBE);  // 005D3EB8 call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005D3EBE mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005D3EC3 add esp, 0x08
    if (c.eax != 0) {  // 005D3EC8 jz 0x005D3ECF
        c.eax = c.eax + 0x4u;  // 005D3ECA add eax, 0x04
        goto loc_005D3ED1;  // 005D3ECD jmp 0x005D3ED1
    }
    c.eax = 0u;  // 005D3ECF xor eax, eax
loc_005D3ED1:
    c.esi = R32(c.eax);  // 005D3ED1 mov esi, [eax]
    Push(c, 0x10u);  // 005D3ED3 push 0x10
    CallAt(c, R32(0x922928u), 0x005D3EDB);  // 005D3ED5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D3EDB add esp, 0x04
    if (c.eax != 0) {  // 005D3EE0 jz 0x005D3EFB
        W32(c.eax, 0x7F4A1Cu);  // 005D3EE2 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x5BCA20u);  // 005D3EE8 mov dword ptr [eax+0x04], 0x5BCA20
        W32(c.eax + 0x8u, c.esi);  // 005D3EEF mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x11u);  // 005D3EF2 mov dword ptr [eax+0x0C], 0x11
        goto loc_005D3EFD;  // 005D3EF9 jmp 0x005D3EFD
    }
    c.eax = 0u;  // 005D3EFB xor eax, eax
loc_005D3EFD:
    Push(c, 0x0u);  // 005D3EFD push 0x00
    Push(c, c.eax);  // 005D3EFF push eax
    Push(c, c.esi);  // 005D3F00 push esi
    Push(c, 0x0u);  // 005D3F01 push 0x00
    Push(c, 0x0u);  // 005D3F03 push 0x00
    Push(c, 0x0u);  // 005D3F05 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D3F0D);  // 005D3F07 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005D3F0D mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005D3F12 add esp, 0x18
    if (c.eax != 0) {  // 005D3F17 jz 0x005D3F1E
        c.eax = c.eax + 0x4u;  // 005D3F19 add eax, 0x04
        goto loc_005D3F20;  // 005D3F1C jmp 0x005D3F20
    }
    c.eax = 0u;  // 005D3F1E xor eax, eax
loc_005D3F20:
    c.esi = R32(c.eax);  // 005D3F20 mov esi, [eax]
    Push(c, 0xCu);  // 005D3F22 push 0x0C
    CallAt(c, R32(0x922928u), 0x005D3F2A);  // 005D3F24 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D3F2A add esp, 0x04
    if (c.eax != 0) {  // 005D3F2F jz 0x005D3F43
        W32(c.eax, 0x7F5BA0u);  // 005D3F31 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C5E10u);  // 005D3F37 mov dword ptr [eax+0x04], 0x5C5E10
        W32(c.eax + 0x8u, c.esi);  // 005D3F3E mov [eax+0x08], esi
        goto loc_005D3F45;  // 005D3F41 jmp 0x005D3F45
    }
    c.eax = 0u;  // 005D3F43 xor eax, eax
loc_005D3F45:
    Push(c, 0x0u);  // 005D3F45 push 0x00
    Push(c, c.eax);  // 005D3F47 push eax
    Push(c, c.esi);  // 005D3F48 push esi
    Push(c, 0x0u);  // 005D3F49 push 0x00
    Push(c, 0x0u);  // 005D3F4B push 0x00
    Push(c, 0x0u);  // 005D3F4D push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D3F55);  // 005D3F4F call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 005D3F55 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 005D3F59 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 005D3F5C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005D3F63 pop esi
    c.esp = c.esp + 0x1Cu;  // 005D3F64 add esp, 0x1C
    return Ret(c);  // 005D3F67 ret
}

// BroLvl_gela_CheckpointIntroEnd (005DE860): calls ScrCall_GScr_GetCvar ("checkpoint"), the script interface's ScrIface_Alloc ("event00_igc_end"), the script interface's Scr_CreateThread, the script interface's GScr_PlayerAllowPmFlag200000, the script interface's GScr_PlayerAllowPmFlag100000, the script interface's GScr_PlayerAllowPmFlag80000, the script interface's Client_SetFlag400000, the script interface's Client_SetFlag800000, the script interface's Ent_Set29C, the script interface's GScr_Unlink, Scr_WaitFrames, the script interface's Vehicle_MakeUsable, the script interface's Ent_UseBy, the script interface's Ent_Set29C, the script interface's Ent_SetFlag100000, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_SaveCheckpoint ("event00_igc_end"); threads of BroScr_LetterboxFadeOn; in an SEH frame, its script strings released
void BroLvl_gela_CheckpointIntroEnd(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005DE860 push 0xFFFFFFFF
    Push(c, 0x3512DAu);  // 005DE862 push 0x3512DA
    c.eax = R32(c.fs_base);  // 005DE867 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DE86D push eax
    W32(c.fs_base, c.esp);  // 005DE86E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005DE875 push ecx
    Push(c, c.ebx);  // 005DE876 push ebx
    Push(c, c.esi);  // 005DE877 push esi
    c.eax = c.esp + 0x8u;  // 005DE878 lea eax, [esp+0x08]
    Push(c, 0x8353B8u);  // 005DE87C push 0x8353B8
    Push(c, c.eax);  // 005DE881 push eax
    CallAt(c, 0x0011A6B0, 0x005DE887);  // 005DE882 call 0x0011A6B0
    Push(c, 0x80C3CCu);  // 005DE887 push 0x80C3CC
    Push(c, c.eax);  // 005DE88C push eax
    W32(c.esp + 0x24u, 0x0u);  // 005DE88D mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D7C0, 0x005DE89A);  // 005DE895 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 005DE89A add esp, 0x10
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005DE89D mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 005DE89F neg bl
    SetLow8(c.ebx, (c.ebx & 0xFF) != 0 ? 0xFFu : 0u);  // 005DE8A1 sbb bl, bl (the carry of neg bl: it was not 0)
    c.ecx = c.esp + 0x8u;  // 005DE8A3 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 005DE8A7 inc bl
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005DE8A9 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005DE8B6);  // 005DE8B1 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_005DE91B;  // 005DE8B8 jz 0x005DE91B
    c.eax = R32(0x921EBCu);  // 005DE8BA mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005DE8C1 jz 0x005DE8C8
        c.eax = c.eax + 0x4u;  // 005DE8C3 add eax, 0x04
        goto loc_005DE8CA;  // 005DE8C6 jmp 0x005DE8CA
    }
    c.eax = 0u;  // 005DE8C8 xor eax, eax
loc_005DE8CA:
    LoadSS(c, 0, R32(0x83EC24u));  // 005DE8CA movss xmm0, dword ptr [0x0083EC24]
    c.esi = R32(c.eax);  // 005DE8D2 mov esi, [eax]
    Push(c, 0x14u);  // 005DE8D4 push 0x14
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 005DE8D6 movss [esp+0x0C], xmm0
    CallAt(c, R32(0x922928u), 0x005DE8E2);  // 005DE8DC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DE8E2 add esp, 0x04
    if (c.eax != 0) {  // 005DE8E7 jz 0x005DE906
        c.ecx = R32(c.esp + 0x8u);  // 005DE8E9 mov ecx, [esp+0x08]
        W32(c.eax, 0x7F4BE4u);  // 005DE8ED mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 005DE8F3 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 005DE8FA mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 005DE8FD mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 005DE900 mov byte ptr [eax+0x10], 0x00
        goto loc_005DE908;  // 005DE904 jmp 0x005DE908
    }
    c.eax = 0u;  // 005DE906 xor eax, eax
loc_005DE908:
    Push(c, 0x0u);  // 005DE908 push 0x00
    Push(c, c.eax);  // 005DE90A push eax
    Push(c, c.esi);  // 005DE90B push esi
    Push(c, 0x0u);  // 005DE90C push 0x00
    Push(c, 0x0u);  // 005DE90E push 0x00
    Push(c, 0x0u);  // 005DE910 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DE918);  // 005DE912 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005DE918 add esp, 0x18
loc_005DE91B:
    c.edx = R32(0x921EBCu);  // 005DE91B mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005DE921 mov eax, [edx+0x7F8]
    Push(c, 0x0u);  // 005DE927 push 0x00
    Push(c, c.eax);  // 005DE929 push eax
    CallAt(c, R32(0x922828u), 0x005DE930);  // 005DE92A call [0x00922828]
    c.eax = R32(0x921EBCu);  // 005DE930 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x7F8u);  // 005DE935 mov eax, [eax+0x7F8]
    Push(c, 0x0u);  // 005DE93B push 0x00
    Push(c, c.eax);  // 005DE93D push eax
    CallAt(c, R32(0x922824u), 0x005DE944);  // 005DE93E call [0x00922824]
    c.ecx = R32(0x921EBCu);  // 005DE944 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x7F8u);  // 005DE94A mov eax, [ecx+0x7F8]
    Push(c, 0x1u);  // 005DE950 push 0x01
    Push(c, c.eax);  // 005DE952 push eax
    CallAt(c, R32(0x922820u), 0x005DE959);  // 005DE953 call [0x00922820]
    c.edx = R32(0x921EBCu);  // 005DE959 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005DE95F mov eax, [edx+0x7F8]
    Push(c, 0x1u);  // 005DE965 push 0x01
    Push(c, c.eax);  // 005DE967 push eax
    CallAt(c, R32(0x92282Cu), 0x005DE96E);  // 005DE968 call [0x0092282C]
    c.eax = R32(0x921EBCu);  // 005DE96E mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x7F8u);  // 005DE973 mov eax, [eax+0x7F8]
    Push(c, 0x1u);  // 005DE979 push 0x01
    Push(c, c.eax);  // 005DE97B push eax
    CallAt(c, R32(0x922830u), 0x005DE982);  // 005DE97C call [0x00922830]
    c.ecx = R32(0x921EBCu);  // 005DE982 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x7F8u);  // 005DE988 mov eax, [ecx+0x7F8]
    Push(c, 0x0u);  // 005DE98E push 0x00
    Push(c, c.eax);  // 005DE990 push eax
    CallAt(c, R32(0x92255Cu), 0x005DE997);  // 005DE991 call [0x0092255C]
    c.edx = R32(0x921EBCu);  // 005DE997 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005DE99D mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 005DE9A3 push eax
    CallAt(c, R32(0x92250Cu), 0x005DE9AA);  // 005DE9A4 call [0x0092250C]
    Push(c, 0x0u);  // 005DE9AA push 0x00
    CallAt(c, 0x0011E540, 0x005DE9B1);  // 005DE9AC call 0x0011E540
    c.esi = R32(c.esp + 0x54u);  // 005DE9B1 mov esi, [esp+0x54]
    Push(c, c.esi);  // 005DE9B5 push esi
    CallAt(c, R32(0x9228B4u), 0x005DE9BC);  // 005DE9B6 call [0x009228B4]
    c.eax = R32(0x921EBCu);  // 005DE9BC mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x7F8u);  // 005DE9C1 mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 005DE9C7 push eax
    Push(c, c.esi);  // 005DE9C8 push esi
    CallAt(c, R32(0x92252Cu), 0x005DE9CF);  // 005DE9C9 call [0x0092252C]
    c.ecx = R32(0x921EBCu);  // 005DE9CF mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x7F8u);  // 005DE9D5 mov eax, [ecx+0x7F8]
    c.esp = c.esp + 0x44u;  // 005DE9DB add esp, 0x44
    Push(c, 0x1u);  // 005DE9DE push 0x01
    Push(c, c.eax);  // 005DE9E0 push eax
    CallAt(c, R32(0x92255Cu), 0x005DE9E7);  // 005DE9E1 call [0x0092255C]
    c.edx = R32(0x921EBCu);  // 005DE9E7 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005DE9ED mov eax, [edx+0x7F8]
    Push(c, 0x0u);  // 005DE9F3 push 0x00
    Push(c, c.eax);  // 005DE9F5 push eax
    CallAt(c, R32(0x92281Cu), 0x005DE9FC);  // 005DE9F6 call [0x0092281C]
    Push(c, 0xCu);  // 005DE9FC push 0x0C
    CallAt(c, R32(0x922928u), 0x005DEA04);  // 005DE9FE call [0x00922928]
    c.esp = c.esp + 0x14u;  // 005DEA04 add esp, 0x14
    if (c.eax != 0) {  // 005DEA09 jz 0x005DEA1D
        W32(c.eax, 0x7F5BA0u);  // 005DEA0B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D72F0u);  // 005DEA11 mov dword ptr [eax+0x04], 0x5D72F0
        W32(c.eax + 0x8u, c.esi);  // 005DEA18 mov [eax+0x08], esi
        goto loc_005DEA1F;  // 005DEA1B jmp 0x005DEA1F
    }
    c.eax = 0u;  // 005DEA1D xor eax, eax
loc_005DEA1F:
    Push(c, 0x0u);  // 005DEA1F push 0x00
    Push(c, c.eax);  // 005DEA21 push eax
    Push(c, c.esi);  // 005DEA22 push esi
    Push(c, 0x0u);  // 005DEA23 push 0x00
    Push(c, 0x0u);  // 005DEA25 push 0x00
    Push(c, 0x0u);  // 005DEA27 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DEA2F);  // 005DEA29 call [0x0092216C]
    Push(c, 0xCu);  // 005DEA2F push 0x0C
    CallAt(c, R32(0x922928u), 0x005DEA37);  // 005DEA31 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005DEA37 add esp, 0x1C
    if (c.eax != 0) {  // 005DEA3C jz 0x005DEA50
        W32(c.eax, 0x7F5BA0u);  // 005DEA3E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BE860u);  // 005DEA44 mov dword ptr [eax+0x04], 0x5BE860
        W32(c.eax + 0x8u, c.esi);  // 005DEA4B mov [eax+0x08], esi
        goto loc_005DEA52;  // 005DEA4E jmp 0x005DEA52
    }
    c.eax = 0u;  // 005DEA50 xor eax, eax
loc_005DEA52:
    Push(c, 0x0u);  // 005DEA52 push 0x00
    Push(c, c.eax);  // 005DEA54 push eax
    Push(c, c.esi);  // 005DEA55 push esi
    Push(c, 0x0u);  // 005DEA56 push 0x00
    Push(c, 0x0u);  // 005DEA58 push 0x00
    Push(c, 0x0u);  // 005DEA5A push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DEA62);  // 005DEA5C call [0x0092216C]
    Push(c, 0x3F800000u);  // 005DEA62 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005DEA6C);  // 005DEA67 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 005DEA6C add esp, 0x1C
    Push(c, 0x80C3CCu);  // 005DEA6F push 0x80C3CC
    c.ecx = c.esp + 0x20u;  // 005DEA74 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005DEA7D);  // 005DEA78 call 0x0011EB50
    c.eax = R32(c.esp + 0x1Cu);  // 005DEA7D mov eax, [esp+0x1C]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x1u);  // 005DEA83 mov dword ptr [esp+0x14], 0x01
    if (ua != 0) {  // 005DEA8B jz 0x005DEA92
        c.eax = c.eax + 0x6u;  // 005DEA8D add eax, 0x06
        goto loc_005DEA94;  // 005DEA90 jmp 0x005DEA94
    }
    c.eax = 0u;  // 005DEA92 xor eax, eax
loc_005DEA94:
    Push(c, c.eax);  // 005DEA94 push eax
    CallAt(c, R32(0x922320u), 0x005DEA9B);  // 005DEA95 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 005DEA9B add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 005DEA9E lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005DEAA2 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005DEAAF);  // 005DEAAA call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 005DEAAF mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 005DEAB3 pop esi
    W32(c.fs_base, c.ecx);  // 005DEAB4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005DEABB pop ebx
    c.esp = c.esp + 0x10u;  // 005DEABC add esp, 0x10
    return Ret(c);  // 005DEABF ret
}

// BroLvl_gela_EndOn_RandomInt_targetname (005E4FB0): calls the script interface's Scr_EndOn, the script interface's Scr_RandomInt, the script interface's GScr_GetVehicleNode ("targetname", "event8_ambient_tank_path1"), the script interface's GScr_GetVehicleNode ("targetname", "event8_ambient_tank_path2"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_SetSpeed, the script interface's ScrEnt_SetHealth, the script interface's GScr_Vehicle_StartPath, Scr_GetEntArray ("event8_ital2_targets1"), PtrVector_Assign_PROLOGUE_45C270, BroLvl_gela_AddToKeyArray, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_Delete, Scr_Free; sets to 1 the byte +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_EndOn_RandomInt_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005E4FB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005E4FB6 push 0xFFFFFFFF
    Push(c, 0x351796u);  // 005E4FB8 push 0x351796
    Push(c, c.eax);  // 005E4FBD push eax
    W32(c.fs_base, c.esp);  // 005E4FBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005E4FC5 sub esp, 0x14
    Push(c, c.ebx);  // 005E4FC8 push ebx
    Push(c, c.esi);  // 005E4FC9 push esi
    c.esi = R32(c.esp + 0x2Cu);  // 005E4FCA mov esi, [esp+0x2C]
    Push(c, 0x6730AE8u);  // 005E4FCE push 0x6730AE8
    Push(c, c.esi);  // 005E4FD3 push esi
    CallAt(c, R32(0x922188u), 0x005E4FDA);  // 005E4FD4 call [0x00922188]
    Push(c, 0x2u);  // 005E4FDA push 0x02
    CallAt(c, R32(0x92222Cu), 0x005E4FE2);  // 005E4FDC call [0x0092222C]
    c.ebx = 0u;  // 005E4FE2 xor ebx, ebx
    c.esp = c.esp + 0xCu;  // 005E4FE4 add esp, 0x0C
    if (c.eax == c.ebx) {  // 005E4FE9 jnz 0x005E5028
        Push(c, 0x82DDA8u);  // 005E4FEB push 0x82DDA8
        c.ecx = c.esp + 0xCu;  // 005E4FF0 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x005E4FF9);  // 005E4FF4 call 0x0011EB50
        Push(c, 0x80C9D8u);  // 005E4FF9 push 0x80C9D8
        c.ecx = c.esp + 0x30u;  // 005E4FFE lea ecx, [esp+0x30]
        W32(c.esp + 0x28u, c.ebx);  // 005E5002 mov [esp+0x28], ebx
        CallAt(c, 0x0011EB50, 0x005E500B);  // 005E5006 call 0x0011EB50
        Push(c, c.ebx);  // 005E500B push ebx
        Push(c, c.ebx);  // 005E500C push ebx
        c.eax = c.esp + 0x10u;  // 005E500D lea eax, [esp+0x10]
        Push(c, c.eax);  // 005E5011 push eax
        c.ecx = c.esp + 0x38u;  // 005E5012 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 005E5016 push ecx
        W8(c.esp + 0x34u, uint8_t(0x1u));  // 005E5017 mov byte ptr [esp+0x34], 0x01
        CallAt(c, R32(0x9221D0u), 0x005E5022);  // 005E501C call [0x009221D0]
        W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 005E5022 mov byte ptr [esp+0x34], bl
        goto loc_005E5071;  // 005E5026 jmp 0x005E5071
    }
    if (c.eax != 0x1u) goto loc_005E50B2;  // 005E502B jnz 0x005E50B2
    Push(c, 0x82DDA8u);  // 005E5031 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 005E5036 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005E503F);  // 005E503A call 0x0011EB50
    Push(c, 0x80C9BCu);  // 005E503F push 0x80C9BC
    c.ecx = c.esp + 0x30u;  // 005E5044 lea ecx, [esp+0x30]
    W32(c.esp + 0x28u, 0x2u);  // 005E5048 mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0011EB50, 0x005E5055);  // 005E5050 call 0x0011EB50
    Push(c, c.ebx);  // 005E5055 push ebx
    Push(c, c.ebx);  // 005E5056 push ebx
    c.eax = c.esp + 0x10u;  // 005E5057 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005E505B push eax
    c.ecx = c.esp + 0x38u;  // 005E505C lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005E5060 push ecx
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 005E5061 mov byte ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221D0u), 0x005E506C);  // 005E5066 call [0x009221D0]
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 005E506C mov byte ptr [esp+0x34], 0x02
loc_005E5071:
    c.ecx = c.esp + 0x3Cu;  // 005E5071 lea ecx, [esp+0x3C]
    c.esp = c.esp + 0x10u;  // 005E5075 add esp, 0x10
    W32(c.esp + 0xCu, c.eax);  // 005E5078 mov [esp+0x0C], eax
    CallAt(c, 0x0011D640, 0x005E5081);  // 005E507C call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 005E5081 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 005E5085 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005E5092);  // 005E508D call 0x0011D640
    c.edx = c.esp + 0xCu;  // 005E5092 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005E5096 push edx
    Push(c, c.esi);  // 005E5097 push esi
    CallAt(c, R32(0x92287Cu), 0x005E509E);  // 005E5098 call [0x0092287C]
    Push(c, 0x461C4000u);  // 005E509E push 0x461C4000
    Push(c, 0x40C00000u);  // 005E50A3 push 0x40C00000
    Push(c, c.esi);  // 005E50A8 push esi
    CallAt(c, R32(0x922890u), 0x005E50AF);  // 005E50A9 call [0x00922890]
    c.esp = c.esp + 0x14u;  // 005E50AF add esp, 0x14
loc_005E50B2:
    Push(c, 0xBB8u);  // 005E50B2 push 0xBB8
    Push(c, c.esi);  // 005E50B7 push esi
    CallAt(c, R32(0x922B94u), 0x005E50BE);  // 005E50B8 call [0x00922B94]
    W32(c.esp + 0x18u, c.ebx);  // 005E50BE mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005E50C2 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 005E50C6 mov [esp+0x20], ebx
    Push(c, c.esi);  // 005E50CA push esi
    W32(c.esp + 0x30u, 0x4u);  // 005E50CB mov dword ptr [esp+0x30], 0x04
    CallAt(c, R32(0x922880u), 0x005E50D9);  // 005E50D3 call [0x00922880]
    c.esp = c.esp + 0xCu;  // 005E50D9 add esp, 0x0C
    Push(c, 0x80C9A4u);  // 005E50DC push 0x80C9A4
    c.ecx = c.esp + 0x30u;  // 005E50E1 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x005E50EA);  // 005E50E5 call 0x0011EB50
    Push(c, c.ebx);  // 005E50EA push ebx
    c.ecx = c.esp + 0x14u;  // 005E50EB lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005E50EF push ecx
    c.eax = 0xD786B4Cu;  // 005E50F0 mov eax, 0xD786B4C
    Push(c, c.eax);  // 005E50F5 push eax
    c.edx = c.esp + 0x38u;  // 005E50F6 lea edx, [esp+0x38]
    Push(c, c.edx);  // 005E50FA push edx
    W8(c.esp + 0x34u, uint8_t(0x5u));  // 005E50FB mov byte ptr [esp+0x34], 0x05
    CallAt(c, 0x0011F5D0, 0x005E5105);  // 005E5100 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005E5105 add esp, 0x10
    c.ecx = c.esp + 0x2Cu;  // 005E5108 lea ecx, [esp+0x2C]
    W8(c.esp + 0x24u, uint8_t(0x4u));  // 005E510C mov byte ptr [esp+0x24], 0x04
    CallAt(c, 0x0011D640, 0x005E5116);  // 005E5111 call 0x0011D640
    c.esp = c.esp - 0xCu;  // 005E5116 sub esp, 0x0C
    c.ecx = c.esp;  // 005E5119 mov ecx, esp
    c.eax = c.esp + 0x1Cu;  // 005E511B lea eax, [esp+0x1C]
    W32(c.esp + 0x38u, c.esp);  // 005E511F mov [esp+0x38], esp
    Push(c, c.eax);  // 005E5123 push eax
    W32(c.ecx, c.ebx);  // 005E5124 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 005E5126 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 005E5129 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x005E5131);  // 005E512C call 0x0045C270
    Push(c, c.ecx);  // 005E5131 push ecx
    c.eax = c.esp;  // 005E5132 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 005E5134 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 005E5138 mov [eax], esi
    CallAt(c, 0x005E1DD0, 0x005E513F);  // 005E513A call 0x005E1DD0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 005E513F movss xmm0, dword ptr [0x007BD0C8]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005E5147 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 005E514D movss xmm0, dword ptr [0x0083EBA8]
    Push(c, 0x14u);  // 005E5155 push 0x14
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005E5157 movss [esp+0x40], xmm0
    CallAt(c, R32(0x922928u), 0x005E5163);  // 005E515D call [0x00922928]
    c.esp = c.esp + 0x14u;  // 005E5163 add esp, 0x14
    if (c.eax != c.ebx) {  // 005E5168 jz 0x005E518A
        c.ecx = R32(c.esp + 0x2Cu);  // 005E516A mov ecx, [esp+0x2C]
        c.edx = R32(c.esp + 0xCu);  // 005E516E mov edx, [esp+0x0C]
        W32(c.eax, 0x7F4A64u);  // 005E5172 mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x5DD460u);  // 005E5178 mov dword ptr [eax+0x04], 0x5DD460
        W32(c.eax + 0x8u, c.esi);  // 005E517F mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 005E5182 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005E5185 mov [eax+0x10], edx
        goto loc_005E518C;  // 005E5188 jmp 0x005E518C
    }
    c.eax = 0u;  // 005E518A xor eax, eax
loc_005E518C:
    Push(c, c.ebx);  // 005E518C push ebx
    Push(c, c.eax);  // 005E518D push eax
    Push(c, c.esi);  // 005E518E push esi
    Push(c, c.ebx);  // 005E518F push ebx
    Push(c, c.ebx);  // 005E5190 push ebx
    Push(c, c.ebx);  // 005E5191 push ebx
    CallAt(c, R32(0x92216Cu), 0x005E5198);  // 005E5192 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005E5198 add esp, 0x18
    c.eax = 0x485DE552u;  // 005E519B mov eax, 0x485DE552
    Push(c, c.eax);  // 005E51A0 push eax
    Push(c, c.ecx);  // 005E51A1 push ecx
    c.eax = c.esp;  // 005E51A2 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005E51A4 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 005E51A8 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005E51AF);  // 005E51AA call 0x0011E570
    Push(c, c.esi);  // 005E51AF push esi
    CallAt(c, R32(0x922540u), 0x005E51B6);  // 005E51B0 call [0x00922540]
    c.eax = R32(c.esp + 0x1Cu);  // 005E51B6 mov eax, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 005E51BA add esp, 0x0C
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 005E51BF mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 005E51C7 jz 0x005E51D2
        Push(c, c.eax);  // 005E51C9 push eax
        CallAt(c, 0x002F5E10, 0x005E51CF);  // 005E51CA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005E51CF add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 005E51D2 mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 005E51D6 pop esi
    W32(c.fs_base, c.ecx);  // 005E51D7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E51DE pop ebx
    c.esp = c.esp + 0x20u;  // 005E51DF add esp, 0x20
    return Ret(c);  // 005E51E2 ret
}

// BroLvl_gela_Event3TrenchDPosCheck (005EBB60): calls BroLvl_gela_AnimGuysCall ("trig_evnt03_trenchD_pos_check"), BroLvl_gela_WaitTriggerOff ("trig_evnt03_bunkerB"), BroLvl_gela_GetEntArray_RotateTo_5BDE20 ("door_event03_6"), DynArray_Resize, the script interface's Ent_SetSightFlags, BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone05"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone06", "gela_zone03"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_gela_Event3BunkerBEntrance, BroLvl_gela_Event3BunkerBMg; in an SEH frame, its script strings released
void BroLvl_gela_Event3TrenchDPosCheck(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005EBB60 push 0xFFFFFFFF
    Push(c, 0x351DF7u);  // 005EBB62 push 0x351DF7
    c.eax = R32(c.fs_base);  // 005EBB67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005EBB6D push eax
    W32(c.fs_base, c.esp);  // 005EBB6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005EBB75 sub esp, 0x14
    Push(c, c.esi);  // 005EBB78 push esi
    Push(c, c.edi);  // 005EBB79 push edi
    Push(c, c.ecx);  // 005EBB7A push ecx
    c.ecx = c.esp;  // 005EBB7B mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005EBB7D mov [esp+0x0C], esp
    Push(c, 0x80CF88u);  // 005EBB81 push 0x80CF88
    CallAt(c, 0x0011EB50, 0x005EBB8B);  // 005EBB86 call 0x0011EB50
    CallAt(c, 0x005D5570, 0x005EBB90);  // 005EBB8B call 0x005D5570
    c.ecx = c.esp;  // 005EBB90 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005EBB92 mov [esp+0x0C], esp
    Push(c, 0x80CF74u);  // 005EBB96 push 0x80CF74
    CallAt(c, 0x0011EB50, 0x005EBBA0);  // 005EBB9B call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005EBBA5);  // 005EBBA0 call 0x005BD600
    c.eax = R32(0x921EBCu);  // 005EBBA5 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005EBBAA add esp, 0x04
    if (c.eax != 0) {  // 005EBBAF jz 0x005EBBB6
        c.esi = c.eax + 0x4u;  // 005EBBB1 lea esi, [eax+0x04]
        goto loc_005EBBB8;  // 005EBBB4 jmp 0x005EBBB8
    }
    c.esi = 0u;  // 005EBBB6 xor esi, esi
loc_005EBBB8:
    c.xmm[0] = X86Xmm{};  // 005EBBB8 xorps xmm0, xmm0
    c.esp = c.esp - 0xCu;  // 005EBBBB sub esp, 0x0C
    c.eax = c.esp;  // 005EBBBE mov eax, esp
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005EBBC0 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 005EBBC6 mov ecx, [esp+0x1C]
    W32(c.eax, c.ecx);  // 005EBBCA mov [eax], ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005EBBCC movss [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 005EBBD2 mov edx, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005EBBD6 movss [esp+0x24], xmm0
    c.ecx = R32(c.esp + 0x24u);  // 005EBBDC mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 005EBBE0 push ecx
    W32(c.eax + 0x4u, c.edx);  // 005EBBE1 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 005EBBE4 mov [eax+0x08], ecx
    c.ecx = c.esp;  // 005EBBE7 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005EBBE9 mov [esp+0x18], esp
    Push(c, 0x80C62Cu);  // 005EBBED push 0x80C62C
    CallAt(c, 0x0011EB50, 0x005EBBF7);  // 005EBBF2 call 0x0011EB50
    c.edx = R32(c.esi);  // 005EBBF7 mov edx, [esi]
    Push(c, c.ecx);  // 005EBBF9 push ecx
    c.eax = c.esp;  // 005EBBFA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EBBFC mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005EBC00 mov [eax], edx
    CallAt(c, 0x005BDE20, 0x005EBC07);  // 005EBC02 call 0x005BDE20
    c.ecx = R32(0x921EBCu);  // 005EBC07 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B4u);  // 005EBC0D mov eax, [ecx+0x8B4]
    c.edx = 0u;  // 005EBC13 xor edx, edx
    c.esp = c.esp + 0x14u;  // 005EBC15 add esp, 0x14
    c.esi = 0u;  // 005EBC18 xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005EBC1C setnle dl
    c.eax = c.edx;  // 005EBC1F mov eax, edx
    if (c.eax == 0) goto loc_005EBC87;  // 005EBC23 jz 0x005EBC87
    goto loc_005EBC30;  // 005EBC25 jmp 0x005EBC30
loc_005EBC30:
    c.eax = R32(c.ecx + 0x8B4u);  // 005EBC30 mov eax, [ecx+0x8B4]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x8ACu;  // 005EBC38 lea edi, [ecx+0x8AC]
    if (ua < ub) {  // 005EBC3E jnb 0x005EBC47
        c.eax = R32(c.edi);  // 005EBC40 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005EBC42 lea eax, [eax+esi*4]
        goto loc_005EBC5B;  // 005EBC45 jmp 0x005EBC5B
    }
    c.eax = c.esi + 0x1u;  // 005EBC47 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005EBC4A lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005EBC4D push ecx
    Push(c, c.eax);  // 005EBC4E push eax
    c.ecx = c.edi;  // 005EBC4F mov ecx, edi
    CallAt(c, 0x00015A90, 0x005EBC56);  // 005EBC51 call 0x00015A90
    c.edx = R32(c.edi);  // 005EBC56 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005EBC58 lea eax, [edx+esi*4]
loc_005EBC5B:
    c.eax = R32(c.eax);  // 005EBC5B mov eax, [eax]
    Push(c, 0x0u);  // 005EBC5D push 0x00
    Push(c, 0x1u);  // 005EBC5F push 0x01
    Push(c, 0x1u);  // 005EBC61 push 0x01
    Push(c, c.eax);  // 005EBC63 push eax
    CallAt(c, R32(0x9223A0u), 0x005EBC6A);  // 005EBC64 call [0x009223A0]
    c.ecx = R32(0x921EBCu);  // 005EBC6A mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B4u);  // 005EBC70 mov eax, [ecx+0x8B4]
    c.esp = c.esp + 0x10u;  // 005EBC76 add esp, 0x10
    c.edx = 0u;  // 005EBC79 xor edx, edx
    c.esi = c.esi + 1u;  // 005EBC7B inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005EBC7E setl dl
    c.eax = c.edx;  // 005EBC81 mov eax, edx
    if (c.eax != 0) goto loc_005EBC30;  // 005EBC85 jnz 0x005EBC30
loc_005EBC87:
    Push(c, c.ecx);  // 005EBC87 push ecx
    c.ecx = c.esp;  // 005EBC88 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005EBC8A mov [esp+0x0C], esp
    Push(c, 0x80BD9Cu);  // 005EBC8E push 0x80BD9C
    CallAt(c, 0x0011EB50, 0x005EBC98);  // 005EBC93 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005EBC9D);  // 005EBC98 call 0x005BD860
    c.ecx = c.esp;  // 005EBC9D mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005EBC9F mov [esp+0x0C], esp
    Push(c, 0x80BCE0u);  // 005EBCA3 push 0x80BCE0
    CallAt(c, 0x0011EB50, 0x005EBCAD);  // 005EBCA8 call 0x0011EB50
    Push(c, c.ecx);  // 005EBCAD push ecx
    c.ecx = c.esp;  // 005EBCAE mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005EBCB0 mov [esp+0x14], esp
    Push(c, 0x80BDA8u);  // 005EBCB4 push 0x80BDA8
    W32(c.esp + 0x30u, 0x0u);  // 005EBCB9 mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011EB50, 0x005EBCC6);  // 005EBCC1 call 0x0011EB50
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 005EBCC6 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x005BD8D0, 0x005EBCD3);  // 005EBCCE call 0x005BD8D0
    c.eax = R32(0x921EBCu);  // 005EBCD3 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005EBCD8 add esp, 0x08
    if (c.eax != 0) {  // 005EBCDD jz 0x005EBCE4
        c.eax = c.eax + 0x4u;  // 005EBCDF add eax, 0x04
        goto loc_005EBCE6;  // 005EBCE2 jmp 0x005EBCE6
    }
    c.eax = 0u;  // 005EBCE4 xor eax, eax
loc_005EBCE6:
    c.esi = R32(c.eax);  // 005EBCE6 mov esi, [eax]
    Push(c, 0xCu);  // 005EBCE8 push 0x0C
    CallAt(c, R32(0x922928u), 0x005EBCF0);  // 005EBCEA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005EBCF0 add esp, 0x04
    if (c.eax != 0) {  // 005EBCF5 jz 0x005EBD09
        W32(c.eax, 0x7F5BA0u);  // 005EBCF7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5EA7D0u);  // 005EBCFD mov dword ptr [eax+0x04], 0x5EA7D0
        W32(c.eax + 0x8u, c.esi);  // 005EBD04 mov [eax+0x08], esi
        goto loc_005EBD0B;  // 005EBD07 jmp 0x005EBD0B
    }
    c.eax = 0u;  // 005EBD09 xor eax, eax
loc_005EBD0B:
    Push(c, 0x0u);  // 005EBD0B push 0x00
    Push(c, c.eax);  // 005EBD0D push eax
    Push(c, c.esi);  // 005EBD0E push esi
    Push(c, 0x0u);  // 005EBD0F push 0x00
    Push(c, 0x0u);  // 005EBD11 push 0x00
    Push(c, 0x0u);  // 005EBD13 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005EBD1B);  // 005EBD15 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005EBD1B mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005EBD20 add esp, 0x18
    if (c.eax != 0) {  // 005EBD25 jz 0x005EBD2C
        c.eax = c.eax + 0x4u;  // 005EBD27 add eax, 0x04
        goto loc_005EBD2E;  // 005EBD2A jmp 0x005EBD2E
    }
    c.eax = 0u;  // 005EBD2C xor eax, eax
loc_005EBD2E:
    c.esi = R32(c.eax);  // 005EBD2E mov esi, [eax]
    Push(c, 0xCu);  // 005EBD30 push 0x0C
    CallAt(c, R32(0x922928u), 0x005EBD38);  // 005EBD32 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005EBD38 add esp, 0x04
    if (c.eax != 0) {  // 005EBD3D jz 0x005EBD51
        W32(c.eax, 0x7F5BA0u);  // 005EBD3F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E0120u);  // 005EBD45 mov dword ptr [eax+0x04], 0x5E0120
        W32(c.eax + 0x8u, c.esi);  // 005EBD4C mov [eax+0x08], esi
        goto loc_005EBD53;  // 005EBD4F jmp 0x005EBD53
    }
    c.eax = 0u;  // 005EBD51 xor eax, eax
loc_005EBD53:
    Push(c, 0x0u);  // 005EBD53 push 0x00
    Push(c, c.eax);  // 005EBD55 push eax
    Push(c, c.esi);  // 005EBD56 push esi
    Push(c, 0x0u);  // 005EBD57 push 0x00
    Push(c, 0x0u);  // 005EBD59 push 0x00
    Push(c, 0x0u);  // 005EBD5B push 0x00
    CallAt(c, R32(0x92216Cu), 0x005EBD63);  // 005EBD5D call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 005EBD63 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 005EBD67 add esp, 0x18
    c.edi = Pop(c);  // 005EBD6A pop edi
    W32(c.fs_base, c.ecx);  // 005EBD6B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005EBD72 pop esi
    c.esp = c.esp + 0x20u;  // 005EBD73 add esp, 0x20
    return Ret(c);  // 005EBD76 ret
}

// BroLvl_gela_Event6BunkerAxis (005F3800): calls the script interface's GScr_GetEntArray ("event6_bunker_axis_stopper"), Scr_WaitTill, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's Scr_QueueNotify, Scr_WaitFrames, BroLvl_gela_Call, the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_MVT_03_KeepMoving"), Scr_StartThread_ent_str_PROLOGUE ("event6_bunker_axis"), the script interface's GScr_MoveTo, the script interface's GScr_ConnectPaths, the script interface's GScr_GetEntArray ("event6_bunker_axis_stopper"), Scr_WaitFrames, BroScr_GetFriendlyChainTriggers ("friendly_chain") (notify hashes 0xFFFFFFFF, 0xC54429A9, 0xE64F3B1F, 0x3F800000); threads of BroScr_StopManagerEntsByName_3; in an SEH frame, its script strings released
void BroLvl_gela_Event6BunkerAxis(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005F3800 push 0xFFFFFFFF
    Push(c, 0x3523A5u);  // 005F3802 push 0x3523A5
    c.eax = R32(c.fs_base);  // 005F3807 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F380D push eax
    W32(c.fs_base, c.esp);  // 005F380E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 005F3815 sub esp, 0x18
    Push(c, c.esi);  // 005F3818 push esi
    Push(c, c.edi);  // 005F3819 push edi
    Push(c, 0x80D284u);  // 005F381A push 0x80D284
    c.ecx = c.esp + 0xCu;  // 005F381F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005F3828);  // 005F3823 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 005F3828 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005F382D push eax
    Push(c, c.ecx);  // 005F382E push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 005F382F mov [esp+0x1C], esp
    c.esi = c.esp;  // 005F3833 mov esi, esp
    Push(c, 0x0u);  // 005F3835 push 0x00
    Push(c, 0x0u);  // 005F3837 push 0x00
    Push(c, 0x0u);  // 005F3839 push 0x00
    c.eax = c.esp + 0x1Cu;  // 005F383B lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005F383F push 0xD786B4C
    Push(c, c.eax);  // 005F3844 push eax
    W32(c.esp + 0x44u, 0x0u);  // 005F3845 mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x9221C4u), 0x005F3853);  // 005F384D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005F3853 add esp, 0x14
    W32(c.esi, c.eax);  // 005F3856 mov [esi], eax
    CallAt(c, 0x0011E570, 0x005F385D);  // 005F3858 call 0x0011E570
    c.edi = c.edi | 0xFFFFFFFFu;  // 005F385D or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 005F3860 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 005F3863 lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.edi);  // 005F3867 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x005F3870);  // 005F386B call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 005F3870 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005F3874 push ecx
    c.ecx = R32(0x921EBCu);  // 005F3875 mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x19Cu;  // 005F387B add ecx, 0x19C
    W32(c.esp + 0x18u, 0x73629B4u);  // 005F3881 mov dword ptr [esp+0x18], 0x73629B4
    W32(c.esp + 0xCu, 0xC54429A9u);  // 005F3889 mov dword ptr [esp+0x0C], 0xC54429A9
    CallAt(c, 0x004641E0, 0x005F3896);  // 005F3891 call 0x004641E0
    c.esi = c.eax;  // 005F3896 mov esi, eax
    c.edx = c.esp + 0x14u;  // 005F3898 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005F389C push edx
    c.eax = c.esp + 0x14u;  // 005F389D lea eax, [esp+0x14]
    Push(c, c.eax);  // 005F38A1 push eax
    c.ecx = c.esi;  // 005F38A2 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005F38A9);  // 005F38A4 call 0x0045E6D0
    c.eax = R32(c.esi + 0x8u);  // 005F38A9 mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x10u);  // 005F38AC mov ecx, [esp+0x10]
    if (c.ecx == c.eax) {  // 005F38B2 jnz 0x005F38D7
        c.ecx = c.esp + 0x14u;  // 005F38B4 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005F38B8 push ecx
        c.edx = c.esp + 0xCu;  // 005F38B9 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 005F38BD push edx
        c.ecx = c.esi;  // 005F38BE mov ecx, esi
        W32(c.esp + 0x1Cu, 0x73629B4u);  // 005F38C0 mov dword ptr [esp+0x1C], 0x73629B4
        W32(c.esp + 0x20u, 0x0u);  // 005F38C8 mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x005F38D5);  // 005F38D0 call 0x004608A0
        c.ecx = R32(c.eax);  // 005F38D5 mov ecx, [eax]
    }
    c.eax = R32(0x8C98B4u);  // 005F38D7 mov eax, [0x008C98B4]
    W32(c.ecx + 0xCu, c.eax);  // 005F38DC mov [ecx+0x0C], eax
    c.eax = R32(0x921EBCu);  // 005F38DF mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005F38E6 jz 0x005F38ED
        c.eax = c.eax + 0x4u;  // 005F38E8 add eax, 0x04
        goto loc_005F38EF;  // 005F38EB jmp 0x005F38EF
    }
    c.eax = 0u;  // 005F38ED xor eax, eax
loc_005F38EF:
    c.eax = R32(c.eax);  // 005F38EF mov eax, [eax]
    Push(c, 0xE64F3B1Fu);  // 005F38F1 push 0xE64F3B1F
    Push(c, c.eax);  // 005F38F6 push eax
    CallAt(c, R32(0x9221A4u), 0x005F38FD);  // 005F38F7 call [0x009221A4]
    Push(c, 0x1u);  // 005F38FD push 0x01
    CallAt(c, 0x0011E540, 0x005F3904);  // 005F38FF call 0x0011E540
    c.ecx = R32(0x921EBCu);  // 005F3904 mov ecx, [0x00921EBC]
    c.esp = c.esp + 0xCu;  // 005F390A add esp, 0x0C
    if (c.ecx != 0) {  // 005F390F jz 0x005F3916
        c.edx = c.ecx + 0x4u;  // 005F3911 lea edx, [ecx+0x04]
        goto loc_005F3918;  // 005F3914 jmp 0x005F3918
    }
    c.edx = 0u;  // 005F3916 xor edx, edx
loc_005F3918:
    c.eax = 0x73629B4u;  // 005F3918 mov eax, 0x73629B4
    Push(c, c.eax);  // 005F391D push eax
    Push(c, c.ecx);  // 005F391E push ecx
    c.ecx = R32(c.ecx + 0x864u);  // 005F391F mov ecx, [ecx+0x864]
    c.eax = c.esp;  // 005F3925 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005F3927 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005F392B mov [eax], ecx
    c.edx = R32(c.edx);  // 005F392D mov edx, [edx]
    Push(c, c.ecx);  // 005F392F push ecx
    c.eax = c.esp;  // 005F3930 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005F3932 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 005F3936 mov [eax], edx
    CallAt(c, 0x005DBD90, 0x005F393D);  // 005F3938 call 0x005DBD90
    c.esp = c.esp + 0xCu;  // 005F393D add esp, 0x0C
    Push(c, 0x80AAECu);  // 005F3940 push 0x80AAEC
    c.ecx = c.esp + 0xCu;  // 005F3945 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005F394E);  // 005F3949 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005F394E mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005F3953 mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005F3959 push 0x00
    Push(c, 0x0u);  // 005F395B push 0x00
    c.ecx = c.esp + 0x10u;  // 005F395D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005F3961 push ecx
    Push(c, c.eax);  // 005F3962 push eax
    W32(c.esp + 0x38u, 0x1u);  // 005F3963 mov dword ptr [esp+0x38], 0x01
    CallAt(c, R32(0x92220Cu), 0x005F3971);  // 005F396B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005F3971 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005F3974 lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.edi);  // 005F3978 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x005F3981);  // 005F397C call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005F3981 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005F3988 jz 0x005F398F
        c.esi = c.eax + 0x4u;  // 005F398A lea esi, [eax+0x04]
        goto loc_005F3991;  // 005F398D jmp 0x005F3991
    }
    c.esi = 0u;  // 005F398F xor esi, esi
loc_005F3991:
    Push(c, 0x80D270u);  // 005F3991 push 0x80D270
    c.ecx = c.esp + 0x18u;  // 005F3996 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F399F);  // 005F399A call 0x0011EB50
    c.edx = R32(c.esi);  // 005F399F mov edx, [esi]
    Push(c, c.eax);  // 005F39A1 push eax
    Push(c, c.ecx);  // 005F39A2 push ecx
    c.eax = c.esp;  // 005F39A3 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005F39A5 mov [esp+0x10], esp
    Push(c, 0x13C0D0u);  // 005F39A9 push 0x13C0D0
    Push(c, 0x0u);  // 005F39AE push 0x00
    Push(c, 0x0u);  // 005F39B0 push 0x00
    Push(c, 0x0u);  // 005F39B2 push 0x00
    Push(c, 0x0u);  // 005F39B4 push 0x00
    W32(c.esp + 0x44u, 0x2u);  // 005F39B6 mov dword ptr [esp+0x44], 0x02
    W32(c.eax, c.edx);  // 005F39BE mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x005F39C5);  // 005F39C0 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 005F39C5 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 005F39C8 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.edi);  // 005F39CC mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x005F39D5);  // 005F39D0 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 005F39D5 xorps xmm0, xmm0
    c.eax = R32(0x921EBCu);  // 005F39D8 mov eax, [0x00921EBC]
    Push(c, 0x0u);  // 005F39DD push 0x00
    Push(c, 0x0u);  // 005F39DF push 0x00
    Push(c, 0x3F800000u);  // 005F39E1 push 0x3F800000
    c.ecx = c.esp + 0x20u;  // 005F39E6 lea ecx, [esp+0x20]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005F39EA movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005F39F0 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005F39F6 movss [esp+0x28], xmm0
    c.eax = R32(c.eax + 0x8C4u);  // 005F39FC mov eax, [eax+0x8C4]
    Push(c, c.ecx);  // 005F3A02 push ecx
    Push(c, c.eax);  // 005F3A03 push eax
    CallAt(c, R32(0x922794u), 0x005F3A0A);  // 005F3A04 call [0x00922794]
    c.edx = R32(0x921EBCu);  // 005F3A0A mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8C4u);  // 005F3A10 mov eax, [edx+0x8C4]
    Push(c, c.eax);  // 005F3A16 push eax
    CallAt(c, R32(0x922574u), 0x005F3A1D);  // 005F3A17 call [0x00922574]
    c.esp = c.esp + 0x18u;  // 005F3A1D add esp, 0x18
    Push(c, 0x80D284u);  // 005F3A20 push 0x80D284
    c.ecx = c.esp + 0x14u;  // 005F3A25 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F3A2E);  // 005F3A29 call 0x0011EB50
    Push(c, 0x0u);  // 005F3A2E push 0x00
    Push(c, 0x0u);  // 005F3A30 push 0x00
    Push(c, 0x0u);  // 005F3A32 push 0x00
    c.eax = c.esp + 0x1Cu;  // 005F3A34 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005F3A38 push 0xD786B4C
    Push(c, c.eax);  // 005F3A3D push eax
    W32(c.esp + 0x3Cu, 0x3u);  // 005F3A3E mov dword ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9221C4u), 0x005F3A4C);  // 005F3A46 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005F3A4C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005F3A4F lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 005F3A53 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x005F3A5C);  // 005F3A57 call 0x0011D640
    Push(c, 0x1u);  // 005F3A5C push 0x01
    CallAt(c, 0x0011E540, 0x005F3A63);  // 005F3A5E call 0x0011E540
    c.ecx = c.esp;  // 005F3A63 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005F3A65 mov [esp+0x18], esp
    Push(c, 0x80D260u);  // 005F3A69 push 0x80D260
    CallAt(c, 0x0011EB50, 0x005F3A73);  // 005F3A6E call 0x0011EB50
    CallAt(c, 0x001A7A00, 0x005F3A78);  // 005F3A73 call 0x001A7A00
    c.ecx = R32(c.esp + 0x24u);  // 005F3A78 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 005F3A7C add esp, 0x04
    c.edi = Pop(c);  // 005F3A7F pop edi
    W32(c.fs_base, c.ecx);  // 005F3A80 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005F3A87 pop esi
    c.esp = c.esp + 0x24u;  // 005F3A88 add esp, 0x24
    return Ret(c);  // 005F3A8B ret
}

// BroLvl_gela_Event9Friendlies3 (005F4570): calls Scr_Wait, ScrCall_ScrEnt_GetScriptNoteworthy (2 times), the script interface's GScr_PlaySoundWithNotify ("event9_friendlies_3"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, Scr_WaitFrames, BroLvl_gela_Call; sets to 1 the byte +0x13 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_Event9Friendlies3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005F4570 push 0xFFFFFFFF
    Push(c, 0x352491u);  // 005F4572 push 0x352491
    c.eax = R32(c.fs_base);  // 005F4577 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F457D push eax
    W32(c.fs_base, c.esp);  // 005F457E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005F4585 sub esp, 0x20
    Push(c, c.ebx);  // 005F4588 push ebx
    Push(c, c.ebp);  // 005F4589 push ebp
    Push(c, c.esi);  // 005F458A push esi
    Push(c, c.edi);  // 005F458B push edi
    c.ebp = 0u;  // 005F458C xor ebp, ebp
    Push(c, 0x40000000u);  // 005F458E push 0x40000000
    W32(c.esp + 0x18u, c.ebp);  // 005F4593 mov [esp+0x18], ebp
    CallAt(c, 0x0011E4F0, 0x005F459C);  // 005F4597 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005F459C add esp, 0x04
    c.eax = c.esp + 0x20u;  // 005F459F lea eax, [esp+0x20]
    Push(c, c.eax);  // 005F45A3 push eax
    c.ecx = c.esp + 0x44u;  // 005F45A4 lea ecx, [esp+0x44]
    CallAt(c, 0x0011A0D0, 0x005F45AD);  // 005F45A8 call 0x0011A0D0
    ua = R32(c.eax); ub = c.ebp;
    c.ebx = 0x1u;  // 005F45AF mov ebx, 0x01
    W32(c.esp + 0x38u, c.ebp);  // 005F45B4 mov [esp+0x38], ebp
    W32(c.esp + 0x14u, c.ebx);  // 005F45B8 mov [esp+0x14], ebx
    if (ua != ub) {  // 005F45BC jz 0x005F45F0
        c.ecx = c.esp + 0x18u;  // 005F45BE lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 005F45C2 push ecx
        c.ecx = c.esp + 0x44u;  // 005F45C3 lea ecx, [esp+0x44]
        CallAt(c, 0x0011A0D0, 0x005F45CC);  // 005F45C7 call 0x0011A0D0
        W32(c.esp + 0x38u, c.ebx);  // 005F45CC mov [esp+0x38], ebx
        Push(c, 0x80D330u);  // 005F45D0 push 0x80D330
        c.ebx = 0x3u;  // 005F45D5 mov ebx, 0x03
        Push(c, c.eax);  // 005F45DA push eax
        W32(c.esp + 0x1Cu, c.ebx);  // 005F45DB mov [esp+0x1C], ebx
        CallAt(c, 0x0011D7C0, 0x005F45E4);  // 005F45DF call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 005F45E4 add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x13u, uint8_t(0x1u));  // 005F45E9 mov byte ptr [esp+0x13], 0x01
        if (ua != 0) goto loc_005F45F5;  // 005F45EE jnz 0x005F45F5
    }
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 005F45F0 mov byte ptr [esp+0x13], 0x00
loc_005F45F5:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x38u, c.ebp);  // 005F45F8 mov [esp+0x38], ebp
    if ((ua & ub) != 0) {  // 005F45FC jz 0x005F460E
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 005F45FE and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x18u;  // 005F4601 lea ecx, [esp+0x18]
        W32(c.esp + 0x14u, c.ebx);  // 005F4605 mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x005F460E);  // 005F4609 call 0x0011D640
    }
    c.esi = c.esi | 0xFFFFFFFFu;  // 005F460E or esi, 0xFFFFFFFF
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x38u, c.esi);  // 005F4614 mov [esp+0x38], esi
    if ((ua & ub) != 0) {  // 005F4618 jz 0x005F4623
        c.ecx = c.esp + 0x20u;  // 005F461A lea ecx, [esp+0x20]
        CallAt(c, 0x0011D640, 0x005F4623);  // 005F461E call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 005F4623 mov al, byte ptr [esp+0x13]
    ua = (c.eax & 0xFF);
    c.ebx = R32(c.esp + 0x40u);  // 005F4629 mov ebx, [esp+0x40]
    if (ua != 0) {  // 005F462D jz 0x005F4663
        Push(c, 0x80D31Cu);  // 005F462F push 0x80D31C
        c.ecx = c.esp + 0x44u;  // 005F4634 lea ecx, [esp+0x44]
        CallAt(c, 0x0011EB50, 0x005F463D);  // 005F4638 call 0x0011EB50
        Push(c, c.ebp);  // 005F463D push ebp
        Push(c, c.ebp);  // 005F463E push ebp
        c.edx = c.esp + 0x48u;  // 005F463F lea edx, [esp+0x48]
        Push(c, c.edx);  // 005F4643 push edx
        Push(c, c.ebx);  // 005F4644 push ebx
        W32(c.esp + 0x48u, 0x2u);  // 005F4645 mov dword ptr [esp+0x48], 0x02
        CallAt(c, R32(0x92220Cu), 0x005F4653);  // 005F464D call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 005F4653 add esp, 0x10
        c.ecx = c.esp + 0x40u;  // 005F4656 lea ecx, [esp+0x40]
        W32(c.esp + 0x38u, c.esi);  // 005F465A mov [esp+0x38], esi
        CallAt(c, 0x0011D640, 0x005F4663);  // 005F465E call 0x0011D640
    }
    c.ecx = R32(0x921EBCu);  // 005F4663 mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x40u;  // 005F4669 lea eax, [esp+0x40]
    c.edi = 0xCC2871D3u;  // 005F466D mov edi, 0xCC2871D3
    Push(c, c.eax);  // 005F4672 push eax
    c.ecx = c.ecx + 0x19Cu;  // 005F4673 add ecx, 0x19C
    W32(c.esp + 0x24u, c.edi);  // 005F4679 mov [esp+0x24], edi
    W32(c.esp + 0x44u, 0x4C1C375Du);  // 005F467D mov dword ptr [esp+0x44], 0x4C1C375D
    CallAt(c, 0x004641E0, 0x005F468A);  // 005F4685 call 0x004641E0
    c.ecx = c.esp + 0x20u;  // 005F468A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005F468E push ecx
    c.esi = c.eax;  // 005F468F mov esi, eax
    c.edx = c.esp + 0x44u;  // 005F4691 lea edx, [esp+0x44]
    Push(c, c.edx);  // 005F4695 push edx
    c.ecx = c.esi;  // 005F4696 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005F469D);  // 005F4698 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005F469D mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x40u);  // 005F46A0 mov eax, [esp+0x40]
    if (c.eax == c.ecx) {  // 005F46A6 jnz 0x005F46C3
        c.eax = c.esp + 0x20u;  // 005F46A8 lea eax, [esp+0x20]
        Push(c, c.eax);  // 005F46AC push eax
        c.ecx = c.esp + 0x1Cu;  // 005F46AD lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 005F46B1 push ecx
        c.ecx = c.esi;  // 005F46B2 mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 005F46B4 mov [esp+0x28], edi
        W32(c.esp + 0x2Cu, c.ebp);  // 005F46B8 mov [esp+0x2C], ebp
        CallAt(c, 0x004608A0, 0x005F46C1);  // 005F46BC call 0x004608A0
        c.eax = R32(c.eax);  // 005F46C1 mov eax, [eax]
    }
    c.edx = R32(0x8C98F0u);  // 005F46C3 mov edx, [0x008C98F0]
    W32(c.eax + 0xCu, c.edx);  // 005F46C9 mov [eax+0x0C], edx
    c.ecx = R32(0x921EBCu);  // 005F46CC mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x40u;  // 005F46D2 lea eax, [esp+0x40]
    Push(c, c.eax);  // 005F46D6 push eax
    c.ecx = c.ecx + 0x19Cu;  // 005F46D7 add ecx, 0x19C
    W32(c.esp + 0x24u, c.edi);  // 005F46DD mov [esp+0x24], edi
    W32(c.esp + 0x44u, 0x4C1C375Eu);  // 005F46E1 mov dword ptr [esp+0x44], 0x4C1C375E
    CallAt(c, 0x004641E0, 0x005F46EE);  // 005F46E9 call 0x004641E0
    c.ecx = c.esp + 0x20u;  // 005F46EE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005F46F2 push ecx
    c.esi = c.eax;  // 005F46F3 mov esi, eax
    c.edx = c.esp + 0x44u;  // 005F46F5 lea edx, [esp+0x44]
    Push(c, c.edx);  // 005F46F9 push edx
    c.ecx = c.esi;  // 005F46FA mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005F4701);  // 005F46FC call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005F4701 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x40u);  // 005F4704 mov eax, [esp+0x40]
    if (c.eax == c.ecx) {  // 005F470A jnz 0x005F4727
        c.eax = c.esp + 0x20u;  // 005F470C lea eax, [esp+0x20]
        Push(c, c.eax);  // 005F4710 push eax
        c.ecx = c.esp + 0x2Cu;  // 005F4711 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 005F4715 push ecx
        c.ecx = c.esi;  // 005F4716 mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 005F4718 mov [esp+0x28], edi
        W32(c.esp + 0x2Cu, c.ebp);  // 005F471C mov [esp+0x2C], ebp
        CallAt(c, 0x004608A0, 0x005F4725);  // 005F4720 call 0x004608A0
        c.eax = R32(c.eax);  // 005F4725 mov eax, [eax]
    }
    c.edx = R32(0x8C98F0u);  // 005F4727 mov edx, [0x008C98F0]
    Push(c, 0x1u);  // 005F472D push 0x01
    W32(c.eax + 0xCu, c.edx);  // 005F472F mov [eax+0x0C], edx
    CallAt(c, 0x0011E540, 0x005F4737);  // 005F4732 call 0x0011E540
    c.eax = R32(0x921EBCu);  // 005F4737 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005F473C add esp, 0x04
    if (c.eax != c.ebp) {  // 005F4741 jz 0x005F4748
        c.ecx = c.eax + 0x4u;  // 005F4743 lea ecx, [eax+0x04]
        goto loc_005F474A;  // 005F4746 jmp 0x005F474A
    }
    c.ecx = 0u;  // 005F4748 xor ecx, ecx
loc_005F474A:
    c.eax = c.edi;  // 005F474A mov eax, edi
    Push(c, c.eax);  // 005F474C push eax
    Push(c, c.ecx);  // 005F474D push ecx
    c.eax = c.esp;  // 005F474E mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005F4750 mov [esp+0x48], esp
    Push(c, c.ecx);  // 005F4754 push ecx
    W32(c.eax, c.ebx);  // 005F4755 mov [eax], ebx
    c.ecx = R32(c.ecx);  // 005F4757 mov ecx, [ecx]
    c.eax = c.esp;  // 005F4759 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 005F475B mov [esp+0x4C], esp
    W32(c.eax, c.ecx);  // 005F475F mov [eax], ecx
    CallAt(c, 0x005DBD90, 0x005F4766);  // 005F4761 call 0x005DBD90
    c.ecx = R32(c.esp + 0x3Cu);  // 005F4766 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0xCu;  // 005F476A add esp, 0x0C
    c.edi = Pop(c);  // 005F476D pop edi
    c.esi = Pop(c);  // 005F476E pop esi
    c.ebp = Pop(c);  // 005F476F pop ebp
    W32(c.fs_base, c.ecx);  // 005F4770 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005F4777 pop ebx
    c.esp = c.esp + 0x2Cu;  // 005F4778 add esp, 0x2C
    return Ret(c);  // 005F477B ret
}

// BroLvl_gela_Event8EncounterB_2 (005FB2C0): calls BroLvl_gela_WaitTriggerOff ("trig_evnt08_encounterB"), the script interface's Objective_SetOrigin, the script interface's Objective_ToggleRing, the script interface's GScr_GetEntArray ("event8_salad1"), the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_TAC_04_EstablishA"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0 ("trig_evnt08_kcheck820"), the script interface's Scr_QueueNotify, the script interface's GScr_MoveTo, the script interface's GScr_ConnectPaths, BroLvl_gela_SetFriendlyChain, the script interface's GScr_GetEntArray ("trig_evnt08_encounterB_guys_stopper"), the script interface's GScr_Delete (notify hashes 0xFFFFFFFF, 0x41200000, 0x91BCA81A, 0x3F800000); in an SEH frame, its script strings released
void BroLvl_gela_Event8EncounterB_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005FB2C0 push 0xFFFFFFFF
    Push(c, 0x352A81u);  // 005FB2C2 push 0x352A81
    c.eax = R32(c.fs_base);  // 005FB2C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005FB2CD push eax
    W32(c.fs_base, c.esp);  // 005FB2CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005FB2D5 sub esp, 0x14
    Push(c, c.esi);  // 005FB2D8 push esi
    Push(c, c.ecx);  // 005FB2D9 push ecx
    c.ecx = c.esp;  // 005FB2DA mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005FB2DC mov [esp+0x08], esp
    Push(c, 0x80D800u);  // 005FB2E0 push 0x80D800
    CallAt(c, 0x0011EB50, 0x005FB2EA);  // 005FB2E5 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005FB2EF);  // 005FB2EA call 0x005BD600
    LoadSS(c, 0, R32(0x7FA96Cu));  // 005FB2EF movss xmm0, dword ptr [0x007FA96C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005FB2F7 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x80D7FCu));  // 005FB2FD movss xmm0, dword ptr [0x0080D7FC]
    c.eax = c.esp + 0x10u;  // 005FB305 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005FB309 push eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005FB30A movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EE48u));  // 005FB310 movss xmm0, dword ptr [0x0083EE48]
    Push(c, 0x1u);  // 005FB318 push 0x01
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005FB31A movss [esp+0x20], xmm0
    CallAt(c, R32(0x9222CCu), 0x005FB326);  // 005FB320 call [0x009222CC]
    Push(c, 0x1u);  // 005FB326 push 0x01
    CallAt(c, R32(0x9222D4u), 0x005FB32E);  // 005FB328 call [0x009222D4]
    c.esp = c.esp + 0x10u;  // 005FB32E add esp, 0x10
    Push(c, 0x80D7ECu);  // 005FB331 push 0x80D7EC
    c.ecx = c.esp + 0x8u;  // 005FB336 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005FB33F);  // 005FB33A call 0x0011EB50
    Push(c, 0x0u);  // 005FB33F push 0x00
    Push(c, 0x0u);  // 005FB341 push 0x00
    Push(c, 0x0u);  // 005FB343 push 0x00
    c.ecx = c.esp + 0x10u;  // 005FB345 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 005FB349 push 0xD786B4C
    Push(c, c.ecx);  // 005FB34E push ecx
    W32(c.esp + 0x34u, 0x0u);  // 005FB34F mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x005FB35D);  // 005FB357 call [0x009221C4]
    c.edx = R32(0x921EBCu);  // 005FB35D mov edx, [0x00921EBC]
    c.esp = c.esp + 0x14u;  // 005FB363 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005FB366 lea ecx, [esp+0x04]
    W32(c.edx + 0x87Cu, c.eax);  // 005FB36A mov [edx+0x87C], eax
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 005FB370 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005FB37D);  // 005FB378 call 0x0011D640
    Push(c, 0x80D7D0u);  // 005FB37D push 0x80D7D0
    c.ecx = c.esp + 0x8u;  // 005FB382 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005FB38B);  // 005FB386 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005FB38B mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005FB390 mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005FB396 push 0x00
    Push(c, 0x0u);  // 005FB398 push 0x00
    c.ecx = c.esp + 0xCu;  // 005FB39A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005FB39E push ecx
    Push(c, c.eax);  // 005FB39F push eax
    W32(c.esp + 0x30u, 0x1u);  // 005FB3A0 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x92220Cu), 0x005FB3AE);  // 005FB3A8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005FB3AE add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005FB3B1 lea ecx, [esp+0x04]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 005FB3B5 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005FB3C2);  // 005FB3BD call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005FB3C2 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005FB3C9 jz 0x005FB3D0
        c.eax = c.eax + 0x4u;  // 005FB3CB add eax, 0x04
        goto loc_005FB3D2;  // 005FB3CE jmp 0x005FB3D2
    }
    c.eax = 0u;  // 005FB3D0 xor eax, eax
loc_005FB3D2:
    c.esi = R32(c.eax);  // 005FB3D2 mov esi, [eax]
    Push(c, 0xCu);  // 005FB3D4 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FB3DC);  // 005FB3D6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FB3DC add esp, 0x04
    if (c.eax != 0) {  // 005FB3E1 jz 0x005FB3F5
        W32(c.eax, 0x7F5BA0u);  // 005FB3E3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C12D0u);  // 005FB3E9 mov dword ptr [eax+0x04], 0x5C12D0
        W32(c.eax + 0x8u, c.esi);  // 005FB3F0 mov [eax+0x08], esi
        goto loc_005FB3F7;  // 005FB3F3 jmp 0x005FB3F7
    }
    c.eax = 0u;  // 005FB3F5 xor eax, eax
loc_005FB3F7:
    Push(c, 0x0u);  // 005FB3F7 push 0x00
    Push(c, c.eax);  // 005FB3F9 push eax
    Push(c, c.esi);  // 005FB3FA push esi
    Push(c, 0x0u);  // 005FB3FB push 0x00
    Push(c, 0x0u);  // 005FB3FD push 0x00
    Push(c, 0x0u);  // 005FB3FF push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FB407);  // 005FB401 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FB407 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FB40C add esp, 0x18
    if (c.eax != 0) {  // 005FB411 jz 0x005FB418
        c.eax = c.eax + 0x4u;  // 005FB413 add eax, 0x04
        goto loc_005FB41A;  // 005FB416 jmp 0x005FB41A
    }
    c.eax = 0u;  // 005FB418 xor eax, eax
loc_005FB41A:
    c.esi = R32(c.eax);  // 005FB41A mov esi, [eax]
    Push(c, 0xCu);  // 005FB41C push 0x0C
    CallAt(c, R32(0x922928u), 0x005FB424);  // 005FB41E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FB424 add esp, 0x04
    if (c.eax != 0) {  // 005FB429 jz 0x005FB43D
        W32(c.eax, 0x7F5BA0u);  // 005FB42B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F9190u);  // 005FB431 mov dword ptr [eax+0x04], 0x5F9190
        W32(c.eax + 0x8u, c.esi);  // 005FB438 mov [eax+0x08], esi
        goto loc_005FB43F;  // 005FB43B jmp 0x005FB43F
    }
    c.eax = 0u;  // 005FB43D xor eax, eax
loc_005FB43F:
    Push(c, 0x0u);  // 005FB43F push 0x00
    Push(c, c.eax);  // 005FB441 push eax
    Push(c, c.esi);  // 005FB442 push esi
    Push(c, 0x0u);  // 005FB443 push 0x00
    Push(c, 0x0u);  // 005FB445 push 0x00
    Push(c, 0x0u);  // 005FB447 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FB44F);  // 005FB449 call [0x0092216C]
    Push(c, 0x41200000u);  // 005FB44F push 0x41200000
    CallAt(c, 0x0011E4F0, 0x005FB459);  // 005FB454 call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 005FB459 add esp, 0x18
    c.ecx = c.esp;  // 005FB45C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005FB45E mov [esp+0x08], esp
    Push(c, 0x80D7B8u);  // 005FB462 push 0x80D7B8
    CallAt(c, 0x0011EB50, 0x005FB46C);  // 005FB467 call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005FB471);  // 005FB46C call 0x005C30F0
    c.eax = R32(0x921EBCu);  // 005FB471 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005FB476 add esp, 0x04
    if (c.eax != 0) {  // 005FB47B jz 0x005FB482
        c.eax = c.eax + 0x4u;  // 005FB47D add eax, 0x04
        goto loc_005FB484;  // 005FB480 jmp 0x005FB484
    }
    c.eax = 0u;  // 005FB482 xor eax, eax
loc_005FB484:
    c.eax = R32(c.eax);  // 005FB484 mov eax, [eax]
    Push(c, 0x91BCA81Au);  // 005FB486 push 0x91BCA81A
    Push(c, c.eax);  // 005FB48B push eax
    CallAt(c, R32(0x9221A4u), 0x005FB492);  // 005FB48C call [0x009221A4]
    c.xmm[0] = X86Xmm{};  // 005FB492 xorps xmm0, xmm0
    c.edx = R32(0x921EBCu);  // 005FB495 mov edx, [0x00921EBC]
    Push(c, 0x0u);  // 005FB49B push 0x00
    Push(c, 0x0u);  // 005FB49D push 0x00
    Push(c, 0x3F800000u);  // 005FB49F push 0x3F800000
    c.ecx = c.esp + 0x20u;  // 005FB4A4 lea ecx, [esp+0x20]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005FB4A8 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005FB4AE movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005FB4B4 movss [esp+0x28], xmm0
    c.eax = R32(c.edx + 0x87Cu);  // 005FB4BA mov eax, [edx+0x87C]
    Push(c, c.ecx);  // 005FB4C0 push ecx
    Push(c, c.eax);  // 005FB4C1 push eax
    CallAt(c, R32(0x922794u), 0x005FB4C8);  // 005FB4C2 call [0x00922794]
    c.edx = R32(0x921EBCu);  // 005FB4C8 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x87Cu);  // 005FB4CE mov eax, [edx+0x87C]
    Push(c, c.eax);  // 005FB4D4 push eax
    CallAt(c, R32(0x922574u), 0x005FB4DB);  // 005FB4D5 call [0x00922574]
    c.esp = c.esp + 0x1Cu;  // 005FB4DB add esp, 0x1C
    c.ecx = c.esp;  // 005FB4DE mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005FB4E0 mov [esp+0x08], esp
    Push(c, 0x80C3A8u);  // 005FB4E4 push 0x80C3A8
    CallAt(c, 0x0011EB50, 0x005FB4EE);  // 005FB4E9 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005FB4F3);  // 005FB4EE call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005FB4F3 add esp, 0x04
    Push(c, 0x80D2F8u);  // 005FB4F6 push 0x80D2F8
    c.ecx = c.esp + 0xCu;  // 005FB4FB lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005FB504);  // 005FB4FF call 0x0011EB50
    Push(c, 0x0u);  // 005FB504 push 0x00
    Push(c, 0x0u);  // 005FB506 push 0x00
    Push(c, 0x0u);  // 005FB508 push 0x00
    c.eax = c.esp + 0x14u;  // 005FB50A lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 005FB50E push 0xD786B4C
    Push(c, c.eax);  // 005FB513 push eax
    W32(c.esp + 0x34u, 0x2u);  // 005FB514 mov dword ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9221C4u), 0x005FB522);  // 005FB51C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005FB522 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005FB525 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 005FB529 mov esi, eax
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 005FB52B mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005FB538);  // 005FB533 call 0x0011D640
    Push(c, c.esi);  // 005FB538 push esi
    CallAt(c, R32(0x922540u), 0x005FB53F);  // 005FB539 call [0x00922540]
    c.ecx = R32(c.esp + 0x1Cu);  // 005FB53F mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 005FB543 add esp, 0x04
    W32(c.fs_base, c.ecx);  // 005FB546 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005FB54D pop esi
    c.esp = c.esp + 0x20u;  // 005FB54E add esp, 0x20
    return Ret(c);  // 005FB551 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005C0770) { decomp::BroLvl_gela_EndOn_Wait_SQD_HAW_SIT_14_SecondFloo(ctx); }
DECOMP_FUNC(005C3EF0) { decomp::BroLvl_gela_Event8TunnelBattle(ctx); }
DECOMP_FUNC(005C9280) { decomp::BroLvl_gela_SuppressLines_2(ctx); }
DECOMP_FUNC(005CB7C0) { decomp::BroLvl_gela_Event2DeleteDenley(ctx); }
DECOMP_FUNC(005D3CE0) { decomp::BroLvl_gela_QueueNotify_GetNode_targetname(ctx); }
DECOMP_FUNC(005DE860) { decomp::BroLvl_gela_CheckpointIntroEnd(ctx); }
DECOMP_FUNC(005E4FB0) { decomp::BroLvl_gela_EndOn_RandomInt_targetname(ctx); }
DECOMP_FUNC(005EBB60) { decomp::BroLvl_gela_Event3TrenchDPosCheck(ctx); }
DECOMP_FUNC(005F3800) { decomp::BroLvl_gela_Event6BunkerAxis(ctx); }
DECOMP_FUNC(005F4570) { decomp::BroLvl_gela_Event9Friendlies3(ctx); }
DECOMP_FUNC(005FB2C0) { decomp::BroLvl_gela_Event8EncounterB_2(ctx); }
