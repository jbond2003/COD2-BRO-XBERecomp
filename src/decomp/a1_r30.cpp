// Agent 1, round 30: small functions from 0x12A6D0 to 0x12E0C0, the script field accessors of the first missions'
// script classes: for each key, a default (the key added to the entity's script table, or the level table 0x922E94
// when the entity has none, with the undefined int, byte, handle, 0 or -1 when it is missing), a test (whether the
// entity is valid, has a table and the key there holds a defined value) and a slot getter (0x458DA0 finds or adds
// the key).
// Named from what the code does; the keys are the hashes of the field names, which the code does not keep.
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

// ScrField_Default_7212D405 (0012A6D0): adds key 0x7212D405 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_7212D405(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012A6D0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012A6D4 push esi
    Push(c, c.eax);  // 0012A6D5 push eax
    CallAt(c, 0x0011DB20, 0x0012A6DB);  // 0012A6D6 call 0x0011DB20
    c.esi = c.eax;  // 0012A6DB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012A6DD add esp, 0x04
    if (c.esi == 0) {  // 0012A6E2 jnz 0x0012A6E9
        c.esi = 0x922E94u;  // 0012A6E4 mov esi, 0x922E94
    }
    Push(c, 0x7212D405u);  // 0012A6E9 push 0x7212D405
    c.ecx = c.esi;  // 0012A6EE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012A6F5);  // 0012A6F0 call 0x0011DB70
    if (c.eax == 0) {  // 0012A6F7 jnz 0x0012A70B
        c.eax = R32(0x922EC0u);  // 0012A6F9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012A6FE push eax
        Push(c, 0x7212D405u);  // 0012A6FF push 0x7212D405
        c.ecx = c.esi;  // 0012A704 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012A70B);  // 0012A706 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012A70B pop esi
    return Ret(c);  // 0012A70C ret
}

// ScrField_IsSet_7212D405 (0012A710): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x7212D405 there holds a defined value
void ScrField_IsSet_7212D405(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012A710 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012A711 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012A715 push esi
    CallAt(c, R32(0x922214u), 0x0012A71C);  // 0012A716 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A71C add esp, 0x04
    if (c.eax != 0) {  // 0012A721 jz 0x0012A730
        Push(c, c.esi);  // 0012A723 push esi
        CallAt(c, 0x0011DB20, 0x0012A729);  // 0012A724 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A729 add esp, 0x04
        if (c.eax != 0) goto loc_0012A739;  // 0012A72E jnz 0x0012A739
    }
    c.eax = R32(c.esp + 0x8u);  // 0012A730 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012A734 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A737 pop esi
    return Ret(c);  // 0012A738 ret
loc_0012A739:
    Push(c, 0x7212D405u);  // 0012A739 push 0x7212D405
    c.ecx = c.eax;  // 0012A73E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012A745);  // 0012A740 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012A747 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012A74D jz 0x0012A75E
        c.eax = R32(c.eax);  // 0012A74F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012A753 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012A757 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A75A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012A75C pop esi
        return Ret(c);  // 0012A75D ret
    }
    c.eax = c.ecx;  // 0012A75E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012A762 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012A766 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A769 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A76B pop esi
    return Ret(c);  // 0012A76C ret
}

// ScrField_Default_A027AABF (0012A770): adds key 0xA027AABF to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_A027AABF(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012A770 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012A774 push esi
    Push(c, c.eax);  // 0012A775 push eax
    CallAt(c, 0x0011DB20, 0x0012A77B);  // 0012A776 call 0x0011DB20
    c.esi = c.eax;  // 0012A77B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012A77D add esp, 0x04
    if (c.esi == 0) {  // 0012A782 jnz 0x0012A789
        c.esi = 0x922E94u;  // 0012A784 mov esi, 0x922E94
    }
    Push(c, 0xA027AABFu);  // 0012A789 push 0xA027AABF
    c.ecx = c.esi;  // 0012A78E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012A795);  // 0012A790 call 0x0011DB70
    if (c.eax == 0) {  // 0012A797 jnz 0x0012A7AB
        c.eax = R32(0x922EC0u);  // 0012A799 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012A79E push eax
        Push(c, 0xA027AABFu);  // 0012A79F push 0xA027AABF
        c.ecx = c.esi;  // 0012A7A4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012A7AB);  // 0012A7A6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012A7AB pop esi
    return Ret(c);  // 0012A7AC ret
}

// ScrField_IsSet_A027AABF (0012A7B0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xA027AABF there holds a defined value
void ScrField_IsSet_A027AABF(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012A7B0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012A7B1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012A7B5 push esi
    CallAt(c, R32(0x922214u), 0x0012A7BC);  // 0012A7B6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A7BC add esp, 0x04
    if (c.eax != 0) {  // 0012A7C1 jz 0x0012A7D0
        Push(c, c.esi);  // 0012A7C3 push esi
        CallAt(c, 0x0011DB20, 0x0012A7C9);  // 0012A7C4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A7C9 add esp, 0x04
        if (c.eax != 0) goto loc_0012A7D9;  // 0012A7CE jnz 0x0012A7D9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012A7D0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012A7D4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A7D7 pop esi
    return Ret(c);  // 0012A7D8 ret
loc_0012A7D9:
    Push(c, 0xA027AABFu);  // 0012A7D9 push 0xA027AABF
    c.ecx = c.eax;  // 0012A7DE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012A7E5);  // 0012A7E0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012A7E7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012A7ED jz 0x0012A7FE
        c.eax = R32(c.eax);  // 0012A7EF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012A7F3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012A7F7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A7FA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012A7FC pop esi
        return Ret(c);  // 0012A7FD ret
    }
    c.eax = c.ecx;  // 0012A7FE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012A802 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012A806 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A809 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A80B pop esi
    return Ret(c);  // 0012A80C ret
}

// ScrField_Slot_22CB4CDD (0012A810): the slot of key 0x22CB4CDD in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_22CB4CDD(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012A810 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012A814 push eax
    CallAt(c, 0x0011DB20, 0x0012A81A);  // 0012A815 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012A81A add esp, 0x04
    if (c.eax == 0) {  // 0012A81F jnz 0x0012A826
        c.eax = 0x922E94u;  // 0012A821 mov eax, 0x922E94
    }
    Push(c, 0x22CB4CDDu);  // 0012A826 push 0x22CB4CDD
    c.ecx = c.eax;  // 0012A82B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012A832);  // 0012A82D call 0x00458DA0
    return Ret(c);  // 0012A832 ret
}

// ScrField_IsSet_22CB4CDD (0012A840): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x22CB4CDD there holds a defined value
void ScrField_IsSet_22CB4CDD(X86Context& c) {
    Push(c, c.ecx);  // 0012A840 push ecx
    Push(c, c.esi);  // 0012A841 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012A842 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012A846 push esi
    CallAt(c, R32(0x922214u), 0x0012A84D);  // 0012A847 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A84D add esp, 0x04
    if (c.eax != 0) {  // 0012A852 jz 0x0012A861
        Push(c, c.esi);  // 0012A854 push esi
        CallAt(c, 0x0011DB20, 0x0012A85A);  // 0012A855 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A85A add esp, 0x04
        if (c.eax != 0) goto loc_0012A86B;  // 0012A85F jnz 0x0012A86B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012A861 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012A865 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A868 pop esi
    c.ecx = Pop(c);  // 0012A869 pop ecx
    return Ret(c);  // 0012A86A ret
loc_0012A86B:
    Push(c, 0x22CB4CDDu);  // 0012A86B push 0x22CB4CDD
    c.ecx = c.esp + 0x8u;  // 0012A870 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012A874 push ecx
    c.ecx = c.eax;  // 0012A875 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012A87C);  // 0012A877 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012A87C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012A87E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012A884 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012A887 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012A88B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012A892);  // 0012A88D call 0x0011D640
    c.eax = c.esi;  // 0012A892 mov eax, esi
    c.esi = Pop(c);  // 0012A894 pop esi
    c.ecx = Pop(c);  // 0012A895 pop ecx
    return Ret(c);  // 0012A896 ret
}

// ScrField_Default_93C3CF6C (0012A8A0): adds key 0x93C3CF6C to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_93C3CF6C(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012A8A0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012A8A4 push esi
    Push(c, c.eax);  // 0012A8A5 push eax
    CallAt(c, 0x0011DB20, 0x0012A8AB);  // 0012A8A6 call 0x0011DB20
    c.esi = c.eax;  // 0012A8AB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012A8AD add esp, 0x04
    if (c.esi == 0) {  // 0012A8B2 jnz 0x0012A8B9
        c.esi = 0x922E94u;  // 0012A8B4 mov esi, 0x922E94
    }
    Push(c, 0x93C3CF6Cu);  // 0012A8B9 push 0x93C3CF6C
    c.ecx = c.esi;  // 0012A8BE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012A8C5);  // 0012A8C0 call 0x0011DB70
    if (c.eax == 0) {  // 0012A8C7 jnz 0x0012A8DB
        c.eax = R32(0x922EC0u);  // 0012A8C9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012A8CE push eax
        Push(c, 0x93C3CF6Cu);  // 0012A8CF push 0x93C3CF6C
        c.ecx = c.esi;  // 0012A8D4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012A8DB);  // 0012A8D6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012A8DB pop esi
    return Ret(c);  // 0012A8DC ret
}

// ScrField_IsSet_93C3CF6C (0012A8E0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x93C3CF6C there holds a defined value
void ScrField_IsSet_93C3CF6C(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012A8E0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012A8E1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012A8E5 push esi
    CallAt(c, R32(0x922214u), 0x0012A8EC);  // 0012A8E6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A8EC add esp, 0x04
    if (c.eax != 0) {  // 0012A8F1 jz 0x0012A900
        Push(c, c.esi);  // 0012A8F3 push esi
        CallAt(c, 0x0011DB20, 0x0012A8F9);  // 0012A8F4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A8F9 add esp, 0x04
        if (c.eax != 0) goto loc_0012A909;  // 0012A8FE jnz 0x0012A909
    }
    c.eax = R32(c.esp + 0x8u);  // 0012A900 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012A904 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A907 pop esi
    return Ret(c);  // 0012A908 ret
loc_0012A909:
    Push(c, 0x93C3CF6Cu);  // 0012A909 push 0x93C3CF6C
    c.ecx = c.eax;  // 0012A90E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012A915);  // 0012A910 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012A917 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012A91D jz 0x0012A92E
        c.eax = R32(c.eax);  // 0012A91F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012A923 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012A927 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A92A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012A92C pop esi
        return Ret(c);  // 0012A92D ret
    }
    c.eax = c.ecx;  // 0012A92E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012A932 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012A936 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A939 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A93B pop esi
    return Ret(c);  // 0012A93C ret
}

// ScrField_Default_D553F35A (0012A940): adds key 0xD553F35A to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_D553F35A(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012A940 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012A944 push esi
    Push(c, c.eax);  // 0012A945 push eax
    CallAt(c, 0x0011DB20, 0x0012A94B);  // 0012A946 call 0x0011DB20
    c.esi = c.eax;  // 0012A94B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012A94D add esp, 0x04
    if (c.esi == 0) {  // 0012A952 jnz 0x0012A959
        c.esi = 0x922E94u;  // 0012A954 mov esi, 0x922E94
    }
    Push(c, 0xD553F35Au);  // 0012A959 push 0xD553F35A
    c.ecx = c.esi;  // 0012A95E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012A965);  // 0012A960 call 0x0011DB70
    if (c.eax == 0) {  // 0012A967 jnz 0x0012A97B
        c.eax = R32(0x922EC0u);  // 0012A969 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012A96E push eax
        Push(c, 0xD553F35Au);  // 0012A96F push 0xD553F35A
        c.ecx = c.esi;  // 0012A974 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012A97B);  // 0012A976 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012A97B pop esi
    return Ret(c);  // 0012A97C ret
}

// ScrField_IsSet_D553F35A (0012A980): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xD553F35A there holds a defined value
void ScrField_IsSet_D553F35A(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012A980 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012A981 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012A985 push esi
    CallAt(c, R32(0x922214u), 0x0012A98C);  // 0012A986 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A98C add esp, 0x04
    if (c.eax != 0) {  // 0012A991 jz 0x0012A9A0
        Push(c, c.esi);  // 0012A993 push esi
        CallAt(c, 0x0011DB20, 0x0012A999);  // 0012A994 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A999 add esp, 0x04
        if (c.eax != 0) goto loc_0012A9A9;  // 0012A99E jnz 0x0012A9A9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012A9A0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012A9A4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A9A7 pop esi
    return Ret(c);  // 0012A9A8 ret
loc_0012A9A9:
    Push(c, 0xD553F35Au);  // 0012A9A9 push 0xD553F35A
    c.ecx = c.eax;  // 0012A9AE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012A9B5);  // 0012A9B0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012A9B7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012A9BD jz 0x0012A9CE
        c.eax = R32(c.eax);  // 0012A9BF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012A9C3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012A9C7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A9CA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012A9CC pop esi
        return Ret(c);  // 0012A9CD ret
    }
    c.eax = c.ecx;  // 0012A9CE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012A9D2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012A9D6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A9D9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A9DB pop esi
    return Ret(c);  // 0012A9DC ret
}

// ScrField_Default_484FD687 (0012AAC0): adds key 0x484FD687 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_484FD687(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012AAC0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012AAC4 push esi
    Push(c, c.eax);  // 0012AAC5 push eax
    CallAt(c, 0x0011DB20, 0x0012AACB);  // 0012AAC6 call 0x0011DB20
    c.esi = c.eax;  // 0012AACB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012AACD add esp, 0x04
    if (c.esi == 0) {  // 0012AAD2 jnz 0x0012AAD9
        c.esi = 0x922E94u;  // 0012AAD4 mov esi, 0x922E94
    }
    Push(c, 0x484FD687u);  // 0012AAD9 push 0x484FD687
    c.ecx = c.esi;  // 0012AADE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012AAE5);  // 0012AAE0 call 0x0011DB70
    if (c.eax == 0) {  // 0012AAE7 jnz 0x0012AAFB
        c.eax = R32(0x922EC0u);  // 0012AAE9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012AAEE push eax
        Push(c, 0x484FD687u);  // 0012AAEF push 0x484FD687
        c.ecx = c.esi;  // 0012AAF4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012AAFB);  // 0012AAF6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012AAFB pop esi
    return Ret(c);  // 0012AAFC ret
}

// ScrField_IsSet_484FD687 (0012AB00): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x484FD687 there holds a defined value
void ScrField_IsSet_484FD687(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012AB00 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012AB01 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012AB05 push esi
    CallAt(c, R32(0x922214u), 0x0012AB0C);  // 0012AB06 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012AB0C add esp, 0x04
    if (c.eax != 0) {  // 0012AB11 jz 0x0012AB20
        Push(c, c.esi);  // 0012AB13 push esi
        CallAt(c, 0x0011DB20, 0x0012AB19);  // 0012AB14 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012AB19 add esp, 0x04
        if (c.eax != 0) goto loc_0012AB29;  // 0012AB1E jnz 0x0012AB29
    }
    c.eax = R32(c.esp + 0x8u);  // 0012AB20 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012AB24 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012AB27 pop esi
    return Ret(c);  // 0012AB28 ret
loc_0012AB29:
    Push(c, 0x484FD687u);  // 0012AB29 push 0x484FD687
    c.ecx = c.eax;  // 0012AB2E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012AB35);  // 0012AB30 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012AB37 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012AB3D jz 0x0012AB4E
        c.eax = R32(c.eax);  // 0012AB3F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012AB43 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012AB47 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012AB4A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012AB4C pop esi
        return Ret(c);  // 0012AB4D ret
    }
    c.eax = c.ecx;  // 0012AB4E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012AB52 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012AB56 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012AB59 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012AB5B pop esi
    return Ret(c);  // 0012AB5C ret
}

// ScrField_Default_5553515D (0012AB60): adds key 0x5553515D to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_5553515D(X86Context& c) {
    Push(c, c.ecx);  // 0012AB60 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012AB61 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012AB65 push esi
    Push(c, c.eax);  // 0012AB66 push eax
    CallAt(c, 0x0011DB20, 0x0012AB6C);  // 0012AB67 call 0x0011DB20
    c.esi = c.eax;  // 0012AB6C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012AB6E add esp, 0x04
    if (c.esi == 0) {  // 0012AB73 jnz 0x0012AB7A
        c.esi = 0x922E94u;  // 0012AB75 mov esi, 0x922E94
    }
    Push(c, 0x5553515Du);  // 0012AB7A push 0x5553515D
    c.ecx = c.esi;  // 0012AB7F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012AB86);  // 0012AB81 call 0x0011DB70
    if (c.eax == 0) {  // 0012AB88 jnz 0x0012AB9F
        c.ecx = c.esp + 0x4u;  // 0012AB8A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012AB8E push ecx
        Push(c, 0x5553515Du);  // 0012AB8F push 0x5553515D
        c.ecx = c.esi;  // 0012AB94 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012AB96 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012AB9F);  // 0012AB9A call 0x00458E10
    }
    c.esi = Pop(c);  // 0012AB9F pop esi
    c.ecx = Pop(c);  // 0012ABA0 pop ecx
    return Ret(c);  // 0012ABA1 ret
}

// ScrField_IsSet_5553515D (0012ABB0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x5553515D there holds a defined value
void ScrField_IsSet_5553515D(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012ABB0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012ABB1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012ABB5 push esi
    CallAt(c, R32(0x922214u), 0x0012ABBC);  // 0012ABB6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012ABBC add esp, 0x04
    if (c.eax != 0) {  // 0012ABC1 jz 0x0012ABD0
        Push(c, c.esi);  // 0012ABC3 push esi
        CallAt(c, 0x0011DB20, 0x0012ABC9);  // 0012ABC4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012ABC9 add esp, 0x04
        if (c.eax != 0) goto loc_0012ABD9;  // 0012ABCE jnz 0x0012ABD9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012ABD0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012ABD4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012ABD7 pop esi
    return Ret(c);  // 0012ABD8 ret
loc_0012ABD9:
    Push(c, 0x5553515Du);  // 0012ABD9 push 0x5553515D
    c.ecx = c.eax;  // 0012ABDE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012ABE5);  // 0012ABE0 call 0x0011DB70
    if (c.eax != 0) {  // 0012ABE7 jz 0x0012ABED
        c.eax = R32(c.eax);  // 0012ABE9 mov eax, [eax]
        goto loc_0012ABEF;  // 0012ABEB jmp 0x0012ABEF
    }
    c.eax = 0u;  // 0012ABED xor eax, eax
loc_0012ABEF:
    Push(c, c.eax);  // 0012ABEF push eax
    CallAt(c, R32(0x922214u), 0x0012ABF6);  // 0012ABF0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012ABF6 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012ABFB mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012ABFF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012AC02 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012AC04 pop esi
    return Ret(c);  // 0012AC05 ret
}

// ScrField_Default_4225D5C5 (0012AC10): adds key 0x4225D5C5 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_4225D5C5(X86Context& c) {
    Push(c, c.ecx);  // 0012AC10 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012AC11 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012AC15 push esi
    Push(c, c.eax);  // 0012AC16 push eax
    CallAt(c, 0x0011DB20, 0x0012AC1C);  // 0012AC17 call 0x0011DB20
    c.esi = c.eax;  // 0012AC1C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012AC1E add esp, 0x04
    if (c.esi == 0) {  // 0012AC23 jnz 0x0012AC2A
        c.esi = 0x922E94u;  // 0012AC25 mov esi, 0x922E94
    }
    Push(c, 0x4225D5C5u);  // 0012AC2A push 0x4225D5C5
    c.ecx = c.esi;  // 0012AC2F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012AC36);  // 0012AC31 call 0x0011DB70
    if (c.eax == 0) {  // 0012AC38 jnz 0x0012AC4F
        c.ecx = c.esp + 0x4u;  // 0012AC3A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012AC3E push ecx
        Push(c, 0x4225D5C5u);  // 0012AC3F push 0x4225D5C5
        c.ecx = c.esi;  // 0012AC44 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012AC46 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012AC4F);  // 0012AC4A call 0x00458E10
    }
    c.esi = Pop(c);  // 0012AC4F pop esi
    c.ecx = Pop(c);  // 0012AC50 pop ecx
    return Ret(c);  // 0012AC51 ret
}

// ScrField_IsSet_4225D5C5 (0012AC60): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x4225D5C5 there holds a defined value
void ScrField_IsSet_4225D5C5(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012AC60 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012AC61 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012AC65 push esi
    CallAt(c, R32(0x922214u), 0x0012AC6C);  // 0012AC66 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012AC6C add esp, 0x04
    if (c.eax != 0) {  // 0012AC71 jz 0x0012AC80
        Push(c, c.esi);  // 0012AC73 push esi
        CallAt(c, 0x0011DB20, 0x0012AC79);  // 0012AC74 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012AC79 add esp, 0x04
        if (c.eax != 0) goto loc_0012AC89;  // 0012AC7E jnz 0x0012AC89
    }
    c.eax = R32(c.esp + 0x8u);  // 0012AC80 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012AC84 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012AC87 pop esi
    return Ret(c);  // 0012AC88 ret
loc_0012AC89:
    Push(c, 0x4225D5C5u);  // 0012AC89 push 0x4225D5C5
    c.ecx = c.eax;  // 0012AC8E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012AC95);  // 0012AC90 call 0x0011DB70
    if (c.eax != 0) {  // 0012AC97 jz 0x0012AC9D
        c.eax = R32(c.eax);  // 0012AC99 mov eax, [eax]
        goto loc_0012AC9F;  // 0012AC9B jmp 0x0012AC9F
    }
    c.eax = 0u;  // 0012AC9D xor eax, eax
loc_0012AC9F:
    Push(c, c.eax);  // 0012AC9F push eax
    CallAt(c, R32(0x922214u), 0x0012ACA6);  // 0012ACA0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012ACA6 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012ACAB mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012ACAF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012ACB2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012ACB4 pop esi
    return Ret(c);  // 0012ACB5 ret
}

// ScrField_Default_C511E266 (0012ACC0): adds key 0xC511E266 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_C511E266(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012ACC0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012ACC4 push esi
    Push(c, c.eax);  // 0012ACC5 push eax
    CallAt(c, 0x0011DB20, 0x0012ACCB);  // 0012ACC6 call 0x0011DB20
    c.esi = c.eax;  // 0012ACCB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012ACCD add esp, 0x04
    if (c.esi == 0) {  // 0012ACD2 jnz 0x0012ACD9
        c.esi = 0x922E94u;  // 0012ACD4 mov esi, 0x922E94
    }
    Push(c, 0xC511E266u);  // 0012ACD9 push 0xC511E266
    c.ecx = c.esi;  // 0012ACDE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012ACE5);  // 0012ACE0 call 0x0011DB70
    if (c.eax == 0) {  // 0012ACE7 jnz 0x0012ACF6
        Push(c, c.eax);  // 0012ACE9 push eax
        Push(c, 0xC511E266u);  // 0012ACEA push 0xC511E266
        c.ecx = c.esi;  // 0012ACEF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012ACF6);  // 0012ACF1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012ACF6 pop esi
    return Ret(c);  // 0012ACF7 ret
}

// ScrField_Slot_B6ABDC5E (0012AD40): the slot of key 0xB6ABDC5E in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_B6ABDC5E(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012AD40 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012AD44 push eax
    CallAt(c, 0x0011DB20, 0x0012AD4A);  // 0012AD45 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012AD4A add esp, 0x04
    if (c.eax == 0) {  // 0012AD4F jnz 0x0012AD56
        c.eax = 0x922E94u;  // 0012AD51 mov eax, 0x922E94
    }
    Push(c, 0xB6ABDC5Eu);  // 0012AD56 push 0xB6ABDC5E
    c.ecx = c.eax;  // 0012AD5B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012AD62);  // 0012AD5D call 0x00458DA0
    return Ret(c);  // 0012AD62 ret
}

// ScrField_IsSet_B6ABDC5E (0012AD70): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xB6ABDC5E there holds a defined value
void ScrField_IsSet_B6ABDC5E(X86Context& c) {
    Push(c, c.ecx);  // 0012AD70 push ecx
    Push(c, c.esi);  // 0012AD71 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012AD72 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012AD76 push esi
    CallAt(c, R32(0x922214u), 0x0012AD7D);  // 0012AD77 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012AD7D add esp, 0x04
    if (c.eax != 0) {  // 0012AD82 jz 0x0012AD91
        Push(c, c.esi);  // 0012AD84 push esi
        CallAt(c, 0x0011DB20, 0x0012AD8A);  // 0012AD85 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012AD8A add esp, 0x04
        if (c.eax != 0) goto loc_0012AD9B;  // 0012AD8F jnz 0x0012AD9B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012AD91 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012AD95 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012AD98 pop esi
    c.ecx = Pop(c);  // 0012AD99 pop ecx
    return Ret(c);  // 0012AD9A ret
loc_0012AD9B:
    Push(c, 0xB6ABDC5Eu);  // 0012AD9B push 0xB6ABDC5E
    c.ecx = c.esp + 0x8u;  // 0012ADA0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012ADA4 push ecx
    c.ecx = c.eax;  // 0012ADA5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012ADAC);  // 0012ADA7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012ADAC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012ADAE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012ADB4 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012ADB7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012ADBB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012ADC2);  // 0012ADBD call 0x0011D640
    c.eax = c.esi;  // 0012ADC2 mov eax, esi
    c.esi = Pop(c);  // 0012ADC4 pop esi
    c.ecx = Pop(c);  // 0012ADC5 pop ecx
    return Ret(c);  // 0012ADC6 ret
}

// ScrField_Default_B42C3B83 (0012ADD0): adds key 0xB42C3B83 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_B42C3B83(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012ADD0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012ADD4 push esi
    Push(c, c.eax);  // 0012ADD5 push eax
    CallAt(c, 0x0011DB20, 0x0012ADDB);  // 0012ADD6 call 0x0011DB20
    c.esi = c.eax;  // 0012ADDB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012ADDD add esp, 0x04
    if (c.esi == 0) {  // 0012ADE2 jnz 0x0012ADE9
        c.esi = 0x922E94u;  // 0012ADE4 mov esi, 0x922E94
    }
    Push(c, 0xB42C3B83u);  // 0012ADE9 push 0xB42C3B83
    c.ecx = c.esi;  // 0012ADEE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012ADF5);  // 0012ADF0 call 0x0011DB70
    if (c.eax == 0) {  // 0012ADF7 jnz 0x0012AE0B
        c.eax = R32(0x922EC0u);  // 0012ADF9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012ADFE push eax
        Push(c, 0xB42C3B83u);  // 0012ADFF push 0xB42C3B83
        c.ecx = c.esi;  // 0012AE04 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012AE0B);  // 0012AE06 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012AE0B pop esi
    return Ret(c);  // 0012AE0C ret
}

// ScrField_IsSet_B42C3B83 (0012AE10): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xB42C3B83 there holds a defined value
void ScrField_IsSet_B42C3B83(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012AE10 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012AE11 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012AE15 push esi
    CallAt(c, R32(0x922214u), 0x0012AE1C);  // 0012AE16 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012AE1C add esp, 0x04
    if (c.eax != 0) {  // 0012AE21 jz 0x0012AE30
        Push(c, c.esi);  // 0012AE23 push esi
        CallAt(c, 0x0011DB20, 0x0012AE29);  // 0012AE24 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012AE29 add esp, 0x04
        if (c.eax != 0) goto loc_0012AE39;  // 0012AE2E jnz 0x0012AE39
    }
    c.eax = R32(c.esp + 0x8u);  // 0012AE30 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012AE34 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012AE37 pop esi
    return Ret(c);  // 0012AE38 ret
loc_0012AE39:
    Push(c, 0xB42C3B83u);  // 0012AE39 push 0xB42C3B83
    c.ecx = c.eax;  // 0012AE3E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012AE45);  // 0012AE40 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012AE47 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012AE4D jz 0x0012AE5E
        c.eax = R32(c.eax);  // 0012AE4F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012AE53 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012AE57 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012AE5A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012AE5C pop esi
        return Ret(c);  // 0012AE5D ret
    }
    c.eax = c.ecx;  // 0012AE5E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012AE62 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012AE66 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012AE69 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012AE6B pop esi
    return Ret(c);  // 0012AE6C ret
}

// ScrField_Default_65637EE2 (0012AE70): adds key 0x65637EE2 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_65637EE2(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012AE70 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012AE74 push esi
    Push(c, c.eax);  // 0012AE75 push eax
    CallAt(c, 0x0011DB20, 0x0012AE7B);  // 0012AE76 call 0x0011DB20
    c.esi = c.eax;  // 0012AE7B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012AE7D add esp, 0x04
    if (c.esi == 0) {  // 0012AE82 jnz 0x0012AE89
        c.esi = 0x922E94u;  // 0012AE84 mov esi, 0x922E94
    }
    Push(c, 0x65637EE2u);  // 0012AE89 push 0x65637EE2
    c.ecx = c.esi;  // 0012AE8E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012AE95);  // 0012AE90 call 0x0011DB70
    if (c.eax == 0) {  // 0012AE97 jnz 0x0012AEA6
        Push(c, c.eax);  // 0012AE99 push eax
        Push(c, 0x65637EE2u);  // 0012AE9A push 0x65637EE2
        c.ecx = c.esi;  // 0012AE9F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012AEA6);  // 0012AEA1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012AEA6 pop esi
    return Ret(c);  // 0012AEA7 ret
}

// ScrField_IsSet_65637EE2 (0012AEB0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x65637EE2 there holds a defined value
void ScrField_IsSet_65637EE2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012AEB0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012AEB1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012AEB5 push esi
    CallAt(c, R32(0x922214u), 0x0012AEBC);  // 0012AEB6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012AEBC add esp, 0x04
    if (c.eax != 0) {  // 0012AEC1 jz 0x0012AED0
        Push(c, c.esi);  // 0012AEC3 push esi
        CallAt(c, 0x0011DB20, 0x0012AEC9);  // 0012AEC4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012AEC9 add esp, 0x04
        if (c.eax != 0) goto loc_0012AED9;  // 0012AECE jnz 0x0012AED9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012AED0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012AED4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012AED7 pop esi
    return Ret(c);  // 0012AED8 ret
loc_0012AED9:
    Push(c, 0x65637EE2u);  // 0012AED9 push 0x65637EE2
    c.ecx = c.eax;  // 0012AEDE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012AEE5);  // 0012AEE0 call 0x0011DB70
    if (c.eax != 0) {  // 0012AEE7 jz 0x0012AEFB
        c.eax = R32(c.eax);  // 0012AEE9 mov eax, [eax]
        ua = c.eax; ub = 0xFEFEFEFEu;
        c.eax = R32(c.esp + 0x8u);  // 0012AEF0 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012AEF4 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012AEF7 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012AEF9 pop esi
        return Ret(c);  // 0012AEFA ret
    }
    c.eax = 0u;  // 0012AEFB xor eax, eax
    ua = c.eax; ub = 0xFEFEFEFEu;
    c.eax = R32(c.esp + 0x8u);  // 0012AF02 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012AF06 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012AF09 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012AF0B pop esi
    return Ret(c);  // 0012AF0C ret
}

// ScrField_Slot_22282CA0 (0012AF10): the slot of key 0x22282CA0 in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_22282CA0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012AF10 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012AF14 push eax
    CallAt(c, 0x0011DB20, 0x0012AF1A);  // 0012AF15 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012AF1A add esp, 0x04
    if (c.eax == 0) {  // 0012AF1F jnz 0x0012AF26
        c.eax = 0x922E94u;  // 0012AF21 mov eax, 0x922E94
    }
    Push(c, 0x22282CA0u);  // 0012AF26 push 0x22282CA0
    c.ecx = c.eax;  // 0012AF2B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012AF32);  // 0012AF2D call 0x00458DA0
    return Ret(c);  // 0012AF32 ret
}

// ScrField_IsSet_22282CA0 (0012AF40): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x22282CA0 there holds a defined value
void ScrField_IsSet_22282CA0(X86Context& c) {
    Push(c, c.ecx);  // 0012AF40 push ecx
    Push(c, c.esi);  // 0012AF41 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012AF42 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012AF46 push esi
    CallAt(c, R32(0x922214u), 0x0012AF4D);  // 0012AF47 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012AF4D add esp, 0x04
    if (c.eax != 0) {  // 0012AF52 jz 0x0012AF61
        Push(c, c.esi);  // 0012AF54 push esi
        CallAt(c, 0x0011DB20, 0x0012AF5A);  // 0012AF55 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012AF5A add esp, 0x04
        if (c.eax != 0) goto loc_0012AF6B;  // 0012AF5F jnz 0x0012AF6B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012AF61 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012AF65 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012AF68 pop esi
    c.ecx = Pop(c);  // 0012AF69 pop ecx
    return Ret(c);  // 0012AF6A ret
loc_0012AF6B:
    Push(c, 0x22282CA0u);  // 0012AF6B push 0x22282CA0
    c.ecx = c.esp + 0x8u;  // 0012AF70 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012AF74 push ecx
    c.ecx = c.eax;  // 0012AF75 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012AF7C);  // 0012AF77 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012AF7C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012AF7E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012AF84 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012AF87 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012AF8B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012AF92);  // 0012AF8D call 0x0011D640
    c.eax = c.esi;  // 0012AF92 mov eax, esi
    c.esi = Pop(c);  // 0012AF94 pop esi
    c.ecx = Pop(c);  // 0012AF95 pop ecx
    return Ret(c);  // 0012AF96 ret
}

// ScrField_Default_382B25 (0012AFA0): adds key 0x382B25 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_382B25(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012AFA0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012AFA4 push esi
    Push(c, c.eax);  // 0012AFA5 push eax
    CallAt(c, 0x0011DB20, 0x0012AFAB);  // 0012AFA6 call 0x0011DB20
    c.esi = c.eax;  // 0012AFAB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012AFAD add esp, 0x04
    if (c.esi == 0) {  // 0012AFB2 jnz 0x0012AFB9
        c.esi = 0x922E94u;  // 0012AFB4 mov esi, 0x922E94
    }
    Push(c, 0x382B25u);  // 0012AFB9 push 0x382B25
    c.ecx = c.esi;  // 0012AFBE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012AFC5);  // 0012AFC0 call 0x0011DB70
    if (c.eax == 0) {  // 0012AFC7 jnz 0x0012AFDB
        c.eax = R32(0x922EC0u);  // 0012AFC9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012AFCE push eax
        Push(c, 0x382B25u);  // 0012AFCF push 0x382B25
        c.ecx = c.esi;  // 0012AFD4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012AFDB);  // 0012AFD6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012AFDB pop esi
    return Ret(c);  // 0012AFDC ret
}

// ScrField_IsSet_382B25 (0012AFE0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x382B25 there holds a defined value
void ScrField_IsSet_382B25(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012AFE0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012AFE1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012AFE5 push esi
    CallAt(c, R32(0x922214u), 0x0012AFEC);  // 0012AFE6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012AFEC add esp, 0x04
    if (c.eax != 0) {  // 0012AFF1 jz 0x0012B000
        Push(c, c.esi);  // 0012AFF3 push esi
        CallAt(c, 0x0011DB20, 0x0012AFF9);  // 0012AFF4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012AFF9 add esp, 0x04
        if (c.eax != 0) goto loc_0012B009;  // 0012AFFE jnz 0x0012B009
    }
    c.eax = R32(c.esp + 0x8u);  // 0012B000 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012B004 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B007 pop esi
    return Ret(c);  // 0012B008 ret
loc_0012B009:
    Push(c, 0x382B25u);  // 0012B009 push 0x382B25
    c.ecx = c.eax;  // 0012B00E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012B015);  // 0012B010 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012B017 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012B01D jz 0x0012B02E
        c.eax = R32(c.eax);  // 0012B01F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012B023 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B027 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B02A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012B02C pop esi
        return Ret(c);  // 0012B02D ret
    }
    c.eax = c.ecx;  // 0012B02E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012B032 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B036 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B039 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012B03B pop esi
    return Ret(c);  // 0012B03C ret
}

// ScrField_Default_98D8D171 (0012B040): adds key 0x98D8D171 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_98D8D171(X86Context& c) {
    Push(c, c.ecx);  // 0012B040 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012B041 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012B045 push esi
    Push(c, c.eax);  // 0012B046 push eax
    CallAt(c, 0x0011DB20, 0x0012B04C);  // 0012B047 call 0x0011DB20
    c.esi = c.eax;  // 0012B04C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012B04E add esp, 0x04
    if (c.esi == 0) {  // 0012B053 jnz 0x0012B05A
        c.esi = 0x922E94u;  // 0012B055 mov esi, 0x922E94
    }
    Push(c, 0x98D8D171u);  // 0012B05A push 0x98D8D171
    c.ecx = c.esi;  // 0012B05F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012B066);  // 0012B061 call 0x0011DB70
    if (c.eax == 0) {  // 0012B068 jnz 0x0012B085
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012B06A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012B070 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012B074 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012B078 push edx
        Push(c, 0x98D8D171u);  // 0012B079 push 0x98D8D171
        c.ecx = c.esi;  // 0012B07E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012B085);  // 0012B080 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012B085 pop esi
    c.ecx = Pop(c);  // 0012B086 pop ecx
    return Ret(c);  // 0012B087 ret
}

// ScrField_IsSet_98D8D171 (0012B090): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x98D8D171 there holds a defined value
void ScrField_IsSet_98D8D171(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012B090 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012B091 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012B095 push esi
    CallAt(c, R32(0x922214u), 0x0012B09C);  // 0012B096 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B09C add esp, 0x04
    if (c.eax != 0) {  // 0012B0A1 jz 0x0012B0B0
        Push(c, c.esi);  // 0012B0A3 push esi
        CallAt(c, 0x0011DB20, 0x0012B0A9);  // 0012B0A4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B0A9 add esp, 0x04
        if (c.eax != 0) goto loc_0012B0B9;  // 0012B0AE jnz 0x0012B0B9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012B0B0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012B0B4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B0B7 pop esi
    return Ret(c);  // 0012B0B8 ret
loc_0012B0B9:
    Push(c, 0x98D8D171u);  // 0012B0B9 push 0x98D8D171
    c.ecx = c.eax;  // 0012B0BE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012B0C5);  // 0012B0C0 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012B0C7 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012B0CD jz 0x0012B0DE
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012B0CF mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012B0D3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B0D7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B0DA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012B0DC pop esi
        return Ret(c);  // 0012B0DD ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012B0DE mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012B0E2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B0E6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B0E9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012B0EB pop esi
    return Ret(c);  // 0012B0EC ret
}

// ScrField_Default_D850F89E (0012B0F0): adds key 0xD850F89E to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_D850F89E(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012B0F0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012B0F4 push esi
    Push(c, c.eax);  // 0012B0F5 push eax
    CallAt(c, 0x0011DB20, 0x0012B0FB);  // 0012B0F6 call 0x0011DB20
    c.esi = c.eax;  // 0012B0FB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012B0FD add esp, 0x04
    if (c.esi == 0) {  // 0012B102 jnz 0x0012B109
        c.esi = 0x922E94u;  // 0012B104 mov esi, 0x922E94
    }
    Push(c, 0xD850F89Eu);  // 0012B109 push 0xD850F89E
    c.ecx = c.esi;  // 0012B10E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012B115);  // 0012B110 call 0x0011DB70
    if (c.eax == 0) {  // 0012B117 jnz 0x0012B126
        Push(c, c.eax);  // 0012B119 push eax
        Push(c, 0xD850F89Eu);  // 0012B11A push 0xD850F89E
        c.ecx = c.esi;  // 0012B11F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012B126);  // 0012B121 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012B126 pop esi
    return Ret(c);  // 0012B127 ret
}

// ScrField_IsSet_D850F89E (0012B130): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xD850F89E there holds a defined value
void ScrField_IsSet_D850F89E(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012B130 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012B131 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012B135 push esi
    CallAt(c, R32(0x922214u), 0x0012B13C);  // 0012B136 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B13C add esp, 0x04
    if (c.eax != 0) {  // 0012B141 jz 0x0012B150
        Push(c, c.esi);  // 0012B143 push esi
        CallAt(c, 0x0011DB20, 0x0012B149);  // 0012B144 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B149 add esp, 0x04
        if (c.eax != 0) goto loc_0012B159;  // 0012B14E jnz 0x0012B159
    }
    c.eax = R32(c.esp + 0x8u);  // 0012B150 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012B154 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B157 pop esi
    return Ret(c);  // 0012B158 ret
loc_0012B159:
    Push(c, 0xD850F89Eu);  // 0012B159 push 0xD850F89E
    c.ecx = c.eax;  // 0012B15E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012B165);  // 0012B160 call 0x0011DB70
    if (c.eax != 0) {  // 0012B167 jz 0x0012B17B
        c.eax = R32(c.eax);  // 0012B169 mov eax, [eax]
        ua = c.eax; ub = 0xFEFEFEFEu;
        c.eax = R32(c.esp + 0x8u);  // 0012B170 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B174 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B177 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012B179 pop esi
        return Ret(c);  // 0012B17A ret
    }
    c.eax = 0u;  // 0012B17B xor eax, eax
    ua = c.eax; ub = 0xFEFEFEFEu;
    c.eax = R32(c.esp + 0x8u);  // 0012B182 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B186 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B189 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012B18B pop esi
    return Ret(c);  // 0012B18C ret
}

// ScrField_Slot_2A11980E (0012B190): the slot of key 0x2A11980E in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_2A11980E(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012B190 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012B194 push eax
    CallAt(c, 0x0011DB20, 0x0012B19A);  // 0012B195 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012B19A add esp, 0x04
    if (c.eax == 0) {  // 0012B19F jnz 0x0012B1A6
        c.eax = 0x922E94u;  // 0012B1A1 mov eax, 0x922E94
    }
    Push(c, 0x2A11980Eu);  // 0012B1A6 push 0x2A11980E
    c.ecx = c.eax;  // 0012B1AB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012B1B2);  // 0012B1AD call 0x00458DA0
    return Ret(c);  // 0012B1B2 ret
}

// ScrField_IsSet_2A11980E (0012B1C0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x2A11980E there holds a defined value
void ScrField_IsSet_2A11980E(X86Context& c) {
    Push(c, c.ecx);  // 0012B1C0 push ecx
    Push(c, c.esi);  // 0012B1C1 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012B1C2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012B1C6 push esi
    CallAt(c, R32(0x922214u), 0x0012B1CD);  // 0012B1C7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B1CD add esp, 0x04
    if (c.eax != 0) {  // 0012B1D2 jz 0x0012B1E1
        Push(c, c.esi);  // 0012B1D4 push esi
        CallAt(c, 0x0011DB20, 0x0012B1DA);  // 0012B1D5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B1DA add esp, 0x04
        if (c.eax != 0) goto loc_0012B1EB;  // 0012B1DF jnz 0x0012B1EB
    }
    c.eax = R32(c.esp + 0xCu);  // 0012B1E1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012B1E5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B1E8 pop esi
    c.ecx = Pop(c);  // 0012B1E9 pop ecx
    return Ret(c);  // 0012B1EA ret
loc_0012B1EB:
    Push(c, 0x2A11980Eu);  // 0012B1EB push 0x2A11980E
    c.ecx = c.esp + 0x8u;  // 0012B1F0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012B1F4 push ecx
    c.ecx = c.eax;  // 0012B1F5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012B1FC);  // 0012B1F7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012B1FC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012B1FE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012B204 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012B207 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012B20B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012B212);  // 0012B20D call 0x0011D640
    c.eax = c.esi;  // 0012B212 mov eax, esi
    c.esi = Pop(c);  // 0012B214 pop esi
    c.ecx = Pop(c);  // 0012B215 pop ecx
    return Ret(c);  // 0012B216 ret
}

// ScrField_Slot_B8EAFADD (0012B220): the slot of key 0xB8EAFADD in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_B8EAFADD(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012B220 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012B224 push eax
    CallAt(c, 0x0011DB20, 0x0012B22A);  // 0012B225 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012B22A add esp, 0x04
    if (c.eax == 0) {  // 0012B22F jnz 0x0012B236
        c.eax = 0x922E94u;  // 0012B231 mov eax, 0x922E94
    }
    Push(c, 0xB8EAFADDu);  // 0012B236 push 0xB8EAFADD
    c.ecx = c.eax;  // 0012B23B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012B242);  // 0012B23D call 0x00458DA0
    return Ret(c);  // 0012B242 ret
}

// ScrField_IsSet_B8EAFADD (0012B250): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xB8EAFADD there holds a defined value
void ScrField_IsSet_B8EAFADD(X86Context& c) {
    Push(c, c.ecx);  // 0012B250 push ecx
    Push(c, c.esi);  // 0012B251 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012B252 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012B256 push esi
    CallAt(c, R32(0x922214u), 0x0012B25D);  // 0012B257 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B25D add esp, 0x04
    if (c.eax != 0) {  // 0012B262 jz 0x0012B271
        Push(c, c.esi);  // 0012B264 push esi
        CallAt(c, 0x0011DB20, 0x0012B26A);  // 0012B265 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B26A add esp, 0x04
        if (c.eax != 0) goto loc_0012B27B;  // 0012B26F jnz 0x0012B27B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012B271 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012B275 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B278 pop esi
    c.ecx = Pop(c);  // 0012B279 pop ecx
    return Ret(c);  // 0012B27A ret
loc_0012B27B:
    Push(c, 0xB8EAFADDu);  // 0012B27B push 0xB8EAFADD
    c.ecx = c.esp + 0x8u;  // 0012B280 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012B284 push ecx
    c.ecx = c.eax;  // 0012B285 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012B28C);  // 0012B287 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012B28C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012B28E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012B294 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012B297 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012B29B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012B2A2);  // 0012B29D call 0x0011D640
    c.eax = c.esi;  // 0012B2A2 mov eax, esi
    c.esi = Pop(c);  // 0012B2A4 pop esi
    c.ecx = Pop(c);  // 0012B2A5 pop ecx
    return Ret(c);  // 0012B2A6 ret
}

// ScrField_Default_C0F54BD3 (0012B2B0): adds key 0xC0F54BD3 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_C0F54BD3(X86Context& c) {
    Push(c, c.ecx);  // 0012B2B0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012B2B1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012B2B5 push esi
    Push(c, c.eax);  // 0012B2B6 push eax
    CallAt(c, 0x0011DB20, 0x0012B2BC);  // 0012B2B7 call 0x0011DB20
    c.esi = c.eax;  // 0012B2BC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012B2BE add esp, 0x04
    if (c.esi == 0) {  // 0012B2C3 jnz 0x0012B2CA
        c.esi = 0x922E94u;  // 0012B2C5 mov esi, 0x922E94
    }
    Push(c, 0xC0F54BD3u);  // 0012B2CA push 0xC0F54BD3
    c.ecx = c.esi;  // 0012B2CF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012B2D6);  // 0012B2D1 call 0x0011DB70
    if (c.eax == 0) {  // 0012B2D8 jnz 0x0012B2F5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012B2DA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012B2E0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012B2E4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012B2E8 push edx
        Push(c, 0xC0F54BD3u);  // 0012B2E9 push 0xC0F54BD3
        c.ecx = c.esi;  // 0012B2EE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012B2F5);  // 0012B2F0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012B2F5 pop esi
    c.ecx = Pop(c);  // 0012B2F6 pop ecx
    return Ret(c);  // 0012B2F7 ret
}

// ScrField_IsSet_C0F54BD3 (0012B300): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xC0F54BD3 there holds a defined value
void ScrField_IsSet_C0F54BD3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012B300 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012B301 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012B305 push esi
    CallAt(c, R32(0x922214u), 0x0012B30C);  // 0012B306 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B30C add esp, 0x04
    if (c.eax != 0) {  // 0012B311 jz 0x0012B320
        Push(c, c.esi);  // 0012B313 push esi
        CallAt(c, 0x0011DB20, 0x0012B319);  // 0012B314 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B319 add esp, 0x04
        if (c.eax != 0) goto loc_0012B329;  // 0012B31E jnz 0x0012B329
    }
    c.eax = R32(c.esp + 0x8u);  // 0012B320 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012B324 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B327 pop esi
    return Ret(c);  // 0012B328 ret
loc_0012B329:
    Push(c, 0xC0F54BD3u);  // 0012B329 push 0xC0F54BD3
    c.ecx = c.eax;  // 0012B32E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012B335);  // 0012B330 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012B337 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012B33D jz 0x0012B34E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012B33F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012B343 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B347 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B34A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012B34C pop esi
        return Ret(c);  // 0012B34D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012B34E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012B352 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B356 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B359 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012B35B pop esi
    return Ret(c);  // 0012B35C ret
}

// ScrField_Default_70C2E5BB (0012B360): adds key 0x70C2E5BB to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_70C2E5BB(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012B360 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012B364 push esi
    Push(c, c.eax);  // 0012B365 push eax
    CallAt(c, 0x0011DB20, 0x0012B36B);  // 0012B366 call 0x0011DB20
    c.esi = c.eax;  // 0012B36B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012B36D add esp, 0x04
    if (c.esi == 0) {  // 0012B372 jnz 0x0012B379
        c.esi = 0x922E94u;  // 0012B374 mov esi, 0x922E94
    }
    Push(c, 0x70C2E5BBu);  // 0012B379 push 0x70C2E5BB
    c.ecx = c.esi;  // 0012B37E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012B385);  // 0012B380 call 0x0011DB70
    if (c.eax == 0) {  // 0012B387 jnz 0x0012B39B
        c.eax = R32(0x922EC0u);  // 0012B389 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012B38E push eax
        Push(c, 0x70C2E5BBu);  // 0012B38F push 0x70C2E5BB
        c.ecx = c.esi;  // 0012B394 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012B39B);  // 0012B396 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012B39B pop esi
    return Ret(c);  // 0012B39C ret
}

// ScrField_IsSet_70C2E5BB (0012B3A0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x70C2E5BB there holds a defined value
void ScrField_IsSet_70C2E5BB(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012B3A0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012B3A1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012B3A5 push esi
    CallAt(c, R32(0x922214u), 0x0012B3AC);  // 0012B3A6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B3AC add esp, 0x04
    if (c.eax != 0) {  // 0012B3B1 jz 0x0012B3C0
        Push(c, c.esi);  // 0012B3B3 push esi
        CallAt(c, 0x0011DB20, 0x0012B3B9);  // 0012B3B4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B3B9 add esp, 0x04
        if (c.eax != 0) goto loc_0012B3C9;  // 0012B3BE jnz 0x0012B3C9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012B3C0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012B3C4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B3C7 pop esi
    return Ret(c);  // 0012B3C8 ret
loc_0012B3C9:
    Push(c, 0x70C2E5BBu);  // 0012B3C9 push 0x70C2E5BB
    c.ecx = c.eax;  // 0012B3CE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012B3D5);  // 0012B3D0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012B3D7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012B3DD jz 0x0012B3EE
        c.eax = R32(c.eax);  // 0012B3DF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012B3E3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B3E7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B3EA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012B3EC pop esi
        return Ret(c);  // 0012B3ED ret
    }
    c.eax = c.ecx;  // 0012B3EE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012B3F2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B3F6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B3F9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012B3FB pop esi
    return Ret(c);  // 0012B3FC ret
}

// ScrField_Default_398AE8 (0012B4E0): adds key 0x398AE8 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with -1 when missing
void ScrField_Default_398AE8(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012B4E0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012B4E4 push esi
    Push(c, c.eax);  // 0012B4E5 push eax
    CallAt(c, 0x0011DB20, 0x0012B4EB);  // 0012B4E6 call 0x0011DB20
    c.esi = c.eax;  // 0012B4EB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012B4ED add esp, 0x04
    if (c.esi == 0) {  // 0012B4F2 jnz 0x0012B4F9
        c.esi = 0x922E94u;  // 0012B4F4 mov esi, 0x922E94
    }
    Push(c, 0x398AE8u);  // 0012B4F9 push 0x398AE8
    c.ecx = c.esi;  // 0012B4FE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012B505);  // 0012B500 call 0x0011DB70
    if (c.eax == 0) {  // 0012B507 jnz 0x0012B517
        Push(c, 0xFFFFFFFFu);  // 0012B509 push 0xFFFFFFFF
        Push(c, 0x398AE8u);  // 0012B50B push 0x398AE8
        c.ecx = c.esi;  // 0012B510 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012B517);  // 0012B512 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012B517 pop esi
    return Ret(c);  // 0012B518 ret
}

// ScrField_IsSet_398AE8 (0012B520): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x398AE8 there holds a defined value
void ScrField_IsSet_398AE8(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012B520 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012B521 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012B525 push esi
    CallAt(c, R32(0x922214u), 0x0012B52C);  // 0012B526 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B52C add esp, 0x04
    if (c.eax != 0) {  // 0012B531 jz 0x0012B540
        Push(c, c.esi);  // 0012B533 push esi
        CallAt(c, 0x0011DB20, 0x0012B539);  // 0012B534 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B539 add esp, 0x04
        if (c.eax != 0) goto loc_0012B549;  // 0012B53E jnz 0x0012B549
    }
    c.eax = R32(c.esp + 0x8u);  // 0012B540 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012B544 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B547 pop esi
    return Ret(c);  // 0012B548 ret
loc_0012B549:
    Push(c, 0x398AE8u);  // 0012B549 push 0x398AE8
    c.ecx = c.eax;  // 0012B54E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012B555);  // 0012B550 call 0x0011DB70
    if (c.eax != 0) {  // 0012B557 jz 0x0012B569
        c.eax = R32(c.eax);  // 0012B559 mov eax, [eax]
        ua = c.eax; ub = 0xFFFFFFFFu;
        c.eax = R32(c.esp + 0x8u);  // 0012B55E mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B562 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B565 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012B567 pop esi
        return Ret(c);  // 0012B568 ret
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 0012B569 or eax, 0xFFFFFFFF
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.eax = R32(c.esp + 0x8u);  // 0012B56F mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B573 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B576 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012B578 pop esi
    return Ret(c);  // 0012B579 ret
}

// ScrField_IsSet_3873520A (0012B5D0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x3873520A there holds a defined value
void ScrField_IsSet_3873520A(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0012B5D0 push ecx
    Push(c, c.esi);  // 0012B5D1 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012B5D2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012B5D6 push esi
    CallAt(c, R32(0x922214u), 0x0012B5DD);  // 0012B5D7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B5DD add esp, 0x04
    if (c.eax != 0) {  // 0012B5E2 jz 0x0012B5F1
        Push(c, c.esi);  // 0012B5E4 push esi
        CallAt(c, 0x0011DB20, 0x0012B5EA);  // 0012B5E5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B5EA add esp, 0x04
        if (c.eax != 0) goto loc_0012B5FB;  // 0012B5EF jnz 0x0012B5FB
    }
    c.eax = R32(c.esp + 0xCu);  // 0012B5F1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012B5F5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B5F8 pop esi
    c.ecx = Pop(c);  // 0012B5F9 pop ecx
    return Ret(c);  // 0012B5FA ret
loc_0012B5FB:
    Push(c, 0x3873520Au);  // 0012B5FB push 0x3873520A
    c.ecx = c.eax;  // 0012B600 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012B607);  // 0012B602 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 0012B609 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 0012B611 jz 0x0012B617
        c.eax = R32(c.eax);  // 0012B613 mov eax, [eax]
        goto loc_0012B621;  // 0012B615 jmp 0x0012B621
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0012B617 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 0012B61D mov eax, [esp+0x04]
loc_0012B621:
    W32(c.esp + 0x4u, c.eax);  // 0012B621 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 0012B625 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0012B62E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0012B632 jnp 0x0012B647
        c.eax = 0x1u;  // 0012B634 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 0012B63B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012B63F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B642 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012B644 pop esi
        c.ecx = Pop(c);  // 0012B645 pop ecx
        return Ret(c);  // 0012B646 ret
    }
    c.eax = 0u;  // 0012B647 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 0012B64B mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012B64F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B652 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012B654 pop esi
    c.ecx = Pop(c);  // 0012B655 pop ecx
    return Ret(c);  // 0012B656 ret
}

// ScrField_Default_5F01D656 (0012B6F0): adds key 0x5F01D656 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_5F01D656(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012B6F0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012B6F4 push esi
    Push(c, c.eax);  // 0012B6F5 push eax
    CallAt(c, 0x0011DB20, 0x0012B6FB);  // 0012B6F6 call 0x0011DB20
    c.esi = c.eax;  // 0012B6FB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012B6FD add esp, 0x04
    if (c.esi == 0) {  // 0012B702 jnz 0x0012B709
        c.esi = 0x922E94u;  // 0012B704 mov esi, 0x922E94
    }
    Push(c, 0x5F01D656u);  // 0012B709 push 0x5F01D656
    c.ecx = c.esi;  // 0012B70E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012B715);  // 0012B710 call 0x0011DB70
    if (c.eax == 0) {  // 0012B717 jnz 0x0012B72B
        c.eax = R32(0x922EC0u);  // 0012B719 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012B71E push eax
        Push(c, 0x5F01D656u);  // 0012B71F push 0x5F01D656
        c.ecx = c.esi;  // 0012B724 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012B72B);  // 0012B726 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012B72B pop esi
    return Ret(c);  // 0012B72C ret
}

// ScrField_IsSet_5F01D656 (0012B730): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x5F01D656 there holds a defined value
void ScrField_IsSet_5F01D656(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012B730 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012B731 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012B735 push esi
    CallAt(c, R32(0x922214u), 0x0012B73C);  // 0012B736 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B73C add esp, 0x04
    if (c.eax != 0) {  // 0012B741 jz 0x0012B750
        Push(c, c.esi);  // 0012B743 push esi
        CallAt(c, 0x0011DB20, 0x0012B749);  // 0012B744 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B749 add esp, 0x04
        if (c.eax != 0) goto loc_0012B759;  // 0012B74E jnz 0x0012B759
    }
    c.eax = R32(c.esp + 0x8u);  // 0012B750 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012B754 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B757 pop esi
    return Ret(c);  // 0012B758 ret
loc_0012B759:
    Push(c, 0x5F01D656u);  // 0012B759 push 0x5F01D656
    c.ecx = c.eax;  // 0012B75E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012B765);  // 0012B760 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012B767 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012B76D jz 0x0012B77E
        c.eax = R32(c.eax);  // 0012B76F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012B773 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B777 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B77A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012B77C pop esi
        return Ret(c);  // 0012B77D ret
    }
    c.eax = c.ecx;  // 0012B77E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012B782 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B786 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B789 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012B78B pop esi
    return Ret(c);  // 0012B78C ret
}

// ScrField_Default_C3F4BDFC (0012B790): adds key 0xC3F4BDFC to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_C3F4BDFC(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012B790 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012B794 push esi
    Push(c, c.eax);  // 0012B795 push eax
    CallAt(c, 0x0011DB20, 0x0012B79B);  // 0012B796 call 0x0011DB20
    c.esi = c.eax;  // 0012B79B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012B79D add esp, 0x04
    if (c.esi == 0) {  // 0012B7A2 jnz 0x0012B7A9
        c.esi = 0x922E94u;  // 0012B7A4 mov esi, 0x922E94
    }
    Push(c, 0xC3F4BDFCu);  // 0012B7A9 push 0xC3F4BDFC
    c.ecx = c.esi;  // 0012B7AE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012B7B5);  // 0012B7B0 call 0x0011DB70
    if (c.eax == 0) {  // 0012B7B7 jnz 0x0012B7C6
        Push(c, c.eax);  // 0012B7B9 push eax
        Push(c, 0xC3F4BDFCu);  // 0012B7BA push 0xC3F4BDFC
        c.ecx = c.esi;  // 0012B7BF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012B7C6);  // 0012B7C1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012B7C6 pop esi
    return Ret(c);  // 0012B7C7 ret
}

// ScrField_IsSet_C3F4BDFC (0012B7D0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xC3F4BDFC there holds a defined value
void ScrField_IsSet_C3F4BDFC(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012B7D0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012B7D1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012B7D5 push esi
    CallAt(c, R32(0x922214u), 0x0012B7DC);  // 0012B7D6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B7DC add esp, 0x04
    if (c.eax != 0) {  // 0012B7E1 jz 0x0012B7F0
        Push(c, c.esi);  // 0012B7E3 push esi
        CallAt(c, 0x0011DB20, 0x0012B7E9);  // 0012B7E4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B7E9 add esp, 0x04
        if (c.eax != 0) goto loc_0012B7F9;  // 0012B7EE jnz 0x0012B7F9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012B7F0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012B7F4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B7F7 pop esi
    return Ret(c);  // 0012B7F8 ret
loc_0012B7F9:
    Push(c, 0xC3F4BDFCu);  // 0012B7F9 push 0xC3F4BDFC
    c.ecx = c.eax;  // 0012B7FE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012B805);  // 0012B800 call 0x0011DB70
    if (c.eax != 0) {  // 0012B807 jz 0x0012B81B
        c.eax = R32(c.eax);  // 0012B809 mov eax, [eax]
        ua = c.eax; ub = 0xFEFEFEFEu;
        c.eax = R32(c.esp + 0x8u);  // 0012B810 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B814 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B817 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012B819 pop esi
        return Ret(c);  // 0012B81A ret
    }
    c.eax = 0u;  // 0012B81B xor eax, eax
    ua = c.eax; ub = 0xFEFEFEFEu;
    c.eax = R32(c.esp + 0x8u);  // 0012B822 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B826 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B829 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012B82B pop esi
    return Ret(c);  // 0012B82C ret
}

// ScrField_Default_8473DD9D (0012B830): adds key 0x8473DD9D to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_8473DD9D(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012B830 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012B834 push esi
    Push(c, c.eax);  // 0012B835 push eax
    CallAt(c, 0x0011DB20, 0x0012B83B);  // 0012B836 call 0x0011DB20
    c.esi = c.eax;  // 0012B83B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012B83D add esp, 0x04
    if (c.esi == 0) {  // 0012B842 jnz 0x0012B849
        c.esi = 0x922E94u;  // 0012B844 mov esi, 0x922E94
    }
    Push(c, 0x8473DD9Du);  // 0012B849 push 0x8473DD9D
    c.ecx = c.esi;  // 0012B84E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012B855);  // 0012B850 call 0x0011DB70
    if (c.eax == 0) {  // 0012B857 jnz 0x0012B86B
        c.eax = R32(0x922EC0u);  // 0012B859 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012B85E push eax
        Push(c, 0x8473DD9Du);  // 0012B85F push 0x8473DD9D
        c.ecx = c.esi;  // 0012B864 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012B86B);  // 0012B866 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012B86B pop esi
    return Ret(c);  // 0012B86C ret
}

// ScrField_Default_B8826C68 (0012B8D0): adds key 0xB8826C68 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_B8826C68(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012B8D0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012B8D4 push esi
    Push(c, c.eax);  // 0012B8D5 push eax
    CallAt(c, 0x0011DB20, 0x0012B8DB);  // 0012B8D6 call 0x0011DB20
    c.esi = c.eax;  // 0012B8DB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012B8DD add esp, 0x04
    if (c.esi == 0) {  // 0012B8E2 jnz 0x0012B8E9
        c.esi = 0x922E94u;  // 0012B8E4 mov esi, 0x922E94
    }
    Push(c, 0xB8826C68u);  // 0012B8E9 push 0xB8826C68
    c.ecx = c.esi;  // 0012B8EE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012B8F5);  // 0012B8F0 call 0x0011DB70
    if (c.eax == 0) {  // 0012B8F7 jnz 0x0012B90B
        c.eax = R32(0x922EC0u);  // 0012B8F9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012B8FE push eax
        Push(c, 0xB8826C68u);  // 0012B8FF push 0xB8826C68
        c.ecx = c.esi;  // 0012B904 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012B90B);  // 0012B906 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012B90B pop esi
    return Ret(c);  // 0012B90C ret
}

// ScrField_IsSet_B8826C68 (0012B910): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xB8826C68 there holds a defined value
void ScrField_IsSet_B8826C68(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012B910 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012B911 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012B915 push esi
    CallAt(c, R32(0x922214u), 0x0012B91C);  // 0012B916 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B91C add esp, 0x04
    if (c.eax != 0) {  // 0012B921 jz 0x0012B930
        Push(c, c.esi);  // 0012B923 push esi
        CallAt(c, 0x0011DB20, 0x0012B929);  // 0012B924 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B929 add esp, 0x04
        if (c.eax != 0) goto loc_0012B939;  // 0012B92E jnz 0x0012B939
    }
    c.eax = R32(c.esp + 0x8u);  // 0012B930 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012B934 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B937 pop esi
    return Ret(c);  // 0012B938 ret
loc_0012B939:
    Push(c, 0xB8826C68u);  // 0012B939 push 0xB8826C68
    c.ecx = c.eax;  // 0012B93E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012B945);  // 0012B940 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012B947 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012B94D jz 0x0012B95E
        c.eax = R32(c.eax);  // 0012B94F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012B953 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B957 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B95A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012B95C pop esi
        return Ret(c);  // 0012B95D ret
    }
    c.eax = c.ecx;  // 0012B95E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012B962 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B966 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B969 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012B96B pop esi
    return Ret(c);  // 0012B96C ret
}

// ScrField_Default_5903940 (0012B9B0): adds key 0x5903940 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_5903940(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012B9B0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012B9B4 push esi
    Push(c, c.eax);  // 0012B9B5 push eax
    CallAt(c, 0x0011DB20, 0x0012B9BB);  // 0012B9B6 call 0x0011DB20
    c.esi = c.eax;  // 0012B9BB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012B9BD add esp, 0x04
    if (c.esi == 0) {  // 0012B9C2 jnz 0x0012B9C9
        c.esi = 0x922E94u;  // 0012B9C4 mov esi, 0x922E94
    }
    Push(c, 0x5903940u);  // 0012B9C9 push 0x5903940
    c.ecx = c.esi;  // 0012B9CE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012B9D5);  // 0012B9D0 call 0x0011DB70
    if (c.eax == 0) {  // 0012B9D7 jnz 0x0012B9EB
        c.eax = R32(0x922EC0u);  // 0012B9D9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012B9DE push eax
        Push(c, 0x5903940u);  // 0012B9DF push 0x5903940
        c.ecx = c.esi;  // 0012B9E4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012B9EB);  // 0012B9E6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012B9EB pop esi
    return Ret(c);  // 0012B9EC ret
}

// ScrField_IsSet_5903940 (0012B9F0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x5903940 there holds a defined value
void ScrField_IsSet_5903940(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012B9F0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012B9F1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012B9F5 push esi
    CallAt(c, R32(0x922214u), 0x0012B9FC);  // 0012B9F6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B9FC add esp, 0x04
    if (c.eax != 0) {  // 0012BA01 jz 0x0012BA10
        Push(c, c.esi);  // 0012BA03 push esi
        CallAt(c, 0x0011DB20, 0x0012BA09);  // 0012BA04 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012BA09 add esp, 0x04
        if (c.eax != 0) goto loc_0012BA19;  // 0012BA0E jnz 0x0012BA19
    }
    c.eax = R32(c.esp + 0x8u);  // 0012BA10 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012BA14 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012BA17 pop esi
    return Ret(c);  // 0012BA18 ret
loc_0012BA19:
    Push(c, 0x5903940u);  // 0012BA19 push 0x5903940
    c.ecx = c.eax;  // 0012BA1E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012BA25);  // 0012BA20 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012BA27 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012BA2D jz 0x0012BA3E
        c.eax = R32(c.eax);  // 0012BA2F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012BA33 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012BA37 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012BA3A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012BA3C pop esi
        return Ret(c);  // 0012BA3D ret
    }
    c.eax = c.ecx;  // 0012BA3E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012BA42 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012BA46 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012BA49 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012BA4B pop esi
    return Ret(c);  // 0012BA4C ret
}

// ScrField_Default_B31E91B0 (0012BA50): adds key 0xB31E91B0 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_B31E91B0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012BA50 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012BA54 push esi
    Push(c, c.eax);  // 0012BA55 push eax
    CallAt(c, 0x0011DB20, 0x0012BA5B);  // 0012BA56 call 0x0011DB20
    c.esi = c.eax;  // 0012BA5B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012BA5D add esp, 0x04
    if (c.esi == 0) {  // 0012BA62 jnz 0x0012BA69
        c.esi = 0x922E94u;  // 0012BA64 mov esi, 0x922E94
    }
    Push(c, 0xB31E91B0u);  // 0012BA69 push 0xB31E91B0
    c.ecx = c.esi;  // 0012BA6E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012BA75);  // 0012BA70 call 0x0011DB70
    if (c.eax == 0) {  // 0012BA77 jnz 0x0012BA8B
        c.eax = R32(0x922EC0u);  // 0012BA79 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012BA7E push eax
        Push(c, 0xB31E91B0u);  // 0012BA7F push 0xB31E91B0
        c.ecx = c.esi;  // 0012BA84 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012BA8B);  // 0012BA86 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012BA8B pop esi
    return Ret(c);  // 0012BA8C ret
}

// ScrField_IsSet_B31E91B0 (0012BA90): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xB31E91B0 there holds a defined value
void ScrField_IsSet_B31E91B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012BA90 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012BA91 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012BA95 push esi
    CallAt(c, R32(0x922214u), 0x0012BA9C);  // 0012BA96 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012BA9C add esp, 0x04
    if (c.eax != 0) {  // 0012BAA1 jz 0x0012BAB0
        Push(c, c.esi);  // 0012BAA3 push esi
        CallAt(c, 0x0011DB20, 0x0012BAA9);  // 0012BAA4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012BAA9 add esp, 0x04
        if (c.eax != 0) goto loc_0012BAB9;  // 0012BAAE jnz 0x0012BAB9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012BAB0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012BAB4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012BAB7 pop esi
    return Ret(c);  // 0012BAB8 ret
loc_0012BAB9:
    Push(c, 0xB31E91B0u);  // 0012BAB9 push 0xB31E91B0
    c.ecx = c.eax;  // 0012BABE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012BAC5);  // 0012BAC0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012BAC7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012BACD jz 0x0012BADE
        c.eax = R32(c.eax);  // 0012BACF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012BAD3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012BAD7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012BADA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012BADC pop esi
        return Ret(c);  // 0012BADD ret
    }
    c.eax = c.ecx;  // 0012BADE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012BAE2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012BAE6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012BAE9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012BAEB pop esi
    return Ret(c);  // 0012BAEC ret
}

// ScrField_IsSet_5D2529A (0012BB20): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x5D2529A there holds a defined value
void ScrField_IsSet_5D2529A(X86Context& c) {
    Push(c, c.ecx);  // 0012BB20 push ecx
    Push(c, c.esi);  // 0012BB21 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012BB22 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012BB26 push esi
    CallAt(c, R32(0x922214u), 0x0012BB2D);  // 0012BB27 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012BB2D add esp, 0x04
    if (c.eax != 0) {  // 0012BB32 jz 0x0012BB41
        Push(c, c.esi);  // 0012BB34 push esi
        CallAt(c, 0x0011DB20, 0x0012BB3A);  // 0012BB35 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012BB3A add esp, 0x04
        if (c.eax != 0) goto loc_0012BB4B;  // 0012BB3F jnz 0x0012BB4B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012BB41 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012BB45 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012BB48 pop esi
    c.ecx = Pop(c);  // 0012BB49 pop ecx
    return Ret(c);  // 0012BB4A ret
loc_0012BB4B:
    Push(c, 0x5D2529Au);  // 0012BB4B push 0x5D2529A
    c.ecx = c.esp + 0x8u;  // 0012BB50 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012BB54 push ecx
    c.ecx = c.eax;  // 0012BB55 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012BB5C);  // 0012BB57 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012BB5C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012BB5E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012BB64 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012BB67 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012BB6B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012BB72);  // 0012BB6D call 0x0011D640
    c.eax = c.esi;  // 0012BB72 mov eax, esi
    c.esi = Pop(c);  // 0012BB74 pop esi
    c.ecx = Pop(c);  // 0012BB75 pop ecx
    return Ret(c);  // 0012BB76 ret
}

// ScrField_Slot_CC2BACA1 (0012BC60): the slot of key 0xCC2BACA1 in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_CC2BACA1(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012BC60 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012BC64 push eax
    CallAt(c, 0x0011DB20, 0x0012BC6A);  // 0012BC65 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012BC6A add esp, 0x04
    if (c.eax == 0) {  // 0012BC6F jnz 0x0012BC76
        c.eax = 0x922E94u;  // 0012BC71 mov eax, 0x922E94
    }
    Push(c, 0xCC2BACA1u);  // 0012BC76 push 0xCC2BACA1
    c.ecx = c.eax;  // 0012BC7B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012BC82);  // 0012BC7D call 0x00458DA0
    return Ret(c);  // 0012BC82 ret
}

// ScrField_IsSet_CC2BACA1 (0012BC90): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xCC2BACA1 there holds a defined value
void ScrField_IsSet_CC2BACA1(X86Context& c) {
    Push(c, c.ecx);  // 0012BC90 push ecx
    Push(c, c.esi);  // 0012BC91 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012BC92 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012BC96 push esi
    CallAt(c, R32(0x922214u), 0x0012BC9D);  // 0012BC97 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012BC9D add esp, 0x04
    if (c.eax != 0) {  // 0012BCA2 jz 0x0012BCB1
        Push(c, c.esi);  // 0012BCA4 push esi
        CallAt(c, 0x0011DB20, 0x0012BCAA);  // 0012BCA5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012BCAA add esp, 0x04
        if (c.eax != 0) goto loc_0012BCBB;  // 0012BCAF jnz 0x0012BCBB
    }
    c.eax = R32(c.esp + 0xCu);  // 0012BCB1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012BCB5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012BCB8 pop esi
    c.ecx = Pop(c);  // 0012BCB9 pop ecx
    return Ret(c);  // 0012BCBA ret
loc_0012BCBB:
    Push(c, 0xCC2BACA1u);  // 0012BCBB push 0xCC2BACA1
    c.ecx = c.esp + 0x8u;  // 0012BCC0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012BCC4 push ecx
    c.ecx = c.eax;  // 0012BCC5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012BCCC);  // 0012BCC7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012BCCC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012BCCE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012BCD4 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012BCD7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012BCDB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012BCE2);  // 0012BCDD call 0x0011D640
    c.eax = c.esi;  // 0012BCE2 mov eax, esi
    c.esi = Pop(c);  // 0012BCE4 pop esi
    c.ecx = Pop(c);  // 0012BCE5 pop ecx
    return Ret(c);  // 0012BCE6 ret
}

// ScrField_IsSet_E2E8D8A5 (0012BD50): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xE2E8D8A5 there holds a defined value
void ScrField_IsSet_E2E8D8A5(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 0012BD50 sub esp, 0x0C
    Push(c, c.esi);  // 0012BD53 push esi
    c.esi = R32(c.esp + 0x18u);  // 0012BD54 mov esi, [esp+0x18]
    Push(c, c.esi);  // 0012BD58 push esi
    CallAt(c, R32(0x922214u), 0x0012BD5F);  // 0012BD59 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012BD5F add esp, 0x04
    if (c.eax != 0) {  // 0012BD64 jz 0x0012BD73
        Push(c, c.esi);  // 0012BD66 push esi
        CallAt(c, 0x0011DB20, 0x0012BD6C);  // 0012BD67 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012BD6C add esp, 0x04
        if (c.eax != 0) goto loc_0012BD7F;  // 0012BD71 jnz 0x0012BD7F
    }
    c.eax = R32(c.esp + 0x14u);  // 0012BD73 mov eax, [esp+0x14]
    W8(c.eax, uint8_t(0x0u));  // 0012BD77 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012BD7A pop esi
    c.esp = c.esp + 0xCu;  // 0012BD7B add esp, 0x0C
    return Ret(c);  // 0012BD7E ret
loc_0012BD7F:
    Push(c, 0xE2E8D8A5u);  // 0012BD7F push 0xE2E8D8A5
    c.ecx = c.eax;  // 0012BD84 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012BD8B);  // 0012BD86 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EB8u));  // 0012BD8D movss xmm0, dword ptr [0x00922EB8]
    if (ua != 0) {  // 0012BD95 jz 0x0012BDC1
        c.eax = R32(c.eax);  // 0012BD97 mov eax, [eax]
        c.ecx = R32(c.eax);  // 0012BD99 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0012BD9B mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0012BD9E mov eax, [eax+0x08]
        W32(c.esp + 0x4u, c.ecx);  // 0012BDA1 mov [esp+0x04], ecx
        LoadSS(c, 1, R32(c.esp + 0x4u));  // 0012BDA5 movss xmm1, dword ptr [esp+0x04]
        W32(c.esp + 0x8u, c.edx);  // 0012BDAB mov [esp+0x08], edx
        LoadSS(c, 2, R32(c.esp + 0x8u));  // 0012BDAF movss xmm2, dword ptr [esp+0x08]
        W32(c.esp + 0xCu, c.eax);  // 0012BDB5 mov [esp+0x0C], eax
        LoadSS(c, 3, R32(c.esp + 0xCu));  // 0012BDB9 movss xmm3, dword ptr [esp+0x0C]
        goto loc_0012BDCA;  // 0012BDBF jmp 0x0012BDCA
    }
    c.xmm[1] = c.xmm[0];  // 0012BDC1 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 0012BDC4 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 0012BDC7 movaps xmm3, xmm0
loc_0012BDCA:
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0012BDCD lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012BDF7;  // 0012BDD1 jp 0x0012BDF7
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0012BDD6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012BDF7;  // 0012BDDA jp 0x0012BDF7
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[0].f[0]));  // 0012BDDF lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012BDF7;  // 0012BDE3 jp 0x0012BDF7
    c.eax = 0u;  // 0012BDE5 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x14u);  // 0012BDE9 mov eax, [esp+0x14]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012BDED setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012BDF0 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012BDF2 pop esi
    c.esp = c.esp + 0xCu;  // 0012BDF3 add esp, 0x0C
    return Ret(c);  // 0012BDF6 ret
loc_0012BDF7:
    c.eax = 0x1u;  // 0012BDF7 mov eax, 0x01
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x14u);  // 0012BDFE mov eax, [esp+0x14]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012BE02 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012BE05 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012BE07 pop esi
    c.esp = c.esp + 0xCu;  // 0012BE08 add esp, 0x0C
    return Ret(c);  // 0012BE0B ret
}

// ScrField_IsSet_380A75C4 (0012BE50): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x380A75C4 there holds a defined value
void ScrField_IsSet_380A75C4(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012BE50 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012BE51 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012BE55 push esi
    CallAt(c, R32(0x922214u), 0x0012BE5C);  // 0012BE56 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012BE5C add esp, 0x04
    if (c.eax != 0) {  // 0012BE61 jz 0x0012BE70
        Push(c, c.esi);  // 0012BE63 push esi
        CallAt(c, 0x0011DB20, 0x0012BE69);  // 0012BE64 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012BE69 add esp, 0x04
        if (c.eax != 0) goto loc_0012BE79;  // 0012BE6E jnz 0x0012BE79
    }
    c.eax = R32(c.esp + 0x8u);  // 0012BE70 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012BE74 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012BE77 pop esi
    return Ret(c);  // 0012BE78 ret
loc_0012BE79:
    Push(c, 0x380A75C4u);  // 0012BE79 push 0x380A75C4
    c.ecx = c.eax;  // 0012BE7E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012BE85);  // 0012BE80 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012BE87 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012BE8D jz 0x0012BE9E
        c.eax = R32(c.eax);  // 0012BE8F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012BE93 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012BE97 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012BE9A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012BE9C pop esi
        return Ret(c);  // 0012BE9D ret
    }
    c.eax = c.ecx;  // 0012BE9E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012BEA2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012BEA6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012BEA9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012BEAB pop esi
    return Ret(c);  // 0012BEAC ret
}

// ScrField_Default_C0F54BD2 (0012BEB0): adds key 0xC0F54BD2 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_C0F54BD2(X86Context& c) {
    Push(c, c.ecx);  // 0012BEB0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012BEB1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012BEB5 push esi
    Push(c, c.eax);  // 0012BEB6 push eax
    CallAt(c, 0x0011DB20, 0x0012BEBC);  // 0012BEB7 call 0x0011DB20
    c.esi = c.eax;  // 0012BEBC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012BEBE add esp, 0x04
    if (c.esi == 0) {  // 0012BEC3 jnz 0x0012BECA
        c.esi = 0x922E94u;  // 0012BEC5 mov esi, 0x922E94
    }
    Push(c, 0xC0F54BD2u);  // 0012BECA push 0xC0F54BD2
    c.ecx = c.esi;  // 0012BECF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012BED6);  // 0012BED1 call 0x0011DB70
    if (c.eax == 0) {  // 0012BED8 jnz 0x0012BEF5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012BEDA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012BEE0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012BEE4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012BEE8 push edx
        Push(c, 0xC0F54BD2u);  // 0012BEE9 push 0xC0F54BD2
        c.ecx = c.esi;  // 0012BEEE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012BEF5);  // 0012BEF0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012BEF5 pop esi
    c.ecx = Pop(c);  // 0012BEF6 pop ecx
    return Ret(c);  // 0012BEF7 ret
}

// ScrField_IsSet_C0F54BD2 (0012BF00): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xC0F54BD2 there holds a defined value
void ScrField_IsSet_C0F54BD2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012BF00 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012BF01 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012BF05 push esi
    CallAt(c, R32(0x922214u), 0x0012BF0C);  // 0012BF06 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012BF0C add esp, 0x04
    if (c.eax != 0) {  // 0012BF11 jz 0x0012BF20
        Push(c, c.esi);  // 0012BF13 push esi
        CallAt(c, 0x0011DB20, 0x0012BF19);  // 0012BF14 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012BF19 add esp, 0x04
        if (c.eax != 0) goto loc_0012BF29;  // 0012BF1E jnz 0x0012BF29
    }
    c.eax = R32(c.esp + 0x8u);  // 0012BF20 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012BF24 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012BF27 pop esi
    return Ret(c);  // 0012BF28 ret
loc_0012BF29:
    Push(c, 0xC0F54BD2u);  // 0012BF29 push 0xC0F54BD2
    c.ecx = c.eax;  // 0012BF2E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012BF35);  // 0012BF30 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012BF37 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012BF3D jz 0x0012BF4E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012BF3F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012BF43 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012BF47 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012BF4A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012BF4C pop esi
        return Ret(c);  // 0012BF4D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012BF4E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012BF52 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012BF56 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012BF59 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012BF5B pop esi
    return Ret(c);  // 0012BF5C ret
}

// ScrField_Default_DDFA2C42 (0012BF60): adds key 0xDDFA2C42 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_DDFA2C42(X86Context& c) {
    Push(c, c.ecx);  // 0012BF60 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012BF61 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012BF65 push esi
    Push(c, c.eax);  // 0012BF66 push eax
    CallAt(c, 0x0011DB20, 0x0012BF6C);  // 0012BF67 call 0x0011DB20
    c.esi = c.eax;  // 0012BF6C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012BF6E add esp, 0x04
    if (c.esi == 0) {  // 0012BF73 jnz 0x0012BF7A
        c.esi = 0x922E94u;  // 0012BF75 mov esi, 0x922E94
    }
    Push(c, 0xDDFA2C42u);  // 0012BF7A push 0xDDFA2C42
    c.ecx = c.esi;  // 0012BF7F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012BF86);  // 0012BF81 call 0x0011DB70
    if (c.eax == 0) {  // 0012BF88 jnz 0x0012BFA5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012BF8A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012BF90 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012BF94 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012BF98 push edx
        Push(c, 0xDDFA2C42u);  // 0012BF99 push 0xDDFA2C42
        c.ecx = c.esi;  // 0012BF9E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012BFA5);  // 0012BFA0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012BFA5 pop esi
    c.ecx = Pop(c);  // 0012BFA6 pop ecx
    return Ret(c);  // 0012BFA7 ret
}

// ScrField_IsSet_DDFA2C42 (0012BFB0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xDDFA2C42 there holds a defined value
void ScrField_IsSet_DDFA2C42(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012BFB0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012BFB1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012BFB5 push esi
    CallAt(c, R32(0x922214u), 0x0012BFBC);  // 0012BFB6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012BFBC add esp, 0x04
    if (c.eax != 0) {  // 0012BFC1 jz 0x0012BFD0
        Push(c, c.esi);  // 0012BFC3 push esi
        CallAt(c, 0x0011DB20, 0x0012BFC9);  // 0012BFC4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012BFC9 add esp, 0x04
        if (c.eax != 0) goto loc_0012BFD9;  // 0012BFCE jnz 0x0012BFD9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012BFD0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012BFD4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012BFD7 pop esi
    return Ret(c);  // 0012BFD8 ret
loc_0012BFD9:
    Push(c, 0xDDFA2C42u);  // 0012BFD9 push 0xDDFA2C42
    c.ecx = c.eax;  // 0012BFDE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012BFE5);  // 0012BFE0 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012BFE7 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012BFED jz 0x0012BFFE
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012BFEF mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012BFF3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012BFF7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012BFFA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012BFFC pop esi
        return Ret(c);  // 0012BFFD ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012BFFE mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012C002 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C006 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C009 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C00B pop esi
    return Ret(c);  // 0012C00C ret
}

// ScrField_IsSet_B873524F (0012C060): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xB873524F there holds a defined value
void ScrField_IsSet_B873524F(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0012C060 push ecx
    Push(c, c.esi);  // 0012C061 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012C062 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012C066 push esi
    CallAt(c, R32(0x922214u), 0x0012C06D);  // 0012C067 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C06D add esp, 0x04
    if (c.eax != 0) {  // 0012C072 jz 0x0012C081
        Push(c, c.esi);  // 0012C074 push esi
        CallAt(c, 0x0011DB20, 0x0012C07A);  // 0012C075 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C07A add esp, 0x04
        if (c.eax != 0) goto loc_0012C08B;  // 0012C07F jnz 0x0012C08B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012C081 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012C085 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C088 pop esi
    c.ecx = Pop(c);  // 0012C089 pop ecx
    return Ret(c);  // 0012C08A ret
loc_0012C08B:
    Push(c, 0xB873524Fu);  // 0012C08B push 0xB873524F
    c.ecx = c.eax;  // 0012C090 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012C097);  // 0012C092 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 0012C099 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 0012C0A1 jz 0x0012C0A7
        c.eax = R32(c.eax);  // 0012C0A3 mov eax, [eax]
        goto loc_0012C0B1;  // 0012C0A5 jmp 0x0012C0B1
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0012C0A7 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 0012C0AD mov eax, [esp+0x04]
loc_0012C0B1:
    W32(c.esp + 0x4u, c.eax);  // 0012C0B1 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 0012C0B5 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0012C0BE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0012C0C2 jnp 0x0012C0D7
        c.eax = 0x1u;  // 0012C0C4 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 0012C0CB mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012C0CF setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C0D2 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012C0D4 pop esi
        c.ecx = Pop(c);  // 0012C0D5 pop ecx
        return Ret(c);  // 0012C0D6 ret
    }
    c.eax = 0u;  // 0012C0D7 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 0012C0DB mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012C0DF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C0E2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C0E4 pop esi
    c.ecx = Pop(c);  // 0012C0E5 pop ecx
    return Ret(c);  // 0012C0E6 ret
}

// ScrField_Default_9AEC9C1A (0012C0F0): adds key 0x9AEC9C1A to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_9AEC9C1A(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012C0F0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012C0F4 push esi
    Push(c, c.eax);  // 0012C0F5 push eax
    CallAt(c, 0x0011DB20, 0x0012C0FB);  // 0012C0F6 call 0x0011DB20
    c.esi = c.eax;  // 0012C0FB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012C0FD add esp, 0x04
    if (c.esi == 0) {  // 0012C102 jnz 0x0012C109
        c.esi = 0x922E94u;  // 0012C104 mov esi, 0x922E94
    }
    Push(c, 0x9AEC9C1Au);  // 0012C109 push 0x9AEC9C1A
    c.ecx = c.esi;  // 0012C10E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012C115);  // 0012C110 call 0x0011DB70
    if (c.eax == 0) {  // 0012C117 jnz 0x0012C12B
        c.eax = R32(0x922EC0u);  // 0012C119 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012C11E push eax
        Push(c, 0x9AEC9C1Au);  // 0012C11F push 0x9AEC9C1A
        c.ecx = c.esi;  // 0012C124 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012C12B);  // 0012C126 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012C12B pop esi
    return Ret(c);  // 0012C12C ret
}

// ScrField_IsSet_9AEC9C1A (0012C130): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x9AEC9C1A there holds a defined value
void ScrField_IsSet_9AEC9C1A(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012C130 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012C131 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012C135 push esi
    CallAt(c, R32(0x922214u), 0x0012C13C);  // 0012C136 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C13C add esp, 0x04
    if (c.eax != 0) {  // 0012C141 jz 0x0012C150
        Push(c, c.esi);  // 0012C143 push esi
        CallAt(c, 0x0011DB20, 0x0012C149);  // 0012C144 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C149 add esp, 0x04
        if (c.eax != 0) goto loc_0012C159;  // 0012C14E jnz 0x0012C159
    }
    c.eax = R32(c.esp + 0x8u);  // 0012C150 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012C154 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C157 pop esi
    return Ret(c);  // 0012C158 ret
loc_0012C159:
    Push(c, 0x9AEC9C1Au);  // 0012C159 push 0x9AEC9C1A
    c.ecx = c.eax;  // 0012C15E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012C165);  // 0012C160 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012C167 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012C16D jz 0x0012C17E
        c.eax = R32(c.eax);  // 0012C16F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012C173 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C177 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C17A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012C17C pop esi
        return Ret(c);  // 0012C17D ret
    }
    c.eax = c.ecx;  // 0012C17E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012C182 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C186 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C189 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C18B pop esi
    return Ret(c);  // 0012C18C ret
}

// ScrField_Default_EDC6DDD3 (0012C270): adds key 0xEDC6DDD3 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with -1 when missing
void ScrField_Default_EDC6DDD3(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012C270 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012C274 push esi
    Push(c, c.eax);  // 0012C275 push eax
    CallAt(c, 0x0011DB20, 0x0012C27B);  // 0012C276 call 0x0011DB20
    c.esi = c.eax;  // 0012C27B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012C27D add esp, 0x04
    if (c.esi == 0) {  // 0012C282 jnz 0x0012C289
        c.esi = 0x922E94u;  // 0012C284 mov esi, 0x922E94
    }
    Push(c, 0xEDC6DDD3u);  // 0012C289 push 0xEDC6DDD3
    c.ecx = c.esi;  // 0012C28E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012C295);  // 0012C290 call 0x0011DB70
    if (c.eax == 0) {  // 0012C297 jnz 0x0012C2A7
        Push(c, 0xFFFFFFFFu);  // 0012C299 push 0xFFFFFFFF
        Push(c, 0xEDC6DDD3u);  // 0012C29B push 0xEDC6DDD3
        c.ecx = c.esi;  // 0012C2A0 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012C2A7);  // 0012C2A2 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012C2A7 pop esi
    return Ret(c);  // 0012C2A8 ret
}

// ScrField_IsSet_EDC6DDD3 (0012C2B0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xEDC6DDD3 there holds a defined value
void ScrField_IsSet_EDC6DDD3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012C2B0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012C2B1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012C2B5 push esi
    CallAt(c, R32(0x922214u), 0x0012C2BC);  // 0012C2B6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C2BC add esp, 0x04
    if (c.eax != 0) {  // 0012C2C1 jz 0x0012C2D0
        Push(c, c.esi);  // 0012C2C3 push esi
        CallAt(c, 0x0011DB20, 0x0012C2C9);  // 0012C2C4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C2C9 add esp, 0x04
        if (c.eax != 0) goto loc_0012C2D9;  // 0012C2CE jnz 0x0012C2D9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012C2D0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012C2D4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C2D7 pop esi
    return Ret(c);  // 0012C2D8 ret
loc_0012C2D9:
    Push(c, 0xEDC6DDD3u);  // 0012C2D9 push 0xEDC6DDD3
    c.ecx = c.eax;  // 0012C2DE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012C2E5);  // 0012C2E0 call 0x0011DB70
    if (c.eax != 0) {  // 0012C2E7 jz 0x0012C2F9
        c.eax = R32(c.eax);  // 0012C2E9 mov eax, [eax]
        ua = c.eax; ub = 0xFFFFFFFFu;
        c.eax = R32(c.esp + 0x8u);  // 0012C2EE mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C2F2 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C2F5 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012C2F7 pop esi
        return Ret(c);  // 0012C2F8 ret
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 0012C2F9 or eax, 0xFFFFFFFF
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.eax = R32(c.esp + 0x8u);  // 0012C2FF mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C303 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C306 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C308 pop esi
    return Ret(c);  // 0012C309 ret
}

// ScrField_Default_AA3CDDDE (0012C310): adds key 0xAA3CDDDE to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_AA3CDDDE(X86Context& c) {
    Push(c, c.ecx);  // 0012C310 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012C311 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012C315 push esi
    Push(c, c.eax);  // 0012C316 push eax
    CallAt(c, 0x0011DB20, 0x0012C31C);  // 0012C317 call 0x0011DB20
    c.esi = c.eax;  // 0012C31C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012C31E add esp, 0x04
    if (c.esi == 0) {  // 0012C323 jnz 0x0012C32A
        c.esi = 0x922E94u;  // 0012C325 mov esi, 0x922E94
    }
    Push(c, 0xAA3CDDDEu);  // 0012C32A push 0xAA3CDDDE
    c.ecx = c.esi;  // 0012C32F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012C336);  // 0012C331 call 0x0011DB70
    if (c.eax == 0) {  // 0012C338 jnz 0x0012C355
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012C33A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012C340 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012C344 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012C348 push edx
        Push(c, 0xAA3CDDDEu);  // 0012C349 push 0xAA3CDDDE
        c.ecx = c.esi;  // 0012C34E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012C355);  // 0012C350 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012C355 pop esi
    c.ecx = Pop(c);  // 0012C356 pop ecx
    return Ret(c);  // 0012C357 ret
}

// ScrField_IsSet_AA3CDDDE (0012C360): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xAA3CDDDE there holds a defined value
void ScrField_IsSet_AA3CDDDE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012C360 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012C361 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012C365 push esi
    CallAt(c, R32(0x922214u), 0x0012C36C);  // 0012C366 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C36C add esp, 0x04
    if (c.eax != 0) {  // 0012C371 jz 0x0012C380
        Push(c, c.esi);  // 0012C373 push esi
        CallAt(c, 0x0011DB20, 0x0012C379);  // 0012C374 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C379 add esp, 0x04
        if (c.eax != 0) goto loc_0012C389;  // 0012C37E jnz 0x0012C389
    }
    c.eax = R32(c.esp + 0x8u);  // 0012C380 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012C384 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C387 pop esi
    return Ret(c);  // 0012C388 ret
loc_0012C389:
    Push(c, 0xAA3CDDDEu);  // 0012C389 push 0xAA3CDDDE
    c.ecx = c.eax;  // 0012C38E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012C395);  // 0012C390 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012C397 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012C39D jz 0x0012C3AE
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012C39F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012C3A3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C3A7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C3AA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012C3AC pop esi
        return Ret(c);  // 0012C3AD ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012C3AE mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012C3B2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C3B6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C3B9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C3BB pop esi
    return Ret(c);  // 0012C3BC ret
}

// ScrField_Default_4C7E3571 (0012C3C0): adds key 0x4C7E3571 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_4C7E3571(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012C3C0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012C3C4 push esi
    Push(c, c.eax);  // 0012C3C5 push eax
    CallAt(c, 0x0011DB20, 0x0012C3CB);  // 0012C3C6 call 0x0011DB20
    c.esi = c.eax;  // 0012C3CB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012C3CD add esp, 0x04
    if (c.esi == 0) {  // 0012C3D2 jnz 0x0012C3D9
        c.esi = 0x922E94u;  // 0012C3D4 mov esi, 0x922E94
    }
    Push(c, 0x4C7E3571u);  // 0012C3D9 push 0x4C7E3571
    c.ecx = c.esi;  // 0012C3DE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012C3E5);  // 0012C3E0 call 0x0011DB70
    if (c.eax == 0) {  // 0012C3E7 jnz 0x0012C3FB
        c.eax = R32(0x922EC0u);  // 0012C3E9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012C3EE push eax
        Push(c, 0x4C7E3571u);  // 0012C3EF push 0x4C7E3571
        c.ecx = c.esi;  // 0012C3F4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012C3FB);  // 0012C3F6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012C3FB pop esi
    return Ret(c);  // 0012C3FC ret
}

// ScrField_IsSet_4C7E3571 (0012C400): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x4C7E3571 there holds a defined value
void ScrField_IsSet_4C7E3571(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012C400 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012C401 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012C405 push esi
    CallAt(c, R32(0x922214u), 0x0012C40C);  // 0012C406 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C40C add esp, 0x04
    if (c.eax != 0) {  // 0012C411 jz 0x0012C420
        Push(c, c.esi);  // 0012C413 push esi
        CallAt(c, 0x0011DB20, 0x0012C419);  // 0012C414 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C419 add esp, 0x04
        if (c.eax != 0) goto loc_0012C429;  // 0012C41E jnz 0x0012C429
    }
    c.eax = R32(c.esp + 0x8u);  // 0012C420 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012C424 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C427 pop esi
    return Ret(c);  // 0012C428 ret
loc_0012C429:
    Push(c, 0x4C7E3571u);  // 0012C429 push 0x4C7E3571
    c.ecx = c.eax;  // 0012C42E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012C435);  // 0012C430 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012C437 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012C43D jz 0x0012C44E
        c.eax = R32(c.eax);  // 0012C43F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012C443 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C447 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C44A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012C44C pop esi
        return Ret(c);  // 0012C44D ret
    }
    c.eax = c.ecx;  // 0012C44E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012C452 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C456 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C459 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C45B pop esi
    return Ret(c);  // 0012C45C ret
}

// ScrField_Default_916AA46C (0012C460): adds key 0x916AA46C to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_916AA46C(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012C460 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012C464 push esi
    Push(c, c.eax);  // 0012C465 push eax
    CallAt(c, 0x0011DB20, 0x0012C46B);  // 0012C466 call 0x0011DB20
    c.esi = c.eax;  // 0012C46B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012C46D add esp, 0x04
    if (c.esi == 0) {  // 0012C472 jnz 0x0012C479
        c.esi = 0x922E94u;  // 0012C474 mov esi, 0x922E94
    }
    Push(c, 0x916AA46Cu);  // 0012C479 push 0x916AA46C
    c.ecx = c.esi;  // 0012C47E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012C485);  // 0012C480 call 0x0011DB70
    if (c.eax == 0) {  // 0012C487 jnz 0x0012C49B
        c.eax = R32(0x922EC0u);  // 0012C489 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012C48E push eax
        Push(c, 0x916AA46Cu);  // 0012C48F push 0x916AA46C
        c.ecx = c.esi;  // 0012C494 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012C49B);  // 0012C496 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012C49B pop esi
    return Ret(c);  // 0012C49C ret
}

// ScrField_IsSet_916AA46C (0012C4A0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x916AA46C there holds a defined value
void ScrField_IsSet_916AA46C(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012C4A0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012C4A1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012C4A5 push esi
    CallAt(c, R32(0x922214u), 0x0012C4AC);  // 0012C4A6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C4AC add esp, 0x04
    if (c.eax != 0) {  // 0012C4B1 jz 0x0012C4C0
        Push(c, c.esi);  // 0012C4B3 push esi
        CallAt(c, 0x0011DB20, 0x0012C4B9);  // 0012C4B4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C4B9 add esp, 0x04
        if (c.eax != 0) goto loc_0012C4C9;  // 0012C4BE jnz 0x0012C4C9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012C4C0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012C4C4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C4C7 pop esi
    return Ret(c);  // 0012C4C8 ret
loc_0012C4C9:
    Push(c, 0x916AA46Cu);  // 0012C4C9 push 0x916AA46C
    c.ecx = c.eax;  // 0012C4CE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012C4D5);  // 0012C4D0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012C4D7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012C4DD jz 0x0012C4EE
        c.eax = R32(c.eax);  // 0012C4DF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012C4E3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C4E7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C4EA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012C4EC pop esi
        return Ret(c);  // 0012C4ED ret
    }
    c.eax = c.ecx;  // 0012C4EE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012C4F2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C4F6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C4F9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C4FB pop esi
    return Ret(c);  // 0012C4FC ret
}

// ScrField_Default_7AB1FDF4 (0012C500): adds key 0x7AB1FDF4 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_7AB1FDF4(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012C500 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012C504 push esi
    Push(c, c.eax);  // 0012C505 push eax
    CallAt(c, 0x0011DB20, 0x0012C50B);  // 0012C506 call 0x0011DB20
    c.esi = c.eax;  // 0012C50B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012C50D add esp, 0x04
    if (c.esi == 0) {  // 0012C512 jnz 0x0012C519
        c.esi = 0x922E94u;  // 0012C514 mov esi, 0x922E94
    }
    Push(c, 0x7AB1FDF4u);  // 0012C519 push 0x7AB1FDF4
    c.ecx = c.esi;  // 0012C51E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012C525);  // 0012C520 call 0x0011DB70
    if (c.eax == 0) {  // 0012C527 jnz 0x0012C53B
        c.eax = R32(0x922EC0u);  // 0012C529 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012C52E push eax
        Push(c, 0x7AB1FDF4u);  // 0012C52F push 0x7AB1FDF4
        c.ecx = c.esi;  // 0012C534 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012C53B);  // 0012C536 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012C53B pop esi
    return Ret(c);  // 0012C53C ret
}

// ScrField_IsSet_7AB1FDF4 (0012C540): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x7AB1FDF4 there holds a defined value
void ScrField_IsSet_7AB1FDF4(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012C540 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012C541 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012C545 push esi
    CallAt(c, R32(0x922214u), 0x0012C54C);  // 0012C546 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C54C add esp, 0x04
    if (c.eax != 0) {  // 0012C551 jz 0x0012C560
        Push(c, c.esi);  // 0012C553 push esi
        CallAt(c, 0x0011DB20, 0x0012C559);  // 0012C554 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C559 add esp, 0x04
        if (c.eax != 0) goto loc_0012C569;  // 0012C55E jnz 0x0012C569
    }
    c.eax = R32(c.esp + 0x8u);  // 0012C560 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012C564 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C567 pop esi
    return Ret(c);  // 0012C568 ret
loc_0012C569:
    Push(c, 0x7AB1FDF4u);  // 0012C569 push 0x7AB1FDF4
    c.ecx = c.eax;  // 0012C56E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012C575);  // 0012C570 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012C577 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012C57D jz 0x0012C58E
        c.eax = R32(c.eax);  // 0012C57F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012C583 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C587 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C58A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012C58C pop esi
        return Ret(c);  // 0012C58D ret
    }
    c.eax = c.ecx;  // 0012C58E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012C592 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C596 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C599 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C59B pop esi
    return Ret(c);  // 0012C59C ret
}

// ScrField_Default_339844 (0012C5A0): adds key 0x339844 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_339844(X86Context& c) {
    Push(c, c.ecx);  // 0012C5A0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012C5A1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012C5A5 push esi
    Push(c, c.eax);  // 0012C5A6 push eax
    CallAt(c, 0x0011DB20, 0x0012C5AC);  // 0012C5A7 call 0x0011DB20
    c.esi = c.eax;  // 0012C5AC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012C5AE add esp, 0x04
    if (c.esi == 0) {  // 0012C5B3 jnz 0x0012C5BA
        c.esi = 0x922E94u;  // 0012C5B5 mov esi, 0x922E94
    }
    Push(c, 0x339844u);  // 0012C5BA push 0x339844
    c.ecx = c.esi;  // 0012C5BF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012C5C6);  // 0012C5C1 call 0x0011DB70
    if (c.eax == 0) {  // 0012C5C8 jnz 0x0012C5E5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012C5CA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012C5D0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012C5D4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012C5D8 push edx
        Push(c, 0x339844u);  // 0012C5D9 push 0x339844
        c.ecx = c.esi;  // 0012C5DE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012C5E5);  // 0012C5E0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012C5E5 pop esi
    c.ecx = Pop(c);  // 0012C5E6 pop ecx
    return Ret(c);  // 0012C5E7 ret
}

// ScrField_IsSet_339844 (0012C5F0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x339844 there holds a defined value
void ScrField_IsSet_339844(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012C5F0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012C5F1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012C5F5 push esi
    CallAt(c, R32(0x922214u), 0x0012C5FC);  // 0012C5F6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C5FC add esp, 0x04
    if (c.eax != 0) {  // 0012C601 jz 0x0012C610
        Push(c, c.esi);  // 0012C603 push esi
        CallAt(c, 0x0011DB20, 0x0012C609);  // 0012C604 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C609 add esp, 0x04
        if (c.eax != 0) goto loc_0012C619;  // 0012C60E jnz 0x0012C619
    }
    c.eax = R32(c.esp + 0x8u);  // 0012C610 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012C614 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C617 pop esi
    return Ret(c);  // 0012C618 ret
loc_0012C619:
    Push(c, 0x339844u);  // 0012C619 push 0x339844
    c.ecx = c.eax;  // 0012C61E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012C625);  // 0012C620 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012C627 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012C62D jz 0x0012C63E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012C62F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012C633 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C637 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C63A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012C63C pop esi
        return Ret(c);  // 0012C63D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012C63E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012C642 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C646 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C649 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C64B pop esi
    return Ret(c);  // 0012C64C ret
}

// ScrField_Default_1EA97196 (0012C650): adds key 0x1EA97196 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_1EA97196(X86Context& c) {
    Push(c, c.ecx);  // 0012C650 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012C651 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012C655 push esi
    Push(c, c.eax);  // 0012C656 push eax
    CallAt(c, 0x0011DB20, 0x0012C65C);  // 0012C657 call 0x0011DB20
    c.esi = c.eax;  // 0012C65C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012C65E add esp, 0x04
    if (c.esi == 0) {  // 0012C663 jnz 0x0012C66A
        c.esi = 0x922E94u;  // 0012C665 mov esi, 0x922E94
    }
    Push(c, 0x1EA97196u);  // 0012C66A push 0x1EA97196
    c.ecx = c.esi;  // 0012C66F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012C676);  // 0012C671 call 0x0011DB70
    if (c.eax == 0) {  // 0012C678 jnz 0x0012C695
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012C67A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012C680 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012C684 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012C688 push edx
        Push(c, 0x1EA97196u);  // 0012C689 push 0x1EA97196
        c.ecx = c.esi;  // 0012C68E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012C695);  // 0012C690 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012C695 pop esi
    c.ecx = Pop(c);  // 0012C696 pop ecx
    return Ret(c);  // 0012C697 ret
}

// ScrField_IsSet_1EA97196 (0012C6A0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x1EA97196 there holds a defined value
void ScrField_IsSet_1EA97196(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012C6A0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012C6A1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012C6A5 push esi
    CallAt(c, R32(0x922214u), 0x0012C6AC);  // 0012C6A6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C6AC add esp, 0x04
    if (c.eax != 0) {  // 0012C6B1 jz 0x0012C6C0
        Push(c, c.esi);  // 0012C6B3 push esi
        CallAt(c, 0x0011DB20, 0x0012C6B9);  // 0012C6B4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C6B9 add esp, 0x04
        if (c.eax != 0) goto loc_0012C6C9;  // 0012C6BE jnz 0x0012C6C9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012C6C0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012C6C4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C6C7 pop esi
    return Ret(c);  // 0012C6C8 ret
loc_0012C6C9:
    Push(c, 0x1EA97196u);  // 0012C6C9 push 0x1EA97196
    c.ecx = c.eax;  // 0012C6CE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012C6D5);  // 0012C6D0 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012C6D7 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012C6DD jz 0x0012C6EE
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012C6DF mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012C6E3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C6E7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C6EA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012C6EC pop esi
        return Ret(c);  // 0012C6ED ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012C6EE mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012C6F2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C6F6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C6F9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C6FB pop esi
    return Ret(c);  // 0012C6FC ret
}

// ScrField_Default_6671D055 (0012C700): adds key 0x6671D055 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_6671D055(X86Context& c) {
    Push(c, c.ecx);  // 0012C700 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012C701 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012C705 push esi
    Push(c, c.eax);  // 0012C706 push eax
    CallAt(c, 0x0011DB20, 0x0012C70C);  // 0012C707 call 0x0011DB20
    c.esi = c.eax;  // 0012C70C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012C70E add esp, 0x04
    if (c.esi == 0) {  // 0012C713 jnz 0x0012C71A
        c.esi = 0x922E94u;  // 0012C715 mov esi, 0x922E94
    }
    Push(c, 0x6671D055u);  // 0012C71A push 0x6671D055
    c.ecx = c.esi;  // 0012C71F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012C726);  // 0012C721 call 0x0011DB70
    if (c.eax == 0) {  // 0012C728 jnz 0x0012C73F
        c.ecx = c.esp + 0x4u;  // 0012C72A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012C72E push ecx
        Push(c, 0x6671D055u);  // 0012C72F push 0x6671D055
        c.ecx = c.esi;  // 0012C734 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012C736 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012C73F);  // 0012C73A call 0x00458E10
    }
    c.esi = Pop(c);  // 0012C73F pop esi
    c.ecx = Pop(c);  // 0012C740 pop ecx
    return Ret(c);  // 0012C741 ret
}

// ScrField_IsSet_6671D055 (0012C750): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x6671D055 there holds a defined value
void ScrField_IsSet_6671D055(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012C750 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012C751 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012C755 push esi
    CallAt(c, R32(0x922214u), 0x0012C75C);  // 0012C756 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C75C add esp, 0x04
    if (c.eax != 0) {  // 0012C761 jz 0x0012C770
        Push(c, c.esi);  // 0012C763 push esi
        CallAt(c, 0x0011DB20, 0x0012C769);  // 0012C764 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C769 add esp, 0x04
        if (c.eax != 0) goto loc_0012C779;  // 0012C76E jnz 0x0012C779
    }
    c.eax = R32(c.esp + 0x8u);  // 0012C770 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012C774 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C777 pop esi
    return Ret(c);  // 0012C778 ret
loc_0012C779:
    Push(c, 0x6671D055u);  // 0012C779 push 0x6671D055
    c.ecx = c.eax;  // 0012C77E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012C785);  // 0012C780 call 0x0011DB70
    if (c.eax != 0) {  // 0012C787 jz 0x0012C78D
        c.eax = R32(c.eax);  // 0012C789 mov eax, [eax]
        goto loc_0012C78F;  // 0012C78B jmp 0x0012C78F
    }
    c.eax = 0u;  // 0012C78D xor eax, eax
loc_0012C78F:
    Push(c, c.eax);  // 0012C78F push eax
    CallAt(c, R32(0x922214u), 0x0012C796);  // 0012C790 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C796 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012C79B mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012C79F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C7A2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C7A4 pop esi
    return Ret(c);  // 0012C7A5 ret
}

// ScrField_Slot_E6F61FA7 (0012C7B0): the slot of key 0xE6F61FA7 in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_E6F61FA7(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012C7B0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012C7B4 push eax
    CallAt(c, 0x0011DB20, 0x0012C7BA);  // 0012C7B5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012C7BA add esp, 0x04
    if (c.eax == 0) {  // 0012C7BF jnz 0x0012C7C6
        c.eax = 0x922E94u;  // 0012C7C1 mov eax, 0x922E94
    }
    Push(c, 0xE6F61FA7u);  // 0012C7C6 push 0xE6F61FA7
    c.ecx = c.eax;  // 0012C7CB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012C7D2);  // 0012C7CD call 0x00458DA0
    return Ret(c);  // 0012C7D2 ret
}

// ScrField_IsSet_E6F61FA7 (0012C7E0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xE6F61FA7 there holds a defined value
void ScrField_IsSet_E6F61FA7(X86Context& c) {
    Push(c, c.ecx);  // 0012C7E0 push ecx
    Push(c, c.esi);  // 0012C7E1 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012C7E2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012C7E6 push esi
    CallAt(c, R32(0x922214u), 0x0012C7ED);  // 0012C7E7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C7ED add esp, 0x04
    if (c.eax != 0) {  // 0012C7F2 jz 0x0012C801
        Push(c, c.esi);  // 0012C7F4 push esi
        CallAt(c, 0x0011DB20, 0x0012C7FA);  // 0012C7F5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C7FA add esp, 0x04
        if (c.eax != 0) goto loc_0012C80B;  // 0012C7FF jnz 0x0012C80B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012C801 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012C805 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C808 pop esi
    c.ecx = Pop(c);  // 0012C809 pop ecx
    return Ret(c);  // 0012C80A ret
loc_0012C80B:
    Push(c, 0xE6F61FA7u);  // 0012C80B push 0xE6F61FA7
    c.ecx = c.esp + 0x8u;  // 0012C810 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012C814 push ecx
    c.ecx = c.eax;  // 0012C815 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012C81C);  // 0012C817 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012C81C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012C81E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012C824 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012C827 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012C82B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012C832);  // 0012C82D call 0x0011D640
    c.eax = c.esi;  // 0012C832 mov eax, esi
    c.esi = Pop(c);  // 0012C834 pop esi
    c.ecx = Pop(c);  // 0012C835 pop ecx
    return Ret(c);  // 0012C836 ret
}

// ScrField_Slot_62BEA65 (0012C840): the slot of key 0x62BEA65 in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_62BEA65(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012C840 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012C844 push eax
    CallAt(c, 0x0011DB20, 0x0012C84A);  // 0012C845 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012C84A add esp, 0x04
    if (c.eax == 0) {  // 0012C84F jnz 0x0012C856
        c.eax = 0x922E94u;  // 0012C851 mov eax, 0x922E94
    }
    Push(c, 0x62BEA65u);  // 0012C856 push 0x62BEA65
    c.ecx = c.eax;  // 0012C85B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012C862);  // 0012C85D call 0x00458DA0
    return Ret(c);  // 0012C862 ret
}

// ScrField_IsSet_62BEA65 (0012C870): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x62BEA65 there holds a defined value
void ScrField_IsSet_62BEA65(X86Context& c) {
    Push(c, c.ecx);  // 0012C870 push ecx
    Push(c, c.esi);  // 0012C871 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012C872 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012C876 push esi
    CallAt(c, R32(0x922214u), 0x0012C87D);  // 0012C877 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C87D add esp, 0x04
    if (c.eax != 0) {  // 0012C882 jz 0x0012C891
        Push(c, c.esi);  // 0012C884 push esi
        CallAt(c, 0x0011DB20, 0x0012C88A);  // 0012C885 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C88A add esp, 0x04
        if (c.eax != 0) goto loc_0012C89B;  // 0012C88F jnz 0x0012C89B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012C891 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012C895 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C898 pop esi
    c.ecx = Pop(c);  // 0012C899 pop ecx
    return Ret(c);  // 0012C89A ret
loc_0012C89B:
    Push(c, 0x62BEA65u);  // 0012C89B push 0x62BEA65
    c.ecx = c.esp + 0x8u;  // 0012C8A0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012C8A4 push ecx
    c.ecx = c.eax;  // 0012C8A5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012C8AC);  // 0012C8A7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012C8AC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012C8AE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012C8B4 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012C8B7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012C8BB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012C8C2);  // 0012C8BD call 0x0011D640
    c.eax = c.esi;  // 0012C8C2 mov eax, esi
    c.esi = Pop(c);  // 0012C8C4 pop esi
    c.ecx = Pop(c);  // 0012C8C5 pop ecx
    return Ret(c);  // 0012C8C6 ret
}

// ScrField_Default_CC043125 (0012C8D0): adds key 0xCC043125 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_CC043125(X86Context& c) {
    Push(c, c.ecx);  // 0012C8D0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012C8D1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012C8D5 push esi
    Push(c, c.eax);  // 0012C8D6 push eax
    CallAt(c, 0x0011DB20, 0x0012C8DC);  // 0012C8D7 call 0x0011DB20
    c.esi = c.eax;  // 0012C8DC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012C8DE add esp, 0x04
    if (c.esi == 0) {  // 0012C8E3 jnz 0x0012C8EA
        c.esi = 0x922E94u;  // 0012C8E5 mov esi, 0x922E94
    }
    Push(c, 0xCC043125u);  // 0012C8EA push 0xCC043125
    c.ecx = c.esi;  // 0012C8EF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012C8F6);  // 0012C8F1 call 0x0011DB70
    if (c.eax == 0) {  // 0012C8F8 jnz 0x0012C90F
        c.ecx = c.esp + 0x4u;  // 0012C8FA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012C8FE push ecx
        Push(c, 0xCC043125u);  // 0012C8FF push 0xCC043125
        c.ecx = c.esi;  // 0012C904 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012C906 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012C90F);  // 0012C90A call 0x00458E10
    }
    c.esi = Pop(c);  // 0012C90F pop esi
    c.ecx = Pop(c);  // 0012C910 pop ecx
    return Ret(c);  // 0012C911 ret
}

// ScrField_IsSet_CC043125 (0012C920): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xCC043125 there holds a defined value
void ScrField_IsSet_CC043125(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012C920 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012C921 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012C925 push esi
    CallAt(c, R32(0x922214u), 0x0012C92C);  // 0012C926 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C92C add esp, 0x04
    if (c.eax != 0) {  // 0012C931 jz 0x0012C940
        Push(c, c.esi);  // 0012C933 push esi
        CallAt(c, 0x0011DB20, 0x0012C939);  // 0012C934 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C939 add esp, 0x04
        if (c.eax != 0) goto loc_0012C949;  // 0012C93E jnz 0x0012C949
    }
    c.eax = R32(c.esp + 0x8u);  // 0012C940 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012C944 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C947 pop esi
    return Ret(c);  // 0012C948 ret
loc_0012C949:
    Push(c, 0xCC043125u);  // 0012C949 push 0xCC043125
    c.ecx = c.eax;  // 0012C94E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012C955);  // 0012C950 call 0x0011DB70
    if (c.eax != 0) {  // 0012C957 jz 0x0012C95D
        c.eax = R32(c.eax);  // 0012C959 mov eax, [eax]
        goto loc_0012C95F;  // 0012C95B jmp 0x0012C95F
    }
    c.eax = 0u;  // 0012C95D xor eax, eax
loc_0012C95F:
    Push(c, c.eax);  // 0012C95F push eax
    CallAt(c, R32(0x922214u), 0x0012C966);  // 0012C960 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C966 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012C96B mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012C96F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C972 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C974 pop esi
    return Ret(c);  // 0012C975 ret
}

// ScrField_IsSet_766FE577 (0012C9D0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x766FE577 there holds a defined value
void ScrField_IsSet_766FE577(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0012C9D0 push ecx
    Push(c, c.esi);  // 0012C9D1 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012C9D2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012C9D6 push esi
    CallAt(c, R32(0x922214u), 0x0012C9DD);  // 0012C9D7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C9DD add esp, 0x04
    if (c.eax != 0) {  // 0012C9E2 jz 0x0012C9F1
        Push(c, c.esi);  // 0012C9E4 push esi
        CallAt(c, 0x0011DB20, 0x0012C9EA);  // 0012C9E5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C9EA add esp, 0x04
        if (c.eax != 0) goto loc_0012C9FB;  // 0012C9EF jnz 0x0012C9FB
    }
    c.eax = R32(c.esp + 0xCu);  // 0012C9F1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012C9F5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C9F8 pop esi
    c.ecx = Pop(c);  // 0012C9F9 pop ecx
    return Ret(c);  // 0012C9FA ret
loc_0012C9FB:
    Push(c, 0x766FE577u);  // 0012C9FB push 0x766FE577
    c.ecx = c.eax;  // 0012CA00 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012CA07);  // 0012CA02 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 0012CA09 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 0012CA11 jz 0x0012CA17
        c.eax = R32(c.eax);  // 0012CA13 mov eax, [eax]
        goto loc_0012CA21;  // 0012CA15 jmp 0x0012CA21
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0012CA17 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 0012CA1D mov eax, [esp+0x04]
loc_0012CA21:
    W32(c.esp + 0x4u, c.eax);  // 0012CA21 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 0012CA25 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0012CA2E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0012CA32 jnp 0x0012CA47
        c.eax = 0x1u;  // 0012CA34 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 0012CA3B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012CA3F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CA42 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012CA44 pop esi
        c.ecx = Pop(c);  // 0012CA45 pop ecx
        return Ret(c);  // 0012CA46 ret
    }
    c.eax = 0u;  // 0012CA47 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 0012CA4B mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012CA4F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CA52 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012CA54 pop esi
    c.ecx = Pop(c);  // 0012CA55 pop ecx
    return Ret(c);  // 0012CA56 ret
}

// ScrField_Default_2CDBAAD4 (0012CA60): adds key 0x2CDBAAD4 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_2CDBAAD4(X86Context& c) {
    Push(c, c.ecx);  // 0012CA60 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012CA61 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012CA65 push esi
    Push(c, c.eax);  // 0012CA66 push eax
    CallAt(c, 0x0011DB20, 0x0012CA6C);  // 0012CA67 call 0x0011DB20
    c.esi = c.eax;  // 0012CA6C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012CA6E add esp, 0x04
    if (c.esi == 0) {  // 0012CA73 jnz 0x0012CA7A
        c.esi = 0x922E94u;  // 0012CA75 mov esi, 0x922E94
    }
    Push(c, 0x2CDBAAD4u);  // 0012CA7A push 0x2CDBAAD4
    c.ecx = c.esi;  // 0012CA7F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012CA86);  // 0012CA81 call 0x0011DB70
    if (c.eax == 0) {  // 0012CA88 jnz 0x0012CAA5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012CA8A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012CA90 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012CA94 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012CA98 push edx
        Push(c, 0x2CDBAAD4u);  // 0012CA99 push 0x2CDBAAD4
        c.ecx = c.esi;  // 0012CA9E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012CAA5);  // 0012CAA0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012CAA5 pop esi
    c.ecx = Pop(c);  // 0012CAA6 pop ecx
    return Ret(c);  // 0012CAA7 ret
}

// ScrField_IsSet_2CDBAAD4 (0012CAB0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x2CDBAAD4 there holds a defined value
void ScrField_IsSet_2CDBAAD4(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012CAB0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012CAB1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012CAB5 push esi
    CallAt(c, R32(0x922214u), 0x0012CABC);  // 0012CAB6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012CABC add esp, 0x04
    if (c.eax != 0) {  // 0012CAC1 jz 0x0012CAD0
        Push(c, c.esi);  // 0012CAC3 push esi
        CallAt(c, 0x0011DB20, 0x0012CAC9);  // 0012CAC4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012CAC9 add esp, 0x04
        if (c.eax != 0) goto loc_0012CAD9;  // 0012CACE jnz 0x0012CAD9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012CAD0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012CAD4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012CAD7 pop esi
    return Ret(c);  // 0012CAD8 ret
loc_0012CAD9:
    Push(c, 0x2CDBAAD4u);  // 0012CAD9 push 0x2CDBAAD4
    c.ecx = c.eax;  // 0012CADE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012CAE5);  // 0012CAE0 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012CAE7 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012CAED jz 0x0012CAFE
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012CAEF mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012CAF3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012CAF7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CAFA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012CAFC pop esi
        return Ret(c);  // 0012CAFD ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012CAFE mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012CB02 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012CB06 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CB09 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012CB0B pop esi
    return Ret(c);  // 0012CB0C ret
}

// ScrField_Default_9C0E3C3D (0012CB10): adds key 0x9C0E3C3D to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_9C0E3C3D(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012CB10 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012CB14 push esi
    Push(c, c.eax);  // 0012CB15 push eax
    CallAt(c, 0x0011DB20, 0x0012CB1B);  // 0012CB16 call 0x0011DB20
    c.esi = c.eax;  // 0012CB1B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012CB1D add esp, 0x04
    if (c.esi == 0) {  // 0012CB22 jnz 0x0012CB29
        c.esi = 0x922E94u;  // 0012CB24 mov esi, 0x922E94
    }
    Push(c, 0x9C0E3C3Du);  // 0012CB29 push 0x9C0E3C3D
    c.ecx = c.esi;  // 0012CB2E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012CB35);  // 0012CB30 call 0x0011DB70
    if (c.eax == 0) {  // 0012CB37 jnz 0x0012CB4B
        c.eax = R32(0x922EC0u);  // 0012CB39 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012CB3E push eax
        Push(c, 0x9C0E3C3Du);  // 0012CB3F push 0x9C0E3C3D
        c.ecx = c.esi;  // 0012CB44 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012CB4B);  // 0012CB46 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012CB4B pop esi
    return Ret(c);  // 0012CB4C ret
}

// ScrField_IsSet_9C0E3C3D (0012CB50): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x9C0E3C3D there holds a defined value
void ScrField_IsSet_9C0E3C3D(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012CB50 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012CB51 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012CB55 push esi
    CallAt(c, R32(0x922214u), 0x0012CB5C);  // 0012CB56 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012CB5C add esp, 0x04
    if (c.eax != 0) {  // 0012CB61 jz 0x0012CB70
        Push(c, c.esi);  // 0012CB63 push esi
        CallAt(c, 0x0011DB20, 0x0012CB69);  // 0012CB64 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012CB69 add esp, 0x04
        if (c.eax != 0) goto loc_0012CB79;  // 0012CB6E jnz 0x0012CB79
    }
    c.eax = R32(c.esp + 0x8u);  // 0012CB70 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012CB74 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012CB77 pop esi
    return Ret(c);  // 0012CB78 ret
loc_0012CB79:
    Push(c, 0x9C0E3C3Du);  // 0012CB79 push 0x9C0E3C3D
    c.ecx = c.eax;  // 0012CB7E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012CB85);  // 0012CB80 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012CB87 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012CB8D jz 0x0012CB9E
        c.eax = R32(c.eax);  // 0012CB8F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012CB93 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012CB97 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CB9A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012CB9C pop esi
        return Ret(c);  // 0012CB9D ret
    }
    c.eax = c.ecx;  // 0012CB9E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012CBA2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012CBA6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CBA9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012CBAB pop esi
    return Ret(c);  // 0012CBAC ret
}

// ScrField_Slot_D91E5C5B (0012CBB0): the slot of key 0xD91E5C5B in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_D91E5C5B(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012CBB0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012CBB4 push eax
    CallAt(c, 0x0011DB20, 0x0012CBBA);  // 0012CBB5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012CBBA add esp, 0x04
    if (c.eax == 0) {  // 0012CBBF jnz 0x0012CBC6
        c.eax = 0x922E94u;  // 0012CBC1 mov eax, 0x922E94
    }
    Push(c, 0xD91E5C5Bu);  // 0012CBC6 push 0xD91E5C5B
    c.ecx = c.eax;  // 0012CBCB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012CBD2);  // 0012CBCD call 0x00458DA0
    return Ret(c);  // 0012CBD2 ret
}

// ScrField_IsSet_D91E5C5B (0012CBE0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xD91E5C5B there holds a defined value
void ScrField_IsSet_D91E5C5B(X86Context& c) {
    Push(c, c.ecx);  // 0012CBE0 push ecx
    Push(c, c.esi);  // 0012CBE1 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012CBE2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012CBE6 push esi
    CallAt(c, R32(0x922214u), 0x0012CBED);  // 0012CBE7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012CBED add esp, 0x04
    if (c.eax != 0) {  // 0012CBF2 jz 0x0012CC01
        Push(c, c.esi);  // 0012CBF4 push esi
        CallAt(c, 0x0011DB20, 0x0012CBFA);  // 0012CBF5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012CBFA add esp, 0x04
        if (c.eax != 0) goto loc_0012CC0B;  // 0012CBFF jnz 0x0012CC0B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012CC01 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012CC05 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012CC08 pop esi
    c.ecx = Pop(c);  // 0012CC09 pop ecx
    return Ret(c);  // 0012CC0A ret
loc_0012CC0B:
    Push(c, 0xD91E5C5Bu);  // 0012CC0B push 0xD91E5C5B
    c.ecx = c.esp + 0x8u;  // 0012CC10 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012CC14 push ecx
    c.ecx = c.eax;  // 0012CC15 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012CC1C);  // 0012CC17 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012CC1C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012CC1E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012CC24 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012CC27 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012CC2B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012CC32);  // 0012CC2D call 0x0011D640
    c.eax = c.esi;  // 0012CC32 mov eax, esi
    c.esi = Pop(c);  // 0012CC34 pop esi
    c.ecx = Pop(c);  // 0012CC35 pop ecx
    return Ret(c);  // 0012CC36 ret
}

// ScrField_Slot_1CC418A4 (0012CC40): the slot of key 0x1CC418A4 in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_1CC418A4(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012CC40 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012CC44 push eax
    CallAt(c, 0x0011DB20, 0x0012CC4A);  // 0012CC45 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012CC4A add esp, 0x04
    if (c.eax == 0) {  // 0012CC4F jnz 0x0012CC56
        c.eax = 0x922E94u;  // 0012CC51 mov eax, 0x922E94
    }
    Push(c, 0x1CC418A4u);  // 0012CC56 push 0x1CC418A4
    c.ecx = c.eax;  // 0012CC5B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012CC62);  // 0012CC5D call 0x00458DA0
    return Ret(c);  // 0012CC62 ret
}

// ScrField_IsSet_1CC418A4 (0012CC70): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x1CC418A4 there holds a defined value
void ScrField_IsSet_1CC418A4(X86Context& c) {
    Push(c, c.ecx);  // 0012CC70 push ecx
    Push(c, c.esi);  // 0012CC71 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012CC72 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012CC76 push esi
    CallAt(c, R32(0x922214u), 0x0012CC7D);  // 0012CC77 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012CC7D add esp, 0x04
    if (c.eax != 0) {  // 0012CC82 jz 0x0012CC91
        Push(c, c.esi);  // 0012CC84 push esi
        CallAt(c, 0x0011DB20, 0x0012CC8A);  // 0012CC85 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012CC8A add esp, 0x04
        if (c.eax != 0) goto loc_0012CC9B;  // 0012CC8F jnz 0x0012CC9B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012CC91 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012CC95 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012CC98 pop esi
    c.ecx = Pop(c);  // 0012CC99 pop ecx
    return Ret(c);  // 0012CC9A ret
loc_0012CC9B:
    Push(c, 0x1CC418A4u);  // 0012CC9B push 0x1CC418A4
    c.ecx = c.esp + 0x8u;  // 0012CCA0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012CCA4 push ecx
    c.ecx = c.eax;  // 0012CCA5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012CCAC);  // 0012CCA7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012CCAC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012CCAE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012CCB4 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012CCB7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012CCBB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012CCC2);  // 0012CCBD call 0x0011D640
    c.eax = c.esi;  // 0012CCC2 mov eax, esi
    c.esi = Pop(c);  // 0012CCC4 pop esi
    c.ecx = Pop(c);  // 0012CCC5 pop ecx
    return Ret(c);  // 0012CCC6 ret
}

// ScrField_Default_D57E151D (0012CCD0): adds key 0xD57E151D to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_D57E151D(X86Context& c) {
    Push(c, c.ecx);  // 0012CCD0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012CCD1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012CCD5 push esi
    Push(c, c.eax);  // 0012CCD6 push eax
    CallAt(c, 0x0011DB20, 0x0012CCDC);  // 0012CCD7 call 0x0011DB20
    c.esi = c.eax;  // 0012CCDC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012CCDE add esp, 0x04
    if (c.esi == 0) {  // 0012CCE3 jnz 0x0012CCEA
        c.esi = 0x922E94u;  // 0012CCE5 mov esi, 0x922E94
    }
    Push(c, 0xD57E151Du);  // 0012CCEA push 0xD57E151D
    c.ecx = c.esi;  // 0012CCEF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012CCF6);  // 0012CCF1 call 0x0011DB70
    if (c.eax == 0) {  // 0012CCF8 jnz 0x0012CD15
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012CCFA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012CD00 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012CD04 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012CD08 push edx
        Push(c, 0xD57E151Du);  // 0012CD09 push 0xD57E151D
        c.ecx = c.esi;  // 0012CD0E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012CD15);  // 0012CD10 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012CD15 pop esi
    c.ecx = Pop(c);  // 0012CD16 pop ecx
    return Ret(c);  // 0012CD17 ret
}

// ScrField_IsSet_D57E151D (0012CD20): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xD57E151D there holds a defined value
void ScrField_IsSet_D57E151D(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012CD20 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012CD21 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012CD25 push esi
    CallAt(c, R32(0x922214u), 0x0012CD2C);  // 0012CD26 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012CD2C add esp, 0x04
    if (c.eax != 0) {  // 0012CD31 jz 0x0012CD40
        Push(c, c.esi);  // 0012CD33 push esi
        CallAt(c, 0x0011DB20, 0x0012CD39);  // 0012CD34 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012CD39 add esp, 0x04
        if (c.eax != 0) goto loc_0012CD49;  // 0012CD3E jnz 0x0012CD49
    }
    c.eax = R32(c.esp + 0x8u);  // 0012CD40 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012CD44 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012CD47 pop esi
    return Ret(c);  // 0012CD48 ret
loc_0012CD49:
    Push(c, 0xD57E151Du);  // 0012CD49 push 0xD57E151D
    c.ecx = c.eax;  // 0012CD4E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012CD55);  // 0012CD50 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012CD57 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012CD5D jz 0x0012CD6E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012CD5F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012CD63 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012CD67 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CD6A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012CD6C pop esi
        return Ret(c);  // 0012CD6D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012CD6E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012CD72 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012CD76 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CD79 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012CD7B pop esi
    return Ret(c);  // 0012CD7C ret
}

// ScrField_Default_872C50BF (0012CD80): adds key 0x872C50BF to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_872C50BF(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012CD80 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012CD84 push esi
    Push(c, c.eax);  // 0012CD85 push eax
    CallAt(c, 0x0011DB20, 0x0012CD8B);  // 0012CD86 call 0x0011DB20
    c.esi = c.eax;  // 0012CD8B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012CD8D add esp, 0x04
    if (c.esi == 0) {  // 0012CD92 jnz 0x0012CD99
        c.esi = 0x922E94u;  // 0012CD94 mov esi, 0x922E94
    }
    Push(c, 0x872C50BFu);  // 0012CD99 push 0x872C50BF
    c.ecx = c.esi;  // 0012CD9E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012CDA5);  // 0012CDA0 call 0x0011DB70
    if (c.eax == 0) {  // 0012CDA7 jnz 0x0012CDBB
        c.eax = R32(0x922EC0u);  // 0012CDA9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012CDAE push eax
        Push(c, 0x872C50BFu);  // 0012CDAF push 0x872C50BF
        c.ecx = c.esi;  // 0012CDB4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012CDBB);  // 0012CDB6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012CDBB pop esi
    return Ret(c);  // 0012CDBC ret
}

// ScrField_IsSet_872C50BF (0012CDC0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x872C50BF there holds a defined value
void ScrField_IsSet_872C50BF(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012CDC0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012CDC1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012CDC5 push esi
    CallAt(c, R32(0x922214u), 0x0012CDCC);  // 0012CDC6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012CDCC add esp, 0x04
    if (c.eax != 0) {  // 0012CDD1 jz 0x0012CDE0
        Push(c, c.esi);  // 0012CDD3 push esi
        CallAt(c, 0x0011DB20, 0x0012CDD9);  // 0012CDD4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012CDD9 add esp, 0x04
        if (c.eax != 0) goto loc_0012CDE9;  // 0012CDDE jnz 0x0012CDE9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012CDE0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012CDE4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012CDE7 pop esi
    return Ret(c);  // 0012CDE8 ret
loc_0012CDE9:
    Push(c, 0x872C50BFu);  // 0012CDE9 push 0x872C50BF
    c.ecx = c.eax;  // 0012CDEE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012CDF5);  // 0012CDF0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012CDF7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012CDFD jz 0x0012CE0E
        c.eax = R32(c.eax);  // 0012CDFF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012CE03 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012CE07 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CE0A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012CE0C pop esi
        return Ret(c);  // 0012CE0D ret
    }
    c.eax = c.ecx;  // 0012CE0E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012CE12 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012CE16 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CE19 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012CE1B pop esi
    return Ret(c);  // 0012CE1C ret
}

// ScrField_Default_718B2C3 (0012CE20): adds key 0x718B2C3 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_718B2C3(X86Context& c) {
    Push(c, c.ecx);  // 0012CE20 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012CE21 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012CE25 push esi
    Push(c, c.eax);  // 0012CE26 push eax
    CallAt(c, 0x0011DB20, 0x0012CE2C);  // 0012CE27 call 0x0011DB20
    c.esi = c.eax;  // 0012CE2C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012CE2E add esp, 0x04
    if (c.esi == 0) {  // 0012CE33 jnz 0x0012CE3A
        c.esi = 0x922E94u;  // 0012CE35 mov esi, 0x922E94
    }
    Push(c, 0x718B2C3u);  // 0012CE3A push 0x718B2C3
    c.ecx = c.esi;  // 0012CE3F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012CE46);  // 0012CE41 call 0x0011DB70
    if (c.eax == 0) {  // 0012CE48 jnz 0x0012CE65
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012CE4A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012CE50 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012CE54 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012CE58 push edx
        Push(c, 0x718B2C3u);  // 0012CE59 push 0x718B2C3
        c.ecx = c.esi;  // 0012CE5E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012CE65);  // 0012CE60 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012CE65 pop esi
    c.ecx = Pop(c);  // 0012CE66 pop ecx
    return Ret(c);  // 0012CE67 ret
}

// ScrField_IsSet_718B2C3 (0012CE70): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x718B2C3 there holds a defined value
void ScrField_IsSet_718B2C3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012CE70 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012CE71 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012CE75 push esi
    CallAt(c, R32(0x922214u), 0x0012CE7C);  // 0012CE76 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012CE7C add esp, 0x04
    if (c.eax != 0) {  // 0012CE81 jz 0x0012CE90
        Push(c, c.esi);  // 0012CE83 push esi
        CallAt(c, 0x0011DB20, 0x0012CE89);  // 0012CE84 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012CE89 add esp, 0x04
        if (c.eax != 0) goto loc_0012CE99;  // 0012CE8E jnz 0x0012CE99
    }
    c.eax = R32(c.esp + 0x8u);  // 0012CE90 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012CE94 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012CE97 pop esi
    return Ret(c);  // 0012CE98 ret
loc_0012CE99:
    Push(c, 0x718B2C3u);  // 0012CE99 push 0x718B2C3
    c.ecx = c.eax;  // 0012CE9E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012CEA5);  // 0012CEA0 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012CEA7 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012CEAD jz 0x0012CEBE
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012CEAF mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012CEB3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012CEB7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CEBA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012CEBC pop esi
        return Ret(c);  // 0012CEBD ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012CEBE mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012CEC2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012CEC6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CEC9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012CECB pop esi
    return Ret(c);  // 0012CECC ret
}

// ScrField_Default_34314719 (0012CED0): adds key 0x34314719 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_34314719(X86Context& c) {
    Push(c, c.ecx);  // 0012CED0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012CED1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012CED5 push esi
    Push(c, c.eax);  // 0012CED6 push eax
    CallAt(c, 0x0011DB20, 0x0012CEDC);  // 0012CED7 call 0x0011DB20
    c.esi = c.eax;  // 0012CEDC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012CEDE add esp, 0x04
    if (c.esi == 0) {  // 0012CEE3 jnz 0x0012CEEA
        c.esi = 0x922E94u;  // 0012CEE5 mov esi, 0x922E94
    }
    Push(c, 0x34314719u);  // 0012CEEA push 0x34314719
    c.ecx = c.esi;  // 0012CEEF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012CEF6);  // 0012CEF1 call 0x0011DB70
    if (c.eax == 0) {  // 0012CEF8 jnz 0x0012CF15
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012CEFA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012CF00 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012CF04 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012CF08 push edx
        Push(c, 0x34314719u);  // 0012CF09 push 0x34314719
        c.ecx = c.esi;  // 0012CF0E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012CF15);  // 0012CF10 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012CF15 pop esi
    c.ecx = Pop(c);  // 0012CF16 pop ecx
    return Ret(c);  // 0012CF17 ret
}

// ScrField_IsSet_34314719 (0012CF20): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x34314719 there holds a defined value
void ScrField_IsSet_34314719(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012CF20 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012CF21 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012CF25 push esi
    CallAt(c, R32(0x922214u), 0x0012CF2C);  // 0012CF26 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012CF2C add esp, 0x04
    if (c.eax != 0) {  // 0012CF31 jz 0x0012CF40
        Push(c, c.esi);  // 0012CF33 push esi
        CallAt(c, 0x0011DB20, 0x0012CF39);  // 0012CF34 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012CF39 add esp, 0x04
        if (c.eax != 0) goto loc_0012CF49;  // 0012CF3E jnz 0x0012CF49
    }
    c.eax = R32(c.esp + 0x8u);  // 0012CF40 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012CF44 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012CF47 pop esi
    return Ret(c);  // 0012CF48 ret
loc_0012CF49:
    Push(c, 0x34314719u);  // 0012CF49 push 0x34314719
    c.ecx = c.eax;  // 0012CF4E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012CF55);  // 0012CF50 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012CF57 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012CF5D jz 0x0012CF6E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012CF5F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012CF63 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012CF67 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CF6A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012CF6C pop esi
        return Ret(c);  // 0012CF6D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012CF6E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012CF72 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012CF76 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CF79 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012CF7B pop esi
    return Ret(c);  // 0012CF7C ret
}

// ScrField_Slot_D6EAFAD9 (0012CF80): the slot of key 0xD6EAFAD9 in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_D6EAFAD9(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012CF80 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012CF84 push eax
    CallAt(c, 0x0011DB20, 0x0012CF8A);  // 0012CF85 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012CF8A add esp, 0x04
    if (c.eax == 0) {  // 0012CF8F jnz 0x0012CF96
        c.eax = 0x922E94u;  // 0012CF91 mov eax, 0x922E94
    }
    Push(c, 0xD6EAFAD9u);  // 0012CF96 push 0xD6EAFAD9
    c.ecx = c.eax;  // 0012CF9B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012CFA2);  // 0012CF9D call 0x00458DA0
    return Ret(c);  // 0012CFA2 ret
}

// ScrField_IsSet_D6EAFAD9 (0012CFB0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xD6EAFAD9 there holds a defined value
void ScrField_IsSet_D6EAFAD9(X86Context& c) {
    Push(c, c.ecx);  // 0012CFB0 push ecx
    Push(c, c.esi);  // 0012CFB1 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012CFB2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012CFB6 push esi
    CallAt(c, R32(0x922214u), 0x0012CFBD);  // 0012CFB7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012CFBD add esp, 0x04
    if (c.eax != 0) {  // 0012CFC2 jz 0x0012CFD1
        Push(c, c.esi);  // 0012CFC4 push esi
        CallAt(c, 0x0011DB20, 0x0012CFCA);  // 0012CFC5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012CFCA add esp, 0x04
        if (c.eax != 0) goto loc_0012CFDB;  // 0012CFCF jnz 0x0012CFDB
    }
    c.eax = R32(c.esp + 0xCu);  // 0012CFD1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012CFD5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012CFD8 pop esi
    c.ecx = Pop(c);  // 0012CFD9 pop ecx
    return Ret(c);  // 0012CFDA ret
loc_0012CFDB:
    Push(c, 0xD6EAFAD9u);  // 0012CFDB push 0xD6EAFAD9
    c.ecx = c.esp + 0x8u;  // 0012CFE0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012CFE4 push ecx
    c.ecx = c.eax;  // 0012CFE5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012CFEC);  // 0012CFE7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012CFEC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012CFEE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012CFF4 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012CFF7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012CFFB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012D002);  // 0012CFFD call 0x0011D640
    c.eax = c.esi;  // 0012D002 mov eax, esi
    c.esi = Pop(c);  // 0012D004 pop esi
    c.ecx = Pop(c);  // 0012D005 pop ecx
    return Ret(c);  // 0012D006 ret
}

// ScrField_Default_90E6CDC7 (0012D010): adds key 0x90E6CDC7 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_90E6CDC7(X86Context& c) {
    Push(c, c.ecx);  // 0012D010 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012D011 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012D015 push esi
    Push(c, c.eax);  // 0012D016 push eax
    CallAt(c, 0x0011DB20, 0x0012D01C);  // 0012D017 call 0x0011DB20
    c.esi = c.eax;  // 0012D01C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D01E add esp, 0x04
    if (c.esi == 0) {  // 0012D023 jnz 0x0012D02A
        c.esi = 0x922E94u;  // 0012D025 mov esi, 0x922E94
    }
    Push(c, 0x90E6CDC7u);  // 0012D02A push 0x90E6CDC7
    c.ecx = c.esi;  // 0012D02F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D036);  // 0012D031 call 0x0011DB70
    if (c.eax == 0) {  // 0012D038 jnz 0x0012D04F
        c.ecx = c.esp + 0x4u;  // 0012D03A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012D03E push ecx
        Push(c, 0x90E6CDC7u);  // 0012D03F push 0x90E6CDC7
        c.ecx = c.esi;  // 0012D044 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012D046 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012D04F);  // 0012D04A call 0x00458E10
    }
    c.esi = Pop(c);  // 0012D04F pop esi
    c.ecx = Pop(c);  // 0012D050 pop ecx
    return Ret(c);  // 0012D051 ret
}

// ScrField_IsSet_90E6CDC7 (0012D060): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x90E6CDC7 there holds a defined value
void ScrField_IsSet_90E6CDC7(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012D060 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D061 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D065 push esi
    CallAt(c, R32(0x922214u), 0x0012D06C);  // 0012D066 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D06C add esp, 0x04
    if (c.eax != 0) {  // 0012D071 jz 0x0012D080
        Push(c, c.esi);  // 0012D073 push esi
        CallAt(c, 0x0011DB20, 0x0012D079);  // 0012D074 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D079 add esp, 0x04
        if (c.eax != 0) goto loc_0012D089;  // 0012D07E jnz 0x0012D089
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D080 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D084 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D087 pop esi
    return Ret(c);  // 0012D088 ret
loc_0012D089:
    Push(c, 0x90E6CDC7u);  // 0012D089 push 0x90E6CDC7
    c.ecx = c.eax;  // 0012D08E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D095);  // 0012D090 call 0x0011DB70
    if (c.eax != 0) {  // 0012D097 jz 0x0012D09D
        c.eax = R32(c.eax);  // 0012D099 mov eax, [eax]
        goto loc_0012D09F;  // 0012D09B jmp 0x0012D09F
    }
    c.eax = 0u;  // 0012D09D xor eax, eax
loc_0012D09F:
    Push(c, c.eax);  // 0012D09F push eax
    CallAt(c, R32(0x922214u), 0x0012D0A6);  // 0012D0A0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D0A6 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012D0AB mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012D0AF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D0B2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D0B4 pop esi
    return Ret(c);  // 0012D0B5 ret
}

// ScrField_Default_5CD3D8B8 (0012D0C0): adds key 0x5CD3D8B8 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_5CD3D8B8(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012D0C0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012D0C4 push esi
    Push(c, c.eax);  // 0012D0C5 push eax
    CallAt(c, 0x0011DB20, 0x0012D0CB);  // 0012D0C6 call 0x0011DB20
    c.esi = c.eax;  // 0012D0CB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D0CD add esp, 0x04
    if (c.esi == 0) {  // 0012D0D2 jnz 0x0012D0D9
        c.esi = 0x922E94u;  // 0012D0D4 mov esi, 0x922E94
    }
    Push(c, 0x5CD3D8B8u);  // 0012D0D9 push 0x5CD3D8B8
    c.ecx = c.esi;  // 0012D0DE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D0E5);  // 0012D0E0 call 0x0011DB70
    if (c.eax == 0) {  // 0012D0E7 jnz 0x0012D0FB
        c.eax = R32(0x922EC0u);  // 0012D0E9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012D0EE push eax
        Push(c, 0x5CD3D8B8u);  // 0012D0EF push 0x5CD3D8B8
        c.ecx = c.esi;  // 0012D0F4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012D0FB);  // 0012D0F6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012D0FB pop esi
    return Ret(c);  // 0012D0FC ret
}

// ScrField_IsSet_5CD3D8B8 (0012D100): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x5CD3D8B8 there holds a defined value
void ScrField_IsSet_5CD3D8B8(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012D100 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D101 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D105 push esi
    CallAt(c, R32(0x922214u), 0x0012D10C);  // 0012D106 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D10C add esp, 0x04
    if (c.eax != 0) {  // 0012D111 jz 0x0012D120
        Push(c, c.esi);  // 0012D113 push esi
        CallAt(c, 0x0011DB20, 0x0012D119);  // 0012D114 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D119 add esp, 0x04
        if (c.eax != 0) goto loc_0012D129;  // 0012D11E jnz 0x0012D129
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D120 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D124 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D127 pop esi
    return Ret(c);  // 0012D128 ret
loc_0012D129:
    Push(c, 0x5CD3D8B8u);  // 0012D129 push 0x5CD3D8B8
    c.ecx = c.eax;  // 0012D12E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D135);  // 0012D130 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012D137 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012D13D jz 0x0012D14E
        c.eax = R32(c.eax);  // 0012D13F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012D143 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D147 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D14A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012D14C pop esi
        return Ret(c);  // 0012D14D ret
    }
    c.eax = c.ecx;  // 0012D14E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012D152 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D156 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D159 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D15B pop esi
    return Ret(c);  // 0012D15C ret
}

// ScrField_Default_D952B5CF (0012D160): adds key 0xD952B5CF to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_D952B5CF(X86Context& c) {
    Push(c, c.ecx);  // 0012D160 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012D161 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012D165 push esi
    Push(c, c.eax);  // 0012D166 push eax
    CallAt(c, 0x0011DB20, 0x0012D16C);  // 0012D167 call 0x0011DB20
    c.esi = c.eax;  // 0012D16C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D16E add esp, 0x04
    if (c.esi == 0) {  // 0012D173 jnz 0x0012D17A
        c.esi = 0x922E94u;  // 0012D175 mov esi, 0x922E94
    }
    Push(c, 0xD952B5CFu);  // 0012D17A push 0xD952B5CF
    c.ecx = c.esi;  // 0012D17F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D186);  // 0012D181 call 0x0011DB70
    if (c.eax == 0) {  // 0012D188 jnz 0x0012D19F
        c.ecx = c.esp + 0x4u;  // 0012D18A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012D18E push ecx
        Push(c, 0xD952B5CFu);  // 0012D18F push 0xD952B5CF
        c.ecx = c.esi;  // 0012D194 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012D196 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012D19F);  // 0012D19A call 0x00458E10
    }
    c.esi = Pop(c);  // 0012D19F pop esi
    c.ecx = Pop(c);  // 0012D1A0 pop ecx
    return Ret(c);  // 0012D1A1 ret
}

// ScrField_IsSet_D952B5CF (0012D1B0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xD952B5CF there holds a defined value
void ScrField_IsSet_D952B5CF(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012D1B0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D1B1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D1B5 push esi
    CallAt(c, R32(0x922214u), 0x0012D1BC);  // 0012D1B6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D1BC add esp, 0x04
    if (c.eax != 0) {  // 0012D1C1 jz 0x0012D1D0
        Push(c, c.esi);  // 0012D1C3 push esi
        CallAt(c, 0x0011DB20, 0x0012D1C9);  // 0012D1C4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D1C9 add esp, 0x04
        if (c.eax != 0) goto loc_0012D1D9;  // 0012D1CE jnz 0x0012D1D9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D1D0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D1D4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D1D7 pop esi
    return Ret(c);  // 0012D1D8 ret
loc_0012D1D9:
    Push(c, 0xD952B5CFu);  // 0012D1D9 push 0xD952B5CF
    c.ecx = c.eax;  // 0012D1DE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D1E5);  // 0012D1E0 call 0x0011DB70
    if (c.eax != 0) {  // 0012D1E7 jz 0x0012D1ED
        c.eax = R32(c.eax);  // 0012D1E9 mov eax, [eax]
        goto loc_0012D1EF;  // 0012D1EB jmp 0x0012D1EF
    }
    c.eax = 0u;  // 0012D1ED xor eax, eax
loc_0012D1EF:
    Push(c, c.eax);  // 0012D1EF push eax
    CallAt(c, R32(0x922214u), 0x0012D1F6);  // 0012D1F0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D1F6 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012D1FB mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012D1FF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D202 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D204 pop esi
    return Ret(c);  // 0012D205 ret
}

// ScrField_Default_DBCF23C0 (0012D210): adds key 0xDBCF23C0 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_DBCF23C0(X86Context& c) {
    Push(c, c.ecx);  // 0012D210 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012D211 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012D215 push esi
    Push(c, c.eax);  // 0012D216 push eax
    CallAt(c, 0x0011DB20, 0x0012D21C);  // 0012D217 call 0x0011DB20
    c.esi = c.eax;  // 0012D21C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D21E add esp, 0x04
    if (c.esi == 0) {  // 0012D223 jnz 0x0012D22A
        c.esi = 0x922E94u;  // 0012D225 mov esi, 0x922E94
    }
    Push(c, 0xDBCF23C0u);  // 0012D22A push 0xDBCF23C0
    c.ecx = c.esi;  // 0012D22F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D236);  // 0012D231 call 0x0011DB70
    if (c.eax == 0) {  // 0012D238 jnz 0x0012D255
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012D23A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012D240 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012D244 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012D248 push edx
        Push(c, 0xDBCF23C0u);  // 0012D249 push 0xDBCF23C0
        c.ecx = c.esi;  // 0012D24E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012D255);  // 0012D250 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012D255 pop esi
    c.ecx = Pop(c);  // 0012D256 pop ecx
    return Ret(c);  // 0012D257 ret
}

// ScrField_IsSet_DBCF23C0 (0012D260): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xDBCF23C0 there holds a defined value
void ScrField_IsSet_DBCF23C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012D260 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D261 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D265 push esi
    CallAt(c, R32(0x922214u), 0x0012D26C);  // 0012D266 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D26C add esp, 0x04
    if (c.eax != 0) {  // 0012D271 jz 0x0012D280
        Push(c, c.esi);  // 0012D273 push esi
        CallAt(c, 0x0011DB20, 0x0012D279);  // 0012D274 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D279 add esp, 0x04
        if (c.eax != 0) goto loc_0012D289;  // 0012D27E jnz 0x0012D289
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D280 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D284 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D287 pop esi
    return Ret(c);  // 0012D288 ret
loc_0012D289:
    Push(c, 0xDBCF23C0u);  // 0012D289 push 0xDBCF23C0
    c.ecx = c.eax;  // 0012D28E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D295);  // 0012D290 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012D297 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012D29D jz 0x0012D2AE
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012D29F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012D2A3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D2A7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D2AA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012D2AC pop esi
        return Ret(c);  // 0012D2AD ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012D2AE mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012D2B2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D2B6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D2B9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D2BB pop esi
    return Ret(c);  // 0012D2BC ret
}

// ScrField_Default_5374CC6 (0012D2C0): adds key 0x5374CC6 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_5374CC6(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012D2C0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012D2C4 push esi
    Push(c, c.eax);  // 0012D2C5 push eax
    CallAt(c, 0x0011DB20, 0x0012D2CB);  // 0012D2C6 call 0x0011DB20
    c.esi = c.eax;  // 0012D2CB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D2CD add esp, 0x04
    if (c.esi == 0) {  // 0012D2D2 jnz 0x0012D2D9
        c.esi = 0x922E94u;  // 0012D2D4 mov esi, 0x922E94
    }
    Push(c, 0x5374CC6u);  // 0012D2D9 push 0x5374CC6
    c.ecx = c.esi;  // 0012D2DE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D2E5);  // 0012D2E0 call 0x0011DB70
    if (c.eax == 0) {  // 0012D2E7 jnz 0x0012D2F6
        Push(c, c.eax);  // 0012D2E9 push eax
        Push(c, 0x5374CC6u);  // 0012D2EA push 0x5374CC6
        c.ecx = c.esi;  // 0012D2EF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012D2F6);  // 0012D2F1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012D2F6 pop esi
    return Ret(c);  // 0012D2F7 ret
}

// ScrField_IsSet_5374CC6 (0012D300): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x5374CC6 there holds a defined value
void ScrField_IsSet_5374CC6(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012D300 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D301 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D305 push esi
    CallAt(c, R32(0x922214u), 0x0012D30C);  // 0012D306 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D30C add esp, 0x04
    if (c.eax != 0) {  // 0012D311 jz 0x0012D320
        Push(c, c.esi);  // 0012D313 push esi
        CallAt(c, 0x0011DB20, 0x0012D319);  // 0012D314 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D319 add esp, 0x04
        if (c.eax != 0) goto loc_0012D329;  // 0012D31E jnz 0x0012D329
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D320 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D324 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D327 pop esi
    return Ret(c);  // 0012D328 ret
loc_0012D329:
    Push(c, 0x5374CC6u);  // 0012D329 push 0x5374CC6
    c.ecx = c.eax;  // 0012D32E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D335);  // 0012D330 call 0x0011DB70
    if (c.eax == 0) goto loc_0012D356;  // 0012D337 jz 0x0012D356
    c.eax = R32(c.eax);  // 0012D339 mov eax, [eax]
    if (c.eax == 0) goto loc_0012D356;  // 0012D33D jz 0x0012D356
    if (c.eax == 0xFFFFFFFFu) goto loc_0012D356;  // 0012D342 jz 0x0012D356
    c.eax = 0x1u;  // 0012D344 mov eax, 0x01
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012D34B mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012D34F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D352 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D354 pop esi
    return Ret(c);  // 0012D355 ret
loc_0012D356:
    c.eax = 0u;  // 0012D356 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012D35A mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012D35E setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D361 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D363 pop esi
    return Ret(c);  // 0012D364 ret
}

// ScrField_Default_7212D513 (0012D370): adds key 0x7212D513 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_7212D513(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012D370 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012D374 push esi
    Push(c, c.eax);  // 0012D375 push eax
    CallAt(c, 0x0011DB20, 0x0012D37B);  // 0012D376 call 0x0011DB20
    c.esi = c.eax;  // 0012D37B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D37D add esp, 0x04
    if (c.esi == 0) {  // 0012D382 jnz 0x0012D389
        c.esi = 0x922E94u;  // 0012D384 mov esi, 0x922E94
    }
    Push(c, 0x7212D513u);  // 0012D389 push 0x7212D513
    c.ecx = c.esi;  // 0012D38E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D395);  // 0012D390 call 0x0011DB70
    if (c.eax == 0) {  // 0012D397 jnz 0x0012D3AB
        c.eax = R32(0x922EC0u);  // 0012D399 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012D39E push eax
        Push(c, 0x7212D513u);  // 0012D39F push 0x7212D513
        c.ecx = c.esi;  // 0012D3A4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012D3AB);  // 0012D3A6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012D3AB pop esi
    return Ret(c);  // 0012D3AC ret
}

// ScrField_IsSet_7212D513 (0012D3B0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x7212D513 there holds a defined value
void ScrField_IsSet_7212D513(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012D3B0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D3B1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D3B5 push esi
    CallAt(c, R32(0x922214u), 0x0012D3BC);  // 0012D3B6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D3BC add esp, 0x04
    if (c.eax != 0) {  // 0012D3C1 jz 0x0012D3D0
        Push(c, c.esi);  // 0012D3C3 push esi
        CallAt(c, 0x0011DB20, 0x0012D3C9);  // 0012D3C4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D3C9 add esp, 0x04
        if (c.eax != 0) goto loc_0012D3D9;  // 0012D3CE jnz 0x0012D3D9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D3D0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D3D4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D3D7 pop esi
    return Ret(c);  // 0012D3D8 ret
loc_0012D3D9:
    Push(c, 0x7212D513u);  // 0012D3D9 push 0x7212D513
    c.ecx = c.eax;  // 0012D3DE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D3E5);  // 0012D3E0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012D3E7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012D3ED jz 0x0012D3FE
        c.eax = R32(c.eax);  // 0012D3EF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012D3F3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D3F7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D3FA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012D3FC pop esi
        return Ret(c);  // 0012D3FD ret
    }
    c.eax = c.ecx;  // 0012D3FE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012D402 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D406 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D409 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D40B pop esi
    return Ret(c);  // 0012D40C ret
}

// ScrField_Default_EA4A313A (0012D410): adds key 0xEA4A313A to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_EA4A313A(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012D410 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012D414 push esi
    Push(c, c.eax);  // 0012D415 push eax
    CallAt(c, 0x0011DB20, 0x0012D41B);  // 0012D416 call 0x0011DB20
    c.esi = c.eax;  // 0012D41B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D41D add esp, 0x04
    if (c.esi == 0) {  // 0012D422 jnz 0x0012D429
        c.esi = 0x922E94u;  // 0012D424 mov esi, 0x922E94
    }
    Push(c, 0xEA4A313Au);  // 0012D429 push 0xEA4A313A
    c.ecx = c.esi;  // 0012D42E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D435);  // 0012D430 call 0x0011DB70
    if (c.eax == 0) {  // 0012D437 jnz 0x0012D44B
        c.eax = R32(0x922EC0u);  // 0012D439 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012D43E push eax
        Push(c, 0xEA4A313Au);  // 0012D43F push 0xEA4A313A
        c.ecx = c.esi;  // 0012D444 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012D44B);  // 0012D446 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012D44B pop esi
    return Ret(c);  // 0012D44C ret
}

// ScrField_IsSet_EA4A313A (0012D450): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xEA4A313A there holds a defined value
void ScrField_IsSet_EA4A313A(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012D450 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D451 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D455 push esi
    CallAt(c, R32(0x922214u), 0x0012D45C);  // 0012D456 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D45C add esp, 0x04
    if (c.eax != 0) {  // 0012D461 jz 0x0012D470
        Push(c, c.esi);  // 0012D463 push esi
        CallAt(c, 0x0011DB20, 0x0012D469);  // 0012D464 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D469 add esp, 0x04
        if (c.eax != 0) goto loc_0012D479;  // 0012D46E jnz 0x0012D479
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D470 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D474 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D477 pop esi
    return Ret(c);  // 0012D478 ret
loc_0012D479:
    Push(c, 0xEA4A313Au);  // 0012D479 push 0xEA4A313A
    c.ecx = c.eax;  // 0012D47E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D485);  // 0012D480 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012D487 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012D48D jz 0x0012D49E
        c.eax = R32(c.eax);  // 0012D48F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012D493 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D497 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D49A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012D49C pop esi
        return Ret(c);  // 0012D49D ret
    }
    c.eax = c.ecx;  // 0012D49E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012D4A2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D4A6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D4A9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D4AB pop esi
    return Ret(c);  // 0012D4AC ret
}

// ScrField_Default_AEE44119 (0012D4B0): adds key 0xAEE44119 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_AEE44119(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012D4B0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012D4B4 push esi
    Push(c, c.eax);  // 0012D4B5 push eax
    CallAt(c, 0x0011DB20, 0x0012D4BB);  // 0012D4B6 call 0x0011DB20
    c.esi = c.eax;  // 0012D4BB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D4BD add esp, 0x04
    if (c.esi == 0) {  // 0012D4C2 jnz 0x0012D4C9
        c.esi = 0x922E94u;  // 0012D4C4 mov esi, 0x922E94
    }
    Push(c, 0xAEE44119u);  // 0012D4C9 push 0xAEE44119
    c.ecx = c.esi;  // 0012D4CE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D4D5);  // 0012D4D0 call 0x0011DB70
    if (c.eax == 0) {  // 0012D4D7 jnz 0x0012D4E6
        Push(c, c.eax);  // 0012D4D9 push eax
        Push(c, 0xAEE44119u);  // 0012D4DA push 0xAEE44119
        c.ecx = c.esi;  // 0012D4DF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012D4E6);  // 0012D4E1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012D4E6 pop esi
    return Ret(c);  // 0012D4E7 ret
}

// ScrField_IsSet_AEE44119 (0012D4F0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xAEE44119 there holds a defined value
void ScrField_IsSet_AEE44119(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012D4F0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D4F1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D4F5 push esi
    CallAt(c, R32(0x922214u), 0x0012D4FC);  // 0012D4F6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D4FC add esp, 0x04
    if (c.eax != 0) {  // 0012D501 jz 0x0012D510
        Push(c, c.esi);  // 0012D503 push esi
        CallAt(c, 0x0011DB20, 0x0012D509);  // 0012D504 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D509 add esp, 0x04
        if (c.eax != 0) goto loc_0012D519;  // 0012D50E jnz 0x0012D519
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D510 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D514 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D517 pop esi
    return Ret(c);  // 0012D518 ret
loc_0012D519:
    Push(c, 0xAEE44119u);  // 0012D519 push 0xAEE44119
    c.ecx = c.eax;  // 0012D51E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D525);  // 0012D520 call 0x0011DB70
    if (c.eax != 0) {  // 0012D527 jz 0x0012D53B
        c.eax = R32(c.eax);  // 0012D529 mov eax, [eax]
        ua = c.eax; ub = 0xFEFEFEFEu;
        c.eax = R32(c.esp + 0x8u);  // 0012D530 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D534 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D537 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012D539 pop esi
        return Ret(c);  // 0012D53A ret
    }
    c.eax = 0u;  // 0012D53B xor eax, eax
    ua = c.eax; ub = 0xFEFEFEFEu;
    c.eax = R32(c.esp + 0x8u);  // 0012D542 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D546 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D549 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D54B pop esi
    return Ret(c);  // 0012D54C ret
}

// ScrField_Default_D60FB3D (0012D550): adds key 0xD60FB3D to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_D60FB3D(X86Context& c) {
    Push(c, c.ecx);  // 0012D550 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012D551 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012D555 push esi
    Push(c, c.eax);  // 0012D556 push eax
    CallAt(c, 0x0011DB20, 0x0012D55C);  // 0012D557 call 0x0011DB20
    c.esi = c.eax;  // 0012D55C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D55E add esp, 0x04
    if (c.esi == 0) {  // 0012D563 jnz 0x0012D56A
        c.esi = 0x922E94u;  // 0012D565 mov esi, 0x922E94
    }
    Push(c, 0xD60FB3Du);  // 0012D56A push 0xD60FB3D
    c.ecx = c.esi;  // 0012D56F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D576);  // 0012D571 call 0x0011DB70
    if (c.eax == 0) {  // 0012D578 jnz 0x0012D58F
        c.ecx = c.esp + 0x4u;  // 0012D57A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012D57E push ecx
        Push(c, 0xD60FB3Du);  // 0012D57F push 0xD60FB3D
        c.ecx = c.esi;  // 0012D584 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012D586 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012D58F);  // 0012D58A call 0x00458E10
    }
    c.esi = Pop(c);  // 0012D58F pop esi
    c.ecx = Pop(c);  // 0012D590 pop ecx
    return Ret(c);  // 0012D591 ret
}

// ScrField_IsSet_D60FB3D (0012D5A0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xD60FB3D there holds a defined value
void ScrField_IsSet_D60FB3D(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012D5A0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D5A1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D5A5 push esi
    CallAt(c, R32(0x922214u), 0x0012D5AC);  // 0012D5A6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D5AC add esp, 0x04
    if (c.eax != 0) {  // 0012D5B1 jz 0x0012D5C0
        Push(c, c.esi);  // 0012D5B3 push esi
        CallAt(c, 0x0011DB20, 0x0012D5B9);  // 0012D5B4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D5B9 add esp, 0x04
        if (c.eax != 0) goto loc_0012D5C9;  // 0012D5BE jnz 0x0012D5C9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D5C0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D5C4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D5C7 pop esi
    return Ret(c);  // 0012D5C8 ret
loc_0012D5C9:
    Push(c, 0xD60FB3Du);  // 0012D5C9 push 0xD60FB3D
    c.ecx = c.eax;  // 0012D5CE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D5D5);  // 0012D5D0 call 0x0011DB70
    if (c.eax != 0) {  // 0012D5D7 jz 0x0012D5DD
        c.eax = R32(c.eax);  // 0012D5D9 mov eax, [eax]
        goto loc_0012D5DF;  // 0012D5DB jmp 0x0012D5DF
    }
    c.eax = 0u;  // 0012D5DD xor eax, eax
loc_0012D5DF:
    Push(c, c.eax);  // 0012D5DF push eax
    CallAt(c, R32(0x922214u), 0x0012D5E6);  // 0012D5E0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D5E6 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012D5EB mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012D5EF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D5F2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D5F4 pop esi
    return Ret(c);  // 0012D5F5 ret
}

// ScrField_Default_8903EF3C (0012D600): adds key 0x8903EF3C to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_8903EF3C(X86Context& c) {
    Push(c, c.ecx);  // 0012D600 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012D601 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012D605 push esi
    Push(c, c.eax);  // 0012D606 push eax
    CallAt(c, 0x0011DB20, 0x0012D60C);  // 0012D607 call 0x0011DB20
    c.esi = c.eax;  // 0012D60C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D60E add esp, 0x04
    if (c.esi == 0) {  // 0012D613 jnz 0x0012D61A
        c.esi = 0x922E94u;  // 0012D615 mov esi, 0x922E94
    }
    Push(c, 0x8903EF3Cu);  // 0012D61A push 0x8903EF3C
    c.ecx = c.esi;  // 0012D61F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D626);  // 0012D621 call 0x0011DB70
    if (c.eax == 0) {  // 0012D628 jnz 0x0012D645
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012D62A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012D630 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012D634 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012D638 push edx
        Push(c, 0x8903EF3Cu);  // 0012D639 push 0x8903EF3C
        c.ecx = c.esi;  // 0012D63E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012D645);  // 0012D640 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012D645 pop esi
    c.ecx = Pop(c);  // 0012D646 pop ecx
    return Ret(c);  // 0012D647 ret
}

// ScrField_IsSet_8903EF3C (0012D650): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x8903EF3C there holds a defined value
void ScrField_IsSet_8903EF3C(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012D650 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D651 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D655 push esi
    CallAt(c, R32(0x922214u), 0x0012D65C);  // 0012D656 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D65C add esp, 0x04
    if (c.eax != 0) {  // 0012D661 jz 0x0012D670
        Push(c, c.esi);  // 0012D663 push esi
        CallAt(c, 0x0011DB20, 0x0012D669);  // 0012D664 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D669 add esp, 0x04
        if (c.eax != 0) goto loc_0012D679;  // 0012D66E jnz 0x0012D679
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D670 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D674 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D677 pop esi
    return Ret(c);  // 0012D678 ret
loc_0012D679:
    Push(c, 0x8903EF3Cu);  // 0012D679 push 0x8903EF3C
    c.ecx = c.eax;  // 0012D67E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D685);  // 0012D680 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012D687 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012D68D jz 0x0012D69E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012D68F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012D693 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D697 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D69A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012D69C pop esi
        return Ret(c);  // 0012D69D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012D69E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012D6A2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D6A6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D6A9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D6AB pop esi
    return Ret(c);  // 0012D6AC ret
}

// ScrField_Default_788065EB (0012D6B0): adds key 0x788065EB to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_788065EB(X86Context& c) {
    Push(c, c.ecx);  // 0012D6B0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012D6B1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012D6B5 push esi
    Push(c, c.eax);  // 0012D6B6 push eax
    CallAt(c, 0x0011DB20, 0x0012D6BC);  // 0012D6B7 call 0x0011DB20
    c.esi = c.eax;  // 0012D6BC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D6BE add esp, 0x04
    if (c.esi == 0) {  // 0012D6C3 jnz 0x0012D6CA
        c.esi = 0x922E94u;  // 0012D6C5 mov esi, 0x922E94
    }
    Push(c, 0x788065EBu);  // 0012D6CA push 0x788065EB
    c.ecx = c.esi;  // 0012D6CF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D6D6);  // 0012D6D1 call 0x0011DB70
    if (c.eax == 0) {  // 0012D6D8 jnz 0x0012D6F5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012D6DA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012D6E0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012D6E4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012D6E8 push edx
        Push(c, 0x788065EBu);  // 0012D6E9 push 0x788065EB
        c.ecx = c.esi;  // 0012D6EE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012D6F5);  // 0012D6F0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012D6F5 pop esi
    c.ecx = Pop(c);  // 0012D6F6 pop ecx
    return Ret(c);  // 0012D6F7 ret
}

// ScrField_IsSet_788065EB (0012D700): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x788065EB there holds a defined value
void ScrField_IsSet_788065EB(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012D700 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D701 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D705 push esi
    CallAt(c, R32(0x922214u), 0x0012D70C);  // 0012D706 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D70C add esp, 0x04
    if (c.eax != 0) {  // 0012D711 jz 0x0012D720
        Push(c, c.esi);  // 0012D713 push esi
        CallAt(c, 0x0011DB20, 0x0012D719);  // 0012D714 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D719 add esp, 0x04
        if (c.eax != 0) goto loc_0012D729;  // 0012D71E jnz 0x0012D729
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D720 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D724 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D727 pop esi
    return Ret(c);  // 0012D728 ret
loc_0012D729:
    Push(c, 0x788065EBu);  // 0012D729 push 0x788065EB
    c.ecx = c.eax;  // 0012D72E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D735);  // 0012D730 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012D737 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012D73D jz 0x0012D74E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012D73F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012D743 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D747 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D74A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012D74C pop esi
        return Ret(c);  // 0012D74D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012D74E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012D752 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D756 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D759 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D75B pop esi
    return Ret(c);  // 0012D75C ret
}

// ScrField_Default_1CCAAAF3 (0012D760): adds key 0x1CCAAAF3 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_1CCAAAF3(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012D760 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012D764 push esi
    Push(c, c.eax);  // 0012D765 push eax
    CallAt(c, 0x0011DB20, 0x0012D76B);  // 0012D766 call 0x0011DB20
    c.esi = c.eax;  // 0012D76B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D76D add esp, 0x04
    if (c.esi == 0) {  // 0012D772 jnz 0x0012D779
        c.esi = 0x922E94u;  // 0012D774 mov esi, 0x922E94
    }
    Push(c, 0x1CCAAAF3u);  // 0012D779 push 0x1CCAAAF3
    c.ecx = c.esi;  // 0012D77E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D785);  // 0012D780 call 0x0011DB70
    if (c.eax == 0) {  // 0012D787 jnz 0x0012D79B
        c.eax = R32(0x922EC0u);  // 0012D789 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012D78E push eax
        Push(c, 0x1CCAAAF3u);  // 0012D78F push 0x1CCAAAF3
        c.ecx = c.esi;  // 0012D794 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012D79B);  // 0012D796 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012D79B pop esi
    return Ret(c);  // 0012D79C ret
}

// ScrField_IsSet_1CCAAAF3 (0012D7A0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x1CCAAAF3 there holds a defined value
void ScrField_IsSet_1CCAAAF3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012D7A0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D7A1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D7A5 push esi
    CallAt(c, R32(0x922214u), 0x0012D7AC);  // 0012D7A6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D7AC add esp, 0x04
    if (c.eax != 0) {  // 0012D7B1 jz 0x0012D7C0
        Push(c, c.esi);  // 0012D7B3 push esi
        CallAt(c, 0x0011DB20, 0x0012D7B9);  // 0012D7B4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D7B9 add esp, 0x04
        if (c.eax != 0) goto loc_0012D7C9;  // 0012D7BE jnz 0x0012D7C9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D7C0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D7C4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D7C7 pop esi
    return Ret(c);  // 0012D7C8 ret
loc_0012D7C9:
    Push(c, 0x1CCAAAF3u);  // 0012D7C9 push 0x1CCAAAF3
    c.ecx = c.eax;  // 0012D7CE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D7D5);  // 0012D7D0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012D7D7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012D7DD jz 0x0012D7EE
        c.eax = R32(c.eax);  // 0012D7DF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012D7E3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D7E7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D7EA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012D7EC pop esi
        return Ret(c);  // 0012D7ED ret
    }
    c.eax = c.ecx;  // 0012D7EE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012D7F2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D7F6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D7F9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D7FB pop esi
    return Ret(c);  // 0012D7FC ret
}

// ScrField_Default_88260B0D (0012D800): adds key 0x88260B0D to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_88260B0D(X86Context& c) {
    Push(c, c.ecx);  // 0012D800 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012D801 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012D805 push esi
    Push(c, c.eax);  // 0012D806 push eax
    CallAt(c, 0x0011DB20, 0x0012D80C);  // 0012D807 call 0x0011DB20
    c.esi = c.eax;  // 0012D80C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D80E add esp, 0x04
    if (c.esi == 0) {  // 0012D813 jnz 0x0012D81A
        c.esi = 0x922E94u;  // 0012D815 mov esi, 0x922E94
    }
    Push(c, 0x88260B0Du);  // 0012D81A push 0x88260B0D
    c.ecx = c.esi;  // 0012D81F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D826);  // 0012D821 call 0x0011DB70
    if (c.eax == 0) {  // 0012D828 jnz 0x0012D845
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012D82A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012D830 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012D834 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012D838 push edx
        Push(c, 0x88260B0Du);  // 0012D839 push 0x88260B0D
        c.ecx = c.esi;  // 0012D83E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012D845);  // 0012D840 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012D845 pop esi
    c.ecx = Pop(c);  // 0012D846 pop ecx
    return Ret(c);  // 0012D847 ret
}

// ScrField_IsSet_88260B0D (0012D850): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x88260B0D there holds a defined value
void ScrField_IsSet_88260B0D(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012D850 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D851 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D855 push esi
    CallAt(c, R32(0x922214u), 0x0012D85C);  // 0012D856 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D85C add esp, 0x04
    if (c.eax != 0) {  // 0012D861 jz 0x0012D870
        Push(c, c.esi);  // 0012D863 push esi
        CallAt(c, 0x0011DB20, 0x0012D869);  // 0012D864 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D869 add esp, 0x04
        if (c.eax != 0) goto loc_0012D879;  // 0012D86E jnz 0x0012D879
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D870 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D874 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D877 pop esi
    return Ret(c);  // 0012D878 ret
loc_0012D879:
    Push(c, 0x88260B0Du);  // 0012D879 push 0x88260B0D
    c.ecx = c.eax;  // 0012D87E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D885);  // 0012D880 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012D887 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012D88D jz 0x0012D89E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012D88F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012D893 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D897 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D89A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012D89C pop esi
        return Ret(c);  // 0012D89D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012D89E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012D8A2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D8A6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D8A9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D8AB pop esi
    return Ret(c);  // 0012D8AC ret
}

// ScrField_IsSet_2F68C7A5 (0012D900): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x2F68C7A5 there holds a defined value
void ScrField_IsSet_2F68C7A5(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012D900 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D901 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D905 push esi
    CallAt(c, R32(0x922214u), 0x0012D90C);  // 0012D906 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D90C add esp, 0x04
    if (c.eax != 0) {  // 0012D911 jz 0x0012D920
        Push(c, c.esi);  // 0012D913 push esi
        CallAt(c, 0x0011DB20, 0x0012D919);  // 0012D914 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D919 add esp, 0x04
        if (c.eax != 0) goto loc_0012D929;  // 0012D91E jnz 0x0012D929
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D920 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D924 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D927 pop esi
    return Ret(c);  // 0012D928 ret
loc_0012D929:
    Push(c, 0x2F68C7A5u);  // 0012D929 push 0x2F68C7A5
    c.ecx = c.eax;  // 0012D92E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D935);  // 0012D930 call 0x0011DB70
    if (c.eax != 0) {  // 0012D937 jz 0x0012D93D
        c.eax = R32(c.eax);  // 0012D939 mov eax, [eax]
        goto loc_0012D93F;  // 0012D93B jmp 0x0012D93F
    }
    c.eax = 0u;  // 0012D93D xor eax, eax
loc_0012D93F:
    Push(c, c.eax);  // 0012D93F push eax
    CallAt(c, R32(0x922214u), 0x0012D946);  // 0012D940 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D946 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012D94B mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012D94F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D952 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D954 pop esi
    return Ret(c);  // 0012D955 ret
}

// ScrField_Default_AC835695 (0012D960): adds key 0xAC835695 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_AC835695(X86Context& c) {
    Push(c, c.ecx);  // 0012D960 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012D961 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012D965 push esi
    Push(c, c.eax);  // 0012D966 push eax
    CallAt(c, 0x0011DB20, 0x0012D96C);  // 0012D967 call 0x0011DB20
    c.esi = c.eax;  // 0012D96C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D96E add esp, 0x04
    if (c.esi == 0) {  // 0012D973 jnz 0x0012D97A
        c.esi = 0x922E94u;  // 0012D975 mov esi, 0x922E94
    }
    Push(c, 0xAC835695u);  // 0012D97A push 0xAC835695
    c.ecx = c.esi;  // 0012D97F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D986);  // 0012D981 call 0x0011DB70
    if (c.eax == 0) {  // 0012D988 jnz 0x0012D9A5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012D98A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012D990 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012D994 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012D998 push edx
        Push(c, 0xAC835695u);  // 0012D999 push 0xAC835695
        c.ecx = c.esi;  // 0012D99E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012D9A5);  // 0012D9A0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012D9A5 pop esi
    c.ecx = Pop(c);  // 0012D9A6 pop ecx
    return Ret(c);  // 0012D9A7 ret
}

// ScrField_IsSet_AC835695 (0012D9B0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xAC835695 there holds a defined value
void ScrField_IsSet_AC835695(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012D9B0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D9B1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D9B5 push esi
    CallAt(c, R32(0x922214u), 0x0012D9BC);  // 0012D9B6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D9BC add esp, 0x04
    if (c.eax != 0) {  // 0012D9C1 jz 0x0012D9D0
        Push(c, c.esi);  // 0012D9C3 push esi
        CallAt(c, 0x0011DB20, 0x0012D9C9);  // 0012D9C4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D9C9 add esp, 0x04
        if (c.eax != 0) goto loc_0012D9D9;  // 0012D9CE jnz 0x0012D9D9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D9D0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D9D4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D9D7 pop esi
    return Ret(c);  // 0012D9D8 ret
loc_0012D9D9:
    Push(c, 0xAC835695u);  // 0012D9D9 push 0xAC835695
    c.ecx = c.eax;  // 0012D9DE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D9E5);  // 0012D9E0 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012D9E7 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012D9ED jz 0x0012D9FE
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012D9EF mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012D9F3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D9F7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D9FA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012D9FC pop esi
        return Ret(c);  // 0012D9FD ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012D9FE mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012DA02 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DA06 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DA09 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012DA0B pop esi
    return Ret(c);  // 0012DA0C ret
}

// ScrField_IsSet_147BEB00 (0012DA50): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x147BEB00 there holds a defined value
void ScrField_IsSet_147BEB00(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012DA50 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012DA51 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012DA55 push esi
    CallAt(c, R32(0x922214u), 0x0012DA5C);  // 0012DA56 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012DA5C add esp, 0x04
    if (c.eax != 0) {  // 0012DA61 jz 0x0012DA70
        Push(c, c.esi);  // 0012DA63 push esi
        CallAt(c, 0x0011DB20, 0x0012DA69);  // 0012DA64 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012DA69 add esp, 0x04
        if (c.eax != 0) goto loc_0012DA79;  // 0012DA6E jnz 0x0012DA79
    }
    c.eax = R32(c.esp + 0x8u);  // 0012DA70 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012DA74 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012DA77 pop esi
    return Ret(c);  // 0012DA78 ret
loc_0012DA79:
    Push(c, 0x147BEB00u);  // 0012DA79 push 0x147BEB00
    c.ecx = c.eax;  // 0012DA7E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012DA85);  // 0012DA80 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012DA87 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012DA8D jz 0x0012DA9E
        c.eax = R32(c.eax);  // 0012DA8F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012DA93 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DA97 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DA9A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012DA9C pop esi
        return Ret(c);  // 0012DA9D ret
    }
    c.eax = c.ecx;  // 0012DA9E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012DAA2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DAA6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DAA9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012DAAB pop esi
    return Ret(c);  // 0012DAAC ret
}

// ScrField_Default_4D917BA7 (0012DAB0): adds key 0x4D917BA7 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_4D917BA7(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012DAB0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012DAB4 push esi
    Push(c, c.eax);  // 0012DAB5 push eax
    CallAt(c, 0x0011DB20, 0x0012DABB);  // 0012DAB6 call 0x0011DB20
    c.esi = c.eax;  // 0012DABB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012DABD add esp, 0x04
    if (c.esi == 0) {  // 0012DAC2 jnz 0x0012DAC9
        c.esi = 0x922E94u;  // 0012DAC4 mov esi, 0x922E94
    }
    Push(c, 0x4D917BA7u);  // 0012DAC9 push 0x4D917BA7
    c.ecx = c.esi;  // 0012DACE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012DAD5);  // 0012DAD0 call 0x0011DB70
    if (c.eax == 0) {  // 0012DAD7 jnz 0x0012DAEB
        c.eax = R32(0x922EC0u);  // 0012DAD9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012DADE push eax
        Push(c, 0x4D917BA7u);  // 0012DADF push 0x4D917BA7
        c.ecx = c.esi;  // 0012DAE4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012DAEB);  // 0012DAE6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012DAEB pop esi
    return Ret(c);  // 0012DAEC ret
}

// ScrField_IsSet_4D917BA7 (0012DAF0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x4D917BA7 there holds a defined value
void ScrField_IsSet_4D917BA7(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012DAF0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012DAF1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012DAF5 push esi
    CallAt(c, R32(0x922214u), 0x0012DAFC);  // 0012DAF6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012DAFC add esp, 0x04
    if (c.eax != 0) {  // 0012DB01 jz 0x0012DB10
        Push(c, c.esi);  // 0012DB03 push esi
        CallAt(c, 0x0011DB20, 0x0012DB09);  // 0012DB04 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012DB09 add esp, 0x04
        if (c.eax != 0) goto loc_0012DB19;  // 0012DB0E jnz 0x0012DB19
    }
    c.eax = R32(c.esp + 0x8u);  // 0012DB10 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012DB14 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012DB17 pop esi
    return Ret(c);  // 0012DB18 ret
loc_0012DB19:
    Push(c, 0x4D917BA7u);  // 0012DB19 push 0x4D917BA7
    c.ecx = c.eax;  // 0012DB1E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012DB25);  // 0012DB20 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012DB27 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012DB2D jz 0x0012DB3E
        c.eax = R32(c.eax);  // 0012DB2F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012DB33 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DB37 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DB3A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012DB3C pop esi
        return Ret(c);  // 0012DB3D ret
    }
    c.eax = c.ecx;  // 0012DB3E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012DB42 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DB46 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DB49 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012DB4B pop esi
    return Ret(c);  // 0012DB4C ret
}

// ScrField_Slot_F203DF5E (0012DB50): the slot of key 0xF203DF5E in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_F203DF5E(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012DB50 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012DB54 push eax
    CallAt(c, 0x0011DB20, 0x0012DB5A);  // 0012DB55 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012DB5A add esp, 0x04
    if (c.eax == 0) {  // 0012DB5F jnz 0x0012DB66
        c.eax = 0x922E94u;  // 0012DB61 mov eax, 0x922E94
    }
    Push(c, 0xF203DF5Eu);  // 0012DB66 push 0xF203DF5E
    c.ecx = c.eax;  // 0012DB6B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012DB72);  // 0012DB6D call 0x00458DA0
    return Ret(c);  // 0012DB72 ret
}

// ScrField_IsSet_F203DF5E (0012DB80): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xF203DF5E there holds a defined value
void ScrField_IsSet_F203DF5E(X86Context& c) {
    Push(c, c.ecx);  // 0012DB80 push ecx
    Push(c, c.esi);  // 0012DB81 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012DB82 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012DB86 push esi
    CallAt(c, R32(0x922214u), 0x0012DB8D);  // 0012DB87 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012DB8D add esp, 0x04
    if (c.eax != 0) {  // 0012DB92 jz 0x0012DBA1
        Push(c, c.esi);  // 0012DB94 push esi
        CallAt(c, 0x0011DB20, 0x0012DB9A);  // 0012DB95 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012DB9A add esp, 0x04
        if (c.eax != 0) goto loc_0012DBAB;  // 0012DB9F jnz 0x0012DBAB
    }
    c.eax = R32(c.esp + 0xCu);  // 0012DBA1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012DBA5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012DBA8 pop esi
    c.ecx = Pop(c);  // 0012DBA9 pop ecx
    return Ret(c);  // 0012DBAA ret
loc_0012DBAB:
    Push(c, 0xF203DF5Eu);  // 0012DBAB push 0xF203DF5E
    c.ecx = c.esp + 0x8u;  // 0012DBB0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012DBB4 push ecx
    c.ecx = c.eax;  // 0012DBB5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012DBBC);  // 0012DBB7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012DBBC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012DBBE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012DBC4 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012DBC7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012DBCB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012DBD2);  // 0012DBCD call 0x0011D640
    c.eax = c.esi;  // 0012DBD2 mov eax, esi
    c.esi = Pop(c);  // 0012DBD4 pop esi
    c.ecx = Pop(c);  // 0012DBD5 pop ecx
    return Ret(c);  // 0012DBD6 ret
}

// ScrField_Default_1E46F957 (0012DBE0): adds key 0x1E46F957 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_1E46F957(X86Context& c) {
    Push(c, c.ecx);  // 0012DBE0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012DBE1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012DBE5 push esi
    Push(c, c.eax);  // 0012DBE6 push eax
    CallAt(c, 0x0011DB20, 0x0012DBEC);  // 0012DBE7 call 0x0011DB20
    c.esi = c.eax;  // 0012DBEC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012DBEE add esp, 0x04
    if (c.esi == 0) {  // 0012DBF3 jnz 0x0012DBFA
        c.esi = 0x922E94u;  // 0012DBF5 mov esi, 0x922E94
    }
    Push(c, 0x1E46F957u);  // 0012DBFA push 0x1E46F957
    c.ecx = c.esi;  // 0012DBFF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012DC06);  // 0012DC01 call 0x0011DB70
    if (c.eax == 0) {  // 0012DC08 jnz 0x0012DC25
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012DC0A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012DC10 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012DC14 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012DC18 push edx
        Push(c, 0x1E46F957u);  // 0012DC19 push 0x1E46F957
        c.ecx = c.esi;  // 0012DC1E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012DC25);  // 0012DC20 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012DC25 pop esi
    c.ecx = Pop(c);  // 0012DC26 pop ecx
    return Ret(c);  // 0012DC27 ret
}

// ScrField_IsSet_FC14A52 (0012DCE0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xFC14A52 there holds a defined value
void ScrField_IsSet_FC14A52(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012DCE0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012DCE1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012DCE5 push esi
    CallAt(c, R32(0x922214u), 0x0012DCEC);  // 0012DCE6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012DCEC add esp, 0x04
    if (c.eax != 0) {  // 0012DCF1 jz 0x0012DD00
        Push(c, c.esi);  // 0012DCF3 push esi
        CallAt(c, 0x0011DB20, 0x0012DCF9);  // 0012DCF4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012DCF9 add esp, 0x04
        if (c.eax != 0) goto loc_0012DD09;  // 0012DCFE jnz 0x0012DD09
    }
    c.eax = R32(c.esp + 0x8u);  // 0012DD00 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012DD04 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012DD07 pop esi
    return Ret(c);  // 0012DD08 ret
loc_0012DD09:
    Push(c, 0xFC14A52u);  // 0012DD09 push 0xFC14A52
    c.ecx = c.eax;  // 0012DD0E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012DD15);  // 0012DD10 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012DD17 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012DD1D jz 0x0012DD2E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012DD1F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012DD23 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DD27 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DD2A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012DD2C pop esi
        return Ret(c);  // 0012DD2D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012DD2E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012DD32 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DD36 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DD39 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012DD3B pop esi
    return Ret(c);  // 0012DD3C ret
}

// ScrField_IsSet_2EECEFB8 (0012DD90): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x2EECEFB8 there holds a defined value
void ScrField_IsSet_2EECEFB8(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012DD90 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012DD91 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012DD95 push esi
    CallAt(c, R32(0x922214u), 0x0012DD9C);  // 0012DD96 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012DD9C add esp, 0x04
    if (c.eax != 0) {  // 0012DDA1 jz 0x0012DDB0
        Push(c, c.esi);  // 0012DDA3 push esi
        CallAt(c, 0x0011DB20, 0x0012DDA9);  // 0012DDA4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012DDA9 add esp, 0x04
        if (c.eax != 0) goto loc_0012DDB9;  // 0012DDAE jnz 0x0012DDB9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012DDB0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012DDB4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012DDB7 pop esi
    return Ret(c);  // 0012DDB8 ret
loc_0012DDB9:
    Push(c, 0x2EECEFB8u);  // 0012DDB9 push 0x2EECEFB8
    c.ecx = c.eax;  // 0012DDBE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012DDC5);  // 0012DDC0 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012DDC7 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012DDCD jz 0x0012DDDE
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012DDCF mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012DDD3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DDD7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DDDA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012DDDC pop esi
        return Ret(c);  // 0012DDDD ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012DDDE mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012DDE2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DDE6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DDE9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012DDEB pop esi
    return Ret(c);  // 0012DDEC ret
}

// ScrField_Default_D8E13E71 (0012DDF0): adds key 0xD8E13E71 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_D8E13E71(X86Context& c) {
    Push(c, c.ecx);  // 0012DDF0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012DDF1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012DDF5 push esi
    Push(c, c.eax);  // 0012DDF6 push eax
    CallAt(c, 0x0011DB20, 0x0012DDFC);  // 0012DDF7 call 0x0011DB20
    c.esi = c.eax;  // 0012DDFC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012DDFE add esp, 0x04
    if (c.esi == 0) {  // 0012DE03 jnz 0x0012DE0A
        c.esi = 0x922E94u;  // 0012DE05 mov esi, 0x922E94
    }
    Push(c, 0xD8E13E71u);  // 0012DE0A push 0xD8E13E71
    c.ecx = c.esi;  // 0012DE0F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012DE16);  // 0012DE11 call 0x0011DB70
    if (c.eax == 0) {  // 0012DE18 jnz 0x0012DE35
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012DE1A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012DE20 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012DE24 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012DE28 push edx
        Push(c, 0xD8E13E71u);  // 0012DE29 push 0xD8E13E71
        c.ecx = c.esi;  // 0012DE2E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012DE35);  // 0012DE30 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012DE35 pop esi
    c.ecx = Pop(c);  // 0012DE36 pop ecx
    return Ret(c);  // 0012DE37 ret
}

// ScrField_IsSet_D8E13E71 (0012DE40): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xD8E13E71 there holds a defined value
void ScrField_IsSet_D8E13E71(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012DE40 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012DE41 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012DE45 push esi
    CallAt(c, R32(0x922214u), 0x0012DE4C);  // 0012DE46 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012DE4C add esp, 0x04
    if (c.eax != 0) {  // 0012DE51 jz 0x0012DE60
        Push(c, c.esi);  // 0012DE53 push esi
        CallAt(c, 0x0011DB20, 0x0012DE59);  // 0012DE54 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012DE59 add esp, 0x04
        if (c.eax != 0) goto loc_0012DE69;  // 0012DE5E jnz 0x0012DE69
    }
    c.eax = R32(c.esp + 0x8u);  // 0012DE60 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012DE64 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012DE67 pop esi
    return Ret(c);  // 0012DE68 ret
loc_0012DE69:
    Push(c, 0xD8E13E71u);  // 0012DE69 push 0xD8E13E71
    c.ecx = c.eax;  // 0012DE6E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012DE75);  // 0012DE70 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012DE77 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012DE7D jz 0x0012DE8E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012DE7F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012DE83 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DE87 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DE8A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012DE8C pop esi
        return Ret(c);  // 0012DE8D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012DE8E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012DE92 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DE96 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DE99 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012DE9B pop esi
    return Ret(c);  // 0012DE9C ret
}

// ScrField_Default_8C05EF86 (0012DEA0): adds key 0x8C05EF86 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_8C05EF86(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012DEA0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012DEA4 push esi
    Push(c, c.eax);  // 0012DEA5 push eax
    CallAt(c, 0x0011DB20, 0x0012DEAB);  // 0012DEA6 call 0x0011DB20
    c.esi = c.eax;  // 0012DEAB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012DEAD add esp, 0x04
    if (c.esi == 0) {  // 0012DEB2 jnz 0x0012DEB9
        c.esi = 0x922E94u;  // 0012DEB4 mov esi, 0x922E94
    }
    Push(c, 0x8C05EF86u);  // 0012DEB9 push 0x8C05EF86
    c.ecx = c.esi;  // 0012DEBE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012DEC5);  // 0012DEC0 call 0x0011DB70
    if (c.eax == 0) {  // 0012DEC7 jnz 0x0012DEDB
        c.eax = R32(0x922EC0u);  // 0012DEC9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012DECE push eax
        Push(c, 0x8C05EF86u);  // 0012DECF push 0x8C05EF86
        c.ecx = c.esi;  // 0012DED4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012DEDB);  // 0012DED6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012DEDB pop esi
    return Ret(c);  // 0012DEDC ret
}

// ScrField_IsSet_8C05EF86 (0012DEE0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x8C05EF86 there holds a defined value
void ScrField_IsSet_8C05EF86(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012DEE0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012DEE1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012DEE5 push esi
    CallAt(c, R32(0x922214u), 0x0012DEEC);  // 0012DEE6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012DEEC add esp, 0x04
    if (c.eax != 0) {  // 0012DEF1 jz 0x0012DF00
        Push(c, c.esi);  // 0012DEF3 push esi
        CallAt(c, 0x0011DB20, 0x0012DEF9);  // 0012DEF4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012DEF9 add esp, 0x04
        if (c.eax != 0) goto loc_0012DF09;  // 0012DEFE jnz 0x0012DF09
    }
    c.eax = R32(c.esp + 0x8u);  // 0012DF00 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012DF04 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012DF07 pop esi
    return Ret(c);  // 0012DF08 ret
loc_0012DF09:
    Push(c, 0x8C05EF86u);  // 0012DF09 push 0x8C05EF86
    c.ecx = c.eax;  // 0012DF0E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012DF15);  // 0012DF10 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012DF17 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012DF1D jz 0x0012DF2E
        c.eax = R32(c.eax);  // 0012DF1F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012DF23 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DF27 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DF2A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012DF2C pop esi
        return Ret(c);  // 0012DF2D ret
    }
    c.eax = c.ecx;  // 0012DF2E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012DF32 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DF36 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DF39 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012DF3B pop esi
    return Ret(c);  // 0012DF3C ret
}

// ScrField_IsSet_54E90118 (0012DF80): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x54E90118 there holds a defined value
void ScrField_IsSet_54E90118(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012DF80 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012DF81 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012DF85 push esi
    CallAt(c, R32(0x922214u), 0x0012DF8C);  // 0012DF86 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012DF8C add esp, 0x04
    if (c.eax != 0) {  // 0012DF91 jz 0x0012DFA0
        Push(c, c.esi);  // 0012DF93 push esi
        CallAt(c, 0x0011DB20, 0x0012DF99);  // 0012DF94 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012DF99 add esp, 0x04
        if (c.eax != 0) goto loc_0012DFA9;  // 0012DF9E jnz 0x0012DFA9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012DFA0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012DFA4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012DFA7 pop esi
    return Ret(c);  // 0012DFA8 ret
loc_0012DFA9:
    Push(c, 0x54E90118u);  // 0012DFA9 push 0x54E90118
    c.ecx = c.eax;  // 0012DFAE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012DFB5);  // 0012DFB0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012DFB7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012DFBD jz 0x0012DFCE
        c.eax = R32(c.eax);  // 0012DFBF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012DFC3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DFC7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DFCA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012DFCC pop esi
        return Ret(c);  // 0012DFCD ret
    }
    c.eax = c.ecx;  // 0012DFCE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012DFD2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DFD6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DFD9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012DFDB pop esi
    return Ret(c);  // 0012DFDC ret
}

// ScrField_IsSet_166FE566 (0012E030): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x166FE566 there holds a defined value
void ScrField_IsSet_166FE566(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0012E030 push ecx
    Push(c, c.esi);  // 0012E031 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012E032 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012E036 push esi
    CallAt(c, R32(0x922214u), 0x0012E03D);  // 0012E037 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E03D add esp, 0x04
    if (c.eax != 0) {  // 0012E042 jz 0x0012E051
        Push(c, c.esi);  // 0012E044 push esi
        CallAt(c, 0x0011DB20, 0x0012E04A);  // 0012E045 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012E04A add esp, 0x04
        if (c.eax != 0) goto loc_0012E05B;  // 0012E04F jnz 0x0012E05B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012E051 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012E055 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012E058 pop esi
    c.ecx = Pop(c);  // 0012E059 pop ecx
    return Ret(c);  // 0012E05A ret
loc_0012E05B:
    Push(c, 0x166FE566u);  // 0012E05B push 0x166FE566
    c.ecx = c.eax;  // 0012E060 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012E067);  // 0012E062 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 0012E069 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 0012E071 jz 0x0012E077
        c.eax = R32(c.eax);  // 0012E073 mov eax, [eax]
        goto loc_0012E081;  // 0012E075 jmp 0x0012E081
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0012E077 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 0012E07D mov eax, [esp+0x04]
loc_0012E081:
    W32(c.esp + 0x4u, c.eax);  // 0012E081 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 0012E085 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0012E08E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0012E092 jnp 0x0012E0A7
        c.eax = 0x1u;  // 0012E094 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 0012E09B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012E09F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E0A2 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012E0A4 pop esi
        c.ecx = Pop(c);  // 0012E0A5 pop ecx
        return Ret(c);  // 0012E0A6 ret
    }
    c.eax = 0u;  // 0012E0A7 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 0012E0AB mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012E0AF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E0B2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012E0B4 pop esi
    c.ecx = Pop(c);  // 0012E0B5 pop ecx
    return Ret(c);  // 0012E0B6 ret
}

// ScrField_Default_6F63273 (0012E0C0): adds key 0x6F63273 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_6F63273(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012E0C0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012E0C4 push esi
    Push(c, c.eax);  // 0012E0C5 push eax
    CallAt(c, 0x0011DB20, 0x0012E0CB);  // 0012E0C6 call 0x0011DB20
    c.esi = c.eax;  // 0012E0CB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012E0CD add esp, 0x04
    if (c.esi == 0) {  // 0012E0D2 jnz 0x0012E0D9
        c.esi = 0x922E94u;  // 0012E0D4 mov esi, 0x922E94
    }
    Push(c, 0x6F63273u);  // 0012E0D9 push 0x6F63273
    c.ecx = c.esi;  // 0012E0DE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012E0E5);  // 0012E0E0 call 0x0011DB70
    if (c.eax == 0) {  // 0012E0E7 jnz 0x0012E0FB
        c.eax = R32(0x922EC0u);  // 0012E0E9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012E0EE push eax
        Push(c, 0x6F63273u);  // 0012E0EF push 0x6F63273
        c.ecx = c.esi;  // 0012E0F4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012E0FB);  // 0012E0F6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012E0FB pop esi
    return Ret(c);  // 0012E0FC ret
}

}  // namespace decomp

DECOMP_FUNC(0012A6D0) { decomp::ScrField_Default_7212D405(ctx); }
DECOMP_FUNC(0012A710) { decomp::ScrField_IsSet_7212D405(ctx); }
DECOMP_FUNC(0012A770) { decomp::ScrField_Default_A027AABF(ctx); }
DECOMP_FUNC(0012A7B0) { decomp::ScrField_IsSet_A027AABF(ctx); }
DECOMP_FUNC(0012A810) { decomp::ScrField_Slot_22CB4CDD(ctx); }
DECOMP_FUNC(0012A840) { decomp::ScrField_IsSet_22CB4CDD(ctx); }
DECOMP_FUNC(0012A8A0) { decomp::ScrField_Default_93C3CF6C(ctx); }
DECOMP_FUNC(0012A8E0) { decomp::ScrField_IsSet_93C3CF6C(ctx); }
DECOMP_FUNC(0012A940) { decomp::ScrField_Default_D553F35A(ctx); }
DECOMP_FUNC(0012A980) { decomp::ScrField_IsSet_D553F35A(ctx); }
DECOMP_FUNC(0012AAC0) { decomp::ScrField_Default_484FD687(ctx); }
DECOMP_FUNC(0012AB00) { decomp::ScrField_IsSet_484FD687(ctx); }
DECOMP_FUNC(0012AB60) { decomp::ScrField_Default_5553515D(ctx); }
DECOMP_FUNC(0012ABB0) { decomp::ScrField_IsSet_5553515D(ctx); }
DECOMP_FUNC(0012AC10) { decomp::ScrField_Default_4225D5C5(ctx); }
DECOMP_FUNC(0012AC60) { decomp::ScrField_IsSet_4225D5C5(ctx); }
DECOMP_FUNC(0012ACC0) { decomp::ScrField_Default_C511E266(ctx); }
DECOMP_FUNC(0012AD40) { decomp::ScrField_Slot_B6ABDC5E(ctx); }
DECOMP_FUNC(0012AD70) { decomp::ScrField_IsSet_B6ABDC5E(ctx); }
DECOMP_FUNC(0012ADD0) { decomp::ScrField_Default_B42C3B83(ctx); }
DECOMP_FUNC(0012AE10) { decomp::ScrField_IsSet_B42C3B83(ctx); }
DECOMP_FUNC(0012AE70) { decomp::ScrField_Default_65637EE2(ctx); }
DECOMP_FUNC(0012AEB0) { decomp::ScrField_IsSet_65637EE2(ctx); }
DECOMP_FUNC(0012AF10) { decomp::ScrField_Slot_22282CA0(ctx); }
DECOMP_FUNC(0012AF40) { decomp::ScrField_IsSet_22282CA0(ctx); }
DECOMP_FUNC(0012AFA0) { decomp::ScrField_Default_382B25(ctx); }
DECOMP_FUNC(0012AFE0) { decomp::ScrField_IsSet_382B25(ctx); }
DECOMP_FUNC(0012B040) { decomp::ScrField_Default_98D8D171(ctx); }
DECOMP_FUNC(0012B090) { decomp::ScrField_IsSet_98D8D171(ctx); }
DECOMP_FUNC(0012B0F0) { decomp::ScrField_Default_D850F89E(ctx); }
DECOMP_FUNC(0012B130) { decomp::ScrField_IsSet_D850F89E(ctx); }
DECOMP_FUNC(0012B190) { decomp::ScrField_Slot_2A11980E(ctx); }
DECOMP_FUNC(0012B1C0) { decomp::ScrField_IsSet_2A11980E(ctx); }
DECOMP_FUNC(0012B220) { decomp::ScrField_Slot_B8EAFADD(ctx); }
DECOMP_FUNC(0012B250) { decomp::ScrField_IsSet_B8EAFADD(ctx); }
DECOMP_FUNC(0012B2B0) { decomp::ScrField_Default_C0F54BD3(ctx); }
DECOMP_FUNC(0012B300) { decomp::ScrField_IsSet_C0F54BD3(ctx); }
DECOMP_FUNC(0012B360) { decomp::ScrField_Default_70C2E5BB(ctx); }
DECOMP_FUNC(0012B3A0) { decomp::ScrField_IsSet_70C2E5BB(ctx); }
DECOMP_FUNC(0012B4E0) { decomp::ScrField_Default_398AE8(ctx); }
DECOMP_FUNC(0012B520) { decomp::ScrField_IsSet_398AE8(ctx); }
DECOMP_FUNC(0012B5D0) { decomp::ScrField_IsSet_3873520A(ctx); }
DECOMP_FUNC(0012B6F0) { decomp::ScrField_Default_5F01D656(ctx); }
DECOMP_FUNC(0012B730) { decomp::ScrField_IsSet_5F01D656(ctx); }
DECOMP_FUNC(0012B790) { decomp::ScrField_Default_C3F4BDFC(ctx); }
DECOMP_FUNC(0012B7D0) { decomp::ScrField_IsSet_C3F4BDFC(ctx); }
DECOMP_FUNC(0012B830) { decomp::ScrField_Default_8473DD9D(ctx); }
DECOMP_FUNC(0012B8D0) { decomp::ScrField_Default_B8826C68(ctx); }
DECOMP_FUNC(0012B910) { decomp::ScrField_IsSet_B8826C68(ctx); }
DECOMP_FUNC(0012B9B0) { decomp::ScrField_Default_5903940(ctx); }
DECOMP_FUNC(0012B9F0) { decomp::ScrField_IsSet_5903940(ctx); }
DECOMP_FUNC(0012BA50) { decomp::ScrField_Default_B31E91B0(ctx); }
DECOMP_FUNC(0012BA90) { decomp::ScrField_IsSet_B31E91B0(ctx); }
DECOMP_FUNC(0012BB20) { decomp::ScrField_IsSet_5D2529A(ctx); }
DECOMP_FUNC(0012BC60) { decomp::ScrField_Slot_CC2BACA1(ctx); }
DECOMP_FUNC(0012BC90) { decomp::ScrField_IsSet_CC2BACA1(ctx); }
DECOMP_FUNC(0012BD50) { decomp::ScrField_IsSet_E2E8D8A5(ctx); }
DECOMP_FUNC(0012BE50) { decomp::ScrField_IsSet_380A75C4(ctx); }
DECOMP_FUNC(0012BEB0) { decomp::ScrField_Default_C0F54BD2(ctx); }
DECOMP_FUNC(0012BF00) { decomp::ScrField_IsSet_C0F54BD2(ctx); }
DECOMP_FUNC(0012BF60) { decomp::ScrField_Default_DDFA2C42(ctx); }
DECOMP_FUNC(0012BFB0) { decomp::ScrField_IsSet_DDFA2C42(ctx); }
DECOMP_FUNC(0012C060) { decomp::ScrField_IsSet_B873524F(ctx); }
DECOMP_FUNC(0012C0F0) { decomp::ScrField_Default_9AEC9C1A(ctx); }
DECOMP_FUNC(0012C130) { decomp::ScrField_IsSet_9AEC9C1A(ctx); }
DECOMP_FUNC(0012C270) { decomp::ScrField_Default_EDC6DDD3(ctx); }
DECOMP_FUNC(0012C2B0) { decomp::ScrField_IsSet_EDC6DDD3(ctx); }
DECOMP_FUNC(0012C310) { decomp::ScrField_Default_AA3CDDDE(ctx); }
DECOMP_FUNC(0012C360) { decomp::ScrField_IsSet_AA3CDDDE(ctx); }
DECOMP_FUNC(0012C3C0) { decomp::ScrField_Default_4C7E3571(ctx); }
DECOMP_FUNC(0012C400) { decomp::ScrField_IsSet_4C7E3571(ctx); }
DECOMP_FUNC(0012C460) { decomp::ScrField_Default_916AA46C(ctx); }
DECOMP_FUNC(0012C4A0) { decomp::ScrField_IsSet_916AA46C(ctx); }
DECOMP_FUNC(0012C500) { decomp::ScrField_Default_7AB1FDF4(ctx); }
DECOMP_FUNC(0012C540) { decomp::ScrField_IsSet_7AB1FDF4(ctx); }
DECOMP_FUNC(0012C5A0) { decomp::ScrField_Default_339844(ctx); }
DECOMP_FUNC(0012C5F0) { decomp::ScrField_IsSet_339844(ctx); }
DECOMP_FUNC(0012C650) { decomp::ScrField_Default_1EA97196(ctx); }
DECOMP_FUNC(0012C6A0) { decomp::ScrField_IsSet_1EA97196(ctx); }
DECOMP_FUNC(0012C700) { decomp::ScrField_Default_6671D055(ctx); }
DECOMP_FUNC(0012C750) { decomp::ScrField_IsSet_6671D055(ctx); }
DECOMP_FUNC(0012C7B0) { decomp::ScrField_Slot_E6F61FA7(ctx); }
DECOMP_FUNC(0012C7E0) { decomp::ScrField_IsSet_E6F61FA7(ctx); }
DECOMP_FUNC(0012C840) { decomp::ScrField_Slot_62BEA65(ctx); }
DECOMP_FUNC(0012C870) { decomp::ScrField_IsSet_62BEA65(ctx); }
DECOMP_FUNC(0012C8D0) { decomp::ScrField_Default_CC043125(ctx); }
DECOMP_FUNC(0012C920) { decomp::ScrField_IsSet_CC043125(ctx); }
DECOMP_FUNC(0012C9D0) { decomp::ScrField_IsSet_766FE577(ctx); }
DECOMP_FUNC(0012CA60) { decomp::ScrField_Default_2CDBAAD4(ctx); }
DECOMP_FUNC(0012CAB0) { decomp::ScrField_IsSet_2CDBAAD4(ctx); }
DECOMP_FUNC(0012CB10) { decomp::ScrField_Default_9C0E3C3D(ctx); }
DECOMP_FUNC(0012CB50) { decomp::ScrField_IsSet_9C0E3C3D(ctx); }
DECOMP_FUNC(0012CBB0) { decomp::ScrField_Slot_D91E5C5B(ctx); }
DECOMP_FUNC(0012CBE0) { decomp::ScrField_IsSet_D91E5C5B(ctx); }
DECOMP_FUNC(0012CC40) { decomp::ScrField_Slot_1CC418A4(ctx); }
DECOMP_FUNC(0012CC70) { decomp::ScrField_IsSet_1CC418A4(ctx); }
DECOMP_FUNC(0012CCD0) { decomp::ScrField_Default_D57E151D(ctx); }
DECOMP_FUNC(0012CD20) { decomp::ScrField_IsSet_D57E151D(ctx); }
DECOMP_FUNC(0012CD80) { decomp::ScrField_Default_872C50BF(ctx); }
DECOMP_FUNC(0012CDC0) { decomp::ScrField_IsSet_872C50BF(ctx); }
DECOMP_FUNC(0012CE20) { decomp::ScrField_Default_718B2C3(ctx); }
DECOMP_FUNC(0012CE70) { decomp::ScrField_IsSet_718B2C3(ctx); }
DECOMP_FUNC(0012CED0) { decomp::ScrField_Default_34314719(ctx); }
DECOMP_FUNC(0012CF20) { decomp::ScrField_IsSet_34314719(ctx); }
DECOMP_FUNC(0012CF80) { decomp::ScrField_Slot_D6EAFAD9(ctx); }
DECOMP_FUNC(0012CFB0) { decomp::ScrField_IsSet_D6EAFAD9(ctx); }
DECOMP_FUNC(0012D010) { decomp::ScrField_Default_90E6CDC7(ctx); }
DECOMP_FUNC(0012D060) { decomp::ScrField_IsSet_90E6CDC7(ctx); }
DECOMP_FUNC(0012D0C0) { decomp::ScrField_Default_5CD3D8B8(ctx); }
DECOMP_FUNC(0012D100) { decomp::ScrField_IsSet_5CD3D8B8(ctx); }
DECOMP_FUNC(0012D160) { decomp::ScrField_Default_D952B5CF(ctx); }
DECOMP_FUNC(0012D1B0) { decomp::ScrField_IsSet_D952B5CF(ctx); }
DECOMP_FUNC(0012D210) { decomp::ScrField_Default_DBCF23C0(ctx); }
DECOMP_FUNC(0012D260) { decomp::ScrField_IsSet_DBCF23C0(ctx); }
DECOMP_FUNC(0012D2C0) { decomp::ScrField_Default_5374CC6(ctx); }
DECOMP_FUNC(0012D300) { decomp::ScrField_IsSet_5374CC6(ctx); }
DECOMP_FUNC(0012D370) { decomp::ScrField_Default_7212D513(ctx); }
DECOMP_FUNC(0012D3B0) { decomp::ScrField_IsSet_7212D513(ctx); }
DECOMP_FUNC(0012D410) { decomp::ScrField_Default_EA4A313A(ctx); }
DECOMP_FUNC(0012D450) { decomp::ScrField_IsSet_EA4A313A(ctx); }
DECOMP_FUNC(0012D4B0) { decomp::ScrField_Default_AEE44119(ctx); }
DECOMP_FUNC(0012D4F0) { decomp::ScrField_IsSet_AEE44119(ctx); }
DECOMP_FUNC(0012D550) { decomp::ScrField_Default_D60FB3D(ctx); }
DECOMP_FUNC(0012D5A0) { decomp::ScrField_IsSet_D60FB3D(ctx); }
DECOMP_FUNC(0012D600) { decomp::ScrField_Default_8903EF3C(ctx); }
DECOMP_FUNC(0012D650) { decomp::ScrField_IsSet_8903EF3C(ctx); }
DECOMP_FUNC(0012D6B0) { decomp::ScrField_Default_788065EB(ctx); }
DECOMP_FUNC(0012D700) { decomp::ScrField_IsSet_788065EB(ctx); }
DECOMP_FUNC(0012D760) { decomp::ScrField_Default_1CCAAAF3(ctx); }
DECOMP_FUNC(0012D7A0) { decomp::ScrField_IsSet_1CCAAAF3(ctx); }
DECOMP_FUNC(0012D800) { decomp::ScrField_Default_88260B0D(ctx); }
DECOMP_FUNC(0012D850) { decomp::ScrField_IsSet_88260B0D(ctx); }
DECOMP_FUNC(0012D900) { decomp::ScrField_IsSet_2F68C7A5(ctx); }
DECOMP_FUNC(0012D960) { decomp::ScrField_Default_AC835695(ctx); }
DECOMP_FUNC(0012D9B0) { decomp::ScrField_IsSet_AC835695(ctx); }
DECOMP_FUNC(0012DA50) { decomp::ScrField_IsSet_147BEB00(ctx); }
DECOMP_FUNC(0012DAB0) { decomp::ScrField_Default_4D917BA7(ctx); }
DECOMP_FUNC(0012DAF0) { decomp::ScrField_IsSet_4D917BA7(ctx); }
DECOMP_FUNC(0012DB50) { decomp::ScrField_Slot_F203DF5E(ctx); }
DECOMP_FUNC(0012DB80) { decomp::ScrField_IsSet_F203DF5E(ctx); }
DECOMP_FUNC(0012DBE0) { decomp::ScrField_Default_1E46F957(ctx); }
DECOMP_FUNC(0012DCE0) { decomp::ScrField_IsSet_FC14A52(ctx); }
DECOMP_FUNC(0012DD90) { decomp::ScrField_IsSet_2EECEFB8(ctx); }
DECOMP_FUNC(0012DDF0) { decomp::ScrField_Default_D8E13E71(ctx); }
DECOMP_FUNC(0012DE40) { decomp::ScrField_IsSet_D8E13E71(ctx); }
DECOMP_FUNC(0012DEA0) { decomp::ScrField_Default_8C05EF86(ctx); }
DECOMP_FUNC(0012DEE0) { decomp::ScrField_IsSet_8C05EF86(ctx); }
DECOMP_FUNC(0012DF80) { decomp::ScrField_IsSet_54E90118(ctx); }
DECOMP_FUNC(0012E030) { decomp::ScrField_IsSet_166FE566(ctx); }
DECOMP_FUNC(0012E0C0) { decomp::ScrField_Default_6F63273(ctx); }
