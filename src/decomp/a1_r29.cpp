// Agent 1, round 29: small functions from 0x120000 to 0x12A670, the mission script code of the first missions:
// empty script callbacks, unwind funclets that release script strings, script field defaults and tests (keys added
// to an entity's script table with an undefined value when missing), turret and flak helpers (fire while alive,
// wait for "turret_fire"), waits for "trigger" and other names (0x11E750), small vector builders and the getters
// and setters of the tank tuning globals at 0x8CD3F8..0x8CD4DC.
// Names follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0) where it names
// them; the others are named from what the code does. The code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Script strings hold a pointer to their rep,
// whose text starts at +6. Calls through the script interface (the function pointers at 0x922150..0x922F00) are
// indirect calls, as in the game.
//
#include <cmath>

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

}  // namespace

// Nop_00120000 (00120000): an empty function (ret)
void Nop_00120000(X86Context& c) {
    return Ret(c);  // 00120000 ret
}

// Nop_00120010 (00120010): an empty function (ret)
void Nop_00120010(X86Context& c) {
    return Ret(c);  // 00120010 ret
}

// Nop_00120020 (00120020): an empty function (ret)
void Nop_00120020(X86Context& c) {
    return Ret(c);  // 00120020 ret
}

// Vec_IsAllMinusOne (001201C0): writes 1 to the result when the vector's three components are all -1 (0xFFFFFFFF), else 0
void Vec_IsAllMinusOne(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 001201C0 mov eax, [esp+0x08]
    c.edx = R32(c.eax);  // 001201C4 mov edx, [eax]
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 001201C6 or ecx, 0xFFFFFFFF
    if (c.edx != c.ecx) goto loc_001201DF;  // 001201CB jnz 0x001201DF
    if (R32(c.eax + 0x4u) != c.ecx) goto loc_001201DF;  // 001201D0 jnz 0x001201DF
    if (R32(c.eax + 0x8u) != c.ecx) goto loc_001201DF;  // 001201D5 jnz 0x001201DF
    c.eax = R32(c.esp + 0x4u);  // 001201D7 mov eax, [esp+0x04]
    W8(c.eax, uint8_t(0x1u));  // 001201DB mov byte ptr [eax], 0x01
    return Ret(c);  // 001201DE ret
loc_001201DF:
    c.eax = R32(c.esp + 0x4u);  // 001201DF mov eax, [esp+0x04]
    W8(c.eax, uint8_t(0x0u));  // 001201E3 mov byte ptr [eax], 0x00
    return Ret(c);  // 001201E6 ret
}

// Ent_SetModelAndMove (001201F0): sets model key 0xF9ED2681 on the entity (0x922188) then moves it to the given vector (0x922794, zero speeds)
void Ent_SetModelAndMove(X86Context& c) {
    Push(c, c.esi);  // 001201F0 push esi
    c.esi = R32(c.esp + 0x8u);  // 001201F1 mov esi, [esp+0x08]
    Push(c, 0xF9ED2681u);  // 001201F5 push 0xF9ED2681
    Push(c, c.esi);  // 001201FA push esi
    CallAt(c, R32(0x922188u), 0x00120201);  // 001201FB call [0x00922188]
    c.eax = R32(c.esp + 0x20u);  // 00120201 mov eax, [esp+0x20]
    Push(c, 0x0u);  // 00120205 push 0x00
    Push(c, 0x0u);  // 00120207 push 0x00
    Push(c, c.eax);  // 00120209 push eax
    c.ecx = c.esp + 0x20u;  // 0012020A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0012020E push ecx
    Push(c, c.esi);  // 0012020F push esi
    CallAt(c, R32(0x922794u), 0x00120216);  // 00120210 call [0x00922794]
    c.esp = c.esp + 0x1Cu;  // 00120216 add esp, 0x1C
    c.esi = Pop(c);  // 00120219 pop esi
    return Ret(c);  // 0012021A ret
}

// Nop_00120330 (00120330): an empty function (ret)
void Nop_00120330(X86Context& c) {
    return Ret(c);  // 00120330 ret
}

// Nop_00120340 (00120340): an empty function (ret)
void Nop_00120340(X86Context& c) {
    return Ret(c);  // 00120340 ret
}

// Unwind_ReleaseStr_00120350 (00120350): an unwind funclet: releases the script string at esp+0x14 (tail jump to the release, 0x11D640)
void Unwind_ReleaseStr_00120350(X86Context& c) {
    c.ecx = c.esp + 0x14u;  // 00120350 lea ecx, [esp+0x14]
    return Jump(c, 0x0011D640);  // 00120354 jmp 0x0011D640
}

// Unwind_ReleaseStr_00120360 (00120360): an unwind funclet: releases the script string at esp+0x14 (tail jump to the release, 0x11D640)
void Unwind_ReleaseStr_00120360(X86Context& c) {
    c.ecx = c.esp + 0x14u;  // 00120360 lea ecx, [esp+0x14]
    return Jump(c, 0x0011D640);  // 00120364 jmp 0x0011D640
}

// Unwind_ReleaseStr_00120370 (00120370): an unwind funclet: releases the script string at esp+0x14 (tail jump to the release, 0x11D640)
void Unwind_ReleaseStr_00120370(X86Context& c) {
    c.ecx = c.esp + 0x14u;  // 00120370 lea ecx, [esp+0x14]
    return Jump(c, 0x0011D640);  // 00120374 jmp 0x0011D640
}

// Nop_TwoStringArgs_120380 (00120380): an empty function that takes two script strings by value and only releases them (0x11D640)
void Nop_TwoStringArgs_120380(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00120380 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00120386 push 0xFFFFFFFF
    Push(c, 0x36B168u);  // 00120388 push 0x36B168
    Push(c, c.eax);  // 0012038D push eax
    W32(c.fs_base, c.esp);  // 0012038E mov fs:[0x00000000], esp
    c.ecx = c.esp + 0x20u;  // 00120395 lea ecx, [esp+0x20]
    W32(c.esp + 0x8u, 0x0u);  // 00120399 mov dword ptr [esp+0x08], 0x00
    CallAt(c, 0x0011D640, 0x001203A6);  // 001203A1 call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 001203A6 lea ecx, [esp+0x30]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 001203AA mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001203B7);  // 001203B2 call 0x0011D640
    c.ecx = R32(c.esp);  // 001203B7 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 001203BA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 001203C1 add esp, 0x0C
    return Ret(c);  // 001203C4 ret
}

// Unwind_ReleaseStr_001203D0 (001203D0): an unwind funclet: releases the script string at esp+0x14 (tail jump to the release, 0x11D640)
void Unwind_ReleaseStr_001203D0(X86Context& c) {
    c.ecx = c.esp + 0x14u;  // 001203D0 lea ecx, [esp+0x14]
    return Jump(c, 0x0011D640);  // 001203D4 jmp 0x0011D640
}

// Nop_00120430 (00120430): an empty function (ret)
void Nop_00120430(X86Context& c) {
    return Ret(c);  // 00120430 ret
}

// Nop_00120440 (00120440): an empty function (ret)
void Nop_00120440(X86Context& c) {
    return Ret(c);  // 00120440 ret
}

// Nop_00120450 (00120450): an empty function (ret)
void Nop_00120450(X86Context& c) {
    return Ret(c);  // 00120450 ret
}

// Unwind_ReleaseStr_00120460 (00120460): an unwind funclet: releases the script string at esp+0x2C (tail jump to the release, 0x11D640)
void Unwind_ReleaseStr_00120460(X86Context& c) {
    c.ecx = c.esp + 0x2Cu;  // 00120460 lea ecx, [esp+0x2C]
    return Jump(c, 0x0011D640);  // 00120464 jmp 0x0011D640
}

// Nop_00120470 (00120470): an empty function (ret)
void Nop_00120470(X86Context& c) {
    return Ret(c);  // 00120470 ret
}

// Unwind_ReleaseStr_00120480 (00120480): an unwind funclet: releases the script string at esp+0x34 (tail jump to the release, 0x11D640)
void Unwind_ReleaseStr_00120480(X86Context& c) {
    c.ecx = c.esp + 0x34u;  // 00120480 lea ecx, [esp+0x34]
    return Jump(c, 0x0011D640);  // 00120484 jmp 0x0011D640
}

// Nop_00120490 (00120490): an empty function (ret)
void Nop_00120490(X86Context& c) {
    return Ret(c);  // 00120490 ret
}

// Flak_FillTypeParams (001204A0): fills a parameter struct from the 0x8CD4xx globals by type name ("flaktank" or "flakairlow")
void Flak_FillTypeParams(X86Context& c) {
    c.eax = R32(c.fs_base);  // 001204A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001204A6 push 0xFFFFFFFF
    Push(c, 0x36B18Cu);  // 001204A8 push 0x36B18C
    Push(c, c.eax);  // 001204AD push eax
    W32(c.fs_base, c.esp);  // 001204AE mov fs:[0x00000000], esp
    Push(c, c.esi);  // 001204B5 push esi
    c.eax = c.esp + 0x18u;  // 001204B6 lea eax, [esp+0x18]
    Push(c, 0x823544u);  // 001204BA push 0x823544
    Push(c, c.eax);  // 001204BF push eax
    W32(c.esp + 0x14u, 0x0u);  // 001204C0 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D7C0, 0x001204CD);  // 001204C8 call 0x0011D7C0
    c.esi = R32(c.esp + 0x24u);  // 001204CD mov esi, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 001204D1 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001204D6 jz 0x00120503
        c.ecx = R32(0x8CD470u);  // 001204D8 mov ecx, [0x008CD470]
        W32(c.esi, c.ecx);  // 001204DE mov [esi], ecx
        c.edx = R32(0x8CD488u);  // 001204E0 mov edx, [0x008CD488]
        W32(c.esi + 0x4u, c.edx);  // 001204E6 mov [esi+0x04], edx
        c.eax = R32(0x8CD434u);  // 001204E9 mov eax, [0x008CD434]
        W32(c.esi + 0x8u, c.eax);  // 001204EE mov [esi+0x08], eax
        c.ecx = R32(0x8CD458u);  // 001204F1 mov ecx, [0x008CD458]
        W32(c.esi + 0x14u, c.ecx);  // 001204F7 mov [esi+0x14], ecx
        c.edx = R32(0x8CD4A0u);  // 001204FA mov edx, [0x008CD4A0]
        W32(c.esi + 0x18u, c.edx);  // 00120500 mov [esi+0x18], edx
    }
    c.eax = c.esp + 0x18u;  // 00120503 lea eax, [esp+0x18]
    Push(c, 0x823538u);  // 00120507 push 0x823538
    Push(c, c.eax);  // 0012050C push eax
    CallAt(c, 0x0011D7C0, 0x00120512);  // 0012050D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00120512 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00120517 jz 0x0012052D
        c.ecx = R32(0x8CD428u);  // 00120519 mov ecx, [0x008CD428]
        W32(c.esi + 0x8u, c.ecx);  // 0012051F mov [esi+0x08], ecx
        c.edx = R32(0x8CD44Cu);  // 00120522 mov edx, [0x008CD44C]
        W32(c.esi + 0x14u, c.edx);  // 00120528 mov [esi+0x14], edx
        goto loc_00120557;  // 0012052B jmp 0x00120557
    }
    c.eax = R32(0x8CD464u);  // 0012052D mov eax, [0x008CD464]
    W32(c.esi, c.eax);  // 00120532 mov [esi], eax
    c.ecx = R32(0x8CD47Cu);  // 00120534 mov ecx, [0x008CD47C]
    W32(c.esi + 0x4u, c.ecx);  // 0012053A mov [esi+0x04], ecx
    c.edx = R32(0x8CD41Cu);  // 0012053D mov edx, [0x008CD41C]
    W32(c.esi + 0x8u, c.edx);  // 00120543 mov [esi+0x08], edx
    c.eax = R32(0x8CD440u);  // 00120546 mov eax, [0x008CD440]
    W32(c.esi + 0x14u, c.eax);  // 0012054B mov [esi+0x14], eax
    c.ecx = R32(0x8CD494u);  // 0012054E mov ecx, [0x008CD494]
    W32(c.esi + 0x18u, c.ecx);  // 00120554 mov [esi+0x18], ecx
loc_00120557:
    c.ecx = c.esp + 0x18u;  // 00120557 lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0012055B mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00120568);  // 00120563 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00120568 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0012056C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00120573 pop esi
    c.esp = c.esp + 0xCu;  // 00120574 add esp, 0x0C
    return Ret(c);  // 00120577 ret
}

// Ent_ShowOrHide (00120580): calls 0x9228B4 (flag set) or 0x9228B8 (clear) on the entity
void Ent_ShowOrHide(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8u)));  // 00120580 mov al, byte ptr [esp+0x08]
    if ((c.eax & 0xFF) != 0) {  // 00120586 jz 0x00120597
        c.eax = R32(c.esp + 0x4u);  // 00120588 mov eax, [esp+0x04]
        Push(c, c.eax);  // 0012058C push eax
        CallAt(c, R32(0x9228B4u), 0x00120593);  // 0012058D call [0x009228B4]
        c.esp = c.esp + 0x4u;  // 00120593 add esp, 0x04
        return Ret(c);  // 00120596 ret
    }
    c.ecx = R32(c.esp + 0x4u);  // 00120597 mov ecx, [esp+0x04]
    Push(c, c.ecx);  // 0012059B push ecx
    CallAt(c, R32(0x9228B8u), 0x001205A2);  // 0012059C call [0x009228B8]
    c.ecx = Pop(c);  // 001205A2 pop ecx
    return Ret(c);  // 001205A3 ret
}

// Nop_00120830 (00120830): an empty function (ret)
void Nop_00120830(X86Context& c) {
    return Ret(c);  // 00120830 ret
}

// Nop_00120840 (00120840): an empty function (ret)
void Nop_00120840(X86Context& c) {
    return Ret(c);  // 00120840 ret
}

// Nop_00120850 (00120850): an empty function (ret)
void Nop_00120850(X86Context& c) {
    return Ret(c);  // 00120850 ret
}

// Ent_DeleteOnSkill3 (00120B00): deletes the entity (0x922540) when g_gameskill equals "3"
void Ent_DeleteOnSkill3(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00120B00 push 0xFFFFFFFF
    Push(c, 0x36B1ECu);  // 00120B02 push 0x36B1EC
    c.eax = R32(c.fs_base);  // 00120B07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00120B0D push eax
    W32(c.fs_base, c.esp);  // 00120B0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00120B15 push ecx
    Push(c, c.ebx);  // 00120B16 push ebx
    c.eax = c.esp + 0x4u;  // 00120B17 lea eax, [esp+0x04]
    Push(c, 0x832FECu);  // 00120B1B push 0x832FEC
    Push(c, c.eax);  // 00120B20 push eax
    CallAt(c, 0x0011A6B0, 0x00120B26);  // 00120B21 call 0x0011A6B0
    Push(c, 0x8398E0u);  // 00120B26 push 0x8398E0
    Push(c, c.eax);  // 00120B2B push eax
    W32(c.esp + 0x20u, 0x0u);  // 00120B2C mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D7C0, 0x00120B39);  // 00120B34 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00120B39 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00120B3C lea ecx, [esp+0x04]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00120B40 mov bl, al
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00120B42 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00120B4F);  // 00120B4A call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 00120B51 pop ebx
    if (ua != 0) {  // 00120B52 jz 0x00120B62
        c.ecx = R32(c.esp + 0x14u);  // 00120B54 mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 00120B58 push ecx
        CallAt(c, R32(0x922540u), 0x00120B5F);  // 00120B59 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00120B5F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4u);  // 00120B62 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00120B66 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00120B6D add esp, 0x10
    return Ret(c);  // 00120B70 ret
}

// Nop_00120E40 (00120E40): an empty function (ret)
void Nop_00120E40(X86Context& c) {
    return Ret(c);  // 00120E40 ret
}

// Nop_00120E50 (00120E50): an empty function (ret)
void Nop_00120E50(X86Context& c) {
    return Ret(c);  // 00120E50 ret
}

// Nop_00120E60 (00120E60): an empty function (ret)
void Nop_00120E60(X86Context& c) {
    return Ret(c);  // 00120E60 ret
}

// Trigger_WaitThenRun (00120FB0): waits for "trigger" (0x11E750) then runs 0x1A7A00 on the script value from 0x192B20
void Trigger_WaitThenRun(X86Context& c) {
    Push(c, c.ecx);  // 00120FB0 push ecx
    Push(c, c.esi);  // 00120FB1 push esi
    c.esi = R32(c.esp + 0xCu);  // 00120FB2 mov esi, [esp+0x0C]
    Push(c, 0x83AA58u);  // 00120FB6 push 0x83AA58
    Push(c, c.ecx);  // 00120FBB push ecx
    c.eax = c.esp;  // 00120FBC mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00120FBE mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 00120FC2 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00120FC9);  // 00120FC4 call 0x0011E750
    c.esp = c.esp + 0x4u;  // 00120FC9 add esp, 0x04
    c.eax = c.esp;  // 00120FCC mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00120FCE mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00120FD2 mov [eax], esi
    CallAt(c, 0x00192B20, 0x00120FD9);  // 00120FD4 call 0x00192B20
    c.ecx = c.esp;  // 00120FD9 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00120FDB mov [esp+0x10], esp
    Push(c, c.eax);  // 00120FDF push eax
    CallAt(c, 0x0011D5E0, 0x00120FE5);  // 00120FE0 call 0x0011D5E0
    CallAt(c, 0x001A7A00, 0x00120FEA);  // 00120FE5 call 0x001A7A00
    c.esp = c.esp + 0x4u;  // 00120FEA add esp, 0x04
    c.esi = Pop(c);  // 00120FED pop esi
    c.ecx = Pop(c);  // 00120FEE pop ecx
    return Ret(c);  // 00120FEF ret
}

// Trigger_Wait (00120FF0): waits for "trigger" (0x11E750) on the entity
void Trigger_Wait(X86Context& c) {
    Push(c, 0x83AA58u);  // 00120FF0 push 0x83AA58
    Push(c, c.ecx);  // 00120FF5 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00120FF6 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 00120FFA mov eax, esp
    W32(c.eax, c.ecx);  // 00120FFC mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00121003);  // 00120FFE call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00121003 add esp, 0x08
    return Ret(c);  // 00121006 ret
}

// Nop_00121310 (00121310): an empty function (ret)
void Nop_00121310(X86Context& c) {
    return Ret(c);  // 00121310 ret
}

// Turret_FireIfAlive_121320 (00121320): if the entity's health (0x922B90) is above 0: fire (0x9228D4) and play sound 0x8CD4B8 (0x9225D8)
void Turret_FireIfAlive_121320(X86Context& c) {
    Push(c, c.esi);  // 00121320 push esi
    c.esi = R32(c.esp + 0x8u);  // 00121321 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00121325 push esi
    CallAt(c, R32(0x922B90u), 0x0012132C);  // 00121326 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 0012132C add esp, 0x04
    if (int32_t(c.eax) > 0) {  // 00121331 jle 0x0012135B
        Push(c, c.esi);  // 00121333 push esi
        CallAt(c, R32(0x9228D4u), 0x0012133A);  // 00121334 call [0x009228D4]
        c.eax = R32(0x8CD4B8u);  // 0012133A mov eax, [0x008CD4B8]
        Push(c, 0x1u);  // 0012133F push 0x01
        Push(c, 0x3F800000u);  // 00121341 push 0x3F800000
        Push(c, 0x3E4CCCCDu);  // 00121346 push 0x3E4CCCCD
        Push(c, 0x3F800000u);  // 0012134B push 0x3F800000
        Push(c, c.eax);  // 00121350 push eax
        Push(c, c.esi);  // 00121351 push esi
        CallAt(c, R32(0x9225D8u), 0x00121358);  // 00121352 call [0x009225D8]
        c.esp = c.esp + 0x1Cu;  // 00121358 add esp, 0x1C
    }
    c.esi = Pop(c);  // 0012135B pop esi
    return Ret(c);  // 0012135C ret
}

// Turret_FireIfAliveQuiet_1213C0 (001213C0): if the entity's health (0x922B90) is above 0: fire (0x9228D4)
void Turret_FireIfAliveQuiet_1213C0(X86Context& c) {
    Push(c, c.esi);  // 001213C0 push esi
    c.esi = R32(c.esp + 0x8u);  // 001213C1 mov esi, [esp+0x08]
    Push(c, c.esi);  // 001213C5 push esi
    CallAt(c, R32(0x922B90u), 0x001213CC);  // 001213C6 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 001213CC add esp, 0x04
    if (int32_t(c.eax) > 0) {  // 001213D1 jle 0x001213DD
        Push(c, c.esi);  // 001213D3 push esi
        CallAt(c, R32(0x9228D4u), 0x001213DA);  // 001213D4 call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 001213DA add esp, 0x04
    }
    c.esi = Pop(c);  // 001213DD pop esi
    return Ret(c);  // 001213DE ret
}

// Nop_00121520 (00121520): an empty function (ret)
void Nop_00121520(X86Context& c) {
    return Ret(c);  // 00121520 ret
}

// Nop_00121530 (00121530): an empty function (ret)
void Nop_00121530(X86Context& c) {
    return Ret(c);  // 00121530 ret
}

// ScrThunk_181CE0_001216C0 (001216C0): tail jump to 0x181CE0
void ScrThunk_181CE0_001216C0(X86Context& c) {
    return Jump(c, 0x00181CE0);  // 001216C0 jmp 0x00181CE0
}

// Stuka_Takeoff (001216D0): sets the "stuka" name, waits for "takeoff" (0x11E750) and plays sounds 0x8CD4D0 and 0x8CD4C4 (0x9225DC)
void Stuka_Takeoff(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001216D0 push 0xFFFFFFFF
    Push(c, 0x36B2E8u);  // 001216D2 push 0x36B2E8
    c.eax = R32(c.fs_base);  // 001216D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001216DD push eax
    W32(c.fs_base, c.esp);  // 001216DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001216E5 push ecx
    Push(c, c.esi);  // 001216E6 push esi
    Push(c, 0x7F4970u);  // 001216E7 push 0x7F4970
    c.ecx = c.esp + 0x8u;  // 001216EC lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x001216F5);  // 001216F0 call 0x0011EB50
    c.esi = R32(c.esp + 0x18u);  // 001216F5 mov esi, [esp+0x18]
    c.eax = c.esp + 0x4u;  // 001216F9 lea eax, [esp+0x04]
    Push(c, c.eax);  // 001216FD push eax
    Push(c, c.esi);  // 001216FE push esi
    W32(c.esp + 0x18u, 0x0u);  // 001216FF mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x9225F0u), 0x0012170D);  // 00121707 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0012170D add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00121710 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00121714 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00121721);  // 0012171C call 0x0011D640
    Push(c, 0x81DB48u);  // 00121721 push 0x81DB48
    Push(c, c.ecx);  // 00121726 push ecx
    c.eax = c.esp;  // 00121727 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00121729 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0012172D mov [eax], esi
    CallAt(c, 0x0011E750, 0x00121734);  // 0012172F call 0x0011E750
    c.ecx = R32(0x8CD4D0u);  // 00121734 mov ecx, [0x008CD4D0]
    Push(c, 0x0u);  // 0012173A push 0x00
    Push(c, 0x3F800000u);  // 0012173C push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 00121741 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 00121746 push 0x3F800000
    Push(c, c.ecx);  // 0012174B push ecx
    Push(c, c.esi);  // 0012174C push esi
    CallAt(c, R32(0x9225DCu), 0x00121753);  // 0012174D call [0x009225DC]
    c.edx = R32(0x8CD4C4u);  // 00121753 mov edx, [0x008CD4C4]
    Push(c, 0x0u);  // 00121759 push 0x00
    Push(c, 0x3F800000u);  // 0012175B push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 00121760 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 00121765 push 0x3F800000
    Push(c, c.edx);  // 0012176A push edx
    Push(c, c.esi);  // 0012176B push esi
    CallAt(c, R32(0x9225DCu), 0x00121772);  // 0012176C call [0x009225DC]
    c.ecx = R32(c.esp + 0x40u);  // 00121772 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x38u;  // 00121776 add esp, 0x38
    W32(c.fs_base, c.ecx);  // 00121779 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00121780 pop esi
    c.esp = c.esp + 0x10u;  // 00121781 add esp, 0x10
    return Ret(c);  // 00121784 ret
}

// Nop_00121790 (00121790): an empty function (ret)
void Nop_00121790(X86Context& c) {
    return Ret(c);  // 00121790 ret
}

// Nop_001217A0 (001217A0): an empty function (ret)
void Nop_001217A0(X86Context& c) {
    return Ret(c);  // 001217A0 ret
}

// ScrThunk_181CE0_00121930 (00121930): tail jump to 0x181CE0
void ScrThunk_181CE0_00121930(X86Context& c) {
    return Jump(c, 0x00181CE0);  // 00121930 jmp 0x00181CE0
}

// Nop_00121940 (00121940): an empty function (ret)
void Nop_00121940(X86Context& c) {
    return Ret(c);  // 00121940 ret
}

// Nop_00121950 (00121950): an empty function (ret)
void Nop_00121950(X86Context& c) {
    return Ret(c);  // 00121950 ret
}

// ScrThunk_181CE0_001219C0 (001219C0): tail jump to 0x181CE0
void ScrThunk_181CE0_001219C0(X86Context& c) {
    return Jump(c, 0x00181CE0);  // 001219C0 jmp 0x00181CE0
}

// Turret_FireIfAliveQuiet_1219D0 (001219D0): if the entity's health (0x922B90) is above 0: fire (0x9228D4)
void Turret_FireIfAliveQuiet_1219D0(X86Context& c) {
    Push(c, c.esi);  // 001219D0 push esi
    c.esi = R32(c.esp + 0x8u);  // 001219D1 mov esi, [esp+0x08]
    Push(c, c.esi);  // 001219D5 push esi
    CallAt(c, R32(0x922B90u), 0x001219DC);  // 001219D6 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 001219DC add esp, 0x04
    if (int32_t(c.eax) > 0) {  // 001219E1 jle 0x001219ED
        Push(c, c.esi);  // 001219E3 push esi
        CallAt(c, R32(0x9228D4u), 0x001219EA);  // 001219E4 call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 001219EA add esp, 0x04
    }
    c.esi = Pop(c);  // 001219ED pop esi
    return Ret(c);  // 001219EE ret
}

// Nop_001219F0 (001219F0): an empty function (ret)
void Nop_001219F0(X86Context& c) {
    return Ret(c);  // 001219F0 ret
}

// Vec_TraceDownOffset (00121B30): traces from the point raised by 0x83EB9C to the point lowered by 0x83ECC8 (0x922414) and returns the end
void Vec_TraceDownOffset(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00121B30 push 0xFFFFFFFF
    Push(c, 0x36B326u);  // 00121B32 push 0x36B326
    c.eax = R32(c.fs_base);  // 00121B37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00121B3D push eax
    W32(c.fs_base, c.esp);  // 00121B3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00121B45 sub esp, 0x30
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 00121B48 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB9Cu);  // 00121B4E addss xmm0, [0x0083EB9C]
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 00121B56 movss xmm1, dword ptr [esp+0x48]
    LoadSS(c, 2, R32(c.esp + 0x44u));  // 00121B5C movss xmm2, dword ptr [esp+0x44]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00121B62 movss [esp+0x08], xmm0
    c.edx = R32(c.esp + 0x8u);  // 00121B68 mov edx, [esp+0x08]
    W32(c.esp, c.xmm[2].u[0]);  // 00121B6C movss [esp], xmm2
    c.eax = R32(c.esp);  // 00121B71 mov eax, [esp]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 00121B74 movss [esp+0x04], xmm1
    c.ecx = R32(c.esp + 0x4u);  // 00121B7A mov ecx, [esp+0x04]
    Push(c, c.esi);  // 00121B7E push esi
    W32(c.esp + 0x50u, c.edx);  // 00121B7F mov [esp+0x50], edx
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 00121B83 movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ECC8u);  // 00121B89 subss xmm0, [0x0083ECC8]
    W32(c.esp + 0x4Cu, c.ecx);  // 00121B91 mov [esp+0x4C], ecx
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 00121B95 movss xmm1, dword ptr [esp+0x4C]
    c.esi = 0u;  // 00121B9B xor esi, esi
    W32(c.esp + 0x48u, c.eax);  // 00121B9D mov [esp+0x48], eax
    LoadSS(c, 2, R32(c.esp + 0x48u));  // 00121BA1 movss xmm2, dword ptr [esp+0x48]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00121BA7 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00121BAD movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 00121BB5 push esi
    c.ecx = c.esp + 0x34u;  // 00121BB6 lea ecx, [esp+0x34]
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 00121BBA movss [esp+0x08], xmm2
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00121BC0 movss [esp+0x0C], xmm1
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00121BC6 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00121BCC movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00121BD2 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.esi);  // 00121BD8 mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00121BDC movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00121BE2 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00121BE8 movss [esp+0x30], xmm0
    CallAt(c, 0x0011D5D0, 0x00121BF3);  // 00121BEE call 0x0011D5D0
    c.eax = R32(0x922E84u);  // 00121BF3 mov eax, [0x00922E84]
    Push(c, c.eax);  // 00121BF8 push eax
    Push(c, c.esi);  // 00121BF9 push esi
    c.ecx = c.esp + 0xCu;  // 00121BFA lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00121BFE push ecx
    c.edx = c.esp + 0x54u;  // 00121BFF lea edx, [esp+0x54]
    Push(c, c.edx);  // 00121C03 push edx
    c.eax = c.esp + 0x20u;  // 00121C04 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00121C08 push eax
    W32(c.esp + 0x50u, c.esi);  // 00121C09 mov [esp+0x50], esi
    CallAt(c, R32(0x922414u), 0x00121C13);  // 00121C0D call [0x00922414]
    c.esi = R32(c.esp + 0x58u);  // 00121C13 mov esi, [esp+0x58]
    c.edx = R32(c.esp + 0x28u);  // 00121C17 mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 00121C1B mov eax, [esp+0x2C]
    c.ecx = c.esi;  // 00121C1F mov ecx, esi
    W32(c.ecx, c.edx);  // 00121C21 mov [ecx], edx
    c.edx = R32(c.esp + 0x30u);  // 00121C23 mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 00121C27 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 00121C2A mov [ecx+0x08], edx
    c.esp = c.esp + 0x14u;  // 00121C2D add esp, 0x14
    c.ecx = c.esp + 0x30u;  // 00121C30 lea ecx, [esp+0x30]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 00121C34 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00121C41);  // 00121C3C call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 00121C41 mov ecx, [esp+0x34]
    c.eax = c.esi;  // 00121C45 mov eax, esi
    c.esi = Pop(c);  // 00121C47 pop esi
    W32(c.fs_base, c.ecx);  // 00121C48 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x3Cu;  // 00121C4F add esp, 0x3C
    return Ret(c);  // 00121C52 ret
}

// Nop_00121C60 (00121C60): an empty function (ret)
void Nop_00121C60(X86Context& c) {
    return Ret(c);  // 00121C60 ret
}

// Nop_00121C70 (00121C70): an empty function (ret)
void Nop_00121C70(X86Context& c) {
    return Ret(c);  // 00121C70 ret
}

// Nop_00121C80 (00121C80): an empty function (ret)
void Nop_00121C80(X86Context& c) {
    return Ret(c);  // 00121C80 ret
}

// Nop_00121C90 (00121C90): an empty function (ret)
void Nop_00121C90(X86Context& c) {
    return Ret(c);  // 00121C90 ret
}

// Nop_00121CA0 (00121CA0): an empty function (ret)
void Nop_00121CA0(X86Context& c) {
    return Ret(c);  // 00121CA0 ret
}

// Nop_00121CB0 (00121CB0): an empty function (ret)
void Nop_00121CB0(X86Context& c) {
    return Ret(c);  // 00121CB0 ret
}

// Nop_00121EC0 (00121EC0): an empty function (ret)
void Nop_00121EC0(X86Context& c) {
    return Ret(c);  // 00121EC0 ret
}

// Mine_DeathLine (00122040): sends "mine death" to the level (0x11D930), waits for 0x831F60 (0x11E750), then unless the level flag 0xF0 is set prints one of 42 random lines (0x92222C, 0x9222E4)
void Mine_DeathLine(X86Context& c) {
    c.eax = R32(0x922EE0u);  // 00122040 mov eax, [0x00922EE0]
    c.esp = c.esp - 0xA8u;  // 00122045 sub esp, 0xA8
    if (c.eax != 0) {  // 0012204D jz 0x00122054
        c.ecx = c.eax + 0x4u;  // 0012204F lea ecx, [eax+0x04]
        goto loc_00122056;  // 00122052 jmp 0x00122056
    }
    c.ecx = 0u;  // 00122054 xor ecx, ecx
loc_00122056:
    Push(c, 0x8242E4u);  // 00122056 push 0x8242E4
    Push(c, c.ecx);  // 0012205B push ecx
    c.ecx = R32(c.ecx);  // 0012205C mov ecx, [ecx]
    c.eax = c.esp;  // 0012205E mov eax, esp
    W32(c.eax, c.ecx);  // 00122060 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x00122067);  // 00122062 call 0x0011D930
    c.edx = R32(0x922EE0u);  // 00122067 mov edx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0012206D add esp, 0x08
    Push(c, 0x831F60u);  // 00122070 push 0x831F60
    Push(c, c.ecx);  // 00122075 push ecx
    c.ecx = R32(c.edx + 0x7F8u);  // 00122076 mov ecx, [edx+0x7F8]
    c.eax = c.esp;  // 0012207C mov eax, esp
    W32(c.eax, c.ecx);  // 0012207E mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00122085);  // 00122080 call 0x0011E750
    c.edx = R32(0x922EE0u);  // 00122085 mov edx, [0x00922EE0]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0xF0u)));  // 0012208B mov al, byte ptr [edx+0xF0]
    c.esp = c.esp + 0x8u;  // 00122091 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 00122096 jnz 0x00122228
        Push(c, 0x2Au);  // 0012209C push 0x2A
        W32(c.esp + 0x4u, 0x8242C4u);  // 0012209E mov dword ptr [esp+0x04], 0x8242C4
        W32(c.esp + 0x8u, 0x8242A0u);  // 001220A6 mov dword ptr [esp+0x08], 0x8242A0
        W32(c.esp + 0xCu, 0x824280u);  // 001220AE mov dword ptr [esp+0x0C], 0x824280
        W32(c.esp + 0x10u, 0x82425Cu);  // 001220B6 mov dword ptr [esp+0x10], 0x82425C
        W32(c.esp + 0x14u, 0x824234u);  // 001220BE mov dword ptr [esp+0x14], 0x824234
        W32(c.esp + 0x18u, 0x824214u);  // 001220C6 mov dword ptr [esp+0x18], 0x824214
        W32(c.esp + 0x1Cu, 0x8241F0u);  // 001220CE mov dword ptr [esp+0x1C], 0x8241F0
        W32(c.esp + 0x20u, 0x8241CCu);  // 001220D6 mov dword ptr [esp+0x20], 0x8241CC
        W32(c.esp + 0x24u, 0x8241ACu);  // 001220DE mov dword ptr [esp+0x24], 0x8241AC
        W32(c.esp + 0x28u, 0x82418Cu);  // 001220E6 mov dword ptr [esp+0x28], 0x82418C
        W32(c.esp + 0x2Cu, 0x824168u);  // 001220EE mov dword ptr [esp+0x2C], 0x824168
        W32(c.esp + 0x30u, 0x824148u);  // 001220F6 mov dword ptr [esp+0x30], 0x824148
        W32(c.esp + 0x34u, 0x824124u);  // 001220FE mov dword ptr [esp+0x34], 0x824124
        W32(c.esp + 0x38u, 0x824100u);  // 00122106 mov dword ptr [esp+0x38], 0x824100
        W32(c.esp + 0x3Cu, 0x8240E0u);  // 0012210E mov dword ptr [esp+0x3C], 0x8240E0
        W32(c.esp + 0x40u, 0x8240B8u);  // 00122116 mov dword ptr [esp+0x40], 0x8240B8
        W32(c.esp + 0x44u, 0x824094u);  // 0012211E mov dword ptr [esp+0x44], 0x824094
        W32(c.esp + 0x48u, 0x824074u);  // 00122126 mov dword ptr [esp+0x48], 0x824074
        W32(c.esp + 0x4Cu, 0x824050u);  // 0012212E mov dword ptr [esp+0x4C], 0x824050
        W32(c.esp + 0x50u, 0x824030u);  // 00122136 mov dword ptr [esp+0x50], 0x824030
        W32(c.esp + 0x54u, 0x824010u);  // 0012213E mov dword ptr [esp+0x54], 0x824010
        W32(c.esp + 0x58u, 0x823FECu);  // 00122146 mov dword ptr [esp+0x58], 0x823FEC
        W32(c.esp + 0x5Cu, 0x823FC8u);  // 0012214E mov dword ptr [esp+0x5C], 0x823FC8
        W32(c.esp + 0x60u, 0x823FA4u);  // 00122156 mov dword ptr [esp+0x60], 0x823FA4
        W32(c.esp + 0x64u, 0x823F80u);  // 0012215E mov dword ptr [esp+0x64], 0x823F80
        W32(c.esp + 0x68u, 0x823F5Cu);  // 00122166 mov dword ptr [esp+0x68], 0x823F5C
        W32(c.esp + 0x6Cu, 0x823F3Cu);  // 0012216E mov dword ptr [esp+0x6C], 0x823F3C
        W32(c.esp + 0x70u, 0x823F1Cu);  // 00122176 mov dword ptr [esp+0x70], 0x823F1C
        W32(c.esp + 0x74u, 0x823EF8u);  // 0012217E mov dword ptr [esp+0x74], 0x823EF8
        W32(c.esp + 0x78u, 0x823ED4u);  // 00122186 mov dword ptr [esp+0x78], 0x823ED4
        W32(c.esp + 0x7Cu, 0x823EB4u);  // 0012218E mov dword ptr [esp+0x7C], 0x823EB4
        W32(c.esp + 0x80u, 0x823E8Cu);  // 00122196 mov dword ptr [esp+0x80], 0x823E8C
        W32(c.esp + 0x84u, 0x823E68u);  // 001221A1 mov dword ptr [esp+0x84], 0x823E68
        W32(c.esp + 0x88u, 0x823E44u);  // 001221AC mov dword ptr [esp+0x88], 0x823E44
        W32(c.esp + 0x8Cu, 0x823E20u);  // 001221B7 mov dword ptr [esp+0x8C], 0x823E20
        W32(c.esp + 0x90u, 0x823E00u);  // 001221C2 mov dword ptr [esp+0x90], 0x823E00
        W32(c.esp + 0x94u, 0x823DDCu);  // 001221CD mov dword ptr [esp+0x94], 0x823DDC
        W32(c.esp + 0x98u, 0x823DB8u);  // 001221D8 mov dword ptr [esp+0x98], 0x823DB8
        W32(c.esp + 0x9Cu, 0x823D94u);  // 001221E3 mov dword ptr [esp+0x9C], 0x823D94
        W32(c.esp + 0xA0u, 0x823D70u);  // 001221EE mov dword ptr [esp+0xA0], 0x823D70
        W32(c.esp + 0xA4u, 0x823D50u);  // 001221F9 mov dword ptr [esp+0xA4], 0x823D50
        W32(c.esp + 0xA8u, 0x823D28u);  // 00122204 mov dword ptr [esp+0xA8], 0x823D28
        CallAt(c, R32(0x92222Cu), 0x00122215);  // 0012220F call [0x0092222C]
        c.eax = R32(c.esp + c.eax * 4 + 0x4u);  // 00122215 mov eax, [esp+eax*4+0x04]
        Push(c, c.eax);  // 00122219 push eax
        Push(c, 0x823D18u);  // 0012221A push 0x823D18
        CallAt(c, R32(0x9222E4u), 0x00122225);  // 0012221F call [0x009222E4]
        c.esp = c.esp + 0xCu;  // 00122225 add esp, 0x0C
    }
    c.esp = c.esp + 0xA8u;  // 00122228 add esp, 0xA8
    return Ret(c);  // 0012222E ret
}

// Nop_00122230 (00122230): an empty function (ret)
void Nop_00122230(X86Context& c) {
    return Ret(c);  // 00122230 ret
}

// Nop_00122430 (00122430): an empty function (ret)
void Nop_00122430(X86Context& c) {
    return Ret(c);  // 00122430 ret
}

// Ent_NotifyExplode (00122440): sends "explode" to the entity (0x9221A4)
void Ent_NotifyExplode(X86Context& c) {
    Push(c, c.ecx);  // 00122440 push ecx
    c.eax = c.esp;  // 00122441 lea eax, [esp]
    Push(c, 0x824310u);  // 00122444 push 0x824310
    Push(c, c.eax);  // 00122449 push eax
    CallAt(c, 0x0011D890, 0x0012244F);  // 0012244A call 0x0011D890
    c.ecx = R32(c.eax);  // 0012244F mov ecx, [eax]
    c.edx = R32(c.esp + 0x10u);  // 00122451 mov edx, [esp+0x10]
    Push(c, c.ecx);  // 00122455 push ecx
    Push(c, c.edx);  // 00122456 push edx
    CallAt(c, R32(0x9221A4u), 0x0012245D);  // 00122457 call [0x009221A4]
    c.esp = c.esp + 0x14u;  // 0012245D add esp, 0x14
    return Ret(c);  // 00122460 ret
}

// Ent_EndSequence (001225B0): sets health 1 (0x922B94), waits for 0x831F60 (0x11E750) and sends "end_sequence"
void Ent_EndSequence(X86Context& c) {
    Push(c, c.esi);  // 001225B0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001225B1 mov esi, [esp+0x0C]
    Push(c, 0x1u);  // 001225B5 push 0x01
    Push(c, c.esi);  // 001225B7 push esi
    CallAt(c, R32(0x922B94u), 0x001225BE);  // 001225B8 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 001225BE add esp, 0x08
    Push(c, 0x831F60u);  // 001225C1 push 0x831F60
    Push(c, c.ecx);  // 001225C6 push ecx
    c.eax = c.esp;  // 001225C7 mov eax, esp
    W32(c.eax, c.esi);  // 001225C9 mov [eax], esi
    CallAt(c, 0x0011E750, 0x001225D0);  // 001225CB call 0x0011E750
    c.eax = c.esp + 0x14u;  // 001225D0 lea eax, [esp+0x14]
    Push(c, 0x824364u);  // 001225D4 push 0x824364
    Push(c, c.eax);  // 001225D9 push eax
    CallAt(c, 0x0011D890, 0x001225DF);  // 001225DA call 0x0011D890
    c.ecx = R32(c.eax);  // 001225DF mov ecx, [eax]
    c.edx = R32(c.esp + 0x18u);  // 001225E1 mov edx, [esp+0x18]
    Push(c, c.ecx);  // 001225E5 push ecx
    Push(c, c.edx);  // 001225E6 push edx
    CallAt(c, R32(0x9221A4u), 0x001225ED);  // 001225E7 call [0x009221A4]
    c.esp = c.esp + 0x18u;  // 001225ED add esp, 0x18
    c.esi = Pop(c);  // 001225F0 pop esi
    return Ret(c);  // 001225F1 ret
}

// Flakpanzer_LoopFastOn (00122A20): sends "flakpanzer_loopoff" then "flakpanzer_loop_faston" to the entity
void Flakpanzer_LoopFastOn(X86Context& c) {
    Push(c, c.ecx);  // 00122A20 push ecx
    Push(c, c.esi);  // 00122A21 push esi
    c.eax = c.esp + 0x4u;  // 00122A22 lea eax, [esp+0x04]
    Push(c, 0x824330u);  // 00122A26 push 0x824330
    Push(c, c.eax);  // 00122A2B push eax
    CallAt(c, 0x0011D890, 0x00122A31);  // 00122A2C call 0x0011D890
    c.ecx = R32(c.eax);  // 00122A31 mov ecx, [eax]
    c.esi = R32(c.esp + 0x14u);  // 00122A33 mov esi, [esp+0x14]
    Push(c, c.ecx);  // 00122A37 push ecx
    Push(c, c.esi);  // 00122A38 push esi
    CallAt(c, R32(0x9221A4u), 0x00122A3F);  // 00122A39 call [0x009221A4]
    c.edx = c.esp + 0x14u;  // 00122A3F lea edx, [esp+0x14]
    Push(c, 0x824390u);  // 00122A43 push 0x824390
    Push(c, c.edx);  // 00122A48 push edx
    CallAt(c, 0x0011D890, 0x00122A4E);  // 00122A49 call 0x0011D890
    c.eax = R32(c.eax);  // 00122A4E mov eax, [eax]
    Push(c, c.eax);  // 00122A50 push eax
    Push(c, c.esi);  // 00122A51 push esi
    CallAt(c, R32(0x9221A4u), 0x00122A58);  // 00122A52 call [0x009221A4]
    c.esp = c.esp + 0x20u;  // 00122A58 add esp, 0x20
    c.esi = Pop(c);  // 00122A5B pop esi
    c.ecx = Pop(c);  // 00122A5C pop ecx
    return Ret(c);  // 00122A5D ret
}

// Ent_RestoreHealthOnDamage (00122A60): while health (0x922B90) is above 0: wait for "damage" and restore the saved health (0x922B94)
void Ent_RestoreHealthOnDamage(X86Context& c) {
    Push(c, c.esi);  // 00122A60 push esi
    c.esi = R32(c.esp + 0x8u);  // 00122A61 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00122A65 push edi
    Push(c, c.esi);  // 00122A66 push esi
    CallAt(c, R32(0x922B90u), 0x00122A6D);  // 00122A67 call [0x00922B90]
    Push(c, c.esi);  // 00122A6D push esi
    c.edi = c.eax;  // 00122A6E mov edi, eax
    CallAt(c, R32(0x922B90u), 0x00122A76);  // 00122A70 call [0x00922B90]
    c.ecx = 0u;  // 00122A76 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 00122A78 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00122A7D setnle cl
    c.eax = c.ecx;  // 00122A80 mov eax, ecx
    if (c.eax == 0) goto loc_00122ABC;  // 00122A84 jz 0x00122ABC
loc_00122A86:
    Push(c, 0x836254u);  // 00122A86 push 0x836254
    Push(c, c.ecx);  // 00122A8B push ecx
    c.eax = c.esp;  // 00122A8C mov eax, esp
    W32(c.eax, c.esi);  // 00122A8E mov [eax], esi
    CallAt(c, 0x0011E750, 0x00122A95);  // 00122A90 call 0x0011E750
    Push(c, c.esi);  // 00122A95 push esi
    CallAt(c, R32(0x922B90u), 0x00122A9C);  // 00122A96 call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 00122A9C add esp, 0x0C
    if (int32_t(c.eax) > 0) {  // 00122AA1 jle 0x00122AAE
        Push(c, c.edi);  // 00122AA3 push edi
        Push(c, c.esi);  // 00122AA4 push esi
        CallAt(c, R32(0x922B94u), 0x00122AAB);  // 00122AA5 call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 00122AAB add esp, 0x08
    }
    Push(c, c.esi);  // 00122AAE push esi
    CallAt(c, R32(0x922B90u), 0x00122AB5);  // 00122AAF call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 00122AB5 add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_00122A86;  // 00122ABA jnle 0x00122A86
loc_00122ABC:
    c.edi = Pop(c);  // 00122ABC pop edi
    c.esi = Pop(c);  // 00122ABD pop esi
    return Ret(c);  // 00122ABE ret
}

// Nop_00122AC0 (00122AC0): an empty function (ret)
void Nop_00122AC0(X86Context& c) {
    return Ret(c);  // 00122AC0 ret
}

// Turret_FireIfAliveQuiet_122AD0 (00122AD0): if the entity's health (0x922B90) is above 0: fire (0x9228D4)
void Turret_FireIfAliveQuiet_122AD0(X86Context& c) {
    Push(c, c.esi);  // 00122AD0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00122AD1 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00122AD5 push esi
    CallAt(c, R32(0x922B90u), 0x00122ADC);  // 00122AD6 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 00122ADC add esp, 0x04
    if (int32_t(c.eax) > 0) {  // 00122AE1 jle 0x00122AED
        Push(c, c.esi);  // 00122AE3 push esi
        CallAt(c, R32(0x9228D4u), 0x00122AEA);  // 00122AE4 call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 00122AEA add esp, 0x04
    }
    c.esi = Pop(c);  // 00122AED pop esi
    return Ret(c);  // 00122AEE ret
}

// Ent_Delete_122CF0 (00122CF0): a tail jump to the entity delete (0x922540)
void Ent_Delete_122CF0(X86Context& c) {
    return Jump(c, R32(0x922540u));  // 00122CF0 jmp [0x00922540]
}

// Nop_00122D00 (00122D00): an empty function (ret)
void Nop_00122D00(X86Context& c) {
    return Ret(c);  // 00122D00 ret
}

// Turret_FireIfAlive_122D10 (00122D10): if the entity's health (0x922B90) is above 0: fire (0x9228D4) and play sound 0x8CD4B8 (0x9225D8)
void Turret_FireIfAlive_122D10(X86Context& c) {
    Push(c, c.esi);  // 00122D10 push esi
    c.esi = R32(c.esp + 0x8u);  // 00122D11 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00122D15 push esi
    CallAt(c, R32(0x922B90u), 0x00122D1C);  // 00122D16 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 00122D1C add esp, 0x04
    if (int32_t(c.eax) > 0) {  // 00122D21 jle 0x00122D4B
        Push(c, c.esi);  // 00122D23 push esi
        CallAt(c, R32(0x9228D4u), 0x00122D2A);  // 00122D24 call [0x009228D4]
        c.eax = R32(0x8CD4B8u);  // 00122D2A mov eax, [0x008CD4B8]
        Push(c, 0x1u);  // 00122D2F push 0x01
        Push(c, 0x3F800000u);  // 00122D31 push 0x3F800000
        Push(c, 0x3E4CCCCDu);  // 00122D36 push 0x3E4CCCCD
        Push(c, 0x3F800000u);  // 00122D3B push 0x3F800000
        Push(c, c.eax);  // 00122D40 push eax
        Push(c, c.esi);  // 00122D41 push esi
        CallAt(c, R32(0x9225D8u), 0x00122D48);  // 00122D42 call [0x009225D8]
        c.esp = c.esp + 0x1Cu;  // 00122D48 add esp, 0x1C
    }
    c.esi = Pop(c);  // 00122D4B pop esi
    return Ret(c);  // 00122D4C ret
}

// Nop_00122DB0 (00122DB0): an empty function (ret)
void Nop_00122DB0(X86Context& c) {
    return Ret(c);  // 00122DB0 ret
}

// ScrThunk_181CE0_00122F40 (00122F40): tail jump to 0x181CE0
void ScrThunk_181CE0_00122F40(X86Context& c) {
    return Jump(c, 0x00181CE0);  // 00122F40 jmp 0x00181CE0
}

// Vec_MakeY (001233F0): builds the vector (0, y, 0)
void Vec_MakeY(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 001233F0 sub esp, 0x0C
    c.xmm[0] = X86Xmm{};  // 001233F3 xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x10u);  // 001233F6 mov eax, [esp+0x10]
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 001233FA movss xmm1, dword ptr [esp+0x18]
    W32(c.esp, c.xmm[0].u[0]);  // 00123400 movss [esp], xmm0
    c.edx = R32(c.esp);  // 00123405 mov edx, [esp]
    c.ecx = c.eax;  // 00123408 mov ecx, eax
    W32(c.ecx, c.edx);  // 0012340A mov [ecx], edx
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 0012340C movss [esp+0x04], xmm1
    c.edx = R32(c.esp + 0x4u);  // 00123412 mov edx, [esp+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 00123416 mov [ecx+0x04], edx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00123419 movss [esp+0x08], xmm0
    c.edx = R32(c.esp + 0x8u);  // 0012341F mov edx, [esp+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 00123423 mov [ecx+0x08], edx
    c.esp = c.esp + 0xCu;  // 00123426 add esp, 0x0C
    return Ret(c);  // 00123429 ret
}

// Vec_MakeXY (00123430): builds the vector (x, y, 0)
void Vec_MakeXY(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00123430 sub esp, 0x0C
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00123433 movss xmm0, dword ptr [esp+0x14]
    c.eax = R32(c.esp + 0x10u);  // 00123439 mov eax, [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 0012343D movss [esp], xmm0
    c.edx = R32(c.esp);  // 00123442 mov edx, [esp]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00123445 movss xmm0, dword ptr [esp+0x18]
    c.ecx = c.eax;  // 0012344B mov ecx, eax
    W32(c.ecx, c.edx);  // 0012344D mov [ecx], edx
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0012344F movss [esp+0x04], xmm0
    c.edx = R32(c.esp + 0x4u);  // 00123455 mov edx, [esp+0x04]
    c.xmm[0] = X86Xmm{};  // 00123459 xorps xmm0, xmm0
    W32(c.ecx + 0x4u, c.edx);  // 0012345C mov [ecx+0x04], edx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0012345F movss [esp+0x08], xmm0
    c.edx = R32(c.esp + 0x8u);  // 00123465 mov edx, [esp+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 00123469 mov [ecx+0x08], edx
    c.esp = c.esp + 0xCu;  // 0012346C add esp, 0x0C
    return Ret(c);  // 0012346F ret
}

// Nop_00123660 (00123660): an empty function (ret)
void Nop_00123660(X86Context& c) {
    return Ret(c);  // 00123660 ret
}

// Turret_FireIfAliveQuiet_123BE0 (00123BE0): if the entity's health (0x922B90) is above 0: fire (0x9228D4)
void Turret_FireIfAliveQuiet_123BE0(X86Context& c) {
    Push(c, c.esi);  // 00123BE0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00123BE1 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00123BE5 push esi
    CallAt(c, R32(0x922B90u), 0x00123BEC);  // 00123BE6 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 00123BEC add esp, 0x04
    if (int32_t(c.eax) > 0) {  // 00123BF1 jle 0x00123BFD
        Push(c, c.esi);  // 00123BF3 push esi
        CallAt(c, R32(0x9228D4u), 0x00123BFA);  // 00123BF4 call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 00123BFA add esp, 0x04
    }
    c.esi = Pop(c);  // 00123BFD pop esi
    return Ret(c);  // 00123BFE ret
}

// Nop_00123D60 (00123D60): an empty function (ret)
void Nop_00123D60(X86Context& c) {
    return Ret(c);  // 00123D60 ret
}

// Ent_MoveAndRandomRotate (00123F00): moves the entity (0x922794) and rotates it (0x9227B0) one way or the other by a random roll
void Ent_MoveAndRandomRotate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00123F00 push 0xFFFFFFFF
    Push(c, 0x36B4A6u);  // 00123F02 push 0x36B4A6
    c.eax = R32(c.fs_base);  // 00123F07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00123F0D push eax
    W32(c.fs_base, c.esp);  // 00123F0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00123F15 push ecx
    Push(c, c.esi);  // 00123F16 push esi
    Push(c, c.ecx);  // 00123F17 push ecx
    c.eax = c.esp + 0x2Cu;  // 00123F18 lea eax, [esp+0x2C]
    c.ecx = c.esp;  // 00123F1C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00123F1E mov [esp+0x08], esp
    Push(c, c.eax);  // 00123F22 push eax
    W32(c.esp + 0x18u, 0x0u);  // 00123F23 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x00123F30);  // 00123F2B call 0x0011D5E0
    c.esi = R32(c.esp + 0x1Cu);  // 00123F30 mov esi, [esp+0x1C]
    Push(c, c.esi);  // 00123F34 push esi
    CallAt(c, R32(0x922B54u), 0x00123F3B);  // 00123F35 call [0x00922B54]
    Push(c, 0x0u);  // 00123F3B push 0x00
    Push(c, 0x3E4CCCCDu);  // 00123F3D push 0x3E4CCCCD
    Push(c, 0x3E4CCCCDu);  // 00123F42 push 0x3E4CCCCD
    c.ecx = c.esp + 0x30u;  // 00123F47 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00123F4B push ecx
    Push(c, c.esi);  // 00123F4C push esi
    CallAt(c, R32(0x922794u), 0x00123F53);  // 00123F4D call [0x00922794]
    Push(c, 0x41F00000u);  // 00123F53 push 0x41F00000
    CallAt(c, R32(0x922230u), 0x00123F5E);  // 00123F58 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EF10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 00123F5E fsub [0x0083EF10]
    Push(c, 0xAu);  // 00123F64 push 0x0A
    FstpF(c, c.esp + 0x28u);  // 00123F66 fstp [esp+0x28]
    CallAt(c, R32(0x92222Cu), 0x00123F70);  // 00123F6A call [0x0092222C]
    c.esp = c.esp + 0x24u;  // 00123F70 add esp, 0x24
    ua = c.eax; ub = 0x5u;
    Push(c, 0x0u);  // 00123F76 push 0x00
    Push(c, 0x3E4CCCCDu);  // 00123F78 push 0x3E4CCCCD
    Push(c, 0x3E4CCCCDu);  // 00123F7D push 0x3E4CCCCD
    if (int32_t(ua) < int32_t(ub)) {  // 00123F82 jnl 0x00123F8B
        c.edx = R32(c.esp + 0x10u);  // 00123F84 mov edx, [esp+0x10]
        Push(c, c.edx);  // 00123F88 push edx
        goto loc_00123F90;  // 00123F89 jmp 0x00123F90
    }
    c.eax = R32(c.esp + 0x10u);  // 00123F8B mov eax, [esp+0x10]
    Push(c, c.eax);  // 00123F8F push eax
loc_00123F90:
    Push(c, c.esi);  // 00123F90 push esi
    CallAt(c, R32(0x9227B0u), 0x00123F97);  // 00123F91 call [0x009227B0]
    c.esp = c.esp + 0x14u;  // 00123F97 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 00123F9A lea ecx, [esp+0x28]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00123F9E mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00123FAB);  // 00123FA6 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00123FAB mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00123FAF mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00123FB6 pop esi
    c.esp = c.esp + 0x10u;  // 00123FB7 add esp, 0x10
    return Ret(c);  // 00123FBA ret
}

// TankGlobals_GetSet (00124720): gets or sets one of the globals 0x8CD3F8, 0x8CD404, 0x8CD410 by key
void TankGlobals_GetSet(X86Context& c) {
    if (c.ecx != 0x9E6EF88Cu) {  // 00124726 jz 0x00124771
        if (c.ecx != 0x9E6EF88Du) {  // 0012472E jz 0x00124756
            if (c.ecx != 0x9E6EF88Eu) {  // 00124736 jz 0x0012473B
                c.eax = 0u;  // 00124738 xor eax, eax
                return Ret(c);  // 0012473A ret
            }
            if (c.eax != 0) {  // 0012473D jz 0x0012474D
                c.ecx = R32(0x8CD3F8u);  // 0012473F mov ecx, [0x008CD3F8]
                W32(c.eax, c.ecx);  // 00124745 mov [eax], ecx
                c.eax = R32(0x8CD3F8u);  // 00124747 mov eax, [0x008CD3F8]
                return Ret(c);  // 0012474C ret
            }
            W32(0x8CD3F8u, c.edx);  // 0012474D mov [0x008CD3F8], edx
            c.eax = c.edx;  // 00124753 mov eax, edx
            return Ret(c);  // 00124755 ret
        }
        if (c.eax != 0) {  // 00124758 jz 0x00124768
            c.edx = R32(0x8CD404u);  // 0012475A mov edx, [0x008CD404]
            W32(c.eax, c.edx);  // 00124760 mov [eax], edx
            c.eax = R32(0x8CD404u);  // 00124762 mov eax, [0x008CD404]
            return Ret(c);  // 00124767 ret
        }
        W32(0x8CD404u, c.edx);  // 00124768 mov [0x008CD404], edx
        c.eax = c.edx;  // 0012476E mov eax, edx
        return Ret(c);  // 00124770 ret
    }
    if (c.eax != 0) {  // 00124773 jz 0x00124783
        c.ecx = R32(0x8CD410u);  // 00124775 mov ecx, [0x008CD410]
        W32(c.eax, c.ecx);  // 0012477B mov [eax], ecx
        c.eax = R32(0x8CD410u);  // 0012477D mov eax, [0x008CD410]
        return Ret(c);  // 00124782 ret
    }
    W32(0x8CD410u, c.edx);  // 00124783 mov [0x008CD410], edx
    c.eax = c.edx;  // 00124789 mov eax, edx
    return Ret(c);  // 0012478B ret
}

// TankGlobals_GetSet2 (00124A00): gets or sets the global 0x8CD4DC by key
void TankGlobals_GetSet2(X86Context& c) {
    if (c.ecx != 0xC74DE616u) {  // 00124A06 jz 0x00124A0B
        c.eax = 0u;  // 00124A08 xor eax, eax
        return Ret(c);  // 00124A0A ret
    }
    if (c.eax != 0) {  // 00124A0D jz 0x00124A1D
        c.ecx = R32(0x8CD4DCu);  // 00124A0F mov ecx, [0x008CD4DC]
        W32(c.eax, c.ecx);  // 00124A15 mov [eax], ecx
        c.eax = R32(0x8CD4DCu);  // 00124A17 mov eax, [0x008CD4DC]
        return Ret(c);  // 00124A1C ret
    }
    W32(0x8CD4DCu, c.edx);  // 00124A1D mov [0x008CD4DC], edx
    c.eax = c.edx;  // 00124A23 mov eax, edx
    return Ret(c);  // 00124A25 ret
}

// Ent_SpawnTimed (00124CF0): calls 0x1A0940 with model 0x6279A34 and the given time (10000 when none)
void Ent_SpawnTimed(X86Context& c) {
    c.ecx = R32(c.esp + 0xCu);  // 00124CF0 mov ecx, [esp+0x0C]
    if (c.ecx == R32(0x922EC0u)) {  // 00124CFA jnz 0x00124D01
        c.ecx = 0x2710u;  // 00124CFC mov ecx, 0x2710
    }
    c.edx = R32(c.esp + 0x4u);  // 00124D01 mov edx, [esp+0x04]
    Push(c, c.ecx);  // 00124D05 push ecx
    c.eax = c.esp;  // 00124D06 mov eax, esp
    W32(c.eax, 0x0u);  // 00124D08 mov dword ptr [eax], 0x00
    Push(c, c.ecx);  // 00124D0E push ecx
    c.eax = c.esp;  // 00124D0F mov eax, esp
    W32(c.eax, 0x0u);  // 00124D11 mov dword ptr [eax], 0x00
    c.eax = 0x6279A34u;  // 00124D17 mov eax, 0x6279A34
    Push(c, c.eax);  // 00124D1C push eax
    Push(c, c.ecx);  // 00124D1D push ecx
    c.eax = c.esp;  // 00124D1E mov eax, esp
    Push(c, c.ecx);  // 00124D20 push ecx
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00124D21 cvtsi2ss xmm0, ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00124D25 mov ecx, [esp+0x1C]
    W32(c.eax, c.xmm[0].u[0]);  // 00124D29 movss [eax], xmm0
    c.eax = c.esp;  // 00124D2D mov eax, esp
    W32(c.eax, c.ecx);  // 00124D2F mov [eax], ecx
    Push(c, c.ecx);  // 00124D31 push ecx
    c.eax = c.esp;  // 00124D32 mov eax, esp
    W32(c.eax, c.edx);  // 00124D34 mov [eax], edx
    CallAt(c, 0x001A0940, 0x00124D3B);  // 00124D36 call 0x001A0940
    c.esp = c.esp + 0x18u;  // 00124D3B add esp, 0x18
    return Ret(c);  // 00124D3E ret
}

// Vec_TraceDownOffset2 (00124F70): traces from the point offset by 0x83EEAC and 0x83EBEC (0x922414) and returns the end
void Vec_TraceDownOffset2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00124F70 push 0xFFFFFFFF
    Push(c, 0x36B4B8u);  // 00124F72 push 0x36B4B8
    c.eax = R32(c.fs_base);  // 00124F77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00124F7D push eax
    W32(c.fs_base, c.esp);  // 00124F7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00124F85 sub esp, 0x30
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 00124F88 movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EEACu);  // 00124F8E addss xmm0, [0x0083EEAC]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBECu);  // 00124F96 subss xmm0, [0x0083EBEC]
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 00124F9E movss xmm1, dword ptr [esp+0x4C]
    LoadSS(c, 2, R32(c.esp + 0x48u));  // 00124FA4 movss xmm2, dword ptr [esp+0x48]
    Push(c, c.esi);  // 00124FAA push esi
    c.esi = 0u;  // 00124FAB xor esi, esi
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00124FAD movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00124FB3 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 00124FBB push esi
    c.ecx = c.esp + 0x34u;  // 00124FBC lea ecx, [esp+0x34]
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 00124FC0 movss [esp+0x08], xmm2
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00124FC6 movss [esp+0x0C], xmm1
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00124FCC movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00124FD2 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00124FD8 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.esi);  // 00124FDE mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00124FE2 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00124FE8 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00124FEE movss [esp+0x30], xmm0
    CallAt(c, 0x0011D5D0, 0x00124FF9);  // 00124FF4 call 0x0011D5D0
    c.eax = R32(c.esp + 0x48u);  // 00124FF9 mov eax, [esp+0x48]
    Push(c, c.eax);  // 00124FFD push eax
    Push(c, c.esi);  // 00124FFE push esi
    c.ecx = c.esp + 0xCu;  // 00124FFF lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00125003 push ecx
    c.edx = c.esp + 0x58u;  // 00125004 lea edx, [esp+0x58]
    Push(c, c.edx);  // 00125008 push edx
    c.eax = c.esp + 0x20u;  // 00125009 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0012500D push eax
    W32(c.esp + 0x50u, c.esi);  // 0012500E mov [esp+0x50], esi
    CallAt(c, R32(0x922414u), 0x00125018);  // 00125012 call [0x00922414]
    c.esi = R32(c.esp + 0x58u);  // 00125018 mov esi, [esp+0x58]
    c.edx = R32(c.esp + 0x28u);  // 0012501C mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 00125020 mov eax, [esp+0x2C]
    c.ecx = c.esi;  // 00125024 mov ecx, esi
    W32(c.ecx, c.edx);  // 00125026 mov [ecx], edx
    c.edx = R32(c.esp + 0x30u);  // 00125028 mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 0012502C mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 0012502F mov [ecx+0x08], edx
    c.esp = c.esp + 0x14u;  // 00125032 add esp, 0x14
    c.ecx = c.esp + 0x30u;  // 00125035 lea ecx, [esp+0x30]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 00125039 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00125046);  // 00125041 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 00125046 mov ecx, [esp+0x34]
    c.eax = c.esi;  // 0012504A mov eax, esi
    c.esi = Pop(c);  // 0012504C pop esi
    W32(c.fs_base, c.ecx);  // 0012504D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x3Cu;  // 00125054 add esp, 0x3C
    return Ret(c);  // 00125057 ret
}

// Ent_DeleteAndCount (00125060): deletes the entity when 0x922214 says so and decrements the level count at +0x508
void Ent_DeleteAndCount(X86Context& c) {
    Push(c, c.esi);  // 00125060 push esi
    c.esi = R32(c.esp + 0x8u);  // 00125061 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00125065 push esi
    CallAt(c, R32(0x922214u), 0x0012506C);  // 00125066 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012506C add esp, 0x04
    if (c.eax != 0) {  // 00125071 jz 0x0012508F
        Push(c, c.esi);  // 00125073 push esi
        CallAt(c, R32(0x922540u), 0x0012507A);  // 00125074 call [0x00922540]
        c.eax = R32(0x922EE0u);  // 0012507A mov eax, [0x00922EE0]
        c.ecx = R32(c.eax + 0x508u);  // 0012507F mov ecx, [eax+0x508]
        c.esp = c.esp + 0x4u;  // 00125085 add esp, 0x04
        c.ecx = c.ecx - 1u;  // 00125088 dec ecx
        W32(c.eax + 0x508u, c.ecx);  // 00125089 mov [eax+0x508], ecx
    }
    c.esi = Pop(c);  // 0012508F pop esi
    return Ret(c);  // 00125090 ret
}

// Nop_00125280 (00125280): an empty function (ret)
void Nop_00125280(X86Context& c) {
    return Ret(c);  // 00125280 ret
}

// Turret_FireLoop_127D30 (00127D30): while health (0x922B90) is above 0: wait for "turret_fire", fire (0x9228D4) and play the sound
void Turret_FireLoop_127D30(X86Context& c) {
    Push(c, c.esi);  // 00127D30 push esi
    c.esi = R32(c.esp + 0x8u);  // 00127D31 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00127D35 push esi
    CallAt(c, R32(0x922B90u), 0x00127D3C);  // 00127D36 call [0x00922B90]
    c.ecx = 0u;  // 00127D3C xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 00127D3E add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00127D43 setnle cl
    c.eax = c.ecx;  // 00127D46 mov eax, ecx
    if (c.eax == 0) goto loc_00127DA4;  // 00127D4A jz 0x00127DA4
    c.esp = c.esp;  // 00127D4C lea esp, [esp]
loc_00127D50:
    Push(c, 0x83AA04u);  // 00127D50 push 0x83AA04
    Push(c, c.ecx);  // 00127D55 push ecx
    c.eax = c.esp;  // 00127D56 mov eax, esp
    W32(c.eax, c.esi);  // 00127D58 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00127D5F);  // 00127D5A call 0x0011E750
    Push(c, c.esi);  // 00127D5F push esi
    CallAt(c, R32(0x922B90u), 0x00127D66);  // 00127D60 call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 00127D66 add esp, 0x0C
    if (int32_t(c.eax) > 0) {  // 00127D6B jle 0x00127D96
        Push(c, c.esi);  // 00127D6D push esi
        CallAt(c, R32(0x9228D4u), 0x00127D74);  // 00127D6E call [0x009228D4]
        c.edx = R32(0x8CD4B8u);  // 00127D74 mov edx, [0x008CD4B8]
        Push(c, 0x1u);  // 00127D7A push 0x01
        Push(c, 0x3F800000u);  // 00127D7C push 0x3F800000
        Push(c, 0x3E4CCCCDu);  // 00127D81 push 0x3E4CCCCD
        Push(c, 0x3F800000u);  // 00127D86 push 0x3F800000
        Push(c, c.edx);  // 00127D8B push edx
        Push(c, c.esi);  // 00127D8C push esi
        CallAt(c, R32(0x9225D8u), 0x00127D93);  // 00127D8D call [0x009225D8]
        c.esp = c.esp + 0x1Cu;  // 00127D93 add esp, 0x1C
    }
    Push(c, c.esi);  // 00127D96 push esi
    CallAt(c, R32(0x922B90u), 0x00127D9D);  // 00127D97 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 00127D9D add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_00127D50;  // 00127DA2 jnle 0x00127D50
loc_00127DA4:
    c.esi = Pop(c);  // 00127DA4 pop esi
    return Ret(c);  // 00127DA5 ret
}

// Turret_FireLoop_127DB0 (00127DB0): while health (0x922B90) is above 0: wait for "turret_fire", fire (0x9228D4) and play the sound
void Turret_FireLoop_127DB0(X86Context& c) {
    Push(c, c.esi);  // 00127DB0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00127DB1 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00127DB5 push esi
    CallAt(c, R32(0x922B90u), 0x00127DBC);  // 00127DB6 call [0x00922B90]
    c.ecx = 0u;  // 00127DBC xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 00127DBE add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00127DC3 setnle cl
    c.eax = c.ecx;  // 00127DC6 mov eax, ecx
    if (c.eax == 0) goto loc_00127E24;  // 00127DCA jz 0x00127E24
    c.esp = c.esp;  // 00127DCC lea esp, [esp]
loc_00127DD0:
    Push(c, 0x83AA04u);  // 00127DD0 push 0x83AA04
    Push(c, c.ecx);  // 00127DD5 push ecx
    c.eax = c.esp;  // 00127DD6 mov eax, esp
    W32(c.eax, c.esi);  // 00127DD8 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00127DDF);  // 00127DDA call 0x0011E750
    Push(c, c.esi);  // 00127DDF push esi
    CallAt(c, R32(0x922B90u), 0x00127DE6);  // 00127DE0 call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 00127DE6 add esp, 0x0C
    if (int32_t(c.eax) > 0) {  // 00127DEB jle 0x00127E16
        Push(c, c.esi);  // 00127DED push esi
        CallAt(c, R32(0x9228D4u), 0x00127DF4);  // 00127DEE call [0x009228D4]
        c.edx = R32(0x8CD4B8u);  // 00127DF4 mov edx, [0x008CD4B8]
        Push(c, 0x1u);  // 00127DFA push 0x01
        Push(c, 0x3F800000u);  // 00127DFC push 0x3F800000
        Push(c, 0x3E4CCCCDu);  // 00127E01 push 0x3E4CCCCD
        Push(c, 0x3F800000u);  // 00127E06 push 0x3F800000
        Push(c, c.edx);  // 00127E0B push edx
        Push(c, c.esi);  // 00127E0C push esi
        CallAt(c, R32(0x9225D8u), 0x00127E13);  // 00127E0D call [0x009225D8]
        c.esp = c.esp + 0x1Cu;  // 00127E13 add esp, 0x1C
    }
    Push(c, c.esi);  // 00127E16 push esi
    CallAt(c, R32(0x922B90u), 0x00127E1D);  // 00127E17 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 00127E1D add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_00127DD0;  // 00127E22 jnle 0x00127DD0
loc_00127E24:
    c.esi = Pop(c);  // 00127E24 pop esi
    return Ret(c);  // 00127E25 ret
}

// Ent_SetModelAndAdjustOrigin (00128360): sets model key 0x6730AE8, gets the origin (0x922B20), adjusts it (0x121420) and sets it back (0x922B24)
void Ent_SetModelAndAdjustOrigin(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 00128360 sub esp, 0x18
    Push(c, c.esi);  // 00128363 push esi
    c.esi = R32(c.esp + 0x20u);  // 00128364 mov esi, [esp+0x20]
    Push(c, 0x6730AE8u);  // 00128368 push 0x6730AE8
    Push(c, c.esi);  // 0012836D push esi
    CallAt(c, R32(0x922188u), 0x00128374);  // 0012836E call [0x00922188]
    c.eax = c.esp + 0x18u;  // 00128374 lea eax, [esp+0x18]
    Push(c, c.esi);  // 00128378 push esi
    Push(c, c.eax);  // 00128379 push eax
    CallAt(c, R32(0x922B20u), 0x00128380);  // 0012837A call [0x00922B20]
    c.edx = R32(c.eax);  // 00128380 mov edx, [eax]
    c.esp = c.esp + 0x4u;  // 00128382 add esp, 0x04
    c.ecx = c.esp;  // 00128385 mov ecx, esp
    W32(c.ecx, c.edx);  // 00128387 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00128389 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0012838C mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0012838F mov [ecx+0x04], edx
    Push(c, c.ecx);  // 00128392 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 00128393 mov [ecx+0x08], eax
    c.eax = c.esp;  // 00128396 mov eax, esp
    c.ecx = c.esp + 0x14u;  // 00128398 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0012839C push ecx
    W32(c.eax, c.esi);  // 0012839D mov [eax], esi
    CallAt(c, 0x00121420, 0x001283A4);  // 0012839F call 0x00121420
    c.eax = R32(c.esp + 0x18u);  // 001283A4 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 001283A8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 001283AC add esp, 0x08
    c.edx = c.esp;  // 001283AF mov edx, esp
    W32(c.edx, c.eax);  // 001283B1 mov [edx], eax
    c.eax = R32(c.esp + 0x18u);  // 001283B3 mov eax, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 001283B7 mov [edx+0x04], ecx
    Push(c, c.esi);  // 001283BA push esi
    W32(c.edx + 0x8u, c.eax);  // 001283BB mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x001283C4);  // 001283BE call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 001283C4 add esp, 0x10
    c.esi = Pop(c);  // 001283C7 pop esi
    c.esp = c.esp + 0x18u;  // 001283C8 add esp, 0x18
    return Ret(c);  // 001283CB ret
}

// Ent_GetPosAndRun (00128640): reads a vector from the entity (0x92261C) and passes it on to 0x121CC0
void Ent_GetPosAndRun(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00128640 push 0xFFFFFFFF
    Push(c, 0x36B759u);  // 00128642 push 0x36B759
    c.eax = R32(c.fs_base);  // 00128647 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0012864D push eax
    W32(c.fs_base, c.esp);  // 0012864E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00128655 sub esp, 0x0C
    Push(c, c.esi);  // 00128658 push esi
    LoadSS(c, 0, R32(0x922EB8u));  // 00128659 movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x20u);  // 00128661 mov esi, [esp+0x20]
    c.eax = c.esp + 0x2Cu;  // 00128665 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00128669 push eax
    c.ecx = c.esp + 0x8u;  // 0012866A lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012866E push ecx
    Push(c, c.esi);  // 0012866F push esi
    W32(c.esp + 0x24u, 0x0u);  // 00128670 mov dword ptr [esp+0x24], 0x00
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00128678 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0012867E movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00128684 movss [esp+0x18], xmm0
    CallAt(c, R32(0x92261Cu), 0x00128690);  // 0012868A call [0x0092261C]
    c.eax = R32(c.esp + 0x10u);  // 00128690 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 00128694 mov ecx, [esp+0x14]
    c.edx = c.esp;  // 00128698 mov edx, esp
    W32(c.edx, c.eax);  // 0012869A mov [edx], eax
    c.eax = R32(c.esp + 0x18u);  // 0012869C mov eax, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 001286A0 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x34u);  // 001286A3 mov ecx, [esp+0x34]
    Push(c, c.ecx);  // 001286A7 push ecx
    Push(c, c.ecx);  // 001286A8 push ecx
    W32(c.edx + 0x8u, c.eax);  // 001286A9 mov [edx+0x08], eax
    c.edx = R32(c.esp + 0x38u);  // 001286AC mov edx, [esp+0x38]
    c.eax = c.esp;  // 001286B0 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001286B2 mov [esp+0x34], esp
    Push(c, c.ecx);  // 001286B6 push ecx
    W32(c.eax, c.edx);  // 001286B7 mov [eax], edx
    c.eax = c.esp;  // 001286B9 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001286BB mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 001286BF mov [eax], esi
    CallAt(c, 0x00121CC0, 0x001286C6);  // 001286C1 call 0x00121CC0
    c.esp = c.esp + 0x18u;  // 001286C6 add esp, 0x18
    c.ecx = c.esp + 0x2Cu;  // 001286C9 lea ecx, [esp+0x2C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 001286CD mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001286DA);  // 001286D5 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 001286DA mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 001286DE mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 001286E5 pop esi
    c.esp = c.esp + 0x18u;  // 001286E6 add esp, 0x18
    return Ret(c);  // 001286E9 ret
}

// Ent_SetHealthDefault600 (001286F0): sets health (0x922B94) to the given value, 600 when zero
void Ent_SetHealthDefault600(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 001286F0 mov eax, [esp+0x08]
    if (c.eax == R32(0x922EC0u)) {  // 001286FA jnz 0x0012870A
        W32(c.esp + 0x8u, 0x258u);  // 001286FC mov dword ptr [esp+0x08], 0x258
        return Jump(c, R32(0x922B94u));  // 00128704 jmp [0x00922B94]
    }
    W32(c.esp + 0x8u, c.eax);  // 0012870A mov [esp+0x08], eax
    return Jump(c, R32(0x922B94u));  // 0012870E jmp [0x00922B94]
}

// Turret_FireLoopQuiet_128720 (00128720): while health (0x922B90) is above 0: wait for "turret_fire" and fire (0x9228D4)
void Turret_FireLoopQuiet_128720(X86Context& c) {
    Push(c, c.esi);  // 00128720 push esi
    c.esi = R32(c.esp + 0x8u);  // 00128721 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00128725 push esi
    CallAt(c, R32(0x922B90u), 0x0012872C);  // 00128726 call [0x00922B90]
    c.ecx = 0u;  // 0012872C xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0012872E add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00128733 setnle cl
    c.eax = c.ecx;  // 00128736 mov eax, ecx
    if (c.eax == 0) goto loc_00128775;  // 0012873A jz 0x00128775
    c.esp = c.esp;  // 0012873C lea esp, [esp]
loc_00128740:
    Push(c, 0x83AA04u);  // 00128740 push 0x83AA04
    Push(c, c.ecx);  // 00128745 push ecx
    c.eax = c.esp;  // 00128746 mov eax, esp
    W32(c.eax, c.esi);  // 00128748 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0012874F);  // 0012874A call 0x0011E750
    Push(c, c.esi);  // 0012874F push esi
    CallAt(c, R32(0x922B90u), 0x00128756);  // 00128750 call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 00128756 add esp, 0x0C
    if (int32_t(c.eax) > 0) {  // 0012875B jle 0x00128767
        Push(c, c.esi);  // 0012875D push esi
        CallAt(c, R32(0x9228D4u), 0x00128764);  // 0012875E call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 00128764 add esp, 0x04
    }
    Push(c, c.esi);  // 00128767 push esi
    CallAt(c, R32(0x922B90u), 0x0012876E);  // 00128768 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 0012876E add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_00128740;  // 00128773 jnle 0x00128740
loc_00128775:
    c.esi = Pop(c);  // 00128775 pop esi
    return Ret(c);  // 00128776 ret
}

// Turret_FireLoopQuiet_128780 (00128780): while health (0x922B90) is above 0: wait for "turret_fire" and fire (0x9228D4)
void Turret_FireLoopQuiet_128780(X86Context& c) {
    Push(c, c.esi);  // 00128780 push esi
    c.esi = R32(c.esp + 0x8u);  // 00128781 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00128785 push esi
    CallAt(c, R32(0x922B90u), 0x0012878C);  // 00128786 call [0x00922B90]
    c.ecx = 0u;  // 0012878C xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0012878E add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00128793 setnle cl
    c.eax = c.ecx;  // 00128796 mov eax, ecx
    if (c.eax == 0) goto loc_001287D5;  // 0012879A jz 0x001287D5
    c.esp = c.esp;  // 0012879C lea esp, [esp]
loc_001287A0:
    Push(c, 0x83AA04u);  // 001287A0 push 0x83AA04
    Push(c, c.ecx);  // 001287A5 push ecx
    c.eax = c.esp;  // 001287A6 mov eax, esp
    W32(c.eax, c.esi);  // 001287A8 mov [eax], esi
    CallAt(c, 0x0011E750, 0x001287AF);  // 001287AA call 0x0011E750
    Push(c, c.esi);  // 001287AF push esi
    CallAt(c, R32(0x922B90u), 0x001287B6);  // 001287B0 call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 001287B6 add esp, 0x0C
    if (int32_t(c.eax) > 0) {  // 001287BB jle 0x001287C7
        Push(c, c.esi);  // 001287BD push esi
        CallAt(c, R32(0x9228D4u), 0x001287C4);  // 001287BE call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 001287C4 add esp, 0x04
    }
    Push(c, c.esi);  // 001287C7 push esi
    CallAt(c, R32(0x922B90u), 0x001287CE);  // 001287C8 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 001287CE add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_001287A0;  // 001287D3 jnle 0x001287A0
loc_001287D5:
    c.esi = Pop(c);  // 001287D5 pop esi
    return Ret(c);  // 001287D6 ret
}

// Turret_FireLoop_128860 (00128860): while health (0x922B90) is above 0: wait for "turret_fire", fire (0x9228D4) and play the sound
void Turret_FireLoop_128860(X86Context& c) {
    Push(c, c.esi);  // 00128860 push esi
    c.esi = R32(c.esp + 0x8u);  // 00128861 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00128865 push esi
    CallAt(c, R32(0x922B90u), 0x0012886C);  // 00128866 call [0x00922B90]
    c.ecx = 0u;  // 0012886C xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0012886E add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00128873 setnle cl
    c.eax = c.ecx;  // 00128876 mov eax, ecx
    if (c.eax == 0) goto loc_001288D4;  // 0012887A jz 0x001288D4
    c.esp = c.esp;  // 0012887C lea esp, [esp]
loc_00128880:
    Push(c, 0x83AA04u);  // 00128880 push 0x83AA04
    Push(c, c.ecx);  // 00128885 push ecx
    c.eax = c.esp;  // 00128886 mov eax, esp
    W32(c.eax, c.esi);  // 00128888 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0012888F);  // 0012888A call 0x0011E750
    Push(c, c.esi);  // 0012888F push esi
    CallAt(c, R32(0x922B90u), 0x00128896);  // 00128890 call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 00128896 add esp, 0x0C
    if (int32_t(c.eax) > 0) {  // 0012889B jle 0x001288C6
        Push(c, c.esi);  // 0012889D push esi
        CallAt(c, R32(0x9228D4u), 0x001288A4);  // 0012889E call [0x009228D4]
        c.edx = R32(0x8CD4B8u);  // 001288A4 mov edx, [0x008CD4B8]
        Push(c, 0x1u);  // 001288AA push 0x01
        Push(c, 0x3F800000u);  // 001288AC push 0x3F800000
        Push(c, 0x3E4CCCCDu);  // 001288B1 push 0x3E4CCCCD
        Push(c, 0x3F800000u);  // 001288B6 push 0x3F800000
        Push(c, c.edx);  // 001288BB push edx
        Push(c, c.esi);  // 001288BC push esi
        CallAt(c, R32(0x9225D8u), 0x001288C3);  // 001288BD call [0x009225D8]
        c.esp = c.esp + 0x1Cu;  // 001288C3 add esp, 0x1C
    }
    Push(c, c.esi);  // 001288C6 push esi
    CallAt(c, R32(0x922B90u), 0x001288CD);  // 001288C7 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 001288CD add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_00128880;  // 001288D2 jnle 0x00128880
loc_001288D4:
    c.esi = Pop(c);  // 001288D4 pop esi
    return Ret(c);  // 001288D5 ret
}

// Ent_Call123670 (00128EB0): forwards its arguments to 0x123670 with the flag 1
void Ent_Call123670(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 00128EB0 mov edx, [esp+0x08]
    Push(c, c.ecx);  // 00128EB4 push ecx
    c.eax = c.esp;  // 00128EB5 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00128EB7 mov byte ptr [eax], 0x01
    c.eax = R32(c.esp + 0x18u);  // 00128EBA mov eax, [esp+0x18]
    Push(c, c.eax);  // 00128EBE push eax
    c.eax = R32(c.esp + 0x14u);  // 00128EBF mov eax, [esp+0x14]
    c.esp = c.esp - 0xCu;  // 00128EC3 sub esp, 0x0C
    c.ecx = c.esp;  // 00128EC6 mov ecx, esp
    W32(c.ecx, c.edx);  // 00128EC8 mov [ecx], edx
    c.edx = R32(c.esp + 0x24u);  // 00128ECA mov edx, [esp+0x24]
    W32(c.ecx + 0x4u, c.eax);  // 00128ECE mov [ecx+0x04], eax
    Push(c, c.ecx);  // 00128ED1 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00128ED2 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x1Cu);  // 00128ED5 mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 00128ED9 mov eax, esp
    W32(c.eax, c.ecx);  // 00128EDB mov [eax], ecx
    CallAt(c, 0x00123670, 0x00128EE2);  // 00128EDD call 0x00123670
    c.esp = c.esp + 0x18u;  // 00128EE2 add esp, 0x18
    return Ret(c);  // 00128EE5 ret
}

// Ent_Call123900 (00128EF0): forwards its arguments to 0x123900 with the flag 1
void Ent_Call123900(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 00128EF0 mov edx, [esp+0x08]
    Push(c, c.ecx);  // 00128EF4 push ecx
    c.eax = c.esp;  // 00128EF5 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00128EF7 mov byte ptr [eax], 0x01
    c.eax = R32(c.esp + 0x18u);  // 00128EFA mov eax, [esp+0x18]
    Push(c, c.eax);  // 00128EFE push eax
    c.eax = R32(c.esp + 0x14u);  // 00128EFF mov eax, [esp+0x14]
    c.esp = c.esp - 0xCu;  // 00128F03 sub esp, 0x0C
    c.ecx = c.esp;  // 00128F06 mov ecx, esp
    W32(c.ecx, c.edx);  // 00128F08 mov [ecx], edx
    c.edx = R32(c.esp + 0x24u);  // 00128F0A mov edx, [esp+0x24]
    W32(c.ecx + 0x4u, c.eax);  // 00128F0E mov [ecx+0x04], eax
    Push(c, c.ecx);  // 00128F11 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00128F12 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x1Cu);  // 00128F15 mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 00128F19 mov eax, esp
    W32(c.eax, c.ecx);  // 00128F1B mov [eax], ecx
    CallAt(c, 0x00123900, 0x00128F22);  // 00128F1D call 0x00123900
    c.esp = c.esp + 0x18u;  // 00128F22 add esp, 0x18
    return Ret(c);  // 00128F25 ret
}

// ScrField_Slot_E6F61FA4 (00129180): the slot of key 0xE6F61FA4 in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_E6F61FA4(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00129180 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00129184 push eax
    CallAt(c, 0x0011DB20, 0x0012918A);  // 00129185 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012918A add esp, 0x04
    if (c.eax == 0) {  // 0012918F jnz 0x00129196
        c.eax = 0x922E94u;  // 00129191 mov eax, 0x922E94
    }
    Push(c, 0xE6F61FA4u);  // 00129196 push 0xE6F61FA4
    c.ecx = c.eax;  // 0012919B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001291A2);  // 0012919D call 0x00458DA0
    return Ret(c);  // 001291A2 ret
}

// ScrField_IsSet_E6F61FA4 (001291B0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xE6F61FA4 there holds a defined value
void ScrField_IsSet_E6F61FA4(X86Context& c) {
    Push(c, c.ecx);  // 001291B0 push ecx
    Push(c, c.esi);  // 001291B1 push esi
    c.esi = R32(c.esp + 0x10u);  // 001291B2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 001291B6 push esi
    CallAt(c, R32(0x922214u), 0x001291BD);  // 001291B7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001291BD add esp, 0x04
    if (c.eax != 0) {  // 001291C2 jz 0x001291D1
        Push(c, c.esi);  // 001291C4 push esi
        CallAt(c, 0x0011DB20, 0x001291CA);  // 001291C5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001291CA add esp, 0x04
        if (c.eax != 0) goto loc_001291DB;  // 001291CF jnz 0x001291DB
    }
    c.eax = R32(c.esp + 0xCu);  // 001291D1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 001291D5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001291D8 pop esi
    c.ecx = Pop(c);  // 001291D9 pop ecx
    return Ret(c);  // 001291DA ret
loc_001291DB:
    Push(c, 0xE6F61FA4u);  // 001291DB push 0xE6F61FA4
    c.ecx = c.esp + 0x8u;  // 001291E0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 001291E4 push ecx
    c.ecx = c.eax;  // 001291E5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x001291EC);  // 001291E7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 001291EC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 001291EE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 001291F4 setnz dl
    c.ecx = c.esp + 0x4u;  // 001291F7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 001291FB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00129202);  // 001291FD call 0x0011D640
    c.eax = c.esi;  // 00129202 mov eax, esi
    c.esi = Pop(c);  // 00129204 pop esi
    c.ecx = Pop(c);  // 00129205 pop ecx
    return Ret(c);  // 00129206 ret
}

// ScrField_IsSet_7F3C9F90 (001292F0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x7F3C9F90 there holds a defined value
void ScrField_IsSet_7F3C9F90(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001292F0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001292F1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001292F5 push esi
    CallAt(c, R32(0x922214u), 0x001292FC);  // 001292F6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001292FC add esp, 0x04
    if (c.eax != 0) {  // 00129301 jz 0x00129310
        Push(c, c.esi);  // 00129303 push esi
        CallAt(c, 0x0011DB20, 0x00129309);  // 00129304 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00129309 add esp, 0x04
        if (c.eax != 0) goto loc_00129319;  // 0012930E jnz 0x00129319
    }
    c.eax = R32(c.esp + 0x8u);  // 00129310 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00129314 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00129317 pop esi
    return Ret(c);  // 00129318 ret
loc_00129319:
    Push(c, 0x7F3C9F90u);  // 00129319 push 0x7F3C9F90
    c.ecx = c.eax;  // 0012931E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00129325);  // 00129320 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00129327 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012932D jz 0x0012933E
        c.eax = R32(c.eax);  // 0012932F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00129333 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129337 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012933A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012933C pop esi
        return Ret(c);  // 0012933D ret
    }
    c.eax = c.ecx;  // 0012933E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00129342 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129346 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129349 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012934B pop esi
    return Ret(c);  // 0012934C ret
}

// ScrField_IsSet_19738AF8 (001293A0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x19738AF8 there holds a defined value
void ScrField_IsSet_19738AF8(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001293A0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001293A1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001293A5 push esi
    CallAt(c, R32(0x922214u), 0x001293AC);  // 001293A6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001293AC add esp, 0x04
    if (c.eax != 0) {  // 001293B1 jz 0x001293C0
        Push(c, c.esi);  // 001293B3 push esi
        CallAt(c, 0x0011DB20, 0x001293B9);  // 001293B4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001293B9 add esp, 0x04
        if (c.eax != 0) goto loc_001293C9;  // 001293BE jnz 0x001293C9
    }
    c.eax = R32(c.esp + 0x8u);  // 001293C0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001293C4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001293C7 pop esi
    return Ret(c);  // 001293C8 ret
loc_001293C9:
    Push(c, 0x19738AF8u);  // 001293C9 push 0x19738AF8
    c.ecx = c.eax;  // 001293CE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001293D5);  // 001293D0 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 001293D7 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 001293DD jz 0x001293EE
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001293DF mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 001293E3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001293E7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001293EA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001293EC pop esi
        return Ret(c);  // 001293ED ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 001293EE mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 001293F2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001293F6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001293F9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001293FB pop esi
    return Ret(c);  // 001293FC ret
}

// ScrField_Default_59CB9DD1 (00129400): adds key 0x59CB9DD1 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int (0x922EB4) when missing
void ScrField_Default_59CB9DD1(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00129400 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00129404 push esi
    Push(c, c.eax);  // 00129405 push eax
    CallAt(c, 0x0011DB20, 0x0012940B);  // 00129406 call 0x0011DB20
    c.esi = c.eax;  // 0012940B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012940D add esp, 0x04
    if (c.esi == 0) {  // 00129412 jnz 0x00129419
        c.esi = 0x922E94u;  // 00129414 mov esi, 0x922E94
    }
    Push(c, 0x59CB9DD1u);  // 00129419 push 0x59CB9DD1
    c.ecx = c.esi;  // 0012941E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00129425);  // 00129420 call 0x0011DB70
    if (c.eax == 0) {  // 00129427 jnz 0x0012943B
        c.eax = R32(0x922EB4u);  // 00129429 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0012942E push eax
        Push(c, 0x59CB9DD1u);  // 0012942F push 0x59CB9DD1
        c.ecx = c.esi;  // 00129434 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012943B);  // 00129436 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012943B pop esi
    return Ret(c);  // 0012943C ret
}

// ScrField_IsSet_59CB9DD1 (00129440): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x59CB9DD1 there holds a defined value
void ScrField_IsSet_59CB9DD1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00129440 push esi
    c.esi = R32(c.esp + 0xCu);  // 00129441 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00129445 push esi
    CallAt(c, R32(0x922214u), 0x0012944C);  // 00129446 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012944C add esp, 0x04
    if (c.eax != 0) {  // 00129451 jz 0x00129460
        Push(c, c.esi);  // 00129453 push esi
        CallAt(c, 0x0011DB20, 0x00129459);  // 00129454 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00129459 add esp, 0x04
        if (c.eax != 0) goto loc_00129469;  // 0012945E jnz 0x00129469
    }
    c.eax = R32(c.esp + 0x8u);  // 00129460 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00129464 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00129467 pop esi
    return Ret(c);  // 00129468 ret
loc_00129469:
    Push(c, 0x59CB9DD1u);  // 00129469 push 0x59CB9DD1
    c.ecx = c.eax;  // 0012946E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00129475);  // 00129470 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EB4u);  // 00129477 mov ecx, [0x00922EB4]
    if (ua != 0) {  // 0012947D jz 0x0012948E
        c.eax = R32(c.eax);  // 0012947F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00129483 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129487 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012948A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012948C pop esi
        return Ret(c);  // 0012948D ret
    }
    c.eax = c.ecx;  // 0012948E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00129492 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129496 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129499 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012949B pop esi
    return Ret(c);  // 0012949C ret
}

// ScrField_Slot_46861906 (001294A0): the slot of key 0x46861906 in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_46861906(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001294A0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 001294A4 push eax
    CallAt(c, 0x0011DB20, 0x001294AA);  // 001294A5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001294AA add esp, 0x04
    if (c.eax == 0) {  // 001294AF jnz 0x001294B6
        c.eax = 0x922E94u;  // 001294B1 mov eax, 0x922E94
    }
    Push(c, 0x46861906u);  // 001294B6 push 0x46861906
    c.ecx = c.eax;  // 001294BB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001294C2);  // 001294BD call 0x00458DA0
    return Ret(c);  // 001294C2 ret
}

// ScrField_IsSet_46861906 (001294D0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x46861906 there holds a defined value
void ScrField_IsSet_46861906(X86Context& c) {
    Push(c, c.ecx);  // 001294D0 push ecx
    Push(c, c.esi);  // 001294D1 push esi
    c.esi = R32(c.esp + 0x10u);  // 001294D2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 001294D6 push esi
    CallAt(c, R32(0x922214u), 0x001294DD);  // 001294D7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001294DD add esp, 0x04
    if (c.eax != 0) {  // 001294E2 jz 0x001294F1
        Push(c, c.esi);  // 001294E4 push esi
        CallAt(c, 0x0011DB20, 0x001294EA);  // 001294E5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001294EA add esp, 0x04
        if (c.eax != 0) goto loc_001294FB;  // 001294EF jnz 0x001294FB
    }
    c.eax = R32(c.esp + 0xCu);  // 001294F1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 001294F5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001294F8 pop esi
    c.ecx = Pop(c);  // 001294F9 pop ecx
    return Ret(c);  // 001294FA ret
loc_001294FB:
    Push(c, 0x46861906u);  // 001294FB push 0x46861906
    c.ecx = c.esp + 0x8u;  // 00129500 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00129504 push ecx
    c.ecx = c.eax;  // 00129505 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012950C);  // 00129507 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012950C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012950E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00129514 setnz dl
    c.ecx = c.esp + 0x4u;  // 00129517 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012951B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00129522);  // 0012951D call 0x0011D640
    c.eax = c.esi;  // 00129522 mov eax, esi
    c.esi = Pop(c);  // 00129524 pop esi
    c.ecx = Pop(c);  // 00129525 pop ecx
    return Ret(c);  // 00129526 ret
}

// ScrField_Default_25BF26C6 (00129530): adds key 0x25BF26C6 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined float when missing
void ScrField_Default_25BF26C6(X86Context& c) {
    Push(c, c.ecx);  // 00129530 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00129531 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00129535 push esi
    Push(c, c.eax);  // 00129536 push eax
    CallAt(c, 0x0011DB20, 0x0012953C);  // 00129537 call 0x0011DB20
    c.esi = c.eax;  // 0012953C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012953E add esp, 0x04
    if (c.esi == 0) {  // 00129543 jnz 0x0012954A
        c.esi = 0x922E94u;  // 00129545 mov esi, 0x922E94
    }
    Push(c, 0x25BF26C6u);  // 0012954A push 0x25BF26C6
    c.ecx = c.esi;  // 0012954F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00129556);  // 00129551 call 0x0011DB70
    if (c.eax == 0) {  // 00129558 jnz 0x00129579
        LoadSS(c, 0, R32(0x922EACu));  // 0012955A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00129562 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00129568 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012956C push ecx
        Push(c, 0x25BF26C6u);  // 0012956D push 0x25BF26C6
        c.ecx = c.esi;  // 00129572 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00129579);  // 00129574 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00129579 pop esi
    c.ecx = Pop(c);  // 0012957A pop ecx
    return Ret(c);  // 0012957B ret
}

// ScrField_IsSet_25BF26C6 (00129580): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x25BF26C6 there holds a defined value
void ScrField_IsSet_25BF26C6(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00129580 push ecx
    Push(c, c.esi);  // 00129581 push esi
    c.esi = R32(c.esp + 0x10u);  // 00129582 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00129586 push esi
    CallAt(c, R32(0x922214u), 0x0012958D);  // 00129587 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012958D add esp, 0x04
    if (c.eax != 0) {  // 00129592 jz 0x001295A1
        Push(c, c.esi);  // 00129594 push esi
        CallAt(c, 0x0011DB20, 0x0012959A);  // 00129595 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012959A add esp, 0x04
        if (c.eax != 0) goto loc_001295AB;  // 0012959F jnz 0x001295AB
    }
    c.eax = R32(c.esp + 0xCu);  // 001295A1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 001295A5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001295A8 pop esi
    c.ecx = Pop(c);  // 001295A9 pop ecx
    return Ret(c);  // 001295AA ret
loc_001295AB:
    Push(c, 0x25BF26C6u);  // 001295AB push 0x25BF26C6
    c.ecx = c.eax;  // 001295B0 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001295B7);  // 001295B2 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 001295B9 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 001295C1 jz 0x001295C7
        c.eax = R32(c.eax);  // 001295C3 mov eax, [eax]
        goto loc_001295D1;  // 001295C5 jmp 0x001295D1
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 001295C7 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 001295CD mov eax, [esp+0x04]
loc_001295D1:
    W32(c.esp + 0x4u, c.eax);  // 001295D1 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 001295D5 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001295DE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001295E2 jnp 0x001295F7
        c.eax = 0x1u;  // 001295E4 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 001295EB mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001295EF setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001295F2 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001295F4 pop esi
        c.ecx = Pop(c);  // 001295F5 pop ecx
        return Ret(c);  // 001295F6 ret
    }
    c.eax = 0u;  // 001295F7 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 001295FB mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001295FF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129602 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00129604 pop esi
    c.ecx = Pop(c);  // 00129605 pop ecx
    return Ret(c);  // 00129606 ret
}

// ScrField_Slot_55576ED6 (00129610): the slot of key 0x55576ED6 in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_55576ED6(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00129610 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00129614 push eax
    CallAt(c, 0x0011DB20, 0x0012961A);  // 00129615 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012961A add esp, 0x04
    if (c.eax == 0) {  // 0012961F jnz 0x00129626
        c.eax = 0x922E94u;  // 00129621 mov eax, 0x922E94
    }
    Push(c, 0x55576ED6u);  // 00129626 push 0x55576ED6
    c.ecx = c.eax;  // 0012962B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00129632);  // 0012962D call 0x00458DA0
    return Ret(c);  // 00129632 ret
}

// ScrField_IsSet_55576ED6 (00129640): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x55576ED6 there holds a defined value
void ScrField_IsSet_55576ED6(X86Context& c) {
    Push(c, c.ecx);  // 00129640 push ecx
    Push(c, c.esi);  // 00129641 push esi
    c.esi = R32(c.esp + 0x10u);  // 00129642 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00129646 push esi
    CallAt(c, R32(0x922214u), 0x0012964D);  // 00129647 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012964D add esp, 0x04
    if (c.eax != 0) {  // 00129652 jz 0x00129661
        Push(c, c.esi);  // 00129654 push esi
        CallAt(c, 0x0011DB20, 0x0012965A);  // 00129655 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012965A add esp, 0x04
        if (c.eax != 0) goto loc_0012966B;  // 0012965F jnz 0x0012966B
    }
    c.eax = R32(c.esp + 0xCu);  // 00129661 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00129665 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00129668 pop esi
    c.ecx = Pop(c);  // 00129669 pop ecx
    return Ret(c);  // 0012966A ret
loc_0012966B:
    Push(c, 0x55576ED6u);  // 0012966B push 0x55576ED6
    c.ecx = c.esp + 0x8u;  // 00129670 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00129674 push ecx
    c.ecx = c.eax;  // 00129675 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012967C);  // 00129677 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012967C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012967E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00129684 setnz dl
    c.ecx = c.esp + 0x4u;  // 00129687 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012968B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00129692);  // 0012968D call 0x0011D640
    c.eax = c.esi;  // 00129692 mov eax, esi
    c.esi = Pop(c);  // 00129694 pop esi
    c.ecx = Pop(c);  // 00129695 pop ecx
    return Ret(c);  // 00129696 ret
}

// ScrField_Default_846E35F4 (001296A0): adds key 0x846E35F4 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_846E35F4(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001296A0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001296A4 push esi
    Push(c, c.eax);  // 001296A5 push eax
    CallAt(c, 0x0011DB20, 0x001296AB);  // 001296A6 call 0x0011DB20
    c.esi = c.eax;  // 001296AB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001296AD add esp, 0x04
    if (c.esi == 0) {  // 001296B2 jnz 0x001296B9
        c.esi = 0x922E94u;  // 001296B4 mov esi, 0x922E94
    }
    Push(c, 0x846E35F4u);  // 001296B9 push 0x846E35F4
    c.ecx = c.esi;  // 001296BE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001296C5);  // 001296C0 call 0x0011DB70
    if (c.eax == 0) {  // 001296C7 jnz 0x001296DB
        c.eax = R32(0x922EC0u);  // 001296C9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001296CE push eax
        Push(c, 0x846E35F4u);  // 001296CF push 0x846E35F4
        c.ecx = c.esi;  // 001296D4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001296DB);  // 001296D6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001296DB pop esi
    return Ret(c);  // 001296DC ret
}

// ScrField_Default_C0F54BD4 (00129740): adds key 0xC0F54BD4 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_C0F54BD4(X86Context& c) {
    Push(c, c.ecx);  // 00129740 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00129741 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00129745 push esi
    Push(c, c.eax);  // 00129746 push eax
    CallAt(c, 0x0011DB20, 0x0012974C);  // 00129747 call 0x0011DB20
    c.esi = c.eax;  // 0012974C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012974E add esp, 0x04
    if (c.esi == 0) {  // 00129753 jnz 0x0012975A
        c.esi = 0x922E94u;  // 00129755 mov esi, 0x922E94
    }
    Push(c, 0xC0F54BD4u);  // 0012975A push 0xC0F54BD4
    c.ecx = c.esi;  // 0012975F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00129766);  // 00129761 call 0x0011DB70
    if (c.eax == 0) {  // 00129768 jnz 0x00129785
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012976A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00129770 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00129774 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00129778 push edx
        Push(c, 0xC0F54BD4u);  // 00129779 push 0xC0F54BD4
        c.ecx = c.esi;  // 0012977E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00129785);  // 00129780 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00129785 pop esi
    c.ecx = Pop(c);  // 00129786 pop ecx
    return Ret(c);  // 00129787 ret
}

// ScrField_IsSet_C0F54BD4 (00129790): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xC0F54BD4 there holds a defined value
void ScrField_IsSet_C0F54BD4(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00129790 push esi
    c.esi = R32(c.esp + 0xCu);  // 00129791 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00129795 push esi
    CallAt(c, R32(0x922214u), 0x0012979C);  // 00129796 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012979C add esp, 0x04
    if (c.eax != 0) {  // 001297A1 jz 0x001297B0
        Push(c, c.esi);  // 001297A3 push esi
        CallAt(c, 0x0011DB20, 0x001297A9);  // 001297A4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001297A9 add esp, 0x04
        if (c.eax != 0) goto loc_001297B9;  // 001297AE jnz 0x001297B9
    }
    c.eax = R32(c.esp + 0x8u);  // 001297B0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001297B4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001297B7 pop esi
    return Ret(c);  // 001297B8 ret
loc_001297B9:
    Push(c, 0xC0F54BD4u);  // 001297B9 push 0xC0F54BD4
    c.ecx = c.eax;  // 001297BE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001297C5);  // 001297C0 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 001297C7 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 001297CD jz 0x001297DE
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001297CF mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 001297D3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001297D7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001297DA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001297DC pop esi
        return Ret(c);  // 001297DD ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 001297DE mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 001297E2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001297E6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001297E9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001297EB pop esi
    return Ret(c);  // 001297EC ret
}

// ScrField_Default_9A652FCD (001297F0): adds key 0x9A652FCD to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_9A652FCD(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001297F0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001297F4 push esi
    Push(c, c.eax);  // 001297F5 push eax
    CallAt(c, 0x0011DB20, 0x001297FB);  // 001297F6 call 0x0011DB20
    c.esi = c.eax;  // 001297FB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001297FD add esp, 0x04
    if (c.esi == 0) {  // 00129802 jnz 0x00129809
        c.esi = 0x922E94u;  // 00129804 mov esi, 0x922E94
    }
    Push(c, 0x9A652FCDu);  // 00129809 push 0x9A652FCD
    c.ecx = c.esi;  // 0012980E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00129815);  // 00129810 call 0x0011DB70
    if (c.eax == 0) {  // 00129817 jnz 0x0012982B
        c.eax = R32(0x922EC0u);  // 00129819 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012981E push eax
        Push(c, 0x9A652FCDu);  // 0012981F push 0x9A652FCD
        c.ecx = c.esi;  // 00129824 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012982B);  // 00129826 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012982B pop esi
    return Ret(c);  // 0012982C ret
}

// ScrField_Default_DE065107 (00129890): adds key 0xDE065107 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_DE065107(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00129890 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00129894 push esi
    Push(c, c.eax);  // 00129895 push eax
    CallAt(c, 0x0011DB20, 0x0012989B);  // 00129896 call 0x0011DB20
    c.esi = c.eax;  // 0012989B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012989D add esp, 0x04
    if (c.esi == 0) {  // 001298A2 jnz 0x001298A9
        c.esi = 0x922E94u;  // 001298A4 mov esi, 0x922E94
    }
    Push(c, 0xDE065107u);  // 001298A9 push 0xDE065107
    c.ecx = c.esi;  // 001298AE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001298B5);  // 001298B0 call 0x0011DB70
    if (c.eax == 0) {  // 001298B7 jnz 0x001298CB
        c.eax = R32(0x922EC0u);  // 001298B9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001298BE push eax
        Push(c, 0xDE065107u);  // 001298BF push 0xDE065107
        c.ecx = c.esi;  // 001298C4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001298CB);  // 001298C6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001298CB pop esi
    return Ret(c);  // 001298CC ret
}

// ScrField_IsSet_DE065107 (001298D0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xDE065107 there holds a defined value
void ScrField_IsSet_DE065107(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001298D0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001298D1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001298D5 push esi
    CallAt(c, R32(0x922214u), 0x001298DC);  // 001298D6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001298DC add esp, 0x04
    if (c.eax != 0) {  // 001298E1 jz 0x001298F0
        Push(c, c.esi);  // 001298E3 push esi
        CallAt(c, 0x0011DB20, 0x001298E9);  // 001298E4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001298E9 add esp, 0x04
        if (c.eax != 0) goto loc_001298F9;  // 001298EE jnz 0x001298F9
    }
    c.eax = R32(c.esp + 0x8u);  // 001298F0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001298F4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001298F7 pop esi
    return Ret(c);  // 001298F8 ret
loc_001298F9:
    Push(c, 0xDE065107u);  // 001298F9 push 0xDE065107
    c.ecx = c.eax;  // 001298FE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00129905);  // 00129900 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00129907 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012990D jz 0x0012991E
        c.eax = R32(c.eax);  // 0012990F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00129913 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129917 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012991A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012991C pop esi
        return Ret(c);  // 0012991D ret
    }
    c.eax = c.ecx;  // 0012991E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00129922 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129926 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129929 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012992B pop esi
    return Ret(c);  // 0012992C ret
}

// ScrField_Default_96F9883F (00129930): adds key 0x96F9883F to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_96F9883F(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00129930 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00129934 push esi
    Push(c, c.eax);  // 00129935 push eax
    CallAt(c, 0x0011DB20, 0x0012993B);  // 00129936 call 0x0011DB20
    c.esi = c.eax;  // 0012993B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012993D add esp, 0x04
    if (c.esi == 0) {  // 00129942 jnz 0x00129949
        c.esi = 0x922E94u;  // 00129944 mov esi, 0x922E94
    }
    Push(c, 0x96F9883Fu);  // 00129949 push 0x96F9883F
    c.ecx = c.esi;  // 0012994E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00129955);  // 00129950 call 0x0011DB70
    if (c.eax == 0) {  // 00129957 jnz 0x0012996B
        c.eax = R32(0x922EC0u);  // 00129959 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012995E push eax
        Push(c, 0x96F9883Fu);  // 0012995F push 0x96F9883F
        c.ecx = c.esi;  // 00129964 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012996B);  // 00129966 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012996B pop esi
    return Ret(c);  // 0012996C ret
}

// ScrField_IsSet_96F9883F (00129970): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x96F9883F there holds a defined value
void ScrField_IsSet_96F9883F(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00129970 push esi
    c.esi = R32(c.esp + 0xCu);  // 00129971 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00129975 push esi
    CallAt(c, R32(0x922214u), 0x0012997C);  // 00129976 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012997C add esp, 0x04
    if (c.eax != 0) {  // 00129981 jz 0x00129990
        Push(c, c.esi);  // 00129983 push esi
        CallAt(c, 0x0011DB20, 0x00129989);  // 00129984 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00129989 add esp, 0x04
        if (c.eax != 0) goto loc_00129999;  // 0012998E jnz 0x00129999
    }
    c.eax = R32(c.esp + 0x8u);  // 00129990 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00129994 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00129997 pop esi
    return Ret(c);  // 00129998 ret
loc_00129999:
    Push(c, 0x96F9883Fu);  // 00129999 push 0x96F9883F
    c.ecx = c.eax;  // 0012999E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001299A5);  // 001299A0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001299A7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001299AD jz 0x001299BE
        c.eax = R32(c.eax);  // 001299AF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 001299B3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001299B7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001299BA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001299BC pop esi
        return Ret(c);  // 001299BD ret
    }
    c.eax = c.ecx;  // 001299BE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001299C2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001299C6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001299C9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001299CB pop esi
    return Ret(c);  // 001299CC ret
}

// ScrField_Default_AA7E54B7 (001299D0): adds key 0xAA7E54B7 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_AA7E54B7(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001299D0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001299D4 push esi
    Push(c, c.eax);  // 001299D5 push eax
    CallAt(c, 0x0011DB20, 0x001299DB);  // 001299D6 call 0x0011DB20
    c.esi = c.eax;  // 001299DB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001299DD add esp, 0x04
    if (c.esi == 0) {  // 001299E2 jnz 0x001299E9
        c.esi = 0x922E94u;  // 001299E4 mov esi, 0x922E94
    }
    Push(c, 0xAA7E54B7u);  // 001299E9 push 0xAA7E54B7
    c.ecx = c.esi;  // 001299EE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001299F5);  // 001299F0 call 0x0011DB70
    if (c.eax == 0) {  // 001299F7 jnz 0x00129A0B
        c.eax = R32(0x922EC0u);  // 001299F9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001299FE push eax
        Push(c, 0xAA7E54B7u);  // 001299FF push 0xAA7E54B7
        c.ecx = c.esi;  // 00129A04 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00129A0B);  // 00129A06 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00129A0B pop esi
    return Ret(c);  // 00129A0C ret
}

// ScrField_IsSet_AA7E54B7 (00129A10): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xAA7E54B7 there holds a defined value
void ScrField_IsSet_AA7E54B7(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00129A10 push esi
    c.esi = R32(c.esp + 0xCu);  // 00129A11 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00129A15 push esi
    CallAt(c, R32(0x922214u), 0x00129A1C);  // 00129A16 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00129A1C add esp, 0x04
    if (c.eax != 0) {  // 00129A21 jz 0x00129A30
        Push(c, c.esi);  // 00129A23 push esi
        CallAt(c, 0x0011DB20, 0x00129A29);  // 00129A24 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00129A29 add esp, 0x04
        if (c.eax != 0) goto loc_00129A39;  // 00129A2E jnz 0x00129A39
    }
    c.eax = R32(c.esp + 0x8u);  // 00129A30 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00129A34 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00129A37 pop esi
    return Ret(c);  // 00129A38 ret
loc_00129A39:
    Push(c, 0xAA7E54B7u);  // 00129A39 push 0xAA7E54B7
    c.ecx = c.eax;  // 00129A3E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00129A45);  // 00129A40 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00129A47 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00129A4D jz 0x00129A5E
        c.eax = R32(c.eax);  // 00129A4F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00129A53 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129A57 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129A5A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00129A5C pop esi
        return Ret(c);  // 00129A5D ret
    }
    c.eax = c.ecx;  // 00129A5E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00129A62 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129A66 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129A69 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00129A6B pop esi
    return Ret(c);  // 00129A6C ret
}

// ScrField_Default_DEDBF624 (00129A70): adds key 0xDEDBF624 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_DEDBF624(X86Context& c) {
    Push(c, c.ecx);  // 00129A70 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00129A71 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00129A75 push esi
    Push(c, c.eax);  // 00129A76 push eax
    CallAt(c, 0x0011DB20, 0x00129A7C);  // 00129A77 call 0x0011DB20
    c.esi = c.eax;  // 00129A7C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00129A7E add esp, 0x04
    if (c.esi == 0) {  // 00129A83 jnz 0x00129A8A
        c.esi = 0x922E94u;  // 00129A85 mov esi, 0x922E94
    }
    Push(c, 0xDEDBF624u);  // 00129A8A push 0xDEDBF624
    c.ecx = c.esi;  // 00129A8F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00129A96);  // 00129A91 call 0x0011DB70
    if (c.eax == 0) {  // 00129A98 jnz 0x00129AB5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00129A9A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00129AA0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00129AA4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00129AA8 push edx
        Push(c, 0xDEDBF624u);  // 00129AA9 push 0xDEDBF624
        c.ecx = c.esi;  // 00129AAE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00129AB5);  // 00129AB0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00129AB5 pop esi
    c.ecx = Pop(c);  // 00129AB6 pop ecx
    return Ret(c);  // 00129AB7 ret
}

// ScrField_IsSet_DEDBF624 (00129AC0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xDEDBF624 there holds a defined value
void ScrField_IsSet_DEDBF624(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00129AC0 push esi
    c.esi = R32(c.esp + 0xCu);  // 00129AC1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00129AC5 push esi
    CallAt(c, R32(0x922214u), 0x00129ACC);  // 00129AC6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00129ACC add esp, 0x04
    if (c.eax != 0) {  // 00129AD1 jz 0x00129AE0
        Push(c, c.esi);  // 00129AD3 push esi
        CallAt(c, 0x0011DB20, 0x00129AD9);  // 00129AD4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00129AD9 add esp, 0x04
        if (c.eax != 0) goto loc_00129AE9;  // 00129ADE jnz 0x00129AE9
    }
    c.eax = R32(c.esp + 0x8u);  // 00129AE0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00129AE4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00129AE7 pop esi
    return Ret(c);  // 00129AE8 ret
loc_00129AE9:
    Push(c, 0xDEDBF624u);  // 00129AE9 push 0xDEDBF624
    c.ecx = c.eax;  // 00129AEE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00129AF5);  // 00129AF0 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00129AF7 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 00129AFD jz 0x00129B0E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00129AFF mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 00129B03 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129B07 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129B0A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00129B0C pop esi
        return Ret(c);  // 00129B0D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 00129B0E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 00129B12 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129B16 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129B19 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00129B1B pop esi
    return Ret(c);  // 00129B1C ret
}

// ScrField_Default_B5B3A1F8 (00129B20): adds key 0xB5B3A1F8 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_B5B3A1F8(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00129B20 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00129B24 push esi
    Push(c, c.eax);  // 00129B25 push eax
    CallAt(c, 0x0011DB20, 0x00129B2B);  // 00129B26 call 0x0011DB20
    c.esi = c.eax;  // 00129B2B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00129B2D add esp, 0x04
    if (c.esi == 0) {  // 00129B32 jnz 0x00129B39
        c.esi = 0x922E94u;  // 00129B34 mov esi, 0x922E94
    }
    Push(c, 0xB5B3A1F8u);  // 00129B39 push 0xB5B3A1F8
    c.ecx = c.esi;  // 00129B3E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00129B45);  // 00129B40 call 0x0011DB70
    if (c.eax == 0) {  // 00129B47 jnz 0x00129B5B
        c.eax = R32(0x922EC0u);  // 00129B49 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00129B4E push eax
        Push(c, 0xB5B3A1F8u);  // 00129B4F push 0xB5B3A1F8
        c.ecx = c.esi;  // 00129B54 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00129B5B);  // 00129B56 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00129B5B pop esi
    return Ret(c);  // 00129B5C ret
}

// ScrField_IsSet_B5B3A1F8 (00129B60): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xB5B3A1F8 there holds a defined value
void ScrField_IsSet_B5B3A1F8(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00129B60 push esi
    c.esi = R32(c.esp + 0xCu);  // 00129B61 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00129B65 push esi
    CallAt(c, R32(0x922214u), 0x00129B6C);  // 00129B66 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00129B6C add esp, 0x04
    if (c.eax != 0) {  // 00129B71 jz 0x00129B80
        Push(c, c.esi);  // 00129B73 push esi
        CallAt(c, 0x0011DB20, 0x00129B79);  // 00129B74 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00129B79 add esp, 0x04
        if (c.eax != 0) goto loc_00129B89;  // 00129B7E jnz 0x00129B89
    }
    c.eax = R32(c.esp + 0x8u);  // 00129B80 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00129B84 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00129B87 pop esi
    return Ret(c);  // 00129B88 ret
loc_00129B89:
    Push(c, 0xB5B3A1F8u);  // 00129B89 push 0xB5B3A1F8
    c.ecx = c.eax;  // 00129B8E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00129B95);  // 00129B90 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00129B97 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00129B9D jz 0x00129BAE
        c.eax = R32(c.eax);  // 00129B9F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00129BA3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129BA7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129BAA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00129BAC pop esi
        return Ret(c);  // 00129BAD ret
    }
    c.eax = c.ecx;  // 00129BAE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00129BB2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129BB6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129BB9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00129BBB pop esi
    return Ret(c);  // 00129BBC ret
}

// ScrField_Default_2297B461 (00129CA0): adds key 0x2297B461 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined float when missing
void ScrField_Default_2297B461(X86Context& c) {
    Push(c, c.ecx);  // 00129CA0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00129CA1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00129CA5 push esi
    Push(c, c.eax);  // 00129CA6 push eax
    CallAt(c, 0x0011DB20, 0x00129CAC);  // 00129CA7 call 0x0011DB20
    c.esi = c.eax;  // 00129CAC mov esi, eax
    c.esp = c.esp + 0x4u;  // 00129CAE add esp, 0x04
    if (c.esi == 0) {  // 00129CB3 jnz 0x00129CBA
        c.esi = 0x922E94u;  // 00129CB5 mov esi, 0x922E94
    }
    Push(c, 0x2297B461u);  // 00129CBA push 0x2297B461
    c.ecx = c.esi;  // 00129CBF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00129CC6);  // 00129CC1 call 0x0011DB70
    if (c.eax == 0) {  // 00129CC8 jnz 0x00129CE9
        LoadSS(c, 0, R32(0x922EACu));  // 00129CCA movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00129CD2 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00129CD8 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 00129CDC push ecx
        Push(c, 0x2297B461u);  // 00129CDD push 0x2297B461
        c.ecx = c.esi;  // 00129CE2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00129CE9);  // 00129CE4 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00129CE9 pop esi
    c.ecx = Pop(c);  // 00129CEA pop ecx
    return Ret(c);  // 00129CEB ret
}

// ScrField_Default_C0F54BD1 (00129D80): adds key 0xC0F54BD1 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_C0F54BD1(X86Context& c) {
    Push(c, c.ecx);  // 00129D80 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00129D81 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00129D85 push esi
    Push(c, c.eax);  // 00129D86 push eax
    CallAt(c, 0x0011DB20, 0x00129D8C);  // 00129D87 call 0x0011DB20
    c.esi = c.eax;  // 00129D8C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00129D8E add esp, 0x04
    if (c.esi == 0) {  // 00129D93 jnz 0x00129D9A
        c.esi = 0x922E94u;  // 00129D95 mov esi, 0x922E94
    }
    Push(c, 0xC0F54BD1u);  // 00129D9A push 0xC0F54BD1
    c.ecx = c.esi;  // 00129D9F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00129DA6);  // 00129DA1 call 0x0011DB70
    if (c.eax == 0) {  // 00129DA8 jnz 0x00129DC5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00129DAA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00129DB0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00129DB4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00129DB8 push edx
        Push(c, 0xC0F54BD1u);  // 00129DB9 push 0xC0F54BD1
        c.ecx = c.esi;  // 00129DBE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00129DC5);  // 00129DC0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00129DC5 pop esi
    c.ecx = Pop(c);  // 00129DC6 pop ecx
    return Ret(c);  // 00129DC7 ret
}

// ScrField_IsSet_C0F54BD1 (00129DD0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xC0F54BD1 there holds a defined value
void ScrField_IsSet_C0F54BD1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00129DD0 push esi
    c.esi = R32(c.esp + 0xCu);  // 00129DD1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00129DD5 push esi
    CallAt(c, R32(0x922214u), 0x00129DDC);  // 00129DD6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00129DDC add esp, 0x04
    if (c.eax != 0) {  // 00129DE1 jz 0x00129DF0
        Push(c, c.esi);  // 00129DE3 push esi
        CallAt(c, 0x0011DB20, 0x00129DE9);  // 00129DE4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00129DE9 add esp, 0x04
        if (c.eax != 0) goto loc_00129DF9;  // 00129DEE jnz 0x00129DF9
    }
    c.eax = R32(c.esp + 0x8u);  // 00129DF0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00129DF4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00129DF7 pop esi
    return Ret(c);  // 00129DF8 ret
loc_00129DF9:
    Push(c, 0xC0F54BD1u);  // 00129DF9 push 0xC0F54BD1
    c.ecx = c.eax;  // 00129DFE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00129E05);  // 00129E00 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00129E07 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 00129E0D jz 0x00129E1E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00129E0F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 00129E13 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129E17 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129E1A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00129E1C pop esi
        return Ret(c);  // 00129E1D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 00129E1E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 00129E22 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129E26 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129E29 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00129E2B pop esi
    return Ret(c);  // 00129E2C ret
}

// ScrField_Default_56AED3DA (00129E30): adds key 0x56AED3DA to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_56AED3DA(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00129E30 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00129E34 push esi
    Push(c, c.eax);  // 00129E35 push eax
    CallAt(c, 0x0011DB20, 0x00129E3B);  // 00129E36 call 0x0011DB20
    c.esi = c.eax;  // 00129E3B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00129E3D add esp, 0x04
    if (c.esi == 0) {  // 00129E42 jnz 0x00129E49
        c.esi = 0x922E94u;  // 00129E44 mov esi, 0x922E94
    }
    Push(c, 0x56AED3DAu);  // 00129E49 push 0x56AED3DA
    c.ecx = c.esi;  // 00129E4E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00129E55);  // 00129E50 call 0x0011DB70
    if (c.eax == 0) {  // 00129E57 jnz 0x00129E6B
        c.eax = R32(0x922EC0u);  // 00129E59 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00129E5E push eax
        Push(c, 0x56AED3DAu);  // 00129E5F push 0x56AED3DA
        c.ecx = c.esi;  // 00129E64 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00129E6B);  // 00129E66 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00129E6B pop esi
    return Ret(c);  // 00129E6C ret
}

// ScrField_IsSet_56AED3DA (00129E70): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x56AED3DA there holds a defined value
void ScrField_IsSet_56AED3DA(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00129E70 push esi
    c.esi = R32(c.esp + 0xCu);  // 00129E71 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00129E75 push esi
    CallAt(c, R32(0x922214u), 0x00129E7C);  // 00129E76 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00129E7C add esp, 0x04
    if (c.eax != 0) {  // 00129E81 jz 0x00129E90
        Push(c, c.esi);  // 00129E83 push esi
        CallAt(c, 0x0011DB20, 0x00129E89);  // 00129E84 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00129E89 add esp, 0x04
        if (c.eax != 0) goto loc_00129E99;  // 00129E8E jnz 0x00129E99
    }
    c.eax = R32(c.esp + 0x8u);  // 00129E90 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00129E94 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00129E97 pop esi
    return Ret(c);  // 00129E98 ret
loc_00129E99:
    Push(c, 0x56AED3DAu);  // 00129E99 push 0x56AED3DA
    c.ecx = c.eax;  // 00129E9E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00129EA5);  // 00129EA0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00129EA7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00129EAD jz 0x00129EBE
        c.eax = R32(c.eax);  // 00129EAF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00129EB3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129EB7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129EBA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00129EBC pop esi
        return Ret(c);  // 00129EBD ret
    }
    c.eax = c.ecx;  // 00129EBE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00129EC2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129EC6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129EC9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00129ECB pop esi
    return Ret(c);  // 00129ECC ret
}

// ScrField_Default_4AF51227 (00129FB0): adds key 0x4AF51227 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_4AF51227(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00129FB0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00129FB4 push esi
    Push(c, c.eax);  // 00129FB5 push eax
    CallAt(c, 0x0011DB20, 0x00129FBB);  // 00129FB6 call 0x0011DB20
    c.esi = c.eax;  // 00129FBB mov esi, eax
    c.esp = c.esp + 0x4u;  // 00129FBD add esp, 0x04
    if (c.esi == 0) {  // 00129FC2 jnz 0x00129FC9
        c.esi = 0x922E94u;  // 00129FC4 mov esi, 0x922E94
    }
    Push(c, 0x4AF51227u);  // 00129FC9 push 0x4AF51227
    c.ecx = c.esi;  // 00129FCE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00129FD5);  // 00129FD0 call 0x0011DB70
    if (c.eax == 0) {  // 00129FD7 jnz 0x00129FEB
        c.eax = R32(0x922EC0u);  // 00129FD9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00129FDE push eax
        Push(c, 0x4AF51227u);  // 00129FDF push 0x4AF51227
        c.ecx = c.esi;  // 00129FE4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00129FEB);  // 00129FE6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00129FEB pop esi
    return Ret(c);  // 00129FEC ret
}

// ScrField_IsSet_4AF51227 (00129FF0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x4AF51227 there holds a defined value
void ScrField_IsSet_4AF51227(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00129FF0 push esi
    c.esi = R32(c.esp + 0xCu);  // 00129FF1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00129FF5 push esi
    CallAt(c, R32(0x922214u), 0x00129FFC);  // 00129FF6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00129FFC add esp, 0x04
    if (c.eax != 0) {  // 0012A001 jz 0x0012A010
        Push(c, c.esi);  // 0012A003 push esi
        CallAt(c, 0x0011DB20, 0x0012A009);  // 0012A004 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A009 add esp, 0x04
        if (c.eax != 0) goto loc_0012A019;  // 0012A00E jnz 0x0012A019
    }
    c.eax = R32(c.esp + 0x8u);  // 0012A010 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012A014 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A017 pop esi
    return Ret(c);  // 0012A018 ret
loc_0012A019:
    Push(c, 0x4AF51227u);  // 0012A019 push 0x4AF51227
    c.ecx = c.eax;  // 0012A01E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012A025);  // 0012A020 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012A027 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012A02D jz 0x0012A03E
        c.eax = R32(c.eax);  // 0012A02F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012A033 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012A037 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A03A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012A03C pop esi
        return Ret(c);  // 0012A03D ret
    }
    c.eax = c.ecx;  // 0012A03E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012A042 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012A046 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A049 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A04B pop esi
    return Ret(c);  // 0012A04C ret
}

// ScrField_Default_4C9E9556 (0012A050): adds key 0x4C9E9556 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_4C9E9556(X86Context& c) {
    Push(c, c.ecx);  // 0012A050 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012A051 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012A055 push esi
    Push(c, c.eax);  // 0012A056 push eax
    CallAt(c, 0x0011DB20, 0x0012A05C);  // 0012A057 call 0x0011DB20
    c.esi = c.eax;  // 0012A05C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012A05E add esp, 0x04
    if (c.esi == 0) {  // 0012A063 jnz 0x0012A06A
        c.esi = 0x922E94u;  // 0012A065 mov esi, 0x922E94
    }
    Push(c, 0x4C9E9556u);  // 0012A06A push 0x4C9E9556
    c.ecx = c.esi;  // 0012A06F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012A076);  // 0012A071 call 0x0011DB70
    if (c.eax == 0) {  // 0012A078 jnz 0x0012A08F
        c.ecx = c.esp + 0x4u;  // 0012A07A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012A07E push ecx
        Push(c, 0x4C9E9556u);  // 0012A07F push 0x4C9E9556
        c.ecx = c.esi;  // 0012A084 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012A086 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012A08F);  // 0012A08A call 0x00458E10
    }
    c.esi = Pop(c);  // 0012A08F pop esi
    c.ecx = Pop(c);  // 0012A090 pop ecx
    return Ret(c);  // 0012A091 ret
}

// ScrField_IsSet_4C9E9556 (0012A0A0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x4C9E9556 there holds a defined value
void ScrField_IsSet_4C9E9556(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012A0A0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012A0A1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012A0A5 push esi
    CallAt(c, R32(0x922214u), 0x0012A0AC);  // 0012A0A6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A0AC add esp, 0x04
    if (c.eax != 0) {  // 0012A0B1 jz 0x0012A0C0
        Push(c, c.esi);  // 0012A0B3 push esi
        CallAt(c, 0x0011DB20, 0x0012A0B9);  // 0012A0B4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A0B9 add esp, 0x04
        if (c.eax != 0) goto loc_0012A0C9;  // 0012A0BE jnz 0x0012A0C9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012A0C0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012A0C4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A0C7 pop esi
    return Ret(c);  // 0012A0C8 ret
loc_0012A0C9:
    Push(c, 0x4C9E9556u);  // 0012A0C9 push 0x4C9E9556
    c.ecx = c.eax;  // 0012A0CE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012A0D5);  // 0012A0D0 call 0x0011DB70
    if (c.eax != 0) {  // 0012A0D7 jz 0x0012A0DD
        c.eax = R32(c.eax);  // 0012A0D9 mov eax, [eax]
        goto loc_0012A0DF;  // 0012A0DB jmp 0x0012A0DF
    }
    c.eax = 0u;  // 0012A0DD xor eax, eax
loc_0012A0DF:
    Push(c, c.eax);  // 0012A0DF push eax
    CallAt(c, R32(0x922214u), 0x0012A0E6);  // 0012A0E0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A0E6 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012A0EB mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012A0EF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A0F2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A0F4 pop esi
    return Ret(c);  // 0012A0F5 ret
}

// ScrField_Default_78063481 (0012A100): adds key 0x78063481 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_78063481(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012A100 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012A104 push esi
    Push(c, c.eax);  // 0012A105 push eax
    CallAt(c, 0x0011DB20, 0x0012A10B);  // 0012A106 call 0x0011DB20
    c.esi = c.eax;  // 0012A10B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012A10D add esp, 0x04
    if (c.esi == 0) {  // 0012A112 jnz 0x0012A119
        c.esi = 0x922E94u;  // 0012A114 mov esi, 0x922E94
    }
    Push(c, 0x78063481u);  // 0012A119 push 0x78063481
    c.ecx = c.esi;  // 0012A11E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012A125);  // 0012A120 call 0x0011DB70
    if (c.eax == 0) {  // 0012A127 jnz 0x0012A13B
        c.eax = R32(0x922EC0u);  // 0012A129 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012A12E push eax
        Push(c, 0x78063481u);  // 0012A12F push 0x78063481
        c.ecx = c.esi;  // 0012A134 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012A13B);  // 0012A136 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012A13B pop esi
    return Ret(c);  // 0012A13C ret
}

// ScrField_IsSet_78063481 (0012A140): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x78063481 there holds a defined value
void ScrField_IsSet_78063481(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012A140 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012A141 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012A145 push esi
    CallAt(c, R32(0x922214u), 0x0012A14C);  // 0012A146 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A14C add esp, 0x04
    if (c.eax != 0) {  // 0012A151 jz 0x0012A160
        Push(c, c.esi);  // 0012A153 push esi
        CallAt(c, 0x0011DB20, 0x0012A159);  // 0012A154 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A159 add esp, 0x04
        if (c.eax != 0) goto loc_0012A169;  // 0012A15E jnz 0x0012A169
    }
    c.eax = R32(c.esp + 0x8u);  // 0012A160 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012A164 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A167 pop esi
    return Ret(c);  // 0012A168 ret
loc_0012A169:
    Push(c, 0x78063481u);  // 0012A169 push 0x78063481
    c.ecx = c.eax;  // 0012A16E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012A175);  // 0012A170 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012A177 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012A17D jz 0x0012A18E
        c.eax = R32(c.eax);  // 0012A17F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012A183 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012A187 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A18A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012A18C pop esi
        return Ret(c);  // 0012A18D ret
    }
    c.eax = c.ecx;  // 0012A18E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012A192 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012A196 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A199 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A19B pop esi
    return Ret(c);  // 0012A19C ret
}

// ScrField_Default_846E4EEA (0012A1A0): adds key 0x846E4EEA to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined vector when missing
void ScrField_Default_846E4EEA(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012A1A0 mov eax, [esp+0x04]
    c.esp = c.esp - 0xCu;  // 0012A1A4 sub esp, 0x0C
    Push(c, c.esi);  // 0012A1A7 push esi
    Push(c, c.eax);  // 0012A1A8 push eax
    CallAt(c, 0x0011DB20, 0x0012A1AE);  // 0012A1A9 call 0x0011DB20
    c.esi = c.eax;  // 0012A1AE mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012A1B0 add esp, 0x04
    if (c.esi == 0) {  // 0012A1B5 jnz 0x0012A1BC
        c.esi = 0x922E94u;  // 0012A1B7 mov esi, 0x922E94
    }
    Push(c, 0x846E4EEAu);  // 0012A1BC push 0x846E4EEA
    c.ecx = c.esi;  // 0012A1C1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012A1C8);  // 0012A1C3 call 0x0011DB70
    if (c.eax == 0) {  // 0012A1CA jnz 0x0012A1F7
        LoadSS(c, 0, R32(0x922EB8u));  // 0012A1CC movss xmm0, dword ptr [0x00922EB8]
        c.ecx = c.esp + 0x4u;  // 0012A1D4 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012A1D8 push ecx
        Push(c, 0x846E4EEAu);  // 0012A1D9 push 0x846E4EEA
        c.ecx = c.esi;  // 0012A1DE mov ecx, esi
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0012A1E0 movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0012A1E6 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0012A1EC movss [esp+0x14], xmm0
        CallAt(c, 0x005B41B0, 0x0012A1F7);  // 0012A1F2 call 0x005B41B0
    }
    c.eax = R32(c.eax);  // 0012A1F7 mov eax, [eax]
    c.esi = Pop(c);  // 0012A1F9 pop esi
    c.esp = c.esp + 0xCu;  // 0012A1FA add esp, 0x0C
    return Ret(c);  // 0012A1FD ret
}

// ScrField_IsSet_846E4EEA (0012A200): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x846E4EEA there holds a defined value
void ScrField_IsSet_846E4EEA(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 0012A200 sub esp, 0x0C
    Push(c, c.esi);  // 0012A203 push esi
    c.esi = R32(c.esp + 0x18u);  // 0012A204 mov esi, [esp+0x18]
    Push(c, c.esi);  // 0012A208 push esi
    CallAt(c, R32(0x922214u), 0x0012A20F);  // 0012A209 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A20F add esp, 0x04
    if (c.eax != 0) {  // 0012A214 jz 0x0012A223
        Push(c, c.esi);  // 0012A216 push esi
        CallAt(c, 0x0011DB20, 0x0012A21C);  // 0012A217 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A21C add esp, 0x04
        if (c.eax != 0) goto loc_0012A22F;  // 0012A221 jnz 0x0012A22F
    }
    c.eax = R32(c.esp + 0x14u);  // 0012A223 mov eax, [esp+0x14]
    W8(c.eax, uint8_t(0x0u));  // 0012A227 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A22A pop esi
    c.esp = c.esp + 0xCu;  // 0012A22B add esp, 0x0C
    return Ret(c);  // 0012A22E ret
loc_0012A22F:
    Push(c, 0x846E4EEAu);  // 0012A22F push 0x846E4EEA
    c.ecx = c.eax;  // 0012A234 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012A23B);  // 0012A236 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EB8u));  // 0012A23D movss xmm0, dword ptr [0x00922EB8]
    if (ua != 0) {  // 0012A245 jz 0x0012A271
        c.eax = R32(c.eax);  // 0012A247 mov eax, [eax]
        c.ecx = R32(c.eax);  // 0012A249 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0012A24B mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0012A24E mov eax, [eax+0x08]
        W32(c.esp + 0x4u, c.ecx);  // 0012A251 mov [esp+0x04], ecx
        LoadSS(c, 1, R32(c.esp + 0x4u));  // 0012A255 movss xmm1, dword ptr [esp+0x04]
        W32(c.esp + 0x8u, c.edx);  // 0012A25B mov [esp+0x08], edx
        LoadSS(c, 2, R32(c.esp + 0x8u));  // 0012A25F movss xmm2, dword ptr [esp+0x08]
        W32(c.esp + 0xCu, c.eax);  // 0012A265 mov [esp+0x0C], eax
        LoadSS(c, 3, R32(c.esp + 0xCu));  // 0012A269 movss xmm3, dword ptr [esp+0x0C]
        goto loc_0012A27A;  // 0012A26F jmp 0x0012A27A
    }
    c.xmm[1] = c.xmm[0];  // 0012A271 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 0012A274 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 0012A277 movaps xmm3, xmm0
loc_0012A27A:
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0012A27D lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012A2A7;  // 0012A281 jp 0x0012A2A7
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0012A286 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012A2A7;  // 0012A28A jp 0x0012A2A7
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[0].f[0]));  // 0012A28F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012A2A7;  // 0012A293 jp 0x0012A2A7
    c.eax = 0u;  // 0012A295 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x14u);  // 0012A299 mov eax, [esp+0x14]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012A29D setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A2A0 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A2A2 pop esi
    c.esp = c.esp + 0xCu;  // 0012A2A3 add esp, 0x0C
    return Ret(c);  // 0012A2A6 ret
loc_0012A2A7:
    c.eax = 0x1u;  // 0012A2A7 mov eax, 0x01
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x14u);  // 0012A2AE mov eax, [esp+0x14]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012A2B2 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A2B5 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A2B7 pop esi
    c.esp = c.esp + 0xCu;  // 0012A2B8 add esp, 0x0C
    return Ret(c);  // 0012A2BB ret
}

// ScrField_Default_CC045C84 (0012A2C0): adds key 0xCC045C84 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined vector when missing
void ScrField_Default_CC045C84(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012A2C0 mov eax, [esp+0x04]
    c.esp = c.esp - 0xCu;  // 0012A2C4 sub esp, 0x0C
    Push(c, c.esi);  // 0012A2C7 push esi
    Push(c, c.eax);  // 0012A2C8 push eax
    CallAt(c, 0x0011DB20, 0x0012A2CE);  // 0012A2C9 call 0x0011DB20
    c.esi = c.eax;  // 0012A2CE mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012A2D0 add esp, 0x04
    if (c.esi == 0) {  // 0012A2D5 jnz 0x0012A2DC
        c.esi = 0x922E94u;  // 0012A2D7 mov esi, 0x922E94
    }
    Push(c, 0xCC045C84u);  // 0012A2DC push 0xCC045C84
    c.ecx = c.esi;  // 0012A2E1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012A2E8);  // 0012A2E3 call 0x0011DB70
    if (c.eax == 0) {  // 0012A2EA jnz 0x0012A317
        LoadSS(c, 0, R32(0x922EB8u));  // 0012A2EC movss xmm0, dword ptr [0x00922EB8]
        c.ecx = c.esp + 0x4u;  // 0012A2F4 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012A2F8 push ecx
        Push(c, 0xCC045C84u);  // 0012A2F9 push 0xCC045C84
        c.ecx = c.esi;  // 0012A2FE mov ecx, esi
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0012A300 movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0012A306 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0012A30C movss [esp+0x14], xmm0
        CallAt(c, 0x005B41B0, 0x0012A317);  // 0012A312 call 0x005B41B0
    }
    c.eax = R32(c.eax);  // 0012A317 mov eax, [eax]
    c.esi = Pop(c);  // 0012A319 pop esi
    c.esp = c.esp + 0xCu;  // 0012A31A add esp, 0x0C
    return Ret(c);  // 0012A31D ret
}

// ScrField_IsSet_CC045C84 (0012A320): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xCC045C84 there holds a defined value
void ScrField_IsSet_CC045C84(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 0012A320 sub esp, 0x0C
    Push(c, c.esi);  // 0012A323 push esi
    c.esi = R32(c.esp + 0x18u);  // 0012A324 mov esi, [esp+0x18]
    Push(c, c.esi);  // 0012A328 push esi
    CallAt(c, R32(0x922214u), 0x0012A32F);  // 0012A329 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A32F add esp, 0x04
    if (c.eax != 0) {  // 0012A334 jz 0x0012A343
        Push(c, c.esi);  // 0012A336 push esi
        CallAt(c, 0x0011DB20, 0x0012A33C);  // 0012A337 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A33C add esp, 0x04
        if (c.eax != 0) goto loc_0012A34F;  // 0012A341 jnz 0x0012A34F
    }
    c.eax = R32(c.esp + 0x14u);  // 0012A343 mov eax, [esp+0x14]
    W8(c.eax, uint8_t(0x0u));  // 0012A347 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A34A pop esi
    c.esp = c.esp + 0xCu;  // 0012A34B add esp, 0x0C
    return Ret(c);  // 0012A34E ret
loc_0012A34F:
    Push(c, 0xCC045C84u);  // 0012A34F push 0xCC045C84
    c.ecx = c.eax;  // 0012A354 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012A35B);  // 0012A356 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EB8u));  // 0012A35D movss xmm0, dword ptr [0x00922EB8]
    if (ua != 0) {  // 0012A365 jz 0x0012A391
        c.eax = R32(c.eax);  // 0012A367 mov eax, [eax]
        c.ecx = R32(c.eax);  // 0012A369 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0012A36B mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0012A36E mov eax, [eax+0x08]
        W32(c.esp + 0x4u, c.ecx);  // 0012A371 mov [esp+0x04], ecx
        LoadSS(c, 1, R32(c.esp + 0x4u));  // 0012A375 movss xmm1, dword ptr [esp+0x04]
        W32(c.esp + 0x8u, c.edx);  // 0012A37B mov [esp+0x08], edx
        LoadSS(c, 2, R32(c.esp + 0x8u));  // 0012A37F movss xmm2, dword ptr [esp+0x08]
        W32(c.esp + 0xCu, c.eax);  // 0012A385 mov [esp+0x0C], eax
        LoadSS(c, 3, R32(c.esp + 0xCu));  // 0012A389 movss xmm3, dword ptr [esp+0x0C]
        goto loc_0012A39A;  // 0012A38F jmp 0x0012A39A
    }
    c.xmm[1] = c.xmm[0];  // 0012A391 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 0012A394 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 0012A397 movaps xmm3, xmm0
loc_0012A39A:
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0012A39D lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012A3C7;  // 0012A3A1 jp 0x0012A3C7
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0012A3A6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012A3C7;  // 0012A3AA jp 0x0012A3C7
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[0].f[0]));  // 0012A3AF lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012A3C7;  // 0012A3B3 jp 0x0012A3C7
    c.eax = 0u;  // 0012A3B5 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x14u);  // 0012A3B9 mov eax, [esp+0x14]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012A3BD setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A3C0 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A3C2 pop esi
    c.esp = c.esp + 0xCu;  // 0012A3C3 add esp, 0x0C
    return Ret(c);  // 0012A3C6 ret
loc_0012A3C7:
    c.eax = 0x1u;  // 0012A3C7 mov eax, 0x01
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x14u);  // 0012A3CE mov eax, [esp+0x14]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012A3D2 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A3D5 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A3D7 pop esi
    c.esp = c.esp + 0xCu;  // 0012A3D8 add esp, 0x0C
    return Ret(c);  // 0012A3DB ret
}

// ScrField_Default_B9766E80 (0012A3E0): adds key 0xB9766E80 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined vector when missing
void ScrField_Default_B9766E80(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012A3E0 mov eax, [esp+0x04]
    c.esp = c.esp - 0xCu;  // 0012A3E4 sub esp, 0x0C
    Push(c, c.esi);  // 0012A3E7 push esi
    Push(c, c.eax);  // 0012A3E8 push eax
    CallAt(c, 0x0011DB20, 0x0012A3EE);  // 0012A3E9 call 0x0011DB20
    c.esi = c.eax;  // 0012A3EE mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012A3F0 add esp, 0x04
    if (c.esi == 0) {  // 0012A3F5 jnz 0x0012A3FC
        c.esi = 0x922E94u;  // 0012A3F7 mov esi, 0x922E94
    }
    Push(c, 0xB9766E80u);  // 0012A3FC push 0xB9766E80
    c.ecx = c.esi;  // 0012A401 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012A408);  // 0012A403 call 0x0011DB70
    if (c.eax == 0) {  // 0012A40A jnz 0x0012A437
        LoadSS(c, 0, R32(0x922EB8u));  // 0012A40C movss xmm0, dword ptr [0x00922EB8]
        c.ecx = c.esp + 0x4u;  // 0012A414 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012A418 push ecx
        Push(c, 0xB9766E80u);  // 0012A419 push 0xB9766E80
        c.ecx = c.esi;  // 0012A41E mov ecx, esi
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0012A420 movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0012A426 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0012A42C movss [esp+0x14], xmm0
        CallAt(c, 0x005B41B0, 0x0012A437);  // 0012A432 call 0x005B41B0
    }
    c.eax = R32(c.eax);  // 0012A437 mov eax, [eax]
    c.esi = Pop(c);  // 0012A439 pop esi
    c.esp = c.esp + 0xCu;  // 0012A43A add esp, 0x0C
    return Ret(c);  // 0012A43D ret
}

// ScrField_IsSet_B9766E80 (0012A440): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xB9766E80 there holds a defined value
void ScrField_IsSet_B9766E80(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 0012A440 sub esp, 0x0C
    Push(c, c.esi);  // 0012A443 push esi
    c.esi = R32(c.esp + 0x18u);  // 0012A444 mov esi, [esp+0x18]
    Push(c, c.esi);  // 0012A448 push esi
    CallAt(c, R32(0x922214u), 0x0012A44F);  // 0012A449 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A44F add esp, 0x04
    if (c.eax != 0) {  // 0012A454 jz 0x0012A463
        Push(c, c.esi);  // 0012A456 push esi
        CallAt(c, 0x0011DB20, 0x0012A45C);  // 0012A457 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A45C add esp, 0x04
        if (c.eax != 0) goto loc_0012A46F;  // 0012A461 jnz 0x0012A46F
    }
    c.eax = R32(c.esp + 0x14u);  // 0012A463 mov eax, [esp+0x14]
    W8(c.eax, uint8_t(0x0u));  // 0012A467 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A46A pop esi
    c.esp = c.esp + 0xCu;  // 0012A46B add esp, 0x0C
    return Ret(c);  // 0012A46E ret
loc_0012A46F:
    Push(c, 0xB9766E80u);  // 0012A46F push 0xB9766E80
    c.ecx = c.eax;  // 0012A474 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012A47B);  // 0012A476 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EB8u));  // 0012A47D movss xmm0, dword ptr [0x00922EB8]
    if (ua != 0) {  // 0012A485 jz 0x0012A4B1
        c.eax = R32(c.eax);  // 0012A487 mov eax, [eax]
        c.ecx = R32(c.eax);  // 0012A489 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0012A48B mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0012A48E mov eax, [eax+0x08]
        W32(c.esp + 0x4u, c.ecx);  // 0012A491 mov [esp+0x04], ecx
        LoadSS(c, 1, R32(c.esp + 0x4u));  // 0012A495 movss xmm1, dword ptr [esp+0x04]
        W32(c.esp + 0x8u, c.edx);  // 0012A49B mov [esp+0x08], edx
        LoadSS(c, 2, R32(c.esp + 0x8u));  // 0012A49F movss xmm2, dword ptr [esp+0x08]
        W32(c.esp + 0xCu, c.eax);  // 0012A4A5 mov [esp+0x0C], eax
        LoadSS(c, 3, R32(c.esp + 0xCu));  // 0012A4A9 movss xmm3, dword ptr [esp+0x0C]
        goto loc_0012A4BA;  // 0012A4AF jmp 0x0012A4BA
    }
    c.xmm[1] = c.xmm[0];  // 0012A4B1 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 0012A4B4 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 0012A4B7 movaps xmm3, xmm0
loc_0012A4BA:
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0012A4BD lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012A4E7;  // 0012A4C1 jp 0x0012A4E7
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0012A4C6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012A4E7;  // 0012A4CA jp 0x0012A4E7
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[0].f[0]));  // 0012A4CF lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012A4E7;  // 0012A4D3 jp 0x0012A4E7
    c.eax = 0u;  // 0012A4D5 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x14u);  // 0012A4D9 mov eax, [esp+0x14]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012A4DD setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A4E0 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A4E2 pop esi
    c.esp = c.esp + 0xCu;  // 0012A4E3 add esp, 0x0C
    return Ret(c);  // 0012A4E6 ret
loc_0012A4E7:
    c.eax = 0x1u;  // 0012A4E7 mov eax, 0x01
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x14u);  // 0012A4EE mov eax, [esp+0x14]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012A4F2 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A4F5 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A4F7 pop esi
    c.esp = c.esp + 0xCu;  // 0012A4F8 add esp, 0x0C
    return Ret(c);  // 0012A4FB ret
}

// ScrField_IsSet_6FF72745 (0012A560): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x6FF72745 there holds a defined value
void ScrField_IsSet_6FF72745(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 0012A560 sub esp, 0x0C
    Push(c, c.esi);  // 0012A563 push esi
    c.esi = R32(c.esp + 0x18u);  // 0012A564 mov esi, [esp+0x18]
    Push(c, c.esi);  // 0012A568 push esi
    CallAt(c, R32(0x922214u), 0x0012A56F);  // 0012A569 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A56F add esp, 0x04
    if (c.eax != 0) {  // 0012A574 jz 0x0012A583
        Push(c, c.esi);  // 0012A576 push esi
        CallAt(c, 0x0011DB20, 0x0012A57C);  // 0012A577 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A57C add esp, 0x04
        if (c.eax != 0) goto loc_0012A58F;  // 0012A581 jnz 0x0012A58F
    }
    c.eax = R32(c.esp + 0x14u);  // 0012A583 mov eax, [esp+0x14]
    W8(c.eax, uint8_t(0x0u));  // 0012A587 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A58A pop esi
    c.esp = c.esp + 0xCu;  // 0012A58B add esp, 0x0C
    return Ret(c);  // 0012A58E ret
loc_0012A58F:
    Push(c, 0x6FF72745u);  // 0012A58F push 0x6FF72745
    c.ecx = c.eax;  // 0012A594 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012A59B);  // 0012A596 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EB8u));  // 0012A59D movss xmm0, dword ptr [0x00922EB8]
    if (ua != 0) {  // 0012A5A5 jz 0x0012A5D1
        c.eax = R32(c.eax);  // 0012A5A7 mov eax, [eax]
        c.ecx = R32(c.eax);  // 0012A5A9 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0012A5AB mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0012A5AE mov eax, [eax+0x08]
        W32(c.esp + 0x4u, c.ecx);  // 0012A5B1 mov [esp+0x04], ecx
        LoadSS(c, 1, R32(c.esp + 0x4u));  // 0012A5B5 movss xmm1, dword ptr [esp+0x04]
        W32(c.esp + 0x8u, c.edx);  // 0012A5BB mov [esp+0x08], edx
        LoadSS(c, 2, R32(c.esp + 0x8u));  // 0012A5BF movss xmm2, dword ptr [esp+0x08]
        W32(c.esp + 0xCu, c.eax);  // 0012A5C5 mov [esp+0x0C], eax
        LoadSS(c, 3, R32(c.esp + 0xCu));  // 0012A5C9 movss xmm3, dword ptr [esp+0x0C]
        goto loc_0012A5DA;  // 0012A5CF jmp 0x0012A5DA
    }
    c.xmm[1] = c.xmm[0];  // 0012A5D1 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 0012A5D4 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 0012A5D7 movaps xmm3, xmm0
loc_0012A5DA:
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0012A5DD lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012A607;  // 0012A5E1 jp 0x0012A607
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0012A5E6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012A607;  // 0012A5EA jp 0x0012A607
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[0].f[0]));  // 0012A5EF lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012A607;  // 0012A5F3 jp 0x0012A607
    c.eax = 0u;  // 0012A5F5 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x14u);  // 0012A5F9 mov eax, [esp+0x14]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012A5FD setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A600 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A602 pop esi
    c.esp = c.esp + 0xCu;  // 0012A603 add esp, 0x0C
    return Ret(c);  // 0012A606 ret
loc_0012A607:
    c.eax = 0x1u;  // 0012A607 mov eax, 0x01
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x14u);  // 0012A60E mov eax, [esp+0x14]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012A612 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A615 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A617 pop esi
    c.esp = c.esp + 0xCu;  // 0012A618 add esp, 0x0C
    return Ret(c);  // 0012A61B ret
}

// ScrField_Default_6E688ECD (0012A620): adds key 0x6E688ECD to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_6E688ECD(X86Context& c) {
    Push(c, c.ecx);  // 0012A620 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012A621 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012A625 push esi
    Push(c, c.eax);  // 0012A626 push eax
    CallAt(c, 0x0011DB20, 0x0012A62C);  // 0012A627 call 0x0011DB20
    c.esi = c.eax;  // 0012A62C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012A62E add esp, 0x04
    if (c.esi == 0) {  // 0012A633 jnz 0x0012A63A
        c.esi = 0x922E94u;  // 0012A635 mov esi, 0x922E94
    }
    Push(c, 0x6E688ECDu);  // 0012A63A push 0x6E688ECD
    c.ecx = c.esi;  // 0012A63F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012A646);  // 0012A641 call 0x0011DB70
    if (c.eax == 0) {  // 0012A648 jnz 0x0012A65F
        c.ecx = c.esp + 0x4u;  // 0012A64A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012A64E push ecx
        Push(c, 0x6E688ECDu);  // 0012A64F push 0x6E688ECD
        c.ecx = c.esi;  // 0012A654 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012A656 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012A65F);  // 0012A65A call 0x00458E10
    }
    c.esi = Pop(c);  // 0012A65F pop esi
    c.ecx = Pop(c);  // 0012A660 pop ecx
    return Ret(c);  // 0012A661 ret
}

// ScrField_IsSet_6E688ECD (0012A670): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x6E688ECD there holds a defined value
void ScrField_IsSet_6E688ECD(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012A670 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012A671 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012A675 push esi
    CallAt(c, R32(0x922214u), 0x0012A67C);  // 0012A676 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A67C add esp, 0x04
    if (c.eax != 0) {  // 0012A681 jz 0x0012A690
        Push(c, c.esi);  // 0012A683 push esi
        CallAt(c, 0x0011DB20, 0x0012A689);  // 0012A684 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A689 add esp, 0x04
        if (c.eax != 0) goto loc_0012A699;  // 0012A68E jnz 0x0012A699
    }
    c.eax = R32(c.esp + 0x8u);  // 0012A690 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012A694 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A697 pop esi
    return Ret(c);  // 0012A698 ret
loc_0012A699:
    Push(c, 0x6E688ECDu);  // 0012A699 push 0x6E688ECD
    c.ecx = c.eax;  // 0012A69E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012A6A5);  // 0012A6A0 call 0x0011DB70
    if (c.eax != 0) {  // 0012A6A7 jz 0x0012A6AD
        c.eax = R32(c.eax);  // 0012A6A9 mov eax, [eax]
        goto loc_0012A6AF;  // 0012A6AB jmp 0x0012A6AF
    }
    c.eax = 0u;  // 0012A6AD xor eax, eax
loc_0012A6AF:
    Push(c, c.eax);  // 0012A6AF push eax
    CallAt(c, R32(0x922214u), 0x0012A6B6);  // 0012A6B0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A6B6 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012A6BB mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012A6BF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A6C2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A6C4 pop esi
    return Ret(c);  // 0012A6C5 ret
}

}  // namespace decomp

DECOMP_FUNC(00120000) { decomp::Nop_00120000(ctx); }
DECOMP_FUNC(00120010) { decomp::Nop_00120010(ctx); }
DECOMP_FUNC(00120020) { decomp::Nop_00120020(ctx); }
DECOMP_FUNC(001201C0) { decomp::Vec_IsAllMinusOne(ctx); }
DECOMP_FUNC(001201F0) { decomp::Ent_SetModelAndMove(ctx); }
DECOMP_FUNC(00120330) { decomp::Nop_00120330(ctx); }
DECOMP_FUNC(00120340) { decomp::Nop_00120340(ctx); }
DECOMP_FUNC(00120350) { decomp::Unwind_ReleaseStr_00120350(ctx); }
DECOMP_FUNC(00120360) { decomp::Unwind_ReleaseStr_00120360(ctx); }
DECOMP_FUNC(00120370) { decomp::Unwind_ReleaseStr_00120370(ctx); }
DECOMP_FUNC(00120380) { decomp::Nop_TwoStringArgs_120380(ctx); }
DECOMP_FUNC(001203D0) { decomp::Unwind_ReleaseStr_001203D0(ctx); }
DECOMP_FUNC(00120430) { decomp::Nop_00120430(ctx); }
DECOMP_FUNC(00120440) { decomp::Nop_00120440(ctx); }
DECOMP_FUNC(00120450) { decomp::Nop_00120450(ctx); }
DECOMP_FUNC(00120460) { decomp::Unwind_ReleaseStr_00120460(ctx); }
DECOMP_FUNC(00120470) { decomp::Nop_00120470(ctx); }
DECOMP_FUNC(00120480) { decomp::Unwind_ReleaseStr_00120480(ctx); }
DECOMP_FUNC(00120490) { decomp::Nop_00120490(ctx); }
DECOMP_FUNC(001204A0) { decomp::Flak_FillTypeParams(ctx); }
DECOMP_FUNC(00120580) { decomp::Ent_ShowOrHide(ctx); }
DECOMP_FUNC(00120830) { decomp::Nop_00120830(ctx); }
DECOMP_FUNC(00120840) { decomp::Nop_00120840(ctx); }
DECOMP_FUNC(00120850) { decomp::Nop_00120850(ctx); }
DECOMP_FUNC(00120B00) { decomp::Ent_DeleteOnSkill3(ctx); }
DECOMP_FUNC(00120E40) { decomp::Nop_00120E40(ctx); }
DECOMP_FUNC(00120E50) { decomp::Nop_00120E50(ctx); }
DECOMP_FUNC(00120E60) { decomp::Nop_00120E60(ctx); }
DECOMP_FUNC(00120FB0) { decomp::Trigger_WaitThenRun(ctx); }
DECOMP_FUNC(00120FF0) { decomp::Trigger_Wait(ctx); }
DECOMP_FUNC(00121310) { decomp::Nop_00121310(ctx); }
DECOMP_FUNC(00121320) { decomp::Turret_FireIfAlive_121320(ctx); }
DECOMP_FUNC(001213C0) { decomp::Turret_FireIfAliveQuiet_1213C0(ctx); }
DECOMP_FUNC(00121520) { decomp::Nop_00121520(ctx); }
DECOMP_FUNC(00121530) { decomp::Nop_00121530(ctx); }
DECOMP_FUNC(001216C0) { decomp::ScrThunk_181CE0_001216C0(ctx); }
DECOMP_FUNC(001216D0) { decomp::Stuka_Takeoff(ctx); }
DECOMP_FUNC(00121790) { decomp::Nop_00121790(ctx); }
DECOMP_FUNC(001217A0) { decomp::Nop_001217A0(ctx); }
DECOMP_FUNC(00121930) { decomp::ScrThunk_181CE0_00121930(ctx); }
DECOMP_FUNC(00121940) { decomp::Nop_00121940(ctx); }
DECOMP_FUNC(00121950) { decomp::Nop_00121950(ctx); }
DECOMP_FUNC(001219C0) { decomp::ScrThunk_181CE0_001219C0(ctx); }
DECOMP_FUNC(001219D0) { decomp::Turret_FireIfAliveQuiet_1219D0(ctx); }
DECOMP_FUNC(001219F0) { decomp::Nop_001219F0(ctx); }
DECOMP_FUNC(00121B30) { decomp::Vec_TraceDownOffset(ctx); }
DECOMP_FUNC(00121C60) { decomp::Nop_00121C60(ctx); }
DECOMP_FUNC(00121C70) { decomp::Nop_00121C70(ctx); }
DECOMP_FUNC(00121C80) { decomp::Nop_00121C80(ctx); }
DECOMP_FUNC(00121C90) { decomp::Nop_00121C90(ctx); }
DECOMP_FUNC(00121CA0) { decomp::Nop_00121CA0(ctx); }
DECOMP_FUNC(00121CB0) { decomp::Nop_00121CB0(ctx); }
DECOMP_FUNC(00121EC0) { decomp::Nop_00121EC0(ctx); }
DECOMP_FUNC(00122040) { decomp::Mine_DeathLine(ctx); }
DECOMP_FUNC(00122230) { decomp::Nop_00122230(ctx); }
DECOMP_FUNC(00122430) { decomp::Nop_00122430(ctx); }
DECOMP_FUNC(00122440) { decomp::Ent_NotifyExplode(ctx); }
DECOMP_FUNC(001225B0) { decomp::Ent_EndSequence(ctx); }
DECOMP_FUNC(00122A20) { decomp::Flakpanzer_LoopFastOn(ctx); }
DECOMP_FUNC(00122A60) { decomp::Ent_RestoreHealthOnDamage(ctx); }
DECOMP_FUNC(00122AC0) { decomp::Nop_00122AC0(ctx); }
DECOMP_FUNC(00122AD0) { decomp::Turret_FireIfAliveQuiet_122AD0(ctx); }
DECOMP_FUNC(00122CF0) { decomp::Ent_Delete_122CF0(ctx); }
DECOMP_FUNC(00122D00) { decomp::Nop_00122D00(ctx); }
DECOMP_FUNC(00122D10) { decomp::Turret_FireIfAlive_122D10(ctx); }
DECOMP_FUNC(00122DB0) { decomp::Nop_00122DB0(ctx); }
DECOMP_FUNC(00122F40) { decomp::ScrThunk_181CE0_00122F40(ctx); }
DECOMP_FUNC(001233F0) { decomp::Vec_MakeY(ctx); }
DECOMP_FUNC(00123430) { decomp::Vec_MakeXY(ctx); }
DECOMP_FUNC(00123660) { decomp::Nop_00123660(ctx); }
DECOMP_FUNC(00123BE0) { decomp::Turret_FireIfAliveQuiet_123BE0(ctx); }
DECOMP_FUNC(00123D60) { decomp::Nop_00123D60(ctx); }
DECOMP_FUNC(00123F00) { decomp::Ent_MoveAndRandomRotate(ctx); }
DECOMP_FUNC(00124720) { decomp::TankGlobals_GetSet(ctx); }
DECOMP_FUNC(00124A00) { decomp::TankGlobals_GetSet2(ctx); }
DECOMP_FUNC(00124CF0) { decomp::Ent_SpawnTimed(ctx); }
DECOMP_FUNC(00124F70) { decomp::Vec_TraceDownOffset2(ctx); }
DECOMP_FUNC(00125060) { decomp::Ent_DeleteAndCount(ctx); }
DECOMP_FUNC(00125280) { decomp::Nop_00125280(ctx); }
DECOMP_FUNC(00127D30) { decomp::Turret_FireLoop_127D30(ctx); }
DECOMP_FUNC(00127DB0) { decomp::Turret_FireLoop_127DB0(ctx); }
DECOMP_FUNC(00128360) { decomp::Ent_SetModelAndAdjustOrigin(ctx); }
DECOMP_FUNC(00128640) { decomp::Ent_GetPosAndRun(ctx); }
DECOMP_FUNC(001286F0) { decomp::Ent_SetHealthDefault600(ctx); }
DECOMP_FUNC(00128720) { decomp::Turret_FireLoopQuiet_128720(ctx); }
DECOMP_FUNC(00128780) { decomp::Turret_FireLoopQuiet_128780(ctx); }
DECOMP_FUNC(00128860) { decomp::Turret_FireLoop_128860(ctx); }
DECOMP_FUNC(00128EB0) { decomp::Ent_Call123670(ctx); }
DECOMP_FUNC(00128EF0) { decomp::Ent_Call123900(ctx); }
DECOMP_FUNC(00129180) { decomp::ScrField_Slot_E6F61FA4(ctx); }
DECOMP_FUNC(001291B0) { decomp::ScrField_IsSet_E6F61FA4(ctx); }
DECOMP_FUNC(001292F0) { decomp::ScrField_IsSet_7F3C9F90(ctx); }
DECOMP_FUNC(001293A0) { decomp::ScrField_IsSet_19738AF8(ctx); }
DECOMP_FUNC(00129400) { decomp::ScrField_Default_59CB9DD1(ctx); }
DECOMP_FUNC(00129440) { decomp::ScrField_IsSet_59CB9DD1(ctx); }
DECOMP_FUNC(001294A0) { decomp::ScrField_Slot_46861906(ctx); }
DECOMP_FUNC(001294D0) { decomp::ScrField_IsSet_46861906(ctx); }
DECOMP_FUNC(00129530) { decomp::ScrField_Default_25BF26C6(ctx); }
DECOMP_FUNC(00129580) { decomp::ScrField_IsSet_25BF26C6(ctx); }
DECOMP_FUNC(00129610) { decomp::ScrField_Slot_55576ED6(ctx); }
DECOMP_FUNC(00129640) { decomp::ScrField_IsSet_55576ED6(ctx); }
DECOMP_FUNC(001296A0) { decomp::ScrField_Default_846E35F4(ctx); }
DECOMP_FUNC(00129740) { decomp::ScrField_Default_C0F54BD4(ctx); }
DECOMP_FUNC(00129790) { decomp::ScrField_IsSet_C0F54BD4(ctx); }
DECOMP_FUNC(001297F0) { decomp::ScrField_Default_9A652FCD(ctx); }
DECOMP_FUNC(00129890) { decomp::ScrField_Default_DE065107(ctx); }
DECOMP_FUNC(001298D0) { decomp::ScrField_IsSet_DE065107(ctx); }
DECOMP_FUNC(00129930) { decomp::ScrField_Default_96F9883F(ctx); }
DECOMP_FUNC(00129970) { decomp::ScrField_IsSet_96F9883F(ctx); }
DECOMP_FUNC(001299D0) { decomp::ScrField_Default_AA7E54B7(ctx); }
DECOMP_FUNC(00129A10) { decomp::ScrField_IsSet_AA7E54B7(ctx); }
DECOMP_FUNC(00129A70) { decomp::ScrField_Default_DEDBF624(ctx); }
DECOMP_FUNC(00129AC0) { decomp::ScrField_IsSet_DEDBF624(ctx); }
DECOMP_FUNC(00129B20) { decomp::ScrField_Default_B5B3A1F8(ctx); }
DECOMP_FUNC(00129B60) { decomp::ScrField_IsSet_B5B3A1F8(ctx); }
DECOMP_FUNC(00129CA0) { decomp::ScrField_Default_2297B461(ctx); }
DECOMP_FUNC(00129D80) { decomp::ScrField_Default_C0F54BD1(ctx); }
DECOMP_FUNC(00129DD0) { decomp::ScrField_IsSet_C0F54BD1(ctx); }
DECOMP_FUNC(00129E30) { decomp::ScrField_Default_56AED3DA(ctx); }
DECOMP_FUNC(00129E70) { decomp::ScrField_IsSet_56AED3DA(ctx); }
DECOMP_FUNC(00129FB0) { decomp::ScrField_Default_4AF51227(ctx); }
DECOMP_FUNC(00129FF0) { decomp::ScrField_IsSet_4AF51227(ctx); }
DECOMP_FUNC(0012A050) { decomp::ScrField_Default_4C9E9556(ctx); }
DECOMP_FUNC(0012A0A0) { decomp::ScrField_IsSet_4C9E9556(ctx); }
DECOMP_FUNC(0012A100) { decomp::ScrField_Default_78063481(ctx); }
DECOMP_FUNC(0012A140) { decomp::ScrField_IsSet_78063481(ctx); }
DECOMP_FUNC(0012A1A0) { decomp::ScrField_Default_846E4EEA(ctx); }
DECOMP_FUNC(0012A200) { decomp::ScrField_IsSet_846E4EEA(ctx); }
DECOMP_FUNC(0012A2C0) { decomp::ScrField_Default_CC045C84(ctx); }
DECOMP_FUNC(0012A320) { decomp::ScrField_IsSet_CC045C84(ctx); }
DECOMP_FUNC(0012A3E0) { decomp::ScrField_Default_B9766E80(ctx); }
DECOMP_FUNC(0012A440) { decomp::ScrField_IsSet_B9766E80(ctx); }
DECOMP_FUNC(0012A560) { decomp::ScrField_IsSet_6FF72745(ctx); }
DECOMP_FUNC(0012A620) { decomp::ScrField_Default_6E688ECD(ctx); }
DECOMP_FUNC(0012A670) { decomp::ScrField_IsSet_6E688ECD(ctx); }
