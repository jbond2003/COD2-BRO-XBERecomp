// qcommon/qcommon_fs: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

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

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// ScrField_IsStringSet_00191A30 (00191A30)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_00191A30(X86Context& c) {
    Push(c, c.ecx);  // 00191A30 push ecx
    Push(c, c.esi);  // 00191A31 push esi
    c.esi = R32(c.esp + 0x10u);  // 00191A32 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00191A36 push esi
    CallAt(c, R32(0x922214u), 0x00191A3D);  // 00191A37 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00191A3D add esp, 0x04
    if (c.eax != 0) {  // 00191A42 jz 0x00191A51
        Push(c, c.esi);  // 00191A44 push esi
        CallAt(c, 0x0011DB20, 0x00191A4A);  // 00191A45 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00191A4A add esp, 0x04
        if (c.eax != 0) goto loc_00191A5B;  // 00191A4F jnz 0x00191A5B
    }
    c.eax = R32(c.esp + 0xCu);  // 00191A51 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00191A55 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00191A58 pop esi
    c.ecx = Pop(c);  // 00191A59 pop ecx
    return Ret(c);  // 00191A5A ret
loc_00191A5B:
    Push(c, 0x9C1519ACu);  // 00191A5B push 0x9C1519AC
    c.ecx = c.esp + 0x8u;  // 00191A60 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00191A64 push ecx
    c.ecx = c.eax;  // 00191A65 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x00191A6C);  // 00191A67 call 0x0052BD10
    c.ecx = R32(c.eax);  // 00191A6C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 00191A6E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00191A74 setnz dl
    c.ecx = c.esp + 0x4u;  // 00191A77 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 00191A7B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00191A82);  // 00191A7D call 0x0011D640
    c.eax = c.esi;  // 00191A82 mov eax, esi
    c.esi = Pop(c);  // 00191A84 pop esi
    c.ecx = Pop(c);  // 00191A85 pop ecx
    return Ret(c);  // 00191A86 ret
}

// ScrField_InitInt_00191A90 (00191A90)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00191A90(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00191A90 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00191A94 push esi
    Push(c, c.eax);  // 00191A95 push eax
    CallAt(c, 0x0011DB20, 0x00191A9B);  // 00191A96 call 0x0011DB20
    c.esi = c.eax;  // 00191A9B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00191A9D add esp, 0x04
    if (c.esi == 0) {  // 00191AA2 jnz 0x00191AA9
        c.esi = 0x922E94u;  // 00191AA4 mov esi, 0x922E94
    }
    Push(c, 0x1EE3F374u);  // 00191AA9 push 0x1EE3F374
    c.ecx = c.esi;  // 00191AAE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00191AB5);  // 00191AB0 call 0x0011DB70
    if (c.eax == 0) {  // 00191AB7 jnz 0x00191ACB
        c.eax = R32(0x922EC0u);  // 00191AB9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00191ABE push eax
        Push(c, 0x1EE3F374u);  // 00191ABF push 0x1EE3F374
        c.ecx = c.esi;  // 00191AC4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00191ACB);  // 00191AC6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00191ACB pop esi
    return Ret(c);  // 00191ACC ret
}

// ScrField_IsIntSet_00191AD0 (00191AD0)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00191AD0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00191AD0 push esi
    c.esi = R32(c.esp + 0xCu);  // 00191AD1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00191AD5 push esi
    CallAt(c, R32(0x922214u), 0x00191ADC);  // 00191AD6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00191ADC add esp, 0x04
    if (c.eax != 0) {  // 00191AE1 jz 0x00191AF0
        Push(c, c.esi);  // 00191AE3 push esi
        CallAt(c, 0x0011DB20, 0x00191AE9);  // 00191AE4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00191AE9 add esp, 0x04
        if (c.eax != 0) goto loc_00191AF9;  // 00191AEE jnz 0x00191AF9
    }
    c.eax = R32(c.esp + 0x8u);  // 00191AF0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00191AF4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00191AF7 pop esi
    return Ret(c);  // 00191AF8 ret
loc_00191AF9:
    Push(c, 0x1EE3F374u);  // 00191AF9 push 0x1EE3F374
    c.ecx = c.eax;  // 00191AFE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00191B05);  // 00191B00 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00191B07 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00191B0D jz 0x00191B1E
        c.eax = R32(c.eax);  // 00191B0F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00191B13 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00191B17 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00191B1A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00191B1C pop esi
        return Ret(c);  // 00191B1D ret
    }
    c.eax = c.ecx;  // 00191B1E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00191B22 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00191B26 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00191B29 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00191B2B pop esi
    return Ret(c);  // 00191B2C ret
}

// ScrField_InitInt_00191B30 (00191B30)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00191B30(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00191B30 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00191B34 push esi
    Push(c, c.eax);  // 00191B35 push eax
    CallAt(c, 0x0011DB20, 0x00191B3B);  // 00191B36 call 0x0011DB20
    c.esi = c.eax;  // 00191B3B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00191B3D add esp, 0x04
    if (c.esi == 0) {  // 00191B42 jnz 0x00191B49
        c.esi = 0x922E94u;  // 00191B44 mov esi, 0x922E94
    }
    Push(c, 0xBF9DC6E4u);  // 00191B49 push 0xBF9DC6E4
    c.ecx = c.esi;  // 00191B4E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00191B55);  // 00191B50 call 0x0011DB70
    if (c.eax == 0) {  // 00191B57 jnz 0x00191B6B
        c.eax = R32(0x922EC0u);  // 00191B59 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00191B5E push eax
        Push(c, 0xBF9DC6E4u);  // 00191B5F push 0xBF9DC6E4
        c.ecx = c.esi;  // 00191B64 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00191B6B);  // 00191B66 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00191B6B pop esi
    return Ret(c);  // 00191B6C ret
}

// ScrField_IsIntSet_00191B70 (00191B70)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00191B70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00191B70 push esi
    c.esi = R32(c.esp + 0xCu);  // 00191B71 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00191B75 push esi
    CallAt(c, R32(0x922214u), 0x00191B7C);  // 00191B76 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00191B7C add esp, 0x04
    if (c.eax != 0) {  // 00191B81 jz 0x00191B90
        Push(c, c.esi);  // 00191B83 push esi
        CallAt(c, 0x0011DB20, 0x00191B89);  // 00191B84 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00191B89 add esp, 0x04
        if (c.eax != 0) goto loc_00191B99;  // 00191B8E jnz 0x00191B99
    }
    c.eax = R32(c.esp + 0x8u);  // 00191B90 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00191B94 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00191B97 pop esi
    return Ret(c);  // 00191B98 ret
loc_00191B99:
    Push(c, 0xBF9DC6E4u);  // 00191B99 push 0xBF9DC6E4
    c.ecx = c.eax;  // 00191B9E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00191BA5);  // 00191BA0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00191BA7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00191BAD jz 0x00191BBE
        c.eax = R32(c.eax);  // 00191BAF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00191BB3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00191BB7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00191BBA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00191BBC pop esi
        return Ret(c);  // 00191BBD ret
    }
    c.eax = c.ecx;  // 00191BBE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00191BC2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00191BC6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00191BC9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00191BCB pop esi
    return Ret(c);  // 00191BCC ret
}

// ScrField_InitInt_00191BD0 (00191BD0)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00191BD0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00191BD0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00191BD4 push esi
    Push(c, c.eax);  // 00191BD5 push eax
    CallAt(c, 0x0011DB20, 0x00191BDB);  // 00191BD6 call 0x0011DB20
    c.esi = c.eax;  // 00191BDB mov esi, eax
    c.esp = c.esp + 0x4u;  // 00191BDD add esp, 0x04
    if (c.esi == 0) {  // 00191BE2 jnz 0x00191BE9
        c.esi = 0x922E94u;  // 00191BE4 mov esi, 0x922E94
    }
    Push(c, 0xDD7E1820u);  // 00191BE9 push 0xDD7E1820
    c.ecx = c.esi;  // 00191BEE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00191BF5);  // 00191BF0 call 0x0011DB70
    if (c.eax == 0) {  // 00191BF7 jnz 0x00191C0B
        c.eax = R32(0x922EC0u);  // 00191BF9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00191BFE push eax
        Push(c, 0xDD7E1820u);  // 00191BFF push 0xDD7E1820
        c.ecx = c.esi;  // 00191C04 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00191C0B);  // 00191C06 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00191C0B pop esi
    return Ret(c);  // 00191C0C ret
}

// ScrField_IsIntSet_00191C10 (00191C10)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00191C10(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00191C10 push esi
    c.esi = R32(c.esp + 0xCu);  // 00191C11 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00191C15 push esi
    CallAt(c, R32(0x922214u), 0x00191C1C);  // 00191C16 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00191C1C add esp, 0x04
    if (c.eax != 0) {  // 00191C21 jz 0x00191C30
        Push(c, c.esi);  // 00191C23 push esi
        CallAt(c, 0x0011DB20, 0x00191C29);  // 00191C24 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00191C29 add esp, 0x04
        if (c.eax != 0) goto loc_00191C39;  // 00191C2E jnz 0x00191C39
    }
    c.eax = R32(c.esp + 0x8u);  // 00191C30 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00191C34 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00191C37 pop esi
    return Ret(c);  // 00191C38 ret
loc_00191C39:
    Push(c, 0xDD7E1820u);  // 00191C39 push 0xDD7E1820
    c.ecx = c.eax;  // 00191C3E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00191C45);  // 00191C40 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00191C47 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00191C4D jz 0x00191C5E
        c.eax = R32(c.eax);  // 00191C4F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00191C53 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00191C57 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00191C5A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00191C5C pop esi
        return Ret(c);  // 00191C5D ret
    }
    c.eax = c.ecx;  // 00191C5E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00191C62 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00191C66 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00191C69 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00191C6B pop esi
    return Ret(c);  // 00191C6C ret
}

// ScrField_InitInt_00191C70 (00191C70)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00191C70(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00191C70 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00191C74 push esi
    Push(c, c.eax);  // 00191C75 push eax
    CallAt(c, 0x0011DB20, 0x00191C7B);  // 00191C76 call 0x0011DB20
    c.esi = c.eax;  // 00191C7B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00191C7D add esp, 0x04
    if (c.esi == 0) {  // 00191C82 jnz 0x00191C89
        c.esi = 0x922E94u;  // 00191C84 mov esi, 0x922E94
    }
    Push(c, 0xF56955A1u);  // 00191C89 push 0xF56955A1
    c.ecx = c.esi;  // 00191C8E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00191C95);  // 00191C90 call 0x0011DB70
    if (c.eax == 0) {  // 00191C97 jnz 0x00191CAB
        c.eax = R32(0x922EC0u);  // 00191C99 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00191C9E push eax
        Push(c, 0xF56955A1u);  // 00191C9F push 0xF56955A1
        c.ecx = c.esi;  // 00191CA4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00191CAB);  // 00191CA6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00191CAB pop esi
    return Ret(c);  // 00191CAC ret
}

// ScrField_IsIntSet_00191CB0 (00191CB0)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00191CB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00191CB0 push esi
    c.esi = R32(c.esp + 0xCu);  // 00191CB1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00191CB5 push esi
    CallAt(c, R32(0x922214u), 0x00191CBC);  // 00191CB6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00191CBC add esp, 0x04
    if (c.eax != 0) {  // 00191CC1 jz 0x00191CD0
        Push(c, c.esi);  // 00191CC3 push esi
        CallAt(c, 0x0011DB20, 0x00191CC9);  // 00191CC4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00191CC9 add esp, 0x04
        if (c.eax != 0) goto loc_00191CD9;  // 00191CCE jnz 0x00191CD9
    }
    c.eax = R32(c.esp + 0x8u);  // 00191CD0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00191CD4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00191CD7 pop esi
    return Ret(c);  // 00191CD8 ret
loc_00191CD9:
    Push(c, 0xF56955A1u);  // 00191CD9 push 0xF56955A1
    c.ecx = c.eax;  // 00191CDE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00191CE5);  // 00191CE0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00191CE7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00191CED jz 0x00191CFE
        c.eax = R32(c.eax);  // 00191CEF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00191CF3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00191CF7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00191CFA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00191CFC pop esi
        return Ret(c);  // 00191CFD ret
    }
    c.eax = c.ecx;  // 00191CFE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00191D02 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00191D06 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00191D09 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00191D0B pop esi
    return Ret(c);  // 00191D0C ret
}

// ScrField_InitInt_00191D10 (00191D10)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00191D10(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00191D10 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00191D14 push esi
    Push(c, c.eax);  // 00191D15 push eax
    CallAt(c, 0x0011DB20, 0x00191D1B);  // 00191D16 call 0x0011DB20
    c.esi = c.eax;  // 00191D1B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00191D1D add esp, 0x04
    if (c.esi == 0) {  // 00191D22 jnz 0x00191D29
        c.esi = 0x922E94u;  // 00191D24 mov esi, 0x922E94
    }
    Push(c, 0xBFC60F36u);  // 00191D29 push 0xBFC60F36
    c.ecx = c.esi;  // 00191D2E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00191D35);  // 00191D30 call 0x0011DB70
    if (c.eax == 0) {  // 00191D37 jnz 0x00191D4B
        c.eax = R32(0x922EB4u);  // 00191D39 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 00191D3E push eax
        Push(c, 0xBFC60F36u);  // 00191D3F push 0xBFC60F36
        c.ecx = c.esi;  // 00191D44 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00191D4B);  // 00191D46 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00191D4B pop esi
    return Ret(c);  // 00191D4C ret
}

// ScrField_IsIntSet_00191D50 (00191D50)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00191D50(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00191D50 push esi
    c.esi = R32(c.esp + 0xCu);  // 00191D51 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00191D55 push esi
    CallAt(c, R32(0x922214u), 0x00191D5C);  // 00191D56 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00191D5C add esp, 0x04
    if (c.eax != 0) {  // 00191D61 jz 0x00191D70
        Push(c, c.esi);  // 00191D63 push esi
        CallAt(c, 0x0011DB20, 0x00191D69);  // 00191D64 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00191D69 add esp, 0x04
        if (c.eax != 0) goto loc_00191D79;  // 00191D6E jnz 0x00191D79
    }
    c.eax = R32(c.esp + 0x8u);  // 00191D70 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00191D74 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00191D77 pop esi
    return Ret(c);  // 00191D78 ret
loc_00191D79:
    Push(c, 0xBFC60F36u);  // 00191D79 push 0xBFC60F36
    c.ecx = c.eax;  // 00191D7E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00191D85);  // 00191D80 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EB4u);  // 00191D87 mov ecx, [0x00922EB4]
    if (ua != 0) {  // 00191D8D jz 0x00191D9E
        c.eax = R32(c.eax);  // 00191D8F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00191D93 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00191D97 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00191D9A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00191D9C pop esi
        return Ret(c);  // 00191D9D ret
    }
    c.eax = c.ecx;  // 00191D9E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00191DA2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00191DA6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00191DA9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00191DAB pop esi
    return Ret(c);  // 00191DAC ret
}

// ScrField_InitInt_00191DB0 (00191DB0)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00191DB0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00191DB0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00191DB4 push esi
    Push(c, c.eax);  // 00191DB5 push eax
    CallAt(c, 0x0011DB20, 0x00191DBB);  // 00191DB6 call 0x0011DB20
    c.esi = c.eax;  // 00191DBB mov esi, eax
    c.esp = c.esp + 0x4u;  // 00191DBD add esp, 0x04
    if (c.esi == 0) {  // 00191DC2 jnz 0x00191DC9
        c.esi = 0x922E94u;  // 00191DC4 mov esi, 0x922E94
    }
    Push(c, 0x80658B23u);  // 00191DC9 push 0x80658B23
    c.ecx = c.esi;  // 00191DCE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00191DD5);  // 00191DD0 call 0x0011DB70
    if (c.eax == 0) {  // 00191DD7 jnz 0x00191DEB
        c.eax = R32(0x922EC0u);  // 00191DD9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00191DDE push eax
        Push(c, 0x80658B23u);  // 00191DDF push 0x80658B23
        c.ecx = c.esi;  // 00191DE4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00191DEB);  // 00191DE6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00191DEB pop esi
    return Ret(c);  // 00191DEC ret
}

// ScrField_IsIntSet_00191DF0 (00191DF0)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00191DF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00191DF0 push esi
    c.esi = R32(c.esp + 0xCu);  // 00191DF1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00191DF5 push esi
    CallAt(c, R32(0x922214u), 0x00191DFC);  // 00191DF6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00191DFC add esp, 0x04
    if (c.eax != 0) {  // 00191E01 jz 0x00191E10
        Push(c, c.esi);  // 00191E03 push esi
        CallAt(c, 0x0011DB20, 0x00191E09);  // 00191E04 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00191E09 add esp, 0x04
        if (c.eax != 0) goto loc_00191E19;  // 00191E0E jnz 0x00191E19
    }
    c.eax = R32(c.esp + 0x8u);  // 00191E10 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00191E14 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00191E17 pop esi
    return Ret(c);  // 00191E18 ret
loc_00191E19:
    Push(c, 0x80658B23u);  // 00191E19 push 0x80658B23
    c.ecx = c.eax;  // 00191E1E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00191E25);  // 00191E20 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00191E27 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00191E2D jz 0x00191E3E
        c.eax = R32(c.eax);  // 00191E2F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00191E33 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00191E37 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00191E3A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00191E3C pop esi
        return Ret(c);  // 00191E3D ret
    }
    c.eax = c.ecx;  // 00191E3E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00191E42 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00191E46 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00191E49 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00191E4B pop esi
    return Ret(c);  // 00191E4C ret
}

// ScrField_InitString_00191E50 (00191E50)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_00191E50(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00191E50 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00191E54 push eax
    CallAt(c, 0x0011DB20, 0x00191E5A);  // 00191E55 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00191E5A add esp, 0x04
    if (c.eax == 0) {  // 00191E5F jnz 0x00191E66
        c.eax = 0x922E94u;  // 00191E61 mov eax, 0x922E94
    }
    Push(c, 0x210B183Cu);  // 00191E66 push 0x210B183C
    c.ecx = c.eax;  // 00191E6B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00191E72);  // 00191E6D call 0x00458DA0
    return Ret(c);  // 00191E72 ret
}

// ScrField_IsStringSet_00191E80 (00191E80)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_00191E80(X86Context& c) {
    Push(c, c.ecx);  // 00191E80 push ecx
    Push(c, c.esi);  // 00191E81 push esi
    c.esi = R32(c.esp + 0x10u);  // 00191E82 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00191E86 push esi
    CallAt(c, R32(0x922214u), 0x00191E8D);  // 00191E87 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00191E8D add esp, 0x04
    if (c.eax != 0) {  // 00191E92 jz 0x00191EA1
        Push(c, c.esi);  // 00191E94 push esi
        CallAt(c, 0x0011DB20, 0x00191E9A);  // 00191E95 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00191E9A add esp, 0x04
        if (c.eax != 0) goto loc_00191EAB;  // 00191E9F jnz 0x00191EAB
    }
    c.eax = R32(c.esp + 0xCu);  // 00191EA1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00191EA5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00191EA8 pop esi
    c.ecx = Pop(c);  // 00191EA9 pop ecx
    return Ret(c);  // 00191EAA ret
loc_00191EAB:
    Push(c, 0x210B183Cu);  // 00191EAB push 0x210B183C
    c.ecx = c.esp + 0x8u;  // 00191EB0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00191EB4 push ecx
    c.ecx = c.eax;  // 00191EB5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x00191EBC);  // 00191EB7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 00191EBC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 00191EBE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00191EC4 setnz dl
    c.ecx = c.esp + 0x4u;  // 00191EC7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 00191ECB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00191ED2);  // 00191ECD call 0x0011D640
    c.eax = c.esi;  // 00191ED2 mov eax, esi
    c.esi = Pop(c);  // 00191ED4 pop esi
    c.ecx = Pop(c);  // 00191ED5 pop ecx
    return Ret(c);  // 00191ED6 ret
}

// ScrField_InitInt_00191EE0 (00191EE0)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00191EE0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00191EE0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00191EE4 push esi
    Push(c, c.eax);  // 00191EE5 push eax
    CallAt(c, 0x0011DB20, 0x00191EEB);  // 00191EE6 call 0x0011DB20
    c.esi = c.eax;  // 00191EEB mov esi, eax
    c.esp = c.esp + 0x4u;  // 00191EED add esp, 0x04
    if (c.esi == 0) {  // 00191EF2 jnz 0x00191EF9
        c.esi = 0x922E94u;  // 00191EF4 mov esi, 0x922E94
    }
    Push(c, 0x7FA1FC35u);  // 00191EF9 push 0x7FA1FC35
    c.ecx = c.esi;  // 00191EFE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00191F05);  // 00191F00 call 0x0011DB70
    if (c.eax == 0) {  // 00191F07 jnz 0x00191F1B
        c.eax = R32(0x922EC0u);  // 00191F09 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00191F0E push eax
        Push(c, 0x7FA1FC35u);  // 00191F0F push 0x7FA1FC35
        c.ecx = c.esi;  // 00191F14 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00191F1B);  // 00191F16 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00191F1B pop esi
    return Ret(c);  // 00191F1C ret
}

// ScrField_IsIntSet_00191F20 (00191F20)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00191F20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00191F20 push esi
    c.esi = R32(c.esp + 0xCu);  // 00191F21 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00191F25 push esi
    CallAt(c, R32(0x922214u), 0x00191F2C);  // 00191F26 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00191F2C add esp, 0x04
    if (c.eax != 0) {  // 00191F31 jz 0x00191F40
        Push(c, c.esi);  // 00191F33 push esi
        CallAt(c, 0x0011DB20, 0x00191F39);  // 00191F34 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00191F39 add esp, 0x04
        if (c.eax != 0) goto loc_00191F49;  // 00191F3E jnz 0x00191F49
    }
    c.eax = R32(c.esp + 0x8u);  // 00191F40 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00191F44 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00191F47 pop esi
    return Ret(c);  // 00191F48 ret
loc_00191F49:
    Push(c, 0x7FA1FC35u);  // 00191F49 push 0x7FA1FC35
    c.ecx = c.eax;  // 00191F4E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00191F55);  // 00191F50 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00191F57 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00191F5D jz 0x00191F6E
        c.eax = R32(c.eax);  // 00191F5F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00191F63 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00191F67 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00191F6A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00191F6C pop esi
        return Ret(c);  // 00191F6D ret
    }
    c.eax = c.ecx;  // 00191F6E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00191F72 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00191F76 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00191F79 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00191F7B pop esi
    return Ret(c);  // 00191F7C ret
}

// ScrField_InitString_00191F80 (00191F80)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_00191F80(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00191F80 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00191F84 push eax
    CallAt(c, 0x0011DB20, 0x00191F8A);  // 00191F85 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00191F8A add esp, 0x04
    if (c.eax == 0) {  // 00191F8F jnz 0x00191F96
        c.eax = 0x922E94u;  // 00191F91 mov eax, 0x922E94
    }
    Push(c, 0x7C52AC8Eu);  // 00191F96 push 0x7C52AC8E
    c.ecx = c.eax;  // 00191F9B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00191FA2);  // 00191F9D call 0x00458DA0
    return Ret(c);  // 00191FA2 ret
}

// ScrField_IsStringSet_00191FB0 (00191FB0)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_00191FB0(X86Context& c) {
    Push(c, c.ecx);  // 00191FB0 push ecx
    Push(c, c.esi);  // 00191FB1 push esi
    c.esi = R32(c.esp + 0x10u);  // 00191FB2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00191FB6 push esi
    CallAt(c, R32(0x922214u), 0x00191FBD);  // 00191FB7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00191FBD add esp, 0x04
    if (c.eax != 0) {  // 00191FC2 jz 0x00191FD1
        Push(c, c.esi);  // 00191FC4 push esi
        CallAt(c, 0x0011DB20, 0x00191FCA);  // 00191FC5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00191FCA add esp, 0x04
        if (c.eax != 0) goto loc_00191FDB;  // 00191FCF jnz 0x00191FDB
    }
    c.eax = R32(c.esp + 0xCu);  // 00191FD1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00191FD5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00191FD8 pop esi
    c.ecx = Pop(c);  // 00191FD9 pop ecx
    return Ret(c);  // 00191FDA ret
loc_00191FDB:
    Push(c, 0x7C52AC8Eu);  // 00191FDB push 0x7C52AC8E
    c.ecx = c.esp + 0x8u;  // 00191FE0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00191FE4 push ecx
    c.ecx = c.eax;  // 00191FE5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x00191FEC);  // 00191FE7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 00191FEC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 00191FEE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00191FF4 setnz dl
    c.ecx = c.esp + 0x4u;  // 00191FF7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 00191FFB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00192002);  // 00191FFD call 0x0011D640
    c.eax = c.esi;  // 00192002 mov eax, esi
    c.esi = Pop(c);  // 00192004 pop esi
    c.ecx = Pop(c);  // 00192005 pop ecx
    return Ret(c);  // 00192006 ret
}

// ScrField_InitString_00192010 (00192010)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_00192010(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00192010 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00192014 push eax
    CallAt(c, 0x0011DB20, 0x0019201A);  // 00192015 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0019201A add esp, 0x04
    if (c.eax == 0) {  // 0019201F jnz 0x00192026
        c.eax = 0x922E94u;  // 00192021 mov eax, 0x922E94
    }
    Push(c, 0xA3D681E3u);  // 00192026 push 0xA3D681E3
    c.ecx = c.eax;  // 0019202B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00192032);  // 0019202D call 0x00458DA0
    return Ret(c);  // 00192032 ret
}

// ScrField_IsStringSet_00192040 (00192040)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_00192040(X86Context& c) {
    Push(c, c.ecx);  // 00192040 push ecx
    Push(c, c.esi);  // 00192041 push esi
    c.esi = R32(c.esp + 0x10u);  // 00192042 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00192046 push esi
    CallAt(c, R32(0x922214u), 0x0019204D);  // 00192047 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019204D add esp, 0x04
    if (c.eax != 0) {  // 00192052 jz 0x00192061
        Push(c, c.esi);  // 00192054 push esi
        CallAt(c, 0x0011DB20, 0x0019205A);  // 00192055 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019205A add esp, 0x04
        if (c.eax != 0) goto loc_0019206B;  // 0019205F jnz 0x0019206B
    }
    c.eax = R32(c.esp + 0xCu);  // 00192061 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00192065 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00192068 pop esi
    c.ecx = Pop(c);  // 00192069 pop ecx
    return Ret(c);  // 0019206A ret
loc_0019206B:
    Push(c, 0xA3D681E3u);  // 0019206B push 0xA3D681E3
    c.ecx = c.esp + 0x8u;  // 00192070 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00192074 push ecx
    c.ecx = c.eax;  // 00192075 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0019207C);  // 00192077 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0019207C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0019207E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00192084 setnz dl
    c.ecx = c.esp + 0x4u;  // 00192087 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0019208B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00192092);  // 0019208D call 0x0011D640
    c.eax = c.esi;  // 00192092 mov eax, esi
    c.esi = Pop(c);  // 00192094 pop esi
    c.ecx = Pop(c);  // 00192095 pop ecx
    return Ret(c);  // 00192096 ret
}

// ScrField_InitInt_001920A0 (001920A0)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_001920A0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001920A0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001920A4 push esi
    Push(c, c.eax);  // 001920A5 push eax
    CallAt(c, 0x0011DB20, 0x001920AB);  // 001920A6 call 0x0011DB20
    c.esi = c.eax;  // 001920AB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001920AD add esp, 0x04
    if (c.esi == 0) {  // 001920B2 jnz 0x001920B9
        c.esi = 0x922E94u;  // 001920B4 mov esi, 0x922E94
    }
    Push(c, 0x77123D19u);  // 001920B9 push 0x77123D19
    c.ecx = c.esi;  // 001920BE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001920C5);  // 001920C0 call 0x0011DB70
    if (c.eax == 0) {  // 001920C7 jnz 0x001920DB
        c.eax = R32(0x922EC0u);  // 001920C9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001920CE push eax
        Push(c, 0x77123D19u);  // 001920CF push 0x77123D19
        c.ecx = c.esi;  // 001920D4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001920DB);  // 001920D6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001920DB pop esi
    return Ret(c);  // 001920DC ret
}

// ScrField_IsIntSet_001920E0 (001920E0)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_001920E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001920E0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001920E1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001920E5 push esi
    CallAt(c, R32(0x922214u), 0x001920EC);  // 001920E6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001920EC add esp, 0x04
    if (c.eax != 0) {  // 001920F1 jz 0x00192100
        Push(c, c.esi);  // 001920F3 push esi
        CallAt(c, 0x0011DB20, 0x001920F9);  // 001920F4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001920F9 add esp, 0x04
        if (c.eax != 0) goto loc_00192109;  // 001920FE jnz 0x00192109
    }
    c.eax = R32(c.esp + 0x8u);  // 00192100 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00192104 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00192107 pop esi
    return Ret(c);  // 00192108 ret
loc_00192109:
    Push(c, 0x77123D19u);  // 00192109 push 0x77123D19
    c.ecx = c.eax;  // 0019210E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00192115);  // 00192110 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00192117 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019211D jz 0x0019212E
        c.eax = R32(c.eax);  // 0019211F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00192123 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00192127 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019212A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019212C pop esi
        return Ret(c);  // 0019212D ret
    }
    c.eax = c.ecx;  // 0019212E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00192132 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00192136 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00192139 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019213B pop esi
    return Ret(c);  // 0019213C ret
}

// ScrField_InitInt_00192260 (00192260)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00192260(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00192260 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00192264 push esi
    Push(c, c.eax);  // 00192265 push eax
    CallAt(c, 0x0011DB20, 0x0019226B);  // 00192266 call 0x0011DB20
    c.esi = c.eax;  // 0019226B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019226D add esp, 0x04
    if (c.esi == 0) {  // 00192272 jnz 0x00192279
        c.esi = 0x922E94u;  // 00192274 mov esi, 0x922E94
    }
    Push(c, 0x99CB8902u);  // 00192279 push 0x99CB8902
    c.ecx = c.esi;  // 0019227E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00192285);  // 00192280 call 0x0011DB70
    if (c.eax == 0) {  // 00192287 jnz 0x0019229B
        c.eax = R32(0x922EC0u);  // 00192289 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019228E push eax
        Push(c, 0x99CB8902u);  // 0019228F push 0x99CB8902
        c.ecx = c.esi;  // 00192294 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019229B);  // 00192296 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019229B pop esi
    return Ret(c);  // 0019229C ret
}

// ScrField_IsIntSet_001922A0 (001922A0)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_001922A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001922A0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001922A1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001922A5 push esi
    CallAt(c, R32(0x922214u), 0x001922AC);  // 001922A6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001922AC add esp, 0x04
    if (c.eax != 0) {  // 001922B1 jz 0x001922C0
        Push(c, c.esi);  // 001922B3 push esi
        CallAt(c, 0x0011DB20, 0x001922B9);  // 001922B4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001922B9 add esp, 0x04
        if (c.eax != 0) goto loc_001922C9;  // 001922BE jnz 0x001922C9
    }
    c.eax = R32(c.esp + 0x8u);  // 001922C0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001922C4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001922C7 pop esi
    return Ret(c);  // 001922C8 ret
loc_001922C9:
    Push(c, 0x99CB8902u);  // 001922C9 push 0x99CB8902
    c.ecx = c.eax;  // 001922CE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001922D5);  // 001922D0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001922D7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001922DD jz 0x001922EE
        c.eax = R32(c.eax);  // 001922DF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 001922E3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001922E7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001922EA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001922EC pop esi
        return Ret(c);  // 001922ED ret
    }
    c.eax = c.ecx;  // 001922EE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001922F2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001922F6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001922F9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001922FB pop esi
    return Ret(c);  // 001922FC ret
}

// ScrField_InitInt_00192300 (00192300)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00192300(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00192300 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00192304 push esi
    Push(c, c.eax);  // 00192305 push eax
    CallAt(c, 0x0011DB20, 0x0019230B);  // 00192306 call 0x0011DB20
    c.esi = c.eax;  // 0019230B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019230D add esp, 0x04
    if (c.esi == 0) {  // 00192312 jnz 0x00192319
        c.esi = 0x922E94u;  // 00192314 mov esi, 0x922E94
    }
    Push(c, 0x2181000Bu);  // 00192319 push 0x2181000B
    c.ecx = c.esi;  // 0019231E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00192325);  // 00192320 call 0x0011DB70
    if (c.eax == 0) {  // 00192327 jnz 0x0019233B
        c.eax = R32(0x922EB4u);  // 00192329 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0019232E push eax
        Push(c, 0x2181000Bu);  // 0019232F push 0x2181000B
        c.ecx = c.esi;  // 00192334 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019233B);  // 00192336 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019233B pop esi
    return Ret(c);  // 0019233C ret
}

// ScrField_IsIntSet_00192340 (00192340)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00192340(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00192340 push esi
    c.esi = R32(c.esp + 0xCu);  // 00192341 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00192345 push esi
    CallAt(c, R32(0x922214u), 0x0019234C);  // 00192346 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019234C add esp, 0x04
    if (c.eax != 0) {  // 00192351 jz 0x00192360
        Push(c, c.esi);  // 00192353 push esi
        CallAt(c, 0x0011DB20, 0x00192359);  // 00192354 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00192359 add esp, 0x04
        if (c.eax != 0) goto loc_00192369;  // 0019235E jnz 0x00192369
    }
    c.eax = R32(c.esp + 0x8u);  // 00192360 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00192364 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00192367 pop esi
    return Ret(c);  // 00192368 ret
loc_00192369:
    Push(c, 0x2181000Bu);  // 00192369 push 0x2181000B
    c.ecx = c.eax;  // 0019236E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00192375);  // 00192370 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EB4u);  // 00192377 mov ecx, [0x00922EB4]
    if (ua != 0) {  // 0019237D jz 0x0019238E
        c.eax = R32(c.eax);  // 0019237F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00192383 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00192387 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019238A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019238C pop esi
        return Ret(c);  // 0019238D ret
    }
    c.eax = c.ecx;  // 0019238E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00192392 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00192396 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00192399 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019239B pop esi
    return Ret(c);  // 0019239C ret
}

// ScrField_InitFloat_001923A0 (001923A0)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat_001923A0(X86Context& c) {
    Push(c, c.ecx);  // 001923A0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 001923A1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 001923A5 push esi
    Push(c, c.eax);  // 001923A6 push eax
    CallAt(c, 0x0011DB20, 0x001923AC);  // 001923A7 call 0x0011DB20
    c.esi = c.eax;  // 001923AC mov esi, eax
    c.esp = c.esp + 0x4u;  // 001923AE add esp, 0x04
    if (c.esi == 0) {  // 001923B3 jnz 0x001923BA
        c.esi = 0x922E94u;  // 001923B5 mov esi, 0x922E94
    }
    Push(c, 0xB3845CC4u);  // 001923BA push 0xB3845CC4
    c.ecx = c.esi;  // 001923BF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001923C6);  // 001923C1 call 0x0011DB70
    if (c.eax == 0) {  // 001923C8 jnz 0x001923E9
        LoadSS(c, 0, R32(0x922EACu));  // 001923CA movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 001923D2 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 001923D8 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 001923DC push ecx
        Push(c, 0xB3845CC4u);  // 001923DD push 0xB3845CC4
        c.ecx = c.esi;  // 001923E2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001923E9);  // 001923E4 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001923E9 pop esi
    c.ecx = Pop(c);  // 001923EA pop ecx
    return Ret(c);  // 001923EB ret
}

// ScrField_IsFloatSet_001923F0 (001923F0)
// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet_001923F0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 001923F0 push ecx
    Push(c, c.esi);  // 001923F1 push esi
    c.esi = R32(c.esp + 0x10u);  // 001923F2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 001923F6 push esi
    CallAt(c, R32(0x922214u), 0x001923FD);  // 001923F7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001923FD add esp, 0x04
    if (c.eax != 0) {  // 00192402 jz 0x00192411
        Push(c, c.esi);  // 00192404 push esi
        CallAt(c, 0x0011DB20, 0x0019240A);  // 00192405 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019240A add esp, 0x04
        if (c.eax != 0) goto loc_0019241B;  // 0019240F jnz 0x0019241B
    }
    c.eax = R32(c.esp + 0xCu);  // 00192411 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00192415 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00192418 pop esi
    c.ecx = Pop(c);  // 00192419 pop ecx
    return Ret(c);  // 0019241A ret
loc_0019241B:
    Push(c, 0xB3845CC4u);  // 0019241B push 0xB3845CC4
    c.ecx = c.eax;  // 00192420 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00192427);  // 00192422 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 00192429 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 00192431 jz 0x00192437
        c.eax = R32(c.eax);  // 00192433 mov eax, [eax]
        goto loc_00192441;  // 00192435 jmp 0x00192441
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00192437 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 0019243D mov eax, [esp+0x04]
loc_00192441:
    W32(c.esp + 0x4u, c.eax);  // 00192441 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00192445 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0019244E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00192452 jnp 0x00192467
        c.eax = 0x1u;  // 00192454 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 0019245B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0019245F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00192462 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00192464 pop esi
        c.ecx = Pop(c);  // 00192465 pop ecx
        return Ret(c);  // 00192466 ret
    }
    c.eax = 0u;  // 00192467 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 0019246B mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0019246F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00192472 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00192474 pop esi
    c.ecx = Pop(c);  // 00192475 pop ecx
    return Ret(c);  // 00192476 ret
}

// ScrField_InitString_00192480 (00192480)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_00192480(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00192480 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00192484 push eax
    CallAt(c, 0x0011DB20, 0x0019248A);  // 00192485 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0019248A add esp, 0x04
    if (c.eax == 0) {  // 0019248F jnz 0x00192496
        c.eax = 0x922E94u;  // 00192491 mov eax, 0x922E94
    }
    Push(c, 0x8064B64Fu);  // 00192496 push 0x8064B64F
    c.ecx = c.eax;  // 0019249B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001924A2);  // 0019249D call 0x00458DA0
    return Ret(c);  // 001924A2 ret
}

// ScrField_IsStringSet_001924B0 (001924B0)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_001924B0(X86Context& c) {
    Push(c, c.ecx);  // 001924B0 push ecx
    Push(c, c.esi);  // 001924B1 push esi
    c.esi = R32(c.esp + 0x10u);  // 001924B2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 001924B6 push esi
    CallAt(c, R32(0x922214u), 0x001924BD);  // 001924B7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001924BD add esp, 0x04
    if (c.eax != 0) {  // 001924C2 jz 0x001924D1
        Push(c, c.esi);  // 001924C4 push esi
        CallAt(c, 0x0011DB20, 0x001924CA);  // 001924C5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001924CA add esp, 0x04
        if (c.eax != 0) goto loc_001924DB;  // 001924CF jnz 0x001924DB
    }
    c.eax = R32(c.esp + 0xCu);  // 001924D1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 001924D5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001924D8 pop esi
    c.ecx = Pop(c);  // 001924D9 pop ecx
    return Ret(c);  // 001924DA ret
loc_001924DB:
    Push(c, 0x8064B64Fu);  // 001924DB push 0x8064B64F
    c.ecx = c.esp + 0x8u;  // 001924E0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 001924E4 push ecx
    c.ecx = c.eax;  // 001924E5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x001924EC);  // 001924E7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 001924EC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 001924EE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 001924F4 setnz dl
    c.ecx = c.esp + 0x4u;  // 001924F7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 001924FB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00192502);  // 001924FD call 0x0011D640
    c.eax = c.esi;  // 00192502 mov eax, esi
    c.esi = Pop(c);  // 00192504 pop esi
    c.ecx = Pop(c);  // 00192505 pop ecx
    return Ret(c);  // 00192506 ret
}

// ScrField_InitInt_00192510 (00192510)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00192510(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00192510 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00192514 push esi
    Push(c, c.eax);  // 00192515 push eax
    CallAt(c, 0x0011DB20, 0x0019251B);  // 00192516 call 0x0011DB20
    c.esi = c.eax;  // 0019251B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019251D add esp, 0x04
    if (c.esi == 0) {  // 00192522 jnz 0x00192529
        c.esi = 0x922E94u;  // 00192524 mov esi, 0x922E94
    }
    Push(c, 0xEE367AFAu);  // 00192529 push 0xEE367AFA
    c.ecx = c.esi;  // 0019252E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00192535);  // 00192530 call 0x0011DB70
    if (c.eax == 0) {  // 00192537 jnz 0x0019254B
        c.eax = R32(0x922EC0u);  // 00192539 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019253E push eax
        Push(c, 0xEE367AFAu);  // 0019253F push 0xEE367AFA
        c.ecx = c.esi;  // 00192544 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019254B);  // 00192546 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019254B pop esi
    return Ret(c);  // 0019254C ret
}

// ScrField_IsIntSet_00192550 (00192550)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00192550(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00192550 push esi
    c.esi = R32(c.esp + 0xCu);  // 00192551 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00192555 push esi
    CallAt(c, R32(0x922214u), 0x0019255C);  // 00192556 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019255C add esp, 0x04
    if (c.eax != 0) {  // 00192561 jz 0x00192570
        Push(c, c.esi);  // 00192563 push esi
        CallAt(c, 0x0011DB20, 0x00192569);  // 00192564 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00192569 add esp, 0x04
        if (c.eax != 0) goto loc_00192579;  // 0019256E jnz 0x00192579
    }
    c.eax = R32(c.esp + 0x8u);  // 00192570 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00192574 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00192577 pop esi
    return Ret(c);  // 00192578 ret
loc_00192579:
    Push(c, 0xEE367AFAu);  // 00192579 push 0xEE367AFA
    c.ecx = c.eax;  // 0019257E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00192585);  // 00192580 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00192587 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019258D jz 0x0019259E
        c.eax = R32(c.eax);  // 0019258F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00192593 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00192597 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019259A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019259C pop esi
        return Ret(c);  // 0019259D ret
    }
    c.eax = c.ecx;  // 0019259E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001925A2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001925A6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001925A9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001925AB pop esi
    return Ret(c);  // 001925AC ret
}

// ScrField_InitString_001925B0 (001925B0)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_001925B0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001925B0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 001925B4 push eax
    CallAt(c, 0x0011DB20, 0x001925BA);  // 001925B5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001925BA add esp, 0x04
    if (c.eax == 0) {  // 001925BF jnz 0x001925C6
        c.eax = 0x922E94u;  // 001925C1 mov eax, 0x922E94
    }
    Push(c, 0xEC0B8919u);  // 001925C6 push 0xEC0B8919
    c.ecx = c.eax;  // 001925CB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001925D2);  // 001925CD call 0x00458DA0
    return Ret(c);  // 001925D2 ret
}

// ScrField_IsStringSet_001925E0 (001925E0)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_001925E0(X86Context& c) {
    Push(c, c.ecx);  // 001925E0 push ecx
    Push(c, c.esi);  // 001925E1 push esi
    c.esi = R32(c.esp + 0x10u);  // 001925E2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 001925E6 push esi
    CallAt(c, R32(0x922214u), 0x001925ED);  // 001925E7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001925ED add esp, 0x04
    if (c.eax != 0) {  // 001925F2 jz 0x00192601
        Push(c, c.esi);  // 001925F4 push esi
        CallAt(c, 0x0011DB20, 0x001925FA);  // 001925F5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001925FA add esp, 0x04
        if (c.eax != 0) goto loc_0019260B;  // 001925FF jnz 0x0019260B
    }
    c.eax = R32(c.esp + 0xCu);  // 00192601 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00192605 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00192608 pop esi
    c.ecx = Pop(c);  // 00192609 pop ecx
    return Ret(c);  // 0019260A ret
loc_0019260B:
    Push(c, 0xEC0B8919u);  // 0019260B push 0xEC0B8919
    c.ecx = c.esp + 0x8u;  // 00192610 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00192614 push ecx
    c.ecx = c.eax;  // 00192615 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0019261C);  // 00192617 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0019261C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0019261E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00192624 setnz dl
    c.ecx = c.esp + 0x4u;  // 00192627 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0019262B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00192632);  // 0019262D call 0x0011D640
    c.eax = c.esi;  // 00192632 mov eax, esi
    c.esi = Pop(c);  // 00192634 pop esi
    c.ecx = Pop(c);  // 00192635 pop ecx
    return Ret(c);  // 00192636 ret
}

// ScrField_InitInt_00192640 (00192640)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00192640(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00192640 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00192644 push esi
    Push(c, c.eax);  // 00192645 push eax
    CallAt(c, 0x0011DB20, 0x0019264B);  // 00192646 call 0x0011DB20
    c.esi = c.eax;  // 0019264B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019264D add esp, 0x04
    if (c.esi == 0) {  // 00192652 jnz 0x00192659
        c.esi = 0x922E94u;  // 00192654 mov esi, 0x922E94
    }
    Push(c, 0xA8CD6CB7u);  // 00192659 push 0xA8CD6CB7
    c.ecx = c.esi;  // 0019265E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00192665);  // 00192660 call 0x0011DB70
    if (c.eax == 0) {  // 00192667 jnz 0x0019267B
        c.eax = R32(0x922EC0u);  // 00192669 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019266E push eax
        Push(c, 0xA8CD6CB7u);  // 0019266F push 0xA8CD6CB7
        c.ecx = c.esi;  // 00192674 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019267B);  // 00192676 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019267B pop esi
    return Ret(c);  // 0019267C ret
}

// ScrField_IsIntSet_00192680 (00192680)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00192680(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00192680 push esi
    c.esi = R32(c.esp + 0xCu);  // 00192681 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00192685 push esi
    CallAt(c, R32(0x922214u), 0x0019268C);  // 00192686 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019268C add esp, 0x04
    if (c.eax != 0) {  // 00192691 jz 0x001926A0
        Push(c, c.esi);  // 00192693 push esi
        CallAt(c, 0x0011DB20, 0x00192699);  // 00192694 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00192699 add esp, 0x04
        if (c.eax != 0) goto loc_001926A9;  // 0019269E jnz 0x001926A9
    }
    c.eax = R32(c.esp + 0x8u);  // 001926A0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001926A4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001926A7 pop esi
    return Ret(c);  // 001926A8 ret
loc_001926A9:
    Push(c, 0xA8CD6CB7u);  // 001926A9 push 0xA8CD6CB7
    c.ecx = c.eax;  // 001926AE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001926B5);  // 001926B0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001926B7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001926BD jz 0x001926CE
        c.eax = R32(c.eax);  // 001926BF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 001926C3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001926C7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001926CA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001926CC pop esi
        return Ret(c);  // 001926CD ret
    }
    c.eax = c.ecx;  // 001926CE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001926D2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001926D6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001926D9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001926DB pop esi
    return Ret(c);  // 001926DC ret
}

// ScrField_InitString_001926E0 (001926E0)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_001926E0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001926E0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 001926E4 push eax
    CallAt(c, 0x0011DB20, 0x001926EA);  // 001926E5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001926EA add esp, 0x04
    if (c.eax == 0) {  // 001926EF jnz 0x001926F6
        c.eax = 0x922E94u;  // 001926F1 mov eax, 0x922E94
    }
    Push(c, 0x58489939u);  // 001926F6 push 0x58489939
    c.ecx = c.eax;  // 001926FB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00192702);  // 001926FD call 0x00458DA0
    return Ret(c);  // 00192702 ret
}

// ScrField_IsStringSet_00192710 (00192710)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_00192710(X86Context& c) {
    Push(c, c.ecx);  // 00192710 push ecx
    Push(c, c.esi);  // 00192711 push esi
    c.esi = R32(c.esp + 0x10u);  // 00192712 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00192716 push esi
    CallAt(c, R32(0x922214u), 0x0019271D);  // 00192717 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019271D add esp, 0x04
    if (c.eax != 0) {  // 00192722 jz 0x00192731
        Push(c, c.esi);  // 00192724 push esi
        CallAt(c, 0x0011DB20, 0x0019272A);  // 00192725 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019272A add esp, 0x04
        if (c.eax != 0) goto loc_0019273B;  // 0019272F jnz 0x0019273B
    }
    c.eax = R32(c.esp + 0xCu);  // 00192731 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00192735 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00192738 pop esi
    c.ecx = Pop(c);  // 00192739 pop ecx
    return Ret(c);  // 0019273A ret
loc_0019273B:
    Push(c, 0x58489939u);  // 0019273B push 0x58489939
    c.ecx = c.esp + 0x8u;  // 00192740 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00192744 push ecx
    c.ecx = c.eax;  // 00192745 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0019274C);  // 00192747 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0019274C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0019274E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00192754 setnz dl
    c.ecx = c.esp + 0x4u;  // 00192757 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0019275B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00192762);  // 0019275D call 0x0011D640
    c.eax = c.esi;  // 00192762 mov eax, esi
    c.esi = Pop(c);  // 00192764 pop esi
    c.ecx = Pop(c);  // 00192765 pop ecx
    return Ret(c);  // 00192766 ret
}

// ScrField_InitFloat_00192770 (00192770)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat_00192770(X86Context& c) {
    Push(c, c.ecx);  // 00192770 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00192771 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00192775 push esi
    Push(c, c.eax);  // 00192776 push eax
    CallAt(c, 0x0011DB20, 0x0019277C);  // 00192777 call 0x0011DB20
    c.esi = c.eax;  // 0019277C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019277E add esp, 0x04
    if (c.esi == 0) {  // 00192783 jnz 0x0019278A
        c.esi = 0x922E94u;  // 00192785 mov esi, 0x922E94
    }
    Push(c, 0x14264808u);  // 0019278A push 0x14264808
    c.ecx = c.esi;  // 0019278F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00192796);  // 00192791 call 0x0011DB70
    if (c.eax == 0) {  // 00192798 jnz 0x001927B9
        LoadSS(c, 0, R32(0x922EACu));  // 0019279A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 001927A2 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 001927A8 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 001927AC push ecx
        Push(c, 0x14264808u);  // 001927AD push 0x14264808
        c.ecx = c.esi;  // 001927B2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001927B9);  // 001927B4 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001927B9 pop esi
    c.ecx = Pop(c);  // 001927BA pop ecx
    return Ret(c);  // 001927BB ret
}

// ScrField_IsFloatSet_001927C0 (001927C0)
// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet_001927C0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 001927C0 push ecx
    Push(c, c.esi);  // 001927C1 push esi
    c.esi = R32(c.esp + 0x10u);  // 001927C2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 001927C6 push esi
    CallAt(c, R32(0x922214u), 0x001927CD);  // 001927C7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001927CD add esp, 0x04
    if (c.eax != 0) {  // 001927D2 jz 0x001927E1
        Push(c, c.esi);  // 001927D4 push esi
        CallAt(c, 0x0011DB20, 0x001927DA);  // 001927D5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001927DA add esp, 0x04
        if (c.eax != 0) goto loc_001927EB;  // 001927DF jnz 0x001927EB
    }
    c.eax = R32(c.esp + 0xCu);  // 001927E1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 001927E5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001927E8 pop esi
    c.ecx = Pop(c);  // 001927E9 pop ecx
    return Ret(c);  // 001927EA ret
loc_001927EB:
    Push(c, 0x14264808u);  // 001927EB push 0x14264808
    c.ecx = c.eax;  // 001927F0 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001927F7);  // 001927F2 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 001927F9 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 00192801 jz 0x00192807
        c.eax = R32(c.eax);  // 00192803 mov eax, [eax]
        goto loc_00192811;  // 00192805 jmp 0x00192811
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00192807 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 0019280D mov eax, [esp+0x04]
loc_00192811:
    W32(c.esp + 0x4u, c.eax);  // 00192811 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00192815 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0019281E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00192822 jnp 0x00192837
        c.eax = 0x1u;  // 00192824 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 0019282B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0019282F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00192832 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00192834 pop esi
        c.ecx = Pop(c);  // 00192835 pop ecx
        return Ret(c);  // 00192836 ret
    }
    c.eax = 0u;  // 00192837 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 0019283B mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0019283F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00192842 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00192844 pop esi
    c.ecx = Pop(c);  // 00192845 pop ecx
    return Ret(c);  // 00192846 ret
}

// ScrField_InitFloat_00192850 (00192850)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat_00192850(X86Context& c) {
    Push(c, c.ecx);  // 00192850 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00192851 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00192855 push esi
    Push(c, c.eax);  // 00192856 push eax
    CallAt(c, 0x0011DB20, 0x0019285C);  // 00192857 call 0x0011DB20
    c.esi = c.eax;  // 0019285C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019285E add esp, 0x04
    if (c.esi == 0) {  // 00192863 jnz 0x0019286A
        c.esi = 0x922E94u;  // 00192865 mov esi, 0x922E94
    }
    Push(c, 0x70009E5u);  // 0019286A push 0x70009E5
    c.ecx = c.esi;  // 0019286F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00192876);  // 00192871 call 0x0011DB70
    if (c.eax == 0) {  // 00192878 jnz 0x00192899
        LoadSS(c, 0, R32(0x922EACu));  // 0019287A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00192882 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00192888 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0019288C push ecx
        Push(c, 0x70009E5u);  // 0019288D push 0x70009E5
        c.ecx = c.esi;  // 00192892 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00192899);  // 00192894 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00192899 pop esi
    c.ecx = Pop(c);  // 0019289A pop ecx
    return Ret(c);  // 0019289B ret
}

// ScrField_IsFloatSet_001928A0 (001928A0)
// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet_001928A0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 001928A0 push ecx
    Push(c, c.esi);  // 001928A1 push esi
    c.esi = R32(c.esp + 0x10u);  // 001928A2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 001928A6 push esi
    CallAt(c, R32(0x922214u), 0x001928AD);  // 001928A7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001928AD add esp, 0x04
    if (c.eax != 0) {  // 001928B2 jz 0x001928C1
        Push(c, c.esi);  // 001928B4 push esi
        CallAt(c, 0x0011DB20, 0x001928BA);  // 001928B5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001928BA add esp, 0x04
        if (c.eax != 0) goto loc_001928CB;  // 001928BF jnz 0x001928CB
    }
    c.eax = R32(c.esp + 0xCu);  // 001928C1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 001928C5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001928C8 pop esi
    c.ecx = Pop(c);  // 001928C9 pop ecx
    return Ret(c);  // 001928CA ret
loc_001928CB:
    Push(c, 0x70009E5u);  // 001928CB push 0x70009E5
    c.ecx = c.eax;  // 001928D0 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001928D7);  // 001928D2 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 001928D9 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 001928E1 jz 0x001928E7
        c.eax = R32(c.eax);  // 001928E3 mov eax, [eax]
        goto loc_001928F1;  // 001928E5 jmp 0x001928F1
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 001928E7 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 001928ED mov eax, [esp+0x04]
loc_001928F1:
    W32(c.esp + 0x4u, c.eax);  // 001928F1 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 001928F5 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001928FE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00192902 jnp 0x00192917
        c.eax = 0x1u;  // 00192904 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 0019290B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0019290F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00192912 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00192914 pop esi
        c.ecx = Pop(c);  // 00192915 pop ecx
        return Ret(c);  // 00192916 ret
    }
    c.eax = 0u;  // 00192917 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 0019291B mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0019291F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00192922 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00192924 pop esi
    c.ecx = Pop(c);  // 00192925 pop ecx
    return Ret(c);  // 00192926 ret
}

// ScrField_InitInt_00192930 (00192930)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00192930(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00192930 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00192934 push esi
    Push(c, c.eax);  // 00192935 push eax
    CallAt(c, 0x0011DB20, 0x0019293B);  // 00192936 call 0x0011DB20
    c.esi = c.eax;  // 0019293B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019293D add esp, 0x04
    if (c.esi == 0) {  // 00192942 jnz 0x00192949
        c.esi = 0x922E94u;  // 00192944 mov esi, 0x922E94
    }
    Push(c, 0xE625B35u);  // 00192949 push 0xE625B35
    c.ecx = c.esi;  // 0019294E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00192955);  // 00192950 call 0x0011DB70
    if (c.eax == 0) {  // 00192957 jnz 0x0019296B
        c.eax = R32(0x922EC0u);  // 00192959 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019295E push eax
        Push(c, 0xE625B35u);  // 0019295F push 0xE625B35
        c.ecx = c.esi;  // 00192964 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019296B);  // 00192966 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019296B pop esi
    return Ret(c);  // 0019296C ret
}

// ScrField_IsIntSet_00192970 (00192970)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00192970(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00192970 push esi
    c.esi = R32(c.esp + 0xCu);  // 00192971 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00192975 push esi
    CallAt(c, R32(0x922214u), 0x0019297C);  // 00192976 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019297C add esp, 0x04
    if (c.eax != 0) {  // 00192981 jz 0x00192990
        Push(c, c.esi);  // 00192983 push esi
        CallAt(c, 0x0011DB20, 0x00192989);  // 00192984 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00192989 add esp, 0x04
        if (c.eax != 0) goto loc_00192999;  // 0019298E jnz 0x00192999
    }
    c.eax = R32(c.esp + 0x8u);  // 00192990 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00192994 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00192997 pop esi
    return Ret(c);  // 00192998 ret
loc_00192999:
    Push(c, 0xE625B35u);  // 00192999 push 0xE625B35
    c.ecx = c.eax;  // 0019299E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001929A5);  // 001929A0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001929A7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001929AD jz 0x001929BE
        c.eax = R32(c.eax);  // 001929AF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 001929B3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001929B7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001929BA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001929BC pop esi
        return Ret(c);  // 001929BD ret
    }
    c.eax = c.ecx;  // 001929BE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001929C2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001929C6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001929C9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001929CB pop esi
    return Ret(c);  // 001929CC ret
}

// ScrField_InitByte (001929D0)
// ScrField_InitByte (ent): the same with the undefined byte (0x922ed0), stored into the low byte of a stack slot (the
// pushed ecx) and passed as that whole word
void ScrField_InitByte(X86Context& c) {
    Push(c, c.ecx);  // 001929D0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 001929D1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 001929D5 push esi
    Push(c, c.eax);  // 001929D6 push eax
    CallAt(c, 0x0011DB20, 0x001929DC);  // 001929D7 call 0x0011DB20
    c.esi = c.eax;  // 001929DC mov esi, eax
    c.esp = c.esp + 0x4u;  // 001929DE add esp, 0x04
    if (c.esi == 0) {  // 001929E3 jnz 0x001929EA
        c.esi = 0x922E94u;  // 001929E5 mov esi, 0x922E94
    }
    Push(c, 0xED6F4CCCu);  // 001929EA push 0xED6F4CCC
    c.ecx = c.esi;  // 001929EF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001929F6);  // 001929F1 call 0x0011DB70
    if (c.eax == 0) {  // 001929F8 jnz 0x00192A15
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 001929FA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00192A00 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00192A04 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00192A08 push edx
        Push(c, 0xED6F4CCCu);  // 00192A09 push 0xED6F4CCC
        c.ecx = c.esi;  // 00192A0E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00192A15);  // 00192A10 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00192A15 pop esi
    c.ecx = Pop(c);  // 00192A16 pop ecx
    return Ret(c);  // 00192A17 ret
}

// ScrField_InitInt_00192A80 (00192A80)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00192A80(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00192A80 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00192A84 push esi
    Push(c, c.eax);  // 00192A85 push eax
    CallAt(c, 0x0011DB20, 0x00192A8B);  // 00192A86 call 0x0011DB20
    c.esi = c.eax;  // 00192A8B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00192A8D add esp, 0x04
    if (c.esi == 0) {  // 00192A92 jnz 0x00192A99
        c.esi = 0x922E94u;  // 00192A94 mov esi, 0x922E94
    }
    Push(c, 0xABC1DF0Au);  // 00192A99 push 0xABC1DF0A
    c.ecx = c.esi;  // 00192A9E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00192AA5);  // 00192AA0 call 0x0011DB70
    if (c.eax == 0) {  // 00192AA7 jnz 0x00192ABB
        c.eax = R32(0x922EC0u);  // 00192AA9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00192AAE push eax
        Push(c, 0xABC1DF0Au);  // 00192AAF push 0xABC1DF0A
        c.ecx = c.esi;  // 00192AB4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00192ABB);  // 00192AB6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00192ABB pop esi
    return Ret(c);  // 00192ABC ret
}

// ScrField_IsIntSet_00192AC0 (00192AC0)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00192AC0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00192AC0 push esi
    c.esi = R32(c.esp + 0xCu);  // 00192AC1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00192AC5 push esi
    CallAt(c, R32(0x922214u), 0x00192ACC);  // 00192AC6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00192ACC add esp, 0x04
    if (c.eax != 0) {  // 00192AD1 jz 0x00192AE0
        Push(c, c.esi);  // 00192AD3 push esi
        CallAt(c, 0x0011DB20, 0x00192AD9);  // 00192AD4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00192AD9 add esp, 0x04
        if (c.eax != 0) goto loc_00192AE9;  // 00192ADE jnz 0x00192AE9
    }
    c.eax = R32(c.esp + 0x8u);  // 00192AE0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00192AE4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00192AE7 pop esi
    return Ret(c);  // 00192AE8 ret
loc_00192AE9:
    Push(c, 0xABC1DF0Au);  // 00192AE9 push 0xABC1DF0A
    c.ecx = c.eax;  // 00192AEE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00192AF5);  // 00192AF0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00192AF7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00192AFD jz 0x00192B0E
        c.eax = R32(c.eax);  // 00192AFF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00192B03 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00192B07 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00192B0A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00192B0C pop esi
        return Ret(c);  // 00192B0D ret
    }
    c.eax = c.ecx;  // 00192B0E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00192B12 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00192B16 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00192B19 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00192B1B pop esi
    return Ret(c);  // 00192B1C ret
}

// ScrField_InitString_00192B20 (00192B20)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_00192B20(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00192B20 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00192B24 push eax
    CallAt(c, 0x0011DB20, 0x00192B2A);  // 00192B25 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00192B2A add esp, 0x04
    if (c.eax == 0) {  // 00192B2F jnz 0x00192B36
        c.eax = 0x922E94u;  // 00192B31 mov eax, 0x922E94
    }
    Push(c, 0x83048760u);  // 00192B36 push 0x83048760
    c.ecx = c.eax;  // 00192B3B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00192B42);  // 00192B3D call 0x00458DA0
    return Ret(c);  // 00192B42 ret
}

// ScrField_IsStringSet_00192B50 (00192B50)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_00192B50(X86Context& c) {
    Push(c, c.ecx);  // 00192B50 push ecx
    Push(c, c.esi);  // 00192B51 push esi
    c.esi = R32(c.esp + 0x10u);  // 00192B52 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00192B56 push esi
    CallAt(c, R32(0x922214u), 0x00192B5D);  // 00192B57 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00192B5D add esp, 0x04
    if (c.eax != 0) {  // 00192B62 jz 0x00192B71
        Push(c, c.esi);  // 00192B64 push esi
        CallAt(c, 0x0011DB20, 0x00192B6A);  // 00192B65 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00192B6A add esp, 0x04
        if (c.eax != 0) goto loc_00192B7B;  // 00192B6F jnz 0x00192B7B
    }
    c.eax = R32(c.esp + 0xCu);  // 00192B71 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00192B75 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00192B78 pop esi
    c.ecx = Pop(c);  // 00192B79 pop ecx
    return Ret(c);  // 00192B7A ret
loc_00192B7B:
    Push(c, 0x83048760u);  // 00192B7B push 0x83048760
    c.ecx = c.esp + 0x8u;  // 00192B80 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00192B84 push ecx
    c.ecx = c.eax;  // 00192B85 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x00192B8C);  // 00192B87 call 0x0052BD10
    c.ecx = R32(c.eax);  // 00192B8C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 00192B8E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00192B94 setnz dl
    c.ecx = c.esp + 0x4u;  // 00192B97 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 00192B9B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00192BA2);  // 00192B9D call 0x0011D640
    c.eax = c.esi;  // 00192BA2 mov eax, esi
    c.esi = Pop(c);  // 00192BA4 pop esi
    c.ecx = Pop(c);  // 00192BA5 pop ecx
    return Ret(c);  // 00192BA6 ret
}

// ScrField_InitInt_00192BB0 (00192BB0)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00192BB0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00192BB0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00192BB4 push esi
    Push(c, c.eax);  // 00192BB5 push eax
    CallAt(c, 0x0011DB20, 0x00192BBB);  // 00192BB6 call 0x0011DB20
    c.esi = c.eax;  // 00192BBB mov esi, eax
    c.esp = c.esp + 0x4u;  // 00192BBD add esp, 0x04
    if (c.esi == 0) {  // 00192BC2 jnz 0x00192BC9
        c.esi = 0x922E94u;  // 00192BC4 mov esi, 0x922E94
    }
    Push(c, 0x4B1FAFE5u);  // 00192BC9 push 0x4B1FAFE5
    c.ecx = c.esi;  // 00192BCE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00192BD5);  // 00192BD0 call 0x0011DB70
    if (c.eax == 0) {  // 00192BD7 jnz 0x00192BEB
        c.eax = R32(0x922EC0u);  // 00192BD9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00192BDE push eax
        Push(c, 0x4B1FAFE5u);  // 00192BDF push 0x4B1FAFE5
        c.ecx = c.esi;  // 00192BE4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00192BEB);  // 00192BE6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00192BEB pop esi
    return Ret(c);  // 00192BEC ret
}

// ScrField_IsIntSet_00192BF0 (00192BF0)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00192BF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00192BF0 push esi
    c.esi = R32(c.esp + 0xCu);  // 00192BF1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00192BF5 push esi
    CallAt(c, R32(0x922214u), 0x00192BFC);  // 00192BF6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00192BFC add esp, 0x04
    if (c.eax != 0) {  // 00192C01 jz 0x00192C10
        Push(c, c.esi);  // 00192C03 push esi
        CallAt(c, 0x0011DB20, 0x00192C09);  // 00192C04 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00192C09 add esp, 0x04
        if (c.eax != 0) goto loc_00192C19;  // 00192C0E jnz 0x00192C19
    }
    c.eax = R32(c.esp + 0x8u);  // 00192C10 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00192C14 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00192C17 pop esi
    return Ret(c);  // 00192C18 ret
loc_00192C19:
    Push(c, 0x4B1FAFE5u);  // 00192C19 push 0x4B1FAFE5
    c.ecx = c.eax;  // 00192C1E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00192C25);  // 00192C20 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00192C27 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00192C2D jz 0x00192C3E
        c.eax = R32(c.eax);  // 00192C2F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00192C33 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00192C37 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00192C3A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00192C3C pop esi
        return Ret(c);  // 00192C3D ret
    }
    c.eax = c.ecx;  // 00192C3E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00192C42 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00192C46 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00192C49 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00192C4B pop esi
    return Ret(c);  // 00192C4C ret
}

// ScrField_InitInt_00192C50 (00192C50)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00192C50(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00192C50 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00192C54 push esi
    Push(c, c.eax);  // 00192C55 push eax
    CallAt(c, 0x0011DB20, 0x00192C5B);  // 00192C56 call 0x0011DB20
    c.esi = c.eax;  // 00192C5B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00192C5D add esp, 0x04
    if (c.esi == 0) {  // 00192C62 jnz 0x00192C69
        c.esi = 0x922E94u;  // 00192C64 mov esi, 0x922E94
    }
    Push(c, 0xBE5F9A9Fu);  // 00192C69 push 0xBE5F9A9F
    c.ecx = c.esi;  // 00192C6E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00192C75);  // 00192C70 call 0x0011DB70
    if (c.eax == 0) {  // 00192C77 jnz 0x00192C8B
        c.eax = R32(0x922EC0u);  // 00192C79 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00192C7E push eax
        Push(c, 0xBE5F9A9Fu);  // 00192C7F push 0xBE5F9A9F
        c.ecx = c.esi;  // 00192C84 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00192C8B);  // 00192C86 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00192C8B pop esi
    return Ret(c);  // 00192C8C ret
}

// ScrField_IsIntSet_00192C90 (00192C90)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00192C90(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00192C90 push esi
    c.esi = R32(c.esp + 0xCu);  // 00192C91 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00192C95 push esi
    CallAt(c, R32(0x922214u), 0x00192C9C);  // 00192C96 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00192C9C add esp, 0x04
    if (c.eax != 0) {  // 00192CA1 jz 0x00192CB0
        Push(c, c.esi);  // 00192CA3 push esi
        CallAt(c, 0x0011DB20, 0x00192CA9);  // 00192CA4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00192CA9 add esp, 0x04
        if (c.eax != 0) goto loc_00192CB9;  // 00192CAE jnz 0x00192CB9
    }
    c.eax = R32(c.esp + 0x8u);  // 00192CB0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00192CB4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00192CB7 pop esi
    return Ret(c);  // 00192CB8 ret
loc_00192CB9:
    Push(c, 0xBE5F9A9Fu);  // 00192CB9 push 0xBE5F9A9F
    c.ecx = c.eax;  // 00192CBE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00192CC5);  // 00192CC0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00192CC7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00192CCD jz 0x00192CDE
        c.eax = R32(c.eax);  // 00192CCF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00192CD3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00192CD7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00192CDA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00192CDC pop esi
        return Ret(c);  // 00192CDD ret
    }
    c.eax = c.ecx;  // 00192CDE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00192CE2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00192CE6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00192CE9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00192CEB pop esi
    return Ret(c);  // 00192CEC ret
}

// ScrField_InitInt_00192CF0 (00192CF0)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00192CF0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00192CF0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00192CF4 push esi
    Push(c, c.eax);  // 00192CF5 push eax
    CallAt(c, 0x0011DB20, 0x00192CFB);  // 00192CF6 call 0x0011DB20
    c.esi = c.eax;  // 00192CFB mov esi, eax
    c.esp = c.esp + 0x4u;  // 00192CFD add esp, 0x04
    if (c.esi == 0) {  // 00192D02 jnz 0x00192D09
        c.esi = 0x922E94u;  // 00192D04 mov esi, 0x922E94
    }
    Push(c, 0xE223AAD3u);  // 00192D09 push 0xE223AAD3
    c.ecx = c.esi;  // 00192D0E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00192D15);  // 00192D10 call 0x0011DB70
    if (c.eax == 0) {  // 00192D17 jnz 0x00192D2B
        c.eax = R32(0x922EC0u);  // 00192D19 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00192D1E push eax
        Push(c, 0xE223AAD3u);  // 00192D1F push 0xE223AAD3
        c.ecx = c.esi;  // 00192D24 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00192D2B);  // 00192D26 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00192D2B pop esi
    return Ret(c);  // 00192D2C ret
}

// ScrField_IsIntSet_00192D30 (00192D30)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00192D30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00192D30 push esi
    c.esi = R32(c.esp + 0xCu);  // 00192D31 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00192D35 push esi
    CallAt(c, R32(0x922214u), 0x00192D3C);  // 00192D36 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00192D3C add esp, 0x04
    if (c.eax != 0) {  // 00192D41 jz 0x00192D50
        Push(c, c.esi);  // 00192D43 push esi
        CallAt(c, 0x0011DB20, 0x00192D49);  // 00192D44 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00192D49 add esp, 0x04
        if (c.eax != 0) goto loc_00192D59;  // 00192D4E jnz 0x00192D59
    }
    c.eax = R32(c.esp + 0x8u);  // 00192D50 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00192D54 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00192D57 pop esi
    return Ret(c);  // 00192D58 ret
loc_00192D59:
    Push(c, 0xE223AAD3u);  // 00192D59 push 0xE223AAD3
    c.ecx = c.eax;  // 00192D5E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00192D65);  // 00192D60 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00192D67 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00192D6D jz 0x00192D7E
        c.eax = R32(c.eax);  // 00192D6F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00192D73 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00192D77 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00192D7A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00192D7C pop esi
        return Ret(c);  // 00192D7D ret
    }
    c.eax = c.ecx;  // 00192D7E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00192D82 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00192D86 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00192D89 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00192D8B pop esi
    return Ret(c);  // 00192D8C ret
}

// ScrField_InitString_00192D90 (00192D90)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_00192D90(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00192D90 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00192D94 push eax
    CallAt(c, 0x0011DB20, 0x00192D9A);  // 00192D95 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00192D9A add esp, 0x04
    if (c.eax == 0) {  // 00192D9F jnz 0x00192DA6
        c.eax = 0x922E94u;  // 00192DA1 mov eax, 0x922E94
    }
    Push(c, 0x9E8B61C4u);  // 00192DA6 push 0x9E8B61C4
    c.ecx = c.eax;  // 00192DAB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00192DB2);  // 00192DAD call 0x00458DA0
    return Ret(c);  // 00192DB2 ret
}

// ScrField_IsFloatSet_00196830 (00196830)
// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet_00196830(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00196830 push ecx
    Push(c, c.esi);  // 00196831 push esi
    c.esi = R32(c.esp + 0x10u);  // 00196832 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00196836 push esi
    CallAt(c, R32(0x922214u), 0x0019683D);  // 00196837 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019683D add esp, 0x04
    if (c.eax != 0) {  // 00196842 jz 0x00196851
        Push(c, c.esi);  // 00196844 push esi
        CallAt(c, 0x0011DB20, 0x0019684A);  // 00196845 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019684A add esp, 0x04
        if (c.eax != 0) goto loc_0019685B;  // 0019684F jnz 0x0019685B
    }
    c.eax = R32(c.esp + 0xCu);  // 00196851 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00196855 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00196858 pop esi
    c.ecx = Pop(c);  // 00196859 pop ecx
    return Ret(c);  // 0019685A ret
loc_0019685B:
    Push(c, 0x66DB43F0u);  // 0019685B push 0x66DB43F0
    c.ecx = c.eax;  // 00196860 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00196867);  // 00196862 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 00196869 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 00196871 jz 0x00196877
        c.eax = R32(c.eax);  // 00196873 mov eax, [eax]
        goto loc_00196881;  // 00196875 jmp 0x00196881
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00196877 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 0019687D mov eax, [esp+0x04]
loc_00196881:
    W32(c.esp + 0x4u, c.eax);  // 00196881 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00196885 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0019688E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00196892 jnp 0x001968A7
        c.eax = 0x1u;  // 00196894 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 0019689B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0019689F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001968A2 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001968A4 pop esi
        c.ecx = Pop(c);  // 001968A5 pop ecx
        return Ret(c);  // 001968A6 ret
    }
    c.eax = 0u;  // 001968A7 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 001968AB mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001968AF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001968B2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001968B4 pop esi
    c.ecx = Pop(c);  // 001968B5 pop ecx
    return Ret(c);  // 001968B6 ret
}

// ScrField_InitInt_001968C0 (001968C0)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_001968C0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001968C0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001968C4 push esi
    Push(c, c.eax);  // 001968C5 push eax
    CallAt(c, 0x0011DB20, 0x001968CB);  // 001968C6 call 0x0011DB20
    c.esi = c.eax;  // 001968CB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001968CD add esp, 0x04
    if (c.esi == 0) {  // 001968D2 jnz 0x001968D9
        c.esi = 0x922E94u;  // 001968D4 mov esi, 0x922E94
    }
    Push(c, 0x2F1DFC6u);  // 001968D9 push 0x2F1DFC6
    c.ecx = c.esi;  // 001968DE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001968E5);  // 001968E0 call 0x0011DB70
    if (c.eax == 0) {  // 001968E7 jnz 0x001968FB
        c.eax = R32(0x922EC0u);  // 001968E9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001968EE push eax
        Push(c, 0x2F1DFC6u);  // 001968EF push 0x2F1DFC6
        c.ecx = c.esi;  // 001968F4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001968FB);  // 001968F6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001968FB pop esi
    return Ret(c);  // 001968FC ret
}

// ScrField_IsIntSet_00196900 (00196900)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00196900(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00196900 push esi
    c.esi = R32(c.esp + 0xCu);  // 00196901 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00196905 push esi
    CallAt(c, R32(0x922214u), 0x0019690C);  // 00196906 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019690C add esp, 0x04
    if (c.eax != 0) {  // 00196911 jz 0x00196920
        Push(c, c.esi);  // 00196913 push esi
        CallAt(c, 0x0011DB20, 0x00196919);  // 00196914 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00196919 add esp, 0x04
        if (c.eax != 0) goto loc_00196929;  // 0019691E jnz 0x00196929
    }
    c.eax = R32(c.esp + 0x8u);  // 00196920 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00196924 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00196927 pop esi
    return Ret(c);  // 00196928 ret
loc_00196929:
    Push(c, 0x2F1DFC6u);  // 00196929 push 0x2F1DFC6
    c.ecx = c.eax;  // 0019692E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00196935);  // 00196930 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00196937 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019693D jz 0x0019694E
        c.eax = R32(c.eax);  // 0019693F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00196943 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00196947 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019694A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019694C pop esi
        return Ret(c);  // 0019694D ret
    }
    c.eax = c.ecx;  // 0019694E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00196952 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00196956 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00196959 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019695B pop esi
    return Ret(c);  // 0019695C ret
}

// ScrField_InitFloat_00196960 (00196960)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat_00196960(X86Context& c) {
    Push(c, c.ecx);  // 00196960 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00196961 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00196965 push esi
    Push(c, c.eax);  // 00196966 push eax
    CallAt(c, 0x0011DB20, 0x0019696C);  // 00196967 call 0x0011DB20
    c.esi = c.eax;  // 0019696C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019696E add esp, 0x04
    if (c.esi == 0) {  // 00196973 jnz 0x0019697A
        c.esi = 0x922E94u;  // 00196975 mov esi, 0x922E94
    }
    Push(c, 0xE223C6AAu);  // 0019697A push 0xE223C6AA
    c.ecx = c.esi;  // 0019697F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00196986);  // 00196981 call 0x0011DB70
    if (c.eax == 0) {  // 00196988 jnz 0x001969A9
        LoadSS(c, 0, R32(0x922EACu));  // 0019698A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00196992 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00196998 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0019699C push ecx
        Push(c, 0xE223C6AAu);  // 0019699D push 0xE223C6AA
        c.ecx = c.esi;  // 001969A2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001969A9);  // 001969A4 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001969A9 pop esi
    c.ecx = Pop(c);  // 001969AA pop ecx
    return Ret(c);  // 001969AB ret
}

// ScrField_IsFloatSet_001969B0 (001969B0)
// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet_001969B0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 001969B0 push ecx
    Push(c, c.esi);  // 001969B1 push esi
    c.esi = R32(c.esp + 0x10u);  // 001969B2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 001969B6 push esi
    CallAt(c, R32(0x922214u), 0x001969BD);  // 001969B7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001969BD add esp, 0x04
    if (c.eax != 0) {  // 001969C2 jz 0x001969D1
        Push(c, c.esi);  // 001969C4 push esi
        CallAt(c, 0x0011DB20, 0x001969CA);  // 001969C5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001969CA add esp, 0x04
        if (c.eax != 0) goto loc_001969DB;  // 001969CF jnz 0x001969DB
    }
    c.eax = R32(c.esp + 0xCu);  // 001969D1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 001969D5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001969D8 pop esi
    c.ecx = Pop(c);  // 001969D9 pop ecx
    return Ret(c);  // 001969DA ret
loc_001969DB:
    Push(c, 0xE223C6AAu);  // 001969DB push 0xE223C6AA
    c.ecx = c.eax;  // 001969E0 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001969E7);  // 001969E2 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 001969E9 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 001969F1 jz 0x001969F7
        c.eax = R32(c.eax);  // 001969F3 mov eax, [eax]
        goto loc_00196A01;  // 001969F5 jmp 0x00196A01
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 001969F7 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 001969FD mov eax, [esp+0x04]
loc_00196A01:
    W32(c.esp + 0x4u, c.eax);  // 00196A01 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00196A05 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00196A0E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00196A12 jnp 0x00196A27
        c.eax = 0x1u;  // 00196A14 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 00196A1B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00196A1F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00196A22 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00196A24 pop esi
        c.ecx = Pop(c);  // 00196A25 pop ecx
        return Ret(c);  // 00196A26 ret
    }
    c.eax = 0u;  // 00196A27 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 00196A2B mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00196A2F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00196A32 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00196A34 pop esi
    c.ecx = Pop(c);  // 00196A35 pop ecx
    return Ret(c);  // 00196A36 ret
}

// ScrField_InitFloat_00196A40 (00196A40)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat_00196A40(X86Context& c) {
    Push(c, c.ecx);  // 00196A40 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00196A41 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00196A45 push esi
    Push(c, c.eax);  // 00196A46 push eax
    CallAt(c, 0x0011DB20, 0x00196A4C);  // 00196A47 call 0x0011DB20
    c.esi = c.eax;  // 00196A4C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00196A4E add esp, 0x04
    if (c.esi == 0) {  // 00196A53 jnz 0x00196A5A
        c.esi = 0x922E94u;  // 00196A55 mov esi, 0x922E94
    }
    Push(c, 0x9A44DF1Eu);  // 00196A5A push 0x9A44DF1E
    c.ecx = c.esi;  // 00196A5F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00196A66);  // 00196A61 call 0x0011DB70
    if (c.eax == 0) {  // 00196A68 jnz 0x00196A89
        LoadSS(c, 0, R32(0x922EACu));  // 00196A6A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00196A72 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00196A78 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 00196A7C push ecx
        Push(c, 0x9A44DF1Eu);  // 00196A7D push 0x9A44DF1E
        c.ecx = c.esi;  // 00196A82 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00196A89);  // 00196A84 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00196A89 pop esi
    c.ecx = Pop(c);  // 00196A8A pop ecx
    return Ret(c);  // 00196A8B ret
}

// ScrField_IsFloatSet_00196A90 (00196A90)
// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet_00196A90(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00196A90 push ecx
    Push(c, c.esi);  // 00196A91 push esi
    c.esi = R32(c.esp + 0x10u);  // 00196A92 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00196A96 push esi
    CallAt(c, R32(0x922214u), 0x00196A9D);  // 00196A97 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00196A9D add esp, 0x04
    if (c.eax != 0) {  // 00196AA2 jz 0x00196AB1
        Push(c, c.esi);  // 00196AA4 push esi
        CallAt(c, 0x0011DB20, 0x00196AAA);  // 00196AA5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00196AAA add esp, 0x04
        if (c.eax != 0) goto loc_00196ABB;  // 00196AAF jnz 0x00196ABB
    }
    c.eax = R32(c.esp + 0xCu);  // 00196AB1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00196AB5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00196AB8 pop esi
    c.ecx = Pop(c);  // 00196AB9 pop ecx
    return Ret(c);  // 00196ABA ret
loc_00196ABB:
    Push(c, 0x9A44DF1Eu);  // 00196ABB push 0x9A44DF1E
    c.ecx = c.eax;  // 00196AC0 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00196AC7);  // 00196AC2 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 00196AC9 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 00196AD1 jz 0x00196AD7
        c.eax = R32(c.eax);  // 00196AD3 mov eax, [eax]
        goto loc_00196AE1;  // 00196AD5 jmp 0x00196AE1
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00196AD7 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 00196ADD mov eax, [esp+0x04]
loc_00196AE1:
    W32(c.esp + 0x4u, c.eax);  // 00196AE1 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00196AE5 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00196AEE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00196AF2 jnp 0x00196B07
        c.eax = 0x1u;  // 00196AF4 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 00196AFB mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00196AFF setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00196B02 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00196B04 pop esi
        c.ecx = Pop(c);  // 00196B05 pop ecx
        return Ret(c);  // 00196B06 ret
    }
    c.eax = 0u;  // 00196B07 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 00196B0B mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00196B0F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00196B12 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00196B14 pop esi
    c.ecx = Pop(c);  // 00196B15 pop ecx
    return Ret(c);  // 00196B16 ret
}

// ScrField_InitInt_00196B20 (00196B20)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00196B20(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00196B20 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00196B24 push esi
    Push(c, c.eax);  // 00196B25 push eax
    CallAt(c, 0x0011DB20, 0x00196B2B);  // 00196B26 call 0x0011DB20
    c.esi = c.eax;  // 00196B2B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00196B2D add esp, 0x04
    if (c.esi == 0) {  // 00196B32 jnz 0x00196B39
        c.esi = 0x922E94u;  // 00196B34 mov esi, 0x922E94
    }
    Push(c, 0x97C82B3Du);  // 00196B39 push 0x97C82B3D
    c.ecx = c.esi;  // 00196B3E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00196B45);  // 00196B40 call 0x0011DB70
    if (c.eax == 0) {  // 00196B47 jnz 0x00196B5B
        c.eax = R32(0x922EC0u);  // 00196B49 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00196B4E push eax
        Push(c, 0x97C82B3Du);  // 00196B4F push 0x97C82B3D
        c.ecx = c.esi;  // 00196B54 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00196B5B);  // 00196B56 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00196B5B pop esi
    return Ret(c);  // 00196B5C ret
}

// ScrField_IsIntSet_00196B60 (00196B60)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00196B60(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00196B60 push esi
    c.esi = R32(c.esp + 0xCu);  // 00196B61 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00196B65 push esi
    CallAt(c, R32(0x922214u), 0x00196B6C);  // 00196B66 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00196B6C add esp, 0x04
    if (c.eax != 0) {  // 00196B71 jz 0x00196B80
        Push(c, c.esi);  // 00196B73 push esi
        CallAt(c, 0x0011DB20, 0x00196B79);  // 00196B74 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00196B79 add esp, 0x04
        if (c.eax != 0) goto loc_00196B89;  // 00196B7E jnz 0x00196B89
    }
    c.eax = R32(c.esp + 0x8u);  // 00196B80 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00196B84 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00196B87 pop esi
    return Ret(c);  // 00196B88 ret
loc_00196B89:
    Push(c, 0x97C82B3Du);  // 00196B89 push 0x97C82B3D
    c.ecx = c.eax;  // 00196B8E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00196B95);  // 00196B90 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00196B97 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00196B9D jz 0x00196BAE
        c.eax = R32(c.eax);  // 00196B9F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00196BA3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00196BA7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00196BAA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00196BAC pop esi
        return Ret(c);  // 00196BAD ret
    }
    c.eax = c.ecx;  // 00196BAE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00196BB2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00196BB6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00196BB9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00196BBB pop esi
    return Ret(c);  // 00196BBC ret
}

// ScrField_InitByte_00196BC0 (00196BC0)
// ScrField_InitByte (ent): the same with the undefined byte (0x922ed0), stored into the low byte of a stack slot (the
// pushed ecx) and passed as that whole word
void ScrField_InitByte_00196BC0(X86Context& c) {
    Push(c, c.ecx);  // 00196BC0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00196BC1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00196BC5 push esi
    Push(c, c.eax);  // 00196BC6 push eax
    CallAt(c, 0x0011DB20, 0x00196BCC);  // 00196BC7 call 0x0011DB20
    c.esi = c.eax;  // 00196BCC mov esi, eax
    c.esp = c.esp + 0x4u;  // 00196BCE add esp, 0x04
    if (c.esi == 0) {  // 00196BD3 jnz 0x00196BDA
        c.esi = 0x922E94u;  // 00196BD5 mov esi, 0x922E94
    }
    Push(c, 0x83CCAF2Au);  // 00196BDA push 0x83CCAF2A
    c.ecx = c.esi;  // 00196BDF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00196BE6);  // 00196BE1 call 0x0011DB70
    if (c.eax == 0) {  // 00196BE8 jnz 0x00196C05
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00196BEA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00196BF0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00196BF4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00196BF8 push edx
        Push(c, 0x83CCAF2Au);  // 00196BF9 push 0x83CCAF2A
        c.ecx = c.esi;  // 00196BFE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00196C05);  // 00196C00 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00196C05 pop esi
    c.ecx = Pop(c);  // 00196C06 pop ecx
    return Ret(c);  // 00196C07 ret
}

// ScrField_InitFloat_00196C70 (00196C70)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat_00196C70(X86Context& c) {
    Push(c, c.ecx);  // 00196C70 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00196C71 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00196C75 push esi
    Push(c, c.eax);  // 00196C76 push eax
    CallAt(c, 0x0011DB20, 0x00196C7C);  // 00196C77 call 0x0011DB20
    c.esi = c.eax;  // 00196C7C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00196C7E add esp, 0x04
    if (c.esi == 0) {  // 00196C83 jnz 0x00196C8A
        c.esi = 0x922E94u;  // 00196C85 mov esi, 0x922E94
    }
    Push(c, 0x6937C3B9u);  // 00196C8A push 0x6937C3B9
    c.ecx = c.esi;  // 00196C8F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00196C96);  // 00196C91 call 0x0011DB70
    if (c.eax == 0) {  // 00196C98 jnz 0x00196CB9
        LoadSS(c, 0, R32(0x922EACu));  // 00196C9A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00196CA2 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00196CA8 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 00196CAC push ecx
        Push(c, 0x6937C3B9u);  // 00196CAD push 0x6937C3B9
        c.ecx = c.esi;  // 00196CB2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00196CB9);  // 00196CB4 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00196CB9 pop esi
    c.ecx = Pop(c);  // 00196CBA pop ecx
    return Ret(c);  // 00196CBB ret
}

// ScrField_IsFloatSet_00196CC0 (00196CC0)
// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet_00196CC0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00196CC0 push ecx
    Push(c, c.esi);  // 00196CC1 push esi
    c.esi = R32(c.esp + 0x10u);  // 00196CC2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00196CC6 push esi
    CallAt(c, R32(0x922214u), 0x00196CCD);  // 00196CC7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00196CCD add esp, 0x04
    if (c.eax != 0) {  // 00196CD2 jz 0x00196CE1
        Push(c, c.esi);  // 00196CD4 push esi
        CallAt(c, 0x0011DB20, 0x00196CDA);  // 00196CD5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00196CDA add esp, 0x04
        if (c.eax != 0) goto loc_00196CEB;  // 00196CDF jnz 0x00196CEB
    }
    c.eax = R32(c.esp + 0xCu);  // 00196CE1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00196CE5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00196CE8 pop esi
    c.ecx = Pop(c);  // 00196CE9 pop ecx
    return Ret(c);  // 00196CEA ret
loc_00196CEB:
    Push(c, 0x6937C3B9u);  // 00196CEB push 0x6937C3B9
    c.ecx = c.eax;  // 00196CF0 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00196CF7);  // 00196CF2 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 00196CF9 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 00196D01 jz 0x00196D07
        c.eax = R32(c.eax);  // 00196D03 mov eax, [eax]
        goto loc_00196D11;  // 00196D05 jmp 0x00196D11
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00196D07 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 00196D0D mov eax, [esp+0x04]
loc_00196D11:
    W32(c.esp + 0x4u, c.eax);  // 00196D11 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00196D15 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00196D1E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00196D22 jnp 0x00196D37
        c.eax = 0x1u;  // 00196D24 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 00196D2B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00196D2F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00196D32 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00196D34 pop esi
        c.ecx = Pop(c);  // 00196D35 pop ecx
        return Ret(c);  // 00196D36 ret
    }
    c.eax = 0u;  // 00196D37 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 00196D3B mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00196D3F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00196D42 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00196D44 pop esi
    c.ecx = Pop(c);  // 00196D45 pop ecx
    return Ret(c);  // 00196D46 ret
}

// ScrField_InitFloat_00196D50 (00196D50)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat_00196D50(X86Context& c) {
    Push(c, c.ecx);  // 00196D50 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00196D51 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00196D55 push esi
    Push(c, c.eax);  // 00196D56 push eax
    CallAt(c, 0x0011DB20, 0x00196D5C);  // 00196D57 call 0x0011DB20
    c.esi = c.eax;  // 00196D5C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00196D5E add esp, 0x04
    if (c.esi == 0) {  // 00196D63 jnz 0x00196D6A
        c.esi = 0x922E94u;  // 00196D65 mov esi, 0x922E94
    }
    Push(c, 0x98B54D9Fu);  // 00196D6A push 0x98B54D9F
    c.ecx = c.esi;  // 00196D6F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00196D76);  // 00196D71 call 0x0011DB70
    if (c.eax == 0) {  // 00196D78 jnz 0x00196D99
        LoadSS(c, 0, R32(0x922EACu));  // 00196D7A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00196D82 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00196D88 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 00196D8C push ecx
        Push(c, 0x98B54D9Fu);  // 00196D8D push 0x98B54D9F
        c.ecx = c.esi;  // 00196D92 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00196D99);  // 00196D94 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00196D99 pop esi
    c.ecx = Pop(c);  // 00196D9A pop ecx
    return Ret(c);  // 00196D9B ret
}

// ScrField_IsFloatSet_00196DA0 (00196DA0)
// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet_00196DA0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00196DA0 push ecx
    Push(c, c.esi);  // 00196DA1 push esi
    c.esi = R32(c.esp + 0x10u);  // 00196DA2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00196DA6 push esi
    CallAt(c, R32(0x922214u), 0x00196DAD);  // 00196DA7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00196DAD add esp, 0x04
    if (c.eax != 0) {  // 00196DB2 jz 0x00196DC1
        Push(c, c.esi);  // 00196DB4 push esi
        CallAt(c, 0x0011DB20, 0x00196DBA);  // 00196DB5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00196DBA add esp, 0x04
        if (c.eax != 0) goto loc_00196DCB;  // 00196DBF jnz 0x00196DCB
    }
    c.eax = R32(c.esp + 0xCu);  // 00196DC1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00196DC5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00196DC8 pop esi
    c.ecx = Pop(c);  // 00196DC9 pop ecx
    return Ret(c);  // 00196DCA ret
loc_00196DCB:
    Push(c, 0x98B54D9Fu);  // 00196DCB push 0x98B54D9F
    c.ecx = c.eax;  // 00196DD0 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00196DD7);  // 00196DD2 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 00196DD9 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 00196DE1 jz 0x00196DE7
        c.eax = R32(c.eax);  // 00196DE3 mov eax, [eax]
        goto loc_00196DF1;  // 00196DE5 jmp 0x00196DF1
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00196DE7 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 00196DED mov eax, [esp+0x04]
loc_00196DF1:
    W32(c.esp + 0x4u, c.eax);  // 00196DF1 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00196DF5 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00196DFE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00196E02 jnp 0x00196E17
        c.eax = 0x1u;  // 00196E04 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 00196E0B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00196E0F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00196E12 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00196E14 pop esi
        c.ecx = Pop(c);  // 00196E15 pop ecx
        return Ret(c);  // 00196E16 ret
    }
    c.eax = 0u;  // 00196E17 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 00196E1B mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00196E1F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00196E22 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00196E24 pop esi
    c.ecx = Pop(c);  // 00196E25 pop ecx
    return Ret(c);  // 00196E26 ret
}

// ScrField_InitInt_00196E30 (00196E30)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00196E30(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00196E30 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00196E34 push esi
    Push(c, c.eax);  // 00196E35 push eax
    CallAt(c, 0x0011DB20, 0x00196E3B);  // 00196E36 call 0x0011DB20
    c.esi = c.eax;  // 00196E3B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00196E3D add esp, 0x04
    if (c.esi == 0) {  // 00196E42 jnz 0x00196E49
        c.esi = 0x922E94u;  // 00196E44 mov esi, 0x922E94
    }
    Push(c, 0x599FDCF6u);  // 00196E49 push 0x599FDCF6
    c.ecx = c.esi;  // 00196E4E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00196E55);  // 00196E50 call 0x0011DB70
    if (c.eax == 0) {  // 00196E57 jnz 0x00196E6B
        c.eax = R32(0x922EC0u);  // 00196E59 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00196E5E push eax
        Push(c, 0x599FDCF6u);  // 00196E5F push 0x599FDCF6
        c.ecx = c.esi;  // 00196E64 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00196E6B);  // 00196E66 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00196E6B pop esi
    return Ret(c);  // 00196E6C ret
}

// ScrField_IsIntSet_00196E70 (00196E70)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00196E70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00196E70 push esi
    c.esi = R32(c.esp + 0xCu);  // 00196E71 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00196E75 push esi
    CallAt(c, R32(0x922214u), 0x00196E7C);  // 00196E76 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00196E7C add esp, 0x04
    if (c.eax != 0) {  // 00196E81 jz 0x00196E90
        Push(c, c.esi);  // 00196E83 push esi
        CallAt(c, 0x0011DB20, 0x00196E89);  // 00196E84 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00196E89 add esp, 0x04
        if (c.eax != 0) goto loc_00196E99;  // 00196E8E jnz 0x00196E99
    }
    c.eax = R32(c.esp + 0x8u);  // 00196E90 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00196E94 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00196E97 pop esi
    return Ret(c);  // 00196E98 ret
loc_00196E99:
    Push(c, 0x599FDCF6u);  // 00196E99 push 0x599FDCF6
    c.ecx = c.eax;  // 00196E9E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00196EA5);  // 00196EA0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00196EA7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00196EAD jz 0x00196EBE
        c.eax = R32(c.eax);  // 00196EAF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00196EB3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00196EB7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00196EBA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00196EBC pop esi
        return Ret(c);  // 00196EBD ret
    }
    c.eax = c.ecx;  // 00196EBE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00196EC2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00196EC6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00196EC9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00196ECB pop esi
    return Ret(c);  // 00196ECC ret
}

// ScrField_InitInt_00196F80 (00196F80)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00196F80(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00196F80 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00196F84 push esi
    Push(c, c.eax);  // 00196F85 push eax
    CallAt(c, 0x0011DB20, 0x00196F8B);  // 00196F86 call 0x0011DB20
    c.esi = c.eax;  // 00196F8B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00196F8D add esp, 0x04
    if (c.esi == 0) {  // 00196F92 jnz 0x00196F99
        c.esi = 0x922E94u;  // 00196F94 mov esi, 0x922E94
    }
    Push(c, 0xBB50E708u);  // 00196F99 push 0xBB50E708
    c.ecx = c.esi;  // 00196F9E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00196FA5);  // 00196FA0 call 0x0011DB70
    if (c.eax == 0) {  // 00196FA7 jnz 0x00196FBB
        c.eax = R32(0x922EB4u);  // 00196FA9 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 00196FAE push eax
        Push(c, 0xBB50E708u);  // 00196FAF push 0xBB50E708
        c.ecx = c.esi;  // 00196FB4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00196FBB);  // 00196FB6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00196FBB pop esi
    return Ret(c);  // 00196FBC ret
}

// ScrField_IsIntSet_00196FC0 (00196FC0)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00196FC0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00196FC0 push esi
    c.esi = R32(c.esp + 0xCu);  // 00196FC1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00196FC5 push esi
    CallAt(c, R32(0x922214u), 0x00196FCC);  // 00196FC6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00196FCC add esp, 0x04
    if (c.eax != 0) {  // 00196FD1 jz 0x00196FE0
        Push(c, c.esi);  // 00196FD3 push esi
        CallAt(c, 0x0011DB20, 0x00196FD9);  // 00196FD4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00196FD9 add esp, 0x04
        if (c.eax != 0) goto loc_00196FE9;  // 00196FDE jnz 0x00196FE9
    }
    c.eax = R32(c.esp + 0x8u);  // 00196FE0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00196FE4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00196FE7 pop esi
    return Ret(c);  // 00196FE8 ret
loc_00196FE9:
    Push(c, 0xBB50E708u);  // 00196FE9 push 0xBB50E708
    c.ecx = c.eax;  // 00196FEE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00196FF5);  // 00196FF0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EB4u);  // 00196FF7 mov ecx, [0x00922EB4]
    if (ua != 0) {  // 00196FFD jz 0x0019700E
        c.eax = R32(c.eax);  // 00196FFF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00197003 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00197007 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019700A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019700C pop esi
        return Ret(c);  // 0019700D ret
    }
    c.eax = c.ecx;  // 0019700E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00197012 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00197016 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00197019 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019701B pop esi
    return Ret(c);  // 0019701C ret
}

// ScrField_InitInt_00197020 (00197020)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00197020(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00197020 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00197024 push esi
    Push(c, c.eax);  // 00197025 push eax
    CallAt(c, 0x0011DB20, 0x0019702B);  // 00197026 call 0x0011DB20
    c.esi = c.eax;  // 0019702B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019702D add esp, 0x04
    if (c.esi == 0) {  // 00197032 jnz 0x00197039
        c.esi = 0x922E94u;  // 00197034 mov esi, 0x922E94
    }
    Push(c, 0x2AFA5406u);  // 00197039 push 0x2AFA5406
    c.ecx = c.esi;  // 0019703E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00197045);  // 00197040 call 0x0011DB70
    if (c.eax == 0) {  // 00197047 jnz 0x0019705B
        c.eax = R32(0x922EB4u);  // 00197049 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0019704E push eax
        Push(c, 0x2AFA5406u);  // 0019704F push 0x2AFA5406
        c.ecx = c.esi;  // 00197054 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019705B);  // 00197056 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019705B pop esi
    return Ret(c);  // 0019705C ret
}

// ScrField_IsIntSet_00197060 (00197060)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00197060(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00197060 push esi
    c.esi = R32(c.esp + 0xCu);  // 00197061 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00197065 push esi
    CallAt(c, R32(0x922214u), 0x0019706C);  // 00197066 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019706C add esp, 0x04
    if (c.eax != 0) {  // 00197071 jz 0x00197080
        Push(c, c.esi);  // 00197073 push esi
        CallAt(c, 0x0011DB20, 0x00197079);  // 00197074 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00197079 add esp, 0x04
        if (c.eax != 0) goto loc_00197089;  // 0019707E jnz 0x00197089
    }
    c.eax = R32(c.esp + 0x8u);  // 00197080 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00197084 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00197087 pop esi
    return Ret(c);  // 00197088 ret
loc_00197089:
    Push(c, 0x2AFA5406u);  // 00197089 push 0x2AFA5406
    c.ecx = c.eax;  // 0019708E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00197095);  // 00197090 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EB4u);  // 00197097 mov ecx, [0x00922EB4]
    if (ua != 0) {  // 0019709D jz 0x001970AE
        c.eax = R32(c.eax);  // 0019709F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 001970A3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001970A7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001970AA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001970AC pop esi
        return Ret(c);  // 001970AD ret
    }
    c.eax = c.ecx;  // 001970AE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001970B2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001970B6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001970B9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001970BB pop esi
    return Ret(c);  // 001970BC ret
}

// ScrField_InitInt_001970C0 (001970C0)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_001970C0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001970C0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001970C4 push esi
    Push(c, c.eax);  // 001970C5 push eax
    CallAt(c, 0x0011DB20, 0x001970CB);  // 001970C6 call 0x0011DB20
    c.esi = c.eax;  // 001970CB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001970CD add esp, 0x04
    if (c.esi == 0) {  // 001970D2 jnz 0x001970D9
        c.esi = 0x922E94u;  // 001970D4 mov esi, 0x922E94
    }
    Push(c, 0x8177124Fu);  // 001970D9 push 0x8177124F
    c.ecx = c.esi;  // 001970DE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001970E5);  // 001970E0 call 0x0011DB70
    if (c.eax == 0) {  // 001970E7 jnz 0x001970FB
        c.eax = R32(0x922EC0u);  // 001970E9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001970EE push eax
        Push(c, 0x8177124Fu);  // 001970EF push 0x8177124F
        c.ecx = c.esi;  // 001970F4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001970FB);  // 001970F6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001970FB pop esi
    return Ret(c);  // 001970FC ret
}

// ScrField_IsIntSet_00197100 (00197100)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00197100(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00197100 push esi
    c.esi = R32(c.esp + 0xCu);  // 00197101 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00197105 push esi
    CallAt(c, R32(0x922214u), 0x0019710C);  // 00197106 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019710C add esp, 0x04
    if (c.eax != 0) {  // 00197111 jz 0x00197120
        Push(c, c.esi);  // 00197113 push esi
        CallAt(c, 0x0011DB20, 0x00197119);  // 00197114 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00197119 add esp, 0x04
        if (c.eax != 0) goto loc_00197129;  // 0019711E jnz 0x00197129
    }
    c.eax = R32(c.esp + 0x8u);  // 00197120 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00197124 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00197127 pop esi
    return Ret(c);  // 00197128 ret
loc_00197129:
    Push(c, 0x8177124Fu);  // 00197129 push 0x8177124F
    c.ecx = c.eax;  // 0019712E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00197135);  // 00197130 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00197137 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019713D jz 0x0019714E
        c.eax = R32(c.eax);  // 0019713F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00197143 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00197147 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019714A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019714C pop esi
        return Ret(c);  // 0019714D ret
    }
    c.eax = c.ecx;  // 0019714E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00197152 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00197156 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00197159 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019715B pop esi
    return Ret(c);  // 0019715C ret
}

// ScrField_InitInt_00197160 (00197160)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00197160(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00197160 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00197164 push esi
    Push(c, c.eax);  // 00197165 push eax
    CallAt(c, 0x0011DB20, 0x0019716B);  // 00197166 call 0x0011DB20
    c.esi = c.eax;  // 0019716B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019716D add esp, 0x04
    if (c.esi == 0) {  // 00197172 jnz 0x00197179
        c.esi = 0x922E94u;  // 00197174 mov esi, 0x922E94
    }
    Push(c, 0xE297820u);  // 00197179 push 0xE297820
    c.ecx = c.esi;  // 0019717E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00197185);  // 00197180 call 0x0011DB70
    if (c.eax == 0) {  // 00197187 jnz 0x0019719B
        c.eax = R32(0x922EC0u);  // 00197189 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019718E push eax
        Push(c, 0xE297820u);  // 0019718F push 0xE297820
        c.ecx = c.esi;  // 00197194 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019719B);  // 00197196 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019719B pop esi
    return Ret(c);  // 0019719C ret
}

// ScrField_IsIntSet_001971A0 (001971A0)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_001971A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001971A0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001971A1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001971A5 push esi
    CallAt(c, R32(0x922214u), 0x001971AC);  // 001971A6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001971AC add esp, 0x04
    if (c.eax != 0) {  // 001971B1 jz 0x001971C0
        Push(c, c.esi);  // 001971B3 push esi
        CallAt(c, 0x0011DB20, 0x001971B9);  // 001971B4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001971B9 add esp, 0x04
        if (c.eax != 0) goto loc_001971C9;  // 001971BE jnz 0x001971C9
    }
    c.eax = R32(c.esp + 0x8u);  // 001971C0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001971C4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001971C7 pop esi
    return Ret(c);  // 001971C8 ret
loc_001971C9:
    Push(c, 0xE297820u);  // 001971C9 push 0xE297820
    c.ecx = c.eax;  // 001971CE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001971D5);  // 001971D0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001971D7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001971DD jz 0x001971EE
        c.eax = R32(c.eax);  // 001971DF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 001971E3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001971E7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001971EA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001971EC pop esi
        return Ret(c);  // 001971ED ret
    }
    c.eax = c.ecx;  // 001971EE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001971F2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001971F6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001971F9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001971FB pop esi
    return Ret(c);  // 001971FC ret
}

// ScrField_InitInt_001972B0 (001972B0)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_001972B0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001972B0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001972B4 push esi
    Push(c, c.eax);  // 001972B5 push eax
    CallAt(c, 0x0011DB20, 0x001972BB);  // 001972B6 call 0x0011DB20
    c.esi = c.eax;  // 001972BB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001972BD add esp, 0x04
    if (c.esi == 0) {  // 001972C2 jnz 0x001972C9
        c.esi = 0x922E94u;  // 001972C4 mov esi, 0x922E94
    }
    Push(c, 0x42F377F3u);  // 001972C9 push 0x42F377F3
    c.ecx = c.esi;  // 001972CE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001972D5);  // 001972D0 call 0x0011DB70
    if (c.eax == 0) {  // 001972D7 jnz 0x001972EB
        c.eax = R32(0x922EB4u);  // 001972D9 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001972DE push eax
        Push(c, 0x42F377F3u);  // 001972DF push 0x42F377F3
        c.ecx = c.esi;  // 001972E4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001972EB);  // 001972E6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001972EB pop esi
    return Ret(c);  // 001972EC ret
}

// ScrField_IsIntSet_001972F0 (001972F0)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_001972F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001972F0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001972F1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001972F5 push esi
    CallAt(c, R32(0x922214u), 0x001972FC);  // 001972F6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001972FC add esp, 0x04
    if (c.eax != 0) {  // 00197301 jz 0x00197310
        Push(c, c.esi);  // 00197303 push esi
        CallAt(c, 0x0011DB20, 0x00197309);  // 00197304 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00197309 add esp, 0x04
        if (c.eax != 0) goto loc_00197319;  // 0019730E jnz 0x00197319
    }
    c.eax = R32(c.esp + 0x8u);  // 00197310 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00197314 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00197317 pop esi
    return Ret(c);  // 00197318 ret
loc_00197319:
    Push(c, 0x42F377F3u);  // 00197319 push 0x42F377F3
    c.ecx = c.eax;  // 0019731E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00197325);  // 00197320 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EB4u);  // 00197327 mov ecx, [0x00922EB4]
    if (ua != 0) {  // 0019732D jz 0x0019733E
        c.eax = R32(c.eax);  // 0019732F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00197333 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00197337 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019733A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019733C pop esi
        return Ret(c);  // 0019733D ret
    }
    c.eax = c.ecx;  // 0019733E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00197342 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00197346 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00197349 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019734B pop esi
    return Ret(c);  // 0019734C ret
}

// ScrField_InitByte_00197470 (00197470)
// ScrField_InitByte (ent): the same with the undefined byte (0x922ed0), stored into the low byte of a stack slot (the
// pushed ecx) and passed as that whole word
void ScrField_InitByte_00197470(X86Context& c) {
    Push(c, c.ecx);  // 00197470 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00197471 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00197475 push esi
    Push(c, c.eax);  // 00197476 push eax
    CallAt(c, 0x0011DB20, 0x0019747C);  // 00197477 call 0x0011DB20
    c.esi = c.eax;  // 0019747C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019747E add esp, 0x04
    if (c.esi == 0) {  // 00197483 jnz 0x0019748A
        c.esi = 0x922E94u;  // 00197485 mov esi, 0x922E94
    }
    Push(c, 0x80BDB846u);  // 0019748A push 0x80BDB846
    c.ecx = c.esi;  // 0019748F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00197496);  // 00197491 call 0x0011DB70
    if (c.eax == 0) {  // 00197498 jnz 0x001974B5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0019749A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 001974A0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 001974A4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 001974A8 push edx
        Push(c, 0x80BDB846u);  // 001974A9 push 0x80BDB846
        c.ecx = c.esi;  // 001974AE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001974B5);  // 001974B0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001974B5 pop esi
    c.ecx = Pop(c);  // 001974B6 pop ecx
    return Ret(c);  // 001974B7 ret
}

// ScrField_InitString_00197520 (00197520)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_00197520(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00197520 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00197524 push eax
    CallAt(c, 0x0011DB20, 0x0019752A);  // 00197525 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0019752A add esp, 0x04
    if (c.eax == 0) {  // 0019752F jnz 0x00197536
        c.eax = 0x922E94u;  // 00197531 mov eax, 0x922E94
    }
    Push(c, 0xEC02FC10u);  // 00197536 push 0xEC02FC10
    c.ecx = c.eax;  // 0019753B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00197542);  // 0019753D call 0x00458DA0
    return Ret(c);  // 00197542 ret
}

// ScrField_IsStringSet_00197550 (00197550)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_00197550(X86Context& c) {
    Push(c, c.ecx);  // 00197550 push ecx
    Push(c, c.esi);  // 00197551 push esi
    c.esi = R32(c.esp + 0x10u);  // 00197552 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00197556 push esi
    CallAt(c, R32(0x922214u), 0x0019755D);  // 00197557 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019755D add esp, 0x04
    if (c.eax != 0) {  // 00197562 jz 0x00197571
        Push(c, c.esi);  // 00197564 push esi
        CallAt(c, 0x0011DB20, 0x0019756A);  // 00197565 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019756A add esp, 0x04
        if (c.eax != 0) goto loc_0019757B;  // 0019756F jnz 0x0019757B
    }
    c.eax = R32(c.esp + 0xCu);  // 00197571 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00197575 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00197578 pop esi
    c.ecx = Pop(c);  // 00197579 pop ecx
    return Ret(c);  // 0019757A ret
loc_0019757B:
    Push(c, 0xEC02FC10u);  // 0019757B push 0xEC02FC10
    c.ecx = c.esp + 0x8u;  // 00197580 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00197584 push ecx
    c.ecx = c.eax;  // 00197585 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0019758C);  // 00197587 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0019758C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0019758E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00197594 setnz dl
    c.ecx = c.esp + 0x4u;  // 00197597 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0019759B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x001975A2);  // 0019759D call 0x0011D640
    c.eax = c.esi;  // 001975A2 mov eax, esi
    c.esi = Pop(c);  // 001975A4 pop esi
    c.ecx = Pop(c);  // 001975A5 pop ecx
    return Ret(c);  // 001975A6 ret
}

// ScrField_InitInt_001975B0 (001975B0)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_001975B0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001975B0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001975B4 push esi
    Push(c, c.eax);  // 001975B5 push eax
    CallAt(c, 0x0011DB20, 0x001975BB);  // 001975B6 call 0x0011DB20
    c.esi = c.eax;  // 001975BB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001975BD add esp, 0x04
    if (c.esi == 0) {  // 001975C2 jnz 0x001975C9
        c.esi = 0x922E94u;  // 001975C4 mov esi, 0x922E94
    }
    Push(c, 0x4C5A47B9u);  // 001975C9 push 0x4C5A47B9
    c.ecx = c.esi;  // 001975CE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001975D5);  // 001975D0 call 0x0011DB70
    if (c.eax == 0) {  // 001975D7 jnz 0x001975EB
        c.eax = R32(0x922EC0u);  // 001975D9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001975DE push eax
        Push(c, 0x4C5A47B9u);  // 001975DF push 0x4C5A47B9
        c.ecx = c.esi;  // 001975E4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001975EB);  // 001975E6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001975EB pop esi
    return Ret(c);  // 001975EC ret
}

// ScrField_IsIntSet_001975F0 (001975F0)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_001975F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001975F0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001975F1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001975F5 push esi
    CallAt(c, R32(0x922214u), 0x001975FC);  // 001975F6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001975FC add esp, 0x04
    if (c.eax != 0) {  // 00197601 jz 0x00197610
        Push(c, c.esi);  // 00197603 push esi
        CallAt(c, 0x0011DB20, 0x00197609);  // 00197604 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00197609 add esp, 0x04
        if (c.eax != 0) goto loc_00197619;  // 0019760E jnz 0x00197619
    }
    c.eax = R32(c.esp + 0x8u);  // 00197610 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00197614 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00197617 pop esi
    return Ret(c);  // 00197618 ret
loc_00197619:
    Push(c, 0x4C5A47B9u);  // 00197619 push 0x4C5A47B9
    c.ecx = c.eax;  // 0019761E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00197625);  // 00197620 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00197627 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019762D jz 0x0019763E
        c.eax = R32(c.eax);  // 0019762F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00197633 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00197637 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019763A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019763C pop esi
        return Ret(c);  // 0019763D ret
    }
    c.eax = c.ecx;  // 0019763E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00197642 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00197646 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00197649 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019764B pop esi
    return Ret(c);  // 0019764C ret
}

// ScrField_InitFloat_00197650 (00197650)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat_00197650(X86Context& c) {
    Push(c, c.ecx);  // 00197650 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00197651 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00197655 push esi
    Push(c, c.eax);  // 00197656 push eax
    CallAt(c, 0x0011DB20, 0x0019765C);  // 00197657 call 0x0011DB20
    c.esi = c.eax;  // 0019765C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019765E add esp, 0x04
    if (c.esi == 0) {  // 00197663 jnz 0x0019766A
        c.esi = 0x922E94u;  // 00197665 mov esi, 0x922E94
    }
    Push(c, 0xA3B8E90Eu);  // 0019766A push 0xA3B8E90E
    c.ecx = c.esi;  // 0019766F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00197676);  // 00197671 call 0x0011DB70
    if (c.eax == 0) {  // 00197678 jnz 0x00197699
        LoadSS(c, 0, R32(0x922EACu));  // 0019767A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00197682 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00197688 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0019768C push ecx
        Push(c, 0xA3B8E90Eu);  // 0019768D push 0xA3B8E90E
        c.ecx = c.esi;  // 00197692 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00197699);  // 00197694 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00197699 pop esi
    c.ecx = Pop(c);  // 0019769A pop ecx
    return Ret(c);  // 0019769B ret
}

// ScrField_IsFloatSet_001976A0 (001976A0)
// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet_001976A0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 001976A0 push ecx
    Push(c, c.esi);  // 001976A1 push esi
    c.esi = R32(c.esp + 0x10u);  // 001976A2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 001976A6 push esi
    CallAt(c, R32(0x922214u), 0x001976AD);  // 001976A7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001976AD add esp, 0x04
    if (c.eax != 0) {  // 001976B2 jz 0x001976C1
        Push(c, c.esi);  // 001976B4 push esi
        CallAt(c, 0x0011DB20, 0x001976BA);  // 001976B5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001976BA add esp, 0x04
        if (c.eax != 0) goto loc_001976CB;  // 001976BF jnz 0x001976CB
    }
    c.eax = R32(c.esp + 0xCu);  // 001976C1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 001976C5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001976C8 pop esi
    c.ecx = Pop(c);  // 001976C9 pop ecx
    return Ret(c);  // 001976CA ret
loc_001976CB:
    Push(c, 0xA3B8E90Eu);  // 001976CB push 0xA3B8E90E
    c.ecx = c.eax;  // 001976D0 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001976D7);  // 001976D2 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 001976D9 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 001976E1 jz 0x001976E7
        c.eax = R32(c.eax);  // 001976E3 mov eax, [eax]
        goto loc_001976F1;  // 001976E5 jmp 0x001976F1
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 001976E7 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 001976ED mov eax, [esp+0x04]
loc_001976F1:
    W32(c.esp + 0x4u, c.eax);  // 001976F1 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 001976F5 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001976FE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00197702 jnp 0x00197717
        c.eax = 0x1u;  // 00197704 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 0019770B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0019770F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00197712 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00197714 pop esi
        c.ecx = Pop(c);  // 00197715 pop ecx
        return Ret(c);  // 00197716 ret
    }
    c.eax = 0u;  // 00197717 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 0019771B mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0019771F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00197722 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00197724 pop esi
    c.ecx = Pop(c);  // 00197725 pop ecx
    return Ret(c);  // 00197726 ret
}

// ScrField_InitInt_00197730 (00197730)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00197730(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00197730 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00197734 push esi
    Push(c, c.eax);  // 00197735 push eax
    CallAt(c, 0x0011DB20, 0x0019773B);  // 00197736 call 0x0011DB20
    c.esi = c.eax;  // 0019773B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019773D add esp, 0x04
    if (c.esi == 0) {  // 00197742 jnz 0x00197749
        c.esi = 0x922E94u;  // 00197744 mov esi, 0x922E94
    }
    Push(c, 0x881AAD6u);  // 00197749 push 0x881AAD6
    c.ecx = c.esi;  // 0019774E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00197755);  // 00197750 call 0x0011DB70
    if (c.eax == 0) {  // 00197757 jnz 0x0019776B
        c.eax = R32(0x922EC0u);  // 00197759 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019775E push eax
        Push(c, 0x881AAD6u);  // 0019775F push 0x881AAD6
        c.ecx = c.esi;  // 00197764 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019776B);  // 00197766 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019776B pop esi
    return Ret(c);  // 0019776C ret
}

// ScrField_IsIntSet_00197770 (00197770)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00197770(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00197770 push esi
    c.esi = R32(c.esp + 0xCu);  // 00197771 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00197775 push esi
    CallAt(c, R32(0x922214u), 0x0019777C);  // 00197776 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019777C add esp, 0x04
    if (c.eax != 0) {  // 00197781 jz 0x00197790
        Push(c, c.esi);  // 00197783 push esi
        CallAt(c, 0x0011DB20, 0x00197789);  // 00197784 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00197789 add esp, 0x04
        if (c.eax != 0) goto loc_00197799;  // 0019778E jnz 0x00197799
    }
    c.eax = R32(c.esp + 0x8u);  // 00197790 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00197794 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00197797 pop esi
    return Ret(c);  // 00197798 ret
loc_00197799:
    Push(c, 0x881AAD6u);  // 00197799 push 0x881AAD6
    c.ecx = c.eax;  // 0019779E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001977A5);  // 001977A0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001977A7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001977AD jz 0x001977BE
        c.eax = R32(c.eax);  // 001977AF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 001977B3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001977B7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001977BA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001977BC pop esi
        return Ret(c);  // 001977BD ret
    }
    c.eax = c.ecx;  // 001977BE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001977C2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001977C6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001977C9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001977CB pop esi
    return Ret(c);  // 001977CC ret
}

// ScrField_InitString_001977D0 (001977D0)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_001977D0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001977D0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 001977D4 push eax
    CallAt(c, 0x0011DB20, 0x001977DA);  // 001977D5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001977DA add esp, 0x04
    if (c.eax == 0) {  // 001977DF jnz 0x001977E6
        c.eax = 0x922E94u;  // 001977E1 mov eax, 0x922E94
    }
    Push(c, 0xC271A9CFu);  // 001977E6 push 0xC271A9CF
    c.ecx = c.eax;  // 001977EB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001977F2);  // 001977ED call 0x00458DA0
    return Ret(c);  // 001977F2 ret
}

// ScrField_IsStringSet_00197800 (00197800)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_00197800(X86Context& c) {
    Push(c, c.ecx);  // 00197800 push ecx
    Push(c, c.esi);  // 00197801 push esi
    c.esi = R32(c.esp + 0x10u);  // 00197802 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00197806 push esi
    CallAt(c, R32(0x922214u), 0x0019780D);  // 00197807 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019780D add esp, 0x04
    if (c.eax != 0) {  // 00197812 jz 0x00197821
        Push(c, c.esi);  // 00197814 push esi
        CallAt(c, 0x0011DB20, 0x0019781A);  // 00197815 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019781A add esp, 0x04
        if (c.eax != 0) goto loc_0019782B;  // 0019781F jnz 0x0019782B
    }
    c.eax = R32(c.esp + 0xCu);  // 00197821 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00197825 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00197828 pop esi
    c.ecx = Pop(c);  // 00197829 pop ecx
    return Ret(c);  // 0019782A ret
loc_0019782B:
    Push(c, 0xC271A9CFu);  // 0019782B push 0xC271A9CF
    c.ecx = c.esp + 0x8u;  // 00197830 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00197834 push ecx
    c.ecx = c.eax;  // 00197835 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0019783C);  // 00197837 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0019783C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0019783E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00197844 setnz dl
    c.ecx = c.esp + 0x4u;  // 00197847 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0019784B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00197852);  // 0019784D call 0x0011D640
    c.eax = c.esi;  // 00197852 mov eax, esi
    c.esi = Pop(c);  // 00197854 pop esi
    c.ecx = Pop(c);  // 00197855 pop ecx
    return Ret(c);  // 00197856 ret
}

// ScrField_InitString_00197860 (00197860)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_00197860(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00197860 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00197864 push eax
    CallAt(c, 0x0011DB20, 0x0019786A);  // 00197865 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0019786A add esp, 0x04
    if (c.eax == 0) {  // 0019786F jnz 0x00197876
        c.eax = 0x922E94u;  // 00197871 mov eax, 0x922E94
    }
    Push(c, 0x99CA82D7u);  // 00197876 push 0x99CA82D7
    c.ecx = c.eax;  // 0019787B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00197882);  // 0019787D call 0x00458DA0
    return Ret(c);  // 00197882 ret
}

// ScrField_IsStringSet_00197890 (00197890)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_00197890(X86Context& c) {
    Push(c, c.ecx);  // 00197890 push ecx
    Push(c, c.esi);  // 00197891 push esi
    c.esi = R32(c.esp + 0x10u);  // 00197892 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00197896 push esi
    CallAt(c, R32(0x922214u), 0x0019789D);  // 00197897 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019789D add esp, 0x04
    if (c.eax != 0) {  // 001978A2 jz 0x001978B1
        Push(c, c.esi);  // 001978A4 push esi
        CallAt(c, 0x0011DB20, 0x001978AA);  // 001978A5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001978AA add esp, 0x04
        if (c.eax != 0) goto loc_001978BB;  // 001978AF jnz 0x001978BB
    }
    c.eax = R32(c.esp + 0xCu);  // 001978B1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 001978B5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001978B8 pop esi
    c.ecx = Pop(c);  // 001978B9 pop ecx
    return Ret(c);  // 001978BA ret
loc_001978BB:
    Push(c, 0x99CA82D7u);  // 001978BB push 0x99CA82D7
    c.ecx = c.esp + 0x8u;  // 001978C0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 001978C4 push ecx
    c.ecx = c.eax;  // 001978C5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x001978CC);  // 001978C7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 001978CC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 001978CE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 001978D4 setnz dl
    c.ecx = c.esp + 0x4u;  // 001978D7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 001978DB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x001978E2);  // 001978DD call 0x0011D640
    c.eax = c.esi;  // 001978E2 mov eax, esi
    c.esi = Pop(c);  // 001978E4 pop esi
    c.ecx = Pop(c);  // 001978E5 pop ecx
    return Ret(c);  // 001978E6 ret
}

// ScrField_InitInt_001978F0 (001978F0)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_001978F0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001978F0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001978F4 push esi
    Push(c, c.eax);  // 001978F5 push eax
    CallAt(c, 0x0011DB20, 0x001978FB);  // 001978F6 call 0x0011DB20
    c.esi = c.eax;  // 001978FB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001978FD add esp, 0x04
    if (c.esi == 0) {  // 00197902 jnz 0x00197909
        c.esi = 0x922E94u;  // 00197904 mov esi, 0x922E94
    }
    Push(c, 0xEC5D0F65u);  // 00197909 push 0xEC5D0F65
    c.ecx = c.esi;  // 0019790E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00197915);  // 00197910 call 0x0011DB70
    if (c.eax == 0) {  // 00197917 jnz 0x0019792B
        c.eax = R32(0x922EC0u);  // 00197919 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019791E push eax
        Push(c, 0xEC5D0F65u);  // 0019791F push 0xEC5D0F65
        c.ecx = c.esi;  // 00197924 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019792B);  // 00197926 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019792B pop esi
    return Ret(c);  // 0019792C ret
}

// ScrField_IsIntSet_00197930 (00197930)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00197930(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00197930 push esi
    c.esi = R32(c.esp + 0xCu);  // 00197931 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00197935 push esi
    CallAt(c, R32(0x922214u), 0x0019793C);  // 00197936 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019793C add esp, 0x04
    if (c.eax != 0) {  // 00197941 jz 0x00197950
        Push(c, c.esi);  // 00197943 push esi
        CallAt(c, 0x0011DB20, 0x00197949);  // 00197944 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00197949 add esp, 0x04
        if (c.eax != 0) goto loc_00197959;  // 0019794E jnz 0x00197959
    }
    c.eax = R32(c.esp + 0x8u);  // 00197950 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00197954 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00197957 pop esi
    return Ret(c);  // 00197958 ret
loc_00197959:
    Push(c, 0xEC5D0F65u);  // 00197959 push 0xEC5D0F65
    c.ecx = c.eax;  // 0019795E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00197965);  // 00197960 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00197967 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019796D jz 0x0019797E
        c.eax = R32(c.eax);  // 0019796F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00197973 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00197977 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019797A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019797C pop esi
        return Ret(c);  // 0019797D ret
    }
    c.eax = c.ecx;  // 0019797E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00197982 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00197986 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00197989 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019798B pop esi
    return Ret(c);  // 0019798C ret
}

// ScrField_InitInt_00197990 (00197990)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00197990(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00197990 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00197994 push esi
    Push(c, c.eax);  // 00197995 push eax
    CallAt(c, 0x0011DB20, 0x0019799B);  // 00197996 call 0x0011DB20
    c.esi = c.eax;  // 0019799B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019799D add esp, 0x04
    if (c.esi == 0) {  // 001979A2 jnz 0x001979A9
        c.esi = 0x922E94u;  // 001979A4 mov esi, 0x922E94
    }
    Push(c, 0xAD8F34A0u);  // 001979A9 push 0xAD8F34A0
    c.ecx = c.esi;  // 001979AE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001979B5);  // 001979B0 call 0x0011DB70
    if (c.eax == 0) {  // 001979B7 jnz 0x001979CB
        c.eax = R32(0x922EC0u);  // 001979B9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001979BE push eax
        Push(c, 0xAD8F34A0u);  // 001979BF push 0xAD8F34A0
        c.ecx = c.esi;  // 001979C4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001979CB);  // 001979C6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001979CB pop esi
    return Ret(c);  // 001979CC ret
}

// ScrField_IsIntSet_001979D0 (001979D0)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_001979D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001979D0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001979D1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001979D5 push esi
    CallAt(c, R32(0x922214u), 0x001979DC);  // 001979D6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001979DC add esp, 0x04
    if (c.eax != 0) {  // 001979E1 jz 0x001979F0
        Push(c, c.esi);  // 001979E3 push esi
        CallAt(c, 0x0011DB20, 0x001979E9);  // 001979E4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001979E9 add esp, 0x04
        if (c.eax != 0) goto loc_001979F9;  // 001979EE jnz 0x001979F9
    }
    c.eax = R32(c.esp + 0x8u);  // 001979F0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001979F4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001979F7 pop esi
    return Ret(c);  // 001979F8 ret
loc_001979F9:
    Push(c, 0xAD8F34A0u);  // 001979F9 push 0xAD8F34A0
    c.ecx = c.eax;  // 001979FE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00197A05);  // 00197A00 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00197A07 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00197A0D jz 0x00197A1E
        c.eax = R32(c.eax);  // 00197A0F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00197A13 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00197A17 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00197A1A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00197A1C pop esi
        return Ret(c);  // 00197A1D ret
    }
    c.eax = c.ecx;  // 00197A1E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00197A22 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00197A26 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00197A29 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00197A2B pop esi
    return Ret(c);  // 00197A2C ret
}

// ScrField_InitInt_00197A30 (00197A30)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00197A30(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00197A30 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00197A34 push esi
    Push(c, c.eax);  // 00197A35 push eax
    CallAt(c, 0x0011DB20, 0x00197A3B);  // 00197A36 call 0x0011DB20
    c.esi = c.eax;  // 00197A3B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00197A3D add esp, 0x04
    if (c.esi == 0) {  // 00197A42 jnz 0x00197A49
        c.esi = 0x922E94u;  // 00197A44 mov esi, 0x922E94
    }
    Push(c, 0x8135A338u);  // 00197A49 push 0x8135A338
    c.ecx = c.esi;  // 00197A4E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00197A55);  // 00197A50 call 0x0011DB70
    if (c.eax == 0) {  // 00197A57 jnz 0x00197A6B
        c.eax = R32(0x922EC0u);  // 00197A59 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00197A5E push eax
        Push(c, 0x8135A338u);  // 00197A5F push 0x8135A338
        c.ecx = c.esi;  // 00197A64 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00197A6B);  // 00197A66 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00197A6B pop esi
    return Ret(c);  // 00197A6C ret
}

// ScrField_IsIntSet_00197A70 (00197A70)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00197A70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00197A70 push esi
    c.esi = R32(c.esp + 0xCu);  // 00197A71 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00197A75 push esi
    CallAt(c, R32(0x922214u), 0x00197A7C);  // 00197A76 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00197A7C add esp, 0x04
    if (c.eax != 0) {  // 00197A81 jz 0x00197A90
        Push(c, c.esi);  // 00197A83 push esi
        CallAt(c, 0x0011DB20, 0x00197A89);  // 00197A84 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00197A89 add esp, 0x04
        if (c.eax != 0) goto loc_00197A99;  // 00197A8E jnz 0x00197A99
    }
    c.eax = R32(c.esp + 0x8u);  // 00197A90 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00197A94 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00197A97 pop esi
    return Ret(c);  // 00197A98 ret
loc_00197A99:
    Push(c, 0x8135A338u);  // 00197A99 push 0x8135A338
    c.ecx = c.eax;  // 00197A9E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00197AA5);  // 00197AA0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00197AA7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00197AAD jz 0x00197ABE
        c.eax = R32(c.eax);  // 00197AAF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00197AB3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00197AB7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00197ABA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00197ABC pop esi
        return Ret(c);  // 00197ABD ret
    }
    c.eax = c.ecx;  // 00197ABE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00197AC2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00197AC6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00197AC9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00197ACB pop esi
    return Ret(c);  // 00197ACC ret
}

// ScrField_InitInt_00197AD0 (00197AD0)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00197AD0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00197AD0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00197AD4 push esi
    Push(c, c.eax);  // 00197AD5 push eax
    CallAt(c, 0x0011DB20, 0x00197ADB);  // 00197AD6 call 0x0011DB20
    c.esi = c.eax;  // 00197ADB mov esi, eax
    c.esp = c.esp + 0x4u;  // 00197ADD add esp, 0x04
    if (c.esi == 0) {  // 00197AE2 jnz 0x00197AE9
        c.esi = 0x922E94u;  // 00197AE4 mov esi, 0x922E94
    }
    Push(c, 0x644536D0u);  // 00197AE9 push 0x644536D0
    c.ecx = c.esi;  // 00197AEE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00197AF5);  // 00197AF0 call 0x0011DB70
    if (c.eax == 0) {  // 00197AF7 jnz 0x00197B0B
        c.eax = R32(0x922EC0u);  // 00197AF9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00197AFE push eax
        Push(c, 0x644536D0u);  // 00197AFF push 0x644536D0
        c.ecx = c.esi;  // 00197B04 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00197B0B);  // 00197B06 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00197B0B pop esi
    return Ret(c);  // 00197B0C ret
}

// ScrField_IsIntSet_00197B10 (00197B10)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00197B10(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00197B10 push esi
    c.esi = R32(c.esp + 0xCu);  // 00197B11 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00197B15 push esi
    CallAt(c, R32(0x922214u), 0x00197B1C);  // 00197B16 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00197B1C add esp, 0x04
    if (c.eax != 0) {  // 00197B21 jz 0x00197B30
        Push(c, c.esi);  // 00197B23 push esi
        CallAt(c, 0x0011DB20, 0x00197B29);  // 00197B24 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00197B29 add esp, 0x04
        if (c.eax != 0) goto loc_00197B39;  // 00197B2E jnz 0x00197B39
    }
    c.eax = R32(c.esp + 0x8u);  // 00197B30 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00197B34 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00197B37 pop esi
    return Ret(c);  // 00197B38 ret
loc_00197B39:
    Push(c, 0x644536D0u);  // 00197B39 push 0x644536D0
    c.ecx = c.eax;  // 00197B3E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00197B45);  // 00197B40 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00197B47 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00197B4D jz 0x00197B5E
        c.eax = R32(c.eax);  // 00197B4F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00197B53 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00197B57 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00197B5A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00197B5C pop esi
        return Ret(c);  // 00197B5D ret
    }
    c.eax = c.ecx;  // 00197B5E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00197B62 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00197B66 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00197B69 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00197B6B pop esi
    return Ret(c);  // 00197B6C ret
}

// ScrField_InitInt_00197B70 (00197B70)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00197B70(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00197B70 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00197B74 push esi
    Push(c, c.eax);  // 00197B75 push eax
    CallAt(c, 0x0011DB20, 0x00197B7B);  // 00197B76 call 0x0011DB20
    c.esi = c.eax;  // 00197B7B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00197B7D add esp, 0x04
    if (c.esi == 0) {  // 00197B82 jnz 0x00197B89
        c.esi = 0x922E94u;  // 00197B84 mov esi, 0x922E94
    }
    Push(c, 0xA1930943u);  // 00197B89 push 0xA1930943
    c.ecx = c.esi;  // 00197B8E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00197B95);  // 00197B90 call 0x0011DB70
    if (c.eax == 0) {  // 00197B97 jnz 0x00197BAB
        c.eax = R32(0x922EC0u);  // 00197B99 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00197B9E push eax
        Push(c, 0xA1930943u);  // 00197B9F push 0xA1930943
        c.ecx = c.esi;  // 00197BA4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00197BAB);  // 00197BA6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00197BAB pop esi
    return Ret(c);  // 00197BAC ret
}

// ScrField_IsIntSet_00197BB0 (00197BB0)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00197BB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00197BB0 push esi
    c.esi = R32(c.esp + 0xCu);  // 00197BB1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00197BB5 push esi
    CallAt(c, R32(0x922214u), 0x00197BBC);  // 00197BB6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00197BBC add esp, 0x04
    if (c.eax != 0) {  // 00197BC1 jz 0x00197BD0
        Push(c, c.esi);  // 00197BC3 push esi
        CallAt(c, 0x0011DB20, 0x00197BC9);  // 00197BC4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00197BC9 add esp, 0x04
        if (c.eax != 0) goto loc_00197BD9;  // 00197BCE jnz 0x00197BD9
    }
    c.eax = R32(c.esp + 0x8u);  // 00197BD0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00197BD4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00197BD7 pop esi
    return Ret(c);  // 00197BD8 ret
loc_00197BD9:
    Push(c, 0xA1930943u);  // 00197BD9 push 0xA1930943
    c.ecx = c.eax;  // 00197BDE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00197BE5);  // 00197BE0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00197BE7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00197BED jz 0x00197BFE
        c.eax = R32(c.eax);  // 00197BEF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00197BF3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00197BF7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00197BFA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00197BFC pop esi
        return Ret(c);  // 00197BFD ret
    }
    c.eax = c.ecx;  // 00197BFE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00197C02 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00197C06 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00197C09 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00197C0B pop esi
    return Ret(c);  // 00197C0C ret
}

// ScrField_InitInt_00197C10 (00197C10)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00197C10(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00197C10 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00197C14 push esi
    Push(c, c.eax);  // 00197C15 push eax
    CallAt(c, 0x0011DB20, 0x00197C1B);  // 00197C16 call 0x0011DB20
    c.esi = c.eax;  // 00197C1B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00197C1D add esp, 0x04
    if (c.esi == 0) {  // 00197C22 jnz 0x00197C29
        c.esi = 0x922E94u;  // 00197C24 mov esi, 0x922E94
    }
    Push(c, 0x77749BE9u);  // 00197C29 push 0x77749BE9
    c.ecx = c.esi;  // 00197C2E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00197C35);  // 00197C30 call 0x0011DB70
    if (c.eax == 0) {  // 00197C37 jnz 0x00197C4B
        c.eax = R32(0x922EC0u);  // 00197C39 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00197C3E push eax
        Push(c, 0x77749BE9u);  // 00197C3F push 0x77749BE9
        c.ecx = c.esi;  // 00197C44 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00197C4B);  // 00197C46 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00197C4B pop esi
    return Ret(c);  // 00197C4C ret
}

// ScrField_IsIntSet_00197C50 (00197C50)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00197C50(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00197C50 push esi
    c.esi = R32(c.esp + 0xCu);  // 00197C51 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00197C55 push esi
    CallAt(c, R32(0x922214u), 0x00197C5C);  // 00197C56 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00197C5C add esp, 0x04
    if (c.eax != 0) {  // 00197C61 jz 0x00197C70
        Push(c, c.esi);  // 00197C63 push esi
        CallAt(c, 0x0011DB20, 0x00197C69);  // 00197C64 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00197C69 add esp, 0x04
        if (c.eax != 0) goto loc_00197C79;  // 00197C6E jnz 0x00197C79
    }
    c.eax = R32(c.esp + 0x8u);  // 00197C70 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00197C74 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00197C77 pop esi
    return Ret(c);  // 00197C78 ret
loc_00197C79:
    Push(c, 0x77749BE9u);  // 00197C79 push 0x77749BE9
    c.ecx = c.eax;  // 00197C7E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00197C85);  // 00197C80 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00197C87 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00197C8D jz 0x00197C9E
        c.eax = R32(c.eax);  // 00197C8F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00197C93 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00197C97 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00197C9A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00197C9C pop esi
        return Ret(c);  // 00197C9D ret
    }
    c.eax = c.ecx;  // 00197C9E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00197CA2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00197CA6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00197CA9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00197CAB pop esi
    return Ret(c);  // 00197CAC ret
}

// ScrField_InitFloat_00197CB0 (00197CB0)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat_00197CB0(X86Context& c) {
    Push(c, c.ecx);  // 00197CB0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00197CB1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00197CB5 push esi
    Push(c, c.eax);  // 00197CB6 push eax
    CallAt(c, 0x0011DB20, 0x00197CBC);  // 00197CB7 call 0x0011DB20
    c.esi = c.eax;  // 00197CBC mov esi, eax
    c.esp = c.esp + 0x4u;  // 00197CBE add esp, 0x04
    if (c.esi == 0) {  // 00197CC3 jnz 0x00197CCA
        c.esi = 0x922E94u;  // 00197CC5 mov esi, 0x922E94
    }
    Push(c, 0x3DBA7DEAu);  // 00197CCA push 0x3DBA7DEA
    c.ecx = c.esi;  // 00197CCF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00197CD6);  // 00197CD1 call 0x0011DB70
    if (c.eax == 0) {  // 00197CD8 jnz 0x00197CF9
        LoadSS(c, 0, R32(0x922EACu));  // 00197CDA movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00197CE2 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00197CE8 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 00197CEC push ecx
        Push(c, 0x3DBA7DEAu);  // 00197CED push 0x3DBA7DEA
        c.ecx = c.esi;  // 00197CF2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00197CF9);  // 00197CF4 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00197CF9 pop esi
    c.ecx = Pop(c);  // 00197CFA pop ecx
    return Ret(c);  // 00197CFB ret
}

// ScrField_IsTrue (001A3FB0)
// ScrField_IsTrue (out, ent): whether the field is there with a word other than 0
void ScrField_IsTrue(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 001A3FB0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001A3FB1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001A3FB5 push esi
    CallAt(c, R32(0x922214u), 0x001A3FBC);  // 001A3FB6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001A3FBC add esp, 0x04
    if (c.eax != 0) {  // 001A3FC1 jz 0x001A3FD0
        Push(c, c.esi);  // 001A3FC3 push esi
        CallAt(c, 0x0011DB20, 0x001A3FC9);  // 001A3FC4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001A3FC9 add esp, 0x04
        if (c.eax != 0) goto loc_001A3FD9;  // 001A3FCE jnz 0x001A3FD9
    }
    c.eax = R32(c.esp + 0x8u);  // 001A3FD0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001A3FD4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001A3FD7 pop esi
    return Ret(c);  // 001A3FD8 ret
loc_001A3FD9:
    Push(c, 0x66973BEEu);  // 001A3FD9 push 0x66973BEE
    c.ecx = c.eax;  // 001A3FDE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001A3FE5);  // 001A3FE0 call 0x0011DB70
    if (c.eax != 0) {  // 001A3FE7 jz 0x001A3FF8
        c.eax = R32(c.eax);  // 001A3FE9 mov eax, [eax]
        ua = c.eax;
        c.eax = R32(c.esp + 0x8u);  // 001A3FED mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001A3FF1 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A3FF4 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001A3FF6 pop esi
        return Ret(c);  // 001A3FF7 ret
    }
    c.eax = 0u;  // 001A3FF8 xor eax, eax
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 001A3FFC mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001A4000 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A4003 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001A4005 pop esi
    return Ret(c);  // 001A4006 ret
}

// ScrField_InitZero_001A4010 (001A4010)
// ScrField_InitZero (ent): the same with 0 (a null object or entity field)
void ScrField_InitZero_001A4010(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001A4010 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001A4014 push esi
    Push(c, c.eax);  // 001A4015 push eax
    CallAt(c, 0x0011DB20, 0x001A401B);  // 001A4016 call 0x0011DB20
    c.esi = c.eax;  // 001A401B mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A401D add esp, 0x04
    if (c.esi == 0) {  // 001A4022 jnz 0x001A4029
        c.esi = 0x922E94u;  // 001A4024 mov esi, 0x922E94
    }
    Push(c, 0x93348A05u);  // 001A4029 push 0x93348A05
    c.ecx = c.esi;  // 001A402E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A4035);  // 001A4030 call 0x0011DB70
    if (c.eax == 0) {  // 001A4037 jnz 0x001A4046
        Push(c, c.eax);  // 001A4039 push eax
        Push(c, 0x93348A05u);  // 001A403A push 0x93348A05
        c.ecx = c.esi;  // 001A403F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A4046);  // 001A4041 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001A4046 pop esi
    return Ret(c);  // 001A4047 ret
}

// ScrField_IsTrue_001A4050 (001A4050)
// ScrField_IsTrue (out, ent): whether the field is there with a word other than 0
void ScrField_IsTrue_001A4050(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 001A4050 push esi
    c.esi = R32(c.esp + 0xCu);  // 001A4051 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001A4055 push esi
    CallAt(c, R32(0x922214u), 0x001A405C);  // 001A4056 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001A405C add esp, 0x04
    if (c.eax != 0) {  // 001A4061 jz 0x001A4070
        Push(c, c.esi);  // 001A4063 push esi
        CallAt(c, 0x0011DB20, 0x001A4069);  // 001A4064 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001A4069 add esp, 0x04
        if (c.eax != 0) goto loc_001A4079;  // 001A406E jnz 0x001A4079
    }
    c.eax = R32(c.esp + 0x8u);  // 001A4070 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001A4074 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001A4077 pop esi
    return Ret(c);  // 001A4078 ret
loc_001A4079:
    Push(c, 0x93348A05u);  // 001A4079 push 0x93348A05
    c.ecx = c.eax;  // 001A407E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001A4085);  // 001A4080 call 0x0011DB70
    if (c.eax != 0) {  // 001A4087 jz 0x001A4098
        c.eax = R32(c.eax);  // 001A4089 mov eax, [eax]
        ua = c.eax;
        c.eax = R32(c.esp + 0x8u);  // 001A408D mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001A4091 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A4094 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001A4096 pop esi
        return Ret(c);  // 001A4097 ret
    }
    c.eax = 0u;  // 001A4098 xor eax, eax
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 001A409C mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001A40A0 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A40A3 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001A40A5 pop esi
    return Ret(c);  // 001A40A6 ret
}

// ScrField_InitZero_001A40B0 (001A40B0)
// ScrField_InitZero (ent): the same with 0 (a null object or entity field)
void ScrField_InitZero_001A40B0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001A40B0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001A40B4 push esi
    Push(c, c.eax);  // 001A40B5 push eax
    CallAt(c, 0x0011DB20, 0x001A40BB);  // 001A40B6 call 0x0011DB20
    c.esi = c.eax;  // 001A40BB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A40BD add esp, 0x04
    if (c.esi == 0) {  // 001A40C2 jnz 0x001A40C9
        c.esi = 0x922E94u;  // 001A40C4 mov esi, 0x922E94
    }
    Push(c, 0xB1812439u);  // 001A40C9 push 0xB1812439
    c.ecx = c.esi;  // 001A40CE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A40D5);  // 001A40D0 call 0x0011DB70
    if (c.eax == 0) {  // 001A40D7 jnz 0x001A40E6
        Push(c, c.eax);  // 001A40D9 push eax
        Push(c, 0xB1812439u);  // 001A40DA push 0xB1812439
        c.ecx = c.esi;  // 001A40DF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A40E6);  // 001A40E1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001A40E6 pop esi
    return Ret(c);  // 001A40E7 ret
}

// ScrField_IsTrue_001A40F0 (001A40F0)
// ScrField_IsTrue (out, ent): whether the field is there with a word other than 0
void ScrField_IsTrue_001A40F0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 001A40F0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001A40F1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001A40F5 push esi
    CallAt(c, R32(0x922214u), 0x001A40FC);  // 001A40F6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001A40FC add esp, 0x04
    if (c.eax != 0) {  // 001A4101 jz 0x001A4110
        Push(c, c.esi);  // 001A4103 push esi
        CallAt(c, 0x0011DB20, 0x001A4109);  // 001A4104 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001A4109 add esp, 0x04
        if (c.eax != 0) goto loc_001A4119;  // 001A410E jnz 0x001A4119
    }
    c.eax = R32(c.esp + 0x8u);  // 001A4110 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001A4114 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001A4117 pop esi
    return Ret(c);  // 001A4118 ret
loc_001A4119:
    Push(c, 0xB1812439u);  // 001A4119 push 0xB1812439
    c.ecx = c.eax;  // 001A411E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001A4125);  // 001A4120 call 0x0011DB70
    if (c.eax != 0) {  // 001A4127 jz 0x001A4138
        c.eax = R32(c.eax);  // 001A4129 mov eax, [eax]
        ua = c.eax;
        c.eax = R32(c.esp + 0x8u);  // 001A412D mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001A4131 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A4134 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001A4136 pop esi
        return Ret(c);  // 001A4137 ret
    }
    c.eax = 0u;  // 001A4138 xor eax, eax
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 001A413C mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001A4140 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A4143 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001A4145 pop esi
    return Ret(c);  // 001A4146 ret
}

// ScrField_InitZero_001A4150 (001A4150)
// ScrField_InitZero (ent): the same with 0 (a null object or entity field)
void ScrField_InitZero_001A4150(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001A4150 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001A4154 push esi
    Push(c, c.eax);  // 001A4155 push eax
    CallAt(c, 0x0011DB20, 0x001A415B);  // 001A4156 call 0x0011DB20
    c.esi = c.eax;  // 001A415B mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A415D add esp, 0x04
    if (c.esi == 0) {  // 001A4162 jnz 0x001A4169
        c.esi = 0x922E94u;  // 001A4164 mov esi, 0x922E94
    }
    Push(c, 0x3D130364u);  // 001A4169 push 0x3D130364
    c.ecx = c.esi;  // 001A416E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A4175);  // 001A4170 call 0x0011DB70
    if (c.eax == 0) {  // 001A4177 jnz 0x001A4186
        Push(c, c.eax);  // 001A4179 push eax
        Push(c, 0x3D130364u);  // 001A417A push 0x3D130364
        c.ecx = c.esi;  // 001A417F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A4186);  // 001A4181 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001A4186 pop esi
    return Ret(c);  // 001A4187 ret
}

// ScrField_IsTrue_001A4190 (001A4190)
// ScrField_IsTrue (out, ent): whether the field is there with a word other than 0
void ScrField_IsTrue_001A4190(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 001A4190 push esi
    c.esi = R32(c.esp + 0xCu);  // 001A4191 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001A4195 push esi
    CallAt(c, R32(0x922214u), 0x001A419C);  // 001A4196 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001A419C add esp, 0x04
    if (c.eax != 0) {  // 001A41A1 jz 0x001A41B0
        Push(c, c.esi);  // 001A41A3 push esi
        CallAt(c, 0x0011DB20, 0x001A41A9);  // 001A41A4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001A41A9 add esp, 0x04
        if (c.eax != 0) goto loc_001A41B9;  // 001A41AE jnz 0x001A41B9
    }
    c.eax = R32(c.esp + 0x8u);  // 001A41B0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001A41B4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001A41B7 pop esi
    return Ret(c);  // 001A41B8 ret
loc_001A41B9:
    Push(c, 0x3D130364u);  // 001A41B9 push 0x3D130364
    c.ecx = c.eax;  // 001A41BE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001A41C5);  // 001A41C0 call 0x0011DB70
    if (c.eax != 0) {  // 001A41C7 jz 0x001A41D8
        c.eax = R32(c.eax);  // 001A41C9 mov eax, [eax]
        ua = c.eax;
        c.eax = R32(c.esp + 0x8u);  // 001A41CD mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001A41D1 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A41D4 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001A41D6 pop esi
        return Ret(c);  // 001A41D7 ret
    }
    c.eax = 0u;  // 001A41D8 xor eax, eax
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 001A41DC mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001A41E0 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A41E3 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001A41E5 pop esi
    return Ret(c);  // 001A41E6 ret
}

// ScrField_InitZero_001A41F0 (001A41F0)
// ScrField_InitZero (ent): the same with 0 (a null object or entity field)
void ScrField_InitZero_001A41F0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001A41F0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001A41F4 push esi
    Push(c, c.eax);  // 001A41F5 push eax
    CallAt(c, 0x0011DB20, 0x001A41FB);  // 001A41F6 call 0x0011DB20
    c.esi = c.eax;  // 001A41FB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A41FD add esp, 0x04
    if (c.esi == 0) {  // 001A4202 jnz 0x001A4209
        c.esi = 0x922E94u;  // 001A4204 mov esi, 0x922E94
    }
    Push(c, 0x30248704u);  // 001A4209 push 0x30248704
    c.ecx = c.esi;  // 001A420E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A4215);  // 001A4210 call 0x0011DB70
    if (c.eax == 0) {  // 001A4217 jnz 0x001A4226
        Push(c, c.eax);  // 001A4219 push eax
        Push(c, 0x30248704u);  // 001A421A push 0x30248704
        c.ecx = c.esi;  // 001A421F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A4226);  // 001A4221 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001A4226 pop esi
    return Ret(c);  // 001A4227 ret
}

// ScrField_IsTrue_001A4230 (001A4230)
// ScrField_IsTrue (out, ent): whether the field is there with a word other than 0
void ScrField_IsTrue_001A4230(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 001A4230 push esi
    c.esi = R32(c.esp + 0xCu);  // 001A4231 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001A4235 push esi
    CallAt(c, R32(0x922214u), 0x001A423C);  // 001A4236 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001A423C add esp, 0x04
    if (c.eax != 0) {  // 001A4241 jz 0x001A4250
        Push(c, c.esi);  // 001A4243 push esi
        CallAt(c, 0x0011DB20, 0x001A4249);  // 001A4244 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001A4249 add esp, 0x04
        if (c.eax != 0) goto loc_001A4259;  // 001A424E jnz 0x001A4259
    }
    c.eax = R32(c.esp + 0x8u);  // 001A4250 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001A4254 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001A4257 pop esi
    return Ret(c);  // 001A4258 ret
loc_001A4259:
    Push(c, 0x30248704u);  // 001A4259 push 0x30248704
    c.ecx = c.eax;  // 001A425E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001A4265);  // 001A4260 call 0x0011DB70
    if (c.eax != 0) {  // 001A4267 jz 0x001A4278
        c.eax = R32(c.eax);  // 001A4269 mov eax, [eax]
        ua = c.eax;
        c.eax = R32(c.esp + 0x8u);  // 001A426D mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001A4271 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A4274 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001A4276 pop esi
        return Ret(c);  // 001A4277 ret
    }
    c.eax = 0u;  // 001A4278 xor eax, eax
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 001A427C mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001A4280 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A4283 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001A4285 pop esi
    return Ret(c);  // 001A4286 ret
}

// ScrField_InitString_001A4290 (001A4290)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_001A4290(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001A4290 mov eax, [esp+0x04]
    Push(c, c.eax);  // 001A4294 push eax
    CallAt(c, 0x0011DB20, 0x001A429A);  // 001A4295 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001A429A add esp, 0x04
    if (c.eax == 0) {  // 001A429F jnz 0x001A42A6
        c.eax = 0x922E94u;  // 001A42A1 mov eax, 0x922E94
    }
    Push(c, 0x12993A44u);  // 001A42A6 push 0x12993A44
    c.ecx = c.eax;  // 001A42AB mov ecx, eax
    CallAt(c, 0x001E4A20, 0x001A42B2);  // 001A42AD call 0x001E4A20
    return Ret(c);  // 001A42B2 ret
}

// ScrField_InitZero_001A42C0 (001A42C0)
// ScrField_InitZero (ent): the same with 0 (a null object or entity field)
void ScrField_InitZero_001A42C0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001A42C0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001A42C4 push esi
    Push(c, c.eax);  // 001A42C5 push eax
    CallAt(c, 0x0011DB20, 0x001A42CB);  // 001A42C6 call 0x0011DB20
    c.esi = c.eax;  // 001A42CB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A42CD add esp, 0x04
    if (c.esi == 0) {  // 001A42D2 jnz 0x001A42D9
        c.esi = 0x922E94u;  // 001A42D4 mov esi, 0x922E94
    }
    Push(c, 0x682EA6E9u);  // 001A42D9 push 0x682EA6E9
    c.ecx = c.esi;  // 001A42DE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A42E5);  // 001A42E0 call 0x0011DB70
    if (c.eax == 0) {  // 001A42E7 jnz 0x001A42F6
        Push(c, c.eax);  // 001A42E9 push eax
        Push(c, 0x682EA6E9u);  // 001A42EA push 0x682EA6E9
        c.ecx = c.esi;  // 001A42EF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A42F6);  // 001A42F1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001A42F6 pop esi
    return Ret(c);  // 001A42F7 ret
}

// ScrField_IsTrue_001A4300 (001A4300)
// ScrField_IsTrue (out, ent): whether the field is there with a word other than 0
void ScrField_IsTrue_001A4300(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 001A4300 push esi
    c.esi = R32(c.esp + 0xCu);  // 001A4301 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001A4305 push esi
    CallAt(c, R32(0x922214u), 0x001A430C);  // 001A4306 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001A430C add esp, 0x04
    if (c.eax != 0) {  // 001A4311 jz 0x001A4320
        Push(c, c.esi);  // 001A4313 push esi
        CallAt(c, 0x0011DB20, 0x001A4319);  // 001A4314 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001A4319 add esp, 0x04
        if (c.eax != 0) goto loc_001A4329;  // 001A431E jnz 0x001A4329
    }
    c.eax = R32(c.esp + 0x8u);  // 001A4320 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001A4324 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001A4327 pop esi
    return Ret(c);  // 001A4328 ret
loc_001A4329:
    Push(c, 0x682EA6E9u);  // 001A4329 push 0x682EA6E9
    c.ecx = c.eax;  // 001A432E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001A4335);  // 001A4330 call 0x0011DB70
    if (c.eax != 0) {  // 001A4337 jz 0x001A4348
        c.eax = R32(c.eax);  // 001A4339 mov eax, [eax]
        ua = c.eax;
        c.eax = R32(c.esp + 0x8u);  // 001A433D mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001A4341 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A4344 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001A4346 pop esi
        return Ret(c);  // 001A4347 ret
    }
    c.eax = 0u;  // 001A4348 xor eax, eax
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 001A434C mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001A4350 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A4353 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001A4355 pop esi
    return Ret(c);  // 001A4356 ret
}

// ScrField_InitZero_001A4360 (001A4360)
// ScrField_InitZero (ent): the same with 0 (a null object or entity field)
void ScrField_InitZero_001A4360(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001A4360 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001A4364 push esi
    Push(c, c.eax);  // 001A4365 push eax
    CallAt(c, 0x0011DB20, 0x001A436B);  // 001A4366 call 0x0011DB20
    c.esi = c.eax;  // 001A436B mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A436D add esp, 0x04
    if (c.esi == 0) {  // 001A4372 jnz 0x001A4379
        c.esi = 0x922E94u;  // 001A4374 mov esi, 0x922E94
    }
    Push(c, 0x9A7145F5u);  // 001A4379 push 0x9A7145F5
    c.ecx = c.esi;  // 001A437E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A4385);  // 001A4380 call 0x0011DB70
    if (c.eax == 0) {  // 001A4387 jnz 0x001A4396
        Push(c, c.eax);  // 001A4389 push eax
        Push(c, 0x9A7145F5u);  // 001A438A push 0x9A7145F5
        c.ecx = c.esi;  // 001A438F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A4396);  // 001A4391 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001A4396 pop esi
    return Ret(c);  // 001A4397 ret
}

// ScrField_IsTrue_001A43A0 (001A43A0)
// ScrField_IsTrue (out, ent): whether the field is there with a word other than 0
void ScrField_IsTrue_001A43A0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 001A43A0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001A43A1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001A43A5 push esi
    CallAt(c, R32(0x922214u), 0x001A43AC);  // 001A43A6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001A43AC add esp, 0x04
    if (c.eax != 0) {  // 001A43B1 jz 0x001A43C0
        Push(c, c.esi);  // 001A43B3 push esi
        CallAt(c, 0x0011DB20, 0x001A43B9);  // 001A43B4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001A43B9 add esp, 0x04
        if (c.eax != 0) goto loc_001A43C9;  // 001A43BE jnz 0x001A43C9
    }
    c.eax = R32(c.esp + 0x8u);  // 001A43C0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001A43C4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001A43C7 pop esi
    return Ret(c);  // 001A43C8 ret
loc_001A43C9:
    Push(c, 0x9A7145F5u);  // 001A43C9 push 0x9A7145F5
    c.ecx = c.eax;  // 001A43CE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001A43D5);  // 001A43D0 call 0x0011DB70
    if (c.eax != 0) {  // 001A43D7 jz 0x001A43E8
        c.eax = R32(c.eax);  // 001A43D9 mov eax, [eax]
        ua = c.eax;
        c.eax = R32(c.esp + 0x8u);  // 001A43DD mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001A43E1 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A43E4 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001A43E6 pop esi
        return Ret(c);  // 001A43E7 ret
    }
    c.eax = 0u;  // 001A43E8 xor eax, eax
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 001A43EC mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001A43F0 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A43F3 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001A43F5 pop esi
    return Ret(c);  // 001A43F6 ret
}

// ScrField_InitZero_001A4400 (001A4400)
// ScrField_InitZero (ent): the same with 0 (a null object or entity field)
void ScrField_InitZero_001A4400(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001A4400 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001A4404 push esi
    Push(c, c.eax);  // 001A4405 push eax
    CallAt(c, 0x0011DB20, 0x001A440B);  // 001A4406 call 0x0011DB20
    c.esi = c.eax;  // 001A440B mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A440D add esp, 0x04
    if (c.esi == 0) {  // 001A4412 jnz 0x001A4419
        c.esi = 0x922E94u;  // 001A4414 mov esi, 0x922E94
    }
    Push(c, 0x230139DEu);  // 001A4419 push 0x230139DE
    c.ecx = c.esi;  // 001A441E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A4425);  // 001A4420 call 0x0011DB70
    if (c.eax == 0) {  // 001A4427 jnz 0x001A4436
        Push(c, c.eax);  // 001A4429 push eax
        Push(c, 0x230139DEu);  // 001A442A push 0x230139DE
        c.ecx = c.esi;  // 001A442F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A4436);  // 001A4431 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001A4436 pop esi
    return Ret(c);  // 001A4437 ret
}

// ScrField_IsTrue_001A4440 (001A4440)
// ScrField_IsTrue (out, ent): whether the field is there with a word other than 0
void ScrField_IsTrue_001A4440(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 001A4440 push esi
    c.esi = R32(c.esp + 0xCu);  // 001A4441 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001A4445 push esi
    CallAt(c, R32(0x922214u), 0x001A444C);  // 001A4446 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001A444C add esp, 0x04
    if (c.eax != 0) {  // 001A4451 jz 0x001A4460
        Push(c, c.esi);  // 001A4453 push esi
        CallAt(c, 0x0011DB20, 0x001A4459);  // 001A4454 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001A4459 add esp, 0x04
        if (c.eax != 0) goto loc_001A4469;  // 001A445E jnz 0x001A4469
    }
    c.eax = R32(c.esp + 0x8u);  // 001A4460 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001A4464 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001A4467 pop esi
    return Ret(c);  // 001A4468 ret
loc_001A4469:
    Push(c, 0x230139DEu);  // 001A4469 push 0x230139DE
    c.ecx = c.eax;  // 001A446E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001A4475);  // 001A4470 call 0x0011DB70
    if (c.eax != 0) {  // 001A4477 jz 0x001A4488
        c.eax = R32(c.eax);  // 001A4479 mov eax, [eax]
        ua = c.eax;
        c.eax = R32(c.esp + 0x8u);  // 001A447D mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001A4481 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A4484 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001A4486 pop esi
        return Ret(c);  // 001A4487 ret
    }
    c.eax = 0u;  // 001A4488 xor eax, eax
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 001A448C mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001A4490 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A4493 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001A4495 pop esi
    return Ret(c);  // 001A4496 ret
}

// ScrField_InitZero_001A44A0 (001A44A0)
// ScrField_InitZero (ent): the same with 0 (a null object or entity field)
void ScrField_InitZero_001A44A0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001A44A0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001A44A4 push esi
    Push(c, c.eax);  // 001A44A5 push eax
    CallAt(c, 0x0011DB20, 0x001A44AB);  // 001A44A6 call 0x0011DB20
    c.esi = c.eax;  // 001A44AB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A44AD add esp, 0x04
    if (c.esi == 0) {  // 001A44B2 jnz 0x001A44B9
        c.esi = 0x922E94u;  // 001A44B4 mov esi, 0x922E94
    }
    Push(c, 0x9DC74345u);  // 001A44B9 push 0x9DC74345
    c.ecx = c.esi;  // 001A44BE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A44C5);  // 001A44C0 call 0x0011DB70
    if (c.eax == 0) {  // 001A44C7 jnz 0x001A44D6
        Push(c, c.eax);  // 001A44C9 push eax
        Push(c, 0x9DC74345u);  // 001A44CA push 0x9DC74345
        c.ecx = c.esi;  // 001A44CF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A44D6);  // 001A44D1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001A44D6 pop esi
    return Ret(c);  // 001A44D7 ret
}

// ScrField_IsTrue_001A44E0 (001A44E0)
// ScrField_IsTrue (out, ent): whether the field is there with a word other than 0
void ScrField_IsTrue_001A44E0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 001A44E0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001A44E1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001A44E5 push esi
    CallAt(c, R32(0x922214u), 0x001A44EC);  // 001A44E6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001A44EC add esp, 0x04
    if (c.eax != 0) {  // 001A44F1 jz 0x001A4500
        Push(c, c.esi);  // 001A44F3 push esi
        CallAt(c, 0x0011DB20, 0x001A44F9);  // 001A44F4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001A44F9 add esp, 0x04
        if (c.eax != 0) goto loc_001A4509;  // 001A44FE jnz 0x001A4509
    }
    c.eax = R32(c.esp + 0x8u);  // 001A4500 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001A4504 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001A4507 pop esi
    return Ret(c);  // 001A4508 ret
loc_001A4509:
    Push(c, 0x9DC74345u);  // 001A4509 push 0x9DC74345
    c.ecx = c.eax;  // 001A450E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001A4515);  // 001A4510 call 0x0011DB70
    if (c.eax != 0) {  // 001A4517 jz 0x001A4528
        c.eax = R32(c.eax);  // 001A4519 mov eax, [eax]
        ua = c.eax;
        c.eax = R32(c.esp + 0x8u);  // 001A451D mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001A4521 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A4524 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001A4526 pop esi
        return Ret(c);  // 001A4527 ret
    }
    c.eax = 0u;  // 001A4528 xor eax, eax
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 001A452C mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001A4530 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A4533 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001A4535 pop esi
    return Ret(c);  // 001A4536 ret
}

// Sys_GetEvent (00222F20): the next queued event (64 at 0x95E800, 0x18 bytes) copied to edi; else an empty one
// stamped with the time (Sys_Milliseconds); edi returned (in: EDI)
void Sys_GetEvent(X86Context& c) {
    c.eax = R32(0x95EE04u);  // 00222F20 mov eax, [0x0095EE04]
    c.ecx = R32(0x95E7F4u);  // 00222F25 mov ecx, [0x0095E7F4]
    c.esp = c.esp - 0x18u;  // 00222F2B sub esp, 0x18
    if (int32_t(c.ecx) > int32_t(c.eax)) {  // 00222F30 jle 0x00222F70
        c.eax = c.eax + 1u;  // 00222F32 inc eax
        W32(0x95EE04u, c.eax);  // 00222F33 mov [0x0095EE04], eax
        c.eax = c.eax - 1u;  // 00222F38 dec eax
        c.eax = c.eax & 0x3Fu;  // 00222F39 and eax, 0x3F
        c.eax = c.eax + c.eax * 2;  // 00222F3C lea eax, [eax+eax*2]
        c.ecx = c.eax * 8 + 0x95E800u;  // 00222F3F lea ecx, [eax*8+0x95E800]
        c.eax = R32(c.ecx);  // 00222F46 mov eax, [ecx]
        c.edx = c.edi;  // 00222F48 mov edx, edi
        W32(c.edx, c.eax);  // 00222F4A mov [edx], eax
        c.eax = R32(c.ecx + 0x4u);  // 00222F4C mov eax, [ecx+0x04]
        W32(c.edx + 0x4u, c.eax);  // 00222F4F mov [edx+0x04], eax
        c.eax = R32(c.ecx + 0x8u);  // 00222F52 mov eax, [ecx+0x08]
        W32(c.edx + 0x8u, c.eax);  // 00222F55 mov [edx+0x08], eax
        c.eax = R32(c.ecx + 0xCu);  // 00222F58 mov eax, [ecx+0x0C]
        W32(c.edx + 0xCu, c.eax);  // 00222F5B mov [edx+0x0C], eax
        c.eax = R32(c.ecx + 0x10u);  // 00222F5E mov eax, [ecx+0x10]
        W32(c.edx + 0x10u, c.eax);  // 00222F61 mov [edx+0x10], eax
        c.ecx = R32(c.ecx + 0x14u);  // 00222F64 mov ecx, [ecx+0x14]
        W32(c.edx + 0x14u, c.ecx);  // 00222F67 mov [edx+0x14], ecx
        c.eax = c.edi;  // 00222F6A mov eax, edi
        c.esp = c.esp + 0x18u;  // 00222F6C add esp, 0x18
        return Ret(c);  // 00222F6F ret
    }
    Push(c, c.ebx);  // 00222F70 push ebx
    Push(c, c.ebp);  // 00222F71 push ebp
    Push(c, c.esi);  // 00222F72 push esi
    c.esi = 0u;  // 00222F73 xor esi, esi
    W32(c.esp + 0xCu, c.esi);  // 00222F75 mov [esp+0x0C], esi
    c.ebx = c.esi;  // 00222F79 mov ebx, esi
    c.ebp = c.esi;  // 00222F7B mov ebp, esi
    CallAt(c, 0x002B1CA0, 0x00222F82);  // 00222F7D call 0x002B1CA0
    c.edx = c.edi;  // 00222F82 mov edx, edi
    W32(c.edx, c.eax);  // 00222F84 mov [edx], eax
    W32(c.edx + 0x4u, c.esi);  // 00222F86 mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.ebx);  // 00222F89 mov [edx+0x08], ebx
    W32(c.edx + 0xCu, c.ebp);  // 00222F8C mov [edx+0x0C], ebp
    c.eax = c.esi;  // 00222F8F mov eax, esi
    W32(c.edx + 0x10u, c.eax);  // 00222F91 mov [edx+0x10], eax
    W32(c.edx + 0x14u, c.esi);  // 00222F94 mov [edx+0x14], esi
    c.esi = Pop(c);  // 00222F97 pop esi
    c.ebp = Pop(c);  // 00222F98 pop ebp
    c.ebx = Pop(c);  // 00222F99 pop ebx
    c.eax = c.edi;  // 00222F9A mov eax, edi
    c.esp = c.esp + 0x18u;  // 00222F9C add esp, 0x18
    return Ret(c);  // 00222F9F ret
}

// Sys_QueEvent (00222FA0): (time in EAX): Q3's Sys_QueEvent; a full queue drops (and Z_Frees) the oldest event.
void Sys_QueEvent(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x95E7F4u);  // 00222FA0 mov ecx, [0x0095E7F4]
    c.edx = R32(0x95EE04u);  // 00222FA6 mov edx, [0x0095EE04]
    Push(c, c.esi);  // 00222FAC push esi
    Push(c, c.edi);  // 00222FAD push edi
    c.edi = c.eax;  // 00222FAE mov edi, eax
    c.eax = c.ecx;  // 00222FB0 mov eax, ecx
    c.eax = c.eax & 0x3Fu;  // 00222FB2 and eax, 0x3F
    c.ecx = c.ecx - c.edx;  // 00222FB5 sub ecx, edx
    ua = c.ecx; ub = 0x40u;
    c.esi = c.eax + c.eax * 2;  // 00222FBA lea esi, [eax+eax*2]
    c.esi = c.esi * 8 + 0x95E800u;  // 00222FBD lea esi, [esi*8+0x95E800]
    if (int32_t(ua) >= int32_t(ub)) {  // 00222FC4 jl 0x00222FDC
        c.eax = R32(c.esi + 0x14u);  // 00222FC6 mov eax, [esi+0x14]
        if (c.eax != 0) {  // 00222FCB jz 0x00222FD6
            Push(c, c.eax);  // 00222FCD push eax
            CallAt(c, 0x000428D0, 0x00222FD3);  // 00222FCE call 0x000428D0
            c.esp = c.esp + 0x4u;  // 00222FD3 add esp, 0x04
        }
        W32(0x95EE04u, R32(0x95EE04u) + 1u);  // 00222FD6 inc [0x0095EE04]
    }
    c.ecx = R32(0x95E7F4u);  // 00222FDC mov ecx, [0x0095E7F4]
    c.ecx = c.ecx + 1u;  // 00222FE2 inc ecx
    ua = c.edi;
    W32(0x95E7F4u, c.ecx);  // 00222FE5 mov [0x0095E7F4], ecx
    if (ua == 0) {  // 00222FEB jnz 0x00222FF4
        CallAt(c, 0x002B1CA0, 0x00222FF2);  // 00222FED call 0x002B1CA0
        c.edi = c.eax;  // 00222FF2 mov edi, eax
    }
    c.eax = R32(c.esp + 0xCu);  // 00222FF4 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x10u);  // 00222FF8 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 00222FFC mov edx, [esp+0x14]
    W32(c.esi + 0x4u, c.eax);  // 00223000 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x18u);  // 00223003 mov eax, [esp+0x18]
    W32(c.esi + 0x8u, c.ecx);  // 00223007 mov [esi+0x08], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0022300A mov ecx, [esp+0x1C]
    W32(c.esi, c.edi);  // 0022300E mov [esi], edi
    c.edi = Pop(c);  // 00223010 pop edi
    W32(c.esi + 0xCu, c.edx);  // 00223011 mov [esi+0x0C], edx
    W32(c.esi + 0x10u, c.eax);  // 00223014 mov [esi+0x10], eax
    W32(c.esi + 0x14u, c.ecx);  // 00223017 mov [esi+0x14], ecx
    c.esi = Pop(c);  // 0022301A pop esi
    return Ret(c);  // 0022301B ret
}

// FS_ReadItems (00223020): eax items of the argument's size read from file edx into ecx (FS_Read) (in: EAX)
void FS_ReadItems(X86Context& c) {
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esp + 0x4u)));  // 00223020 imul eax, [esp+0x04]
    Push(c, c.ecx);  // 00223025 push ecx
    Push(c, c.eax);  // 00223026 push eax
    Push(c, c.edx);  // 00223027 push edx
    CallAt(c, 0x00297AF0, 0x0022302D);  // 00223028 call 0x00297AF0
    c.esp = c.esp + 0xCu;  // 0022302D add esp, 0x0C
    return Ret(c);  // 00223030 ret
}

// FS_DirectoryHasFiles (00223040): 1 when the directory (path in eax, "%s\*") holds a file or a subdirectory other
// than ".", ".." and "CVS" (FindFirstFile, FindNextFile); that early return leaves the find handle open; 0 after
// FindClose otherwise
void FS_DirectoryHasFiles(X86Context& c) {
    c.esp = c.esp - 0x1C0u;  // 00223040 sub esp, 0x1C0
    Push(c, c.esi);  // 00223046 push esi
    Push(c, c.edi);  // 00223047 push edi
    Push(c, c.eax);  // 00223048 push eax
    Push(c, 0x83CAC8u);  // 00223049 push 0x83CAC8
    c.esi = 0x80u;  // 0022304E mov esi, 0x80
    c.edi = c.esp + 0x150u;  // 00223053 lea edi, [esp+0x150]
    CallAt(c, 0x002A9460, 0x0022305F);  // 0022305A call 0x002A9460
    c.esp = c.esp + 0x8u;  // 0022305F add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00223062 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00223066 push ecx
    c.edx = c.edi;  // 00223067 mov edx, edi
    Push(c, c.edx);  // 00223069 push edx
    CallAt(c, 0x001E79AD, 0x0022306F);  // 0022306A call 0x001E79AD
    c.esi = c.eax;  // 0022306F mov esi, eax
    if (c.esi == 0xFFFFFFFFu) goto loc_002230E3;  // 00223074 jz 0x002230E3
loc_00223076:
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x10u) == 0) goto loc_002230EE;  // 0022307B jz 0x002230EE
    Push(c, 0x1869Fu);  // 0022307D push 0x1869F
    c.eax = c.esp + 0x38u;  // 00223082 lea eax, [esp+0x38]
    Push(c, 0x82D700u);  // 00223086 push 0x82D700
    Push(c, c.eax);  // 0022308B push eax
    CallAt(c, 0x000441C0, 0x00223091);  // 0022308C call 0x000441C0
    c.esp = c.esp + 0xCu;  // 00223091 add esp, 0x0C
    if (c.eax == 0) goto loc_002230CE;  // 00223096 jz 0x002230CE
    Push(c, 0x1869Fu);  // 00223098 push 0x1869F
    c.ecx = c.esp + 0x38u;  // 0022309D lea ecx, [esp+0x38]
    Push(c, 0x8380A4u);  // 002230A1 push 0x8380A4
    Push(c, c.ecx);  // 002230A6 push ecx
    CallAt(c, 0x000441C0, 0x002230AC);  // 002230A7 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002230AC add esp, 0x0C
    if (c.eax == 0) goto loc_002230CE;  // 002230B1 jz 0x002230CE
    Push(c, 0x1869Fu);  // 002230B3 push 0x1869F
    c.edx = c.esp + 0x38u;  // 002230B8 lea edx, [esp+0x38]
    Push(c, 0x83CAC4u);  // 002230BC push 0x83CAC4
    Push(c, c.edx);  // 002230C1 push edx
    CallAt(c, 0x000441C0, 0x002230C7);  // 002230C2 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002230C7 add esp, 0x0C
    if (c.eax != 0) goto loc_002230EE;  // 002230CC jnz 0x002230EE
loc_002230CE:
    c.eax = c.esp + 0x8u;  // 002230CE lea eax, [esp+0x08]
    Push(c, c.eax);  // 002230D2 push eax
    Push(c, c.esi);  // 002230D3 push esi
    CallAt(c, 0x001E7ABA, 0x002230D9);  // 002230D4 call 0x001E7ABA
    if (c.eax != 0) goto loc_00223076;  // 002230DB jnz 0x00223076
    Push(c, c.esi);  // 002230DD push esi
    CallAt(c, 0x001E7B0B, 0x002230E3);  // 002230DE call 0x001E7B0B
loc_002230E3:
    c.edi = Pop(c);  // 002230E3 pop edi
    c.eax = 0u;  // 002230E4 xor eax, eax
    c.esi = Pop(c);  // 002230E6 pop esi
    c.esp = c.esp + 0x1C0u;  // 002230E7 add esp, 0x1C0
    return Ret(c);  // 002230ED ret
loc_002230EE:
    c.edi = Pop(c);  // 002230EE pop edi
    c.eax = 0x1u;  // 002230EF mov eax, 0x01
    c.esi = Pop(c);  // 002230F4 pop esi
    c.esp = c.esp + 0x1C0u;  // 002230F5 add esp, 0x1C0
    return Ret(c);  // 002230FB ret
}

// VehNode_Alloc (002490C0): a new reset vehicle node from the pool at 0x00988520; g_numVehNodes counts it.
void VehNode_Alloc(X86Context& c) {
    Push(c, c.esi);  // 002490C0 push esi
    c.esi = 0x988520u;  // 002490C1 mov esi, 0x988520
    CallAt(c, 0x00248F70, 0x002490CB);  // 002490C6 call 0x00248F70
    c.esi = c.eax;  // 002490CB mov esi, eax
    c.ecx = c.esi;  // 002490CD mov ecx, esi
    CallAt(c, 0x0011D660, 0x002490D4);  // 002490CF call 0x0011D660
    c.ecx = c.esi + 0x4u;  // 002490D4 lea ecx, [esi+0x04]
    CallAt(c, 0x0011D660, 0x002490DC);  // 002490D7 call 0x0011D660
    c.edx = R32(c.esi + 0x3Cu);  // 002490DC mov edx, [esi+0x3C]
    LoadSS(c, 0, R32(0x83EB34u));  // 002490DF movss xmm0, dword ptr [0x0083EB34]
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 002490E7 movss [esi+0x08], xmm0
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 002490EC movss [esi+0x0C], xmm0
    c.xmm[0] = X86Xmm{};  // 002490F1 xorps xmm0, xmm0
    c.edx = c.edx & 0xCFFFFFFFu;  // 002490F4 and edx, 0xCFFFFFFF
    W32(c.esi + 0x3Cu, c.edx);  // 002490FA mov [esi+0x3C], edx
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 002490FD movss [esi+0x1C], xmm0
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 00249102 movss [esi+0x18], xmm0
    W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 00249107 movss [esi+0x14], xmm0
    W32(c.esi + 0x28u, c.xmm[0].u[0]);  // 0024910C movss [esi+0x28], xmm0
    W32(c.esi + 0x24u, c.xmm[0].u[0]);  // 00249111 movss [esi+0x24], xmm0
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 00249116 movss [esi+0x20], xmm0
    LoadSS(c, 1, R32(0x8DB094u));  // 0024911B movss xmm1, dword ptr [0x008DB094]
    W32(c.esi + 0x2Cu, c.xmm[1].u[0]);  // 00249123 movss [esi+0x2C], xmm1
    LoadSS(c, 1, R32(0x8DB098u));  // 00249128 movss xmm1, dword ptr [0x008DB098]
    c.eax = c.edx;  // 00249130 mov eax, edx
    c.eax = c.eax | 0xFFFFFFFu;  // 00249132 or eax, 0xFFFFFFF
    W32(c.esi + 0x30u, c.xmm[1].u[0]);  // 00249137 movss [esi+0x30], xmm1
    LoadSS(c, 1, R32(0x8DB09Cu));  // 0024913C movss xmm1, dword ptr [0x008DB09C]
    W32(c.esi + 0x3Cu, c.eax);  // 00249144 mov [esi+0x3C], eax
    W32(0x94D4D8u, R32(0x94D4D8u) + 1u);  // 00249147 inc [0x0094D4D8]
    W32(c.esi + 0x34u, c.xmm[1].u[0]);  // 0024914D movss [esi+0x34], xmm1
    W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 00249152 movss [esi+0x38], xmm0
    c.eax = c.esi;  // 00249157 mov eax, esi
    c.esi = Pop(c);  // 00249159 pop esi
    return Ret(c);  // 0024915A ret
}

// Angles2Normalize180 (002789F0)
// Angles2Normalize180: the pitch and yaw (esi) made relative to the view's 0x00972c10 and wrapped into [-180, 180];
// ecx the yaw's raw difference
void Angles2Normalize180(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.ecx);  // 002789F0 push ecx
    c.eax = R32(c.esi);  // 002789F1 mov eax, [esi]
    W32(c.esp, c.eax);  // 002789F3 mov [esp], eax
    x87_push(c, double(F(c.esp)));  // 002789F6 fld [esp]
    { uint32_t ea = (uint32_t)(0x972C10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002789F9 fsub [0x00972C10]
    { uint32_t ea = (uint32_t)(0x83ED40u); x87_push(c, kernel::G<double>(ea)); }  // 002789FF fld [0x0083ED40]
    CallAt(c, 0x0033ACDA, 0x00278A0A);  // 00278A05 call 0x0033ACDA
    FstpF(c, c.esp);  // 00278A0A fstp [esp]
    x87_push(c, double(F(c.esp)));  // 00278A0D fld [esp]
    FstpF(c, c.esp);  // 00278A10 fstp [esp]
    x87_push(c, double(F(0x83EB60u)));  // 00278A13 fld [0x0083EB60]
    LoadSS(c, 0, R32(c.esp));  // 00278A19 movss xmm0, dword ptr [esp]
    x87_push(c, double(F(c.esp)));  // 00278A1E fld [esp]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00278A21 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00278A23 fstp st0
    if (da > db) {  // 00278A25 jbe 0x00278A2F
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 00278A27 subss xmm0, [0x0083EBCC]
    }
    LoadSS(c, 1, R32(0x83EBD0u));  // 00278A2F movss xmm1, dword ptr [0x0083EBD0]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00278A3A jbe 0x00278A44
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBCCu));  // 00278A3C addss xmm0, [0x0083EBCC]
    }
    c.ecx = R32(c.esi + 0x4u);  // 00278A44 mov ecx, [esi+0x04]
    W32(c.esp, c.ecx);  // 00278A47 mov [esp], ecx
    x87_push(c, double(F(c.esp)));  // 00278A4A fld [esp]
    W32(c.esi, c.xmm[0].u[0]);  // 00278A4D movss [esi], xmm0
    { uint32_t ea = (uint32_t)(0x972C14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00278A51 fsub [0x00972C14]
    { uint32_t ea = (uint32_t)(0x83ED40u); x87_push(c, kernel::G<double>(ea)); }  // 00278A57 fld [0x0083ED40]
    CallAt(c, 0x0033ACDA, 0x00278A62);  // 00278A5D call 0x0033ACDA
    FstpF(c, c.esp);  // 00278A62 fstp [esp]
    x87_push(c, double(F(c.esp)));  // 00278A65 fld [esp]
    FstpF(c, c.esp);  // 00278A68 fstp [esp]
    x87_push(c, double(F(0x83EB60u)));  // 00278A6B fld [0x0083EB60]
    LoadSS(c, 0, R32(c.esp));  // 00278A71 movss xmm0, dword ptr [esp]
    x87_push(c, double(F(c.esp)));  // 00278A76 fld [esp]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00278A79 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00278A7B fstp st0
    if (da > db) {  // 00278A7D jbe 0x00278A87
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 00278A7F subss xmm0, [0x0083EBCC]
    }
    LoadSS(c, 1, R32(0x83EBD0u));  // 00278A87 movss xmm1, dword ptr [0x0083EBD0]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00278A92 jbe 0x00278A9C
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBCCu));  // 00278A94 addss xmm0, [0x0083EBCC]
    }
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 00278A9C movss [esi+0x04], xmm0
    c.ecx = Pop(c);  // 00278AA1 pop ecx
    return Ret(c);  // 00278AA2 ret
}

// Pak_FindZoneToUnload (0028E3E0)
// Pak_FindZoneToUnload: of the pak's zone records (list at +0x368, its head node +0x36c; the walk stops at a record
// with no next) the memory context (the record's +0x78, found by its id +0x74 with MemContext_FindById over
// 0x0095f638 the first time) of highest priority (Zone_UpdatePriority; 0 for a context with more than one
// reference, +0x2c), above 0; 0 when none. ecx the best priority's bits, edx and xmm0..xmm3 as the last priority leaves
// them
void Pak_FindZoneToUnload(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0028E3E0 push ecx
    c.xmm[0] = X86Xmm{};  // 0028E3E1 xorps xmm0, xmm0
    Push(c, c.ebx);  // 0028E3E4 push ebx
    Push(c, c.esi);  // 0028E3E5 push esi
    c.esi = R32(c.eax + 0x368u);  // 0028E3E6 mov esi, [eax+0x368]
    c.ebx = 0u;  // 0028E3EC xor ebx, ebx
    ua = c.esi;
    Push(c, c.edi);  // 0028E3F0 push edi
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0028E3F1 movss [esp+0x0C], xmm0
    if (ua != 0) {  // 0028E3F7 jz 0x0028E3FD
        c.edi = R32(c.esi);  // 0028E3F9 mov edi, [esi]
        goto loc_0028E3FF;  // 0028E3FB jmp 0x0028E3FF
    }
    c.edi = 0u;  // 0028E3FD xor edi, edi
loc_0028E3FF:
    c.eax = c.eax + 0x36Cu;  // 0028E3FF add eax, 0x36C
    if (c.esi == c.eax) goto loc_0028E451;  // 0028E406 jz 0x0028E451
    if (c.edi == 0) goto loc_0028E451;  // 0028E40A jz 0x0028E451
    // 0028E40C lea esp, [esp] (filler)
loc_0028E410:
    c.eax = R32(c.esi + 0x78u);  // 0028E410 mov eax, [esi+0x78]
    if (c.eax == 0) {  // 0028E415 jnz 0x0028E429
        c.eax = R32(c.esi + 0x74u);  // 0028E417 mov eax, [esi+0x74]
        c.ecx = R32(0x95F638u);  // 0028E41A mov ecx, [0x0095F638]
        Push(c, c.eax);  // 0028E420 push eax
        CallAt(c, 0x0028E550, 0x0028E426);  // 0028E421 call 0x0028E550
        W32(c.esi + 0x78u, c.eax);  // 0028E426 mov [esi+0x78], eax
    }
    c.ecx = R32(c.esi + 0x78u);  // 0028E429 mov ecx, [esi+0x78]
    CallAt(c, 0x0028C870, 0x0028E431);  // 0028E42C call 0x0028C870
    if (R32(c.ecx + 0x2Cu) > 0x1u) {  // 0028E435 jbe 0x0028E43A
        c.xmm[0] = X86Xmm{};  // 0028E437 xorps xmm0, xmm0
    }
    if (c.xmm[0].f[0] > F(c.esp + 0xCu)) {  // 0028E43F jbe 0x0028E449
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0028E441 movss [esp+0x0C], xmm0
        c.ebx = c.ecx;  // 0028E447 mov ebx, ecx
    }
    c.esi = c.edi;  // 0028E449 mov esi, edi
    c.edi = R32(c.edi);  // 0028E44B mov edi, [edi]
    if (c.edi != 0) goto loc_0028E410;  // 0028E44F jnz 0x0028E410
loc_0028E451:
    c.edi = Pop(c);  // 0028E451 pop edi
    c.esi = Pop(c);  // 0028E452 pop esi
    c.eax = c.ebx;  // 0028E453 mov eax, ebx
    c.ebx = Pop(c);  // 0028E455 pop ebx
    c.ecx = Pop(c);  // 0028E456 pop ecx
    return Ret(c);  // 0028E457 ret
}

// Pak_FindNextZoneToLoad (0028E460)
// Pak_FindNextZoneToLoad: the pak's (ebx) next zone to load from its search list (the pak's +0x18 list +0x10: count,
// addresses): of the zones with no slot, an empty slot or one in state 3, the one of the smallest priority (starting
// from 0x0082eed0; Zone_UpdatePriority); at an equal priority the new zone wins when it is its own first unloaded
// child and the best so far is not. When the best has a slot in state 0 it is the answer, else its first unloaded
// child, or itself when it has none; 0 when there is none. ecx the best (its frame slot popped), eax, edx and
// xmm0..xmm4 as the game leaves them
void Pak_FindNextZoneToLoad(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0028E460 push ecx
    c.eax = R32(c.ebx + 0x18u);  // 0028E461 mov eax, [ebx+0x18]
    c.ecx = R32(c.eax + 0x10u);  // 0028E464 mov ecx, [eax+0x10]
    LoadSS(c, 4, R32(0x82EED0u));  // 0028E467 movss xmm4, dword ptr [0x0082EED0]
    Push(c, c.ebp);  // 0028E46F push ebp
    c.eax = c.eax + 0x10u;  // 0028E470 add eax, 0x10
    Push(c, c.esi);  // 0028E473 push esi
    c.esi = 0u;  // 0028E474 xor esi, esi
    c.ebp = 0u;  // 0028E476 xor ebp, ebp
    ua = c.ecx;
    W32(c.esp + 0x8u, c.esi);  // 0028E47A mov [esp+0x08], esi
    if (int32_t(ua) == 0) goto loc_0028E514;  // 0028E47E jbe 0x0028E514
    Push(c, c.edi);  // 0028E484 push edi
loc_0028E485:
    ua = c.ebp; ub = R32(c.eax);
    c.ecx = c.ebp;  // 0028E487 mov ecx, ebp
    if (ua >= ub) {  // 0028E489 jb 0x0028E48D
        c.ecx = 0u;  // 0028E48B xor ecx, ecx
    }
    c.eax = R32(c.eax + 0x4u);  // 0028E48D mov eax, [eax+0x04]
    c.edi = R32(c.eax + c.ecx * 4);  // 0028E490 mov edi, [eax+ecx*4]
    c.eax = R32(c.edi + 0x28u);  // 0028E493 mov eax, [edi+0x28]
    if (c.eax == 0xFFFFFFFFu) goto loc_0028E4B1;  // 0028E499 jz 0x0028E4B1
    c.eax = R32(c.ebx + c.eax * 4 + 0x38u);  // 0028E49B mov eax, [ebx+eax*4+0x38]
    if (c.eax == 0) goto loc_0028E4B1;  // 0028E4A1 jz 0x0028E4B1
    SetLow8(c.eax, (R32(c.eax + 0xDCu) == 0x3u) ? 1u : 0u);  // 0028E4AA setz al
    if ((c.eax & 0xFF) == 0) goto loc_0028E4FD;  // 0028E4AF jz 0x0028E4FD
loc_0028E4B1:
    if (c.esi == 0) goto loc_0028E4EB;  // 0028E4B3 jz 0x0028E4EB
    c.ecx = c.edi;  // 0028E4B5 mov ecx, edi
    CallAt(c, 0x0028C870, 0x0028E4BC);  // 0028E4B7 call 0x0028C870
    if (c.xmm[4].f[0] > c.xmm[0].f[0]) goto loc_0028E4EB;  // 0028E4BF jnbe 0x0028E4EB
    CallAt(c, 0x0028C870, 0x0028E4C6);  // 0028E4C1 call 0x0028C870
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[4].f[0]));  // 0028E4C9 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0028E4FD;  // 0028E4CD jp 0x0028E4FD
    Push(c, c.ebx);  // 0028E4CF push ebx
    c.esi = c.edi;  // 0028E4D0 mov esi, edi
    CallAt(c, 0x0028C820, 0x0028E4D7);  // 0028E4D2 call 0x0028C820
    if (c.eax != c.edi) goto loc_0028E4F9;  // 0028E4D9 jnz 0x0028E4F9
    c.esi = R32(c.esp + 0xCu);  // 0028E4DB mov esi, [esp+0x0C]
    Push(c, c.ebx);  // 0028E4DF push ebx
    CallAt(c, 0x0028C820, 0x0028E4E5);  // 0028E4E0 call 0x0028C820
    c.ecx = c.esi;  // 0028E4E5 mov ecx, esi
    if (c.eax == c.ecx) goto loc_0028E4F9;  // 0028E4E9 jz 0x0028E4F9
loc_0028E4EB:
    c.ecx = c.edi;  // 0028E4EB mov ecx, edi
    CallAt(c, 0x0028C870, 0x0028E4F2);  // 0028E4ED call 0x0028C870
    c.xmm[4] = c.xmm[0];  // 0028E4F2 movaps xmm4, xmm0
    W32(c.esp + 0xCu, c.edi);  // 0028E4F5 mov [esp+0x0C], edi
loc_0028E4F9:
    c.esi = R32(c.esp + 0xCu);  // 0028E4F9 mov esi, [esp+0x0C]
loc_0028E4FD:
    c.eax = R32(c.ebx + 0x18u);  // 0028E4FD mov eax, [ebx+0x18]
    c.ecx = R32(c.eax + 0x10u);  // 0028E500 mov ecx, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 0028E503 add eax, 0x10
    c.ebp = c.ebp + 1u;  // 0028E506 inc ebp
    if (c.ebp < c.ecx) goto loc_0028E485;  // 0028E509 jb 0x0028E485
    ua = c.esi;
    c.edi = Pop(c);  // 0028E511 pop edi
    if (ua != 0) goto loc_0028E51A;  // 0028E512 jnz 0x0028E51A
loc_0028E514:
    c.esi = Pop(c);  // 0028E514 pop esi
    c.eax = 0u;  // 0028E515 xor eax, eax
    c.ebp = Pop(c);  // 0028E517 pop ebp
    c.ecx = Pop(c);  // 0028E518 pop ecx
    return Ret(c);  // 0028E519 ret
loc_0028E51A:
    c.eax = R32(c.esi + 0x28u);  // 0028E51A mov eax, [esi+0x28]
    if (c.eax == 0xFFFFFFFFu) goto loc_0028E53F;  // 0028E520 jz 0x0028E53F
    c.eax = R32(c.ebx + c.eax * 4 + 0x38u);  // 0028E522 mov eax, [ebx+eax*4+0x38]
    if (c.eax == 0) goto loc_0028E53F;  // 0028E528 jz 0x0028E53F
    c.edx = R32(c.eax + 0xDCu);  // 0028E52A mov edx, [eax+0xDC]
    SetLow8(c.eax, (c.edx == 0) ? 1u : 0u);  // 0028E532 setz al
    if ((c.eax & 0xFF) == 0) goto loc_0028E53F;  // 0028E537 jz 0x0028E53F
    c.eax = c.esi;  // 0028E539 mov eax, esi
    c.esi = Pop(c);  // 0028E53B pop esi
    c.ebp = Pop(c);  // 0028E53C pop ebp
    c.ecx = Pop(c);  // 0028E53D pop ecx
    return Ret(c);  // 0028E53E ret
loc_0028E53F:
    Push(c, c.ebx);  // 0028E53F push ebx
    CallAt(c, 0x0028C820, 0x0028E545);  // 0028E540 call 0x0028C820
    if (c.eax == 0) c.eax = R32(c.esp + 0x8u);  // 0028E547 cmovz eax, [esp+0x08]
    c.esi = Pop(c);  // 0028E54C pop esi
    c.ebp = Pop(c);  // 0028E54D pop ebp
    c.ecx = Pop(c);  // 0028E54E pop ecx
    return Ret(c);  // 0028E54F ret
}

// MemContext_FindById (0028E550)
// MemContext_FindById: a memory context by its id (this in ecx: +0x18 the context list, +0x38 the zone records by
// id, +0x1c4 the contexts found so far by id), through the zone record when it has one, else the list searched for
// the id (+0x28); cached for the next time; 0 for none or id -1
void MemContext_FindById(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0028E550 push ebx
    c.ebx = c.ecx;  // 0028E551 mov ebx, ecx
    c.edx = R32(c.ebx + 0x18u);  // 0028E553 mov edx, [ebx+0x18]
    ua = c.edx;
    Push(c, c.edi);  // 0028E558 push edi
    if (ua == 0) goto loc_0028E5D1;  // 0028E559 jz 0x0028E5D1
    c.edi = R32(c.esp + 0xCu);  // 0028E55B mov edi, [esp+0x0C]
    if (c.edi == 0xFFFFFFFFu) goto loc_0028E5D1;  // 0028E562 jz 0x0028E5D1
    c.eax = R32(c.ebx + c.edi * 4 + 0x1C4u);  // 0028E564 mov eax, [ebx+edi*4+0x1C4]
    if (c.eax != 0) goto loc_0028E5BE;  // 0028E56D jnz 0x0028E5BE
    Push(c, c.esi);  // 0028E56F push esi
    c.esi = R32(c.ebx + c.edi * 4 + 0x38u);  // 0028E570 mov esi, [ebx+edi*4+0x38]
    if (c.esi == 0) goto loc_0028E591;  // 0028E576 jz 0x0028E591
    c.eax = R32(c.esi + 0x78u);  // 0028E578 mov eax, [esi+0x78]
    if (c.eax == 0) goto loc_0028E591;  // 0028E57D jz 0x0028E591
    CallAt(c, 0x0028D8B0, 0x0028E584);  // 0028E57F call 0x0028D8B0
    c.esi = Pop(c);  // 0028E584 pop esi
    W32(c.ebx + c.edi * 4 + 0x1C4u, c.eax);  // 0028E585 mov [ebx+edi*4+0x1C4], eax
    c.edi = Pop(c);  // 0028E58C pop edi
    c.ebx = Pop(c);  // 0028E58D pop ebx
    return Ret(c, 0x4);  // 0028E58E ret 0x04
loc_0028E591:
    c.esi = R32(c.edx + 0x10u);  // 0028E591 mov esi, [edx+0x10]
    c.ecx = 0u;  // 0028E594 xor ecx, ecx
    ua = c.esi;
    Push(c, c.ebp);  // 0028E598 push ebp
    if (int32_t(ua) <= 0) goto loc_0028E5BA;  // 0028E599 jle 0x0028E5BA
    goto loc_0028E5A0;  // 0028E59B jmp 0x0028E5A0
loc_0028E5A0:
    ua = c.ecx; ub = R32(c.edx + 0x10u);
    c.eax = c.ecx;  // 0028E5A3 mov eax, ecx
    if (ua >= ub) {  // 0028E5A5 jb 0x0028E5A9
        c.eax = 0u;  // 0028E5A7 xor eax, eax
    }
    c.ebp = R32(c.edx + 0x14u);  // 0028E5A9 mov ebp, [edx+0x14]
    c.eax = R32(c.ebp + c.eax * 4);  // 0028E5AC mov eax, [ebp+eax*4]
    if (R32(c.eax + 0x28u) == c.edi) goto loc_0028E5C3;  // 0028E5B3 jz 0x0028E5C3
    c.ecx = c.ecx + 1u;  // 0028E5B5 inc ecx
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_0028E5A0;  // 0028E5B8 jl 0x0028E5A0
loc_0028E5BA:
    c.ebp = Pop(c);  // 0028E5BA pop ebp
    c.eax = 0u;  // 0028E5BB xor eax, eax
    c.esi = Pop(c);  // 0028E5BD pop esi
loc_0028E5BE:
    c.edi = Pop(c);  // 0028E5BE pop edi
    c.ebx = Pop(c);  // 0028E5BF pop ebx
    return Ret(c, 0x4);  // 0028E5C0 ret 0x04
loc_0028E5C3:
    c.ebp = Pop(c);  // 0028E5C3 pop ebp
    c.esi = Pop(c);  // 0028E5C4 pop esi
    W32(c.ebx + c.edi * 4 + 0x1C4u, c.eax);  // 0028E5C5 mov [ebx+edi*4+0x1C4], eax
    c.edi = Pop(c);  // 0028E5CC pop edi
    c.ebx = Pop(c);  // 0028E5CD pop ebx
    return Ret(c, 0x4);  // 0028E5CE ret 0x04
loc_0028E5D1:
    c.edi = Pop(c);  // 0028E5D1 pop edi
    c.eax = 0u;  // 0028E5D2 xor eax, eax
    c.ebx = Pop(c);  // 0028E5D4 pop ebx
    return Ret(c, 0x4);  // 0028E5D5 ret 0x04
}

// Pak_FindZoneByName (0028F5C0)
// Pak_FindZoneByName: the zone named name in the pak's zone graph: from the pak's current graph (+0x1cc, -1 for
// none) through each graph's parent (its +0x3c), the graph (+4 + index * 4) whose zone map (+8 of it, 0x000249a0 by
// the name's address, the name kept in the game's argument slot) gives a zone (the index, 0 when not below +0x10, into
// its zones +0x14) that is not 0; 0 when none does. Each lookup at the game's esp below its four pushes; ecx and edx
// as the game leaves them
void Pak_FindZoneByName(X86Context& c) {
    Push(c, c.ebx);  // 0028F5C0 push ebx
    Push(c, c.ebp);  // 0028F5C1 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0028F5C2 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 0028F5C6 push esi
    Push(c, c.edi);  // 0028F5C7 push edi
    c.edi = R32(c.ebp + 0x1CCu);  // 0028F5C8 mov edi, [ebp+0x1CC]
    if (c.edi == 0xFFFFFFFFu) goto loc_0028F60B;  // 0028F5D1 jz 0x0028F60B
    W32(c.esp + 0x14u, c.eax);  // 0028F5D3 mov [esp+0x14], eax
loc_0028F5D7:
    c.esi = R32(c.ebp + c.edi * 4 + 0x4u);  // 0028F5D7 mov esi, [ebp+edi*4+0x04]
    c.ecx = c.esp + 0x14u;  // 0028F5DB lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0028F5DF push ecx
    c.ebx = c.esi + 0x8u;  // 0028F5E0 lea ebx, [esi+0x08]
    CallAt(c, 0x000249A0, 0x0028F5E8);  // 0028F5E3 call 0x000249A0
    if (c.eax != 0) {  // 0028F5EA jz 0x0028F5FF
        c.eax = R32(c.eax);  // 0028F5EC mov eax, [eax]
        if (c.eax >= R32(c.esi + 0x10u)) {  // 0028F5F1 jb 0x0028F5F5
            c.eax = 0u;  // 0028F5F3 xor eax, eax
        }
        c.edx = R32(c.esi + 0x14u);  // 0028F5F5 mov edx, [esi+0x14]
        c.eax = R32(c.edx + c.eax * 4);  // 0028F5F8 mov eax, [edx+eax*4]
        if (c.eax != 0) goto loc_0028F60D;  // 0028F5FD jnz 0x0028F60D
    }
    c.eax = R32(c.ebp + c.edi * 4 + 0x4u);  // 0028F5FF mov eax, [ebp+edi*4+0x04]
    c.edi = R32(c.eax + 0x3Cu);  // 0028F603 mov edi, [eax+0x3C]
    if (c.edi != 0xFFFFFFFFu) goto loc_0028F5D7;  // 0028F609 jnz 0x0028F5D7
loc_0028F60B:
    c.eax = 0u;  // 0028F60B xor eax, eax
loc_0028F60D:
    c.edi = Pop(c);  // 0028F60D pop edi
    c.esi = Pop(c);  // 0028F60E pop esi
    c.ebp = Pop(c);  // 0028F60F pop ebp
    c.ebx = Pop(c);  // 0028F610 pop ebx
    return Ret(c, 0x4);  // 0028F611 ret 0x04
}

// MemContextScope_Enter (0028FCC0)
// MemContextScope_Enter: a scope's memory context id kept, and unless it is -1, the scope flag's next value set,
// the old flag kept in the scope and the flag set while the zone's context is pushed. Returns the scope
void MemContextScope_Enter(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0028FCC0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0028FCC1 mov ebx, [esp+0x08]
    Push(c, c.edi);  // 0028FCC5 push edi
    c.edi = c.ecx;  // 0028FCC6 mov edi, ecx
    ua = c.edi; ub = 0xFFFFFFFFu;
    W32(c.ebx, c.edi);  // 0028FCCB mov [ebx], edi
    if (ua != ub) {  // 0028FCCD jz 0x0028FCF0
        W8(0x95F5D1u, uint8_t((c.eax & 0xFF)));  // 0028FCCF mov byte ptr [0x0095F5D1], al
        SetLow8(c.eax, uint32_t(R8(0x95F5D0u)));  // 0028FCD4 mov al, byte ptr [0x0095F5D0]
        Push(c, c.esi);  // 0028FCD9 push esi
        c.esi = R32(0x95F638u);  // 0028FCDA mov esi, [0x0095F638]
        W8(0x95F5D0u, uint8_t(0x1u));  // 0028FCE0 mov byte ptr [0x0095F5D0], 0x01
        W8(c.ebx + 0x4u, uint8_t((c.eax & 0xFF)));  // 0028FCE7 mov byte ptr [ebx+0x04], al
        CallAt(c, 0x0028F6C0, 0x0028FCEF);  // 0028FCEA call 0x0028F6C0
        c.esi = Pop(c);  // 0028FCEF pop esi
    }
    c.edi = Pop(c);  // 0028FCF0 pop edi
    c.eax = c.ebx;  // 0028FCF1 mov eax, ebx
    c.ebx = Pop(c);  // 0028FCF3 pop ebx
    return Ret(c, 0x4);  // 0028FCF4 ret 0x04
}

// Pak_Init (00290020): the pak (esi) cleared, PakRender and the progressbar, renderpaks and renderheaps cvars
// registered, the 0x9000-byte block 0x95F608 allocated and callback 0x1B9A0 added to the list 0x988784 (32 at most);
// returns the pak (in: EAX, ESI)
void Pak_Init(X86Context& c) {
    c.eax = c.eax | 0xFFFFFFFFu;  // 00290020 or eax, 0xFFFFFFFF
    W32(c.esi + 0x28u, c.eax);  // 00290023 mov [esi+0x28], eax
    W32(c.esi + 0x2Cu, c.eax);  // 00290026 mov [esi+0x2C], eax
    W32(c.esi + 0x34u, c.eax);  // 00290029 mov [esi+0x34], eax
    Push(c, c.ebx);  // 0029002C push ebx
    c.ebx = 0u;  // 0029002D xor ebx, ebx
    W32(c.esi + 0x18u, c.ebx);  // 0029002F mov [esi+0x18], ebx
    W32(c.esi + 0x350u, c.ebx);  // 00290032 mov [esi+0x350], ebx
    W32(c.esi + 0x35Cu, c.ebx);  // 00290038 mov [esi+0x35C], ebx
    W8(c.esi + 0x360u, uint8_t((c.ebx & 0xFF)));  // 0029003E mov byte ptr [esi+0x360], bl
    W32(c.esi + 0x36Cu, c.ebx);  // 00290044 mov [esi+0x36C], ebx
    W32(c.esi + 0x364u, c.ebx);  // 0029004A mov [esi+0x364], ebx
    c.eax = c.esi + 0x36Cu;  // 00290050 lea eax, [esi+0x36C]
    W32(c.esi + 0x368u, c.eax);  // 00290056 mov [esi+0x368], eax
    c.ecx = c.esi + 0x368u;  // 0029005C lea ecx, [esi+0x368]
    W32(c.esi + 0x370u, c.ecx);  // 00290062 mov [esi+0x370], ecx
    W32(c.esi + 0x374u, c.ebx);  // 00290068 mov [esi+0x374], ebx
    W32(c.esi + 0x578u, c.ebx);  // 0029006E mov [esi+0x578], ebx
    c.eax = 0u;  // 00290074 xor eax, eax
    c.ecx = c.esi;  // 00290076 mov ecx, esi
    W32(c.ecx, c.eax);  // 00290078 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0029007A mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0029007D mov [ecx+0x08], eax
    Push(c, 0x28CD40u);  // 00290080 push 0x28CD40
    Push(c, 0x8383A0u);  // 00290085 push 0x8383A0
    W32(c.ecx + 0xCu, c.eax);  // 0029008A mov [ecx+0x0C], eax
    CallAt(c, 0x002BA5C0, 0x00290092);  // 0029008D call 0x002BA5C0
    Push(c, c.ebx);  // 00290092 push ebx
    Push(c, 0x82E098u);  // 00290093 push 0x82E098
    Push(c, 0x838394u);  // 00290098 push 0x838394
    CallAt(c, 0x0029C2D0, 0x002900A2);  // 0029009D call 0x0029C2D0
    Push(c, c.ebx);  // 002900A2 push ebx
    Push(c, 0x82E098u);  // 002900A3 push 0x82E098
    Push(c, 0x838388u);  // 002900A8 push 0x838388
    W32(c.esi + 0x4u, c.eax);  // 002900AD mov [esi+0x04], eax
    CallAt(c, 0x0029C2D0, 0x002900B5);  // 002900B0 call 0x0029C2D0
    Push(c, c.ebx);  // 002900B5 push ebx
    Push(c, 0x82E098u);  // 002900B6 push 0x82E098
    Push(c, 0x83837Cu);  // 002900BB push 0x83837C
    W32(c.esi + 0x8u, c.eax);  // 002900C0 mov [esi+0x08], eax
    CallAt(c, 0x0029C2D0, 0x002900C8);  // 002900C3 call 0x0029C2D0
    c.esp = c.esp + 0x2Cu;  // 002900C8 add esp, 0x2C
    c.ecx = c.esi;  // 002900CB mov ecx, esi
    W32(c.esi + 0xCu, c.eax);  // 002900CD mov [esi+0x0C], eax
    CallAt(c, 0x0028BDB0, 0x002900D5);  // 002900D0 call 0x0028BDB0
    c.ebx = 0x9000u;  // 002900D5 mov ebx, 0x9000
    W32(0x95F60Cu, c.ebx);  // 002900DA mov [0x0095F60C], ebx
    CallAt(c, 0x0028BEB0, 0x002900E5);  // 002900E0 call 0x0028BEB0
    W32(0x95F608u, c.eax);  // 002900E5 mov [0x0095F608], eax
    c.eax = c.esi + 0x1C4u;  // 002900EA lea eax, [esi+0x1C4]
    c.ecx = 0x63u;  // 002900F0 mov ecx, 0x63
    c.ebx = Pop(c);  // 002900F5 pop ebx
    goto loc_00290100;  // 002900F6 jmp 0x00290100
loc_00290100:
    W32(c.eax - 0x18Cu, 0x0u);  // 00290100 mov dword ptr [eax-0x18C], 0x00
    W32(c.eax, 0x0u);  // 0029010A mov dword ptr [eax], 0x00
    c.eax = c.eax + 0x4u;  // 00290110 add eax, 0x04
    c.ecx = c.ecx - 1u;  // 00290113 dec ecx
    if (c.ecx != 0) goto loc_00290100;  // 00290114 jnz 0x00290100
    c.eax = R32(0x988780u);  // 00290116 mov eax, [0x00988780]
    if (int32_t(c.eax) < int32_t(0x20u)) {  // 0029011E jnl 0x00290131
        W32(c.eax * 4 + 0x988784u, 0x1B9A0u);  // 00290120 mov dword ptr [eax*4+0x988784], 0x1B9A0
        W32(0x988780u, R32(0x988780u) + 1u);  // 0029012B inc [0x00988780]
    }
    c.eax = c.esi;  // 00290131 mov eax, esi
    return Ret(c);  // 00290133 ret
}

// MatrixInverse43 (00297500)
// MatrixInverse43: the inverse of a rotation and translation (4x3, rows of 3): the rotation transposed, the
// translation turned back through it; read and written in the game's order (in and out may be the same matrix)
void MatrixInverse43(X86Context& c) {
    c.edx = R32(c.ecx);  // 00297500 mov edx, [ecx]
    W32(c.eax, c.edx);  // 00297502 mov [eax], edx
    c.edx = R32(c.ecx + 0xCu);  // 00297504 mov edx, [ecx+0x0C]
    c.xmm[2] = X86Xmm{};  // 00297507 xorps xmm2, xmm2
    W32(c.eax + 0x4u, c.edx);  // 0029750A mov [eax+0x04], edx
    c.edx = R32(c.ecx + 0x18u);  // 0029750D mov edx, [ecx+0x18]
    W32(c.eax + 0x8u, c.edx);  // 00297510 mov [eax+0x08], edx
    c.edx = R32(c.ecx + 0x4u);  // 00297513 mov edx, [ecx+0x04]
    W32(c.eax + 0xCu, c.edx);  // 00297516 mov [eax+0x0C], edx
    c.edx = R32(c.ecx + 0x10u);  // 00297519 mov edx, [ecx+0x10]
    LoadSS(c, 3, R32(c.eax + 0xCu));  // 0029751C movss xmm3, dword ptr [eax+0x0C]
    W32(c.eax + 0x10u, c.edx);  // 00297521 mov [eax+0x10], edx
    c.edx = R32(c.ecx + 0x1Cu);  // 00297524 mov edx, [ecx+0x1C]
    W32(c.eax + 0x14u, c.edx);  // 00297527 mov [eax+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 0029752A mov edx, [ecx+0x08]
    W32(c.eax + 0x18u, c.edx);  // 0029752D mov [eax+0x18], edx
    c.edx = R32(c.ecx + 0x14u);  // 00297530 mov edx, [ecx+0x14]
    LoadSS(c, 4, R32(c.eax + 0x18u));  // 00297533 movss xmm4, dword ptr [eax+0x18]
    W32(c.eax + 0x1Cu, c.edx);  // 00297538 mov [eax+0x1C], edx
    c.edx = R32(c.ecx + 0x20u);  // 0029753B mov edx, [ecx+0x20]
    W32(c.eax + 0x20u, c.edx);  // 0029753E mov [eax+0x20], edx
    c.xmm[1] = c.xmm[2];  // 00297541 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x24u);  // 00297544 subss xmm1, [ecx+0x24]
    c.xmm[0] = c.xmm[2];  // 00297549 movaps xmm0, xmm2
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x2Cu);  // 0029754C subss xmm2, [ecx+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x28u);  // 00297551 subss xmm0, [ecx+0x28]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00297556 mulss xmm3, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 0029755A mulss xmm4, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0029755E addss xmm3, xmm4
    LoadSS(c, 4, R32(c.eax));  // 00297562 movss xmm4, dword ptr [eax]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00297566 mulss xmm4, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0029756A addss xmm3, xmm4
    W32(c.eax + 0x24u, c.xmm[3].u[0]);  // 0029756E movss [eax+0x24], xmm3
    LoadSS(c, 3, R32(c.eax + 0x10u));  // 00297573 movss xmm3, dword ptr [eax+0x10]
    LoadSS(c, 4, R32(c.eax + 0x1Cu));  // 00297578 movss xmm4, dword ptr [eax+0x1C]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0029757D mulss xmm3, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 00297581 mulss xmm4, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 00297585 addss xmm3, xmm4
    c.xmm[4] = c.xmm[1];  // 00297589 movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.eax + 0x4u));  // 0029758C mulss xmm4, [eax+0x04]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 00297591 addss xmm3, xmm4
    W32(c.eax + 0x28u, c.xmm[3].u[0]);  // 00297595 movss [eax+0x28], xmm3
    LoadSS(c, 3, R32(c.eax + 0x20u));  // 0029759A movss xmm3, dword ptr [eax+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x14u));  // 0029759F mulss xmm0, [eax+0x14]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002975A4 mulss xmm3, xmm2
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 002975A8 movss xmm2, dword ptr [eax+0x08]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002975AD mulss xmm2, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002975B1 addss xmm3, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002975B5 addss xmm3, xmm0
    W32(c.eax + 0x2Cu, c.xmm[3].u[0]);  // 002975B9 movss [eax+0x2C], xmm3
    return Ret(c);  // 002975BE ret
}

// VectorNormalize2 (002975C0)
// VectorNormalize2: v (esi) scaled to length 1 into out (edi), out 0 when its length is 0; the length in xmm0
void VectorNormalize2(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.ecx);  // 002975C0 push ecx
    LoadSS(c, 2, R32(c.esi));  // 002975C1 movss xmm2, dword ptr [esi]
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 002975C5 movss xmm1, dword ptr [esi+0x04]
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 002975CA movss xmm0, dword ptr [esi+0x08]
    c.xmm[3] = c.xmm[2];  // 002975CF movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002975D2 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 002975D6 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002975D9 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002975DD movaps xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002975E0 addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002975E4 mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002975E8 addss xmm3, xmm1
    W32(c.esp, c.xmm[3].u[0]);  // 002975EC movss [esp], xmm3
    x87_push(c, double(F(c.esp)));  // 002975F1 fld [esp]
    CallAt(c, 0x0033ACF4, 0x002975F9);  // 002975F4 call 0x0033ACF4
    FstpF(c, c.esp);  // 002975F9 fstp [esp]
    x87_push(c, double(F(c.esp)));  // 002975FC fld [esp]
    FstpF(c, c.esp);  // 002975FF fstp [esp]
    x87_push(c, double(F(0x83EAFCu)));  // 00297602 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp)));  // 00297608 fld [esp]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0029760B fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0029760D fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 0029760F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00297613 jnp 0x0029764B
        LoadSS(c, 2, R32(c.esi));  // 00297615 movss xmm2, dword ptr [esi]
        LoadSS(c, 1, R32(0x83EB20u));  // 00297619 movss xmm1, dword ptr [0x0083EB20]
        LoadSS(c, 0, R32(c.esp));  // 00297621 movss xmm0, dword ptr [esp]
        c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 00297626 divss xmm1, xmm0
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0029762A mulss xmm2, xmm1
        W32(c.edi, c.xmm[2].u[0]);  // 0029762E movss [edi], xmm2
        c.xmm[2] = c.xmm[1];  // 00297632 movaps xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esi + 0x4u));  // 00297635 mulss xmm2, [esi+0x04]
        W32(c.edi + 0x4u, c.xmm[2].u[0]);  // 0029763A movss [edi+0x04], xmm2
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi + 0x8u));  // 0029763F mulss xmm1, [esi+0x08]
        W32(c.edi + 0x8u, c.xmm[1].u[0]);  // 00297644 movss [edi+0x08], xmm1
        c.ecx = Pop(c);  // 00297649 pop ecx
        return Ret(c);  // 0029764A ret
    }
    c.xmm[0] = X86Xmm{};  // 0029764B xorps xmm0, xmm0
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 0029764E movss [edi+0x08], xmm0
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 00297653 movss [edi+0x04], xmm0
    W32(c.edi, c.xmm[0].u[0]);  // 00297658 movss [edi], xmm0
    LoadSS(c, 0, R32(c.esp));  // 0029765C movss xmm0, dword ptr [esp]
    c.ecx = Pop(c);  // 00297661 pop ecx
    return Ret(c);  // 00297662 ret
}

// Vec2Normalize (00297700)
// Vec2Normalize: a 2D vector (esi) scaled to length 1 unless its length is 0; the length in xmm0
void Vec2Normalize(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.ecx);  // 00297700 push ecx
    LoadSS(c, 1, R32(c.esi));  // 00297701 movss xmm1, dword ptr [esi]
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 00297705 movss xmm0, dword ptr [esi+0x04]
    c.xmm[2] = c.xmm[1];  // 0029770A movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0029770D mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00297711 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00297714 mulss xmm1, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00297718 addss xmm2, xmm1
    W32(c.esp, c.xmm[2].u[0]);  // 0029771C movss [esp], xmm2
    x87_push(c, double(F(c.esp)));  // 00297721 fld [esp]
    CallAt(c, 0x0033ACF4, 0x00297729);  // 00297724 call 0x0033ACF4
    FstpF(c, c.esp);  // 00297729 fstp [esp]
    x87_push(c, double(F(c.esp)));  // 0029772C fld [esp]
    FstpF(c, c.esp);  // 0029772F fstp [esp]
    x87_push(c, double(F(0x83EAFCu)));  // 00297732 fld [0x0083EAFC]
    LoadSS(c, 0, R32(c.esp));  // 00297738 movss xmm0, dword ptr [esp]
    x87_push(c, double(F(c.esp)));  // 0029773D fld [esp]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00297740 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00297742 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00297744 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00297748 jnp 0x0029776C
        LoadSS(c, 1, R32(0x83EB20u));  // 0029774A movss xmm1, dword ptr [0x0083EB20]
        LoadSS(c, 2, R32(c.esi));  // 00297752 movss xmm2, dword ptr [esi]
        c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 00297756 divss xmm1, xmm0
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0029775A mulss xmm2, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi + 0x4u));  // 0029775E mulss xmm1, [esi+0x04]
        W32(c.esi, c.xmm[2].u[0]);  // 00297763 movss [esi], xmm2
        W32(c.esi + 0x4u, c.xmm[1].u[0]);  // 00297767 movss [esi+0x04], xmm1
    }
    c.ecx = Pop(c);  // 0029776C pop ecx
    return Ret(c);  // 0029776D ret
}

// VectorNormalize (00297770)
// VectorNormalize: v (esi) scaled to length 1 (1 / length, 0x0083eb20) unless its length is 0 (0x0083eafc); the
// length in xmm0, eax as the game leaves it (ah from its compare)
void VectorNormalize(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.ecx);  // 00297770 push ecx
    LoadSS(c, 2, R32(c.esi));  // 00297771 movss xmm2, dword ptr [esi]
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 00297775 movss xmm1, dword ptr [esi+0x04]
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 0029777A movss xmm0, dword ptr [esi+0x08]
    c.xmm[3] = c.xmm[2];  // 0029777F movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00297782 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 00297786 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00297789 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0029778D movaps xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00297790 addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00297794 mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00297798 addss xmm3, xmm1
    W32(c.esp, c.xmm[3].u[0]);  // 0029779C movss [esp], xmm3
    x87_push(c, double(F(c.esp)));  // 002977A1 fld [esp]
    CallAt(c, 0x0033ACF4, 0x002977A9);  // 002977A4 call 0x0033ACF4
    FstpF(c, c.esp);  // 002977A9 fstp [esp]
    x87_push(c, double(F(c.esp)));  // 002977AC fld [esp]
    FstpF(c, c.esp);  // 002977AF fstp [esp]
    x87_push(c, double(F(0x83EAFCu)));  // 002977B2 fld [0x0083EAFC]
    LoadSS(c, 0, R32(c.esp));  // 002977B8 movss xmm0, dword ptr [esp]
    x87_push(c, double(F(c.esp)));  // 002977BD fld [esp]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002977C0 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002977C2 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002977C4 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002977C8 jnp 0x002977F9
        LoadSS(c, 1, R32(0x83EB20u));  // 002977CA movss xmm1, dword ptr [0x0083EB20]
        LoadSS(c, 2, R32(c.esi));  // 002977D2 movss xmm2, dword ptr [esi]
        c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002977D6 divss xmm1, xmm0
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002977DA mulss xmm2, xmm1
        W32(c.esi, c.xmm[2].u[0]);  // 002977DE movss [esi], xmm2
        c.xmm[2] = c.xmm[1];  // 002977E2 movaps xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esi + 0x4u));  // 002977E5 mulss xmm2, [esi+0x04]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi + 0x8u));  // 002977EA mulss xmm1, [esi+0x08]
        W32(c.esi + 0x4u, c.xmm[2].u[0]);  // 002977EF movss [esi+0x04], xmm2
        W32(c.esi + 0x8u, c.xmm[1].u[0]);  // 002977F4 movss [esi+0x08], xmm1
    }
    c.ecx = Pop(c);  // 002977F9 pop ecx
    return Ret(c);  // 002977FA ret
}

// FS_FreeSearchPaths (00297990): Q3's search path list (eax) freed: for a pack unzClose, its buffer and the pack; a
// directory; then the node (in: EAX)
void FS_FreeSearchPaths(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00297990 push esi
    c.esi = c.eax;  // 00297991 mov esi, eax
    if (c.esi == 0) goto loc_002979E8;  // 00297995 jz 0x002979E8
    Push(c, c.edi);  // 00297997 push edi
loc_00297998:
    c.eax = R32(c.esi + 0x4u);  // 00297998 mov eax, [esi+0x04]
    ua = c.eax;
    c.edi = R32(c.esi);  // 0029799D mov edi, [esi]
    if (ua != 0) {  // 0029799F jz 0x002979C8
        c.eax = R32(c.eax + 0x180u);  // 002979A1 mov eax, [eax+0x180]
        Push(c, c.eax);  // 002979A7 push eax
        CallAt(c, 0x00057B90, 0x002979AD);  // 002979A8 call 0x00057B90
        c.ecx = R32(c.esi + 0x4u);  // 002979AD mov ecx, [esi+0x04]
        c.edx = R32(c.ecx + 0x19Cu);  // 002979B0 mov edx, [ecx+0x19C]
        Push(c, c.edx);  // 002979B6 push edx
        CallAt(c, 0x000428D0, 0x002979BC);  // 002979B7 call 0x000428D0
        c.eax = R32(c.esi + 0x4u);  // 002979BC mov eax, [esi+0x04]
        Push(c, c.eax);  // 002979BF push eax
        CallAt(c, 0x000428D0, 0x002979C5);  // 002979C0 call 0x000428D0
        c.esp = c.esp + 0xCu;  // 002979C5 add esp, 0x0C
    }
    c.eax = R32(c.esi + 0x8u);  // 002979C8 mov eax, [esi+0x08]
    if (c.eax != 0) {  // 002979CD jz 0x002979D8
        Push(c, c.eax);  // 002979CF push eax
        CallAt(c, 0x000428D0, 0x002979D5);  // 002979D0 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002979D5 add esp, 0x04
    }
    Push(c, c.esi);  // 002979D8 push esi
    CallAt(c, 0x000428D0, 0x002979DE);  // 002979D9 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 002979DE add esp, 0x04
    ua = c.edi;
    c.esi = c.edi;  // 002979E3 mov esi, edi
    if (ua != 0) goto loc_00297998;  // 002979E5 jnz 0x00297998
    c.edi = Pop(c);  // 002979E7 pop edi
loc_002979E8:
    c.esi = Pop(c);  // 002979E8 pop esi
    return Ret(c);  // 002979E9 ret
}

// FS_Write (00297A60): Q3's FS_Write: fwrite until done (one retry after a 0, 0 on -1), fflush when the handle
// syncs; returns the length, 0 for handle 0 (in: ECX)
void FS_Write(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0xCu);  // 00297A60 mov eax, [esp+0x0C]
    if (c.eax == 0) {  // 00297A66 jnz 0x00297A69
        return Ret(c);  // 00297A68 ret
    }
    Push(c, c.ebx);  // 00297A69 push ebx
    Push(c, c.ebp);  // 00297A6A push ebp
    Push(c, c.esi);  // 00297A6B push esi
    c.esi = R32(c.esp + 0x14u);  // 00297A6C mov esi, [esp+0x14]
    c.ebx = c.eax + c.eax * 8;  // 00297A70 lea ebx, [eax+eax*8]
    c.ebx = c.ebx << 5u;  // 00297A73 shl ebx, 0x05
    ua = c.esi;
    c.ebp = R32(c.ebx + 0x9477A0u);  // 00297A78 mov ebp, [ebx+0x9477A0]
    Push(c, c.edi);  // 00297A7E push edi
    c.edi = R32(c.esp + 0x14u);  // 00297A7F mov edi, [esp+0x14]
    W32(c.esp + 0x1Cu, 0x0u);  // 00297A83 mov dword ptr [esp+0x1C], 0x00
    if (ua == 0) goto loc_00297AC0;  // 00297A8B jz 0x00297AC0
    // 00297A8D lea ecx, [ecx] (filler)
loc_00297A90:
    Push(c, c.ebp);  // 00297A90 push ebp
    Push(c, c.esi);  // 00297A91 push esi
    Push(c, 0x1u);  // 00297A92 push 0x01
    Push(c, c.edi);  // 00297A94 push edi
    CallAt(c, 0x001F047D, 0x00297A9A);  // 00297A95 call 0x001F047D
    c.esp = c.esp + 0x10u;  // 00297A9A add esp, 0x10
    if (c.eax == 0) {  // 00297A9F jnz 0x00297AB3
        c.ecx = R32(c.esp + 0x1Cu);  // 00297AA1 mov ecx, [esp+0x1C]
        if (c.ecx != 0) goto loc_00297ADC;  // 00297AA7 jnz 0x00297ADC
        W32(c.esp + 0x1Cu, 0x1u);  // 00297AA9 mov dword ptr [esp+0x1C], 0x01
        goto loc_00297AB8;  // 00297AB1 jmp 0x00297AB8
    }
    if (c.eax == 0xFFFFFFFFu) goto loc_00297ADC;  // 00297AB6 jz 0x00297ADC
loc_00297AB8:
    c.esi = c.esi - c.eax;  // 00297AB8 sub esi, eax
    c.edi = c.edi + c.eax;  // 00297ABA add edi, eax
    if (c.esi != 0) goto loc_00297A90;  // 00297ABE jnz 0x00297A90
loc_00297AC0:
    c.eax = R32(c.ebx + 0x9477A8u);  // 00297AC0 mov eax, [ebx+0x9477A8]
    if (c.eax != 0) {  // 00297AC8 jz 0x00297AD3
        Push(c, c.ebp);  // 00297ACA push ebp
        CallAt(c, 0x001EFEFE, 0x00297AD0);  // 00297ACB call 0x001EFEFE
        c.esp = c.esp + 0x4u;  // 00297AD0 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 00297AD3 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 00297AD7 pop edi
    c.esi = Pop(c);  // 00297AD8 pop esi
    c.ebp = Pop(c);  // 00297AD9 pop ebp
    c.ebx = Pop(c);  // 00297ADA pop ebx
    return Ret(c);  // 00297ADB ret
loc_00297ADC:
    c.edi = Pop(c);  // 00297ADC pop edi
    c.esi = Pop(c);  // 00297ADD pop esi
    c.ebp = Pop(c);  // 00297ADE pop ebp
    c.eax = 0u;  // 00297ADF xor eax, eax
    c.ebx = Pop(c);  // 00297AE1 pop ebx
    return Ret(c);  // 00297AE2 ret
}

// FS_FCloseFile (00297D70): a file handle closed: its pak file (unzCloseCurrentFile and, when it owns the pak,
// unzClose) or its host handle (0x1F0790), and its 0x120-byte record cleared
void FS_FCloseFile(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 00297D70 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00297D74 push esi
    c.esi = c.eax + c.eax * 8;  // 00297D75 lea esi, [eax+eax*8]
    c.esi = c.esi << 5u;  // 00297D78 shl esi, 0x05
    c.eax = R32(c.esi + 0x9477B8u);  // 00297D7B mov eax, [esi+0x9477B8]
    if (c.eax != 0) {  // 00297D83 jz 0x00297DC3
        c.eax = R32(c.esi + 0x9477A0u);  // 00297D85 mov eax, [esi+0x9477A0]
        Push(c, c.edi);  // 00297D8B push edi
        c.edi = c.esi + 0x9477A0u;  // 00297D8C lea edi, [esi+0x9477A0]
        Push(c, c.eax);  // 00297D92 push eax
        CallAt(c, 0x000578F0, 0x00297D98);  // 00297D93 call 0x000578F0
        c.eax = R32(c.esi + 0x9477A4u);  // 00297D98 mov eax, [esi+0x9477A4]
        c.esp = c.esp + 0x4u;  // 00297D9E add esp, 0x04
        if (c.eax != 0) {  // 00297DA3 jz 0x00297DB0
            c.ecx = R32(c.edi);  // 00297DA5 mov ecx, [edi]
            Push(c, c.ecx);  // 00297DA7 push ecx
            CallAt(c, 0x00057B90, 0x00297DAD);  // 00297DA8 call 0x00057B90
            c.esp = c.esp + 0x4u;  // 00297DAD add esp, 0x04
        }
        Push(c, 0x120u);  // 00297DB0 push 0x120
        Push(c, 0x0u);  // 00297DB5 push 0x00
        Push(c, c.edi);  // 00297DB7 push edi
        CallAt(c, 0x002971A0, 0x00297DBD);  // 00297DB8 call 0x002971A0
        c.esp = c.esp + 0xCu;  // 00297DBD add esp, 0x0C
        c.edi = Pop(c);  // 00297DC0 pop edi
        c.esi = Pop(c);  // 00297DC1 pop esi
        return Ret(c);  // 00297DC2 ret
    }
    c.eax = R32(c.esi + 0x9477A0u);  // 00297DC3 mov eax, [esi+0x9477A0]
    ua = c.eax;
    c.esi = c.esi + 0x9477A0u;  // 00297DCB lea esi, [esi+0x9477A0]
    if (ua != 0) {  // 00297DD1 jz 0x00297DDC
        Push(c, c.eax);  // 00297DD3 push eax
        CallAt(c, 0x001F0790, 0x00297DD9);  // 00297DD4 call 0x001F0790
        c.esp = c.esp + 0x4u;  // 00297DD9 add esp, 0x04
    }
    Push(c, 0x120u);  // 00297DDC push 0x120
    Push(c, 0x0u);  // 00297DE1 push 0x00
    Push(c, c.esi);  // 00297DE3 push esi
    CallAt(c, 0x002971A0, 0x00297DE9);  // 00297DE4 call 0x002971A0
    c.esp = c.esp + 0xCu;  // 00297DE9 add esp, 0x0C
    c.esi = Pop(c);  // 00297DEC pop esi
    return Ret(c);  // 00297DED ret
}

// FS_CopyFile (00297DF0): Q3's FS_CopyFile: journal.dat and journaldata.dat skipped; the source read whole ("Short
// read in FS_Copyfiles()") and written to the destination ("Short write in FS_Copyfiles()") (in: ECX, EAX)
void FS_CopyFile(X86Context& c) {
    Push(c, c.esi);  // 00297DF0 push esi
    Push(c, c.edi);  // 00297DF1 push edi
    c.edi = c.ecx;  // 00297DF2 mov edi, ecx
    Push(c, 0x838094u);  // 00297DF4 push 0x838094
    Push(c, c.edi);  // 00297DF9 push edi
    c.esi = c.eax;  // 00297DFA mov esi, eax
    CallAt(c, 0x001EFB10, 0x00297E01);  // 00297DFC call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 00297E01 add esp, 0x08
    if (c.eax != 0) goto loc_00297EE5;  // 00297E06 jnz 0x00297EE5
    Push(c, 0x838084u);  // 00297E0C push 0x838084
    Push(c, c.edi);  // 00297E11 push edi
    CallAt(c, 0x001EFB10, 0x00297E17);  // 00297E12 call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 00297E17 add esp, 0x08
    if (c.eax != 0) goto loc_00297EE5;  // 00297E1C jnz 0x00297EE5
    Push(c, 0x838080u);  // 00297E22 push 0x838080
    Push(c, c.edi);  // 00297E27 push edi
    CallAt(c, 0x001EFFB3, 0x00297E2D);  // 00297E28 call 0x001EFFB3
    c.edi = c.eax;  // 00297E2D mov edi, eax
    c.esp = c.esp + 0x8u;  // 00297E2F add esp, 0x08
    if (c.edi == 0) goto loc_00297EE5;  // 00297E34 jz 0x00297EE5
    Push(c, c.ebx);  // 00297E3A push ebx
    Push(c, c.ebp);  // 00297E3B push ebp
    Push(c, 0x2u);  // 00297E3C push 0x02
    Push(c, 0x0u);  // 00297E3E push 0x00
    Push(c, c.edi);  // 00297E40 push edi
    CallAt(c, 0x001F06FB, 0x00297E46);  // 00297E41 call 0x001F06FB
    Push(c, c.edi);  // 00297E46 push edi
    CallAt(c, 0x001F062B, 0x00297E4C);  // 00297E47 call 0x001F062B
    Push(c, 0x0u);  // 00297E4C push 0x00
    Push(c, 0x0u);  // 00297E4E push 0x00
    Push(c, c.edi);  // 00297E50 push edi
    c.ebx = c.eax;  // 00297E51 mov ebx, eax
    CallAt(c, 0x001F06FB, 0x00297E58);  // 00297E53 call 0x001F06FB
    Push(c, c.ebx);  // 00297E58 push ebx
    CallAt(c, 0x00042C10, 0x00297E5E);  // 00297E59 call 0x00042C10
    Push(c, c.edi);  // 00297E5E push edi
    Push(c, c.ebx);  // 00297E5F push ebx
    c.ebp = c.eax;  // 00297E60 mov ebp, eax
    Push(c, 0x1u);  // 00297E62 push 0x01
    Push(c, c.ebp);  // 00297E64 push ebp
    CallAt(c, 0x001F019A, 0x00297E6A);  // 00297E65 call 0x001F019A
    c.esp = c.esp + 0x30u;  // 00297E6A add esp, 0x30
    if (c.eax != c.ebx) {  // 00297E6F jz 0x00297E80
        Push(c, 0x838060u);  // 00297E71 push 0x838060
        Push(c, 0x0u);  // 00297E76 push 0x00
        CallAt(c, 0x002938F0, 0x00297E7D);  // 00297E78 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 00297E7D add esp, 0x08
    }
    Push(c, c.edi);  // 00297E80 push edi
    CallAt(c, 0x001F0790, 0x00297E86);  // 00297E81 call 0x001F0790
    c.esp = c.esp + 0x4u;  // 00297E86 add esp, 0x04
    CallAt(c, 0x00295EB0, 0x00297E8E);  // 00297E89 call 0x00295EB0
    if (c.eax == 0) {  // 00297E90 jnz 0x00297EA6
        Push(c, 0x83805Cu);  // 00297E92 push 0x83805C
        Push(c, c.esi);  // 00297E97 push esi
        CallAt(c, 0x001EFFB3, 0x00297E9D);  // 00297E98 call 0x001EFFB3
        c.esi = c.eax;  // 00297E9D mov esi, eax
        c.esp = c.esp + 0x8u;  // 00297E9F add esp, 0x08
        if (c.esi != 0) goto loc_00297EB4;  // 00297EA4 jnz 0x00297EB4
    }
    Push(c, c.ebp);  // 00297EA6 push ebp
    CallAt(c, 0x000428D0, 0x00297EAC);  // 00297EA7 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 00297EAC add esp, 0x04
    c.ebp = Pop(c);  // 00297EAF pop ebp
    c.ebx = Pop(c);  // 00297EB0 pop ebx
    c.edi = Pop(c);  // 00297EB1 pop edi
    c.esi = Pop(c);  // 00297EB2 pop esi
    return Ret(c);  // 00297EB3 ret
loc_00297EB4:
    Push(c, c.esi);  // 00297EB4 push esi
    Push(c, c.ebx);  // 00297EB5 push ebx
    Push(c, 0x1u);  // 00297EB6 push 0x01
    Push(c, c.ebp);  // 00297EB8 push ebp
    CallAt(c, 0x001F047D, 0x00297EBE);  // 00297EB9 call 0x001F047D
    c.esp = c.esp + 0x10u;  // 00297EBE add esp, 0x10
    if (c.eax != c.ebx) {  // 00297EC3 jz 0x00297ED4
        Push(c, 0x83803Cu);  // 00297EC5 push 0x83803C
        Push(c, 0x0u);  // 00297ECA push 0x00
        CallAt(c, 0x002938F0, 0x00297ED1);  // 00297ECC call 0x002938F0
        c.esp = c.esp + 0x8u;  // 00297ED1 add esp, 0x08
    }
    Push(c, c.esi);  // 00297ED4 push esi
    CallAt(c, 0x001F0790, 0x00297EDA);  // 00297ED5 call 0x001F0790
    Push(c, c.ebp);  // 00297EDA push ebp
    CallAt(c, 0x000428D0, 0x00297EE0);  // 00297EDB call 0x000428D0
    c.esp = c.esp + 0x8u;  // 00297EE0 add esp, 0x08
    c.ebp = Pop(c);  // 00297EE3 pop ebp
    c.ebx = Pop(c);  // 00297EE4 pop ebx
loc_00297EE5:
    c.edi = Pop(c);  // 00297EE5 pop edi
    c.esi = Pop(c);  // 00297EE6 pop esi
    return Ret(c);  // 00297EE7 ret
}

// FS_filelength (00298000): (f in EAX): the zip entry's uncompressed size (unz +0x44), else ftell at the end
// (position restored).
void FS_filelength(X86Context& c) {
    c.eax = c.eax + c.eax * 8;  // 00298000 lea eax, [eax+eax*8]
    c.eax = c.eax << 5u;  // 00298003 shl eax, 0x05
    c.ecx = R32(c.eax + 0x9477B8u);  // 00298006 mov ecx, [eax+0x9477B8]
    if (c.ecx != 0) {  // 0029800E jz 0x0029801A
        c.eax = R32(c.eax + 0x9477A0u);  // 00298010 mov eax, [eax+0x9477A0]
        c.eax = R32(c.eax + 0x44u);  // 00298016 mov eax, [eax+0x44]
        return Ret(c);  // 00298019 ret
    }
    Push(c, c.ebx);  // 0029801A push ebx
    Push(c, c.esi);  // 0029801B push esi
    c.esi = R32(c.eax + 0x9477A0u);  // 0029801C mov esi, [eax+0x9477A0]
    Push(c, c.edi);  // 00298022 push edi
    Push(c, c.esi);  // 00298023 push esi
    CallAt(c, 0x001F062B, 0x00298029);  // 00298024 call 0x001F062B
    Push(c, 0x2u);  // 00298029 push 0x02
    Push(c, 0x0u);  // 0029802B push 0x00
    Push(c, c.esi);  // 0029802D push esi
    c.edi = c.eax;  // 0029802E mov edi, eax
    CallAt(c, 0x001F06FB, 0x00298035);  // 00298030 call 0x001F06FB
    Push(c, c.esi);  // 00298035 push esi
    CallAt(c, 0x001F062B, 0x0029803B);  // 00298036 call 0x001F062B
    Push(c, 0x0u);  // 0029803B push 0x00
    Push(c, c.edi);  // 0029803D push edi
    Push(c, c.esi);  // 0029803E push esi
    c.ebx = c.eax;  // 0029803F mov ebx, eax
    CallAt(c, 0x001F06FB, 0x00298046);  // 00298041 call 0x001F06FB
    c.esp = c.esp + 0x20u;  // 00298046 add esp, 0x20
    c.edi = Pop(c);  // 00298049 pop edi
    c.esi = Pop(c);  // 0029804A pop esi
    c.eax = c.ebx;  // 0029804B mov eax, ebx
    c.ebx = Pop(c);  // 0029804D pop ebx
    return Ret(c);  // 0029804E ret
}

// FS_SeekEnd (00298050): the host handle of file eax seeked to its end (0x1EFFC6, origin 4 from 0) (in: EAX)
void FS_SeekEnd(X86Context& c) {
    Push(c, 0x0u);  // 00298050 push 0x00
    c.eax = c.eax + c.eax * 8;  // 00298052 lea eax, [eax+eax*8]
    Push(c, 0x4u);  // 00298055 push 0x04
    c.eax = c.eax << 5u;  // 00298057 shl eax, 0x05
    c.ecx = R32(c.eax + 0x9477A0u);  // 0029805A mov ecx, [eax+0x9477A0]
    Push(c, 0x0u);  // 00298060 push 0x00
    Push(c, c.ecx);  // 00298062 push ecx
    CallAt(c, 0x001EFFC6, 0x00298068);  // 00298063 call 0x001EFFC6
    c.esp = c.esp + 0x10u;  // 00298068 add esp, 0x10
    return Ret(c);  // 0029806B ret
}

// Com_InitNodeRing (002A8410)
// Com_InitNodeRing: the ring of 0x200 nodes (0x30 bytes each, from 0x00965cfa: the previous node's index +0, the
// next one's +2) linked in order, the ring's two floats and two words cleared and its name (the string object at
// 0x00965ce8) set; eax, ecx and edx as the string's assign leaves them
void Com_InitNodeRing(X86Context& c) {
    c.eax = 0x1u;  // 002A8410 mov eax, 0x01
    c.ecx = 0x965CFCu;  // 002A8415 mov ecx, 0x965CFC
    c.edx = 0x200u;  // 002A841A mov edx, 0x200
    Push(c, c.esi);  // 002A841F push esi
loc_002A8420:
    c.esi = c.eax + 0x1FEu;  // 002A8420 lea esi, [eax+0x1FE]
    c.esi = c.esi & 0x800001FFu;  // 002A8426 and esi, 0x800001FF
    if (int32_t(c.esi) < 0) {  // 002A842C jns 0x002A8436
        c.esi = c.esi - 1u;  // 002A842E dec esi
        c.esi = c.esi | 0xFFFFFE00u;  // 002A842F or esi, 0xFFFFFE00
        c.esi = c.esi + 1u;  // 002A8435 inc esi
    }
    W16(c.ecx - 0x2u, uint16_t((c.esi & 0xFFFF)));  // 002A8436 mov word ptr [ecx-0x02], si
    c.esi = c.eax;  // 002A843A mov esi, eax
    c.esi = c.esi & 0x800001FFu;  // 002A843C and esi, 0x800001FF
    if (int32_t(c.esi) < 0) {  // 002A8442 jns 0x002A844C
        c.esi = c.esi - 1u;  // 002A8444 dec esi
        c.esi = c.esi | 0xFFFFFE00u;  // 002A8445 or esi, 0xFFFFFE00
        c.esi = c.esi + 1u;  // 002A844B inc esi
    }
    W16(c.ecx, uint16_t((c.esi & 0xFFFF)));  // 002A844C mov word ptr [ecx], si
    c.eax = c.eax + 1u;  // 002A844F inc eax
    c.ecx = c.ecx + 0x30u;  // 002A8450 add ecx, 0x30
    c.edx = c.edx - 1u;  // 002A8453 dec edx
    if (c.edx != 0) goto loc_002A8420;  // 002A8454 jnz 0x002A8420
    c.xmm[0] = X86Xmm{};  // 002A8456 xorps xmm0, xmm0
    c.eax = 0u;  // 002A8459 xor eax, eax
    Push(c, 0x832B28u);  // 002A845B push 0x832B28
    c.ecx = 0x965CE8u;  // 002A8460 mov ecx, 0x965CE8
    W32(0x965D00u, c.xmm[0].u[0]);  // 002A8465 movss [0x00965D00], xmm0
    W32(0x965D04u, c.xmm[0].u[0]);  // 002A846D movss [0x00965D04], xmm0
    W16(0x965D08u, uint16_t((c.eax & 0xFFFF)));  // 002A8475 mov word ptr [0x00965D08], ax
    W16(0x965D0Au, uint16_t((c.eax & 0xFFFF)));  // 002A847B mov word ptr [0x00965D0A], ax
    CallAt(c, 0x0011DD20, 0x002A8486);  // 002A8481 call 0x0011DD20
    c.esi = Pop(c);  // 002A8486 pop esi
    return Ret(c);  // 002A8487 ret
}

// EntNotifyCallbacks_Init (002ADFE0): (EAX = table): zeroes the 0x3c-byte entity notify-callback table; returns
// it.
void EntNotifyCallbacks_Init(X86Context& c) {
    c.edx = 0u;  // 002ADFE0 xor edx, edx
    W32(c.eax, c.edx);  // 002ADFE2 mov [eax], edx
    W32(c.eax + 0x4u, c.edx);  // 002ADFE4 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.edx);  // 002ADFE7 mov [eax+0x08], edx
    W32(c.eax + 0xCu, c.edx);  // 002ADFEA mov [eax+0x0C], edx
    c.ecx = c.eax + 0x8u;  // 002ADFED lea ecx, [eax+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 002ADFF0 mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.edx);  // 002ADFF3 mov [ecx+0x0C], edx
    c.ecx = c.ecx + 0x8u;  // 002ADFF6 add ecx, 0x08
    W32(c.ecx + 0x8u, c.edx);  // 002ADFF9 mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.edx);  // 002ADFFC mov [ecx+0x0C], edx
    c.ecx = c.ecx + 0x8u;  // 002ADFFF add ecx, 0x08
    W32(c.ecx + 0x8u, c.edx);  // 002AE002 mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.edx);  // 002AE005 mov [ecx+0x0C], edx
    c.ecx = c.ecx + 0x8u;  // 002AE008 add ecx, 0x08
    W32(c.ecx + 0x8u, c.edx);  // 002AE00B mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.edx);  // 002AE00E mov [ecx+0x0C], edx
    c.ecx = c.ecx + 0x8u;  // 002AE011 add ecx, 0x08
    W32(c.ecx + 0x8u, c.edx);  // 002AE014 mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.edx);  // 002AE017 mov [ecx+0x0C], edx
    c.ecx = c.ecx + 0x8u;  // 002AE01A add ecx, 0x08
    W32(c.eax + 0x38u, c.edx);  // 002AE01D mov [eax+0x38], edx
    W32(c.eax + 0xCu, c.edx);  // 002AE020 mov [eax+0x0C], edx
    W32(c.eax + 0x14u, c.edx);  // 002AE023 mov [eax+0x14], edx
    W32(c.eax + 0x1Cu, c.edx);  // 002AE026 mov [eax+0x1C], edx
    W32(c.eax + 0x24u, c.edx);  // 002AE029 mov [eax+0x24], edx
    W32(c.eax + 0x2Cu, c.edx);  // 002AE02C mov [eax+0x2C], edx
    W32(c.eax + 0x34u, c.edx);  // 002AE02F mov [eax+0x34], edx
    return Ret(c);  // 002AE032 ret
}

// SpgManager_Unload (002AE040)
// SpgManager_Unload: the slot holding the id emptied (id -1, data 0). eax and edx that slot, or eax 0x20 and edx
// past the last slot when no slot holds it
void SpgManager_Unload(X86Context& c) {
    Push(c, c.esi);  // 002AE040 push esi
    c.esi = R32(c.esp + 0x8u);  // 002AE041 mov esi, [esp+0x08]
    c.eax = 0u;  // 002AE045 xor eax, eax
    c.edx = c.ecx + 0x4u;  // 002AE047 lea edx, [ecx+0x04]
    // 002AE04A lea ebx, [ebx] (filler)
loc_002AE050:
    if (R32(c.edx) != c.esi) {  // 002AE052 jz 0x002AE061
        c.eax = c.eax + 1u;  // 002AE054 inc eax
        c.edx = c.edx + 0xCu;  // 002AE055 add edx, 0x0C
        if (int32_t(c.eax) < int32_t(0x20u)) goto loc_002AE050;  // 002AE05B jl 0x002AE050
        c.esi = Pop(c);  // 002AE05D pop esi
        return Ret(c, 0x4);  // 002AE05E ret 0x04
    }
    c.eax = c.eax + c.eax * 2;  // 002AE061 lea eax, [eax+eax*2]
    c.eax = c.ecx + c.eax * 4 + 0x4u;  // 002AE064 lea eax, [ecx+eax*4+0x04]
    W32(c.eax, 0xFFFFFFFFu);  // 002AE068 mov dword ptr [eax], 0xFFFFFFFF
    W32(c.eax + 0x8u, 0x0u);  // 002AE06E mov dword ptr [eax+0x08], 0x00
    c.esi = Pop(c);  // 002AE075 pop esi
    return Ret(c, 0x4);  // 002AE076 ret 0x04
}

// Quat_FromRotationVector (002C90C0)
// Quat_FromRotationVector: the quaternion of the rotation about v (16 bytes) by its length: the identity (0, 0, 0,
// 1) for a zero length; else the axis times the sine of half the length and the cosine, normalized by their x87
// length (the recompiled fsin and fcos). The out quaternion is written as the game writes it, so an out that is v
// reads the parts already written. ah as lahf leaves it after the zero test
void Quat_FromRotationVector(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002C90C0 push ebp
    c.ebp = c.esp;  // 002C90C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002C90C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x40u;  // 002C90C6 sub esp, 0x40
    c.xmm[1] = M128(c.edx);  // 002C90C9 movaps xmm1, [edx]
    c.xmm[0] = c.xmm[1];  // 002C90CC movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 002C90CF mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 002C90D2 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 002C90D5 movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 002C90D8 shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 002C90DC shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002C90E0 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002C90E4 addss xmm0, xmm2
    c.xmm[2] = M128(0x82E680u);  // 002C90E8 movaps xmm2, [0x0082E680]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    M128(c.esp + 0x20u) = c.xmm[0];  // 002C90F2 movaps [esp+0x20], xmm0
    if (!((fa < fb || fa > fb))) {  // 002C90F7 jnz 0x002C911B
        c.eax = R32(c.esp + 0x20u);  // 002C90F9 mov eax, [esp+0x20]
        W32(c.esp + 0x10u, c.eax);  // 002C90FD mov [esp+0x10], eax
        c.eax = R32(c.esp + 0x24u);  // 002C9101 mov eax, [esp+0x24]
        W32(c.esp + 0x14u, c.eax);  // 002C9105 mov [esp+0x14], eax
        c.eax = R32(c.esp + 0x28u);  // 002C9109 mov eax, [esp+0x28]
        W32(c.esp + 0x18u, c.eax);  // 002C910D mov [esp+0x18], eax
        c.eax = R32(c.esp + 0x2Cu);  // 002C9111 mov eax, [esp+0x2C]
        W32(c.esp + 0x1Cu, c.eax);  // 002C9115 mov [esp+0x1C], eax
        goto loc_002C9159;  // 002C9119 jmp 0x002C9159
    }
    c.xmm[3] = M128(0x82E670u);  // 002C911B movaps xmm3, [0x0082E670]
    M128(c.esp + 0x30u) = c.xmm[0];  // 002C9122 movaps [esp+0x30], xmm0
    { float a = c.xmm[2].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 002C9127 rsqrtss xmm2, xmm0
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 002C912B movss [esp+0x30], xmm2
    c.xmm[2] = M128(c.esp + 0x30u);  // 002C9131 movaps xmm2, [esp+0x30]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002C9136 mulss xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 002C913A movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 002C913D mulss xmm4, xmm2
    c.xmm[2] = M128(0x82E660u);  // 002C9141 movaps xmm2, [0x0082E660]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 002C9148 subss xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002C914C mulss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002C9150 mulss xmm2, xmm3
    M128(c.esp + 0x10u) = c.xmm[2];  // 002C9154 movaps [esp+0x10], xmm2
loc_002C9159:
    LoadSS(c, 3, R32(c.esp + 0x10u));  // 002C9159 movss xmm3, dword ptr [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 002C915F xorps xmm0, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[0].f[0]));  // 002C9165 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002C9169 jp 0x002C918A
        W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 002C916B movss [ecx+0x08], xmm0
        W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 002C9170 movss [ecx+0x04], xmm0
        W32(c.ecx, c.xmm[0].u[0]);  // 002C9175 movss [ecx], xmm0
        LoadSS(c, 0, R32(0x83EB20u));  // 002C9179 movss xmm0, dword ptr [0x0083EB20]
        W32(c.ecx + 0xCu, c.xmm[0].u[0]);  // 002C9181 movss [ecx+0x0C], xmm0
        c.esp = c.ebp;  // 002C9186 mov esp, ebp
        c.ebp = Pop(c);  // 002C9188 pop ebp
        return Ret(c);  // 002C9189 ret
    }
    x87_push(c, double(F(c.esp + 0x10u)));  // 002C918A fld [esp+0x10]
    LoadSS(c, 2, R32(0x83EB20u));  // 002C918E movss xmm2, dword ptr [0x0083EB20]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002C9196 fmul [0x0083EB24]
    c.xmm[0] = c.xmm[2];  // 002C919C movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];  // 002C919F divss xmm0, xmm3
    { double v = ST(c, 0); x87_push(c, v); }  // 002C91A3 fld st0
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 002C91A5 fsin
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002C91A7 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 002C91AB mulps xmm1, xmm0
    c.xmm[3] = c.xmm[1];  // 002C91AE movaps xmm3, xmm1
    FstpF(c, c.esp + 0x8u);  // 002C91B1 fstp [esp+0x08]
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 002C91B5 movss xmm1, dword ptr [esp+0x08]
    { ST(c, 0) = std::cos(ST(c, 0)); c.fsw &= ~0x400; }  // 002C91BB fcos
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002C91BD shufps xmm1, xmm1, 0x00
    c.xmm[4] = c.xmm[1];  // 002C91C1 movaps xmm4, xmm1
    MulPs(c.xmm[4], c.xmm[3]);  // 002C91C4 mulps xmm4, xmm3
    c.xmm[5] = c.xmm[1];  // 002C91C7 movaps xmm5, xmm1
    M128(c.esp + 0x10u) = c.xmm[4];  // 002C91CA movaps [esp+0x10], xmm4
    LoadSS(c, 4, R32(c.esp + 0x10u));  // 002C91CF movss xmm4, dword ptr [esp+0x10]
    W32(c.ecx, c.xmm[4].u[0]);  // 002C91D5 movss [ecx], xmm4
    c.xmm[3] = M128(c.edx);  // 002C91D9 movaps xmm3, [edx]
    MulPs(c.xmm[3], c.xmm[0]);  // 002C91DC mulps xmm3, xmm0
    MulPs(c.xmm[5], c.xmm[3]);  // 002C91DF mulps xmm5, xmm3
    M128(c.esp + 0x20u) = c.xmm[5];  // 002C91E2 movaps [esp+0x20], xmm5
    LoadSS(c, 5, R32(c.esp + 0x24u));  // 002C91E7 movss xmm5, dword ptr [esp+0x24]
    W32(c.ecx + 0x4u, c.xmm[5].u[0]);  // 002C91ED movss [ecx+0x04], xmm5
    c.xmm[3] = M128(c.edx);  // 002C91F2 movaps xmm3, [edx]
    MulPs(c.xmm[3], c.xmm[0]);  // 002C91F5 mulps xmm3, xmm0
    MulPs(c.xmm[1], c.xmm[3]);  // 002C91F8 mulps xmm1, xmm3
    M128(c.esp + 0x30u) = c.xmm[1];  // 002C91FB movaps [esp+0x30], xmm1
    FstpF(c, c.esp + 0x8u);  // 002C9200 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x38u)));  // 002C9204 fld [esp+0x38]
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002C9208 fmul [esp+0x38]
    x87_push(c, double(F(c.esp + 0x24u)));  // 002C920C fld [esp+0x24]
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002C9210 fmul [esp+0x24]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002C9214 faddp st1, st0
    x87_push(c, double(F(c.esp + 0x8u)));  // 002C9216 fld [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002C921A fmul [esp+0x08]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002C921E faddp st1, st0
    x87_push(c, double(F(c.esp + 0x10u)));  // 002C9220 fld [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002C9224 fmul [esp+0x10]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002C9228 faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002C922A fsqrt
    FstpF(c, c.esp + 0xCu);  // 002C922C fstp [esp+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] / F(c.esp + 0xCu);  // 002C9230 divss xmm2, [esp+0x0C]
    c.xmm[0] = c.xmm[2];  // 002C9236 movaps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 002C9239 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002C923C mulss xmm1, xmm4
    W32(c.ecx, c.xmm[1].u[0]);  // 002C9240 movss [ecx], xmm1
    c.xmm[1] = c.xmm[0];  // 002C9244 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 002C9247 mulss xmm1, xmm5
    W32(c.ecx + 0x4u, c.xmm[1].u[0]);  // 002C924B movss [ecx+0x04], xmm1
    c.xmm[1] = c.xmm[0];  // 002C9250 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x38u));  // 002C9253 mulss xmm1, [esp+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x8u));  // 002C9259 mulss xmm0, [esp+0x08]
    W32(c.ecx + 0x8u, c.xmm[1].u[0]);  // 002C925F movss [ecx+0x08], xmm1
    W32(c.ecx + 0xCu, c.xmm[0].u[0]);  // 002C9264 movss [ecx+0x0C], xmm0
    c.esp = c.ebp;  // 002C9269 mov esp, ebp
    c.ebp = Pop(c);  // 002C926B pop ebp
    return Ret(c);  // 002C926C ret
}

// FS_LoadFile (002CA590): (path in ECX, optional length out in ESI): FS_ReadFile's buffer, null when the file is
// empty or missing (*length = 0 then).
void FS_LoadFile(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 002CA590 push ecx
    Push(c, c.edi);  // 002CA591 push edi
    c.edi = 0u;  // 002CA592 xor edi, edi
    if (c.esi != 0) {  // 002CA596 jz 0x002CA59A
        W32(c.esi, c.edi);  // 002CA598 mov [esi], edi
    }
    c.eax = c.esp + 0x4u;  // 002CA59A lea eax, [esp+0x04]
    Push(c, c.eax);  // 002CA59E push eax
    Push(c, c.ecx);  // 002CA59F push ecx
    CallAt(c, 0x002A1FD0, 0x002CA5A5);  // 002CA5A0 call 0x002A1FD0
    c.ecx = c.eax;  // 002CA5A5 mov ecx, eax
    c.esp = c.esp + 0x8u;  // 002CA5A7 add esp, 0x08
    if (int32_t(c.ecx) > 0) {  // 002CA5AC jle 0x002CA5BB
        ua = c.esi;
        c.eax = R32(c.esp + 0x4u);  // 002CA5B0 mov eax, [esp+0x04]
        if (ua == 0) goto loc_002CA5BD;  // 002CA5B4 jz 0x002CA5BD
        W32(c.esi, c.ecx);  // 002CA5B6 mov [esi], ecx
        c.edi = Pop(c);  // 002CA5B8 pop edi
        c.ecx = Pop(c);  // 002CA5B9 pop ecx
        return Ret(c);  // 002CA5BA ret
    }
    c.eax = c.edi;  // 002CA5BB mov eax, edi
loc_002CA5BD:
    c.edi = Pop(c);  // 002CA5BD pop edi
    c.ecx = Pop(c);  // 002CA5BE pop ecx
    return Ret(c);  // 002CA5BF ret
}

// Loc_Init (002CA9E0)
// Loc_Init: the localization cvar made, the language flag set for languages 8 to 12, the language cvar set, then
// the localized strings loaded (0x2ca5e0)
void Loc_Init(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x21u);  // 002CA9E0 push 0x21
    Push(c, 0x82E098u);  // 002CA9E2 push 0x82E098
    Push(c, 0x83349Cu);  // 002CA9E7 push 0x83349C
    CallAt(c, 0x0029C2D0, 0x002CA9F1);  // 002CA9EC call 0x0029C2D0
    c.eax = R32(0x93F7FCu);  // 002CA9F1 mov eax, [0x0093F7FC]
    c.eax = R32(c.eax + 0x20u);  // 002CA9F6 mov eax, [eax+0x20]
    c.esp = c.esp + 0xCu;  // 002CA9F9 add esp, 0x0C
    if (int32_t(c.eax) >= int32_t(0x8u)) {  // 002CA9FF jl 0x002CAA10
        ua = c.eax; ub = 0xCu;
        W32(0x93E750u, 0x1u);  // 002CAA04 mov dword ptr [0x0093E750], 0x01
        if (int32_t(ua) <= int32_t(ub)) goto loc_002CAA1A;  // 002CAA0E jle 0x002CAA1A
    }
    W32(0x93E750u, 0x0u);  // 002CAA10 mov dword ptr [0x0093E750], 0x00
loc_002CAA1A:
    Push(c, 0x1u);  // 002CAA1A push 0x01
    Push(c, 0x82E058u);  // 002CAA1C push 0x82E058
    Push(c, 0x833484u);  // 002CAA21 push 0x833484
    CallAt(c, 0x0029C030, 0x002CAA2B);  // 002CAA26 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002CAA2B add esp, 0x0C
    return Jump(c, 0x002CA5E0);  // 002CAA2E jmp 0x002CA5E0
}

// StaticInit_Mat44 (00378C10)
// StaticInit_Mat44: the identity matrix at 0x00909880 (its four rows built on the frame as 0 and 0x0083eb20, then
// copied by the matrix constructor 0x260d0); eax the matrix, ecx and edx the last row's last two words, xmm0 0 and
// xmm1 the one
void StaticInit_Mat44(X86Context& c) {
    c.esp = c.esp - 0x40u;  // 00378C10 sub esp, 0x40
    c.xmm[0] = X86Xmm{};  // 00378C13 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB20u));  // 00378C16 movss xmm1, dword ptr [0x0083EB20]
    c.eax = c.esp;  // 00378C1E lea eax, [esp]
    Push(c, c.eax);  // 00378C21 push eax
    c.ecx = c.esp + 0x14u;  // 00378C22 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00378C26 push ecx
    c.edx = c.esp + 0x28u;  // 00378C27 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00378C2B push edx
    c.eax = c.esp + 0x3Cu;  // 00378C2C lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00378C30 push eax
    c.ecx = 0x909880u;  // 00378C31 mov ecx, 0x909880
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00378C36 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00378C3C movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00378C42 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00378C48 movss [esp+0x1C], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00378C4E movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00378C54 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00378C5A movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00378C60 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00378C66 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 00378C6C movss [esp+0x34], xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00378C72 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00378C78 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 00378C7E movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00378C84 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00378C8A movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00378C90 movss [esp+0x4C], xmm0
    CallAt(c, 0x000260D0, 0x00378C9B);  // 00378C96 call 0x000260D0
    c.esp = c.esp + 0x40u;  // 00378C9B add esp, 0x40
    return Ret(c);  // 00378C9E ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00191A30) { decomp::exact::ScrField_IsStringSet_00191A30(ctx); }
DECOMP_FUNC(00191A90) { decomp::exact::ScrField_InitInt_00191A90(ctx); }
DECOMP_FUNC(00191AD0) { decomp::exact::ScrField_IsIntSet_00191AD0(ctx); }
DECOMP_FUNC(00191B30) { decomp::exact::ScrField_InitInt_00191B30(ctx); }
DECOMP_FUNC(00191B70) { decomp::exact::ScrField_IsIntSet_00191B70(ctx); }
DECOMP_FUNC(00191BD0) { decomp::exact::ScrField_InitInt_00191BD0(ctx); }
DECOMP_FUNC(00191C10) { decomp::exact::ScrField_IsIntSet_00191C10(ctx); }
DECOMP_FUNC(00191C70) { decomp::exact::ScrField_InitInt_00191C70(ctx); }
DECOMP_FUNC(00191CB0) { decomp::exact::ScrField_IsIntSet_00191CB0(ctx); }
DECOMP_FUNC(00191D10) { decomp::exact::ScrField_InitInt_00191D10(ctx); }
DECOMP_FUNC(00191D50) { decomp::exact::ScrField_IsIntSet_00191D50(ctx); }
DECOMP_FUNC(00191DB0) { decomp::exact::ScrField_InitInt_00191DB0(ctx); }
DECOMP_FUNC(00191DF0) { decomp::exact::ScrField_IsIntSet_00191DF0(ctx); }
DECOMP_FUNC(00191E50) { decomp::exact::ScrField_InitString_00191E50(ctx); }
DECOMP_FUNC(00191E80) { decomp::exact::ScrField_IsStringSet_00191E80(ctx); }
DECOMP_FUNC(00191EE0) { decomp::exact::ScrField_InitInt_00191EE0(ctx); }
DECOMP_FUNC(00191F20) { decomp::exact::ScrField_IsIntSet_00191F20(ctx); }
DECOMP_FUNC(00191F80) { decomp::exact::ScrField_InitString_00191F80(ctx); }
DECOMP_FUNC(00191FB0) { decomp::exact::ScrField_IsStringSet_00191FB0(ctx); }
DECOMP_FUNC(00192010) { decomp::exact::ScrField_InitString_00192010(ctx); }
DECOMP_FUNC(00192040) { decomp::exact::ScrField_IsStringSet_00192040(ctx); }
DECOMP_FUNC(001920A0) { decomp::exact::ScrField_InitInt_001920A0(ctx); }
DECOMP_FUNC(001920E0) { decomp::exact::ScrField_IsIntSet_001920E0(ctx); }
DECOMP_FUNC(00192260) { decomp::exact::ScrField_InitInt_00192260(ctx); }
DECOMP_FUNC(001922A0) { decomp::exact::ScrField_IsIntSet_001922A0(ctx); }
DECOMP_FUNC(00192300) { decomp::exact::ScrField_InitInt_00192300(ctx); }
DECOMP_FUNC(00192340) { decomp::exact::ScrField_IsIntSet_00192340(ctx); }
DECOMP_FUNC(001923A0) { decomp::exact::ScrField_InitFloat_001923A0(ctx); }
DECOMP_FUNC(001923F0) { decomp::exact::ScrField_IsFloatSet_001923F0(ctx); }
DECOMP_FUNC(00192480) { decomp::exact::ScrField_InitString_00192480(ctx); }
DECOMP_FUNC(001924B0) { decomp::exact::ScrField_IsStringSet_001924B0(ctx); }
DECOMP_FUNC(00192510) { decomp::exact::ScrField_InitInt_00192510(ctx); }
DECOMP_FUNC(00192550) { decomp::exact::ScrField_IsIntSet_00192550(ctx); }
DECOMP_FUNC(001925B0) { decomp::exact::ScrField_InitString_001925B0(ctx); }
DECOMP_FUNC(001925E0) { decomp::exact::ScrField_IsStringSet_001925E0(ctx); }
DECOMP_FUNC(00192640) { decomp::exact::ScrField_InitInt_00192640(ctx); }
DECOMP_FUNC(00192680) { decomp::exact::ScrField_IsIntSet_00192680(ctx); }
DECOMP_FUNC(001926E0) { decomp::exact::ScrField_InitString_001926E0(ctx); }
DECOMP_FUNC(00192710) { decomp::exact::ScrField_IsStringSet_00192710(ctx); }
DECOMP_FUNC(00192770) { decomp::exact::ScrField_InitFloat_00192770(ctx); }
DECOMP_FUNC(001927C0) { decomp::exact::ScrField_IsFloatSet_001927C0(ctx); }
DECOMP_FUNC(00192850) { decomp::exact::ScrField_InitFloat_00192850(ctx); }
DECOMP_FUNC(001928A0) { decomp::exact::ScrField_IsFloatSet_001928A0(ctx); }
DECOMP_FUNC(00192930) { decomp::exact::ScrField_InitInt_00192930(ctx); }
DECOMP_FUNC(00192970) { decomp::exact::ScrField_IsIntSet_00192970(ctx); }
DECOMP_FUNC(001929D0) { decomp::exact::ScrField_InitByte(ctx); }
DECOMP_FUNC(00192A80) { decomp::exact::ScrField_InitInt_00192A80(ctx); }
DECOMP_FUNC(00192AC0) { decomp::exact::ScrField_IsIntSet_00192AC0(ctx); }
DECOMP_FUNC(00192B20) { decomp::exact::ScrField_InitString_00192B20(ctx); }
DECOMP_FUNC(00192B50) { decomp::exact::ScrField_IsStringSet_00192B50(ctx); }
DECOMP_FUNC(00192BB0) { decomp::exact::ScrField_InitInt_00192BB0(ctx); }
DECOMP_FUNC(00192BF0) { decomp::exact::ScrField_IsIntSet_00192BF0(ctx); }
DECOMP_FUNC(00192C50) { decomp::exact::ScrField_InitInt_00192C50(ctx); }
DECOMP_FUNC(00192C90) { decomp::exact::ScrField_IsIntSet_00192C90(ctx); }
DECOMP_FUNC(00192CF0) { decomp::exact::ScrField_InitInt_00192CF0(ctx); }
DECOMP_FUNC(00192D30) { decomp::exact::ScrField_IsIntSet_00192D30(ctx); }
DECOMP_FUNC(00192D90) { decomp::exact::ScrField_InitString_00192D90(ctx); }
DECOMP_FUNC(00196830) { decomp::exact::ScrField_IsFloatSet_00196830(ctx); }
DECOMP_FUNC(001968C0) { decomp::exact::ScrField_InitInt_001968C0(ctx); }
DECOMP_FUNC(00196900) { decomp::exact::ScrField_IsIntSet_00196900(ctx); }
DECOMP_FUNC(00196960) { decomp::exact::ScrField_InitFloat_00196960(ctx); }
DECOMP_FUNC(001969B0) { decomp::exact::ScrField_IsFloatSet_001969B0(ctx); }
DECOMP_FUNC(00196A40) { decomp::exact::ScrField_InitFloat_00196A40(ctx); }
DECOMP_FUNC(00196A90) { decomp::exact::ScrField_IsFloatSet_00196A90(ctx); }
DECOMP_FUNC(00196B20) { decomp::exact::ScrField_InitInt_00196B20(ctx); }
DECOMP_FUNC(00196B60) { decomp::exact::ScrField_IsIntSet_00196B60(ctx); }
DECOMP_FUNC(00196BC0) { decomp::exact::ScrField_InitByte_00196BC0(ctx); }
DECOMP_FUNC(00196C70) { decomp::exact::ScrField_InitFloat_00196C70(ctx); }
DECOMP_FUNC(00196CC0) { decomp::exact::ScrField_IsFloatSet_00196CC0(ctx); }
DECOMP_FUNC(00196D50) { decomp::exact::ScrField_InitFloat_00196D50(ctx); }
DECOMP_FUNC(00196DA0) { decomp::exact::ScrField_IsFloatSet_00196DA0(ctx); }
DECOMP_FUNC(00196E30) { decomp::exact::ScrField_InitInt_00196E30(ctx); }
DECOMP_FUNC(00196E70) { decomp::exact::ScrField_IsIntSet_00196E70(ctx); }
DECOMP_FUNC(00196F80) { decomp::exact::ScrField_InitInt_00196F80(ctx); }
DECOMP_FUNC(00196FC0) { decomp::exact::ScrField_IsIntSet_00196FC0(ctx); }
DECOMP_FUNC(00197020) { decomp::exact::ScrField_InitInt_00197020(ctx); }
DECOMP_FUNC(00197060) { decomp::exact::ScrField_IsIntSet_00197060(ctx); }
DECOMP_FUNC(001970C0) { decomp::exact::ScrField_InitInt_001970C0(ctx); }
DECOMP_FUNC(00197100) { decomp::exact::ScrField_IsIntSet_00197100(ctx); }
DECOMP_FUNC(00197160) { decomp::exact::ScrField_InitInt_00197160(ctx); }
DECOMP_FUNC(001971A0) { decomp::exact::ScrField_IsIntSet_001971A0(ctx); }
DECOMP_FUNC(001972B0) { decomp::exact::ScrField_InitInt_001972B0(ctx); }
DECOMP_FUNC(001972F0) { decomp::exact::ScrField_IsIntSet_001972F0(ctx); }
DECOMP_FUNC(00197470) { decomp::exact::ScrField_InitByte_00197470(ctx); }
DECOMP_FUNC(00197520) { decomp::exact::ScrField_InitString_00197520(ctx); }
DECOMP_FUNC(00197550) { decomp::exact::ScrField_IsStringSet_00197550(ctx); }
DECOMP_FUNC(001975B0) { decomp::exact::ScrField_InitInt_001975B0(ctx); }
DECOMP_FUNC(001975F0) { decomp::exact::ScrField_IsIntSet_001975F0(ctx); }
DECOMP_FUNC(00197650) { decomp::exact::ScrField_InitFloat_00197650(ctx); }
DECOMP_FUNC(001976A0) { decomp::exact::ScrField_IsFloatSet_001976A0(ctx); }
DECOMP_FUNC(00197730) { decomp::exact::ScrField_InitInt_00197730(ctx); }
DECOMP_FUNC(00197770) { decomp::exact::ScrField_IsIntSet_00197770(ctx); }
DECOMP_FUNC(001977D0) { decomp::exact::ScrField_InitString_001977D0(ctx); }
DECOMP_FUNC(00197800) { decomp::exact::ScrField_IsStringSet_00197800(ctx); }
DECOMP_FUNC(00197860) { decomp::exact::ScrField_InitString_00197860(ctx); }
DECOMP_FUNC(00197890) { decomp::exact::ScrField_IsStringSet_00197890(ctx); }
DECOMP_FUNC(001978F0) { decomp::exact::ScrField_InitInt_001978F0(ctx); }
DECOMP_FUNC(00197930) { decomp::exact::ScrField_IsIntSet_00197930(ctx); }
DECOMP_FUNC(00197990) { decomp::exact::ScrField_InitInt_00197990(ctx); }
DECOMP_FUNC(001979D0) { decomp::exact::ScrField_IsIntSet_001979D0(ctx); }
DECOMP_FUNC(00197A30) { decomp::exact::ScrField_InitInt_00197A30(ctx); }
DECOMP_FUNC(00197A70) { decomp::exact::ScrField_IsIntSet_00197A70(ctx); }
DECOMP_FUNC(00197AD0) { decomp::exact::ScrField_InitInt_00197AD0(ctx); }
DECOMP_FUNC(00197B10) { decomp::exact::ScrField_IsIntSet_00197B10(ctx); }
DECOMP_FUNC(00197B70) { decomp::exact::ScrField_InitInt_00197B70(ctx); }
DECOMP_FUNC(00197BB0) { decomp::exact::ScrField_IsIntSet_00197BB0(ctx); }
DECOMP_FUNC(00197C10) { decomp::exact::ScrField_InitInt_00197C10(ctx); }
DECOMP_FUNC(00197C50) { decomp::exact::ScrField_IsIntSet_00197C50(ctx); }
DECOMP_FUNC(00197CB0) { decomp::exact::ScrField_InitFloat_00197CB0(ctx); }
DECOMP_FUNC(001A3FB0) { decomp::exact::ScrField_IsTrue(ctx); }
DECOMP_FUNC(001A4010) { decomp::exact::ScrField_InitZero_001A4010(ctx); }
DECOMP_FUNC(001A4050) { decomp::exact::ScrField_IsTrue_001A4050(ctx); }
DECOMP_FUNC(001A40B0) { decomp::exact::ScrField_InitZero_001A40B0(ctx); }
DECOMP_FUNC(001A40F0) { decomp::exact::ScrField_IsTrue_001A40F0(ctx); }
DECOMP_FUNC(001A4150) { decomp::exact::ScrField_InitZero_001A4150(ctx); }
DECOMP_FUNC(001A4190) { decomp::exact::ScrField_IsTrue_001A4190(ctx); }
DECOMP_FUNC(001A41F0) { decomp::exact::ScrField_InitZero_001A41F0(ctx); }
DECOMP_FUNC(001A4230) { decomp::exact::ScrField_IsTrue_001A4230(ctx); }
DECOMP_FUNC(001A4290) { decomp::exact::ScrField_InitString_001A4290(ctx); }
DECOMP_FUNC(001A42C0) { decomp::exact::ScrField_InitZero_001A42C0(ctx); }
DECOMP_FUNC(001A4300) { decomp::exact::ScrField_IsTrue_001A4300(ctx); }
DECOMP_FUNC(001A4360) { decomp::exact::ScrField_InitZero_001A4360(ctx); }
DECOMP_FUNC(001A43A0) { decomp::exact::ScrField_IsTrue_001A43A0(ctx); }
DECOMP_FUNC(001A4400) { decomp::exact::ScrField_InitZero_001A4400(ctx); }
DECOMP_FUNC(001A4440) { decomp::exact::ScrField_IsTrue_001A4440(ctx); }
DECOMP_FUNC(001A44A0) { decomp::exact::ScrField_InitZero_001A44A0(ctx); }
DECOMP_FUNC(001A44E0) { decomp::exact::ScrField_IsTrue_001A44E0(ctx); }
DECOMP_FUNC(00222F20) { decomp::exact::Sys_GetEvent(ctx); }
DECOMP_FUNC(00222FA0) { decomp::exact::Sys_QueEvent(ctx); }
DECOMP_FUNC(00223020) { decomp::exact::FS_ReadItems(ctx); }
DECOMP_FUNC(00223040) { decomp::exact::FS_DirectoryHasFiles(ctx); }
DECOMP_FUNC(002490C0) { decomp::exact::VehNode_Alloc(ctx); }
DECOMP_FUNC(002789F0) { decomp::exact::Angles2Normalize180(ctx); }
DECOMP_FUNC(0028E3E0) { decomp::exact::Pak_FindZoneToUnload(ctx); }
DECOMP_FUNC(0028E460) { decomp::exact::Pak_FindNextZoneToLoad(ctx); }
DECOMP_FUNC(0028E550) { decomp::exact::MemContext_FindById(ctx); }
DECOMP_FUNC(0028F5C0) { decomp::exact::Pak_FindZoneByName(ctx); }
DECOMP_FUNC(0028FCC0) { decomp::exact::MemContextScope_Enter(ctx); }
DECOMP_FUNC(00290020) { decomp::exact::Pak_Init(ctx); }
DECOMP_FUNC(00297500) { decomp::exact::MatrixInverse43(ctx); }
DECOMP_FUNC(002975C0) { decomp::exact::VectorNormalize2(ctx); }
DECOMP_FUNC(00297700) { decomp::exact::Vec2Normalize(ctx); }
DECOMP_FUNC(00297770) { decomp::exact::VectorNormalize(ctx); }
DECOMP_FUNC(00297990) { decomp::exact::FS_FreeSearchPaths(ctx); }
DECOMP_FUNC(00297A60) { decomp::exact::FS_Write(ctx); }
DECOMP_FUNC(00297D70) { decomp::exact::FS_FCloseFile(ctx); }
DECOMP_FUNC(00297DF0) { decomp::exact::FS_CopyFile(ctx); }
DECOMP_FUNC(00298000) { decomp::exact::FS_filelength(ctx); }
DECOMP_FUNC(00298050) { decomp::exact::FS_SeekEnd(ctx); }
DECOMP_FUNC(002A8410) { decomp::exact::Com_InitNodeRing(ctx); }
DECOMP_FUNC(002ADFE0) { decomp::exact::EntNotifyCallbacks_Init(ctx); }
DECOMP_FUNC(002AE040) { decomp::exact::SpgManager_Unload(ctx); }
DECOMP_FUNC(002C90C0) { decomp::exact::Quat_FromRotationVector(ctx); }
DECOMP_FUNC(002CA590) { decomp::exact::FS_LoadFile(ctx); }
DECOMP_FUNC(002CA9E0) { decomp::exact::Loc_Init(ctx); }
DECOMP_FUNC(00378C10) { decomp::exact::StaticInit_Mat44(ctx); }
