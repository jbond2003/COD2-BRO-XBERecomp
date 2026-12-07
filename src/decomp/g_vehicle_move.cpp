// The server game's vehicles, their move: Vehicle_SlideMove, the vehicle's body (its vehicle slot, entity +0x248) moved
// by its velocity and kept off the entities around it, then pushed by what it hit.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {

namespace {

constexpr uint32_t kVehicleDefs = 0x00950A28;          // the vehicle defs' pointers
constexpr uint32_t kLevelTime = 0x0098540C;            // level.time, in milliseconds
constexpr uint32_t kClipEntities = 0x0098E960;         // the entities gathered for the clip (+0x30 cleared once)
constexpr uint32_t kClipEntitiesOnce = 0x0098EB90;     // bit 1: that list cleared
constexpr uint32_t kChkStk = 0x001F0FB0;               // _chkstk (its return address left below the frame)
constexpr uint32_t kGatherEntities = 0x002529C0;       // the entities within a radius of the vehicle, into two lists
constexpr uint32_t kGetWorldTagMatrix = 0x002E3780;    // G_DObjGetWorldTagMatrix(ent, tag, out 4x4)
constexpr uint32_t kClipAgainstEntities = 0x00259DF0;  // Vehicle_ClipAgainstEntities: a move clipped; al, hit
constexpr uint32_t kCrtSqrt = 0x0033ACF4;              // __CIsqrt: its argument and result on the x87 stack
constexpr uint32_t kVectorNormalize2 = 0x002975C0;     // VectorNormalize2 (in in esi, out in edi)
constexpr uint32_t kApplyPush = 0x0025A400;            // Vehicle_ApplyPush(ent, dir, scale, spin, extra)

uint32_t R32(uint32_t a) { return kernel::R32(a); }
void W32(uint32_t a, uint32_t v) { kernel::W32(a, v); }
float F32(uint32_t a) { return title_global<float>(a); }
void WF32(uint32_t a, float v) { title_global<float>(a) = v; }

// four lanes, the way the game's packed SSE code (movaps, mulps, addps, divps) holds them
X86Xmm Load4(uint32_t a) {
    X86Xmm v;
    for (uint32_t i = 0; i < 4; i++) v.u[i] = R32(a + i * 4);
    return v;
}
void Store4(uint32_t a, const X86Xmm& v) {
    for (uint32_t i = 0; i < 4; i++) W32(a + i * 4, v.u[i]);
}
X86Xmm Splat(float f) {
    X86Xmm v;
    for (float& x : v.f) x = f;
    return v;
}
// a movss load (upper lanes zero)
X86Xmm Low(float f) {
    X86Xmm v{};
    v.f[0] = f;
    return v;
}
X86Xmm Mul(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.f[i] = a.f[i] * b.f[i];
    return v;
}
X86Xmm Add(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.f[i] = a.f[i] + b.f[i];
    return v;
}
X86Xmm Div(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.f[i] = a.f[i] / b.f[i];
    return v;
}

// a call at the game's esp with its return address: the arguments pushed below esp, the registers as they stand in
// ctx; eax, ecx, edx, the xmm and x87 registers come back as the callee leaves them, and esp at its arguments (the
// game pops them later, or not at all)
void GameCall(uint32_t esp, uint32_t ret, uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    c.esp = esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        W32(c.esp, *--p);
    }
    c.esp -= 4;
    W32(c.esp, ret);
    X86GuestFp guest_fp(c);
    x86_icall(c, kernel::g_base, fn);
}

// __CIsqrt of a float the game loads from its frame (fld), its result stored back there (fstp)
float Sqrt(uint32_t esp, uint32_t ret, uint32_t slot) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, double(F32(slot)));
    GameCall(esp, ret, kCrtSqrt, {});
    WF32(slot, float(X87_ST(0)));
    x87_pop(ctx);
    return F32(slot);
}

}  // namespace

// Vehicle_SlideMove(ent in ebx, msec, move, force): the vehicle slot's (ent +0x248) position (+0xc0) moved by its
// velocity (+0x100) over msec when move is set, then kept off the entities within 200 units (gathered into two lists
// in the frame, the static clip list at 0x98e960). Three probes go out from the position along the vehicle's axes (the
// tag matrix of its +0x2bc: forward plus side, side minus forward, side), each as long as the def's (+0x70 scaled less
// +0x68; the last scaled again); the next one starts where a probe stopped, pulled back along it by its length (plus
// one after a hit), and a hit starts the probes over from the second; at most three hits. With move set the new
// position is kept when fewer than three probes hit (or force is set) and its height changed by less than 0x83f01c;
// after a hit a vehicle faster than 0x83ec84 whose +0x304 time is over a second old takes a push (Vehicle_ApplyPush)
// along the last hit's normal, as strong as its speed less 0x83eb5c over 0x83ed04, times one less the velocity's
// direction along that normal (clamped to 0..1), kept in +0x334 with +0x330 set. Returns the hits. The frame (an
// aligned 0x1908 bytes), its locals, the calls and their registers sit where the game's do: the clip keeps pointers
// into the frame
uint32_t Vehicle_SlideMove(uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t ent = ctx.ebx;
    // push ebp; mov ebp, esp; and esp, -16; _chkstk(0x1908); push esi; push edi
    const uint32_t frame = entry - 4;
    W32(frame, ctx.ebp);
    ctx.ebp = frame;
    const uint32_t aligned = frame & ~15u;
    W32(aligned - 4, 0x0025BD20);
    W32(aligned - 8, ctx.ecx);
    const uint32_t s = aligned - 0x1908 - 8;
    W32(s + 4, 0x0025BD20);
    auto arg = [&](uint32_t i) { return R32(frame + 8 + i * 4); };

    const uint32_t veh = at<uint32_t>(ent, 0x248);
    const float dt = float(int32_t(arg(0)));
    ctx.xmm[0].f[0] = dt;
    const float seconds = dt * g(0x0083EB4C);
    ctx.xmm[0].f[0] = seconds;
    W32(s + 0x18, veh);
    const uint32_t pos = veh + 0xC0;
    const uint32_t def = R32(uint32_t(int32_t(at<int16_t>(veh, 0x178))) * 4 + kVehicleDefs);
    W32(s + 4, ctx.esi);
    W32(s, ctx.edi);
    ctx.esi = def;
    // the start: the position, moved by the velocity over msec
    const uint32_t start = s + 0x40;
    if (arg(1) != 0) {
        float v = at<float>(pos, 0x40) * seconds;
        v = v + at<float>(pos, 0);
        WF32(start, v);
        v = at<float>(pos, 0x44) * seconds;
        v = v + at<float>(pos, 4);
        WF32(start + 4, v);
        v = at<float>(pos, 0x48) * seconds;
        v = v + at<float>(pos, 8);
        WF32(start + 8, v);
        ctx.xmm[1] = Low(v);
    } else {
        W32(start, R32(pos));
        W32(start + 4, R32(pos + 4));
        W32(start + 8, R32(pos + 8));
        ctx.xmm[0] = Low(F32(pos + 8));
    }
    // the two entity lists in the frame: {list, count}
    const uint32_t list_a = s + 0x900, list_b = s + 0xF0;
    W32(s + 0x1904, 0);
    W32(s + 0x8F4, 0);
    W32(s + 0x1900, list_a);
    W32(s + 0x8F0, list_b);
    if (!(title_global<uint8_t>(kClipEntitiesOnce) & 1)) {
        title_global<uint32_t>(kClipEntitiesOnce) |= 1;
        for (uint32_t i = 0; i < 0x200; i += 4) title_global<uint32_t>(kClipEntities + 0x30 + i) = 0;
        ctx.edi = kClipEntitiesOnce;
    }
    ctx.eax = ctx.ecx = ctx.edx = pos;
    GameCall(s, 0x0025BE26, kGatherEntities,
             {ent, 0x43480000, at<uint32_t>(ent, 0x2A8), list_a, list_b, kClipEntities});  // 200.0

    // the vehicle's axes: its tag matrix (rows of 16 bytes)
    const uint32_t matrix = s + 0xB0;
    {
        const uint32_t v = R32(s + 0x18);
        ctx.edx = v;
        ctx.eax = at<uint32_t>(v, 0x2BC);
        ctx.ecx = matrix;
        GameCall(s - 0x18, 0x0025BE3F, kGetWorldTagMatrix, {ent, ctx.eax, matrix});
    }
    const uint32_t forward = s + 0x60, side = s + 0x30;
    for (uint32_t i = 0; i < 12; i += 4) W32(forward + i, R32(matrix + i));
    const float reach0 = at<float>(def, 0x70) * g(0x0083EB24);
    for (uint32_t i = 0; i < 12; i += 4) W32(side + i, R32(matrix + 0x20 + i));
    const float back = at<float>(def, 0x68);
    const float reach = reach0 - back;
    WF32(s + 0x2C, reach);
    // the three probe directions in the matrix's place, each probe's length (s + 0x54)
    const float along = g(0x008FEFFC), across = g(0x008FF000);
    const X86Xmm f4 = Load4(forward), side4 = Mul(Splat(along), Load4(side));
    Store4(matrix, Add(Mul(Splat(across), f4), side4));
    const uint32_t lengths = s + 0x54;
    WF32(lengths, back);
    WF32(lengths + 4, back);
    Store4(matrix + 0x20, side4);
    W32(s + 0x50, 0);
    Store4(matrix + 0x10, Add(Mul(Splat(0.0f - across), f4), side4));
    WF32(lengths + 8, back * g(0x0083F008));

    // the probes
    const uint32_t dir = s + 0x70, end = s + 0x60, stop = s + 0x30, scaled = s + 0x10;
    int32_t hits = 0, probe = 0;
    ctx.esi = 0;
    ctx.edi = 0;
    while (hits < 3) {
        W32(s + 0x1C, R32(lengths + uint32_t(probe) * 4));
        Store4(dir, Load4(matrix + uint32_t(probe) * 16));
        // the direction normalized: 1/sqrt by the rsqrt step (rsqrtss, one Newton step), as the game does it
        const X86Xmm d = Load4(dir);
        X86Xmm sq = Mul(d, d);
        const X86Xmm spread1 = Splat(sq.f[1]);
        float len2 = sq.f[0] + sq.f[1];
        len2 = len2 + sq.f[2];
        sq.f[0] = len2;
        const X86Xmm zero = Load4(0x0082E680);
        Store4(s + 0xA0, sq);
        X86Xmm length = sq;
        if (len2 == zero.f[0] || std::isnan(len2) || std::isnan(zero.f[0])) {
            Store4(s + 0x80, Load4(s + 0xA0));
            length = Load4(s + 0x80);
            ctx.xmm[4] = spread1;
        } else {
            const X86Xmm half = Load4(0x0082E670);
            Store4(s + 0x90, sq);
            const float rs = 1.0f / std::sqrt(len2);
            WF32(s + 0x90, rs);
            const X86Xmm r = Load4(s + 0x90);
            const float a = len2 * r.f[0];
            X86Xmm a2 = sq;
            a2.f[0] = a * r.f[0];
            X86Xmm t = Load4(0x0082E660);
            t.f[0] = t.f[0] - a2.f[0];
            t.f[0] = t.f[0] * a;
            t.f[0] = t.f[0] * half.f[0];
            length = t;
            Store4(s + 0x80, length);
            ctx.xmm[4] = half;
            ctx.xmm[5] = a2;
        }
        const X86Xmm n = Div(d, Splat(length.f[0]));
        Store4(dir, n);
        const float k = probe == 2 ? g(0x0083ED28) : g(0x0083EB20);
        const float step = k * F32(s + 0x2C);
        WF32(scaled, step);
        const X86Xmm offset = Mul(n, Splat(step));
        const X86Xmm to = Add(Load4(start), offset);
        Store4(end, to);
        ctx.xmm[0] = Splat(step);
        ctx.xmm[1] = to;
        ctx.xmm[2] = offset;
        ctx.xmm[3] = Splat(length.f[0]);
        ctx.eax = list_b, ctx.ecx = list_a, ctx.edx = end;
        ctx.esi = uint32_t(hits), ctx.edi = uint32_t(probe);
        GameCall(s, 0x0025C0B4, kClipAgainstEntities, {ent, list_a, list_b, kClipEntities, end, R32(s + 0x1C), stop});
        float pull;
        if (ctx.eax & 0xFF) {
            // the hit's normal (s + 0x20): from the probe's end back to where it stopped
            const float dz = F32(stop + 8) - F32(end + 8);
            const float dy = F32(stop + 4) - F32(end + 4);
            const float dx = F32(stop) - F32(end);
            const float zz = dz * dz;
            WF32(s + 0x28, dz);
            const float yy = dy * dy;
            WF32(s + 0x24, dy);
            float sum = zz + yy;
            const float xx = dx * dx;
            sum = sum + xx;
            WF32(s + 0x14, sum);
            x87_push(ctx, double(F32(s + 0x14)));
            hits++;
            ctx.esi = uint32_t(hits);
            W32(s + 0x50, uint32_t(hits));
            WF32(s + 0x20, dx);
            ctx.xmm[0] = Low(dx);
            ctx.xmm[1] = Low(xx);
            ctx.xmm[2] = Low(yy);
            ctx.xmm[3] = Low(sum);
            GameCall(s, 0x0025C126, kCrtSqrt, {});
            WF32(s + 0x14, float(X87_ST(0)));
            x87_pop(ctx);
            x87_push(ctx, double(F32(s + 0x14)));
            WF32(s + 0x14, float(X87_ST(0)));
            x87_pop(ctx);
            x87_push(ctx, double(g(0x0083EAFC)));
            x87_push(ctx, double(F32(s + 0x14)));
            const double len = X87_ST(0), none = X87_ST(1);
            x87_pop(ctx);
            x87_pop(ctx);
            if (!(len == none)) {
                const float inv = g(0x0083EB20) / F32(s + 0x14);
                WF32(s + 0x20, inv * F32(s + 0x20));
                const float ny = inv * F32(s + 0x24);
                const float nz = inv * F32(s + 0x28);
                WF32(s + 0x24, ny);
                WF32(s + 0x28, nz);
            }
            pull = g(0x0083EB20);
            probe = 0;
        } else {
            pull = 0.0f;
        }
        // the next start: where the probe stopped, pulled back along it
        pull = pull + F32(scaled);
        const X86Xmm by = Mul(Load4(dir), Splat(0.0f - pull));
        const X86Xmm next = Add(Load4(stop), by);
        Store4(start, next);
        ctx.xmm[0] = by;
        ctx.xmm[1] = next;
        probe++;
        ctx.edi = uint32_t(probe);
        if (probe >= 3) break;
    }

    auto leave = [&](uint32_t eax) {
        ctx.eax = eax;
        ctx.edi = R32(s);
        ctx.esi = R32(s + 4);
        ctx.ebp = R32(frame);
        ctx.esp = entry;
        return eax;
    };
    if (arg(1) == 0) return leave(ctx.esi);
    if (hits < 3 || arg(2) != 0) {
        // the new position kept when its height moved by less than 0x83f01c
        const uint32_t v = R32(s + 0x18);
        WF32(s + 0x10, at<float>(v, 0xC8) - F32(start + 8));
        ctx.edx = R32(s + 0x10) & 0x7FFFFFFF;
        W32(s + 0x10, ctx.edx);
        const float limit = g(0x0083F01C);
        ctx.xmm[0] = Low(limit);
        const float moved = F32(s + 0x10);
        if (limit > moved) {
            ctx.ecx = R32(start + 8), ctx.edx = R32(start + 12);
            at<uint32_t>(v, 0xC0) = R32(start);
            at<uint32_t>(v, 0xC4) = R32(start + 4);
            at<uint32_t>(v, 0xC8) = ctx.ecx;
            at<uint32_t>(v, 0xCC) = ctx.edx;
        }
    }
    if (hits == 0) return leave(ctx.esi);

    // the push of a hit: the speed
    const uint32_t v = R32(s + 0x18), velocity = v + 0x100;
    {
        const float vy = at<float>(v, 0x104), vz = at<float>(v, 0x108), vx = at<float>(velocity, 0);
        const float yy = vy * vy;
        float sum = vz * vz;
        sum = sum + yy;
        const float xx = vx * vx;
        sum = sum + xx;
        WF32(s + 0x10, sum);
        W32(s + 0x2C, velocity);
        WF32(s + 0x1C, sum);
        ctx.eax = velocity;
        ctx.xmm[0] = Low(sum);
        ctx.xmm[1] = Low(xx);
        ctx.xmm[2] = Low(vx);
        ctx.xmm[3] = Low(yy);
    }
    x87_push(ctx, double(F32(s + 0x10)));
    GameCall(s, 0x0025C288, kCrtSqrt, {});
    WF32(s + 0x10, float(X87_ST(0)));
    x87_pop(ctx);
    x87_push(ctx, double(F32(s + 0x10)));
    x87_push(ctx, double(g(0x0083EC84)));
    std::swap(X87_ST(0), X87_ST(1));
    const bool fast = X87_ST(0) > X87_ST(1);
    x87_pop(ctx);
    x87_pop(ctx);
    if (!fast) return leave(ctx.esi);
    ctx.eax = title_global<uint32_t>(kLevelTime) + 0xFFFFFC18u;
    ctx.ecx = R32(s + 0x18);
    ctx.edx = at<uint32_t>(ctx.ecx, 0x304);
    if (int32_t(ctx.edx) >= int32_t(ctx.eax)) return leave(ctx.esi);  // pushed in the last second
    ctx.edx = R32(s + 0x1C);
    W32(s + 0x10, ctx.edx);
    Sqrt(s, 0x0025C2CF, s + 0x10);
    x87_push(ctx, double(F32(s + 0x10)));
    ctx.esi = R32(s + 0x2C);
    ctx.edi = lengths;
    X87_ST(0) = X87(X87_ST(0) - double(g(0x0083EB5C)));
    X87_ST(0) = X87(X87_ST(0) / double(g(0x0083ED04)));
    WF32(s + 0x14, float(X87_ST(0)));
    x87_pop(ctx);
    // the velocity's direction (into s + 0x54) against the hit's normal: how much of the move went into it, 0..1
    GameCall(s, 0x0025C2F4, kVectorNormalize2, {});
    const uint32_t vdir = lengths;
    const float n2 = F32(s + 0x28), n1 = F32(s + 0x24), n0 = F32(s + 0x20);
    const float one = g(0x0083EB20);
    const float d1 = F32(vdir + 4) * n1;
    float dot = F32(vdir + 8) * n2;
    dot = dot + d1;
    const float d0 = F32(vdir) * n0;
    dot = dot + d0;
    float into = one - dot;
    if (0.0f > into) into = 0.0f;
    else if (into > one) into = one;
    const float strength = into * F32(s + 0x14);
    ctx.esi = R32(s + 0x18);
    WF32(s + 0x14, strength);
    ctx.eax = R32(s + 0x14);
    ctx.ecx = s + 0x90;
    at<float>(ctx.esi, 0x334) = strength;
    const uint32_t normal = s + 0x30;
    WF32(normal + 12, n0);
    WF32(normal + 8, n2);
    WF32(normal + 4, n1);
    WF32(normal, n0);
    const X86Xmm normal4 = Load4(normal);
    ctx.xmm[0] = normal4;
    ctx.xmm[1] = Low(n0);
    ctx.xmm[2] = Low(one);
    ctx.xmm[3] = Low(0.0f);
    ctx.xmm[4] = Low(n1);
    ctx.xmm[5] = Low(n2);
    Store4(s + 0x90, normal4);
    GameCall(s, 0x0025C3A4, kApplyPush, {ent, s + 0x90, ctx.eax, 0, 0});
    const uint32_t result = R32(s + 0x50);
    at<uint32_t>(ctx.esi, 0x330) = 1;
    return leave(result);
}

}  // namespace decomp

// the entity in ebx; msec, move and force on the stack
DECOMP_FUNC(0025BD10) {
    decomp::Vehicle_SlideMove(ctx.esp);
    decomp::ReturnCdecl(ctx);
}
