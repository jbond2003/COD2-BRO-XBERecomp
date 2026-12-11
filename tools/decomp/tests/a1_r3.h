// made-up cases for the functions of agent 1, round 3 (src/decomp/*: blocks "a1 round 3"): generated cases (dt::Soup)
// for those without loops over counts they read; for the rest the same soup with the counts made small (0 to 5,
// sometimes below 0) and, for those that link a record into a live list or take one from the world's pair pool,
// the list tail (0x8DD204) and the world (0x90A87C) pointed into the soup and put back after; the pools' frees
// and the hash map's erase on pools and maps of their own (a few slots, consistent index tables).

DT_FN(000144D0) DT_FN(00014AF0) DT_FN(00015BE0) DT_FN(000264D0) DT_FN(00029000) DT_FN(00029BD0) DT_FN(0002AF10) DT_FN(0002B0A0) DT_FN(0002B150) DT_FN(0002B300) DT_FN(0002B990) DT_FN(000ACF70) DT_FN(000AD040) DT_FN(000AFDE0) DT_FN(000AFFC0) DT_FN(000B1500) DT_FN(000B25D0) DT_FN(000B3360) DT_FN(000B33E0) DT_FN(000B35B0) DT_FN(000B3960) DT_FN(000B3A80) DT_FN(000B3C00) DT_FN(000B3EF0) DT_FN(000B5AE0) DT_FN(000B5B70) DT_FN(000B5C00) DT_FN(000B5C90) DT_FN(000B5D10) DT_FN(000B5DA0) DT_FN(000B5E80) DT_FN(000B5F10) DT_FN(000B6250) DT_FN(000B62D0) DT_FN(000B63F0) DT_FN(000B71D0) DT_FN(000B7260) DT_FN(000B73D0) DT_FN(000B7610) DT_FN(000B7770) DT_FN(000B9500) DT_FN(000BAA30) DT_FN(000BAC80) DT_FN(000BB280) DT_FN(000BBD30) DT_FN(000BC510) DT_FN(000BC620) DT_FN(000BC770) DT_FN(000BC880) DT_FN(000BC990) DT_FN(000BCA50) DT_FN(000BCB70) DT_FN(000BDFA0) DT_FN(000BEF70) DT_FN(000BF0B0) DT_FN(000BF330) DT_FN(000BF400) DT_FN(000BF720) DT_FN(000BF7E0) DT_FN(000BF880) DT_FN(000BF960) DT_FN(000BFB40) DT_FN(000BFD60) DT_FN(000C01E0) DT_FN(000C02C0) DT_FN(000C0540) DT_FN(000C0640) DT_FN(000C0B90) DT_FN(000C13E0) DT_FN(000C2A40) DT_FN(000C2BB0) DT_FN(0011CB70) DT_FN(00152730) DT_FN(00154100) DT_FN(001592D0) DT_FN(00159400) DT_FN(00159530) DT_FN(001596A0) DT_FN(00173320) DT_FN(001733F0) DT_FN(001734B0) DT_FN(00173580) DT_FN(00173640) DT_FN(00173710) DT_FN(001737E0) DT_FN(00174250) DT_FN(00174310) DT_FN(001743C0) DT_FN(00174480) DT_FN(00174530) DT_FN(001745F0) DT_FN(001746A0) DT_FN(00174760) DT_FN(00174F60) DT_FN(00175020) DT_FN(001750F0) DT_FN(00175270) DT_FN(0017EC50) DT_FN(0017ECE0) DT_FN(0017EDF0) DT_FN(0017F020) DT_FN(0017F230)

DT_SUITE(a1_r3) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000144D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00029BD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0002B990);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000ACF70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000AD040);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000AFDE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000AFFC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B1500);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B25D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B35B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B3960);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B3A80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B63F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B71D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B7260);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B73D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B7610);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B7770);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B9500);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BAA30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BB280);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BBD30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BC510);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BC620);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BC770);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BC880);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BC990);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BCA50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BCB70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BDFA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BEF70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BF0B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BF330);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BF400);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BF720);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BF7E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BF880);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BF960);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BFB40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BFD60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000C01E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000C02C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000C0540);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000C0640);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000C0B90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000C13E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000C2A40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000C2BB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00152730);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00154100);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001592D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00159400);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00159530);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001596A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00173320);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001733F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001734B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00173580);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00173640);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00173710);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001737E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00174250);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00174310);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001743C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00174480);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00174530);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001745F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001746A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00174760);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00174F60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00175020);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001750F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00175270);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0017EDF0);
    }
}

DT_SUITE(a1_r3_loops) {
    using namespace dt;
    X86Context c;
    Keep tail(0x008DD1F8, 0x10), world(0x0090A87C, 4);
    const auto P = [] { return g_soup + ((Rand() % 0x3000) & ~3u); };  // a pointer into the soup's start
    // a small count; NS sometimes below 0 for the counts the code tests signed (the rest walk a pointer to the end)
    const auto N = [] { return Rand() % 6; };
    const auto NS = [] { return Rand() % 8 ? Rand() % 6 : uint32_t(-int32_t(Rand() % 3)); };
    for (int k = 0; k < 60; k++) {
        // three slot lists (+0x28, +0x58, +0x88) with their counts below 10, and the number to add
        Soup(), SoupFrame(c, live), c.ecx = P();
        W32(c.ecx + 0x2C, Rand() % 6), W32(c.ecx + 0x5C, Rand() % 6), W32(c.ecx + 0x8C, Rand() % 6), W32(c.esp + 4, NS());
        DT_CASE(c, base, 000B3360);
        // the joint list (+0x58, count +0x5C)
        Soup(), SoupFrame(c, live), c.ecx = P(), W32(c.ecx + 0x5C, Rand() % 6);  // a pointer walk to the end: not below 0
        DT_CASE(c, base, 000B33E0);
        // a string array (data, capacity, count) in ecx
        Soup(), SoupFrame(c, live), c.ecx = P(), W32(c.ecx + 4, Rand() % 6), W32(c.ecx + 8, Rand() % 6);
        DT_CASE(c, base, 00015BE0);
        // the element count (the argument)
        Soup(), SoupFrame(c, live), W32(c.esp + 4, N());
        DT_CASE(c, base, 0017EC50);
        Soup(), SoupFrame(c, live), W32(c.esp + 4, N());
        DT_CASE(c, base, 0017ECE0);
        // a point list and its count
        Soup(), SoupFrame(c, live), W32(c.esp + 8, NS());
        DT_CASE(c, base, 000BAC80);
        // the ragdoll's body list (+0x28, count +0x2C)
        Soup(), SoupFrame(c, live), c.ecx = P(), W32(c.ecx + 0x2C, Rand() % 6);  // a pointer walk: not below 0
        DT_CASE(c, base, 000B3C00);
        // an array (data, capacity, count) assigned from another
        for (int f = 0; f < 2; f++) {
            Soup(), SoupFrame(c, live), c.ecx = P(), W32(c.ecx + 8, N());
            const uint32_t src = MaybeZero(P());
            W32(c.esp + 4, src);
            if (src) W32(src + 4, N()), W32(src + 8, NS());
            if (f == 0) DT_CASE(c, base, 0017F020); else DT_CASE(c, base, 0017F230);
        }
        // the string array (+0x97C, count +0x984)
        Soup(), SoupFrame(c, live), c.ecx = P(), W32(c.ecx + 0x984, Rand() % 6);  // a pointer walk: not below 0
        DT_CASE(c, base, 0011CB70);
        // a record linked onto the list whose tail is at 0x8DD204
        for (int f = 0; f < 2; f++) {
            Soup(), SoupFrame(c, live), W32(0x008DD204, P());
            if (f == 0) DT_CASE(c, base, 00029000); else DT_CASE(c, base, 000264D0);
        }
        // a pair from the world's pair tree and pool
        Soup(), SoupFrame(c, live), W32(0x0090A87C, P());
        DT_CASE(c, base, 000B62D0);
    }
}

// a pool of n slots of the size at base, the in-use list (slot pointers) and the slot-to-position table filled from
// a shuffle, count in use from 1 to n; returns an in-use slot
inline uint32_t PoolFill(uint32_t base, uint32_t used, uint32_t idx, uint32_t countAt, uint32_t size, uint32_t n) {
    using namespace dt;
    uint32_t perm[32];
    for (uint32_t i = 0; i < n; i++) perm[i] = i;
    for (uint32_t i = n; i > 1; i--) std::swap(perm[i - 1], perm[Rand() % i]);
    for (uint32_t j = 0; j < n; j++) W32(used + 4 * j, base + perm[j] * size), W32(idx + 4 * perm[j], j);
    const uint32_t count = 1 + Rand() % n;
    W32(countAt, count);
    return base + perm[Rand() % count] * size;
}

DT_SUITE(a1_r3_pools) {
    using namespace dt;
    X86Context c;
    struct P { uint32_t size; int fn; };
    // the pools with their tables behind pointers: base +0, in-use list +4, positions +8, count +0x10
    const P ptr[] = {{0x50, 0}, {0x60, 1}, {0xD0, 2}, {0x1B0, 3}, {0x1C0, 4}, {0x170, 5}, {0xF0, 6}, {0xE0, 7}, {0x30, 8}};
    for (int k = 0; k < 60; k++) {
        for (const P& p : ptr) {
            Reset();
            const uint32_t n = 1 + Rand() % 6, pool = Buf(0x20), arr = Buf(n * p.size), used = Buf(4 * n), idx = Buf(4 * n);
            W32(pool, arr), W32(pool + 4, used), W32(pool + 8, idx);
            const uint32_t slot = PoolFill(arr, used, idx, pool + 0x10, p.size, n);
            if (p.fn == 8) W32(slot + 0x2C, MaybeZero(Buf(4)));
            Frame(c, live, {slot}), c.ecx = pool;
            switch (p.fn) {
            case 0: DT_CASE(c, base, 000B5C90); break;
            case 1: DT_CASE(c, base, 000B5DA0); break;
            case 2: DT_CASE(c, base, 000B5F10); break;
            case 3: DT_CASE(c, base, 000B6250); break;
            case 4: DT_CASE(c, base, 000B5AE0); break;
            case 5: DT_CASE(c, base, 000B5B70); break;
            case 6: DT_CASE(c, base, 000B5D10); break;
            case 7: DT_CASE(c, base, 000B5E80); break;
            default: DT_CASE(c, base, 000B5C00); break;
            }
        }
        // the pools with their tables inline: (base, count, in-use list, positions) offsets, slot size, slots, the
        // register the slot goes in
        {
            Reset();
            const uint32_t n = 1 + Rand() % 6, pool = Buf(0x1960), arr = Buf(n * 0xD0);
            W32(pool + 0x1950, arr);
            const uint32_t slot = PoolFill(arr, pool + 0x1860, pool + 0x18D8, pool + 0x1954, 0xD0, n);
            Frame(c, live, {}), c.ecx = pool, c.eax = slot;
            DT_CASE(c, base, 0002B150);
        }
        {
            Reset();
            const uint32_t n = 1 + Rand() % 5, pool = Buf(0xAD0), arr = Buf(n * 0x220);
            W32(pool + 0xAC8, arr);
            const uint32_t slot = PoolFill(arr, pool + 0xAA0, pool + 0xAB4, pool + 0xACC, 0x220, n);
            Frame(c, live, {}), c.ecx = pool, c.eax = slot;
            DT_CASE(c, base, 0002B300);
        }
        {
            Reset();
            const uint32_t n = 1 + Rand() % 6, pool = Buf(0x380), arr = Buf(n * 0x50);
            W32(pool + 0x370, arr);
            const uint32_t slot = PoolFill(arr, pool + 0x320, pool + 0x348, pool + 0x374, 0x50, n);
            Frame(c, live, {Rand()}), c.ecx = pool, c.edx = slot;
            DT_CASE(c, base, 000B3EF0);
        }
        {
            Reset();
            const uint32_t n = 1 + Rand() % 6, pool = Buf(0xC40), arr = Buf(n * 0x130);
            W32(pool + 0xC30, arr);
            const uint32_t slot = PoolFill(arr, pool + 0xBE0, pool + 0xC08, pool + 0xC34, 0x130, n);
            Frame(c, live, {}), c.ecx = pool, c.eax = slot;
            DT_CASE(c, base, 0002AF10);
        }
        {
            Reset();
            const uint32_t n = 1 + Rand() % 6, pool = Buf(0xB020), arr = Buf(n * 0x1CA8);
            W32(pool + 0xB010, arr);
            const uint32_t slot = PoolFill(arr, pool + 0xAFE0, pool + 0xAFF8, pool + 0xB014, 0x1CA8, n);
            Frame(c, live, {}), c.ecx = pool, c.eax = slot;
            DT_CASE(c, base, 0002B0A0);
        }
        // an integer hash map (edi): a ring of nodes (next +0, prev +4, key +8) through the end node (+8), buckets
        // (+0x14) of nodes, the mask (+0x20) and the buckets in use (+0x24); erase a node (or the end), the next to ebx
        {
            Reset();
            const uint32_t m = 1 + Rand() % 5, end = Buf(12), map = Buf(0x30);
            uint32_t nodes[8];
            nodes[0] = end;
            for (uint32_t i = 1; i <= m; i++) nodes[i] = Buf(12), W32(nodes[i] + 8, Rand() % 2 ? Rand() % 16 : Rand());
            for (uint32_t i = 0; i <= m; i++) W32(nodes[i], nodes[(i + 1) % (m + 1)]), W32(nodes[(i + 1) % (m + 1)] + 4, nodes[i]);
            const uint32_t mask = (1u << (Rand() % 4)) - 1, nb = 1 + Rand() % (mask + 1), buckets = Buf(4 * (mask + 2));
            for (uint32_t i = 0; i <= mask + 1; i++) W32(buckets + 4 * i, nodes[Rand() % (m + 1)]);
            W32(map + 8, end), W32(map + 0xC, m), W32(map + 0x14, buckets), W32(map + 0x20, mask), W32(map + 0x24, nb);
            Frame(c, live, {nodes[Rand() % (m + 1)]}), c.edi = map, c.ebx = Buf(4);
            DT_CASE(c, base, 00014AF0);
        }
    }
}
