// made-up cases for the functions of agent 1, round 7 (src/decomp/*: blocks "a1 round 7"): generated cases (dt::Soup)
// for those that make no calls through pointers; the same with every script interface slot these functions call
// through set to a stand-in for the others.

DT_FN(00023E00) DT_FN(00029130) DT_FN(0004F370) DT_FN(000B41A0) DT_FN(00121B10) DT_FN(00122470) DT_FN(00122600) DT_FN(00122910) DT_FN(00122B50) DT_FN(001233D0) DT_FN(001233E0) DT_FN(001235E0) DT_FN(00123C00) DT_FN(00123D70) DT_FN(00124DB0) DT_FN(00128430) DT_FN(00128FF0) DT_FN(0012F2E0) DT_FN(0012F3B0) DT_FN(0012FDB0) DT_FN(0012FE80) DT_FN(00130870) DT_FN(00130B50) DT_FN(00131AD0) DT_FN(00132120) DT_FN(00132AB0) DT_FN(00133DB0) DT_FN(00134400) DT_FN(00134EC0) DT_FN(00137230) DT_FN(00138650) DT_FN(0013AB60) DT_FN(0013C3F0) DT_FN(0013C710) DT_FN(00143A40) DT_FN(001454A0) DT_FN(0014EA50) DT_FN(0014FFD0) DT_FN(00154190) DT_FN(0015AA80) DT_FN(0015AAE0) DT_FN(0015B8D0) DT_FN(0015C390) DT_FN(0015D510) DT_FN(0016CE40) DT_FN(0016CF80) DT_FN(001723B0) DT_FN(001724D0) DT_FN(001725F0) DT_FN(001738B0) DT_FN(00173950) DT_FN(00173A00) DT_FN(00173AD0) DT_FN(00173B80) DT_FN(00178080) DT_FN(00178280) DT_FN(00179650) DT_FN(0017A2A0) DT_FN(0017AFA0)

DT_SUITE(a1_r7) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00023E00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00029130);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0004F370);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B41A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00121B10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001233D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001233E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001235E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0012F3B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00130870);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00143A40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001454A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0015D510);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001723B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001724D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001725F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001738B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00173950);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00173A00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00173AD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00173B80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00179650);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0017A2A0);
    }
}

DT_SUITE(a1_r7_ptr) {
    using namespace dt;
    X86Context c;
    const uint32_t kStand = 0x0011D640;  // a stand-in (pops nothing)
    Keep slots(0x00922150, 0xE00);
    for (uint32_t a : {0x00922168u, 0x0092216Cu, 0x00922188u, 0x0092218Cu, 0x009221A4u, 0x009221BCu}) W32(a, kStand);
    for (uint32_t a : {0x009221C0u, 0x009221C4u, 0x009221CCu, 0x009221DCu, 0x00922214u, 0x0092222Cu}) W32(a, kStand);
    for (uint32_t a : {0x00922230u, 0x00922268u, 0x00922280u, 0x00922290u, 0x009223DCu, 0x00922428u}) W32(a, kStand);
    for (uint32_t a : {0x00922444u, 0x009224C8u, 0x00922540u, 0x00922548u, 0x00922558u, 0x00922564u}) W32(a, kStand);
    for (uint32_t a : {0x00922568u, 0x00922584u, 0x00922598u, 0x009225D8u, 0x00922644u, 0x00922650u}) W32(a, kStand);
    for (uint32_t a : {0x00922684u, 0x00922688u, 0x009226F8u, 0x009227A4u, 0x009227B4u, 0x009227C0u}) W32(a, kStand);
    for (uint32_t a : {0x009228D0u, 0x009228DCu, 0x00922928u, 0x00922A78u, 0x00922AB8u, 0x00922AC0u}) W32(a, kStand);
    for (uint32_t a : {0x00922B20u, 0x00922B30u, 0x00922B88u, 0x00922B8Cu, 0x00922B90u, 0x00922B94u}) W32(a, kStand);
    for (uint32_t a : {0x00922BA0u, 0x00922DF0u, 0x00922DF4u, 0x00922E0Cu}) W32(a, kStand);
    const auto Ptrs = [] { g_seq = {Buf(0x100), Buf(0x100), Buf(0x100), Buf(0x100)}; };
    for (int k = 0; k < 60; k++) {
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00122470);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00122600);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00122910);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00122B50);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00123C00);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00123D70);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00124DB0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00128430);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00128FF0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0012F2E0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0012FDB0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0012FE80);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00130B50);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00131AD0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00132120);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00132AB0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00133DB0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00134400);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00134EC0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00137230);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00138650);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0013AB60);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0013C3F0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0013C710);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0014EA50);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0014FFD0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00154190);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0015AA80);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0015AAE0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0015B8D0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0015C390);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0016CE40);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0016CF80);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00178080);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00178280);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0017AFA0);
    }
}
