// script / KASSPASS mission section, agent 1 round 74: kasspass level script functions (one per code shape; the functions of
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

// BroLvl_kasserine_pass_Wait_4EEAD0 (004EEAD0): the texts activate get to foxholes objective; calls BroLvl_kasserine_pass_ActivateDestroyTanksObjective, Scr_Wait, Scr_HashName; the script interface's 0x9221A4
void BroLvl_kasserine_pass_Wait_4EEAD0(X86Context& c) {
    Push(c, c.esi);  // 004EEAD0 push esi
    Push(c, c.ecx);  // 004EEAD1 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 004EEAD2 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 004EEAD6 mov eax, esp
    W32(c.eax, c.ecx);  // 004EEAD8 mov [eax], ecx
    CallAt(c, 0x004EE9D0, 0x004EEADF);  // 004EEADA call 0x004EE9D0
    c.esi = 0u;  // 004EEADF xor esi, esi
    Push(c, c.esi);  // 004EEAE1 push esi
    CallAt(c, 0x0011E4F0, 0x004EEAE7);  // 004EEAE2 call 0x0011E4F0
    c.edx = R32(0x921DBCu);  // 004EEAE7 mov edx, [0x00921DBC]
    W32(c.edx + 0x930u, c.esi);  // 004EEAED mov [edx+0x930], esi
    c.eax = R32(0x921DBCu);  // 004EEAF3 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x4u);  // 004EEAF8 mov ecx, [eax+0x04]
    Push(c, 0x342781BDu);  // 004EEAFB push 0x342781BD
    Push(c, c.ecx);  // 004EEB00 push ecx
    CallAt(c, R32(0x9221A4u), 0x004EEB07);  // 004EEB01 call [0x009221A4]
    Push(c, c.esi);  // 004EEB07 push esi
    CallAt(c, 0x0011E4F0, 0x004EEB0D);  // 004EEB08 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EEB0D mov eax, [0x00921DBC]
    c.esp = c.esp + 0x14u;  // 004EEB12 add esp, 0x14
    if (c.eax != c.esi) {  // 004EEB17 jz 0x004EEB1C
        c.esi = c.eax + 0x4u;  // 004EEB19 lea esi, [eax+0x04]
    }
    c.edx = c.esp + 0x8u;  // 004EEB1C lea edx, [esp+0x08]
    Push(c, 0x7FF878u);  // 004EEB20 push 0x7FF878
    Push(c, c.edx);  // 004EEB25 push edx
    CallAt(c, 0x0011D890, 0x004EEB2B);  // 004EEB26 call 0x0011D890
    c.eax = R32(c.eax);  // 004EEB2B mov eax, [eax]
    c.ecx = R32(c.esi);  // 004EEB2D mov ecx, [esi]
    Push(c, c.eax);  // 004EEB2F push eax
    Push(c, c.ecx);  // 004EEB30 push ecx
    CallAt(c, R32(0x9221A4u), 0x004EEB37);  // 004EEB31 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 004EEB37 add esp, 0x10
    c.esi = Pop(c);  // 004EEB3A pop esi
    return Ret(c);  // 004EEB3B ret
}

// BroLvl_kasserine_pass_WaitOnObject_4EF1E0 (004EF1E0): the texts stupid_tank_comm_clip; calls Scr_WaitOnObject, ScriptString_FromText, ScriptString_Release, BroScr_TriggerOff; the script interface's 0x92249C, 0x9221C4; an SEH frame
void BroLvl_kasserine_pass_WaitOnObject_4EF1E0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EF1E0 push 0xFFFFFFFF
    Push(c, 0x3460EAu);  // 004EF1E2 push 0x3460EA
    c.eax = R32(c.fs_base);  // 004EF1E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EF1ED push eax
    W32(c.fs_base, c.esp);  // 004EF1EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004EF1F5 sub esp, 0x08
    Push(c, c.esi);  // 004EF1F8 push esi
    Push(c, 0x0u);  // 004EF1F9 push 0x00
    Push(c, 0x46272000u);  // 004EF1FB push 0x46272000
    Push(c, 0xC5250000u);  // 004EF200 push 0xC5250000
    CallAt(c, R32(0x92249Cu), 0x004EF20B);  // 004EF205 call [0x0092249C]
    Push(c, c.eax);  // 004EF20B push eax
    CallAt(c, 0x0011E780, 0x004EF211);  // 004EF20C call 0x0011E780
    c.esp = c.esp + 0x10u;  // 004EF211 add esp, 0x10
    Push(c, 0x7FFE50u);  // 004EF214 push 0x7FFE50
    c.ecx = c.esp + 0x8u;  // 004EF219 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004EF222);  // 004EF21D call 0x0011EB50
    Push(c, 0x0u);  // 004EF222 push 0x00
    Push(c, 0x0u);  // 004EF224 push 0x00
    Push(c, 0x0u);  // 004EF226 push 0x00
    c.eax = c.esp + 0x10u;  // 004EF228 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004EF22C push 0xD786B4C
    Push(c, c.eax);  // 004EF231 push eax
    W32(c.esp + 0x28u, 0x0u);  // 004EF232 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x004EF240);  // 004EF23A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004EF240 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004EF243 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004EF247 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004EF249 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EF256);  // 004EF251 call 0x0011D640
    Push(c, c.ecx);  // 004EF256 push ecx
    c.eax = c.esp;  // 004EF257 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004EF259 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 004EF25D mov [eax], esi
    CallAt(c, 0x0019B830, 0x004EF264);  // 004EF25F call 0x0019B830
    c.ecx = R32(c.esp + 0x10u);  // 004EF264 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 004EF268 add esp, 0x04
    W32(c.fs_base, c.ecx);  // 004EF26B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004EF272 pop esi
    c.esp = c.esp + 0x14u;  // 004EF273 add esp, 0x14
    return Ret(c);  // 004EF276 ret
}

// BroLvl_kasserine_pass_RunOnLoop_4EFD00 (004EFD00): a piece of FUN_004efb30 (+0x1D0); calls Mission_WaitForMessage; the script interface's 0x92222C, 0x9225E4; a loop; no return of its own (runs on or jumps on)
void BroLvl_kasserine_pass_RunOnLoop_4EFD00(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 004EFD00 mov eax, [esp+0x08]
    ua = c.eax; ub = 0x2CD39B10u;
    Push(c, c.ebx);  // 004EFD09 push ebx
    Push(c, c.ebp);  // 004EFD0A push ebp
    Push(c, c.esi);  // 004EFD0B push esi
    Push(c, c.edi);  // 004EFD0C push edi
    if (ua == ub) {  // 004EFD0D jnz 0x004EFD17
        c.edi = R32(0x8C8804u);  // 004EFD0F mov edi, [0x008C8804]
        goto loc_004EFD2A;  // 004EFD15 jmp 0x004EFD2A
    }
    ua = c.eax; ub = 0x2CD39B17u;
    c.edi = R32(0x8C8810u);  // 004EFD1C mov edi, [0x008C8810]
    if (ua == ub) goto loc_004EFD2A;  // 004EFD22 jz 0x004EFD2A
    c.edi = R32(0x8C87ECu);  // 004EFD24 mov edi, [0x008C87EC]
loc_004EFD2A:
    c.esi = R32(c.esp + 0x14u);  // 004EFD2A mov esi, [esp+0x14]
    c.ebx = 0x199A4u;  // 004EFD2E mov ebx, 0x199A4
    c.ebp = 0xB7F3F874u;  // 004EFD33 mov ebp, 0xB7F3F874
loc_004EFD38:
    if (c.eax != 0x2CD39B16u) goto loc_004EFD5B;  // 004EFD3D jnz 0x004EFD5B
    Push(c, 0x64u);  // 004EFD3F push 0x64
    CallAt(c, R32(0x92222Cu), 0x004EFD47);  // 004EFD41 call [0x0092222C]
    c.edi = R32(0x8C87F8u);  // 004EFD47 mov edi, [0x008C87F8]
    c.esp = c.esp + 0x4u;  // 004EFD4D add esp, 0x04
    if (int32_t(c.eax) < int32_t(0x19u)) goto loc_004EFD5B;  // 004EFD53 jl 0x004EFD5B
    c.edi = R32(0x8C87ECu);  // 004EFD55 mov edi, [0x008C87EC]
loc_004EFD5B:
    c.eax = R32(0x8C881Cu);  // 004EFD5B mov eax, [0x008C881C]
    Push(c, 0x1u);  // 004EFD60 push 0x01
    Push(c, 0x3F800000u);  // 004EFD62 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 004EFD67 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 004EFD6C push 0x3F800000
    Push(c, c.eax);  // 004EFD71 push eax
    Push(c, c.edi);  // 004EFD72 push edi
    Push(c, 0xB7F3F874u);  // 004EFD73 push 0xB7F3F874
    Push(c, c.esi);  // 004EFD78 push esi
    CallAt(c, R32(0x9225E4u), 0x004EFD7F);  // 004EFD79 call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 004EFD7F add esp, 0x20
    Push(c, c.ebx);  // 004EFD82 push ebx
    Push(c, c.ebp);  // 004EFD83 push ebp
    Push(c, c.ecx);  // 004EFD84 push ecx
    c.eax = c.esp;  // 004EFD85 mov eax, esp
    W32(c.eax, c.esi);  // 004EFD87 mov [eax], esi
    CallAt(c, 0x00135630, 0x004EFD8E);  // 004EFD89 call 0x00135630
    c.eax = R32(c.esp + 0x24u);  // 004EFD8E mov eax, [esp+0x24]
    c.esp = c.esp + 0xCu;  // 004EFD92 add esp, 0x0C
    goto loc_004EFD38;  // 004EFD95 jmp 0x004EFD38
}

// BroLvl_kasserine_pass_WaitTill_4F10D0 (004F10D0): the texts smk_thick_plume_medium_black_a; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release; the script interface's 0x922188, 0x9221DC; an SEH frame
void BroLvl_kasserine_pass_WaitTill_4F10D0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F10D0 push 0xFFFFFFFF
    Push(c, 0x346302u);  // 004F10D2 push 0x346302
    c.eax = R32(c.fs_base);  // 004F10D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F10DD push eax
    W32(c.fs_base, c.esp);  // 004F10DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004F10E5 push ecx
    Push(c, c.esi);  // 004F10E6 push esi
    c.esi = R32(c.esp + 0x18u);  // 004F10E7 mov esi, [esp+0x18]
    Push(c, 0x485DE552u);  // 004F10EB push 0x485DE552
    Push(c, c.esi);  // 004F10F0 push esi
    CallAt(c, R32(0x922188u), 0x004F10F7);  // 004F10F1 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004F10F7 add esp, 0x08
    c.eax = 0xCE270885u;  // 004F10FA mov eax, 0xCE270885
    Push(c, c.eax);  // 004F10FF push eax
    Push(c, c.ecx);  // 004F1100 push ecx
    c.eax = c.esp;  // 004F1101 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F1103 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 004F1107 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F110E);  // 004F1109 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F110E add esp, 0x08
    Push(c, 0x7FFDD0u);  // 004F1111 push 0x7FFDD0
    c.ecx = c.esp + 0x1Cu;  // 004F1116 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004F111F);  // 004F111A call 0x0011EB50
    Push(c, 0x0u);  // 004F111F push 0x00
    Push(c, 0x0u);  // 004F1121 push 0x00
    Push(c, 0x0u);  // 004F1123 push 0x00
    c.eax = c.esp + 0x24u;  // 004F1125 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F1129 push eax
    Push(c, c.esi);  // 004F112A push esi
    W32(c.esp + 0x24u, 0x0u);  // 004F112B mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221DCu), 0x004F1139);  // 004F1133 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004F1139 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004F113C lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004F1140 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F114D);  // 004F1148 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 004F114D mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 004F1151 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004F1158 pop esi
    c.esp = c.esp + 0x10u;  // 004F1159 add esp, 0x10
    return Ret(c);  // 004F115C ret
}

// BroLvl_kasserine_pass_WaitTillLoop_4F2470 (004F2470): a piece of FUN_004f23f0 (+0x80); calls Scr_WaitTill; the script interface's 0x922188, 0x922BA0, 0x922B20, 0x9224C0; a loop; no return of its own (runs on or jumps on)
void BroLvl_kasserine_pass_WaitTillLoop_4F2470(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 004F2470 mov eax, [esp+0x0C]
    c.esp = c.esp - 0x30u;  // 004F2474 sub esp, 0x30
    Push(c, c.ebx);  // 004F2477 push ebx
    Push(c, c.esi);  // 004F2478 push esi
    c.esi = R32(c.esp + 0x3Cu);  // 004F2479 mov esi, [esp+0x3C]
    Push(c, c.edi);  // 004F247D push edi
    Push(c, c.eax);  // 004F247E push eax
    Push(c, c.esi);  // 004F247F push esi
    CallAt(c, R32(0x922188u), 0x004F2486);  // 004F2480 call [0x00922188]
    c.ebx = R32(c.esp + 0x4Cu);  // 004F2486 mov ebx, [esp+0x4C]
    c.edi = 0x73531462u;  // 004F248A mov edi, 0x73531462
loc_004F248F:
    c.esp = c.esp + 0x8u;  // 004F248F add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 004F2492 lea ecx, [esp+0x24]
    Push(c, c.esi);  // 004F2496 push esi
    Push(c, c.ecx);  // 004F2497 push ecx
    CallAt(c, R32(0x922BA0u), 0x004F249E);  // 004F2498 call [0x00922BA0]
    c.edx = R32(c.eax);  // 004F249E mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 004F24A0 mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 004F24A4 mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 004F24A7 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 004F24AB mov edx, [eax+0x08]
    c.eax = c.esp + 0x38u;  // 004F24AE lea eax, [esp+0x38]
    Push(c, c.esi);  // 004F24B2 push esi
    Push(c, c.eax);  // 004F24B3 push eax
    W32(c.esp + 0x24u, c.edx);  // 004F24B4 mov [esp+0x24], edx
    CallAt(c, R32(0x922B20u), 0x004F24BE);  // 004F24B8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004F24BE mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 004F24C0 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 004F24C4 mov edx, [eax+0x04]
    Push(c, c.ebx);  // 004F24C7 push ebx
    W32(c.esp + 0x30u, c.edx);  // 004F24C8 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 004F24CC mov eax, [eax+0x08]
    c.ecx = c.esp + 0x20u;  // 004F24CF lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004F24D3 push ecx
    c.edx = c.esp + 0x30u;  // 004F24D4 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004F24D8 push edx
    Push(c, 0x73531462u);  // 004F24D9 push 0x73531462
    Push(c, c.esi);  // 004F24DE push esi
    W32(c.esp + 0x44u, c.eax);  // 004F24DF mov [esp+0x44], eax
    CallAt(c, R32(0x9224C0u), 0x004F24E9);  // 004F24E3 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 004F24E9 add esp, 0x24
    Push(c, c.edi);  // 004F24EC push edi
    Push(c, c.ecx);  // 004F24ED push ecx
    c.eax = c.esp;  // 004F24EE mov eax, esp
    W32(c.eax, c.esi);  // 004F24F0 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F24F7);  // 004F24F2 call 0x0011E570
    goto loc_004F248F;  // 004F24F7 jmp 0x004F248F
}

// BroLvl_kasserine_pass_HowitzerShell_WaitTill_4F2900 (004F2900): a piece of BroLvl_kasserine_pass_HowitzerShell (+0x2D0); calls Scr_WaitTill, Scr_WaitTillTimeout; the script interface's 0x9221A4
void BroLvl_kasserine_pass_HowitzerShell_WaitTill_4F2900(X86Context& c) {
    c.eax = 0x485DE552u;  // 004F2900 mov eax, 0x485DE552
    Push(c, c.eax);  // 004F2905 push eax
    Push(c, c.ecx);  // 004F2906 push ecx
    c.ecx = R32(0x921DBCu);  // 004F2907 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x898u);  // 004F290D mov edx, [ecx+0x898]
    c.eax = c.esp;  // 004F2913 mov eax, esp
    W32(c.eax, c.edx);  // 004F2915 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F291C);  // 004F2917 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F291C add esp, 0x08
    c.eax = 0x32304Cu;  // 004F291F mov eax, 0x32304C
    Push(c, 0x3F800000u);  // 004F2924 push 0x3F800000
    Push(c, c.eax);  // 004F2929 push eax
    Push(c, c.ecx);  // 004F292A push ecx
    c.ecx = R32(0x921DBCu);  // 004F292B mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x840u);  // 004F2931 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 004F2937 mov eax, esp
    W32(c.eax, c.edx);  // 004F2939 mov [eax], edx
    CallAt(c, 0x0011E5E0, 0x004F2940);  // 004F293B call 0x0011E5E0
    c.esp = c.esp + 0xCu;  // 004F2940 add esp, 0x0C
    c.eax = 0x32304Cu;  // 004F2943 mov eax, 0x32304C
    Push(c, 0x3F800000u);  // 004F2948 push 0x3F800000
    Push(c, c.eax);  // 004F294D push eax
    Push(c, c.ecx);  // 004F294E push ecx
    c.ecx = R32(0x921DBCu);  // 004F294F mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 004F2955 mov edx, [ecx+0x974]
    c.eax = c.esp;  // 004F295B mov eax, esp
    W32(c.eax, c.edx);  // 004F295D mov [eax], edx
    CallAt(c, 0x0011E5E0, 0x004F2964);  // 004F295F call 0x0011E5E0
    c.eax = R32(0x921DBCu);  // 004F2964 mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 004F2969 add esp, 0x0C
    if (c.eax != 0) {  // 004F296E jz 0x004F2985
        c.eax = c.eax + 0x4u;  // 004F2970 add eax, 0x04
        c.eax = R32(c.eax);  // 004F2973 mov eax, [eax]
        Push(c, 0x39333578u);  // 004F2975 push 0x39333578
        Push(c, c.eax);  // 004F297A push eax
        CallAt(c, R32(0x9221A4u), 0x004F2981);  // 004F297B call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 004F2981 add esp, 0x08
        return Ret(c);  // 004F2984 ret
    }
    c.eax = 0u;  // 004F2985 xor eax, eax
    c.eax = R32(c.eax);  // 004F2987 mov eax, [eax]
    Push(c, 0x39333578u);  // 004F2989 push 0x39333578
    Push(c, c.eax);  // 004F298E push eax
    CallAt(c, R32(0x9221A4u), 0x004F2995);  // 004F298F call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004F2995 add esp, 0x08
    return Ret(c);  // 004F2998 ret
}

// BroLvl_kasserine_pass_Wait_4F41C0 (004F41C0): a piece of FUN_004f4090 (+0x130); calls Scr_StartThread_ent_f_b_PROLOGUE, Scr_Wait; the script interface's 0x92282C, 0x922830, 0x92250C, 0x922540
void BroLvl_kasserine_pass_Wait_4F41C0(X86Context& c) {
    Push(c, c.ecx);  // 004F41C0 push ecx
    c.eax = R32(0x921DD0u);  // 004F41C1 mov eax, [0x00921DD0]
    Push(c, 0x1u);  // 004F41C6 push 0x01
    Push(c, c.eax);  // 004F41C8 push eax
    CallAt(c, R32(0x92282Cu), 0x004F41CF);  // 004F41C9 call [0x0092282C]
    c.ecx = R32(0x921DD0u);  // 004F41CF mov ecx, [0x00921DD0]
    Push(c, 0x1u);  // 004F41D5 push 0x01
    Push(c, c.ecx);  // 004F41D7 push ecx
    CallAt(c, R32(0x922830u), 0x004F41DE);  // 004F41D8 call [0x00922830]
    c.eax = R32(0x921DBCu);  // 004F41DE mov eax, [0x00921DBC]
    c.esp = c.esp + 0x10u;  // 004F41E3 add esp, 0x10
    if (c.eax != 0) {  // 004F41E8 jz 0x004F41EF
        c.eax = c.eax + 0x4u;  // 004F41EA add eax, 0x04
        goto loc_004F41F1;  // 004F41ED jmp 0x004F41F1
    }
    c.eax = 0u;  // 004F41EF xor eax, eax
loc_004F41F1:
    c.edx = c.esp + 0x3u;  // 004F41F1 lea edx, [esp+0x03]
    Push(c, c.edx);  // 004F41F5 push edx
    c.edx = R32(c.eax);  // 004F41F6 mov edx, [eax]
    c.ecx = c.esp + 0x10u;  // 004F41F8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004F41FC push ecx
    Push(c, c.ecx);  // 004F41FD push ecx
    c.ecx = c.esp;  // 004F41FE mov ecx, esp
    Push(c, 0x148CE0u);  // 004F4200 push 0x148CE0
    Push(c, 0x0u);  // 004F4205 push 0x00
    Push(c, 0x0u);  // 004F4207 push 0x00
    Push(c, 0x0u);  // 004F4209 push 0x00
    Push(c, 0x0u);  // 004F420B push 0x00
    W8(c.esp + 0x23u, uint8_t(0x0u));  // 004F420D mov byte ptr [esp+0x23], 0x00
    W32(c.ecx, c.edx);  // 004F4212 mov [ecx], edx
    CallAt(c, 0x0045B590, 0x004F4219);  // 004F4214 call 0x0045B590
    c.eax = R32(c.esp + 0x2Cu);  // 004F4219 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 004F421D push eax
    CallAt(c, 0x0011E4F0, 0x004F4223);  // 004F421E call 0x0011E4F0
    c.ecx = R32(0x921DD0u);  // 004F4223 mov ecx, [0x00921DD0]
    Push(c, c.ecx);  // 004F4229 push ecx
    CallAt(c, R32(0x92250Cu), 0x004F4230);  // 004F422A call [0x0092250C]
    c.edx = R32(0x921DBCu);  // 004F4230 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x9C4u);  // 004F4236 mov eax, [edx+0x9C4]
    Push(c, c.eax);  // 004F423C push eax
    CallAt(c, R32(0x922540u), 0x004F4243);  // 004F423D call [0x00922540]
    c.esp = c.esp + 0x30u;  // 004F4243 add esp, 0x30
    return Ret(c);  // 004F4246 ret
}

// BroLvl_kasserine_pass_RunOn_4F4850 (004F4850): the texts targetname; calls ScriptString_FromText, ScriptString_Release, FUN_004f4730; the script interface's 0x9221CC; an SEH frame
void BroLvl_kasserine_pass_RunOn_4F4850(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F4850 push 0xFFFFFFFF
    Push(c, 0x34653Eu);  // 004F4852 push 0x34653E
    c.eax = R32(c.fs_base);  // 004F4857 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F485D push eax
    W32(c.fs_base, c.esp);  // 004F485E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004F4865 sub esp, 0x08
    Push(c, c.esi);  // 004F4868 push esi
    Push(c, 0x82DDA8u);  // 004F4869 push 0x82DDA8
    c.ecx = c.esp + 0x8u;  // 004F486E lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0x0u);  // 004F4872 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011EB50, 0x004F487F);  // 004F487A call 0x0011EB50
    Push(c, 0x0u);  // 004F487F push 0x00
    Push(c, 0x0u);  // 004F4881 push 0x00
    c.eax = c.esp + 0xCu;  // 004F4883 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004F4887 push eax
    c.ecx = c.esp + 0x2Cu;  // 004F4888 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004F488C push ecx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 004F488D mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9221CCu), 0x004F4898);  // 004F4892 call [0x009221CC]
    c.esi = c.eax;  // 004F4898 mov esi, eax
    c.esp = c.esp + 0x10u;  // 004F489A add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 004F48A0 jnz 0x004F48A4
        c.esi = 0u;  // 004F48A2 xor esi, esi
    }
    c.ecx = c.esp + 0x4u;  // 004F48A4 lea ecx, [esp+0x04]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 004F48A8 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x004F48B2);  // 004F48AD call 0x0011D640
    if (c.esi == 0) goto loc_004F48D1;  // 004F48B4 jz 0x004F48D1
    if (c.esi == 0xFFFFFFFFu) goto loc_004F48D1;  // 004F48B9 jz 0x004F48D1
    c.edx = R32(c.esp + 0x1Cu);  // 004F48BB mov edx, [esp+0x1C]
    Push(c, c.esi);  // 004F48BF push esi
    Push(c, c.ecx);  // 004F48C0 push ecx
    c.eax = c.esp;  // 004F48C1 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004F48C3 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 004F48C7 mov [eax], edx
    CallAt(c, 0x004F4730, 0x004F48CE);  // 004F48C9 call 0x004F4730
    c.esp = c.esp + 0x8u;  // 004F48CE add esp, 0x08
loc_004F48D1:
    c.ecx = c.esp + 0x20u;  // 004F48D1 lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004F48D5 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F48E2);  // 004F48DD call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004F48E2 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 004F48E6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004F48ED pop esi
    c.esp = c.esp + 0x14u;  // 004F48EE add esp, 0x14
    return Ret(c);  // 004F48F1 ret
}

// BroLvl_kasserine_pass_WaitLoop_4F58EA (004F58EA): a piece of FUN_004f5460 (+0x48A); the texts KPA_E02L02a_DEN_Wevegotem; calls Scr_Wait, ScriptString_FromText, BroLvl_kasserine_pass_PlayDialogWithNotify; the script interface's 0x922230; a loop
void BroLvl_kasserine_pass_WaitLoop_4F58EA(X86Context& c) {
    c.ebx = c.ebx;  // 004F58EA lea ebx, [ebx]
loc_004F58F0:
    Push(c, 0x3F800000u);  // 004F58F0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004F58FA);  // 004F58F5 call 0x0011E4F0
    c.edx = R32(0x921DBCu);  // 004F58FA mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x930u);  // 004F5900 mov eax, [edx+0x930]
    c.ecx = 0u;  // 004F5906 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 004F5908 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004F590D setnle cl
    c.eax = c.ecx;  // 004F5910 mov eax, ecx
    if (c.eax != 0) goto loc_004F58F0;  // 004F5914 jnz 0x004F58F0
    Push(c, 0x40400000u);  // 004F5916 push 0x40400000
    CallAt(c, R32(0x922230u), 0x004F5921);  // 004F591B call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F5921 fadd [0x0083EB20]
    FstpF(c, c.esp);  // 004F5927 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004F592F);  // 004F592A call 0x0011E4F0
    W32(c.esp + 0x4u, c.esp);  // 004F592F mov [esp+0x04], esp
    c.eax = c.esp;  // 004F5933 mov eax, esp
    Push(c, c.ecx);  // 004F5935 push ecx
    c.ecx = c.esp;  // 004F5936 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004F5938 mov [esp+0x08], esp
    Push(c, 0x800324u);  // 004F593C push 0x800324
    W8(c.eax, uint8_t(0x0u));  // 004F5941 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004F5949);  // 004F5944 call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 004F5949 mov edx, [0x00921DBC]
    Push(c, c.ecx);  // 004F594F push ecx
    c.ecx = R32(c.edx + 0x974u);  // 004F5950 mov ecx, [edx+0x974]
    c.eax = c.esp;  // 004F5956 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F5958 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004F595C mov [eax], ecx
    CallAt(c, 0x004F4900, 0x004F5963);  // 004F595E call 0x004F4900
    c.esp = c.esp + 0x10u;  // 004F5963 add esp, 0x10
    return Ret(c);  // 004F5966 ret
}

// BroLvl_kasserine_pass_WaitTillLoop_4F5A00 (004F5A00): the texts Turret used by player, Turret used by AI; calls Scr_WaitTill, ScrCall_SendGameMessageBoldCStr_KASSPASS; the script interface's 0x9221C4, 0x922588; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_kasserine_pass_WaitTillLoop_4F5A00(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F5A00 push 0xFFFFFFFF
    Push(c, 0x34663Du);  // 004F5A02 push 0x34663D
    c.eax = R32(c.fs_base);  // 004F5A07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F5A0D push eax
    W32(c.fs_base, c.esp);  // 004F5A0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004F5A15 push ecx
    Push(c, c.esi);  // 004F5A16 push esi
    Push(c, c.edi);  // 004F5A17 push edi
    Push(c, 0x0u);  // 004F5A18 push 0x00
    Push(c, 0x0u);  // 004F5A1A push 0x00
    Push(c, 0x0u);  // 004F5A1C push 0x00
    c.eax = c.esp + 0x28u;  // 004F5A1E lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 004F5A22 push 0xD786B4C
    Push(c, c.eax);  // 004F5A27 push eax
    W32(c.esp + 0x28u, 0x0u);  // 004F5A28 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x004F5A36);  // 004F5A30 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F5A36 add esp, 0x14
    c.esi = c.eax;  // 004F5A39 mov esi, eax
    c.edi = 0x2B740DD3u;  // 004F5A3B mov edi, 0x2B740DD3
loc_004F5A40:
    Push(c, c.edi);  // 004F5A40 push edi
    Push(c, c.ecx);  // 004F5A41 push ecx
    c.eax = c.esp;  // 004F5A42 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004F5A44 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 004F5A48 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F5A4F);  // 004F5A4A call 0x0011E570
    Push(c, c.esi);  // 004F5A4F push esi
    CallAt(c, R32(0x922588u), 0x004F5A56);  // 004F5A50 call [0x00922588]
    c.ecx = R32(0x921DD0u);  // 004F5A56 mov ecx, [0x00921DD0]
    c.esp = c.esp + 0xCu;  // 004F5A5C add esp, 0x0C
    if (c.eax == c.ecx) {  // 004F5A61 jnz 0x004F5A72
        Push(c, 0x8003D8u);  // 004F5A63 push 0x8003D8
        CallAt(c, 0x0052CD50, 0x004F5A6D);  // 004F5A68 call 0x0052CD50
        c.esp = c.esp + 0x4u;  // 004F5A6D add esp, 0x04
        goto loc_004F5A40;  // 004F5A70 jmp 0x004F5A40
    }
    Push(c, 0x8003C4u);  // 004F5A72 push 0x8003C4
    CallAt(c, 0x0052CD50, 0x004F5A7C);  // 004F5A77 call 0x0052CD50
    c.esp = c.esp + 0x4u;  // 004F5A7C add esp, 0x04
    goto loc_004F5A40;  // 004F5A7F jmp 0x004F5A40
}

// BroLvl_kasserine_pass_Wait_4F5B50 (004F5B50): the texts KPA_ADDL19_DEN_KrautMachi; calls Scr_Wait, ScriptString_FromText, Scr_StartThread_ent_str_f_KASSPASS, ScriptString_Release; an SEH frame
void BroLvl_kasserine_pass_Wait_4F5B50(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F5B50 push 0xFFFFFFFF
    Push(c, 0x346661u);  // 004F5B52 push 0x346661
    c.eax = R32(c.fs_base);  // 004F5B57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F5B5D push eax
    W32(c.fs_base, c.esp);  // 004F5B5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004F5B65 sub esp, 0x0C
    Push(c, 0x40A00000u);  // 004F5B68 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004F5B72);  // 004F5B6D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004F5B72 add esp, 0x04
    Push(c, 0x800414u);  // 004F5B75 push 0x800414
    c.ecx = c.esp + 0x8u;  // 004F5B7A lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004F5B83);  // 004F5B7E call 0x0011EB50
    c.ecx = 0u;  // 004F5B83 xor ecx, ecx
    c.edx = c.esp + 0x3u;  // 004F5B85 lea edx, [esp+0x03]
    Push(c, c.edx);  // 004F5B89 push edx
    c.edx = R32(0x921DBCu);  // 004F5B8A mov edx, [0x00921DBC]
    c.edx = R32(c.edx + 0x974u);  // 004F5B90 mov edx, [edx+0x974]
    Push(c, c.eax);  // 004F5B96 push eax
    Push(c, c.ecx);  // 004F5B97 push ecx
    c.eax = c.esp;  // 004F5B98 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004F5B9A mov [esp+0x14], esp
    Push(c, 0x4F4900u);  // 004F5B9E push 0x4F4900
    Push(c, c.ecx);  // 004F5BA3 push ecx
    Push(c, c.ecx);  // 004F5BA4 push ecx
    Push(c, c.ecx);  // 004F5BA5 push ecx
    Push(c, c.ecx);  // 004F5BA6 push ecx
    W32(c.esp + 0x34u, c.ecx);  // 004F5BA7 mov [esp+0x34], ecx
    W8(c.esp + 0x23u, uint8_t((c.ecx & 0xFF)));  // 004F5BAB mov byte ptr [esp+0x23], cl
    W32(c.eax, c.edx);  // 004F5BAF mov [eax], edx
    CallAt(c, 0x0052CDC0, 0x004F5BB6);  // 004F5BB1 call 0x0052CDC0
    c.esp = c.esp + 0x20u;  // 004F5BB6 add esp, 0x20
    c.ecx = c.esp + 0x4u;  // 004F5BB9 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004F5BBD mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F5BCA);  // 004F5BC5 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004F5BCA mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 004F5BCE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 004F5BD5 add esp, 0x18
    return Ret(c);  // 004F5BD8 ret
}

// BroLvl_kasserine_pass_Wait_4FBBF0 (004FBBF0): a piece of FUN_004fbb80 (+0x70); the texts BAN_DEN_DoIhavetodoever, BAN_DEN_Yallbettergimme; calls Scr_Wait, ScriptString_FromText, BroLvl_kasserine_pass_RunOn_4FBB80; the script interface's 0x922188, 0x922234
void BroLvl_kasserine_pass_Wait_4FBBF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 004FBBF0 push ecx
    c.eax = R32(0x921DBCu);  // 004FBBF1 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004FBBF8 jz 0x004FBBFF
        c.eax = c.eax + 0x4u;  // 004FBBFA add eax, 0x04
        goto loc_004FBC01;  // 004FBBFD jmp 0x004FBC01
    }
    c.eax = 0u;  // 004FBBFF xor eax, eax
loc_004FBC01:
    c.eax = R32(c.eax);  // 004FBC01 mov eax, [eax]
    Push(c, 0x79498CBEu);  // 004FBC03 push 0x79498CBE
    Push(c, c.eax);  // 004FBC08 push eax
    CallAt(c, R32(0x922188u), 0x004FBC0F);  // 004FBC09 call [0x00922188]
    Push(c, 0x28u);  // 004FBC0F push 0x28
    Push(c, 0x14u);  // 004FBC11 push 0x14
    CallAt(c, R32(0x922234u), 0x004FBC19);  // 004FBC13 call [0x00922234]
    c.esp = c.esp + 0xCu;  // 004FBC19 add esp, 0x0C
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004FBC1C cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 004FBC20 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x004FBC2A);  // 004FBC25 call 0x0011E4F0
    Push(c, 0x64u);  // 004FBC2A push 0x64
    Push(c, 0x0u);  // 004FBC2C push 0x00
    CallAt(c, R32(0x922234u), 0x004FBC34);  // 004FBC2E call [0x00922234]
    c.esp = c.esp + 0xCu;  // 004FBC34 add esp, 0x0C
    ua = c.eax; ub = 0x32u;
    Push(c, c.ecx);  // 004FBC3A push ecx
    W32(c.esp + 0x4u, c.esp);  // 004FBC3B mov [esp+0x04], esp
    c.ecx = c.esp;  // 004FBC3F mov ecx, esp
    if (int32_t(ua) > int32_t(ub)) {  // 004FBC41 jle 0x004FBC4A
        Push(c, 0x80083Cu);  // 004FBC43 push 0x80083C
        goto loc_004FBC4F;  // 004FBC48 jmp 0x004FBC4F
    }
    Push(c, 0x800824u);  // 004FBC4A push 0x800824
loc_004FBC4F:
    CallAt(c, 0x0011EB50, 0x004FBC54);  // 004FBC4F call 0x0011EB50
    Push(c, c.ecx);  // 004FBC54 push ecx
    c.ecx = R32(0x921DBCu);  // 004FBC55 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 004FBC5B mov edx, [ecx+0x974]
    c.eax = c.esp;  // 004FBC61 mov eax, esp
    W32(c.eax, c.edx);  // 004FBC63 mov [eax], edx
    W32(c.esp + 0x8u, c.esp);  // 004FBC65 mov [esp+0x08], esp
    CallAt(c, 0x004FBB80, 0x004FBC6E);  // 004FBC69 call 0x004FBB80
    c.esp = c.esp + 0x8u;  // 004FBC6E add esp, 0x08
    c.ecx = Pop(c);  // 004FBC71 pop ecx
    return Ret(c);  // 004FBC72 ret
}

// BroLvl_kasserine_pass_WaitLoop_502F80 (00502F80): the texts death; calls Scr_EndOnString, FUN_004f95e0, Scr_Wait; the script interface's 0x922230; a loop; no return of its own (runs on or jumps on)
void BroLvl_kasserine_pass_WaitLoop_502F80(X86Context& c) {
    Push(c, c.esi);  // 00502F80 push esi
    c.esi = R32(c.esp + 0x8u);  // 00502F81 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00502F85 push edi
    Push(c, 0x831F60u);  // 00502F86 push 0x831F60
    Push(c, c.ecx);  // 00502F8B push ecx
    c.eax = c.esp;  // 00502F8C mov eax, esp
    W32(c.eax, c.esi);  // 00502F8E mov [eax], esi
    CallAt(c, 0x0011D930, 0x00502F95);  // 00502F90 call 0x0011D930
    c.edi = R32(0x921DD0u);  // 00502F95 mov edi, [0x00921DD0]
    c.esp = c.esp + 0x8u;  // 00502F9B add esp, 0x08
    c.edi = c.edi;  // 00502F9E mov edi, edi
loc_00502FA0:
    LoadSS(c, 0, R32(0x83EB90u));  // 00502FA0 movss xmm0, dword ptr [0x0083EB90]
    Push(c, c.ecx);  // 00502FA8 push ecx
    c.eax = c.esp;  // 00502FA9 mov eax, esp
    W32(c.eax, 0x3u);  // 00502FAB mov dword ptr [eax], 0x03
    Push(c, c.ecx);  // 00502FB1 push ecx
    c.eax = c.esp;  // 00502FB2 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00502FB4 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 00502FB7 push ecx
    c.eax = c.esp;  // 00502FB8 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00502FBA movss [eax], xmm0
    Push(c, c.ecx);  // 00502FBE push ecx
    c.eax = c.esp;  // 00502FBF mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00502FC1 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 00502FC4 push ecx
    c.eax = c.esp;  // 00502FC5 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00502FC7 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 00502FCA push ecx
    c.eax = c.esp;  // 00502FCB mov eax, esp
    W32(c.eax, c.edi);  // 00502FCD mov [eax], edi
    Push(c, c.ecx);  // 00502FCF push ecx
    c.eax = c.esp;  // 00502FD0 mov eax, esp
    W32(c.eax, c.esi);  // 00502FD2 mov [eax], esi
    CallAt(c, 0x004F95E0, 0x00502FD9);  // 00502FD4 call 0x004F95E0
    Push(c, 0x40800000u);  // 00502FD9 push 0x40800000
    CallAt(c, R32(0x922230u), 0x00502FE4);  // 00502FDE call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00502FE4 fadd [0x0083EC9C]
    c.esp = c.esp + 0x1Cu;  // 00502FEA add esp, 0x1C
    FstpF(c, c.esp);  // 00502FED fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00502FF5);  // 00502FF0 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00502FF5 add esp, 0x04
    goto loc_00502FA0;  // 00502FF8 jmp 0x00502FA0
}

// BroLvl_kasserine_pass_Event7Lines_Wait_503BD0 (00503BD0): the texts KPA_E07L01_DEN_WellGetToI, KPA_E07L02_HAS_TheresAFif, KPA_E07L03_DEN_LetsHopeTh; calls ScriptString_FromText, BroLvl_kasserine_pass_RunOn_4FBB80, Scr_Wait
void BroLvl_kasserine_pass_Event7Lines_Wait_503BD0(X86Context& c) {
    Push(c, c.ecx);  // 00503BD0 push ecx
    Push(c, c.ecx);  // 00503BD1 push ecx
    c.ecx = c.esp;  // 00503BD2 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00503BD4 mov [esp+0x04], esp
    Push(c, 0x800F80u);  // 00503BD8 push 0x800F80
    CallAt(c, 0x0011EB50, 0x00503BE2);  // 00503BDD call 0x0011EB50
    Push(c, c.ecx);  // 00503BE2 push ecx
    c.ecx = R32(0x921DBCu);  // 00503BE3 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 00503BE9 mov edx, [ecx+0x974]
    c.eax = c.esp;  // 00503BEF mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00503BF1 mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 00503BF5 mov [eax], edx
    CallAt(c, 0x004FBB80, 0x00503BFC);  // 00503BF7 call 0x004FBB80
    Push(c, 0x3F800000u);  // 00503BFC push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00503C06);  // 00503C01 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00503C06 add esp, 0x08
    c.ecx = c.esp;  // 00503C09 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00503C0B mov [esp+0x04], esp
    Push(c, 0x800F64u);  // 00503C0F push 0x800F64
    CallAt(c, 0x0011EB50, 0x00503C19);  // 00503C14 call 0x0011EB50
    Push(c, c.ecx);  // 00503C19 push ecx
    c.ecx = R32(0x921DBCu);  // 00503C1A mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x848u);  // 00503C20 mov edx, [ecx+0x848]
    c.eax = c.esp;  // 00503C26 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00503C28 mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 00503C2C mov [eax], edx
    CallAt(c, 0x004FBB80, 0x00503C33);  // 00503C2E call 0x004FBB80
    Push(c, 0x3F000000u);  // 00503C33 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00503C3D);  // 00503C38 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00503C3D add esp, 0x08
    c.ecx = c.esp;  // 00503C40 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00503C42 mov [esp+0x04], esp
    Push(c, 0x800F48u);  // 00503C46 push 0x800F48
    CallAt(c, 0x0011EB50, 0x00503C50);  // 00503C4B call 0x0011EB50
    Push(c, c.ecx);  // 00503C50 push ecx
    c.ecx = R32(0x921DBCu);  // 00503C51 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 00503C57 mov edx, [ecx+0x974]
    c.eax = c.esp;  // 00503C5D mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00503C5F mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 00503C63 mov [eax], edx
    CallAt(c, 0x004FBB80, 0x00503C6A);  // 00503C65 call 0x004FBB80
    c.esp = c.esp + 0xCu;  // 00503C6A add esp, 0x0C
    return Ret(c);  // 00503C6D ret
}

// BroLvl_kasserine_pass_RunOnLoop_506380 (00506380): the texts fire; calls ScriptString_FromRep, Scr_WaitTillOutputStr_ORAN, ScriptString_Equals; the script interface's 0x922188, 0x9228D4; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_kasserine_pass_RunOnLoop_506380(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00506380 push 0xFFFFFFFF
    Push(c, 0x347703u);  // 00506382 push 0x347703
    c.eax = R32(c.fs_base);  // 00506387 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050638D push eax
    W32(c.fs_base, c.esp);  // 0050638E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00506395 push ecx
    Push(c, c.esi);  // 00506396 push esi
    c.esi = R32(c.esp + 0x18u);  // 00506397 mov esi, [esp+0x18]
    Push(c, c.edi);  // 0050639B push edi
    Push(c, 0xB660FB48u);  // 0050639C push 0xB660FB48
    Push(c, c.esi);  // 005063A1 push esi
    CallAt(c, R32(0x922188u), 0x005063A8);  // 005063A2 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 005063A8 add esp, 0x08
    Push(c, 0x0u);  // 005063AB push 0x00
    c.ecx = c.esp + 0x20u;  // 005063AD lea ecx, [esp+0x20]
    CallAt(c, 0x0011D5D0, 0x005063B6);  // 005063B1 call 0x0011D5D0
    W32(c.esp + 0x14u, 0x0u);  // 005063B6 mov dword ptr [esp+0x14], 0x00
    c.edi = 0x54E3B2B6u;  // 005063BE mov edi, 0x54E3B2B6
loc_005063C3:
    c.eax = c.esp + 0x1Cu;  // 005063C3 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005063C7 push eax
    Push(c, c.edi);  // 005063C8 push edi
    Push(c, c.ecx);  // 005063C9 push ecx
    c.eax = c.esp;  // 005063CA mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005063CC mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005063D0 mov [eax], esi
    CallAt(c, 0x004B14F0, 0x005063D7);  // 005063D2 call 0x004B14F0
    c.ecx = c.esp + 0x28u;  // 005063D7 lea ecx, [esp+0x28]
    Push(c, 0x82C09Cu);  // 005063DB push 0x82C09C
    Push(c, c.ecx);  // 005063E0 push ecx
    CallAt(c, 0x0011D7C0, 0x005063E6);  // 005063E1 call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 005063E6 add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_005063C3;  // 005063EB jz 0x005063C3
    Push(c, c.esi);  // 005063ED push esi
    CallAt(c, R32(0x9228D4u), 0x005063F4);  // 005063EE call [0x009228D4]
    c.esp = c.esp + 0x4u;  // 005063F4 add esp, 0x04
    goto loc_005063C3;  // 005063F7 jmp 0x005063C3
}

// BroLvl_kasserine_pass_RunOn_507900 (00507900): a piece of FUN_005078b0 (+0x50); calls Scr_AddThreadImport, BroLvl_kasserine_pass_VehicleExplode, Scr_StartThread_ent_i_PROLOGUE; the script interface's 0x92222C, 0x922B94
void BroLvl_kasserine_pass_RunOn_507900(X86Context& c) {
    Push(c, c.esi);  // 00507900 push esi
    Push(c, 0x3E8u);  // 00507901 push 0x3E8
    CallAt(c, R32(0x92222Cu), 0x0050790C);  // 00507906 call [0x0092222C]
    c.esi = R32(c.esp + 0xCu);  // 0050790C mov esi, [esp+0x0C]
    c.eax = c.eax + 0x1F4u;  // 00507910 add eax, 0x1F4
    Push(c, c.eax);  // 00507915 push eax
    Push(c, c.esi);  // 00507916 push esi
    CallAt(c, R32(0x922B94u), 0x0050791D);  // 00507917 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 0050791D add esp, 0x08
    c.eax = c.esp;  // 00507920 mov eax, esp
    Push(c, 0x14D0A0u);  // 00507922 push 0x14D0A0
    Push(c, 0x0u);  // 00507927 push 0x00
    Push(c, 0x0u);  // 00507929 push 0x00
    Push(c, 0x0u);  // 0050792B push 0x00
    Push(c, 0x0u);  // 0050792D push 0x00
    W32(c.eax, c.esi);  // 0050792F mov [eax], esi
    CallAt(c, 0x0011A910, 0x00507936);  // 00507931 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 00507936 add esp, 0x14
    c.eax = c.esp;  // 00507939 mov eax, esp
    W32(c.eax, c.esi);  // 0050793B mov [eax], esi
    CallAt(c, 0x004FB0E0, 0x00507942);  // 0050793D call 0x004FB0E0
    c.eax = c.esp;  // 00507942 mov eax, esp
    Push(c, 0x4F3E50u);  // 00507944 push 0x4F3E50
    Push(c, 0x0u);  // 00507949 push 0x00
    Push(c, 0x0u);  // 0050794B push 0x00
    Push(c, 0x0u);  // 0050794D push 0x00
    Push(c, 0x0u);  // 0050794F push 0x00
    W32(c.eax, c.esi);  // 00507951 mov [eax], esi
    CallAt(c, 0x0011A910, 0x00507958);  // 00507953 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00507958 add esp, 0x18
    c.eax = c.esp + 0x8u;  // 0050795B lea eax, [esp+0x08]
    Push(c, c.eax);  // 0050795F push eax
    Push(c, c.ecx);  // 00507960 push ecx
    c.eax = c.esp;  // 00507961 mov eax, esp
    Push(c, 0x134A90u);  // 00507963 push 0x134A90
    Push(c, 0x0u);  // 00507968 push 0x00
    Push(c, 0x0u);  // 0050796A push 0x00
    Push(c, 0x0u);  // 0050796C push 0x00
    Push(c, 0x0u);  // 0050796E push 0x00
    W32(c.esp + 0x24u, 0x1u);  // 00507970 mov dword ptr [esp+0x24], 0x01
    W32(c.eax, c.esi);  // 00507978 mov [eax], esi
    CallAt(c, 0x0045A680, 0x0050797F);  // 0050797A call 0x0045A680
    c.esp = c.esp + 0x1Cu;  // 0050797F add esp, 0x1C
    c.esi = Pop(c);  // 00507982 pop esi
    return Ret(c);  // 00507983 ret
}

// BroLvl_kasserine_pass_RunOnLoop_509430 (00509430): a piece of FUN_00509320 (+0x110); calls Scr_WaitTillOutputEnt_ORAN, Scr_StartThread_ent_ent_ent_KASSPASS; the script interface's 0x922188; a loop; no return of its own (runs on or jumps on)
void BroLvl_kasserine_pass_RunOnLoop_509430(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921DBCu);  // 00509430 mov eax, [0x00921DBC]
    c.esp = c.esp - 0xCu;  // 00509435 sub esp, 0x0C
    ua = c.eax;
    Push(c, c.esi);  // 0050943A push esi
    Push(c, c.edi);  // 0050943B push edi
    if (ua != 0) {  // 0050943C jz 0x00509443
        c.eax = c.eax + 0x4u;  // 0050943E add eax, 0x04
        goto loc_00509445;  // 00509441 jmp 0x00509445
    }
    c.eax = 0u;  // 00509443 xor eax, eax
loc_00509445:
    c.eax = R32(c.eax);  // 00509445 mov eax, [eax]
    Push(c, 0x7CA07B73u);  // 00509447 push 0x7CA07B73
    Push(c, c.eax);  // 0050944C push eax
    CallAt(c, R32(0x922188u), 0x00509453);  // 0050944D call [0x00922188]
    c.edi = R32(c.esp + 0x20u);  // 00509453 mov edi, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 00509457 add esp, 0x08
    W32(c.esp + 0x8u, 0x0u);  // 0050945A mov dword ptr [esp+0x08], 0x00
    c.esi = 0x262A34D8u;  // 00509462 mov esi, 0x262A34D8
    W32(c.esp + 0xCu, 0xAu);  // 00509467 mov dword ptr [esp+0x0C], 0x0A
    W32(c.esp + 0x10u, 0x5u);  // 0050946F mov dword ptr [esp+0x10], 0x05
loc_00509477:
    c.eax = c.esp + 0x8u;  // 00509477 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0050947B push eax
    Push(c, c.esi);  // 0050947C push esi
    Push(c, c.ecx);  // 0050947D push ecx
    c.eax = c.esp;  // 0050947E mov eax, esp
    W32(c.eax, c.edi);  // 00509480 mov [eax], edi
    CallAt(c, 0x004B1590, 0x00509487);  // 00509482 call 0x004B1590
    c.esp = c.esp + 0xCu;  // 00509487 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0050948A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0050948E push ecx
    c.edx = c.esp + 0x14u;  // 0050948F lea edx, [esp+0x14]
    Push(c, c.edx);  // 00509493 push edx
    Push(c, c.ecx);  // 00509494 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 00509495 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 00509499 mov eax, esp
    Push(c, 0x501030u);  // 0050949B push 0x501030
    Push(c, 0x0u);  // 005094A0 push 0x00
    Push(c, 0x0u);  // 005094A2 push 0x00
    Push(c, 0x0u);  // 005094A4 push 0x00
    Push(c, 0x0u);  // 005094A6 push 0x00
    W32(c.eax, c.ecx);  // 005094A8 mov [eax], ecx
    CallAt(c, 0x0052CBD0, 0x005094AF);  // 005094AA call 0x0052CBD0
    c.esp = c.esp + 0x20u;  // 005094AF add esp, 0x20
    goto loc_00509477;  // 005094B2 jmp 0x00509477
}

// BroLvl_kasserine_pass_P38Rockets_RunOn_50E3F0 (0050E3F0): a piece of BroLvl_kasserine_pass_P38Rockets (+0x7B0); calls FUN_0050bb60; the script interface's 0x922B38
void BroLvl_kasserine_pass_P38Rockets_RunOn_50E3F0(X86Context& c) {
    c.eax = R32(c.esp + 0x20u);  // 0050E3F0 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x1Cu);  // 0050E3F4 mov ecx, [esp+0x1C]
    c.edx = R32(c.esp + 0x18u);  // 0050E3F8 mov edx, [esp+0x18]
    LoadSS(c, 0, R32(0x8016ECu));  // 0050E3FC movss xmm0, dword ptr [0x008016EC]
    Push(c, c.esi);  // 0050E404 push esi
    c.esi = R32(c.esp + 0x8u);  // 0050E405 mov esi, [esp+0x08]
    Push(c, c.eax);  // 0050E409 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 0050E40A mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 0050E40E push ecx
    Push(c, c.edx);  // 0050E40F push edx
    Push(c, c.eax);  // 0050E410 push eax
    Push(c, c.ecx);  // 0050E411 push ecx
    c.eax = c.esp;  // 0050E412 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0050E414 movss [eax], xmm0
    LoadSS(c, 0, R32(0x7C6490u));  // 0050E418 movss xmm0, dword ptr [0x007C6490]
    Push(c, c.ecx);  // 0050E420 push ecx
    c.eax = c.esp;  // 0050E421 mov eax, esp
    Push(c, c.esi);  // 0050E423 push esi
    W32(c.eax, c.xmm[0].u[0]);  // 0050E424 movss [eax], xmm0
    CallAt(c, R32(0x922B38u), 0x0050E42E);  // 0050E428 call [0x00922B38]
    { uint32_t ea = (uint32_t)(0x83EB90u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0050E42E fadd [0x0083EB90]
    c.edx = R32(c.esp + 0x28u);  // 0050E434 mov edx, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 0050E438 add esp, 0x04
    FstpF(c, c.esp + 0x3Cu);  // 0050E43B fstp [esp+0x3C]
    c.ecx = R32(c.esp + 0x3Cu);  // 0050E43F mov ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0050E443 push ecx
    Push(c, c.edx);  // 0050E444 push edx
    Push(c, c.ecx);  // 0050E445 push ecx
    c.eax = c.esp;  // 0050E446 mov eax, esp
    W32(c.eax, c.esi);  // 0050E448 mov [eax], esi
    CallAt(c, 0x0050BB60, 0x0050E44F);  // 0050E44A call 0x0050BB60
    c.esp = c.esp + 0x24u;  // 0050E44F add esp, 0x24
    c.esi = Pop(c);  // 0050E452 pop esi
    return Ret(c);  // 0050E453 ret
}

// BroLvl_kasserine_pass_WaitTill_510570 (00510570): calls Scr_WaitTill, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE
void BroLvl_kasserine_pass_WaitTill_510570(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00510570 sub esp, 0x10
    Push(c, c.esi);  // 00510573 push esi
    c.eax = 0x6730AE8u;  // 00510574 mov eax, 0x6730AE8
    Push(c, c.eax);  // 00510579 push eax
    Push(c, c.ecx);  // 0051057A push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0051057B mov ecx, [esp+0x24]
    c.eax = c.esp;  // 0051057F mov eax, esp
    W32(c.eax, c.ecx);  // 00510581 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00510588);  // 00510583 call 0x0011E570
    c.esi = R32(0x921DBCu);  // 00510588 mov esi, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 0051058E add esp, 0x08
    c.edx = c.esp + 0x20u;  // 00510591 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00510595 push edx
    c.eax = c.esp + 0x20u;  // 00510596 lea eax, [esp+0x20]
    c.esi = c.esi + 0x8F8u;  // 0051059A add esi, 0x8F8
    Push(c, c.eax);  // 005105A0 push eax
    c.ecx = c.esi;  // 005105A1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005105A8);  // 005105A3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x1Cu);  // 005105A8 mov eax, [esp+0x1C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005105AF jnz 0x005105D6
        c.ecx = R32(c.esp + 0x20u);  // 005105B1 mov ecx, [esp+0x20]
        c.edx = R32(0x922EC0u);  // 005105B5 mov edx, [0x00922EC0]
        W32(c.esp + 0x4u, c.ecx);  // 005105BB mov [esp+0x04], ecx
        c.eax = c.esp + 0x4u;  // 005105BF lea eax, [esp+0x04]
        Push(c, c.eax);  // 005105C3 push eax
        c.ecx = c.esp + 0x10u;  // 005105C4 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 005105C8 push ecx
        c.ecx = c.esi;  // 005105C9 mov ecx, esi
        W32(c.esp + 0x10u, c.edx);  // 005105CB mov [esp+0x10], edx
        CallAt(c, 0x004608A0, 0x005105D4);  // 005105CF call 0x004608A0
        c.eax = R32(c.eax);  // 005105D4 mov eax, [eax]
    }
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) - 1u);  // 005105D6 dec [eax+0x0C]
    c.esi = Pop(c);  // 005105D9 pop esi
    c.esp = c.esp + 0x10u;  // 005105DA add esp, 0x10
    return Ret(c);  // 005105DD ret
}

// BroLvl_kasserine_pass_Scr_CallThread_ent_hash_hash_hash_KASSPASS_WaitFrames_52C8A0 (0052C8A0): calls Scr_WaitFrames; the script interface's 0x922928, 0x922168, 0x92218C
void BroLvl_kasserine_pass_Scr_CallThread_ent_hash_hash_hash_KASSPASS_WaitFrames_52C8A0(X86Context& c) {
    Push(c, 0x18u);  // 0052C8A0 push 0x18
    CallAt(c, R32(0x922928u), 0x0052C8A8);  // 0052C8A2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052C8A8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0052C8AC add esp, 0x04
    if (c.eax != 0) {  // 0052C8B1 jz 0x0052C8E0
        c.edx = R32(c.esp + 0x14u);  // 0052C8B3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0052C8B7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0052C8BA mov edx, [esp+0x1C]
        W32(c.eax, 0x7FFB3Cu);  // 0052C8BE mov dword ptr [eax], 0x7FFB3C
        W32(c.eax + 0x8u, c.ecx);  // 0052C8C4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0052C8C7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0052C8C9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0052C8CC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0052C8D0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0052C8D2 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0052C8D5 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 0052C8D9 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 0052C8DB mov [eax+0x14], edx
        goto loc_0052C8E2;  // 0052C8DE jmp 0x0052C8E2
    }
    c.eax = 0u;  // 0052C8E0 xor eax, eax
loc_0052C8E2:
    c.edx = R32(c.esp + 0x4u);  // 0052C8E2 mov edx, [esp+0x04]
    Push(c, c.esi);  // 0052C8E6 push esi
    Push(c, c.edx);  // 0052C8E7 push edx
    c.edx = R32(c.esp + 0x10u);  // 0052C8E8 mov edx, [esp+0x10]
    Push(c, c.eax);  // 0052C8EC push eax
    c.eax = R32(c.esp + 0x1Cu);  // 0052C8ED mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 0052C8F1 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0052C8F2 mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 0052C8F6 push eax
    Push(c, c.ecx);  // 0052C8F7 push ecx
    Push(c, c.edx);  // 0052C8F8 push edx
    CallAt(c, R32(0x922168u), 0x0052C8FF);  // 0052C8F9 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 0052C8FF add esp, 0x18
    c.esi = c.eax;  // 0052C902 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x0052C90A);  // 0052C904 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 0052C90C jz 0x0052C918
        Push(c, 0x0u);  // 0052C90E push 0x00
        CallAt(c, 0x0011E540, 0x0052C915);  // 0052C910 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 0052C915 add esp, 0x04
    }
    c.eax = c.esi;  // 0052C918 mov eax, esi
    c.esi = Pop(c);  // 0052C91A pop esi
    return Ret(c);  // 0052C91B ret
}

// BroLvl_kasserine_pass_Scr_CallThread_ent_hash_hash_hash_KASSPASS_WaitFrames_52CF50 (0052CF50): calls Scr_WaitFrames; the script interface's 0x922928, 0x922168, 0x92218C (the same code as BroLvl_kasserine_pass_Scr_CallThread_ent_hash_hash_hash_KASSPASS_WaitFrames_52C8A0, 0x0052C8A0, of KASSPASS)
void BroLvl_kasserine_pass_Scr_CallThread_ent_hash_hash_hash_KASSPASS_WaitFrames_52CF50(X86Context& c) {
    Push(c, 0x18u);  // 0052CF50 push 0x18
    CallAt(c, R32(0x922928u), 0x0052CF58);  // 0052CF52 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052CF58 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0052CF5C add esp, 0x04
    if (c.eax != 0) {  // 0052CF61 jz 0x0052CF90
        c.edx = R32(c.esp + 0x14u);  // 0052CF63 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0052CF67 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0052CF6A mov edx, [esp+0x1C]
        W32(c.eax, 0x7FFBE4u);  // 0052CF6E mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x8u, c.ecx);  // 0052CF74 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0052CF77 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0052CF79 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0052CF7C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0052CF80 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0052CF82 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0052CF85 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 0052CF89 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 0052CF8B mov [eax+0x14], edx
        goto loc_0052CF92;  // 0052CF8E jmp 0x0052CF92
    }
    c.eax = 0u;  // 0052CF90 xor eax, eax
loc_0052CF92:
    c.edx = R32(c.esp + 0x4u);  // 0052CF92 mov edx, [esp+0x04]
    Push(c, c.esi);  // 0052CF96 push esi
    Push(c, c.edx);  // 0052CF97 push edx
    c.edx = R32(c.esp + 0x10u);  // 0052CF98 mov edx, [esp+0x10]
    Push(c, c.eax);  // 0052CF9C push eax
    c.eax = R32(c.esp + 0x1Cu);  // 0052CF9D mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 0052CFA1 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0052CFA2 mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 0052CFA6 push eax
    Push(c, c.ecx);  // 0052CFA7 push ecx
    Push(c, c.edx);  // 0052CFA8 push edx
    CallAt(c, R32(0x922168u), 0x0052CFAF);  // 0052CFA9 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 0052CFAF add esp, 0x18
    c.esi = c.eax;  // 0052CFB2 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x0052CFBA);  // 0052CFB4 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 0052CFBC jz 0x0052CFC8
        Push(c, 0x0u);  // 0052CFBE push 0x00
        CallAt(c, 0x0011E540, 0x0052CFC5);  // 0052CFC0 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 0052CFC5 add esp, 0x04
    }
    c.eax = c.esi;  // 0052CFC8 mov eax, esi
    c.esi = Pop(c);  // 0052CFCA pop esi
    return Ret(c);  // 0052CFCB ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004EEAD0) { decomp::BroLvl_kasserine_pass_Wait_4EEAD0(ctx); }
DECOMP_FUNC(004EF1E0) { decomp::BroLvl_kasserine_pass_WaitOnObject_4EF1E0(ctx); }
DECOMP_FUNC(004EFD00) { decomp::BroLvl_kasserine_pass_RunOnLoop_4EFD00(ctx); }
DECOMP_FUNC(004F10D0) { decomp::BroLvl_kasserine_pass_WaitTill_4F10D0(ctx); }
DECOMP_FUNC(004F2470) { decomp::BroLvl_kasserine_pass_WaitTillLoop_4F2470(ctx); }
DECOMP_FUNC(004F2900) { decomp::BroLvl_kasserine_pass_HowitzerShell_WaitTill_4F2900(ctx); }
DECOMP_FUNC(004F41C0) { decomp::BroLvl_kasserine_pass_Wait_4F41C0(ctx); }
DECOMP_FUNC(004F4850) { decomp::BroLvl_kasserine_pass_RunOn_4F4850(ctx); }
DECOMP_FUNC(004F58EA) { decomp::BroLvl_kasserine_pass_WaitLoop_4F58EA(ctx); }
DECOMP_FUNC(004F5A00) { decomp::BroLvl_kasserine_pass_WaitTillLoop_4F5A00(ctx); }
DECOMP_FUNC(004F5B50) { decomp::BroLvl_kasserine_pass_Wait_4F5B50(ctx); }
DECOMP_FUNC(004FBBF0) { decomp::BroLvl_kasserine_pass_Wait_4FBBF0(ctx); }
DECOMP_FUNC(00502F80) { decomp::BroLvl_kasserine_pass_WaitLoop_502F80(ctx); }
DECOMP_FUNC(00503BD0) { decomp::BroLvl_kasserine_pass_Event7Lines_Wait_503BD0(ctx); }
DECOMP_FUNC(00506380) { decomp::BroLvl_kasserine_pass_RunOnLoop_506380(ctx); }
DECOMP_FUNC(00507900) { decomp::BroLvl_kasserine_pass_RunOn_507900(ctx); }
DECOMP_FUNC(00509430) { decomp::BroLvl_kasserine_pass_RunOnLoop_509430(ctx); }
DECOMP_FUNC(0050E3F0) { decomp::BroLvl_kasserine_pass_P38Rockets_RunOn_50E3F0(ctx); }
DECOMP_FUNC(00510570) { decomp::BroLvl_kasserine_pass_WaitTill_510570(ctx); }
DECOMP_FUNC(0052C8A0) { decomp::BroLvl_kasserine_pass_Scr_CallThread_ent_hash_hash_hash_KASSPASS_WaitFrames_52C8A0(ctx); }
DECOMP_FUNC(0052CF50) { decomp::BroLvl_kasserine_pass_Scr_CallThread_ent_hash_hash_hash_KASSPASS_WaitFrames_52CF50(ctx); }
