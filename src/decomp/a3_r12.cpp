// Run-on parts and small renderer, client game, stream, effects command, network and server functions (batch r12),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r12.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
#include "decomp/regs.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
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

// Actor_RecordSentientPosition_IndexDivide (00200055): a run-on part of Actor_RecordSentientPosition (0x200050): the
// sentient's offset (ecx - eax) multiplied by 0x2AAAAAAB to divide it by the record size, on into the next part (in:
// ECX, EAX)
void Actor_RecordSentientPosition_IndexDivide(X86Context& c) {
    c.edx = c.ecx;
    c.edx = c.edx - c.eax;
    c.eax = 0x2AAAAAABu;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    return Jump(c, 0x00200060);
}

// Actor_RecordSentientPosition_IndexSign (00200065): a run-on part of Actor_RecordSentientPosition: the sign bit of
// the quotient (eax >> 31), on into the next part (in: EAX)
void Actor_RecordSentientPosition_IndexSign(X86Context& c) {
    c.eax = c.eax >> 31u;
    return Jump(c, 0x00200068);
}

// Actor_RecordSentientPosition_StampTime (00200068): a run-on part of Actor_RecordSentientPosition: the sentient
// index finished and the level time (0x98540C) stamped in its record (+0x868 of the actor esi, 0x50 bytes each) (in:
// EAX, EDX, ESI)
void Actor_RecordSentientPosition_StampTime(X86Context& c) {
    c.eax = c.eax + c.edx;
    c.edx = R32(0x98540Cu);
    c.eax = c.eax + c.eax * 4;
    c.eax = c.eax << 4u;
    W32(c.eax + c.esi * 1 + 0x868u, c.edx);
    return Jump(c, 0x0020007D);
}

// Actor_RecordSentientPosition_CopyOrigin (0020007D): a run-on part of Actor_RecordSentientPosition: the sentient
// entity's origin (+0x140..+0x148) read and its x and y stored in the record (+0x20, +0x24 of the entry at
// esi+0x850) (in: ECX, EAX, ESI)
void Actor_RecordSentientPosition_CopyOrigin(X86Context& c) {
    c.edx = R32(c.ecx);
    LoadSS(c, 0, R32(c.edx + 0x140u));
    LoadSS(c, 1, R32(c.edx + 0x144u));
    LoadSS(c, 2, R32(c.edx + 0x148u));
    c.eax = c.eax + c.esi * 1 + 0x850u;
    W32(c.eax + 0x20u, c.xmm[0].u[0]);
    W32(c.eax + 0x24u, c.xmm[1].u[0]);
    return Jump(c, 0x002000A8);
}

// Actor_RecordSentientPosition_CopyState (002000A8): a run-on part of Actor_RecordSentientPosition: the origin's z
// (+0x28), the sentient's team byte (+0x5A to +0x34) and short (+0x58 to +0x30) stored, and the actor's own x
// (+0x40) (in: EAX, XMM2, ECX, ESI)
void Actor_RecordSentientPosition_CopyState(X86Context& c) {
    W32(c.eax + 0x28u, c.xmm[2].u[0]);
    c.edx = uint32_t(R8(c.ecx + 0x5Au));
    W32(c.eax + 0x34u, c.edx);
    SetLow16(c.ecx, uint32_t(R16(c.ecx + 0x58u)));
    W16(c.eax + 0x30u, uint16_t((c.ecx & 0xFFFF)));
    c.edx = R32(c.esi);
    c.ecx = R32(c.edx + 0x140u);
    W32(c.eax + 0x40u, c.ecx);
    return Jump(c, 0x002000C7);
}

// Actor_RecordSentientPosition_CopyOwnY (002000C7): a run-on part of Actor_RecordSentientPosition: the actor's own y
// (+0x144) stored at +0x44 (in: ESI, EAX)
void Actor_RecordSentientPosition_CopyOwnY(X86Context& c) {
    c.edx = R32(c.esi);
    c.ecx = R32(c.edx + 0x144u);
    W32(c.eax + 0x44u, c.ecx);
    return Jump(c, 0x002000D2);
}

// Actor_RecordSentientPosition_ReadOwnZ (002000D2): a run-on part of Actor_RecordSentientPosition: the actor's own z
// (+0x148) read into ecx (in: ESI)
void Actor_RecordSentientPosition_ReadOwnZ(X86Context& c) {
    c.edx = R32(c.esi);
    c.ecx = R32(c.edx + 0x148u);
    return Jump(c, 0x002000DA);
}

// Actor_RecordSentientPosition_StoreOwnZ (002000DA): the last run-on part of Actor_RecordSentientPosition: the
// actor's own z stored at +0x48, and the return (in: EAX, ECX)
void Actor_RecordSentientPosition_StoreOwnZ(X86Context& c) {
    W32(c.eax + 0x48u, c.ecx);
    return Ret(c);
}

// R_CallClearScene (00234BE0): a jump to the renderer's ClearScene through its export table (0x928514, slot 0xB)
void R_CallClearScene(X86Context& c) {
    return Jump(c, R32(0x928514u));
}

// R_ClearAlpha (00234D90): two full-screen quads that write only alpha: 0, then 0x80 where the depth test passes at
// 0.9 of the far plane, then the custom scene (0x45EF0); off when bit 7 of the shader disable mask (0x901E8C) is set
// (in: EAX)
void R_ClearAlpha(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Cu)));
    c.esp = c.esp - 0xC8u;
    if (int8_t((c.eax & 0xFF)) >= 0) {
        Push(c, 0x1u);
        CallAt(c, 0x00062FC0, 0x00234DAA);
        Push(c, 0x0u);
        CallAt(c, 0x0005E430, 0x00234DB1);
        Push(c, 0x1000000u);
        CallAt(c, 0x0005E470, 0x00234DBB);
        Push(c, 0x0u);
        CallAt(c, 0x0005E490, 0x00234DC2);
        Push(c, 0x0u);
        CallAt(c, 0x0005E4B0, 0x00234DC9);
        c.eax = c.esp + 0x78u;
        Push(c, c.eax);
        CallAt(c, 0x0005DDB0, 0x00234DD3);
        CallAt(c, 0x00064650, 0x00234DD8);
        c.esp = c.esp + 0x14u;
        c.xmm[0].f[0] = float(int32_t(c.eax));
        W32(c.esp, c.xmm[0].u[0]);
        CallAt(c, 0x00064640, 0x00234DE9);
        Push(c, c.ecx);
        c.xmm[0].f[0] = float(int32_t(c.eax));
        W32(c.esp, c.xmm[0].u[0]);
        Push(c, 0x0u);
        c.ecx = c.esp + 0x70u;
        Push(c, 0x0u);
        Push(c, c.ecx);
        CallAt(c, 0x0005DED0, 0x00234E01);
        c.edx = c.esp + 0x78u;
        Push(c, 0x0u);
        Push(c, c.edx);
        CallAt(c, 0x0005DEB0, 0x00234E0D);
        Push(c, 0x0u);
        c.eax = c.esp + 0x84u;
        Push(c, 0x0u);
        Push(c, c.eax);
        CallAt(c, 0x0005DE40, 0x00234E1E);
        c.ecx = c.esp + 0x8Cu;
        Push(c, c.ecx);
        CallAt(c, 0x0005E270, 0x00234E2B);
        CallAt(c, 0x0005E730, 0x00234E30);
        Push(c, 0x1u);
        CallAt(c, 0x00062FC0, 0x00234E37);
        Push(c, 0x0u);
        CallAt(c, 0x0005E430, 0x00234E3E);
        Push(c, 0x1000000u);
        CallAt(c, 0x0005E470, 0x00234E48);
        Push(c, 0x0u);
        CallAt(c, 0x0005E490, 0x00234E4F);
        Push(c, 0x1u);
        CallAt(c, 0x0005E4B0, 0x00234E56);
        c.edx = c.esp + 0x40u;
        c.esp = c.esp + 0x40u;
        Push(c, c.edx);
        CallAt(c, 0x0005DDB0, 0x00234E63);
        CallAt(c, 0x00064650, 0x00234E68);
        c.xmm[0].f[0] = float(int32_t(c.eax));
        W32(c.esp, c.xmm[0].u[0]);
        CallAt(c, 0x00064640, 0x00234E76);
        Push(c, c.ecx);
        c.xmm[0].f[0] = float(int32_t(c.eax));
        W32(c.esp, c.xmm[0].u[0]);
        Push(c, 0x0u);
        c.eax = c.esp + 0xCu;
        Push(c, 0x0u);
        Push(c, c.eax);
        CallAt(c, 0x0005DED0, 0x00234E8E);
        LoadSS(c, 0, R32(0x8DB194u));
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E514u);
        c.esp = c.esp + 0x10u;
        c.ecx = c.esp + 0x4u;
        W32(c.esp, c.xmm[0].u[0]);
        Push(c, c.ecx);
        CallAt(c, 0x0005DF20, 0x00234EB0);
        c.edx = c.esp + 0x8u;
        Push(c, 0x80000000u);
        Push(c, c.edx);
        CallAt(c, 0x0005DEB0, 0x00234EBF);
        Push(c, 0x0u);
        c.eax = c.esp + 0x14u;
        Push(c, 0x0u);
        Push(c, c.eax);
        CallAt(c, 0x0005DE40, 0x00234ECD);
        c.ecx = c.esp + 0x1Cu;
        Push(c, c.ecx);
        CallAt(c, 0x0005E270, 0x00234ED7);
        c.esp = c.esp + 0x20u;
        CallAt(c, 0x0005E730, 0x00234EDF);
        CallAt(c, 0x00045EF0, 0x00234EE4);
    }
    c.esp = c.esp + 0xC8u;
    return Ret(c);
}

// R_DrawBackBufferOverlay (00234EF0): two full-screen quads in scenes of their own (no clears, colour write mask
// 0x10101): a plain one, then the back buffer texture over it with blend mode 8; nothing calls it
void R_DrawBackBufferOverlay(X86Context& c) {
    c.esp = c.esp - 0x64u;
    Push(c, 0x1u);
    CallAt(c, 0x00062FC0, 0x00234EFA);
    Push(c, 0x0u);
    CallAt(c, 0x0005E430, 0x00234F01);
    Push(c, 0x10101u);
    CallAt(c, 0x0005E470, 0x00234F0B);
    c.eax = c.esp + 0xCu;
    Push(c, c.eax);
    CallAt(c, 0x0005DDB0, 0x00234F15);
    CallAt(c, 0x00064650, 0x00234F1A);
    c.esp = c.esp + 0xCu;
    c.xmm[0].f[0] = float(int32_t(c.eax));
    W32(c.esp, c.xmm[0].u[0]);
    CallAt(c, 0x00064640, 0x00234F2B);
    Push(c, c.ecx);
    c.xmm[0].f[0] = float(int32_t(c.eax));
    W32(c.esp, c.xmm[0].u[0]);
    Push(c, 0x0u);
    c.ecx = c.esp + 0xCu;
    Push(c, 0x0u);
    Push(c, c.ecx);
    CallAt(c, 0x0005DED0, 0x00234F43);
    c.edx = c.esp + 0x14u;
    Push(c, c.edx);
    CallAt(c, 0x0005E270, 0x00234F4D);
    CallAt(c, 0x0005E730, 0x00234F52);
    Push(c, 0x1u);
    CallAt(c, 0x00062FC0, 0x00234F59);
    Push(c, 0x0u);
    CallAt(c, 0x0005E430, 0x00234F60);
    Push(c, 0x10101u);
    CallAt(c, 0x0005E470, 0x00234F6A);
    c.eax = c.esp + 0x24u;
    Push(c, c.eax);
    CallAt(c, 0x0005DDB0, 0x00234F74);
    CallAt(c, 0x0006AAE0, 0x00234F79);
    Push(c, c.eax);
    c.ecx = c.esp + 0x2Cu;
    Push(c, c.ecx);
    CallAt(c, 0x0005DE20, 0x00234F84);
    CallAt(c, 0x00064650, 0x00234F89);
    c.esp = c.esp + 0x2Cu;
    c.xmm[0].f[0] = float(int32_t(c.eax));
    W32(c.esp, c.xmm[0].u[0]);
    CallAt(c, 0x00064640, 0x00234F9A);
    Push(c, c.ecx);
    c.xmm[0].f[0] = float(int32_t(c.eax));
    W32(c.esp, c.xmm[0].u[0]);
    Push(c, 0x0u);
    c.edx = c.esp + 0xCu;
    Push(c, 0x0u);
    Push(c, c.edx);
    CallAt(c, 0x0005DED0, 0x00234FB2);
    Push(c, 0x0u);
    c.eax = c.esp + 0x18u;
    Push(c, 0x8u);
    Push(c, c.eax);
    CallAt(c, 0x0005DE40, 0x00234FC0);
    c.ecx = c.esp + 0x20u;
    Push(c, c.ecx);
    CallAt(c, 0x0005E270, 0x00234FCA);
    CallAt(c, 0x0005E730, 0x00234FCF);
    c.esp = c.esp + 0x88u;
    return Ret(c);
}

// CG_CallRendererExport1A (00275850): a jump through renderer export slot 0x1A (0x928550; an empty function in this
// game)
void CG_CallRendererExport1A(X86Context& c) {
    return Jump(c, R32(0x928550u));
}

// CG_CallSetFarCullDist (00275860): a jump to the renderer's SetFarCullDist through its export table (0x928520, slot
// 0xE)
void CG_CallSetFarCullDist(X86Context& c) {
    return Jump(c, R32(0x928520u));
}

// CG_DrawFrontBufferBlend (00277CA0): the front-buffer blend: the last frame drawn as a full-screen quad (offsets
// 0x8FEFCC/0x8FEFC8, blend mode 0x8FEFC4) in the colour 0x8FEFD0, its alpha (0x95F648, at most 0x8FEFE0) falling by
// the frame time each frame; blend modes 5 and 6 scale the colour by it too (in: EBX)
void CG_DrawFrontBufferBlend(X86Context& c) {
    float fa = 0, fb = 0;
    LoadSS(c, 0, R32(0x95F648u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x8DDAA0u);
    c.xmm[2] = X86Xmm{};
    c.esp = c.esp - 0x6Cu;
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(0x95F648u, c.xmm[0].u[0]);
    if (fa > fb) {
        W32(0x95F648u, c.xmm[2].u[0]);
        c.esp = c.esp + 0x6Cu;
        return Ret(c);
    }
    LoadSS(c, 1, R32(0x8FEFE0u));
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {
        c.xmm[0] = c.xmm[1];
        W32(0x95F648u, c.xmm[0].u[0]);
    }
    if (c.xmm[2].f[0] >= c.xmm[0].f[0]) goto loc_00277E63;
    x87_push(c, double(F(0x8FEFD8u)));
    Push(c, c.ebx);
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    Push(c, c.esi);
    CallAt(c, 0x001F0BF4, 0x00277D03);
    x87_push(c, double(F(0x8FEFD4u)));
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    SetLow8(c.ebx, (c.eax & 0xFF));
    CallAt(c, 0x001F0BF4, 0x00277D16);
    x87_push(c, double(F(0x8FEFD0u)));
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    W8(c.esp + 0x9u, uint8_t((c.eax & 0xFF)));
    CallAt(c, 0x001F0BF4, 0x00277D2B);
    x87_push(c, double(F(0x8FEFDCu)));
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    W8(c.esp + 0xAu, uint8_t((c.eax & 0xFF)));
    CallAt(c, 0x001F0BF4, 0x00277D40);
    c.eax = (c.eax & 0xFF);
    W32(c.esp + 0xCu, c.eax);
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }
    { uint32_t ea = (uint32_t)(0x95F648u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    CallAt(c, 0x001F0BF4, 0x00277D56);
    W8(c.esp + 0xBu, uint8_t((c.eax & 0xFF)));
    c.eax = R32(0x8D5124u);
    if (c.eax != 0x5u) {
        if (c.eax != 0x6u) goto loc_00277DB9;
    }
    c.ecx = (c.ebx & 0xFF);
    W32(c.esp + 0xCu, c.ecx);
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }
    { uint32_t ea = (uint32_t)(0x95F648u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    CallAt(c, 0x001F0BF4, 0x00277D7F);
    c.edx = uint32_t(R8(c.esp + 0x9u));
    W32(c.esp + 0xCu, c.edx);
    SetLow8(c.ebx, (c.eax & 0xFF));
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }
    { uint32_t ea = (uint32_t)(0x95F648u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    CallAt(c, 0x001F0BF4, 0x00277D99);
    W8(c.esp + 0x9u, uint8_t((c.eax & 0xFF)));
    c.eax = uint32_t(R8(c.esp + 0xAu));
    W32(c.esp + 0xCu, c.eax);
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }
    { uint32_t ea = (uint32_t)(0x95F648u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    CallAt(c, 0x001F0BF4, 0x00277DB5);
    W8(c.esp + 0xAu, uint8_t((c.eax & 0xFF)));
loc_00277DB9:
    c.ecx = c.esp + 0x10u;
    Push(c, c.ecx);
    CallAt(c, 0x0005DDB0, 0x00277DC3);
    c.eax = uint32_t(R8(c.esp + 0xDu));
    c.ecx = uint32_t(R8(c.esp + 0xEu));
    c.edx = 0u;
    SetHigh8(c.edx, uint32_t(R8(c.esp + 0xFu)));
    SetLow8(c.edx, (c.ebx & 0xFF));
    c.edx = c.edx << 8u;
    c.edx = c.edx | c.eax;
    c.edx = c.edx << 8u;
    c.esi = c.edx;
    c.esi = c.esi | c.ecx;
    c.edx = c.esp + 0x14u;
    Push(c, c.esi);
    Push(c, c.edx);
    CallAt(c, 0x0005DEB0, 0x00277DEC);
    c.eax = R32(0x8FEFC4u);
    Push(c, c.esi);
    Push(c, c.eax);
    c.ecx = c.esp + 0x24u;
    Push(c, c.ecx);
    CallAt(c, 0x0005DE40, 0x00277DFD);
    CallAt(c, 0x00064650, 0x00277E02);
    c.xmm[0].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x8FEFC8u);
    c.esp = c.esp + 0x14u;
    W32(c.esp, c.xmm[0].u[0]);
    CallAt(c, 0x00064640, 0x00277E1B);
    c.edx = R32(0x8FEFC8u);
    Push(c, c.ecx);
    c.xmm[0].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x8FEFCCu);
    c.eax = R32(0x8FEFCCu);
    W32(c.esp, c.xmm[0].u[0]);
    Push(c, c.edx);
    Push(c, c.eax);
    c.ecx = c.esp + 0x20u;
    Push(c, c.ecx);
    CallAt(c, 0x0005DED0, 0x00277E44);
    CallAt(c, 0x0006AAB0, 0x00277E49);
    Push(c, c.eax);
    c.edx = c.esp + 0x28u;
    Push(c, c.edx);
    CallAt(c, 0x0005DE20, 0x00277E54);
    c.eax = c.esp + 0x2Cu;
    Push(c, c.eax);
    CallAt(c, 0x0005E270, 0x00277E5E);
    c.esp = c.esp + 0x20u;
    c.esi = Pop(c);
    c.ebx = Pop(c);
loc_00277E63:
    c.esp = c.esp + 0x6Cu;
    return Ret(c);
}

// CG_EntityPreEvent_FireWeaponTags01 (0028A626): a case of CG_EntityPreEvent (0x28A5E0): CG_FireWeapon (0x2893B0)
// for the weapon's tags 0 and 1 (in: ESI)
void CG_EntityPreEvent_FireWeaponTags01(X86Context& c) {
    Push(c, 0x0u);
    Push(c, c.edi);
    c.eax = c.esi;
    c.ecx = c.esi;
    CallAt(c, 0x002893B0, 0x0028A632);
    Push(c, 0x1u);
    Push(c, c.edi);
    c.eax = c.esi;
    c.ecx = c.esi;
    CallAt(c, 0x002893B0, 0x0028A63E);
    c.esp = c.esp + 0x10u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// CG_EntityPreEvent_FireWeaponTags23 (0028A647): a case of CG_EntityPreEvent: CG_FireWeapon for the weapon's tags 2
// and 3 (in: ESI)
void CG_EntityPreEvent_FireWeaponTags23(X86Context& c) {
    Push(c, 0x2u);
    Push(c, c.edi);
    c.eax = c.esi;
    c.ecx = c.esi;
    CallAt(c, 0x002893B0, 0x0028A653);
    Push(c, 0x3u);
    Push(c, c.edi);
    c.eax = c.esi;
    c.ecx = c.esi;
    CallAt(c, 0x002893B0, 0x0028A65F);
    c.esp = c.esp + 0x10u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// CG_EntityPreEvent_FireWeaponTag0 (0028A668): a case of CG_EntityPreEvent: CG_FireWeapon for the weapon's tag 0
// (in: ESI)
void CG_EntityPreEvent_FireWeaponTag0(X86Context& c) {
    Push(c, 0x0u);
    Push(c, c.edi);
    c.eax = c.esi;
    c.ecx = c.esi;
    CallAt(c, 0x002893B0, 0x0028A674);
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// CG_EntityPreEvent_WeaponSound (0028A67D): a case of CG_EntityPreEvent: the sound at +8 of the entity's weapon def
// (byte +3, the table at 0x95F4D8) played (FXCmd_PlayWeaponSound, value 0xD) (in: ESI)
void CG_EntityPreEvent_WeaponSound(X86Context& c) {
    c.edx = uint32_t(R8(c.esi + 0x3u));
    c.eax = R32(0x95F4D8u);
    c.ecx = R32(c.eax + c.edx * 4);
    c.edx = R32(c.ecx + 0x8u);
    Push(c, 0xDu);
    Push(c, c.edx);
    c.eax = c.esi;
    CallAt(c, 0x002A62D0, 0x0028A696);
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// CG_EntityPreEvent_FireEmpty (0028A69F): a case of CG_EntityPreEvent: the empty-weapon click (CG_FireWeaponEmpty)
// (in: ESI)
void CG_EntityPreEvent_FireEmpty(X86Context& c) {
    Push(c, c.edi);
    c.eax = c.esi;
    CallAt(c, 0x002887F0, 0x0028A6A7);
    c.esp = c.esp + 0x4u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// CG_EntityPreEvent_BulletImpact (0028A6DA): a case of CG_EntityPreEvent: the direction of byte +4 read (0x295B40)
// and a bullet impact made at the entity's origin (0x28A370) with its bytes +2 and +3 (in: ESI)
void CG_EntityPreEvent_BulletImpact(X86Context& c) {
    c.eax = uint32_t(R8(c.esi + 0x4u));
    c.ecx = c.esp + 0x8u;
    CallAt(c, 0x00295B40, 0x0028A6E7);
    c.edx = uint32_t(R8(c.esi + 0x2u));
    c.edi = uint32_t(R8(c.esi + 0x3u));
    Push(c, c.edx);
    c.eax = c.esi + 0x140u;
    Push(c, c.eax);
    c.eax = c.ecx;
    c.ecx = c.esi;
    CallAt(c, 0x0028A370, 0x0028A700);
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Stream_AddZoneRawFile (0028EAA0): a raw file record {data, size} made (from the zone's memory context, else an
// aligned heap block) and stored under the hash of the name's base name; returns the entry's value address (ret 0xC)
// (in: ECX)
void Stream_AddZoneRawFile(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF8u;
    c.esp = c.esp - 0x104u;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, c.eax);
    c.ebx = c.ecx;
    Push(c, 0x7Fu);
    c.ecx = c.esp + 0x14u;
    Push(c, c.ecx);
    c.edx = c.esp + 0x1Cu;
    Push(c, c.edx);
    CallAt(c, 0x000442E0, 0x0028EAC3);
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Cu)));
    c.esp = c.esp + 0x10u;
    W8(c.esp + 0x8Fu, uint8_t((c.eax & 0xFF)));
    Push(c, 0x1u);
    c.esi = c.esp + 0x94u;
    c.eax = c.esp + 0x14u;
    CallAt(c, 0x0001F040, 0x0028EAE3);
    ua = c.ebx; ub = 0xFFFFFFFFu;
    c.ecx = 0x20u;
    c.esi = c.eax;
    c.edi = c.esp + 0x10u;
    x86_rep_movs(c, kernel::g_base, 4);
    if (ua == ub) goto loc_0028EB19;
    if (int32_t(c.ebx) < 0) goto loc_0028EB0A;
    if (int32_t(c.ebx) >= int32_t(0x63u)) goto loc_0028EB0A;
    c.ecx = R32(0x95F638u);
    c.ecx = R32(c.ecx + c.ebx * 4 + 0x38u);
    goto loc_0028EB0C;
loc_0028EB0A:
    c.ecx = 0u;
loc_0028EB0C:
    Push(c, 0x8u);
    Push(c, 0x10u);
    CallAt(c, 0x0028C0F0, 0x0028EB15);
    if (c.eax != 0) goto loc_0028EB25;
loc_0028EB19:
    Push(c, 0x8u);
    Push(c, 0x10u);
    CallAt(c, 0x00042C50, 0x0028EB22);
    c.esp = c.esp + 0x8u;
loc_0028EB25:
    c.edx = R32(c.ebp + 0xCu);
    c.ecx = R32(c.ebp + 0x8u);
    c.esi = c.eax;
    c.eax = R32(c.ebp + 0x10u);
    W32(c.esi + 0x4u, c.eax);
    W32(c.esi, c.edx);
    c.edi = R32(c.ecx + c.ebx * 4 + 0x5Cu);
    c.eax = c.esp + 0x10u;
    c.ebx = c.edi + 0xD8u;
    CallAt(c, 0x0001D830, 0x0028EB48);
    c.edx = c.esp + 0xCu;
    Push(c, c.edx);
    Push(c, c.ebx);
    W32(c.esp + 0x14u, c.eax);
    CallAt(c, 0x000231F0, 0x0028EB57);
    if (c.eax != 0) {
        c.eax = R32(c.eax);
        if (c.eax != 0xFFFFFFFFu) goto loc_0028EB6F;
    }
    c.eax = 0u;
    W32(c.eax, c.esi);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c, 0xC);
loc_0028EB6F:
    if (c.eax >= R32(c.edi + 0xE0u)) {
        c.eax = 0u;
    }
    c.ecx = R32(c.edi + 0xE4u);
    c.eax = c.ecx + c.eax * 8 + 0x4u;
    c.edi = Pop(c);
    W32(c.eax, c.esi);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c, 0xC);
}

// Stream_RetireRequest (00291850): once the stream system's (esi) request slot is done (state 3, or no slot): it
// unlinked, the current zone released, the slot id cleared for its memory context kind, state 2, and the request
// destroyed and freed (in: ESI)
void Stream_RetireRequest(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x20u);
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = c.ebp | 0xFFFFFFFFu;
    c.ebx = 0u;
    ua = c.eax; ub = c.ebp;
    Push(c, c.edi);
    if (ua == ub) goto loc_00291879;
    c.ecx = R32(c.esi + c.eax * 4 + 0x38u);
    if (c.ecx == c.ebx) goto loc_00291879;
    SetLow8(c.ecx, (R32(c.ecx + 0xDCu) == 0x3u) ? 1u : 0u);
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_0029191B;
loc_00291879:
    c.edi = R32(c.esi + c.eax * 4 + 0x38u);
    c.eax = R32(c.edi);
    c.ecx = R32(c.edi + 0x4u);
    W32(c.eax + 0x4u, c.ecx);
    c.edx = R32(c.edi + 0x4u);
    c.eax = R32(c.edi);
    W32(c.edx, c.eax);
    W32(c.esi + 0x364u, R32(c.esi + 0x364u) - 1u);
    c.eax = R32(c.esi + 0x354u);
    if (c.eax != c.ebx) {
        Push(c, c.eax);
        c.ecx = c.esi;
        CallAt(c, 0x0028C780, 0x002918A4);
        c.ecx = R32(c.esi + 0x354u);
        W32(c.ecx + 0x28u, c.ebp);
        W32(c.esi + 0x354u, c.ebx);
    }
    if (R32(c.edi + 0x78u) == c.ebx) {
        c.edx = R32(c.edi + 0x74u);
        c.ecx = R32(0x95F638u);
        Push(c, c.edx);
        CallAt(c, 0x0028E550, 0x002918C7);
        W32(c.edi + 0x78u, c.eax);
    }
    c.eax = R32(c.edi + 0x78u);
    c.eax = R32(c.eax);
    if (c.eax == c.ebx) {
        W32(c.esi + 0x2Cu, c.ebp);
        goto loc_002918EA;
    }
    if (c.eax == 0x7u) {
        W32(c.esi + 0x28u, c.ebp);
        goto loc_002918EA;
    }
    if (c.eax != 0x2u) goto loc_002918EA;
    W32(c.esi + 0x34u, c.ebp);
loc_002918EA:
    c.ecx = R32(c.esi + 0x20u);
    W32(c.esi + c.ecx * 4 + 0x38u, c.ebx);
    c.edx = R32(c.esi + 0x20u);
    W32(c.esi + c.edx * 4 + 0x1C4u, c.ebx);
    c.eax = c.edi;
    W32(c.esi + 0x10u, 0x2u);
    W32(c.esi + 0x20u, c.ebp);
    W32(c.esi + 0x24u, c.ebx);
    CallAt(c, 0x00291380, 0x0029190F);
    c.ecx = R32(0x95F624u);
    Push(c, c.edi);
    CallAt(c, 0x00044910, 0x0029191B);
loc_0029191B:
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// StreamRequest_Init (00291FD0): a stream request record (esi) cleared and set up for the name (eax), pak and zone
// id (fixed name string, -1 handles, +0xDC 1, +0xE0 3), the load progress globals zeroed, then started
// (StreamRequest_Start with the 16-byte block); the record returned (ret 0x18) (in: ESI)
void StreamRequest_Init(X86Context& c) {
    Push(c, c.ecx);
    Push(c, c.ebx);
    Push(c, c.edi);
    Push(c, c.eax);
    Push(c, 0x3Fu);
    c.ecx = c.esp + 0x10u;
    Push(c, c.ecx);
    c.edi = 0u;
    c.ebx = c.esi + 0x8u;
    Push(c, c.ebx);
    W32(c.esi, c.edi);
    W32(c.esi + 0x4u, c.edi);
    CallAt(c, 0x000442E0, 0x00291FEB);
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x18u)));
    c.eax = R32(c.esp + 0x20u);
    W8(c.ebx + 0x3Fu, uint8_t((c.edx & 0xFF)));
    c.ecx = R32(c.esp + 0x24u);
    W32(c.esi + 0x48u, c.eax);
    c.xmm[0] = X86Xmm{};
    W32(c.esi + 0x4Cu, c.edi);
    c.eax = c.eax | 0xFFFFFFFFu;
    W32(c.esi + 0x50u, c.eax);
    W32(c.esi + 0x58u, c.edi);
    W32(c.esi + 0x54u, c.edi);
    W32(c.esi + 0x60u, c.edi);
    W32(c.esi + 0x5Cu, c.edi);
    W32(c.esi + 0x68u, c.edi);
    W32(c.esi + 0x64u, c.edi);
    W32(c.esi + 0x70u, c.edi);
    W32(c.esi + 0x6Cu, c.edi);
    W32(c.esi + 0x80u, c.eax);
    W32(c.esi + 0x88u, c.eax);
    W32(c.esi + 0x74u, c.ecx);
    c.ecx = R32(c.esp + 0x2Cu);
    W32(c.esi + 0x78u, c.edi);
    W32(c.esi + 0x7Cu, c.edi);
    W32(c.esi + 0x84u, c.edi);
    W32(c.esi + 0x8Cu, c.edi);
    W32(c.esi + 0xC0u, c.edi);
    W32(c.esi + 0xD4u, c.eax);
    c.eax = R32(c.esp + 0x28u);
    c.edx = c.esp;
    W32(c.edx, c.eax);
    c.eax = R32(c.esp + 0x30u);
    W32(c.edx + 0x4u, c.ecx);
    c.ecx = R32(c.esp + 0x34u);
    W32(c.esi + 0xD8u, c.edi);
    W32(c.esi + 0xDCu, 0x1u);
    W32(c.esi + 0xE0u, 0x3u);
    W32(c.edx + 0x8u, c.eax);
    c.eax = c.esi;
    W32(0x95F618u, c.xmm[0].u[0]);
    W32(0x95F61Cu, c.edi);
    W32(0x95F738u, c.edi);
    W32(0x95F73Cu, c.edi);
    W32(0x95F740u, c.xmm[0].u[0]);
    W32(0x95F744u, c.xmm[0].u[0]);
    W32(c.edx + 0xCu, c.ecx);
    CallAt(c, 0x00291F40, 0x002920B6);
    c.edi = Pop(c);
    c.eax = c.esi;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c, 0x18);
}

// Stream_IsChunkReady (00292220): 1 in al when the request's (eax) current entry is read (flag 4, or its request
// done) or its read has reached the entry's end; else 0, with the load progress shown (in: EAX)
void Stream_IsChunkReady(X86Context& c) {
    c.esp = c.esp - 0xCu;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.edi + 0x80u);
    c.edx = R32(c.edi + 0x7Cu);
    c.edx = R32(c.edx + 0x8u);
    c.ecx = c.eax + c.eax * 2;
    c.eax = R32(c.edi + 0xD4u);
    c.ecx = R32(c.edx + c.ecx * 8 + 0x14u);
    c.eax = c.eax + c.eax * 4;
    c.ebx = c.ecx + c.eax * 4;
    CallAt(c, 0x00291960, 0x0029224D);
    c.esi = R32(c.ebx + 0xCu);
    c.eax = R32(c.edi + 0x80u);
    c.esi = uint32_t(int32_t(c.esi) * int32_t(0x1Cu));
    c.edx = c.eax + c.eax * 2;
    c.eax = R32(c.edi + 0x7Cu);
    c.ecx = R32(c.eax + 0x8u);
    c.ebp = R32(c.ecx + c.edx * 8 + 0x10u);
    SetLow8(c.eax, uint32_t(R8(c.esi + c.ebp * 1 + 0xCu)));
    c.esi = c.esi + c.ebp;
    if (((c.eax & 0xFF) & 0x4u) != 0) goto loc_002922AC;
    c.ebp = R32(c.esi + 0x10u);
    if (c.ebp == 0xFFFFFFFFu) goto loc_002922C0;
    Push(c, c.ebp);
    CallAt(c, 0x000C9DB0, 0x0029227E);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0xFFFFFFFFu) goto loc_002922AC;
    c.edi = R32(c.edi + 0xD8u);
    c.ecx = R32(c.esi + 0x14u);
    c.eax = R32(c.ebx + 0x8u);
    c.edx = c.esp + 0x10u;
    Push(c, c.edx);
    c.edi = c.edi - c.ecx;
    Push(c, c.ebp);
    c.edi = c.edi + c.eax;
    CallAt(c, 0x000C9EA0, 0x002922A1);
    c.edx = R32(c.esp + 0x18u);
    c.esp = c.esp + 0x8u;
    if (c.edx < c.edi) goto loc_002922B6;
loc_002922AC:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    SetLow8(c.eax, 0x1u);
    c.ebx = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
loc_002922B6:
    c.ecx = 0x95F738u;
    CallAt(c, 0x00024E40, 0x002922C0);
loc_002922C0:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    SetLow8(c.eax, 0u);
    c.ebx = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Sys_ForceCrash (00293850): 0x12345678 written to address 0, to crash on purpose
void Sys_ForceCrash(X86Context& c) {
    W32(0x0u, 0x12345678u);
    return Ret(c);
}

// BoxOnPlaneSide_Signbits0 (00293EF8): a case of BoxOnPlaneSide (0x293E70, the jump table at 0x98AD78): the two
// distances of a box (ebx, ecx) from a plane (edx) whose normal has sign bits 0, on x87, compared with its distance:
// 1 front, 2 back, 3 both (in: EBX, EDX, ECX, EAX)
void BoxOnPlaneSide_Signbits0(X86Context& c) {
    { uint32_t ea = (uint32_t)(c.ebx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    x87_push(c, double(F(c.edx + 0x4u)));
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { double v = ST(c, 0); x87_push(c, v); }
    { uint32_t ea = (uint32_t)(c.ebx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    x87_push(c, double(F(c.edx + 0x8u)));
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { uint32_t ea = (uint32_t)(c.ecx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { double v = ST(c, 0); x87_push(c, v); }
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 5); ST(c, 5) = t; }
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, (d + s)); x87_pop(c); }
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, (d + s)); x87_pop(c); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 3); ST(c, 3) = t; }
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, (d + s)); x87_pop(c); }
    goto loc_00294085;
loc_00294085:
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, (d + s)); x87_pop(c); }
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }
    c.ecx = 0u;
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) ^ 0x1u);
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) + ((c.eax >> 8) & 0xFF));
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));
    c.ebx = Pop(c);
    c.eax = c.ecx;
    return Ret(c);
}

// BoxOnPlaneSide_Signbits1 (00293F2B): the same for sign bits 1 (x negative) (in: ECX, EDX, EBX, EAX)
void BoxOnPlaneSide_Signbits1(X86Context& c) {
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    x87_push(c, double(F(c.edx + 0x4u)));
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { uint32_t ea = (uint32_t)(c.ebx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { double v = ST(c, 0); x87_push(c, v); }
    { uint32_t ea = (uint32_t)(c.ebx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    x87_push(c, double(F(c.edx + 0x8u)));
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { uint32_t ea = (uint32_t)(c.ecx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { double v = ST(c, 0); x87_push(c, v); }
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 5); ST(c, 5) = t; }
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, (d + s)); x87_pop(c); }
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, (d + s)); x87_pop(c); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 3); ST(c, 3) = t; }
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, (d + s)); x87_pop(c); }
    goto loc_00294085;
loc_00294085:
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, (d + s)); x87_pop(c); }
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }
    c.ecx = 0u;
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) ^ 0x1u);
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) + ((c.eax >> 8) & 0xFF));
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));
    c.ebx = Pop(c);
    c.eax = c.ecx;
    return Ret(c);
}

// BoxOnPlaneSide_Signbits2 (00293F5E): the same for sign bits 2 (y negative) (in: EBX, EDX, ECX, EAX)
void BoxOnPlaneSide_Signbits2(X86Context& c) {
    { uint32_t ea = (uint32_t)(c.ebx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    x87_push(c, double(F(c.edx + 0x4u)));
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { double v = ST(c, 0); x87_push(c, v); }
    { uint32_t ea = (uint32_t)(c.ecx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    x87_push(c, double(F(c.edx + 0x8u)));
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { uint32_t ea = (uint32_t)(c.ebx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { double v = ST(c, 0); x87_push(c, v); }
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 5); ST(c, 5) = t; }
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, (d + s)); x87_pop(c); }
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, (d + s)); x87_pop(c); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 3); ST(c, 3) = t; }
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, (d + s)); x87_pop(c); }
    goto loc_00294085;
loc_00294085:
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, (d + s)); x87_pop(c); }
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }
    c.ecx = 0u;
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) ^ 0x1u);
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) + ((c.eax >> 8) & 0xFF));
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));
    c.ebx = Pop(c);
    c.eax = c.ecx;
    return Ret(c);
}

// BoxOnPlaneSide_Signbits3 (00293F91): the same for sign bits 3 (x and y negative) (in: ECX, EDX, EBX, EAX)
void BoxOnPlaneSide_Signbits3(X86Context& c) {
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    x87_push(c, double(F(c.edx + 0x4u)));
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { uint32_t ea = (uint32_t)(c.ebx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { double v = ST(c, 0); x87_push(c, v); }
    { uint32_t ea = (uint32_t)(c.ecx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    x87_push(c, double(F(c.edx + 0x8u)));
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { uint32_t ea = (uint32_t)(c.ebx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { double v = ST(c, 0); x87_push(c, v); }
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 5); ST(c, 5) = t; }
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, (d + s)); x87_pop(c); }
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, (d + s)); x87_pop(c); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 3); ST(c, 3) = t; }
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, (d + s)); x87_pop(c); }
    goto loc_00294085;
loc_00294085:
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, (d + s)); x87_pop(c); }
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }
    c.ecx = 0u;
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) ^ 0x1u);
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) + ((c.eax >> 8) & 0xFF));
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));
    c.ebx = Pop(c);
    c.eax = c.ecx;
    return Ret(c);
}

// BoxOnPlaneSide_Signbits4 (00293FC4): the same for sign bits 4 (z negative) (in: EBX, EDX, ECX, EAX)
void BoxOnPlaneSide_Signbits4(X86Context& c) {
    { uint32_t ea = (uint32_t)(c.ebx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    x87_push(c, double(F(c.edx + 0x4u)));
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { double v = ST(c, 0); x87_push(c, v); }
    { uint32_t ea = (uint32_t)(c.ebx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    x87_push(c, double(F(c.edx + 0x8u)));
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { uint32_t ea = (uint32_t)(c.ecx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { double v = ST(c, 0); x87_push(c, v); }
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 5); ST(c, 5) = t; }
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, (d + s)); x87_pop(c); }
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, (d + s)); x87_pop(c); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 3); ST(c, 3) = t; }
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, (d + s)); x87_pop(c); }
    goto loc_00294085;
loc_00294085:
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, (d + s)); x87_pop(c); }
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }
    c.ecx = 0u;
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) ^ 0x1u);
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) + ((c.eax >> 8) & 0xFF));
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));
    c.ebx = Pop(c);
    c.eax = c.ecx;
    return Ret(c);
}

// BoxOnPlaneSide_Signbits5 (00293FF7): the same for sign bits 5 (x and z negative) (in: ECX, EDX, EBX, EAX)
void BoxOnPlaneSide_Signbits5(X86Context& c) {
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    x87_push(c, double(F(c.edx + 0x4u)));
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { uint32_t ea = (uint32_t)(c.ebx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { double v = ST(c, 0); x87_push(c, v); }
    { uint32_t ea = (uint32_t)(c.ebx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    x87_push(c, double(F(c.edx + 0x8u)));
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { uint32_t ea = (uint32_t)(c.ecx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { double v = ST(c, 0); x87_push(c, v); }
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 5); ST(c, 5) = t; }
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, (d + s)); x87_pop(c); }
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, (d + s)); x87_pop(c); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 3); ST(c, 3) = t; }
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, (d + s)); x87_pop(c); }
    goto loc_00294085;
loc_00294085:
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, (d + s)); x87_pop(c); }
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }
    c.ecx = 0u;
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) ^ 0x1u);
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) + ((c.eax >> 8) & 0xFF));
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));
    c.ebx = Pop(c);
    c.eax = c.ecx;
    return Ret(c);
}

// BoxOnPlaneSide_Signbits6 (00294027): the same for sign bits 6 (y and z negative) (in: EBX, EDX, ECX, EAX)
void BoxOnPlaneSide_Signbits6(X86Context& c) {
    { uint32_t ea = (uint32_t)(c.ebx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    x87_push(c, double(F(c.edx + 0x4u)));
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { double v = ST(c, 0); x87_push(c, v); }
    { uint32_t ea = (uint32_t)(c.ecx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    x87_push(c, double(F(c.edx + 0x8u)));
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { uint32_t ea = (uint32_t)(c.ebx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { double v = ST(c, 0); x87_push(c, v); }
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 5); ST(c, 5) = t; }
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, (d + s)); x87_pop(c); }
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, (d + s)); x87_pop(c); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 3); ST(c, 3) = t; }
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, (d + s)); x87_pop(c); }
    goto loc_00294085;
loc_00294085:
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, (d + s)); x87_pop(c); }
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }
    c.ecx = 0u;
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) ^ 0x1u);
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) + ((c.eax >> 8) & 0xFF));
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));
    c.ebx = Pop(c);
    c.eax = c.ecx;
    return Ret(c);
}

// BoxOnPlaneSide_Signbits7 (00294057): the same for sign bits 7 (all negative) (in: ECX, EDX, EBX, EAX)
void BoxOnPlaneSide_Signbits7(X86Context& c) {
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    x87_push(c, double(F(c.edx + 0x4u)));
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { uint32_t ea = (uint32_t)(c.ebx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { double v = ST(c, 0); x87_push(c, v); }
    { uint32_t ea = (uint32_t)(c.ecx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    x87_push(c, double(F(c.edx + 0x8u)));
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { uint32_t ea = (uint32_t)(c.ebx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }
    { double v = ST(c, 0); x87_push(c, v); }
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 5); ST(c, 5) = t; }
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, (d + s)); x87_pop(c); }
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, (d + s)); x87_pop(c); }
    { double t = ST(c, 0); ST(c, 0) = ST(c, 3); ST(c, 3) = t; }
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, (d + s)); x87_pop(c); }
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, (d + s)); x87_pop(c); }
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }
    c.ecx = 0u;
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) ^ 0x1u);
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) + ((c.eax >> 8) & 0xFF));
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));
    c.ebx = Pop(c);
    c.eax = c.ecx;
    return Ret(c);
}

// SCR_InitLoadingSpinner (002982D0): the four loading spinner images (0x1080-byte DDS copies from 0x8D5B38 on,
// aligned allocations) loaded as spinner_a..d into the 8 icon frames a a a b c d c b
void SCR_InitLoadingSpinner(X86Context& c) {
    c.esp = c.esp - 0x28u;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0x30000u);
    Push(c, 0x80u);
    Push(c, 0x1080u);
    CallAt(c, 0x00093950, 0x002982EB);
    Push(c, 0x30000u);
    c.ebx = c.eax;
    Push(c, 0x80u);
    c.ecx = 0x420u;
    c.esi = 0x8D5B38u;
    c.edi = c.ebx;
    Push(c, 0x1080u);
    x86_rep_movs(c, kernel::g_base, 4);
    CallAt(c, 0x00093950, 0x0029830F);
    Push(c, 0x30000u);
    c.ebp = c.eax;
    Push(c, 0x80u);
    c.ecx = 0x420u;
    c.esi = 0x8D6BB8u;
    c.edi = c.ebp;
    Push(c, 0x1080u);
    x86_rep_movs(c, kernel::g_base, 4);
    CallAt(c, 0x00093950, 0x00298333);
    Push(c, 0x30000u);
    c.edi = c.eax;
    Push(c, 0x80u);
    c.ecx = 0x420u;
    c.esi = 0x8D7C38u;
    Push(c, 0x1080u);
    W32(c.esp + 0x40u, c.eax);
    x86_rep_movs(c, kernel::g_base, 4);
    CallAt(c, 0x00093950, 0x00298359);
    c.edi = c.eax;
    c.esp = c.esp + 0x30u;
    c.ecx = 0x420u;
    c.esi = 0x8D8CB8u;
    x86_rep_movs(c, kernel::g_base, 4);
    Push(c, 0x8377A4u);
    c.ecx = c.esp + 0x1Cu;
    W32(c.esp + 0x18u, c.eax);
    CallAt(c, 0x00011060, 0x0029837C);
    Push(c, 0x1080u);
    Push(c, c.ebx);
    c.eax = c.esp + 0x20u;
    Push(c, 0x0u);
    Push(c, c.eax);
    CallAt(c, 0x000635A0, 0x0029838E);
    c.esp = c.esp + 0x10u;
    Push(c, 0x837798u);
    c.ecx = c.esp + 0x1Cu;
    W32(0x95F5E4u, c.eax);
    W32(0x95F5E8u, c.eax);
    W32(0x95F5ECu, c.eax);
    CallAt(c, 0x00011060, 0x002983AE);
    Push(c, 0x1080u);
    Push(c, c.ebp);
    c.ecx = c.esp + 0x20u;
    Push(c, 0x0u);
    Push(c, c.ecx);
    CallAt(c, 0x000635A0, 0x002983C0);
    c.esp = c.esp + 0x10u;
    Push(c, 0x83778Cu);
    c.ecx = c.esp + 0x1Cu;
    W32(0x95F5F0u, c.eax);
    CallAt(c, 0x00011060, 0x002983D6);
    c.edx = R32(c.esp + 0x10u);
    Push(c, 0x1080u);
    Push(c, c.edx);
    c.eax = c.esp + 0x20u;
    Push(c, 0x0u);
    Push(c, c.eax);
    CallAt(c, 0x000635A0, 0x002983EC);
    c.esp = c.esp + 0x10u;
    Push(c, 0x837780u);
    c.ecx = c.esp + 0x1Cu;
    W32(0x95F5F4u, c.eax);
    CallAt(c, 0x00011060, 0x00298402);
    Push(c, 0x1080u);
    c.ecx = R32(c.esp + 0x18u);
    Push(c, c.ecx);
    c.edx = c.esp + 0x20u;
    Push(c, 0x0u);
    Push(c, c.edx);
    CallAt(c, 0x000635A0, 0x00298418);
    c.ecx = R32(0x95F5F0u);
    c.esp = c.esp + 0x10u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    W32(0x95F5F8u, c.eax);
    c.eax = R32(0x95F5F4u);
    c.ebp = Pop(c);
    W32(0x95F5FCu, c.eax);
    W32(0x95F600u, c.ecx);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x28u;
    return Ret(c);
}

// Com_GetRealEvent (00299890): the next event (into ebx) from the journal file (com_journal 2) or the system
// (Sys_GetEvent, written to the journal when com_journal is 1); ebx returned (in: EBX)
void Com_GetRealEvent(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x30u;
    Push(c, c.esi);
    c.esi = R32(0x940A00u);
    ua = R32(c.esi + 0x20u); ub = 0x2u;
    Push(c, c.edi);
    if (ua == ub) {
        c.eax = R32(0x93FCE0u);
        Push(c, c.eax);
        c.ecx = c.esp + 0xCu;
        Push(c, 0x18u);
        Push(c, c.ecx);
        CallAt(c, 0x00297AF0, 0x002998B3);
        c.esp = c.esp + 0xCu;
        if (c.eax != 0x18u) {
            Push(c, 0x837F34u);
            Push(c, 0x0u);
            CallAt(c, 0x002938F0, 0x002998C7);
            c.esp = c.esp + 0x8u;
        }
        c.ecx = R32(c.esp + 0x18u);
        if (c.ecx == 0) goto loc_002999B1;
        Push(c, c.ecx);
        c.edi = c.ecx;
        CallAt(c, 0x00042C10, 0x002998DE);
        Push(c, c.edi);
        c.esi = c.eax;
        Push(c, 0x0u);
        Push(c, c.esi);
        CallAt(c, 0x002971A0, 0x002998E9);
        c.edx = R32(0x93FCE0u);
        c.eax = R32(c.esp + 0x28u);
        Push(c, c.edx);
        Push(c, c.eax);
        Push(c, c.esi);
        W32(c.esp + 0x38u, c.esi);
        CallAt(c, 0x00297AF0, 0x002998FF);
        c.ecx = R32(c.esp + 0x34u);
        c.esp = c.esp + 0x1Cu;
        if (c.eax == c.ecx) goto loc_002999B1;
        Push(c, 0x837F34u);
        goto loc_002999A3;
    }
    c.edi = c.esp + 0x20u;
    CallAt(c, 0x00222F20, 0x00299921);
    c.ecx = R32(c.eax);
    W32(c.esp + 0x8u, c.ecx);
    c.edx = R32(c.eax + 0x4u);
    W32(c.esp + 0xCu, c.edx);
    c.ecx = R32(c.eax + 0x8u);
    W32(c.esp + 0x10u, c.ecx);
    c.edx = R32(c.eax + 0xCu);
    W32(c.esp + 0x14u, c.edx);
    c.ecx = R32(c.eax + 0x10u);
    W32(c.esp + 0x18u, c.ecx);
    c.eax = R32(c.eax + 0x14u);
    W32(c.esp + 0x1Cu, c.eax);
    if (R32(c.esi + 0x20u) != 0x1u) goto loc_002999B1;
    c.ecx = R32(0x93FCE0u);
    Push(c, c.ecx);
    c.edx = c.esp + 0xCu;
    Push(c, 0x18u);
    Push(c, c.edx);
    CallAt(c, 0x00297A60, 0x00299963);
    c.esp = c.esp + 0xCu;
    if (c.eax != 0x18u) {
        Push(c, 0x837D40u);
        Push(c, 0x0u);
        CallAt(c, 0x002938F0, 0x00299977);
        c.esp = c.esp + 0x8u;
    }
    c.ecx = R32(c.esp + 0x18u);
    if (c.ecx == 0) goto loc_002999B1;
    c.eax = R32(0x93FCE0u);
    Push(c, c.eax);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x24u);
    Push(c, c.ecx);
    CallAt(c, 0x00297A60, 0x00299993);
    c.ecx = R32(c.esp + 0x24u);
    c.esp = c.esp + 0xCu;
    if (c.eax == c.ecx) goto loc_002999B1;
    Push(c, 0x837D40u);
loc_002999A3:
    Push(c, 0x0u);
    CallAt(c, 0x002938F0, 0x002999AA);
    c.ecx = R32(c.esp + 0x20u);
    c.esp = c.esp + 0x8u;
loc_002999B1:
    c.eax = R32(c.esp + 0x8u);
    c.edx = c.ebx;
    W32(c.edx, c.eax);
    c.eax = R32(c.esp + 0xCu);
    W32(c.edx + 0x4u, c.eax);
    c.eax = R32(c.esp + 0x10u);
    W32(c.edx + 0x8u, c.eax);
    c.eax = R32(c.esp + 0x14u);
    W32(c.edx + 0xCu, c.eax);
    W32(c.edx + 0x10u, c.ecx);
    c.ecx = R32(c.esp + 0x1Cu);
    c.edi = Pop(c);
    W32(c.edx + 0x14u, c.ecx);
    c.eax = c.ebx;
    c.esi = Pop(c);
    c.esp = c.esp + 0x30u;
    return Ret(c);
}

// FXCmd_Type8AtTag (002A5C40): an effects command of kind 8 at the entity's (eax) model tag (ecx, its index at
// +0x204) with the name, value and transform arguments; nothing without a model or tag (in: EAX, ECX)
void FXCmd_Type8AtTag(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x84u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x94u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.edi + 0x22Cu);
    if (c.eax != 0) {
        c.esi = c.ecx;
        CallAt(c, 0x0023AEA0, 0x002A5C63);
        ua = c.eax; ub = 0xFFFFFFFFu;
        W32(c.esp + 0xCu, c.eax);
        if (ua != ub) goto loc_002A5C78;
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebp = Pop(c);
    c.esp = c.esp + 0x84u;
    return Ret(c);
loc_002A5C78:
    Push(c, c.ebx);
    c.ebx = R32(0x95F5B4u);
    Push(c, 0xFFFFFFFFu);
    Push(c, c.edi);
    c.esi = c.ebx;
    CallAt(c, 0x002A5A40, 0x002A5C89);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x1u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);
    W32(c.eax + 0x1B4u, 0x8u);
    c.eax = R32(c.esp + 0x98u);
    Push(c, 0x7Fu);
    Push(c, c.eax);
    c.ecx = c.esp + 0x1Cu;
    Push(c, c.ecx);
    CallAt(c, 0x001EED80, 0x002A5CB4);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.esp + 0x9Fu, uint8_t(0x0u));
    W32(c.eax, R32(c.eax) | 0x100u);
    c.ecx = R32(c.eax + 0xCu);
    c.edx = R32(c.esp + 0xA8u);
    c.ecx = c.ecx & 0xFFFFFEFFu;
    W32(c.eax + 0xCu, c.ecx);
    c.edi = c.eax + 0xA8u;
    c.ecx = 0x20u;
    c.esi = c.esp + 0x20u;
    x86_rep_movs(c, kernel::g_base, 4);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x200u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFDFFu);
    W32(c.eax + 0x128u, c.edx);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x4u));
    c.edi = R32(c.ebx + 0x8D20u);
    c.eax = c.eax + 0x20Cu;
    c.edi = c.edi + 0x1C0u;
    c.ecx = 0xCu;
    c.esi = c.ebp;
    x86_rep_movs(c, kernel::g_base, 4);
    c.eax = R32(c.ebx + 0x8D20u);
    c.edi = R32(c.eax);
    c.ecx = R32(c.ebp + 0x20u);
    c.edi = c.edi | 0x8u;
    W32(c.eax, c.edi);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) | 0x8u);
    W32(c.eax + 0x1B8u, c.ecx);
    c.ecx = R32(c.esp + 0x1Cu);
    c.eax = R32(c.ebx + 0x8D20u);
    c.esp = c.esp + 0xCu;
    W32(c.eax + 0x204u, c.ecx);
    Push(c, 0x971908u);
    c.ecx = c.esp + 0x14u;
    CallAt(c, 0x0011D5E0, 0x002A5D67);
    c.ecx = R32(c.ebx + 0x8D20u);
    c.edx = c.esp + 0x10u;
    Push(c, c.edx);
    c.ecx = c.ecx + 0x1FCu;
    CallAt(c, 0x0011D600, 0x002A5D7D);
    c.ecx = c.esp + 0x10u;
    CallAt(c, 0x0011D640, 0x002A5D86);
    c.eax = R32(c.ebx + 0x8D20u);
    c.esi = c.ebx;
    W32(c.eax + 0x208u, 0xFFFFFFFFu);
    CallAt(c, 0x00298E90, 0x002A5D9D);
    c.ebx = Pop(c);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x84u;
    return Ret(c);
}

// FXCmd_Type7AtTransform (002A5FD0): an effects command of kind 7 with its name (+0x18) and transform
void FXCmd_Type7AtTransform(X86Context& c) {
    c.esp = c.esp - 0x84u;
    Push(c, c.ebx);
    c.ebx = R32(0x95F5B4u);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x94u);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0xFFFFFFFFu);
    Push(c, c.eax);
    c.esi = c.ebx;
    CallAt(c, 0x002A5A40, 0x002A5FF1);
    c.eax = R32(c.ebx + 0x8D20u);
    c.esi = R32(c.eax);
    c.ecx = R32(c.esp + 0x98u);
    c.esi = c.esi | 0x1u;
    W32(c.eax, c.esi);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);
    Push(c, 0x7Fu);
    Push(c, c.ecx);
    c.edx = c.esp + 0x1Cu;
    Push(c, c.edx);
    W32(c.eax + 0x1B4u, 0x7u);
    CallAt(c, 0x001EED80, 0x002A6020);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.esp + 0x9Fu, uint8_t(0x0u));
    W32(c.eax, R32(c.eax) | 0x80u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFF7Fu);
    c.edi = c.eax + 0x18u;
    c.esp = c.esp + 0xCu;
    c.ecx = 0x20u;
    c.esi = c.esp + 0x14u;
    x86_rep_movs(c, kernel::g_base, 4);
    Push(c, 0x971908u);
    c.ecx = c.esp + 0x14u;
    CallAt(c, 0x0011D5E0, 0x002A605A);
    c.ecx = R32(c.ebx + 0x8D20u);
    c.eax = c.esp + 0x10u;
    Push(c, c.eax);
    c.ecx = c.ecx + 0x1FCu;
    CallAt(c, 0x0011D600, 0x002A6070);
    c.ecx = c.esp + 0x10u;
    CallAt(c, 0x0011D640, 0x002A6079);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x4u));
    c.edi = R32(c.ebx + 0x8D20u);
    c.eax = c.eax + 0x20Cu;
    c.edi = c.edi + 0x1C0u;
    c.esi = c.ebp;
    c.ecx = 0xCu;
    x86_rep_movs(c, kernel::g_base, 4);
    c.eax = R32(c.ebx + 0x8D20u);
    c.edx = R32(c.eax);
    c.ebp = R32(c.ebp + 0x20u);
    c.edx = c.edx | 0x8u;
    W32(c.eax, c.edx);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) | 0x8u);
    W32(c.eax + 0x1B8u, c.ebp);
    c.ecx = R32(c.ebx + 0x8D20u);
    c.esi = c.ebx;
    W32(c.ecx + 0x208u, 0xFFFFFFFFu);
    CallAt(c, 0x00298E90, 0x002A60D1);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x84u;
    return Ret(c);
}

// FXCmd_Type6AtTransform (002A60E0): an effects command of kind 6 with its name (+0x18) and transform
void FXCmd_Type6AtTransform(X86Context& c) {
    c.esp = c.esp - 0x84u;
    Push(c, c.ebx);
    c.ebx = R32(0x95F5B4u);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x94u);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0xFFFFFFFFu);
    Push(c, c.eax);
    c.esi = c.ebx;
    CallAt(c, 0x002A5A40, 0x002A6101);
    c.eax = R32(c.ebx + 0x8D20u);
    c.esi = R32(c.eax);
    c.ecx = R32(c.esp + 0x98u);
    c.esi = c.esi | 0x1u;
    W32(c.eax, c.esi);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);
    Push(c, 0x7Fu);
    Push(c, c.ecx);
    c.edx = c.esp + 0x1Cu;
    Push(c, c.edx);
    W32(c.eax + 0x1B4u, 0x6u);
    CallAt(c, 0x001EED80, 0x002A6130);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.esp + 0x9Fu, uint8_t(0x0u));
    W32(c.eax, R32(c.eax) | 0x80u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFF7Fu);
    c.edi = c.eax + 0x18u;
    c.esp = c.esp + 0xCu;
    c.ecx = 0x20u;
    c.esi = c.esp + 0x14u;
    x86_rep_movs(c, kernel::g_base, 4);
    Push(c, 0x971908u);
    c.ecx = c.esp + 0x14u;
    CallAt(c, 0x0011D5E0, 0x002A616A);
    c.ecx = R32(c.ebx + 0x8D20u);
    c.eax = c.esp + 0x10u;
    Push(c, c.eax);
    c.ecx = c.ecx + 0x1FCu;
    CallAt(c, 0x0011D600, 0x002A6180);
    c.ecx = c.esp + 0x10u;
    CallAt(c, 0x0011D640, 0x002A6189);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x4u));
    c.edi = R32(c.ebx + 0x8D20u);
    c.eax = c.eax + 0x20Cu;
    c.edi = c.edi + 0x1C0u;
    c.esi = c.ebp;
    c.ecx = 0xCu;
    x86_rep_movs(c, kernel::g_base, 4);
    c.eax = R32(c.ebx + 0x8D20u);
    c.edx = R32(c.eax);
    c.ebp = R32(c.ebp + 0x20u);
    c.edx = c.edx | 0x8u;
    W32(c.eax, c.edx);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) | 0x8u);
    W32(c.eax + 0x1B8u, c.ebp);
    c.ecx = R32(c.ebx + 0x8D20u);
    c.esi = c.ebx;
    W32(c.ecx + 0x208u, 0xFFFFFFFFu);
    CallAt(c, 0x00298E90, 0x002A61E1);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x84u;
    return Ret(c);
}

// FXCmd_PlayWeaponSoundLoop (002A63D0): an effects command of kind 4 (a weapon sound) with its name, value and
// looped flag
void FXCmd_PlayWeaponSoundLoop(X86Context& c) {
    c.esp = c.esp - 0x84u;
    Push(c, c.ebx);
    c.ebx = R32(0x95F5B4u);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0xFFFFFFFFu);
    Push(c, c.eax);
    c.esi = c.ebx;
    CallAt(c, 0x002A5A40, 0x002A63E9);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x1u);
    c.edi = R32(c.eax + 0xCu);
    c.ecx = R32(c.esp + 0x94u);
    Push(c, 0x7Fu);
    Push(c, c.ecx);
    c.edx = c.esp + 0x18u;
    c.edi = c.edi & 0xFFFFFFFEu;
    W32(c.eax + 0xCu, c.edi);
    Push(c, c.edx);
    W32(c.eax + 0x1B4u, 0x4u);
    CallAt(c, 0x001EED80, 0x002A6419);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.esp + 0x9Bu, uint8_t(0x0u));
    W32(c.eax, R32(c.eax) | 0x80u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFF7Fu);
    c.edi = c.eax + 0x18u;
    c.ecx = 0x20u;
    c.esi = c.esp + 0x1Cu;
    x86_rep_movs(c, kernel::g_base, 4);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x200u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFDFFu);
    c.ecx = R32(c.esp + 0xA4u);
    c.esp = c.esp + 0xCu;
    W32(c.eax + 0x128u, c.ecx);
    Push(c, 0x971908u);
    c.ecx = c.esp + 0x10u;
    CallAt(c, 0x0011D5E0, 0x002A6473);
    c.ecx = R32(c.ebx + 0x8D20u);
    c.edx = c.esp + 0xCu;
    Push(c, c.edx);
    c.ecx = c.ecx + 0x1FCu;
    CallAt(c, 0x0011D600, 0x002A6489);
    c.ecx = c.esp + 0xCu;
    CallAt(c, 0x0011D640, 0x002A6492);
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x9Cu)));
    if ((c.eax & 0xFF) != 0) {
        c.eax = R32(c.ebx + 0x8D20u);
        c.eax = c.eax + 0x20Cu;
        W8(c.eax, uint8_t(uint32_t(R8(c.eax)) | 0x2u));
    }
    c.eax = R32(c.ebx + 0x8D20u);
    W16(c.eax + 0x20Eu, uint16_t(0xFFFFu));
    c.ecx = R32(c.ebx + 0x8D20u);
    c.esi = c.ebx;
    W32(c.ecx + 0x208u, 0x6u);
    CallAt(c, 0x00298E90, 0x002A64D1);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x84u;
    return Ret(c);
}

// FXCmd_PlayWeaponSoundAtBone (002A64E0): an effects command of kind 4 (a weapon sound) at an entity's bone (+0x20E;
// none when the entity's +0x248 is set) with its name and value
void FXCmd_PlayWeaponSoundAtBone(X86Context& c) {
    c.esp = c.esp - 0x84u;
    Push(c, c.ebx);
    c.ebx = R32(0x95F5B4u);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x90u);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0xFFFFFFFFu);
    Push(c, c.ebp);
    c.esi = c.ebx;
    CallAt(c, 0x002A5A40, 0x002A6501);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x1u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);
    W32(c.eax + 0x1B4u, 0x4u);
    c.eax = R32(c.esp + 0x9Cu);
    Push(c, 0x7Fu);
    Push(c, c.eax);
    c.ecx = c.esp + 0x1Cu;
    Push(c, c.ecx);
    CallAt(c, 0x001EED80, 0x002A652C);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.esp + 0x9Fu, uint8_t(0x0u));
    W32(c.eax, R32(c.eax) | 0x80u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFF7Fu);
    c.edi = c.eax + 0x18u;
    c.ecx = 0x20u;
    c.esi = c.esp + 0x20u;
    x86_rep_movs(c, kernel::g_base, 4);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x200u);
    c.ecx = R32(c.eax + 0xCu);
    c.edx = R32(c.esp + 0xACu);
    c.ecx = c.ecx & 0xFFFFFDFFu;
    c.esp = c.esp + 0xCu;
    W32(c.eax + 0xCu, c.ecx);
    Push(c, 0x971908u);
    c.ecx = c.esp + 0x14u;
    W32(c.eax + 0x128u, c.edx);
    CallAt(c, 0x0011D5E0, 0x002A658B);
    c.ecx = R32(c.ebx + 0x8D20u);
    c.eax = c.esp + 0x10u;
    Push(c, c.eax);
    c.ecx = c.ecx + 0x1FCu;
    CallAt(c, 0x0011D600, 0x002A65A1);
    c.ecx = c.esp + 0x10u;
    CallAt(c, 0x0011D640, 0x002A65AA);
    c.eax = R32(c.ebp + 0x248u);
    if (c.eax != 0) {
        c.ecx = R32(c.ebx + 0x8D20u);
        W16(c.ecx + 0x20Eu, uint16_t(0xFFFFu));
        goto loc_002A65DA;
    }
    c.edx = R32(c.ebx + 0x8D20u);
    SetLow16(c.eax, uint32_t(R16(c.esp + 0xA4u)));
    W16(c.edx + 0x20Eu, uint16_t((c.eax & 0xFFFF)));
loc_002A65DA:
    c.ecx = R32(c.ebx + 0x8D20u);
    c.esi = c.ebx;
    W32(c.ecx + 0x208u, 0x5u);
    CallAt(c, 0x00298E90, 0x002A65F1);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x84u;
    return Ret(c);
}

// FXCmd_PlayWeaponSoundAtBoneEx (002A6600): the same as FXCmd_PlayWeaponSoundAtBone with one more value
void FXCmd_PlayWeaponSoundAtBoneEx(X86Context& c) {
    c.esp = c.esp - 0x84u;
    Push(c, c.ebx);
    c.ebx = R32(0x95F5B4u);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x90u);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0xFFFFFFFFu);
    Push(c, c.ebp);
    c.esi = c.ebx;
    CallAt(c, 0x002A5A40, 0x002A6621);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x1u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);
    W32(c.eax + 0x1B4u, 0x4u);
    c.eax = R32(c.esp + 0x9Cu);
    Push(c, 0x7Fu);
    Push(c, c.eax);
    c.ecx = c.esp + 0x1Cu;
    Push(c, c.ecx);
    CallAt(c, 0x001EED80, 0x002A664C);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.esp + 0x9Fu, uint8_t(0x0u));
    W32(c.eax, R32(c.eax) | 0x80u);
    c.ecx = R32(c.eax + 0xCu);
    c.edx = R32(c.esp + 0xACu);
    c.ecx = c.ecx & 0xFFFFFF7Fu;
    W32(c.eax + 0xCu, c.ecx);
    c.edi = c.eax + 0x18u;
    c.ecx = 0x20u;
    c.esi = c.esp + 0x20u;
    x86_rep_movs(c, kernel::g_base, 4);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x200u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFDFFu);
    W32(c.eax + 0x128u, c.edx);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x800u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) | 0x800u);
    c.ecx = R32(c.esp + 0xB4u);
    c.esp = c.esp + 0xCu;
    W32(c.eax + 0xA0u, c.ecx);
    Push(c, 0x971908u);
    c.ecx = c.esp + 0x14u;
    CallAt(c, 0x0011D5E0, 0x002A66CB);
    c.ecx = R32(c.ebx + 0x8D20u);
    c.edx = c.esp + 0x10u;
    Push(c, c.edx);
    c.ecx = c.ecx + 0x1FCu;
    CallAt(c, 0x0011D600, 0x002A66E1);
    c.ecx = c.esp + 0x10u;
    CallAt(c, 0x0011D640, 0x002A66EA);
    c.eax = R32(c.ebp + 0x248u);
    if (c.eax != 0) {
        c.eax = R32(c.ebx + 0x8D20u);
        W16(c.eax + 0x20Eu, uint16_t(0xFFFFu));
        goto loc_002A671A;
    }
    c.ecx = R32(c.ebx + 0x8D20u);
    SetLow16(c.edx, uint32_t(R16(c.esp + 0xA4u)));
    W16(c.ecx + 0x20Eu, uint16_t((c.edx & 0xFFFF)));
loc_002A671A:
    c.eax = R32(c.ebx + 0x8D20u);
    c.esi = c.ebx;
    W32(c.eax + 0x208u, 0x4u);
    CallAt(c, 0x00298E90, 0x002A6731);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x84u;
    return Ret(c);
}

// FXCmd_PlaySoundAliasAtPoint (002A6740): an effects command of kind 3 (a sound alias, name at +0x134 and as the
// script string) for an entity at a point, looped or not; nothing without a name
void FXCmd_PlaySoundAliasAtPoint(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x84u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x90u);
    if (c.ebp == 0) {
        c.eax = 0u;
        c.ebp = Pop(c);
        c.esp = c.esp + 0x84u;
        return Ret(c);
    }
    c.eax = R32(c.esp + 0x8Cu);
    Push(c, c.ebx);
    c.ebx = R32(0x95F5B4u);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0xFFFFFFFFu);
    Push(c, c.eax);
    c.esi = c.ebx;
    CallAt(c, 0x002A5A40, 0x002A6776);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x1u);
    c.edx = R32(c.eax + 0xCu);
    Push(c, 0x7Fu);
    c.edx = c.edx & 0xFFFFFFFEu;
    c.ecx = c.esp + 0x18u;
    Push(c, c.ebp);
    W32(c.eax + 0xCu, c.edx);
    Push(c, c.ecx);
    W32(c.eax + 0x1B4u, 0x3u);
    CallAt(c, 0x001EED80, 0x002A679F);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.esp + 0x9Fu, uint8_t(0x0u));
    W32(c.eax, R32(c.eax) | 0x40u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFBFu);
    c.edi = c.eax + 0x134u;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xB0u)));
    c.esp = c.esp + 0xCu;
    ua = (c.eax & 0xFF);
    c.ecx = 0x20u;
    c.esi = c.esp + 0x14u;
    x86_rep_movs(c, kernel::g_base, 4);
    if (ua != 0) {
        c.eax = R32(c.ebx + 0x8D20u);
        c.eax = c.eax + 0x20Cu;
        W8(c.eax, uint8_t(uint32_t(R8(c.eax)) | 0x2u));
    }
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x1u));
    c.edx = R32(c.ebx + 0x8D20u);
    c.eax = c.eax + 0x20Cu;
    c.eax = R32(c.esp + 0xA0u);
    c.ecx = R32(c.eax);
    W32(c.edx + 0x1D0u, c.ecx);
    c.ecx = R32(c.eax + 0x4u);
    c.edx = R32(c.ebx + 0x8D20u);
    W32(c.edx + 0x1D4u, c.ecx);
    c.edx = R32(c.ebx + 0x8D20u);
    c.eax = R32(c.eax + 0x8u);
    Push(c, c.ebp);
    c.ecx = c.esp + 0x14u;
    W32(c.edx + 0x1D8u, c.eax);
    CallAt(c, 0x0011EB50, 0x002A6830);
    c.ecx = c.esp + 0x10u;
    Push(c, c.ecx);
    c.ecx = R32(c.ebx + 0x8D20u);
    c.ecx = c.ecx + 0x1FCu;
    CallAt(c, 0x0011D600, 0x002A6846);
    c.ecx = c.esp + 0x10u;
    CallAt(c, 0x0011D640, 0x002A684F);
    c.edx = R32(c.ebx + 0x8D20u);
    c.esi = c.ebx;
    W32(c.edx + 0x208u, 0xFFFFFFFFu);
    CallAt(c, 0x00298E90, 0x002A6866);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x84u;
    return Ret(c);
}

// FXCmd_PlaySoundAliasMode7 (002A6880): an effects command of kind 3 (a sound alias) for an entity with a value
// (mode 7); nothing without a name
void FXCmd_PlaySoundAliasMode7(X86Context& c) {
    c.esp = c.esp - 0x84u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x90u);
    if (c.ebp == 0) {
        c.eax = 0u;
        c.ebp = Pop(c);
        c.esp = c.esp + 0x84u;
        return Ret(c);
    }
    c.eax = R32(c.esp + 0x8Cu);
    Push(c, c.ebx);
    c.ebx = R32(0x95F5B4u);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0xFFFFFFFFu);
    Push(c, c.eax);
    c.esi = c.ebx;
    CallAt(c, 0x002A5A40, 0x002A68B6);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x1u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);
    Push(c, 0x7Fu);
    c.ecx = c.esp + 0x18u;
    Push(c, c.ebp);
    Push(c, c.ecx);
    W32(c.eax + 0x1B4u, 0x3u);
    CallAt(c, 0x001EED80, 0x002A68DA);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.esp + 0x9Fu, uint8_t(0x0u));
    W32(c.eax, R32(c.eax) | 0x40u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFBFu);
    c.edi = c.eax + 0x134u;
    c.ecx = 0x20u;
    c.esi = c.esp + 0x20u;
    x86_rep_movs(c, kernel::g_base, 4);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x2u));
    c.esp = c.esp + 0xCu;
    c.eax = c.eax + 0x20Cu;
    Push(c, c.ebp);
    c.ecx = c.esp + 0x14u;
    CallAt(c, 0x0011EB50, 0x002A691F);
    c.ecx = R32(c.ebx + 0x8D20u);
    c.edx = c.esp + 0x10u;
    Push(c, c.edx);
    c.ecx = c.ecx + 0x1FCu;
    CallAt(c, 0x0011D600, 0x002A6935);
    c.ecx = c.esp + 0x10u;
    CallAt(c, 0x0011D640, 0x002A693E);
    c.eax = R32(c.ebx + 0x8D20u);
    c.ecx = R32(c.esp + 0xA0u);
    W32(c.eax + 0x200u, c.ecx);
    c.edx = R32(c.ebx + 0x8D20u);
    W32(c.edx + 0x208u, 0x7u);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x8u));
    c.eax = c.eax + 0x20Cu;
    c.esi = c.ebx;
    CallAt(c, 0x00298E90, 0x002A697A);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x84u;
    return Ret(c);
}

// FXCmd_PlaySoundAlias (002A6990): an effects command of kind 3 (a sound alias) for the entity (ecx) with the looped
// flag, handle and flag 8
void FXCmd_PlaySoundAlias(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x84u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8Cu);
    if (c.ebp == 0) {
        c.eax = 0u;
        c.ebp = Pop(c);
        c.esp = c.esp + 0x84u;
        return Ret(c);
    }
    c.eax = R32(c.esp + 0x94u);
    Push(c, c.ebx);
    c.ebx = R32(0x95F5B4u);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, c.eax);
    Push(c, c.ecx);
    c.esi = c.ebx;
    CallAt(c, 0x002A5A40, 0x002A69C5);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x1u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);
    Push(c, 0x7Fu);
    c.edx = c.esp + 0x18u;
    Push(c, c.ebp);
    Push(c, c.edx);
    W32(c.eax + 0x1B4u, 0x3u);
    CallAt(c, 0x001EED80, 0x002A69E9);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.esp + 0x9Fu, uint8_t(0x0u));
    W32(c.eax, R32(c.eax) | 0x40u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFBFu);
    c.edi = c.eax + 0x134u;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xA8u)));
    c.esp = c.esp + 0xCu;
    ua = (c.eax & 0xFF);
    c.ecx = 0x20u;
    c.esi = c.esp + 0x14u;
    x86_rep_movs(c, kernel::g_base, 4);
    if (ua != 0) {
        c.eax = R32(c.ebx + 0x8D20u);
        c.eax = c.eax + 0x20Cu;
        W8(c.eax, uint8_t(uint32_t(R8(c.eax)) | 0x2u));
    }
    Push(c, c.ebp);
    c.ecx = c.esp + 0x14u;
    CallAt(c, 0x0011EB50, 0x002A6A35);
    c.ecx = R32(c.ebx + 0x8D20u);
    c.eax = c.esp + 0x10u;
    Push(c, c.eax);
    c.ecx = c.ecx + 0x1FCu;
    CallAt(c, 0x0011D600, 0x002A6A4B);
    c.ecx = c.esp + 0x10u;
    CallAt(c, 0x0011D640, 0x002A6A54);
    c.ecx = R32(c.ebx + 0x8D20u);
    W32(c.ecx + 0x208u, 0xFFFFFFFFu);
    c.eax = R32(c.ebx + 0x8D20u);
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0xA4u)));
    c.eax = c.eax + 0x20Cu;
    if ((c.ecx & 0xFF) != 0) {
        W8(c.eax, uint8_t(uint32_t(R8(c.eax)) | 0x8u));
        c.esi = c.ebx;
        CallAt(c, 0x00298E90, 0x002A6A84);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        c.ebp = Pop(c);
        c.esp = c.esp + 0x84u;
        return Ret(c);
    }
    W8(c.eax, uint8_t(uint32_t(R8(c.eax)) & 0xF7u));
    c.esi = c.ebx;
    CallAt(c, 0x00298E90, 0x002A6A99);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x84u;
    return Ret(c);
}

// FXCmd_Type0AtTransform (002A6C40): unless the entity's client (+0x23C) has +0x58C set: an effects command of kind
// 0 with its value and transform; else 0 (in: EAX)
void FXCmd_Type0AtTransform(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);
    c.ecx = R32(c.eax + 0x23Cu);
    ua = c.ecx;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x10u);
    if (ua == 0) goto loc_002A6C5F;
    c.edx = R32(c.ecx + 0x58Cu);
    if (c.edx == 0) goto loc_002A6C5F;
    c.eax = 0u;
    c.ebp = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
loc_002A6C5F:
    Push(c, c.ebx);
    c.ebx = R32(0x95F5B4u);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0xFFFFFFFFu);
    Push(c, c.eax);
    c.esi = c.ebx;
    CallAt(c, 0x002A5A40, 0x002A6C72);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x1u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);
    W32(c.eax + 0x1B4u, 0x0u);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x4u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFBu);
    c.ecx = R32(c.esp + 0x18u);
    W32(c.eax + 0xA4u, c.ecx);
    Push(c, 0x971908u);
    c.ecx = c.esp + 0x14u;
    CallAt(c, 0x0011D5E0, 0x002A6CAE);
    c.ecx = R32(c.ebx + 0x8D20u);
    c.edx = c.esp + 0x10u;
    Push(c, c.edx);
    c.ecx = c.ecx + 0x1FCu;
    CallAt(c, 0x0011D600, 0x002A6CC4);
    c.ecx = c.esp + 0x10u;
    CallAt(c, 0x0011D640, 0x002A6CCD);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x4u));
    c.edi = R32(c.ebx + 0x8D20u);
    c.eax = c.eax + 0x20Cu;
    c.edi = c.edi + 0x1C0u;
    c.ecx = 0xCu;
    c.esi = c.ebp;
    x86_rep_movs(c, kernel::g_base, 4);
    c.eax = R32(c.ebx + 0x8D20u);
    c.esi = R32(c.eax);
    c.ecx = R32(c.ebp + 0x20u);
    c.esi = c.esi | 0x8u;
    W32(c.eax, c.esi);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) | 0x8u);
    W32(c.eax + 0x1B8u, c.ecx);
    c.eax = R32(c.ebx + 0x8D20u);
    c.esi = c.ebx;
    W32(c.eax + 0x208u, 0x1u);
    CallAt(c, 0x00298E90, 0x002A6D25);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.ebp = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Com_BigFloat (002A97E0): a jump through the float byte order function (_BigFloat, 0x934A58)
void Com_BigFloat(X86Context& c) {
    return Jump(c, R32(0x934A58u));
}

// Netchan_Transmit (002B1480): a packet sent on a loopback channel (eax): its sequence (+0x24, then raised), qport 0
// on a client channel, the data copied into the other side's loopback (0x928590 + side * 0x93C: data, size +0x930,
// count +0x938); that loopback returned (in: EAX)
void Netchan_Transmit(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF8u;
    c.esp = c.esp - 0x94Cu;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = R32(c.ebp + 0x8u);
    ua = c.esi; ub = 0x800u;
    Push(c, c.edi);
    c.ebx = c.eax;
    if (int32_t(ua) > int32_t(ub)) {
        Push(c, c.esi);
        Push(c, 0x833C30u);
        Push(c, 0x1u);
        CallAt(c, 0x002938F0, 0x002B14A9);
        c.esp = c.esp + 0xCu;
    }
    if (int32_t(c.esi) >= int32_t(0x8CAu)) {
        Push(c, 0x833C0Cu);
        Push(c, 0x1u);
        CallAt(c, 0x002938F0, 0x002B14C0);
        c.esp = c.esp + 0x8u;
    }
    c.eax = 0u;
    W32(c.esp + 0x14u, c.eax);
    W32(c.esp + 0x18u, c.eax);
    W32(c.esp + 0x1Cu, c.eax);
    c.edx = c.eax;
    W32(c.esp + 0x24u, c.eax);
    c.ecx = 0x24Bu;
    c.edi = c.esp + 0x28u;
    x86_rep_stos(c, kernel::g_base, 4);
    { int32_t d = c.df ? -2 : 2; kernel::G<uint16_t>(c.edi) = (uint16_t)c.eax; c.edi += d; }
    c.eax = R32(c.ebx + 0x24u);
    W8(c.esp + c.edx * 1 + 0x28u, uint8_t((c.eax & 0xFF)));
    W8(c.esp + c.edx * 1 + 0x29u, uint8_t(((c.eax >> 8) & 0xFF)));
    c.edx = c.edx + 1u;
    c.edx = c.edx + 1u;
    W32(c.esp + 0xCu, c.eax);
    c.eax = c.eax >> 16u;
    W8(c.esp + c.edx * 1 + 0x28u, uint8_t((c.eax & 0xFF)));
    c.edx = c.edx + 1u;
    W8(c.esp + c.edx * 1 + 0x28u, uint8_t(((c.eax >> 8) & 0xFF)));
    c.edi = R32(c.ebx + 0x24u);
    c.ecx = R32(c.ebx);
    c.edx = c.edx + 1u;
    c.edi = c.edi + 1u;
    c.eax = 0u;
    ua = c.ecx; ub = c.eax;
    W32(c.ebx + 0x24u, c.edi);
    if (ua == ub) {
        W8(c.esp + c.edx * 1 + 0x28u, uint8_t((c.eax & 0xFF)));
        c.edx = c.edx + 1u;
        W8(c.esp + c.edx * 1 + 0x28u, uint8_t((c.eax & 0xFF)));
        c.edx = c.edx + 1u;
    }
    c.ecx = c.esi;
    c.esi = R32(c.ebp + 0xCu);
    c.eax = c.ecx;
    c.ecx = c.ecx >> 2u;
    c.edi = c.esp + c.edx * 1 + 0x28u;
    x86_rep_movs(c, kernel::g_base, 4);
    c.ecx = c.eax;
    c.ecx = c.ecx & 0x3u;
    x86_rep_movs(c, kernel::g_base, 1);
    c.eax = R32(c.ebx);
    c.ecx = R32(c.ebp + 0x8u);
    c.eax = c.eax ^ 0x1u;
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x93Cu));
    c.edx = c.edx + c.ecx;
    c.eax = c.eax + 0x928590u;
    W32(c.eax + 0x938u, R32(c.eax + 0x938u) + 1u);
    c.ecx = c.edx;
    c.ebx = c.ecx;
    c.ecx = c.ecx >> 2u;
    c.esi = c.esp + 0x28u;
    c.edi = c.eax;
    x86_rep_movs(c, kernel::g_base, 4);
    c.ecx = c.ebx;
    c.ecx = c.ecx & 0x3u;
    x86_rep_movs(c, kernel::g_base, 1);
    c.edi = Pop(c);
    c.esi = Pop(c);
    W32(c.eax + 0x930u, c.edx);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// Com_LoadMpExe_f (002CF920): the load_mp_exe command: the sound stopped, the movie stream closed (0x316320), the
// session state (0x8DD120..0x8DD12C, 0x8DCF1C) saved, the launch path formatted, the devices shut down (0xC9910),
// the launch loading screen drawn, the display kept (D3DDevice_PersistDisplay) and the multiplayer executable
// launched (0x1E6D5C)
void Com_LoadMpExe_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF8u;
    c.esp = c.esp - 0xC48u;
    Push(c, c.esi);
    c.esi = R32(0x95F4CCu);
    Push(c, c.edi);
    CallAt(c, 0x002C8BC0, 0x002CF939);
    Push(c, 0x0u);
    CallAt(c, 0x00316320, 0x002CF940);
    c.esp = c.esp + 0x4u;
    CallAt(c, 0x000C3700, 0x002CF948);
    c.edx = R32(0x95F6FCu);
    c.eax = R32(c.edx + 0x4u);
    ua = c.eax; ub = 0x2u;
    W32(0x8DD128u, c.eax);
    if (ua != ub) goto loc_002CF9C7;
    ua = R32(c.edx + 0x4470u); ub = 0x1u;
    c.eax = R32(c.edx + 0x44D0u);
    if (ua == ub) {
        c.eax = 0u;
    }
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0xFE8u));
    SetLow8(c.eax, uint32_t(R8(c.eax + c.edx * 1 + 0x6Cu)));
    SetLow8(c.eax, (c.eax & 0xFF) & 0x1u);
    W8(0x8DD1CDu, uint8_t((c.eax & 0xFF)));
    c.eax = 0u;
    c.ecx = 0x81u;
    c.edi = 0x8DCF1Cu;
    x86_rep_stos(c, kernel::g_base, 4);
    ua = R32(c.edx + 0x4u); ub = 0x2u;
    W32(c.esp + 0xCu, c.edx);
    if (ua != ub) goto loc_002CF9B2;
    Push(c, 0x8DCF1Cu);
    CallAt(c, 0x00379EC6, 0x002CF99F);
    CallAt(c, 0x00221450, 0x002CF9A4);
    ua = c.eax;
    c.edx = R32(0x95F6FCu);
    if (ua != 0) goto loc_002CF9B2;
    SetLow8(c.eax, 0x1u);
    goto loc_002CF9B4;
loc_002CF9B2:
    SetLow8(c.eax, 0u);
loc_002CF9B4:
    W8(0x8DD120u, uint8_t((c.eax & 0xFF)));
    c.ecx = R32(c.edx + 0x4470u);
    W32(0x8DD124u, c.ecx);
    goto loc_002CF9D7;
loc_002CF9C7:
    if (c.eax != 0) goto loc_002CF9D7;
    c.edx = R32(c.edx + 0x446Cu);
    W32(0x8DD12Cu, c.edx);
loc_002CF9D7:
    Push(c, 0x832F68u);
    Push(c, 0x82DDD4u);
    c.eax = c.esp + 0x18u;
    Push(c, 0x40u);
    c.ecx = 0xE9u;
    c.esi = 0x8DCE30u;
    c.edi = c.esp + 0x5Cu;
    Push(c, c.eax);
    x86_rep_movs(c, kernel::g_base, 4);
    CallAt(c, 0x001EEBFF, 0x002CF9FD);
    c.esp = c.esp + 0x10u;
    CallAt(c, 0x00064570, 0x002CFA05);
    CallAt(c, 0x000C9910, 0x002CFA0A);
    c.eax = 0xFFu;
    W32(0x95F63Cu, 0x0u);
    CallAt(c, 0x0032ED10, 0x002CFA1E);
    CallAt(c, 0x003E6720, 0x002CFA23);
    c.ecx = c.esp + 0x50u;
    Push(c, c.ecx);
    c.edx = c.esp + 0x14u;
    Push(c, c.edx);
    CallAt(c, 0x001E6D5C, 0x002CFA32);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// Com_Reboot_f (002CFA40): the reboot command: the saved profile values (0x8DCE44, 0x8DCE48) kept below 14, the
// session state saved, the launch path formatted, the devices shut down (0xC9910), the launch loading screen drawn,
// the display kept (D3DDevice_PersistDisplay) and the title launched again (0x1E6D5C) (in: EAX)
void Com_Reboot_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF8u;
    c.esp = c.esp - 0xC44u;
    SetLow8(c.eax, uint32_t(R8(0x95EE08u)));
    Push(c, c.ebx);
    Push(c, c.esi);
    ua = (c.eax & 0xFF);
    c.eax = R32(0x8DCE48u);
    Push(c, c.edi);
    c.ebx = 0x1u;
    if (ua == 0) {
        if (int32_t(c.eax) < int32_t(0xEu)) goto loc_002CFA8A;
        W8(0x95EE08u, uint8_t((c.ebx & 0xFF)));
        goto loc_002CFA74;
    }
    if (int32_t(c.eax) < int32_t(0xEu)) goto loc_002CFA8A;
loc_002CFA74:
    c.eax = 0xDu;
    W32(0x8DCE48u, c.eax);
    W8(0x8DCE54u, uint8_t((c.ebx & 0xFF)));
    W8(0x8DCE55u, uint8_t((c.ebx & 0xFF)));
loc_002CFA8A:
    c.ecx = R32(0x8DCE44u);
    if (int32_t(c.ecx) < int32_t(c.eax)) {
        c.ecx = c.eax;
        W32(0x8DCE44u, c.ecx);
    }
    if (int32_t(c.ecx) >= int32_t(0xEu)) {
        W32(0x8DCE44u, 0xDu);
    }
    c.esi = R32(0x95F6FCu);
    c.eax = R32(c.esi + 0x4u);
    ua = c.eax; ub = 0x2u;
    W32(0x8DD128u, c.eax);
    if (ua != ub) goto loc_002CFB1F;
    ua = R32(c.esi + 0x4470u); ub = c.ebx;
    c.eax = R32(c.esi + 0x44D0u);
    if (ua == ub) {
        c.eax = 0u;
    }
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0xFE8u));
    SetLow8(c.eax, uint32_t(R8(c.eax + c.esi * 1 + 0x6Cu)));
    SetLow8(c.eax, (c.eax & 0xFF) & (c.ebx & 0xFF));
    W8(0x8DD1CDu, uint8_t((c.eax & 0xFF)));
    c.eax = 0u;
    c.ecx = 0x81u;
    c.edi = 0x8DCF1Cu;
    x86_rep_stos(c, kernel::g_base, 4);
    if (R32(c.esi + 0x4u) != 0x2u) goto loc_002CFB0A;
    Push(c, 0x8DCF1Cu);
    CallAt(c, 0x00379EC6, 0x002CFAFD);
    CallAt(c, 0x00221450, 0x002CFB02);
    if (c.eax != 0) goto loc_002CFB0A;
    SetLow8(c.eax, (c.ebx & 0xFF));
    goto loc_002CFB0C;
loc_002CFB0A:
    SetLow8(c.eax, 0u);
loc_002CFB0C:
    W8(0x8DD120u, uint8_t((c.eax & 0xFF)));
    c.ecx = R32(c.esi + 0x4470u);
    W32(0x8DD124u, c.ecx);
    goto loc_002CFB2F;
loc_002CFB1F:
    if (c.eax != 0) goto loc_002CFB2F;
    c.edx = R32(c.esi + 0x446Cu);
    W32(0x8DD12Cu, c.edx);
loc_002CFB2F:
    SetLow8(c.eax, uint32_t(R8(0x95EE08u)));
    if ((c.eax & 0xFF) != 0) {
        W8(0x8DD1CCu, uint8_t((c.ebx & 0xFF)));
    }
    Push(c, 0x832F7Cu);
    Push(c, 0x82DDD4u);
    c.eax = c.esp + 0x18u;
    Push(c, 0x40u);
    c.ecx = 0xE9u;
    c.esi = 0x8DCE30u;
    c.edi = c.esp + 0x5Cu;
    Push(c, c.eax);
    x86_rep_movs(c, kernel::g_base, 4);
    CallAt(c, 0x001EEBFF, 0x002CFB64);
    c.esp = c.esp + 0x10u;
    CallAt(c, 0x00064570, 0x002CFB6C);
    CallAt(c, 0x000C9910, 0x002CFB71);
    c.eax = 0x96u;
    W32(0x95F63Cu, 0x0u);
    CallAt(c, 0x0032ED10, 0x002CFB85);
    CallAt(c, 0x003E6720, 0x002CFB8A);
    c.ecx = c.esp + 0x50u;
    Push(c, c.ecx);
    c.edx = c.esp + 0x14u;
    Push(c, c.edx);
    CallAt(c, 0x001E6D5C, 0x002CFB99);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00200055) { decomp::Actor_RecordSentientPosition_IndexDivide(ctx); }
DECOMP_FUNC(00200065) { decomp::Actor_RecordSentientPosition_IndexSign(ctx); }
DECOMP_FUNC(00200068) { decomp::Actor_RecordSentientPosition_StampTime(ctx); }
DECOMP_FUNC(0020007D) { decomp::Actor_RecordSentientPosition_CopyOrigin(ctx); }
DECOMP_FUNC(002000A8) { decomp::Actor_RecordSentientPosition_CopyState(ctx); }
DECOMP_FUNC(002000C7) { decomp::Actor_RecordSentientPosition_CopyOwnY(ctx); }
DECOMP_FUNC(002000D2) { decomp::Actor_RecordSentientPosition_ReadOwnZ(ctx); }
DECOMP_FUNC(002000DA) { decomp::Actor_RecordSentientPosition_StoreOwnZ(ctx); }
DECOMP_FUNC(00234BE0) { decomp::R_CallClearScene(ctx); }
DECOMP_FUNC(00234D90) { decomp::R_ClearAlpha(ctx); }
DECOMP_FUNC(00234EF0) { decomp::R_DrawBackBufferOverlay(ctx); }
DECOMP_FUNC(00275850) { decomp::CG_CallRendererExport1A(ctx); }
DECOMP_FUNC(00275860) { decomp::CG_CallSetFarCullDist(ctx); }
DECOMP_FUNC(00277CA0) { decomp::CG_DrawFrontBufferBlend(ctx); }
DECOMP_FUNC(0028A626) { decomp::CG_EntityPreEvent_FireWeaponTags01(ctx); }
DECOMP_FUNC(0028A647) { decomp::CG_EntityPreEvent_FireWeaponTags23(ctx); }
DECOMP_FUNC(0028A668) { decomp::CG_EntityPreEvent_FireWeaponTag0(ctx); }
DECOMP_FUNC(0028A67D) { decomp::CG_EntityPreEvent_WeaponSound(ctx); }
DECOMP_FUNC(0028A69F) { decomp::CG_EntityPreEvent_FireEmpty(ctx); }
DECOMP_FUNC(0028A6DA) { decomp::CG_EntityPreEvent_BulletImpact(ctx); }
DECOMP_FUNC(0028EAA0) { decomp::Stream_AddZoneRawFile(ctx); }
DECOMP_FUNC(00291850) { decomp::Stream_RetireRequest(ctx); }
DECOMP_FUNC(00291FD0) { decomp::StreamRequest_Init(ctx); }
DECOMP_FUNC(00292220) { decomp::Stream_IsChunkReady(ctx); }
DECOMP_FUNC(00293850) { decomp::Sys_ForceCrash(ctx); }
DECOMP_FUNC(00293EF8) { decomp::BoxOnPlaneSide_Signbits0(ctx); }
DECOMP_FUNC(00293F2B) { decomp::BoxOnPlaneSide_Signbits1(ctx); }
DECOMP_FUNC(00293F5E) { decomp::BoxOnPlaneSide_Signbits2(ctx); }
DECOMP_FUNC(00293F91) { decomp::BoxOnPlaneSide_Signbits3(ctx); }
DECOMP_FUNC(00293FC4) { decomp::BoxOnPlaneSide_Signbits4(ctx); }
DECOMP_FUNC(00293FF7) { decomp::BoxOnPlaneSide_Signbits5(ctx); }
DECOMP_FUNC(00294027) { decomp::BoxOnPlaneSide_Signbits6(ctx); }
DECOMP_FUNC(00294057) { decomp::BoxOnPlaneSide_Signbits7(ctx); }
DECOMP_FUNC(002982D0) { decomp::SCR_InitLoadingSpinner(ctx); }
DECOMP_FUNC(00299890) { decomp::Com_GetRealEvent(ctx); }
DECOMP_FUNC(002A5C40) { decomp::FXCmd_Type8AtTag(ctx); }
DECOMP_FUNC(002A5FD0) { decomp::FXCmd_Type7AtTransform(ctx); }
DECOMP_FUNC(002A60E0) { decomp::FXCmd_Type6AtTransform(ctx); }
DECOMP_FUNC(002A63D0) { decomp::FXCmd_PlayWeaponSoundLoop(ctx); }
DECOMP_FUNC(002A64E0) { decomp::FXCmd_PlayWeaponSoundAtBone(ctx); }
DECOMP_FUNC(002A6600) { decomp::FXCmd_PlayWeaponSoundAtBoneEx(ctx); }
DECOMP_FUNC(002A6740) { decomp::FXCmd_PlaySoundAliasAtPoint(ctx); }
DECOMP_FUNC(002A6880) { decomp::FXCmd_PlaySoundAliasMode7(ctx); }
DECOMP_FUNC(002A6990) { decomp::FXCmd_PlaySoundAlias(ctx); }
DECOMP_FUNC(002A6C40) { decomp::FXCmd_Type0AtTransform(ctx); }
DECOMP_FUNC(002A97E0) { decomp::Com_BigFloat(ctx); }
DECOMP_FUNC(002B1480) { decomp::Netchan_Transmit(ctx); }
DECOMP_FUNC(002CF920) { decomp::Com_LoadMpExe_f(ctx); }
DECOMP_FUNC(002CFA40) { decomp::Com_Reboot_f(ctx); }
