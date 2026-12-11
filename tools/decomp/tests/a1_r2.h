// made-up cases for the functions of agent 1, round 2 (src/decomp/*: blocks "a1 round 2"): generated cases (dt::Soup)
// for those without loops over what they read or calls through pointers; the same with the pointers a stand-in
// for the calls through the script interface (0x922214, 0x922B90, 0x922B94, 0x922928, 0x92216C) and the path node
// field callback (0x8D20E8, also 0); cases of their own for the loops over a counted table (a count 0 to 5, sometimes
// 0 or below) and for a functor's function (+4).

DT_FN(00015ED0) DT_FN(00016010) DT_FN(00016150) DT_FN(00016290) DT_FN(000163D0) DT_FN(00016690) DT_FN(00016700) DT_FN(00016770) DT_FN(000167E0) DT_FN(00016850) DT_FN(00016AA0) DT_FN(00016B20) DT_FN(0001B7B0) DT_FN(00028F60) DT_FN(00028FB0) DT_FN(00029CE0) DT_FN(00029D50) DT_FN(00029DA0) DT_FN(0002A5D0) DT_FN(0002AD30) DT_FN(0002ADE0) DT_FN(0002AE40) DT_FN(0002AEC0) DT_FN(0002B3A0) DT_FN(0002B500) DT_FN(000ACD00) DT_FN(000ACD80) DT_FN(000B31F0) DT_FN(000B3240) DT_FN(000B3300) DT_FN(000B3640) DT_FN(000B3690) DT_FN(000B36E0) DT_FN(000B38D0) DT_FN(000B3F90) DT_FN(000B4860) DT_FN(000B4B40) DT_FN(000B59C0) DT_FN(000B5A00) DT_FN(000B5A50) DT_FN(000B5FE0) DT_FN(000B6040) DT_FN(000B6510) DT_FN(000B7370) DT_FN(000B74F0) DT_FN(000B7580) DT_FN(000B75D0) DT_FN(000B8810) DT_FN(000B8BA0) DT_FN(000B8C00) DT_FN(000B8CB0) DT_FN(000B92A0) DT_FN(000B9340) DT_FN(000B9460) DT_FN(000B95C0) DT_FN(000BA9D0) DT_FN(000BBCE0) DT_FN(000BBDE0) DT_FN(000BC710) DT_FN(000BCC60) DT_FN(000BEE70) DT_FN(000BEF00) DT_FN(000BF4B0) DT_FN(000BFA50) DT_FN(000BFAD0) DT_FN(000BFF80) DT_FN(000C2D10) DT_FN(001285E0) DT_FN(001296E0) DT_FN(00146450) DT_FN(001464F0) DT_FN(00146590) DT_FN(00146630) DT_FN(001466D0) DT_FN(00146770) DT_FN(00146810) DT_FN(001468B0) DT_FN(00146950) DT_FN(00146A90) DT_FN(00146BD0) DT_FN(00146C70) DT_FN(00146D10) DT_FN(00146DB0) DT_FN(00146E50) DT_FN(00146EF0) DT_FN(00146F90) DT_FN(0014ED10) DT_FN(001504E0) DT_FN(00167340) DT_FN(0017A490) DT_FN(0017A510) DT_FN(0017AE10) DT_FN(0017B410) DT_FN(0017B5C0) DT_FN(0017C100) DT_FN(0017C200) DT_FN(0017C330) DT_FN(0017C460) DT_FN(0017C590) DT_FN(0017C8D0) DT_FN(0017C940) DT_FN(0017C9C0) DT_FN(0017E3E0) DT_FN(0017EB20) DT_FN(0017EB90) DT_FN(0017F9C0) DT_FN(0017FED0)

DT_SUITE(a1_r2) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00016AA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00016B20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00028F60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00028FB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00029CE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00029D50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00029DA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0002AD30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0002ADE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0002AE40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0002AEC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0002B3A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0002B500);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000ACD00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000ACD80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B31F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B3240);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B3300);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B38D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B4860);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B4B40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B5FE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B6040);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B6510);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B7370);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B74F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B7580);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B75D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B8810);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B8BA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B8C00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B8CB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B92A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B9340);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B9460);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B95C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BA9D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BBCE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BBDE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BC710);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BCC60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BEE70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BEF00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BFA50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BFAD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BFF80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000C2D10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001285E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0017A490);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0017C100);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0017C200);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0017C330);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0017C460);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0017C590);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0017C8D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0017C940);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0017C9C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0017E3E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0017EB20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0017EB90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0017F9C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0017FED0);
    }
}

DT_SUITE(a1_r2_ptr) {
    using namespace dt;
    X86Context c;
    const uint32_t kStand = 0x0011D640;  // a stand-in (pops nothing)
    Keep slots(0x00922150, 0xE00), cb(0x008D20E8, 4);
    for (uint32_t a : {0x00922214u, 0x00922B90u, 0x00922B94u, 0x00922928u, 0x0092216Cu}) W32(a, kStand);
    const auto Ptrs = [] { g_seq = {Buf(0x100), Buf(0x100), Buf(0x100), Buf(0x100)}; };
    for (int k = 0; k < 60; k++) {
        W32(0x008D20E8, Rand() % 2 ? kStand : 0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00015ED0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00016010);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00016150);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00016290);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 000163D0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00016690);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00016700);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00016770);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 000167E0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00016850);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 001296E0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00146450);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 001464F0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00146590);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00146630);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 001466D0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00146770);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00146810);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 001468B0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00146950);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00146A90);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00146BD0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00146C70);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00146D10);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00146DB0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00146E50);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00146EF0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00146F90);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0014ED10);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 001504E0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00167340);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0017AE10);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0017B410);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0017B5C0);
        {
            Reset();
            const uint32_t obj = Buf(0x40);
            W32(obj + 4, kStand);
            Frame(c, live, {});
            c.ecx = obj;
            DT_CASE(c, base, 0017A510);
        }
    }
}

DT_SUITE(a1_r2_loops) {
    using namespace dt;
    X86Context c;
    const uint32_t kStand = 0x0011D640;
    Keep cb(0x0090A850, 8);
    W32(0x0090A850, kStand), W32(0x0090A854, kStand);
    const auto Count = []() -> uint32_t { return Rand() % 5 == 0 ? Pick({0u, 0xFFFFFFFFu, 0x80000000u}) : Rand() % 6; };
    // a table of n pointers to blocks of sz bytes (some 0 when holes)
    const auto Table = [](uint32_t n, uint32_t sz, bool holes) {
        const uint32_t t = Buf(4 * n + 4);
        for (uint32_t i = 0; i < n; i++) W32(t + 4 * i, holes ? MaybeZero(Buf(sz)) : Buf(sz));
        return t;
    };
    for (int k = 0; k < 100; k++) {
        for (int f = 0; f < 2; f++) {  // a tree rotation: the link (argument) to a node whose both children are nodes
            Reset();                    // (+0 left, +4 right, +8 a signed weight), theirs set or 0
            const auto Node = [] {
                const uint32_t n = Buf(16);
                W32(n, MaybeZero(Buf(16))), W32(n + 4, MaybeZero(Buf(16))), W32(n + 8, Rand() % 9 - 4);
                return n;
            };
            const uint32_t link = Buf(4), x = Buf(16);
            W32(x, Node()), W32(x + 4, Node()), W32(x + 8, Rand() % 9 - 4), W32(link, x);
            Frame(c, live, {link});
            if (f == 0) DT_CASE(c, base, 000B5A00);
            else DT_CASE(c, base, 000B5A50);
        }
        {  // a pool of 0xD0-byte constraints: blocks +0, pointer table +4, index table +8, count +0xC
            Reset();
            const uint32_t obj = Buf(0x20), n = Count(), m = n < 6 ? n : 0;
            W32(obj, Buf(0xD0 * m + 4)), W32(obj + 4, Buf(4 * m + 4)), W32(obj + 8, Buf(4 * m + 4)), W32(obj + 0xC, n);
            Frame(c, live, {}), c.ecx = obj, DT_CASE(c, base, 000B59C0);
        }
        {  // a pool of 0x30 constraints: table +4 of blocks whose +0x2C back pointer is set or not, count +0x10
            Reset();
            const uint32_t obj = Buf(0x20), n = Count(), m = n < 6 ? n : 0, t = Table(m, 0x40, false);
            for (uint32_t i = 0; i < m; i++) W32(R32(t + 4 * i) + 0x2C, MaybeZero(Buf(8)));
            W32(obj + 4, t), W32(obj + 0x10, n);
            Frame(c, live, {}), c.ecx = obj, DT_CASE(c, base, 000BF4B0);
        }
        {  // a capsule: +0x124 its body, spheres at +0x80 (0x40 each), count +0x84
            Reset();
            const uint32_t obj = Buf(0x140), n = Rand() % 6;
            W32(obj + 0x124, Buf(0x100)), W32(obj + 0x80, Buf(0x40 * n + 4)), W32(obj + 0x84, n);
            Frame(c, live, {obj}), DT_CASE(c, base, 0002A5D0);
        }
        {  // a ragdoll's objects (+0xB8, count +0xBC, some unset) and the argument found in them or not
            Reset();
            const uint32_t obj = Buf(0x100), n = Rand() % 11, t = Table(n, 0x10, true);
            W32(obj + 0xB8, t), W32(obj + 0xBC, Rand() % 6 ? n : Count());
            Frame(c, live, {}), c.ecx = obj, DT_CASE(c, base, 000B3640);
            const uint32_t arg = n && Rand() % 2 ? R32(t + 4 * (Rand() % n)) : Rand();
            W32(obj + 0xBC, n);
            Frame(c, live, {arg}), c.ecx = obj, DT_CASE(c, base, 000B3F90);
        }
        for (int f = 0; f < 2; f++) {  // a ragdoll's bones (+0x410, count +0x464), each with a body index (+0x44) into +0x28
            Reset();
            const uint32_t obj = Buf(0x480), n = Rand() % 8, bodies = Table(8, 0x20, true);
            for (uint32_t i = 0; i < n; i++) {
                const uint32_t b = Buf(0x50);
                W32(b + 0x44, Rand() % 8);
                W32(obj + 0x410 + 4 * i, b);
            }
            W32(obj + 0x464, n), W32(obj + 0x28, bodies);
            Frame(c, live, {}), c.ecx = obj;
            if (f == 0) DT_CASE(c, base, 000B3690);
            else DT_CASE(c, base, 000B36E0);
        }
        {  // a script string array: data +0, count +8 (data unset sometimes)
            Reset();
            const uint32_t obj = Buf(0x10), n = Rand() % 6;
            W32(obj, Rand() % 4 ? Buf(4 * n + 4) : 0), W32(obj + 8, n);
            g_seq = {Rand() % 2};
            Frame(c, live, {}), c.ecx = obj, DT_CASE(c, base, 0001B7B0);
        }
    }
}
