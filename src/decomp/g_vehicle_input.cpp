// The server game's vehicles, the driver's stick: Vehicle_PlayerInputToMove, a player's movement command turned into
// the vehicle's yaw and its speed along it.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The function keeps its values in xmm registers and its x87 temporaries in its own frame and argument slots the
// way the game's code does (the callees and the caller see them), so the code below works on the thread's xmm and
// x87 registers by name, in the game's order, and keeps eax, ecx, edx and ebx as the game has them at each call.
#include "decomp/decomp.h"

#include <cmath>
#include <utility>

namespace decomp {
namespace {

constexpr uint32_t kVehicleDefs = 0x00950A28;    // the vehicle defs' pointers
constexpr uint32_t kEntityHandles = 0x0097A968;  // {entity, its handle's upper bits} per entity number (0x540)
constexpr uint32_t kDirectSteer = 0x0095BBA4;    // nonzero: the stick steers and drives directly (no camera steering)
constexpr uint32_t kSteerRate = 0x0095F680;      // the steering rate of the last frame, degrees per second

constexpr uint32_t kDeadzone = 0x008FF004;   // the stick's dead zone (20)
constexpr uint32_t k128 = 0x0083EBE8;        // the stick's full range
constexpr uint32_t k90 = 0x0083EB64, k180 = 0x0083EB60, kMinus180 = 0x0083EBD0, k360 = 0x0083EBCC;
constexpr uint32_t k50 = 0x0083EC30, k105 = 0x0083F04C;  // the turn beyond which the vehicle backs: 50 * forward + 105
constexpr uint32_t kMsecToSec = 0x0083EB4C;  // 0.001
constexpr uint32_t kToShort = 0x0083EBD8;    // 65536 / 360
constexpr uint32_t kToDeg = 0x0083EBD4;      // 360 / 65536
constexpr uint32_t kDegToRad = 0x0083EDD8;
constexpr uint32_t kMinusOne = 0x0083EB34;
constexpr uint32_t k07 = 0x0083ED28;   // 0.7 of the top speed: below it, a hard turn slows the vehicle
constexpr uint32_t k85 = 0x0083F048;   // the turn from which the vehicle only creeps
constexpr uint32_t k08 = 0x0083EBC0, k01 = 0x0083EBF8;  // the speed factor 0.8 * ((85 - turn) / 85)^2 + 0.1

constexpr uint32_t kCrtSqrt = 0x0033ACF4;  // __CIsqrt: its argument and result on the x87 stack
constexpr uint32_t kVecToYaw = 0x002A1830;  // vectoyaw(ecx vec) -> xmm0
constexpr uint32_t kSinCos = 0x000110F0;    // SinCos(eax sin, ecx cos, radians)

uint32_t R32(uint32_t a) { return kernel::R32(a); }
void W32(uint32_t a, uint32_t v) { kernel::W32(a, v); }
float F32(uint32_t a) { return kernel::G<float>(a); }
void WF32(uint32_t a, float v) { kernel::G<float>(a) = v; }

// movss xmm, m32: the value in the low lane, the others cleared
void Load(X86Context& c, int r, float v) {
    c.xmm[r] = {};
    c.xmm[r].f[0] = v;
}
void Zero(X86Context& c, int r) { c.xmm[r] = {}; }               // xorps xmm, xmm
void Copy(X86Context& c, int d, int s) { c.xmm[d] = c.xmm[s]; }  // movaps

// the x87 registers as the game's code uses them: fld m32, fabs, fstp m32 and the compare pair
// fcomip st0, st1; fstp st0 (true when st0 is above st1, false when below, equal or unordered: the game's jbe)
double& St(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
void Fld(X86Context& c, float v) { x87_push(c, double(v)); }
void Fabs(X86Context& c) { St(c, 0) = std::fabs(St(c, 0)); }
float Fstp(X86Context& c, uint32_t addr) {
    const float v = float(St(c, 0));
    WF32(addr, v);
    x87_pop(c);
    return v;
}
bool AbovePop2(X86Context& c) {
    const bool above = St(c, 0) > St(c, 1);
    x87_pop(c);
    x87_pop(c);
    return above;
}

// a call from the game's frame: the arguments pushed below `esp`, the game's return address, the registers as the
// caller set them in c; the callee leaves eax, ecx, edx, the xmm and the x87 registers as it does
void FrameCall(X86Context& c, uint32_t esp, uint32_t ret, uint32_t fn, std::initializer_list<uint32_t> args) {
    c.esp = esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        W32(c.esp, *--p);
    }
    c.esp -= 4;
    W32(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
}

// One stick axis (the command's byte at `cmd`) as -1..1 into `out`: zero inside the dead zone, else
// sign * (|v| - 20) / (128 - 20), worked on the x87 through the argument slot `tmp` and the local `v_slot`.
// al takes the byte (eax keeps its upper bytes), ecx the byte widened; edx and eax as the game's code leaves them.
void StickAxis(X86Context& c, uint32_t cmd, uint32_t tmp, uint32_t v_slot, uint32_t out, bool clear_bl) {
    float& x1 = c.xmm[1].f[0];
    c.eax = (c.eax & 0xFFFFFF00u) | kernel::G<uint8_t>(cmd);
    const int8_t b = int8_t(c.eax);
    c.ecx = uint32_t(int32_t(b));
    x1 = float(int32_t(c.ecx));
    WF32(tmp, x1);
    if (clear_bl) c.ebx &= 0xFFFFFF00u;
    Fld(c, F32(tmp));
    WF32(v_slot, x1);
    Fabs(c);
    Fstp(c, tmp);
    Fld(c, F32(tmp));
    Fld(c, g(kDeadzone));
    if (AbovePop2(c)) {  // inside the dead zone: xmm0 (zero)
        W32(out, c.xmm[0].u[0]);
        return;
    }
    if (b > 0) {
        W32(tmp, 1);
    } else {
        c.edx = (b >= 0 ? 1u : 0u) - 1u;  // xor edx, edx; setnl dl; dec edx
        W32(tmp, c.edx);
    }
    c.eax = R32(v_slot);
    W32(v_slot, c.eax);
    Fld(c, F32(v_slot));
    Fabs(c);
    Fstp(c, v_slot);
    Fld(c, F32(v_slot));
    St(c, 0) = X87(St(c, 0) - double(g(kDeadzone)));
    Fld(c, g(k128));
    St(c, 0) = X87(St(c, 0) - double(g(kDeadzone)));
    St(c, 1) = X87(St(c, 1) / St(c, 0));  // fdivp st1, st0
    x87_pop(c);
    x87_push(c, double(int32_t(R32(tmp))));  // fild: the sign
    Fstp(c, tmp);
    St(c, 0) = X87(St(c, 0) * double(F32(tmp)));
    Fstp(c, out);
}

}  // namespace

// Vehicle_PlayerInputToMove(eax vehicle entity; cmd, msec). The stick (the command's forward and right bytes, each
// -1..1 past the dead zone) asks for a heading and a speed. With direct steering ([0x95BBA4] set) the right stick
// turns at the def's top turn rate (+0x4c) and forward drives at its top speed (+0x44). Otherwise the heading is the
// stick's direction from the driver's view yaw (the entity of the handle at +0x1a0, its client's +0xa0), the turn the
// difference from the vehicle's yaw (slot +0xe4) wrapped to -180..180; beyond 50 * forward + 105 degrees the vehicle
// backs (the turn reversed by 180, the speed negated); the speed asked is the top speed times the stick's length,
// cut while below 0.7 of the top speed and turning hard. The steering rate ([0x95F680]) moves toward the turn by at
// most the def's +0x50 per second and stays within +-0x4c; the yaw (+0xe4) and +0x294 step by it, as shorts; the
// speed along the new heading (the old velocity's, signed) moves toward the one asked by at most +0x48 per second;
// the velocity (+0x100, +0x104) is that speed along the yaw.
void Vehicle_PlayerInputToMove(X86Context& c, uint32_t ent) {
    float &x0 = c.xmm[0].f[0], &x1 = c.xmm[1].f[0], &x2 = c.xmm[2].f[0], &x3 = c.xmm[3].f[0];
    float &x4 = c.xmm[4].f[0], &x5 = c.xmm[5].f[0], &x6 = c.xmm[6].f[0];

    // the frame: sub esp, 0x18; push ebx, ebp, esi, edi (F: esp after them; the argument slots at F+0x2c, F+0x30)
    const uint32_t entry = c.esp;
    const uint32_t F = entry - 0x28;
    const uint32_t cmd = R32(entry + 4);
    const uint32_t view_yaw = F + 0x10, stick = F + 0x14, limit = F + 0x18, dt_slot = F + 0x1C;
    const uint32_t right = F + 0x20, forward = F + 0x24, a0 = F + 0x2C, a1 = F + 0x30;
    Zero(c, 0);
    W32(entry - 0x1C, c.ebx);
    W32(entry - 0x20, c.ebp);
    c.ebp = cmd;
    W32(entry - 0x24, c.esi);
    const uint32_t veh = R32(ent + 0x248);
    c.esi = veh;
    c.ecx = uint32_t(int32_t(kernel::G<int16_t>(veh + 0x178)));
    W32(entry - 0x28, c.edi);
    const uint32_t def = R32(kVehicleDefs + c.ecx * 4);
    c.edi = def;

    // the driver's view yaw, when the handle at +0x1a0 names a live entity
    c.ecx = R32(ent + 0x1A0);
    c.eax = c.ecx & 0xFFF;
    W32(view_yaw, c.xmm[0].u[0]);
    if (int32_t(c.eax) < 0x540) {
        c.ebx = R32(kEntityHandles + 4 + c.eax * 8);
        c.edx = c.ecx >> 12;
        if (c.edx == c.ebx) {
            c.edx = R32(kEntityHandles + c.eax * 8);
            if (c.edx != 0) {
                // G_EntityFromHandle again, inlined: the same entity
                c.eax = c.ecx & 0xFFF;
                c.edx = 0;
                if (int32_t(c.eax) < 0x540) {
                    c.ebx = R32(kEntityHandles + 4 + c.eax * 8);
                    c.ecx >>= 12;
                    if (c.ecx == c.ebx) c.edx = R32(kEntityHandles + c.eax * 8);
                }
                c.eax = R32(c.edx + 0x23C);
                Load(c, 1, F32(c.eax + 0xA0));
                W32(view_yaw, c.xmm[1].u[0]);
            }
        }
    }

    // the stick: right (byte 1) and forward (byte 0), its length and its direction from the view
    StickAxis(c, cmd + 1, a0, stick, right, true);
    StickAxis(c, cmd, a0, stick, forward, false);
    Fld(c, F32(forward));
    St(c, 0) = X87(St(c, 0) * double(F32(forward)));
    Fld(c, F32(right));
    St(c, 0) = X87(St(c, 0) * double(F32(right)));
    St(c, 1) = X87(St(c, 1) + St(c, 0));  // faddp
    x87_pop(c);
    Fstp(c, a0);
    Fld(c, F32(a0));
    FrameCall(c, F, 0x00254229, kCrtSqrt, {});
    Fstp(c, a0);
    Fld(c, F32(a0));
    c.ecx = right;
    Fstp(c, stick);
    FrameCall(c, F, 0x0025423E, kVecToYaw, {});

    // the turn asked
    c.eax = R32(kDirectSteer);
    Zero(c, 4);
    x0 = x0 + F32(view_yaw);
    x0 = x0 - g(k90);
    Load(c, 3, g(k180));
    Copy(c, 1, 4);
    W32(a0, c.xmm[1].u[0]);
    bool turn_set = true;
    if (c.eax != 0) {
        Load(c, 0, F32(def + 0x4C));
        x0 = x0 * F32(right);
        x1 = x1 - x0;
    } else {
        Load(c, 2, F32(stick));
        // ucomiss xmm2, xmm4; lahf; test ah, 0x44; jnp: a stick of length zero asks no turn
        const bool unordered = std::isnan(x2) || std::isnan(x4);
        const uint32_t zf = (unordered || x2 == x4) ? 1 : 0, pf = unordered ? 1 : 0;
        const uint32_t cf = (unordered || x2 < x4) ? 1 : 0;
        c.eax = (c.eax & 0xFFFF00FFu) | ((zf << 6 | pf << 2 | 2u | cf) << 8);
        if (zf && !pf) {
            turn_set = false;
        } else {
            x0 = x0 - F32(veh + 0xE4);
            Copy(c, 1, 0);
            Load(c, 0, g(kMinus180));
            if (x0 >= x1) {
                Load(c, 2, g(k360));
                do x1 = x1 + x2;
                while (x0 >= x1);
            } else if (x1 > x3) {
                Load(c, 0, g(k360));
                do x1 = x1 - x0;
                while (x1 > x3);
            }
        }
    }
    if (turn_set) W32(a0, c.xmm[1].u[0]);

    // backing: a turn beyond 50 * forward + 105 is turned by 180 the other way
    Fld(c, F32(forward));
    St(c, 0) = X87(St(c, 0) * double(g(k50)));
    St(c, 0) = X87(St(c, 0) + double(g(k105)));
    Fstp(c, limit);
    Fld(c, F32(a0));
    Fabs(c);
    Fstp(c, view_yaw);
    Fld(c, F32(view_yaw));
    Fld(c, F32(limit));
    std::swap(St(c, 0), St(c, 1));  // fxch st1
    if (AbovePop2(c)) {
        if (x1 > x4)
            c.eax = 1;
        else if (x4 > x1)
            c.eax = 0xFFFFFFFFu;
        else
            c.eax = 0;
        x0 = float(int32_t(c.eax));
        x0 = x0 * x3;
        x1 = x1 - x0;
        W32(a0, c.xmm[1].u[0]);
        c.ebx = (c.ebx & 0xFFFFFF00u) | 1;
    }

    // the steering rate toward the turn, by at most +0x50 a second, within +-0x4c
    x0 = float(int32_t(R32(a1)));
    x0 = x0 * g(kMsecToSec);
    Load(c, 2, F32(def + 0x50));
    Load(c, 5, F32(kSteerRate));
    x2 = x2 * x0;
    Copy(c, 3, 4);
    x1 = x1 - x5;
    x3 = x3 - x2;
    WF32(dt_slot, x0);
    if (x3 > x1)
        Copy(c, 1, 3);
    else if (x1 > x2)
        Copy(c, 1, 2);
    x1 = x1 + x5;
    Copy(c, 2, 4);
    x2 = x2 - F32(def + 0x4C);
    WF32(kSteerRate, x1);
    if (x2 > x1) {
        Copy(c, 1, 2);
        WF32(kSteerRate, x1);
    } else if (x1 > F32(def + 0x4C)) {
        Load(c, 1, F32(def + 0x4C));
        WF32(kSteerRate, x1);
    }

    // the yaw (+0xe4, pitch and roll cleared) and +0x294 stepped by it, as shorts
    Load(c, 2, F32(veh + 0xE4));
    x0 = x0 * x1;
    Load(c, 1, g(kToShort));
    x2 = x2 + x0;
    x2 = x2 * x1;
    c.ecx = uint32_t(sse_cvtt(x2)) & 0xFFFF;
    Load(c, 2, g(kToDeg));
    x3 = float(int32_t(c.ecx));
    x3 = x3 * x2;
    WF32(veh + 0xE4, x3);
    WF32(veh + 0xE0, x4);
    WF32(veh + 0xE8, x4);
    Load(c, 3, F32(veh + 0x294));
    x3 = x3 - x0;
    x3 = x3 * x1;
    c.edx = uint32_t(sse_cvtt(x3)) & 0xFFFF;
    x0 = float(int32_t(c.edx));
    x0 = x0 * x2;
    WF32(veh + 0x294, x0);

    // the new heading's sine and cosine
    Load(c, 0, F32(veh + 0xE4));
    x0 = x0 * g(kDegToRad);
    WF32(a1, x0);
    c.eax = R32(a1);
    c.ecx = view_yaw;
    c.eax = limit;
    FrameCall(c, F, 0x0025444C, kSinCos, {R32(a1)});

    // the speed now: the velocity's length, negative when it points back from the heading
    Load(c, 1, F32(veh + 0x100));
    Load(c, 0, F32(veh + 0x104));
    Copy(c, 2, 1);
    x2 = x2 * x1;
    Copy(c, 1, 0);
    x1 = x1 * x0;
    x2 = x2 + x1;
    WF32(a1, x2);
    Fld(c, F32(a1));
    FrameCall(c, F, 0x00254480, kCrtSqrt, {});
    Fstp(c, a1);
    Fld(c, F32(a1));
    Load(c, 0, F32(veh + 0x104));
    Load(c, 4, F32(limit));
    Load(c, 1, F32(veh + 0x100));
    Load(c, 5, F32(view_yaw));
    Load(c, 2, F32(veh + 0x108));
    x0 = x0 * x4;
    x1 = x1 * x5;
    x0 = x0 + x1;
    Zero(c, 1);
    Fstp(c, a1);
    Load(c, 6, F32(a1));
    x2 = x2 * x1;
    x0 = x0 + x2;
    if (x1 > x0) {
        x6 = x6 * g(kMinusOne);
        WF32(a1, x6);
    }

    // the speed asked
    c.eax = R32(kDirectSteer);
    if (c.eax != 0) {
        Load(c, 0, F32(def + 0x44));
        x0 = x0 * F32(forward);
    } else {
        Load(c, 2, F32(def + 0x44));
        WF32(limit, x2);
        if (uint8_t(c.ebx) != 0) {
            Copy(c, 0, 1);
            x0 = x0 - x2;
        } else {
            Copy(c, 0, 2);
        }
        Fld(c, F32(a1));
        x0 = x0 * F32(stick);
        Fabs(c);
        Fstp(c, a1);
        Fld(c, F32(a1));
        Fld(c, F32(limit));
        St(c, 0) = X87(St(c, 0) * double(g(k07)));
        if (AbovePop2(c)) {  // below 0.7 of the top speed: slowed by a hard turn
            Fld(c, F32(a0));
            Fabs(c);
            Fstp(c, a0);
            Fld(c, F32(a0));
            Fld(c, g(k85));
            if (AbovePop2(c)) {
                Load(c, 3, g(k85));
                Copy(c, 2, 3);
                x2 = x2 - F32(a0);
                x2 = x2 / x3;
                Copy(c, 3, 2);
                x3 = x3 * x2;
                x3 = x3 * g(k08);
                x3 = x3 + g(k01);
                x3 = x3 * x0;
                Copy(c, 0, 3);
            } else {
                x0 = x0 * g(k01);
            }
        }
    }

    // the speed toward it by at most +0x48 a second; the velocity along the heading
    Load(c, 3, F32(def + 0x48));
    Load(c, 2, F32(dt_slot));
    x2 = x2 * x3;
    x0 = x0 - x6;
    x1 = x1 - x2;
    if (x1 > x0)
        Copy(c, 0, 1);
    else if (x0 > x2)
        Copy(c, 0, 2);
    x0 = x0 + x6;
    c.edi = R32(F);
    x5 = x5 * x0;
    WF32(veh + 0x100, x5);
    x4 = x4 * x0;
    WF32(veh + 0x104, x4);
    c.esi = R32(F + 4);
    c.ebp = R32(F + 8);
    c.ebx = R32(F + 12);
    c.esp = entry;
}

}  // namespace decomp

// the vehicle entity in eax; the command and the frame's milliseconds on the stack
DECOMP_FUNC(00254060) {
    decomp::Vehicle_PlayerInputToMove(ctx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}
