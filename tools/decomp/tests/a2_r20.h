// made-up cases for a2 round 20 (NAL codec channel decoders, anim list iterators, fx instance setup, physics
// island lists):
// - a2_r20_nal: every function of the round on hand-built inputs: codec contexts whose streams and cursors point
//   into data of small words, channel masks and counts (negative at times), per-channel slots (blocks or
//   negative), source arrays and output cells (null when at most one channel writes); lists whose allocation
//   answers a block or 0; an fx def with its segment, track and entry tables; island lists and chains.

DT_FN(0007C3E0) DT_FN(0007C4A0) DT_FN(0007C700) DT_FN(0007C810) DT_FN(0007C970) DT_FN(0007D020) DT_FN(0007D290)
DT_FN(0007D330) DT_FN(0007D500) DT_FN(0007F250) DT_FN(0007F5E0) DT_FN(0007F6A0) DT_FN(0007F7E0) DT_FN(00080D00)
DT_FN(000818E0) DT_FN(00082850) DT_FN(00082310) DT_FN(000829F0) DT_FN(00082A90) DT_FN(00082B60) DT_FN(00082CC0)
DT_FN(00082DC0) DT_FN(00083F00) DT_FN(00083F40) DT_FN(00084030) DT_FN(00084070) DT_FN(00084150) DT_FN(00084190)
DT_FN(00095360) DT_FN(000BC3B0) DT_FN(000BC440) DT_FN(000BC4D0)

struct A2R20Fn {
    uint32_t a;
    void (*orig)(X86Context&, uint8_t*);
    void (*run)(X86Context&, uint8_t*);
};
static const A2R20Fn a2_r20_fns[] = {
    {0x0007C3E0, __imp__sub_0007C3E0, dt_run_0007C3E0},
    {0x0007C4A0, __imp__sub_0007C4A0, dt_run_0007C4A0},
    {0x0007C700, __imp__sub_0007C700, dt_run_0007C700},
    {0x0007C810, __imp__sub_0007C810, dt_run_0007C810},
    {0x0007C970, __imp__sub_0007C970, dt_run_0007C970},
    {0x0007D020, __imp__sub_0007D020, dt_run_0007D020},
    {0x0007D290, __imp__sub_0007D290, dt_run_0007D290},
    {0x0007D330, __imp__sub_0007D330, dt_run_0007D330},
    {0x0007D500, __imp__sub_0007D500, dt_run_0007D500},
    {0x0007F250, __imp__sub_0007F250, dt_run_0007F250},
    {0x0007F5E0, __imp__sub_0007F5E0, dt_run_0007F5E0},
    {0x0007F6A0, __imp__sub_0007F6A0, dt_run_0007F6A0},
    {0x0007F7E0, __imp__sub_0007F7E0, dt_run_0007F7E0},
    {0x00080D00, __imp__sub_00080D00, dt_run_00080D00},
    {0x000818E0, __imp__sub_000818E0, dt_run_000818E0},
    {0x00082850, __imp__sub_00082850, dt_run_00082850},
    {0x00082310, __imp__sub_00082310, dt_run_00082310},
    {0x000829F0, __imp__sub_000829F0, dt_run_000829F0},
    {0x00082A90, __imp__sub_00082A90, dt_run_00082A90},
    {0x00082B60, __imp__sub_00082B60, dt_run_00082B60},
    {0x00082CC0, __imp__sub_00082CC0, dt_run_00082CC0},
    {0x00082DC0, __imp__sub_00082DC0, dt_run_00082DC0},
    {0x00083F00, __imp__sub_00083F00, dt_run_00083F00},
    {0x00083F40, __imp__sub_00083F40, dt_run_00083F40},
    {0x00084030, __imp__sub_00084030, dt_run_00084030},
    {0x00084070, __imp__sub_00084070, dt_run_00084070},
    {0x00084150, __imp__sub_00084150, dt_run_00084150},
    {0x00084190, __imp__sub_00084190, dt_run_00084190},
    {0x00095360, __imp__sub_00095360, dt_run_00095360},
    {0x000BC3B0, __imp__sub_000BC3B0, dt_run_000BC3B0},
    {0x000BC440, __imp__sub_000BC440, dt_run_000BC440},
    {0x000BC4D0, __imp__sub_000BC4D0, dt_run_000BC4D0},
};

namespace a2_r20_t {
using namespace dt;
// the data streams: words of 0..15, so lengths, string sizes and floats stay small
inline uint32_t Data() {
    const uint32_t d = Buf(0x1000);
    for (uint32_t i = 0; i < 0x1000; i += 4) W32(d + i, Rand() % 16);
    return d;
}
// a cell holding a cursor somewhere in the data (unaligned at times)
inline uint32_t Cell(uint32_t d) {
    const uint32_t c = Buf(4);
    W32(c, d + Rand() % 0x40);
    return c;
}
inline uint32_t Count() { return Rand() % 6 ? Rand() % 6 : 0u - Rand() % 3; }
// a codec context: +0 the owner (channel mask at +0x54), +4 the group (first channel +0x24, count +0x28),
// +8 stream A, +0xc stream B
inline uint32_t Context(uint32_t d, uint32_t& count) {
    const uint32_t cx = Buf(0x10), owner = Buf(0x60), g = Buf(0x30);
    count = Count();
    W32(owner + 0x54, Buf(0x10)), W32(g + 0x24, Rand() % 40), W32(g + 0x28, count);
    W32(cx, owner), W32(cx + 4, g), W32(cx + 8, Cell(d)), W32(cx + 0xC, Cell(d));
    return cx;
}
// per-channel slots: a block, or a negative value (no slot) unless every slot must be a block
inline uint32_t Slots(bool all) {
    const uint32_t s = Buf(4 * 48);
    for (uint32_t i = 0; i < 48; i++) W32(s + 4 * i, all || Rand() % 3 ? Buf(0x80) : 0u - 1 - Rand() % 4);
    return s;
}
// a cell holding an array of eight cursors into the data
inline uint32_t Sources(uint32_t d) {
    const uint32_t a = Buf(0x20), c = Buf(4);
    for (uint32_t i = 0; i < 8; i++) W32(a + 4 * i, d + Rand() % 0x200);
    W32(c, a + Rand() % 4);
    return c;
}
// a cell holding an output pointer (0 at times when at most one channel can write)
inline uint32_t Out(bool may_null) {
    const uint32_t c = Buf(4);
    W32(c, may_null && Rand() % 3 == 0 ? 0u : Buf(0x400) + Rand() % 4);
    return c;
}
inline uint32_t Small() { return Rand() % 6 ? Rand() % 5 : 0u - Rand() % 2; }
// a list of 0..3 nodes chained through +8
inline uint32_t Chain() {
    uint32_t head = 0;
    for (uint32_t i = Rand() % 4; i > 0; i--) {
        const uint32_t n = Buf(0x10);
        W32(n + 8, head), head = n;
    }
    return head;
}
inline void CaseAt(X86Context& c, uint8_t* base, uint32_t f) {
    for (const A2R20Fn& e : a2_r20_fns)
        if (e.a == f) return dt::Case(c, base, 0xE0000000u | f, e.orig, e.run);
}
}  // namespace a2_r20_t

DT_SUITE(a2_r20_nal) {
    using namespace dt;
    using namespace a2_r20_t;
    X86Context c;
    const uint32_t all[] = {
    0x0007C3E0, 0x0007C4A0, 0x0007C700, 0x0007C810, 0x0007C970, 0x0007D020, 0x0007D290, 0x0007D330,
    0x0007D500, 0x0007F250, 0x0007F5E0, 0x0007F6A0, 0x0007F7E0, 0x00080D00, 0x000818E0, 0x00082850,
    0x00082310, 0x000829F0, 0x00082A90, 0x00082B60, 0x00082CC0, 0x00082DC0, 0x00083F00, 0x00083F40,
    0x00084030, 0x00084070, 0x00084150, 0x00084190, 0x00095360, 0x000BC3B0, 0x000BC440, 0x000BC4D0
    };
    constexpr uint32_t kN = sizeof(all) / sizeof(all[0]);
    for (uint32_t k = 0; k < 4000; k++) {
        const uint32_t f = k < kN * 30 ? all[k % kN] : all[Rand() % kN];
        Reset();
        g_force = false;
        for (int i = 0; i < 6; i++) g_seq.push_back(Rand() % 3 ? Buf(0x20) : 0u);
        std::vector<uint32_t> a = {Rand(), Rand(), Rand(), Rand(), Rand(), Rand(), Rand()};
        uint32_t ecx = Buf(0x100);
        const uint32_t d = Data();
        uint32_t n = 0;
        const uint32_t cx = Context(d, n);
        const bool one = int32_t(n) <= 1;
        switch (f) {
        case 0x0007C3E0: case 0x0007C810: case 0x0007D500: case 0x0007F7E0: case 0x00082CC0:
            a = {cx, Rand() % 0x40, Cell(d), Rand() % 0x40, Slots(false), Rand(), Rand()};
            break;
        case 0x0007C4A0: a = {cx, Rand() % 0x40, Rand(), Slots(false), Rand(), Rand(), Rand()}; break;
        case 0x0007C700: a = {cx, Cell(d), Cell(d), Rand(), Rand(), Rand(), Rand()}; break;
        case 0x0007C970: a = {cx, Out(one), Cell(d), Rand(), Rand(), Rand(), Rand()}; break;
        case 0x0007D020: case 0x0007F250: a = {cx, Cell(d), Cell(d), Rand(), Rand(), Rand(), Rand()}; break;
        case 0x0007D290: case 0x00082310: case 0x000829F0:
            a = {cx, Out(one), Cell(d), Rand() % 0x40, Rand(), Rand(), Rand()};
            break;
        case 0x0007D330: case 0x0007F5E0: case 0x00082A90:
            a = {cx, Out(false), Sources(d), Rand(), Rand(), Small(), 4 * (Rand() % 16)};
            break;
        case 0x0007F6A0: case 0x00082B60: a = {cx, Out(false), Cell(d), Small(), 4 * (Rand() % 16), Rand(), Rand()}; break;
        case 0x00080D00: a = {cx, Cell(d), Rand(), Rand(), Rand(), Rand(), Rand()}; break;
        case 0x000818E0: case 0x00082850: a[0] = cx; break;
        case 0x00082DC0: a = {cx, Rand(), Rand() % 0x40, Rand() % 3 ? 0u : Rand(), Slots(true), Rand(), Rand()}; break;
        case 0x00083F00: case 0x00084030: case 0x00084150: {
            // a list: +0xc its first node (+4 the value) or 0; the allocation answers a block or 0
            const uint32_t node = Rand() % 3 ? Buf(8) : 0u;
            W32(ecx + 0xC, node);
            g_seq[0] = Rand() % 4 ? Buf(0x10) : 0u;
            break;
        }
        case 0x00083F40: case 0x00084070: case 0x00084190: a[0] = Rand() % 4; break;
        case 0x00095360: {
            // a def: +0x50 segments (0x3c each, +0x14 a cell of tracks whose +4 is a float array), +0x56 the
            // element count, +0x58 entries (0x2c each: +0x20 segment, +0x24 track, +0x28 key), +0x5e their count,
            // +0xac.. live counts and peak
            const uint32_t def = Buf(0xC0), m = Rand() % 4, ents = Buf(0x2C * 4), segs = Buf(0x3C * 2);
            for (uint32_t i = 0; i < 2; i++) {
                const uint32_t cell = Buf(4), tracks = Buf(8);
                for (uint32_t j = 0; j < 2; j++) {
                    const uint32_t t = Buf(8), fl = Buf(0x10);
                    for (uint32_t q = 0; q < 4; q++) WF(fl + 4 * q, RandF(-5, 5));
                    W32(t + 4, fl), W32(tracks + 4 * j, t);
                }
                W32(cell, tracks), W32(segs + 0x3C * i + 0x14, cell);
            }
            for (uint32_t i = 0; i < 4; i++) {
                const uint32_t e = ents + 0x2C * i;
                W32(e + 0x20, Rand() % 2), W32(e + 0x24, Rand() % 2), W32(e + 0x28, Rand() % 4);
            }
            W32(def + 0x50, segs), W32(def + 0x58, ents);
            W16(def + 0x56, uint16_t(Rand() % 8)), W16(def + 0x5E, uint16_t(Rand() % 5 ? m : 0u - 1u));
            W32(def + 0xAC, Rand() % 8), W32(def + 0xB0, Rand() % 8), W32(def + 0xB4, Rand() % 10);
            a[0] = def, a[1] = Pick({0x3F800000u, 0u, 0x41200000u, Rand()});
            break;
        }
        case 0x000BC3B0: case 0x000BC440: {
            a[0] = Buf(0x20);
            for (uint32_t i = 0; i < 8; i++) W32(a[0] + 4 * i, Chain());
            break;
        }
        case 0x000BC4D0: {
            // a: +0x28 its tail node (+0x24 next), +0x2c its count; b: the first of its nodes (+0x20 a body,
            // +0x24 the next), +0x28 its tail, +0x2c its count
            const uint32_t ia = Buf(0x30), ib = Buf(0x30);
            W32(ia + 0x28, Buf(0x30)), W32(ia + 0x2C, Rand() % 9);
            uint32_t node = ib, tail = ib;
            for (uint32_t i = Rand() % 3; ; i--) {
                W32(node + 0x20, Buf(0x160));
                tail = node;
                if (i == 0) break;
                const uint32_t next = Buf(0x30);
                W32(node + 0x24, next), node = next;
            }
            W32(tail + 0x24, 0), W32(ib + 0x28, tail), W32(ib + 0x2C, Rand() % 9);
            a[0] = ia, a[1] = ib;
            break;
        }
        default: break;
        }
        Frame(c, live, {a[0], a[1], a[2], a[3], a[4], a[5], a[6]});
        c.ecx = ecx;
        CaseAt(c, base, f);
    }
}
