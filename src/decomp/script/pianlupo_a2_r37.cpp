// script / PIANLUPO mission section, agent 2 round 37: pianlupo level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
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
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_pianlupo_Event8BunkerLines (00604590): calls Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("PIA_E08L07_DEN_GetInABunk"), Scr_WaitTill, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("PIA_E08L08_BLO_SplitUp"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("PIA_E08L09_DEN_WeNeedSupp"); in an SEH frame, its script strings released
void BroLvl_pianlupo_Event8BunkerLines(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00604590 push 0xFFFFFFFF
    Push(c, 0x35312Cu);  // 00604592 push 0x35312C
    c.eax = R32(c.fs_base);  // 00604597 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060459D push eax
    W32(c.fs_base, c.esp);  // 0060459E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006045A5 sub esp, 0x08
    Push(c, c.ebx);  // 006045A8 push ebx
    Push(c, 0x40A00000u);  // 006045A9 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x006045B3);  // 006045AE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006045B3 add esp, 0x04
    Push(c, 0x80DEE4u);  // 006045B6 push 0x80DEE4
    c.ecx = c.esp + 0x8u;  // 006045BB lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006045C4);  // 006045BF call 0x0011EB50
    c.eax = R32(0x921F04u);  // 006045C4 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x960u);  // 006045C9 mov eax, [eax+0x960]
    Push(c, 0x0u);  // 006045CF push 0x00
    Push(c, 0x87C3B29Fu);  // 006045D1 push 0x87C3B29F
    c.ecx = c.esp + 0xCu;  // 006045D6 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006045DA push ecx
    Push(c, c.eax);  // 006045DB push eax
    W32(c.esp + 0x24u, 0x0u);  // 006045DC mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92220Cu), 0x006045EA);  // 006045E4 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006045EA add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.ecx = c.esp + 0x4u;  // 006045F0 lea ecx, [esp+0x04]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006045F4 setnz bl
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006045F7 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00604604);  // 006045FF call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00604606 jz 0x0060462B
        c.edx = R32(0x921F04u);  // 00604608 mov edx, [0x00921F04]
        c.eax = 0x87C3B29Fu;  // 0060460E mov eax, 0x87C3B29F
        Push(c, c.eax);  // 00604613 push eax
        Push(c, c.ecx);  // 00604614 push ecx
        c.ecx = R32(c.edx + 0x960u);  // 00604615 mov ecx, [edx+0x960]
        c.eax = c.esp;  // 0060461B mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 0060461D mov [esp+0x0C], esp
        W32(c.eax, c.ecx);  // 00604621 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x00604628);  // 00604623 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00604628 add esp, 0x08
    }
    Push(c, 0x3F800000u);  // 0060462B push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00604635);  // 00604630 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00604635 add esp, 0x04
    Push(c, 0x80DECCu);  // 00604638 push 0x80DECC
    c.ecx = c.esp + 0x8u;  // 0060463D lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00604646);  // 00604641 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00604646 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0060464C mov eax, [edx+0x854]
    Push(c, 0x0u);  // 00604652 push 0x00
    Push(c, 0x87C3B29Fu);  // 00604654 push 0x87C3B29F
    c.ecx = c.esp + 0xCu;  // 00604659 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0060465D push ecx
    Push(c, c.eax);  // 0060465E push eax
    W32(c.esp + 0x24u, 0x1u);  // 0060465F mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x0060466D);  // 00604667 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0060466D add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.ecx = c.esp + 0x4u;  // 00604673 lea ecx, [esp+0x04]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00604677 setnz bl
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0060467A mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00604687);  // 00604682 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00604689 jz 0x006046AE
        c.edx = R32(0x921F04u);  // 0060468B mov edx, [0x00921F04]
        c.eax = 0x87C3B29Fu;  // 00604691 mov eax, 0x87C3B29F
        Push(c, c.eax);  // 00604696 push eax
        Push(c, c.ecx);  // 00604697 push ecx
        c.ecx = R32(c.edx + 0x854u);  // 00604698 mov ecx, [edx+0x854]
        c.eax = c.esp;  // 0060469E mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 006046A0 mov [esp+0x0C], esp
        W32(c.eax, c.ecx);  // 006046A4 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x006046AB);  // 006046A6 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 006046AB add esp, 0x08
    }
    Push(c, 0x80DEB0u);  // 006046AE push 0x80DEB0
    c.ecx = c.esp + 0xCu;  // 006046B3 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006046BC);  // 006046B7 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 006046BC mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 006046C2 mov eax, [edx+0x960]
    Push(c, 0x0u);  // 006046C8 push 0x00
    Push(c, 0x87C3B29Fu);  // 006046CA push 0x87C3B29F
    c.ecx = c.esp + 0x10u;  // 006046CF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006046D3 push ecx
    Push(c, c.eax);  // 006046D4 push eax
    W32(c.esp + 0x24u, 0x2u);  // 006046D5 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x92220Cu), 0x006046E3);  // 006046DD call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006046E3 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006046E6 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006046EA mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006046F7);  // 006046F2 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 006046F7 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 006046FB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00604702 pop ebx
    c.esp = c.esp + 0x14u;  // 00604703 add esp, 0x14
    return Ret(c);  // 00604706 ret
}

// BroLvl_pianlupo_EndOn_GetAngles (00607C10): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill
void BroLvl_pianlupo_EndOn_GetAngles(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921F04u);  // 00607C10 mov eax, [0x00921F04]
    c.esp = c.esp - 0x30u;  // 00607C15 sub esp, 0x30
    ua = c.eax;
    Push(c, c.esi);  // 00607C1A push esi
    Push(c, c.edi);  // 00607C1B push edi
    if (ua != 0) {  // 00607C1C jz 0x00607C23
        c.eax = c.eax + 0x4u;  // 00607C1E add eax, 0x04
        goto loc_00607C25;  // 00607C21 jmp 0x00607C25
    }
    c.eax = 0u;  // 00607C23 xor eax, eax
loc_00607C25:
    c.eax = R32(c.eax);  // 00607C25 mov eax, [eax]
    Push(c, 0x3297B441u);  // 00607C27 push 0x3297B441
    Push(c, c.eax);  // 00607C2C push eax
    CallAt(c, R32(0x922188u), 0x00607C33);  // 00607C2D call [0x00922188]
    c.eax = R32(c.esp + 0x48u);  // 00607C33 mov eax, [esp+0x48]
    c.esp = c.esp + 0x8u;  // 00607C37 add esp, 0x08
    if (c.eax != 0x1u) goto loc_00607CB7;  // 00607C3D jnz 0x00607CB7
    c.esi = R32(c.esp + 0x3Cu);  // 00607C3F mov esi, [esp+0x3C]
    c.edi = 0x54E3B2B6u;  // 00607C43 mov edi, 0x54E3B2B6
loc_00607C48:
    c.eax = c.esp + 0x20u;  // 00607C48 lea eax, [esp+0x20]
    Push(c, c.esi);  // 00607C4C push esi
    Push(c, c.eax);  // 00607C4D push eax
    CallAt(c, R32(0x922BA0u), 0x00607C54);  // 00607C4E call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00607C54 mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 00607C56 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x4u);  // 00607C5A mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 00607C5D mov [esp+0x14], edx
    c.eax = R32(c.eax + 0x8u);  // 00607C61 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 00607C64 lea ecx, [esp+0x34]
    Push(c, c.esi);  // 00607C68 push esi
    Push(c, c.ecx);  // 00607C69 push ecx
    W32(c.esp + 0x20u, c.eax);  // 00607C6A mov [esp+0x20], eax
    CallAt(c, R32(0x922B20u), 0x00607C74);  // 00607C6E call [0x00922B20]
    c.edx = R32(c.eax);  // 00607C74 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 00607C76 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 00607C7A mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 00607C7D mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 00607C81 mov edx, [eax+0x08]
    c.eax = R32(0x8C9D94u);  // 00607C84 mov eax, [0x008C9D94]
    Push(c, c.eax);  // 00607C89 push eax
    c.ecx = c.esp + 0x1Cu;  // 00607C8A lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00607C8E push ecx
    W32(c.esp + 0x34u, c.edx);  // 00607C8F mov [esp+0x34], edx
    c.edx = c.esp + 0x2Cu;  // 00607C93 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00607C97 push edx
    Push(c, 0x54E3B2B6u);  // 00607C98 push 0x54E3B2B6
    Push(c, c.esi);  // 00607C9D push esi
    CallAt(c, R32(0x9224C0u), 0x00607CA4);  // 00607C9E call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00607CA4 add esp, 0x24
    Push(c, c.edi);  // 00607CA7 push edi
    Push(c, c.ecx);  // 00607CA8 push ecx
    c.eax = c.esp;  // 00607CA9 mov eax, esp
    W32(c.eax, c.esi);  // 00607CAB mov [eax], esi
    CallAt(c, 0x0011E570, 0x00607CB2);  // 00607CAD call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00607CB2 add esp, 0x08
    goto loc_00607C48;  // 00607CB5 jmp 0x00607C48
loc_00607CB7:
    if (c.eax != 0x2u) goto loc_00607D34;  // 00607CBA jnz 0x00607D34
    c.esi = R32(c.esp + 0x3Cu);  // 00607CBC mov esi, [esp+0x3C]
    c.edi = 0x54E3B2B6u;  // 00607CC0 mov edi, 0x54E3B2B6
loc_00607CC5:
    c.eax = c.esp + 0x2Cu;  // 00607CC5 lea eax, [esp+0x2C]
    Push(c, c.esi);  // 00607CC9 push esi
    Push(c, c.eax);  // 00607CCA push eax
    CallAt(c, R32(0x922BA0u), 0x00607CD1);  // 00607CCB call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00607CD1 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00607CD3 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00607CD7 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 00607CDA mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 00607CDE mov eax, [eax+0x08]
    c.ecx = c.esp + 0x28u;  // 00607CE1 lea ecx, [esp+0x28]
    Push(c, c.esi);  // 00607CE5 push esi
    Push(c, c.ecx);  // 00607CE6 push ecx
    W32(c.esp + 0x2Cu, c.eax);  // 00607CE7 mov [esp+0x2C], eax
    CallAt(c, R32(0x922B20u), 0x00607CF1);  // 00607CEB call [0x00922B20]
    c.edx = R32(c.eax);  // 00607CF1 mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 00607CF3 mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 00607CF7 mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 00607CFA mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00607CFE mov edx, [eax+0x08]
    c.eax = R32(0x8C9DA0u);  // 00607D01 mov eax, [0x008C9DA0]
    Push(c, c.eax);  // 00607D06 push eax
    c.ecx = c.esp + 0x28u;  // 00607D07 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00607D0B push ecx
    W32(c.esp + 0x28u, c.edx);  // 00607D0C mov [esp+0x28], edx
    c.edx = c.esp + 0x20u;  // 00607D10 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00607D14 push edx
    Push(c, 0x54E3B2B6u);  // 00607D15 push 0x54E3B2B6
    Push(c, c.esi);  // 00607D1A push esi
    CallAt(c, R32(0x9224C0u), 0x00607D21);  // 00607D1B call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00607D21 add esp, 0x24
    Push(c, c.edi);  // 00607D24 push edi
    Push(c, c.ecx);  // 00607D25 push ecx
    c.eax = c.esp;  // 00607D26 mov eax, esp
    W32(c.eax, c.esi);  // 00607D28 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00607D2F);  // 00607D2A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00607D2F add esp, 0x08
    goto loc_00607CC5;  // 00607D32 jmp 0x00607CC5
loc_00607D34:
    c.edi = Pop(c);  // 00607D34 pop edi
    c.esi = Pop(c);  // 00607D35 pop esi
    c.esp = c.esp + 0x30u;  // 00607D36 add esp, 0x30
    return Ret(c);  // 00607D39 ret
}

// BroLvl_pianlupo_EndOn_GetOrigin_end_medic_tracker (0060AB30): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetOrigin (2 times), Scr_Wait, the script interface's ScrEnt_GetOrigin, Scr_HashName ("end medic tracker"), the script interface's Scr_QueueNotify, the script interface's GScr_MissionFailed (notify hashes 0xFFFFFFFF, 0x1462D8B6, 0x3F000000); in an SEH frame, its script strings released
void BroLvl_pianlupo_EndOn_GetOrigin_end_medic_tracker(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.fs_base);  // 0060AB30 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0060AB36 push 0xFFFFFFFF
    Push(c, 0x35382Cu);  // 0060AB38 push 0x35382C
    Push(c, c.eax);  // 0060AB3D push eax
    c.eax = R32(0x921F04u);  // 0060AB3E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0060AB43 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 0060AB4A sub esp, 0x38
    ua = c.eax;
    Push(c, c.esi);  // 0060AB4F push esi
    if (ua != 0) {  // 0060AB50 jz 0x0060AB57
        c.eax = c.eax + 0x4u;  // 0060AB52 add eax, 0x04
        goto loc_0060AB59;  // 0060AB55 jmp 0x0060AB59
    }
    c.eax = 0u;  // 0060AB57 xor eax, eax
loc_0060AB59:
    c.eax = R32(c.eax);  // 0060AB59 mov eax, [eax]
    Push(c, 0x1462D8B6u);  // 0060AB5B push 0x1462D8B6
    Push(c, c.eax);  // 0060AB60 push eax
    CallAt(c, R32(0x922188u), 0x0060AB67);  // 0060AB61 call [0x00922188]
    c.eax = R32(0x921F18u);  // 0060AB67 mov eax, [0x00921F18]
    Push(c, c.eax);  // 0060AB6C push eax
    c.ecx = c.esp + 0x30u;  // 0060AB6D lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0060AB71 push ecx
    CallAt(c, R32(0x922B20u), 0x0060AB78);  // 0060AB72 call [0x00922B20]
    c.edx = R32(c.eax);  // 0060AB78 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0060AB7A mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(0x80E680u));  // 0060AB7D movss xmm0, dword ptr [0x0080E680]
    W32(c.esp + 0x1Cu, c.edx);  // 0060AB85 mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x8u);  // 0060AB89 mov edx, [eax+0x08]
    c.esp = c.esp + 0x10u;  // 0060AB8C add esp, 0x10
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0xCu);
    W32(c.esp + 0x10u, c.ecx);  // 0060AB94 mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.edx);  // 0060AB98 mov [esp+0x14], edx
    if (fa > fb) goto loc_0060AC18;  // 0060AB9C jnbe 0x0060AC18
    c.edi = c.edi;  // 0060AB9E mov edi, edi
loc_0060ABA0:
    c.eax = R32(0x921F18u);  // 0060ABA0 mov eax, [0x00921F18]
    Push(c, c.eax);  // 0060ABA5 push eax
    c.ecx = c.esp + 0x34u;  // 0060ABA6 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0060ABAA push ecx
    CallAt(c, R32(0x922B20u), 0x0060ABB1);  // 0060ABAB call [0x00922B20]
    c.edx = R32(c.eax);  // 0060ABB1 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0060ABB3 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 0060ABB6 mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x8u);  // 0060ABBA mov edx, [eax+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 0060ABBD mov [esp+0x24], ecx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0060ABC1 movss xmm0, dword ptr [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0060ABC7 add esp, 0x08
    fa = c.xmm[0].f[0]; fb = F(0x83EB9Cu);
    W32(c.esp + 0x20u, c.edx);  // 0060ABD1 mov [esp+0x20], edx
    if (fa > fb) goto loc_0060AC18;  // 0060ABD5 jnbe 0x0060AC18
    Push(c, 0x3F000000u);  // 0060ABD7 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0060ABE1);  // 0060ABDC call 0x0011E4F0
    c.eax = R32(0x921F18u);  // 0060ABE1 mov eax, [0x00921F18]
    Push(c, c.eax);  // 0060ABE6 push eax
    c.ecx = c.esp + 0x2Cu;  // 0060ABE7 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0060ABEB push ecx
    CallAt(c, R32(0x922B20u), 0x0060ABF2);  // 0060ABEC call [0x00922B20]
    c.edx = R32(c.eax);  // 0060ABF2 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0060ABF4 mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(0x80E680u));  // 0060ABF7 movss xmm0, dword ptr [0x0080E680]
    W32(c.esp + 0x18u, c.edx);  // 0060ABFF mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x8u);  // 0060AC03 mov edx, [eax+0x08]
    c.esp = c.esp + 0xCu;  // 0060AC06 add esp, 0x0C
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0xCu);
    W32(c.esp + 0x10u, c.ecx);  // 0060AC0E mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.edx);  // 0060AC12 mov [esp+0x14], edx
    if (!(fa > fb)) goto loc_0060ABA0;  // 0060AC16 jbe 0x0060ABA0
loc_0060AC18:
    c.eax = R32(0x921F04u);  // 0060AC18 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0060AC1F jz 0x0060AC26
        c.esi = c.eax + 0x4u;  // 0060AC21 lea esi, [eax+0x04]
        goto loc_0060AC28;  // 0060AC24 jmp 0x0060AC28
    }
    c.esi = 0u;  // 0060AC26 xor esi, esi
loc_0060AC28:
    c.eax = c.esp + 0x8u;  // 0060AC28 lea eax, [esp+0x08]
    Push(c, 0x80E2F0u);  // 0060AC2C push 0x80E2F0
    Push(c, c.eax);  // 0060AC31 push eax
    CallAt(c, 0x0011D890, 0x0060AC37);  // 0060AC32 call 0x0011D890
    c.eax = R32(c.eax);  // 0060AC37 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0060AC39 mov ecx, [esi]
    Push(c, c.eax);  // 0060AC3B push eax
    Push(c, c.ecx);  // 0060AC3C push ecx
    CallAt(c, R32(0x9221A4u), 0x0060AC43);  // 0060AC3D call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0060AC43 add esp, 0x10
    Push(c, 0x80E65Cu);  // 0060AC46 push 0x80E65C
    c.ecx = c.esp + 0x8u;  // 0060AC4B lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0060AC54);  // 0060AC4F call 0x0011EB50
    c.ecx = c.esp + 0x4u;  // 0060AC54 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0060AC58 push ecx
    W32(c.esp + 0x48u, 0x0u);  // 0060AC59 mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x922438u), 0x0060AC67);  // 0060AC61 call [0x00922438]
    c.esp = c.esp + 0x4u;  // 0060AC67 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 0060AC6A lea ecx, [esp+0x04]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0060AC6E mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060AC7B);  // 0060AC76 call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 0060AC7B mov ecx, [esp+0x3C]
    W32(c.fs_base, c.ecx);  // 0060AC7F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0060AC86 pop esi
    c.esp = c.esp + 0x44u;  // 0060AC87 add esp, 0x44
    return Ret(c);  // 0060AC8A ret
}

// BroLvl_pianlupo_WaitTill_Wait_SQD_DEN_MVT_04_LetsGo (0060AC90): calls Scr_WaitTill, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_DEN_MVT_04_LetsGo"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("SQD_DEN_MVT_08_MoveMove"), Scr_WaitTill; in an SEH frame, its script strings released
void BroLvl_pianlupo_WaitTill_Wait_SQD_DEN_MVT_04_LetsGo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0060AC90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0060AC96 push 0xFFFFFFFF
    Push(c, 0x353846u);  // 0060AC98 push 0x353846
    Push(c, c.eax);  // 0060AC9D push eax
    c.eax = R32(0x921F04u);  // 0060AC9E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0060ACA3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0060ACAA sub esp, 0x08
    ua = c.eax;
    Push(c, c.ebx);  // 0060ACAF push ebx
    if (ua != 0) {  // 0060ACB0 jz 0x0060ACB7
        c.ecx = c.eax + 0x4u;  // 0060ACB2 lea ecx, [eax+0x04]
        goto loc_0060ACB9;  // 0060ACB5 jmp 0x0060ACB9
    }
    c.ecx = 0u;  // 0060ACB7 xor ecx, ecx
loc_0060ACB9:
    c.eax = 0x13571DD7u;  // 0060ACB9 mov eax, 0x13571DD7
    Push(c, c.eax);  // 0060ACBE push eax
    Push(c, c.ecx);  // 0060ACBF push ecx
    c.ecx = R32(c.ecx);  // 0060ACC0 mov ecx, [ecx]
    c.eax = c.esp;  // 0060ACC2 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0060ACC4 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0060ACC8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0060ACCF);  // 0060ACCA call 0x0011E570
    Push(c, 0x40400000u);  // 0060ACCF push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0060ACD9);  // 0060ACD4 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0060ACD9 add esp, 0x0C
    Push(c, 0x80E69Cu);  // 0060ACDC push 0x80E69C
    c.ecx = c.esp + 0x8u;  // 0060ACE1 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0060ACEA);  // 0060ACE5 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0060ACEA mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 0060ACF0 mov eax, [edx+0x960]
    Push(c, 0x0u);  // 0060ACF6 push 0x00
    Push(c, 0xD43E19BDu);  // 0060ACF8 push 0xD43E19BD
    c.ecx = c.esp + 0xCu;  // 0060ACFD lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0060AD01 push ecx
    Push(c, c.eax);  // 0060AD02 push eax
    W32(c.esp + 0x24u, 0x0u);  // 0060AD03 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92220Cu), 0x0060AD11);  // 0060AD0B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0060AD11 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.ecx = c.esp + 0x4u;  // 0060AD17 lea ecx, [esp+0x04]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0060AD1B setnz bl
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0060AD1E mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060AD2B);  // 0060AD26 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0060AD2D jz 0x0060AD52
        c.edx = R32(0x921F04u);  // 0060AD2F mov edx, [0x00921F04]
        c.eax = 0x4DC7AA96u;  // 0060AD35 mov eax, 0x4DC7AA96
        Push(c, c.eax);  // 0060AD3A push eax
        Push(c, c.ecx);  // 0060AD3B push ecx
        c.ecx = R32(c.edx + 0x960u);  // 0060AD3C mov ecx, [edx+0x960]
        c.eax = c.esp;  // 0060AD42 mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 0060AD44 mov [esp+0x0C], esp
        W32(c.eax, c.ecx);  // 0060AD48 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0060AD4F);  // 0060AD4A call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0060AD4F add esp, 0x08
    }
    Push(c, 0x80E684u);  // 0060AD52 push 0x80E684
    c.ecx = c.esp + 0xCu;  // 0060AD57 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0060AD60);  // 0060AD5B call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0060AD60 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 0060AD66 mov eax, [edx+0x960]
    Push(c, 0x0u);  // 0060AD6C push 0x00
    Push(c, 0xD43E19BDu);  // 0060AD6E push 0xD43E19BD
    c.ecx = c.esp + 0x10u;  // 0060AD73 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0060AD77 push ecx
    Push(c, c.eax);  // 0060AD78 push eax
    W32(c.esp + 0x24u, 0x1u);  // 0060AD79 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x0060AD87);  // 0060AD81 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0060AD87 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.ecx = c.esp + 0x8u;  // 0060AD8D lea ecx, [esp+0x08]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0060AD91 setnz bl
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0060AD94 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060ADA1);  // 0060AD9C call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0060ADA3 jz 0x0060ADC8
        c.edx = R32(0x921F04u);  // 0060ADA5 mov edx, [0x00921F04]
        c.eax = 0x4DC7AA96u;  // 0060ADAB mov eax, 0x4DC7AA96
        Push(c, c.eax);  // 0060ADB0 push eax
        Push(c, c.ecx);  // 0060ADB1 push ecx
        c.ecx = R32(c.edx + 0x960u);  // 0060ADB2 mov ecx, [edx+0x960]
        c.eax = c.esp;  // 0060ADB8 mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 0060ADBA mov [esp+0x0C], esp
        W32(c.eax, c.ecx);  // 0060ADBE mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0060ADC5);  // 0060ADC0 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0060ADC5 add esp, 0x08
    }
    c.ecx = R32(c.esp + 0xCu);  // 0060ADC8 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0060ADCC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0060ADD3 pop ebx
    c.esp = c.esp + 0x14u;  // 0060ADD4 add esp, 0x14
    return Ret(c);  // 0060ADD7 ret
}

// BroLvl_pianlupo_WaitTill_GetOrigin_stop_magic_bullet_shield (0060AE10): calls Scr_WaitTill, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, Scr_HashName ("stop magic bullet shield"), the script interface's Scr_QueueNotify, the script interface's Scr_RandomIntRange ("Bip01 Head"), the script interface's Scr_RandomIntRange, Mission_Call128430_EntPos (notify hashes 0xFFFFFFFF, 0x447A0000, 0x40000000, 0x3ECCCCCD, 0x3DCCCCCD); in an SEH frame, its script strings released
void BroLvl_pianlupo_WaitTill_GetOrigin_stop_magic_bullet_shield(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0060AE10 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0060AE16 push 0xFFFFFFFF
    Push(c, 0x353858u);  // 0060AE18 push 0x353858
    Push(c, c.eax);  // 0060AE1D push eax
    c.eax = R32(0x921F04u);  // 0060AE1E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0060AE23 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0060AE2A sub esp, 0x1C
    ua = c.eax;
    Push(c, c.esi);  // 0060AE2F push esi
    Push(c, c.edi);  // 0060AE30 push edi
    if (ua != 0) {  // 0060AE31 jz 0x0060AE38
        c.ecx = c.eax + 0x4u;  // 0060AE33 lea ecx, [eax+0x04]
        goto loc_0060AE3A;  // 0060AE36 jmp 0x0060AE3A
    }
    c.ecx = 0u;  // 0060AE38 xor ecx, ecx
loc_0060AE3A:
    c.eax = 0xA581B0E9u;  // 0060AE3A mov eax, 0xA581B0E9
    Push(c, c.eax);  // 0060AE3F push eax
    Push(c, c.ecx);  // 0060AE40 push ecx
    c.ecx = R32(c.ecx);  // 0060AE41 mov ecx, [ecx]
    c.eax = c.esp;  // 0060AE43 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0060AE45 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0060AE49 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0060AE50);  // 0060AE4B call 0x0011E570
    c.edx = R32(0x921F04u);  // 0060AE50 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x7F8u);  // 0060AE56 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 0060AE5C push eax
    c.ecx = c.esp + 0x24u;  // 0060AE5D lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0060AE61 push ecx
    CallAt(c, R32(0x922B20u), 0x0060AE68);  // 0060AE62 call [0x00922B20]
    c.edx = R32(c.eax);  // 0060AE68 mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 0060AE6A mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0060AE6E mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 0060AE71 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 0060AE75 mov edx, [eax+0x08]
    Push(c, 0x447A0000u);  // 0060AE78 push 0x447A0000
    c.eax = c.esp + 0x20u;  // 0060AE7D lea eax, [esp+0x20]
    Push(c, c.eax);  // 0060AE81 push eax
    Push(c, 0x40000000u);  // 0060AE82 push 0x40000000
    Push(c, 0x3ECCCCCDu);  // 0060AE87 push 0x3ECCCCCD
    W32(c.esp + 0x34u, c.edx);  // 0060AE8C mov [esp+0x34], edx
    CallAt(c, R32(0x922444u), 0x0060AE96);  // 0060AE90 call [0x00922444]
    Push(c, 0x3DCCCCCDu);  // 0060AE96 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0060AEA0);  // 0060AE9B call 0x0011E4F0
    c.ecx = c.esp + 0x2Cu;  // 0060AEA0 lea ecx, [esp+0x2C]
    Push(c, 0x7F64F4u);  // 0060AEA4 push 0x7F64F4
    Push(c, c.ecx);  // 0060AEA9 push ecx
    CallAt(c, 0x0011D890, 0x0060AEAF);  // 0060AEAA call 0x0011D890
    c.eax = R32(c.eax);  // 0060AEAF mov eax, [eax]
    c.esi = R32(c.esp + 0x60u);  // 0060AEB1 mov esi, [esp+0x60]
    Push(c, c.eax);  // 0060AEB5 push eax
    Push(c, c.esi);  // 0060AEB6 push esi
    CallAt(c, R32(0x9221A4u), 0x0060AEBD);  // 0060AEB7 call [0x009221A4]
    c.esp = c.esp + 0x30u;  // 0060AEBD add esp, 0x30
    c.ecx = c.esp;  // 0060AEC0 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0060AEC2 mov [esp+0x0C], esp
    Push(c, 0x83C714u);  // 0060AEC6 push 0x83C714
    CallAt(c, 0x0011EB50, 0x0060AED0);  // 0060AECB call 0x0011EB50
    LoadSS(c, 0, R32(0x83ED04u));  // 0060AED0 movss xmm0, dword ptr [0x0083ED04]
    Push(c, 0x13Bu);  // 0060AED8 push 0x13B
    Push(c, 0xFAu);  // 0060AEDD push 0xFA
    W32(c.esp + 0x38u, 0x0u);  // 0060AEE2 mov dword ptr [esp+0x38], 0x00
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0060AEEA movss [esp+0x40], xmm0
    CallAt(c, R32(0x922234u), 0x0060AEF6);  // 0060AEF0 call [0x00922234]
    Push(c, 0x5Au);  // 0060AEF6 push 0x5A
    Push(c, 0x46u);  // 0060AEF8 push 0x46
    c.edi = c.eax;  // 0060AEFA mov edi, eax
    CallAt(c, R32(0x922234u), 0x0060AF02);  // 0060AEFC call [0x00922234]
    c.edx = R32(c.esp + 0x48u);  // 0060AF02 mov edx, [esp+0x48]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0060AF06 cvtsi2ss xmm0, eax
    c.esp = c.esp + 0x10u;  // 0060AF0A add esp, 0x10
    Push(c, c.edx);  // 0060AF0D push edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0060AF0E movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 0060AF14 mov ecx, [esp+0x14]
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 0060AF18 cvtsi2ss xmm0, edi
    c.esp = c.esp - 0xCu;  // 0060AF1C sub esp, 0x0C
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0060AF1F movss [esp+0x24], xmm0
    c.xmm[0] = X86Xmm{};  // 0060AF25 xorps xmm0, xmm0
    c.edx = R32(c.esp + 0x24u);  // 0060AF28 mov edx, [esp+0x24]
    c.eax = c.esp;  // 0060AF2C mov eax, esp
    W32(c.eax, c.ecx);  // 0060AF2E mov [eax], ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0060AF30 movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 0060AF36 mov ecx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 0060AF3A mov [eax+0x04], edx
    Push(c, c.ecx);  // 0060AF3D push ecx
    W32(c.eax + 0x8u, c.ecx);  // 0060AF3E mov [eax+0x08], ecx
    c.eax = c.esp;  // 0060AF41 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0060AF43 mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 0060AF47 mov [eax], esi
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0060AF49 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x00132BB0, 0x0060AF56);  // 0060AF51 call 0x00132BB0
    c.ecx = R32(c.esp + 0x3Cu);  // 0060AF56 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 0060AF5A add esp, 0x18
    c.edi = Pop(c);  // 0060AF5D pop edi
    W32(c.fs_base, c.ecx);  // 0060AF5E mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0060AF65 pop esi
    c.esp = c.esp + 0x28u;  // 0060AF66 add esp, 0x28
    return Ret(c);  // 0060AF69 ret
}

// BroLvl_pianlupo_GetCurrentZoneId_ScrHudElem_Set_04_black (0060B5B0): calls the script interface's GScr_GetCurrentZoneId, the script interface's ScrHudElem_Set_04, the script interface's ScrHudElem_Set_08, the script interface's ScrHudElem_SetFloat_6c, the script interface's ScrHudElem_SetAlpha, the script interface's GScr_HudSetShader ("black"), the script interface's GScr_PlayerSetInt_58c, the script interface's ScrHudElem_SetAlpha, Scr_WaitFrames, the script interface's ScrHudElem_SetAlpha, Scr_Wait, the script interface's ScrHudElem_SetAlpha, Scr_WaitFrames, the script interface's ScrHudElem_SetAlpha, the script interface's GScr_PlayerSetInt_58c, the script interface's GScr_HudDestroy; in an SEH frame, its script strings released
void BroLvl_pianlupo_GetCurrentZoneId_ScrHudElem_Set_04_black(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0060B5B0 push 0xFFFFFFFF
    Push(c, 0x3538D0u);  // 0060B5B2 push 0x3538D0
    c.eax = R32(c.fs_base);  // 0060B5B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060B5BD push eax
    W32(c.fs_base, c.esp);  // 0060B5BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0060B5C5 sub esp, 0x0C
    Push(c, c.esi);  // 0060B5C8 push esi
    c.eax = c.esp + 0xCu;  // 0060B5C9 lea eax, [esp+0x0C]
    Push(c, c.edi);  // 0060B5CD push edi
    c.esi = c.esi | 0xFFFFFFFFu;  // 0060B5CE or esi, 0xFFFFFFFF
    Push(c, c.eax);  // 0060B5D1 push eax
    W32(c.esp + 0xCu, c.esi);  // 0060B5D2 mov [esp+0x0C], esi
    CallAt(c, R32(0x92248Cu), 0x0060B5DC);  // 0060B5D6 call [0x0092248C]
    c.eax = R32(c.eax);  // 0060B5DC mov eax, [eax]
    Push(c, 0x0u);  // 0060B5DE push 0x00
    Push(c, c.eax);  // 0060B5E0 push eax
    W32(c.esp + 0x14u, c.eax);  // 0060B5E1 mov [esp+0x14], eax
    CallAt(c, R32(0x922A48u), 0x0060B5EB);  // 0060B5E5 call [0x00922A48]
    c.ecx = R32(c.esp + 0x14u);  // 0060B5EB mov ecx, [esp+0x14]
    Push(c, 0x0u);  // 0060B5EF push 0x00
    Push(c, c.ecx);  // 0060B5F1 push ecx
    CallAt(c, R32(0x922A50u), 0x0060B5F8);  // 0060B5F2 call [0x00922A50]
    c.edx = R32(c.esp + 0x1Cu);  // 0060B5F8 mov edx, [esp+0x1C]
    Push(c, 0x0u);  // 0060B5FC push 0x00
    Push(c, c.edx);  // 0060B5FE push edx
    CallAt(c, R32(0x922A68u), 0x0060B605);  // 0060B5FF call [0x00922A68]
    c.eax = R32(c.esp + 0x24u);  // 0060B605 mov eax, [esp+0x24]
    Push(c, 0x0u);  // 0060B609 push 0x00
    Push(c, c.eax);  // 0060B60B push eax
    CallAt(c, R32(0x922A78u), 0x0060B612);  // 0060B60C call [0x00922A78]
    c.esp = c.esp + 0x24u;  // 0060B612 add esp, 0x24
    Push(c, 0x7F51F8u);  // 0060B615 push 0x7F51F8
    c.ecx = c.esp + 0x10u;  // 0060B61A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0060B623);  // 0060B61E call 0x0011EB50
    Push(c, 0x1E0u);  // 0060B623 push 0x1E0
    Push(c, 0x280u);  // 0060B628 push 0x280
    c.ecx = c.esp + 0x14u;  // 0060B62D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0060B631 push ecx
    c.edx = c.esp + 0x14u;  // 0060B632 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0060B636 push edx
    W32(c.esp + 0x2Cu, 0x0u);  // 0060B637 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9228ECu), 0x0060B645);  // 0060B63F call [0x009228EC]
    c.esp = c.esp + 0x10u;  // 0060B645 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0060B648 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0060B64C mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0060B655);  // 0060B650 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0060B655 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0060B65A mov ecx, [eax+0x7F8]
    Push(c, 0x1u);  // 0060B660 push 0x01
    Push(c, c.ecx);  // 0060B662 push ecx
    c.esi = 0u;  // 0060B663 xor esi, esi
    CallAt(c, R32(0x922844u), 0x0060B66B);  // 0060B665 call [0x00922844]
    c.esp = c.esp + 0x8u;  // 0060B66B add esp, 0x08
    c.edi = c.edi;  // 0060B66E mov edi, edi
loc_0060B670:
    c.edx = R32(c.esp + 0x8u);  // 0060B670 mov edx, [esp+0x08]
    c.esi = c.esi + 1u;  // 0060B674 inc esi
    Push(c, c.esi);  // 0060B675 push esi
    Push(c, c.edx);  // 0060B676 push edx
    CallAt(c, R32(0x922A78u), 0x0060B67D);  // 0060B677 call [0x00922A78]
    Push(c, 0x0u);  // 0060B67D push 0x00
    CallAt(c, 0x0011E540, 0x0060B684);  // 0060B67F call 0x0011E540
    c.esp = c.esp + 0xCu;  // 0060B684 add esp, 0x0C
    if (int32_t(c.esi) < int32_t(0xFFu)) goto loc_0060B670;  // 0060B68D jl 0x0060B670
    c.eax = R32(c.esp + 0x8u);  // 0060B68F mov eax, [esp+0x08]
    Push(c, 0x1u);  // 0060B693 push 0x01
    Push(c, c.eax);  // 0060B695 push eax
    CallAt(c, R32(0x922A78u), 0x0060B69C);  // 0060B696 call [0x00922A78]
    Push(c, 0x40A00000u);  // 0060B69C push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0060B6A6);  // 0060B6A1 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0060B6A6 add esp, 0x0C
    c.esi = 0x1u;  // 0060B6A9 mov esi, 0x01
    c.edi = 0xFFu;  // 0060B6AE mov edi, 0xFF
loc_0060B6B3:
    c.ecx = R32(c.esp + 0x8u);  // 0060B6B3 mov ecx, [esp+0x08]
    c.esi = c.esi - 1u;  // 0060B6B7 dec esi
    Push(c, c.esi);  // 0060B6B8 push esi
    Push(c, c.ecx);  // 0060B6B9 push ecx
    CallAt(c, R32(0x922A78u), 0x0060B6C0);  // 0060B6BA call [0x00922A78]
    Push(c, 0x0u);  // 0060B6C0 push 0x00
    CallAt(c, 0x0011E540, 0x0060B6C7);  // 0060B6C2 call 0x0011E540
    c.esp = c.esp + 0xCu;  // 0060B6C7 add esp, 0x0C
    c.edi = c.edi - 1u;  // 0060B6CA dec edi
    if (c.edi != 0) goto loc_0060B6B3;  // 0060B6CB jnz 0x0060B6B3
    c.edx = R32(c.esp + 0x8u);  // 0060B6CD mov edx, [esp+0x08]
    Push(c, 0x0u);  // 0060B6D1 push 0x00
    Push(c, c.edx);  // 0060B6D3 push edx
    CallAt(c, R32(0x922A78u), 0x0060B6DA);  // 0060B6D4 call [0x00922A78]
    c.eax = R32(0x921F04u);  // 0060B6DA mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0060B6DF mov ecx, [eax+0x7F8]
    Push(c, 0x0u);  // 0060B6E5 push 0x00
    Push(c, c.ecx);  // 0060B6E7 push ecx
    CallAt(c, R32(0x922844u), 0x0060B6EE);  // 0060B6E8 call [0x00922844]
    c.edx = c.esp + 0x18u;  // 0060B6EE lea edx, [esp+0x18]
    Push(c, c.edx);  // 0060B6F2 push edx
    CallAt(c, R32(0x92291Cu), 0x0060B6F9);  // 0060B6F3 call [0x0092291C]
    c.ecx = R32(c.esp + 0x28u);  // 0060B6F9 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x14u;  // 0060B6FD add esp, 0x14
    c.edi = Pop(c);  // 0060B700 pop edi
    c.esi = Pop(c);  // 0060B701 pop esi
    W32(c.fs_base, c.ecx);  // 0060B702 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0060B709 add esp, 0x18
    return Ret(c);  // 0060B70C ret
}

// BroLvl_pianlupo_Ev3FenceKick (0060B7A0): calls the script interface's GScr_GetEntArray ("ev3_fence1"), Scr_HashName ("kick"), Scr_HashName ("animdone"), Scr_WaitTillArgs, the script interface's GScr_PlaySound ("Fence_Kick"), the script interface's GScr_ConnectPaths, the script interface's Ent_RotateYaw, Scr_Wait, the script interface's Ent_RotateYaw, Scr_Wait, the script interface's Ent_RotateYaw; in an SEH frame, its script strings released
void BroLvl_pianlupo_Ev3FenceKick(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0060B7A0 push 0xFFFFFFFF
    Push(c, 0x3538EAu);  // 0060B7A2 push 0x3538EA
    c.eax = R32(c.fs_base);  // 0060B7A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060B7AD push eax
    W32(c.fs_base, c.esp);  // 0060B7AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0060B7B5 sub esp, 0x0C
    Push(c, c.esi);  // 0060B7B8 push esi
    Push(c, c.edi);  // 0060B7B9 push edi
    Push(c, 0x80E6FCu);  // 0060B7BA push 0x80E6FC
    c.ecx = c.esp + 0xCu;  // 0060B7BF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0060B7C8);  // 0060B7C3 call 0x0011EB50
    Push(c, 0x0u);  // 0060B7C8 push 0x00
    Push(c, 0x0u);  // 0060B7CA push 0x00
    Push(c, 0x0u);  // 0060B7CC push 0x00
    c.eax = c.esp + 0x14u;  // 0060B7CE lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0060B7D2 push 0xD786B4C
    Push(c, c.eax);  // 0060B7D7 push eax
    W32(c.esp + 0x30u, 0x0u);  // 0060B7D8 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x0060B7E6);  // 0060B7E0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060B7E6 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0060B7E9 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0060B7ED mov esi, eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0060B7EF mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060B7FC);  // 0060B7F7 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0060B7FC mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0060B803 jz 0x0060B80A
        c.eax = c.eax + 0x4u;  // 0060B805 add eax, 0x04
        goto loc_0060B80C;  // 0060B808 jmp 0x0060B80C
    }
    c.eax = 0u;  // 0060B80A xor eax, eax
loc_0060B80C:
    c.eax = R32(c.eax);  // 0060B80C mov eax, [eax]
    c.edi = R32(c.esp + 0x24u);  // 0060B80E mov edi, [esp+0x24]
    if (c.edi != c.eax) {  // 0060B814 jz 0x0060B86B
        Push(c, c.ecx);  // 0060B816 push ecx
        c.eax = c.esp;  // 0060B817 mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 0060B819 mov [esp+0x0C], esp
        Push(c, c.ecx);  // 0060B81D push ecx
        W32(c.eax, 0x0u);  // 0060B81E mov dword ptr [eax], 0x00
        c.eax = c.esp;  // 0060B824 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 0060B826 mov [esp+0x10], esp
        c.ecx = c.esp + 0x14u;  // 0060B82A lea ecx, [esp+0x14]
        Push(c, 0x7FADECu);  // 0060B82E push 0x7FADEC
        Push(c, c.ecx);  // 0060B833 push ecx
        W32(c.eax, 0x0u);  // 0060B834 mov dword ptr [eax], 0x00
        CallAt(c, 0x0011D890, 0x0060B83F);  // 0060B83A call 0x0011D890
        c.edx = R32(c.eax);  // 0060B83F mov edx, [eax]
        c.esp = c.esp + 0x8u;  // 0060B841 add esp, 0x08
        Push(c, c.edx);  // 0060B844 push edx
        c.eax = c.esp + 0x1Cu;  // 0060B845 lea eax, [esp+0x1C]
        Push(c, 0x83AEA4u);  // 0060B849 push 0x83AEA4
        Push(c, c.eax);  // 0060B84E push eax
        CallAt(c, 0x0011D890, 0x0060B854);  // 0060B84F call 0x0011D890
        c.ecx = R32(c.eax);  // 0060B854 mov ecx, [eax]
        c.esp = c.esp + 0x8u;  // 0060B856 add esp, 0x08
        Push(c, c.ecx);  // 0060B859 push ecx
        Push(c, c.ecx);  // 0060B85A push ecx
        c.eax = c.esp;  // 0060B85B mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0060B85D mov [esp+0x1C], esp
        W32(c.eax, c.edi);  // 0060B861 mov [eax], edi
        CallAt(c, 0x0011E650, 0x0060B868);  // 0060B863 call 0x0011E650
        c.esp = c.esp + 0x14u;  // 0060B868 add esp, 0x14
    }
    Push(c, 0x80E6F0u);  // 0060B86B push 0x80E6F0
    c.ecx = c.esp + 0x28u;  // 0060B870 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0060B879);  // 0060B874 call 0x0011EB50
    Push(c, 0x0u);  // 0060B879 push 0x00
    Push(c, 0x0u);  // 0060B87B push 0x00
    Push(c, 0x0u);  // 0060B87D push 0x00
    c.edx = c.esp + 0x30u;  // 0060B87F lea edx, [esp+0x30]
    Push(c, c.edx);  // 0060B883 push edx
    Push(c, c.edi);  // 0060B884 push edi
    W32(c.esp + 0x30u, 0x1u);  // 0060B885 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221DCu), 0x0060B893);  // 0060B88D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0060B893 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 0060B896 lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0060B89A mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060B8A7);  // 0060B8A2 call 0x0011D640
    Push(c, c.esi);  // 0060B8A7 push esi
    CallAt(c, R32(0x922574u), 0x0060B8AE);  // 0060B8A8 call [0x00922574]
    Push(c, 0x0u);  // 0060B8AE push 0x00
    Push(c, 0x0u);  // 0060B8B0 push 0x00
    Push(c, 0x3F000000u);  // 0060B8B2 push 0x3F000000
    Push(c, 0x42F00000u);  // 0060B8B7 push 0x42F00000
    Push(c, c.esi);  // 0060B8BC push esi
    CallAt(c, R32(0x9227B0u), 0x0060B8C3);  // 0060B8BD call [0x009227B0]
    Push(c, 0x3F000000u);  // 0060B8C3 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0060B8CD);  // 0060B8C8 call 0x0011E4F0
    Push(c, 0x0u);  // 0060B8CD push 0x00
    Push(c, 0x0u);  // 0060B8CF push 0x00
    Push(c, 0x40400000u);  // 0060B8D1 push 0x40400000
    Push(c, 0xC1A00000u);  // 0060B8D6 push 0xC1A00000
    Push(c, c.esi);  // 0060B8DB push esi
    CallAt(c, R32(0x9227B0u), 0x0060B8E2);  // 0060B8DC call [0x009227B0]
    Push(c, 0x3E99999Au);  // 0060B8E2 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x0060B8EC);  // 0060B8E7 call 0x0011E4F0
    Push(c, 0x0u);  // 0060B8EC push 0x00
    Push(c, 0x0u);  // 0060B8EE push 0x00
    Push(c, 0x40000000u);  // 0060B8F0 push 0x40000000
    Push(c, 0xC1A00000u);  // 0060B8F5 push 0xC1A00000
    Push(c, c.esi);  // 0060B8FA push esi
    CallAt(c, R32(0x9227B0u), 0x0060B901);  // 0060B8FB call [0x009227B0]
    c.ecx = R32(c.esp + 0x5Cu);  // 0060B901 mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x48u;  // 0060B905 add esp, 0x48
    c.edi = Pop(c);  // 0060B908 pop edi
    W32(c.fs_base, c.ecx);  // 0060B909 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0060B910 pop esi
    c.esp = c.esp + 0x18u;  // 0060B911 add esp, 0x18
    return Ret(c);  // 0060B914 ret
}

// BroLvl_pianlupo_Ev5TankFire (0060E310): calls the script interface's Scr_EndOn, the script interface's GScr_GetEntArray ("ev5_tank_fire1"), the script interface's GScr_GetEntArray ("ev5_tank_fire2"), the script interface's GScr_GetEntArray ("ev5_tank_fire3"), the script interface's Scr_RandomInt, the script interface's GScr_Vehicle_SetTurretTargetEnt, the script interface's Scr_RandomIntRange, Scr_Wait, the script interface's GScr_Vehicle_FireWeapon; in an SEH frame, its script strings released
void BroLvl_pianlupo_Ev5TankFire(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0060E310 push 0xFFFFFFFF
    Push(c, 0x353C3Au);  // 0060E312 push 0x353C3A
    c.eax = R32(c.fs_base);  // 0060E317 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060E31D push eax
    W32(c.fs_base, c.esp);  // 0060E31E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0060E325 sub esp, 0x28
    Push(c, c.ebx);  // 0060E328 push ebx
    Push(c, c.ebp);  // 0060E329 push ebp
    Push(c, c.esi);  // 0060E32A push esi
    c.esi = R32(c.esp + 0x44u);  // 0060E32B mov esi, [esp+0x44]
    Push(c, 0x6730AE8u);  // 0060E32F push 0x6730AE8
    Push(c, c.esi);  // 0060E334 push esi
    CallAt(c, R32(0x922188u), 0x0060E33B);  // 0060E335 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0060E33B add esp, 0x08
    Push(c, 0x80EB88u);  // 0060E33E push 0x80EB88
    c.ecx = c.esp + 0x48u;  // 0060E343 lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x0060E34C);  // 0060E347 call 0x0011EB50
    Push(c, 0x0u);  // 0060E34C push 0x00
    Push(c, 0x0u);  // 0060E34E push 0x00
    Push(c, 0x0u);  // 0060E350 push 0x00
    c.eax = c.esp + 0x50u;  // 0060E352 lea eax, [esp+0x50]
    Push(c, 0xD786B4Cu);  // 0060E356 push 0xD786B4C
    Push(c, c.eax);  // 0060E35B push eax
    W32(c.esp + 0x50u, 0x0u);  // 0060E35C mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x9221C4u), 0x0060E36A);  // 0060E364 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060E36A add esp, 0x14
    c.ecx = c.esp + 0x44u;  // 0060E36D lea ecx, [esp+0x44]
    c.ebx = c.eax;  // 0060E371 mov ebx, eax
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0060E373 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060E380);  // 0060E37B call 0x0011D640
    Push(c, 0x80EB78u);  // 0060E380 push 0x80EB78
    c.ecx = c.esp + 0x48u;  // 0060E385 lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x0060E38E);  // 0060E389 call 0x0011EB50
    Push(c, 0x0u);  // 0060E38E push 0x00
    Push(c, 0x0u);  // 0060E390 push 0x00
    Push(c, 0x0u);  // 0060E392 push 0x00
    c.ecx = c.esp + 0x50u;  // 0060E394 lea ecx, [esp+0x50]
    Push(c, 0xD786B4Cu);  // 0060E398 push 0xD786B4C
    Push(c, c.ecx);  // 0060E39D push ecx
    W32(c.esp + 0x50u, 0x1u);  // 0060E39E mov dword ptr [esp+0x50], 0x01
    CallAt(c, R32(0x9221C4u), 0x0060E3AC);  // 0060E3A6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060E3AC add esp, 0x14
    c.ecx = c.esp + 0x44u;  // 0060E3AF lea ecx, [esp+0x44]
    c.ebp = c.eax;  // 0060E3B3 mov ebp, eax
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0060E3B5 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060E3C2);  // 0060E3BD call 0x0011D640
    Push(c, 0x80EB68u);  // 0060E3C2 push 0x80EB68
    c.ecx = c.esp + 0x48u;  // 0060E3C7 lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x0060E3D0);  // 0060E3CB call 0x0011EB50
    Push(c, 0x0u);  // 0060E3D0 push 0x00
    Push(c, 0x0u);  // 0060E3D2 push 0x00
    Push(c, 0x0u);  // 0060E3D4 push 0x00
    c.edx = c.esp + 0x50u;  // 0060E3D6 lea edx, [esp+0x50]
    Push(c, 0xD786B4Cu);  // 0060E3DA push 0xD786B4C
    Push(c, c.edx);  // 0060E3DF push edx
    W32(c.esp + 0x50u, 0x2u);  // 0060E3E0 mov dword ptr [esp+0x50], 0x02
    CallAt(c, R32(0x9221C4u), 0x0060E3EE);  // 0060E3E8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060E3EE add esp, 0x14
    c.ecx = c.esp + 0x44u;  // 0060E3F1 lea ecx, [esp+0x44]
    W32(c.esp + 0xCu, c.eax);  // 0060E3F5 mov [esp+0x0C], eax
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0060E3F9 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060E406);  // 0060E401 call 0x0011D640
loc_0060E406:
    Push(c, 0x3u);  // 0060E406 push 0x03
    CallAt(c, R32(0x92222Cu), 0x0060E40E);  // 0060E408 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0060E40E add esp, 0x04
    if (c.eax == 0) {  // 0060E413 jnz 0x0060E432
        c.xmm[0] = X86Xmm{};  // 0060E415 xorps xmm0, xmm0
        c.eax = c.esp + 0x10u;  // 0060E418 lea eax, [esp+0x10]
        Push(c, c.eax);  // 0060E41C push eax
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0060E41D movss [esp+0x14], xmm0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0060E423 movss [esp+0x18], xmm0
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0060E429 movss [esp+0x1C], xmm0
        Push(c, c.ebx);  // 0060E42F push ebx
        goto loc_0060E478;  // 0060E430 jmp 0x0060E478
    }
    if (c.eax == 0x1u) {  // 0060E435 jnz 0x0060E454
        c.xmm[0] = X86Xmm{};  // 0060E437 xorps xmm0, xmm0
        c.ecx = c.esp + 0x1Cu;  // 0060E43A lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0060E43E push ecx
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0060E43F movss [esp+0x20], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0060E445 movss [esp+0x24], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0060E44B movss [esp+0x28], xmm0
        Push(c, c.ebp);  // 0060E451 push ebp
        goto loc_0060E478;  // 0060E452 jmp 0x0060E478
    }
    if (c.eax != 0x2u) goto loc_0060E482;  // 0060E457 jnz 0x0060E482
    c.xmm[0] = X86Xmm{};  // 0060E459 xorps xmm0, xmm0
    c.eax = R32(c.esp + 0xCu);  // 0060E45C mov eax, [esp+0x0C]
    c.edx = c.esp + 0x28u;  // 0060E460 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0060E464 push edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0060E465 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0060E46B movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0060E471 movss [esp+0x34], xmm0
    Push(c, c.eax);  // 0060E477 push eax
loc_0060E478:
    Push(c, c.esi);  // 0060E478 push esi
    CallAt(c, R32(0x9228CCu), 0x0060E47F);  // 0060E479 call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 0060E47F add esp, 0x0C
loc_0060E482:
    Push(c, 0x9u);  // 0060E482 push 0x09
    Push(c, 0x7u);  // 0060E484 push 0x07
    CallAt(c, R32(0x922234u), 0x0060E48C);  // 0060E486 call [0x00922234]
    c.esp = c.esp + 0x4u;  // 0060E48C add esp, 0x04
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0060E48F cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0060E493 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0060E49D);  // 0060E498 call 0x0011E4F0
    Push(c, c.esi);  // 0060E49D push esi
    CallAt(c, R32(0x9228D4u), 0x0060E4A4);  // 0060E49E call [0x009228D4]
    c.esp = c.esp + 0x8u;  // 0060E4A4 add esp, 0x08
    goto loc_0060E406;  // 0060E4A7 jmp 0x0060E406
}

// BroLvl_pianlupo_EndOn_ScrEnt_GetTarget_targetname (006108E0): calls the script interface's Scr_EndOn, ScrCall_ScrEnt_GetTarget ("targetname"), the script interface's GScr_GetNode, the script interface's ScrPathNode_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; sets to 1 the byte +0x5C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_EndOn_ScrEnt_GetTarget_targetname(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006108E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006108E6 push 0xFFFFFFFF
    Push(c, 0x353E78u);  // 006108E8 push 0x353E78
    Push(c, c.eax);  // 006108ED push eax
    c.eax = R32(0x921F04u);  // 006108EE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 006108F3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 006108FA sub esp, 0x38
    Push(c, c.ebx);  // 006108FD push ebx
    c.ebx = 0u;  // 006108FE xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 00610902 push esi
    Push(c, c.edi);  // 00610903 push edi
    if (ua != ub) {  // 00610904 jz 0x0061090B
        c.eax = c.eax + 0x4u;  // 00610906 add eax, 0x04
        goto loc_0061090D;  // 00610909 jmp 0x0061090D
    }
    c.eax = 0u;  // 0061090B xor eax, eax
loc_0061090D:
    c.eax = R32(c.eax);  // 0061090D mov eax, [eax]
    Push(c, 0x674B4D0Au);  // 0061090F push 0x674B4D0A
    Push(c, c.eax);  // 00610914 push eax
    CallAt(c, R32(0x922188u), 0x0061091B);  // 00610915 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0061091B add esp, 0x08
    Push(c, 0x82DDA8u);  // 0061091E push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00610923 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0061092C);  // 00610927 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0061092C lea eax, [esp+0x10]
    Push(c, c.eax);  // 00610930 push eax
    c.ecx = c.esp + 0x58u;  // 00610931 lea ecx, [esp+0x58]
    W32(c.esp + 0x50u, c.ebx);  // 00610935 mov [esp+0x50], ebx
    CallAt(c, 0x00119E50, 0x0061093E);  // 00610939 call 0x00119E50
    Push(c, c.ebx);  // 0061093E push ebx
    Push(c, c.ebx);  // 0061093F push ebx
    c.ecx = c.esp + 0x14u;  // 00610940 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00610944 push ecx
    Push(c, c.eax);  // 00610945 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 00610946 mov byte ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221CCu), 0x00610951);  // 0061094B call [0x009221CC]
    c.edi = c.eax;  // 00610951 mov edi, eax
    c.esp = c.esp + 0x10u;  // 00610953 add esp, 0x10
    zf = c.edi == 0xFFFFFFFFu;  // 00610956 cmp edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 00610959 lea ecx, [esp+0x10]
    if (zf) c.edi = c.ebx;  // 0061095D cmovz edi, ebx
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00610960 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00610969);  // 00610964 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00610969 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 0061096D mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0061097A);  // 00610975 call 0x0011D640
    c.esi = R32(c.esp + 0x54u);  // 0061097A mov esi, [esp+0x54]
    c.ebx = 0x58E3B2B6u;  // 0061097E mov ebx, 0x58E3B2B6
loc_00610983:
    c.edx = c.esp + 0x2Cu;  // 00610983 lea edx, [esp+0x2C]
    Push(c, c.edi);  // 00610987 push edi
    Push(c, c.edx);  // 00610988 push edx
    CallAt(c, R32(0x922AC0u), 0x0061098F);  // 00610989 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0061098F mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00610991 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00610995 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 00610998 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 0061099C mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 0061099F lea ecx, [esp+0x40]
    Push(c, c.esi);  // 006109A3 push esi
    Push(c, c.ecx);  // 006109A4 push ecx
    W32(c.esp + 0x2Cu, c.eax);  // 006109A5 mov [esp+0x2C], eax
    CallAt(c, R32(0x922B20u), 0x006109AF);  // 006109A9 call [0x00922B20]
    c.edx = R32(c.eax);  // 006109AF mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 006109B1 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 006109B5 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 006109B8 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 006109BC mov edx, [eax+0x08]
    c.eax = R32(0x8C9FF8u);  // 006109BF mov eax, [0x008C9FF8]
    Push(c, c.eax);  // 006109C4 push eax
    c.ecx = c.esp + 0x28u;  // 006109C5 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006109C9 push ecx
    W32(c.esp + 0x40u, c.edx);  // 006109CA mov [esp+0x40], edx
    c.edx = c.esp + 0x38u;  // 006109CE lea edx, [esp+0x38]
    Push(c, c.edx);  // 006109D2 push edx
    Push(c, 0x58E3B2B6u);  // 006109D3 push 0x58E3B2B6
    Push(c, c.esi);  // 006109D8 push esi
    CallAt(c, R32(0x9224C0u), 0x006109DF);  // 006109D9 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006109DF add esp, 0x24
    Push(c, c.ebx);  // 006109E2 push ebx
    Push(c, c.ecx);  // 006109E3 push ecx
    c.eax = c.esp;  // 006109E4 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 006109E6 mov [esp+0x5C], esp
    W32(c.eax, c.esi);  // 006109EA mov [eax], esi
    CallAt(c, 0x0011E570, 0x006109F1);  // 006109EC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006109F1 add esp, 0x08
    goto loc_00610983;  // 006109F4 jmp 0x00610983
}

// BroLvl_pianlupo_DynArray_Resize_GetOrigin_61E74D (0061E74D): calls DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, the script interface's Scr_RandomFloatRange, Scr_Wait, Scr_Free; in an SEH frame, its script strings released
void BroLvl_pianlupo_DynArray_Resize_GetOrigin_61E74D(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0061E74D lea ecx, [ecx]
loc_0061E750:
    c.ebp = c.esi - 0x1u;  // 0061E750 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0061E755 jnb 0x0061E760
        c.edx = R32(c.esp + 0x14u);  // 0061E757 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 0061E75B lea eax, [edi+edx*1]
        goto loc_0061E775;  // 0061E75E jmp 0x0061E775
    }
    c.eax = c.esi + 0x3u;  // 0061E760 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0061E763 push eax
    Push(c, c.esi);  // 0061E764 push esi
    c.ecx = c.esp + 0x1Cu;  // 0061E765 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0061E76E);  // 0061E769 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 0061E76E mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 0061E772 lea eax, [edi+ecx*1]
loc_0061E775:
    c.edx = R32(c.eax);  // 0061E775 mov edx, [eax]
    Push(c, c.edx);  // 0061E777 push edx
    c.eax = c.esp + 0x30u;  // 0061E778 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0061E77C push eax
    CallAt(c, R32(0x922B20u), 0x0061E783);  // 0061E77D call [0x00922B20]
    c.ecx = R32(c.eax);  // 0061E783 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0061E785 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0061E789 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0061E78C mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0061E790 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.eax);  // 0061E793 mov [esp+0x30], eax
    c.eax = R32(c.esp + 0x24u);  // 0061E797 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0061E79B add esp, 0x08
    if (c.ebp < c.eax) {  // 0061E7A0 jnb 0x0061E7AB
        c.ecx = R32(c.esp + 0x14u);  // 0061E7A2 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 0061E7A6 lea eax, [edi+ecx*1]
        goto loc_0061E7BF;  // 0061E7A9 jmp 0x0061E7BF
    }
    c.edx = c.esi + 0x3u;  // 0061E7AB lea edx, [esi+0x03]
    Push(c, c.edx);  // 0061E7AE push edx
    Push(c, c.esi);  // 0061E7AF push esi
    c.ecx = c.esp + 0x1Cu;  // 0061E7B0 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0061E7B9);  // 0061E7B4 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 0061E7B9 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 0061E7BD add eax, edi
loc_0061E7BF:
    c.ecx = R32(c.eax);  // 0061E7BF mov ecx, [eax]
    Push(c, c.ecx);  // 0061E7C1 push ecx
    CallAt(c, R32(0x922B90u), 0x0061E7C8);  // 0061E7C2 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 0061E7C8 add eax, 0x32
    W32(c.esp + 0x14u, c.eax);  // 0061E7CB mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x20u);  // 0061E7CF mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0061E7D3 add esp, 0x04
    if (c.ebp < c.eax) {  // 0061E7D8 jnb 0x0061E7E3
        c.edx = R32(c.esp + 0x14u);  // 0061E7DA mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 0061E7DE lea eax, [edi+edx*1]
        goto loc_0061E7F8;  // 0061E7E1 jmp 0x0061E7F8
    }
    c.eax = c.esi + 0x3u;  // 0061E7E3 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0061E7E6 push eax
    Push(c, c.esi);  // 0061E7E7 push esi
    c.ecx = c.esp + 0x1Cu;  // 0061E7E8 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0061E7F1);  // 0061E7EC call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 0061E7F1 mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 0061E7F5 lea eax, [edi+ecx*1]
loc_0061E7F8:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0061E7F8 fild [esp+0x10]
    c.eax = R32(c.eax);  // 0061E7FC mov eax, [eax]
    c.edx = c.esp + 0x20u;  // 0061E7FE lea edx, [esp+0x20]
    Push(c, c.edx);  // 0061E802 push edx
    FstpF(c, c.esp + 0x14u);  // 0061E803 fstp [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 0061E807 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 0061E80B push ecx
    Push(c, c.eax);  // 0061E80C push eax
    CallAt(c, R32(0x922558u), 0x0061E813);  // 0061E80D call [0x00922558]
    Push(c, 0x3FC00000u);  // 0061E813 push 0x3FC00000
    Push(c, 0x3DCCCCCDu);  // 0061E818 push 0x3DCCCCCD
    CallAt(c, R32(0x922238u), 0x0061E823);  // 0061E81D call [0x00922238]
    FstpF(c, c.esp + 0x10u);  // 0061E823 fstp [esp+0x10]
    c.esp = c.esp + 0x10u;  // 0061E827 add esp, 0x10
    CallAt(c, 0x0011E4F0, 0x0061E82F);  // 0061E82A call 0x0011E4F0
    c.ecx = R32(c.esp + 0x20u);  // 0061E82F mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0061E833 add esp, 0x04
    c.esi = c.esi + 1u;  // 0061E836 inc esi
    c.eax = 0u;  // 0061E837 xor eax, eax
    c.edi = c.edi + 0x4u;  // 0061E839 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0061E83C lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0061E841 setl al
    if (c.eax != c.ebx) goto loc_0061E750;  // 0061E846 jnz 0x0061E750
    c.edi = Pop(c);  // 0061E84C pop edi
    c.esi = Pop(c);  // 0061E84D pop esi
    c.ebp = Pop(c);  // 0061E84E pop ebp
    c.eax = R32(c.esp + 0x8u);  // 0061E84F mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0061E855 mov dword ptr [esp+0x34], 0xFFFFFFFF
    c.ebx = Pop(c);  // 0061E85D pop ebx
    if (ua != ub) {  // 0061E85E jz 0x0061E869
        Push(c, c.eax);  // 0061E860 push eax
        CallAt(c, 0x002F5E10, 0x0061E866);  // 0061E861 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0061E866 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 0061E869 mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 0061E86D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 0061E874 add esp, 0x34
    return Ret(c);  // 0061E877 ret
}

// BroLvl_pianlupo_EndOn_GetAI_axis (00622B60): calls the script interface's Scr_EndOn, the script interface's GScr_GetAI ("axis"), the script interface's GScr_GetNode ("targetname", "retreat_node"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_Wait; sets to 1 the byte +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_EndOn_GetAI_axis(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00622B60 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00622B66 push 0xFFFFFFFF
    Push(c, 0x355052u);  // 00622B68 push 0x355052
    Push(c, c.eax);  // 00622B6D push eax
    c.eax = R32(0x921F04u);  // 00622B6E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 00622B73 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00622B7A sub esp, 0x18
    Push(c, c.ebx);  // 00622B7D push ebx
    Push(c, c.esi);  // 00622B7E push esi
    Push(c, c.edi);  // 00622B7F push edi
    c.edi = 0u;  // 00622B80 xor edi, edi
    if (c.eax != c.edi) {  // 00622B84 jz 0x00622B8B
        c.eax = c.eax + 0x4u;  // 00622B86 add eax, 0x04
        goto loc_00622B8D;  // 00622B89 jmp 0x00622B8D
    }
    c.eax = 0u;  // 00622B8B xor eax, eax
loc_00622B8D:
    c.eax = R32(c.eax);  // 00622B8D mov eax, [eax]
    Push(c, 0x68B01FE4u);  // 00622B8F push 0x68B01FE4
    Push(c, c.eax);  // 00622B94 push eax
    CallAt(c, R32(0x922188u), 0x00622B9B);  // 00622B95 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00622B9B add esp, 0x08
    W32(c.esp + 0x18u, c.edi);  // 00622B9E mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 00622BA2 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 00622BA6 mov [esp+0x20], edi
    Push(c, 0x83208Cu);  // 00622BAA push 0x83208C
    c.ecx = c.esp + 0x10u;  // 00622BAF lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.edi);  // 00622BB3 mov [esp+0x30], edi
    CallAt(c, 0x0011EB50, 0x00622BBC);  // 00622BB7 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 00622BBC lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00622BC0 push eax
    c.ecx = c.esp + 0x1Cu;  // 00622BC1 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00622BC5 push ecx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00622BC6 mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9223D0u), 0x00622BD1);  // 00622BCB call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00622BD1 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00622BD4 lea ecx, [esp+0x0C]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 00622BD8 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x00622BE2);  // 00622BDD call 0x0011D640
    SetLow8(c.ebx, 0x2u);  // 00622BE2 mov bl, 0x02
loc_00622BE4:
    c.edx = R32(c.esp + 0x20u);  // 00622BE4 mov edx, [esp+0x20]
    c.eax = 0u;  // 00622BE8 xor eax, eax
    c.esi = 0u;  // 00622BEA xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.edi)) ? 1u : 0u);  // 00622BEE setnle al
    if (c.eax == c.edi) goto loc_00622CA7;  // 00622BF3 jz 0x00622CA7
    c.esp = c.esp;  // 00622BF9 lea esp, [esp]
loc_00622C00:
    Push(c, 0x82DDA8u);  // 00622C00 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00622C05 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00622C0E);  // 00622C09 call 0x0011EB50
    Push(c, 0x81074Cu);  // 00622C0E push 0x81074C
    c.ecx = c.esp + 0x14u;  // 00622C13 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00622C17 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011EB50, 0x00622C20);  // 00622C1B call 0x0011EB50
    Push(c, c.edi);  // 00622C20 push edi
    Push(c, c.edi);  // 00622C21 push edi
    c.edx = c.esp + 0x1Cu;  // 00622C22 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00622C26 push edx
    c.eax = c.esp + 0x1Cu;  // 00622C27 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00622C2B push eax
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 00622C2C mov byte ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9221CCu), 0x00622C37);  // 00622C31 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00622C37 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0xCu, c.eax);  // 00622C3D mov [esp+0x0C], eax
    if (ua == ub) {  // 00622C41 jnz 0x00622C47
        W32(c.esp + 0xCu, c.edi);  // 00622C43 mov [esp+0x0C], edi
    }
    if (c.esi < R32(c.esp + 0x20u)) {  // 00622C4B jnb 0x00622C56
        c.ecx = R32(c.esp + 0x18u);  // 00622C4D mov ecx, [esp+0x18]
        c.eax = c.ecx + c.esi * 4;  // 00622C51 lea eax, [ecx+esi*4]
        goto loc_00622C6E;  // 00622C54 jmp 0x00622C6E
    }
    c.eax = c.esi + 0x1u;  // 00622C56 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00622C59 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00622C5C push edx
    Push(c, c.eax);  // 00622C5D push eax
    c.ecx = c.esp + 0x20u;  // 00622C5E lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00622C67);  // 00622C62 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 00622C67 mov eax, [esp+0x18]
    c.eax = c.eax + c.esi * 4;  // 00622C6B lea eax, [eax+esi*4]
loc_00622C6E:
    c.eax = R32(c.eax);  // 00622C6E mov eax, [eax]
    c.ecx = c.esp + 0xCu;  // 00622C70 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00622C74 push ecx
    Push(c, c.eax);  // 00622C75 push eax
    CallAt(c, R32(0x922688u), 0x00622C7C);  // 00622C76 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00622C7C add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00622C7F lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00622C83 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00622C8C);  // 00622C87 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00622C8C lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 00622C90 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x00622C9A);  // 00622C95 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 00622C9A mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 00622C9E inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_00622C00;  // 00622CA1 jl 0x00622C00
loc_00622CA7:
    Push(c, 0x40000000u);  // 00622CA7 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00622CB1);  // 00622CAC call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00622CB1 add esp, 0x04
    goto loc_00622BE4;  // 00622CB4 jmp 0x00622BE4
}

// BroLvl_pianlupo_Wait_DynArray_Resize (00626970): calls Scr_Wait, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrActor_SetInt_1308, Scr_Free; in an SEH frame, its script strings released
void BroLvl_pianlupo_Wait_DynArray_Resize(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00626970 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00626976 push 0xFFFFFFFF
    Push(c, 0x35539Fu);  // 00626978 push 0x35539F
    Push(c, c.eax);  // 0062697D push eax
    W32(c.fs_base, c.esp);  // 0062697E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 00626985 push ebx
    Push(c, c.ebp);  // 00626986 push ebp
    Push(c, c.esi);  // 00626987 push esi
    Push(c, c.edi);  // 00626988 push edi
    c.ecx = R32(c.esp + 0x34u);  // 00626989 mov ecx, [esp+0x34]
    c.ebx = 0u;  // 0062698D xor ebx, ebx
    W32(c.esp + 0x34u, c.ecx);  // 0062698F mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00626993 movss xmm0, dword ptr [esp+0x34]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006269A0 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x18u, c.ebx);  // 006269A4 mov [esp+0x18], ebx
    if (EvenParity(ua & ub)) {  // 006269A8 jnp 0x006269B3
        Push(c, c.ecx);  // 006269AA push ecx
        CallAt(c, 0x0011E4F0, 0x006269B0);  // 006269AB call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006269B0 add esp, 0x04
    }
    c.edx = R32(c.esp + 0x2Cu);  // 006269B3 mov edx, [esp+0x2C]
    c.ebp = R32(c.esp + 0x24u);  // 006269B7 mov ebp, [esp+0x24]
    c.eax = 0u;  // 006269BB xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 006269BF setnle al
    if (c.eax == c.ebx) goto loc_00626A4D;  // 006269C4 jz 0x00626A4D
    c.esi = 0x1u;  // 006269CA mov esi, 0x01
loc_006269D0:
    c.ecx = R32(c.esp + 0x2Cu);  // 006269D0 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 006269D4 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006269D9 jb 0x006269ED
        c.eax = c.esi + 0x3u;  // 006269DB lea eax, [esi+0x03]
        Push(c, c.eax);  // 006269DE push eax
        Push(c, c.esi);  // 006269DF push esi
        c.ecx = c.esp + 0x2Cu;  // 006269E0 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006269E9);  // 006269E4 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 006269E9 mov ebp, [esp+0x24]
    }
    c.edi = c.ebx + c.ebp * 1;  // 006269ED lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 006269F0 mov eax, edi
    c.eax = R32(c.eax);  // 006269F2 mov eax, [eax]
    Push(c, c.eax);  // 006269F4 push eax
    CallAt(c, R32(0x922210u), 0x006269FB);  // 006269F5 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006269FB add esp, 0x04
    if (c.eax != 0) {  // 00626A00 jz 0x00626A35
        c.ecx = R32(c.esp + 0x2Cu);  // 00626A02 mov ecx, [esp+0x2C]
        c.eax = c.esi - 0x1u;  // 00626A06 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 00626A0B jb 0x00626A22
            c.ecx = c.esi + 0x3u;  // 00626A0D lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 00626A10 push ecx
            Push(c, c.esi);  // 00626A11 push esi
            c.ecx = c.esp + 0x2Cu;  // 00626A12 lea ecx, [esp+0x2C]
            CallAt(c, 0x00015A90, 0x00626A1B);  // 00626A16 call 0x00015A90
            c.ebp = R32(c.esp + 0x24u);  // 00626A1B mov ebp, [esp+0x24]
            c.edi = c.ebx + c.ebp * 1;  // 00626A1F lea edi, [ebx+ebp*1]
        }
        c.eax = uint32_t(sse_cvtt(F(c.esp + 0x30u)));  // 00626A22 cvttss2si eax, [esp+0x30]
        c.edx = R32(c.edi);  // 00626A28 mov edx, [edi]
        Push(c, c.eax);  // 00626A2A push eax
        Push(c, c.edx);  // 00626A2B push edx
        CallAt(c, R32(0x922D24u), 0x00626A32);  // 00626A2C call [0x00922D24]
        c.esp = c.esp + 0x8u;  // 00626A32 add esp, 0x08
    }
    c.edx = R32(c.esp + 0x2Cu);  // 00626A35 mov edx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 00626A39 inc esi
    c.ecx = 0u;  // 00626A3A xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 00626A3C lea eax, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 00626A3F add ebx, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 00626A44 setl cl
    c.eax = c.ecx;  // 00626A47 mov eax, ecx
    if (c.eax != 0) goto loc_006269D0;  // 00626A4B jnz 0x006269D0
loc_00626A4D:
    ua = c.ebp;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00626A4F mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 00626A57 jz 0x00626A62
        Push(c, c.ebp);  // 00626A59 push ebp
        CallAt(c, 0x002F5E10, 0x00626A5F);  // 00626A5A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00626A5F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 00626A62 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00626A66 pop edi
    c.esi = Pop(c);  // 00626A67 pop esi
    c.ebp = Pop(c);  // 00626A68 pop ebp
    W32(c.fs_base, c.ecx);  // 00626A69 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00626A70 pop ebx
    c.esp = c.esp + 0xCu;  // 00626A71 add esp, 0x0C
    return Ret(c);  // 00626A74 ret
}

// BroLvl_pianlupo_lupo_VehicleEventThread_SetModel_intro_truck1 (0063B580): calls BroLvl_piano_lupo_VehicleEventThread ("intro_truck1", "ev1_truck_exp_end", "gmc_truck"), the script interface's GScr_SetModel ("v_GMCtruck_cover_d1"), the script interface's GScr_PlaySound ("vehicle_explode"), Scr_WaitTill, the script interface's GScr_Delete; sets to 1 the byte +0x44 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_lupo_VehicleEventThread_SetModel_intro_truck1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0063B580 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0063B586 push 0xFFFFFFFF
    Push(c, 0x356921u);  // 0063B588 push 0x356921
    Push(c, c.eax);  // 0063B58D push eax
    c.eax = R32(0x921F04u);  // 0063B58E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0063B593 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0063B59A sub esp, 0x14
    ua = c.eax;
    Push(c, c.esi);  // 0063B59F push esi
    if (ua != 0) {  // 0063B5A0 jz 0x0063B5A7
        c.esi = c.eax + 0x4u;  // 0063B5A2 lea esi, [eax+0x04]
        goto loc_0063B5A9;  // 0063B5A5 jmp 0x0063B5A9
    }
    c.esi = 0u;  // 0063B5A7 xor esi, esi
loc_0063B5A9:
    Push(c, c.ecx);  // 0063B5A9 push ecx
    W32(c.esp + 0x10u, c.esp);  // 0063B5AA mov [esp+0x10], esp
    c.eax = c.esp;  // 0063B5AE mov eax, esp
    Push(c, c.ecx);  // 0063B5B0 push ecx
    c.ecx = c.esp;  // 0063B5B1 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0063B5B3 mov [esp+0x14], esp
    Push(c, 0x810790u);  // 0063B5B7 push 0x810790
    W32(c.eax, 0x1u);  // 0063B5BC mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0063B5C7);  // 0063B5C2 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063B5C7 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063B5CC mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063B5D2 push eax
    Push(c, c.ecx);  // 0063B5D3 push ecx
    Push(c, c.ecx);  // 0063B5D4 push ecx
    c.ecx = c.esp;  // 0063B5D5 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0063B5D7 mov [esp+0x18], esp
    Push(c, 0x922E90u);  // 0063B5DB push 0x922E90
    W32(c.esp + 0x38u, 0x0u);  // 0063B5E0 mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D5E0, 0x0063B5ED);  // 0063B5E8 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063B5ED mov edx, [0x00922EA4]
    c.eax = 0x493E0u;  // 0063B5F3 mov eax, 0x493E0
    Push(c, c.eax);  // 0063B5F8 push eax
    Push(c, c.edx);  // 0063B5F9 push edx
    Push(c, c.ecx);  // 0063B5FA push ecx
    c.ecx = c.esp;  // 0063B5FB mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063B5FD mov [esp+0x30], esp
    Push(c, 0x811B30u);  // 0063B601 push 0x811B30
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0063B606 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011EB50, 0x0063B610);  // 0063B60B call 0x0011EB50
    Push(c, c.ecx);  // 0063B610 push ecx
    c.ecx = c.esp;  // 0063B611 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0063B613 mov [esp+0x38], esp
    Push(c, 0x811A98u);  // 0063B617 push 0x811A98
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 0063B61C mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011EB50, 0x0063B626);  // 0063B621 call 0x0011EB50
    Push(c, c.ecx);  // 0063B626 push ecx
    c.ecx = R32(c.esi);  // 0063B627 mov ecx, [esi]
    c.eax = c.esp;  // 0063B629 mov eax, esp
    c.edx = c.esp + 0x34u;  // 0063B62B lea edx, [esp+0x34]
    W32(c.esp + 0x3Cu, c.esp);  // 0063B62F mov [esp+0x3C], esp
    Push(c, c.edx);  // 0063B633 push edx
    W32(c.eax, c.ecx);  // 0063B634 mov [eax], ecx
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 0063B636 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x006397F0, 0x0063B643);  // 0063B63E call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0063B643 add esp, 0x2C
    Push(c, 0x811198u);  // 0063B646 push 0x811198
    c.ecx = c.esp + 0x8u;  // 0063B64B lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0063B654);  // 0063B64F call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0063B654 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x844u);  // 0063B659 mov eax, [eax+0x844]
    c.esi = R32(c.esp + 0xCu);  // 0063B65F mov esi, [esp+0x0C]
    Push(c, c.eax);  // 0063B663 push eax
    c.ecx = c.esp + 0x8u;  // 0063B664 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0063B668 push ecx
    Push(c, c.esi);  // 0063B669 push esi
    W32(c.esp + 0x2Cu, 0x3u);  // 0063B66A mov dword ptr [esp+0x2C], 0x03
    CallAt(c, R32(0x922548u), 0x0063B678);  // 0063B672 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0063B678 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 0063B67B lea ecx, [esp+0x04]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0063B67F mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0063B68C);  // 0063B687 call 0x0011D640
    Push(c, 0x7F4E40u);  // 0063B68C push 0x7F4E40
    c.ecx = c.esp + 0xCu;  // 0063B691 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0063B69A);  // 0063B695 call 0x0011EB50
    Push(c, 0x0u);  // 0063B69A push 0x00
    Push(c, 0x0u);  // 0063B69C push 0x00
    Push(c, 0x0u);  // 0063B69E push 0x00
    c.edx = c.esp + 0x14u;  // 0063B6A0 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0063B6A4 push edx
    Push(c, c.esi);  // 0063B6A5 push esi
    W32(c.esp + 0x34u, 0x4u);  // 0063B6A6 mov dword ptr [esp+0x34], 0x04
    CallAt(c, R32(0x9221DCu), 0x0063B6B4);  // 0063B6AE call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0063B6B4 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0063B6B7 lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0063B6BB mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0063B6C8);  // 0063B6C3 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0063B6C8 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063B6CF jz 0x0063B6D6
        c.ecx = c.eax + 0x4u;  // 0063B6D1 lea ecx, [eax+0x04]
        goto loc_0063B6D8;  // 0063B6D4 jmp 0x0063B6D8
    }
    c.ecx = 0u;  // 0063B6D6 xor ecx, ecx
loc_0063B6D8:
    c.eax = 0xD981F7EBu;  // 0063B6D8 mov eax, 0xD981F7EB
    Push(c, c.eax);  // 0063B6DD push eax
    Push(c, c.ecx);  // 0063B6DE push ecx
    c.ecx = R32(c.ecx);  // 0063B6DF mov ecx, [ecx]
    c.eax = c.esp;  // 0063B6E1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0063B6E3 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0063B6E7 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0063B6EE);  // 0063B6E9 call 0x0011E570
    Push(c, c.esi);  // 0063B6EE push esi
    CallAt(c, R32(0x922540u), 0x0063B6F5);  // 0063B6EF call [0x00922540]
    c.ecx = R32(c.esp + 0x24u);  // 0063B6F5 mov ecx, [esp+0x24]
    c.esp = c.esp + 0xCu;  // 0063B6F9 add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 0063B6FC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0063B703 pop esi
    c.esp = c.esp + 0x20u;  // 0063B704 add esp, 0x20
    return Ret(c);  // 0063B707 ret
}

// BroLvl_pianlupo_DynArray_Resize_GetOrigin (00642D3A): calls DynArray_Resize, the script interface's ScrEnt_GetOrigin, Scr_StartThread_ent_hash_vec_i_i_f_f_f_f_hash_PIANLUPO, Scr_WaitFrames, Scr_Free; threads of BroScr_SpawnLoopSoundOrigin; in an SEH frame, its script strings released
void BroLvl_pianlupo_DynArray_Resize_GetOrigin(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ebx = c.ebx;  // 00642D3A lea ebx, [ebx]
loc_00642D40:
    c.eax = R32(0x921F04u);  // 00642D40 mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 00642D47 jz 0x00642D4E
        c.edi = c.eax + 0x4u;  // 00642D49 lea edi, [eax+0x04]
        goto loc_00642D50;  // 00642D4C jmp 0x00642D50
    }
    c.edi = 0u;  // 00642D4E xor edi, edi
loc_00642D50:
    if (c.esi < c.ecx) {  // 00642D52 jnb 0x00642D5D
        c.eax = R32(c.esp + 0x14u);  // 00642D54 mov eax, [esp+0x14]
        c.eax = c.eax + c.esi * 4;  // 00642D58 lea eax, [eax+esi*4]
        goto loc_00642D75;  // 00642D5B jmp 0x00642D75
    }
    c.eax = c.esi + 0x1u;  // 00642D5D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00642D60 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00642D63 push ecx
    Push(c, c.eax);  // 00642D64 push eax
    c.ecx = c.esp + 0x1Cu;  // 00642D65 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00642D6E);  // 00642D69 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00642D6E mov edx, [esp+0x14]
    c.eax = c.edx + c.esi * 4;  // 00642D72 lea eax, [edx+esi*4]
loc_00642D75:
    c.eax = R32(c.eax);  // 00642D75 mov eax, [eax]
    Push(c, c.eax);  // 00642D77 push eax
    c.ecx = c.esp + 0x30u;  // 00642D78 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00642D7C push ecx
    CallAt(c, R32(0x922B20u), 0x00642D83);  // 00642D7D call [0x00922B20]
    c.edx = R32(c.eax);  // 00642D83 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00642D85 mov ecx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 00642D88 add esp, 0x08
    W32(c.esp + 0x20u, c.edx);  // 00642D8B mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x8u);  // 00642D8F mov edx, [eax+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 00642D92 mov [esp+0x24], ecx
    c.eax = c.esp + 0x68u;  // 00642D96 lea eax, [esp+0x68]
    Push(c, c.eax);  // 00642D9A push eax
    W32(c.esp + 0x2Cu, c.edx);  // 00642D9B mov [esp+0x2C], edx
    c.ecx = c.esp + 0x68u;  // 00642D9F lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 00642DA3 push ecx
    c.edx = c.esp + 0x68u;  // 00642DA4 lea edx, [esp+0x68]
    Push(c, c.edx);  // 00642DA8 push edx
    c.eax = c.esp + 0x68u;  // 00642DA9 lea eax, [esp+0x68]
    Push(c, c.eax);  // 00642DAD push eax
    c.ecx = c.esp + 0x68u;  // 00642DAE lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 00642DB2 push ecx
    c.edx = c.esp + 0x68u;  // 00642DB3 lea edx, [esp+0x68]
    Push(c, c.edx);  // 00642DB7 push edx
    c.eax = c.esp + 0x68u;  // 00642DB8 lea eax, [esp+0x68]
    Push(c, c.eax);  // 00642DBC push eax
    c.ecx = c.esp + 0x3Cu;  // 00642DBD lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00642DC1 push ecx
    c.edx = c.esp + 0x2Cu;  // 00642DC2 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00642DC6 push edx
    Push(c, c.ecx);  // 00642DC7 push ecx
    c.ecx = R32(c.edi);  // 00642DC8 mov ecx, [edi]
    c.eax = c.esp;  // 00642DCA mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00642DCC mov [esp+0x38], esp
    Push(c, 0x1653B0u);  // 00642DD0 push 0x1653B0
    Push(c, c.ebx);  // 00642DD5 push ebx
    Push(c, c.ebx);  // 00642DD6 push ebx
    Push(c, c.ebx);  // 00642DD7 push ebx
    Push(c, c.ebx);  // 00642DD8 push ebx
    W32(c.eax, c.ecx);  // 00642DD9 mov [eax], ecx
    CallAt(c, 0x00660510, 0x00642DE0);  // 00642DDB call 0x00660510
    Push(c, c.ebx);  // 00642DE0 push ebx
    CallAt(c, 0x0011E540, 0x00642DE6);  // 00642DE1 call 0x0011E540
    c.ecx = R32(c.esp + 0x5Cu);  // 00642DE6 mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x40u;  // 00642DEA add esp, 0x40
    c.esi = c.esi + 1u;  // 00642DED inc esi
    c.eax = 0u;  // 00642DEE xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00642DF2 setl al
    if (c.eax != c.ebx) goto loc_00642D40;  // 00642DF7 jnz 0x00642D40
    c.eax = R32(c.esp + 0x14u);  // 00642DFD mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 00642E03 mov byte ptr [esp+0x40], bl
    if (ua != ub) {  // 00642E07 jz 0x00642E12
        Push(c, c.eax);  // 00642E09 push eax
        CallAt(c, 0x002F5E10, 0x00642E0F);  // 00642E0A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00642E0F add esp, 0x04
    }
    c.ecx = c.esp + 0x4Cu;  // 00642E12 lea ecx, [esp+0x4C]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00642E16 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00642E23);  // 00642E1E call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 00642E23 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 00642E27 pop edi
    c.esi = Pop(c);  // 00642E28 pop esi
    W32(c.fs_base, c.ecx);  // 00642E29 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00642E30 pop ebx
    c.esp = c.esp + 0x38u;  // 00642E31 add esp, 0x38
    return Ret(c);  // 00642E34 ret
}

// BroLvl_pianlupo_EndOn_GetZoneAtPoint (0064C920): calls the script interface's Scr_EndOn, the script interface's GScr_GetZoneAtPoint, Scr_WaitOnObject, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill
void BroLvl_pianlupo_EndOn_GetZoneAtPoint(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0064C920 push ebp
    c.ebp = c.esp;  // 0064C921 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0064C923 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x4Cu;  // 0064C926 sub esp, 0x4C
    c.eax = R32(0x921F04u);  // 0064C929 mov eax, [0x00921F04]
    ua = c.eax;
    Push(c, c.ebx);  // 0064C930 push ebx
    Push(c, c.esi);  // 0064C931 push esi
    Push(c, c.edi);  // 0064C932 push edi
    if (ua != 0) {  // 0064C933 jz 0x0064C93A
        c.eax = c.eax + 0x4u;  // 0064C935 add eax, 0x04
        goto loc_0064C93C;  // 0064C938 jmp 0x0064C93C
    }
    c.eax = 0u;  // 0064C93A xor eax, eax
loc_0064C93C:
    c.eax = R32(c.eax);  // 0064C93C mov eax, [eax]
    Push(c, 0xEB5AB27Bu);  // 0064C93E push 0xEB5AB27B
    Push(c, c.eax);  // 0064C943 push eax
    CallAt(c, R32(0x922188u), 0x0064C94A);  // 0064C944 call [0x00922188]
    Push(c, 0xC496C000u);  // 0064C94A push 0xC496C000
    Push(c, 0x46671000u);  // 0064C94F push 0x46671000
    Push(c, 0xC5D68800u);  // 0064C954 push 0xC5D68800
    CallAt(c, R32(0x92249Cu), 0x0064C95F);  // 0064C959 call [0x0092249C]
    Push(c, c.eax);  // 0064C95F push eax
    CallAt(c, 0x0011E780, 0x0064C965);  // 0064C960 call 0x0011E780
    c.esi = R32(c.ebp + 0x8u);  // 0064C965 mov esi, [ebp+0x08]
    c.esp = c.esp + 0x18u;  // 0064C968 add esp, 0x18
    W32(c.esp + 0x14u, 0xF36B76DEu);  // 0064C96B mov dword ptr [esp+0x14], 0xF36B76DE
    W32(c.esp + 0x10u, 0xC324C26u);  // 0064C973 mov dword ptr [esp+0x10], 0xC324C26
    c.ebx = 0x54E3B2B6u;  // 0064C97B mov ebx, 0x54E3B2B6
loc_0064C980:
    c.ecx = R32(0x921F04u);  // 0064C980 mov ecx, [0x00921F04]
    c.eax = c.esp + 0x10u;  // 0064C986 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0064C98A push eax
    c.ecx = c.ecx + 0x19Cu;  // 0064C98B add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0064C996);  // 0064C991 call 0x004641E0
    c.ecx = c.esp + 0x14u;  // 0064C996 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0064C99A push ecx
    c.edi = c.eax;  // 0064C99B mov edi, eax
    c.edx = c.esp + 0x10u;  // 0064C99D lea edx, [esp+0x10]
    Push(c, c.edx);  // 0064C9A1 push edx
    c.ecx = c.edi;  // 0064C9A2 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0064C9A9);  // 0064C9A4 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0064C9A9 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 0064C9AC mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 0064C9B2 jnz 0x0064C9DB
        c.eax = c.esp + 0x18u;  // 0064C9B4 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0064C9B8 push eax
        c.ecx = c.esp + 0x24u;  // 0064C9B9 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0064C9BD push ecx
        c.ecx = c.edi;  // 0064C9BE mov ecx, edi
        W32(c.esp + 0x20u, 0xF36B76DEu);  // 0064C9C0 mov dword ptr [esp+0x20], 0xF36B76DE
        W32(c.esp + 0x24u, 0x0u);  // 0064C9C8 mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x0064C9D5);  // 0064C9D0 call 0x004608A0
        c.eax = R32(c.eax);  // 0064C9D5 mov eax, [eax]
        W32(c.esp + 0xCu, c.eax);  // 0064C9D7 mov [esp+0x0C], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 0064C9DB mov edi, [eax+0x0C]
    c.edx = c.esp + 0x40u;  // 0064C9DE lea edx, [esp+0x40]
    Push(c, c.esi);  // 0064C9E2 push esi
    Push(c, c.edx);  // 0064C9E3 push edx
    CallAt(c, R32(0x922BA0u), 0x0064C9EA);  // 0064C9E4 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0064C9EA mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 0064C9EC mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064C9F0 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0064C9F3 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0064C9F7 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x54u;  // 0064C9FA lea ecx, [esp+0x54]
    Push(c, c.esi);  // 0064C9FE push esi
    Push(c, c.ecx);  // 0064C9FF push ecx
    W32(c.esp + 0x40u, c.eax);  // 0064CA00 mov [esp+0x40], eax
    CallAt(c, R32(0x922B20u), 0x0064CA0A);  // 0064CA04 call [0x00922B20]
    c.edx = R32(c.eax);  // 0064CA0A mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 0064CA0C mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 0064CA10 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 0064CA13 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 0064CA17 mov edx, [eax+0x08]
    Push(c, c.edi);  // 0064CA1A push edi
    c.eax = c.esp + 0x3Cu;  // 0064CA1B lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0064CA1F push eax
    c.ecx = c.esp + 0x4Cu;  // 0064CA20 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0064CA24 push ecx
    Push(c, 0x54E3B2B6u);  // 0064CA25 push 0x54E3B2B6
    Push(c, c.esi);  // 0064CA2A push esi
    W32(c.esp + 0x60u, c.edx);  // 0064CA2B mov [esp+0x60], edx
    CallAt(c, R32(0x9224C0u), 0x0064CA35);  // 0064CA2F call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0064CA35 add esp, 0x24
    Push(c, c.ebx);  // 0064CA38 push ebx
    Push(c, c.ecx);  // 0064CA39 push ecx
    c.eax = c.esp;  // 0064CA3A mov eax, esp
    W32(c.eax, c.esi);  // 0064CA3C mov [eax], esi
    CallAt(c, 0x0011E570, 0x0064CA43);  // 0064CA3E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0064CA43 add esp, 0x08
    goto loc_0064C980;  // 0064CA46 jmp 0x0064C980
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00604590) { decomp::BroLvl_pianlupo_Event8BunkerLines(ctx); }
DECOMP_FUNC(00607C10) { decomp::BroLvl_pianlupo_EndOn_GetAngles(ctx); }
DECOMP_FUNC(0060AB30) { decomp::BroLvl_pianlupo_EndOn_GetOrigin_end_medic_tracker(ctx); }
DECOMP_FUNC(0060AC90) { decomp::BroLvl_pianlupo_WaitTill_Wait_SQD_DEN_MVT_04_LetsGo(ctx); }
DECOMP_FUNC(0060AE10) { decomp::BroLvl_pianlupo_WaitTill_GetOrigin_stop_magic_bullet_shield(ctx); }
DECOMP_FUNC(0060B5B0) { decomp::BroLvl_pianlupo_GetCurrentZoneId_ScrHudElem_Set_04_black(ctx); }
DECOMP_FUNC(0060B7A0) { decomp::BroLvl_pianlupo_Ev3FenceKick(ctx); }
DECOMP_FUNC(0060E310) { decomp::BroLvl_pianlupo_Ev5TankFire(ctx); }
DECOMP_FUNC(006108E0) { decomp::BroLvl_pianlupo_EndOn_ScrEnt_GetTarget_targetname(ctx); }
DECOMP_FUNC(0061E74D) { decomp::BroLvl_pianlupo_DynArray_Resize_GetOrigin_61E74D(ctx); }
DECOMP_FUNC(00622B60) { decomp::BroLvl_pianlupo_EndOn_GetAI_axis(ctx); }
DECOMP_FUNC(00626970) { decomp::BroLvl_pianlupo_Wait_DynArray_Resize(ctx); }
DECOMP_FUNC(0063B580) { decomp::BroLvl_pianlupo_lupo_VehicleEventThread_SetModel_intro_truck1(ctx); }
DECOMP_FUNC(00642D3A) { decomp::BroLvl_pianlupo_DynArray_Resize_GetOrigin(ctx); }
DECOMP_FUNC(0064C920) { decomp::BroLvl_pianlupo_EndOn_GetZoneAtPoint(ctx); }
