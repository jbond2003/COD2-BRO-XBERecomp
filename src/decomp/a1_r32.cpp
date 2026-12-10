// Agent 1, round 32: small functions from 0x140090 to 0x15FEF0, more of the first missions' script code: script
// field slot getters and setters, vehicle set ups (the class name, health by skill, functor threads), script thread
// starts, and small callbacks that find an entity by name or forward undefined values to a callee.
// Named from what the code does.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Calls through the script interface (the
// function pointers at 0x922150..0x922F00) are indirect calls, as in the game.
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

// ScrField_Slot_C4813666 (00140090): the slot of key 0xC4813666 in the entity's script table (0x17C080 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_C4813666(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00140090 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00140094 push eax
    CallAt(c, 0x0011DB20, 0x0014009A);  // 00140095 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014009A add esp, 0x04
    if (c.eax == 0) {  // 0014009F jnz 0x001400A6
        c.eax = 0x922E94u;  // 001400A1 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 001400A6 push 0xC4813666
    c.ecx = c.eax;  // 001400AB mov ecx, eax
    CallAt(c, 0x0017C080, 0x001400B2);  // 001400AD call 0x0017C080
    return Ret(c);  // 001400B2 ret
}

// Mission_NamedEntSpawnSetLevelName (001417A0): finds the entity by name (0x1366B0) and, when valid (0x922214), runs Mission_SpawnSetLevelName (0x136900) with a string
void Mission_NamedEntSpawnSetLevelName(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001417A0 push 0xFFFFFFFF
    Push(c, 0x36C518u);  // 001417A2 push 0x36C518
    c.eax = R32(c.fs_base);  // 001417A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001417AD push eax
    W32(c.fs_base, c.esp);  // 001417AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001417B5 push ecx
    Push(c, c.esi);  // 001417B6 push esi
    Push(c, c.ecx);  // 001417B7 push ecx
    c.eax = c.esp + 0x1Cu;  // 001417B8 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 001417BC mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 001417BE mov [esp+0x08], esp
    Push(c, c.eax);  // 001417C2 push eax
    W32(c.esp + 0x18u, 0x1u);  // 001417C3 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x001417D0);  // 001417CB call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 001417D0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 001417D4 push ecx
    CallAt(c, 0x001366B0, 0x001417DA);  // 001417D5 call 0x001366B0
    c.esi = R32(c.esp + 0xCu);  // 001417DA mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001417DE push esi
    CallAt(c, R32(0x922214u), 0x001417E5);  // 001417DF call [0x00922214]
    c.esp = c.esp + 0xCu;  // 001417E5 add esp, 0x0C
    if (c.eax != 0) {  // 001417EA jz 0x0014180E
        Push(c, c.ecx);  // 001417EC push ecx
        c.edx = c.esp + 0x20u;  // 001417ED lea edx, [esp+0x20]
        c.ecx = c.esp;  // 001417F1 mov ecx, esp
        W32(c.esp + 0x8u, c.esp);  // 001417F3 mov [esp+0x08], esp
        Push(c, c.edx);  // 001417F7 push edx
        CallAt(c, 0x0011D5E0, 0x001417FD);  // 001417F8 call 0x0011D5E0
        Push(c, c.ecx);  // 001417FD push ecx
        c.eax = c.esp;  // 001417FE mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 00141800 mov [esp+0x0C], esp
        W32(c.eax, c.esi);  // 00141804 mov [eax], esi
        CallAt(c, 0x00136900, 0x0014180B);  // 00141806 call 0x00136900
        c.esp = c.esp + 0x8u;  // 0014180B add esp, 0x08
    }
    c.ecx = c.esp + 0x18u;  // 0014180E lea ecx, [esp+0x18]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 00141812 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0014181C);  // 00141817 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0014181C lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00141820 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0014182D);  // 00141828 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0014182D mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00141831 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00141838 pop esi
    c.esp = c.esp + 0x10u;  // 00141839 add esp, 0x10
    return Ret(c);  // 0014183C ret
}

// Mission_CallPickTeamParams2 (00141840): forwards its arguments to Mission_PickTeamParams2 (0x1372B0) with the undefined float
void Mission_CallPickTeamParams2(X86Context& c) {
    Push(c, c.ecx);  // 00141840 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 00141841 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(c.esp + 0x18u);  // 00141849 mov ecx, [esp+0x18]
    W32(c.esp, c.xmm[0].u[0]);  // 0014184D movss [esp], xmm0
    c.eax = R32(c.esp);  // 00141852 mov eax, [esp]
    Push(c, c.eax);  // 00141855 push eax
    c.eax = R32(c.esp + 0x10u);  // 00141856 mov eax, [esp+0x10]
    Push(c, c.ecx);  // 0014185A push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0014185B mov ecx, [esp+0x18]
    c.esp = c.esp - 0xCu;  // 0014185F sub esp, 0x0C
    c.edx = c.esp;  // 00141862 mov edx, esp
    W32(c.edx, c.eax);  // 00141864 mov [edx], eax
    c.eax = R32(c.esp + 0x28u);  // 00141866 mov eax, [esp+0x28]
    W32(c.edx + 0x4u, c.ecx);  // 0014186A mov [edx+0x04], ecx
    Push(c, c.ecx);  // 0014186D push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0014186E mov ecx, [esp+0x20]
    W32(c.edx + 0x8u, c.eax);  // 00141872 mov [edx+0x08], eax
    c.eax = c.esp;  // 00141875 mov eax, esp
    W32(c.eax, c.ecx);  // 00141877 mov [eax], ecx
    CallAt(c, 0x001372B0, 0x0014187E);  // 00141879 call 0x001372B0
    c.esp = c.esp + 0x1Cu;  // 0014187E add esp, 0x1C
    return Ret(c);  // 00141881 ret
}

// Ent_SetHealth300StartLoop13A830 (00142FF0): sets health 300 (0x922B94) and starts 0x13A830 as a script thread on the entity (0x11A910)
void Ent_SetHealth300StartLoop13A830(X86Context& c) {
    Push(c, c.esi);  // 00142FF0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00142FF1 mov esi, [esp+0x08]
    Push(c, 0x12Cu);  // 00142FF5 push 0x12C
    Push(c, c.esi);  // 00142FFA push esi
    CallAt(c, R32(0x922B94u), 0x00143001);  // 00142FFB call [0x00922B94]
    c.esp = c.esp + 0x4u;  // 00143001 add esp, 0x04
    c.eax = c.esp;  // 00143004 mov eax, esp
    Push(c, 0x13A830u);  // 00143006 push 0x13A830
    Push(c, 0x0u);  // 0014300B push 0x00
    Push(c, 0x0u);  // 0014300D push 0x00
    Push(c, 0x0u);  // 0014300F push 0x00
    Push(c, 0x0u);  // 00143011 push 0x00
    W32(c.eax, c.esi);  // 00143013 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0014301A);  // 00143015 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0014301A add esp, 0x18
    c.esi = Pop(c);  // 0014301D pop esi
    return Ret(c);  // 0014301E ret
}

// Ent_SetHealth300StartLoop13AAA0 (00143430): sets health 300 (0x922B94) and starts 0x13AAA0 as a script thread on the entity (0x11A910)
void Ent_SetHealth300StartLoop13AAA0(X86Context& c) {
    Push(c, c.esi);  // 00143430 push esi
    c.esi = R32(c.esp + 0x8u);  // 00143431 mov esi, [esp+0x08]
    Push(c, 0x12Cu);  // 00143435 push 0x12C
    Push(c, c.esi);  // 0014343A push esi
    CallAt(c, R32(0x922B94u), 0x00143441);  // 0014343B call [0x00922B94]
    c.esp = c.esp + 0x4u;  // 00143441 add esp, 0x04
    c.eax = c.esp;  // 00143444 mov eax, esp
    Push(c, 0x13AAA0u);  // 00143446 push 0x13AAA0
    Push(c, 0x0u);  // 0014344B push 0x00
    Push(c, 0x0u);  // 0014344D push 0x00
    Push(c, 0x0u);  // 0014344F push 0x00
    Push(c, 0x0u);  // 00143451 push 0x00
    W32(c.eax, c.esi);  // 00143453 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0014345A);  // 00143455 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0014345A add esp, 0x18
    c.esi = Pop(c);  // 0014345D pop esi
    return Ret(c);  // 0014345E ret
}

// Mission_StartThread13D650 (00145000): starts 0x13D650 as a script thread (0x52CC30) with six of its arguments and releases the string argument
void Mission_StartThread13D650(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00145000 push 0xFFFFFFFF
    Push(c, 0x36C847u);  // 00145002 push 0x36C847
    c.eax = R32(c.fs_base);  // 00145007 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0014500D push eax
    W32(c.fs_base, c.esp);  // 0014500E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00145015 push ecx
    c.eax = c.esp + 0x2Cu;  // 00145016 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0014501A push eax
    c.ecx = c.esp + 0x2Cu;  // 0014501B lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0014501F push ecx
    c.edx = c.esp + 0x2Cu;  // 00145020 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00145024 push edx
    c.eax = c.esp + 0x2Cu;  // 00145025 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00145029 push eax
    c.ecx = c.esp + 0x2Cu;  // 0014502A lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0014502E push ecx
    c.edx = c.esp + 0x2Cu;  // 0014502F lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00145033 push edx
    Push(c, c.ecx);  // 00145034 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 00145035 mov ecx, [esp+0x30]
    c.eax = c.esp;  // 00145039 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0014503B mov [esp+0x1C], esp
    Push(c, 0x13D650u);  // 0014503F push 0x13D650
    Push(c, 0x0u);  // 00145044 push 0x00
    Push(c, 0x0u);  // 00145046 push 0x00
    Push(c, 0x0u);  // 00145048 push 0x00
    Push(c, 0x0u);  // 0014504A push 0x00
    W32(c.esp + 0x3Cu, 0x0u);  // 0014504C mov dword ptr [esp+0x3C], 0x00
    W32(c.eax, c.ecx);  // 00145054 mov [eax], ecx
    CallAt(c, 0x0052CC30, 0x0014505B);  // 00145056 call 0x0052CC30
    c.esp = c.esp + 0x30u;  // 0014505B add esp, 0x30
    c.ecx = c.esp + 0x2Cu;  // 0014505E lea ecx, [esp+0x2C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00145062 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0014506F);  // 0014506A call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0014506F mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00145073 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0014507A add esp, 0x10
    return Ret(c);  // 0014507D ret
}

// Mission_Call13F190_TagGunhull (00145CD0): calls 0x13F190 with the tag "tag_gunhull" and a string argument
void Mission_Call13F190_TagGunhull(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00145CD0 push 0xFFFFFFFF
    Push(c, 0x36C8FAu);  // 00145CD2 push 0x36C8FA
    c.eax = R32(c.fs_base);  // 00145CD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00145CDD push eax
    W32(c.fs_base, c.esp);  // 00145CDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00145CE5 sub esp, 0x08
    Push(c, c.ecx);  // 00145CE8 push ecx
    c.ecx = c.esp;  // 00145CE9 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00145CEB mov [esp+0x04], esp
    Push(c, 0x7F77F4u);  // 00145CEF push 0x7F77F4
    W32(c.esp + 0x18u, 0x0u);  // 00145CF4 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011EB50, 0x00145D01);  // 00145CFC call 0x0011EB50
    Push(c, c.ecx);  // 00145D01 push ecx
    c.eax = c.esp + 0x24u;  // 00145D02 lea eax, [esp+0x24]
    c.ecx = c.esp;  // 00145D06 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00145D08 mov [esp+0x0C], esp
    Push(c, c.eax);  // 00145D0C push eax
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00145D0D mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x00145D17);  // 00145D12 call 0x0011D5E0
    Push(c, c.ecx);  // 00145D17 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 00145D18 mov ecx, [esp+0x24]
    c.eax = c.esp;  // 00145D1C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00145D1E mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00145D22 mov [eax], ecx
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 00145D24 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0013F190, 0x00145D2E);  // 00145D29 call 0x0013F190
    c.esp = c.esp + 0xCu;  // 00145D2E add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 00145D31 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00145D35 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00145D42);  // 00145D3D call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00145D42 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00145D46 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00145D4D add esp, 0x14
    return Ret(c);  // 00145D50 ret
}

// ScrField_Slot_677E856B (00146420): the slot of key 0x677E856B in the entity's script table (0x17C280 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_677E856B(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146420 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146424 push eax
    CallAt(c, 0x0011DB20, 0x0014642A);  // 00146425 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014642A add esp, 0x04
    if (c.eax == 0) {  // 0014642F jnz 0x00146436
        c.eax = 0x922E94u;  // 00146431 mov eax, 0x922E94
    }
    Push(c, 0x677E856Bu);  // 00146436 push 0x677E856B
    c.ecx = c.eax;  // 0014643B mov ecx, eax
    CallAt(c, 0x0017C280, 0x00146442);  // 0014643D call 0x0017C280
    return Ret(c);  // 00146442 ret
}

// ScrField_Slot_DECA7F50 (001464C0): the slot of key 0xDECA7F50 in the entity's script table (0x45CD50 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_DECA7F50(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001464C0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 001464C4 push eax
    CallAt(c, 0x0011DB20, 0x001464CA);  // 001464C5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001464CA add esp, 0x04
    if (c.eax == 0) {  // 001464CF jnz 0x001464D6
        c.eax = 0x922E94u;  // 001464D1 mov eax, 0x922E94
    }
    Push(c, 0xDECA7F50u);  // 001464D6 push 0xDECA7F50
    c.ecx = c.eax;  // 001464DB mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001464E2);  // 001464DD call 0x0045CD50
    return Ret(c);  // 001464E2 ret
}

// ScrField_Slot_4F7C0A56 (00146560): the slot of key 0x4F7C0A56 in the entity's script table (0x602A40 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_4F7C0A56(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146560 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146564 push eax
    CallAt(c, 0x0011DB20, 0x0014656A);  // 00146565 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014656A add esp, 0x04
    if (c.eax == 0) {  // 0014656F jnz 0x00146576
        c.eax = 0x922E94u;  // 00146571 mov eax, 0x922E94
    }
    Push(c, 0x4F7C0A56u);  // 00146576 push 0x4F7C0A56
    c.ecx = c.eax;  // 0014657B mov ecx, eax
    CallAt(c, 0x00602A40, 0x00146582);  // 0014657D call 0x00602A40
    return Ret(c);  // 00146582 ret
}

// ScrField_Slot_C548BCB7 (00146600): the slot of key 0xC548BCB7 in the entity's script table (0x45CD50 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_C548BCB7(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146600 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146604 push eax
    CallAt(c, 0x0011DB20, 0x0014660A);  // 00146605 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014660A add esp, 0x04
    if (c.eax == 0) {  // 0014660F jnz 0x00146616
        c.eax = 0x922E94u;  // 00146611 mov eax, 0x922E94
    }
    Push(c, 0xC548BCB7u);  // 00146616 push 0xC548BCB7
    c.ecx = c.eax;  // 0014661B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00146622);  // 0014661D call 0x0045CD50
    return Ret(c);  // 00146622 ret
}

// ScrField_Slot_512D9463 (001466A0): the slot of key 0x512D9463 in the entity's script table (0x17C280 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_512D9463(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001466A0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 001466A4 push eax
    CallAt(c, 0x0011DB20, 0x001466AA);  // 001466A5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001466AA add esp, 0x04
    if (c.eax == 0) {  // 001466AF jnz 0x001466B6
        c.eax = 0x922E94u;  // 001466B1 mov eax, 0x922E94
    }
    Push(c, 0x512D9463u);  // 001466B6 push 0x512D9463
    c.ecx = c.eax;  // 001466BB mov ecx, eax
    CallAt(c, 0x0017C280, 0x001466C2);  // 001466BD call 0x0017C280
    return Ret(c);  // 001466C2 ret
}

// ScrField_Slot_B89AEC99 (00146740): the slot of key 0xB89AEC99 in the entity's script table (0x602A40 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_B89AEC99(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146740 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146744 push eax
    CallAt(c, 0x0011DB20, 0x0014674A);  // 00146745 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014674A add esp, 0x04
    if (c.eax == 0) {  // 0014674F jnz 0x00146756
        c.eax = 0x922E94u;  // 00146751 mov eax, 0x922E94
    }
    Push(c, 0xB89AEC99u);  // 00146756 push 0xB89AEC99
    c.ecx = c.eax;  // 0014675B mov ecx, eax
    CallAt(c, 0x00602A40, 0x00146762);  // 0014675D call 0x00602A40
    return Ret(c);  // 00146762 ret
}

// ScrField_Slot_AEAE4E0B (00146880): the slot of key 0xAEAE4E0B in the entity's script table (0x17C400 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_AEAE4E0B(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146880 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146884 push eax
    CallAt(c, 0x0011DB20, 0x0014688A);  // 00146885 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014688A add esp, 0x04
    if (c.eax == 0) {  // 0014688F jnz 0x00146896
        c.eax = 0x922E94u;  // 00146891 mov eax, 0x922E94
    }
    Push(c, 0xAEAE4E0Bu);  // 00146896 push 0xAEAE4E0B
    c.ecx = c.eax;  // 0014689B mov ecx, eax
    CallAt(c, 0x0017C400, 0x001468A2);  // 0014689D call 0x0017C400
    return Ret(c);  // 001468A2 ret
}

// ScrField_Slot_325B53 (00146920): the slot of key 0x325B53 in the entity's script table (0x45CD50 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_325B53(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146920 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146924 push eax
    CallAt(c, 0x0011DB20, 0x0014692A);  // 00146925 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014692A add esp, 0x04
    if (c.eax == 0) {  // 0014692F jnz 0x00146936
        c.eax = 0x922E94u;  // 00146931 mov eax, 0x922E94
    }
    Push(c, 0x325B53u);  // 00146936 push 0x325B53
    c.ecx = c.eax;  // 0014693B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00146942);  // 0014693D call 0x0045CD50
    return Ret(c);  // 00146942 ret
}

// ScrField_Slot_E337F297 (00146A60): the slot of key 0xE337F297 in the entity's script table (0x17C6C0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_E337F297(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146A60 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146A64 push eax
    CallAt(c, 0x0011DB20, 0x00146A6A);  // 00146A65 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00146A6A add esp, 0x04
    if (c.eax == 0) {  // 00146A6F jnz 0x00146A76
        c.eax = 0x922E94u;  // 00146A71 mov eax, 0x922E94
    }
    Push(c, 0xE337F297u);  // 00146A76 push 0xE337F297
    c.ecx = c.eax;  // 00146A7B mov ecx, eax
    CallAt(c, 0x0017C6C0, 0x00146A82);  // 00146A7D call 0x0017C6C0
    return Ret(c);  // 00146A82 ret
}

// ScrField_Slot_4CED49F6 (00146B00): the slot of key 0x4CED49F6 in the entity's script table (0x45CD50 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_4CED49F6(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146B00 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146B04 push eax
    CallAt(c, 0x0011DB20, 0x00146B0A);  // 00146B05 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00146B0A add esp, 0x04
    if (c.eax == 0) {  // 00146B0F jnz 0x00146B16
        c.eax = 0x922E94u;  // 00146B11 mov eax, 0x922E94
    }
    Push(c, 0x4CED49F6u);  // 00146B16 push 0x4CED49F6
    c.ecx = c.eax;  // 00146B1B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00146B22);  // 00146B1D call 0x0045CD50
    return Ret(c);  // 00146B22 ret
}

// ScrField_Slot_EF260D98 (00146BA0): the slot of key 0xEF260D98 in the entity's script table (0x45CD50 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_EF260D98(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146BA0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146BA4 push eax
    CallAt(c, 0x0011DB20, 0x00146BAA);  // 00146BA5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00146BAA add esp, 0x04
    if (c.eax == 0) {  // 00146BAF jnz 0x00146BB6
        c.eax = 0x922E94u;  // 00146BB1 mov eax, 0x922E94
    }
    Push(c, 0xEF260D98u);  // 00146BB6 push 0xEF260D98
    c.ecx = c.eax;  // 00146BBB mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00146BC2);  // 00146BBD call 0x0045CD50
    return Ret(c);  // 00146BC2 ret
}

// ScrField_Slot_E2A39A33 (00146C40): the slot of key 0xE2A39A33 in the entity's script table (0x45CD50 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_E2A39A33(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146C40 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146C44 push eax
    CallAt(c, 0x0011DB20, 0x00146C4A);  // 00146C45 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00146C4A add esp, 0x04
    if (c.eax == 0) {  // 00146C4F jnz 0x00146C56
        c.eax = 0x922E94u;  // 00146C51 mov eax, 0x922E94
    }
    Push(c, 0xE2A39A33u);  // 00146C56 push 0xE2A39A33
    c.ecx = c.eax;  // 00146C5B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00146C62);  // 00146C5D call 0x0045CD50
    return Ret(c);  // 00146C62 ret
}

// ScrField_Slot_E104FD5C (00146CE0): the slot of key 0xE104FD5C in the entity's script table (0x45CD50 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_E104FD5C(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146CE0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146CE4 push eax
    CallAt(c, 0x0011DB20, 0x00146CEA);  // 00146CE5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00146CEA add esp, 0x04
    if (c.eax == 0) {  // 00146CEF jnz 0x00146CF6
        c.eax = 0x922E94u;  // 00146CF1 mov eax, 0x922E94
    }
    Push(c, 0xE104FD5Cu);  // 00146CF6 push 0xE104FD5C
    c.ecx = c.eax;  // 00146CFB mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00146D02);  // 00146CFD call 0x0045CD50
    return Ret(c);  // 00146D02 ret
}

// ScrField_Slot_5C4CEB7 (00146D80): the slot of key 0x5C4CEB7 in the entity's script table (0x45CD50 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_5C4CEB7(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146D80 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146D84 push eax
    CallAt(c, 0x0011DB20, 0x00146D8A);  // 00146D85 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00146D8A add esp, 0x04
    if (c.eax == 0) {  // 00146D8F jnz 0x00146D96
        c.eax = 0x922E94u;  // 00146D91 mov eax, 0x922E94
    }
    Push(c, 0x5C4CEB7u);  // 00146D96 push 0x5C4CEB7
    c.ecx = c.eax;  // 00146D9B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00146DA2);  // 00146D9D call 0x0045CD50
    return Ret(c);  // 00146DA2 ret
}

// ScrField_Slot_9ECCE58A (00146E20): the slot of key 0x9ECCE58A in the entity's script table (0x45CD50 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_9ECCE58A(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146E20 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146E24 push eax
    CallAt(c, 0x0011DB20, 0x00146E2A);  // 00146E25 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00146E2A add esp, 0x04
    if (c.eax == 0) {  // 00146E2F jnz 0x00146E36
        c.eax = 0x922E94u;  // 00146E31 mov eax, 0x922E94
    }
    Push(c, 0x9ECCE58Au);  // 00146E36 push 0x9ECCE58A
    c.ecx = c.eax;  // 00146E3B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00146E42);  // 00146E3D call 0x0045CD50
    return Ret(c);  // 00146E42 ret
}

// ScrField_Slot_2CD69A2A (00146EC0): the slot of key 0x2CD69A2A in the entity's script table (0x17C660 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_2CD69A2A(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146EC0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146EC4 push eax
    CallAt(c, 0x0011DB20, 0x00146ECA);  // 00146EC5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00146ECA add esp, 0x04
    if (c.eax == 0) {  // 00146ECF jnz 0x00146ED6
        c.eax = 0x922E94u;  // 00146ED1 mov eax, 0x922E94
    }
    Push(c, 0x2CD69A2Au);  // 00146ED6 push 0x2CD69A2A
    c.ecx = c.eax;  // 00146EDB mov ecx, eax
    CallAt(c, 0x0017C660, 0x00146EE2);  // 00146EDD call 0x0017C660
    return Ret(c);  // 00146EE2 ret
}

// ScrField_Slot_B0996BDC (00146F60): the slot of key 0xB0996BDC in the entity's script table (0x45CD50 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_B0996BDC(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146F60 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146F64 push eax
    CallAt(c, 0x0011DB20, 0x00146F6A);  // 00146F65 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00146F6A add esp, 0x04
    if (c.eax == 0) {  // 00146F6F jnz 0x00146F76
        c.eax = 0x922E94u;  // 00146F71 mov eax, 0x922E94
    }
    Push(c, 0xB0996BDCu);  // 00146F76 push 0xB0996BDC
    c.ecx = c.eax;  // 00146F7B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00146F82);  // 00146F7D call 0x0045CD50
    return Ret(c);  // 00146F82 ret
}

// Mission_CallPickTeamParams2_Undef (00148C90): forwards to Mission_PickTeamParams2 (0x1372B0) with the undefined float twice
void Mission_CallPickTeamParams2_Undef(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00148C90 sub esp, 0x08
    LoadSS(c, 0, R32(0x922EACu));  // 00148C93 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp, c.xmm[0].u[0]);  // 00148C9B movss [esp], xmm0
    c.eax = R32(c.esp);  // 00148CA0 mov eax, [esp]
    Push(c, c.eax);  // 00148CA3 push eax
    c.eax = R32(c.esp + 0x14u);  // 00148CA4 mov eax, [esp+0x14]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00148CA8 movss [esp+0x08], xmm0
    c.ecx = R32(c.esp + 0x8u);  // 00148CAE mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00148CB2 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00148CB3 mov ecx, [esp+0x1C]
    c.esp = c.esp - 0xCu;  // 00148CB7 sub esp, 0x0C
    c.edx = c.esp;  // 00148CBA mov edx, esp
    W32(c.edx, c.eax);  // 00148CBC mov [edx], eax
    c.eax = R32(c.esp + 0x2Cu);  // 00148CBE mov eax, [esp+0x2C]
    W32(c.edx + 0x4u, c.ecx);  // 00148CC2 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 00148CC5 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 00148CC6 mov ecx, [esp+0x24]
    W32(c.edx + 0x8u, c.eax);  // 00148CCA mov [edx+0x08], eax
    c.eax = c.esp;  // 00148CCD mov eax, esp
    W32(c.eax, c.ecx);  // 00148CCF mov [eax], ecx
    CallAt(c, 0x001372B0, 0x00148CD6);  // 00148CD1 call 0x001372B0
    c.esp = c.esp + 0x20u;  // 00148CD6 add esp, 0x20
    return Ret(c);  // 00148CD9 ret
}

// Mission_Call141890 (00148CE0): forwards its arguments to 0x141890 with the flag 1
void Mission_Call141890(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 00148CE0 mov edx, [esp+0x04]
    Push(c, c.ecx);  // 00148CE4 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00148CE5 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 00148CE9 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00148CEB mov byte ptr [eax], 0x01
    c.eax = R32(c.esp + 0x10u);  // 00148CEE mov eax, [esp+0x10]
    Push(c, c.eax);  // 00148CF2 push eax
    Push(c, c.ecx);  // 00148CF3 push ecx
    Push(c, c.ecx);  // 00148CF4 push ecx
    c.eax = c.esp;  // 00148CF5 mov eax, esp
    W32(c.eax, c.edx);  // 00148CF7 mov [eax], edx
    CallAt(c, 0x00141890, 0x00148CFE);  // 00148CF9 call 0x00141890
    c.esp = c.esp + 0x10u;  // 00148CFE add esp, 0x10
    return Ret(c);  // 00148D01 ret
}

// ScrField_SetHandle_E104FD5C (00149A80): sets key 0xE104FD5C of the entity's script table (0x45CD50 slot; the level table 0x922E94 when it has none) to the argument (0x15B50)
void ScrField_SetHandle_E104FD5C(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00149A80 mov ecx, [esp+0x04]
    c.eax = c.esp + 0x8u;  // 00149A84 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00149A88 push eax
    Push(c, c.ecx);  // 00149A89 push ecx
    CallAt(c, 0x0011DB20, 0x00149A8F);  // 00149A8A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00149A8F add esp, 0x04
    if (c.eax == 0) {  // 00149A94 jnz 0x00149A9B
        c.eax = 0x922E94u;  // 00149A96 mov eax, 0x922E94
    }
    Push(c, 0xE104FD5Cu);  // 00149A9B push 0xE104FD5C
    c.ecx = c.eax;  // 00149AA0 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00149AA7);  // 00149AA2 call 0x0045CD50
    c.ecx = c.eax;  // 00149AA7 mov ecx, eax
    CallAt(c, 0x00015B50, 0x00149AAE);  // 00149AA9 call 0x00015B50
    return Ret(c);  // 00149AAE ret
}

// ScrField_GetIndexedVec_AEAE4E0B (0014A160): reads index key 0x9AEC9C1A (the undefined int when missing) and copies that vector of the array at key 0xAEAE4E0B (0x17C400, grown by 0x17BD20) to the result
void ScrField_GetIndexedVec_AEAE4E0B(X86Context& c) {
    Push(c, c.esi);  // 0014A160 push esi
    Push(c, c.edi);  // 0014A161 push edi
    c.edi = R32(c.esp + 0x10u);  // 0014A162 mov edi, [esp+0x10]
    Push(c, c.edi);  // 0014A166 push edi
    CallAt(c, 0x0011DB20, 0x0014A16C);  // 0014A167 call 0x0011DB20
    c.esi = c.eax;  // 0014A16C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0014A16E add esp, 0x04
    if (c.esi == 0) {  // 0014A173 jnz 0x0014A17A
        c.esi = 0x922E94u;  // 0014A175 mov esi, 0x922E94
    }
    Push(c, 0x9AEC9C1Au);  // 0014A17A push 0x9AEC9C1A
    c.ecx = c.esi;  // 0014A17F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0014A186);  // 0014A181 call 0x0011DB70
    if (c.eax == 0) {  // 0014A188 jnz 0x0014A19C
        c.eax = R32(0x922EC0u);  // 0014A18A mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0014A18F push eax
        Push(c, 0x9AEC9C1Au);  // 0014A190 push 0x9AEC9C1A
        c.ecx = c.esi;  // 0014A195 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0014A19C);  // 0014A197 call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 0014A19C mov esi, [eax]
    Push(c, c.edi);  // 0014A19E push edi
    CallAt(c, 0x0011DB20, 0x0014A1A4);  // 0014A19F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014A1A4 add esp, 0x04
    if (c.eax == 0) {  // 0014A1A9 jnz 0x0014A1B0
        c.eax = 0x922E94u;  // 0014A1AB mov eax, 0x922E94
    }
    Push(c, 0xAEAE4E0Bu);  // 0014A1B0 push 0xAEAE4E0B
    c.ecx = c.eax;  // 0014A1B5 mov ecx, eax
    CallAt(c, 0x0017C400, 0x0014A1BC);  // 0014A1B7 call 0x0017C400
    c.edi = c.eax;  // 0014A1BC mov edi, eax
    if (c.esi < R32(c.edi + 0x8u)) {  // 0014A1C1 jnb 0x0014A1CD
        c.ecx = R32(c.edi);  // 0014A1C3 mov ecx, [edi]
        c.eax = c.esi + c.esi * 2;  // 0014A1C5 lea eax, [esi+esi*2]
        c.ecx = c.ecx + c.eax * 8;  // 0014A1C8 lea ecx, [ecx+eax*8]
        goto loc_0014A1E4;  // 0014A1CB jmp 0x0014A1E4
    }
    c.edx = c.esi + 0x4u;  // 0014A1CD lea edx, [esi+0x04]
    Push(c, c.edx);  // 0014A1D0 push edx
    c.eax = c.esi + 0x1u;  // 0014A1D1 lea eax, [esi+0x01]
    Push(c, c.eax);  // 0014A1D4 push eax
    c.ecx = c.edi;  // 0014A1D5 mov ecx, edi
    CallAt(c, 0x0017BD20, 0x0014A1DC);  // 0014A1D7 call 0x0017BD20
    c.edx = R32(c.edi);  // 0014A1DC mov edx, [edi]
    c.ecx = c.esi + c.esi * 2;  // 0014A1DE lea ecx, [esi+esi*2]
    c.ecx = c.edx + c.ecx * 8;  // 0014A1E1 lea ecx, [edx+ecx*8]
loc_0014A1E4:
    c.esi = R32(c.ecx);  // 0014A1E4 mov esi, [ecx]
    c.eax = R32(c.esp + 0xCu);  // 0014A1E6 mov eax, [esp+0x0C]
    c.edx = c.eax;  // 0014A1EA mov edx, eax
    W32(c.edx, c.esi);  // 0014A1EC mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 0014A1EE mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 0014A1F1 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 0014A1F4 mov ecx, [ecx+0x08]
    c.edi = Pop(c);  // 0014A1F7 pop edi
    W32(c.edx + 0x8u, c.ecx);  // 0014A1F8 mov [edx+0x08], ecx
    c.esi = Pop(c);  // 0014A1FB pop esi
    return Ret(c);  // 0014A1FC ret
}

// Ent_SetHealthRandStart14D0A0 (0014EFC0): sets health 500 to 1499 (0x92222C) and starts 0x14D0A0 as a script thread on the entity
void Ent_SetHealthRandStart14D0A0(X86Context& c) {
    Push(c, c.esi);  // 0014EFC0 push esi
    Push(c, 0x3E8u);  // 0014EFC1 push 0x3E8
    CallAt(c, R32(0x92222Cu), 0x0014EFCC);  // 0014EFC6 call [0x0092222C]
    c.esi = R32(c.esp + 0xCu);  // 0014EFCC mov esi, [esp+0x0C]
    c.eax = c.eax + 0x1F4u;  // 0014EFD0 add eax, 0x1F4
    Push(c, c.eax);  // 0014EFD5 push eax
    Push(c, c.esi);  // 0014EFD6 push esi
    CallAt(c, R32(0x922B94u), 0x0014EFDD);  // 0014EFD7 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 0014EFDD add esp, 0x08
    c.eax = c.esp;  // 0014EFE0 mov eax, esp
    Push(c, 0x14D0A0u);  // 0014EFE2 push 0x14D0A0
    Push(c, 0x0u);  // 0014EFE7 push 0x00
    Push(c, 0x0u);  // 0014EFE9 push 0x00
    Push(c, 0x0u);  // 0014EFEB push 0x00
    Push(c, 0x0u);  // 0014EFED push 0x00
    W32(c.eax, c.esi);  // 0014EFEF mov [eax], esi
    CallAt(c, 0x0011A910, 0x0014EFF6);  // 0014EFF1 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0014EFF6 add esp, 0x18
    c.esi = Pop(c);  // 0014EFF9 pop esi
    return Ret(c);  // 0014EFFA ret
}

// Ent_SetHealthRandIfUndefStart14D0A0 (001506D0): when health (0x922B90) is undefined, sets it to 500 to 1499, then starts 0x14D0A0 as a script thread on the entity
void Ent_SetHealthRandIfUndefStart14D0A0(X86Context& c) {
    Push(c, c.esi);  // 001506D0 push esi
    c.esi = R32(c.esp + 0x8u);  // 001506D1 mov esi, [esp+0x08]
    Push(c, c.esi);  // 001506D5 push esi
    CallAt(c, R32(0x922B90u), 0x001506DC);  // 001506D6 call [0x00922B90]
    c.ecx = R32(0x922EC0u);  // 001506DC mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x4u;  // 001506E2 add esp, 0x04
    if (c.eax == c.ecx) {  // 001506E7 jnz 0x00150704
        Push(c, 0x3E8u);  // 001506E9 push 0x3E8
        CallAt(c, R32(0x92222Cu), 0x001506F4);  // 001506EE call [0x0092222C]
        c.eax = c.eax + 0x1F4u;  // 001506F4 add eax, 0x1F4
        Push(c, c.eax);  // 001506F9 push eax
        Push(c, c.esi);  // 001506FA push esi
        CallAt(c, R32(0x922B94u), 0x00150701);  // 001506FB call [0x00922B94]
        c.esp = c.esp + 0xCu;  // 00150701 add esp, 0x0C
    }
    Push(c, c.ecx);  // 00150704 push ecx
    c.eax = c.esp;  // 00150705 mov eax, esp
    Push(c, 0x14D0A0u);  // 00150707 push 0x14D0A0
    Push(c, 0x0u);  // 0015070C push 0x00
    Push(c, 0x0u);  // 0015070E push 0x00
    Push(c, 0x0u);  // 00150710 push 0x00
    Push(c, 0x0u);  // 00150712 push 0x00
    W32(c.eax, c.esi);  // 00150714 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0015071B);  // 00150716 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0015071B add esp, 0x18
    c.esi = Pop(c);  // 0015071E pop esi
    return Ret(c);  // 0015071F ret
}

// Ent_SetHealthRandStart14D0A0_2 (00150890): sets health 500 to 1499 (0x92222C) and starts 0x14D0A0 as a script thread on the entity
void Ent_SetHealthRandStart14D0A0_2(X86Context& c) {
    Push(c, c.esi);  // 00150890 push esi
    Push(c, 0x3E8u);  // 00150891 push 0x3E8
    CallAt(c, R32(0x92222Cu), 0x0015089C);  // 00150896 call [0x0092222C]
    c.esi = R32(c.esp + 0xCu);  // 0015089C mov esi, [esp+0x0C]
    c.eax = c.eax + 0x1F4u;  // 001508A0 add eax, 0x1F4
    Push(c, c.eax);  // 001508A5 push eax
    Push(c, c.esi);  // 001508A6 push esi
    CallAt(c, R32(0x922B94u), 0x001508AD);  // 001508A7 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 001508AD add esp, 0x08
    c.eax = c.esp;  // 001508B0 mov eax, esp
    Push(c, 0x14D0A0u);  // 001508B2 push 0x14D0A0
    Push(c, 0x0u);  // 001508B7 push 0x00
    Push(c, 0x0u);  // 001508B9 push 0x00
    Push(c, 0x0u);  // 001508BB push 0x00
    Push(c, 0x0u);  // 001508BD push 0x00
    W32(c.eax, c.esi);  // 001508BF mov [eax], esi
    CallAt(c, 0x0011A910, 0x001508C6);  // 001508C1 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 001508C6 add esp, 0x18
    c.esi = Pop(c);  // 001508C9 pop esi
    return Ret(c);  // 001508CA ret
}

// Mission_NamedEntSetHandle_E104FD5C (00150B70): finds the entity by name (0x13A560) and, when valid (0x922214), sets its key 0xE104FD5C to the argument
void Mission_NamedEntSetHandle_E104FD5C(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00150B70 push 0xFFFFFFFF
    Push(c, 0x36D02Au);  // 00150B72 push 0x36D02A
    c.eax = R32(c.fs_base);  // 00150B77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00150B7D push eax
    W32(c.fs_base, c.esp);  // 00150B7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00150B85 push ecx
    Push(c, c.esi);  // 00150B86 push esi
    Push(c, c.ecx);  // 00150B87 push ecx
    c.eax = c.esp + 0x1Cu;  // 00150B88 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 00150B8C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00150B8E mov [esp+0x08], esp
    Push(c, c.eax);  // 00150B92 push eax
    W32(c.esp + 0x18u, 0x0u);  // 00150B93 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x00150BA0);  // 00150B9B call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 00150BA0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00150BA4 push ecx
    CallAt(c, 0x0013A560, 0x00150BAA);  // 00150BA5 call 0x0013A560
    c.esi = R32(c.esp + 0xCu);  // 00150BAA mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00150BAE push esi
    CallAt(c, R32(0x922214u), 0x00150BB5);  // 00150BAF call [0x00922214]
    c.esp = c.esp + 0xCu;  // 00150BB5 add esp, 0x0C
    if (c.eax != 0) {  // 00150BBA jz 0x00150BEE
        c.edx = R32(c.esp + 0x1Cu);  // 00150BBC mov edx, [esp+0x1C]
        c.eax = c.esp + 0x4u;  // 00150BC0 lea eax, [esp+0x04]
        Push(c, c.eax);  // 00150BC4 push eax
        Push(c, c.esi);  // 00150BC5 push esi
        W32(c.esp + 0xCu, c.edx);  // 00150BC6 mov [esp+0x0C], edx
        CallAt(c, 0x0011DB20, 0x00150BCF);  // 00150BCA call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00150BCF add esp, 0x04
        if (c.eax == 0) {  // 00150BD4 jnz 0x00150BDB
            c.eax = 0x922E94u;  // 00150BD6 mov eax, 0x922E94
        }
        Push(c, 0xE104FD5Cu);  // 00150BDB push 0xE104FD5C
        c.ecx = c.eax;  // 00150BE0 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x00150BE7);  // 00150BE2 call 0x0045CD50
        c.ecx = c.eax;  // 00150BE7 mov ecx, eax
        CallAt(c, 0x00015B50, 0x00150BEE);  // 00150BE9 call 0x00015B50
    }
    c.ecx = c.esp + 0x18u;  // 00150BEE lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00150BF2 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00150BFF);  // 00150BFA call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00150BFF mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00150C03 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00150C0A pop esi
    c.esp = c.esp + 0x10u;  // 00150C0B add esp, 0x10
    return Ret(c);  // 00150C0E ret
}

// Mission_NamedEntCall149AB0 (00150C10): finds the entity by name (0x13A560) and, when valid (0x922214), calls 0x149AB0 on it with the argument
void Mission_NamedEntCall149AB0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00150C10 push 0xFFFFFFFF
    Push(c, 0x36D03Cu);  // 00150C12 push 0x36D03C
    c.eax = R32(c.fs_base);  // 00150C17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00150C1D push eax
    W32(c.fs_base, c.esp);  // 00150C1E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00150C25 push ecx
    Push(c, c.esi);  // 00150C26 push esi
    Push(c, c.ecx);  // 00150C27 push ecx
    c.eax = c.esp + 0x1Cu;  // 00150C28 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 00150C2C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00150C2E mov [esp+0x08], esp
    Push(c, c.eax);  // 00150C32 push eax
    W32(c.esp + 0x18u, 0x0u);  // 00150C33 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x00150C40);  // 00150C3B call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 00150C40 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00150C44 push ecx
    CallAt(c, 0x0013A560, 0x00150C4A);  // 00150C45 call 0x0013A560
    c.esi = R32(c.esp + 0xCu);  // 00150C4A mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00150C4E push esi
    CallAt(c, R32(0x922214u), 0x00150C55);  // 00150C4F call [0x00922214]
    c.esp = c.esp + 0xCu;  // 00150C55 add esp, 0x0C
    if (c.eax != 0) {  // 00150C5A jz 0x00150C7A
        c.edx = R32(c.esp + 0x1Cu);  // 00150C5C mov edx, [esp+0x1C]
        Push(c, c.ecx);  // 00150C60 push ecx
        c.eax = c.esp;  // 00150C61 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 00150C63 mov [esp+0x08], esp
        Push(c, c.ecx);  // 00150C67 push ecx
        W32(c.eax, c.edx);  // 00150C68 mov [eax], edx
        c.eax = c.esp;  // 00150C6A mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 00150C6C mov [esp+0x0C], esp
        W32(c.eax, c.esi);  // 00150C70 mov [eax], esi
        CallAt(c, 0x00149AB0, 0x00150C77);  // 00150C72 call 0x00149AB0
        c.esp = c.esp + 0x8u;  // 00150C77 add esp, 0x08
    }
    c.ecx = c.esp + 0x18u;  // 00150C7A lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00150C7E mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00150C8B);  // 00150C86 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00150C8B mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00150C8F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00150C96 pop esi
    c.esp = c.esp + 0x10u;  // 00150C97 add esp, 0x10
    return Ret(c);  // 00150C9A ret
}

// Ent_SetHealth2500Start14D0A0 (00151200): sets health 2500 (0x922B94) and starts 0x14D0A0 as a script thread on the entity
void Ent_SetHealth2500Start14D0A0(X86Context& c) {
    Push(c, c.esi);  // 00151200 push esi
    c.esi = R32(c.esp + 0x8u);  // 00151201 mov esi, [esp+0x08]
    Push(c, 0x9C4u);  // 00151205 push 0x9C4
    Push(c, c.esi);  // 0015120A push esi
    CallAt(c, R32(0x922B94u), 0x00151211);  // 0015120B call [0x00922B94]
    c.esp = c.esp + 0x4u;  // 00151211 add esp, 0x04
    c.eax = c.esp;  // 00151214 mov eax, esp
    Push(c, 0x14D0A0u);  // 00151216 push 0x14D0A0
    Push(c, 0x0u);  // 0015121B push 0x00
    Push(c, 0x0u);  // 0015121D push 0x00
    Push(c, 0x0u);  // 0015121F push 0x00
    Push(c, 0x0u);  // 00151221 push 0x00
    W32(c.eax, c.esi);  // 00151223 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0015122A);  // 00151225 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0015122A add esp, 0x18
    c.esi = Pop(c);  // 0015122D pop esi
    return Ret(c);  // 0015122E ret
}

// Ent_SetHealthRandStart14D0A0_3 (00151230): sets health 500 to 1499 (0x92222C) and starts 0x14D0A0 as a script thread on the entity
void Ent_SetHealthRandStart14D0A0_3(X86Context& c) {
    Push(c, c.esi);  // 00151230 push esi
    Push(c, 0x3E8u);  // 00151231 push 0x3E8
    CallAt(c, R32(0x92222Cu), 0x0015123C);  // 00151236 call [0x0092222C]
    c.esi = R32(c.esp + 0xCu);  // 0015123C mov esi, [esp+0x0C]
    c.eax = c.eax + 0x1F4u;  // 00151240 add eax, 0x1F4
    Push(c, c.eax);  // 00151245 push eax
    Push(c, c.esi);  // 00151246 push esi
    CallAt(c, R32(0x922B94u), 0x0015124D);  // 00151247 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 0015124D add esp, 0x08
    c.eax = c.esp;  // 00151250 mov eax, esp
    Push(c, 0x14D0A0u);  // 00151252 push 0x14D0A0
    Push(c, 0x0u);  // 00151257 push 0x00
    Push(c, 0x0u);  // 00151259 push 0x00
    Push(c, 0x0u);  // 0015125B push 0x00
    Push(c, 0x0u);  // 0015125D push 0x00
    W32(c.eax, c.esi);  // 0015125F mov [eax], esi
    CallAt(c, 0x0011A910, 0x00151266);  // 00151261 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00151266 add esp, 0x18
    c.esi = Pop(c);  // 00151269 pop esi
    return Ret(c);  // 0015126A ret
}

// Tank_SetHealthBySkill (00151270): sets health by the skill (0x9223CC: 6500, 5500, 5000, 3500 or 7500, 5000 otherwise) and starts a functor thread (0x92216C)
void Tank_SetHealthBySkill(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00151270 push 0xFFFFFFFF
    Push(c, 0x36D12Au);  // 00151272 push 0x36D12A
    c.eax = R32(c.fs_base);  // 00151277 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0015127D push eax
    W32(c.fs_base, c.esp);  // 0015127E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00151285 sub esp, 0x08
    Push(c, c.esi);  // 00151288 push esi
    Push(c, 0x0u);  // 00151289 push 0x00
    c.ecx = c.esp + 0x8u;  // 0015128B lea ecx, [esp+0x08]
    CallAt(c, 0x0011D5D0, 0x00151294);  // 0015128F call 0x0011D5D0
    c.eax = c.esp + 0x4u;  // 00151294 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00151298 push eax
    W32(c.esp + 0x18u, 0x0u);  // 00151299 mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x9223CCu), 0x001512A7);  // 001512A1 call [0x009223CC]
    c.ecx = c.esp + 0x8u;  // 001512A7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 001512AB push ecx
    c.edx = c.esp + 0x10u;  // 001512AC lea edx, [esp+0x10]
    Push(c, c.edx);  // 001512B0 push edx
    c.esi = 0x1388u;  // 001512B1 mov esi, 0x1388
    CallAt(c, 0x0011D8B0, 0x001512BB);  // 001512B6 call 0x0011D8B0
    c.eax = R32(c.esp + 0x14u);  // 001512BB mov eax, [esp+0x14]
    c.esp = c.esp + 0xCu;  // 001512BF add esp, 0x0C
    if (c.eax == 0x330A19u) {  // 001512C7 jnz 0x001512D0
        c.esi = 0x1964u;  // 001512C9 mov esi, 0x1964
        goto loc_00151306;  // 001512CE jmp 0x00151306
    }
    if (c.eax == 0xDC63AACDu) {  // 001512D5 jnz 0x001512DE
        c.esi = 0x157Cu;  // 001512D7 mov esi, 0x157C
        goto loc_00151306;  // 001512DC jmp 0x00151306
    }
    if (c.eax == 0x358A24u) {  // 001512E3 jnz 0x001512EC
        c.esi = 0x1388u;  // 001512E5 mov esi, 0x1388
        goto loc_00151306;  // 001512EA jmp 0x00151306
    }
    if (c.eax == 0xCB5u) {  // 001512F1 jnz 0x001512FA
        c.esi = 0xDACu;  // 001512F3 mov esi, 0xDAC
        goto loc_00151306;  // 001512F8 jmp 0x00151306
    }
    if (c.eax != 0x3229D0u) goto loc_00151306;  // 001512FF jnz 0x00151306
    c.esi = 0x1D4Cu;  // 00151301 mov esi, 0x1D4C
loc_00151306:
    Push(c, c.esi);  // 00151306 push esi
    c.esi = R32(c.esp + 0x20u);  // 00151307 mov esi, [esp+0x20]
    Push(c, c.esi);  // 0015130B push esi
    CallAt(c, R32(0x922B94u), 0x00151312);  // 0015130C call [0x00922B94]
    Push(c, 0xCu);  // 00151312 push 0x0C
    CallAt(c, R32(0x922928u), 0x0015131A);  // 00151314 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0015131A add esp, 0x0C
    if (c.eax != 0) {  // 0015131F jz 0x00151333
        W32(c.eax, 0x7F5BA0u);  // 00151321 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x14D0A0u);  // 00151327 mov dword ptr [eax+0x04], 0x14D0A0
        W32(c.eax + 0x8u, c.esi);  // 0015132E mov [eax+0x08], esi
        goto loc_00151335;  // 00151331 jmp 0x00151335
    }
    c.eax = 0u;  // 00151333 xor eax, eax
loc_00151335:
    Push(c, 0x0u);  // 00151335 push 0x00
    Push(c, c.eax);  // 00151337 push eax
    Push(c, c.esi);  // 00151338 push esi
    Push(c, 0x0u);  // 00151339 push 0x00
    Push(c, 0x0u);  // 0015133B push 0x00
    Push(c, 0x0u);  // 0015133D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00151345);  // 0015133F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00151345 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00151348 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0015134C mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00151359);  // 00151354 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00151359 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 0015135D pop esi
    W32(c.fs_base, c.ecx);  // 0015135E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00151365 add esp, 0x14
    return Ret(c);  // 00151368 ret
}

// Mission_Call14A2F0_DECA7F50 (00151C90): calls 0x14A2F0 on the entity with the count of the array at key 0xDECA7F50 (0x45CD50)
void Mission_Call14A2F0_DECA7F50(X86Context& c) {
    Push(c, c.esi);  // 00151C90 push esi
    c.esi = R32(c.esp + 0x8u);  // 00151C91 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00151C95 push esi
    CallAt(c, 0x0011DB20, 0x00151C9B);  // 00151C96 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00151C9B add esp, 0x04
    if (c.eax == 0) {  // 00151CA0 jnz 0x00151CA7
        c.eax = 0x922E94u;  // 00151CA2 mov eax, 0x922E94
    }
    Push(c, 0xDECA7F50u);  // 00151CA7 push 0xDECA7F50
    c.ecx = c.eax;  // 00151CAC mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00151CB3);  // 00151CAE call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 00151CB3 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00151CB6 push ecx
    c.ecx = c.esp;  // 00151CB7 mov ecx, esp
    W32(c.ecx, c.eax);  // 00151CB9 mov [ecx], eax
    Push(c, c.ecx);  // 00151CBB push ecx
    c.eax = c.esp;  // 00151CBC mov eax, esp
    W32(c.eax, c.esi);  // 00151CBE mov [eax], esi
    CallAt(c, 0x0014A2F0, 0x00151CC5);  // 00151CC0 call 0x0014A2F0
    c.esp = c.esp + 0x8u;  // 00151CC5 add esp, 0x08
    c.esi = Pop(c);  // 00151CC8 pop esi
    return Ret(c);  // 00151CC9 ret
}

// Mission_StartThreads14A910 (001522A0): starts 0x14A910 and 0x14A9C0 as script threads on the entity (0x11A910)
void Mission_StartThreads14A910(X86Context& c) {
    Push(c, c.esi);  // 001522A0 push esi
    c.esi = R32(c.esp + 0x8u);  // 001522A1 mov esi, [esp+0x08]
    Push(c, c.ecx);  // 001522A5 push ecx
    c.eax = c.esp;  // 001522A6 mov eax, esp
    Push(c, 0x14A910u);  // 001522A8 push 0x14A910
    Push(c, 0x0u);  // 001522AD push 0x00
    Push(c, 0x0u);  // 001522AF push 0x00
    Push(c, 0x0u);  // 001522B1 push 0x00
    Push(c, 0x0u);  // 001522B3 push 0x00
    W32(c.eax, c.esi);  // 001522B5 mov [eax], esi
    CallAt(c, 0x0011A910, 0x001522BC);  // 001522B7 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 001522BC add esp, 0x14
    c.eax = c.esp;  // 001522BF mov eax, esp
    Push(c, 0x14A9C0u);  // 001522C1 push 0x14A9C0
    Push(c, 0x0u);  // 001522C6 push 0x00
    Push(c, 0x0u);  // 001522C8 push 0x00
    Push(c, 0x0u);  // 001522CA push 0x00
    Push(c, 0x0u);  // 001522CC push 0x00
    W32(c.eax, c.esi);  // 001522CE mov [eax], esi
    CallAt(c, 0x0011A910, 0x001522D5);  // 001522D0 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 001522D5 add esp, 0x18
    c.esi = Pop(c);  // 001522D8 pop esi
    return Ret(c);  // 001522D9 ret
}

// Mission_SpawnAndCount (00152310): sets model 0x9767CF68, spawns from model 0x6730AE8 (0x4B1590) and, when valid, counts it at key 0x846E35F4 and starts its threads
void Mission_SpawnAndCount(X86Context& c) {
    Push(c, c.ecx);  // 00152310 push ecx
    Push(c, c.esi);  // 00152311 push esi
    c.esi = R32(c.esp + 0xCu);  // 00152312 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 00152316 push edi
    Push(c, 0x9767CF68u);  // 00152317 push 0x9767CF68
    Push(c, c.esi);  // 0015231C push esi
    CallAt(c, R32(0x922188u), 0x00152323);  // 0015231D call [0x00922188]
    c.edx = R32(c.esp + 0x20u);  // 00152323 mov edx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 00152327 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0015232A lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0015232E push ecx
    c.eax = 0x6730AE8u;  // 0015232F mov eax, 0x6730AE8
    Push(c, c.eax);  // 00152334 push eax
    Push(c, c.ecx);  // 00152335 push ecx
    c.eax = c.esp;  // 00152336 mov eax, esp
    W32(c.esp + 0x14u, 0x0u);  // 00152338 mov dword ptr [esp+0x14], 0x00
    W32(c.eax, c.edx);  // 00152340 mov [eax], edx
    CallAt(c, 0x004B1590, 0x00152347);  // 00152342 call 0x004B1590
    c.edi = R32(c.esp + 0x20u);  // 00152347 mov edi, [esp+0x20]
    Push(c, c.edi);  // 0015234B push edi
    CallAt(c, R32(0x922214u), 0x00152352);  // 0015234C call [0x00922214]
    c.esp = c.esp + 0x10u;  // 00152352 add esp, 0x10
    if (c.eax != 0) {  // 00152357 jz 0x001523C0
        Push(c, c.edi);  // 00152359 push edi
        CallAt(c, 0x0011DB20, 0x0015235F);  // 0015235A call 0x0011DB20
        c.esi = c.eax;  // 0015235F mov esi, eax
        c.esp = c.esp + 0x4u;  // 00152361 add esp, 0x04
        if (c.esi == 0) {  // 00152366 jnz 0x0015236D
            c.esi = 0x922E94u;  // 00152368 mov esi, 0x922E94
        }
        Push(c, 0x846E35F4u);  // 0015236D push 0x846E35F4
        c.ecx = c.esi;  // 00152372 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00152379);  // 00152374 call 0x0011DB70
        if (c.eax == 0) {  // 0015237B jnz 0x0015238F
            c.eax = R32(0x922EC0u);  // 0015237D mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00152382 push eax
            Push(c, 0x846E35F4u);  // 00152383 push 0x846E35F4
            c.ecx = c.esi;  // 00152388 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0015238F);  // 0015238A call 0x0011EA10
        }
        W32(c.eax, R32(c.eax) + 1u);  // 0015238F inc [eax]
        c.eax = c.esp + 0x10u;  // 00152391 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00152395 push eax
        Push(c, c.ecx);  // 00152396 push ecx
        c.eax = c.esp;  // 00152397 mov eax, esp
        Push(c, 0x14B940u);  // 00152399 push 0x14B940
        Push(c, 0x0u);  // 0015239E push 0x00
        Push(c, 0x0u);  // 001523A0 push 0x00
        Push(c, 0x0u);  // 001523A2 push 0x00
        Push(c, 0x0u);  // 001523A4 push 0x00
        W32(c.eax, c.edi);  // 001523A6 mov [eax], edi
        CallAt(c, 0x0045A6D0, 0x001523AD);  // 001523A8 call 0x0045A6D0
        Push(c, 0x67979261u);  // 001523AD push 0x67979261
        Push(c, c.edi);  // 001523B2 push edi
        CallAt(c, R32(0x9221A4u), 0x001523B9);  // 001523B3 call [0x009221A4]
        c.esp = c.esp + 0x24u;  // 001523B9 add esp, 0x24
        c.edi = Pop(c);  // 001523BC pop edi
        c.esi = Pop(c);  // 001523BD pop esi
        c.ecx = Pop(c);  // 001523BE pop ecx
        return Ret(c);  // 001523BF ret
    }
    Push(c, c.esi);  // 001523C0 push esi
    CallAt(c, R32(0x922B88u), 0x001523C7);  // 001523C1 call [0x00922B88]
    c.eax = c.eax + 1u;  // 001523C7 inc eax
    Push(c, c.eax);  // 001523C8 push eax
    Push(c, c.esi);  // 001523C9 push esi
    CallAt(c, R32(0x922B8Cu), 0x001523D0);  // 001523CA call [0x00922B8C]
    c.esp = c.esp + 0xCu;  // 001523D0 add esp, 0x0C
    c.edi = Pop(c);  // 001523D3 pop edi
    c.esi = Pop(c);  // 001523D4 pop esi
    c.ecx = Pop(c);  // 001523D5 pop ecx
    return Ret(c);  // 001523D6 ret
}

// Ent_SetHealthRandIfUndefStart14D0A0_2 (00152970): when health (0x922B90) is undefined, sets it to 500 to 1499, then starts 0x14D0A0 as a script thread on the entity
void Ent_SetHealthRandIfUndefStart14D0A0_2(X86Context& c) {
    Push(c, c.esi);  // 00152970 push esi
    c.esi = R32(c.esp + 0x8u);  // 00152971 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00152975 push esi
    CallAt(c, R32(0x922B90u), 0x0015297C);  // 00152976 call [0x00922B90]
    c.ecx = R32(0x922EC0u);  // 0015297C mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x4u;  // 00152982 add esp, 0x04
    if (c.eax == c.ecx) {  // 00152987 jnz 0x001529A4
        Push(c, 0x3E8u);  // 00152989 push 0x3E8
        CallAt(c, R32(0x92222Cu), 0x00152994);  // 0015298E call [0x0092222C]
        c.eax = c.eax + 0x1F4u;  // 00152994 add eax, 0x1F4
        Push(c, c.eax);  // 00152999 push eax
        Push(c, c.esi);  // 0015299A push esi
        CallAt(c, R32(0x922B94u), 0x001529A1);  // 0015299B call [0x00922B94]
        c.esp = c.esp + 0xCu;  // 001529A1 add esp, 0x0C
    }
    Push(c, c.ecx);  // 001529A4 push ecx
    c.eax = c.esp;  // 001529A5 mov eax, esp
    Push(c, 0x14D0A0u);  // 001529A7 push 0x14D0A0
    Push(c, 0x0u);  // 001529AC push 0x00
    Push(c, 0x0u);  // 001529AE push 0x00
    Push(c, 0x0u);  // 001529B0 push 0x00
    Push(c, 0x0u);  // 001529B2 push 0x00
    W32(c.eax, c.esi);  // 001529B4 mov [eax], esi
    CallAt(c, 0x0011A910, 0x001529BB);  // 001529B6 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 001529BB add esp, 0x18
    c.esi = Pop(c);  // 001529BE pop esi
    return Ret(c);  // 001529BF ret
}

// Willyjeep_Init (00154020): names the entity "willyjeep" (0x9225F0), runs 0x14EE50 and starts the functor threads 0x13F570 and 0x128F90 (0x92216C)
void Willyjeep_Init(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00154020 push 0xFFFFFFFF
    Push(c, 0x36D2F3u);  // 00154022 push 0x36D2F3
    c.eax = R32(c.fs_base);  // 00154027 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0015402D push eax
    W32(c.fs_base, c.esp);  // 0015402E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00154035 push ecx
    Push(c, c.esi);  // 00154036 push esi
    Push(c, 0x7F4948u);  // 00154037 push 0x7F4948
    c.ecx = c.esp + 0x8u;  // 0015403C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00154045);  // 00154040 call 0x0011EB50
    c.esi = R32(c.esp + 0x18u);  // 00154045 mov esi, [esp+0x18]
    c.eax = c.esp + 0x4u;  // 00154049 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0015404D push eax
    Push(c, c.esi);  // 0015404E push esi
    W32(c.esp + 0x18u, 0x0u);  // 0015404F mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x9225F0u), 0x0015405D);  // 00154057 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0015405D add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00154060 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00154064 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00154071);  // 0015406C call 0x0011D640
    Push(c, c.ecx);  // 00154071 push ecx
    c.eax = c.esp;  // 00154072 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00154074 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00154078 mov [eax], esi
    CallAt(c, 0x0014EE50, 0x0015407F);  // 0015407A call 0x0014EE50
    Push(c, 0xCu);  // 0015407F push 0x0C
    CallAt(c, R32(0x922928u), 0x00154087);  // 00154081 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00154087 add esp, 0x08
    if (c.eax != 0) {  // 0015408C jz 0x001540A0
        W32(c.eax, 0x7F5BA0u);  // 0015408E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x13F570u);  // 00154094 mov dword ptr [eax+0x04], 0x13F570
        W32(c.eax + 0x8u, c.esi);  // 0015409B mov [eax+0x08], esi
        goto loc_001540A2;  // 0015409E jmp 0x001540A2
    }
    c.eax = 0u;  // 001540A0 xor eax, eax
loc_001540A2:
    Push(c, 0x0u);  // 001540A2 push 0x00
    Push(c, c.eax);  // 001540A4 push eax
    Push(c, c.esi);  // 001540A5 push esi
    Push(c, 0x0u);  // 001540A6 push 0x00
    Push(c, 0x0u);  // 001540A8 push 0x00
    Push(c, 0x0u);  // 001540AA push 0x00
    CallAt(c, R32(0x92216Cu), 0x001540B2);  // 001540AC call [0x0092216C]
    Push(c, 0xCu);  // 001540B2 push 0x0C
    CallAt(c, R32(0x922928u), 0x001540BA);  // 001540B4 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 001540BA add esp, 0x1C
    if (c.eax != 0) {  // 001540BF jz 0x001540D3
        W32(c.eax, 0x7F5BA0u);  // 001540C1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x128F90u);  // 001540C7 mov dword ptr [eax+0x04], 0x128F90
        W32(c.eax + 0x8u, c.esi);  // 001540CE mov [eax+0x08], esi
        goto loc_001540D5;  // 001540D1 jmp 0x001540D5
    }
    c.eax = 0u;  // 001540D3 xor eax, eax
loc_001540D5:
    Push(c, 0x0u);  // 001540D5 push 0x00
    Push(c, c.eax);  // 001540D7 push eax
    Push(c, c.esi);  // 001540D8 push esi
    Push(c, 0x0u);  // 001540D9 push 0x00
    Push(c, 0x0u);  // 001540DB push 0x00
    Push(c, 0x0u);  // 001540DD push 0x00
    CallAt(c, R32(0x92216Cu), 0x001540E5);  // 001540DF call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 001540E5 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 001540E9 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 001540EC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 001540F3 pop esi
    c.esp = c.esp + 0x10u;  // 001540F4 add esp, 0x10
    return Ret(c);  // 001540F7 ret
}

// PanzerIV_Init (001552D0): names the entity "panzerIV" (0x9225F0), runs 0x150560 and starts the functor threads 0x139DA0 and 0x128F90 (0x92216C)
void PanzerIV_Init(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001552D0 push 0xFFFFFFFF
    Push(c, 0x36D415u);  // 001552D2 push 0x36D415
    c.eax = R32(c.fs_base);  // 001552D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001552DD push eax
    W32(c.fs_base, c.esp);  // 001552DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001552E5 push ecx
    Push(c, c.esi);  // 001552E6 push esi
    Push(c, 0x7F499Cu);  // 001552E7 push 0x7F499C
    c.ecx = c.esp + 0x8u;  // 001552EC lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x001552F5);  // 001552F0 call 0x0011EB50
    c.esi = R32(c.esp + 0x18u);  // 001552F5 mov esi, [esp+0x18]
    c.eax = c.esp + 0x4u;  // 001552F9 lea eax, [esp+0x04]
    Push(c, c.eax);  // 001552FD push eax
    Push(c, c.esi);  // 001552FE push esi
    W32(c.esp + 0x18u, 0x0u);  // 001552FF mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x9225F0u), 0x0015530D);  // 00155307 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0015530D add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00155310 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00155314 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00155321);  // 0015531C call 0x0011D640
    Push(c, c.ecx);  // 00155321 push ecx
    c.eax = c.esp;  // 00155322 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00155324 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00155328 mov [eax], esi
    CallAt(c, 0x00150560, 0x0015532F);  // 0015532A call 0x00150560
    Push(c, 0xCu);  // 0015532F push 0x0C
    CallAt(c, R32(0x922928u), 0x00155337);  // 00155331 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00155337 add esp, 0x08
    if (c.eax != 0) {  // 0015533C jz 0x00155350
        W32(c.eax, 0x7F5BA0u);  // 0015533E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x139DA0u);  // 00155344 mov dword ptr [eax+0x04], 0x139DA0
        W32(c.eax + 0x8u, c.esi);  // 0015534B mov [eax+0x08], esi
        goto loc_00155352;  // 0015534E jmp 0x00155352
    }
    c.eax = 0u;  // 00155350 xor eax, eax
loc_00155352:
    Push(c, 0x0u);  // 00155352 push 0x00
    Push(c, c.eax);  // 00155354 push eax
    Push(c, c.esi);  // 00155355 push esi
    Push(c, 0x0u);  // 00155356 push 0x00
    Push(c, 0x0u);  // 00155358 push 0x00
    Push(c, 0x0u);  // 0015535A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00155362);  // 0015535C call [0x0092216C]
    Push(c, 0xCu);  // 00155362 push 0x0C
    CallAt(c, R32(0x922928u), 0x0015536A);  // 00155364 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0015536A add esp, 0x1C
    if (c.eax != 0) {  // 0015536F jz 0x00155383
        W32(c.eax, 0x7F5BA0u);  // 00155371 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x127DB0u);  // 00155377 mov dword ptr [eax+0x04], 0x127DB0
        W32(c.eax + 0x8u, c.esi);  // 0015537E mov [eax+0x08], esi
        goto loc_00155385;  // 00155381 jmp 0x00155385
    }
    c.eax = 0u;  // 00155383 xor eax, eax
loc_00155385:
    Push(c, 0x0u);  // 00155385 push 0x00
    Push(c, c.eax);  // 00155387 push eax
    Push(c, c.esi);  // 00155388 push esi
    Push(c, 0x0u);  // 00155389 push 0x00
    Push(c, 0x0u);  // 0015538B push 0x00
    Push(c, 0x0u);  // 0015538D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00155395);  // 0015538F call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 00155395 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 00155399 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 0015539C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 001553A3 pop esi
    c.esp = c.esp + 0x10u;  // 001553A4 add esp, 0x10
    return Ret(c);  // 001553A7 ret
}

// Halftrack_Init (00155500): names the entity "halftrack" (0x9225F0), runs 0x150720 and starts the functor threads 0x13A0F0 and 0x128F90 (0x92216C)
void Halftrack_Init(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00155500 push 0xFFFFFFFF
    Push(c, 0x36D439u);  // 00155502 push 0x36D439
    c.eax = R32(c.fs_base);  // 00155507 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0015550D push eax
    W32(c.fs_base, c.esp);  // 0015550E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00155515 push ecx
    Push(c, c.esi);  // 00155516 push esi
    Push(c, 0x803CC4u);  // 00155517 push 0x803CC4
    c.ecx = c.esp + 0x8u;  // 0015551C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00155525);  // 00155520 call 0x0011EB50
    c.esi = R32(c.esp + 0x18u);  // 00155525 mov esi, [esp+0x18]
    c.eax = c.esp + 0x4u;  // 00155529 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0015552D push eax
    Push(c, c.esi);  // 0015552E push esi
    W32(c.esp + 0x18u, 0x0u);  // 0015552F mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x9225F0u), 0x0015553D);  // 00155537 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0015553D add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00155540 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00155544 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00155551);  // 0015554C call 0x0011D640
    Push(c, c.ecx);  // 00155551 push ecx
    c.eax = c.esp;  // 00155552 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00155554 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00155558 mov [eax], esi
    CallAt(c, 0x00150720, 0x0015555F);  // 0015555A call 0x00150720
    Push(c, 0xCu);  // 0015555F push 0x0C
    CallAt(c, R32(0x922928u), 0x00155567);  // 00155561 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00155567 add esp, 0x08
    if (c.eax != 0) {  // 0015556C jz 0x00155580
        W32(c.eax, 0x7F5BA0u);  // 0015556E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x13A0F0u);  // 00155574 mov dword ptr [eax+0x04], 0x13A0F0
        W32(c.eax + 0x8u, c.esi);  // 0015557B mov [eax+0x08], esi
        goto loc_00155582;  // 0015557E jmp 0x00155582
    }
    c.eax = 0u;  // 00155580 xor eax, eax
loc_00155582:
    Push(c, 0x0u);  // 00155582 push 0x00
    Push(c, c.eax);  // 00155584 push eax
    Push(c, c.esi);  // 00155585 push esi
    Push(c, 0x0u);  // 00155586 push 0x00
    Push(c, 0x0u);  // 00155588 push 0x00
    Push(c, 0x0u);  // 0015558A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00155592);  // 0015558C call [0x0092216C]
    Push(c, 0xCu);  // 00155592 push 0x0C
    CallAt(c, R32(0x922928u), 0x0015559A);  // 00155594 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0015559A add esp, 0x1C
    if (c.eax != 0) {  // 0015559F jz 0x001555B3
        W32(c.eax, 0x7F5BA0u);  // 001555A1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x127E90u);  // 001555A7 mov dword ptr [eax+0x04], 0x127E90
        W32(c.eax + 0x8u, c.esi);  // 001555AE mov [eax+0x08], esi
        goto loc_001555B5;  // 001555B1 jmp 0x001555B5
    }
    c.eax = 0u;  // 001555B3 xor eax, eax
loc_001555B5:
    Push(c, 0x0u);  // 001555B5 push 0x00
    Push(c, c.eax);  // 001555B7 push eax
    Push(c, c.esi);  // 001555B8 push esi
    Push(c, 0x0u);  // 001555B9 push 0x00
    Push(c, 0x0u);  // 001555BB push 0x00
    Push(c, 0x0u);  // 001555BD push 0x00
    CallAt(c, R32(0x92216Cu), 0x001555C5);  // 001555BF call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 001555C5 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 001555C9 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 001555CC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 001555D3 pop esi
    c.esp = c.esp + 0x10u;  // 001555D4 add esp, 0x10
    return Ret(c);  // 001555D7 ret
}

// Tank_InitThreads (00156970): runs Tank_SetHealthBySkill (0x151270) and starts 0x13B200 and 0x121A00 as script threads on the entity
void Tank_InitThreads(X86Context& c) {
    Push(c, c.esi);  // 00156970 push esi
    c.esi = R32(c.esp + 0x8u);  // 00156971 mov esi, [esp+0x08]
    Push(c, c.ecx);  // 00156975 push ecx
    c.eax = c.esp;  // 00156976 mov eax, esp
    W32(c.eax, c.esi);  // 00156978 mov [eax], esi
    CallAt(c, 0x00151270, 0x0015697F);  // 0015697A call 0x00151270
    c.eax = c.esp;  // 0015697F mov eax, esp
    Push(c, 0x13B200u);  // 00156981 push 0x13B200
    Push(c, 0x0u);  // 00156986 push 0x00
    Push(c, 0x0u);  // 00156988 push 0x00
    Push(c, 0x0u);  // 0015698A push 0x00
    Push(c, 0x0u);  // 0015698C push 0x00
    W32(c.eax, c.esi);  // 0015698E mov [eax], esi
    CallAt(c, 0x0011A910, 0x00156995);  // 00156990 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 00156995 add esp, 0x14
    c.eax = c.esp;  // 00156998 mov eax, esp
    Push(c, 0x121A00u);  // 0015699A push 0x121A00
    Push(c, 0x0u);  // 0015699F push 0x00
    Push(c, 0x0u);  // 001569A1 push 0x00
    Push(c, 0x0u);  // 001569A3 push 0x00
    Push(c, 0x0u);  // 001569A5 push 0x00
    W32(c.eax, c.esi);  // 001569A7 mov [eax], esi
    CallAt(c, 0x0011A910, 0x001569AE);  // 001569A9 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 001569AE add esp, 0x18
    c.esi = Pop(c);  // 001569B1 pop esi
    return Ret(c);  // 001569B2 ret
}

// Mission_SetKeysCall151370 (001569C0): sets keys 0xD952B5CF and 0x5CD3D8B8 of the entity's script table to its arguments and calls 0x151370
void Mission_SetKeysCall151370(X86Context& c) {
    Push(c, c.esi);  // 001569C0 push esi
    Push(c, c.edi);  // 001569C1 push edi
    c.edi = R32(c.esp + 0xCu);  // 001569C2 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 001569C6 push edi
    CallAt(c, 0x0011DB20, 0x001569CC);  // 001569C7 call 0x0011DB20
    c.esi = c.eax;  // 001569CC mov esi, eax
    c.esp = c.esp + 0x4u;  // 001569CE add esp, 0x04
    if (c.esi == 0) {  // 001569D3 jnz 0x001569DA
        c.esi = 0x922E94u;  // 001569D5 mov esi, 0x922E94
    }
    Push(c, 0xD952B5CFu);  // 001569DA push 0xD952B5CF
    c.ecx = c.esi;  // 001569DF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001569E6);  // 001569E1 call 0x0011DB70
    if (c.eax == 0) {  // 001569E8 jnz 0x001569FF
        W32(c.esp + 0xCu, c.eax);  // 001569EA mov [esp+0x0C], eax
        c.eax = c.esp + 0xCu;  // 001569EE lea eax, [esp+0x0C]
        Push(c, c.eax);  // 001569F2 push eax
        Push(c, 0xD952B5CFu);  // 001569F3 push 0xD952B5CF
        c.ecx = c.esi;  // 001569F8 mov ecx, esi
        CallAt(c, 0x00458E10, 0x001569FF);  // 001569FA call 0x00458E10
    }
    c.ecx = R32(c.esp + 0x14u);  // 001569FF mov ecx, [esp+0x14]
    Push(c, c.edi);  // 00156A03 push edi
    W32(c.eax, c.ecx);  // 00156A04 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x00156A0B);  // 00156A06 call 0x0011DB20
    c.esi = c.eax;  // 00156A0B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00156A0D add esp, 0x04
    if (c.esi == 0) {  // 00156A12 jnz 0x00156A19
        c.esi = 0x922E94u;  // 00156A14 mov esi, 0x922E94
    }
    Push(c, 0x5CD3D8B8u);  // 00156A19 push 0x5CD3D8B8
    c.ecx = c.esi;  // 00156A1E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00156A25);  // 00156A20 call 0x0011DB70
    if (c.eax == 0) {  // 00156A27 jnz 0x00156A3B
        c.eax = R32(0x922EC0u);  // 00156A29 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00156A2E push eax
        Push(c, 0x5CD3D8B8u);  // 00156A2F push 0x5CD3D8B8
        c.ecx = c.esi;  // 00156A34 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00156A3B);  // 00156A36 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x18u);  // 00156A3B mov edx, [esp+0x18]
    W32(c.eax, c.edx);  // 00156A3F mov [eax], edx
    c.eax = R32(c.esp + 0x10u);  // 00156A41 mov eax, [esp+0x10]
    Push(c, c.eax);  // 00156A45 push eax
    Push(c, c.ecx);  // 00156A46 push ecx
    c.eax = c.esp;  // 00156A47 mov eax, esp
    W32(c.eax, c.edi);  // 00156A49 mov [eax], edi
    CallAt(c, 0x00151370, 0x00156A50);  // 00156A4B call 0x00151370
    c.esp = c.esp + 0x8u;  // 00156A50 add esp, 0x08
    c.edi = Pop(c);  // 00156A53 pop edi
    c.esi = Pop(c);  // 00156A54 pop esi
    return Ret(c);  // 00156A55 ret
}

// Mission_SetKeyCall151370 (00156A60): sets key 0xD952B5CF of the entity's script table to the argument and calls 0x151370
void Mission_SetKeyCall151370(X86Context& c) {
    Push(c, c.esi);  // 00156A60 push esi
    Push(c, c.edi);  // 00156A61 push edi
    c.edi = R32(c.esp + 0xCu);  // 00156A62 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 00156A66 push edi
    CallAt(c, 0x0011DB20, 0x00156A6C);  // 00156A67 call 0x0011DB20
    c.esi = c.eax;  // 00156A6C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00156A6E add esp, 0x04
    if (c.esi == 0) {  // 00156A73 jnz 0x00156A7A
        c.esi = 0x922E94u;  // 00156A75 mov esi, 0x922E94
    }
    Push(c, 0xD952B5CFu);  // 00156A7A push 0xD952B5CF
    c.ecx = c.esi;  // 00156A7F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00156A86);  // 00156A81 call 0x0011DB70
    if (c.eax == 0) {  // 00156A88 jnz 0x00156A9F
        W32(c.esp + 0xCu, c.eax);  // 00156A8A mov [esp+0x0C], eax
        c.eax = c.esp + 0xCu;  // 00156A8E lea eax, [esp+0x0C]
        Push(c, c.eax);  // 00156A92 push eax
        Push(c, 0xD952B5CFu);  // 00156A93 push 0xD952B5CF
        c.ecx = c.esi;  // 00156A98 mov ecx, esi
        CallAt(c, 0x00458E10, 0x00156A9F);  // 00156A9A call 0x00458E10
    }
    c.edx = R32(c.esp + 0x10u);  // 00156A9F mov edx, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 00156AA3 mov ecx, [esp+0x14]
    Push(c, c.edx);  // 00156AA7 push edx
    W32(c.eax, c.ecx);  // 00156AA8 mov [eax], ecx
    Push(c, c.ecx);  // 00156AAA push ecx
    c.eax = c.esp;  // 00156AAB mov eax, esp
    W32(c.eax, c.edi);  // 00156AAD mov [eax], edi
    CallAt(c, 0x00151370, 0x00156AB4);  // 00156AAF call 0x00151370
    c.esp = c.esp + 0x8u;  // 00156AB4 add esp, 0x08
    c.edi = Pop(c);  // 00156AB7 pop edi
    c.esi = Pop(c);  // 00156AB8 pop esi
    return Ret(c);  // 00156AB9 ret
}

// PanzerIV_Init2 (001578F0): names the entity "panzerIV" (0x9225F0), runs 0x1523E0 and starts the functor threads 0x13D9A0 and 0x128780 (0x92216C)
void PanzerIV_Init2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001578F0 push 0xFFFFFFFF
    Push(c, 0x36D620u);  // 001578F2 push 0x36D620
    c.eax = R32(c.fs_base);  // 001578F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001578FD push eax
    W32(c.fs_base, c.esp);  // 001578FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00157905 push ecx
    Push(c, c.esi);  // 00157906 push esi
    Push(c, 0x7F499Cu);  // 00157907 push 0x7F499C
    c.ecx = c.esp + 0x8u;  // 0015790C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00157915);  // 00157910 call 0x0011EB50
    c.esi = R32(c.esp + 0x18u);  // 00157915 mov esi, [esp+0x18]
    c.eax = c.esp + 0x4u;  // 00157919 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0015791D push eax
    Push(c, c.esi);  // 0015791E push esi
    W32(c.esp + 0x18u, 0x0u);  // 0015791F mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x9225F0u), 0x0015792D);  // 00157927 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0015792D add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00157930 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00157934 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00157941);  // 0015793C call 0x0011D640
    Push(c, c.ecx);  // 00157941 push ecx
    c.eax = c.esp;  // 00157942 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00157944 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00157948 mov [eax], esi
    CallAt(c, 0x001523E0, 0x0015794F);  // 0015794A call 0x001523E0
    Push(c, 0xCu);  // 0015794F push 0x0C
    CallAt(c, R32(0x922928u), 0x00157957);  // 00157951 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00157957 add esp, 0x08
    if (c.eax != 0) {  // 0015795C jz 0x00157970
        W32(c.eax, 0x7F5BA0u);  // 0015795E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x13D9A0u);  // 00157964 mov dword ptr [eax+0x04], 0x13D9A0
        W32(c.eax + 0x8u, c.esi);  // 0015796B mov [eax+0x08], esi
        goto loc_00157972;  // 0015796E jmp 0x00157972
    }
    c.eax = 0u;  // 00157970 xor eax, eax
loc_00157972:
    Push(c, 0x0u);  // 00157972 push 0x00
    Push(c, c.eax);  // 00157974 push eax
    Push(c, c.esi);  // 00157975 push esi
    Push(c, 0x0u);  // 00157976 push 0x00
    Push(c, 0x0u);  // 00157978 push 0x00
    Push(c, 0x0u);  // 0015797A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00157982);  // 0015797C call [0x0092216C]
    Push(c, 0xCu);  // 00157982 push 0x0C
    CallAt(c, R32(0x922928u), 0x0015798A);  // 00157984 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0015798A add esp, 0x1C
    if (c.eax != 0) {  // 0015798F jz 0x001579A3
        W32(c.eax, 0x7F5BA0u);  // 00157991 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x128780u);  // 00157997 mov dword ptr [eax+0x04], 0x128780
        W32(c.eax + 0x8u, c.esi);  // 0015799E mov [eax+0x08], esi
        goto loc_001579A5;  // 001579A1 jmp 0x001579A5
    }
    c.eax = 0u;  // 001579A3 xor eax, eax
loc_001579A5:
    Push(c, 0x0u);  // 001579A5 push 0x00
    Push(c, c.eax);  // 001579A7 push eax
    Push(c, c.esi);  // 001579A8 push esi
    Push(c, 0x0u);  // 001579A9 push 0x00
    Push(c, 0x0u);  // 001579AB push 0x00
    Push(c, 0x0u);  // 001579AD push 0x00
    CallAt(c, R32(0x92216Cu), 0x001579B5);  // 001579AF call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 001579B5 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 001579B9 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 001579BC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 001579C3 pop esi
    c.esp = c.esp + 0x10u;  // 001579C4 add esp, 0x10
    return Ret(c);  // 001579C7 ret
}

// PanzerIV_Init3 (001579D0): names the entity "panzerIV" (0x9225F0), runs 0x152800 and starts the functor threads 0x13E770 and 0x128780 (0x92216C)
void PanzerIV_Init3(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001579D0 push 0xFFFFFFFF
    Push(c, 0x36D632u);  // 001579D2 push 0x36D632
    c.eax = R32(c.fs_base);  // 001579D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001579DD push eax
    W32(c.fs_base, c.esp);  // 001579DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001579E5 push ecx
    Push(c, c.esi);  // 001579E6 push esi
    Push(c, 0x7F499Cu);  // 001579E7 push 0x7F499C
    c.ecx = c.esp + 0x8u;  // 001579EC lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x001579F5);  // 001579F0 call 0x0011EB50
    c.esi = R32(c.esp + 0x18u);  // 001579F5 mov esi, [esp+0x18]
    c.eax = c.esp + 0x4u;  // 001579F9 lea eax, [esp+0x04]
    Push(c, c.eax);  // 001579FD push eax
    Push(c, c.esi);  // 001579FE push esi
    W32(c.esp + 0x18u, 0x0u);  // 001579FF mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x9225F0u), 0x00157A0D);  // 00157A07 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00157A0D add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00157A10 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00157A14 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00157A21);  // 00157A1C call 0x0011D640
    Push(c, c.ecx);  // 00157A21 push ecx
    c.eax = c.esp;  // 00157A22 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00157A24 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00157A28 mov [eax], esi
    CallAt(c, 0x00152800, 0x00157A2F);  // 00157A2A call 0x00152800
    Push(c, 0xCu);  // 00157A2F push 0x0C
    CallAt(c, R32(0x922928u), 0x00157A37);  // 00157A31 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00157A37 add esp, 0x08
    if (c.eax != 0) {  // 00157A3C jz 0x00157A50
        W32(c.eax, 0x7F5BA0u);  // 00157A3E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x13E770u);  // 00157A44 mov dword ptr [eax+0x04], 0x13E770
        W32(c.eax + 0x8u, c.esi);  // 00157A4B mov [eax+0x08], esi
        goto loc_00157A52;  // 00157A4E jmp 0x00157A52
    }
    c.eax = 0u;  // 00157A50 xor eax, eax
loc_00157A52:
    Push(c, 0x0u);  // 00157A52 push 0x00
    Push(c, c.eax);  // 00157A54 push eax
    Push(c, c.esi);  // 00157A55 push esi
    Push(c, 0x0u);  // 00157A56 push 0x00
    Push(c, 0x0u);  // 00157A58 push 0x00
    Push(c, 0x0u);  // 00157A5A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00157A62);  // 00157A5C call [0x0092216C]
    Push(c, 0xCu);  // 00157A62 push 0x0C
    CallAt(c, R32(0x922928u), 0x00157A6A);  // 00157A64 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00157A6A add esp, 0x1C
    if (c.eax != 0) {  // 00157A6F jz 0x00157A83
        W32(c.eax, 0x7F5BA0u);  // 00157A71 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x128860u);  // 00157A77 mov dword ptr [eax+0x04], 0x128860
        W32(c.eax + 0x8u, c.esi);  // 00157A7E mov [eax+0x08], esi
        goto loc_00157A85;  // 00157A81 jmp 0x00157A85
    }
    c.eax = 0u;  // 00157A83 xor eax, eax
loc_00157A85:
    Push(c, 0x0u);  // 00157A85 push 0x00
    Push(c, c.eax);  // 00157A87 push eax
    Push(c, c.esi);  // 00157A88 push esi
    Push(c, 0x0u);  // 00157A89 push 0x00
    Push(c, 0x0u);  // 00157A8B push 0x00
    Push(c, 0x0u);  // 00157A8D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00157A95);  // 00157A8F call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 00157A95 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 00157A99 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00157A9C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00157AA3 pop esi
    c.esp = c.esp + 0x10u;  // 00157AA4 add esp, 0x10
    return Ret(c);  // 00157AA7 ret
}

// Mission_Call1529C0 (00157AB0): forwards its arguments to 0x1529C0 with the flag 1
void Mission_Call1529C0(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 00157AB0 mov edx, [esp+0x04]
    Push(c, c.ecx);  // 00157AB4 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00157AB5 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 00157AB9 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00157ABB mov byte ptr [eax], 0x01
    c.eax = R32(c.esp + 0x10u);  // 00157ABE mov eax, [esp+0x10]
    Push(c, c.eax);  // 00157AC2 push eax
    Push(c, c.ecx);  // 00157AC3 push ecx
    Push(c, c.ecx);  // 00157AC4 push ecx
    c.eax = c.esp;  // 00157AC5 mov eax, esp
    W32(c.eax, c.edx);  // 00157AC7 mov [eax], edx
    CallAt(c, 0x001529C0, 0x00157ACE);  // 00157AC9 call 0x001529C0
    c.esp = c.esp + 0x10u;  // 00157ACE add esp, 0x10
    return Ret(c);  // 00157AD1 ret
}

// Mission_Call1529C0_Undef (00159CC0): calls 0x1529C0 with the undefined int twice and the flag 1
void Mission_Call1529C0_Undef(X86Context& c) {
    c.eax = R32(0x922EC0u);  // 00159CC0 mov eax, [0x00922EC0]
    c.ecx = c.eax;  // 00159CC5 mov ecx, eax
    Push(c, c.ecx);  // 00159CC7 push ecx
    c.edx = c.esp;  // 00159CC8 mov edx, esp
    Push(c, c.ecx);  // 00159CCA push ecx
    Push(c, c.eax);  // 00159CCB push eax
    Push(c, c.ecx);  // 00159CCC push ecx
    c.ecx = R32(c.esp + 0x14u);  // 00159CCD mov ecx, [esp+0x14]
    c.eax = c.esp;  // 00159CD1 mov eax, esp
    W8(c.edx, uint8_t(0x1u));  // 00159CD3 mov byte ptr [edx], 0x01
    W32(c.eax, c.ecx);  // 00159CD6 mov [eax], ecx
    CallAt(c, 0x001529C0, 0x00159CDD);  // 00159CD8 call 0x001529C0
    c.esp = c.esp + 0x10u;  // 00159CDD add esp, 0x10
    return Ret(c);  // 00159CE0 ret
}

// Mission_Call1529C0_UndefArg (00159CF0): calls 0x1529C0 with its argument, the undefined int and the flag 1
void Mission_Call1529C0_UndefArg(X86Context& c) {
    c.eax = R32(0x922EC0u);  // 00159CF0 mov eax, [0x00922EC0]
    Push(c, c.ecx);  // 00159CF5 push ecx
    c.ecx = c.esp;  // 00159CF6 mov ecx, esp
    Push(c, c.eax);  // 00159CF8 push eax
    c.eax = R32(c.esp + 0x10u);  // 00159CF9 mov eax, [esp+0x10]
    Push(c, c.eax);  // 00159CFD push eax
    Push(c, c.ecx);  // 00159CFE push ecx
    W8(c.ecx, uint8_t(0x1u));  // 00159CFF mov byte ptr [ecx], 0x01
    c.ecx = R32(c.esp + 0x14u);  // 00159D02 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 00159D06 mov eax, esp
    W32(c.eax, c.ecx);  // 00159D08 mov [eax], ecx
    CallAt(c, 0x001529C0, 0x00159D0F);  // 00159D0A call 0x001529C0
    c.esp = c.esp + 0x10u;  // 00159D0F add esp, 0x10
    return Ret(c);  // 00159D12 ret
}

// Mission_Call157B40_Undef (00159D20): calls 0x157B40 with the undefined handle (0x922EBC) twice
void Mission_Call157B40_Undef(X86Context& c) {
    c.eax = R32(0x922EBCu);  // 00159D20 mov eax, [0x00922EBC]
    Push(c, c.eax);  // 00159D25 push eax
    Push(c, c.eax);  // 00159D26 push eax
    CallAt(c, 0x00157B40, 0x00159D2C);  // 00159D27 call 0x00157B40
    c.esp = c.esp + 0x8u;  // 00159D2C add esp, 0x08
    return Ret(c);  // 00159D2F ret
}

// Mission_Call157B40 (00159D30): calls 0x157B40 with its argument and the undefined handle (0x922EBC)
void Mission_Call157B40(X86Context& c) {
    c.eax = R32(0x922EBCu);  // 00159D30 mov eax, [0x00922EBC]
    c.ecx = R32(c.esp + 0x4u);  // 00159D35 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 00159D39 push eax
    Push(c, c.ecx);  // 00159D3A push ecx
    CallAt(c, 0x00157B40, 0x00159D40);  // 00159D3B call 0x00157B40
    c.esp = c.esp + 0x8u;  // 00159D40 add esp, 0x08
    return Ret(c);  // 00159D43 ret
}

// Mission_Call157E60 (00159D50): calls 0x157E60 with its vector, string and the undefined handle and returns its result
void Mission_Call157E60(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00159D50 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00159D56 push 0xFFFFFFFF
    Push(c, 0x36D942u);  // 00159D58 push 0x36D942
    Push(c, c.eax);  // 00159D5D push eax
    W32(c.fs_base, c.esp);  // 00159D5E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00159D65 push esi
    c.eax = R32(0x922EBCu);  // 00159D66 mov eax, [0x00922EBC]
    c.edx = R32(c.esp + 0x20u);  // 00159D6B mov edx, [esp+0x20]
    Push(c, c.eax);  // 00159D6F push eax
    Push(c, c.eax);  // 00159D70 push eax
    c.eax = R32(c.esp + 0x34u);  // 00159D71 mov eax, [esp+0x34]
    Push(c, c.eax);  // 00159D75 push eax
    c.eax = R32(c.esp + 0x30u);  // 00159D76 mov eax, [esp+0x30]
    c.esp = c.esp - 0xCu;  // 00159D7A sub esp, 0x0C
    c.ecx = c.esp;  // 00159D7D mov ecx, esp
    W32(c.ecx, c.edx);  // 00159D7F mov [ecx], edx
    c.edx = R32(c.esp + 0x40u);  // 00159D81 mov edx, [esp+0x40]
    W32(c.ecx + 0x4u, c.eax);  // 00159D85 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x34u);  // 00159D88 mov eax, [esp+0x34]
    Push(c, c.eax);  // 00159D8C push eax
    Push(c, c.ecx);  // 00159D8D push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00159D8E mov [ecx+0x08], edx
    c.edx = c.esp + 0x38u;  // 00159D91 lea edx, [esp+0x38]
    c.ecx = c.esp;  // 00159D95 mov ecx, esp
    W32(c.esp + 0x4Cu, c.esp);  // 00159D97 mov [esp+0x4C], esp
    Push(c, c.edx);  // 00159D9B push edx
    W32(c.esp + 0x30u, 0x0u);  // 00159D9C mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D5E0, 0x00159DA9);  // 00159DA4 call 0x0011D5E0
    c.esi = R32(c.esp + 0x34u);  // 00159DA9 mov esi, [esp+0x34]
    Push(c, c.esi);  // 00159DAD push esi
    CallAt(c, 0x00157E60, 0x00159DB3);  // 00159DAE call 0x00157E60
    c.esp = c.esp + 0x24u;  // 00159DB3 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 00159DB6 lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00159DBA mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00159DC7);  // 00159DC2 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00159DC7 mov ecx, [esp+0x04]
    c.eax = c.esi;  // 00159DCB mov eax, esi
    W32(c.fs_base, c.ecx);  // 00159DCD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00159DD4 pop esi
    c.esp = c.esp + 0xCu;  // 00159DD5 add esp, 0x0C
    return Ret(c);  // 00159DD8 ret
}

// Mission_Call1580A0_Undef (00159DE0): calls 0x1580A0 with the undefined handle and the flag 0
void Mission_Call1580A0_Undef(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 00159DE0 mov edx, [esp+0x04]
    Push(c, c.ecx);  // 00159DE4 push ecx
    c.eax = c.esp;  // 00159DE5 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 00159DE7 mov byte ptr [eax], 0x00
    c.eax = R32(0x922EBCu);  // 00159DEA mov eax, [0x00922EBC]
    Push(c, c.eax);  // 00159DEF push eax
    Push(c, c.ecx);  // 00159DF0 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 00159DF1 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 00159DF5 mov eax, esp
    W32(c.eax, c.ecx);  // 00159DF7 mov [eax], ecx
    Push(c, c.ecx);  // 00159DF9 push ecx
    c.eax = c.esp;  // 00159DFA mov eax, esp
    W32(c.eax, c.edx);  // 00159DFC mov [eax], edx
    CallAt(c, 0x001580A0, 0x00159E03);  // 00159DFE call 0x001580A0
    c.esp = c.esp + 0x10u;  // 00159E03 add esp, 0x10
    return Ret(c);  // 00159E06 ret
}

// Mission_Call1580A0 (00159E10): forwards its arguments to 0x1580A0 with the flag 0
void Mission_Call1580A0(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 00159E10 mov edx, [esp+0x04]
    Push(c, c.ecx);  // 00159E14 push ecx
    c.eax = c.esp;  // 00159E15 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 00159E17 mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0x10u);  // 00159E1A mov eax, [esp+0x10]
    Push(c, c.eax);  // 00159E1E push eax
    Push(c, c.ecx);  // 00159E1F push ecx
    c.ecx = R32(c.esp + 0x14u);  // 00159E20 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 00159E24 mov eax, esp
    W32(c.eax, c.ecx);  // 00159E26 mov [eax], ecx
    Push(c, c.ecx);  // 00159E28 push ecx
    c.eax = c.esp;  // 00159E29 mov eax, esp
    W32(c.eax, c.edx);  // 00159E2B mov [eax], edx
    CallAt(c, 0x001580A0, 0x00159E32);  // 00159E2D call 0x001580A0
    c.esp = c.esp + 0x10u;  // 00159E32 add esp, 0x10
    return Ret(c);  // 00159E35 ret
}

// Mission_Call158AA0_Level (0015AA50): calls 0x158AA0 with the level value (0x922E84) and its arguments
void Mission_Call158AA0_Level(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 0015AA50 mov edx, [esp+0x08]
    Push(c, c.ecx);  // 0015AA54 push ecx
    c.ecx = R32(0x922E84u);  // 0015AA55 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 0015AA5B mov eax, esp
    W32(c.eax, c.ecx);  // 0015AA5D mov [eax], ecx
    Push(c, c.ecx);  // 0015AA5F push ecx
    c.eax = c.esp;  // 0015AA60 mov eax, esp
    Push(c, c.ecx);  // 0015AA62 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0015AA63 mov ecx, [esp+0x10]
    W32(c.eax, c.edx);  // 0015AA67 mov [eax], edx
    c.eax = c.esp;  // 0015AA69 mov eax, esp
    W32(c.eax, c.ecx);  // 0015AA6B mov [eax], ecx
    CallAt(c, 0x00158AA0, 0x0015AA72);  // 0015AA6D call 0x00158AA0
    c.esp = c.esp + 0xCu;  // 0015AA72 add esp, 0x0C
    return Ret(c);  // 0015AA75 ret
}

// Mission_NamedEntCall1580A0 (0015AB50): finds the entity by name (0x1366B0) and, when valid (0x922214), calls 0x1580A0 on it with the flag 0
void Mission_NamedEntCall1580A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0015AB50 push 0xFFFFFFFF
    Push(c, 0x36D995u);  // 0015AB52 push 0x36D995
    c.eax = R32(c.fs_base);  // 0015AB57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0015AB5D push eax
    W32(c.fs_base, c.esp);  // 0015AB5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0015AB65 push ecx
    Push(c, c.esi);  // 0015AB66 push esi
    Push(c, c.ecx);  // 0015AB67 push ecx
    c.eax = c.esp + 0x1Cu;  // 0015AB68 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 0015AB6C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0015AB6E mov [esp+0x08], esp
    Push(c, c.eax);  // 0015AB72 push eax
    W32(c.esp + 0x18u, 0x0u);  // 0015AB73 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x0015AB80);  // 0015AB7B call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 0015AB80 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0015AB84 push ecx
    CallAt(c, 0x001366B0, 0x0015AB8A);  // 0015AB85 call 0x001366B0
    c.esi = R32(c.esp + 0xCu);  // 0015AB8A mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0015AB8E push esi
    CallAt(c, R32(0x922214u), 0x0015AB95);  // 0015AB8F call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0015AB95 add esp, 0x0C
    if (c.eax != 0) {  // 0015AB9A jz 0x0015ABBD
        c.edx = R32(c.esp + 0x20u);  // 0015AB9C mov edx, [esp+0x20]
        Push(c, c.ecx);  // 0015ABA0 push ecx
        c.eax = c.esp;  // 0015ABA1 mov eax, esp
        Push(c, c.edx);  // 0015ABA3 push edx
        W8(c.eax, uint8_t(0x0u));  // 0015ABA4 mov byte ptr [eax], 0x00
        Push(c, c.ecx);  // 0015ABA7 push ecx
        c.ecx = R32(c.esp + 0x28u);  // 0015ABA8 mov ecx, [esp+0x28]
        c.eax = c.esp;  // 0015ABAC mov eax, esp
        W32(c.eax, c.ecx);  // 0015ABAE mov [eax], ecx
        Push(c, c.ecx);  // 0015ABB0 push ecx
        c.eax = c.esp;  // 0015ABB1 mov eax, esp
        W32(c.eax, c.esi);  // 0015ABB3 mov [eax], esi
        CallAt(c, 0x001580A0, 0x0015ABBA);  // 0015ABB5 call 0x001580A0
        c.esp = c.esp + 0x10u;  // 0015ABBA add esp, 0x10
    }
    c.ecx = c.esp + 0x18u;  // 0015ABBD lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0015ABC1 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0015ABCE);  // 0015ABC9 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0015ABCE mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0015ABD2 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0015ABD9 pop esi
    c.esp = c.esp + 0x10u;  // 0015ABDA add esp, 0x10
    return Ret(c);  // 0015ABDD ret
}

// Mission_NamedEntCall15AA80 (0015ABE0): finds the entity by name (0x1366B0) and, when valid (0x922214), calls 0x15AA80 on it with the argument
void Mission_NamedEntCall15AA80(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0015ABE0 push 0xFFFFFFFF
    Push(c, 0x36D9A7u);  // 0015ABE2 push 0x36D9A7
    c.eax = R32(c.fs_base);  // 0015ABE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0015ABED push eax
    W32(c.fs_base, c.esp);  // 0015ABEE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0015ABF5 push ecx
    Push(c, c.esi);  // 0015ABF6 push esi
    Push(c, c.ecx);  // 0015ABF7 push ecx
    c.eax = c.esp + 0x1Cu;  // 0015ABF8 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 0015ABFC mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0015ABFE mov [esp+0x08], esp
    Push(c, c.eax);  // 0015AC02 push eax
    W32(c.esp + 0x18u, 0x0u);  // 0015AC03 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x0015AC10);  // 0015AC0B call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 0015AC10 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0015AC14 push ecx
    CallAt(c, 0x001366B0, 0x0015AC1A);  // 0015AC15 call 0x001366B0
    c.esi = R32(c.esp + 0xCu);  // 0015AC1A mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0015AC1E push esi
    CallAt(c, R32(0x922214u), 0x0015AC25);  // 0015AC1F call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0015AC25 add esp, 0x0C
    if (c.eax != 0) {  // 0015AC2A jz 0x0015AC42
        c.edx = R32(c.esp + 0x1Cu);  // 0015AC2C mov edx, [esp+0x1C]
        Push(c, c.edx);  // 0015AC30 push edx
        Push(c, c.ecx);  // 0015AC31 push ecx
        c.eax = c.esp;  // 0015AC32 mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 0015AC34 mov [esp+0x0C], esp
        W32(c.eax, c.esi);  // 0015AC38 mov [eax], esi
        CallAt(c, 0x0015AA80, 0x0015AC3F);  // 0015AC3A call 0x0015AA80
        c.esp = c.esp + 0x8u;  // 0015AC3F add esp, 0x08
    }
    c.ecx = c.esp + 0x18u;  // 0015AC42 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0015AC46 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0015AC53);  // 0015AC4E call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0015AC53 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0015AC57 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0015AC5E pop esi
    c.esp = c.esp + 0x10u;  // 0015AC5F add esp, 0x10
    return Ret(c);  // 0015AC62 ret
}

// Mission_NamedEntCall15AAE0 (0015AC70): finds the entity by name (0x1366B0) and, when valid (0x922214), calls 0x15AAE0 on it with the argument
void Mission_NamedEntCall15AAE0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0015AC70 push 0xFFFFFFFF
    Push(c, 0x36D9B9u);  // 0015AC72 push 0x36D9B9
    c.eax = R32(c.fs_base);  // 0015AC77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0015AC7D push eax
    W32(c.fs_base, c.esp);  // 0015AC7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0015AC85 push ecx
    Push(c, c.esi);  // 0015AC86 push esi
    Push(c, c.ecx);  // 0015AC87 push ecx
    c.eax = c.esp + 0x1Cu;  // 0015AC88 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 0015AC8C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0015AC8E mov [esp+0x08], esp
    Push(c, c.eax);  // 0015AC92 push eax
    W32(c.esp + 0x18u, 0x0u);  // 0015AC93 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x0015ACA0);  // 0015AC9B call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 0015ACA0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0015ACA4 push ecx
    CallAt(c, 0x001366B0, 0x0015ACAA);  // 0015ACA5 call 0x001366B0
    c.esi = R32(c.esp + 0xCu);  // 0015ACAA mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0015ACAE push esi
    CallAt(c, R32(0x922214u), 0x0015ACB5);  // 0015ACAF call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0015ACB5 add esp, 0x0C
    if (c.eax != 0) {  // 0015ACBA jz 0x0015ACD2
        c.edx = R32(c.esp + 0x1Cu);  // 0015ACBC mov edx, [esp+0x1C]
        Push(c, c.edx);  // 0015ACC0 push edx
        Push(c, c.ecx);  // 0015ACC1 push ecx
        c.eax = c.esp;  // 0015ACC2 mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 0015ACC4 mov [esp+0x0C], esp
        W32(c.eax, c.esi);  // 0015ACC8 mov [eax], esi
        CallAt(c, 0x0015AAE0, 0x0015ACCF);  // 0015ACCA call 0x0015AAE0
        c.esp = c.esp + 0x8u;  // 0015ACCF add esp, 0x08
    }
    c.ecx = c.esp + 0x18u;  // 0015ACD2 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0015ACD6 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0015ACE3);  // 0015ACDE call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0015ACE3 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0015ACE7 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0015ACEE pop esi
    c.esp = c.esp + 0x10u;  // 0015ACEF add esp, 0x10
    return Ret(c);  // 0015ACF2 ret
}

// Mission_NamedEntCall1580A0_Undef (0015AD00): runs Mission_NamedEntCall1580A0 (0x15AB50) with the undefined handle
void Mission_NamedEntCall1580A0_Undef(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0015AD00 push 0xFFFFFFFF
    Push(c, 0x36D9CBu);  // 0015AD02 push 0x36D9CB
    c.eax = R32(c.fs_base);  // 0015AD07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0015AD0D push eax
    W32(c.fs_base, c.esp);  // 0015AD0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0015AD15 push ecx
    c.eax = R32(0x922EBCu);  // 0015AD16 mov eax, [0x00922EBC]
    Push(c, c.eax);  // 0015AD1B push eax
    Push(c, c.ecx);  // 0015AD1C push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0015AD1D mov ecx, [esp+0x20]
    c.eax = c.esp;  // 0015AD21 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0015AD23 mov [esp+0x08], esp
    Push(c, c.ecx);  // 0015AD27 push ecx
    W32(c.eax, c.ecx);  // 0015AD28 mov [eax], ecx
    c.edx = c.esp + 0x20u;  // 0015AD2A lea edx, [esp+0x20]
    c.ecx = c.esp;  // 0015AD2E mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0015AD30 mov [esp+0x24], esp
    Push(c, c.edx);  // 0015AD34 push edx
    W32(c.esp + 0x1Cu, 0x0u);  // 0015AD35 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D5E0, 0x0015AD42);  // 0015AD3D call 0x0011D5E0
    CallAt(c, 0x0015AB50, 0x0015AD47);  // 0015AD42 call 0x0015AB50
    c.esp = c.esp + 0xCu;  // 0015AD47 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 0015AD4A lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0015AD4E mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0015AD5B);  // 0015AD56 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0015AD5B mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0015AD5F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0015AD66 add esp, 0x10
    return Ret(c);  // 0015AD69 ret
}

// Mission_CallLevelTable458 (0015BCF0): looks the argument up in the level's table at +0x458 (0x461120) and passes it to 0x9221DC
void Mission_CallLevelTable458(X86Context& c) {
    c.ecx = R32(0x922EE0u);  // 0015BCF0 mov ecx, [0x00922EE0]
    c.eax = c.esp + 0x8u;  // 0015BCF6 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0015BCFA push eax
    c.ecx = c.ecx + 0x458u;  // 0015BCFB add ecx, 0x458
    CallAt(c, 0x00461120, 0x0015BD06);  // 0015BD01 call 0x00461120
    c.ecx = R32(c.esp + 0x4u);  // 0015BD06 mov ecx, [esp+0x04]
    Push(c, 0x0u);  // 0015BD0A push 0x00
    Push(c, 0x0u);  // 0015BD0C push 0x00
    Push(c, 0x0u);  // 0015BD0E push 0x00
    Push(c, c.eax);  // 0015BD10 push eax
    Push(c, c.ecx);  // 0015BD11 push ecx
    CallAt(c, R32(0x9221DCu), 0x0015BD18);  // 0015BD12 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0015BD18 add esp, 0x14
    return Ret(c);  // 0015BD1B ret
}

// Mission_OakAnimSetup (0015D480): sets the level's vector for "p_env_oak_grn_med_b_d_anim_stnd" (+0x3B4) and its model name "p_env_oak_grn_med_b" (+0x388)
void Mission_OakAnimSetup(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0015D480 sub esp, 0x10
    c.xmm[0] = X86Xmm{};  // 0015D483 xorps xmm0, xmm0
    c.eax = c.esp;  // 0015D486 lea eax, [esp]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0015D489 movss [esp+0x04], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0015D48F movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x824FECu));  // 0015D495 movss xmm0, dword ptr [0x00824FEC]
    Push(c, 0x824FCCu);  // 0015D49D push 0x824FCC
    Push(c, c.eax);  // 0015D4A2 push eax
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0015D4A3 movss [esp+0x14], xmm0
    CallAt(c, 0x0011D890, 0x0015D4AE);  // 0015D4A9 call 0x0011D890
    c.ecx = R32(0x922EE0u);  // 0015D4AE mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0015D4B4 add esp, 0x08
    Push(c, c.eax);  // 0015D4B7 push eax
    c.ecx = c.ecx + 0x3B4u;  // 0015D4B8 add ecx, 0x3B4
    CallAt(c, 0x0017ED70, 0x0015D4C3);  // 0015D4BE call 0x0017ED70
    c.ecx = R32(c.esp + 0x4u);  // 0015D4C3 mov ecx, [esp+0x04]
    c.edx = R32(c.esp + 0x8u);  // 0015D4C7 mov edx, [esp+0x08]
    W32(c.eax, c.ecx);  // 0015D4CB mov [eax], ecx
    c.ecx = R32(c.esp + 0xCu);  // 0015D4CD mov ecx, [esp+0x0C]
    W32(c.eax + 0x4u, c.edx);  // 0015D4D1 mov [eax+0x04], edx
    Push(c, 0x824FB8u);  // 0015D4D4 push 0x824FB8
    c.edx = c.esp + 0x4u;  // 0015D4D9 lea edx, [esp+0x04]
    Push(c, 0x824FCCu);  // 0015D4DD push 0x824FCC
    Push(c, c.edx);  // 0015D4E2 push edx
    W32(c.eax + 0x8u, c.ecx);  // 0015D4E3 mov [eax+0x08], ecx
    CallAt(c, 0x0011D890, 0x0015D4EB);  // 0015D4E6 call 0x0011D890
    c.ecx = R32(0x922EE0u);  // 0015D4EB mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0015D4F1 add esp, 0x08
    Push(c, c.eax);  // 0015D4F4 push eax
    c.ecx = c.ecx + 0x388u;  // 0015D4F5 add ecx, 0x388
    CallAt(c, 0x00461120, 0x0015D500);  // 0015D4FB call 0x00461120
    c.ecx = c.eax;  // 0015D500 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0015D507);  // 0015D502 call 0x0011DD20
    c.esp = c.esp + 0x10u;  // 0015D507 add esp, 0x10
    return Ret(c);  // 0015D50A ret
}

// Mission_LevelCheck438C482F (0015E450): copies the level table at +0x57C and, when key 0x438C482F is missing (0x461120), calls 0x15D170 with the level values
void Mission_LevelCheck438C482F(X86Context& c) {
    c.esp = c.esp - 0x2Cu;  // 0015E450 sub esp, 0x2C
    c.eax = R32(0x922EE0u);  // 0015E453 mov eax, [0x00922EE0]
    c.eax = c.eax + 0x57Cu;  // 0015E458 add eax, 0x57C
    Push(c, c.eax);  // 0015E45D push eax
    c.ecx = c.esp + 0x8u;  // 0015E45E lea ecx, [esp+0x08]
    CallAt(c, 0x00460D40, 0x0015E467);  // 0015E462 call 0x00460D40
    c.ecx = c.esp + 0x4u;  // 0015E467 lea ecx, [esp+0x04]
    CallAt(c, 0x0045EBE0, 0x0015E470);  // 0015E46B call 0x0045EBE0
    c.ecx = R32(0x922EE0u);  // 0015E470 mov ecx, [0x00922EE0]
    c.eax = c.esp;  // 0015E476 lea eax, [esp]
    Push(c, c.eax);  // 0015E479 push eax
    c.ecx = c.ecx + 0x57Cu;  // 0015E47A add ecx, 0x57C
    W32(c.esp + 0x4u, 0x438C482Fu);  // 0015E480 mov dword ptr [esp+0x04], 0x438C482F
    CallAt(c, 0x00461120, 0x0015E48D);  // 0015E488 call 0x00461120
    if (R32(c.eax) == 0x0u) {  // 0015E490 jnz 0x0015E4BA
        Push(c, c.ecx);  // 0015E492 push ecx
        c.ecx = c.esp;  // 0015E493 mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 0015E495 mov [esp+0x04], esp
        Push(c, 0x922E90u);  // 0015E499 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x0015E4A3);  // 0015E49E call 0x0011D5E0
        Push(c, c.ecx);  // 0015E4A3 push ecx
        c.ecx = R32(0x922E84u);  // 0015E4A4 mov ecx, [0x00922E84]
        c.eax = c.esp;  // 0015E4AA mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 0015E4AC mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 0015E4B0 mov [eax], ecx
        CallAt(c, 0x0015D170, 0x0015E4B7);  // 0015E4B2 call 0x0015D170
        c.esp = c.esp + 0x8u;  // 0015E4B7 add esp, 0x08
    }
    c.esp = c.esp + 0x2Cu;  // 0015E4BA add esp, 0x2C
    return Ret(c);  // 0015E4BD ret
}

// Mission_StartThread15BDE0_A (0015FD60): starts 0x15BDE0 as a thread (0x17B0C0) with the undefined values as its missing arguments
void Mission_StartThread15BDE0_A(X86Context& c) {
    c.esp = c.esp - 0x14u;  // 0015FD60 sub esp, 0x14
    c.eax = R32(0x922EB4u);  // 0015FD63 mov eax, [0x00922EB4]
    LoadSS(c, 0, R32(0x922EACu));  // 0015FD68 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = c.esp;  // 0015FD70 lea ecx, [esp]
    Push(c, c.ecx);  // 0015FD73 push ecx
    Push(c, 0x922EA4u);  // 0015FD74 push 0x922EA4
    W32(c.esp + 0x8u, c.eax);  // 0015FD79 mov [esp+0x08], eax
    c.eax = R32(0x922EC0u);  // 0015FD7D mov eax, [0x00922EC0]
    c.edx = c.esp + 0xCu;  // 0015FD82 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0015FD86 push edx
    Push(c, 0x922EA4u);  // 0015FD87 push 0x922EA4
    W32(c.esp + 0x1Cu, c.eax);  // 0015FD8C mov [esp+0x1C], eax
    W32(c.esp + 0x20u, c.eax);  // 0015FD90 mov [esp+0x20], eax
    c.eax = c.esp + 0x18u;  // 0015FD94 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0015FD98 push eax
    c.ecx = c.esp + 0x20u;  // 0015FD99 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0015FD9D push ecx
    c.edx = c.esp + 0x28u;  // 0015FD9E lea edx, [esp+0x28]
    Push(c, c.edx);  // 0015FDA2 push edx
    c.eax = c.esp + 0x38u;  // 0015FDA3 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0015FDA7 push eax
    Push(c, c.ecx);  // 0015FDA8 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0015FDA9 mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 0015FDAD mov eax, esp
    Push(c, 0x15BDE0u);  // 0015FDAF push 0x15BDE0
    Push(c, 0x0u);  // 0015FDB4 push 0x00
    Push(c, 0x0u);  // 0015FDB6 push 0x00
    Push(c, 0x0u);  // 0015FDB8 push 0x00
    Push(c, 0x0u);  // 0015FDBA push 0x00
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0015FDBC movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0015FDC2 movss [esp+0x40], xmm0
    W32(c.eax, c.ecx);  // 0015FDC8 mov [eax], ecx
    CallAt(c, 0x0017B0C0, 0x0015FDCF);  // 0015FDCA call 0x0017B0C0
    c.esp = c.esp + 0x4Cu;  // 0015FDCF add esp, 0x4C
    return Ret(c);  // 0015FDD2 ret
}

// Mission_StartThread15BDE0_B (0015FDE0): starts 0x15BDE0 as a thread (0x17B0C0) with the undefined values as its missing arguments
void Mission_StartThread15BDE0_B(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0015FDE0 sub esp, 0x0C
    c.eax = R32(0x922EB4u);  // 0015FDE3 mov eax, [0x00922EB4]
    LoadSS(c, 0, R32(0x922EACu));  // 0015FDE8 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = c.esp;  // 0015FDF0 lea ecx, [esp]
    Push(c, c.ecx);  // 0015FDF3 push ecx
    W32(c.esp + 0x4u, c.eax);  // 0015FDF4 mov [esp+0x04], eax
    c.edx = c.esp + 0x8u;  // 0015FDF8 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0015FDFC push edx
    c.eax = c.esp + 0x10u;  // 0015FDFD lea eax, [esp+0x10]
    Push(c, c.eax);  // 0015FE01 push eax
    c.ecx = c.esp + 0x30u;  // 0015FE02 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0015FE06 push ecx
    c.edx = c.esp + 0x30u;  // 0015FE07 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0015FE0B push edx
    c.eax = c.esp + 0x30u;  // 0015FE0C lea eax, [esp+0x30]
    Push(c, c.eax);  // 0015FE10 push eax
    c.ecx = c.esp + 0x30u;  // 0015FE11 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0015FE15 push ecx
    c.edx = c.esp + 0x30u;  // 0015FE16 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0015FE1A push edx
    Push(c, c.ecx);  // 0015FE1B push ecx
    c.ecx = R32(c.esp + 0x34u);  // 0015FE1C mov ecx, [esp+0x34]
    c.eax = c.esp;  // 0015FE20 mov eax, esp
    Push(c, 0x15BDE0u);  // 0015FE22 push 0x15BDE0
    Push(c, 0x0u);  // 0015FE27 push 0x00
    Push(c, 0x0u);  // 0015FE29 push 0x00
    Push(c, 0x0u);  // 0015FE2B push 0x00
    Push(c, 0x0u);  // 0015FE2D push 0x00
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0015FE2F movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0015FE35 movss [esp+0x40], xmm0
    W32(c.eax, c.ecx);  // 0015FE3B mov [eax], ecx
    CallAt(c, 0x0017B0C0, 0x0015FE42);  // 0015FE3D call 0x0017B0C0
    c.esp = c.esp + 0x44u;  // 0015FE42 add esp, 0x44
    return Ret(c);  // 0015FE45 ret
}

// Mission_StartThread15BDE0_C (0015FE50): starts 0x15BDE0 as a thread (0x17B0C0) with the undefined int as its last argument
void Mission_StartThread15BDE0_C(X86Context& c) {
    Push(c, c.ecx);  // 0015FE50 push ecx
    c.eax = R32(0x922EB4u);  // 0015FE51 mov eax, [0x00922EB4]
    c.ecx = c.esp;  // 0015FE56 lea ecx, [esp]
    Push(c, c.ecx);  // 0015FE59 push ecx
    W32(c.esp + 0x4u, c.eax);  // 0015FE5A mov [esp+0x04], eax
    c.edx = c.esp + 0x28u;  // 0015FE5E lea edx, [esp+0x28]
    Push(c, c.edx);  // 0015FE62 push edx
    c.eax = c.esp + 0x28u;  // 0015FE63 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0015FE67 push eax
    c.ecx = c.esp + 0x28u;  // 0015FE68 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0015FE6C push ecx
    c.edx = c.esp + 0x28u;  // 0015FE6D lea edx, [esp+0x28]
    Push(c, c.edx);  // 0015FE71 push edx
    c.eax = c.esp + 0x28u;  // 0015FE72 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0015FE76 push eax
    c.ecx = c.esp + 0x28u;  // 0015FE77 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0015FE7B push ecx
    c.edx = c.esp + 0x28u;  // 0015FE7C lea edx, [esp+0x28]
    Push(c, c.edx);  // 0015FE80 push edx
    Push(c, c.ecx);  // 0015FE81 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 0015FE82 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 0015FE86 mov eax, esp
    Push(c, 0x15BDE0u);  // 0015FE88 push 0x15BDE0
    Push(c, 0x0u);  // 0015FE8D push 0x00
    Push(c, 0x0u);  // 0015FE8F push 0x00
    Push(c, 0x0u);  // 0015FE91 push 0x00
    Push(c, 0x0u);  // 0015FE93 push 0x00
    W32(c.eax, c.ecx);  // 0015FE95 mov [eax], ecx
    CallAt(c, 0x0017B0C0, 0x0015FE9C);  // 0015FE97 call 0x0017B0C0
    c.esp = c.esp + 0x3Cu;  // 0015FE9C add esp, 0x3C
    return Ret(c);  // 0015FE9F ret
}

// Mission_StartThread15BDE0_D (0015FEA0): starts 0x15BDE0 as a thread (0x17B0C0) with its arguments
void Mission_StartThread15BDE0_D(X86Context& c) {
    c.eax = c.esp + 0x24u;  // 0015FEA0 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0015FEA4 push eax
    c.ecx = c.esp + 0x24u;  // 0015FEA5 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0015FEA9 push ecx
    c.edx = c.esp + 0x24u;  // 0015FEAA lea edx, [esp+0x24]
    Push(c, c.edx);  // 0015FEAE push edx
    c.eax = c.esp + 0x24u;  // 0015FEAF lea eax, [esp+0x24]
    Push(c, c.eax);  // 0015FEB3 push eax
    c.ecx = c.esp + 0x24u;  // 0015FEB4 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0015FEB8 push ecx
    c.edx = c.esp + 0x24u;  // 0015FEB9 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0015FEBD push edx
    c.edx = R32(c.esp + 0x1Cu);  // 0015FEBE mov edx, [esp+0x1C]
    c.eax = c.esp + 0x24u;  // 0015FEC2 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0015FEC6 push eax
    c.ecx = c.esp + 0x24u;  // 0015FEC7 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0015FECB push ecx
    Push(c, c.ecx);  // 0015FECC push ecx
    c.eax = c.esp;  // 0015FECD mov eax, esp
    Push(c, 0x15BDE0u);  // 0015FECF push 0x15BDE0
    Push(c, 0x0u);  // 0015FED4 push 0x00
    Push(c, 0x0u);  // 0015FED6 push 0x00
    Push(c, 0x0u);  // 0015FED8 push 0x00
    Push(c, 0x0u);  // 0015FEDA push 0x00
    W32(c.eax, c.edx);  // 0015FEDC mov [eax], edx
    CallAt(c, 0x0017B0C0, 0x0015FEE3);  // 0015FEDE call 0x0017B0C0
    c.esp = c.esp + 0x38u;  // 0015FEE3 add esp, 0x38
    return Ret(c);  // 0015FEE6 ret
}

// Mission_LevelCheck438C482F_2 (0015FEF0): copies the level table at +0x57C and, when key 0x438C482F is missing (0x461120), calls 0x15D170 with the level values
void Mission_LevelCheck438C482F_2(X86Context& c) {
    c.esp = c.esp - 0x2Cu;  // 0015FEF0 sub esp, 0x2C
    c.eax = R32(0x922EE0u);  // 0015FEF3 mov eax, [0x00922EE0]
    c.eax = c.eax + 0x57Cu;  // 0015FEF8 add eax, 0x57C
    Push(c, c.eax);  // 0015FEFD push eax
    c.ecx = c.esp + 0x8u;  // 0015FEFE lea ecx, [esp+0x08]
    CallAt(c, 0x00460D40, 0x0015FF07);  // 0015FF02 call 0x00460D40
    c.ecx = c.esp + 0x4u;  // 0015FF07 lea ecx, [esp+0x04]
    CallAt(c, 0x0045EBE0, 0x0015FF10);  // 0015FF0B call 0x0045EBE0
    c.ecx = R32(0x922EE0u);  // 0015FF10 mov ecx, [0x00922EE0]
    c.eax = c.esp;  // 0015FF16 lea eax, [esp]
    Push(c, c.eax);  // 0015FF19 push eax
    c.ecx = c.ecx + 0x57Cu;  // 0015FF1A add ecx, 0x57C
    W32(c.esp + 0x4u, 0x438C482Fu);  // 0015FF20 mov dword ptr [esp+0x04], 0x438C482F
    CallAt(c, 0x00461120, 0x0015FF2D);  // 0015FF28 call 0x00461120
    if (R32(c.eax) == 0x0u) {  // 0015FF30 jnz 0x0015FF5A
        Push(c, c.ecx);  // 0015FF32 push ecx
        c.ecx = c.esp;  // 0015FF33 mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 0015FF35 mov [esp+0x04], esp
        Push(c, 0x922E90u);  // 0015FF39 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x0015FF43);  // 0015FF3E call 0x0011D5E0
        Push(c, c.ecx);  // 0015FF43 push ecx
        c.ecx = R32(0x922E84u);  // 0015FF44 mov ecx, [0x00922E84]
        c.eax = c.esp;  // 0015FF4A mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 0015FF4C mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 0015FF50 mov [eax], ecx
        CallAt(c, 0x0015D170, 0x0015FF57);  // 0015FF52 call 0x0015D170
        c.esp = c.esp + 0x8u;  // 0015FF57 add esp, 0x08
    }
    c.esp = c.esp + 0x2Cu;  // 0015FF5A add esp, 0x2C
    return Ret(c);  // 0015FF5D ret
}

}  // namespace decomp

DECOMP_FUNC(00140090) { decomp::ScrField_Slot_C4813666(ctx); }
DECOMP_FUNC(001417A0) { decomp::Mission_NamedEntSpawnSetLevelName(ctx); }
DECOMP_FUNC(00141840) { decomp::Mission_CallPickTeamParams2(ctx); }
DECOMP_FUNC(00142FF0) { decomp::Ent_SetHealth300StartLoop13A830(ctx); }
DECOMP_FUNC(00143430) { decomp::Ent_SetHealth300StartLoop13AAA0(ctx); }
DECOMP_FUNC(00145000) { decomp::Mission_StartThread13D650(ctx); }
DECOMP_FUNC(00145CD0) { decomp::Mission_Call13F190_TagGunhull(ctx); }
DECOMP_FUNC(00146420) { decomp::ScrField_Slot_677E856B(ctx); }
DECOMP_FUNC(001464C0) { decomp::ScrField_Slot_DECA7F50(ctx); }
DECOMP_FUNC(00146560) { decomp::ScrField_Slot_4F7C0A56(ctx); }
DECOMP_FUNC(00146600) { decomp::ScrField_Slot_C548BCB7(ctx); }
DECOMP_FUNC(001466A0) { decomp::ScrField_Slot_512D9463(ctx); }
DECOMP_FUNC(00146740) { decomp::ScrField_Slot_B89AEC99(ctx); }
DECOMP_FUNC(00146880) { decomp::ScrField_Slot_AEAE4E0B(ctx); }
DECOMP_FUNC(00146920) { decomp::ScrField_Slot_325B53(ctx); }
DECOMP_FUNC(00146A60) { decomp::ScrField_Slot_E337F297(ctx); }
DECOMP_FUNC(00146B00) { decomp::ScrField_Slot_4CED49F6(ctx); }
DECOMP_FUNC(00146BA0) { decomp::ScrField_Slot_EF260D98(ctx); }
DECOMP_FUNC(00146C40) { decomp::ScrField_Slot_E2A39A33(ctx); }
DECOMP_FUNC(00146CE0) { decomp::ScrField_Slot_E104FD5C(ctx); }
DECOMP_FUNC(00146D80) { decomp::ScrField_Slot_5C4CEB7(ctx); }
DECOMP_FUNC(00146E20) { decomp::ScrField_Slot_9ECCE58A(ctx); }
DECOMP_FUNC(00146EC0) { decomp::ScrField_Slot_2CD69A2A(ctx); }
DECOMP_FUNC(00146F60) { decomp::ScrField_Slot_B0996BDC(ctx); }
DECOMP_FUNC(00148C90) { decomp::Mission_CallPickTeamParams2_Undef(ctx); }
DECOMP_FUNC(00148CE0) { decomp::Mission_Call141890(ctx); }
DECOMP_FUNC(00149A80) { decomp::ScrField_SetHandle_E104FD5C(ctx); }
DECOMP_FUNC(0014A160) { decomp::ScrField_GetIndexedVec_AEAE4E0B(ctx); }
DECOMP_FUNC(0014EFC0) { decomp::Ent_SetHealthRandStart14D0A0(ctx); }
DECOMP_FUNC(001506D0) { decomp::Ent_SetHealthRandIfUndefStart14D0A0(ctx); }
DECOMP_FUNC(00150890) { decomp::Ent_SetHealthRandStart14D0A0_2(ctx); }
DECOMP_FUNC(00150B70) { decomp::Mission_NamedEntSetHandle_E104FD5C(ctx); }
DECOMP_FUNC(00150C10) { decomp::Mission_NamedEntCall149AB0(ctx); }
DECOMP_FUNC(00151200) { decomp::Ent_SetHealth2500Start14D0A0(ctx); }
DECOMP_FUNC(00151230) { decomp::Ent_SetHealthRandStart14D0A0_3(ctx); }
DECOMP_FUNC(00151270) { decomp::Tank_SetHealthBySkill(ctx); }
DECOMP_FUNC(00151C90) { decomp::Mission_Call14A2F0_DECA7F50(ctx); }
DECOMP_FUNC(001522A0) { decomp::Mission_StartThreads14A910(ctx); }
DECOMP_FUNC(00152310) { decomp::Mission_SpawnAndCount(ctx); }
DECOMP_FUNC(00152970) { decomp::Ent_SetHealthRandIfUndefStart14D0A0_2(ctx); }
DECOMP_FUNC(00154020) { decomp::Willyjeep_Init(ctx); }
DECOMP_FUNC(001552D0) { decomp::PanzerIV_Init(ctx); }
DECOMP_FUNC(00155500) { decomp::Halftrack_Init(ctx); }
DECOMP_FUNC(00156970) { decomp::Tank_InitThreads(ctx); }
DECOMP_FUNC(001569C0) { decomp::Mission_SetKeysCall151370(ctx); }
DECOMP_FUNC(00156A60) { decomp::Mission_SetKeyCall151370(ctx); }
DECOMP_FUNC(001578F0) { decomp::PanzerIV_Init2(ctx); }
DECOMP_FUNC(001579D0) { decomp::PanzerIV_Init3(ctx); }
DECOMP_FUNC(00157AB0) { decomp::Mission_Call1529C0(ctx); }
DECOMP_FUNC(00159CC0) { decomp::Mission_Call1529C0_Undef(ctx); }
DECOMP_FUNC(00159CF0) { decomp::Mission_Call1529C0_UndefArg(ctx); }
DECOMP_FUNC(00159D20) { decomp::Mission_Call157B40_Undef(ctx); }
DECOMP_FUNC(00159D30) { decomp::Mission_Call157B40(ctx); }
DECOMP_FUNC(00159D50) { decomp::Mission_Call157E60(ctx); }
DECOMP_FUNC(00159DE0) { decomp::Mission_Call1580A0_Undef(ctx); }
DECOMP_FUNC(00159E10) { decomp::Mission_Call1580A0(ctx); }
DECOMP_FUNC(0015AA50) { decomp::Mission_Call158AA0_Level(ctx); }
DECOMP_FUNC(0015AB50) { decomp::Mission_NamedEntCall1580A0(ctx); }
DECOMP_FUNC(0015ABE0) { decomp::Mission_NamedEntCall15AA80(ctx); }
DECOMP_FUNC(0015AC70) { decomp::Mission_NamedEntCall15AAE0(ctx); }
DECOMP_FUNC(0015AD00) { decomp::Mission_NamedEntCall1580A0_Undef(ctx); }
DECOMP_FUNC(0015BCF0) { decomp::Mission_CallLevelTable458(ctx); }
DECOMP_FUNC(0015D480) { decomp::Mission_OakAnimSetup(ctx); }
DECOMP_FUNC(0015E450) { decomp::Mission_LevelCheck438C482F(ctx); }
DECOMP_FUNC(0015FD60) { decomp::Mission_StartThread15BDE0_A(ctx); }
DECOMP_FUNC(0015FDE0) { decomp::Mission_StartThread15BDE0_B(ctx); }
DECOMP_FUNC(0015FE50) { decomp::Mission_StartThread15BDE0_C(ctx); }
DECOMP_FUNC(0015FEA0) { decomp::Mission_StartThread15BDE0_D(ctx); }
DECOMP_FUNC(0015FEF0) { decomp::Mission_LevelCheck438C482F_2(ctx); }
