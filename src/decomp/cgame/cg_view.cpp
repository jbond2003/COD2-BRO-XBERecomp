// cgame / cg_view: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include "decomp/regs.h"
#include <cmath>

// ---- from cg_camshake.cpp ----
// The camera shakes applied to the view: a shake's offset from its two noise channels, and each active shake's
// phase and time advanced, its offset turned into a rotation and applied to the view matrix.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (xmm registers included): a load clears a register's upper lanes, the scalar
// arithmetic keeps them, as the game's instructions do.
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

float F_cg_camshake(uint32_t a) { return kernel::G<float>(a); }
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
    Ld(c, 0, F_cg_camshake(s + 0x30));
    kernel::G<float>(a + 0x10) = c.xmm[0].f[0];
    Ld(c, 0, F_cg_camshake(s + 4));
    kernel::G<float>(a + 0x0C) = c.xmm[0].f[0];
    const uint32_t mode = c.eax;
    if (mode == 0 || mode == 1) {
        bool fade;
        if (mode == 1) {
            c.eax = 0;
            Ld(c, 1, F_cg_camshake(s + 0x30));
            fade = !UcomissLahf(c, c.xmm[1].f[0], g(0x0083EAFC));
            if (fade) {
                Ld(c, 1, g(0x0083EBF8));
                fade = c.xmm[1].f[0] > F_cg_camshake(s + 0x30);
            }
        } else {
            Ld(c, 1, g(0x0083EBF8));
            fade = c.xmm[1].f[0] > F_cg_camshake(s + 0x30);
        }
        if (fade) {
            Ld(c, 1, F_cg_camshake(s + 0x30));
            c.xmm[1].f[0] = c.xmm[1].f[0] * g(0x0083EB98);
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
            kernel::G<float>(a + 0x0C) = c.xmm[1].f[0];
        }
        // the x channel, then the y channel
        c.edi = s + 0x1C;
        Raw(kNoiseSample, {});
        if (mode == 0) {
            c.xmm[0].f[0] = c.xmm[0].f[0] * F_cg_camshake(s + 0x2C);
            c.xmm[0].f[0] = c.xmm[0].f[0] * F_cg_camshake(a + 0x0C);
            c.xmm[0].f[0] = c.xmm[0].f[0] * F_cg_camshake(a + 0x10);
            c.edi = s + 0x0C;
            kernel::G<float>(a + 0x14) = c.xmm[0].f[0];
            Raw(kNoiseSample, {});
            c.xmm[0].f[0] = c.xmm[0].f[0] * F_cg_camshake(s + 0x2C);
            c.xmm[1].u[0] = c.xmm[1].u[1] = c.xmm[1].u[2] = c.xmm[1].u[3] = 0;
            c.xmm[0].f[0] = c.xmm[0].f[0] * F_cg_camshake(a + 0x0C);
            c.xmm[0].f[0] = c.xmm[0].f[0] * F_cg_camshake(a + 0x10);
            Ld(c, 1, F_cg_camshake(a + 0x14));
        } else {
            c.xmm[0].f[0] = c.xmm[0].f[0] * F_cg_camshake(a + 0x0C);
            c.edi = s + 0x0C;
            kernel::G<float>(a + 0x10) = c.xmm[0].f[0];
            Raw(kNoiseSample, {});
            c.xmm[1].u[0] = c.xmm[1].u[1] = c.xmm[1].u[2] = c.xmm[1].u[3] = 0;
            c.xmm[0].f[0] = c.xmm[0].f[0] * F_cg_camshake(a + 0x0C);
            Ld(c, 1, F_cg_camshake(a + 0x10));
        }
        // {y, x, 0, 0} added to the offset
        const uint32_t v = a + 0x18;
        kernel::W32(v + 0xC, 0);
        kernel::W32(v + 0x8, 0);
        kernel::G<float>(v + 4) = c.xmm[1].f[0];
        kernel::G<float>(v) = c.xmm[0].f[0];
        for (int i = 0; i < 4; i++) {
            c.xmm[1].f[i] = F_cg_camshake(out + i * 4);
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
        Ld(c, 2, F_cg_camshake(0x008DDAA0));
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
                Ld(c, 0, F_cg_camshake(c.ebx + 8));
                x[1].u[0] = x[1].u[1] = x[1].u[2] = x[1].u[3] = 0;
                if (!UcomissLahf(c, x[0].f[0], x[1].f[0])) {
                    x[0].f[0] = x[0].f[0] * x[2].f[0];
                    x[0].f[0] = x[0].f[0] + F_cg_camshake(c.ebx + 4);
                    kernel::G<float>(c.ebx + 4) = x[0].f[0];
                }
                // the time left of a timed shake
                Ld(c, 0, F_cg_camshake(c.ecx + 4));
                if (x[0].f[0] > x[1].f[0]) {
                    Ld(c, 0, F_cg_camshake(c.ebx + 0x30));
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
                    Ld(c, 6, F_cg_camshake(p + 0xC));
                    Ld(c, 3, F_cg_camshake(q));
                    Ld(c, 4, F_cg_camshake(p + 8));
                    Ld(c, 5, F_cg_camshake(p + 4));
                    Ld(c, 7, F_cg_camshake(q + 4));
                    x[0] = x[3];
                    x[0].f[0] = x[0].f[0] * F_cg_camshake(p);
                    x[1] = x[6];
                    x[1].f[0] = x[1].f[0] * F_cg_camshake(q + 0xC);
                    x[1].f[0] = x[1].f[0] - x[0].f[0];
                    Ld(c, 0, F_cg_camshake(q + 8));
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
                    Ld(c, 3, F_cg_camshake(p));
                    x[3].f[0] = x[3].f[0] * F_cg_camshake(q + 0xC);
                    x[2].f[0] = x[2].f[0] + x[7].f[0];
                    x[2].f[0] = x[2].f[0] + x[3].f[0];
                    x[3] = x[0];
                    x[3].f[0] = x[3].f[0] * x[5].f[0];
                    x[2].f[0] = x[2].f[0] - x[3].f[0];
                    Ld(c, 3, F_cg_camshake(q + 4));
                    x[3].f[0] = x[3].f[0] * x[6].f[0];
                    x[6] = x[0];
                    x[6].f[0] = x[6].f[0] * F_cg_camshake(p);
                    x[0].f[0] = x[0].f[0] * F_cg_camshake(p + 0xC);
                    x[3].f[0] = x[3].f[0] + x[6].f[0];
                    x[6] = x[5];
                    x[6].f[0] = x[6].f[0] * F_cg_camshake(q + 0xC);
                    x[3].f[0] = x[3].f[0] + x[6].f[0];
                    Ld(c, 6, F_cg_camshake(q));
                    x[7] = x[4];
                    x[4].f[0] = x[4].f[0] * F_cg_camshake(q + 0xC);
                    x[5].f[0] = x[5].f[0] * x[6].f[0];
                    x[0].f[0] = x[0].f[0] + x[5].f[0];
                    x[0].f[0] = x[0].f[0] + x[4].f[0];
                    Ld(c, 4, F_cg_camshake(q + 4));
                    x[4].f[0] = x[4].f[0] * F_cg_camshake(p);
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
                    Ld(c, 2, F_cg_camshake(b + 0x1C));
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
}  // namespace

// the mode in eax, the shake in esi, the offset on the stack (popped)
DECOMP_FUNC(002C3710) { decomp::CameraShake_ComputeOffset(ctx); }

// the shakes in ecx, the view matrix on the stack (popped)
DECOMP_FUNC(002C9270) { decomp::CameraShake_Evaluate(ctx); }

// ---- from cg_shake.cpp ----
// The camera shake's noise, decompiled: a shake channel's value at the current time, a sum of octaves of 1D
// gradient noise, and a shake's scale by the camera's distance.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kPerm = 0x0093E758;  // the noise's permutation (256 ints)
constexpr uint32_t kGrad = 0x0093EFF0;  // its gradients (floats)

// CameraShake_NoiseSample (edi the channel: +0 its phase, +4 its octaves, +8 its speed, +0xc its amplitude): a phase
// outside 0..0x83ee50 is drawn again (rand, kept in 0..0x3fff as the game's signed remainder does); t is the time
// (0x97253c, ms) times 0x83eb4c times the speed plus the phase. Each octave i (1..octaves) samples the noise at i t
// (an x87 product at the game's precision, the table made first when 0x95f560 is 0): the lattice cell's two
// gradients blended by the smooth curve (c1 - c2 f) f f, scaled by the octave's weight (1, then times 0x83eb24 each
// octave) and summed. Answers the sum times the amplitude
float CameraShake_NoiseSample(uint32_t channel) {
    if (0.0f > at<float>(channel, 0) || at<float>(channel, 0) > g(0x0083EE50)) {
        int32_t r = int32_t(Call(0x001EFCC0, {}) & 0x80003FFFu);
        if (r < 0) r = int32_t((uint32_t(r - 1) | 0xFFFFC000u) + 1);
        at<float>(channel, 0) = float(r);
    }
    float t = float(title_global<int32_t>(0x0097253C)) * g(0x0083EB4C);
    t = t * at<float>(channel, 8);
    t = t + at<float>(channel, 0);
    float sum = 0.0f;
    float weight = g(0x0083EB20);
    for (uint32_t i = 1; i <= at<uint32_t>(channel, 4); i++) {
        double n = double(int32_t(i));
        if (int32_t(i) < 0) n = X87(n + double(g(0x0083EB2C)));
        const float x = float(X87(n * double(t)));
        if (title_global<uint32_t>(0x0095F560) == 0) Call(0x002A7DA0, {});
        float f = x + g(0x0083ED4C);
        const int32_t cell = sse_cvtt(f);
        const uint32_t i0 = uint32_t(cell) & 0xFF;
        f = f - float(cell);
        const float g0 = title_global<float>(kGrad + title_global<uint32_t>(kPerm + i0 * 4) * 4);
        const uint32_t i1 = (i0 + 1) & 0xFF;
        const float g1 = title_global<float>(kGrad + title_global<uint32_t>(kPerm + i1 * 4) * 4);
        const float k = f * g(0x0083EBA8);
        float b = f - g(0x0083EB20);
        b = b * g1;
        const float a = g0 * f;
        b = b - a;
        float s = g(0x0083EC9C) - k;
        s = s * f;
        s = s * f;
        b = b * s;
        b = b + a;
        b = b * weight;
        sum = b + sum;
        weight = weight * g(0x0083EB24);
    }
    return at<float>(channel, 0x0C) * sum;
}
}  // namespace
}  // namespace

// the channel in edi; the answer in xmm0, eax the octaves as the game's loop leaves it
DECOMP_FUNC(002B7060) {
    const float v = decomp::CameraShake_NoiseSample(ctx.edi);
    ctx.eax = decomp::at<uint32_t>(ctx.edi, 4);
    ctx.xmm[0].f[0] = v;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// ---- from cg_view.cpp ----
// The client game's view: camera shakes, shell shock, the view's place and angles. Adapted from cg_view.cpp of
// SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); names and addresses are his.
// Each function was checked against the game's own code; where his version adds a feature of his engine, this one
// keeps the game's behaviour.
namespace decomp {
namespace {

constexpr uint32_t kShakes = 0x0097300C;  // the 4 camera shakes, 0x24 bytes each
constexpr uint32_t kCrtSqrt = 0x0033ACF4;  // the C library's __CIsqrt: its argument and result on the x87 stack
constexpr uint32_t kRand = 0x001EFCC0;     // the C library's rand()
constexpr uint32_t kSinCos = 0x000110F0;       // SinCos(eax sin, ecx cos, radians)
constexpr uint32_t kAngleVectors = 0x002A2AF0;  // AngleVectors(angles, forward, edi right, esi up)
constexpr uint32_t kAxisToAngles = 0x002A27F0;  // AxisToAngles(ecx axis, eax angles)
constexpr uint32_t kUpdateGunKick = 0x00276DD0;          // CG_UpdateGunKick()
constexpr uint32_t kAnglesToRightFlat = 0x00013CE0;      // (edi angles, esi right): right from yaw and roll only
constexpr uint32_t kAddLeanToPosition = 0x002D9CC0;      // (esi position, xmm1 lean, yaw, 16, 20)
constexpr uint32_t kSetSceneCallback = 0x0005E5C0;       // nglSetSceneCallback(slot, function, data)
constexpr uint32_t kStopShellShockSound = 0x0027B860;    // CG_StopShellShockSound()
constexpr uint32_t kUpdateShellShockSound = 0x0027C5C0;  // CG_UpdateShellShockSound(ebx params, elapsed, duration)
constexpr uint32_t kAnglesSubtract = 0x0029A060;  // (esi b, edi a, out): out = AngleDelta(a - b) for each angle

// a square root through the game's C library, as the game's own code takes it
float CrtSqrt(float x) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, double(x));
    Call(kCrtSqrt, {});
    const float result = float(X87_ST(0));
    x87_pop(ctx);
    return result;
}

// the same for a value on the x87 stack (at the game's precision), the answer as the game's code has it there
double CrtSqrtX87(double x) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, x);
    Call(kCrtSqrt, {});
    const double result = X87_ST(0);
    x87_pop(ctx);
    return result;
}

// a sound handle's object (the sound table 0x00962860: 0x200 slots of {object, serial}); 0 when it is not live
uint32_t SoundObject(uint32_t handle) {
    const uint32_t slot = handle & 0xFFF;
    if (slot >= 0x200 || (handle >> 12) != title_global<uint32_t>(0x00962864 + slot * 8)) return 0;
    return title_global<uint32_t>(0x00962860 + slot * 8);
}

// atan(x) for x from 0 to 1 as the game's inlined atan2 takes it: a series below 0.5, else from asin of
// sqrt((1 - x) / 2), through the C library's square root; quarter: whether to take it from pi/2
float AtanSeries(float x, bool quarter) {
    if (g(0x0083EB24) > x) {
        const float x2 = x * x;
        const float x3 = x2 * x;
        const float t0 = x3 * g(0x0083EE9C);
        const float x5 = x3 * x2;
        const float t1 = x5 * g(0x0083EE98);
        const float x7 = x5 * x2;
        const float t2 = x7 * g(0x0083EE94);
        float r = t1 + t2;
        r = t0 + r;
        r = r + x;
        return quarter ? g(0x0083ED0C) - r : r;
    }
    float h = float(X87(X87(double(g(0x0083EB20)) - double(x)) * double(g(0x0083EB24))));
    h = std::fabs(h);
    const float z = float(CrtSqrtX87(double(h)));
    const float z2 = z * z;
    const float z3 = z2 * z;
    const float twice = z * g(0x0083EBA8);
    const float t0 = z3 * g(0x0083EE90);
    const float z5 = z3 * z2;
    const float t1 = z5 * g(0x0083ED2C);
    const float z7 = z5 * z2;
    float r = z7 * g(0x0083EE8C);
    r = r - t1;
    r = r - t0;
    r = r - twice;
    r = r + g(0x0083EE88);
    return quarter ? g(0x0083ED0C) - r : r;
}

// atan2(y, x) in the game's inlined series with the C library's square roots (CG_OffsetViewForward,
// CG_OffsetThirdPersonView): 0 when |x| + |y| is 0
float Atan2Crt(float y, float x) {
    const float across = std::fabs(x);
    const float up = std::fabs(y);
    if (title_global<double>(0x0083ED20) == X87(double(across) + double(up))) return 0.0f;
    const double xx = X87(double(x) * double(x));
    const double yy = X87(double(y) * double(y));
    const float r = float(CrtSqrtX87(X87(xx + yy)));
    const float inverse = float(X87(double(g(0x0083EB20)) / double(r)));
    float angle;
    if (up > across)
        angle = AtanSeries(inverse * across, true);
    else
        angle = AtanSeries(inverse * up, false);
    if (0.0f > x) angle = g(0x0083ED00) - angle;
    if (0.0f > y) angle = 0.0f - angle;
    return angle;
}

// atan2(y, x) in the game's inlined series with x87 square roots (CG_CalcCubemapViewValues, CG_DrawSkyBoxPortal):
// 0 when |x| + |y| is 0
float Atan2X87(float y, float x) {
    const float a = std::fabs(x);
    const float b = std::fabs(y);
    if (title_global<double>(0x0083ED20) == X87(double(b) + double(a))) return 0.0f;
    const double yy = X87(double(y) * double(y));
    const double xx = X87(double(x) * double(x));
    const double length = X87(std::sqrt(X87(yy + xx)));
    const float inverse = float(X87(double(g(0x0083EB20)) / length));
    // atan(t) for t from 0 to 1: a series below 0.5, else from asin of sqrt((1 - t) / 2)
    const auto atan01 = [&](float t, bool quarter) {
        float r;
        if (g(0x0083EB24) > t) {
            const float t2 = t * t;
            const float t3 = t2 * t;
            const float p0 = t3 * g(0x0083EE9C);
            const float t5 = t3 * t2;
            const float p1 = t5 * g(0x0083EE98);
            const float t7 = t5 * t2;
            r = t7 * g(0x0083EE94);
            r = r + p1;
            r = r + p0;
            r = r + t;
        } else {
            const double h = std::fabs(X87(X87(double(g(0x0083EB20)) - double(t)) * double(g(0x0083EB24))));
            const float z = float(X87(std::sqrt(h)));
            const float z2 = z * z;
            const float z3 = z2 * z;
            const float p0 = z3 * g(0x0083EE90);
            const float z5 = z3 * z2;
            const float p1 = z5 * g(0x0083ED2C);
            const float z7 = z5 * z2;
            r = z7 * g(0x0083EE8C);
            r = r - p1;
            r = r - p0;
            const float twice = z * g(0x0083EBA8);
            r = r - twice;
            r = r + g(0x0083EE88);
        }
        return quarter ? g(0x0083ED0C) - r : r;
    };
    float angle;
    if (b > a)
        angle = atan01(inverse * a, true);
    else
        angle = atan01(inverse * b, false);
    if (0.0f > x) angle = g(0x0083ED00) - angle;
    if (0.0f > y) angle = 0.0f - angle;
    return angle;
}

// a random float from -1 to 1 (rand() / 16383.5 - 1)
float Random() {
    const float r = float(int32_t(Call(kRand, {}))) * g(0x0083ECF8);
    return r - g(0x0083EB20);
}

// a value kept from 0 to 1 (not a number stays as it is)
float Clamp01(float x) {
    if (0.0f > x) return 0.0f;
    if (x > 1.0f) return 1.0f;
    return x;
}

// a cvar's seconds as milliseconds, rounded
int32_t Ms(uint32_t value) {
    const float ms = g(value) * g(0x0083EB9C);
    return sse_cvtt(ms + g(0x0083EB24));
}

// the same, at least 1 ms
int32_t MsAtLeast1(uint32_t value) {
    const int32_t ms = Ms(value);
    return ms < 1 ? 1 : ms;
}

// AngleVectors of the view's angles (0x00972bf0): forward, right, up, 3 floats each from addr
void ViewVectors(uint32_t addr) {
    CallRegs(kAngleVectors, {{&X86Context::edi, addr + 12}, {&X86Context::esi, addr + 24}}, {0x00972BF0, addr});
}


// the current weapon's definition (the weapon table 0x0095f4d8 at the weapon index 0x009725d0)
uint32_t WeaponDef() {
    return at<uint32_t>(title_global<uint32_t>(0x0095F4D8), title_global<uint32_t>(0x009725D0) * 4);
}

// whether the weapon has aim down the sights (+0x6dc)
bool HasAds() { return at<uint32_t>(WeaponDef(), 0x6DC) != 0; }

// how far the speed (0x00973a84) is above threshold, 0 to 1 at the top speed (0x009725a0); false when it is not
// above (or the player state 0x009725d4 is 5)
bool GunSwayFraction(float threshold, float& f) {
    const float speed = g(0x00973A84);
    if (!(speed > threshold) || title_global<int32_t>(0x009725D4) == 5) return false;
    const float over = speed - threshold;
    const float range = float(title_global<int32_t>(0x009725A0)) - threshold;
    f = over / range;
    if (0.0f > f)
        f = 0.0f;
    else if (f > g(0x0083EB20))
        f = g(0x0083EB20);
    return true;
}

// a gun offset (3 floats at current) moved towards target at the weapon's rate (+rate, or +rate_still when
// 0x009725fc is 0x00972970) plus the cvar extra, by the frame time; at least a small step towards it, never past it
void ApproachGunOffset(uint32_t current, const float* target, uint32_t rate, uint32_t rate_still, uint32_t extra) {
    for (uint32_t i = 0; i < 3; i++) {
        float& cur = title_global<float>(current + i * 4);
        if (cur == target[i]) continue;
        const uint32_t weapon = title_global<uint32_t>(0x00972ACC);
        const float diff = target[i] - cur;
        const float frametime = float(title_global<int32_t>(0x00972534));
        const bool still = g(0x009725FC) == float(title_global<int32_t>(0x00972970));
        float step = at<float>(weapon, still ? rate_still : rate) + g(extra);
        step = step * diff;
        step = step * frametime;
        step = step * g(0x0083EB4C);
        if (target[i] > cur) {
            const float least = frametime * g(0x0083EBB0);
            if (least > step) step = least;
            const float moved = cur + step;
            cur = moved;
            if (moved > target[i]) cur = target[i];
        } else {
            const float most = frametime * g(0x0083EBAC);
            if (step > most) step = most;
            const float moved = cur + step;
            cur = moved;
            if (target[i] > moved) cur = target[i];
        }
    }
}

// a gun offset (3 floats at current) added to out: all of it unzoomed, scaled down to none at half zoom
void AddGunOffset(uint32_t out, uint32_t current) {
    const float zoom = g(0x009725D8);
    if (zoom == 0.0f) {
        for (uint32_t i = 0; i < 3; i++) at<float>(out, i * 4) = at<float>(out, i * 4) + g(current + i * 4);
    } else if (g(0x0083EB24) > zoom) {
        const float twice = zoom * g(0x0083EBA8);
        const float s = g(0x0083EB20) - twice;
        for (uint32_t i = 0; i < 3; i++) {
            const float scaled = g(current + i * 4) * s;
            at<float>(out, i * 4) = scaled + at<float>(out, i * 4);
        }
    }
}

// one axis of the weapon lag spring (angle, velocity, at most max either way) over dt seconds: pushed back by push,
// damped by damp and by friction, its velocity at most limit; true when it had settled (and was zeroed)
bool WeaponLagAxis(float& angle, float& velocity, float max, float dt, float push, float damp, float limit,
                   float friction) {
    if (g(0x0083EC24) > std::fabs(angle) && g(0x0083EB20) > std::fabs(velocity)) {
        angle = 0.0f;
        velocity = 0.0f;
        return true;
    }
    float v = velocity;
    const float moved = v * dt;
    float a = moved + angle;
    angle = a;
    if (a > max) {
        angle = max;
        a = max;
        if (v > 0.0f) v = 0.0f;
    } else {
        const float least = 0.0f - max;
        if (least > a) {
            angle = least;
            a = least;
            if (0.0f > v) v = 0.0f;
        }
    }
    if (a > 0.0f) {
        const float p = dt * push;
        v = v - p;
    } else if (0.0f > a) {
        const float p = dt * push;
        v = p + v;
    }
    float d = v * dt;
    d = d * damp;
    v = v - d;
    const float f = dt * friction;
    if (v > 0.0f) {
        v = v - f;
        velocity = v;
        if (0.0f > v) velocity = v = 0.0f;
    } else {
        v = f + v;
        velocity = v;
        if (v > 0.0f) velocity = v = 0.0f;
    }
    if (v > limit) {
        velocity = limit;
    } else {
        const float least = 0.0f - limit;
        if (least > v) velocity = least;
    }
    return false;
}
}  // namespace

void CG_ShellShockScreenParams(int32_t elapsed, uint32_t params, int32_t duration);
void CG_OffsetThirdPersonView();

// the shell shock parameters from the shellshock cvars (their values read straight from the cvars' value fields):
// times in ms, the blends kept from 0 to 1, the sound alias name (14 characters at most)
void CG_ReadShellShockCvars(uint32_t out) {
    at<int32_t>(out, 0x0C) = MsAtLeast1(0x0094A580);
    at<int32_t>(out, 0x10) = MsAtLeast1(0x0094AFA8);
    at<int32_t>(out, 0x00) = MsAtLeast1(0x009480C0);
    const float least = g(0x0083EB4C);
    const float rate = g(0x0094A610);
    at<float>(out, 0x04) = least / (least > rate ? least : rate);
    at<float>(out, 0x08) = g(0x0094B6F8);
    at<int32_t>(out, 0x14) = title_global<int32_t>(0x00949114) != 0;
    at<int32_t>(out, 0x18) = MsAtLeast1(0x009484B0);
    at<int32_t>(out, 0x1C) = MsAtLeast1(0x0094C680);
    at<int32_t>(out, 0x60) = MsAtLeast1(0x0094B038);
    at<int32_t>(out, 0x64) = Ms(0x0094AE80);
    Call(0x001EED80, {out + 0x24, 0x0094C2D0, 0x0F});  // strncpy
    at<uint8_t>(out, 0x33) = 0;
    at<float>(out, 0x20) = Clamp01(g(0x00948D20));
    at<int32_t>(out, 0x5C) = Ms(0x009498F0);
    static constexpr uint32_t kBlends[][2] = {{0x34, 0x00948420}, {0x38, 0x0094B398}, {0x44, 0x00947BB0},
                                              {0x48, 0x00947C40}, {0x40, 0x0094BED8}, {0x3C, 0x0094A850},
                                              {0x4C, 0x0094A730}, {0x50, 0x0094B0C8}, {0x54, 0x00948270},
                                              {0x58, 0x00948150}};
    for (const auto& blend : kBlends) at<float>(out, blend[0]) = Clamp01(g(blend[1]));
    at<int32_t>(out, 0x68) = title_global<int32_t>(0x0094C35C) != 0;
    at<int32_t>(out, 0x6C) = MsAtLeast1(0x00948B70);
    at<float>(out, 0x74) = g(0x0094B4B8);
    at<float>(out, 0x78) = g(0x00947B20);
    at<float>(out, 0x70) = g(0x0094C710);
}

// shell shock's view kick (0x00973a5c sideways, 0x00973a60 up): a smooth random wander through the kick table
// (0x0082f4a0, 2 floats a step; Catmull-Rom between steps) at params +0x04 steps a ms and params +0x08 strength,
// easing out (3 - 2 s) s s over the last params +0x00 ms
void CG_ShellShockViewKick(int32_t duration, uint32_t params, int32_t elapsed) {
    const int32_t remaining = Wrap(uint32_t(duration) - uint32_t(elapsed));
    if (remaining <= 0) {
        Call(kSetSceneCallback, {2, 0, 0});
        title_global<float>(0x00973A5C) = 0.0f;
        title_global<float>(0x00973A60) = 0.0f;
        return;
    }
    float s = g(0x0083EB20);
    const int32_t fade = at<int32_t>(params, 0x00);
    if (remaining < fade) s = float(remaining) / float(fade);
    const float twice = s * g(0x0083EBA8);
    float amplitude = g(0x0083EC9C) - twice;
    amplitude = amplitude * s;
    amplitude = amplitude * s;
    amplitude = amplitude * at<float>(params, 0x08);
    const float t = float(elapsed) * at<float>(params, 0x04);
    const int32_t whole = sse_cvtt(t);
    const float f = t - float(whole);
    const uint32_t step = (uint32_t(duration) * 0x3D + uint32_t(whole)) & 0x7F;
    const uint32_t table = 0x0082F4A0 + step * 8;
    for (uint32_t axis = 0; axis < 2; axis++) {
        const float p0 = at<float>(table, axis * 4);
        const float p1 = at<float>(table, 0x08 + axis * 4);
        const float p2 = at<float>(table, 0x10 + axis * 4);
        const float p3 = at<float>(table, 0x18 + axis * 4);
        const float c3 = ((p3 - p2) + p1) - p0;
        const float c2 = (p0 - p1) - c3;
        const float c3f = c3 * f;
        float v = c2 + c3f;
        v = v * f;
        v = v + (p2 - p0);
        v = v * f;
        v = v + p1;
        title_global<float>(0x00973A5C + axis * 4) = v * amplitude;
    }
}

// shell shock this frame, for a shock that started at start (0: none) and lasts duration ms: its sound, the screen's
// blur and blend, the view kick, and whether it is still on (0x00961770); outside it, all of them reset
void CG_UpdateShellShock(int32_t start, int32_t duration, uint32_t params) {
    const int32_t elapsed = Wrap(title_global<uint32_t>(0x0097253C) - uint32_t(start));
    if (start != 0 && elapsed >= 0 && elapsed <= duration) {
        CallReg(&X86Context::ebx, params, kUpdateShellShockSound, {uint32_t(elapsed), uint32_t(duration)});
        CG_ShellShockScreenParams(elapsed, params, duration);
        CG_ShellShockViewKick(duration, params, elapsed);
        title_global<uint32_t>(0x00961770) = elapsed < duration;
        return;
    }
    Call(kStopShellShockSound, {});
    title_global<float>(0x00973A58) = g(0x0083EB20);
    title_global<float>(0x00961778) = 0.0f;
    title_global<float>(0x0096177C) = 0.0f;
    Call(kSetSceneCallback, {2, 0, 0});
    title_global<float>(0x00973A5C) = 0.0f;
    title_global<float>(0x00973A60) = 0.0f;
    title_global<uint32_t>(0x00961770) = 0;
}

// a point given in view space (forward, left, up) to the world: turned by the view's angles and moved to the view's
// origin (0x00972bb0)
void CG_ViewToWorld(uint32_t v) {
    const float v0 = at<float>(v, 0), v1 = at<float>(v, 4), v2 = at<float>(v, 8);
    GuestArray<float, 9> axes({});
    ViewVectors(axes.addr());
    const auto axis = [&](int i) { return at<float>(axes.addr(), i * 4); };  // forward 0-2, right 3-5, up 6-8
    const float minus1 = 0.0f - v1;
    for (int i = 0; i < 3; i++) at<float>(v, i * 4) = g(0x00972BB0 + i * 4);
    for (int i = 0; i < 3; i++) {
        const float r = minus1 * axis(3 + i);
        const float u = axis(6 + i) * v2;
        const float f = axis(i) * v0;
        const float ru = r + u;
        const float ruf = ru + f;
        at<float>(v, i * 4) = ruf + at<float>(v, i * 4);
    }
}

// where the direction of the angles at 0x00972fa0 (pitch, yaw) falls on the 640x480 screen, from its middle (x to
// out_x, y to out_y); 0, 0 when it points behind the view
void CG_ProjectViewDirToScreen(uint32_t out_x, uint32_t out_y) {
    const float to_radians = g(0x0083EDD8);
    GuestArray<float, 4> sc({});  // sin yaw, cos yaw, sin pitch, cos pitch
    const float yaw = g(0x00972FA4) * to_radians;
    CallRegs(kSinCos, {{&X86Context::eax, sc.addr()}, {&X86Context::ecx, sc.addr() + 4}}, {Bits(yaw)});
    const float pitch = g(0x00972FA0) * to_radians;
    CallRegs(kSinCos, {{&X86Context::eax, sc.addr() + 8}, {&X86Context::ecx, sc.addr() + 12}}, {Bits(pitch)});
    const float sin_yaw = at<float>(sc.addr(), 0), cos_yaw = at<float>(sc.addr(), 4);
    const float sin_pitch = at<float>(sc.addr(), 8), cos_pitch = at<float>(sc.addr(), 12);
    const float dir1 = cos_pitch * sin_yaw;
    const float dir0 = cos_pitch * cos_yaw;
    const float dir2 = 0.0f - sin_pitch;
    const float d2 = g(0x00972BC8) * dir2;
    const float d1 = g(0x00972BC4) * dir1;
    const float d0 = g(0x00972BC0) * dir0;
    const float d21 = d2 + d1;
    const float depth = d21 + d0;
    if (0.0f >= depth || 0.0f >= g(0x00972BA0) || 0.0f >= g(0x00972BA4)) {
        at<float>(out_x, 0) = 0.0f;
        at<float>(out_y, 0) = 0.0f;
        return;
    }
    // x87: (axis row . dir) / (tan(fov * pi / 360) * depth) * -320 (x) or -240 (y)
    const auto project = [&](uint32_t row, uint32_t fov, uint32_t size) {
        double dot = X87(double(g(row + 8)) * double(dir2));
        dot = X87(dot + X87(double(g(row + 4)) * double(dir1)));
        dot = X87(dot + X87(double(g(row)) * double(dir0)));
        double t = std::tan(X87(double(g(fov)) * double(g(0x0083ECF0))));
        t = X87(t * double(depth));
        return float(X87(X87(dot / t) * double(g(size))));
    };
    at<float>(out_x, 0) = project(0x00972BCC, 0x00972BA0, 0x0083F084);
    at<float>(out_y, 0) = project(0x00972BD8, 0x00972BA4, 0x0083F080);
}

// angles given relative to the view turned into world angles: their axis (forward, left, up) times the view's axis
void CG_RotateAnglesByView(uint32_t angles) {
    GuestArray<float, 9> a1({});
    CallRegs(kAngleVectors, {{&X86Context::edi, a1.addr() + 12}, {&X86Context::esi, a1.addr() + 24}},
             {angles, a1.addr()});
    float w1[3], left1[3], u1[3];
    for (int i = 0; i < 3; i++) {
        w1[i] = at<float>(a1.addr(), i * 4);
        left1[i] = 0.0f - at<float>(a1.addr(), 12 + i * 4);
        u1[i] = at<float>(a1.addr(), 24 + i * 4);
    }
    GuestArray<float, 9> a2({});
    ViewVectors(a2.addr());
    float w2[3], l[3], u2[3];
    for (int i = 0; i < 3; i++) {
        w2[i] = at<float>(a2.addr(), i * 4);
        l[i] = 0.0f - at<float>(a2.addr(), 12 + i * 4);
        u2[i] = at<float>(a2.addr(), 24 + i * 4);
    }
    // each sum in the game's order
    const auto sum3 = [](float a, float b, float c) {
        const float ab = a + b;
        return ab + c;
    };
    GuestArray<float, 9> axis({});
    float* m = static_cast<float*>(kernel::HostPtr(axis.addr()));
    for (int k = 0; k < 3; k++) {
        m[k] = sum3(u2[k] * w1[2], w1[1] * l[k], w1[0] * w2[k]);
        m[3 + k] = k == 0 ? sum3(u2[0] * left1[2], l[0] * left1[1], w2[0] * left1[0])
                          : sum3(u2[k] * left1[2], w2[k] * left1[0], l[k] * left1[1]);
        m[6 + k] = k == 0 ? sum3(u1[2] * u2[0], u1[1] * l[0], u1[0] * w2[0])
                          : sum3(u1[2] * u2[k], u1[0] * w2[k], u1[1] * l[k]);
    }
    CallRegs(kAxisToAngles, {{&X86Context::eax, angles}, {&X86Context::ecx, axis.addr()}}, {});
}
float BobAmplitude(float speed, float cap);
double CG_BobCycleLateral(float cycle, float speed, float cap);

// the view bob's side to side at this point of the bob cycle
double CG_BobCycleVertical(float cycle, float speed, float cap) {
    const float amplitude = BobAmplitude(speed, cap);
    return X87(std::sin(double(cycle)) * double(amplitude));
}

// a step up (0x00972aec when, 0x00972ae8 how high) smoothed over 100 ms: the view starts low and rises
void CG_StepOffset() {
    const int32_t now = title_global<int32_t>(0x0097253C);
    const int32_t since = Wrap(uint32_t(now) - title_global<uint32_t>(0x00972AEC));
    if (since < 0) title_global<int32_t>(0x00972AEC) = now;
    if (since < 100) {
        const float left = float(100 - since) * g(0x00972AE8);
        title_global<float>(0x00972BB8) = g(0x00972BB8) - left * g(0x0083EB94);
    }
}

// Quake III's CG_OffsetFirstPersonView, as this game has it: the view's angles and origin (0x00972bf0, 0x00972bb0)
// moved by the gun kick, the damage kick, the eye height, the bob, the landing dip, a step and the lean
void CG_OffsetFirstPersonView() {
    const uint32_t next = title_global<uint32_t>(0x00971AAC);
    if (at<int32_t>(next, 0x34) >= 4) {  // dead: a fixed view
        title_global<float>(0x00972BF8) = g(0x0083EC84);
        title_global<float>(0x00972BF0) = g(0x0083EF14);
        title_global<float>(0x00972BF4) = float(at<int32_t>(next, 0x114));
        title_global<float>(0x00972BB8) = g(0x00972BB8) + g(0x009725FC);
        return;
    }
    Call(kUpdateGunKick, {});
    const float pitch = g(0x00972BF0) + g(0x00972F94);
    const float yaw = g(0x00972BF4) + g(0x00972F98);
    const float roll = g(0x00972BF8) + g(0x00972F9C);
    const float zoom = g(0x009725D8);
    const int32_t now = title_global<int32_t>(0x0097253C);
    const uint32_t weapon = title_global<uint32_t>(0x00972ACC);
    title_global<float>(0x00972BF0) = pitch;
    title_global<float>(0x00972BF4) = yaw;
    title_global<float>(0x00972BF8) = roll;

    // the damage kick (0x00972f80 pitch, 0x00972f84 roll): 100 ms in, 400 ms out, less while zoomed
    const int32_t damage_time = title_global<int32_t>(0x00972F60);
    if (damage_time) {
        const float one = g(0x0083EB20);
        const float half_zoom = zoom * g(0x0083EB24);
        float scale = one - half_zoom;
        if (!(zoom == 0.0f) && at<uint32_t>(weapon, 0x638)) scale = (half_zoom + one) * scale;
        const float d = float(Wrap(uint32_t(now) - uint32_t(damage_time)));
        const float in = g(0x0083EB90);
        const float two = g(0x0083EBA8);
        bool kick = true;
        float f = 0.0f;
        if (in > d) {
            const float k = d * g(0x0083EB94);
            f = (two - std::fabs(k)) * k;
        } else {
            const float out = (d - in) * g(0x0083F0E4);
            const float left = one - out;
            if (left > 0.0f) {
                const float u = one - left;
                const float eased = (two - std::fabs(u)) * u;
                f = one - eased;
            } else {
                kick = false;
            }
        }
        if (kick) {
            f = f * scale;
            const float p = g(0x00972F80) * f;
            title_global<float>(0x00972BF0) = p + pitch;
            const float r = g(0x00972F84) * f;
            title_global<float>(0x00972BF8) = r + roll;
        }
    }
    title_global<float>(0x00972BB8) = g(0x00972BB8) + g(0x009725FC);
    if (title_global<uint32_t>(0x00972610) & 0x6000) return;

    // the bob: the angles while zoomed with a weapon that bobs its sights (+0x648), the height, the side to side
    const float cycle = g(0x00973A80);
    const float speed = g(0x00973A84);
    if (!(zoom == 0.0f) && !(at<float>(weapon, 0x648) == 0.0f)) {
        const float cap = g(0x0083EF1C);
        double v = CG_BobCycleLateral(cycle, speed, cap);
        v = X87(v * double(g(0x009725D8)));
        v = X87(v * double(at<float>(weapon, 0x648)));
        title_global<float>(0x00972BF0) = float(X87(double(g(0x00972BF0)) - v));
        v = CG_BobCycleVertical(cycle, speed, cap);
        v = X87(v * double(g(0x009725D8)));
        v = X87(v * double(at<float>(weapon, 0x648)));
        title_global<float>(0x00972BF4) = float(X87(double(g(0x00972BF4)) - v));
    }
    const float cap = g(0x009492C0);
    title_global<float>(0x00972BB8) = float(X87(CG_BobCycleLateral(cycle, speed, cap) + double(g(0x00972BB8))));
    const float sway = float(X87(std::sin(double(g(0x00973A80))) * double(BobAmplitude(g(0x00973A84), cap))));
    GuestArray<float, 3> right({});
    CallRegs(kAnglesToRightFlat, {{&X86Context::edi, 0x00972BF0}, {&X86Context::esi, right.addr()}}, {});
    const float landed = float(Wrap(uint32_t(now) - title_global<uint32_t>(0x00972AF4)));
    for (uint32_t i = 0; i < 3; i++) {
        const double moved = X87(double(at<float>(right.addr(), i * 4)) * double(sway));
        title_global<float>(0x00972BB0 + i * 4) = float(X87(moved + double(g(0x00972BB0 + i * 4))));
    }

    // the landing dip (0x00972af0 deep, from 0x00972af4): 150 ms down, 300 ms back up
    if (0.0f > landed) title_global<int32_t>(0x00972AF4) = Wrap(uint32_t(now) - 450);
    if (g(0x0083EBF0) > landed) {
        const float down = landed * g(0x0083EF9C);
        const float dip = down * g(0x00972AF0);
        title_global<float>(0x00972BB8) = dip + g(0x00972BB8);
    } else if (g(0x0083EBA0) > landed) {
        const float up = (landed - g(0x0083EBF0)) * g(0x0083EC20);
        const float left = g(0x0083EB20) - up;
        const float dip = left * g(0x00972AF0);
        title_global<float>(0x00972BB8) = dip + g(0x00972BB8);
    }
    CG_StepOffset();

    // the lean, and never below the player's origin + 8
    GuestArray<float, 3> position({g(0x00972BB0), g(0x00972BB4), g(0x00972BB8)});
    t_ctx->xmm[1].f[0] = g(0x0097259C);
    CallReg(&X86Context::esi, position.addr(), kAddLeanToPosition,
            {title_global<uint32_t>(0x00972BF4), Bits(16.0f), Bits(20.0f)});
    title_global<float>(0x00972BB0) = at<float>(position.addr(), 0);
    title_global<float>(0x00972BB4) = at<float>(position.addr(), 4);
    const float floor = g(0x00972558) + g(0x0083ED78);
    const float z = at<float>(position.addr(), 8);
    title_global<float>(0x00972BB8) = floor > z ? floor : z;
}

// the view axis (0x00972bc0, 3 rows) tilted by the shell shock's tilt (0x00973a5c sideways, 0x00973a60 up): a frame
// built from the direction (1, x, y) and the up axis, turned into the view's axis
void CG_TiltViewAxis() {
    const float kx = g(0x00973A5C);
    const float ky = g(0x00973A60);
    if (kx == 0.0f && ky == 0.0f) return;
    const float one = g(0x0083EB20);
    const float zero = 0.0f;
    // a: the tilted forward, made unit length
    float a0 = one, a1 = kx, a2 = ky;
    const float yy = ky * ky;
    const float xx = kx * kx;
    const float sum = yy + xx;
    float length = CrtSqrt(sum + one);
    if (!(length == g(0x0083EAFC))) {
        const float inverse = one / length;
        a0 = inverse;
        a1 = inverse * kx;
        a2 = inverse * ky;
    }
    // b: a crossed with up (0, 0, 1), with its products by zero kept (they matter for infinities), made unit length
    const float a2z = a2 * zero;
    float b0 = a2z - a1;
    float b1 = a0 - a2z;
    const float a1z = a1 * zero;
    const float a0z = a0 * zero;
    float b2 = a1z - a0z;
    const float b22 = b2 * b2;
    const float b11 = b1 * b1;
    const float b00 = b0 * b0;
    const float s2 = b22 + b11;
    length = CrtSqrt(s2 + b00);
    if (!(length == g(0x0083EAFC))) {
        const float inverse = one / length;
        b1 = b1 * inverse;
        b0 = b0 * inverse;
        b2 = b2 * inverse;
    }
    // c: b crossed with a
    const auto minus = [](float p, float q) { return p - q; };
    const float c0 = minus(b2 * a1, b1 * a2);
    const float c1 = minus(b0 * a2, b2 * a0);
    const float c2 = minus(b1 * a0, b0 * a1);
    float m[9];
    std::memcpy(m, kernel::HostPtr(0x00972BC0), sizeof m);
    const float rows[3][3] = {{a0, a1, a2}, {b0, b1, b2}, {c0, c1, c2}};
    for (int r = 0; r < 3; r++) {
        for (int k = 0; k < 3; k++) {
            const float p2 = m[6 + k] * rows[r][2];
            const float p1 = m[3 + k] * rows[r][1];
            const float p0 = m[k] * rows[r][0];
            const float s = p2 + p1;
            title_global<float>(0x00972BC0 + (r * 3 + k) * 4) = s + p0;
        }
    }
}

// a camera shake's strength now at the view (+0x1c) and over time (+0x20): it fades with the time since it started
// (+0x00) over its duration (+0x08) and with the distance from its origin (+0x10) over its radius (+0x0c); false
// when it has not started or has ended
bool CG_CalcCameraShakeSlot(uint32_t shake) {
    if (!title_global<uint32_t>(0x009496B4)) return false;
    const int32_t elapsed = Wrap(title_global<uint32_t>(0x0097253C) - at<uint32_t>(shake, 0));
    if (elapsed < 0) return false;
    const float t = float(elapsed);
    if (t >= at<float>(shake, 0x08)) return false;
    const float dx = at<float>(shake, 0x10) - g(0x00972BB0);
    const float dy = at<float>(shake, 0x14) - g(0x00972BB4);
    const float dz = at<float>(shake, 0x18) - g(0x00972BB8);
    const float xx = dx * dx;
    const float yy = dy * dy;
    const float zz = dz * dz;
    const float xy = xx + yy;
    const float length2 = xy + zz;
    float distance = length2;
    if (!(length2 == 0.0f || length2 != length2)) {
        // the game's sqrt by rsqrtss and one Newton step; the recompiled rsqrtss is exact, and so is this one
        const float r = 1.0f / std::sqrt(length2);
        const float lr = length2 * r;
        const float lrr = lr * r;
        const float step = g(0x0082E660) - lrr;  // 3 - l r r
        const float half = step * lr;
        distance = half * g(0x0082E670);  // / 2
    }
    const float one = g(0x0083EB20);
    const float near = distance / at<float>(shake, 0x0C);
    const float done = t / at<float>(shake, 0x08);
    const float falloff = one - near;
    const float left = one - done;
    const float time_part = left * at<float>(shake, 0x04);
    at<float>(shake, 0x1C) = falloff >= g(0x0083EAFC) ? time_part * falloff : falloff / time_part;
    at<float>(shake, 0x20) = time_part;
    return true;
}

// this frame's camera shake: the strongest shake now (or the scripts' earthquake at 0x009730a0), at most 1, moves
// the view's origin (0x00972bb0) at random and swings its angles (0x00972bf0) on three sine waves; with no shake a
// new random phase (0x0097309c) is picked
void CG_ShakeCamera() {
    if (title_global<uint32_t>(0x0094C7A4) || !title_global<uint32_t>(0x009496B4)) return;
    const float time = float(title_global<int32_t>(0x0097253C)) * g(0x0083F07C);
    float scale = 0.0f;
    for (uint32_t shake = kShakes; shake < kShakes + 4 * 0x24; shake += 0x24) {
        if (CG_CalcCameraShakeSlot(shake) && at<float>(shake, 0x04) > scale) scale = at<float>(shake, 0x1C);
    }
    if (g(0x009730A0) > scale) scale = g(0x009730A0);
    if (!(0.0f < scale || scale != scale)) {
        title_global<float>(0x0097309C) = Random() * g(0x0083ED00);
        return;
    }
    const float one = g(0x0083EB20);
    if (scale > one) scale = one;
    const float amplitude = scale * g(0x0083ECA0);
    float offset[3];
    for (float& o : offset) o = Random() * amplitude;
    for (int i = 0; i < 3; i++) title_global<float>(0x00972BB0 + i * 4) = g(0x00972BB0 + i * 4) + offset[i];
    // x87: sin(time * speed + phase) * scale * scale * size, added to each angle
    static constexpr uint32_t kWaves[3][2] = {{0x0083F078, 0x0083EB00}, {0x0083F074, 0x0083EBB8},
                                              {0x0083F070, 0x0083EB98}};
    for (int i = 0; i < 3; i++) {
        double v = X87(double(time) * double(g(kWaves[i][0])));
        v = X87(v + double(g(0x0097309C)));
        v = std::sin(v);
        v = X87(v * double(scale));
        v = X87(v * double(scale));
        v = X87(v * double(g(kWaves[i][1])));
        v = X87(v + double(g(0x00972BF0 + i * 4)));
        title_global<float>(0x00972BF0 + i * 4) = float(v);
    }
}

// shell shock's screen blend (0x00973a58) and the two blurs (0x00961778, 0x0096177c) from the shell shock parameters:
// full strength until the last +0x6c ms of duration, then easing back to none; nothing without +0x68
void CG_ShellShockScreenParams(int32_t elapsed, uint32_t params, int32_t duration) {
    float& blend = title_global<float>(0x00973A58);
    float& blur0 = title_global<float>(0x00961778);
    float& blur1 = title_global<float>(0x0096177C);
    const auto full = [&] {
        blend = at<float>(params, 0x70);
        blur0 = at<float>(params, 0x74);
        blur1 = at<float>(params, 0x78);
    };
    const int32_t remaining = Wrap(uint32_t(duration) - uint32_t(elapsed));
    const int32_t fade = at<int32_t>(params, 0x6C);
    if (at<uint32_t>(params, 0x68) && remaining >= fade) return full();
    if (!at<uint32_t>(params, 0x68) || remaining <= 0) {
        blend = g(0x0083EB20);
        blur0 = 0.0f;
        blur1 = 0.0f;
        return;
    }
    const float f = float(remaining) / float(fade);
    const float one = g(0x0083EB20);
    if (f == one) return full();
    const float eased = (at<float>(params, 0x70) - one) * f;
    blend = eased + one;
    const float inverse = one / f;
    blur0 = at<float>(params, 0x74) * inverse;
    blur1 = at<float>(params, 0x78) * inverse;
}

// a new camera shake at origin: {start, scale, duration, radius, origin, strength, ...}; it takes a free slot (not
// started yet or finished), else the weakest one if that is weaker than this shake
void CG_StartShakeCamera(uint32_t origin, float scale, int32_t duration, float radius) {
    if (0.0f >= scale) return;
    if (!title_global<uint32_t>(0x009496B4)) return;
    const int32_t now = title_global<int32_t>(0x0097253C);
    GuestArray<uint32_t, 9> shake({uint32_t(now), Bits(scale), Bits(float(duration)), Bits(radius),
                                   at<uint32_t>(origin, 0), at<uint32_t>(origin, 4), at<uint32_t>(origin, 8)});
    CG_CalcCameraShakeSlot(shake.addr());
    int32_t slot = 0;
    for (; slot < 4; slot++) {
        const uint32_t s = kShakes + slot * 0x24;
        const int32_t start = at<int32_t>(s, 0);
        if (start > now) break;
        const float end = float(start) + at<float>(s, 8);
        if (float(now) >= end) break;
    }
    if (slot == 4) {
        float strength = at<float>(shake.addr(), 0x1C);
        for (int32_t i = 0; i < 3; i++) {
            const float other = at<float>(kShakes + i * 0x24, 0x1C);
            if (strength > other) {
                strength = other;
                slot = i;
            }
        }
        if (strength > at<float>(kShakes + 3 * 0x24, 0x1C))
            slot = 3;
        else if (slot == 4)
            return;
    }
    std::memcpy(kernel::HostPtr(kShakes + slot * 0x24), kernel::HostPtr(shake.addr()), 0x24);
}


// the gun's turn as the player moves: a target from the speed over the stance's threshold (weapon +0x56c standing,
// +0x570 crouched, +0x574 prone, plus a cvar) times the stance's weights and the cvars, less while zoomed; the
// current turn (0x00972ac0) follows it, and is added to out
void CG_CalcGunRotOffset(uint32_t out) {
    const uint32_t flags = title_global<uint32_t>(0x0097257C);
    const uint32_t weapon = title_global<uint32_t>(0x00972ACC);
    const bool prone = flags & 1, crouched = flags & 2;
    const float threshold = at<float>(weapon, prone ? 0x574 : crouched ? 0x570 : 0x56C) + g(0x0094C088);
    float target[3] = {0.0f, 0.0f, 0.0f};
    float f;
    if (GunSwayFraction(threshold, f)) {
        const uint32_t weights = prone ? 0x53C : crouched ? 0x518 : 0x4F4;
        static constexpr uint32_t kCvars[3] = {0x0094B8A8, 0x0094ACD0, 0x009497D0};
        for (uint32_t i = 0; i < 3; i++) {
            const float w = at<float>(weapon, weights + i * 4) * f;
            const float c = g(kCvars[i]) * f;
            target[i] = c + w;
        }
    }
    const float zoom = g(0x009725D8);
    if (!(zoom == 0.0f)) {
        const float s = g(0x0083EB20) - zoom;
        for (float& t : target) t = s * t;
    }
    ApproachGunOffset(0x00972AC0, target, 0x560, 0x564, 0x00948930);
    AddGunOffset(out, 0x00972AC0);
}

// the same for the gun's place (0x00972ab4): thresholds +0x550 to +0x55c (also prone-crouched, flag 0x10000), and a
// fixed offset of the stance (+0x500 or +0x524, plus cvars) for two of the stances
void CG_CalcGunMoveOffset(uint32_t out) {
    const uint32_t flags = title_global<uint32_t>(0x0097257C);
    const uint32_t weapon = title_global<uint32_t>(0x00972ACC);
    const bool low = flags & 0x10000, prone = flags & 1, crouched = flags & 2;
    const float threshold =
        at<float>(weapon, low ? 0x550 : prone ? 0x55C : crouched ? 0x558 : 0x554) + g(0x00948E40);
    float target[3] = {0.0f, 0.0f, 0.0f};
    float f;
    if (GunSwayFraction(threshold, f)) {
        const uint32_t weights = low ? 0x4D0 : prone ? 0x530 : crouched ? 0x50C : 0x4E8;
        static constexpr uint32_t kCvars[3] = {0x0094B428, 0x0094B278, 0x0094C560};
        for (uint32_t i = 0; i < 3; i++) {
            const float w = at<float>(weapon, weights + i * 4) * f;
            const float c = g(kCvars[i]) * f;
            target[i] = c + w;
        }
    }
    const int32_t stance = title_global<int32_t>(0x009725F8);
    uint32_t offset = 0;
    if (stance == title_global<int32_t>(0x00972974))
        offset = 0x500;
    else if (stance == title_global<int32_t>(0x00972970))
        offset = 0x524;
    if (offset) {
        static constexpr uint32_t kCvars[3] = {0x0094C950, 0x0094AF10, 0x00948ED0};
        for (uint32_t i = 0; i < 3; i++) {
            const float o = at<float>(weapon, offset + i * 4) + target[i];
            target[i] = g(kCvars[i]) + o;
        }
    }
    ApproachGunOffset(0x00972AB4, target, 0x548, 0x54C, 0x0094A2A0);
    AddGunOffset(out, 0x00972AB4);
}

// CG_CalcGunMoveOffset on its own, kept at 0x00972a98 and added to origin
void CG_AddGunMoveOffset(uint32_t origin) {
    GuestArray<float, 3> offset({0.0f, 0.0f, 0.0f});
    CG_CalcGunMoveOffset(offset.addr());
    for (uint32_t i = 0; i < 3; i++) {
        const float o = at<float>(offset.addr(), i * 4);
        title_global<float>(0x00972A98 + i * 4) = o;
        at<float>(origin, i * 4) = at<float>(origin, i * 4) + o;
    }
}

// the gun kick's springs (angles 0x00972f94, velocities 0x00972f88) stepped in pieces of at most 5 ms of the frame:
// pushed back towards 0 (harder while zoomed in with an aim weapon), slowed when moving back, stopped at 0 when they
// cross it and held to the kick's largest angle
void CG_UpdateGunKick() {
    int32_t left = title_global<int32_t>(0x00972534);
    if (left <= 0) return;
    do {
        const int32_t ms = left > 5 ? 5 : left;
        const float dt = float(ms) * g(0x0083EB4C);
        for (uint32_t i = 0; i < 3; i++) {
            float& angle = title_global<float>(0x00972F94 + i * 4);
            float& velocity = title_global<float>(0x00972F88 + i * 4);
            if (!(angle == 0.0f)) {
                const float k = angle > 0.0f ? g(0x0083EB34) : g(0x0083EB20);
                float push;
                if (title_global<uint32_t>(0x009725D0)) {
                    const uint32_t weapon = title_global<uint32_t>(0x00972ACC);
                    push = at<float>(weapon, g(0x009725D8) > g(0x0083EB24) ? 0x7AC : 0x7F4) * k;
                } else {
                    push = k * g(0x0083ED18);
                }
                push = push * dt;
                velocity = push + velocity;
            } else if (velocity == 0.0f) {
                continue;
            }
            float d = velocity * dt;
            if (0.0f > angle * d) d = d * g(0x0083ED14);
            const float old = angle;
            const float moved = old + d;
            if (!(old * moved >= 0.0f)) {  // crossed 0
                angle = 0.0f;
                velocity = 0.0f;
                continue;
            }
            angle = moved;
            if (!(moved == 0.0f)) {
                if (!(std::fabs(moved) > g(0x0083EB98))) continue;
                angle = moved > 0.0f ? g(0x0083EB98) : g(0x0083ED10);
            }
            velocity = 0.0f;
        }
        left -= 5;
    } while (left > 0);
}

// with an aim weapon, how far the gun's origin is from the view's (0x00972bb0) times the zoom, kept at 0x00972fa8
void CG_StoreGunOffsetFromView(uint32_t origin) {
    if (!HasAds()) {
        for (uint32_t i = 0; i < 3; i++) title_global<float>(0x00972FA8 + i * 4) = 0.0f;
        return;
    }
    const float zoom = g(0x009725D8);
    for (uint32_t i = 0; i < 3; i++) {
        float v = 0.0f;
        if (!(zoom == 0.0f)) {
            v = at<float>(origin, i * 4) - g(0x00972BB0 + i * 4);
            v = v * zoom;
        }
        title_global<float>(0x00972FA8 + i * 4) = v;
    }
}

// with an aim weapon, the weapon's lag spring (angles 0x00972fb4, velocities 0x00972fc0, pitch and yaw) stepped in
// pieces of at most 5 ms, its constants blended between hip (+0x7d4..) and zoomed (+0x78c..) by the zoom; the
// spring's angles are added to angles
void CG_UpdateWeaponLag(uint32_t angles) {
    if (!HasAds()) return;
    const float zoom = g(0x009725D8);
    const uint32_t weapon = title_global<uint32_t>(0x00972ACC);
    const auto blend = [&](uint32_t zoomed, uint32_t hip) {
        const float d = at<float>(weapon, zoomed) - at<float>(weapon, hip);
        const float z = d * zoom;
        return z + at<float>(weapon, hip);
    };
    const float push = blend(0x78C, 0x7D4);
    const float limit = blend(0x790, 0x7D8);
    const float damp = blend(0x794, 0x7DC);
    const float friction = blend(0x798, 0x7E0);
    int32_t left = title_global<int32_t>(0x00972534);
    while (left > 0) {
        int32_t ms;
        if (left > 5) {
            ms = 5;
            left -= 5;
        } else {
            ms = left;
            left = 0;
        }
        const float dt = float(ms) * g(0x0083EB4C);
        const bool settled0 = WeaponLagAxis(title_global<float>(0x00972FB4), title_global<float>(0x00972FC0),
                                            at<float>(weapon, 0x690), dt, push, damp, limit, friction);
        const bool settled1 = WeaponLagAxis(title_global<float>(0x00972FB8), title_global<float>(0x00972FC4),
                                            at<float>(weapon, 0x694), dt, push, damp, limit, friction);
        if (settled0 && settled1) break;
    }
    at<float>(angles, 0) = at<float>(angles, 0) + g(0x00972FB4);
    at<float>(angles, 4) = g(0x00972FB8) + at<float>(angles, 4);
    at<float>(angles, 8) = g(0x00972FBC) + at<float>(angles, 8);
}

// with an aim weapon, the gun's pitch while aiming (weapon +0x770 times the zoom; 0x00972a70 the last zoom, and
// 0x00972a74 whether it was zooming in, set again at each end of the zoom), plus CG_CalcGunRotOffset; kept at
// 0x00972aa4 and added to angles
void CG_AddAdsGunOffset(uint32_t angles) {
    GuestArray<float, 3> offset({0.0f, 0.0f, 0.0f});
    if (HasAds()) {
        const float zoom = g(0x009725D8);
        if (!(zoom == g(0x0083EB20)) && !(zoom == 0.0f)) {
            const float last = g(0x00972A70);
            uint32_t in;
            if (zoom == last)
                in = title_global<uint32_t>(0x00972A74);
            else
                in = zoom >= last ? 1 : 0;
            if (last == g(0x0083EB20) || last == 0.0f) {
                title_global<uint32_t>(0x00972A74) = in;
                title_global<float>(0x00972A78) = 0.0f;
            }
        }
        title_global<float>(0x00972A70) = zoom;
        at<float>(offset.addr(), 0) = at<float>(title_global<uint32_t>(0x00972ACC), 0x770) * zoom;
    }
    CG_CalcGunRotOffset(offset.addr());
    for (uint32_t i = 0; i < 3; i++) {
        const float o = at<float>(offset.addr(), i * 4);
        title_global<float>(0x00972AA4 + i * 4) = o;
        at<float>(angles, i * 4) = at<float>(angles, i * 4) + o;
    }
}

// the weapon's idle sway: three sine waves of the time added to angles, their size the weapon's (+0x684, or blended
// to +0x680 by the zoom with an aim weapon) times the stance's scale (0x00972ab0, moving towards +0x688 crouched,
// +0x68c prone, else 1)
void CG_AddWeaponIdleSway(uint32_t angles) {
    const uint32_t weapon = title_global<uint32_t>(0x00972ACC);
    float size;
    if (HasAds()) {
        const float d = at<float>(weapon, 0x680) - at<float>(weapon, 0x684);
        const float z = d * g(0x009725D8);
        size = z + at<float>(weapon, 0x684);
    } else {
        size = at<float>(weapon, 0x684);
        if (size == g(0x0083EAFC)) size = g(0x0083EE48);
    }
    const uint8_t flags = title_global<uint8_t>(0x0097257C);
    const float target = flags & 1 ? at<float>(weapon, 0x68C) : flags & 2 ? at<float>(weapon, 0x688) : g(0x0083EB20);
    const float scale = g(0x00972AB0);
    if (!(target == scale)) {
        const float step = float(title_global<int32_t>(0x00972534)) * g(0x0083EE44);
        if (target > scale) {
            const float moved = step + scale;
            title_global<float>(0x00972AB0) = moved;
            if (moved > target) title_global<float>(0x00972AB0) = target;
        } else {
            const float moved = scale - step;
            title_global<float>(0x00972AB0) = moved;
            if (target > moved) title_global<float>(0x00972AB0) = target;
        }
    }
    // x87: sin(time * speed) * scale * size * amount, added to each angle (roll, yaw, pitch)
    const double amplitude = X87(double(g(0x00972AB0)) * double(size));
    const double now = double(title_global<int32_t>(0x0097253C));
    static constexpr uint32_t kWaves[3][3] = {{8, 0x0083EE44, 0x0083ED7C}, {4, 0x0083EE40, 0x0083EB94},
                                              {0, 0x0083EB4C, 0x0083EB94}};
    for (const auto& wave : kWaves) {
        double v = X87(now * double(g(wave[1])));
        v = std::sin(v);
        v = X87(v * amplitude);
        v = X87(v * double(g(wave[2])));
        v = X87(v + double(at<float>(angles, wave[0])));
        at<float>(angles, wave[0]) = float(v);
    }
}

// the view weapon's sway: the view's turn since the last frame (0x00972c00 the angles then), at most the weapon's
// limit, gives the lag (0x00972c24, 0x00972c28) and sway angles (0x00972c10, 0x00972c14) the weapon follows at its
// rate; the weapon's values are blended to the zoomed ones by the zoom and scaled up for a while after a weapon change
void CG_CalcWeaponSway() {
    const uint32_t def = WeaponDef();
    const float zoom = g(0x009725D8);
    const float one = g(0x0083EB20);
    const int32_t left = Wrap(title_global<uint32_t>(0x00973A50) - title_global<uint32_t>(0x0097253C) +
                              title_global<uint32_t>(0x00973A4C));
    float ease = 0.0f;
    if (left > 0) {
        const int32_t total = at<int32_t>(title_global<uint32_t>(0x00973A48), 0);
        float f = one;
        if (left < total) f = float(left) / float(total);
        const float twice = f * g(0x0083EBA8);
        ease = g(0x0083EC9C) - twice;
        ease = ease * f;
        ease = ease * f;
    }
    float scale = at<float>(def, 0x6B0) - one;
    scale = scale * ease;
    scale = scale + one;
    // limit, rate, sway pitch, sway yaw, lag yaw, lag pitch; zoomed values 0x1c further
    float p[6];
    if (at<uint32_t>(def, 0x6DC)) {
        if (zoom > g(0x0083EAFC) && at<uint32_t>(def, 0x638)) return;
        for (uint32_t k = 0; k < 6; k++) {
            const float lo = at<float>(def, 0x698 + k * 4);
            const float d = at<float>(def, 0x6B4 + k * 4) - lo;
            const float z = d * zoom;
            p[k] = z + lo;
        }
    } else {
        for (uint32_t k = 0; k < 6; k++) p[k] = at<float>(def, 0x698 + k * 4);
    }
    for (uint32_t k = 2; k < 6; k++) p[k] = p[k] * scale;
    GuestArray<float, 3> delta({});
    CallRegs(kAnglesSubtract, {{&X86Context::esi, 0x00972C00}, {&X86Context::edi, 0x00972BF0}}, {delta.addr()});
    const float least = 0.0f - p[0];
    const auto clamp = [&](float d) {
        if (least > d) return least;
        if (d > p[0]) return p[0];
        return d;
    };
    const float pitch = clamp(at<float>(delta.addr(), 0));
    const float yaw = clamp(at<float>(delta.addr(), 4));
    const float dt = float(title_global<int32_t>(0x00972534)) * g(0x0083EB4C);
    // value follows target by dt * rate of the way, unless it is close or that would overshoot: then it is there
    const auto follow = [&](float target, float value) {
        const float diff = target - value;
        float step = dt * diff;
        step = step * p[1];
        if (std::fabs(diff) > g(0x0083EB88) && !(std::fabs(step) > std::fabs(diff))) return value + step;
        return target;
    };
    title_global<float>(0x00972C24) = follow(yaw * p[4], g(0x00972C24));
    title_global<float>(0x00972C28) = follow(pitch * p[5], g(0x00972C28));
    const float half_turn = g(0x0083EB60);
    float sway_pitch = pitch * p[2];
    float sway_yaw = yaw * p[3];
    const float last_pitch = g(0x00972C10);
    while (sway_pitch - last_pitch > half_turn) sway_pitch = sway_pitch - g(0x0083EBCC);
    const float last_yaw = g(0x00972C14);
    while (sway_yaw - last_yaw > half_turn) sway_yaw = sway_yaw - g(0x0083EBCC);
    sway_pitch = follow(sway_pitch, last_pitch);
    sway_yaw = follow(sway_yaw, last_yaw);
    // stored as 16-bit angles, -180 to 180
    const auto quantize = [&](float a) {
        const int32_t short_angle = sse_cvtt(a * g(0x0083EBD8)) & 0xFFFF;
        float q = float(short_angle) * g(0x0083EBD4);
        if (q > half_turn) q = q - g(0x0083EBCC);
        return q;
    };
    title_global<float>(0x00972C10) = quantize(sway_pitch);
    title_global<float>(0x00972C14) = quantize(sway_yaw);
    for (uint32_t i = 0; i < 3; i++) title_global<float>(0x00972C00 + i * 4) = g(0x00972BF0 + i * 4);
}

// the shell shock's sound undone: the sound mix reset, the default reverb (I3DL2 "generic") back, and its two
// looping sounds (0x00973a68, 0x00973a6c) stopped
void CG_StopShellShockSound() {
    Call(0x000C53B0, {});
    GuestArray<uint32_t, 12> reverb({uint32_t(-1000), uint32_t(-100), Bits(0.0f), title_global<uint32_t>(0x0083EC58),
                                     title_global<uint32_t>(0x0083EC54), uint32_t(-2602),
                                     title_global<uint32_t>(0x0083EC38), 200, title_global<uint32_t>(0x0083EC34),
                                     title_global<uint32_t>(0x0083EB90), title_global<uint32_t>(0x0083EB90),
                                     title_global<uint32_t>(0x0083EC28)});
    Call(0x000C72F0, {reverb.addr()});
    if (title_global<uint32_t>(0x00973A54)) title_global<uint32_t>(0x00973A54) = 0;
    // as the game has it: with no second sound the first one is stopped again
    uint32_t sound = 0;
    const uint32_t first = title_global<uint32_t>(0x00973A68);
    if (first) sound = SoundObject(first);
    if (sound) CallRegs(0x002C3400, {{&X86Context::edi, sound}, {&X86Context::esi, sound}}, {});
    const uint32_t second = title_global<uint32_t>(0x00973A6C);
    title_global<uint32_t>(0x00973A68) = 0;
    if (second) sound = SoundObject(second);
    if (sound) CallRegs(0x002C3400, {{&X86Context::edi, sound}, {&X86Context::esi, sound}}, {});
    title_global<uint32_t>(0x00973A6C) = 0;
}

// the view's origin (0x00972bb0) moved distance along its forward axis (0x00972bc0), and the view's pitch made the
// pitch of the view's forward stretched by 0x008fef74 (an inlined atan2 in the game's own series); the length it
// finds is left in the argument's slot (at least 1)
void CG_OffsetViewForward(uint32_t slot) {
    const float distance = at<float>(slot, 0);
    GuestArray<float, 9> vectors({});
    ViewVectors(vectors.addr());
    const float stretch = g(0x008FEF74);
    float origin[3], d[3];
    for (uint32_t i = 0; i < 3; i++) {
        const float moved = g(0x00972BC0 + i * 4) * distance;
        origin[i] = moved + g(0x00972BB0 + i * 4);
        const float f = stretch * at<float>(vectors.addr(), i * 4);
        const float o = f + origin[i];
        d[i] = o - origin[i];
    }
    const double d11 = X87(double(d[1]) * double(d[1]));
    const double d00 = X87(double(d[0]) * double(d[0]));
    for (uint32_t i = 0; i < 3; i++) title_global<float>(0x00972BB0 + i * 4) = origin[i];
    float length = float(CrtSqrtX87(X87(d11 + d00)));
    at<float>(slot, 0) = length;
    if (g(0x0083EB20) > length) at<float>(slot, 0) = length = g(0x0083EB20);
    title_global<float>(0x00972BF0) = Atan2Crt(d[2], length) * g(0x0083F0E0);
}

// in a vehicle (0x009729bc its angles), its turn since the last frame (its axis then at 0x008fef7c, by columns)
// carried into the view: the view's angles (0x009725ec) turned by it, less the delta angles (0x009725a4, 16-bit) into
// 0x00961798, and the roll (0x009725f4) of the view turned by the vehicle's axis; out of one (or not playing) the
// axis is only kept, and the next turn starts again from it (0x008fef78)
void CG_ApplyVehicleTurnToView() {
    GuestArray<float, 12> vehicle({});  // forward, left, up, right
    const uint32_t v = vehicle.addr();
    CallRegs(kAngleVectors, {{&X86Context::edi, v + 36}, {&X86Context::esi, v + 24}}, {0x009729BC, v});
    float F[3], L[3], U[3];
    for (uint32_t i = 0; i < 3; i++) {
        F[i] = at<float>(v, i * 4);
        U[i] = at<float>(v, 24 + i * 4);
        L[i] = 0.0f - at<float>(v, 36 + i * 4);
    }
    const auto keep = [&] {  // the axis by columns: row i is forward[i], left[i], up[i]
        for (uint32_t i = 0; i < 3; i++) {
            title_global<float>(0x008FEF7C + i * 12) = F[i];
            title_global<float>(0x008FEF80 + i * 12) = L[i];
            title_global<float>(0x008FEF84 + i * 12) = U[i];
        }
    };
    const bool still = g(0x009729BC) == 0.0f && g(0x009729C0) == 0.0f && g(0x009729C4) == 0.0f;
    if (still || title_global<int32_t>(0x00972574) != 1 || (title_global<uint32_t>(0x00972610) & 0x106000)) {
        title_global<uint32_t>(0x008FEF78) = 1;
        keep();
        return;
    }
    if (title_global<uint32_t>(0x008FEF78)) {
        keep();
        title_global<uint32_t>(0x008FEF78) = 0;
    }
    // m: the new axis by the last one (row r of the last axis times the new vectors), each sum in the game's order
    const auto sum3 = [](float a, float b, float c) {
        const float ab = a + b;
        return ab + c;
    };
    float m[9];
    for (uint32_t r = 0; r < 3; r++) {
        const float c0 = g(0x008FEF7C + r * 12), c1 = g(0x008FEF80 + r * 12), c2 = g(0x008FEF84 + r * 12);
        m[r * 3] = sum3(c2 * U[0], c1 * L[0], c0 * F[0]);
        for (uint32_t k = 1; k < 3; k++) m[r * 3 + k] = sum3(c2 * U[k], c0 * F[k], c1 * L[k]);
    }
    keep();
    GuestArray<float, 12> view({});  // forward, left, up, right
    const uint32_t w = view.addr();
    CallRegs(kAngleVectors, {{&X86Context::edi, w + 36}, {&X86Context::esi, w + 24}}, {0x009725EC, w});
    float vec[3][3];  // forward, left, up of the view
    for (uint32_t i = 0; i < 3; i++) {
        vec[0][i] = at<float>(w, i * 4);
        vec[1][i] = 0.0f - at<float>(w, 36 + i * 4);
        vec[2][i] = at<float>(w, 24 + i * 4);
    }
    GuestArray<float, 9> axis({});
    GuestArray<float, 3> angles({});
    for (uint32_t r = 0; r < 3; r++) {
        for (uint32_t k = 0; k < 3; k++)
            at<float>(axis.addr(), (r * 3 + k) * 4) =
                sum3(vec[r][2] * m[6 + k], vec[r][1] * m[3 + k], vec[r][0] * m[k]);
    }
    CallRegs(kAxisToAngles, {{&X86Context::eax, angles.addr()}, {&X86Context::ecx, axis.addr()}}, {});
    const float to_degrees = g(0x0083EBD4);
    const float pitch = at<float>(angles.addr(), 0), yaw = at<float>(angles.addr(), 4);
    title_global<float>(0x009725EC) = pitch;
    title_global<float>(0x009725F0) = yaw;
    const float d0 = float(title_global<int32_t>(0x009725A4)) * to_degrees;
    const float d1 = float(title_global<int32_t>(0x009725A8)) * to_degrees;
    const float d2 = float(title_global<int32_t>(0x009725AC)) * to_degrees;
    title_global<float>(0x009617A0) = g(0x009725F4) - d2;
    title_global<float>(0x00961798) = pitch - d0;
    title_global<float>(0x0096179C) = yaw - d1;
    // the view's vectors by the vehicle's axis: its roll, negated, is the view's roll
    const float* W[3] = {F, L, U};
    for (uint32_t r = 0; r < 3; r++) {
        for (uint32_t k = 0; k < 3; k++)
            at<float>(axis.addr(), (r * 3 + k) * 4) =
                sum3(vec[r][2] * W[k][2], vec[r][1] * W[k][1], vec[r][0] * W[k][0]);
    }
    CallRegs(kAxisToAngles, {{&X86Context::eax, angles.addr()}, {&X86Context::ecx, axis.addr()}}, {});
    title_global<float>(0x009725F4) = 0.0f - at<float>(angles.addr(), 8);
}

// the cube map capture's view (CG_DrawActiveFrame's arguments: the face 0x00971a8c, 1 to 6, and the size
// 0x00971a90): a square of size + 2 at the corner, its field of view from atan2(size, size + 2) in the game's inlined
// series (x87 square roots this time), the player's eye as the origin and the face's axis
void CG_CalcCubemapViewValues() {
    const int32_t n = title_global<int32_t>(0x00971A90);
    const float size = float(n);
    const float wide = size + g(0x0083EBA8);
    title_global<int32_t>(0x00972B90) = 0;
    title_global<int32_t>(0x00972B94) = 0;
    title_global<int32_t>(0x00972B98) = n + 2;
    title_global<int32_t>(0x00972B9C) = n + 2;
    const float angle = Atan2X87(wide, size);
    const double fov = X87(double(angle) * title_global<double>(0x0083EFC0));  // a double constant
    title_global<float>(0x00972BA0) = float(fov);
    title_global<float>(0x00972BA4) = float(fov);
    title_global<float>(0x00972BB0) = g(0x00972550);
    title_global<float>(0x00972BB4) = g(0x00972554);
    title_global<float>(0x00972BB8) = g(0x009725FC) + g(0x00972558);
    const uint32_t face = title_global<uint32_t>(0x00971A8C) - 1;
    if (face > 5) return;
    const float one = g(0x0083EB20), minus = g(0x0083EB34);
    // the three rows of each face's axis
    const float axes[6][9] = {{0, 0, one, 0, one, 0, minus, 0, 0}, {0, 0, minus, 0, one, 0, one, 0, 0},
                              {minus, 0, 0, 0, minus, 0, 0, 0, one}, {one, 0, 0, 0, one, 0, 0, 0, one},
                              {0, minus, 0, one, 0, 0, 0, 0, one}, {0, one, 0, minus, 0, 0, 0, 0, one}};
    for (uint32_t i = 0; i < 9; i++) title_global<float>(0x00972BC0 + i * 4) = axes[face][i];
}

// the damage direction arrows: each recent hit (8 records at 0x00972f00: when, how long, from which yaw) draws the
// arrow (material 0x00975c58) around the screen's middle, or the aim point while aiming, turned towards the hit and
// fading over the second half of its time
void CG_DrawDamageDirectionIcons() {
    const float one = g(0x0083EB20);
    GuestArray<float, 4> color({one, one, one, 0.0f});
    if (!title_global<uint32_t>(0x00971AA8)) return;
    GuestArray<float, 1> aimed({});
    float x, y;
    if (CallReg(&X86Context::ecx, aimed.addr(), 0x002765F0, {})) {
        if (!title_global<uint32_t>(0x0094B1EC)) return;
        GuestArray<float, 2> screen({});
        CallRegs(0x0027FF20, {{&X86Context::edi, screen.addr()}, {&X86Context::esi, screen.addr() + 4}}, {});
        x = at<float>(screen.addr(), 0) + g(0x0083EC64);
        y = at<float>(screen.addr(), 4) + g(0x0083EED4);
    } else {
        x = g(0x0083EC64);
        y = g(0x0083EED4);
    }
    const float half = g(0x00949230) * g(0x0083EB24);
    const float left = 0.0f - half;
    const float near = g(0x00948A50);
    const float far = g(0x00948C00) + near;
    GuestArray<float, 8> quad({left, near, half, near, half, far, left, far});
    for (uint32_t hit = 0x00972F00; hit < 0x00972F60; hit += 12) {
        const int32_t since = Wrap(title_global<uint32_t>(0x0097253C) - at<uint32_t>(hit, 0));
        const int32_t duration = at<int32_t>(hit, 4);
        if (since <= 0 || since >= duration) continue;
        CallReg(&X86Context::ecx, 0x00972BC0, 0x002A1830, {});  // the view's yaw, in xmm0
        const float angle = t_ctx->xmm[0].f[0] - at<float>(hit, 8);
        const float twice = float(since) * g(0x0083EBA8);
        const float fade = g(0x0083EBA8) - twice / float(duration);
        at<float>(color.addr(), 12) = fade > one ? one : fade;
        Call(title_global<uint32_t>(0x0092852C), {color.addr()});  // the renderer's colour
        const uint32_t material = title_global<uint32_t>(0x00975C58);
        t_ctx->xmm[0].f[0] = angle;
        CallReg(&X86Context::esi, quad.addr(), 0x0027CDC0, {Bits(x), Bits(y), 0x00839A6C, material});
    }
}

// a bullet tracer from start to end: a quad width wide (four times with 0x00947df4) turned to face the view, drawn
// with the tracer shader (0x00975c4c); nothing when the line points at the view
void CG_Tracer(uint32_t start, uint32_t end, float width) {
    float s[3], e[3], d[3];
    for (uint32_t i = 0; i < 3; i++) {
        s[i] = at<float>(start, i * 4);
        e[i] = at<float>(end, i * 4);
        d[i] = e[i] - s[i];
    }
    // the game's 1 / sqrt by rsqrtss and one Newton step (the recompiled rsqrtss is exact, and so is this one)
    const auto sum3 = [](float a, float b, float c) {
        const float ab = a + b;
        return ab + c;
    };
    float length2 = sum3(d[0] * d[0], d[1] * d[1], d[2] * d[2]);
    float inverse = 0.0f;
    if (!(length2 == 0.0f)) {
        const float a = std::fabs(length2);
        const float r = 1.0f / std::sqrt(a);
        float rra = r * r;
        rra = rra * a;
        inverse = g(0x0082E660) - rra;
        inverse = inverse * r;
        inverse = inverse * g(0x0082E670);
    }
    float dir[3], v[3];
    for (uint32_t i = 0; i < 3; i++) {
        const float mid = (s[i] + e[i]) * g(0x0083EB24);
        v[i] = mid - g(0x00972BB0 + i * 4);
        dir[i] = d[i] * inverse;
    }
    // v cross dir
    float side[3];
    for (uint32_t i = 0; i < 3; i++) {
        const uint32_t j = (i + 1) % 3, k = (i + 2) % 3;
        const float p = v[j] * dir[k];
        const float q = v[k] * dir[j];
        side[i] = p - q;
    }
    length2 = sum3(side[0] * side[0], side[1] * side[1], side[2] * side[2]);
    if (g(0x0083F050) > length2) return;
    float length = length2;
    if (!(length2 == 0.0f || length2 != length2)) {
        const float r = 1.0f / std::sqrt(length2);
        const float lr = length2 * r;
        const float lrr = lr * r;
        float t = g(0x0082E660) - lrr;
        t = t * lr;
        length = t * g(0x0082E670);
    }
    const float one = g(0x0083EB20);
    const float scale = one / length;
    for (float& c : side) c = c * scale;
    if (title_global<uint32_t>(0x00947DF4)) width = width * g(0x0083100C);
    const float minus = 0.0f - width;
    GuestArray<uint32_t, 32> verts({});  // 4 vertices: position, 4 floats, colour
    const auto vertex = [&](uint32_t n, float w, const float* p, float a, float b) {
        const uint32_t at_v = verts.addr() + n * 0x20;
        for (uint32_t i = 0; i < 3; i++) {
            const float o = side[i] * w;
            at<float>(at_v, i * 4) = o + p[i];
        }
        at<float>(at_v, 0x0C) = a;
        at<float>(at_v, 0x10) = b;
        at<float>(at_v, 0x14) = a;
        at<float>(at_v, 0x18) = b;
        at<uint32_t>(at_v, 0x1C) = 0xFFFFFFFF;
    };
    vertex(0, width, e, one, one);
    vertex(1, minus, e, one, 0.0f);
    vertex(2, minus, s, 0.0f, 0.0f);
    vertex(3, width, s, 0.0f, one);
    Call(title_global<uint32_t>(0x00928518), {title_global<uint32_t>(0x00975C4C), 4, verts.addr()});
}

// Quake III's CG_DrawSkyBoxPortal: with a sky portal (configstring 0x009606e0, after its 6-character prefix: x y z
// and a number), when the cvar 0x009493e4 is on, the scene drawn from the portal's origin at the view's field of view;
// otherwise with the portal flag off; the view's refdef (0x00972b90) is kept around it
void CG_DrawSkyBoxPortal(uint32_t entry_esp) {
    X86Context& ctx = *t_ctx;
    // the game's own frame on the guest stack: the renderer keeps pointers into it, so its calls are made from there
    const uint32_t frame = ((entry_esp - 4) & ~15u) - 0x80;
    const uint32_t saved_esp = ctx.esp;
    ctx.esp = frame;
    const uint32_t cursor = frame + 0x0C;
    const uint32_t string = title_global<uint32_t>(0x009606E0);
    title_global<uint32_t>(cursor) = string ? string + 6 : 0;
    const uint32_t text = title_global<uint32_t>(cursor);
    if (!text || !title_global<uint8_t>(text)) {
        ctx.esp = saved_esp;
        return;
    }
    uint8_t refdef[0x60];
    std::memcpy(refdef, kernel::HostPtr(0x00972B90), sizeof refdef);
    uint32_t flags;
    if (title_global<uint32_t>(0x009493E4)) {
        const auto token = [&] {
            const uint32_t t = CallReg(&X86Context::ecx, cursor, 0x002B9080, {});  // COM_Parse
            if (!t || !title_global<uint8_t>(t)) Call(0x00277630, {0x008389CC});      // CG_Error
            return t;
        };
        for (uint32_t i = 0; i < 3; i++) {
            Call(0x001EF056, {token()});  // atof, the answer on the x87 stack
            title_global<float>(0x00972BB0 + i * 4) = float(X87_ST(0));
            x87_pop(ctx);
        }
        Call(0x001EEB81, {token()});  // atoi, its answer unused
        Call(0x0027A7B0, {});         // CG_GetViewFov, the answer in xmm0
        const float fov_x = t_ctx->xmm[0].f[0];
        const double width = double(title_global<int32_t>(0x00972B98));
        const double t = std::tan(X87(double(fov_x) * double(g(0x0083ECF0))));
        const float x = float(X87(width / t));
        const float y = float(title_global<int32_t>(0x00972B9C));
        const float fov_y = Atan2X87(y, x) * g(0x0083EFBC);
        title_global<float>(0x00972BA0) = fov_x;
        title_global<float>(0x00972BA4) = fov_y;
        flags = title_global<uint32_t>(0x00972BE8) | 0x18;
    } else {
        flags = (title_global<uint32_t>(0x00972BE8) & ~0x10u) | 0x08;
    }
    title_global<uint32_t>(0x00972BE8) = flags;
    title_global<uint32_t>(0x00972BE4) = title_global<uint32_t>(0x0097253C);
    Call(title_global<uint32_t>(0x00928524), {0x00972B90});  // the renderer's RenderScene
    std::memcpy(kernel::HostPtr(0x00972B90), refdef, sizeof refdef);
    ctx.esp = saved_esp;
}

// Quake III's CG_CalcViewValues, as this game has it: the refdef (0x00972b90) cleared, then the cube map view, or the
// view of a scripted camera (0x00935538: its matrix through the renderer's helpers), or the player's: the bob cycle and
// speed, the vehicle's turn, the predicted origin and angles with the prediction error decaying, then the third person,
// tank or first person view, the view axis from the angles and the field of view; the answer is CG_CalcFov's
// (whether the view is under water)
uint32_t CG_CalcViewValues() {
    std::memset(kernel::HostPtr(0x00972B90), 0, 0x60);
    if (title_global<uint32_t>(0x00971A8C)) {
        CG_CalcCubemapViewValues();
        return 0;
    }
    if (title_global<uint8_t>(0x00935538)) {
        const float one = g(0x0083EB20), minus = g(0x0083EB34), zero = 0.0f;
        // the four rows (0 0 0 1), (-1 0 0 0), (0 1 0 0), (0 0 -1 0); the matrix and the renderer's at 0x40, 0x80
        GuestArray<float, 16> rows({zero, zero, zero, one, minus, zero, zero, zero, zero, one, zero, zero, zero, zero,
                                    minus, zero});
        GuestArray<float, 48> m({});
        const uint32_t r = rows.addr();
        CallReg(&X86Context::ecx, m.addr(), 0x000260D0, {r + 0x30, r + 0x10, r + 0x20, r});
        CallRegs(0x0001CBE0, {{&X86Context::ecx, 0x00960040}, {&X86Context::eax, m.addr() + 0x40}}, {});
        CallReg(&X86Context::ecx, m.addr(), 0x0001C5B0, {m.addr() + 0x80, m.addr() + 0x40});
        for (uint32_t i = 0; i < 3; i++) {
            for (uint32_t k = 0; k < 3; k++)
                title_global<float>(0x00972BC0 + (i * 3 + k) * 4) = at<float>(m.addr(), i * 16 + k * 4);
            title_global<float>(0x00972BB0 + i * 4) = at<float>(m.addr(), 0x30 + i * 4);
        }
        CallRegs(kAxisToAngles, {{&X86Context::eax, 0x00972BF0}, {&X86Context::ecx, 0x00972BC0}}, {});
    }
    Call(0x0027C3F0, {});  // CG_CalcVrect
    const float cycle = float(int32_t(title_global<uint32_t>(0x00972578) & 0xFF)) / g(0x0083EB8C);
    const float scaled = cycle * g(0x0083EDAC);
    title_global<float>(0x00973A80) = scaled + g(0x0083EDAC);
    if (title_global<uint8_t>(0x0097257C) & 0x10) {
        const int32_t since = Wrap(title_global<uint32_t>(0x0097253C) - title_global<uint32_t>(0x009725C0));
        title_global<float>(0x00973A84) = since < 500 ? 0.0f : g(0x00972568);
    } else {
        const float xx = g(0x00972560) * g(0x00972560);
        const float yy = g(0x00972564) * g(0x00972564);
        title_global<float>(0x00973A84) = CrtSqrt(xx + yy);
    }
    Call(0x002864A0, {});  // CG_CalcVehicleViewAngles
    CG_ApplyVehicleTurnToView();
    if (!title_global<uint8_t>(0x00935538)) {
        for (uint32_t i = 0; i < 3; i++) {
            title_global<float>(0x00972BB0 + i * 4) = g(0x00972550 + i * 4);
            title_global<float>(0x00972BF0 + i * 4) = g(0x009725EC + i * 4);
        }
    }
    // the prediction error (0x00972ad8, from 0x00972ad4) decaying over the cvar's ms
    const int32_t pm_type = title_global<int32_t>(0x00972574);
    const float decay = g(0x0094B9C8);
    if (pm_type != 1 && pm_type != 5 && decay > 0.0f) {
        const float since = float(Wrap(title_global<uint32_t>(0x0097253C) - title_global<uint32_t>(0x00972AD4)));
        const float f = (decay - since) / decay;
        if (f > 0.0f && g(0x0083EB20) > f) {
            for (uint32_t i = 0; i < 3; i++) {
                const float e = g(0x00972AD8 + i * 4) * f;
                title_global<float>(0x00972BB0 + i * 4) = e + g(0x00972BB0 + i * 4);
            }
        } else {
            title_global<uint32_t>(0x00972AD4) = 0;
        }
    }
    Call(0x00286340, {});
    if (!title_global<uint8_t>(0x00935538)) {
        if (title_global<uint32_t>(0x00972548))
            CG_OffsetThirdPersonView();
        else if (title_global<uint32_t>(0x009481E4) && title_global<int32_t>(0x00972A38) == 2 &&
                 (title_global<uint32_t>(0x00972610) & 0x100000) && title_global<uint32_t>(0x009729B8))
            Call(0x00286DA0, {});  // CG_OffsetAltTankCamView
        else
            CG_OffsetFirstPersonView();
    }
    GuestArray<float, 3> right({});
    CallRegs(kAngleVectors, {{&X86Context::edi, right.addr()}, {&X86Context::esi, 0x00972BD8}}, {0x00972BF0, 0x00972BC0});
    for (uint32_t i = 0; i < 3; i++) title_global<float>(0x00972BCC + i * 4) = 0.0f - at<float>(right.addr(), i * 4);
    return Call(0x002843E0, {});  // CG_CalcFov
}

// Quake III's CG_OffsetThirdPersonView, as this game has it: the eye raised by the view height, a focus point 512
// ahead (pitch at most 45; a dead player looks along the stat at 0x00972654), the view pulled back by
// cg_thirdPersonRange at cg_thirdPersonAngle and traced against the world (a 0x98ee80..0x98ee70 box; on a hit traced
// again, a little higher), the pitch made to look at the focus point (the game's inlined atan2) and the yaw turned
void CG_OffsetThirdPersonView() {
    uint32_t init = title_global<uint32_t>(0x0098EE90);
    if (!(init & 1)) {
        init |= 1;
        for (uint32_t i = 0; i < 4; i++) title_global<float>(0x0098EE80 + i * 4) = g(0x0083F184);
        title_global<uint32_t>(0x0098EE90) = init;
    }
    if (!(init & 2)) {
        init |= 2;
        for (uint32_t i = 0; i < 4; i++) title_global<float>(0x0098EE70 + i * 4) = g(0x0083100C);
        title_global<uint32_t>(0x0098EE90) = init;
    }
    title_global<float>(0x00972BB8) = g(0x00972BB8) + g(0x009725FC);
    const float pitch = g(0x00972BF0);
    float focus_pitch = pitch;
    float yaw = g(0x00972BF4);
    if (title_global<int32_t>(0x00972574) >= 4) {
        yaw = float(title_global<int32_t>(0x00972654));
        title_global<float>(0x00972BF4) = yaw;
    }
    if (pitch > g(0x0083EF1C)) focus_pitch = g(0x0083EF1C);
    GuestArray<float, 4> sc({});  // sin, cos of the yaw, then of the focus pitch
    const uint32_t a = sc.addr();
    CallRegs(kSinCos, {{&X86Context::eax, a}, {&X86Context::ecx, a + 4}}, {Bits(yaw * g(0x0083EDD8))});
    CallRegs(kSinCos, {{&X86Context::eax, a + 8}, {&X86Context::ecx, a + 12}},
             {Bits(focus_pitch * g(0x0083EDD8))});
    const float sy = at<float>(a, 0), cy = at<float>(a, 4), sp = at<float>(a, 8), cp = at<float>(a, 12);
    title_global<float>(0x00972BF0) = float(X87(double(g(0x00972BF0)) * title_global<double>(0x0083ECB0)));
    const float distance = g(0x0083EBF4);
    const float forward[3] = {cp * cy, cp * sy, 0.0f - sp};
    float focus[3];
    for (uint32_t i = 0; i < 3; i++) {
        const float f = forward[i] * distance;
        focus[i] = f + g(0x00972BB0 + i * 4);
    }
    float view[3] = {g(0x00972BB0), g(0x00972BB4), g(0x00972BB8) + g(0x0083ED78)};
    GuestArray<float, 9> vectors({});  // forward, right, up of the halved angles
    const uint32_t v = vectors.addr();
    CallRegs(kAngleVectors, {{&X86Context::edi, v + 12}, {&X86Context::esi, v + 24}}, {0x00972BF0, v});
    const float angle = g(0x0094C8C0) / g(0x0083EB60) * g(0x0083ED00);
    CallRegs(kSinCos, {{&X86Context::eax, a}, {&X86Context::ecx, a + 4}}, {Bits(angle)});
    const float range = g(0x0094ADF0);
    const float forward_scale = range * at<float>(a, 4);
    const float side_scale = range * at<float>(a, 0);
    const float back = 0.0f - forward_scale;
    const float side = 0.0f - side_scale;
    for (uint32_t i = 0; i < 3; i++) {
        const float f = back * at<float>(v, i * 4);
        const float moved = f + view[i];
        const float s = side * at<float>(v, 12 + i * 4);
        view[i] = s + moved;
    }
    // the view pulled back no further than the world allows (CG_TracePoint: mask 0x11 in eax, the end in ecx)
    GuestArray<float, 3> end({view[0], view[1], view[2]});
    GuestArray<float, 16> trace({});
    const auto trace_to_end = [&] {
        CallRegs(0x00286D00, {{&X86Context::eax, 0x11}, {&X86Context::ecx, end.addr()}},
                 {trace.addr(), 0x00972BB0, 0x0098EE80, 0x0098EE70, title_global<uint32_t>(0x009725CC)});
    };
    trace_to_end();
    if (!(title_global<double>(0x0083EB10) == double(at<float>(trace.addr(), 0x20)))) {
        at<float>(end.addr(), 0) = at<float>(trace.addr(), 0);
        at<float>(end.addr(), 4) = at<float>(trace.addr(), 4);
        const float up = (g(0x0083EB20) - at<float>(trace.addr(), 0x20)) * g(0x0083EEAC);
        at<float>(end.addr(), 8) = up + at<float>(trace.addr(), 8);
        trace_to_end();
        for (uint32_t i = 0; i < 3; i++) view[i] = at<float>(trace.addr(), i * 4);
    }
    const float d0 = float(X87(double(focus[0]) - double(view[0])));
    for (uint32_t i = 0; i < 3; i++) title_global<float>(0x00972BB0 + i * 4) = view[i];
    const float d2 = focus[2] - view[2];
    const float d1 = float(X87(double(focus[1]) - double(view[1])));
    const double d11 = X87(double(d1) * double(d1));
    const double d00 = X87(double(d0) * double(d0));
    float length = float(CrtSqrtX87(X87(d11 + d00)));
    if (g(0x0083EB20) > length) length = g(0x0083EB20);
    title_global<float>(0x00972BF0) = Atan2Crt(d2, length) * g(0x0083F0E0);
    title_global<float>(0x00972BF4) = g(0x00972BF4) - g(0x0094C8C0);
}

// the right vector of angles without their pitch: the yaw's and the roll's sine and cosine (0x000110f0, the radians
// from degrees by 0x0083edd8, its two answers into eax's and ecx's slots), right = (r1 y1, 0 - r1 y2, 0 - r2) from the
// roll's (r1, r2) and the yaw's (y1, y2) as the game computes it (0 minus each, not a negation). The game's frame below the return address (esp, at entry) takes the four values; xmm0..xmm2
// are left as the game's code leaves them
void AnglesToRightNoPitch(uint32_t angles, uint32_t right, uint32_t esp) {
    X86Context& ctx = *t_ctx;
    const uint32_t saved_esp = ctx.esp;
    const uint32_t frame = esp - 0x14;  // the argument slot, then the four sines and cosines
    ctx.esp = esp - 0x10;
    const float yaw = at<float>(angles, 4) * g(0x0083EDD8);
    CallRegs(0x000110F0, {{&X86Context::eax, frame + 8}, {&X86Context::ecx, frame + 0x0C}}, {Bits(yaw)});
    const float roll = at<float>(angles, 8) * g(0x0083EDD8);
    const uint32_t eax = CallRegs(0x000110F0, {{&X86Context::eax, frame + 0x10}, {&X86Context::ecx, frame + 4}}, {Bits(roll)});
    ctx.esp = saved_esp;
    const float sr = at<float>(frame, 4);
    const float x = sr * at<float>(frame, 8);
    const float y = sr * at<float>(frame, 0x0C);
    at<float>(right, 0) = x;
    const float ny = 0.0f - y;
    const float nz = 0.0f - at<float>(frame, 0x10);
    at<float>(right, 4) = ny;
    at<float>(right, 8) = nz;
    ctx.eax = eax;
    ctx.xmm[0].f[0] = y, ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.xmm[1].f[0] = nz, ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    ctx.xmm[2].f[0] = ny, ctx.xmm[2].u[1] = ctx.xmm[2].u[2] = ctx.xmm[2].u[3] = 0;
}
}  // namespace

// elapsed in edx, the parameters in ecx, the duration on the stack
DECOMP_FUNC(00278ED0) {
    decomp::CG_ShellShockScreenParams(int32_t(ctx.edx), ctx.ecx, int32_t(decomp::Arg(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

// the origin in eax, the scale in xmm0; the duration and radius on the stack
DECOMP_FUNC(0027FE10) {
    decomp::CG_StartShakeCamera(ctx.eax, ctx.xmm[0].f[0], int32_t(decomp::Arg(ctx, 0)), decomp::ArgF(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the parameters' address in esi
DECOMP_FUNC(002770F0) {
    decomp::CG_ReadShellShockCvars(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the duration in eax, the parameters in edx, the time since the start in edi
DECOMP_FUNC(00276F70) {
    decomp::CG_ShellShockViewKick(int32_t(ctx.eax), ctx.edx, int32_t(ctx.edi));
    decomp::ReturnCdecl(ctx);
}

// the start in eax, the duration in esi, the parameters on the stack
DECOMP_FUNC(0027E540) {
    decomp::CG_UpdateShellShock(int32_t(ctx.eax), int32_t(ctx.esi), decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the screen position's x to edi, y to esi
DECOMP_FUNC(0027FF20) {
    decomp::CG_ProjectViewDirToScreen(ctx.edi, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the point in ebx
DECOMP_FUNC(002807A0) {
    decomp::CG_ViewToWorld(ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the angles in ebx
DECOMP_FUNC(00282EF0) {
    decomp::CG_RotateAnglesByView(ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00281AD0) {
    decomp::CG_OffsetFirstPersonView();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00278FA0) {
    decomp::CG_TiltViewAxis();
    decomp::ReturnCdecl(ctx);
}

// the shake in eax; the answer in eax
DECOMP_FUNC(0027D2F0) {
    ctx.eax = decomp::CG_CalcCameraShakeSlot(ctx.eax) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027FC40) {
    decomp::CG_ShakeCamera();
    decomp::ReturnCdecl(ctx);
}

// the output in esi
DECOMP_FUNC(00275040) {
    decomp::CG_CalcGunRotOffset(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00275380) {
    decomp::CG_CalcGunMoveOffset(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the origin in edi
DECOMP_FUNC(00276A30) {
    decomp::CG_AddGunMoveOffset(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00276DD0) {
    decomp::CG_UpdateGunKick();
    decomp::ReturnCdecl(ctx);
}

// the origin in ecx
DECOMP_FUNC(00278350) {
    decomp::CG_StoreGunOffsetFromView(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the angles in esi
DECOMP_FUNC(00278400) {
    decomp::CG_UpdateWeaponLag(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the angles in edi
DECOMP_FUNC(00278790) {
    decomp::CG_AddAdsGunOffset(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the angles in edx
DECOMP_FUNC(002788B0) {
    decomp::CG_AddWeaponIdleSway(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027A2B0) {
    decomp::CG_CalcWeaponSway();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027B860) {
    decomp::CG_StopShellShockSound();
    decomp::ReturnCdecl(ctx);
}

// the distance on the stack (its slot gets the length found)
DECOMP_FUNC(002803D0) {
    decomp::CG_OffsetViewForward(ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002812D0) {
    decomp::CG_ApplyVehicleTurnToView();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027B3C0) {
    decomp::CG_CalcCubemapViewValues();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00282340) {
    decomp::CG_DrawDamageDirectionIcons();
    decomp::ReturnCdecl(ctx);
}

// the start in edx, the end in ecx, the width on the stack
DECOMP_FUNC(0027D850) {
    decomp::CG_Tracer(ctx.edx, ctx.ecx, decomp::ArgF(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// its frame from the entry esp
DECOMP_FUNC(0027AFD0) {
    decomp::CG_DrawSkyBoxPortal(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the answer in eax
DECOMP_FUNC(002880A0) {
    ctx.eax = decomp::CG_CalcViewValues();
    decomp::ReturnCdecl(ctx);
}

// the angles in edi, the right vector out in esi
DECOMP_FUNC(00013CE0) {
    decomp::AnglesToRightNoPitch(ctx.edi, ctx.esi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// ---- from qcommon_perp.cpp ----
// PerpendicularVector: a unit vector perpendicular to a given one.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (xmm and x87 included), as the game's instructions do it.
namespace decomp {
namespace {

// a call into recompiled code from the game's esp, every register as the game has it and left as the callee leaves
// it
void Raw_qcommon_perp(uint32_t fn) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);  // calls return through the host stack
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
}

float F_qcommon_perp(uint32_t a) { return kernel::G<float>(a); }
}  // namespace

// PerpendicularVector (src in eax, dst in esi): the axis of src's smallest absolute coordinate (the first of equal
// ones; compared on the x87 stack) projected onto the plane normal to src (tempvec - src * (src . tempvec) /
// (src . src)), then normalized (left as is when its length is 0). eax comes back with the last lahf's flags in ah.
void PerpendicularVector(X86Context& c) {
    X86Context& ctx = c;
    auto& x = c.xmm;
    const uint32_t esp0 = c.esp;
    const uint32_t l = esp0 - 0x20;  // the game's locals
    c.esp = l;
    const uint32_t src = c.eax, dst = c.esi;
    // the smallest coordinate
    c.edx = kernel::R32(src);
    Ld(c, 1, g(0x0083EB20));
    c.ecx = 0;
    float minelem = x[1].f[0];
    if (double(g(0x0083EB20)) > std::fabs(double(F_qcommon_perp(src)))) {
        c.ecx = c.edx;
        c.ecx = 0;
        minelem = std::fabs(F_qcommon_perp(src));
    }
    c.edx = kernel::R32(src + 4);
    if (double(minelem) > std::fabs(double(F_qcommon_perp(src + 4)))) {
        c.ecx = 1;
        minelem = std::fabs(F_qcommon_perp(src + 4));
    }
    c.edx = kernel::R32(src + 8);
    if (double(minelem) > std::fabs(double(F_qcommon_perp(src + 8)))) c.ecx = 2;
    // the axis projected onto the plane
    const uint32_t temp = l + 0x14;
    Ld(c, 3, F_qcommon_perp(src + 4));
    x[0].u[0] = x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
    Ld(c, 2, F_qcommon_perp(src + 8));
    kernel::W32(temp + 8, 0);
    kernel::W32(temp + 4, 0);
    kernel::W32(temp, 0);
    Ld(c, 0, F_qcommon_perp(src));
    x[0].f[0] = x[0].f[0] * x[0].f[0];
    x[4] = x[3];
    x[4].f[0] = x[4].f[0] * x[3].f[0];
    x[0].f[0] = x[0].f[0] + x[4].f[0];
    Ld(c, 4, F_qcommon_perp(src + 8));
    x[3] = x[2];
    x[3].f[0] = x[3].f[0] * x[2].f[0];
    x[0].f[0] = x[0].f[0] + x[3].f[0];
    Ld(c, 3, F_qcommon_perp(src + 4));
    kernel::G<float>(temp + c.ecx * 4) = x[1].f[0];
    Ld(c, 5, F_qcommon_perp(temp + 4));
    Ld(c, 6, F_qcommon_perp(temp + 8));
    Ld(c, 7, F_qcommon_perp(temp));
    x[1].f[0] = x[1].f[0] / x[0].f[0];
    Ld(c, 0, F_qcommon_perp(src + 4));
    x[0].f[0] = x[0].f[0] * x[5].f[0];
    x[2].f[0] = x[2].f[0] * x[6].f[0];
    x[0].f[0] = x[0].f[0] + x[2].f[0];
    Ld(c, 2, F_qcommon_perp(src));
    x[2].f[0] = x[2].f[0] * x[7].f[0];
    x[0].f[0] = x[0].f[0] + x[2].f[0];
    Ld(c, 2, F_qcommon_perp(src));
    x[0].f[0] = x[0].f[0] * x[1].f[0];
    x[2].f[0] = x[2].f[0] * x[1].f[0];
    x[4].f[0] = x[4].f[0] * x[1].f[0];
    x[3].f[0] = x[3].f[0] * x[1].f[0];
    x[2].f[0] = x[2].f[0] * x[0].f[0];
    x[4].f[0] = x[4].f[0] * x[0].f[0];
    x[3].f[0] = x[3].f[0] * x[0].f[0];
    x[7].f[0] = x[7].f[0] - x[2].f[0];
    x[6].f[0] = x[6].f[0] - x[4].f[0];
    x[5].f[0] = x[5].f[0] - x[3].f[0];
    x[0] = x[7];
    x[0].f[0] = x[0].f[0] * x[7].f[0];
    x[1] = x[6];
    x[1].f[0] = x[1].f[0] * x[6].f[0];
    x[0].f[0] = x[0].f[0] + x[1].f[0];
    x[1] = x[5];
    x[1].f[0] = x[1].f[0] * x[5].f[0];
    x[0].f[0] = x[0].f[0] + x[1].f[0];
    const float d0 = x[7].f[0], d1 = x[5].f[0], d2 = x[6].f[0];
    kernel::G<float>(dst) = d0;
    kernel::G<float>(dst + 4) = d1;
    kernel::G<float>(dst + 8) = d2;
    // normalized
    x87_push(ctx, double(x[0].f[0]));
    Raw_qcommon_perp(0x0033ACF4);  // __CIsqrt
    const float len = float(X87_ST(0));
    x87_pop(ctx);
    const double zero = g(0x0083EAFC);
    const bool u = std::isnan(len) || std::isnan(zero);
    const uint32_t zf = u || len == zero, cf = u || len < zero;
    c.eax = (c.eax & 0xFFFF00FFu) | ((zf << 6 | uint32_t(u) << 2 | 2u | cf) << 8);
    if (!(zf && !u)) {
        Ld(c, 0, g(0x0083EB20));
        x[0].f[0] = x[0].f[0] / len;
        Ld(c, 1, d0);
        x[1].f[0] = x[1].f[0] * x[0].f[0];
        kernel::G<float>(dst) = x[1].f[0];
        Ld(c, 1, d1);
        x[1].f[0] = x[1].f[0] * x[0].f[0];
        kernel::G<float>(dst + 4) = x[1].f[0];
        Ld(c, 1, d2);
        x[1].f[0] = x[1].f[0] * x[0].f[0];
        kernel::G<float>(dst + 8) = x[1].f[0];
    }
    c.esp = esp0 + 4;
}
}  // namespace

// src in eax, dst in esi
DECOMP_FUNC(0029A230) { decomp::PerpendicularVector(ctx); }

// ---- a3 round 4 ----
// Agent 3, round 4: game functions of 0x1E0000 and above: the view weapon model.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r4.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// CG_CreateViewWeaponDObj (00283120): creates the view weapon's model (a DObj) from the weapon's models, freeing the old one
void CG_CreateViewWeaponDObj(X86Context& c) {
    c.esp = c.esp - 0x2Cu;  // 00283120 sub esp, 0x2C
    Push(c, c.ebx);  // 00283123 push ebx
    Push(c, c.ebp);  // 00283124 push ebp
    c.ebp = R32(c.esp + 0x38u);  // 00283125 mov ebp, [esp+0x38]
    Push(c, c.esi);  // 00283129 push esi
    Push(c, c.edi);  // 0028312A push edi
    c.esi = c.esp + 0x24u;  // 0028312B lea esi, [esp+0x24]
    c.edi = 0x2u;  // 0028312F mov edi, 0x02
    c.ebx = 0u;  // 00283134 xor ebx, ebx
loc_00283136:
    Push(c, c.ebx);  // 00283136 push ebx
    c.ecx = c.esi - 0x8u;  // 00283137 lea ecx, [esi-0x08]
    W32(c.esi - 0xCu, c.ebx);  // 0028313A mov [esi-0x0C], ebx
    CallAt(c, 0x0011D5D0, 0x00283142);  // 0028313D call 0x0011D5D0
    W32(c.esi, c.ebx);  // 00283142 mov [esi], ebx
    c.esi = c.esi + 0x10u;  // 00283144 add esi, 0x10
    c.edi = c.edi - 1u;  // 00283147 dec edi
    if (c.edi != 0) goto loc_00283136;  // 00283148 jnz 0x00283136
    if (c.ebp != c.ebx) goto loc_00283175;  // 0028314C jnz 0x00283175
    c.esi = c.esp + 0x3Cu;  // 0028314E lea esi, [esp+0x3C]
    c.edi = 0x2u;  // 00283152 mov edi, 0x02
    goto loc_00283160;  // 00283157 jmp 0x00283160
loc_00283160:
    c.esi = c.esi - 0x10u;  // 00283160 sub esi, 0x10
    c.ecx = c.esi;  // 00283163 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0028316A);  // 00283165 call 0x0011D640
    c.edi = c.edi - 1u;  // 0028316A dec edi
    if (c.edi != 0) goto loc_00283160;  // 0028316B jnz 0x00283160
    c.edi = Pop(c);  // 0028316D pop edi
    c.esi = Pop(c);  // 0028316E pop esi
    c.ebp = Pop(c);  // 0028316F pop ebp
    c.ebx = Pop(c);  // 00283170 pop ebx
    c.esp = c.esp + 0x2Cu;  // 00283171 add esp, 0x2C
    return Ret(c);  // 00283174 ret
loc_00283175:
    c.ecx = R32(0x95F4D8u);  // 00283175 mov ecx, [0x0095F4D8]
    c.eax = c.ebp;  // 0028317B mov eax, ebp
    c.ebp = R32(c.ecx + c.ebp * 4);  // 0028317D mov ebp, [ecx+ebp*4]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0xC4u));  // 00283180 imul eax, eax, 0xC4
    c.esi = c.eax + 0x975FA8u;  // 00283186 lea esi, [eax+0x975FA8]
    c.eax = R32(c.esi);  // 0028318C mov eax, [esi]
    if (c.eax != c.ebx) {  // 00283190 jz 0x00283199
        c.ecx = R32(c.ebp + 0x14u);  // 00283192 mov ecx, [ebp+0x14]
        if (uint32_t(R8(c.ecx)) != (c.ebx & 0xFF)) goto loc_002831B4;  // 00283197 jnz 0x002831B4
    }
    Push(c, 0x1EC00u);  // 00283199 push 0x1EC00
    Push(c, 0x2u);  // 0028319E push 0x02
    Push(c, 0x10u);  // 002831A0 push 0x10
    c.edx = c.esp + 0x24u;  // 002831A2 lea edx, [esp+0x24]
    Push(c, c.edx);  // 002831A6 push edx
    CallAt(c, 0x00011280, 0x002831AC);  // 002831A7 call 0x00011280
    c.edi = Pop(c);  // 002831AC pop edi
    c.esi = Pop(c);  // 002831AD pop esi
    c.ebp = Pop(c);  // 002831AE pop ebp
    c.ebx = Pop(c);  // 002831AF pop ebx
    c.esp = c.esp + 0x2Cu;  // 002831B0 add esp, 0x2C
    return Ret(c);  // 002831B3 ret
loc_002831B4:
    c.eax = R32(c.eax);  // 002831B4 mov eax, [eax]
    W32(c.esp + 0x14u, c.eax);  // 002831B6 mov [esp+0x14], eax
    c.eax = R32(c.esi);  // 002831BA mov eax, [esi]
    if (c.eax == c.ebx) {  // 002831BE jnz 0x002831C6
        W32(c.esp + 0x40u, c.ebx);  // 002831C0 mov [esp+0x40], ebx
        goto loc_002831D0;  // 002831C4 jmp 0x002831D0
    }
    c.ecx = R32(c.eax + 0x8Cu);  // 002831C6 mov ecx, [eax+0x8C]
    W32(c.esp + 0x40u, c.ecx);  // 002831CC mov [esp+0x40], ecx
loc_002831D0:
    Push(c, c.ebx);  // 002831D0 push ebx
    c.eax = c.esp + 0x44u;  // 002831D1 lea eax, [esp+0x44]
    CallAt(c, 0x000244C0, 0x002831DA);  // 002831D5 call 0x000244C0
    c.edi = c.eax;  // 002831DA mov edi, eax
    CallAt(c, 0x00240CE0, 0x002831E1);  // 002831DC call 0x00240CE0
    c.edx = R32(0x95F638u);  // 002831E1 mov edx, [0x0095F638]
    c.eax = R32(c.edx + 0x34u);  // 002831E7 mov eax, [edx+0x34]
    c.edx = R32(0x95F6ACu);  // 002831EA mov edx, [0x0095F6AC]
    c.esp = c.esp + 0x4u;  // 002831F0 add esp, 0x04
    Push(c, c.eax);  // 002831F3 push eax
    c.eax = R32(c.ebp + 0x18u);  // 002831F4 mov eax, [ebp+0x18]
    c.ecx = c.esp + 0x14u;  // 002831F7 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 002831FB push ecx
    Push(c, c.edx);  // 002831FC push edx
    CallAt(c, 0x00241F40, 0x00283202);  // 002831FD call 0x00241F40
    c.eax = R32(c.esp + 0x10u);  // 00283202 mov eax, [esp+0x10]
    Push(c, c.ebx);  // 00283206 push ebx
    c.ecx = c.esp + 0x20u;  // 00283207 lea ecx, [esp+0x20]
    W32(c.esp + 0x1Cu, c.eax);  // 0028320B mov [esp+0x1C], eax
    CallAt(c, 0x0011E0F0, 0x00283214);  // 0028320F call 0x0011E0F0
    c.ecx = R32(0x95F638u);  // 00283214 mov ecx, [0x0095F638]
    W32(c.esp + 0x20u, c.ebx);  // 0028321A mov [esp+0x20], ebx
    c.edx = R32(c.ecx + 0x34u);  // 0028321E mov edx, [ecx+0x34]
    c.ecx = R32(0x95F6ACu);  // 00283221 mov ecx, [0x0095F6AC]
    Push(c, c.edx);  // 00283227 push edx
    c.eax = c.esp + 0x14u;  // 00283228 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0028322C push eax
    c.eax = R32(c.ebp + 0x14u);  // 0028322D mov eax, [ebp+0x14]
    Push(c, c.ecx);  // 00283230 push ecx
    CallAt(c, 0x00241F40, 0x00283236);  // 00283231 call 0x00241F40
    c.edx = R32(c.esp + 0x10u);  // 00283236 mov edx, [esp+0x10]
    Push(c, 0x838914u);  // 0028323A push 0x838914
    c.ecx = c.esp + 0x30u;  // 0028323F lea ecx, [esp+0x30]
    W32(c.esp + 0x2Cu, c.edx);  // 00283243 mov [esp+0x2C], edx
    CallAt(c, 0x0011DD20, 0x0028324C);  // 00283247 call 0x0011DD20
    c.eax = c.esp + 0x40u;  // 0028324C lea eax, [esp+0x40]
    W32(c.esp + 0x30u, c.ebx);  // 00283250 mov [esp+0x30], ebx
    CallAt(c, 0x000244C0, 0x00283259);  // 00283254 call 0x000244C0
    Push(c, c.eax);  // 00283259 push eax
    c.eax = R32(c.esp + 0x18u);  // 0028325A mov eax, [esp+0x18]
    Push(c, 0x2u);  // 0028325E push 0x02
    c.ecx = 0u;  // 00283260 xor ecx, ecx
    c.edx = c.esp + 0x20u;  // 00283262 lea edx, [esp+0x20]
    CallAt(c, 0x00245FF0, 0x0028326B);  // 00283266 call 0x00245FF0
    c.esp = c.esp + 0x8u;  // 0028326B add esp, 0x08
    c.eax = c.esp + 0x40u;  // 0028326E lea eax, [esp+0x40]
    CallAt(c, 0x000244C0, 0x00283277);  // 00283272 call 0x000244C0
    W32(c.esi, c.eax);  // 00283277 mov [esi], eax
    c.eax = R32(c.esp + 0x44u);  // 00283279 mov eax, [esp+0x44]
    Push(c, 0x17u);  // 0028327D push 0x17
    Push(c, c.eax);  // 0028327F push eax
    c.esi = c.esi + 0x68u;  // 00283280 add esi, 0x68
    Push(c, c.esi);  // 00283283 push esi
    CallAt(c, 0x001EED80, 0x00283289);  // 00283284 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 00283289 add esp, 0x0C
    Push(c, 0x1EC00u);  // 0028328C push 0x1EC00
    Push(c, 0x2u);  // 00283291 push 0x02
    Push(c, 0x10u);  // 00283293 push 0x10
    c.ecx = c.esp + 0x24u;  // 00283295 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00283299 push ecx
    W8(c.esi + 0x17u, uint8_t((c.ebx & 0xFF)));  // 0028329A mov byte ptr [esi+0x17], bl
    CallAt(c, 0x00011280, 0x002832A2);  // 0028329D call 0x00011280
    c.edi = Pop(c);  // 002832A2 pop edi
    c.esi = Pop(c);  // 002832A3 pop esi
    c.ebp = Pop(c);  // 002832A4 pop ebp
    c.ebx = Pop(c);  // 002832A5 pop ebx
    c.esp = c.esp + 0x2Cu;  // 002832A6 add esp, 0x2C
    return Ret(c);  // 002832A9 ret
}
}  // namespace decomp

DECOMP_FUNC(00283120) { decomp::CG_CreateViewWeaponDObj(ctx); }
