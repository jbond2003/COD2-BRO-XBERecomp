// made-up cases for a2 round 21 (anim skip-list inserts, fx emitter action runner, mission script helpers):
// - a2_r21_scr: every function of the round on hand-built inputs: skip lists of items with 32-byte keys (small
//   words, so equal keys and ties happen), random node levels and an allocation answer; fx action lists whose
//   actions call a stand-in through their vtables, with time windows and spawner flags; entities and states for
//   the script helpers, with the stand-in answers in call order (lookups 0 or a block, then a block where the
//   code writes through the answer); the script interface's slots and [0x922ee0] (the player) made up; the looping
//   threads ended after a few stand-in calls (dt::g_end_after).

DT_FN(00083DA0) DT_FN(00083F60) DT_FN(0009C7B0) DT_FN(0019F930) DT_FN(001A0D30) DT_FN(001C2670) DT_FN(0015B7E0)
DT_FN(001ACC10) DT_FN(001D91D0) DT_FN(00120F10) DT_FN(00121110)

struct A2R21Fn {
    uint32_t a;
    void (*orig)(X86Context&, uint8_t*);
    void (*run)(X86Context&, uint8_t*);
};
static const A2R21Fn a2_r21_fns[] = {
    {0x00083DA0, __imp__sub_00083DA0, dt_run_00083DA0},
    {0x00083F60, __imp__sub_00083F60, dt_run_00083F60},
    {0x0009C7B0, __imp__sub_0009C7B0, dt_run_0009C7B0},
    {0x0019F930, __imp__sub_0019F930, dt_run_0019F930},
    {0x001A0D30, __imp__sub_001A0D30, dt_run_001A0D30},
    {0x001C2670, __imp__sub_001C2670, dt_run_001C2670},
    {0x0015B7E0, __imp__sub_0015B7E0, dt_run_0015B7E0},
    {0x001ACC10, __imp__sub_001ACC10, dt_run_001ACC10},
    {0x001D91D0, __imp__sub_001D91D0, dt_run_001D91D0},
    {0x00120F10, __imp__sub_00120F10, dt_run_00120F10},
    {0x00121110, __imp__sub_00121110, dt_run_00121110},
};

namespace a2_r21_t {
using namespace dt;
constexpr uint32_t kS0 = 0x00093950, kS24 = 0x003F99E6;  // stand-ins popping 0 and 0x18 bytes
inline uint32_t Blk() { return Buf(0x60); }
inline uint32_t Maybe() { return Rand() % 3 ? Blk() : 0u; }
// a key-table lookup in call order: the table (0 at times: the default table), the field (0 at times), and when
// that is 0 the added field
inline void Lookup() {
    g_seq.push_back(Maybe());
    const uint32_t f = Maybe();
    g_seq.push_back(f);
    if (!f) g_seq.push_back(Blk());
}
// a skip list at l (+8 the head, +0xc the top level): nodes (+0 the item, +4.. links) of items whose key (+0x10, 8
// words) has small words; key gets an item to insert, its key that of a node at times
inline void SkipList(uint32_t l, uint32_t& item) {
    const uint32_t top = Rand() % 4, n = Rand() % 7;
    uint32_t nodes[8], levels[8], items[8];
    for (uint32_t i = 0; i < n; i++) {
        nodes[i] = Buf(0x40), levels[i] = Rand() % (top + 1), items[i] = Buf(0x40);
        for (uint32_t w = 0; w < 8; w++) W32(items[i] + 0x10 + 4 * w, Rand() % 3);
        W32(nodes[i], items[i]);
    }
    const uint32_t head = Buf(0x40, true);
    for (uint32_t lv = 0; lv <= top; lv++) {
        uint32_t prev = head;
        for (uint32_t i = 0; i < n; i++)
            if (levels[i] >= lv) W32(prev + 4 + 4 * lv, nodes[i]), prev = nodes[i];
        W32(prev + 4 + 4 * lv, 0);
    }
    W32(l + 8, head), W32(l + 0xC, top);
    item = Buf(0x40);
    if (n && Rand() % 3 == 0)
        for (uint32_t w = 0; w < 8; w++) W32(item + 0x10 + 4 * w, R32(items[Rand() % n] + 0x10 + 4 * w));
    else
        for (uint32_t w = 0; w < 8; w++) W32(item + 0x10 + 4 * w, Rand() % 3);
}
inline void CaseAt(X86Context& c, uint8_t* base, uint32_t f) {
    for (const A2R21Fn& e : a2_r21_fns)
        if (e.a == f) return dt::Case(c, base, 0xE0000000u | f, e.orig, e.run);
}
}  // namespace a2_r21_t

DT_SUITE(a2_r21_scr) {
    using namespace dt;
    using namespace a2_r21_t;
    X86Context c;
    Keep k1(0x00922EE0, 4), k2(0x00909F10, 4), k3(0x00922E00, 4), k4(0x00922214, 4), k5(0x00922748, 4),
        k6(0x009225D8, 4), k7(0x0092274C, 4), k8(0x009221A4, 4), k9(0x00922548, 4), k10(0x00922A78, 4);
    const uint32_t all[] = {
    0x00083DA0, 0x00083F60, 0x0009C7B0, 0x0019F930, 0x001A0D30, 0x001C2670, 0x0015B7E0, 0x001ACC10,
    0x001D91D0, 0x00120F10, 0x00121110
    };
    constexpr uint32_t kN = sizeof(all) / sizeof(all[0]);
    for (uint32_t k = 0; k < 3000; k++) {
        const uint32_t f = k < kN * 60 ? all[k % kN] : all[Rand() % kN];
        Reset();
        g_force = false;
        for (uint32_t s : {0x00922E00u, 0x00922214u, 0x00922748u, 0x009225D8u, 0x0092274Cu, 0x009221A4u, 0x00922548u,
                           0x00922A78u})
            W32(s, kS0);
        // the player: +0x32c a table (+8 its end), +0x3b0 a state (1 loops), +0x80c a handle
        const uint32_t player = Buf(0x900);
        W32(player + 0x3B0, Pick({1, 0, 2})), W32(player + 0x32C + 8, Rand() % 4 ? Rand() : 0u);
        W32(0x00922EE0, player);
        std::vector<uint32_t> a = {Blk(), Rand(), Rand(), Rand(), Rand(), Rand(), Rand()};
        uint32_t ecx = Buf(0x40);
        switch (f) {
        case 0x00083DA0: case 0x00083F60: {
            uint32_t item = 0;
            SkipList(ecx + 4, item);
            a[0] = item;
            g_seq = {Rand() % 5, Buf(0x40)};
            break;
        }
        case 0x0009C7B0: {
            // this: +0 the actions, +6 their count; an action: +0 its vtable (+0 a stand-in popping 0x18), +4 its
            // window (start, end), +0x14 a spawner flag
            const uint32_t n = Rand() % 5, arr = Buf(4 * 5 + 4);
            for (uint32_t i = 0; i < n; i++) {
                const uint32_t act = Buf(0x20), vt = Buf(8), win = Buf(8);
                W32(vt, kS24), WF(win, RandF(0, 10)), WF(win + 4, RandF(0, 10));
                W32(act, vt), W32(act + 4, win), W32(act + 0x14, Rand() % 4 ? 0u : 1u);
                W32(arr + 4 * i, act);
            }
            W32(ecx, arr), W16(ecx + 6, uint16_t(n));
            const uint32_t em = Buf(0x100);
            W8(em + 0xAE, uint8_t(Rand())), WF(em + 0xB0, RandF(0, 10)), WF(em + 0xB4, RandF(-1, 1));
            const float t = RandF(0, 12);
            uint32_t tu = 0;
            std::memcpy(&tu, &t, 4);
            a = {em, Rand(), tu, Rand(), Rand() % 3 ? Rand() % 2 : Rand(), Rand(), Rand()};
            for (int i = 0; i < 12; i++) g_seq.push_back(Pick({0, 1, Blk()}));
            g_end_after = 1 + Rand() % 38;
            break;
        }
        case 0x0019F930: {
            g_seq = {Blk(), Rand() % 3 ? 0u : 1u};
            for (int i = 0; i < 6; i++) g_seq.push_back(Blk());
            a[0] = Blk();
            break;
        }
        case 0x001A0D30: Lookup(), Lookup(); break;
        case 0x001C2670:
            Lookup(), g_seq.push_back(Blk()), Lookup(), Lookup(), g_seq.push_back(Blk());
            g_seq.push_back(Rand() % 2), g_seq.push_back(Blk()), g_seq.push_back(Blk());
            break;
        case 0x001ACC10: {
            const uint32_t st = Buf(0x30);
            W32(st + 0x20, Rand() % 2 ? Blk() : 0u), W32(st + 0x24, Rand() % 2 ? 0xFEFEFEFEu : Rand());
            a[1] = st;
            for (int i = 0; i < 6; i++) g_seq.push_back(Maybe()), g_seq.push_back(Blk());
            break;
        }
        case 0x001D91D0:
            g_seq = {Blk(), Blk()};
            Lookup();
            for (int i = 0; i < 6; i++) g_seq.push_back(Blk());
            Lookup();
            for (int i = 0; i < 3; i++) g_seq.push_back(Blk());
            break;
        case 0x0015B7E0: case 0x00120F10: case 0x00121110:
            for (int i = 0; i < 40; i++) g_seq.push_back(Blk());
            g_end_after = 1 + Rand() % 38;
            break;
        default: break;
        }
        Frame(c, live, {a[0], a[1], a[2], a[3], a[4], a[5], a[6]});
        c.ecx = ecx;
        CaseAt(c, base, f);
    }
}
