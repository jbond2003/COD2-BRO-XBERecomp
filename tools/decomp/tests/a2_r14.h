// made-up cases for a2 round 14: generated cases (dt::Soup) for each function, the script interface slots they call
// through pointed at the stand-in of 0x11D640 (its log keeps what is passed), each case cut off at a random stand-in
// call (dt::g_end_after), so a loop that ends only when its script thread is killed ends there.

 DT_FN(00168590) DT_FN(00169250) DT_FN(00169B20) DT_FN(0016F920) DT_FN(001706B0) DT_FN(00172150) DT_FN(00174D40)
DT_FN(001784C0) DT_FN(00178710) DT_FN(00178B00) DT_FN(00178CD0) DT_FN(001797D0) DT_FN(001799A0) DT_FN(00179CA0)
DT_FN(00179FA0) DT_FN(00181700) DT_FN(001818C0) DT_FN(001824D0) DT_FN(00182750) DT_FN(00182830) DT_FN(001839A0)
DT_FN(00183B30) DT_FN(00183C20) DT_FN(00183F50) DT_FN(001840B0) DT_FN(00184B90) DT_FN(0018BE00) DT_FN(0018BFC0)
DT_FN(0018C4E0) DT_FN(0018C5A0) DT_FN(0018DA20) DT_FN(0018DAD0) DT_FN(00199040) DT_FN(001992E0) DT_FN(00199630)
DT_FN(00199940) DT_FN(0019A8B0) DT_FN(0019A930) DT_FN(0019BBF0) DT_FN(0019FE80) DT_FN(0019FF70) DT_FN(001A4D30)
DT_FN(001A4F40) DT_FN(001A53E0) DT_FN(001A5940) DT_FN(001A5C90) DT_FN(001A5F10) DT_FN(001A61F0) DT_FN(001A7B70)
DT_FN(001A7D10) DT_FN(001A7EC0) DT_FN(001A8870) DT_FN(001A95A0) DT_FN(001AA670) DT_FN(001AA750) DT_FN(001AA9C0)
DT_FN(001AAD20) DT_FN(001ABE30) DT_FN(001AC9F0) DT_FN(001AEAC0) DT_FN(001B4E40) DT_FN(001B5120) DT_FN(001B60C0)
DT_FN(001B64A0) DT_FN(001B6FE0) DT_FN(001BB230) DT_FN(001BB610) DT_FN(001BE660) DT_FN(001BF490) DT_FN(001BFE70)
DT_FN(001C0130) DT_FN(001C02D0) DT_FN(001C0C10) DT_FN(001C22B0) DT_FN(001C2B40) DT_FN(001C2D10) DT_FN(001C2F70)
DT_FN(001C5790) DT_FN(001C5910) DT_FN(001C6C00) DT_FN(001C7880) DT_FN(001C9550) DT_FN(001CBAE0) DT_FN(001CCCD0)
DT_FN(001CF570) DT_FN(001D5890) DT_FN(001D6420) DT_FN(001D7A60) DT_FN(001D7D70) DT_FN(001DB300) DT_FN(001DB6C0)
DT_FN(001DBC90) DT_FN(001DBEB0)

DT_SUITE(a2_r14) {
    using namespace dt;
    X86Context c;
    Keep slots(0x00922150, 0xE00);
    const uint32_t imports[] = {
        0x00922168, 0x0092216C, 0x00922188, 0x0092218C, 0x0092219C, 0x009221A0, 0x009221A4, 0x009221C4, 0x009221DC,
        0x00922210, 0x00922214, 0x00922220, 0x0092222C, 0x00922230, 0x00922238, 0x00922240, 0x00922244, 0x00922268,
        0x0092226C, 0x00922280, 0x00922290, 0x009222DC, 0x009222F0, 0x00922358, 0x009223C4, 0x009223D0, 0x009223D4,
        0x009223D8, 0x009223DC, 0x009223FC, 0x009224C8, 0x00922520, 0x00922524, 0x00922528, 0x00922530, 0x00922540,
        0x00922550, 0x00922558, 0x0092255C, 0x00922568, 0x00922578, 0x0092257C, 0x00922580, 0x00922590, 0x009225C8,
        0x009225D8, 0x009225E0, 0x009225E4, 0x009225F0, 0x0092260C, 0x00922614, 0x0092261C, 0x00922620, 0x0092269C,
        0x009226B0, 0x009226B8, 0x009226BC, 0x009226F8, 0x00922714, 0x0092271C, 0x0092273C, 0x00922740, 0x00922748,
        0x00922750, 0x00922754, 0x0092275C, 0x00922760, 0x00922764, 0x00922768, 0x00922770, 0x00922928, 0x00922AB8,
        0x00922AC0, 0x00922B20, 0x00922B24, 0x00922B54, 0x00922B88, 0x00922B8C, 0x00922B90, 0x00922B94, 0x00922BA0,
        0x00922BE0, 0x00922C34, 0x00922C44, 0x00922C50, 0x00922D00, 0x00922D74, 0x00922DC0, 0x00922DC4, 0x00922E00,
        0x00922E0C};
    for (uint32_t s : imports) W32(s, 0x0011D640);
    // a case: the soup, a frame on it, the stand-in call that ends the run (a quarter the 38th, the last
    // the log counts: every loop of stand-in calls ends)
    const auto Setup = [&](X86Context& c) {
        Soup();
        SoupFrame(c, live);
        g_end_after = Rand() % 4 ? 1 + Rand() % 38 : 38;
    };
    for (int k = 0; k < 60; k++) {
        Setup(c), DT_CASE(c, base, 00168590);
        Setup(c), DT_CASE(c, base, 00169250);
        Setup(c), DT_CASE(c, base, 00169B20);
        Setup(c), DT_CASE(c, base, 0016F920);
        Setup(c), DT_CASE(c, base, 001706B0);
        Setup(c), DT_CASE(c, base, 00172150);
        Setup(c), DT_CASE(c, base, 00174D40);
        Setup(c), DT_CASE(c, base, 001784C0);
        Setup(c), DT_CASE(c, base, 00178710);
        Setup(c), DT_CASE(c, base, 00178B00);
        Setup(c), DT_CASE(c, base, 00178CD0);
        Setup(c), DT_CASE(c, base, 001797D0);
        Setup(c), DT_CASE(c, base, 001799A0);
        Setup(c), DT_CASE(c, base, 00179CA0);
        Setup(c), DT_CASE(c, base, 00179FA0);
        Setup(c), DT_CASE(c, base, 00181700);
        Setup(c), DT_CASE(c, base, 001818C0);
        Setup(c), DT_CASE(c, base, 001824D0);
        Setup(c), DT_CASE(c, base, 00182750);
        Setup(c), DT_CASE(c, base, 00182830);
        Setup(c), DT_CASE(c, base, 001839A0);
        Setup(c), DT_CASE(c, base, 00183B30);
        Setup(c), DT_CASE(c, base, 00183C20);
        Setup(c), DT_CASE(c, base, 00183F50);
        Setup(c), DT_CASE(c, base, 001840B0);
        Setup(c), DT_CASE(c, base, 00184B90);
        Setup(c), DT_CASE(c, base, 0018BE00);
        Setup(c), DT_CASE(c, base, 0018BFC0);
        Setup(c), DT_CASE(c, base, 0018C4E0);
        Setup(c), DT_CASE(c, base, 0018C5A0);
        Setup(c), DT_CASE(c, base, 0018DA20);
        Setup(c), DT_CASE(c, base, 0018DAD0);
        Setup(c), DT_CASE(c, base, 00199040);
        Setup(c), DT_CASE(c, base, 001992E0);
        Setup(c), DT_CASE(c, base, 00199630);
        Setup(c), DT_CASE(c, base, 00199940);
        Setup(c), DT_CASE(c, base, 0019A8B0);
        Setup(c), DT_CASE(c, base, 0019A930);
        Setup(c), DT_CASE(c, base, 0019BBF0);
        Setup(c), DT_CASE(c, base, 0019FE80);
        Setup(c), DT_CASE(c, base, 0019FF70);
        Setup(c), DT_CASE(c, base, 001A4D30);
        Setup(c), DT_CASE(c, base, 001A4F40);
        Setup(c), DT_CASE(c, base, 001A53E0);
        Setup(c), DT_CASE(c, base, 001A5940);
        Setup(c), DT_CASE(c, base, 001A5C90);
        Setup(c), DT_CASE(c, base, 001A5F10);
        Setup(c), DT_CASE(c, base, 001A61F0);
        Setup(c), DT_CASE(c, base, 001A7B70);
        Setup(c), DT_CASE(c, base, 001A7D10);
        Setup(c), DT_CASE(c, base, 001A7EC0);
        Setup(c), DT_CASE(c, base, 001A8870);
        Setup(c), DT_CASE(c, base, 001A95A0);
        Setup(c), DT_CASE(c, base, 001AA670);
        Setup(c), DT_CASE(c, base, 001AA750);
        Setup(c), DT_CASE(c, base, 001AA9C0);
        Setup(c), DT_CASE(c, base, 001AAD20);
        Setup(c), DT_CASE(c, base, 001ABE30);
        Setup(c), DT_CASE(c, base, 001AC9F0);
        Setup(c), DT_CASE(c, base, 001AEAC0);
        Setup(c), DT_CASE(c, base, 001B4E40);
        Setup(c), DT_CASE(c, base, 001B5120);
        Setup(c), DT_CASE(c, base, 001B60C0);
        Setup(c), DT_CASE(c, base, 001B64A0);
        Setup(c), DT_CASE(c, base, 001B6FE0);
        Setup(c), DT_CASE(c, base, 001BB230);
        Setup(c), DT_CASE(c, base, 001BB610);
        Setup(c), DT_CASE(c, base, 001BE660);
        Setup(c), DT_CASE(c, base, 001BF490);
        Setup(c), DT_CASE(c, base, 001BFE70);
        Setup(c), DT_CASE(c, base, 001C0130);
        Setup(c), DT_CASE(c, base, 001C02D0);
        Setup(c), DT_CASE(c, base, 001C0C10);
        Setup(c), DT_CASE(c, base, 001C22B0);
        Setup(c), DT_CASE(c, base, 001C2B40);
        Setup(c), DT_CASE(c, base, 001C2D10);
        Setup(c), DT_CASE(c, base, 001C2F70);
        Setup(c), DT_CASE(c, base, 001C5790);
        Setup(c), DT_CASE(c, base, 001C5910);
        Setup(c), DT_CASE(c, base, 001C6C00);
        Setup(c), DT_CASE(c, base, 001C7880);
        Setup(c), DT_CASE(c, base, 001C9550);
        Setup(c), DT_CASE(c, base, 001CBAE0);
        Setup(c), DT_CASE(c, base, 001CCCD0);
        Setup(c), DT_CASE(c, base, 001CF570);
        Setup(c), DT_CASE(c, base, 001D5890);
        Setup(c), DT_CASE(c, base, 001D6420);
        Setup(c), DT_CASE(c, base, 001D7A60);
        Setup(c), DT_CASE(c, base, 001D7D70);
        Setup(c), DT_CASE(c, base, 001DB300);
        Setup(c), DT_CASE(c, base, 001DB6C0);
        Setup(c), DT_CASE(c, base, 001DBC90);
        Setup(c), DT_CASE(c, base, 001DBEB0);
    }
}
