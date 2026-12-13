// made-up cases for a2 round 22 (renderer gamma ramp, model relocation and loading, anim channel blending, mission
// script presets):
// - a2_r22_ngl: every function of the round on hand-built inputs: a gamma setting equal to the cached one or not,
//   with black, mid and white points and a small ramp texture; model headers whose pointers sit delta below real
//   blocks (null at times); anims with a few tracks and channels whose sources answer through stand-in vtables, a
//   scratch pointer in [0x9025a8]; a loader with a stand-in vtable and the stand-ins' answers (allocation, read and
//   parse results); entities and preset numbers 0..5 for the presets, lookups answering 0 or a block.

DT_FN(000726C0) DT_FN(0007A860) DT_FN(0007A9D0) DT_FN(0007AD40) DT_FN(00140BD0) DT_FN(00140FC0) DT_FN(001413B0)

struct A2R22Fn {
    uint32_t a;
    void (*orig)(X86Context&, uint8_t*);
    void (*run)(X86Context&, uint8_t*);
};
static const A2R22Fn a2_r22_fns[] = {
    {0x000726C0, __imp__sub_000726C0, dt_run_000726C0},
    {0x0007A860, __imp__sub_0007A860, dt_run_0007A860},
    {0x0007A9D0, __imp__sub_0007A9D0, dt_run_0007A9D0},
    {0x0007AD40, __imp__sub_0007AD40, dt_run_0007AD40},
    {0x00140BD0, __imp__sub_00140BD0, dt_run_00140BD0},
    {0x00140FC0, __imp__sub_00140FC0, dt_run_00140FC0},
    {0x001413B0, __imp__sub_001413B0, dt_run_001413B0},
};

namespace a2_r22_t {
using namespace dt;
constexpr uint32_t kS0 = 0x00093950, kS4 = 0x001E7B0B, kS16 = 0x002D0DB0;  // stand-ins popping 0, 4, 0x10 bytes
inline uint32_t Blk() { return Buf(0x60); }
inline uint32_t Maybe() { return Rand() % 3 ? Blk() : 0u; }
inline uint32_t FBits(float f) {
    uint32_t u = 0;
    std::memcpy(&u, &f, 4);
    return u;
}
inline void CaseAt(X86Context& c, uint8_t* base, uint32_t f) {
    for (const A2R22Fn& e : a2_r22_fns)
        if (e.a == f) return dt::Case(c, base, 0xE0000000u | f, e.orig, e.run);
}
}  // namespace a2_r22_t

DT_SUITE(a2_r22_ngl) {
    using namespace dt;
    using namespace a2_r22_t;
    X86Context c;
    Keep k1(0x0090259C, 4), k2(0x008A30F8, 4), k3(0x00902E70, 4), k4(0x00902A88, 4), k5(0x009025A8, 4),
        k6(0x00902980, 0x40);
    const uint32_t all[] = {
    0x000726C0, 0x0007A860, 0x0007A9D0, 0x0007AD40, 0x00140BD0, 0x00140FC0, 0x001413B0
    };
    constexpr uint32_t kN = sizeof(all) / sizeof(all[0]);
    for (uint32_t k = 0; k < 2000; k++) {
        const uint32_t f = k < kN * 120 ? all[k % kN] : all[Rand() % kN];
        Reset();
        g_force = false;
        std::vector<uint32_t> a = {Blk(), Rand(), Rand(), Rand(), Rand(), Rand(), Rand()};
        uint32_t ecx = Buf(0x40);
        switch (f) {
        case 0x000726C0: {
            // the settings: +0x3b4 the gamma, +0x3c4 the black point, +0x3c8 the white point; the ramp texture:
            // +0x10 its width, +0x14 its height
            const uint32_t cfg = Buf(0x400), tex = Buf(0x20);
            const float g = Rand() % 6 ? RandF(0.3f, 3) : 0.f;
            WF(cfg + 0x3B4, g), WF(cfg + 0x3C4, Rand() % 6 ? RandF(0, 0.5f) : 0.f);
            WF(cfg + 0x3C8, Rand() % 6 ? RandF(0.3f, 1) : 0.f);
            W32(tex + 0x10, 1 + Rand() % 6), W32(tex + 0x14, 1 + Rand() % 6);
            W32(0x0090259C, cfg), W32(0x00902E70, tex);
            W32(0x008A30F8, Rand() % 4 ? FBits(RandF(0.3f, 3)) : FBits(g));
            break;
        }
        case 0x0007A860: {
            // the header: +0, +8 (the meshes), +0x10 pointers delta below real blocks (or null), +4 the mesh count;
            // a mesh: +4 its part count, +8 its parts (0x88 bytes each)
            const uint32_t delta = Rand() % 4 ? 4 * (Rand() % 0x400) : Rand(), hdr = Buf(0x20), n = Rand() % 4;
            const uint32_t meshes = Buf(12 * 4 + 4);
            for (uint32_t i = 0; i < n; i++) {
                const uint32_t m = Rand() % 3;
                W32(meshes + 12 * i + 4, m);
                W32(meshes + 12 * i + 8, m || Rand() % 2 ? Buf(0x88 * 3) - delta : 0u);
            }
            W32(hdr, Rand() % 3 ? Rand() : 0u), W32(hdr + 4, n), W32(hdr + 8, meshes - delta);
            W32(hdr + 0x10, Rand() % 3 ? Rand() : 0u);
            const uint32_t model = Buf(8), owner = Buf(0x150), reg = Buf(8), vt = Buf(0x10);
            W32(model + 4, hdr), W32(owner + 0x140, Rand() % 2 ? Blk() : 0u);
            W32(vt + 0xC, kS4), W32(reg, vt), W32(0x00902A88, reg);
            a = {owner, model, delta, Rand(), Rand(), Rand(), Rand()};
            break;
        }
        case 0x0007A9D0: {
            // the anim: +8 its track count, +0xc its tracks (8 bytes each); a channel: a weight and a source whose
            // vtable answers through stand-ins (+0 pops 0, +4 pops 0x10, +8 pops 4), +4 its anim
            const uint32_t anim = Buf(0x20), n = Rand() % 4, ch = Buf(8 * 4);
            W32(anim + 8, Rand() % 4), W32(anim + 0xC, Buf(8 * 4));
            for (uint32_t i = 0; i < n; i++) {
                const uint32_t o = Buf(8), vt = Buf(0x10);
                W32(vt, kS0), W32(vt + 4, kS16), W32(vt + 8, kS4);
                W32(o, vt), W32(o + 4, Rand() % 2 ? anim : Blk());
                W32(ch + 8 * i, Rand()), W32(ch + 8 * i + 4, o);
            }
            W32(0x009025A8, Buf(0x100) + Rand() % 16);
            a = {anim, n, ch, Rand(), Rand(), Rand(), Rand()};
            g_seq = {Rand() % 2 ? 0u : Rand()};
            for (int i = 0; i < 20; i++) g_seq.push_back(Rand());
            break;
        }
        case 0x0007AD40: {
            // the loader: +0 a vtable (+0xc pops 4); the formatted path at 0x902980; the stand-ins answer the
            // allocation, the read and the parse
            const uint32_t vt = Buf(0x10);
            W32(vt + 0xC, kS4), W32(ecx, vt);
            const uint32_t len = Rand() % 0x30;
            for (uint32_t i = 0; i < 0x40; i++) W8(0x00902980 + i, uint8_t(i < len ? 'a' + Rand() % 26 : 0));
            g_seq = {Rand(), Buf(0x160), Rand() % 3 ? Rand() : 0u, Rand() % 3 ? Rand() : 0u, Rand(), Rand()};
            break;
        }
        case 0x00140BD0: case 0x00140FC0: case 0x001413B0:
            a[1] = Rand() % 6;
            g_seq = {Maybe(), Blk(), Blk()};
            for (int i = 0; i < 5; i++) g_seq.push_back(Maybe()), g_seq.push_back(Blk());
            break;
        default: break;
        }
        Frame(c, live, {a[0], a[1], a[2], a[3], a[4], a[5], a[6]});
        c.ecx = ecx;
        CaseAt(c, base, f);
    }
}
