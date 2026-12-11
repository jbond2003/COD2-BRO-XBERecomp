// made-up cases for the functions of agent 1, round 5 (src/decomp/*: blocks "a1 round 5"): generated cases (dt::Soup)
// for those that make no calls through pointers; the same with every script interface slot these functions call
// through set to a stand-in for the script functions; the allocations stood in by buffers for the two that copy
// into or fill what they allocate.

DT_FN(0001D9D0) DT_FN(00022460) DT_FN(00029FF0) DT_FN(0002A910) DT_FN(00046370) DT_FN(0009FC20) DT_FN(000A0340) DT_FN(000ADC90) DT_FN(000AF120) DT_FN(000AF460) DT_FN(000AF800) DT_FN(000AFBD0) DT_FN(000B05A0) DT_FN(000B6590) DT_FN(000B7AE0) DT_FN(000B7D30) DT_FN(000B8990) DT_FN(000B9750) DT_FN(000BA020) DT_FN(000BBEA0) DT_FN(000BC170) DT_FN(000BDDD0) DT_FN(000BE080) DT_FN(000BF4F0) DT_FN(000C0CA0) DT_FN(000C17A0) DT_FN(000C1B30) DT_FN(00120630) DT_FN(00120650) DT_FN(00120750) DT_FN(00121010) DT_FN(00121360) DT_FN(00121540) DT_FN(001217B0) DT_FN(00121960) DT_FN(00121A60) DT_FN(00121EA0) DT_FN(00122AF0) DT_FN(00122D50) DT_FN(00122DC0) DT_FN(00124D40) DT_FN(0012F460) DT_FN(0012F4D0) DT_FN(0012F6C0) DT_FN(0012FE30) DT_FN(001318B0) DT_FN(00131F00) DT_FN(00133EB0) DT_FN(00134010) DT_FN(00136120) DT_FN(00136450) DT_FN(00136580) DT_FN(00136AB0) DT_FN(00139DA0) DT_FN(0013A0F0) DT_FN(0013E770) DT_FN(0013F570) DT_FN(0013F6F0) DT_FN(00142D50) DT_FN(00142EE0) DT_FN(00145D60) DT_FN(0014A670) DT_FN(0014EE50) DT_FN(00150560) DT_FN(00150720) DT_FN(001523E0) DT_FN(00152800) DT_FN(00153ED0) DT_FN(001553B0) DT_FN(001566C0) DT_FN(001567F0) DT_FN(001577D0) DT_FN(0016F650)

DT_SUITE(a1_r5) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0001D9D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00029FF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0002A910);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0009FC20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000A0340);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000ADC90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000AF120);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000AF460);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000AF800);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000AFBD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B05A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B6590);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B7AE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B7D30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B8990);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B9750);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BA020);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BBEA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BC170);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BDDD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BE080);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BF4F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000C0CA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000C17A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000C1B30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00120630);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00124D40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0012F460);
    }
}

DT_SUITE(a1_r5_ptr) {
    using namespace dt;
    X86Context c;
    const uint32_t kStand = 0x0011D640;  // a stand-in (pops nothing)
    Keep slots(0x00922150, 0xE00);
    for (uint32_t a : {0x0092216Cu, 0x00922188u, 0x009221A4u, 0x009221DCu, 0x009221E0u, 0x0092222Cu}) W32(a, kStand);
    for (uint32_t a : {0x00922238u, 0x00922268u, 0x00922290u, 0x009222F0u, 0x009222FCu, 0x009223BCu}) W32(a, kStand);
    for (uint32_t a : {0x009223C0u, 0x009223CCu, 0x00922428u, 0x00922444u, 0x009224C0u, 0x009224D8u}) W32(a, kStand);
    for (uint32_t a : {0x0092250Cu, 0x00922540u, 0x00922548u, 0x009225D4u, 0x009225D8u, 0x009225E4u}) W32(a, kStand);
    for (uint32_t a : {0x009225F0u, 0x0092261Cu, 0x009227A4u, 0x009227B8u, 0x009228D0u, 0x00922928u}) W32(a, kStand);
    for (uint32_t a : {0x00922B20u, 0x00922B24u, 0x00922B54u, 0x00922B94u, 0x00922BA0u}) W32(a, kStand);
    const auto Ptrs = [] { g_seq = {Buf(0x100), Buf(0x100), Buf(0x100), Buf(0x100)}; };
    for (int k = 0; k < 60; k++) {
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00120650);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00120750);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00121010);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00121360);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00121540);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 001217B0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00121960);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00121A60);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00121EA0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00122AF0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00122D50);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00122DC0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0012F4D0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0012F6C0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0012FE30);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 001318B0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00131F00);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00133EB0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00134010);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00136120);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00136450);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00136580);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00136AB0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00139DA0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0013A0F0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0013E770);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0013F570);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0013F6F0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00142D50);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00142EE0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00145D60);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0014A670);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0014EE50);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00150560);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00150720);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 001523E0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00152800);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00153ED0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 001553B0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 001566C0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 001567F0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 001577D0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0016F650);
    }
}

DT_SUITE(a1_r5_alloc) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        // an instance list (ecx) with a small count (+0xC, 0x80 bytes each) and its block (+0x10); the new block from
        // the allocation (0x93950, stood in) a buffer
        Soup(), SoupFrame(c, live);
        c.ecx = Buf(0x20), W32(c.ecx + 0xC, Rand() % 4), W32(c.ecx + 0x10, Buf(0x200));
        g_force = true, g_force_eax = Buf(0x200);
        DT_CASE(c, base, 00046370);
        // the tree head node from Z_Malloc (0x42C10, stood in): a buffer or null
        Soup(), SoupFrame(c, live);
        g_force_eax = Rand() % 3 ? Buf(0x30) : 0;
        DT_CASE(c, base, 00022460);
        g_force = false;
    }
}
