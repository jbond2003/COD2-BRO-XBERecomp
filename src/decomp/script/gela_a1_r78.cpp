// script / GELA mission section, agent 1 round 78: gela level script functions (one per code shape; the functions of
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

// BroLvl_gela_Event10KellyTalk_WaitTill_5B8870 (005B8870): the texts event10_kelly_talk, SQD_KEL_INA_02_Incoming, SQD_KEL_INA_03_Mortars, GEL_ADDL17_BLO_Youthinkit, GEL_ADDL18_HAW_Eitherwayy; calls ScriptString_FromText, Scr_WaitTill, ScriptString_Release, Scr_Wait; the script interface's 0x9221C4, 0x9221A4, 0x92220C; an SEH frame
void BroLvl_gela_Event10KellyTalk_WaitTill_5B8870(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B8870 push 0xFFFFFFFF
    Push(c, 0x34EA02u);  // 005B8872 push 0x34EA02
    c.eax = R32(c.fs_base);  // 005B8877 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B887D push eax
    W32(c.fs_base, c.esp);  // 005B887E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005B8885 sub esp, 0x0C
    Push(c, c.esi);  // 005B8888 push esi
    Push(c, 0x808804u);  // 005B8889 push 0x808804
    c.ecx = c.esp + 0x8u;  // 005B888E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B8897);  // 005B8892 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 005B8897 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005B889C push eax
    Push(c, c.ecx);  // 005B889D push ecx
    W32(c.esp + 0x14u, c.esp);  // 005B889E mov [esp+0x14], esp
    c.esi = c.esp;  // 005B88A2 mov esi, esp
    Push(c, 0x0u);  // 005B88A4 push 0x00
    Push(c, 0x0u);  // 005B88A6 push 0x00
    Push(c, 0x0u);  // 005B88A8 push 0x00
    c.eax = c.esp + 0x18u;  // 005B88AA lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005B88AE push 0xD786B4C
    Push(c, c.eax);  // 005B88B3 push eax
    W32(c.esp + 0x34u, 0x0u);  // 005B88B4 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x005B88C2);  // 005B88BC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005B88C2 add esp, 0x14
    W32(c.esi, c.eax);  // 005B88C5 mov [esi], eax
    CallAt(c, 0x0011E570, 0x005B88CC);  // 005B88C7 call 0x0011E570
    c.esi = c.esi | 0xFFFFFFFFu;  // 005B88CC or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 005B88CF add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 005B88D2 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.esi);  // 005B88D6 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x005B88DF);  // 005B88DA call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005B88DF mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005B88E6 jz 0x005B88ED
        c.eax = c.eax + 0x4u;  // 005B88E8 add eax, 0x04
        goto loc_005B88EF;  // 005B88EB jmp 0x005B88EF
    }
    c.eax = 0u;  // 005B88ED xor eax, eax
loc_005B88EF:
    c.eax = R32(c.eax);  // 005B88EF mov eax, [eax]
    Push(c, 0x305ECE7Eu);  // 005B88F1 push 0x305ECE7E
    Push(c, c.eax);  // 005B88F6 push eax
    CallAt(c, R32(0x9221A4u), 0x005B88FD);  // 005B88F7 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005B88FD add esp, 0x08
    Push(c, 0x7FB878u);  // 005B8900 push 0x7FB878
    c.ecx = c.esp + 0x8u;  // 005B8905 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B890E);  // 005B8909 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005B890E mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x840u);  // 005B8914 mov eax, [ecx+0x840]
    Push(c, 0x0u);  // 005B891A push 0x00
    Push(c, 0x0u);  // 005B891C push 0x00
    c.edx = c.esp + 0xCu;  // 005B891E lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005B8922 push edx
    Push(c, c.eax);  // 005B8923 push eax
    W32(c.esp + 0x28u, 0x1u);  // 005B8924 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x92220Cu), 0x005B8932);  // 005B892C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B8932 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B8935 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.esi);  // 005B8939 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x005B8942);  // 005B893D call 0x0011D640
    Push(c, 0x3F800000u);  // 005B8942 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005B894C);  // 005B8947 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B894C add esp, 0x04
    Push(c, 0x8087ECu);  // 005B894F push 0x8087EC
    c.ecx = c.esp + 0x8u;  // 005B8954 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B895D);  // 005B8958 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005B895D mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x840u);  // 005B8962 mov eax, [eax+0x840]
    Push(c, 0x0u);  // 005B8968 push 0x00
    Push(c, 0x0u);  // 005B896A push 0x00
    c.ecx = c.esp + 0xCu;  // 005B896C lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B8970 push ecx
    Push(c, c.eax);  // 005B8971 push eax
    W32(c.esp + 0x28u, 0x2u);  // 005B8972 mov dword ptr [esp+0x28], 0x02
    CallAt(c, R32(0x92220Cu), 0x005B8980);  // 005B897A call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B8980 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B8983 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.esi);  // 005B8987 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x005B8990);  // 005B898B call 0x0011D640
    Push(c, 0x3FA66666u);  // 005B8990 push 0x3FA66666
    CallAt(c, 0x0011E4F0, 0x005B899A);  // 005B8995 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B899A add esp, 0x04
    Push(c, 0x8087D0u);  // 005B899D push 0x8087D0
    c.ecx = c.esp + 0x8u;  // 005B89A2 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B89AB);  // 005B89A6 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B89AB mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005B89B1 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005B89B7 push 0x00
    Push(c, 0x0u);  // 005B89B9 push 0x00
    c.ecx = c.esp + 0xCu;  // 005B89BB lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B89BF push ecx
    Push(c, c.eax);  // 005B89C0 push eax
    W32(c.esp + 0x28u, 0x3u);  // 005B89C1 mov dword ptr [esp+0x28], 0x03
    CallAt(c, R32(0x92220Cu), 0x005B89CF);  // 005B89C9 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B89CF add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B89D2 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.esi);  // 005B89D6 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x005B89DF);  // 005B89DA call 0x0011D640
    Push(c, 0x3FA66666u);  // 005B89DF push 0x3FA66666
    CallAt(c, 0x0011E4F0, 0x005B89E9);  // 005B89E4 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B89E9 add esp, 0x04
    Push(c, 0x8087B4u);  // 005B89EC push 0x8087B4
    c.ecx = c.esp + 0xCu;  // 005B89F1 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005B89FA);  // 005B89F5 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B89FA mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005B8A00 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005B8A06 push 0x00
    Push(c, 0x0u);  // 005B8A08 push 0x00
    c.ecx = c.esp + 0x10u;  // 005B8A0A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005B8A0E push ecx
    Push(c, c.eax);  // 005B8A0F push eax
    W32(c.esp + 0x28u, 0x4u);  // 005B8A10 mov dword ptr [esp+0x28], 0x04
    CallAt(c, R32(0x92220Cu), 0x005B8A1E);  // 005B8A18 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B8A1E add esp, 0x10
    W32(c.esp + 0x18u, c.esi);  // 005B8A21 mov [esp+0x18], esi
    c.ecx = c.esp + 0x8u;  // 005B8A25 lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x005B8A2E);  // 005B8A29 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 005B8A2E mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 005B8A32 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005B8A39 pop esi
    c.esp = c.esp + 0x18u;  // 005B8A3A add esp, 0x18
    return Ret(c);  // 005B8A3D ret
}

// BroLvl_gela_DroneGarandFire_WaitNotifyLoop_5BDFA0 (005BDFA0): the texts gela_drone, fire, tag_flash, script_origin, mf_star_10_30_w, Garand_fire; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, Scr_WaitFrames; the script interface's 0x9225F0, 0x92261C, 0x9222F0, 0x9224FC, 0x9221DC; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_gela_DroneGarandFire_WaitNotifyLoop_5BDFA0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BDFA0 push 0xFFFFFFFF
    Push(c, 0x34EF91u);  // 005BDFA2 push 0x34EF91
    c.eax = R32(c.fs_base);  // 005BDFA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BDFAD push eax
    W32(c.fs_base, c.esp);  // 005BDFAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005BDFB5 sub esp, 0x20
    Push(c, c.ebp);  // 005BDFB8 push ebp
    Push(c, c.esi);  // 005BDFB9 push esi
    Push(c, c.edi);  // 005BDFBA push edi
    Push(c, 0x808BA8u);  // 005BDFBB push 0x808BA8
    c.ecx = c.esp + 0x10u;  // 005BDFC0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005BDFC9);  // 005BDFC4 call 0x0011EB50
    c.edi = R32(c.esp + 0x3Cu);  // 005BDFC9 mov edi, [esp+0x3C]
    c.eax = c.esp + 0xCu;  // 005BDFCD lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005BDFD1 push eax
    Push(c, c.edi);  // 005BDFD2 push edi
    W32(c.esp + 0x3Cu, 0x0u);  // 005BDFD3 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9225F0u), 0x005BDFE1);  // 005BDFDB call [0x009225F0]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005BDFE1 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 005BDFE4 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005BDFE7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.ebp);  // 005BDFEB mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x005BDFF4);  // 005BDFEF call 0x0011D640
    Push(c, 0x82C09Cu);  // 005BDFF4 push 0x82C09C
    Push(c, c.ecx);  // 005BDFF9 push ecx
    c.eax = c.esp;  // 005BDFFA mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 005BDFFC mov [esp+0x44], esp
    W32(c.eax, c.edi);  // 005BE000 mov [eax], edi
    CallAt(c, 0x0011E750, 0x005BE007);  // 005BE002 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 005BE007 add esp, 0x08
    Push(c, 0x8389C0u);  // 005BE00A push 0x8389C0
    c.ecx = c.esp + 0x10u;  // 005BE00F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005BE018);  // 005BE013 call 0x0011EB50
    Push(c, 0x83AB88u);  // 005BE018 push 0x83AB88
    c.ecx = c.esp + 0x40u;  // 005BE01D lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, 0x1u);  // 005BE021 mov dword ptr [esp+0x38], 0x01
    CallAt(c, 0x0011EB50, 0x005BE02E);  // 005BE029 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 005BE02E movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0xCu;  // 005BE036 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005BE03A push ecx
    c.edx = c.esp + 0x18u;  // 005BE03B lea edx, [esp+0x18]
    Push(c, c.edx);  // 005BE03F push edx
    Push(c, c.edi);  // 005BE040 push edi
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 005BE041 mov byte ptr [esp+0x40], 0x02
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005BE046 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005BE04C movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005BE052 movss [esp+0x28], xmm0
    CallAt(c, R32(0x92261Cu), 0x005BE05E);  // 005BE058 call [0x0092261C]
    c.eax = R32(c.esp + 0x20u);  // 005BE05E mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 005BE062 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 005BE066 mov edx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.eax);  // 005BE06A mov [esp+0x2C], eax
    Push(c, 0x0u);  // 005BE06E push 0x00
    c.eax = c.esp + 0x30u;  // 005BE070 lea eax, [esp+0x30]
    W32(c.esp + 0x34u, c.ecx);  // 005BE074 mov [esp+0x34], ecx
    Push(c, c.eax);  // 005BE078 push eax
    c.ecx = c.esp + 0x50u;  // 005BE079 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 005BE07D push ecx
    W32(c.esp + 0x40u, c.edx);  // 005BE07E mov [esp+0x40], edx
    CallAt(c, R32(0x9222F0u), 0x005BE088);  // 005BE082 call [0x009222F0]
    c.esp = c.esp + 0x18u;  // 005BE088 add esp, 0x18
    c.ecx = c.esp + 0x3Cu;  // 005BE08B lea ecx, [esp+0x3C]
    c.esi = c.eax;  // 005BE08F mov esi, eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 005BE091 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x005BE09B);  // 005BE096 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005BE09B lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.ebp);  // 005BE09F mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x005BE0A8);  // 005BE0A3 call 0x0011D640
    Push(c, c.edi);  // 005BE0A8 push edi
    Push(c, c.esi);  // 005BE0A9 push esi
    CallAt(c, R32(0x9224FCu), 0x005BE0B0);  // 005BE0AA call [0x009224FC]
    Push(c, 0x0u);  // 005BE0B0 push 0x00
    CallAt(c, 0x0011E540, 0x005BE0B7);  // 005BE0B2 call 0x0011E540
    c.esp = c.esp + 0xCu;  // 005BE0B7 add esp, 0x0C
    Push(c, 0x808CD8u);  // 005BE0BA push 0x808CD8
    c.ecx = c.esp + 0x40u;  // 005BE0BF lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x005BE0C8);  // 005BE0C3 call 0x0011EB50
    Push(c, 0x0u);  // 005BE0C8 push 0x00
    Push(c, 0x0u);  // 005BE0CA push 0x00
    Push(c, 0x0u);  // 005BE0CC push 0x00
    c.edx = c.esp + 0x48u;  // 005BE0CE lea edx, [esp+0x48]
    W32(c.esp + 0x40u, 0x3u);  // 005BE0D2 mov dword ptr [esp+0x40], 0x03
    Push(c, c.edx);  // 005BE0DA push edx
    Push(c, c.esi);  // 005BE0DB push esi
    CallAt(c, R32(0x9221DCu), 0x005BE0E2);  // 005BE0DC call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BE0E2 add esp, 0x14
    c.ecx = c.esp + 0x3Cu;  // 005BE0E5 lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, c.ebp);  // 005BE0E9 mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x005BE0F2);  // 005BE0ED call 0x0011D640
    Push(c, 0x808CCCu);  // 005BE0F2 push 0x808CCC
    c.ecx = c.esp + 0x40u;  // 005BE0F7 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x005BE100);  // 005BE0FB call 0x0011EB50
    Push(c, 0x0u);  // 005BE100 push 0x00
    Push(c, 0x0u);  // 005BE102 push 0x00
    Push(c, 0x0u);  // 005BE104 push 0x00
    c.eax = c.esp + 0x48u;  // 005BE106 lea eax, [esp+0x48]
    Push(c, c.eax);  // 005BE10A push eax
    Push(c, c.esi);  // 005BE10B push esi
    W32(c.esp + 0x48u, 0x4u);  // 005BE10C mov dword ptr [esp+0x48], 0x04
    CallAt(c, R32(0x9221DCu), 0x005BE11A);  // 005BE114 call [0x009221DC]
    c.ecx = c.esp + 0x50u;  // 005BE11A lea ecx, [esp+0x50]
loc_005BE11E:
    c.esp = c.esp + 0x14u;  // 005BE11E add esp, 0x14
    W32(c.esp + 0x34u, c.ebp);  // 005BE121 mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x005BE12A);  // 005BE125 call 0x0011D640
    Push(c, 0x82C09Cu);  // 005BE12A push 0x82C09C
    Push(c, c.ecx);  // 005BE12F push ecx
    c.eax = c.esp;  // 005BE130 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005BE132 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005BE136 mov [eax], edi
    CallAt(c, 0x0011E750, 0x005BE13D);  // 005BE138 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 005BE13D add esp, 0x08
    Push(c, 0x808CD8u);  // 005BE140 push 0x808CD8
    c.ecx = c.esp + 0x40u;  // 005BE145 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x005BE14E);  // 005BE149 call 0x0011EB50
    Push(c, 0x0u);  // 005BE14E push 0x00
    Push(c, 0x0u);  // 005BE150 push 0x00
    Push(c, 0x0u);  // 005BE152 push 0x00
    c.ecx = c.esp + 0x48u;  // 005BE154 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005BE158 push ecx
    Push(c, c.esi);  // 005BE159 push esi
    W32(c.esp + 0x48u, 0x5u);  // 005BE15A mov dword ptr [esp+0x48], 0x05
    CallAt(c, R32(0x9221DCu), 0x005BE168);  // 005BE162 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BE168 add esp, 0x14
    c.ecx = c.esp + 0x3Cu;  // 005BE16B lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, c.ebp);  // 005BE16F mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x005BE178);  // 005BE173 call 0x0011D640
    Push(c, 0x808CCCu);  // 005BE178 push 0x808CCC
    c.ecx = c.esp + 0x14u;  // 005BE17D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005BE186);  // 005BE181 call 0x0011EB50
    Push(c, 0x0u);  // 005BE186 push 0x00
    Push(c, 0x0u);  // 005BE188 push 0x00
    Push(c, 0x0u);  // 005BE18A push 0x00
    c.edx = c.esp + 0x1Cu;  // 005BE18C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005BE190 push edx
    Push(c, c.esi);  // 005BE191 push esi
    W32(c.esp + 0x48u, 0x6u);  // 005BE192 mov dword ptr [esp+0x48], 0x06
    CallAt(c, R32(0x9221DCu), 0x005BE1A0);  // 005BE19A call [0x009221DC]
    c.ecx = c.esp + 0x24u;  // 005BE1A0 lea ecx, [esp+0x24]
    goto loc_005BE11E;  // 005BE1A4 jmp 0x005BE11E
}

// BroLvl_gela_AttachGrenadeModel_WaitNotify_5BF3E0 (005BF3E0): the texts attach, tag_weapon_left, script_model, w_us_nade_world, blam; calls ScrWait_NotifyName, ScriptString_FromText, ScriptString_Release; the script interface's 0x92261C, 0x9222F0, 0x922548, 0x9224F4, 0x922540; an SEH frame
void BroLvl_gela_AttachGrenadeModel_WaitNotify_5BF3E0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BF3E0 push 0xFFFFFFFF
    Push(c, 0x34F145u);  // 005BF3E2 push 0x34F145
    c.eax = R32(c.fs_base);  // 005BF3E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BF3ED push eax
    W32(c.fs_base, c.esp);  // 005BF3EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 005BF3F5 sub esp, 0x3C
    Push(c, c.esi);  // 005BF3F8 push esi
    Push(c, 0x800B14u);  // 005BF3F9 push 0x800B14
    Push(c, c.ecx);  // 005BF3FE push ecx
    c.ecx = R32(0x921EBCu);  // 005BF3FF mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x848u);  // 005BF405 mov edx, [ecx+0x848]
    c.eax = c.esp;  // 005BF40B mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005BF40D mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 005BF411 mov [eax], edx
    CallAt(c, 0x0011E750, 0x005BF418);  // 005BF413 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 005BF418 add esp, 0x08
    Push(c, 0x831E28u);  // 005BF41B push 0x831E28
    c.ecx = c.esp + 0xCu;  // 005BF420 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005BF429);  // 005BF424 call 0x0011EB50
    Push(c, 0x83AB98u);  // 005BF429 push 0x83AB98
    c.ecx = c.esp + 0x8u;  // 005BF42E lea ecx, [esp+0x08]
    W32(c.esp + 0x4Cu, 0x0u);  // 005BF432 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011EB50, 0x005BF43F);  // 005BF43A call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005BF43F mov eax, [0x00921EBC]
    LoadSS(c, 0, R32(0x922EB8u));  // 005BF444 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax + 0x848u);  // 005BF44C mov eax, [eax+0x848]
    c.ecx = c.esp + 0x8u;  // 005BF452 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005BF456 push ecx
    c.edx = c.esp + 0x14u;  // 005BF457 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005BF45B push edx
    Push(c, c.eax);  // 005BF45C push eax
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 005BF45D mov byte ptr [esp+0x54], 0x01
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005BF462 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005BF468 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005BF46E movss [esp+0x24], xmm0
    CallAt(c, R32(0x92261Cu), 0x005BF47A);  // 005BF474 call [0x0092261C]
    c.eax = R32(c.esp + 0x1Cu);  // 005BF47A mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 005BF47E mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 005BF482 mov edx, [esp+0x24]
    W32(c.esp + 0x28u, c.eax);  // 005BF486 mov [esp+0x28], eax
    Push(c, 0x0u);  // 005BF48A push 0x00
    c.eax = c.esp + 0x2Cu;  // 005BF48C lea eax, [esp+0x2C]
    W32(c.esp + 0x30u, c.ecx);  // 005BF490 mov [esp+0x30], ecx
    Push(c, c.eax);  // 005BF494 push eax
    c.ecx = c.esp + 0x18u;  // 005BF495 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005BF499 push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 005BF49A mov [esp+0x3C], edx
    CallAt(c, R32(0x9222F0u), 0x005BF4A4);  // 005BF49E call [0x009222F0]
    c.esp = c.esp + 0x18u;  // 005BF4A4 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 005BF4A7 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005BF4AB mov esi, eax
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 005BF4AD mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x005BF4B7);  // 005BF4B2 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 005BF4B7 lea ecx, [esp+0x08]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 005BF4BB mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BF4C8);  // 005BF4C3 call 0x0011D640
    Push(c, 0x7F5CECu);  // 005BF4C8 push 0x7F5CEC
    c.ecx = c.esp + 0xCu;  // 005BF4CD lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005BF4D6);  // 005BF4D1 call 0x0011EB50
    Push(c, 0x0u);  // 005BF4D6 push 0x00
    c.edx = c.esp + 0xCu;  // 005BF4D8 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005BF4DC push edx
    Push(c, c.esi);  // 005BF4DD push esi
    W32(c.esp + 0x54u, 0x2u);  // 005BF4DE mov dword ptr [esp+0x54], 0x02
    CallAt(c, R32(0x922548u), 0x005BF4EC);  // 005BF4E6 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005BF4EC add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 005BF4EF lea ecx, [esp+0x08]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 005BF4F3 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BF500);  // 005BF4FB call 0x0011D640
    Push(c, 0x831E28u);  // 005BF500 push 0x831E28
    c.ecx = c.esp + 0x10u;  // 005BF505 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005BF50E);  // 005BF509 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005BF50E xorps xmm0, xmm0
    c.eax = R32(0x921EBCu);  // 005BF511 mov eax, [0x00921EBC]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005BF516 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005BF51C movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005BF522 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005BF528 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005BF52E movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005BF534 movss [esp+0x3C], xmm0
    c.eax = R32(c.eax + 0x848u);  // 005BF53A mov eax, [eax+0x848]
    W32(c.esp + 0x48u, 0x3u);  // 005BF540 mov dword ptr [esp+0x48], 0x03
    Push(c, 0x0u);  // 005BF548 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 005BF54A lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005BF54E push ecx
    c.edx = c.esp + 0x3Cu;  // 005BF54F lea edx, [esp+0x3C]
    Push(c, c.edx);  // 005BF553 push edx
    c.ecx = c.esp + 0x18u;  // 005BF554 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005BF558 push ecx
    Push(c, c.eax);  // 005BF559 push eax
    Push(c, c.esi);  // 005BF55A push esi
    CallAt(c, R32(0x9224F4u), 0x005BF561);  // 005BF55B call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005BF561 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 005BF564 lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 005BF568 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BF575);  // 005BF570 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005BF575 mov edx, [0x00921EBC]
    Push(c, 0x808EA8u);  // 005BF57B push 0x808EA8
    Push(c, c.ecx);  // 005BF580 push ecx
    c.ecx = R32(c.edx + 0x848u);  // 005BF581 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 005BF587 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005BF589 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 005BF58D mov [eax], ecx
    CallAt(c, 0x0011E750, 0x005BF594);  // 005BF58F call 0x0011E750
    Push(c, c.esi);  // 005BF594 push esi
    CallAt(c, R32(0x922540u), 0x005BF59B);  // 005BF595 call [0x00922540]
    c.ecx = R32(c.esp + 0x4Cu);  // 005BF59B mov ecx, [esp+0x4C]
    c.esp = c.esp + 0xCu;  // 005BF59F add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 005BF5A2 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005BF5A9 pop esi
    c.esp = c.esp + 0x48u;  // 005BF5AA add esp, 0x48
    return Ret(c);  // 005BF5AD ret
}

// BroLvl_gela_WaitLoop_5C0560 (005C0560): the texts event6_balc1, movedone; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, ScrWait_NotifyName; the script interface's 0x9221C4, 0x922B20, 0x922524, 0x922268, 0x922794, 0x9227AC; a loop; an SEH frame
void BroLvl_gela_WaitLoop_5C0560(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 005C0560 push 0xFFFFFFFF
    Push(c, 0x34F27Du);  // 005C0562 push 0x34F27D
    c.eax = R32(c.fs_base);  // 005C0567 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C056D push eax
    W32(c.fs_base, c.esp);  // 005C056E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 005C0575 sub esp, 0x40
    Push(c, c.esi);  // 005C0578 push esi
    Push(c, 0x809110u);  // 005C0579 push 0x809110
    c.ecx = c.esp + 0x8u;  // 005C057E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C0587);  // 005C0582 call 0x0011EB50
    Push(c, 0x0u);  // 005C0587 push 0x00
    Push(c, 0x0u);  // 005C0589 push 0x00
    Push(c, 0x0u);  // 005C058B push 0x00
    c.eax = c.esp + 0x10u;  // 005C058D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 005C0591 push 0xD786B4C
    Push(c, c.eax);  // 005C0596 push eax
    W32(c.esp + 0x60u, 0x0u);  // 005C0597 mov dword ptr [esp+0x60], 0x00
    CallAt(c, R32(0x9221C4u), 0x005C05A5);  // 005C059F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005C05A5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005C05A8 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005C05AC mov esi, eax
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 005C05AE mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C05BB);  // 005C05B6 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 005C05BB lea ecx, [esp+0x38]
    Push(c, c.esi);  // 005C05BF push esi
    Push(c, c.ecx);  // 005C05C0 push ecx
    CallAt(c, R32(0x922B20u), 0x005C05C7);  // 005C05C1 call [0x00922B20]
    c.edx = R32(c.eax);  // 005C05C7 mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 005C05C9 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x1Cu, c.edx);  // 005C05D1 mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 005C05D5 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 005C05D8 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 005C05DC mov edx, [eax+0x08]
    c.eax = R32(0x921EBCu);  // 005C05DF mov eax, [0x00921EBC]
    c.ecx = c.esp + 0x10u;  // 005C05E4 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edx);  // 005C05E8 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x7F8u);  // 005C05EC mov eax, [eax+0x7F8]
    Push(c, c.ecx);  // 005C05F2 push ecx
    Push(c, c.eax);  // 005C05F3 push eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005C05F4 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005C05FA movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005C0600 movss [esp+0x20], xmm0
    CallAt(c, R32(0x922524u), 0x005C060C);  // 005C0606 call [0x00922524]
    c.edx = R32(c.esp + 0x18u);  // 005C060C mov edx, [esp+0x18]
    c.eax = R32(c.esp + 0x1Cu);  // 005C0610 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 005C0614 mov ecx, [esp+0x20]
    W32(c.esp + 0x30u, c.edx);  // 005C0618 mov [esp+0x30], edx
    c.edx = c.esp + 0x24u;  // 005C061C lea edx, [esp+0x24]
    W32(c.esp + 0x34u, c.eax);  // 005C0620 mov [esp+0x34], eax
    Push(c, c.edx);  // 005C0624 push edx
    c.eax = c.esp + 0x34u;  // 005C0625 lea eax, [esp+0x34]
    Push(c, c.eax);  // 005C0629 push eax
    W32(c.esp + 0x40u, c.ecx);  // 005C062A mov [esp+0x40], ecx
    CallAt(c, R32(0x922268u), 0x005C0634);  // 005C062E call [0x00922268]
    x87_push(c, double(F(0x83EFCCu)));  // 005C0634 fld [0x0083EFCC]
    c.esp = c.esp + 0x18u;  // 005C063A add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005C063D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005C063F fstp st0
    if (da > db) goto loc_005C06E6;  // 005C0641 jnbe 0x005C06E6
    goto loc_005C0650;  // 005C0647 jmp 0x005C0650
loc_005C0650:
    Push(c, 0x3F800000u);  // 005C0650 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005C065A);  // 005C0655 call 0x0011E4F0
    c.ecx = c.esp + 0x3Cu;  // 005C065A lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 005C065E push esi
    Push(c, c.ecx);  // 005C065F push ecx
    CallAt(c, R32(0x922B20u), 0x005C0666);  // 005C0660 call [0x00922B20]
    c.edx = R32(c.eax);  // 005C0666 mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 005C0668 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x20u, c.edx);  // 005C0670 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 005C0674 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 005C0677 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 005C067B mov edx, [eax+0x08]
    c.eax = R32(0x921EBCu);  // 005C067E mov eax, [0x00921EBC]
    c.ecx = c.esp + 0x14u;  // 005C0683 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.edx);  // 005C0687 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x7F8u);  // 005C068B mov eax, [eax+0x7F8]
    Push(c, c.ecx);  // 005C0691 push ecx
    Push(c, c.eax);  // 005C0692 push eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005C0693 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005C0699 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005C069F movss [esp+0x24], xmm0
    CallAt(c, R32(0x922524u), 0x005C06AB);  // 005C06A5 call [0x00922524]
    c.edx = R32(c.esp + 0x1Cu);  // 005C06AB mov edx, [esp+0x1C]
    c.eax = R32(c.esp + 0x20u);  // 005C06AF mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 005C06B3 mov ecx, [esp+0x24]
    W32(c.esp + 0x34u, c.edx);  // 005C06B7 mov [esp+0x34], edx
    c.edx = c.esp + 0x28u;  // 005C06BB lea edx, [esp+0x28]
    W32(c.esp + 0x38u, c.eax);  // 005C06BF mov [esp+0x38], eax
    Push(c, c.edx);  // 005C06C3 push edx
    c.eax = c.esp + 0x38u;  // 005C06C4 lea eax, [esp+0x38]
    Push(c, c.eax);  // 005C06C8 push eax
    W32(c.esp + 0x44u, c.ecx);  // 005C06C9 mov [esp+0x44], ecx
    CallAt(c, R32(0x922268u), 0x005C06D3);  // 005C06CD call [0x00922268]
    x87_push(c, double(F(0x83EFCCu)));  // 005C06D3 fld [0x0083EFCC]
    c.esp = c.esp + 0x1Cu;  // 005C06D9 add esp, 0x1C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005C06DC fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005C06DE fstp st0
    if (!(da > db)) goto loc_005C0650;  // 005C06E0 jbe 0x005C0650
loc_005C06E6:
    LoadSS(c, 0, R32(0x80910Cu));  // 005C06E6 movss xmm0, dword ptr [0x0080910C]
    Push(c, 0x0u);  // 005C06EE push 0x00
    Push(c, 0x3F000000u);  // 005C06F0 push 0x3F000000
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005C06F5 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x809108u));  // 005C06FB movss xmm0, dword ptr [0x00809108]
    Push(c, 0x40400000u);  // 005C0703 push 0x40400000
    c.ecx = c.esp + 0x38u;  // 005C0708 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005C070C push ecx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005C070D movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EBB8u));  // 005C0713 movss xmm0, dword ptr [0x0083EBB8]
    Push(c, c.esi);  // 005C071B push esi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005C071C movss [esp+0x48], xmm0
    CallAt(c, R32(0x922794u), 0x005C0728);  // 005C0722 call [0x00922794]
    Push(c, 0x0u);  // 005C0728 push 0x00
    Push(c, 0x3DCCCCCDu);  // 005C072A push 0x3DCCCCCD
    Push(c, 0x3FC00000u);  // 005C072F push 0x3FC00000
    Push(c, 0x3FC00000u);  // 005C0734 push 0x3FC00000
    Push(c, c.esi);  // 005C0739 push esi
    CallAt(c, R32(0x9227ACu), 0x005C0740);  // 005C073A call [0x009227AC]
    c.esp = c.esp + 0x28u;  // 005C0740 add esp, 0x28
    Push(c, 0x83AC7Cu);  // 005C0743 push 0x83AC7C
    Push(c, c.ecx);  // 005C0748 push ecx
    c.eax = c.esp;  // 005C0749 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005C074B mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 005C074F mov [eax], esi
    CallAt(c, 0x0011E750, 0x005C0756);  // 005C0751 call 0x0011E750
    c.ecx = R32(c.esp + 0x4Cu);  // 005C0756 mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x8u;  // 005C075A add esp, 0x08
    W32(c.fs_base, c.ecx);  // 005C075D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005C0764 pop esi
    c.esp = c.esp + 0x4Cu;  // 005C0765 add esp, 0x4C
    return Ret(c);  // 005C0768 ret
}

// BroLvl_gela_Event10WallBehind_Wait_5C1CF0 (005C1CF0): a piece of BroLvl_gela_Event10WallBehind (+0x420); the texts 1101, 1102, 1103, 1103a, 1104, 33S@ffF@dkramer_141, 1105, 1106; calls Scr_Wait, ScriptString_FromText, BroLvl_gela_SetFriendlyChain, Scr_WaitTill; the script interface's 0x922230
void BroLvl_gela_Event10WallBehind_Wait_5C1CF0(X86Context& c) {
    Push(c, c.ecx);  // 005C1CF0 push ecx
    Push(c, 0x40A00000u);  // 005C1CF1 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005C1CFB);  // 005C1CF6 call 0x0011E4F0
    c.ecx = c.esp;  // 005C1CFB mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C1CFD mov [esp+0x04], esp
    Push(c, 0x809368u);  // 005C1D01 push 0x809368
    CallAt(c, 0x0011EB50, 0x005C1D0B);  // 005C1D06 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C1D10);  // 005C1D0B call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005C1D10 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005C1D15 add esp, 0x04
    if (c.eax != 0) {  // 005C1D1A jz 0x005C1D21
        c.ecx = c.eax + 0x4u;  // 005C1D1C lea ecx, [eax+0x04]
        goto loc_005C1D23;  // 005C1D1F jmp 0x005C1D23
    }
    c.ecx = 0u;  // 005C1D21 xor ecx, ecx
loc_005C1D23:
    c.eax = 0x22E40067u;  // 005C1D23 mov eax, 0x22E40067
    Push(c, c.eax);  // 005C1D28 push eax
    Push(c, c.ecx);  // 005C1D29 push ecx
    c.ecx = R32(c.ecx);  // 005C1D2A mov ecx, [ecx]
    c.eax = c.esp;  // 005C1D2C mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005C1D2E mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 005C1D32 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005C1D39);  // 005C1D34 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 005C1D39 add esp, 0x04
    c.ecx = c.esp;  // 005C1D3C mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C1D3E mov [esp+0x04], esp
    Push(c, 0x809360u);  // 005C1D42 push 0x809360
    CallAt(c, 0x0011EB50, 0x005C1D4C);  // 005C1D47 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C1D51);  // 005C1D4C call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005C1D51 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005C1D56 add esp, 0x04
    if (c.eax != 0) {  // 005C1D5B jz 0x005C1D62
        c.ecx = c.eax + 0x4u;  // 005C1D5D lea ecx, [eax+0x04]
        goto loc_005C1D64;  // 005C1D60 jmp 0x005C1D64
    }
    c.ecx = 0u;  // 005C1D62 xor ecx, ecx
loc_005C1D64:
    c.edx = R32(c.ecx);  // 005C1D64 mov edx, [ecx]
    c.eax = 0x1DA5DB7Fu;  // 005C1D66 mov eax, 0x1DA5DB7F
    Push(c, c.eax);  // 005C1D6B push eax
    Push(c, c.ecx);  // 005C1D6C push ecx
    c.eax = c.esp;  // 005C1D6D mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005C1D6F mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 005C1D73 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005C1D7A);  // 005C1D75 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 005C1D7A add esp, 0x04
    c.ecx = c.esp;  // 005C1D7D mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C1D7F mov [esp+0x04], esp
    Push(c, 0x809358u);  // 005C1D83 push 0x809358
    CallAt(c, 0x0011EB50, 0x005C1D8D);  // 005C1D88 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C1D92);  // 005C1D8D call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005C1D92 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005C1D97 add esp, 0x04
    if (c.eax != 0) {  // 005C1D9C jz 0x005C1DA3
        c.ecx = c.eax + 0x4u;  // 005C1D9E lea ecx, [eax+0x04]
        goto loc_005C1DA5;  // 005C1DA1 jmp 0x005C1DA5
    }
    c.ecx = 0u;  // 005C1DA3 xor ecx, ecx
loc_005C1DA5:
    c.eax = 0x24E40067u;  // 005C1DA5 mov eax, 0x24E40067
    Push(c, c.eax);  // 005C1DAA push eax
    Push(c, c.ecx);  // 005C1DAB push ecx
    c.ecx = R32(c.ecx);  // 005C1DAC mov ecx, [ecx]
    c.eax = c.esp;  // 005C1DAE mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005C1DB0 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 005C1DB4 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005C1DBB);  // 005C1DB6 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 005C1DBB add esp, 0x04
    c.ecx = c.esp;  // 005C1DBE mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C1DC0 mov [esp+0x04], esp
    Push(c, 0x809350u);  // 005C1DC4 push 0x809350
    CallAt(c, 0x0011EB50, 0x005C1DCE);  // 005C1DC9 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C1DD3);  // 005C1DCE call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005C1DD3 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005C1DD8 add esp, 0x04
    if (c.eax != 0) {  // 005C1DDD jz 0x005C1DE4
        c.ecx = c.eax + 0x4u;  // 005C1DDF lea ecx, [eax+0x04]
        goto loc_005C1DE6;  // 005C1DE2 jmp 0x005C1DE6
    }
    c.ecx = 0u;  // 005C1DE4 xor ecx, ecx
loc_005C1DE6:
    c.edx = R32(c.ecx);  // 005C1DE6 mov edx, [ecx]
    c.eax = 0x1DA5DB7Eu;  // 005C1DE8 mov eax, 0x1DA5DB7E
    Push(c, c.eax);  // 005C1DED push eax
    Push(c, c.ecx);  // 005C1DEE push ecx
    c.eax = c.esp;  // 005C1DEF mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005C1DF1 mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 005C1DF5 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005C1DFC);  // 005C1DF7 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 005C1DFC add esp, 0x04
    c.ecx = c.esp;  // 005C1DFF mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C1E01 mov [esp+0x04], esp
    Push(c, 0x809348u);  // 005C1E05 push 0x809348
    CallAt(c, 0x0011EB50, 0x005C1E0F);  // 005C1E0A call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C1E14);  // 005C1E0F call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005C1E14 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005C1E19 add esp, 0x04
    if (c.eax != 0) {  // 005C1E1E jz 0x005C1E25
        c.ecx = c.eax + 0x4u;  // 005C1E20 lea ecx, [eax+0x04]
        goto loc_005C1E27;  // 005C1E23 jmp 0x005C1E27
    }
    c.ecx = 0u;  // 005C1E25 xor ecx, ecx
loc_005C1E27:
    c.eax = 0xD413F967u;  // 005C1E27 mov eax, 0xD413F967
    Push(c, c.eax);  // 005C1E2C push eax
    Push(c, c.ecx);  // 005C1E2D push ecx
    c.ecx = R32(c.ecx);  // 005C1E2E mov ecx, [ecx]
    c.eax = c.esp;  // 005C1E30 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005C1E32 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 005C1E36 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005C1E3D);  // 005C1E38 call 0x0011E570
    Push(c, 0x40533333u);  // 005C1E3D push 0x40533333
    CallAt(c, R32(0x922230u), 0x005C1E48);  // 005C1E42 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x7FE9ECu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 005C1E48 fadd [0x007FE9EC]
    c.esp = c.esp + 0x8u;  // 005C1E4E add esp, 0x08
    FstpF(c, c.esp);  // 005C1E51 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C1E59);  // 005C1E54 call 0x0011E4F0
    c.ecx = c.esp;  // 005C1E59 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C1E5B mov [esp+0x04], esp
    Push(c, 0x809340u);  // 005C1E5F push 0x809340
    CallAt(c, 0x0011EB50, 0x005C1E69);  // 005C1E64 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C1E6E);  // 005C1E69 call 0x005BD570
    Push(c, 0x41A00000u);  // 005C1E6E push 0x41A00000
    CallAt(c, 0x0011E4F0, 0x005C1E78);  // 005C1E73 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005C1E78 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C1E7D add esp, 0x08
    if (c.eax != 0) {  // 005C1E82 jz 0x005C1E89
        c.eax = c.eax + 0x4u;  // 005C1E84 add eax, 0x04
        goto loc_005C1E8B;  // 005C1E87 jmp 0x005C1E8B
    }
    c.eax = 0u;  // 005C1E89 xor eax, eax
loc_005C1E8B:
    c.edx = R32(c.eax);  // 005C1E8B mov edx, [eax]
    c.ecx = 0xBD2158A0u;  // 005C1E8D mov ecx, 0xBD2158A0
    Push(c, c.ecx);  // 005C1E92 push ecx
    Push(c, c.ecx);  // 005C1E93 push ecx
    c.ecx = c.esp;  // 005C1E94 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005C1E96 mov [esp+0x08], esp
    W32(c.ecx, c.edx);  // 005C1E9A mov [ecx], edx
    CallAt(c, 0x0011E570, 0x005C1EA1);  // 005C1E9C call 0x0011E570
    c.esp = c.esp + 0x4u;  // 005C1EA1 add esp, 0x04
    c.ecx = c.esp;  // 005C1EA4 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C1EA6 mov [esp+0x04], esp
    Push(c, 0x809338u);  // 005C1EAA push 0x809338
    CallAt(c, 0x0011EB50, 0x005C1EB4);  // 005C1EAF call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C1EB9);  // 005C1EB4 call 0x005BD570
    c.esp = c.esp + 0x8u;  // 005C1EB9 add esp, 0x08
    return Ret(c);  // 005C1EBC ret
}

// BroLvl_gela_Event8EncounterA_2_Wait_5C3CB0 (005C3CB0): the texts trig_evnt08_encounterA, GEL_E08L01_HAW_OnMeWereHe_b, SQD_HAW_SIT_03_BehindTheW, trig_evnt08_kcheck810, SQD_HAW_SIT_01_Armor, 820, SQD_HAW_MVT_03_KeepMoving_a, SQD_KEL_MVT_08_MoveMove; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, ScriptString_Release, Scr_Wait, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0, BroLvl_gela_SetFriendlyChain; the script interface's 0x92220C; an SEH frame
void BroLvl_gela_Event8EncounterA_2_Wait_5C3CB0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C3CB0 push 0xFFFFFFFF
    Push(c, 0x34F5BDu);  // 005C3CB2 push 0x34F5BD
    c.eax = R32(c.fs_base);  // 005C3CB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C3CBD push eax
    W32(c.fs_base, c.esp);  // 005C3CBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005C3CC5 sub esp, 0x08
    Push(c, c.esi);  // 005C3CC8 push esi
    Push(c, c.ecx);  // 005C3CC9 push ecx
    c.ecx = c.esp;  // 005C3CCA mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005C3CCC mov [esp+0x08], esp
    Push(c, 0x809608u);  // 005C3CD0 push 0x809608
    CallAt(c, 0x0011EB50, 0x005C3CDA);  // 005C3CD5 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005C3CDF);  // 005C3CDA call 0x005BD600
    c.esp = c.esp + 0x4u;  // 005C3CDF add esp, 0x04
    Push(c, 0x8095ECu);  // 005C3CE2 push 0x8095EC
    c.ecx = c.esp + 0x8u;  // 005C3CE7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C3CF0);  // 005C3CEB call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005C3CF0 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005C3CF5 mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005C3CFB push 0x00
    Push(c, 0x0u);  // 005C3CFD push 0x00
    c.ecx = c.esp + 0xCu;  // 005C3CFF lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C3D03 push ecx
    Push(c, c.eax);  // 005C3D04 push eax
    W32(c.esp + 0x24u, 0x0u);  // 005C3D05 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92220Cu), 0x005C3D13);  // 005C3D0D call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005C3D13 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005C3D16 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C3D19 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C3D1D mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C3D26);  // 005C3D21 call 0x0011D640
    Push(c, 0x40400000u);  // 005C3D26 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005C3D30);  // 005C3D2B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C3D30 add esp, 0x04
    Push(c, 0x8095D0u);  // 005C3D33 push 0x8095D0
    c.ecx = c.esp + 0x8u;  // 005C3D38 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C3D41);  // 005C3D3C call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C3D41 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005C3D47 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005C3D4D push 0x00
    Push(c, 0x0u);  // 005C3D4F push 0x00
    c.ecx = c.esp + 0xCu;  // 005C3D51 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C3D55 push ecx
    Push(c, c.eax);  // 005C3D56 push eax
    W32(c.esp + 0x24u, 0x1u);  // 005C3D57 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x005C3D65);  // 005C3D5F call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C3D65 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C3D68 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C3D6C mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C3D75);  // 005C3D70 call 0x0011D640
    Push(c, 0x40A33333u);  // 005C3D75 push 0x40A33333
    CallAt(c, 0x0011E4F0, 0x005C3D7F);  // 005C3D7A call 0x0011E4F0
    c.ecx = c.esp;  // 005C3D7F mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005C3D81 mov [esp+0x08], esp
    Push(c, 0x8095B8u);  // 005C3D85 push 0x8095B8
    CallAt(c, 0x0011EB50, 0x005C3D8F);  // 005C3D8A call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005C3D94);  // 005C3D8F call 0x005C30F0
    c.esp = c.esp + 0x4u;  // 005C3D94 add esp, 0x04
    Push(c, 0x808850u);  // 005C3D97 push 0x808850
    c.ecx = c.esp + 0x8u;  // 005C3D9C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C3DA5);  // 005C3DA0 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C3DA5 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005C3DAB mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005C3DB1 push 0x00
    Push(c, 0x0u);  // 005C3DB3 push 0x00
    c.ecx = c.esp + 0xCu;  // 005C3DB5 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C3DB9 push ecx
    Push(c, c.eax);  // 005C3DBA push eax
    W32(c.esp + 0x24u, 0x2u);  // 005C3DBB mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x92220Cu), 0x005C3DC9);  // 005C3DC3 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C3DC9 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C3DCC lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C3DD0 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C3DD9);  // 005C3DD4 call 0x0011D640
    Push(c, c.ecx);  // 005C3DD9 push ecx
    c.ecx = c.esp;  // 005C3DDA mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005C3DDC mov [esp+0x08], esp
    Push(c, 0x8095B4u);  // 005C3DE0 push 0x8095B4
    CallAt(c, 0x0011EB50, 0x005C3DEA);  // 005C3DE5 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C3DEF);  // 005C3DEA call 0x005BD570
    Push(c, 0x40000000u);  // 005C3DEF push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005C3DF9);  // 005C3DF4 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 005C3DF9 add esp, 0x08
    Push(c, 0x809598u);  // 005C3DFC push 0x809598
    c.ecx = c.esp + 0x8u;  // 005C3E01 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C3E0A);  // 005C3E05 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C3E0A mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005C3E10 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005C3E16 push 0x00
    Push(c, 0x0u);  // 005C3E18 push 0x00
    c.ecx = c.esp + 0xCu;  // 005C3E1A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C3E1E push ecx
    Push(c, c.eax);  // 005C3E1F push eax
    W32(c.esp + 0x24u, 0x3u);  // 005C3E20 mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x92220Cu), 0x005C3E2E);  // 005C3E28 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C3E2E add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C3E31 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C3E35 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C3E3E);  // 005C3E39 call 0x0011D640
    Push(c, 0x40000000u);  // 005C3E3E push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005C3E48);  // 005C3E43 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C3E48 add esp, 0x04
    Push(c, 0x809580u);  // 005C3E4B push 0x809580
    c.ecx = c.esp + 0x8u;  // 005C3E50 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C3E59);  // 005C3E54 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C3E59 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005C3E5F mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005C3E65 push 0x00
    Push(c, 0x0u);  // 005C3E67 push 0x00
    c.ecx = c.esp + 0xCu;  // 005C3E69 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C3E6D push ecx
    Push(c, c.eax);  // 005C3E6E push eax
    W32(c.esp + 0x24u, 0x4u);  // 005C3E6F mov dword ptr [esp+0x24], 0x04
    CallAt(c, R32(0x92220Cu), 0x005C3E7D);  // 005C3E77 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C3E7D add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C3E80 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C3E84 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C3E8D);  // 005C3E88 call 0x0011D640
    Push(c, 0x40000000u);  // 005C3E8D push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005C3E97);  // 005C3E92 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C3E97 add esp, 0x04
    Push(c, 0x809580u);  // 005C3E9A push 0x809580
    c.ecx = c.esp + 0xCu;  // 005C3E9F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005C3EA8);  // 005C3EA3 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C3EA8 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005C3EAE mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005C3EB4 push 0x00
    Push(c, 0x0u);  // 005C3EB6 push 0x00
    c.ecx = c.esp + 0x10u;  // 005C3EB8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005C3EBC push ecx
    Push(c, c.eax);  // 005C3EBD push eax
    W32(c.esp + 0x24u, 0x5u);  // 005C3EBE mov dword ptr [esp+0x24], 0x05
    CallAt(c, R32(0x92220Cu), 0x005C3ECC);  // 005C3EC6 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C3ECC add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005C3ECF lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 005C3ED3 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C3EDC);  // 005C3ED7 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 005C3EDC mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 005C3EE0 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005C3EE7 pop esi
    c.esp = c.esp + 0x14u;  // 005C3EE8 add esp, 0x14
    return Ret(c);  // 005C3EEB ret
}

// BroLvl_gela_WaitFramesLoop_5C69F0 (005C69F0): a piece of FUN_005c6580 (+0x470); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_WaitFrames, BroLvl_gela_TankTurretFire; the script interface's 0x9221A4; a loop
void BroLvl_gela_WaitFramesLoop_5C69F0(X86Context& c) {
    Push(c, c.ebx);  // 005C69F0 push ebx
    Push(c, c.ebp);  // 005C69F1 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 005C69F2 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 005C69F6 push esi
    Push(c, c.edi);  // 005C69F7 push edi
    Push(c, 0x24F76131u);  // 005C69F8 push 0x24F76131
    Push(c, c.ebp);  // 005C69FD push ebp
    CallAt(c, R32(0x9221A4u), 0x005C6A04);  // 005C69FE call [0x009221A4]
    Push(c, c.ebp);  // 005C6A04 push ebp
    CallAt(c, 0x0011DB20, 0x005C6A0A);  // 005C6A05 call 0x0011DB20
    c.esi = c.eax;  // 005C6A0A mov esi, eax
    c.esp = c.esp + 0xCu;  // 005C6A0C add esp, 0x0C
    if (c.esi == 0) {  // 005C6A11 jnz 0x005C6A18
        c.esi = 0x922E94u;  // 005C6A13 mov esi, 0x922E94
    }
    Push(c, 0xB74E4E8u);  // 005C6A18 push 0xB74E4E8
    c.ecx = c.esi;  // 005C6A1D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005C6A24);  // 005C6A1F call 0x0011DB70
    if (c.eax == 0) {  // 005C6A26 jnz 0x005C6A3A
        c.eax = R32(0x922EC0u);  // 005C6A28 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005C6A2D push eax
        Push(c, 0xB74E4E8u);  // 005C6A2E push 0xB74E4E8
        c.ecx = c.esi;  // 005C6A33 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005C6A3A);  // 005C6A35 call 0x0011EA10
    }
    Push(c, 0x2u);  // 005C6A3A push 0x02
    W32(c.eax, 0x0u);  // 005C6A3C mov dword ptr [eax], 0x00
    CallAt(c, 0x0011E540, 0x005C6A47);  // 005C6A42 call 0x0011E540
    c.esi = R32(c.esp + 0x24u);  // 005C6A47 mov esi, [esp+0x24]
    c.eax = R32(0x922EC0u);  // 005C6A4B mov eax, [0x00922EC0]
    c.esp = c.esp + 0x4u;  // 005C6A50 add esp, 0x04
    if (c.esi == c.eax) goto loc_005C6AA6;  // 005C6A55 jz 0x005C6AA6
    c.eax = 0u;  // 005C6A57 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > 0) ? 1u : 0u);  // 005C6A5B setnle al
    if (c.eax == 0) goto loc_005C6ADF;  // 005C6A60 jz 0x005C6ADF
    c.edi = R32(c.esp + 0x24u);  // 005C6A62 mov edi, [esp+0x24]
    c.ebx = R32(c.esp + 0x18u);  // 005C6A66 mov ebx, [esp+0x18]
    c.ebx = c.ebx;  // 005C6A6A lea ebx, [ebx]
loc_005C6A70:
    LoadSS(c, 0, R32(0x83ECE8u));  // 005C6A70 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.edi);  // 005C6A78 push edi
    Push(c, c.ecx);  // 005C6A79 push ecx
    c.eax = c.esp;  // 005C6A7A mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 005C6A7C movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 005C6A80 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ecx);  // 005C6A88 push ecx
    c.eax = c.esp;  // 005C6A89 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 005C6A8B movss [eax], xmm0
    Push(c, c.ecx);  // 005C6A8F push ecx
    c.eax = c.esp;  // 005C6A90 mov eax, esp
    W32(c.eax, c.ebx);  // 005C6A92 mov [eax], ebx
    Push(c, c.ecx);  // 005C6A94 push ecx
    c.eax = c.esp;  // 005C6A95 mov eax, esp
    W32(c.eax, c.ebp);  // 005C6A97 mov [eax], ebp
    CallAt(c, 0x005C1EC0, 0x005C6A9E);  // 005C6A99 call 0x005C1EC0
    c.esp = c.esp + 0x14u;  // 005C6A9E add esp, 0x14
    c.esi = c.esi - 1u;  // 005C6AA1 dec esi
    if (c.esi != 0) goto loc_005C6A70;  // 005C6AA2 jnz 0x005C6A70
    goto loc_005C6ADF;  // 005C6AA4 jmp 0x005C6ADF
loc_005C6AA6:
    LoadSS(c, 0, R32(0x922EACu));  // 005C6AA6 movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(c.esp + 0x24u);  // 005C6AAE mov eax, [esp+0x24]
    Push(c, c.eax);  // 005C6AB2 push eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005C6AB3 movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 005C6AB9 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 005C6ABD push ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005C6ABE movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 005C6AC4 mov edx, [esp+0x28]
    Push(c, c.edx);  // 005C6AC8 push edx
    Push(c, c.ecx);  // 005C6AC9 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 005C6ACA mov ecx, [esp+0x28]
    c.eax = c.esp;  // 005C6ACE mov eax, esp
    W32(c.eax, c.ecx);  // 005C6AD0 mov [eax], ecx
    Push(c, c.ecx);  // 005C6AD2 push ecx
    c.eax = c.esp;  // 005C6AD3 mov eax, esp
    W32(c.eax, c.ebp);  // 005C6AD5 mov [eax], ebp
    CallAt(c, 0x005C1EC0, 0x005C6ADC);  // 005C6AD7 call 0x005C1EC0
    c.esp = c.esp + 0x14u;  // 005C6ADC add esp, 0x14
loc_005C6ADF:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Cu)));  // 005C6ADF mov al, byte ptr [esp+0x1C]
    if ((c.eax & 0xFF) == 0) {  // 005C6AE5 jnz 0x005C6B37
        Push(c, c.ebp);  // 005C6AE7 push ebp
        CallAt(c, 0x0011DB20, 0x005C6AED);  // 005C6AE8 call 0x0011DB20
        c.esi = c.eax;  // 005C6AED mov esi, eax
        c.esp = c.esp + 0x4u;  // 005C6AEF add esp, 0x04
        if (c.esi == 0) {  // 005C6AF4 jnz 0x005C6AFB
            c.esi = 0x922E94u;  // 005C6AF6 mov esi, 0x922E94
        }
        Push(c, 0xB74E4E8u);  // 005C6AFB push 0xB74E4E8
        c.ecx = c.esi;  // 005C6B00 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x005C6B07);  // 005C6B02 call 0x0011DB70
        if (c.eax == 0) {  // 005C6B09 jnz 0x005C6B1D
            c.eax = R32(0x922EC0u);  // 005C6B0B mov eax, [0x00922EC0]
            Push(c, c.eax);  // 005C6B10 push eax
            Push(c, 0xB74E4E8u);  // 005C6B11 push 0xB74E4E8
            c.ecx = c.esi;  // 005C6B16 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x005C6B1D);  // 005C6B18 call 0x0011EA10
        }
        Push(c, 0x219A5AEEu);  // 005C6B1D push 0x219A5AEE
        Push(c, c.ebp);  // 005C6B22 push ebp
        W32(c.eax, 0x1u);  // 005C6B23 mov dword ptr [eax], 0x01
        CallAt(c, R32(0x9221A4u), 0x005C6B2F);  // 005C6B29 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 005C6B2F add esp, 0x08
        c.edi = Pop(c);  // 005C6B32 pop edi
        c.esi = Pop(c);  // 005C6B33 pop esi
        c.ebp = Pop(c);  // 005C6B34 pop ebp
        c.ebx = Pop(c);  // 005C6B35 pop ebx
        return Ret(c);  // 005C6B36 ret
    }
    Push(c, 0x318562C7u);  // 005C6B37 push 0x318562C7
    Push(c, c.ebp);  // 005C6B3C push ebp
    CallAt(c, R32(0x9221A4u), 0x005C6B43);  // 005C6B3D call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005C6B43 add esp, 0x08
    Push(c, 0x219A5AEEu);  // 005C6B46 push 0x219A5AEE
    Push(c, c.ebp);  // 005C6B4B push ebp
    CallAt(c, R32(0x9221A4u), 0x005C6B52);  // 005C6B4C call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005C6B52 add esp, 0x08
    c.edi = Pop(c);  // 005C6B55 pop edi
    c.esi = Pop(c);  // 005C6B56 pop esi
    c.ebp = Pop(c);  // 005C6B57 pop ebp
    c.ebx = Pop(c);  // 005C6B58 pop ebx
    return Ret(c);  // 005C6B59 ret
}

// BroLvl_gela_SuppressLines_WaitTillLoop_5CC190 (005CC190): the texts SQD_HAW_SUP_09_SquadCover, SQD_HAW_SUP_06_LetEmHaveI, SQD_HAW_SUP_10_StackEmLik; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_Wait, DynArray_Resize; the script interface's 0x92220C, 0x922230, 0x9223A0; a loop; an SEH frame
void BroLvl_gela_SuppressLines_WaitTillLoop_5CC190(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005CC190 push 0xFFFFFFFF
    Push(c, 0x34FE9Bu);  // 005CC192 push 0x34FE9B
    c.eax = R32(c.fs_base);  // 005CC197 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005CC19D push eax
    W32(c.fs_base, c.esp);  // 005CC19E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005CC1A5 sub esp, 0x08
    Push(c, c.esi);  // 005CC1A8 push esi
    Push(c, c.edi);  // 005CC1A9 push edi
    Push(c, 0x80A908u);  // 005CC1AA push 0x80A908
    c.ecx = c.esp + 0xCu;  // 005CC1AF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005CC1B8);  // 005CC1B3 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005CC1B8 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005CC1BD mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005CC1C3 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005CC1C5 push 0x9BCFE79F
    c.ecx = c.esp + 0x10u;  // 005CC1CA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005CC1CE push ecx
    Push(c, c.eax);  // 005CC1CF push eax
    W32(c.esp + 0x28u, 0x0u);  // 005CC1D0 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x92220Cu), 0x005CC1DE);  // 005CC1D8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CC1DE add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005CC1E1 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005CC1E5 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005CC1F2);  // 005CC1ED call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CC1F2 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005CC1F8 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CC1FD push eax
    Push(c, c.ecx);  // 005CC1FE push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005CC1FF mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005CC205 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005CC207 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 005CC20B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CC212);  // 005CC20D call 0x0011E570
    Push(c, 0x3FC00000u);  // 005CC212 push 0x3FC00000
    CallAt(c, R32(0x922230u), 0x005CC21D);  // 005CC217 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005CC21D fadd [0x0083EBA8]
    c.esp = c.esp + 0x8u;  // 005CC223 add esp, 0x08
    FstpF(c, c.esp);  // 005CC226 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005CC22E);  // 005CC229 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005CC22E mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005CC233 mov ecx, [eax+0x8B4]
    c.edx = 0u;  // 005CC239 xor edx, edx
    c.esp = c.esp + 0x4u;  // 005CC23B add esp, 0x04
    c.esi = 0u;  // 005CC23E xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 005CC242 setnle dl
    c.ecx = c.edx;  // 005CC245 mov ecx, edx
    if (c.ecx == 0) goto loc_005CC2A1;  // 005CC249 jz 0x005CC2A1
    goto loc_005CC250;  // 005CC24B jmp 0x005CC250
loc_005CC250:
    c.edi = c.eax + 0x8ACu;  // 005CC250 lea edi, [eax+0x8AC]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005CC259 jnb 0x005CC262
        c.eax = R32(c.edi);  // 005CC25B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005CC25D lea eax, [eax+esi*4]
        goto loc_005CC276;  // 005CC260 jmp 0x005CC276
    }
    c.eax = c.esi + 0x1u;  // 005CC262 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005CC265 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005CC268 push ecx
    Push(c, c.eax);  // 005CC269 push eax
    c.ecx = c.edi;  // 005CC26A mov ecx, edi
    CallAt(c, 0x00015A90, 0x005CC271);  // 005CC26C call 0x00015A90
    c.edx = R32(c.edi);  // 005CC271 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005CC273 lea eax, [edx+esi*4]
loc_005CC276:
    c.eax = R32(c.eax);  // 005CC276 mov eax, [eax]
    Push(c, 0x0u);  // 005CC278 push 0x00
    Push(c, 0x1u);  // 005CC27A push 0x01
    Push(c, 0x0u);  // 005CC27C push 0x00
    Push(c, c.eax);  // 005CC27E push eax
    CallAt(c, R32(0x9223A0u), 0x005CC285);  // 005CC27F call [0x009223A0]
    c.eax = R32(0x921EBCu);  // 005CC285 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005CC28A mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x10u;  // 005CC290 add esp, 0x10
    c.edx = 0u;  // 005CC293 xor edx, edx
    c.esi = c.esi + 1u;  // 005CC295 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005CC298 setl dl
    c.ecx = c.edx;  // 005CC29B mov ecx, edx
    if (c.ecx != 0) goto loc_005CC250;  // 005CC29F jnz 0x005CC250
loc_005CC2A1:
    Push(c, 0x80A8ECu);  // 005CC2A1 push 0x80A8EC
    c.ecx = c.esp + 0xCu;  // 005CC2A6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005CC2AF);  // 005CC2AA call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005CC2AF mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005CC2B4 mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005CC2BA push 0x00
    Push(c, 0x9BCFE79Fu);  // 005CC2BC push 0x9BCFE79F
    c.ecx = c.esp + 0x10u;  // 005CC2C1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005CC2C5 push ecx
    Push(c, c.eax);  // 005CC2C6 push eax
    W32(c.esp + 0x28u, 0x1u);  // 005CC2C7 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x92220Cu), 0x005CC2D5);  // 005CC2CF call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CC2D5 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005CC2D8 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005CC2DC mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005CC2E9);  // 005CC2E4 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CC2E9 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005CC2EF mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CC2F4 push eax
    Push(c, c.ecx);  // 005CC2F5 push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005CC2F6 mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005CC2FC mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005CC2FE mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 005CC302 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CC309);  // 005CC304 call 0x0011E570
    Push(c, 0x3FC00000u);  // 005CC309 push 0x3FC00000
    CallAt(c, R32(0x922230u), 0x005CC314);  // 005CC30E call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005CC314 fadd [0x0083EBA8]
    c.esp = c.esp + 0x8u;  // 005CC31A add esp, 0x08
    FstpF(c, c.esp);  // 005CC31D fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005CC325);  // 005CC320 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005CC325 add esp, 0x04
    Push(c, 0x80A8D0u);  // 005CC328 push 0x80A8D0
    c.ecx = c.esp + 0x10u;  // 005CC32D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005CC336);  // 005CC331 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CC336 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005CC33C mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005CC342 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005CC344 push 0x9BCFE79F
    c.ecx = c.esp + 0x14u;  // 005CC349 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005CC34D push ecx
    Push(c, c.eax);  // 005CC34E push eax
    W32(c.esp + 0x28u, 0x2u);  // 005CC34F mov dword ptr [esp+0x28], 0x02
    CallAt(c, R32(0x92220Cu), 0x005CC35D);  // 005CC357 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CC35D add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005CC360 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005CC364 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005CC371);  // 005CC36C call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 005CC371 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 005CC375 pop edi
    W32(c.fs_base, c.ecx);  // 005CC376 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005CC37D pop esi
    c.esp = c.esp + 0x14u;  // 005CC37E add esp, 0x14
    return Ret(c);  // 005CC381 ret
}

// BroLvl_gela_RunOnLoop_5CCFA0 (005CCFA0): the texts ent_event03_mortar_pit_shooter; calls Scr_WaitTillArgsNoFlag, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Free; the script interface's 0x922D14, 0x9221A4; a loop; an SEH frame
void BroLvl_gela_RunOnLoop_5CCFA0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005CCFA0 push 0xFFFFFFFF
    Push(c, 0x34FF6Du);  // 005CCFA2 push 0x34FF6D
    c.eax = R32(c.fs_base);  // 005CCFA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005CCFAD push eax
    W32(c.fs_base, c.esp);  // 005CCFAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005CCFB5 sub esp, 0x10
    Push(c, c.ebx);  // 005CCFB8 push ebx
    Push(c, c.esi);  // 005CCFB9 push esi
    c.esi = R32(c.esp + 0x28u);  // 005CCFBA mov esi, [esp+0x28]
    Push(c, 0x1u);  // 005CCFBE push 0x01
    Push(c, c.esi);  // 005CCFC0 push esi
    CallAt(c, R32(0x922D14u), 0x005CCFC7);  // 005CCFC1 call [0x00922D14]
    c.esp = c.esp + 0x4u;  // 005CCFC7 add esp, 0x04
    c.eax = c.esp;  // 005CCFCA mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005CCFCC mov [esp+0x0C], esp
    Push(c, c.ecx);  // 005CCFD0 push ecx
    c.ebx = 0u;  // 005CCFD1 xor ebx, ebx
    W32(c.eax, c.ebx);  // 005CCFD3 mov [eax], ebx
    c.eax = c.esp;  // 005CCFD5 mov eax, esp
    W32(c.eax, c.ebx);  // 005CCFD7 mov [eax], ebx
    W32(c.esp + 0x10u, c.esp);  // 005CCFD9 mov [esp+0x10], esp
    c.eax = 0xDE7C9214u;  // 005CCFDD mov eax, 0xDE7C9214
    Push(c, c.eax);  // 005CCFE2 push eax
    c.ecx = 0xCE270885u;  // 005CCFE3 mov ecx, 0xCE270885
    Push(c, c.ecx);  // 005CCFE8 push ecx
    Push(c, c.ecx);  // 005CCFE9 push ecx
    c.eax = c.esp;  // 005CCFEA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CCFEC mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 005CCFF0 mov [eax], esi
    CallAt(c, 0x0011E6D0, 0x005CCFF7);  // 005CCFF2 call 0x0011E6D0
    Push(c, 0xDE7C9214u);  // 005CCFF7 push 0xDE7C9214
    Push(c, c.esi);  // 005CCFFC push esi
    CallAt(c, R32(0x9221A4u), 0x005CD003);  // 005CCFFD call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005CD003 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x1Cu;  // 005CD008 add esp, 0x1C
    if (c.eax != c.ebx) {  // 005CD00D jz 0x005CD014
        c.eax = c.eax + 0x4u;  // 005CD00F add eax, 0x04
        goto loc_005CD016;  // 005CD012 jmp 0x005CD016
    }
    c.eax = 0u;  // 005CD014 xor eax, eax
loc_005CD016:
    c.eax = R32(c.eax);  // 005CD016 mov eax, [eax]
    Push(c, 0xDE7C9214u);  // 005CD018 push 0xDE7C9214
    Push(c, c.eax);  // 005CD01D push eax
    CallAt(c, R32(0x9221A4u), 0x005CD024);  // 005CD01E call [0x009221A4]
    Push(c, c.ebx);  // 005CD024 push ebx
    Push(c, c.esi);  // 005CD025 push esi
    CallAt(c, R32(0x922D14u), 0x005CD02C);  // 005CD026 call [0x00922D14]
    c.esp = c.esp + 0x10u;  // 005CD02C add esp, 0x10
    W32(c.esp + 0xCu, c.ebx);  // 005CD02F mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 005CD033 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 005CD037 mov [esp+0x14], ebx
    Push(c, 0x80A310u);  // 005CD03B push 0x80A310
    c.ecx = c.esp + 0x2Cu;  // 005CD040 lea ecx, [esp+0x2C]
    W32(c.esp + 0x24u, c.ebx);  // 005CD044 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x005CD04D);  // 005CD048 call 0x0011EB50
    Push(c, c.ebx);  // 005CD04D push ebx
    c.ecx = c.esp + 0x10u;  // 005CD04E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005CD052 push ecx
    c.eax = 0x93C97595u;  // 005CD053 mov eax, 0x93C97595
    Push(c, c.eax);  // 005CD058 push eax
    c.edx = c.esp + 0x34u;  // 005CD059 lea edx, [esp+0x34]
    Push(c, c.edx);  // 005CD05D push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 005CD05E mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x005CD068);  // 005CD063 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005CD068 add esp, 0x10
    c.ecx = c.esp + 0x28u;  // 005CD06B lea ecx, [esp+0x28]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 005CD06F mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x005CD078);  // 005CD073 call 0x0011D640
    c.eax = R32(c.esp + 0x14u);  // 005CD078 mov eax, [esp+0x14]
    c.ecx = 0u;  // 005CD07C xor ecx, ecx
    c.esi = 0u;  // 005CD07E xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 005CD082 setnle cl
    if (c.ecx == c.ebx) goto loc_005CD0D6;  // 005CD087 jz 0x005CD0D6
    c.esp = c.esp;  // 005CD089 lea esp, [esp]
loc_005CD090:
    if (c.esi < c.eax) {  // 005CD092 jnb 0x005CD09D
        c.eax = R32(c.esp + 0xCu);  // 005CD094 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 005CD098 lea eax, [eax+esi*4]
        goto loc_005CD0B5;  // 005CD09B jmp 0x005CD0B5
    }
    c.eax = c.esi + 0x1u;  // 005CD09D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005CD0A0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005CD0A3 push ecx
    Push(c, c.eax);  // 005CD0A4 push eax
    c.ecx = c.esp + 0x14u;  // 005CD0A5 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x005CD0AE);  // 005CD0A9 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 005CD0AE mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 005CD0B2 lea eax, [edx+esi*4]
loc_005CD0B5:
    c.eax = R32(c.eax);  // 005CD0B5 mov eax, [eax]
    Push(c, 0xDE7C9214u);  // 005CD0B7 push 0xDE7C9214
    Push(c, c.eax);  // 005CD0BC push eax
    CallAt(c, R32(0x9221A4u), 0x005CD0C3);  // 005CD0BD call [0x009221A4]
    c.eax = R32(c.esp + 0x1Cu);  // 005CD0C3 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 005CD0C7 add esp, 0x08
    c.esi = c.esi + 1u;  // 005CD0CA inc esi
    c.ecx = 0u;  // 005CD0CB xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005CD0CF setl cl
    if (c.ecx != c.ebx) goto loc_005CD090;  // 005CD0D4 jnz 0x005CD090
loc_005CD0D6:
    c.eax = R32(c.esp + 0xCu);  // 005CD0D6 mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 005CD0DC mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != ub) {  // 005CD0E4 jz 0x005CD0EF
        Push(c, c.eax);  // 005CD0E6 push eax
        CallAt(c, 0x002F5E10, 0x005CD0EC);  // 005CD0E7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CD0EC add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 005CD0EF mov ecx, [esp+0x18]
    c.esi = Pop(c);  // 005CD0F3 pop esi
    W32(c.fs_base, c.ecx);  // 005CD0F4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CD0FB pop ebx
    c.esp = c.esp + 0x1Cu;  // 005CD0FC add esp, 0x1C
    return Ret(c);  // 005CD0FF ret
}

// BroLvl_gela_RunOnLoop_5CEE90 (005CEE90): a piece of FUN_005ced20 (+0x170); the texts trig_evnt05_rush_underbridge, SQD_BLO_ENE_01_EnemyAhead, trig_evnt05_kcheck500, BAN_KEL_HAW_Watchout, 510; calls ScriptString_FromText, BroLvl_gela_WaitNotify_5BD690, ScriptString_Release, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0, DynArray_Resize, BroLvl_gela_SetFriendlyChain; the script interface's 0x922928, 0x92216C, 0x92220C, 0x9223A0; a loop; an SEH frame
void BroLvl_gela_RunOnLoop_5CEE90(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005CEE90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005CEE96 push 0xFFFFFFFF
    Push(c, 0x350155u);  // 005CEE98 push 0x350155
    Push(c, c.eax);  // 005CEE9D push eax
    c.eax = R32(0x921EBCu);  // 005CEE9E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005CEEA3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005CEEAA sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 005CEEAF push esi
    Push(c, c.edi);  // 005CEEB0 push edi
    if (ua != 0) {  // 005CEEB1 jz 0x005CEEB8
        c.eax = c.eax + 0x4u;  // 005CEEB3 add eax, 0x04
        goto loc_005CEEBA;  // 005CEEB6 jmp 0x005CEEBA
    }
    c.eax = 0u;  // 005CEEB8 xor eax, eax
loc_005CEEBA:
    c.esi = R32(c.eax);  // 005CEEBA mov esi, [eax]
    Push(c, 0xCu);  // 005CEEBC push 0x0C
    CallAt(c, R32(0x922928u), 0x005CEEC4);  // 005CEEBE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005CEEC4 add esp, 0x04
    if (c.eax != 0) {  // 005CEEC9 jz 0x005CEEDD
        W32(c.eax, 0x7F5BA0u);  // 005CEECB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BFFB0u);  // 005CEED1 mov dword ptr [eax+0x04], 0x5BFFB0
        W32(c.eax + 0x8u, c.esi);  // 005CEED8 mov [eax+0x08], esi
        goto loc_005CEEDF;  // 005CEEDB jmp 0x005CEEDF
    }
    c.eax = 0u;  // 005CEEDD xor eax, eax
loc_005CEEDF:
    Push(c, 0x0u);  // 005CEEDF push 0x00
    Push(c, c.eax);  // 005CEEE1 push eax
    Push(c, c.esi);  // 005CEEE2 push esi
    Push(c, 0x0u);  // 005CEEE3 push 0x00
    Push(c, 0x0u);  // 005CEEE5 push 0x00
    Push(c, 0x0u);  // 005CEEE7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005CEEEF);  // 005CEEE9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005CEEEF add esp, 0x18
    c.eax = 0x93C97595u;  // 005CEEF2 mov eax, 0x93C97595
    Push(c, c.eax);  // 005CEEF7 push eax
    Push(c, c.ecx);  // 005CEEF8 push ecx
    c.ecx = c.esp;  // 005CEEF9 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005CEEFB mov [esp+0x10], esp
    Push(c, 0x80AE7Cu);  // 005CEEFF push 0x80AE7C
    CallAt(c, 0x0011EB50, 0x005CEF09);  // 005CEF04 call 0x0011EB50
    CallAt(c, 0x005BD690, 0x005CEF0E);  // 005CEF09 call 0x005BD690
    c.esp = c.esp + 0x8u;  // 005CEF0E add esp, 0x08
    Push(c, 0x80AE60u);  // 005CEF11 push 0x80AE60
    c.ecx = c.esp + 0xCu;  // 005CEF16 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005CEF1F);  // 005CEF1A call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005CEF1F mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x848u);  // 005CEF24 mov eax, [eax+0x848]
    Push(c, 0x0u);  // 005CEF2A push 0x00
    Push(c, 0x9BCFE79Fu);  // 005CEF2C push 0x9BCFE79F
    c.ecx = c.esp + 0x10u;  // 005CEF31 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005CEF35 push ecx
    Push(c, c.eax);  // 005CEF36 push eax
    W32(c.esp + 0x28u, 0x0u);  // 005CEF37 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x92220Cu), 0x005CEF45);  // 005CEF3F call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005CEF45 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005CEF48 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005CEF4B lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 005CEF4F mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x005CEF58);  // 005CEF53 call 0x0011D640
    Push(c, c.ecx);  // 005CEF58 push ecx
    c.ecx = c.esp;  // 005CEF59 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005CEF5B mov [esp+0x0C], esp
    Push(c, 0x80AE48u);  // 005CEF5F push 0x80AE48
    CallAt(c, 0x0011EB50, 0x005CEF69);  // 005CEF64 call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005CEF6E);  // 005CEF69 call 0x005C30F0
    c.esp = c.esp + 0x4u;  // 005CEF6E add esp, 0x04
    Push(c, 0x80AE30u);  // 005CEF71 push 0x80AE30
    c.ecx = c.esp + 0x10u;  // 005CEF76 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005CEF7F);  // 005CEF7A call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CEF7F mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005CEF85 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005CEF8B push 0x00
    Push(c, 0x9BCFE79Fu);  // 005CEF8D push 0x9BCFE79F
    c.ecx = c.esp + 0x14u;  // 005CEF92 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005CEF96 push ecx
    Push(c, c.eax);  // 005CEF97 push eax
    W32(c.esp + 0x28u, 0x1u);  // 005CEF98 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x92220Cu), 0x005CEFA6);  // 005CEFA0 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CEFA6 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005CEFA9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.esi);  // 005CEFAD mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x005CEFB6);  // 005CEFB1 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005CEFB6 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005CEFBB mov ecx, [eax+0x8B4]
    c.esi = 0u;  // 005CEFC1 xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_005CF011;  // 005CEFC5 jle 0x005CF011
    goto loc_005CEFD0;  // 005CEFC7 jmp 0x005CEFD0
loc_005CEFD0:
    c.edi = c.eax + 0x8ACu;  // 005CEFD0 lea edi, [eax+0x8AC]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 005CEFD9 jb 0x005CEFEA
        c.eax = c.esi + 0x1u;  // 005CEFDB lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 005CEFDE lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 005CEFE1 push ecx
        Push(c, c.eax);  // 005CEFE2 push eax
        c.ecx = c.edi;  // 005CEFE3 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005CEFEA);  // 005CEFE5 call 0x00015A90
    }
    c.edx = R32(c.edi);  // 005CEFEA mov edx, [edi]
    Push(c, 0x0u);  // 005CEFEC push 0x00
    c.eax = c.edx + c.esi * 4;  // 005CEFEE lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 005CEFF1 mov eax, [eax]
    Push(c, 0x0u);  // 005CEFF3 push 0x00
    Push(c, 0x0u);  // 005CEFF5 push 0x00
    Push(c, c.eax);  // 005CEFF7 push eax
    CallAt(c, R32(0x9223A0u), 0x005CEFFE);  // 005CEFF8 call [0x009223A0]
    c.eax = R32(0x921EBCu);  // 005CEFFE mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005CF003 mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x10u;  // 005CF009 add esp, 0x10
    c.esi = c.esi + 1u;  // 005CF00C inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_005CEFD0;  // 005CF00F jl 0x005CEFD0
loc_005CF011:
    Push(c, c.ecx);  // 005CF011 push ecx
    c.ecx = c.esp;  // 005CF012 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005CF014 mov [esp+0x0C], esp
    Push(c, 0x80AE2Cu);  // 005CF018 push 0x80AE2C
    CallAt(c, 0x0011EB50, 0x005CF022);  // 005CF01D call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005CF027);  // 005CF022 call 0x005BD570
    c.ecx = R32(c.esp + 0x14u);  // 005CF027 mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 005CF02B add esp, 0x04
    c.edi = Pop(c);  // 005CF02E pop edi
    W32(c.fs_base, c.ecx);  // 005CF02F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005CF036 pop esi
    c.esp = c.esp + 0x14u;  // 005CF037 add esp, 0x14
    return Ret(c);  // 005CF03A ret
}

// BroLvl_gela_BroScr_AnimLoopAtNodeArrayCall_GELA_WaitLoop_5D0C80 (005D0C80): a piece of BroScr_AnimLoopAtNodeArrayCall_GELA (+0xC0); the texts stop flak, pos_event6_flak, cloud_distant_flash, flak_generic; calls Scr_EndOnString, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Wait; the script interface's 0x92222C, 0x9221DC, 0x922230; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_gela_BroScr_AnimLoopAtNodeArrayCall_GELA_WaitLoop_5D0C80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005D0C80 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005D0C86 push 0xFFFFFFFF
    Push(c, 0x350449u);  // 005D0C88 push 0x350449
    Push(c, c.eax);  // 005D0C8D push eax
    c.eax = R32(0x921EBCu);  // 005D0C8E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005D0C93 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005D0C9A sub esp, 0x14
    Push(c, c.ebx);  // 005D0C9D push ebx
    c.ebx = 0u;  // 005D0C9E xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 005D0CA2 push esi
    Push(c, c.edi);  // 005D0CA3 push edi
    if (ua != ub) {  // 005D0CA4 jz 0x005D0CAB
        c.ecx = c.eax + 0x4u;  // 005D0CA6 lea ecx, [eax+0x04]
        goto loc_005D0CAD;  // 005D0CA9 jmp 0x005D0CAD
    }
    c.ecx = 0u;  // 005D0CAB xor ecx, ecx
loc_005D0CAD:
    Push(c, 0x808F5Cu);  // 005D0CAD push 0x808F5C
    Push(c, c.ecx);  // 005D0CB2 push ecx
    c.ecx = R32(c.ecx);  // 005D0CB3 mov ecx, [ecx]
    c.eax = c.esp;  // 005D0CB5 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D0CB7 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005D0CBB mov [eax], ecx
    CallAt(c, 0x0011D930, 0x005D0CC2);  // 005D0CBD call 0x0011D930
    c.esp = c.esp + 0x8u;  // 005D0CC2 add esp, 0x08
    W32(c.esp + 0x14u, c.ebx);  // 005D0CC5 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 005D0CC9 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005D0CCD mov [esp+0x1C], ebx
    Push(c, 0x80B1F8u);  // 005D0CD1 push 0x80B1F8
    c.ecx = c.esp + 0x10u;  // 005D0CD6 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebx);  // 005D0CDA mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x005D0CE3);  // 005D0CDE call 0x0011EB50
    Push(c, c.ebx);  // 005D0CE3 push ebx
    c.edx = c.esp + 0x18u;  // 005D0CE4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005D0CE8 push edx
    c.eax = 0x2D36ED4Eu;  // 005D0CE9 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D0CEE push eax
    c.eax = c.esp + 0x18u;  // 005D0CEF lea eax, [esp+0x18]
    Push(c, c.eax);  // 005D0CF3 push eax
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 005D0CF4 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011F5D0, 0x005D0CFE);  // 005D0CF9 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D0CFE add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005D0D01 lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 005D0D05 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x005D0D0E);  // 005D0D09 call 0x0011D640
    c.edi = R32(c.esp + 0x1Cu);  // 005D0D0E mov edi, [esp+0x1C]
loc_005D0D12:
    Push(c, c.edi);  // 005D0D12 push edi
    CallAt(c, R32(0x92222Cu), 0x005D0D19);  // 005D0D13 call [0x0092222C]
    Push(c, 0x3u);  // 005D0D19 push 0x03
    c.esi = c.eax;  // 005D0D1B mov esi, eax
    CallAt(c, R32(0x92222Cu), 0x005D0D23);  // 005D0D1D call [0x0092222C]
    c.ecx = 0u;  // 005D0D23 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 005D0D25 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x2u)) ? 1u : 0u);  // 005D0D2B setl cl
    c.eax = c.ecx;  // 005D0D2E mov eax, ecx
    if (c.eax != c.ebx) {  // 005D0D32 jz 0x005D0D7C
        Push(c, 0x7F7E48u);  // 005D0D34 push 0x7F7E48
        c.ecx = c.esp + 0x10u;  // 005D0D39 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x005D0D42);  // 005D0D3D call 0x0011EB50
        ua = c.esi; ub = R32(c.esp + 0x1Cu);
        W8(c.esp + 0x28u, uint8_t(0x2u));  // 005D0D46 mov byte ptr [esp+0x28], 0x02
        if (ua >= ub) {  // 005D0D4B jb 0x005D0D5E
            c.eax = c.esi + 0x4u;  // 005D0D4D lea eax, [esi+0x04]
            Push(c, c.eax);  // 005D0D50 push eax
            c.ecx = c.esi + 0x1u;  // 005D0D51 lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 005D0D54 push ecx
            c.ecx = c.esp + 0x1Cu;  // 005D0D55 lea ecx, [esp+0x1C]
            CallAt(c, 0x00015A90, 0x005D0D5E);  // 005D0D59 call 0x00015A90
        }
        c.edx = R32(c.esp + 0x14u);  // 005D0D5E mov edx, [esp+0x14]
        Push(c, c.ebx);  // 005D0D62 push ebx
        Push(c, c.ebx);  // 005D0D63 push ebx
        c.eax = c.edx + c.esi * 4;  // 005D0D64 lea eax, [edx+esi*4]
        c.eax = R32(c.eax);  // 005D0D67 mov eax, [eax]
        Push(c, c.ebx);  // 005D0D69 push ebx
        c.ecx = c.esp + 0x18u;  // 005D0D6A lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 005D0D6E push ecx
        Push(c, c.eax);  // 005D0D6F push eax
        CallAt(c, R32(0x9221DCu), 0x005D0D76);  // 005D0D70 call [0x009221DC]
        c.ecx = c.esp + 0x20u;  // 005D0D76 lea ecx, [esp+0x20]
        goto loc_005D0DC2;  // 005D0D7A jmp 0x005D0DC2
    }
    Push(c, 0x80A530u);  // 005D0D7C push 0x80A530
    c.ecx = c.esp + 0x14u;  // 005D0D81 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D0D8A);  // 005D0D85 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x1Cu);
    W8(c.esp + 0x28u, uint8_t(0x3u));  // 005D0D8E mov byte ptr [esp+0x28], 0x03
    if (ua >= ub) {  // 005D0D93 jb 0x005D0DA6
        c.eax = c.esi + 0x4u;  // 005D0D95 lea eax, [esi+0x04]
        Push(c, c.eax);  // 005D0D98 push eax
        c.ecx = c.esi + 0x1u;  // 005D0D99 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005D0D9C push ecx
        c.ecx = c.esp + 0x1Cu;  // 005D0D9D lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005D0DA6);  // 005D0DA1 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x14u);  // 005D0DA6 mov edx, [esp+0x14]
    Push(c, c.ebx);  // 005D0DAA push ebx
    Push(c, c.ebx);  // 005D0DAB push ebx
    c.eax = c.edx + c.esi * 4;  // 005D0DAC lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 005D0DAF mov eax, [eax]
    Push(c, c.ebx);  // 005D0DB1 push ebx
    c.ecx = c.esp + 0x1Cu;  // 005D0DB2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005D0DB6 push ecx
    Push(c, c.eax);  // 005D0DB7 push eax
    CallAt(c, R32(0x9221DCu), 0x005D0DBE);  // 005D0DB8 call [0x009221DC]
    c.ecx = c.esp + 0x24u;  // 005D0DBE lea ecx, [esp+0x24]
loc_005D0DC2:
    c.esp = c.esp + 0x14u;  // 005D0DC2 add esp, 0x14
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 005D0DC5 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x005D0DCE);  // 005D0DC9 call 0x0011D640
    Push(c, 0x3FC00000u);  // 005D0DCE push 0x3FC00000
    CallAt(c, R32(0x922230u), 0x005D0DD9);  // 005D0DD3 call [0x00922230]
    FstpF(c, c.esp);  // 005D0DD9 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005D0DE1);  // 005D0DDC call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005D0DE1 add esp, 0x04
    goto loc_005D0D12;  // 005D0DE4 jmp 0x005D0D12
}

// BroLvl_gela_RunOnLoop_5D17E0 (005D17E0): the texts trig_evnt08_before_tunnel_kill_behind_enemies, axis; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, ScriptString_Release, DynArray_Resize, Scr_Free; the script interface's 0x9223D0, 0x922B20, 0x922558; a loop; an SEH frame
void BroLvl_gela_RunOnLoop_5D17E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D17E0 push 0xFFFFFFFF
    Push(c, 0x35054Fu);  // 005D17E2 push 0x35054F
    c.eax = R32(c.fs_base);  // 005D17E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D17ED push eax
    W32(c.fs_base, c.esp);  // 005D17EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 005D17F5 sub esp, 0x28
    Push(c, c.ebx);  // 005D17F8 push ebx
    Push(c, c.ebp);  // 005D17F9 push ebp
    Push(c, c.esi);  // 005D17FA push esi
    Push(c, c.edi);  // 005D17FB push edi
    Push(c, c.ecx);  // 005D17FC push ecx
    c.ecx = c.esp;  // 005D17FD mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005D17FF mov [esp+0x14], esp
    Push(c, 0x80B2D4u);  // 005D1803 push 0x80B2D4
    CallAt(c, 0x0011EB50, 0x005D180D);  // 005D1808 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005D1812);  // 005D180D call 0x005BD600
    c.ebx = 0u;  // 005D1812 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 005D1814 add esp, 0x04
    W32(c.esp + 0x14u, c.ebx);  // 005D1817 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 005D181B mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005D181F mov [esp+0x1C], ebx
    Push(c, 0x83208Cu);  // 005D1823 push 0x83208C
    c.ecx = c.esp + 0x14u;  // 005D1828 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebx);  // 005D182C mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x005D1835);  // 005D1830 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 005D1835 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005D1839 push eax
    c.ecx = c.esp + 0x18u;  // 005D183A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005D183E push ecx
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 005D183F mov byte ptr [esp+0x48], 0x01
    CallAt(c, R32(0x9223D0u), 0x005D184A);  // 005D1844 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 005D184A add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005D184D lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 005D1851 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x005D185A);  // 005D1855 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 005D185A mov ecx, [esp+0x1C]
    c.eax = 0u;  // 005D185E xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005D1862 setnle al
    if (c.eax == c.ebx) goto loc_005D1913;  // 005D1867 jz 0x005D1913
    c.edi = 0u;  // 005D186D xor edi, edi
    c.esi = 0x1u;  // 005D186F mov esi, 0x01
loc_005D1874:
    c.ebp = c.esi - 0x1u;  // 005D1874 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 005D1879 jnb 0x005D1884
        c.edx = R32(c.esp + 0x14u);  // 005D187B mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 005D187F lea eax, [edi+edx*1]
        goto loc_005D1899;  // 005D1882 jmp 0x005D1899
    }
    c.eax = c.esi + 0x3u;  // 005D1884 lea eax, [esi+0x03]
    Push(c, c.eax);  // 005D1887 push eax
    Push(c, c.esi);  // 005D1888 push esi
    c.ecx = c.esp + 0x1Cu;  // 005D1889 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005D1892);  // 005D188D call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 005D1892 mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 005D1896 lea eax, [edi+ecx*1]
loc_005D1899:
    c.edx = R32(c.eax);  // 005D1899 mov edx, [eax]
    Push(c, c.edx);  // 005D189B push edx
    c.eax = c.esp + 0x30u;  // 005D189C lea eax, [esp+0x30]
    Push(c, c.eax);  // 005D18A0 push eax
    CallAt(c, R32(0x922B20u), 0x005D18A7);  // 005D18A1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005D18A7 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 005D18A9 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 005D18AD mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 005D18B0 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 005D18B4 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.eax);  // 005D18B7 mov [esp+0x30], eax
    c.eax = R32(c.esp + 0x24u);  // 005D18BB mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 005D18BF add esp, 0x08
    if (c.ebp < c.eax) {  // 005D18C4 jnb 0x005D18CF
        c.ecx = R32(c.esp + 0x14u);  // 005D18C6 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 005D18CA lea eax, [edi+ecx*1]
        goto loc_005D18E3;  // 005D18CD jmp 0x005D18E3
    }
    c.edx = c.esi + 0x3u;  // 005D18CF lea edx, [esi+0x03]
    Push(c, c.edx);  // 005D18D2 push edx
    Push(c, c.esi);  // 005D18D3 push esi
    c.ecx = c.esp + 0x1Cu;  // 005D18D4 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005D18DD);  // 005D18D8 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 005D18DD mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 005D18E1 add eax, edi
loc_005D18E3:
    c.eax = R32(c.eax);  // 005D18E3 mov eax, [eax]
    c.ecx = c.esp + 0x20u;  // 005D18E5 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005D18E9 push ecx
    Push(c, 0x461C4000u);  // 005D18EA push 0x461C4000
    Push(c, c.eax);  // 005D18EF push eax
    CallAt(c, R32(0x922558u), 0x005D18F6);  // 005D18F0 call [0x00922558]
    c.ecx = R32(c.esp + 0x28u);  // 005D18F6 mov ecx, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 005D18FA add esp, 0x0C
    c.esi = c.esi + 1u;  // 005D18FD inc esi
    c.eax = 0u;  // 005D18FE xor eax, eax
    c.edi = c.edi + 0x4u;  // 005D1900 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 005D1903 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 005D1908 setl al
    if (c.eax != c.ebx) goto loc_005D1874;  // 005D190D jnz 0x005D1874
loc_005D1913:
    c.eax = R32(c.esp + 0x14u);  // 005D1913 mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 005D1919 mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua != ub) {  // 005D1921 jz 0x005D192C
        Push(c, c.eax);  // 005D1923 push eax
        CallAt(c, 0x002F5E10, 0x005D1929);  // 005D1924 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D1929 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 005D192C mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 005D1930 pop edi
    c.esi = Pop(c);  // 005D1931 pop esi
    c.ebp = Pop(c);  // 005D1932 pop ebp
    W32(c.fs_base, c.ecx);  // 005D1933 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D193A pop ebx
    c.esp = c.esp + 0x34u;  // 005D193B add esp, 0x34
    return Ret(c);  // 005D193E ret
}

// BroLvl_gela_Event9cScene_WaitTill_5D3F70 (005D3F70): a piece of BroLvl_gela_Event9cScene (+0xF30); the texts animdone; calls Scr_WaitTill, ScrField_Slot_B6ABDC5E, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrWait_NotifyName; the script interface's 0x922570, 0x922210, 0x92261C, 0x922620, 0x92250C, 0x9224C0, 0x922688
void BroLvl_gela_Event9cScene_WaitTill_5D3F70(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921EBCu);  // 005D3F70 mov eax, [0x00921EBC]
    c.esp = c.esp - 0x24u;  // 005D3F75 sub esp, 0x24
    ua = c.eax;
    Push(c, c.esi);  // 005D3F7A push esi
    Push(c, c.edi);  // 005D3F7B push edi
    if (ua != 0) {  // 005D3F7C jz 0x005D3F83
        c.ecx = c.eax + 0x4u;  // 005D3F7E lea ecx, [eax+0x04]
        goto loc_005D3F85;  // 005D3F81 jmp 0x005D3F85
    }
    c.ecx = 0u;  // 005D3F83 xor ecx, ecx
loc_005D3F85:
    c.eax = 0x13667E49u;  // 005D3F85 mov eax, 0x13667E49
    Push(c, c.eax);  // 005D3F8A push eax
    Push(c, c.ecx);  // 005D3F8B push ecx
    c.ecx = R32(c.ecx);  // 005D3F8C mov ecx, [ecx]
    c.eax = c.esp;  // 005D3F8E mov eax, esp
    W32(c.eax, c.ecx);  // 005D3F90 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005D3F97);  // 005D3F92 call 0x0011E570
    c.edi = R32(c.esp + 0x3Cu);  // 005D3F97 mov edi, [esp+0x3C]
    Push(c, c.edi);  // 005D3F9B push edi
    CallAt(c, R32(0x922570u), 0x005D3FA2);  // 005D3F9C call [0x00922570]
    c.esi = R32(c.esp + 0x3Cu);  // 005D3FA2 mov esi, [esp+0x3C]
    Push(c, c.esi);  // 005D3FA6 push esi
    CallAt(c, R32(0x922210u), 0x005D3FAD);  // 005D3FA7 call [0x00922210]
    c.esp = c.esp + 0x10u;  // 005D3FAD add esp, 0x10
    if (c.eax != 0) {  // 005D3FB2 jz 0x005D40EB
        Push(c, c.ecx);  // 005D3FB8 push ecx
        c.eax = c.esp;  // 005D3FB9 mov eax, esp
        W32(c.eax, c.esi);  // 005D3FBB mov [eax], esi
        CallAt(c, 0x0012AD40, 0x005D3FC2);  // 005D3FBD call 0x0012AD40
        LoadSS(c, 0, R32(0x922EB8u));  // 005D3FC2 movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.eax);  // 005D3FCA push eax
        c.edx = c.esp + 0x10u;  // 005D3FCB lea edx, [esp+0x10]
        Push(c, c.edx);  // 005D3FCF push edx
        Push(c, c.edi);  // 005D3FD0 push edi
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005D3FD1 movss [esp+0x18], xmm0
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005D3FD7 movss [esp+0x1C], xmm0
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005D3FDD movss [esp+0x20], xmm0
        CallAt(c, R32(0x92261Cu), 0x005D3FE9);  // 005D3FE3 call [0x0092261C]
        c.eax = R32(c.esp + 0x18u);  // 005D3FE9 mov eax, [esp+0x18]
        c.ecx = R32(c.esp + 0x1Cu);  // 005D3FED mov ecx, [esp+0x1C]
        c.edx = R32(c.esp + 0x20u);  // 005D3FF1 mov edx, [esp+0x20]
        W32(c.esp + 0x30u, c.eax);  // 005D3FF5 mov [esp+0x30], eax
        c.esp = c.esp + 0xCu;  // 005D3FF9 add esp, 0x0C
        c.eax = c.esp;  // 005D3FFC mov eax, esp
        W32(c.esp + 0x28u, c.ecx);  // 005D3FFE mov [esp+0x28], ecx
        W32(c.esp + 0x2Cu, c.edx);  // 005D4002 mov [esp+0x2C], edx
        W32(c.eax, c.esi);  // 005D4006 mov [eax], esi
        CallAt(c, 0x0012AD40, 0x005D400D);  // 005D4008 call 0x0012AD40
        LoadSS(c, 0, R32(0x922EB8u));  // 005D400D movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.eax);  // 005D4015 push eax
        c.eax = c.esp + 0x10u;  // 005D4016 lea eax, [esp+0x10]
        Push(c, c.eax);  // 005D401A push eax
        Push(c, c.edi);  // 005D401B push edi
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005D401C movss [esp+0x18], xmm0
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005D4022 movss [esp+0x1C], xmm0
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005D4028 movss [esp+0x20], xmm0
        CallAt(c, R32(0x922620u), 0x005D4034);  // 005D402E call [0x00922620]
        c.ecx = R32(c.esp + 0x18u);  // 005D4034 mov ecx, [esp+0x18]
        c.edx = R32(c.esp + 0x1Cu);  // 005D4038 mov edx, [esp+0x1C]
        c.eax = R32(c.esp + 0x20u);  // 005D403C mov eax, [esp+0x20]
        Push(c, c.esi);  // 005D4040 push esi
        W32(c.esp + 0x28u, c.ecx);  // 005D4041 mov [esp+0x28], ecx
        W32(c.esp + 0x2Cu, c.edx);  // 005D4045 mov [esp+0x2C], edx
        W32(c.esp + 0x30u, c.eax);  // 005D4049 mov [esp+0x30], eax
        CallAt(c, R32(0x92250Cu), 0x005D4053);  // 005D404D call [0x0092250C]
        Push(c, c.esi);  // 005D4053 push esi
        CallAt(c, 0x0011DB20, 0x005D4059);  // 005D4054 call 0x0011DB20
        c.edi = c.eax;  // 005D4059 mov edi, eax
        c.esp = c.esp + 0x18u;  // 005D405B add esp, 0x18
        if (c.edi == 0) {  // 005D4060 jnz 0x005D4067
            c.edi = 0x922E94u;  // 005D4062 mov edi, 0x922E94
        }
        Push(c, 0x2CD7FBD6u);  // 005D4067 push 0x2CD7FBD6
        c.ecx = c.edi;  // 005D406C mov ecx, edi
        CallAt(c, 0x0011DB70, 0x005D4073);  // 005D406E call 0x0011DB70
        if (c.eax == 0) {  // 005D4075 jnz 0x005D4084
            Push(c, c.eax);  // 005D4077 push eax
            Push(c, 0x2CD7FBD6u);  // 005D4078 push 0x2CD7FBD6
            c.ecx = c.edi;  // 005D407D mov ecx, edi
            CallAt(c, 0x0011EA10, 0x005D4084);  // 005D407F call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 005D4084 mov eax, [eax]
        Push(c, c.eax);  // 005D4086 push eax
        c.ecx = c.esp + 0x18u;  // 005D4087 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 005D408B push ecx
        c.edx = c.esp + 0x28u;  // 005D408C lea edx, [esp+0x28]
        Push(c, c.edx);  // 005D4090 push edx
        Push(c, 0x54E3B2B6u);  // 005D4091 push 0x54E3B2B6
        Push(c, c.esi);  // 005D4096 push esi
        CallAt(c, R32(0x9224C0u), 0x005D409D);  // 005D4097 call [0x009224C0]
        c.esp = c.esp + 0x14u;  // 005D409D add esp, 0x14
        Push(c, 0x83AEA4u);  // 005D40A0 push 0x83AEA4
        Push(c, c.ecx);  // 005D40A5 push ecx
        c.eax = c.esp;  // 005D40A6 mov eax, esp
        W32(c.eax, c.esi);  // 005D40A8 mov [eax], esi
        CallAt(c, 0x0011E750, 0x005D40AF);  // 005D40AA call 0x0011E750
        Push(c, c.esi);  // 005D40AF push esi
        CallAt(c, 0x0011DB20, 0x005D40B5);  // 005D40B0 call 0x0011DB20
        c.edi = c.eax;  // 005D40B5 mov edi, eax
        c.esp = c.esp + 0xCu;  // 005D40B7 add esp, 0x0C
        if (c.edi == 0) {  // 005D40BC jnz 0x005D40C3
            c.edi = 0x922E94u;  // 005D40BE mov edi, 0x922E94
        }
        Push(c, 0x4F6B3C6u);  // 005D40C3 push 0x4F6B3C6
        c.ecx = c.edi;  // 005D40C8 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x005D40CF);  // 005D40CA call 0x0011DB70
        if (c.eax == 0) {  // 005D40D1 jnz 0x005D40E0
            Push(c, c.eax);  // 005D40D3 push eax
            Push(c, 0x4F6B3C6u);  // 005D40D4 push 0x4F6B3C6
            c.ecx = c.edi;  // 005D40D9 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x005D40E0);  // 005D40DB call 0x0011EA10
        }
        Push(c, c.eax);  // 005D40E0 push eax
        Push(c, c.esi);  // 005D40E1 push esi
        CallAt(c, R32(0x922688u), 0x005D40E8);  // 005D40E2 call [0x00922688]
        c.esp = c.esp + 0x8u;  // 005D40E8 add esp, 0x08
    }
    c.edi = Pop(c);  // 005D40EB pop edi
    c.esi = Pop(c);  // 005D40EC pop esi
    c.esp = c.esp + 0x24u;  // 005D40ED add esp, 0x24
    return Ret(c);  // 005D40F0 ret
}

// BroLvl_gela_Event3TrenchBPosCheck_WaitOnObjectLoop_5D9FA0 (005D9FA0): the texts trig_evnt03_trenchB_pos_check, trig_evnt03_pillbox_A_close, door_event03_3, gela_zone02, gela_zone06, gela_zone07; calls ScriptString_FromText, BroLvl_gela_AnimGuysCall, DynArray_Resize, BroLvl_gela_WaitTriggerOff, BroLvl_gela_GetEntArray_RotateTo_5BDE20, BroLvl_gela_StopShrimpBeachMortars, BroLvl_gela_FindZone_GameApi_SetFloat34AndBump, Scr_WaitOnObject, ScriptString_Release; the script interface's 0x9223A0, 0x922494, 0x9224A4; a loop; an SEH frame
void BroLvl_gela_Event3TrenchBPosCheck_WaitOnObjectLoop_5D9FA0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D9FA0 push 0xFFFFFFFF
    Push(c, 0x350E05u);  // 005D9FA2 push 0x350E05
    c.eax = R32(c.fs_base);  // 005D9FA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D9FAD push eax
    W32(c.fs_base, c.esp);  // 005D9FAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 005D9FB5 sub esp, 0x18
    Push(c, c.esi);  // 005D9FB8 push esi
    Push(c, c.edi);  // 005D9FB9 push edi
    Push(c, c.ecx);  // 005D9FBA push ecx
    c.ecx = c.esp;  // 005D9FBB mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005D9FBD mov [esp+0x10], esp
    Push(c, 0x80BD18u);  // 005D9FC1 push 0x80BD18
    CallAt(c, 0x0011EB50, 0x005D9FCB);  // 005D9FC6 call 0x0011EB50
    CallAt(c, 0x005D5570, 0x005D9FD0);  // 005D9FCB call 0x005D5570
    c.ecx = R32(0x921EBCu);  // 005D9FD0 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B4u);  // 005D9FD6 mov eax, [ecx+0x8B4]
    c.edx = 0u;  // 005D9FDC xor edx, edx
    c.esp = c.esp + 0x4u;  // 005D9FDE add esp, 0x04
    c.esi = 0u;  // 005D9FE1 xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005D9FE5 setnle dl
    c.eax = c.edx;  // 005D9FE8 mov eax, edx
    if (c.eax == 0) goto loc_005DA047;  // 005D9FEC jz 0x005DA047
    c.edi = c.edi;  // 005D9FEE mov edi, edi
loc_005D9FF0:
    c.eax = R32(c.ecx + 0x8B4u);  // 005D9FF0 mov eax, [ecx+0x8B4]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x8ACu;  // 005D9FF8 lea edi, [ecx+0x8AC]
    if (ua < ub) {  // 005D9FFE jnb 0x005DA007
        c.eax = R32(c.edi);  // 005DA000 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005DA002 lea eax, [eax+esi*4]
        goto loc_005DA01B;  // 005DA005 jmp 0x005DA01B
    }
    c.eax = c.esi + 0x1u;  // 005DA007 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005DA00A lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005DA00D push ecx
    Push(c, c.eax);  // 005DA00E push eax
    c.ecx = c.edi;  // 005DA00F mov ecx, edi
    CallAt(c, 0x00015A90, 0x005DA016);  // 005DA011 call 0x00015A90
    c.edx = R32(c.edi);  // 005DA016 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005DA018 lea eax, [edx+esi*4]
loc_005DA01B:
    c.eax = R32(c.eax);  // 005DA01B mov eax, [eax]
    Push(c, 0x0u);  // 005DA01D push 0x00
    Push(c, 0x1u);  // 005DA01F push 0x01
    Push(c, 0x0u);  // 005DA021 push 0x00
    Push(c, c.eax);  // 005DA023 push eax
    CallAt(c, R32(0x9223A0u), 0x005DA02A);  // 005DA024 call [0x009223A0]
    c.ecx = R32(0x921EBCu);  // 005DA02A mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B4u);  // 005DA030 mov eax, [ecx+0x8B4]
    c.esp = c.esp + 0x10u;  // 005DA036 add esp, 0x10
    c.edx = 0u;  // 005DA039 xor edx, edx
    c.esi = c.esi + 1u;  // 005DA03B inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005DA03E setl dl
    c.eax = c.edx;  // 005DA041 mov eax, edx
    if (c.eax != 0) goto loc_005D9FF0;  // 005DA045 jnz 0x005D9FF0
loc_005DA047:
    Push(c, c.ecx);  // 005DA047 push ecx
    c.ecx = c.esp;  // 005DA048 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005DA04A mov [esp+0x10], esp
    Push(c, 0x80BCFCu);  // 005DA04E push 0x80BCFC
    CallAt(c, 0x0011EB50, 0x005DA058);  // 005DA053 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005DA05D);  // 005DA058 call 0x005BD600
    c.eax = R32(0x921EBCu);  // 005DA05D mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005DA062 add esp, 0x04
    if (c.eax != 0) {  // 005DA067 jz 0x005DA06E
        c.esi = c.eax + 0x4u;  // 005DA069 lea esi, [eax+0x04]
        goto loc_005DA070;  // 005DA06C jmp 0x005DA070
    }
    c.esi = 0u;  // 005DA06E xor esi, esi
loc_005DA070:
    c.xmm[0] = X86Xmm{};  // 005DA070 xorps xmm0, xmm0
    c.esp = c.esp - 0xCu;  // 005DA073 sub esp, 0x0C
    c.eax = c.esp;  // 005DA076 mov eax, esp
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005DA078 movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 005DA07E mov ecx, [esp+0x20]
    W32(c.eax, c.ecx);  // 005DA082 mov [eax], ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005DA084 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 005DA08A mov edx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005DA08E movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 005DA094 mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 005DA098 push ecx
    W32(c.eax + 0x4u, c.edx);  // 005DA099 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 005DA09C mov [eax+0x08], ecx
    c.ecx = c.esp;  // 005DA09F mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005DA0A1 mov [esp+0x1C], esp
    Push(c, 0x80BCECu);  // 005DA0A5 push 0x80BCEC
    CallAt(c, 0x0011EB50, 0x005DA0AF);  // 005DA0AA call 0x0011EB50
    c.edx = R32(c.esi);  // 005DA0AF mov edx, [esi]
    Push(c, c.ecx);  // 005DA0B1 push ecx
    c.eax = c.esp;  // 005DA0B2 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005DA0B4 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 005DA0B8 mov [eax], edx
    CallAt(c, 0x005BDE20, 0x005DA0BF);  // 005DA0BA call 0x005BDE20
    CallAt(c, 0x005BF690, 0x005DA0C4);  // 005DA0BF call 0x005BF690
    c.esp = c.esp + 0x10u;  // 005DA0C4 add esp, 0x10
    c.ecx = c.esp;  // 005DA0C7 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005DA0C9 mov [esp+0x10], esp
    Push(c, 0x80B920u);  // 005DA0CD push 0x80B920
    CallAt(c, 0x0011EB50, 0x005DA0D7);  // 005DA0D2 call 0x0011EB50
    Push(c, c.ecx);  // 005DA0D7 push ecx
    c.ecx = c.esp;  // 005DA0D8 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005DA0DA mov [esp+0x18], esp
    Push(c, 0x80BCE0u);  // 005DA0DE push 0x80BCE0
    W32(c.esp + 0x34u, 0x0u);  // 005DA0E3 mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011EB50, 0x005DA0F0);  // 005DA0EB call 0x0011EB50
    c.edi = c.edi | 0xFFFFFFFFu;  // 005DA0F0 or edi, 0xFFFFFFFF
    W32(c.esp + 0x30u, c.edi);  // 005DA0F3 mov [esp+0x30], edi
    CallAt(c, 0x005BD8D0, 0x005DA0FC);  // 005DA0F7 call 0x005BD8D0
    c.esp = c.esp + 0x8u;  // 005DA0FC add esp, 0x08
    Push(c, 0x80BCD4u);  // 005DA0FF push 0x80BCD4
    c.ecx = c.esp + 0xCu;  // 005DA104 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005DA10D);  // 005DA108 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 005DA10D lea eax, [esp+0x08]
    Push(c, c.eax);  // 005DA111 push eax
    W32(c.esp + 0x2Cu, 0x1u);  // 005DA112 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x922494u), 0x005DA120);  // 005DA11A call [0x00922494]
    c.esi = c.eax;  // 005DA120 mov esi, eax
    Push(c, 0x0u);  // 005DA122 push 0x00
    Push(c, c.esi);  // 005DA124 push esi
    CallAt(c, R32(0x9224A4u), 0x005DA12B);  // 005DA125 call [0x009224A4]
    Push(c, c.esi);  // 005DA12B push esi
    CallAt(c, 0x0011E780, 0x005DA131);  // 005DA12C call 0x0011E780
    c.esp = c.esp + 0x10u;  // 005DA131 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005DA134 lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.edi);  // 005DA138 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x005DA141);  // 005DA13C call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 005DA141 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 005DA145 pop edi
    W32(c.fs_base, c.ecx);  // 005DA146 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005DA14D pop esi
    c.esp = c.esp + 0x24u;  // 005DA14E add esp, 0x24
    return Ret(c);  // 005DA151 ret
}

// BroLvl_gela_Event8SecondStoryDrones_WaitTillLoop_5DC640 (005DC640): the texts path_event08_drone_second_story, event9_drones_walking; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE, Scr_WaitTill, DynArray_Resize, Scr_Free; the script interface's 0x9221A4; a loop; an SEH frame
void BroLvl_gela_Event8SecondStoryDrones_WaitTillLoop_5DC640(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005DC640 push 0xFFFFFFFF
    Push(c, 0x3510CAu);  // 005DC642 push 0x3510CA
    c.eax = R32(c.fs_base);  // 005DC647 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DC64D push eax
    W32(c.fs_base, c.esp);  // 005DC64E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 005DC655 sub esp, 0x24
    Push(c, c.ebx);  // 005DC658 push ebx
    c.ebx = 0u;  // 005DC659 xor ebx, ebx
    Push(c, c.esi);  // 005DC65B push esi
    W32(c.esp + 0x20u, c.ebx);  // 005DC65C mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 005DC660 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 005DC664 mov [esp+0x28], ebx
    Push(c, 0x80C0C8u);  // 005DC668 push 0x80C0C8
    c.ecx = c.esp + 0x10u;  // 005DC66D lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebx);  // 005DC671 mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x005DC67A);  // 005DC675 call 0x0011EB50
    Push(c, c.ebx);  // 005DC67A push ebx
    c.ecx = c.esp + 0x24u;  // 005DC67B lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005DC67F push ecx
    c.eax = 0x2D36ED4Eu;  // 005DC680 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005DC685 push eax
    c.edx = c.esp + 0x18u;  // 005DC686 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005DC68A push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 005DC68B mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x005DC695);  // 005DC690 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005DC695 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005DC698 lea ecx, [esp+0x0C]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 005DC69C mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x005DC6A5);  // 005DC6A0 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005DC6A5 mov eax, [0x00921EBC]
    if (c.eax != c.ebx) {  // 005DC6AC jz 0x005DC6B3
        c.esi = c.eax + 0x4u;  // 005DC6AE lea esi, [eax+0x04]
        goto loc_005DC6B5;  // 005DC6B1 jmp 0x005DC6B5
    }
    c.esi = 0u;  // 005DC6B3 xor esi, esi
loc_005DC6B5:
    Push(c, 0x80C0B0u);  // 005DC6B5 push 0x80C0B0
    c.ecx = c.esp + 0x1Cu;  // 005DC6BA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005DC6C3);  // 005DC6BE call 0x0011EB50
    LoadSS(c, 0, R32(0x83F1F8u));  // 005DC6C3 movss xmm0, dword ptr [0x0083F1F8]
    c.ecx = c.esp + 0xBu;  // 005DC6CB lea ecx, [esp+0x0B]
    Push(c, c.ecx);  // 005DC6CF push ecx
    c.edx = c.esp + 0x10u;  // 005DC6D0 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005DC6D4 push edx
    c.ecx = c.esp + 0x18u;  // 005DC6D5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005DC6D9 push ecx
    c.edx = c.esp + 0x20u;  // 005DC6DA lea edx, [esp+0x20]
    Push(c, c.edx);  // 005DC6DE push edx
    Push(c, c.eax);  // 005DC6DF push eax
    c.eax = c.esp + 0x34u;  // 005DC6E0 lea eax, [esp+0x34]
    Push(c, c.eax);  // 005DC6E4 push eax
    Push(c, c.ecx);  // 005DC6E5 push ecx
    c.ecx = R32(c.esi);  // 005DC6E6 mov ecx, [esi]
    c.eax = c.esp;  // 005DC6E8 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005DC6EA mov [esp+0x38], esp
    Push(c, 0x173710u);  // 005DC6EE push 0x173710
    Push(c, c.ebx);  // 005DC6F3 push ebx
    Push(c, c.ebx);  // 005DC6F4 push ebx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005DC6F5 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 005DC6FB movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.ebx);  // 005DC703 push ebx
    Push(c, c.ebx);  // 005DC704 push ebx
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 005DC705 mov byte ptr [esp+0x64], 0x02
    W8(c.esp + 0x3Bu, uint8_t(0x1u));  // 005DC70A mov byte ptr [esp+0x3B], 0x01
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005DC70F movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.ebx);  // 005DC715 mov [esp+0x44], ebx
    W32(c.eax, c.ecx);  // 005DC719 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x005DC720);  // 005DC71B call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 005DC720 add esp, 0x30
    c.ecx = c.esp + 0x18u;  // 005DC723 lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 005DC727 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x005DC730);  // 005DC72B call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005DC730 mov eax, [0x00921EBC]
    if (c.eax != c.ebx) {  // 005DC737 jz 0x005DC73E
        c.ecx = c.eax + 0x4u;  // 005DC739 lea ecx, [eax+0x04]
        goto loc_005DC740;  // 005DC73C jmp 0x005DC740
    }
    c.ecx = 0u;  // 005DC73E xor ecx, ecx
loc_005DC740:
    c.edx = R32(c.ecx);  // 005DC740 mov edx, [ecx]
    c.eax = 0x1088685Eu;  // 005DC742 mov eax, 0x1088685E
    Push(c, c.eax);  // 005DC747 push eax
    Push(c, c.ecx);  // 005DC748 push ecx
    c.eax = c.esp;  // 005DC749 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005DC74B mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 005DC74F mov [eax], edx
    CallAt(c, 0x0011E570, 0x005DC756);  // 005DC751 call 0x0011E570
    c.ecx = R32(c.esp + 0x30u);  // 005DC756 mov ecx, [esp+0x30]
    c.eax = 0u;  // 005DC75A xor eax, eax
    c.esp = c.esp + 0x8u;  // 005DC75C add esp, 0x08
    c.esi = 0u;  // 005DC75F xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005DC763 setnle al
    if (c.eax == c.ebx) goto loc_005DC7B6;  // 005DC768 jz 0x005DC7B6
    c.ebx = c.ebx;  // 005DC76A lea ebx, [ebx]
loc_005DC770:
    if (c.esi < c.ecx) {  // 005DC772 jnb 0x005DC77D
        c.eax = R32(c.esp + 0x20u);  // 005DC774 mov eax, [esp+0x20]
        c.eax = c.eax + c.esi * 4;  // 005DC778 lea eax, [eax+esi*4]
        goto loc_005DC795;  // 005DC77B jmp 0x005DC795
    }
    c.eax = c.esi + 0x1u;  // 005DC77D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005DC780 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005DC783 push ecx
    Push(c, c.eax);  // 005DC784 push eax
    c.ecx = c.esp + 0x28u;  // 005DC785 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x005DC78E);  // 005DC789 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 005DC78E mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 005DC792 lea eax, [edx+esi*4]
loc_005DC795:
    c.eax = R32(c.eax);  // 005DC795 mov eax, [eax]
    Push(c, 0x78B19DE2u);  // 005DC797 push 0x78B19DE2
    Push(c, c.eax);  // 005DC79C push eax
    CallAt(c, R32(0x9221A4u), 0x005DC7A3);  // 005DC79D call [0x009221A4]
    c.ecx = R32(c.esp + 0x30u);  // 005DC7A3 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 005DC7A7 add esp, 0x08
    c.esi = c.esi + 1u;  // 005DC7AA inc esi
    c.eax = 0u;  // 005DC7AB xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005DC7AF setl al
    if (c.eax != c.ebx) goto loc_005DC770;  // 005DC7B4 jnz 0x005DC770
loc_005DC7B6:
    c.eax = R32(c.esp + 0x20u);  // 005DC7B6 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 005DC7BC mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 005DC7C4 jz 0x005DC7CF
        Push(c, c.eax);  // 005DC7C6 push eax
        CallAt(c, 0x002F5E10, 0x005DC7CC);  // 005DC7C7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005DC7CC add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 005DC7CF mov ecx, [esp+0x2C]
    c.esi = Pop(c);  // 005DC7D3 pop esi
    W32(c.fs_base, c.ecx);  // 005DC7D4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005DC7DB pop ebx
    c.esp = c.esp + 0x30u;  // 005DC7DC add esp, 0x30
    return Ret(c);  // 005DC7DF ret
}

// BroLvl_gela_Event4Start_RunOn_5E0420 (005E0420): the texts trig_evnt04_start, gela_dyn_vehicles2, pos_event4_flak; calls ScriptString_FromText, ScriptString_Release, BroLvl_gela_WaitTriggerOff, BroLvl_gela_WaitOnZone_WaitOnObject_5BD7B0, Scr_StartThread_ent_str_PROLOGUE; the script interface's 0x9221C4, 0x922214, 0x922928, 0x92216C; an SEH frame
void BroLvl_gela_Event4Start_RunOn_5E0420(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005E0420 push 0xFFFFFFFF
    Push(c, 0x351414u);  // 005E0422 push 0x351414
    c.eax = R32(c.fs_base);  // 005E0427 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E042D push eax
    W32(c.fs_base, c.esp);  // 005E042E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005E0435 sub esp, 0x08
    Push(c, c.ebx);  // 005E0438 push ebx
    Push(c, c.esi);  // 005E0439 push esi
    Push(c, 0x80C714u);  // 005E043A push 0x80C714
    c.ecx = c.esp + 0xCu;  // 005E043F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005E0448);  // 005E0443 call 0x0011EB50
    Push(c, 0x0u);  // 005E0448 push 0x00
    Push(c, 0x0u);  // 005E044A push 0x00
    Push(c, 0x0u);  // 005E044C push 0x00
    c.eax = c.esp + 0x14u;  // 005E044E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 005E0452 push 0xD786B4C
    Push(c, c.eax);  // 005E0457 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 005E0458 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x005E0466);  // 005E0460 call [0x009221C4]
    Push(c, c.eax);  // 005E0466 push eax
    CallAt(c, R32(0x922214u), 0x005E046D);  // 005E0467 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 005E046D add esp, 0x18
    ua = c.eax;
    c.ecx = c.esp + 0x8u;  // 005E0472 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (ua != 0) ? 1u : 0u);  // 005E0476 setnz bl
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005E0479 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005E0486);  // 005E0481 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_005E05C8;  // 005E0488 jz 0x005E05C8
    Push(c, c.ecx);  // 005E048E push ecx
    c.ecx = c.esp;  // 005E048F mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005E0491 mov [esp+0x0C], esp
    Push(c, 0x80C714u);  // 005E0495 push 0x80C714
    CallAt(c, 0x0011EB50, 0x005E049F);  // 005E049A call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005E04A4);  // 005E049F call 0x005BD600
    c.ecx = c.esp;  // 005E04A4 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005E04A6 mov [esp+0x0C], esp
    Push(c, 0x808F34u);  // 005E04AA push 0x808F34
    CallAt(c, 0x0011EB50, 0x005E04B4);  // 005E04AF call 0x0011EB50
    CallAt(c, 0x005BD7B0, 0x005E04B9);  // 005E04B4 call 0x005BD7B0
    c.eax = R32(0x921EBCu);  // 005E04B9 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005E04BE add esp, 0x04
    if (c.eax != 0) {  // 005E04C3 jz 0x005E04CA
        c.eax = c.eax + 0x4u;  // 005E04C5 add eax, 0x04
        goto loc_005E04CC;  // 005E04C8 jmp 0x005E04CC
    }
    c.eax = 0u;  // 005E04CA xor eax, eax
loc_005E04CC:
    LoadSS(c, 0, R32(0x83ECE8u));  // 005E04CC movss xmm0, dword ptr [0x0083ECE8]
    c.esi = R32(c.eax);  // 005E04D4 mov esi, [eax]
    Push(c, 0x18u);  // 005E04D6 push 0x18
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 005E04D8 movss [esp+0x0C], xmm0
    CallAt(c, R32(0x922928u), 0x005E04E4);  // 005E04DE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E04E4 add esp, 0x04
    if (c.eax != 0) {  // 005E04E9 jz 0x005E0512
        c.ecx = R32(c.esp + 0x8u);  // 005E04EB mov ecx, [esp+0x08]
        W32(c.eax, 0x8023D4u);  // 005E04EF mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x5CEA20u);  // 005E04F5 mov dword ptr [eax+0x04], 0x5CEA20
        W32(c.eax + 0x8u, c.esi);  // 005E04FC mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x0u);  // 005E04FF mov dword ptr [eax+0x0C], 0x00
        W32(c.eax + 0x10u, 0x3u);  // 005E0506 mov dword ptr [eax+0x10], 0x03
        W32(c.eax + 0x14u, c.ecx);  // 005E050D mov [eax+0x14], ecx
        goto loc_005E0514;  // 005E0510 jmp 0x005E0514
    }
    c.eax = 0u;  // 005E0512 xor eax, eax
loc_005E0514:
    Push(c, 0x0u);  // 005E0514 push 0x00
    Push(c, c.eax);  // 005E0516 push eax
    Push(c, c.esi);  // 005E0517 push esi
    Push(c, 0x0u);  // 005E0518 push 0x00
    Push(c, 0x0u);  // 005E051A push 0x00
    Push(c, 0x0u);  // 005E051C push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E0524);  // 005E051E call [0x0092216C]
    c.esi = R32(0x921EBCu);  // 005E0524 mov esi, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005E052A add esp, 0x18
    if (c.esi != 0) {  // 005E052F jz 0x005E0536
        c.esi = c.esi + 0x4u;  // 005E0531 add esi, 0x04
        goto loc_005E0538;  // 005E0534 jmp 0x005E0538
    }
    c.esi = 0u;  // 005E0536 xor esi, esi
loc_005E0538:
    Push(c, 0x80C704u);  // 005E0538 push 0x80C704
    c.ecx = c.esp + 0xCu;  // 005E053D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005E0546);  // 005E0541 call 0x0011EB50
    c.edx = R32(c.esi);  // 005E0546 mov edx, [esi]
    Push(c, c.eax);  // 005E0548 push eax
    Push(c, c.ecx);  // 005E0549 push ecx
    c.eax = c.esp;  // 005E054A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005E054C mov [esp+0x14], esp
    Push(c, 0x5C9C00u);  // 005E0550 push 0x5C9C00
    Push(c, 0x0u);  // 005E0555 push 0x00
    Push(c, 0x0u);  // 005E0557 push 0x00
    Push(c, 0x0u);  // 005E0559 push 0x00
    Push(c, 0x0u);  // 005E055B push 0x00
    W32(c.esp + 0x34u, 0x1u);  // 005E055D mov dword ptr [esp+0x34], 0x01
    W32(c.eax, c.edx);  // 005E0565 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x005E056C);  // 005E0567 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 005E056C add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 005E056F lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005E0573 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005E0580);  // 005E057B call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005E0580 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005E0587 jz 0x005E058E
        c.eax = c.eax + 0x4u;  // 005E0589 add eax, 0x04
        goto loc_005E0590;  // 005E058C jmp 0x005E0590
    }
    c.eax = 0u;  // 005E058E xor eax, eax
loc_005E0590:
    c.esi = R32(c.eax);  // 005E0590 mov esi, [eax]
    Push(c, 0xCu);  // 005E0592 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E059A);  // 005E0594 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E059A add esp, 0x04
    if (c.eax != 0) {  // 005E059F jz 0x005E05B3
        W32(c.eax, 0x7F5BA0u);  // 005E05A1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5DA810u);  // 005E05A7 mov dword ptr [eax+0x04], 0x5DA810
        W32(c.eax + 0x8u, c.esi);  // 005E05AE mov [eax+0x08], esi
        goto loc_005E05B5;  // 005E05B1 jmp 0x005E05B5
    }
    c.eax = 0u;  // 005E05B3 xor eax, eax
loc_005E05B5:
    Push(c, 0x0u);  // 005E05B5 push 0x00
    Push(c, c.eax);  // 005E05B7 push eax
    Push(c, c.esi);  // 005E05B8 push esi
    Push(c, 0x0u);  // 005E05B9 push 0x00
    Push(c, 0x0u);  // 005E05BB push 0x00
    Push(c, 0x0u);  // 005E05BD push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E05C5);  // 005E05BF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005E05C5 add esp, 0x18
loc_005E05C8:
    c.ecx = R32(c.esp + 0x10u);  // 005E05C8 mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 005E05CC pop esi
    W32(c.fs_base, c.ecx);  // 005E05CD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E05D4 pop ebx
    c.esp = c.esp + 0x14u;  // 005E05D5 add esp, 0x14
    return Ret(c);  // 005E05D8 ret
}

// BroLvl_gela_WaitTillLoop_5ED140 (005ED140): the texts tag_gunner; calls ScriptString_FromText, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptString_Release, Scr_WaitTill; the script interface's 0x922188, 0x922A44, 0x922620, 0x92261C, 0x9224C0; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_gela_WaitTillLoop_5ED140(X86Context& c) {
    Push(c, c.ebp);  // 005ED140 push ebp
    c.ebp = c.esp;  // 005ED141 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 005ED143 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 005ED146 push 0xFFFFFFFF
    Push(c, 0x351E95u);  // 005ED148 push 0x351E95
    c.eax = R32(c.fs_base);  // 005ED14D mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005ED153 push eax
    W32(c.fs_base, c.esp);  // 005ED154 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 005ED15B sub esp, 0x60
    c.eax = R32(0x921EBCu);  // 005ED15E mov eax, [0x00921EBC]
    Push(c, c.ebx);  // 005ED163 push ebx
    Push(c, c.esi);  // 005ED164 push esi
    Push(c, c.edi);  // 005ED165 push edi
    c.edi = R32(c.eax + 0x8A4u);  // 005ED166 mov edi, [eax+0x8A4]
    Push(c, 0x188215A2u);  // 005ED16C push 0x188215A2
    Push(c, c.edi);  // 005ED171 push edi
    CallAt(c, R32(0x922188u), 0x005ED178);  // 005ED172 call [0x00922188]
    Push(c, c.edi);  // 005ED178 push edi
    CallAt(c, R32(0x922A44u), 0x005ED17F);  // 005ED179 call [0x00922A44]
    c.ebx = R32(c.ebp + 0x8u);  // 005ED17F mov ebx, [ebp+0x08]
    c.esp = c.esp + 0xCu;  // 005ED182 add esp, 0x0C
    W32(c.esp + 0x20u, 0x7D7DA3DFu);  // 005ED185 mov dword ptr [esp+0x20], 0x7D7DA3DF
    W32(c.esp + 0x1Cu, 0x8F87C7Du);  // 005ED18D mov dword ptr [esp+0x1C], 0x8F87C7D
    goto loc_005ED1A0;  // 005ED195 jmp 0x005ED1A0
loc_005ED1A0:
    Push(c, 0x7FA47Cu);  // 005ED1A0 push 0x7FA47C
    c.ecx = c.esp + 0x1Cu;  // 005ED1A5 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005ED1AE);  // 005ED1A9 call 0x0011EB50
    Push(c, 0x7FA47Cu);  // 005ED1AE push 0x7FA47C
    c.ecx = c.esp + 0x18u;  // 005ED1B3 lea ecx, [esp+0x18]
    W32(c.esp + 0x78u, 0x0u);  // 005ED1B7 mov dword ptr [esp+0x78], 0x00
    CallAt(c, 0x0011EB50, 0x005ED1C4);  // 005ED1BF call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 005ED1C4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005ED1C8 push ecx
    c.ecx = R32(0x921EBCu);  // 005ED1C9 mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x19Cu;  // 005ED1CF add ecx, 0x19C
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 005ED1D5 mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x004641E0, 0x005ED1DF);  // 005ED1DA call 0x004641E0
    c.esi = c.eax;  // 005ED1DF mov esi, eax
    c.edx = c.esp + 0x20u;  // 005ED1E1 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005ED1E5 push edx
    c.eax = c.esp + 0x14u;  // 005ED1E6 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005ED1EA push eax
    c.ecx = c.esi;  // 005ED1EB mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005ED1F2);  // 005ED1ED call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005ED1F2 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005ED1F5 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005ED1FB jnz 0x005ED224
        c.ecx = c.esp + 0x28u;  // 005ED1FD lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 005ED201 push ecx
        c.edx = c.esp + 0x34u;  // 005ED202 lea edx, [esp+0x34]
        Push(c, c.edx);  // 005ED206 push edx
        c.ecx = c.esi;  // 005ED207 mov ecx, esi
        W32(c.esp + 0x30u, 0x7D7DA3DFu);  // 005ED209 mov dword ptr [esp+0x30], 0x7D7DA3DF
        W32(c.esp + 0x34u, 0x0u);  // 005ED211 mov dword ptr [esp+0x34], 0x00
        CallAt(c, 0x004608A0, 0x005ED21E);  // 005ED219 call 0x004608A0
        c.eax = R32(c.eax);  // 005ED21E mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 005ED220 mov [esp+0x10], eax
    }
    c.esi = R32(c.eax + 0xCu);  // 005ED224 mov esi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 005ED227 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x18u;  // 005ED22F lea eax, [esp+0x18]
    Push(c, c.eax);  // 005ED233 push eax
    c.ecx = c.esp + 0x3Cu;  // 005ED234 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005ED238 push ecx
    Push(c, c.ebx);  // 005ED239 push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005ED23A movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005ED240 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005ED246 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922620u), 0x005ED252);  // 005ED24C call [0x00922620]
    c.edx = R32(c.esp + 0x44u);  // 005ED252 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 005ED256 mov eax, [esp+0x48]
    LoadSS(c, 0, R32(0x922EB8u));  // 005ED25A movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x4Cu);  // 005ED262 mov ecx, [esp+0x4C]
    W32(c.esp + 0x5Cu, c.edx);  // 005ED266 mov [esp+0x5C], edx
    c.edx = c.esp + 0x20u;  // 005ED26A lea edx, [esp+0x20]
    W32(c.esp + 0x60u, c.eax);  // 005ED26E mov [esp+0x60], eax
    Push(c, c.edx);  // 005ED272 push edx
    c.eax = c.esp + 0x54u;  // 005ED273 lea eax, [esp+0x54]
    Push(c, c.eax);  // 005ED277 push eax
    Push(c, c.ebx);  // 005ED278 push ebx
    W32(c.esp + 0x70u, c.ecx);  // 005ED279 mov [esp+0x70], ecx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005ED27D movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005ED283 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005ED289 movss [esp+0x64], xmm0
    CallAt(c, R32(0x92261Cu), 0x005ED295);  // 005ED28F call [0x0092261C]
    c.ecx = R32(c.esp + 0x5Cu);  // 005ED295 mov ecx, [esp+0x5C]
    c.edx = R32(c.esp + 0x60u);  // 005ED299 mov edx, [esp+0x60]
    c.eax = R32(c.esp + 0x64u);  // 005ED29D mov eax, [esp+0x64]
    Push(c, c.esi);  // 005ED2A1 push esi
    W32(c.esp + 0x78u, c.ecx);  // 005ED2A2 mov [esp+0x78], ecx
    c.ecx = c.esp + 0x6Cu;  // 005ED2A6 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 005ED2AA push ecx
    W32(c.esp + 0x80u, c.edx);  // 005ED2AB mov [esp+0x80], edx
    c.edx = c.esp + 0x7Cu;  // 005ED2B2 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 005ED2B6 push edx
    Push(c, 0x54E3B2B6u);  // 005ED2B7 push 0x54E3B2B6
    Push(c, c.edi);  // 005ED2BC push edi
    W32(c.esp + 0x90u, c.eax);  // 005ED2BD mov [esp+0x90], eax
    CallAt(c, R32(0x9224C0u), 0x005ED2CA);  // 005ED2C4 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005ED2CA add esp, 0x2C
    c.ecx = c.esp + 0x14u;  // 005ED2CD lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t(0x0u));  // 005ED2D1 mov byte ptr [esp+0x74], 0x00
    CallAt(c, 0x0011D640, 0x005ED2DB);  // 005ED2D6 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005ED2DB lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 005ED2DF mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005ED2EC);  // 005ED2E7 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 005ED2EC mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005ED2F1 push eax
    Push(c, c.ecx);  // 005ED2F2 push ecx
    c.eax = c.esp;  // 005ED2F3 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005ED2F5 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 005ED2F9 mov [eax], edi
    CallAt(c, 0x0011E570, 0x005ED300);  // 005ED2FB call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005ED300 add esp, 0x08
    goto loc_005ED1A0;  // 005ED303 jmp 0x005ED1A0
}

// BroLvl_gela_DukwPassenger2_WaitTillLoop_5ED700 (005ED700): the texts reached_end_node, tag_passenger2; calls Scr_EndOnString, ScriptString_FromText, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptString_Release, Scr_WaitTill; the script interface's 0x922A44, 0x922620, 0x92261C, 0x9224C0; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_gela_DukwPassenger2_WaitTillLoop_5ED700(X86Context& c) {
    Push(c, c.ebp);  // 005ED700 push ebp
    c.ebp = c.esp;  // 005ED701 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 005ED703 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 005ED706 push 0xFFFFFFFF
    Push(c, 0x351EEBu);  // 005ED708 push 0x351EEB
    c.eax = R32(c.fs_base);  // 005ED70D mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005ED713 push eax
    W32(c.fs_base, c.esp);  // 005ED714 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 005ED71B sub esp, 0x60
    Push(c, c.ebx);  // 005ED71E push ebx
    Push(c, c.esi);  // 005ED71F push esi
    Push(c, c.edi);  // 005ED720 push edi
    c.edi = R32(c.ebp + 0x8u);  // 005ED721 mov edi, [ebp+0x08]
    Push(c, 0x83ABFCu);  // 005ED724 push 0x83ABFC
    Push(c, c.ecx);  // 005ED729 push ecx
    c.eax = c.esp;  // 005ED72A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005ED72C mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 005ED730 mov [eax], edi
    CallAt(c, 0x0011D930, 0x005ED737);  // 005ED732 call 0x0011D930
    c.eax = R32(0x921EBCu);  // 005ED737 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x8B8u);  // 005ED73C mov eax, [eax+0x8B8]
    Push(c, c.eax);  // 005ED742 push eax
    CallAt(c, R32(0x922A44u), 0x005ED749);  // 005ED743 call [0x00922A44]
    c.esp = c.esp + 0xCu;  // 005ED749 add esp, 0x0C
    W32(c.esp + 0x20u, 0x1933DA87u);  // 005ED74C mov dword ptr [esp+0x20], 0x1933DA87
    W32(c.esp + 0x1Cu, 0x8620611Au);  // 005ED754 mov dword ptr [esp+0x1C], 0x8620611A
    c.ebx = 0u;  // 005ED75C xor ebx, ebx
    c.edi = c.edi;  // 005ED75E mov edi, edi
loc_005ED760:
    Push(c, 0x7F5C08u);  // 005ED760 push 0x7F5C08
    c.ecx = c.esp + 0x1Cu;  // 005ED765 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005ED76E);  // 005ED769 call 0x0011EB50
    Push(c, 0x7F5C08u);  // 005ED76E push 0x7F5C08
    c.ecx = c.esp + 0x18u;  // 005ED773 lea ecx, [esp+0x18]
    W32(c.esp + 0x78u, c.ebx);  // 005ED777 mov [esp+0x78], ebx
    CallAt(c, 0x0011EB50, 0x005ED780);  // 005ED77B call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 005ED780 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005ED784 push ecx
    c.ecx = R32(0x921EBCu);  // 005ED785 mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x19Cu;  // 005ED78B add ecx, 0x19C
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 005ED791 mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x004641E0, 0x005ED79B);  // 005ED796 call 0x004641E0
    c.esi = c.eax;  // 005ED79B mov esi, eax
    c.edx = c.esp + 0x20u;  // 005ED79D lea edx, [esp+0x20]
    Push(c, c.edx);  // 005ED7A1 push edx
    c.eax = c.esp + 0x14u;  // 005ED7A2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005ED7A6 push eax
    c.ecx = c.esi;  // 005ED7A7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005ED7AE);  // 005ED7A9 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005ED7AE mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005ED7B1 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005ED7B7 jnz 0x005ED7DC
        c.ecx = c.esp + 0x28u;  // 005ED7B9 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 005ED7BD push ecx
        c.edx = c.esp + 0x34u;  // 005ED7BE lea edx, [esp+0x34]
        Push(c, c.edx);  // 005ED7C2 push edx
        c.ecx = c.esi;  // 005ED7C3 mov ecx, esi
        W32(c.esp + 0x30u, 0x1933DA87u);  // 005ED7C5 mov dword ptr [esp+0x30], 0x1933DA87
        W32(c.esp + 0x34u, c.ebx);  // 005ED7CD mov [esp+0x34], ebx
        CallAt(c, 0x004608A0, 0x005ED7D6);  // 005ED7D1 call 0x004608A0
        c.eax = R32(c.eax);  // 005ED7D6 mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 005ED7D8 mov [esp+0x10], eax
    }
    c.esi = R32(c.eax + 0xCu);  // 005ED7DC mov esi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 005ED7DF movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x18u;  // 005ED7E7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005ED7EB push eax
    c.ecx = c.esp + 0x3Cu;  // 005ED7EC lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005ED7F0 push ecx
    Push(c, c.edi);  // 005ED7F1 push edi
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005ED7F2 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005ED7F8 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005ED7FE movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922620u), 0x005ED80A);  // 005ED804 call [0x00922620]
    c.edx = R32(c.esp + 0x44u);  // 005ED80A mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 005ED80E mov eax, [esp+0x48]
    LoadSS(c, 0, R32(0x922EB8u));  // 005ED812 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x4Cu);  // 005ED81A mov ecx, [esp+0x4C]
    W32(c.esp + 0x5Cu, c.edx);  // 005ED81E mov [esp+0x5C], edx
    c.edx = c.esp + 0x20u;  // 005ED822 lea edx, [esp+0x20]
    W32(c.esp + 0x60u, c.eax);  // 005ED826 mov [esp+0x60], eax
    Push(c, c.edx);  // 005ED82A push edx
    c.eax = c.esp + 0x54u;  // 005ED82B lea eax, [esp+0x54]
    Push(c, c.eax);  // 005ED82F push eax
    Push(c, c.edi);  // 005ED830 push edi
    W32(c.esp + 0x70u, c.ecx);  // 005ED831 mov [esp+0x70], ecx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005ED835 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005ED83B movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005ED841 movss [esp+0x64], xmm0
    CallAt(c, R32(0x92261Cu), 0x005ED84D);  // 005ED847 call [0x0092261C]
    c.ecx = R32(c.esp + 0x5Cu);  // 005ED84D mov ecx, [esp+0x5C]
    c.edx = R32(c.esp + 0x60u);  // 005ED851 mov edx, [esp+0x60]
    c.eax = R32(c.esp + 0x64u);  // 005ED855 mov eax, [esp+0x64]
    W32(c.esp + 0x74u, c.ecx);  // 005ED859 mov [esp+0x74], ecx
    c.ecx = R32(0x921EBCu);  // 005ED85D mov ecx, [0x00921EBC]
    W32(c.esp + 0x78u, c.edx);  // 005ED863 mov [esp+0x78], edx
    Push(c, c.esi);  // 005ED867 push esi
    W32(c.esp + 0x80u, c.eax);  // 005ED868 mov [esp+0x80], eax
    c.eax = R32(c.ecx + 0x8B8u);  // 005ED86F mov eax, [ecx+0x8B8]
    c.edx = c.esp + 0x6Cu;  // 005ED875 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 005ED879 push edx
    c.ecx = c.esp + 0x7Cu;  // 005ED87A lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 005ED87E push ecx
    Push(c, 0x54E3B2B6u);  // 005ED87F push 0x54E3B2B6
    Push(c, c.eax);  // 005ED884 push eax
    CallAt(c, R32(0x9224C0u), 0x005ED88B);  // 005ED885 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005ED88B add esp, 0x2C
    c.ecx = c.esp + 0x14u;  // 005ED88E lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 005ED892 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x005ED89B);  // 005ED896 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005ED89B lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 005ED89F mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005ED8AC);  // 005ED8A7 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005ED8AC mov edx, [0x00921EBC]
    c.eax = 0x54E3B2B6u;  // 005ED8B2 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005ED8B7 push eax
    Push(c, c.ecx);  // 005ED8B8 push ecx
    c.ecx = R32(c.edx + 0x8B8u);  // 005ED8B9 mov ecx, [edx+0x8B8]
    c.eax = c.esp;  // 005ED8BF mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005ED8C1 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 005ED8C5 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005ED8CC);  // 005ED8C7 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005ED8CC add esp, 0x08
    goto loc_005ED760;  // 005ED8CF jmp 0x005ED760
}

// BroLvl_gela_DukwPassenger4_WaitTillLoop_5EDAC0 (005EDAC0): the texts reached_end_node, tag_passenger4; calls Scr_EndOnString, ScriptString_FromText, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptString_Release, Scr_WaitTill; the script interface's 0x922A44, 0x922620, 0x92261C, 0x9224C0; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_gela_DukwPassenger4_WaitTillLoop_5EDAC0(X86Context& c) {
    Push(c, c.ebp);  // 005EDAC0 push ebp
    c.ebp = c.esp;  // 005EDAC1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 005EDAC3 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 005EDAC6 push 0xFFFFFFFF
    Push(c, 0x351F1Fu);  // 005EDAC8 push 0x351F1F
    c.eax = R32(c.fs_base);  // 005EDACD mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005EDAD3 push eax
    W32(c.fs_base, c.esp);  // 005EDAD4 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 005EDADB sub esp, 0x60
    Push(c, c.ebx);  // 005EDADE push ebx
    Push(c, c.esi);  // 005EDADF push esi
    Push(c, c.edi);  // 005EDAE0 push edi
    c.edi = R32(c.ebp + 0x8u);  // 005EDAE1 mov edi, [ebp+0x08]
    Push(c, 0x83ABFCu);  // 005EDAE4 push 0x83ABFC
    Push(c, c.ecx);  // 005EDAE9 push ecx
    c.eax = c.esp;  // 005EDAEA mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005EDAEC mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 005EDAF0 mov [eax], edi
    CallAt(c, 0x0011D930, 0x005EDAF7);  // 005EDAF2 call 0x0011D930
    c.eax = R32(0x921EBCu);  // 005EDAF7 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x840u);  // 005EDAFC mov eax, [eax+0x840]
    Push(c, c.eax);  // 005EDB02 push eax
    CallAt(c, R32(0x922A44u), 0x005EDB09);  // 005EDB03 call [0x00922A44]
    c.esp = c.esp + 0xCu;  // 005EDB09 add esp, 0x0C
    W32(c.esp + 0x20u, 0x9933DA86u);  // 005EDB0C mov dword ptr [esp+0x20], 0x9933DA86
    W32(c.esp + 0x1Cu, 0x8620611Cu);  // 005EDB14 mov dword ptr [esp+0x1C], 0x8620611C
    c.ebx = 0u;  // 005EDB1C xor ebx, ebx
    c.edi = c.edi;  // 005EDB1E mov edi, edi
loc_005EDB20:
    Push(c, 0x7F5BF8u);  // 005EDB20 push 0x7F5BF8
    c.ecx = c.esp + 0x1Cu;  // 005EDB25 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005EDB2E);  // 005EDB29 call 0x0011EB50
    Push(c, 0x7F5BF8u);  // 005EDB2E push 0x7F5BF8
    c.ecx = c.esp + 0x18u;  // 005EDB33 lea ecx, [esp+0x18]
    W32(c.esp + 0x78u, c.ebx);  // 005EDB37 mov [esp+0x78], ebx
    CallAt(c, 0x0011EB50, 0x005EDB40);  // 005EDB3B call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 005EDB40 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005EDB44 push ecx
    c.ecx = R32(0x921EBCu);  // 005EDB45 mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x19Cu;  // 005EDB4B add ecx, 0x19C
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 005EDB51 mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x004641E0, 0x005EDB5B);  // 005EDB56 call 0x004641E0
    c.esi = c.eax;  // 005EDB5B mov esi, eax
    c.edx = c.esp + 0x20u;  // 005EDB5D lea edx, [esp+0x20]
    Push(c, c.edx);  // 005EDB61 push edx
    c.eax = c.esp + 0x14u;  // 005EDB62 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005EDB66 push eax
    c.ecx = c.esi;  // 005EDB67 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EDB6E);  // 005EDB69 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005EDB6E mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005EDB71 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005EDB77 jnz 0x005EDB9C
        c.ecx = c.esp + 0x28u;  // 005EDB79 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 005EDB7D push ecx
        c.edx = c.esp + 0x34u;  // 005EDB7E lea edx, [esp+0x34]
        Push(c, c.edx);  // 005EDB82 push edx
        c.ecx = c.esi;  // 005EDB83 mov ecx, esi
        W32(c.esp + 0x30u, 0x9933DA86u);  // 005EDB85 mov dword ptr [esp+0x30], 0x9933DA86
        W32(c.esp + 0x34u, c.ebx);  // 005EDB8D mov [esp+0x34], ebx
        CallAt(c, 0x004608A0, 0x005EDB96);  // 005EDB91 call 0x004608A0
        c.eax = R32(c.eax);  // 005EDB96 mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 005EDB98 mov [esp+0x10], eax
    }
    c.esi = R32(c.eax + 0xCu);  // 005EDB9C mov esi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 005EDB9F movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x18u;  // 005EDBA7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005EDBAB push eax
    c.ecx = c.esp + 0x3Cu;  // 005EDBAC lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005EDBB0 push ecx
    Push(c, c.edi);  // 005EDBB1 push edi
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005EDBB2 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005EDBB8 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005EDBBE movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922620u), 0x005EDBCA);  // 005EDBC4 call [0x00922620]
    c.edx = R32(c.esp + 0x44u);  // 005EDBCA mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 005EDBCE mov eax, [esp+0x48]
    LoadSS(c, 0, R32(0x922EB8u));  // 005EDBD2 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x4Cu);  // 005EDBDA mov ecx, [esp+0x4C]
    W32(c.esp + 0x5Cu, c.edx);  // 005EDBDE mov [esp+0x5C], edx
    c.edx = c.esp + 0x20u;  // 005EDBE2 lea edx, [esp+0x20]
    W32(c.esp + 0x60u, c.eax);  // 005EDBE6 mov [esp+0x60], eax
    Push(c, c.edx);  // 005EDBEA push edx
    c.eax = c.esp + 0x54u;  // 005EDBEB lea eax, [esp+0x54]
    Push(c, c.eax);  // 005EDBEF push eax
    Push(c, c.edi);  // 005EDBF0 push edi
    W32(c.esp + 0x70u, c.ecx);  // 005EDBF1 mov [esp+0x70], ecx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005EDBF5 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005EDBFB movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005EDC01 movss [esp+0x64], xmm0
    CallAt(c, R32(0x92261Cu), 0x005EDC0D);  // 005EDC07 call [0x0092261C]
    c.ecx = R32(c.esp + 0x5Cu);  // 005EDC0D mov ecx, [esp+0x5C]
    c.edx = R32(c.esp + 0x60u);  // 005EDC11 mov edx, [esp+0x60]
    c.eax = R32(c.esp + 0x64u);  // 005EDC15 mov eax, [esp+0x64]
    W32(c.esp + 0x74u, c.ecx);  // 005EDC19 mov [esp+0x74], ecx
    c.ecx = R32(0x921EBCu);  // 005EDC1D mov ecx, [0x00921EBC]
    W32(c.esp + 0x78u, c.edx);  // 005EDC23 mov [esp+0x78], edx
    Push(c, c.esi);  // 005EDC27 push esi
    W32(c.esp + 0x80u, c.eax);  // 005EDC28 mov [esp+0x80], eax
    c.eax = R32(c.ecx + 0x840u);  // 005EDC2F mov eax, [ecx+0x840]
    c.edx = c.esp + 0x6Cu;  // 005EDC35 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 005EDC39 push edx
    c.ecx = c.esp + 0x7Cu;  // 005EDC3A lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 005EDC3E push ecx
    Push(c, 0x54E3B2B6u);  // 005EDC3F push 0x54E3B2B6
    Push(c, c.eax);  // 005EDC44 push eax
    CallAt(c, R32(0x9224C0u), 0x005EDC4B);  // 005EDC45 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005EDC4B add esp, 0x2C
    c.ecx = c.esp + 0x14u;  // 005EDC4E lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 005EDC52 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x005EDC5B);  // 005EDC56 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005EDC5B lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 005EDC5F mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005EDC6C);  // 005EDC67 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005EDC6C mov edx, [0x00921EBC]
    c.eax = 0x54E3B2B6u;  // 005EDC72 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005EDC77 push eax
    Push(c, c.ecx);  // 005EDC78 push ecx
    c.ecx = R32(c.edx + 0x840u);  // 005EDC79 mov ecx, [edx+0x840]
    c.eax = c.esp;  // 005EDC7F mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005EDC81 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 005EDC85 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005EDC8C);  // 005EDC87 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005EDC8C add esp, 0x08
    goto loc_005EDB20;  // 005EDC8F jmp 0x005EDB20
}

// BroLvl_gela_WaitTill_5EE4F0 (005EE4F0): the texts tag_passenger3; calls ScriptString_FromText, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptString_Release, Scr_WaitTill; the script interface's 0x922620, 0x92261C, 0x9224C0, 0x922928, 0x92216C; an SEH frame
void BroLvl_gela_WaitTill_5EE4F0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005EE4F0 push 0xFFFFFFFF
    Push(c, 0x351FB9u);  // 005EE4F2 push 0x351FB9
    c.eax = R32(c.fs_base);  // 005EE4F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005EE4FD push eax
    W32(c.fs_base, c.esp);  // 005EE4FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 005EE505 sub esp, 0x40
    Push(c, c.esi);  // 005EE508 push esi
    Push(c, c.edi);  // 005EE509 push edi
    Push(c, 0x7FC094u);  // 005EE50A push 0x7FC094
    c.ecx = c.esp + 0x10u;  // 005EE50F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005EE518);  // 005EE513 call 0x0011EB50
    Push(c, 0x7FC094u);  // 005EE518 push 0x7FC094
    c.ecx = c.esp + 0xCu;  // 005EE51D lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, 0x0u);  // 005EE521 mov dword ptr [esp+0x54], 0x00
    CallAt(c, 0x0011EB50, 0x005EE52E);  // 005EE529 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005EE52E mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x10u;  // 005EE534 lea eax, [esp+0x10]
    c.edi = 0x38F9FCC3u;  // 005EE538 mov edi, 0x38F9FCC3
    Push(c, c.eax);  // 005EE53D push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EE53E add ecx, 0x19C
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 005EE544 mov byte ptr [esp+0x54], 0x01
    W32(c.esp + 0x1Cu, c.edi);  // 005EE549 mov [esp+0x1C], edi
    W32(c.esp + 0x14u, 0x8620611Bu);  // 005EE54D mov dword ptr [esp+0x14], 0x8620611B
    CallAt(c, 0x004641E0, 0x005EE55A);  // 005EE555 call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 005EE55A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005EE55E push ecx
    c.esi = c.eax;  // 005EE55F mov esi, eax
    c.edx = c.esp + 0x14u;  // 005EE561 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005EE565 push edx
    c.ecx = c.esi;  // 005EE566 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EE56D);  // 005EE568 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005EE56D mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005EE570 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005EE576 jnz 0x005EE597
        c.eax = c.esp + 0x18u;  // 005EE578 lea eax, [esp+0x18]
        Push(c, c.eax);  // 005EE57C push eax
        c.ecx = c.esp + 0x14u;  // 005EE57D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005EE581 push ecx
        c.ecx = c.esi;  // 005EE582 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 005EE584 mov [esp+0x20], edi
        W32(c.esp + 0x24u, 0x0u);  // 005EE588 mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x005EE595);  // 005EE590 call 0x004608A0
        c.eax = R32(c.eax);  // 005EE595 mov eax, [eax]
    }
    c.edi = R32(c.eax + 0xCu);  // 005EE597 mov edi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 005EE59A movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x58u);  // 005EE5A2 mov esi, [esp+0x58]
    c.edx = c.esp + 0xCu;  // 005EE5A6 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005EE5AA push edx
    c.eax = c.esp + 0x1Cu;  // 005EE5AB lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005EE5AF push eax
    Push(c, c.esi);  // 005EE5B0 push esi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005EE5B1 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005EE5B7 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005EE5BD movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x005EE5C9);  // 005EE5C3 call [0x00922620]
    c.ecx = R32(c.esp + 0x24u);  // 005EE5C9 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 005EE5CD mov edx, [esp+0x28]
    LoadSS(c, 0, R32(0x922EB8u));  // 005EE5D1 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x2Cu);  // 005EE5D9 mov eax, [esp+0x2C]
    W32(c.esp + 0x3Cu, c.ecx);  // 005EE5DD mov [esp+0x3C], ecx
    c.ecx = c.esp + 0x14u;  // 005EE5E1 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.edx);  // 005EE5E5 mov [esp+0x40], edx
    Push(c, c.ecx);  // 005EE5E9 push ecx
    c.edx = c.esp + 0x34u;  // 005EE5EA lea edx, [esp+0x34]
    Push(c, c.edx);  // 005EE5EE push edx
    Push(c, c.esi);  // 005EE5EF push esi
    W32(c.esp + 0x50u, c.eax);  // 005EE5F0 mov [esp+0x50], eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005EE5F4 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005EE5FA movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005EE600 movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x005EE60C);  // 005EE606 call [0x0092261C]
    c.ecx = R32(c.esp + 0x40u);  // 005EE60C mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 005EE610 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x3Cu);  // 005EE614 mov eax, [esp+0x3C]
    W32(c.esp + 0x58u, c.ecx);  // 005EE618 mov [esp+0x58], ecx
    Push(c, c.edi);  // 005EE61C push edi
    W32(c.esp + 0x60u, c.edx);  // 005EE61D mov [esp+0x60], edx
    c.ecx = c.esp + 0x4Cu;  // 005EE621 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005EE625 push ecx
    W32(c.esp + 0x5Cu, c.eax);  // 005EE626 mov [esp+0x5C], eax
    c.eax = R32(0x921EBCu);  // 005EE62A mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x848u);  // 005EE62F mov eax, [eax+0x848]
    c.edx = c.esp + 0x5Cu;  // 005EE635 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 005EE639 push edx
    Push(c, 0x54E3B2B6u);  // 005EE63A push 0x54E3B2B6
    Push(c, c.eax);  // 005EE63F push eax
    CallAt(c, R32(0x9224C0u), 0x005EE646);  // 005EE640 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005EE646 add esp, 0x2C
    c.ecx = c.esp + 0x8u;  // 005EE649 lea ecx, [esp+0x08]
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 005EE64D mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x005EE657);  // 005EE652 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005EE657 lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 005EE65B mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005EE668);  // 005EE663 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 005EE668 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005EE66D push eax
    Push(c, c.ecx);  // 005EE66E push ecx
    c.ecx = R32(0x921EBCu);  // 005EE66F mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x848u);  // 005EE675 mov edx, [ecx+0x848]
    c.eax = c.esp;  // 005EE67B mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 005EE67D mov [esp+0x60], esp
    W32(c.eax, c.edx);  // 005EE681 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005EE688);  // 005EE683 call 0x0011E570
    Push(c, 0xCu);  // 005EE688 push 0x0C
    CallAt(c, R32(0x922928u), 0x005EE690);  // 005EE68A call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005EE690 add esp, 0x0C
    if (c.eax != 0) {  // 005EE695 jz 0x005EE6A9
        W32(c.eax, 0x7F5BA0u);  // 005EE697 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ED8E0u);  // 005EE69D mov dword ptr [eax+0x04], 0x5ED8E0
        W32(c.eax + 0x8u, c.esi);  // 005EE6A4 mov [eax+0x08], esi
        goto loc_005EE6AB;  // 005EE6A7 jmp 0x005EE6AB
    }
    c.eax = 0u;  // 005EE6A9 xor eax, eax
loc_005EE6AB:
    Push(c, 0x0u);  // 005EE6AB push 0x00
    Push(c, c.eax);  // 005EE6AD push eax
    Push(c, c.esi);  // 005EE6AE push esi
    Push(c, 0x0u);  // 005EE6AF push 0x00
    Push(c, 0x0u);  // 005EE6B1 push 0x00
    Push(c, 0x0u);  // 005EE6B3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005EE6BB);  // 005EE6B5 call [0x0092216C]
    c.ecx = R32(c.esp + 0x60u);  // 005EE6BB mov ecx, [esp+0x60]
    c.esp = c.esp + 0x18u;  // 005EE6BF add esp, 0x18
    c.edi = Pop(c);  // 005EE6C2 pop edi
    W32(c.fs_base, c.ecx);  // 005EE6C3 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005EE6CA pop esi
    c.esp = c.esp + 0x4Cu;  // 005EE6CB add esp, 0x4C
    return Ret(c);  // 005EE6CE ret
}

// BroLvl_gela_DukwGunnerDrone_WaitNotify_5F1AC0 (005F1AC0): the texts tag_gunner, drone_dukw_gunner, script_model, movedone, reached_end_node; calls ScriptString_FromText, BroScr_SpawnDrone, ScriptString_Release, ScrObj_GetString_B18, ScriptString_Equals, ScrWait_NotifyName; the script interface's 0x92261C, 0x9224F4, 0x922928, 0x92216C, 0x922540; an SEH frame
void BroLvl_gela_DukwGunnerDrone_WaitNotify_5F1AC0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005F1AC0 push 0xFFFFFFFF
    Push(c, 0x3521FBu);  // 005F1AC2 push 0x3521FB
    c.eax = R32(c.fs_base);  // 005F1AC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F1ACD push eax
    W32(c.fs_base, c.esp);  // 005F1ACE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 005F1AD5 sub esp, 0x28
    Push(c, c.ebx);  // 005F1AD8 push ebx
    Push(c, c.esi);  // 005F1AD9 push esi
    Push(c, c.edi);  // 005F1ADA push edi
    Push(c, 0x7FA47Cu);  // 005F1ADB push 0x7FA47C
    c.ecx = c.esp + 0x14u;  // 005F1AE0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F1AE9);  // 005F1AE4 call 0x0011EB50
    c.eax = R32(0x922EC0u);  // 005F1AE9 mov eax, [0x00922EC0]
    Push(c, c.eax);  // 005F1AEE push eax
    Push(c, c.ecx);  // 005F1AEF push ecx
    c.ecx = c.esp;  // 005F1AF0 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 005F1AF2 mov [esp+0x20], esp
    Push(c, 0x80D0A8u);  // 005F1AF6 push 0x80D0A8
    W32(c.esp + 0x48u, 0x0u);  // 005F1AFB mov dword ptr [esp+0x48], 0x00
    CallAt(c, 0x0011EB50, 0x005F1B08);  // 005F1B03 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 005F1B08 movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x4Cu);  // 005F1B10 mov esi, [esp+0x4C]
    c.ecx = c.esp + 0x18u;  // 005F1B14 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005F1B18 push ecx
    c.edx = c.esp + 0x28u;  // 005F1B19 lea edx, [esp+0x28]
    Push(c, c.edx);  // 005F1B1D push edx
    Push(c, c.esi);  // 005F1B1E push esi
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 005F1B1F mov byte ptr [esp+0x50], 0x01
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005F1B24 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005F1B2A movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005F1B30 movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x005F1B3C);  // 005F1B36 call [0x0092261C]
    c.ecx = R32(c.esp + 0x30u);  // 005F1B3C mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 005F1B40 mov edx, [esp+0x34]
    c.eax = c.esp;  // 005F1B44 mov eax, esp
    W32(c.eax, c.ecx);  // 005F1B46 mov [eax], ecx
    c.ecx = R32(c.esp + 0x38u);  // 005F1B48 mov ecx, [esp+0x38]
    W32(c.eax + 0x4u, c.edx);  // 005F1B4C mov [eax+0x04], edx
    c.edx = c.esp + 0x20u;  // 005F1B4F lea edx, [esp+0x20]
    Push(c, c.edx);  // 005F1B53 push edx
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 005F1B54 mov byte ptr [esp+0x54], 0x00
    W32(c.eax + 0x8u, c.ecx);  // 005F1B59 mov [eax+0x08], ecx
    CallAt(c, 0x00169810, 0x005F1B61);  // 005F1B5C call 0x00169810
    c.esp = c.esp + 0x18u;  // 005F1B61 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 005F1B64 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005F1B68 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F1B75);  // 005F1B70 call 0x0011D640
    Push(c, 0x7FA47Cu);  // 005F1B75 push 0x7FA47C
    c.ecx = c.esp + 0x14u;  // 005F1B7A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F1B83);  // 005F1B7E call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005F1B83 xorps xmm0, xmm0
    Push(c, 0x0u);  // 005F1B86 push 0x00
    c.eax = c.esp + 0x20u;  // 005F1B88 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005F1B8C push eax
    c.eax = R32(c.esp + 0x14u);  // 005F1B8D mov eax, [esp+0x14]
    c.ecx = c.esp + 0x30u;  // 005F1B91 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005F1B95 push ecx
    c.edx = c.esp + 0x1Cu;  // 005F1B96 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005F1B9A push edx
    Push(c, c.esi);  // 005F1B9B push esi
    Push(c, c.eax);  // 005F1B9C push eax
    W32(c.esp + 0x54u, 0x2u);  // 005F1B9D mov dword ptr [esp+0x54], 0x02
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005F1BA5 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005F1BAB movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005F1BB1 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005F1BB7 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005F1BBD movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005F1BC3 movss [esp+0x48], xmm0
    CallAt(c, R32(0x9224F4u), 0x005F1BCF);  // 005F1BC9 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005F1BCF add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 005F1BD2 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005F1BD6 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F1BE3);  // 005F1BDE call 0x0011D640
    c.edi = R32(c.esp + 0xCu);  // 005F1BE3 mov edi, [esp+0x0C]
    Push(c, 0x10u);  // 005F1BE7 push 0x10
    CallAt(c, R32(0x922928u), 0x005F1BEF);  // 005F1BE9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F1BEF add esp, 0x04
    if (c.eax != 0) {  // 005F1BF4 jz 0x005F1C0B
        W32(c.eax, 0x7F4A28u);  // 005F1BF6 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x5F04B0u);  // 005F1BFC mov dword ptr [eax+0x04], 0x5F04B0
        W32(c.eax + 0x8u, c.edi);  // 005F1C03 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 005F1C06 mov [eax+0x0C], esi
        goto loc_005F1C0D;  // 005F1C09 jmp 0x005F1C0D
    }
    c.eax = 0u;  // 005F1C0B xor eax, eax
loc_005F1C0D:
    Push(c, 0x0u);  // 005F1C0D push 0x00
    Push(c, c.eax);  // 005F1C0F push eax
    Push(c, c.edi);  // 005F1C10 push edi
    Push(c, 0x0u);  // 005F1C11 push 0x00
    Push(c, 0x0u);  // 005F1C13 push 0x00
    Push(c, 0x0u);  // 005F1C15 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F1C1D);  // 005F1C17 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005F1C1D add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 005F1C20 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005F1C24 push ecx
    c.ecx = c.esp + 0x48u;  // 005F1C25 lea ecx, [esp+0x48]
    CallAt(c, 0x00119D00, 0x005F1C2E);  // 005F1C29 call 0x00119D00
    Push(c, 0x83AB98u);  // 005F1C2E push 0x83AB98
    Push(c, c.eax);  // 005F1C33 push eax
    W32(c.esp + 0x44u, 0x3u);  // 005F1C34 mov dword ptr [esp+0x44], 0x03
    CallAt(c, 0x0011D7C0, 0x005F1C41);  // 005F1C3C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005F1C41 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005F1C44 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005F1C48 mov bl, al
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005F1C4A mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F1C57);  // 005F1C52 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 005F1C59 jz 0x005F1C62
        Push(c, 0x83AC7Cu);  // 005F1C5B push 0x83AC7C
        goto loc_005F1C67;  // 005F1C60 jmp 0x005F1C67
    }
    Push(c, 0x83ABFCu);  // 005F1C62 push 0x83ABFC
loc_005F1C67:
    Push(c, c.ecx);  // 005F1C67 push ecx
    c.eax = c.esp;  // 005F1C68 mov eax, esp
    W32(c.eax, c.esi);  // 005F1C6A mov [eax], esi
    W32(c.esp + 0x20u, c.esp);  // 005F1C6C mov [esp+0x20], esp
    CallAt(c, 0x0011E750, 0x005F1C75);  // 005F1C70 call 0x0011E750
    c.edx = R32(c.esp + 0x14u);  // 005F1C75 mov edx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 005F1C79 add esp, 0x08
    Push(c, c.edx);  // 005F1C7C push edx
    CallAt(c, R32(0x922540u), 0x005F1C83);  // 005F1C7D call [0x00922540]
    c.ecx = R32(c.esp + 0x38u);  // 005F1C83 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 005F1C87 add esp, 0x04
    c.edi = Pop(c);  // 005F1C8A pop edi
    c.esi = Pop(c);  // 005F1C8B pop esi
    W32(c.fs_base, c.ecx);  // 005F1C8C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005F1C93 pop ebx
    c.esp = c.esp + 0x34u;  // 005F1C94 add esp, 0x34
    return Ret(c);  // 005F1C97 ret
}

// BroLvl_gela_BroScr_AnimLoopAtNodeArrayCall_GELA_WaitLoop_5D4F70 (005D4F70): a piece of BroScr_AnimLoopAtNodeArrayCall_GELA (+0xC0); the texts stop flak, pos_event6_flak, cloud_distant_flash, flak_generic; calls Scr_EndOnString, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Wait; the script interface's 0x92222C, 0x9221DC, 0x922230; a loop; an SEH frame; no return of its own (runs on or jumps on) (the same code as BroLvl_gela_BroScr_AnimLoopAtNodeArrayCall_GELA_WaitLoop_5D0C80, 0x005D0C80, of GELA)
void BroLvl_gela_BroScr_AnimLoopAtNodeArrayCall_GELA_WaitLoop_5D4F70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005D4F70 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005D4F76 push 0xFFFFFFFF
    Push(c, 0x3508EBu);  // 005D4F78 push 0x3508EB
    Push(c, c.eax);  // 005D4F7D push eax
    c.eax = R32(0x921EBCu);  // 005D4F7E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005D4F83 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005D4F8A sub esp, 0x14
    Push(c, c.ebx);  // 005D4F8D push ebx
    c.ebx = 0u;  // 005D4F8E xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 005D4F92 push esi
    Push(c, c.edi);  // 005D4F93 push edi
    if (ua != ub) {  // 005D4F94 jz 0x005D4F9B
        c.ecx = c.eax + 0x4u;  // 005D4F96 lea ecx, [eax+0x04]
        goto loc_005D4F9D;  // 005D4F99 jmp 0x005D4F9D
    }
    c.ecx = 0u;  // 005D4F9B xor ecx, ecx
loc_005D4F9D:
    Push(c, 0x808F5Cu);  // 005D4F9D push 0x808F5C
    Push(c, c.ecx);  // 005D4FA2 push ecx
    c.ecx = R32(c.ecx);  // 005D4FA3 mov ecx, [ecx]
    c.eax = c.esp;  // 005D4FA5 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D4FA7 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005D4FAB mov [eax], ecx
    CallAt(c, 0x0011D930, 0x005D4FB2);  // 005D4FAD call 0x0011D930
    c.esp = c.esp + 0x8u;  // 005D4FB2 add esp, 0x08
    W32(c.esp + 0x14u, c.ebx);  // 005D4FB5 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 005D4FB9 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005D4FBD mov [esp+0x1C], ebx
    Push(c, 0x80B680u);  // 005D4FC1 push 0x80B680
    c.ecx = c.esp + 0x10u;  // 005D4FC6 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebx);  // 005D4FCA mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x005D4FD3);  // 005D4FCE call 0x0011EB50
    Push(c, c.ebx);  // 005D4FD3 push ebx
    c.edx = c.esp + 0x18u;  // 005D4FD4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005D4FD8 push edx
    c.eax = 0x2D36ED4Eu;  // 005D4FD9 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D4FDE push eax
    c.eax = c.esp + 0x18u;  // 005D4FDF lea eax, [esp+0x18]
    Push(c, c.eax);  // 005D4FE3 push eax
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 005D4FE4 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011F5D0, 0x005D4FEE);  // 005D4FE9 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D4FEE add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005D4FF1 lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 005D4FF5 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x005D4FFE);  // 005D4FF9 call 0x0011D640
    c.edi = R32(c.esp + 0x1Cu);  // 005D4FFE mov edi, [esp+0x1C]
loc_005D5002:
    Push(c, c.edi);  // 005D5002 push edi
    CallAt(c, R32(0x92222Cu), 0x005D5009);  // 005D5003 call [0x0092222C]
    Push(c, 0x3u);  // 005D5009 push 0x03
    c.esi = c.eax;  // 005D500B mov esi, eax
    CallAt(c, R32(0x92222Cu), 0x005D5013);  // 005D500D call [0x0092222C]
    c.ecx = 0u;  // 005D5013 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 005D5015 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x2u)) ? 1u : 0u);  // 005D501B setl cl
    c.eax = c.ecx;  // 005D501E mov eax, ecx
    if (c.eax != c.ebx) {  // 005D5022 jz 0x005D506C
        Push(c, 0x7F7E48u);  // 005D5024 push 0x7F7E48
        c.ecx = c.esp + 0x10u;  // 005D5029 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x005D5032);  // 005D502D call 0x0011EB50
        ua = c.esi; ub = R32(c.esp + 0x1Cu);
        W8(c.esp + 0x28u, uint8_t(0x2u));  // 005D5036 mov byte ptr [esp+0x28], 0x02
        if (ua >= ub) {  // 005D503B jb 0x005D504E
            c.eax = c.esi + 0x4u;  // 005D503D lea eax, [esi+0x04]
            Push(c, c.eax);  // 005D5040 push eax
            c.ecx = c.esi + 0x1u;  // 005D5041 lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 005D5044 push ecx
            c.ecx = c.esp + 0x1Cu;  // 005D5045 lea ecx, [esp+0x1C]
            CallAt(c, 0x00015A90, 0x005D504E);  // 005D5049 call 0x00015A90
        }
        c.edx = R32(c.esp + 0x14u);  // 005D504E mov edx, [esp+0x14]
        Push(c, c.ebx);  // 005D5052 push ebx
        Push(c, c.ebx);  // 005D5053 push ebx
        c.eax = c.edx + c.esi * 4;  // 005D5054 lea eax, [edx+esi*4]
        c.eax = R32(c.eax);  // 005D5057 mov eax, [eax]
        Push(c, c.ebx);  // 005D5059 push ebx
        c.ecx = c.esp + 0x18u;  // 005D505A lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 005D505E push ecx
        Push(c, c.eax);  // 005D505F push eax
        CallAt(c, R32(0x9221DCu), 0x005D5066);  // 005D5060 call [0x009221DC]
        c.ecx = c.esp + 0x20u;  // 005D5066 lea ecx, [esp+0x20]
        goto loc_005D50B2;  // 005D506A jmp 0x005D50B2
    }
    Push(c, 0x80A530u);  // 005D506C push 0x80A530
    c.ecx = c.esp + 0x14u;  // 005D5071 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D507A);  // 005D5075 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x1Cu);
    W8(c.esp + 0x28u, uint8_t(0x3u));  // 005D507E mov byte ptr [esp+0x28], 0x03
    if (ua >= ub) {  // 005D5083 jb 0x005D5096
        c.eax = c.esi + 0x4u;  // 005D5085 lea eax, [esi+0x04]
        Push(c, c.eax);  // 005D5088 push eax
        c.ecx = c.esi + 0x1u;  // 005D5089 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005D508C push ecx
        c.ecx = c.esp + 0x1Cu;  // 005D508D lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005D5096);  // 005D5091 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x14u);  // 005D5096 mov edx, [esp+0x14]
    Push(c, c.ebx);  // 005D509A push ebx
    Push(c, c.ebx);  // 005D509B push ebx
    c.eax = c.edx + c.esi * 4;  // 005D509C lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 005D509F mov eax, [eax]
    Push(c, c.ebx);  // 005D50A1 push ebx
    c.ecx = c.esp + 0x1Cu;  // 005D50A2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005D50A6 push ecx
    Push(c, c.eax);  // 005D50A7 push eax
    CallAt(c, R32(0x9221DCu), 0x005D50AE);  // 005D50A8 call [0x009221DC]
    c.ecx = c.esp + 0x24u;  // 005D50AE lea ecx, [esp+0x24]
loc_005D50B2:
    c.esp = c.esp + 0x14u;  // 005D50B2 add esp, 0x14
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 005D50B5 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x005D50BE);  // 005D50B9 call 0x0011D640
    Push(c, 0x3FC00000u);  // 005D50BE push 0x3FC00000
    CallAt(c, R32(0x922230u), 0x005D50C9);  // 005D50C3 call [0x00922230]
    FstpF(c, c.esp);  // 005D50C9 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005D50D1);  // 005D50CC call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005D50D1 add esp, 0x04
    goto loc_005D5002;  // 005D50D4 jmp 0x005D5002
}

// BroLvl_gela_DukwGunnerDrone_WaitNotify_5F1CA0 (005F1CA0): the texts tag_gunner, drone_dukw_gunner, script_model, movedone, reached_end_node; calls ScriptString_FromText, BroScr_SpawnDrone, ScriptString_Release, ScrObj_GetString_B18, ScriptString_Equals, ScrWait_NotifyName; the script interface's 0x92261C, 0x9224F4, 0x922928, 0x92216C, 0x922540; an SEH frame (the same code as BroLvl_gela_DukwGunnerDrone_WaitNotify_5F1AC0, 0x005F1AC0, of GELA)
void BroLvl_gela_DukwGunnerDrone_WaitNotify_5F1CA0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005F1CA0 push 0xFFFFFFFF
    Push(c, 0x352225u);  // 005F1CA2 push 0x352225
    c.eax = R32(c.fs_base);  // 005F1CA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F1CAD push eax
    W32(c.fs_base, c.esp);  // 005F1CAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 005F1CB5 sub esp, 0x28
    Push(c, c.ebx);  // 005F1CB8 push ebx
    Push(c, c.esi);  // 005F1CB9 push esi
    Push(c, c.edi);  // 005F1CBA push edi
    Push(c, 0x7FA47Cu);  // 005F1CBB push 0x7FA47C
    c.ecx = c.esp + 0x14u;  // 005F1CC0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F1CC9);  // 005F1CC4 call 0x0011EB50
    c.eax = R32(0x922EC0u);  // 005F1CC9 mov eax, [0x00922EC0]
    Push(c, c.eax);  // 005F1CCE push eax
    Push(c, c.ecx);  // 005F1CCF push ecx
    c.ecx = c.esp;  // 005F1CD0 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 005F1CD2 mov [esp+0x20], esp
    Push(c, 0x80D0A8u);  // 005F1CD6 push 0x80D0A8
    W32(c.esp + 0x48u, 0x0u);  // 005F1CDB mov dword ptr [esp+0x48], 0x00
    CallAt(c, 0x0011EB50, 0x005F1CE8);  // 005F1CE3 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 005F1CE8 movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x4Cu);  // 005F1CF0 mov esi, [esp+0x4C]
    c.ecx = c.esp + 0x18u;  // 005F1CF4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005F1CF8 push ecx
    c.edx = c.esp + 0x28u;  // 005F1CF9 lea edx, [esp+0x28]
    Push(c, c.edx);  // 005F1CFD push edx
    Push(c, c.esi);  // 005F1CFE push esi
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 005F1CFF mov byte ptr [esp+0x50], 0x01
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005F1D04 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005F1D0A movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005F1D10 movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x005F1D1C);  // 005F1D16 call [0x0092261C]
    c.ecx = R32(c.esp + 0x30u);  // 005F1D1C mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 005F1D20 mov edx, [esp+0x34]
    c.eax = c.esp;  // 005F1D24 mov eax, esp
    W32(c.eax, c.ecx);  // 005F1D26 mov [eax], ecx
    c.ecx = R32(c.esp + 0x38u);  // 005F1D28 mov ecx, [esp+0x38]
    W32(c.eax + 0x4u, c.edx);  // 005F1D2C mov [eax+0x04], edx
    c.edx = c.esp + 0x20u;  // 005F1D2F lea edx, [esp+0x20]
    Push(c, c.edx);  // 005F1D33 push edx
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 005F1D34 mov byte ptr [esp+0x54], 0x00
    W32(c.eax + 0x8u, c.ecx);  // 005F1D39 mov [eax+0x08], ecx
    CallAt(c, 0x00169810, 0x005F1D41);  // 005F1D3C call 0x00169810
    c.esp = c.esp + 0x18u;  // 005F1D41 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 005F1D44 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005F1D48 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F1D55);  // 005F1D50 call 0x0011D640
    Push(c, 0x7FA47Cu);  // 005F1D55 push 0x7FA47C
    c.ecx = c.esp + 0x14u;  // 005F1D5A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F1D63);  // 005F1D5E call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005F1D63 xorps xmm0, xmm0
    Push(c, 0x0u);  // 005F1D66 push 0x00
    c.eax = c.esp + 0x20u;  // 005F1D68 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005F1D6C push eax
    c.eax = R32(c.esp + 0x14u);  // 005F1D6D mov eax, [esp+0x14]
    c.ecx = c.esp + 0x30u;  // 005F1D71 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005F1D75 push ecx
    c.edx = c.esp + 0x1Cu;  // 005F1D76 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005F1D7A push edx
    Push(c, c.esi);  // 005F1D7B push esi
    Push(c, c.eax);  // 005F1D7C push eax
    W32(c.esp + 0x54u, 0x2u);  // 005F1D7D mov dword ptr [esp+0x54], 0x02
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005F1D85 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005F1D8B movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005F1D91 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005F1D97 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005F1D9D movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005F1DA3 movss [esp+0x48], xmm0
    CallAt(c, R32(0x9224F4u), 0x005F1DAF);  // 005F1DA9 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005F1DAF add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 005F1DB2 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005F1DB6 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F1DC3);  // 005F1DBE call 0x0011D640
    c.edi = R32(c.esp + 0xCu);  // 005F1DC3 mov edi, [esp+0x0C]
    Push(c, 0x10u);  // 005F1DC7 push 0x10
    CallAt(c, R32(0x922928u), 0x005F1DCF);  // 005F1DC9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F1DCF add esp, 0x04
    if (c.eax != 0) {  // 005F1DD4 jz 0x005F1DEB
        W32(c.eax, 0x7F4A28u);  // 005F1DD6 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x5F0820u);  // 005F1DDC mov dword ptr [eax+0x04], 0x5F0820
        W32(c.eax + 0x8u, c.edi);  // 005F1DE3 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 005F1DE6 mov [eax+0x0C], esi
        goto loc_005F1DED;  // 005F1DE9 jmp 0x005F1DED
    }
    c.eax = 0u;  // 005F1DEB xor eax, eax
loc_005F1DED:
    Push(c, 0x0u);  // 005F1DED push 0x00
    Push(c, c.eax);  // 005F1DEF push eax
    Push(c, c.edi);  // 005F1DF0 push edi
    Push(c, 0x0u);  // 005F1DF1 push 0x00
    Push(c, 0x0u);  // 005F1DF3 push 0x00
    Push(c, 0x0u);  // 005F1DF5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F1DFD);  // 005F1DF7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005F1DFD add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 005F1E00 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005F1E04 push ecx
    c.ecx = c.esp + 0x48u;  // 005F1E05 lea ecx, [esp+0x48]
    CallAt(c, 0x00119D00, 0x005F1E0E);  // 005F1E09 call 0x00119D00
    Push(c, 0x83AB98u);  // 005F1E0E push 0x83AB98
    Push(c, c.eax);  // 005F1E13 push eax
    W32(c.esp + 0x44u, 0x3u);  // 005F1E14 mov dword ptr [esp+0x44], 0x03
    CallAt(c, 0x0011D7C0, 0x005F1E21);  // 005F1E1C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005F1E21 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005F1E24 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005F1E28 mov bl, al
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005F1E2A mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F1E37);  // 005F1E32 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 005F1E39 jz 0x005F1E42
        Push(c, 0x83AC7Cu);  // 005F1E3B push 0x83AC7C
        goto loc_005F1E47;  // 005F1E40 jmp 0x005F1E47
    }
    Push(c, 0x83ABFCu);  // 005F1E42 push 0x83ABFC
loc_005F1E47:
    Push(c, c.ecx);  // 005F1E47 push ecx
    c.eax = c.esp;  // 005F1E48 mov eax, esp
    W32(c.eax, c.esi);  // 005F1E4A mov [eax], esi
    W32(c.esp + 0x20u, c.esp);  // 005F1E4C mov [esp+0x20], esp
    CallAt(c, 0x0011E750, 0x005F1E55);  // 005F1E50 call 0x0011E750
    c.edx = R32(c.esp + 0x14u);  // 005F1E55 mov edx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 005F1E59 add esp, 0x08
    Push(c, c.edx);  // 005F1E5C push edx
    CallAt(c, R32(0x922540u), 0x005F1E63);  // 005F1E5D call [0x00922540]
    c.ecx = R32(c.esp + 0x38u);  // 005F1E63 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 005F1E67 add esp, 0x04
    c.edi = Pop(c);  // 005F1E6A pop edi
    c.esi = Pop(c);  // 005F1E6B pop esi
    W32(c.fs_base, c.ecx);  // 005F1E6C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005F1E73 pop ebx
    c.esp = c.esp + 0x34u;  // 005F1E74 add esp, 0x34
    return Ret(c);  // 005F1E77 ret
}

// BroLvl_gela_WaitLoop_5C10C0 (005C10C0): the texts event6_balc1, movedone; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, ScrWait_NotifyName; the script interface's 0x9221C4, 0x922B20, 0x922524, 0x922268, 0x922794, 0x9227AC; a loop; an SEH frame (the same code as BroLvl_gela_WaitLoop_5C0560, 0x005C0560, of GELA)
void BroLvl_gela_WaitLoop_5C10C0(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 005C10C0 push 0xFFFFFFFF
    Push(c, 0x34F339u);  // 005C10C2 push 0x34F339
    c.eax = R32(c.fs_base);  // 005C10C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C10CD push eax
    W32(c.fs_base, c.esp);  // 005C10CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 005C10D5 sub esp, 0x40
    Push(c, c.esi);  // 005C10D8 push esi
    Push(c, 0x80922Cu);  // 005C10D9 push 0x80922C
    c.ecx = c.esp + 0x8u;  // 005C10DE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C10E7);  // 005C10E2 call 0x0011EB50
    Push(c, 0x0u);  // 005C10E7 push 0x00
    Push(c, 0x0u);  // 005C10E9 push 0x00
    Push(c, 0x0u);  // 005C10EB push 0x00
    c.eax = c.esp + 0x10u;  // 005C10ED lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 005C10F1 push 0xD786B4C
    Push(c, c.eax);  // 005C10F6 push eax
    W32(c.esp + 0x60u, 0x0u);  // 005C10F7 mov dword ptr [esp+0x60], 0x00
    CallAt(c, R32(0x9221C4u), 0x005C1105);  // 005C10FF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005C1105 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005C1108 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005C110C mov esi, eax
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 005C110E mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C111B);  // 005C1116 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 005C111B lea ecx, [esp+0x38]
    Push(c, c.esi);  // 005C111F push esi
    Push(c, c.ecx);  // 005C1120 push ecx
    CallAt(c, R32(0x922B20u), 0x005C1127);  // 005C1121 call [0x00922B20]
    c.edx = R32(c.eax);  // 005C1127 mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 005C1129 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x1Cu, c.edx);  // 005C1131 mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 005C1135 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 005C1138 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 005C113C mov edx, [eax+0x08]
    c.eax = R32(0x921EBCu);  // 005C113F mov eax, [0x00921EBC]
    c.ecx = c.esp + 0x10u;  // 005C1144 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edx);  // 005C1148 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x7F8u);  // 005C114C mov eax, [eax+0x7F8]
    Push(c, c.ecx);  // 005C1152 push ecx
    Push(c, c.eax);  // 005C1153 push eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005C1154 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005C115A movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005C1160 movss [esp+0x20], xmm0
    CallAt(c, R32(0x922524u), 0x005C116C);  // 005C1166 call [0x00922524]
    c.edx = R32(c.esp + 0x18u);  // 005C116C mov edx, [esp+0x18]
    c.eax = R32(c.esp + 0x1Cu);  // 005C1170 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 005C1174 mov ecx, [esp+0x20]
    W32(c.esp + 0x30u, c.edx);  // 005C1178 mov [esp+0x30], edx
    c.edx = c.esp + 0x24u;  // 005C117C lea edx, [esp+0x24]
    W32(c.esp + 0x34u, c.eax);  // 005C1180 mov [esp+0x34], eax
    Push(c, c.edx);  // 005C1184 push edx
    c.eax = c.esp + 0x34u;  // 005C1185 lea eax, [esp+0x34]
    Push(c, c.eax);  // 005C1189 push eax
    W32(c.esp + 0x40u, c.ecx);  // 005C118A mov [esp+0x40], ecx
    CallAt(c, R32(0x922268u), 0x005C1194);  // 005C118E call [0x00922268]
    x87_push(c, double(F(0x83EFCCu)));  // 005C1194 fld [0x0083EFCC]
    c.esp = c.esp + 0x18u;  // 005C119A add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005C119D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005C119F fstp st0
    if (da > db) goto loc_005C1246;  // 005C11A1 jnbe 0x005C1246
    goto loc_005C11B0;  // 005C11A7 jmp 0x005C11B0
loc_005C11B0:
    Push(c, 0x3F800000u);  // 005C11B0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005C11BA);  // 005C11B5 call 0x0011E4F0
    c.ecx = c.esp + 0x3Cu;  // 005C11BA lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 005C11BE push esi
    Push(c, c.ecx);  // 005C11BF push ecx
    CallAt(c, R32(0x922B20u), 0x005C11C6);  // 005C11C0 call [0x00922B20]
    c.edx = R32(c.eax);  // 005C11C6 mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 005C11C8 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x20u, c.edx);  // 005C11D0 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 005C11D4 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 005C11D7 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 005C11DB mov edx, [eax+0x08]
    c.eax = R32(0x921EBCu);  // 005C11DE mov eax, [0x00921EBC]
    c.ecx = c.esp + 0x14u;  // 005C11E3 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.edx);  // 005C11E7 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x7F8u);  // 005C11EB mov eax, [eax+0x7F8]
    Push(c, c.ecx);  // 005C11F1 push ecx
    Push(c, c.eax);  // 005C11F2 push eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005C11F3 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005C11F9 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005C11FF movss [esp+0x24], xmm0
    CallAt(c, R32(0x922524u), 0x005C120B);  // 005C1205 call [0x00922524]
    c.edx = R32(c.esp + 0x1Cu);  // 005C120B mov edx, [esp+0x1C]
    c.eax = R32(c.esp + 0x20u);  // 005C120F mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 005C1213 mov ecx, [esp+0x24]
    W32(c.esp + 0x34u, c.edx);  // 005C1217 mov [esp+0x34], edx
    c.edx = c.esp + 0x28u;  // 005C121B lea edx, [esp+0x28]
    W32(c.esp + 0x38u, c.eax);  // 005C121F mov [esp+0x38], eax
    Push(c, c.edx);  // 005C1223 push edx
    c.eax = c.esp + 0x38u;  // 005C1224 lea eax, [esp+0x38]
    Push(c, c.eax);  // 005C1228 push eax
    W32(c.esp + 0x44u, c.ecx);  // 005C1229 mov [esp+0x44], ecx
    CallAt(c, R32(0x922268u), 0x005C1233);  // 005C122D call [0x00922268]
    x87_push(c, double(F(0x83EFCCu)));  // 005C1233 fld [0x0083EFCC]
    c.esp = c.esp + 0x1Cu;  // 005C1239 add esp, 0x1C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005C123C fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005C123E fstp st0
    if (!(da > db)) goto loc_005C11B0;  // 005C1240 jbe 0x005C11B0
loc_005C1246:
    LoadSS(c, 0, R32(0x809228u));  // 005C1246 movss xmm0, dword ptr [0x00809228]
    Push(c, 0x0u);  // 005C124E push 0x00
    Push(c, 0x3F000000u);  // 005C1250 push 0x3F000000
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005C1255 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x809224u));  // 005C125B movss xmm0, dword ptr [0x00809224]
    Push(c, 0x40400000u);  // 005C1263 push 0x40400000
    c.ecx = c.esp + 0x38u;  // 005C1268 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005C126C push ecx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005C126D movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EF04u));  // 005C1273 movss xmm0, dword ptr [0x0083EF04]
    Push(c, c.esi);  // 005C127B push esi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005C127C movss [esp+0x48], xmm0
    CallAt(c, R32(0x922794u), 0x005C1288);  // 005C1282 call [0x00922794]
    Push(c, 0x0u);  // 005C1288 push 0x00
    Push(c, 0x3DCCCCCDu);  // 005C128A push 0x3DCCCCCD
    Push(c, 0x3FC00000u);  // 005C128F push 0x3FC00000
    Push(c, 0x3FC00000u);  // 005C1294 push 0x3FC00000
    Push(c, c.esi);  // 005C1299 push esi
    CallAt(c, R32(0x9227ACu), 0x005C12A0);  // 005C129A call [0x009227AC]
    c.esp = c.esp + 0x28u;  // 005C12A0 add esp, 0x28
    Push(c, 0x83AC7Cu);  // 005C12A3 push 0x83AC7C
    Push(c, c.ecx);  // 005C12A8 push ecx
    c.eax = c.esp;  // 005C12A9 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005C12AB mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 005C12AF mov [eax], esi
    CallAt(c, 0x0011E750, 0x005C12B6);  // 005C12B1 call 0x0011E750
    c.ecx = R32(c.esp + 0x4Cu);  // 005C12B6 mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x8u;  // 005C12BA add esp, 0x08
    W32(c.fs_base, c.ecx);  // 005C12BD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005C12C4 pop esi
    c.esp = c.esp + 0x4Cu;  // 005C12C5 add esp, 0x4C
    return Ret(c);  // 005C12C8 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005B8870) { decomp::BroLvl_gela_Event10KellyTalk_WaitTill_5B8870(ctx); }
DECOMP_FUNC(005BDFA0) { decomp::BroLvl_gela_DroneGarandFire_WaitNotifyLoop_5BDFA0(ctx); }
DECOMP_FUNC(005BF3E0) { decomp::BroLvl_gela_AttachGrenadeModel_WaitNotify_5BF3E0(ctx); }
DECOMP_FUNC(005C0560) { decomp::BroLvl_gela_WaitLoop_5C0560(ctx); }
DECOMP_FUNC(005C1CF0) { decomp::BroLvl_gela_Event10WallBehind_Wait_5C1CF0(ctx); }
DECOMP_FUNC(005C3CB0) { decomp::BroLvl_gela_Event8EncounterA_2_Wait_5C3CB0(ctx); }
DECOMP_FUNC(005C69F0) { decomp::BroLvl_gela_WaitFramesLoop_5C69F0(ctx); }
DECOMP_FUNC(005CC190) { decomp::BroLvl_gela_SuppressLines_WaitTillLoop_5CC190(ctx); }
DECOMP_FUNC(005CCFA0) { decomp::BroLvl_gela_RunOnLoop_5CCFA0(ctx); }
DECOMP_FUNC(005CEE90) { decomp::BroLvl_gela_RunOnLoop_5CEE90(ctx); }
DECOMP_FUNC(005D0C80) { decomp::BroLvl_gela_BroScr_AnimLoopAtNodeArrayCall_GELA_WaitLoop_5D0C80(ctx); }
DECOMP_FUNC(005D17E0) { decomp::BroLvl_gela_RunOnLoop_5D17E0(ctx); }
DECOMP_FUNC(005D3F70) { decomp::BroLvl_gela_Event9cScene_WaitTill_5D3F70(ctx); }
DECOMP_FUNC(005D9FA0) { decomp::BroLvl_gela_Event3TrenchBPosCheck_WaitOnObjectLoop_5D9FA0(ctx); }
DECOMP_FUNC(005DC640) { decomp::BroLvl_gela_Event8SecondStoryDrones_WaitTillLoop_5DC640(ctx); }
DECOMP_FUNC(005E0420) { decomp::BroLvl_gela_Event4Start_RunOn_5E0420(ctx); }
DECOMP_FUNC(005ED140) { decomp::BroLvl_gela_WaitTillLoop_5ED140(ctx); }
DECOMP_FUNC(005ED700) { decomp::BroLvl_gela_DukwPassenger2_WaitTillLoop_5ED700(ctx); }
DECOMP_FUNC(005EDAC0) { decomp::BroLvl_gela_DukwPassenger4_WaitTillLoop_5EDAC0(ctx); }
DECOMP_FUNC(005EE4F0) { decomp::BroLvl_gela_WaitTill_5EE4F0(ctx); }
DECOMP_FUNC(005F1AC0) { decomp::BroLvl_gela_DukwGunnerDrone_WaitNotify_5F1AC0(ctx); }
DECOMP_FUNC(005D4F70) { decomp::BroLvl_gela_BroScr_AnimLoopAtNodeArrayCall_GELA_WaitLoop_5D4F70(ctx); }
DECOMP_FUNC(005F1CA0) { decomp::BroLvl_gela_DukwGunnerDrone_WaitNotify_5F1CA0(ctx); }
DECOMP_FUNC(005C10C0) { decomp::BroLvl_gela_WaitLoop_5C10C0(ctx); }
