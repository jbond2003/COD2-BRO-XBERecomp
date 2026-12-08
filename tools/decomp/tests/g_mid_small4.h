// generated cases for src/decomp/g_mid_small4.cpp (dt::Soup: METHOD.md, "Generated cases")
// G_SetPoseFromPhysics (0x2DDF80) is left out: soup pointers near the top of the guest space make its writes wrap into
// the page past it, which the checker does not put back, so even the original against itself differs (DECOMP_OFF=1);
// its branch search (autotest.py) cases cover it.
DT_FN(002095C0) DT_FN(0020E5A0) DT_FN(00210AC0) DT_FN(0021A030) DT_FN(0021B6D0) DT_FN(0021BC00)
DT_FN(0021C700) DT_FN(0021C9D0) DT_FN(0021EBB0) DT_FN(0021F010) DT_FN(00225100) DT_FN(00249160)
DT_FN(0024B1A0) DT_FN(0024C3B0) DT_FN(0024E7A0) DT_FN(002545E0) DT_FN(00255610) DT_FN(0025A600)
DT_FN(0025AD50) DT_FN(0025BB60) DT_FN(0025C6A0) DT_FN(0025C8D0) DT_FN(0025E450) DT_FN(0025FB20)
DT_FN(00269570) DT_FN(0026A230) DT_FN(0026F6D0) DT_FN(002710E0) DT_FN(002744E0) DT_FN(002956B0)
DT_FN(002E6490)

DT_SUITE(g_mid_small4) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002095C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0020E5A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00210AC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0021A030);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0021B6D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0021BC00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0021C700);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0021C9D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0021EBB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0021F010);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00225100);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00249160);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0024B1A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0024C3B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0024E7A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002545E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00255610);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0025A600);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0025AD50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0025BB60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0025C6A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0025C8D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0025E450);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0025FB20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00269570);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0026A230);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0026F6D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002710E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002744E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002956B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002E6490);
    }
}
