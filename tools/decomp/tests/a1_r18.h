// made-up cases for the functions of agent 1, round 18 (src/decomp/*/*_a1_r18.cpp): the small methods on round 17's
// made-up object (Obj18, a copy of Obj17), and hand-made inputs for the rest: vectors, lists and strings to tidy, the string
// exceptions' copies, the entity handle table, the 48-byte record vectors (sizes within and beyond the capacity),
// the entity search over a kept entity list, the zone managers' busy flags and index, the particle component's
// system, the references' allocations, the iterators' ranges and the ragdoll contacts.

DT_FN(00015280) DT_FN(00015330) DT_FN(00015370) DT_FN(000157D0) DT_FN(0001B950) DT_FN(0001B9B0) DT_FN(0001BDA0)
DT_FN(0001BDB0) DT_FN(0001BE30) DT_FN(0001F170) DT_FN(0001F1D0) DT_FN(000225A0) DT_FN(00023580) DT_FN(00023DE0)
DT_FN(000241C0) DT_FN(00024220) DT_FN(00024230) DT_FN(00024250) DT_FN(00025540) DT_FN(00025670) DT_FN(00025740)
DT_FN(000258B0) DT_FN(00025910) DT_FN(00025970) DT_FN(000259D0) DT_FN(00025A20) DT_FN(00025A70) DT_FN(00025AC0)
DT_FN(00025D90) DT_FN(00027FA0) DT_FN(00028000) DT_FN(00028570) DT_FN(00028690) DT_FN(00028EF0) DT_FN(00029120)
DT_FN(000296B0) DT_FN(000296E0) DT_FN(00029740) DT_FN(0002ABB0)

namespace {
// an object (ecx) over a soup: +0 a vtable whose every slot is one stand-in, the members +8, +0x10, +0x3C (objects
// with that vtable) and +4 (a pointer to one), the rest made up; stack arguments scratch blocks, soup words or floats
inline void Obj18(X86Context& c, const X86Context& live) {
    using namespace dt;
    Soup();
    const uint32_t st = Pick({0x0011D640u, 0x003E7EF0u, 0x003E8BF0u, 0x003E8B30u, 0x003EBE50u});
    const uint32_t vt = Buf(0x200), o = Buf(0x200);
    for (uint32_t i = 0; i < 0x200; i += 4) W32(vt + i, st);
    W32(o, vt);
    for (uint32_t off : {0x8u, 0x10u, 0x3Cu}) {
        const uint32_t sub = Buf(0x100);
        W32(sub, vt), W32(o + off, sub);
    }
    const uint32_t hold = Buf(0x10), sub4 = Buf(0x100);
    W32(sub4, vt), W32(hold, sub4), W32(o + 4, hold);
    W32(o + 0x24, Rand() % 0x20);
    SoupFrame(c, live);
    for (uint32_t i = 1; i <= 6; i++)
        W32(c.esp + 4 * i, Pick({Buf(0x40), Buf(0x40), SoupArg(), Bits(RandF(-100.0f, 100.0f)), Rand() % 4}));
    c.ecx = o;
}
}  // namespace

DT_SUITE(a1_r18) {
    using namespace dt;
    g_rng = 0xA1180018ull;  // the same cases whatever suites ran before
    X86Context c;
    for (int k = 0; k < 40; k++) {
        Obj18(c, live), DT_CASE(c, base, 0001B950);
        Obj18(c, live), DT_CASE(c, base, 0001B9B0);
        Obj18(c, live), DT_CASE(c, base, 0001BDA0);
        Obj18(c, live), DT_CASE(c, base, 0001BDB0);
        Obj18(c, live), DT_CASE(c, base, 0001BE30);
        Obj18(c, live), DT_CASE(c, base, 000241C0);
        Obj18(c, live), DT_CASE(c, base, 00024220);
        Obj18(c, live), DT_CASE(c, base, 00025740);
        Obj18(c, live), DT_CASE(c, base, 00029120);
        Obj18(c, live), DT_CASE(c, base, 00023DE0);
        Obj18(c, live), DT_CASE(c, base, 000258B0);
        Obj18(c, live), DT_CASE(c, base, 00025910);
        Obj18(c, live), DT_CASE(c, base, 00025970);
        Obj18(c, live), DT_CASE(c, base, 000259D0);
        Obj18(c, live), DT_CASE(c, base, 00025A20);
        Obj18(c, live), DT_CASE(c, base, 00025A70);
        Obj18(c, live), DT_CASE(c, base, 00025AC0);
        Obj18(c, live), DT_CASE(c, base, 00028000);
        {  // std::vector tidy: with and without a block
            Obj18(c, live);
            c.esi = Buf(0x10);
            W32(c.esi + 4, Pick({0u, Buf(0x20)}));
            DT_CASE(c, base, 00015280);
        }
        for (uint32_t a : {0x00015330u, 0x00015370u, 0x000225A0u}) {  // the exception copies
            Obj18(c, live);
            const uint32_t src = Buf(0x30);
            W32(c.esp + 4, src);
            c.ecx = Buf(0x30);
            if (a == 0x00015330u) DT_CASE(c, base, 00015330);
            else if (a == 0x00015370u) DT_CASE(c, base, 00015370);
            else DT_CASE(c, base, 000225A0);
        }
        {  // std::list erase: the head or a linked node
            Obj18(c, live);
            const uint32_t list = Buf(0x10), head = Buf(0x10), node = Buf(0x10), a = Buf(0x10), b = Buf(0x10);
            W32(list + 4, head), W32(list + 8, Rand() % 8);
            W32(node, a), W32(node + 4, b);
            W32(c.esp + 4, Pick({head, node, node}));
            c.esi = list, c.edi = Buf(8);
            DT_CASE(c, base, 000157D0);
        }
        {  // std::string tidy: short and long
            Obj18(c, live);
            c.esi = Buf(0x20);
            W32(c.esi + 0x18, Rand() % 0x20);
            DT_CASE(c, base, 00023580);
        }
        {  // the entity handle free: index in or out of range, serial matching or not, handle 0
            Obj18(c, live);
            const uint32_t t = Buf(0x2B00);
            const uint32_t i = Rand() % 0x560;
            const uint32_t serial = i < 0x540 ? R32(t + 0xAC + i * 8) : Rand();
            W32(c.esp + 4, Pick({0u, i | ((Rand() % 4 ? serial : Rand()) << 12), i | ((Rand() % 4 ? serial : Rand()) << 12)}));
            c.esi = t;
            DT_CASE(c, base, 00027FA0);
        }
        for (int which = 0; which < 2; which++) {  // the 48-byte record vectors
            Obj18(c, live);
            const uint32_t cap = Rand() % 6, v = Buf(0x10);
            W32(v, Buf(0x30 * 6 + 0x10)), W32(v + 4, cap), W32(v + 8, cap ? Rand() % (cap + 1) : 0);
            W32(c.esp + 4, Rand() % 10);
            g_seq = {Buf(0x30 * 10 + 0x10)};
            c.esi = v;
            if (which == 0) DT_CASE(c, base, 00028570);
            else DT_CASE(c, base, 00028690);
        }
        {  // the entity search by string field over a kept list
            Keep list(0x0097D36C, 4 + 4 * 8);
            Obj18(c, live);
            W32(0x0097D36C, Rand() % 9);
            for (uint32_t i = 0; i < 8; i++) W32(0x0097D370 + 4 * i, Pick({0u, Buf(0x100), Buf(0x100)}));
            const uint32_t out = Buf(0x4010);
            W32(out, Pick({0u, 5u, 0xFFFu, 0x1000u}));
            for (int i = 0; i < 9; i++) g_seq.push_back(Pick({0u, 1u}));
            W32(c.esp + 4, Rand() % 0xF0), W32(c.esp + 8, Buf(0x10));
            c.ebx = out;
            DT_CASE(c, base, 00028EF0);
        }
        {  // the zone managers' busy flags
            Obj18(c, live);
            W8(c.ecx + 8, Pick({0u, 1u})), W8(c.ecx + 0xA, Pick({0u, 1u}));
            DT_CASE(c, base, 00025540);
            Obj18(c, live);
            W8(c.ecx + 8, Pick({0u, 1u})), W8(c.ecx + 0xA, Pick({0u, 1u}));
            DT_CASE(c, base, 00025670);
        }
        {  // the zone manager's find: no index, or an index answering 0 or a record
            Obj18(c, live);
            const uint32_t sub = Buf(0x10);
            W32(sub, R32(c.ecx)), W32(c.ecx + 4, Pick({0u, sub, sub}));
            g_seq = {Pick({0u, Buf(0x10)})};
            DT_CASE(c, base, 00025D90);
        }
        {  // the particle component: a system or none
            Obj18(c, live);
            const uint32_t st = Buf(0x20);
            W32(st + 4, Pick({0u, Buf(0x40)})), W32(c.ecx + 0x2C, st);
            DT_CASE(c, base, 00024230);
            Obj18(c, live);
            W32(c.ecx + 0x2C, Buf(0x20));
            DT_CASE(c, base, 00024250);
        }
        {  // the references: the allocation's block
            Obj18(c, live);
            g_seq = {Buf(8)};
            DT_CASE(c, base, 0001F170);
            Obj18(c, live);
            g_seq = {Buf(8)};
            DT_CASE(c, base, 000296E0);
            Obj18(c, live);
            g_seq = {Pick({0u, Buf(0x10)})};
            DT_CASE(c, base, 000296B0);
        }
        {  // the iterators' range tests
            Obj18(c, live);
            const uint32_t own = Buf(8), rec = Buf(0x50);
            W32(own + 4, rec), W32(rec + 0x40, Rand() % 8);
            W32(c.ecx + 8, own), W32(c.ecx + 4, Rand() % 10);
            DT_CASE(c, base, 0001F1D0);
            Obj18(c, live);
            W32(own + 4, rec), W32(rec + 0x40, Rand() % 8);
            W32(c.ecx + 4, own), W32(c.ecx + 8, Rand() % 10);
            DT_CASE(c, base, 00029740);
        }
        {  // the ragdoll contacts: each set or clear
            Obj18(c, live);
            c.eax = Buf(0x4D0);
            for (uint32_t o = 0x4A0; o <= 0x4C0; o += 4) W32(c.eax + o, Pick({0u, Rand()}));
            DT_CASE(c, base, 0002ABB0);
        }
    }
}
