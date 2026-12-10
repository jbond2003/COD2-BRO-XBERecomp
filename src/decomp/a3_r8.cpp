// Small renderer, physics, game and client game helpers in 0x220000-0x29FFFF (batch r8),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r8.h, autotest.py) and in play where reached.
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

// R_ResetRenderStates (00224970): the device's vertex and pixel shaders unset, the cached shader constants
// (0x903C08.., 0x903C88..) cleared, the textures reset (0x6A6C0); when signed in and online the session's presence
// sent (0xD35A4); the screen size constant (0x903C70, 0x903C74) set in shader constant 0, the constant mode set to
// 0x11, the render states set up again (nglInitRenderStates) and 0x76470 run
void R_ResetRenderStates(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x1Cu;
    Push(c, c.ebx);
    c.ebx = 0u;
    Push(c, c.ebx);
    CallAt(c, 0x003E72B0, 0x00224982);
    Push(c, c.ebx);
    CallAt(c, 0x003E7820, 0x00224988);
    Push(c, c.ebx);
    Push(c, c.ebx);
    Push(c, c.ebx);
    W32(0x903C08u, c.ebx);
    W32(0x903C0Cu, c.ebx);
    W32(0x903C10u, c.ebx);
    W32(0x903C88u, c.ebx);
    W32(0x903C8Cu, c.ebx);
    W32(0x903C90u, c.ebx);
    CallAt(c, 0x003E7620, 0x002249B4);
    CallAt(c, 0x0006A6C0, 0x002249B9);
    c.eax = R32(0x95F6FCu);
    if (c.eax == c.ebx) goto loc_002249E8;
    if (uint32_t(R8(0x95F538u)) != (c.ebx & 0xFF)) goto loc_002249E8;
    if ((uint32_t(R8(c.eax + 0x442Cu)) & 0x1u) == 0) goto loc_002249E8;
    if (uint32_t(R8(c.eax + 0x44CBu)) == (c.ebx & 0xFF)) goto loc_002249E8;
    c.ecx = R32(c.eax + 0x28u);
    c.edx = R32(c.eax + 0x14u);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x000D35A4, 0x002249E8);
loc_002249E8:
    LoadSS(c, 0, R32(0x903C74u));
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x903C70u));
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    c.edx = c.esp + 0x10u;
    c.ecx = 0u;
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    CallAt(c, 0x003E7440, 0x00224A28);
    Push(c, 0x11u);
    CallAt(c, 0x003E7050, 0x00224A2F);
    c.ecx = 0x902F08u;
    CallAt(c, 0x00075ED0, 0x00224A39);
    Push(c, c.ebx);
    CallAt(c, 0x00076470, 0x00224A3F);
    c.esp = c.esp + 0x4u;
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// Phys_TransformBodyPoints (00226420): the four floats at eax and the transforms of body ecx (64-byte records at
// 0x988D30 and 0x988FB0) and the argument's +0x564 passed to 0xBBB90, its two 16-byte results stored at the second
// and third arguments (ret 0xC) (in: EAX, ECX)
void Phys_TransformBodyPoints(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x30u;
    c.edx = R32(c.eax);
    W32(c.esp, c.edx);
    c.edx = R32(c.eax + 0x4u);
    W32(c.esp + 0x4u, c.edx);
    c.edx = R32(c.eax + 0x8u);
    c.eax = R32(c.eax + 0xCu);
    W32(c.esp + 0xCu, c.eax);
    LoadSS(c, 0, R32(c.esp + 0xCu));
    W32(c.esp + 0x8u, c.edx);
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[1] = kernel::G<X86Xmm>(ea); }
    c.edx = c.esp;
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }
    c.eax = c.edx;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    c.edx = c.esp + 0x20u;
    Push(c, c.edx);
    c.edx = R32(c.ebp + 0x8u);
    c.eax = c.esp + 0x14u;
    Push(c, c.eax);
    c.eax = R32(c.edx + 0x564u);
    Push(c, c.eax);
    c.ecx = c.ecx << 6u;
    c.edx = c.esp + 0xCu;
    Push(c, c.edx);
    c.eax = c.ecx + 0x988D30u;
    Push(c, c.eax);
    c.ecx = c.ecx + 0x988FB0u;
    Push(c, c.ecx);
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    CallAt(c, 0x000BBB90, 0x00226492);
    LoadSS(c, 0, R32(c.esp + 0x24u));
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); c.xmm[1] = kernel::G<X86Xmm>(ea); }
    c.ecx = R32(c.ebp + 0xCu);
    c.edx = c.esp + 0x18u;
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); c.xmm[1] = kernel::G<X86Xmm>(ea); }
    W32(c.esp + 0x24u, c.xmm[0].u[0]);
    c.eax = c.edx;
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    LoadSS(c, 0, R32(c.esp + 0x24u));
    c.ecx = R32(c.ebp + 0x10u);
    c.edx = c.esp + 0x18u;
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }
    c.eax = c.edx;
    W32(c.esp + 0x24u, c.xmm[0].u[0]);
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    c.esp = c.esp + 0x18u;
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c, 0xC);
}

// Phys_InitSystem (00234450): the physics system started: x87 and SSE set to round and flush (controlfp, mxcsr
// 0x6000), its parameters set (0xB4000, 0xB4190 with 90, 5, 150, 96, 54 and 300; 0xB4070, 0xB40D0, 0xB4130), its
// callbacks registered (0xB4160, 0xB2FF0) and 0x225370 added to the list at 0x988780 (32 at most)
void Phys_InitSystem(X86Context& c) {
    c.esp = c.esp - 0x3Cu;
    Push(c, 0x300u);
    Push(c, 0x300u);
    CallAt(c, 0x001F0A40, 0x00234462);
    Push(c, 0x30000u);
    Push(c, 0x20000u);
    CallAt(c, 0x001F0A40, 0x00234471);
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<uint32_t>(ea) = c.mxcsr; }
    c.eax = R32(c.esp + 0x10u);
    c.eax = c.eax | 0x6000u;
    W32(c.esp + 0x10u, c.eax);
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x86_set_mxcsr(c, kernel::G<uint32_t>(ea)); }
    c.esp = c.esp + 0x10u;
    c.ecx = c.esp + 0xCu;
    CallAt(c, 0x000B4000, 0x00234494);
    c.ecx = 0x1u;
    W32(c.esp + 0x1Cu, c.ecx);
    c.eax = 0u;
    W32(c.esp + 0x24u, c.ecx);
    c.edx = 0x5u;
    c.ecx = c.esp + 0xCu;
    Push(c, c.ecx);
    W32(c.esp + 0x10u, 0x5Au);
    W32(c.esp + 0x14u, c.edx);
    W32(c.esp + 0x18u, 0x96u);
    W32(c.esp + 0x1Cu, 0x60u);
    W32(c.esp + 0x30u, 0x36u);
    W32(c.esp + 0x38u, c.eax);
    W32(c.esp + 0x24u, c.eax);
    W32(c.esp + 0x34u, c.eax);
    W32(c.esp + 0x2Cu, c.edx);
    W32(c.esp + 0x3Cu, 0x12Cu);
    CallAt(c, 0x000B4190, 0x002344EE);
    Push(c, 0x4138F5C3u);
    Push(c, 0x4u);
    Push(c, 0x4u);
    CallAt(c, 0x000B4070, 0x002344FC);
    Push(c, 0x43908000u);
    Push(c, 0x8u);
    Push(c, 0x4u);
    CallAt(c, 0x000B40D0, 0x0023450A);
    Push(c, 0x430D9C29u);
    CallAt(c, 0x000B4130, 0x00234514);
    Push(c, 0x233C30u);
    CallAt(c, 0x000B4160, 0x0023451E);
    c.edx = c.esp + 0x28u;
    Push(c, c.edx);
    W32(c.esp + 0x2Cu, 0x230E40u);
    W32(c.esp + 0x30u, 0x22CEC0u);
    CallAt(c, 0x000B2FF0, 0x00234538);
    c.eax = R32(0x988780u);
    c.esp = c.esp + 0x28u;
    if (int32_t(c.eax) < int32_t(0x20u)) {
        W32(c.eax * 4 + 0x988784u, 0x225370u);
        W32(0x988780u, R32(0x988780u) + 1u);
    }
    c.esp = c.esp + 0x3Cu;
    return Ret(c);
}

// RE_BeginFrame (0023BD90): once the renderer is registered (0x95E390): the frame count (0x95E398) raised, a new
// frame begun (0x64690), the shader clock advanced (0x45640 by 0x8DDAA0), the fog colour read and the screen cleared
// to it (nglSetClearColor), and the viewport set to the whole 640x480 screen (0x61B70)
void RE_BeginFrame(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x20u;
    c.eax = R32(0x95E390u);
    if (c.eax != 0) {
        LoadSS(c, 1, R32(0x95E424u));
        c.edx = R32(0x95E398u);
        LoadSS(c, 0, R32(0x95E41Cu));
        W32(c.esp + 0x8u, c.xmm[1].u[0]);
        LoadSS(c, 1, R32(0x95E420u));
        c.edx = c.edx + 1u;
        W32(c.esp + 0xCu, c.xmm[0].u[0]);
        W32(c.esp + 0x4u, c.xmm[1].u[0]);
        W32(c.esp, c.xmm[0].u[0]);
        { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }
        W32(0x95E398u, c.edx);
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
        CallAt(c, 0x00064690, 0x0023BDF0);
        c.eax = R32(0x8DDAA0u);
        Push(c, c.eax);
        c.ecx = c.esp + 0x14u;
        Push(c, c.ecx);
        CallAt(c, 0x00045640, 0x0023BE00);
        Push(c, 0x3u);
        CallAt(c, 0x0005E430, 0x0023BE07);
        c.edx = c.esp + 0xCu;
        Push(c, c.edx);
        CallAt(c, 0x000456F0, 0x0023BE11);
        c.eax = R32(c.esp + 0x18u);
        c.ecx = R32(c.esp + 0x14u);
        c.edx = R32(c.esp + 0x10u);
        Push(c, 0x0u);
        Push(c, c.eax);
        Push(c, c.ecx);
        Push(c, c.edx);
        CallAt(c, 0x0005EAA0, 0x0023BE27);
        Push(c, 0x3F800000u);
        CallAt(c, 0x0005E450, 0x0023BE31);
        CallAt(c, 0x00064650, 0x0023BE36);
        c.xmm[0].f[0] = float(int32_t(c.eax));
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);
        c.esp = c.esp + 0x20u;
        W32(c.esp, c.xmm[0].u[0]);
        CallAt(c, 0x00064640, 0x0023BE4F);
        Push(c, c.ecx);
        c.xmm[0].f[0] = float(int32_t(c.eax));
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);
        W32(c.esp, c.xmm[0].u[0]);
        Push(c, 0x0u);
        Push(c, 0x0u);
        CallAt(c, 0x00061B70, 0x0023BE6A);
        c.esp = c.esp + 0x10u;
    }
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// Phys_ApplyFriction (0024AF10): a velocity (ecx) slowed by the argument times 300 over its length (to zero when
// that is the whole length or the velocity is zero) and added to the position edx (in: ECX, EDX)
void Phys_ApplyFriction(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ecx);
    LoadSS(c, 2, R32(c.ecx + 0x4u));
    LoadSS(c, 1, R32(c.ecx + 0x8u));
    LoadSS(c, 0, R32(c.ecx));
    c.xmm[3] = c.xmm[2];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[1] = X86Xmm{};
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp, c.xmm[0].u[0]);
    if (EvenParity(ua & ub)) {
        x87_push(c, double(F(c.esp + 0x8u)));
        { uint32_t ea = (uint32_t)(0x83ED04u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
        x87_push(c, double(F(c.esp)));
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }
        { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d / s)); x87_pop(c); }
        { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }
        FstpF(c, c.esp);
        x87_push(c, double(F(0x83EAFCu)));
        x87_push(c, double(F(c.esp)));
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);
        { ST(c, 0) = ST(c, 0); x87_pop(c); }
        if (da > db) {
            LoadSS(c, 1, R32(c.ecx));
            LoadSS(c, 0, R32(c.esp));
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
            c.xmm[2] = c.xmm[0];
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x8u);
            c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.ecx + 0x4u);
            W32(c.ecx + 0x8u, c.xmm[0].u[0]);
            W32(c.ecx + 0x4u, c.xmm[2].u[0]);
            W32(c.ecx, c.xmm[1].u[0]);
            LoadSS(c, 0, R32(c.edx));
            c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
            W32(c.edx, c.xmm[0].u[0]);
            LoadSS(c, 0, R32(c.edx + 0x4u));
            c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x4u);
            W32(c.edx + 0x4u, c.xmm[0].u[0]);
            LoadSS(c, 0, R32(c.edx + 0x8u));
            c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x8u);
            W32(c.edx + 0x8u, c.xmm[0].u[0]);
            c.ecx = Pop(c);
            return Ret(c);
        }
        W32(c.ecx + 0x8u, c.xmm[1].u[0]);
        W32(c.ecx + 0x4u, c.xmm[1].u[0]);
        W32(c.ecx, c.xmm[1].u[0]);
    }
    c.ecx = Pop(c);
    return Ret(c);
}

// G_ThinkRandomInterval (0024C5E0): an entity's (the argument) time stamp (+0x384) moved to the level time once that
// passes it plus +0x38C, 500 and a random 0..999 ms; with bit 2 of +0x2A0 set its origin is put through +0x2E0 and
// back
void G_ThinkRandomInterval(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.xmm[0].f[0] = float(int32_t(R32(0x98540Cu)));
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x8u);
    ua = uint32_t(R8(c.esi + 0x2A0u)); ub = 0x4u;
    W32(c.esp + 0x8u, c.xmm[0].u[0]);
    if ((ua & ub) != 0) {
        CallAt(c, 0x001EFCC0, 0x0024C605);
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;
        c.ecx = 0x3E8u;
        { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x24C60B, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x24C60B, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x24C60B, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }
        LoadSS(c, 1, R32(c.esp + 0x8u));
        c.xmm[0].f[0] = float(int32_t(c.edx));
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x38Cu);
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x384u);
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBECu);
        if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0024C6E2;
        c.xmm[0].f[0] = float(int32_t(R32(0x98540Cu)));
        W32(c.esi + 0x384u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esi + 0x140u));
        LoadSS(c, 1, R32(c.esi + 0x144u));
        LoadSS(c, 2, R32(c.esi + 0x148u));
        c.edx = R32(c.esi + 0x2E0u);
        W32(c.esi + 0x140u, c.edx);
        c.eax = R32(c.esi + 0x2E4u);
        W32(c.esi + 0x144u, c.eax);
        c.ecx = R32(c.esi + 0x2E8u);
        W32(c.esi + 0x148u, c.ecx);
        W32(c.esi + 0x140u, c.xmm[0].u[0]);
        W32(c.esi + 0x144u, c.xmm[1].u[0]);
        W32(c.esi + 0x148u, c.xmm[2].u[0]);
        c.esi = Pop(c);
        return Ret(c);
    }
    CallAt(c, 0x001EFCC0, 0x0024C6A3);
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;
    c.ecx = 0x3E8u;
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x24C6A9, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x24C6A9, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x24C6A9, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }
    LoadSS(c, 1, R32(c.esp + 0x8u));
    c.xmm[0].f[0] = float(int32_t(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x38Cu);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x384u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBECu);
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0024C6E2;
    c.xmm[0].f[0] = float(int32_t(R32(0x98540Cu)));
    W32(c.esi + 0x384u, c.xmm[0].u[0]);
loc_0024C6E2:
    c.esi = Pop(c);
    return Ret(c);
}

// Player_PushAwayFromEntity (0024D3C0): a player (edi) touching an entity (edx) with contents bits 0xC000, not in a
// blocking move state (+0xC0 bits 0x6000) and not riding (+0x3CC): within 30 units (squared 900) and 1 s of +0x620
// (or past 0.5 s of +0x624), its velocity (+0x10, +0x14 of the client) set to push it away by (30 - the distance)
// times 0x8DDAA0; 1 when pushed (in: EDX, EDI)
void Player_PushAwayFromEntity(X86Context& c) {
    float fa = 0, fb = 0;
    c.eax = R32(c.edx + 0x134u);
    c.esp = c.esp - 0xCu;
    if ((((c.eax >> 8) & 0xFF) & 0xC0u) == 0) goto loc_0024D4BB;
    c.eax = R32(c.edi + 0x23Cu);
    c.ecx = R32(c.eax + 0xC0u);
    if ((((c.ecx >> 8) & 0xFF) & 0x60u) != 0) goto loc_0024D4BB;
    c.ecx = R32(c.edi + 0x3CCu);
    if (c.ecx != 0) goto loc_0024D4BB;
    c.ecx = R32(0x98540Cu);
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x624u);
    c.esi = c.esi + 0x1F4u;
    if (int32_t(c.ecx) < int32_t(c.esi)) {
        c.eax = R32(c.eax + 0x620u);
        c.eax = c.eax + 0x3E8u;
        if (int32_t(c.ecx) >= int32_t(c.eax)) goto loc_0024D4B1;
    }
    LoadSS(c, 0, R32(c.edi + 0x140u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edx + 0x140u);
    LoadSS(c, 1, R32(c.edi + 0x144u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edx + 0x144u);
    W32(c.esp + 0xCu, c.xmm[1].u[0]);
    c.xmm[2] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[1].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];
    fa = c.xmm[1].f[0]; fb = F(0x83EE3Cu);
    W32(c.esp + 0x8u, c.xmm[0].u[0]);
    W32(c.esp + 0x4u, c.xmm[1].u[0]);
    if (fa >= fb) {
        c.eax = 0u;
        c.esi = Pop(c);
        c.esp = c.esp + 0xCu;
        return Ret(c);
    }
    x87_push(c, double(F(c.esp + 0x4u)));
    c.esi = c.esp + 0x8u;
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }
    { uint32_t ea = (uint32_t)(0x83EE38u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }
    { uint32_t ea = (uint32_t)(0x8DDAA0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    FstpF(c, c.esp + 0x4u);
    CallAt(c, 0x00297700, 0x0024D48F);
    x87_push(c, double(F(c.esp + 0x4u)));
    c.ecx = R32(c.edi + 0x23Cu);
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    FstpF(c, c.ecx + 0x10u);
    c.edx = R32(c.edi + 0x23Cu);
    x87_push(c, double(F(c.esp + 0x4u)));
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    FstpF(c, c.edx + 0x14u);
loc_0024D4B1:
    c.eax = 0x1u;
    c.esi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
loc_0024D4BB:
    c.eax = 0u;
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// SP_func_rotating (0025AEC0): a rotating mover spawned (Q3's SP_func_rotating): its speed (+0x2FC, 100 when 0) on
// the axis its spawn flags pick (4 roll +0x58, 8 pitch +0x50, else yaw +0x54), the move type 2, its brush model set
// (SV_SetBrushModel) and mover made (0x2583F0), its position kept, and linked (SV_LinkEntity), or with flag 2 made
// not solid and unlinked
void SP_func_rotating(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x8u);
    LoadSS(c, 0, R32(c.esi + 0x2FCu));
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        LoadSS(c, 0, R32(0x83EB90u));
        W32(c.esi + 0x2FCu, c.xmm[0].u[0]);
    }
    c.eax = R32(c.esi + 0x2A0u);
    ua = (c.eax & 0xFF); ub = 0x1u;
    W32(c.esi + 0x38u, 0x2u);
    if ((ua & ub) == 0) goto loc_0025AF22;
    if (((c.eax & 0xFF) & 0x4u) != 0) {
        c.eax = R32(c.esi + 0x2FCu);
        W32(c.esi + 0x58u, c.eax);
        goto loc_0025AF22;
    }
    if (((c.eax & 0xFF) & 0x8u) != 0) {
        c.ecx = R32(c.esi + 0x2FCu);
        W32(c.esi + 0x50u, c.ecx);
        goto loc_0025AF22;
    }
    c.edx = R32(c.esi + 0x2FCu);
    W32(c.esi + 0x54u, c.edx);
loc_0025AF22:
    c.eax = R32(c.esi + 0x358u);
    if (c.eax == 0) {
        W32(c.esi + 0x358u, 0x2u);
    }
    c.eax = c.esi;
    CallAt(c, 0x002D87A0, 0x0025AF3D);
    CallAt(c, 0x002583F0, 0x0025AF42);
    c.eax = R32(c.esi + 0x140u);
    W32(c.esi + 0x20u, c.eax);
    c.ecx = R32(c.esi + 0x144u);
    ua = uint32_t(R8(c.esi + 0x2A0u)); ub = 0x2u;
    W32(c.esi + 0x24u, c.ecx);
    c.edx = R32(c.esi + 0x148u);
    W32(c.esi + 0x28u, c.edx);
    if ((ua & ub) != 0) {
        W32(c.esi + 0x2A4u, R32(c.esi + 0x2A4u) | 0x10u);
        c.eax = c.esi + 0xD0u;
        W32(c.eax, 0x0u);
        c.esi = Pop(c);
        return Jump(c, 0x002AACB0);
    }
    Push(c, c.edi);
    c.edi = c.esi;
    CallAt(c, 0x002D7FE0, 0x0025AF87);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// CG_LerpEntityAngles (00279800): an entity's (eax) angles from +0x44 to +0x50 taken the short way round and
// interpolated by the frame fraction (0x972530) into +0x70 (in: EAX)
void CG_LerpEntityAngles(X86Context& c) {
    float fa = 0, fb = 0;
    LoadSS(c, 0, R32(c.eax + 0x50u));
    LoadSS(c, 1, R32(c.eax + 0x44u));
    LoadSS(c, 3, R32(0x83EB60u));
    LoadSS(c, 2, R32(0x972530u));
    c.xmm[4] = c.xmm[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];
    fa = c.xmm[4].f[0]; fb = c.xmm[3].f[0];
    LoadSS(c, 4, R32(0x83EBCCu));
    if (fa > fb) {
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];
    }
    LoadSS(c, 5, R32(0x83EBD0u));
    c.xmm[6] = c.xmm[0];
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];
    if (c.xmm[5].f[0] > c.xmm[6].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.eax + 0x70u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x54u));
    LoadSS(c, 1, R32(c.eax + 0x48u));
    c.xmm[6] = c.xmm[0];
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];
    if (c.xmm[6].f[0] > c.xmm[3].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];
    }
    c.xmm[6] = c.xmm[0];
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];
    if (c.xmm[5].f[0] > c.xmm[6].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.eax + 0x74u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x58u));
    LoadSS(c, 1, R32(c.eax + 0x4Cu));
    c.xmm[6] = c.xmm[0];
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];
    if (c.xmm[6].f[0] > c.xmm[3].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];
    }
    c.xmm[3] = c.xmm[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];
    if (c.xmm[5].f[0] > c.xmm[3].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.eax + 0x78u, c.xmm[0].u[0]);
    return Ret(c);
}

// QuatMultiply (002942F0): the quaternion product of eax and ecx stored at edx (in: EAX, ECX, EDX)
void QuatMultiply(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0xCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0xCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x4u);
    LoadSS(c, 1, R32(c.eax));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax);
    LoadSS(c, 1, R32(c.eax + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0xCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0xCu);
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    W32(c.edx + 0xCu, c.xmm[0].u[0]);
    return Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00224970) { decomp::R_ResetRenderStates(ctx); }
DECOMP_FUNC(00226420) { decomp::Phys_TransformBodyPoints(ctx); }
DECOMP_FUNC(00234450) { decomp::Phys_InitSystem(ctx); }
DECOMP_FUNC(0023BD90) { decomp::RE_BeginFrame(ctx); }
DECOMP_FUNC(0024AF10) { decomp::Phys_ApplyFriction(ctx); }
DECOMP_FUNC(0024C5E0) { decomp::G_ThinkRandomInterval(ctx); }
DECOMP_FUNC(0024D3C0) { decomp::Player_PushAwayFromEntity(ctx); }
DECOMP_FUNC(0025AEC0) { decomp::SP_func_rotating(ctx); }
DECOMP_FUNC(00279800) { decomp::CG_LerpEntityAngles(ctx); }
DECOMP_FUNC(002942F0) { decomp::QuatMultiply(ctx); }
