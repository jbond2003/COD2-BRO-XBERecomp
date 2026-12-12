// cases for agent 3 round 11 (ngl renderer functions: frames, scenes, fonts, text, meshes, skip lists, textures and debug draws). The functions without loops or calls through pointers get generated inputs
// (dt::Soup); the others get their made-up cases from the branch search (autotest.py, which stops a run that hangs).
DT_FN(0005E630) DT_FN(0005E760) DT_FN(0005E770) DT_FN(0005E780) DT_FN(0005E790) DT_FN(0005EB10) DT_FN(0005EBD0) DT_FN(0005F310) DT_FN(00062280)
DT_FN(000622B0) DT_FN(000622E0) DT_FN(000629A0) DT_FN(00062A70) DT_FN(00062F10) DT_FN(000632B0) DT_FN(000633D0) DT_FN(00063490) DT_FN(000634B0)
DT_FN(000634C0) DT_FN(00063550) DT_FN(00063870) DT_FN(00063C20) DT_FN(00063D60) DT_FN(00063E70) DT_FN(00063E80) DT_FN(00063EC0) DT_FN(00063ED0)
DT_FN(00063EE0) DT_FN(00063F00) DT_FN(00064140) DT_FN(00064180) DT_FN(00064200) DT_FN(00064210) DT_FN(00064220) DT_FN(000642A0) DT_FN(00064460)
DT_FN(000644A0) DT_FN(00064970) DT_FN(00064990) DT_FN(000649E0) DT_FN(000654A0) DT_FN(000654B0) DT_FN(000654C0) DT_FN(00065550) DT_FN(00065940)
DT_FN(00065A10) DT_FN(00065A30) DT_FN(00065A50) DT_FN(00065A70) DT_FN(00065A90) DT_FN(00065AC0) DT_FN(00065AF0) DT_FN(00065B20) DT_FN(00065B60)
DT_FN(00065EC0) DT_FN(00065EE0) DT_FN(00065EF0) DT_FN(00066370) DT_FN(000663D0) DT_FN(00066430) DT_FN(000665D0) DT_FN(000666B0) DT_FN(000666D0)
DT_FN(00066700) DT_FN(00066740) DT_FN(000667D0) DT_FN(000667E0) DT_FN(000667F0) DT_FN(00066800) DT_FN(00066A20) DT_FN(00066A30) DT_FN(00066B00)
DT_FN(00066B90) DT_FN(00066CB0) DT_FN(00066CF0) DT_FN(00066D30) DT_FN(00066DA0) DT_FN(00066F40) DT_FN(00067050) DT_FN(00067330) DT_FN(000673A0)
DT_FN(000673B0) DT_FN(00067400) DT_FN(00067410) DT_FN(00067420) DT_FN(00067440) DT_FN(00067490) DT_FN(00067560) DT_FN(00067590) DT_FN(000675B0)
DT_FN(00067740) DT_FN(00067770) DT_FN(00067790) DT_FN(00067850) DT_FN(00068560) DT_FN(00069AF0) DT_FN(00069B20) DT_FN(00069B40) DT_FN(00069C60)
DT_FN(00069CA0) DT_FN(00069DA0) DT_FN(00069DE0) DT_FN(00069FF0) DT_FN(0006A000) DT_FN(0006A040) DT_FN(0006A060) DT_FN(0006A080) DT_FN(0006A090)
DT_FN(0006A0D0) DT_FN(0006A2B0) DT_FN(0006A330) DT_FN(0006A4A0) DT_FN(0006A760) DT_FN(0006A870) DT_FN(0006AA20) DT_FN(0006AE50) DT_FN(0006AE70)
DT_FN(0006AFE0) DT_FN(0006B7E0) DT_FN(0006BAB0) DT_FN(0006BB50) DT_FN(0006BEF0) DT_FN(0006BF20) DT_FN(0006BF60) DT_FN(0006C000) DT_FN(0006C030)
DT_FN(0006C040) DT_FN(0006C050) DT_FN(0006C080) DT_FN(0006C270) DT_FN(0006C290) DT_FN(0006CE00) DT_FN(0006D200) DT_FN(0006D220) DT_FN(0006E900)
DT_FN(0006E950) DT_FN(0006E980) DT_FN(0006E9B0) DT_FN(0006E9C0) DT_FN(0006ECE0) DT_FN(0006EE40) DT_FN(0006EE60) DT_FN(0006EE80) DT_FN(0006EEA0)
DT_FN(0006F080) DT_FN(0006F570) DT_FN(0006FAB0) DT_FN(0006FB30)

DT_SUITE(a3_n11) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0005E630);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0005E760);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0005E770);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0005E780);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0005EB10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0005EBD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0005F310);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00062280);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000622B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000622E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000629A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00062A70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00062F10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000633D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00063490);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000634B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000634C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00063C20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00063E70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00063E80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00063EC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00063ED0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00063EE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00064140);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00064180);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00064200);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00064210);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000642A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00064460);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000644A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00064970);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00064990);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000654A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000654B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00065940);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00065A50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00065A70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00065A90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00065AC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00065AF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00065B20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00065EC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00065EE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00065EF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00066370);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000663D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00066430);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000666D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00066700);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00066740);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000667D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000667E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000667F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00066800);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00066A20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00066A30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00066CF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000673A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000673B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00067400);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00067410);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00067420);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00067440);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00067590);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00067850);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00069AF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00069B20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00069DA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00069DE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00069FF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006A000);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006A040);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006A060);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006A090);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006A0D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006A330);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006A4A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006A760);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006A870);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006AE50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006AFE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006BAB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006BEF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006BF20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006BF60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006C000);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006C030);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006C040);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006C050);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006C270);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006C290);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006CE00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006D200);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006D220);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006E900);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006E980);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006E9B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006EE40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006EE60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006EE80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006F570);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006FAB0);
    }
}
