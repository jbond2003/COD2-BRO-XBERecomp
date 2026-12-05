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
