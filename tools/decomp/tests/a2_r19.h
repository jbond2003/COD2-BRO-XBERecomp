// made-up cases for a2 round 19 (NAL codec thunks and cursor skips, anim lists, pose buffers, common helpers, tags):
// - a2_r19_nal: every function of the round on hand-built inputs: the three NAL resource lists ([0x90982c],
//   [0x909828], [0x909838]) as objects whose vtables point at stand-ins (finds answer a block or 0 through
//   dt::g_seq), class map answers with a class whose vtable calls stand-ins, codec groups and contexts with channel
//   masks (counts negative at times), pose buffers with bone entries and their flags, controller node lists, skip
//   lists of sorted keys ending in a sentinel, short strings.

DT_FN(0007C540) DT_FN(0007C5C0) DT_FN(0007C5D0) DT_FN(0007C8C0) DT_FN(0007C920) DT_FN(0007D260) DT_FN(0007D5E0)
DT_FN(0007D620) DT_FN(0007D690) DT_FN(0007D6B0) DT_FN(0007D6E0) DT_FN(0007DAA0) DT_FN(0007E190) DT_FN(0007F520)
DT_FN(0007F8D0) DT_FN(0007F8F0) DT_FN(0007F920) DT_FN(00080C30) DT_FN(00082650) DT_FN(000828A0) DT_FN(00082EB0)
DT_FN(00083490) DT_FN(000834A0) DT_FN(00083D20) DT_FN(00083D30) DT_FN(00083D70) DT_FN(00083D80) DT_FN(00086CF0)
DT_FN(00086D70) DT_FN(00086D90) DT_FN(00086E30) DT_FN(00086E40) DT_FN(00086F20) DT_FN(00086F90) DT_FN(00086FE0)
DT_FN(00087DB0) DT_FN(0008D250) DT_FN(0008D970) DT_FN(0008D980) DT_FN(0008DB80) DT_FN(0008DCD0) DT_FN(0008DD00)
DT_FN(0008DD20) DT_FN(0008DF50) DT_FN(0008DF80) DT_FN(0008E080) DT_FN(0008E0B0) DT_FN(0008E0F0) DT_FN(0008E240)
DT_FN(0008E2E0) DT_FN(0008E310) DT_FN(0008EDF0) DT_FN(000938D0) DT_FN(00093930) DT_FN(000939E0) DT_FN(00093C10)
DT_FN(00093FC0) DT_FN(000A4900) DT_FN(000A4920) DT_FN(000A4940) DT_FN(000A4970) DT_FN(000A4980) DT_FN(000A4990)
DT_FN(000A49E0) DT_FN(000A49F0) DT_FN(000A4A20) DT_FN(000A4A30) DT_FN(000A4A40) DT_FN(000A4A50) DT_FN(000A4A60)
DT_FN(000A4A70) DT_FN(000A4A80) DT_FN(000A4AA0) DT_FN(000BC390) DT_FN(000BC3A0) DT_FN(000BE290) DT_FN(001A2420)
DT_FN(001C8620)

struct A2R19Fn {
    uint32_t a;
    void (*orig)(X86Context&, uint8_t*);
    void (*run)(X86Context&, uint8_t*);
};
static const A2R19Fn a2_r19_fns[] = {
    {0x0007C540, __imp__sub_0007C540, dt_run_0007C540},
    {0x0007C5C0, __imp__sub_0007C5C0, dt_run_0007C5C0},
    {0x0007C5D0, __imp__sub_0007C5D0, dt_run_0007C5D0},
    {0x0007C8C0, __imp__sub_0007C8C0, dt_run_0007C8C0},
    {0x0007C920, __imp__sub_0007C920, dt_run_0007C920},
    {0x0007D260, __imp__sub_0007D260, dt_run_0007D260},
    {0x0007D5E0, __imp__sub_0007D5E0, dt_run_0007D5E0},
    {0x0007D620, __imp__sub_0007D620, dt_run_0007D620},
    {0x0007D690, __imp__sub_0007D690, dt_run_0007D690},
    {0x0007D6B0, __imp__sub_0007D6B0, dt_run_0007D6B0},
    {0x0007D6E0, __imp__sub_0007D6E0, dt_run_0007D6E0},
    {0x0007DAA0, __imp__sub_0007DAA0, dt_run_0007DAA0},
    {0x0007E190, __imp__sub_0007E190, dt_run_0007E190},
    {0x0007F520, __imp__sub_0007F520, dt_run_0007F520},
    {0x0007F8D0, __imp__sub_0007F8D0, dt_run_0007F8D0},
    {0x0007F8F0, __imp__sub_0007F8F0, dt_run_0007F8F0},
    {0x0007F920, __imp__sub_0007F920, dt_run_0007F920},
    {0x00080C30, __imp__sub_00080C30, dt_run_00080C30},
    {0x00082650, __imp__sub_00082650, dt_run_00082650},
    {0x000828A0, __imp__sub_000828A0, dt_run_000828A0},
    {0x00082EB0, __imp__sub_00082EB0, dt_run_00082EB0},
    {0x00083490, __imp__sub_00083490, dt_run_00083490},
    {0x000834A0, __imp__sub_000834A0, dt_run_000834A0},
    {0x00083D20, __imp__sub_00083D20, dt_run_00083D20},
    {0x00083D30, __imp__sub_00083D30, dt_run_00083D30},
    {0x00083D70, __imp__sub_00083D70, dt_run_00083D70},
    {0x00083D80, __imp__sub_00083D80, dt_run_00083D80},
    {0x00086CF0, __imp__sub_00086CF0, dt_run_00086CF0},
    {0x00086D70, __imp__sub_00086D70, dt_run_00086D70},
    {0x00086D90, __imp__sub_00086D90, dt_run_00086D90},
    {0x00086E30, __imp__sub_00086E30, dt_run_00086E30},
    {0x00086E40, __imp__sub_00086E40, dt_run_00086E40},
    {0x00086F20, __imp__sub_00086F20, dt_run_00086F20},
    {0x00086F90, __imp__sub_00086F90, dt_run_00086F90},
    {0x00086FE0, __imp__sub_00086FE0, dt_run_00086FE0},
    {0x00087DB0, __imp__sub_00087DB0, dt_run_00087DB0},
    {0x0008D250, __imp__sub_0008D250, dt_run_0008D250},
    {0x0008D970, __imp__sub_0008D970, dt_run_0008D970},
    {0x0008D980, __imp__sub_0008D980, dt_run_0008D980},
    {0x0008DB80, __imp__sub_0008DB80, dt_run_0008DB80},
    {0x0008DCD0, __imp__sub_0008DCD0, dt_run_0008DCD0},
    {0x0008DD00, __imp__sub_0008DD00, dt_run_0008DD00},
    {0x0008DD20, __imp__sub_0008DD20, dt_run_0008DD20},
    {0x0008DF50, __imp__sub_0008DF50, dt_run_0008DF50},
    {0x0008DF80, __imp__sub_0008DF80, dt_run_0008DF80},
    {0x0008E080, __imp__sub_0008E080, dt_run_0008E080},
    {0x0008E0B0, __imp__sub_0008E0B0, dt_run_0008E0B0},
    {0x0008E0F0, __imp__sub_0008E0F0, dt_run_0008E0F0},
    {0x0008E240, __imp__sub_0008E240, dt_run_0008E240},
    {0x0008E2E0, __imp__sub_0008E2E0, dt_run_0008E2E0},
    {0x0008E310, __imp__sub_0008E310, dt_run_0008E310},
    {0x0008EDF0, __imp__sub_0008EDF0, dt_run_0008EDF0},
    {0x000938D0, __imp__sub_000938D0, dt_run_000938D0},
    {0x00093930, __imp__sub_00093930, dt_run_00093930},
    {0x000939E0, __imp__sub_000939E0, dt_run_000939E0},
    {0x00093C10, __imp__sub_00093C10, dt_run_00093C10},
    {0x00093FC0, __imp__sub_00093FC0, dt_run_00093FC0},
    {0x000A4900, __imp__sub_000A4900, dt_run_000A4900},
    {0x000A4920, __imp__sub_000A4920, dt_run_000A4920},
    {0x000A4940, __imp__sub_000A4940, dt_run_000A4940},
    {0x000A4970, __imp__sub_000A4970, dt_run_000A4970},
    {0x000A4980, __imp__sub_000A4980, dt_run_000A4980},
    {0x000A4990, __imp__sub_000A4990, dt_run_000A4990},
    {0x000A49E0, __imp__sub_000A49E0, dt_run_000A49E0},
    {0x000A49F0, __imp__sub_000A49F0, dt_run_000A49F0},
    {0x000A4A20, __imp__sub_000A4A20, dt_run_000A4A20},
    {0x000A4A30, __imp__sub_000A4A30, dt_run_000A4A30},
    {0x000A4A40, __imp__sub_000A4A40, dt_run_000A4A40},
    {0x000A4A50, __imp__sub_000A4A50, dt_run_000A4A50},
    {0x000A4A60, __imp__sub_000A4A60, dt_run_000A4A60},
    {0x000A4A70, __imp__sub_000A4A70, dt_run_000A4A70},
    {0x000A4A80, __imp__sub_000A4A80, dt_run_000A4A80},
    {0x000A4AA0, __imp__sub_000A4AA0, dt_run_000A4AA0},
    {0x000BC390, __imp__sub_000BC390, dt_run_000BC390},
    {0x000BC3A0, __imp__sub_000BC3A0, dt_run_000BC3A0},
    {0x000BE290, __imp__sub_000BE290, dt_run_000BE290},
    {0x001A2420, __imp__sub_001A2420, dt_run_001A2420},
    {0x001C8620, __imp__sub_001C8620, dt_run_001C8620},
};

namespace a2_r19_t {
using namespace dt;
constexpr uint32_t kS0 = 0x00093950, kS4 = 0x001E7B0B, kS8 = 0x0045C2E0, kS12 = 0x003E8B30;  // stand-ins by pop
// a resource list: find, add and +0x1c pop 4, +0x18 and +0x20 pop 12
inline uint32_t FakeList() {
    const uint32_t o = Buf(0x10), vt = Buf(0x40);
    W32(o, vt);
    for (uint32_t i = 0; i < 0x40; i += 4) W32(vt + i, kS4);
    W32(vt + 0x18, kS12), W32(vt + 0x20, kS12);
    return o;
}
inline uint32_t MaybeBlock(uint32_t n) { return Rand() % 3 ? Buf(n) : 0u; }
inline uint32_t Str() {
    const uint32_t s = Buf(0x20), n = Rand() % 21;
    for (uint32_t i = 0; i < n; i++) W8(s + i, uint8_t('a' + Rand() % 26));
    W8(s + n, 0);
    return s;
}
inline uint32_t Count() { return Rand() % 6 ? Rand() % 6 : 0u - Rand() % 3; }
inline uint32_t Group() {
    const uint32_t g = Buf(0x30);
    W32(g + 0x24, Rand() % 40), W32(g + 0x28, Count());
    return g;
}
// a context: +0 the owner (mask at +0x54), +4 the group, +8 a cursor cell, +0xc a counter
inline uint32_t Context() {
    const uint32_t cx = Buf(0x10), owner = Buf(0x60);
    W32(owner + 0x54, Buf(0x10)), W32(cx, owner), W32(cx + 4, Group()), W32(cx + 8, Buf(4)), W32(cx + 0xC, Buf(4));
    return cx;
}
// a skip list (+4 the head, +0x10 the top level): nodes of sorted keys (their first word), links at +0x28 + 4 * level,
// ending at a sentinel whose key is above every other
inline uint32_t SkipList(uint32_t& key) {
    const uint32_t top = Rand() % 4, n = Rand() % 6;
    uint32_t keys[6], nodes[8], levels[8];
    uint32_t k = Rand() % 50;
    for (uint32_t i = 0; i < n; i++) keys[i] = k, k += 1 + Rand() % 50;
    nodes[0] = Buf(0x40), levels[0] = top;
    for (uint32_t i = 0; i < n; i++) nodes[i + 1] = Buf(0x40), levels[i + 1] = Rand() % (top + 1), W32(nodes[i + 1], keys[i]);
    nodes[n + 1] = Buf(0x40), levels[n + 1] = top, W32(nodes[n + 1], 0xFFFFFFFFu);
    for (uint32_t l = 0; l <= top; l++) {
        uint32_t prev = 0;
        for (uint32_t i = 1; i <= n + 1; i++)
            if (levels[i] >= l) W32(nodes[prev] + 0x28 + 4 * l, nodes[i]), prev = i;
    }
    W32(nodes[0], Rand());
    const uint32_t s = Buf(0x20);
    W32(s + 4, nodes[0]), W32(s + 0x10, top);
    key = n && Rand() % 2 ? keys[Rand() % n] : Rand() % 3 ? Rand() % 300 : 0xFFFFFFFFu;
    return s;
}
inline void CaseAt(X86Context& c, uint8_t* base, uint32_t f) {
    for (const A2R19Fn& e : a2_r19_fns)
        if (e.a == f) return dt::Case(c, base, 0xE0000000u | f, e.orig, e.run);
}
}  // namespace a2_r19_t

DT_SUITE(a2_r19_nal) {
    using namespace dt;
    using namespace a2_r19_t;
    X86Context c;
    Keep k1(0x00909828, 0x14), k2(0x008BB660, 0x40), k3(0x009098F8, 0x10);
    const uint32_t all[] = {
    0x0007C540, 0x0007C5C0, 0x0007C5D0, 0x0007C8C0, 0x0007C920, 0x0007D260, 0x0007D5E0, 0x0007D620,
    0x0007D690, 0x0007D6B0, 0x0007D6E0, 0x0007DAA0, 0x0007E190, 0x0007F520, 0x0007F8D0, 0x0007F8F0,
    0x0007F920, 0x00080C30, 0x00082650, 0x000828A0, 0x00082EB0, 0x00083490, 0x000834A0, 0x00083D20,
    0x00083D30, 0x00083D70, 0x00083D80, 0x00086CF0, 0x00086D70, 0x00086D90, 0x00086E30, 0x00086E40,
    0x00086F20, 0x00086F90, 0x00086FE0, 0x00087DB0, 0x0008D250, 0x0008D970, 0x0008D980, 0x0008DB80,
    0x0008DCD0, 0x0008DD00, 0x0008DD20, 0x0008DF50, 0x0008DF80, 0x0008E080, 0x0008E0B0, 0x0008E0F0,
    0x0008E240, 0x0008E2E0, 0x0008E310, 0x0008EDF0, 0x000938D0, 0x00093930, 0x000939E0, 0x00093C10,
    0x00093FC0, 0x000A4900, 0x000A4920, 0x000A4940, 0x000A4970, 0x000A4980, 0x000A4990, 0x000A49E0,
    0x000A49F0, 0x000A4A20, 0x000A4A30, 0x000A4A40, 0x000A4A50, 0x000A4A60, 0x000A4A70, 0x000A4A80,
    0x000A4AA0, 0x000BC390, 0x000BC3A0, 0x000BE290, 0x001A2420, 0x001C8620
    };
    constexpr uint32_t kN = sizeof(all) / sizeof(all[0]);
    for (uint32_t k = 0; k < 4000; k++) {
        const uint32_t f = k < kN * 25 ? all[k % kN] : all[Rand() % kN];
        Reset();
        g_force = false;
        W32(0x0090982C, FakeList()), W32(0x00909828, FakeList()), W32(0x00909838, FakeList());
        for (int i = 0; i < 6; i++) g_seq.push_back(MaybeBlock(0x80));
        std::vector<uint32_t> a = {Rand(), Rand(), Rand(), Rand(), Rand(), Rand(), Rand()};
        uint32_t ecx = Buf(0x100), eax = Rand();
        switch (f) {
        case 0x0007C5C0: case 0x0007C5D0: case 0x0007D260: case 0x0007D690: case 0x0007D6B0: case 0x0007F520:
        case 0x0007F8D0: case 0x0007F8F0: a[0] = Group(), a[1] = Buf(4); break;
        case 0x0007C920: case 0x0007D5E0: a[0] = Context(), a[1] = Buf(4); break;
        case 0x0007E190: case 0x00083490: case 0x000834A0: a[0] = Buf(4); break;
        case 0x00083D30: W32(ecx + 0xC, MaybeBlock(8)); break;
        case 0x00083D80: a[0] = Rand() % 4; break;
        case 0x00086CF0: eax = Buf(4), W32(eax, Buf(8)); break;
        case 0x00086E30: case 0x00086E40: W32(ecx, Buf(0x100)); break;
        case 0x00086F20: case 0x00086F90: case 0x00086FE0: case 0x00087DB0: {
            // a bone ref: +0 the anim (bone entries of 0x30 bytes at +0x74: flags +0x20, offsets +0x24, +0x28)
            const uint32_t ref = Buf(8), anim = MaybeBlock(0x80), bones = Buf(0x30 * 8);
            for (uint32_t i = 0; i < 8; i++) {
                const uint32_t e = bones + 0x30 * i;
                W8(e + 0x20, uint8_t(Rand() % 4)), W32(e + 0x24, 4 * (Rand() % 0xF8)), W32(e + 0x28, 4 * (Rand() % 0xF8));
            }
            if (anim) W32(anim + 0x74, bones);
            W32(ref, anim), W32(ref + 4, Rand() % 8);
            W32(ecx + 8, Buf(0x400));
            a[0] = ref, a[1] = Buf(0x20);
            if (f == 0x00087DB0) a[0] = Buf(0x40), a[1] = ref;
            break;
        }
        case 0x0008D250: {
            const uint32_t n = Rand() % 6 ? Rand() % 4 : 0u - Rand() % 2, cur = Buf(4);
            const uint32_t t = Buf(0x20);
            for (uint32_t i = 0; i < 8; i++) WF(t + 4 * i, RandF(0, 1));
            W32(cur, t);
            a = {n, Buf(0x50 * 4), Buf(0x50 * 4), Buf(0x50 * 4), cur, Rand(), Rand()};
            break;
        }
        case 0x0008D970: a[0] = MaybeBlock(0x40); break;
        case 0x0008D980: case 0x0008DB80: case 0x0008DCD0: case 0x0008DD20: case 0x0008DF50: case 0x0008E080:
        case 0x0008E240: case 0x0008E2E0: a[0] = Buf(0x20); break;
        case 0x0008DF80: a[0] = Buf(0x20), a[1] = Buf(0x50); break;
        case 0x0008E0F0: {
            // the class map's answer: an entry whose +0x20 is a class whose +0x2c is a vtable of stand-ins
            const uint32_t entry = Buf(0x40), cls = Buf(0x40), vt = Buf(0x20);
            W32(vt + 8, kS0), W32(vt + 0x10, kS0), W32(cls + 0x2C, vt), W32(entry + 0x20, cls);
            g_seq[0] = entry;
            a[0] = Buf(0x60);
            break;
        }
        case 0x0008EDF0: {
            // nodes: +0 an object (vtable +0 pops 4, +8 pops 8), +4 its argument, +8 its state or 0, +0xc the next
            const uint32_t x = Buf(0x10), y = Buf(0x40);
            WF(y + 0x38, RandF(0.5f, 60)), W32(x + 8, y), W32(ecx + 0x18, x), WF(ecx + 0x14, RandF(0, 10));
            uint32_t next = 0;
            for (uint32_t i = Rand() % 4; i > 0; i--) {
                const uint32_t node = Buf(0x10), o = Buf(8), vt = Buf(0x10);
                W32(vt, kS4), W32(vt + 8, kS8), W32(o, vt);
                W32(node, o), W32(node + 8, Rand() % 2 ? Rand() : 0u), W32(node + 0xC, next), next = node;
            }
            W32(ecx + 8, next);
            break;
        }
        case 0x00093930: a[0] = Str(); break;
        case 0x00093C10: a[0] = Rand() % 16; break;
        case 0x00093FC0: {
            uint32_t key = 0;
            ecx = SkipList(key);
            a[0] = Buf(4), W32(a[0], key);
            break;
        }
        default: break;
        }
        Frame(c, live, {a[0], a[1], a[2], a[3], a[4], a[5], a[6]});
        c.ecx = ecx, c.eax = eax;
        CaseAt(c, base, f);
    }
}
