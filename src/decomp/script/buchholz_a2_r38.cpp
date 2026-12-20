// script / BUCHHOLZ mission section, agent 2 round 38: buchholz level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_buchholz_1AA449DD_IsDefined_BUCHHOLZ_ScrIface_Jump9E8 (00764600): calls ScrField_1AA449DD_IsDefined_BUCHHOLZ, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_QueueNotify, Scr_WaitTill (notify hashes 0x1AA449DD, 0xF8063D02, 0x43C3C176)
void BroLvl_buchholz_1AA449DD_IsDefined_BUCHHOLZ_ScrIface_Jump9E8(X86Context& c) {
    Push(c, c.ebx);  // 00764600 push ebx
    Push(c, c.esi);  // 00764601 push esi
    Push(c, c.edi);  // 00764602 push edi
    c.edi = R32(c.esp + 0x18u);  // 00764603 mov edi, [esp+0x18]
    Push(c, c.ecx);  // 00764607 push ecx
    c.eax = c.esp;  // 00764608 mov eax, esp
    c.esi = c.esp + 0x1Cu;  // 0076460A lea esi, [esp+0x1C]
    W32(c.eax, c.edi);  // 0076460E mov [eax], edi
    CallAt(c, 0x00763DA0, 0x00764615);  // 00764610 call 0x00763DA0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00764615 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00764617 add esp, 0x04
    if ((c.eax & 0xFF) == 0) {  // 0076461C jnz 0x0076465A
        Push(c, c.edi);  // 0076461E push edi
        CallAt(c, 0x0011DB20, 0x00764624);  // 0076461F call 0x0011DB20
        c.esi = c.eax;  // 00764624 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00764626 add esp, 0x04
        if (c.esi == 0) {  // 0076462B jnz 0x00764632
            c.esi = 0x922E94u;  // 0076462D mov esi, 0x922E94
        }
        Push(c, 0x1AA449DDu);  // 00764632 push 0x1AA449DD
        c.ecx = c.esi;  // 00764637 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0076463E);  // 00764639 call 0x0011DB70
        if (c.eax == 0) {  // 00764640 jnz 0x00764654
            c.eax = R32(0x922EC0u);  // 00764642 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00764647 push eax
            Push(c, 0x1AA449DDu);  // 00764648 push 0x1AA449DD
            c.ecx = c.esi;  // 0076464D mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00764654);  // 0076464F call 0x0011EA10
        }
        W32(c.eax, 0x0u);  // 00764654 mov dword ptr [eax], 0x00
    }
    Push(c, c.edi);  // 0076465A push edi
    CallAt(c, 0x0011DB20, 0x00764660);  // 0076465B call 0x0011DB20
    c.esi = c.eax;  // 00764660 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00764662 add esp, 0x04
    if (c.esi == 0) {  // 00764667 jnz 0x0076466E
        c.esi = 0x922E94u;  // 00764669 mov esi, 0x922E94
    }
    Push(c, 0x1AA449DDu);  // 0076466E push 0x1AA449DD
    c.ecx = c.esi;  // 00764673 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0076467A);  // 00764675 call 0x0011DB70
    if (c.eax == 0) {  // 0076467C jnz 0x00764690
        c.eax = R32(0x922EC0u);  // 0076467E mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00764683 push eax
        Push(c, 0x1AA449DDu);  // 00764684 push 0x1AA449DD
        c.ecx = c.esi;  // 00764689 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00764690);  // 0076468B call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 00764690 mov esi, [eax]
    c.esi = c.esi + 1u;  // 00764692 inc esi
    Push(c, c.edi);  // 00764693 push edi
    W32(c.eax, c.esi);  // 00764694 mov [eax], esi
    CallAt(c, 0x0011DB20, 0x0076469B);  // 00764696 call 0x0011DB20
    c.esi = c.eax;  // 0076469B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0076469D add esp, 0x04
    if (c.esi == 0) {  // 007646A2 jnz 0x007646A9
        c.esi = 0x922E94u;  // 007646A4 mov esi, 0x922E94
    }
    Push(c, 0x1AA449DDu);  // 007646A9 push 0x1AA449DD
    c.ecx = c.esi;  // 007646AE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007646B5);  // 007646B0 call 0x0011DB70
    if (c.eax == 0) {  // 007646B7 jnz 0x007646CB
        c.eax = R32(0x922EC0u);  // 007646B9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 007646BE push eax
        Push(c, 0x1AA449DDu);  // 007646BF push 0x1AA449DD
        c.ecx = c.esi;  // 007646C4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x007646CB);  // 007646C6 call 0x0011EA10
    }
    c.ebx = R32(c.eax);  // 007646CB mov ebx, [eax]
    Push(c, c.edi);  // 007646CD push edi
    CallAt(c, 0x0011DB20, 0x007646D3);  // 007646CE call 0x0011DB20
    c.esi = c.eax;  // 007646D3 mov esi, eax
    c.esp = c.esp + 0x4u;  // 007646D5 add esp, 0x04
    if (c.esi == 0) {  // 007646DA jnz 0x007646E1
        c.esi = 0x922E94u;  // 007646DC mov esi, 0x922E94
    }
    Push(c, 0xF8063D02u);  // 007646E1 push 0xF8063D02
    c.ecx = c.esi;  // 007646E6 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007646ED);  // 007646E8 call 0x0011DB70
    if (c.eax == 0) {  // 007646EF jnz 0x00764703
        c.eax = R32(0x922EC0u);  // 007646F1 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 007646F6 push eax
        Push(c, 0xF8063D02u);  // 007646F7 push 0xF8063D02
        c.ecx = c.esi;  // 007646FC mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00764703);  // 007646FE call 0x0011EA10
    }
    if (int32_t(c.ebx) >= int32_t(R32(c.eax))) {  // 00764705 jl 0x00764758
        c.ebx = R32(0x922EC0u);  // 00764707 mov ebx, [0x00922EC0]
        Push(c, c.edi);  // 0076470D push edi
        CallAt(c, 0x0011DB20, 0x00764713);  // 0076470E call 0x0011DB20
        c.esi = c.eax;  // 00764713 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00764715 add esp, 0x04
        if (c.esi == 0) {  // 0076471A jnz 0x00764721
            c.esi = 0x922E94u;  // 0076471C mov esi, 0x922E94
        }
        Push(c, 0x1AA449DDu);  // 00764721 push 0x1AA449DD
        c.ecx = c.esi;  // 00764726 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0076472D);  // 00764728 call 0x0011DB70
        if (c.eax == 0) {  // 0076472F jnz 0x00764743
            c.eax = R32(0x922EC0u);  // 00764731 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00764736 push eax
            Push(c, 0x1AA449DDu);  // 00764737 push 0x1AA449DD
            c.ecx = c.esi;  // 0076473C mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00764743);  // 0076473E call 0x0011EA10
        }
        Push(c, 0x43C3C176u);  // 00764743 push 0x43C3C176
        Push(c, c.edi);  // 00764748 push edi
        W32(c.eax, c.ebx);  // 00764749 mov [eax], ebx
        CallAt(c, R32(0x9221A4u), 0x00764751);  // 0076474B call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 00764751 add esp, 0x08
        c.edi = Pop(c);  // 00764754 pop edi
        c.esi = Pop(c);  // 00764755 pop esi
        c.ebx = Pop(c);  // 00764756 pop ebx
        return Ret(c);  // 00764757 ret
    }
    c.eax = 0x43C3C176u;  // 00764758 mov eax, 0x43C3C176
    Push(c, c.eax);  // 0076475D push eax
    Push(c, c.ecx);  // 0076475E push ecx
    c.eax = c.esp;  // 0076475F mov eax, esp
    W32(c.eax, c.edi);  // 00764761 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00764768);  // 00764763 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00764768 add esp, 0x08
    c.edi = Pop(c);  // 0076476B pop edi
    c.esi = Pop(c);  // 0076476C pop esi
    c.ebx = Pop(c);  // 0076476D pop ebx
    return Ret(c);  // 0076476E ret
}

// BroLvl_buchholz_EndOn_BeginThread_ent_ent_BUCHHOLZ (007683E0): calls the script interface's Scr_EndOn (3 times), Scr_BeginThread_ent_ent_BUCHHOLZ, the script interface's Scr_EndOn, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, the script interface's GScr_Vehicle_SetSpeed, Scr_Wait, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Vehicle_SetSpeed, Scr_Wait
void BroLvl_buchholz_EndOn_BeginThread_ent_ent_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x30u;  // 007683E0 sub esp, 0x30
    Push(c, c.ebx);  // 007683E3 push ebx
    Push(c, c.ebp);  // 007683E4 push ebp
    Push(c, c.esi);  // 007683E5 push esi
    c.esi = R32(c.esp + 0x40u);  // 007683E6 mov esi, [esp+0x40]
    Push(c, c.edi);  // 007683EA push edi
    Push(c, 0x6730AE8u);  // 007683EB push 0x6730AE8
    Push(c, c.esi);  // 007683F0 push esi
    CallAt(c, R32(0x922188u), 0x007683F7);  // 007683F1 call [0x00922188]
    c.ebp = R32(c.esp + 0x50u);  // 007683F7 mov ebp, [esp+0x50]
    Push(c, 0x6730AE8u);  // 007683FB push 0x6730AE8
    Push(c, c.ebp);  // 00768400 push ebp
    CallAt(c, R32(0x922188u), 0x00768407);  // 00768401 call [0x00922188]
    Push(c, 0xB1280D1Fu);  // 00768407 push 0xB1280D1F
    Push(c, c.esi);  // 0076840C push esi
    CallAt(c, R32(0x922188u), 0x00768413);  // 0076840D call [0x00922188]
    c.esp = c.esp + 0x18u;  // 00768413 add esp, 0x18
    c.eax = c.esp + 0x48u;  // 00768416 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0076841A push eax
    Push(c, c.ecx);  // 0076841B push ecx
    c.eax = c.esp;  // 0076841C mov eax, esp
    W32(c.eax, c.esi);  // 0076841E mov [eax], esi
    Push(c, 0x764770u);  // 00768420 push 0x764770
    c.eax = 0x7315A05u;  // 00768425 mov eax, 0x7315A05
    Push(c, c.eax);  // 0076842A push eax
    Push(c, c.ecx);  // 0076842B push ecx
    c.eax = c.esp;  // 0076842C mov eax, esp
    Push(c, 0x0u);  // 0076842E push 0x00
    Push(c, 0x0u);  // 00768430 push 0x00
    Push(c, 0x0u);  // 00768432 push 0x00
    W32(c.eax, c.esi);  // 00768434 mov [eax], esi
    CallAt(c, 0x0078A980, 0x0076843B);  // 00768436 call 0x0078A980
    Push(c, 0x7315A05u);  // 0076843B push 0x7315A05
    Push(c, c.esi);  // 00768440 push esi
    CallAt(c, R32(0x922188u), 0x00768447);  // 00768441 call [0x00922188]
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x74u)));  // 00768447 mov bl, byte ptr [esp+0x74]
    c.esp = c.esp + 0x28u;  // 0076844B add esp, 0x28
    c.edi = c.edi;  // 0076844E mov edi, edi
loc_00768450:
    c.ecx = c.esp + 0x28u;  // 00768450 lea ecx, [esp+0x28]
    Push(c, c.ebp);  // 00768454 push ebp
    Push(c, c.ecx);  // 00768455 push ecx
    CallAt(c, R32(0x922B20u), 0x0076845C);  // 00768456 call [0x00922B20]
    c.edx = R32(c.eax);  // 0076845C mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 0076845E mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 00768462 mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 00768465 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00768469 mov edx, [eax+0x08]
    c.eax = c.esp + 0x3Cu;  // 0076846C lea eax, [esp+0x3C]
    Push(c, c.esi);  // 00768470 push esi
    Push(c, c.eax);  // 00768471 push eax
    W32(c.esp + 0x28u, c.edx);  // 00768472 mov [esp+0x28], edx
    CallAt(c, R32(0x922B20u), 0x0076847C);  // 00768476 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0076847C mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0076847E mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00768482 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 00768485 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 00768489 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x20u;  // 0076848C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00768490 push ecx
    c.edx = c.esp + 0x30u;  // 00768491 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00768495 push edx
    W32(c.esp + 0x3Cu, c.eax);  // 00768496 mov [esp+0x3C], eax
    CallAt(c, R32(0x922268u), 0x007684A0);  // 0076849A call [0x00922268]
    c.esp = c.esp + 0x18u;  // 007684A0 add esp, 0x18
    ua = (c.ebx & 0xFF);
    FstpF(c, c.esp + 0x48u);  // 007684A5 fstp [esp+0x48]
    if (ua != 0) goto loc_0076850E;  // 007684A9 jnz 0x0076850E
    c.eax = R32(c.esp + 0x48u);  // 007684AB mov eax, [esp+0x48]
    c.xmm[0].f[0] = float(int32_t(R32(0x8CC818u)));  // 007684AF cvtsi2ss xmm0, [0x008CC818]
    W32(c.esp + 0x44u, c.eax);  // 007684B7 mov [esp+0x44], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x44u)) {  // 007684C0 jbe 0x007684C9
        c.eax = 0x1u;  // 007684C2 mov eax, 0x01
        goto loc_007684CB;  // 007684C7 jmp 0x007684CB
    }
    c.eax = 0u;  // 007684C9 xor eax, eax
loc_007684CB:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007684CB cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 007684D6 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0076859F;  // 007684DA jnp 0x0076859F
    c.xmm[0].f[0] = float(int32_t(R32(0x8CC80Cu)));  // 007684E0 cvtsi2ss xmm0, [0x008CC80C]
    Push(c, c.ecx);  // 007684E8 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 007684E9 movss [esp], xmm0
    Push(c, 0x0u);  // 007684EE push 0x00
    Push(c, c.esi);  // 007684F0 push esi
    CallAt(c, R32(0x922890u), 0x007684F7);  // 007684F1 call [0x00922890]
    c.esp = c.esp + 0xCu;  // 007684F7 add esp, 0x0C
    Push(c, 0x3F000000u);  // 007684FA push 0x3F000000
    SetLow8(c.ebx, 0x1u);  // 007684FF mov bl, 0x01
    CallAt(c, 0x0011E4F0, 0x00768506);  // 00768501 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00768506 add esp, 0x04
    goto loc_00768450;  // 00768509 jmp 0x00768450
loc_0076850E:
    c.ecx = R32(c.esp + 0x48u);  // 0076850E mov ecx, [esp+0x48]
    c.xmm[0].f[0] = float(int32_t(R32(0x8CC81Cu)));  // 00768512 cvtsi2ss xmm0, [0x008CC81C]
    W32(c.esp + 0x44u, c.ecx);  // 0076851A mov [esp+0x44], ecx
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 0076851E movss xmm1, dword ptr [esp+0x44]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00768527 jbe 0x00768530
        c.eax = 0x1u;  // 00768529 mov eax, 0x01
        goto loc_00768532;  // 0076852E jmp 0x00768532
    }
    c.eax = 0u;  // 00768530 xor eax, eax
loc_00768532:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00768532 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0076853D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0076859F;  // 00768541 jnp 0x0076859F
    Push(c, c.esi);  // 00768543 push esi
    CallAt(c, 0x0011DB20, 0x00768549);  // 00768544 call 0x0011DB20
    c.edi = c.eax;  // 00768549 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0076854B add esp, 0x04
    if (c.edi == 0) {  // 00768550 jnz 0x00768557
        c.edi = 0x922E94u;  // 00768552 mov edi, 0x922E94
    }
    Push(c, 0xAA24D8BAu);  // 00768557 push 0xAA24D8BA
    c.ecx = c.edi;  // 0076855C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00768563);  // 0076855E call 0x0011DB70
    if (c.eax == 0) {  // 00768565 jnz 0x00768579
        c.eax = R32(0x922EC0u);  // 00768567 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0076856C push eax
        Push(c, 0xAA24D8BAu);  // 0076856D push 0xAA24D8BA
        c.ecx = c.edi;  // 00768572 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00768579);  // 00768574 call 0x0011EA10
    }
    c.xmm[0].f[0] = float(int32_t(R32(0x8CC808u)));  // 00768579 cvtsi2ss xmm0, [0x008CC808]
    c.esp = c.esp - 0x8u;  // 00768581 sub esp, 0x08
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00768584 movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 0076858A cvtsi2ss xmm0, [eax]
    W32(c.esp, c.xmm[0].u[0]);  // 0076858E movss [esp], xmm0
    Push(c, c.esi);  // 00768593 push esi
    CallAt(c, R32(0x922890u), 0x0076859A);  // 00768594 call [0x00922890]
    c.esp = c.esp + 0xCu;  // 0076859A add esp, 0x0C
    SetLow8(c.ebx, 0u);  // 0076859D xor bl, bl
loc_0076859F:
    Push(c, 0x3F000000u);  // 0076859F push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x007685A9);  // 007685A4 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007685A9 add esp, 0x04
    goto loc_00768450;  // 007685AC jmp 0x00768450
}

// BroLvl_buchholz_Flak88Explode (007720F0): calls the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySound ("flak88_exp"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, Scr_Wait, the script interface's GScr_SetModel ("flak88_d1"), the script interface's GScr_PlaySound ("fire_nosmk_plume_sm_a") (notify hashes 0xFFFFFFFF, 0xA79D83C5, 0x44BB8000, 0x40400000, 0x3ECCCCCD, 0x3F800000, 0x43FA8000, 0x43FA0000, 0x3E800000); in an SEH frame, its script strings released
void BroLvl_buchholz_Flak88Explode(X86Context& c) {
    c.eax = R32(c.fs_base);  // 007720F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 007720F6 push 0xFFFFFFFF
    Push(c, 0x3688A3u);  // 007720F8 push 0x3688A3
    Push(c, c.eax);  // 007720FD push eax
    W32(c.fs_base, c.esp);  // 007720FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00772105 sub esp, 0x1C
    Push(c, c.esi);  // 00772108 push esi
    c.esi = R32(c.esp + 0x30u);  // 00772109 mov esi, [esp+0x30]
    Push(c, 0xA79D83C5u);  // 0077210D push 0xA79D83C5
    Push(c, c.esi);  // 00772112 push esi
    CallAt(c, R32(0x9221A4u), 0x00772119);  // 00772113 call [0x009221A4]
    Push(c, 0x0u);  // 00772119 push 0x00
    CallAt(c, 0x0011E540, 0x00772120);  // 0077211B call 0x0011E540
    Push(c, 0xCu);  // 00772120 push 0x0C
    CallAt(c, R32(0x922928u), 0x00772128);  // 00772122 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 00772128 add esp, 0x10
    if (c.eax != 0) {  // 0077212D jz 0x00772141
        W32(c.eax, 0x7F5BA0u);  // 0077212F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x76EA00u);  // 00772135 mov dword ptr [eax+0x04], 0x76EA00
        W32(c.eax + 0x8u, c.esi);  // 0077213C mov [eax+0x08], esi
        goto loc_00772143;  // 0077213F jmp 0x00772143
    }
    c.eax = 0u;  // 00772141 xor eax, eax
loc_00772143:
    Push(c, 0x0u);  // 00772143 push 0x00
    Push(c, c.eax);  // 00772145 push eax
    Push(c, c.esi);  // 00772146 push esi
    Push(c, 0x0u);  // 00772147 push 0x00
    Push(c, 0x0u);  // 00772149 push 0x00
    Push(c, 0x0u);  // 0077214B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00772153);  // 0077214D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00772153 add esp, 0x18
    Push(c, 0x814A80u);  // 00772156 push 0x814A80
    c.ecx = c.esp + 0x34u;  // 0077215B lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x00772164);  // 0077215F call 0x0011EB50
    Push(c, 0x0u);  // 00772164 push 0x00
    Push(c, 0x0u);  // 00772166 push 0x00
    Push(c, 0x0u);  // 00772168 push 0x00
    c.eax = c.esp + 0x3Cu;  // 0077216A lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0077216E push eax
    Push(c, c.esi);  // 0077216F push esi
    W32(c.esp + 0x3Cu, 0x0u);  // 00772170 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221DCu), 0x0077217E);  // 00772178 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0077217E add esp, 0x14
    c.ecx = c.esp + 0x30u;  // 00772181 lea ecx, [esp+0x30]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00772185 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00772192);  // 0077218D call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00772192 lea ecx, [esp+0x14]
    Push(c, c.esi);  // 00772196 push esi
    Push(c, c.ecx);  // 00772197 push ecx
    CallAt(c, R32(0x922B20u), 0x0077219E);  // 00772198 call [0x00922B20]
    c.edx = R32(c.eax);  // 0077219E mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 007721A0 mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 007721A4 mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 007721A7 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 007721AB mov edx, [eax+0x08]
    Push(c, 0x44BB8000u);  // 007721AE push 0x44BB8000
    c.eax = c.esp + 0x14u;  // 007721B3 lea eax, [esp+0x14]
    Push(c, c.eax);  // 007721B7 push eax
    Push(c, 0x40400000u);  // 007721B8 push 0x40400000
    Push(c, 0x3ECCCCCDu);  // 007721BD push 0x3ECCCCCD
    W32(c.esp + 0x28u, c.edx);  // 007721C2 mov [esp+0x28], edx
    CallAt(c, R32(0x922444u), 0x007721CC);  // 007721C6 call [0x00922444]
    c.ecx = c.esp + 0x2Cu;  // 007721CC lea ecx, [esp+0x2C]
    Push(c, c.esi);  // 007721D0 push esi
    Push(c, c.ecx);  // 007721D1 push ecx
    CallAt(c, R32(0x922B20u), 0x007721D8);  // 007721D2 call [0x00922B20]
    c.edx = R32(c.eax);  // 007721D8 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 007721DA mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 007721DE mov ecx, [eax+0x04]
    Push(c, 0x3F800000u);  // 007721E1 push 0x3F800000
    W32(c.esp + 0x30u, c.ecx);  // 007721E6 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 007721EA mov edx, [eax+0x08]
    Push(c, 0x43FA8000u);  // 007721ED push 0x43FA8000
    c.eax = c.esp + 0x30u;  // 007721F2 lea eax, [esp+0x30]
    Push(c, 0x43FA0000u);  // 007721F6 push 0x43FA0000
    Push(c, c.eax);  // 007721FB push eax
    W32(c.esp + 0x40u, c.edx);  // 007721FC mov [esp+0x40], edx
    CallAt(c, R32(0x922428u), 0x00772206);  // 00772200 call [0x00922428]
    LoadSS(c, 0, R32(0x922EB8u));  // 00772206 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 0077220E push esi
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0077220F movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00772215 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0077221B movss [esp+0x44], xmm0
    CallAt(c, R32(0x922B90u), 0x00772227);  // 00772221 call [0x00922B90]
    c.ecx = c.eax + c.eax * 1;  // 00772227 lea ecx, [eax+eax*1]
    W32(c.esp + 0x64u, c.ecx);  // 0077222A mov [esp+0x64], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x64u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0077222E fild [esp+0x64]
    c.edx = c.esp + 0x3Cu;  // 00772232 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00772236 push edx
    FstpF(c, c.esp + 0x68u);  // 00772237 fstp [esp+0x68]
    c.eax = R32(c.esp + 0x68u);  // 0077223B mov eax, [esp+0x68]
    Push(c, c.eax);  // 0077223F push eax
    Push(c, c.esi);  // 00772240 push esi
    CallAt(c, R32(0x922558u), 0x00772247);  // 00772241 call [0x00922558]
    c.esp = c.esp + 0x40u;  // 00772247 add esp, 0x40
    Push(c, 0x3E800000u);  // 0077224A push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00772254);  // 0077224F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00772254 add esp, 0x04
    Push(c, 0x7FDE28u);  // 00772257 push 0x7FDE28
    c.ecx = c.esp + 0x34u;  // 0077225C lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x00772265);  // 00772260 call 0x0011EB50
    W32(c.esp + 0x28u, 0x1u);  // 00772265 mov dword ptr [esp+0x28], 0x01
    Push(c, 0x0u);  // 0077226D push 0x00
    c.ecx = c.esp + 0x34u;  // 0077226F lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00772273 push ecx
    Push(c, c.esi);  // 00772274 push esi
    CallAt(c, R32(0x922548u), 0x0077227B);  // 00772275 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0077227B add esp, 0x0C
    c.ecx = c.esp + 0x30u;  // 0077227E lea ecx, [esp+0x30]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00772282 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077228F);  // 0077228A call 0x0011D640
    Push(c, 0x814A9Cu);  // 0077228F push 0x814A9C
    c.ecx = c.esp + 0x8u;  // 00772294 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0077229D);  // 00772298 call 0x0011EB50
    Push(c, 0x0u);  // 0077229D push 0x00
    Push(c, 0x0u);  // 0077229F push 0x00
    Push(c, 0x0u);  // 007722A1 push 0x00
    c.edx = c.esp + 0x10u;  // 007722A3 lea edx, [esp+0x10]
    Push(c, c.edx);  // 007722A7 push edx
    Push(c, c.esi);  // 007722A8 push esi
    W32(c.esp + 0x3Cu, 0x2u);  // 007722A9 mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9221DCu), 0x007722B7);  // 007722B1 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007722B7 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 007722BA lea ecx, [esp+0x04]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 007722BE mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007722CB);  // 007722C6 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 007722CB mov ecx, [esp+0x20]
    c.esi = Pop(c);  // 007722CF pop esi
    W32(c.fs_base, c.ecx);  // 007722D0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 007722D7 add esp, 0x28
    return Ret(c);  // 007722DA ret
}

// BroLvl_buchholz_Ev3MortarTeamFlakBomb (007735D0): calls BroLvl_buchholz_Flak88Explode, the script interface's Scr_QueueNotify, BroLvl_buchholz_SetObjectiveDone, BroLvl_buchholz_GetSpawnedEnts ("ev3_mortar_team"), DynArray_Resize, the script interface's GScr_IsAlive, BroLvl_buchholz_Ev3CoWaitForTank, BroLvl_buchholz_GetEntArrayFirst ("event3_flak1_bomb_trigger"), BroLvl_buchholz_GetEntArrayFirst ("event3_flak1_bomb"), the script interface's GScr_Delete (2 times), Scr_Free (notify hashes 0xFFFFFFFF, 0xDDC1C407); in an SEH frame, its script strings released
void BroLvl_buchholz_Ev3MortarTeamFlakBomb(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 007735D0 push 0xFFFFFFFF
    Push(c, 0x368927u);  // 007735D2 push 0x368927
    c.eax = R32(c.fs_base);  // 007735D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007735DD push eax
    W32(c.fs_base, c.esp);  // 007735DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 007735E5 sub esp, 0x10
    Push(c, c.ebx);  // 007735E8 push ebx
    Push(c, c.esi);  // 007735E9 push esi
    Push(c, c.ecx);  // 007735EA push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 007735EB mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 007735EF mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007735F1 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 007735F5 mov [eax], ecx
    CallAt(c, 0x007720F0, 0x007735FC);  // 007735F7 call 0x007720F0
    c.edx = R32(0x922078u);  // 007735FC mov edx, [0x00922078]
    SetLow8(c.ebx, 0x1u);  // 00773602 mov bl, 0x01
    W8(c.edx + 0x991u, uint8_t((c.ebx & 0xFF)));  // 00773604 mov byte ptr [edx+0x991], bl
    c.eax = R32(0x922078u);  // 0077360A mov eax, [0x00922078]
    c.esp = c.esp + 0x4u;  // 0077360F add esp, 0x04
    if (c.eax != 0) {  // 00773614 jz 0x0077361B
        c.eax = c.eax + 0x4u;  // 00773616 add eax, 0x04
        goto loc_0077361D;  // 00773619 jmp 0x0077361D
    }
    c.eax = 0u;  // 0077361B xor eax, eax
loc_0077361D:
    c.eax = R32(c.eax);  // 0077361D mov eax, [eax]
    Push(c, 0xDDC1C407u);  // 0077361F push 0xDDC1C407
    Push(c, c.eax);  // 00773624 push eax
    CallAt(c, R32(0x9221A4u), 0x0077362B);  // 00773625 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 0077362B add esp, 0x04
    c.eax = c.esp;  // 0077362E mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00773630 mov [esp+0x2C], esp
    W32(c.eax, 0x3u);  // 00773634 mov dword ptr [eax], 0x03
    CallAt(c, 0x00760280, 0x0077363F);  // 0077363A call 0x00760280
    c.ecx = c.esp;  // 0077363F mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00773641 mov [esp+0x2C], esp
    Push(c, 0x820C14u);  // 00773645 push 0x820C14
    CallAt(c, 0x0011EB50, 0x0077364F);  // 0077364A call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0077364F lea eax, [esp+0x10]
    Push(c, c.eax);  // 00773653 push eax
    CallAt(c, 0x0076B780, 0x00773659);  // 00773654 call 0x0076B780
    c.esp = c.esp + 0x8u;  // 00773659 add esp, 0x08
    c.eax = R32(c.esp + 0x14u);  // 0077365C mov eax, [esp+0x14]
    c.ecx = 0u;  // 00773660 xor ecx, ecx
    c.esi = 0u;  // 00773662 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00773666 setnle cl
    W32(c.esp + 0x20u, 0x0u);  // 00773669 mov dword ptr [esp+0x20], 0x00
    if (c.ecx == 0) goto loc_007736C0;  // 00773673 jz 0x007736C0
loc_00773675:
    if (c.esi < c.eax) {  // 00773677 jnb 0x00773682
        c.ecx = R32(c.esp + 0xCu);  // 00773679 mov ecx, [esp+0x0C]
        c.eax = c.ecx + c.esi * 4;  // 0077367D lea eax, [ecx+esi*4]
        goto loc_0077369A;  // 00773680 jmp 0x0077369A
    }
    c.eax = c.esi + 0x1u;  // 00773682 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00773685 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00773688 push edx
    Push(c, c.eax);  // 00773689 push eax
    c.ecx = c.esp + 0x14u;  // 0077368A lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x00773693);  // 0077368E call 0x00015A90
    c.eax = R32(c.esp + 0xCu);  // 00773693 mov eax, [esp+0x0C]
    c.eax = c.eax + c.esi * 4;  // 00773697 lea eax, [eax+esi*4]
loc_0077369A:
    c.eax = R32(c.eax);  // 0077369A mov eax, [eax]
    Push(c, c.eax);  // 0077369C push eax
    CallAt(c, R32(0x922210u), 0x007736A3);  // 0077369D call [0x00922210]
    c.esp = c.esp + 0x4u;  // 007736A3 add esp, 0x04
    if (c.eax != 0) {  // 007736A8 jz 0x007736AC
        SetLow8(c.ebx, 0u);  // 007736AA xor bl, bl
    }
    c.eax = R32(c.esp + 0x14u);  // 007736AC mov eax, [esp+0x14]
    c.esi = c.esi + 1u;  // 007736B0 inc esi
    c.ecx = 0u;  // 007736B1 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 007736B5 setl cl
    if (c.ecx != 0) goto loc_00773675;  // 007736BA jnz 0x00773675
    if ((c.ebx & 0xFF) == 0) goto loc_007736E8;  // 007736BE jz 0x007736E8
loc_007736C0:
    c.eax = R32(0x922078u);  // 007736C0 mov eax, [0x00922078]
    if (c.eax != 0) {  // 007736C7 jz 0x007736CE
        c.eax = c.eax + 0x4u;  // 007736C9 add eax, 0x04
        goto loc_007736D0;  // 007736CC jmp 0x007736D0
    }
    c.eax = 0u;  // 007736CE xor eax, eax
loc_007736D0:
    c.edx = R32(c.eax);  // 007736D0 mov edx, [eax]
    Push(c, c.ecx);  // 007736D2 push ecx
    c.ecx = c.esp;  // 007736D3 mov ecx, esp
    c.eax = c.esp + 0x2Cu;  // 007736D5 lea eax, [esp+0x2C]
    W32(c.esp + 0x2Cu, c.esp);  // 007736D9 mov [esp+0x2C], esp
    Push(c, c.eax);  // 007736DD push eax
    W32(c.ecx, c.edx);  // 007736DE mov [ecx], edx
    CallAt(c, 0x00768A00, 0x007736E5);  // 007736E0 call 0x00768A00
    c.esp = c.esp + 0x8u;  // 007736E5 add esp, 0x08
loc_007736E8:
    Push(c, c.ecx);  // 007736E8 push ecx
    c.ecx = c.esp;  // 007736E9 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 007736EB mov [esp+0x2C], esp
    Push(c, 0x820F68u);  // 007736EF push 0x820F68
    CallAt(c, 0x0011EB50, 0x007736F9);  // 007736F4 call 0x0011EB50
    c.ecx = c.esp + 0x2Cu;  // 007736F9 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 007736FD push ecx
    CallAt(c, 0x00764E40, 0x00773703);  // 007736FE call 0x00764E40
    c.esp = c.esp + 0x4u;  // 00773703 add esp, 0x04
    c.ecx = c.esp;  // 00773706 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00773708 mov [esp+0x0C], esp
    Push(c, 0x820F54u);  // 0077370C push 0x820F54
    CallAt(c, 0x0011EB50, 0x00773716);  // 00773711 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 00773716 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0077371A push edx
    CallAt(c, 0x00764E40, 0x00773720);  // 0077371B call 0x00764E40
    c.eax = R32(c.esp + 0x30u);  // 00773720 mov eax, [esp+0x30]
    Push(c, c.eax);  // 00773724 push eax
    CallAt(c, R32(0x922540u), 0x0077372B);  // 00773725 call [0x00922540]
    c.ecx = R32(c.esp + 0x14u);  // 0077372B mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 0077372F push ecx
    CallAt(c, R32(0x922540u), 0x00773736);  // 00773730 call [0x00922540]
    c.eax = R32(c.esp + 0x1Cu);  // 00773736 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 0077373A add esp, 0x10
    ua = c.eax;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0077373F mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != 0) {  // 00773747 jz 0x00773752
        Push(c, c.eax);  // 00773749 push eax
        CallAt(c, 0x002F5E10, 0x0077374F);  // 0077374A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077374F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 00773752 mov ecx, [esp+0x18]
    c.esi = Pop(c);  // 00773756 pop esi
    W32(c.fs_base, c.ecx);  // 00773757 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0077375E pop ebx
    c.esp = c.esp + 0x1Cu;  // 0077375F add esp, 0x1C
    return Ret(c);  // 00773762 ret
}

// BroLvl_buchholz_QueueNotify_WaitFrames_event9_flak1_target1 (0077AB40): calls the script interface's Scr_QueueNotify, Scr_WaitFrames, BroLvl_buchholz_GetEntArrayFirst ("event9_flak1_target1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's Scr_QueueNotify, BroLvl_buchholz_GetEntArrayFirst ("event9_flak1_target5"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hash 0x8C08B122)
void BroLvl_buchholz_QueueNotify_WaitFrames_event9_flak1_target1(X86Context& c) {
    Push(c, c.ebp);  // 0077AB40 push ebp
    Push(c, c.esi);  // 0077AB41 push esi
    c.esi = R32(c.esp + 0xCu);  // 0077AB42 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 0077AB46 push edi
    Push(c, 0x8C08B122u);  // 0077AB47 push 0x8C08B122
    Push(c, c.esi);  // 0077AB4C push esi
    CallAt(c, R32(0x9221A4u), 0x0077AB53);  // 0077AB4D call [0x009221A4]
    Push(c, 0x0u);  // 0077AB53 push 0x00
    CallAt(c, 0x0011E540, 0x0077AB5A);  // 0077AB55 call 0x0011E540
    c.esp = c.esp + 0x8u;  // 0077AB5A add esp, 0x08
    c.ecx = c.esp;  // 0077AB5D mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0077AB5F mov [esp+0x14], esp
    Push(c, 0x8211E4u);  // 0077AB63 push 0x8211E4
    CallAt(c, 0x0011EB50, 0x0077AB6D);  // 0077AB68 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 0077AB6D lea eax, [esp+0x14]
    Push(c, c.eax);  // 0077AB71 push eax
    CallAt(c, 0x00764E40, 0x0077AB77);  // 0077AB72 call 0x00764E40
    c.edi = R32(0x922EB4u);  // 0077AB77 mov edi, [0x00922EB4]
    Push(c, 0x18u);  // 0077AB7D push 0x18
    CallAt(c, R32(0x922928u), 0x0077AB85);  // 0077AB7F call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0077AB85 add esp, 0x0C
    if (c.eax != 0) {  // 0077AB8A jz 0x0077ABAC
        c.ecx = R32(c.esp + 0x10u);  // 0077AB8C mov ecx, [esp+0x10]
        W32(c.eax, 0x82059Cu);  // 0077AB90 mov dword ptr [eax], 0x82059C
        W32(c.eax + 0x4u, 0x77A330u);  // 0077AB96 mov dword ptr [eax+0x04], 0x77A330
        W32(c.eax + 0x8u, c.esi);  // 0077AB9D mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0077ABA0 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edi);  // 0077ABA3 mov [eax+0x10], edi
        W8(c.eax + 0x14u, uint8_t(0x0u));  // 0077ABA6 mov byte ptr [eax+0x14], 0x00
        goto loc_0077ABAE;  // 0077ABAA jmp 0x0077ABAE
    }
    c.eax = 0u;  // 0077ABAC xor eax, eax
loc_0077ABAE:
    Push(c, 0x0u);  // 0077ABAE push 0x00
    Push(c, c.eax);  // 0077ABB0 push eax
    Push(c, c.esi);  // 0077ABB1 push esi
    Push(c, 0x0u);  // 0077ABB2 push 0x00
    Push(c, 0x0u);  // 0077ABB4 push 0x00
    Push(c, 0x0u);  // 0077ABB6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0077ABBE);  // 0077ABB8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0077ABBE add esp, 0x18
    c.eax = 0x2F89DFA3u;  // 0077ABC1 mov eax, 0x2F89DFA3
    Push(c, c.eax);  // 0077ABC6 push eax
    Push(c, c.ecx);  // 0077ABC7 push ecx
    c.eax = c.esp;  // 0077ABC8 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0077ABCA mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0077ABCE mov [eax], esi
    CallAt(c, 0x0011E570, 0x0077ABD5);  // 0077ABD0 call 0x0011E570
    c.eax = R32(0x922078u);  // 0077ABD5 mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 0077ABDA add esp, 0x08
    if (c.eax != 0) {  // 0077ABDF jz 0x0077ABE6
        c.eax = c.eax + 0x4u;  // 0077ABE1 add eax, 0x04
        goto loc_0077ABE8;  // 0077ABE4 jmp 0x0077ABE8
    }
    c.eax = 0u;  // 0077ABE6 xor eax, eax
loc_0077ABE8:
    c.eax = R32(c.eax);  // 0077ABE8 mov eax, [eax]
    Push(c, 0xED29168u);  // 0077ABEA push 0xED29168
    Push(c, c.eax);  // 0077ABEF push eax
    CallAt(c, R32(0x9221A4u), 0x0077ABF6);  // 0077ABF0 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 0077ABF6 add esp, 0x04
    c.ecx = c.esp;  // 0077ABF9 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0077ABFB mov [esp+0x14], esp
    Push(c, 0x8211CCu);  // 0077ABFF push 0x8211CC
    CallAt(c, 0x0011EB50, 0x0077AC09);  // 0077AC04 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0077AC09 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0077AC0D push edx
    CallAt(c, 0x00764E40, 0x0077AC13);  // 0077AC0E call 0x00764E40
    c.edi = R32(c.eax);  // 0077AC13 mov edi, [eax]
    c.ebp = R32(0x922EB4u);  // 0077AC15 mov ebp, [0x00922EB4]
    Push(c, 0x18u);  // 0077AC1B push 0x18
    CallAt(c, R32(0x922928u), 0x0077AC23);  // 0077AC1D call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0077AC23 add esp, 0x0C
    if (c.eax != 0) {  // 0077AC28 jz 0x0077AC46
        W32(c.eax, 0x82059Cu);  // 0077AC2A mov dword ptr [eax], 0x82059C
        W32(c.eax + 0x4u, 0x77A330u);  // 0077AC30 mov dword ptr [eax+0x04], 0x77A330
        W32(c.eax + 0x8u, c.esi);  // 0077AC37 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0077AC3A mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.ebp);  // 0077AC3D mov [eax+0x10], ebp
        W8(c.eax + 0x14u, uint8_t(0x0u));  // 0077AC40 mov byte ptr [eax+0x14], 0x00
        goto loc_0077AC48;  // 0077AC44 jmp 0x0077AC48
    }
    c.eax = 0u;  // 0077AC46 xor eax, eax
loc_0077AC48:
    Push(c, 0x0u);  // 0077AC48 push 0x00
    Push(c, c.eax);  // 0077AC4A push eax
    Push(c, c.esi);  // 0077AC4B push esi
    Push(c, 0x0u);  // 0077AC4C push 0x00
    Push(c, 0x0u);  // 0077AC4E push 0x00
    Push(c, 0x0u);  // 0077AC50 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0077AC58);  // 0077AC52 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0077AC58 add esp, 0x18
    c.eax = 0x2F89DFA3u;  // 0077AC5B mov eax, 0x2F89DFA3
    Push(c, c.eax);  // 0077AC60 push eax
    Push(c, c.ecx);  // 0077AC61 push ecx
    c.eax = c.esp;  // 0077AC62 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0077AC64 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0077AC68 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0077AC6F);  // 0077AC6A call 0x0011E570
    c.edi = R32(0x922078u);  // 0077AC6F mov edi, [0x00922078]
    Push(c, 0x10u);  // 0077AC75 push 0x10
    c.edi = c.edi + 0x6ECu;  // 0077AC77 add edi, 0x6EC
    CallAt(c, R32(0x922928u), 0x0077AC83);  // 0077AC7D call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0077AC83 add esp, 0x0C
    if (c.eax != 0) {  // 0077AC88 jz 0x0077ACA1
        W32(c.eax, 0x7F4A28u);  // 0077AC8A mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x77AA60u);  // 0077AC90 mov dword ptr [eax+0x04], 0x77AA60
        W32(c.eax + 0x8u, c.esi);  // 0077AC97 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 0077AC9A mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 0077AC9C mov [eax+0x0C], ecx
        goto loc_0077ACA3;  // 0077AC9F jmp 0x0077ACA3
    }
    c.eax = 0u;  // 0077ACA1 xor eax, eax
loc_0077ACA3:
    Push(c, 0x0u);  // 0077ACA3 push 0x00
    Push(c, c.eax);  // 0077ACA5 push eax
    Push(c, c.esi);  // 0077ACA6 push esi
    Push(c, 0x0u);  // 0077ACA7 push 0x00
    Push(c, 0x0u);  // 0077ACA9 push 0x00
    Push(c, 0x0u);  // 0077ACAB push 0x00
    CallAt(c, R32(0x92216Cu), 0x0077ACB3);  // 0077ACAD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0077ACB3 add esp, 0x18
    c.edi = Pop(c);  // 0077ACB6 pop edi
    c.esi = Pop(c);  // 0077ACB7 pop esi
    c.ebp = Pop(c);  // 0077ACB8 pop ebp
    return Ret(c);  // 0077ACB9 ret
}

// Bro_buchholz_event3__SpawnCleanupGuys1 (007808B0): calls Scr_HashName ("buchholz_event3::SpawnCleanupGuys1"), the script interface's GScr_GetEntVar, BroLvl_buchholz_SpawnPathFollowersCall_1 ("ev3_cleanup_guys1"), DynArray_Resize, the script interface's ScrEnt_SetHealth, DynArray_Resize (2 times), the script interface's ScrActor_SetRef_12a0, the script interface's GScr_Delete, Scr_Free; in an SEH frame, its script strings released
void Bro_buchholz_event3__SpawnCleanupGuys1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 007808B0 push 0xFFFFFFFF
    Push(c, 0x369011u);  // 007808B2 push 0x369011
    c.eax = R32(c.fs_base);  // 007808B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007808BD push eax
    W32(c.fs_base, c.esp);  // 007808BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 007808C5 sub esp, 0x14
    Push(c, c.ebp);  // 007808C8 push ebp
    Push(c, c.esi);  // 007808C9 push esi
    Push(c, c.edi);  // 007808CA push edi
    c.eax = c.esp + 0xCu;  // 007808CB lea eax, [esp+0x0C]
    Push(c, 0x821948u);  // 007808CF push 0x821948
    Push(c, c.eax);  // 007808D4 push eax
    CallAt(c, 0x0011D890, 0x007808DA);  // 007808D5 call 0x0011D890
    c.eax = R32(c.eax);  // 007808DA mov eax, [eax]
    c.ebp = R32(c.esp + 0x38u);  // 007808DC mov ebp, [esp+0x38]
    Push(c, c.eax);  // 007808E0 push eax
    Push(c, 0xE2A210CFu);  // 007808E1 push 0xE2A210CF
    Push(c, c.ebp);  // 007808E6 push ebp
    CallAt(c, R32(0x9221C0u), 0x007808ED);  // 007808E7 call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 007808ED add esp, 0x10
    W32(c.esp + 0x14u, c.esp);  // 007808F0 mov [esp+0x14], esp
    c.eax = c.esp;  // 007808F4 mov eax, esp
    Push(c, c.ecx);  // 007808F6 push ecx
    c.ecx = c.esp;  // 007808F7 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007808F9 mov [esp+0x18], esp
    Push(c, 0x821934u);  // 007808FD push 0x821934
    W32(c.eax, 0x20u);  // 00780902 mov dword ptr [eax], 0x20
    CallAt(c, 0x0011EB50, 0x0078090D);  // 00780908 call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 0078090D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00780911 push ecx
    CallAt(c, 0x0077F700, 0x00780917);  // 00780912 call 0x0077F700
    c.esp = c.esp + 0xCu;  // 00780917 add esp, 0x0C
    c.eax = R32(c.esp + 0x1Cu);  // 0078091A mov eax, [esp+0x1C]
    ua = c.eax;
    W32(c.esp + 0x28u, 0x0u);  // 00780920 mov dword ptr [esp+0x28], 0x00
    if (int32_t(ua) == 0) {  // 00780928 jnbe 0x00780937
        Push(c, 0x4u);  // 0078092A push 0x04
        Push(c, 0x1u);  // 0078092C push 0x01
        c.ecx = c.esp + 0x1Cu;  // 0078092E lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x00780937);  // 00780932 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x14u);  // 00780937 mov edx, [esp+0x14]
    c.eax = R32(c.edx);  // 0078093B mov eax, [edx]
    Push(c, 0x1u);  // 0078093D push 0x01
    Push(c, c.eax);  // 0078093F push eax
    CallAt(c, R32(0x922B94u), 0x00780946);  // 00780940 call [0x00922B94]
    c.eax = R32(0x922078u);  // 00780946 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 0078094B mov ecx, [eax+0x924]
    c.edx = 0u;  // 00780951 xor edx, edx
    c.esp = c.esp + 0x8u;  // 00780953 add esp, 0x08
    c.esi = 0u;  // 00780956 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 0078095A setnle dl
    c.ecx = c.edx;  // 0078095D mov ecx, edx
    if (c.ecx == 0) goto loc_007809DC;  // 00780961 jz 0x007809DC
loc_00780963:
    c.edi = c.eax + 0x91Cu;  // 00780963 lea edi, [eax+0x91C]
    if (c.esi < R32(c.edi + 0x8u)) {  // 0078096C jnb 0x00780975
        c.eax = R32(c.edi);  // 0078096E mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 00780970 lea eax, [eax+esi*4]
        goto loc_00780989;  // 00780973 jmp 0x00780989
    }
    c.eax = c.esi + 0x1u;  // 00780975 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00780978 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0078097B push ecx
    Push(c, c.eax);  // 0078097C push eax
    c.ecx = c.edi;  // 0078097D mov ecx, edi
    CallAt(c, 0x00015A90, 0x00780984);  // 0078097F call 0x00015A90
    c.edx = R32(c.edi);  // 00780984 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 00780986 lea eax, [edx+esi*4]
loc_00780989:
    c.edi = R32(c.eax);  // 00780989 mov edi, [eax]
    Push(c, c.edi);  // 0078098B push edi
    CallAt(c, R32(0x922214u), 0x00780992);  // 0078098C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00780992 add esp, 0x04
    if (c.eax != 0) {  // 00780997 jz 0x007809C3
        c.eax = R32(c.esp + 0x1Cu);  // 00780999 mov eax, [esp+0x1C]
        if (int32_t(c.eax) == 0) {  // 0078099F jnbe 0x007809AE
            Push(c, 0x4u);  // 007809A1 push 0x04
            Push(c, 0x1u);  // 007809A3 push 0x01
            c.ecx = c.esp + 0x1Cu;  // 007809A5 lea ecx, [esp+0x1C]
            CallAt(c, 0x00015A90, 0x007809AE);  // 007809A9 call 0x00015A90
        }
        Push(c, c.ecx);  // 007809AE push ecx
        c.ecx = R32(c.esp + 0x18u);  // 007809AF mov ecx, [esp+0x18]
        c.edx = R32(c.ecx);  // 007809B3 mov edx, [ecx]
        c.eax = c.esp;  // 007809B5 mov eax, esp
        Push(c, c.edi);  // 007809B7 push edi
        W32(c.eax, c.edx);  // 007809B8 mov [eax], edx
        CallAt(c, R32(0x922D74u), 0x007809C0);  // 007809BA call [0x00922D74]
        c.esp = c.esp + 0x8u;  // 007809C0 add esp, 0x08
    }
    c.eax = R32(0x922078u);  // 007809C3 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 007809C8 mov ecx, [eax+0x924]
    c.edx = 0u;  // 007809CE xor edx, edx
    c.esi = c.esi + 1u;  // 007809D0 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 007809D3 setl dl
    c.ecx = c.edx;  // 007809D6 mov ecx, edx
    if (c.ecx != 0) goto loc_00780963;  // 007809DA jnz 0x00780963
loc_007809DC:
    Push(c, c.ebp);  // 007809DC push ebp
    CallAt(c, R32(0x922540u), 0x007809E3);  // 007809DD call [0x00922540]
    c.eax = R32(c.esp + 0x18u);  // 007809E3 mov eax, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 007809E7 add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 007809EC mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != 0) {  // 007809F4 jz 0x007809FF
        Push(c, c.eax);  // 007809F6 push eax
        CallAt(c, 0x002F5E10, 0x007809FC);  // 007809F7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007809FC add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 007809FF mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 00780A03 pop edi
    c.esi = Pop(c);  // 00780A04 pop esi
    W32(c.fs_base, c.ecx);  // 00780A05 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00780A0C pop ebp
    c.esp = c.esp + 0x20u;  // 00780A0D add esp, 0x20
    return Ret(c);  // 00780A10 ret
}

// Bro_buchholz_event3__SpawnCleanupGuys1_780A20 (00780A20): calls Scr_HashName ("buchholz_event3::SpawnCleanupGuys2"), the script interface's GScr_GetEntVar, BroLvl_buchholz_SpawnPathFollowersCall_1 ("ev3_cleanup_guys2"), DynArray_Resize, the script interface's ScrEnt_SetHealth, DynArray_Resize (2 times), the script interface's ScrActor_SetRef_12a0, the script interface's GScr_Delete, Scr_Free; in an SEH frame, its script strings released (the same code as Bro_buchholz_event3__SpawnCleanupGuys1, 0x007808B0, of BUCHHOLZ)
void Bro_buchholz_event3__SpawnCleanupGuys1_780A20(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00780A20 push 0xFFFFFFFF
    Push(c, 0x369023u);  // 00780A22 push 0x369023
    c.eax = R32(c.fs_base);  // 00780A27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00780A2D push eax
    W32(c.fs_base, c.esp);  // 00780A2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00780A35 sub esp, 0x14
    Push(c, c.ebp);  // 00780A38 push ebp
    Push(c, c.esi);  // 00780A39 push esi
    Push(c, c.edi);  // 00780A3A push edi
    c.eax = c.esp + 0xCu;  // 00780A3B lea eax, [esp+0x0C]
    Push(c, 0x821980u);  // 00780A3F push 0x821980
    Push(c, c.eax);  // 00780A44 push eax
    CallAt(c, 0x0011D890, 0x00780A4A);  // 00780A45 call 0x0011D890
    c.eax = R32(c.eax);  // 00780A4A mov eax, [eax]
    c.ebp = R32(c.esp + 0x38u);  // 00780A4C mov ebp, [esp+0x38]
    Push(c, c.eax);  // 00780A50 push eax
    Push(c, 0xE2A210CFu);  // 00780A51 push 0xE2A210CF
    Push(c, c.ebp);  // 00780A56 push ebp
    CallAt(c, R32(0x9221C0u), 0x00780A5D);  // 00780A57 call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 00780A5D add esp, 0x10
    W32(c.esp + 0x14u, c.esp);  // 00780A60 mov [esp+0x14], esp
    c.eax = c.esp;  // 00780A64 mov eax, esp
    Push(c, c.ecx);  // 00780A66 push ecx
    c.ecx = c.esp;  // 00780A67 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00780A69 mov [esp+0x18], esp
    Push(c, 0x82196Cu);  // 00780A6D push 0x82196C
    W32(c.eax, 0x20u);  // 00780A72 mov dword ptr [eax], 0x20
    CallAt(c, 0x0011EB50, 0x00780A7D);  // 00780A78 call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 00780A7D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00780A81 push ecx
    CallAt(c, 0x0077F700, 0x00780A87);  // 00780A82 call 0x0077F700
    c.esp = c.esp + 0xCu;  // 00780A87 add esp, 0x0C
    c.eax = R32(c.esp + 0x1Cu);  // 00780A8A mov eax, [esp+0x1C]
    ua = c.eax;
    W32(c.esp + 0x28u, 0x0u);  // 00780A90 mov dword ptr [esp+0x28], 0x00
    if (int32_t(ua) == 0) {  // 00780A98 jnbe 0x00780AA7
        Push(c, 0x4u);  // 00780A9A push 0x04
        Push(c, 0x1u);  // 00780A9C push 0x01
        c.ecx = c.esp + 0x1Cu;  // 00780A9E lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x00780AA7);  // 00780AA2 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x14u);  // 00780AA7 mov edx, [esp+0x14]
    c.eax = R32(c.edx);  // 00780AAB mov eax, [edx]
    Push(c, 0x1u);  // 00780AAD push 0x01
    Push(c, c.eax);  // 00780AAF push eax
    CallAt(c, R32(0x922B94u), 0x00780AB6);  // 00780AB0 call [0x00922B94]
    c.eax = R32(0x922078u);  // 00780AB6 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 00780ABB mov ecx, [eax+0x924]
    c.edx = 0u;  // 00780AC1 xor edx, edx
    c.esp = c.esp + 0x8u;  // 00780AC3 add esp, 0x08
    c.esi = 0u;  // 00780AC6 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 00780ACA setnle dl
    c.ecx = c.edx;  // 00780ACD mov ecx, edx
    if (c.ecx == 0) goto loc_00780B4C;  // 00780AD1 jz 0x00780B4C
loc_00780AD3:
    c.edi = c.eax + 0x91Cu;  // 00780AD3 lea edi, [eax+0x91C]
    if (c.esi < R32(c.edi + 0x8u)) {  // 00780ADC jnb 0x00780AE5
        c.eax = R32(c.edi);  // 00780ADE mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 00780AE0 lea eax, [eax+esi*4]
        goto loc_00780AF9;  // 00780AE3 jmp 0x00780AF9
    }
    c.eax = c.esi + 0x1u;  // 00780AE5 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00780AE8 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00780AEB push ecx
    Push(c, c.eax);  // 00780AEC push eax
    c.ecx = c.edi;  // 00780AED mov ecx, edi
    CallAt(c, 0x00015A90, 0x00780AF4);  // 00780AEF call 0x00015A90
    c.edx = R32(c.edi);  // 00780AF4 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 00780AF6 lea eax, [edx+esi*4]
loc_00780AF9:
    c.edi = R32(c.eax);  // 00780AF9 mov edi, [eax]
    Push(c, c.edi);  // 00780AFB push edi
    CallAt(c, R32(0x922214u), 0x00780B02);  // 00780AFC call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00780B02 add esp, 0x04
    if (c.eax != 0) {  // 00780B07 jz 0x00780B33
        c.eax = R32(c.esp + 0x1Cu);  // 00780B09 mov eax, [esp+0x1C]
        if (int32_t(c.eax) == 0) {  // 00780B0F jnbe 0x00780B1E
            Push(c, 0x4u);  // 00780B11 push 0x04
            Push(c, 0x1u);  // 00780B13 push 0x01
            c.ecx = c.esp + 0x1Cu;  // 00780B15 lea ecx, [esp+0x1C]
            CallAt(c, 0x00015A90, 0x00780B1E);  // 00780B19 call 0x00015A90
        }
        Push(c, c.ecx);  // 00780B1E push ecx
        c.ecx = R32(c.esp + 0x18u);  // 00780B1F mov ecx, [esp+0x18]
        c.edx = R32(c.ecx);  // 00780B23 mov edx, [ecx]
        c.eax = c.esp;  // 00780B25 mov eax, esp
        Push(c, c.edi);  // 00780B27 push edi
        W32(c.eax, c.edx);  // 00780B28 mov [eax], edx
        CallAt(c, R32(0x922D74u), 0x00780B30);  // 00780B2A call [0x00922D74]
        c.esp = c.esp + 0x8u;  // 00780B30 add esp, 0x08
    }
    c.eax = R32(0x922078u);  // 00780B33 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 00780B38 mov ecx, [eax+0x924]
    c.edx = 0u;  // 00780B3E xor edx, edx
    c.esi = c.esi + 1u;  // 00780B40 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00780B43 setl dl
    c.ecx = c.edx;  // 00780B46 mov ecx, edx
    if (c.ecx != 0) goto loc_00780AD3;  // 00780B4A jnz 0x00780AD3
loc_00780B4C:
    Push(c, c.ebp);  // 00780B4C push ebp
    CallAt(c, R32(0x922540u), 0x00780B53);  // 00780B4D call [0x00922540]
    c.eax = R32(c.esp + 0x18u);  // 00780B53 mov eax, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 00780B57 add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00780B5C mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != 0) {  // 00780B64 jz 0x00780B6F
        Push(c, c.eax);  // 00780B66 push eax
        CallAt(c, 0x002F5E10, 0x00780B6C);  // 00780B67 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00780B6C add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 00780B6F mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 00780B73 pop edi
    c.esi = Pop(c);  // 00780B74 pop esi
    W32(c.fs_base, c.ecx);  // 00780B75 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00780B7C pop ebp
    c.esp = c.esp + 0x20u;  // 00780B7D add esp, 0x20
    return Ret(c);  // 00780B80 ret
}

// BroLvl_buchholz_SpawnPathFollowersCall_1_Free_gun (00780D60): calls BroLvl_buchholz_SpawnPathFollowersCall_1, Scr_Free, Scr_Wait, BroLvl_buchholz_SpawnedEntsLoop, BroLvl_buchholz_GetEntArrayFirst, BroLvl_buchholz_ShermanFireAtTarget, BroLvl_buchholz_GetEntArrayFirst ("_gun"), the script interface's GScr_Delete, BroLvl_buchholz_GetEntArrayFirst ("_sandbags"), the script interface's GScr_SetModel ("p_mil_sandbags_curved01_snow_d"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x7F0521E6); sets to 1 the bytes +0x1C, +0x8A6 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_SpawnPathFollowersCall_1_Free_gun(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00780D60 push 0xFFFFFFFF
    Push(c, 0x369045u);  // 00780D62 push 0x369045
    c.eax = R32(c.fs_base);  // 00780D67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00780D6D push eax
    W32(c.fs_base, c.esp);  // 00780D6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00780D75 sub esp, 0x14
    c.eax = R32(0x922078u);  // 00780D78 mov eax, [0x00922078]
    Push(c, c.ecx);  // 00780D7D push ecx
    W8(c.eax + 0x8A6u, uint8_t(0x0u));  // 00780D7E mov byte ptr [eax+0x8A6], 0x00
    W32(c.esp + 0x8u, c.esp);  // 00780D85 mov [esp+0x08], esp
    c.eax = c.esp;  // 00780D89 mov eax, esp
    Push(c, c.ecx);  // 00780D8B push ecx
    c.edx = c.esp + 0x30u;  // 00780D8C lea edx, [esp+0x30]
    c.ecx = c.esp;  // 00780D90 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00780D92 mov [esp+0x0C], esp
    Push(c, c.edx);  // 00780D96 push edx
    W32(c.esp + 0x28u, 0x1u);  // 00780D97 mov dword ptr [esp+0x28], 0x01
    W32(c.eax, 0x30u);  // 00780D9F mov dword ptr [eax], 0x30
    CallAt(c, 0x0011D5E0, 0x00780DAA);  // 00780DA5 call 0x0011D5E0
    c.eax = c.esp + 0x10u;  // 00780DAA lea eax, [esp+0x10]
    Push(c, c.eax);  // 00780DAE push eax
    CallAt(c, 0x0077F700, 0x00780DB4);  // 00780DAF call 0x0077F700
    c.eax = R32(c.esp + 0x14u);  // 00780DB4 mov eax, [esp+0x14]
    c.esp = c.esp + 0xCu;  // 00780DB8 add esp, 0x0C
    if (c.eax != 0) {  // 00780DBD jz 0x00780DC8
        Push(c, c.eax);  // 00780DBF push eax
        CallAt(c, 0x002F5E10, 0x00780DC5);  // 00780DC0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00780DC5 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 00780DC8 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 00780DCC push ecx
    CallAt(c, 0x0011E4F0, 0x00780DD2);  // 00780DCD call 0x0011E4F0
    c.edx = c.esp + 0x2Cu;  // 00780DD2 lea edx, [esp+0x2C]
    c.ecx = c.esp;  // 00780DD6 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00780DD8 mov [esp+0x08], esp
    Push(c, c.edx);  // 00780DDC push edx
    CallAt(c, 0x0011D5E0, 0x00780DE2);  // 00780DDD call 0x0011D5E0
    CallAt(c, 0x0076DCC0, 0x00780DE7);  // 00780DE2 call 0x0076DCC0
    c.eax = c.esp + 0x30u;  // 00780DE7 lea eax, [esp+0x30]
    c.ecx = c.esp;  // 00780DEB mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00780DED mov [esp+0x08], esp
    Push(c, c.eax);  // 00780DF1 push eax
    CallAt(c, 0x0011D5E0, 0x00780DF7);  // 00780DF2 call 0x0011D5E0
    c.ecx = c.esp + 0x4u;  // 00780DF7 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00780DFB push ecx
    CallAt(c, 0x00764E40, 0x00780E01);  // 00780DFC call 0x00764E40
    c.edx = R32(c.esp + 0x8u);  // 00780E01 mov edx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00780E05 add esp, 0x04
    c.eax = c.esp;  // 00780E08 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00780E0A mov byte ptr [eax], 0x01
    W32(c.esp + 0x8u, c.esp);  // 00780E0D mov [esp+0x08], esp
    Push(c, c.ecx);  // 00780E11 push ecx
    c.eax = c.esp;  // 00780E12 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00780E14 mov byte ptr [eax], 0x01
    W32(c.esp + 0xCu, c.esp);  // 00780E17 mov [esp+0x0C], esp
    Push(c, c.ecx);  // 00780E1B push ecx
    c.eax = c.esp;  // 00780E1C mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00780E1E mov byte ptr [eax], 0x01
    W32(c.esp + 0x10u, c.esp);  // 00780E21 mov [esp+0x10], esp
    Push(c, c.ecx);  // 00780E25 push ecx
    c.eax = c.esp;  // 00780E26 mov eax, esp
    W32(c.eax, c.edx);  // 00780E28 mov [eax], edx
    W32(c.esp + 0x14u, c.esp);  // 00780E2A mov [esp+0x14], esp
    Push(c, c.ecx);  // 00780E2E push ecx
    c.ecx = R32(0x922078u);  // 00780E2F mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x878u);  // 00780E35 mov edx, [ecx+0x878]
    c.eax = c.esp;  // 00780E3B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00780E3D mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00780E41 mov [eax], edx
    CallAt(c, 0x00762230, 0x00780E48);  // 00780E43 call 0x00762230
    c.esp = c.esp + 0x10u;  // 00780E48 add esp, 0x10
    c.eax = c.esp;  // 00780E4B mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00780E4D mov [esp+0x08], esp
    Push(c, 0x8219BCu);  // 00780E51 push 0x8219BC
    c.ecx = c.esp + 0x34u;  // 00780E56 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00780E5A push ecx
    Push(c, c.eax);  // 00780E5B push eax
    CallAt(c, 0x0011EEC0, 0x00780E61);  // 00780E5C call 0x0011EEC0
    c.edx = c.esp + 0x10u;  // 00780E61 lea edx, [esp+0x10]
    c.esp = c.esp + 0xCu;  // 00780E65 add esp, 0x0C
    Push(c, c.edx);  // 00780E68 push edx
    CallAt(c, 0x00764E40, 0x00780E6E);  // 00780E69 call 0x00764E40
    c.eax = R32(c.esp + 0x8u);  // 00780E6E mov eax, [esp+0x08]
    Push(c, c.eax);  // 00780E72 push eax
    CallAt(c, R32(0x922540u), 0x00780E79);  // 00780E73 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 00780E79 add esp, 0x08
    c.ecx = c.esp;  // 00780E7C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00780E7E mov [esp+0x08], esp
    Push(c, 0x8219B0u);  // 00780E82 push 0x8219B0
    c.edx = c.esp + 0x34u;  // 00780E87 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00780E8B push edx
    Push(c, c.ecx);  // 00780E8C push ecx
    CallAt(c, 0x0011EEC0, 0x00780E92);  // 00780E8D call 0x0011EEC0
    c.eax = c.esp + 0x14u;  // 00780E92 lea eax, [esp+0x14]
    c.esp = c.esp + 0xCu;  // 00780E96 add esp, 0x0C
    Push(c, c.eax);  // 00780E99 push eax
    CallAt(c, 0x00764E40, 0x00780E9F);  // 00780E9A call 0x00764E40
    c.esp = c.esp + 0x8u;  // 00780E9F add esp, 0x08
    Push(c, 0x820D74u);  // 00780EA2 push 0x820D74
    c.ecx = c.esp + 0x4u;  // 00780EA7 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00780EB0);  // 00780EAB call 0x0011EB50
    c.edx = R32(c.esp + 0x4u);  // 00780EB0 mov edx, [esp+0x04]
    Push(c, 0x0u);  // 00780EB4 push 0x00
    c.ecx = c.esp + 0x4u;  // 00780EB6 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00780EBA push ecx
    Push(c, c.edx);  // 00780EBB push edx
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 00780EBC mov byte ptr [esp+0x28], 0x02
    CallAt(c, R32(0x922548u), 0x00780EC7);  // 00780EC1 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00780EC7 add esp, 0x0C
    c.ecx = c.esp;  // 00780ECA lea ecx, [esp]
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00780ECD mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D640, 0x00780ED7);  // 00780ED2 call 0x0011D640
    c.eax = R32(0x922078u);  // 00780ED7 mov eax, [0x00922078]
    W8(c.eax + 0x8A6u, uint8_t(0x1u));  // 00780EDC mov byte ptr [eax+0x8A6], 0x01
    c.eax = R32(0x922078u);  // 00780EE3 mov eax, [0x00922078]
    if (c.eax != 0) {  // 00780EEA jz 0x00780EF1
        c.eax = c.eax + 0x4u;  // 00780EEC add eax, 0x04
        goto loc_00780EF3;  // 00780EEF jmp 0x00780EF3
    }
    c.eax = 0u;  // 00780EF1 xor eax, eax
loc_00780EF3:
    c.eax = R32(c.eax);  // 00780EF3 mov eax, [eax]
    Push(c, 0x7F0521E6u);  // 00780EF5 push 0x7F0521E6
    Push(c, c.eax);  // 00780EFA push eax
    CallAt(c, R32(0x9221A4u), 0x00780F01);  // 00780EFB call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00780F01 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 00780F04 lea ecx, [esp+0x28]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 00780F08 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x00780F12);  // 00780F0D call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 00780F12 lea ecx, [esp+0x2C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00780F16 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00780F23);  // 00780F1E call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00780F23 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 00780F27 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 00780F2E add esp, 0x20
    return Ret(c);  // 00780F31 ret
}

// BroLvl_buchholz_GetNodeByTargetname_SetSightFlagsAndFloat18_ev6_igc_tanker (00784080): calls BroLvl_buchholz_GetNodeByTargetname ("ev6_igc_tanker"), BroLvl_buchholz_SetSightFlagsAndFloat18, BroLvl_buchholz_GetNodeByTargetname ("ev6_igc_bloomfield"), BroLvl_buchholz_SetSightFlagsAndFloat18, BroLvl_buchholz_GetNodeByTargetname ("ev6_igc_delaney"), BroLvl_buchholz_SetSightFlagsAndFloat18, BroLvl_buchholz_GetNodeByTargetname ("ev6_igc_smith"), BroLvl_buchholz_SetSightFlagsAndFloat18, the script interface's Scr_EndOn, Scr_Wait, BroLvl_buchholz_Ev6IgcTankerNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread
void BroLvl_buchholz_GetNodeByTargetname_SetSightFlagsAndFloat18_ev6_igc_tanker(X86Context& c) {
    Push(c, c.ecx);  // 00784080 push ecx
    Push(c, c.esi);  // 00784081 push esi
    Push(c, c.ecx);  // 00784082 push ecx
    c.ecx = c.esp;  // 00784083 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00784085 mov [esp+0x08], esp
    Push(c, 0x821274u);  // 00784089 push 0x821274
    CallAt(c, 0x0011EB50, 0x00784093);  // 0078408E call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00784093 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00784097 push eax
    CallAt(c, 0x00764EB0, 0x0078409D);  // 00784098 call 0x00764EB0
    c.ecx = R32(c.esp + 0xCu);  // 0078409D mov ecx, [esp+0x0C]
    c.edx = R32(0x922078u);  // 007840A1 mov edx, [0x00922078]
    c.esp = c.esp + 0x8u;  // 007840A7 add esp, 0x08
    Push(c, c.ecx);  // 007840AA push ecx
    Push(c, c.ecx);  // 007840AB push ecx
    c.ecx = R32(c.edx + 0x868u);  // 007840AC mov ecx, [edx+0x868]
    c.eax = c.esp;  // 007840B2 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007840B4 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 007840B8 mov [eax], ecx
    CallAt(c, 0x00766BA0, 0x007840BF);  // 007840BA call 0x00766BA0
    c.esp = c.esp + 0x4u;  // 007840BF add esp, 0x04
    c.ecx = c.esp;  // 007840C2 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007840C4 mov [esp+0x08], esp
    Push(c, 0x821260u);  // 007840C8 push 0x821260
    CallAt(c, 0x0011EB50, 0x007840D2);  // 007840CD call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 007840D2 lea edx, [esp+0x08]
    Push(c, c.edx);  // 007840D6 push edx
    CallAt(c, 0x00764EB0, 0x007840DC);  // 007840D7 call 0x00764EB0
    c.eax = R32(c.eax);  // 007840DC mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 007840DE add esp, 0x08
    Push(c, c.eax);  // 007840E1 push eax
    Push(c, c.ecx);  // 007840E2 push ecx
    c.ecx = R32(0x922078u);  // 007840E3 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x874u);  // 007840E9 mov edx, [ecx+0x874]
    c.eax = c.esp;  // 007840EF mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007840F1 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 007840F5 mov [eax], edx
    CallAt(c, 0x00766BA0, 0x007840FC);  // 007840F7 call 0x00766BA0
    c.esp = c.esp + 0x4u;  // 007840FC add esp, 0x04
    c.ecx = c.esp;  // 007840FF mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00784101 mov [esp+0x08], esp
    Push(c, 0x821250u);  // 00784105 push 0x821250
    CallAt(c, 0x0011EB50, 0x0078410F);  // 0078410A call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0078410F lea eax, [esp+0x08]
    Push(c, c.eax);  // 00784113 push eax
    CallAt(c, 0x00764EB0, 0x00784119);  // 00784114 call 0x00764EB0
    c.eax = R32(c.eax);  // 00784119 mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 0078411B add esp, 0x08
    Push(c, c.eax);  // 0078411E push eax
    Push(c, c.ecx);  // 0078411F push ecx
    c.ecx = R32(0x922078u);  // 00784120 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x870u);  // 00784126 mov edx, [ecx+0x870]
    c.eax = c.esp;  // 0078412C mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0078412E mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 00784132 mov [eax], edx
    CallAt(c, 0x00766BA0, 0x00784139);  // 00784134 call 0x00766BA0
    c.esp = c.esp + 0x4u;  // 00784139 add esp, 0x04
    c.ecx = c.esp;  // 0078413C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0078413E mov [esp+0x08], esp
    Push(c, 0x821240u);  // 00784142 push 0x821240
    CallAt(c, 0x0011EB50, 0x0078414C);  // 00784147 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0078414C lea eax, [esp+0x08]
    Push(c, c.eax);  // 00784150 push eax
    CallAt(c, 0x00764EB0, 0x00784156);  // 00784151 call 0x00764EB0
    c.eax = R32(c.eax);  // 00784156 mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 00784158 add esp, 0x08
    Push(c, c.eax);  // 0078415B push eax
    Push(c, c.ecx);  // 0078415C push ecx
    c.ecx = R32(0x922078u);  // 0078415D mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x8D0u);  // 00784163 mov edx, [ecx+0x8D0]
    c.eax = c.esp;  // 00784169 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0078416B mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0078416F mov [eax], edx
    CallAt(c, 0x00766BA0, 0x00784176);  // 00784171 call 0x00766BA0
    c.eax = R32(0x922078u);  // 00784176 mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 0078417B add esp, 0x08
    if (c.eax != 0) {  // 00784180 jz 0x00784187
        c.eax = c.eax + 0x4u;  // 00784182 add eax, 0x04
        goto loc_00784189;  // 00784185 jmp 0x00784189
    }
    c.eax = 0u;  // 00784187 xor eax, eax
loc_00784189:
    c.eax = R32(c.eax);  // 00784189 mov eax, [eax]
    Push(c, 0xD413D3FEu);  // 0078418B push 0xD413D3FE
    Push(c, c.eax);  // 00784190 push eax
    CallAt(c, R32(0x922188u), 0x00784197);  // 00784191 call [0x00922188]
    Push(c, 0x41200000u);  // 00784197 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x007841A1);  // 0078419C call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 007841A1 add esp, 0x0C
    CallAt(c, 0x0077BE70, 0x007841A9);  // 007841A4 call 0x0077BE70
    c.eax = R32(0x922078u);  // 007841A9 mov eax, [0x00922078]
    if (c.eax != 0) {  // 007841B0 jz 0x007841B7
        c.eax = c.eax + 0x4u;  // 007841B2 add eax, 0x04
        goto loc_007841B9;  // 007841B5 jmp 0x007841B9
    }
    c.eax = 0u;  // 007841B7 xor eax, eax
loc_007841B9:
    c.esi = R32(c.eax);  // 007841B9 mov esi, [eax]
    Push(c, 0xCu);  // 007841BB push 0x0C
    CallAt(c, R32(0x922928u), 0x007841C3);  // 007841BD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007841C3 add esp, 0x04
    if (c.eax != 0) {  // 007841C8 jz 0x007841DC
        W32(c.eax, 0x7F5BA0u);  // 007841CA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x783690u);  // 007841D0 mov dword ptr [eax+0x04], 0x783690
        W32(c.eax + 0x8u, c.esi);  // 007841D7 mov [eax+0x08], esi
        goto loc_007841DE;  // 007841DA jmp 0x007841DE
    }
    c.eax = 0u;  // 007841DC xor eax, eax
loc_007841DE:
    Push(c, 0x0u);  // 007841DE push 0x00
    Push(c, c.eax);  // 007841E0 push eax
    Push(c, c.esi);  // 007841E1 push esi
    Push(c, 0x0u);  // 007841E2 push 0x00
    Push(c, 0x0u);  // 007841E4 push 0x00
    Push(c, 0x0u);  // 007841E6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007841EE);  // 007841E8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007841EE add esp, 0x18
    c.esi = Pop(c);  // 007841F1 pop esi
    c.ecx = Pop(c);  // 007841F2 pop ecx
    return Ret(c);  // 007841F3 ret
}

// BroLvl_buchholz_GetNodeByTargetname_SetSightFlagsAndFloat18_ev2_clear_barn3_node_delaney (00784340): calls BroLvl_buchholz_GetNodeByTargetname ("ev2_clear_barn3_node_delaney"), BroLvl_buchholz_SetSightFlagsAndFloat18, BroLvl_buchholz_GetNodeByTargetname ("ev2_clear_barn3_node_bloomfield"), BroLvl_buchholz_SetSightFlagsAndFloat18, Scr_WaitTill, BroLvl_buchholz_GetEntArrayFirst ("ev2_objective_f"), the script interface's ScrEnt_GetOrigin, BroLvl_buchholz_ReplaceObjective, the script interface's Scr_QueueNotify (3 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hash 0xEDC6DDD3)
void BroLvl_buchholz_GetNodeByTargetname_SetSightFlagsAndFloat18_ev2_clear_barn3_node_delaney(X86Context& c) {
    c.esp = c.esp - 0x14u;  // 00784340 sub esp, 0x14
    Push(c, c.esi);  // 00784343 push esi
    Push(c, c.ecx);  // 00784344 push ecx
    c.ecx = c.esp;  // 00784345 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00784347 mov [esp+0x08], esp
    Push(c, 0x821DACu);  // 0078434B push 0x821DAC
    CallAt(c, 0x0011EB50, 0x00784355);  // 00784350 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00784355 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00784359 push eax
    CallAt(c, 0x00764EB0, 0x0078435F);  // 0078435A call 0x00764EB0
    c.ecx = R32(c.eax);  // 0078435F mov ecx, [eax]
    c.edx = R32(0x922078u);  // 00784361 mov edx, [0x00922078]
    c.esp = c.esp + 0x8u;  // 00784367 add esp, 0x08
    Push(c, c.ecx);  // 0078436A push ecx
    Push(c, c.ecx);  // 0078436B push ecx
    c.ecx = R32(c.edx + 0x870u);  // 0078436C mov ecx, [edx+0x870]
    c.eax = c.esp;  // 00784372 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00784374 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00784378 mov [eax], ecx
    CallAt(c, 0x00766BA0, 0x0078437F);  // 0078437A call 0x00766BA0
    c.esp = c.esp + 0x4u;  // 0078437F add esp, 0x04
    c.ecx = c.esp;  // 00784382 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00784384 mov [esp+0x0C], esp
    Push(c, 0x821D8Cu);  // 00784388 push 0x821D8C
    CallAt(c, 0x0011EB50, 0x00784392);  // 0078438D call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 00784392 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00784396 push edx
    CallAt(c, 0x00764EB0, 0x0078439C);  // 00784397 call 0x00764EB0
    c.eax = R32(c.eax);  // 0078439C mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 0078439E add esp, 0x08
    Push(c, c.eax);  // 007843A1 push eax
    Push(c, c.ecx);  // 007843A2 push ecx
    c.ecx = R32(0x922078u);  // 007843A3 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x874u);  // 007843A9 mov edx, [ecx+0x874]
    c.eax = c.esp;  // 007843AF mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007843B1 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 007843B5 mov [eax], edx
    CallAt(c, 0x00766BA0, 0x007843BC);  // 007843B7 call 0x00766BA0
    c.ecx = R32(0x922078u);  // 007843BC mov ecx, [0x00922078]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x913u)));  // 007843C2 mov al, byte ptr [ecx+0x913]
    c.esp = c.esp + 0x8u;  // 007843C8 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 007843CD jnz 0x007843E9
        c.eax = 0x73860EC9u;  // 007843CF mov eax, 0x73860EC9
        Push(c, c.eax);  // 007843D4 push eax
        Push(c, c.ecx);  // 007843D5 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 007843D6 mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 007843D9 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 007843DB mov [esp+0x10], esp
        W32(c.eax, c.ecx);  // 007843DF mov [eax], ecx
        CallAt(c, 0x0011E570, 0x007843E6);  // 007843E1 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 007843E6 add esp, 0x08
    }
    Push(c, c.ecx);  // 007843E9 push ecx
    c.ecx = c.esp;  // 007843EA mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 007843EC mov [esp+0x0C], esp
    Push(c, 0x821D7Cu);  // 007843F0 push 0x821D7C
    CallAt(c, 0x0011EB50, 0x007843FA);  // 007843F5 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 007843FA lea edx, [esp+0x0C]
    Push(c, c.edx);  // 007843FE push edx
    CallAt(c, 0x00764E40, 0x00784404);  // 007843FF call 0x00764E40
    c.eax = R32(c.eax);  // 00784404 mov eax, [eax]
    Push(c, c.eax);  // 00784406 push eax
    c.ecx = c.esp + 0x18u;  // 00784407 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0078440B push ecx
    CallAt(c, R32(0x922B20u), 0x00784412);  // 0078440C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00784412 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00784414 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00784417 mov eax, [eax+0x08]
    c.esp = c.esp + 0xCu;  // 0078441A add esp, 0x0C
    c.esi = c.esp;  // 0078441D mov esi, esp
    W8(c.esi, uint8_t(0x1u));  // 0078441F mov byte ptr [esi], 0x01
    c.esp = c.esp - 0xCu;  // 00784422 sub esp, 0x0C
    c.esi = c.esp;  // 00784425 mov esi, esp
    W32(c.esi, c.ecx);  // 00784427 mov [esi], ecx
    W32(c.esi + 0x4u, c.edx);  // 00784429 mov [esi+0x04], edx
    W32(c.esi + 0x8u, c.eax);  // 0078442C mov [esi+0x08], eax
    CallAt(c, 0x007749F0, 0x00784434);  // 0078442F call 0x007749F0
    c.edx = R32(0x922078u);  // 00784434 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x868u);  // 0078443A mov eax, [edx+0x868]
    Push(c, 0xEDC6DDD3u);  // 00784440 push 0xEDC6DDD3
    Push(c, c.eax);  // 00784445 push eax
    CallAt(c, R32(0x9221A4u), 0x0078444C);  // 00784446 call [0x009221A4]
    c.ecx = R32(0x922078u);  // 0078444C mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x930u);  // 00784452 mov edx, [ecx+0x930]
    Push(c, 0xEDC6DDD3u);  // 00784458 push 0xEDC6DDD3
    Push(c, c.edx);  // 0078445D push edx
    CallAt(c, R32(0x9221A4u), 0x00784464);  // 0078445E call [0x009221A4]
    c.eax = R32(0x922078u);  // 00784464 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x8D0u);  // 00784469 mov ecx, [eax+0x8D0]
    Push(c, 0xEDC6DDD3u);  // 0078446F push 0xEDC6DDD3
    Push(c, c.ecx);  // 00784474 push ecx
    CallAt(c, R32(0x9221A4u), 0x0078447B);  // 00784475 call [0x009221A4]
    c.eax = R32(0x922078u);  // 0078447B mov eax, [0x00922078]
    c.esp = c.esp + 0x28u;  // 00784480 add esp, 0x28
    if (c.eax != 0) {  // 00784485 jz 0x0078448C
        c.eax = c.eax + 0x4u;  // 00784487 add eax, 0x04
        goto loc_0078448E;  // 0078448A jmp 0x0078448E
    }
    c.eax = 0u;  // 0078448C xor eax, eax
loc_0078448E:
    c.esi = R32(c.eax);  // 0078448E mov esi, [eax]
    Push(c, 0xCu);  // 00784490 push 0x0C
    CallAt(c, R32(0x922928u), 0x00784498);  // 00784492 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00784498 add esp, 0x04
    if (c.eax != 0) {  // 0078449D jz 0x007844B1
        W32(c.eax, 0x7F5BA0u);  // 0078449F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x784260u);  // 007844A5 mov dword ptr [eax+0x04], 0x784260
        W32(c.eax + 0x8u, c.esi);  // 007844AC mov [eax+0x08], esi
        goto loc_007844B3;  // 007844AF jmp 0x007844B3
    }
    c.eax = 0u;  // 007844B1 xor eax, eax
loc_007844B3:
    Push(c, 0x0u);  // 007844B3 push 0x00
    Push(c, c.eax);  // 007844B5 push eax
    Push(c, c.esi);  // 007844B6 push esi
    Push(c, 0x0u);  // 007844B7 push 0x00
    Push(c, 0x0u);  // 007844B9 push 0x00
    Push(c, 0x0u);  // 007844BB push 0x00
    CallAt(c, R32(0x92216Cu), 0x007844C3);  // 007844BD call [0x0092216C]
    c.eax = R32(c.esp + 0x34u);  // 007844C3 mov eax, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 007844C7 add esp, 0x18
    W32(c.eax, 0x0u);  // 007844CA mov dword ptr [eax], 0x00
    c.esi = Pop(c);  // 007844D0 pop esi
    c.esp = c.esp + 0x14u;  // 007844D1 add esp, 0x14
    return Ret(c);  // 007844D4 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00764600) { decomp::BroLvl_buchholz_1AA449DD_IsDefined_BUCHHOLZ_ScrIface_Jump9E8(ctx); }
DECOMP_FUNC(007683E0) { decomp::BroLvl_buchholz_EndOn_BeginThread_ent_ent_BUCHHOLZ(ctx); }
DECOMP_FUNC(007720F0) { decomp::BroLvl_buchholz_Flak88Explode(ctx); }
DECOMP_FUNC(007735D0) { decomp::BroLvl_buchholz_Ev3MortarTeamFlakBomb(ctx); }
DECOMP_FUNC(0077AB40) { decomp::BroLvl_buchholz_QueueNotify_WaitFrames_event9_flak1_target1(ctx); }
DECOMP_FUNC(007808B0) { decomp::Bro_buchholz_event3__SpawnCleanupGuys1(ctx); }
DECOMP_FUNC(00780A20) { decomp::Bro_buchholz_event3__SpawnCleanupGuys1_780A20(ctx); }
DECOMP_FUNC(00780D60) { decomp::BroLvl_buchholz_SpawnPathFollowersCall_1_Free_gun(ctx); }
DECOMP_FUNC(00784080) { decomp::BroLvl_buchholz_GetNodeByTargetname_SetSightFlagsAndFloat18_ev6_igc_tanker(ctx); }
DECOMP_FUNC(00784340) { decomp::BroLvl_buchholz_GetNodeByTargetname_SetSightFlagsAndFloat18_ev2_clear_barn3_node_delaney(ctx); }
