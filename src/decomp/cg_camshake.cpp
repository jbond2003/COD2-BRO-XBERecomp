// The camera shakes applied to the view: a shake's offset from its two noise channels, and each active shake's
// phase and time advanced, its offset turned into a rotation and applied to the view matrix.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (xmm registers included): a load clears a register's upper lanes, the scalar
// arithmetic keeps them, as the game's instructions do.
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {
namespace {

constexpr uint32_t kNoiseSample = 0x002B7060;  // CameraShake_NoiseSample(edi channel): xmm0
constexpr uint32_t kAnglesToQuat = 0x002C90C0;  // (edx angles, ecx quaternion out)
constexpr uint32_t kMatrixToQuat = 0x002AE350;  // (eax matrix, edx 0, quaternion out)
constexpr uint32_t kQuatToMatrix = 0x002BDC80;  // (ecx matrix out, edx 0, quaternion)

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
uint32_t R(uint32_t a) { return kernel::R32(a); }

void Ld(X86Context& c, int r, float v) {
    c.xmm[r].u[1] = c.xmm[r].u[2] = c.xmm[r].u[3] = 0;
    c.xmm[r].f[0] = v;
}

// ucomiss a, b then lahf: ah from ZF, PF and CF (eax's other bits kept); true when equal and ordered (jnp taken)
bool UcomissLahf(X86Context& c, float a, float b) {
    const bool u = std::isnan(a) || std::isnan(b);
    const uint32_t zf = u || a == b, cf = u || a < b;
    c.eax = (c.eax & 0xFFFF00FFu) | ((zf << 6 | uint32_t(u) << 2 | 2u | cf) << 8);
    return zf && !u;
}

}  // namespace

// CameraShake_ComputeOffset (eax the shake's mode, esi the shake, the 16-byte offset on the stack): the shake's two
// noise channels (+0x1c and +0xc) scaled by its strength (+4) and added to the offset's x and y (ADDPS of all four
// lanes, z and w adding 0). The strength fades in over the last ON_EPSILON of the time left (+0x30, times 0x83eb98);
// mode 1 only while the time left is not 0, mode 0 always and also by +0x2c and the time left; other modes add
// nothing. Pops its argument.
void CameraShake_ComputeOffset(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, edi0 = c.edi;
    const uint32_t a = ((esp0 - 4) & ~15u) - 0x28;  // the game's aligned locals
    const uint32_t out = R(esp0 + 4);
    const uint32_t s = c.esi;
    c.ebx = out;
    c.esp = a - 8;
    Ld(c, 0, F(s + 0x30));
    kernel::G<float>(a + 0x10) = c.xmm[0].f[0];
    Ld(c, 0, F(s + 4));
    kernel::G<float>(a + 0x0C) = c.xmm[0].f[0];
    const uint32_t mode = c.eax;
    if (mode == 0 || mode == 1) {
        bool fade;
        if (mode == 1) {
            c.eax = 0;
            Ld(c, 1, F(s + 0x30));
            fade = !UcomissLahf(c, c.xmm[1].f[0], g(0x0083EAFC));
            if (fade) {
                Ld(c, 1, g(0x0083EBF8));
                fade = c.xmm[1].f[0] > F(s + 0x30);
            }
        } else {
            Ld(c, 1, g(0x0083EBF8));
            fade = c.xmm[1].f[0] > F(s + 0x30);
        }
        if (fade) {
            Ld(c, 1, F(s + 0x30));
            c.xmm[1].f[0] = c.xmm[1].f[0] * g(0x0083EB98);
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
            kernel::G<float>(a + 0x0C) = c.xmm[1].f[0];
        }
        // the x channel, then the y channel
        c.edi = s + 0x1C;
        Raw(kNoiseSample, {});
        if (mode == 0) {
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(s + 0x2C);
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(a + 0x0C);
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(a + 0x10);
            c.edi = s + 0x0C;
            kernel::G<float>(a + 0x14) = c.xmm[0].f[0];
            Raw(kNoiseSample, {});
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(s + 0x2C);
            c.xmm[1].u[0] = c.xmm[1].u[1] = c.xmm[1].u[2] = c.xmm[1].u[3] = 0;
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(a + 0x0C);
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(a + 0x10);
            Ld(c, 1, F(a + 0x14));
        } else {
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(a + 0x0C);
            c.edi = s + 0x0C;
            kernel::G<float>(a + 0x10) = c.xmm[0].f[0];
            Raw(kNoiseSample, {});
            c.xmm[1].u[0] = c.xmm[1].u[1] = c.xmm[1].u[2] = c.xmm[1].u[3] = 0;
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(a + 0x0C);
            Ld(c, 1, F(a + 0x10));
        }
        // {y, x, 0, 0} added to the offset
        const uint32_t v = a + 0x18;
        kernel::W32(v + 0xC, 0);
        kernel::W32(v + 0x8, 0);
        kernel::G<float>(v + 4) = c.xmm[1].f[0];
        kernel::G<float>(v) = c.xmm[0].f[0];
        for (int i = 0; i < 4; i++) {
            c.xmm[1].f[i] = F(out + i * 4);
            c.xmm[0].u[i] = R(v + i * 4);
        }
        for (int i = 0; i < 4; i++) c.xmm[1].f[i] = c.xmm[1].f[i] + c.xmm[0].f[i];
        for (int i = 0; i < 4; i++) kernel::G<float>(out + i * 4) = c.xmm[1].f[i];
    } else {
        c.eax = mode - 1;
    }
    c.ebx = ebx0, c.edi = edi0;
    c.esp = esp0 + 8;
}

// CameraShake_Evaluate (ecx the shakes, the view matrix on the stack): unless paused (0x94c7a4), each of the 5 shakes
// (+0xc, 0x40 apart) that is active (+0x3c) advances its phase (+4) by its rate (+8) times the frame time (0x8ddaa0),
// and when its type (+0, in the table at 0x8d5138, 0x20 per type) is timed (+4 > 0) its time left (+0x30), going off
// at 0; while still active its offset (CameraShake_ComputeOffset, the table's mode +2, from 0x82e680) becomes a
// rotation (as a quaternion) that multiplies the view's rotation, and the first 0x30 bytes of the view become the
// result's (its translation row kept). Returns the view in eax; pops its argument.
void CameraShake_Evaluate(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, esi0 = c.esi, edi0 = c.edi;
    const uint32_t view = R(esp0 + 4);
    const uint32_t b = (((esp0 - 4) & ~15u) - 0x84) - 0xC;  // the game's esp: aligned locals, then 3 pushes
    c.esp = b;
    c.eax = R(0x0094C7A4);
    if (c.eax == 0) {
        auto& x = c.xmm;
        Ld(c, 2, F(0x008DDAA0));
        c.ebx = c.ecx + 0xC;
        kernel::G<float>(b + 0x1C) = x[2].f[0];
        uint32_t left = 5;
        do {
            c.eax = R(c.ebx + 0x3C);
            if (c.eax != 0) {
                c.eax = R(c.ebx);
                for (c.ecx = 0x008D5138;; c.ecx += 0x20) {
                    c.edx = uint32_t(int32_t(kernel::G<int16_t>(c.ecx)));
                    if (c.edx == c.eax) break;
                }
                // the phase
                Ld(c, 0, F(c.ebx + 8));
                x[1].u[0] = x[1].u[1] = x[1].u[2] = x[1].u[3] = 0;
                if (!UcomissLahf(c, x[0].f[0], x[1].f[0])) {
                    x[0].f[0] = x[0].f[0] * x[2].f[0];
                    x[0].f[0] = x[0].f[0] + F(c.ebx + 4);
                    kernel::G<float>(c.ebx + 4) = x[0].f[0];
                }
                // the time left of a timed shake
                Ld(c, 0, F(c.ecx + 4));
                if (x[0].f[0] > x[1].f[0]) {
                    Ld(c, 0, F(c.ebx + 0x30));
                    x[0].f[0] = x[0].f[0] - x[2].f[0];
                    const bool below = x[1].f[0] < x[0].f[0] || std::isnan(x[0].f[0]);
                    kernel::G<float>(c.ebx + 0x30) = x[0].f[0];
                    if (!below) kernel::W32(c.ebx + 0x3C, 0);
                }
                c.eax = R(c.ebx + 0x3C);
                if (c.eax != 0) {
                    // the offset, as a rotation
                    const uint32_t angles = b + 0x40;
                    c.eax = R(0x0082E680);
                    c.edx = R(0x0082E684);
                    kernel::W32(angles, c.eax);
                    c.eax = R(0x0082E688);
                    kernel::W32(angles + 8, c.eax);
                    c.eax = angles;
                    c.esp = b - 4;
                    kernel::W32(c.esp, angles);
                    c.eax = uint32_t(int32_t(kernel::G<int16_t>(c.ecx + 2)));
                    kernel::W32(angles + 4, c.edx);
                    c.edx = R(0x0082E68C);
                    c.esi = c.ebx;
                    kernel::W32(angles + 0xC, c.edx);
                    c.esp = b;
                    Raw(0x002C3710, {angles});
                    const uint32_t p = b + 0x30, q = b + 0x20;
                    c.edx = angles;
                    c.ecx = p;
                    Raw(kAnglesToQuat, {});
                    c.edi = view;
                    c.ecx = q;
                    c.edx = 0;
                    c.eax = c.edi;
                    Raw(kMatrixToQuat, {q});
                    // the view's rotation times the shake's, as the game orders each product
                    Ld(c, 6, F(p + 0xC));
                    Ld(c, 3, F(q));
                    Ld(c, 4, F(p + 8));
                    Ld(c, 5, F(p + 4));
                    Ld(c, 7, F(q + 4));
                    x[0] = x[3];
                    x[0].f[0] = x[0].f[0] * F(p);
                    x[1] = x[6];
                    x[1].f[0] = x[1].f[0] * F(q + 0xC);
                    x[1].f[0] = x[1].f[0] - x[0].f[0];
                    Ld(c, 0, F(q + 8));
                    x[2] = x[4];
                    x[2].f[0] = x[2].f[0] * x[0].f[0];
                    x[1].f[0] = x[1].f[0] + x[2].f[0];
                    x[2] = x[5];
                    x[2].f[0] = x[2].f[0] * x[7].f[0];
                    x[1].f[0] = x[1].f[0] + x[2].f[0];
                    x[2] = x[4];
                    x[2].f[0] = x[2].f[0] * x[7].f[0];
                    x[7] = x[6];
                    x[7].f[0] = x[7].f[0] * x[3].f[0];
                    Ld(c, 3, F(p));
                    x[3].f[0] = x[3].f[0] * F(q + 0xC);
                    x[2].f[0] = x[2].f[0] + x[7].f[0];
                    x[2].f[0] = x[2].f[0] + x[3].f[0];
                    x[3] = x[0];
                    x[3].f[0] = x[3].f[0] * x[5].f[0];
                    x[2].f[0] = x[2].f[0] - x[3].f[0];
                    Ld(c, 3, F(q + 4));
                    x[3].f[0] = x[3].f[0] * x[6].f[0];
                    x[6] = x[0];
                    x[6].f[0] = x[6].f[0] * F(p);
                    x[0].f[0] = x[0].f[0] * F(p + 0xC);
                    x[3].f[0] = x[3].f[0] + x[6].f[0];
                    x[6] = x[5];
                    x[6].f[0] = x[6].f[0] * F(q + 0xC);
                    x[3].f[0] = x[3].f[0] + x[6].f[0];
                    Ld(c, 6, F(q));
                    x[7] = x[4];
                    x[4].f[0] = x[4].f[0] * F(q + 0xC);
                    x[5].f[0] = x[5].f[0] * x[6].f[0];
                    x[0].f[0] = x[0].f[0] + x[5].f[0];
                    x[0].f[0] = x[0].f[0] + x[4].f[0];
                    Ld(c, 4, F(q + 4));
                    x[4].f[0] = x[4].f[0] * F(p);
                    c.edx = q;
                    x[7].f[0] = x[7].f[0] * x[6].f[0];
                    x[3].f[0] = x[3].f[0] - x[7].f[0];
                    x[0].f[0] = x[0].f[0] - x[4].f[0];
                    const uint32_t m = b + 0x50;
                    c.ecx = m;
                    kernel::G<float>(q + 0xC) = x[1].f[0];
                    kernel::G<float>(q) = x[2].f[0];
                    kernel::G<float>(q + 4) = x[3].f[0];
                    kernel::G<float>(q + 8) = x[0].f[0];
                    c.edx = 0;
                    Raw(kQuatToMatrix, {q});
                    // the new rotation rows over the view's, its translation row kept
                    c.eax = c.edi + 0x30;
                    c.ecx = R(c.eax);
                    c.edx = R(c.eax + 4);
                    Ld(c, 2, F(b + 0x1C));
                    kernel::W32(m + 0x30, c.ecx);
                    c.ecx = R(c.eax + 8);
                    kernel::W32(m + 0x34, c.edx);
                    c.edx = R(c.eax + 0xC);
                    kernel::W32(m + 0x38, c.ecx);
                    c.esi = m;
                    kernel::W32(m + 0x3C, c.edx);
                    for (uint32_t i = 0; i < 0x40; i += 4) kernel::W32(c.edi + i, R(c.esi + i));
                    c.edi += 0x40;
                    c.esi += 0x40;
                    c.ecx = 0;
                }
            }
            c.ebx += 0x40;
            c.eax = --left;
        } while (left != 0);
    }
    c.eax = view;
    c.ebx = ebx0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 8;
}

}  // namespace decomp

// the mode in eax, the shake in esi, the offset on the stack (popped)
DECOMP_FUNC(002C3710) { decomp::CameraShake_ComputeOffset(ctx); }

// the shakes in ecx, the view matrix on the stack (popped)
DECOMP_FUNC(002C9270) { decomp::CameraShake_Evaluate(ctx); }
