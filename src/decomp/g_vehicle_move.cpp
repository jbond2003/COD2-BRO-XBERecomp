// The server game's vehicles, their move: Vehicle_SlideMove, the vehicle's body (its vehicle slot, entity +0x248) moved
// by its velocity and kept off the entities around it, then pushed by what it hit; Vehicle_ClipAgainstEntities, a
// probe's end pushed out of those entities, the brushes and the triangles gathered around it; Vehicle_PlaneSlideMove,
// the velocity clipped against the planes it hits, up to five, creasing between two.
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
constexpr uint32_t kEntityHandles = 0x0097A968;        // {entity, its handle's upper bits} per entity number (0x540)
constexpr uint32_t kGetEntityMatrix = 0x002DE120;      // G_GetEntityMatrix(ent, out 4x4), stdcall
constexpr uint32_t kPushPointOutOfBrush = 0x002C6400;  // CM_PushPointOutOfBrush(out; brush in eax, point in esi, radius in xmm2): al
constexpr uint32_t kPushSphereOutOfTriangle = 0x002D1F30;  // CM_PushSphereOutOfTriangle(radius, v0, v1, v2, plane; point in eax): al
constexpr uint32_t kGroundPlane = 0x009885B0;          // the vehicle ground trace hit a plane (g_vehicleGroundPlane)
constexpr uint32_t kGroundNormal = 0x00988580;         // its normal (g_vehicleGroundNormal)
constexpr uint32_t kVec4Normalize = 0x002A3240;        // Vec4Normalize(vector in eax, out in esi): the length on the x87
constexpr uint32_t kVec3NormalizeSimd = 0x002A3180;    // a vector (16 bytes, in ecx) normalized in place
constexpr uint32_t kSvTrace = 0x002E9AF0;              // SV_Trace(results, mins, maxs, end, pass, mask, capsule, 0, 0, 0, 0), ebx start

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
X86Xmm Sub(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.f[i] = a.f[i] - b.f[i];
    return v;
}
// maxps / minps: the second operand when the two are unordered
X86Xmm Max(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.f[i] = sse_max(a.f[i], b.f[i]);
    return v;
}
X86Xmm Min(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.f[i] = sse_min(a.f[i], b.f[i]);
    return v;
}
// shufps a, b, imm
X86Xmm Shuf(const X86Xmm& a, const X86Xmm& b, uint32_t imm) {
    X86Xmm v;
    v.u[0] = a.u[imm & 3];
    v.u[1] = a.u[(imm >> 2) & 3];
    v.u[2] = b.u[(imm >> 4) & 3];
    v.u[3] = b.u[(imm >> 6) & 3];
    return v;
}
// one lane in all four (shufps v, v, lane * 0x55)
X86Xmm Lane(const X86Xmm& a, uint32_t i) {
    X86Xmm v;
    for (uint32_t& x : v.u) x = a.u[i];
    return v;
}
// the sum of the first three lanes into lane 0 (two addss), the other lanes kept
X86Xmm Sum3(X86Xmm v, X86Context& ctx, int r1, int r2) {
    ctx.xmm[r2] = Lane(v, 2);
    ctx.xmm[r1] = Lane(v, 1);
    v.f[0] = v.f[0] + ctx.xmm[r1].f[0];
    v.f[0] = v.f[0] + ctx.xmm[r2].f[0];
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

// Vehicle_ClipAgainstEntities(self, triangles, brushes, entities, point, radius, out): the point (a sphere of radius)
// pushed out of what is around the vehicle, into out (first a copy of the point). Each listed entity (numbers from
// +0x30 of the entities list, its count at +0) still alive, not self, with collision data (+0xdc): the point is taken
// into the entity's space (G_GetEntityMatrix); a box (its +0x134 flag 0x800000) pushes it out to the radius when it is
// within the radius of the box (+0x10 .. +0x20) and below its top along the third axis (closer than 0x83eef8), a
// brush model pushes it out of each of its brushes (+0x04, 0x40 bytes each) it is below the top of
// (CM_PushPointOutOfBrush), and the result goes back to world space. Then the static brushes ({list +0x800, count
// +0x804}) below whose top the point is, and the triangles ({list +0x1000 of {model, triangle}, count +0x1004}) whose
// plane is not near flat (|normal z| up to 0x83ed28) and that the point is not behind
// (CM_PushSphereOutOfTriangle). Returns al: something pushed it. The frame (0x104 bytes, aligned) and its locals, the
// calls and their registers are the game's, as are the registers it leaves
uint32_t Vehicle_ClipAgainstEntities(uint32_t entry) {
    X86Context& ctx = *t_ctx;
    X86Xmm* x = ctx.xmm;
    // push ebp; mov ebp, esp; and esp, -16; sub esp, 0x104; push ebx; push esi; push edi
    const uint32_t frame = entry - 4;
    W32(frame, ctx.ebp);
    ctx.ebp = frame;
    const uint32_t aligned = frame & ~15u;
    auto arg = [&](uint32_t i) { return R32(frame + 8 + i * 4); };
    const uint32_t s = aligned - 0x110;
    W32(s + 8, ctx.ebx);
    W32(s + 4, ctx.esi);
    uint8_t& hit = title_global<uint8_t>(s + 0x17);
    // out = point
    {
        const uint32_t point = arg(4);
        ctx.esi = ctx.ecx = arg(6);
        uint32_t w[4];
        for (uint32_t i = 0; i < 4; i++) {
            w[i] = R32(point + i * 4);
            W32(ctx.ecx + i * 4, w[i]);
        }
        ctx.edx = w[2];
    }
    ctx.eax = arg(3);
    W32(s, ctx.edi);
    hit = 0;
    W32(s + 0x4C, 0);

    // the entities
    if (int32_t(R32(ctx.eax)) > 0) {
        ctx.eax += 0x30;
        W32(s + 0x18, ctx.eax);
        do {
            const bool reached = [&] {
                ctx.ecx = R32(R32(s + 0x18));
                ctx.eax = ctx.ecx & 0xFFF;
                if (int32_t(ctx.eax) >= 0x540) return false;
                ctx.edx = R32(ctx.eax * 8 + kEntityHandles + 4);
                ctx.ecx >>= 12;
                if (ctx.ecx != ctx.edx) return false;  // a stale handle
                ctx.ebx = R32(ctx.eax * 8 + kEntityHandles);
                if (ctx.ebx == 0 || ctx.ebx == arg(0)) return false;
                ctx.eax = at<uint32_t>(ctx.ebx, 0xDC);
                if (ctx.eax == 0) return false;
                // its matrix: axes at s + 0x90, 0xa0, 0xb0, origin at s + 0xc0; a copy of the axes at s + 0xe0
                const uint32_t matrix = s + 0x90;
                ctx.edx = matrix;
                GameCall(s, 0x00259E9E, kGetEntityMatrix, {ctx.ebx, matrix});
                const uint32_t out = ctx.esi;
                ctx.eax = R32(out);
                ctx.ecx = R32(out + 4);
                ctx.edx = R32(out + 8);
                W32(s + 0x50, ctx.eax);
                ctx.eax = R32(out + 12);
                W32(s + 0x54, ctx.ecx);
                for (uint32_t i = 0; i < 0x30; i += 4) W32(s + 0xE0 + i, R32(matrix + i));
                ctx.ecx = 0, ctx.esi = s + 0xC0, ctx.edi = s + 0x110;
                // the axes' columns
                x[5] = Load4(s + 0xF0);
                x[2] = Load4(s + 0xE0);
                x[4] = Load4(s + 0x100);
                const uint32_t model = ctx.edi = at<uint32_t>(ctx.ebx, 0xDC);
                x[0] = Shuf(x[2], x[5], 0x44);
                x[2] = Shuf(x[2], x[5], 0xEE);
                x[1] = x[0];
                x[0] = Shuf(x[0], x[4], 0x5D);
                x[3] = x[0];
                x[1] = Shuf(x[1], x[4], 0x08);
                W32(s + 0x5C, ctx.eax);
                const bool box = (at<uint32_t>(ctx.ebx, 0x134) & 0x800000) != 0;
                x[2] = Shuf(x[2], x[4], 0xA8);
                x[4] = Load4(s + 0xC0);
                W32(s + 0x58, ctx.edx);
                // the point in the entity's space (s + 0x60)
                x[0] = Sub(Load4(s + 0x50), x[4]);
                x[5] = Lane(x[0], 2);
                x[2] = Mul(x[2], x[5]);
                x[5] = Lane(x[0], 1);
                x[3] = Mul(x[3], x[5]);
                x[5] = Lane(x[0], 0);
                x[1] = Mul(x[1], x[5]);
                x[1] = Add(x[1], x[3]);
                x[0] = Add(x[1], x[2]);
                Store4(s + 0x60, x[0]);
                if (box) {
                    // below the box's top along the third axis
                    x[2] = Load4(model + 0x20);
                    x[3] = Load4(s + 0xB0);
                    x[1] = Mul(Sub(x[0], x[2]), x[3]);
                    x[1] = Sum3(x[1], ctx, 6, 5);
                    Store4(s + 0xD0, x[1]);
                    x[1] = Low(g(0x0083EEF8));
                    if (!(x[1].f[0] > F32(s + 0xD0))) return true;
                    // the box's nearest point, within the radius (and not at the point)
                    x[1] = Load4(model + 0x10);
                    x[5] = Min(Max(x[0], x[1]), x[2]);
                    x[2] = Sub(x[0], x[5]);
                    x[1] = Mul(x[2], x[2]);
                    x[1] = Sum3(x[1], ctx, 6, 5);
                    Store4(s + 0x80, x[1]);
                    x[1] = Low(F32(frame + 0x1C));
                    x[5] = x[1];
                    x[5].f[0] = x[5].f[0] * x[1].f[0];
                    x[1] = Low(F32(s + 0x80));
                    if (!(x[5].f[0] > x[1].f[0])) return true;
                    if (!(x[1].f[0] > g(0x0083EB4C))) return true;
                    // pushed out along it to the radius (plus 0x83eb94)
                    x87_push(ctx, double(F32(s + 0x80)));
                    ctx.ecx = arg(6);
                    X87_ST(0) = X87(std::sqrt(X87_ST(0)));
                    hit = 1;
                    WF32(s + 0x1C, float(X87_ST(0)));
                    x87_push(ctx, double(F32(frame + 0x1C)));
                    X87_ST(0) = X87(X87_ST(0) - X87_ST(1));
                    x[1] = Splat(F32(s + 0x1C));
                    x[5] = x[1];
                    X87_ST(0) = X87(X87_ST(0) + double(g(0x0083EB94)));
                    x[2] = Div(x[2], x[5]);
                    WF32(s + 0x1C, float(X87_ST(0)));
                    x87_pop(ctx);
                    x[1] = Splat(F32(s + 0x1C));
                    x87_pop(ctx);
                    x[1] = Mul(x[1], x[2]);
                    x[2] = Load4(s + 0xA0);
                    x[0] = Add(x[0], x[1]);
                    // back to world space
                    x[1] = Lane(x[0], 2);
                    x[3] = Mul(x[3], x[1]);
                    x[1] = Lane(x[0], 1);
                    x[2] = Mul(x[2], x[1]);
                    x[1] = Lane(x[0], 0);
                    x[0] = Mul(Load4(s + 0x90), x[1]);
                    x[4] = Add(x[4], x[0]);
                    x[4] = Add(x[4], x[2]);
                    x[4] = Add(x[4], x[3]);
                    Store4(ctx.ecx, x[4]);
                    return true;
                }
                // a brush model: each brush it is below the top of
                ctx.eax = R32(model);
                ctx.ebx = 0;
                W32(s + 0x1C, 0);
                if (ctx.eax != 0) {
                    do {
                        const uint32_t brush = ctx.eax = R32(model + 4) + ctx.ebx;
                        ctx.edx = brush + 0x20;
                        for (uint32_t i = 0; i < 16; i += 4) W32(s + 0x30 + i, R32(brush + 0x20 + i));
                        ctx.ecx = R32(brush + 0x28);
                        ctx.edx = R32(brush + 0x2C);
                        x[1] = Load4(s + 0x30);
                        ctx.ecx = brush + 0x10;
                        for (uint32_t i = 0; i < 16; i += 4) W32(s + 0x20 + i, R32(brush + 0x10 + i));
                        ctx.edx = R32(brush + 0x18);
                        ctx.ecx = R32(brush + 0x1C);
                        x[2] = Add(Load4(s + 0x20), x[1]);
                        x[1] = Mul(Sub(x[0], x[2]), Load4(s + 0xB0));
                        x[1] = Sum3(x[1], ctx, 3, 2);
                        Store4(s + 0x70, x[1]);
                        x[1] = Low(g(0x0083EEF8));
                        if (x[1].f[0] > F32(s + 0x70)) {
                            x[2] = Low(F32(frame + 0x1C));
                            ctx.edx = s + 0x60;
                            ctx.esi = ctx.edx;
                            GameCall(s, 0x0025A137, kPushPointOutOfBrush, {s + 0x60});
                            const uint8_t was = hit;
                            x[0] = Load4(s + 0x60);
                            x[4] = Load4(s + 0xC0);
                            ctx.ecx = (ctx.ecx & 0xFFFFFF00u) | uint8_t(was | uint8_t(ctx.eax));
                            hit = uint8_t(ctx.ecx);
                        }
                        ctx.eax = R32(s + 0x1C) + 1;
                        ctx.ecx = R32(model);
                        ctx.ebx += 0x40;
                        W32(s + 0x1C, ctx.eax);
                    } while (ctx.eax < ctx.ecx);
                }
                // back to world space
                x[3] = Load4(s + 0xA0);
                ctx.eax = arg(6);
                x[2] = Lane(x[0], 2);
                x[1] = Mul(Load4(s + 0xB0), x[2]);
                x[2] = Lane(x[0], 1);
                x[3] = Mul(x[3], x[2]);
                x[2] = Lane(x[0], 0);
                x[0] = Mul(Load4(s + 0x90), x[2]);
                x[4] = Add(x[4], x[0]);
                x[4] = Add(x[4], x[3]);
                x[4] = Add(x[4], x[1]);
                Store4(ctx.eax, x[4]);
                return true;
            }();
            if (reached) ctx.esi = arg(6);
            ctx.eax = R32(s + 0x4C) + 1;
            ctx.edi = R32(s + 0x18) + 4;
            ctx.ecx = arg(3);
            ctx.edx = R32(ctx.ecx);
            W32(s + 0x4C, ctx.eax);
            W32(s + 0x18, ctx.edi);
        } while (int32_t(ctx.eax) < int32_t(ctx.edx));
    }

    // the static brushes the point is below the top of
    ctx.ebx = arg(2);
    ctx.eax = at<uint32_t>(ctx.ebx, 0x804);
    ctx.edi = 0;
    W32(s + 0x18, ctx.eax);
    if (int32_t(ctx.eax) > 0) {
        do {
            const uint32_t brush = ctx.eax = R32(at<uint32_t>(ctx.ebx, 0x800) + ctx.edi * 4);
            for (uint32_t i = 0; i < 16; i += 4) W32(s + 0x20 + i, R32(brush + 0x20 + i));
            x[0] = Load4(s + 0x20);
            for (uint32_t i = 0; i < 16; i += 4) W32(s + 0x30 + i, R32(brush + 0x10 + i));
            ctx.ecx = R32(brush + 0x18);
            ctx.edx = R32(brush + 0x1C);
            x[1] = Add(Load4(s + 0x30), x[0]);
            x[0] = Low(at<float>(ctx.esi, 8));
            Store4(s + 0x70, x[1]);
            x[0].f[0] = x[0].f[0] - F32(s + 0x78);
            x[1] = Low(g(0x0083EEF8));
            if (x[1].f[0] > x[0].f[0]) {
                x[2] = Low(F32(frame + 0x1C));
                GameCall(s, 0x0025A26A, kPushPointOutOfBrush, {ctx.esi});
                if (ctx.eax & 0xFF) hit = 1;
            }
            ctx.eax = R32(s + 0x18);
            ctx.edi++;
        } while (int32_t(ctx.edi) < int32_t(ctx.eax));
    }

    // the triangles
    ctx.eax = at<uint32_t>(arg(1), 0x1004);
    ctx.edi = 0;
    W32(s + 0x18, ctx.eax);
    if (int32_t(ctx.eax) > 0) {
        do {
            const uint32_t pair = at<uint32_t>(arg(1), 0x1000) + ctx.edi * 8;
            const uint32_t tris = ctx.ecx = R32(pair);
            const uint32_t tri = ctx.eax = R32(pair + 4);
            ctx.edx = pair;
            // its plane (s + 0x50): not near flat
            const uint32_t plane = (tri << 4) + at<uint32_t>(tris, 0x44);
            W32(s + 0x50, R32(plane));
            W32(s + 0x54, R32(plane + 4));
            ctx.ebx = R32(plane + 8);
            ctx.edx = R32(plane + 12);
            W32(s + 0x58, ctx.ebx);
            x87_push(ctx, double(F32(s + 0x58)));
            X87_ST(0) = std::fabs(X87_ST(0));
            W32(s + 0x5C, ctx.edx);
            x87_push(ctx, double(g(0x0083ED28)));
            std::swap(X87_ST(0), X87_ST(1));
            const double nz = X87_ST(0), flat = X87_ST(1);
            x87_pop(ctx);
            x87_pop(ctx);
            if (nz > flat) continue;
            // and the point not behind it
            x[1] = Load4(s + 0x50);
            x[0] = Mul(x[1], Load4(ctx.esi));
            x[2] = Lane(x[1], 3);
            x[0] = Sum3(x[0], ctx, 3, 1);
            x[0] = Add(x[0], x[2]);
            Store4(s + 0x70, x[0]);
            x[0] = X86Xmm{};
            if (0.0f > F32(s + 0x70)) continue;
            // its corners (s + 0x60, 0x30, 0x20), six bits each
            const uint32_t corners = R32(at<uint32_t>(tris, 0x3C) + tri * 4);
            const uint32_t verts = at<uint32_t>(tris, 0x34);
            const uint32_t v0 = ((corners & 0x3F) << 4) + verts;
            const uint32_t v1 = (((corners >> 6) & 0x3F) << 4) + verts;
            const uint32_t v2 = (((corners >> 12) & 0x3F) << 4) + verts;
            for (uint32_t i = 0; i < 16; i += 4) W32(s + 0x60 + i, R32(v0 + i));
            for (uint32_t i = 0; i < 16; i += 4) W32(s + 0x30 + i, R32(v1 + i));
            for (uint32_t i = 0; i < 16; i += 4) W32(s + 0x20 + i, R32(v2 + i));
            ctx.ebx = R32(v1 + 8);
            ctx.edx = s + 0x30;
            ctx.eax = ctx.ecx = ctx.esi;
            GameCall(s, 0x0025A3CD, kPushSphereOutOfTriangle, {arg(5), s + 0x60, s + 0x30, s + 0x20, s + 0x50});
            ctx.ecx = (ctx.ecx & 0xFFFFFF00u) | uint8_t(hit | uint8_t(ctx.eax));
            hit = uint8_t(ctx.ecx);
        } while ((ctx.eax = R32(s + 0x18), int32_t(++ctx.edi) < int32_t(ctx.eax)));
    }

    ctx.eax = (ctx.eax & 0xFFFFFF00u) | hit;
    ctx.edi = R32(s);
    ctx.esi = R32(s + 4);
    ctx.ebx = R32(s + 8);
    ctx.ebp = R32(frame);
    ctx.esp = entry;
    return ctx.eax & 0xFF;
}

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

// Vehicle_PlaneSlideMove(ent, gravity, msec): Quake's PM_SlideMove on a vehicle slot (ent +0x248): its position (+0xc0)
// moved by its velocity (+0x100) over msec, in up to four traces (SV_Trace with the def's mins +0x1a0 and maxs +0x1b0,
// the entity's number +0x224 and mask +0x2a8), the velocity clipped against each plane hit. With gravity, the end
// velocity (the frame's +0x30) loses 0x83f194 * msec / 1000 from its z, the velocity takes the mean of the two, and
// both are clipped on the ground's normal when the ground trace hit a plane (that normal also the first plane). The
// velocity's own direction is a plane too. A trace that starts solid stops the vehicle's fall and returns 1; a plane
// already in the list nudges the velocity by its normal; a sixth plane, or a crease of two planes the move goes into
// a third, stops the velocity. Clipping scales the dot product by 0x83ee34 into a plane and 0x83ee30 out of it
// (overbounce). With gravity the velocity ends as the end velocity. Returns 1 when a trace hit something and none hit
// an entity whose type (its first byte) is 0x0e or 1, else 0. The frame (an aligned 0x124 bytes), its locals, the
// calls and their registers are the game's, as are the registers it leaves (the original is never called)
uint32_t Vehicle_PlaneSlideMove(uint32_t entry) {
    X86Context& ctx = *t_ctx;
    X86Xmm* x = ctx.xmm;
    const X86Xmm zero{};
    // push ebp; mov ebp, esp; and esp, -16; sub esp, 0x124; push ebx; push esi; push edi
    const uint32_t frame = entry - 4;
    W32(frame, ctx.ebp);
    ctx.ebp = frame;
    const uint32_t s = (frame & ~15u) - 0x130;
    auto arg = [&](uint32_t i) { return R32(frame + 8 + i * 4); };
    const uint32_t ent = arg(0);
    const uint32_t veh = at<uint32_t>(ent, 0x248);
    ctx.edx = R32(uint32_t(int32_t(at<int16_t>(veh, 0x178))) * 4 + kVehicleDefs);
    ctx.ecx = arg(1);
    x[0].f[0] = float(int32_t(arg(2)));
    x[0].f[0] = x[0].f[0] * g(0x0083EB4C);
    W32(s + 8, ctx.ebx);
    const uint32_t pos = veh + 0xC0, vel = pos + 0x40;
    ctx.ebx = pos;
    ctx.eax = 0;
    W32(s + 4, ctx.esi);
    W32(s, ctx.edi);
    // the frame: +0x10 the velocity's address, +0x14 the planes, +0x18 the plane clipped against, +0x1c an entity of
    // type 0x0e or 1 hit, +0x20 the def then the next plane's address (+4), +0x24 the time left, +0x28 the bump,
    // +0x2c the second plane, +0x30 the end velocity, +0x40 the clipped velocity, +0x50/+0x54 mins and maxs, +0x58 and
    // +0x5c the first plane's z and y, +0x68 the clipped end velocity's z, +0x70 the crease, +0x80 the trace's end,
    // +0x90 the trace (+0x90 its end position, +0xa0 its normal, +0xb0 the fraction, +0xc0 the entity, +0xcc all
    // solid), +0xd0 the planes (16 bytes each, five at most)
    const uint32_t end_vel = s + 0x30, clip_vel = s + 0x40, end = s + 0x80, trace = s + 0x90, planes = s + 0xD0;
    W32(s + 0x20, ctx.edx);
    W32(trace + 0x30, 0);
    W32(s + 0x1C, 0);
    WF32(s + 0x24, x[0].f[0]);
    // the clip of a dot product (into the plane or out of it), compared with a register holding zero
    auto overclip = [](float zero_reg, float d) { return zero_reg > d ? g(0x0083EE34) : g(0x0083EE30); };

    if (ctx.ecx != 0) {
        // gravity: the end velocity falls, the velocity takes the mean of the two z
        x[1] = Low(F32(vel));
        x[0].f[0] = x[0].f[0] * g(0x0083F194);
        WF32(end_vel, x[1].f[0]);
        x[1] = Low(F32(vel + 4));
        WF32(end_vel + 4, x[1].f[0]);
        x[1] = Low(F32(vel + 8));
        x[1].f[0] = x[1].f[0] - x[0].f[0];
        WF32(end_vel + 8, x[1].f[0]);
        x[1].f[0] = x[1].f[0] + F32(vel + 8);
        x[1].f[0] = x[1].f[0] * g(0x0083EB24);
        WF32(vel + 8, x[1].f[0]);
        if (R32(kGroundPlane) != 0) {
            // the velocity clipped on the ground's normal
            x[0] = Low(F32(vel + 4));
            x[0].f[0] = x[0].f[0] * F32(kGroundNormal + 4);
            x[1].f[0] = x[1].f[0] * F32(kGroundNormal + 8);
            x[2] = Low(F32(vel));
            x[0].f[0] = x[0].f[0] + x[1].f[0];
            x[1] = Low(F32(kGroundNormal));
            x[2].f[0] = x[2].f[0] * x[1].f[0];
            x[0].f[0] = x[0].f[0] + x[2].f[0];
            x[2] = zero;
            x[0].f[0] = x[0].f[0] * overclip(x[2].f[0], x[0].f[0]);
            x[2] = x[0];
            x[2].f[0] = x[2].f[0] * x[1].f[0];
            x[1] = Low(F32(vel));
            x[1].f[0] = x[1].f[0] - x[2].f[0];
            WF32(vel, x[1].f[0]);
            x[2] = Low(F32(vel + 4));
            x[1] = x[0];
            x[1].f[0] = x[1].f[0] * F32(kGroundNormal + 4);
            x[2].f[0] = x[2].f[0] - x[1].f[0];
            WF32(vel + 4, x[2].f[0]);
            x[0].f[0] = x[0].f[0] * F32(kGroundNormal + 8);
            x[1] = Low(F32(vel + 8));
            x[1].f[0] = x[1].f[0] - x[0].f[0];
            WF32(vel + 8, x[1].f[0]);
        }
    }
    // the planes: the ground's normal, when the ground trace hit a plane, then the velocity's direction
    if (R32(kGroundPlane) != 0) {
        for (uint32_t i = 0; i < 12; i += 4) {
            x[0] = Low(F32(kGroundNormal + i));
            WF32(planes + i, x[0].f[0]);
        }
        ctx.edi = 1;
    } else {
        W32(s + 0x14, 0);
        ctx.edi = 0;
    }
    ctx.ecx = ctx.edi << 4;
    ctx.eax = vel;
    ctx.esi = planes + ctx.ecx;
    W32(s + 0x10, vel);
    GameCall(s, 0x00261372, kVec4Normalize, {});
    x87_pop(ctx);
    ctx.eax = R32(s + 0x20);
    ctx.edx = ctx.eax + 0x1B0;
    ctx.eax += 0x1A0;
    ctx.edi++;
    W32(s + 0x50, ctx.eax);
    ctx.eax = ctx.edi << 4;
    ctx.ecx = planes + 4 + ctx.eax;
    W32(s + 0x28, 0);
    W32(s + 0x54, ctx.edx);
    W32(s + 0x20, ctx.ecx);

    auto leave = [&](uint32_t eax) {
        ctx.eax = eax;
        ctx.edi = R32(s);
        ctx.esi = R32(s + 4);
        ctx.ebx = R32(s + 8);
        ctx.ebp = R32(frame);
        ctx.esp = entry;
        return eax;
    };
    // the velocity stopped: 1 unless an entity of type 0x0e or 1 was hit
    auto stop = [&](uint32_t v, uint32_t reg) {
        x[reg] = zero;
        ctx.ecx = R32(s + 0x1C);
        WF32(pos + 0x48, 0.0f);
        WF32(pos + 0x44, 0.0f);
        WF32(v, 0.0f);
        return leave(ctx.ecx == 0 ? 1u : 0u);
    };

    // the bumps
    for (;;) {
        const uint32_t mask = at<uint32_t>(ent, 0x2A8), number = at<uint32_t>(ent, 0x224);
        x[0] = Low(F32(s + 0x24));
        ctx.esi = R32(s + 0x10);
        ctx.ecx = R32(s + 0x54);
        ctx.edx = R32(s + 0x50);
        for (uint32_t i = 0; i < 12; i += 4) {
            x[1] = Low(F32(ctx.esi + i));
            x[1].f[0] = x[1].f[0] * x[0].f[0];
            x[1].f[0] = x[1].f[0] + F32(pos + i);
            WF32(end + i, x[1].f[0]);
        }
        ctx.eax = trace;
        GameCall(s, 0x00261437, kSvTrace, {trace, ctx.edx, ctx.ecx, end, number, mask, 1, 0, 0, 0, 0});
        ctx.eax = (ctx.eax & ~0xFFu) | title_global<uint8_t>(trace + 0x3C);
        if (ctx.eax & 0xFF) {
            // all in solid: the vehicle stops falling
            x[0] = zero;
            WF32(pos + 0x48, x[0].f[0]);
            return leave(1);
        }
        x[0] = Low(F32(trace + 0x20));
        x[3] = zero;
        if (x[0].f[0] > x[3].f[0]) {
            for (uint32_t i = 0; i < 12; i += 4) {
                x[1] = Low(F32(trace + i));
                WF32(pos + i, x[1].f[0]);
            }
        }
        if (x[0].f[0] == g(0x0083EB20)) break;  // the whole move
        // the entity hit (G_GetEntity of its handle, looked up twice): type 0x0e or 1
        ctx.ecx = R32(trace + 0x30);
        if (ctx.ecx != 0) {
            ctx.eax = ctx.ecx & 0xFFF;
            ctx.edx = 0;
            if (int32_t(ctx.eax) < 0x540) {
                ctx.esi = ctx.ecx >> 12;
                const bool live = ctx.esi == R32(ctx.eax * 8 + kEntityHandles + 4);
                ctx.esi = R32(s + 0x10);
                if (live) ctx.edx = R32(ctx.eax * 8 + kEntityHandles);
            }
            bool hit = title_global<uint8_t>(ctx.edx) == 0x0E;
            if (!hit) {
                ctx.edx = 0;
                if (int32_t(ctx.eax) < 0x540) {
                    ctx.ecx >>= 12;
                    if (ctx.ecx == R32(ctx.eax * 8 + kEntityHandles + 4)) ctx.edx = R32(ctx.eax * 8 + kEntityHandles);
                }
                hit = title_global<uint8_t>(ctx.edx) == 0x01;
            }
            if (hit) W32(s + 0x1C, 1);
        }
        x[1] = Low(F32(s + 0x24));
        x[0].f[0] = x[0].f[0] * x[1].f[0];
        ctx.eax = 0;
        x[1].f[0] = x[1].f[0] - x[0].f[0];
        WF32(s + 0x24, x[1].f[0]);
        if (int32_t(ctx.edi) >= 5) return stop(ctx.esi, 3);  // no room for another plane (x[3] is zero already)

        // the plane hit: one near a plane already in the list nudges the velocity out along it
        x[0] = Low(F32(trace + 0x14));
        x[1] = Low(F32(trace + 0x18));
        x[2] = Low(F32(trace + 0x10));
        bool next = false;
        if (int32_t(ctx.edi) > 0) {
            ctx.ecx = planes + 4;
            do {
                x[4] = Low(F32(ctx.ecx - 4));
                x[5] = Low(F32(ctx.ecx + 4));
                x[5].f[0] = x[5].f[0] * x[1].f[0];
                x[4].f[0] = x[4].f[0] * x[2].f[0];
                x[4].f[0] = x[4].f[0] + x[5].f[0];
                x[5] = x[0];
                x[5].f[0] = x[5].f[0] * F32(ctx.ecx);
                x[4].f[0] = x[4].f[0] + x[5].f[0];
                if (x[4].f[0] > g(0x0083ED08)) {
                    x[4] = Low(F32(ctx.esi));
                    x[4].f[0] = x[4].f[0] + x[2].f[0];
                    WF32(ctx.esi, x[4].f[0]);
                    x[4] = x[0];
                    x[4].f[0] = x[4].f[0] + F32(pos + 0x44);
                    WF32(pos + 0x44, x[4].f[0]);
                    x[4] = x[1];
                    x[4].f[0] = x[4].f[0] + F32(pos + 0x48);
                    WF32(pos + 0x48, x[4].f[0]);
                    next = int32_t(ctx.eax) < int32_t(ctx.edi);
                    break;
                }
                ctx.eax++;
                ctx.ecx += 16;
            } while (int32_t(ctx.eax) < int32_t(ctx.edi));
        }
        if (!next) {
            // a new plane
            ctx.eax = R32(s + 0x20);
            WF32(ctx.eax - 4, x[2].f[0]);
            WF32(ctx.eax, x[0].f[0]);
            ctx.edi++;
            WF32(ctx.eax + 4, x[1].f[0]);
            ctx.eax += 16;
            ctx.ecx = 0;
            W32(s + 0x14, ctx.edi);
            W32(s + 0x20, ctx.eax);
            W32(s + 0x18, ctx.ecx);
            next = int32_t(ctx.edi) <= 0;
        }
        if (!next) {
            // the first plane the velocity goes into (closer than 0x83ebf8)
            ctx.eax = planes + 4;
            bool into = false;
            do {
                x[0] = Low(F32(ctx.eax - 4));
                x[0].f[0] = x[0].f[0] * F32(ctx.esi);
                x[1] = Low(F32(ctx.eax + 4));
                x[1].f[0] = x[1].f[0] * F32(pos + 0x48);
                x[0].f[0] = x[0].f[0] + x[1].f[0];
                x[1] = Low(F32(ctx.eax));
                x[1].f[0] = x[1].f[0] * F32(pos + 0x44);
                x[0].f[0] = x[0].f[0] + x[1].f[0];
                if (!(x[0].f[0] >= g(0x0083EBF8))) {
                    into = true;
                    break;
                }
                ctx.ecx++;
                ctx.eax += 16;
            } while (int32_t(ctx.ecx) < int32_t(ctx.edi));
            if (!into) W32(s + 0x18, ctx.ecx);
            else {
                // the velocity (x4, x5, x6) and the end velocity (x3, x1, x2) clipped on plane i
                const uint32_t v = ctx.edx = R32(s + 0x10);
                const uint32_t i = ctx.ecx;
                const uint32_t pi = planes + (i << 4);
                x[1] = Low(F32(v + 8));
                ctx.eax = i << 4;
                x[1].f[0] = x[1].f[0] * F32(pi + 8);
                x[0] = Low(F32(pi + 4));
                x[0].f[0] = x[0].f[0] * F32(v + 4);
                ctx.edi = pi;
                x[0].f[0] = x[0].f[0] + x[1].f[0];
                x[1] = Low(F32(pi));
                x[1].f[0] = x[1].f[0] * F32(v);
                x[0].f[0] = x[0].f[0] + x[1].f[0];
                W32(s + 0x18, i);
                x[0].f[0] = x[0].f[0] * overclip(x[3].f[0], x[0].f[0]);
                x[1] = Low(F32(pi));
                x[4] = Low(F32(v));
                x[5] = Low(F32(v + 4));
                x[6] = Low(F32(v + 8));
                x[2] = Low(F32(end_vel + 8));
                x[3] = Low(F32(pi + 4));
                x[7] = Low(F32(pi));
                x[1].f[0] = x[1].f[0] * x[0].f[0];
                x[4].f[0] = x[4].f[0] - x[1].f[0];
                x[1] = Low(F32(pi + 4));
                x[1].f[0] = x[1].f[0] * x[0].f[0];
                x[0].f[0] = x[0].f[0] * F32(pi + 8);
                x[6].f[0] = x[6].f[0] - x[0].f[0];
                x[0] = Low(F32(pi + 8));
                x[5].f[0] = x[5].f[0] - x[1].f[0];
                x[1] = Low(F32(end_vel + 4));
                x[0].f[0] = x[0].f[0] * x[2].f[0];
                x[3].f[0] = x[3].f[0] * x[1].f[0];
                x[0].f[0] = x[0].f[0] + x[3].f[0];
                x[3] = Low(F32(end_vel));
                x[7].f[0] = x[7].f[0] * x[3].f[0];
                x[0].f[0] = x[0].f[0] + x[7].f[0];
                x[7] = zero;
                WF32(clip_vel, x[4].f[0]);
                WF32(clip_vel + 4, x[5].f[0]);
                WF32(clip_vel + 8, x[6].f[0]);
                x[0].f[0] = x[0].f[0] * overclip(x[7].f[0], x[0].f[0]);
                x[7] = Low(F32(pi));
                x[7].f[0] = x[7].f[0] * x[0].f[0];
                x[3].f[0] = x[3].f[0] - x[7].f[0];
                x[7] = Low(F32(pi + 4));
                x[7].f[0] = x[7].f[0] * x[0].f[0];
                x[1].f[0] = x[1].f[0] - x[7].f[0];
                x[7] = Low(F32(pi + 8));
                x[7].f[0] = x[7].f[0] * x[0].f[0];
                ctx.ecx = 0;
                ctx.eax = pi + 4;
                x[2].f[0] = x[2].f[0] - x[7].f[0];
                W32(s + 0x58, pi + 8);
                WF32(s + 0x68, x[2].f[0]);
                W32(s + 0x2C, ctx.ecx);
                W32(s + 0x5C, ctx.eax);
                // each other plane j the clipped velocity goes into: clipped on it too
                ctx.esi = planes + 8;
                for (;;) {
                    if (ctx.ecx != R32(s + 0x18)) {
                        const uint32_t pj = ctx.esi - 8;
                        x[2] = Load4(pj);
                        x[0] = Mul(Load4(clip_vel), x[2]);
                        x[2] = Shuf(x[0], x[0], 0xAA);
                        x[7] = Shuf(x[0], x[0], 0x55);
                        x[0].f[0] = x[0].f[0] + x[7].f[0];
                        x[0].f[0] = x[0].f[0] + x[2].f[0];
                        Store4(s + 0x120, x[0]);
                        x[0] = Low(F32(s + 0x120));
                        if (x[0].f[0] >= g(0x0083EBF8)) {
                            x[2] = Low(F32(s + 0x68));
                        } else {
                            x[0] = x[4];
                            x[0].f[0] = x[0].f[0] * F32(pj);
                            x[2] = x[5];
                            x[2].f[0] = x[2].f[0] * F32(pj + 4);
                            x[0].f[0] = x[0].f[0] + x[2].f[0];
                            x[2] = x[6];
                            x[2].f[0] = x[2].f[0] * F32(pj + 8);
                            x[0].f[0] = x[0].f[0] + x[2].f[0];
                            x[2] = zero;
                            x[0].f[0] = x[0].f[0] * overclip(x[2].f[0], x[0].f[0]);
                            for (uint32_t k = 0; k < 3; k++) {
                                x[2] = Low(F32(pj + k * 4));
                                x[2].f[0] = x[2].f[0] * x[0].f[0];
                                x[4 + k].f[0] = x[4 + k].f[0] - x[2].f[0];
                            }
                            x[0] = x[3];
                            x[0].f[0] = x[0].f[0] * F32(pj);
                            x[2] = x[1];
                            x[2].f[0] = x[2].f[0] * F32(pj + 4);
                            x[0].f[0] = x[0].f[0] + x[2].f[0];
                            x[2] = Low(F32(s + 0x68));
                            x[7] = x[2];
                            x[7].f[0] = x[7].f[0] * F32(pj + 8);
                            x[0].f[0] = x[0].f[0] + x[7].f[0];
                            x[7] = zero;
                            WF32(clip_vel, x[4].f[0]);
                            WF32(clip_vel + 4, x[5].f[0]);
                            WF32(clip_vel + 8, x[6].f[0]);
                            x[0].f[0] = x[0].f[0] * overclip(x[7].f[0], x[0].f[0]);
                            ctx.eax = R32(s + 0x5C);
                            x[7] = x[0];
                            x[7].f[0] = x[7].f[0] * F32(pj);
                            x[3].f[0] = x[3].f[0] - x[7].f[0];
                            x[7] = x[0];
                            x[7].f[0] = x[7].f[0] * F32(pj + 4);
                            x[0].f[0] = x[0].f[0] * F32(pj + 8);
                            x[2].f[0] = x[2].f[0] - x[0].f[0];
                            x[1].f[0] = x[1].f[0] - x[7].f[0];
                            // still going into plane i: slide along the crease of i and j
                            x[0] = x[4];
                            x[0].f[0] = x[0].f[0] * F32(ctx.edi);
                            x[7] = x[5];
                            x[7].f[0] = x[7].f[0] * F32(ctx.eax);
                            ctx.eax = R32(s + 0x58);
                            x[0].f[0] = x[0].f[0] + x[7].f[0];
                            x[7] = x[6];
                            x[7].f[0] = x[7].f[0] * F32(ctx.eax);
                            x[0].f[0] = x[0].f[0] + x[7].f[0];
                            WF32(s + 0x68, x[2].f[0]);
                            if (!(x[0].f[0] >= g(0x0083EAFC))) {
                                // the crease: plane i cross plane j, normalized
                                x[1] = Load4(pj);
                                x[0] = Load4(ctx.edi);
                                x[2] = Shuf(x[0], x[0], 0xC9);
                                x[3] = Shuf(x[1], x[1], 0xC9);
                                x[2] = Mul(x[2], x[1]);
                                x[0] = Mul(x[0], x[3]);
                                x[0] = Sub(x[0], x[2]);
                                x[1] = Shuf(x[0], x[0], 0xC9);
                                const uint32_t dir = ctx.ecx = s + 0x70;
                                Store4(dir, x[1]);
                                GameCall(s, 0x002618D9, kVec3NormalizeSimd, {});
                                // the velocity and the end velocity along the crease
                                x[1] = Low(F32(dir + 4));
                                x[2] = Low(F32(dir + 8));
                                ctx.edx = R32(s + 0x10);
                                x[4] = Low(F32(ctx.edx));
                                x[0] = x[1];
                                x[0].f[0] = x[0].f[0] * F32(pos + 0x44);
                                x[3] = x[2];
                                x[3].f[0] = x[3].f[0] * F32(pos + 0x48);
                                x[0].f[0] = x[0].f[0] + x[3].f[0];
                                x[3] = Low(F32(dir));
                                x[4].f[0] = x[4].f[0] * x[3].f[0];
                                x[0].f[0] = x[0].f[0] + x[4].f[0];
                                x[6] = x[2];
                                x[6].f[0] = x[6].f[0] * x[0].f[0];
                                WF32(clip_vel + 8, x[6].f[0]);
                                x[4] = x[3];
                                x[4].f[0] = x[4].f[0] * x[0].f[0];
                                x[5] = x[1];
                                x[5].f[0] = x[5].f[0] * x[0].f[0];
                                x[0] = x[3];
                                x[0].f[0] = x[0].f[0] * F32(end_vel);
                                x[6] = x[1];
                                x[6].f[0] = x[6].f[0] * F32(end_vel + 4);
                                x[0].f[0] = x[0].f[0] + x[6].f[0];
                                x[6] = x[2];
                                x[6].f[0] = x[6].f[0] * F32(end_vel + 8);
                                x[0].f[0] = x[0].f[0] + x[6].f[0];
                                x[6] = Low(F32(clip_vel + 8));
                                x[2].f[0] = x[2].f[0] * x[0].f[0];
                                WF32(clip_vel, x[4].f[0]);
                                WF32(clip_vel + 4, x[5].f[0]);
                                x[3].f[0] = x[3].f[0] * x[0].f[0];
                                x[1].f[0] = x[1].f[0] * x[0].f[0];
                                WF32(s + 0x68, x[2].f[0]);
                                // a third plane the crease goes into: stop
                                ctx.eax = 0;
                                ctx.ecx = planes + 4;
                                do {
                                    if (ctx.eax != R32(s + 0x18) && ctx.eax != R32(s + 0x2C)) {
                                        x[0] = Low(F32(ctx.ecx - 4));
                                        x[7] = Low(F32(ctx.ecx + 4));
                                        x[7].f[0] = x[7].f[0] * x[6].f[0];
                                        x[0].f[0] = x[0].f[0] * x[4].f[0];
                                        x[0].f[0] = x[0].f[0] + x[7].f[0];
                                        x[7] = x[5];
                                        x[7].f[0] = x[7].f[0] * F32(ctx.ecx);
                                        x[0].f[0] = x[0].f[0] + x[7].f[0];
                                        if (!(x[0].f[0] >= g(0x0083EBF8))) return stop(ctx.edx, 0);
                                    }
                                    ctx.eax++;
                                    ctx.ecx += 16;
                                } while (int32_t(ctx.eax) < int32_t(R32(s + 0x14)));
                                ctx.edx = R32(s + 0x10);
                                ctx.ecx = R32(s + 0x2C);
                            }
                        }
                    }
                    ctx.eax = R32(s + 0x14);
                    ctx.ecx++;
                    ctx.esi += 16;
                    W32(s + 0x2C, ctx.ecx);
                    if (!(int32_t(ctx.ecx) < int32_t(ctx.eax))) break;
                }
                WF32(ctx.edx, x[4].f[0]);
                WF32(pos + 0x44, x[5].f[0]);
                WF32(pos + 0x48, x[6].f[0]);
                WF32(end_vel, x[3].f[0]);
                WF32(end_vel + 4, x[1].f[0]);
                WF32(end_vel + 8, x[2].f[0]);
                ctx.edi = ctx.eax;
            }
        }
        // the next bump
        ctx.eax = R32(s + 0x28) + 1;
        W32(s + 0x28, ctx.eax);
        if (!(int32_t(ctx.eax) < 4)) {
            ctx.esi = R32(s + 0x10);
            break;
        }
    }
    // with gravity the velocity ends as the end velocity
    ctx.eax = arg(1);
    if (ctx.eax != 0) {
        x[0] = Low(F32(end_vel));
        WF32(ctx.esi, x[0].f[0]);
        x[0] = Low(F32(end_vel + 4));
        WF32(pos + 0x44, x[0].f[0]);
        x[0] = Low(F32(end_vel + 8));
        WF32(pos + 0x48, x[0].f[0]);
    }
    if (R32(s + 0x1C) != 0) return leave(0);
    return leave(R32(s + 0x28) != 0 ? 1u : 0u);
}

}  // namespace decomp

// self, triangles, brushes, entities, point, radius and out on the stack
DECOMP_FUNC(00259DF0) {
    decomp::Vehicle_ClipAgainstEntities(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the entity in ebx; msec, move and force on the stack
DECOMP_FUNC(0025BD10) {
    decomp::Vehicle_SlideMove(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the entity, gravity and msec on the stack
DECOMP_FUNC(002611E0) {
    decomp::Vehicle_PlaneSlideMove(ctx.esp);
    decomp::ReturnCdecl(ctx);
}
