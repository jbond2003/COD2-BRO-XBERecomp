// Eight of the particle system's actions, decompiled: a colour shifted over each particle's life, a fixed move and
// a force added, both in the emitter's frame when the action asks for it, the particles turned to the angle one
// of the emitter's axes makes in the view, the particles moved along their own Frenet frame, and the emitters'
// action that makes new particles.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// An action (ecx) has its definition at +4; Apply gets the first and the end particle, the pool (+0x10 the emitter's
// matrix rows, +0x88 the particle size, then byte offsets into a particle: +0x8f its colour, +0x95 its age, +0x96
// its life, +0x97 its velocity, +0x9b its tangent, +0x9c normal, +0x9d binormal, +0x9e curvature, +0x9f torsion)
// and three more arguments, the last the time step (ret 0x18).
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {

// fx.cpp
void Mat44_TransformVector(uint32_t out, uint32_t m, uint32_t v);
void Mat44_TransformPoint(uint32_t out, uint32_t m, uint32_t pt);
uint32_t FxEmitter_AddParticle(uint32_t emitter, uint32_t particle, uint32_t e);

namespace {

// a vector (lanes 0 to 2) taken into the emitter's frame: lane i is row i's ((r0 v0 + r1 v1) + r2 v2), the rows at
// the pool's +0x10, +0x20, +0x30
void ToEmitterFrame(uint32_t pool, float v[3]) {
    float out[3];
    for (uint32_t i = 0; i < 3; i++) {
        const uint32_t row = pool + 0x10 + i * 0x10;
        float a = at<float>(row, 0) * v[0];
        const float b = at<float>(row, 4) * v[1];
        const float c = at<float>(row, 8) * v[2];
        a = a + b;
        out[i] = a + c;
    }
    for (int i = 0; i < 3; i++) v[i] = out[i];
}

// each particle from first to end (stride) at offset: its three floats get the vector added (vector + value).
// eax as the game's loop leaves it (eax_none when there are none), ecx the end, edx the stride
void AddToParticles(uint32_t first, uint32_t end, uint32_t stride, const float v[3], uint32_t eax_none) {
    X86Context& c = *t_ctx;
    uint32_t eax = eax_none;
    for (uint32_t p = first; p != end; p += stride) {
        const float x = at<float>(p, 0), y = at<float>(p, 4), z = at<float>(p, 8);
        at<float>(p, 4) = v[1] + y;
        at<float>(p, 0) = v[0] + x;
        at<float>(p, 8) = v[2] + z;
        eax = p + 8;
    }
    c.eax = eax;
    c.ecx = end;
    c.edx = stride;
}

// apsActionColorShift_Apply: between the start (def +8) and end (def +0x18) fractions of each particle's life its
// colour (three floats) goes from the definition's first colour (+0xc) to its second (+0x1c), clamped to 0x83eafc
// and 0x83eb20; the colour's fourth float kept. eax the end, ecx and edx as the game's loop leaves them
void apsActionColorShift_Apply(uint32_t action, uint32_t first, uint32_t end, uint32_t pool) {
    X86Context& c = *t_ctx;
    const uint32_t def = at<uint32_t>(action, 4);
    const float start = at<float>(def, 8), stop = at<float>(def, 0x18);
    float from[3], delta[3];
    for (uint32_t i = 0; i < 3; i++) {
        from[i] = at<float>(def, 0xC + i * 4);
        delta[i] = at<float>(def, 0x1C + i * 4) - from[i];
    }
    float span = stop - start;
    const float inv = g(0x0083EB20) / span;
    const uint32_t stride = at<uint32_t>(pool, 0x88);
    const uint32_t age_off = at<uint8_t>(pool, 0x95), life_off = at<uint8_t>(pool, 0x96);
    const uint32_t color_off = at<uint8_t>(pool, 0x8F);
    c.ecx = end;
    c.edx = color_off;
    if (first == end) {
        c.eax = end;
        return;
    }
    const float lo = g(0x0083EAFC), hi = g(0x0083EB20);
    uint32_t p = first;
    do {
        const float life = at<float>(p + life_off, 0);
        const float age = at<float>(p + age_off, 0);
        const float begin = life * start;
        if (age >= begin) {
            const float finish = life * stop;
            if (finish >= age) {
                float f = age - begin;
                f = f / life;
                f = f * inv;
                for (uint32_t i = 0; i < 3; i++) {
                    float v = delta[i] * f;
                    v = from[i] + v;
                    v = lo > v ? lo : v;
                    v = hi < v ? hi : v;
                    at<float>(p + color_off, i * 4) = v;
                }
            }
        }
        p += stride;
    } while (p != end);
    c.eax = end;
    c.ecx = life_off + end;
    c.edx = color_off + end + 0xC;
}

// apsActionMoveFixed_Apply: every particle moved by the definition's vector (+8, +0xc, +0x10), in the emitter's frame
// when its flag (+0x14) is set, times the time step
void apsActionMoveFixed_Apply(uint32_t action, uint32_t first, uint32_t end, uint32_t pool, float dt) {
    const uint32_t def = at<uint32_t>(action, 4);
    float v[3] = {at<float>(def, 8), at<float>(def, 0xC), at<float>(def, 0x10)};
    const uint32_t flag = at<uint32_t>(def, 0x14);
    uint32_t eax_none = flag;
    if (flag != 0) {
        ToEmitterFrame(pool, v);
        eax_none = at<uint32_t>(pool, 0x4C);
    }
    for (float& f : v) f = f * dt;
    AddToParticles(first, end, at<uint32_t>(pool, 0x88), v, eax_none);
}

// apsActionForce_Apply: every particle's velocity gets the definition's force (+8, +0xc, +0x10) times the time step,
// in the emitter's frame when its flag (+0x14) is set
void apsActionForce_Apply(uint32_t action, uint32_t first, uint32_t end, uint32_t pool, float dt) {
    const uint32_t def = at<uint32_t>(action, 4);
    float v[3] = {at<float>(def, 8), at<float>(def, 0xC), at<float>(def, 0x10)};
    for (float& f : v) f = f * dt;
    if (at<uint32_t>(def, 0x14) != 0) ToEmitterFrame(pool, v);
    const uint32_t off = at<uint8_t>(pool, 0x97);
    AddToParticles(first + off, end + off, at<uint32_t>(pool, 0x88), v, off);
}


// apsActionAngleToEmitter{X,Y,Z}_Apply: the angle of one of the emitter's axes (its matrix row at the pool's +0x10,
// +0x20 or +0x30) seen in the view: apsAtan2 of the row's dot products with the view's two axes (0x909960 and
// 0x909970, each ((x x' + y y') + z z')), plus 0x909980 - 0x83ed0c, times 0x909984, at the x87's precision, written
// to every particle's angle (the byte offset at the pool's +0x92). Nothing when both dot products are 0
void apsActionAngleToEmitter_Apply(uint32_t first, uint32_t end, uint32_t pool, uint32_t row) {
    X86Context& ctx = *t_ctx;
    const float offset = g(0x00909980) - g(0x0083ED0C);
    const float scale = g(0x00909984);
    float dot[2];
    for (uint32_t k = 0; k < 2; k++) {
        const uint32_t axis = 0x00909960 + k * 0x10;
        const float a = at<float>(pool, row) * g(axis);
        const float b = at<float>(pool, row + 4) * g(axis + 4);
        const float c = at<float>(pool, row + 8) * g(axis + 8);
        dot[k] = a + b;
        dot[k] = dot[k] + c;
    }
    if (dot[0] == 0.0f && dot[1] == 0.0f) return;
    Call(0x000A4AC0, {Bits(dot[0]), Bits(dot[1])});  // apsAtan2(y, x): the angle on the x87 stack
    double angle = X87_ST(0);
    x87_pop(ctx);
    angle = X87(angle + double(offset));
    angle = X87(angle * double(scale));
    const float value = float(angle);
    const uint32_t stride = at<uint32_t>(pool, 0x88);
    for (uint32_t p = first + at<uint8_t>(pool, 0x92); p < end; p += stride) at<float>(p, 0) = value;
}

// the scale that makes a vector of squared length sq unit length, as the game's SSE code has it: 0x7c8c20 (lane 0)
// when sq is 0, else rsqrtss of sq without its sign (and-not 0x7c8ba0) and one Newton step, (0x7c8be0 - r r a) r
// times 0x7c8bf0. A NaN square is not 0 and goes through the Newton step
float UnitScale(float sq) {
    if (sq == 0.0f) return g(0x007C8C20);
    const float a = std::bit_cast<float>(~title_global<uint32_t>(0x007C8BA0) & Bits(sq));
    const float r = 1.0f / std::sqrt(a);  // rsqrtss, exact as recompiled
    float e = r * r;
    e = e * a;
    float n = g(0x007C8BE0) - e;
    n = n * r;
    n = n * g(0x007C8BF0);
    return n;
}

// the three floats at p made unit length: the square ((x x + y y) + z z), each times UnitScale of it
void MakeUnit(uint32_t p) {
    float v[3] = {at<float>(p, 0), at<float>(p, 4), at<float>(p, 8)};
    float sq = v[0] * v[0];
    const float yy = v[1] * v[1];
    const float zz = v[2] * v[2];
    sq = sq + yy;
    sq = sq + zz;
    const float scale = UnitScale(sq);
    for (uint32_t i = 0; i < 3; i++) at<float>(p, i * 4) = v[i] * scale;
}

// the particle system's random number (seed 0x909f6c: 0x3039 - seed * 0x3e39b193, kept to 31 bits) as a float in
// [1, 2): its top 23 bits as the mantissa of 1
float ActionRandom() {
    uint32_t& seed = title_global<uint32_t>(0x00909F6C);
    const uint32_t r = (0x3039u - seed * 0x3E39B193u) & 0x7FFFFFFFu;
    seed = r;
    return std::bit_cast<float>((r >> 8) | 0x3F800000u);
}

// value clamped to [lo, hi]: lo when lo > value, else hi when value > hi (a NaN kept)
float Clamp(float value, float lo, float hi) {
    if (lo > value) return lo;
    if (value > hi) return hi;
    return value;
}

// apsActionFrenetMove_Apply: each particle moves along its own Frenet frame. Its velocity is its tangent times the
// speed (def +8); the tangent turns towards the normal by the curvature and the binormal away from it by the torsion
// (each times the time step), both are made unit length and the normal is their cross product. Then the curvature
// and torsion each drift by a random rate between the definition's min (+0xc, +0x1c) and max (+0x10, +0x20) times
// the time step and are clamped to [+0x14, +0x18] and [+0x24, +0x28]. Every vector is read back from the particle
// before each step, as the game does. eax, ecx and edx as the game's loop leaves them, xmm0 the last torsion
void apsActionFrenetMove_Apply(uint32_t action, uint32_t first, uint32_t end, uint32_t pool, float dt) {
    X86Context& c = *t_ctx;
    const uint32_t def = at<uint32_t>(action, 4);
    const float speed = at<float>(def, 8);
    const float curv_min = at<float>(def, 0xC), curv_max = at<float>(def, 0x10);
    const float curv_lo = at<float>(def, 0x14), curv_hi = at<float>(def, 0x18);
    const float tors_min = at<float>(def, 0x1C), tors_max = at<float>(def, 0x20);
    const float tors_lo = at<float>(def, 0x24), tors_hi = at<float>(def, 0x28);
    const uint32_t stride = at<uint32_t>(pool, 0x88);
    uint32_t velocity = first + at<uint8_t>(pool, 0x97);
    uint32_t tangent = first + at<uint8_t>(pool, 0x9B);
    uint32_t normal = first + at<uint8_t>(pool, 0x9C);
    uint32_t binormal = first + at<uint8_t>(pool, 0x9D);
    uint32_t curvature = first + at<uint8_t>(pool, 0x9E);
    uint32_t torsion = first + at<uint8_t>(pool, 0x9F);
    float xmm0 = curv_max;
    if (velocity < end) {
        const float tors_range = tors_max - tors_min;
        const float curv_range = curv_max - curv_min;
        do {
            float t[3], n[3], b[3];
            for (uint32_t i = 0; i < 3; i++) t[i] = at<float>(tangent, i * 4);
            for (uint32_t i = 0; i < 3; i++) at<float>(velocity, i * 4) = t[i] * speed;
            // the tangent turned by the curvature
            float k = at<float>(curvature, 0);
            for (uint32_t i = 0; i < 3; i++) n[i] = at<float>(normal, i * 4);
            for (uint32_t i = 0; i < 3; i++) t[i] = at<float>(tangent, i * 4);
            for (uint32_t i = 0; i < 3; i++) {
                float d = n[i] * k;
                d = d * dt;
                t[i] = t[i] + d;
            }
            for (uint32_t i = 0; i < 3; i++) at<float>(tangent, i * 4) = t[i];
            // the binormal by the torsion
            float tau = at<float>(torsion, 0);
            for (uint32_t i = 0; i < 3; i++) n[i] = at<float>(normal, i * 4);
            for (uint32_t i = 0; i < 3; i++) b[i] = at<float>(binormal, i * 4);
            for (uint32_t i = 0; i < 3; i++) {
                float d = n[i] * tau;
                d = d * dt;
                b[i] = b[i] - d;
            }
            for (uint32_t i = 0; i < 3; i++) at<float>(binormal, i * 4) = b[i];
            MakeUnit(tangent);
            MakeUnit(binormal);
            // normal = tangent x binormal
            for (uint32_t i = 0; i < 3; i++) t[i] = at<float>(tangent, i * 4);
            for (uint32_t i = 0; i < 3; i++) b[i] = at<float>(binormal, i * 4);
            for (uint32_t i = 0; i < 3; i++) {
                const uint32_t j = (i + 1) % 3, l = (i + 2) % 3;
                const float p = t[j] * b[l];
                const float q = t[l] * b[j];
                n[i] = p - q;
            }
            for (uint32_t i = 0; i < 3; i++) at<float>(normal, i * 4) = n[i];
            // the curvature and torsion drift
            const float one = g(0x0083EB20);
            float r = ActionRandom() - one;
            r = r * curv_range;
            r = r + curv_min;
            r = r * dt;
            at<float>(curvature, 0) = r + at<float>(curvature, 0);
            r = ActionRandom() - one;
            r = r * tors_range;
            r = r + tors_min;
            r = r * dt;
            at<float>(torsion, 0) = r + at<float>(torsion, 0);
            at<float>(curvature, 0) = Clamp(at<float>(curvature, 0), curv_lo, curv_hi);
            xmm0 = Clamp(at<float>(torsion, 0), tors_lo, tors_hi);
            velocity += stride;
            tangent += stride;
            binormal += stride;
            normal += stride;
            curvature += stride;
            at<float>(torsion, 0) = xmm0;
            torsion += stride;
        } while (velocity < end);
    }
    c.eax = velocity;
    c.ecx = tangent;
    c.edx = torsion;
    c.xmm[0].f[0] = xmm0;
}

// the three floats at p set to v (the game's movups of four lanes with the fourth put back)
void StoreXyz(uint32_t p, const float v[3]) {
    for (uint32_t i = 0; i < 3; i++) at<float>(p, i * 4) = v[i];
}

// a particle generator (the emitter action's definition holds 16): its vtable slot 1 fills n floats at out (thiscall,
// ret 8), called at the game's esp (esp0)
void Generate(uint32_t gen, uint32_t n, uint32_t out) {
    CallReg(&X86Context::ecx, gen, at<uint32_t>(at<uint32_t>(gen, 0), 4), {n, out});
}

// one float from a generator into out, or fallback without one
float Generate1(uint32_t gen, uint32_t out, float fallback) {
    if (gen == 0) return fallback;
    Generate(gen, 1, out);
    return at<float>(out, 0);
}

// three floats from a generator into out (16 bytes), or the four words at 0x7c8c00 without one
void Generate3(uint32_t gen, uint32_t out) {
    if (gen != 0) {
        Generate(gen, 3, out);
        return;
    }
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, i * 4) = title_global<uint32_t>(0x007C8C00 + i * 4);
}

// apsActionEmitter_Apply, the emitters' action (SrcA, Brst, RSpn): the action's vtable slot 5 (pool, time step) says
// how many particles to make, at most up to the pool's capacity (+0xa8 less its count +0xc0, compared signed). Each
// is built in one particle on the stack (zeroed once, the pool's size +0x88) from the 16 generators of the action's
// definition (+0xc), always called in the game's order whether or not the pool keeps the field (its flags +0x84,
// each field's byte offset at +0x8d on), and added to the pool with FxEmitter_AddParticle. The particles are spread
// along the emitter's path since the last frame: from +0x50 to its matrix's origin row (in the copy of its matrix
// +0x10 at the game's frame +0x150), in steps of 1/count, the copy's origin row moved to each one; positions,
// velocities (with flag 0x8000 their tangent, normal and binormal) and spins taken through that matrix unless the
// byte at +0xae has flag 2. The work areas are the game's own, in its 16-aligned frame below the entry esp. eax
// as the game leaves it
uint32_t apsActionEmitter_Apply(uint32_t action, uint32_t pool, uint32_t dt_bits, uint32_t entry) {
    X86Context& c = *t_ctx;
    const uint32_t esp0 = ((entry - 4) & ~15u) - 0x350;  // the game's esp after its pushes
    const auto L = [&](uint32_t off) { return esp0 + off; };
    c.esp = esp0;
    int32_t count = int32_t(CallReg(&X86Context::ecx, action, at<uint32_t>(at<uint32_t>(action, 0), 0x14),
                                    {pool, dt_bits}));
    if (count <= 0) return uint32_t(count);
    const uint32_t have = at<uint32_t>(pool, 0xC0);
    const uint32_t cap = at<uint32_t>(pool, 0xA8);
    if (!(Wrap(have + uint32_t(count)) < int32_t(cap))) count = Wrap(cap - have);
    if (count <= 0) return uint32_t(count);
    const uint32_t def = at<uint32_t>(action, 0xC);
    uint32_t gen[16];
    for (uint32_t i = 0; i < 16; i++) gen[i] = at<uint32_t>(def, i * 4);
    const uint32_t particle = L(0x210), matrix = L(0x150), origin = matrix + 0x30;
    const uint32_t stride = at<uint32_t>(pool, 0x88);
    for (uint32_t i = 0; i < (stride >> 2); i++) at<uint32_t>(particle, i * 4) = 0;
    for (uint32_t i = 0; i < (stride & 3); i++) at<uint8_t>(particle, (stride & ~3u) + i) = 0;
    for (uint32_t i = 0; i < 16; i++) at<uint32_t>(matrix, i * 4) = at<uint32_t>(pool, 0x10 + i * 4);
    // the path: position the next particle's point, step the move per particle (four lanes each)
    float position[4], step[4];
    if (count > 1) {
        const float inv = g(0x0083EB20) / float(count);
        for (uint32_t i = 0; i < 4; i++) {
            const float from = at<float>(pool, 0x50 + i * 4);
            float d = at<float>(origin, i * 4) - from;
            d = d * inv;
            step[i] = d;
            position[i] = from + d;
        }
    } else {
        for (uint32_t i = 0; i < 4; i++) {
            step[i] = g(0x007C8C00 + i * 4);
            position[i] = at<float>(origin, i * 4);
        }
    }
    const float one = g(0x0083EB20);
    const auto flags = [&] { return at<uint32_t>(pool, 0x84); };
    const auto field = [&](uint32_t at_off) { return particle + at<uint8_t>(pool, at_off); };
    const auto in_world = [&] { return (at<uint8_t>(pool, 0xAE) & 2) != 0; };
    uint32_t eax = 0;
    for (int32_t left = count; left != 0; left--) {
        for (uint32_t i = 0; i < 4; i++) {
            at<float>(origin, i * 4) = position[i];
            position[i] = position[i] + step[i];
        }
        // the point (generator 0), through the matrix
        Generate3(gen[0], L(0xA0));
        if (!in_world()) {
            Mat44_TransformPoint(L(0x310), matrix, L(0xA0));
            for (uint32_t i = 0; i < 4; i++) at<uint32_t>(L(0xA0), i * 4) = at<uint32_t>(L(0x310), i * 4);
        }
        for (uint32_t i = 0; i < 3; i++) at<uint32_t>(particle, i * 4) = at<uint32_t>(L(0xA0), i * 4);
        // size and width (generators 1 and 2)
        float x = Generate1(gen[1], L(0x28), one);
        if (flags() & 2) at<float>(field(0x8D), 0) = x;
        x = Generate1(gen[2], L(0xD8), one);
        if (flags() & 4) at<float>(field(0x8E), 0) = x;
        // colour (3), alpha (4)
        if (flags() & 8) {
            if (gen[3] != 0) Generate(gen[3], 3, L(0x1A0));
            else for (uint32_t i = 0; i < 4; i++) at<float>(L(0x1A0), i * 4) = one;
            for (uint32_t i = 0; i < 3; i++) at<uint32_t>(field(0x8F), i * 4) = at<uint32_t>(L(0x1A0), i * 4);
        }
        if (flags() & 0x10) at<float>(field(0x90), 0) = Generate1(gen[4], L(0xC4), one);
        // rotation (5): a quaternion from three angles, else none
        if (flags() & 0x20) {
            const uint32_t q = field(0x91);
            if (gen[5] != 0) {
                Generate(gen[5], 3, L(0x140));
                Call(0x000A00F0, {L(0x320), at<uint32_t>(L(0x140), 0), at<uint32_t>(L(0x140), 4),
                                  at<uint32_t>(L(0x140), 8)});  // Quat_FromEuler
                for (uint32_t i = 0; i < 4; i++) at<uint32_t>(q, i * 4) = at<uint32_t>(L(0x320), i * 4);
            } else {
                for (uint32_t i = 0; i < 3; i++) at<float>(q, i * 4) = 0.0f;
                at<float>(q, 0xC) = one;
            }
        }
        // angle (6), height (7), frame (8), the age 0, life (9), peak (10)
        x = Generate1(gen[6], L(0xCC), one);
        if (flags() & 0x40) at<float>(field(0x92), 0) = x;
        x = Generate1(gen[7], L(0xBC), one);
        if (flags() & 0x80) at<float>(field(0x93), 0) = x;
        x = Generate1(gen[8], L(0xDC), 0.0f);
        if (flags() & 0x100) at<float>(field(0x94), 0) = x;
        at<float>(field(0x95), 0) = 0.0f;
        x = Generate1(gen[9], L(0xD0), one);
        at<float>(field(0x96), 0) = x;
        x = Generate1(gen[10], L(0xD4), one);
        if (flags() & 0x1000) at<float>(field(0x98), 0) = x;
        // velocity (11), through the matrix's rows; with flag 0x8000 the Frenet frame along it
        if (flags() & 0x800) {
            const uint32_t v = L(0x80);
            Generate3(gen[11], v);
            if (!in_world()) {
                Mat44_TransformVector(L(0x340), matrix, v);
                for (uint32_t i = 0; i < 4; i++) at<uint32_t>(v, i * 4) = at<uint32_t>(L(0x340), i * 4);
            }
            for (uint32_t i = 0; i < 3; i++) at<uint32_t>(field(0x97), i * 4) = at<uint32_t>(v, i * 4);
            if (flags() & 0x8000) {
                float t[3] = {at<float>(v, 0), at<float>(v, 4), at<float>(v, 8)};
                float sq = t[0] * t[0];
                float yy = t[1] * t[1];
                float zz = t[2] * t[2];
                sq = sq + yy;
                sq = sq + zz;
                float s = UnitScale(sq);
                for (float& f : t) f = f * s;
                // across: (z, 0, -x) of the tangent, or (y, -x, 0) when its z is 0 (the sign by 0x7c8ba0)
                const float neg_x = std::bit_cast<float>(Bits(t[0]) ^ title_global<uint32_t>(0x007C8BA0));
                float n[3];
                if (t[2] == 0.0f) n[0] = t[1], n[1] = neg_x, n[2] = 0.0f;
                else n[0] = t[2], n[1] = 0.0f, n[2] = neg_x;
                sq = n[0] * n[0];
                yy = n[1] * n[1];
                zz = n[2] * n[2];
                sq = sq + yy;
                sq = sq + zz;
                s = UnitScale(sq);
                for (float& f : n) f = f * s;
                // binormal = tangent x normal
                float b[3];
                for (uint32_t i = 0; i < 3; i++) {
                    const uint32_t j = (i + 1) % 3, l = (i + 2) % 3;
                    const float p = t[j] * n[l];
                    const float q = t[l] * n[j];
                    b[i] = p - q;
                }
                StoreXyz(field(0x9B), t);
                StoreXyz(field(0x9C), n);
                StoreXyz(field(0x9D), b);
            }
        }
        // spin (13), through the matrix's rows
        if (flags() & 0x4000) {
            const uint32_t v = L(0x10);
            Generate3(gen[13], v);
            if (!in_world()) {
                Mat44_TransformVector(L(0x330), matrix, v);
                for (uint32_t i = 0; i < 4; i++) at<uint32_t>(v, i * 4) = at<uint32_t>(L(0x330), i * 4);
            }
            for (uint32_t i = 0; i < 3; i++) at<uint32_t>(field(0x9A), i * 4) = at<uint32_t>(v, i * 4);
        }
        // spin rate (12), curvature (14), torsion (15); three more fields cleared
        x = Generate1(gen[12], L(0xC8), 0.0f);
        if (flags() & 0x2000) at<float>(field(0x99), 0) = x;
        x = Generate1(gen[14], L(0xB8), 0.0f);
        if (flags() & 0x40000) at<float>(field(0x9E), 0) = x;
        x = Generate1(gen[15], L(0xC0), 0.0f);
        if (flags() & 0x80000) at<float>(field(0x9F), 0) = x;
        if (flags() & 0x800000) at<float>(field(0xA3), 0) = 0.0f;
        if (flags() & 0x2000000) at<float>(field(0xA5), 0) = 0.0f;
        if (flags() & 0x100000) at<float>(field(0xA0), 0) = 0.0f;
        eax = FxEmitter_AddParticle(pool, particle, esp0 - 8);
    }
    return eax;
}

}  // namespace
}  // namespace decomp

// the action in ecx; the first and end particles, the pool, two more and the time step on the stack (ret 0x18)
DECOMP_FUNC(000A1BC0) {
    decomp::apsActionColorShift_Apply(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0x18;
}

DECOMP_FUNC(000A39F0) {
    decomp::apsActionMoveFixed_Apply(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                     decomp::ArgF(ctx, 5));
    ctx.esp += 4 + 0x18;
}

DECOMP_FUNC(000A3BB0) {
    decomp::apsActionForce_Apply(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                 decomp::ArgF(ctx, 5));
    ctx.esp += 4 + 0x18;
}

// the emitter's X, Y and Z axes: the first and end particles and the pool on the stack, three more unused (ret 0x18)
DECOMP_FUNC(000A1FA0) {
    decomp::apsActionAngleToEmitter_Apply(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 0x10);
    ctx.esp += 4 + 0x18;
}

DECOMP_FUNC(000A20C0) {
    decomp::apsActionAngleToEmitter_Apply(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 0x20);
    ctx.esp += 4 + 0x18;
}

DECOMP_FUNC(000A21E0) {
    decomp::apsActionAngleToEmitter_Apply(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 0x30);
    ctx.esp += 4 + 0x18;
}

DECOMP_FUNC(000A2300) {
    decomp::apsActionFrenetMove_Apply(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                      decomp::ArgF(ctx, 5));
    ctx.esp += 4 + 0x18;
}

// the emitters' action in ecx; the first and end particles, the pool, two more and the time step on the stack
// (ret 0x18); its frame from the entry esp
DECOMP_FUNC(000A2E40) {
    const uint32_t entry = ctx.esp;
    ctx.eax = decomp::apsActionEmitter_Apply(ctx.ecx, decomp::Arg(ctx, 2), decomp::Arg(ctx, 5), entry);
    ctx.esp = entry + 4 + 0x18;
}
