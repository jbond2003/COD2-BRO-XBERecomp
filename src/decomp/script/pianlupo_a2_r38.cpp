// script / PIANLUPO mission section, agent 2 round 38: pianlupo level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_pianlupo_ScrPathNode_GetAngles_ScrPathNode_GetOrigin_PIA_E08L21_HAW_GetUpThere (0060550D): calls the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("PIA_E08L21_HAW_GetUpThere"), the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill
void BroLvl_pianlupo_ScrPathNode_GetAngles_ScrPathNode_GetOrigin_PIA_E08L21_HAW_GetUpThere(X86Context& c) {
    c.ecx = c.ecx;  // 0060550D lea ecx, [ecx]
loc_00605510:
    c.ecx = c.esp + 0x40u;  // 00605510 lea ecx, [esp+0x40]
    Push(c, c.esi);  // 00605514 push esi
    Push(c, c.ecx);  // 00605515 push ecx
    CallAt(c, R32(0x922AC0u), 0x0060551C);  // 00605516 call [0x00922AC0]
    c.edx = R32(c.eax);  // 0060551C mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 0060551E mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 00605522 mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 00605525 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00605529 mov edx, [eax+0x08]
    c.eax = c.esp + 0x54u;  // 0060552C lea eax, [esp+0x54]
    Push(c, c.esi);  // 00605530 push esi
    Push(c, c.eax);  // 00605531 push eax
    W32(c.esp + 0x28u, c.edx);  // 00605532 mov [esp+0x28], edx
    CallAt(c, R32(0x922AB8u), 0x0060553C);  // 00605536 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0060553C mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0060553E mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00605542 mov edx, [eax+0x04]
    c.ecx = R32(0x8C9FC8u);  // 00605545 mov ecx, [0x008C9FC8]
    W32(c.esp + 0x30u, c.edx);  // 0060554B mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 0060554F mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00605552 push ecx
    c.edx = c.esp + 0x24u;  // 00605553 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00605557 push edx
    W32(c.esp + 0x3Cu, c.eax);  // 00605558 mov [esp+0x3C], eax
    c.eax = c.esp + 0x34u;  // 0060555C lea eax, [esp+0x34]
    Push(c, c.eax);  // 00605560 push eax
    Push(c, 0x54E3B2B6u);  // 00605561 push 0x54E3B2B6
    Push(c, c.edi);  // 00605566 push edi
    CallAt(c, R32(0x9224C0u), 0x0060556D);  // 00605567 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0060556D add esp, 0x24
    Push(c, c.ebp);  // 00605570 push ebp
    Push(c, c.ecx);  // 00605571 push ecx
    c.eax = c.esp;  // 00605572 mov eax, esp
    W32(c.esp + 0x88u, c.esp);  // 00605574 mov [esp+0x88], esp
    W32(c.eax, c.edi);  // 0060557B mov [eax], edi
    CallAt(c, 0x0011E570, 0x00605582);  // 0060557D call 0x0011E570
    c.ecx = R32(0x921F04u);  // 00605582 mov ecx, [0x00921F04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x83Cu)));  // 00605588 mov al, byte ptr [ecx+0x83C]
    c.esp = c.esp + 0x8u;  // 0060558E add esp, 0x08
    if (((c.ebx & 0xFF) & (c.eax & 0xFF)) != 0) goto loc_00605510;  // 00605593 jnz 0x00605510
    Push(c, 0x80E080u);  // 00605599 push 0x80E080
    c.ecx = c.esp + 0x84u;  // 0060559E lea ecx, [esp+0x84]
    CallAt(c, 0x0011EB50, 0x006055AA);  // 006055A5 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 006055AA mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 006055B0 mov eax, [edx+0x880]
    Push(c, 0x0u);  // 006055B6 push 0x00
    Push(c, 0x87C3B29Fu);  // 006055B8 push 0x87C3B29F
    c.ecx = c.esp + 0x88u;  // 006055BD lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 006055C4 push ecx
    Push(c, c.eax);  // 006055C5 push eax
    W32(c.esp + 0x88u, 0x0u);  // 006055C6 mov dword ptr [esp+0x88], 0x00
    CallAt(c, R32(0x92220Cu), 0x006055D7);  // 006055D1 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006055D7 add esp, 0x10
    c.ecx = c.esp + 0x80u;  // 006055DA lea ecx, [esp+0x80]
    W32(c.esp + 0x78u, 0xFFFFFFFFu);  // 006055E1 mov dword ptr [esp+0x78], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006055EE);  // 006055E9 call 0x0011D640
    c.edx = c.esp + 0x4Cu;  // 006055EE lea edx, [esp+0x4C]
    Push(c, c.esi);  // 006055F2 push esi
    Push(c, c.edx);  // 006055F3 push edx
    CallAt(c, R32(0x922AC0u), 0x006055FA);  // 006055F4 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 006055FA mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 006055FC mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00605600 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 00605603 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 00605607 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x48u;  // 0060560A lea ecx, [esp+0x48]
    Push(c, c.esi);  // 0060560E push esi
    Push(c, c.ecx);  // 0060560F push ecx
    W32(c.esp + 0x34u, c.eax);  // 00605610 mov [esp+0x34], eax
    CallAt(c, R32(0x922AB8u), 0x0060561A);  // 00605614 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0060561A mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 0060561C mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 00605620 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 00605623 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 00605627 mov edx, [eax+0x08]
    c.eax = R32(0x8C9FBCu);  // 0060562A mov eax, [0x008C9FBC]
    Push(c, c.eax);  // 0060562F push eax
    c.ecx = c.esp + 0x30u;  // 00605630 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00605634 push ecx
    W32(c.esp + 0x30u, c.edx);  // 00605635 mov [esp+0x30], edx
    c.edx = c.esp + 0x28u;  // 00605639 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0060563D push edx
    Push(c, 0x54E3B2B6u);  // 0060563E push 0x54E3B2B6
    Push(c, c.edi);  // 00605643 push edi
    CallAt(c, R32(0x9224C0u), 0x0060564A);  // 00605644 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0060564A add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 0060564D mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00605652 push eax
    Push(c, c.ecx);  // 00605653 push ecx
    c.eax = c.esp;  // 00605654 mov eax, esp
    W32(c.esp + 0x88u, c.esp);  // 00605656 mov [esp+0x88], esp
    W32(c.eax, c.edi);  // 0060565D mov [eax], edi
    CallAt(c, 0x0011E570, 0x00605664);  // 0060565F call 0x0011E570
    c.ebx = 0x54E3B2B6u;  // 00605664 mov ebx, 0x54E3B2B6
loc_00605669:
    c.esp = c.esp + 0x8u;  // 00605669 add esp, 0x08
    c.eax = c.esp + 0x58u;  // 0060566C lea eax, [esp+0x58]
    Push(c, c.esi);  // 00605670 push esi
    Push(c, c.eax);  // 00605671 push eax
    CallAt(c, R32(0x922AC0u), 0x00605678);  // 00605672 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 00605678 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 0060567A mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0060567E mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 00605681 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 00605685 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x6Cu;  // 00605688 lea ecx, [esp+0x6C]
    Push(c, c.esi);  // 0060568C push esi
    Push(c, c.ecx);  // 0060568D push ecx
    W32(c.esp + 0x40u, c.eax);  // 0060568E mov [esp+0x40], eax
    CallAt(c, R32(0x922AB8u), 0x00605698);  // 00605692 call [0x00922AB8]
    c.edx = R32(c.eax);  // 00605698 mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 0060569A mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 0060569E mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 006056A1 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 006056A5 mov edx, [eax+0x08]
    c.eax = R32(0x8C9FC8u);  // 006056A8 mov eax, [0x008C9FC8]
    Push(c, c.eax);  // 006056AD push eax
    c.ecx = c.esp + 0x3Cu;  // 006056AE lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 006056B2 push ecx
    W32(c.esp + 0x54u, c.edx);  // 006056B3 mov [esp+0x54], edx
    c.edx = c.esp + 0x4Cu;  // 006056B7 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 006056BB push edx
    Push(c, 0x54E3B2B6u);  // 006056BC push 0x54E3B2B6
    Push(c, c.edi);  // 006056C1 push edi
    CallAt(c, R32(0x9224C0u), 0x006056C8);  // 006056C2 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006056C8 add esp, 0x24
    Push(c, c.ebx);  // 006056CB push ebx
    Push(c, c.ecx);  // 006056CC push ecx
    c.eax = c.esp;  // 006056CD mov eax, esp
    W32(c.esp + 0x88u, c.esp);  // 006056CF mov [esp+0x88], esp
    W32(c.eax, c.edi);  // 006056D6 mov [eax], edi
    CallAt(c, 0x0011E570, 0x006056DD);  // 006056D8 call 0x0011E570
    goto loc_00605669;  // 006056DD jmp 0x00605669
}

// BroLvl_pianlupo_lupo_VehicleEventThread_Wait_wave_on_the_way (0060B1D0): calls BroLvl_piano_lupo_VehicleEventThread ("wave_on_the_way", "wave2_7c", "stuka"), Scr_Wait, BroLvl_piano_lupo_VehicleEventThread ("wave_on_the_way", "wave2_7d", "stuka"); sets to 1 the byte +0x48 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_lupo_VehicleEventThread_Wait_wave_on_the_way(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0060B1D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0060B1D6 push 0xFFFFFFFF
    Push(c, 0x3538A4u);  // 0060B1D8 push 0x3538A4
    Push(c, c.eax);  // 0060B1DD push eax
    c.eax = R32(0x921F04u);  // 0060B1DE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0060B1E3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0060B1EA sub esp, 0x18
    ua = c.eax;
    Push(c, c.esi);  // 0060B1EF push esi
    if (ua != 0) {  // 0060B1F0 jz 0x0060B1F7
        c.esi = c.eax + 0x4u;  // 0060B1F2 lea esi, [eax+0x04]
        goto loc_0060B1F9;  // 0060B1F5 jmp 0x0060B1F9
    }
    c.esi = 0u;  // 0060B1F7 xor esi, esi
loc_0060B1F9:
    Push(c, c.ecx);  // 0060B1F9 push ecx
    W32(c.esp + 0x8u, c.esp);  // 0060B1FA mov [esp+0x08], esp
    c.eax = c.esp;  // 0060B1FE mov eax, esp
    Push(c, c.ecx);  // 0060B200 push ecx
    c.ecx = c.esp;  // 0060B201 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0060B203 mov [esp+0x0C], esp
    Push(c, 0x80E6CCu);  // 0060B207 push 0x80E6CC
    W32(c.eax, 0x1u);  // 0060B20C mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0060B217);  // 0060B212 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0060B217 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 0060B21C push eax
    Push(c, c.ecx);  // 0060B21D push ecx
    W32(c.esp + 0x18u, c.esp);  // 0060B21E mov [esp+0x18], esp
    c.eax = c.esp;  // 0060B222 mov eax, esp
    Push(c, c.ecx);  // 0060B224 push ecx
    c.ecx = c.esp;  // 0060B225 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0060B227 mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 0060B22B push 0x922E90
    W32(c.esp + 0x3Cu, 0x0u);  // 0060B230 mov dword ptr [esp+0x3C], 0x00
    W32(c.eax, 0x3u);  // 0060B238 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011D5E0, 0x0060B243);  // 0060B23E call 0x0011D5E0
    LoadSS(c, 0, R32(0x83ED78u));  // 0060B243 movss xmm0, dword ptr [0x0083ED78]
    c.eax = 0x1770u;  // 0060B24B mov eax, 0x1770
    Push(c, c.eax);  // 0060B250 push eax
    Push(c, c.ecx);  // 0060B251 push ecx
    W32(c.esp + 0x28u, c.esp);  // 0060B252 mov [esp+0x28], esp
    c.eax = c.esp;  // 0060B256 mov eax, esp
    Push(c, c.ecx);  // 0060B258 push ecx
    c.ecx = c.esp;  // 0060B259 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0060B25B mov [esp+0x2C], esp
    Push(c, 0x80E6C0u);  // 0060B25F push 0x80E6C0
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0060B264 mov byte ptr [esp+0x48], 0x01
    W32(c.eax, c.xmm[0].u[0]);  // 0060B269 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0060B272);  // 0060B26D call 0x0011EB50
    Push(c, c.ecx);  // 0060B272 push ecx
    c.ecx = c.esp;  // 0060B273 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0060B275 mov [esp+0x34], esp
    Push(c, 0x7F4970u);  // 0060B279 push 0x7F4970
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 0060B27E mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011EB50, 0x0060B288);  // 0060B283 call 0x0011EB50
    Push(c, c.ecx);  // 0060B288 push ecx
    c.ecx = R32(c.esi);  // 0060B289 mov ecx, [esi]
    c.eax = c.esp;  // 0060B28B mov eax, esp
    c.edx = c.esp + 0x3Cu;  // 0060B28D lea edx, [esp+0x3C]
    W32(c.esp + 0x38u, c.esp);  // 0060B291 mov [esp+0x38], esp
    Push(c, c.edx);  // 0060B295 push edx
    W32(c.eax, c.ecx);  // 0060B296 mov [eax], ecx
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 0060B298 mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x006397F0, 0x0060B2A5);  // 0060B2A0 call 0x006397F0
    Push(c, 0x40A00000u);  // 0060B2A5 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0060B2AF);  // 0060B2AA call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0060B2AF mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 0060B2B4 add esp, 0x30
    if (c.eax != 0) {  // 0060B2B9 jz 0x0060B2C0
        c.esi = c.eax + 0x4u;  // 0060B2BB lea esi, [eax+0x04]
        goto loc_0060B2C2;  // 0060B2BE jmp 0x0060B2C2
    }
    c.esi = 0u;  // 0060B2C0 xor esi, esi
loc_0060B2C2:
    Push(c, c.ecx);  // 0060B2C2 push ecx
    W32(c.esp + 0x14u, c.esp);  // 0060B2C3 mov [esp+0x14], esp
    c.eax = c.esp;  // 0060B2C7 mov eax, esp
    Push(c, c.ecx);  // 0060B2C9 push ecx
    c.ecx = c.esp;  // 0060B2CA mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0060B2CC mov [esp+0x18], esp
    Push(c, 0x80E6CCu);  // 0060B2D0 push 0x80E6CC
    W32(c.eax, 0x1u);  // 0060B2D5 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0060B2E0);  // 0060B2DB call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0060B2E0 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 0060B2E5 push eax
    Push(c, c.ecx);  // 0060B2E6 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0060B2E7 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0060B2EB mov eax, esp
    Push(c, c.ecx);  // 0060B2ED push ecx
    c.ecx = c.esp;  // 0060B2EE mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0060B2F0 mov [esp+0x20], esp
    Push(c, 0x922E90u);  // 0060B2F4 push 0x922E90
    W32(c.esp + 0x3Cu, 0x3u);  // 0060B2F9 mov dword ptr [esp+0x3C], 0x03
    W32(c.eax, 0x4u);  // 0060B301 mov dword ptr [eax], 0x04
    CallAt(c, 0x0011D5E0, 0x0060B30C);  // 0060B307 call 0x0011D5E0
    LoadSS(c, 0, R32(0x83ED78u));  // 0060B30C movss xmm0, dword ptr [0x0083ED78]
    c.eax = 0x1770u;  // 0060B314 mov eax, 0x1770
    Push(c, c.eax);  // 0060B319 push eax
    Push(c, c.ecx);  // 0060B31A push ecx
    W32(c.esp + 0x24u, c.esp);  // 0060B31B mov [esp+0x24], esp
    c.eax = c.esp;  // 0060B31F mov eax, esp
    Push(c, c.ecx);  // 0060B321 push ecx
    c.ecx = c.esp;  // 0060B322 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0060B324 mov [esp+0x28], esp
    Push(c, 0x80E6B4u);  // 0060B328 push 0x80E6B4
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 0060B32D mov byte ptr [esp+0x48], 0x04
    W32(c.eax, c.xmm[0].u[0]);  // 0060B332 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0060B33B);  // 0060B336 call 0x0011EB50
    Push(c, c.ecx);  // 0060B33B push ecx
    c.ecx = c.esp;  // 0060B33C mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0060B33E mov [esp+0x28], esp
    Push(c, 0x7F4970u);  // 0060B342 push 0x7F4970
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 0060B347 mov byte ptr [esp+0x4C], 0x05
    CallAt(c, 0x0011EB50, 0x0060B351);  // 0060B34C call 0x0011EB50
    Push(c, c.ecx);  // 0060B351 push ecx
    c.ecx = R32(c.esi);  // 0060B352 mov ecx, [esi]
    c.eax = c.esp;  // 0060B354 mov eax, esp
    c.edx = c.esp + 0x40u;  // 0060B356 lea edx, [esp+0x40]
    W32(c.esp + 0x38u, c.esp);  // 0060B35A mov [esp+0x38], esp
    Push(c, c.edx);  // 0060B35E push edx
    W32(c.eax, c.ecx);  // 0060B35F mov [eax], ecx
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 0060B361 mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x006397F0, 0x0060B36E);  // 0060B369 call 0x006397F0
    c.ecx = R32(c.esp + 0x48u);  // 0060B36E mov ecx, [esp+0x48]
    c.esp = c.esp + 0x2Cu;  // 0060B372 add esp, 0x2C
    W32(c.fs_base, c.ecx);  // 0060B375 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0060B37C pop esi
    c.esp = c.esp + 0x24u;  // 0060B37D add esp, 0x24
    return Ret(c);  // 0060B380 ret
}

// BroLvl_pianlupo_FenceKick (0060B920): calls the script interface's GScr_GetEntArray, Scr_HashName ("kick"), Scr_HashName ("animdone"), Scr_WaitTillArgs, the script interface's GScr_PlaySound ("Fence_Kick"), the script interface's GScr_ConnectPaths, the script interface's Ent_RotateYaw, Scr_Wait, the script interface's Ent_RotateYaw, Scr_Wait, the script interface's Ent_RotateYaw, Scr_WaitTill, the script interface's Ent_RotateYaw; in an SEH frame, its script strings released
void BroLvl_pianlupo_FenceKick(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0060B920 push 0xFFFFFFFF
    Push(c, 0x353904u);  // 0060B922 push 0x353904
    c.eax = R32(c.fs_base);  // 0060B927 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060B92D push eax
    W32(c.fs_base, c.esp);  // 0060B92E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0060B935 sub esp, 0x0C
    Push(c, c.esi);  // 0060B938 push esi
    Push(c, c.edi);  // 0060B939 push edi
    Push(c, 0x80E708u);  // 0060B93A push 0x80E708
    c.ecx = c.esp + 0xCu;  // 0060B93F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0060B948);  // 0060B943 call 0x0011EB50
    Push(c, 0x0u);  // 0060B948 push 0x00
    Push(c, 0x0u);  // 0060B94A push 0x00
    Push(c, 0x0u);  // 0060B94C push 0x00
    c.eax = c.esp + 0x14u;  // 0060B94E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0060B952 push 0xD786B4C
    Push(c, c.eax);  // 0060B957 push eax
    W32(c.esp + 0x30u, 0x0u);  // 0060B958 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x0060B966);  // 0060B960 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060B966 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0060B969 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0060B96D mov esi, eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0060B96F mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060B97C);  // 0060B977 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0060B97C mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0060B983 jz 0x0060B98A
        c.eax = c.eax + 0x4u;  // 0060B985 add eax, 0x04
        goto loc_0060B98C;  // 0060B988 jmp 0x0060B98C
    }
    c.eax = 0u;  // 0060B98A xor eax, eax
loc_0060B98C:
    c.eax = R32(c.eax);  // 0060B98C mov eax, [eax]
    c.edi = R32(c.esp + 0x24u);  // 0060B98E mov edi, [esp+0x24]
    if (c.edi != c.eax) {  // 0060B994 jz 0x0060B9EB
        Push(c, c.ecx);  // 0060B996 push ecx
        c.eax = c.esp;  // 0060B997 mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 0060B999 mov [esp+0x0C], esp
        Push(c, c.ecx);  // 0060B99D push ecx
        W32(c.eax, 0x0u);  // 0060B99E mov dword ptr [eax], 0x00
        c.eax = c.esp;  // 0060B9A4 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 0060B9A6 mov [esp+0x10], esp
        c.ecx = c.esp + 0x14u;  // 0060B9AA lea ecx, [esp+0x14]
        Push(c, 0x7FADECu);  // 0060B9AE push 0x7FADEC
        Push(c, c.ecx);  // 0060B9B3 push ecx
        W32(c.eax, 0x0u);  // 0060B9B4 mov dword ptr [eax], 0x00
        CallAt(c, 0x0011D890, 0x0060B9BF);  // 0060B9BA call 0x0011D890
        c.edx = R32(c.eax);  // 0060B9BF mov edx, [eax]
        c.esp = c.esp + 0x8u;  // 0060B9C1 add esp, 0x08
        Push(c, c.edx);  // 0060B9C4 push edx
        c.eax = c.esp + 0x1Cu;  // 0060B9C5 lea eax, [esp+0x1C]
        Push(c, 0x83AEA4u);  // 0060B9C9 push 0x83AEA4
        Push(c, c.eax);  // 0060B9CE push eax
        CallAt(c, 0x0011D890, 0x0060B9D4);  // 0060B9CF call 0x0011D890
        c.ecx = R32(c.eax);  // 0060B9D4 mov ecx, [eax]
        c.esp = c.esp + 0x8u;  // 0060B9D6 add esp, 0x08
        Push(c, c.ecx);  // 0060B9D9 push ecx
        Push(c, c.ecx);  // 0060B9DA push ecx
        c.eax = c.esp;  // 0060B9DB mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0060B9DD mov [esp+0x1C], esp
        W32(c.eax, c.edi);  // 0060B9E1 mov [eax], edi
        CallAt(c, 0x0011E650, 0x0060B9E8);  // 0060B9E3 call 0x0011E650
        c.esp = c.esp + 0x14u;  // 0060B9E8 add esp, 0x14
    }
    Push(c, 0x80E6F0u);  // 0060B9EB push 0x80E6F0
    c.ecx = c.esp + 0x28u;  // 0060B9F0 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0060B9F9);  // 0060B9F4 call 0x0011EB50
    Push(c, 0x0u);  // 0060B9F9 push 0x00
    Push(c, 0x0u);  // 0060B9FB push 0x00
    Push(c, 0x0u);  // 0060B9FD push 0x00
    c.edx = c.esp + 0x30u;  // 0060B9FF lea edx, [esp+0x30]
    Push(c, c.edx);  // 0060BA03 push edx
    Push(c, c.edi);  // 0060BA04 push edi
    W32(c.esp + 0x30u, 0x1u);  // 0060BA05 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221DCu), 0x0060BA13);  // 0060BA0D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0060BA13 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 0060BA16 lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0060BA1A mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060BA27);  // 0060BA22 call 0x0011D640
    Push(c, c.esi);  // 0060BA27 push esi
    CallAt(c, R32(0x922574u), 0x0060BA2E);  // 0060BA28 call [0x00922574]
    Push(c, 0x0u);  // 0060BA2E push 0x00
    Push(c, 0x0u);  // 0060BA30 push 0x00
    Push(c, 0x3F000000u);  // 0060BA32 push 0x3F000000
    Push(c, 0x42F00000u);  // 0060BA37 push 0x42F00000
    Push(c, c.esi);  // 0060BA3C push esi
    CallAt(c, R32(0x9227B0u), 0x0060BA43);  // 0060BA3D call [0x009227B0]
    Push(c, 0x3F000000u);  // 0060BA43 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0060BA4D);  // 0060BA48 call 0x0011E4F0
    Push(c, 0x0u);  // 0060BA4D push 0x00
    Push(c, 0x0u);  // 0060BA4F push 0x00
    Push(c, 0x40400000u);  // 0060BA51 push 0x40400000
    Push(c, 0xC1A00000u);  // 0060BA56 push 0xC1A00000
    Push(c, c.esi);  // 0060BA5B push esi
    CallAt(c, R32(0x9227B0u), 0x0060BA62);  // 0060BA5C call [0x009227B0]
    Push(c, 0x3E99999Au);  // 0060BA62 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x0060BA6C);  // 0060BA67 call 0x0011E4F0
    Push(c, 0x0u);  // 0060BA6C push 0x00
    Push(c, 0x0u);  // 0060BA6E push 0x00
    Push(c, 0x40000000u);  // 0060BA70 push 0x40000000
    Push(c, 0xC1A00000u);  // 0060BA75 push 0xC1A00000
    Push(c, c.esi);  // 0060BA7A push esi
    CallAt(c, R32(0x9227B0u), 0x0060BA81);  // 0060BA7B call [0x009227B0]
    c.eax = R32(0x921F04u);  // 0060BA81 mov eax, [0x00921F04]
    c.esp = c.esp + 0x48u;  // 0060BA86 add esp, 0x48
    if (c.eax != 0) {  // 0060BA8B jz 0x0060BA92
        c.ecx = c.eax + 0x4u;  // 0060BA8D lea ecx, [eax+0x04]
        goto loc_0060BA94;  // 0060BA90 jmp 0x0060BA94
    }
    c.ecx = 0u;  // 0060BA92 xor ecx, ecx
loc_0060BA94:
    c.eax = 0x3982F69Fu;  // 0060BA94 mov eax, 0x3982F69F
    Push(c, c.eax);  // 0060BA99 push eax
    Push(c, c.ecx);  // 0060BA9A push ecx
    c.ecx = R32(c.ecx);  // 0060BA9B mov ecx, [ecx]
    c.eax = c.esp;  // 0060BA9D mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0060BA9F mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0060BAA3 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0060BAAA);  // 0060BAA5 call 0x0011E570
    Push(c, 0x0u);  // 0060BAAA push 0x00
    Push(c, 0x0u);  // 0060BAAC push 0x00
    Push(c, 0x40000000u);  // 0060BAAE push 0x40000000
    Push(c, 0xC2B40000u);  // 0060BAB3 push 0xC2B40000
    Push(c, c.esi);  // 0060BAB8 push esi
    CallAt(c, R32(0x9227B0u), 0x0060BABF);  // 0060BAB9 call [0x009227B0]
    c.ecx = R32(c.esp + 0x30u);  // 0060BABF mov ecx, [esp+0x30]
    c.esp = c.esp + 0x1Cu;  // 0060BAC3 add esp, 0x1C
    c.edi = Pop(c);  // 0060BAC6 pop edi
    W32(c.fs_base, c.ecx);  // 0060BAC7 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0060BACE pop esi
    c.esp = c.esp + 0x18u;  // 0060BACF add esp, 0x18
    return Ret(c);  // 0060BAD2 ret
}

// BroLvl_pianlupo_SpawnPanzerIVModel (00611330): calls the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, Scr_WaitTill, the script interface's Scr_Call2FE3B0ByName, ScrCall_ScrEnt_GetTargetname, BroLvl_piano_lupo_PanzerIVDeath ("PanzerIV"), BroLvl_pianlupo_TigerDeath; in an SEH frame, its script strings released
void BroLvl_pianlupo_SpawnPanzerIVModel(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00611330 push 0xFFFFFFFF
    Push(c, 0x353F44u);  // 00611332 push 0x353F44
    c.eax = R32(c.fs_base);  // 00611337 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061133D push eax
    W32(c.fs_base, c.esp);  // 0061133E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00611345 sub esp, 0x20
    Push(c, c.ebx);  // 00611348 push ebx
    Push(c, c.esi);  // 00611349 push esi
    Push(c, c.edi);  // 0061134A push edi
    Push(c, 0x83AB98u);  // 0061134B push 0x83AB98
    c.ecx = c.esp + 0x10u;  // 00611350 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00611359);  // 00611354 call 0x0011EB50
    c.esi = R32(c.esp + 0x3Cu);  // 00611359 mov esi, [esp+0x3C]
    c.eax = c.esp + 0x20u;  // 0061135D lea eax, [esp+0x20]
    Push(c, c.esi);  // 00611361 push esi
    Push(c, c.eax);  // 00611362 push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 00611363 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x922B20u), 0x00611371);  // 0061136B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00611371 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00611373 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00611377 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 0061137A mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 0061137E mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00611381 push 0x00
    c.ecx = c.esp + 0x20u;  // 00611383 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00611387 push ecx
    c.edx = c.esp + 0x1Cu;  // 00611388 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0061138C push edx
    W32(c.esp + 0x30u, c.eax);  // 0061138D mov [esp+0x30], eax
    CallAt(c, R32(0x9222F0u), 0x00611397);  // 00611391 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00611397 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0061139A lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 0061139E mov edi, eax
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 006113A0 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006113AD);  // 006113A8 call 0x0011D640
    Push(c, c.esi);  // 006113AD push esi
    Push(c, c.edi);  // 006113AE push edi
    CallAt(c, R32(0x9224FCu), 0x006113B5);  // 006113AF call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 006113B5 add esp, 0x08
    c.eax = 0x6730AE8u;  // 006113B8 mov eax, 0x6730AE8
    Push(c, c.eax);  // 006113BD push eax
    Push(c, c.ecx);  // 006113BE push ecx
    c.eax = c.esp;  // 006113BF mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006113C1 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 006113C5 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006113CC);  // 006113C7 call 0x0011E570
    c.eax = R32(0x921F04u);  // 006113CC mov eax, [0x00921F04]
    c.ebx = R32(c.eax + 0x930u);  // 006113D1 mov ebx, [eax+0x930]
    c.esp = c.esp + 0x8u;  // 006113D7 add esp, 0x08
    c.ebx = c.ebx - 1u;  // 006113DA dec ebx
    W32(c.eax + 0x930u, c.ebx);  // 006113DB mov [eax+0x930], ebx
    c.eax = R32(0x921F04u);  // 006113E1 mov eax, [0x00921F04]
    W32(c.eax + 0x860u, R32(c.eax + 0x860u) - 1u);  // 006113E6 dec [eax+0x860]
    c.eax = R32(0x921F04u);  // 006113EC mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x860u);  // 006113F1 mov eax, [eax+0x860]
    if (c.eax > 0x8u) goto loc_0061145D;  // 006113FA jnbe 0x0061145D
    switch (R32(c.eax * 4 + 0x6114E0u)) {  // 006113FC jmp [eax*4+0x6114E0]
    case 0x611403u: goto loc_00611403;
    case 0x61140Cu: goto loc_0061140C;
    case 0x611415u: goto loc_00611415;
    case 0x61141Eu: goto loc_0061141E;
    case 0x611427u: goto loc_00611427;
    case 0x611430u: goto loc_00611430;
    case 0x611439u: goto loc_00611439;
    case 0x611442u: goto loc_00611442;
    case 0x61144Bu: goto loc_0061144B;
    default: return Jump(c, R32(c.eax * 4 + 0x6114E0u));
    }
loc_00611403:
    Push(c, 0x0u);  // 00611403 push 0x00
    Push(c, 0xAE32C268u);  // 00611405 push 0xAE32C268
    goto loc_00611452;  // 0061140A jmp 0x00611452
loc_0061140C:
    Push(c, 0x0u);  // 0061140C push 0x00
    Push(c, 0xAE32C269u);  // 0061140E push 0xAE32C269
    goto loc_00611452;  // 00611413 jmp 0x00611452
loc_00611415:
    Push(c, 0x0u);  // 00611415 push 0x00
    Push(c, 0xAE32C26Au);  // 00611417 push 0xAE32C26A
    goto loc_00611452;  // 0061141C jmp 0x00611452
loc_0061141E:
    Push(c, 0x0u);  // 0061141E push 0x00
    Push(c, 0xAE32C26Bu);  // 00611420 push 0xAE32C26B
    goto loc_00611452;  // 00611425 jmp 0x00611452
loc_00611427:
    Push(c, 0x0u);  // 00611427 push 0x00
    Push(c, 0xAE32C26Cu);  // 00611429 push 0xAE32C26C
    goto loc_00611452;  // 0061142E jmp 0x00611452
loc_00611430:
    Push(c, 0x0u);  // 00611430 push 0x00
    Push(c, 0xAE32C26Du);  // 00611432 push 0xAE32C26D
    goto loc_00611452;  // 00611437 jmp 0x00611452
loc_00611439:
    Push(c, 0x0u);  // 00611439 push 0x00
    Push(c, 0xAE32C26Eu);  // 0061143B push 0xAE32C26E
    goto loc_00611452;  // 00611440 jmp 0x00611452
loc_00611442:
    Push(c, 0x0u);  // 00611442 push 0x00
    Push(c, 0xAE32C26Fu);  // 00611444 push 0xAE32C26F
    goto loc_00611452;  // 00611449 jmp 0x00611452
loc_0061144B:
    Push(c, 0x0u);  // 0061144B push 0x00
    Push(c, 0xAE32C206u);  // 0061144D push 0xAE32C206
loc_00611452:
    Push(c, 0x2u);  // 00611452 push 0x02
    CallAt(c, R32(0x9222C4u), 0x0061145A);  // 00611454 call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 0061145A add esp, 0x0C
loc_0061145D:
    c.ecx = c.esp + 0x10u;  // 0061145D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00611461 push ecx
    c.ecx = c.esp + 0x40u;  // 00611462 lea ecx, [esp+0x40]
    CallAt(c, 0x00119EF0, 0x0061146B);  // 00611466 call 0x00119EF0
    Push(c, 0x7F6638u);  // 0061146B push 0x7F6638
    Push(c, c.eax);  // 00611470 push eax
    W32(c.esp + 0x3Cu, 0x1u);  // 00611471 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D7C0, 0x0061147E);  // 00611479 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0061147E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00611481 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00611485 mov bl, al
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00611487 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00611494);  // 0061148F call 0x0011D640
    ua = (c.ebx & 0xFF);
    Push(c, c.ecx);  // 00611496 push ecx
    c.eax = c.esp;  // 00611497 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00611499 mov [esp+0x40], esp
    Push(c, c.ecx);  // 0061149D push ecx
    W32(c.eax, c.edi);  // 0061149E mov [eax], edi
    c.eax = c.esp;  // 006114A0 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006114A2 mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 006114A6 mov [eax], esi
    if (ua != 0) {  // 006114A8 jz 0x006114C4
        CallAt(c, 0x00605990, 0x006114AF);  // 006114AA call 0x00605990
        c.esp = c.esp + 0x8u;  // 006114AF add esp, 0x08
        c.ecx = R32(c.esp + 0x2Cu);  // 006114B2 mov ecx, [esp+0x2C]
        W32(c.fs_base, c.ecx);  // 006114B6 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 006114BD pop edi
        c.esi = Pop(c);  // 006114BE pop esi
        c.ebx = Pop(c);  // 006114BF pop ebx
        c.esp = c.esp + 0x2Cu;  // 006114C0 add esp, 0x2C
        return Ret(c);  // 006114C3 ret
    }
    CallAt(c, 0x00605AE0, 0x006114C9);  // 006114C4 call 0x00605AE0
    c.ecx = R32(c.esp + 0x34u);  // 006114C9 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 006114CD add esp, 0x08
    c.edi = Pop(c);  // 006114D0 pop edi
    c.esi = Pop(c);  // 006114D1 pop esi
    W32(c.fs_base, c.ecx);  // 006114D2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006114D9 pop ebx
    c.esp = c.esp + 0x2Cu;  // 006114DA add esp, 0x2C
    return Ret(c);  // 006114DD ret
}

// BroLvl_pianlupo_Event5RuinsWave2Trigger (00613800): calls Scr_EndOnString ("stop_wave2"), Scr_WaitTill, Scr_HashName ("got past wave 1"), the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("ev5_ruins_spawn_trig2"), the script interface's Ent_UseBy, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_7e4, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x40800000, 0x461C4000); in an SEH frame, its script strings released
void BroLvl_pianlupo_Event5RuinsWave2Trigger(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00613800 push 0xFFFFFFFF
    Push(c, 0x3540C8u);  // 00613802 push 0x3540C8
    c.eax = R32(c.fs_base);  // 00613807 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061380D push eax
    W32(c.fs_base, c.esp);  // 0061380E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00613815 push ecx
    c.eax = R32(0x921F04u);  // 00613816 mov eax, [0x00921F04]
    ua = c.eax;
    Push(c, c.esi);  // 0061381D push esi
    Push(c, c.edi);  // 0061381E push edi
    if (ua != 0) {  // 0061381F jz 0x00613826
        c.ecx = c.eax + 0x4u;  // 00613821 lea ecx, [eax+0x04]
        goto loc_00613828;  // 00613824 jmp 0x00613828
    }
    c.ecx = 0u;  // 00613826 xor ecx, ecx
loc_00613828:
    Push(c, 0x80F14Cu);  // 00613828 push 0x80F14C
    Push(c, c.ecx);  // 0061382D push ecx
    c.ecx = R32(c.ecx);  // 0061382E mov ecx, [ecx]
    c.eax = c.esp;  // 00613830 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00613832 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00613836 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x0061383D);  // 00613838 call 0x0011D930
    c.edx = R32(c.esp + 0x24u);  // 0061383D mov edx, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 00613841 add esp, 0x08
    c.eax = 0x6730AE8u;  // 00613844 mov eax, 0x6730AE8
    Push(c, c.eax);  // 00613849 push eax
    Push(c, c.ecx);  // 0061384A push ecx
    c.eax = c.esp;  // 0061384B mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0061384D mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00613851 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00613858);  // 00613853 call 0x0011E570
    c.eax = R32(0x921F04u);  // 00613858 mov eax, [0x00921F04]
    c.edi = R32(c.eax + 0x938u);  // 0061385D mov edi, [eax+0x938]
    c.esp = c.esp + 0x8u;  // 00613863 add esp, 0x08
    c.edi = c.edi + 1u;  // 00613866 inc edi
    W32(c.eax + 0x938u, c.edi);  // 00613867 mov [eax+0x938], edi
    c.eax = R32(0x921F04u);  // 0061386D mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x938u);  // 00613872 mov ecx, [eax+0x938]
    c.edx = 0u;  // 00613878 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(0x4u)) ? 1u : 0u);  // 0061387D setnle dl
    c.ecx = c.edx;  // 00613880 mov ecx, edx
    if (c.ecx != 0) {  // 00613884 jz 0x00613910
        c.esi = c.eax + 0x4u;  // 0061388A lea esi, [eax+0x04]
        c.eax = c.esp + 0x1Cu;  // 0061388D lea eax, [esp+0x1C]
        Push(c, 0x80EBB0u);  // 00613891 push 0x80EBB0
        Push(c, c.eax);  // 00613896 push eax
        CallAt(c, 0x0011D890, 0x0061389C);  // 00613897 call 0x0011D890
        c.eax = R32(c.eax);  // 0061389C mov eax, [eax]
        c.esi = R32(c.esi);  // 0061389E mov esi, [esi]
        Push(c, c.eax);  // 006138A0 push eax
        Push(c, c.esi);  // 006138A1 push esi
        CallAt(c, R32(0x9221A4u), 0x006138A8);  // 006138A2 call [0x009221A4]
        c.esp = c.esp + 0x10u;  // 006138A8 add esp, 0x10
        Push(c, 0x80F134u);  // 006138AB push 0x80F134
        c.ecx = c.esp + 0x20u;  // 006138B0 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x006138B9);  // 006138B4 call 0x0011EB50
        Push(c, 0x0u);  // 006138B9 push 0x00
        Push(c, 0x0u);  // 006138BB push 0x00
        Push(c, 0x0u);  // 006138BD push 0x00
        c.ecx = c.esp + 0x28u;  // 006138BF lea ecx, [esp+0x28]
        Push(c, 0xD786B4Cu);  // 006138C3 push 0xD786B4C
        Push(c, c.ecx);  // 006138C8 push ecx
        W32(c.esp + 0x28u, 0x0u);  // 006138C9 mov dword ptr [esp+0x28], 0x00
        CallAt(c, R32(0x9221C4u), 0x006138D7);  // 006138D1 call [0x009221C4]
        c.edx = R32(0x921F04u);  // 006138D7 mov edx, [0x00921F04]
        c.ecx = R32(c.edx + 0x7F8u);  // 006138DD mov ecx, [edx+0x7F8]
        Push(c, c.ecx);  // 006138E3 push ecx
        Push(c, c.eax);  // 006138E4 push eax
        CallAt(c, R32(0x92252Cu), 0x006138EB);  // 006138E5 call [0x0092252C]
        c.esp = c.esp + 0x1Cu;  // 006138EB add esp, 0x1C
        c.ecx = c.esp + 0x1Cu;  // 006138EE lea ecx, [esp+0x1C]
        W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006138F2 mov dword ptr [esp+0x14], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x006138FF);  // 006138FA call 0x0011D640
        c.ecx = R32(c.esp + 0xCu);  // 006138FF mov ecx, [esp+0x0C]
        W32(c.fs_base, c.ecx);  // 00613903 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0061390A pop edi
        c.esi = Pop(c);  // 0061390B pop esi
        c.esp = c.esp + 0x10u;  // 0061390C add esp, 0x10
        return Ret(c);  // 0061390F ret
    }
    c.edi = R32(c.esp + 0x20u);  // 00613910 mov edi, [esp+0x20]
    Push(c, 0x0u);  // 00613914 push 0x00
    Push(c, c.edi);  // 00613916 push edi
    CallAt(c, R32(0x922520u), 0x0061391D);  // 00613917 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0061391D add esp, 0x08
    Push(c, 0x7F6000u);  // 00613920 push 0x7F6000
    Push(c, c.ecx);  // 00613925 push ecx
    c.esi = c.eax;  // 00613926 mov esi, eax
    c.eax = c.esp;  // 00613928 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0061392A mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0061392E mov [eax], esi
    CallAt(c, 0x0011E750, 0x00613935);  // 00613930 call 0x0011E750
    Push(c, 0x40800000u);  // 00613935 push 0x40800000
    Push(c, c.esi);  // 0061393A push esi
    CallAt(c, R32(0x922DF4u), 0x00613941);  // 0061393B call [0x00922DF4]
    Push(c, 0x461C4000u);  // 00613941 push 0x461C4000
    Push(c, c.esi);  // 00613946 push esi
    CallAt(c, R32(0x922D0Cu), 0x0061394D);  // 00613947 call [0x00922D0C]
    Push(c, 0x10u);  // 0061394D push 0x10
    CallAt(c, R32(0x922928u), 0x00613955);  // 0061394F call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00613955 add esp, 0x1C
    if (c.eax != 0) {  // 0061395A jz 0x00613971
        W32(c.eax, 0x7F4A28u);  // 0061395C mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x613800u);  // 00613962 mov dword ptr [eax+0x04], 0x613800
        W32(c.eax + 0x8u, c.esi);  // 00613969 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0061396C mov [eax+0x0C], edi
        goto loc_00613973;  // 0061396F jmp 0x00613973
    }
    c.eax = 0u;  // 00613971 xor eax, eax
loc_00613973:
    Push(c, 0x0u);  // 00613973 push 0x00
    Push(c, c.eax);  // 00613975 push eax
    Push(c, c.esi);  // 00613976 push esi
    Push(c, 0x0u);  // 00613977 push 0x00
    Push(c, 0x0u);  // 00613979 push 0x00
    Push(c, 0x0u);  // 0061397B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00613983);  // 0061397D call [0x0092216C]
    c.ecx = R32(c.esp + 0x24u);  // 00613983 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 00613987 add esp, 0x18
    c.edi = Pop(c);  // 0061398A pop edi
    W32(c.fs_base, c.ecx);  // 0061398B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00613992 pop esi
    c.esp = c.esp + 0x10u;  // 00613993 add esp, 0x10
    return Ret(c);  // 00613996 ret
}

// BroLvl_pianlupo_WaitTill_RandomInt (00618DD0): calls Scr_WaitTill, the script interface's Scr_RandomInt, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, ScrCall_ScrEnt_GetAngles (3 times), ScrCall_ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_StartThreadFunctor1, PtrArray_RemoveValue; threads of BroScr_DroneDeleteLater
void BroLvl_pianlupo_WaitTill_RandomInt(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 00618DD0 sub esp, 0x30
    Push(c, c.ebx);  // 00618DD3 push ebx
    Push(c, c.esi);  // 00618DD4 push esi
    c.esi = R32(c.esp + 0x3Cu);  // 00618DD5 mov esi, [esp+0x3C]
    Push(c, c.edi);  // 00618DD9 push edi
    c.eax = 0x8BE19C23u;  // 00618DDA mov eax, 0x8BE19C23
    Push(c, c.eax);  // 00618DDF push eax
    Push(c, c.ecx);  // 00618DE0 push ecx
    c.eax = c.esp;  // 00618DE1 mov eax, esp
    W32(c.eax, c.esi);  // 00618DE3 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00618DEA);  // 00618DE5 call 0x0011E570
    Push(c, 0x5u);  // 00618DEA push 0x05
    CallAt(c, R32(0x92222Cu), 0x00618DF2);  // 00618DEC call [0x0092222C]
    c.esp = c.esp + 0xCu;  // 00618DF2 add esp, 0x0C
    if (c.eax != 0) goto loc_00618E5D;  // 00618DF7 jnz 0x00618E5D
    c.eax = c.esp + 0x24u;  // 00618DF9 lea eax, [esp+0x24]
    Push(c, c.esi);  // 00618DFD push esi
    Push(c, c.eax);  // 00618DFE push eax
    CallAt(c, R32(0x922BA0u), 0x00618E05);  // 00618DFF call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00618E05 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 00618E07 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 00618E0B mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 00618E0E mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 00618E12 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 00618E15 lea ecx, [esp+0x38]
    Push(c, c.esi);  // 00618E19 push esi
    Push(c, c.ecx);  // 00618E1A push ecx
    W32(c.esp + 0x24u, c.eax);  // 00618E1B mov [esp+0x24], eax
    CallAt(c, R32(0x922B20u), 0x00618E25);  // 00618E1F call [0x00922B20]
    c.edx = R32(c.eax);  // 00618E25 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 00618E27 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 00618E2B mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 00618E2E mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00618E32 mov edx, [eax+0x08]
    c.eax = R32(0x8CA07Cu);  // 00618E35 mov eax, [0x008CA07C]
    W32(c.esp + 0x30u, c.edx);  // 00618E3A mov [esp+0x30], edx
    c.ecx = c.esp + 0x1Cu;  // 00618E3E lea ecx, [esp+0x1C]
    c.edx = c.esp + 0x28u;  // 00618E42 lea edx, [esp+0x28]
loc_00618E46:
    Push(c, c.eax);  // 00618E46 push eax
    Push(c, c.ecx);  // 00618E47 push ecx
    Push(c, c.edx);  // 00618E48 push edx
    Push(c, 0x54E3B2B6u);  // 00618E49 push 0x54E3B2B6
    Push(c, c.esi);  // 00618E4E push esi
    CallAt(c, R32(0x9224C0u), 0x00618E55);  // 00618E4F call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00618E55 add esp, 0x24
    goto loc_00618F2E;  // 00618E58 jmp 0x00618F2E
loc_00618E5D:
    if (c.eax == 0x1u) {  // 00618E60 jnz 0x00618EB1
        c.eax = c.esp + 0x30u;  // 00618E62 lea eax, [esp+0x30]
        Push(c, c.esi);  // 00618E66 push esi
        Push(c, c.eax);  // 00618E67 push eax
        CallAt(c, R32(0x922BA0u), 0x00618E6E);  // 00618E68 call [0x00922BA0]
        c.ecx = R32(c.eax);  // 00618E6E mov ecx, [eax]
        W32(c.esp + 0x20u, c.ecx);  // 00618E70 mov [esp+0x20], ecx
        c.edx = R32(c.eax + 0x4u);  // 00618E74 mov edx, [eax+0x04]
        W32(c.esp + 0x24u, c.edx);  // 00618E77 mov [esp+0x24], edx
        c.eax = R32(c.eax + 0x8u);  // 00618E7B mov eax, [eax+0x08]
        c.ecx = c.esp + 0x2Cu;  // 00618E7E lea ecx, [esp+0x2C]
        Push(c, c.esi);  // 00618E82 push esi
        Push(c, c.ecx);  // 00618E83 push ecx
        W32(c.esp + 0x30u, c.eax);  // 00618E84 mov [esp+0x30], eax
        CallAt(c, R32(0x922B20u), 0x00618E8E);  // 00618E88 call [0x00922B20]
        c.edx = R32(c.eax);  // 00618E8E mov edx, [eax]
        W32(c.esp + 0x1Cu, c.edx);  // 00618E90 mov [esp+0x1C], edx
        c.ecx = R32(c.eax + 0x4u);  // 00618E94 mov ecx, [eax+0x04]
        W32(c.esp + 0x20u, c.ecx);  // 00618E97 mov [esp+0x20], ecx
        c.edx = R32(c.eax + 0x8u);  // 00618E9B mov edx, [eax+0x08]
        c.eax = R32(0x8CA0E8u);  // 00618E9E mov eax, [0x008CA0E8]
        W32(c.esp + 0x24u, c.edx);  // 00618EA3 mov [esp+0x24], edx
        c.ecx = c.esp + 0x28u;  // 00618EA7 lea ecx, [esp+0x28]
        c.edx = c.esp + 0x1Cu;  // 00618EAB lea edx, [esp+0x1C]
        goto loc_00618E46;  // 00618EAF jmp 0x00618E46
    }
    if (c.eax == 0x2u) {  // 00618EB4 jnz 0x00618ED1
        c.edi = R32(0x8CA0DCu);  // 00618EB6 mov edi, [0x008CA0DC]
        c.eax = c.esp + 0x30u;  // 00618EBC lea eax, [esp+0x30]
        Push(c, c.eax);  // 00618EC0 push eax
        c.ecx = c.esp + 0x44u;  // 00618EC1 lea ecx, [esp+0x44]
        CallAt(c, 0x00119FF0, 0x00618ECA);  // 00618EC5 call 0x00119FF0
        c.ecx = c.esp + 0x24u;  // 00618ECA lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 00618ECE push ecx
        goto loc_00618F11;  // 00618ECF jmp 0x00618F11
    }
    if (c.eax == 0x3u) {  // 00618ED4 jnz 0x00618EF3
        c.edi = R32(0x8CA0F4u);  // 00618ED6 mov edi, [0x008CA0F4]
        c.edx = c.esp + 0x30u;  // 00618EDC lea edx, [esp+0x30]
        Push(c, c.edx);  // 00618EE0 push edx
        c.ecx = c.esp + 0x44u;  // 00618EE1 lea ecx, [esp+0x44]
        CallAt(c, 0x00119FF0, 0x00618EEA);  // 00618EE5 call 0x00119FF0
        c.ebx = c.eax;  // 00618EEA mov ebx, eax
        c.eax = c.esp + 0x24u;  // 00618EEC lea eax, [esp+0x24]
        Push(c, c.eax);  // 00618EF0 push eax
        goto loc_00618F13;  // 00618EF1 jmp 0x00618F13
    }
    if (c.eax != 0x4u) goto loc_00618F2E;  // 00618EF6 jnz 0x00618F2E
    c.edi = R32(0x8CA100u);  // 00618EF8 mov edi, [0x008CA100]
    c.ecx = c.esp + 0x30u;  // 00618EFE lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00618F02 push ecx
    c.ecx = c.esp + 0x44u;  // 00618F03 lea ecx, [esp+0x44]
    CallAt(c, 0x00119FF0, 0x00618F0C);  // 00618F07 call 0x00119FF0
    c.edx = c.esp + 0x24u;  // 00618F0C lea edx, [esp+0x24]
    Push(c, c.edx);  // 00618F10 push edx
loc_00618F11:
    c.ebx = c.eax;  // 00618F11 mov ebx, eax
loc_00618F13:
    c.ecx = c.esp + 0x44u;  // 00618F13 lea ecx, [esp+0x44]
    CallAt(c, 0x00119DA0, 0x00618F1C);  // 00618F17 call 0x00119DA0
    Push(c, c.edi);  // 00618F1C push edi
    Push(c, c.ebx);  // 00618F1D push ebx
    Push(c, c.eax);  // 00618F1E push eax
    Push(c, 0x54E3B2B6u);  // 00618F1F push 0x54E3B2B6
    Push(c, c.esi);  // 00618F24 push esi
    CallAt(c, R32(0x9224C0u), 0x00618F2B);  // 00618F25 call [0x009224C0]
    c.esp = c.esp + 0x14u;  // 00618F2B add esp, 0x14
loc_00618F2E:
    Push(c, c.ecx);  // 00618F2E push ecx
    c.eax = c.esp;  // 00618F2F mov eax, esp
    Push(c, 0x1250A0u);  // 00618F31 push 0x1250A0
    Push(c, 0x0u);  // 00618F36 push 0x00
    Push(c, 0x0u);  // 00618F38 push 0x00
    Push(c, 0x0u);  // 00618F3A push 0x00
    Push(c, 0x0u);  // 00618F3C push 0x00
    W32(c.eax, c.esi);  // 00618F3E mov [eax], esi
    CallAt(c, 0x0011A910, 0x00618F45);  // 00618F40 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 00618F45 add esp, 0x14
    c.eax = c.esp;  // 00618F48 mov eax, esp
    W32(c.eax, c.esi);  // 00618F4A mov [eax], esi
    c.eax = R32(0x921F04u);  // 00618F4C mov eax, [0x00921F04]
    c.eax = c.eax + 0x968u;  // 00618F51 add eax, 0x968
    Push(c, c.eax);  // 00618F56 push eax
    CallAt(c, 0x0019BA60, 0x00618F5C);  // 00618F57 call 0x0019BA60
    c.esp = c.esp + 0x8u;  // 00618F5C add esp, 0x08
    c.edi = Pop(c);  // 00618F5F pop edi
    c.esi = Pop(c);  // 00618F60 pop esi
    c.ebx = Pop(c);  // 00618F61 pop ebx
    c.esp = c.esp + 0x30u;  // 00618F62 add esp, 0x30
    return Ret(c);  // 00618F65 ret
}

// BroLvl_pianlupo_DynArray_Resize_GetOrigin_PIA_E03L04_HAW_EveryoneOk (0061E54D): calls DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, the script interface's Scr_RandomFloatRange, Scr_Wait (2 times), the script interface's GScr_PlaySoundWithNotify ("PIA_E03L04_HAW_EveryoneOk"), Scr_Free; in an SEH frame, its script strings released
void BroLvl_pianlupo_DynArray_Resize_GetOrigin_PIA_E03L04_HAW_EveryoneOk(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0061E54D lea ecx, [ecx]
loc_0061E550:
    c.ebp = c.esi - 0x1u;  // 0061E550 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0061E555 jnb 0x0061E560
        c.edx = R32(c.esp + 0x14u);  // 0061E557 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 0061E55B lea eax, [edi+edx*1]
        goto loc_0061E575;  // 0061E55E jmp 0x0061E575
    }
    c.eax = c.esi + 0x3u;  // 0061E560 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0061E563 push eax
    Push(c, c.esi);  // 0061E564 push esi
    c.ecx = c.esp + 0x1Cu;  // 0061E565 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0061E56E);  // 0061E569 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 0061E56E mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 0061E572 lea eax, [edi+ecx*1]
loc_0061E575:
    c.edx = R32(c.eax);  // 0061E575 mov edx, [eax]
    Push(c, c.edx);  // 0061E577 push edx
    c.eax = c.esp + 0x30u;  // 0061E578 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0061E57C push eax
    CallAt(c, R32(0x922B20u), 0x0061E583);  // 0061E57D call [0x00922B20]
    c.ecx = R32(c.eax);  // 0061E583 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0061E585 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0061E589 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0061E58C mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0061E590 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.eax);  // 0061E593 mov [esp+0x30], eax
    c.eax = R32(c.esp + 0x24u);  // 0061E597 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0061E59B add esp, 0x08
    if (c.ebp < c.eax) {  // 0061E5A0 jnb 0x0061E5AB
        c.ecx = R32(c.esp + 0x14u);  // 0061E5A2 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 0061E5A6 lea eax, [edi+ecx*1]
        goto loc_0061E5BF;  // 0061E5A9 jmp 0x0061E5BF
    }
    c.edx = c.esi + 0x3u;  // 0061E5AB lea edx, [esi+0x03]
    Push(c, c.edx);  // 0061E5AE push edx
    Push(c, c.esi);  // 0061E5AF push esi
    c.ecx = c.esp + 0x1Cu;  // 0061E5B0 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0061E5B9);  // 0061E5B4 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 0061E5B9 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 0061E5BD add eax, edi
loc_0061E5BF:
    c.ecx = R32(c.eax);  // 0061E5BF mov ecx, [eax]
    Push(c, c.ecx);  // 0061E5C1 push ecx
    CallAt(c, R32(0x922B90u), 0x0061E5C8);  // 0061E5C2 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 0061E5C8 add eax, 0x32
    W32(c.esp + 0x14u, c.eax);  // 0061E5CB mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x20u);  // 0061E5CF mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0061E5D3 add esp, 0x04
    if (c.ebp < c.eax) {  // 0061E5D8 jnb 0x0061E5E3
        c.edx = R32(c.esp + 0x14u);  // 0061E5DA mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 0061E5DE lea eax, [edi+edx*1]
        goto loc_0061E5F8;  // 0061E5E1 jmp 0x0061E5F8
    }
    c.eax = c.esi + 0x3u;  // 0061E5E3 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0061E5E6 push eax
    Push(c, c.esi);  // 0061E5E7 push esi
    c.ecx = c.esp + 0x1Cu;  // 0061E5E8 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0061E5F1);  // 0061E5EC call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 0061E5F1 mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 0061E5F5 lea eax, [edi+ecx*1]
loc_0061E5F8:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0061E5F8 fild [esp+0x10]
    c.eax = R32(c.eax);  // 0061E5FC mov eax, [eax]
    c.edx = c.esp + 0x20u;  // 0061E5FE lea edx, [esp+0x20]
    Push(c, c.edx);  // 0061E602 push edx
    FstpF(c, c.esp + 0x14u);  // 0061E603 fstp [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 0061E607 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 0061E60B push ecx
    Push(c, c.eax);  // 0061E60C push eax
    CallAt(c, R32(0x922558u), 0x0061E613);  // 0061E60D call [0x00922558]
    Push(c, 0x3FC00000u);  // 0061E613 push 0x3FC00000
    Push(c, 0x3DCCCCCDu);  // 0061E618 push 0x3DCCCCCD
    CallAt(c, R32(0x922238u), 0x0061E623);  // 0061E61D call [0x00922238]
    FstpF(c, c.esp + 0x10u);  // 0061E623 fstp [esp+0x10]
    c.esp = c.esp + 0x10u;  // 0061E627 add esp, 0x10
    CallAt(c, 0x0011E4F0, 0x0061E62F);  // 0061E62A call 0x0011E4F0
    c.ecx = R32(c.esp + 0x20u);  // 0061E62F mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0061E633 add esp, 0x04
    c.esi = c.esi + 1u;  // 0061E636 inc esi
    c.eax = 0u;  // 0061E637 xor eax, eax
    c.edi = c.edi + 0x4u;  // 0061E639 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0061E63C lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0061E641 setl al
    if (c.eax != c.ebx) goto loc_0061E550;  // 0061E646 jnz 0x0061E550
    c.edi = Pop(c);  // 0061E64C pop edi
    c.esi = Pop(c);  // 0061E64D pop esi
    c.ebp = Pop(c);  // 0061E64E pop ebp
    Push(c, 0x3F800000u);  // 0061E64F push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0061E659);  // 0061E654 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0061E659 add esp, 0x04
    Push(c, 0x8101E8u);  // 0061E65C push 0x8101E8
    c.ecx = c.esp + 0x8u;  // 0061E661 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0061E66A);  // 0061E665 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0061E66A mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 0061E66F mov eax, [eax+0x880]
    Push(c, c.ebx);  // 0061E675 push ebx
    Push(c, 0x87C3B29Fu);  // 0061E676 push 0x87C3B29F
    c.ecx = c.esp + 0xCu;  // 0061E67B lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0061E67F push ecx
    Push(c, c.eax);  // 0061E680 push eax
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 0061E681 mov byte ptr [esp+0x44], 0x02
    CallAt(c, R32(0x92220Cu), 0x0061E68C);  // 0061E686 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0061E68C add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0061E68F lea ecx, [esp+0x04]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 0061E693 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x0061E69C);  // 0061E697 call 0x0011D640
    c.eax = R32(c.esp + 0x8u);  // 0061E69C mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0061E6A2 mov dword ptr [esp+0x34], 0xFFFFFFFF
    c.ebx = Pop(c);  // 0061E6AA pop ebx
    if (ua != ub) {  // 0061E6AB jz 0x0061E6B6
        Push(c, c.eax);  // 0061E6AD push eax
        CallAt(c, 0x002F5E10, 0x0061E6B3);  // 0061E6AE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0061E6B3 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 0061E6B6 mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 0061E6BA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 0061E6C1 add esp, 0x34
    return Ret(c);  // 0061E6C4 ret
}

// BroLvl_pianlupo_Event5HillDrones (0061F700): calls the script interface's ScrEnt_GetOrigin, Scr_Wait, the script interface's ScrEnt_GetOrigin, BroScr_NotifyEntsByTargetname ("ev5_hilldrones1"), BroScr_NotifyEntsByTargetname ("ev5_hilldrones2"), Scr_GetEntArray ("drone"), DynArray_Resize, the script interface's GScr_Delete, Scr_Free; sets to 1 the byte +0x4C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_Event5HillDrones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 0061F700 push 0xFFFFFFFF
    Push(c, 0x354CECu);  // 0061F702 push 0x354CEC
    c.eax = R32(c.fs_base);  // 0061F707 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061F70D push eax
    W32(c.fs_base, c.esp);  // 0061F70E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0061F715 sub esp, 0x2C
    c.eax = R32(0x921F18u);  // 0061F718 mov eax, [0x00921F18]
    Push(c, c.ebx);  // 0061F71D push ebx
    Push(c, c.esi);  // 0061F71E push esi
    Push(c, c.eax);  // 0061F71F push eax
    c.ecx = c.esp + 0x2Cu;  // 0061F720 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0061F724 push ecx
    CallAt(c, R32(0x922B20u), 0x0061F72B);  // 0061F725 call [0x00922B20]
    c.edx = R32(c.eax);  // 0061F72B mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0061F72D mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0061F730 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 0061F734 mov edx, [eax+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 0061F737 mov [esp+0x28], ecx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0061F73B movss xmm0, dword ptr [esp+0x28]
    c.esp = c.esp + 0x8u;  // 0061F741 add esp, 0x08
    fa = c.xmm[0].f[0]; fb = F(0x810368u);
    W32(c.esp + 0x24u, c.edx);  // 0061F74B mov [esp+0x24], edx
    if (fa > fb) goto loc_0061F792;  // 0061F74F jnbe 0x0061F792
loc_0061F751:
    Push(c, 0x3F800000u);  // 0061F751 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0061F75B);  // 0061F756 call 0x0011E4F0
    c.eax = R32(0x921F18u);  // 0061F75B mov eax, [0x00921F18]
    Push(c, c.eax);  // 0061F760 push eax
    c.ecx = c.esp + 0x30u;  // 0061F761 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0061F765 push ecx
    CallAt(c, R32(0x922B20u), 0x0061F76C);  // 0061F766 call [0x00922B20]
    c.edx = R32(c.eax);  // 0061F76C mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0061F76E mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0061F771 mov [esp+0x28], edx
    c.edx = R32(c.eax + 0x8u);  // 0061F775 mov edx, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 0061F778 mov [esp+0x2C], ecx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0061F77C movss xmm0, dword ptr [esp+0x2C]
    c.esp = c.esp + 0xCu;  // 0061F782 add esp, 0x0C
    fa = c.xmm[0].f[0]; fb = F(0x810368u);
    W32(c.esp + 0x24u, c.edx);  // 0061F78C mov [esp+0x24], edx
    if (!(fa > fb)) goto loc_0061F751;  // 0061F790 jbe 0x0061F751
loc_0061F792:
    c.eax = R32(0x921F04u);  // 0061F792 mov eax, [0x00921F04]
    c.ebx = 0u;  // 0061F797 xor ebx, ebx
    if (c.eax != c.ebx) {  // 0061F79B jz 0x0061F7A2
        c.esi = c.eax + 0x4u;  // 0061F79D lea esi, [eax+0x04]
        goto loc_0061F7A4;  // 0061F7A0 jmp 0x0061F7A4
    }
    c.esi = 0u;  // 0061F7A2 xor esi, esi
loc_0061F7A4:
    Push(c, c.ecx);  // 0061F7A4 push ecx
    c.ecx = c.esp;  // 0061F7A5 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0061F7A7 mov [esp+0x10], esp
    Push(c, 0x810358u);  // 0061F7AB push 0x810358
    CallAt(c, 0x0011EB50, 0x0061F7B5);  // 0061F7B0 call 0x0011EB50
    Push(c, c.ecx);  // 0061F7B5 push ecx
    c.ecx = R32(c.esi);  // 0061F7B6 mov ecx, [esi]
    c.eax = c.esp;  // 0061F7B8 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0061F7BA mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0061F7BE mov [eax], ecx
    CallAt(c, 0x00135ED0, 0x0061F7C5);  // 0061F7C0 call 0x00135ED0
    c.eax = R32(0x921F04u);  // 0061F7C5 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0061F7CA add esp, 0x08
    if (c.eax != c.ebx) {  // 0061F7CF jz 0x0061F7D6
        c.esi = c.eax + 0x4u;  // 0061F7D1 lea esi, [eax+0x04]
        goto loc_0061F7D8;  // 0061F7D4 jmp 0x0061F7D8
    }
    c.esi = 0u;  // 0061F7D6 xor esi, esi
loc_0061F7D8:
    Push(c, c.ecx);  // 0061F7D8 push ecx
    c.ecx = c.esp;  // 0061F7D9 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0061F7DB mov [esp+0x10], esp
    Push(c, 0x810348u);  // 0061F7DF push 0x810348
    CallAt(c, 0x0011EB50, 0x0061F7E9);  // 0061F7E4 call 0x0011EB50
    c.edx = R32(c.esi);  // 0061F7E9 mov edx, [esi]
    Push(c, c.ecx);  // 0061F7EB push ecx
    c.eax = c.esp;  // 0061F7EC mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0061F7EE mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0061F7F2 mov [eax], edx
    CallAt(c, 0x00135ED0, 0x0061F7F9);  // 0061F7F4 call 0x00135ED0
    c.esp = c.esp + 0x8u;  // 0061F7F9 add esp, 0x08
    W32(c.esp + 0x10u, c.ebx);  // 0061F7FC mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0061F800 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 0061F804 mov [esp+0x18], ebx
    Push(c, 0x810340u);  // 0061F808 push 0x810340
    c.ecx = c.esp + 0xCu;  // 0061F80D lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.ebx);  // 0061F811 mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x0061F81A);  // 0061F815 call 0x0011EB50
    Push(c, c.ebx);  // 0061F81A push ebx
    c.edx = c.esp + 0x14u;  // 0061F81B lea edx, [esp+0x14]
    Push(c, c.edx);  // 0061F81F push edx
    c.ecx = 0x2D36ED4Eu;  // 0061F820 mov ecx, 0x2D36ED4E
    Push(c, c.ecx);  // 0061F825 push ecx
    Push(c, c.eax);  // 0061F826 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0061F827 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011F5D0, 0x0061F831);  // 0061F82C call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0061F831 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0061F834 lea ecx, [esp+0x08]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0061F838 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x0061F841);  // 0061F83C call 0x0011D640
    c.eax = R32(c.esp + 0x18u);  // 0061F841 mov eax, [esp+0x18]
    c.ecx = 0u;  // 0061F845 xor ecx, ecx
    c.esi = 0u;  // 0061F847 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0061F84B setnle cl
    if (c.ecx == c.ebx) goto loc_0061F893;  // 0061F850 jz 0x0061F893
loc_0061F852:
    if (c.esi < c.eax) {  // 0061F854 jnb 0x0061F85F
        c.eax = R32(c.esp + 0x10u);  // 0061F856 mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 0061F85A lea eax, [eax+esi*4]
        goto loc_0061F877;  // 0061F85D jmp 0x0061F877
    }
    c.eax = c.esi + 0x1u;  // 0061F85F lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0061F862 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0061F865 push ecx
    Push(c, c.eax);  // 0061F866 push eax
    c.ecx = c.esp + 0x18u;  // 0061F867 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0061F870);  // 0061F86B call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 0061F870 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 0061F874 lea eax, [edx+esi*4]
loc_0061F877:
    c.eax = R32(c.eax);  // 0061F877 mov eax, [eax]
    Push(c, c.eax);  // 0061F879 push eax
    CallAt(c, R32(0x922540u), 0x0061F880);  // 0061F87A call [0x00922540]
    c.eax = R32(c.esp + 0x1Cu);  // 0061F880 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0061F884 add esp, 0x04
    c.esi = c.esi + 1u;  // 0061F887 inc esi
    c.ecx = 0u;  // 0061F888 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0061F88C setl cl
    if (c.ecx != c.ebx) goto loc_0061F852;  // 0061F891 jnz 0x0061F852
loc_0061F893:
    c.eax = R32(c.esp + 0x10u);  // 0061F893 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0061F899 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != ub) {  // 0061F8A1 jz 0x0061F8AC
        Push(c, c.eax);  // 0061F8A3 push eax
        CallAt(c, 0x002F5E10, 0x0061F8A9);  // 0061F8A4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0061F8A9 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 0061F8AC mov ecx, [esp+0x34]
    c.esi = Pop(c);  // 0061F8B0 pop esi
    W32(c.fs_base, c.ecx);  // 0061F8B1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0061F8B8 pop ebx
    c.esp = c.esp + 0x38u;  // 0061F8B9 add esp, 0x38
    return Ret(c);  // 0061F8BC ret
}

// Bro_pianlupo__event6_shooting_drone_kill_off (006216C0): calls the script interface's GScr_GetEntArray ("ev6_bunker_blow"), Scr_HashName ("piano_lupo::event6_shooting_drone_kill_off"), the script interface's GScr_GetEntVar, Scr_Wait, the script interface's Scr_RandomInt, Scr_Wait, the script interface's Scr_RandomInt, DynArray_Resize, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("ev6_bunker_blow"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0xE2A210CF, 0x40400000, 0x8BE19C23); in an SEH frame, its script strings released
void Bro_pianlupo__event6_shooting_drone_kill_off(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006216C0 push 0xFFFFFFFF
    Push(c, 0x354EBEu);  // 006216C2 push 0x354EBE
    c.eax = R32(c.fs_base);  // 006216C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006216CD push eax
    W32(c.fs_base, c.esp);  // 006216CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006216D5 sub esp, 0x0C
    Push(c, c.esi);  // 006216D8 push esi
    Push(c, 0x8105A8u);  // 006216D9 push 0x8105A8
    c.ecx = c.esp + 0x8u;  // 006216DE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006216E7);  // 006216E2 call 0x0011EB50
    Push(c, 0x0u);  // 006216E7 push 0x00
    Push(c, 0x0u);  // 006216E9 push 0x00
    Push(c, 0x0u);  // 006216EB push 0x00
    c.eax = c.esp + 0x10u;  // 006216ED lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 006216F1 push 0xD786B4C
    Push(c, c.eax);  // 006216F6 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 006216F7 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00621705);  // 006216FF call [0x009221C4]
    c.ecx = c.esp + 0x20u;  // 00621705 lea ecx, [esp+0x20]
    Push(c, 0x81057Cu);  // 00621709 push 0x81057C
    Push(c, c.ecx);  // 0062170E push ecx
    c.esi = c.eax;  // 0062170F mov esi, eax
    CallAt(c, 0x0011D890, 0x00621716);  // 00621711 call 0x0011D890
    c.eax = R32(c.eax);  // 00621716 mov eax, [eax]
    Push(c, c.eax);  // 00621718 push eax
    Push(c, 0xE2A210CFu);  // 00621719 push 0xE2A210CF
    Push(c, c.esi);  // 0062171E push esi
    CallAt(c, R32(0x9221C0u), 0x00621725);  // 0062171F call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 00621725 add esp, 0x28
    c.ecx = c.esp + 0x4u;  // 00621728 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0062172C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00621739);  // 00621734 call 0x0011D640
    Push(c, 0x40400000u);  // 00621739 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00621743);  // 0062173E call 0x0011E4F0
    c.edx = R32(0x921F04u);  // 00621743 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x970u);  // 00621749 mov eax, [edx+0x970]
    c.esp = c.esp + 0x4u;  // 0062174F add esp, 0x04
    if (int32_t(c.eax) <= 0) goto loc_006217D5;  // 00621754 jle 0x006217D5
    Push(c, c.edi);  // 00621756 push edi
loc_00621757:
    Push(c, 0x2u);  // 00621757 push 0x02
    CallAt(c, R32(0x92222Cu), 0x0062175F);  // 00621759 call [0x0092222C]
    c.eax = c.eax + 1u;  // 0062175F inc eax
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00621760 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00621764 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0062176E);  // 00621769 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0062176E mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x970u);  // 00621773 mov eax, [eax+0x970]
    c.esp = c.esp + 0x4u;  // 00621779 add esp, 0x04
    if (int32_t(c.eax) > 0) {  // 0062177E jle 0x006217D4
        Push(c, c.eax);  // 00621780 push eax
        CallAt(c, R32(0x92222Cu), 0x00621787);  // 00621781 call [0x0092222C]
        c.edi = R32(0x921F04u);  // 00621787 mov edi, [0x00921F04]
        c.edi = c.edi + 0x968u;  // 0062178D add edi, 0x968
        c.esi = c.eax;  // 00621793 mov esi, eax
        c.eax = R32(c.edi + 0x8u);  // 00621795 mov eax, [edi+0x08]
        c.esp = c.esp + 0x4u;  // 00621798 add esp, 0x04
        if (c.esi >= c.eax) {  // 0062179D jb 0x006217AE
            c.edx = c.esi + 0x4u;  // 0062179F lea edx, [esi+0x04]
            Push(c, c.edx);  // 006217A2 push edx
            c.eax = c.esi + 0x1u;  // 006217A3 lea eax, [esi+0x01]
            Push(c, c.eax);  // 006217A6 push eax
            c.ecx = c.edi;  // 006217A7 mov ecx, edi
            CallAt(c, 0x00015A90, 0x006217AE);  // 006217A9 call 0x00015A90
        }
        c.ecx = R32(c.edi);  // 006217AE mov ecx, [edi]
        c.eax = c.ecx + c.esi * 4;  // 006217B0 lea eax, [ecx+esi*4]
        c.eax = R32(c.eax);  // 006217B3 mov eax, [eax]
        Push(c, 0x8BE19C23u);  // 006217B5 push 0x8BE19C23
        Push(c, c.eax);  // 006217BA push eax
        CallAt(c, R32(0x9221A4u), 0x006217C1);  // 006217BB call [0x009221A4]
        c.edx = R32(0x921F04u);  // 006217C1 mov edx, [0x00921F04]
        c.eax = R32(c.edx + 0x970u);  // 006217C7 mov eax, [edx+0x970]
        c.esp = c.esp + 0x8u;  // 006217CD add esp, 0x08
        if (int32_t(c.eax) > 0) goto loc_00621757;  // 006217D2 jnle 0x00621757
    }
    c.edi = Pop(c);  // 006217D4 pop edi
loc_006217D5:
    Push(c, 0x8105A8u);  // 006217D5 push 0x8105A8
    c.ecx = c.esp + 0xCu;  // 006217DA lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006217E3);  // 006217DE call 0x0011EB50
    Push(c, 0x0u);  // 006217E3 push 0x00
    Push(c, 0x0u);  // 006217E5 push 0x00
    Push(c, 0x0u);  // 006217E7 push 0x00
    c.eax = c.esp + 0x14u;  // 006217E9 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 006217ED push 0xD786B4C
    Push(c, c.eax);  // 006217F2 push eax
    W32(c.esp + 0x2Cu, 0x1u);  // 006217F3 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x00621801);  // 006217FB call [0x009221C4]
    Push(c, 0xCu);  // 00621801 push 0x0C
    c.esi = c.eax;  // 00621803 mov esi, eax
    CallAt(c, R32(0x922928u), 0x0062180B);  // 00621805 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0062180B add esp, 0x18
    if (c.eax != 0) {  // 00621810 jz 0x00621824
        W32(c.eax, 0x7F5BA0u);  // 00621812 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 00621818 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 0062181F mov [eax+0x08], esi
        goto loc_00621826;  // 00621822 jmp 0x00621826
    }
    c.eax = 0u;  // 00621824 xor eax, eax
loc_00621826:
    Push(c, 0x0u);  // 00621826 push 0x00
    Push(c, c.eax);  // 00621828 push eax
    Push(c, c.esi);  // 00621829 push esi
    Push(c, 0x0u);  // 0062182A push 0x00
    Push(c, 0x0u);  // 0062182C push 0x00
    Push(c, 0x0u);  // 0062182E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00621836);  // 00621830 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00621836 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 00621839 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0062183D mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062184A);  // 00621845 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0062184A mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 0062184E pop esi
    W32(c.fs_base, c.ecx);  // 0062184F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00621856 add esp, 0x18
    return Ret(c);  // 00621859 ret
}

// BroLvl_pianlupo_Wait_DynArray_Resize (00626390): calls Scr_Wait, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrActor_GetInt_7e8, DynArray_Resize (2 times), the script interface's ScrActor_SetInt_7e8, Scr_Free; in an SEH frame, its script strings released
void BroLvl_pianlupo_Wait_DynArray_Resize(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00626390 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00626396 push 0xFFFFFFFF
    Push(c, 0x355345u);  // 00626398 push 0x355345
    Push(c, c.eax);  // 0062639D push eax
    W32(c.fs_base, c.esp);  // 0062639E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 006263A5 push ebx
    Push(c, c.ebp);  // 006263A6 push ebp
    Push(c, c.esi);  // 006263A7 push esi
    Push(c, c.edi);  // 006263A8 push edi
    c.eax = R32(c.esp + 0x30u);  // 006263A9 mov eax, [esp+0x30]
    c.ebx = 0u;  // 006263AD xor ebx, ebx
    Push(c, c.eax);  // 006263AF push eax
    W32(c.esp + 0x1Cu, c.ebx);  // 006263B0 mov [esp+0x1C], ebx
    CallAt(c, 0x0011E4F0, 0x006263B9);  // 006263B4 call 0x0011E4F0
    c.edx = R32(c.esp + 0x30u);  // 006263B9 mov edx, [esp+0x30]
    c.ebp = R32(c.esp + 0x28u);  // 006263BD mov ebp, [esp+0x28]
    c.eax = 0u;  // 006263C1 xor eax, eax
    c.esp = c.esp + 0x4u;  // 006263C3 add esp, 0x04
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 006263C8 setnle al
    if (c.eax == c.ebx) goto loc_006264BC;  // 006263CD jz 0x006264BC
    c.esi = 0x1u;  // 006263D3 mov esi, 0x01
    goto loc_006263E0;  // 006263D8 jmp 0x006263E0
loc_006263E0:
    c.ecx = R32(c.esp + 0x2Cu);  // 006263E0 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 006263E4 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006263E9 jb 0x006263FD
        c.ecx = c.esi + 0x3u;  // 006263EB lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006263EE push ecx
        Push(c, c.esi);  // 006263EF push esi
        c.ecx = c.esp + 0x2Cu;  // 006263F0 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006263F9);  // 006263F4 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 006263F9 mov ebp, [esp+0x24]
    }
    c.edi = c.ebx + c.ebp * 1;  // 006263FD lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 00626400 mov eax, edi
    c.eax = R32(c.eax);  // 00626402 mov eax, [eax]
    Push(c, c.eax);  // 00626404 push eax
    CallAt(c, R32(0x922210u), 0x0062640B);  // 00626405 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0062640B add esp, 0x04
    if (c.eax == 0) goto loc_006264A0;  // 00626410 jz 0x006264A0
    c.ecx = R32(c.esp + 0x2Cu);  // 00626416 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 0062641A lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 0062641F jb 0x00626436
        c.edx = c.esi + 0x3u;  // 00626421 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00626424 push edx
        Push(c, c.esi);  // 00626425 push esi
        c.ecx = c.esp + 0x2Cu;  // 00626426 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x0062642F);  // 0062642A call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 0062642F mov ebp, [esp+0x24]
        c.edi = c.ebx + c.ebp * 1;  // 00626433 lea edi, [ebx+ebp*1]
    }
    c.eax = c.edi;  // 00626436 mov eax, edi
    c.eax = R32(c.eax);  // 00626438 mov eax, [eax]
    Push(c, c.eax);  // 0062643A push eax
    CallAt(c, R32(0x922D10u), 0x00626441);  // 0062643B call [0x00922D10]
    c.ecx = 0u;  // 00626441 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 00626443 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x1u)) ? 1u : 0u);  // 00626449 setl cl
    c.eax = c.ecx;  // 0062644C mov eax, ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 0062644E mov ecx, [esp+0x2C]
    ua = c.eax;
    c.eax = c.esi - 0x1u;  // 00626454 lea eax, [esi-0x01]
    if (ua != 0) {  // 00626457 jz 0x00626479
        if (c.eax >= c.ecx) {  // 0062645B jb 0x00626472
            c.edx = c.esi + 0x3u;  // 0062645D lea edx, [esi+0x03]
            Push(c, c.edx);  // 00626460 push edx
            Push(c, c.esi);  // 00626461 push esi
            c.ecx = c.esp + 0x2Cu;  // 00626462 lea ecx, [esp+0x2C]
            CallAt(c, 0x00015A90, 0x0062646B);  // 00626466 call 0x00015A90
            c.ebp = R32(c.esp + 0x24u);  // 0062646B mov ebp, [esp+0x24]
            c.edi = c.ebx + c.ebp * 1;  // 0062646F lea edi, [ebx+ebp*1]
        }
        c.eax = R32(c.edi);  // 00626472 mov eax, [edi]
        Push(c, 0x1u);  // 00626474 push 0x01
        Push(c, c.eax);  // 00626476 push eax
        goto loc_00626497;  // 00626477 jmp 0x00626497
    }
    if (c.eax >= c.ecx) {  // 0062647B jb 0x00626492
        c.ecx = c.esi + 0x3u;  // 0062647D lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00626480 push ecx
        Push(c, c.esi);  // 00626481 push esi
        c.ecx = c.esp + 0x2Cu;  // 00626482 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x0062648B);  // 00626486 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 0062648B mov ebp, [esp+0x24]
        c.edi = c.ebx + c.ebp * 1;  // 0062648F lea edi, [ebx+ebp*1]
    }
    c.edx = R32(c.edi);  // 00626492 mov edx, [edi]
    Push(c, 0x0u);  // 00626494 push 0x00
    Push(c, c.edx);  // 00626496 push edx
loc_00626497:
    CallAt(c, R32(0x922D14u), 0x0062649D);  // 00626497 call [0x00922D14]
    c.esp = c.esp + 0x8u;  // 0062649D add esp, 0x08
loc_006264A0:
    c.edx = R32(c.esp + 0x2Cu);  // 006264A0 mov edx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 006264A4 inc esi
    c.ecx = 0u;  // 006264A5 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 006264A7 lea eax, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 006264AA add ebx, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 006264AF setl cl
    c.eax = c.ecx;  // 006264B2 mov eax, ecx
    if (c.eax != 0) goto loc_006263E0;  // 006264B6 jnz 0x006263E0
loc_006264BC:
    ua = c.ebp;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006264BE mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 006264C6 jz 0x006264D1
        Push(c, c.ebp);  // 006264C8 push ebp
        CallAt(c, 0x002F5E10, 0x006264CE);  // 006264C9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006264CE add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 006264D1 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 006264D5 pop edi
    c.esi = Pop(c);  // 006264D6 pop esi
    c.ebp = Pop(c);  // 006264D7 pop ebp
    W32(c.fs_base, c.ecx);  // 006264D8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006264DF pop ebx
    c.esp = c.esp + 0xCu;  // 006264E0 add esp, 0x0C
    return Ret(c);  // 006264E3 ret
}

// BroLvl_pianlupo_Wait_GetEntArray_ev5_mg2_spawner (0062BF39): calls Scr_Wait (2 times), the script interface's GScr_GetEntArray ("ev5_mg2_spawner"), the script interface's 0x176B0, the script interface's GScr_IsSentient, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_7e4, the script interface's ScrEnt_SetTargetname ("ev_mg2_guy"), the script interface's Actor_SetAllowedStances, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_pianlupo_Wait_GetEntArray_ev5_mg2_spawner(X86Context& c) {
    c.esp = c.esp;  // 0062BF39 lea esp, [esp]
loc_0062BF40:
    c.eax = R32(0x921F04u);  // 0062BF40 mov eax, [0x00921F04]
    if (uint32_t(R8(c.eax + 0x994u)) != (c.ebx & 0xFF)) {  // 0062BF4B jz 0x0062BF55
        if (uint32_t(R8(c.eax + 0x934u)) != (c.ebx & 0xFF)) goto loc_0062BF64;  // 0062BF53 jnz 0x0062BF64
    }
    Push(c, 0x3F000000u);  // 0062BF55 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0062BF5F);  // 0062BF5A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0062BF5F add esp, 0x04
    goto loc_0062BF40;  // 0062BF62 jmp 0x0062BF40
loc_0062BF64:
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x91Cu)));  // 0062BF64 cvtsi2ss xmm0, [eax+0x91C]
    Push(c, c.ecx);  // 0062BF6C push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0062BF6D movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0062BF77);  // 0062BF72 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0062BF77 add esp, 0x04
    Push(c, 0x810DF8u);  // 0062BF7A push 0x810DF8
    c.ecx = c.esp + 0xCu;  // 0062BF7F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0062BF88);  // 0062BF83 call 0x0011EB50
    Push(c, 0x0u);  // 0062BF88 push 0x00
    Push(c, 0x0u);  // 0062BF8A push 0x00
    Push(c, 0x0u);  // 0062BF8C push 0x00
    c.ecx = c.esp + 0x14u;  // 0062BF8E lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0062BF92 push 0xD786B4C
    Push(c, c.ecx);  // 0062BF97 push ecx
    W32(c.esp + 0x2Cu, 0x0u);  // 0062BF98 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0062BFA6);  // 0062BFA0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0062BFA6 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0062BFA9 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0062BFAD mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0062BFAF mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062BFBC);  // 0062BFB7 call 0x0011D640
    Push(c, 0x32u);  // 0062BFBC push 0x32
    Push(c, c.esi);  // 0062BFBE push esi
    CallAt(c, R32(0x922B8Cu), 0x0062BFC5);  // 0062BFBF call [0x00922B8C]
    Push(c, c.esi);  // 0062BFC5 push esi
    CallAt(c, R32(0x922220u), 0x0062BFCC);  // 0062BFC6 call [0x00922220]
    c.esp = c.esp + 0xCu;  // 0062BFCC add esp, 0x0C
    if (c.eax != 0) goto loc_0062C0E6;  // 0062BFD1 jnz 0x0062C0E6
    Push(c, c.eax);  // 0062BFD7 push eax
    Push(c, c.esi);  // 0062BFD8 push esi
    CallAt(c, R32(0x922520u), 0x0062BFDF);  // 0062BFD9 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0062BFDF add esp, 0x08
    Push(c, 0x7F6000u);  // 0062BFE2 push 0x7F6000
    Push(c, c.ecx);  // 0062BFE7 push ecx
    c.esi = c.eax;  // 0062BFE8 mov esi, eax
    c.eax = c.esp;  // 0062BFEA mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0062BFEC mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0062BFF0 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0062BFF7);  // 0062BFF2 call 0x0011E750
    Push(c, 0x40800000u);  // 0062BFF7 push 0x40800000
    Push(c, c.esi);  // 0062BFFC push esi
    CallAt(c, R32(0x922DF4u), 0x0062C003);  // 0062BFFD call [0x00922DF4]
    Push(c, 0x461C4000u);  // 0062C003 push 0x461C4000
    Push(c, c.esi);  // 0062C008 push esi
    CallAt(c, R32(0x922D0Cu), 0x0062C00F);  // 0062C009 call [0x00922D0C]
    c.esp = c.esp + 0x18u;  // 0062C00F add esp, 0x18
    Push(c, 0x810DECu);  // 0062C012 push 0x810DEC
    c.ecx = c.esp + 0xCu;  // 0062C017 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0062C020);  // 0062C01B call 0x0011EB50
    Push(c, c.ecx);  // 0062C020 push ecx
    c.edx = c.esp + 0xCu;  // 0062C021 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 0062C025 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0062C027 mov [esp+0x10], esp
    Push(c, c.edx);  // 0062C02B push edx
    W32(c.esp + 0x20u, c.ebx);  // 0062C02C mov [esp+0x20], ebx
    CallAt(c, 0x0011D5E0, 0x0062C035);  // 0062C030 call 0x0011D5E0
    Push(c, c.esi);  // 0062C035 push esi
    CallAt(c, R32(0x922B54u), 0x0062C03C);  // 0062C036 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0062C03C add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0062C03F lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0062C043 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062C050);  // 0062C04B call 0x0011D640
    Push(c, 0x70B89A4u);  // 0062C050 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0062C055 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0062C05A push 0x70B89A4
    Push(c, c.esi);  // 0062C05F push esi
    CallAt(c, R32(0x922710u), 0x0062C066);  // 0062C060 call [0x00922710]
    c.eax = R32(0x921F04u);  // 0062C066 mov eax, [0x00921F04]
    W32(c.eax + 0x888u, c.esi);  // 0062C06B mov [eax+0x888], esi
    c.ecx = R32(0x921F04u);  // 0062C071 mov ecx, [0x00921F04]
    Push(c, 0xCu);  // 0062C077 push 0x0C
    W8(c.ecx + 0x934u, uint8_t((c.ebx & 0xFF)));  // 0062C079 mov byte ptr [ecx+0x934], bl
    CallAt(c, R32(0x922928u), 0x0062C085);  // 0062C07F call [0x00922928]
    c.esp = c.esp + 0x14u;  // 0062C085 add esp, 0x14
    if (c.eax != 0) {  // 0062C08A jz 0x0062C09E
        W32(c.eax, 0x7F5BA0u);  // 0062C08C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60F510u);  // 0062C092 mov dword ptr [eax+0x04], 0x60F510
        W32(c.eax + 0x8u, c.esi);  // 0062C099 mov [eax+0x08], esi
        goto loc_0062C0A0;  // 0062C09C jmp 0x0062C0A0
    }
    c.eax = 0u;  // 0062C09E xor eax, eax
loc_0062C0A0:
    Push(c, 0x0u);  // 0062C0A0 push 0x00
    Push(c, c.eax);  // 0062C0A2 push eax
    Push(c, c.esi);  // 0062C0A3 push esi
    Push(c, 0x0u);  // 0062C0A4 push 0x00
    Push(c, 0x0u);  // 0062C0A6 push 0x00
    Push(c, 0x0u);  // 0062C0A8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062C0B0);  // 0062C0AA call [0x0092216C]
    Push(c, 0xCu);  // 0062C0B0 push 0x0C
    CallAt(c, R32(0x922928u), 0x0062C0B8);  // 0062C0B2 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0062C0B8 add esp, 0x1C
    if (c.eax != 0) {  // 0062C0BD jz 0x0062C0D1
        W32(c.eax, 0x7F5BA0u);  // 0062C0BF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x620E20u);  // 0062C0C5 mov dword ptr [eax+0x04], 0x620E20
        W32(c.eax + 0x8u, c.esi);  // 0062C0CC mov [eax+0x08], esi
        goto loc_0062C0D3;  // 0062C0CF jmp 0x0062C0D3
    }
    c.eax = 0u;  // 0062C0D1 xor eax, eax
loc_0062C0D3:
    Push(c, 0x0u);  // 0062C0D3 push 0x00
    Push(c, c.eax);  // 0062C0D5 push eax
    Push(c, c.esi);  // 0062C0D6 push esi
    Push(c, 0x0u);  // 0062C0D7 push 0x00
    Push(c, 0x0u);  // 0062C0D9 push 0x00
    Push(c, 0x0u);  // 0062C0DB push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062C0E3);  // 0062C0DD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0062C0E3 add esp, 0x18
loc_0062C0E6:
    c.ecx = R32(c.esp + 0x10u);  // 0062C0E6 mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 0062C0EA pop esi
    W32(c.fs_base, c.ecx);  // 0062C0EB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062C0F2 pop ebx
    c.esp = c.esp + 0x14u;  // 0062C0F3 add esp, 0x14
    return Ret(c);  // 0062C0F6 ret
}

// BroLvl_pianlupo_Event5AxisFighters (00631C40): calls Scr_GetEntArray ("ev5_axis_fighters"), DynArray_Resize, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_7e4, the script interface's ScrActor_SetFloat_d4, DynArray_Resize, ScrCall_ScrEnt_GetScriptNoteworthy, the script interface's ScrIface_Alloc ("mg_guy"), the script interface's Scr_CreateThread, Scr_Free; sets to 1 the byte +0x3C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_Event5AxisFighters(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00631C40 push 0xFFFFFFFF
    Push(c, 0x3560B7u);  // 00631C42 push 0x3560B7
    c.eax = R32(c.fs_base);  // 00631C47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00631C4D push eax
    W32(c.fs_base, c.esp);  // 00631C4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00631C55 sub esp, 0x14
    Push(c, c.ebx);  // 00631C58 push ebx
    Push(c, c.ebp);  // 00631C59 push ebp
    c.ebp = 0u;  // 00631C5A xor ebp, ebp
    Push(c, c.esi);  // 00631C5C push esi
    Push(c, c.edi);  // 00631C5D push edi
    W32(c.esp + 0x18u, c.ebp);  // 00631C5E mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 00631C62 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 00631C66 mov [esp+0x20], ebp
    Push(c, 0x8113B4u);  // 00631C6A push 0x8113B4
    c.ecx = c.esp + 0x14u;  // 00631C6F lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.ebp);  // 00631C73 mov [esp+0x30], ebp
    CallAt(c, 0x0011EB50, 0x00631C7C);  // 00631C77 call 0x0011EB50
    Push(c, c.ebp);  // 00631C7C push ebp
    c.ecx = c.esp + 0x1Cu;  // 00631C7D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00631C81 push ecx
    c.eax = 0xD786B4Cu;  // 00631C82 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00631C87 push eax
    c.edx = c.esp + 0x1Cu;  // 00631C88 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00631C8C push edx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00631C8D mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011F5D0, 0x00631C97);  // 00631C92 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00631C97 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00631C9A lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 00631C9E mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x00631CA8);  // 00631CA3 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 00631CA8 mov ecx, [esp+0x20]
    c.eax = 0u;  // 00631CAC xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00631CB0 setnle al
    if (c.eax == c.ebp) goto loc_00631DD2;  // 00631CB5 jz 0x00631DD2
    c.edi = 0x1u;  // 00631CBB mov edi, 0x01
loc_00631CC0:
    c.ebx = c.edi - 0x1u;  // 00631CC0 lea ebx, [edi-0x01]
    if (c.ebx < c.ecx) {  // 00631CC5 jnb 0x00631CCF
        c.eax = R32(c.esp + 0x18u);  // 00631CC7 mov eax, [esp+0x18]
        c.eax = c.eax + c.ebp;  // 00631CCB add eax, ebp
        goto loc_00631CE4;  // 00631CCD jmp 0x00631CE4
    }
    c.ecx = c.edi + 0x3u;  // 00631CCF lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 00631CD2 push ecx
    Push(c, c.edi);  // 00631CD3 push edi
    c.ecx = c.esp + 0x20u;  // 00631CD4 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00631CDD);  // 00631CD8 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00631CDD mov edx, [esp+0x18]
    c.eax = c.edx + c.ebp * 1;  // 00631CE1 lea eax, [edx+ebp*1]
loc_00631CE4:
    c.eax = R32(c.eax);  // 00631CE4 mov eax, [eax]
    Push(c, 0x0u);  // 00631CE6 push 0x00
    Push(c, c.eax);  // 00631CE8 push eax
    CallAt(c, R32(0x922520u), 0x00631CEF);  // 00631CE9 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00631CEF add esp, 0x08
    Push(c, 0x7F6000u);  // 00631CF2 push 0x7F6000
    Push(c, c.ecx);  // 00631CF7 push ecx
    c.esi = c.eax;  // 00631CF8 mov esi, eax
    c.eax = c.esp;  // 00631CFA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00631CFC mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00631D00 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00631D07);  // 00631D02 call 0x0011E750
    Push(c, 0x40800000u);  // 00631D07 push 0x40800000
    Push(c, c.esi);  // 00631D0C push esi
    CallAt(c, R32(0x922DF4u), 0x00631D13);  // 00631D0D call [0x00922DF4]
    Push(c, 0x461C4000u);  // 00631D13 push 0x461C4000
    Push(c, c.esi);  // 00631D18 push esi
    CallAt(c, R32(0x922D0Cu), 0x00631D1F);  // 00631D19 call [0x00922D0C]
    Push(c, 0x0u);  // 00631D1F push 0x00
    Push(c, c.esi);  // 00631D21 push esi
    CallAt(c, R32(0x922C5Cu), 0x00631D28);  // 00631D22 call [0x00922C5C]
    c.eax = R32(c.esp + 0x40u);  // 00631D28 mov eax, [esp+0x40]
    c.esp = c.esp + 0x20u;  // 00631D2C add esp, 0x20
    if (c.ebx < c.eax) {  // 00631D31 jnb 0x00631D3C
        c.eax = R32(c.esp + 0x18u);  // 00631D33 mov eax, [esp+0x18]
        c.ecx = c.eax + c.ebp * 1;  // 00631D37 lea ecx, [eax+ebp*1]
        goto loc_00631D51;  // 00631D3A jmp 0x00631D51
    }
    c.ecx = c.edi + 0x3u;  // 00631D3C lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 00631D3F push ecx
    Push(c, c.edi);  // 00631D40 push edi
    c.ecx = c.esp + 0x20u;  // 00631D41 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00631D4A);  // 00631D45 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00631D4A mov edx, [esp+0x18]
    c.ecx = c.edx + c.ebp * 1;  // 00631D4E lea ecx, [edx+ebp*1]
loc_00631D51:
    c.eax = c.esp + 0x10u;  // 00631D51 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00631D55 push eax
    CallAt(c, 0x0011A0D0, 0x00631D5B);  // 00631D56 call 0x0011A0D0
    Push(c, 0x8113ACu);  // 00631D5B push 0x8113AC
    Push(c, c.eax);  // 00631D60 push eax
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 00631D61 mov byte ptr [esp+0x34], 0x02
    CallAt(c, 0x0011D7C0, 0x00631D6B);  // 00631D66 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00631D6B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00631D6E lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00631D72 mov bl, al
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 00631D74 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x00631D7E);  // 00631D79 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00631DB8;  // 00631D80 jz 0x00631DB8
    Push(c, 0xCu);  // 00631D82 push 0x0C
    CallAt(c, R32(0x922928u), 0x00631D8A);  // 00631D84 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00631D8A add esp, 0x04
    if (c.eax != 0) {  // 00631D8F jz 0x00631DA3
        W32(c.eax, 0x7F5BA0u);  // 00631D91 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x62A780u);  // 00631D97 mov dword ptr [eax+0x04], 0x62A780
        W32(c.eax + 0x8u, c.esi);  // 00631D9E mov [eax+0x08], esi
        goto loc_00631DA5;  // 00631DA1 jmp 0x00631DA5
    }
    c.eax = 0u;  // 00631DA3 xor eax, eax
loc_00631DA5:
    Push(c, 0x0u);  // 00631DA5 push 0x00
    Push(c, c.eax);  // 00631DA7 push eax
    Push(c, c.esi);  // 00631DA8 push esi
    Push(c, 0x0u);  // 00631DA9 push 0x00
    Push(c, 0x0u);  // 00631DAB push 0x00
    Push(c, 0x0u);  // 00631DAD push 0x00
    CallAt(c, R32(0x92216Cu), 0x00631DB5);  // 00631DAF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00631DB5 add esp, 0x18
loc_00631DB8:
    c.ecx = R32(c.esp + 0x20u);  // 00631DB8 mov ecx, [esp+0x20]
    c.edi = c.edi + 1u;  // 00631DBC inc edi
    c.eax = 0u;  // 00631DBD xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 00631DBF add ebp, 0x04
    c.edx = c.edi - 0x1u;  // 00631DC2 lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00631DC7 setl al
    if (c.eax != 0) goto loc_00631CC0;  // 00631DCC jnz 0x00631CC0
loc_00631DD2:
    c.eax = R32(c.esp + 0x18u);  // 00631DD2 mov eax, [esp+0x18]
    ua = c.eax;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00631DD8 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != 0) {  // 00631DE0 jz 0x00631DEB
        Push(c, c.eax);  // 00631DE2 push eax
        CallAt(c, 0x002F5E10, 0x00631DE8);  // 00631DE3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00631DE8 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 00631DEB mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 00631DEF pop edi
    c.esi = Pop(c);  // 00631DF0 pop esi
    c.ebp = Pop(c);  // 00631DF1 pop ebp
    W32(c.fs_base, c.ecx);  // 00631DF2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00631DF9 pop ebx
    c.esp = c.esp + 0x20u;  // 00631DFA add esp, 0x20
    return Ret(c);  // 00631DFD ret
}

// BroLvl_pianlupo_Event5FarDrones (00632170): calls Scr_GetEntArray ("ev5_far_drones", "event5_hill_drones"), Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE, the script interface's GScr_GetEntArray ("ev5_river_start", "trigger"), ScrWait_NotifyName, the script interface's Scr_QueueNotify, Scr_StartThread_ent_str_PROLOGUE, Scr_Free (notify hashes 0xFFFFFFFF, 0x92F175C4); sets to 1 the bytes +0x3C, +0x3B, +0x38 of an object it holds (the level object for a notify); threads of BroScr_DronePathsStartAllCall_6, BroScr_NotifyEntsByTargetname; in an SEH frame, its script strings released
void BroLvl_pianlupo_Event5FarDrones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00632170 push 0xFFFFFFFF
    Push(c, 0x356123u);  // 00632172 push 0x356123
    c.eax = R32(c.fs_base);  // 00632177 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0063217D push eax
    W32(c.fs_base, c.esp);  // 0063217E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00632185 sub esp, 0x28
    Push(c, c.ebx);  // 00632188 push ebx
    c.ebx = 0u;  // 00632189 xor ebx, ebx
    Push(c, c.esi);  // 0063218B push esi
    W32(c.esp + 0x24u, c.ebx);  // 0063218C mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00632190 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00632194 mov [esp+0x2C], ebx
    Push(c, 0x811430u);  // 00632198 push 0x811430
    c.ecx = c.esp + 0x10u;  // 0063219D lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebx);  // 006321A1 mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x006321AA);  // 006321A5 call 0x0011EB50
    Push(c, 0x8110D0u);  // 006321AA push 0x8110D0
    c.ecx = c.esp + 0x18u;  // 006321AF lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 006321B3 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011EB50, 0x006321BD);  // 006321B8 call 0x0011EB50
    Push(c, c.ebx);  // 006321BD push ebx
    c.ecx = c.esp + 0x28u;  // 006321BE lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006321C2 push ecx
    c.eax = 0xD786B4Cu;  // 006321C3 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006321C8 push eax
    c.edx = c.esp + 0x18u;  // 006321C9 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006321CD push edx
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 006321CE mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011F5D0, 0x006321D8);  // 006321D3 call 0x0011F5D0
    c.eax = R32(0x921F04u);  // 006321D8 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 006321DD add esp, 0x10
    if (c.eax != c.ebx) {  // 006321E2 jz 0x006321E9
        c.ecx = c.eax + 0x4u;  // 006321E4 lea ecx, [eax+0x04]
        goto loc_006321EB;  // 006321E7 jmp 0x006321EB
    }
    c.ecx = 0u;  // 006321E9 xor ecx, ecx
loc_006321EB:
    LoadSS(c, 0, R32(0x83EC78u));  // 006321EB movss xmm0, dword ptr [0x0083EC78]
    c.eax = c.esp + 0xBu;  // 006321F3 lea eax, [esp+0x0B]
    Push(c, c.eax);  // 006321F7 push eax
    c.edx = c.esp + 0x14u;  // 006321F8 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006321FC push edx
    c.eax = c.esp + 0x20u;  // 006321FD lea eax, [esp+0x20]
    Push(c, c.eax);  // 00632201 push eax
    c.edx = c.esp + 0x28u;  // 00632202 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00632206 push edx
    c.eax = c.esp + 0x24u;  // 00632207 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0063220B push eax
    c.edx = c.esp + 0x38u;  // 0063220C lea edx, [esp+0x38]
    Push(c, c.edx);  // 00632210 push edx
    Push(c, c.ecx);  // 00632211 push ecx
    c.ecx = R32(c.ecx);  // 00632212 mov ecx, [ecx]
    c.eax = c.esp;  // 00632214 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00632216 mov [esp+0x3C], esp
    Push(c, 0x173710u);  // 0063221A push 0x173710
    Push(c, c.ebx);  // 0063221F push ebx
    Push(c, c.ebx);  // 00632220 push ebx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00632221 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83F1F8u));  // 00632227 movss xmm0, dword ptr [0x0083F1F8]
    Push(c, c.ebx);  // 0063222F push ebx
    Push(c, c.ebx);  // 00632230 push ebx
    W8(c.esp + 0x3Bu, uint8_t(0x1u));  // 00632231 mov byte ptr [esp+0x3B], 0x01
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00632236 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.ebx);  // 0063223C mov [esp+0x4C], ebx
    W32(c.eax, c.ecx);  // 00632240 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00632247);  // 00632242 call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 00632247 add esp, 0x30
    Push(c, 0x811420u);  // 0063224A push 0x811420
    c.ecx = c.esp + 0x14u;  // 0063224F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00632258);  // 00632253 call 0x0011EB50
    Push(c, 0x83AA58u);  // 00632258 push 0x83AA58
    Push(c, c.ecx);  // 0063225D push ecx
    W32(c.esp + 0x28u, c.esp);  // 0063225E mov [esp+0x28], esp
    c.esi = c.esp;  // 00632262 mov esi, esp
    Push(c, c.ebx);  // 00632264 push ebx
    Push(c, c.ebx);  // 00632265 push ebx
    Push(c, c.ebx);  // 00632266 push ebx
    c.edx = c.esp + 0x24u;  // 00632267 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0063226B push 0xD786B4C
    Push(c, c.edx);  // 00632270 push edx
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 00632271 mov byte ptr [esp+0x54], 0x03
    CallAt(c, R32(0x9221C4u), 0x0063227C);  // 00632276 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063227C add esp, 0x14
    W32(c.esi, c.eax);  // 0063227F mov [esi], eax
    CallAt(c, 0x0011E750, 0x00632286);  // 00632281 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00632286 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00632289 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 0063228D mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D640, 0x00632297);  // 00632292 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00632297 mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 0063229E jz 0x006322A5
        c.eax = c.eax + 0x4u;  // 006322A0 add eax, 0x04
        goto loc_006322A7;  // 006322A3 jmp 0x006322A7
    }
    c.eax = 0u;  // 006322A5 xor eax, eax
loc_006322A7:
    c.eax = R32(c.eax);  // 006322A7 mov eax, [eax]
    Push(c, 0x92F175C4u);  // 006322A9 push 0x92F175C4
    Push(c, c.eax);  // 006322AE push eax
    CallAt(c, R32(0x9221A4u), 0x006322B5);  // 006322AF call [0x009221A4]
    c.eax = R32(0x921F04u);  // 006322B5 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 006322BA add esp, 0x08
    if (c.eax != c.ebx) {  // 006322BF jz 0x006322C6
        c.ecx = c.eax + 0x4u;  // 006322C1 lea ecx, [eax+0x04]
        goto loc_006322C8;  // 006322C4 jmp 0x006322C8
    }
    c.ecx = 0u;  // 006322C6 xor ecx, ecx
loc_006322C8:
    c.eax = c.esp + 0xCu;  // 006322C8 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006322CC push eax
    Push(c, c.ecx);  // 006322CD push ecx
    c.ecx = R32(c.ecx);  // 006322CE mov ecx, [ecx]
    c.eax = c.esp;  // 006322D0 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006322D2 mov [esp+0x28], esp
    Push(c, 0x135ED0u);  // 006322D6 push 0x135ED0
    Push(c, c.ebx);  // 006322DB push ebx
    Push(c, c.ebx);  // 006322DC push ebx
    Push(c, c.ebx);  // 006322DD push ebx
    Push(c, c.ebx);  // 006322DE push ebx
    W32(c.eax, c.ecx);  // 006322DF mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006322E6);  // 006322E1 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006322E6 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 006322E9 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 006322ED mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x006322F7);  // 006322F2 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 006322F7 lea ecx, [esp+0x0C]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 006322FB mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00632304);  // 006322FF call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 00632304 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0063230A mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 00632312 jz 0x0063231D
        Push(c, c.eax);  // 00632314 push eax
        CallAt(c, 0x002F5E10, 0x0063231A);  // 00632315 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0063231A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 0063231D mov ecx, [esp+0x30]
    c.esi = Pop(c);  // 00632321 pop esi
    W32(c.fs_base, c.ecx);  // 00632322 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00632329 pop ebx
    c.esp = c.esp + 0x34u;  // 0063232A add esp, 0x34
    return Ret(c);  // 0063232D ret
}

// BroLvl_pianlupo_Wait_lupo_VehicleEventThread_wave_on_the_way (0063C340): calls Scr_Wait, BroLvl_piano_lupo_VehicleEventThread ("wave_on_the_way", "wave2_7a", "stuka"), Scr_Wait, BroLvl_piano_lupo_VehicleEventThread ("wave_on_the_way", "wave2_7b", "stuka"); sets to 1 the byte +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_Wait_lupo_VehicleEventThread_wave_on_the_way(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0063C340 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0063C346 push 0xFFFFFFFF
    Push(c, 0x356ABBu);  // 0063C348 push 0x356ABB
    Push(c, c.eax);  // 0063C34D push eax
    W32(c.fs_base, c.esp);  // 0063C34E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0063C355 sub esp, 0x10
    Push(c, c.esi);  // 0063C358 push esi
    Push(c, 0x40000000u);  // 0063C359 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0063C363);  // 0063C35E call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0063C363 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 0063C368 add esp, 0x04
    if (c.eax != 0) {  // 0063C36D jz 0x0063C374
        c.esi = c.eax + 0x4u;  // 0063C36F lea esi, [eax+0x04]
        goto loc_0063C376;  // 0063C372 jmp 0x0063C376
    }
    c.esi = 0u;  // 0063C374 xor esi, esi
loc_0063C376:
    Push(c, c.ecx);  // 0063C376 push ecx
    W32(c.esp + 0x8u, c.esp);  // 0063C377 mov [esp+0x08], esp
    c.eax = c.esp;  // 0063C37B mov eax, esp
    Push(c, c.ecx);  // 0063C37D push ecx
    c.ecx = c.esp;  // 0063C37E mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0063C380 mov [esp+0x0C], esp
    Push(c, 0x80E6CCu);  // 0063C384 push 0x80E6CC
    W32(c.eax, 0x1u);  // 0063C389 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0063C394);  // 0063C38F call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063C394 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 0063C399 push eax
    Push(c, c.ecx);  // 0063C39A push ecx
    W32(c.esp + 0x18u, c.esp);  // 0063C39B mov [esp+0x18], esp
    c.eax = c.esp;  // 0063C39F mov eax, esp
    Push(c, c.ecx);  // 0063C3A1 push ecx
    c.ecx = c.esp;  // 0063C3A2 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0063C3A4 mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 0063C3A8 push 0x922E90
    W32(c.esp + 0x34u, 0x0u);  // 0063C3AD mov dword ptr [esp+0x34], 0x00
    W32(c.eax, 0x3u);  // 0063C3B5 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011D5E0, 0x0063C3C0);  // 0063C3BB call 0x0011D5E0
    LoadSS(c, 0, R32(0x83ECE8u));  // 0063C3C0 movss xmm0, dword ptr [0x0083ECE8]
    c.eax = 0x1770u;  // 0063C3C8 mov eax, 0x1770
    Push(c, c.eax);  // 0063C3CD push eax
    Push(c, c.ecx);  // 0063C3CE push ecx
    W32(c.esp + 0x28u, c.esp);  // 0063C3CF mov [esp+0x28], esp
    c.eax = c.esp;  // 0063C3D3 mov eax, esp
    Push(c, c.ecx);  // 0063C3D5 push ecx
    c.ecx = c.esp;  // 0063C3D6 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0063C3D8 mov [esp+0x2C], esp
    Push(c, 0x811BE8u);  // 0063C3DC push 0x811BE8
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0063C3E1 mov byte ptr [esp+0x40], 0x01
    W32(c.eax, c.xmm[0].u[0]);  // 0063C3E6 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0063C3EF);  // 0063C3EA call 0x0011EB50
    Push(c, c.ecx);  // 0063C3EF push ecx
    c.ecx = c.esp;  // 0063C3F0 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0063C3F2 mov [esp+0x34], esp
    Push(c, 0x7F4970u);  // 0063C3F6 push 0x7F4970
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 0063C3FB mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011EB50, 0x0063C405);  // 0063C400 call 0x0011EB50
    Push(c, c.ecx);  // 0063C405 push ecx
    c.ecx = R32(c.esi);  // 0063C406 mov ecx, [esi]
    c.eax = c.esp;  // 0063C408 mov eax, esp
    c.edx = c.esp + 0x38u;  // 0063C40A lea edx, [esp+0x38]
    W32(c.esp + 0x38u, c.esp);  // 0063C40E mov [esp+0x38], esp
    Push(c, c.edx);  // 0063C412 push edx
    W32(c.eax, c.ecx);  // 0063C413 mov [eax], ecx
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 0063C415 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x006397F0, 0x0063C422);  // 0063C41D call 0x006397F0
    Push(c, 0x40E00000u);  // 0063C422 push 0x40E00000
    CallAt(c, 0x0011E4F0, 0x0063C42C);  // 0063C427 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0063C42C mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 0063C431 add esp, 0x30
    if (c.eax != 0) {  // 0063C436 jz 0x0063C43D
        c.esi = c.eax + 0x4u;  // 0063C438 lea esi, [eax+0x04]
        goto loc_0063C43F;  // 0063C43B jmp 0x0063C43F
    }
    c.esi = 0u;  // 0063C43D xor esi, esi
loc_0063C43F:
    Push(c, c.ecx);  // 0063C43F push ecx
    W32(c.esp + 0x14u, c.esp);  // 0063C440 mov [esp+0x14], esp
    c.eax = c.esp;  // 0063C444 mov eax, esp
    Push(c, c.ecx);  // 0063C446 push ecx
    c.ecx = c.esp;  // 0063C447 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0063C449 mov [esp+0x18], esp
    Push(c, 0x80E6CCu);  // 0063C44D push 0x80E6CC
    W32(c.eax, 0x1u);  // 0063C452 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0063C45D);  // 0063C458 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063C45D mov eax, [0x00922EA4]
    Push(c, c.eax);  // 0063C462 push eax
    Push(c, c.ecx);  // 0063C463 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063C464 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063C468 mov eax, esp
    Push(c, c.ecx);  // 0063C46A push ecx
    c.ecx = c.esp;  // 0063C46B mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063C46D mov [esp+0x20], esp
    Push(c, 0x922E90u);  // 0063C471 push 0x922E90
    W32(c.esp + 0x34u, 0x3u);  // 0063C476 mov dword ptr [esp+0x34], 0x03
    W32(c.eax, 0x4u);  // 0063C47E mov dword ptr [eax], 0x04
    CallAt(c, 0x0011D5E0, 0x0063C489);  // 0063C484 call 0x0011D5E0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 0063C489 movss xmm0, dword ptr [0x007BD0C8]
    c.eax = 0x1770u;  // 0063C491 mov eax, 0x1770
    Push(c, c.eax);  // 0063C496 push eax
    Push(c, c.ecx);  // 0063C497 push ecx
    W32(c.esp + 0x24u, c.esp);  // 0063C498 mov [esp+0x24], esp
    c.eax = c.esp;  // 0063C49C mov eax, esp
    Push(c, c.ecx);  // 0063C49E push ecx
    c.ecx = c.esp;  // 0063C49F mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063C4A1 mov [esp+0x28], esp
    Push(c, 0x811BDCu);  // 0063C4A5 push 0x811BDC
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 0063C4AA mov byte ptr [esp+0x40], 0x04
    W32(c.eax, c.xmm[0].u[0]);  // 0063C4AF movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0063C4B8);  // 0063C4B3 call 0x0011EB50
    Push(c, c.ecx);  // 0063C4B8 push ecx
    c.ecx = c.esp;  // 0063C4B9 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063C4BB mov [esp+0x28], esp
    Push(c, 0x7F4970u);  // 0063C4BF push 0x7F4970
    W8(c.esp + 0x44u, uint8_t(0x5u));  // 0063C4C4 mov byte ptr [esp+0x44], 0x05
    CallAt(c, 0x0011EB50, 0x0063C4CE);  // 0063C4C9 call 0x0011EB50
    Push(c, c.ecx);  // 0063C4CE push ecx
    c.ecx = R32(c.esi);  // 0063C4CF mov ecx, [esi]
    c.eax = c.esp;  // 0063C4D1 mov eax, esp
    c.edx = c.esp + 0x38u;  // 0063C4D3 lea edx, [esp+0x38]
    W32(c.esp + 0x38u, c.esp);  // 0063C4D7 mov [esp+0x38], esp
    Push(c, c.edx);  // 0063C4DB push edx
    W32(c.eax, c.ecx);  // 0063C4DC mov [eax], ecx
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 0063C4DE mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x006397F0, 0x0063C4EB);  // 0063C4E6 call 0x006397F0
    c.ecx = R32(c.esp + 0x40u);  // 0063C4EB mov ecx, [esp+0x40]
    c.esp = c.esp + 0x2Cu;  // 0063C4EF add esp, 0x2C
    W32(c.fs_base, c.ecx);  // 0063C4F2 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0063C4F9 pop esi
    c.esp = c.esp + 0x1Cu;  // 0063C4FA add esp, 0x1C
    return Ret(c);  // 0063C4FD ret
}

// BroLvl_pianlupo_EndOn_StringMap_Index_PROLOGUE_461120_tracer_flak_distant_mini (00642F10): calls the script interface's Scr_EndOn, StringMap_Index_PROLOGUE_461120 ("tracer_flak_distant_mini"), DynArray_Reserve12_PROLOGUE, the script interface's ScrIface_Alloc, AeThreadFunctor10_ent_hash_vec_i_i_f_f_f_f_hash_PIANLUPO_Ctor, the script interface's Scr_CreateThread, Scr_WaitFrames, Scr_Free; sets to 1 the byte +0x34 of an object it holds (the level object for a notify); threads of BroScr_SpawnLoopSoundOrigin; in an SEH frame, its script strings released
void BroLvl_pianlupo_EndOn_StringMap_Index_PROLOGUE_461120_tracer_flak_distant_mini(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00642F10 push 0xFFFFFFFF
    Push(c, 0x357285u);  // 00642F12 push 0x357285
    c.eax = R32(c.fs_base);  // 00642F17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00642F1D push eax
    W32(c.fs_base, c.esp);  // 00642F1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00642F25 sub esp, 0x14
    Push(c, c.ebx);  // 00642F28 push ebx
    Push(c, c.ebp);  // 00642F29 push ebp
    Push(c, c.esi);  // 00642F2A push esi
    Push(c, c.edi);  // 00642F2B push edi
    c.eax = R32(c.esp + 0x3Cu);  // 00642F2C mov eax, [esp+0x3C]
    c.esi = 0u;  // 00642F30 xor esi, esi
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x2Cu, c.esi);  // 00642F34 mov [esp+0x2C], esi
    if (ua == ub) {  // 00642F38 jnz 0x00642F45
        c.eax = R32(c.esp + 0x38u);  // 00642F3A mov eax, [esp+0x38]
        zf = c.eax == c.esi;  // 00642F3E cmp eax, esi
        goto loc_00643081;  // 00642F40 jmp 0x00643081
    }
    c.eax = R32(0x921F04u);  // 00642F45 mov eax, [0x00921F04]
    if (c.eax != c.esi) {  // 00642F4C jz 0x00642F53
        c.eax = c.eax + 0x4u;  // 00642F4E add eax, 0x04
        goto loc_00642F55;  // 00642F51 jmp 0x00642F55
    }
    c.eax = 0u;  // 00642F53 xor eax, eax
loc_00642F55:
    c.ecx = R32(c.esp + 0x5Cu);  // 00642F55 mov ecx, [esp+0x5C]
    c.eax = R32(c.eax);  // 00642F59 mov eax, [eax]
    Push(c, c.ecx);  // 00642F5B push ecx
    Push(c, c.eax);  // 00642F5C push eax
    CallAt(c, R32(0x922188u), 0x00642F63);  // 00642F5D call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00642F63 add esp, 0x08
    W32(c.esp + 0x18u, c.esi);  // 00642F66 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.esi);  // 00642F6A mov [esp+0x1C], esi
    W32(c.esp + 0x20u, c.esi);  // 00642F6E mov [esp+0x20], esi
    c.ecx = R32(0x921F04u);  // 00642F72 mov ecx, [0x00921F04]
    Push(c, 0x81238Cu);  // 00642F78 push 0x81238C
    c.edx = c.esp + 0x14u;  // 00642F7D lea edx, [esp+0x14]
    c.edi = 0x856FEC1Cu;  // 00642F81 mov edi, 0x856FEC1C
    Push(c, c.edx);  // 00642F86 push edx
    c.ecx = c.ecx + 0x57Cu;  // 00642F87 add ecx, 0x57C
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00642F8D mov byte ptr [esp+0x34], 0x01
    W32(c.esp + 0x18u, c.edi);  // 00642F92 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x00642F9B);  // 00642F96 call 0x00461120
    c.ecx = c.eax;  // 00642F9B mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00642FA2);  // 00642F9D call 0x0011DD20
    c.edx = R32(c.esp + 0x40u);  // 00642FA2 mov edx, [esp+0x40]
    c.eax = 0u;  // 00642FA6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.esi)) ? 1u : 0u);  // 00642FAA setnle al
    if (c.eax == c.esi) goto loc_0064307B;  // 00642FAF jz 0x0064307B
    W32(c.esp + 0x10u, c.edi);  // 00642FB5 mov [esp+0x10], edi
    c.ebp = 0u;  // 00642FB9 xor ebp, ebp
    goto loc_00642FC0;  // 00642FBB jmp 0x00642FC0
loc_00642FC0:
    c.eax = R32(0x921F04u);  // 00642FC0 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00642FC7 jz 0x00642FCE
        c.ebx = c.eax + 0x4u;  // 00642FC9 lea ebx, [eax+0x04]
        goto loc_00642FD0;  // 00642FCC jmp 0x00642FD0
    }
    c.ebx = 0u;  // 00642FCE xor ebx, ebx
loc_00642FD0:
    if (c.esi < R32(c.esp + 0x40u)) {  // 00642FD4 jnb 0x00642FDF
        c.eax = R32(c.esp + 0x38u);  // 00642FD6 mov eax, [esp+0x38]
        c.edi = c.eax + c.ebp * 1;  // 00642FDA lea edi, [eax+ebp*1]
        goto loc_00642FF7;  // 00642FDD jmp 0x00642FF7
    }
    c.eax = c.esi + 0x1u;  // 00642FDF lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00642FE2 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00642FE5 push ecx
    Push(c, c.eax);  // 00642FE6 push eax
    c.ecx = c.esp + 0x40u;  // 00642FE7 lea ecx, [esp+0x40]
    CallAt(c, 0x0045CDE0, 0x00642FF0);  // 00642FEB call 0x0045CDE0
    c.edx = R32(c.esp + 0x38u);  // 00642FF0 mov edx, [esp+0x38]
    c.edi = c.edx + c.ebp * 1;  // 00642FF4 lea edi, [edx+ebp*1]
loc_00642FF7:
    c.ebx = R32(c.ebx);  // 00642FF7 mov ebx, [ebx]
    Push(c, 0x38u);  // 00642FF9 push 0x38
    W32(c.esp + 0x18u, c.ebx);  // 00642FFB mov [esp+0x18], ebx
    CallAt(c, R32(0x922928u), 0x00643005);  // 00642FFF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00643005 add esp, 0x04
    if (c.eax != 0) {  // 0064300A jz 0x00643048
        c.ecx = c.esp + 0x5Cu;  // 0064300C lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 00643010 push ecx
        c.edx = c.esp + 0x5Cu;  // 00643011 lea edx, [esp+0x5C]
        Push(c, c.edx);  // 00643015 push edx
        c.ecx = c.esp + 0x5Cu;  // 00643016 lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 0064301A push ecx
        c.edx = c.esp + 0x5Cu;  // 0064301B lea edx, [esp+0x5C]
        Push(c, c.edx);  // 0064301F push edx
        c.ecx = c.esp + 0x5Cu;  // 00643020 lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 00643024 push ecx
        c.edx = c.esp + 0x5Cu;  // 00643025 lea edx, [esp+0x5C]
        Push(c, c.edx);  // 00643029 push edx
        c.ecx = c.esp + 0x5Cu;  // 0064302A lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 0064302E push ecx
        Push(c, c.edi);  // 0064302F push edi
        c.edx = c.esp + 0x30u;  // 00643030 lea edx, [esp+0x30]
        Push(c, c.edx);  // 00643034 push edx
        c.ecx = c.esp + 0x38u;  // 00643035 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 00643039 push ecx
        Push(c, 0x1653B0u);  // 0064303A push 0x1653B0
        c.ecx = c.eax;  // 0064303F mov ecx, eax
        CallAt(c, 0x0065FFC0, 0x00643046);  // 00643041 call 0x0065FFC0
        goto loc_0064304A;  // 00643046 jmp 0x0064304A
    }
    c.eax = 0u;  // 00643048 xor eax, eax
loc_0064304A:
    Push(c, 0x0u);  // 0064304A push 0x00
    Push(c, c.eax);  // 0064304C push eax
    Push(c, c.ebx);  // 0064304D push ebx
    Push(c, 0x0u);  // 0064304E push 0x00
    Push(c, 0x0u);  // 00643050 push 0x00
    Push(c, 0x0u);  // 00643052 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064305A);  // 00643054 call [0x0092216C]
    Push(c, 0x0u);  // 0064305A push 0x00
    CallAt(c, 0x0011E540, 0x00643061);  // 0064305C call 0x0011E540
    c.edx = R32(c.esp + 0x5Cu);  // 00643061 mov edx, [esp+0x5C]
    c.esp = c.esp + 0x1Cu;  // 00643065 add esp, 0x1C
    c.esi = c.esi + 1u;  // 00643068 inc esi
    c.eax = 0u;  // 00643069 xor eax, eax
    c.ebp = c.ebp + 0xCu;  // 0064306B add ebp, 0x0C
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00643070 setl al
    if (c.eax != 0) goto loc_00642FC0;  // 00643075 jnz 0x00642FC0
loc_0064307B:
    c.eax = R32(c.esp + 0x38u);  // 0064307B mov eax, [esp+0x38]
    zf = c.eax == 0;  // 0064307F test eax, eax
loc_00643081:
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00643081 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (!zf) {  // 00643089 jz 0x00643094
        Push(c, c.eax);  // 0064308B push eax
        CallAt(c, 0x002F5E10, 0x00643091);  // 0064308C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00643091 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 00643094 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 00643098 pop edi
    c.esi = Pop(c);  // 00643099 pop esi
    c.ebp = Pop(c);  // 0064309A pop ebp
    W32(c.fs_base, c.ecx);  // 0064309B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006430A2 pop ebx
    c.esp = c.esp + 0x20u;  // 006430A3 add esp, 0x20
    return Ret(c);  // 006430A6 ret
}

// BroLvl_pianlupo_EndOn_Spawn_script_origin (006430B0): calls the script interface's Scr_EndOn, the script interface's GScr_Spawn ("script_origin"), the script interface's Scr_RandomIntRange (3 times), the script interface's ScrEnt_SetOrigin, the script interface's Scr_RandomFloat, Scr_Wait, StringMap_Index_PROLOGUE_461120, the script interface's GScr_PlaySound, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_pianlupo_EndOn_Spawn_script_origin(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006430B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006430B6 push 0xFFFFFFFF
    Push(c, 0x357297u);  // 006430B8 push 0x357297
    Push(c, c.eax);  // 006430BD push eax
    c.eax = R32(0x921F04u);  // 006430BE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 006430C3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006430CA sub esp, 0x0C
    ua = c.eax;
    Push(c, c.ebx);  // 006430CF push ebx
    Push(c, c.ebp);  // 006430D0 push ebp
    Push(c, c.esi);  // 006430D1 push esi
    Push(c, c.edi);  // 006430D2 push edi
    if (ua != 0) {  // 006430D3 jz 0x006430DA
        c.eax = c.eax + 0x4u;  // 006430D5 add eax, 0x04
        goto loc_006430DC;  // 006430D8 jmp 0x006430DC
    }
    c.eax = 0u;  // 006430DA xor eax, eax
loc_006430DC:
    c.edi = R32(c.esp + 0x4Cu);  // 006430DC mov edi, [esp+0x4C]
    c.eax = R32(c.eax);  // 006430E0 mov eax, [eax]
    Push(c, c.edi);  // 006430E2 push edi
    Push(c, c.eax);  // 006430E3 push eax
    CallAt(c, R32(0x922188u), 0x006430EA);  // 006430E4 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006430EA add esp, 0x08
    Push(c, 0x83AB88u);  // 006430ED push 0x83AB88
    c.ecx = c.esp + 0x50u;  // 006430F2 lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x006430FB);  // 006430F6 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006430FB xorps xmm0, xmm0
    Push(c, 0x0u);  // 006430FE push 0x00
    c.eax = c.esp + 0x14u;  // 00643100 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00643104 push eax
    c.ecx = c.esp + 0x54u;  // 00643105 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 00643109 push ecx
    W32(c.esp + 0x30u, 0x0u);  // 0064310A mov dword ptr [esp+0x30], 0x00
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00643112 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00643118 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0064311E movss [esp+0x24], xmm0
    CallAt(c, R32(0x9222F0u), 0x0064312A);  // 00643124 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0064312A add esp, 0x0C
    c.ecx = c.esp + 0x4Cu;  // 0064312D lea ecx, [esp+0x4C]
    c.esi = c.eax;  // 00643131 mov esi, eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00643133 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00643140);  // 0064313B call 0x0011D640
    ua = c.edi;
    c.ebx = uint32_t(sse_cvtt(F(c.esp + 0x34u)));  // 00643142 cvttss2si ebx, [esp+0x34]
    c.ebp = uint32_t(sse_cvtt(F(c.esp + 0x40u)));  // 00643148 cvttss2si ebp, [esp+0x40]
    if (ua == 0) goto loc_0064321D;  // 0064314E jz 0x0064321D
    c.edx = R32(c.esp + 0x50u);  // 00643154 mov edx, [esp+0x50]
    W32(c.esp + 0x4Cu, c.edx);  // 00643158 mov [esp+0x4C], edx
    c.esp = c.esp;  // 0064315C lea esp, [esp]
loc_00643160:
    Push(c, c.ebp);  // 00643160 push ebp
    Push(c, c.ebx);  // 00643161 push ebx
    CallAt(c, R32(0x922234u), 0x00643168);  // 00643162 call [0x00922234]
    c.edi = c.eax;  // 00643168 mov edi, eax
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x4Cu)));  // 0064316A cvttss2si eax, [esp+0x4C]
    Push(c, c.eax);  // 00643170 push eax
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x44u)));  // 00643171 cvttss2si eax, [esp+0x44]
    Push(c, c.eax);  // 00643177 push eax
    CallAt(c, R32(0x922234u), 0x0064317E);  // 00643178 call [0x00922234]
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 0064317E cvtsi2ss xmm0, edi
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00643182 movss [esp+0x20], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00643188 cvtsi2ss xmm0, eax
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x58u)));  // 0064318C cvttss2si eax, [esp+0x58]
    Push(c, c.eax);  // 00643192 push eax
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x50u)));  // 00643193 cvttss2si eax, [esp+0x50]
    Push(c, c.eax);  // 00643199 push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0064319A movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922234u), 0x006431A6);  // 006431A0 call [0x00922234]
    c.ecx = R32(c.esp + 0x28u);  // 006431A6 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 006431AA mov edx, [esp+0x2C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006431AE cvtsi2ss xmm0, eax
    c.esp = c.esp + 0xCu;  // 006431B2 add esp, 0x0C
    c.eax = c.esp;  // 006431B5 mov eax, esp
    W32(c.eax, c.ecx);  // 006431B7 mov [eax], ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006431B9 movss [esp+0x24], xmm0
    c.ecx = R32(c.esp + 0x24u);  // 006431BF mov ecx, [esp+0x24]
    W32(c.eax + 0x4u, c.edx);  // 006431C3 mov [eax+0x04], edx
    Push(c, c.esi);  // 006431C6 push esi
    W32(c.eax + 0x8u, c.ecx);  // 006431C7 mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x006431D0);  // 006431CA call [0x00922B24]
    c.edx = R32(c.esp + 0x64u);  // 006431D0 mov edx, [esp+0x64]
    Push(c, c.edx);  // 006431D4 push edx
    CallAt(c, R32(0x922230u), 0x006431DB);  // 006431D5 call [0x00922230]
    x87_push(c, double(F(c.esp + 0x60u)));  // 006431DB fld [esp+0x60]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 006431DF fadd st0, st1
    c.esp = c.esp + 0x10u;  // 006431E1 add esp, 0x10
    FstpF(c, c.esp);  // 006431E4 fstp [esp]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006431E7 fstp st0
    CallAt(c, 0x0011E4F0, 0x006431EE);  // 006431E9 call 0x0011E4F0
    c.ecx = R32(0x921F04u);  // 006431EE mov ecx, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 006431F4 add esp, 0x04
    c.eax = c.esp + 0x30u;  // 006431F7 lea eax, [esp+0x30]
    Push(c, c.eax);  // 006431FB push eax
    c.ecx = c.ecx + 0x57Cu;  // 006431FC add ecx, 0x57C
    CallAt(c, 0x00461120, 0x00643207);  // 00643202 call 0x00461120
    Push(c, 0x0u);  // 00643207 push 0x00
    Push(c, 0x0u);  // 00643209 push 0x00
    Push(c, 0x0u);  // 0064320B push 0x00
    Push(c, c.eax);  // 0064320D push eax
    Push(c, c.esi);  // 0064320E push esi
    CallAt(c, R32(0x9221DCu), 0x00643215);  // 0064320F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00643215 add esp, 0x14
    goto loc_00643160;  // 00643218 jmp 0x00643160
loc_0064321D:
    Push(c, c.esi);  // 0064321D push esi
    CallAt(c, R32(0x922540u), 0x00643224);  // 0064321E call [0x00922540]
    c.ecx = R32(c.esp + 0x20u);  // 00643224 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 00643228 add esp, 0x04
    c.edi = Pop(c);  // 0064322B pop edi
    c.esi = Pop(c);  // 0064322C pop esi
    c.ebp = Pop(c);  // 0064322D pop ebp
    W32(c.fs_base, c.ecx);  // 0064322E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00643235 pop ebx
    c.esp = c.esp + 0x18u;  // 00643236 add esp, 0x18
    return Ret(c);  // 00643239 ret
}

// BroLvl_pianlupo_ScrEnt_GetAnimname_HashScriptString_tag_driver (0064C310): calls ScrCall_ScrEnt_GetAnimname ("tag_driver", "tag_driver"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; sets to 1 the bytes +0x78, +0x74 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_ScrEnt_GetAnimname_HashScriptString_tag_driver(X86Context& c) {
    Push(c, c.ebp);  // 0064C310 push ebp
    c.ebp = c.esp;  // 0064C311 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0064C313 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 0064C316 push 0xFFFFFFFF
    Push(c, 0x3579FFu);  // 0064C318 push 0x3579FF
    c.eax = R32(c.fs_base);  // 0064C31D mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0064C323 push eax
    W32(c.fs_base, c.esp);  // 0064C324 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 0064C32B sub esp, 0x60
    Push(c, c.ebx);  // 0064C32E push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0064C32F mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0064C332 push esi
    Push(c, c.edi);  // 0064C333 push edi
    c.edi = R32(c.ebp + 0xCu);  // 0064C334 mov edi, [ebp+0x0C]
    W32(c.esp + 0x18u, 0x671D0A9Bu);  // 0064C337 mov dword ptr [esp+0x18], 0x671D0A9B
loc_0064C340:
    Push(c, 0x7F5C28u);  // 0064C340 push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 0064C345 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0064C34E);  // 0064C349 call 0x0011EB50
    Push(c, 0x7F5C28u);  // 0064C34E push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 0064C353 lea ecx, [esp+0x14]
    W32(c.esp + 0x78u, 0x0u);  // 0064C357 mov dword ptr [esp+0x78], 0x00
    CallAt(c, 0x0011EB50, 0x0064C364);  // 0064C35F call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 0064C364 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0064C368 push eax
    c.ecx = c.ebp + 0x8u;  // 0064C369 lea ecx, [ebp+0x08]
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0064C36C mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x0011A170, 0x0064C376);  // 0064C371 call 0x0011A170
    Push(c, c.eax);  // 0064C376 push eax
    c.ecx = c.esp + 0x24u;  // 0064C377 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0064C37B push ecx
    W8(c.esp + 0x7Cu, uint8_t(0x2u));  // 0064C37C mov byte ptr [esp+0x7C], 0x02
    CallAt(c, 0x0011D8B0, 0x0064C386);  // 0064C381 call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 0064C386 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064C38C add esp, 0x08
    Push(c, c.eax);  // 0064C38F push eax
    c.ecx = c.ecx + 0x19Cu;  // 0064C390 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0064C39B);  // 0064C396 call 0x004641E0
    c.esi = c.eax;  // 0064C39B mov esi, eax
    c.edx = c.esp + 0x18u;  // 0064C39D lea edx, [esp+0x18]
    Push(c, c.edx);  // 0064C3A1 push edx
    c.eax = c.esp + 0x10u;  // 0064C3A2 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0064C3A6 push eax
    c.ecx = c.esi;  // 0064C3A7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0064C3AE);  // 0064C3A9 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0064C3AE mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 0064C3B1 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 0064C3B7 jnz 0x0064C3E0
        c.ecx = c.esp + 0x28u;  // 0064C3B9 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0064C3BD push ecx
        c.edx = c.esp + 0x34u;  // 0064C3BE lea edx, [esp+0x34]
        Push(c, c.edx);  // 0064C3C2 push edx
        c.ecx = c.esi;  // 0064C3C3 mov ecx, esi
        W32(c.esp + 0x30u, 0x671D0A9Bu);  // 0064C3C5 mov dword ptr [esp+0x30], 0x671D0A9B
        W32(c.esp + 0x34u, 0x0u);  // 0064C3CD mov dword ptr [esp+0x34], 0x00
        CallAt(c, 0x004608A0, 0x0064C3DA);  // 0064C3D5 call 0x004608A0
        c.eax = R32(c.eax);  // 0064C3DA mov eax, [eax]
        W32(c.esp + 0xCu, c.eax);  // 0064C3DC mov [esp+0x0C], eax
    }
    c.esi = R32(c.eax + 0xCu);  // 0064C3E0 mov esi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0064C3E3 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x14u;  // 0064C3EB lea eax, [esp+0x14]
    Push(c, c.eax);  // 0064C3EF push eax
    c.ecx = c.esp + 0x3Cu;  // 0064C3F0 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0064C3F4 push ecx
    Push(c, c.edi);  // 0064C3F5 push edi
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0064C3F6 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0064C3FC movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0064C402 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922620u), 0x0064C40E);  // 0064C408 call [0x00922620]
    c.edx = R32(c.esp + 0x44u);  // 0064C40E mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0064C412 mov eax, [esp+0x48]
    LoadSS(c, 0, R32(0x922EB8u));  // 0064C416 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x4Cu);  // 0064C41E mov ecx, [esp+0x4C]
    W32(c.esp + 0x5Cu, c.edx);  // 0064C422 mov [esp+0x5C], edx
    c.edx = c.esp + 0x1Cu;  // 0064C426 lea edx, [esp+0x1C]
    W32(c.esp + 0x60u, c.eax);  // 0064C42A mov [esp+0x60], eax
    Push(c, c.edx);  // 0064C42E push edx
    c.eax = c.esp + 0x54u;  // 0064C42F lea eax, [esp+0x54]
    Push(c, c.eax);  // 0064C433 push eax
    Push(c, c.edi);  // 0064C434 push edi
    W32(c.esp + 0x70u, c.ecx);  // 0064C435 mov [esp+0x70], ecx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0064C439 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0064C43F movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0064C445 movss [esp+0x64], xmm0
    CallAt(c, R32(0x92261Cu), 0x0064C451);  // 0064C44B call [0x0092261C]
    c.ecx = R32(c.esp + 0x5Cu);  // 0064C451 mov ecx, [esp+0x5C]
    c.edx = R32(c.esp + 0x60u);  // 0064C455 mov edx, [esp+0x60]
    c.eax = R32(c.esp + 0x64u);  // 0064C459 mov eax, [esp+0x64]
    Push(c, c.esi);  // 0064C45D push esi
    W32(c.esp + 0x78u, c.ecx);  // 0064C45E mov [esp+0x78], ecx
    c.ecx = c.esp + 0x6Cu;  // 0064C462 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 0064C466 push ecx
    W32(c.esp + 0x80u, c.edx);  // 0064C467 mov [esp+0x80], edx
    c.edx = c.esp + 0x7Cu;  // 0064C46E lea edx, [esp+0x7C]
    Push(c, c.edx);  // 0064C472 push edx
    Push(c, 0x54E3B2B6u);  // 0064C473 push 0x54E3B2B6
    Push(c, c.ebx);  // 0064C478 push ebx
    W32(c.esp + 0x90u, c.eax);  // 0064C479 mov [esp+0x90], eax
    CallAt(c, R32(0x9224C0u), 0x0064C486);  // 0064C480 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0064C486 add esp, 0x2C
    c.ecx = c.esp + 0x1Cu;  // 0064C489 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 0064C48D mov byte ptr [esp+0x74], 0x01
    CallAt(c, 0x0011D640, 0x0064C497);  // 0064C492 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0064C497 lea ecx, [esp+0x10]
    W8(c.esp + 0x74u, uint8_t(0x0u));  // 0064C49B mov byte ptr [esp+0x74], 0x00
    CallAt(c, 0x0011D640, 0x0064C4A5);  // 0064C4A0 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0064C4A5 lea ecx, [esp+0x14]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 0064C4A9 mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0064C4B6);  // 0064C4B1 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0064C4B6 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0064C4BB push eax
    Push(c, c.ecx);  // 0064C4BC push ecx
    c.eax = c.esp;  // 0064C4BD mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0064C4BF mov [esp+0x2C], esp
    W32(c.eax, c.ebx);  // 0064C4C3 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x0064C4CA);  // 0064C4C5 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0064C4CA add esp, 0x08
    goto loc_0064C340;  // 0064C4CD jmp 0x0064C340
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0060550D) { decomp::BroLvl_pianlupo_ScrPathNode_GetAngles_ScrPathNode_GetOrigin_PIA_E08L21_HAW_GetUpThere(ctx); }
DECOMP_FUNC(0060B1D0) { decomp::BroLvl_pianlupo_lupo_VehicleEventThread_Wait_wave_on_the_way(ctx); }
DECOMP_FUNC(0060B920) { decomp::BroLvl_pianlupo_FenceKick(ctx); }
DECOMP_FUNC(00611330) { decomp::BroLvl_pianlupo_SpawnPanzerIVModel(ctx); }
DECOMP_FUNC(00613800) { decomp::BroLvl_pianlupo_Event5RuinsWave2Trigger(ctx); }
DECOMP_FUNC(00618DD0) { decomp::BroLvl_pianlupo_WaitTill_RandomInt(ctx); }
DECOMP_FUNC(0061E54D) { decomp::BroLvl_pianlupo_DynArray_Resize_GetOrigin_PIA_E03L04_HAW_EveryoneOk(ctx); }
DECOMP_FUNC(0061F700) { decomp::BroLvl_pianlupo_Event5HillDrones(ctx); }
DECOMP_FUNC(006216C0) { decomp::Bro_pianlupo__event6_shooting_drone_kill_off(ctx); }
DECOMP_FUNC(00626390) { decomp::BroLvl_pianlupo_Wait_DynArray_Resize(ctx); }
DECOMP_FUNC(0062BF39) { decomp::BroLvl_pianlupo_Wait_GetEntArray_ev5_mg2_spawner(ctx); }
DECOMP_FUNC(00631C40) { decomp::BroLvl_pianlupo_Event5AxisFighters(ctx); }
DECOMP_FUNC(00632170) { decomp::BroLvl_pianlupo_Event5FarDrones(ctx); }
DECOMP_FUNC(0063C340) { decomp::BroLvl_pianlupo_Wait_lupo_VehicleEventThread_wave_on_the_way(ctx); }
DECOMP_FUNC(00642F10) { decomp::BroLvl_pianlupo_EndOn_StringMap_Index_PROLOGUE_461120_tracer_flak_distant_mini(ctx); }
DECOMP_FUNC(006430B0) { decomp::BroLvl_pianlupo_EndOn_Spawn_script_origin(ctx); }
DECOMP_FUNC(0064C310) { decomp::BroLvl_pianlupo_ScrEnt_GetAnimname_HashScriptString_tag_driver(ctx); }
