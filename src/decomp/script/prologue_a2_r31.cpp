// script / PROLOGUE mission section, agent 2 round 31: prologue level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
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

// BroLvl_prologue_BloomfieldGrenadeLines (00422580): calls the script interface's Scr_RandomInt ("PRO_E03LAA_BLO_CmonSarge"), the script interface's Scr_RandomInt ("SQD_BLO_ING_01_GetDownGre", "SQD_BLO_ING_02_Grenade", "SQD_BLO_ING_03_GrenadeGet", "SQD_BLO_ING_04_GrenadeTak" ...), the script interface's Scr_RandomInt ("SQD_BLO_ALC_03_AllClearSi", "SQD_BLO_ALC_02_AllClearSe", "SQD_BLO_ALC_01_AllClearSa", "SQD_BLO_ALC_05_ClearUp" ...), the script interface's Scr_RandomInt ("SQD_BLO_FRF_01_CeaseFire", "SQD_BLO_FRF_02_CeaseFirin", "SQD_BLO_FRF_03_CheckYourF", "SQD_BLO_FRF_04_FriendlyFi"), the script interface's Scr_RandomInt ("SQD_BLO_INA_03_Mortars", "SQD_BLO_INA_02_Incoming", "SQD_BLO_INA_01_FindCover"), the script interface's Scr_RandomInt ("SQD_BLO_MVT_01_GetTheLead", "SQD_BLO_MVT_02_HustleItUp", "SQD_BLO_MVT_03_KeepMoving", "SQD_BLO_MVT_04_LetsGo" ...), BroLvl_prologue_RandomManDownMedicLine ("SQD_BLO_TAC_03_DisperseDi", "SQD_BLO_TAC_04_EstablishA", "SQD_BLO_TAC_05_FireAndMan", "SQD_BLO_TAC_06_FireAtWill" ...)
void BroLvl_prologue_BloomfieldGrenadeLines(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00422580 push ecx
    c.edx = R32(0x922EC0u);  // 00422581 mov edx, [0x00922EC0]
    c.ecx = R32(c.esp + 0x10u);  // 00422587 mov ecx, [esp+0x10]
    Push(c, c.esi);  // 0042258B push esi
    c.esi = R32(c.esp + 0x18u);  // 0042258C mov esi, [esp+0x18]
    c.eax = c.edx;  // 00422592 mov eax, edx
    if (c.esi != c.edx) c.eax = c.esi;  // 00422590 cmp esi, edx; 00422594 cmovnz eax, esi
    ua = c.ecx; ub = 0xF90D48F4u;
    W32(c.esp + 0x4u, 0x0u);  // 0042259D mov dword ptr [esp+0x04], 0x00
    if (ua == ub) {  // 004225A5 jnz 0x004225BC
        c.esi = R32(c.esp + 0xCu);  // 004225A7 mov esi, [esp+0x0C]
        Push(c, 0x7F5B80u);  // 004225AB push 0x7F5B80
        c.ecx = c.esi;  // 004225B0 mov ecx, esi
        CallAt(c, 0x0011EB50, 0x004225B7);  // 004225B2 call 0x0011EB50
        c.eax = c.esi;  // 004225B7 mov eax, esi
        c.esi = Pop(c);  // 004225B9 pop esi
        c.ecx = Pop(c);  // 004225BA pop ecx
        return Ret(c);  // 004225BB ret
    }
    if (c.ecx != 0x226688FCu) goto loc_00422665;  // 004225C2 jnz 0x00422665
    if (c.esi == c.edx) {  // 004225CA jnz 0x004225D7
        Push(c, 0x6u);  // 004225CC push 0x06
        CallAt(c, R32(0x92222Cu), 0x004225D4);  // 004225CE call [0x0092222C]
        c.esp = c.esp + 0x4u;  // 004225D4 add esp, 0x04
    }
    if (c.eax > 0x5u) goto loc_004229E2;  // 004225DA jnbe 0x004229E2
    switch (R32(c.eax * 4 + 0x4229F8u)) {  // 004225E0 jmp [eax*4+0x4229F8]
    case 0x4225E7u: goto loc_004225E7;
    case 0x4225FCu: goto loc_004225FC;
    case 0x422611u: goto loc_00422611;
    case 0x422626u: goto loc_00422626;
    case 0x42263Bu: goto loc_0042263B;
    case 0x422650u: goto loc_00422650;
    default: return Jump(c, R32(c.eax * 4 + 0x4229F8u));
    }
loc_004225E7:
    c.esi = R32(c.esp + 0xCu);  // 004225E7 mov esi, [esp+0x0C]
    Push(c, 0x7F5B64u);  // 004225EB push 0x7F5B64
    c.ecx = c.esi;  // 004225F0 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x004225F7);  // 004225F2 call 0x0011EB50
    c.eax = c.esi;  // 004225F7 mov eax, esi
    c.esi = Pop(c);  // 004225F9 pop esi
    c.ecx = Pop(c);  // 004225FA pop ecx
    return Ret(c);  // 004225FB ret
loc_004225FC:
    c.esi = R32(c.esp + 0xCu);  // 004225FC mov esi, [esp+0x0C]
    Push(c, 0x7F5B4Cu);  // 00422600 push 0x7F5B4C
    c.ecx = c.esi;  // 00422605 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x0042260C);  // 00422607 call 0x0011EB50
    c.eax = c.esi;  // 0042260C mov eax, esi
    c.esi = Pop(c);  // 0042260E pop esi
    c.ecx = Pop(c);  // 0042260F pop ecx
    return Ret(c);  // 00422610 ret
loc_00422611:
    c.esi = R32(c.esp + 0xCu);  // 00422611 mov esi, [esp+0x0C]
    Push(c, 0x7F5B30u);  // 00422615 push 0x7F5B30
    c.ecx = c.esi;  // 0042261A mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00422621);  // 0042261C call 0x0011EB50
    c.eax = c.esi;  // 00422621 mov eax, esi
    c.esi = Pop(c);  // 00422623 pop esi
    c.ecx = Pop(c);  // 00422624 pop ecx
    return Ret(c);  // 00422625 ret
loc_00422626:
    c.esi = R32(c.esp + 0xCu);  // 00422626 mov esi, [esp+0x0C]
    Push(c, 0x7F5B14u);  // 0042262A push 0x7F5B14
    c.ecx = c.esi;  // 0042262F mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00422636);  // 00422631 call 0x0011EB50
    c.eax = c.esi;  // 00422636 mov eax, esi
    c.esi = Pop(c);  // 00422638 pop esi
    c.ecx = Pop(c);  // 00422639 pop ecx
    return Ret(c);  // 0042263A ret
loc_0042263B:
    c.esi = R32(c.esp + 0xCu);  // 0042263B mov esi, [esp+0x0C]
    Push(c, 0x7F5AF8u);  // 0042263F push 0x7F5AF8
    c.ecx = c.esi;  // 00422644 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x0042264B);  // 00422646 call 0x0011EB50
    c.eax = c.esi;  // 0042264B mov eax, esi
    c.esi = Pop(c);  // 0042264D pop esi
    c.ecx = Pop(c);  // 0042264E pop ecx
    return Ret(c);  // 0042264F ret
loc_00422650:
    c.esi = R32(c.esp + 0xCu);  // 00422650 mov esi, [esp+0x0C]
    Push(c, 0x7F5ADCu);  // 00422654 push 0x7F5ADC
    c.ecx = c.esi;  // 00422659 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00422660);  // 0042265B call 0x0011EB50
    c.eax = c.esi;  // 00422660 mov eax, esi
    c.esi = Pop(c);  // 00422662 pop esi
    c.ecx = Pop(c);  // 00422663 pop ecx
    return Ret(c);  // 00422664 ret
loc_00422665:
    if (c.ecx == 0xB807FA29u) {  // 0042266B jnz 0x004226CA
        if (c.esi == c.edx) {  // 0042266F jnz 0x0042267C
            Push(c, 0x3u);  // 00422671 push 0x03
            CallAt(c, R32(0x92222Cu), 0x00422679);  // 00422673 call [0x0092222C]
            c.esp = c.esp + 0x4u;  // 00422679 add esp, 0x04
        }
        ua = c.eax; ub = 0x0u;
        c.eax = c.eax - 0x0u;  // 0042267C sub eax, 0x00
        if (ua != ub) {  // 0042267F jz 0x004226B5
            c.eax = c.eax - 1u;  // 00422681 dec eax
            if (c.eax != 0) {  // 00422682 jz 0x004226A0
                c.eax = c.eax - 1u;  // 00422684 dec eax
                if (c.eax != 0) goto loc_004229E2;  // 00422685 jnz 0x004229E2
                c.esi = R32(c.esp + 0xCu);  // 0042268B mov esi, [esp+0x0C]
                Push(c, 0x7F5AC0u);  // 0042268F push 0x7F5AC0
                c.ecx = c.esi;  // 00422694 mov ecx, esi
                CallAt(c, 0x0011EB50, 0x0042269B);  // 00422696 call 0x0011EB50
                c.eax = c.esi;  // 0042269B mov eax, esi
                c.esi = Pop(c);  // 0042269D pop esi
                c.ecx = Pop(c);  // 0042269E pop ecx
                return Ret(c);  // 0042269F ret
            }
            c.esi = R32(c.esp + 0xCu);  // 004226A0 mov esi, [esp+0x0C]
            Push(c, 0x7F5AA4u);  // 004226A4 push 0x7F5AA4
            c.ecx = c.esi;  // 004226A9 mov ecx, esi
            CallAt(c, 0x0011EB50, 0x004226B0);  // 004226AB call 0x0011EB50
            c.eax = c.esi;  // 004226B0 mov eax, esi
            c.esi = Pop(c);  // 004226B2 pop esi
            c.ecx = Pop(c);  // 004226B3 pop ecx
            return Ret(c);  // 004226B4 ret
        }
        c.esi = R32(c.esp + 0xCu);  // 004226B5 mov esi, [esp+0x0C]
        Push(c, 0x7F5A88u);  // 004226B9 push 0x7F5A88
        c.ecx = c.esi;  // 004226BE mov ecx, esi
        CallAt(c, 0x0011EB50, 0x004226C5);  // 004226C0 call 0x0011EB50
        c.eax = c.esi;  // 004226C5 mov eax, esi
        c.esi = Pop(c);  // 004226C7 pop esi
        c.ecx = Pop(c);  // 004226C8 pop ecx
        return Ret(c);  // 004226C9 ret
    }
    if (c.ecx == 0xCC2871D3u) {  // 004226D0 jnz 0x004226E7
        c.esi = R32(c.esp + 0xCu);  // 004226D2 mov esi, [esp+0x0C]
        Push(c, 0x7F5A70u);  // 004226D6 push 0x7F5A70
        c.ecx = c.esi;  // 004226DB mov ecx, esi
        CallAt(c, 0x0011EB50, 0x004226E2);  // 004226DD call 0x0011EB50
        c.eax = c.esi;  // 004226E2 mov eax, esi
        c.esi = Pop(c);  // 004226E4 pop esi
        c.ecx = Pop(c);  // 004226E5 pop ecx
        return Ret(c);  // 004226E6 ret
    }
    if (c.ecx == 0xA1CFBDBEu) {  // 004226ED jnz 0x00422704
        c.esi = R32(c.esp + 0xCu);  // 004226EF mov esi, [esp+0x0C]
        Push(c, 0x7F5A54u);  // 004226F3 push 0x7F5A54
        c.ecx = c.esi;  // 004226F8 mov ecx, esi
        CallAt(c, 0x0011EB50, 0x004226FF);  // 004226FA call 0x0011EB50
        c.eax = c.esi;  // 004226FF mov eax, esi
        c.esi = Pop(c);  // 00422701 pop esi
        c.ecx = Pop(c);  // 00422702 pop ecx
        return Ret(c);  // 00422703 ret
    }
    if (c.ecx == 0x6079852u) {  // 0042270A jnz 0x00422721
        c.esi = R32(c.esp + 0xCu);  // 0042270C mov esi, [esp+0x0C]
        Push(c, 0x7F5A3Cu);  // 00422710 push 0x7F5A3C
        c.ecx = c.esi;  // 00422715 mov ecx, esi
        CallAt(c, 0x0011EB50, 0x0042271C);  // 00422717 call 0x0011EB50
        c.eax = c.esi;  // 0042271C mov eax, esi
        c.esi = Pop(c);  // 0042271E pop esi
        c.ecx = Pop(c);  // 0042271F pop ecx
        return Ret(c);  // 00422720 ret
    }
    if (c.ecx != 0xED67EC4Cu) goto loc_0042279C;  // 00422727 jnz 0x0042279C
    if (c.esi == c.edx) {  // 0042272B jnz 0x00422738
        Push(c, 0x4u);  // 0042272D push 0x04
        CallAt(c, R32(0x92222Cu), 0x00422735);  // 0042272F call [0x0092222C]
        c.esp = c.esp + 0x4u;  // 00422735 add esp, 0x04
    }
    if (c.eax > 0x3u) goto loc_004229E2;  // 0042273B jnbe 0x004229E2
    switch (R32(c.eax * 4 + 0x422A10u)) {  // 00422741 jmp [eax*4+0x422A10]
    case 0x422748u: goto loc_00422748;
    case 0x42275Du: goto loc_0042275D;
    case 0x422772u: goto loc_00422772;
    case 0x422787u: goto loc_00422787;
    default: return Jump(c, R32(c.eax * 4 + 0x422A10u));
    }
loc_00422748:
    c.esi = R32(c.esp + 0xCu);  // 00422748 mov esi, [esp+0x0C]
    Push(c, 0x7F5A20u);  // 0042274C push 0x7F5A20
    c.ecx = c.esi;  // 00422751 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00422758);  // 00422753 call 0x0011EB50
    c.eax = c.esi;  // 00422758 mov eax, esi
    c.esi = Pop(c);  // 0042275A pop esi
    c.ecx = Pop(c);  // 0042275B pop ecx
    return Ret(c);  // 0042275C ret
loc_0042275D:
    c.esi = R32(c.esp + 0xCu);  // 0042275D mov esi, [esp+0x0C]
    Push(c, 0x7F5A04u);  // 00422761 push 0x7F5A04
    c.ecx = c.esi;  // 00422766 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x0042276D);  // 00422768 call 0x0011EB50
    c.eax = c.esi;  // 0042276D mov eax, esi
    c.esi = Pop(c);  // 0042276F pop esi
    c.ecx = Pop(c);  // 00422770 pop ecx
    return Ret(c);  // 00422771 ret
loc_00422772:
    c.esi = R32(c.esp + 0xCu);  // 00422772 mov esi, [esp+0x0C]
    Push(c, 0x7F59E8u);  // 00422776 push 0x7F59E8
    c.ecx = c.esi;  // 0042277B mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00422782);  // 0042277D call 0x0011EB50
    c.eax = c.esi;  // 00422782 mov eax, esi
    c.esi = Pop(c);  // 00422784 pop esi
    c.ecx = Pop(c);  // 00422785 pop ecx
    return Ret(c);  // 00422786 ret
loc_00422787:
    c.esi = R32(c.esp + 0xCu);  // 00422787 mov esi, [esp+0x0C]
    Push(c, 0x7F59CCu);  // 0042278B push 0x7F59CC
    c.ecx = c.esi;  // 00422790 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00422797);  // 00422792 call 0x0011EB50
    c.eax = c.esi;  // 00422797 mov eax, esi
    c.esi = Pop(c);  // 00422799 pop esi
    c.ecx = Pop(c);  // 0042279A pop ecx
    return Ret(c);  // 0042279B ret
loc_0042279C:
    if (c.ecx == 0x991B8A28u) {  // 004227A2 jnz 0x00422801
        if (c.esi == c.edx) {  // 004227A6 jnz 0x004227B3
            Push(c, 0x3u);  // 004227A8 push 0x03
            CallAt(c, R32(0x92222Cu), 0x004227B0);  // 004227AA call [0x0092222C]
            c.esp = c.esp + 0x4u;  // 004227B0 add esp, 0x04
        }
        ua = c.eax; ub = 0x0u;
        c.eax = c.eax - 0x0u;  // 004227B3 sub eax, 0x00
        if (ua != ub) {  // 004227B6 jz 0x004227EC
            c.eax = c.eax - 1u;  // 004227B8 dec eax
            if (c.eax != 0) {  // 004227B9 jz 0x004227D7
                c.eax = c.eax - 1u;  // 004227BB dec eax
                if (c.eax != 0) goto loc_004229E2;  // 004227BC jnz 0x004229E2
                c.esi = R32(c.esp + 0xCu);  // 004227C2 mov esi, [esp+0x0C]
                Push(c, 0x7F59B4u);  // 004227C6 push 0x7F59B4
                c.ecx = c.esi;  // 004227CB mov ecx, esi
                CallAt(c, 0x0011EB50, 0x004227D2);  // 004227CD call 0x0011EB50
                c.eax = c.esi;  // 004227D2 mov eax, esi
                c.esi = Pop(c);  // 004227D4 pop esi
                c.ecx = Pop(c);  // 004227D5 pop ecx
                return Ret(c);  // 004227D6 ret
            }
            c.esi = R32(c.esp + 0xCu);  // 004227D7 mov esi, [esp+0x0C]
            Push(c, 0x7F599Cu);  // 004227DB push 0x7F599C
            c.ecx = c.esi;  // 004227E0 mov ecx, esi
            CallAt(c, 0x0011EB50, 0x004227E7);  // 004227E2 call 0x0011EB50
            c.eax = c.esi;  // 004227E7 mov eax, esi
            c.esi = Pop(c);  // 004227E9 pop esi
            c.ecx = Pop(c);  // 004227EA pop ecx
            return Ret(c);  // 004227EB ret
        }
        c.esi = R32(c.esp + 0xCu);  // 004227EC mov esi, [esp+0x0C]
        Push(c, 0x7F5980u);  // 004227F0 push 0x7F5980
        c.ecx = c.esi;  // 004227F5 mov ecx, esi
        CallAt(c, 0x0011EB50, 0x004227FC);  // 004227F7 call 0x0011EB50
        c.eax = c.esi;  // 004227FC mov eax, esi
        c.esi = Pop(c);  // 004227FE pop esi
        c.ecx = Pop(c);  // 004227FF pop ecx
        return Ret(c);  // 00422800 ret
    }
    if (c.ecx != 0x3732A5u) goto loc_004228E9;  // 00422807 jnz 0x004228E9
    if (c.esi == c.edx) {  // 0042280F jnz 0x0042281C
        Push(c, 0x9u);  // 00422811 push 0x09
        CallAt(c, R32(0x92222Cu), 0x00422819);  // 00422813 call [0x0092222C]
        c.esp = c.esp + 0x4u;  // 00422819 add esp, 0x04
    }
    if (c.eax > 0x8u) goto loc_004229E2;  // 0042281F jnbe 0x004229E2
    switch (R32(c.eax * 4 + 0x422A20u)) {  // 00422825 jmp [eax*4+0x422A20]
    case 0x42282Cu: goto loc_0042282C;
    case 0x422841u: goto loc_00422841;
    case 0x422856u: goto loc_00422856;
    case 0x42286Bu: goto loc_0042286B;
    case 0x422880u: goto loc_00422880;
    case 0x422895u: goto loc_00422895;
    case 0x4228AAu: goto loc_004228AA;
    case 0x4228BFu: goto loc_004228BF;
    case 0x4228D4u: goto loc_004228D4;
    default: return Jump(c, R32(c.eax * 4 + 0x422A20u));
    }
loc_0042282C:
    c.esi = R32(c.esp + 0xCu);  // 0042282C mov esi, [esp+0x0C]
    Push(c, 0x7F5964u);  // 00422830 push 0x7F5964
    c.ecx = c.esi;  // 00422835 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x0042283C);  // 00422837 call 0x0011EB50
    c.eax = c.esi;  // 0042283C mov eax, esi
    c.esi = Pop(c);  // 0042283E pop esi
    c.ecx = Pop(c);  // 0042283F pop ecx
    return Ret(c);  // 00422840 ret
loc_00422841:
    c.esi = R32(c.esp + 0xCu);  // 00422841 mov esi, [esp+0x0C]
    Push(c, 0x7F5948u);  // 00422845 push 0x7F5948
    c.ecx = c.esi;  // 0042284A mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00422851);  // 0042284C call 0x0011EB50
    c.eax = c.esi;  // 00422851 mov eax, esi
    c.esi = Pop(c);  // 00422853 pop esi
    c.ecx = Pop(c);  // 00422854 pop ecx
    return Ret(c);  // 00422855 ret
loc_00422856:
    c.esi = R32(c.esp + 0xCu);  // 00422856 mov esi, [esp+0x0C]
    Push(c, 0x7F592Cu);  // 0042285A push 0x7F592C
    c.ecx = c.esi;  // 0042285F mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00422866);  // 00422861 call 0x0011EB50
    c.eax = c.esi;  // 00422866 mov eax, esi
    c.esi = Pop(c);  // 00422868 pop esi
    c.ecx = Pop(c);  // 00422869 pop ecx
    return Ret(c);  // 0042286A ret
loc_0042286B:
    c.esi = R32(c.esp + 0xCu);  // 0042286B mov esi, [esp+0x0C]
    Push(c, 0x7F5914u);  // 0042286F push 0x7F5914
    c.ecx = c.esi;  // 00422874 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x0042287B);  // 00422876 call 0x0011EB50
    c.eax = c.esi;  // 0042287B mov eax, esi
    c.esi = Pop(c);  // 0042287D pop esi
    c.ecx = Pop(c);  // 0042287E pop ecx
    return Ret(c);  // 0042287F ret
loc_00422880:
    c.esi = R32(c.esp + 0xCu);  // 00422880 mov esi, [esp+0x0C]
    Push(c, 0x7F58FCu);  // 00422884 push 0x7F58FC
    c.ecx = c.esi;  // 00422889 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00422890);  // 0042288B call 0x0011EB50
    c.eax = c.esi;  // 00422890 mov eax, esi
    c.esi = Pop(c);  // 00422892 pop esi
    c.ecx = Pop(c);  // 00422893 pop ecx
    return Ret(c);  // 00422894 ret
loc_00422895:
    c.esi = R32(c.esp + 0xCu);  // 00422895 mov esi, [esp+0x0C]
    Push(c, 0x7F58E4u);  // 00422899 push 0x7F58E4
    c.ecx = c.esi;  // 0042289E mov ecx, esi
    CallAt(c, 0x0011EB50, 0x004228A5);  // 004228A0 call 0x0011EB50
    c.eax = c.esi;  // 004228A5 mov eax, esi
    c.esi = Pop(c);  // 004228A7 pop esi
    c.ecx = Pop(c);  // 004228A8 pop ecx
    return Ret(c);  // 004228A9 ret
loc_004228AA:
    c.esi = R32(c.esp + 0xCu);  // 004228AA mov esi, [esp+0x0C]
    Push(c, 0x7F58CCu);  // 004228AE push 0x7F58CC
    c.ecx = c.esi;  // 004228B3 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x004228BA);  // 004228B5 call 0x0011EB50
    c.eax = c.esi;  // 004228BA mov eax, esi
    c.esi = Pop(c);  // 004228BC pop esi
    c.ecx = Pop(c);  // 004228BD pop ecx
    return Ret(c);  // 004228BE ret
loc_004228BF:
    c.esi = R32(c.esp + 0xCu);  // 004228BF mov esi, [esp+0x0C]
    Push(c, 0x7F58B4u);  // 004228C3 push 0x7F58B4
    c.ecx = c.esi;  // 004228C8 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x004228CF);  // 004228CA call 0x0011EB50
    c.eax = c.esi;  // 004228CF mov eax, esi
    c.esi = Pop(c);  // 004228D1 pop esi
    c.ecx = Pop(c);  // 004228D2 pop ecx
    return Ret(c);  // 004228D3 ret
loc_004228D4:
    c.esi = R32(c.esp + 0xCu);  // 004228D4 mov esi, [esp+0x0C]
    Push(c, 0x7F5898u);  // 004228D8 push 0x7F5898
    c.ecx = c.esi;  // 004228DD mov ecx, esi
    CallAt(c, 0x0011EB50, 0x004228E4);  // 004228DF call 0x0011EB50
    c.eax = c.esi;  // 004228E4 mov eax, esi
    c.esi = Pop(c);  // 004228E6 pop esi
    c.ecx = Pop(c);  // 004228E7 pop ecx
    return Ret(c);  // 004228E8 ret
loc_004228E9:
    if (c.ecx == 0x184F8FE7u) {  // 004228EF jnz 0x00422906
        c.esi = R32(c.esp + 0xCu);  // 004228F1 mov esi, [esp+0x0C]
        Push(c, 0x7F587Cu);  // 004228F5 push 0x7F587C
        c.ecx = c.esi;  // 004228FA mov ecx, esi
        CallAt(c, 0x0011EB50, 0x00422901);  // 004228FC call 0x0011EB50
        c.eax = c.esi;  // 00422901 mov eax, esi
        c.esi = Pop(c);  // 00422903 pop esi
        c.ecx = Pop(c);  // 00422904 pop ecx
        return Ret(c);  // 00422905 ret
    }
    if (c.ecx != 0xC57B880Bu) goto loc_00422981;  // 0042290C jnz 0x00422981
    if (c.esi == c.edx) {  // 00422910 jnz 0x0042291D
        Push(c, 0x4u);  // 00422912 push 0x04
        CallAt(c, R32(0x92222Cu), 0x0042291A);  // 00422914 call [0x0092222C]
        c.esp = c.esp + 0x4u;  // 0042291A add esp, 0x04
    }
    if (c.eax > 0x3u) goto loc_004229E2;  // 00422920 jnbe 0x004229E2
    switch (R32(c.eax * 4 + 0x422A44u)) {  // 00422926 jmp [eax*4+0x422A44]
    case 0x42292Du: goto loc_0042292D;
    case 0x422942u: goto loc_00422942;
    case 0x422957u: goto loc_00422957;
    case 0x42296Cu: goto loc_0042296C;
    default: return Jump(c, R32(c.eax * 4 + 0x422A44u));
    }
loc_0042292D:
    c.esi = R32(c.esp + 0xCu);  // 0042292D mov esi, [esp+0x0C]
    Push(c, 0x7F5860u);  // 00422931 push 0x7F5860
    c.ecx = c.esi;  // 00422936 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x0042293D);  // 00422938 call 0x0011EB50
    c.eax = c.esi;  // 0042293D mov eax, esi
    c.esi = Pop(c);  // 0042293F pop esi
    c.ecx = Pop(c);  // 00422940 pop ecx
    return Ret(c);  // 00422941 ret
loc_00422942:
    c.esi = R32(c.esp + 0xCu);  // 00422942 mov esi, [esp+0x0C]
    Push(c, 0x7F5844u);  // 00422946 push 0x7F5844
    c.ecx = c.esi;  // 0042294B mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00422952);  // 0042294D call 0x0011EB50
    c.eax = c.esi;  // 00422952 mov eax, esi
    c.esi = Pop(c);  // 00422954 pop esi
    c.ecx = Pop(c);  // 00422955 pop ecx
    return Ret(c);  // 00422956 ret
loc_00422957:
    c.esi = R32(c.esp + 0xCu);  // 00422957 mov esi, [esp+0x0C]
    Push(c, 0x7F5828u);  // 0042295B push 0x7F5828
    c.ecx = c.esi;  // 00422960 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00422967);  // 00422962 call 0x0011EB50
    c.eax = c.esi;  // 00422967 mov eax, esi
    c.esi = Pop(c);  // 00422969 pop esi
    c.ecx = Pop(c);  // 0042296A pop ecx
    return Ret(c);  // 0042296B ret
loc_0042296C:
    c.esi = R32(c.esp + 0xCu);  // 0042296C mov esi, [esp+0x0C]
    Push(c, 0x7F580Cu);  // 00422970 push 0x7F580C
    c.ecx = c.esi;  // 00422975 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x0042297C);  // 00422977 call 0x0011EB50
    c.eax = c.esi;  // 0042297C mov eax, esi
    c.esi = Pop(c);  // 0042297E pop esi
    c.ecx = Pop(c);  // 0042297F pop ecx
    return Ret(c);  // 00422980 ret
loc_00422981:
    if (c.ecx == 0x53CB37A7u) {  // 00422987 jnz 0x0042299E
        c.esi = R32(c.esp + 0xCu);  // 00422989 mov esi, [esp+0x0C]
        Push(c, 0x7F57F0u);  // 0042298D push 0x7F57F0
        c.ecx = c.esi;  // 00422992 mov ecx, esi
        CallAt(c, 0x0011EB50, 0x00422999);  // 00422994 call 0x0011EB50
        c.eax = c.esi;  // 00422999 mov eax, esi
        c.esi = Pop(c);  // 0042299B pop esi
        c.ecx = Pop(c);  // 0042299C pop ecx
        return Ret(c);  // 0042299D ret
    }
    if (c.ecx == 0x8460215Du) {  // 004229A4 jnz 0x004229BB
        c.esi = R32(c.esp + 0xCu);  // 004229A6 mov esi, [esp+0x0C]
        Push(c, 0x7F57D4u);  // 004229AA push 0x7F57D4
        c.ecx = c.esi;  // 004229AF mov ecx, esi
        CallAt(c, 0x0011EB50, 0x004229B6);  // 004229B1 call 0x0011EB50
        c.eax = c.esi;  // 004229B6 mov eax, esi
        c.esi = Pop(c);  // 004229B8 pop esi
        c.ecx = Pop(c);  // 004229B9 pop ecx
        return Ret(c);  // 004229BA ret
    }
    if (c.ecx != 0x6E31D43u) goto loc_004229E2;  // 004229C1 jnz 0x004229E2
    c.esi = R32(c.esp + 0xCu);  // 004229C3 mov esi, [esp+0x0C]
    Push(c, c.ecx);  // 004229C7 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 004229C8 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 004229CC mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004229CE mov [esp+0x1C], esp
    Push(c, c.esi);  // 004229D2 push esi
    W32(c.eax, c.ecx);  // 004229D3 mov [eax], ecx
    CallAt(c, 0x0041AA00, 0x004229DA);  // 004229D5 call 0x0041AA00
    c.esp = c.esp + 0x8u;  // 004229DA add esp, 0x08
    c.eax = c.esi;  // 004229DD mov eax, esi
    c.esi = Pop(c);  // 004229DF pop esi
    c.ecx = Pop(c);  // 004229E0 pop ecx
    return Ret(c);  // 004229E1 ret
loc_004229E2:
    c.esi = R32(c.esp + 0xCu);  // 004229E2 mov esi, [esp+0x0C]
    Push(c, 0x922E90u);  // 004229E6 push 0x922E90
    c.ecx = c.esi;  // 004229EB mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x004229F2);  // 004229ED call 0x0011D5E0
    c.eax = c.esi;  // 004229F2 mov eax, esi
    c.esi = Pop(c);  // 004229F4 pop esi
    c.ecx = Pop(c);  // 004229F5 pop ecx
    return Ret(c);  // 004229F6 ret
}

// BroLvl_prologue_NearestAxisBySpine (0042B910): calls the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Scr_DistanceSquared, DynArray_Resize, DynArray_PushBack, Scr_Free, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Scr_VectorToAngles, the script interface's Scr_RandomFloat ("Bip01 Spine1"), DynArray_Resize, Scr_StartThread_ent_vec_f_str_f_PROLOGUE, the script interface's Scr_RandomInt (2 times), the script interface's Scr_RandomFloat ("Bip01 Spine1"), DynArray_Resize, Scr_StartThread_ent_vec_f_str_f_PROLOGUE, DynArray_Resize, the script interface's GScr_Delete, Scr_Free (2 times); sets to 1 the byte +0xD4 of an object it holds (the level object for a notify); threads of BroScr_DeathPhysicsLaunch_2FromTag_2; in an SEH frame, its script strings released
void BroLvl_prologue_NearestAxisBySpine(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    bool zf = false;  // the zero flag 0042BEC5 jz reads, set on both ways in
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 0042B910 push 0xFFFFFFFF
    Push(c, 0x33BCEBu);  // 0042B912 push 0x33BCEB
    c.eax = R32(c.fs_base);  // 0042B917 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042B91D push eax
    W32(c.fs_base, c.esp);  // 0042B91E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xB4u;  // 0042B925 sub esp, 0xB4
    LoadSS(c, 0, R32(0x83EB40u));  // 0042B92B movss xmm0, dword ptr [0x0083EB40]
    Push(c, c.ebx);  // 0042B933 push ebx
    Push(c, c.ebp);  // 0042B934 push ebp
    Push(c, c.esi);  // 0042B935 push esi
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0042B936 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x7F4E14u));  // 0042B93C movss xmm0, dword ptr [0x007F4E14]
    Push(c, c.edi);  // 0042B944 push edi
    c.edi = 0u;  // 0042B945 xor edi, edi
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 0042B947 movss [esp+0xA0], xmm0
    c.xmm[0] = X86Xmm{};  // 0042B950 xorps xmm0, xmm0
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 0042B953 movss [esp+0xA4], xmm0
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 0042B95C movss [esp+0xA8], xmm0
    W32(c.esp + 0x24u, c.edi);  // 0042B965 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 0042B969 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 0042B96D mov [esp+0x2C], edi
    Push(c, 0x83208Cu);  // 0042B971 push 0x83208C
    c.ecx = c.esp + 0x24u;  // 0042B976 lea ecx, [esp+0x24]
    W32(c.esp + 0xD0u, c.edi);  // 0042B97A mov [esp+0xD0], edi
    CallAt(c, 0x0011EB50, 0x0042B986);  // 0042B981 call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 0042B986 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0042B98A push eax
    c.ecx = c.esp + 0x28u;  // 0042B98B lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0042B98F push ecx
    W8(c.esp + 0xD4u, uint8_t(0x1u));  // 0042B990 mov byte ptr [esp+0xD4], 0x01
    CallAt(c, R32(0x9223D0u), 0x0042B99E);  // 0042B998 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0042B99E add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0042B9A1 lea ecx, [esp+0x20]
    W8(c.esp + 0xCCu, uint8_t(0x0u));  // 0042B9A5 mov byte ptr [esp+0xCC], 0x00
    CallAt(c, 0x0011D640, 0x0042B9B2);  // 0042B9AD call 0x0011D640
    c.esi = 0u;  // 0042B9B2 xor esi, esi
    c.ebx = 0u;  // 0042B9B4 xor ebx, ebx
    W32(c.esp + 0x10u, c.esi);  // 0042B9B6 mov [esp+0x10], esi
    W32(c.esp + 0x14u, c.edi);  // 0042B9BA mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.ebx);  // 0042B9BE mov [esp+0x18], ebx
    c.ecx = R32(c.esp + 0x2Cu);  // 0042B9C2 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 0042B9C6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0042B9CA setnle al
    W8(c.esp + 0xCCu, uint8_t(0x2u));  // 0042B9CD mov byte ptr [esp+0xCC], 0x02
    if (c.eax == c.edi) goto loc_0042BAC9;  // 0042B9D7 jz 0x0042BAC9
    c.edx = R32(c.esp + 0x1Cu);  // 0042B9DD mov edx, [esp+0x1C]
    W32(c.esp + 0x1Cu, c.edx);  // 0042B9E1 mov [esp+0x1C], edx
    c.esi = 0x1u;  // 0042B9E5 mov esi, 0x01
    c.ebx = c.ebx;  // 0042B9EA lea ebx, [ebx]
loc_0042B9F0:
    c.ebp = c.esi - 0x1u;  // 0042B9F0 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0042B9F5 jnb 0x0042B9FF
        c.eax = R32(c.esp + 0x24u);  // 0042B9F7 mov eax, [esp+0x24]
        c.eax = c.eax + c.edi;  // 0042B9FB add eax, edi
        goto loc_0042BA14;  // 0042B9FD jmp 0x0042BA14
    }
    c.ecx = c.esi + 0x3u;  // 0042B9FF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0042BA02 push ecx
    Push(c, c.esi);  // 0042BA03 push esi
    c.ecx = c.esp + 0x2Cu;  // 0042BA04 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0042BA0D);  // 0042BA08 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 0042BA0D mov edx, [esp+0x24]
    c.eax = c.edi + c.edx * 1;  // 0042BA11 lea eax, [edi+edx*1]
loc_0042BA14:
    c.eax = R32(c.eax);  // 0042BA14 mov eax, [eax]
    Push(c, c.eax);  // 0042BA16 push eax
    c.ecx = c.esp + 0x98u;  // 0042BA17 lea ecx, [esp+0x98]
    Push(c, c.ecx);  // 0042BA1E push ecx
    CallAt(c, R32(0x922B20u), 0x0042BA25);  // 0042BA1F call [0x00922B20]
    c.edx = R32(c.eax);  // 0042BA25 mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 0042BA27 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 0042BA2B mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 0042BA2E mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0042BA32 mov edx, [eax+0x08]
    c.eax = c.esp + 0xA8u;  // 0042BA35 lea eax, [esp+0xA8]
    Push(c, c.eax);  // 0042BA3C push eax
    c.ecx = c.esp + 0x4Cu;  // 0042BA3D lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0042BA41 push ecx
    W32(c.esp + 0x58u, c.edx);  // 0042BA42 mov [esp+0x58], edx
    CallAt(c, R32(0x92226Cu), 0x0042BA4C);  // 0042BA46 call [0x0092226C]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 0042BA4C fld [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 0042BA50 add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0042BA53 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0042BA55 fstp st0
    if (da > db) {  // 0042BA57 jbe 0x0042BA60
        c.eax = 0x1u;  // 0042BA59 mov eax, 0x01
        goto loc_0042BA62;  // 0042BA5E jmp 0x0042BA62
    }
    c.eax = 0u;  // 0042BA60 xor eax, eax
loc_0042BA62:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0042BA62 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0042BA6D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0042BAA5;  // 0042BA71 jnp 0x0042BAA5
    if (c.ebp < R32(c.esp + 0x2Cu)) {  // 0042BA77 jnb 0x0042BA82
        c.edx = R32(c.esp + 0x24u);  // 0042BA79 mov edx, [esp+0x24]
        c.eax = c.edi + c.edx * 1;  // 0042BA7D lea eax, [edi+edx*1]
        goto loc_0042BA97;  // 0042BA80 jmp 0x0042BA97
    }
    c.eax = c.esi + 0x3u;  // 0042BA82 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0042BA85 push eax
    Push(c, c.esi);  // 0042BA86 push esi
    c.ecx = c.esp + 0x2Cu;  // 0042BA87 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0042BA90);  // 0042BA8B call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 0042BA90 mov ecx, [esp+0x24]
    c.eax = c.edi + c.ecx * 1;  // 0042BA94 lea eax, [edi+ecx*1]
loc_0042BA97:
    Push(c, c.eax);  // 0042BA97 push eax
    c.ecx = c.esp + 0x14u;  // 0042BA98 lea ecx, [esp+0x14]
    CallAt(c, 0x00015B50, 0x0042BAA1);  // 0042BA9C call 0x00015B50
    c.ebx = R32(c.esp + 0x18u);  // 0042BAA1 mov ebx, [esp+0x18]
loc_0042BAA5:
    c.ecx = R32(c.esp + 0x2Cu);  // 0042BAA5 mov ecx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 0042BAA9 inc esi
    c.eax = 0u;  // 0042BAAA xor eax, eax
    c.edi = c.edi + 0x4u;  // 0042BAAC add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0042BAAF lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0042BAB4 setl al
    if (c.eax != 0) goto loc_0042B9F0;  // 0042BAB9 jnz 0x0042B9F0
    if (c.ebx != 0) goto loc_0042BAE9;  // 0042BAC1 jnz 0x0042BAE9
    c.esi = R32(c.esp + 0x10u);  // 0042BAC3 mov esi, [esp+0x10]
    c.edi = 0u;  // 0042BAC7 xor edi, edi
loc_0042BAC9:
    ua = c.esi; ub = c.edi;
    W8(c.esp + 0xCCu, uint8_t(0x0u));  // 0042BACB mov byte ptr [esp+0xCC], 0x00
    if (ua != ub) {  // 0042BAD3 jz 0x0042BADE
        Push(c, c.esi);  // 0042BAD5 push esi
        CallAt(c, 0x002F5E10, 0x0042BADB);  // 0042BAD6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0042BADB add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 0042BADE mov eax, [esp+0x24]
    zf = c.eax == c.edi;  // 0042BAE2 cmp eax, edi
    goto loc_0042BEBA;  // 0042BAE4 jmp 0x0042BEBA
loc_0042BAE9:
    c.eax = 0u;  // 0042BAE9 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(0x5u)) ? 1u : 0u);  // 0042BAEE setnle al
    c.ebp = 0u;  // 0042BAF1 xor ebp, ebp
    W32(c.esp + 0x64u, c.ebx);  // 0042BAF3 mov [esp+0x64], ebx
    if (c.eax != c.ebp) {  // 0042BAF9 jz 0x0042BB04
        c.eax = c.ebx - 0x5u;  // 0042BAFB lea eax, [ebx-0x05]
        W32(c.esp + 0x20u, c.eax);  // 0042BAFE mov [esp+0x20], eax
        goto loc_0042BB08;  // 0042BB02 jmp 0x0042BB08
    }
    W32(c.esp + 0x20u, c.ebp);  // 0042BB04 mov [esp+0x20], ebp
loc_0042BB08:
    c.eax = 0u;  // 0042BB08 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(c.ebp)) ? 1u : 0u);  // 0042BB0C setnle al
    if (c.eax == c.ebp) goto loc_0042BE9B;  // 0042BB11 jz 0x0042BE9B
    c.esi = 0x1u;  // 0042BB17 mov esi, 0x01
    c.esp = c.esp;  // 0042BB1C lea esp, [esp]
loc_0042BB20:
    c.edi = R32(c.esp + 0x20u);  // 0042BB20 mov edi, [esp+0x20]
    c.ecx = c.esi - 0x1u;  // 0042BB24 lea ecx, [esi-0x01]
    if (c.ecx != c.edi) goto loc_0042BD2D;  // 0042BB29 jnz 0x0042BD2D
    c.ecx = R32(0x921CD0u);  // 0042BB2F mov ecx, [0x00921CD0]
    Push(c, c.ecx);  // 0042BB35 push ecx
    c.edx = c.esp + 0xB0u;  // 0042BB36 lea edx, [esp+0xB0]
    Push(c, c.edx);  // 0042BB3D push edx
    CallAt(c, R32(0x922B20u), 0x0042BB44);  // 0042BB3E call [0x00922B20]
    c.ecx = R32(c.eax);  // 0042BB44 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0042BB46 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0042BB49 mov eax, [eax+0x08]
    W32(c.esp + 0x68u, c.eax);  // 0042BB4C mov [esp+0x68], eax
    c.eax = R32(c.esp + 0x20u);  // 0042BB50 mov eax, [esp+0x20]
    c.ebx = c.esi - 0x1u;  // 0042BB54 lea ebx, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 0042BB57 add esp, 0x08
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x58u, c.ecx);  // 0042BB5C mov [esp+0x58], ecx
    W32(c.esp + 0x5Cu, c.edx);  // 0042BB60 mov [esp+0x5C], edx
    if (ua < ub) {  // 0042BB64 jnb 0x0042BB6F
        c.ecx = R32(c.esp + 0x10u);  // 0042BB66 mov ecx, [esp+0x10]
        c.edi = c.ecx + c.ebp * 1;  // 0042BB6A lea edi, [ecx+ebp*1]
        goto loc_0042BB84;  // 0042BB6D jmp 0x0042BB84
    }
    c.edx = c.esi + 0x3u;  // 0042BB6F lea edx, [esi+0x03]
    Push(c, c.edx);  // 0042BB72 push edx
    Push(c, c.esi);  // 0042BB73 push esi
    c.ecx = c.esp + 0x18u;  // 0042BB74 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0042BB7D);  // 0042BB78 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 0042BB7D mov eax, [esp+0x10]
    c.edi = c.eax + c.ebp * 1;  // 0042BB81 lea edi, [eax+ebp*1]
loc_0042BB84:
    c.eax = c.edi;  // 0042BB84 mov eax, edi
    c.ecx = R32(c.eax);  // 0042BB86 mov ecx, [eax]
    Push(c, c.ecx);  // 0042BB88 push ecx
    c.edx = c.esp + 0xBCu;  // 0042BB89 lea edx, [esp+0xBC]
    Push(c, c.edx);  // 0042BB90 push edx
    CallAt(c, R32(0x922B20u), 0x0042BB97);  // 0042BB91 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0042BB97 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0042BB99 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0042BB9C mov eax, [eax+0x08]
    W32(c.esp + 0x8Cu, c.ecx);  // 0042BB9F mov [esp+0x8C], ecx
    LoadSS(c, 2, R32(c.esp + 0x8Cu));  // 0042BBA6 movss xmm2, dword ptr [esp+0x8C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x60u);  // 0042BBAF subss xmm2, [esp+0x60]
    W32(c.esp + 0x90u, c.edx);  // 0042BBB5 mov [esp+0x90], edx
    LoadSS(c, 1, R32(c.esp + 0x90u));  // 0042BBBC movss xmm1, dword ptr [esp+0x90]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x64u);  // 0042BBC5 subss xmm1, [esp+0x64]
    W32(c.esp + 0x94u, c.eax);  // 0042BBCB mov [esp+0x94], eax
    LoadSS(c, 0, R32(c.esp + 0x94u));  // 0042BBD2 movss xmm0, dword ptr [esp+0x94]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x68u);  // 0042BBDB subss xmm0, [esp+0x68]
    c.ecx = c.esp + 0x9Cu;  // 0042BBE1 lea ecx, [esp+0x9C]
    Push(c, c.ecx);  // 0042BBE8 push ecx
    c.edx = c.esp + 0x58u;  // 0042BBE9 lea edx, [esp+0x58]
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 0042BBED movss [esp+0xA8], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0042BBF6 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 0042BBFE push edx
    W32(c.esp + 0xA4u, c.xmm[2].u[0]);  // 0042BBFF movss [esp+0xA4], xmm2
    W32(c.esp + 0xA8u, c.xmm[1].u[0]);  // 0042BC08 movss [esp+0xA8], xmm1
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0042BC11 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0042BC17 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0042BC1D movss [esp+0x64], xmm0
    CallAt(c, R32(0x922284u), 0x0042BC29);  // 0042BC23 call [0x00922284]
    c.ecx = R32(c.esp + 0x60u);  // 0042BC29 mov ecx, [esp+0x60]
    LoadSS(c, 0, R32(0x83EB3Cu));  // 0042BC2D movss xmm0, dword ptr [0x0083EB3C]
    c.eax = R32(c.esp + 0x5Cu);  // 0042BC35 mov eax, [esp+0x5C]
    c.edx = R32(c.esp + 0x64u);  // 0042BC39 mov edx, [esp+0x64]
    W32(c.esp + 0x48u, c.ecx);  // 0042BC3D mov [esp+0x48], ecx
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0042BC41 movss [esp+0x78], xmm0
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0042BC47 movss xmm0, dword ptr [esp+0x48]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0042BC4D movss [esp+0x7C], xmm0
    c.xmm[0] = X86Xmm{};  // 0042BC53 xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x7Cu);  // 0042BC56 mov ecx, [esp+0x7C]
    W32(c.esp + 0x44u, c.eax);  // 0042BC5A mov [esp+0x44], eax
    c.eax = R32(c.esp + 0x78u);  // 0042BC5E mov eax, [esp+0x78]
    W32(c.esp + 0x4Cu, c.edx);  // 0042BC62 mov [esp+0x4C], edx
    c.esp = c.esp + 0x10u;  // 0042BC66 add esp, 0x10
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0042BC69 movss [esp+0x70], xmm0
    c.edx = R32(c.esp + 0x70u);  // 0042BC6F mov edx, [esp+0x70]
    W32(c.esp + 0x38u, c.ecx);  // 0042BC73 mov [esp+0x38], ecx
    Push(c, 0x7F6214u);  // 0042BC77 push 0x7F6214
    c.ecx = c.esp + 0x80u;  // 0042BC7C lea ecx, [esp+0x80]
    W32(c.esp + 0x38u, c.eax);  // 0042BC83 mov [esp+0x38], eax
    W32(c.esp + 0x40u, c.edx);  // 0042BC87 mov [esp+0x40], edx
    CallAt(c, 0x0011EB50, 0x0042BC90);  // 0042BC8B call 0x0011EB50
    W32(c.esp + 0x30u, c.eax);  // 0042BC90 mov [esp+0x30], eax
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0042BC94 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, 0x42480000u);  // 0042BC9C push 0x42480000
    W8(c.esp + 0xD0u, uint8_t(0x3u));  // 0042BCA1 mov byte ptr [esp+0xD0], 0x03
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0042BCA9 movss [esp+0x20], xmm0
    CallAt(c, R32(0x922230u), 0x0042BCB5);  // 0042BCAF call [0x00922230]
    c.eax = R32(c.esp + 0x1Cu);  // 0042BCB5 mov eax, [esp+0x1C]
    { uint32_t ea = (uint32_t)(0x83EBA0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0042BCB9 fadd [0x0083EBA0]
    c.esp = c.esp + 0x4u;  // 0042BCBF add esp, 0x04
    ua = c.ebx; ub = c.eax;
    FstpF(c, c.esp + 0x74u);  // 0042BCC4 fstp [esp+0x74]
    if (ua >= ub) {  // 0042BCC8 jb 0x0042BCDF
        c.eax = c.esi + 0x3u;  // 0042BCCA lea eax, [esi+0x03]
        Push(c, c.eax);  // 0042BCCD push eax
        Push(c, c.esi);  // 0042BCCE push esi
        c.ecx = c.esp + 0x18u;  // 0042BCCF lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x0042BCD8);  // 0042BCD3 call 0x00015A90
        c.ecx = R32(c.esp + 0x10u);  // 0042BCD8 mov ecx, [esp+0x10]
        c.edi = c.ecx + c.ebp * 1;  // 0042BCDC lea edi, [ecx+ebp*1]
    }
    c.eax = R32(c.esp + 0x30u);  // 0042BCDF mov eax, [esp+0x30]
    c.edx = c.esp + 0x1Cu;  // 0042BCE3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0042BCE7 push edx
    Push(c, c.eax);  // 0042BCE8 push eax
    c.ecx = c.esp + 0x7Cu;  // 0042BCE9 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 0042BCED push ecx
    c.edx = c.esp + 0x40u;  // 0042BCEE lea edx, [esp+0x40]
    Push(c, c.edx);  // 0042BCF2 push edx
    Push(c, c.ecx);  // 0042BCF3 push ecx
    c.ecx = R32(c.edi);  // 0042BCF4 mov ecx, [edi]
    c.eax = c.esp;  // 0042BCF6 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0042BCF8 mov [esp+0x44], esp
    Push(c, 0x132C80u);  // 0042BCFC push 0x132C80
    Push(c, 0x0u);  // 0042BD01 push 0x00
    Push(c, 0x0u);  // 0042BD03 push 0x00
    Push(c, 0x0u);  // 0042BD05 push 0x00
    Push(c, 0x0u);  // 0042BD07 push 0x00
    W32(c.eax, c.ecx);  // 0042BD09 mov [eax], ecx
    CallAt(c, 0x0045B100, 0x0042BD10);  // 0042BD0B call 0x0045B100
    c.esp = c.esp + 0x28u;  // 0042BD10 add esp, 0x28
    c.ecx = c.esp + 0x7Cu;  // 0042BD13 lea ecx, [esp+0x7C]
    W8(c.esp + 0xCCu, uint8_t(0x2u));  // 0042BD17 mov byte ptr [esp+0xCC], 0x02
    CallAt(c, 0x0011D640, 0x0042BD24);  // 0042BD1F call 0x0011D640
    c.ebx = R32(c.esp + 0x18u);  // 0042BD24 mov ebx, [esp+0x18]
    goto loc_0042BE7F;  // 0042BD28 jmp 0x0042BE7F
loc_0042BD2D:
    c.edx = 0u;  // 0042BD2D xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0042BD31 setnle dl
    c.ecx = c.edx;  // 0042BD34 mov ecx, edx
    if (c.ecx == 0) goto loc_0042BE4B;  // 0042BD38 jz 0x0042BE4B
    if (c.eax == 0) goto loc_0042BE4B;  // 0042BD40 jz 0x0042BE4B
    Push(c, 0x3Cu);  // 0042BD46 push 0x3C
    CallAt(c, R32(0x92222Cu), 0x0042BD4E);  // 0042BD48 call [0x0092222C]
    Push(c, 0x168u);  // 0042BD4E push 0x168
    c.edi = c.eax;  // 0042BD53 mov edi, eax
    CallAt(c, R32(0x92222Cu), 0x0042BD5B);  // 0042BD55 call [0x0092222C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0042BD5B cvtsi2ss xmm0, eax
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0042BD5F movss [esp+0x4C], xmm0
    c.xmm[0] = X86Xmm{};  // 0042BD65 xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x4Cu);  // 0042BD68 mov ecx, [esp+0x4C]
    c.edi = c.edi + 0x2Du;  // 0042BD6C add edi, 0x2D
    c.xmm[1].f[0] = float(int32_t(c.edi));  // 0042BD6F cvtsi2ss xmm1, edi
    c.esp = c.esp + 0x8u;  // 0042BD73 add esp, 0x08
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0042BD76 movss [esp+0x40], xmm1
    c.eax = R32(c.esp + 0x40u);  // 0042BD7C mov eax, [esp+0x40]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0042BD80 movss [esp+0x48], xmm0
    c.edx = R32(c.esp + 0x48u);  // 0042BD86 mov edx, [esp+0x48]
    W32(c.esp + 0x38u, c.ecx);  // 0042BD8A mov [esp+0x38], ecx
    Push(c, 0x7F6214u);  // 0042BD8E push 0x7F6214
    c.ecx = c.esp + 0x7Cu;  // 0042BD93 lea ecx, [esp+0x7C]
    W32(c.esp + 0x38u, c.eax);  // 0042BD97 mov [esp+0x38], eax
    W32(c.esp + 0x40u, c.edx);  // 0042BD9B mov [esp+0x40], edx
    CallAt(c, 0x0011EB50, 0x0042BDA4);  // 0042BD9F call 0x0011EB50
    c.edi = c.eax;  // 0042BDA4 mov edi, eax
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0042BDA6 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, 0x42480000u);  // 0042BDAE push 0x42480000
    W8(c.esp + 0xD0u, uint8_t(0x4u));  // 0042BDB3 mov byte ptr [esp+0xD0], 0x04
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0042BDBB movss [esp+0x94], xmm0
    CallAt(c, R32(0x922230u), 0x0042BDCA);  // 0042BDC4 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EF38u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0042BDCA fadd [0x0083EF38]
    c.eax = c.esi - 0x1u;  // 0042BDD0 lea eax, [esi-0x01]
    c.esp = c.esp + 0x4u;  // 0042BDD3 add esp, 0x04
    ua = c.eax; ub = c.ebx;
    FstpF(c, c.esp + 0x80u);  // 0042BDD8 fstp [esp+0x80]
    if (ua < ub) {  // 0042BDDF jnb 0x0042BDE9
        c.ecx = R32(c.esp + 0x10u);  // 0042BDE1 mov ecx, [esp+0x10]
        c.ecx = c.ecx + c.ebp;  // 0042BDE5 add ecx, ebp
        goto loc_0042BE02;  // 0042BDE7 jmp 0x0042BE02
    }
    c.edx = c.esi + 0x3u;  // 0042BDE9 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0042BDEC push edx
    Push(c, c.esi);  // 0042BDED push esi
    c.ecx = c.esp + 0x18u;  // 0042BDEE lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0042BDF7);  // 0042BDF2 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 0042BDF7 mov eax, [esp+0x10]
    c.ebx = R32(c.esp + 0x18u);  // 0042BDFB mov ebx, [esp+0x18]
    c.ecx = c.eax + c.ebp * 1;  // 0042BDFF lea ecx, [eax+ebp*1]
loc_0042BE02:
    c.edx = c.esp + 0x90u;  // 0042BE02 lea edx, [esp+0x90]
    Push(c, c.edx);  // 0042BE09 push edx
    Push(c, c.edi);  // 0042BE0A push edi
    c.eax = c.esp + 0x88u;  // 0042BE0B lea eax, [esp+0x88]
    Push(c, c.eax);  // 0042BE12 push eax
    c.edx = c.esp + 0x40u;  // 0042BE13 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0042BE17 push edx
    Push(c, c.ecx);  // 0042BE18 push ecx
    c.ecx = R32(c.ecx);  // 0042BE19 mov ecx, [ecx]
    c.eax = c.esp;  // 0042BE1B mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0042BE1D mov [esp+0x44], esp
    Push(c, 0x132C80u);  // 0042BE21 push 0x132C80
    Push(c, 0x0u);  // 0042BE26 push 0x00
    Push(c, 0x0u);  // 0042BE28 push 0x00
    Push(c, 0x0u);  // 0042BE2A push 0x00
    Push(c, 0x0u);  // 0042BE2C push 0x00
    W32(c.eax, c.ecx);  // 0042BE2E mov [eax], ecx
    CallAt(c, 0x0045B100, 0x0042BE35);  // 0042BE30 call 0x0045B100
    c.esp = c.esp + 0x28u;  // 0042BE35 add esp, 0x28
    c.ecx = c.esp + 0x78u;  // 0042BE38 lea ecx, [esp+0x78]
    W8(c.esp + 0xCCu, uint8_t(0x2u));  // 0042BE3C mov byte ptr [esp+0xCC], 0x02
    CallAt(c, 0x0011D640, 0x0042BE49);  // 0042BE44 call 0x0011D640
    goto loc_0042BE7F;  // 0042BE49 jmp 0x0042BE7F
loc_0042BE4B:
    c.edx = c.esi - 0x1u;  // 0042BE4B lea edx, [esi-0x01]
    if (c.edx < c.ebx) {  // 0042BE50 jnb 0x0042BE5A
        c.eax = R32(c.esp + 0x10u);  // 0042BE52 mov eax, [esp+0x10]
        c.eax = c.eax + c.ebp;  // 0042BE56 add eax, ebp
        goto loc_0042BE73;  // 0042BE58 jmp 0x0042BE73
    }
    c.ecx = c.esi + 0x3u;  // 0042BE5A lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0042BE5D push ecx
    Push(c, c.esi);  // 0042BE5E push esi
    c.ecx = c.esp + 0x18u;  // 0042BE5F lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0042BE68);  // 0042BE63 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 0042BE68 mov edx, [esp+0x10]
    c.ebx = R32(c.esp + 0x18u);  // 0042BE6C mov ebx, [esp+0x18]
    c.eax = c.edx + c.ebp * 1;  // 0042BE70 lea eax, [edx+ebp*1]
loc_0042BE73:
    c.eax = R32(c.eax);  // 0042BE73 mov eax, [eax]
    Push(c, c.eax);  // 0042BE75 push eax
    CallAt(c, R32(0x922540u), 0x0042BE7C);  // 0042BE76 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0042BE7C add esp, 0x04
loc_0042BE7F:
    c.edx = R32(c.esp + 0x64u);  // 0042BE7F mov edx, [esp+0x64]
    c.esi = c.esi + 1u;  // 0042BE83 inc esi
    c.ecx = 0u;  // 0042BE84 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 0042BE86 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 0042BE89 add ebp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 0042BE8E setl cl
    c.eax = c.ecx;  // 0042BE91 mov eax, ecx
    if (c.eax != 0) goto loc_0042BB20;  // 0042BE95 jnz 0x0042BB20
loc_0042BE9B:
    c.eax = R32(c.esp + 0x10u);  // 0042BE9B mov eax, [esp+0x10]
    ua = c.eax;
    W8(c.esp + 0xCCu, uint8_t(0x0u));  // 0042BEA1 mov byte ptr [esp+0xCC], 0x00
    if (ua != 0) {  // 0042BEA9 jz 0x0042BEB4
        Push(c, c.eax);  // 0042BEAB push eax
        CallAt(c, 0x002F5E10, 0x0042BEB1);  // 0042BEAC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0042BEB1 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 0042BEB4 mov eax, [esp+0x24]
    zf = c.eax == 0;  // 0042BEB8 test eax, eax
loc_0042BEBA:
    W32(c.esp + 0xCCu, 0xFFFFFFFFu);  // 0042BEBA mov dword ptr [esp+0xCC], 0xFFFFFFFF
    if (!zf) {  // 0042BEC5 jz 0x0042BED0
        Push(c, c.eax);  // 0042BEC7 push eax
        CallAt(c, 0x002F5E10, 0x0042BECD);  // 0042BEC8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0042BECD add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xC4u);  // 0042BED0 mov ecx, [esp+0xC4]
    c.edi = Pop(c);  // 0042BED7 pop edi
    c.esi = Pop(c);  // 0042BED8 pop esi
    c.ebp = Pop(c);  // 0042BED9 pop ebp
    W32(c.fs_base, c.ecx);  // 0042BEDA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0042BEE1 pop ebx
    c.esp = c.esp + 0xC0u;  // 0042BEE2 add esp, 0xC0
    return Ret(c);  // 0042BEE8 ret
}

// BroLvl_prologue_Event4Mortars (00446D40): calls HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("artillery_dirt_low"), Scr_GetEntArray ("event4_mortars_hilltop"), Scr_StartThread_ent_arrent_hash_hash_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("artillery_water"), Scr_GetEntArray ("event4_mortars1_canal"), Scr_StartThread_ent_arrent_hash_hash_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("artillery_distant_buidling"), Scr_GetEntArray ("event4_mortars_2d_chunks"), Scr_StartThread_ent_arrent_hash_hash_PROLOGUE, Scr_Free; sets to 1 the byte +0x4C of an object it holds (the level object for a notify); threads of BroScr_MortarGroupShuffledLoop; in an SEH frame, its script strings released
void BroLvl_prologue_Event4Mortars(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00446D40 push ebp
    c.ebp = c.esp;  // 00446D41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 00446D43 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 00446D46 push 0xFFFFFFFF
    Push(c, 0x33CF5Cu);  // 00446D48 push 0x33CF5C
    c.eax = R32(c.fs_base);  // 00446D4D mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00446D53 push eax
    W32(c.fs_base, c.esp);  // 00446D54 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00446D5B sub esp, 0x28
    Push(c, c.ebx);  // 00446D5E push ebx
    Push(c, c.esi);  // 00446D5F push esi
    c.esi = R32(0x921CBCu);  // 00446D60 mov esi, [0x00921CBC]
    Push(c, c.edi);  // 00446D66 push edi
    c.eax = c.esp + 0x10u;  // 00446D67 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00446D6B push eax
    c.ecx = c.esp + 0x18u;  // 00446D6C lea ecx, [esp+0x18]
    c.esi = c.esi + 0x2E8u;  // 00446D70 add esi, 0x2E8
    Push(c, c.ecx);  // 00446D76 push ecx
    c.edi = 0x5C78FB33u;  // 00446D77 mov edi, 0x5C78FB33
    c.ecx = c.esi;  // 00446D7C mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 00446D7E mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x00446D87);  // 00446D82 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00446D87 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 00446D8A mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 00446D90 jnz 0x00446DB3
        c.edx = R32(0x922EC0u);  // 00446D92 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x1Cu;  // 00446D98 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 00446D9C push eax
        c.ecx = c.esp + 0x18u;  // 00446D9D lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00446DA1 push ecx
        c.ecx = c.esi;  // 00446DA2 mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 00446DA4 mov [esp+0x24], edi
        W32(c.esp + 0x28u, c.edx);  // 00446DA8 mov [esp+0x28], edx
        CallAt(c, 0x004608A0, 0x00446DB1);  // 00446DAC call 0x004608A0
        c.eax = R32(c.eax);  // 00446DB1 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x3u);  // 00446DB3 mov dword ptr [eax+0x0C], 0x03
    c.esi = R32(0x921CBCu);  // 00446DBA mov esi, [0x00921CBC]
    c.edx = c.esp + 0x14u;  // 00446DC0 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00446DC4 push edx
    c.eax = c.esp + 0x14u;  // 00446DC5 lea eax, [esp+0x14]
    c.esi = c.esi + 0x208u;  // 00446DC9 add esi, 0x208
    Push(c, c.eax);  // 00446DCF push eax
    c.ecx = c.esi;  // 00446DD0 mov ecx, esi
    W32(c.esp + 0x1Cu, c.edi);  // 00446DD2 mov [esp+0x1C], edi
    CallAt(c, 0x0045E6D0, 0x00446DDB);  // 00446DD6 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00446DDB mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00446DDE mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 00446DE4 jnz 0x00446E07
        c.ecx = R32(0x922EC0u);  // 00446DE6 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x1Cu;  // 00446DEC lea edx, [esp+0x1C]
        Push(c, c.edx);  // 00446DF0 push edx
        c.eax = c.esp + 0x18u;  // 00446DF1 lea eax, [esp+0x18]
        W32(c.esp + 0x24u, c.ecx);  // 00446DF5 mov [esp+0x24], ecx
        Push(c, c.eax);  // 00446DF9 push eax
        c.ecx = c.esi;  // 00446DFA mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 00446DFC mov [esp+0x24], edi
        CallAt(c, 0x004608A0, 0x00446E05);  // 00446E00 call 0x004608A0
        c.eax = R32(c.eax);  // 00446E05 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x9u);  // 00446E07 mov dword ptr [eax+0x0C], 0x09
    c.esi = R32(0x921CBCu);  // 00446E0E mov esi, [0x00921CBC]
    c.ecx = c.esp + 0x14u;  // 00446E14 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00446E18 push ecx
    c.edx = c.esp + 0x14u;  // 00446E19 lea edx, [esp+0x14]
    c.esi = c.esi + 0x71Cu;  // 00446E1D add esi, 0x71C
    Push(c, c.edx);  // 00446E23 push edx
    c.ecx = c.esi;  // 00446E24 mov ecx, esi
    W32(c.esp + 0x1Cu, c.edi);  // 00446E26 mov [esp+0x1C], edi
    CallAt(c, 0x0045E6D0, 0x00446E2F);  // 00446E2A call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00446E2F mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00446E32 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 00446E38 jnz 0x00446E5A
        c.eax = R32(0x922EC0u);  // 00446E3A mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x1Cu;  // 00446E3F lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00446E43 push ecx
        c.edx = c.esp + 0x18u;  // 00446E44 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00446E48 push edx
        c.ecx = c.esi;  // 00446E49 mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 00446E4B mov [esp+0x24], edi
        W32(c.esp + 0x28u, c.eax);  // 00446E4F mov [esp+0x28], eax
        CallAt(c, 0x004608A0, 0x00446E58);  // 00446E53 call 0x004608A0
        c.eax = R32(c.eax);  // 00446E58 mov eax, [eax]
    }
    c.ebx = 0u;  // 00446E5A xor ebx, ebx
    W32(c.eax + 0xCu, c.ebx);  // 00446E5C mov [eax+0x0C], ebx
    c.ecx = R32(0x921CBCu);  // 00446E5F mov ecx, [0x00921CBC]
    Push(c, 0x7F7D00u);  // 00446E65 push 0x7F7D00
    c.eax = c.esp + 0x18u;  // 00446E6A lea eax, [esp+0x18]
    Push(c, c.eax);  // 00446E6E push eax
    c.ecx = c.ecx + 0x488u;  // 00446E6F add ecx, 0x488
    W32(c.esp + 0x1Cu, c.edi);  // 00446E75 mov [esp+0x1C], edi
    CallAt(c, 0x00461120, 0x00446E7E);  // 00446E79 call 0x00461120
    c.ecx = c.eax;  // 00446E7E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00446E85);  // 00446E80 call 0x0011DD20
    W32(c.esp + 0x24u, c.ebx);  // 00446E85 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00446E89 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00446E8D mov [esp+0x2C], ebx
    Push(c, 0x7F7D84u);  // 00446E91 push 0x7F7D84
    c.ecx = c.esp + 0x14u;  // 00446E96 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.ebx);  // 00446E9A mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x00446EA3);  // 00446E9E call 0x0011EB50
    Push(c, c.ebx);  // 00446EA3 push ebx
    c.ecx = c.esp + 0x28u;  // 00446EA4 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00446EA8 push ecx
    c.eax = 0xD786B4Cu;  // 00446EA9 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00446EAE push eax
    c.edx = c.esp + 0x1Cu;  // 00446EAF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00446EB3 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00446EB4 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011F5D0, 0x00446EBE);  // 00446EB9 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00446EBE add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00446EC1 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00446EC5 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x00446ECE);  // 00446EC9 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00446ECE mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00446ED5 jz 0x00446EDC
        c.ecx = c.eax + 0x4u;  // 00446ED7 lea ecx, [eax+0x04]
        goto loc_00446EDE;  // 00446EDA jmp 0x00446EDE
    }
    c.ecx = 0u;  // 00446EDC xor ecx, ecx
loc_00446EDE:
    c.eax = c.esp + 0x14u;  // 00446EDE lea eax, [esp+0x14]
    Push(c, c.eax);  // 00446EE2 push eax
    c.edx = c.esp + 0x14u;  // 00446EE3 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00446EE7 push edx
    c.eax = c.esp + 0x2Cu;  // 00446EE8 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00446EEC push eax
    Push(c, c.ecx);  // 00446EED push ecx
    c.ecx = R32(c.ecx);  // 00446EEE mov ecx, [ecx]
    c.eax = c.esp;  // 00446EF0 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00446EF2 mov [esp+0x2C], esp
    Push(c, 0x170A90u);  // 00446EF6 push 0x170A90
    Push(c, c.ebx);  // 00446EFB push ebx
    Push(c, c.ebx);  // 00446EFC push ebx
    Push(c, c.ebx);  // 00446EFD push ebx
    Push(c, c.ebx);  // 00446EFE push ebx
    W32(c.esp + 0x38u, c.edi);  // 00446EFF mov [esp+0x38], edi
    W32(c.esp + 0x34u, 0x743BCA15u);  // 00446F03 mov dword ptr [esp+0x34], 0x743BCA15
    W32(c.eax, c.ecx);  // 00446F0B mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x00446F12);  // 00446F0D call 0x0045DEF0
    c.esi = R32(0x921CBCu);  // 00446F12 mov esi, [0x00921CBC]
    c.esp = c.esp + 0x24u;  // 00446F18 add esp, 0x24
    c.edx = c.esp + 0x14u;  // 00446F1B lea edx, [esp+0x14]
    Push(c, c.edx);  // 00446F1F push edx
    c.eax = c.esp + 0x14u;  // 00446F20 lea eax, [esp+0x14]
    c.esi = c.esi + 0x2E8u;  // 00446F24 add esi, 0x2E8
    c.edi = 0x8C7CA2FFu;  // 00446F2A mov edi, 0x8C7CA2FF
    Push(c, c.eax);  // 00446F2F push eax
    c.ecx = c.esi;  // 00446F30 mov ecx, esi
    W32(c.esp + 0x1Cu, c.edi);  // 00446F32 mov [esp+0x1C], edi
    CallAt(c, 0x0045E6D0, 0x00446F3B);  // 00446F36 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00446F3B mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00446F3E mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 00446F44 jnz 0x00446F67
        c.ecx = R32(0x922EC0u);  // 00446F46 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x1Cu;  // 00446F4C lea edx, [esp+0x1C]
        Push(c, c.edx);  // 00446F50 push edx
        c.eax = c.esp + 0x18u;  // 00446F51 lea eax, [esp+0x18]
        W32(c.esp + 0x24u, c.ecx);  // 00446F55 mov [esp+0x24], ecx
        Push(c, c.eax);  // 00446F59 push eax
        c.ecx = c.esi;  // 00446F5A mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 00446F5C mov [esp+0x24], edi
        CallAt(c, 0x004608A0, 0x00446F65);  // 00446F60 call 0x004608A0
        c.eax = R32(c.eax);  // 00446F65 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x5u);  // 00446F67 mov dword ptr [eax+0x0C], 0x05
    c.esi = R32(0x921CBCu);  // 00446F6E mov esi, [0x00921CBC]
    c.ecx = c.esp + 0x14u;  // 00446F74 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00446F78 push ecx
    c.edx = c.esp + 0x14u;  // 00446F79 lea edx, [esp+0x14]
    c.esi = c.esi + 0x208u;  // 00446F7D add esi, 0x208
    Push(c, c.edx);  // 00446F83 push edx
    c.ecx = c.esi;  // 00446F84 mov ecx, esi
    W32(c.esp + 0x1Cu, c.edi);  // 00446F86 mov [esp+0x1C], edi
    CallAt(c, 0x0045E6D0, 0x00446F8F);  // 00446F8A call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00446F8F mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00446F92 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 00446F98 jnz 0x00446FBA
        c.eax = R32(0x922EC0u);  // 00446F9A mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x1Cu;  // 00446F9F lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00446FA3 push ecx
        c.edx = c.esp + 0x18u;  // 00446FA4 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00446FA8 push edx
        c.ecx = c.esi;  // 00446FA9 mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 00446FAB mov [esp+0x24], edi
        W32(c.esp + 0x28u, c.eax);  // 00446FAF mov [esp+0x28], eax
        CallAt(c, 0x004608A0, 0x00446FB8);  // 00446FB3 call 0x004608A0
        c.eax = R32(c.eax);  // 00446FB8 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x9u);  // 00446FBA mov dword ptr [eax+0x0C], 0x09
    c.esi = R32(0x921CBCu);  // 00446FC1 mov esi, [0x00921CBC]
    c.eax = c.esp + 0x14u;  // 00446FC7 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00446FCB push eax
    c.ecx = c.esp + 0x14u;  // 00446FCC lea ecx, [esp+0x14]
    c.esi = c.esi + 0x71Cu;  // 00446FD0 add esi, 0x71C
    Push(c, c.ecx);  // 00446FD6 push ecx
    c.ecx = c.esi;  // 00446FD7 mov ecx, esi
    W32(c.esp + 0x1Cu, c.edi);  // 00446FD9 mov [esp+0x1C], edi
    CallAt(c, 0x0045E6D0, 0x00446FE2);  // 00446FDD call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00446FE2 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00446FE5 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 00446FEB jnz 0x0044700E
        c.edx = R32(0x922EC0u);  // 00446FED mov edx, [0x00922EC0]
        c.eax = c.esp + 0x1Cu;  // 00446FF3 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 00446FF7 push eax
        c.ecx = c.esp + 0x18u;  // 00446FF8 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00446FFC push ecx
        c.ecx = c.esi;  // 00446FFD mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 00446FFF mov [esp+0x24], edi
        W32(c.esp + 0x28u, c.edx);  // 00447003 mov [esp+0x28], edx
        CallAt(c, 0x004608A0, 0x0044700C);  // 00447007 call 0x004608A0
        c.eax = R32(c.eax);  // 0044700C mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 0044700E mov [eax+0x0C], ebx
    c.ecx = R32(0x921CBCu);  // 00447011 mov ecx, [0x00921CBC]
    Push(c, 0x7F7ABCu);  // 00447017 push 0x7F7ABC
    c.edx = c.esp + 0x18u;  // 0044701C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00447020 push edx
    c.ecx = c.ecx + 0x488u;  // 00447021 add ecx, 0x488
    W32(c.esp + 0x1Cu, c.edi);  // 00447027 mov [esp+0x1C], edi
    CallAt(c, 0x00461120, 0x00447030);  // 0044702B call 0x00461120
    c.ecx = c.eax;  // 00447030 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00447037);  // 00447032 call 0x0011DD20
    Push(c, 0x7F7D6Cu);  // 00447037 push 0x7F7D6C
    c.ecx = c.esp + 0x14u;  // 0044703C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00447045);  // 00447040 call 0x0011EB50
    Push(c, c.ebx);  // 00447045 push ebx
    c.ecx = c.esp + 0x28u;  // 00447046 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0044704A push ecx
    c.eax = 0xD786B4Cu;  // 0044704B mov eax, 0xD786B4C
    Push(c, c.eax);  // 00447050 push eax
    c.edx = c.esp + 0x1Cu;  // 00447051 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00447055 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 00447056 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011F5D0, 0x00447060);  // 0044705B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00447060 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00447063 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00447067 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x00447070);  // 0044706B call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00447070 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00447077 jz 0x0044707E
        c.ecx = c.eax + 0x4u;  // 00447079 lea ecx, [eax+0x04]
        goto loc_00447080;  // 0044707C jmp 0x00447080
    }
    c.ecx = 0u;  // 0044707E xor ecx, ecx
loc_00447080:
    c.eax = c.esp + 0x14u;  // 00447080 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00447084 push eax
    c.edx = c.esp + 0x14u;  // 00447085 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00447089 push edx
    c.eax = c.esp + 0x2Cu;  // 0044708A lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0044708E push eax
    Push(c, c.ecx);  // 0044708F push ecx
    c.ecx = R32(c.ecx);  // 00447090 mov ecx, [ecx]
    c.eax = c.esp;  // 00447092 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00447094 mov [esp+0x2C], esp
    Push(c, 0x170A90u);  // 00447098 push 0x170A90
    Push(c, c.ebx);  // 0044709D push ebx
    Push(c, c.ebx);  // 0044709E push ebx
    Push(c, c.ebx);  // 0044709F push ebx
    Push(c, c.ebx);  // 004470A0 push ebx
    W32(c.esp + 0x38u, c.edi);  // 004470A1 mov [esp+0x38], edi
    W32(c.esp + 0x34u, 0x3E5C07E8u);  // 004470A5 mov dword ptr [esp+0x34], 0x3E5C07E8
    W32(c.eax, c.ecx);  // 004470AD mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x004470B4);  // 004470AF call 0x0045DEF0
    c.esi = R32(0x921CBCu);  // 004470B4 mov esi, [0x00921CBC]
    c.esp = c.esp + 0x24u;  // 004470BA add esp, 0x24
    c.edx = c.esp + 0x14u;  // 004470BD lea edx, [esp+0x14]
    Push(c, c.edx);  // 004470C1 push edx
    c.eax = c.esp + 0x14u;  // 004470C2 lea eax, [esp+0x14]
    c.esi = c.esi + 0x2E8u;  // 004470C6 add esi, 0x2E8
    c.edi = 0xF387D1F4u;  // 004470CC mov edi, 0xF387D1F4
    Push(c, c.eax);  // 004470D1 push eax
    c.ecx = c.esi;  // 004470D2 mov ecx, esi
    W32(c.esp + 0x1Cu, c.edi);  // 004470D4 mov [esp+0x1C], edi
    CallAt(c, 0x0045E6D0, 0x004470DD);  // 004470D8 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 004470DD mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 004470E0 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 004470E6 jnz 0x00447109
        c.ecx = R32(0x922EC0u);  // 004470E8 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x1Cu;  // 004470EE lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004470F2 push edx
        c.eax = c.esp + 0x18u;  // 004470F3 lea eax, [esp+0x18]
        W32(c.esp + 0x24u, c.ecx);  // 004470F7 mov [esp+0x24], ecx
        Push(c, c.eax);  // 004470FB push eax
        c.ecx = c.esi;  // 004470FC mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 004470FE mov [esp+0x24], edi
        CallAt(c, 0x004608A0, 0x00447107);  // 00447102 call 0x004608A0
        c.eax = R32(c.eax);  // 00447107 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x3u);  // 00447109 mov dword ptr [eax+0x0C], 0x03
    c.esi = R32(0x921CBCu);  // 00447110 mov esi, [0x00921CBC]
    c.ecx = c.esp + 0x14u;  // 00447116 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0044711A push ecx
    c.edx = c.esp + 0x14u;  // 0044711B lea edx, [esp+0x14]
    c.esi = c.esi + 0x208u;  // 0044711F add esi, 0x208
    Push(c, c.edx);  // 00447125 push edx
    c.ecx = c.esi;  // 00447126 mov ecx, esi
    W32(c.esp + 0x1Cu, c.edi);  // 00447128 mov [esp+0x1C], edi
    CallAt(c, 0x0045E6D0, 0x00447131);  // 0044712C call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00447131 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00447134 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0044713A jnz 0x0044715C
        c.eax = R32(0x922EC0u);  // 0044713C mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x1Cu;  // 00447141 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00447145 push ecx
        c.edx = c.esp + 0x18u;  // 00447146 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0044714A push edx
        c.ecx = c.esi;  // 0044714B mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 0044714D mov [esp+0x24], edi
        W32(c.esp + 0x28u, c.eax);  // 00447151 mov [esp+0x28], eax
        CallAt(c, 0x004608A0, 0x0044715A);  // 00447155 call 0x004608A0
        c.eax = R32(c.eax);  // 0044715A mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x9u);  // 0044715C mov dword ptr [eax+0x0C], 0x09
    c.esi = R32(0x921CBCu);  // 00447163 mov esi, [0x00921CBC]
    c.eax = c.esp + 0x14u;  // 00447169 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0044716D push eax
    c.ecx = c.esp + 0x14u;  // 0044716E lea ecx, [esp+0x14]
    c.esi = c.esi + 0x71Cu;  // 00447172 add esi, 0x71C
    Push(c, c.ecx);  // 00447178 push ecx
    c.ecx = c.esi;  // 00447179 mov ecx, esi
    W32(c.esp + 0x1Cu, c.edi);  // 0044717B mov [esp+0x1C], edi
    CallAt(c, 0x0045E6D0, 0x00447184);  // 0044717F call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00447184 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00447187 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0044718D jnz 0x004471B0
        c.edx = R32(0x922EC0u);  // 0044718F mov edx, [0x00922EC0]
        c.eax = c.esp + 0x1Cu;  // 00447195 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 00447199 push eax
        c.ecx = c.esp + 0x18u;  // 0044719A lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0044719E push ecx
        c.ecx = c.esi;  // 0044719F mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 004471A1 mov [esp+0x24], edi
        W32(c.esp + 0x28u, c.edx);  // 004471A5 mov [esp+0x28], edx
        CallAt(c, 0x004608A0, 0x004471AE);  // 004471A9 call 0x004608A0
        c.eax = R32(c.eax);  // 004471AE mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 004471B0 mov [eax+0x0C], ebx
    c.ecx = R32(0x921CBCu);  // 004471B3 mov ecx, [0x00921CBC]
    Push(c, 0x7F7D50u);  // 004471B9 push 0x7F7D50
    c.edx = c.esp + 0x18u;  // 004471BE lea edx, [esp+0x18]
    Push(c, c.edx);  // 004471C2 push edx
    c.ecx = c.ecx + 0x488u;  // 004471C3 add ecx, 0x488
    W32(c.esp + 0x1Cu, c.edi);  // 004471C9 mov [esp+0x1C], edi
    CallAt(c, 0x00461120, 0x004471D2);  // 004471CD call 0x00461120
    c.ecx = c.eax;  // 004471D2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004471D9);  // 004471D4 call 0x0011DD20
    Push(c, 0x7F7D34u);  // 004471D9 push 0x7F7D34
    c.ecx = c.esp + 0x14u;  // 004471DE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004471E7);  // 004471E2 call 0x0011EB50
    Push(c, c.ebx);  // 004471E7 push ebx
    c.ecx = c.esp + 0x28u;  // 004471E8 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004471EC push ecx
    c.eax = 0xD786B4Cu;  // 004471ED mov eax, 0xD786B4C
    Push(c, c.eax);  // 004471F2 push eax
    c.edx = c.esp + 0x1Cu;  // 004471F3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004471F7 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 004471F8 mov byte ptr [esp+0x4C], 0x03
    CallAt(c, 0x0011F5D0, 0x00447202);  // 004471FD call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00447202 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00447205 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00447209 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x00447212);  // 0044720D call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00447212 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00447219 jz 0x00447220
        c.ecx = c.eax + 0x4u;  // 0044721B lea ecx, [eax+0x04]
        goto loc_00447222;  // 0044721E jmp 0x00447222
    }
    c.ecx = 0u;  // 00447220 xor ecx, ecx
loc_00447222:
    c.eax = c.esp + 0x14u;  // 00447222 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00447226 push eax
    c.edx = c.esp + 0x14u;  // 00447227 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0044722B push edx
    c.eax = c.esp + 0x2Cu;  // 0044722C lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00447230 push eax
    Push(c, c.ecx);  // 00447231 push ecx
    c.ecx = R32(c.ecx);  // 00447232 mov ecx, [ecx]
    c.eax = c.esp;  // 00447234 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00447236 mov [esp+0x2C], esp
    Push(c, 0x170A90u);  // 0044723A push 0x170A90
    Push(c, c.ebx);  // 0044723F push ebx
    Push(c, c.ebx);  // 00447240 push ebx
    Push(c, c.ebx);  // 00447241 push ebx
    Push(c, c.ebx);  // 00447242 push ebx
    W32(c.esp + 0x38u, c.edi);  // 00447243 mov [esp+0x38], edi
    W32(c.esp + 0x34u, 0x2429D209u);  // 00447247 mov dword ptr [esp+0x34], 0x2429D209
    W32(c.eax, c.ecx);  // 0044724F mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x00447256);  // 00447251 call 0x0045DEF0
    c.eax = R32(c.esp + 0x48u);  // 00447256 mov eax, [esp+0x48]
    c.esp = c.esp + 0x24u;  // 0044725A add esp, 0x24
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0044725F mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != ub) {  // 00447267 jz 0x00447272
        Push(c, c.eax);  // 00447269 push eax
        CallAt(c, 0x002F5E10, 0x0044726F);  // 0044726A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0044726F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 00447272 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 00447276 pop edi
    c.esi = Pop(c);  // 00447277 pop esi
    W32(c.fs_base, c.ecx);  // 00447278 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0044727F pop ebx
    c.esp = c.ebp;  // 00447280 mov esp, ebp
    c.ebp = Pop(c);  // 00447282 pop ebp
    return Ret(c);  // 00447283 ret
}

// LevelScript_prologue_CallFunctionByHash (004558F0): calls Scr_StartThreadFunctor1 (2 times), Scr_StartThread_ent_ent_i_PROLOGUE, Scr_StartThreadFunctor1 (4 times), Scr_StartThread_ent_i_ent_PROLOGUE, Scr_StartThreadFunctor1, Scr_StartThread_ent_ent_PROLOGUE, Scr_StartThreadFunctor1 (3 times); threads of BroScr_SetupStackers, Bro__treefall_callbacked__treefall, Bro__spawner_gmi__KillFriends_MissionFail_OnDamage, Bro__spawner_gmi__KillFriends_Damage_Think, Bro_prologue__Health_Reset, Bro_prologue__Vehicle_TankDeath, Bro__spawner_gmi__Allies_Death, BroScr_WindowBreakSetup, Bro__window_gmi__new_window_break, BroScr_AiSpawnInit, BroScr_SetupSpawnerTriggers, Bro__util__Switch_Music, BroScr_SetupExploders, BroScr_MgUserGoToNode, BroScr_PanzerfaustAmmoBox, Bro__spawner_gmi__KillFriends_MissionFail_OnDeath, Bro_prologue__Event4_Plane_Crash_Distance, Bro__spawner_gmi__tanksquish, BroScr_EmptyFunc, Bro__spawner_gmi__Axis_Death, Bro__spawner_gmi__friendly_wave_callback, BroScr_SetupStackers_2, BroScr_DeleteEnt, BroScr_GetGameSkill
void LevelScript_prologue_CallFunctionByHash(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004558F0 mov eax, [esp+0x04]
    if (c.eax <= 0x75B21E35u) {  // 004558F9 jnbe 0x00455ADD
        if (c.eax != 0x75B21E35u) {  // 004558FF jz 0x00455AD0
            if (c.eax <= 0x14A2A783u) {  // 0045590A jnbe 0x004559DD
                if (c.eax != 0x14A2A783u) {  // 00455910 jz 0x004559D0
                    if (c.eax <= 0xBC95135u) {  // 0045591B jnbe 0x00455990
                        if (c.eax != 0xBC95135u) {  // 0045591D jz 0x00455969
                            if (c.eax != 0x24380Au) {  // 00455924 jz 0x00455957
                                if (c.eax != 0x3305D88u) {  // 0045592B jz 0x00455945
                                    if (c.eax != 0x515C11Cu) goto loc_00455C72;  // 00455932 jnz 0x00455C72
                                    Push(c, c.ecx);  // 00455938 push ecx
                                    c.eax = c.esp;  // 00455939 mov eax, esp
                                    Push(c, 0x14F560u);  // 0045593B push 0x14F560
                                    goto loc_00455C9E;  // 00455940 jmp 0x00455C9E
                                }
                                c.edx = c.esp + 0xCu;  // 00455945 lea edx, [esp+0x0C]
                                Push(c, c.edx);  // 00455949 push edx
                                Push(c, c.ecx);  // 0045594A push ecx
                                c.eax = c.esp;  // 0045594B mov eax, esp
                                Push(c, 0x1288E0u);  // 0045594D push 0x1288E0
                                goto loc_00455C20;  // 00455952 jmp 0x00455C20
                            }
                            c.edx = c.esp + 0xCu;  // 00455957 lea edx, [esp+0x0C]
                            Push(c, c.edx);  // 0045595B push edx
                            Push(c, c.ecx);  // 0045595C push ecx
                            c.eax = c.esp;  // 0045595D mov eax, esp
                            Push(c, 0x19B6B0u);  // 0045595F push 0x19B6B0
                            goto loc_00455C20;  // 00455964 jmp 0x00455C20
                        }
                        c.edx = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 00455969 cvttss2si edx, [esp+0x14]
                        c.eax = c.esp + 0xCu;  // 0045596F lea eax, [esp+0x0C]
                        Push(c, c.eax);  // 00455973 push eax
                        c.ecx = c.esp + 0x8u;  // 00455974 lea ecx, [esp+0x08]
                        Push(c, c.ecx);  // 00455978 push ecx
                        Push(c, c.ecx);  // 00455979 push ecx
                        W32(c.esp + 0x10u, c.edx);  // 0045597A mov [esp+0x10], edx
                        c.edx = R32(c.esp + 0x14u);  // 0045597E mov edx, [esp+0x14]
                        c.eax = c.esp;  // 00455982 mov eax, esp
                        W32(c.eax, c.edx);  // 00455984 mov [eax], edx
                        Push(c, 0x19B540u);  // 00455986 push 0x19B540
                        goto loc_00455BA5;  // 0045598B jmp 0x00455BA5
                    }
                    if (c.eax != 0x10D66604u) {  // 00455995 jz 0x004559AF
                        if (c.eax != 0x110F594Fu) goto loc_00455C72;  // 0045599C jnz 0x00455C72
                        Push(c, c.ecx);  // 004559A2 push ecx
                        c.eax = c.esp;  // 004559A3 mov eax, esp
                        Push(c, 0x4264B0u);  // 004559A5 push 0x4264B0
                        goto loc_00455C9E;  // 004559AA jmp 0x00455C9E
                    }
                    c.edx = R32(c.esp + 0x8u);  // 004559AF mov edx, [esp+0x08]
                    Push(c, c.ecx);  // 004559B3 push ecx
                    c.eax = c.esp;  // 004559B4 mov eax, esp
                    Push(c, 0x4254B0u);  // 004559B6 push 0x4254B0
                    Push(c, 0x0u);  // 004559BB push 0x00
                    Push(c, 0x0u);  // 004559BD push 0x00
                    Push(c, 0x0u);  // 004559BF push 0x00
                    Push(c, 0x0u);  // 004559C1 push 0x00
                    W32(c.eax, c.edx);  // 004559C3 mov [eax], edx
                    CallAt(c, 0x0011A910, 0x004559CA);  // 004559C5 call 0x0011A910
                    c.esp = c.esp + 0x18u;  // 004559CA add esp, 0x18
                    SetLow8(c.eax, 0x1u);  // 004559CD mov al, 0x01
                    return Ret(c);  // 004559CF ret
                }
                Push(c, c.ecx);  // 004559D0 push ecx
                c.eax = c.esp;  // 004559D1 mov eax, esp
                Push(c, 0x4268C0u);  // 004559D3 push 0x4268C0
                goto loc_00455C9E;  // 004559D8 jmp 0x00455C9E
            }
            if (c.eax <= 0x4D100B0Fu) {  // 004559E2 jnbe 0x00455A90
                if (c.eax != 0x4D100B0Fu) {  // 004559E8 jz 0x00455A6F
                    if (c.eax != 0x3628E4EBu) {  // 004559F3 jz 0x00455A3A
                        if (c.eax != 0x37332270u) {  // 004559FA jz 0x00455A19
                            if (c.eax != 0x3A523A33u) goto loc_00455C72;  // 00455A01 jnz 0x00455C72
                            c.edx = c.esp + 0xCu;  // 00455A07 lea edx, [esp+0x0C]
                            Push(c, c.edx);  // 00455A0B push edx
                            Push(c, c.ecx);  // 00455A0C push ecx
                            c.eax = c.esp;  // 00455A0D mov eax, esp
                            Push(c, 0x19B440u);  // 00455A0F push 0x19B440
                            goto loc_00455C20;  // 00455A14 jmp 0x00455C20
                        }
                        c.edx = R32(c.esp + 0x8u);  // 00455A19 mov edx, [esp+0x08]
                        Push(c, c.ecx);  // 00455A1D push ecx
                        c.eax = c.esp;  // 00455A1E mov eax, esp
                        Push(c, 0x128FF0u);  // 00455A20 push 0x128FF0
                        Push(c, 0x0u);  // 00455A25 push 0x00
                        Push(c, 0x0u);  // 00455A27 push 0x00
                        Push(c, 0x0u);  // 00455A29 push 0x00
                        Push(c, 0x0u);  // 00455A2B push 0x00
                        W32(c.eax, c.edx);  // 00455A2D mov [eax], edx
                        CallAt(c, 0x0011A910, 0x00455A34);  // 00455A2F call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 00455A34 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 00455A37 mov al, 0x01
                        return Ret(c);  // 00455A39 ret
                    }
                    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 00455A3A cvttss2si eax, [esp+0x14]
                    c.ecx = c.esp + 0x4u;  // 00455A40 lea ecx, [esp+0x04]
                    Push(c, c.ecx);  // 00455A44 push ecx
                    c.edx = c.esp + 0x10u;  // 00455A45 lea edx, [esp+0x10]
                    Push(c, c.edx);  // 00455A49 push edx
                    Push(c, c.ecx);  // 00455A4A push ecx
                    c.ecx = R32(c.esp + 0x14u);  // 00455A4B mov ecx, [esp+0x14]
                    W32(c.esp + 0x10u, c.eax);  // 00455A4F mov [esp+0x10], eax
                    c.eax = c.esp;  // 00455A53 mov eax, esp
                    Push(c, 0x123C00u);  // 00455A55 push 0x123C00
                    Push(c, 0x0u);  // 00455A5A push 0x00
                    Push(c, 0x0u);  // 00455A5C push 0x00
                    Push(c, 0x0u);  // 00455A5E push 0x00
                    Push(c, 0x0u);  // 00455A60 push 0x00
                    W32(c.eax, c.ecx);  // 00455A62 mov [eax], ecx
                    CallAt(c, 0x0045AD90, 0x00455A69);  // 00455A64 call 0x0045AD90
                    c.esp = c.esp + 0x20u;  // 00455A69 add esp, 0x20
                    SetLow8(c.eax, 0x1u);  // 00455A6C mov al, 0x01
                    return Ret(c);  // 00455A6E ret
                }
                c.edx = R32(c.esp + 0x8u);  // 00455A6F mov edx, [esp+0x08]
                Push(c, c.ecx);  // 00455A73 push ecx
                c.eax = c.esp;  // 00455A74 mov eax, esp
                Push(c, 0x130B50u);  // 00455A76 push 0x130B50
                Push(c, 0x0u);  // 00455A7B push 0x00
                Push(c, 0x0u);  // 00455A7D push 0x00
                Push(c, 0x0u);  // 00455A7F push 0x00
                Push(c, 0x0u);  // 00455A81 push 0x00
                W32(c.eax, c.edx);  // 00455A83 mov [eax], edx
                CallAt(c, 0x0011A910, 0x00455A8A);  // 00455A85 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 00455A8A add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 00455A8D mov al, 0x01
                return Ret(c);  // 00455A8F ret
            }
            if (c.eax != 0x526D4537u) {  // 00455A95 jz 0x00455AAF
                if (c.eax != 0x6E3830C1u) goto loc_00455C72;  // 00455A9C jnz 0x00455C72
                Push(c, c.ecx);  // 00455AA2 push ecx
                c.eax = c.esp;  // 00455AA3 mov eax, esp
                Push(c, 0x154990u);  // 00455AA5 push 0x154990
                goto loc_00455C9E;  // 00455AAA jmp 0x00455C9E
            }
            c.edx = R32(c.esp + 0x8u);  // 00455AAF mov edx, [esp+0x08]
            Push(c, c.ecx);  // 00455AB3 push ecx
            c.eax = c.esp;  // 00455AB4 mov eax, esp
            Push(c, 0x18C190u);  // 00455AB6 push 0x18C190
            Push(c, 0x0u);  // 00455ABB push 0x00
            Push(c, 0x0u);  // 00455ABD push 0x00
            Push(c, 0x0u);  // 00455ABF push 0x00
            Push(c, 0x0u);  // 00455AC1 push 0x00
            W32(c.eax, c.edx);  // 00455AC3 mov [eax], edx
            CallAt(c, 0x0011A910, 0x00455ACA);  // 00455AC5 call 0x0011A910
            c.esp = c.esp + 0x18u;  // 00455ACA add esp, 0x18
            SetLow8(c.eax, 0x1u);  // 00455ACD mov al, 0x01
            return Ret(c);  // 00455ACF ret
        }
        Push(c, c.ecx);  // 00455AD0 push ecx
        c.eax = c.esp;  // 00455AD1 mov eax, esp
        Push(c, 0x137D60u);  // 00455AD3 push 0x137D60
        goto loc_00455C9E;  // 00455AD8 jmp 0x00455C9E
    }
    if (c.eax > 0x9C831D79u) goto loc_00455BE6;  // 00455AE2 jnbe 0x00455BE6
    if (c.eax == 0x9C831D79u) goto loc_00455BD9;  // 00455AE8 jz 0x00455BD9
    if (c.eax <= 0x88A13781u) {  // 00455AF3 jnbe 0x00455B71
        if (c.eax != 0x88A13781u) {  // 00455AF5 jz 0x00455B50
            if (c.eax != 0x7803136Cu) {  // 00455AFC jz 0x00455B3E
                if (c.eax != 0x7BDB8BFDu) {  // 00455B03 jz 0x00455B31
                    if (c.eax != 0x82A4A831u) goto loc_00455C72;  // 00455B0A jnz 0x00455C72
                    c.edx = R32(c.esp + 0x8u);  // 00455B10 mov edx, [esp+0x08]
                    Push(c, c.ecx);  // 00455B14 push ecx
                    c.eax = c.esp;  // 00455B15 mov eax, esp
                    Push(c, 0x1BE170u);  // 00455B17 push 0x1BE170
                    Push(c, 0x0u);  // 00455B1C push 0x00
                    Push(c, 0x0u);  // 00455B1E push 0x00
                    Push(c, 0x0u);  // 00455B20 push 0x00
                    Push(c, 0x0u);  // 00455B22 push 0x00
                    W32(c.eax, c.edx);  // 00455B24 mov [eax], edx
                    CallAt(c, 0x0011A910, 0x00455B2B);  // 00455B26 call 0x0011A910
                    c.esp = c.esp + 0x18u;  // 00455B2B add esp, 0x18
                    SetLow8(c.eax, 0x1u);  // 00455B2E mov al, 0x01
                    return Ret(c);  // 00455B30 ret
                }
                Push(c, c.ecx);  // 00455B31 push ecx
                c.eax = c.esp;  // 00455B32 mov eax, esp
                Push(c, 0x138BA0u);  // 00455B34 push 0x138BA0
                goto loc_00455C9E;  // 00455B39 jmp 0x00455C9E
            }
            c.edx = c.esp + 0xCu;  // 00455B3E lea edx, [esp+0x0C]
            Push(c, c.edx);  // 00455B42 push edx
            Push(c, c.ecx);  // 00455B43 push ecx
            c.eax = c.esp;  // 00455B44 mov eax, esp
            Push(c, 0x19B760u);  // 00455B46 push 0x19B760
            goto loc_00455C20;  // 00455B4B jmp 0x00455C20
        }
        c.edx = R32(c.esp + 0x8u);  // 00455B50 mov edx, [esp+0x08]
        Push(c, c.ecx);  // 00455B54 push ecx
        c.eax = c.esp;  // 00455B55 mov eax, esp
        Push(c, 0x4557E0u);  // 00455B57 push 0x4557E0
        Push(c, 0x0u);  // 00455B5C push 0x00
        Push(c, 0x0u);  // 00455B5E push 0x00
        Push(c, 0x0u);  // 00455B60 push 0x00
        Push(c, 0x0u);  // 00455B62 push 0x00
        W32(c.eax, c.edx);  // 00455B64 mov [eax], edx
        CallAt(c, 0x0011A910, 0x00455B6B);  // 00455B66 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 00455B6B add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 00455B6E mov al, 0x01
        return Ret(c);  // 00455B70 ret
    }
    if (c.eax == 0x9537FF97u) goto loc_00455BB8;  // 00455B76 jz 0x00455BB8
    if (c.eax != 0x9AF90F54u) goto loc_00455C72;  // 00455B7D jnz 0x00455C72
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 00455B83 cvttss2si eax, [esp+0x14]
    c.ecx = c.esp + 0xCu;  // 00455B89 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00455B8D push ecx
    c.edx = c.esp + 0x8u;  // 00455B8E lea edx, [esp+0x08]
    Push(c, c.edx);  // 00455B92 push edx
    Push(c, c.ecx);  // 00455B93 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 00455B94 mov ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 00455B98 mov [esp+0x10], eax
    c.eax = c.esp;  // 00455B9C mov eax, esp
    W32(c.eax, c.ecx);  // 00455B9E mov [eax], ecx
    Push(c, 0x19B390u);  // 00455BA0 push 0x19B390
loc_00455BA5:
    Push(c, 0x0u);  // 00455BA5 push 0x00
    Push(c, 0x0u);  // 00455BA7 push 0x00
    Push(c, 0x0u);  // 00455BA9 push 0x00
    Push(c, 0x0u);  // 00455BAB push 0x00
    CallAt(c, 0x0045BBB0, 0x00455BB2);  // 00455BAD call 0x0045BBB0
    c.esp = c.esp + 0x20u;  // 00455BB2 add esp, 0x20
    SetLow8(c.eax, 0x1u);  // 00455BB5 mov al, 0x01
    return Ret(c);  // 00455BB7 ret
loc_00455BB8:
    c.edx = R32(c.esp + 0x8u);  // 00455BB8 mov edx, [esp+0x08]
    Push(c, c.ecx);  // 00455BBC push ecx
    c.eax = c.esp;  // 00455BBD mov eax, esp
    Push(c, 0x120E40u);  // 00455BBF push 0x120E40
    Push(c, 0x0u);  // 00455BC4 push 0x00
    Push(c, 0x0u);  // 00455BC6 push 0x00
    Push(c, 0x0u);  // 00455BC8 push 0x00
    Push(c, 0x0u);  // 00455BCA push 0x00
    W32(c.eax, c.edx);  // 00455BCC mov [eax], edx
    CallAt(c, 0x0011A910, 0x00455BD3);  // 00455BCE call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00455BD3 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 00455BD6 mov al, 0x01
    return Ret(c);  // 00455BD8 ret
loc_00455BD9:
    Push(c, c.ecx);  // 00455BD9 push ecx
    c.eax = c.esp;  // 00455BDA mov eax, esp
    Push(c, 0x43D2C0u);  // 00455BDC push 0x43D2C0
    goto loc_00455C9E;  // 00455BE1 jmp 0x00455C9E
loc_00455BE6:
    if (c.eax > 0xDDA890C2u) goto loc_00455C64;  // 00455BEB jnbe 0x00455C64
    if (c.eax == 0xDDA890C2u) goto loc_00455C5A;  // 00455BED jz 0x00455C5A
    if (c.eax == 0x9EECE3FEu) goto loc_00455C39;  // 00455BF4 jz 0x00455C39
    if (c.eax != 0xADBE0D94u) {  // 00455BFB jz 0x00455C13
        if (c.eax != 0xC3A3968Au) goto loc_00455C72;  // 00455C02 jnz 0x00455C72
        c.edx = c.esp + 0xCu;  // 00455C04 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 00455C08 push edx
        Push(c, c.ecx);  // 00455C09 push ecx
        c.eax = c.esp;  // 00455C0A mov eax, esp
        Push(c, 0x18C0B0u);  // 00455C0C push 0x18C0B0
        goto loc_00455C20;  // 00455C11 jmp 0x00455C20
    }
    c.edx = c.esp + 0xCu;  // 00455C13 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00455C17 push edx
    Push(c, c.ecx);  // 00455C18 push ecx
    c.eax = c.esp;  // 00455C19 mov eax, esp
    Push(c, 0x181CF0u);  // 00455C1B push 0x181CF0
loc_00455C20:
    c.ecx = R32(c.esp + 0x14u);  // 00455C20 mov ecx, [esp+0x14]
    Push(c, 0x0u);  // 00455C24 push 0x00
    Push(c, 0x0u);  // 00455C26 push 0x00
    Push(c, 0x0u);  // 00455C28 push 0x00
    Push(c, 0x0u);  // 00455C2A push 0x00
    W32(c.eax, c.ecx);  // 00455C2C mov [eax], ecx
    CallAt(c, 0x0045A6D0, 0x00455C33);  // 00455C2E call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 00455C33 add esp, 0x1C
    SetLow8(c.eax, 0x1u);  // 00455C36 mov al, 0x01
    return Ret(c);  // 00455C38 ret
loc_00455C39:
    c.edx = R32(c.esp + 0x8u);  // 00455C39 mov edx, [esp+0x08]
    Push(c, c.ecx);  // 00455C3D push ecx
    c.eax = c.esp;  // 00455C3E mov eax, esp
    Push(c, 0x14F000u);  // 00455C40 push 0x14F000
    Push(c, 0x0u);  // 00455C45 push 0x00
    Push(c, 0x0u);  // 00455C47 push 0x00
    Push(c, 0x0u);  // 00455C49 push 0x00
    Push(c, 0x0u);  // 00455C4B push 0x00
    W32(c.eax, c.edx);  // 00455C4D mov [eax], edx
    CallAt(c, 0x0011A910, 0x00455C54);  // 00455C4F call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00455C54 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 00455C57 mov al, 0x01
    return Ret(c);  // 00455C59 ret
loc_00455C5A:
    Push(c, c.ecx);  // 00455C5A push ecx
    c.eax = c.esp;  // 00455C5B mov eax, esp
    Push(c, 0x42F8B0u);  // 00455C5D push 0x42F8B0
    goto loc_00455C9E;  // 00455C62 jmp 0x00455C9E
loc_00455C64:
    if (c.eax == 0xFEB3A855u) goto loc_00455C96;  // 00455C69 jz 0x00455C96
    if (c.eax == 0xFF04651Eu) goto loc_00455C75;  // 00455C70 jz 0x00455C75
loc_00455C72:
    SetLow8(c.eax, 0u);  // 00455C72 xor al, al
    return Ret(c);  // 00455C74 ret
loc_00455C75:
    c.edx = R32(c.esp + 0x8u);  // 00455C75 mov edx, [esp+0x08]
    Push(c, c.ecx);  // 00455C79 push ecx
    c.eax = c.esp;  // 00455C7A mov eax, esp
    Push(c, 0x122CF0u);  // 00455C7C push 0x122CF0
    Push(c, 0x0u);  // 00455C81 push 0x00
    Push(c, 0x0u);  // 00455C83 push 0x00
    Push(c, 0x0u);  // 00455C85 push 0x00
    Push(c, 0x0u);  // 00455C87 push 0x00
    W32(c.eax, c.edx);  // 00455C89 mov [eax], edx
    CallAt(c, 0x0011A910, 0x00455C90);  // 00455C8B call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00455C90 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 00455C93 mov al, 0x01
    return Ret(c);  // 00455C95 ret
loc_00455C96:
    Push(c, c.ecx);  // 00455C96 push ecx
    c.eax = c.esp;  // 00455C97 mov eax, esp
    Push(c, 0x120B00u);  // 00455C99 push 0x120B00
loc_00455C9E:
    c.ecx = R32(c.esp + 0x10u);  // 00455C9E mov ecx, [esp+0x10]
    Push(c, 0x0u);  // 00455CA2 push 0x00
    Push(c, 0x0u);  // 00455CA4 push 0x00
    Push(c, 0x0u);  // 00455CA6 push 0x00
    Push(c, 0x0u);  // 00455CA8 push 0x00
    W32(c.eax, c.ecx);  // 00455CAA mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00455CB1);  // 00455CAC call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00455CB1 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 00455CB4 mov al, 0x01
    return Ret(c);  // 00455CB6 ret
}

// util_wad_Level_Ctor_PROLOGUE (00465BD0): calls BroLvl_prologue_LevelMaps_Ctor, HashMap_Ctor_PROLOGUE_4, HashMap_Ctor_PROLOGUE, HashMap_Ctor_PROLOGUE_17, HashMap_Ctor_PROLOGUE_29, HashMap_Ctor_PROLOGUE_4, HashMap_Ctor_PROLOGUE_3, HashMap_Ctor_PROLOGUE_4, HashMap_Ctor_PROLOGUE, HashMap_Ctor_PROLOGUE_5, HashMap_Ctor_PROLOGUE_6, HashMap_Ctor_PROLOGUE_23, HashMap_Ctor_PROLOGUE_4, HashMap_Ctor_PROLOGUE (2 times), HashMap_Ctor_PROLOGUE_4, HashMap_Ctor_PROLOGUE_6 (2 times), HashMap_Ctor_PROLOGUE, HashMap_Ctor_PROLOGUE_26, HashMap_Ctor_PROLOGUE_27, HashMap_Ctor_PROLOGUE, HashMap_Ctor_PROLOGUE_28, HashMap_Ctor_PROLOGUE_6 (2 times), HashMap_Ctor_PROLOGUE, HashMap_Ctor_PROLOGUE_31, HashMap_Ctor_PROLOGUE_4, HashMap_Ctor_PROLOGUE_26, HashMap_Ctor_PROLOGUE_6, HashMap_Ctor_PROLOGUE_4, HashMap_Ctor_PROLOGUE_17; sets to 1 the byte +0x24 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void util_wad_Level_Ctor_PROLOGUE(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00465BD0 push 0xFFFFFFFF
    Push(c, 0x33F188u);  // 00465BD2 push 0x33F188
    c.eax = R32(c.fs_base);  // 00465BD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00465BDD push eax
    W32(c.fs_base, c.esp);  // 00465BDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00465BE5 sub esp, 0x08
    Push(c, c.ebx);  // 00465BE8 push ebx
    Push(c, c.esi);  // 00465BE9 push esi
    c.esi = c.ecx;  // 00465BEA mov esi, ecx
    Push(c, c.edi);  // 00465BEC push edi
    W32(c.esp + 0x10u, c.esi);  // 00465BED mov [esp+0x10], esi
    CallAt(c, 0x00465920, 0x00465BF6);  // 00465BF1 call 0x00465920
    c.eax = c.esp + 0xFu;  // 00465BF6 lea eax, [esp+0x0F]
    Push(c, c.eax);  // 00465BFA push eax
    c.edx = c.esp + 0x13u;  // 00465BFB lea edx, [esp+0x13]
    c.edi = 0u;  // 00465BFF xor edi, edi
    c.ecx = c.esi + 0x208u;  // 00465C01 lea ecx, [esi+0x208]
    Push(c, c.edx);  // 00465C07 push edx
    W32(c.esp + 0x24u, c.edi);  // 00465C08 mov [esp+0x24], edi
    W32(c.esi, 0x7F8B00u);  // 00465C0C mov dword ptr [esi], 0x7F8B00
    CallAt(c, 0x0045FA30, 0x00465C17);  // 00465C12 call 0x0045FA30
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00465C17 or ebx, 0xFFFFFFFF
    W32(c.esi + 0x230u, c.ebx);  // 00465C1A mov [esi+0x230], ebx
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00465C20 mov al, byte ptr [0x00922ED0]
    c.edx = c.esp + 0xFu;  // 00465C25 lea edx, [esp+0x0F]
    W8(c.esi + 0x234u, uint8_t((c.eax & 0xFF)));  // 00465C29 mov byte ptr [esi+0x234], al
    Push(c, c.edx);  // 00465C2F push edx
    c.eax = c.esp + 0x13u;  // 00465C30 lea eax, [esp+0x13]
    c.ecx = c.esi + 0x238u;  // 00465C34 lea ecx, [esi+0x238]
    Push(c, c.eax);  // 00465C3A push eax
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 00465C3B mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x0045F8B0, 0x00465C45);  // 00465C40 call 0x0045F8B0
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00465C45 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x260u, uint8_t((c.ecx & 0xFF)));  // 00465C4B mov byte ptr [esi+0x260], cl
    Push(c, c.edi);  // 00465C51 push edi
    c.ecx = c.esi + 0x264u;  // 00465C52 lea ecx, [esi+0x264]
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 00465C58 mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D5D0, 0x00465C62);  // 00465C5D call 0x0011D5D0
    LoadSS(c, 0, R32(0x922EACu));  // 00465C62 movss xmm0, dword ptr [0x00922EAC]
    c.edx = c.esp + 0xFu;  // 00465C6A lea edx, [esp+0x0F]
    W32(c.esi + 0x268u, c.xmm[0].u[0]);  // 00465C6E movss [esi+0x268], xmm0
    Push(c, c.edx);  // 00465C76 push edx
    c.eax = c.esp + 0x13u;  // 00465C77 lea eax, [esp+0x13]
    W32(c.esi + 0x26Cu, c.ebx);  // 00465C7B mov [esi+0x26C], ebx
    c.ecx = c.esi + 0x274u;  // 00465C81 lea ecx, [esi+0x274]
    Push(c, c.eax);  // 00465C87 push eax
    W8(c.esp + 0x24u, uint8_t(0x3u));  // 00465C88 mov byte ptr [esp+0x24], 0x03
    W32(c.esi + 0x270u, c.ebx);  // 00465C8D mov [esi+0x270], ebx
    CallAt(c, 0x00461D30, 0x00465C98);  // 00465C93 call 0x00461D30
    LoadSS(c, 0, R32(0x922EACu));  // 00465C98 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x29Cu, c.xmm[0].u[0]);  // 00465CA0 movss [esi+0x29C], xmm0
    LoadSS(c, 0, R32(0x922EACu));  // 00465CA8 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x2A0u, c.xmm[0].u[0]);  // 00465CB0 movss [esi+0x2A0], xmm0
    c.ecx = R32(0x922EC0u);  // 00465CB8 mov ecx, [0x00922EC0]
    c.edx = c.esp + 0xFu;  // 00465CBE lea edx, [esp+0x0F]
    Push(c, c.edx);  // 00465CC2 push edx
    c.eax = c.esp + 0x13u;  // 00465CC3 lea eax, [esp+0x13]
    W32(c.esi + 0x2A4u, c.ecx);  // 00465CC7 mov [esi+0x2A4], ecx
    c.ecx = c.esi + 0x2A8u;  // 00465CCD lea ecx, [esi+0x2A8]
    Push(c, c.eax);  // 00465CD3 push eax
    W8(c.esp + 0x24u, uint8_t(0x4u));  // 00465CD4 mov byte ptr [esp+0x24], 0x04
    CallAt(c, 0x00465310, 0x00465CDE);  // 00465CD9 call 0x00465310
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00465CDE mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x2D0u, uint8_t((c.ecx & 0xFF)));  // 00465CE4 mov byte ptr [esi+0x2D0], cl
    W32(c.esi + 0x2D4u, c.edi);  // 00465CEA mov [esi+0x2D4], edi
    W32(c.esi + 0x2D8u, c.edi);  // 00465CF0 mov [esi+0x2D8], edi
    W32(c.esi + 0x2DCu, c.edi);  // 00465CF6 mov [esi+0x2DC], edi
    W32(c.esi + 0x2E0u, c.ebx);  // 00465CFC mov [esi+0x2E0], ebx
    c.edx = R32(0x922EC0u);  // 00465D02 mov edx, [0x00922EC0]
    c.eax = c.esp + 0xFu;  // 00465D08 lea eax, [esp+0x0F]
    W32(c.esi + 0x2E4u, c.edx);  // 00465D0C mov [esi+0x2E4], edx
    Push(c, c.eax);  // 00465D12 push eax
    c.edx = c.esp + 0x13u;  // 00465D13 lea edx, [esp+0x13]
    c.ecx = c.esi + 0x2E8u;  // 00465D17 lea ecx, [esi+0x2E8]
    Push(c, c.edx);  // 00465D1D push edx
    W8(c.esp + 0x24u, uint8_t(0x6u));  // 00465D1E mov byte ptr [esp+0x24], 0x06
    CallAt(c, 0x0045FA30, 0x00465D28);  // 00465D23 call 0x0045FA30
    c.eax = R32(0x922EC0u);  // 00465D28 mov eax, [0x00922EC0]
    W8(c.esp + 0x1Cu, uint8_t(0x7u));  // 00465D2D mov byte ptr [esp+0x1C], 0x07
    W32(c.esi + 0x310u, c.eax);  // 00465D32 mov [esi+0x310], eax
    c.ecx = R32(0x922EC0u);  // 00465D38 mov ecx, [0x00922EC0]
    W32(c.esi + 0x314u, c.ecx);  // 00465D3E mov [esi+0x314], ecx
    W32(c.esi + 0x318u, c.edi);  // 00465D44 mov [esi+0x318], edi
    W32(c.esi + 0x31Cu, c.ebx);  // 00465D4A mov [esi+0x31C], ebx
    W32(c.esi + 0x320u, c.ebx);  // 00465D50 mov [esi+0x320], ebx
    c.edx = R32(0x922EC0u);  // 00465D56 mov edx, [0x00922EC0]
    W32(c.esi + 0x324u, c.edx);  // 00465D5C mov [esi+0x324], edx
    c.eax = c.esp + 0xFu;  // 00465D62 lea eax, [esp+0x0F]
    Push(c, c.eax);  // 00465D66 push eax
    c.edx = c.esp + 0x13u;  // 00465D67 lea edx, [esp+0x13]
    c.ecx = c.esi + 0x32Cu;  // 00465D6B lea ecx, [esi+0x32C]
    Push(c, c.edx);  // 00465D71 push edx
    W32(c.esi + 0x328u, c.ebx);  // 00465D72 mov [esi+0x328], ebx
    CallAt(c, 0x0045F9B0, 0x00465D7D);  // 00465D78 call 0x0045F9B0
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00465D7D mov al, byte ptr [0x00922ED0]
    Push(c, c.edi);  // 00465D82 push edi
    c.ecx = c.esi + 0x358u;  // 00465D83 lea ecx, [esi+0x358]
    W8(c.esp + 0x20u, uint8_t(0x8u));  // 00465D89 mov byte ptr [esp+0x20], 0x08
    W8(c.esi + 0x354u, uint8_t((c.eax & 0xFF)));  // 00465D8E mov byte ptr [esi+0x354], al
    CallAt(c, 0x0011D5D0, 0x00465D99);  // 00465D94 call 0x0011D5D0
    c.edx = c.esp + 0xFu;  // 00465D99 lea edx, [esp+0x0F]
    Push(c, c.edx);  // 00465D9D push edx
    c.eax = c.esp + 0x13u;  // 00465D9E lea eax, [esp+0x13]
    c.ecx = c.esi + 0x35Cu;  // 00465DA2 lea ecx, [esi+0x35C]
    Push(c, c.eax);  // 00465DA8 push eax
    W8(c.esp + 0x24u, uint8_t(0x9u));  // 00465DA9 mov byte ptr [esp+0x24], 0x09
    CallAt(c, 0x0045FA30, 0x00465DB3);  // 00465DAE call 0x0045FA30
    c.edx = c.esp + 0xFu;  // 00465DB3 lea edx, [esp+0x0F]
    Push(c, c.edx);  // 00465DB7 push edx
    c.eax = c.esp + 0x13u;  // 00465DB8 lea eax, [esp+0x13]
    c.ecx = c.esi + 0x388u;  // 00465DBC lea ecx, [esi+0x388]
    Push(c, c.eax);  // 00465DC2 push eax
    W8(c.esp + 0x24u, uint8_t(0xAu));  // 00465DC3 mov byte ptr [esp+0x24], 0x0A
    W32(c.esi + 0x384u, c.ebx);  // 00465DC8 mov [esi+0x384], ebx
    CallAt(c, 0x0045F8B0, 0x00465DD3);  // 00465DCE call 0x0045F8B0
    c.ecx = R32(0x922EC0u);  // 00465DD3 mov ecx, [0x00922EC0]
    c.edx = c.esp + 0xFu;  // 00465DD9 lea edx, [esp+0x0F]
    Push(c, c.edx);  // 00465DDD push edx
    c.eax = c.esp + 0x13u;  // 00465DDE lea eax, [esp+0x13]
    W32(c.esi + 0x3B0u, c.ecx);  // 00465DE2 mov [esi+0x3B0], ecx
    c.ecx = c.esi + 0x3B4u;  // 00465DE8 lea ecx, [esi+0x3B4]
    Push(c, c.eax);  // 00465DEE push eax
    W8(c.esp + 0x24u, uint8_t(0xBu));  // 00465DEF mov byte ptr [esp+0x24], 0x0B
    CallAt(c, 0x0045FAB0, 0x00465DF9);  // 00465DF4 call 0x0045FAB0
    c.edx = c.esp + 0xFu;  // 00465DF9 lea edx, [esp+0x0F]
    Push(c, c.edx);  // 00465DFD push edx
    c.eax = c.esp + 0x13u;  // 00465DFE lea eax, [esp+0x13]
    c.ecx = c.esi + 0x3E0u;  // 00465E02 lea ecx, [esi+0x3E0]
    Push(c, c.eax);  // 00465E08 push eax
    W8(c.esp + 0x24u, uint8_t(0xCu));  // 00465E09 mov byte ptr [esp+0x24], 0x0C
    W32(c.esi + 0x3DCu, c.ebx);  // 00465E0E mov [esi+0x3DC], ebx
    CallAt(c, 0x0045FB30, 0x00465E19);  // 00465E14 call 0x0045FB30
    c.edx = c.esp + 0xFu;  // 00465E19 lea edx, [esp+0x0F]
    Push(c, c.edx);  // 00465E1D push edx
    c.eax = c.esp + 0x13u;  // 00465E1E lea eax, [esp+0x13]
    c.ecx = c.esi + 0x408u;  // 00465E22 lea ecx, [esi+0x408]
    Push(c, c.eax);  // 00465E28 push eax
    W8(c.esp + 0x24u, uint8_t(0xDu));  // 00465E29 mov byte ptr [esp+0x24], 0x0D
    CallAt(c, 0x00462390, 0x00465E33);  // 00465E2E call 0x00462390
    c.edx = c.esp + 0xFu;  // 00465E33 lea edx, [esp+0x0F]
    Push(c, c.edx);  // 00465E37 push edx
    c.eax = c.esp + 0x13u;  // 00465E38 lea eax, [esp+0x13]
    c.ecx = c.esi + 0x430u;  // 00465E3C lea ecx, [esi+0x430]
    Push(c, c.eax);  // 00465E42 push eax
    W8(c.esp + 0x24u, uint8_t(0xEu));  // 00465E43 mov byte ptr [esp+0x24], 0x0E
    CallAt(c, 0x0045FA30, 0x00465E4D);  // 00465E48 call 0x0045FA30
    c.edx = c.esp + 0xFu;  // 00465E4D lea edx, [esp+0x0F]
    Push(c, c.edx);  // 00465E51 push edx
    c.eax = c.esp + 0x13u;  // 00465E52 lea eax, [esp+0x13]
    W8(c.esp + 0x20u, uint8_t(0xFu));  // 00465E56 mov byte ptr [esp+0x20], 0x0F
    c.ecx = c.esi + 0x458u;  // 00465E5B lea ecx, [esi+0x458]
    Push(c, c.eax);  // 00465E61 push eax
    CallAt(c, 0x0045F8B0, 0x00465E67);  // 00465E62 call 0x0045F8B0
    Push(c, c.edi);  // 00465E67 push edi
    c.ecx = c.esi + 0x480u;  // 00465E68 lea ecx, [esi+0x480]
    W8(c.esp + 0x20u, uint8_t(0x10u));  // 00465E6E mov byte ptr [esp+0x20], 0x10
    CallAt(c, 0x0011D5D0, 0x00465E78);  // 00465E73 call 0x0011D5D0
    c.edx = c.esp + 0xFu;  // 00465E78 lea edx, [esp+0x0F]
    Push(c, c.edx);  // 00465E7C push edx
    c.eax = c.esp + 0x13u;  // 00465E7D lea eax, [esp+0x13]
    c.ecx = c.esi + 0x488u;  // 00465E81 lea ecx, [esi+0x488]
    Push(c, c.eax);  // 00465E87 push eax
    W8(c.esp + 0x24u, uint8_t(0x11u));  // 00465E88 mov byte ptr [esp+0x24], 0x11
    W32(c.esi + 0x484u, c.ebx);  // 00465E8D mov [esi+0x484], ebx
    CallAt(c, 0x0045F8B0, 0x00465E98);  // 00465E93 call 0x0045F8B0
    Push(c, c.edi);  // 00465E98 push edi
    c.ecx = c.esi + 0x4B0u;  // 00465E99 lea ecx, [esi+0x4B0]
    W8(c.esp + 0x20u, uint8_t(0x12u));  // 00465E9F mov byte ptr [esp+0x20], 0x12
    CallAt(c, 0x0011D5D0, 0x00465EA9);  // 00465EA4 call 0x0011D5D0
    c.edx = c.esp + 0xFu;  // 00465EA9 lea edx, [esp+0x0F]
    Push(c, c.edx);  // 00465EAD push edx
    c.eax = c.esp + 0x13u;  // 00465EAE lea eax, [esp+0x13]
    c.ecx = c.esi + 0x4B4u;  // 00465EB2 lea ecx, [esi+0x4B4]
    Push(c, c.eax);  // 00465EB8 push eax
    W8(c.esp + 0x24u, uint8_t(0x13u));  // 00465EB9 mov byte ptr [esp+0x24], 0x13
    CallAt(c, 0x0045FA30, 0x00465EC3);  // 00465EBE call 0x0045FA30
    c.ecx = R32(0x922EC0u);  // 00465EC3 mov ecx, [0x00922EC0]
    W32(c.esi + 0x4DCu, c.ecx);  // 00465EC9 mov [esi+0x4DC], ecx
    W32(c.esi + 0x4E0u, c.edi);  // 00465ECF mov [esi+0x4E0], edi
    W32(c.esi + 0x4E4u, c.edi);  // 00465ED5 mov [esi+0x4E4], edi
    W32(c.esi + 0x4E8u, c.edi);  // 00465EDB mov [esi+0x4E8], edi
    W32(c.esi + 0x4ECu, c.edi);  // 00465EE1 mov [esi+0x4EC], edi
    W32(c.esi + 0x4F0u, c.edi);  // 00465EE7 mov [esi+0x4F0], edi
    W32(c.esi + 0x4F4u, c.edi);  // 00465EED mov [esi+0x4F4], edi
    W32(c.esi + 0x4F8u, c.edi);  // 00465EF3 mov [esi+0x4F8], edi
    W32(c.esi + 0x4FCu, c.edi);  // 00465EF9 mov [esi+0x4FC], edi
    W32(c.esi + 0x500u, c.edi);  // 00465EFF mov [esi+0x500], edi
    W32(c.esi + 0x504u, c.ebx);  // 00465F05 mov [esi+0x504], ebx
    c.edx = R32(0x922EC0u);  // 00465F0B mov edx, [0x00922EC0]
    W32(c.esi + 0x508u, c.edx);  // 00465F11 mov [esi+0x508], edx
    W32(c.esi + 0x50Cu, c.edi);  // 00465F17 mov [esi+0x50C], edi
    W32(c.esi + 0x510u, c.edi);  // 00465F1D mov [esi+0x510], edi
    W32(c.esi + 0x514u, c.edi);  // 00465F23 mov [esi+0x514], edi
    c.eax = c.esp + 0xFu;  // 00465F29 lea eax, [esp+0x0F]
    Push(c, c.eax);  // 00465F2D push eax
    c.edx = c.esp + 0x13u;  // 00465F2E lea edx, [esp+0x13]
    c.ecx = c.esi + 0x51Cu;  // 00465F32 lea ecx, [esi+0x51C]
    Push(c, c.edx);  // 00465F38 push edx
    W8(c.esp + 0x24u, uint8_t(0x18u));  // 00465F39 mov byte ptr [esp+0x24], 0x18
    W32(c.esi + 0x518u, c.ebx);  // 00465F3E mov [esi+0x518], ebx
    CallAt(c, 0x0045FB30, 0x00465F49);  // 00465F44 call 0x0045FB30
    LoadSS(c, 0, R32(0x922EACu));  // 00465F49 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x544u, c.xmm[0].u[0]);  // 00465F51 movss [esi+0x544], xmm0
    W32(c.esi + 0x548u, c.edi);  // 00465F59 mov [esi+0x548], edi
    W32(c.esi + 0x54Cu, c.edi);  // 00465F5F mov [esi+0x54C], edi
    W32(c.esi + 0x550u, c.edi);  // 00465F65 mov [esi+0x550], edi
    c.eax = c.esp + 0xFu;  // 00465F6B lea eax, [esp+0x0F]
    Push(c, c.eax);  // 00465F6F push eax
    c.edx = c.esp + 0x13u;  // 00465F70 lea edx, [esp+0x13]
    c.ecx = c.esi + 0x554u;  // 00465F74 lea ecx, [esi+0x554]
    Push(c, c.edx);  // 00465F7A push edx
    W8(c.esp + 0x24u, uint8_t(0x1Au));  // 00465F7B mov byte ptr [esp+0x24], 0x1A
    CallAt(c, 0x0045FB30, 0x00465F85);  // 00465F80 call 0x0045FB30
    c.eax = c.esp + 0xFu;  // 00465F85 lea eax, [esp+0x0F]
    Push(c, c.eax);  // 00465F89 push eax
    c.edx = c.esp + 0x13u;  // 00465F8A lea edx, [esp+0x13]
    c.ecx = c.esi + 0x57Cu;  // 00465F8E lea ecx, [esi+0x57C]
    Push(c, c.edx);  // 00465F94 push edx
    W8(c.esp + 0x24u, uint8_t(0x1Bu));  // 00465F95 mov byte ptr [esp+0x24], 0x1B
    CallAt(c, 0x0045F8B0, 0x00465F9F);  // 00465F9A call 0x0045F8B0
    W32(c.esi + 0x5A4u, c.ebx);  // 00465F9F mov [esi+0x5A4], ebx
    c.eax = R32(0x922EC0u);  // 00465FA5 mov eax, [0x00922EC0]
    W32(c.esi + 0x5A8u, c.eax);  // 00465FAA mov [esi+0x5A8], eax
    LoadSS(c, 0, R32(0x922EACu));  // 00465FB0 movss xmm0, dword ptr [0x00922EAC]
    c.edx = c.esp + 0xFu;  // 00465FB8 lea edx, [esp+0x0F]
    Push(c, c.edx);  // 00465FBC push edx
    c.eax = c.esp + 0x13u;  // 00465FBD lea eax, [esp+0x13]
    c.ecx = c.esi + 0x5B0u;  // 00465FC1 lea ecx, [esi+0x5B0]
    Push(c, c.eax);  // 00465FC7 push eax
    W8(c.esp + 0x24u, uint8_t(0x1Cu));  // 00465FC8 mov byte ptr [esp+0x24], 0x1C
    W32(c.esi + 0x5ACu, c.xmm[0].u[0]);  // 00465FCD movss [esi+0x5AC], xmm0
    CallAt(c, 0x00463960, 0x00465FDA);  // 00465FD5 call 0x00463960
    c.edx = c.esp + 0xFu;  // 00465FDA lea edx, [esp+0x0F]
    Push(c, c.edx);  // 00465FDE push edx
    c.eax = c.esp + 0x13u;  // 00465FDF lea eax, [esp+0x13]
    c.ecx = c.esi + 0x5DCu;  // 00465FE3 lea ecx, [esi+0x5DC]
    Push(c, c.eax);  // 00465FE9 push eax
    W8(c.esp + 0x24u, uint8_t(0x1Du));  // 00465FEA mov byte ptr [esp+0x24], 0x1D
    W32(c.esi + 0x5D8u, c.ebx);  // 00465FEF mov [esi+0x5D8], ebx
    CallAt(c, 0x00464C00, 0x00465FFA);  // 00465FF5 call 0x00464C00
    c.edx = c.esp + 0xFu;  // 00465FFA lea edx, [esp+0x0F]
    Push(c, c.edx);  // 00465FFE push edx
    c.eax = c.esp + 0x13u;  // 00465FFF lea eax, [esp+0x13]
    c.ecx = c.esi + 0x604u;  // 00466003 lea ecx, [esi+0x604]
    Push(c, c.eax);  // 00466009 push eax
    W8(c.esp + 0x24u, uint8_t(0x1Eu));  // 0046600A mov byte ptr [esp+0x24], 0x1E
    CallAt(c, 0x0045F8B0, 0x00466014);  // 0046600F call 0x0045F8B0
    c.edx = c.esp + 0xFu;  // 00466014 lea edx, [esp+0x0F]
    W32(c.esi + 0x62Cu, c.ebx);  // 00466018 mov [esi+0x62C], ebx
    LoadSS(c, 0, R32(0x922EACu));  // 0046601E movss xmm0, dword ptr [0x00922EAC]
    Push(c, c.edx);  // 00466026 push edx
    c.eax = c.esp + 0x13u;  // 00466027 lea eax, [esp+0x13]
    c.ecx = c.esi + 0x634u;  // 0046602B lea ecx, [esi+0x634]
    Push(c, c.eax);  // 00466031 push eax
    W8(c.esp + 0x24u, uint8_t(0x1Fu));  // 00466032 mov byte ptr [esp+0x24], 0x1F
    W32(c.esi + 0x630u, c.xmm[0].u[0]);  // 00466037 movss [esi+0x630], xmm0
    CallAt(c, 0x00464C80, 0x00466044);  // 0046603F call 0x00464C80
    c.edx = c.esp + 0xFu;  // 00466044 lea edx, [esp+0x0F]
    Push(c, c.edx);  // 00466048 push edx
    c.eax = c.esp + 0x13u;  // 00466049 lea eax, [esp+0x13]
    c.ecx = c.esi + 0x65Cu;  // 0046604D lea ecx, [esi+0x65C]
    Push(c, c.eax);  // 00466053 push eax
    W8(c.esp + 0x24u, uint8_t(0x20u));  // 00466054 mov byte ptr [esp+0x24], 0x20
    CallAt(c, 0x0045FB30, 0x0046605E);  // 00466059 call 0x0045FB30
    W32(c.esi + 0x684u, c.edi);  // 0046605E mov [esi+0x684], edi
    W32(c.esi + 0x688u, c.edi);  // 00466064 mov [esi+0x688], edi
    W32(c.esi + 0x68Cu, c.edi);  // 0046606A mov [esi+0x68C], edi
    c.edx = c.esp + 0xFu;  // 00466070 lea edx, [esp+0x0F]
    Push(c, c.edx);  // 00466074 push edx
    c.eax = c.esp + 0x13u;  // 00466075 lea eax, [esp+0x13]
    c.ecx = c.esi + 0x690u;  // 00466079 lea ecx, [esi+0x690]
    Push(c, c.eax);  // 0046607F push eax
    W8(c.esp + 0x24u, uint8_t(0x22u));  // 00466080 mov byte ptr [esp+0x24], 0x22
    CallAt(c, 0x0045FB30, 0x0046608A);  // 00466085 call 0x0045FB30
    Push(c, c.edi);  // 0046608A push edi
    c.ecx = c.esi + 0x6B8u;  // 0046608B lea ecx, [esi+0x6B8]
    W8(c.esp + 0x20u, uint8_t(0x23u));  // 00466091 mov byte ptr [esp+0x20], 0x23
    CallAt(c, 0x0011D5D0, 0x0046609B);  // 00466096 call 0x0011D5D0
    c.edx = c.esp + 0xFu;  // 0046609B lea edx, [esp+0x0F]
    Push(c, c.edx);  // 0046609F push edx
    c.eax = c.esp + 0x13u;  // 004660A0 lea eax, [esp+0x13]
    c.ecx = c.esi + 0x6BCu;  // 004660A4 lea ecx, [esi+0x6BC]
    Push(c, c.eax);  // 004660AA push eax
    W8(c.esp + 0x24u, uint8_t(0x24u));  // 004660AB mov byte ptr [esp+0x24], 0x24
    CallAt(c, 0x0045F8B0, 0x004660B5);  // 004660B0 call 0x0045F8B0
    Push(c, c.edi);  // 004660B5 push edi
    c.ecx = c.esi + 0x6E8u;  // 004660B6 lea ecx, [esi+0x6E8]
    W8(c.esp + 0x20u, uint8_t(0x25u));  // 004660BC mov byte ptr [esp+0x20], 0x25
    W32(c.esi + 0x6E4u, c.ebx);  // 004660C1 mov [esi+0x6E4], ebx
    CallAt(c, 0x0011D5D0, 0x004660CC);  // 004660C7 call 0x0011D5D0
    W8(c.esp + 0x1Cu, uint8_t(0x26u));  // 004660CC mov byte ptr [esp+0x1C], 0x26
    c.edx = c.esp + 0xFu;  // 004660D1 lea edx, [esp+0x0F]
    Push(c, c.edx);  // 004660D5 push edx
    c.eax = c.esp + 0x13u;  // 004660D6 lea eax, [esp+0x13]
    c.ecx = c.esi + 0x6F0u;  // 004660DA lea ecx, [esi+0x6F0]
    Push(c, c.eax);  // 004660E0 push eax
    W32(c.esi + 0x6ECu, c.edi);  // 004660E1 mov [esi+0x6EC], edi
    CallAt(c, 0x004658A0, 0x004660EC);  // 004660E7 call 0x004658A0
    c.edx = c.esp + 0xFu;  // 004660EC lea edx, [esp+0x0F]
    Push(c, c.edx);  // 004660F0 push edx
    c.eax = c.esp + 0x13u;  // 004660F1 lea eax, [esp+0x13]
    c.ecx = c.esi + 0x71Cu;  // 004660F5 lea ecx, [esi+0x71C]
    Push(c, c.eax);  // 004660FB push eax
    W8(c.esp + 0x24u, uint8_t(0x27u));  // 004660FC mov byte ptr [esp+0x24], 0x27
    W32(c.esi + 0x718u, c.ebx);  // 00466101 mov [esi+0x718], ebx
    CallAt(c, 0x0045FA30, 0x0046610C);  // 00466107 call 0x0045FA30
    c.edx = c.esp + 0xFu;  // 0046610C lea edx, [esp+0x0F]
    Push(c, c.edx);  // 00466110 push edx
    c.eax = c.esp + 0x13u;  // 00466111 lea eax, [esp+0x13]
    c.ecx = c.esi + 0x744u;  // 00466115 lea ecx, [esi+0x744]
    Push(c, c.eax);  // 0046611B push eax
    W8(c.esp + 0x24u, uint8_t(0x28u));  // 0046611C mov byte ptr [esp+0x24], 0x28
    CallAt(c, 0x00463960, 0x00466126);  // 00466121 call 0x00463960
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00466126 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x76Cu, uint8_t((c.ecx & 0xFF)));  // 0046612C mov byte ptr [esi+0x76C], cl
    W32(c.esi + 0x770u, c.edi);  // 00466132 mov [esi+0x770], edi
    W32(c.esi + 0x774u, c.edi);  // 00466138 mov [esi+0x774], edi
    W32(c.esi + 0x778u, c.edi);  // 0046613E mov [esi+0x778], edi
    c.edx = R32(0x922EC0u);  // 00466144 mov edx, [0x00922EC0]
    W32(c.esi + 0x77Cu, c.edx);  // 0046614A mov [esi+0x77C], edx
    LoadSS(c, 0, R32(0x922EACu));  // 00466150 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x780u, c.xmm[0].u[0]);  // 00466158 movss [esi+0x780], xmm0
    W32(c.esi + 0x784u, c.edi);  // 00466160 mov [esi+0x784], edi
    W32(c.esi + 0x788u, c.edi);  // 00466166 mov [esi+0x788], edi
    W32(c.esi + 0x78Cu, c.edi);  // 0046616C mov [esi+0x78C], edi
    W32(c.esi + 0x790u, c.edi);  // 00466172 mov [esi+0x790], edi
    W32(c.esi + 0x794u, c.edi);  // 00466178 mov [esi+0x794], edi
    W32(c.esi + 0x798u, c.edi);  // 0046617E mov [esi+0x798], edi
    c.eax = c.esp + 0xFu;  // 00466184 lea eax, [esp+0x0F]
    Push(c, c.eax);  // 00466188 push eax
    c.edx = c.esp + 0x13u;  // 00466189 lea edx, [esp+0x13]
    c.ecx = c.esi + 0x7A0u;  // 0046618D lea ecx, [esi+0x7A0]
    Push(c, c.edx);  // 00466193 push edx
    W8(c.esp + 0x24u, uint8_t(0x2Cu));  // 00466194 mov byte ptr [esp+0x24], 0x2C
    W32(c.esi + 0x79Cu, c.ebx);  // 00466199 mov [esi+0x79C], ebx
    CallAt(c, 0x0045FB30, 0x004661A4);  // 0046619F call 0x0045FB30
    c.eax = c.esp + 0xFu;  // 004661A4 lea eax, [esp+0x0F]
    Push(c, c.eax);  // 004661A8 push eax
    c.edx = c.esp + 0x13u;  // 004661A9 lea edx, [esp+0x13]
    c.ecx = c.esi + 0x7C8u;  // 004661AD lea ecx, [esi+0x7C8]
    Push(c, c.edx);  // 004661B3 push edx
    W8(c.esp + 0x24u, uint8_t(0x2Du));  // 004661B4 mov byte ptr [esp+0x24], 0x2D
    CallAt(c, 0x0045FA30, 0x004661BE);  // 004661B9 call 0x0045FA30
    W32(c.esi + 0x7F0u, c.edi);  // 004661BE mov [esi+0x7F0], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004661C4 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x7F4u, uint8_t((c.eax & 0xFF)));  // 004661C9 mov byte ptr [esi+0x7F4], al
    W32(c.esi + 0x7F8u, c.edi);  // 004661CF mov [esi+0x7F8], edi
    W32(c.esi + 0x7FCu, c.edi);  // 004661D5 mov [esi+0x7FC], edi
    W32(c.esi + 0x800u, c.edi);  // 004661DB mov [esi+0x800], edi
    W32(c.esi + 0x804u, c.edi);  // 004661E1 mov [esi+0x804], edi
    LoadSS(c, 0, R32(0x922EACu));  // 004661E7 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x808u, c.xmm[0].u[0]);  // 004661EF movss [esi+0x808], xmm0
    Push(c, c.edi);  // 004661F7 push edi
    c.ecx = c.esi + 0x810u;  // 004661F8 lea ecx, [esi+0x810]
    W8(c.esp + 0x20u, uint8_t(0x2Fu));  // 004661FE mov byte ptr [esp+0x20], 0x2F
    W32(c.esi + 0x80Cu, c.ebx);  // 00466203 mov [esi+0x80C], ebx
    CallAt(c, 0x0011D5D0, 0x0046620E);  // 00466209 call 0x0011D5D0
    c.ecx = c.esp + 0xFu;  // 0046620E lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 00466212 push ecx
    c.edx = c.esp + 0x13u;  // 00466213 lea edx, [esp+0x13]
    W8(c.esp + 0x20u, uint8_t(0x30u));  // 00466217 mov byte ptr [esp+0x20], 0x30
    Push(c, c.edx);  // 0046621C push edx
    c.ecx = c.esi + 0x814u;  // 0046621D lea ecx, [esi+0x814]
    CallAt(c, 0x00461D30, 0x00466228);  // 00466223 call 0x00461D30
    c.ecx = R32(c.esp + 0x14u);  // 00466228 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 0046622C pop edi
    c.eax = c.esi;  // 0046622D mov eax, esi
    c.esi = Pop(c);  // 0046622F pop esi
    c.ebx = Pop(c);  // 00466230 pop ebx
    W32(c.fs_base, c.ecx);  // 00466231 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00466238 add esp, 0x14
    return Ret(c);  // 0046623B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00422580) { decomp::BroLvl_prologue_BloomfieldGrenadeLines(ctx); }
DECOMP_FUNC(0042B910) { decomp::BroLvl_prologue_NearestAxisBySpine(ctx); }
DECOMP_FUNC(00446D40) { decomp::BroLvl_prologue_Event4Mortars(ctx); }
DECOMP_FUNC(004558F0) { decomp::LevelScript_prologue_CallFunctionByHash(ctx); }
DECOMP_FUNC(00465BD0) { decomp::util_wad_Level_Ctor_PROLOGUE(ctx); }
