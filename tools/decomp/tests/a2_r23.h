// made-up cases for a2 round 23 (anim codec stream skipping and float4 channel merging, mission script waits,
// noclip anims and planes shot down):
// - a2_r23_scr: every function of the round on hand-built inputs: codec contexts with a channel mask, a channel
//   group (first channel, count), two stream counters and a cursor over short length-prefixed strings or float4
//   data, channel offsets (negative at times) into a destination and a defaults block; entities for the script
//   helpers with the stand-in answers in call order (lookups 0 or a block, then a block where the code writes
//   through the answer; int-field answers 0, 1, 4 or 5); the script interface's slots made up; the waiting loop
//   ended after a few stand-in calls (dt::g_end_after).

DT_FN(0007E7F0) DT_FN(0007FEF0) DT_FN(001315A0) DT_FN(001AF0A0) DT_FN(001AF480) DT_FN(001AF860) DT_FN(001B12C0)
DT_FN(00143020) DT_FN(00143460)

struct A2R23Fn {
    uint32_t a;
    void (*orig)(X86Context&, uint8_t*);
    void (*run)(X86Context&, uint8_t*);
};
static const A2R23Fn a2_r23_fns[] = {
    {0x0007E7F0, __imp__sub_0007E7F0, dt_run_0007E7F0},
    {0x0007FEF0, __imp__sub_0007FEF0, dt_run_0007FEF0},
    {0x001315A0, __imp__sub_001315A0, dt_run_001315A0},
    {0x001AF0A0, __imp__sub_001AF0A0, dt_run_001AF0A0},
    {0x001AF480, __imp__sub_001AF480, dt_run_001AF480},
    {0x001AF860, __imp__sub_001AF860, dt_run_001AF860},
    {0x001B12C0, __imp__sub_001B12C0, dt_run_001B12C0},
    {0x00143020, __imp__sub_00143020, dt_run_00143020},
    {0x00143460, __imp__sub_00143460, dt_run_00143460},
};

namespace a2_r23_t {
using namespace dt;
constexpr uint32_t kS0 = 0x00093950;  // a stand-in popping 0 bytes
inline uint32_t Blk() { return Buf(0x60); }
inline uint32_t Maybe() { return Rand() % 3 ? Blk() : 0u; }
// a block whose first word is v
inline uint32_t Val(uint32_t v) {
    const uint32_t b = Blk();
    W32(b, v);
    return b;
}
// a key-table lookup in call order: the table (0 at times: the default table), the field (0 at times), and when
// that is 0 the added field
inline void Lookup() {
    g_seq.push_back(Maybe());
    const uint32_t f = Maybe();
    g_seq.push_back(f);
    if (!f) g_seq.push_back(Blk());
}
inline void Blks(int n) {
    for (int i = 0; i < n; i++) g_seq.push_back(Blk());
}
// a codec context: +0 a word whose +0x54 is the channel mask, +4 the group (+0x24 the first channel, +0x28 the
// count), +8 and +0xc two stream counters (unaligned at times)
inline uint32_t Context(uint32_t& first, uint32_t& n) {
    const uint32_t ctx = Buf(0x20), head = Buf(0x60), mask = Buf(8), grp = Buf(0x30), sa = Buf(4), sb = Buf(4);
    first = Rand() % 5, n = Pick({0, 1, 2, 3, 4, 5, 6, 0xFFFFFFFFu});
    W32(head + 0x54, mask), W32(grp + 0x24, first), W32(grp + 0x28, n);
    W32(sa, Rand() % 64), W32(sb, Rand() % 64);
    W32(ctx, head), W32(ctx + 4, grp), W32(ctx + 8, sa), W32(ctx + 0xC, sb);
    return ctx;
}
inline void CaseAt(X86Context& c, uint8_t* base, uint32_t f) {
    for (const A2R23Fn& e : a2_r23_fns)
        if (e.a == f) return dt::Case(c, base, 0xE0000000u | f, e.orig, e.run);
}
}  // namespace a2_r23_t

DT_SUITE(a2_r23_scr) {
    using namespace dt;
    using namespace a2_r23_t;
    X86Context c;
    Keep k1(0x00922188, 4), k2(0x00922738, 4), k3(0x009225E4, 4), k4(0x009225C8, 4), k5(0x009221DC, 4),
        k6(0x00922928, 4), k7(0x0092216C, 4), k8(0x00922B20, 4), k9(0x00922444, 4), k10(0x009222F0, 4),
        k11(0x009224F4, 4), k12(0x00922548, 4);
    const uint32_t all[] = {0x0007E7F0, 0x0007FEF0, 0x001315A0, 0x001AF0A0, 0x001AF480,
                            0x001AF860, 0x001B12C0, 0x00143020, 0x00143460};
    constexpr uint32_t kN = sizeof(all) / sizeof(all[0]);
    for (uint32_t k = 0; k < 3000; k++) {
        const uint32_t f = k < kN * 60 ? all[k % kN] : all[Rand() % kN];
        Reset();
        g_force = false;
        for (uint32_t s : {0x00922188u, 0x00922738u, 0x009225E4u, 0x009225C8u, 0x009221DCu, 0x00922928u, 0x0092216Cu,
                           0x00922B20u, 0x00922444u, 0x009222F0u, 0x009224F4u, 0x00922548u})
            W32(s, kS0);
        std::vector<uint32_t> a = {Blk(), Rand(), Rand(), Rand(), Rand(), Rand(), Rand()};
        switch (f) {
        case 0x0007E7F0: {
            // the cursor over length-prefixed strings of 0..7 bytes
            uint32_t first = 0, n = 0;
            const uint32_t ctx = Context(first, n), cnt = Buf(4), cur = Buf(4), data = Buf(0x100);
            for (uint32_t i = 0; i < 0x100; i++) W8(data + i, uint8_t(Rand() % 8));
            W32(cur, data);
            a = {ctx, cnt, cur, Rand(), Rand(), Rand(), Rand()};
            break;
        }
        case 0x0007FEF0: {
            uint32_t first = 0, n = 0;
            const uint32_t ctx = Context(first, n), cur = Buf(4), data = Buf(0x80), dst = Buf(0x80),
                           defs = Buf(0x80), offs = Buf(0x30);
            W32(cur, data + Rand() % 4);
            for (uint32_t i = 0; i < 12; i++) W32(offs + 4 * i, Pick({0xFFFFFFFFu, 0x80000000u, 0, 0x10, 0x20, 0x30, 0x40}));
            a = {ctx, dst, cur, defs, offs, Rand(), Rand()};
            break;
        }
        case 0x001315A0:
            Blks(8);
            g_end_after = 1 + Rand() % 6;
            break;
        case 0x001AF0A0: case 0x001AF480: case 0x001AF860: case 0x001B12C0:
            Lookup(), Blks(1), Lookup(), Lookup(), Lookup(), Lookup();
            Blks(14);
            for (int i = 0; i < 5; i++) Lookup();
            Blks(2);
            break;
        case 0x00143020: case 0x00143460:
            for (int i = 0; i < 5; i++) g_seq.push_back(Maybe()), Blks(2);
            Blks(5), g_seq.push_back(Maybe()), Blks(5), Lookup(), Blks(2), Lookup(), Blks(2);
            g_seq.push_back(Maybe()), Blks(1);
            g_seq.push_back(Val(Pick({0, 1, 0x100})));
            g_seq.push_back(Val(Pick({4, 5, 7})));
            g_seq.push_back(Val(Pick({4, 5, 7})));
            Blks(6);
            break;
        default: break;
        }
        Frame(c, live, {a[0], a[1], a[2], a[3], a[4], a[5], a[6]});
        c.ecx = Blk();
        CaseAt(c, base, f);
    }
}
