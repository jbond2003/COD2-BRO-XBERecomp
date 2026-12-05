// The client game's view: camera shakes, shell shock, the view's place and angles. Adapted from cg_view.cpp of
// SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); names and addresses are his.
// Each function was checked against the game's own code; where his version adds a feature of his engine, this one
// keeps the game's behaviour.
#include "decomp/decomp.h"

#include <cmath>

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

// the bob's size: the stance's bob scale (stand, crouch or prone cvar) times the speed, at most cap
float BobAmplitude(float speed, float cap) {
    const int32_t stance = title_global<int32_t>(0x009725F8);
    float scale;
    if (stance == title_global<int32_t>(0x00972970))
        scale = g(0x0094AA90);
    else if (stance == title_global<int32_t>(0x00972974))
        scale = g(0x00947E80);
    else
        scale = g(0x0094A6A0);
    const float amplitude = scale * speed;
    return amplitude > cap ? cap : amplitude;
}

// the view bob's up and down at this point of the bob cycle (x87, as the game returns it)
double CG_BobCycleLateral(float cycle, float speed, float cap) {
    const float amplitude = BobAmplitude(speed, cap);
    double v = X87(double(cycle) * double(g(0x0083100C)));
    v = X87(v + double(g(0x0083ED0C)));
    v = std::sin(v);
    v = X87(v * double(g(0x0083ECA0)));
    const double w = std::sin(X87(double(cycle) + double(cycle)));
    v = X87(v + w);
    v = X87(v * double(amplitude));
    return X87(v * double(g(0x0083EB58)));
}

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

}  // namespace decomp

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

// the cycle and speed on the stack, the cap in xmm1; the answer on the x87 stack
DECOMP_FUNC(00276D50) {
    x87_push(ctx, decomp::CG_BobCycleLateral(decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1), ctx.xmm[1].f[0]));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00276D00) {
    x87_push(ctx, decomp::CG_BobCycleVertical(decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1), ctx.xmm[1].f[0]));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00278E50) {
    decomp::CG_StepOffset();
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
