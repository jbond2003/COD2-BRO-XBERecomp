// Agent 1, round 31: small functions from 0x12E160 to 0x13F550, the rest of the first missions' script classes: the
// script field accessors (defaults, tests, slot getters and a string setter, as in a1_r30.cpp), script array helpers
// (free, release, random pick, a call on each element) and small mission callbacks that find an entity by name or
// build script values and vectors for a callee.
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

// ScrField_Default_EF6522F9 (0012E160): adds key 0xEF6522F9 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_EF6522F9(X86Context& c) {
    Push(c, c.ecx);  // 0012E160 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012E161 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012E165 push esi
    Push(c, c.eax);  // 0012E166 push eax
    CallAt(c, 0x0011DB20, 0x0012E16C);  // 0012E167 call 0x0011DB20
    c.esi = c.eax;  // 0012E16C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012E16E add esp, 0x04
    if (c.esi == 0) {  // 0012E173 jnz 0x0012E17A
        c.esi = 0x922E94u;  // 0012E175 mov esi, 0x922E94
    }
    Push(c, 0xEF6522F9u);  // 0012E17A push 0xEF6522F9
    c.ecx = c.esi;  // 0012E17F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012E186);  // 0012E181 call 0x0011DB70
    if (c.eax == 0) {  // 0012E188 jnz 0x0012E19F
        c.ecx = c.esp + 0x4u;  // 0012E18A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012E18E push ecx
        Push(c, 0xEF6522F9u);  // 0012E18F push 0xEF6522F9
        c.ecx = c.esi;  // 0012E194 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012E196 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012E19F);  // 0012E19A call 0x00458E10
    }
    c.esi = Pop(c);  // 0012E19F pop esi
    c.ecx = Pop(c);  // 0012E1A0 pop ecx
    return Ret(c);  // 0012E1A1 ret
}

// ScrField_IsSet_EF6522F9 (0012E1B0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xEF6522F9 there holds a defined value
void ScrField_IsSet_EF6522F9(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012E1B0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012E1B1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012E1B5 push esi
    CallAt(c, R32(0x922214u), 0x0012E1BC);  // 0012E1B6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E1BC add esp, 0x04
    if (c.eax != 0) {  // 0012E1C1 jz 0x0012E1D0
        Push(c, c.esi);  // 0012E1C3 push esi
        CallAt(c, 0x0011DB20, 0x0012E1C9);  // 0012E1C4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012E1C9 add esp, 0x04
        if (c.eax != 0) goto loc_0012E1D9;  // 0012E1CE jnz 0x0012E1D9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012E1D0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012E1D4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012E1D7 pop esi
    return Ret(c);  // 0012E1D8 ret
loc_0012E1D9:
    Push(c, 0xEF6522F9u);  // 0012E1D9 push 0xEF6522F9
    c.ecx = c.eax;  // 0012E1DE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012E1E5);  // 0012E1E0 call 0x0011DB70
    if (c.eax != 0) {  // 0012E1E7 jz 0x0012E1ED
        c.eax = R32(c.eax);  // 0012E1E9 mov eax, [eax]
        goto loc_0012E1EF;  // 0012E1EB jmp 0x0012E1EF
    }
    c.eax = 0u;  // 0012E1ED xor eax, eax
loc_0012E1EF:
    Push(c, c.eax);  // 0012E1EF push eax
    CallAt(c, R32(0x922214u), 0x0012E1F6);  // 0012E1F0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E1F6 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012E1FB mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012E1FF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E202 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012E204 pop esi
    return Ret(c);  // 0012E205 ret
}

// ScrField_Slot_E86F599A (0012E210): the slot of key 0xE86F599A in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_E86F599A(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012E210 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012E214 push eax
    CallAt(c, 0x0011DB20, 0x0012E21A);  // 0012E215 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012E21A add esp, 0x04
    if (c.eax == 0) {  // 0012E21F jnz 0x0012E226
        c.eax = 0x922E94u;  // 0012E221 mov eax, 0x922E94
    }
    Push(c, 0xE86F599Au);  // 0012E226 push 0xE86F599A
    c.ecx = c.eax;  // 0012E22B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012E232);  // 0012E22D call 0x00458DA0
    return Ret(c);  // 0012E232 ret
}

// ScrField_IsSet_E86F599A (0012E240): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xE86F599A there holds a defined value
void ScrField_IsSet_E86F599A(X86Context& c) {
    Push(c, c.ecx);  // 0012E240 push ecx
    Push(c, c.esi);  // 0012E241 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012E242 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012E246 push esi
    CallAt(c, R32(0x922214u), 0x0012E24D);  // 0012E247 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E24D add esp, 0x04
    if (c.eax != 0) {  // 0012E252 jz 0x0012E261
        Push(c, c.esi);  // 0012E254 push esi
        CallAt(c, 0x0011DB20, 0x0012E25A);  // 0012E255 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012E25A add esp, 0x04
        if (c.eax != 0) goto loc_0012E26B;  // 0012E25F jnz 0x0012E26B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012E261 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012E265 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012E268 pop esi
    c.ecx = Pop(c);  // 0012E269 pop ecx
    return Ret(c);  // 0012E26A ret
loc_0012E26B:
    Push(c, 0xE86F599Au);  // 0012E26B push 0xE86F599A
    c.ecx = c.esp + 0x8u;  // 0012E270 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012E274 push ecx
    c.ecx = c.eax;  // 0012E275 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012E27C);  // 0012E277 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012E27C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012E27E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012E284 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012E287 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012E28B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012E292);  // 0012E28D call 0x0011D640
    c.eax = c.esi;  // 0012E292 mov eax, esi
    c.esi = Pop(c);  // 0012E294 pop esi
    c.ecx = Pop(c);  // 0012E295 pop ecx
    return Ret(c);  // 0012E296 ret
}

// ScrField_Default_18B0887B (0012E380): adds key 0x18B0887B to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_18B0887B(X86Context& c) {
    Push(c, c.ecx);  // 0012E380 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012E381 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012E385 push esi
    Push(c, c.eax);  // 0012E386 push eax
    CallAt(c, 0x0011DB20, 0x0012E38C);  // 0012E387 call 0x0011DB20
    c.esi = c.eax;  // 0012E38C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012E38E add esp, 0x04
    if (c.esi == 0) {  // 0012E393 jnz 0x0012E39A
        c.esi = 0x922E94u;  // 0012E395 mov esi, 0x922E94
    }
    Push(c, 0x18B0887Bu);  // 0012E39A push 0x18B0887B
    c.ecx = c.esi;  // 0012E39F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012E3A6);  // 0012E3A1 call 0x0011DB70
    if (c.eax == 0) {  // 0012E3A8 jnz 0x0012E3C5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012E3AA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012E3B0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012E3B4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012E3B8 push edx
        Push(c, 0x18B0887Bu);  // 0012E3B9 push 0x18B0887B
        c.ecx = c.esi;  // 0012E3BE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012E3C5);  // 0012E3C0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012E3C5 pop esi
    c.ecx = Pop(c);  // 0012E3C6 pop ecx
    return Ret(c);  // 0012E3C7 ret
}

// ScrField_IsSet_18B0887B (0012E3D0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x18B0887B there holds a defined value
void ScrField_IsSet_18B0887B(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012E3D0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012E3D1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012E3D5 push esi
    CallAt(c, R32(0x922214u), 0x0012E3DC);  // 0012E3D6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E3DC add esp, 0x04
    if (c.eax != 0) {  // 0012E3E1 jz 0x0012E3F0
        Push(c, c.esi);  // 0012E3E3 push esi
        CallAt(c, 0x0011DB20, 0x0012E3E9);  // 0012E3E4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012E3E9 add esp, 0x04
        if (c.eax != 0) goto loc_0012E3F9;  // 0012E3EE jnz 0x0012E3F9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012E3F0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012E3F4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012E3F7 pop esi
    return Ret(c);  // 0012E3F8 ret
loc_0012E3F9:
    Push(c, 0x18B0887Bu);  // 0012E3F9 push 0x18B0887B
    c.ecx = c.eax;  // 0012E3FE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012E405);  // 0012E400 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012E407 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012E40D jz 0x0012E41E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012E40F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012E413 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012E417 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E41A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012E41C pop esi
        return Ret(c);  // 0012E41D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012E41E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012E422 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012E426 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E429 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012E42B pop esi
    return Ret(c);  // 0012E42C ret
}

// ScrField_Default_2F66B4D8 (0012E430): adds key 0x2F66B4D8 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_2F66B4D8(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012E430 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012E434 push esi
    Push(c, c.eax);  // 0012E435 push eax
    CallAt(c, 0x0011DB20, 0x0012E43B);  // 0012E436 call 0x0011DB20
    c.esi = c.eax;  // 0012E43B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012E43D add esp, 0x04
    if (c.esi == 0) {  // 0012E442 jnz 0x0012E449
        c.esi = 0x922E94u;  // 0012E444 mov esi, 0x922E94
    }
    Push(c, 0x2F66B4D8u);  // 0012E449 push 0x2F66B4D8
    c.ecx = c.esi;  // 0012E44E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012E455);  // 0012E450 call 0x0011DB70
    if (c.eax == 0) {  // 0012E457 jnz 0x0012E46B
        c.eax = R32(0x922EC0u);  // 0012E459 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012E45E push eax
        Push(c, 0x2F66B4D8u);  // 0012E45F push 0x2F66B4D8
        c.ecx = c.esi;  // 0012E464 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012E46B);  // 0012E466 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012E46B pop esi
    return Ret(c);  // 0012E46C ret
}

// ScrField_IsSet_2F66B4D8 (0012E470): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x2F66B4D8 there holds a defined value
void ScrField_IsSet_2F66B4D8(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012E470 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012E471 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012E475 push esi
    CallAt(c, R32(0x922214u), 0x0012E47C);  // 0012E476 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E47C add esp, 0x04
    if (c.eax != 0) {  // 0012E481 jz 0x0012E490
        Push(c, c.esi);  // 0012E483 push esi
        CallAt(c, 0x0011DB20, 0x0012E489);  // 0012E484 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012E489 add esp, 0x04
        if (c.eax != 0) goto loc_0012E499;  // 0012E48E jnz 0x0012E499
    }
    c.eax = R32(c.esp + 0x8u);  // 0012E490 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012E494 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012E497 pop esi
    return Ret(c);  // 0012E498 ret
loc_0012E499:
    Push(c, 0x2F66B4D8u);  // 0012E499 push 0x2F66B4D8
    c.ecx = c.eax;  // 0012E49E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012E4A5);  // 0012E4A0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012E4A7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012E4AD jz 0x0012E4BE
        c.eax = R32(c.eax);  // 0012E4AF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012E4B3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012E4B7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E4BA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012E4BC pop esi
        return Ret(c);  // 0012E4BD ret
    }
    c.eax = c.ecx;  // 0012E4BE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012E4C2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012E4C6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E4C9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012E4CB pop esi
    return Ret(c);  // 0012E4CC ret
}

// ScrField_Default_C904BB71 (0012E4D0): adds key 0xC904BB71 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_C904BB71(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012E4D0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012E4D4 push esi
    Push(c, c.eax);  // 0012E4D5 push eax
    CallAt(c, 0x0011DB20, 0x0012E4DB);  // 0012E4D6 call 0x0011DB20
    c.esi = c.eax;  // 0012E4DB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012E4DD add esp, 0x04
    if (c.esi == 0) {  // 0012E4E2 jnz 0x0012E4E9
        c.esi = 0x922E94u;  // 0012E4E4 mov esi, 0x922E94
    }
    Push(c, 0xC904BB71u);  // 0012E4E9 push 0xC904BB71
    c.ecx = c.esi;  // 0012E4EE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012E4F5);  // 0012E4F0 call 0x0011DB70
    if (c.eax == 0) {  // 0012E4F7 jnz 0x0012E50B
        c.eax = R32(0x922EC0u);  // 0012E4F9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012E4FE push eax
        Push(c, 0xC904BB71u);  // 0012E4FF push 0xC904BB71
        c.ecx = c.esi;  // 0012E504 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012E50B);  // 0012E506 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012E50B pop esi
    return Ret(c);  // 0012E50C ret
}

// ScrField_Slot_D70ABFB1 (0012E570): the slot of key 0xD70ABFB1 in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_D70ABFB1(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012E570 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012E574 push eax
    CallAt(c, 0x0011DB20, 0x0012E57A);  // 0012E575 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012E57A add esp, 0x04
    if (c.eax == 0) {  // 0012E57F jnz 0x0012E586
        c.eax = 0x922E94u;  // 0012E581 mov eax, 0x922E94
    }
    Push(c, 0xD70ABFB1u);  // 0012E586 push 0xD70ABFB1
    c.ecx = c.eax;  // 0012E58B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012E592);  // 0012E58D call 0x00458DA0
    return Ret(c);  // 0012E592 ret
}

// ScrField_IsSet_D70ABFB1 (0012E5A0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xD70ABFB1 there holds a defined value
void ScrField_IsSet_D70ABFB1(X86Context& c) {
    Push(c, c.ecx);  // 0012E5A0 push ecx
    Push(c, c.esi);  // 0012E5A1 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012E5A2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012E5A6 push esi
    CallAt(c, R32(0x922214u), 0x0012E5AD);  // 0012E5A7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E5AD add esp, 0x04
    if (c.eax != 0) {  // 0012E5B2 jz 0x0012E5C1
        Push(c, c.esi);  // 0012E5B4 push esi
        CallAt(c, 0x0011DB20, 0x0012E5BA);  // 0012E5B5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012E5BA add esp, 0x04
        if (c.eax != 0) goto loc_0012E5CB;  // 0012E5BF jnz 0x0012E5CB
    }
    c.eax = R32(c.esp + 0xCu);  // 0012E5C1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012E5C5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012E5C8 pop esi
    c.ecx = Pop(c);  // 0012E5C9 pop ecx
    return Ret(c);  // 0012E5CA ret
loc_0012E5CB:
    Push(c, 0xD70ABFB1u);  // 0012E5CB push 0xD70ABFB1
    c.ecx = c.esp + 0x8u;  // 0012E5D0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012E5D4 push ecx
    c.ecx = c.eax;  // 0012E5D5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012E5DC);  // 0012E5D7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012E5DC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012E5DE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012E5E4 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012E5E7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012E5EB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012E5F2);  // 0012E5ED call 0x0011D640
    c.eax = c.esi;  // 0012E5F2 mov eax, esi
    c.esi = Pop(c);  // 0012E5F4 pop esi
    c.ecx = Pop(c);  // 0012E5F5 pop ecx
    return Ret(c);  // 0012E5F6 ret
}

// ScrField_Default_185CAC5B (0012E600): adds key 0x185CAC5B to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_185CAC5B(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012E600 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012E604 push esi
    Push(c, c.eax);  // 0012E605 push eax
    CallAt(c, 0x0011DB20, 0x0012E60B);  // 0012E606 call 0x0011DB20
    c.esi = c.eax;  // 0012E60B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012E60D add esp, 0x04
    if (c.esi == 0) {  // 0012E612 jnz 0x0012E619
        c.esi = 0x922E94u;  // 0012E614 mov esi, 0x922E94
    }
    Push(c, 0x185CAC5Bu);  // 0012E619 push 0x185CAC5B
    c.ecx = c.esi;  // 0012E61E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012E625);  // 0012E620 call 0x0011DB70
    if (c.eax == 0) {  // 0012E627 jnz 0x0012E63B
        c.eax = R32(0x922EC0u);  // 0012E629 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012E62E push eax
        Push(c, 0x185CAC5Bu);  // 0012E62F push 0x185CAC5B
        c.ecx = c.esi;  // 0012E634 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012E63B);  // 0012E636 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012E63B pop esi
    return Ret(c);  // 0012E63C ret
}

// ScrField_IsSet_185CAC5B (0012E640): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x185CAC5B there holds a defined value
void ScrField_IsSet_185CAC5B(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012E640 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012E641 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012E645 push esi
    CallAt(c, R32(0x922214u), 0x0012E64C);  // 0012E646 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E64C add esp, 0x04
    if (c.eax != 0) {  // 0012E651 jz 0x0012E660
        Push(c, c.esi);  // 0012E653 push esi
        CallAt(c, 0x0011DB20, 0x0012E659);  // 0012E654 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012E659 add esp, 0x04
        if (c.eax != 0) goto loc_0012E669;  // 0012E65E jnz 0x0012E669
    }
    c.eax = R32(c.esp + 0x8u);  // 0012E660 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012E664 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012E667 pop esi
    return Ret(c);  // 0012E668 ret
loc_0012E669:
    Push(c, 0x185CAC5Bu);  // 0012E669 push 0x185CAC5B
    c.ecx = c.eax;  // 0012E66E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012E675);  // 0012E670 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012E677 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012E67D jz 0x0012E68E
        c.eax = R32(c.eax);  // 0012E67F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012E683 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012E687 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E68A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012E68C pop esi
        return Ret(c);  // 0012E68D ret
    }
    c.eax = c.ecx;  // 0012E68E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012E692 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012E696 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E699 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012E69B pop esi
    return Ret(c);  // 0012E69C ret
}

// ScrField_Default_185DADCA (0012E6A0): adds key 0x185DADCA to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_185DADCA(X86Context& c) {
    Push(c, c.ecx);  // 0012E6A0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012E6A1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012E6A5 push esi
    Push(c, c.eax);  // 0012E6A6 push eax
    CallAt(c, 0x0011DB20, 0x0012E6AC);  // 0012E6A7 call 0x0011DB20
    c.esi = c.eax;  // 0012E6AC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012E6AE add esp, 0x04
    if (c.esi == 0) {  // 0012E6B3 jnz 0x0012E6BA
        c.esi = 0x922E94u;  // 0012E6B5 mov esi, 0x922E94
    }
    Push(c, 0x185DADCAu);  // 0012E6BA push 0x185DADCA
    c.ecx = c.esi;  // 0012E6BF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012E6C6);  // 0012E6C1 call 0x0011DB70
    if (c.eax == 0) {  // 0012E6C8 jnz 0x0012E6E5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012E6CA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012E6D0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012E6D4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012E6D8 push edx
        Push(c, 0x185DADCAu);  // 0012E6D9 push 0x185DADCA
        c.ecx = c.esi;  // 0012E6DE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012E6E5);  // 0012E6E0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012E6E5 pop esi
    c.ecx = Pop(c);  // 0012E6E6 pop ecx
    return Ret(c);  // 0012E6E7 ret
}

// ScrField_IsSet_185DADCA (0012E6F0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x185DADCA there holds a defined value
void ScrField_IsSet_185DADCA(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012E6F0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012E6F1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012E6F5 push esi
    CallAt(c, R32(0x922214u), 0x0012E6FC);  // 0012E6F6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E6FC add esp, 0x04
    if (c.eax != 0) {  // 0012E701 jz 0x0012E710
        Push(c, c.esi);  // 0012E703 push esi
        CallAt(c, 0x0011DB20, 0x0012E709);  // 0012E704 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012E709 add esp, 0x04
        if (c.eax != 0) goto loc_0012E719;  // 0012E70E jnz 0x0012E719
    }
    c.eax = R32(c.esp + 0x8u);  // 0012E710 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012E714 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012E717 pop esi
    return Ret(c);  // 0012E718 ret
loc_0012E719:
    Push(c, 0x185DADCAu);  // 0012E719 push 0x185DADCA
    c.ecx = c.eax;  // 0012E71E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012E725);  // 0012E720 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012E727 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012E72D jz 0x0012E73E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012E72F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012E733 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012E737 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E73A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012E73C pop esi
        return Ret(c);  // 0012E73D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012E73E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012E742 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012E746 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E749 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012E74B pop esi
    return Ret(c);  // 0012E74C ret
}

// ScrField_Default_6DCB7C56 (0012E750): adds key 0x6DCB7C56 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_6DCB7C56(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012E750 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012E754 push esi
    Push(c, c.eax);  // 0012E755 push eax
    CallAt(c, 0x0011DB20, 0x0012E75B);  // 0012E756 call 0x0011DB20
    c.esi = c.eax;  // 0012E75B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012E75D add esp, 0x04
    if (c.esi == 0) {  // 0012E762 jnz 0x0012E769
        c.esi = 0x922E94u;  // 0012E764 mov esi, 0x922E94
    }
    Push(c, 0x6DCB7C56u);  // 0012E769 push 0x6DCB7C56
    c.ecx = c.esi;  // 0012E76E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012E775);  // 0012E770 call 0x0011DB70
    if (c.eax == 0) {  // 0012E777 jnz 0x0012E786
        Push(c, c.eax);  // 0012E779 push eax
        Push(c, 0x6DCB7C56u);  // 0012E77A push 0x6DCB7C56
        c.ecx = c.esi;  // 0012E77F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012E786);  // 0012E781 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012E786 pop esi
    return Ret(c);  // 0012E787 ret
}

// ScrField_IsSet_6DCB7C56 (0012E790): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x6DCB7C56 there holds a defined value
void ScrField_IsSet_6DCB7C56(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012E790 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012E791 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012E795 push esi
    CallAt(c, R32(0x922214u), 0x0012E79C);  // 0012E796 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E79C add esp, 0x04
    if (c.eax != 0) {  // 0012E7A1 jz 0x0012E7B0
        Push(c, c.esi);  // 0012E7A3 push esi
        CallAt(c, 0x0011DB20, 0x0012E7A9);  // 0012E7A4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012E7A9 add esp, 0x04
        if (c.eax != 0) goto loc_0012E7B9;  // 0012E7AE jnz 0x0012E7B9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012E7B0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012E7B4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012E7B7 pop esi
    return Ret(c);  // 0012E7B8 ret
loc_0012E7B9:
    Push(c, 0x6DCB7C56u);  // 0012E7B9 push 0x6DCB7C56
    c.ecx = c.eax;  // 0012E7BE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012E7C5);  // 0012E7C0 call 0x0011DB70
    if (c.eax == 0) goto loc_0012E7E6;  // 0012E7C7 jz 0x0012E7E6
    c.eax = R32(c.eax);  // 0012E7C9 mov eax, [eax]
    if (c.eax == 0) goto loc_0012E7E6;  // 0012E7CD jz 0x0012E7E6
    if (c.eax == 0xFFFFFFFFu) goto loc_0012E7E6;  // 0012E7D2 jz 0x0012E7E6
    c.eax = 0x1u;  // 0012E7D4 mov eax, 0x01
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012E7DB mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012E7DF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E7E2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012E7E4 pop esi
    return Ret(c);  // 0012E7E5 ret
loc_0012E7E6:
    c.eax = 0u;  // 0012E7E6 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012E7EA mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012E7EE setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E7F1 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012E7F3 pop esi
    return Ret(c);  // 0012E7F4 ret
}

// ScrField_Default_2F31323B (0012E800): adds key 0x2F31323B to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_2F31323B(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012E800 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012E804 push esi
    Push(c, c.eax);  // 0012E805 push eax
    CallAt(c, 0x0011DB20, 0x0012E80B);  // 0012E806 call 0x0011DB20
    c.esi = c.eax;  // 0012E80B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012E80D add esp, 0x04
    if (c.esi == 0) {  // 0012E812 jnz 0x0012E819
        c.esi = 0x922E94u;  // 0012E814 mov esi, 0x922E94
    }
    Push(c, 0x2F31323Bu);  // 0012E819 push 0x2F31323B
    c.ecx = c.esi;  // 0012E81E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012E825);  // 0012E820 call 0x0011DB70
    if (c.eax == 0) {  // 0012E827 jnz 0x0012E836
        Push(c, c.eax);  // 0012E829 push eax
        Push(c, 0x2F31323Bu);  // 0012E82A push 0x2F31323B
        c.ecx = c.esi;  // 0012E82F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012E836);  // 0012E831 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012E836 pop esi
    return Ret(c);  // 0012E837 ret
}

// ScrField_Default_B330B301 (0012E840): adds key 0xB330B301 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_B330B301(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012E840 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012E844 push esi
    Push(c, c.eax);  // 0012E845 push eax
    CallAt(c, 0x0011DB20, 0x0012E84B);  // 0012E846 call 0x0011DB20
    c.esi = c.eax;  // 0012E84B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012E84D add esp, 0x04
    if (c.esi == 0) {  // 0012E852 jnz 0x0012E859
        c.esi = 0x922E94u;  // 0012E854 mov esi, 0x922E94
    }
    Push(c, 0xB330B301u);  // 0012E859 push 0xB330B301
    c.ecx = c.esi;  // 0012E85E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012E865);  // 0012E860 call 0x0011DB70
    if (c.eax == 0) {  // 0012E867 jnz 0x0012E87B
        c.eax = R32(0x922EC0u);  // 0012E869 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012E86E push eax
        Push(c, 0xB330B301u);  // 0012E86F push 0xB330B301
        c.ecx = c.esi;  // 0012E874 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012E87B);  // 0012E876 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012E87B pop esi
    return Ret(c);  // 0012E87C ret
}

// ScrField_IsSet_B330B301 (0012E880): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xB330B301 there holds a defined value
void ScrField_IsSet_B330B301(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012E880 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012E881 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012E885 push esi
    CallAt(c, R32(0x922214u), 0x0012E88C);  // 0012E886 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E88C add esp, 0x04
    if (c.eax != 0) {  // 0012E891 jz 0x0012E8A0
        Push(c, c.esi);  // 0012E893 push esi
        CallAt(c, 0x0011DB20, 0x0012E899);  // 0012E894 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012E899 add esp, 0x04
        if (c.eax != 0) goto loc_0012E8A9;  // 0012E89E jnz 0x0012E8A9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012E8A0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012E8A4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012E8A7 pop esi
    return Ret(c);  // 0012E8A8 ret
loc_0012E8A9:
    Push(c, 0xB330B301u);  // 0012E8A9 push 0xB330B301
    c.ecx = c.eax;  // 0012E8AE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012E8B5);  // 0012E8B0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012E8B7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012E8BD jz 0x0012E8CE
        c.eax = R32(c.eax);  // 0012E8BF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012E8C3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012E8C7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E8CA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012E8CC pop esi
        return Ret(c);  // 0012E8CD ret
    }
    c.eax = c.ecx;  // 0012E8CE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012E8D2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012E8D6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E8D9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012E8DB pop esi
    return Ret(c);  // 0012E8DC ret
}

// ScrField_Default_217D7784 (0012E8E0): adds key 0x217D7784 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_217D7784(X86Context& c) {
    Push(c, c.ecx);  // 0012E8E0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012E8E1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012E8E5 push esi
    Push(c, c.eax);  // 0012E8E6 push eax
    CallAt(c, 0x0011DB20, 0x0012E8EC);  // 0012E8E7 call 0x0011DB20
    c.esi = c.eax;  // 0012E8EC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012E8EE add esp, 0x04
    if (c.esi == 0) {  // 0012E8F3 jnz 0x0012E8FA
        c.esi = 0x922E94u;  // 0012E8F5 mov esi, 0x922E94
    }
    Push(c, 0x217D7784u);  // 0012E8FA push 0x217D7784
    c.ecx = c.esi;  // 0012E8FF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012E906);  // 0012E901 call 0x0011DB70
    if (c.eax == 0) {  // 0012E908 jnz 0x0012E925
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012E90A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012E910 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012E914 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012E918 push edx
        Push(c, 0x217D7784u);  // 0012E919 push 0x217D7784
        c.ecx = c.esi;  // 0012E91E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012E925);  // 0012E920 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012E925 pop esi
    c.ecx = Pop(c);  // 0012E926 pop ecx
    return Ret(c);  // 0012E927 ret
}

// ScrField_IsSet_217D7784 (0012E930): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x217D7784 there holds a defined value
void ScrField_IsSet_217D7784(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012E930 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012E931 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012E935 push esi
    CallAt(c, R32(0x922214u), 0x0012E93C);  // 0012E936 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E93C add esp, 0x04
    if (c.eax != 0) {  // 0012E941 jz 0x0012E950
        Push(c, c.esi);  // 0012E943 push esi
        CallAt(c, 0x0011DB20, 0x0012E949);  // 0012E944 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012E949 add esp, 0x04
        if (c.eax != 0) goto loc_0012E959;  // 0012E94E jnz 0x0012E959
    }
    c.eax = R32(c.esp + 0x8u);  // 0012E950 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012E954 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012E957 pop esi
    return Ret(c);  // 0012E958 ret
loc_0012E959:
    Push(c, 0x217D7784u);  // 0012E959 push 0x217D7784
    c.ecx = c.eax;  // 0012E95E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012E965);  // 0012E960 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012E967 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012E96D jz 0x0012E97E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012E96F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012E973 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012E977 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E97A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012E97C pop esi
        return Ret(c);  // 0012E97D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012E97E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012E982 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012E986 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E989 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012E98B pop esi
    return Ret(c);  // 0012E98C ret
}

// ScrField_Slot_DFE2186C (0012E990): the slot of key 0xDFE2186C in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_DFE2186C(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012E990 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012E994 push eax
    CallAt(c, 0x0011DB20, 0x0012E99A);  // 0012E995 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012E99A add esp, 0x04
    if (c.eax == 0) {  // 0012E99F jnz 0x0012E9A6
        c.eax = 0x922E94u;  // 0012E9A1 mov eax, 0x922E94
    }
    Push(c, 0xDFE2186Cu);  // 0012E9A6 push 0xDFE2186C
    c.ecx = c.eax;  // 0012E9AB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012E9B2);  // 0012E9AD call 0x00458DA0
    return Ret(c);  // 0012E9B2 ret
}

// ScrField_IsSet_DFE2186C (0012E9C0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xDFE2186C there holds a defined value
void ScrField_IsSet_DFE2186C(X86Context& c) {
    Push(c, c.ecx);  // 0012E9C0 push ecx
    Push(c, c.esi);  // 0012E9C1 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012E9C2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012E9C6 push esi
    CallAt(c, R32(0x922214u), 0x0012E9CD);  // 0012E9C7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E9CD add esp, 0x04
    if (c.eax != 0) {  // 0012E9D2 jz 0x0012E9E1
        Push(c, c.esi);  // 0012E9D4 push esi
        CallAt(c, 0x0011DB20, 0x0012E9DA);  // 0012E9D5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012E9DA add esp, 0x04
        if (c.eax != 0) goto loc_0012E9EB;  // 0012E9DF jnz 0x0012E9EB
    }
    c.eax = R32(c.esp + 0xCu);  // 0012E9E1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012E9E5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012E9E8 pop esi
    c.ecx = Pop(c);  // 0012E9E9 pop ecx
    return Ret(c);  // 0012E9EA ret
loc_0012E9EB:
    Push(c, 0xDFE2186Cu);  // 0012E9EB push 0xDFE2186C
    c.ecx = c.esp + 0x8u;  // 0012E9F0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012E9F4 push ecx
    c.ecx = c.eax;  // 0012E9F5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012E9FC);  // 0012E9F7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012E9FC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012E9FE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012EA04 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012EA07 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012EA0B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012EA12);  // 0012EA0D call 0x0011D640
    c.eax = c.esi;  // 0012EA12 mov eax, esi
    c.esi = Pop(c);  // 0012EA14 pop esi
    c.ecx = Pop(c);  // 0012EA15 pop ecx
    return Ret(c);  // 0012EA16 ret
}

// ScrField_Default_DA24DBE7 (0012EA20): adds key 0xDA24DBE7 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_DA24DBE7(X86Context& c) {
    Push(c, c.ecx);  // 0012EA20 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012EA21 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012EA25 push esi
    Push(c, c.eax);  // 0012EA26 push eax
    CallAt(c, 0x0011DB20, 0x0012EA2C);  // 0012EA27 call 0x0011DB20
    c.esi = c.eax;  // 0012EA2C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012EA2E add esp, 0x04
    if (c.esi == 0) {  // 0012EA33 jnz 0x0012EA3A
        c.esi = 0x922E94u;  // 0012EA35 mov esi, 0x922E94
    }
    Push(c, 0xDA24DBE7u);  // 0012EA3A push 0xDA24DBE7
    c.ecx = c.esi;  // 0012EA3F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012EA46);  // 0012EA41 call 0x0011DB70
    if (c.eax == 0) {  // 0012EA48 jnz 0x0012EA5F
        c.ecx = c.esp + 0x4u;  // 0012EA4A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012EA4E push ecx
        Push(c, 0xDA24DBE7u);  // 0012EA4F push 0xDA24DBE7
        c.ecx = c.esi;  // 0012EA54 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012EA56 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012EA5F);  // 0012EA5A call 0x00458E10
    }
    c.esi = Pop(c);  // 0012EA5F pop esi
    c.ecx = Pop(c);  // 0012EA60 pop ecx
    return Ret(c);  // 0012EA61 ret
}

// ScrField_IsSet_DA24DBE7 (0012EA70): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xDA24DBE7 there holds a defined value
void ScrField_IsSet_DA24DBE7(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012EA70 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012EA71 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012EA75 push esi
    CallAt(c, R32(0x922214u), 0x0012EA7C);  // 0012EA76 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012EA7C add esp, 0x04
    if (c.eax != 0) {  // 0012EA81 jz 0x0012EA90
        Push(c, c.esi);  // 0012EA83 push esi
        CallAt(c, 0x0011DB20, 0x0012EA89);  // 0012EA84 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012EA89 add esp, 0x04
        if (c.eax != 0) goto loc_0012EA99;  // 0012EA8E jnz 0x0012EA99
    }
    c.eax = R32(c.esp + 0x8u);  // 0012EA90 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012EA94 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012EA97 pop esi
    return Ret(c);  // 0012EA98 ret
loc_0012EA99:
    Push(c, 0xDA24DBE7u);  // 0012EA99 push 0xDA24DBE7
    c.ecx = c.eax;  // 0012EA9E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012EAA5);  // 0012EAA0 call 0x0011DB70
    if (c.eax != 0) {  // 0012EAA7 jz 0x0012EAAD
        c.eax = R32(c.eax);  // 0012EAA9 mov eax, [eax]
        goto loc_0012EAAF;  // 0012EAAB jmp 0x0012EAAF
    }
    c.eax = 0u;  // 0012EAAD xor eax, eax
loc_0012EAAF:
    Push(c, c.eax);  // 0012EAAF push eax
    CallAt(c, R32(0x922214u), 0x0012EAB6);  // 0012EAB0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012EAB6 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012EABB mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012EABF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012EAC2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012EAC4 pop esi
    return Ret(c);  // 0012EAC5 ret
}

// ScrField_Default_262B2A4B (0012EAD0): adds key 0x262B2A4B to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_262B2A4B(X86Context& c) {
    Push(c, c.ecx);  // 0012EAD0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012EAD1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012EAD5 push esi
    Push(c, c.eax);  // 0012EAD6 push eax
    CallAt(c, 0x0011DB20, 0x0012EADC);  // 0012EAD7 call 0x0011DB20
    c.esi = c.eax;  // 0012EADC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012EADE add esp, 0x04
    if (c.esi == 0) {  // 0012EAE3 jnz 0x0012EAEA
        c.esi = 0x922E94u;  // 0012EAE5 mov esi, 0x922E94
    }
    Push(c, 0x262B2A4Bu);  // 0012EAEA push 0x262B2A4B
    c.ecx = c.esi;  // 0012EAEF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012EAF6);  // 0012EAF1 call 0x0011DB70
    if (c.eax == 0) {  // 0012EAF8 jnz 0x0012EB15
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012EAFA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012EB00 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012EB04 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012EB08 push edx
        Push(c, 0x262B2A4Bu);  // 0012EB09 push 0x262B2A4B
        c.ecx = c.esi;  // 0012EB0E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012EB15);  // 0012EB10 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012EB15 pop esi
    c.ecx = Pop(c);  // 0012EB16 pop ecx
    return Ret(c);  // 0012EB17 ret
}

// ScrField_IsSet_262B2A4B (0012EB20): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x262B2A4B there holds a defined value
void ScrField_IsSet_262B2A4B(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012EB20 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012EB21 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012EB25 push esi
    CallAt(c, R32(0x922214u), 0x0012EB2C);  // 0012EB26 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012EB2C add esp, 0x04
    if (c.eax != 0) {  // 0012EB31 jz 0x0012EB40
        Push(c, c.esi);  // 0012EB33 push esi
        CallAt(c, 0x0011DB20, 0x0012EB39);  // 0012EB34 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012EB39 add esp, 0x04
        if (c.eax != 0) goto loc_0012EB49;  // 0012EB3E jnz 0x0012EB49
    }
    c.eax = R32(c.esp + 0x8u);  // 0012EB40 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012EB44 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012EB47 pop esi
    return Ret(c);  // 0012EB48 ret
loc_0012EB49:
    Push(c, 0x262B2A4Bu);  // 0012EB49 push 0x262B2A4B
    c.ecx = c.eax;  // 0012EB4E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012EB55);  // 0012EB50 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012EB57 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012EB5D jz 0x0012EB6E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012EB5F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012EB63 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012EB67 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012EB6A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012EB6C pop esi
        return Ret(c);  // 0012EB6D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012EB6E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012EB72 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012EB76 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012EB79 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012EB7B pop esi
    return Ret(c);  // 0012EB7C ret
}

// ScrField_Default_B2F8556F (0012EB80): adds key 0xB2F8556F to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_B2F8556F(X86Context& c) {
    Push(c, c.ecx);  // 0012EB80 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012EB81 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012EB85 push esi
    Push(c, c.eax);  // 0012EB86 push eax
    CallAt(c, 0x0011DB20, 0x0012EB8C);  // 0012EB87 call 0x0011DB20
    c.esi = c.eax;  // 0012EB8C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012EB8E add esp, 0x04
    if (c.esi == 0) {  // 0012EB93 jnz 0x0012EB9A
        c.esi = 0x922E94u;  // 0012EB95 mov esi, 0x922E94
    }
    Push(c, 0xB2F8556Fu);  // 0012EB9A push 0xB2F8556F
    c.ecx = c.esi;  // 0012EB9F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012EBA6);  // 0012EBA1 call 0x0011DB70
    if (c.eax == 0) {  // 0012EBA8 jnz 0x0012EBC5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012EBAA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012EBB0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012EBB4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012EBB8 push edx
        Push(c, 0xB2F8556Fu);  // 0012EBB9 push 0xB2F8556F
        c.ecx = c.esi;  // 0012EBBE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012EBC5);  // 0012EBC0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012EBC5 pop esi
    c.ecx = Pop(c);  // 0012EBC6 pop ecx
    return Ret(c);  // 0012EBC7 ret
}

// ScrField_Default_86550BE (0012EC70): adds key 0x86550BE to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_86550BE(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012EC70 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012EC74 push esi
    Push(c, c.eax);  // 0012EC75 push eax
    CallAt(c, 0x0011DB20, 0x0012EC7B);  // 0012EC76 call 0x0011DB20
    c.esi = c.eax;  // 0012EC7B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012EC7D add esp, 0x04
    if (c.esi == 0) {  // 0012EC82 jnz 0x0012EC89
        c.esi = 0x922E94u;  // 0012EC84 mov esi, 0x922E94
    }
    Push(c, 0x86550BEu);  // 0012EC89 push 0x86550BE
    c.ecx = c.esi;  // 0012EC8E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012EC95);  // 0012EC90 call 0x0011DB70
    if (c.eax == 0) {  // 0012EC97 jnz 0x0012ECAB
        c.eax = R32(0x922EC0u);  // 0012EC99 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012EC9E push eax
        Push(c, 0x86550BEu);  // 0012EC9F push 0x86550BE
        c.ecx = c.esi;  // 0012ECA4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012ECAB);  // 0012ECA6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012ECAB pop esi
    return Ret(c);  // 0012ECAC ret
}

// ScrField_IsSet_86550BE (0012ECB0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x86550BE there holds a defined value
void ScrField_IsSet_86550BE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012ECB0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012ECB1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012ECB5 push esi
    CallAt(c, R32(0x922214u), 0x0012ECBC);  // 0012ECB6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012ECBC add esp, 0x04
    if (c.eax != 0) {  // 0012ECC1 jz 0x0012ECD0
        Push(c, c.esi);  // 0012ECC3 push esi
        CallAt(c, 0x0011DB20, 0x0012ECC9);  // 0012ECC4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012ECC9 add esp, 0x04
        if (c.eax != 0) goto loc_0012ECD9;  // 0012ECCE jnz 0x0012ECD9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012ECD0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012ECD4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012ECD7 pop esi
    return Ret(c);  // 0012ECD8 ret
loc_0012ECD9:
    Push(c, 0x86550BEu);  // 0012ECD9 push 0x86550BE
    c.ecx = c.eax;  // 0012ECDE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012ECE5);  // 0012ECE0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012ECE7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012ECED jz 0x0012ECFE
        c.eax = R32(c.eax);  // 0012ECEF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012ECF3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012ECF7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012ECFA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012ECFC pop esi
        return Ret(c);  // 0012ECFD ret
    }
    c.eax = c.ecx;  // 0012ECFE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012ED02 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012ED06 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012ED09 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012ED0B pop esi
    return Ret(c);  // 0012ED0C ret
}

// ScrField_Default_EEAD8089 (0012ED10): adds key 0xEEAD8089 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_EEAD8089(X86Context& c) {
    Push(c, c.ecx);  // 0012ED10 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012ED11 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012ED15 push esi
    Push(c, c.eax);  // 0012ED16 push eax
    CallAt(c, 0x0011DB20, 0x0012ED1C);  // 0012ED17 call 0x0011DB20
    c.esi = c.eax;  // 0012ED1C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012ED1E add esp, 0x04
    if (c.esi == 0) {  // 0012ED23 jnz 0x0012ED2A
        c.esi = 0x922E94u;  // 0012ED25 mov esi, 0x922E94
    }
    Push(c, 0xEEAD8089u);  // 0012ED2A push 0xEEAD8089
    c.ecx = c.esi;  // 0012ED2F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012ED36);  // 0012ED31 call 0x0011DB70
    if (c.eax == 0) {  // 0012ED38 jnz 0x0012ED4F
        c.ecx = c.esp + 0x4u;  // 0012ED3A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012ED3E push ecx
        Push(c, 0xEEAD8089u);  // 0012ED3F push 0xEEAD8089
        c.ecx = c.esi;  // 0012ED44 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012ED46 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012ED4F);  // 0012ED4A call 0x00458E10
    }
    c.esi = Pop(c);  // 0012ED4F pop esi
    c.ecx = Pop(c);  // 0012ED50 pop ecx
    return Ret(c);  // 0012ED51 ret
}

// ScrField_IsSet_EEAD8089 (0012ED60): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xEEAD8089 there holds a defined value
void ScrField_IsSet_EEAD8089(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012ED60 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012ED61 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012ED65 push esi
    CallAt(c, R32(0x922214u), 0x0012ED6C);  // 0012ED66 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012ED6C add esp, 0x04
    if (c.eax != 0) {  // 0012ED71 jz 0x0012ED80
        Push(c, c.esi);  // 0012ED73 push esi
        CallAt(c, 0x0011DB20, 0x0012ED79);  // 0012ED74 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012ED79 add esp, 0x04
        if (c.eax != 0) goto loc_0012ED89;  // 0012ED7E jnz 0x0012ED89
    }
    c.eax = R32(c.esp + 0x8u);  // 0012ED80 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012ED84 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012ED87 pop esi
    return Ret(c);  // 0012ED88 ret
loc_0012ED89:
    Push(c, 0xEEAD8089u);  // 0012ED89 push 0xEEAD8089
    c.ecx = c.eax;  // 0012ED8E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012ED95);  // 0012ED90 call 0x0011DB70
    if (c.eax != 0) {  // 0012ED97 jz 0x0012ED9D
        c.eax = R32(c.eax);  // 0012ED99 mov eax, [eax]
        goto loc_0012ED9F;  // 0012ED9B jmp 0x0012ED9F
    }
    c.eax = 0u;  // 0012ED9D xor eax, eax
loc_0012ED9F:
    Push(c, c.eax);  // 0012ED9F push eax
    CallAt(c, R32(0x922214u), 0x0012EDA6);  // 0012EDA0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012EDA6 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012EDAB mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012EDAF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012EDB2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012EDB4 pop esi
    return Ret(c);  // 0012EDB5 ret
}

// ScrField_Default_28667A5B (0012EDC0): adds key 0x28667A5B to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_28667A5B(X86Context& c) {
    Push(c, c.ecx);  // 0012EDC0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012EDC1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012EDC5 push esi
    Push(c, c.eax);  // 0012EDC6 push eax
    CallAt(c, 0x0011DB20, 0x0012EDCC);  // 0012EDC7 call 0x0011DB20
    c.esi = c.eax;  // 0012EDCC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012EDCE add esp, 0x04
    if (c.esi == 0) {  // 0012EDD3 jnz 0x0012EDDA
        c.esi = 0x922E94u;  // 0012EDD5 mov esi, 0x922E94
    }
    Push(c, 0x28667A5Bu);  // 0012EDDA push 0x28667A5B
    c.ecx = c.esi;  // 0012EDDF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012EDE6);  // 0012EDE1 call 0x0011DB70
    if (c.eax == 0) {  // 0012EDE8 jnz 0x0012EDFF
        c.ecx = c.esp + 0x4u;  // 0012EDEA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012EDEE push ecx
        Push(c, 0x28667A5Bu);  // 0012EDEF push 0x28667A5B
        c.ecx = c.esi;  // 0012EDF4 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012EDF6 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012EDFF);  // 0012EDFA call 0x00458E10
    }
    c.esi = Pop(c);  // 0012EDFF pop esi
    c.ecx = Pop(c);  // 0012EE00 pop ecx
    return Ret(c);  // 0012EE01 ret
}

// ScrField_IsSet_28667A5B (0012EE10): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x28667A5B there holds a defined value
void ScrField_IsSet_28667A5B(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012EE10 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012EE11 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012EE15 push esi
    CallAt(c, R32(0x922214u), 0x0012EE1C);  // 0012EE16 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012EE1C add esp, 0x04
    if (c.eax != 0) {  // 0012EE21 jz 0x0012EE30
        Push(c, c.esi);  // 0012EE23 push esi
        CallAt(c, 0x0011DB20, 0x0012EE29);  // 0012EE24 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012EE29 add esp, 0x04
        if (c.eax != 0) goto loc_0012EE39;  // 0012EE2E jnz 0x0012EE39
    }
    c.eax = R32(c.esp + 0x8u);  // 0012EE30 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012EE34 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012EE37 pop esi
    return Ret(c);  // 0012EE38 ret
loc_0012EE39:
    Push(c, 0x28667A5Bu);  // 0012EE39 push 0x28667A5B
    c.ecx = c.eax;  // 0012EE3E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012EE45);  // 0012EE40 call 0x0011DB70
    if (c.eax != 0) {  // 0012EE47 jz 0x0012EE4D
        c.eax = R32(c.eax);  // 0012EE49 mov eax, [eax]
        goto loc_0012EE4F;  // 0012EE4B jmp 0x0012EE4F
    }
    c.eax = 0u;  // 0012EE4D xor eax, eax
loc_0012EE4F:
    Push(c, c.eax);  // 0012EE4F push eax
    CallAt(c, R32(0x922214u), 0x0012EE56);  // 0012EE50 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012EE56 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012EE5B mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012EE5F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012EE62 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012EE64 pop esi
    return Ret(c);  // 0012EE65 ret
}

// ScrField_Default_CD84C908 (0012EE70): adds key 0xCD84C908 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_CD84C908(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012EE70 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012EE74 push esi
    Push(c, c.eax);  // 0012EE75 push eax
    CallAt(c, 0x0011DB20, 0x0012EE7B);  // 0012EE76 call 0x0011DB20
    c.esi = c.eax;  // 0012EE7B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012EE7D add esp, 0x04
    if (c.esi == 0) {  // 0012EE82 jnz 0x0012EE89
        c.esi = 0x922E94u;  // 0012EE84 mov esi, 0x922E94
    }
    Push(c, 0xCD84C908u);  // 0012EE89 push 0xCD84C908
    c.ecx = c.esi;  // 0012EE8E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012EE95);  // 0012EE90 call 0x0011DB70
    if (c.eax == 0) {  // 0012EE97 jnz 0x0012EEAB
        c.eax = R32(0x922EC0u);  // 0012EE99 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012EE9E push eax
        Push(c, 0xCD84C908u);  // 0012EE9F push 0xCD84C908
        c.ecx = c.esi;  // 0012EEA4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012EEAB);  // 0012EEA6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012EEAB pop esi
    return Ret(c);  // 0012EEAC ret
}

// ScrField_IsSet_CD84C908 (0012EEB0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xCD84C908 there holds a defined value
void ScrField_IsSet_CD84C908(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012EEB0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012EEB1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012EEB5 push esi
    CallAt(c, R32(0x922214u), 0x0012EEBC);  // 0012EEB6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012EEBC add esp, 0x04
    if (c.eax != 0) {  // 0012EEC1 jz 0x0012EED0
        Push(c, c.esi);  // 0012EEC3 push esi
        CallAt(c, 0x0011DB20, 0x0012EEC9);  // 0012EEC4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012EEC9 add esp, 0x04
        if (c.eax != 0) goto loc_0012EED9;  // 0012EECE jnz 0x0012EED9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012EED0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012EED4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012EED7 pop esi
    return Ret(c);  // 0012EED8 ret
loc_0012EED9:
    Push(c, 0xCD84C908u);  // 0012EED9 push 0xCD84C908
    c.ecx = c.eax;  // 0012EEDE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012EEE5);  // 0012EEE0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012EEE7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012EEED jz 0x0012EEFE
        c.eax = R32(c.eax);  // 0012EEEF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012EEF3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012EEF7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012EEFA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012EEFC pop esi
        return Ret(c);  // 0012EEFD ret
    }
    c.eax = c.ecx;  // 0012EEFE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012EF02 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012EF06 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012EF09 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012EF0B pop esi
    return Ret(c);  // 0012EF0C ret
}

// ScrField_Default_E29137E5 (0012EF10): adds key 0xE29137E5 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_E29137E5(X86Context& c) {
    Push(c, c.ecx);  // 0012EF10 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012EF11 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012EF15 push esi
    Push(c, c.eax);  // 0012EF16 push eax
    CallAt(c, 0x0011DB20, 0x0012EF1C);  // 0012EF17 call 0x0011DB20
    c.esi = c.eax;  // 0012EF1C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012EF1E add esp, 0x04
    if (c.esi == 0) {  // 0012EF23 jnz 0x0012EF2A
        c.esi = 0x922E94u;  // 0012EF25 mov esi, 0x922E94
    }
    Push(c, 0xE29137E5u);  // 0012EF2A push 0xE29137E5
    c.ecx = c.esi;  // 0012EF2F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012EF36);  // 0012EF31 call 0x0011DB70
    if (c.eax == 0) {  // 0012EF38 jnz 0x0012EF55
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012EF3A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012EF40 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012EF44 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012EF48 push edx
        Push(c, 0xE29137E5u);  // 0012EF49 push 0xE29137E5
        c.ecx = c.esi;  // 0012EF4E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012EF55);  // 0012EF50 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012EF55 pop esi
    c.ecx = Pop(c);  // 0012EF56 pop ecx
    return Ret(c);  // 0012EF57 ret
}

// ScrField_IsSet_E29137E5 (0012EF60): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xE29137E5 there holds a defined value
void ScrField_IsSet_E29137E5(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012EF60 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012EF61 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012EF65 push esi
    CallAt(c, R32(0x922214u), 0x0012EF6C);  // 0012EF66 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012EF6C add esp, 0x04
    if (c.eax != 0) {  // 0012EF71 jz 0x0012EF80
        Push(c, c.esi);  // 0012EF73 push esi
        CallAt(c, 0x0011DB20, 0x0012EF79);  // 0012EF74 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012EF79 add esp, 0x04
        if (c.eax != 0) goto loc_0012EF89;  // 0012EF7E jnz 0x0012EF89
    }
    c.eax = R32(c.esp + 0x8u);  // 0012EF80 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012EF84 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012EF87 pop esi
    return Ret(c);  // 0012EF88 ret
loc_0012EF89:
    Push(c, 0xE29137E5u);  // 0012EF89 push 0xE29137E5
    c.ecx = c.eax;  // 0012EF8E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012EF95);  // 0012EF90 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012EF97 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012EF9D jz 0x0012EFAE
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012EF9F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012EFA3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012EFA7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012EFAA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012EFAC pop esi
        return Ret(c);  // 0012EFAD ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012EFAE mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012EFB2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012EFB6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012EFB9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012EFBB pop esi
    return Ret(c);  // 0012EFBC ret
}

// ScrField_Default_75C85F71 (0012EFC0): adds key 0x75C85F71 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_75C85F71(X86Context& c) {
    Push(c, c.ecx);  // 0012EFC0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012EFC1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012EFC5 push esi
    Push(c, c.eax);  // 0012EFC6 push eax
    CallAt(c, 0x0011DB20, 0x0012EFCC);  // 0012EFC7 call 0x0011DB20
    c.esi = c.eax;  // 0012EFCC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012EFCE add esp, 0x04
    if (c.esi == 0) {  // 0012EFD3 jnz 0x0012EFDA
        c.esi = 0x922E94u;  // 0012EFD5 mov esi, 0x922E94
    }
    Push(c, 0x75C85F71u);  // 0012EFDA push 0x75C85F71
    c.ecx = c.esi;  // 0012EFDF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012EFE6);  // 0012EFE1 call 0x0011DB70
    if (c.eax == 0) {  // 0012EFE8 jnz 0x0012F005
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012EFEA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012EFF0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012EFF4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012EFF8 push edx
        Push(c, 0x75C85F71u);  // 0012EFF9 push 0x75C85F71
        c.ecx = c.esi;  // 0012EFFE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012F005);  // 0012F000 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012F005 pop esi
    c.ecx = Pop(c);  // 0012F006 pop ecx
    return Ret(c);  // 0012F007 ret
}

// ScrField_IsSet_75C85F71 (0012F010): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x75C85F71 there holds a defined value
void ScrField_IsSet_75C85F71(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012F010 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012F011 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012F015 push esi
    CallAt(c, R32(0x922214u), 0x0012F01C);  // 0012F016 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012F01C add esp, 0x04
    if (c.eax != 0) {  // 0012F021 jz 0x0012F030
        Push(c, c.esi);  // 0012F023 push esi
        CallAt(c, 0x0011DB20, 0x0012F029);  // 0012F024 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012F029 add esp, 0x04
        if (c.eax != 0) goto loc_0012F039;  // 0012F02E jnz 0x0012F039
    }
    c.eax = R32(c.esp + 0x8u);  // 0012F030 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012F034 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012F037 pop esi
    return Ret(c);  // 0012F038 ret
loc_0012F039:
    Push(c, 0x75C85F71u);  // 0012F039 push 0x75C85F71
    c.ecx = c.eax;  // 0012F03E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012F045);  // 0012F040 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012F047 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012F04D jz 0x0012F05E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012F04F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012F053 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012F057 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012F05A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012F05C pop esi
        return Ret(c);  // 0012F05D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012F05E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012F062 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012F066 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012F069 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012F06B pop esi
    return Ret(c);  // 0012F06C ret
}

// ScrField_Default_C54B0523 (0012F070): adds key 0xC54B0523 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_C54B0523(X86Context& c) {
    Push(c, c.ecx);  // 0012F070 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012F071 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012F075 push esi
    Push(c, c.eax);  // 0012F076 push eax
    CallAt(c, 0x0011DB20, 0x0012F07C);  // 0012F077 call 0x0011DB20
    c.esi = c.eax;  // 0012F07C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012F07E add esp, 0x04
    if (c.esi == 0) {  // 0012F083 jnz 0x0012F08A
        c.esi = 0x922E94u;  // 0012F085 mov esi, 0x922E94
    }
    Push(c, 0xC54B0523u);  // 0012F08A push 0xC54B0523
    c.ecx = c.esi;  // 0012F08F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012F096);  // 0012F091 call 0x0011DB70
    if (c.eax == 0) {  // 0012F098 jnz 0x0012F0B5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012F09A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012F0A0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012F0A4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012F0A8 push edx
        Push(c, 0xC54B0523u);  // 0012F0A9 push 0xC54B0523
        c.ecx = c.esi;  // 0012F0AE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012F0B5);  // 0012F0B0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012F0B5 pop esi
    c.ecx = Pop(c);  // 0012F0B6 pop ecx
    return Ret(c);  // 0012F0B7 ret
}

// ScrField_IsSet_C54B0523 (0012F0C0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xC54B0523 there holds a defined value
void ScrField_IsSet_C54B0523(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012F0C0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012F0C1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012F0C5 push esi
    CallAt(c, R32(0x922214u), 0x0012F0CC);  // 0012F0C6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012F0CC add esp, 0x04
    if (c.eax != 0) {  // 0012F0D1 jz 0x0012F0E0
        Push(c, c.esi);  // 0012F0D3 push esi
        CallAt(c, 0x0011DB20, 0x0012F0D9);  // 0012F0D4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012F0D9 add esp, 0x04
        if (c.eax != 0) goto loc_0012F0E9;  // 0012F0DE jnz 0x0012F0E9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012F0E0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012F0E4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012F0E7 pop esi
    return Ret(c);  // 0012F0E8 ret
loc_0012F0E9:
    Push(c, 0xC54B0523u);  // 0012F0E9 push 0xC54B0523
    c.ecx = c.eax;  // 0012F0EE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012F0F5);  // 0012F0F0 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012F0F7 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012F0FD jz 0x0012F10E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012F0FF mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012F103 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012F107 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012F10A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012F10C pop esi
        return Ret(c);  // 0012F10D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012F10E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012F112 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012F116 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012F119 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012F11B pop esi
    return Ret(c);  // 0012F11C ret
}

// ScrField_Default_A8CE4655 (0012F120): adds key 0xA8CE4655 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_A8CE4655(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012F120 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012F124 push esi
    Push(c, c.eax);  // 0012F125 push eax
    CallAt(c, 0x0011DB20, 0x0012F12B);  // 0012F126 call 0x0011DB20
    c.esi = c.eax;  // 0012F12B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012F12D add esp, 0x04
    if (c.esi == 0) {  // 0012F132 jnz 0x0012F139
        c.esi = 0x922E94u;  // 0012F134 mov esi, 0x922E94
    }
    Push(c, 0xA8CE4655u);  // 0012F139 push 0xA8CE4655
    c.ecx = c.esi;  // 0012F13E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012F145);  // 0012F140 call 0x0011DB70
    if (c.eax == 0) {  // 0012F147 jnz 0x0012F15B
        c.eax = R32(0x922EC0u);  // 0012F149 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012F14E push eax
        Push(c, 0xA8CE4655u);  // 0012F14F push 0xA8CE4655
        c.ecx = c.esi;  // 0012F154 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012F15B);  // 0012F156 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012F15B pop esi
    return Ret(c);  // 0012F15C ret
}

// ScrField_IsSet_A8CE4655 (0012F160): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xA8CE4655 there holds a defined value
void ScrField_IsSet_A8CE4655(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012F160 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012F161 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012F165 push esi
    CallAt(c, R32(0x922214u), 0x0012F16C);  // 0012F166 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012F16C add esp, 0x04
    if (c.eax != 0) {  // 0012F171 jz 0x0012F180
        Push(c, c.esi);  // 0012F173 push esi
        CallAt(c, 0x0011DB20, 0x0012F179);  // 0012F174 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012F179 add esp, 0x04
        if (c.eax != 0) goto loc_0012F189;  // 0012F17E jnz 0x0012F189
    }
    c.eax = R32(c.esp + 0x8u);  // 0012F180 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012F184 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012F187 pop esi
    return Ret(c);  // 0012F188 ret
loc_0012F189:
    Push(c, 0xA8CE4655u);  // 0012F189 push 0xA8CE4655
    c.ecx = c.eax;  // 0012F18E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012F195);  // 0012F190 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012F197 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012F19D jz 0x0012F1AE
        c.eax = R32(c.eax);  // 0012F19F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012F1A3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012F1A7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012F1AA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012F1AC pop esi
        return Ret(c);  // 0012F1AD ret
    }
    c.eax = c.ecx;  // 0012F1AE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012F1B2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012F1B6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012F1B9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012F1BB pop esi
    return Ret(c);  // 0012F1BC ret
}

// ScrField_Default_4225D5C5_12F1C0 (0012F1C0): adds key 0x4225D5C5 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_4225D5C5_12F1C0(X86Context& c) {
    Push(c, c.esi);  // 0012F1C0 push esi
    Push(c, c.edi);  // 0012F1C1 push edi
    c.edi = R32(c.esp + 0xCu);  // 0012F1C2 mov edi, [esp+0x0C]
    Push(c, c.ecx);  // 0012F1C6 push ecx
    c.eax = c.esp;  // 0012F1C7 mov eax, esp
    W32(c.eax, c.edi);  // 0012F1C9 mov [eax], edi
    c.eax = c.esp + 0x10u;  // 0012F1CB lea eax, [esp+0x10]
    Push(c, c.eax);  // 0012F1CF push eax
    CallAt(c, 0x0012AC60, 0x0012F1D5);  // 0012F1D0 call 0x0012AC60
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012F1D5 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0012F1D7 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0012F1DC jz 0x0012F23F
        Push(c, c.edi);  // 0012F1DE push edi
        CallAt(c, 0x0011DB20, 0x0012F1E4);  // 0012F1DF call 0x0011DB20
        c.esi = c.eax;  // 0012F1E4 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0012F1E6 add esp, 0x04
        if (c.esi == 0) {  // 0012F1EB jnz 0x0012F1F2
            c.esi = 0x922E94u;  // 0012F1ED mov esi, 0x922E94
        }
        Push(c, 0x4225D5C5u);  // 0012F1F2 push 0x4225D5C5
        c.ecx = c.esi;  // 0012F1F7 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0012F1FE);  // 0012F1F9 call 0x0011DB70
        if (c.eax == 0) {  // 0012F200 jnz 0x0012F217
            c.ecx = c.esp + 0xCu;  // 0012F202 lea ecx, [esp+0x0C]
            Push(c, c.ecx);  // 0012F206 push ecx
            Push(c, 0x4225D5C5u);  // 0012F207 push 0x4225D5C5
            c.ecx = c.esi;  // 0012F20C mov ecx, esi
            W32(c.esp + 0x14u, c.eax);  // 0012F20E mov [esp+0x14], eax
            CallAt(c, 0x00458E10, 0x0012F217);  // 0012F212 call 0x00458E10
        }
        c.eax = R32(c.eax);  // 0012F217 mov eax, [eax]
        Push(c, c.eax);  // 0012F219 push eax
        CallAt(c, R32(0x922540u), 0x0012F220);  // 0012F21A call [0x00922540]
        Push(c, 0x1u);  // 0012F220 push 0x01
        Push(c, c.edi);  // 0012F222 push edi
        CallAt(c, R32(0x922D94u), 0x0012F229);  // 0012F223 call [0x00922D94]
        c.esp = c.esp + 0xCu;  // 0012F229 add esp, 0x0C
        c.eax = 0x3798B4u;  // 0012F22C mov eax, 0x3798B4
        Push(c, c.eax);  // 0012F231 push eax
        Push(c, c.ecx);  // 0012F232 push ecx
        c.eax = c.esp;  // 0012F233 mov eax, esp
        W32(c.eax, c.edi);  // 0012F235 mov [eax], edi
        CallAt(c, 0x001AD3F0, 0x0012F23C);  // 0012F237 call 0x001AD3F0
        c.esp = c.esp + 0x8u;  // 0012F23C add esp, 0x08
    }
    c.edi = Pop(c);  // 0012F23F pop edi
    c.esi = Pop(c);  // 0012F240 pop esi
    return Ret(c);  // 0012F241 ret
}

// ScrField_Default_4225D5C5_12F250 (0012F250): adds key 0x4225D5C5 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_4225D5C5_12F250(X86Context& c) {
    Push(c, c.esi);  // 0012F250 push esi
    Push(c, c.edi);  // 0012F251 push edi
    c.edi = R32(c.esp + 0xCu);  // 0012F252 mov edi, [esp+0x0C]
    Push(c, c.ecx);  // 0012F256 push ecx
    c.eax = c.esp;  // 0012F257 mov eax, esp
    W32(c.eax, c.edi);  // 0012F259 mov [eax], edi
    c.eax = c.esp + 0x10u;  // 0012F25B lea eax, [esp+0x10]
    Push(c, c.eax);  // 0012F25F push eax
    CallAt(c, 0x0012AC60, 0x0012F265);  // 0012F260 call 0x0012AC60
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012F265 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0012F267 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0012F26C jz 0x0012F2CF
        Push(c, c.edi);  // 0012F26E push edi
        CallAt(c, 0x0011DB20, 0x0012F274);  // 0012F26F call 0x0011DB20
        c.esi = c.eax;  // 0012F274 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0012F276 add esp, 0x04
        if (c.esi == 0) {  // 0012F27B jnz 0x0012F282
            c.esi = 0x922E94u;  // 0012F27D mov esi, 0x922E94
        }
        Push(c, 0x4225D5C5u);  // 0012F282 push 0x4225D5C5
        c.ecx = c.esi;  // 0012F287 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0012F28E);  // 0012F289 call 0x0011DB70
        if (c.eax == 0) {  // 0012F290 jnz 0x0012F2A7
            c.ecx = c.esp + 0xCu;  // 0012F292 lea ecx, [esp+0x0C]
            Push(c, c.ecx);  // 0012F296 push ecx
            Push(c, 0x4225D5C5u);  // 0012F297 push 0x4225D5C5
            c.ecx = c.esi;  // 0012F29C mov ecx, esi
            W32(c.esp + 0x14u, c.eax);  // 0012F29E mov [esp+0x14], eax
            CallAt(c, 0x00458E10, 0x0012F2A7);  // 0012F2A2 call 0x00458E10
        }
        c.eax = R32(c.eax);  // 0012F2A7 mov eax, [eax]
        Push(c, c.eax);  // 0012F2A9 push eax
        CallAt(c, R32(0x922540u), 0x0012F2B0);  // 0012F2AA call [0x00922540]
        Push(c, 0x1u);  // 0012F2B0 push 0x01
        Push(c, c.edi);  // 0012F2B2 push edi
        CallAt(c, R32(0x922D94u), 0x0012F2B9);  // 0012F2B3 call [0x00922D94]
        c.esp = c.esp + 0xCu;  // 0012F2B9 add esp, 0x0C
        c.eax = 0x7151174u;  // 0012F2BC mov eax, 0x7151174
        Push(c, c.eax);  // 0012F2C1 push eax
        Push(c, c.ecx);  // 0012F2C2 push ecx
        c.eax = c.esp;  // 0012F2C3 mov eax, esp
        W32(c.eax, c.edi);  // 0012F2C5 mov [eax], edi
        CallAt(c, 0x001AD3F0, 0x0012F2CC);  // 0012F2C7 call 0x001AD3F0
        c.esp = c.esp + 0x8u;  // 0012F2CC add esp, 0x08
    }
    c.edi = Pop(c);  // 0012F2CF pop edi
    c.esi = Pop(c);  // 0012F2D0 pop esi
    return Ret(c);  // 0012F2D1 ret
}

// ScrField_Default_A027AABF_12F840 (0012F840): adds key 0xA027AABF to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_A027AABF_12F840(X86Context& c) {
    Push(c, c.esi);  // 0012F840 push esi
    Push(c, c.edi);  // 0012F841 push edi
    c.edi = R32(c.esp + 0xCu);  // 0012F842 mov edi, [esp+0x0C]
    Push(c, 0x831F60u);  // 0012F846 push 0x831F60
    Push(c, c.ecx);  // 0012F84B push ecx
    c.eax = c.esp;  // 0012F84C mov eax, esp
    W32(c.eax, c.edi);  // 0012F84E mov [eax], edi
    CallAt(c, 0x0011D930, 0x0012F855);  // 0012F850 call 0x0011D930
    Push(c, c.edi);  // 0012F855 push edi
    CallAt(c, 0x0011DB20, 0x0012F85B);  // 0012F856 call 0x0011DB20
    c.esi = c.eax;  // 0012F85B mov esi, eax
    c.esp = c.esp + 0xCu;  // 0012F85D add esp, 0x0C
    if (c.esi == 0) {  // 0012F862 jnz 0x0012F869
        c.esi = 0x922E94u;  // 0012F864 mov esi, 0x922E94
    }
    Push(c, 0xA027AABFu);  // 0012F869 push 0xA027AABF
    c.ecx = c.esi;  // 0012F86E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012F875);  // 0012F870 call 0x0011DB70
    if (c.eax == 0) {  // 0012F877 jnz 0x0012F88B
        c.eax = R32(0x922EC0u);  // 0012F879 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012F87E push eax
        Push(c, 0xA027AABFu);  // 0012F87F push 0xA027AABF
        c.ecx = c.esi;  // 0012F884 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012F88B);  // 0012F886 call 0x0011EA10
    }
    Push(c, 0x258u);  // 0012F88B push 0x258
    Push(c, c.edi);  // 0012F890 push edi
    W32(c.eax, 0x1u);  // 0012F891 mov dword ptr [eax], 0x01
    CallAt(c, R32(0x922B94u), 0x0012F89D);  // 0012F897 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 0012F89D add esp, 0x08
    c.edi = Pop(c);  // 0012F8A0 pop edi
    c.esi = Pop(c);  // 0012F8A1 pop esi
    return Ret(c);  // 0012F8A2 ret
}

// ScrField_SetString_46861906 (0012F990): sets key 0x46861906 of the entity's script table (the level table 0x922E94 when it has none; slot from 0x458DA0) to the string argument (0x11D600) and releases it
void ScrField_SetString_46861906(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0012F990 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0012F996 push 0xFFFFFFFF
    Push(c, 0x36B80Bu);  // 0012F998 push 0x36B80B
    Push(c, c.eax);  // 0012F99D push eax
    W32(c.fs_base, c.esp);  // 0012F99E mov fs:[0x00000000], esp
    c.ecx = R32(c.esp + 0x10u);  // 0012F9A5 mov ecx, [esp+0x10]
    c.eax = c.esp + 0x14u;  // 0012F9A9 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0012F9AD push eax
    Push(c, c.ecx);  // 0012F9AE push ecx
    W32(c.esp + 0x10u, 0x0u);  // 0012F9AF mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011DB20, 0x0012F9BC);  // 0012F9B7 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012F9BC add esp, 0x04
    if (c.eax == 0) {  // 0012F9C1 jnz 0x0012F9C8
        c.eax = 0x922E94u;  // 0012F9C3 mov eax, 0x922E94
    }
    Push(c, 0x46861906u);  // 0012F9C8 push 0x46861906
    c.ecx = c.eax;  // 0012F9CD mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012F9D4);  // 0012F9CF call 0x00458DA0
    c.ecx = c.eax;  // 0012F9D4 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0012F9DB);  // 0012F9D6 call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 0012F9DB lea ecx, [esp+0x14]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0012F9DF mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0012F9EC);  // 0012F9E7 call 0x0011D640
    c.ecx = R32(c.esp);  // 0012F9EC mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 0012F9EF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 0012F9F6 add esp, 0x0C
    return Ret(c);  // 0012F9F9 ret
}

// ScrField_SetLevelNameAndD60FB3D (0012FA00): sets key 0x46861906 of the entity's script table to the level's name (0x922E90) and key 0xD60FB3D to the argument (added with 0x458E10 when missing)
void ScrField_SetLevelNameAndD60FB3D(X86Context& c) {
    Push(c, c.esi);  // 0012FA00 push esi
    c.esi = R32(c.esp + 0x8u);  // 0012FA01 mov esi, [esp+0x08]
    Push(c, 0x922E90u);  // 0012FA05 push 0x922E90
    Push(c, c.esi);  // 0012FA0A push esi
    CallAt(c, 0x0011DB20, 0x0012FA10);  // 0012FA0B call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012FA10 add esp, 0x04
    if (c.eax == 0) {  // 0012FA15 jnz 0x0012FA1C
        c.eax = 0x922E94u;  // 0012FA17 mov eax, 0x922E94
    }
    Push(c, 0x46861906u);  // 0012FA1C push 0x46861906
    c.ecx = c.eax;  // 0012FA21 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012FA28);  // 0012FA23 call 0x00458DA0
    c.ecx = c.eax;  // 0012FA28 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0012FA2F);  // 0012FA2A call 0x0011D600
    Push(c, c.esi);  // 0012FA2F push esi
    CallAt(c, 0x0011DB20, 0x0012FA35);  // 0012FA30 call 0x0011DB20
    c.esi = c.eax;  // 0012FA35 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012FA37 add esp, 0x04
    if (c.esi == 0) {  // 0012FA3C jnz 0x0012FA43
        c.esi = 0x922E94u;  // 0012FA3E mov esi, 0x922E94
    }
    Push(c, 0xD60FB3Du);  // 0012FA43 push 0xD60FB3D
    c.ecx = c.esi;  // 0012FA48 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012FA4F);  // 0012FA4A call 0x0011DB70
    if (c.eax == 0) {  // 0012FA51 jnz 0x0012FA70
        W32(c.esp + 0x8u, c.eax);  // 0012FA53 mov [esp+0x08], eax
        c.eax = c.esp + 0x8u;  // 0012FA57 lea eax, [esp+0x08]
        Push(c, c.eax);  // 0012FA5B push eax
        Push(c, 0xD60FB3Du);  // 0012FA5C push 0xD60FB3D
        c.ecx = c.esi;  // 0012FA61 mov ecx, esi
        CallAt(c, 0x00458E10, 0x0012FA68);  // 0012FA63 call 0x00458E10
        c.ecx = R32(c.esp + 0xCu);  // 0012FA68 mov ecx, [esp+0x0C]
        W32(c.eax, c.ecx);  // 0012FA6C mov [eax], ecx
        c.esi = Pop(c);  // 0012FA6E pop esi
        return Ret(c);  // 0012FA6F ret
    }
    c.edx = R32(c.esp + 0xCu);  // 0012FA70 mov edx, [esp+0x0C]
    W32(c.eax, c.edx);  // 0012FA74 mov [eax], edx
    c.esi = Pop(c);  // 0012FA76 pop esi
    return Ret(c);  // 0012FA77 ret
}

// ScrField_Default_185DADCA_12FD50 (0012FD50): adds key 0x185DADCA to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_185DADCA_12FD50(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012FD50 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012FD54 push esi
    Push(c, c.eax);  // 0012FD55 push eax
    CallAt(c, 0x0011DB20, 0x0012FD5B);  // 0012FD56 call 0x0011DB20
    c.esi = c.eax;  // 0012FD5B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012FD5D add esp, 0x04
    if (c.esi == 0) {  // 0012FD62 jnz 0x0012FD69
        c.esi = 0x922E94u;  // 0012FD64 mov esi, 0x922E94
    }
    Push(c, 0x185DADCAu);  // 0012FD69 push 0x185DADCA
    c.ecx = c.esi;  // 0012FD6E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012FD75);  // 0012FD70 call 0x0011DB70
    if (c.eax == 0) {  // 0012FD77 jnz 0x0012FD9C
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012FD79 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x8u, uint8_t((c.ecx & 0xFF)));  // 0012FD7F mov byte ptr [esp+0x08], cl
        c.edx = R32(c.esp + 0x8u);  // 0012FD83 mov edx, [esp+0x08]
        Push(c, c.edx);  // 0012FD87 push edx
        Push(c, 0x185DADCAu);  // 0012FD88 push 0x185DADCA
        c.ecx = c.esi;  // 0012FD8D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012FD94);  // 0012FD8F call 0x0011EA10
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0xCu)));  // 0012FD94 mov cl, byte ptr [esp+0x0C]
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012FD98 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012FD9A pop esi
        return Ret(c);  // 0012FD9B ret
    }
    SetLow8(c.edx, uint32_t(R8(c.esp + 0xCu)));  // 0012FD9C mov dl, byte ptr [esp+0x0C]
    W8(c.eax, uint8_t((c.edx & 0xFF)));  // 0012FDA0 mov byte ptr [eax], dl
    c.esi = Pop(c);  // 0012FDA2 pop esi
    return Ret(c);  // 0012FDA3 ret
}

// ScrField_Default_5903940_12FF00 (0012FF00): adds key 0x5903940 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_5903940_12FF00(X86Context& c) {
    Push(c, c.esi);  // 0012FF00 push esi
    Push(c, c.edi);  // 0012FF01 push edi
    CallAt(c, R32(0x9223C4u), 0x0012FF08);  // 0012FF02 call [0x009223C4]
    c.edi = c.eax;  // 0012FF08 mov edi, eax
    c.eax = R32(c.esp + 0x10u);  // 0012FF0A mov eax, [esp+0x10]
    Push(c, c.eax);  // 0012FF0E push eax
    CallAt(c, 0x0011DB20, 0x0012FF14);  // 0012FF0F call 0x0011DB20
    c.esi = c.eax;  // 0012FF14 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012FF16 add esp, 0x04
    if (c.esi == 0) {  // 0012FF1B jnz 0x0012FF22
        c.esi = 0x922E94u;  // 0012FF1D mov esi, 0x922E94
    }
    Push(c, 0x5903940u);  // 0012FF22 push 0x5903940
    c.ecx = c.esi;  // 0012FF27 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012FF2E);  // 0012FF29 call 0x0011DB70
    if (c.eax == 0) {  // 0012FF30 jnz 0x0012FF44
        c.eax = R32(0x922EC0u);  // 0012FF32 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012FF37 push eax
        Push(c, 0x5903940u);  // 0012FF38 push 0x5903940
        c.ecx = c.esi;  // 0012FF3D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012FF44);  // 0012FF3F call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 0012FF44 mov ecx, [eax]
    c.eax = R32(c.esp + 0xCu);  // 0012FF46 mov eax, [esp+0x0C]
    c.edi = c.edi - c.ecx;  // 0012FF4A sub edi, ecx
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 0012FF4C cvtsi2ss xmm0, edi
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 0012FF50 mulss xmm0, [0x0083EB4C]
    c.edi = Pop(c);  // 0012FF58 pop edi
    W32(c.eax, c.xmm[0].u[0]);  // 0012FF59 movss [eax], xmm0
    c.esi = Pop(c);  // 0012FF5D pop esi
    return Ret(c);  // 0012FF5E ret
}

// Mission_Call125290 (001308E0): forwards its two vectors and arguments to 0x125290 with model 0x7151174 and a zero float
void Mission_Call125290(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 001308E0 xorps xmm0, xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 001308E3 mov edx, [esp+0x1C]
    c.eax = 0x7151174u;  // 001308E7 mov eax, 0x7151174
    Push(c, c.eax);  // 001308EC push eax
    Push(c, c.ecx);  // 001308ED push ecx
    c.eax = c.esp;  // 001308EE mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001308F0 movss [eax], xmm0
    c.eax = R32(c.esp + 0x30u);  // 001308F4 mov eax, [esp+0x30]
    Push(c, c.eax);  // 001308F8 push eax
    c.eax = R32(c.esp + 0x2Cu);  // 001308F9 mov eax, [esp+0x2C]
    c.esp = c.esp - 0xCu;  // 001308FD sub esp, 0x0C
    c.ecx = c.esp;  // 00130900 mov ecx, esp
    W32(c.ecx, c.edx);  // 00130902 mov [ecx], edx
    c.edx = R32(c.esp + 0x3Cu);  // 00130904 mov edx, [esp+0x3C]
    W32(c.ecx + 0x4u, c.eax);  // 00130908 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x30u);  // 0013090B mov eax, [esp+0x30]
    W32(c.ecx + 0x8u, c.edx);  // 0013090F mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x2Cu);  // 00130912 mov ecx, [esp+0x2C]
    Push(c, c.eax);  // 00130916 push eax
    c.eax = R32(c.esp + 0x24u);  // 00130917 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0013091B push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 0013091C mov ecx, [esp+0x2C]
    c.esp = c.esp - 0xCu;  // 00130920 sub esp, 0x0C
    c.edx = c.esp;  // 00130923 mov edx, esp
    W32(c.edx, c.eax);  // 00130925 mov [edx], eax
    c.eax = R32(c.esp + 0x3Cu);  // 00130927 mov eax, [esp+0x3C]
    W32(c.edx + 0x4u, c.ecx);  // 0013092B mov [edx+0x04], ecx
    Push(c, c.ecx);  // 0013092E push ecx
    c.ecx = R32(c.esp + 0x34u);  // 0013092F mov ecx, [esp+0x34]
    W32(c.edx + 0x8u, c.eax);  // 00130933 mov [edx+0x08], eax
    c.eax = c.esp;  // 00130936 mov eax, esp
    W32(c.eax, c.ecx);  // 00130938 mov [eax], ecx
    CallAt(c, 0x00125290, 0x0013093F);  // 0013093A call 0x00125290
    c.esp = c.esp + 0x30u;  // 0013093F add esp, 0x30
    return Ret(c);  // 00130942 ret
}

// Mission_PickTeamParams (00130950): by the entity's class (0x922DC0: 0x70B89A4 or 0xC1165808, else nothing) picks a model (0x8CF4B0 or 0x8CE5C8) and a height (0x83ECDC or 0x7F5CFC) and calls 0x1258A0 with them
void Mission_PickTeamParams(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00130950 sub esp, 0x0C
    Push(c, c.ebx);  // 00130953 push ebx
    Push(c, c.esi);  // 00130954 push esi
    Push(c, c.edi);  // 00130955 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 00130956 mov edi, [esp+0x1C]
    Push(c, c.edi);  // 0013095A push edi
    CallAt(c, R32(0x922DC0u), 0x00130961);  // 0013095B call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 00130961 add esp, 0x04
    if (c.eax == 0x70B89A4u) {  // 00130969 jnz 0x0013098A
        c.xmm[0] = X86Xmm{};  // 0013096B xorps xmm0, xmm0
        c.esi = R32(0x8CF4B0u);  // 0013096E mov esi, [0x008CF4B0]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00130974 movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0013097A movss [esp+0x10], xmm0
        LoadSS(c, 0, R32(0x83ECDCu));  // 00130980 movss xmm0, dword ptr [0x0083ECDC]
        goto loc_001309B8;  // 00130988 jmp 0x001309B8
    }
    Push(c, c.edi);  // 0013098A push edi
    CallAt(c, R32(0x922DC0u), 0x00130991);  // 0013098B call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 00130991 add esp, 0x04
    if (c.eax != 0xC1165808u) goto loc_00130A03;  // 00130999 jnz 0x00130A03
    c.xmm[0] = X86Xmm{};  // 0013099B xorps xmm0, xmm0
    c.esi = R32(0x8CE5C8u);  // 0013099E mov esi, [0x008CE5C8]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 001309A4 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 001309AA movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x7F5CFCu));  // 001309B0 movss xmm0, dword ptr [0x007F5CFC]
loc_001309B8:
    c.ebx = R32(c.esp + 0x2Cu);  // 001309B8 mov ebx, [esp+0x2C]
    c.eax = R32(c.esp + 0xCu);  // 001309BC mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x10u);  // 001309C0 mov ecx, [esp+0x10]
    Push(c, c.ebx);  // 001309C4 push ebx
    c.esp = c.esp - 0xCu;  // 001309C5 sub esp, 0x0C
    c.ebx = c.esp;  // 001309C8 mov ebx, esp
    W32(c.ebx, c.eax);  // 001309CA mov [ebx], eax
    W32(c.ebx + 0x4u, c.ecx);  // 001309CC mov [ebx+0x04], ecx
    c.ecx = R32(c.esp + 0x30u);  // 001309CF mov ecx, [esp+0x30]
    Push(c, c.esi);  // 001309D3 push esi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001309D4 movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 001309DA mov edx, [esp+0x28]
    W32(c.ebx + 0x8u, c.edx);  // 001309DE mov [ebx+0x08], edx
    c.edx = R32(c.esp + 0x38u);  // 001309E1 mov edx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 001309E5 sub esp, 0x0C
    c.eax = c.esp;  // 001309E8 mov eax, esp
    W32(c.eax, c.ecx);  // 001309EA mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 001309EC mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 001309F0 mov [eax+0x04], edx
    Push(c, c.ecx);  // 001309F3 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 001309F4 mov [eax+0x08], ecx
    c.eax = c.esp;  // 001309F7 mov eax, esp
    W32(c.eax, c.edi);  // 001309F9 mov [eax], edi
    CallAt(c, 0x001258A0, 0x00130A00);  // 001309FB call 0x001258A0
    c.esp = c.esp + 0x24u;  // 00130A00 add esp, 0x24
loc_00130A03:
    c.edi = Pop(c);  // 00130A03 pop edi
    c.esi = Pop(c);  // 00130A04 pop esi
    c.ebx = Pop(c);  // 00130A05 pop ebx
    c.esp = c.esp + 0xCu;  // 00130A06 add esp, 0x0C
    return Ret(c);  // 00130A09 ret
}

// Mission_FourStringsCall125D30 (00130A10): copies four script strings (0x11A560) and calls 0x125D30 with them
void Mission_FourStringsCall125D30(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00130A10 push 0xFFFFFFFF
    Push(c, 0x36B8BCu);  // 00130A12 push 0x36B8BC
    c.eax = R32(c.fs_base);  // 00130A17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00130A1D push eax
    W32(c.fs_base, c.esp);  // 00130A1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00130A25 sub esp, 0x08
    Push(c, c.ecx);  // 00130A28 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 00130A29 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 00130A2D mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 00130A2F mov [esp+0x04], esp
    Push(c, c.ecx);  // 00130A33 push ecx
    Push(c, c.eax);  // 00130A34 push eax
    CallAt(c, 0x0011A560, 0x00130A3A);  // 00130A35 call 0x0011A560
    c.eax = R32(c.esp + 0x2Cu);  // 00130A3A mov eax, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 00130A3E add esp, 0x04
    c.edx = c.esp;  // 00130A41 mov edx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00130A43 mov [esp+0x2C], esp
    Push(c, c.eax);  // 00130A47 push eax
    Push(c, c.edx);  // 00130A48 push edx
    W32(c.esp + 0x20u, 0x0u);  // 00130A49 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011A560, 0x00130A56);  // 00130A51 call 0x0011A560
    c.edx = R32(c.esp + 0x2Cu);  // 00130A56 mov edx, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 00130A5A add esp, 0x04
    c.ecx = c.esp;  // 00130A5D mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00130A5F mov [esp+0x2C], esp
    Push(c, c.edx);  // 00130A63 push edx
    Push(c, c.ecx);  // 00130A64 push ecx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 00130A65 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x0011A560, 0x00130A6F);  // 00130A6A call 0x0011A560
    c.ecx = R32(c.esp + 0x2Cu);  // 00130A6F mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 00130A73 add esp, 0x04
    c.eax = c.esp;  // 00130A76 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00130A78 mov [esp+0x14], esp
    Push(c, c.ecx);  // 00130A7C push ecx
    Push(c, c.eax);  // 00130A7D push eax
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 00130A7E mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011A560, 0x00130A88);  // 00130A83 call 0x0011A560
    c.esp = c.esp + 0x8u;  // 00130A88 add esp, 0x08
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00130A8B mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x00125D30, 0x00130A98);  // 00130A93 call 0x00125D30
    c.ecx = R32(c.esp + 0x18u);  // 00130A98 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 00130A9C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x24u;  // 00130AA3 add esp, 0x24
    return Ret(c);  // 00130AA6 ret
}

// Mission_ThreeStringsCall125D30 (00130AB0): an empty script value and three copied script strings (0x11A560) passed to 0x125D30
void Mission_ThreeStringsCall125D30(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00130AB0 push 0xFFFFFFFF
    Push(c, 0x36B8DEu);  // 00130AB2 push 0x36B8DE
    c.eax = R32(c.fs_base);  // 00130AB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00130ABD push eax
    W32(c.fs_base, c.esp);  // 00130ABE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00130AC5 sub esp, 0x0C
    Push(c, c.ecx);  // 00130AC8 push ecx
    c.ecx = c.esp;  // 00130AC9 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00130ACB mov [esp+0x04], esp
    Push(c, 0x0u);  // 00130ACF push 0x00
    CallAt(c, 0x0011D5D0, 0x00130AD6);  // 00130AD1 call 0x0011D5D0
    Push(c, c.ecx);  // 00130AD6 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00130AD7 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 00130ADB mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00130ADD mov [esp+0x0C], esp
    Push(c, c.ecx);  // 00130AE1 push ecx
    Push(c, c.eax);  // 00130AE2 push eax
    W32(c.esp + 0x24u, 0x0u);  // 00130AE3 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011A560, 0x00130AF0);  // 00130AEB call 0x0011A560
    c.eax = R32(c.esp + 0x30u);  // 00130AF0 mov eax, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 00130AF4 add esp, 0x04
    c.edx = c.esp;  // 00130AF7 mov edx, esp
    W32(c.esp + 0x30u, c.esp);  // 00130AF9 mov [esp+0x30], esp
    Push(c, c.eax);  // 00130AFD push eax
    Push(c, c.edx);  // 00130AFE push edx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 00130AFF mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011A560, 0x00130B09);  // 00130B04 call 0x0011A560
    c.edx = R32(c.esp + 0x30u);  // 00130B09 mov edx, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 00130B0D add esp, 0x04
    c.ecx = c.esp;  // 00130B10 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00130B12 mov [esp+0x18], esp
    Push(c, c.edx);  // 00130B16 push edx
    Push(c, c.ecx);  // 00130B17 push ecx
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 00130B18 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011A560, 0x00130B22);  // 00130B1D call 0x0011A560
    c.esp = c.esp + 0x8u;  // 00130B22 add esp, 0x08
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00130B25 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x00125D30, 0x00130B32);  // 00130B2D call 0x00125D30
    c.ecx = R32(c.esp + 0x1Cu);  // 00130B32 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00130B36 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00130B3D add esp, 0x28
    return Ret(c);  // 00130B40 ret
}

// Mission_ArgsCall_130DF0 (00130DF0): builds the undefined float, script values and vectors for 0x1281C0
void Mission_ArgsCall_130DF0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00130DF0 push 0xFFFFFFFF
    Push(c, 0x36B922u);  // 00130DF2 push 0x36B922
    c.eax = R32(c.fs_base);  // 00130DF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00130DFD push eax
    W32(c.fs_base, c.esp);  // 00130DFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00130E05 sub esp, 0x08
    LoadSS(c, 0, R32(0x922EACu));  // 00130E08 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp, c.xmm[0].u[0]);  // 00130E10 movss [esp], xmm0
    c.eax = R32(c.esp);  // 00130E15 mov eax, [esp]
    Push(c, c.eax);  // 00130E18 push eax
    Push(c, c.ecx);  // 00130E19 push ecx
    c.ecx = c.esp;  // 00130E1A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00130E1C mov [esp+0x08], esp
    Push(c, 0x0u);  // 00130E20 push 0x00
    W32(c.esp + 0x1Cu, 0x1u);  // 00130E22 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5D0, 0x00130E2F);  // 00130E2A call 0x0011D5D0
    Push(c, c.ecx);  // 00130E2F push ecx
    c.edx = c.esp + 0x44u;  // 00130E30 lea edx, [esp+0x44]
    c.ecx = c.esp;  // 00130E34 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00130E36 mov [esp+0x10], esp
    Push(c, c.edx);  // 00130E3A push edx
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 00130E3B mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D5E0, 0x00130E45);  // 00130E40 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 00130E45 mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 00130E49 mov edx, [esp+0x3C]
    c.esp = c.esp - 0xCu;  // 00130E4D sub esp, 0x0C
    c.eax = c.esp;  // 00130E50 mov eax, esp
    W32(c.eax, c.ecx);  // 00130E52 mov [eax], ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 00130E54 mov ecx, [esp+0x4C]
    W32(c.eax + 0x4u, c.edx);  // 00130E58 mov [eax+0x04], edx
    Push(c, c.ecx);  // 00130E5B push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00130E5C mov [eax+0x08], ecx
    c.edx = c.esp + 0x44u;  // 00130E5F lea edx, [esp+0x44]
    c.ecx = c.esp;  // 00130E63 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 00130E65 mov [esp+0x48], esp
    Push(c, c.edx);  // 00130E69 push edx
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 00130E6A mov byte ptr [esp+0x30], 0x03
    CallAt(c, 0x0011D5E0, 0x00130E74);  // 00130E6F call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 00130E74 mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 00130E78 mov edx, [esp+0x3C]
    c.esp = c.esp - 0xCu;  // 00130E7C sub esp, 0x0C
    c.eax = c.esp;  // 00130E7F mov eax, esp
    W32(c.eax, c.ecx);  // 00130E81 mov [eax], ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 00130E83 mov ecx, [esp+0x4C]
    W32(c.eax + 0x4u, c.edx);  // 00130E87 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x40u);  // 00130E8A mov edx, [esp+0x40]
    Push(c, c.ecx);  // 00130E8E push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00130E8F mov [eax+0x08], ecx
    c.eax = c.esp;  // 00130E92 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 00130E94 mov [esp+0x58], esp
    W32(c.eax, c.edx);  // 00130E98 mov [eax], edx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00130E9A mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x001281C0, 0x00130EA4);  // 00130E9F call 0x001281C0
    c.esp = c.esp + 0x2Cu;  // 00130EA4 add esp, 0x2C
    c.ecx = c.esp + 0x28u;  // 00130EA7 lea ecx, [esp+0x28]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 00130EAB mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x00130EB5);  // 00130EB0 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 00130EB5 lea ecx, [esp+0x38]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00130EB9 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00130EC6);  // 00130EC1 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00130EC6 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00130ECA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00130ED1 add esp, 0x14
    return Ret(c);  // 00130ED4 ret
}

// Mission_ArgsCall_130EE0 (00130EE0): builds the undefined float, two empty script values and vectors for 0x1281C0
void Mission_ArgsCall_130EE0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00130EE0 push 0xFFFFFFFF
    Push(c, 0x36B944u);  // 00130EE2 push 0x36B944
    c.eax = R32(c.fs_base);  // 00130EE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00130EED push eax
    W32(c.fs_base, c.esp);  // 00130EEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00130EF5 sub esp, 0x08
    LoadSS(c, 0, R32(0x922EACu));  // 00130EF8 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp, c.xmm[0].u[0]);  // 00130F00 movss [esp], xmm0
    c.eax = R32(c.esp);  // 00130F05 mov eax, [esp]
    Push(c, c.eax);  // 00130F08 push eax
    Push(c, c.ecx);  // 00130F09 push ecx
    c.ecx = c.esp;  // 00130F0A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00130F0C mov [esp+0x08], esp
    Push(c, 0x0u);  // 00130F10 push 0x00
    W32(c.esp + 0x1Cu, 0x0u);  // 00130F12 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D5D0, 0x00130F1F);  // 00130F1A call 0x0011D5D0
    Push(c, c.ecx);  // 00130F1F push ecx
    c.ecx = c.esp;  // 00130F20 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00130F22 mov [esp+0x10], esp
    Push(c, 0x0u);  // 00130F26 push 0x00
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00130F28 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D5D0, 0x00130F32);  // 00130F2D call 0x0011D5D0
    c.edx = R32(c.esp + 0x38u);  // 00130F32 mov edx, [esp+0x38]
    c.eax = R32(c.esp + 0x3Cu);  // 00130F36 mov eax, [esp+0x3C]
    c.esp = c.esp - 0xCu;  // 00130F3A sub esp, 0x0C
    c.ecx = c.esp;  // 00130F3D mov ecx, esp
    W32(c.ecx, c.edx);  // 00130F3F mov [ecx], edx
    c.edx = R32(c.esp + 0x4Cu);  // 00130F41 mov edx, [esp+0x4C]
    W32(c.ecx + 0x4u, c.eax);  // 00130F45 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 00130F48 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00130F49 mov [ecx+0x08], edx
    c.eax = c.esp + 0x44u;  // 00130F4C lea eax, [esp+0x44]
    c.ecx = c.esp;  // 00130F50 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 00130F52 mov [esp+0x48], esp
    Push(c, c.eax);  // 00130F56 push eax
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 00130F57 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D5E0, 0x00130F61);  // 00130F5C call 0x0011D5E0
    c.edx = R32(c.esp + 0x38u);  // 00130F61 mov edx, [esp+0x38]
    c.eax = R32(c.esp + 0x3Cu);  // 00130F65 mov eax, [esp+0x3C]
    c.esp = c.esp - 0xCu;  // 00130F69 sub esp, 0x0C
    c.ecx = c.esp;  // 00130F6C mov ecx, esp
    W32(c.ecx, c.edx);  // 00130F6E mov [ecx], edx
    c.edx = R32(c.esp + 0x4Cu);  // 00130F70 mov edx, [esp+0x4C]
    W32(c.ecx + 0x4u, c.eax);  // 00130F74 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 00130F77 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00130F78 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x44u);  // 00130F7B mov ecx, [esp+0x44]
    c.eax = c.esp;  // 00130F7F mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 00130F81 mov [esp+0x58], esp
    W32(c.eax, c.ecx);  // 00130F85 mov [eax], ecx
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 00130F87 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x001281C0, 0x00130F91);  // 00130F8C call 0x001281C0
    c.esp = c.esp + 0x2Cu;  // 00130F91 add esp, 0x2C
    c.ecx = c.esp + 0x28u;  // 00130F94 lea ecx, [esp+0x28]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00130F98 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00130FA5);  // 00130FA0 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00130FA5 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00130FA9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00130FB0 add esp, 0x14
    return Ret(c);  // 00130FB3 ret
}

// Mission_ArgsCall_130FC0 (00130FC0): builds the undefined float, two empty script values and the undefined vector for 0x1281C0
void Mission_ArgsCall_130FC0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00130FC0 push 0xFFFFFFFF
    Push(c, 0x36B966u);  // 00130FC2 push 0x36B966
    c.eax = R32(c.fs_base);  // 00130FC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00130FCD push eax
    W32(c.fs_base, c.esp);  // 00130FCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00130FD5 sub esp, 0x18
    LoadSS(c, 0, R32(0x922EACu));  // 00130FD8 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp, c.xmm[0].u[0]);  // 00130FE0 movss [esp], xmm0
    c.eax = R32(c.esp);  // 00130FE5 mov eax, [esp]
    Push(c, c.eax);  // 00130FE8 push eax
    Push(c, c.ecx);  // 00130FE9 push ecx
    c.ecx = c.esp;  // 00130FEA mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00130FEC mov [esp+0x08], esp
    Push(c, 0x0u);  // 00130FF0 push 0x00
    W32(c.esp + 0x2Cu, 0x0u);  // 00130FF2 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D5D0, 0x00130FFF);  // 00130FFA call 0x0011D5D0
    Push(c, c.ecx);  // 00130FFF push ecx
    c.ecx = c.esp;  // 00131000 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00131002 mov [esp+0x10], esp
    Push(c, 0x0u);  // 00131006 push 0x00
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00131008 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D5D0, 0x00131012);  // 0013100D call 0x0011D5D0
    LoadSS(c, 0, R32(0x922EB8u));  // 00131012 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp - 0xCu;  // 0013101A sub esp, 0x0C
    c.ecx = c.esp;  // 0013101D mov ecx, esp
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0013101F movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 00131025 mov edx, [esp+0x24]
    W32(c.ecx, c.edx);  // 00131029 mov [ecx], edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0013102B movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 00131031 mov eax, [esp+0x28]
    W32(c.ecx + 0x4u, c.eax);  // 00131035 mov [ecx+0x04], eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00131038 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 0013103E mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 00131042 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00131043 mov [ecx+0x08], edx
    c.eax = c.esp + 0x54u;  // 00131046 lea eax, [esp+0x54]
    c.ecx = c.esp;  // 0013104A mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0013104C mov [esp+0x24], esp
    Push(c, c.eax);  // 00131050 push eax
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 00131051 mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011D5E0, 0x0013105B);  // 00131056 call 0x0011D5E0
    c.edx = R32(c.esp + 0x48u);  // 0013105B mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x4Cu);  // 0013105F mov eax, [esp+0x4C]
    c.esp = c.esp - 0xCu;  // 00131063 sub esp, 0x0C
    c.ecx = c.esp;  // 00131066 mov ecx, esp
    W32(c.ecx, c.edx);  // 00131068 mov [ecx], edx
    c.edx = R32(c.esp + 0x5Cu);  // 0013106A mov edx, [esp+0x5C]
    W32(c.ecx + 0x4u, c.eax);  // 0013106E mov [ecx+0x04], eax
    Push(c, c.ecx);  // 00131071 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00131072 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x54u);  // 00131075 mov ecx, [esp+0x54]
    c.eax = c.esp;  // 00131079 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 0013107B mov [esp+0x58], esp
    W32(c.eax, c.ecx);  // 0013107F mov [eax], ecx
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 00131081 mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x001281C0, 0x0013108B);  // 00131086 call 0x001281C0
    c.esp = c.esp + 0x2Cu;  // 0013108B add esp, 0x2C
    c.ecx = c.esp + 0x38u;  // 0013108E lea ecx, [esp+0x38]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00131092 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0013109F);  // 0013109A call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 0013109F mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 001310A3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x24u;  // 001310AA add esp, 0x24
    return Ret(c);  // 001310AD ret
}

// Mission_ArgsCall_1310B0 (001310B0): builds two empty script values and the given vectors for 0x1281C0
void Mission_ArgsCall_1310B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001310B0 push 0xFFFFFFFF
    Push(c, 0x36B988u);  // 001310B2 push 0x36B988
    c.eax = R32(c.fs_base);  // 001310B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001310BD push eax
    W32(c.fs_base, c.esp);  // 001310BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001310C5 push ecx
    c.eax = R32(c.esp + 0x34u);  // 001310C6 mov eax, [esp+0x34]
    Push(c, c.eax);  // 001310CA push eax
    Push(c, c.ecx);  // 001310CB push ecx
    c.ecx = c.esp;  // 001310CC mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001310CE mov [esp+0x3C], esp
    Push(c, 0x0u);  // 001310D2 push 0x00
    W32(c.esp + 0x18u, 0x0u);  // 001310D4 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5D0, 0x001310E1);  // 001310DC call 0x0011D5D0
    Push(c, c.ecx);  // 001310E1 push ecx
    c.ecx = c.esp;  // 001310E2 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 001310E4 mov [esp+0x0C], esp
    Push(c, 0x0u);  // 001310E8 push 0x00
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 001310EA mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5D0, 0x001310F4);  // 001310EF call 0x0011D5D0
    c.edx = R32(c.esp + 0x34u);  // 001310F4 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 001310F8 mov eax, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 001310FC sub esp, 0x0C
    c.ecx = c.esp;  // 001310FF mov ecx, esp
    W32(c.ecx, c.edx);  // 00131101 mov [ecx], edx
    c.edx = R32(c.esp + 0x48u);  // 00131103 mov edx, [esp+0x48]
    W32(c.ecx + 0x4u, c.eax);  // 00131107 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 0013110A push ecx
    W32(c.ecx + 0x8u, c.edx);  // 0013110B mov [ecx+0x08], edx
    c.eax = c.esp + 0x40u;  // 0013110E lea eax, [esp+0x40]
    c.ecx = c.esp;  // 00131112 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 00131114 mov [esp+0x44], esp
    Push(c, c.eax);  // 00131118 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 00131119 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D5E0, 0x00131123);  // 0013111E call 0x0011D5E0
    c.edx = R32(c.esp + 0x34u);  // 00131123 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 00131127 mov eax, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 0013112B sub esp, 0x0C
    c.ecx = c.esp;  // 0013112E mov ecx, esp
    W32(c.ecx, c.edx);  // 00131130 mov [ecx], edx
    c.edx = R32(c.esp + 0x48u);  // 00131132 mov edx, [esp+0x48]
    W32(c.ecx + 0x4u, c.eax);  // 00131136 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 00131139 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 0013113A mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x40u);  // 0013113D mov ecx, [esp+0x40]
    c.eax = c.esp;  // 00131141 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 00131143 mov [esp+0x60], esp
    W32(c.eax, c.ecx);  // 00131147 mov [eax], ecx
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00131149 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x001281C0, 0x00131153);  // 0013114E call 0x001281C0
    c.esp = c.esp + 0x2Cu;  // 00131153 add esp, 0x2C
    c.ecx = c.esp + 0x24u;  // 00131156 lea ecx, [esp+0x24]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0013115A mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00131167);  // 00131162 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00131167 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0013116B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00131172 add esp, 0x10
    return Ret(c);  // 00131175 ret
}

// ScrField_Default_56AED3DA_132410 (00132410): adds key 0x56AED3DA to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_56AED3DA_132410(X86Context& c) {
    Push(c, c.esi);  // 00132410 push esi
    Push(c, c.edi);  // 00132411 push edi
    c.edi = R32(c.esp + 0xCu);  // 00132412 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 00132416 push edi
    CallAt(c, 0x0011DB20, 0x0013241C);  // 00132417 call 0x0011DB20
    c.esi = c.eax;  // 0013241C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0013241E add esp, 0x04
    if (c.esi == 0) {  // 00132423 jnz 0x0013242A
        c.esi = 0x922E94u;  // 00132425 mov esi, 0x922E94
    }
    Push(c, 0x56AED3DAu);  // 0013242A push 0x56AED3DA
    c.ecx = c.esi;  // 0013242F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00132436);  // 00132431 call 0x0011DB70
    if (c.eax == 0) {  // 00132438 jnz 0x0013244C
        c.eax = R32(0x922EC0u);  // 0013243A mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0013243F push eax
        Push(c, 0x56AED3DAu);  // 00132440 push 0x56AED3DA
        c.ecx = c.esi;  // 00132445 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0013244C);  // 00132447 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0013244C mov eax, [eax]
    Push(c, c.eax);  // 0013244E push eax
    Push(c, c.edi);  // 0013244F push edi
    CallAt(c, R32(0x922B8Cu), 0x00132456);  // 00132450 call [0x00922B8C]
    c.esp = c.esp + 0x4u;  // 00132456 add esp, 0x04
    c.eax = c.esp;  // 00132459 mov eax, esp
    W32(c.eax, c.edi);  // 0013245B mov [eax], edi
    CallAt(c, 0x0012A2C0, 0x00132462);  // 0013245D call 0x0012A2C0
    c.edx = R32(c.eax);  // 00132462 mov edx, [eax]
    c.esp = c.esp - 0x8u;  // 00132464 sub esp, 0x08
    c.ecx = c.esp;  // 00132467 mov ecx, esp
    W32(c.ecx, c.edx);  // 00132469 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0013246B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0013246E mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00132471 mov [ecx+0x04], edx
    Push(c, c.edi);  // 00132474 push edi
    W32(c.ecx + 0x8u, c.eax);  // 00132475 mov [ecx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x0013247E);  // 00132478 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 0013247E add esp, 0x10
    c.edi = Pop(c);  // 00132481 pop edi
    c.esi = Pop(c);  // 00132482 pop esi
    return Ret(c);  // 00132483 ret
}

// ScrField_Default_D952B5CF_1327E0 (001327E0): adds key 0xD952B5CF to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_D952B5CF_1327E0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001327E0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001327E4 push esi
    Push(c, c.eax);  // 001327E5 push eax
    CallAt(c, 0x0011DB20, 0x001327EB);  // 001327E6 call 0x0011DB20
    c.esi = c.eax;  // 001327EB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001327ED add esp, 0x04
    if (c.esi == 0) {  // 001327F2 jnz 0x001327F9
        c.esi = 0x922E94u;  // 001327F4 mov esi, 0x922E94
    }
    Push(c, 0xD952B5CFu);  // 001327F9 push 0xD952B5CF
    c.ecx = c.esi;  // 001327FE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00132805);  // 00132800 call 0x0011DB70
    if (c.eax == 0) {  // 00132807 jnz 0x00132826
        c.ecx = c.esp + 0x8u;  // 00132809 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0013280D push ecx
        Push(c, 0xD952B5CFu);  // 0013280E push 0xD952B5CF
        c.ecx = c.esi;  // 00132813 mov ecx, esi
        W32(c.esp + 0x10u, c.eax);  // 00132815 mov [esp+0x10], eax
        CallAt(c, 0x00458E10, 0x0013281E);  // 00132819 call 0x00458E10
        c.edx = R32(c.esp + 0xCu);  // 0013281E mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 00132822 mov [eax], edx
        c.esi = Pop(c);  // 00132824 pop esi
        return Ret(c);  // 00132825 ret
    }
    c.ecx = R32(c.esp + 0xCu);  // 00132826 mov ecx, [esp+0x0C]
    W32(c.eax, c.ecx);  // 0013282A mov [eax], ecx
    c.esi = Pop(c);  // 0013282C pop esi
    return Ret(c);  // 0013282D ret
}

// ScrField_Default_5CD3D8B8_132830 (00132830): adds key 0x5CD3D8B8 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_5CD3D8B8_132830(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 00132830 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00132831 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 00132835 push esi
    Push(c, c.edi);  // 00132836 push edi
    Push(c, c.ebx);  // 00132837 push ebx
    CallAt(c, 0x0011DB20, 0x0013283D);  // 00132838 call 0x0011DB20
    c.esi = c.eax;  // 0013283D mov esi, eax
    c.esp = c.esp + 0x4u;  // 0013283F add esp, 0x04
    if (c.esi == 0) {  // 00132844 jnz 0x0013284B
        c.esi = 0x922E94u;  // 00132846 mov esi, 0x922E94
    }
    Push(c, 0xD952B5CFu);  // 0013284B push 0xD952B5CF
    c.ecx = c.esi;  // 00132850 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00132857);  // 00132852 call 0x0011DB70
    if (c.eax == 0) {  // 00132859 jnz 0x00132870
        W32(c.esp + 0x10u, c.eax);  // 0013285B mov [esp+0x10], eax
        c.eax = c.esp + 0x10u;  // 0013285F lea eax, [esp+0x10]
        Push(c, c.eax);  // 00132863 push eax
        Push(c, 0xD952B5CFu);  // 00132864 push 0xD952B5CF
        c.ecx = c.esi;  // 00132869 mov ecx, esi
        CallAt(c, 0x00458E10, 0x00132870);  // 0013286B call 0x00458E10
    }
    c.edi = R32(c.esp + 0x18u);  // 00132870 mov edi, [esp+0x18]
    ua = c.edi;
    c.ecx = R32(c.esp + 0x14u);  // 00132876 mov ecx, [esp+0x14]
    W32(c.eax, c.ecx);  // 0013287A mov [eax], ecx
    if (int32_t(ua) < 0) {  // 0013287C jnl 0x00132880
        c.edi = 0u;  // 0013287E xor edi, edi
    }
    Push(c, c.ebx);  // 00132880 push ebx
    CallAt(c, 0x0011DB20, 0x00132886);  // 00132881 call 0x0011DB20
    c.esi = c.eax;  // 00132886 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00132888 add esp, 0x04
    if (c.esi == 0) {  // 0013288D jnz 0x00132894
        c.esi = 0x922E94u;  // 0013288F mov esi, 0x922E94
    }
    Push(c, 0x5CD3D8B8u);  // 00132894 push 0x5CD3D8B8
    c.ecx = c.esi;  // 00132899 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001328A0);  // 0013289B call 0x0011DB70
    if (c.eax == 0) {  // 001328A2 jnz 0x001328B6
        c.eax = R32(0x922EC0u);  // 001328A4 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001328A9 push eax
        Push(c, 0x5CD3D8B8u);  // 001328AA push 0x5CD3D8B8
        c.ecx = c.esi;  // 001328AF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001328B6);  // 001328B1 call 0x0011EA10
    }
    W32(c.eax, c.edi);  // 001328B6 mov [eax], edi
    c.edi = Pop(c);  // 001328B8 pop edi
    c.esi = Pop(c);  // 001328B9 pop esi
    c.ebx = Pop(c);  // 001328BA pop ebx
    return Ret(c);  // 001328BB ret
}

// ScrField_Default_5CD3D8B8_132A00 (00132A00): adds key 0x5CD3D8B8 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_5CD3D8B8_132A00(X86Context& c) {
    Push(c, c.esi);  // 00132A00 push esi
    Push(c, c.edi);  // 00132A01 push edi
    c.edi = R32(c.esp + 0x10u);  // 00132A02 mov edi, [esp+0x10]
    if (int32_t(c.edi) < 0) {  // 00132A08 jnl 0x00132A0C
        c.edi = 0u;  // 00132A0A xor edi, edi
    }
    c.eax = R32(c.esp + 0xCu);  // 00132A0C mov eax, [esp+0x0C]
    Push(c, c.eax);  // 00132A10 push eax
    CallAt(c, 0x0011DB20, 0x00132A16);  // 00132A11 call 0x0011DB20
    c.esi = c.eax;  // 00132A16 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00132A18 add esp, 0x04
    if (c.esi == 0) {  // 00132A1D jnz 0x00132A24
        c.esi = 0x922E94u;  // 00132A1F mov esi, 0x922E94
    }
    Push(c, 0x5CD3D8B8u);  // 00132A24 push 0x5CD3D8B8
    c.ecx = c.esi;  // 00132A29 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00132A30);  // 00132A2B call 0x0011DB70
    if (c.eax == 0) {  // 00132A32 jnz 0x00132A46
        c.eax = R32(0x922EC0u);  // 00132A34 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00132A39 push eax
        Push(c, 0x5CD3D8B8u);  // 00132A3A push 0x5CD3D8B8
        c.ecx = c.esi;  // 00132A3F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00132A46);  // 00132A41 call 0x0011EA10
    }
    W32(c.eax, c.edi);  // 00132A46 mov [eax], edi
    c.edi = Pop(c);  // 00132A48 pop edi
    c.esi = Pop(c);  // 00132A49 pop esi
    return Ret(c);  // 00132A4A ret
}

// ScrField_Default_217D7784_132A50 (00132A50): adds key 0x217D7784 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_217D7784_132A50(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00132A50 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00132A54 push esi
    Push(c, c.eax);  // 00132A55 push eax
    CallAt(c, 0x0011DB20, 0x00132A5B);  // 00132A56 call 0x0011DB20
    c.esi = c.eax;  // 00132A5B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00132A5D add esp, 0x04
    if (c.esi == 0) {  // 00132A62 jnz 0x00132A69
        c.esi = 0x922E94u;  // 00132A64 mov esi, 0x922E94
    }
    Push(c, 0x217D7784u);  // 00132A69 push 0x217D7784
    c.ecx = c.esi;  // 00132A6E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00132A75);  // 00132A70 call 0x0011DB70
    if (c.eax == 0) {  // 00132A77 jnz 0x00132A9C
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00132A79 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x8u, uint8_t((c.ecx & 0xFF)));  // 00132A7F mov byte ptr [esp+0x08], cl
        c.edx = R32(c.esp + 0x8u);  // 00132A83 mov edx, [esp+0x08]
        Push(c, c.edx);  // 00132A87 push edx
        Push(c, 0x217D7784u);  // 00132A88 push 0x217D7784
        c.ecx = c.esi;  // 00132A8D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00132A94);  // 00132A8F call 0x0011EA10
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0xCu)));  // 00132A94 mov cl, byte ptr [esp+0x0C]
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00132A98 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00132A9A pop esi
        return Ret(c);  // 00132A9B ret
    }
    SetLow8(c.edx, uint32_t(R8(c.esp + 0xCu)));  // 00132A9C mov dl, byte ptr [esp+0x0C]
    W8(c.eax, uint8_t((c.edx & 0xFF)));  // 00132AA0 mov byte ptr [eax], dl
    c.esi = Pop(c);  // 00132AA2 pop esi
    return Ret(c);  // 00132AA3 ret
}

// Mission_Call128430_Undef (00132B40): forwards to 0x128430 with the undefined vector and the undefined value 0x922EA4
void Mission_Call128430_Undef(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00132B40 sub esp, 0x0C
    c.eax = R32(0x922EA4u);  // 00132B43 mov eax, [0x00922EA4]
    LoadSS(c, 0, R32(0x922EB8u));  // 00132B48 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 00132B50 push eax
    c.esp = c.esp - 0xCu;  // 00132B51 sub esp, 0x0C
    c.ecx = c.esp;  // 00132B54 mov ecx, esp
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00132B56 movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 00132B5C mov edx, [esp+0x10]
    W32(c.ecx, c.edx);  // 00132B60 mov [ecx], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00132B62 movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 00132B68 mov eax, [esp+0x14]
    W32(c.ecx + 0x4u, c.eax);  // 00132B6C mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x30u);  // 00132B6F mov eax, [esp+0x30]
    Push(c, c.eax);  // 00132B73 push eax
    c.eax = R32(c.esp + 0x2Cu);  // 00132B74 mov eax, [esp+0x2C]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00132B78 movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 00132B7E mov edx, [esp+0x1C]
    W32(c.ecx + 0x8u, c.edx);  // 00132B82 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x28u);  // 00132B85 mov edx, [esp+0x28]
    c.esp = c.esp - 0xCu;  // 00132B89 sub esp, 0x0C
    c.ecx = c.esp;  // 00132B8C mov ecx, esp
    W32(c.ecx, c.edx);  // 00132B8E mov [ecx], edx
    c.edx = R32(c.esp + 0x3Cu);  // 00132B90 mov edx, [esp+0x3C]
    W32(c.ecx + 0x4u, c.eax);  // 00132B94 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 00132B97 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00132B98 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x34u);  // 00132B9B mov ecx, [esp+0x34]
    c.eax = c.esp;  // 00132B9F mov eax, esp
    W32(c.eax, c.ecx);  // 00132BA1 mov [eax], ecx
    CallAt(c, 0x00128430, 0x00132BA8);  // 00132BA3 call 0x00128430
    c.esp = c.esp + 0x30u;  // 00132BA8 add esp, 0x30
    return Ret(c);  // 00132BAB ret
}

// Mission_Call128430_EntPos (00132BB0): reads a vector from the entity (0x92261C) and forwards it to 0x128430 with the undefined value 0x922EA4
void Mission_Call128430_EntPos(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00132BB0 push 0xFFFFFFFF
    Push(c, 0x36B9E0u);  // 00132BB2 push 0x36B9E0
    c.eax = R32(c.fs_base);  // 00132BB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00132BBD push eax
    W32(c.fs_base, c.esp);  // 00132BBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00132BC5 sub esp, 0x0C
    Push(c, c.esi);  // 00132BC8 push esi
    LoadSS(c, 0, R32(0x922EB8u));  // 00132BC9 movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x20u);  // 00132BD1 mov esi, [esp+0x20]
    c.eax = c.esp + 0x34u;  // 00132BD5 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00132BD9 push eax
    c.ecx = c.esp + 0x8u;  // 00132BDA lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00132BDE push ecx
    Push(c, c.esi);  // 00132BDF push esi
    W32(c.esp + 0x24u, 0x0u);  // 00132BE0 mov dword ptr [esp+0x24], 0x00
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00132BE8 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00132BEE movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00132BF4 movss [esp+0x18], xmm0
    CallAt(c, R32(0x92261Cu), 0x00132C00);  // 00132BFA call [0x0092261C]
    c.edx = R32(0x922EA4u);  // 00132C00 mov edx, [0x00922EA4]
    c.ecx = R32(c.esp + 0x10u);  // 00132C06 mov ecx, [esp+0x10]
    c.esp = c.esp + 0xCu;  // 00132C0A add esp, 0x0C
    Push(c, c.edx);  // 00132C0D push edx
    c.edx = R32(c.esp + 0xCu);  // 00132C0E mov edx, [esp+0x0C]
    c.esp = c.esp - 0xCu;  // 00132C12 sub esp, 0x0C
    c.eax = c.esp;  // 00132C15 mov eax, esp
    W32(c.eax, c.ecx);  // 00132C17 mov [eax], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00132C19 mov ecx, [esp+0x1C]
    W32(c.eax + 0x4u, c.edx);  // 00132C1D mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x40u);  // 00132C20 mov edx, [esp+0x40]
    W32(c.eax + 0x8u, c.ecx);  // 00132C24 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x34u);  // 00132C27 mov ecx, [esp+0x34]
    Push(c, c.edx);  // 00132C2B push edx
    c.edx = R32(c.esp + 0x3Cu);  // 00132C2C mov edx, [esp+0x3C]
    c.esp = c.esp - 0xCu;  // 00132C30 sub esp, 0x0C
    c.eax = c.esp;  // 00132C33 mov eax, esp
    W32(c.eax, c.ecx);  // 00132C35 mov [eax], ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 00132C37 mov ecx, [esp+0x4C]
    W32(c.eax + 0x4u, c.edx);  // 00132C3B mov [eax+0x04], edx
    Push(c, c.ecx);  // 00132C3E push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00132C3F mov [eax+0x08], ecx
    c.eax = c.esp;  // 00132C42 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00132C44 mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 00132C48 mov [eax], esi
    CallAt(c, 0x00128430, 0x00132C4F);  // 00132C4A call 0x00128430
    c.esp = c.esp + 0x24u;  // 00132C4F add esp, 0x24
    c.ecx = c.esp + 0x34u;  // 00132C52 lea ecx, [esp+0x34]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00132C56 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00132C63);  // 00132C5E call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00132C63 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00132C67 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00132C6E pop esi
    c.esp = c.esp + 0x18u;  // 00132C6F add esp, 0x18
    return Ret(c);  // 00132C72 ret
}

// Mission_Call128430_EntPosArg (00132C80): reads a vector from the entity (0x92261C) and forwards it to 0x128430 with the given value
void Mission_Call128430_EntPosArg(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00132C80 push 0xFFFFFFFF
    Push(c, 0x36B9F2u);  // 00132C82 push 0x36B9F2
    c.eax = R32(c.fs_base);  // 00132C87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00132C8D push eax
    W32(c.fs_base, c.esp);  // 00132C8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00132C95 sub esp, 0x0C
    Push(c, c.esi);  // 00132C98 push esi
    LoadSS(c, 0, R32(0x922EB8u));  // 00132C99 movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x20u);  // 00132CA1 mov esi, [esp+0x20]
    c.eax = c.esp + 0x34u;  // 00132CA5 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00132CA9 push eax
    c.ecx = c.esp + 0x8u;  // 00132CAA lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00132CAE push ecx
    Push(c, c.esi);  // 00132CAF push esi
    W32(c.esp + 0x24u, 0x0u);  // 00132CB0 mov dword ptr [esp+0x24], 0x00
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00132CB8 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00132CBE movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00132CC4 movss [esp+0x18], xmm0
    CallAt(c, R32(0x92261Cu), 0x00132CD0);  // 00132CCA call [0x0092261C]
    c.edx = R32(c.esp + 0x44u);  // 00132CD0 mov edx, [esp+0x44]
    c.ecx = R32(c.esp + 0x10u);  // 00132CD4 mov ecx, [esp+0x10]
    c.esp = c.esp + 0xCu;  // 00132CD8 add esp, 0x0C
    Push(c, c.edx);  // 00132CDB push edx
    c.edx = R32(c.esp + 0xCu);  // 00132CDC mov edx, [esp+0x0C]
    c.esp = c.esp - 0xCu;  // 00132CE0 sub esp, 0x0C
    c.eax = c.esp;  // 00132CE3 mov eax, esp
    W32(c.eax, c.ecx);  // 00132CE5 mov [eax], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00132CE7 mov ecx, [esp+0x1C]
    W32(c.eax + 0x4u, c.edx);  // 00132CEB mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x40u);  // 00132CEE mov edx, [esp+0x40]
    W32(c.eax + 0x8u, c.ecx);  // 00132CF2 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x34u);  // 00132CF5 mov ecx, [esp+0x34]
    Push(c, c.edx);  // 00132CF9 push edx
    c.edx = R32(c.esp + 0x3Cu);  // 00132CFA mov edx, [esp+0x3C]
    c.esp = c.esp - 0xCu;  // 00132CFE sub esp, 0x0C
    c.eax = c.esp;  // 00132D01 mov eax, esp
    W32(c.eax, c.ecx);  // 00132D03 mov [eax], ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 00132D05 mov ecx, [esp+0x4C]
    W32(c.eax + 0x4u, c.edx);  // 00132D09 mov [eax+0x04], edx
    Push(c, c.ecx);  // 00132D0C push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00132D0D mov [eax+0x08], ecx
    c.eax = c.esp;  // 00132D10 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00132D12 mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 00132D16 mov [eax], esi
    CallAt(c, 0x00128430, 0x00132D1D);  // 00132D18 call 0x00128430
    c.esp = c.esp + 0x24u;  // 00132D1D add esp, 0x24
    c.ecx = c.esp + 0x34u;  // 00132D20 lea ecx, [esp+0x34]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00132D24 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00132D31);  // 00132D2C call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00132D31 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00132D35 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00132D3C pop esi
    c.esp = c.esp + 0x18u;  // 00132D3D add esp, 0x18
    return Ret(c);  // 00132D40 ret
}

// Mission_Call128430 (00132D50): forwards two vectors to 0x128430 with the undefined value 0x922EA4
void Mission_Call128430(X86Context& c) {
    c.eax = R32(0x922EA4u);  // 00132D50 mov eax, [0x00922EA4]
    c.edx = R32(c.esp + 0x18u);  // 00132D55 mov edx, [esp+0x18]
    Push(c, c.eax);  // 00132D59 push eax
    c.eax = R32(c.esp + 0x20u);  // 00132D5A mov eax, [esp+0x20]
    c.esp = c.esp - 0xCu;  // 00132D5E sub esp, 0x0C
    c.ecx = c.esp;  // 00132D61 mov ecx, esp
    W32(c.ecx, c.edx);  // 00132D63 mov [ecx], edx
    c.edx = R32(c.esp + 0x30u);  // 00132D65 mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 00132D69 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x24u);  // 00132D6C mov eax, [esp+0x24]
    W32(c.ecx + 0x8u, c.edx);  // 00132D70 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x18u);  // 00132D73 mov edx, [esp+0x18]
    Push(c, c.eax);  // 00132D77 push eax
    c.eax = R32(c.esp + 0x20u);  // 00132D78 mov eax, [esp+0x20]
    c.esp = c.esp - 0xCu;  // 00132D7C sub esp, 0x0C
    c.ecx = c.esp;  // 00132D7F mov ecx, esp
    W32(c.ecx, c.edx);  // 00132D81 mov [ecx], edx
    c.edx = R32(c.esp + 0x30u);  // 00132D83 mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 00132D87 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 00132D8A push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00132D8B mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x28u);  // 00132D8E mov ecx, [esp+0x28]
    c.eax = c.esp;  // 00132D92 mov eax, esp
    W32(c.eax, c.ecx);  // 00132D94 mov [eax], ecx
    CallAt(c, 0x00128430, 0x00132D9B);  // 00132D96 call 0x00128430
    c.esp = c.esp + 0x24u;  // 00132D9B add esp, 0x24
    return Ret(c);  // 00132D9E ret
}

// ScrField_Default_7AB1FDF4_134BE0 (00134BE0): adds key 0x7AB1FDF4 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_7AB1FDF4_134BE0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00134BE0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00134BE4 push esi
    Push(c, c.eax);  // 00134BE5 push eax
    CallAt(c, 0x0011DB20, 0x00134BEB);  // 00134BE6 call 0x0011DB20
    c.esi = c.eax;  // 00134BEB mov esi, eax
    c.esp = c.esp + 0x4u;  // 00134BED add esp, 0x04
    if (c.esi == 0) {  // 00134BF2 jnz 0x00134BF9
        c.esi = 0x922E94u;  // 00134BF4 mov esi, 0x922E94
    }
    Push(c, 0x7AB1FDF4u);  // 00134BF9 push 0x7AB1FDF4
    c.ecx = c.esi;  // 00134BFE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00134C05);  // 00134C00 call 0x0011DB70
    if (c.eax == 0) {  // 00134C07 jnz 0x00134C1B
        c.eax = R32(0x922EC0u);  // 00134C09 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00134C0E push eax
        Push(c, 0x7AB1FDF4u);  // 00134C0F push 0x7AB1FDF4
        c.ecx = c.esi;  // 00134C14 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00134C1B);  // 00134C16 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x14u);  // 00134C1B mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 00134C1F push ecx
    W32(c.eax, 0x1u);  // 00134C20 mov dword ptr [eax], 0x01
    CallAt(c, R32(0x922214u), 0x00134C2C);  // 00134C26 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00134C2C add esp, 0x04
    c.esi = Pop(c);  // 00134C2F pop esi
    return Ret(c);  // 00134C30 ret
}

// ScrField_Default_4D917BA7_134C40 (00134C40): adds key 0x4D917BA7 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_4D917BA7_134C40(X86Context& c) {
    Push(c, c.esi);  // 00134C40 push esi
    c.esi = R32(c.esp + 0x8u);  // 00134C41 mov esi, [esp+0x08]
    Push(c, 0x7FCEC8u);  // 00134C45 push 0x7FCEC8
    Push(c, c.ecx);  // 00134C4A push ecx
    c.eax = c.esp;  // 00134C4B mov eax, esp
    W32(c.eax, c.esi);  // 00134C4D mov [eax], esi
    CallAt(c, 0x0011D930, 0x00134C54);  // 00134C4F call 0x0011D930
    c.esp = c.esp + 0x8u;  // 00134C54 add esp, 0x08
    Push(c, 0x83A9B4u);  // 00134C57 push 0x83A9B4
    Push(c, c.ecx);  // 00134C5C push ecx
    c.eax = c.esp;  // 00134C5D mov eax, esp
    W32(c.eax, c.esi);  // 00134C5F mov [eax], esi
    CallAt(c, 0x0011E750, 0x00134C66);  // 00134C61 call 0x0011E750
    Push(c, c.esi);  // 00134C66 push esi
    CallAt(c, 0x0011DB20, 0x00134C6C);  // 00134C67 call 0x0011DB20
    c.esi = c.eax;  // 00134C6C mov esi, eax
    c.esp = c.esp + 0xCu;  // 00134C6E add esp, 0x0C
    if (c.esi == 0) {  // 00134C73 jnz 0x00134C7A
        c.esi = 0x922E94u;  // 00134C75 mov esi, 0x922E94
    }
    Push(c, 0x4D917BA7u);  // 00134C7A push 0x4D917BA7
    c.ecx = c.esi;  // 00134C7F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00134C86);  // 00134C81 call 0x0011DB70
    if (c.eax == 0) {  // 00134C88 jnz 0x00134C9C
        c.eax = R32(0x922EC0u);  // 00134C8A mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00134C8F push eax
        Push(c, 0x4D917BA7u);  // 00134C90 push 0x4D917BA7
        c.ecx = c.esi;  // 00134C95 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00134C9C);  // 00134C97 call 0x0011EA10
    }
    W32(c.eax, 0x1u);  // 00134C9C mov dword ptr [eax], 0x01
    c.esi = Pop(c);  // 00134CA2 pop esi
    return Ret(c);  // 00134CA3 ret
}

// ScrField_Default_2F68C7A5 (00134E60): adds key 0x2F68C7A5 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_2F68C7A5(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00134E60 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00134E64 push esi
    Push(c, c.eax);  // 00134E65 push eax
    CallAt(c, 0x0011DB20, 0x00134E6B);  // 00134E66 call 0x0011DB20
    c.esi = c.eax;  // 00134E6B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00134E6D add esp, 0x04
    if (c.esi == 0) {  // 00134E72 jnz 0x00134E79
        c.esi = 0x922E94u;  // 00134E74 mov esi, 0x922E94
    }
    Push(c, 0x2F68C7A5u);  // 00134E79 push 0x2F68C7A5
    c.ecx = c.esi;  // 00134E7E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00134E85);  // 00134E80 call 0x0011DB70
    if (c.eax == 0) {  // 00134E87 jnz 0x00134E9E
        c.ecx = c.esp + 0x8u;  // 00134E89 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00134E8D push ecx
        Push(c, 0x2F68C7A5u);  // 00134E8E push 0x2F68C7A5
        c.ecx = c.esi;  // 00134E93 mov ecx, esi
        W32(c.esp + 0x10u, c.eax);  // 00134E95 mov [esp+0x10], eax
        CallAt(c, 0x00458E10, 0x00134E9E);  // 00134E99 call 0x00458E10
    }
    c.edx = R32(c.eax);  // 00134E9E mov edx, [eax]
    Push(c, 0xDC26D84Cu);  // 00134EA0 push 0xDC26D84C
    Push(c, c.edx);  // 00134EA5 push edx
    CallAt(c, R32(0x922584u), 0x00134EAC);  // 00134EA6 call [0x00922584]
    c.esp = c.esp + 0x8u;  // 00134EAC add esp, 0x08
    c.esi = Pop(c);  // 00134EAF pop esi
    return Ret(c);  // 00134EB0 ret
}

// Mission_StartThread128F90 (00135130): starts 0x128F90 as a script thread on the entity (0x11A910)
void Mission_StartThread128F90(X86Context& c) {
    Push(c, c.ecx);  // 00135130 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 00135131 mov ecx, [esp+0x08]
    c.eax = c.esp;  // 00135135 mov eax, esp
    Push(c, 0x128F90u);  // 00135137 push 0x128F90
    Push(c, 0x0u);  // 0013513C push 0x00
    Push(c, 0x0u);  // 0013513E push 0x00
    Push(c, 0x0u);  // 00135140 push 0x00
    Push(c, 0x0u);  // 00135142 push 0x00
    W32(c.eax, c.ecx);  // 00135144 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0013514B);  // 00135146 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0013514B add esp, 0x18
    return Ret(c);  // 0013514E ret
}

// ScrField_Default_E0B632E1 (00135150): adds key 0xE0B632E1 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_E0B632E1(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00135150 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00135154 push esi
    Push(c, c.eax);  // 00135155 push eax
    CallAt(c, 0x0011DB20, 0x0013515B);  // 00135156 call 0x0011DB20
    c.esi = c.eax;  // 0013515B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0013515D add esp, 0x04
    if (c.esi == 0) {  // 00135162 jnz 0x00135169
        c.esi = 0x922E94u;  // 00135164 mov esi, 0x922E94
    }
    Push(c, 0xE0B632E1u);  // 00135169 push 0xE0B632E1
    c.ecx = c.esi;  // 0013516E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00135175);  // 00135170 call 0x0011DB70
    if (c.eax == 0) {  // 00135177 jnz 0x00135186
        Push(c, c.eax);  // 00135179 push eax
        Push(c, 0xE0B632E1u);  // 0013517A push 0xE0B632E1
        c.ecx = c.esi;  // 0013517F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00135186);  // 00135181 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00135186 pop esi
    return Ret(c);  // 00135187 ret
}

// ScrField_IsSet_E0B632E1 (00135190): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xE0B632E1 there holds a defined value
void ScrField_IsSet_E0B632E1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00135190 push esi
    c.esi = R32(c.esp + 0xCu);  // 00135191 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00135195 push esi
    CallAt(c, R32(0x922214u), 0x0013519C);  // 00135196 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0013519C add esp, 0x04
    if (c.eax != 0) {  // 001351A1 jz 0x001351B0
        Push(c, c.esi);  // 001351A3 push esi
        CallAt(c, 0x0011DB20, 0x001351A9);  // 001351A4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001351A9 add esp, 0x04
        if (c.eax != 0) goto loc_001351B9;  // 001351AE jnz 0x001351B9
    }
    c.eax = R32(c.esp + 0x8u);  // 001351B0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001351B4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001351B7 pop esi
    return Ret(c);  // 001351B8 ret
loc_001351B9:
    Push(c, 0xE0B632E1u);  // 001351B9 push 0xE0B632E1
    c.ecx = c.eax;  // 001351BE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001351C5);  // 001351C0 call 0x0011DB70
    if (c.eax != 0) {  // 001351C7 jz 0x001351D8
        c.eax = R32(c.eax);  // 001351C9 mov eax, [eax]
        ua = c.eax;
        c.eax = R32(c.esp + 0x8u);  // 001351CD mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001351D1 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001351D4 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001351D6 pop esi
        return Ret(c);  // 001351D7 ret
    }
    c.eax = 0u;  // 001351D8 xor eax, eax
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 001351DC mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001351E0 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001351E3 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001351E5 pop esi
    return Ret(c);  // 001351E6 ret
}

// ScrField_Default_E0B632E2 (001351F0): adds key 0xE0B632E2 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_E0B632E2(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001351F0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001351F4 push esi
    Push(c, c.eax);  // 001351F5 push eax
    CallAt(c, 0x0011DB20, 0x001351FB);  // 001351F6 call 0x0011DB20
    c.esi = c.eax;  // 001351FB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001351FD add esp, 0x04
    if (c.esi == 0) {  // 00135202 jnz 0x00135209
        c.esi = 0x922E94u;  // 00135204 mov esi, 0x922E94
    }
    Push(c, 0xE0B632E2u);  // 00135209 push 0xE0B632E2
    c.ecx = c.esi;  // 0013520E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00135215);  // 00135210 call 0x0011DB70
    if (c.eax == 0) {  // 00135217 jnz 0x00135226
        Push(c, c.eax);  // 00135219 push eax
        Push(c, 0xE0B632E2u);  // 0013521A push 0xE0B632E2
        c.ecx = c.esi;  // 0013521F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00135226);  // 00135221 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00135226 pop esi
    return Ret(c);  // 00135227 ret
}

// ScrField_IsSet_E0B632E2 (00135230): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xE0B632E2 there holds a defined value
void ScrField_IsSet_E0B632E2(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00135230 push esi
    c.esi = R32(c.esp + 0xCu);  // 00135231 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00135235 push esi
    CallAt(c, R32(0x922214u), 0x0013523C);  // 00135236 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0013523C add esp, 0x04
    if (c.eax != 0) {  // 00135241 jz 0x00135250
        Push(c, c.esi);  // 00135243 push esi
        CallAt(c, 0x0011DB20, 0x00135249);  // 00135244 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00135249 add esp, 0x04
        if (c.eax != 0) goto loc_00135259;  // 0013524E jnz 0x00135259
    }
    c.eax = R32(c.esp + 0x8u);  // 00135250 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00135254 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00135257 pop esi
    return Ret(c);  // 00135258 ret
loc_00135259:
    Push(c, 0xE0B632E2u);  // 00135259 push 0xE0B632E2
    c.ecx = c.eax;  // 0013525E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00135265);  // 00135260 call 0x0011DB70
    if (c.eax != 0) {  // 00135267 jz 0x00135278
        c.eax = R32(c.eax);  // 00135269 mov eax, [eax]
        ua = c.eax;
        c.eax = R32(c.esp + 0x8u);  // 0013526D mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00135271 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00135274 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00135276 pop esi
        return Ret(c);  // 00135277 ret
    }
    c.eax = 0u;  // 00135278 xor eax, eax
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0013527C mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00135280 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00135283 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00135285 pop esi
    return Ret(c);  // 00135286 ret
}

// ScrField_Default_9AF3E4C4 (00135290): adds key 0x9AF3E4C4 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_9AF3E4C4(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00135290 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00135294 push esi
    Push(c, c.eax);  // 00135295 push eax
    CallAt(c, 0x0011DB20, 0x0013529B);  // 00135296 call 0x0011DB20
    c.esi = c.eax;  // 0013529B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0013529D add esp, 0x04
    if (c.esi == 0) {  // 001352A2 jnz 0x001352A9
        c.esi = 0x922E94u;  // 001352A4 mov esi, 0x922E94
    }
    Push(c, 0x9AF3E4C4u);  // 001352A9 push 0x9AF3E4C4
    c.ecx = c.esi;  // 001352AE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001352B5);  // 001352B0 call 0x0011DB70
    if (c.eax == 0) {  // 001352B7 jnz 0x001352C6
        Push(c, c.eax);  // 001352B9 push eax
        Push(c, 0x9AF3E4C4u);  // 001352BA push 0x9AF3E4C4
        c.ecx = c.esi;  // 001352BF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001352C6);  // 001352C1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001352C6 pop esi
    return Ret(c);  // 001352C7 ret
}

// ScrField_IsSet_9AF3E4C4 (001352D0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x9AF3E4C4 there holds a defined value
void ScrField_IsSet_9AF3E4C4(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 001352D0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001352D1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001352D5 push esi
    CallAt(c, R32(0x922214u), 0x001352DC);  // 001352D6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001352DC add esp, 0x04
    if (c.eax != 0) {  // 001352E1 jz 0x001352F0
        Push(c, c.esi);  // 001352E3 push esi
        CallAt(c, 0x0011DB20, 0x001352E9);  // 001352E4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001352E9 add esp, 0x04
        if (c.eax != 0) goto loc_001352F9;  // 001352EE jnz 0x001352F9
    }
    c.eax = R32(c.esp + 0x8u);  // 001352F0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001352F4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001352F7 pop esi
    return Ret(c);  // 001352F8 ret
loc_001352F9:
    Push(c, 0x9AF3E4C4u);  // 001352F9 push 0x9AF3E4C4
    c.ecx = c.eax;  // 001352FE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00135305);  // 00135300 call 0x0011DB70
    if (c.eax != 0) {  // 00135307 jz 0x00135318
        c.eax = R32(c.eax);  // 00135309 mov eax, [eax]
        ua = c.eax;
        c.eax = R32(c.esp + 0x8u);  // 0013530D mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00135311 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00135314 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00135316 pop esi
        return Ret(c);  // 00135317 ret
    }
    c.eax = 0u;  // 00135318 xor eax, eax
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0013531C mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00135320 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00135323 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00135325 pop esi
    return Ret(c);  // 00135326 ret
}

// ScrField_Default_38B194 (00135330): adds key 0x38B194 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_38B194(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00135330 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00135334 push esi
    Push(c, c.eax);  // 00135335 push eax
    CallAt(c, 0x0011DB20, 0x0013533B);  // 00135336 call 0x0011DB20
    c.esi = c.eax;  // 0013533B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0013533D add esp, 0x04
    if (c.esi == 0) {  // 00135342 jnz 0x00135349
        c.esi = 0x922E94u;  // 00135344 mov esi, 0x922E94
    }
    Push(c, 0x38B194u);  // 00135349 push 0x38B194
    c.ecx = c.esi;  // 0013534E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00135355);  // 00135350 call 0x0011DB70
    if (c.eax == 0) {  // 00135357 jnz 0x00135366
        Push(c, c.eax);  // 00135359 push eax
        Push(c, 0x38B194u);  // 0013535A push 0x38B194
        c.ecx = c.esi;  // 0013535F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00135366);  // 00135361 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00135366 pop esi
    return Ret(c);  // 00135367 ret
}

// ScrField_IsSet_38B194 (00135370): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x38B194 there holds a defined value
void ScrField_IsSet_38B194(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00135370 push esi
    c.esi = R32(c.esp + 0xCu);  // 00135371 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00135375 push esi
    CallAt(c, R32(0x922214u), 0x0013537C);  // 00135376 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0013537C add esp, 0x04
    if (c.eax != 0) {  // 00135381 jz 0x00135390
        Push(c, c.esi);  // 00135383 push esi
        CallAt(c, 0x0011DB20, 0x00135389);  // 00135384 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00135389 add esp, 0x04
        if (c.eax != 0) goto loc_00135399;  // 0013538E jnz 0x00135399
    }
    c.eax = R32(c.esp + 0x8u);  // 00135390 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00135394 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00135397 pop esi
    return Ret(c);  // 00135398 ret
loc_00135399:
    Push(c, 0x38B194u);  // 00135399 push 0x38B194
    c.ecx = c.eax;  // 0013539E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001353A5);  // 001353A0 call 0x0011DB70
    if (c.eax != 0) {  // 001353A7 jz 0x001353B8
        c.eax = R32(c.eax);  // 001353A9 mov eax, [eax]
        ua = c.eax;
        c.eax = R32(c.esp + 0x8u);  // 001353AD mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001353B1 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001353B4 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001353B6 pop esi
        return Ret(c);  // 001353B7 ret
    }
    c.eax = 0u;  // 001353B8 xor eax, eax
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 001353BC mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001353C0 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001353C3 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001353C5 pop esi
    return Ret(c);  // 001353C6 ret
}

// ScrField_Default_2D7DB3F6 (001353D0): adds key 0x2D7DB3F6 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_2D7DB3F6(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001353D0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001353D4 push esi
    Push(c, c.eax);  // 001353D5 push eax
    CallAt(c, 0x0011DB20, 0x001353DB);  // 001353D6 call 0x0011DB20
    c.esi = c.eax;  // 001353DB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001353DD add esp, 0x04
    if (c.esi == 0) {  // 001353E2 jnz 0x001353E9
        c.esi = 0x922E94u;  // 001353E4 mov esi, 0x922E94
    }
    Push(c, 0x2D7DB3F6u);  // 001353E9 push 0x2D7DB3F6
    c.ecx = c.esi;  // 001353EE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001353F5);  // 001353F0 call 0x0011DB70
    if (c.eax == 0) {  // 001353F7 jnz 0x00135406
        Push(c, c.eax);  // 001353F9 push eax
        Push(c, 0x2D7DB3F6u);  // 001353FA push 0x2D7DB3F6
        c.ecx = c.esi;  // 001353FF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00135406);  // 00135401 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00135406 pop esi
    return Ret(c);  // 00135407 ret
}

// ScrField_IsSet_2D7DB3F6 (00135410): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x2D7DB3F6 there holds a defined value
void ScrField_IsSet_2D7DB3F6(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00135410 push esi
    c.esi = R32(c.esp + 0xCu);  // 00135411 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00135415 push esi
    CallAt(c, R32(0x922214u), 0x0013541C);  // 00135416 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0013541C add esp, 0x04
    if (c.eax != 0) {  // 00135421 jz 0x00135430
        Push(c, c.esi);  // 00135423 push esi
        CallAt(c, 0x0011DB20, 0x00135429);  // 00135424 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00135429 add esp, 0x04
        if (c.eax != 0) goto loc_00135439;  // 0013542E jnz 0x00135439
    }
    c.eax = R32(c.esp + 0x8u);  // 00135430 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00135434 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00135437 pop esi
    return Ret(c);  // 00135438 ret
loc_00135439:
    Push(c, 0x2D7DB3F6u);  // 00135439 push 0x2D7DB3F6
    c.ecx = c.eax;  // 0013543E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00135445);  // 00135440 call 0x0011DB70
    if (c.eax != 0) {  // 00135447 jz 0x00135458
        c.eax = R32(c.eax);  // 00135449 mov eax, [eax]
        ua = c.eax;
        c.eax = R32(c.esp + 0x8u);  // 0013544D mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00135451 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00135454 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00135456 pop esi
        return Ret(c);  // 00135457 ret
    }
    c.eax = 0u;  // 00135458 xor eax, eax
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0013545C mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00135460 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00135463 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00135465 pop esi
    return Ret(c);  // 00135466 ret
}

// Array_PickRandom (00135470): picks a random element of a script array (0x92222C, grown by 0x17BCA0 when short) and frees the array (0x2F5E10)
void Array_PickRandom(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00135470 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00135476 push 0xFFFFFFFF
    Push(c, 0x36BAFCu);  // 00135478 push 0x36BAFC
    Push(c, c.eax);  // 0013547D push eax
    W32(c.fs_base, c.esp);  // 0013547E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00135485 push esi
    Push(c, c.edi);  // 00135486 push edi
    c.edi = R32(c.esp + 0x24u);  // 00135487 mov edi, [esp+0x24]
    Push(c, c.edi);  // 0013548B push edi
    W32(c.esp + 0x14u, 0x0u);  // 0013548C mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x92222Cu), 0x0013549A);  // 00135494 call [0x0092222C]
    c.esi = c.eax;  // 0013549A mov esi, eax
    c.esp = c.esp + 0x4u;  // 0013549C add esp, 0x04
    if (c.esi >= c.edi) {  // 001354A1 jb 0x001354B4
        c.eax = c.esi + 0x4u;  // 001354A3 lea eax, [esi+0x04]
        Push(c, c.eax);  // 001354A6 push eax
        c.ecx = c.esi + 0x1u;  // 001354A7 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 001354AA push ecx
        c.ecx = c.esp + 0x24u;  // 001354AB lea ecx, [esp+0x24]
        CallAt(c, 0x0017BCA0, 0x001354B4);  // 001354AF call 0x0017BCA0
    }
    c.eax = R32(c.esp + 0x1Cu);  // 001354B4 mov eax, [esp+0x1C]
    ua = c.eax;
    c.edx = R32(c.eax + c.esi * 4);  // 001354BA mov edx, [eax+esi*4]
    c.ecx = c.eax + c.esi * 4;  // 001354BD lea ecx, [eax+esi*4]
    c.esi = R32(c.esp + 0x18u);  // 001354C0 mov esi, [esp+0x18]
    W32(c.esi, c.edx);  // 001354C4 mov [esi], edx
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 001354C6 mov dword ptr [esp+0x10], 0xFFFFFFFF
    if (ua != 0) {  // 001354CE jz 0x001354D9
        Push(c, c.eax);  // 001354D0 push eax
        CallAt(c, 0x002F5E10, 0x001354D6);  // 001354D1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001354D6 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 001354D9 mov ecx, [esp+0x08]
    c.edi = Pop(c);  // 001354DD pop edi
    c.eax = c.esi;  // 001354DE mov eax, esi
    W32(c.fs_base, c.ecx);  // 001354E0 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 001354E7 pop esi
    c.esp = c.esp + 0xCu;  // 001354E8 add esp, 0x0C
    return Ret(c);  // 001354EB ret
}

// Array_SetFlag0 (001354F0): calls 0x922790 with 0 on each element of a script array and frees it
void Array_SetFlag0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 001354F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001354F6 push 0xFFFFFFFF
    Push(c, 0x36BB0Eu);  // 001354F8 push 0x36BB0E
    Push(c, c.eax);  // 001354FD push eax
    W32(c.fs_base, c.esp);  // 001354FE mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 00135505 push ebx
    Push(c, c.esi);  // 00135506 push esi
    Push(c, c.edi);  // 00135507 push edi
    c.edi = R32(c.esp + 0x24u);  // 00135508 mov edi, [esp+0x24]
    c.ebx = R32(c.esp + 0x1Cu);  // 0013550C mov ebx, [esp+0x1C]
    c.eax = 0u;  // 00135510 xor eax, eax
    c.esi = 0u;  // 00135512 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 00135516 setnle al
    W32(c.esp + 0x14u, 0x0u);  // 00135519 mov dword ptr [esp+0x14], 0x00
    if (c.eax == 0) goto loc_0013555D;  // 00135523 jz 0x0013555D
loc_00135525:
    if (c.esi >= c.edi) {  // 00135527 jb 0x00135542
        c.eax = c.esi + 0x1u;  // 00135529 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0013552C lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0013552F push ecx
        Push(c, c.eax);  // 00135530 push eax
        c.ecx = c.esp + 0x24u;  // 00135531 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x0013553A);  // 00135535 call 0x00015A90
        c.ebx = R32(c.esp + 0x1Cu);  // 0013553A mov ebx, [esp+0x1C]
        c.edi = R32(c.esp + 0x24u);  // 0013553E mov edi, [esp+0x24]
    }
    c.eax = R32(c.ebx + c.esi * 4);  // 00135542 mov eax, [ebx+esi*4]
    Push(c, 0x0u);  // 00135545 push 0x00
    Push(c, c.eax);  // 00135547 push eax
    CallAt(c, R32(0x922790u), 0x0013554E);  // 00135548 call [0x00922790]
    c.esp = c.esp + 0x8u;  // 0013554E add esp, 0x08
    c.esi = c.esi + 1u;  // 00135551 inc esi
    c.eax = 0u;  // 00135552 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 00135556 setl al
    if (c.eax != 0) goto loc_00135525;  // 0013555B jnz 0x00135525
loc_0013555D:
    ua = c.ebx;
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0013555F mov dword ptr [esp+0x14], 0xFFFFFFFF
    if (ua != 0) {  // 00135567 jz 0x00135572
        Push(c, c.ebx);  // 00135569 push ebx
        CallAt(c, 0x002F5E10, 0x0013556F);  // 0013556A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0013556F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xCu);  // 00135572 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 00135576 pop edi
    c.esi = Pop(c);  // 00135577 pop esi
    W32(c.fs_base, c.ecx);  // 00135578 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0013557F pop ebx
    c.esp = c.esp + 0xCu;  // 00135580 add esp, 0x0C
    return Ret(c);  // 00135583 ret
}

// Array_SetFlag1 (00135590): calls 0x922790 with 1 on each element of a script array and frees it
void Array_SetFlag1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00135590 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00135596 push 0xFFFFFFFF
    Push(c, 0x36BB20u);  // 00135598 push 0x36BB20
    Push(c, c.eax);  // 0013559D push eax
    W32(c.fs_base, c.esp);  // 0013559E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 001355A5 push ebx
    Push(c, c.esi);  // 001355A6 push esi
    Push(c, c.edi);  // 001355A7 push edi
    c.edi = R32(c.esp + 0x24u);  // 001355A8 mov edi, [esp+0x24]
    c.ebx = R32(c.esp + 0x1Cu);  // 001355AC mov ebx, [esp+0x1C]
    c.eax = 0u;  // 001355B0 xor eax, eax
    c.esi = 0u;  // 001355B2 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 001355B6 setnle al
    W32(c.esp + 0x14u, 0x0u);  // 001355B9 mov dword ptr [esp+0x14], 0x00
    if (c.eax == 0) goto loc_001355FD;  // 001355C3 jz 0x001355FD
loc_001355C5:
    if (c.esi >= c.edi) {  // 001355C7 jb 0x001355E2
        c.eax = c.esi + 0x1u;  // 001355C9 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 001355CC lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 001355CF push ecx
        Push(c, c.eax);  // 001355D0 push eax
        c.ecx = c.esp + 0x24u;  // 001355D1 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x001355DA);  // 001355D5 call 0x00015A90
        c.ebx = R32(c.esp + 0x1Cu);  // 001355DA mov ebx, [esp+0x1C]
        c.edi = R32(c.esp + 0x24u);  // 001355DE mov edi, [esp+0x24]
    }
    c.eax = R32(c.ebx + c.esi * 4);  // 001355E2 mov eax, [ebx+esi*4]
    Push(c, 0x1u);  // 001355E5 push 0x01
    Push(c, c.eax);  // 001355E7 push eax
    CallAt(c, R32(0x922790u), 0x001355EE);  // 001355E8 call [0x00922790]
    c.esp = c.esp + 0x8u;  // 001355EE add esp, 0x08
    c.esi = c.esi + 1u;  // 001355F1 inc esi
    c.eax = 0u;  // 001355F2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 001355F6 setl al
    if (c.eax != 0) goto loc_001355C5;  // 001355FB jnz 0x001355C5
loc_001355FD:
    ua = c.ebx;
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 001355FF mov dword ptr [esp+0x14], 0xFFFFFFFF
    if (ua != 0) {  // 00135607 jz 0x00135612
        Push(c, c.ebx);  // 00135609 push ebx
        CallAt(c, 0x002F5E10, 0x0013560F);  // 0013560A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0013560F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xCu);  // 00135612 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 00135616 pop edi
    c.esi = Pop(c);  // 00135617 pop esi
    W32(c.fs_base, c.ecx);  // 00135618 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0013561F pop ebx
    c.esp = c.esp + 0xCu;  // 00135620 add esp, 0x0C
    return Ret(c);  // 00135623 ret
}

// Mission_WaitForMessage (00135630): waits for a message (0x4B14F0) until its key (0x11D8B0) is 0x199A4, 0x9AA82FEE, 0xCC5542AD or the given key (an empty one taken as 0x7F9E88)
void Mission_WaitForMessage(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00135630 push 0xFFFFFFFF
    Push(c, 0x36BB32u);  // 00135632 push 0x36BB32
    c.eax = R32(c.fs_base);  // 00135637 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0013563D push eax
    W32(c.fs_base, c.esp);  // 0013563E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00135645 push ecx
    Push(c, c.ebx);  // 00135646 push ebx
    Push(c, c.esi);  // 00135647 push esi
    Push(c, c.edi);  // 00135648 push edi
    Push(c, 0x0u);  // 00135649 push 0x00
    c.ecx = c.esp + 0x10u;  // 0013564B lea ecx, [esp+0x10]
    CallAt(c, 0x0011D5D0, 0x00135654);  // 0013564F call 0x0011D5D0
    c.ebx = R32(c.esp + 0x28u);  // 00135654 mov ebx, [esp+0x28]
    c.esi = R32(c.esp + 0x24u);  // 00135658 mov esi, [esp+0x24]
    c.edi = R32(c.esp + 0x20u);  // 0013565C mov edi, [esp+0x20]
    W32(c.esp + 0x18u, 0x0u);  // 00135660 mov dword ptr [esp+0x18], 0x00
loc_00135668:
    c.eax = c.esp + 0xCu;  // 00135668 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0013566C push eax
    Push(c, c.esi);  // 0013566D push esi
    Push(c, c.ecx);  // 0013566E push ecx
    c.eax = c.esp;  // 0013566F mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00135671 mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 00135675 mov [eax], edi
    CallAt(c, 0x004B14F0, 0x0013567C);  // 00135677 call 0x004B14F0
    c.eax = R32(c.esp + 0x18u);  // 0013567C mov eax, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 00135680 add esp, 0x0C
    if (c.eax == 0) {  // 00135685 jnz 0x00135695
        Push(c, 0x7F9E88u);  // 00135687 push 0x7F9E88
        c.ecx = c.esp + 0x10u;  // 0013568C lea ecx, [esp+0x10]
        CallAt(c, 0x0011DD20, 0x00135695);  // 00135690 call 0x0011DD20
    }
    c.ecx = c.esp + 0xCu;  // 00135695 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00135699 push ecx
    c.edx = c.esp + 0x24u;  // 0013569A lea edx, [esp+0x24]
    Push(c, c.edx);  // 0013569E push edx
    CallAt(c, 0x0011D8B0, 0x001356A4);  // 0013569F call 0x0011D8B0
    c.eax = R32(c.eax);  // 001356A4 mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 001356A6 add esp, 0x08
    if (c.eax == 0x199A4u) goto loc_001356C2;  // 001356AE jz 0x001356C2
    if (c.eax == 0x9AA82FEEu) goto loc_001356C2;  // 001356B5 jz 0x001356C2
    if (c.eax == 0xCC5542ADu) goto loc_001356C2;  // 001356BC jz 0x001356C2
    if (c.eax != c.ebx) goto loc_00135668;  // 001356C0 jnz 0x00135668
loc_001356C2:
    c.ecx = c.esp + 0xCu;  // 001356C2 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 001356C6 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001356D3);  // 001356CE call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 001356D3 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 001356D7 pop edi
    c.esi = Pop(c);  // 001356D8 pop esi
    W32(c.fs_base, c.ecx);  // 001356D9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001356E0 pop ebx
    c.esp = c.esp + 0x10u;  // 001356E1 add esp, 0x10
    return Ret(c);  // 001356E4 ret
}

// Array_ReleaseStrings (00135FB0): releases each script string of an array (0x11D640), frees it (0x2F5E10) and releases the string argument
void Array_ReleaseStrings(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00135FB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00135FB6 push 0xFFFFFFFF
    Push(c, 0x36BB8Au);  // 00135FB8 push 0x36BB8A
    Push(c, c.eax);  // 00135FBD push eax
    W32(c.fs_base, c.esp);  // 00135FBE mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 00135FC5 push ebx
    Push(c, c.esi);  // 00135FC6 push esi
    Push(c, c.edi);  // 00135FC7 push edi
    c.ebx = R32(c.esp + 0x20u);  // 00135FC8 mov ebx, [esp+0x20]
    ua = c.ebx;
    W32(c.esp + 0x14u, 0x0u);  // 00135FCE mov dword ptr [esp+0x14], 0x00
    if (ua == 0) goto loc_00135FFC;  // 00135FD6 jz 0x00135FFC
    c.eax = R32(c.esp + 0x28u);  // 00135FD8 mov eax, [esp+0x28]
    c.edi = c.ebx + c.eax * 4;  // 00135FDC lea edi, [ebx+eax*4]
    ua = c.ebx; ub = c.edi;
    c.esi = c.ebx;  // 00135FE1 mov esi, ebx
    if (ua == ub) goto loc_00135FF3;  // 00135FE3 jz 0x00135FF3
loc_00135FE5:
    c.ecx = c.esi;  // 00135FE5 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00135FEC);  // 00135FE7 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 00135FEC add esi, 0x04
    if (c.esi != c.edi) goto loc_00135FE5;  // 00135FF1 jnz 0x00135FE5
loc_00135FF3:
    Push(c, c.ebx);  // 00135FF3 push ebx
    CallAt(c, 0x002F5E10, 0x00135FF9);  // 00135FF4 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00135FF9 add esp, 0x04
loc_00135FFC:
    c.ecx = c.esp + 0x2Cu;  // 00135FFC lea ecx, [esp+0x2C]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00136000 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0013600D);  // 00136008 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0013600D mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 00136011 pop edi
    c.esi = Pop(c);  // 00136012 pop esi
    W32(c.fs_base, c.ecx);  // 00136013 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0013601A pop ebx
    c.esp = c.esp + 0xCu;  // 0013601B add esp, 0x0C
    return Ret(c);  // 0013601E ret
}

// Array_FreeAndRelease_136020 (00136020): frees the array argument (0x2F5E10) when set and releases the string argument at +0x20
void Array_FreeAndRelease_136020(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00136020 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00136026 push 0xFFFFFFFF
    Push(c, 0x36BB9Cu);  // 00136028 push 0x36BB9C
    Push(c, c.eax);  // 0013602D push eax
    W32(c.fs_base, c.esp);  // 0013602E mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x14u);  // 00136035 mov eax, [esp+0x14]
    ua = c.eax;
    W32(c.esp + 0x8u, 0x0u);  // 0013603B mov dword ptr [esp+0x08], 0x00
    if (ua != 0) {  // 00136043 jz 0x0013604E
        Push(c, c.eax);  // 00136045 push eax
        CallAt(c, 0x002F5E10, 0x0013604B);  // 00136046 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0013604B add esp, 0x04
    }
    c.ecx = c.esp + 0x20u;  // 0013604E lea ecx, [esp+0x20]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 00136052 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0013605F);  // 0013605A call 0x0011D640
    c.ecx = R32(c.esp);  // 0013605F mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 00136062 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 00136069 add esp, 0x0C
    return Ret(c);  // 0013606C ret
}

// Array_FreeAndRelease_136070 (00136070): frees the array argument (0x2F5E10) when set and releases the string argument at +0x2C
void Array_FreeAndRelease_136070(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00136070 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00136076 push 0xFFFFFFFF
    Push(c, 0x36BBAEu);  // 00136078 push 0x36BBAE
    Push(c, c.eax);  // 0013607D push eax
    W32(c.fs_base, c.esp);  // 0013607E mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x14u);  // 00136085 mov eax, [esp+0x14]
    ua = c.eax;
    W32(c.esp + 0x8u, 0x0u);  // 0013608B mov dword ptr [esp+0x08], 0x00
    if (ua != 0) {  // 00136093 jz 0x0013609E
        Push(c, c.eax);  // 00136095 push eax
        CallAt(c, 0x002F5E10, 0x0013609B);  // 00136096 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0013609B add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 0013609E lea ecx, [esp+0x2C]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 001360A2 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001360AF);  // 001360AA call 0x0011D640
    c.ecx = R32(c.esp);  // 001360AF mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 001360B2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 001360B9 add esp, 0x0C
    return Ret(c);  // 001360BC ret
}

// Array_Free (001360C0): frees the array argument (0x2F5E10) when set
void Array_Free(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 001360C0 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 001360C6 jz 0x001360CF
        Push(c, c.eax);  // 001360C8 push eax
        CallAt(c, 0x002F5E10, 0x001360CE);  // 001360C9 call 0x002F5E10
        c.ecx = Pop(c);  // 001360CE pop ecx
    }
    return Ret(c);  // 001360CF ret
}

// Array_FreeAndRelease_1360D0 (001360D0): frees the array argument (0x2F5E10) when set and releases the string argument at +0x38
void Array_FreeAndRelease_1360D0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 001360D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001360D6 push 0xFFFFFFFF
    Push(c, 0x36BBC0u);  // 001360D8 push 0x36BBC0
    Push(c, c.eax);  // 001360DD push eax
    W32(c.fs_base, c.esp);  // 001360DE mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x14u);  // 001360E5 mov eax, [esp+0x14]
    ua = c.eax;
    W32(c.esp + 0x8u, 0x0u);  // 001360EB mov dword ptr [esp+0x08], 0x00
    if (ua != 0) {  // 001360F3 jz 0x001360FE
        Push(c, c.eax);  // 001360F5 push eax
        CallAt(c, 0x002F5E10, 0x001360FB);  // 001360F6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001360FB add esp, 0x04
    }
    c.ecx = c.esp + 0x38u;  // 001360FE lea ecx, [esp+0x38]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 00136102 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0013610F);  // 0013610A call 0x0011D640
    c.ecx = R32(c.esp);  // 0013610F mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 00136112 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 00136119 add esp, 0x0C
    return Ret(c);  // 0013611C ret
}

// Mission_NamedEntSetString46861906 (001367D0): finds the entity by name (0x1366B0) and, when valid (0x922214), sets its key 0x46861906 to the string argument (0x12F990)
void Mission_NamedEntSetString46861906(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001367D0 push 0xFFFFFFFF
    Push(c, 0x36BC32u);  // 001367D2 push 0x36BC32
    c.eax = R32(c.fs_base);  // 001367D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001367DD push eax
    W32(c.fs_base, c.esp);  // 001367DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001367E5 push ecx
    Push(c, c.esi);  // 001367E6 push esi
    Push(c, c.ecx);  // 001367E7 push ecx
    c.eax = c.esp + 0x1Cu;  // 001367E8 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 001367EC mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 001367EE mov [esp+0x08], esp
    Push(c, c.eax);  // 001367F2 push eax
    W32(c.esp + 0x18u, 0x1u);  // 001367F3 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x00136800);  // 001367FB call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 00136800 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00136804 push ecx
    CallAt(c, 0x001366B0, 0x0013680A);  // 00136805 call 0x001366B0
    c.esi = R32(c.esp + 0xCu);  // 0013680A mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0013680E push esi
    CallAt(c, R32(0x922214u), 0x00136815);  // 0013680F call [0x00922214]
    c.esp = c.esp + 0xCu;  // 00136815 add esp, 0x0C
    if (c.eax != 0) {  // 0013681A jz 0x0013683E
        Push(c, c.ecx);  // 0013681C push ecx
        c.edx = c.esp + 0x20u;  // 0013681D lea edx, [esp+0x20]
        c.ecx = c.esp;  // 00136821 mov ecx, esp
        W32(c.esp + 0x8u, c.esp);  // 00136823 mov [esp+0x08], esp
        Push(c, c.edx);  // 00136827 push edx
        CallAt(c, 0x0011D5E0, 0x0013682D);  // 00136828 call 0x0011D5E0
        Push(c, c.ecx);  // 0013682D push ecx
        c.eax = c.esp;  // 0013682E mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 00136830 mov [esp+0x0C], esp
        W32(c.eax, c.esi);  // 00136834 mov [eax], esi
        CallAt(c, 0x0012F990, 0x0013683B);  // 00136836 call 0x0012F990
        c.esp = c.esp + 0x8u;  // 0013683B add esp, 0x08
    }
    c.ecx = c.esp + 0x18u;  // 0013683E lea ecx, [esp+0x18]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 00136842 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0013684C);  // 00136847 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0013684C lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00136850 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0013685D);  // 00136858 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0013685D mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00136861 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00136868 pop esi
    c.esp = c.esp + 0x10u;  // 00136869 add esp, 0x10
    return Ret(c);  // 0013686C ret
}

// Mission_NamedEntSetLevelName (00136870): finds the entity by name (0x1366B0) and, when valid (0x922214), runs ScrField_SetLevelNameAndD60FB3D (0x12FA00) on it
void Mission_NamedEntSetLevelName(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00136870 push 0xFFFFFFFF
    Push(c, 0x36BC44u);  // 00136872 push 0x36BC44
    c.eax = R32(c.fs_base);  // 00136877 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0013687D push eax
    W32(c.fs_base, c.esp);  // 0013687E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00136885 push ecx
    Push(c, c.esi);  // 00136886 push esi
    Push(c, c.ecx);  // 00136887 push ecx
    c.eax = c.esp + 0x1Cu;  // 00136888 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 0013688C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0013688E mov [esp+0x08], esp
    Push(c, c.eax);  // 00136892 push eax
    W32(c.esp + 0x18u, 0x0u);  // 00136893 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x001368A0);  // 0013689B call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 001368A0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 001368A4 push ecx
    CallAt(c, 0x001366B0, 0x001368AA);  // 001368A5 call 0x001366B0
    c.esi = R32(c.esp + 0xCu);  // 001368AA mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001368AE push esi
    CallAt(c, R32(0x922214u), 0x001368B5);  // 001368AF call [0x00922214]
    c.esp = c.esp + 0xCu;  // 001368B5 add esp, 0x0C
    if (c.eax != 0) {  // 001368BA jz 0x001368DA
        c.edx = R32(c.esp + 0x1Cu);  // 001368BC mov edx, [esp+0x1C]
        Push(c, c.ecx);  // 001368C0 push ecx
        c.eax = c.esp;  // 001368C1 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 001368C3 mov [esp+0x08], esp
        Push(c, c.ecx);  // 001368C7 push ecx
        W32(c.eax, c.edx);  // 001368C8 mov [eax], edx
        c.eax = c.esp;  // 001368CA mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 001368CC mov [esp+0x0C], esp
        W32(c.eax, c.esi);  // 001368D0 mov [eax], esi
        CallAt(c, 0x0012FA00, 0x001368D7);  // 001368D2 call 0x0012FA00
        c.esp = c.esp + 0x8u;  // 001368D7 add esp, 0x08
    }
    c.ecx = c.esp + 0x18u;  // 001368DA lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 001368DE mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001368EB);  // 001368E6 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 001368EB mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 001368EF mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 001368F6 pop esi
    c.esp = c.esp + 0x10u;  // 001368F7 add esp, 0x10
    return Ret(c);  // 001368FA ret
}

// Mission_SpawnSetLevelName (00136900): gets entity key 0xD786B4C (0x9221C4) and, when valid (0x922214), runs ScrField_SetLevelNameAndD60FB3D (0x12FA00) on it
void Mission_SpawnSetLevelName(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00136900 push 0xFFFFFFFF
    Push(c, 0x36BC56u);  // 00136902 push 0x36BC56
    c.eax = R32(c.fs_base);  // 00136907 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0013690D push eax
    W32(c.fs_base, c.esp);  // 0013690E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00136915 push ecx
    Push(c, c.esi);  // 00136916 push esi
    Push(c, 0x0u);  // 00136917 push 0x00
    Push(c, 0x0u);  // 00136919 push 0x00
    Push(c, 0x0u);  // 0013691B push 0x00
    c.eax = c.esp + 0x28u;  // 0013691D lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00136921 push 0xD786B4C
    Push(c, c.eax);  // 00136926 push eax
    W32(c.esp + 0x24u, 0x0u);  // 00136927 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x00136935);  // 0013692F call [0x009221C4]
    c.esi = c.eax;  // 00136935 mov esi, eax
    Push(c, c.esi);  // 00136937 push esi
    CallAt(c, R32(0x922214u), 0x0013693E);  // 00136938 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 0013693E add esp, 0x18
    if (c.eax != 0) {  // 00136943 jz 0x00136963
        Push(c, c.ecx);  // 00136945 push ecx
        c.eax = c.esp;  // 00136946 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 00136948 mov [esp+0x08], esp
        Push(c, c.ecx);  // 0013694C push ecx
        c.ecx = R32(c.esp + 0x20u);  // 0013694D mov ecx, [esp+0x20]
        W32(c.eax, c.esi);  // 00136951 mov [eax], esi
        c.eax = c.esp;  // 00136953 mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 00136955 mov [esp+0x0C], esp
        W32(c.eax, c.ecx);  // 00136959 mov [eax], ecx
        CallAt(c, 0x0012FA00, 0x00136960);  // 0013695B call 0x0012FA00
        c.esp = c.esp + 0x8u;  // 00136960 add esp, 0x08
    }
    c.ecx = c.esp + 0x1Cu;  // 00136963 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00136967 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00136974);  // 0013696F call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00136974 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00136978 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0013697F pop esi
    c.esp = c.esp + 0x10u;  // 00136980 add esp, 0x10
    return Ret(c);  // 00136983 ret
}

// Mission_NamedEntShow (00136990): finds the entity by name (0x1366B0) and, when valid (0x922214), sets or clears its flag (0x9228B4 or 0x9228B8)
void Mission_NamedEntShow(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00136990 push 0xFFFFFFFF
    Push(c, 0x36BC68u);  // 00136992 push 0x36BC68
    c.eax = R32(c.fs_base);  // 00136997 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0013699D push eax
    W32(c.fs_base, c.esp);  // 0013699E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001369A5 push ecx
    Push(c, c.esi);  // 001369A6 push esi
    Push(c, c.ecx);  // 001369A7 push ecx
    c.eax = c.esp + 0x1Cu;  // 001369A8 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 001369AC mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 001369AE mov [esp+0x08], esp
    Push(c, c.eax);  // 001369B2 push eax
    W32(c.esp + 0x18u, 0x0u);  // 001369B3 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x001369C0);  // 001369BB call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 001369C0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 001369C4 push ecx
    CallAt(c, 0x001366B0, 0x001369CA);  // 001369C5 call 0x001366B0
    c.esi = R32(c.esp + 0xCu);  // 001369CA mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001369CE push esi
    CallAt(c, R32(0x922214u), 0x001369D5);  // 001369CF call [0x00922214]
    c.esp = c.esp + 0xCu;  // 001369D5 add esp, 0x0C
    if (c.eax == 0) goto loc_001369F6;  // 001369DA jz 0x001369F6
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Cu)));  // 001369DC mov al, byte ptr [esp+0x1C]
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 001369E2 push esi
    if (ua != 0) {  // 001369E3 jz 0x001369ED
        CallAt(c, R32(0x9228B4u), 0x001369EB);  // 001369E5 call [0x009228B4]
        goto loc_001369F3;  // 001369EB jmp 0x001369F3
    }
    CallAt(c, R32(0x9228B8u), 0x001369F3);  // 001369ED call [0x009228B8]
loc_001369F3:
    c.esp = c.esp + 0x4u;  // 001369F3 add esp, 0x04
loc_001369F6:
    c.ecx = c.esp + 0x18u;  // 001369F6 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 001369FA mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00136A07);  // 00136A02 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00136A07 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00136A0B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00136A12 pop esi
    c.esp = c.esp + 0x10u;  // 00136A13 add esp, 0x10
    return Ret(c);  // 00136A16 ret
}

// Mission_NamedEntSetByte (00136A20): finds the entity by name (0x1366B0) and, when valid (0x922214), writes the byte argument to 0x12E6A0's field
void Mission_NamedEntSetByte(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00136A20 push 0xFFFFFFFF
    Push(c, 0x36BC7Au);  // 00136A22 push 0x36BC7A
    c.eax = R32(c.fs_base);  // 00136A27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00136A2D push eax
    W32(c.fs_base, c.esp);  // 00136A2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00136A35 push ecx
    Push(c, c.esi);  // 00136A36 push esi
    Push(c, c.ecx);  // 00136A37 push ecx
    c.eax = c.esp + 0x1Cu;  // 00136A38 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 00136A3C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00136A3E mov [esp+0x08], esp
    Push(c, c.eax);  // 00136A42 push eax
    W32(c.esp + 0x18u, 0x0u);  // 00136A43 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x00136A50);  // 00136A4B call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 00136A50 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00136A54 push ecx
    CallAt(c, 0x001366B0, 0x00136A5A);  // 00136A55 call 0x001366B0
    c.esi = R32(c.esp + 0xCu);  // 00136A5A mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00136A5E push esi
    CallAt(c, R32(0x922214u), 0x00136A65);  // 00136A5F call [0x00922214]
    c.esp = c.esp + 0xCu;  // 00136A65 add esp, 0x0C
    if (c.eax != 0) {  // 00136A6A jz 0x00136A83
        Push(c, c.ecx);  // 00136A6C push ecx
        c.eax = c.esp;  // 00136A6D mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 00136A6F mov [esp+0x08], esp
        W32(c.eax, c.esi);  // 00136A73 mov [eax], esi
        CallAt(c, 0x0012E6A0, 0x00136A7A);  // 00136A75 call 0x0012E6A0
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x20u)));  // 00136A7A mov dl, byte ptr [esp+0x20]
        c.esp = c.esp + 0x4u;  // 00136A7E add esp, 0x04
        W8(c.eax, uint8_t((c.edx & 0xFF)));  // 00136A81 mov byte ptr [eax], dl
    }
    c.ecx = c.esp + 0x18u;  // 00136A83 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00136A87 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00136A94);  // 00136A8F call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00136A94 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00136A98 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00136A9F pop esi
    c.esp = c.esp + 0x10u;  // 00136AA0 add esp, 0x10
    return Ret(c);  // 00136AA3 ret
}

// Mission_NamedEntCall12FF00 (00136C00): finds the entity by name (0x1366B0) and returns 0x12FF00 for it
void Mission_NamedEntCall12FF00(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00136C00 push 0xFFFFFFFF
    Push(c, 0x36BC9Eu);  // 00136C02 push 0x36BC9E
    c.eax = R32(c.fs_base);  // 00136C07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00136C0D push eax
    W32(c.fs_base, c.esp);  // 00136C0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00136C15 sub esp, 0x08
    Push(c, c.esi);  // 00136C18 push esi
    Push(c, c.ecx);  // 00136C19 push ecx
    c.eax = c.esp + 0x24u;  // 00136C1A lea eax, [esp+0x24]
    c.ecx = c.esp;  // 00136C1E mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00136C20 mov [esp+0x08], esp
    Push(c, c.eax);  // 00136C24 push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 00136C25 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D5E0, 0x00136C32);  // 00136C2D call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 00136C32 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00136C36 push ecx
    CallAt(c, 0x001366B0, 0x00136C3C);  // 00136C37 call 0x001366B0
    c.edx = R32(c.esp + 0xCu);  // 00136C3C mov edx, [esp+0x0C]
    c.esi = R32(c.esp + 0x24u);  // 00136C40 mov esi, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 00136C44 add esp, 0x04
    c.eax = c.esp;  // 00136C47 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00136C49 mov [esp+0x0C], esp
    Push(c, c.esi);  // 00136C4D push esi
    W32(c.eax, c.edx);  // 00136C4E mov [eax], edx
    CallAt(c, 0x0012FF00, 0x00136C55);  // 00136C50 call 0x0012FF00
    c.esp = c.esp + 0x8u;  // 00136C55 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 00136C58 lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00136C5C mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00136C69);  // 00136C64 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00136C69 mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 00136C6D mov eax, esi
    W32(c.fs_base, c.ecx);  // 00136C6F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00136C76 pop esi
    c.esp = c.esp + 0x14u;  // 00136C77 add esp, 0x14
    return Ret(c);  // 00136C7A ret
}

// Mission_PickTeamParams2 (001372B0): by the entity's class (0x922DC0: 0x70B89A4 or 0xC1165808, else nothing) picks a model (0x8CF4B0 or 0x8CE5C8) and a height (0x83ECDC or 0x7F5CFC) and calls Mission_Call125290 (0x1308E0) with them
void Mission_PickTeamParams2(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 001372B0 sub esp, 0x0C
    Push(c, c.ebx);  // 001372B3 push ebx
    Push(c, c.esi);  // 001372B4 push esi
    Push(c, c.edi);  // 001372B5 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 001372B6 mov edi, [esp+0x1C]
    Push(c, c.edi);  // 001372BA push edi
    CallAt(c, R32(0x922DC0u), 0x001372C1);  // 001372BB call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001372C1 add esp, 0x04
    if (c.eax == 0x70B89A4u) {  // 001372C9 jnz 0x001372EA
        c.xmm[0] = X86Xmm{};  // 001372CB xorps xmm0, xmm0
        c.esi = R32(0x8CF4B0u);  // 001372CE mov esi, [0x008CF4B0]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 001372D4 movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 001372DA movss [esp+0x10], xmm0
        LoadSS(c, 0, R32(0x83ECDCu));  // 001372E0 movss xmm0, dword ptr [0x0083ECDC]
        goto loc_00137318;  // 001372E8 jmp 0x00137318
    }
    Push(c, c.edi);  // 001372EA push edi
    CallAt(c, R32(0x922DC0u), 0x001372F1);  // 001372EB call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001372F1 add esp, 0x04
    if (c.eax != 0xC1165808u) goto loc_00137368;  // 001372F9 jnz 0x00137368
    c.xmm[0] = X86Xmm{};  // 001372FB xorps xmm0, xmm0
    c.esi = R32(0x8CE5C8u);  // 001372FE mov esi, [0x008CE5C8]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00137304 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0013730A movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x7F5CFCu));  // 00137310 movss xmm0, dword ptr [0x007F5CFC]
loc_00137318:
    c.ebx = R32(c.esp + 0x30u);  // 00137318 mov ebx, [esp+0x30]
    c.eax = R32(c.esp + 0xCu);  // 0013731C mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x10u);  // 00137320 mov ecx, [esp+0x10]
    Push(c, c.ebx);  // 00137324 push ebx
    c.esp = c.esp - 0xCu;  // 00137325 sub esp, 0x0C
    c.ebx = c.esp;  // 00137328 mov ebx, esp
    W32(c.ebx, c.eax);  // 0013732A mov [ebx], eax
    c.eax = R32(c.esp + 0x3Cu);  // 0013732C mov eax, [esp+0x3C]
    W32(c.ebx + 0x4u, c.ecx);  // 00137330 mov [ebx+0x04], ecx
    Push(c, c.esi);  // 00137333 push esi
    Push(c, c.eax);  // 00137334 push eax
    c.eax = R32(c.esp + 0x3Cu);  // 00137335 mov eax, [esp+0x3C]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00137339 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 0013733F mov edx, [esp+0x2C]
    W32(c.ebx + 0x8u, c.edx);  // 00137343 mov [ebx+0x08], edx
    c.edx = R32(c.esp + 0x38u);  // 00137346 mov edx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 0013734A sub esp, 0x0C
    c.ecx = c.esp;  // 0013734D mov ecx, esp
    W32(c.ecx, c.edx);  // 0013734F mov [ecx], edx
    c.edx = R32(c.esp + 0x4Cu);  // 00137351 mov edx, [esp+0x4C]
    W32(c.ecx + 0x4u, c.eax);  // 00137355 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 00137358 push ecx
    c.eax = c.esp;  // 00137359 mov eax, esp
    W32(c.ecx + 0x8u, c.edx);  // 0013735B mov [ecx+0x08], edx
    W32(c.eax, c.edi);  // 0013735E mov [eax], edi
    CallAt(c, 0x001308E0, 0x00137365);  // 00137360 call 0x001308E0
    c.esp = c.esp + 0x28u;  // 00137365 add esp, 0x28
loc_00137368:
    c.edi = Pop(c);  // 00137368 pop edi
    c.esi = Pop(c);  // 00137369 pop esi
    c.ebx = Pop(c);  // 0013736A pop ebx
    c.esp = c.esp + 0xCu;  // 0013736B add esp, 0x0C
    return Ret(c);  // 0013736E ret
}

// Mission_CallPickTeamParams (00137370): forwards its arguments to Mission_PickTeamParams (0x130950) with the undefined float
void Mission_CallPickTeamParams(X86Context& c) {
    Push(c, c.ecx);  // 00137370 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 00137371 movss xmm0, dword ptr [0x00922EAC]
    c.edx = R32(c.esp + 0xCu);  // 00137379 mov edx, [esp+0x0C]
    W32(c.esp, c.xmm[0].u[0]);  // 0013737D movss [esp], xmm0
    c.eax = R32(c.esp);  // 00137382 mov eax, [esp]
    Push(c, c.eax);  // 00137385 push eax
    c.eax = R32(c.esp + 0x14u);  // 00137386 mov eax, [esp+0x14]
    c.esp = c.esp - 0xCu;  // 0013738A sub esp, 0x0C
    c.ecx = c.esp;  // 0013738D mov ecx, esp
    W32(c.ecx, c.edx);  // 0013738F mov [ecx], edx
    c.edx = R32(c.esp + 0x24u);  // 00137391 mov edx, [esp+0x24]
    W32(c.ecx + 0x4u, c.eax);  // 00137395 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 00137398 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00137399 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x1Cu);  // 0013739C mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 001373A0 mov eax, esp
    W32(c.eax, c.ecx);  // 001373A2 mov [eax], ecx
    CallAt(c, 0x00130950, 0x001373A9);  // 001373A4 call 0x00130950
    c.esp = c.esp + 0x18u;  // 001373A9 add esp, 0x18
    return Ret(c);  // 001373AC ret
}

// Mission_Call13BE00_Level (0013BFC0): calls 0x13BE00 with the level's script value (0x922E90), a string and the flag 0
void Mission_Call13BE00_Level(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0013BFC0 push 0xFFFFFFFF
    Push(c, 0x36C15Bu);  // 0013BFC2 push 0x36C15B
    c.eax = R32(c.fs_base);  // 0013BFC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0013BFCD push eax
    W32(c.fs_base, c.esp);  // 0013BFCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0013BFD5 sub esp, 0x08
    Push(c, c.ecx);  // 0013BFD8 push ecx
    c.ecx = c.esp;  // 0013BFD9 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0013BFDB mov [esp+0x04], esp
    Push(c, 0x922E90u);  // 0013BFDF push 0x922E90
    W32(c.esp + 0x18u, 0x0u);  // 0013BFE4 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x0013BFF1);  // 0013BFEC call 0x0011D5E0
    Push(c, c.ecx);  // 0013BFF1 push ecx
    c.eax = c.esp + 0x20u;  // 0013BFF2 lea eax, [esp+0x20]
    c.ecx = c.esp;  // 0013BFF6 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0013BFF8 mov [esp+0x0C], esp
    Push(c, c.eax);  // 0013BFFC push eax
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0013BFFD mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x0013C007);  // 0013C002 call 0x0011D5E0
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0013C007 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0013BE00, 0x0013C011);  // 0013C00C call 0x0013BE00
    c.esp = c.esp + 0x8u;  // 0013C011 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0013C014 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0013C018 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0013C025);  // 0013C020 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0013C025 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0013C029 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0013C030 add esp, 0x14
    return Ret(c);  // 0013C033 ret
}

// Mission_Call13BE00_Flag1 (0013C040): calls 0x13BE00 with two script values and the flag 1
void Mission_Call13BE00_Flag1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0013C040 push 0xFFFFFFFF
    Push(c, 0x36C17Du);  // 0013C042 push 0x36C17D
    c.eax = R32(c.fs_base);  // 0013C047 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0013C04D push eax
    W32(c.fs_base, c.esp);  // 0013C04E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0013C055 sub esp, 0x08
    Push(c, c.ecx);  // 0013C058 push ecx
    c.eax = c.esp + 0x24u;  // 0013C059 lea eax, [esp+0x24]
    c.ecx = c.esp;  // 0013C05D mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0013C05F mov [esp+0x04], esp
    Push(c, c.eax);  // 0013C063 push eax
    W32(c.esp + 0x18u, 0x1u);  // 0013C064 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0013C071);  // 0013C06C call 0x0011D5E0
    Push(c, c.ecx);  // 0013C071 push ecx
    c.edx = c.esp + 0x24u;  // 0013C072 lea edx, [esp+0x24]
    c.ecx = c.esp;  // 0013C076 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0013C078 mov [esp+0x0C], esp
    Push(c, c.edx);  // 0013C07C push edx
    W8(c.esp + 0x1Cu, uint8_t(0x2u));  // 0013C07D mov byte ptr [esp+0x1C], 0x02
    CallAt(c, 0x0011D5E0, 0x0013C087);  // 0013C082 call 0x0011D5E0
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 0013C087 mov byte ptr [esp+0x18], 0x01
    CallAt(c, 0x0013BE00, 0x0013C091);  // 0013C08C call 0x0013BE00
    c.esp = c.esp + 0x8u;  // 0013C091 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0013C094 lea ecx, [esp+0x1C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0013C098 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0013C0A2);  // 0013C09D call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0013C0A2 lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0013C0A6 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0013C0B3);  // 0013C0AE call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0013C0B3 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0013C0B7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0013C0BE add esp, 0x14
    return Ret(c);  // 0013C0C1 ret
}

// Mission_Call13BE00_Level2 (0013C0D0): calls 0x13BE00 with the level's script value (0x922E90), a string and the flag 0
void Mission_Call13BE00_Level2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0013C0D0 push 0xFFFFFFFF
    Push(c, 0x36C197u);  // 0013C0D2 push 0x36C197
    c.eax = R32(c.fs_base);  // 0013C0D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0013C0DD push eax
    W32(c.fs_base, c.esp);  // 0013C0DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0013C0E5 sub esp, 0x08
    Push(c, c.ecx);  // 0013C0E8 push ecx
    c.ecx = c.esp;  // 0013C0E9 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0013C0EB mov [esp+0x04], esp
    Push(c, 0x922E90u);  // 0013C0EF push 0x922E90
    W32(c.esp + 0x18u, 0x0u);  // 0013C0F4 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x0013C101);  // 0013C0FC call 0x0011D5E0
    Push(c, c.ecx);  // 0013C101 push ecx
    c.eax = c.esp + 0x24u;  // 0013C102 lea eax, [esp+0x24]
    c.ecx = c.esp;  // 0013C106 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0013C108 mov [esp+0x0C], esp
    Push(c, c.eax);  // 0013C10C push eax
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0013C10D mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x0013C117);  // 0013C112 call 0x0011D5E0
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0013C117 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0013BE00, 0x0013C121);  // 0013C11C call 0x0013BE00
    c.esp = c.esp + 0x8u;  // 0013C121 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0013C124 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0013C128 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0013C135);  // 0013C130 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0013C135 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0013C139 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0013C140 add esp, 0x14
    return Ret(c);  // 0013C143 ret
}

// Mission_WaitTriggerClear (0013CC40): waits for "trigger" (0x11E750) then clears byte n of the level's array at +0x548 (grown by 0x17BAA0)
void Mission_WaitTriggerClear(X86Context& c) {
    Push(c, c.esi);  // 0013CC40 push esi
    Push(c, c.edi);  // 0013CC41 push edi
    Push(c, 0x83AA58u);  // 0013CC42 push 0x83AA58
    Push(c, c.ecx);  // 0013CC47 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 0013CC48 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 0013CC4C mov eax, esp
    W32(c.eax, c.ecx);  // 0013CC4E mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0013CC55);  // 0013CC50 call 0x0011E750
    c.esi = R32(0x922EE0u);  // 0013CC55 mov esi, [0x00922EE0]
    c.edi = R32(c.esp + 0x18u);  // 0013CC5B mov edi, [esp+0x18]
    c.eax = R32(c.esi + 0x550u);  // 0013CC5F mov eax, [esi+0x550]
    c.esi = c.esi + 0x548u;  // 0013CC65 add esi, 0x548
    c.esp = c.esp + 0x8u;  // 0013CC6B add esp, 0x08
    if (c.edi >= c.eax) {  // 0013CC70 jb 0x0013CC81
        c.edx = c.edi + 0x4u;  // 0013CC72 lea edx, [edi+0x04]
        Push(c, c.edx);  // 0013CC75 push edx
        c.eax = c.edi + 0x1u;  // 0013CC76 lea eax, [edi+0x01]
        Push(c, c.eax);  // 0013CC79 push eax
        c.ecx = c.esi;  // 0013CC7A mov ecx, esi
        CallAt(c, 0x0017BAA0, 0x0013CC81);  // 0013CC7C call 0x0017BAA0
    }
    c.esi = R32(c.esi);  // 0013CC81 mov esi, [esi]
    c.esi = c.esi + c.edi;  // 0013CC83 add esi, edi
    c.edi = Pop(c);  // 0013CC85 pop edi
    W8(c.esi, uint8_t(0x0u));  // 0013CC86 mov byte ptr [esi], 0x00
    c.esi = Pop(c);  // 0013CC89 pop esi
    return Ret(c);  // 0013CC8A ret
}

// Array_MoveToRandomOrigins (0013DF20): moves each entity of the first script array (0x922684) to the origin (0x922B20) of a random entity of the second (0x92222C picks)
void Array_MoveToRandomOrigins(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 0013DF20 sub esp, 0x18
    Push(c, c.ebx);  // 0013DF23 push ebx
    c.ebx = R32(c.esp + 0x20u);  // 0013DF24 mov ebx, [esp+0x20]
    c.eax = R32(c.ebx + 0x8u);  // 0013DF28 mov eax, [ebx+0x08]
    Push(c, c.edi);  // 0013DF2B push edi
    c.edi = 0u;  // 0013DF2C xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_0013DFD2;  // 0013DF30 jle 0x0013DFD2
    Push(c, c.ebp);  // 0013DF36 push ebp
    c.ebp = R32(c.esp + 0x2Cu);  // 0013DF37 mov ebp, [esp+0x2C]
    Push(c, c.esi);  // 0013DF3B push esi
    c.esp = c.esp;  // 0013DF3C lea esp, [esp]
loc_0013DF40:
    c.eax = R32(c.ebp + 0x8u);  // 0013DF40 mov eax, [ebp+0x08]
    Push(c, c.eax);  // 0013DF43 push eax
    CallAt(c, R32(0x92222Cu), 0x0013DF4A);  // 0013DF44 call [0x0092222C]
    c.esi = c.eax;  // 0013DF4A mov esi, eax
    c.eax = R32(c.ebp + 0x8u);  // 0013DF4C mov eax, [ebp+0x08]
    c.esp = c.esp + 0x4u;  // 0013DF4F add esp, 0x04
    if (c.esi >= c.eax) {  // 0013DF54 jb 0x0013DF65
        c.ecx = c.esi + 0x4u;  // 0013DF56 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0013DF59 push ecx
        c.edx = c.esi + 0x1u;  // 0013DF5A lea edx, [esi+0x01]
        Push(c, c.edx);  // 0013DF5D push edx
        c.ecx = c.ebp;  // 0013DF5E mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0013DF65);  // 0013DF60 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0013DF65 mov eax, [ebp]
    c.ecx = R32(c.eax + c.esi * 4);  // 0013DF68 mov ecx, [eax+esi*4]
    c.eax = c.eax + c.esi * 4;  // 0013DF6B lea eax, [eax+esi*4]
    Push(c, c.ecx);  // 0013DF6E push ecx
    c.edx = c.esp + 0x20u;  // 0013DF6F lea edx, [esp+0x20]
    Push(c, c.edx);  // 0013DF73 push edx
    CallAt(c, R32(0x922B20u), 0x0013DF7A);  // 0013DF74 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0013DF7A mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 0013DF7C mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 0013DF80 mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 0013DF83 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 0013DF87 mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.eax);  // 0013DF8A mov [esp+0x20], eax
    c.eax = R32(c.ebx + 0x8u);  // 0013DF8E mov eax, [ebx+0x08]
    c.esp = c.esp + 0x8u;  // 0013DF91 add esp, 0x08
    if (c.edi < c.eax) {  // 0013DF96 jnb 0x0013DF9F
        c.ecx = R32(c.ebx);  // 0013DF98 mov ecx, [ebx]
        c.eax = c.ecx + c.edi * 4;  // 0013DF9A lea eax, [ecx+edi*4]
        goto loc_0013DFB3;  // 0013DF9D jmp 0x0013DFB3
    }
    c.eax = c.edi + 0x1u;  // 0013DF9F lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 0013DFA2 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0013DFA5 push edx
    Push(c, c.eax);  // 0013DFA6 push eax
    c.ecx = c.ebx;  // 0013DFA7 mov ecx, ebx
    CallAt(c, 0x00015A90, 0x0013DFAE);  // 0013DFA9 call 0x00015A90
    c.eax = R32(c.ebx);  // 0013DFAE mov eax, [ebx]
    c.eax = c.eax + c.edi * 4;  // 0013DFB0 lea eax, [eax+edi*4]
loc_0013DFB3:
    c.edx = R32(c.eax);  // 0013DFB3 mov edx, [eax]
    c.ecx = c.esp + 0x10u;  // 0013DFB5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0013DFB9 push ecx
    Push(c, c.edx);  // 0013DFBA push edx
    CallAt(c, R32(0x922684u), 0x0013DFC1);  // 0013DFBB call [0x00922684]
    c.eax = R32(c.ebx + 0x8u);  // 0013DFC1 mov eax, [ebx+0x08]
    c.esp = c.esp + 0x8u;  // 0013DFC4 add esp, 0x08
    c.edi = c.edi + 1u;  // 0013DFC7 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_0013DF40;  // 0013DFCA jl 0x0013DF40
    c.esi = Pop(c);  // 0013DFD0 pop esi
    c.ebp = Pop(c);  // 0013DFD1 pop ebp
loc_0013DFD2:
    c.edi = Pop(c);  // 0013DFD2 pop edi
    c.ebx = Pop(c);  // 0013DFD3 pop ebx
    c.esp = c.esp + 0x18u;  // 0013DFD4 add esp, 0x18
    return Ret(c);  // 0013DFD7 ret
}

}  // namespace decomp

DECOMP_FUNC(0012E160) { decomp::ScrField_Default_EF6522F9(ctx); }
DECOMP_FUNC(0012E1B0) { decomp::ScrField_IsSet_EF6522F9(ctx); }
DECOMP_FUNC(0012E210) { decomp::ScrField_Slot_E86F599A(ctx); }
DECOMP_FUNC(0012E240) { decomp::ScrField_IsSet_E86F599A(ctx); }
DECOMP_FUNC(0012E380) { decomp::ScrField_Default_18B0887B(ctx); }
DECOMP_FUNC(0012E3D0) { decomp::ScrField_IsSet_18B0887B(ctx); }
DECOMP_FUNC(0012E430) { decomp::ScrField_Default_2F66B4D8(ctx); }
DECOMP_FUNC(0012E470) { decomp::ScrField_IsSet_2F66B4D8(ctx); }
DECOMP_FUNC(0012E4D0) { decomp::ScrField_Default_C904BB71(ctx); }
DECOMP_FUNC(0012E570) { decomp::ScrField_Slot_D70ABFB1(ctx); }
DECOMP_FUNC(0012E5A0) { decomp::ScrField_IsSet_D70ABFB1(ctx); }
DECOMP_FUNC(0012E600) { decomp::ScrField_Default_185CAC5B(ctx); }
DECOMP_FUNC(0012E640) { decomp::ScrField_IsSet_185CAC5B(ctx); }
DECOMP_FUNC(0012E6A0) { decomp::ScrField_Default_185DADCA(ctx); }
DECOMP_FUNC(0012E6F0) { decomp::ScrField_IsSet_185DADCA(ctx); }
DECOMP_FUNC(0012E750) { decomp::ScrField_Default_6DCB7C56(ctx); }
DECOMP_FUNC(0012E790) { decomp::ScrField_IsSet_6DCB7C56(ctx); }
DECOMP_FUNC(0012E800) { decomp::ScrField_Default_2F31323B(ctx); }
DECOMP_FUNC(0012E840) { decomp::ScrField_Default_B330B301(ctx); }
DECOMP_FUNC(0012E880) { decomp::ScrField_IsSet_B330B301(ctx); }
DECOMP_FUNC(0012E8E0) { decomp::ScrField_Default_217D7784(ctx); }
DECOMP_FUNC(0012E930) { decomp::ScrField_IsSet_217D7784(ctx); }
DECOMP_FUNC(0012E990) { decomp::ScrField_Slot_DFE2186C(ctx); }
DECOMP_FUNC(0012E9C0) { decomp::ScrField_IsSet_DFE2186C(ctx); }
DECOMP_FUNC(0012EA20) { decomp::ScrField_Default_DA24DBE7(ctx); }
DECOMP_FUNC(0012EA70) { decomp::ScrField_IsSet_DA24DBE7(ctx); }
DECOMP_FUNC(0012EAD0) { decomp::ScrField_Default_262B2A4B(ctx); }
DECOMP_FUNC(0012EB20) { decomp::ScrField_IsSet_262B2A4B(ctx); }
DECOMP_FUNC(0012EB80) { decomp::ScrField_Default_B2F8556F(ctx); }
DECOMP_FUNC(0012EC70) { decomp::ScrField_Default_86550BE(ctx); }
DECOMP_FUNC(0012ECB0) { decomp::ScrField_IsSet_86550BE(ctx); }
DECOMP_FUNC(0012ED10) { decomp::ScrField_Default_EEAD8089(ctx); }
DECOMP_FUNC(0012ED60) { decomp::ScrField_IsSet_EEAD8089(ctx); }
DECOMP_FUNC(0012EDC0) { decomp::ScrField_Default_28667A5B(ctx); }
DECOMP_FUNC(0012EE10) { decomp::ScrField_IsSet_28667A5B(ctx); }
DECOMP_FUNC(0012EE70) { decomp::ScrField_Default_CD84C908(ctx); }
DECOMP_FUNC(0012EEB0) { decomp::ScrField_IsSet_CD84C908(ctx); }
DECOMP_FUNC(0012EF10) { decomp::ScrField_Default_E29137E5(ctx); }
DECOMP_FUNC(0012EF60) { decomp::ScrField_IsSet_E29137E5(ctx); }
DECOMP_FUNC(0012EFC0) { decomp::ScrField_Default_75C85F71(ctx); }
DECOMP_FUNC(0012F010) { decomp::ScrField_IsSet_75C85F71(ctx); }
DECOMP_FUNC(0012F070) { decomp::ScrField_Default_C54B0523(ctx); }
DECOMP_FUNC(0012F0C0) { decomp::ScrField_IsSet_C54B0523(ctx); }
DECOMP_FUNC(0012F120) { decomp::ScrField_Default_A8CE4655(ctx); }
DECOMP_FUNC(0012F160) { decomp::ScrField_IsSet_A8CE4655(ctx); }
DECOMP_FUNC(0012F1C0) { decomp::ScrField_Default_4225D5C5_12F1C0(ctx); }
DECOMP_FUNC(0012F250) { decomp::ScrField_Default_4225D5C5_12F250(ctx); }
DECOMP_FUNC(0012F840) { decomp::ScrField_Default_A027AABF_12F840(ctx); }
DECOMP_FUNC(0012F990) { decomp::ScrField_SetString_46861906(ctx); }
DECOMP_FUNC(0012FA00) { decomp::ScrField_SetLevelNameAndD60FB3D(ctx); }
DECOMP_FUNC(0012FD50) { decomp::ScrField_Default_185DADCA_12FD50(ctx); }
DECOMP_FUNC(0012FF00) { decomp::ScrField_Default_5903940_12FF00(ctx); }
DECOMP_FUNC(001308E0) { decomp::Mission_Call125290(ctx); }
DECOMP_FUNC(00130950) { decomp::Mission_PickTeamParams(ctx); }
DECOMP_FUNC(00130A10) { decomp::Mission_FourStringsCall125D30(ctx); }
DECOMP_FUNC(00130AB0) { decomp::Mission_ThreeStringsCall125D30(ctx); }
DECOMP_FUNC(00130DF0) { decomp::Mission_ArgsCall_130DF0(ctx); }
DECOMP_FUNC(00130EE0) { decomp::Mission_ArgsCall_130EE0(ctx); }
DECOMP_FUNC(00130FC0) { decomp::Mission_ArgsCall_130FC0(ctx); }
DECOMP_FUNC(001310B0) { decomp::Mission_ArgsCall_1310B0(ctx); }
DECOMP_FUNC(00132410) { decomp::ScrField_Default_56AED3DA_132410(ctx); }
DECOMP_FUNC(001327E0) { decomp::ScrField_Default_D952B5CF_1327E0(ctx); }
DECOMP_FUNC(00132830) { decomp::ScrField_Default_5CD3D8B8_132830(ctx); }
DECOMP_FUNC(00132A00) { decomp::ScrField_Default_5CD3D8B8_132A00(ctx); }
DECOMP_FUNC(00132A50) { decomp::ScrField_Default_217D7784_132A50(ctx); }
DECOMP_FUNC(00132B40) { decomp::Mission_Call128430_Undef(ctx); }
DECOMP_FUNC(00132BB0) { decomp::Mission_Call128430_EntPos(ctx); }
DECOMP_FUNC(00132C80) { decomp::Mission_Call128430_EntPosArg(ctx); }
DECOMP_FUNC(00132D50) { decomp::Mission_Call128430(ctx); }
DECOMP_FUNC(00134BE0) { decomp::ScrField_Default_7AB1FDF4_134BE0(ctx); }
DECOMP_FUNC(00134C40) { decomp::ScrField_Default_4D917BA7_134C40(ctx); }
DECOMP_FUNC(00134E60) { decomp::ScrField_Default_2F68C7A5(ctx); }
DECOMP_FUNC(00135130) { decomp::Mission_StartThread128F90(ctx); }
DECOMP_FUNC(00135150) { decomp::ScrField_Default_E0B632E1(ctx); }
DECOMP_FUNC(00135190) { decomp::ScrField_IsSet_E0B632E1(ctx); }
DECOMP_FUNC(001351F0) { decomp::ScrField_Default_E0B632E2(ctx); }
DECOMP_FUNC(00135230) { decomp::ScrField_IsSet_E0B632E2(ctx); }
DECOMP_FUNC(00135290) { decomp::ScrField_Default_9AF3E4C4(ctx); }
DECOMP_FUNC(001352D0) { decomp::ScrField_IsSet_9AF3E4C4(ctx); }
DECOMP_FUNC(00135330) { decomp::ScrField_Default_38B194(ctx); }
DECOMP_FUNC(00135370) { decomp::ScrField_IsSet_38B194(ctx); }
DECOMP_FUNC(001353D0) { decomp::ScrField_Default_2D7DB3F6(ctx); }
DECOMP_FUNC(00135410) { decomp::ScrField_IsSet_2D7DB3F6(ctx); }
DECOMP_FUNC(00135470) { decomp::Array_PickRandom(ctx); }
DECOMP_FUNC(001354F0) { decomp::Array_SetFlag0(ctx); }
DECOMP_FUNC(00135590) { decomp::Array_SetFlag1(ctx); }
DECOMP_FUNC(00135630) { decomp::Mission_WaitForMessage(ctx); }
DECOMP_FUNC(00135FB0) { decomp::Array_ReleaseStrings(ctx); }
DECOMP_FUNC(00136020) { decomp::Array_FreeAndRelease_136020(ctx); }
DECOMP_FUNC(00136070) { decomp::Array_FreeAndRelease_136070(ctx); }
DECOMP_FUNC(001360C0) { decomp::Array_Free(ctx); }
DECOMP_FUNC(001360D0) { decomp::Array_FreeAndRelease_1360D0(ctx); }
DECOMP_FUNC(001367D0) { decomp::Mission_NamedEntSetString46861906(ctx); }
DECOMP_FUNC(00136870) { decomp::Mission_NamedEntSetLevelName(ctx); }
DECOMP_FUNC(00136900) { decomp::Mission_SpawnSetLevelName(ctx); }
DECOMP_FUNC(00136990) { decomp::Mission_NamedEntShow(ctx); }
DECOMP_FUNC(00136A20) { decomp::Mission_NamedEntSetByte(ctx); }
DECOMP_FUNC(00136C00) { decomp::Mission_NamedEntCall12FF00(ctx); }
DECOMP_FUNC(001372B0) { decomp::Mission_PickTeamParams2(ctx); }
DECOMP_FUNC(00137370) { decomp::Mission_CallPickTeamParams(ctx); }
DECOMP_FUNC(0013BFC0) { decomp::Mission_Call13BE00_Level(ctx); }
DECOMP_FUNC(0013C040) { decomp::Mission_Call13BE00_Flag1(ctx); }
DECOMP_FUNC(0013C0D0) { decomp::Mission_Call13BE00_Level2(ctx); }
DECOMP_FUNC(0013CC40) { decomp::Mission_WaitTriggerClear(ctx); }
DECOMP_FUNC(0013DF20) { decomp::Array_MoveToRandomOrigins(ctx); }
