// script / TROINA mission section, agent 2 round 43: troina level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_troina_GetVehicleNode_ScrVehNode_GetOrigin_targetname (0066AB20): calls the script interface's GScr_GetVehicleNode ("targetname", "sherman_stop_a"), the script interface's ScrVehNode_GetOrigin ("ShermanTank", "event1_sherman1", "v_sherman"), the script interface's GScr_SpawnVehicle, Scr_StartThread_ent_str_PROLOGUE ("no_turret"), the script interface's GScr_GetVehicleNode ("targetname", "sherman_stop_b"), the script interface's ScrVehNode_GetOrigin ("ShermanTank", "event1_sherman2", "v_sherman"), the script interface's GScr_SpawnVehicle, Scr_StartThread_ent_str_PROLOGUE ("no_turret"), the script interface's GScr_GetVehicleNode ("targetname", "sherman_stop_c"), the script interface's ScrVehNode_GetOrigin ("ShermanTank", "event1_sherman3", "v_sherman"), the script interface's GScr_SpawnVehicle, Scr_StartThread_ent_str_PROLOGUE ("no_turret"), the script interface's GScr_GetVehicleNode ("targetname", "day_530"), the script interface's ScrVehNode_GetOrigin ("ShermanTank", "event1_sherman4", "v_sherman"), the script interface's GScr_SpawnVehicle, Scr_StartThread_ent_str_PROLOGUE ("no_turret"), Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x3F000000); sets to 1 the byte +0x54 of an object it holds (the level object for a notify); threads of BroScr_TankInit_2; in an SEH frame, its script strings released
void BroLvl_troina_GetVehicleNode_ScrVehNode_GetOrigin_targetname(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0066AB20 push 0xFFFFFFFF
    Push(c, 0x3592F0u);  // 0066AB22 push 0x3592F0
    c.eax = R32(c.fs_base);  // 0066AB27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066AB2D push eax
    W32(c.fs_base, c.esp);  // 0066AB2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 0066AB35 sub esp, 0x30
    Push(c, c.ebx);  // 0066AB38 push ebx
    Push(c, c.esi);  // 0066AB39 push esi
    Push(c, c.edi);  // 0066AB3A push edi
    Push(c, 0x82DDA8u);  // 0066AB3B push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0066AB40 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0066AB49);  // 0066AB44 call 0x0011EB50
    Push(c, 0x813D38u);  // 0066AB49 push 0x813D38
    c.ecx = c.esp + 0x10u;  // 0066AB4E lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, 0x0u);  // 0066AB52 mov dword ptr [esp+0x48], 0x00
    CallAt(c, 0x0011EB50, 0x0066AB5F);  // 0066AB5A call 0x0011EB50
    Push(c, 0x0u);  // 0066AB5F push 0x00
    Push(c, 0x0u);  // 0066AB61 push 0x00
    c.eax = c.esp + 0x18u;  // 0066AB63 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0066AB67 push eax
    c.ecx = c.esp + 0x18u;  // 0066AB68 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0066AB6C push ecx
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 0066AB6D mov byte ptr [esp+0x54], 0x01
    CallAt(c, R32(0x9221D0u), 0x0066AB78);  // 0066AB72 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0066AB78 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0066AB7B lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 0066AB7F mov edi, eax
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 0066AB81 mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x0066AB8B);  // 0066AB86 call 0x0011D640
    c.esi = c.esi | 0xFFFFFFFFu;  // 0066AB8B or esi, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 0066AB8E lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.esi);  // 0066AB92 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x0066AB9B);  // 0066AB96 call 0x0011D640
    Push(c, 0x7F7930u);  // 0066AB9B push 0x7F7930
    c.ecx = c.esp + 0x18u;  // 0066ABA0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0066ABA9);  // 0066ABA4 call 0x0011EB50
    Push(c, 0x7F7584u);  // 0066ABA9 push 0x7F7584
    c.ecx = c.esp + 0x10u;  // 0066ABAE lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, 0x2u);  // 0066ABB2 mov dword ptr [esp+0x48], 0x02
    CallAt(c, 0x0011EB50, 0x0066ABBF);  // 0066ABBA call 0x0011EB50
    SetLow8(c.ebx, 0x3u);  // 0066ABBF mov bl, 0x03
    Push(c, 0x7F790Cu);  // 0066ABC1 push 0x7F790C
    c.ecx = c.esp + 0x14u;  // 0066ABC6 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0066ABCA mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011EB50, 0x0066ABD3);  // 0066ABCE call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0066ABD3 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB90u));  // 0066ABD6 movss xmm1, dword ptr [0x0083EB90]
    c.edx = c.esp + 0x30u;  // 0066ABDE lea edx, [esp+0x30]
    Push(c, c.edi);  // 0066ABE2 push edi
    Push(c, c.edx);  // 0066ABE3 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 0066ABE4 mov byte ptr [esp+0x4C], 0x04
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0066ABE9 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0066ABEF movss [esp+0x24], xmm1
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0066ABF5 movss [esp+0x28], xmm0
    CallAt(c, R32(0x922AF0u), 0x0066AC01);  // 0066ABFB call [0x00922AF0]
    c.ecx = R32(c.eax);  // 0066AC01 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0066AC03 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0066AC07 mov edx, [eax+0x04]
    Push(c, 0x0u);  // 0066AC0A push 0x00
    W32(c.esp + 0x34u, c.edx);  // 0066AC0C mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0066AC10 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x24u;  // 0066AC13 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0066AC17 push ecx
    c.edx = c.esp + 0x34u;  // 0066AC18 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0066AC1C push edx
    W32(c.esp + 0x40u, c.eax);  // 0066AC1D mov [esp+0x40], eax
    c.eax = c.esp + 0x28u;  // 0066AC21 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0066AC25 push eax
    c.ecx = c.esp + 0x24u;  // 0066AC26 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0066AC2A push ecx
    c.edx = c.esp + 0x2Cu;  // 0066AC2B lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0066AC2F push edx
    CallAt(c, R32(0x9222FCu), 0x0066AC36);  // 0066AC30 call [0x009222FC]
    c.ecx = R32(0x921F4Cu);  // 0066AC36 mov ecx, [0x00921F4C]
    W32(c.ecx + 0x86Cu, c.eax);  // 0066AC3C mov [ecx+0x86C], eax
    c.esp = c.esp + 0x20u;  // 0066AC42 add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 0066AC45 lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0066AC49 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0066AC52);  // 0066AC4D call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0066AC52 lea ecx, [esp+0x0C]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 0066AC56 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x0066AC60);  // 0066AC5B call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0066AC60 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.esi);  // 0066AC64 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x0066AC6D);  // 0066AC68 call 0x0011D640
    Push(c, 0x7F7820u);  // 0066AC6D push 0x7F7820
    c.ecx = c.esp + 0x18u;  // 0066AC72 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0066AC7B);  // 0066AC76 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0066AC7B mov edx, [0x00921F4C]
    Push(c, c.eax);  // 0066AC81 push eax
    Push(c, c.ecx);  // 0066AC82 push ecx
    c.ecx = R32(c.edx + 0x86Cu);  // 0066AC83 mov ecx, [edx+0x86C]
    c.eax = c.esp;  // 0066AC89 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0066AC8B mov [esp+0x18], esp
    Push(c, 0x1673C0u);  // 0066AC8F push 0x1673C0
    Push(c, 0x0u);  // 0066AC94 push 0x00
    Push(c, 0x0u);  // 0066AC96 push 0x00
    Push(c, 0x0u);  // 0066AC98 push 0x00
    Push(c, 0x0u);  // 0066AC9A push 0x00
    W32(c.esp + 0x60u, 0x5u);  // 0066AC9C mov dword ptr [esp+0x60], 0x05
    W32(c.eax, c.ecx);  // 0066ACA4 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0066ACAB);  // 0066ACA6 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0066ACAB add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 0066ACAE lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.esi);  // 0066ACB2 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x0066ACBB);  // 0066ACB6 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0066ACBB push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0066ACC0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0066ACC9);  // 0066ACC4 call 0x0011EB50
    c.ebx = 0x6u;  // 0066ACC9 mov ebx, 0x06
    Push(c, 0x813D28u);  // 0066ACCE push 0x813D28
    c.ecx = c.esp + 0x18u;  // 0066ACD3 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.ebx);  // 0066ACD7 mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x0066ACE0);  // 0066ACDB call 0x0011EB50
    Push(c, 0x0u);  // 0066ACE0 push 0x00
    Push(c, 0x0u);  // 0066ACE2 push 0x00
    c.edx = c.esp + 0x18u;  // 0066ACE4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0066ACE8 push edx
    c.eax = c.esp + 0x20u;  // 0066ACE9 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0066ACED push eax
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 0066ACEE mov byte ptr [esp+0x54], 0x07
    CallAt(c, R32(0x9221D0u), 0x0066ACF9);  // 0066ACF3 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0066ACF9 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0066ACFC lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0066AD00 mov edi, eax
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0066AD02 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0066AD0B);  // 0066AD06 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0066AD0B lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.esi);  // 0066AD0F mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x0066AD18);  // 0066AD13 call 0x0011D640
    Push(c, 0x7F7930u);  // 0066AD18 push 0x7F7930
    c.ecx = c.esp + 0x10u;  // 0066AD1D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0066AD26);  // 0066AD21 call 0x0011EB50
    Push(c, 0x7F7574u);  // 0066AD26 push 0x7F7574
    c.ecx = c.esp + 0x14u;  // 0066AD2B lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, 0x8u);  // 0066AD2F mov dword ptr [esp+0x48], 0x08
    CallAt(c, 0x0011EB50, 0x0066AD3C);  // 0066AD37 call 0x0011EB50
    SetLow8(c.ebx, 0x9u);  // 0066AD3C mov bl, 0x09
    Push(c, 0x7F790Cu);  // 0066AD3E push 0x7F790C
    c.ecx = c.esp + 0x18u;  // 0066AD43 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0066AD47 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011EB50, 0x0066AD50);  // 0066AD4B call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0066AD50 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB64u));  // 0066AD53 movss xmm1, dword ptr [0x0083EB64]
    c.ecx = c.esp + 0x30u;  // 0066AD5B lea ecx, [esp+0x30]
    Push(c, c.edi);  // 0066AD5F push edi
    Push(c, c.ecx);  // 0066AD60 push ecx
    W8(c.esp + 0x4Cu, uint8_t(0xAu));  // 0066AD61 mov byte ptr [esp+0x4C], 0x0A
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0066AD66 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0066AD6C movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0066AD72 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922AF0u), 0x0066AD7E);  // 0066AD78 call [0x00922AF0]
    c.edx = R32(c.eax);  // 0066AD7E mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 0066AD80 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 0066AD84 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 0066AD87 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 0066AD8B mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0066AD8E push 0x00
    c.eax = c.esp + 0x30u;  // 0066AD90 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0066AD94 push eax
    c.ecx = c.esp + 0x28u;  // 0066AD95 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0066AD99 push ecx
    W32(c.esp + 0x34u, c.edx);  // 0066AD9A mov [esp+0x34], edx
    c.edx = c.esp + 0x20u;  // 0066AD9E lea edx, [esp+0x20]
    Push(c, c.edx);  // 0066ADA2 push edx
    c.eax = c.esp + 0x28u;  // 0066ADA3 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0066ADA7 push eax
    c.ecx = c.esp + 0x30u;  // 0066ADA8 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0066ADAC push ecx
    CallAt(c, R32(0x9222FCu), 0x0066ADB3);  // 0066ADAD call [0x009222FC]
    c.edx = R32(0x921F4Cu);  // 0066ADB3 mov edx, [0x00921F4C]
    c.esp = c.esp + 0x20u;  // 0066ADB9 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 0066ADBC lea ecx, [esp+0x14]
    W32(c.edx + 0x950u, c.eax);  // 0066ADC0 mov [edx+0x950], eax
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0066ADC6 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0066ADCF);  // 0066ADCA call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0066ADCF lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x8u));  // 0066ADD3 mov byte ptr [esp+0x44], 0x08
    CallAt(c, 0x0011D640, 0x0066ADDD);  // 0066ADD8 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0066ADDD lea ecx, [esp+0x0C]
    W32(c.esp + 0x44u, c.esi);  // 0066ADE1 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x0066ADEA);  // 0066ADE5 call 0x0011D640
    Push(c, 0x7F7820u);  // 0066ADEA push 0x7F7820
    c.ecx = c.esp + 0x18u;  // 0066ADEF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0066ADF8);  // 0066ADF3 call 0x0011EB50
    Push(c, c.eax);  // 0066ADF8 push eax
    Push(c, c.ecx);  // 0066ADF9 push ecx
    c.ecx = R32(0x921F4Cu);  // 0066ADFA mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x950u);  // 0066AE00 mov edx, [ecx+0x950]
    c.eax = c.esp;  // 0066AE06 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0066AE08 mov [esp+0x18], esp
    Push(c, 0x1673C0u);  // 0066AE0C push 0x1673C0
    Push(c, 0x0u);  // 0066AE11 push 0x00
    Push(c, 0x0u);  // 0066AE13 push 0x00
    Push(c, 0x0u);  // 0066AE15 push 0x00
    Push(c, 0x0u);  // 0066AE17 push 0x00
    W32(c.esp + 0x60u, 0xBu);  // 0066AE19 mov dword ptr [esp+0x60], 0x0B
    W32(c.eax, c.edx);  // 0066AE21 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x0066AE28);  // 0066AE23 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0066AE28 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 0066AE2B lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.esi);  // 0066AE2F mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x0066AE38);  // 0066AE33 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0066AE38 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0066AE3D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0066AE46);  // 0066AE41 call 0x0011EB50
    c.ebx = 0xCu;  // 0066AE46 mov ebx, 0x0C
    Push(c, 0x813D18u);  // 0066AE4B push 0x813D18
    c.ecx = c.esp + 0x18u;  // 0066AE50 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.ebx);  // 0066AE54 mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x0066AE5D);  // 0066AE58 call 0x0011EB50
    Push(c, 0x0u);  // 0066AE5D push 0x00
    Push(c, 0x0u);  // 0066AE5F push 0x00
    c.eax = c.esp + 0x18u;  // 0066AE61 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0066AE65 push eax
    c.ecx = c.esp + 0x20u;  // 0066AE66 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0066AE6A push ecx
    W8(c.esp + 0x54u, uint8_t(0xDu));  // 0066AE6B mov byte ptr [esp+0x54], 0x0D
    CallAt(c, R32(0x9221D0u), 0x0066AE76);  // 0066AE70 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0066AE76 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0066AE79 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0066AE7D mov edi, eax
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0066AE7F mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0066AE88);  // 0066AE83 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0066AE88 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.esi);  // 0066AE8C mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x0066AE95);  // 0066AE90 call 0x0011D640
    Push(c, 0x7F7930u);  // 0066AE95 push 0x7F7930
    c.ecx = c.esp + 0x10u;  // 0066AE9A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0066AEA3);  // 0066AE9E call 0x0011EB50
    Push(c, 0x813D08u);  // 0066AEA3 push 0x813D08
    c.ecx = c.esp + 0x14u;  // 0066AEA8 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, 0xEu);  // 0066AEAC mov dword ptr [esp+0x48], 0x0E
    CallAt(c, 0x0011EB50, 0x0066AEB9);  // 0066AEB4 call 0x0011EB50
    SetLow8(c.ebx, 0xFu);  // 0066AEB9 mov bl, 0x0F
    Push(c, 0x7F790Cu);  // 0066AEBB push 0x7F790C
    c.ecx = c.esp + 0x18u;  // 0066AEC0 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0066AEC4 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011EB50, 0x0066AECD);  // 0066AEC8 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0066AECD xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB64u));  // 0066AED0 movss xmm1, dword ptr [0x0083EB64]
    c.edx = c.esp + 0x30u;  // 0066AED8 lea edx, [esp+0x30]
    Push(c, c.edi);  // 0066AEDC push edi
    Push(c, c.edx);  // 0066AEDD push edx
    W8(c.esp + 0x4Cu, uint8_t(0x10u));  // 0066AEDE mov byte ptr [esp+0x4C], 0x10
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0066AEE3 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0066AEE9 movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0066AEEF movss [esp+0x34], xmm0
    CallAt(c, R32(0x922AF0u), 0x0066AEFB);  // 0066AEF5 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 0066AEFB mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 0066AEFD mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 0066AF01 mov edx, [eax+0x04]
    Push(c, 0x0u);  // 0066AF04 push 0x00
    W32(c.esp + 0x28u, c.edx);  // 0066AF06 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0066AF0A mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 0066AF0D lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0066AF11 push ecx
    c.edx = c.esp + 0x28u;  // 0066AF12 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0066AF16 push edx
    W32(c.esp + 0x34u, c.eax);  // 0066AF17 mov [esp+0x34], eax
    c.eax = c.esp + 0x20u;  // 0066AF1B lea eax, [esp+0x20]
    Push(c, c.eax);  // 0066AF1F push eax
    c.ecx = c.esp + 0x28u;  // 0066AF20 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0066AF24 push ecx
    c.edx = c.esp + 0x30u;  // 0066AF25 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0066AF29 push edx
    CallAt(c, R32(0x9222FCu), 0x0066AF30);  // 0066AF2A call [0x009222FC]
    c.ecx = R32(0x921F4Cu);  // 0066AF30 mov ecx, [0x00921F4C]
    W32(c.ecx + 0x8DCu, c.eax);  // 0066AF36 mov [ecx+0x8DC], eax
    c.esp = c.esp + 0x20u;  // 0066AF3C add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 0066AF3F lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0066AF43 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0066AF4C);  // 0066AF47 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0066AF4C lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0xEu));  // 0066AF50 mov byte ptr [esp+0x44], 0x0E
    CallAt(c, 0x0011D640, 0x0066AF5A);  // 0066AF55 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0066AF5A lea ecx, [esp+0x0C]
    W32(c.esp + 0x44u, c.esi);  // 0066AF5E mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x0066AF67);  // 0066AF62 call 0x0011D640
    Push(c, 0x7F7820u);  // 0066AF67 push 0x7F7820
    c.ecx = c.esp + 0x18u;  // 0066AF6C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0066AF75);  // 0066AF70 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0066AF75 mov edx, [0x00921F4C]
    Push(c, c.eax);  // 0066AF7B push eax
    Push(c, c.ecx);  // 0066AF7C push ecx
    c.ecx = R32(c.edx + 0x8DCu);  // 0066AF7D mov ecx, [edx+0x8DC]
    c.eax = c.esp;  // 0066AF83 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0066AF85 mov [esp+0x18], esp
    Push(c, 0x1673C0u);  // 0066AF89 push 0x1673C0
    Push(c, 0x0u);  // 0066AF8E push 0x00
    Push(c, 0x0u);  // 0066AF90 push 0x00
    Push(c, 0x0u);  // 0066AF92 push 0x00
    Push(c, 0x0u);  // 0066AF94 push 0x00
    W32(c.esp + 0x60u, 0x11u);  // 0066AF96 mov dword ptr [esp+0x60], 0x11
    W32(c.eax, c.ecx);  // 0066AF9E mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0066AFA5);  // 0066AFA0 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0066AFA5 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 0066AFA8 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.esi);  // 0066AFAC mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x0066AFB5);  // 0066AFB0 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0066AFB5 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0066AFBA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0066AFC3);  // 0066AFBE call 0x0011EB50
    c.ebx = 0x12u;  // 0066AFC3 mov ebx, 0x12
    Push(c, 0x813D00u);  // 0066AFC8 push 0x813D00
    c.ecx = c.esp + 0x18u;  // 0066AFCD lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.ebx);  // 0066AFD1 mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x0066AFDA);  // 0066AFD5 call 0x0011EB50
    W8(c.esp + 0x44u, uint8_t(0x13u));  // 0066AFDA mov byte ptr [esp+0x44], 0x13
    Push(c, 0x0u);  // 0066AFDF push 0x00
    Push(c, 0x0u);  // 0066AFE1 push 0x00
    c.edx = c.esp + 0x18u;  // 0066AFE3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0066AFE7 push edx
    c.eax = c.esp + 0x20u;  // 0066AFE8 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0066AFEC push eax
    CallAt(c, R32(0x9221D0u), 0x0066AFF3);  // 0066AFED call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0066AFF3 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0066AFF6 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0066AFFA mov edi, eax
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0066AFFC mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0066B005);  // 0066B000 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0066B005 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.esi);  // 0066B009 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x0066B012);  // 0066B00D call 0x0011D640
    Push(c, 0x7F7930u);  // 0066B012 push 0x7F7930
    c.ecx = c.esp + 0x10u;  // 0066B017 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0066B020);  // 0066B01B call 0x0011EB50
    Push(c, 0x813CF0u);  // 0066B020 push 0x813CF0
    c.ecx = c.esp + 0x14u;  // 0066B025 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, 0x14u);  // 0066B029 mov dword ptr [esp+0x48], 0x14
    CallAt(c, 0x0011EB50, 0x0066B036);  // 0066B031 call 0x0011EB50
    SetLow8(c.ebx, 0x15u);  // 0066B036 mov bl, 0x15
    Push(c, 0x7F790Cu);  // 0066B038 push 0x7F790C
    c.ecx = c.esp + 0x18u;  // 0066B03D lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0066B041 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011EB50, 0x0066B04A);  // 0066B045 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0066B04A xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB64u));  // 0066B04D movss xmm1, dword ptr [0x0083EB64]
    c.ecx = c.esp + 0x30u;  // 0066B055 lea ecx, [esp+0x30]
    Push(c, c.edi);  // 0066B059 push edi
    Push(c, c.ecx);  // 0066B05A push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x16u));  // 0066B05B mov byte ptr [esp+0x4C], 0x16
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0066B060 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0066B066 movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0066B06C movss [esp+0x34], xmm0
    CallAt(c, R32(0x922AF0u), 0x0066B078);  // 0066B072 call [0x00922AF0]
    c.edx = R32(c.eax);  // 0066B078 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 0066B07A mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 0066B07E mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 0066B081 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 0066B085 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0066B088 push 0x00
    c.eax = c.esp + 0x30u;  // 0066B08A lea eax, [esp+0x30]
    Push(c, c.eax);  // 0066B08E push eax
    c.ecx = c.esp + 0x28u;  // 0066B08F lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0066B093 push ecx
    W32(c.esp + 0x34u, c.edx);  // 0066B094 mov [esp+0x34], edx
    c.edx = c.esp + 0x20u;  // 0066B098 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0066B09C push edx
    c.eax = c.esp + 0x28u;  // 0066B09D lea eax, [esp+0x28]
    Push(c, c.eax);  // 0066B0A1 push eax
    c.ecx = c.esp + 0x30u;  // 0066B0A2 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0066B0A6 push ecx
    CallAt(c, R32(0x9222FCu), 0x0066B0AD);  // 0066B0A7 call [0x009222FC]
    c.edx = R32(0x921F4Cu);  // 0066B0AD mov edx, [0x00921F4C]
    c.esp = c.esp + 0x20u;  // 0066B0B3 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 0066B0B6 lea ecx, [esp+0x14]
    W32(c.edx + 0x880u, c.eax);  // 0066B0BA mov [edx+0x880], eax
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0066B0C0 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0066B0C9);  // 0066B0C4 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0066B0C9 lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x14u));  // 0066B0CD mov byte ptr [esp+0x44], 0x14
    CallAt(c, 0x0011D640, 0x0066B0D7);  // 0066B0D2 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0066B0D7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x44u, c.esi);  // 0066B0DB mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x0066B0E4);  // 0066B0DF call 0x0011D640
    Push(c, 0x7F7820u);  // 0066B0E4 push 0x7F7820
    c.ecx = c.esp + 0x18u;  // 0066B0E9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0066B0F2);  // 0066B0ED call 0x0011EB50
    Push(c, c.eax);  // 0066B0F2 push eax
    Push(c, c.ecx);  // 0066B0F3 push ecx
    c.ecx = R32(0x921F4Cu);  // 0066B0F4 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x880u);  // 0066B0FA mov edx, [ecx+0x880]
    c.eax = c.esp;  // 0066B100 mov eax, esp
    W32(c.esp + 0x4Cu, 0x17u);  // 0066B102 mov dword ptr [esp+0x4C], 0x17
    W32(c.esp + 0x18u, c.esp);  // 0066B10A mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0066B10E mov [eax], edx
    Push(c, 0x1673C0u);  // 0066B110 push 0x1673C0
    Push(c, 0x0u);  // 0066B115 push 0x00
    Push(c, 0x0u);  // 0066B117 push 0x00
    Push(c, 0x0u);  // 0066B119 push 0x00
    Push(c, 0x0u);  // 0066B11B push 0x00
    CallAt(c, 0x0045A7C0, 0x0066B122);  // 0066B11D call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0066B122 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 0066B125 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.esi);  // 0066B129 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x0066B132);  // 0066B12D call 0x0011D640
    Push(c, 0x3F000000u);  // 0066B132 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0066B13C);  // 0066B137 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0066B13C mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x86Cu);  // 0066B141 mov ecx, [eax+0x86C]
    Push(c, c.ecx);  // 0066B147 push ecx
    c.edx = c.esp + 0x38u;  // 0066B148 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0066B14C push edx
    CallAt(c, R32(0x922B20u), 0x0066B153);  // 0066B14D call [0x00922B20]
    c.eax = R32(0x921F4Cu);  // 0066B153 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x86Cu);  // 0066B158 mov ecx, [eax+0x86C]
    Push(c, 0x6730AE8u);  // 0066B15E push 0x6730AE8
    Push(c, c.ecx);  // 0066B163 push ecx
    CallAt(c, R32(0x9221A4u), 0x0066B16A);  // 0066B164 call [0x009221A4]
    c.ecx = R32(c.esp + 0x50u);  // 0066B16A mov ecx, [esp+0x50]
    c.esp = c.esp + 0x14u;  // 0066B16E add esp, 0x14
    c.edi = Pop(c);  // 0066B171 pop edi
    c.esi = Pop(c);  // 0066B172 pop esi
    W32(c.fs_base, c.ecx);  // 0066B173 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0066B17A pop ebx
    c.esp = c.esp + 0x3Cu;  // 0066B17B add esp, 0x3C
    return Ret(c);  // 0066B17E ret
}

// BroLvl_troina_Event2AxisGuys (0066FB90): calls Scr_WaitTill, Scr_GetEntArray ("event2_axis_0"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("event2_axis_0_guy"), the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_d4, the script interface's GScr_SetGoalEntity, Scr_Wait, Scr_WaitTill, Scr_GetEntArray ("event2_axis_1"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("event2_axis_1_guy"), the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_d4, the script interface's GScr_SetGoalEntity, Scr_Wait, Scr_WaitTill, Scr_GetEntArray ("event2_axis_2"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("event2_axis_2_guy"), the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_d4, the script interface's GScr_SetGoalEntity, Scr_Wait, Scr_WaitTill, Scr_GetEntArray ("event2_axis_3"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("event2_axis_3_guy"), the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_d4, the script interface's GScr_SetGoalEntity, Scr_Wait, Scr_Free; sets to 1 the byte +0x3C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_troina_Event2AxisGuys(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0066FB90 push 0xFFFFFFFF
    Push(c, 0x3598E6u);  // 0066FB92 push 0x3598E6
    c.eax = R32(c.fs_base);  // 0066FB97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066FB9D push eax
    W32(c.fs_base, c.esp);  // 0066FB9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0066FBA5 sub esp, 0x14
    Push(c, c.ebx);  // 0066FBA8 push ebx
    Push(c, c.ebp);  // 0066FBA9 push ebp
    c.ebx = 0u;  // 0066FBAA xor ebx, ebx
    Push(c, c.esi);  // 0066FBAC push esi
    Push(c, c.edi);  // 0066FBAD push edi
    W32(c.esp + 0x18u, c.ebx);  // 0066FBAE mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0066FBB2 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 0066FBB6 mov [esp+0x20], ebx
    c.ecx = R32(0x921F4Cu);  // 0066FBBA mov ecx, [0x00921F4C]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x848u)));  // 0066FBC0 mov al, byte ptr [ecx+0x848]
    c.esi = 0u;  // 0066FBC6 xor esi, esi
    ua = (c.eax & 0xFF); ub = (c.ebx & 0xFF);
    W32(c.esp + 0x2Cu, c.ebx);  // 0066FBCA mov [esp+0x2C], ebx
    if (ua == ub) {  // 0066FBCE jnz 0x0066FBEA
        c.eax = 0x35D5D3DCu;  // 0066FBD0 mov eax, 0x35D5D3DC
        Push(c, c.eax);  // 0066FBD5 push eax
        Push(c, c.ecx);  // 0066FBD6 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 0066FBD7 mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 0066FBDA mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0066FBDC mov [esp+0x18], esp
        W32(c.eax, c.ecx);  // 0066FBE0 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0066FBE7);  // 0066FBE2 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0066FBE7 add esp, 0x08
    }
    Push(c, 0x81421Cu);  // 0066FBEA push 0x81421C
    c.ecx = c.esp + 0x14u;  // 0066FBEF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0066FBF8);  // 0066FBF3 call 0x0011EB50
    Push(c, c.ebx);  // 0066FBF8 push ebx
    c.edx = c.esp + 0x1Cu;  // 0066FBF9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0066FBFD push edx
    c.eax = 0x2D36ED4Eu;  // 0066FBFE mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0066FC03 push eax
    c.eax = c.esp + 0x1Cu;  // 0066FC04 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0066FC08 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0066FC09 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011F5D0, 0x0066FC13);  // 0066FC0E call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0066FC13 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0066FC16 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0066FC1A mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0066FC23);  // 0066FC1E call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 0066FC23 mov eax, [esp+0x20]
    c.ecx = 0u;  // 0066FC27 xor ecx, ecx
    c.ebp = 0u;  // 0066FC29 xor ebp, ebp
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0066FC2D setnle cl
    if (c.ecx == c.ebx) goto loc_0066FCFD;  // 0066FC32 jz 0x0066FCFD
loc_0066FC38:
    if (c.ebp < c.eax) {  // 0066FC3A jnb 0x0066FC45
        c.ecx = R32(c.esp + 0x18u);  // 0066FC3C mov ecx, [esp+0x18]
        c.eax = c.ecx + c.ebp * 4;  // 0066FC40 lea eax, [ecx+ebp*4]
        goto loc_0066FC5D;  // 0066FC43 jmp 0x0066FC5D
    }
    c.eax = c.ebp + 0x1u;  // 0066FC45 lea eax, [ebp+0x01]
    c.edx = c.eax + 0x3u;  // 0066FC48 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0066FC4B push edx
    Push(c, c.eax);  // 0066FC4C push eax
    c.ecx = c.esp + 0x20u;  // 0066FC4D lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0066FC56);  // 0066FC51 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0066FC56 mov eax, [esp+0x18]
    c.eax = c.eax + c.ebp * 4;  // 0066FC5A lea eax, [eax+ebp*4]
loc_0066FC5D:
    c.eax = R32(c.eax);  // 0066FC5D mov eax, [eax]
    Push(c, c.ebx);  // 0066FC5F push ebx
    Push(c, c.eax);  // 0066FC60 push eax
    CallAt(c, R32(0x922520u), 0x0066FC67);  // 0066FC61 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0066FC67 add esp, 0x08
    Push(c, 0x814208u);  // 0066FC6A push 0x814208
    c.ecx = c.esp + 0x14u;  // 0066FC6F lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0066FC73 mov edi, eax
    CallAt(c, 0x0011EB50, 0x0066FC7A);  // 0066FC75 call 0x0011EB50
    Push(c, c.ecx);  // 0066FC7A push ecx
    c.edx = c.esp + 0x14u;  // 0066FC7B lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0066FC7F mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0066FC81 mov [esp+0x18], esp
    Push(c, c.edx);  // 0066FC85 push edx
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 0066FC86 mov byte ptr [esp+0x34], 0x02
    CallAt(c, 0x0011D5E0, 0x0066FC90);  // 0066FC8B call 0x0011D5E0
    Push(c, c.edi);  // 0066FC90 push edi
    CallAt(c, R32(0x922B54u), 0x0066FC97);  // 0066FC91 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0066FC97 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0066FC9A lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0066FC9E mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0066FCA7);  // 0066FCA2 call 0x0011D640
    Push(c, c.ebx);  // 0066FCA7 push ebx
    Push(c, c.edi);  // 0066FCA8 push edi
    CallAt(c, R32(0x922D24u), 0x0066FCAF);  // 0066FCA9 call [0x00922D24]
    Push(c, 0x3F400000u);  // 0066FCAF push 0x3F400000
    Push(c, c.edi);  // 0066FCB4 push edi
    CallAt(c, R32(0x922C5Cu), 0x0066FCBB);  // 0066FCB5 call [0x00922C5C]
    c.esp = c.esp + 0x10u;  // 0066FCBB add esp, 0x10
    c.esi = c.esi + 1u;  // 0066FCBE inc esi
    if (c.esi == 0x3u) {  // 0066FCC2 jnz 0x0066FCDC
        c.eax = R32(0x921F4Cu);  // 0066FCC4 mov eax, [0x00921F4C]
        c.eax = R32(c.eax + 0x7F8u);  // 0066FCC9 mov eax, [eax+0x7F8]
        Push(c, c.eax);  // 0066FCCF push eax
        Push(c, c.edi);  // 0066FCD0 push edi
        c.esi = 0u;  // 0066FCD1 xor esi, esi
        CallAt(c, R32(0x92268Cu), 0x0066FCD9);  // 0066FCD3 call [0x0092268C]
        c.esp = c.esp + 0x8u;  // 0066FCD9 add esp, 0x08
    }
    Push(c, 0x3DCCCCCDu);  // 0066FCDC push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0066FCE6);  // 0066FCE1 call 0x0011E4F0
    c.eax = R32(c.esp + 0x24u);  // 0066FCE6 mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0066FCEA add esp, 0x04
    c.ebp = c.ebp + 1u;  // 0066FCED inc ebp
    c.ecx = 0u;  // 0066FCEE xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.ebp) < int32_t(c.eax)) ? 1u : 0u);  // 0066FCF2 setl cl
    if (c.ecx != c.ebx) goto loc_0066FC38;  // 0066FCF7 jnz 0x0066FC38
loc_0066FCFD:
    c.ecx = R32(0x921F4Cu);  // 0066FCFD mov ecx, [0x00921F4C]
    if (uint32_t(R8(c.ecx + 0x8B0u)) == (c.ebx & 0xFF)) {  // 0066FD09 jnz 0x0066FD25
        c.eax = 0x6F2CF250u;  // 0066FD0B mov eax, 0x6F2CF250
        Push(c, c.eax);  // 0066FD10 push eax
        Push(c, c.ecx);  // 0066FD11 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 0066FD12 mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 0066FD15 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0066FD17 mov [esp+0x1C], esp
        W32(c.eax, c.ecx);  // 0066FD1B mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0066FD22);  // 0066FD1D call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0066FD22 add esp, 0x08
    }
    Push(c, 0x8141F8u);  // 0066FD25 push 0x8141F8
    c.ecx = c.esp + 0x14u;  // 0066FD2A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0066FD33);  // 0066FD2E call 0x0011EB50
    Push(c, c.ebx);  // 0066FD33 push ebx
    c.edx = c.esp + 0x1Cu;  // 0066FD34 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0066FD38 push edx
    c.eax = 0x2D36ED4Eu;  // 0066FD39 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0066FD3E push eax
    c.eax = c.esp + 0x1Cu;  // 0066FD3F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0066FD43 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 0066FD44 mov byte ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011F5D0, 0x0066FD4E);  // 0066FD49 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0066FD4E add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0066FD51 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0066FD55 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0066FD5E);  // 0066FD59 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 0066FD5E mov eax, [esp+0x20]
    c.ecx = 0u;  // 0066FD62 xor ecx, ecx
    c.ebp = 0u;  // 0066FD64 xor ebp, ebp
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0066FD68 setnle cl
    if (c.ecx == c.ebx) goto loc_0066FE38;  // 0066FD6D jz 0x0066FE38
loc_0066FD73:
    if (c.ebp < c.eax) {  // 0066FD75 jnb 0x0066FD80
        c.ecx = R32(c.esp + 0x18u);  // 0066FD77 mov ecx, [esp+0x18]
        c.eax = c.ecx + c.ebp * 4;  // 0066FD7B lea eax, [ecx+ebp*4]
        goto loc_0066FD98;  // 0066FD7E jmp 0x0066FD98
    }
    c.eax = c.ebp + 0x1u;  // 0066FD80 lea eax, [ebp+0x01]
    c.edx = c.eax + 0x3u;  // 0066FD83 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0066FD86 push edx
    Push(c, c.eax);  // 0066FD87 push eax
    c.ecx = c.esp + 0x20u;  // 0066FD88 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0066FD91);  // 0066FD8C call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0066FD91 mov eax, [esp+0x18]
    c.eax = c.eax + c.ebp * 4;  // 0066FD95 lea eax, [eax+ebp*4]
loc_0066FD98:
    c.eax = R32(c.eax);  // 0066FD98 mov eax, [eax]
    Push(c, c.ebx);  // 0066FD9A push ebx
    Push(c, c.eax);  // 0066FD9B push eax
    CallAt(c, R32(0x922520u), 0x0066FDA2);  // 0066FD9C call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0066FDA2 add esp, 0x08
    Push(c, 0x8141E4u);  // 0066FDA5 push 0x8141E4
    c.ecx = c.esp + 0x14u;  // 0066FDAA lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0066FDAE mov edi, eax
    CallAt(c, 0x0011EB50, 0x0066FDB5);  // 0066FDB0 call 0x0011EB50
    Push(c, c.ecx);  // 0066FDB5 push ecx
    c.edx = c.esp + 0x14u;  // 0066FDB6 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0066FDBA mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0066FDBC mov [esp+0x18], esp
    Push(c, c.edx);  // 0066FDC0 push edx
    W8(c.esp + 0x34u, uint8_t(0x4u));  // 0066FDC1 mov byte ptr [esp+0x34], 0x04
    CallAt(c, 0x0011D5E0, 0x0066FDCB);  // 0066FDC6 call 0x0011D5E0
    Push(c, c.edi);  // 0066FDCB push edi
    CallAt(c, R32(0x922B54u), 0x0066FDD2);  // 0066FDCC call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0066FDD2 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0066FDD5 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0066FDD9 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0066FDE2);  // 0066FDDD call 0x0011D640
    Push(c, c.ebx);  // 0066FDE2 push ebx
    Push(c, c.edi);  // 0066FDE3 push edi
    CallAt(c, R32(0x922D24u), 0x0066FDEA);  // 0066FDE4 call [0x00922D24]
    Push(c, 0x3F400000u);  // 0066FDEA push 0x3F400000
    Push(c, c.edi);  // 0066FDEF push edi
    CallAt(c, R32(0x922C5Cu), 0x0066FDF6);  // 0066FDF0 call [0x00922C5C]
    c.esp = c.esp + 0x10u;  // 0066FDF6 add esp, 0x10
    c.esi = c.esi + 1u;  // 0066FDF9 inc esi
    if (c.esi == 0x3u) {  // 0066FDFD jnz 0x0066FE17
        c.eax = R32(0x921F4Cu);  // 0066FDFF mov eax, [0x00921F4C]
        c.eax = R32(c.eax + 0x7F8u);  // 0066FE04 mov eax, [eax+0x7F8]
        Push(c, c.eax);  // 0066FE0A push eax
        Push(c, c.edi);  // 0066FE0B push edi
        c.esi = 0u;  // 0066FE0C xor esi, esi
        CallAt(c, R32(0x92268Cu), 0x0066FE14);  // 0066FE0E call [0x0092268C]
        c.esp = c.esp + 0x8u;  // 0066FE14 add esp, 0x08
    }
    Push(c, 0x3DCCCCCDu);  // 0066FE17 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0066FE21);  // 0066FE1C call 0x0011E4F0
    c.eax = R32(c.esp + 0x24u);  // 0066FE21 mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0066FE25 add esp, 0x04
    c.ebp = c.ebp + 1u;  // 0066FE28 inc ebp
    c.ecx = 0u;  // 0066FE29 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.ebp) < int32_t(c.eax)) ? 1u : 0u);  // 0066FE2D setl cl
    if (c.ecx != c.ebx) goto loc_0066FD73;  // 0066FE32 jnz 0x0066FD73
loc_0066FE38:
    c.ecx = R32(0x921F4Cu);  // 0066FE38 mov ecx, [0x00921F4C]
    if (uint32_t(R8(c.ecx + 0x8A4u)) == (c.ebx & 0xFF)) {  // 0066FE44 jnz 0x0066FE60
        c.eax = 0x6F2CF253u;  // 0066FE46 mov eax, 0x6F2CF253
        Push(c, c.eax);  // 0066FE4B push eax
        Push(c, c.ecx);  // 0066FE4C push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 0066FE4D mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 0066FE50 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0066FE52 mov [esp+0x1C], esp
        W32(c.eax, c.ecx);  // 0066FE56 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0066FE5D);  // 0066FE58 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0066FE5D add esp, 0x08
    }
    Push(c, 0x813930u);  // 0066FE60 push 0x813930
    c.ecx = c.esp + 0x14u;  // 0066FE65 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0066FE6E);  // 0066FE69 call 0x0011EB50
    Push(c, c.ebx);  // 0066FE6E push ebx
    c.edx = c.esp + 0x1Cu;  // 0066FE6F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0066FE73 push edx
    c.eax = 0x2D36ED4Eu;  // 0066FE74 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0066FE79 push eax
    c.eax = c.esp + 0x1Cu;  // 0066FE7A lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0066FE7E push eax
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 0066FE7F mov byte ptr [esp+0x3C], 0x05
    CallAt(c, 0x0011F5D0, 0x0066FE89);  // 0066FE84 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0066FE89 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0066FE8C lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0066FE90 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0066FE99);  // 0066FE94 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0066FE99 mov ecx, [esp+0x20]
    c.eax = 0u;  // 0066FE9D xor eax, eax
    c.ebp = 0u;  // 0066FE9F xor ebp, ebp
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0066FEA3 setnle al
    if (c.eax == c.ebx) goto loc_0066FF75;  // 0066FEA8 jz 0x0066FF75
    c.edi = c.edi;  // 0066FEAE mov edi, edi
loc_0066FEB0:
    if (c.ebp < c.ecx) {  // 0066FEB2 jnb 0x0066FEBD
        c.ecx = R32(c.esp + 0x18u);  // 0066FEB4 mov ecx, [esp+0x18]
        c.eax = c.ecx + c.ebp * 4;  // 0066FEB8 lea eax, [ecx+ebp*4]
        goto loc_0066FED5;  // 0066FEBB jmp 0x0066FED5
    }
    c.eax = c.ebp + 0x1u;  // 0066FEBD lea eax, [ebp+0x01]
    c.edx = c.eax + 0x3u;  // 0066FEC0 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0066FEC3 push edx
    Push(c, c.eax);  // 0066FEC4 push eax
    c.ecx = c.esp + 0x20u;  // 0066FEC5 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0066FECE);  // 0066FEC9 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0066FECE mov eax, [esp+0x18]
    c.eax = c.eax + c.ebp * 4;  // 0066FED2 lea eax, [eax+ebp*4]
loc_0066FED5:
    c.eax = R32(c.eax);  // 0066FED5 mov eax, [eax]
    Push(c, c.ebx);  // 0066FED7 push ebx
    Push(c, c.eax);  // 0066FED8 push eax
    CallAt(c, R32(0x922520u), 0x0066FEDF);  // 0066FED9 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0066FEDF add esp, 0x08
    Push(c, 0x813940u);  // 0066FEE2 push 0x813940
    c.ecx = c.esp + 0x14u;  // 0066FEE7 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0066FEEB mov edi, eax
    CallAt(c, 0x0011EB50, 0x0066FEF2);  // 0066FEED call 0x0011EB50
    Push(c, c.ecx);  // 0066FEF2 push ecx
    c.edx = c.esp + 0x14u;  // 0066FEF3 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0066FEF7 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0066FEF9 mov [esp+0x18], esp
    Push(c, c.edx);  // 0066FEFD push edx
    W8(c.esp + 0x34u, uint8_t(0x6u));  // 0066FEFE mov byte ptr [esp+0x34], 0x06
    CallAt(c, 0x0011D5E0, 0x0066FF08);  // 0066FF03 call 0x0011D5E0
    Push(c, c.edi);  // 0066FF08 push edi
    CallAt(c, R32(0x922B54u), 0x0066FF0F);  // 0066FF09 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0066FF0F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0066FF12 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0066FF16 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0066FF1F);  // 0066FF1A call 0x0011D640
    Push(c, c.ebx);  // 0066FF1F push ebx
    Push(c, c.edi);  // 0066FF20 push edi
    CallAt(c, R32(0x922D24u), 0x0066FF27);  // 0066FF21 call [0x00922D24]
    Push(c, 0x3F400000u);  // 0066FF27 push 0x3F400000
    Push(c, c.edi);  // 0066FF2C push edi
    CallAt(c, R32(0x922C5Cu), 0x0066FF33);  // 0066FF2D call [0x00922C5C]
    c.esp = c.esp + 0x10u;  // 0066FF33 add esp, 0x10
    c.esi = c.esi + 1u;  // 0066FF36 inc esi
    if (c.esi == 0x3u) {  // 0066FF3A jnz 0x0066FF54
        c.eax = R32(0x921F4Cu);  // 0066FF3C mov eax, [0x00921F4C]
        c.eax = R32(c.eax + 0x7F8u);  // 0066FF41 mov eax, [eax+0x7F8]
        Push(c, c.eax);  // 0066FF47 push eax
        Push(c, c.edi);  // 0066FF48 push edi
        c.esi = 0u;  // 0066FF49 xor esi, esi
        CallAt(c, R32(0x92268Cu), 0x0066FF51);  // 0066FF4B call [0x0092268C]
        c.esp = c.esp + 0x8u;  // 0066FF51 add esp, 0x08
    }
    Push(c, 0x3DCCCCCDu);  // 0066FF54 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0066FF5E);  // 0066FF59 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x24u);  // 0066FF5E mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0066FF62 add esp, 0x04
    c.ebp = c.ebp + 1u;  // 0066FF65 inc ebp
    c.eax = 0u;  // 0066FF66 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(c.ecx)) ? 1u : 0u);  // 0066FF6A setl al
    if (c.eax != c.ebx) goto loc_0066FEB0;  // 0066FF6F jnz 0x0066FEB0
loc_0066FF75:
    c.ecx = R32(0x921F4Cu);  // 0066FF75 mov ecx, [0x00921F4C]
    if (uint32_t(R8(c.ecx + 0x8F8u)) == (c.ebx & 0xFF)) {  // 0066FF81 jnz 0x0066FF9D
        c.eax = 0x6F2CF252u;  // 0066FF83 mov eax, 0x6F2CF252
        Push(c, c.eax);  // 0066FF88 push eax
        Push(c, c.ecx);  // 0066FF89 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 0066FF8A mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 0066FF8D mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0066FF8F mov [esp+0x1C], esp
        W32(c.eax, c.ecx);  // 0066FF93 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0066FF9A);  // 0066FF95 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0066FF9A add esp, 0x08
    }
    Push(c, 0x813968u);  // 0066FF9D push 0x813968
    c.ecx = c.esp + 0x14u;  // 0066FFA2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0066FFAB);  // 0066FFA6 call 0x0011EB50
    Push(c, c.ebx);  // 0066FFAB push ebx
    c.edx = c.esp + 0x1Cu;  // 0066FFAC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0066FFB0 push edx
    c.eax = 0x2D36ED4Eu;  // 0066FFB1 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0066FFB6 push eax
    c.eax = c.esp + 0x1Cu;  // 0066FFB7 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0066FFBB push eax
    W8(c.esp + 0x3Cu, uint8_t(0x7u));  // 0066FFBC mov byte ptr [esp+0x3C], 0x07
    CallAt(c, 0x0011F5D0, 0x0066FFC6);  // 0066FFC1 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0066FFC6 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0066FFC9 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0066FFCD mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0066FFD6);  // 0066FFD1 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0066FFD6 mov ecx, [esp+0x20]
    c.eax = 0u;  // 0066FFDA xor eax, eax
    c.ebp = 0u;  // 0066FFDC xor ebp, ebp
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0066FFE0 setnle al
    if (c.eax == c.ebx) goto loc_006700B5;  // 0066FFE5 jz 0x006700B5
    goto loc_0066FFF0;  // 0066FFEB jmp 0x0066FFF0
loc_0066FFF0:
    if (c.ebp < c.ecx) {  // 0066FFF2 jnb 0x0066FFFD
        c.ecx = R32(c.esp + 0x18u);  // 0066FFF4 mov ecx, [esp+0x18]
        c.eax = c.ecx + c.ebp * 4;  // 0066FFF8 lea eax, [ecx+ebp*4]
        goto loc_00670015;  // 0066FFFB jmp 0x00670015
    }
    c.eax = c.ebp + 0x1u;  // 0066FFFD lea eax, [ebp+0x01]
    c.edx = c.eax + 0x3u;  // 00670000 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00670003 push edx
    Push(c, c.eax);  // 00670004 push eax
    c.ecx = c.esp + 0x20u;  // 00670005 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0067000E);  // 00670009 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0067000E mov eax, [esp+0x18]
    c.eax = c.eax + c.ebp * 4;  // 00670012 lea eax, [eax+ebp*4]
loc_00670015:
    c.eax = R32(c.eax);  // 00670015 mov eax, [eax]
    Push(c, c.ebx);  // 00670017 push ebx
    Push(c, c.eax);  // 00670018 push eax
    CallAt(c, R32(0x922520u), 0x0067001F);  // 00670019 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0067001F add esp, 0x08
    Push(c, 0x813978u);  // 00670022 push 0x813978
    c.ecx = c.esp + 0x14u;  // 00670027 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0067002B mov edi, eax
    CallAt(c, 0x0011EB50, 0x00670032);  // 0067002D call 0x0011EB50
    Push(c, c.ecx);  // 00670032 push ecx
    c.edx = c.esp + 0x14u;  // 00670033 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00670037 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00670039 mov [esp+0x18], esp
    Push(c, c.edx);  // 0067003D push edx
    W8(c.esp + 0x34u, uint8_t(0x8u));  // 0067003E mov byte ptr [esp+0x34], 0x08
    CallAt(c, 0x0011D5E0, 0x00670048);  // 00670043 call 0x0011D5E0
    Push(c, c.edi);  // 00670048 push edi
    CallAt(c, R32(0x922B54u), 0x0067004F);  // 00670049 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0067004F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00670052 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00670056 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0067005F);  // 0067005A call 0x0011D640
    Push(c, c.ebx);  // 0067005F push ebx
    Push(c, c.edi);  // 00670060 push edi
    CallAt(c, R32(0x922D24u), 0x00670067);  // 00670061 call [0x00922D24]
    Push(c, 0x3F400000u);  // 00670067 push 0x3F400000
    Push(c, c.edi);  // 0067006C push edi
    CallAt(c, R32(0x922C5Cu), 0x00670073);  // 0067006D call [0x00922C5C]
    c.esp = c.esp + 0x10u;  // 00670073 add esp, 0x10
    c.esi = c.esi + 1u;  // 00670076 inc esi
    if (c.esi == 0x3u) {  // 0067007A jnz 0x00670094
        c.eax = R32(0x921F4Cu);  // 0067007C mov eax, [0x00921F4C]
        c.eax = R32(c.eax + 0x7F8u);  // 00670081 mov eax, [eax+0x7F8]
        Push(c, c.eax);  // 00670087 push eax
        Push(c, c.edi);  // 00670088 push edi
        c.esi = 0u;  // 00670089 xor esi, esi
        CallAt(c, R32(0x92268Cu), 0x00670091);  // 0067008B call [0x0092268C]
        c.esp = c.esp + 0x8u;  // 00670091 add esp, 0x08
    }
    Push(c, 0x3DCCCCCDu);  // 00670094 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0067009E);  // 00670099 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x24u);  // 0067009E mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 006700A2 add esp, 0x04
    c.ebp = c.ebp + 1u;  // 006700A5 inc ebp
    c.eax = 0u;  // 006700A6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(c.ecx)) ? 1u : 0u);  // 006700AA setl al
    if (c.eax != c.ebx) goto loc_0066FFF0;  // 006700AF jnz 0x0066FFF0
loc_006700B5:
    c.eax = R32(c.esp + 0x18u);  // 006700B5 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 006700BB mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 006700C3 jz 0x006700CE
        Push(c, c.eax);  // 006700C5 push eax
        CallAt(c, 0x002F5E10, 0x006700CB);  // 006700C6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006700CB add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 006700CE mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 006700D2 pop edi
    c.esi = Pop(c);  // 006700D3 pop esi
    c.ebp = Pop(c);  // 006700D4 pop ebp
    W32(c.fs_base, c.ecx);  // 006700D5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006700DC pop ebx
    c.esp = c.esp + 0x20u;  // 006700DD add esp, 0x20
    return Ret(c);  // 006700E0 ret
}

// BroLvl_troina_Event3MgNests (00670770): calls the script interface's GScr_GetEntArray ("event3_mg_nest_b"), DynArray_Resize, the script interface's GScr_GetEntArray ("balcony_target_3"), DynArray_Resize, the script interface's GScr_GetEntArray ("event3_mg_nest_c"), DynArray_Resize, the script interface's GScr_GetEntArray ("balcony_target_2"), DynArray_Resize, the script interface's GScr_GetEntArray ("event3_mg_nest_d"), DynArray_Resize, the script interface's GScr_GetEntArray ("balcony_target_1"), DynArray_Resize (2 times), the script interface's GScr_ForceSpawn, the script interface's GScr_IsAlive, DynArray_Resize, ScrCall_ScrEnt_GetTargetname, the script interface's ScrEnt_SetTargetname ("_spawned"), the script interface's ScrEnt_SetGroupname ("blockade_germans"), the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_d4, the script interface's ScrSentient_SetFloat_18, the script interface's ScrEnt_SetHealth, Scr_Wait, Scr_GetEntArray ("blockade_germans"), DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's GScr_SetGoalEntity, DynArray_Resize, the script interface's ScrActor_SetRef_12a0, Scr_Free (3 times); sets to 1 the byte +0x50 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_troina_Event3MgNests(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00670770 push 0xFFFFFFFF
    Push(c, 0x359984u);  // 00670772 push 0x359984
    c.eax = R32(c.fs_base);  // 00670777 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067077D push eax
    W32(c.fs_base, c.esp);  // 0067077E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00670785 sub esp, 0x38
    Push(c, c.ebx);  // 00670788 push ebx
    Push(c, c.ebp);  // 00670789 push ebp
    c.ebp = 0u;  // 0067078A xor ebp, ebp
    Push(c, c.esi);  // 0067078C push esi
    Push(c, c.edi);  // 0067078D push edi
    W32(c.esp + 0x30u, c.ebp);  // 0067078E mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 00670792 mov [esp+0x34], ebp
    W32(c.esp + 0x38u, c.ebp);  // 00670796 mov [esp+0x38], ebp
    W32(c.esp + 0x50u, c.ebp);  // 0067079A mov [esp+0x50], ebp
    W32(c.esp + 0x24u, c.ebp);  // 0067079E mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 006707A2 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 006707A6 mov [esp+0x2C], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 006707AA mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 006707AE mov [esp+0x40], ebp
    W32(c.esp + 0x44u, c.ebp);  // 006707B2 mov [esp+0x44], ebp
    c.ebx = 0x2u;  // 006707B6 mov ebx, 0x02
    Push(c, 0x8142C4u);  // 006707BB push 0x8142C4
    c.ecx = c.esp + 0x14u;  // 006707C0 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 006707C4 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011EB50, 0x006707CD);  // 006707C8 call 0x0011EB50
    Push(c, c.ebp);  // 006707CD push ebp
    Push(c, c.ebp);  // 006707CE push ebp
    Push(c, c.ebp);  // 006707CF push ebp
    c.eax = c.esp + 0x1Cu;  // 006707D0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006707D4 push 0xD786B4C
    Push(c, c.eax);  // 006707D9 push eax
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 006707DA mov byte ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221C4u), 0x006707E5);  // 006707DF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006707E5 add esp, 0x14
    Push(c, 0x4u);  // 006707E8 push 0x04
    Push(c, 0x1u);  // 006707EA push 0x01
    c.ecx = c.esp + 0x38u;  // 006707EC lea ecx, [esp+0x38]
    c.esi = c.eax;  // 006707F0 mov esi, eax
    CallAt(c, 0x00015A90, 0x006707F7);  // 006707F2 call 0x00015A90
    c.edi = R32(c.esp + 0x30u);  // 006707F7 mov edi, [esp+0x30]
    c.ecx = c.esp + 0x10u;  // 006707FB lea ecx, [esp+0x10]
    W32(c.edi, c.esi);  // 006707FF mov [edi], esi
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00670801 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x0067080A);  // 00670805 call 0x0011D640
    Push(c, 0x8142B0u);  // 0067080A push 0x8142B0
    c.ecx = c.esp + 0x14u;  // 0067080F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00670818);  // 00670813 call 0x0011EB50
    Push(c, c.ebp);  // 00670818 push ebp
    Push(c, c.ebp);  // 00670819 push ebp
    Push(c, c.ebp);  // 0067081A push ebp
    c.ecx = c.esp + 0x1Cu;  // 0067081B lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0067081F push 0xD786B4C
    Push(c, c.ecx);  // 00670824 push ecx
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 00670825 mov byte ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9221C4u), 0x00670830);  // 0067082A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00670830 add esp, 0x14
    Push(c, 0x4u);  // 00670833 push 0x04
    Push(c, 0x1u);  // 00670835 push 0x01
    c.ecx = c.esp + 0x44u;  // 00670837 lea ecx, [esp+0x44]
    c.esi = c.eax;  // 0067083B mov esi, eax
    CallAt(c, 0x00015A90, 0x00670842);  // 0067083D call 0x00015A90
    c.edx = R32(c.esp + 0x3Cu);  // 00670842 mov edx, [esp+0x3C]
    c.ecx = c.esp + 0x10u;  // 00670846 lea ecx, [esp+0x10]
    W32(c.edx, c.esi);  // 0067084A mov [edx], esi
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 0067084C mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00670855);  // 00670850 call 0x0011D640
    Push(c, 0x81429Cu);  // 00670855 push 0x81429C
    c.ecx = c.esp + 0x14u;  // 0067085A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00670863);  // 0067085E call 0x0011EB50
    Push(c, c.ebp);  // 00670863 push ebp
    Push(c, c.ebp);  // 00670864 push ebp
    Push(c, c.ebp);  // 00670865 push ebp
    c.eax = c.esp + 0x1Cu;  // 00670866 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0067086A push 0xD786B4C
    Push(c, c.eax);  // 0067086F push eax
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 00670870 mov byte ptr [esp+0x64], 0x05
    CallAt(c, R32(0x9221C4u), 0x0067087B);  // 00670875 call [0x009221C4]
    c.esi = c.eax;  // 0067087B mov esi, eax
    c.eax = R32(c.esp + 0x4Cu);  // 0067087D mov eax, [esp+0x4C]
    c.esp = c.esp + 0x14u;  // 00670881 add esp, 0x14
    if (c.eax > 0x1u) {  // 00670887 jbe 0x0067088E
        c.eax = c.edi + 0x4u;  // 00670889 lea eax, [edi+0x04]
        goto loc_006708A1;  // 0067088C jmp 0x006708A1
    }
    Push(c, 0x5u);  // 0067088E push 0x05
    Push(c, c.ebx);  // 00670890 push ebx
    c.ecx = c.esp + 0x38u;  // 00670891 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x0067089A);  // 00670895 call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 0067089A mov eax, [esp+0x30]
    c.eax = c.eax + 0x4u;  // 0067089E add eax, 0x04
loc_006708A1:
    c.ecx = c.esp + 0x10u;  // 006708A1 lea ecx, [esp+0x10]
    W32(c.eax, c.esi);  // 006708A5 mov [eax], esi
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 006708A7 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x006708B0);  // 006708AB call 0x0011D640
    Push(c, 0x814288u);  // 006708B0 push 0x814288
    c.ecx = c.esp + 0x14u;  // 006708B5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006708BE);  // 006708B9 call 0x0011EB50
    Push(c, c.ebp);  // 006708BE push ebp
    Push(c, c.ebp);  // 006708BF push ebp
    Push(c, c.ebp);  // 006708C0 push ebp
    c.ecx = c.esp + 0x1Cu;  // 006708C1 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006708C5 push 0xD786B4C
    Push(c, c.ecx);  // 006708CA push ecx
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 006708CB mov byte ptr [esp+0x64], 0x06
    CallAt(c, R32(0x9221C4u), 0x006708D6);  // 006708D0 call [0x009221C4]
    c.esi = c.eax;  // 006708D6 mov esi, eax
    c.eax = R32(c.esp + 0x58u);  // 006708D8 mov eax, [esp+0x58]
    c.edi = 0x1u;  // 006708DC mov edi, 0x01
    c.esp = c.esp + 0x14u;  // 006708E1 add esp, 0x14
    if (c.eax <= c.edi) {  // 006708E6 jnbe 0x006708F4
        Push(c, 0x5u);  // 006708E8 push 0x05
        Push(c, c.ebx);  // 006708EA push ebx
        c.ecx = c.esp + 0x44u;  // 006708EB lea ecx, [esp+0x44]
        CallAt(c, 0x00015A90, 0x006708F4);  // 006708EF call 0x00015A90
    }
    c.eax = R32(c.esp + 0x3Cu);  // 006708F4 mov eax, [esp+0x3C]
    c.eax = c.eax + 0x4u;  // 006708F8 add eax, 0x04
    c.ecx = c.esp + 0x10u;  // 006708FB lea ecx, [esp+0x10]
    W32(c.eax, c.esi);  // 006708FF mov [eax], esi
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00670901 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x0067090A);  // 00670905 call 0x0011D640
    Push(c, 0x814274u);  // 0067090A push 0x814274
    c.ecx = c.esp + 0x14u;  // 0067090F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00670918);  // 00670913 call 0x0011EB50
    Push(c, c.ebp);  // 00670918 push ebp
    Push(c, c.ebp);  // 00670919 push ebp
    Push(c, c.ebp);  // 0067091A push ebp
    c.edx = c.esp + 0x1Cu;  // 0067091B lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0067091F push 0xD786B4C
    Push(c, c.edx);  // 00670924 push edx
    W8(c.esp + 0x64u, uint8_t(0x7u));  // 00670925 mov byte ptr [esp+0x64], 0x07
    CallAt(c, R32(0x9221C4u), 0x00670930);  // 0067092A call [0x009221C4]
    c.esi = c.eax;  // 00670930 mov esi, eax
    c.eax = R32(c.esp + 0x4Cu);  // 00670932 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x14u;  // 00670936 add esp, 0x14
    if (c.eax <= c.ebx) {  // 0067093B jnbe 0x0067094A
        Push(c, 0x6u);  // 0067093D push 0x06
        Push(c, 0x3u);  // 0067093F push 0x03
        c.ecx = c.esp + 0x38u;  // 00670941 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x0067094A);  // 00670945 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x30u);  // 0067094A mov eax, [esp+0x30]
    c.eax = c.eax + 0x8u;  // 0067094E add eax, 0x08
    c.ecx = c.esp + 0x10u;  // 00670951 lea ecx, [esp+0x10]
    W32(c.eax, c.esi);  // 00670955 mov [eax], esi
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00670957 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00670960);  // 0067095B call 0x0011D640
    Push(c, 0x81422Cu);  // 00670960 push 0x81422C
    c.ecx = c.esp + 0x14u;  // 00670965 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067096E);  // 00670969 call 0x0011EB50
    Push(c, c.ebp);  // 0067096E push ebp
    Push(c, c.ebp);  // 0067096F push ebp
    Push(c, c.ebp);  // 00670970 push ebp
    c.eax = c.esp + 0x1Cu;  // 00670971 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00670975 push 0xD786B4C
    Push(c, c.eax);  // 0067097A push eax
    W8(c.esp + 0x64u, uint8_t(0x8u));  // 0067097B mov byte ptr [esp+0x64], 0x08
    CallAt(c, R32(0x9221C4u), 0x00670986);  // 00670980 call [0x009221C4]
    c.esi = c.eax;  // 00670986 mov esi, eax
    c.eax = R32(c.esp + 0x58u);  // 00670988 mov eax, [esp+0x58]
    c.esp = c.esp + 0x14u;  // 0067098C add esp, 0x14
    if (c.eax <= c.ebx) {  // 00670991 jnbe 0x006709A0
        Push(c, 0x6u);  // 00670993 push 0x06
        Push(c, 0x3u);  // 00670995 push 0x03
        c.ecx = c.esp + 0x44u;  // 00670997 lea ecx, [esp+0x44]
        CallAt(c, 0x00015A90, 0x006709A0);  // 0067099B call 0x00015A90
    }
    c.eax = R32(c.esp + 0x3Cu);  // 006709A0 mov eax, [esp+0x3C]
    c.eax = c.eax + 0x8u;  // 006709A4 add eax, 0x08
    c.ecx = c.esp + 0x10u;  // 006709A7 lea ecx, [esp+0x10]
    W32(c.eax, c.esi);  // 006709AB mov [eax], esi
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 006709AD mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x006709B6);  // 006709B1 call 0x0011D640
    c.edx = R32(c.esp + 0x38u);  // 006709B6 mov edx, [esp+0x38]
    c.eax = 0u;  // 006709BA xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 006709BE setnle al
    if (c.eax == c.ebp) goto loc_00670B45;  // 006709C3 jz 0x00670B45
    W32(c.esp + 0x10u, c.ebp);  // 006709C9 mov [esp+0x10], ebp
    goto loc_006709D3;  // 006709CD jmp 0x006709D3
loc_006709CF:
    c.ebp = R32(c.esp + 0x10u);  // 006709CF mov ebp, [esp+0x10]
loc_006709D3:
    c.ecx = R32(c.esp + 0x38u);  // 006709D3 mov ecx, [esp+0x38]
    c.eax = c.edi - 0x1u;  // 006709D7 lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 006709DC jnb 0x006709E6
        c.ecx = R32(c.esp + 0x30u);  // 006709DE mov ecx, [esp+0x30]
        c.ebp = c.ebp + c.ecx;  // 006709E2 add ebp, ecx
        goto loc_006709FA;  // 006709E4 jmp 0x006709FA
    }
    c.edx = c.edi + 0x3u;  // 006709E6 lea edx, [edi+0x03]
    Push(c, c.edx);  // 006709E9 push edx
    Push(c, c.edi);  // 006709EA push edi
    c.ecx = c.esp + 0x38u;  // 006709EB lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x006709F4);  // 006709EF call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 006709F4 mov eax, [esp+0x30]
    c.ebp = c.ebp + c.eax;  // 006709F8 add ebp, eax
loc_006709FA:
    c.eax = c.ebp;  // 006709FA mov eax, ebp
    c.eax = R32(c.eax);  // 006709FC mov eax, [eax]
    Push(c, 0x0u);  // 006709FE push 0x00
    Push(c, c.eax);  // 00670A00 push eax
    CallAt(c, R32(0x922520u), 0x00670A07);  // 00670A01 call [0x00922520]
    c.esi = c.eax;  // 00670A07 mov esi, eax
    Push(c, c.esi);  // 00670A09 push esi
    CallAt(c, R32(0x922214u), 0x00670A10);  // 00670A0A call [0x00922214]
    c.esp = c.esp + 0xCu;  // 00670A10 add esp, 0x0C
    if (c.eax == 0) goto loc_00670B1F;  // 00670A15 jz 0x00670B1F
    Push(c, c.esi);  // 00670A1B push esi
    CallAt(c, R32(0x922210u), 0x00670A22);  // 00670A1C call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00670A22 add esp, 0x04
    if (c.eax == 0) goto loc_00670B1F;  // 00670A27 jz 0x00670B1F
    c.ecx = R32(c.esp + 0x38u);  // 00670A2D mov ecx, [esp+0x38]
    c.eax = c.edi - 0x1u;  // 00670A31 lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 00670A36 jnb 0x00670A3C
        c.ecx = c.ebp;  // 00670A38 mov ecx, ebp
        goto loc_00670A55;  // 00670A3A jmp 0x00670A55
    }
    c.ecx = c.edi + 0x3u;  // 00670A3C lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 00670A3F push ecx
    Push(c, c.edi);  // 00670A40 push edi
    c.ecx = c.esp + 0x38u;  // 00670A41 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x00670A4A);  // 00670A45 call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 00670A4A mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x10u);  // 00670A4E mov eax, [esp+0x10]
    c.ecx = c.eax + c.edx * 1;  // 00670A52 lea ecx, [eax+edx*1]
loc_00670A55:
    c.edx = c.esp + 0x1Cu;  // 00670A55 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00670A59 push edx
    CallAt(c, 0x00119EF0, 0x00670A5F);  // 00670A5A call 0x00119EF0
    Push(c, 0x814268u);  // 00670A5F push 0x814268
    Push(c, c.eax);  // 00670A64 push eax
    c.eax = c.esp + 0x20u;  // 00670A65 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00670A69 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x9u));  // 00670A6A mov byte ptr [esp+0x5C], 0x09
    CallAt(c, 0x0011EEC0, 0x00670A74);  // 00670A6F call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 00670A74 add esp, 0x08
    c.ecx = c.esp;  // 00670A77 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00670A79 mov [esp+0x24], esp
    Push(c, c.eax);  // 00670A7D push eax
    W8(c.esp + 0x58u, uint8_t(0xAu));  // 00670A7E mov byte ptr [esp+0x58], 0x0A
    CallAt(c, 0x0011D5E0, 0x00670A88);  // 00670A83 call 0x0011D5E0
    Push(c, c.esi);  // 00670A88 push esi
    CallAt(c, R32(0x922B54u), 0x00670A8F);  // 00670A89 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00670A8F add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00670A92 lea ecx, [esp+0x18]
    W8(c.esp + 0x50u, uint8_t(0x9u));  // 00670A96 mov byte ptr [esp+0x50], 0x09
    CallAt(c, 0x0011D640, 0x00670AA0);  // 00670A9B call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00670AA0 lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00670AA4 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00670AAD);  // 00670AA8 call 0x0011D640
    Push(c, 0x814254u);  // 00670AAD push 0x814254
    c.ecx = c.esp + 0x18u;  // 00670AB2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00670ABB);  // 00670AB6 call 0x0011EB50
    Push(c, c.ecx);  // 00670ABB push ecx
    c.edx = c.esp + 0x18u;  // 00670ABC lea edx, [esp+0x18]
    c.ecx = c.esp;  // 00670AC0 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00670AC2 mov [esp+0x24], esp
    Push(c, c.edx);  // 00670AC6 push edx
    W8(c.esp + 0x58u, uint8_t(0xBu));  // 00670AC7 mov byte ptr [esp+0x58], 0x0B
    CallAt(c, 0x0011D5E0, 0x00670AD1);  // 00670ACC call 0x0011D5E0
    Push(c, c.esi);  // 00670AD1 push esi
    CallAt(c, R32(0x922C1Cu), 0x00670AD8);  // 00670AD2 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00670AD8 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00670ADB lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00670ADF mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00670AE8);  // 00670AE3 call 0x0011D640
    Push(c, 0x0u);  // 00670AE8 push 0x00
    Push(c, c.esi);  // 00670AEA push esi
    CallAt(c, R32(0x922D24u), 0x00670AF1);  // 00670AEB call [0x00922D24]
    Push(c, 0x3ECCCCCDu);  // 00670AF1 push 0x3ECCCCCD
    Push(c, c.esi);  // 00670AF6 push esi
    CallAt(c, R32(0x922C5Cu), 0x00670AFD);  // 00670AF7 call [0x00922C5C]
    Push(c, 0x42000000u);  // 00670AFD push 0x42000000
    Push(c, c.esi);  // 00670B02 push esi
    CallAt(c, R32(0x922DF4u), 0x00670B09);  // 00670B03 call [0x00922DF4]
    Push(c, 0xAu);  // 00670B09 push 0x0A
    Push(c, c.esi);  // 00670B0B push esi
    CallAt(c, R32(0x922B94u), 0x00670B12);  // 00670B0C call [0x00922B94]
    Push(c, 0x3DCCCCCDu);  // 00670B12 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00670B1C);  // 00670B17 call 0x0011E4F0
    c.esp = c.esp + 0x24u;  // 00670B1C add esp, 0x24
loc_00670B1F:
    c.esi = R32(c.esp + 0x10u);  // 00670B1F mov esi, [esp+0x10]
    c.edx = R32(c.esp + 0x38u);  // 00670B23 mov edx, [esp+0x38]
    c.edi = c.edi + 1u;  // 00670B27 inc edi
    c.ecx = 0u;  // 00670B28 xor ecx, ecx
    c.esi = c.esi + 0x4u;  // 00670B2A add esi, 0x04
    c.eax = c.edi - 0x1u;  // 00670B2D lea eax, [edi-0x01]
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 00670B32 setl cl
    W32(c.esp + 0x10u, c.esi);  // 00670B35 mov [esp+0x10], esi
    c.eax = c.ecx;  // 00670B39 mov eax, ecx
    if (c.eax != 0) goto loc_006709CF;  // 00670B3D jnz 0x006709CF
    c.ebp = 0u;  // 00670B43 xor ebp, ebp
loc_00670B45:
    Push(c, 0x814254u);  // 00670B45 push 0x814254
    c.ecx = c.esp + 0x18u;  // 00670B4A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00670B53);  // 00670B4E call 0x0011EB50
    Push(c, c.ebp);  // 00670B53 push ebp
    c.edx = c.esp + 0x28u;  // 00670B54 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00670B58 push edx
    c.eax = 0x2D36ED4Eu;  // 00670B59 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00670B5E push eax
    c.eax = c.esp + 0x20u;  // 00670B5F lea eax, [esp+0x20]
    Push(c, c.eax);  // 00670B63 push eax
    W8(c.esp + 0x60u, uint8_t(0xCu));  // 00670B64 mov byte ptr [esp+0x60], 0x0C
    CallAt(c, 0x0011F5D0, 0x00670B6E);  // 00670B69 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00670B6E add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00670B71 lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00670B75 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00670B7E);  // 00670B79 call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 00670B7E mov ecx, [0x00921F4C]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x8D9u)));  // 00670B84 mov al, byte ptr [ecx+0x8D9]
    if ((c.eax & 0xFF) != 0) goto loc_00670CA7;  // 00670B8C jnz 0x00670CA7
    c.ebx = 0x6651B0u;  // 00670B92 mov ebx, 0x6651B0
loc_00670B97:
    c.ecx = R32(c.esp + 0x2Cu);  // 00670B97 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 00670B9B xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00670B9F setnle al
    if (c.eax == c.ebp) goto loc_00670C87;  // 00670BA4 jz 0x00670C87
    c.edi = 0u;  // 00670BAA xor edi, edi
    c.esi = 0x1u;  // 00670BAC mov esi, 0x01
loc_00670BB1:
    c.ebp = c.esi - 0x1u;  // 00670BB1 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00670BB6 jnb 0x00670BC1
        c.edx = R32(c.esp + 0x24u);  // 00670BB8 mov edx, [esp+0x24]
        c.eax = c.edi + c.edx * 1;  // 00670BBC lea eax, [edi+edx*1]
        goto loc_00670BD6;  // 00670BBF jmp 0x00670BD6
    }
    c.eax = c.esi + 0x3u;  // 00670BC1 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00670BC4 push eax
    Push(c, c.esi);  // 00670BC5 push esi
    c.ecx = c.esp + 0x2Cu;  // 00670BC6 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00670BCF);  // 00670BCA call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 00670BCF mov ecx, [esp+0x24]
    c.eax = c.edi + c.ecx * 1;  // 00670BD3 lea eax, [edi+ecx*1]
loc_00670BD6:
    c.eax = R32(c.eax);  // 00670BD6 mov eax, [eax]
    Push(c, c.eax);  // 00670BD8 push eax
    CallAt(c, R32(0x922210u), 0x00670BDF);  // 00670BD9 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00670BDF add esp, 0x04
    if (c.eax == 0) goto loc_00670C69;  // 00670BE4 jz 0x00670C69
    if (c.ebp >= R32(c.esp + 0x44u)) {  // 00670BEE jb 0x00670BFE
        c.ecx = c.esi + 0x3u;  // 00670BF0 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00670BF3 push ecx
        Push(c, c.esi);  // 00670BF4 push esi
        c.ecx = c.esp + 0x44u;  // 00670BF5 lea ecx, [esp+0x44]
        CallAt(c, 0x00015A90, 0x00670BFE);  // 00670BF9 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x3Cu);  // 00670BFE mov edx, [esp+0x3C]
    c.eax = c.edi + c.edx * 1;  // 00670C02 lea eax, [edi+edx*1]
    W32(c.esp + 0x14u, c.eax);  // 00670C05 mov [esp+0x14], eax
    if (c.ebp < R32(c.esp + 0x2Cu)) {  // 00670C0D jnb 0x00670C18
        c.ecx = R32(c.esp + 0x24u);  // 00670C0F mov ecx, [esp+0x24]
        c.eax = c.edi + c.ecx * 1;  // 00670C13 lea eax, [edi+ecx*1]
        goto loc_00670C2C;  // 00670C16 jmp 0x00670C2C
    }
    c.edx = c.esi + 0x3u;  // 00670C18 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00670C1B push edx
    Push(c, c.esi);  // 00670C1C push esi
    c.ecx = c.esp + 0x2Cu;  // 00670C1D lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00670C26);  // 00670C21 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 00670C26 mov eax, [esp+0x24]
    c.eax = c.eax + c.edi;  // 00670C2A add eax, edi
loc_00670C2C:
    c.ebp = R32(c.eax);  // 00670C2C mov ebp, [eax]
    Push(c, 0x10u);  // 00670C2E push 0x10
    CallAt(c, R32(0x922928u), 0x00670C36);  // 00670C30 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00670C36 add esp, 0x04
    if (c.eax != 0) {  // 00670C3B jz 0x00670C54
        c.ecx = R32(c.esp + 0x14u);  // 00670C3D mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4A28u);  // 00670C41 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, c.ebx);  // 00670C47 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.ebp);  // 00670C4A mov [eax+0x08], ebp
        c.edx = R32(c.ecx);  // 00670C4D mov edx, [ecx]
        W32(c.eax + 0xCu, c.edx);  // 00670C4F mov [eax+0x0C], edx
        goto loc_00670C56;  // 00670C52 jmp 0x00670C56
    }
    c.eax = 0u;  // 00670C54 xor eax, eax
loc_00670C56:
    Push(c, 0x0u);  // 00670C56 push 0x00
    Push(c, c.eax);  // 00670C58 push eax
    Push(c, c.ebp);  // 00670C59 push ebp
    Push(c, 0x0u);  // 00670C5A push 0x00
    Push(c, 0x0u);  // 00670C5C push 0x00
    Push(c, 0x0u);  // 00670C5E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00670C66);  // 00670C60 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00670C66 add esp, 0x18
loc_00670C69:
    c.ecx = R32(c.esp + 0x2Cu);  // 00670C69 mov ecx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 00670C6D inc esi
    c.edx = 0u;  // 00670C6E xor edx, edx
    c.eax = c.esi - 0x1u;  // 00670C70 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00670C73 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00670C78 setl dl
    c.eax = c.edx;  // 00670C7B mov eax, edx
    if (c.eax != 0) goto loc_00670BB1;  // 00670C7F jnz 0x00670BB1
    c.ebp = 0u;  // 00670C85 xor ebp, ebp
loc_00670C87:
    Push(c, 0x3F800000u);  // 00670C87 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00670C91);  // 00670C8C call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 00670C91 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8D9u)));  // 00670C96 mov cl, byte ptr [eax+0x8D9]
    c.esp = c.esp + 0x4u;  // 00670C9C add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00670B97;  // 00670CA1 jz 0x00670B97
loc_00670CA7:
    c.ecx = R32(c.esp + 0x2Cu);  // 00670CA7 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 00670CAB xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00670CAF setnle al
    if (c.eax == c.ebp) goto loc_00670D92;  // 00670CB4 jz 0x00670D92
    c.edi = 0u;  // 00670CBA xor edi, edi
    c.esi = 0x1u;  // 00670CBC mov esi, 0x01
loc_00670CC1:
    c.ebx = c.esi - 0x1u;  // 00670CC1 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 00670CC6 jnb 0x00670CD1
        c.ecx = R32(c.esp + 0x24u);  // 00670CC8 mov ecx, [esp+0x24]
        c.eax = c.edi + c.ecx * 1;  // 00670CCC lea eax, [edi+ecx*1]
        goto loc_00670CE5;  // 00670CCF jmp 0x00670CE5
    }
    c.edx = c.esi + 0x3u;  // 00670CD1 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00670CD4 push edx
    Push(c, c.esi);  // 00670CD5 push esi
    c.ecx = c.esp + 0x2Cu;  // 00670CD6 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00670CDF);  // 00670CDA call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 00670CDF mov eax, [esp+0x24]
    c.eax = c.eax + c.edi;  // 00670CE3 add eax, edi
loc_00670CE5:
    c.eax = R32(c.eax);  // 00670CE5 mov eax, [eax]
    Push(c, c.eax);  // 00670CE7 push eax
    CallAt(c, R32(0x922210u), 0x00670CEE);  // 00670CE8 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00670CEE add esp, 0x04
    if (c.eax == 0) goto loc_00670D78;  // 00670CF3 jz 0x00670D78
    if (c.ebx < R32(c.esp + 0x2Cu)) {  // 00670CFD jnb 0x00670D08
        c.ecx = R32(c.esp + 0x24u);  // 00670CFF mov ecx, [esp+0x24]
        c.eax = c.edi + c.ecx * 1;  // 00670D03 lea eax, [edi+ecx*1]
        goto loc_00670D1C;  // 00670D06 jmp 0x00670D1C
    }
    c.edx = c.esi + 0x3u;  // 00670D08 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00670D0B push edx
    Push(c, c.esi);  // 00670D0C push esi
    c.ecx = c.esp + 0x2Cu;  // 00670D0D lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00670D16);  // 00670D11 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 00670D16 mov eax, [esp+0x24]
    c.eax = c.eax + c.edi;  // 00670D1A add eax, edi
loc_00670D1C:
    c.ecx = R32(0x921F4Cu);  // 00670D1C mov ecx, [0x00921F4C]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00670D22 mov ecx, [ecx+0x7F8]
    c.eax = R32(c.eax);  // 00670D28 mov eax, [eax]
    Push(c, c.ecx);  // 00670D2A push ecx
    Push(c, c.eax);  // 00670D2B push eax
    CallAt(c, R32(0x92268Cu), 0x00670D32);  // 00670D2C call [0x0092268C]
    c.eax = R32(c.esp + 0x34u);  // 00670D32 mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 00670D36 add esp, 0x08
    if (c.ebx < c.eax) {  // 00670D3B jnb 0x00670D46
        c.edx = R32(c.esp + 0x24u);  // 00670D3D mov edx, [esp+0x24]
        c.eax = c.edi + c.edx * 1;  // 00670D41 lea eax, [edi+edx*1]
        goto loc_00670D5B;  // 00670D44 jmp 0x00670D5B
    }
    c.eax = c.esi + 0x3u;  // 00670D46 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00670D49 push eax
    Push(c, c.esi);  // 00670D4A push esi
    c.ecx = c.esp + 0x2Cu;  // 00670D4B lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00670D54);  // 00670D4F call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 00670D54 mov ecx, [esp+0x24]
    c.eax = c.edi + c.ecx * 1;  // 00670D58 lea eax, [edi+ecx*1]
loc_00670D5B:
    c.edx = R32(0x921F4Cu);  // 00670D5B mov edx, [0x00921F4C]
    c.edx = R32(c.edx + 0x7F8u);  // 00670D61 mov edx, [edx+0x7F8]
    Push(c, c.ecx);  // 00670D67 push ecx
    c.ecx = c.esp;  // 00670D68 mov ecx, esp
    W32(c.ecx, c.edx);  // 00670D6A mov [ecx], edx
    c.eax = R32(c.eax);  // 00670D6C mov eax, [eax]
    Push(c, c.eax);  // 00670D6E push eax
    CallAt(c, R32(0x922D74u), 0x00670D75);  // 00670D6F call [0x00922D74]
    c.esp = c.esp + 0x8u;  // 00670D75 add esp, 0x08
loc_00670D78:
    c.ecx = R32(c.esp + 0x2Cu);  // 00670D78 mov ecx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 00670D7C inc esi
    c.eax = 0u;  // 00670D7D xor eax, eax
    c.edi = c.edi + 0x4u;  // 00670D7F add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00670D82 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00670D87 setl al
    if (c.eax != c.ebp) goto loc_00670CC1;  // 00670D8C jnz 0x00670CC1
loc_00670D92:
    c.eax = R32(c.esp + 0x3Cu);  // 00670D92 mov eax, [esp+0x3C]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 00670D98 mov byte ptr [esp+0x50], 0x01
    if (ua != ub) {  // 00670D9D jz 0x00670DA8
        Push(c, c.eax);  // 00670D9F push eax
        CallAt(c, 0x002F5E10, 0x00670DA5);  // 00670DA0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00670DA5 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 00670DA8 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 00670DAE mov byte ptr [esp+0x50], 0x00
    if (ua != ub) {  // 00670DB3 jz 0x00670DBE
        Push(c, c.eax);  // 00670DB5 push eax
        CallAt(c, 0x002F5E10, 0x00670DBB);  // 00670DB6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00670DBB add esp, 0x04
    }
    c.eax = R32(c.esp + 0x30u);  // 00670DBE mov eax, [esp+0x30]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 00670DC4 mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua != ub) {  // 00670DCC jz 0x00670DD7
        Push(c, c.eax);  // 00670DCE push eax
        CallAt(c, 0x002F5E10, 0x00670DD4);  // 00670DCF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00670DD4 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x48u);  // 00670DD7 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 00670DDB pop edi
    c.esi = Pop(c);  // 00670DDC pop esi
    c.ebp = Pop(c);  // 00670DDD pop ebp
    W32(c.fs_base, c.ecx);  // 00670DDE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00670DE5 pop ebx
    c.esp = c.esp + 0x44u;  // 00670DE6 add esp, 0x44
    return Ret(c);  // 00670DE9 ret
}

// BroLvl_troina_Event6Final (00673B70): calls the script interface's GScr_GetEntArray ("ev6_icg_redshirt2"), the script interface's GScr_ForceSpawn, DynArray_Resize, the script interface's GScr_GetNode ("targetname", "final_start_node_1"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetEntArray ("ev6_icg_redshirt3"), the script interface's GScr_ForceSpawn, DynArray_Resize, the script interface's GScr_GetNode ("targetname", "final_start_node_3"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "final_hawkins"), the script interface's ScrPathNode_GetOrigin (2 times), the script interface's Scr_VectorToAngles, DynArray_Resize, Scr_StartThread_ent_i_vec_LIBEATOR, Scr_Wait, the script interface's GScr_GetNode ("targetname", "final_redshirt3"), the script interface's ScrPathNode_GetOrigin (2 times), the script interface's Scr_VectorToAngles, DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, DynArray_Resize, Scr_StartThread_ent_i_vec_LIBEATOR, Scr_Free; sets to 1 the byte +0x80 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_troina_Event6Final(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00673B70 push 0xFFFFFFFF
    Push(c, 0x359CC2u);  // 00673B72 push 0x359CC2
    c.eax = R32(c.fs_base);  // 00673B77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00673B7D push eax
    W32(c.fs_base, c.esp);  // 00673B7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x54u;  // 00673B85 sub esp, 0x54
    Push(c, c.ebx);  // 00673B88 push ebx
    Push(c, c.ebp);  // 00673B89 push ebp
    c.ebx = 0u;  // 00673B8A xor ebx, ebx
    Push(c, c.esi);  // 00673B8C push esi
    Push(c, c.edi);  // 00673B8D push edi
    W32(c.esp + 0x1Cu, c.ebx);  // 00673B8E mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 00673B92 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00673B96 mov [esp+0x24], ebx
    LoadSS(c, 0, R32(0x922EB8u));  // 00673B9A movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x8146C8u);  // 00673BA2 push 0x8146C8
    c.ecx = c.esp + 0x18u;  // 00673BA7 lea ecx, [esp+0x18]
    W32(c.esp + 0x70u, c.ebx);  // 00673BAB mov [esp+0x70], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00673BAF mov [esp+0x14], ebx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00673BB3 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00673BB9 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00673BBF movss [esp+0x34], xmm0
    CallAt(c, 0x0011EB50, 0x00673BCA);  // 00673BC5 call 0x0011EB50
    Push(c, c.ebx);  // 00673BCA push ebx
    Push(c, c.ebx);  // 00673BCB push ebx
    Push(c, c.ebx);  // 00673BCC push ebx
    c.eax = c.esp + 0x20u;  // 00673BCD lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00673BD1 push 0xD786B4C
    Push(c, c.eax);  // 00673BD6 push eax
    W8(c.esp + 0x80u, uint8_t(0x1u));  // 00673BD7 mov byte ptr [esp+0x80], 0x01
    CallAt(c, R32(0x9221C4u), 0x00673BE5);  // 00673BDF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00673BE5 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00673BE8 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00673BEC mov esi, eax
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00673BEE mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x00673BF7);  // 00673BF2 call 0x0011D640
    Push(c, c.ebx);  // 00673BF7 push ebx
    Push(c, c.esi);  // 00673BF8 push esi
    CallAt(c, R32(0x922520u), 0x00673BFF);  // 00673BF9 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00673BFF add esp, 0x08
    Push(c, 0x4u);  // 00673C02 push 0x04
    Push(c, 0x1u);  // 00673C04 push 0x01
    c.ecx = c.esp + 0x24u;  // 00673C06 lea ecx, [esp+0x24]
    c.edi = c.eax;  // 00673C0A mov edi, eax
    CallAt(c, 0x00015A90, 0x00673C11);  // 00673C0C call 0x00015A90
    c.esi = R32(c.esp + 0x1Cu);  // 00673C11 mov esi, [esp+0x1C]
    Push(c, 0x82DDA8u);  // 00673C15 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00673C1A lea ecx, [esp+0x1C]
    W32(c.esi, c.edi);  // 00673C1E mov [esi], edi
    CallAt(c, 0x0011EB50, 0x00673C25);  // 00673C20 call 0x0011EB50
    Push(c, 0x8146B4u);  // 00673C25 push 0x8146B4
    c.ecx = c.esp + 0x18u;  // 00673C2A lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x2u));  // 00673C2E mov byte ptr [esp+0x70], 0x02
    CallAt(c, 0x0011EB50, 0x00673C38);  // 00673C33 call 0x0011EB50
    Push(c, c.ebx);  // 00673C38 push ebx
    Push(c, c.ebx);  // 00673C39 push ebx
    c.ecx = c.esp + 0x20u;  // 00673C3A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00673C3E push ecx
    c.edx = c.esp + 0x20u;  // 00673C3F lea edx, [esp+0x20]
    Push(c, c.edx);  // 00673C43 push edx
    W8(c.esp + 0x7Cu, uint8_t(0x3u));  // 00673C44 mov byte ptr [esp+0x7C], 0x03
    CallAt(c, R32(0x9221CCu), 0x00673C4F);  // 00673C49 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00673C4F add esp, 0x10
    zf = c.eax == 0xFFFFFFFFu;  // 00673C52 cmp eax, 0xFFFFFFFF
    if (zf) c.eax = c.ebx;  // 00673C55 cmovz eax, ebx
    c.ecx = c.esp + 0x14u;  // 00673C58 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 00673C5C mov [esp+0x10], eax
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 00673C60 mov byte ptr [esp+0x6C], 0x02
    CallAt(c, 0x0011D640, 0x00673C6A);  // 00673C65 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00673C6A lea ecx, [esp+0x18]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00673C6E mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x00673C77);  // 00673C72 call 0x0011D640
    if (R32(c.esp + 0x24u) <= c.ebx) {  // 00673C7B jnbe 0x00673C8E
        Push(c, 0x4u);  // 00673C7D push 0x04
        Push(c, 0x1u);  // 00673C7F push 0x01
        c.ecx = c.esp + 0x24u;  // 00673C81 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x00673C8A);  // 00673C85 call 0x00015A90
        c.esi = R32(c.esp + 0x1Cu);  // 00673C8A mov esi, [esp+0x1C]
    }
    c.eax = R32(c.esi);  // 00673C8E mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 00673C90 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00673C94 push ecx
    Push(c, c.eax);  // 00673C95 push eax
    CallAt(c, R32(0x922688u), 0x00673C9C);  // 00673C96 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00673C9C add esp, 0x08
    Push(c, 0x8146A0u);  // 00673C9F push 0x8146A0
    c.ecx = c.esp + 0x1Cu;  // 00673CA4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00673CAD);  // 00673CA8 call 0x0011EB50
    Push(c, c.ebx);  // 00673CAD push ebx
    Push(c, c.ebx);  // 00673CAE push ebx
    Push(c, c.ebx);  // 00673CAF push ebx
    c.edx = c.esp + 0x24u;  // 00673CB0 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00673CB4 push 0xD786B4C
    Push(c, c.edx);  // 00673CB9 push edx
    W8(c.esp + 0x80u, uint8_t(0x4u));  // 00673CBA mov byte ptr [esp+0x80], 0x04
    CallAt(c, R32(0x9221C4u), 0x00673CC8);  // 00673CC2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00673CC8 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00673CCB lea ecx, [esp+0x18]
    c.edi = c.eax;  // 00673CCF mov edi, eax
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00673CD1 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x00673CDA);  // 00673CD5 call 0x0011D640
    Push(c, c.ebx);  // 00673CDA push ebx
    Push(c, c.edi);  // 00673CDB push edi
    CallAt(c, R32(0x922520u), 0x00673CE2);  // 00673CDC call [0x00922520]
    c.ebp = c.eax;  // 00673CE2 mov ebp, eax
    c.eax = R32(c.esp + 0x2Cu);  // 00673CE4 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 00673CE8 add esp, 0x08
    if (c.eax <= 0x1u) {  // 00673CEE jnbe 0x00673D01
        Push(c, 0x5u);  // 00673CF0 push 0x05
        Push(c, 0x2u);  // 00673CF2 push 0x02
        c.ecx = c.esp + 0x24u;  // 00673CF4 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x00673CFD);  // 00673CF8 call 0x00015A90
        c.esi = R32(c.esp + 0x1Cu);  // 00673CFD mov esi, [esp+0x1C]
    }
    c.edi = c.esi + 0x4u;  // 00673D01 lea edi, [esi+0x04]
    c.eax = c.edi;  // 00673D04 mov eax, edi
    Push(c, 0x82DDA8u);  // 00673D06 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00673D0B lea ecx, [esp+0x18]
    W32(c.eax, c.ebp);  // 00673D0F mov [eax], ebp
    CallAt(c, 0x0011EB50, 0x00673D16);  // 00673D11 call 0x0011EB50
    Push(c, 0x81468Cu);  // 00673D16 push 0x81468C
    c.ecx = c.esp + 0x1Cu;  // 00673D1B lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t(0x5u));  // 00673D1F mov byte ptr [esp+0x70], 0x05
    CallAt(c, 0x0011EB50, 0x00673D29);  // 00673D24 call 0x0011EB50
    Push(c, c.ebx);  // 00673D29 push ebx
    Push(c, c.ebx);  // 00673D2A push ebx
    c.eax = c.esp + 0x1Cu;  // 00673D2B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00673D2F push eax
    c.ecx = c.esp + 0x24u;  // 00673D30 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00673D34 push ecx
    W8(c.esp + 0x7Cu, uint8_t(0x6u));  // 00673D35 mov byte ptr [esp+0x7C], 0x06
    CallAt(c, R32(0x9221CCu), 0x00673D40);  // 00673D3A call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00673D40 add esp, 0x10
    zf = c.eax == 0xFFFFFFFFu;  // 00673D43 cmp eax, 0xFFFFFFFF
    if (zf) c.eax = c.ebx;  // 00673D46 cmovz eax, ebx
    c.ecx = c.esp + 0x18u;  // 00673D49 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 00673D4D mov [esp+0x10], eax
    W8(c.esp + 0x6Cu, uint8_t(0x5u));  // 00673D51 mov byte ptr [esp+0x6C], 0x05
    CallAt(c, 0x0011D640, 0x00673D5B);  // 00673D56 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00673D5B lea ecx, [esp+0x14]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00673D5F mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x00673D68);  // 00673D63 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 00673D68 mov eax, [esp+0x24]
    c.ebp = 0x1u;  // 00673D6C mov ebp, 0x01
    if (c.eax <= c.ebp) {  // 00673D73 jnbe 0x00673D89
        Push(c, 0x5u);  // 00673D75 push 0x05
        Push(c, 0x2u);  // 00673D77 push 0x02
        c.ecx = c.esp + 0x24u;  // 00673D79 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x00673D82);  // 00673D7D call 0x00015A90
        c.esi = R32(c.esp + 0x1Cu);  // 00673D82 mov esi, [esp+0x1C]
        c.edi = c.esi + 0x4u;  // 00673D86 lea edi, [esi+0x04]
    }
    c.edi = R32(c.edi);  // 00673D89 mov edi, [edi]
    c.edx = c.esp + 0x10u;  // 00673D8B lea edx, [esp+0x10]
    Push(c, c.edx);  // 00673D8F push edx
    Push(c, c.edi);  // 00673D90 push edi
    CallAt(c, R32(0x922688u), 0x00673D97);  // 00673D91 call [0x00922688]
    c.eax = R32(0x921F4Cu);  // 00673D97 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00673D9C add esp, 0x08
    if (c.eax != c.ebx) {  // 00673DA1 jz 0x00673DA8
        c.ecx = c.eax + 0x4u;  // 00673DA3 lea ecx, [eax+0x04]
        goto loc_00673DAA;  // 00673DA6 jmp 0x00673DAA
    }
    c.ecx = 0u;  // 00673DA8 xor ecx, ecx
loc_00673DAA:
    c.eax = 0xD66816C5u;  // 00673DAA mov eax, 0xD66816C5
    Push(c, c.eax);  // 00673DAF push eax
    Push(c, c.ecx);  // 00673DB0 push ecx
    c.ecx = R32(c.ecx);  // 00673DB1 mov ecx, [ecx]
    c.eax = c.esp;  // 00673DB3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00673DB5 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00673DB9 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00673DC0);  // 00673DBB call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00673DC0 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00673DC3 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00673DC8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00673DD1);  // 00673DCC call 0x0011EB50
    Push(c, 0x81467Cu);  // 00673DD1 push 0x81467C
    c.ecx = c.esp + 0x1Cu;  // 00673DD6 lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t(0x7u));  // 00673DDA mov byte ptr [esp+0x70], 0x07
    CallAt(c, 0x0011EB50, 0x00673DE4);  // 00673DDF call 0x0011EB50
    Push(c, c.ebx);  // 00673DE4 push ebx
    Push(c, c.ebx);  // 00673DE5 push ebx
    c.edx = c.esp + 0x1Cu;  // 00673DE6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00673DEA push edx
    c.eax = c.esp + 0x24u;  // 00673DEB lea eax, [esp+0x24]
    Push(c, c.eax);  // 00673DEF push eax
    W8(c.esp + 0x7Cu, uint8_t(0x8u));  // 00673DF0 mov byte ptr [esp+0x7C], 0x08
    CallAt(c, R32(0x9221CCu), 0x00673DFB);  // 00673DF5 call [0x009221CC]
    c.edi = c.eax;  // 00673DFB mov edi, eax
    c.esp = c.esp + 0x10u;  // 00673DFD add esp, 0x10
    zf = c.edi == 0xFFFFFFFFu;  // 00673E00 cmp edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x18u;  // 00673E03 lea ecx, [esp+0x18]
    if (zf) c.edi = c.ebx;  // 00673E07 cmovz edi, ebx
    W8(c.esp + 0x6Cu, uint8_t(0x7u));  // 00673E0A mov byte ptr [esp+0x6C], 0x07
    CallAt(c, 0x0011D640, 0x00673E14);  // 00673E0F call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00673E14 lea ecx, [esp+0x14]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00673E18 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x00673E21);  // 00673E1C call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00673E21 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 00673E25 push ecx
    c.edx = c.esp + 0x50u;  // 00673E26 lea edx, [esp+0x50]
    Push(c, c.edx);  // 00673E2A push edx
    CallAt(c, R32(0x922AB8u), 0x00673E31);  // 00673E2B call [0x00922AB8]
    c.ecx = R32(c.eax);  // 00673E31 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00673E33 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00673E36 mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.ecx);  // 00673E39 mov [esp+0x48], ecx
    c.ecx = c.esp + 0x60u;  // 00673E3D lea ecx, [esp+0x60]
    Push(c, c.edi);  // 00673E41 push edi
    Push(c, c.ecx);  // 00673E42 push ecx
    W32(c.esp + 0x54u, c.edx);  // 00673E43 mov [esp+0x54], edx
    W32(c.esp + 0x58u, c.eax);  // 00673E47 mov [esp+0x58], eax
    CallAt(c, R32(0x922AB8u), 0x00673E51);  // 00673E4B call [0x00922AB8]
    c.edx = R32(c.eax);  // 00673E51 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00673E53 mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 00673E56 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 00673E5A mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x44u));  // 00673E5D movss xmm2, dword ptr [esp+0x44]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x50u);  // 00673E63 subss xmm2, [esp+0x50]
    W32(c.esp + 0x48u, c.ecx);  // 00673E69 mov [esp+0x48], ecx
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 00673E6D movss xmm1, dword ptr [esp+0x48]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x54u);  // 00673E73 subss xmm1, [esp+0x54]
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 00673E79 movss [esp+0x50], xmm2
    c.eax = R32(c.esp + 0x50u);  // 00673E7F mov eax, [esp+0x50]
    W32(c.esp + 0x4Cu, c.edx);  // 00673E83 mov [esp+0x4C], edx
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 00673E87 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x58u);  // 00673E8D subss xmm0, [esp+0x58]
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00673E93 movss [esp+0x54], xmm1
    c.ecx = R32(c.esp + 0x54u);  // 00673E99 mov ecx, [esp+0x54]
    W32(c.esp + 0x38u, c.eax);  // 00673E9D mov [esp+0x38], eax
    c.eax = c.esp + 0x38u;  // 00673EA1 lea eax, [esp+0x38]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00673EA5 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00673EAB movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x58u);  // 00673EB3 mov edx, [esp+0x58]
    W32(c.esp + 0x3Cu, c.ecx);  // 00673EB7 mov [esp+0x3C], ecx
    Push(c, c.eax);  // 00673EBB push eax
    c.ecx = c.esp + 0x48u;  // 00673EBC lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00673EC0 push ecx
    W32(c.esp + 0x48u, c.edx);  // 00673EC1 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00673EC5 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00673ECB movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00673ED1 movss [esp+0x54], xmm0
    CallAt(c, R32(0x922284u), 0x00673EDD);  // 00673ED7 call [0x00922284]
    c.eax = R32(c.esp + 0x50u);  // 00673EDD mov eax, [esp+0x50]
    c.edx = R32(c.esp + 0x4Cu);  // 00673EE1 mov edx, [esp+0x4C]
    c.ecx = R32(c.esp + 0x54u);  // 00673EE5 mov ecx, [esp+0x54]
    W32(c.esp + 0x44u, c.eax);  // 00673EE9 mov [esp+0x44], eax
    c.eax = R32(c.esp + 0x3Cu);  // 00673EED mov eax, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 00673EF1 add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, c.edx);  // 00673EF6 mov [esp+0x28], edx
    W32(c.esp + 0x30u, c.ecx);  // 00673EFA mov [esp+0x30], ecx
    W32(c.esp + 0x18u, c.ebx);  // 00673EFE mov [esp+0x18], ebx
    if (ua <= ub) {  // 00673F02 jnbe 0x00673F14
        Push(c, 0x4u);  // 00673F04 push 0x04
        Push(c, c.ebp);  // 00673F06 push ebp
        c.ecx = c.esp + 0x24u;  // 00673F07 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x00673F10);  // 00673F0B call 0x00015A90
        c.esi = R32(c.esp + 0x1Cu);  // 00673F10 mov esi, [esp+0x1C]
    }
    c.edx = c.esp + 0x28u;  // 00673F14 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00673F18 push edx
    c.eax = c.esp + 0x1Cu;  // 00673F19 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00673F1D push eax
    Push(c, c.ecx);  // 00673F1E push ecx
    c.ecx = R32(c.esi);  // 00673F1F mov ecx, [esi]
    c.eax = c.esp;  // 00673F21 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00673F23 mov [esp+0x20], esp
    Push(c, 0x667FB0u);  // 00673F27 push 0x667FB0
    Push(c, c.ebx);  // 00673F2C push ebx
    Push(c, c.ebx);  // 00673F2D push ebx
    Push(c, c.ebx);  // 00673F2E push ebx
    Push(c, c.ebx);  // 00673F2F push ebx
    W32(c.eax, c.ecx);  // 00673F30 mov [eax], ecx
    CallAt(c, 0x005B4620, 0x00673F37);  // 00673F32 call 0x005B4620
    Push(c, 0x40000000u);  // 00673F37 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00673F41);  // 00673F3C call 0x0011E4F0
    c.esp = c.esp + 0x24u;  // 00673F41 add esp, 0x24
    Push(c, 0x82DDA8u);  // 00673F44 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00673F49 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00673F52);  // 00673F4D call 0x0011EB50
    Push(c, 0x81466Cu);  // 00673F52 push 0x81466C
    c.ecx = c.esp + 0x1Cu;  // 00673F57 lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t(0x9u));  // 00673F5B mov byte ptr [esp+0x70], 0x09
    CallAt(c, 0x0011EB50, 0x00673F65);  // 00673F60 call 0x0011EB50
    Push(c, c.ebx);  // 00673F65 push ebx
    Push(c, c.ebx);  // 00673F66 push ebx
    c.edx = c.esp + 0x1Cu;  // 00673F67 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00673F6B push edx
    c.eax = c.esp + 0x24u;  // 00673F6C lea eax, [esp+0x24]
    Push(c, c.eax);  // 00673F70 push eax
    W8(c.esp + 0x7Cu, uint8_t(0xAu));  // 00673F71 mov byte ptr [esp+0x7C], 0x0A
    CallAt(c, R32(0x9221CCu), 0x00673F7C);  // 00673F76 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00673F7C add esp, 0x10
    zf = c.eax == 0xFFFFFFFFu;  // 00673F7F cmp eax, 0xFFFFFFFF
    if (zf) c.eax = c.ebx;  // 00673F82 cmovz eax, ebx
    c.ecx = c.esp + 0x18u;  // 00673F85 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 00673F89 mov [esp+0x10], eax
    W8(c.esp + 0x6Cu, uint8_t(0x9u));  // 00673F8D mov byte ptr [esp+0x6C], 0x09
    CallAt(c, 0x0011D640, 0x00673F97);  // 00673F92 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00673F97 lea ecx, [esp+0x14]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00673F9B mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x00673FA4);  // 00673F9F call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00673FA4 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 00673FA8 push ecx
    c.edx = c.esp + 0x5Cu;  // 00673FA9 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00673FAD push edx
    CallAt(c, R32(0x922AB8u), 0x00673FB4);  // 00673FAE call [0x00922AB8]
    c.ecx = R32(c.eax);  // 00673FB4 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00673FB6 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00673FB9 mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 00673FBC mov [esp+0x3C], ecx
    c.ecx = c.esp + 0x54u;  // 00673FC0 lea ecx, [esp+0x54]
    Push(c, c.edi);  // 00673FC4 push edi
    Push(c, c.ecx);  // 00673FC5 push ecx
    W32(c.esp + 0x48u, c.edx);  // 00673FC6 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 00673FCA mov [esp+0x4C], eax
    CallAt(c, R32(0x922AB8u), 0x00673FD4);  // 00673FCE call [0x00922AB8]
    c.edx = R32(c.eax);  // 00673FD4 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00673FD6 mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 00673FD9 mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x8u);  // 00673FDD mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 00673FE0 movss xmm2, dword ptr [esp+0x50]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x44u);  // 00673FE6 subss xmm2, [esp+0x44]
    W32(c.esp + 0x54u, c.ecx);  // 00673FEC mov [esp+0x54], ecx
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 00673FF0 movss xmm1, dword ptr [esp+0x54]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x48u);  // 00673FF6 subss xmm1, [esp+0x48]
    W32(c.esp + 0x58u, c.edx);  // 00673FFC mov [esp+0x58], edx
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 00674000 movss xmm0, dword ptr [esp+0x58]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x4Cu);  // 00674006 subss xmm0, [esp+0x4C]
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 0067400C movss [esp+0x50], xmm2
    c.eax = R32(c.esp + 0x50u);  // 00674012 mov eax, [esp+0x50]
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00674016 movss [esp+0x54], xmm1
    c.ecx = R32(c.esp + 0x54u);  // 0067401C mov ecx, [esp+0x54]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00674020 movss [esp+0x58], xmm0
    c.edx = R32(c.esp + 0x58u);  // 00674026 mov edx, [esp+0x58]
    W32(c.esp + 0x38u, c.eax);  // 0067402A mov [esp+0x38], eax
    W32(c.esp + 0x3Cu, c.ecx);  // 0067402E mov [esp+0x3C], ecx
    W32(c.esp + 0x40u, c.edx);  // 00674032 mov [esp+0x40], edx
    LoadSS(c, 0, R32(0x922EB8u));  // 00674036 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x38u;  // 0067403E lea eax, [esp+0x38]
    Push(c, c.eax);  // 00674042 push eax
    c.ecx = c.esp + 0x48u;  // 00674043 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00674047 push ecx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00674048 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0067404E movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00674054 movss [esp+0x54], xmm0
    CallAt(c, R32(0x922284u), 0x00674060);  // 0067405A call [0x00922284]
    c.eax = R32(c.esp + 0x50u);  // 00674060 mov eax, [esp+0x50]
    c.edx = R32(c.esp + 0x4Cu);  // 00674064 mov edx, [esp+0x4C]
    c.ecx = R32(c.esp + 0x54u);  // 00674068 mov ecx, [esp+0x54]
    W32(c.esp + 0x44u, c.eax);  // 0067406C mov [esp+0x44], eax
    c.eax = R32(c.esp + 0x3Cu);  // 00674070 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 00674074 add esp, 0x18
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x28u, c.edx);  // 00674079 mov [esp+0x28], edx
    W32(c.esp + 0x30u, c.ecx);  // 0067407D mov [esp+0x30], ecx
    if (ua <= ub) {  // 00674081 jnbe 0x00674094
        Push(c, 0x5u);  // 00674083 push 0x05
        Push(c, 0x2u);  // 00674085 push 0x02
        c.ecx = c.esp + 0x24u;  // 00674087 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x00674090);  // 0067408B call 0x00015A90
        c.esi = R32(c.esp + 0x1Cu);  // 00674090 mov esi, [esp+0x1C]
    }
    c.edi = c.esi + 0x4u;  // 00674094 lea edi, [esi+0x04]
    c.edx = c.esp + 0x10u;  // 00674097 lea edx, [esp+0x10]
    c.eax = c.edi;  // 0067409B mov eax, edi
    c.eax = R32(c.eax);  // 0067409D mov eax, [eax]
    Push(c, c.edx);  // 0067409F push edx
    Push(c, c.eax);  // 006740A0 push eax
    CallAt(c, R32(0x922688u), 0x006740A7);  // 006740A1 call [0x00922688]
    c.eax = R32(c.esp + 0x2Cu);  // 006740A7 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 006740AB add esp, 0x08
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.ebp);  // 006740B0 mov [esp+0x18], ebp
    if (ua <= ub) {  // 006740B4 jnbe 0x006740CA
        Push(c, 0x5u);  // 006740B6 push 0x05
        Push(c, 0x2u);  // 006740B8 push 0x02
        c.ecx = c.esp + 0x24u;  // 006740BA lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x006740C3);  // 006740BE call 0x00015A90
        c.esi = R32(c.esp + 0x1Cu);  // 006740C3 mov esi, [esp+0x1C]
        c.edi = c.esi + 0x4u;  // 006740C7 lea edi, [esi+0x04]
    }
    c.edx = R32(c.edi);  // 006740CA mov edx, [edi]
    c.eax = c.esp + 0x28u;  // 006740CC lea eax, [esp+0x28]
    Push(c, c.eax);  // 006740D0 push eax
    c.ecx = c.esp + 0x1Cu;  // 006740D1 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006740D5 push ecx
    Push(c, c.ecx);  // 006740D6 push ecx
    c.eax = c.esp;  // 006740D7 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006740D9 mov [esp+0x20], esp
    Push(c, 0x667FB0u);  // 006740DD push 0x667FB0
    Push(c, c.ebx);  // 006740E2 push ebx
    Push(c, c.ebx);  // 006740E3 push ebx
    Push(c, c.ebx);  // 006740E4 push ebx
    Push(c, c.ebx);  // 006740E5 push ebx
    W32(c.eax, c.edx);  // 006740E6 mov [eax], edx
    CallAt(c, 0x005B4620, 0x006740ED);  // 006740E8 call 0x005B4620
    c.esp = c.esp + 0x20u;  // 006740ED add esp, 0x20
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 006740F2 mov dword ptr [esp+0x6C], 0xFFFFFFFF
    if (ua != ub) {  // 006740FA jz 0x00674105
        Push(c, c.esi);  // 006740FC push esi
        CallAt(c, 0x002F5E10, 0x00674102);  // 006740FD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00674102 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x64u);  // 00674105 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 00674109 pop edi
    c.esi = Pop(c);  // 0067410A pop esi
    c.ebp = Pop(c);  // 0067410B pop ebp
    W32(c.fs_base, c.ecx);  // 0067410C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00674113 pop ebx
    c.esp = c.esp + 0x60u;  // 00674114 add esp, 0x60
    return Ret(c);  // 00674117 ret
}

// BroLvl_troina_Event4Mortars (00676AA0): calls Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify, Scr_GetEntArray ("event4_mortar_allies"), Scr_GetEntArray ("event4_mortar_axis"), DynArray_Resize, the script interface's GScr_ForceSpawn, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's GScr_ForceSpawn, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, DynArray_Resize, Scr_HashName ("stop magic bullet shield"), the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's GScr_GetEntArray ("event4_mortar_final"), BroScr_MortarThinkWithDefaults, the script interface's GScr_GetEntArray ("event4_mortar_final_toss"), the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_SetOrigin, PtrVector_Assign_PROLOGUE_45C270, BroLvl_troina_DynArray_Resize_IsAlive, Scr_Wait, DynArray_Resize, the script interface's GScr_Delete, ScrWait_NotifyName ("delete_mortar_soldiers"), DynArray_Resize, the script interface's GScr_Delete (2 times), Scr_Free (4 times) (notify hashes 0xFFFFFFFF, 0x3A873F32, 0x3F000000); sets to 1 the byte +0x64 of an object it holds (the level object for a notify); threads of BroScr_MagicBulletShieldDefault; in an SEH frame, its script strings released
void BroLvl_troina_Event4Mortars(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00676AA0 push 0xFFFFFFFF
    Push(c, 0x35A044u);  // 00676AA2 push 0x35A044
    c.eax = R32(c.fs_base);  // 00676AA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00676AAD push eax
    W32(c.fs_base, c.esp);  // 00676AAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 00676AB5 sub esp, 0x4C
    Push(c, c.ebx);  // 00676AB8 push ebx
    Push(c, c.ebp);  // 00676AB9 push ebp
    c.ebx = 0u;  // 00676ABA xor ebx, ebx
    Push(c, c.esi);  // 00676ABC push esi
    Push(c, c.edi);  // 00676ABD push edi
    W32(c.esp + 0x38u, c.ebx);  // 00676ABE mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 00676AC2 mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 00676AC6 mov [esp+0x40], ebx
    W32(c.esp + 0x64u, c.ebx);  // 00676ACA mov [esp+0x64], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00676ACE mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00676AD2 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 00676AD6 mov [esp+0x34], ebx
    c.edi = 0u;  // 00676ADA xor edi, edi
    W32(c.esp + 0x14u, c.ebx);  // 00676ADC mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00676AE0 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00676AE4 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.ebx);  // 00676AE8 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00676AEC mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00676AF0 mov [esp+0x28], ebx
    c.ecx = R32(0x921F4Cu);  // 00676AF4 mov ecx, [0x00921F4C]
    ua = c.ecx; ub = c.ebx;
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 00676AFC mov byte ptr [esp+0x64], 0x03
    if (ua != ub) {  // 00676B01 jz 0x00676B08
        c.ecx = c.ecx + 0x4u;  // 00676B03 add ecx, 0x04
        goto loc_00676B0A;  // 00676B06 jmp 0x00676B0A
    }
    c.ecx = 0u;  // 00676B08 xor ecx, ecx
loc_00676B0A:
    c.eax = 0x96CCF7B5u;  // 00676B0A mov eax, 0x96CCF7B5
    Push(c, c.eax);  // 00676B0F push eax
    Push(c, c.ecx);  // 00676B10 push ecx
    c.ecx = R32(c.ecx);  // 00676B11 mov ecx, [ecx]
    c.eax = c.esp;  // 00676B13 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00676B15 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00676B19 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00676B20);  // 00676B1B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00676B20 add esp, 0x08
    Push(c, 0x8148E0u);  // 00676B23 push 0x8148E0
    c.ecx = c.esp + 0x14u;  // 00676B28 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00676B31);  // 00676B2C call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 00676B31 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 00676B37 mov eax, [edx+0x8E8]
    Push(c, c.ebx);  // 00676B3D push ebx
    Push(c, 0x3A873F32u);  // 00676B3E push 0x3A873F32
    c.ecx = c.esp + 0x18u;  // 00676B43 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00676B47 push ecx
    Push(c, c.eax);  // 00676B48 push eax
    W8(c.esp + 0x74u, uint8_t(0x4u));  // 00676B49 mov byte ptr [esp+0x74], 0x04
    CallAt(c, R32(0x92220Cu), 0x00676B54);  // 00676B4E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00676B54 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00676B57 lea ecx, [esp+0x10]
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 00676B5B mov byte ptr [esp+0x64], 0x03
    CallAt(c, 0x0011D640, 0x00676B65);  // 00676B60 call 0x0011D640
    Push(c, 0x8148C8u);  // 00676B65 push 0x8148C8
    c.ecx = c.esp + 0x14u;  // 00676B6A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00676B73);  // 00676B6E call 0x0011EB50
    Push(c, c.ebx);  // 00676B73 push ebx
    c.edx = c.esp + 0x3Cu;  // 00676B74 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00676B78 push edx
    c.eax = 0x2D36ED4Eu;  // 00676B79 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00676B7E push eax
    c.eax = c.esp + 0x1Cu;  // 00676B7F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00676B83 push eax
    W8(c.esp + 0x74u, uint8_t(0x5u));  // 00676B84 mov byte ptr [esp+0x74], 0x05
    CallAt(c, 0x0011F5D0, 0x00676B8E);  // 00676B89 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00676B8E add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00676B91 lea ecx, [esp+0x10]
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 00676B95 mov byte ptr [esp+0x64], 0x03
    CallAt(c, 0x0011D640, 0x00676B9F);  // 00676B9A call 0x0011D640
    Push(c, 0x8148B4u);  // 00676B9F push 0x8148B4
    c.ecx = c.esp + 0x14u;  // 00676BA4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00676BAD);  // 00676BA8 call 0x0011EB50
    Push(c, c.ebx);  // 00676BAD push ebx
    c.ecx = c.esp + 0x30u;  // 00676BAE lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00676BB2 push ecx
    c.eax = 0x2D36ED4Eu;  // 00676BB3 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00676BB8 push eax
    c.edx = c.esp + 0x1Cu;  // 00676BB9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00676BBD push edx
    W8(c.esp + 0x74u, uint8_t(0x6u));  // 00676BBE mov byte ptr [esp+0x74], 0x06
    CallAt(c, 0x0011F5D0, 0x00676BC8);  // 00676BC3 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00676BC8 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00676BCB lea ecx, [esp+0x10]
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 00676BCF mov byte ptr [esp+0x64], 0x03
    CallAt(c, 0x0011D640, 0x00676BD9);  // 00676BD4 call 0x0011D640
    c.eax = R32(c.esp + 0x40u);  // 00676BD9 mov eax, [esp+0x40]
    c.ecx = 0u;  // 00676BDD xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00676BE1 setnle cl
    if (c.ecx == c.ebx) goto loc_00676CC0;  // 00676BE6 jz 0x00676CC0
    c.edi = 0u;  // 00676BEC xor edi, edi
    c.esi = 0x1u;  // 00676BEE mov esi, 0x01
loc_00676BF3:
    c.ebp = c.esi - 0x1u;  // 00676BF3 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 00676BF8 jnb 0x00676C02
        c.eax = R32(c.esp + 0x38u);  // 00676BFA mov eax, [esp+0x38]
        c.eax = c.eax + c.edi;  // 00676BFE add eax, edi
        goto loc_00676C17;  // 00676C00 jmp 0x00676C17
    }
    c.ecx = c.esi + 0x3u;  // 00676C02 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00676C05 push ecx
    Push(c, c.esi);  // 00676C06 push esi
    c.ecx = c.esp + 0x40u;  // 00676C07 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x00676C10);  // 00676C0B call 0x00015A90
    c.edx = R32(c.esp + 0x38u);  // 00676C10 mov edx, [esp+0x38]
    c.eax = c.edi + c.edx * 1;  // 00676C14 lea eax, [edi+edx*1]
loc_00676C17:
    c.eax = R32(c.eax);  // 00676C17 mov eax, [eax]
    Push(c, c.ebx);  // 00676C19 push ebx
    Push(c, c.eax);  // 00676C1A push eax
    CallAt(c, R32(0x922520u), 0x00676C21);  // 00676C1B call [0x00922520]
    c.ebx = c.eax;  // 00676C21 mov ebx, eax
    c.eax = R32(c.esp + 0x24u);  // 00676C23 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 00676C27 add esp, 0x08
    if (c.ebp < c.eax) {  // 00676C2C jnb 0x00676C36
        c.eax = R32(c.esp + 0x14u);  // 00676C2E mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 00676C32 add eax, edi
        goto loc_00676C4B;  // 00676C34 jmp 0x00676C4B
    }
    c.ecx = c.esi + 0x3u;  // 00676C36 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00676C39 push ecx
    Push(c, c.esi);  // 00676C3A push esi
    c.ecx = c.esp + 0x1Cu;  // 00676C3B lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00676C44);  // 00676C3F call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00676C44 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 00676C48 lea eax, [edi+edx*1]
loc_00676C4B:
    ua = c.ebp; ub = R32(c.esp + 0x1Cu);
    W32(c.eax, c.ebx);  // 00676C4F mov [eax], ebx
    if (ua >= ub) {  // 00676C51 jb 0x00676C68
        c.eax = c.esi + 0x3u;  // 00676C53 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00676C56 push eax
        Push(c, c.esi);  // 00676C57 push esi
        c.ecx = c.esp + 0x1Cu;  // 00676C58 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x00676C61);  // 00676C5C call 0x00015A90
        c.ecx = R32(c.esp + 0x14u);  // 00676C61 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 00676C65 lea eax, [edi+ecx*1]
    }
    c.ebp = R32(c.eax);  // 00676C68 mov ebp, [eax]
    Push(c, 0xCu);  // 00676C6A push 0x0C
    CallAt(c, R32(0x922928u), 0x00676C72);  // 00676C6C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00676C72 add esp, 0x04
    if (c.eax != 0) {  // 00676C77 jz 0x00676C8B
        W32(c.eax, 0x7F5BA0u);  // 00676C79 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 00676C7F mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.ebp);  // 00676C86 mov [eax+0x08], ebp
        goto loc_00676C8D;  // 00676C89 jmp 0x00676C8D
    }
    c.eax = 0u;  // 00676C8B xor eax, eax
loc_00676C8D:
    Push(c, 0x0u);  // 00676C8D push 0x00
    Push(c, c.eax);  // 00676C8F push eax
    Push(c, c.ebp);  // 00676C90 push ebp
    Push(c, 0x0u);  // 00676C91 push 0x00
    Push(c, 0x0u);  // 00676C93 push 0x00
    Push(c, 0x0u);  // 00676C95 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00676C9D);  // 00676C97 call [0x0092216C]
    c.eax = R32(c.esp + 0x58u);  // 00676C9D mov eax, [esp+0x58]
    c.esp = c.esp + 0x18u;  // 00676CA1 add esp, 0x18
    c.esi = c.esi + 1u;  // 00676CA4 inc esi
    c.ecx = 0u;  // 00676CA5 xor ecx, ecx
    c.edi = c.edi + 0x4u;  // 00676CA7 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00676CAA lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 00676CAF setl cl
    c.ebx = 0u;  // 00676CB2 xor ebx, ebx
    if (c.ecx != 0) goto loc_00676BF3;  // 00676CB6 jnz 0x00676BF3
    c.edi = R32(c.esp + 0x1Cu);  // 00676CBC mov edi, [esp+0x1C]
loc_00676CC0:
    c.ecx = R32(c.esp + 0x34u);  // 00676CC0 mov ecx, [esp+0x34]
    c.eax = 0u;  // 00676CC4 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00676CC8 setnle al
    if (c.eax == c.ebx) goto loc_00676DAD;  // 00676CCD jz 0x00676DAD
    c.edi = 0u;  // 00676CD3 xor edi, edi
    c.esi = 0x1u;  // 00676CD5 mov esi, 0x01
    c.ebx = c.ebx;  // 00676CDA lea ebx, [ebx]
loc_00676CE0:
    c.ebp = c.esi - 0x1u;  // 00676CE0 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00676CE5 jnb 0x00676CEF
        c.eax = R32(c.esp + 0x2Cu);  // 00676CE7 mov eax, [esp+0x2C]
        c.eax = c.eax + c.edi;  // 00676CEB add eax, edi
        goto loc_00676D04;  // 00676CED jmp 0x00676D04
    }
    c.ecx = c.esi + 0x3u;  // 00676CEF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00676CF2 push ecx
    Push(c, c.esi);  // 00676CF3 push esi
    c.ecx = c.esp + 0x34u;  // 00676CF4 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00676CFD);  // 00676CF8 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 00676CFD mov edx, [esp+0x2C]
    c.eax = c.edi + c.edx * 1;  // 00676D01 lea eax, [edi+edx*1]
loc_00676D04:
    c.eax = R32(c.eax);  // 00676D04 mov eax, [eax]
    Push(c, c.ebx);  // 00676D06 push ebx
    Push(c, c.eax);  // 00676D07 push eax
    CallAt(c, R32(0x922520u), 0x00676D0E);  // 00676D08 call [0x00922520]
    c.ebx = c.eax;  // 00676D0E mov ebx, eax
    c.eax = R32(c.esp + 0x30u);  // 00676D10 mov eax, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 00676D14 add esp, 0x08
    if (c.ebp < c.eax) {  // 00676D19 jnb 0x00676D23
        c.eax = R32(c.esp + 0x20u);  // 00676D1B mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 00676D1F add eax, edi
        goto loc_00676D38;  // 00676D21 jmp 0x00676D38
    }
    c.ecx = c.esi + 0x3u;  // 00676D23 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00676D26 push ecx
    Push(c, c.esi);  // 00676D27 push esi
    c.ecx = c.esp + 0x28u;  // 00676D28 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00676D31);  // 00676D2C call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 00676D31 mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 00676D35 lea eax, [edi+edx*1]
loc_00676D38:
    ua = c.ebp; ub = R32(c.esp + 0x28u);
    W32(c.eax, c.ebx);  // 00676D3C mov [eax], ebx
    if (ua >= ub) {  // 00676D3E jb 0x00676D55
        c.eax = c.esi + 0x3u;  // 00676D40 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00676D43 push eax
        Push(c, c.esi);  // 00676D44 push esi
        c.ecx = c.esp + 0x28u;  // 00676D45 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00676D4E);  // 00676D49 call 0x00015A90
        c.ecx = R32(c.esp + 0x20u);  // 00676D4E mov ecx, [esp+0x20]
        c.eax = c.edi + c.ecx * 1;  // 00676D52 lea eax, [edi+ecx*1]
    }
    c.ebp = R32(c.eax);  // 00676D55 mov ebp, [eax]
    Push(c, 0xCu);  // 00676D57 push 0x0C
    CallAt(c, R32(0x922928u), 0x00676D5F);  // 00676D59 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00676D5F add esp, 0x04
    if (c.eax != 0) {  // 00676D64 jz 0x00676D78
        W32(c.eax, 0x7F5BA0u);  // 00676D66 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 00676D6C mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.ebp);  // 00676D73 mov [eax+0x08], ebp
        goto loc_00676D7A;  // 00676D76 jmp 0x00676D7A
    }
    c.eax = 0u;  // 00676D78 xor eax, eax
loc_00676D7A:
    Push(c, 0x0u);  // 00676D7A push 0x00
    Push(c, c.eax);  // 00676D7C push eax
    Push(c, c.ebp);  // 00676D7D push ebp
    Push(c, 0x0u);  // 00676D7E push 0x00
    Push(c, 0x0u);  // 00676D80 push 0x00
    Push(c, 0x0u);  // 00676D82 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00676D8A);  // 00676D84 call [0x0092216C]
    c.ecx = R32(c.esp + 0x4Cu);  // 00676D8A mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 00676D8E add esp, 0x18
    c.esi = c.esi + 1u;  // 00676D91 inc esi
    c.eax = 0u;  // 00676D92 xor eax, eax
    c.edi = c.edi + 0x4u;  // 00676D94 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00676D97 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00676D9C setl al
    c.ebx = 0u;  // 00676D9F xor ebx, ebx
    if (c.eax != 0) goto loc_00676CE0;  // 00676DA3 jnz 0x00676CE0
    c.edi = R32(c.esp + 0x1Cu);  // 00676DA9 mov edi, [esp+0x1C]
loc_00676DAD:
    c.ecx = R32(0x921F4Cu);  // 00676DAD mov ecx, [0x00921F4C]
    if (c.ecx != c.ebx) {  // 00676DB5 jz 0x00676DBC
        c.ecx = c.ecx + 0x4u;  // 00676DB7 add ecx, 0x04
        goto loc_00676DBE;  // 00676DBA jmp 0x00676DBE
    }
    c.ecx = 0u;  // 00676DBC xor ecx, ecx
loc_00676DBE:
    c.eax = 0xEFBB31ECu;  // 00676DBE mov eax, 0xEFBB31EC
    Push(c, c.eax);  // 00676DC3 push eax
    Push(c, c.ecx);  // 00676DC4 push ecx
    c.ecx = R32(c.ecx);  // 00676DC5 mov ecx, [ecx]
    c.eax = c.esp;  // 00676DC7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00676DC9 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00676DCD mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00676DD4);  // 00676DCF call 0x0011E570
    c.eax = 0u;  // 00676DD4 xor eax, eax
    c.esp = c.esp + 0x8u;  // 00676DD6 add esp, 0x08
    c.esi = 0u;  // 00676DD9 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebx)) ? 1u : 0u);  // 00676DDD setnle al
    if (c.eax == c.ebx) goto loc_00676E2F;  // 00676DE2 jz 0x00676E2F
loc_00676DE4:
    if (c.esi >= c.edi) {  // 00676DE6 jb 0x00676DFD
        c.eax = c.esi + 0x1u;  // 00676DE8 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00676DEB lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00676DEE push ecx
        Push(c, c.eax);  // 00676DEF push eax
        c.ecx = c.esp + 0x1Cu;  // 00676DF0 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x00676DF9);  // 00676DF4 call 0x00015A90
        c.edi = R32(c.esp + 0x1Cu);  // 00676DF9 mov edi, [esp+0x1C]
    }
    c.edx = R32(c.esp + 0x14u);  // 00676DFD mov edx, [esp+0x14]
    c.eax = c.esp + 0x10u;  // 00676E01 lea eax, [esp+0x10]
    Push(c, 0x7F64F4u);  // 00676E05 push 0x7F64F4
    Push(c, c.eax);  // 00676E0A push eax
    c.ebp = c.edx + c.esi * 4;  // 00676E0B lea ebp, [edx+esi*4]
    CallAt(c, 0x0011D890, 0x00676E13);  // 00676E0E call 0x0011D890
    c.eax = R32(c.eax);  // 00676E13 mov eax, [eax]
    c.ecx = R32(c.ebp);  // 00676E15 mov ecx, [ebp]
    Push(c, c.eax);  // 00676E18 push eax
    Push(c, c.ecx);  // 00676E19 push ecx
    CallAt(c, R32(0x9221A4u), 0x00676E20);  // 00676E1A call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00676E20 add esp, 0x10
    c.esi = c.esi + 1u;  // 00676E23 inc esi
    c.eax = 0u;  // 00676E24 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 00676E28 setl al
    if (c.eax != c.ebx) goto loc_00676DE4;  // 00676E2D jnz 0x00676DE4
loc_00676E2F:
    Push(c, c.ebx);  // 00676E2F push ebx
    CallAt(c, 0x0011E540, 0x00676E35);  // 00676E30 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00676E35 add esp, 0x04
    Push(c, 0x8148A0u);  // 00676E38 push 0x8148A0
    c.ecx = c.esp + 0x14u;  // 00676E3D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00676E46);  // 00676E41 call 0x0011EB50
    Push(c, c.ebx);  // 00676E46 push ebx
    Push(c, c.ebx);  // 00676E47 push ebx
    Push(c, c.ebx);  // 00676E48 push ebx
    c.ecx = c.esp + 0x1Cu;  // 00676E49 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00676E4D push 0xD786B4C
    Push(c, c.ecx);  // 00676E52 push ecx
    W8(c.esp + 0x78u, uint8_t(0x7u));  // 00676E53 mov byte ptr [esp+0x78], 0x07
    CallAt(c, R32(0x9221C4u), 0x00676E5E);  // 00676E58 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00676E5E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00676E61 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00676E65 mov esi, eax
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 00676E67 mov byte ptr [esp+0x64], 0x03
    CallAt(c, 0x0011D640, 0x00676E71);  // 00676E6C call 0x0011D640
    LoadSS(c, 0, R32(0x83F11Cu));  // 00676E71 movss xmm0, dword ptr [0x0083F11C]
    c.eax = 0xD4F7F8B4u;  // 00676E79 mov eax, 0xD4F7F8B4
    Push(c, c.eax);  // 00676E7E push eax
    Push(c, c.ecx);  // 00676E7F push ecx
    c.eax = c.esp;  // 00676E80 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00676E82 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00676E86 movss xmm0, dword ptr [0x0083EC9C]
    W32(c.esp + 0x18u, c.esp);  // 00676E8E mov [esp+0x18], esp
    Push(c, c.ecx);  // 00676E92 push ecx
    c.eax = c.esp;  // 00676E93 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00676E95 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00676E99 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x1Cu, c.esp);  // 00676EA1 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00676EA5 push ecx
    c.eax = c.esp;  // 00676EA6 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00676EA8 movss [eax], xmm0
    c.xmm[0] = X86Xmm{};  // 00676EAC xorps xmm0, xmm0
    W32(c.esp + 0x20u, c.esp);  // 00676EAF mov [esp+0x20], esp
    Push(c, c.ecx);  // 00676EB3 push ecx
    c.eax = c.esp;  // 00676EB4 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00676EB6 movss [eax], xmm0
    W32(c.esp + 0x24u, c.esp);  // 00676EBA mov [esp+0x24], esp
    Push(c, c.ecx);  // 00676EBE push ecx
    c.eax = c.esp;  // 00676EBF mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00676EC1 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EF08u));  // 00676EC5 movss xmm0, dword ptr [0x0083EF08]
    W32(c.esp + 0x28u, c.esp);  // 00676ECD mov [esp+0x28], esp
    Push(c, c.ecx);  // 00676ED1 push ecx
    c.eax = c.esp;  // 00676ED2 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00676ED4 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 00676ED8 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00676ED9 movss [eax], xmm0
    c.eax = c.esp;  // 00676EDD mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00676EDF mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 00676EE3 mov [eax], esi
    CallAt(c, 0x0016FA40, 0x00676EEA);  // 00676EE5 call 0x0016FA40
    c.esp = c.esp + 0x20u;  // 00676EEA add esp, 0x20
    Push(c, 0x814884u);  // 00676EED push 0x814884
    c.ecx = c.esp + 0x14u;  // 00676EF2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00676EFB);  // 00676EF6 call 0x0011EB50
    Push(c, c.ebx);  // 00676EFB push ebx
    Push(c, c.ebx);  // 00676EFC push ebx
    Push(c, c.ebx);  // 00676EFD push ebx
    c.edx = c.esp + 0x1Cu;  // 00676EFE lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00676F02 push 0xD786B4C
    Push(c, c.edx);  // 00676F07 push edx
    W8(c.esp + 0x78u, uint8_t(0x8u));  // 00676F08 mov byte ptr [esp+0x78], 0x08
    CallAt(c, R32(0x9221C4u), 0x00676F13);  // 00676F0D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00676F13 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00676F16 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00676F1A mov esi, eax
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 00676F1C mov byte ptr [esp+0x64], 0x03
    CallAt(c, 0x0011D640, 0x00676F26);  // 00676F21 call 0x0011D640
    c.eax = c.esp + 0x50u;  // 00676F26 lea eax, [esp+0x50]
    Push(c, c.esi);  // 00676F2A push esi
    Push(c, c.eax);  // 00676F2B push eax
    CallAt(c, R32(0x922B20u), 0x00676F32);  // 00676F2C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00676F32 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00676F34 mov edx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 00676F37 mov [esp+0x4C], ecx
    c.eax = R32(c.eax + 0x8u);  // 00676F3B mov eax, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x4Cu));  // 00676F3E movss xmm2, dword ptr [esp+0x4C]
    Push(c, c.ecx);  // 00676F44 push ecx
    W32(c.esp + 0x54u, c.edx);  // 00676F45 mov [esp+0x54], edx
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 00676F49 movss xmm1, dword ptr [esp+0x54]
    W32(c.esp + 0x58u, c.eax);  // 00676F4F mov [esp+0x58], eax
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 00676F53 movss xmm0, dword ptr [esp+0x58]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB68u);  // 00676F59 subss xmm0, [0x0083EB68]
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 00676F61 movss [esp+0x50], xmm2
    c.edx = R32(c.esp + 0x50u);  // 00676F67 mov edx, [esp+0x50]
    c.ecx = c.esp;  // 00676F6B mov ecx, esp
    W32(c.ecx, c.edx);  // 00676F6D mov [ecx], edx
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00676F6F movss [esp+0x54], xmm1
    c.eax = R32(c.esp + 0x54u);  // 00676F75 mov eax, [esp+0x54]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00676F79 movss [esp+0x58], xmm0
    c.edx = R32(c.esp + 0x58u);  // 00676F7F mov edx, [esp+0x58]
    W32(c.ecx + 0x4u, c.eax);  // 00676F83 mov [ecx+0x04], eax
    Push(c, c.esi);  // 00676F86 push esi
    W32(c.ecx + 0x8u, c.edx);  // 00676F87 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x00676F90);  // 00676F8A call [0x00922B24]
    LoadSS(c, 0, R32(0x83EBF0u));  // 00676F90 movss xmm0, dword ptr [0x0083EBF0]
    c.esp = c.esp + 0xCu;  // 00676F98 add esp, 0x0C
    c.eax = c.esp;  // 00676F9B mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00676F9D movss [eax], xmm0
    LoadSS(c, 0, R32(0x7F6180u));  // 00676FA1 movss xmm0, dword ptr [0x007F6180]
    W32(c.esp + 0x14u, c.esp);  // 00676FA9 mov [esp+0x14], esp
    Push(c, c.ecx);  // 00676FAD push ecx
    c.eax = c.esp;  // 00676FAE mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00676FB0 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB9Cu));  // 00676FB4 movss xmm0, dword ptr [0x0083EB9C]
    W32(c.esp + 0x18u, c.esp);  // 00676FBC mov [esp+0x18], esp
    Push(c, c.ecx);  // 00676FC0 push ecx
    c.eax = c.esp;  // 00676FC1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00676FC3 mov [esp+0x1C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 00676FC7 movss [eax], xmm0
    c.esp = c.esp - 0xCu;  // 00676FCB sub esp, 0x0C
    c.ecx = c.esp;  // 00676FCE mov ecx, esp
    c.eax = c.esp + 0x2Cu;  // 00676FD0 lea eax, [esp+0x2C]
    W32(c.esp + 0x28u, c.esp);  // 00676FD4 mov [esp+0x28], esp
    Push(c, c.eax);  // 00676FD8 push eax
    W32(c.ecx, c.ebx);  // 00676FD9 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00676FDB mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00676FDE mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00676FE6);  // 00676FE1 call 0x0045C270
    Push(c, c.ecx);  // 00676FE6 push ecx
    c.eax = c.esp;  // 00676FE7 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00676FE9 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 00676FED mov [eax], esi
    CallAt(c, 0x00675750, 0x00676FF4);  // 00676FEF call 0x00675750
    Push(c, 0x3F000000u);  // 00676FF4 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00676FFE);  // 00676FF9 call 0x0011E4F0
    c.edx = R32(c.esp + 0x54u);  // 00676FFE mov edx, [esp+0x54]
    c.eax = 0u;  // 00677002 xor eax, eax
    c.esp = c.esp + 0x20u;  // 00677004 add esp, 0x20
    c.esi = 0u;  // 00677007 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 0067700B setnle al
    if (c.eax == c.ebx) goto loc_00677055;  // 00677010 jz 0x00677055
loc_00677012:
    if (c.esi < R32(c.esp + 0x28u)) {  // 00677016 jnb 0x00677021
        c.ecx = R32(c.esp + 0x20u);  // 00677018 mov ecx, [esp+0x20]
        c.eax = c.ecx + c.esi * 4;  // 0067701C lea eax, [ecx+esi*4]
        goto loc_00677039;  // 0067701F jmp 0x00677039
    }
    c.eax = c.esi + 0x1u;  // 00677021 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00677024 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00677027 push edx
    Push(c, c.eax);  // 00677028 push eax
    c.ecx = c.esp + 0x28u;  // 00677029 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00677032);  // 0067702D call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 00677032 mov eax, [esp+0x20]
    c.eax = c.eax + c.esi * 4;  // 00677036 lea eax, [eax+esi*4]
loc_00677039:
    c.eax = R32(c.eax);  // 00677039 mov eax, [eax]
    Push(c, c.eax);  // 0067703B push eax
    CallAt(c, R32(0x922540u), 0x00677042);  // 0067703C call [0x00922540]
    c.edx = R32(c.esp + 0x38u);  // 00677042 mov edx, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 00677046 add esp, 0x04
    c.esi = c.esi + 1u;  // 00677049 inc esi
    c.eax = 0u;  // 0067704A xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0067704E setl al
    if (c.eax != c.ebx) goto loc_00677012;  // 00677053 jnz 0x00677012
loc_00677055:
    c.eax = R32(0x921F4Cu);  // 00677055 mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 0067705C jz 0x00677063
        c.ecx = c.eax + 0x4u;  // 0067705E lea ecx, [eax+0x04]
        goto loc_00677065;  // 00677061 jmp 0x00677065
    }
    c.ecx = 0u;  // 00677063 xor ecx, ecx
loc_00677065:
    Push(c, 0x81486Cu);  // 00677065 push 0x81486C
    Push(c, c.ecx);  // 0067706A push ecx
    c.ecx = R32(c.ecx);  // 0067706B mov ecx, [ecx]
    c.eax = c.esp;  // 0067706D mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0067706F mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00677073 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0067707A);  // 00677075 call 0x0011E750
    c.edx = R32(c.esp + 0x48u);  // 0067707A mov edx, [esp+0x48]
    c.eax = 0u;  // 0067707E xor eax, eax
    c.esp = c.esp + 0x8u;  // 00677080 add esp, 0x08
    c.esi = 0u;  // 00677083 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 00677087 setnle al
    if (c.eax == c.ebx) goto loc_006770CC;  // 0067708C jz 0x006770CC
    c.edi = c.edi;  // 0067708E mov edi, edi
loc_00677090:
    if (c.esi >= c.edi) {  // 00677092 jb 0x006770A9
        c.eax = c.esi + 0x1u;  // 00677094 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00677097 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0067709A push ecx
        Push(c, c.eax);  // 0067709B push eax
        c.ecx = c.esp + 0x1Cu;  // 0067709C lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x006770A5);  // 006770A0 call 0x00015A90
        c.edi = R32(c.esp + 0x1Cu);  // 006770A5 mov edi, [esp+0x1C]
    }
    c.edx = R32(c.esp + 0x14u);  // 006770A9 mov edx, [esp+0x14]
    c.eax = c.edx + c.esi * 4;  // 006770AD lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 006770B0 mov eax, [eax]
    Push(c, c.eax);  // 006770B2 push eax
    CallAt(c, R32(0x922540u), 0x006770B9);  // 006770B3 call [0x00922540]
    c.edx = R32(c.esp + 0x44u);  // 006770B9 mov edx, [esp+0x44]
    c.esp = c.esp + 0x4u;  // 006770BD add esp, 0x04
    c.esi = c.esi + 1u;  // 006770C0 inc esi
    c.eax = 0u;  // 006770C1 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 006770C5 setl al
    if (c.eax != c.ebx) goto loc_00677090;  // 006770CA jnz 0x00677090
loc_006770CC:
    c.eax = R32(0x921F4Cu);  // 006770CC mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x898u);  // 006770D1 mov eax, [eax+0x898]
    Push(c, c.eax);  // 006770D7 push eax
    CallAt(c, R32(0x922540u), 0x006770DE);  // 006770D8 call [0x00922540]
    c.eax = R32(c.esp + 0x24u);  // 006770DE mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 006770E2 add esp, 0x04
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 006770E7 mov byte ptr [esp+0x64], 0x02
    if (ua != ub) {  // 006770EC jz 0x006770F7
        Push(c, c.eax);  // 006770EE push eax
        CallAt(c, 0x002F5E10, 0x006770F4);  // 006770EF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006770F4 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x14u);  // 006770F7 mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 006770FD mov byte ptr [esp+0x64], 0x01
    if (ua != ub) {  // 00677102 jz 0x0067710D
        Push(c, c.eax);  // 00677104 push eax
        CallAt(c, 0x002F5E10, 0x0067710A);  // 00677105 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0067710A add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 0067710D mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 00677113 mov byte ptr [esp+0x64], 0x00
    if (ua != ub) {  // 00677118 jz 0x00677123
        Push(c, c.eax);  // 0067711A push eax
        CallAt(c, 0x002F5E10, 0x00677120);  // 0067711B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00677120 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x38u);  // 00677123 mov eax, [esp+0x38]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 00677129 mov dword ptr [esp+0x64], 0xFFFFFFFF
    if (ua != ub) {  // 00677131 jz 0x0067713C
        Push(c, c.eax);  // 00677133 push eax
        CallAt(c, 0x002F5E10, 0x00677139);  // 00677134 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00677139 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x5Cu);  // 0067713C mov ecx, [esp+0x5C]
    c.edi = Pop(c);  // 00677140 pop edi
    c.esi = Pop(c);  // 00677141 pop esi
    c.ebp = Pop(c);  // 00677142 pop ebp
    W32(c.fs_base, c.ecx);  // 00677143 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0067714A pop ebx
    c.esp = c.esp + 0x58u;  // 0067714B add esp, 0x58
    return Ret(c);  // 0067714E ret
}

// BroLvl_troina_Delete_WaitTill_66E3D0_targetname (00686D60): calls the script interface's GScr_Delete, BroLvl_troina_WaitTill_66E3D0, the script interface's Player_Call24EBF0, the script interface's GScr_GetNode ("targetname", "ev6_start_hawkins_a"), the script interface's ScrPathNode_GetOrigin, Scr_StartThread_ent_vec_vec_f_TROINA, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "jl127"), the script interface's ScrPathNode_GetOrigin, Scr_StartThread_ent_vec_vec_f_TROINA, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "jl126"), the script interface's ScrPathNode_GetOrigin, Scr_StartThread_ent_vec_vec_f_TROINA, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_IsAlive, the script interface's GScr_GetNode ("targetname", "jl128"), the script interface's ScrPathNode_GetOrigin, Scr_StartThread_ent_vec_vec_f_TROINA, the script interface's GScr_SetGoalPosFromNode, the script interface's ScrSentient_SetFloat_18, the script interface's GScr_IsAlive, the script interface's GScr_GetNode ("targetname", "jl125"), the script interface's ScrPathNode_GetOrigin, Scr_StartThread_ent_vec_vec_f_TROINA, the script interface's GScr_SetGoalPosFromNode, the script interface's ScrSentient_SetFloat_18 (4 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GameApi_SetFlag927314; sets to 1 the bytes +0x8F0, +0x5C, +0x860 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_troina_Delete_WaitTill_66E3D0_targetname(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    Push(c, 0xFFFFFFFFu);  // 00686D60 push 0xFFFFFFFF
    Push(c, 0x35ADC9u);  // 00686D62 push 0x35ADC9
    c.eax = R32(c.fs_base);  // 00686D67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00686D6D push eax
    W32(c.fs_base, c.esp);  // 00686D6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00686D75 sub esp, 0x3C
    LoadSS(c, 0, R32(0x922EB8u));  // 00686D78 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(0x921F4Cu);  // 00686D80 mov eax, [0x00921F4C]
    Push(c, c.ebx);  // 00686D85 push ebx
    c.ebx = 0u;  // 00686D86 xor ebx, ebx
    W32(c.esp + 0x4u, c.ebx);  // 00686D88 mov [esp+0x04], ebx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00686D8C movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00686D92 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00686D98 movss [esp+0x24], xmm0
    c.eax = R32(c.eax + 0x898u);  // 00686D9E mov eax, [eax+0x898]
    Push(c, c.esi);  // 00686DA4 push esi
    Push(c, c.eax);  // 00686DA5 push eax
    CallAt(c, R32(0x922540u), 0x00686DAC);  // 00686DA6 call [0x00922540]
    c.ecx = R32(0x921F4Cu);  // 00686DAC mov ecx, [0x00921F4C]
    LoadSS(c, 0, R32(0x8137B8u));  // 00686DB2 movss xmm0, dword ptr [0x008137B8]
    W8(c.ecx + 0x8F0u, uint8_t(0x1u));  // 00686DBA mov byte ptr [ecx+0x8F0], 0x01
    c.edx = R32(0x921F4Cu);  // 00686DC1 mov edx, [0x00921F4C]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00686DC7 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x8137B4u));  // 00686DCD movss xmm0, dword ptr [0x008137B4]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00686DD5 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x8137B0u));  // 00686DDB movss xmm0, dword ptr [0x008137B0]
    W32(c.edx + 0x158u, 0x2u);  // 00686DE3 mov dword ptr [edx+0x158], 0x02
    c.esi = c.esp;  // 00686DED mov esi, esp
    W32(c.esi, c.ebx);  // 00686DEF mov [esi], ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00686DF1 movss [esp+0x44], xmm0
    c.xmm[0] = X86Xmm{};  // 00686DF7 xorps xmm0, xmm0
    W32(c.esp + 0x14u, c.esp);  // 00686DFA mov [esp+0x14], esp
    c.esp = c.esp - 0xCu;  // 00686DFE sub esp, 0x0C
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00686E01 movss [esp+0x3C], xmm0
    c.eax = R32(c.esp + 0x3Cu);  // 00686E07 mov eax, [esp+0x3C]
    c.esi = c.esp;  // 00686E0B mov esi, esp
    W32(c.esi, c.eax);  // 00686E0D mov [esi], eax
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00686E0F movss [esp+0x40], xmm0
    c.ecx = R32(c.esp + 0x40u);  // 00686E15 mov ecx, [esp+0x40]
    LoadSS(c, 0, R32(0x83EEACu));  // 00686E19 movss xmm0, dword ptr [0x0083EEAC]
    W32(c.esi + 0x4u, c.ecx);  // 00686E21 mov [esi+0x04], ecx
    W32(c.esp + 0x24u, c.eax);  // 00686E24 mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.ecx);  // 00686E28 mov [esp+0x28], ecx
    c.ecx = R32(c.esp + 0x48u);  // 00686E2C mov ecx, [esp+0x48]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00686E30 movss [esp+0x44], xmm0
    c.edx = R32(c.esp + 0x44u);  // 00686E36 mov edx, [esp+0x44]
    W32(c.esi + 0x8u, c.edx);  // 00686E3A mov [esi+0x08], edx
    c.esp = c.esp - 0xCu;  // 00686E3D sub esp, 0x0C
    W32(c.esp + 0x38u, c.edx);  // 00686E40 mov [esp+0x38], edx
    c.edx = R32(c.esp + 0x58u);  // 00686E44 mov edx, [esp+0x58]
    c.eax = c.esp;  // 00686E48 mov eax, esp
    W32(c.eax, c.ecx);  // 00686E4A mov [eax], ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 00686E4C mov ecx, [esp+0x5C]
    W32(c.eax + 0x4u, c.edx);  // 00686E50 mov [eax+0x04], edx
    c.edx = R32(0x921F4Cu);  // 00686E53 mov edx, [0x00921F4C]
    Push(c, c.ecx);  // 00686E59 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00686E5A mov [eax+0x08], ecx
    c.ecx = R32(c.edx + 0x7F8u);  // 00686E5D mov ecx, [edx+0x7F8]
    c.eax = c.esp;  // 00686E63 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00686E65 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 00686E69 mov [eax], ecx
    CallAt(c, 0x0066E3D0, 0x00686E70);  // 00686E6B call 0x0066E3D0
    c.xmm[0] = X86Xmm{};  // 00686E70 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x7F6540u));  // 00686E73 movss xmm1, dword ptr [0x007F6540]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00686E7B movss [esp+0x58], xmm0
    c.edx = R32(c.esp + 0x58u);  // 00686E81 mov edx, [esp+0x58]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00686E85 movss [esp+0x60], xmm0
    c.ecx = R32(c.esp + 0x60u);  // 00686E8B mov ecx, [esp+0x60]
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 00686E8F movss [esp+0x5C], xmm1
    c.eax = R32(c.esp + 0x5Cu);  // 00686E95 mov eax, [esp+0x5C]
    W32(c.esp + 0x40u, c.edx);  // 00686E99 mov [esp+0x40], edx
    c.edx = R32(0x921F4Cu);  // 00686E9D mov edx, [0x00921F4C]
    W32(c.esp + 0x48u, c.ecx);  // 00686EA3 mov [esp+0x48], ecx
    c.ecx = c.esp + 0x40u;  // 00686EA7 lea ecx, [esp+0x40]
    W32(c.esp + 0x44u, c.eax);  // 00686EAB mov [esp+0x44], eax
    c.eax = R32(c.edx + 0x7F8u);  // 00686EAF mov eax, [edx+0x7F8]
    Push(c, c.ecx);  // 00686EB5 push ecx
    Push(c, c.eax);  // 00686EB6 push eax
    CallAt(c, R32(0x9227FCu), 0x00686EBD);  // 00686EB7 call [0x009227FC]
    c.esp = c.esp + 0x28u;  // 00686EBD add esp, 0x28
    Push(c, 0x82DDA8u);  // 00686EC0 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00686EC5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00686ECE);  // 00686EC9 call 0x0011EB50
    W32(c.esp + 0x4Cu, c.ebx);  // 00686ECE mov [esp+0x4C], ebx
    Push(c, 0x814DF0u);  // 00686ED2 push 0x814DF0
    c.ecx = c.esp + 0x10u;  // 00686ED7 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00686EE0);  // 00686EDB call 0x0011EB50
    Push(c, c.ebx);  // 00686EE0 push ebx
    Push(c, c.ebx);  // 00686EE1 push ebx
    c.edx = c.esp + 0x18u;  // 00686EE2 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00686EE6 push edx
    c.eax = c.esp + 0x18u;  // 00686EE7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00686EEB push eax
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 00686EEC mov byte ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221CCu), 0x00686EF7);  // 00686EF1 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00686EF7 add esp, 0x10
    c.esi = c.esi | 0xFFFFFFFFu;  // 00686EFA or esi, 0xFFFFFFFF
    zf = c.eax == c.esi;  // 00686EFD cmp eax, esi
    if (zf) c.eax = c.ebx;  // 00686EFF cmovz eax, ebx
    c.ecx = c.esp + 0xCu;  // 00686F02 lea ecx, [esp+0x0C]
    W32(c.esp + 0x8u, c.eax);  // 00686F06 mov [esp+0x08], eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00686F0A mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00686F13);  // 00686F0E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00686F13 lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.esi);  // 00686F17 mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x00686F20);  // 00686F1B call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00686F20 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00686F24 push ecx
    c.edx = c.esp + 0x30u;  // 00686F25 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00686F29 push edx
    W32(c.esp + 0x18u, c.ebx);  // 00686F2A mov [esp+0x18], ebx
    CallAt(c, R32(0x922AB8u), 0x00686F34);  // 00686F2E call [0x00922AB8]
    c.ecx = R32(c.eax);  // 00686F34 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00686F36 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00686F39 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00686F3C add esp, 0x08
    W32(c.esp + 0x38u, c.ecx);  // 00686F3F mov [esp+0x38], ecx
    c.ecx = c.esp + 0x10u;  // 00686F43 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00686F47 push ecx
    W32(c.esp + 0x40u, c.edx);  // 00686F48 mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 00686F4C mov [esp+0x44], eax
    c.edx = c.esp + 0x18u;  // 00686F50 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00686F54 push edx
    c.eax = c.esp + 0x40u;  // 00686F55 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00686F59 push eax
    Push(c, c.ecx);  // 00686F5A push ecx
    c.ecx = R32(0x921F4Cu);  // 00686F5B mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8E8u);  // 00686F61 mov edx, [ecx+0x8E8]
    c.eax = c.esp;  // 00686F67 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00686F69 mov [esp+0x1C], esp
    Push(c, 0x66E3D0u);  // 00686F6D push 0x66E3D0
    Push(c, c.ebx);  // 00686F72 push ebx
    Push(c, c.ebx);  // 00686F73 push ebx
    Push(c, c.ebx);  // 00686F74 push ebx
    Push(c, c.ebx);  // 00686F75 push ebx
    W32(c.eax, c.edx);  // 00686F76 mov [eax], edx
    CallAt(c, 0x00690B90, 0x00686F7D);  // 00686F78 call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 00686F7D mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8E8u);  // 00686F82 mov eax, [eax+0x8E8]
    c.ecx = c.esp + 0x2Cu;  // 00686F88 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00686F8C push ecx
    Push(c, c.eax);  // 00686F8D push eax
    CallAt(c, R32(0x922688u), 0x00686F94);  // 00686F8E call [0x00922688]
    c.esp = c.esp + 0x2Cu;  // 00686F94 add esp, 0x2C
    Push(c, 0x82DDA8u);  // 00686F97 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00686F9C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00686FA5);  // 00686FA0 call 0x0011EB50
    Push(c, 0x8155A0u);  // 00686FA5 push 0x8155A0
    c.ecx = c.esp + 0x14u;  // 00686FAA lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0x2u);  // 00686FAE mov dword ptr [esp+0x50], 0x02
    CallAt(c, 0x0011EB50, 0x00686FBB);  // 00686FB6 call 0x0011EB50
    Push(c, c.ebx);  // 00686FBB push ebx
    Push(c, c.ebx);  // 00686FBC push ebx
    c.edx = c.esp + 0x14u;  // 00686FBD lea edx, [esp+0x14]
    Push(c, c.edx);  // 00686FC1 push edx
    c.eax = c.esp + 0x1Cu;  // 00686FC2 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00686FC6 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 00686FC7 mov byte ptr [esp+0x5C], 0x03
    CallAt(c, R32(0x9221CCu), 0x00686FD2);  // 00686FCC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00686FD2 add esp, 0x10
    zf = c.eax == c.esi;  // 00686FD5 cmp eax, esi
    if (zf) c.eax = c.ebx;  // 00686FD7 cmovz eax, ebx
    W32(c.esp + 0x8u, c.eax);  // 00686FDA mov [esp+0x08], eax
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 00686FDE mov byte ptr [esp+0x4C], 0x02
    c.ecx = c.esp + 0x10u;  // 00686FE3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x00686FEC);  // 00686FE7 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00686FEC lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 00686FF0 mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x00686FF9);  // 00686FF4 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00686FF9 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00686FFD push ecx
    c.edx = c.esp + 0x30u;  // 00686FFE lea edx, [esp+0x30]
    Push(c, c.edx);  // 00687002 push edx
    W32(c.esp + 0x18u, c.ebx);  // 00687003 mov [esp+0x18], ebx
    CallAt(c, R32(0x922AB8u), 0x0068700D);  // 00687007 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0068700D mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0068700F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00687012 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00687015 add esp, 0x08
    W32(c.esp + 0x38u, c.ecx);  // 00687018 mov [esp+0x38], ecx
    c.ecx = c.esp + 0x10u;  // 0068701C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00687020 push ecx
    W32(c.esp + 0x40u, c.edx);  // 00687021 mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 00687025 mov [esp+0x44], eax
    c.edx = c.esp + 0x18u;  // 00687029 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068702D push edx
    c.eax = c.esp + 0x40u;  // 0068702E lea eax, [esp+0x40]
    Push(c, c.eax);  // 00687032 push eax
    Push(c, c.ecx);  // 00687033 push ecx
    c.ecx = R32(0x921F4Cu);  // 00687034 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x840u);  // 0068703A mov edx, [ecx+0x840]
    c.eax = c.esp;  // 00687040 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00687042 mov [esp+0x1C], esp
    Push(c, 0x66E3D0u);  // 00687046 push 0x66E3D0
    Push(c, c.ebx);  // 0068704B push ebx
    Push(c, c.ebx);  // 0068704C push ebx
    Push(c, c.ebx);  // 0068704D push ebx
    Push(c, c.ebx);  // 0068704E push ebx
    W32(c.eax, c.edx);  // 0068704F mov [eax], edx
    CallAt(c, 0x00690B90, 0x00687056);  // 00687051 call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 00687056 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x840u);  // 0068705B mov eax, [eax+0x840]
    c.ecx = c.esp + 0x2Cu;  // 00687061 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00687065 push ecx
    Push(c, c.eax);  // 00687066 push eax
    CallAt(c, R32(0x922688u), 0x0068706D);  // 00687067 call [0x00922688]
    c.esp = c.esp + 0x2Cu;  // 0068706D add esp, 0x2C
    Push(c, 0x82DDA8u);  // 00687070 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00687075 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0068707E);  // 00687079 call 0x0011EB50
    Push(c, 0x815598u);  // 0068707E push 0x815598
    c.ecx = c.esp + 0x14u;  // 00687083 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0x4u);  // 00687087 mov dword ptr [esp+0x50], 0x04
    CallAt(c, 0x0011EB50, 0x00687094);  // 0068708F call 0x0011EB50
    Push(c, c.ebx);  // 00687094 push ebx
    Push(c, c.ebx);  // 00687095 push ebx
    c.edx = c.esp + 0x14u;  // 00687096 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0068709A push edx
    c.eax = c.esp + 0x1Cu;  // 0068709B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0068709F push eax
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 006870A0 mov byte ptr [esp+0x5C], 0x05
    CallAt(c, R32(0x9221CCu), 0x006870AB);  // 006870A5 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006870AB add esp, 0x10
    zf = c.eax == c.esi;  // 006870AE cmp eax, esi
    if (zf) c.eax = c.ebx;  // 006870B0 cmovz eax, ebx
    c.ecx = c.esp + 0x10u;  // 006870B3 lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 006870B7 mov [esp+0x08], eax
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 006870BB mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011D640, 0x006870C5);  // 006870C0 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 006870C5 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 006870C9 mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x006870D2);  // 006870CD call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 006870D2 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 006870D6 push ecx
    c.edx = c.esp + 0x30u;  // 006870D7 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006870DB push edx
    W32(c.esp + 0x18u, c.ebx);  // 006870DC mov [esp+0x18], ebx
    CallAt(c, R32(0x922AB8u), 0x006870E6);  // 006870E0 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006870E6 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006870E8 mov edx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 006870EB add esp, 0x08
    W32(c.esp + 0x38u, c.ecx);  // 006870EE mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 006870F2 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 006870F6 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x10u;  // 006870F9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006870FD push ecx
    W32(c.esp + 0x44u, c.eax);  // 006870FE mov [esp+0x44], eax
    c.edx = c.esp + 0x18u;  // 00687102 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00687106 push edx
    c.eax = c.esp + 0x40u;  // 00687107 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0068710B push eax
    Push(c, c.ecx);  // 0068710C push ecx
    c.ecx = R32(0x921F4Cu);  // 0068710D mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x854u);  // 00687113 mov edx, [ecx+0x854]
    c.eax = c.esp;  // 00687119 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068711B mov [esp+0x1C], esp
    Push(c, 0x66E3D0u);  // 0068711F push 0x66E3D0
    Push(c, c.ebx);  // 00687124 push ebx
    Push(c, c.ebx);  // 00687125 push ebx
    Push(c, c.ebx);  // 00687126 push ebx
    Push(c, c.ebx);  // 00687127 push ebx
    W32(c.eax, c.edx);  // 00687128 mov [eax], edx
    CallAt(c, 0x00690B90, 0x0068712F);  // 0068712A call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 0068712F mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x854u);  // 00687134 mov eax, [eax+0x854]
    c.ecx = c.esp + 0x2Cu;  // 0068713A lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0068713E push ecx
    Push(c, c.eax);  // 0068713F push eax
    CallAt(c, R32(0x922688u), 0x00687146);  // 00687140 call [0x00922688]
    c.edx = R32(0x921F4Cu);  // 00687146 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 0068714C mov eax, [edx+0x900]
    Push(c, c.eax);  // 00687152 push eax
    CallAt(c, R32(0x922214u), 0x00687159);  // 00687153 call [0x00922214]
    c.esp = c.esp + 0x30u;  // 00687159 add esp, 0x30
    if (c.eax == 0) goto loc_00687273;  // 0068715E jz 0x00687273
    c.ecx = R32(0x921F4Cu);  // 00687164 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x900u);  // 0068716A mov eax, [ecx+0x900]
    Push(c, c.eax);  // 00687170 push eax
    CallAt(c, R32(0x922210u), 0x00687177);  // 00687171 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00687177 add esp, 0x04
    if (c.eax == 0) goto loc_00687273;  // 0068717C jz 0x00687273
    Push(c, 0x82DDA8u);  // 00687182 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00687187 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00687190);  // 0068718B call 0x0011EB50
    Push(c, 0x815590u);  // 00687190 push 0x815590
    c.ecx = c.esp + 0x14u;  // 00687195 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0x6u);  // 00687199 mov dword ptr [esp+0x50], 0x06
    CallAt(c, 0x0011EB50, 0x006871A6);  // 006871A1 call 0x0011EB50
    Push(c, c.ebx);  // 006871A6 push ebx
    Push(c, c.ebx);  // 006871A7 push ebx
    c.edx = c.esp + 0x14u;  // 006871A8 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006871AC push edx
    c.eax = c.esp + 0x1Cu;  // 006871AD lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006871B1 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x7u));  // 006871B2 mov byte ptr [esp+0x5C], 0x07
    CallAt(c, R32(0x9221CCu), 0x006871BD);  // 006871B7 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006871BD add esp, 0x10
    zf = c.eax == c.esi;  // 006871C0 cmp eax, esi
    if (zf) c.eax = c.ebx;  // 006871C2 cmovz eax, ebx
    c.ecx = c.esp + 0x10u;  // 006871C5 lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 006871C9 mov [esp+0x08], eax
    W8(c.esp + 0x4Cu, uint8_t(0x6u));  // 006871CD mov byte ptr [esp+0x4C], 0x06
    CallAt(c, 0x0011D640, 0x006871D7);  // 006871D2 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 006871D7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 006871DB mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x006871E4);  // 006871DF call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 006871E4 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 006871E8 push ecx
    c.edx = c.esp + 0x30u;  // 006871E9 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006871ED push edx
    W32(c.esp + 0x18u, c.ebx);  // 006871EE mov [esp+0x18], ebx
    CallAt(c, R32(0x922AB8u), 0x006871F8);  // 006871F2 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006871F8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006871FA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006871FD mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00687200 add esp, 0x08
    W32(c.esp + 0x38u, c.ecx);  // 00687203 mov [esp+0x38], ecx
    c.ecx = c.esp + 0x10u;  // 00687207 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0068720B push ecx
    W32(c.esp + 0x40u, c.edx);  // 0068720C mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 00687210 mov [esp+0x44], eax
    c.edx = c.esp + 0x18u;  // 00687214 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00687218 push edx
    c.eax = c.esp + 0x40u;  // 00687219 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0068721D push eax
    Push(c, c.ecx);  // 0068721E push ecx
    c.ecx = R32(0x921F4Cu);  // 0068721F mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x900u);  // 00687225 mov edx, [ecx+0x900]
    c.eax = c.esp;  // 0068722B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068722D mov [esp+0x1C], esp
    Push(c, 0x66E3D0u);  // 00687231 push 0x66E3D0
    Push(c, c.ebx);  // 00687236 push ebx
    Push(c, c.ebx);  // 00687237 push ebx
    Push(c, c.ebx);  // 00687238 push ebx
    Push(c, c.ebx);  // 00687239 push ebx
    W32(c.eax, c.edx);  // 0068723A mov [eax], edx
    CallAt(c, 0x00690B90, 0x00687241);  // 0068723C call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 00687241 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x900u);  // 00687246 mov eax, [eax+0x900]
    c.ecx = c.esp + 0x2Cu;  // 0068724C lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00687250 push ecx
    Push(c, c.eax);  // 00687251 push eax
    CallAt(c, R32(0x922688u), 0x00687258);  // 00687252 call [0x00922688]
    c.edx = R32(0x921F4Cu);  // 00687258 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 0068725E mov eax, [edx+0x900]
    Push(c, 0x42800000u);  // 00687264 push 0x42800000
    Push(c, c.eax);  // 00687269 push eax
    CallAt(c, R32(0x922DF4u), 0x00687270);  // 0068726A call [0x00922DF4]
    c.esp = c.esp + 0x34u;  // 00687270 add esp, 0x34
loc_00687273:
    c.ecx = R32(0x921F4Cu);  // 00687273 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8BCu);  // 00687279 mov edx, [ecx+0x8BC]
    Push(c, c.edx);  // 0068727F push edx
    CallAt(c, R32(0x922214u), 0x00687286);  // 00687280 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00687286 add esp, 0x04
    if (c.eax == 0) goto loc_0068739F;  // 0068728B jz 0x0068739F
    c.eax = R32(0x921F4Cu);  // 00687291 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8BCu);  // 00687296 mov eax, [eax+0x8BC]
    Push(c, c.eax);  // 0068729C push eax
    CallAt(c, R32(0x922210u), 0x006872A3);  // 0068729D call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006872A3 add esp, 0x04
    if (c.eax == 0) goto loc_0068739F;  // 006872A8 jz 0x0068739F
    Push(c, 0x82DDA8u);  // 006872AE push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 006872B3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006872BC);  // 006872B7 call 0x0011EB50
    Push(c, 0x815588u);  // 006872BC push 0x815588
    c.ecx = c.esp + 0x14u;  // 006872C1 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0x8u);  // 006872C5 mov dword ptr [esp+0x50], 0x08
    CallAt(c, 0x0011EB50, 0x006872D2);  // 006872CD call 0x0011EB50
    Push(c, c.ebx);  // 006872D2 push ebx
    Push(c, c.ebx);  // 006872D3 push ebx
    c.ecx = c.esp + 0x14u;  // 006872D4 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006872D8 push ecx
    c.edx = c.esp + 0x1Cu;  // 006872D9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006872DD push edx
    W8(c.esp + 0x5Cu, uint8_t(0x9u));  // 006872DE mov byte ptr [esp+0x5C], 0x09
    CallAt(c, R32(0x9221CCu), 0x006872E9);  // 006872E3 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006872E9 add esp, 0x10
    zf = c.eax == c.esi;  // 006872EC cmp eax, esi
    if (zf) c.eax = c.ebx;  // 006872EE cmovz eax, ebx
    c.ecx = c.esp + 0x10u;  // 006872F1 lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 006872F5 mov [esp+0x08], eax
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 006872F9 mov byte ptr [esp+0x4C], 0x08
    CallAt(c, 0x0011D640, 0x00687303);  // 006872FE call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00687303 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 00687307 mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x00687310);  // 0068730B call 0x0011D640
    c.eax = R32(c.esp + 0x8u);  // 00687310 mov eax, [esp+0x08]
    Push(c, c.eax);  // 00687314 push eax
    c.ecx = c.esp + 0x30u;  // 00687315 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00687319 push ecx
    W32(c.esp + 0x18u, c.ebx);  // 0068731A mov [esp+0x18], ebx
    CallAt(c, R32(0x922AB8u), 0x00687324);  // 0068731E call [0x00922AB8]
    c.edx = R32(c.eax);  // 00687324 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00687326 mov ecx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 00687329 add esp, 0x08
    W32(c.esp + 0x38u, c.edx);  // 0068732C mov [esp+0x38], edx
    c.edx = R32(c.eax + 0x8u);  // 00687330 mov edx, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 00687333 mov [esp+0x3C], ecx
    c.eax = c.esp + 0x10u;  // 00687337 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0068733B push eax
    c.ecx = c.esp + 0x18u;  // 0068733C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00687340 push ecx
    W32(c.esp + 0x48u, c.edx);  // 00687341 mov [esp+0x48], edx
    c.edx = c.esp + 0x40u;  // 00687345 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00687349 push edx
    Push(c, c.ecx);  // 0068734A push ecx
    c.ecx = R32(0x921F4Cu);  // 0068734B mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8BCu);  // 00687351 mov edx, [ecx+0x8BC]
    c.eax = c.esp;  // 00687357 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00687359 mov [esp+0x1C], esp
    Push(c, 0x66E3D0u);  // 0068735D push 0x66E3D0
    Push(c, c.ebx);  // 00687362 push ebx
    Push(c, c.ebx);  // 00687363 push ebx
    Push(c, c.ebx);  // 00687364 push ebx
    Push(c, c.ebx);  // 00687365 push ebx
    W32(c.eax, c.edx);  // 00687366 mov [eax], edx
    CallAt(c, 0x00690B90, 0x0068736D);  // 00687368 call 0x00690B90
    c.ecx = R32(0x921F4Cu);  // 0068736D mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8BCu);  // 00687373 mov edx, [ecx+0x8BC]
    c.eax = c.esp + 0x2Cu;  // 00687379 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0068737D push eax
    Push(c, c.edx);  // 0068737E push edx
    CallAt(c, R32(0x922688u), 0x00687385);  // 0068737F call [0x00922688]
    c.eax = R32(0x921F4Cu);  // 00687385 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8BCu);  // 0068738A mov ecx, [eax+0x8BC]
    Push(c, 0x42800000u);  // 00687390 push 0x42800000
    Push(c, c.ecx);  // 00687395 push ecx
    CallAt(c, R32(0x922DF4u), 0x0068739C);  // 00687396 call [0x00922DF4]
    c.esp = c.esp + 0x34u;  // 0068739C add esp, 0x34
loc_0068739F:
    c.edx = R32(0x921F4Cu);  // 0068739F mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 006873A5 mov eax, [edx+0x8E8]
    Push(c, 0x42800000u);  // 006873AB push 0x42800000
    Push(c, c.eax);  // 006873B0 push eax
    CallAt(c, R32(0x922DF4u), 0x006873B7);  // 006873B1 call [0x00922DF4]
    c.ecx = R32(0x921F4Cu);  // 006873B7 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x840u);  // 006873BD mov edx, [ecx+0x840]
    Push(c, 0x42800000u);  // 006873C3 push 0x42800000
    Push(c, c.edx);  // 006873C8 push edx
    CallAt(c, R32(0x922DF4u), 0x006873CF);  // 006873C9 call [0x00922DF4]
    c.eax = R32(0x921F4Cu);  // 006873CF mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x854u);  // 006873D4 mov ecx, [eax+0x854]
    Push(c, 0x42800000u);  // 006873DA push 0x42800000
    Push(c, c.ecx);  // 006873DF push ecx
    CallAt(c, R32(0x922DF4u), 0x006873E6);  // 006873E0 call [0x00922DF4]
    c.edx = R32(0x921F4Cu);  // 006873E6 mov edx, [0x00921F4C]
    W8(c.edx + 0x860u, uint8_t(0x1u));  // 006873EC mov byte ptr [edx+0x860], 0x01
    c.eax = R32(0x921F4Cu);  // 006873F3 mov eax, [0x00921F4C]
    c.esi = R32(c.eax + 0x4u);  // 006873F8 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 006873FB push 0x0C
    CallAt(c, R32(0x922928u), 0x00687403);  // 006873FD call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00687403 add esp, 0x1C
    if (c.eax != c.ebx) {  // 00687408 jz 0x0068741C
        W32(c.eax, 0x7F5BA0u);  // 0068740A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x686C90u);  // 00687410 mov dword ptr [eax+0x04], 0x686C90
        W32(c.eax + 0x8u, c.esi);  // 00687417 mov [eax+0x08], esi
        goto loc_0068741E;  // 0068741A jmp 0x0068741E
    }
    c.eax = 0u;  // 0068741C xor eax, eax
loc_0068741E:
    Push(c, c.ebx);  // 0068741E push ebx
    Push(c, c.eax);  // 0068741F push eax
    Push(c, c.esi);  // 00687420 push esi
    Push(c, c.ebx);  // 00687421 push ebx
    Push(c, c.ebx);  // 00687422 push ebx
    Push(c, c.ebx);  // 00687423 push ebx
    CallAt(c, R32(0x92216Cu), 0x0068742A);  // 00687424 call [0x0092216C]
    Push(c, c.ebx);  // 0068742A push ebx
    CallAt(c, R32(0x922848u), 0x00687431);  // 0068742B call [0x00922848]
    c.ecx = R32(c.esp + 0x60u);  // 00687431 mov ecx, [esp+0x60]
    c.esp = c.esp + 0x1Cu;  // 00687435 add esp, 0x1C
    c.esi = Pop(c);  // 00687438 pop esi
    W32(c.fs_base, c.ecx);  // 00687439 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00687440 pop ebx
    c.esp = c.esp + 0x48u;  // 00687441 add esp, 0x48
    return Ret(c);  // 00687444 ret
}

// BroLvl_troina_Delete_Exploder_targetname (00688C10): calls the script interface's GScr_Delete, BroScr_Exploder, BroLvl_troina_WaitTill_66E3D0, the script interface's Player_Call24EBF0, the script interface's GScr_GetNode ("targetname", "day_707"), the script interface's ScrPathNode_GetOrigin, Scr_StartThread_ent_vec_vec_f_TROINA, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "jl105"), the script interface's ScrPathNode_GetOrigin, Scr_StartThread_ent_vec_vec_f_TROINA, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "jl108"), the script interface's ScrPathNode_GetOrigin, Scr_StartThread_ent_vec_vec_f_TROINA, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_IsAlive, the script interface's GScr_GetNode ("targetname", "jl109"), the script interface's ScrPathNode_GetOrigin, Scr_StartThread_ent_vec_vec_f_TROINA, the script interface's GScr_SetGoalPosFromNode, the script interface's ScrSentient_SetFloat_18 (4 times), the script interface's GScr_IsAlive, the script interface's ScrSentient_SetFloat_18, BroLvl_troina_WaitTill_688A90, the script interface's GameApi_SetFlag927314; sets to 1 the bytes +0x8F0, +0x68 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_troina_Delete_Exploder_targetname(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    Push(c, 0xFFFFFFFFu);  // 00688C10 push 0xFFFFFFFF
    Push(c, 0x35AF81u);  // 00688C12 push 0x35AF81
    c.eax = R32(c.fs_base);  // 00688C17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00688C1D push eax
    W32(c.fs_base, c.esp);  // 00688C1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 00688C25 sub esp, 0x48
    LoadSS(c, 0, R32(0x922EB8u));  // 00688C28 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(0x921F4Cu);  // 00688C30 mov eax, [0x00921F4C]
    Push(c, c.ebx);  // 00688C35 push ebx
    c.ebx = 0u;  // 00688C36 xor ebx, ebx
    W32(c.esp + 0x4u, c.ebx);  // 00688C38 mov [esp+0x04], ebx
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00688C3C movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00688C42 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00688C48 movss [esp+0x18], xmm0
    c.eax = R32(c.eax + 0x898u);  // 00688C4E mov eax, [eax+0x898]
    Push(c, c.esi);  // 00688C54 push esi
    Push(c, c.eax);  // 00688C55 push eax
    CallAt(c, R32(0x922540u), 0x00688C5C);  // 00688C56 call [0x00922540]
    c.eax = R32(0x921F4Cu);  // 00688C5C mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 00688C61 add esp, 0x04
    if (c.eax != c.ebx) {  // 00688C66 jz 0x00688C6D
        c.ecx = c.eax + 0x4u;  // 00688C68 lea ecx, [eax+0x04]
        goto loc_00688C6F;  // 00688C6B jmp 0x00688C6F
    }
    c.ecx = 0u;  // 00688C6D xor ecx, ecx
loc_00688C6F:
    Push(c, c.ecx);  // 00688C6F push ecx
    c.eax = c.esp;  // 00688C70 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00688C72 mov [esp+0x14], esp
    Push(c, c.ecx);  // 00688C76 push ecx
    W32(c.eax, 0xAu);  // 00688C77 mov dword ptr [eax], 0x0A
    c.ecx = R32(c.ecx);  // 00688C7D mov ecx, [ecx]
    c.eax = c.esp;  // 00688C7F mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00688C81 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00688C85 mov [eax], ecx
    CallAt(c, 0x001A9BF0, 0x00688C8C);  // 00688C87 call 0x001A9BF0
    c.edx = R32(0x921F4Cu);  // 00688C8C mov edx, [0x00921F4C]
    c.eax = R32(0x922E84u);  // 00688C92 mov eax, [0x00922E84]
    LoadSS(c, 0, R32(0x8156DCu));  // 00688C97 movss xmm0, dword ptr [0x008156DC]
    W32(c.edx + 0x1D0u, c.eax);  // 00688C9F mov [edx+0x1D0], eax
    c.ecx = R32(0x921F4Cu);  // 00688CA5 mov ecx, [0x00921F4C]
    W32(c.ecx + 0x158u, c.ebx);  // 00688CAB mov [ecx+0x158], ebx
    c.edx = R32(0x921F4Cu);  // 00688CB1 mov edx, [0x00921F4C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00688CB7 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x8156D8u));  // 00688CBD movss xmm0, dword ptr [0x008156D8]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00688CC5 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F7BF8u));  // 00688CCB movss xmm0, dword ptr [0x007F7BF8]
    c.esp = c.esp + 0x4u;  // 00688CD3 add esp, 0x04
    W8(c.edx + 0x8F0u, uint8_t(0x1u));  // 00688CD6 mov byte ptr [edx+0x8F0], 0x01
    c.esi = c.esp;  // 00688CDD mov esi, esp
    W32(c.esi, c.ebx);  // 00688CDF mov [esi], ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00688CE1 movss [esp+0x44], xmm0
    c.xmm[0] = X86Xmm{};  // 00688CE7 xorps xmm0, xmm0
    W32(c.esp + 0x14u, c.esp);  // 00688CEA mov [esp+0x14], esp
    c.esp = c.esp - 0xCu;  // 00688CEE sub esp, 0x0C
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00688CF1 movss [esp+0x3C], xmm0
    c.eax = R32(c.esp + 0x3Cu);  // 00688CF7 mov eax, [esp+0x3C]
    c.esi = c.esp;  // 00688CFB mov esi, esp
    W32(c.esi, c.eax);  // 00688CFD mov [esi], eax
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00688CFF movss [esp+0x40], xmm0
    c.ecx = R32(c.esp + 0x40u);  // 00688D05 mov ecx, [esp+0x40]
    LoadSS(c, 0, R32(0x83EEACu));  // 00688D09 movss xmm0, dword ptr [0x0083EEAC]
    W32(c.esi + 0x4u, c.ecx);  // 00688D11 mov [esi+0x04], ecx
    W32(c.esp + 0x30u, c.eax);  // 00688D14 mov [esp+0x30], eax
    W32(c.esp + 0x34u, c.ecx);  // 00688D18 mov [esp+0x34], ecx
    c.ecx = R32(c.esp + 0x48u);  // 00688D1C mov ecx, [esp+0x48]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00688D20 movss [esp+0x44], xmm0
    c.edx = R32(c.esp + 0x44u);  // 00688D26 mov edx, [esp+0x44]
    W32(c.esi + 0x8u, c.edx);  // 00688D2A mov [esi+0x08], edx
    c.esp = c.esp - 0xCu;  // 00688D2D sub esp, 0x0C
    W32(c.esp + 0x44u, c.edx);  // 00688D30 mov [esp+0x44], edx
    c.edx = R32(c.esp + 0x58u);  // 00688D34 mov edx, [esp+0x58]
    c.eax = c.esp;  // 00688D38 mov eax, esp
    W32(c.eax, c.ecx);  // 00688D3A mov [eax], ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 00688D3C mov ecx, [esp+0x5C]
    W32(c.eax + 0x4u, c.edx);  // 00688D40 mov [eax+0x04], edx
    c.edx = R32(0x921F4Cu);  // 00688D43 mov edx, [0x00921F4C]
    Push(c, c.ecx);  // 00688D49 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00688D4A mov [eax+0x08], ecx
    c.ecx = R32(c.edx + 0x7F8u);  // 00688D4D mov ecx, [edx+0x7F8]
    c.eax = c.esp;  // 00688D53 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00688D55 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 00688D59 mov [eax], ecx
    CallAt(c, 0x0066E3D0, 0x00688D60);  // 00688D5B call 0x0066E3D0
    c.xmm[0] = X86Xmm{};  // 00688D60 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x8053A4u));  // 00688D63 movss xmm1, dword ptr [0x008053A4]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00688D6B movss [esp+0x58], xmm0
    c.edx = R32(c.esp + 0x58u);  // 00688D71 mov edx, [esp+0x58]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00688D75 movss [esp+0x60], xmm0
    c.ecx = R32(c.esp + 0x60u);  // 00688D7B mov ecx, [esp+0x60]
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 00688D7F movss [esp+0x5C], xmm1
    c.eax = R32(c.esp + 0x5Cu);  // 00688D85 mov eax, [esp+0x5C]
    W32(c.esp + 0x34u, c.edx);  // 00688D89 mov [esp+0x34], edx
    c.edx = R32(0x921F4Cu);  // 00688D8D mov edx, [0x00921F4C]
    W32(c.esp + 0x3Cu, c.ecx);  // 00688D93 mov [esp+0x3C], ecx
    c.ecx = c.esp + 0x34u;  // 00688D97 lea ecx, [esp+0x34]
    W32(c.esp + 0x38u, c.eax);  // 00688D9B mov [esp+0x38], eax
    c.eax = R32(c.edx + 0x7F8u);  // 00688D9F mov eax, [edx+0x7F8]
    Push(c, c.ecx);  // 00688DA5 push ecx
    Push(c, c.eax);  // 00688DA6 push eax
    CallAt(c, R32(0x9227FCu), 0x00688DAD);  // 00688DA7 call [0x009227FC]
    c.esp = c.esp + 0x28u;  // 00688DAD add esp, 0x28
    Push(c, 0x82DDA8u);  // 00688DB0 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00688DB5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00688DBE);  // 00688DB9 call 0x0011EB50
    W32(c.esp + 0x58u, c.ebx);  // 00688DBE mov [esp+0x58], ebx
    Push(c, 0x815298u);  // 00688DC2 push 0x815298
    c.ecx = c.esp + 0x10u;  // 00688DC7 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00688DD0);  // 00688DCB call 0x0011EB50
    Push(c, c.ebx);  // 00688DD0 push ebx
    Push(c, c.ebx);  // 00688DD1 push ebx
    c.edx = c.esp + 0x18u;  // 00688DD2 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00688DD6 push edx
    c.eax = c.esp + 0x18u;  // 00688DD7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00688DDB push eax
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 00688DDC mov byte ptr [esp+0x68], 0x01
    CallAt(c, R32(0x9221CCu), 0x00688DE7);  // 00688DE1 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00688DE7 add esp, 0x10
    c.esi = c.esi | 0xFFFFFFFFu;  // 00688DEA or esi, 0xFFFFFFFF
    zf = c.eax == c.esi;  // 00688DED cmp eax, esi
    if (zf) c.eax = c.ebx;  // 00688DEF cmovz eax, ebx
    c.ecx = c.esp + 0xCu;  // 00688DF2 lea ecx, [esp+0x0C]
    W32(c.esp + 0x8u, c.eax);  // 00688DF6 mov [esp+0x08], eax
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 00688DFA mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x00688E03);  // 00688DFE call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00688E03 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 00688E07 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00688E10);  // 00688E0B call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00688E10 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00688E14 push ecx
    c.edx = c.esp + 0x30u;  // 00688E15 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00688E19 push edx
    W32(c.esp + 0x18u, c.ebx);  // 00688E1A mov [esp+0x18], ebx
    CallAt(c, R32(0x922AB8u), 0x00688E24);  // 00688E1E call [0x00922AB8]
    c.ecx = R32(c.eax);  // 00688E24 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00688E26 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00688E29 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00688E2C add esp, 0x08
    W32(c.esp + 0x38u, c.ecx);  // 00688E2F mov [esp+0x38], ecx
    c.ecx = c.esp + 0x10u;  // 00688E33 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00688E37 push ecx
    W32(c.esp + 0x40u, c.edx);  // 00688E38 mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 00688E3C mov [esp+0x44], eax
    c.edx = c.esp + 0x24u;  // 00688E40 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00688E44 push edx
    c.eax = c.esp + 0x40u;  // 00688E45 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00688E49 push eax
    Push(c, c.ecx);  // 00688E4A push ecx
    c.ecx = R32(0x921F4Cu);  // 00688E4B mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8E8u);  // 00688E51 mov edx, [ecx+0x8E8]
    c.eax = c.esp;  // 00688E57 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00688E59 mov [esp+0x1C], esp
    Push(c, 0x66E3D0u);  // 00688E5D push 0x66E3D0
    Push(c, c.ebx);  // 00688E62 push ebx
    Push(c, c.ebx);  // 00688E63 push ebx
    Push(c, c.ebx);  // 00688E64 push ebx
    Push(c, c.ebx);  // 00688E65 push ebx
    W32(c.eax, c.edx);  // 00688E66 mov [eax], edx
    CallAt(c, 0x00690B90, 0x00688E6D);  // 00688E68 call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 00688E6D mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8E8u);  // 00688E72 mov eax, [eax+0x8E8]
    c.ecx = c.esp + 0x2Cu;  // 00688E78 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00688E7C push ecx
    Push(c, c.eax);  // 00688E7D push eax
    CallAt(c, R32(0x922688u), 0x00688E84);  // 00688E7E call [0x00922688]
    c.esp = c.esp + 0x2Cu;  // 00688E84 add esp, 0x2C
    Push(c, 0x82DDA8u);  // 00688E87 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00688E8C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00688E95);  // 00688E90 call 0x0011EB50
    Push(c, 0x8152A0u);  // 00688E95 push 0x8152A0
    c.ecx = c.esp + 0x14u;  // 00688E9A lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, 0x2u);  // 00688E9E mov dword ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011EB50, 0x00688EAB);  // 00688EA6 call 0x0011EB50
    Push(c, c.ebx);  // 00688EAB push ebx
    Push(c, c.ebx);  // 00688EAC push ebx
    c.edx = c.esp + 0x14u;  // 00688EAD lea edx, [esp+0x14]
    Push(c, c.edx);  // 00688EB1 push edx
    c.eax = c.esp + 0x1Cu;  // 00688EB2 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00688EB6 push eax
    W8(c.esp + 0x68u, uint8_t(0x3u));  // 00688EB7 mov byte ptr [esp+0x68], 0x03
    CallAt(c, R32(0x9221CCu), 0x00688EC2);  // 00688EBC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00688EC2 add esp, 0x10
    zf = c.eax == c.esi;  // 00688EC5 cmp eax, esi
    if (zf) c.eax = c.ebx;  // 00688EC7 cmovz eax, ebx
    c.ecx = c.esp + 0x10u;  // 00688ECA lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 00688ECE mov [esp+0x08], eax
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 00688ED2 mov byte ptr [esp+0x58], 0x02
    CallAt(c, 0x0011D640, 0x00688EDC);  // 00688ED7 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00688EDC lea ecx, [esp+0x0C]
    W32(c.esp + 0x58u, c.esi);  // 00688EE0 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00688EE9);  // 00688EE4 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00688EE9 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00688EED push ecx
    c.edx = c.esp + 0x30u;  // 00688EEE lea edx, [esp+0x30]
    Push(c, c.edx);  // 00688EF2 push edx
    W32(c.esp + 0x18u, c.ebx);  // 00688EF3 mov [esp+0x18], ebx
    CallAt(c, R32(0x922AB8u), 0x00688EFD);  // 00688EF7 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 00688EFD mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00688EFF mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00688F02 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00688F05 add esp, 0x08
    W32(c.esp + 0x38u, c.ecx);  // 00688F08 mov [esp+0x38], ecx
    c.ecx = c.esp + 0x10u;  // 00688F0C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00688F10 push ecx
    W32(c.esp + 0x40u, c.edx);  // 00688F11 mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 00688F15 mov [esp+0x44], eax
    c.edx = c.esp + 0x24u;  // 00688F19 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00688F1D push edx
    c.eax = c.esp + 0x40u;  // 00688F1E lea eax, [esp+0x40]
    Push(c, c.eax);  // 00688F22 push eax
    Push(c, c.ecx);  // 00688F23 push ecx
    c.ecx = R32(0x921F4Cu);  // 00688F24 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x840u);  // 00688F2A mov edx, [ecx+0x840]
    c.eax = c.esp;  // 00688F30 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00688F32 mov [esp+0x1C], esp
    Push(c, 0x66E3D0u);  // 00688F36 push 0x66E3D0
    Push(c, c.ebx);  // 00688F3B push ebx
    Push(c, c.ebx);  // 00688F3C push ebx
    Push(c, c.ebx);  // 00688F3D push ebx
    Push(c, c.ebx);  // 00688F3E push ebx
    W32(c.eax, c.edx);  // 00688F3F mov [eax], edx
    CallAt(c, 0x00690B90, 0x00688F46);  // 00688F41 call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 00688F46 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x840u);  // 00688F4B mov eax, [eax+0x840]
    c.ecx = c.esp + 0x2Cu;  // 00688F51 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00688F55 push ecx
    Push(c, c.eax);  // 00688F56 push eax
    CallAt(c, R32(0x922688u), 0x00688F5D);  // 00688F57 call [0x00922688]
    c.esp = c.esp + 0x2Cu;  // 00688F5D add esp, 0x2C
    Push(c, 0x82DDA8u);  // 00688F60 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00688F65 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00688F6E);  // 00688F69 call 0x0011EB50
    Push(c, 0x8156D0u);  // 00688F6E push 0x8156D0
    c.ecx = c.esp + 0x14u;  // 00688F73 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, 0x4u);  // 00688F77 mov dword ptr [esp+0x5C], 0x04
    CallAt(c, 0x0011EB50, 0x00688F84);  // 00688F7F call 0x0011EB50
    Push(c, c.ebx);  // 00688F84 push ebx
    Push(c, c.ebx);  // 00688F85 push ebx
    c.edx = c.esp + 0x14u;  // 00688F86 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00688F8A push edx
    c.eax = c.esp + 0x1Cu;  // 00688F8B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00688F8F push eax
    W8(c.esp + 0x68u, uint8_t(0x5u));  // 00688F90 mov byte ptr [esp+0x68], 0x05
    CallAt(c, R32(0x9221CCu), 0x00688F9B);  // 00688F95 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00688F9B add esp, 0x10
    zf = c.eax == c.esi;  // 00688F9E cmp eax, esi
    if (zf) c.eax = c.ebx;  // 00688FA0 cmovz eax, ebx
    c.ecx = c.esp + 0x10u;  // 00688FA3 lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 00688FA7 mov [esp+0x08], eax
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 00688FAB mov byte ptr [esp+0x58], 0x04
    CallAt(c, 0x0011D640, 0x00688FB5);  // 00688FB0 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00688FB5 lea ecx, [esp+0x0C]
    W32(c.esp + 0x58u, c.esi);  // 00688FB9 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00688FC2);  // 00688FBD call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00688FC2 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00688FC6 push ecx
    c.edx = c.esp + 0x30u;  // 00688FC7 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00688FCB push edx
    W32(c.esp + 0x18u, c.ebx);  // 00688FCC mov [esp+0x18], ebx
    CallAt(c, R32(0x922AB8u), 0x00688FD6);  // 00688FD0 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 00688FD6 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 00688FD8 add esp, 0x08
    W32(c.esp + 0x38u, c.ecx);  // 00688FDB mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 00688FDF mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00688FE2 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x10u;  // 00688FE5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00688FE9 push ecx
    W32(c.esp + 0x40u, c.edx);  // 00688FEA mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 00688FEE mov [esp+0x44], eax
    c.edx = c.esp + 0x24u;  // 00688FF2 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00688FF6 push edx
    c.eax = c.esp + 0x40u;  // 00688FF7 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00688FFB push eax
    Push(c, c.ecx);  // 00688FFC push ecx
    c.ecx = R32(0x921F4Cu);  // 00688FFD mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x854u);  // 00689003 mov edx, [ecx+0x854]
    c.eax = c.esp;  // 00689009 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068900B mov [esp+0x1C], esp
    Push(c, 0x66E3D0u);  // 0068900F push 0x66E3D0
    Push(c, c.ebx);  // 00689014 push ebx
    Push(c, c.ebx);  // 00689015 push ebx
    Push(c, c.ebx);  // 00689016 push ebx
    Push(c, c.ebx);  // 00689017 push ebx
    W32(c.eax, c.edx);  // 00689018 mov [eax], edx
    CallAt(c, 0x00690B90, 0x0068901F);  // 0068901A call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 0068901F mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x854u);  // 00689024 mov eax, [eax+0x854]
    c.ecx = c.esp + 0x2Cu;  // 0068902A lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0068902E push ecx
    Push(c, c.eax);  // 0068902F push eax
    CallAt(c, R32(0x922688u), 0x00689036);  // 00689030 call [0x00922688]
    c.edx = R32(0x921F4Cu);  // 00689036 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 0068903C mov eax, [edx+0x900]
    Push(c, c.eax);  // 00689042 push eax
    CallAt(c, R32(0x922214u), 0x00689049);  // 00689043 call [0x00922214]
    c.esp = c.esp + 0x30u;  // 00689049 add esp, 0x30
    if (c.eax == 0) goto loc_00689163;  // 0068904E jz 0x00689163
    c.ecx = R32(0x921F4Cu);  // 00689054 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x900u);  // 0068905A mov eax, [ecx+0x900]
    Push(c, c.eax);  // 00689060 push eax
    CallAt(c, R32(0x922210u), 0x00689067);  // 00689061 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00689067 add esp, 0x04
    if (c.eax == 0) goto loc_00689163;  // 0068906C jz 0x00689163
    Push(c, 0x82DDA8u);  // 00689072 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00689077 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00689080);  // 0068907B call 0x0011EB50
    Push(c, 0x8156C8u);  // 00689080 push 0x8156C8
    c.ecx = c.esp + 0x14u;  // 00689085 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, 0x6u);  // 00689089 mov dword ptr [esp+0x5C], 0x06
    CallAt(c, 0x0011EB50, 0x00689096);  // 00689091 call 0x0011EB50
    Push(c, c.ebx);  // 00689096 push ebx
    Push(c, c.ebx);  // 00689097 push ebx
    c.edx = c.esp + 0x14u;  // 00689098 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0068909C push edx
    c.eax = c.esp + 0x1Cu;  // 0068909D lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006890A1 push eax
    W8(c.esp + 0x68u, uint8_t(0x7u));  // 006890A2 mov byte ptr [esp+0x68], 0x07
    CallAt(c, R32(0x9221CCu), 0x006890AD);  // 006890A7 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006890AD add esp, 0x10
    zf = c.eax == c.esi;  // 006890B0 cmp eax, esi
    if (zf) c.eax = c.ebx;  // 006890B2 cmovz eax, ebx
    c.ecx = c.esp + 0x10u;  // 006890B5 lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 006890B9 mov [esp+0x08], eax
    W8(c.esp + 0x58u, uint8_t(0x6u));  // 006890BD mov byte ptr [esp+0x58], 0x06
    CallAt(c, 0x0011D640, 0x006890C7);  // 006890C2 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 006890C7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x58u, c.esi);  // 006890CB mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x006890D4);  // 006890CF call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 006890D4 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 006890D8 push ecx
    c.edx = c.esp + 0x48u;  // 006890D9 lea edx, [esp+0x48]
    Push(c, c.edx);  // 006890DD push edx
    W32(c.esp + 0x18u, c.ebx);  // 006890DE mov [esp+0x18], ebx
    CallAt(c, R32(0x922AB8u), 0x006890E8);  // 006890E2 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006890E8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006890EA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006890ED mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 006890F0 add esp, 0x08
    W32(c.esp + 0x38u, c.ecx);  // 006890F3 mov [esp+0x38], ecx
    c.ecx = c.esp + 0x10u;  // 006890F7 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006890FB push ecx
    W32(c.esp + 0x40u, c.edx);  // 006890FC mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 00689100 mov [esp+0x44], eax
    c.edx = c.esp + 0x24u;  // 00689104 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00689108 push edx
    c.eax = c.esp + 0x40u;  // 00689109 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0068910D push eax
    Push(c, c.ecx);  // 0068910E push ecx
    c.ecx = R32(0x921F4Cu);  // 0068910F mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x900u);  // 00689115 mov edx, [ecx+0x900]
    c.eax = c.esp;  // 0068911B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068911D mov [esp+0x1C], esp
    Push(c, 0x66E3D0u);  // 00689121 push 0x66E3D0
    Push(c, c.ebx);  // 00689126 push ebx
    Push(c, c.ebx);  // 00689127 push ebx
    Push(c, c.ebx);  // 00689128 push ebx
    Push(c, c.ebx);  // 00689129 push ebx
    W32(c.eax, c.edx);  // 0068912A mov [eax], edx
    CallAt(c, 0x00690B90, 0x00689131);  // 0068912C call 0x00690B90
    c.ecx = R32(0x921F4Cu);  // 00689131 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x900u);  // 00689137 mov edx, [ecx+0x900]
    c.eax = c.esp + 0x2Cu;  // 0068913D lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00689141 push eax
    Push(c, c.edx);  // 00689142 push edx
    CallAt(c, R32(0x922688u), 0x00689149);  // 00689143 call [0x00922688]
    c.eax = R32(0x921F4Cu);  // 00689149 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x900u);  // 0068914E mov ecx, [eax+0x900]
    Push(c, 0x42800000u);  // 00689154 push 0x42800000
    Push(c, c.ecx);  // 00689159 push ecx
    CallAt(c, R32(0x922DF4u), 0x00689160);  // 0068915A call [0x00922DF4]
    c.esp = c.esp + 0x34u;  // 00689160 add esp, 0x34
loc_00689163:
    c.edx = R32(0x921F4Cu);  // 00689163 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 00689169 mov eax, [edx+0x8E8]
    Push(c, 0x42800000u);  // 0068916F push 0x42800000
    Push(c, c.eax);  // 00689174 push eax
    CallAt(c, R32(0x922DF4u), 0x0068917B);  // 00689175 call [0x00922DF4]
    c.ecx = R32(0x921F4Cu);  // 0068917B mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x840u);  // 00689181 mov edx, [ecx+0x840]
    Push(c, 0x42800000u);  // 00689187 push 0x42800000
    Push(c, c.edx);  // 0068918C push edx
    CallAt(c, R32(0x922DF4u), 0x00689193);  // 0068918D call [0x00922DF4]
    c.eax = R32(0x921F4Cu);  // 00689193 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x854u);  // 00689198 mov ecx, [eax+0x854]
    Push(c, 0x42800000u);  // 0068919E push 0x42800000
    Push(c, c.ecx);  // 006891A3 push ecx
    CallAt(c, R32(0x922DF4u), 0x006891AA);  // 006891A4 call [0x00922DF4]
    c.edx = R32(0x921F4Cu);  // 006891AA mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8BCu);  // 006891B0 mov eax, [edx+0x8BC]
    Push(c, c.eax);  // 006891B6 push eax
    CallAt(c, R32(0x922214u), 0x006891BD);  // 006891B7 call [0x00922214]
    c.esp = c.esp + 0x1Cu;  // 006891BD add esp, 0x1C
    if (c.eax == 0) goto loc_006891F9;  // 006891C2 jz 0x006891F9
    c.ecx = R32(0x921F4Cu);  // 006891C4 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x8BCu);  // 006891CA mov eax, [ecx+0x8BC]
    Push(c, c.eax);  // 006891D0 push eax
    CallAt(c, R32(0x922210u), 0x006891D7);  // 006891D1 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006891D7 add esp, 0x04
    if (c.eax == 0) goto loc_006891F9;  // 006891DC jz 0x006891F9
    c.edx = R32(0x921F4Cu);  // 006891DE mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8BCu);  // 006891E4 mov eax, [edx+0x8BC]
    Push(c, 0x42800000u);  // 006891EA push 0x42800000
    Push(c, c.eax);  // 006891EF push eax
    CallAt(c, R32(0x922DF4u), 0x006891F6);  // 006891F0 call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 006891F6 add esp, 0x08
loc_006891F9:
    c.ecx = R32(0x921F4Cu);  // 006891F9 mov ecx, [0x00921F4C]
    W8(c.ecx + 0x942u, uint8_t((c.ebx & 0xFF)));  // 006891FF mov byte ptr [ecx+0x942], bl
    c.edx = R32(0x921F4Cu);  // 00689205 mov edx, [0x00921F4C]
    Push(c, c.ecx);  // 0068920B push ecx
    c.ecx = R32(c.edx + 0x4u);  // 0068920C mov ecx, [edx+0x04]
    c.eax = c.esp;  // 0068920F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00689211 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00689215 mov [eax], ecx
    CallAt(c, 0x00688A90, 0x0068921C);  // 00689217 call 0x00688A90
    Push(c, c.ebx);  // 0068921C push ebx
    CallAt(c, R32(0x922848u), 0x00689223);  // 0068921D call [0x00922848]
    c.ecx = R32(c.esp + 0x58u);  // 00689223 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x8u;  // 00689227 add esp, 0x08
    c.esi = Pop(c);  // 0068922A pop esi
    W32(c.fs_base, c.ecx);  // 0068922B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00689232 pop ebx
    c.esp = c.esp + 0x54u;  // 00689233 add esp, 0x54
    return Ret(c);  // 00689236 ret
}

// BroLvl_troina_Delete_Exploder_targetname_6893D0 (006893D0): calls the script interface's GScr_Delete, BroScr_Exploder, BroLvl_troina_WaitTill_66E3D0, the script interface's Player_Call24EBF0, the script interface's GScr_GetNode ("targetname", "NickM35"), the script interface's ScrPathNode_GetOrigin, Scr_StartThread_ent_vec_vec_f_TROINA, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "NickM30"), the script interface's ScrPathNode_GetOrigin, Scr_StartThread_ent_vec_vec_f_TROINA, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "NickM29"), the script interface's ScrPathNode_GetOrigin, Scr_StartThread_ent_vec_vec_f_TROINA, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "ev5_hawkins_1"), the script interface's ScrPathNode_GetOrigin, Scr_StartThread_ent_vec_vec_f_TROINA, the script interface's GScr_SetGoalPosFromNode, the script interface's ScrSentient_SetFloat_18 (2 times), the script interface's GScr_IsAlive, the script interface's ScrSentient_SetFloat_18, the script interface's GScr_IsAlive, the script interface's ScrSentient_SetFloat_18 (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("TRO_ADDL13_HAW_Wehavealo"), the script interface's Scr_QueueNotify, the script interface's GameApi_SetFlag927314 (notify hashes 0xFFFFFFFF, 0x42800000, 0x40400000, 0x3A873F32, 0xCF2DF61C); sets to 1 the bytes +0x8F0, +0x64, +0x8B2 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_troina_Delete_Exploder_targetname_6893D0(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    Push(c, 0xFFFFFFFFu);  // 006893D0 push 0xFFFFFFFF
    Push(c, 0x35AFD3u);  // 006893D2 push 0x35AFD3
    c.eax = R32(c.fs_base);  // 006893D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006893DD push eax
    W32(c.fs_base, c.esp);  // 006893DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 006893E5 sub esp, 0x40
    LoadSS(c, 0, R32(0x922EB8u));  // 006893E8 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(0x921F4Cu);  // 006893F0 mov eax, [0x00921F4C]
    Push(c, c.ebx);  // 006893F5 push ebx
    Push(c, c.esi);  // 006893F6 push esi
    c.ebx = 0u;  // 006893F7 xor ebx, ebx
    W32(c.esp + 0x8u, c.ebx);  // 006893F9 mov [esp+0x08], ebx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006893FD movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00689403 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00689409 movss [esp+0x20], xmm0
    c.eax = R32(c.eax + 0x898u);  // 0068940F mov eax, [eax+0x898]
    Push(c, c.edi);  // 00689415 push edi
    Push(c, c.eax);  // 00689416 push eax
    CallAt(c, R32(0x922540u), 0x0068941D);  // 00689417 call [0x00922540]
    c.eax = R32(0x921F4Cu);  // 0068941D mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 00689422 add esp, 0x04
    if (c.eax != c.ebx) {  // 00689427 jz 0x0068942E
        c.ecx = c.eax + 0x4u;  // 00689429 lea ecx, [eax+0x04]
        goto loc_00689430;  // 0068942C jmp 0x00689430
    }
    c.ecx = 0u;  // 0068942E xor ecx, ecx
loc_00689430:
    Push(c, c.ecx);  // 00689430 push ecx
    c.eax = c.esp;  // 00689431 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00689433 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00689437 push ecx
    W32(c.eax, 0xAu);  // 00689438 mov dword ptr [eax], 0x0A
    c.ecx = R32(c.ecx);  // 0068943E mov ecx, [ecx]
    c.eax = c.esp;  // 00689440 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00689442 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00689446 mov [eax], ecx
    CallAt(c, 0x001A9BF0, 0x0068944D);  // 00689448 call 0x001A9BF0
    c.edx = R32(0x921F4Cu);  // 0068944D mov edx, [0x00921F4C]
    c.eax = R32(0x922E84u);  // 00689453 mov eax, [0x00922E84]
    LoadSS(c, 0, R32(0x813874u));  // 00689458 movss xmm0, dword ptr [0x00813874]
    W32(c.edx + 0x1D0u, c.eax);  // 00689460 mov [edx+0x1D0], eax
    c.ecx = R32(0x921F4Cu);  // 00689466 mov ecx, [0x00921F4C]
    W32(c.ecx + 0x158u, c.ebx);  // 0068946C mov [ecx+0x158], ebx
    c.edx = R32(0x921F4Cu);  // 00689472 mov edx, [0x00921F4C]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00689478 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x8156E8u));  // 0068947E movss xmm0, dword ptr [0x008156E8]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00689486 movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x803E4Cu));  // 0068948C movss xmm0, dword ptr [0x00803E4C]
    c.esp = c.esp + 0x4u;  // 00689494 add esp, 0x04
    W8(c.edx + 0x8F0u, uint8_t(0x1u));  // 00689497 mov byte ptr [edx+0x8F0], 0x01
    c.esi = c.esp;  // 0068949E mov esi, esp
    W32(c.esi, c.ebx);  // 006894A0 mov [esi], ebx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006894A2 movss [esp+0x4C], xmm0
    c.xmm[0] = X86Xmm{};  // 006894A8 xorps xmm0, xmm0
    W32(c.esp + 0x18u, c.esp);  // 006894AB mov [esp+0x18], esp
    c.esp = c.esp - 0xCu;  // 006894AF sub esp, 0x0C
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006894B2 movss [esp+0x44], xmm0
    c.eax = R32(c.esp + 0x44u);  // 006894B8 mov eax, [esp+0x44]
    c.esi = c.esp;  // 006894BC mov esi, esp
    W32(c.esi, c.eax);  // 006894BE mov [esi], eax
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006894C0 movss [esp+0x48], xmm0
    c.ecx = R32(c.esp + 0x48u);  // 006894C6 mov ecx, [esp+0x48]
    LoadSS(c, 0, R32(0x83EEACu));  // 006894CA movss xmm0, dword ptr [0x0083EEAC]
    W32(c.esi + 0x4u, c.ecx);  // 006894D2 mov [esi+0x04], ecx
    W32(c.esp + 0x38u, c.eax);  // 006894D5 mov [esp+0x38], eax
    W32(c.esp + 0x3Cu, c.ecx);  // 006894D9 mov [esp+0x3C], ecx
    c.ecx = R32(c.esp + 0x50u);  // 006894DD mov ecx, [esp+0x50]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006894E1 movss [esp+0x4C], xmm0
    c.edx = R32(c.esp + 0x4Cu);  // 006894E7 mov edx, [esp+0x4C]
    W32(c.esi + 0x8u, c.edx);  // 006894EB mov [esi+0x08], edx
    c.esp = c.esp - 0xCu;  // 006894EE sub esp, 0x0C
    W32(c.esp + 0x4Cu, c.edx);  // 006894F1 mov [esp+0x4C], edx
    c.edx = R32(c.esp + 0x60u);  // 006894F5 mov edx, [esp+0x60]
    c.eax = c.esp;  // 006894F9 mov eax, esp
    W32(c.eax, c.ecx);  // 006894FB mov [eax], ecx
    c.ecx = R32(c.esp + 0x64u);  // 006894FD mov ecx, [esp+0x64]
    W32(c.eax + 0x4u, c.edx);  // 00689501 mov [eax+0x04], edx
    c.edx = R32(0x921F4Cu);  // 00689504 mov edx, [0x00921F4C]
    Push(c, c.ecx);  // 0068950A push ecx
    W32(c.eax + 0x8u, c.ecx);  // 0068950B mov [eax+0x08], ecx
    c.ecx = R32(c.edx + 0x7F8u);  // 0068950E mov ecx, [edx+0x7F8]
    c.eax = c.esp;  // 00689514 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00689516 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0068951A mov [eax], ecx
    CallAt(c, 0x0066E3D0, 0x00689521);  // 0068951C call 0x0066E3D0
    c.xmm[0] = X86Xmm{};  // 00689521 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EF00u));  // 00689524 movss xmm1, dword ptr [0x0083EF00]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0068952C movss [esp+0x60], xmm0
    c.edx = R32(c.esp + 0x60u);  // 00689532 mov edx, [esp+0x60]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00689536 movss [esp+0x68], xmm0
    c.ecx = R32(c.esp + 0x68u);  // 0068953C mov ecx, [esp+0x68]
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 00689540 movss [esp+0x64], xmm1
    c.eax = R32(c.esp + 0x64u);  // 00689546 mov eax, [esp+0x64]
    W32(c.esp + 0x3Cu, c.edx);  // 0068954A mov [esp+0x3C], edx
    c.edx = R32(0x921F4Cu);  // 0068954E mov edx, [0x00921F4C]
    W32(c.esp + 0x44u, c.ecx);  // 00689554 mov [esp+0x44], ecx
    c.ecx = c.esp + 0x3Cu;  // 00689558 lea ecx, [esp+0x3C]
    W32(c.esp + 0x40u, c.eax);  // 0068955C mov [esp+0x40], eax
    c.eax = R32(c.edx + 0x7F8u);  // 00689560 mov eax, [edx+0x7F8]
    Push(c, c.ecx);  // 00689566 push ecx
    Push(c, c.eax);  // 00689567 push eax
    CallAt(c, R32(0x9227FCu), 0x0068956E);  // 00689568 call [0x009227FC]
    c.esp = c.esp + 0x28u;  // 0068956E add esp, 0x28
    Push(c, 0x82DDA8u);  // 00689571 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00689576 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0068957F);  // 0068957A call 0x0011EB50
    W32(c.esp + 0x54u, c.ebx);  // 0068957F mov [esp+0x54], ebx
    Push(c, 0x813B50u);  // 00689583 push 0x813B50
    c.ecx = c.esp + 0x14u;  // 00689588 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00689591);  // 0068958C call 0x0011EB50
    Push(c, c.ebx);  // 00689591 push ebx
    Push(c, c.ebx);  // 00689592 push ebx
    c.edx = c.esp + 0x1Cu;  // 00689593 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00689597 push edx
    c.eax = c.esp + 0x1Cu;  // 00689598 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0068959C push eax
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 0068959D mov byte ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9221CCu), 0x006895A8);  // 006895A2 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006895A8 add esp, 0x10
    c.edi = c.edi | 0xFFFFFFFFu;  // 006895AB or edi, 0xFFFFFFFF
    zf = c.eax == c.edi;  // 006895AE cmp eax, edi
    if (zf) c.eax = c.ebx;  // 006895B0 cmovz eax, ebx
    c.ecx = c.esp + 0x10u;  // 006895B3 lea ecx, [esp+0x10]
    W32(c.esp + 0xCu, c.eax);  // 006895B7 mov [esp+0x0C], eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 006895BB mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x006895C4);  // 006895BF call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006895C4 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.edi);  // 006895C8 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x006895D1);  // 006895CC call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 006895D1 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006895D5 push ecx
    c.edx = c.esp + 0x38u;  // 006895D6 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006895DA push edx
    W32(c.esp + 0x1Cu, c.ebx);  // 006895DB mov [esp+0x1C], ebx
    CallAt(c, R32(0x922AB8u), 0x006895E5);  // 006895DF call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006895E5 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006895E7 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006895EA mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 006895ED add esp, 0x08
    W32(c.esp + 0x40u, c.ecx);  // 006895F0 mov [esp+0x40], ecx
    c.ecx = c.esp + 0x14u;  // 006895F4 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006895F8 push ecx
    W32(c.esp + 0x48u, c.edx);  // 006895F9 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 006895FD mov [esp+0x4C], eax
    c.edx = c.esp + 0x2Cu;  // 00689601 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00689605 push edx
    c.eax = c.esp + 0x48u;  // 00689606 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0068960A push eax
    Push(c, c.ecx);  // 0068960B push ecx
    c.ecx = R32(0x921F4Cu);  // 0068960C mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x840u);  // 00689612 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 00689618 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0068961A mov [esp+0x20], esp
    Push(c, 0x66E3D0u);  // 0068961E push 0x66E3D0
    Push(c, c.ebx);  // 00689623 push ebx
    Push(c, c.ebx);  // 00689624 push ebx
    Push(c, c.ebx);  // 00689625 push ebx
    Push(c, c.ebx);  // 00689626 push ebx
    W32(c.eax, c.edx);  // 00689627 mov [eax], edx
    CallAt(c, 0x00690B90, 0x0068962E);  // 00689629 call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 0068962E mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x840u);  // 00689633 mov eax, [eax+0x840]
    c.ecx = c.esp + 0x30u;  // 00689639 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0068963D push ecx
    Push(c, c.eax);  // 0068963E push eax
    CallAt(c, R32(0x922688u), 0x00689645);  // 0068963F call [0x00922688]
    c.esp = c.esp + 0x2Cu;  // 00689645 add esp, 0x2C
    Push(c, 0x82DDA8u);  // 00689648 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0068964D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00689656);  // 00689651 call 0x0011EB50
    Push(c, 0x813B58u);  // 00689656 push 0x813B58
    c.ecx = c.esp + 0x18u;  // 0068965B lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, 0x2u);  // 0068965F mov dword ptr [esp+0x58], 0x02
    CallAt(c, 0x0011EB50, 0x0068966C);  // 00689667 call 0x0011EB50
    Push(c, c.ebx);  // 0068966C push ebx
    Push(c, c.ebx);  // 0068966D push ebx
    c.edx = c.esp + 0x18u;  // 0068966E lea edx, [esp+0x18]
    Push(c, c.edx);  // 00689672 push edx
    c.eax = c.esp + 0x20u;  // 00689673 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00689677 push eax
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 00689678 mov byte ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221CCu), 0x00689683);  // 0068967D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00689683 add esp, 0x10
    zf = c.eax == c.edi;  // 00689686 cmp eax, edi
    if (zf) c.eax = c.ebx;  // 00689688 cmovz eax, ebx
    c.ecx = c.esp + 0x14u;  // 0068968B lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, c.eax);  // 0068968F mov [esp+0x0C], eax
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00689693 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x0068969D);  // 00689698 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0068969D lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 006896A1 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x006896AA);  // 006896A5 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 006896AA mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006896AE push ecx
    c.edx = c.esp + 0x38u;  // 006896AF lea edx, [esp+0x38]
    Push(c, c.edx);  // 006896B3 push edx
    W32(c.esp + 0x1Cu, c.ebx);  // 006896B4 mov [esp+0x1C], ebx
    CallAt(c, R32(0x922AB8u), 0x006896BE);  // 006896B8 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006896BE mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006896C0 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006896C3 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 006896C6 add esp, 0x08
    W32(c.esp + 0x40u, c.ecx);  // 006896C9 mov [esp+0x40], ecx
    c.ecx = c.esp + 0x14u;  // 006896CD lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006896D1 push ecx
    W32(c.esp + 0x48u, c.edx);  // 006896D2 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 006896D6 mov [esp+0x4C], eax
    c.edx = c.esp + 0x2Cu;  // 006896DA lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006896DE push edx
    c.eax = c.esp + 0x48u;  // 006896DF lea eax, [esp+0x48]
    Push(c, c.eax);  // 006896E3 push eax
    Push(c, c.ecx);  // 006896E4 push ecx
    c.ecx = R32(0x921F4Cu);  // 006896E5 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x854u);  // 006896EB mov edx, [ecx+0x854]
    c.eax = c.esp;  // 006896F1 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006896F3 mov [esp+0x20], esp
    Push(c, 0x66E3D0u);  // 006896F7 push 0x66E3D0
    Push(c, c.ebx);  // 006896FC push ebx
    Push(c, c.ebx);  // 006896FD push ebx
    Push(c, c.ebx);  // 006896FE push ebx
    Push(c, c.ebx);  // 006896FF push ebx
    W32(c.eax, c.edx);  // 00689700 mov [eax], edx
    CallAt(c, 0x00690B90, 0x00689707);  // 00689702 call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 00689707 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x854u);  // 0068970C mov eax, [eax+0x854]
    c.ecx = c.esp + 0x30u;  // 00689712 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00689716 push ecx
    Push(c, c.eax);  // 00689717 push eax
    CallAt(c, R32(0x922688u), 0x0068971E);  // 00689718 call [0x00922688]
    c.esp = c.esp + 0x2Cu;  // 0068971E add esp, 0x2C
    Push(c, 0x82DDA8u);  // 00689721 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00689726 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068972F);  // 0068972A call 0x0011EB50
    Push(c, 0x8156E0u);  // 0068972F push 0x8156E0
    c.ecx = c.esp + 0x18u;  // 00689734 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, 0x4u);  // 00689738 mov dword ptr [esp+0x58], 0x04
    CallAt(c, 0x0011EB50, 0x00689745);  // 00689740 call 0x0011EB50
    Push(c, c.ebx);  // 00689745 push ebx
    Push(c, c.ebx);  // 00689746 push ebx
    c.edx = c.esp + 0x18u;  // 00689747 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068974B push edx
    c.eax = c.esp + 0x20u;  // 0068974C lea eax, [esp+0x20]
    Push(c, c.eax);  // 00689750 push eax
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 00689751 mov byte ptr [esp+0x64], 0x05
    CallAt(c, R32(0x9221CCu), 0x0068975C);  // 00689756 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068975C add esp, 0x10
    zf = c.eax == c.edi;  // 0068975F cmp eax, edi
    if (zf) c.eax = c.ebx;  // 00689761 cmovz eax, ebx
    c.ecx = c.esp + 0x14u;  // 00689764 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, c.eax);  // 00689768 mov [esp+0x0C], eax
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 0068976C mov byte ptr [esp+0x54], 0x04
    CallAt(c, 0x0011D640, 0x00689776);  // 00689771 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00689776 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 0068977A mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00689783);  // 0068977E call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00689783 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00689787 push ecx
    c.edx = c.esp + 0x38u;  // 00689788 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0068978C push edx
    W32(c.esp + 0x1Cu, c.ebx);  // 0068978D mov [esp+0x1C], ebx
    CallAt(c, R32(0x922AB8u), 0x00689797);  // 00689791 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 00689797 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 00689799 add esp, 0x08
    W32(c.esp + 0x40u, c.ecx);  // 0068979C mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 006897A0 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006897A3 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x14u;  // 006897A6 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006897AA push ecx
    W32(c.esp + 0x48u, c.edx);  // 006897AB mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 006897AF mov [esp+0x4C], eax
    c.edx = c.esp + 0x2Cu;  // 006897B3 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006897B7 push edx
    c.eax = c.esp + 0x48u;  // 006897B8 lea eax, [esp+0x48]
    Push(c, c.eax);  // 006897BC push eax
    Push(c, c.ecx);  // 006897BD push ecx
    c.ecx = R32(0x921F4Cu);  // 006897BE mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x900u);  // 006897C4 mov edx, [ecx+0x900]
    c.eax = c.esp;  // 006897CA mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006897CC mov [esp+0x20], esp
    Push(c, 0x66E3D0u);  // 006897D0 push 0x66E3D0
    Push(c, c.ebx);  // 006897D5 push ebx
    Push(c, c.ebx);  // 006897D6 push ebx
    Push(c, c.ebx);  // 006897D7 push ebx
    Push(c, c.ebx);  // 006897D8 push ebx
    W32(c.eax, c.edx);  // 006897D9 mov [eax], edx
    CallAt(c, 0x00690B90, 0x006897E0);  // 006897DB call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 006897E0 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x900u);  // 006897E5 mov eax, [eax+0x900]
    c.ecx = c.esp + 0x30u;  // 006897EB lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006897EF push ecx
    Push(c, c.eax);  // 006897F0 push eax
    CallAt(c, R32(0x922688u), 0x006897F7);  // 006897F1 call [0x00922688]
    c.esp = c.esp + 0x2Cu;  // 006897F7 add esp, 0x2C
    Push(c, 0x82DDA8u);  // 006897FA push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006897FF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00689808);  // 00689803 call 0x0011EB50
    Push(c, 0x813B6Cu);  // 00689808 push 0x813B6C
    c.ecx = c.esp + 0x18u;  // 0068980D lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, 0x6u);  // 00689811 mov dword ptr [esp+0x58], 0x06
    CallAt(c, 0x0011EB50, 0x0068981E);  // 00689819 call 0x0011EB50
    Push(c, c.ebx);  // 0068981E push ebx
    Push(c, c.ebx);  // 0068981F push ebx
    c.edx = c.esp + 0x18u;  // 00689820 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00689824 push edx
    c.eax = c.esp + 0x20u;  // 00689825 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00689829 push eax
    W8(c.esp + 0x64u, uint8_t(0x7u));  // 0068982A mov byte ptr [esp+0x64], 0x07
    CallAt(c, R32(0x9221CCu), 0x00689835);  // 0068982F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00689835 add esp, 0x10
    zf = c.eax == c.edi;  // 00689838 cmp eax, edi
    if (zf) c.eax = c.ebx;  // 0068983A cmovz eax, ebx
    c.ecx = c.esp + 0x14u;  // 0068983D lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, c.eax);  // 00689841 mov [esp+0x0C], eax
    W8(c.esp + 0x54u, uint8_t(0x6u));  // 00689845 mov byte ptr [esp+0x54], 0x06
    CallAt(c, 0x0011D640, 0x0068984F);  // 0068984A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0068984F lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 00689853 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x0068985C);  // 00689857 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0068985C mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00689860 push ecx
    c.edx = c.esp + 0x38u;  // 00689861 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00689865 push edx
    W32(c.esp + 0x1Cu, c.ebx);  // 00689866 mov [esp+0x1C], ebx
    CallAt(c, R32(0x922AB8u), 0x00689870);  // 0068986A call [0x00922AB8]
    c.ecx = R32(c.eax);  // 00689870 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00689872 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00689875 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00689878 add esp, 0x08
    W32(c.esp + 0x40u, c.ecx);  // 0068987B mov [esp+0x40], ecx
    c.ecx = c.esp + 0x14u;  // 0068987F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00689883 push ecx
    W32(c.esp + 0x48u, c.edx);  // 00689884 mov [esp+0x48], edx
    c.edx = c.esp + 0x2Cu;  // 00689888 lea edx, [esp+0x2C]
    W32(c.esp + 0x4Cu, c.eax);  // 0068988C mov [esp+0x4C], eax
    Push(c, c.edx);  // 00689890 push edx
    c.eax = c.esp + 0x48u;  // 00689891 lea eax, [esp+0x48]
    Push(c, c.eax);  // 00689895 push eax
    Push(c, c.ecx);  // 00689896 push ecx
    c.ecx = R32(0x921F4Cu);  // 00689897 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8E8u);  // 0068989D mov edx, [ecx+0x8E8]
    c.eax = c.esp;  // 006898A3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006898A5 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 006898A9 mov [eax], edx
    Push(c, 0x66E3D0u);  // 006898AB push 0x66E3D0
    Push(c, c.ebx);  // 006898B0 push ebx
    Push(c, c.ebx);  // 006898B1 push ebx
    Push(c, c.ebx);  // 006898B2 push ebx
    Push(c, c.ebx);  // 006898B3 push ebx
    CallAt(c, 0x00690B90, 0x006898B9);  // 006898B4 call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 006898B9 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8E8u);  // 006898BE mov eax, [eax+0x8E8]
    c.ecx = c.esp + 0x30u;  // 006898C4 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006898C8 push ecx
    Push(c, c.eax);  // 006898C9 push eax
    CallAt(c, R32(0x922688u), 0x006898D0);  // 006898CA call [0x00922688]
    c.edx = R32(0x921F4Cu);  // 006898D0 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 006898D6 mov eax, [edx+0x8E8]
    Push(c, 0x42800000u);  // 006898DC push 0x42800000
    Push(c, c.eax);  // 006898E1 push eax
    CallAt(c, R32(0x922DF4u), 0x006898E8);  // 006898E2 call [0x00922DF4]
    c.ecx = R32(0x921F4Cu);  // 006898E8 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x840u);  // 006898EE mov edx, [ecx+0x840]
    Push(c, 0x42800000u);  // 006898F4 push 0x42800000
    Push(c, c.edx);  // 006898F9 push edx
    CallAt(c, R32(0x922DF4u), 0x00689900);  // 006898FA call [0x00922DF4]
    c.eax = R32(0x921F4Cu);  // 00689900 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x900u);  // 00689905 mov ecx, [eax+0x900]
    Push(c, c.ecx);  // 0068990B push ecx
    CallAt(c, R32(0x922214u), 0x00689912);  // 0068990C call [0x00922214]
    c.esp = c.esp + 0x40u;  // 00689912 add esp, 0x40
    if (c.eax == 0) goto loc_0068994D;  // 00689917 jz 0x0068994D
    c.edx = R32(0x921F4Cu);  // 00689919 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 0068991F mov eax, [edx+0x900]
    Push(c, c.eax);  // 00689925 push eax
    CallAt(c, R32(0x922210u), 0x0068992C);  // 00689926 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0068992C add esp, 0x04
    if (c.eax == 0) goto loc_0068994D;  // 00689931 jz 0x0068994D
    c.eax = R32(0x921F4Cu);  // 00689933 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x900u);  // 00689938 mov ecx, [eax+0x900]
    Push(c, 0x42800000u);  // 0068993E push 0x42800000
    Push(c, c.ecx);  // 00689943 push ecx
    CallAt(c, R32(0x922DF4u), 0x0068994A);  // 00689944 call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 0068994A add esp, 0x08
loc_0068994D:
    c.edx = R32(0x921F4Cu);  // 0068994D mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8BCu);  // 00689953 mov eax, [edx+0x8BC]
    Push(c, c.eax);  // 00689959 push eax
    CallAt(c, R32(0x922214u), 0x00689960);  // 0068995A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00689960 add esp, 0x04
    if (c.eax == 0) goto loc_0068999C;  // 00689965 jz 0x0068999C
    c.ecx = R32(0x921F4Cu);  // 00689967 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x8BCu);  // 0068996D mov eax, [ecx+0x8BC]
    Push(c, c.eax);  // 00689973 push eax
    CallAt(c, R32(0x922210u), 0x0068997A);  // 00689974 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0068997A add esp, 0x04
    if (c.eax == 0) goto loc_0068999C;  // 0068997F jz 0x0068999C
    c.edx = R32(0x921F4Cu);  // 00689981 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8BCu);  // 00689987 mov eax, [edx+0x8BC]
    Push(c, 0x42800000u);  // 0068998D push 0x42800000
    Push(c, c.eax);  // 00689992 push eax
    CallAt(c, R32(0x922DF4u), 0x00689999);  // 00689993 call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 00689999 add esp, 0x08
loc_0068999C:
    c.ecx = R32(0x921F4Cu);  // 0068999C mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x854u);  // 006899A2 mov edx, [ecx+0x854]
    Push(c, 0x42800000u);  // 006899A8 push 0x42800000
    Push(c, c.edx);  // 006899AD push edx
    CallAt(c, R32(0x922DF4u), 0x006899B4);  // 006899AE call [0x00922DF4]
    c.eax = R32(0x921F4Cu);  // 006899B4 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006899B9 add esp, 0x08
    if (c.eax != c.ebx) {  // 006899BE jz 0x006899C5
        c.eax = c.eax + 0x4u;  // 006899C0 add eax, 0x04
        goto loc_006899C7;  // 006899C3 jmp 0x006899C7
    }
    c.eax = 0u;  // 006899C5 xor eax, eax
loc_006899C7:
    c.esi = R32(c.eax);  // 006899C7 mov esi, [eax]
    Push(c, 0xCu);  // 006899C9 push 0x0C
    CallAt(c, R32(0x922928u), 0x006899D1);  // 006899CB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006899D1 add esp, 0x04
    if (c.eax != c.ebx) {  // 006899D6 jz 0x006899EA
        W32(c.eax, 0x7F5BA0u);  // 006899D8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x689370u);  // 006899DE mov dword ptr [eax+0x04], 0x689370
        W32(c.eax + 0x8u, c.esi);  // 006899E5 mov [eax+0x08], esi
        goto loc_006899EC;  // 006899E8 jmp 0x006899EC
    }
    c.eax = 0u;  // 006899EA xor eax, eax
loc_006899EC:
    Push(c, c.ebx);  // 006899EC push ebx
    Push(c, c.eax);  // 006899ED push eax
    Push(c, c.esi);  // 006899EE push esi
    Push(c, c.ebx);  // 006899EF push ebx
    Push(c, c.ebx);  // 006899F0 push ebx
    Push(c, c.ebx);  // 006899F1 push ebx
    CallAt(c, R32(0x92216Cu), 0x006899F8);  // 006899F2 call [0x0092216C]
    Push(c, 0x40400000u);  // 006899F8 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00689A02);  // 006899FD call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00689A02 add esp, 0x1C
    Push(c, 0x814360u);  // 00689A05 push 0x814360
    c.ecx = c.esp + 0x1Cu;  // 00689A0A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00689A13);  // 00689A0E call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 00689A13 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8E8u);  // 00689A18 mov eax, [eax+0x8E8]
    Push(c, c.ebx);  // 00689A1E push ebx
    Push(c, 0x3A873F32u);  // 00689A1F push 0x3A873F32
    c.ecx = c.esp + 0x20u;  // 00689A24 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00689A28 push ecx
    Push(c, c.eax);  // 00689A29 push eax
    W32(c.esp + 0x64u, 0x8u);  // 00689A2A mov dword ptr [esp+0x64], 0x08
    CallAt(c, R32(0x92220Cu), 0x00689A38);  // 00689A32 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00689A38 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00689A3B lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.edi);  // 00689A3F mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00689A48);  // 00689A43 call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 00689A48 mov edx, [0x00921F4C]
    W8(c.edx + 0x8B2u, uint8_t(0x1u));  // 00689A4E mov byte ptr [edx+0x8B2], 0x01
    c.eax = R32(0x921F4Cu);  // 00689A55 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x4u);  // 00689A5A mov ecx, [eax+0x04]
    Push(c, 0xCF2DF61Cu);  // 00689A5D push 0xCF2DF61C
    Push(c, c.ecx);  // 00689A62 push ecx
    CallAt(c, R32(0x9221A4u), 0x00689A69);  // 00689A63 call [0x009221A4]
    Push(c, c.ebx);  // 00689A69 push ebx
    CallAt(c, R32(0x922848u), 0x00689A70);  // 00689A6A call [0x00922848]
    c.ecx = R32(c.esp + 0x58u);  // 00689A70 mov ecx, [esp+0x58]
    c.esp = c.esp + 0xCu;  // 00689A74 add esp, 0x0C
    c.edi = Pop(c);  // 00689A77 pop edi
    c.esi = Pop(c);  // 00689A78 pop esi
    W32(c.fs_base, c.ecx);  // 00689A79 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00689A80 pop ebx
    c.esp = c.esp + 0x4Cu;  // 00689A81 add esp, 0x4C
    return Ret(c);  // 00689A84 ret
}

// BroLvl_troina_Event1Shermans_2 (0068F180): calls the script interface's GScr_GetEntArray ("event1_playerblock"), BroScr_TriggerOff, the script interface's GScr_SpawnVehicle ("ShermanTank", "event1_sherman1", "v_sherman"), Scr_StartThread_ent_str_PROLOGUE ("no_turret"), the script interface's GScr_SpawnVehicle ("ShermanTank", "event1_sherman2", "v_sherman"), Scr_StartThread_ent_str_PROLOGUE ("no_turret"), the script interface's GScr_SpawnVehicle ("Troina_ShermanTank", "event1_sherman3", "v_sherman"), Scr_StartThread_ent_str_PROLOGUE ("no_turret"), the script interface's GScr_SpawnVehicle ("ShermanTank", "event1_sherman4", "v_sherman"), Scr_StartThread_ent_str_PROLOGUE ("no_turret"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x3F800000, 0x8BC1F9E3, 0x994ACF8A); sets to 1 the byte +0x3C of an object it holds (the level object for a notify); threads of BroScr_TankInit_2, BroLvl_troina_Event1Shermans, BroLvl_troina_Event1Intro; in an SEH frame, its script strings released
void BroLvl_troina_Event1Shermans_2(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0068F180 push 0xFFFFFFFF
    Push(c, 0x35B433u);  // 0068F182 push 0x35B433
    c.eax = R32(c.fs_base);  // 0068F187 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0068F18D push eax
    W32(c.fs_base, c.esp);  // 0068F18E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0068F195 sub esp, 0x28
    Push(c, c.ebx);  // 0068F198 push ebx
    Push(c, c.esi);  // 0068F199 push esi
    Push(c, c.edi);  // 0068F19A push edi
    Push(c, 0x815930u);  // 0068F19B push 0x815930
    c.ecx = c.esp + 0x10u;  // 0068F1A0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0068F1A9);  // 0068F1A4 call 0x0011EB50
    Push(c, 0x0u);  // 0068F1A9 push 0x00
    Push(c, 0x0u);  // 0068F1AB push 0x00
    Push(c, 0x0u);  // 0068F1AD push 0x00
    c.eax = c.esp + 0x18u;  // 0068F1AF lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0068F1B3 push 0xD786B4C
    Push(c, c.eax);  // 0068F1B8 push eax
    W32(c.esp + 0x50u, 0x0u);  // 0068F1B9 mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x9221C4u), 0x0068F1C7);  // 0068F1C1 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0068F1C7 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0068F1CA add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0068F1CD lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 0068F1D1 mov edi, eax
    W32(c.esp + 0x3Cu, c.esi);  // 0068F1D3 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0068F1DC);  // 0068F1D7 call 0x0011D640
    Push(c, c.ecx);  // 0068F1DC push ecx
    c.eax = c.esp;  // 0068F1DD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0068F1DF mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0068F1E3 mov [eax], edi
    CallAt(c, 0x0019B830, 0x0068F1EA);  // 0068F1E5 call 0x0019B830
    c.esp = c.esp + 0x4u;  // 0068F1EA add esp, 0x04
    Push(c, 0x7F7930u);  // 0068F1ED push 0x7F7930
    c.ecx = c.esp + 0x18u;  // 0068F1F2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0068F1FB);  // 0068F1F6 call 0x0011EB50
    Push(c, 0x7F7584u);  // 0068F1FB push 0x7F7584
    c.ecx = c.esp + 0x14u;  // 0068F200 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, 0x1u);  // 0068F204 mov dword ptr [esp+0x40], 0x01
    CallAt(c, 0x0011EB50, 0x0068F211);  // 0068F20C call 0x0011EB50
    SetLow8(c.ebx, 0x2u);  // 0068F211 mov bl, 0x02
    Push(c, 0x7F790Cu);  // 0068F213 push 0x7F790C
    c.ecx = c.esp + 0x10u;  // 0068F218 lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0068F21C mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011EB50, 0x0068F225);  // 0068F220 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0068F225 xorps xmm0, xmm0
    Push(c, 0x0u);  // 0068F228 push 0x00
    c.ecx = c.esp + 0x20u;  // 0068F22A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0068F22E push ecx
    c.edx = c.esp + 0x30u;  // 0068F22F lea edx, [esp+0x30]
    Push(c, c.edx);  // 0068F233 push edx
    c.eax = c.esp + 0x20u;  // 0068F234 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0068F238 push eax
    c.ecx = c.esp + 0x20u;  // 0068F239 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0068F23D push ecx
    c.edx = c.esp + 0x20u;  // 0068F23E lea edx, [esp+0x20]
    Push(c, c.edx);  // 0068F242 push edx
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 0068F243 mov byte ptr [esp+0x54], 0x03
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0068F248 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0068F24E movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0068F254 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0068F25A movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0068F260 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0068F266 movss [esp+0x48], xmm0
    CallAt(c, R32(0x9222FCu), 0x0068F272);  // 0068F26C call [0x009222FC]
    c.ecx = R32(0x921F4Cu);  // 0068F272 mov ecx, [0x00921F4C]
    W32(c.ecx + 0x86Cu, c.eax);  // 0068F278 mov [ecx+0x86C], eax
    c.esp = c.esp + 0x18u;  // 0068F27E add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 0068F281 lea ecx, [esp+0x0C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0068F285 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x0068F28E);  // 0068F289 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0068F28E lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0068F292 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x0068F29C);  // 0068F297 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0068F29C lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 0068F2A0 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0068F2A9);  // 0068F2A4 call 0x0011D640
    Push(c, 0x7F7820u);  // 0068F2A9 push 0x7F7820
    c.ecx = c.esp + 0x18u;  // 0068F2AE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0068F2B7);  // 0068F2B2 call 0x0011EB50
    Push(c, c.eax);  // 0068F2B7 push eax
    W32(c.esp + 0x40u, 0x4u);  // 0068F2B8 mov dword ptr [esp+0x40], 0x04
    Push(c, c.ecx);  // 0068F2C0 push ecx
    c.edx = R32(0x921F4Cu);  // 0068F2C1 mov edx, [0x00921F4C]
    c.ecx = R32(c.edx + 0x86Cu);  // 0068F2C7 mov ecx, [edx+0x86C]
    c.eax = c.esp;  // 0068F2CD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0068F2CF mov [esp+0x18], esp
    Push(c, 0x1673C0u);  // 0068F2D3 push 0x1673C0
    Push(c, 0x0u);  // 0068F2D8 push 0x00
    Push(c, 0x0u);  // 0068F2DA push 0x00
    Push(c, 0x0u);  // 0068F2DC push 0x00
    Push(c, 0x0u);  // 0068F2DE push 0x00
    W32(c.eax, c.ecx);  // 0068F2E0 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0068F2E7);  // 0068F2E2 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0068F2E7 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 0068F2EA lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 0068F2EE mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0068F2F7);  // 0068F2F2 call 0x0011D640
    Push(c, 0x7F7930u);  // 0068F2F7 push 0x7F7930
    c.ecx = c.esp + 0x10u;  // 0068F2FC lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0068F305);  // 0068F300 call 0x0011EB50
    Push(c, 0x7F7574u);  // 0068F305 push 0x7F7574
    c.ecx = c.esp + 0x14u;  // 0068F30A lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, 0x5u);  // 0068F30E mov dword ptr [esp+0x40], 0x05
    CallAt(c, 0x0011EB50, 0x0068F31B);  // 0068F316 call 0x0011EB50
    SetLow8(c.ebx, 0x6u);  // 0068F31B mov bl, 0x06
    Push(c, 0x7F790Cu);  // 0068F31D push 0x7F790C
    c.ecx = c.esp + 0x18u;  // 0068F322 lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0068F326 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011EB50, 0x0068F32F);  // 0068F32A call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0068F32F xorps xmm0, xmm0
    Push(c, 0x0u);  // 0068F332 push 0x00
    c.edx = c.esp + 0x2Cu;  // 0068F334 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0068F338 push edx
    c.eax = c.esp + 0x24u;  // 0068F339 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0068F33D push eax
    c.ecx = c.esp + 0x18u;  // 0068F33E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0068F342 push ecx
    c.edx = c.esp + 0x20u;  // 0068F343 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0068F347 push edx
    c.eax = c.esp + 0x28u;  // 0068F348 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0068F34C push eax
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 0068F34D mov byte ptr [esp+0x54], 0x07
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0068F352 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0068F358 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0068F35E movss [esp+0x48], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0068F364 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0068F36A movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0068F370 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x9222FCu), 0x0068F37C);  // 0068F376 call [0x009222FC]
    c.ecx = R32(0x921F4Cu);  // 0068F37C mov ecx, [0x00921F4C]
    W32(c.ecx + 0x950u, c.eax);  // 0068F382 mov [ecx+0x950], eax
    c.esp = c.esp + 0x18u;  // 0068F388 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0068F38B lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0068F38F mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x0068F398);  // 0068F393 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0068F398 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 0068F39C mov byte ptr [esp+0x3C], 0x05
    CallAt(c, 0x0011D640, 0x0068F3A6);  // 0068F3A1 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0068F3A6 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.esi);  // 0068F3AA mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0068F3B3);  // 0068F3AE call 0x0011D640
    Push(c, 0x7F7820u);  // 0068F3B3 push 0x7F7820
    c.ecx = c.esp + 0x18u;  // 0068F3B8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0068F3C1);  // 0068F3BC call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0068F3C1 mov edx, [0x00921F4C]
    Push(c, c.eax);  // 0068F3C7 push eax
    Push(c, c.ecx);  // 0068F3C8 push ecx
    c.ecx = R32(c.edx + 0x950u);  // 0068F3C9 mov ecx, [edx+0x950]
    c.eax = c.esp;  // 0068F3CF mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0068F3D1 mov [esp+0x18], esp
    Push(c, 0x1673C0u);  // 0068F3D5 push 0x1673C0
    Push(c, 0x0u);  // 0068F3DA push 0x00
    Push(c, 0x0u);  // 0068F3DC push 0x00
    Push(c, 0x0u);  // 0068F3DE push 0x00
    Push(c, 0x0u);  // 0068F3E0 push 0x00
    W32(c.esp + 0x58u, 0x8u);  // 0068F3E2 mov dword ptr [esp+0x58], 0x08
    W32(c.eax, c.ecx);  // 0068F3EA mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0068F3F1);  // 0068F3EC call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0068F3F1 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 0068F3F4 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 0068F3F8 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0068F401);  // 0068F3FC call 0x0011D640
    Push(c, 0x8159A8u);  // 0068F401 push 0x8159A8
    c.ecx = c.esp + 0x10u;  // 0068F406 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0068F40F);  // 0068F40A call 0x0011EB50
    Push(c, 0x813D08u);  // 0068F40F push 0x813D08
    c.ecx = c.esp + 0x14u;  // 0068F414 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, 0x9u);  // 0068F418 mov dword ptr [esp+0x40], 0x09
    CallAt(c, 0x0011EB50, 0x0068F425);  // 0068F420 call 0x0011EB50
    SetLow8(c.ebx, 0xAu);  // 0068F425 mov bl, 0x0A
    Push(c, 0x7F790Cu);  // 0068F427 push 0x7F790C
    c.ecx = c.esp + 0x18u;  // 0068F42C lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0068F430 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011EB50, 0x0068F439);  // 0068F434 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0068F439 xorps xmm0, xmm0
    Push(c, 0x0u);  // 0068F43C push 0x00
    c.edx = c.esp + 0x2Cu;  // 0068F43E lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0068F442 push edx
    c.eax = c.esp + 0x24u;  // 0068F443 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0068F447 push eax
    c.ecx = c.esp + 0x18u;  // 0068F448 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0068F44C push ecx
    c.edx = c.esp + 0x20u;  // 0068F44D lea edx, [esp+0x20]
    Push(c, c.edx);  // 0068F451 push edx
    c.eax = c.esp + 0x28u;  // 0068F452 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0068F456 push eax
    W8(c.esp + 0x54u, uint8_t(0xBu));  // 0068F457 mov byte ptr [esp+0x54], 0x0B
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0068F45C movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0068F462 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0068F468 movss [esp+0x48], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0068F46E movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0068F474 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0068F47A movss [esp+0x3C], xmm0
    CallAt(c, R32(0x9222FCu), 0x0068F486);  // 0068F480 call [0x009222FC]
    c.ecx = R32(0x921F4Cu);  // 0068F486 mov ecx, [0x00921F4C]
    W32(c.ecx + 0x8DCu, c.eax);  // 0068F48C mov [ecx+0x8DC], eax
    c.esp = c.esp + 0x18u;  // 0068F492 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0068F495 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0068F499 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x0068F4A2);  // 0068F49D call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0068F4A2 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0x9u));  // 0068F4A6 mov byte ptr [esp+0x3C], 0x09
    CallAt(c, 0x0011D640, 0x0068F4B0);  // 0068F4AB call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0068F4B0 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.esi);  // 0068F4B4 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0068F4BD);  // 0068F4B8 call 0x0011D640
    Push(c, 0x7F7820u);  // 0068F4BD push 0x7F7820
    c.ecx = c.esp + 0x18u;  // 0068F4C2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0068F4CB);  // 0068F4C6 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0068F4CB mov edx, [0x00921F4C]
    Push(c, c.eax);  // 0068F4D1 push eax
    Push(c, c.ecx);  // 0068F4D2 push ecx
    c.ecx = R32(c.edx + 0x8DCu);  // 0068F4D3 mov ecx, [edx+0x8DC]
    c.eax = c.esp;  // 0068F4D9 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0068F4DB mov [esp+0x18], esp
    Push(c, 0x1673C0u);  // 0068F4DF push 0x1673C0
    Push(c, 0x0u);  // 0068F4E4 push 0x00
    Push(c, 0x0u);  // 0068F4E6 push 0x00
    Push(c, 0x0u);  // 0068F4E8 push 0x00
    Push(c, 0x0u);  // 0068F4EA push 0x00
    W32(c.esp + 0x58u, 0xCu);  // 0068F4EC mov dword ptr [esp+0x58], 0x0C
    W32(c.eax, c.ecx);  // 0068F4F4 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0068F4FB);  // 0068F4F6 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0068F4FB add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 0068F4FE lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 0068F502 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0068F50B);  // 0068F506 call 0x0011D640
    Push(c, 0x7F7930u);  // 0068F50B push 0x7F7930
    c.ecx = c.esp + 0x10u;  // 0068F510 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0068F519);  // 0068F514 call 0x0011EB50
    Push(c, 0x813CF0u);  // 0068F519 push 0x813CF0
    c.ecx = c.esp + 0x14u;  // 0068F51E lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, 0xDu);  // 0068F522 mov dword ptr [esp+0x40], 0x0D
    CallAt(c, 0x0011EB50, 0x0068F52F);  // 0068F52A call 0x0011EB50
    SetLow8(c.ebx, 0xEu);  // 0068F52F mov bl, 0x0E
    Push(c, 0x7F790Cu);  // 0068F531 push 0x7F790C
    c.ecx = c.esp + 0x18u;  // 0068F536 lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0068F53A mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011EB50, 0x0068F543);  // 0068F53E call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0068F543 xorps xmm0, xmm0
    Push(c, 0x0u);  // 0068F546 push 0x00
    c.edx = c.esp + 0x2Cu;  // 0068F548 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0068F54C push edx
    c.eax = c.esp + 0x24u;  // 0068F54D lea eax, [esp+0x24]
    Push(c, c.eax);  // 0068F551 push eax
    c.ecx = c.esp + 0x18u;  // 0068F552 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0068F556 push ecx
    c.edx = c.esp + 0x20u;  // 0068F557 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0068F55B push edx
    c.eax = c.esp + 0x28u;  // 0068F55C lea eax, [esp+0x28]
    Push(c, c.eax);  // 0068F560 push eax
    W8(c.esp + 0x54u, uint8_t(0xFu));  // 0068F561 mov byte ptr [esp+0x54], 0x0F
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0068F566 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0068F56C movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0068F572 movss [esp+0x48], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0068F578 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0068F57E movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0068F584 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x9222FCu), 0x0068F590);  // 0068F58A call [0x009222FC]
    c.ecx = R32(0x921F4Cu);  // 0068F590 mov ecx, [0x00921F4C]
    W32(c.ecx + 0x880u, c.eax);  // 0068F596 mov [ecx+0x880], eax
    c.esp = c.esp + 0x18u;  // 0068F59C add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0068F59F lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0068F5A3 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x0068F5AC);  // 0068F5A7 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0068F5AC lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0xDu));  // 0068F5B0 mov byte ptr [esp+0x3C], 0x0D
    CallAt(c, 0x0011D640, 0x0068F5BA);  // 0068F5B5 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0068F5BA lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.esi);  // 0068F5BE mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0068F5C7);  // 0068F5C2 call 0x0011D640
    Push(c, 0x7F7820u);  // 0068F5C7 push 0x7F7820
    c.ecx = c.esp + 0x18u;  // 0068F5CC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0068F5D5);  // 0068F5D0 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0068F5D5 mov edx, [0x00921F4C]
    Push(c, c.eax);  // 0068F5DB push eax
    Push(c, c.ecx);  // 0068F5DC push ecx
    c.ecx = R32(c.edx + 0x880u);  // 0068F5DD mov ecx, [edx+0x880]
    c.eax = c.esp;  // 0068F5E3 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0068F5E5 mov [esp+0x18], esp
    Push(c, 0x1673C0u);  // 0068F5E9 push 0x1673C0
    Push(c, 0x0u);  // 0068F5EE push 0x00
    Push(c, 0x0u);  // 0068F5F0 push 0x00
    Push(c, 0x0u);  // 0068F5F2 push 0x00
    Push(c, 0x0u);  // 0068F5F4 push 0x00
    W32(c.esp + 0x58u, 0x10u);  // 0068F5F6 mov dword ptr [esp+0x58], 0x10
    W32(c.eax, c.ecx);  // 0068F5FE mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0068F605);  // 0068F600 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0068F605 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 0068F608 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 0068F60C mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0068F615);  // 0068F610 call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 0068F615 mov edx, [0x00921F4C]
    c.edi = R32(c.edx + 0x86Cu);  // 0068F61B mov edi, [edx+0x86C]
    Push(c, 0xCu);  // 0068F621 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068F629);  // 0068F623 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068F629 add esp, 0x04
    if (c.eax != 0) {  // 0068F62E jz 0x0068F642
        W32(c.eax, 0x7F5BA0u);  // 0068F630 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x68EFF0u);  // 0068F636 mov dword ptr [eax+0x04], 0x68EFF0
        W32(c.eax + 0x8u, c.edi);  // 0068F63D mov [eax+0x08], edi
        goto loc_0068F644;  // 0068F640 jmp 0x0068F644
    }
    c.eax = 0u;  // 0068F642 xor eax, eax
loc_0068F644:
    Push(c, 0x0u);  // 0068F644 push 0x00
    Push(c, c.eax);  // 0068F646 push eax
    Push(c, c.edi);  // 0068F647 push edi
    Push(c, 0x0u);  // 0068F648 push 0x00
    Push(c, 0x0u);  // 0068F64A push 0x00
    Push(c, 0x0u);  // 0068F64C push 0x00
    CallAt(c, R32(0x92216Cu), 0x0068F654);  // 0068F64E call [0x0092216C]
    Push(c, 0x3F800000u);  // 0068F654 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0068F65E);  // 0068F659 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0068F65E mov eax, [0x00921F4C]
    c.esp = c.esp + 0x1Cu;  // 0068F663 add esp, 0x1C
    if (c.eax != 0) {  // 0068F668 jz 0x0068F66F
        c.eax = c.eax + 0x4u;  // 0068F66A add eax, 0x04
        goto loc_0068F671;  // 0068F66D jmp 0x0068F671
    }
    c.eax = 0u;  // 0068F66F xor eax, eax
loc_0068F671:
    c.eax = R32(c.eax);  // 0068F671 mov eax, [eax]
    Push(c, 0x8BC1F9E3u);  // 0068F673 push 0x8BC1F9E3
    Push(c, c.eax);  // 0068F678 push eax
    CallAt(c, R32(0x9221A4u), 0x0068F67F);  // 0068F679 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 0068F67F mov eax, [0x00921F4C]
    c.edi = R32(c.eax + 0x950u);  // 0068F684 mov edi, [eax+0x950]
    Push(c, 0xCu);  // 0068F68A push 0x0C
    CallAt(c, R32(0x922928u), 0x0068F692);  // 0068F68C call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0068F692 add esp, 0x0C
    if (c.eax != 0) {  // 0068F697 jz 0x0068F6AB
        W32(c.eax, 0x7F5BA0u);  // 0068F699 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x663D70u);  // 0068F69F mov dword ptr [eax+0x04], 0x663D70
        W32(c.eax + 0x8u, c.edi);  // 0068F6A6 mov [eax+0x08], edi
        goto loc_0068F6AD;  // 0068F6A9 jmp 0x0068F6AD
    }
    c.eax = 0u;  // 0068F6AB xor eax, eax
loc_0068F6AD:
    Push(c, 0x0u);  // 0068F6AD push 0x00
    Push(c, c.eax);  // 0068F6AF push eax
    Push(c, c.edi);  // 0068F6B0 push edi
    Push(c, 0x0u);  // 0068F6B1 push 0x00
    Push(c, 0x0u);  // 0068F6B3 push 0x00
    Push(c, 0x0u);  // 0068F6B5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0068F6BD);  // 0068F6B7 call [0x0092216C]
    c.ecx = R32(0x921F4Cu);  // 0068F6BD mov ecx, [0x00921F4C]
    c.edi = R32(c.ecx + 0x8DCu);  // 0068F6C3 mov edi, [ecx+0x8DC]
    Push(c, 0xCu);  // 0068F6C9 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068F6D1);  // 0068F6CB call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0068F6D1 add esp, 0x1C
    if (c.eax != 0) {  // 0068F6D6 jz 0x0068F6EA
        W32(c.eax, 0x7F5BA0u);  // 0068F6D8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x67CCA0u);  // 0068F6DE mov dword ptr [eax+0x04], 0x67CCA0
        W32(c.eax + 0x8u, c.edi);  // 0068F6E5 mov [eax+0x08], edi
        goto loc_0068F6EC;  // 0068F6E8 jmp 0x0068F6EC
    }
    c.eax = 0u;  // 0068F6EA xor eax, eax
loc_0068F6EC:
    Push(c, 0x0u);  // 0068F6EC push 0x00
    Push(c, c.eax);  // 0068F6EE push eax
    Push(c, c.edi);  // 0068F6EF push edi
    Push(c, 0x0u);  // 0068F6F0 push 0x00
    Push(c, 0x0u);  // 0068F6F2 push 0x00
    Push(c, 0x0u);  // 0068F6F4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0068F6FC);  // 0068F6F6 call [0x0092216C]
    c.edx = R32(0x921F4Cu);  // 0068F6FC mov edx, [0x00921F4C]
    c.edi = R32(c.edx + 0x880u);  // 0068F702 mov edi, [edx+0x880]
    Push(c, 0xCu);  // 0068F708 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068F710);  // 0068F70A call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0068F710 add esp, 0x1C
    if (c.eax != 0) {  // 0068F715 jz 0x0068F729
        W32(c.eax, 0x7F5BA0u);  // 0068F717 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x663E30u);  // 0068F71D mov dword ptr [eax+0x04], 0x663E30
        W32(c.eax + 0x8u, c.edi);  // 0068F724 mov [eax+0x08], edi
        goto loc_0068F72B;  // 0068F727 jmp 0x0068F72B
    }
    c.eax = 0u;  // 0068F729 xor eax, eax
loc_0068F72B:
    Push(c, 0x0u);  // 0068F72B push 0x00
    Push(c, c.eax);  // 0068F72D push eax
    Push(c, c.edi);  // 0068F72E push edi
    Push(c, 0x0u);  // 0068F72F push 0x00
    Push(c, 0x0u);  // 0068F731 push 0x00
    Push(c, 0x0u);  // 0068F733 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0068F73B);  // 0068F735 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 0068F73B mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0068F740 add esp, 0x18
    if (c.eax != 0) {  // 0068F745 jz 0x0068F74C
        c.eax = c.eax + 0x4u;  // 0068F747 add eax, 0x04
        goto loc_0068F74E;  // 0068F74A jmp 0x0068F74E
    }
    c.eax = 0u;  // 0068F74C xor eax, eax
loc_0068F74E:
    c.edi = R32(c.eax);  // 0068F74E mov edi, [eax]
    Push(c, 0xCu);  // 0068F750 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068F758);  // 0068F752 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068F758 add esp, 0x04
    if (c.eax != 0) {  // 0068F75D jz 0x0068F771
        W32(c.eax, 0x7F5BA0u);  // 0068F75F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x663EF0u);  // 0068F765 mov dword ptr [eax+0x04], 0x663EF0
        W32(c.eax + 0x8u, c.edi);  // 0068F76C mov [eax+0x08], edi
        goto loc_0068F773;  // 0068F76F jmp 0x0068F773
    }
    c.eax = 0u;  // 0068F771 xor eax, eax
loc_0068F773:
    Push(c, 0x0u);  // 0068F773 push 0x00
    Push(c, c.eax);  // 0068F775 push eax
    Push(c, c.edi);  // 0068F776 push edi
    Push(c, 0x0u);  // 0068F777 push 0x00
    Push(c, 0x0u);  // 0068F779 push 0x00
    Push(c, 0x0u);  // 0068F77B push 0x00
    CallAt(c, R32(0x92216Cu), 0x0068F783);  // 0068F77D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0068F783 add esp, 0x18
    Push(c, 0x0u);  // 0068F786 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0068F788 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D5D0, 0x0068F791);  // 0068F78C call 0x0011D5D0
    c.eax = R32(0x921F4Cu);  // 0068F791 mov eax, [0x00921F4C]
    ua = c.eax;
    W32(c.esp + 0x3Cu, 0x11u);  // 0068F798 mov dword ptr [esp+0x3C], 0x11
    if (ua != 0) {  // 0068F7A0 jz 0x0068F7A7
        c.eax = c.eax + 0x4u;  // 0068F7A2 add eax, 0x04
        goto loc_0068F7A9;  // 0068F7A5 jmp 0x0068F7A9
    }
    c.eax = 0u;  // 0068F7A7 xor eax, eax
loc_0068F7A9:
    c.eax = R32(c.eax);  // 0068F7A9 mov eax, [eax]
    Push(c, 0x994ACF8Au);  // 0068F7AB push 0x994ACF8A
    Push(c, c.eax);  // 0068F7B0 push eax
    CallAt(c, R32(0x9221A4u), 0x0068F7B7);  // 0068F7B1 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0068F7B7 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0068F7BA lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.esi);  // 0068F7BE mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0068F7C7);  // 0068F7C2 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 0068F7C7 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 0068F7CB pop edi
    c.esi = Pop(c);  // 0068F7CC pop esi
    W32(c.fs_base, c.ecx);  // 0068F7CD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0068F7D4 pop ebx
    c.esp = c.esp + 0x34u;  // 0068F7D5 add esp, 0x34
    return Ret(c);  // 0068F7D8 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0066AB20) { decomp::BroLvl_troina_GetVehicleNode_ScrVehNode_GetOrigin_targetname(ctx); }
DECOMP_FUNC(0066FB90) { decomp::BroLvl_troina_Event2AxisGuys(ctx); }
DECOMP_FUNC(00670770) { decomp::BroLvl_troina_Event3MgNests(ctx); }
DECOMP_FUNC(00673B70) { decomp::BroLvl_troina_Event6Final(ctx); }
DECOMP_FUNC(00676AA0) { decomp::BroLvl_troina_Event4Mortars(ctx); }
DECOMP_FUNC(00686D60) { decomp::BroLvl_troina_Delete_WaitTill_66E3D0_targetname(ctx); }
DECOMP_FUNC(00688C10) { decomp::BroLvl_troina_Delete_Exploder_targetname(ctx); }
DECOMP_FUNC(006893D0) { decomp::BroLvl_troina_Delete_Exploder_targetname_6893D0(ctx); }
DECOMP_FUNC(0068F180) { decomp::BroLvl_troina_Event1Shermans_2(ctx); }
