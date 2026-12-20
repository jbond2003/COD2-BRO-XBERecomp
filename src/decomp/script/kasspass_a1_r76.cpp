// script / KASSPASS mission section, agent 1 round 76: kasspass level script functions (one per code shape; the functions of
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

// BroLvl_kasserine_pass_EscortEngineersObjectiveDone_Wait_4EB620 (004EB620): the texts script_origin, player_tank, escort engineers objective complete; calls ScriptString_FromText, ScriptString_Release, ScriptString_Copy, BroLvl_kasserine_pass_FollowDenleyObjectives, Scr_Wait, Scr_HashName; the script interface's 0x9222F0, 0x922B54, 0x9221A4, 0x922540; an SEH frame
void BroLvl_kasserine_pass_EscortEngineersObjectiveDone_Wait_4EB620(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EB620 push 0xFFFFFFFF
    Push(c, 0x345EFAu);  // 004EB622 push 0x345EFA
    c.eax = R32(c.fs_base);  // 004EB627 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EB62D push eax
    W32(c.fs_base, c.esp);  // 004EB62E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004EB635 sub esp, 0x14
    Push(c, c.esi);  // 004EB638 push esi
    Push(c, c.edi);  // 004EB639 push edi
    Push(c, 0x83AB88u);  // 004EB63A push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 004EB63F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EB648);  // 004EB643 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 004EB648 xorps xmm0, xmm0
    Push(c, 0x0u);  // 004EB64B push 0x00
    c.eax = c.esp + 0x14u;  // 004EB64D lea eax, [esp+0x14]
    Push(c, c.eax);  // 004EB651 push eax
    c.ecx = c.esp + 0x10u;  // 004EB652 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004EB656 push ecx
    W32(c.esp + 0x30u, 0x0u);  // 004EB657 mov dword ptr [esp+0x30], 0x00
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004EB65F movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004EB665 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004EB66B movss [esp+0x24], xmm0
    CallAt(c, R32(0x9222F0u), 0x004EB677);  // 004EB671 call [0x009222F0]
    c.edi = c.edi | 0xFFFFFFFFu;  // 004EB677 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 004EB67A add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004EB67D lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004EB681 mov esi, eax
    W32(c.esp + 0x24u, c.edi);  // 004EB683 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x004EB68C);  // 004EB687 call 0x0011D640
    Push(c, 0x82DD9Cu);  // 004EB68C push 0x82DD9C
    c.ecx = c.esp + 0xCu;  // 004EB691 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EB69A);  // 004EB695 call 0x0011EB50
    Push(c, c.ecx);  // 004EB69A push ecx
    c.edx = c.esp + 0xCu;  // 004EB69B lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 004EB69F mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004EB6A1 mov [esp+0x10], esp
    Push(c, c.edx);  // 004EB6A5 push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 004EB6A6 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D5E0, 0x004EB6B3);  // 004EB6AE call 0x0011D5E0
    Push(c, c.esi);  // 004EB6B3 push esi
    CallAt(c, R32(0x922B54u), 0x004EB6BA);  // 004EB6B4 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004EB6BA add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 004EB6BD lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.edi);  // 004EB6C1 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x004EB6CA);  // 004EB6C5 call 0x0011D640
    Push(c, c.ecx);  // 004EB6CA push ecx
    c.ecx = R32(c.esp + 0x30u);  // 004EB6CB mov ecx, [esp+0x30]
    c.eax = c.esp;  // 004EB6CF mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004EB6D1 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004EB6D5 mov [eax], ecx
    CallAt(c, 0x004EB560, 0x004EB6DC);  // 004EB6D7 call 0x004EB560
    Push(c, 0x0u);  // 004EB6DC push 0x00
    CallAt(c, 0x0011E4F0, 0x004EB6E3);  // 004EB6DE call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EB6E3 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004EB6E8 add esp, 0x08
    if (c.eax != 0) {  // 004EB6ED jz 0x004EB6F4
        c.edi = c.eax + 0x4u;  // 004EB6EF lea edi, [eax+0x04]
        goto loc_004EB6F6;  // 004EB6F2 jmp 0x004EB6F6
    }
    c.edi = 0u;  // 004EB6F4 xor edi, edi
loc_004EB6F6:
    c.edx = c.esp + 0x2Cu;  // 004EB6F6 lea edx, [esp+0x2C]
    Push(c, 0x7FF978u);  // 004EB6FA push 0x7FF978
    Push(c, c.edx);  // 004EB6FF push edx
    CallAt(c, 0x0011D890, 0x004EB705);  // 004EB700 call 0x0011D890
    c.eax = R32(c.eax);  // 004EB705 mov eax, [eax]
    c.ecx = R32(c.edi);  // 004EB707 mov ecx, [edi]
    Push(c, c.eax);  // 004EB709 push eax
    Push(c, c.ecx);  // 004EB70A push ecx
    CallAt(c, R32(0x9221A4u), 0x004EB711);  // 004EB70B call [0x009221A4]
    Push(c, 0x0u);  // 004EB711 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EB718);  // 004EB713 call 0x0011E4F0
    Push(c, c.esi);  // 004EB718 push esi
    CallAt(c, R32(0x922540u), 0x004EB71F);  // 004EB719 call [0x00922540]
    c.ecx = R32(c.esp + 0x34u);  // 004EB71F mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 004EB723 add esp, 0x18
    c.edi = Pop(c);  // 004EB726 pop edi
    W32(c.fs_base, c.ecx);  // 004EB727 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004EB72E pop esi
    c.esp = c.esp + 0x20u;  // 004EB72F add esp, 0x20
    return Ret(c);  // 004EB732 ret
}

// BroLvl_kasserine_pass_Wait_4EBAF0 (004EBAF0): calls Scr_Wait, Scr_WaitOnObject; the script interface's 0x922B20, 0x9227F4, 0x9224FC, 0x92249C, 0x92250C
void BroLvl_kasserine_pass_Wait_4EBAF0(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 004EBAF0 sub esp, 0x18
    Push(c, c.esi);  // 004EBAF3 push esi
    c.esi = R32(c.esp + 0x20u);  // 004EBAF4 mov esi, [esp+0x20]
    c.eax = c.esp + 0x10u;  // 004EBAF8 lea eax, [esp+0x10]
    Push(c, c.esi);  // 004EBAFC push esi
    Push(c, c.eax);  // 004EBAFD push eax
    CallAt(c, R32(0x922B20u), 0x004EBB04);  // 004EBAFE call [0x00922B20]
    c.ecx = R32(c.eax);  // 004EBB04 mov ecx, [eax]
    W32(c.esp + 0xCu, c.ecx);  // 004EBB06 mov [esp+0x0C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004EBB0A mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.edx);  // 004EBB0D mov [esp+0x10], edx
    c.edx = R32(0x921DD0u);  // 004EBB11 mov edx, [0x00921DD0]
    c.eax = R32(c.eax + 0x8u);  // 004EBB17 mov eax, [eax+0x08]
    c.ecx = c.esp + 0xCu;  // 004EBB1A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004EBB1E push ecx
    Push(c, c.edx);  // 004EBB1F push edx
    W32(c.esp + 0x1Cu, c.eax);  // 004EBB20 mov [esp+0x1C], eax
    CallAt(c, R32(0x9227F4u), 0x004EBB2A);  // 004EBB24 call [0x009227F4]
    Push(c, 0x0u);  // 004EBB2A push 0x00
    CallAt(c, 0x0011E4F0, 0x004EBB31);  // 004EBB2C call 0x0011E4F0
    Push(c, 0x0u);  // 004EBB31 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EBB38);  // 004EBB33 call 0x0011E4F0
    Push(c, 0x0u);  // 004EBB38 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EBB3F);  // 004EBB3A call 0x0011E4F0
    c.eax = R32(0x921DD0u);  // 004EBB3F mov eax, [0x00921DD0]
    Push(c, c.esi);  // 004EBB44 push esi
    Push(c, c.eax);  // 004EBB45 push eax
    CallAt(c, R32(0x9224FCu), 0x004EBB4C);  // 004EBB46 call [0x009224FC]
    c.ecx = c.esp + 0x34u;  // 004EBB4C lea ecx, [esp+0x34]
    Push(c, c.esi);  // 004EBB50 push esi
    Push(c, c.ecx);  // 004EBB51 push ecx
    CallAt(c, R32(0x922B20u), 0x004EBB58);  // 004EBB52 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004EBB58 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004EBB5A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004EBB5D mov eax, [eax+0x08]
    Push(c, c.eax);  // 004EBB60 push eax
    Push(c, c.edx);  // 004EBB61 push edx
    Push(c, c.ecx);  // 004EBB62 push ecx
    CallAt(c, R32(0x92249Cu), 0x004EBB69);  // 004EBB63 call [0x0092249C]
    Push(c, c.eax);  // 004EBB69 push eax
    CallAt(c, 0x0011E780, 0x004EBB6F);  // 004EBB6A call 0x0011E780
    Push(c, 0x0u);  // 004EBB6F push 0x00
    CallAt(c, 0x0011E4F0, 0x004EBB76);  // 004EBB71 call 0x0011E4F0
    c.esp = c.esp + 0x40u;  // 004EBB76 add esp, 0x40
    Push(c, 0x0u);  // 004EBB79 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EBB80);  // 004EBB7B call 0x0011E4F0
    Push(c, 0x0u);  // 004EBB80 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EBB87);  // 004EBB82 call 0x0011E4F0
    c.edx = R32(0x921DD0u);  // 004EBB87 mov edx, [0x00921DD0]
    Push(c, c.edx);  // 004EBB8D push edx
    CallAt(c, R32(0x92250Cu), 0x004EBB94);  // 004EBB8E call [0x0092250C]
    c.eax = c.esp + 0x1Cu;  // 004EBB94 lea eax, [esp+0x1C]
    Push(c, c.esi);  // 004EBB98 push esi
    Push(c, c.eax);  // 004EBB99 push eax
    CallAt(c, R32(0x922B20u), 0x004EBBA0);  // 004EBB9A call [0x00922B20]
    c.ecx = R32(c.eax);  // 004EBBA0 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 004EBBA2 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 004EBBA6 mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 004EBBA9 mov [esp+0x1C], edx
    c.edx = R32(0x921DD0u);  // 004EBBAD mov edx, [0x00921DD0]
    c.eax = R32(c.eax + 0x8u);  // 004EBBB3 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x18u;  // 004EBBB6 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004EBBBA push ecx
    Push(c, c.edx);  // 004EBBBB push edx
    W32(c.esp + 0x28u, c.eax);  // 004EBBBC mov [esp+0x28], eax
    CallAt(c, R32(0x9227F4u), 0x004EBBC6);  // 004EBBC0 call [0x009227F4]
    c.esp = c.esp + 0x1Cu;  // 004EBBC6 add esp, 0x1C
    c.esi = Pop(c);  // 004EBBC9 pop esi
    c.esp = c.esp + 0x18u;  // 004EBBCA add esp, 0x18
    return Ret(c);  // 004EBBCD ret
}

// BroLvl_kasserine_pass_WaitFramesLoop_4EE1A0 (004EE1A0): the texts debug_mg_targets; calls ScrHandle_GetString2B48, ScriptString_Release, ScriptString_FromText, ScrHandle_GetString2B50, ScriptString_Concat, ScrValue_GetString22D8, ScriptString_Equals, Scr_WaitFrames, Scr_Wait; the script interface's 0x9221C4, 0x9222E4, 0x9222DC; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_kasserine_pass_WaitFramesLoop_4EE1A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EE1A0 push 0xFFFFFFFF
    Push(c, 0x345FD0u);  // 004EE1A2 push 0x345FD0
    c.eax = R32(c.fs_base);  // 004EE1A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EE1AD push eax
    W32(c.fs_base, c.esp);  // 004EE1AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004EE1B5 sub esp, 0x10
    Push(c, c.ebx);  // 004EE1B8 push ebx
    c.eax = c.esp + 0x4u;  // 004EE1B9 lea eax, [esp+0x04]
    Push(c, c.eax);  // 004EE1BD push eax
    c.ecx = c.esp + 0x28u;  // 004EE1BE lea ecx, [esp+0x28]
    CallAt(c, 0x00119E50, 0x004EE1C7);  // 004EE1C2 call 0x00119E50
    Push(c, 0x0u);  // 004EE1C7 push 0x00
    Push(c, 0x0u);  // 004EE1C9 push 0x00
    Push(c, 0x0u);  // 004EE1CB push 0x00
    Push(c, 0xD786B4Cu);  // 004EE1CD push 0xD786B4C
    Push(c, c.eax);  // 004EE1D2 push eax
    W32(c.esp + 0x30u, 0x0u);  // 004EE1D3 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x004EE1E1);  // 004EE1DB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004EE1E1 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004EE1E4 lea ecx, [esp+0x04]
    W32(c.esp + 0x8u, c.eax);  // 004EE1E8 mov [esp+0x08], eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004EE1EC mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EE1F9);  // 004EE1F4 call 0x0011D640
    Push(c, 0x7FFC40u);  // 004EE1F9 push 0x7FFC40
    c.ecx = c.esp + 0x8u;  // 004EE1FE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004EE207);  // 004EE202 call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 004EE207 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004EE20B push ecx
    c.ecx = c.esp + 0xCu;  // 004EE20C lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, 0x1u);  // 004EE210 mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x00119EF0, 0x004EE21D);  // 004EE218 call 0x00119EF0
    Push(c, c.eax);  // 004EE21D push eax
    c.edx = c.esp + 0x8u;  // 004EE21E lea edx, [esp+0x08]
    Push(c, c.edx);  // 004EE222 push edx
    c.eax = c.esp + 0x18u;  // 004EE223 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004EE227 push eax
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 004EE228 mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011E340, 0x004EE232);  // 004EE22D call 0x0011E340
    c.esp = c.esp + 0xCu;  // 004EE232 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 004EE235 lea ecx, [esp+0x0C]
    W8(c.esp + 0x1Cu, uint8_t(0x5u));  // 004EE239 mov byte ptr [esp+0x1C], 0x05
    CallAt(c, 0x0011D640, 0x004EE243);  // 004EE23E call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 004EE243 lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t(0x4u));  // 004EE247 mov byte ptr [esp+0x1C], 0x04
    CallAt(c, 0x0011D640, 0x004EE251);  // 004EE24C call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 004EE251 lea ecx, [esp+0x08]
    Push(c, 0x7FFC2Cu);  // 004EE255 push 0x7FFC2C
    Push(c, c.ecx);  // 004EE25A push ecx
    CallAt(c, 0x0011A6B0, 0x004EE260);  // 004EE25B call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 004EE260 push 0x82DFEB
    Push(c, c.eax);  // 004EE265 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x6u));  // 004EE266 mov byte ptr [esp+0x2C], 0x06
    CallAt(c, 0x0011D7C0, 0x004EE270);  // 004EE26B call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 004EE270 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004EE273 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004EE277 mov bl, al
    W8(c.esp + 0x1Cu, uint8_t(0x4u));  // 004EE279 mov byte ptr [esp+0x1C], 0x04
    CallAt(c, 0x0011D640, 0x004EE283);  // 004EE27E call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004EE2A0;  // 004EE285 jz 0x004EE2A0
    Push(c, 0x82E098u);  // 004EE287 push 0x82E098
    Push(c, 0x7FFC2Cu);  // 004EE28C push 0x7FFC2C
    CallAt(c, R32(0x9222E4u), 0x004EE297);  // 004EE291 call [0x009222E4]
    c.esp = c.esp + 0x8u;  // 004EE297 add esp, 0x08
    c.ebx = c.ebx;  // 004EE29A lea ebx, [ebx]
loc_004EE2A0:
    Push(c, 0x7FFC2Cu);  // 004EE2A0 push 0x7FFC2C
    CallAt(c, R32(0x9222DCu), 0x004EE2AB);  // 004EE2A5 call [0x009222DC]
    c.esp = c.esp + 0x4u;  // 004EE2AB add esp, 0x04
    if (int32_t(c.eax) <= 0) goto loc_004EE2CB;  // 004EE2B0 jle 0x004EE2CB
loc_004EE2B2:
    Push(c, 0x0u);  // 004EE2B2 push 0x00
    CallAt(c, 0x0011E540, 0x004EE2B9);  // 004EE2B4 call 0x0011E540
    Push(c, 0x7FFC2Cu);  // 004EE2B9 push 0x7FFC2C
    CallAt(c, R32(0x9222DCu), 0x004EE2C4);  // 004EE2BE call [0x009222DC]
    c.esp = c.esp + 0x8u;  // 004EE2C4 add esp, 0x08
    if (int32_t(c.eax) > 0) goto loc_004EE2B2;  // 004EE2C9 jnle 0x004EE2B2
loc_004EE2CB:
    Push(c, 0x3F800000u);  // 004EE2CB push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004EE2D5);  // 004EE2D0 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004EE2D5 add esp, 0x04
    goto loc_004EE2A0;  // 004EE2D8 jmp 0x004EE2A0
}

// BroLvl_kasserine_pass_WaitOnObject_4F2240 (004F2240): the texts deathbowl_entry_trigger, e8_charge; calls Scr_WaitOnObject, ScriptString_FromText, ScriptString_Release, BroScr_TriggerOff, BroScr_TriggerOn; the script interface's 0x92249C, 0x9221C4, 0x922568; an SEH frame
void BroLvl_kasserine_pass_WaitOnObject_4F2240(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F2240 push 0xFFFFFFFF
    Push(c, 0x34641Cu);  // 004F2242 push 0x34641C
    c.eax = R32(c.fs_base);  // 004F2247 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F224D push eax
    W32(c.fs_base, c.esp);  // 004F224E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004F2255 push ecx
    Push(c, c.esi);  // 004F2256 push esi
    Push(c, 0x43D40000u);  // 004F2257 push 0x43D40000
    Push(c, 0x46378000u);  // 004F225C push 0x46378000
    Push(c, 0x45D8C000u);  // 004F2261 push 0x45D8C000
    CallAt(c, R32(0x92249Cu), 0x004F226C);  // 004F2266 call [0x0092249C]
    Push(c, c.eax);  // 004F226C push eax
    CallAt(c, 0x0011E780, 0x004F2272);  // 004F226D call 0x0011E780
    c.esp = c.esp + 0x10u;  // 004F2272 add esp, 0x10
    Push(c, 0x800074u);  // 004F2275 push 0x800074
    c.ecx = c.esp + 0x8u;  // 004F227A lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004F2283);  // 004F227E call 0x0011EB50
    Push(c, 0x0u);  // 004F2283 push 0x00
    Push(c, 0x0u);  // 004F2285 push 0x00
    Push(c, 0x0u);  // 004F2287 push 0x00
    c.eax = c.esp + 0x10u;  // 004F2289 lea eax, [esp+0x10]
    Push(c, 0x93C97595u);  // 004F228D push 0x93C97595
    Push(c, c.eax);  // 004F2292 push eax
    W32(c.esp + 0x24u, 0x0u);  // 004F2293 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x004F22A1);  // 004F229B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F22A1 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004F22A4 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004F22A8 mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004F22AA mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F22B7);  // 004F22B2 call 0x0011D640
    Push(c, c.ecx);  // 004F22B7 push ecx
    c.eax = c.esp;  // 004F22B8 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004F22BA mov [esp+0x08], esp
    W32(c.eax, c.esi);  // 004F22BE mov [eax], esi
    CallAt(c, 0x0019B830, 0x004F22C5);  // 004F22C0 call 0x0019B830
    c.esp = c.esp + 0x4u;  // 004F22C5 add esp, 0x04
    Push(c, 0x800068u);  // 004F22C8 push 0x800068
    c.ecx = c.esp + 0x8u;  // 004F22CD lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004F22D6);  // 004F22D1 call 0x0011EB50
    Push(c, 0x0u);  // 004F22D6 push 0x00
    Push(c, 0x0u);  // 004F22D8 push 0x00
    Push(c, 0x0u);  // 004F22DA push 0x00
    c.ecx = c.esp + 0x10u;  // 004F22DC lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004F22E0 push 0xD786B4C
    Push(c, c.ecx);  // 004F22E5 push ecx
    W32(c.esp + 0x24u, 0x1u);  // 004F22E6 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9221C4u), 0x004F22F4);  // 004F22EE call [0x009221C4]
    Push(c, c.eax);  // 004F22F4 push eax
    CallAt(c, R32(0x922568u), 0x004F22FB);  // 004F22F5 call [0x00922568]
    c.esp = c.esp + 0x18u;  // 004F22FB add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 004F22FE lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004F2302 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F230F);  // 004F230A call 0x0011D640
    Push(c, 0x44080000u);  // 004F230F push 0x44080000
    Push(c, 0x4653E000u);  // 004F2314 push 0x4653E000
    Push(c, 0x45E74000u);  // 004F2319 push 0x45E74000
    CallAt(c, R32(0x92249Cu), 0x004F2324);  // 004F231E call [0x0092249C]
    Push(c, c.eax);  // 004F2324 push eax
    CallAt(c, 0x0011E780, 0x004F232A);  // 004F2325 call 0x0011E780
    c.esp = c.esp + 0xCu;  // 004F232A add esp, 0x0C
    c.eax = c.esp;  // 004F232D mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004F232F mov [esp+0x08], esp
    W32(c.eax, c.esi);  // 004F2333 mov [eax], esi
    CallAt(c, 0x0019B940, 0x004F233A);  // 004F2335 call 0x0019B940
    c.ecx = R32(c.esp + 0xCu);  // 004F233A mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 004F233E add esp, 0x04
    W32(c.fs_base, c.ecx);  // 004F2341 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004F2348 pop esi
    c.esp = c.esp + 0x10u;  // 004F2349 add esp, 0x10
    return Ret(c);  // 004F234C ret
}

// BroLvl_kasserine_pass_PlayDialogWithNotify_WaitTill_4F4900 (004F4900): calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_WaitTill, ScriptString_Release; the script interface's 0x92220C, 0x9221A4; an SEH frame
void BroLvl_kasserine_pass_PlayDialogWithNotify_WaitTill_4F4900(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004F4900 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004F4906 push 0xFFFFFFFF
    Push(c, 0x346550u);  // 004F4908 push 0x346550
    Push(c, c.eax);  // 004F490D push eax
    W32(c.fs_base, c.esp);  // 004F490E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004F4915 push esi
    Push(c, c.edi);  // 004F4916 push edi
    c.edi = R32(c.esp + 0x18u);  // 004F4917 mov edi, [esp+0x18]
    Push(c, c.edi);  // 004F491B push edi
    W32(c.esp + 0x14u, 0x0u);  // 004F491C mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011DB20, 0x004F4929);  // 004F4924 call 0x0011DB20
    c.esi = c.eax;  // 004F4929 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F492B add esp, 0x04
    if (c.esi == 0) {  // 004F4930 jnz 0x004F4937
        c.esi = 0x922E94u;  // 004F4932 mov esi, 0x922E94
    }
    Push(c, 0xC4F429BAu);  // 004F4937 push 0xC4F429BA
    c.ecx = c.esi;  // 004F493C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F4943);  // 004F493E call 0x0011DB70
    if (c.eax == 0) {  // 004F4945 jnz 0x004F4961
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004F4947 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.eax & 0xFF)));  // 004F494C mov byte ptr [esp+0x18], al
        c.ecx = R32(c.esp + 0x18u);  // 004F4950 mov ecx, [esp+0x18]
        Push(c, c.ecx);  // 004F4954 push ecx
        Push(c, 0xC4F429BAu);  // 004F4955 push 0xC4F429BA
        c.ecx = c.esi;  // 004F495A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F4961);  // 004F495C call 0x0011EA10
    }
    Push(c, 0x0u);  // 004F4961 push 0x00
    Push(c, 0xDB94E079u);  // 004F4963 push 0xDB94E079
    c.edx = c.esp + 0x24u;  // 004F4968 lea edx, [esp+0x24]
    Push(c, c.edx);  // 004F496C push edx
    Push(c, c.edi);  // 004F496D push edi
    W8(c.eax, uint8_t(0x1u));  // 004F496E mov byte ptr [eax], 0x01
    CallAt(c, R32(0x92220Cu), 0x004F4977);  // 004F4971 call [0x0092220C]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x30u)));  // 004F4977 mov al, byte ptr [esp+0x30]
    c.esp = c.esp + 0x10u;  // 004F497B add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 004F4980 jz 0x004F4999
        c.eax = 0xDB94E079u;  // 004F4982 mov eax, 0xDB94E079
        Push(c, c.eax);  // 004F4987 push eax
        Push(c, c.ecx);  // 004F4988 push ecx
        c.eax = c.esp;  // 004F4989 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 004F498B mov [esp+0x20], esp
        W32(c.eax, c.edi);  // 004F498F mov [eax], edi
        CallAt(c, 0x0011E570, 0x004F4996);  // 004F4991 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004F4996 add esp, 0x08
    }
    Push(c, c.edi);  // 004F4999 push edi
    CallAt(c, 0x0011DB20, 0x004F499F);  // 004F499A call 0x0011DB20
    c.esi = c.eax;  // 004F499F mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F49A1 add esp, 0x04
    if (c.esi == 0) {  // 004F49A6 jnz 0x004F49AD
        c.esi = 0x922E94u;  // 004F49A8 mov esi, 0x922E94
    }
    Push(c, 0xC4F429BAu);  // 004F49AD push 0xC4F429BA
    c.ecx = c.esi;  // 004F49B2 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F49B9);  // 004F49B4 call 0x0011DB70
    if (c.eax == 0) {  // 004F49BB jnz 0x004F49D7
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004F49BD mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.eax & 0xFF)));  // 004F49C2 mov byte ptr [esp+0x18], al
        c.ecx = R32(c.esp + 0x18u);  // 004F49C6 mov ecx, [esp+0x18]
        Push(c, c.ecx);  // 004F49CA push ecx
        Push(c, 0xC4F429BAu);  // 004F49CB push 0xC4F429BA
        c.ecx = c.esi;  // 004F49D0 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F49D7);  // 004F49D2 call 0x0011EA10
    }
    Push(c, 0xF7458E42u);  // 004F49D7 push 0xF7458E42
    Push(c, c.edi);  // 004F49DC push edi
    W8(c.eax, uint8_t(0x0u));  // 004F49DD mov byte ptr [eax], 0x00
    CallAt(c, R32(0x9221A4u), 0x004F49E6);  // 004F49E0 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004F49E6 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 004F49E9 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004F49ED mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F49FA);  // 004F49F5 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 004F49FA mov ecx, [esp+0x08]
    c.edi = Pop(c);  // 004F49FE pop edi
    W32(c.fs_base, c.ecx);  // 004F49FF mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004F4A06 pop esi
    c.esp = c.esp + 0xCu;  // 004F4A07 add esp, 0x0C
    return Ret(c);  // 004F4A0A ret
}

// BroLvl_kasserine_pass_HalftrackDeath_RunOn_4FA830 (004FA830): the texts nokill, v_M3A1_Halftrack_75mm_d1, explo_metal_rand; calls Scr_EndOnString, ScrField_Slot_D6EAFAD9, ScriptString_SetText, ScrField_Slot_D70ABFB1, Scr_WaitTillOutputEnt_ORAN; the script interface's 0x922548, 0x922B20, 0x922444, 0x92255C, 0x922B90, 0x922558
void BroLvl_kasserine_pass_HalftrackDeath_RunOn_4FA830(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 004FA830 sub esp, 0x18
    Push(c, c.esi);  // 004FA833 push esi
    c.esi = R32(c.esp + 0x20u);  // 004FA834 mov esi, [esp+0x20]
    Push(c, 0x8007BCu);  // 004FA838 push 0x8007BC
    Push(c, c.ecx);  // 004FA83D push ecx
    c.eax = c.esp;  // 004FA83E mov eax, esp
    W32(c.eax, c.esi);  // 004FA840 mov [eax], esi
    CallAt(c, 0x0011D930, 0x004FA847);  // 004FA842 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 004FA847 add esp, 0x08
    Push(c, 0x7FA26Cu);  // 004FA84A push 0x7FA26C
    Push(c, c.ecx);  // 004FA84F push ecx
    c.eax = c.esp;  // 004FA850 mov eax, esp
    W32(c.esp + 0x28u, 0x0u);  // 004FA852 mov dword ptr [esp+0x28], 0x00
    W32(c.eax, c.esi);  // 004FA85A mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004FA861);  // 004FA85C call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 004FA861 add esp, 0x04
    c.ecx = c.eax;  // 004FA864 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004FA86B);  // 004FA866 call 0x0011DD20
    Push(c, 0x8007A8u);  // 004FA86B push 0x8007A8
    Push(c, c.ecx);  // 004FA870 push ecx
    c.eax = c.esp;  // 004FA871 mov eax, esp
    W32(c.eax, c.esi);  // 004FA873 mov [eax], esi
    CallAt(c, 0x0012E570, 0x004FA87A);  // 004FA875 call 0x0012E570
    c.esp = c.esp + 0x4u;  // 004FA87A add esp, 0x04
    c.ecx = c.eax;  // 004FA87D mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004FA884);  // 004FA87F call 0x0011DD20
    c.ecx = c.esp + 0x20u;  // 004FA884 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004FA888 push ecx
    c.eax = 0x6730AE8u;  // 004FA889 mov eax, 0x6730AE8
    Push(c, c.eax);  // 004FA88E push eax
    Push(c, c.ecx);  // 004FA88F push ecx
    c.eax = c.esp;  // 004FA890 mov eax, esp
    W32(c.eax, c.esi);  // 004FA892 mov [eax], esi
    CallAt(c, 0x004B1590, 0x004FA899);  // 004FA894 call 0x004B1590
    c.esp = c.esp + 0x8u;  // 004FA899 add esp, 0x08
    c.eax = c.esp;  // 004FA89C mov eax, esp
    W32(c.eax, c.esi);  // 004FA89E mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004FA8A5);  // 004FA8A0 call 0x0012CF80
    Push(c, 0x0u);  // 004FA8A5 push 0x00
    Push(c, c.eax);  // 004FA8A7 push eax
    Push(c, c.esi);  // 004FA8A8 push esi
    CallAt(c, R32(0x922548u), 0x004FA8AF);  // 004FA8A9 call [0x00922548]
    c.edx = c.esp + 0x20u;  // 004FA8AF lea edx, [esp+0x20]
    Push(c, c.esi);  // 004FA8B3 push esi
    Push(c, c.edx);  // 004FA8B4 push edx
    CallAt(c, R32(0x922B20u), 0x004FA8BB);  // 004FA8B5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004FA8BB mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 004FA8BD mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004FA8C1 mov edx, [eax+0x04]
    Push(c, 0x44834000u);  // 004FA8C4 push 0x44834000
    c.ecx = c.esp + 0x20u;  // 004FA8C9 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004FA8CD push ecx
    W32(c.esp + 0x28u, c.edx);  // 004FA8CE mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 004FA8D2 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 004FA8D5 push 0x40400000
    Push(c, 0x3E800000u);  // 004FA8DA push 0x3E800000
    W32(c.esp + 0x34u, c.eax);  // 004FA8DF mov [esp+0x34], eax
    CallAt(c, R32(0x922444u), 0x004FA8E9);  // 004FA8E3 call [0x00922444]
    c.edx = R32(0x921DD0u);  // 004FA8E9 mov edx, [0x00921DD0]
    Push(c, 0x1u);  // 004FA8EF push 0x01
    Push(c, c.edx);  // 004FA8F1 push edx
    CallAt(c, R32(0x92255Cu), 0x004FA8F8);  // 004FA8F2 call [0x0092255C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004FA8F8 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(0x921DD0u);  // 004FA900 mov eax, [0x00921DD0]
    Push(c, c.eax);  // 004FA905 push eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004FA906 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004FA90C movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004FA912 movss [esp+0x40], xmm0
    CallAt(c, R32(0x922B90u), 0x004FA91E);  // 004FA918 call [0x00922B90]
    c.eax = c.eax << 1u;  // 004FA91E shl eax, 0x01
    W32(c.esp + 0x54u, c.eax);  // 004FA920 mov [esp+0x54], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x54u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004FA924 fild [esp+0x54]
    c.eax = R32(0x921DD0u);  // 004FA928 mov eax, [0x00921DD0]
    c.ecx = c.esp + 0x38u;  // 004FA92D lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004FA931 push ecx
    FstpF(c, c.esp + 0x58u);  // 004FA932 fstp [esp+0x58]
    c.edx = R32(c.esp + 0x58u);  // 004FA936 mov edx, [esp+0x58]
    Push(c, c.edx);  // 004FA93A push edx
    Push(c, c.eax);  // 004FA93B push eax
    CallAt(c, R32(0x922558u), 0x004FA942);  // 004FA93C call [0x00922558]
    c.esp = c.esp + 0x40u;  // 004FA942 add esp, 0x40
    c.esi = Pop(c);  // 004FA945 pop esi
    c.esp = c.esp + 0x18u;  // 004FA946 add esp, 0x18
    return Ret(c);  // 004FA949 ret
}

// BroLvl_kasserine_pass_JeepDeath_WaitTill_4FA950 (004FA950): the texts willyjeep, v_M3A1_Halftrack_75mm_d1, explo_metal_rand; calls ScriptString_FromText, ScriptString_Release, ScrField_Slot_D6EAFAD9, ScriptString_SetText, ScrField_Slot_D70ABFB1, Scr_WaitTill; the script interface's 0x9225F0, 0x922928, 0x92216C; an SEH frame
void BroLvl_kasserine_pass_JeepDeath_WaitTill_4FA950(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004FA950 push 0xFFFFFFFF
    Push(c, 0x346A25u);  // 004FA952 push 0x346A25
    c.eax = R32(c.fs_base);  // 004FA957 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FA95D push eax
    W32(c.fs_base, c.esp);  // 004FA95E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004FA965 push ecx
    Push(c, c.esi);  // 004FA966 push esi
    Push(c, 0x7F4948u);  // 004FA967 push 0x7F4948
    c.ecx = c.esp + 0x8u;  // 004FA96C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004FA975);  // 004FA970 call 0x0011EB50
    c.esi = R32(c.esp + 0x18u);  // 004FA975 mov esi, [esp+0x18]
    c.eax = c.esp + 0x4u;  // 004FA979 lea eax, [esp+0x04]
    Push(c, c.eax);  // 004FA97D push eax
    Push(c, c.esi);  // 004FA97E push esi
    W32(c.esp + 0x18u, 0x0u);  // 004FA97F mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x9225F0u), 0x004FA98D);  // 004FA987 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 004FA98D add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 004FA990 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004FA994 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FA9A1);  // 004FA99C call 0x0011D640
    Push(c, 0x7FA26Cu);  // 004FA9A1 push 0x7FA26C
    Push(c, c.ecx);  // 004FA9A6 push ecx
    c.eax = c.esp;  // 004FA9A7 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004FA9A9 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004FA9AD mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004FA9B4);  // 004FA9AF call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 004FA9B4 add esp, 0x04
    c.ecx = c.eax;  // 004FA9B7 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004FA9BE);  // 004FA9B9 call 0x0011DD20
    Push(c, 0x8007A8u);  // 004FA9BE push 0x8007A8
    Push(c, c.ecx);  // 004FA9C3 push ecx
    c.eax = c.esp;  // 004FA9C4 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004FA9C6 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004FA9CA mov [eax], esi
    CallAt(c, 0x0012E570, 0x004FA9D1);  // 004FA9CC call 0x0012E570
    c.esp = c.esp + 0x4u;  // 004FA9D1 add esp, 0x04
    c.ecx = c.eax;  // 004FA9D4 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004FA9DB);  // 004FA9D6 call 0x0011DD20
    Push(c, 0xCu);  // 004FA9DB push 0x0C
    CallAt(c, R32(0x922928u), 0x004FA9E3);  // 004FA9DD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004FA9E3 add esp, 0x04
    if (c.eax != 0) {  // 004FA9E8 jz 0x004FA9FC
        W32(c.eax, 0x7F5BA0u);  // 004FA9EA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x13EBC0u);  // 004FA9F0 mov dword ptr [eax+0x04], 0x13EBC0
        W32(c.eax + 0x8u, c.esi);  // 004FA9F7 mov [eax+0x08], esi
        goto loc_004FA9FE;  // 004FA9FA jmp 0x004FA9FE
    }
    c.eax = 0u;  // 004FA9FC xor eax, eax
loc_004FA9FE:
    Push(c, 0x0u);  // 004FA9FE push 0x00
    Push(c, c.eax);  // 004FAA00 push eax
    Push(c, c.esi);  // 004FAA01 push esi
    Push(c, 0x0u);  // 004FAA02 push 0x00
    Push(c, 0x0u);  // 004FAA04 push 0x00
    Push(c, 0x0u);  // 004FAA06 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004FAA0E);  // 004FAA08 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004FAA0E add esp, 0x18
    c.eax = 0x10A95EAEu;  // 004FAA11 mov eax, 0x10A95EAE
    Push(c, c.eax);  // 004FAA16 push eax
    Push(c, c.ecx);  // 004FAA17 push ecx
    c.eax = c.esp;  // 004FAA18 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004FAA1A mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004FAA1E mov [eax], esi
    CallAt(c, 0x0011E570, 0x004FAA25);  // 004FAA20 call 0x0011E570
    c.ecx = R32(c.esp + 0x10u);  // 004FAA25 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x8u;  // 004FAA29 add esp, 0x08
    W32(c.fs_base, c.ecx);  // 004FAA2C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004FAA33 pop esi
    c.esp = c.esp + 0x10u;  // 004FAA34 add esp, 0x10
    return Ret(c);  // 004FAA37 ret
}

// BroLvl_kasserine_pass_RunOn_4FFB30 (004FFB30): a piece of FUN_004ff970 (+0x1C0); the texts stuart_fire_; calls ScrString_AppendInt, ScriptString_Release, FUN_004f95e0; the script interface's 0x9221C4; an SEH frame
void BroLvl_kasserine_pass_RunOn_4FFB30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004FFB30 mov eax, fs:[0x00000000]
    c.edx = R32(0x922EC0u);  // 004FFB36 mov edx, [0x00922EC0]
    Push(c, 0xFFFFFFFFu);  // 004FFB3C push 0xFFFFFFFF
    Push(c, 0x34708Cu);  // 004FFB3E push 0x34708C
    Push(c, c.eax);  // 004FFB43 push eax
    c.eax = R32(0x921DBCu);  // 004FFB44 mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 004FFB49 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x99Cu);  // 004FFB50 mov ecx, [eax+0x99C]
    c.esp = c.esp - 0x8u;  // 004FFB56 sub esp, 0x08
    ua = c.ecx; ub = c.edx;
    Push(c, c.esi);  // 004FFB5B push esi
    if (ua == ub) {  // 004FFB5C jnz 0x004FFB6D
        W32(c.eax + 0x99Cu, 0x0u);  // 004FFB5E mov dword ptr [eax+0x99C], 0x00
        c.eax = R32(0x921DBCu);  // 004FFB68 mov eax, [0x00921DBC]
    }
    c.eax = R32(c.eax + 0x99Cu);  // 004FFB6D mov eax, [eax+0x99C]
    Push(c, c.eax);  // 004FFB73 push eax
    c.ecx = c.esp + 0x8u;  // 004FFB74 lea ecx, [esp+0x08]
    Push(c, 0x800B70u);  // 004FFB78 push 0x800B70
    Push(c, c.ecx);  // 004FFB7D push ecx
    CallAt(c, 0x0011A7D0, 0x004FFB83);  // 004FFB7E call 0x0011A7D0
    Push(c, 0x0u);  // 004FFB83 push 0x00
    Push(c, 0x0u);  // 004FFB85 push 0x00
    Push(c, 0x0u);  // 004FFB87 push 0x00
    Push(c, 0xD786B4Cu);  // 004FFB89 push 0xD786B4C
    Push(c, c.eax);  // 004FFB8E push eax
    W32(c.esp + 0x34u, 0x0u);  // 004FFB8F mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x004FFB9D);  // 004FFB97 call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 004FFB9D add esp, 0x20
    c.ecx = c.esp + 0x4u;  // 004FFBA0 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004FFBA4 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004FFBA6 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FFBB3);  // 004FFBAE call 0x0011D640
    Push(c, c.ecx);  // 004FFBB3 push ecx
    c.eax = c.esp;  // 004FFBB4 mov eax, esp
    W32(c.eax, 0x3u);  // 004FFBB6 mov dword ptr [eax], 0x03
    W32(c.esp + 0xCu, c.esp);  // 004FFBBC mov [esp+0x0C], esp
    Push(c, c.ecx);  // 004FFBC0 push ecx
    c.eax = c.esp;  // 004FFBC1 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 004FFBC3 mov byte ptr [eax], 0x01
    LoadSS(c, 0, R32(0x922EACu));  // 004FFBC6 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x10u, c.esp);  // 004FFBCE mov [esp+0x10], esp
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004FFBD2 movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 004FFBD8 mov edx, [esp+0x10]
    Push(c, c.edx);  // 004FFBDC push edx
    Push(c, c.ecx);  // 004FFBDD push ecx
    c.eax = c.esp;  // 004FFBDE mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 004FFBE0 mov byte ptr [eax], 0x00
    W32(c.esp + 0x18u, c.esp);  // 004FFBE3 mov [esp+0x18], esp
    Push(c, c.ecx);  // 004FFBE7 push ecx
    c.eax = c.esp;  // 004FFBE8 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004FFBEA mov [esp+0x1C], esp
    Push(c, c.ecx);  // 004FFBEE push ecx
    W8(c.eax, uint8_t(0x1u));  // 004FFBEF mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 004FFBF2 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004FFBF4 mov [esp+0x20], esp
    Push(c, c.ecx);  // 004FFBF8 push ecx
    c.ecx = R32(c.esp + 0x38u);  // 004FFBF9 mov ecx, [esp+0x38]
    W32(c.eax, c.esi);  // 004FFBFD mov [eax], esi
    c.eax = c.esp;  // 004FFBFF mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004FFC01 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 004FFC05 mov [eax], ecx
    CallAt(c, 0x004F95E0, 0x004FFC0C);  // 004FFC07 call 0x004F95E0
    c.ecx = R32(c.esp + 0x28u);  // 004FFC0C mov ecx, [esp+0x28]
    c.esp = c.esp + 0x1Cu;  // 004FFC10 add esp, 0x1C
    W32(c.fs_base, c.ecx);  // 004FFC13 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004FFC1A pop esi
    c.esp = c.esp + 0x14u;  // 004FFC1B add esp, 0x14
    return Ret(c);  // 004FFC1E ret
}

// BroLvl_kasserine_pass_SpawnObryant_WaitNotify_5043A0 (005043A0): the texts obryant, finished spawning, done_spawning_obryant; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, Scr_HashName; the script interface's 0x9221C4, 0x922520, 0x922928, 0x92216C, 0x92255C, 0x9221A4; an SEH frame
void BroLvl_kasserine_pass_SpawnObryant_WaitNotify_5043A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005043A0 push 0xFFFFFFFF
    Push(c, 0x3474B2u);  // 005043A2 push 0x3474B2
    c.eax = R32(c.fs_base);  // 005043A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005043AD push eax
    W32(c.fs_base, c.esp);  // 005043AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005043B5 sub esp, 0x08
    Push(c, c.esi);  // 005043B8 push esi
    Push(c, 0x801060u);  // 005043B9 push 0x801060
    c.ecx = c.esp + 0x8u;  // 005043BE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005043C7);  // 005043C2 call 0x0011EB50
    Push(c, 0x0u);  // 005043C7 push 0x00
    Push(c, 0x0u);  // 005043C9 push 0x00
    Push(c, 0x0u);  // 005043CB push 0x00
    c.eax = c.esp + 0x10u;  // 005043CD lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 005043D1 push 0xD786B4C
    Push(c, c.eax);  // 005043D6 push eax
    W32(c.esp + 0x28u, 0x0u);  // 005043D7 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x005043E5);  // 005043DF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005043E5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005043E8 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005043EC mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005043EE mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005043FB);  // 005043F6 call 0x0011D640
    Push(c, 0x0u);  // 005043FB push 0x00
    Push(c, c.esi);  // 005043FD push esi
    CallAt(c, R32(0x922520u), 0x00504404);  // 005043FE call [0x00922520]
    c.ecx = R32(0x921DBCu);  // 00504404 mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 0050440A add esp, 0x08
    W32(c.ecx + 0x9E8u, c.eax);  // 0050440D mov [ecx+0x9E8], eax
    c.edx = R32(0x921DBCu);  // 00504413 mov edx, [0x00921DBC]
    Push(c, 0x7F6000u);  // 00504419 push 0x7F6000
    Push(c, c.ecx);  // 0050441E push ecx
    c.ecx = R32(c.edx + 0x9E8u);  // 0050441F mov ecx, [edx+0x9E8]
    c.eax = c.esp;  // 00504425 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00504427 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0050442B mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00504432);  // 0050442D call 0x0011E750
    c.edx = R32(0x921DBCu);  // 00504432 mov edx, [0x00921DBC]
    c.esi = R32(c.edx + 0x9E8u);  // 00504438 mov esi, [edx+0x9E8]
    Push(c, 0xCu);  // 0050443E push 0x0C
    CallAt(c, R32(0x922928u), 0x00504446);  // 00504440 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00504446 add esp, 0x0C
    if (c.eax != 0) {  // 0050444B jz 0x0050445F
        W32(c.eax, 0x7F5BA0u);  // 0050444D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 00504453 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.esi);  // 0050445A mov [eax+0x08], esi
        goto loc_00504461;  // 0050445D jmp 0x00504461
    }
    c.eax = 0u;  // 0050445F xor eax, eax
loc_00504461:
    Push(c, 0x0u);  // 00504461 push 0x00
    Push(c, c.eax);  // 00504463 push eax
    Push(c, c.esi);  // 00504464 push esi
    Push(c, 0x0u);  // 00504465 push 0x00
    Push(c, 0x0u);  // 00504467 push 0x00
    Push(c, 0x0u);  // 00504469 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00504471);  // 0050446B call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00504471 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x9E8u);  // 00504476 mov ecx, [eax+0x9E8]
    Push(c, 0x0u);  // 0050447C push 0x00
    Push(c, c.ecx);  // 0050447E push ecx
    CallAt(c, R32(0x92255Cu), 0x00504485);  // 0050447F call [0x0092255C]
    c.eax = R32(0x921DBCu);  // 00504485 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x20u;  // 0050448A add esp, 0x20
    if (c.eax != 0) {  // 0050448F jz 0x00504496
        c.esi = c.eax + 0x4u;  // 00504491 lea esi, [eax+0x04]
        goto loc_00504498;  // 00504494 jmp 0x00504498
    }
    c.esi = 0u;  // 00504496 xor esi, esi
loc_00504498:
    c.edx = c.esp + 0x8u;  // 00504498 lea edx, [esp+0x08]
    Push(c, 0x801048u);  // 0050449C push 0x801048
    Push(c, c.edx);  // 005044A1 push edx
    CallAt(c, 0x0011D890, 0x005044A7);  // 005044A2 call 0x0011D890
    c.eax = R32(c.eax);  // 005044A7 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005044A9 mov ecx, [esi]
    Push(c, c.eax);  // 005044AB push eax
    Push(c, c.ecx);  // 005044AC push ecx
    CallAt(c, R32(0x9221A4u), 0x005044B3);  // 005044AD call [0x009221A4]
    c.ecx = R32(c.esp + 0x1Cu);  // 005044B3 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 005044B7 add esp, 0x10
    W32(c.fs_base, c.ecx);  // 005044BA mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005044C1 pop esi
    c.esp = c.esp + 0x14u;  // 005044C2 add esp, 0x14
    return Ret(c);  // 005044C5 ret
}

// BroLvl_kasserine_pass_Wait_50D940 (0050D940): a piece of FUN_0050d8e0 (+0x60); the texts end_demining, e7_demine_spawners; calls Scr_Wait, BroLvl_kasserine_pass_Event7Lines_Wait_503BD0, BroScr_SpawnerGroupParams_Init, Scr_EndOnString, ScriptString_FromText, Scr_StartThread_ent_KASSPASS_2, Scr_StartThread_ent_str_RespawnerAttributes_KASSPASS, ScriptString_Release, BroLvl_kasspass_ReleaseStringB970; an SEH frame
void BroLvl_kasserine_pass_Wait_50D940(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0050D940 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0050D946 push 0xFFFFFFFF
    Push(c, 0x347C9Bu);  // 0050D948 push 0x347C9B
    Push(c, c.eax);  // 0050D94D push eax
    W32(c.fs_base, c.esp);  // 0050D94E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xE8u;  // 0050D955 sub esp, 0xE8
    Push(c, 0x40400000u);  // 0050D95B push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0050D965);  // 0050D960 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 0050D965 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 0050D96A add esp, 0x04
    if (c.eax != 0) {  // 0050D96F jz 0x0050D976
        c.ecx = c.eax + 0x4u;  // 0050D971 lea ecx, [eax+0x04]
        goto loc_0050D978;  // 0050D974 jmp 0x0050D978
    }
    c.ecx = 0u;  // 0050D976 xor ecx, ecx
loc_0050D978:
    Push(c, c.ecx);  // 0050D978 push ecx
    c.ecx = R32(c.ecx);  // 0050D979 mov ecx, [ecx]
    c.eax = c.esp;  // 0050D97B mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 0050D97D mov [esp+0x04], esp
    W32(c.eax, c.ecx);  // 0050D981 mov [eax], ecx
    CallAt(c, 0x00503BD0, 0x0050D988);  // 0050D983 call 0x00503BD0
    Push(c, 0x40000000u);  // 0050D988 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0050D992);  // 0050D98D call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 0050D992 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0050D995 lea ecx, [esp+0x08]
    CallAt(c, 0x0011BAC0, 0x0050D99E);  // 0050D999 call 0x0011BAC0
    c.eax = R32(0x921DBCu);  // 0050D99E mov eax, [0x00921DBC]
    ua = c.eax;
    W32(c.esp + 0xF0u, 0x0u);  // 0050D9A5 mov dword ptr [esp+0xF0], 0x00
    if (ua != 0) {  // 0050D9B0 jz 0x0050D9B7
        c.ecx = c.eax + 0x4u;  // 0050D9B2 lea ecx, [eax+0x04]
        goto loc_0050D9B9;  // 0050D9B5 jmp 0x0050D9B9
    }
    c.ecx = 0u;  // 0050D9B7 xor ecx, ecx
loc_0050D9B9:
    c.edx = R32(c.ecx);  // 0050D9B9 mov edx, [ecx]
    Push(c, 0x8016A8u);  // 0050D9BB push 0x8016A8
    Push(c, c.ecx);  // 0050D9C0 push ecx
    c.eax = c.esp;  // 0050D9C1 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0050D9C3 mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 0050D9C7 mov [eax], edx
    CallAt(c, 0x0011D930, 0x0050D9CE);  // 0050D9C9 call 0x0011D930
    c.esp = c.esp + 0x4u;  // 0050D9CE add esp, 0x04
    c.ecx = c.esp;  // 0050D9D1 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0050D9D3 mov [esp+0x04], esp
    Push(c, 0x801694u);  // 0050D9D7 push 0x801694
    CallAt(c, 0x0011EB50, 0x0050D9E1);  // 0050D9DC call 0x0011EB50
    CallAt(c, 0x00509EE0, 0x0050D9E6);  // 0050D9E1 call 0x00509EE0
    c.eax = R32(0x921DBCu);  // 0050D9E6 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 0050D9EB add esp, 0x04
    Push(c, 0x801694u);  // 0050D9EE push 0x801694
    c.ecx = c.esp + 0x8u;  // 0050D9F3 lea ecx, [esp+0x08]
    W8(c.eax + 0x9A0u, uint8_t(0x0u));  // 0050D9F7 mov byte ptr [eax+0x9A0], 0x00
    CallAt(c, 0x0011EB50, 0x0050DA03);  // 0050D9FE call 0x0011EB50
    c.edx = R32(c.esp + 0xF8u);  // 0050DA03 mov edx, [esp+0xF8]
    c.ecx = c.esp + 0x8u;  // 0050DA0A lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0050DA0E push ecx
    Push(c, c.eax);  // 0050DA0F push eax
    Push(c, c.ecx);  // 0050DA10 push ecx
    c.eax = c.esp;  // 0050DA11 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0050DA13 mov [esp+0x0C], esp
    Push(c, 0x1596A0u);  // 0050DA17 push 0x1596A0
    Push(c, 0x0u);  // 0050DA1C push 0x00
    Push(c, 0x0u);  // 0050DA1E push 0x00
    Push(c, 0x0u);  // 0050DA20 push 0x00
    Push(c, 0x0u);  // 0050DA22 push 0x00
    W8(c.esp + 0x110u, uint8_t(0x1u));  // 0050DA24 mov byte ptr [esp+0x110], 0x01
    W32(c.eax, c.edx);  // 0050DA2C mov [eax], edx
    CallAt(c, 0x0052CAD0, 0x0050DA33);  // 0050DA2E call 0x0052CAD0
    c.esp = c.esp + 0x20u;  // 0050DA33 add esp, 0x20
    c.ecx = c.esp + 0x4u;  // 0050DA36 lea ecx, [esp+0x04]
    W8(c.esp + 0xF0u, uint8_t(0x0u));  // 0050DA3A mov byte ptr [esp+0xF0], 0x00
    CallAt(c, 0x0011D640, 0x0050DA47);  // 0050DA42 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0050DA47 lea ecx, [esp+0x08]
    W32(c.esp + 0xF0u, 0xFFFFFFFFu);  // 0050DA4B mov dword ptr [esp+0xF0], 0xFFFFFFFF
    CallAt(c, 0x0052B970, 0x0050DA5B);  // 0050DA56 call 0x0052B970
    c.ecx = R32(c.esp + 0xE8u);  // 0050DA5B mov ecx, [esp+0xE8]
    W32(c.fs_base, c.ecx);  // 0050DA62 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xF4u;  // 0050DA69 add esp, 0xF4
    return Ret(c);  // 0050DA6F ret
}

// BroLvl_kasserine_pass_Wait_5159D0 (005159D0): the texts BAN_DEN_Howdyalikethat; calls ScrHandle_GetString2C28, Scr_GetArgStrings, BroLvl_kasserine_pass_RunOn_5158C0, Scr_Wait, ScriptString_FromText, BroLvl_kasserine_pass_RunOn_4FBB80, Scr_Free, ScriptString_Release; an SEH frame
void BroLvl_kasserine_pass_Wait_5159D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005159D0 push 0xFFFFFFFF
    Push(c, 0x34832Au);  // 005159D2 push 0x34832A
    c.eax = R32(c.fs_base);  // 005159D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005159DD push eax
    W32(c.fs_base, c.esp);  // 005159DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005159E5 sub esp, 0x14
    Push(c, c.ebx);  // 005159E8 push ebx
    Push(c, c.esi);  // 005159E9 push esi
    c.eax = c.esp + 0x8u;  // 005159EA lea eax, [esp+0x08]
    Push(c, c.eax);  // 005159EE push eax
    c.ecx = c.esp + 0x30u;  // 005159EF lea ecx, [esp+0x30]
    CallAt(c, 0x0011A0D0, 0x005159F8);  // 005159F3 call 0x0011A0D0
    c.ebx = 0u;  // 005159F8 xor ebx, ebx
    W32(c.esp + 0x24u, c.ebx);  // 005159FA mov [esp+0x24], ebx
    W32(c.esp + 0x10u, c.ebx);  // 005159FE mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00515A02 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00515A06 mov [esp+0x18], ebx
    Push(c, c.ebx);  // 00515A0A push ebx
    c.ecx = c.esp + 0x14u;  // 00515A0B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00515A0F push ecx
    c.eax = 0x2D36ED4Eu;  // 00515A10 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00515A15 push eax
    c.edx = c.esp + 0x14u;  // 00515A16 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00515A1A push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00515A1B mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x00515A25);  // 00515A20 call 0x0011F5D0
    c.eax = R32(c.esp + 0x28u);  // 00515A25 mov eax, [esp+0x28]
    c.esp = c.esp + 0x10u;  // 00515A29 add esp, 0x10
    if (int32_t(c.eax) <= int32_t(c.ebx)) goto loc_00515AA1;  // 00515A2E jle 0x00515AA1
    c.eax = R32(0x921DBCu);  // 00515A30 mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 00515A37 jz 0x00515A3E
        c.esi = c.eax + 0x4u;  // 00515A39 lea esi, [eax+0x04]
        goto loc_00515A40;  // 00515A3C jmp 0x00515A40
    }
    c.esi = 0u;  // 00515A3E xor esi, esi
loc_00515A40:
    c.eax = R32(0x922EC0u);  // 00515A40 mov eax, [0x00922EC0]
    Push(c, c.eax);  // 00515A45 push eax
    Push(c, c.ecx);  // 00515A46 push ecx
    c.ecx = c.esp;  // 00515A47 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00515A49 mov [esp+0x14], esp
    Push(c, c.ecx);  // 00515A4D push ecx
    c.ecx = c.esp + 0x38u;  // 00515A4E lea ecx, [esp+0x38]
    CallAt(c, 0x0011A0D0, 0x00515A57);  // 00515A52 call 0x0011A0D0
    c.edx = R32(c.esi);  // 00515A57 mov edx, [esi]
    Push(c, c.ecx);  // 00515A59 push ecx
    c.eax = c.esp;  // 00515A5A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00515A5C mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00515A60 mov [eax], edx
    CallAt(c, 0x005158C0, 0x00515A67);  // 00515A62 call 0x005158C0
    Push(c, 0x3FA00000u);  // 00515A67 push 0x3FA00000
    CallAt(c, 0x0011E4F0, 0x00515A71);  // 00515A6C call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00515A71 add esp, 0x0C
    c.ecx = c.esp;  // 00515A74 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00515A76 mov [esp+0x10], esp
    Push(c, 0x80195Cu);  // 00515A7A push 0x80195C
    CallAt(c, 0x0011EB50, 0x00515A84);  // 00515A7F call 0x0011EB50
    Push(c, c.ecx);  // 00515A84 push ecx
    c.ecx = R32(0x921DBCu);  // 00515A85 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 00515A8B mov edx, [ecx+0x974]
    c.eax = c.esp;  // 00515A91 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00515A93 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 00515A97 mov [eax], edx
    CallAt(c, 0x004FBB80, 0x00515A9E);  // 00515A99 call 0x004FBB80
    c.esp = c.esp + 0x8u;  // 00515A9E add esp, 0x08
loc_00515AA1:
    c.eax = R32(c.esp + 0x10u);  // 00515AA1 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00515AA7 mov byte ptr [esp+0x24], bl
    if (ua != ub) {  // 00515AAB jz 0x00515AB6
        Push(c, c.eax);  // 00515AAD push eax
        CallAt(c, 0x002F5E10, 0x00515AB3);  // 00515AAE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00515AB3 add esp, 0x04
    }
    c.ecx = c.esp + 0x8u;  // 00515AB6 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00515ABA mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00515AC7);  // 00515AC2 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 00515AC7 mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 00515ACB pop esi
    W32(c.fs_base, c.ecx);  // 00515ACC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00515AD3 pop ebx
    c.esp = c.esp + 0x20u;  // 00515AD4 add esp, 0x20
    return Ret(c);  // 00515AD7 ret
}

// BroLvl_kasserine_pass_RunOnLoop_516A50 (00516A50): calls ScriptString_Copy, DynArray_AssignString_KASSPASS, HashMap_CopyCtor_KASSPASS, FUN_00516300, HashMap_Dtor_KASSPASS, ScriptString_Release, Scr_Free; a loop; an SEH frame
void BroLvl_kasserine_pass_RunOnLoop_516A50(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00516A50 push 0xFFFFFFFF
    Push(c, 0x348438u);  // 00516A52 push 0x348438
    c.eax = R32(c.fs_base);  // 00516A57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00516A5D push eax
    W32(c.fs_base, c.esp);  // 00516A5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00516A65 sub esp, 0x0C
    Push(c, c.ebx);  // 00516A68 push ebx
    Push(c, c.esi);  // 00516A69 push esi
    Push(c, c.edi);  // 00516A6A push edi
    c.ebx = 0u;  // 00516A6B xor ebx, ebx
    Push(c, c.ebx);  // 00516A6D push ebx
    Push(c, c.ecx);  // 00516A6E push ecx
    c.eax = c.esp + 0x68u;  // 00516A6F lea eax, [esp+0x68]
    c.ecx = c.esp;  // 00516A73 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00516A75 mov [esp+0x14], esp
    Push(c, c.eax);  // 00516A79 push eax
    W32(c.esp + 0x2Cu, 0x2u);  // 00516A7A mov dword ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D5E0, 0x00516A87);  // 00516A82 call 0x0011D5E0
    c.esp = c.esp - 0xCu;  // 00516A87 sub esp, 0x0C
    c.ecx = c.esp;  // 00516A8A mov ecx, esp
    c.edx = c.esp + 0x68u;  // 00516A8C lea edx, [esp+0x68]
    W32(c.esp + 0x24u, c.esp);  // 00516A90 mov [esp+0x24], esp
    Push(c, c.edx);  // 00516A94 push edx
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 00516A95 mov byte ptr [esp+0x38], 0x03
    W32(c.ecx, c.ebx);  // 00516A9A mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00516A9C mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00516A9F mov [ecx+0x08], ebx
    CallAt(c, 0x0052D4A0, 0x00516AA7);  // 00516AA2 call 0x0052D4A0
    c.esp = c.esp - 0x28u;  // 00516AA7 sub esp, 0x28
    c.eax = c.esp + 0x68u;  // 00516AAA lea eax, [esp+0x68]
    W32(c.esp + 0x50u, c.esp);  // 00516AAE mov [esp+0x50], esp
    c.ecx = c.esp;  // 00516AB2 mov ecx, esp
    Push(c, c.eax);  // 00516AB4 push eax
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 00516AB5 mov byte ptr [esp+0x60], 0x04
    CallAt(c, 0x0052EED0, 0x00516ABF);  // 00516ABA call 0x0052EED0
    Push(c, c.ecx);  // 00516ABF push ecx
    c.ecx = R32(c.esp + 0x68u);  // 00516AC0 mov ecx, [esp+0x68]
    c.eax = c.esp;  // 00516AC4 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 00516AC6 mov [esp+0x54], esp
    W32(c.eax, c.ecx);  // 00516ACA mov [eax], ecx
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 00516ACC mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x00516300, 0x00516AD6);  // 00516AD1 call 0x00516300
    c.esp = c.esp + 0x40u;  // 00516AD6 add esp, 0x40
    c.ecx = c.esp + 0x2Cu;  // 00516AD9 lea ecx, [esp+0x2C]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00516ADD mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0052DFD0, 0x00516AE7);  // 00516AE2 call 0x0052DFD0
    c.edi = R32(c.esp + 0x54u);  // 00516AE7 mov edi, [esp+0x54]
    ua = c.edi; ub = c.ebx;
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00516AED mov byte ptr [esp+0x20], bl
    if (ua == ub) goto loc_00516B17;  // 00516AF1 jz 0x00516B17
    c.edx = R32(c.esp + 0x5Cu);  // 00516AF3 mov edx, [esp+0x5C]
    c.ebx = c.edi + c.edx * 4;  // 00516AF7 lea ebx, [edi+edx*4]
    ua = c.edi; ub = c.ebx;
    c.esi = c.edi;  // 00516AFC mov esi, edi
    if (ua == ub) goto loc_00516B0E;  // 00516AFE jz 0x00516B0E
loc_00516B00:
    c.ecx = c.esi;  // 00516B00 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00516B07);  // 00516B02 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 00516B07 add esi, 0x04
    if (c.esi != c.ebx) goto loc_00516B00;  // 00516B0C jnz 0x00516B00
loc_00516B0E:
    Push(c, c.edi);  // 00516B0E push edi
    CallAt(c, 0x002F5E10, 0x00516B14);  // 00516B0F call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00516B14 add esp, 0x04
loc_00516B17:
    c.ecx = c.esp + 0x60u;  // 00516B17 lea ecx, [esp+0x60]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00516B1B mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00516B28);  // 00516B23 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00516B28 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00516B2C pop edi
    c.esi = Pop(c);  // 00516B2D pop esi
    W32(c.fs_base, c.ecx);  // 00516B2E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00516B35 pop ebx
    c.esp = c.esp + 0x18u;  // 00516B36 add esp, 0x18
    return Ret(c);  // 00516B39 ret
}

// BroLvl_kasserine_pass_SetupEvent9Drones_WaitTillLoop_51C17A (0051C17A): a piece of BroLvl_kasserine_pass_SetupEvent9Drones (+0x9CA); calls ScrHandle_GetString2C40, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptString_Release, Scr_WaitTill; the script interface's 0x922BA0, 0x922B20, 0x9224C0; a loop; no return of its own (runs on or jumps on)
void BroLvl_kasserine_pass_SetupEvent9Drones_WaitTillLoop_51C17A(X86Context& c) {
    c.ebx = c.ebx;  // 0051C17A lea ebx, [ebx]
loc_0051C180:
    c.edx = c.esp + 0x18u;  // 0051C180 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051C184 push edx
    c.ecx = c.esp + 0xA8u;  // 0051C185 lea ecx, [esp+0xA8]
    CallAt(c, 0x0011A170, 0x0051C191);  // 0051C18C call 0x0011A170
    Push(c, c.eax);  // 0051C191 push eax
    c.eax = c.esp + 0x34u;  // 0051C192 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0051C196 push eax
    W32(c.esp + 0xA4u, 0x2u);  // 0051C197 mov dword ptr [esp+0xA4], 0x02
    CallAt(c, 0x0011D8B0, 0x0051C1A7);  // 0051C1A2 call 0x0011D8B0
    c.ecx = R32(0x921DBCu);  // 0051C1A7 mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 0051C1AD add esp, 0x08
    Push(c, c.eax);  // 0051C1B0 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051C1B1 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0051C1BC);  // 0051C1B7 call 0x004641E0
    c.ecx = c.esp + 0x14u;  // 0051C1BC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0051C1C0 push ecx
    c.edi = c.eax;  // 0051C1C1 mov edi, eax
    c.edx = c.esp + 0x14u;  // 0051C1C3 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0051C1C7 push edx
    c.ecx = c.edi;  // 0051C1C8 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0051C1CF);  // 0051C1CA call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0051C1CF mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0051C1D2 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0051C1D8 jnz 0x0051C1FD
        c.eax = c.esp + 0x1Cu;  // 0051C1DA lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0051C1DE push eax
        c.ecx = c.esp + 0x48u;  // 0051C1DF lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 0051C1E3 push ecx
        c.ecx = c.edi;  // 0051C1E4 mov ecx, edi
        W32(c.esp + 0x24u, c.ebx);  // 0051C1E6 mov [esp+0x24], ebx
        W32(c.esp + 0x28u, 0x0u);  // 0051C1EA mov dword ptr [esp+0x28], 0x00
        CallAt(c, 0x004608A0, 0x0051C1F7);  // 0051C1F2 call 0x004608A0
        c.eax = R32(c.eax);  // 0051C1F7 mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 0051C1F9 mov [esp+0x10], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 0051C1FD mov edi, [eax+0x0C]
    c.edx = c.esp + 0x64u;  // 0051C200 lea edx, [esp+0x64]
    Push(c, c.esi);  // 0051C204 push esi
    Push(c, c.edx);  // 0051C205 push edx
    CallAt(c, R32(0x922BA0u), 0x0051C20C);  // 0051C206 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0051C20C mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0051C20E mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0051C212 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 0051C215 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0051C219 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x78u;  // 0051C21C lea ecx, [esp+0x78]
    Push(c, c.esi);  // 0051C220 push esi
    Push(c, c.ecx);  // 0051C221 push ecx
    W32(c.esp + 0x4Cu, c.eax);  // 0051C222 mov [esp+0x4C], eax
    CallAt(c, R32(0x922B20u), 0x0051C22C);  // 0051C226 call [0x00922B20]
    c.edx = R32(c.eax);  // 0051C22C mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 0051C22E mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 0051C232 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 0051C235 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 0051C239 mov edx, [eax+0x08]
    Push(c, c.edi);  // 0051C23C push edi
    c.eax = c.esp + 0x48u;  // 0051C23D lea eax, [esp+0x48]
    Push(c, c.eax);  // 0051C241 push eax
    c.ecx = c.esp + 0x3Cu;  // 0051C242 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0051C246 push ecx
    Push(c, 0x54E3B2B6u);  // 0051C247 push 0x54E3B2B6
    Push(c, c.esi);  // 0051C24C push esi
    W32(c.esp + 0x50u, c.edx);  // 0051C24D mov [esp+0x50], edx
    CallAt(c, R32(0x9224C0u), 0x0051C257);  // 0051C251 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0051C257 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 0051C25A lea ecx, [esp+0x18]
    W32(c.esp + 0x9Cu, 0xFFFFFFFFu);  // 0051C25E mov dword ptr [esp+0x9C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0051C26E);  // 0051C269 call 0x0011D640
    Push(c, c.ebp);  // 0051C26E push ebp
    Push(c, c.ecx);  // 0051C26F push ecx
    c.eax = c.esp;  // 0051C270 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0051C272 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0051C276 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0051C27D);  // 0051C278 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0051C27D add esp, 0x08
    goto loc_0051C180;  // 0051C280 jmp 0x0051C180
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004EB620) { decomp::BroLvl_kasserine_pass_EscortEngineersObjectiveDone_Wait_4EB620(ctx); }
DECOMP_FUNC(004EBAF0) { decomp::BroLvl_kasserine_pass_Wait_4EBAF0(ctx); }
DECOMP_FUNC(004EE1A0) { decomp::BroLvl_kasserine_pass_WaitFramesLoop_4EE1A0(ctx); }
DECOMP_FUNC(004F2240) { decomp::BroLvl_kasserine_pass_WaitOnObject_4F2240(ctx); }
DECOMP_FUNC(004F4900) { decomp::BroLvl_kasserine_pass_PlayDialogWithNotify_WaitTill_4F4900(ctx); }
DECOMP_FUNC(004FA830) { decomp::BroLvl_kasserine_pass_HalftrackDeath_RunOn_4FA830(ctx); }
DECOMP_FUNC(004FA950) { decomp::BroLvl_kasserine_pass_JeepDeath_WaitTill_4FA950(ctx); }
DECOMP_FUNC(004FFB30) { decomp::BroLvl_kasserine_pass_RunOn_4FFB30(ctx); }
DECOMP_FUNC(005043A0) { decomp::BroLvl_kasserine_pass_SpawnObryant_WaitNotify_5043A0(ctx); }
DECOMP_FUNC(0050D940) { decomp::BroLvl_kasserine_pass_Wait_50D940(ctx); }
DECOMP_FUNC(005159D0) { decomp::BroLvl_kasserine_pass_Wait_5159D0(ctx); }
DECOMP_FUNC(00516A50) { decomp::BroLvl_kasserine_pass_RunOnLoop_516A50(ctx); }
DECOMP_FUNC(0051C17A) { decomp::BroLvl_kasserine_pass_SetupEvent9Drones_WaitTillLoop_51C17A(ctx); }
