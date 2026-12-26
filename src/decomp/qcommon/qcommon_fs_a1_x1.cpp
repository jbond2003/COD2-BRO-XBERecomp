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

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// Func_00248DB0 (00248DB0)
// Cmd_NglStats_f, Cmd_Invinc_f, Cmd_List_f, Cmd_Echo_f: commands left empty in this build
void Func_00248DB0(X86Context& c) {
    return Ret(c);  // 00248DB0 ret
}

// Q_CleanStrLower (00248DD0)
// Q_CleanStrLower: src copied to dest without control characters (below 0x20, signed) and the colour escapes (0x1b
// and the byte after it), each character through tolower (0x001eed48, at the game's esp below its two pushes); dest
// ends in a 0. eax as the game leaves it (the last byte read into its al), ecx and edx as tolower leaves them
void Q_CleanStrLower(X86Context& c) {
    Push(c, c.esi);  // 00248DD0 push esi
    Push(c, c.edi);  // 00248DD1 push edi
    c.esi = c.ecx;  // 00248DD2 mov esi, ecx
    c.edi = c.eax;  // 00248DD4 mov edi, eax
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 00248DD6 mov al, byte ptr [esi]
    if ((c.eax & 0xFF) == 0) goto loc_00248E03;  // 00248DDA jz 0x00248E03
    // 00248DDC lea esp, [esp] (filler)
loc_00248DE0:
    if ((c.eax & 0xFF) == 0x1Bu) {  // 00248DE2 jnz 0x00248DE9
        c.esi = c.esi + 0x2u;  // 00248DE4 add esi, 0x02
        goto loc_00248DFD;  // 00248DE7 jmp 0x00248DFD
    }
    if (int8_t((c.eax & 0xFF)) >= int8_t(0x20u)) {  // 00248DEB jl 0x00248DFC
        c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 00248DED movsx eax, al
        Push(c, c.eax);  // 00248DF0 push eax
        CallAt(c, 0x001EED48, 0x00248DF6);  // 00248DF1 call 0x001EED48
        c.esp = c.esp + 0x4u;  // 00248DF6 add esp, 0x04
        W8(c.edi, uint8_t((c.eax & 0xFF)));  // 00248DF9 mov byte ptr [edi], al
        c.edi = c.edi + 1u;  // 00248DFB inc edi
    }
    c.esi = c.esi + 1u;  // 00248DFC inc esi
loc_00248DFD:
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 00248DFD mov al, byte ptr [esi]
    if ((c.eax & 0xFF) != 0) goto loc_00248DE0;  // 00248E01 jnz 0x00248DE0
loc_00248E03:
    W8(c.edi, uint8_t(0x0u));  // 00248E03 mov byte ptr [edi], 0x00
    c.edi = Pop(c);  // 00248E06 pop edi
    c.esi = Pop(c);  // 00248E07 pop esi
    return Ret(c);  // 00248E08 ret
}

// Cmd_SetSpawnPt_f (0024D200)
// Cmd_SetSpawnPt_f: "setspawnpt n": the argument copied (0x7f characters at most) into the game's frame and read as
// a number, which nothing keeps
void Cmd_SetSpawnPt_f(X86Context& c) {
    c.eax = R32(0x934248u);  // 0024D200 mov eax, [0x00934248]
    c.esp = c.esp - 0x80u;  // 0024D205 sub esp, 0x80
    if (c.eax == 0x2u) {  // 0024D20E jnz 0x0024D237
        c.eax = R32(0x92DF94u);  // 0024D210 mov eax, [0x0092DF94]
        Push(c, 0x7Fu);  // 0024D215 push 0x7F
        Push(c, c.eax);  // 0024D217 push eax
        c.ecx = c.esp + 0x8u;  // 0024D218 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0024D21C push ecx
        CallAt(c, 0x001EED80, 0x0024D222);  // 0024D21D call 0x001EED80
        c.edx = c.esp + 0xCu;  // 0024D222 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0024D226 push edx
        W8(c.esp + 0x8Fu, uint8_t(0x0u));  // 0024D227 mov byte ptr [esp+0x8F], 0x00
        CallAt(c, 0x001EEB81, 0x0024D234);  // 0024D22F call 0x001EEB81
        c.esp = c.esp + 0x10u;  // 0024D234 add esp, 0x10
    }
    c.esp = c.esp + 0x80u;  // 0024D237 add esp, 0x80
    return Ret(c);  // 0024D23D ret
}

// Func_0024D240 (0024D240)
void Func_0024D240(X86Context& c) {
    return Ret(c);  // 0024D240 ret
}

// Cmd_Where_f (00250A10)
// Cmd_Where_f: the player's origin sent to its client and kept as text (in single player only)
void Cmd_Where_f(X86Context& c) {
    c.eax = R32(0x93FCD8u);  // 00250A10 mov eax, [0x0093FCD8]
    c.ecx = R32(c.eax + 0x20u);  // 00250A15 mov ecx, [eax+0x20]
    if (c.ecx != 0) goto loc_00250A6B;  // 00250A1A jnz 0x00250A6B
    Push(c, c.esi);  // 00250A1C push esi
    c.esi = R32(c.esp + 0x8u);  // 00250A1D mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x23Cu);  // 00250A21 mov eax, [esi+0x23C]
    if (c.eax == 0) goto loc_00250A6A;  // 00250A29 jz 0x00250A6A
    Push(c, c.edi);  // 00250A2B push edi
    c.edi = R32(c.esi + 0x224u);  // 00250A2C mov edi, [esi+0x224]
    CallAt(c, 0x002B78B0, 0x00250A37);  // 00250A32 call 0x002B78B0
    Push(c, c.eax);  // 00250A37 push eax
    Push(c, 0x83BCBCu);  // 00250A38 push 0x83BCBC
    CallAt(c, 0x002A93D0, 0x00250A42);  // 00250A3D call 0x002A93D0
    Push(c, c.edi);  // 00250A42 push edi
    CallAt(c, 0x002BFFD0, 0x00250A48);  // 00250A43 call 0x002BFFD0
    c.eax = R32(c.esi + 0x23Cu);  // 00250A48 mov eax, [esi+0x23C]
    c.esp = c.esp + 0xCu;  // 00250A4E add esp, 0x0C
    CallAt(c, 0x002B78B0, 0x00250A56);  // 00250A51 call 0x002B78B0
    c.edx = 0x947F18u;  // 00250A56 mov edx, 0x947F18
    c.edi = Pop(c);  // 00250A5B pop edi
    // 00250A5C lea esp, [esp] (filler)
loc_00250A60:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00250A60 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00250A62 inc eax
    W8(c.edx, uint8_t((c.ecx & 0xFF)));  // 00250A63 mov byte ptr [edx], cl
    c.edx = c.edx + 1u;  // 00250A65 inc edx
    if ((c.ecx & 0xFF) != 0) goto loc_00250A60;  // 00250A68 jnz 0x00250A60
loc_00250A6A:
    c.esi = Pop(c);  // 00250A6A pop esi
loc_00250A6B:
    return Ret(c);  // 00250A6B ret
}

// Cmd_UFO_f (00251450)
// Cmd_UFO_f: the client's ufo flag toggled, with its message
void Cmd_UFO_f(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x954F34u);  // 00251450 mov eax, [0x00954F34]
    ua = c.eax;
    Push(c, c.esi);  // 00251457 push esi
    if (ua == 0) {  // 00251458 jnz 0x00251479
        c.eax = R32(c.esp + 0x8u);  // 0025145A mov eax, [esp+0x08]
        c.esi = R32(c.eax + 0x224u);  // 0025145E mov esi, [eax+0x224]
        Push(c, 0x83BD78u);  // 00251464 push 0x83BD78
        CallAt(c, 0x002A93D0, 0x0025146E);  // 00251469 call 0x002A93D0
        Push(c, c.esi);  // 0025146E push esi
        CallAt(c, 0x002BFFD0, 0x00251474);  // 0025146F call 0x002BFFD0
        c.esp = c.esp + 0x8u;  // 00251474 add esp, 0x08
        c.esi = Pop(c);  // 00251477 pop esi
        return Ret(c);  // 00251478 ret
    }
    c.esi = R32(c.esp + 0x8u);  // 00251479 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x350u);  // 0025147D mov eax, [esi+0x350]
    if (int32_t(c.eax) <= 0) {  // 00251485 jnle 0x002514A2
        c.esi = R32(c.esi + 0x224u);  // 00251487 mov esi, [esi+0x224]
        Push(c, 0x83BD58u);  // 0025148D push 0x83BD58
        CallAt(c, 0x002A93D0, 0x00251497);  // 00251492 call 0x002A93D0
        Push(c, c.esi);  // 00251497 push esi
        CallAt(c, 0x002BFFD0, 0x0025149D);  // 00251498 call 0x002BFFD0
        c.esp = c.esp + 0x8u;  // 0025149D add esp, 0x08
        c.esi = Pop(c);  // 002514A0 pop esi
        return Ret(c);  // 002514A1 ret
    }
    c.eax = R32(c.esi + 0x23Cu);  // 002514A2 mov eax, [esi+0x23C]
    c.ecx = R32(c.eax + 0x588u);  // 002514A8 mov ecx, [eax+0x588]
    ua = c.ecx;
    Push(c, c.edi);  // 002514B0 push edi
    c.edi = 0x83BCD4u;  // 002514B1 mov edi, 0x83BCD4
    if (ua == 0) {  // 002514B6 jnz 0x002514BD
        c.edi = 0x83BCC8u;  // 002514B8 mov edi, 0x83BCC8
    }
    c.edx = 0u;  // 002514BD xor edx, edx
    SetLow8(c.edx, (c.ecx == 0) ? 1u : 0u);  // 002514C1 setz dl
    Push(c, c.edi);  // 002514C4 push edi
    Push(c, 0x831D5Cu);  // 002514C5 push 0x831D5C
    W32(c.eax + 0x588u, c.edx);  // 002514CA mov [eax+0x588], edx
    c.esi = R32(c.esi + 0x224u);  // 002514D0 mov esi, [esi+0x224]
    CallAt(c, 0x002A93D0, 0x002514DB);  // 002514D6 call 0x002A93D0
    Push(c, c.esi);  // 002514DB push esi
    CallAt(c, 0x002BFFD0, 0x002514E1);  // 002514DC call 0x002BFFD0
    c.esp = c.esp + 0xCu;  // 002514E1 add esp, 0x0C
    c.edi = Pop(c);  // 002514E4 pop edi
    c.esi = Pop(c);  // 002514E5 pop esi
    return Ret(c);  // 002514E6 ret
}

// Cmd_Noclip_f (002514F0)
// Cmd_Noclip_f: the client's noclip flag toggled, the global noclip byte set to match, with its message
void Cmd_Noclip_f(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x954F34u);  // 002514F0 mov eax, [0x00954F34]
    ua = c.eax;
    Push(c, c.esi);  // 002514F7 push esi
    if (ua == 0) {  // 002514F8 jnz 0x00251519
        c.eax = R32(c.esp + 0x8u);  // 002514FA mov eax, [esp+0x08]
        c.esi = R32(c.eax + 0x224u);  // 002514FE mov esi, [eax+0x224]
        Push(c, 0x83BD78u);  // 00251504 push 0x83BD78
        CallAt(c, 0x002A93D0, 0x0025150E);  // 00251509 call 0x002A93D0
        Push(c, c.esi);  // 0025150E push esi
        CallAt(c, 0x002BFFD0, 0x00251514);  // 0025150F call 0x002BFFD0
        c.esp = c.esp + 0x8u;  // 00251514 add esp, 0x08
        c.esi = Pop(c);  // 00251517 pop esi
        return Ret(c);  // 00251518 ret
    }
    c.esi = R32(c.esp + 0x8u);  // 00251519 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x350u);  // 0025151D mov eax, [esi+0x350]
    if (int32_t(c.eax) <= 0) {  // 00251525 jnle 0x00251542
        c.esi = R32(c.esi + 0x224u);  // 00251527 mov esi, [esi+0x224]
        Push(c, 0x83BD58u);  // 0025152D push 0x83BD58
        CallAt(c, 0x002A93D0, 0x00251537);  // 00251532 call 0x002A93D0
        Push(c, c.esi);  // 00251537 push esi
        CallAt(c, 0x002BFFD0, 0x0025153D);  // 00251538 call 0x002BFFD0
        c.esp = c.esp + 0x8u;  // 0025153D add esp, 0x08
        c.esi = Pop(c);  // 00251540 pop esi
        return Ret(c);  // 00251541 ret
    }
    c.eax = R32(c.esi + 0x23Cu);  // 00251542 mov eax, [esi+0x23C]
    c.ecx = R32(c.eax + 0x584u);  // 00251548 mov ecx, [eax+0x584]
    ua = c.ecx;
    Push(c, c.edi);  // 00251550 push edi
    if (ua != 0) {  // 00251551 jz 0x00251561
        c.edi = 0x831D78u;  // 00251553 mov edi, 0x831D78
        W8(0x95F679u, uint8_t(0x0u));  // 00251558 mov byte ptr [0x0095F679], 0x00
        goto loc_0025156D;  // 0025155F jmp 0x0025156D
    }
    c.edi = 0x831D68u;  // 00251561 mov edi, 0x831D68
    W8(0x95F679u, uint8_t(0x1u));  // 00251566 mov byte ptr [0x0095F679], 0x01
loc_0025156D:
    c.edx = 0u;  // 0025156D xor edx, edx
    SetLow8(c.edx, (c.ecx == 0) ? 1u : 0u);  // 00251571 setz dl
    Push(c, c.edi);  // 00251574 push edi
    Push(c, 0x831D5Cu);  // 00251575 push 0x831D5C
    W32(c.eax + 0x584u, c.edx);  // 0025157A mov [eax+0x584], edx
    c.esi = R32(c.esi + 0x224u);  // 00251580 mov esi, [esi+0x224]
    CallAt(c, 0x002A93D0, 0x0025158B);  // 00251586 call 0x002A93D0
    Push(c, c.esi);  // 0025158B push esi
    CallAt(c, 0x002BFFD0, 0x00251591);  // 0025158C call 0x002BFFD0
    c.esp = c.esp + 0xCu;  // 00251591 add esp, 0x0C
    c.edi = Pop(c);  // 00251594 pop edi
    c.esi = Pop(c);  // 00251595 pop esi
    return Ret(c);  // 00251596 ret
}

// Cmd_Notarget_f (002515A0)
// Cmd_Notarget_f: the entity's notarget flag (2) toggled, the global notarget byte set to match, with its message
void Cmd_Notarget_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x954F34u);  // 002515A0 mov eax, [0x00954F34]
    ua = c.eax;
    c.eax = R32(c.esp + 0x4u);  // 002515A7 mov eax, [esp+0x04]
    Push(c, c.esi);  // 002515AB push esi
    if (ua == 0) {  // 002515AC jnz 0x002515C9
        c.esi = R32(c.eax + 0x224u);  // 002515AE mov esi, [eax+0x224]
        Push(c, 0x83BD78u);  // 002515B4 push 0x83BD78
        CallAt(c, 0x002A93D0, 0x002515BE);  // 002515B9 call 0x002A93D0
        Push(c, c.esi);  // 002515BE push esi
        CallAt(c, 0x002BFFD0, 0x002515C4);  // 002515BF call 0x002BFFD0
        c.esp = c.esp + 0x8u;  // 002515C4 add esp, 0x08
        c.esi = Pop(c);  // 002515C7 pop esi
        return Ret(c);  // 002515C8 ret
    }
    c.ecx = R32(c.eax + 0x350u);  // 002515C9 mov ecx, [eax+0x350]
    if (int32_t(c.ecx) <= 0) {  // 002515D1 jnle 0x002515EE
        c.esi = R32(c.eax + 0x224u);  // 002515D3 mov esi, [eax+0x224]
        Push(c, 0x83BD58u);  // 002515D9 push 0x83BD58
        CallAt(c, 0x002A93D0, 0x002515E3);  // 002515DE call 0x002A93D0
        Push(c, c.esi);  // 002515E3 push esi
        CallAt(c, 0x002BFFD0, 0x002515E9);  // 002515E4 call 0x002BFFD0
        c.esp = c.esp + 0x8u;  // 002515E9 add esp, 0x08
        c.esi = Pop(c);  // 002515EC pop esi
        return Ret(c);  // 002515ED ret
    }
    c.edx = R32(c.eax + 0x2A4u);  // 002515EE mov edx, [eax+0x2A4]
    c.edx = c.edx ^ 0x2u;  // 002515F4 xor edx, 0x02
    SetLow8(c.ecx, (c.edx & 0xFF));  // 002515F7 mov cl, dl
    ua = (c.ecx & 0xFF); ub = 0x2u;
    W32(c.eax + 0x2A4u, c.edx);  // 002515FC mov [eax+0x2A4], edx
    if ((ua & ub) == 0) {  // 00251602 jnz 0x00251612
        c.ecx = 0x83BCF0u;  // 00251604 mov ecx, 0x83BCF0
        W8(0x95F67Au, uint8_t(0x0u));  // 00251609 mov byte ptr [0x0095F67A], 0x00
        goto loc_0025161E;  // 00251610 jmp 0x0025161E
    }
    c.ecx = 0x83BCE0u;  // 00251612 mov ecx, 0x83BCE0
    W8(0x95F67Au, uint8_t(0x1u));  // 00251617 mov byte ptr [0x0095F67A], 0x01
loc_0025161E:
    c.esi = R32(c.eax + 0x224u);  // 0025161E mov esi, [eax+0x224]
    Push(c, c.ecx);  // 00251624 push ecx
    Push(c, 0x831D5Cu);  // 00251625 push 0x831D5C
    CallAt(c, 0x002A93D0, 0x0025162F);  // 0025162A call 0x002A93D0
    Push(c, c.esi);  // 0025162F push esi
    CallAt(c, 0x002BFFD0, 0x00251635);  // 00251630 call 0x002BFFD0
    c.esp = c.esp + 0xCu;  // 00251635 add esp, 0x0C
    c.esi = Pop(c);  // 00251638 pop esi
    return Ret(c);  // 00251639 ret
}

// Com_StringContains (00293D20)
// Com_StringContains: the first place in str where sub appears (compared as is, or through the C library's toupper
// when casesensitive is 0), or 0. The search runs on the game's own argument slot (str moved on by one each step);
// ecx and edx as the game leaves them
void Com_StringContains(X86Context& c) {
    uint32_t fa = 0, fb = 0;
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00293D20 sub esp, 0x08
    Push(c, c.ebx);  // 00293D23 push ebx
    Push(c, c.ebp);  // 00293D24 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 00293D25 mov ebp, [esp+0x18]
    Push(c, c.esi);  // 00293D29 push esi
    Push(c, c.edi);  // 00293D2A push edi
    c.edi = R32(c.esp + 0x1Cu);  // 00293D2B mov edi, [esp+0x1C]
    c.eax = c.edi;  // 00293D2F mov eax, edi
    c.edx = c.eax + 0x1u;  // 00293D31 lea edx, [eax+0x01]
loc_00293D34:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00293D34 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00293D36 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00293D34;  // 00293D39 jnz 0x00293D34
    c.eax = c.eax - c.edx;  // 00293D3B sub eax, edx
    c.ecx = c.eax;  // 00293D3D mov ecx, eax
    c.eax = c.ebp;  // 00293D3F mov eax, ebp
    c.esi = c.eax + 0x1u;  // 00293D41 lea esi, [eax+0x01]
loc_00293D44:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 00293D44 mov dl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00293D46 inc eax
    if ((c.edx & 0xFF) != 0) goto loc_00293D44;  // 00293D49 jnz 0x00293D44
    c.eax = c.eax - c.esi;  // 00293D4B sub eax, esi
    ua = c.ecx; ub = c.eax;
    c.ecx = c.ecx - c.eax;  // 00293D4D sub ecx, eax
    W32(c.esp + 0x14u, c.ecx);  // 00293D4F mov [esp+0x14], ecx
    W32(c.esp + 0x10u, 0x0u);  // 00293D53 mov dword ptr [esp+0x10], 0x00
    if (int32_t(ua - ub) < 0) goto loc_00293DC9;  // 00293D5B js 0x00293DC9
    c.edi = c.edi - c.ebp;  // 00293D5D sub edi, ebp
loc_00293D60:
    SetLow8(c.eax, uint32_t(R8(c.ebp)));  // 00293D60 mov al, byte ptr [ebp]
    c.ebx = 0u;  // 00293D63 xor ebx, ebx
    if ((c.eax & 0xFF) == 0) goto loc_00293DA8;  // 00293D67 jz 0x00293DA8
    c.esi = c.ebp;  // 00293D69 mov esi, ebp
    goto loc_00293D70;  // 00293D6B jmp 0x00293D70
loc_00293D70:
    c.eax = R32(c.esp + 0x24u);  // 00293D70 mov eax, [esp+0x24]
    if (c.eax != 0) {  // 00293D76 jz 0x00293D7F
        SetLow8(c.eax, uint32_t(R8(c.edi + c.esi * 1)));  // 00293D78 mov al, byte ptr [edi+esi*1]
        fa = (c.eax & 0xFF); fb = uint32_t(R8(c.esi));  // 00293D7B cmp al, byte ptr [esi]
        goto loc_00293D9D;  // 00293D7D jmp 0x00293D9D
    }
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.edi + c.esi * 1)))));  // 00293D7F movsx ecx, byte ptr [edi+esi*1]
    Push(c, c.ecx);  // 00293D83 push ecx
    CallAt(c, 0x001EFD6D, 0x00293D89);  // 00293D84 call 0x001EFD6D
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi)))));  // 00293D89 movsx edx, byte ptr [esi]
    Push(c, c.edx);  // 00293D8C push edx
    c.ebp = c.eax;  // 00293D8D mov ebp, eax
    CallAt(c, 0x001EFD6D, 0x00293D94);  // 00293D8F call 0x001EFD6D
    c.esp = c.esp + 0x8u;  // 00293D94 add esp, 0x08
    fa = c.ebp; fb = c.eax;  // 00293D97 cmp ebp, eax
    c.ebp = R32(c.esp + 0x20u);  // 00293D99 mov ebp, [esp+0x20]
loc_00293D9D:
    if (fa != fb) goto loc_00293DA8;  // 00293D9D jnz 0x00293DA8
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 00293D9F mov al, byte ptr [esi+0x01]
    c.ebx = c.ebx + 1u;  // 00293DA2 inc ebx
    c.esi = c.esi + 1u;  // 00293DA3 inc esi
    if ((c.eax & 0xFF) != 0) goto loc_00293D70;  // 00293DA6 jnz 0x00293D70
loc_00293DA8:
    if (uint32_t(R8(c.ebx + c.ebp * 1)) == 0x0u) goto loc_00293DD3;  // 00293DAC jz 0x00293DD3
    c.eax = R32(c.esp + 0x10u);  // 00293DAE mov eax, [esp+0x10]
    c.esi = R32(c.esp + 0x1Cu);  // 00293DB2 mov esi, [esp+0x1C]
    c.ecx = R32(c.esp + 0x14u);  // 00293DB6 mov ecx, [esp+0x14]
    c.eax = c.eax + 1u;  // 00293DBA inc eax
    c.esi = c.esi + 1u;  // 00293DBB inc esi
    c.edi = c.edi + 1u;  // 00293DBC inc edi
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 00293DBF mov [esp+0x10], eax
    W32(c.esp + 0x1Cu, c.esi);  // 00293DC3 mov [esp+0x1C], esi
    if (int32_t(ua) <= int32_t(ub)) goto loc_00293D60;  // 00293DC7 jle 0x00293D60
loc_00293DC9:
    c.edi = Pop(c);  // 00293DC9 pop edi
    c.esi = Pop(c);  // 00293DCA pop esi
    c.ebp = Pop(c);  // 00293DCB pop ebp
    c.eax = 0u;  // 00293DCC xor eax, eax
    c.ebx = Pop(c);  // 00293DCE pop ebx
    c.esp = c.esp + 0x8u;  // 00293DCF add esp, 0x08
    return Ret(c);  // 00293DD2 ret
loc_00293DD3:
    c.eax = R32(c.esp + 0x1Cu);  // 00293DD3 mov eax, [esp+0x1C]
    c.edi = Pop(c);  // 00293DD7 pop edi
    c.esi = Pop(c);  // 00293DD8 pop esi
    c.ebp = Pop(c);  // 00293DD9 pop ebp
    c.ebx = Pop(c);  // 00293DDA pop ebx
    c.esp = c.esp + 0x8u;  // 00293DDB add esp, 0x08
    return Ret(c);  // 00293DDE ret
}

// DirToByte (00295B80)
// DirToByte: the index of the bytedirs table's direction (0x008d52d8, 0xa2 of them) with the largest dot product with
// dir, above 0 (the first wins a tie); 0 for no dir. al the answer (the rest of eax kept), cl 0xa2 and edx past the
// table after the loop, xmm0 the last dot product, xmm1 the best, xmm2 the last term (the other lanes 0)
void DirToByte(X86Context& c) {
    SetLow8(c.eax, 0u);  // 00295B80 xor al, al
    if (c.esi == 0) goto loc_00295BC8;  // 00295B84 jz 0x00295BC8
    c.xmm[1] = X86Xmm{};  // 00295B86 xorps xmm1, xmm1
    SetLow8(c.ecx, 0u);  // 00295B89 xor cl, cl
    c.edx = 0x8D52DCu;  // 00295B8B mov edx, 0x8D52DC
loc_00295B90:
    LoadSS(c, 0, R32(c.edx + 0x4u));  // 00295B90 movss xmm0, dword ptr [edx+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x8u));  // 00295B95 mulss xmm0, [esi+0x08]
    LoadSS(c, 2, R32(c.edx - 0x4u));  // 00295B9A movss xmm2, dword ptr [edx-0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esi));  // 00295B9F mulss xmm2, [esi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00295BA3 addss xmm0, xmm2
    LoadSS(c, 2, R32(c.edx));  // 00295BA7 movss xmm2, dword ptr [edx]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esi + 0x4u));  // 00295BAB mulss xmm2, [esi+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00295BB0 addss xmm0, xmm2
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 00295BB7 jbe 0x00295BBE
        c.xmm[1] = c.xmm[0];  // 00295BB9 movaps xmm1, xmm0
        SetLow8(c.eax, (c.ecx & 0xFF));  // 00295BBC mov al, cl
    }
    SetLow8(c.ecx, (c.ecx & 0xFF) + 1u);  // 00295BBE inc cl
    c.edx = c.edx + 0xCu;  // 00295BC0 add edx, 0x0C
    if ((c.ecx & 0xFF) < 0xA2u) goto loc_00295B90;  // 00295BC6 jb 0x00295B90
loc_00295BC8:
    return Ret(c);  // 00295BC8 ret
}

// Com_Filter (00297280)
// Com_Filter: whether name matches the filter: "*" a run of anything up to the next literal part (found with
// Com_FilterFind 0x00293d20), "?" any one character, "[...]" one of a set of characters and ranges ("[[" a literal
// "["), others themselves; without casesensitive the characters are compared by the C library's toupper
// (0x001efd6d). The literal part after "*" is copied to a frame buffer as the game does
void Com_Filter(X86Context& c) {
    uint32_t fa = 0, fb = 0;
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x84u;  // 00297280 sub esp, 0x84
    Push(c, c.ebx);  // 00297286 push ebx
    c.ebx = R32(c.esp + 0x90u);  // 00297287 mov ebx, [esp+0x90]
    Push(c, c.ebp);  // 0029728E push ebp
    c.ebp = R32(c.esp + 0x90u);  // 0029728F mov ebp, [esp+0x90]
    Push(c, c.esi);  // 00297296 push esi
    c.esi = c.eax;  // 00297297 mov esi, eax
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 00297299 mov al, byte ptr [esi]
    ua = (c.eax & 0xFF);
    Push(c, c.edi);  // 0029729D push edi
    if (ua == 0) goto loc_0029745D;  // 0029729E jz 0x0029745D
loc_002972A4:
    if ((c.eax & 0xFF) != 0x2Au) goto loc_00297311;  // 002972A6 jnz 0x00297311
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 002972A8 mov al, byte ptr [esi+0x01]
    c.esi = c.esi + 1u;  // 002972AB inc esi
    c.ecx = 0u;  // 002972AC xor ecx, ecx
    if ((c.eax & 0xFF) == 0) goto loc_002972C6;  // 002972B0 jz 0x002972C6
loc_002972B2:
    if ((c.eax & 0xFF) == 0x2Au) goto loc_002972C6;  // 002972B4 jz 0x002972C6
    if ((c.eax & 0xFF) == 0x3Fu) goto loc_002972C6;  // 002972B8 jz 0x002972C6
    c.esi = c.esi + 1u;  // 002972BA inc esi
    W8(c.esp + c.ecx * 1 + 0x14u, uint8_t((c.eax & 0xFF)));  // 002972BB mov byte ptr [esp+ecx*1+0x14], al
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 002972BF mov al, byte ptr [esi]
    c.ecx = c.ecx + 1u;  // 002972C1 inc ecx
    if ((c.eax & 0xFF) != 0) goto loc_002972B2;  // 002972C4 jnz 0x002972B2
loc_002972C6:
    c.eax = c.esp + 0x14u;  // 002972C6 lea eax, [esp+0x14]
    W8(c.esp + c.ecx * 1 + 0x14u, uint8_t(0x0u));  // 002972CA mov byte ptr [esp+ecx*1+0x14], 0x00
    c.edx = c.eax + 0x1u;  // 002972CF lea edx, [eax+0x01]
loc_002972D2:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002972D2 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002972D4 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002972D2;  // 002972D7 jnz 0x002972D2
    ua = c.eax; ub = c.edx;
    c.eax = c.eax - c.edx;  // 002972D9 sub eax, edx
    W32(c.esp + 0x10u, c.eax);  // 002972DB mov [esp+0x10], eax
    if (ua == ub) goto loc_00297453;  // 002972DF jz 0x00297453
    Push(c, c.ebx);  // 002972E5 push ebx
    c.eax = c.esp + 0x18u;  // 002972E6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 002972EA push eax
    Push(c, c.ebp);  // 002972EB push ebp
    CallAt(c, 0x00293D20, 0x002972F1);  // 002972EC call 0x00293D20
    c.esp = c.esp + 0xCu;  // 002972F1 add esp, 0x0C
    if (c.eax == 0) goto loc_00297335;  // 002972F6 jz 0x00297335
    c.ecx = c.esp + 0x14u;  // 002972F8 lea ecx, [esp+0x14]
    c.edi = c.ecx + 0x1u;  // 002972FC lea edi, [ecx+0x01]
loc_00297300:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 00297300 mov dl, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 00297302 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_00297300;  // 00297305 jnz 0x00297300
    c.ecx = c.ecx - c.edi;  // 00297307 sub ecx, edi
    c.ebp = c.ecx + c.eax * 1;  // 00297309 lea ebp, [ecx+eax*1]
    goto loc_00297453;  // 0029730C jmp 0x00297453
loc_00297311:
    if ((c.eax & 0xFF) == 0x3Fu) goto loc_00297451;  // 00297313 jz 0x00297451
    if ((c.eax & 0xFF) != 0x5Bu) goto loc_00297428;  // 0029731B jnz 0x00297428
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 00297321 mov al, byte ptr [esi+0x01]
    c.esi = c.esi + 1u;  // 00297324 inc esi
    if ((c.eax & 0xFF) == 0x5Bu) goto loc_00297453;  // 00297327 jz 0x00297453
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 0029732D mov al, byte ptr [esi]
    c.edi = 0u;  // 0029732F xor edi, edi
    if ((c.eax & 0xFF) != 0) goto loc_00297350;  // 00297333 jnz 0x00297350
loc_00297335:
    c.edi = Pop(c);  // 00297335 pop edi
    c.esi = Pop(c);  // 00297336 pop esi
    c.ebp = Pop(c);  // 00297337 pop ebp
    c.eax = 0u;  // 00297338 xor eax, eax
    c.ebx = Pop(c);  // 0029733A pop ebx
    c.esp = c.esp + 0x84u;  // 0029733B add esp, 0x84
    return Ret(c);  // 00297341 ret
loc_00297342:
    c.ebx = R32(c.esp + 0x9Cu);  // 00297342 mov ebx, [esp+0x9C]
    // 00297349 lea esp, [esp] (filler)
loc_00297350:
    if (c.edi != 0) goto loc_0029740E;  // 00297352 jnz 0x0029740E
    if ((c.eax & 0xFF) == 0x5Du) {  // 0029735A jnz 0x00297361
        if (uint32_t(R8(c.esi + 0x1u)) != (c.eax & 0xFF)) goto loc_00297335;  // 0029735F jnz 0x00297335
    }
    if (uint32_t(R8(c.esi + 0x1u)) != 0x2Du) goto loc_002973CA;  // 00297365 jnz 0x002973CA
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x2u)));  // 00297367 mov dl, byte ptr [esi+0x02]
    if ((c.edx & 0xFF) == 0) goto loc_002973CA;  // 0029736C jz 0x002973CA
    if ((c.edx & 0xFF) == 0x5Du) {  // 00297371 jnz 0x00297378
        if (uint32_t(R8(c.esi + 0x3u)) != (c.edx & 0xFF)) goto loc_002973CA;  // 00297376 jnz 0x002973CA
    }
    if (c.ebx != 0) {  // 0029737A jz 0x00297387
        SetLow8(c.ecx, uint32_t(R8(c.ebp)));  // 0029737C mov cl, byte ptr [ebp]
        if (int8_t((c.ecx & 0xFF)) < int8_t((c.eax & 0xFF))) goto loc_002973C5;  // 00297381 jl 0x002973C5
        fa = uint32_t(int32_t(int8_t((c.ecx & 0xFF)))); fb = uint32_t(int32_t(int8_t((c.edx & 0xFF))));  // 00297383 cmp cl, dl
        goto loc_002973BE;  // 00297385 jmp 0x002973BE
    }
    c.ecx = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 00297387 movsx ecx, al
    Push(c, c.ecx);  // 0029738A push ecx
    CallAt(c, 0x001EFD6D, 0x00297390);  // 0029738B call 0x001EFD6D
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.ebp)))));  // 00297390 movsx edx, byte ptr [ebp]
    Push(c, c.edx);  // 00297394 push edx
    c.ebx = c.eax;  // 00297395 mov ebx, eax
    CallAt(c, 0x001EFD6D, 0x0029739C);  // 00297397 call 0x001EFD6D
    c.esp = c.esp + 0x8u;  // 0029739C add esp, 0x08
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_002973C5;  // 002973A1 jl 0x002973C5
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi + 0x2u)))));  // 002973A3 movsx eax, byte ptr [esi+0x02]
    Push(c, c.eax);  // 002973A7 push eax
    CallAt(c, 0x001EFD6D, 0x002973AD);  // 002973A8 call 0x001EFD6D
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.ebp)))));  // 002973AD movsx ecx, byte ptr [ebp]
    Push(c, c.ecx);  // 002973B1 push ecx
    c.ebx = c.eax;  // 002973B2 mov ebx, eax
    CallAt(c, 0x001EFD6D, 0x002973B9);  // 002973B4 call 0x001EFD6D
    c.esp = c.esp + 0x8u;  // 002973B9 add esp, 0x08
    fa = c.eax; fb = c.ebx;  // 002973BC cmp eax, ebx
loc_002973BE:
    if (int32_t(fa) > int32_t(fb)) goto loc_002973C5;  // 002973BE jnle 0x002973C5
    c.edi = 0x1u;  // 002973C0 mov edi, 0x01
loc_002973C5:
    c.esi = c.esi + 0x3u;  // 002973C5 add esi, 0x03
    goto loc_002973F5;  // 002973C8 jmp 0x002973F5
loc_002973CA:
    if (c.ebx != 0) {  // 002973CC jz 0x002973D3
        fa = (c.eax & 0xFF); fb = uint32_t(R8(c.ebp));  // 002973CE cmp al, byte ptr [ebp]
        goto loc_002973ED;  // 002973D1 jmp 0x002973ED
    }
    c.edx = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 002973D3 movsx edx, al
    Push(c, c.edx);  // 002973D6 push edx
    CallAt(c, 0x001EFD6D, 0x002973DC);  // 002973D7 call 0x001EFD6D
    c.ebx = c.eax;  // 002973DC mov ebx, eax
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ebp)))));  // 002973DE movsx eax, byte ptr [ebp]
    Push(c, c.eax);  // 002973E2 push eax
    CallAt(c, 0x001EFD6D, 0x002973E8);  // 002973E3 call 0x001EFD6D
    c.esp = c.esp + 0x8u;  // 002973E8 add esp, 0x08
    fa = c.ebx; fb = c.eax;  // 002973EB cmp ebx, eax
loc_002973ED:
    if (fa != fb) goto loc_002973F4;  // 002973ED jnz 0x002973F4
    c.edi = 0x1u;  // 002973EF mov edi, 0x01
loc_002973F4:
    c.esi = c.esi + 1u;  // 002973F4 inc esi
loc_002973F5:
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 002973F5 mov al, byte ptr [esi]
    if ((c.eax & 0xFF) != 0) goto loc_00297342;  // 002973F9 jnz 0x00297342
    if (c.edi == 0) goto loc_00297335;  // 00297401 jz 0x00297335
    c.ebx = R32(c.esp + 0x9Cu);  // 00297407 mov ebx, [esp+0x9C]
loc_0029740E:
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 0029740E mov al, byte ptr [esi]
    if ((c.eax & 0xFF) == 0) goto loc_00297451;  // 00297412 jz 0x00297451
loc_00297414:
    if ((c.eax & 0xFF) == 0x5Du) {  // 00297416 jnz 0x0029741E
        if (uint32_t(R8(c.esi + 0x1u)) != 0x5Du) goto loc_00297451;  // 0029741C jnz 0x00297451
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 0029741E mov al, byte ptr [esi+0x01]
    c.esi = c.esi + 1u;  // 00297421 inc esi
    if ((c.eax & 0xFF) != 0) goto loc_00297414;  // 00297424 jnz 0x00297414
    goto loc_00297451;  // 00297426 jmp 0x00297451
loc_00297428:
    if (c.ebx != 0) {  // 0029742A jz 0x00297431
        fa = (c.eax & 0xFF); fb = uint32_t(R8(c.ebp));  // 0029742C cmp al, byte ptr [ebp]
        goto loc_0029744B;  // 0029742F jmp 0x0029744B
    }
    c.ecx = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 00297431 movsx ecx, al
    Push(c, c.ecx);  // 00297434 push ecx
    CallAt(c, 0x001EFD6D, 0x0029743A);  // 00297435 call 0x001EFD6D
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.ebp)))));  // 0029743A movsx edx, byte ptr [ebp]
    Push(c, c.edx);  // 0029743E push edx
    c.edi = c.eax;  // 0029743F mov edi, eax
    CallAt(c, 0x001EFD6D, 0x00297446);  // 00297441 call 0x001EFD6D
    c.esp = c.esp + 0x8u;  // 00297446 add esp, 0x08
    fa = c.edi; fb = c.eax;  // 00297449 cmp edi, eax
loc_0029744B:
    if (fa != fb) goto loc_00297335;  // 0029744B jnz 0x00297335
loc_00297451:
    c.esi = c.esi + 1u;  // 00297451 inc esi
    c.ebp = c.ebp + 1u;  // 00297452 inc ebp
loc_00297453:
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 00297453 mov al, byte ptr [esi]
    if ((c.eax & 0xFF) != 0) goto loc_002972A4;  // 00297457 jnz 0x002972A4
loc_0029745D:
    c.edi = Pop(c);  // 0029745D pop edi
    c.esi = Pop(c);  // 0029745E pop esi
    c.ebp = Pop(c);  // 0029745F pop ebp
    c.eax = 0x1u;  // 00297460 mov eax, 0x01
    c.ebx = Pop(c);  // 00297465 pop ebx
    c.esp = c.esp + 0x84u;  // 00297466 add esp, 0x84
    return Ret(c);  // 0029746C ret
}

// AngleNormalize180Quantized (00297470)
// AngleNormalize180Quantized: an angle (xmm0) cut to a short (360 / 65536 steps, 0x0083ebd8 and 0x0083ebd4) and put in
// (-180, 180]; eax the short, as the game leaves it
void AngleNormalize180Quantized(X86Context& c) {
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD8u));  // 00297470 mulss xmm0, [0x0083EBD8]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00297478 cvttss2si eax, xmm0
    c.eax = c.eax & 0xFFFFu;  // 0029747C and eax, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00297481 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD4u));  // 00297485 mulss xmm0, [0x0083EBD4]
    if (c.xmm[0].f[0] > F(0x83EB60u)) {  // 00297494 jbe 0x0029749E
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 00297496 subss xmm0, [0x0083EBCC]
    }
    return Ret(c);  // 0029749E ret
}

// VecDistance (00297800)
// Vec2Distance and Vec3Distance: the distance between a (eax) and b (ecx), the differences stored as floats and their
// squares summed in x87 from the last, the square root through the C library, stored as a float
void VecDistance(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00297800 sub esp, 0x08
    x87_push(c, double(F(c.eax)));  // 00297803 fld [eax]
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00297805 fsub [ecx]
    FstpF(c, c.esp);  // 00297807 fstp [esp]
    x87_push(c, double(F(c.eax + 0x4u)));  // 0029780A fld [eax+0x04]
    { uint32_t ea = (uint32_t)(c.ecx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0029780D fsub [ecx+0x04]
    FstpF(c, c.esp + 0x4u);  // 00297810 fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 00297814 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00297818 fmul [esp+0x04]
    x87_push(c, double(F(c.esp)));  // 0029781C fld [esp]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0029781F fmul [esp]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00297822 faddp st1, st0
    CallAt(c, 0x0033ACF4, 0x00297829);  // 00297824 call 0x0033ACF4
    FstpF(c, c.esp);  // 00297829 fstp [esp]
    x87_push(c, double(F(c.esp)));  // 0029782C fld [esp]
    c.esp = c.esp + 0x8u;  // 0029782F add esp, 0x08
    return Ret(c);  // 00297832 ret
}

// VecDistance_00297840 (00297840)
// Vec2Distance and Vec3Distance: the distance between a (eax) and b (ecx), the differences stored as floats and their
// squares summed in x87 from the last, the square root through the C library, stored as a float
void VecDistance_00297840(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00297840 sub esp, 0x10
    x87_push(c, double(F(c.eax)));  // 00297843 fld [eax]
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00297845 fsub [ecx]
    FstpF(c, c.esp + 0x4u);  // 00297847 fstp [esp+0x04]
    x87_push(c, double(F(c.eax + 0x4u)));  // 0029784B fld [eax+0x04]
    { uint32_t ea = (uint32_t)(c.ecx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0029784E fsub [ecx+0x04]
    FstpF(c, c.esp + 0x8u);  // 00297851 fstp [esp+0x08]
    x87_push(c, double(F(c.eax + 0x8u)));  // 00297855 fld [eax+0x08]
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00297858 fsub [ecx+0x08]
    FstpF(c, c.esp + 0xCu);  // 0029785B fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0029785F fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00297863 fmul [esp+0x0C]
    x87_push(c, double(F(c.esp + 0x8u)));  // 00297867 fld [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0029786B fmul [esp+0x08]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0029786F faddp st1, st0
    x87_push(c, double(F(c.esp + 0x4u)));  // 00297871 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00297875 fmul [esp+0x04]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00297879 faddp st1, st0
    CallAt(c, 0x0033ACF4, 0x00297880);  // 0029787B call 0x0033ACF4
    FstpF(c, c.esp);  // 00297880 fstp [esp]
    x87_push(c, double(F(c.esp)));  // 00297883 fld [esp]
    c.esp = c.esp + 0x10u;  // 00297886 add esp, 0x10
    return Ret(c);  // 00297889 ret
}

// Com_FilterPath (00299CC0)
// Com_FilterPath: a name matched against a filter (with * and ?) as paths: both copied (at most 127 characters) with
// '\\' and ':' made '/', then Com_Filter (0x00297280: the copied filter in eax; the copied name and the case flag on
// the stack). The copies are the game's frame buffers and the call goes at its esp
void Com_FilterPath(X86Context& c) {
    c.esp = c.esp - 0x100u;  // 00299CC0 sub esp, 0x100
    Push(c, c.esi);  // 00299CC6 push esi
    Push(c, c.edi);  // 00299CC7 push edi
    c.esi = c.esp + 0x88u;  // 00299CC8 lea esi, [esp+0x88]
    c.edi = 0u;  // 00299CCF xor edi, edi
    c.esi = c.esi - c.edx;  // 00299CD1 sub esi, edx
loc_00299CD3:
    SetLow8(c.ecx, uint32_t(R8(c.edx)));  // 00299CD3 mov cl, byte ptr [edx]
    if ((c.ecx & 0xFF) == 0) goto loc_00299CF3;  // 00299CD7 jz 0x00299CF3
    if ((c.ecx & 0xFF) == 0x5Cu) goto loc_00299CE8;  // 00299CDC jz 0x00299CE8
    if ((c.ecx & 0xFF) == 0x3Au) goto loc_00299CE8;  // 00299CE1 jz 0x00299CE8
    W8(c.esi + c.edx * 1, uint8_t((c.ecx & 0xFF)));  // 00299CE3 mov byte ptr [esi+edx*1], cl
    goto loc_00299CEC;  // 00299CE6 jmp 0x00299CEC
loc_00299CE8:
    W8(c.esi + c.edx * 1, uint8_t(0x2Fu));  // 00299CE8 mov byte ptr [esi+edx*1], 0x2F
loc_00299CEC:
    c.edi = c.edi + 1u;  // 00299CEC inc edi
    c.edx = c.edx + 1u;  // 00299CED inc edx
    if (int32_t(c.edi) < int32_t(0x7Fu)) goto loc_00299CD3;  // 00299CF1 jl 0x00299CD3
loc_00299CF3:
    c.edx = c.esp + 0x8u;  // 00299CF3 lea edx, [esp+0x08]
    c.esi = 0u;  // 00299CF7 xor esi, esi
    W8(c.esp + c.edi * 1 + 0x88u, uint8_t(0x0u));  // 00299CF9 mov byte ptr [esp+edi*1+0x88], 0x00
    c.edx = c.edx - c.eax;  // 00299D01 sub edx, eax
loc_00299D03:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00299D03 mov cl, byte ptr [eax]
    if ((c.ecx & 0xFF) == 0) goto loc_00299D23;  // 00299D07 jz 0x00299D23
    if ((c.ecx & 0xFF) == 0x5Cu) goto loc_00299D18;  // 00299D0C jz 0x00299D18
    if ((c.ecx & 0xFF) == 0x3Au) goto loc_00299D18;  // 00299D11 jz 0x00299D18
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 00299D13 mov byte ptr [edx+eax*1], cl
    goto loc_00299D1C;  // 00299D16 jmp 0x00299D1C
loc_00299D18:
    W8(c.edx + c.eax * 1, uint8_t(0x2Fu));  // 00299D18 mov byte ptr [edx+eax*1], 0x2F
loc_00299D1C:
    c.esi = c.esi + 1u;  // 00299D1C inc esi
    c.eax = c.eax + 1u;  // 00299D1D inc eax
    if (int32_t(c.esi) < int32_t(0x7Fu)) goto loc_00299D03;  // 00299D21 jl 0x00299D03
loc_00299D23:
    c.eax = R32(c.esp + 0x10Cu);  // 00299D23 mov eax, [esp+0x10C]
    Push(c, c.eax);  // 00299D2A push eax
    c.ecx = c.esp + 0xCu;  // 00299D2B lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00299D2F push ecx
    c.eax = c.esp + 0x90u;  // 00299D30 lea eax, [esp+0x90]
    W8(c.esp + c.esi * 1 + 0x10u, uint8_t(0x0u));  // 00299D37 mov byte ptr [esp+esi*1+0x10], 0x00
    CallAt(c, 0x00297280, 0x00299D41);  // 00299D3C call 0x00297280
    c.esp = c.esp + 0x8u;  // 00299D41 add esp, 0x08
    c.edi = Pop(c);  // 00299D44 pop edi
    c.esi = Pop(c);  // 00299D45 pop esi
    c.esp = c.esp + 0x100u;  // 00299D46 add esp, 0x100
    return Ret(c);  // 00299D4C ret
}

// PlaneFromPoints (00299D50)
// PlaneFromPoints: the plane through a (esi), b (eax) and c (ecx): its normal (b - a) x (c - a) normalized and its
// distance a . normal into plane (edi); false when the normal's length (through the C library's square root) is
// 0x0083eafc, the normal then left unnormalized and the distance unset. The xmm registers, ecx and edx as the game
// leaves them
void PlaneFromPoints(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x10u;  // 00299D50 sub esp, 0x10
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 00299D53 movss xmm2, dword ptr [eax+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x4u);  // 00299D58 subss xmm2, [esi+0x04]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 00299D5D movss xmm1, dword ptr [eax+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x8u);  // 00299D62 subss xmm1, [esi+0x08]
    LoadSS(c, 5, R32(c.ecx + 0x4u));  // 00299D67 movss xmm5, dword ptr [ecx+0x04]
    c.xmm[5].f[0] = c.xmm[5].f[0] - F(c.esi + 0x4u);  // 00299D6C subss xmm5, [esi+0x04]
    LoadSS(c, 6, R32(c.ecx + 0x8u));  // 00299D71 movss xmm6, dword ptr [ecx+0x08]
    c.xmm[6].f[0] = c.xmm[6].f[0] - F(c.esi + 0x8u);  // 00299D76 subss xmm6, [esi+0x08]
    LoadSS(c, 0, R32(c.eax));  // 00299D7B movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi);  // 00299D7F subss xmm0, [esi]
    LoadSS(c, 4, R32(c.ecx));  // 00299D83 movss xmm4, dword ptr [ecx]
    c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.esi);  // 00299D87 subss xmm4, [esi]
    c.xmm[3] = c.xmm[2];  // 00299D8B movaps xmm3, xmm2
    c.xmm[7] = c.xmm[1];  // 00299D8E movaps xmm7, xmm1
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 00299D91 mulss xmm7, xmm5
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 00299D95 mulss xmm2, xmm4
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 00299D99 mulss xmm3, xmm6
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[7].f[0];  // 00299D9D subss xmm3, xmm7
    c.xmm[7] = c.xmm[0];  // 00299DA1 movaps xmm7, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 00299DA4 mulss xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00299DA8 subss xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 00299DAC movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00299DAF mulss xmm2, xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00299DB3 movss [esp+0x0C], xmm0
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 00299DB9 movss [edi+0x08], xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 00299DBE mulss xmm1, xmm4
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[6].f[0]);  // 00299DC2 mulss xmm7, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[7].f[0];  // 00299DC6 subss xmm1, xmm7
    c.xmm[0] = c.xmm[1];  // 00299DCA movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00299DCD mulss xmm0, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00299DD1 addss xmm2, xmm0
    c.xmm[0] = c.xmm[3];  // 00299DD5 movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00299DD8 mulss xmm0, xmm3
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00299DDC addss xmm2, xmm0
    W32(c.esp, c.xmm[2].u[0]);  // 00299DE0 movss [esp], xmm2
    x87_push(c, double(F(c.esp)));  // 00299DE5 fld [esp]
    W32(c.esp + 0x4u, c.xmm[3].u[0]);  // 00299DE8 movss [esp+0x04], xmm3
    W32(c.edi, c.xmm[3].u[0]);  // 00299DEE movss [edi], xmm3
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00299DF2 movss [esp+0x08], xmm1
    W32(c.edi + 0x4u, c.xmm[1].u[0]);  // 00299DF8 movss [edi+0x04], xmm1
    CallAt(c, 0x0033ACF4, 0x00299E02);  // 00299DFD call 0x0033ACF4
    FstpF(c, c.esp);  // 00299E02 fstp [esp]
    x87_push(c, double(F(c.esp)));  // 00299E05 fld [esp]
    FstpF(c, c.esp);  // 00299E08 fstp [esp]
    x87_push(c, double(F(0x83EAFCu)));  // 00299E0B fld [0x0083EAFC]
    x87_push(c, double(F(c.esp)));  // 00299E11 fld [esp]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00299E14 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00299E16 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00299E18 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00299E1C jnp 0x00299E86
        LoadSS(c, 0, R32(0x83EB20u));  // 00299E1E movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp);  // 00299E26 divss xmm0, [esp]
        LoadSS(c, 1, R32(c.esp + 0x4u));  // 00299E2B movss xmm1, dword ptr [esp+0x04]
        LoadSS(c, 2, R32(c.esp + 0x8u));  // 00299E31 movss xmm2, dword ptr [esp+0x08]
        LoadSS(c, 3, R32(c.esp + 0xCu));  // 00299E37 movss xmm3, dword ptr [esp+0x0C]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00299E3D mulss xmm3, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00299E41 mulss xmm1, xmm0
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00299E45 mulss xmm2, xmm0
        c.xmm[0] = c.xmm[3];  // 00299E49 movaps xmm0, xmm3
        W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 00299E4C movss [edi+0x08], xmm0
        W32(c.edi, c.xmm[1].u[0]);  // 00299E51 movss [edi], xmm1
        W32(c.edi + 0x4u, c.xmm[2].u[0]);  // 00299E55 movss [edi+0x04], xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x8u));  // 00299E5A mulss xmm0, [esi+0x08]
        LoadSS(c, 3, R32(c.esi));  // 00299E5F movss xmm3, dword ptr [esi]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00299E63 mulss xmm3, xmm1
        c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00299E67 addss xmm3, xmm0
        LoadSS(c, 0, R32(c.esi + 0x4u));  // 00299E6B movss xmm0, dword ptr [esi+0x04]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00299E70 mulss xmm0, xmm2
        c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00299E74 addss xmm3, xmm0
        W32(c.edi + 0xCu, c.xmm[3].u[0]);  // 00299E78 movss [edi+0x0C], xmm3
        c.eax = 0x1u;  // 00299E7D mov eax, 0x01
        c.esp = c.esp + 0x10u;  // 00299E82 add esp, 0x10
        return Ret(c);  // 00299E85 ret
    }
    c.eax = 0u;  // 00299E86 xor eax, eax
    c.esp = c.esp + 0x10u;  // 00299E88 add esp, 0x10
    return Ret(c);  // 00299E8B ret
}

// FS_IsCfgMenuOrDatFile (0029AB20)
// FS_IsCfgMenuOrDatFile: whether a file extension (past a leading dot) is "cfg" (by the C library's compare at
// 0x001f1443), "menu" or "dat" (Q_stricmpn, without case). ecx and edx as the last call leaves them
void FS_IsCfgMenuOrDatFile(X86Context& c) {
    Push(c, c.esi);  // 0029AB20 push esi
    c.esi = c.eax;  // 0029AB21 mov esi, eax
    if (uint32_t(R8(c.esi)) == 0x2Eu) {  // 0029AB26 jnz 0x0029AB29
        c.esi = c.esi + 1u;  // 0029AB28 inc esi
    }
    Push(c, 0x837FC0u);  // 0029AB29 push 0x837FC0
    Push(c, c.esi);  // 0029AB2E push esi
    CallAt(c, 0x001F1443, 0x0029AB34);  // 0029AB2F call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0029AB34 add esp, 0x08
    if (c.eax == 0) goto loc_0029AB6D;  // 0029AB39 jz 0x0029AB6D
    if (c.esi == 0) goto loc_0029AB74;  // 0029AB3D jz 0x0029AB74
    Push(c, 0x1869Fu);  // 0029AB3F push 0x1869F
    Push(c, 0x837FB8u);  // 0029AB44 push 0x837FB8
    Push(c, c.esi);  // 0029AB49 push esi
    CallAt(c, 0x000441C0, 0x0029AB4F);  // 0029AB4A call 0x000441C0
    c.esp = c.esp + 0xCu;  // 0029AB4F add esp, 0x0C
    if (c.eax == 0) goto loc_0029AB6D;  // 0029AB54 jz 0x0029AB6D
    Push(c, 0x1869Fu);  // 0029AB56 push 0x1869F
    Push(c, 0x837FB4u);  // 0029AB5B push 0x837FB4
    Push(c, c.esi);  // 0029AB60 push esi
    CallAt(c, 0x000441C0, 0x0029AB66);  // 0029AB61 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 0029AB66 add esp, 0x0C
    if (c.eax != 0) goto loc_0029AB74;  // 0029AB6B jnz 0x0029AB74
loc_0029AB6D:
    c.eax = 0x1u;  // 0029AB6D mov eax, 0x01
    c.esi = Pop(c);  // 0029AB72 pop esi
    return Ret(c);  // 0029AB73 ret
loc_0029AB74:
    c.eax = 0u;  // 0029AB74 xor eax, eax
    c.esi = Pop(c);  // 0029AB76 pop esi
    return Ret(c);  // 0029AB77 ret
}

// Mat44_GetAxis (0029C8C0)
// Mat44_GetAxis: the three axes (rows +0, +0x10, +0x20, their x, y, z) of a 4x4 matrix copied into out's rows (16
// bytes apart). Each row goes through an aligned stack slot with its w taken from the constant at 0x0082eca0, as the
// game does it; xmm0 to xmm2, ecx and edx as the game leaves them
void Mat44_GetAxis(X86Context& c) {
    Push(c, c.ebp);  // 0029C8C0 push ebp
    c.ebp = c.esp;  // 0029C8C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0029C8C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 0029C8C6 sub esp, 0x1C
    c.xmm[1] = M128(0x82ECA0u);  // 0029C8C9 movaps xmm1, [0x0082ECA0]
    Push(c, c.esi);  // 0029C8D0 push esi
    c.edx = c.ecx;  // 0029C8D1 mov edx, ecx
    c.esi = R32(c.edx);  // 0029C8D3 mov esi, [edx]
    W32(c.esp + 0x10u, c.esi);  // 0029C8D5 mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x4u);  // 0029C8D9 mov esi, [edx+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0029C8DC mov [esp+0x14], esi
    c.esi = R32(c.edx + 0x8u);  // 0029C8E0 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0029C8E3 mov edx, [edx+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 0029C8E6 mov [esp+0x1C], edx
    W32(c.esp + 0x18u, c.esi);  // 0029C8EA mov [esp+0x18], esi
    c.xmm[0] = M128(c.esp + 0x10u);  // 0029C8EE movaps xmm0, [esp+0x10]
    c.xmm[2] = c.xmm[0];  // 0029C8F3 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 0029C8F6 shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 0029C8FA shufps xmm0, xmm2, 0x84
    M128(c.esp + 0x10u) = c.xmm[0];  // 0029C8FE movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0029C903 movss xmm0, dword ptr [esp+0x10]
    W32(c.eax, c.xmm[0].u[0]);  // 0029C909 movss [eax], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0029C90D movss xmm0, dword ptr [esp+0x14]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0029C913 movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0029C918 movss xmm0, dword ptr [esp+0x18]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0029C91E movss [eax+0x08], xmm0
    c.xmm[1] = M128(0x82ECA0u);  // 0029C923 movaps xmm1, [0x0082ECA0]
    c.edx = c.ecx + 0x10u;  // 0029C92A lea edx, [ecx+0x10]
    c.esi = R32(c.edx);  // 0029C92D mov esi, [edx]
    W32(c.esp + 0x10u, c.esi);  // 0029C92F mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x4u);  // 0029C933 mov esi, [edx+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0029C936 mov [esp+0x14], esi
    c.esi = R32(c.edx + 0x8u);  // 0029C93A mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0029C93D mov edx, [edx+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 0029C940 mov [esp+0x1C], edx
    W32(c.esp + 0x18u, c.esi);  // 0029C944 mov [esp+0x18], esi
    c.xmm[0] = M128(c.esp + 0x10u);  // 0029C948 movaps xmm0, [esp+0x10]
    c.xmm[2] = c.xmm[0];  // 0029C94D movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 0029C950 shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 0029C954 shufps xmm0, xmm2, 0x84
    M128(c.esp + 0x10u) = c.xmm[0];  // 0029C958 movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0029C95D movss xmm0, dword ptr [esp+0x10]
    W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 0029C963 movss [eax+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0029C968 movss xmm0, dword ptr [esp+0x14]
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 0029C96E movss [eax+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0029C973 movss xmm0, dword ptr [esp+0x18]
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 0029C979 movss [eax+0x18], xmm0
    c.xmm[1] = M128(0x82ECA0u);  // 0029C97E movaps xmm1, [0x0082ECA0]
    c.ecx = c.ecx + 0x20u;  // 0029C985 add ecx, 0x20
    c.edx = R32(c.ecx);  // 0029C988 mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 0029C98A mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 0029C98E mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 0029C991 mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 0029C995 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0029C998 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 0029C99B mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.ecx);  // 0029C99F mov [esp+0x1C], ecx
    c.xmm[0] = M128(c.esp + 0x10u);  // 0029C9A3 movaps xmm0, [esp+0x10]
    c.xmm[2] = c.xmm[0];  // 0029C9A8 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 0029C9AB shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 0029C9AF shufps xmm0, xmm2, 0x84
    M128(c.esp + 0x10u) = c.xmm[0];  // 0029C9B3 movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0029C9B8 movss xmm0, dword ptr [esp+0x10]
    W32(c.eax + 0x20u, c.xmm[0].u[0]);  // 0029C9BE movss [eax+0x20], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0029C9C3 movss xmm0, dword ptr [esp+0x14]
    W32(c.eax + 0x24u, c.xmm[0].u[0]);  // 0029C9C9 movss [eax+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0029C9CE movss xmm0, dword ptr [esp+0x18]
    W32(c.eax + 0x28u, c.xmm[0].u[0]);  // 0029C9D4 movss [eax+0x28], xmm0
    c.esi = Pop(c);  // 0029C9D9 pop esi
    c.esp = c.ebp;  // 0029C9DA mov esp, ebp
    c.ebp = Pop(c);  // 0029C9DC pop ebp
    return Ret(c);  // 0029C9DD ret
}

// FS_FindOsPathForFile (0029CD40): best name from what it does: the file (ebx) looked for in each directory of the
// search paths (0x95F578, pure ones only when sv_pure is on) by opening its OS path "rb" (0x297EF0, fopen); on the
// first one found the file is closed and va("%s/%s", directory, file) returned; 0 when none
void FS_FindOsPathForFile(X86Context& c) {
    c.esp = c.esp - 0x80u;  // 0029CD40 sub esp, 0x80
    Push(c, c.esi);  // 0029CD46 push esi
    Push(c, c.edi);  // 0029CD47 push edi
    c.edi = R32(0x95F578u);  // 0029CD48 mov edi, [0x0095F578]
    if (c.edi == 0) goto loc_0029CDAF;  // 0029CD50 jz 0x0029CDAF
loc_0029CD52:
    c.eax = R32(c.edi + 0xCu);  // 0029CD52 mov eax, [edi+0x0C]
    if (c.eax == 0) goto loc_0029CD77;  // 0029CD57 jz 0x0029CD77
    c.ecx = R32(0x940A04u);  // 0029CD59 mov ecx, [0x00940A04]
    c.edx = R32(c.ecx + 0x20u);  // 0029CD5F mov edx, [ecx+0x20]
    if (c.edx != 0) goto loc_0029CDA9;  // 0029CD64 jnz 0x0029CDA9
    if (c.eax == 0) goto loc_0029CD77;  // 0029CD68 jz 0x0029CD77
    c.eax = R32(0x93F7FCu);  // 0029CD6A mov eax, [0x0093F7FC]
    c.edx = R32(c.edi + 0x10u);  // 0029CD6F mov edx, [edi+0x10]
    if (c.edx != R32(c.eax + 0x20u)) goto loc_0029CDA9;  // 0029CD75 jnz 0x0029CDA9
loc_0029CD77:
    c.esi = R32(c.edi + 0x8u);  // 0029CD77 mov esi, [edi+0x08]
    if (c.esi == 0) goto loc_0029CDA9;  // 0029CD7C jz 0x0029CDA9
    Push(c, 0x0u);  // 0029CD7E push 0x00
    c.ecx = c.esp + 0xCu;  // 0029CD80 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0029CD84 push ecx
    Push(c, c.ebx);  // 0029CD85 push ebx
    c.eax = c.esi + 0x80u;  // 0029CD86 lea eax, [esi+0x80]
    c.ecx = c.esi;  // 0029CD8C mov ecx, esi
    CallAt(c, 0x00297EF0, 0x0029CD93);  // 0029CD8E call 0x00297EF0
    c.edx = c.esp + 0x14u;  // 0029CD93 lea edx, [esp+0x14]
    Push(c, 0x838080u);  // 0029CD97 push 0x838080
    Push(c, c.edx);  // 0029CD9C push edx
    CallAt(c, 0x001EFFB3, 0x0029CDA2);  // 0029CD9D call 0x001EFFB3
    c.esp = c.esp + 0x14u;  // 0029CDA2 add esp, 0x14
    if (c.eax != 0) goto loc_0029CDBA;  // 0029CDA7 jnz 0x0029CDBA
loc_0029CDA9:
    c.edi = R32(c.edi);  // 0029CDA9 mov edi, [edi]
    if (c.edi != 0) goto loc_0029CD52;  // 0029CDAD jnz 0x0029CD52
loc_0029CDAF:
    c.edi = Pop(c);  // 0029CDAF pop edi
    c.eax = 0u;  // 0029CDB0 xor eax, eax
    c.esi = Pop(c);  // 0029CDB2 pop esi
    c.esp = c.esp + 0x80u;  // 0029CDB3 add esp, 0x80
    return Ret(c);  // 0029CDB9 ret
loc_0029CDBA:
    Push(c, c.eax);  // 0029CDBA push eax
    CallAt(c, 0x001F0790, 0x0029CDC0);  // 0029CDBB call 0x001F0790
    Push(c, c.ebx);  // 0029CDC0 push ebx
    c.esi = c.esi + 0x80u;  // 0029CDC1 add esi, 0x80
    Push(c, c.esi);  // 0029CDC7 push esi
    Push(c, 0x833208u);  // 0029CDC8 push 0x833208
    CallAt(c, 0x002A93D0, 0x0029CDD2);  // 0029CDCD call 0x002A93D0
    c.esp = c.esp + 0x10u;  // 0029CDD2 add esp, 0x10
    c.edi = Pop(c);  // 0029CDD5 pop edi
    c.esi = Pop(c);  // 0029CDD6 pop esi
    c.esp = c.esp + 0x80u;  // 0029CDD7 add esp, 0x80
    return Ret(c);  // 0029CDDD ret
}

// FS_FOpenFileAppend (0029D1F0): Q3's FS_FOpenFileAppend: a free handle ("FS_HandleForFile: none free" when none),
// its name copied, the path built (0x297EF0) and created (0x295EB0), the file opened "ab"; returns the handle, 0 on
// failure
void FS_FOpenFileAppend(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x80u;  // 0029D1F0 sub esp, 0x80
    Push(c, c.ebp);  // 0029D1F6 push ebp
    c.ecx = 0u;  // 0029D1F7 xor ecx, ecx
    c.eax = 0x9478C0u;  // 0029D1F9 mov eax, 0x9478C0
    Push(c, c.edi);  // 0029D1FE push edi
loc_0029D200:
    if (R32(c.eax) == 0x0u) goto loc_0029D28A;  // 0029D203 jz 0x0029D28A
    c.eax = c.eax + 0x120u;  // 0029D209 add eax, 0x120
    c.ecx = c.ecx + 1u;  // 0029D20E inc ecx
    if (int32_t(c.eax) < int32_t(0x947B00u)) goto loc_0029D200;  // 0029D214 jl 0x0029D200
    Push(c, 0x8380D4u);  // 0029D216 push 0x8380D4
    Push(c, 0x1u);  // 0029D21B push 0x01
    CallAt(c, 0x002938F0, 0x0029D222);  // 0029D21D call 0x002938F0
    c.esp = c.esp + 0x8u;  // 0029D222 add esp, 0x08
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0029D225 or ebp, 0xFFFFFFFF
loc_0029D228:
    Push(c, c.esi);  // 0029D228 push esi
    c.edi = c.ebp + c.ebp * 8;  // 0029D229 lea edi, [ebp+ebp*8]
    c.edi = c.edi << 5u;  // 0029D22D shl edi, 0x05
    Push(c, 0xFFu);  // 0029D230 push 0xFF
    c.esi = c.edi + 0x9477C0u;  // 0029D235 lea esi, [edi+0x9477C0]
    Push(c, c.ebx);  // 0029D23B push ebx
    Push(c, c.esi);  // 0029D23C push esi
    W32(c.edi + 0x9477B8u, 0x0u);  // 0029D23D mov dword ptr [edi+0x9477B8], 0x00
    CallAt(c, 0x001EED80, 0x0029D24C);  // 0029D247 call 0x001EED80
    c.ecx = R32(0x947798u);  // 0029D24C mov ecx, [0x00947798]
    Push(c, 0x0u);  // 0029D252 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0029D254 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0029D258 push eax
    W8(c.esi + 0xFFu, uint8_t(0x0u));  // 0029D259 mov byte ptr [esi+0xFF], 0x00
    c.ecx = R32(c.ecx + 0x4u);  // 0029D260 mov ecx, [ecx+0x04]
    Push(c, c.ebx);  // 0029D263 push ebx
    c.eax = 0x93FC30u;  // 0029D264 mov eax, 0x93FC30
    CallAt(c, 0x00297EF0, 0x0029D26E);  // 0029D269 call 0x00297EF0
    c.esp = c.esp + 0x18u;  // 0029D26E add esp, 0x18
    c.esi = c.esp + 0xCu;  // 0029D271 lea esi, [esp+0x0C]
    CallAt(c, 0x00295EB0, 0x0029D27A);  // 0029D275 call 0x00295EB0
    ua = c.eax;
    c.esi = Pop(c);  // 0029D27C pop esi
    if (ua == 0) goto loc_0029D28F;  // 0029D27D jz 0x0029D28F
    c.edi = Pop(c);  // 0029D27F pop edi
    c.eax = 0u;  // 0029D280 xor eax, eax
    c.ebp = Pop(c);  // 0029D282 pop ebp
    c.esp = c.esp + 0x80u;  // 0029D283 add esp, 0x80
    return Ret(c);  // 0029D289 ret
loc_0029D28A:
    c.ebp = c.ecx + 0x1u;  // 0029D28A lea ebp, [ecx+0x01]
    goto loc_0029D228;  // 0029D28D jmp 0x0029D228
loc_0029D28F:
    c.edx = c.esp + 0x8u;  // 0029D28F lea edx, [esp+0x08]
    Push(c, 0x83800Cu);  // 0029D293 push 0x83800C
    Push(c, c.edx);  // 0029D298 push edx
    CallAt(c, 0x001EFFB3, 0x0029D29E);  // 0029D299 call 0x001EFFB3
    c.esp = c.esp + 0x8u;  // 0029D29E add esp, 0x08
    ua = c.eax;
    W32(c.edi + 0x9477A0u, c.eax);  // 0029D2A3 mov [edi+0x9477A0], eax
    W32(c.edi + 0x9477A8u, 0x0u);  // 0029D2A9 mov dword ptr [edi+0x9477A8], 0x00
    if (ua == 0) {  // 0029D2B3 jnz 0x0029D2B7
        c.ebp = 0u;  // 0029D2B5 xor ebp, ebp
    }
    c.edi = Pop(c);  // 0029D2B7 pop edi
    c.eax = c.ebp;  // 0029D2B8 mov eax, ebp
    c.ebp = Pop(c);  // 0029D2BA pop ebp
    c.esp = c.esp + 0x80u;  // 0029D2BB add esp, 0x80
    return Ret(c);  // 0029D2C1 ret
}

// FS_FOpenFileWrite (0029D3C0): Q3's FS_FOpenFileWrite: a free handle ("FS_HandleForFile: none free" when none), the
// path built (0x297EF0) and created (0x295EB0), the file opened "wb" and its name copied; returns the handle, 0 on
// failure
void FS_FOpenFileWrite(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x80u;  // 0029D3C0 sub esp, 0x80
    Push(c, c.ebp);  // 0029D3C6 push ebp
    Push(c, c.esi);  // 0029D3C7 push esi
    c.ecx = 0u;  // 0029D3C8 xor ecx, ecx
    c.eax = 0x9478C0u;  // 0029D3CA mov eax, 0x9478C0
    Push(c, c.edi);  // 0029D3CF push edi
loc_0029D3D0:
    if (R32(c.eax) == 0x0u) goto loc_0029D43C;  // 0029D3D3 jz 0x0029D43C
    c.eax = c.eax + 0x120u;  // 0029D3D5 add eax, 0x120
    c.ecx = c.ecx + 1u;  // 0029D3DA inc ecx
    if (int32_t(c.eax) < int32_t(0x947B00u)) goto loc_0029D3D0;  // 0029D3E0 jl 0x0029D3D0
    Push(c, 0x8380D4u);  // 0029D3E2 push 0x8380D4
    Push(c, 0x1u);  // 0029D3E7 push 0x01
    CallAt(c, 0x002938F0, 0x0029D3EE);  // 0029D3E9 call 0x002938F0
    c.esp = c.esp + 0x8u;  // 0029D3EE add esp, 0x08
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0029D3F1 or ebp, 0xFFFFFFFF
loc_0029D3F4:
    c.ecx = R32(0x947798u);  // 0029D3F4 mov ecx, [0x00947798]
    c.edi = c.ebp + c.ebp * 8;  // 0029D3FA lea edi, [ebp+ebp*8]
    Push(c, 0x0u);  // 0029D3FE push 0x00
    c.eax = c.esp + 0x10u;  // 0029D400 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0029D404 push eax
    c.edi = c.edi << 5u;  // 0029D405 shl edi, 0x05
    W32(c.edi + 0x9477B8u, 0x0u);  // 0029D408 mov dword ptr [edi+0x9477B8], 0x00
    c.ecx = R32(c.ecx + 0x4u);  // 0029D412 mov ecx, [ecx+0x04]
    Push(c, c.ebx);  // 0029D415 push ebx
    c.eax = 0x93FC30u;  // 0029D416 mov eax, 0x93FC30
    CallAt(c, 0x00297EF0, 0x0029D420);  // 0029D41B call 0x00297EF0
    c.esp = c.esp + 0xCu;  // 0029D420 add esp, 0x0C
    c.esi = c.esp + 0xCu;  // 0029D423 lea esi, [esp+0x0C]
    CallAt(c, 0x00295EB0, 0x0029D42C);  // 0029D427 call 0x00295EB0
    if (c.eax == 0) goto loc_0029D441;  // 0029D42E jz 0x0029D441
    c.edi = Pop(c);  // 0029D430 pop edi
    c.esi = Pop(c);  // 0029D431 pop esi
    c.eax = 0u;  // 0029D432 xor eax, eax
    c.ebp = Pop(c);  // 0029D434 pop ebp
    c.esp = c.esp + 0x80u;  // 0029D435 add esp, 0x80
    return Ret(c);  // 0029D43B ret
loc_0029D43C:
    c.ebp = c.ecx + 0x1u;  // 0029D43C lea ebp, [ecx+0x01]
    goto loc_0029D3F4;  // 0029D43F jmp 0x0029D3F4
loc_0029D441:
    c.edx = c.esp + 0xCu;  // 0029D441 lea edx, [esp+0x0C]
    Push(c, 0x83805Cu);  // 0029D445 push 0x83805C
    Push(c, c.edx);  // 0029D44A push edx
    CallAt(c, 0x001EFFB3, 0x0029D450);  // 0029D44B call 0x001EFFB3
    Push(c, 0xFFu);  // 0029D450 push 0xFF
    c.esi = c.edi + 0x9477C0u;  // 0029D455 lea esi, [edi+0x9477C0]
    Push(c, c.ebx);  // 0029D45B push ebx
    Push(c, c.esi);  // 0029D45C push esi
    W32(c.edi + 0x9477A0u, c.eax);  // 0029D45D mov [edi+0x9477A0], eax
    CallAt(c, 0x001EED80, 0x0029D468);  // 0029D463 call 0x001EED80
    W8(c.esi + 0xFFu, uint8_t(0x0u));  // 0029D468 mov byte ptr [esi+0xFF], 0x00
    c.eax = R32(c.edi + 0x9477A0u);  // 0029D46F mov eax, [edi+0x9477A0]
    c.esp = c.esp + 0x14u;  // 0029D475 add esp, 0x14
    ua = c.eax;
    W32(c.edi + 0x9477A8u, 0x0u);  // 0029D47A mov dword ptr [edi+0x9477A8], 0x00
    if (ua == 0) {  // 0029D484 jnz 0x0029D488
        c.ebp = 0u;  // 0029D486 xor ebp, ebp
    }
    c.edi = Pop(c);  // 0029D488 pop edi
    c.esi = Pop(c);  // 0029D489 pop esi
    c.eax = c.ebp;  // 0029D48A mov eax, ebp
    c.ebp = Pop(c);  // 0029D48C pop ebp
    c.esp = c.esp + 0x80u;  // 0029D48D add esp, 0x80
    return Ret(c);  // 0029D493 ret
}

// NET_OutOfBandPrint (002BA530)
// NET_OutOfBandPrint: an out of band text packet sent over the loopback: 0xffffffff then the text printed from the
// format and its arguments (the C library's vsprintf 0x1eea95) in a 0x800-byte buffer on the frame, copied whole
// into the other side's loopback message (0x928590 + (sock ^ 1) * 0x93c: its send count +0x938 stepped, the data at
// +0, its length +0x930). The address is not read. eax the length, ecx 0, edx the message
void NET_OutOfBandPrint(X86Context& c) {
    c.esp = c.esp - 0x800u;  // 002BA530 sub esp, 0x800
    c.ecx = R32(c.esp + 0x818u);  // 002BA536 mov ecx, [esp+0x818]
    Push(c, c.ebx);  // 002BA53D push ebx
    Push(c, c.esi);  // 002BA53E push esi
    c.esi = c.eax;  // 002BA53F mov esi, eax
    SetLow8(c.eax, (c.eax & 0xFF) | 0xFFu);  // 002BA541 or al, 0xFF
    Push(c, c.edi);  // 002BA543 push edi
    W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 002BA544 mov byte ptr [esp+0x0C], al
    W8(c.esp + 0xDu, uint8_t((c.eax & 0xFF)));  // 002BA548 mov byte ptr [esp+0x0D], al
    W8(c.esp + 0xEu, uint8_t((c.eax & 0xFF)));  // 002BA54C mov byte ptr [esp+0x0E], al
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 002BA550 mov byte ptr [esp+0x0F], al
    c.eax = c.esp + 0x828u;  // 002BA554 lea eax, [esp+0x828]
    Push(c, c.eax);  // 002BA55B push eax
    Push(c, c.ecx);  // 002BA55C push ecx
    c.edx = c.esp + 0x18u;  // 002BA55D lea edx, [esp+0x18]
    Push(c, c.edx);  // 002BA561 push edx
    CallAt(c, 0x001EEA95, 0x002BA567);  // 002BA562 call 0x001EEA95
    c.eax = c.esp + 0x18u;  // 002BA567 lea eax, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 002BA56B add esp, 0x0C
    c.edx = c.eax + 0x1u;  // 002BA56E lea edx, [eax+0x01]
loc_002BA571:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002BA571 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002BA573 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002BA571;  // 002BA576 jnz 0x002BA571
    c.esi = c.esi ^ 0x1u;  // 002BA578 xor esi, 0x01
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x93Cu));  // 002BA57B imul esi, esi, 0x93C
    c.esi = c.esi + 0x928590u;  // 002BA581 add esi, 0x928590
    c.eax = c.eax - c.edx;  // 002BA587 sub eax, edx
    c.edx = c.esi;  // 002BA589 mov edx, esi
    W32(c.edx + 0x938u, R32(c.edx + 0x938u) + 1u);  // 002BA58B inc [edx+0x938]
    c.ecx = c.eax;  // 002BA591 mov ecx, eax
    c.ebx = c.ecx;  // 002BA593 mov ebx, ecx
    c.ecx = c.ecx >> 2u;  // 002BA595 shr ecx, 0x02
    c.esi = c.esp + 0xCu;  // 002BA598 lea esi, [esp+0x0C]
    c.edi = c.edx;  // 002BA59C mov edi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 002BA59E rep movsd
    c.ecx = c.ebx;  // 002BA5A0 mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 002BA5A2 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 002BA5A5 rep movsb
    c.edi = Pop(c);  // 002BA5A7 pop edi
    c.esi = Pop(c);  // 002BA5A8 pop esi
    W32(c.edx + 0x930u, c.eax);  // 002BA5A9 mov [edx+0x930], eax
    c.ebx = Pop(c);  // 002BA5AF pop ebx
    c.esp = c.esp + 0x800u;  // 002BA5B0 add esp, 0x800
    return Ret(c);  // 002BA5B6 ret
}

// Mat43_UntransformPoint (002BFC10)
// Mat43_UntransformPoint: a point brought back into a 4x3 matrix's frame (the point less the origin, through the
// transposed rotation)
void Mat43_UntransformPoint(X86Context& c) {
    Push(c, c.ebp);  // 002BFC10 push ebp
    c.ebp = c.esp;  // 002BFC11 mov ebp, esp
    c.edx = R32(c.ebp + 0x8u);  // 002BFC13 mov edx, [ebp+0x08]
    LoadSS(c, 1, R32(c.edx + 0x4u));  // 002BFC16 movss xmm1, dword ptr [edx+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x28u);  // 002BFC1B subss xmm1, [eax+0x28]
    LoadSS(c, 2, R32(c.edx + 0x8u));  // 002BFC20 movss xmm2, dword ptr [edx+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x2Cu);  // 002BFC25 subss xmm2, [eax+0x2C]
    LoadSS(c, 3, R32(c.eax + 0x8u));  // 002BFC2A movss xmm3, dword ptr [eax+0x08]
    LoadSS(c, 4, R32(c.eax + 0x4u));  // 002BFC2F movss xmm4, dword ptr [eax+0x04]
    LoadSS(c, 0, R32(c.edx));  // 002BFC34 movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x24u);  // 002BFC38 subss xmm0, [eax+0x24]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002BFC3D mulss xmm3, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002BFC41 mulss xmm4, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002BFC45 addss xmm3, xmm4
    LoadSS(c, 4, R32(c.eax));  // 002BFC49 movss xmm4, dword ptr [eax]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002BFC4D mulss xmm4, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002BFC51 addss xmm3, xmm4
    W32(c.ecx, c.xmm[3].u[0]);  // 002BFC55 movss [ecx], xmm3
    LoadSS(c, 3, R32(c.eax + 0x14u));  // 002BFC59 movss xmm3, dword ptr [eax+0x14]
    LoadSS(c, 4, R32(c.eax + 0x10u));  // 002BFC5E movss xmm4, dword ptr [eax+0x10]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002BFC63 mulss xmm3, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002BFC67 mulss xmm4, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002BFC6B addss xmm3, xmm4
    LoadSS(c, 4, R32(c.eax + 0xCu));  // 002BFC6F movss xmm4, dword ptr [eax+0x0C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002BFC74 mulss xmm4, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002BFC78 addss xmm3, xmm4
    W32(c.ecx + 0x4u, c.xmm[3].u[0]);  // 002BFC7C movss [ecx+0x04], xmm3
    LoadSS(c, 3, R32(c.eax + 0x20u));  // 002BFC81 movss xmm3, dword ptr [eax+0x20]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002BFC86 mulss xmm3, xmm2
    LoadSS(c, 2, R32(c.eax + 0x1Cu));  // 002BFC8A movss xmm2, dword ptr [eax+0x1C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002BFC8F mulss xmm2, xmm1
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 002BFC93 movss xmm1, dword ptr [eax+0x18]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002BFC98 addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002BFC9C mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002BFCA0 addss xmm3, xmm1
    c.esp = c.esp & 0xFFFFFFF0u;  // 002BFCA4 and esp, 0xFFFFFFF0
    W32(c.ecx + 0x8u, c.xmm[3].u[0]);  // 002BFCA7 movss [ecx+0x08], xmm3
    c.esp = c.ebp;  // 002BFCAC mov esp, ebp
    c.ebp = Pop(c);  // 002BFCAE pop ebp
    return Ret(c);  // 002BFCAF ret
}

// Loc_TranslateString (002CA7E0)
// Loc_TranslateString: a localized string's text copied into out: with the translate cvar (0x00929b4c, its integer
// +0x20) set and a name of two characters or more, the string table's text (0x0029d5f0, the name in esi), else the
// name itself; with no text found, a warning (Com_Error 7, 0x008333d4) when the two missing-string cvars (0x0093f804,
// 0x00927b2c) are set and mode is not 1, and the name marked (va 0x00835264) or as it is (va "%s"); mode 1 then
// answers 0 without copying. 1 when copied. ecx and edx as the game leaves them
void Loc_TranslateString(X86Context& c) {
    Push(c, c.esi);  // 002CA7E0 push esi
    c.esi = c.eax;  // 002CA7E1 mov esi, eax
    c.eax = R32(0x929B4Cu);  // 002CA7E3 mov eax, [0x00929B4C]
    if (c.eax == 0) goto loc_002CA806;  // 002CA7EA jz 0x002CA806
    c.ecx = R32(c.eax + 0x20u);  // 002CA7EC mov ecx, [eax+0x20]
    if (c.ecx == 0) goto loc_002CA806;  // 002CA7F1 jz 0x002CA806
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_002CA806;  // 002CA7F6 jz 0x002CA806
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 002CA7F8 mov al, byte ptr [esi+0x01]
    if ((c.eax & 0xFF) == 0) goto loc_002CA806;  // 002CA7FD jz 0x002CA806
    CallAt(c, 0x0029D5F0, 0x002CA804);  // 002CA7FF call 0x0029D5F0
    goto loc_002CA808;  // 002CA804 jmp 0x002CA808
loc_002CA806:
    c.eax = c.esi;  // 002CA806 mov eax, esi
loc_002CA808:
    if (c.eax != 0) goto loc_002CA865;  // 002CA80A jnz 0x002CA865
    c.eax = R32(0x93F804u);  // 002CA80C mov eax, [0x0093F804]
    if (c.eax == 0) goto loc_002CA84E;  // 002CA813 jz 0x002CA84E
    c.ecx = R32(c.eax + 0x20u);  // 002CA815 mov ecx, [eax+0x20]
    if (c.ecx == 0) goto loc_002CA84E;  // 002CA81A jz 0x002CA84E
    c.eax = R32(0x927B2Cu);  // 002CA81C mov eax, [0x00927B2C]
    if (c.eax == 0) goto loc_002CA846;  // 002CA823 jz 0x002CA846
    c.ecx = R32(c.eax + 0x20u);  // 002CA825 mov ecx, [eax+0x20]
    if (c.ecx == 0) goto loc_002CA846;  // 002CA82A jz 0x002CA846
    if (c.edi == 0x1u) goto loc_002CA846;  // 002CA82F jz 0x002CA846
    c.eax = R32(c.esp + 0xCu);  // 002CA831 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 002CA835 push esi
    Push(c, c.eax);  // 002CA836 push eax
    Push(c, 0x8333D4u);  // 002CA837 push 0x8333D4
    Push(c, 0x7u);  // 002CA83C push 0x07
    CallAt(c, 0x002938F0, 0x002CA843);  // 002CA83E call 0x002938F0
    c.esp = c.esp + 0x10u;  // 002CA843 add esp, 0x10
loc_002CA846:
    Push(c, c.esi);  // 002CA846 push esi
    Push(c, 0x835264u);  // 002CA847 push 0x835264
    goto loc_002CA854;  // 002CA84C jmp 0x002CA854
loc_002CA84E:
    Push(c, c.esi);  // 002CA84E push esi
    Push(c, 0x82DDD4u);  // 002CA84F push 0x82DDD4
loc_002CA854:
    CallAt(c, 0x002A93D0, 0x002CA859);  // 002CA854 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002CA859 add esp, 0x08
    if (c.edi != 0x1u) goto loc_002CA865;  // 002CA85F jnz 0x002CA865
    c.eax = 0u;  // 002CA861 xor eax, eax
    c.esi = Pop(c);  // 002CA863 pop esi
    return Ret(c);  // 002CA864 ret
loc_002CA865:
    c.edx = R32(c.esp + 0x8u);  // 002CA865 mov edx, [esp+0x08]
    c.edx = c.edx - c.eax;  // 002CA869 sub edx, eax
    goto loc_002CA870;  // 002CA86B jmp 0x002CA870
loc_002CA870:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002CA870 mov cl, byte ptr [eax]
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 002CA872 mov byte ptr [edx+eax*1], cl
    c.eax = c.eax + 1u;  // 002CA875 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002CA870;  // 002CA878 jnz 0x002CA870
    c.eax = 0x1u;  // 002CA87A mov eax, 0x01
    c.esi = Pop(c);  // 002CA87F pop esi
    return Ret(c);  // 002CA880 ret
}

// Func_00379CC0 (00379CC0)
// CrtInitStub_379cc0 to _379d30: the C library's empty static initializers (a bare ret)
void Func_00379CC0(X86Context& c) {
    return Ret(c);  // 00379CC0 ret
}

// Func_00379CF0 (00379CF0)
void Func_00379CF0(X86Context& c) {
    return Ret(c);  // 00379CF0 ret
}

// Func_00379D00 (00379D00)
void Func_00379D00(X86Context& c) {
    return Ret(c);  // 00379D00 ret
}

// Func_00379D10 (00379D10)
void Func_00379D10(X86Context& c) {
    return Ret(c);  // 00379D10 ret
}

// Func_00379D20 (00379D20)
void Func_00379D20(X86Context& c) {
    return Ret(c);  // 00379D20 ret
}

// Func_00379D30 (00379D30)
void Func_00379D30(X86Context& c) {
    return Ret(c);  // 00379D30 ret
}

// Func_00379DF0 (00379DF0)
// StaticInit_Vtable_8bb768: an object's vtable (0x007c4d90) set at 0x008bb768
void Func_00379DF0(X86Context& c) {
    W32(0x8BB768u, 0x7C4D90u);  // 00379DF0 mov dword ptr [0x008BB768], 0x7C4D90
    return Ret(c);  // 00379DFA ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00248DB0) { decomp::exact::Func_00248DB0(ctx); }
DECOMP_FUNC(00248DD0) { decomp::exact::Q_CleanStrLower(ctx); }
DECOMP_FUNC(0024D200) { decomp::exact::Cmd_SetSpawnPt_f(ctx); }
DECOMP_FUNC(0024D240) { decomp::exact::Func_0024D240(ctx); }
DECOMP_FUNC(00250A10) { decomp::exact::Cmd_Where_f(ctx); }
DECOMP_FUNC(00251450) { decomp::exact::Cmd_UFO_f(ctx); }
DECOMP_FUNC(002514F0) { decomp::exact::Cmd_Noclip_f(ctx); }
DECOMP_FUNC(002515A0) { decomp::exact::Cmd_Notarget_f(ctx); }
DECOMP_FUNC(00293D20) { decomp::exact::Com_StringContains(ctx); }
DECOMP_FUNC(00295B80) { decomp::exact::DirToByte(ctx); }
DECOMP_FUNC(00297280) { decomp::exact::Com_Filter(ctx); }
DECOMP_FUNC(00297470) { decomp::exact::AngleNormalize180Quantized(ctx); }
DECOMP_FUNC(00297800) { decomp::exact::VecDistance(ctx); }
DECOMP_FUNC(00297840) { decomp::exact::VecDistance_00297840(ctx); }
DECOMP_FUNC(00299CC0) { decomp::exact::Com_FilterPath(ctx); }
DECOMP_FUNC(00299D50) { decomp::exact::PlaneFromPoints(ctx); }
DECOMP_FUNC(0029AB20) { decomp::exact::FS_IsCfgMenuOrDatFile(ctx); }
DECOMP_FUNC(0029C8C0) { decomp::exact::Mat44_GetAxis(ctx); }
DECOMP_FUNC(0029CD40) { decomp::exact::FS_FindOsPathForFile(ctx); }
DECOMP_FUNC(0029D1F0) { decomp::exact::FS_FOpenFileAppend(ctx); }
DECOMP_FUNC(0029D3C0) { decomp::exact::FS_FOpenFileWrite(ctx); }
DECOMP_FUNC(002BA530) { decomp::exact::NET_OutOfBandPrint(ctx); }
DECOMP_FUNC(002BFC10) { decomp::exact::Mat43_UntransformPoint(ctx); }
DECOMP_FUNC(002CA7E0) { decomp::exact::Loc_TranslateString(ctx); }
DECOMP_FUNC(00379CC0) { decomp::exact::Func_00379CC0(ctx); }
DECOMP_FUNC(00379CF0) { decomp::exact::Func_00379CF0(ctx); }
DECOMP_FUNC(00379D00) { decomp::exact::Func_00379D00(ctx); }
DECOMP_FUNC(00379D10) { decomp::exact::Func_00379D10(ctx); }
DECOMP_FUNC(00379D20) { decomp::exact::Func_00379D20(ctx); }
DECOMP_FUNC(00379D30) { decomp::exact::Func_00379D30(ctx); }
DECOMP_FUNC(00379DF0) { decomp::exact::Func_00379DF0(ctx); }
