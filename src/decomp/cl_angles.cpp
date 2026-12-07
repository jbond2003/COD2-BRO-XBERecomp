// The view angles moved by the pad's or keys' look buttons each frame (CL_AdjustAngles).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (xmm and x87 included): a load clears a register's upper lanes, the scalar
// arithmetic and cvtsi2ss keep them, as the game's instructions do.
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {
namespace {

constexpr uint32_t kKeyState = 0x002ABED0;  // CL_KeyState(eax button): xmm0
constexpr uint32_t kCrtPow = 0x001F1A6C;    // the C library's pow on the x87 stack (st1 ** st0... as the game calls it)
constexpr uint32_t kLook = 0x0098B800;      // the look speeds (pitch, yaw, roll) eased towards the targets
constexpr uint32_t kViewAngles = 0x00961798;  // cl.viewangles (pitch, yaw)
constexpr uint32_t kFrameMsec = 0x0092BE90;   // cls.frametime (ms)

// a call into recompiled code from the game's esp, every register as the game has it and left as the callee leaves
// it; the arguments it pushes are taken off again
uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);  // calls return through the host stack
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

float F(uint32_t a) { return kernel::G<float>(a); }
void Ld(X86Context& c, int r, float v) {
    c.xmm[r].u[1] = c.xmm[r].u[2] = c.xmm[r].u[3] = 0;
    c.xmm[r].f[0] = v;
}
void Zero(X86Context& c, int r) { c.xmm[r].u[0] = c.xmm[r].u[1] = c.xmm[r].u[2] = c.xmm[r].u[3] = 0; }

// ucomiss a, b then lahf (eax's ah set from the flags); true when equal and ordered
bool Equal(X86Context& c, float a, float b) {
    const bool u = std::isnan(a) || std::isnan(b);
    const uint32_t zf = u || a == b, cf = u || a < b;
    c.eax = (c.eax & 0xFFFF00FFu) | ((zf << 6 | uint32_t(u) << 2 | 2u | cf) << 8);
    return zf && !u;
}

// a key's state (CL_KeyState) in xmm0
float KeyState(X86Context& c, uint32_t button) {
    c.eax = button;
    Raw(kKeyState, {});
    return c.xmm[0].f[0];
}

// the ease factor pow(the double at 0x83ed90, |d| * 0x83ed98) of a distance d (its bits through reg, stored at the game's slot
// first), left on the x87 stack as the game's call leaves it
void PowOf(X86Context& c, float d, uint32_t X86Context::*const reg) {
    X86Context& ctx = c;
    c.*reg = std::bit_cast<uint32_t>(d) & 0x7FFFFFFFu;
    const float a = std::bit_cast<float>(c.*reg);
    x87_push(ctx, X87(double(a) * double(g(0x0083ED98))));
    x87_push(ctx, kernel::G<double>(0x0083ED90));  // a double constant
    Raw(kCrtPow, {});
}

// the factor, clamped to 0x83eb24 below and 0x83ece8 above, worked out again for each test as the game does; the
// three distance slots are the game's (registers ecx/edx/eax in turn for the bits)
float Factor(X86Context& c, float d, uint32_t X86Context::*const regs[3]) {
    X86Context& ctx = c;
    PowOf(c, d, regs[0]);
    bool low = double(g(0x0083EB24)) > X87_ST(0);
    x87_pop(ctx);
    if (low) return g(0x0083EB24);
    PowOf(c, d, regs[1]);
    const double r = X87_ST(0);
    const bool high = r > double(g(0x0083ECE8));
    x87_pop(ctx);
    if (high) return g(0x0083ECE8);
    PowOf(c, d, regs[2]);
    const float f = float(X87_ST(0));
    x87_pop(ctx);
    return f;
}

float CvtSi(X86Context& c, int r, int32_t v) {
    c.xmm[r].f[0] = float(v);
    return c.xmm[r].f[0];
}

}  // namespace

// CL_AdjustAngles: with the pad's look ease on (0x929c28's integer), the look buttons give targets for pitch and yaw
// (0x83eda4 for the first of a pair, 0x83eb68 for the second, times the zoom sensitivity 0x93e6b4 while zoomed,
// 0x933fd0); each look speed (0x98b800) eases towards its target by frametime times a factor
// pow(0x83ed90, |speed - target| * 0x83ed98) clamped to 0x83eb24..0x83ece8, times 0x83eda0 (0x83ed9c when the
// target is 0) and 0x83eb4c, not passing it; then the view angles move by the speeds. Without it, the key buttons
// turn the view directly by cl_yawspeed and cl_pitchspeed times frametime (and the zoom sensitivity).
void CL_AdjustAngles(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi, edi0 = c.edi;
    auto& x = c.xmm;
    const uint32_t e = esp0 - 0x34;  // the game's esp after its locals and esi
    c.esp = e;
    c.eax = kernel::R32(0x00929C28);
    c.ecx = kernel::R32(c.eax + 0x20);
    if (c.ecx != 0) {
        const uint32_t target = e + 0x28;  // pitch, yaw, roll
        Zero(c, 2);
        x[4] = x[2];
        x[3] = x[2];
        kernel::G<float>(target + 8) = x[2].f[0];
        kernel::G<float>(target + 4) = x[4].f[0];
        kernel::G<float>(target) = x[3].f[0];
        KeyState(c, 0x00933F00);
        Ld(c, 5, g(0x0083EDA4));
        Ld(c, 6, g(0x0083EB68));
        if (!Equal(c, x[0].f[0], x[2].f[0])) {
            x[4] = x[5];
            kernel::G<float>(target + 4) = x[4].f[0];
        } else if (KeyState(c, 0x00933EE8), !Equal(c, x[0].f[0], x[2].f[0])) {
            x[4] = x[6];
            kernel::G<float>(target + 4) = x[4].f[0];
        }
        KeyState(c, 0x00933F48);
        if (!Equal(c, x[0].f[0], x[2].f[0])) {
            x[3] = x[5];
            kernel::G<float>(target) = x[3].f[0];
        } else if (KeyState(c, 0x00933F60), !Equal(c, x[0].f[0], x[2].f[0])) {
            x[3] = x[6];
            kernel::G<float>(target) = x[3].f[0];
        }
        c.eax = kernel::R32(0x00933FD0);
        if (c.eax != 0) {
            c.eax = kernel::R32(0x0093E6B4);
            Ld(c, 0, F(c.eax + 0x1C));
            x[0].f[0] = x[0].f[0] * x[3].f[0];
            kernel::G<float>(target) = x[0].f[0];
            Ld(c, 0, F(c.eax + 0x1C));
            x[0].f[0] = x[0].f[0] * x[4].f[0];
            kernel::G<float>(target + 4) = x[0].f[0];
            Ld(c, 0, F(c.eax + 0x1C));
            x[0].f[0] = x[0].f[0] * x[2].f[0];
            kernel::G<float>(target + 8) = x[0].f[0];
        }
        c.esp = e - 4;
        c.edi = kernel::R32(kFrameMsec);
        const int32_t msec = int32_t(c.edi);
        for (c.esi = 0; int32_t(c.esi) < 0xC; c.esi += 4) {
            const uint32_t look = kLook + c.esi;
            const float t = F(target + c.esi);
            Ld(c, 0, t);
            const bool zero = Equal(c, t, x[2].f[0]);
            Ld(c, 0, zero ? g(0x0083ED9C) : g(0x0083EDA0));
            const float speed = x[0].f[0];
            const float cur = F(look);
            Ld(c, 0, cur);
            if (t > cur) {
                // rising towards the target
                x[0].f[0] = x[0].f[0] - t;
                const float d = x[0].f[0];
                static uint32_t X86Context::*const regs[3] = {&X86Context::ecx, &X86Context::edx,
                                                                    &X86Context::eax};
                Ld(c, 1, Factor(c, d, regs));
                CvtSi(c, 0, msec);
                x[0].f[0] = x[0].f[0] * x[1].f[0];
                x[0].f[0] = x[0].f[0] * speed;
                x[0].f[0] = x[0].f[0] * g(0x0083EB4C);
                x[0].f[0] = x[0].f[0] + F(look);
                const bool past = x[0].f[0] > t;
                kernel::G<float>(look) = x[0].f[0];
                if (past) {
                    c.ecx = std::bit_cast<uint32_t>(t);
                    kernel::W32(look, c.ecx);
                }
            } else {
                if (!(cur > t)) continue;  // equal (or unordered): xmm2 not cleared again
                // falling towards the target
                Ld(c, 0, cur);
                x[0].f[0] = x[0].f[0] - t;
                const float d = x[0].f[0];
                static uint32_t X86Context::*const regs[3] = {&X86Context::edx, &X86Context::eax,
                                                                    &X86Context::ecx};
                Ld(c, 0, Factor(c, d, regs));
                CvtSi(c, 1, msec);
                x[1].f[0] = x[1].f[0] * x[0].f[0];
                x[1].f[0] = x[1].f[0] * speed;
                x[1].f[0] = x[1].f[0] * g(0x0083EB4C);
                Ld(c, 0, F(look));
                x[0].f[0] = x[0].f[0] - x[1].f[0];
                Ld(c, 1, t);
                const bool past = x[1].f[0] > x[0].f[0];
                kernel::G<float>(look) = x[0].f[0];
                if (past) {
                    c.edx = std::bit_cast<uint32_t>(t);
                    kernel::W32(look, c.edx);
                }
            }
            Zero(c, 2);
        }
        // the view angles moved by the speeds
        Ld(c, 1, g(0x0083EB4C));
        CvtSi(c, 0, msec);
        x[2] = x[0];
        x[2].f[0] = x[2].f[0] * F(kLook + 4);
        x[0].f[0] = x[0].f[0] * F(kLook);
        x[2].f[0] = x[2].f[0] * x[1].f[0];
        x[2].f[0] = x[2].f[0] + F(kViewAngles + 4);
        x[0].f[0] = x[0].f[0] * x[1].f[0];
        x[0].f[0] = x[0].f[0] + F(kViewAngles);
        kernel::G<float>(kViewAngles + 4) = x[2].f[0];
        kernel::G<float>(kViewAngles) = x[0].f[0];
    } else {
        // the key buttons turn the view directly
        c.eax = kernel::R32(0x00933FD0);
        CvtSi(c, 2, int32_t(kernel::R32(kFrameMsec)));
        if (c.eax != 0) {
            c.eax = kernel::R32(0x0093E6B4);
            x[2].f[0] = x[2].f[0] * F(c.eax + 0x1C);
        }
        c.eax = kernel::R32(0x00933FB8);
        x[2].f[0] = x[2].f[0] * g(0x0083EB4C);
        if (c.eax == 0) {
            c.esi = kernel::R32(0x00929B1C);  // cl_yawspeed
            KeyState(c, 0x00933F00);
            Ld(c, 3, F(kViewAngles + 4));
            x[0].f[0] = x[0].f[0] * x[2].f[0];
            x[0].f[0] = x[0].f[0] * F(c.esi + 0x1C);
            x[3].f[0] = x[3].f[0] - x[0].f[0];
            kernel::G<float>(kViewAngles + 4) = x[3].f[0];
            KeyState(c, 0x00933EE8);
            x[0].f[0] = x[0].f[0] * x[2].f[0];
            x[0].f[0] = x[0].f[0] * F(c.esi + 0x1C);
            x[0].f[0] = x[0].f[0] + x[3].f[0];
            kernel::G<float>(kViewAngles + 4) = x[0].f[0];
        }
        c.esi = kernel::R32(0x00934A60);  // cl_pitchspeed
        KeyState(c, 0x00933F48);
        x[0].f[0] = x[0].f[0] * F(c.esi + 0x1C);
        Ld(c, 3, F(kViewAngles));
        x[0].f[0] = x[0].f[0] * x[2].f[0];
        x[3].f[0] = x[3].f[0] - x[0].f[0];
        kernel::G<float>(kViewAngles) = x[3].f[0];
        KeyState(c, 0x00933F60);
        x[0].f[0] = x[0].f[0] * F(c.esi + 0x1C);
        x[0].f[0] = x[0].f[0] * x[2].f[0];
        x[0].f[0] = x[0].f[0] + x[3].f[0];
        kernel::G<float>(kViewAngles) = x[0].f[0];
    }
    c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}

}  // namespace decomp

DECOMP_FUNC(002B4170) { decomp::CL_AdjustAngles(ctx); }
