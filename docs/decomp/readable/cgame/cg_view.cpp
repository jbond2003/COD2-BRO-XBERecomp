// Reference only, not compiled: the readable versions of functions of src/decomp/cgame/cg_view.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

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

// the channel in edi; the answer in xmm0, eax the octaves as the game's loop leaves it
DECOMP_FUNC(002B7060) {
    const float v = decomp::CameraShake_NoiseSample(ctx.edi);
    ctx.eax = decomp::at<uint32_t>(ctx.edi, 4);
    ctx.xmm[0].f[0] = v;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// a random float from -1 to 1 (rand() / 16383.5 - 1)
float Random() {
    const float r = float(int32_t(Call(kRand, {}))) * g(0x0083ECF8);
    return r - g(0x0083EB20);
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

// whether the weapon has aim down the sights (+0x6dc)
bool HasAds() { return at<uint32_t>(WeaponDef(), 0x6DC) != 0; }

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

float F_qcommon_perp(uint32_t a) { return kernel::G<float>(a); }
