// made-up cases for a2 round 18 (effects and particle library helpers, physics shape stubs):
// - a2_r18_fx: every function of the round on hand-built globals: the allocator ([0x8bb760]) and other objects
//   whose vtables point at stand-ins, the pool set ([0x909f08]) with pools of strides 8 to 64 (free or full), the
//   system pool, the kill queue and its index; arguments per function: systems with emitter arrays and entry
//   lists, effects with stages (objects and element lists) and emitter entries, memory pools with slot chains,
//   action and element lists, word triples ending in -1, odd floats for the clamps.

DT_FN(00094180) DT_FN(00094840) DT_FN(00094870) DT_FN(000948C0) DT_FN(000948D0) DT_FN(000948F0) DT_FN(00094940)
DT_FN(00094A80) DT_FN(00095190) DT_FN(00095640) DT_FN(00095A00) DT_FN(00096440) DT_FN(00096480) DT_FN(00096570)
DT_FN(000965C0) DT_FN(000966A0) DT_FN(00096990) DT_FN(00096A30) DT_FN(00096A50) DT_FN(00096AA0) DT_FN(00096C00)
DT_FN(000970C0) DT_FN(00097CC0) DT_FN(00099240) DT_FN(00099330) DT_FN(00099540) DT_FN(00099550) DT_FN(000995B0)
DT_FN(000995C0) DT_FN(00099690) DT_FN(000996A0) DT_FN(00099990) DT_FN(000999A0) DT_FN(0009A280) DT_FN(0009B6C0)
DT_FN(0009B6D0) DT_FN(0009B7B0) DT_FN(0009B7F0) DT_FN(0009B970) DT_FN(0009B980) DT_FN(0009B9A0) DT_FN(0009B9B0)
DT_FN(0009BB30) DT_FN(0009BD90) DT_FN(0009BDF0) DT_FN(0009BE00) DT_FN(0009BE20) DT_FN(0009BE40) DT_FN(0009BE60)
DT_FN(0009BED0) DT_FN(0009BF10) DT_FN(0009C170) DT_FN(0009C190) DT_FN(0009C260) DT_FN(0009C290) DT_FN(0009C2B0)
DT_FN(0009C2C0) DT_FN(0009C2E0) DT_FN(0009C370) DT_FN(0009CA30) DT_FN(0009CC90) DT_FN(0009CEF0) DT_FN(0009E180)
DT_FN(0009E480) DT_FN(0009E630) DT_FN(0009E650) DT_FN(0009E7C0) DT_FN(0009E900) DT_FN(0009EA40) DT_FN(0009EB80)
DT_FN(0009ECC0) DT_FN(0009ECD0) DT_FN(0009EE90) DT_FN(0009EEA0) DT_FN(0009EEC0) DT_FN(0009F1C0) DT_FN(0009F240)
DT_FN(000A0880) DT_FN(000A08A0) DT_FN(000A08E0) DT_FN(000A0E20) DT_FN(000A4DE0) DT_FN(000A4E10) DT_FN(000A4E40)
DT_FN(000A4E70) DT_FN(000A4EA0) DT_FN(000A4EB0) DT_FN(000A4EC0) DT_FN(000A63A0) DT_FN(000A63B0) DT_FN(000A63C0)
DT_FN(000A63D0) DT_FN(000A63E0) DT_FN(000A63F0) DT_FN(000A6400) DT_FN(000A6410) DT_FN(000A6420) DT_FN(000A6430)
DT_FN(000A8380) DT_FN(000AAE80) DT_FN(000AC3A0) DT_FN(000ACBD0) DT_FN(000ACBF0) DT_FN(000ACC20) DT_FN(000ACC30)
DT_FN(000ACC40) DT_FN(000ACC50) DT_FN(000ACC60)

struct A2R18Fn {
    uint32_t a;
    void (*orig)(X86Context&, uint8_t*);
    void (*run)(X86Context&, uint8_t*);
};
static const A2R18Fn a2_r18_fns[] = {
    {0x00094180, __imp__sub_00094180, dt_run_00094180},
    {0x00094840, __imp__sub_00094840, dt_run_00094840},
    {0x00094870, __imp__sub_00094870, dt_run_00094870},
    {0x000948C0, __imp__sub_000948C0, dt_run_000948C0},
    {0x000948D0, __imp__sub_000948D0, dt_run_000948D0},
    {0x000948F0, __imp__sub_000948F0, dt_run_000948F0},
    {0x00094940, __imp__sub_00094940, dt_run_00094940},
    {0x00094A80, __imp__sub_00094A80, dt_run_00094A80},
    {0x00095190, __imp__sub_00095190, dt_run_00095190},
    {0x00095640, __imp__sub_00095640, dt_run_00095640},
    {0x00095A00, __imp__sub_00095A00, dt_run_00095A00},
    {0x00096440, __imp__sub_00096440, dt_run_00096440},
    {0x00096480, __imp__sub_00096480, dt_run_00096480},
    {0x00096570, __imp__sub_00096570, dt_run_00096570},
    {0x000965C0, __imp__sub_000965C0, dt_run_000965C0},
    {0x000966A0, __imp__sub_000966A0, dt_run_000966A0},
    {0x00096990, __imp__sub_00096990, dt_run_00096990},
    {0x00096A30, __imp__sub_00096A30, dt_run_00096A30},
    {0x00096A50, __imp__sub_00096A50, dt_run_00096A50},
    {0x00096AA0, __imp__sub_00096AA0, dt_run_00096AA0},
    {0x00096C00, __imp__sub_00096C00, dt_run_00096C00},
    {0x000970C0, __imp__sub_000970C0, dt_run_000970C0},
    {0x00097CC0, __imp__sub_00097CC0, dt_run_00097CC0},
    {0x00099240, __imp__sub_00099240, dt_run_00099240},
    {0x00099330, __imp__sub_00099330, dt_run_00099330},
    {0x00099540, __imp__sub_00099540, dt_run_00099540},
    {0x00099550, __imp__sub_00099550, dt_run_00099550},
    {0x000995B0, __imp__sub_000995B0, dt_run_000995B0},
    {0x000995C0, __imp__sub_000995C0, dt_run_000995C0},
    {0x00099690, __imp__sub_00099690, dt_run_00099690},
    {0x000996A0, __imp__sub_000996A0, dt_run_000996A0},
    {0x00099990, __imp__sub_00099990, dt_run_00099990},
    {0x000999A0, __imp__sub_000999A0, dt_run_000999A0},
    {0x0009A280, __imp__sub_0009A280, dt_run_0009A280},
    {0x0009B6C0, __imp__sub_0009B6C0, dt_run_0009B6C0},
    {0x0009B6D0, __imp__sub_0009B6D0, dt_run_0009B6D0},
    {0x0009B7B0, __imp__sub_0009B7B0, dt_run_0009B7B0},
    {0x0009B7F0, __imp__sub_0009B7F0, dt_run_0009B7F0},
    {0x0009B970, __imp__sub_0009B970, dt_run_0009B970},
    {0x0009B980, __imp__sub_0009B980, dt_run_0009B980},
    {0x0009B9A0, __imp__sub_0009B9A0, dt_run_0009B9A0},
    {0x0009B9B0, __imp__sub_0009B9B0, dt_run_0009B9B0},
    {0x0009BB30, __imp__sub_0009BB30, dt_run_0009BB30},
    {0x0009BD90, __imp__sub_0009BD90, dt_run_0009BD90},
    {0x0009BDF0, __imp__sub_0009BDF0, dt_run_0009BDF0},
    {0x0009BE00, __imp__sub_0009BE00, dt_run_0009BE00},
    {0x0009BE20, __imp__sub_0009BE20, dt_run_0009BE20},
    {0x0009BE40, __imp__sub_0009BE40, dt_run_0009BE40},
    {0x0009BE60, __imp__sub_0009BE60, dt_run_0009BE60},
    {0x0009BED0, __imp__sub_0009BED0, dt_run_0009BED0},
    {0x0009BF10, __imp__sub_0009BF10, dt_run_0009BF10},
    {0x0009C170, __imp__sub_0009C170, dt_run_0009C170},
    {0x0009C190, __imp__sub_0009C190, dt_run_0009C190},
    {0x0009C260, __imp__sub_0009C260, dt_run_0009C260},
    {0x0009C290, __imp__sub_0009C290, dt_run_0009C290},
    {0x0009C2B0, __imp__sub_0009C2B0, dt_run_0009C2B0},
    {0x0009C2C0, __imp__sub_0009C2C0, dt_run_0009C2C0},
    {0x0009C2E0, __imp__sub_0009C2E0, dt_run_0009C2E0},
    {0x0009C370, __imp__sub_0009C370, dt_run_0009C370},
    {0x0009CA30, __imp__sub_0009CA30, dt_run_0009CA30},
    {0x0009CC90, __imp__sub_0009CC90, dt_run_0009CC90},
    {0x0009CEF0, __imp__sub_0009CEF0, dt_run_0009CEF0},
    {0x0009E180, __imp__sub_0009E180, dt_run_0009E180},
    {0x0009E480, __imp__sub_0009E480, dt_run_0009E480},
    {0x0009E630, __imp__sub_0009E630, dt_run_0009E630},
    {0x0009E650, __imp__sub_0009E650, dt_run_0009E650},
    {0x0009E7C0, __imp__sub_0009E7C0, dt_run_0009E7C0},
    {0x0009E900, __imp__sub_0009E900, dt_run_0009E900},
    {0x0009EA40, __imp__sub_0009EA40, dt_run_0009EA40},
    {0x0009EB80, __imp__sub_0009EB80, dt_run_0009EB80},
    {0x0009ECC0, __imp__sub_0009ECC0, dt_run_0009ECC0},
    {0x0009ECD0, __imp__sub_0009ECD0, dt_run_0009ECD0},
    {0x0009EE90, __imp__sub_0009EE90, dt_run_0009EE90},
    {0x0009EEA0, __imp__sub_0009EEA0, dt_run_0009EEA0},
    {0x0009EEC0, __imp__sub_0009EEC0, dt_run_0009EEC0},
    {0x0009F1C0, __imp__sub_0009F1C0, dt_run_0009F1C0},
    {0x0009F240, __imp__sub_0009F240, dt_run_0009F240},
    {0x000A0880, __imp__sub_000A0880, dt_run_000A0880},
    {0x000A08A0, __imp__sub_000A08A0, dt_run_000A08A0},
    {0x000A08E0, __imp__sub_000A08E0, dt_run_000A08E0},
    {0x000A0E20, __imp__sub_000A0E20, dt_run_000A0E20},
    {0x000A4DE0, __imp__sub_000A4DE0, dt_run_000A4DE0},
    {0x000A4E10, __imp__sub_000A4E10, dt_run_000A4E10},
    {0x000A4E40, __imp__sub_000A4E40, dt_run_000A4E40},
    {0x000A4E70, __imp__sub_000A4E70, dt_run_000A4E70},
    {0x000A4EA0, __imp__sub_000A4EA0, dt_run_000A4EA0},
    {0x000A4EB0, __imp__sub_000A4EB0, dt_run_000A4EB0},
    {0x000A4EC0, __imp__sub_000A4EC0, dt_run_000A4EC0},
    {0x000A63A0, __imp__sub_000A63A0, dt_run_000A63A0},
    {0x000A63B0, __imp__sub_000A63B0, dt_run_000A63B0},
    {0x000A63C0, __imp__sub_000A63C0, dt_run_000A63C0},
    {0x000A63D0, __imp__sub_000A63D0, dt_run_000A63D0},
    {0x000A63E0, __imp__sub_000A63E0, dt_run_000A63E0},
    {0x000A63F0, __imp__sub_000A63F0, dt_run_000A63F0},
    {0x000A6400, __imp__sub_000A6400, dt_run_000A6400},
    {0x000A6410, __imp__sub_000A6410, dt_run_000A6410},
    {0x000A6420, __imp__sub_000A6420, dt_run_000A6420},
    {0x000A6430, __imp__sub_000A6430, dt_run_000A6430},
    {0x000A8380, __imp__sub_000A8380, dt_run_000A8380},
    {0x000AAE80, __imp__sub_000AAE80, dt_run_000AAE80},
    {0x000AC3A0, __imp__sub_000AC3A0, dt_run_000AC3A0},
    {0x000ACBD0, __imp__sub_000ACBD0, dt_run_000ACBD0},
    {0x000ACBF0, __imp__sub_000ACBF0, dt_run_000ACBF0},
    {0x000ACC20, __imp__sub_000ACC20, dt_run_000ACC20},
    {0x000ACC30, __imp__sub_000ACC30, dt_run_000ACC30},
    {0x000ACC40, __imp__sub_000ACC40, dt_run_000ACC40},
    {0x000ACC50, __imp__sub_000ACC50, dt_run_000ACC50},
    {0x000ACC60, __imp__sub_000ACC60, dt_run_000ACC60},
};

namespace a2_r18_t {
using namespace dt;
constexpr uint32_t kS4 = 0x001E7B0B, kS8 = 0x0045C2E0;  // stand-ins popping 4 and 8 bytes
// an object whose vtable's slots are stand-ins: +4 popping 8 (the allocator's alloc), the others 4
inline uint32_t FakeObj() {
    const uint32_t o = Buf(0x10), vt = Buf(0x40);
    W32(o, vt);
    for (uint32_t i = 0; i < 0x40; i += 4) W32(vt + i, kS4);
    W32(vt + 4, kS8);
    return o;
}
inline uint32_t MaybeBlock(uint32_t n) { return Rand() % 3 ? Buf(n) : 0u; }
// a pool set: +0 the pools, +4 the capacity and +6 the count (words); each pool +0/+4 (equal when full), stride +0x14
inline uint32_t PoolSet() {
    const uint32_t s = Buf(0x20), n = Rand() % 5, arr = Buf(4 * n + 4);
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t p = Buf(0x30), v = Rand();
        W32(p, v), W32(p + 4, Rand() % 2 ? v : Rand()), W32(p + 0x14, Pick({8, 16, 24, 32, 64}));
        W32(arr + 4 * i, p);
    }
    W32(s, arr), W16(s + 4, uint16_t(n)), W16(s + 6, uint16_t(n));
    return s;
}
// an effect: n stages (0x3c bytes at +0x50, count +0x56) with objects and element lists, m emitters (+0x58, +0x5e)
inline uint32_t Effect(uint32_t n, uint32_t m) {
    const uint32_t e = Buf(0x80), st = Buf(0x3C * n + 4);
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t s = st + 0x3C * i;
        W32(s, Rand() % 64), W32(s + 0x1C, Rand() % 4);
        W32(s + 0x10, Rand() % 3 ? FakeObj() : 0u), W32(s + 0x14, MaybeBlock(0x10));
    }
    W32(e + 0x50, st), W16(e + 0x56, uint16_t(n));
    W32(e + 0x58, Buf(0x2C * m + 4)), W16(e + 0x5E, uint16_t(m));
    return e;
}
// n pointers, some null, some objects
inline uint32_t ObjArray(uint32_t n) {
    const uint32_t a = Buf(4 * n + 4);
    for (uint32_t i = 0; i < n; i++) W32(a + 4 * i, Rand() % 4 ? FakeObj() : 0u);
    return a;
}
inline void CaseAt(X86Context& c, uint8_t* base, uint32_t f) {
    for (const A2R18Fn& e : a2_r18_fns)
        if (e.a == f) return dt::Case(c, base, 0xE0000000u | f, e.orig, e.run);
}
}  // namespace a2_r18_t

DT_SUITE(a2_r18_fx) {
    using namespace dt;
    using namespace a2_r18_t;
    X86Context c;
    Keep k1(0x008BB760, 8), k2(0x00909908, 4), k3(0x00909944, 4), k4(0x00909994, 4), k5(0x00909B8C, 4);
    Keep k6(0x00909948, 4), k7(0x00909ED4, 4), k8(0x00909BA0, 0x320), k9(0x00909F04, 8), k10(0x00909F60, 4);
    Keep k11(0x0090993C, 4);
    const uint32_t all[] = {
    0x00094180, 0x00094840, 0x00094870, 0x000948C0, 0x000948D0, 0x000948F0, 0x00094940, 0x00094A80,
    0x00095190, 0x00095640, 0x00095A00, 0x00096440, 0x00096480, 0x00096570, 0x000965C0, 0x000966A0,
    0x00096990, 0x00096A30, 0x00096A50, 0x00096AA0, 0x00096C00, 0x000970C0, 0x00097CC0, 0x00099240,
    0x00099330, 0x00099540, 0x00099550, 0x000995B0, 0x000995C0, 0x00099690, 0x000996A0, 0x00099990,
    0x000999A0, 0x0009A280, 0x0009B6C0, 0x0009B6D0, 0x0009B7B0, 0x0009B7F0, 0x0009B970, 0x0009B980,
    0x0009B9A0, 0x0009B9B0, 0x0009BB30, 0x0009BD90, 0x0009BDF0, 0x0009BE00, 0x0009BE20, 0x0009BE40,
    0x0009BE60, 0x0009BED0, 0x0009BF10, 0x0009C170, 0x0009C190, 0x0009C260, 0x0009C290, 0x0009C2B0,
    0x0009C2C0, 0x0009C2E0, 0x0009C370, 0x0009CA30, 0x0009CC90, 0x0009CEF0, 0x0009E180, 0x0009E480,
    0x0009E630, 0x0009E650, 0x0009E7C0, 0x0009E900, 0x0009EA40, 0x0009EB80, 0x0009ECC0, 0x0009ECD0,
    0x0009EE90, 0x0009EEA0, 0x0009EEC0, 0x0009F1C0, 0x0009F240, 0x000A0880, 0x000A08A0, 0x000A08E0,
    0x000A0E20, 0x000A4DE0, 0x000A4E10, 0x000A4E40, 0x000A4E70, 0x000A4EA0, 0x000A4EB0, 0x000A4EC0,
    0x000A63A0, 0x000A63B0, 0x000A63C0, 0x000A63D0, 0x000A63E0, 0x000A63F0, 0x000A6400, 0x000A6410,
    0x000A6420, 0x000A6430, 0x000A8380, 0x000AAE80, 0x000AC3A0, 0x000ACBD0, 0x000ACBF0, 0x000ACC20,
    0x000ACC30, 0x000ACC40, 0x000ACC50, 0x000ACC60
    };
    constexpr uint32_t kN = sizeof(all) / sizeof(all[0]);
    for (uint32_t k = 0; k < 5000; k++) {
        const uint32_t f = k < kN * 20 ? all[k % kN] : all[Rand() % kN];
        Reset();
        g_force = false;
        W32(0x008BB760, FakeObj()), W32(0x008BB764, Rand());
        W32(0x00909908, MaybeBlock(0x20)), W32(0x00909944, Rand());
        W32(0x00909994, MaybeBlock(0x20)), W32(0x00909B8C, Rand()), W32(0x00909948, Rand());
        W32(0x00909ED4, Rand() % 201), W32(0x00909F08, PoolSet()), W32(0x00909F04, Rand() % 3 ? FakeObj() : 0u);
        W32(0x00909F60, MaybeBlock(0x20)), W32(0x0090993C, Rand());
        for (int i = 0; i < 8; i++) g_seq.push_back(MaybeBlock(0x200));
        std::vector<uint32_t> a = {Rand(), Rand(), Rand(), Rand(), Rand(), Rand()};
        uint32_t ecx = Buf(0x200);
        float x0 = OddFloat(), x1 = OddFloat();
        switch (f) {
        case 0x00094840: W32(ecx, Rand() % 3 ? 0u : Rand()), W32(ecx + 0x1E4, Rand() % 3 ? Rand() % 0x78 : 0x78u); break;
        case 0x000948D0: {
            const uint32_t e = MaybeBlock(0xD0);
            if (e) W32(e + 0xC0, Rand() % 2 ? 0u : Rand());
            W32(ecx + 0x48, e);
            break;
        }
        case 0x000948F0: case 0x00094A80: {
            const uint32_t n = Rand() % 6, arr = Buf(4 * n + 4);
            for (uint32_t i = 0; i < n; i++) W32(arr + 4 * i, MaybeBlock(0xD0));
            W32(ecx + 0x54, arr), W16(ecx + 0x5A, uint16_t(n));
            break;
        }
        case 0x00094940: W32(ecx + 0x5C, Buf(12 * 8)), a[0] = Rand() % 8; break;
        case 0x00095190: a[0] = Rand() % 2 ? 0u : Rand(); break;
        case 0x00095A00: a[0] = Rand() % 9, a[1] = Buf(0x40); break;
        case 0x00096440: case 0x00096480: case 0x00096570:
            W32(ecx + 0x50, Buf(0x3C * 4)), a[0] = Rand() % 4, a[1] = Rand() % 2 ? 0u : Rand();
            break;
        case 0x000965C0: case 0x000966A0: ecx = Effect(Rand() % 5, Rand() % 4); break;
        case 0x00096990: case 0x00096A30: case 0x00096A50: case 0x00096AA0: {
            const uint32_t n = 1 + Rand() % 4;
            ecx = Effect(n, Rand() % 4), a[0] = Rand() % n, a[1] = MaybeBlock(0x10);
            break;
        }
        case 0x00096C00: {
            const uint32_t m = Rand() % 5;
            ecx = Effect(1, m), a[0] = Rand() % (m + 1);
            break;
        }
        case 0x0009B7B0:
            W32(ecx + 0x18, Rand() % 4 ? 0x100000u + Rand() % 0x1000 : 0u), W32(ecx, Rand() % 16), W32(ecx + 0x14, Rand() % 0x80);
            a[0] = 0x100000u + Rand() % 0x2000 - 0x200;
            break;
        case 0x0009B7F0: {
            // a chain of free slot indices through the table's words +2, ending in -1
            const uint32_t n = Rand() % 8, tb = Buf(8 * 8);
            uint32_t perm[8] = {0, 1, 2, 3, 4, 5, 6, 7};
            for (uint32_t i = 8; i > 1; i--) std::swap(perm[i - 1], perm[Rand() % i]);
            for (uint32_t i = 0; i < n; i++) W16(tb + 8 * perm[i] + 2, uint16_t(i + 1 < n ? perm[i + 1] : 0xFFFFu));
            W32(ecx + 0x1C, tb), W16(ecx + 0x20, uint16_t(n ? perm[0] : 0xFFFFu));
            break;
        }
        case 0x0009B980: case 0x0009BE40: a[0] = MaybeBlock(0x10); break;
        case 0x0009BB30: ecx = PoolSet(); [[fallthrough]];
        case 0x0009BE00: case 0x0009BE60: a[0] = Pick({0, 8, 16, 20, 24, 32, 64, 100}); break;
        case 0x0009BD90: {
            const uint32_t n = kernel::R16(R32(0x00909F08) + 6);
            a = {Rand() % 3 ? Rand() % (n + 1) : Rand(), Buf(4), Buf(4), Buf(4), Buf(4), Rand()};
            break;
        }
        case 0x0009BF10: a[1] = Rand() % 16; break;
        case 0x0009A280: case 0x0009C260: case 0x0009EEA0: case 0x000ACBD0: a[0] = Rand() % 4; break;
        case 0x0009C290: a[0] = Rand() % 2 ? 0u : Rand(); break;
        case 0x0009C2C0: a[1] = Rand() % 2 ? 0u : Rand(); break;
        case 0x0009C2E0: a[0] = Buf(0x20), W32(a[0], MaybeBlock(0x10)); break;
        case 0x0009C370: {
            const uint32_t n = Rand() % 5;
            W16(ecx + 0xA, uint16_t(Rand() % 5)), W16(ecx + 0x12, uint16_t(n)), W32(ecx + 0xC, ObjArray(n));
            break;
        }
        case 0x0009CA30: {
            const uint32_t n = Rand() % 5;
            W32(ecx, ObjArray(n)), W16(ecx + 6, uint16_t(n));
            break;
        }
        case 0x0009E630: case 0x000A4DE0: case 0x000A4E10: case 0x000A4E40: case 0x000A4E70: a[0] = Buf(0x10); break;
        case 0x000ACBF0: a[0] = Buf(0x10); break;
        case 0x000A0880: a[0] = Bits(OddFloat()); break;
        case 0x000A0E20: {
            // word triples of small values and some -1, the last one holding -1
            const uint32_t n = 1 + Rand() % 5, p = Buf(12 * n);
            for (uint32_t i = 0; i < 3 * n; i++) W32(p + 4 * i, Rand() % 6 ? Rand() % 8 : 0xFFFFFFFFu);
            W32(p + 12 * (n - 1) + 4 * (Rand() % 3), 0xFFFFFFFFu);
            a[0] = p;
            break;
        }
        default: break;
        }
        Frame(c, live, {a[0], a[1], a[2], a[3], a[4], a[5]});
        c.ecx = ecx;
        c.xmm[0].f[0] = x0, c.xmm[1].f[0] = x1;
        CaseAt(c, base, f);
    }
}
