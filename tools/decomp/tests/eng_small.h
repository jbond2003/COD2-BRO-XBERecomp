// made-up cases for src/decomp/eng_small.cpp: the functions whose branches the random search of autotest.py does not
// reach (callee results used as pointers, lists to walk, objects with vtables). The rest of the file is checked by
// autotest.py's search and in play.

DT_FN(000151F0) DT_FN(00028B40) DT_FN(00016090) DT_FN(000168D0) DT_FN(000169C0) DT_FN(0001B580) DT_FN(0001B5C0)
DT_FN(00022DF0) DT_FN(00024260) DT_FN(000248F0) DT_FN(00026670) DT_FN(000280A0) DT_FN(00044620) DT_FN(000472A0)
DT_FN(0004E980) DT_FN(000633E0) DT_FN(00063570) DT_FN(000635A0) DT_FN(000658F0) DT_FN(00068230) DT_FN(00066760)
DT_FN(000668D0) DT_FN(00068190) DT_FN(00072C00) DT_FN(00075460) DT_FN(00094070)

namespace eng_t {
using namespace dt;
// an object whose vtable's slots all point to the function fn (a stand-in)
inline uint32_t FakeObj(uint32_t fn, uint32_t size = 0x40) {
    const uint32_t vt = Buf(0x100);
    for (uint32_t i = 0; i < 0x100; i += 4) W32(vt + i, fn);
    const uint32_t o = Buf(size);
    W32(o, vt);
    return o;
}
constexpr uint32_t kRet4 = 0x000B34A0;  // a stand-in that pops 4 (a thiscall method with one argument)
constexpr uint32_t kRet0 = 0x0002B0A0;  // a stand-in that pops nothing
// n linked nodes of `size` bytes: [node + link] the next node (the last one's next is 0); the nodes in v
inline std::vector<uint32_t> Chain(uint32_t n, uint32_t size, uint32_t link) {
    std::vector<uint32_t> v;
    for (uint32_t i = 0; i < n; i++) v.push_back(Buf(size));
    for (uint32_t i = 0; i < n; i++) W32(v[i] + link, i + 1 < n ? v[i + 1] : 0);
    return v;
}
}  // namespace eng_t

DT_SUITE(eng_small) {
    using namespace dt;
    using namespace eng_t;
    X86Context c;
    Keep k1(0x0095F4F4, 4), k2(0x008D20E8, 4), k3(0x008D2170, 4), k4(0x0095C228, 0x10), k5(0x008DD204, 4),
        k6(0x008DD1F8, 4), k7(0x0095F5C4, 4), k8(0x00909904, 4), k9(0x00901ECC, 4), k10(0x00901E8D, 4),
        k11(0x00901F38, 4), k12(0x00902700, 4), k13(0x009025F0, 4), k14(0x009028D0, 4), k15(0x00902A84, 4),
        k16(0x009025A8, 4), k17(0x009025B4, 4), k18(0x00902E64, 0x10), k19(0x00902E7C, 4), k20(0x00902EA8, 4),
        k21(0x00902E88, 8);
    for (int k = 0; k < 40; k++) {
        // std::list size checks: below, at and past the limit
        for (uint32_t addr : {0x000151F0u, 0x00028B40u}) {
            Reset();
            const uint32_t lim = addr == 0x000151F0u ? 0x71C71C7u : 0x1FFFFFFFu;
            Frame(c, live, {Rand(), Rand()});
            c.edx = Buf(0x10);
            W32(c.edx + 8, lim - Pick({0, 1, 3, 100}));
            c.ecx = Pick({0, 1, 2, 3, 4, 101, Rand()});
            if (addr == 0x000151F0u) DT_CASE(c, base, 000151F0); else DT_CASE(c, base, 00028B40);
        }
        // names of handles: null, -1, an empty block, a zero base, through the hook or not
        for (uint32_t addr : {0x00016090u, 0x000168D0u}) {
            Reset();
            const uint32_t pool = Buf(0x40), blk = Buf(0x20), ents = Buf(0x80 * 4);
            W32(0x0095F4F4, pool);
            W32(pool + 8, MaybeZero(blk));
            W32(blk + 0x10, Rand() % 4 ? ents : 0);
            W32(0x008D20E8, Rand() % 2 ? kRet0 : 0);
            W32(0x008D2170, Rand() % 2 ? kRet0 : 0);
            const uint32_t h = Pick({0, 0xFFFF, 0x200, 0x201, 0x203, 0x200, 0xFFFFFFFF});
            Frame(c, live, {Buf(8), h});
            if (addr == 0x00016090u) DT_CASE(c, base, 00016090); else DT_CASE(c, base, 000168D0);
        }
        Reset();
        for (uint32_t i = 0; i < 4; i++) W32(0x0095C228 + i * 4, MaybeZero(Buf(8)));
        Frame(c, live, {Buf(8), Pick({0, 1, 2, 3, 0xFFFFFFFF})});
        DT_CASE(c, base, 000169C0);
        // ObjList_EraseRange: objects (vtable) before each node, from the second argument's node on
        {
            Reset();
            const uint32_t n = 1 + Rand() % 5;
            std::vector<uint32_t> obj;
            for (uint32_t i = 0; i < n; i++) obj.push_back(FakeObj(kRet4, 0x10));
            for (uint32_t i = 0; i < n; i++) W32(obj[i] + 4, i + 1 < n ? obj[i + 1] + 4 : 0);
            const uint32_t first = Rand() % 3 ? obj[0] + 4 : obj[n - 1] + 4;
            const uint32_t last = Rand() % 2 ? 0 : obj[n - 1] + 4;
            const uint32_t prev = Rand() % 4 ? FakeObj(kRet4, 0x10) + 4 : 4;
            Frame(c, live, {prev, Rand() % 5 ? first : last, Rand(), last});
            DT_CASE(c, base, 0001B580);
        }
        // NodeList_EraseRange: nodes of 0x14 bytes, the object at +0x10 or none
        {
            Reset();
            const uint32_t n = 1 + Rand() % 5;
            std::vector<uint32_t> v = Chain(n, 0x14, 0);
            for (uint32_t x : v) W32(x + 0x10, Rand() % 3 ? FakeObj(kRet4, 0x10) : 0);
            const uint32_t prev = MaybeZero(Buf(0x14));
            if (prev) W32(prev + 0x10, MaybeZero(FakeObj(kRet4, 0x10)));
            const uint32_t last = Rand() % 2 ? 0 : v[n - 1];
            Frame(c, live, {prev, Rand() % 5 ? v[0] : last, Rand(), last});
            DT_CASE(c, base, 0001B5C0);
        }
        // RumbleList_EraseRange: the same shape, the name at +0x28
        {
            Reset();
            const uint32_t n = 1 + Rand() % 5;
            std::vector<uint32_t> v = Chain(n, 0x30, 0);
            const uint32_t last = Rand() % 2 ? 0 : v[n - 1];
            Frame(c, live, {MaybeZero(Buf(0x30)), Rand() % 5 ? v[0] : last, Rand(), last});
            DT_CASE(c, base, 000248F0);
        }
        // notifies: the parameter allocation failing or not (the first allocation never fails: the game writes to 0)
        {
            Reset();
            W32(0x008DD204, Buf(8));
            W32(0x008DD1F8, Rand() % 100);
            g_seq = {Buf(0x20), MaybeZero(Buf(0x20))};
            Frame(c, live, {Rand(), Buf(8)});
            c.ebx = Buf(0x240);
            W32(c.ebx + 0x234, MaybeZero(Rand()));
            DT_CASE(c, base, 00022DF0);
            Reset();
            W32(0x008DD204, Buf(8));
            g_seq = {Buf(0x20), MaybeZero(Buf(0x20))};
            const uint32_t ent = Buf(0x240);
            W32(ent + 0x234, MaybeZero(Rand()));
            Frame(c, live, {ent, Rand(), Buf(8), Buf(8)});
            DT_CASE(c, base, 00026670);
        }
        Reset();
        g_seq = {MaybeZero(Buf(0x24))};
        Frame(c, live, {});
        DT_CASE(c, base, 00024260);
        // PtrArray_Reserve: grow or not, with or without old data
        {
            Reset();
            c = live;
            const uint32_t cnt = Rand() % 5, data = Rand() % 4 ? Buf(0x20) : 0;
            Frame(c, live, {});
            c.esi = Buf(0xC);
            W32(c.esi, data), W32(c.esi + 4, cnt + Rand() % 3), W32(c.esi + 8, data ? cnt : 0);
            c.ebx = R32(c.esi + 4) + Pick({0xFFFFFFFF, 0, 1, 4});
            g_seq = {Buf(0x40)};
            DT_CASE(c, base, 000280A0);
        }
        // SmallHeap_InitPool: no elements, or a few (the allocation never fails there: the game writes to 4)
        {
            Reset();
            const uint32_t size = Pick({8, 0xC, 0x10}), count = Rand() % 5;
            g_seq = {count ? Buf(size * count + 0x10) : MaybeZero(Buf(0x10))};
            Frame(c, live, {size, count, Rand(), Rand()});
            c.ecx = Buf(0x28);
            DT_CASE(c, base, 00044620);
        }
        // shader objects made: the allocation failing or not
        Reset();
        g_seq = {MaybeZero(Buf(0xC))};
        Frame(c, live, {});
        DT_CASE(c, base, 000472A0);
        Reset();
        g_seq = {MaybeZero(Buf(0xC))};
        Frame(c, live, {});
        DT_CASE(c, base, 0004E980);
        // the white texture: every stand-in returns the same texture header
        Reset();
        g_force = true, g_force_eax = Buf(0x100);
        W32(0x009025F0, FakeObj(kRet4));
        Frame(c, live, {});
        DT_CASE(c, base, 000633E0);
        g_force = false;
        // texture, font and mesh lists: found, made, or failed
        for (uint32_t addr : {0x00063570u, 0x000635A0u, 0x000658F0u, 0x00068230u}) {
            Reset();
            const uint32_t list = FakeObj(kRet4);
            W32(0x009025F0, list), W32(0x009028D0, list), W32(0x00902A84, list);
            g_seq = {MaybeZero(Buf(0x140)), MaybeZero(Buf(0x140))};
            Frame(c, live, {Buf(0x20), Rand(), Rand(), Rand()});
            if (addr == 0x00063570u) DT_CASE(c, base, 00063570);
            else if (addr == 0x000635A0u) DT_CASE(c, base, 000635A0);
            else if (addr == 0x000658F0u) DT_CASE(c, base, 000658F0);
            else DT_CASE(c, base, 00068230);
        }
        Reset();
        g_seq = {Buf(0x44)};
        Frame(c, live, {});
        c.ecx = Buf(0x10);
        DT_CASE(c, base, 00066760);
        // a physical vertex buffer: its header allocation failing or not, the memory allocated or not
        Reset();
        g_seq = {MaybeZero(Buf(0x10))};
        Frame(c, live, {Rand(), Rand(), Rand() % 2});
        c.ecx = Buf(0x10);
        DT_CASE(c, base, 000668D0);
        Reset();
        g_seq = {Buf(0x148)};
        Frame(c, live, {Buf(0x20), Rand(), Rand()});
        DT_CASE(c, base, 00068190);
        Reset();
        g_force = true, g_force_eax = Buf(0x40);
        Frame(c, live, {Rand(), Rand(), Rand(), Rand()});
        DT_CASE(c, base, 00072C00);
        g_force = false;
        // the opaque list: n nodes (vtable, next at +4, key at +8), each drawn by its vtable's first method
        {
            Reset();
            const uint32_t n = Rand() % 5;
            std::vector<uint32_t> v;
            for (uint32_t i = 0; i < n; i++) v.push_back(FakeObj(kRet0, 0x10));
            for (uint32_t i = 0; i < n; i++) W32(v[i] + 4, i + 1 < n ? v[i + 1] : 0);
            W32(0x009025A8, Buf(0x100) + Rand() % 16);
            Frame(c, live, {n ? v[0] : 0, n, Rand()});
            DT_CASE(c, base, 00075460);
        }
        // the shader cache made, or already made
        Reset();
        g_seq = {Buf(0x2C), Rand(), Buf(0x6C)};
        Frame(c, live, {});
        c.ecx = Buf(0x14);
        W32(c.ecx, Rand() % 3 ? 0 : Rand());
        DT_CASE(c, base, 00094070);
    }
}
