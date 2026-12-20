// script / PROLOGUE mission section, agent 2 round 32: prologue level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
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

// BroLvl_prologue_FriendlyChainThink (0041BE80): calls the script interface's GScr_ObjectiveAddLocalizedWithPosition ("active"), the script interface's Scr_SetObjectiveState ("done"), the script interface's GScr_ObjectiveAddLocalizedWithPosition ("active"), the script interface's Scr_SetObjectiveState ("done"), the script interface's GScr_ObjectiveAddLocalizedWithPosition ("active"), the script interface's Scr_SetObjectiveState ("done"), the script interface's GScr_ObjectiveAddLocalizedWithPosition ("active"), the script interface's Scr_SetObjectiveState ("done"), ScrIface_CallVa2B4 ("active"), the script interface's Scr_SetObjectiveState ("done"), ScrIface_CallVa2B4 ("active"), the script interface's Scr_SetObjectiveState ("done"), ScrIface_CallVa2B4 ("active"), the script interface's Objective_SetOrigin (3 times), ScrIface_CallVa2B4 ("active"), the script interface's Scr_SetObjectiveState ("done"), the script interface's GScr_ObjectiveCurrent, the script interface's Objective_SetOrigin, the script interface's Scr_SetObjectiveState ("done"), ScrIface_CallVa2B4 ("active"), the script interface's Scr_SetObjectiveState ("done"), ScrCall_GScr_GetEntArray ("event4_use_bomb"), ScrCall_ScrEnt_GetOrigin ("active"), ScrIface_CallVa2B4, ScrIface_CallVa2B4 ("active") (2 times), the script interface's Scr_SetObjectiveState ("done"), the script interface's GScr_ObjectiveCurrent, the script interface's Objective_SetOrigin, the script interface's Scr_SetObjectiveState ("done") (2 times), ScrIface_CallVa2B4 ("active"), the script interface's Scr_SetObjectiveState ("done"), ScrIface_CallVa2B4 ("active"), the script interface's Scr_SetObjectiveState ("done"), ScrIface_CallVa2B4 ("active"), the script interface's GScr_ObjectiveCurrent; in an SEH frame, its script strings released
void BroLvl_prologue_FriendlyChainThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0041BE80 mov eax, fs:[0x00000000]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0041BE86 movss xmm0, dword ptr [esp+0x08]
    Push(c, 0xFFFFFFFFu);  // 0041BE8C push 0xFFFFFFFF
    Push(c, 0x33B1EEu);  // 0041BE8E push 0x33B1EE
    Push(c, c.eax);  // 0041BE93 push eax
    W32(c.fs_base, c.esp);  // 0041BE94 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0041BE9B sub esp, 0x20
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 0041BEA5 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.esi);  // 0041BEA9 push esi
    if (!EvenParity(ua & ub)) {  // 0041BEAA jp 0x0041BF3A
        Push(c, 0x83AECCu);  // 0041BEB0 push 0x83AECC
        c.ecx = c.esp + 0x3Cu;  // 0041BEB5 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041BEBE);  // 0041BEB9 call 0x0011EB50
        LoadSS(c, 0, R32(0x7F4E3Cu));  // 0041BEBE movss xmm0, dword ptr [0x007F4E3C]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0041BEC6 movss [esp+0x0C], xmm0
        c.eax = R32(c.esp + 0xCu);  // 0041BECC mov eax, [esp+0x0C]
        LoadSS(c, 0, R32(0x7F4E38u));  // 0041BED0 movss xmm0, dword ptr [0x007F4E38]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0041BED8 movss [esp+0x10], xmm0
        c.ecx = R32(c.esp + 0x10u);  // 0041BEDE mov ecx, [esp+0x10]
        LoadSS(c, 0, R32(0x7F4E34u));  // 0041BEE2 movss xmm0, dword ptr [0x007F4E34]
        W32(c.esp + 0x18u, c.eax);  // 0041BEEA mov [esp+0x18], eax
        c.eax = c.esp + 0x18u;  // 0041BEEE lea eax, [esp+0x18]
        Push(c, c.eax);  // 0041BEF2 push eax
        W32(c.esp + 0x20u, c.ecx);  // 0041BEF3 mov [esp+0x20], ecx
        Push(c, 0x9515D7F4u);  // 0041BEF7 push 0x9515D7F4
        c.ecx = c.esp + 0x40u;  // 0041BEFC lea ecx, [esp+0x40]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041BF00 movss [esp+0x1C], xmm0
        c.edx = R32(c.esp + 0x1Cu);  // 0041BF06 mov edx, [esp+0x1C]
        Push(c, c.ecx);  // 0041BF0A push ecx
        Push(c, 0x1u);  // 0041BF0B push 0x01
        W32(c.esp + 0x3Cu, 0x0u);  // 0041BF0D mov dword ptr [esp+0x3C], 0x00
        W32(c.esp + 0x30u, c.edx);  // 0041BF15 mov [esp+0x30], edx
        CallAt(c, R32(0x9222B4u), 0x0041BF1F);  // 0041BF19 call [0x009222B4]
        c.esp = c.esp + 0x10u;  // 0041BF1F add esp, 0x10
        c.ecx = c.esp + 0x38u;  // 0041BF22 lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0041BF26 mov dword ptr [esp+0x2C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0041BF33);  // 0041BF2E call 0x0011D640
        Push(c, 0x1u);  // 0041BF33 push 0x01
        goto loc_0041CCE1;  // 0041BF35 jmp 0x0041CCE1
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EBA8u)));  // 0041BF41 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041BF45 jp 0x0041C007
        Push(c, 0x83AE34u);  // 0041BF4B push 0x83AE34
        c.ecx = c.esp + 0x3Cu;  // 0041BF50 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041BF59);  // 0041BF54 call 0x0011EB50
        c.edx = c.esp + 0x38u;  // 0041BF59 lea edx, [esp+0x38]
        Push(c, c.edx);  // 0041BF5D push edx
        Push(c, 0x1u);  // 0041BF5E push 0x01
        W32(c.esp + 0x34u, 0x1u);  // 0041BF60 mov dword ptr [esp+0x34], 0x01
        CallAt(c, R32(0x9222BCu), 0x0041BF6E);  // 0041BF68 call [0x009222BC]
        c.esi = c.esi | 0xFFFFFFFFu;  // 0041BF6E or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0041BF71 add esp, 0x08
        c.ecx = c.esp + 0x38u;  // 0041BF74 lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, c.esi);  // 0041BF78 mov [esp+0x2C], esi
        CallAt(c, 0x0011D640, 0x0041BF81);  // 0041BF7C call 0x0011D640
        Push(c, 0x83AECCu);  // 0041BF81 push 0x83AECC
        c.ecx = c.esp + 0x3Cu;  // 0041BF86 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041BF8F);  // 0041BF8A call 0x0011EB50
        LoadSS(c, 0, R32(0x7F4E30u));  // 0041BF8F movss xmm0, dword ptr [0x007F4E30]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0041BF97 movss [esp+0x0C], xmm0
        c.eax = R32(c.esp + 0xCu);  // 0041BF9D mov eax, [esp+0x0C]
        LoadSS(c, 0, R32(0x7F4E2Cu));  // 0041BFA1 movss xmm0, dword ptr [0x007F4E2C]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0041BFA9 movss [esp+0x10], xmm0
        c.ecx = R32(c.esp + 0x10u);  // 0041BFAF mov ecx, [esp+0x10]
        LoadSS(c, 0, R32(0x83EF00u));  // 0041BFB3 movss xmm0, dword ptr [0x0083EF00]
        W32(c.esp + 0x18u, c.eax);  // 0041BFBB mov [esp+0x18], eax
        c.eax = c.esp + 0x18u;  // 0041BFBF lea eax, [esp+0x18]
        Push(c, c.eax);  // 0041BFC3 push eax
        W32(c.esp + 0x20u, c.ecx);  // 0041BFC4 mov [esp+0x20], ecx
        Push(c, 0x9515D7F7u);  // 0041BFC8 push 0x9515D7F7
        c.ecx = c.esp + 0x40u;  // 0041BFCD lea ecx, [esp+0x40]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041BFD1 movss [esp+0x1C], xmm0
        c.edx = R32(c.esp + 0x1Cu);  // 0041BFD7 mov edx, [esp+0x1C]
        Push(c, c.ecx);  // 0041BFDB push ecx
        Push(c, 0x2u);  // 0041BFDC push 0x02
        W32(c.esp + 0x3Cu, 0x2u);  // 0041BFDE mov dword ptr [esp+0x3C], 0x02
        W32(c.esp + 0x30u, c.edx);  // 0041BFE6 mov [esp+0x30], edx
        CallAt(c, R32(0x9222B4u), 0x0041BFF0);  // 0041BFEA call [0x009222B4]
        c.esp = c.esp + 0x10u;  // 0041BFF0 add esp, 0x10
        c.ecx = c.esp + 0x38u;  // 0041BFF3 lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, c.esi);  // 0041BFF7 mov [esp+0x2C], esi
        CallAt(c, 0x0011D640, 0x0041C000);  // 0041BFFB call 0x0011D640
        Push(c, 0x2u);  // 0041C000 push 0x02
        goto loc_0041CCE1;  // 0041C002 jmp 0x0041CCE1
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EC9Cu)));  // 0041C00E lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041C012 jp 0x0041C0D4
        Push(c, 0x83AE34u);  // 0041C018 push 0x83AE34
        c.ecx = c.esp + 0x3Cu;  // 0041C01D lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041C026);  // 0041C021 call 0x0011EB50
        c.edx = c.esp + 0x38u;  // 0041C026 lea edx, [esp+0x38]
        Push(c, c.edx);  // 0041C02A push edx
        Push(c, 0x2u);  // 0041C02B push 0x02
        W32(c.esp + 0x34u, 0x3u);  // 0041C02D mov dword ptr [esp+0x34], 0x03
        CallAt(c, R32(0x9222BCu), 0x0041C03B);  // 0041C035 call [0x009222BC]
        c.esi = c.esi | 0xFFFFFFFFu;  // 0041C03B or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0041C03E add esp, 0x08
        c.ecx = c.esp + 0x38u;  // 0041C041 lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, c.esi);  // 0041C045 mov [esp+0x2C], esi
        CallAt(c, 0x0011D640, 0x0041C04E);  // 0041C049 call 0x0011D640
        Push(c, 0x83AECCu);  // 0041C04E push 0x83AECC
        c.ecx = c.esp + 0x3Cu;  // 0041C053 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041C05C);  // 0041C057 call 0x0011EB50
        LoadSS(c, 0, R32(0x7F4E28u));  // 0041C05C movss xmm0, dword ptr [0x007F4E28]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0041C064 movss [esp+0x0C], xmm0
        c.eax = R32(c.esp + 0xCu);  // 0041C06A mov eax, [esp+0x0C]
        LoadSS(c, 0, R32(0x7F4E24u));  // 0041C06E movss xmm0, dword ptr [0x007F4E24]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0041C076 movss [esp+0x10], xmm0
        c.ecx = R32(c.esp + 0x10u);  // 0041C07C mov ecx, [esp+0x10]
        LoadSS(c, 0, R32(0x83EBE8u));  // 0041C080 movss xmm0, dword ptr [0x0083EBE8]
        W32(c.esp + 0x18u, c.eax);  // 0041C088 mov [esp+0x18], eax
        c.eax = c.esp + 0x18u;  // 0041C08C lea eax, [esp+0x18]
        Push(c, c.eax);  // 0041C090 push eax
        W32(c.esp + 0x20u, c.ecx);  // 0041C091 mov [esp+0x20], ecx
        Push(c, 0x9515D7F6u);  // 0041C095 push 0x9515D7F6
        c.ecx = c.esp + 0x40u;  // 0041C09A lea ecx, [esp+0x40]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041C09E movss [esp+0x1C], xmm0
        c.edx = R32(c.esp + 0x1Cu);  // 0041C0A4 mov edx, [esp+0x1C]
        Push(c, c.ecx);  // 0041C0A8 push ecx
        Push(c, 0x3u);  // 0041C0A9 push 0x03
        W32(c.esp + 0x3Cu, 0x4u);  // 0041C0AB mov dword ptr [esp+0x3C], 0x04
        W32(c.esp + 0x30u, c.edx);  // 0041C0B3 mov [esp+0x30], edx
        CallAt(c, R32(0x9222B4u), 0x0041C0BD);  // 0041C0B7 call [0x009222B4]
        c.esp = c.esp + 0x10u;  // 0041C0BD add esp, 0x10
        c.ecx = c.esp + 0x38u;  // 0041C0C0 lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, c.esi);  // 0041C0C4 mov [esp+0x2C], esi
        CallAt(c, 0x0011D640, 0x0041C0CD);  // 0041C0C8 call 0x0011D640
        Push(c, 0x3u);  // 0041C0CD push 0x03
        goto loc_0041CCE1;  // 0041C0CF jmp 0x0041CCE1
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x7BD0C8u)));  // 0041C0DB lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041C0DF jp 0x0041C1A1
        Push(c, 0x83AE34u);  // 0041C0E5 push 0x83AE34
        c.ecx = c.esp + 0x3Cu;  // 0041C0EA lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041C0F3);  // 0041C0EE call 0x0011EB50
        c.edx = c.esp + 0x38u;  // 0041C0F3 lea edx, [esp+0x38]
        Push(c, c.edx);  // 0041C0F7 push edx
        Push(c, 0x3u);  // 0041C0F8 push 0x03
        W32(c.esp + 0x34u, 0x5u);  // 0041C0FA mov dword ptr [esp+0x34], 0x05
        CallAt(c, R32(0x9222BCu), 0x0041C108);  // 0041C102 call [0x009222BC]
        c.esi = c.esi | 0xFFFFFFFFu;  // 0041C108 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0041C10B add esp, 0x08
        c.ecx = c.esp + 0x38u;  // 0041C10E lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, c.esi);  // 0041C112 mov [esp+0x2C], esi
        CallAt(c, 0x0011D640, 0x0041C11B);  // 0041C116 call 0x0011D640
        Push(c, 0x83AECCu);  // 0041C11B push 0x83AECC
        c.ecx = c.esp + 0x3Cu;  // 0041C120 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041C129);  // 0041C124 call 0x0011EB50
        LoadSS(c, 0, R32(0x7F4E20u));  // 0041C129 movss xmm0, dword ptr [0x007F4E20]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0041C131 movss [esp+0x0C], xmm0
        c.eax = R32(c.esp + 0xCu);  // 0041C137 mov eax, [esp+0x0C]
        LoadSS(c, 0, R32(0x7F4E1Cu));  // 0041C13B movss xmm0, dword ptr [0x007F4E1C]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0041C143 movss [esp+0x10], xmm0
        c.ecx = R32(c.esp + 0x10u);  // 0041C149 mov ecx, [esp+0x10]
        LoadSS(c, 0, R32(0x7F4E18u));  // 0041C14D movss xmm0, dword ptr [0x007F4E18]
        W32(c.esp + 0x18u, c.eax);  // 0041C155 mov [esp+0x18], eax
        c.eax = c.esp + 0x18u;  // 0041C159 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0041C15D push eax
        W32(c.esp + 0x20u, c.ecx);  // 0041C15E mov [esp+0x20], ecx
        Push(c, 0x9515D7F1u);  // 0041C162 push 0x9515D7F1
        c.ecx = c.esp + 0x40u;  // 0041C167 lea ecx, [esp+0x40]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041C16B movss [esp+0x1C], xmm0
        c.edx = R32(c.esp + 0x1Cu);  // 0041C171 mov edx, [esp+0x1C]
        Push(c, c.ecx);  // 0041C175 push ecx
        Push(c, 0x4u);  // 0041C176 push 0x04
        W32(c.esp + 0x3Cu, 0x6u);  // 0041C178 mov dword ptr [esp+0x3C], 0x06
        W32(c.esp + 0x30u, c.edx);  // 0041C180 mov [esp+0x30], edx
        CallAt(c, R32(0x9222B4u), 0x0041C18A);  // 0041C184 call [0x009222B4]
        c.esp = c.esp + 0x10u;  // 0041C18A add esp, 0x10
        c.ecx = c.esp + 0x38u;  // 0041C18D lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, c.esi);  // 0041C191 mov [esp+0x2C], esi
        CallAt(c, 0x0011D640, 0x0041C19A);  // 0041C195 call 0x0011D640
        Push(c, 0x4u);  // 0041C19A push 0x04
        goto loc_0041CCE1;  // 0041C19C jmp 0x0041CCE1
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83ECE8u)));  // 0041C1A8 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041C1AC jp 0x0041C269
        Push(c, 0x83AE34u);  // 0041C1B2 push 0x83AE34
        c.ecx = c.esp + 0x3Cu;  // 0041C1B7 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041C1C0);  // 0041C1BB call 0x0011EB50
        c.edx = c.esp + 0x38u;  // 0041C1C0 lea edx, [esp+0x38]
        Push(c, c.edx);  // 0041C1C4 push edx
        Push(c, 0x4u);  // 0041C1C5 push 0x04
        W32(c.esp + 0x34u, 0x7u);  // 0041C1C7 mov dword ptr [esp+0x34], 0x07
        CallAt(c, R32(0x9222BCu), 0x0041C1D5);  // 0041C1CF call [0x009222BC]
        c.esi = c.esi | 0xFFFFFFFFu;  // 0041C1D5 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0041C1D8 add esp, 0x08
        c.ecx = c.esp + 0x38u;  // 0041C1DB lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, c.esi);  // 0041C1DF mov [esp+0x2C], esi
        CallAt(c, 0x0011D640, 0x0041C1E8);  // 0041C1E3 call 0x0011D640
        Push(c, 0x83AECCu);  // 0041C1E8 push 0x83AECC
        c.ecx = c.esp + 0x3Cu;  // 0041C1ED lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041C1F6);  // 0041C1F1 call 0x0011EB50
        LoadSS(c, 0, R32(0x7F4E14u));  // 0041C1F6 movss xmm0, dword ptr [0x007F4E14]
        c.esp = c.esp - 0xCu;  // 0041C1FE sub esp, 0x0C
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0041C201 movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x83F184u));  // 0041C207 movss xmm0, dword ptr [0x0083F184]
        c.ecx = R32(c.esp + 0x18u);  // 0041C20F mov ecx, [esp+0x18]
        c.eax = c.esp;  // 0041C213 mov eax, esp
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041C215 movss [esp+0x1C], xmm0
        c.edx = R32(c.esp + 0x1Cu);  // 0041C21B mov edx, [esp+0x1C]
        LoadSS(c, 0, R32(0x83EEB0u));  // 0041C21F movss xmm0, dword ptr [0x0083EEB0]
        W32(c.eax, c.ecx);  // 0041C227 mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 0041C229 mov [eax+0x04], edx
        Push(c, 0x9515D7F0u);  // 0041C22C push 0x9515D7F0
        c.edx = c.esp + 0x48u;  // 0041C231 lea edx, [esp+0x48]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0041C235 movss [esp+0x24], xmm0
        c.ecx = R32(c.esp + 0x24u);  // 0041C23B mov ecx, [esp+0x24]
        Push(c, c.edx);  // 0041C23F push edx
        Push(c, 0x5u);  // 0041C240 push 0x05
        W32(c.esp + 0x44u, 0x8u);  // 0041C242 mov dword ptr [esp+0x44], 0x08
        W32(c.eax + 0x8u, c.ecx);  // 0041C24A mov [eax+0x08], ecx
        CallAt(c, 0x0011A730, 0x0041C252);  // 0041C24D call 0x0011A730
        c.esp = c.esp + 0x18u;  // 0041C252 add esp, 0x18
        c.ecx = c.esp + 0x38u;  // 0041C255 lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, c.esi);  // 0041C259 mov [esp+0x2C], esi
        CallAt(c, 0x0011D640, 0x0041C262);  // 0041C25D call 0x0011D640
        Push(c, 0x5u);  // 0041C262 push 0x05
        goto loc_0041CCE1;  // 0041C264 jmp 0x0041CCE1
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83ECD0u)));  // 0041C270 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041C274 jp 0x0041C331
        Push(c, 0x83AE34u);  // 0041C27A push 0x83AE34
        c.ecx = c.esp + 0x3Cu;  // 0041C27F lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041C288);  // 0041C283 call 0x0011EB50
        c.eax = c.esp + 0x38u;  // 0041C288 lea eax, [esp+0x38]
        Push(c, c.eax);  // 0041C28C push eax
        Push(c, 0x5u);  // 0041C28D push 0x05
        W32(c.esp + 0x34u, 0x9u);  // 0041C28F mov dword ptr [esp+0x34], 0x09
        CallAt(c, R32(0x9222BCu), 0x0041C29D);  // 0041C297 call [0x009222BC]
        c.esi = c.esi | 0xFFFFFFFFu;  // 0041C29D or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0041C2A0 add esp, 0x08
        c.ecx = c.esp + 0x38u;  // 0041C2A3 lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, c.esi);  // 0041C2A7 mov [esp+0x2C], esi
        CallAt(c, 0x0011D640, 0x0041C2B0);  // 0041C2AB call 0x0011D640
        Push(c, 0x83AECCu);  // 0041C2B0 push 0x83AECC
        c.ecx = c.esp + 0x3Cu;  // 0041C2B5 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041C2BE);  // 0041C2B9 call 0x0011EB50
        LoadSS(c, 0, R32(0x7F4E10u));  // 0041C2BE movss xmm0, dword ptr [0x007F4E10]
        c.esp = c.esp - 0xCu;  // 0041C2C6 sub esp, 0x0C
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0041C2C9 movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x7F4E0Cu));  // 0041C2CF movss xmm0, dword ptr [0x007F4E0C]
        c.edx = R32(c.esp + 0x18u);  // 0041C2D7 mov edx, [esp+0x18]
        c.ecx = c.esp;  // 0041C2DB mov ecx, esp
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041C2DD movss [esp+0x1C], xmm0
        c.eax = R32(c.esp + 0x1Cu);  // 0041C2E3 mov eax, [esp+0x1C]
        LoadSS(c, 0, R32(0x7F4E08u));  // 0041C2E7 movss xmm0, dword ptr [0x007F4E08]
        W32(c.ecx, c.edx);  // 0041C2EF mov [ecx], edx
        W32(c.ecx + 0x4u, c.eax);  // 0041C2F1 mov [ecx+0x04], eax
        Push(c, 0x9515D7F3u);  // 0041C2F4 push 0x9515D7F3
        c.eax = c.esp + 0x48u;  // 0041C2F9 lea eax, [esp+0x48]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0041C2FD movss [esp+0x24], xmm0
        c.edx = R32(c.esp + 0x24u);  // 0041C303 mov edx, [esp+0x24]
        Push(c, c.eax);  // 0041C307 push eax
        Push(c, 0x6u);  // 0041C308 push 0x06
        W32(c.esp + 0x44u, 0xAu);  // 0041C30A mov dword ptr [esp+0x44], 0x0A
        W32(c.ecx + 0x8u, c.edx);  // 0041C312 mov [ecx+0x08], edx
        CallAt(c, 0x0011A730, 0x0041C31A);  // 0041C315 call 0x0011A730
        c.esp = c.esp + 0x18u;  // 0041C31A add esp, 0x18
        c.ecx = c.esp + 0x38u;  // 0041C31D lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, c.esi);  // 0041C321 mov [esp+0x2C], esi
        CallAt(c, 0x0011D640, 0x0041C32A);  // 0041C325 call 0x0011D640
        Push(c, 0x6u);  // 0041C32A push 0x06
        goto loc_0041CCE1;  // 0041C32C jmp 0x0041CCE1
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83F1F8u)));  // 0041C338 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041C33C jp 0x0041C3F9
        Push(c, 0x83AE34u);  // 0041C342 push 0x83AE34
        c.ecx = c.esp + 0x3Cu;  // 0041C347 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041C350);  // 0041C34B call 0x0011EB50
        c.ecx = c.esp + 0x38u;  // 0041C350 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 0041C354 push ecx
        Push(c, 0x6u);  // 0041C355 push 0x06
        W32(c.esp + 0x34u, 0xBu);  // 0041C357 mov dword ptr [esp+0x34], 0x0B
        CallAt(c, R32(0x9222BCu), 0x0041C365);  // 0041C35F call [0x009222BC]
        c.esi = c.esi | 0xFFFFFFFFu;  // 0041C365 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0041C368 add esp, 0x08
        c.ecx = c.esp + 0x38u;  // 0041C36B lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, c.esi);  // 0041C36F mov [esp+0x2C], esi
        CallAt(c, 0x0011D640, 0x0041C378);  // 0041C373 call 0x0011D640
        Push(c, 0x83AECCu);  // 0041C378 push 0x83AECC
        c.ecx = c.esp + 0x3Cu;  // 0041C37D lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041C386);  // 0041C381 call 0x0011EB50
        LoadSS(c, 0, R32(0x7F4E04u));  // 0041C386 movss xmm0, dword ptr [0x007F4E04]
        c.esp = c.esp - 0xCu;  // 0041C38E sub esp, 0x0C
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0041C391 movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x7F4E00u));  // 0041C397 movss xmm0, dword ptr [0x007F4E00]
        c.eax = R32(c.esp + 0x18u);  // 0041C39F mov eax, [esp+0x18]
        c.edx = c.esp;  // 0041C3A3 mov edx, esp
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041C3A5 movss [esp+0x1C], xmm0
        c.ecx = R32(c.esp + 0x1Cu);  // 0041C3AB mov ecx, [esp+0x1C]
        LoadSS(c, 0, R32(0x7F4DFCu));  // 0041C3AF movss xmm0, dword ptr [0x007F4DFC]
        W32(c.edx, c.eax);  // 0041C3B7 mov [edx], eax
        W32(c.edx + 0x4u, c.ecx);  // 0041C3B9 mov [edx+0x04], ecx
        Push(c, 0x9515D7F2u);  // 0041C3BC push 0x9515D7F2
        c.ecx = c.esp + 0x48u;  // 0041C3C1 lea ecx, [esp+0x48]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0041C3C5 movss [esp+0x24], xmm0
        c.eax = R32(c.esp + 0x24u);  // 0041C3CB mov eax, [esp+0x24]
        Push(c, c.ecx);  // 0041C3CF push ecx
        Push(c, 0x7u);  // 0041C3D0 push 0x07
        W32(c.esp + 0x44u, 0xCu);  // 0041C3D2 mov dword ptr [esp+0x44], 0x0C
        W32(c.edx + 0x8u, c.eax);  // 0041C3DA mov [edx+0x08], eax
        CallAt(c, 0x0011A730, 0x0041C3E2);  // 0041C3DD call 0x0011A730
        c.esp = c.esp + 0x18u;  // 0041C3E2 add esp, 0x18
        c.ecx = c.esp + 0x38u;  // 0041C3E5 lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, c.esi);  // 0041C3E9 mov [esp+0x2C], esi
        CallAt(c, 0x0011D640, 0x0041C3F2);  // 0041C3ED call 0x0011D640
        Push(c, 0x7u);  // 0041C3F2 push 0x07
        goto loc_0041CCE1;  // 0041C3F4 jmp 0x0041CCE1
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x7F4DF8u)));  // 0041C400 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041C404 jp 0x0041C450
        LoadSS(c, 0, R32(0x7F4DF4u));  // 0041C406 movss xmm0, dword ptr [0x007F4DF4]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0041C40E movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x7F4DF0u));  // 0041C414 movss xmm0, dword ptr [0x007F4DF0]
        c.edx = c.esp + 0x18u;  // 0041C41C lea edx, [esp+0x18]
        Push(c, c.edx);  // 0041C420 push edx
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0041C421 movss [esp+0x20], xmm0
        LoadSS(c, 0, R32(0x7F4DECu));  // 0041C427 movss xmm0, dword ptr [0x007F4DEC]
        Push(c, 0x7u);  // 0041C42F push 0x07
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0041C431 movss [esp+0x28], xmm0
        CallAt(c, R32(0x9222CCu), 0x0041C43D);  // 0041C437 call [0x009222CC]
        c.esp = c.esp + 0x8u;  // 0041C43D add esp, 0x08
        c.ecx = R32(c.esp + 0x24u);  // 0041C440 mov ecx, [esp+0x24]
        W32(c.fs_base, c.ecx);  // 0041C444 mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 0041C44B pop esi
        c.esp = c.esp + 0x2Cu;  // 0041C44C add esp, 0x2C
        return Ret(c);  // 0041C44F ret
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x7F4DE8u)));  // 0041C457 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041C45B jp 0x0041C4A7
        LoadSS(c, 0, R32(0x7F4DE4u));  // 0041C45D movss xmm0, dword ptr [0x007F4DE4]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0041C465 movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x7F4DE0u));  // 0041C46B movss xmm0, dword ptr [0x007F4DE0]
        c.eax = c.esp + 0x18u;  // 0041C473 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0041C477 push eax
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0041C478 movss [esp+0x20], xmm0
        LoadSS(c, 0, R32(0x83ECD8u));  // 0041C47E movss xmm0, dword ptr [0x0083ECD8]
        Push(c, 0x7u);  // 0041C486 push 0x07
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0041C488 movss [esp+0x28], xmm0
        CallAt(c, R32(0x9222CCu), 0x0041C494);  // 0041C48E call [0x009222CC]
        c.esp = c.esp + 0x8u;  // 0041C494 add esp, 0x08
        c.ecx = R32(c.esp + 0x24u);  // 0041C497 mov ecx, [esp+0x24]
        W32(c.fs_base, c.ecx);  // 0041C49B mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 0041C4A2 pop esi
        c.esp = c.esp + 0x2Cu;  // 0041C4A3 add esp, 0x2C
        return Ret(c);  // 0041C4A6 ret
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x7F4DDCu)));  // 0041C4AE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0041C4FE;  // 0041C4B2 jp 0x0041C4FE
    LoadSS(c, 0, R32(0x7F4DD8u));  // 0041C4B4 movss xmm0, dword ptr [0x007F4DD8]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0041C4BC movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x7F4DD4u));  // 0041C4C2 movss xmm0, dword ptr [0x007F4DD4]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041C4CA movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83ECD8u));  // 0041C4D0 movss xmm0, dword ptr [0x0083ECD8]
loc_0041C4D8:
    c.ecx = c.esp + 0x18u;  // 0041C4D8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0041C4DC push ecx
    Push(c, 0x7u);  // 0041C4DD push 0x07
loc_0041C4DF:
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0041C4DF movss [esp+0x28], xmm0
    CallAt(c, R32(0x9222CCu), 0x0041C4EB);  // 0041C4E5 call [0x009222CC]
    c.esp = c.esp + 0x8u;  // 0041C4EB add esp, 0x08
    c.ecx = R32(c.esp + 0x24u);  // 0041C4EE mov ecx, [esp+0x24]
    W32(c.fs_base, c.ecx);  // 0041C4F2 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0041C4F9 pop esi
    c.esp = c.esp + 0x2Cu;  // 0041C4FA add esp, 0x2C
    return Ret(c);  // 0041C4FD ret
loc_0041C4FE:
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83ED78u)));  // 0041C505 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041C509 jp 0x0041C594
        Push(c, 0x83AECCu);  // 0041C50F push 0x83AECC
        c.ecx = c.esp + 0x3Cu;  // 0041C514 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041C51D);  // 0041C518 call 0x0011EB50
        LoadSS(c, 0, R32(0x7F4DD0u));  // 0041C51D movss xmm0, dword ptr [0x007F4DD0]
        c.esp = c.esp - 0xCu;  // 0041C525 sub esp, 0x0C
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0041C528 movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x7F4DCCu));  // 0041C52E movss xmm0, dword ptr [0x007F4DCC]
        c.eax = R32(c.esp + 0x18u);  // 0041C536 mov eax, [esp+0x18]
        c.edx = c.esp;  // 0041C53A mov edx, esp
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041C53C movss [esp+0x1C], xmm0
        c.ecx = R32(c.esp + 0x1Cu);  // 0041C542 mov ecx, [esp+0x1C]
        LoadSS(c, 0, R32(0x83EE38u));  // 0041C546 movss xmm0, dword ptr [0x0083EE38]
        W32(c.edx, c.eax);  // 0041C54E mov [edx], eax
        W32(c.edx + 0x4u, c.ecx);  // 0041C550 mov [edx+0x04], ecx
        Push(c, 0x9515D7FDu);  // 0041C553 push 0x9515D7FD
        c.ecx = c.esp + 0x48u;  // 0041C558 lea ecx, [esp+0x48]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0041C55C movss [esp+0x24], xmm0
        c.eax = R32(c.esp + 0x24u);  // 0041C562 mov eax, [esp+0x24]
        Push(c, c.ecx);  // 0041C566 push ecx
        Push(c, 0x8u);  // 0041C567 push 0x08
        W32(c.esp + 0x44u, 0xDu);  // 0041C569 mov dword ptr [esp+0x44], 0x0D
        W32(c.edx + 0x8u, c.eax);  // 0041C571 mov [edx+0x08], eax
        CallAt(c, 0x0011A730, 0x0041C579);  // 0041C574 call 0x0011A730
        c.esp = c.esp + 0x18u;  // 0041C579 add esp, 0x18
        c.ecx = c.esp + 0x38u;  // 0041C57C lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0041C580 mov dword ptr [esp+0x2C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0041C58D);  // 0041C588 call 0x0011D640
        Push(c, 0x8u);  // 0041C58D push 0x08
        goto loc_0041CCE1;  // 0041C58F jmp 0x0041CCE1
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x7F4DC8u)));  // 0041C59B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041C59F jp 0x0041C62E
        Push(c, 0x83AE34u);  // 0041C5A5 push 0x83AE34
        c.ecx = c.esp + 0x3Cu;  // 0041C5AA lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041C5B3);  // 0041C5AE call 0x0011EB50
        c.edx = c.esp + 0x38u;  // 0041C5B3 lea edx, [esp+0x38]
        Push(c, c.edx);  // 0041C5B7 push edx
        Push(c, 0x8u);  // 0041C5B8 push 0x08
        W32(c.esp + 0x34u, 0xEu);  // 0041C5BA mov dword ptr [esp+0x34], 0x0E
        CallAt(c, R32(0x9222BCu), 0x0041C5C8);  // 0041C5C2 call [0x009222BC]
        c.esp = c.esp + 0x8u;  // 0041C5C8 add esp, 0x08
        c.ecx = c.esp + 0x38u;  // 0041C5CB lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0041C5CF mov dword ptr [esp+0x2C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0041C5DC);  // 0041C5D7 call 0x0011D640
        Push(c, 0x7u);  // 0041C5DC push 0x07
        CallAt(c, R32(0x9222D0u), 0x0041C5E4);  // 0041C5DE call [0x009222D0]
        LoadSS(c, 0, R32(0x7F4DC4u));  // 0041C5E4 movss xmm0, dword ptr [0x007F4DC4]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041C5EC movss [esp+0x1C], xmm0
        LoadSS(c, 0, R32(0x7F4DC0u));  // 0041C5F2 movss xmm0, dword ptr [0x007F4DC0]
        c.eax = c.esp + 0x1Cu;  // 0041C5FA lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0041C5FE push eax
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0041C5FF movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(0x83EBB8u));  // 0041C605 movss xmm0, dword ptr [0x0083EBB8]
        Push(c, 0x7u);  // 0041C60D push 0x07
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0041C60F movss [esp+0x2C], xmm0
        CallAt(c, R32(0x9222CCu), 0x0041C61B);  // 0041C615 call [0x009222CC]
        c.esp = c.esp + 0xCu;  // 0041C61B add esp, 0x0C
        c.ecx = R32(c.esp + 0x24u);  // 0041C61E mov ecx, [esp+0x24]
        W32(c.fs_base, c.ecx);  // 0041C622 mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 0041C629 pop esi
        c.esp = c.esp + 0x2Cu;  // 0041C62A add esp, 0x2C
        return Ret(c);  // 0041C62D ret
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x7F4DBCu)));  // 0041C635 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041C639 jp 0x0041C664
        LoadSS(c, 0, R32(0x7F4DB8u));  // 0041C63B movss xmm0, dword ptr [0x007F4DB8]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0041C643 movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x7F4DB4u));  // 0041C649 movss xmm0, dword ptr [0x007F4DB4]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041C651 movss [esp+0x1C], xmm0
        LoadSS(c, 0, R32(0x83EBB8u));  // 0041C657 movss xmm0, dword ptr [0x0083EBB8]
        goto loc_0041C4D8;  // 0041C65F jmp 0x0041C4D8
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EEF8u)));  // 0041C66B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041C66F jp 0x0041C72C
        Push(c, 0x83AE34u);  // 0041C675 push 0x83AE34
        c.ecx = c.esp + 0x3Cu;  // 0041C67A lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041C683);  // 0041C67E call 0x0011EB50
        c.edx = c.esp + 0x38u;  // 0041C683 lea edx, [esp+0x38]
        Push(c, c.edx);  // 0041C687 push edx
        Push(c, 0x7u);  // 0041C688 push 0x07
        W32(c.esp + 0x34u, 0xFu);  // 0041C68A mov dword ptr [esp+0x34], 0x0F
        CallAt(c, R32(0x9222BCu), 0x0041C698);  // 0041C692 call [0x009222BC]
        c.esi = c.esi | 0xFFFFFFFFu;  // 0041C698 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0041C69B add esp, 0x08
        c.ecx = c.esp + 0x38u;  // 0041C69E lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, c.esi);  // 0041C6A2 mov [esp+0x2C], esi
        CallAt(c, 0x0011D640, 0x0041C6AB);  // 0041C6A6 call 0x0011D640
        Push(c, 0x83AECCu);  // 0041C6AB push 0x83AECC
        c.ecx = c.esp + 0x3Cu;  // 0041C6B0 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041C6B9);  // 0041C6B4 call 0x0011EB50
        LoadSS(c, 0, R32(0x7F4DB0u));  // 0041C6B9 movss xmm0, dword ptr [0x007F4DB0]
        c.esp = c.esp - 0xCu;  // 0041C6C1 sub esp, 0x0C
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0041C6C4 movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x7F4DACu));  // 0041C6CA movss xmm0, dword ptr [0x007F4DAC]
        c.ecx = R32(c.esp + 0x18u);  // 0041C6D2 mov ecx, [esp+0x18]
        c.eax = c.esp;  // 0041C6D6 mov eax, esp
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041C6D8 movss [esp+0x1C], xmm0
        c.edx = R32(c.esp + 0x1Cu);  // 0041C6DE mov edx, [esp+0x1C]
        LoadSS(c, 0, R32(0x83EBB8u));  // 0041C6E2 movss xmm0, dword ptr [0x0083EBB8]
        W32(c.eax, c.ecx);  // 0041C6EA mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 0041C6EC mov [eax+0x04], edx
        Push(c, 0x9515D7FCu);  // 0041C6EF push 0x9515D7FC
        c.edx = c.esp + 0x48u;  // 0041C6F4 lea edx, [esp+0x48]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0041C6F8 movss [esp+0x24], xmm0
        c.ecx = R32(c.esp + 0x24u);  // 0041C6FE mov ecx, [esp+0x24]
        Push(c, c.edx);  // 0041C702 push edx
        Push(c, 0x9u);  // 0041C703 push 0x09
        W32(c.esp + 0x44u, 0x10u);  // 0041C705 mov dword ptr [esp+0x44], 0x10
        W32(c.eax + 0x8u, c.ecx);  // 0041C70D mov [eax+0x08], ecx
        CallAt(c, 0x0011A730, 0x0041C715);  // 0041C710 call 0x0011A730
        c.esp = c.esp + 0x18u;  // 0041C715 add esp, 0x18
        c.ecx = c.esp + 0x38u;  // 0041C718 lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, c.esi);  // 0041C71C mov [esp+0x2C], esi
        CallAt(c, 0x0011D640, 0x0041C725);  // 0041C720 call 0x0011D640
        Push(c, 0x9u);  // 0041C725 push 0x09
        goto loc_0041CCE1;  // 0041C727 jmp 0x0041CCE1
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB98u)));  // 0041C733 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041C737 jp 0x0041C811
        Push(c, 0x83AE34u);  // 0041C73D push 0x83AE34
        c.ecx = c.esp + 0x3Cu;  // 0041C742 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041C74B);  // 0041C746 call 0x0011EB50
        c.eax = c.esp + 0x38u;  // 0041C74B lea eax, [esp+0x38]
        Push(c, c.eax);  // 0041C74F push eax
        Push(c, 0x9u);  // 0041C750 push 0x09
        W32(c.esp + 0x34u, 0x11u);  // 0041C752 mov dword ptr [esp+0x34], 0x11
        CallAt(c, R32(0x9222BCu), 0x0041C760);  // 0041C75A call [0x009222BC]
        c.esi = c.esi | 0xFFFFFFFFu;  // 0041C760 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0041C763 add esp, 0x08
        c.ecx = c.esp + 0x38u;  // 0041C766 lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, c.esi);  // 0041C76A mov [esp+0x2C], esi
        CallAt(c, 0x0011D640, 0x0041C773);  // 0041C76E call 0x0011D640
        Push(c, 0x7F4D9Cu);  // 0041C773 push 0x7F4D9C
        c.ecx = c.esp + 0x3Cu;  // 0041C778 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041C781);  // 0041C77C call 0x0011EB50
        Push(c, 0x0u);  // 0041C781 push 0x00
        c.eax = 0xD786B4Cu;  // 0041C783 mov eax, 0xD786B4C
        Push(c, c.eax);  // 0041C788 push eax
        c.ecx = c.esp + 0x40u;  // 0041C789 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 0041C78D push ecx
        c.edx = c.esp + 0x14u;  // 0041C78E lea edx, [esp+0x14]
        Push(c, c.edx);  // 0041C792 push edx
        W32(c.esp + 0x3Cu, 0x12u);  // 0041C793 mov dword ptr [esp+0x3C], 0x12
        CallAt(c, 0x0011A2E0, 0x0041C7A0);  // 0041C79B call 0x0011A2E0
        c.esp = c.esp + 0x10u;  // 0041C7A0 add esp, 0x10
        c.ecx = c.esp + 0x38u;  // 0041C7A3 lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, c.esi);  // 0041C7A7 mov [esp+0x2C], esi
        CallAt(c, 0x0011D640, 0x0041C7B0);  // 0041C7AB call 0x0011D640
        Push(c, 0x83AECCu);  // 0041C7B0 push 0x83AECC
        c.ecx = c.esp + 0x3Cu;  // 0041C7B5 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041C7BE);  // 0041C7B9 call 0x0011EB50
        c.eax = c.esp + 0x18u;  // 0041C7BE lea eax, [esp+0x18]
        Push(c, c.eax);  // 0041C7C2 push eax
        c.ecx = c.esp + 0xCu;  // 0041C7C3 lea ecx, [esp+0x0C]
        W32(c.esp + 0x30u, 0x13u);  // 0041C7C7 mov dword ptr [esp+0x30], 0x13
        CallAt(c, 0x00119DA0, 0x0041C7D4);  // 0041C7CF call 0x00119DA0
        c.edx = R32(c.eax);  // 0041C7D4 mov edx, [eax]
        c.esp = c.esp - 0xCu;  // 0041C7D6 sub esp, 0x0C
        c.ecx = c.esp;  // 0041C7D9 mov ecx, esp
        W32(c.ecx, c.edx);  // 0041C7DB mov [ecx], edx
        c.edx = R32(c.eax + 0x4u);  // 0041C7DD mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0041C7E0 mov eax, [eax+0x08]
        W32(c.ecx + 0x4u, c.edx);  // 0041C7E3 mov [ecx+0x04], edx
        W32(c.ecx + 0x8u, c.eax);  // 0041C7E6 mov [ecx+0x08], eax
        Push(c, 0xA2BAFEA2u);  // 0041C7E9 push 0xA2BAFEA2
        c.ecx = c.esp + 0x48u;  // 0041C7EE lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 0041C7F2 push ecx
        Push(c, 0xAu);  // 0041C7F3 push 0x0A
        CallAt(c, 0x0011A730, 0x0041C7FA);  // 0041C7F5 call 0x0011A730
        c.esp = c.esp + 0x18u;  // 0041C7FA add esp, 0x18
        c.ecx = c.esp + 0x38u;  // 0041C7FD lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, c.esi);  // 0041C801 mov [esp+0x2C], esi
        CallAt(c, 0x0011D640, 0x0041C80A);  // 0041C805 call 0x0011D640
        Push(c, 0xAu);  // 0041C80A push 0x0A
        goto loc_0041CCE1;  // 0041C80C jmp 0x0041CCE1
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x7F4D98u)));  // 0041C818 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041C81C jp 0x0041C8A7
        Push(c, 0x83AECCu);  // 0041C822 push 0x83AECC
        c.ecx = c.esp + 0x3Cu;  // 0041C827 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041C830);  // 0041C82B call 0x0011EB50
        LoadSS(c, 0, R32(0x7F4D94u));  // 0041C830 movss xmm0, dword ptr [0x007F4D94]
        c.esp = c.esp - 0xCu;  // 0041C838 sub esp, 0x0C
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0041C83B movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x83F27Cu));  // 0041C841 movss xmm0, dword ptr [0x0083F27C]
        c.eax = R32(c.esp + 0x18u);  // 0041C849 mov eax, [esp+0x18]
        c.edx = c.esp;  // 0041C84D mov edx, esp
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041C84F movss [esp+0x1C], xmm0
        c.ecx = R32(c.esp + 0x1Cu);  // 0041C855 mov ecx, [esp+0x1C]
        LoadSS(c, 0, R32(0x83EBB8u));  // 0041C859 movss xmm0, dword ptr [0x0083EBB8]
        W32(c.edx, c.eax);  // 0041C861 mov [edx], eax
        W32(c.edx + 0x4u, c.ecx);  // 0041C863 mov [edx+0x04], ecx
        Push(c, 0xA2BAFEA3u);  // 0041C866 push 0xA2BAFEA3
        c.ecx = c.esp + 0x48u;  // 0041C86B lea ecx, [esp+0x48]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0041C86F movss [esp+0x24], xmm0
        c.eax = R32(c.esp + 0x24u);  // 0041C875 mov eax, [esp+0x24]
        Push(c, c.ecx);  // 0041C879 push ecx
        Push(c, 0xBu);  // 0041C87A push 0x0B
        W32(c.esp + 0x44u, 0x14u);  // 0041C87C mov dword ptr [esp+0x44], 0x14
        W32(c.edx + 0x8u, c.eax);  // 0041C884 mov [edx+0x08], eax
        CallAt(c, 0x0011A730, 0x0041C88C);  // 0041C887 call 0x0011A730
        c.esp = c.esp + 0x18u;  // 0041C88C add esp, 0x18
        c.ecx = c.esp + 0x38u;  // 0041C88F lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0041C893 mov dword ptr [esp+0x2C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0041C8A0);  // 0041C89B call 0x0011D640
        Push(c, 0xBu);  // 0041C8A0 push 0x0B
        goto loc_0041CCE1;  // 0041C8A2 jmp 0x0041CCE1
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x7F4D90u)));  // 0041C8AE lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041C8B2 jp 0x0041C8E4
        LoadSS(c, 0, R32(0x7F4D8Cu));  // 0041C8B4 movss xmm0, dword ptr [0x007F4D8C]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0041C8BC movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x7F4D88u));  // 0041C8C2 movss xmm0, dword ptr [0x007F4D88]
        c.edx = c.esp + 0x18u;  // 0041C8CA lea edx, [esp+0x18]
        Push(c, c.edx);  // 0041C8CE push edx
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0041C8CF movss [esp+0x20], xmm0
        LoadSS(c, 0, R32(0x83EF28u));  // 0041C8D5 movss xmm0, dword ptr [0x0083EF28]
        Push(c, 0xBu);  // 0041C8DD push 0x0B
        goto loc_0041C4DF;  // 0041C8DF jmp 0x0041C4DF
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83ECCCu)));  // 0041C8EB lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041C8EF jp 0x0041C97A
        Push(c, 0x83AECCu);  // 0041C8F5 push 0x83AECC
        c.ecx = c.esp + 0x3Cu;  // 0041C8FA lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041C903);  // 0041C8FE call 0x0011EB50
        LoadSS(c, 0, R32(0x7F4D84u));  // 0041C903 movss xmm0, dword ptr [0x007F4D84]
        c.esp = c.esp - 0xCu;  // 0041C90B sub esp, 0x0C
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0041C90E movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x7F4D80u));  // 0041C914 movss xmm0, dword ptr [0x007F4D80]
        c.ecx = R32(c.esp + 0x18u);  // 0041C91C mov ecx, [esp+0x18]
        c.eax = c.esp;  // 0041C920 mov eax, esp
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041C922 movss [esp+0x1C], xmm0
        c.edx = R32(c.esp + 0x1Cu);  // 0041C928 mov edx, [esp+0x1C]
        LoadSS(c, 0, R32(0x7F4D7Cu));  // 0041C92C movss xmm0, dword ptr [0x007F4D7C]
        W32(c.eax, c.ecx);  // 0041C934 mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 0041C936 mov [eax+0x04], edx
        Push(c, 0xA2BAFEA0u);  // 0041C939 push 0xA2BAFEA0
        c.edx = c.esp + 0x48u;  // 0041C93E lea edx, [esp+0x48]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0041C942 movss [esp+0x24], xmm0
        c.ecx = R32(c.esp + 0x24u);  // 0041C948 mov ecx, [esp+0x24]
        Push(c, c.edx);  // 0041C94C push edx
        Push(c, 0xCu);  // 0041C94D push 0x0C
        W32(c.esp + 0x44u, 0x15u);  // 0041C94F mov dword ptr [esp+0x44], 0x15
        W32(c.eax + 0x8u, c.ecx);  // 0041C957 mov [eax+0x08], ecx
        CallAt(c, 0x0011A730, 0x0041C95F);  // 0041C95A call 0x0011A730
        c.esp = c.esp + 0x18u;  // 0041C95F add esp, 0x18
        c.ecx = c.esp + 0x38u;  // 0041C962 lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0041C966 mov dword ptr [esp+0x2C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0041C973);  // 0041C96E call 0x0011D640
        Push(c, 0xCu);  // 0041C973 push 0x0C
        goto loc_0041CCE1;  // 0041C975 jmp 0x0041CCE1
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x7F4D78u)));  // 0041C981 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041C985 jp 0x0041CA14
        Push(c, 0x83AE34u);  // 0041C98B push 0x83AE34
        c.ecx = c.esp + 0x3Cu;  // 0041C990 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041C999);  // 0041C994 call 0x0011EB50
        c.eax = c.esp + 0x38u;  // 0041C999 lea eax, [esp+0x38]
        Push(c, c.eax);  // 0041C99D push eax
        Push(c, 0xCu);  // 0041C99E push 0x0C
        W32(c.esp + 0x34u, 0x16u);  // 0041C9A0 mov dword ptr [esp+0x34], 0x16
        CallAt(c, R32(0x9222BCu), 0x0041C9AE);  // 0041C9A8 call [0x009222BC]
        c.esp = c.esp + 0x8u;  // 0041C9AE add esp, 0x08
        c.ecx = c.esp + 0x38u;  // 0041C9B1 lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0041C9B5 mov dword ptr [esp+0x2C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0041C9C2);  // 0041C9BD call 0x0011D640
        Push(c, 0xBu);  // 0041C9C2 push 0x0B
        CallAt(c, R32(0x9222D0u), 0x0041C9CA);  // 0041C9C4 call [0x009222D0]
        LoadSS(c, 0, R32(0x7F4D74u));  // 0041C9CA movss xmm0, dword ptr [0x007F4D74]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041C9D2 movss [esp+0x1C], xmm0
        LoadSS(c, 0, R32(0x7F4D70u));  // 0041C9D8 movss xmm0, dword ptr [0x007F4D70]
        c.ecx = c.esp + 0x1Cu;  // 0041C9E0 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0041C9E4 push ecx
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0041C9E5 movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(0x83EBB8u));  // 0041C9EB movss xmm0, dword ptr [0x0083EBB8]
        Push(c, 0xBu);  // 0041C9F3 push 0x0B
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0041C9F5 movss [esp+0x2C], xmm0
        CallAt(c, R32(0x9222CCu), 0x0041CA01);  // 0041C9FB call [0x009222CC]
        c.esp = c.esp + 0xCu;  // 0041CA01 add esp, 0x0C
        c.ecx = R32(c.esp + 0x24u);  // 0041CA04 mov ecx, [esp+0x24]
        W32(c.fs_base, c.ecx);  // 0041CA08 mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 0041CA0F pop esi
        c.esp = c.esp + 0x2Cu;  // 0041CA10 add esp, 0x2C
        return Ret(c);  // 0041CA13 ret
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x7F4D6Cu)));  // 0041CA1B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041CA1F jp 0x0041CA51
        LoadSS(c, 0, R32(0x7F4D68u));  // 0041CA21 movss xmm0, dword ptr [0x007F4D68]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0041CA29 movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x7F4D64u));  // 0041CA2F movss xmm0, dword ptr [0x007F4D64]
        c.edx = c.esp + 0x18u;  // 0041CA37 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0041CA3B push edx
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0041CA3C movss [esp+0x20], xmm0
        LoadSS(c, 0, R32(0x83EBB8u));  // 0041CA42 movss xmm0, dword ptr [0x0083EBB8]
        Push(c, 0xBu);  // 0041CA4A push 0x0B
        goto loc_0041C4DF;  // 0041CA4C jmp 0x0041C4DF
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x7F4D60u)));  // 0041CA58 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041CA5C jp 0x0041CA9C
        Push(c, 0x83AE34u);  // 0041CA5E push 0x83AE34
        c.ecx = c.esp + 0x3Cu;  // 0041CA63 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041CA6C);  // 0041CA67 call 0x0011EB50
        c.eax = c.esp + 0x38u;  // 0041CA6C lea eax, [esp+0x38]
        Push(c, c.eax);  // 0041CA70 push eax
        Push(c, 0xBu);  // 0041CA71 push 0x0B
        W32(c.esp + 0x34u, 0x17u);  // 0041CA73 mov dword ptr [esp+0x34], 0x17
        CallAt(c, R32(0x9222BCu), 0x0041CA81);  // 0041CA7B call [0x009222BC]
        c.esp = c.esp + 0x8u;  // 0041CA81 add esp, 0x08
        c.ecx = c.esp + 0x38u;  // 0041CA84 lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0041CA88 mov dword ptr [esp+0x2C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0041CA95);  // 0041CA90 call 0x0011D640
        Push(c, 0xAu);  // 0041CA95 push 0x0A
        goto loc_0041CCE1;  // 0041CA97 jmp 0x0041CCE1
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EC78u)));  // 0041CAA3 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041CAA7 jp 0x0041CB64
        Push(c, 0x83AE34u);  // 0041CAAD push 0x83AE34
        c.ecx = c.esp + 0x3Cu;  // 0041CAB2 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041CABB);  // 0041CAB6 call 0x0011EB50
        c.ecx = c.esp + 0x38u;  // 0041CABB lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 0041CABF push ecx
        Push(c, 0xAu);  // 0041CAC0 push 0x0A
        W32(c.esp + 0x34u, 0x18u);  // 0041CAC2 mov dword ptr [esp+0x34], 0x18
        CallAt(c, R32(0x9222BCu), 0x0041CAD0);  // 0041CACA call [0x009222BC]
        c.esi = c.esi | 0xFFFFFFFFu;  // 0041CAD0 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0041CAD3 add esp, 0x08
        c.ecx = c.esp + 0x38u;  // 0041CAD6 lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, c.esi);  // 0041CADA mov [esp+0x2C], esi
        CallAt(c, 0x0011D640, 0x0041CAE3);  // 0041CADE call 0x0011D640
        Push(c, 0x83AECCu);  // 0041CAE3 push 0x83AECC
        c.ecx = c.esp + 0x3Cu;  // 0041CAE8 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041CAF1);  // 0041CAEC call 0x0011EB50
        LoadSS(c, 0, R32(0x7F4D5Cu));  // 0041CAF1 movss xmm0, dword ptr [0x007F4D5C]
        c.esp = c.esp - 0xCu;  // 0041CAF9 sub esp, 0x0C
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0041CAFC movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x7F4D58u));  // 0041CB02 movss xmm0, dword ptr [0x007F4D58]
        c.eax = R32(c.esp + 0x18u);  // 0041CB0A mov eax, [esp+0x18]
        c.edx = c.esp;  // 0041CB0E mov edx, esp
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041CB10 movss [esp+0x1C], xmm0
        c.ecx = R32(c.esp + 0x1Cu);  // 0041CB16 mov ecx, [esp+0x1C]
        LoadSS(c, 0, R32(0x7E5BF0u));  // 0041CB1A movss xmm0, dword ptr [0x007E5BF0]
        W32(c.edx, c.eax);  // 0041CB22 mov [edx], eax
        W32(c.edx + 0x4u, c.ecx);  // 0041CB24 mov [edx+0x04], ecx
        Push(c, 0xA2BAFEA1u);  // 0041CB27 push 0xA2BAFEA1
        c.ecx = c.esp + 0x48u;  // 0041CB2C lea ecx, [esp+0x48]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0041CB30 movss [esp+0x24], xmm0
        c.eax = R32(c.esp + 0x24u);  // 0041CB36 mov eax, [esp+0x24]
        Push(c, c.ecx);  // 0041CB3A push ecx
        Push(c, 0xDu);  // 0041CB3B push 0x0D
        W32(c.esp + 0x44u, 0x19u);  // 0041CB3D mov dword ptr [esp+0x44], 0x19
        W32(c.edx + 0x8u, c.eax);  // 0041CB45 mov [edx+0x08], eax
        CallAt(c, 0x0011A730, 0x0041CB4D);  // 0041CB48 call 0x0011A730
        c.esp = c.esp + 0x18u;  // 0041CB4D add esp, 0x18
        c.ecx = c.esp + 0x38u;  // 0041CB50 lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, c.esi);  // 0041CB54 mov [esp+0x2C], esi
        CallAt(c, 0x0011D640, 0x0041CB5D);  // 0041CB58 call 0x0011D640
        Push(c, 0xDu);  // 0041CB5D push 0x0D
        goto loc_0041CCE1;  // 0041CB5F jmp 0x0041CCE1
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83F294u)));  // 0041CB6B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041CB6F jp 0x0041CC1E
        Push(c, 0x83AE34u);  // 0041CB75 push 0x83AE34
        c.ecx = c.esp + 0x3Cu;  // 0041CB7A lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041CB83);  // 0041CB7E call 0x0011EB50
        c.edx = c.esp + 0x38u;  // 0041CB83 lea edx, [esp+0x38]
        Push(c, c.edx);  // 0041CB87 push edx
        Push(c, 0xDu);  // 0041CB88 push 0x0D
        W32(c.esp + 0x34u, 0x1Au);  // 0041CB8A mov dword ptr [esp+0x34], 0x1A
        CallAt(c, R32(0x9222BCu), 0x0041CB98);  // 0041CB92 call [0x009222BC]
        c.esi = c.esi | 0xFFFFFFFFu;  // 0041CB98 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0041CB9B add esp, 0x08
        c.ecx = c.esp + 0x38u;  // 0041CB9E lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, c.esi);  // 0041CBA2 mov [esp+0x2C], esi
        CallAt(c, 0x0011D640, 0x0041CBAB);  // 0041CBA6 call 0x0011D640
        Push(c, 0x83AECCu);  // 0041CBAB push 0x83AECC
        c.ecx = c.esp + 0x3Cu;  // 0041CBB0 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0041CBB9);  // 0041CBB4 call 0x0011EB50
        LoadSS(c, 0, R32(0x7F4D54u));  // 0041CBB9 movss xmm0, dword ptr [0x007F4D54]
        c.esp = c.esp - 0xCu;  // 0041CBC1 sub esp, 0x0C
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0041CBC4 movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x7F4D50u));  // 0041CBCA movss xmm0, dword ptr [0x007F4D50]
        c.ecx = R32(c.esp + 0x18u);  // 0041CBD2 mov ecx, [esp+0x18]
        c.eax = c.esp;  // 0041CBD6 mov eax, esp
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041CBD8 movss [esp+0x1C], xmm0
        c.edx = R32(c.esp + 0x1Cu);  // 0041CBDE mov edx, [esp+0x1C]
        LoadSS(c, 0, R32(0x7F4D4Cu));  // 0041CBE2 movss xmm0, dword ptr [0x007F4D4C]
        W32(c.eax, c.ecx);  // 0041CBEA mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 0041CBEC mov [eax+0x04], edx
        Push(c, 0xA2BAFEA6u);  // 0041CBEF push 0xA2BAFEA6
        c.edx = c.esp + 0x48u;  // 0041CBF4 lea edx, [esp+0x48]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0041CBF8 movss [esp+0x24], xmm0
        c.ecx = R32(c.esp + 0x24u);  // 0041CBFE mov ecx, [esp+0x24]
        Push(c, c.edx);  // 0041CC02 push edx
        Push(c, 0xEu);  // 0041CC03 push 0x0E
        W32(c.esp + 0x44u, 0x1Bu);  // 0041CC05 mov dword ptr [esp+0x44], 0x1B
        W32(c.eax + 0x8u, c.ecx);  // 0041CC0D mov [eax+0x08], ecx
        CallAt(c, 0x0011A730, 0x0041CC15);  // 0041CC10 call 0x0011A730
        c.ecx = c.esp + 0x50u;  // 0041CC15 lea ecx, [esp+0x50]
        goto loc_0041CCD3;  // 0041CC19 jmp 0x0041CCD3
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EF10u)));  // 0041CC25 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0041CCEA;  // 0041CC29 jp 0x0041CCEA
    Push(c, 0x83AE34u);  // 0041CC2F push 0x83AE34
    c.ecx = c.esp + 0x3Cu;  // 0041CC34 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x0041CC3D);  // 0041CC38 call 0x0011EB50
    c.eax = c.esp + 0x38u;  // 0041CC3D lea eax, [esp+0x38]
    Push(c, c.eax);  // 0041CC41 push eax
    Push(c, 0xEu);  // 0041CC42 push 0x0E
    W32(c.esp + 0x34u, 0x1Cu);  // 0041CC44 mov dword ptr [esp+0x34], 0x1C
    CallAt(c, R32(0x9222BCu), 0x0041CC52);  // 0041CC4C call [0x009222BC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0041CC52 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0041CC55 add esp, 0x08
    c.ecx = c.esp + 0x38u;  // 0041CC58 lea ecx, [esp+0x38]
    W32(c.esp + 0x2Cu, c.esi);  // 0041CC5C mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0041CC65);  // 0041CC60 call 0x0011D640
    Push(c, 0x83AECCu);  // 0041CC65 push 0x83AECC
    c.ecx = c.esp + 0x8u;  // 0041CC6A lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0041CC73);  // 0041CC6E call 0x0011EB50
    LoadSS(c, 0, R32(0x7F4D54u));  // 0041CC73 movss xmm0, dword ptr [0x007F4D54]
    c.esp = c.esp - 0xCu;  // 0041CC7B sub esp, 0x0C
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0041CC7E movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x7F4D50u));  // 0041CC84 movss xmm0, dword ptr [0x007F4D50]
    c.edx = R32(c.esp + 0x18u);  // 0041CC8C mov edx, [esp+0x18]
    c.ecx = c.esp;  // 0041CC90 mov ecx, esp
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041CC92 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 0041CC98 mov eax, [esp+0x1C]
    LoadSS(c, 0, R32(0x7F4D4Cu));  // 0041CC9C movss xmm0, dword ptr [0x007F4D4C]
    W32(c.ecx, c.edx);  // 0041CCA4 mov [ecx], edx
    W32(c.ecx + 0x4u, c.eax);  // 0041CCA6 mov [ecx+0x04], eax
    Push(c, 0xA2BAFEA7u);  // 0041CCA9 push 0xA2BAFEA7
    c.eax = c.esp + 0x14u;  // 0041CCAE lea eax, [esp+0x14]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0041CCB2 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 0041CCB8 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0041CCBC push eax
    Push(c, 0xEu);  // 0041CCBD push 0x0E
    W32(c.esp + 0x44u, 0x1Du);  // 0041CCBF mov dword ptr [esp+0x44], 0x1D
    W32(c.ecx + 0x8u, c.edx);  // 0041CCC7 mov [ecx+0x08], edx
    CallAt(c, 0x0011A730, 0x0041CCCF);  // 0041CCCA call 0x0011A730
    c.ecx = c.esp + 0x1Cu;  // 0041CCCF lea ecx, [esp+0x1C]
loc_0041CCD3:
    c.esp = c.esp + 0x18u;  // 0041CCD3 add esp, 0x18
    W32(c.esp + 0x2Cu, c.esi);  // 0041CCD6 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0041CCDF);  // 0041CCDA call 0x0011D640
    Push(c, 0xEu);  // 0041CCDF push 0x0E
loc_0041CCE1:
    CallAt(c, R32(0x9222D0u), 0x0041CCE7);  // 0041CCE1 call [0x009222D0]
    c.esp = c.esp + 0x4u;  // 0041CCE7 add esp, 0x04
loc_0041CCEA:
    c.ecx = R32(c.esp + 0x24u);  // 0041CCEA mov ecx, [esp+0x24]
    W32(c.fs_base, c.ecx);  // 0041CCEE mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0041CCF5 pop esi
    c.esp = c.esp + 0x2Cu;  // 0041CCF6 add esp, 0x2C
    return Ret(c);  // 0041CCF9 ret
}

// BroLvl_prologue_Event1JeepAndAA (00432200): calls the script interface's GScr_IsZoneLoaded, the script interface's GScr_Spawn ("script_origin"), the script interface's ScrEnt_SetAngles, ScrField_dynamic_model ("v_willysjeep_nogun"), ScrField_vehicletype ("willyjeep"), the script interface's ScrEnt_SetTargetname ("event1_jeep1"), Scr_GetEntArray ("willyjeep"), DynArray_Resize, BroScr_ReplaceWithVehicle, the script interface's GScr_Spawn ("script_origin"), the script interface's ScrEnt_SetAngles, ScrField_dynamic_model ("quad50_prolg"), ScrField_vehicletype ("AA_fast"), the script interface's ScrEnt_SetTargetname ("event1_aa_1"), the script interface's GScr_Spawn ("script_origin"), the script interface's ScrEnt_SetAngles, ScrField_dynamic_model ("quad50_prolg"), ScrField_vehicletype ("AA_fast"), the script interface's ScrEnt_SetTargetname ("event1_aa_2"), Scr_GetEntArray ("AA_fast"), DynArray_Resize, BroScr_ReplaceWithVehicle, the script interface's GScr_Spawn ("script_origin"), the script interface's ScrEnt_SetAngles, ScrField_dynamic_model ("v_gmctruck"), ScrField_vehicletype ("gmctruck"), the script interface's ScrEnt_SetTargetname ("event1_truck1"), Scr_GetEntArray ("gmctruck"), DynArray_Resize, BroScr_ReplaceWithVehicle, Scr_Free (3 times); in an SEH frame, its script strings released
void BroLvl_prologue_Event1JeepAndAA(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00432200 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00432206 push 0xFFFFFFFF
    Push(c, 0x33C2B2u);  // 00432208 push 0x33C2B2
    Push(c, c.eax);  // 0043220D push eax
    c.eax = R32(0x921CBCu);  // 0043220E mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 00432213 mov fs:[0x00000000], esp
    c.eax = R32(c.eax + 0x894u);  // 0043221A mov eax, [eax+0x894]
    c.esp = c.esp - 0x3Cu;  // 00432220 sub esp, 0x3C
    Push(c, c.ebx);  // 00432223 push ebx
    Push(c, c.esi);  // 00432224 push esi
    Push(c, c.edi);  // 00432225 push edi
    Push(c, c.eax);  // 00432226 push eax
    CallAt(c, R32(0x9224A0u), 0x0043222D);  // 00432227 call [0x009224A0]
    c.esp = c.esp + 0x4u;  // 0043222D add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_0043293F;  // 00432232 jz 0x0043293F
    c.ecx = R32(0x921CBCu);  // 00432238 mov ecx, [0x00921CBC]
    c.eax = R32(c.ecx + 0x844u);  // 0043223E mov eax, [ecx+0x844]
    c.ebx = 0x392E691Bu;  // 00432244 mov ebx, 0x392E691B
    c.edi = 0u;  // 00432249 xor edi, edi
    if (c.eax == c.ebx) {  // 0043224D jnz 0x00432372
        Push(c, 0x83AB88u);  // 00432253 push 0x83AB88
        c.ecx = c.esp + 0x10u;  // 00432258 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x00432261);  // 0043225C call 0x0011EB50
        LoadSS(c, 0, R32(0x7F6634u));  // 00432261 movss xmm0, dword ptr [0x007F6634]
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00432269 movss [esp+0x3C], xmm0
        LoadSS(c, 0, R32(0x7F6630u));  // 0043226F movss xmm0, dword ptr [0x007F6630]
        Push(c, c.edi);  // 00432277 push edi
        c.edx = c.esp + 0x40u;  // 00432278 lea edx, [esp+0x40]
        Push(c, c.edx);  // 0043227C push edx
        c.eax = c.esp + 0x14u;  // 0043227D lea eax, [esp+0x14]
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00432281 movss [esp+0x48], xmm0
        LoadSS(c, 0, R32(0x7F662Cu));  // 00432287 movss xmm0, dword ptr [0x007F662C]
        Push(c, c.eax);  // 0043228F push eax
        W32(c.esp + 0x5Cu, c.edi);  // 00432290 mov [esp+0x5C], edi
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00432294 movss [esp+0x50], xmm0
        CallAt(c, R32(0x9222F0u), 0x004322A0);  // 0043229A call [0x009222F0]
        c.esp = c.esp + 0xCu;  // 004322A0 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 004322A3 lea ecx, [esp+0x0C]
        c.esi = c.eax;  // 004322A7 mov esi, eax
        W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 004322A9 mov dword ptr [esp+0x50], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004322B6);  // 004322B1 call 0x0011D640
        c.xmm[0] = X86Xmm{};  // 004322B6 xorps xmm0, xmm0
        LoadSS(c, 1, R32(0x83EB8Cu));  // 004322B9 movss xmm1, dword ptr [0x0083EB8C]
        c.esp = c.esp - 0xCu;  // 004322C1 sub esp, 0x0C
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004322C4 movss [esp+0x48], xmm0
        c.edx = R32(c.esp + 0x48u);  // 004322CA mov edx, [esp+0x48]
        c.ecx = c.esp;  // 004322CE mov ecx, esp
        W32(c.ecx, c.edx);  // 004322D0 mov [ecx], edx
        W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 004322D2 movss [esp+0x4C], xmm1
        c.eax = R32(c.esp + 0x4Cu);  // 004322D8 mov eax, [esp+0x4C]
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004322DC movss [esp+0x50], xmm0
        c.edx = R32(c.esp + 0x50u);  // 004322E2 mov edx, [esp+0x50]
        W32(c.ecx + 0x4u, c.eax);  // 004322E6 mov [ecx+0x04], eax
        Push(c, c.esi);  // 004322E9 push esi
        W32(c.ecx + 0x8u, c.edx);  // 004322EA mov [ecx+0x08], edx
        CallAt(c, R32(0x922BA4u), 0x004322F3);  // 004322ED call [0x00922BA4]
        c.esp = c.esp + 0x10u;  // 004322F3 add esp, 0x10
        Push(c, 0x7F6618u);  // 004322F6 push 0x7F6618
        Push(c, c.ecx);  // 004322FB push ecx
        c.eax = c.esp;  // 004322FC mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004322FE mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 00432302 mov [eax], esi
        CallAt(c, 0x0012BAF0, 0x00432309);  // 00432304 call 0x0012BAF0
        c.esp = c.esp + 0x4u;  // 00432309 add esp, 0x04
        c.ecx = c.eax;  // 0043230C mov ecx, eax
        CallAt(c, 0x0011DD20, 0x00432313);  // 0043230E call 0x0011DD20
        Push(c, 0x7F4948u);  // 00432313 push 0x7F4948
        Push(c, c.ecx);  // 00432318 push ecx
        c.eax = c.esp;  // 00432319 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0043231B mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 0043231F mov [eax], esi
        CallAt(c, 0x0018EC80, 0x00432326);  // 00432321 call 0x0018EC80
        c.esp = c.esp + 0x4u;  // 00432326 add esp, 0x04
        c.ecx = c.eax;  // 00432329 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x00432330);  // 0043232B call 0x0011DD20
        Push(c, 0x7F6608u);  // 00432330 push 0x7F6608
        c.ecx = c.esp + 0x10u;  // 00432335 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0043233E);  // 00432339 call 0x0011EB50
        Push(c, c.ecx);  // 0043233E push ecx
        c.eax = c.esp + 0x10u;  // 0043233F lea eax, [esp+0x10]
        c.ecx = c.esp;  // 00432343 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 00432345 mov [esp+0x14], esp
        Push(c, c.eax);  // 00432349 push eax
        W32(c.esp + 0x58u, 0x1u);  // 0043234A mov dword ptr [esp+0x58], 0x01
        CallAt(c, 0x0011D5E0, 0x00432357);  // 00432352 call 0x0011D5E0
        Push(c, c.esi);  // 00432357 push esi
        CallAt(c, R32(0x922B54u), 0x0043235E);  // 00432358 call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 0043235E add esp, 0x08
        c.ecx = c.esp + 0xCu;  // 00432361 lea ecx, [esp+0x0C]
        W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 00432365 mov dword ptr [esp+0x50], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00432372);  // 0043236D call 0x0011D640
    }
    W32(c.esp + 0x30u, c.edi);  // 00432372 mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 00432376 mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 0043237A mov [esp+0x38], edi
    Push(c, 0x7F4948u);  // 0043237E push 0x7F4948
    c.ecx = c.esp + 0x10u;  // 00432383 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, 0x2u);  // 00432387 mov dword ptr [esp+0x54], 0x02
    CallAt(c, 0x0011EB50, 0x00432394);  // 0043238F call 0x0011EB50
    Push(c, c.edi);  // 00432394 push edi
    c.ecx = c.esp + 0x34u;  // 00432395 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00432399 push ecx
    c.eax = 0x1FBF2135u;  // 0043239A mov eax, 0x1FBF2135
    Push(c, c.eax);  // 0043239F push eax
    c.edx = c.esp + 0x18u;  // 004323A0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004323A4 push edx
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 004323A5 mov byte ptr [esp+0x60], 0x03
    CallAt(c, 0x0011F5D0, 0x004323AF);  // 004323AA call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004323AF add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 004323B2 lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 004323B6 mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011D640, 0x004323C0);  // 004323BB call 0x0011D640
    c.eax = R32(c.esp + 0x38u);  // 004323C0 mov eax, [esp+0x38]
    c.ecx = 0u;  // 004323C4 xor ecx, ecx
    c.esi = 0u;  // 004323C6 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 004323CA setnle cl
    if (c.ecx == c.edi) goto loc_0043242B;  // 004323CF jz 0x0043242B
loc_004323D1:
    if (c.esi < c.eax) {  // 004323D3 jnb 0x004323DE
        c.eax = R32(c.esp + 0x30u);  // 004323D5 mov eax, [esp+0x30]
        c.eax = c.eax + c.esi * 4;  // 004323D9 lea eax, [eax+esi*4]
        goto loc_004323F6;  // 004323DC jmp 0x004323F6
    }
    c.eax = c.esi + 0x1u;  // 004323DE lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004323E1 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004323E4 push ecx
    Push(c, c.eax);  // 004323E5 push eax
    c.ecx = c.esp + 0x38u;  // 004323E6 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x004323EF);  // 004323EA call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 004323EF mov edx, [esp+0x30]
    c.eax = c.edx + c.esi * 4;  // 004323F3 lea eax, [edx+esi*4]
loc_004323F6:
    c.ecx = R32(0x921CBCu);  // 004323F6 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x894u);  // 004323FC mov edx, [ecx+0x894]
    c.eax = R32(c.eax);  // 00432402 mov eax, [eax]
    Push(c, c.edx);  // 00432404 push edx
    Push(c, c.ecx);  // 00432405 push ecx
    c.ecx = c.esp;  // 00432406 mov ecx, esp
    W32(c.ecx, c.eax);  // 00432408 mov [ecx], eax
    c.ecx = c.esp + 0x14u;  // 0043240A lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.esp);  // 0043240E mov [esp+0x18], esp
    Push(c, c.ecx);  // 00432412 push ecx
    CallAt(c, 0x00133FC0, 0x00432418);  // 00432413 call 0x00133FC0
    c.eax = R32(c.esp + 0x44u);  // 00432418 mov eax, [esp+0x44]
    c.esp = c.esp + 0xCu;  // 0043241C add esp, 0x0C
    c.esi = c.esi + 1u;  // 0043241F inc esi
    c.ecx = 0u;  // 00432420 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00432424 setl cl
    if (c.ecx != c.edi) goto loc_004323D1;  // 00432429 jnz 0x004323D1
loc_0043242B:
    c.edx = R32(0x921CBCu);  // 0043242B mov edx, [0x00921CBC]
    if (R32(c.edx + 0x844u) == c.ebx) {  // 00432437 jnz 0x0043266B
        Push(c, 0x83AB88u);  // 0043243D push 0x83AB88
        c.ecx = c.esp + 0x10u;  // 00432442 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0043244B);  // 00432446 call 0x0011EB50
        LoadSS(c, 0, R32(0x7F6604u));  // 0043244B movss xmm0, dword ptr [0x007F6604]
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00432453 movss [esp+0x3C], xmm0
        LoadSS(c, 0, R32(0x7F6600u));  // 00432459 movss xmm0, dword ptr [0x007F6600]
        Push(c, c.edi);  // 00432461 push edi
        c.eax = c.esp + 0x40u;  // 00432462 lea eax, [esp+0x40]
        Push(c, c.eax);  // 00432466 push eax
        c.ecx = c.esp + 0x14u;  // 00432467 lea ecx, [esp+0x14]
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043246B movss [esp+0x48], xmm0
        LoadSS(c, 0, R32(0x7F65FCu));  // 00432471 movss xmm0, dword ptr [0x007F65FC]
        Push(c, c.ecx);  // 00432479 push ecx
        W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 0043247A mov byte ptr [esp+0x5C], 0x04
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0043247F movss [esp+0x50], xmm0
        CallAt(c, R32(0x9222F0u), 0x0043248B);  // 00432485 call [0x009222F0]
        c.esp = c.esp + 0xCu;  // 0043248B add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0043248E lea ecx, [esp+0x0C]
        c.esi = c.eax;  // 00432492 mov esi, eax
        W8(c.esp + 0x50u, uint8_t(0x2u));  // 00432494 mov byte ptr [esp+0x50], 0x02
        CallAt(c, 0x0011D640, 0x0043249E);  // 00432499 call 0x0011D640
        c.xmm[0] = X86Xmm{};  // 0043249E xorps xmm0, xmm0
        LoadSS(c, 1, R32(0x83EF3Cu));  // 004324A1 movss xmm1, dword ptr [0x0083EF3C]
        c.esp = c.esp - 0xCu;  // 004324A9 sub esp, 0x0C
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004324AC movss [esp+0x48], xmm0
        c.eax = R32(c.esp + 0x48u);  // 004324B2 mov eax, [esp+0x48]
        c.edx = c.esp;  // 004324B6 mov edx, esp
        W32(c.edx, c.eax);  // 004324B8 mov [edx], eax
        W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 004324BA movss [esp+0x4C], xmm1
        c.ecx = R32(c.esp + 0x4Cu);  // 004324C0 mov ecx, [esp+0x4C]
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004324C4 movss [esp+0x50], xmm0
        c.eax = R32(c.esp + 0x50u);  // 004324CA mov eax, [esp+0x50]
        W32(c.edx + 0x4u, c.ecx);  // 004324CE mov [edx+0x04], ecx
        Push(c, c.esi);  // 004324D1 push esi
        W32(c.edx + 0x8u, c.eax);  // 004324D2 mov [edx+0x08], eax
        CallAt(c, R32(0x922BA4u), 0x004324DB);  // 004324D5 call [0x00922BA4]
        c.esp = c.esp + 0x10u;  // 004324DB add esp, 0x10
        Push(c, 0x7F65ECu);  // 004324DE push 0x7F65EC
        Push(c, c.ecx);  // 004324E3 push ecx
        c.eax = c.esp;  // 004324E4 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004324E6 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004324EA mov [eax], esi
        CallAt(c, 0x0012BAF0, 0x004324F1);  // 004324EC call 0x0012BAF0
        c.esp = c.esp + 0x4u;  // 004324F1 add esp, 0x04
        c.ecx = c.eax;  // 004324F4 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x004324FB);  // 004324F6 call 0x0011DD20
        Push(c, 0x7F65E4u);  // 004324FB push 0x7F65E4
        Push(c, c.ecx);  // 00432500 push ecx
        c.eax = c.esp;  // 00432501 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 00432503 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 00432507 mov [eax], esi
        CallAt(c, 0x0018EC80, 0x0043250E);  // 00432509 call 0x0018EC80
        c.esp = c.esp + 0x4u;  // 0043250E add esp, 0x04
        c.ecx = c.eax;  // 00432511 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x00432518);  // 00432513 call 0x0011DD20
        Push(c, 0x7F65D8u);  // 00432518 push 0x7F65D8
        c.ecx = c.esp + 0x10u;  // 0043251D lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x00432526);  // 00432521 call 0x0011EB50
        Push(c, c.ecx);  // 00432526 push ecx
        c.edx = c.esp + 0x10u;  // 00432527 lea edx, [esp+0x10]
        c.ecx = c.esp;  // 0043252B mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 0043252D mov [esp+0x14], esp
        Push(c, c.edx);  // 00432531 push edx
        W8(c.esp + 0x58u, uint8_t(0x5u));  // 00432532 mov byte ptr [esp+0x58], 0x05
        CallAt(c, 0x0011D5E0, 0x0043253C);  // 00432537 call 0x0011D5E0
        Push(c, c.esi);  // 0043253C push esi
        CallAt(c, R32(0x922B54u), 0x00432543);  // 0043253D call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 00432543 add esp, 0x08
        c.ecx = c.esp + 0xCu;  // 00432546 lea ecx, [esp+0x0C]
        W8(c.esp + 0x50u, uint8_t(0x2u));  // 0043254A mov byte ptr [esp+0x50], 0x02
        CallAt(c, 0x0011D640, 0x00432554);  // 0043254F call 0x0011D640
        Push(c, 0x83AB88u);  // 00432554 push 0x83AB88
        c.ecx = c.esp + 0x10u;  // 00432559 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x00432562);  // 0043255D call 0x0011EB50
        LoadSS(c, 0, R32(0x7F65D4u));  // 00432562 movss xmm0, dword ptr [0x007F65D4]
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0043256A movss [esp+0x3C], xmm0
        LoadSS(c, 0, R32(0x7F65D0u));  // 00432570 movss xmm0, dword ptr [0x007F65D0]
        W8(c.esp + 0x50u, uint8_t(0x6u));  // 00432578 mov byte ptr [esp+0x50], 0x06
        Push(c, c.edi);  // 0043257D push edi
        c.eax = c.esp + 0x40u;  // 0043257E lea eax, [esp+0x40]
        Push(c, c.eax);  // 00432582 push eax
        c.ecx = c.esp + 0x14u;  // 00432583 lea ecx, [esp+0x14]
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00432587 movss [esp+0x48], xmm0
        LoadSS(c, 0, R32(0x7F65CCu));  // 0043258D movss xmm0, dword ptr [0x007F65CC]
        Push(c, c.ecx);  // 00432595 push ecx
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00432596 movss [esp+0x50], xmm0
        CallAt(c, R32(0x9222F0u), 0x004325A2);  // 0043259C call [0x009222F0]
        c.esp = c.esp + 0xCu;  // 004325A2 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 004325A5 lea ecx, [esp+0x0C]
        c.esi = c.eax;  // 004325A9 mov esi, eax
        W8(c.esp + 0x50u, uint8_t(0x2u));  // 004325AB mov byte ptr [esp+0x50], 0x02
        CallAt(c, 0x0011D640, 0x004325B5);  // 004325B0 call 0x0011D640
        c.xmm[0] = X86Xmm{};  // 004325B5 xorps xmm0, xmm0
        LoadSS(c, 1, R32(0x83EF3Cu));  // 004325B8 movss xmm1, dword ptr [0x0083EF3C]
        c.esp = c.esp - 0xCu;  // 004325C0 sub esp, 0x0C
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004325C3 movss [esp+0x48], xmm0
        c.eax = R32(c.esp + 0x48u);  // 004325C9 mov eax, [esp+0x48]
        c.edx = c.esp;  // 004325CD mov edx, esp
        W32(c.edx, c.eax);  // 004325CF mov [edx], eax
        W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 004325D1 movss [esp+0x4C], xmm1
        c.ecx = R32(c.esp + 0x4Cu);  // 004325D7 mov ecx, [esp+0x4C]
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004325DB movss [esp+0x50], xmm0
        c.eax = R32(c.esp + 0x50u);  // 004325E1 mov eax, [esp+0x50]
        W32(c.edx + 0x4u, c.ecx);  // 004325E5 mov [edx+0x04], ecx
        Push(c, c.esi);  // 004325E8 push esi
        W32(c.edx + 0x8u, c.eax);  // 004325E9 mov [edx+0x08], eax
        CallAt(c, R32(0x922BA4u), 0x004325F2);  // 004325EC call [0x00922BA4]
        c.esp = c.esp + 0x10u;  // 004325F2 add esp, 0x10
        Push(c, 0x7F65ECu);  // 004325F5 push 0x7F65EC
        Push(c, c.ecx);  // 004325FA push ecx
        c.eax = c.esp;  // 004325FB mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004325FD mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 00432601 mov [eax], esi
        CallAt(c, 0x0012BAF0, 0x00432608);  // 00432603 call 0x0012BAF0
        c.esp = c.esp + 0x4u;  // 00432608 add esp, 0x04
        c.ecx = c.eax;  // 0043260B mov ecx, eax
        CallAt(c, 0x0011DD20, 0x00432612);  // 0043260D call 0x0011DD20
        Push(c, 0x7F65E4u);  // 00432612 push 0x7F65E4
        Push(c, c.ecx);  // 00432617 push ecx
        c.eax = c.esp;  // 00432618 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0043261A mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 0043261E mov [eax], esi
        CallAt(c, 0x0018EC80, 0x00432625);  // 00432620 call 0x0018EC80
        c.esp = c.esp + 0x4u;  // 00432625 add esp, 0x04
        c.ecx = c.eax;  // 00432628 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x0043262F);  // 0043262A call 0x0011DD20
        Push(c, 0x7F65C0u);  // 0043262F push 0x7F65C0
        c.ecx = c.esp + 0x10u;  // 00432634 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0043263D);  // 00432638 call 0x0011EB50
        Push(c, c.ecx);  // 0043263D push ecx
        c.edx = c.esp + 0x10u;  // 0043263E lea edx, [esp+0x10]
        c.ecx = c.esp;  // 00432642 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 00432644 mov [esp+0x14], esp
        Push(c, c.edx);  // 00432648 push edx
        W8(c.esp + 0x58u, uint8_t(0x7u));  // 00432649 mov byte ptr [esp+0x58], 0x07
        CallAt(c, 0x0011D5E0, 0x00432653);  // 0043264E call 0x0011D5E0
        Push(c, c.esi);  // 00432653 push esi
        CallAt(c, R32(0x922B54u), 0x0043265A);  // 00432654 call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 0043265A add esp, 0x08
        c.ecx = c.esp + 0xCu;  // 0043265D lea ecx, [esp+0x0C]
        W8(c.esp + 0x50u, uint8_t(0x2u));  // 00432661 mov byte ptr [esp+0x50], 0x02
        CallAt(c, 0x0011D640, 0x0043266B);  // 00432666 call 0x0011D640
    }
    W32(c.esp + 0x24u, c.edi);  // 0043266B mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 0043266F mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 00432673 mov [esp+0x2C], edi
    Push(c, 0x7F65E4u);  // 00432677 push 0x7F65E4
    c.ecx = c.esp + 0x10u;  // 0043267C lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x8u));  // 00432680 mov byte ptr [esp+0x54], 0x08
    CallAt(c, 0x0011EB50, 0x0043268A);  // 00432685 call 0x0011EB50
    Push(c, c.edi);  // 0043268A push edi
    c.ecx = c.esp + 0x28u;  // 0043268B lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0043268F push ecx
    c.eax = 0x1FBF2135u;  // 00432690 mov eax, 0x1FBF2135
    Push(c, c.eax);  // 00432695 push eax
    c.edx = c.esp + 0x18u;  // 00432696 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0043269A push edx
    W8(c.esp + 0x60u, uint8_t(0x9u));  // 0043269B mov byte ptr [esp+0x60], 0x09
    CallAt(c, 0x0011F5D0, 0x004326A5);  // 004326A0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004326A5 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 004326A8 lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t(0x8u));  // 004326AC mov byte ptr [esp+0x50], 0x08
    CallAt(c, 0x0011D640, 0x004326B6);  // 004326B1 call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 004326B6 mov eax, [esp+0x2C]
    c.ecx = 0u;  // 004326BA xor ecx, ecx
    c.esi = 0u;  // 004326BC xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 004326C0 setnle cl
    if (c.ecx == c.edi) goto loc_00432721;  // 004326C5 jz 0x00432721
loc_004326C7:
    if (c.esi < c.eax) {  // 004326C9 jnb 0x004326D4
        c.eax = R32(c.esp + 0x24u);  // 004326CB mov eax, [esp+0x24]
        c.eax = c.eax + c.esi * 4;  // 004326CF lea eax, [eax+esi*4]
        goto loc_004326EC;  // 004326D2 jmp 0x004326EC
    }
    c.eax = c.esi + 0x1u;  // 004326D4 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004326D7 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004326DA push ecx
    Push(c, c.eax);  // 004326DB push eax
    c.ecx = c.esp + 0x2Cu;  // 004326DC lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x004326E5);  // 004326E0 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 004326E5 mov edx, [esp+0x24]
    c.eax = c.edx + c.esi * 4;  // 004326E9 lea eax, [edx+esi*4]
loc_004326EC:
    c.ecx = R32(0x921CBCu);  // 004326EC mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x894u);  // 004326F2 mov edx, [ecx+0x894]
    c.eax = R32(c.eax);  // 004326F8 mov eax, [eax]
    Push(c, c.edx);  // 004326FA push edx
    Push(c, c.ecx);  // 004326FB push ecx
    c.ecx = c.esp;  // 004326FC mov ecx, esp
    W32(c.ecx, c.eax);  // 004326FE mov [ecx], eax
    c.ecx = c.esp + 0x14u;  // 00432700 lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.esp);  // 00432704 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00432708 push ecx
    CallAt(c, 0x00133FC0, 0x0043270E);  // 00432709 call 0x00133FC0
    c.eax = R32(c.esp + 0x38u);  // 0043270E mov eax, [esp+0x38]
    c.esp = c.esp + 0xCu;  // 00432712 add esp, 0x0C
    c.esi = c.esi + 1u;  // 00432715 inc esi
    c.ecx = 0u;  // 00432716 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0043271A setl cl
    if (c.ecx != c.edi) goto loc_004326C7;  // 0043271F jnz 0x004326C7
loc_00432721:
    c.edx = R32(0x921CBCu);  // 00432721 mov edx, [0x00921CBC]
    if (R32(c.edx + 0x844u) == c.ebx) {  // 0043272D jnz 0x00432842
        Push(c, 0x83AB88u);  // 00432733 push 0x83AB88
        c.ecx = c.esp + 0x10u;  // 00432738 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x00432741);  // 0043273C call 0x0011EB50
        LoadSS(c, 0, R32(0x7F65BCu));  // 00432741 movss xmm0, dword ptr [0x007F65BC]
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00432749 movss [esp+0x3C], xmm0
        LoadSS(c, 0, R32(0x7F65B8u));  // 0043274F movss xmm0, dword ptr [0x007F65B8]
        Push(c, c.edi);  // 00432757 push edi
        c.eax = c.esp + 0x40u;  // 00432758 lea eax, [esp+0x40]
        Push(c, c.eax);  // 0043275C push eax
        c.ecx = c.esp + 0x14u;  // 0043275D lea ecx, [esp+0x14]
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00432761 movss [esp+0x48], xmm0
        LoadSS(c, 0, R32(0x7F65B4u));  // 00432767 movss xmm0, dword ptr [0x007F65B4]
        Push(c, c.ecx);  // 0043276F push ecx
        W8(c.esp + 0x5Cu, uint8_t(0xAu));  // 00432770 mov byte ptr [esp+0x5C], 0x0A
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00432775 movss [esp+0x50], xmm0
        CallAt(c, R32(0x9222F0u), 0x00432781);  // 0043277B call [0x009222F0]
        c.esp = c.esp + 0xCu;  // 00432781 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 00432784 lea ecx, [esp+0x0C]
        c.esi = c.eax;  // 00432788 mov esi, eax
        W8(c.esp + 0x50u, uint8_t(0x8u));  // 0043278A mov byte ptr [esp+0x50], 0x08
        CallAt(c, 0x0011D640, 0x00432794);  // 0043278F call 0x0011D640
        c.xmm[0] = X86Xmm{};  // 00432794 xorps xmm0, xmm0
        c.esp = c.esp - 0xCu;  // 00432797 sub esp, 0x0C
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043279A movss [esp+0x48], xmm0
        c.eax = R32(c.esp + 0x48u);  // 004327A0 mov eax, [esp+0x48]
        c.edx = c.esp;  // 004327A4 mov edx, esp
        W32(c.edx, c.eax);  // 004327A6 mov [edx], eax
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004327A8 movss [esp+0x4C], xmm0
        c.ecx = R32(c.esp + 0x4Cu);  // 004327AE mov ecx, [esp+0x4C]
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004327B2 movss [esp+0x50], xmm0
        c.eax = R32(c.esp + 0x50u);  // 004327B8 mov eax, [esp+0x50]
        W32(c.edx + 0x4u, c.ecx);  // 004327BC mov [edx+0x04], ecx
        Push(c, c.esi);  // 004327BF push esi
        W32(c.edx + 0x8u, c.eax);  // 004327C0 mov [edx+0x08], eax
        CallAt(c, R32(0x922BA4u), 0x004327C9);  // 004327C3 call [0x00922BA4]
        c.esp = c.esp + 0x10u;  // 004327C9 add esp, 0x10
        Push(c, 0x7F65A8u);  // 004327CC push 0x7F65A8
        Push(c, c.ecx);  // 004327D1 push ecx
        c.eax = c.esp;  // 004327D2 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004327D4 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004327D8 mov [eax], esi
        CallAt(c, 0x0012BAF0, 0x004327DF);  // 004327DA call 0x0012BAF0
        c.esp = c.esp + 0x4u;  // 004327DF add esp, 0x04
        c.ecx = c.eax;  // 004327E2 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x004327E9);  // 004327E4 call 0x0011DD20
        Push(c, 0x7F659Cu);  // 004327E9 push 0x7F659C
        Push(c, c.ecx);  // 004327EE push ecx
        c.eax = c.esp;  // 004327EF mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004327F1 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004327F5 mov [eax], esi
        CallAt(c, 0x0018EC80, 0x004327FC);  // 004327F7 call 0x0018EC80
        c.esp = c.esp + 0x4u;  // 004327FC add esp, 0x04
        c.ecx = c.eax;  // 004327FF mov ecx, eax
        CallAt(c, 0x0011DD20, 0x00432806);  // 00432801 call 0x0011DD20
        Push(c, 0x7F658Cu);  // 00432806 push 0x7F658C
        c.ecx = c.esp + 0x10u;  // 0043280B lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x00432814);  // 0043280F call 0x0011EB50
        Push(c, c.ecx);  // 00432814 push ecx
        c.edx = c.esp + 0x10u;  // 00432815 lea edx, [esp+0x10]
        c.ecx = c.esp;  // 00432819 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 0043281B mov [esp+0x14], esp
        Push(c, c.edx);  // 0043281F push edx
        W8(c.esp + 0x58u, uint8_t(0xBu));  // 00432820 mov byte ptr [esp+0x58], 0x0B
        CallAt(c, 0x0011D5E0, 0x0043282A);  // 00432825 call 0x0011D5E0
        Push(c, c.esi);  // 0043282A push esi
        CallAt(c, R32(0x922B54u), 0x00432831);  // 0043282B call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 00432831 add esp, 0x08
        c.ecx = c.esp + 0xCu;  // 00432834 lea ecx, [esp+0x0C]
        W8(c.esp + 0x50u, uint8_t(0x8u));  // 00432838 mov byte ptr [esp+0x50], 0x08
        CallAt(c, 0x0011D640, 0x00432842);  // 0043283D call 0x0011D640
    }
    W32(c.esp + 0x18u, c.edi);  // 00432842 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 00432846 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 0043284A mov [esp+0x20], edi
    SetLow8(c.ebx, 0xCu);  // 0043284E mov bl, 0x0C
    Push(c, 0x7F659Cu);  // 00432850 push 0x7F659C
    c.ecx = c.esp + 0x10u;  // 00432855 lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 00432859 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011EB50, 0x00432862);  // 0043285D call 0x0011EB50
    Push(c, c.edi);  // 00432862 push edi
    c.ecx = c.esp + 0x1Cu;  // 00432863 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00432867 push ecx
    c.eax = 0x1FBF2135u;  // 00432868 mov eax, 0x1FBF2135
    Push(c, c.eax);  // 0043286D push eax
    c.edx = c.esp + 0x18u;  // 0043286E lea edx, [esp+0x18]
    Push(c, c.edx);  // 00432872 push edx
    W8(c.esp + 0x60u, uint8_t(0xDu));  // 00432873 mov byte ptr [esp+0x60], 0x0D
    CallAt(c, 0x0011F5D0, 0x0043287D);  // 00432878 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0043287D add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00432880 lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00432884 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x0043288D);  // 00432888 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 0043288D mov eax, [esp+0x20]
    c.ecx = 0u;  // 00432891 xor ecx, ecx
    c.esi = 0u;  // 00432893 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 00432897 setnle cl
    if (c.ecx == c.edi) goto loc_004328FA;  // 0043289C jz 0x004328FA
    c.edi = c.edi;  // 0043289E mov edi, edi
loc_004328A0:
    if (c.esi < c.eax) {  // 004328A2 jnb 0x004328AD
        c.eax = R32(c.esp + 0x18u);  // 004328A4 mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 004328A8 lea eax, [eax+esi*4]
        goto loc_004328C5;  // 004328AB jmp 0x004328C5
    }
    c.eax = c.esi + 0x1u;  // 004328AD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004328B0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004328B3 push ecx
    Push(c, c.eax);  // 004328B4 push eax
    c.ecx = c.esp + 0x20u;  // 004328B5 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004328BE);  // 004328B9 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 004328BE mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 004328C2 lea eax, [edx+esi*4]
loc_004328C5:
    c.ecx = R32(0x921CBCu);  // 004328C5 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x894u);  // 004328CB mov edx, [ecx+0x894]
    c.eax = R32(c.eax);  // 004328D1 mov eax, [eax]
    Push(c, c.edx);  // 004328D3 push edx
    Push(c, c.ecx);  // 004328D4 push ecx
    c.ecx = c.esp;  // 004328D5 mov ecx, esp
    W32(c.ecx, c.eax);  // 004328D7 mov [ecx], eax
    c.ecx = c.esp + 0x1Cu;  // 004328D9 lea ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.esp);  // 004328DD mov [esp+0x18], esp
    Push(c, c.ecx);  // 004328E1 push ecx
    CallAt(c, 0x00133FC0, 0x004328E7);  // 004328E2 call 0x00133FC0
    c.eax = R32(c.esp + 0x2Cu);  // 004328E7 mov eax, [esp+0x2C]
    c.esp = c.esp + 0xCu;  // 004328EB add esp, 0x0C
    c.esi = c.esi + 1u;  // 004328EE inc esi
    c.ecx = 0u;  // 004328EF xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 004328F3 setl cl
    if (c.ecx != c.edi) goto loc_004328A0;  // 004328F8 jnz 0x004328A0
loc_004328FA:
    c.eax = R32(c.esp + 0x18u);  // 004328FA mov eax, [esp+0x18]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x50u, uint8_t(0x8u));  // 00432900 mov byte ptr [esp+0x50], 0x08
    if (ua != ub) {  // 00432905 jz 0x00432910
        Push(c, c.eax);  // 00432907 push eax
        CallAt(c, 0x002F5E10, 0x0043290D);  // 00432908 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0043290D add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 00432910 mov eax, [esp+0x24]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 00432916 mov byte ptr [esp+0x50], 0x02
    if (ua != ub) {  // 0043291B jz 0x00432926
        Push(c, c.eax);  // 0043291D push eax
        CallAt(c, 0x002F5E10, 0x00432923);  // 0043291E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00432923 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x30u);  // 00432926 mov eax, [esp+0x30]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 0043292C mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua == ub) goto loc_0043293F;  // 00432934 jz 0x0043293F
    Push(c, c.eax);  // 00432936 push eax
    CallAt(c, 0x002F5E10, 0x0043293C);  // 00432937 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0043293C add esp, 0x04
loc_0043293F:
    c.ecx = R32(c.esp + 0x48u);  // 0043293F mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 00432943 pop edi
    c.esi = Pop(c);  // 00432944 pop esi
    W32(c.fs_base, c.ecx);  // 00432945 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0043294C pop ebx
    c.esp = c.esp + 0x48u;  // 0043294D add esp, 0x48
    return Ret(c);  // 00432950 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0041BE80) { decomp::BroLvl_prologue_FriendlyChainThink(ctx); }
DECOMP_FUNC(00432200) { decomp::BroLvl_prologue_Event1JeepAndAA(ctx); }
