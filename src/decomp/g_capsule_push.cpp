// The player's capsule pushed out of what it is stuck in (G_PushCapsuleOutOfSolids): three spheres along the player's
// height pushed out, one after the other, of the entities, the brushes and the triangles around the player.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {

namespace {

constexpr uint32_t kGatherBoxCandidates = 0x002CB0F0;      // CM_GatherBoxCandidates(mins, brushes, triangles; edi maxs)
constexpr uint32_t kFilterBoxCandidates = 0x002C6630;      // CM_FilterBoxCandidates(mins, maxs, mask, tris in, tris out;
                                                           // eax brushes out, ecx brushes in)
constexpr uint32_t kAreaEntities = 0x002CC400;             // SV_AreaEntities(list, size, mask; ecx mins, eax maxs)
constexpr uint32_t kGetEntityMatrix = 0x002DE120;          // G_GetEntityMatrix(ent, out 4x4), stdcall
constexpr uint32_t kPushPointOutOfBrush = 0x002C6400;      // (out; brush in eax, point in esi, radius in xmm2): al
constexpr uint32_t kPushSphereOutOfTriangle = 0x002D1F30;  // (radius, v0, v1, v2, plane; point in eax): al
constexpr uint32_t kEntityHandles = 0x0097A968;  // {entity, its handle's upper bits} per entity number (0x540)
constexpr uint32_t kAreaCount = 0x0098E460;      // the entities SV_AreaEntities found
constexpr uint32_t kAreaMins = 0x0098E470;       // the box it searched (mins, then maxs at 0x98e480)
constexpr uint32_t kAreaMaxs = 0x0098E480;
constexpr uint32_t kAreaList = 0x0098E490;       // their handles (0x80), cleared once
constexpr uint32_t kAreaListOnce = 0x0098E690;   // bit 1: that list cleared

uint32_t R32(uint32_t a) { return kernel::R32(a); }
void W32(uint32_t a, uint32_t v) { kernel::W32(a, v); }
float F32(uint32_t a) { return title_global<float>(a); }
void WF32(uint32_t a, float v) { title_global<float>(a) = v; }
uint8_t& U8(uint32_t a) { return title_global<uint8_t>(a); }

// four lanes, the way the game's packed SSE code (movaps, mulps, addps, divps) holds them
X86Xmm Load4(uint32_t a) {
    X86Xmm v;
    for (uint32_t i = 0; i < 4; i++) v.u[i] = R32(a + i * 4);
    return v;
}
void Store4(uint32_t a, const X86Xmm& v) {
    for (uint32_t i = 0; i < 4; i++) W32(a + i * 4, v.u[i]);
}
// a movss load (upper lanes zero)
X86Xmm Low(float f) {
    X86Xmm v{};
    v.f[0] = f;
    return v;
}
X86Xmm Add(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.f[i] = a.f[i] + b.f[i];
    return v;
}
X86Xmm Sub(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.f[i] = a.f[i] - b.f[i];
    return v;
}
X86Xmm Mul(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.f[i] = a.f[i] * b.f[i];
    return v;
}
X86Xmm Div(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.f[i] = a.f[i] / b.f[i];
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

// a call at the game's esp with its return address: the arguments pushed below esp, the registers as they stand in
// ctx; eax, ecx, edx, the xmm and x87 registers come back as the callee leaves them, esp back at `esp` (the game pops
// the arguments, or the callee does)
void GameCall(uint32_t esp, uint32_t ret, uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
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

// the entity of a handle (number in the low 12 bits, the slot's use count above), 0 when stale; in esi the slot's
// count when the number is in range
bool EntityOfHandle(X86Context& ctx, uint32_t handle) {
    ctx.ecx = handle;
    ctx.eax = handle & 0xFFF;
    if (int32_t(ctx.eax) >= 0x540) return false;
    ctx.esi = R32(ctx.eax * 8 + kEntityHandles + 4);
    ctx.ecx >>= 12;
    if (ctx.ecx != ctx.esi) return false;
    ctx.ebx = R32(ctx.eax * 8 + kEntityHandles);
    return true;
}

}  // namespace

// G_PushCapsuleOutOfSolids(pm, radius): the player (pm +0: its position, 16 bytes) is pushed out of what it is stuck
// in, as three spheres of the radius: at the radius above its position, at half its height (pm +0x118) and at its
// height less the radius. The box around the spheres (the middle one's center, grown by 0x83eba8 times the radius
// and by 0x83eb90 more up and down) is kept in the player's collision entity (ps +0x7c's entity: box at +0x430 and
// +0x440, the candidates found in it at +0x450 and +0x454) and gathered again (CM_GatherBoxCandidates) only when the
// new box is not inside it by 0x82e3c0. The brushes and triangles in the box are filtered into the frame
// (CM_FilterBoxCandidates) and the entities in it listed (SV_AreaEntities, at 0x98e490). Then for each sphere, its
// center: each listed entity still alive and not the player pushes it out, a brush model (+0xdc) by each of its
// brushes of the player's content mask (pm +0x5c) in the entity's space (CM_PushPointOutOfBrush), any other entity to
// the radius plus 0x83eb94 from its box (+0x100 .. +0x110) when nearer than the radius (and farther than 0x83eb4c);
// then each static brush and each triangle (CM_PushSphereOutOfTriangle); the player's position moved with it.
// Returns al: something pushed it. The frame (an aligned 0x1934 bytes under the stack probe), its locals, the calls
// and their registers are the game's, as are the registers it leaves
uint32_t G_PushCapsuleOutOfSolids(uint32_t entry) {
    X86Context& ctx = *t_ctx;
    X86Xmm* x = ctx.xmm;
    // push ebp; mov ebp, esp; and esp, -16; _chkstk(0x1934) (0x1f0fb0: its return address and the caller's ecx left
    // below the aligned esp); push ebx; push esi; push edi
    const uint32_t frame = entry - 4;
    W32(frame, ctx.ebp);
    ctx.ebp = frame;
    const uint32_t aligned = frame & ~15u;
    W32(aligned - 4, 0x002E2F60);
    W32(aligned - 8, ctx.ecx);
    W32(aligned - 0x1938, 0x002E2F60);
    ctx.eax = 0x002E2F60;
    const uint32_t s = aligned - 0x1940;
    W32(s + 8, ctx.ebx);
    W32(s + 4, ctx.esi);
    W32(s, ctx.edi);
    ctx.esp = s;
    auto arg = [&](uint32_t i) { return R32(frame + 8 + i * 4); };
    const uint32_t radius_slot = frame + 0xC;
    const uint32_t point = s + 0x10, box_max = s + 0x30, heights = s + 0x30;
    const uint32_t brushes = s + 0x120, triangles = s + 0x930;
    uint8_t& hit = U8(s + 0xF);

    // the middle sphere's center: the position raised by half the sum of pm +0x108 and +0x118
    const uint32_t pm = ctx.ebx = arg(0);
    ctx.eax = R32(pm);
    x[0] = Low(F32(pm + 0x108));
    x[0].f[0] = x[0].f[0] + F32(pm + 0x118);
    x[0].f[0] = x[0].f[0] * g(0x0083EB24);
    ctx.ecx = ctx.eax;
    W32(point, R32(ctx.ecx));
    W32(point + 4, R32(ctx.ecx + 4));
    ctx.edx = R32(ctx.ecx + 8);
    ctx.ecx = R32(ctx.ecx + 0xC);
    W32(point + 8, ctx.edx);
    x[0].f[0] = x[0].f[0] + F32(point + 8);
    ctx.esi = 0;
    W32(point + 0xC, ctx.ecx);
    ctx.ecx = brushes;
    ctx.edx = triangles;
    W32(triangles + 0x1000, ctx.edx);
    W32(triangles + 0x1004, 0);
    W32(brushes + 0x800, ctx.ecx);
    W32(brushes + 0x804, 0);
    // the player's collision entity
    ctx.ecx = R32(ctx.eax + 0x7C);
    ctx.eax = ctx.ecx & 0xFFF;
    hit = 0;
    WF32(point + 8, x[0].f[0]);
    W32(s + 0x48, 0);
    if (int32_t(ctx.eax) < 0x540) {
        ctx.edx = R32(ctx.eax * 8 + kEntityHandles + 4);
        ctx.ecx >>= 12;
        if (ctx.ecx == ctx.edx) {
            ctx.edx = R32(ctx.eax * 8 + kEntityHandles);
            W32(s + 0x48, ctx.edx);
            ctx.esi = ctx.edx;
        }
    }
    const uint32_t self = ctx.esi;

    // the box around the three spheres: the center less and plus 0x83eba8 times the radius, 0x83eb90 more in height
    x[7] = Low(F32(radius_slot));
    x[0] = Low(g(0x0083EBA8));
    x[3] = Load4(self + 0x430);
    x[0] = Lane(x[0], 0);
    x[1].f[0] = x[7].f[0];
    x[1] = Lane(x[1], 0);
    x[0] = Mul(x[0], x[1]);
    x[1] = Load4(point);
    x[2] = x[1];
    x[1] = Add(x[1], x[0]);
    Store4(box_max, x[1]);
    x[2] = Sub(x[2], x[0]);
    x[0] = Low(g(0x0083EB90));
    Store4(point, x[2]);
    x[1] = Low(F32(point + 8));
    x[1].f[0] = x[1].f[0] - x[0].f[0];
    WF32(point + 8, x[1].f[0]);
    x[1] = Low(F32(box_max + 8));
    x[1].f[0] = x[1].f[0] + x[0].f[0];
    x[0] = Load4(0x0082E3C0);
    WF32(box_max + 8, x[1].f[0]);
    x[1] = Load4(self + 0x440);
    x[2] = Load4(box_max);
    ctx.edi = self + 0x440;
    ctx.eax = self + 0x430;
    x[2] = Sub(x[2], x[1]);
    x[1] = Load4(point);
    x[3] = Sub(x[3], x[1]);
    x[3] = Max(x[3], x[2]);
    for (int i = 0; i < 4; i++) x[3].u[i] = x[3].f[i] < x[0].f[i] ? 0xFFFFFFFFu : 0u;
    ctx.ecx = (x[3].u[0] >> 31) | (x[3].u[1] >> 31) << 1 | (x[3].u[2] >> 31) << 2 | (x[3].u[3] >> 31) << 3;
    ctx.ecx &= 7;
    if (ctx.ecx != 7) {
        // not inside the entity's box: the new box kept there and its candidates gathered again
        for (uint32_t i = 0; i < 16; i += 4) {
            ctx.ecx = R32(point + i);
            W32(ctx.eax + i, ctx.ecx);
        }
        for (uint32_t i = 0; i < 16; i += 4) {
            ctx.ecx = R32(box_max + i);
            W32(ctx.edi + i, ctx.ecx);
        }
        ctx.edx = R32(self + 0x454);
        ctx.ecx = R32(self + 0x450);
        GameCall(s, 0x002E30F7, kGatherBoxCandidates, {ctx.eax, ctx.ecx, ctx.edx});
        x[7] = Low(F32(radius_slot));
    }
    // its brushes and triangles in the box, into the frame
    ctx.eax = R32(self + 0x450);
    ctx.ecx = R32(pm + 0x5C);
    {
        const uint32_t tris_in = ctx.eax, mask = ctx.ecx;
        ctx.ecx = R32(self + 0x454);
        ctx.edx = box_max;
        ctx.eax = brushes;
        GameCall(s, 0x002E312E, kFilterBoxCandidates, {point, box_max, mask, tris_in, triangles});
    }
    // the entities in it (the list cleared once)
    ctx.eax = (ctx.eax & 0xFFFFFF00u) | title_global<uint8_t>(kAreaListOnce);
    if (!(ctx.eax & 1)) {
        title_global<uint32_t>(kAreaListOnce) |= 1;
        for (uint32_t i = 0; i < 0x200; i += 4) title_global<uint32_t>(kAreaList + i) = 0;
        ctx.ecx = 0;
        ctx.eax = 0;
        ctx.edi = kAreaListOnce;
    }
    ctx.ecx = R32(point);
    ctx.edx = R32(point + 4);
    ctx.eax = R32(point + 8);
    W32(kAreaMins, ctx.ecx);
    ctx.ecx = R32(point + 0xC);
    W32(kAreaMins + 4, ctx.edx);
    ctx.edx = R32(box_max);
    W32(kAreaMins + 8, ctx.eax);
    ctx.eax = R32(box_max + 4);
    W32(kAreaMins + 0xC, ctx.ecx);
    ctx.ecx = R32(box_max + 8);
    W32(kAreaMaxs, ctx.edx);
    ctx.edx = R32(box_max + 0xC);
    W32(kAreaMaxs + 4, ctx.eax);
    W32(kAreaMaxs + 8, ctx.ecx);
    W32(kAreaMaxs + 0xC, ctx.edx);
    ctx.eax = R32(pm + 0x5C);
    {
        const uint32_t mask = ctx.eax;
        ctx.eax = kAreaMaxs;
        ctx.ecx = kAreaMins;
        GameCall(s, 0x002E31BA, kAreaEntities, {kAreaList, 0x80, mask});
    }
    W32(kAreaCount, ctx.eax);

    // the three spheres' heights above the position: the radius, half the height, the height less the radius
    x[0] = Low(F32(pm + 0x118));
    x[0].f[0] = x[0].f[0] * g(0x0083EB24);
    WF32(heights + 4, x[0].f[0]);
    x[0] = Low(F32(pm + 0x118));
    x[0].f[0] = x[0].f[0] - x[7].f[0];
    WF32(heights, x[7].f[0]);
    WF32(heights + 8, x[0].f[0]);
    W32(s + 0x44, 0);
    do {
        ctx.ebx = arg(0);
        // the sphere's center
        ctx.ecx = R32(ctx.ebx);
        ctx.edx = R32(ctx.ecx);
        ctx.eax = R32(ctx.ecx + 4);
        W32(point, ctx.edx);
        ctx.edx = R32(ctx.ecx + 8);
        W32(point + 4, ctx.eax);
        ctx.eax = R32(ctx.ecx + 0xC);
        ctx.ecx = R32(s + 0x44);
        W32(point + 8, ctx.edx);
        x[0] = Low(F32(point + 8));
        x[0].f[0] = x[0].f[0] + F32(heights + ctx.ecx * 4);
        W32(point + 0xC, ctx.eax);
        ctx.eax = R32(kAreaCount);
        ctx.edx = 0;
        WF32(point + 8, x[0].f[0]);
        W32(s + 0x2C, 0);

        // the entities around
        if (int32_t(ctx.eax) > 0) {
            do {
                [&] {
                    if (!EntityOfHandle(ctx, R32(kAreaList + ctx.edx * 4))) return;
                    const uint32_t ent = ctx.ebx;
                    if (ent == 0 || ent == R32(s + 0x48)) return;
                    ctx.eax = at<uint32_t>(ent, 0xDC);
                    if (ctx.eax != 0) {
                        // a brush model: the center taken into its space (s + 0x90), pushed out of each of its
                        // brushes of the player's contents, and back
                        const uint32_t matrix = s + 0xB0;
                        ctx.edx = matrix;
                        GameCall(s, 0x002E32B0, kGetEntityMatrix, {ent, matrix});
                        for (uint32_t i = 0; i < 0x30; i += 4) W32(s + 0xF0 + i, R32(matrix + i));
                        ctx.ecx = 0, ctx.esi = s + 0xE0, ctx.edi = s + 0x120;
                        x[4] = Load4(s + 0x100);
                        x[3] = Load4(s + 0xF0);
                        x[1] = Load4(s + 0x110);
                        const uint32_t model = ctx.edi = at<uint32_t>(ent, 0xDC);
                        ctx.eax = R32(model);
                        x[0] = x[3];
                        x[0] = Shuf(x[0], x[4], 0x44);
                        x[2] = x[0];
                        x[0] = Shuf(x[0], x[1], 0x5D);
                        x[2] = Shuf(x[2], x[1], 0x08);
                        x[3] = Shuf(x[3], x[4], 0xEE);
                        x[4] = Load4(s + 0xE0);
                        x[3] = Shuf(x[3], x[1], 0xA8);
                        x[1] = Load4(point);
                        x[1] = Sub(x[1], x[4]);
                        x[5] = Lane(x[1], 2);
                        x[3] = Mul(x[3], x[5]);
                        x[5] = Lane(x[1], 1);
                        x[0] = Mul(x[0], x[5]);
                        x[5] = Lane(x[1], 0);
                        x[2] = Mul(x[2], x[5]);
                        x[2] = Add(x[2], x[0]);
                        ctx.ebx = 0;
                        x[0] = x[2];
                        x[0] = Add(x[0], x[3]);
                        Store4(s + 0x90, x[0]);
                        W32(s + 0x4C, 0);
                        if (ctx.eax != 0) {
                            do {
                                ctx.eax = R32(model + 4);
                                ctx.edx = arg(0);
                                ctx.ecx = R32(ctx.eax + ctx.ebx + 8);
                                ctx.esi = R32(ctx.edx + 0x5C);
                                ctx.eax += ctx.ebx;
                                if (ctx.esi & ctx.ecx) {
                                    x[2] = Low(F32(radius_slot));
                                    ctx.ecx = s + 0x90;
                                    ctx.esi = ctx.ecx;
                                    GameCall(s, 0x002E3377, kPushPointOutOfBrush, {s + 0x90});
                                    ctx.ecx = (ctx.ecx & 0xFFFFFF00u) | hit;
                                    x[0] = Load4(s + 0x90);
                                    x[4] = Load4(s + 0xE0);
                                    ctx.ecx = (ctx.ecx & 0xFFFFFF00u) | uint8_t(uint8_t(ctx.ecx) | uint8_t(ctx.eax));
                                    hit = uint8_t(ctx.ecx);
                                }
                                ctx.eax = R32(s + 0x4C) + 1;
                                ctx.ecx = R32(model);
                                ctx.ebx += 0x40;
                                W32(s + 0x4C, ctx.eax);
                            } while (ctx.eax < ctx.ecx);
                        }
                        x[2] = Load4(s + 0xD0);
                        x[3] = Load4(s + 0xC0);
                        x[7] = Low(F32(radius_slot));
                        ctx.edx = R32(s + 0x2C);
                        x[1] = Lane(x[0], 2);
                        x[2] = Mul(x[2], x[1]);
                        x[1] = Lane(x[0], 1);
                        x[3] = Mul(x[3], x[1]);
                        x[1] = Lane(x[0], 0);
                        x[0] = Load4(s + 0xB0);
                        x[0] = Mul(x[0], x[1]);
                        x[4] = Add(x[4], x[0]);
                        x[4] = Add(x[4], x[3]);
                        x[0] = x[4];
                        x[0] = Add(x[0], x[2]);
                        Store4(point, x[0]);
                        return;
                    }
                    // any other entity: out of its box to the radius (plus 0x83eb94) when within the radius
                    x[1] = Load4(point);
                    x[2] = Load4(ent + 0x100);
                    x[0] = Load4(ent + 0x110);
                    x[3] = x[1];
                    x[3] = Max(x[3], x[2]);
                    x[3] = Min(x[3], x[0]);
                    x[1] = Sub(x[1], x[3]);
                    x[0] = x[1];
                    x[0] = Mul(x[0], x[1]);
                    x[2] = Lane(x[0], 2);
                    x[3] = Lane(x[0], 1);
                    x[0].f[0] = x[0].f[0] + x[3].f[0];
                    x[0].f[0] = x[0].f[0] + x[2].f[0];
                    Store4(s + 0xA0, x[0]);
                    x[0] = Low(F32(s + 0xA0));
                    x[2] = x[7];
                    x[2].f[0] = x[2].f[0] * x[7].f[0];
                    if (!(x[2].f[0] > x[0].f[0])) return;
                    if (!(x[0].f[0] > g(0x0083EB4C))) return;
                    x87_push(ctx, double(F32(s + 0xA0)));
                    hit = 1;
                    X87_ST(0) = X87(std::sqrt(X87_ST(0)));
                    WF32(s + 0x2C, float(X87_ST(0)));
                    x87_push(ctx, double(F32(radius_slot)));
                    X87_ST(0) = X87(X87_ST(0) - X87_ST(1));
                    x[0] = Lane(Low(F32(s + 0x2C)), 0);
                    x[2] = Lane(x[0], 0);
                    X87_ST(0) = X87(X87_ST(0) + double(g(0x0083EB94)));
                    x[1] = Div(x[1], x[2]);
                    WF32(s + 0x2C, float(X87_ST(0)));
                    x87_pop(ctx);
                    x[0] = Lane(Low(F32(s + 0x2C)), 0);
                    x87_pop(ctx);
                    x[0] = Mul(x[0], x[1]);
                    x[1] = Load4(point);
                    x[1] = Add(x[1], x[0]);
                    Store4(point, x[1]);
                }();
                ctx.eax = R32(kAreaCount);
                ctx.edx++;
                W32(s + 0x2C, ctx.edx);
            } while (int32_t(ctx.edx) < int32_t(ctx.eax));
        }

        // the static brushes
        ctx.ebx = R32(brushes + 0x804);
        ctx.edi = 0;
        if (int32_t(ctx.ebx) > 0) {
            do {
                ctx.edx = R32(brushes + 0x800);
                ctx.eax = R32(ctx.edx + ctx.edi * 4);
                ctx.ecx = point;
                ctx.esi = ctx.ecx;
                x[2] = x[7];
                GameCall(s, 0x002E34E9, kPushPointOutOfBrush, {point});
                ctx.edx = (ctx.edx & 0xFFFFFF00u) | hit;
                x[7] = Low(F32(radius_slot));
                ctx.edx = (ctx.edx & 0xFFFFFF00u) | uint8_t(uint8_t(ctx.edx) | uint8_t(ctx.eax));
                ctx.edi++;
                hit = uint8_t(ctx.edx);
            } while (int32_t(ctx.edi) < int32_t(ctx.ebx));
        }

        // the triangles: plane (s + 0x80) and corners (s + 0x70, 0x60, 0x50, six bits each in a dword)
        ctx.eax = R32(triangles + 0x1004);
        ctx.esi = 0;
        if (int32_t(ctx.eax) > 0) {
            ctx.ebx = R32(triangles + 0x1000);
            do {
                ctx.eax = R32(ctx.ebx + ctx.esi * 8 + 4);
                ctx.ecx = R32(ctx.ebx + ctx.esi * 8);
                ctx.edi = R32(ctx.ecx + 0x44);
                ctx.edx = (ctx.eax << 4) + ctx.edi;
                W32(s + 0x80, R32(ctx.edx));
                W32(s + 0x84, R32(ctx.edx + 4));
                ctx.edi = R32(ctx.edx + 8);
                ctx.edx = R32(ctx.edx + 0xC);
                W32(s + 0x8C, ctx.edx);
                ctx.edx = R32(ctx.ecx + 0x3C);
                ctx.eax = R32(ctx.edx + ctx.eax * 4);
                ctx.ecx = R32(ctx.ecx + 0x34);
                ctx.edx = ((ctx.eax & 0x3F) << 4) + ctx.ecx;
                W32(s + 0x88, ctx.edi);
                W32(s + 0x70, R32(ctx.edx));
                W32(s + 0x74, R32(ctx.edx + 4));
                ctx.edi = R32(ctx.edx + 8);
                ctx.edx = R32(ctx.edx + 0xC);
                W32(s + 0x7C, ctx.edx);
                ctx.edx = (((ctx.eax >> 6) & 0x3F) << 4) + ctx.ecx;
                ctx.eax = (((ctx.eax >> 12) & 0x3F) << 4) + ctx.ecx;
                W32(s + 0x78, ctx.edi);
                ctx.edi = R32(ctx.edx);
                ctx.ecx = R32(ctx.eax);
                W32(s + 0x60, ctx.edi);
                W32(s + 0x64, R32(ctx.edx + 4));
                ctx.edi = R32(ctx.edx + 8);
                ctx.edx = R32(ctx.edx + 0xC);
                W32(s + 0x6C, ctx.edx);
                ctx.edx = R32(ctx.eax + 4);
                W32(s + 0x50, ctx.ecx);
                ctx.ecx = R32(ctx.eax + 8);
                W32(s + 0x54, ctx.edx);
                ctx.edx = R32(ctx.eax + 0xC);
                W32(s + 0x58, ctx.ecx);
                W32(s + 0x5C, ctx.edx);
                W32(s + 0x68, ctx.edi);
                ctx.edx = s + 0x60;
                ctx.eax = ctx.ecx = point;
                GameCall(s, 0x002E35FA, kPushSphereOutOfTriangle,
                         {R32(radius_slot), s + 0x70, s + 0x60, s + 0x50, s + 0x80});
                ctx.edx = (ctx.edx & 0xFFFFFF00u) | hit;
                ctx.edx = (ctx.edx & 0xFFFFFF00u) | uint8_t(uint8_t(ctx.edx) | uint8_t(ctx.eax));
                ctx.eax = R32(triangles + 0x1004);
                ctx.esi++;
                hit = uint8_t(ctx.edx);
            } while (int32_t(ctx.esi) < int32_t(ctx.eax));
            x[7] = Low(F32(radius_slot));
        }

        // the position moved with the center
        ctx.eax = arg(0);
        ctx.edx = R32(ctx.eax);
        for (uint32_t i = 0; i < 16; i += 4) {
            ctx.ecx = R32(point + i);
            W32(ctx.edx + i, ctx.ecx);
        }
        ctx.eax = R32(ctx.eax);
        ctx.ecx = R32(s + 0x44);
        x[0] = Low(F32(ctx.eax + 8));
        x[0].f[0] = x[0].f[0] - F32(heights + ctx.ecx * 4);
        ctx.ecx++;
        WF32(ctx.eax + 8, x[0].f[0]);
        W32(s + 0x44, ctx.ecx);
    } while (int32_t(ctx.ecx) < 3);

    ctx.eax = (ctx.eax & 0xFFFFFF00u) | hit;
    ctx.edi = R32(s);
    ctx.esi = R32(s + 4);
    ctx.ebx = R32(s + 8);
    ctx.ebp = R32(frame);
    ctx.esp = entry;
    return ctx.eax & 0xFF;
}

}  // namespace decomp

// pm and the radius on the stack
DECOMP_FUNC(002E2F50) {
    decomp::G_PushCapsuleOutOfSolids(ctx.esp);
    decomp::ReturnCdecl(ctx);
}
