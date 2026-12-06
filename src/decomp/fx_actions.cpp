// Six of the particle system's actions, decompiled: a colour shifted over each particle's life, a fixed move and
// a force added, both in the emitter's frame when the action asks for it, and the particles turned to the angle one
// of the emitter's axes makes in the view.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// An action (ecx) has its definition at +4; Apply gets the first and the end particle, the pool (+0x10 the emitter's
// matrix rows, +0x88 the particle size, then byte offsets into a particle: +0x8f its colour, +0x95 its age, +0x96
// its life, +0x97 its velocity) and three more arguments, the last the time step (ret 0x18).
#include "decomp/decomp.h"

namespace decomp {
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
