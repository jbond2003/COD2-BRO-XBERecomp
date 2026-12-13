// made-up cases for a2 round 16 (physics world functions):
// - a2_r16_remove: PhysWorld_RemoveBodyConstraints (0xB5010) on a hand-built world ([0x90A87C]): seven pools of
//   constraint pointers (two body words each, the body asked for in some) and the in-place pool at +0x264 (items,
//   used slots, slot indices, capacity, count, kept consistent); a pool whose remove is a stand-in never shrinks, so
//   each case ends at a random stand-in call (dt::g_end_after).
// - a2_r16_sphere: Phys_SphereShapeContact (0xB26C0): sphere, 4x4 transform, a shape whose vtable's +0x10 is a
//   stand-in popping 16 bytes (0x17E210's), out; the overlap answer and Gjk_ClosestPoints' answers made up (dt::g_seq).
// - a2_r16_step: PhysWorld_Substep (0xBE390) on a hand-built world: hooks at [0x90A888], [0x90A88C] and the world's
//   +0xC set or not, bodies and joints, an island list (reached through the step's local the island builder fills, so
//   set up there, or passed as dt's bits when the integration loops store dt in it), joint states and their saved
//   copies, contact buffers and contacts whose pair is gone or not; the remove of a gone contact never shrinks the
//   list under its stand-in, so each case ends at a stand-in call at the latest.

DT_FN(000B5010) DT_FN(000B26C0) DT_FN(000BE390)

DT_SUITE(a2_r16_remove) {
    using namespace dt;
    X86Context c;
    Keep world_ptr(0x0090A87C, 4);
    for (int k = 0; k < 300; k++) {
        Reset();
        g_force = false;
        g_end_after = 1 + Rand() % 4;
        const uint32_t body = Buf(0x10), other = Buf(0x10);
        const auto Word = [&]() { const uint32_t r = Rand() % 7; return r == 0 ? body : r < 4 ? other : r < 5 ? 0u : Buf(4); };
        const uint32_t w = Buf(0x300);
        for (uint32_t p : {0x1FCu, 0x228u, 0x23Cu, 0x250u, 0x278u, 0x28Cu, 0x2A0u}) {
            const uint32_t n = Rand() % 4, arr = Buf(4 * n + 4);
            for (uint32_t i = 0; i < n; i++) {
                const uint32_t it = Buf(8);
                W32(it, Word()), W32(it + 4, Word());
                W32(arr + 4 * i, it);
            }
            W32(w + p + 4, arr), W32(w + p + 0x10, Rand() % 8 == 0 ? 0u - (Rand() % 2) : n);
        }
        // the in-place pool: items of 16 bytes, used slots (item pointers), item -> slot indices
        const uint32_t cap = 1 + Rand() % 5, items = Buf(16 * cap), used = Buf(4 * cap), idx = Buf(4 * cap);
        uint32_t perm[5] = {0, 1, 2, 3, 4};
        for (uint32_t i = cap; i > 1; i--) std::swap(perm[i - 1], perm[Rand() % i]);
        for (uint32_t i = 0; i < cap; i++) {
            W32(used + 4 * i, items + 16 * perm[i]), W32(idx + 4 * perm[i], i);
            W32(items + 16 * i, Word()), W32(items + 16 * i + 4, Word());
        }
        const uint32_t p5 = w + 0x264;
        W32(p5, items), W32(p5 + 4, used), W32(p5 + 8, idx), W32(p5 + 0xC, cap), W32(p5 + 0x10, Rand() % (cap + 1));
        W32(0x0090A87C, w);
        Frame(c, live, {Rand() % 8 == 0 ? 0u : body});
        DT_CASE(c, base, 000B5010);
    }
}

DT_SUITE(a2_r16_sphere) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 300; k++) {
        Reset();
        g_force = false;
        g_end_after = Rand() % 3 ? 0 : 1 + Rand() % 8;
        const uint32_t sphere = Buf(0x20), xform = Buf(0x40), shape = Buf(0x10), vt = Buf(0x20), out = Buf(0x40);
        for (uint32_t i = 0x10; i < 0x1C; i += 4) WF(sphere + i, RandF(-4, 4));
        WF(sphere + 0x1C, Rand() % 8 == 0 ? 0.0f : RandF(0.05f, 3));
        for (uint32_t i = 0; i < 16; i++) WF(xform + 4 * i, Rand() % 3 ? (i % 5 == 0 ? 1.0f : 0.0f) : RandF(-2, 2));
        W32(vt + 0x10, 0x0017E210), W32(shape, vt);
        // the overlap answer, then Gjk_ClosestPoints' answers: mostly "no further progress"
        g_seq = {Rand() % 3 ? 1u : 0u};
        for (int i = 0; i < 8; i++) g_seq.push_back(Rand() % 3 == 0 ? 1u : 0u);
        Frame(c, live, {sphere, xform, shape, out});
        DT_CASE(c, base, 000B26C0);
    }
}

DT_SUITE(a2_r16_step) {
    using namespace dt;
    X86Context c;
    Keep hooks(0x0090A888, 8), busy(0x009098CC, 4);
    for (int k = 0; k < 400; k++) {
        Reset();
        g_force = false;
        g_end_after = Rand() % 4 ? 38 : 1 + Rand() % 20;  // the stand-in log wraps after 38 calls: 38 at most
        W32(0x0090A888, Rand() % 2 ? 0x0011D640u : 0u), W32(0x0090A88C, Rand() % 2 ? 0x0011D640u : 0u);
        const uint32_t w = Buf(0x220);
        W32(w + 0xC, Rand() % 2 ? 0x0011D640u : 0u);
        // islands: +0x20 the body whose +0x13C and +0x140 give the step count, +0x30 and +0x34 written, +0x38 next
        uint32_t head = 0;
        for (uint32_t i = Rand() % 4; i > 0; i--) {
            const uint32_t isl = Buf(0x40), b = Buf(0x150);
            WF(b + 0x13C, Rand() % 6 ? RandF(0.5f, 60) : 0.0f), WF(b + 0x140, Rand() % 6 ? RandF(0.25f, 8) : 0.0f);
            W32(isl + 0x20, b), W32(isl + 0x38, head);
            head = isl;
        }
        const uint32_t nb = Rand() % 3, nj = Rand() % 3, bodies = Buf(4 * nb + 4), joints = Buf(4 * nj + 4);
        for (uint32_t i = 0; i < nb; i++) W32(bodies + 4 * i, Buf(0x20));
        for (uint32_t i = 0; i < nj; i++) {
            const uint32_t j = Buf(0x1B4);
            W32(j + 0x1B0, Buf(0x40)), W32(joints + 4 * i, j);
        }
        W32(w + 0x1EC, bodies), W32(w + 0x1F8, nb), W32(w + 0x1D8, joints), W32(w + 0x1E4, nj);
        W32(w + 0x30, Buf(0x10)), W32(w + 0x34, Buf(0x10)), W32(w + 0x1C4, Buf(0x20));
        // contacts: +0 and +4 the bodies, +0x24 and +0x28 the pair slots (+8 of the one at +0x28: 0 when the pair is gone)
        const uint32_t nc = Rand() % 4, cs = Buf(4 * nc + 4);
        for (uint32_t i = 0; i < nc; i++) {
            const uint32_t ct = Buf(0x30), s1 = Buf(0x10), s2 = Buf(0x10);
            W32(s2 + 8, Rand() % 3 ? 1u : 0u);
            W32(ct, Rand() % 4), W32(ct + 4, Rand() % 4), W32(ct + 0x24, s1), W32(ct + 0x28, s2);
            W32(cs + 4 * i, ct);
        }
        W32(w + 0x200, cs), W32(w + 0x20C, nc);
        // dt: when a body or joint is integrated the step's island list local gets dt's bits, so dt is the list
        const uint32_t dt_bits = (nb || nj) ? head : (Rand() % 2 ? Rand() : 0x3C888889u);
        Frame(c, live, {dt_bits, Rand() % 2});
        W32(c.esp - 8, head);
        c.ecx = w;
        DT_CASE(c, base, 000BE390);
    }
}

// - a2_r16_pools: the physics world's small functions (getters, pool wrappers, constraint and ragdoll methods) on a
//   hand-built world ([0x90A87C]): ten pools (+0 items, +4 used slots, +8 item to slot, +0xC capacity, +0x10 count,
//   kept consistent and never full, so an allocation never takes the game's null-pointer path), bodies with flags
//   (+0x144, bit 0x20 among them) and link counts, constraint pair slots; ragdolls with bodies (some null), linked
//   constraint slots and attached objects; each case ends at a random stand-in call at the latest (the pool frees are
//   stand-ins that never shrink their pool).

DT_FN(000B3010) DT_FN(000B30E0) DT_FN(000B3170) DT_FN(000B32C0) DT_FN(000B32E0) DT_FN(000B3460) DT_FN(000B3D00)
DT_FN(000B3D30) DT_FN(000B3D60) DT_FN(000B3D90) DT_FN(000B4040) DT_FN(000B4060) DT_FN(000B40A0) DT_FN(000B4100)
DT_FN(000B4150) DT_FN(000B41B0) DT_FN(000B41D0) DT_FN(000B41E0) DT_FN(000B41F0) DT_FN(000B4200) DT_FN(000B4210)
DT_FN(000B4220) DT_FN(000B4230) DT_FN(000B4240) DT_FN(000B4250) DT_FN(000B4260) DT_FN(000B4270) DT_FN(000B4290)
DT_FN(000B42B0) DT_FN(000B42D0) DT_FN(000B42F0) DT_FN(000B4310) DT_FN(000B4330) DT_FN(000B4350) DT_FN(000B4370)
DT_FN(000B4390) DT_FN(000B43B0) DT_FN(000B43C0) DT_FN(000B43D0) DT_FN(000B43E0) DT_FN(000B43F0) DT_FN(000B4400)
DT_FN(000B4410) DT_FN(000B4420) DT_FN(000B4430) DT_FN(000B4440) DT_FN(000B44E0) DT_FN(000B4810) DT_FN(000B48F0)
DT_FN(000B4910) DT_FN(000B4930) DT_FN(000B4950) DT_FN(000B4970) DT_FN(000B4990) DT_FN(000B49D0) DT_FN(000B49F0)
DT_FN(000B4A10) DT_FN(000B4A30) DT_FN(000B4A50) DT_FN(000B4A70) DT_FN(000B4A90) DT_FN(000B4AB0) DT_FN(000B4B90)
DT_FN(000B4BF0) DT_FN(000B4C10) DT_FN(000B4CB0) DT_FN(000B4FF0) DT_FN(000B5330) DT_FN(000B5740) DT_FN(000B5E20)
DT_FN(000B61F0) DT_FN(000B6390) DT_FN(000B63C0) DT_FN(000B63E0) DT_FN(000B74D0)

// the functions above by address, to run one picked at random
struct A2R16Fn {
    uint32_t a;
    void (*orig)(X86Context&, uint8_t*);
    void (*run)(X86Context&, uint8_t*);
};
static const A2R16Fn a2_r16_fns[] = {
    {0x000B3010, __imp__sub_000B3010, dt_run_000B3010},
    {0x000B30E0, __imp__sub_000B30E0, dt_run_000B30E0},
    {0x000B3170, __imp__sub_000B3170, dt_run_000B3170},
    {0x000B32C0, __imp__sub_000B32C0, dt_run_000B32C0},
    {0x000B32E0, __imp__sub_000B32E0, dt_run_000B32E0},
    {0x000B3460, __imp__sub_000B3460, dt_run_000B3460},
    {0x000B3D00, __imp__sub_000B3D00, dt_run_000B3D00},
    {0x000B3D30, __imp__sub_000B3D30, dt_run_000B3D30},
    {0x000B3D60, __imp__sub_000B3D60, dt_run_000B3D60},
    {0x000B3D90, __imp__sub_000B3D90, dt_run_000B3D90},
    {0x000B4040, __imp__sub_000B4040, dt_run_000B4040},
    {0x000B4060, __imp__sub_000B4060, dt_run_000B4060},
    {0x000B40A0, __imp__sub_000B40A0, dt_run_000B40A0},
    {0x000B4100, __imp__sub_000B4100, dt_run_000B4100},
    {0x000B4150, __imp__sub_000B4150, dt_run_000B4150},
    {0x000B41B0, __imp__sub_000B41B0, dt_run_000B41B0},
    {0x000B41D0, __imp__sub_000B41D0, dt_run_000B41D0},
    {0x000B41E0, __imp__sub_000B41E0, dt_run_000B41E0},
    {0x000B41F0, __imp__sub_000B41F0, dt_run_000B41F0},
    {0x000B4200, __imp__sub_000B4200, dt_run_000B4200},
    {0x000B4210, __imp__sub_000B4210, dt_run_000B4210},
    {0x000B4220, __imp__sub_000B4220, dt_run_000B4220},
    {0x000B4230, __imp__sub_000B4230, dt_run_000B4230},
    {0x000B4240, __imp__sub_000B4240, dt_run_000B4240},
    {0x000B4250, __imp__sub_000B4250, dt_run_000B4250},
    {0x000B4260, __imp__sub_000B4260, dt_run_000B4260},
    {0x000B4270, __imp__sub_000B4270, dt_run_000B4270},
    {0x000B4290, __imp__sub_000B4290, dt_run_000B4290},
    {0x000B42B0, __imp__sub_000B42B0, dt_run_000B42B0},
    {0x000B42D0, __imp__sub_000B42D0, dt_run_000B42D0},
    {0x000B42F0, __imp__sub_000B42F0, dt_run_000B42F0},
    {0x000B4310, __imp__sub_000B4310, dt_run_000B4310},
    {0x000B4330, __imp__sub_000B4330, dt_run_000B4330},
    {0x000B4350, __imp__sub_000B4350, dt_run_000B4350},
    {0x000B4370, __imp__sub_000B4370, dt_run_000B4370},
    {0x000B4390, __imp__sub_000B4390, dt_run_000B4390},
    {0x000B43B0, __imp__sub_000B43B0, dt_run_000B43B0},
    {0x000B43C0, __imp__sub_000B43C0, dt_run_000B43C0},
    {0x000B43D0, __imp__sub_000B43D0, dt_run_000B43D0},
    {0x000B43E0, __imp__sub_000B43E0, dt_run_000B43E0},
    {0x000B43F0, __imp__sub_000B43F0, dt_run_000B43F0},
    {0x000B4400, __imp__sub_000B4400, dt_run_000B4400},
    {0x000B4410, __imp__sub_000B4410, dt_run_000B4410},
    {0x000B4420, __imp__sub_000B4420, dt_run_000B4420},
    {0x000B4430, __imp__sub_000B4430, dt_run_000B4430},
    {0x000B4440, __imp__sub_000B4440, dt_run_000B4440},
    {0x000B44E0, __imp__sub_000B44E0, dt_run_000B44E0},
    {0x000B4810, __imp__sub_000B4810, dt_run_000B4810},
    {0x000B48F0, __imp__sub_000B48F0, dt_run_000B48F0},
    {0x000B4910, __imp__sub_000B4910, dt_run_000B4910},
    {0x000B4930, __imp__sub_000B4930, dt_run_000B4930},
    {0x000B4950, __imp__sub_000B4950, dt_run_000B4950},
    {0x000B4970, __imp__sub_000B4970, dt_run_000B4970},
    {0x000B4990, __imp__sub_000B4990, dt_run_000B4990},
    {0x000B49D0, __imp__sub_000B49D0, dt_run_000B49D0},
    {0x000B49F0, __imp__sub_000B49F0, dt_run_000B49F0},
    {0x000B4A10, __imp__sub_000B4A10, dt_run_000B4A10},
    {0x000B4A30, __imp__sub_000B4A30, dt_run_000B4A30},
    {0x000B4A50, __imp__sub_000B4A50, dt_run_000B4A50},
    {0x000B4A70, __imp__sub_000B4A70, dt_run_000B4A70},
    {0x000B4A90, __imp__sub_000B4A90, dt_run_000B4A90},
    {0x000B4AB0, __imp__sub_000B4AB0, dt_run_000B4AB0},
    {0x000B4B90, __imp__sub_000B4B90, dt_run_000B4B90},
    {0x000B4BF0, __imp__sub_000B4BF0, dt_run_000B4BF0},
    {0x000B4C10, __imp__sub_000B4C10, dt_run_000B4C10},
    {0x000B4CB0, __imp__sub_000B4CB0, dt_run_000B4CB0},
    {0x000B4FF0, __imp__sub_000B4FF0, dt_run_000B4FF0},
    {0x000B5330, __imp__sub_000B5330, dt_run_000B5330},
    {0x000B5740, __imp__sub_000B5740, dt_run_000B5740},
    {0x000B5E20, __imp__sub_000B5E20, dt_run_000B5E20},
    {0x000B61F0, __imp__sub_000B61F0, dt_run_000B61F0},
    {0x000B6390, __imp__sub_000B6390, dt_run_000B6390},
    {0x000B63C0, __imp__sub_000B63C0, dt_run_000B63C0},
    {0x000B63E0, __imp__sub_000B63E0, dt_run_000B63E0},
    {0x000B74D0, __imp__sub_000B74D0, dt_run_000B74D0},
};
#define A2R16_CASE(ctx, base, f) a2_r16_t::CaseAt(ctx, base, f)

namespace a2_r16_t {
using namespace dt;
struct World {
    uint32_t w = 0, bodies[6] = {}, pool10 = 0;
};
// a pool at p: cap items of size bytes, count of them in use (below cap unless full)
inline void MakePool(uint32_t p, uint32_t size, const World& wd, bool full) {
    const uint32_t cap = 1 + Rand() % 4, items = Buf(size * cap), used = Buf(4 * cap), idx = Buf(4 * cap);
    uint32_t perm[4] = {0, 1, 2, 3};
    for (uint32_t i = cap; i > 1; i--) std::swap(perm[i - 1], perm[Rand() % i]);
    for (uint32_t i = 0; i < cap; i++) {
        W32(used + 4 * i, items + size * perm[i]), W32(idx + 4 * perm[i], i);
        const uint32_t it = items + size * i;
        W32(it, Rand() % 5 ? wd.bodies[Rand() % 6] : 0u), W32(it + 4, Rand() % 5 ? wd.bodies[Rand() % 6] : 0u);
        if (size >= 0x30) {
            const uint32_t s1 = Buf(0x10), s2 = Buf(0x10);
            W32(s1 + 8, Rand() % 5), W32(s2 + 8, Rand() % 5);
            W32(it + 0x24, s1), W32(it + 0x28, s2);
        }
        if (size >= 0x160) W32(it + 0x158, Rand() % 3 ? 0u : Rand());
    }
    W32(p, items), W32(p + 4, used), W32(p + 8, idx), W32(p + 0xC, cap);
    W32(p + 0x10, full ? cap : Rand() % cap);
}
inline World MakeWorld() {
    World wd;
    for (uint32_t& b : wd.bodies) {
        b = Buf(0x170);
        W32(b + 0x144, Rand() % 4 ? Rand() & 0x21 : 0x20);
    }
    wd.w = Buf(0x300);
    const uint32_t pools[10][2] = {{0x1D4, 0x1C0}, {0x1E8, 0x170}, {0x1FC, 0x30}, {0x228, 0x50}, {0x23C, 0xF0},
                                   {0x250, 0x60},  {0x264, 0x10},  {0x278, 0x1B0}, {0x28C, 0xE0}, {0x2A0, 0xD0}};
    for (const auto& p : pools) MakePool(wd.w + p[0], p[1], wd, false);
    W32(0x0090A87C, wd.w);
    return wd;
}
// a ragdoll: n bodies at +0x28 (count +0x2C, some null when nulls), linked constraints at +0x88, attached objects
// at +0x410 (count +0x464, owners at +0x44)
inline uint32_t MakeRagdoll(uint32_t n, bool nulls, uint32_t owner) {
    const uint32_t r = Buf(0x490), arr = Buf(4 * n + 4);
    for (uint32_t i = 0; i < n; i++) W32(arr + 4 * i, nulls && Rand() % 4 == 0 ? 0u : Buf(0x170));
    W32(r + 0x28, arr), W32(r + 0x2C, n), W32(r + 0x88, Buf(4 * n + 4));
    const uint32_t na = Rand() % 6;
    for (uint32_t i = 0; i < na; i++) {
        const uint32_t o = Buf(0x48);
        W32(o + 0x44, Rand() % 3 == 0 ? owner : Rand());
        W32(r + 0x410 + 4 * i, o);
    }
    W32(r + 0x464, na);
    return r;
}
// runs the case of the function at f (one of a2_r16_fns)
inline void CaseAt(X86Context& c, uint8_t* base, uint32_t f) {
    for (const A2R16Fn& e : a2_r16_fns)
        if (e.a == f) return dt::Case(c, base, 0xE0000000u | f, e.orig, e.run);
}
}  // namespace a2_r16_t

DT_SUITE(a2_r16_pools) {
    using namespace dt;
    using namespace a2_r16_t;
    X86Context c;
    Keep world_ptr(0x0090A87C, 4), hooks(0x0090A888, 8);
    const uint32_t simple[] = {0x000B4040, 0x000B4060, 0x000B40A0, 0x000B4100, 0x000B4150, 0x000B41B0, 0x000B41D0,
                               0x000B41E0, 0x000B41F0, 0x000B4200, 0x000B4210, 0x000B4220, 0x000B4230, 0x000B4240,
                               0x000B4250, 0x000B4260, 0x000B4270, 0x000B4290, 0x000B42B0, 0x000B42D0, 0x000B42F0,
                               0x000B4310, 0x000B4330, 0x000B4350, 0x000B4370, 0x000B4390, 0x000B43B0, 0x000B43C0,
                               0x000B43D0, 0x000B43E0, 0x000B43F0, 0x000B4400, 0x000B4410, 0x000B4420, 0x000B4430,
                               0x000B4440, 0x000B44E0, 0x000B4810, 0x000B48F0, 0x000B4910, 0x000B4930, 0x000B4950,
                               0x000B4970, 0x000B4990, 0x000B49D0, 0x000B49F0, 0x000B4A10, 0x000B4A30, 0x000B4A50,
                               0x000B4A70, 0x000B4A90, 0x000B4AB0, 0x000B4B90, 0x000B4BF0, 0x000B4C10, 0x000B4CB0,
                               0x000B4FF0, 0x000B5330};
    for (int k = 0; k < 40; k++) {
        for (uint32_t f : simple) {
            Reset();
            g_force = false;
            g_end_after = 1 + Rand() % 38;
            const World wd = MakeWorld();
            for (uint32_t i = 0x10; i < 0x30; i += 4) W32(wd.w + i, Rand());
            // a world float, out pointers, a hooks pair, or bodies and constraints
            uint32_t a0 = Buf(8), a1 = Buf(4), a2 = Buf(4);
            if (f == 0x000B4040) a0 = Bits(RandF(-100, 100));
            if (f == 0x000B4810 || f == 0x000B4B90 || f == 0x000B5330) a0 = wd.bodies[Rand() % 6], a1 = wd.bodies[Rand() % 6];
            Frame(c, live, {a0, a1, a2});
            A2R16_CASE(c, base, f);
        }
    }
    for (int k = 0; k < 1500; k++) {
        Reset();
        g_force = false;
        g_end_after = 1 + Rand() % 38;
        const World wd = MakeWorld();
        const uint32_t pick = Rand() % 10;
        if (pick == 0) {
            // pool 10's free of an item in use
            const uint32_t p = wd.w + 0x264, n = R32(p + 0x10);
            if (!n) continue;
            Frame(c, live, {R32(R32(p + 4) + 4 * (Rand() % n))});
            c.ecx = p;
            DT_CASE(c, base, 000B5E20);
        } else if (pick == 1) {
            // pool D0's allocation (cdecl: pool, unused, a, b)
            Frame(c, live, {wd.w + 0x2A0, Rand(), wd.bodies[Rand() % 6], wd.bodies[Rand() % 6]});
            DT_CASE(c, base, 000B61F0);
        } else if (pick == 2) {
            Frame(c, live, {});
            c.ecx = Buf(0xF0);
            DT_CASE(c, base, 000B5740);
        } else if (pick == 3) {
            Frame(c, live, {Bits(RandF(-3, 3)), Bits(RandF(-3, 3))});
            c.ecx = Buf(0xB0);
            const uint32_t f = Pick({0x000B6390, 0x000B63C0, 0x000B63E0, 0x000B74D0});
            A2R16_CASE(c, base, f);
        } else {
            // ragdoll methods
            const uint32_t owner = Rand(), n = Rand() % 5, r = MakeRagdoll(n ? n : 1, pick != 4, owner);
            const uint32_t nb = R32(r + 0x2C), i = Rand() % nb;
            uint32_t a0 = i, a1 = Bits(RandF(0, 10));
            uint32_t f = Pick({0x000B3010, 0x000B30E0, 0x000B3460, 0x000B3D00, 0x000B3D30, 0x000B3D60, 0x000B3D90});
            if (pick == 4) {
                f = Pick({0x000B3170, 0x000B32C0, 0x000B32E0});
                if (f == 0x000B3170) a0 = Rand() % 3 == 0 ? 0xFFFFFFFFu : Rand() % nb, a1 = i;
            }
            if (f == 0x000B30E0) a0 = Rand() % 3 ? R32(R32(r + 0x28) + 4 * i) : Rand();
            if (f == 0x000B3460) a0 = owner;
            if (f == 0x000B3D60 || f == 0x000B3D90) a0 = Bits(RandF(0, 10));
            Frame(c, live, {a0, a1});
            c.ecx = r;
            A2R16_CASE(c, base, f);
        }
    }
}
