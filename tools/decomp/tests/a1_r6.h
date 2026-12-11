// made-up cases for the functions of agent 1, round 6 (src/decomp/*: blocks "a1 round 6"): generated cases (dt::Soup)
// for those that make no calls through pointers; the same with every script interface slot these functions call
// through set to a stand-in for the others.

DT_FN(0011BAC0) DT_FN(0011CE10) DT_FN(00120890) DT_FN(00121CC0) DT_FN(00124790) DT_FN(001250A0) DT_FN(001258A0) DT_FN(0012FA80) DT_FN(0012FF60) DT_FN(00132490) DT_FN(001346F0) DT_FN(00139F30) DT_FN(0013B200) DT_FN(0013C530) DT_FN(0013CC90) DT_FN(0013D2E0) DT_FN(0013D650) DT_FN(0013DC30) DT_FN(0013DFE0) DT_FN(0013E900) DT_FN(0013EBC0) DT_FN(0013F190) DT_FN(00143870) DT_FN(00145310) DT_FN(00145AC0) DT_FN(001471F0) DT_FN(001478F0) DT_FN(00149F60) DT_FN(0014A6D0) DT_FN(0014CA20) DT_FN(0014CBF0) DT_FN(00150CA0) DT_FN(00150F50) DT_FN(00157E60) DT_FN(0015AD70) DT_FN(0015B3B0) DT_FN(0015C120) DT_FN(0015F380) DT_FN(001609F0) DT_FN(001655F0) DT_FN(00165D30) DT_FN(00166620) DT_FN(001668E0) DT_FN(00166B70) DT_FN(00166D90) DT_FN(00166FF0) DT_FN(001673C0) DT_FN(001676F0) DT_FN(001679B0) DT_FN(00167BD0) DT_FN(00167DC0) DT_FN(00168050) DT_FN(00169810) DT_FN(0016AA90) DT_FN(0016C7C0) DT_FN(0016CB40) DT_FN(00170200) DT_FN(001754B0)

DT_SUITE(a1_r6) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0011BAC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0011CE10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00124790);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001754B0);
    }
}

DT_SUITE(a1_r6_ptr) {
    using namespace dt;
    X86Context c;
    const uint32_t kStand = 0x0011D640;  // a stand-in (pops nothing)
    Keep slots(0x00922150, 0xE00);
    for (uint32_t a : {0x0092216Cu, 0x00922188u, 0x009221A4u, 0x009221C0u, 0x009221C4u, 0x009221DCu}) W32(a, kStand);
    for (uint32_t a : {0x009221E0u, 0x00922210u, 0x00922214u, 0x0092222Cu, 0x00922230u, 0x00922234u}) W32(a, kStand);
    for (uint32_t a : {0x00922238u, 0x00922260u, 0x00922264u, 0x00922268u, 0x0092226Cu, 0x00922278u}) W32(a, kStand);
    for (uint32_t a : {0x0092227Cu, 0x00922280u, 0x00922284u, 0x00922290u, 0x009222DCu, 0x009222E4u}) W32(a, kStand);
    for (uint32_t a : {0x009222F0u, 0x009222FCu, 0x00922300u, 0x00922348u, 0x0092234Cu, 0x009223A8u}) W32(a, kStand);
    for (uint32_t a : {0x009223C4u, 0x00922428u, 0x00922438u, 0x00922444u, 0x00922484u, 0x0092248Cu}) W32(a, kStand);
    for (uint32_t a : {0x0092249Cu, 0x009224C0u, 0x009224C8u, 0x009224D0u, 0x009224F4u, 0x009224FCu}) W32(a, kStand);
    for (uint32_t a : {0x0092250Cu, 0x00922520u, 0x00922524u, 0x00922530u, 0x00922540u, 0x00922548u}) W32(a, kStand);
    for (uint32_t a : {0x00922558u, 0x00922568u, 0x00922570u, 0x009225A0u, 0x009225A4u, 0x009225B8u}) W32(a, kStand);
    for (uint32_t a : {0x009225F0u, 0x0092260Cu, 0x00922610u, 0x0092261Cu, 0x00922620u, 0x00922624u}) W32(a, kStand);
    for (uint32_t a : {0x0092262Cu, 0x00922688u, 0x009226F8u, 0x00922710u, 0x00922820u, 0x00922824u}) W32(a, kStand);
    for (uint32_t a : {0x00922828u, 0x0092287Cu, 0x00922880u, 0x00922890u, 0x0092289Cu, 0x009228A4u}) W32(a, kStand);
    for (uint32_t a : {0x009228B0u, 0x009228D0u, 0x009228DCu, 0x009228E8u, 0x009228ECu, 0x00922900u}) W32(a, kStand);
    for (uint32_t a : {0x0092290Cu, 0x0092291Cu, 0x00922928u, 0x00922A48u, 0x00922A50u, 0x00922A58u}) W32(a, kStand);
    for (uint32_t a : {0x00922A60u, 0x00922A68u, 0x00922A70u, 0x00922A78u, 0x00922B20u, 0x00922B24u}) W32(a, kStand);
    for (uint32_t a : {0x00922B38u, 0x00922B54u, 0x00922B90u, 0x00922B94u, 0x00922BA0u, 0x00922BA4u}) W32(a, kStand);
    for (uint32_t a : {0x00922BE0u, 0x00922C1Cu, 0x00922C34u, 0x00922C44u, 0x00922D30u, 0x00922D94u}) W32(a, kStand);
    const auto Ptrs = [] { g_seq = {Buf(0x100), Buf(0x100), Buf(0x100), Buf(0x100)}; };
    for (int k = 0; k < 60; k++) {
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00120890);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00121CC0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 001250A0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 001258A0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0012FA80);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0012FF60);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00132490);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 001346F0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00139F30);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0013B200);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0013C530);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0013CC90);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0013D2E0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0013D650);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0013DC30);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0013DFE0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0013E900);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0013EBC0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0013F190);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00143870);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00145310);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00145AC0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 001471F0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 001478F0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00149F60);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0014A6D0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0014CA20);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0014CBF0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00150CA0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00150F50);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00157E60);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0015AD70);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0015B3B0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0015C120);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0015F380);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 001609F0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 001655F0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00165D30);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00166620);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 001668E0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00166B70);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00166D90);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00166FF0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 001673C0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 001676F0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 001679B0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00167BD0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00167DC0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00168050);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00169810);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0016AA90);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0016C7C0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0016CB40);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00170200);
    }
}
