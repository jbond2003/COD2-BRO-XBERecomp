// made-up cases for a2 round 6 (src/decomp/script/g_script.cpp, "a2 round 6"): generated cases (dt::Soup) for each,
// with the script import slots the functions call through pointed at the stand-in of 0x11D640 (its log keeps what is
// passed, g_seq gives results); hand cases for the functions with loops: the weapon table search (a made-up table at
// [0x922efc]+0x130 holding the weapon or not), the keyed list (a made-up list at [0x922ef8]+0x50 holding the pair,
// the key only or neither), the wait on 0x9236dc (0, so the loop ends) and the debug cvar wait (the time import's
// results in turn, so the loop runs a few times).

DT_FN(00180310) DT_FN(00180820) DT_FN(00180A10) DT_FN(00180AA0) DT_FN(00181170) DT_FN(00181250) DT_FN(001812D0)
DT_FN(00181350) DT_FN(00181610) DT_FN(001817B0) DT_FN(00181810) DT_FN(001819C0) DT_FN(00181BC0) DT_FN(00181F20)
DT_FN(001821F0) DT_FN(001822E0) DT_FN(00182670) DT_FN(00183170) DT_FN(00183220) DT_FN(00183310) DT_FN(00183370)
DT_FN(001833D0) DT_FN(00183430) DT_FN(001835B0) DT_FN(00183810) DT_FN(00183930) DT_FN(00183EA0) DT_FN(00184390)
DT_FN(0018BA10) DT_FN(0018BF00) DT_FN(0018BFF0) DT_FN(0018C0B0) DT_FN(0018C430) DT_FN(0018C540) DT_FN(0018C5F0)
DT_FN(0018C6A0) DT_FN(0018C710) DT_FN(0018CE00) DT_FN(0018CEF0) DT_FN(0018D660) DT_FN(0018D750) DT_FN(0018D840)
DT_FN(0018DA70) DT_FN(0018E100) DT_FN(0018E1B0) DT_FN(0018E220) DT_FN(0018E2B0) DT_FN(0018E4B0) DT_FN(0018E690)
DT_FN(0018E9B0) DT_FN(0018EC20) DT_FN(0018EF30) DT_FN(0018F5A0) DT_FN(0018F650) DT_FN(001912E0) DT_FN(00191800)
DT_FN(00192140) DT_FN(00192A20) DT_FN(00193040) DT_FN(001931D0) DT_FN(00193620) DT_FN(001938E0) DT_FN(00193F20)
DT_FN(001943B0) DT_FN(001949D0) DT_FN(001950F0) DT_FN(00195E70) DT_FN(00195EC0) DT_FN(001964E0) DT_FN(00196C10)
DT_FN(00196ED0) DT_FN(00196F20) DT_FN(00197200) DT_FN(00197250) DT_FN(00197350) DT_FN(001974C0) DT_FN(00198030)
DT_FN(00198670) DT_FN(001986C0) DT_FN(001989D0) DT_FN(00198A80) DT_FN(00199B50) DT_FN(0019B050) DT_FN(0019B940)
DT_FN(0019B990) DT_FN(0019BA00) DT_FN(0019BB60) DT_FN(0019C660) DT_FN(0019CE50) DT_FN(0019CEB0) DT_FN(0019CF40)
DT_FN(0019D460) DT_FN(0019D7B0) DT_FN(0019E120) DT_FN(0019E260) DT_FN(0019E2D0) DT_FN(0019F320) DT_FN(0019F6F0)
DT_FN(0019F9D0) DT_FN(001A0DC0) DT_FN(001A10C0) DT_FN(001A1140) DT_FN(001A27D0) DT_FN(001ABB00) DT_FN(001ABC70)
DT_FN(001ABD00) DT_FN(001ABD90) DT_FN(001AC400) DT_FN(001ACAE0) DT_FN(001AECA0) DT_FN(001B3090) DT_FN(001B3130)
DT_FN(001B5880) DT_FN(001B6020) DT_FN(001B7180) DT_FN(001B7BC0) DT_FN(001B9950) DT_FN(001BA4E0) DT_FN(001BA930)
DT_FN(001BBFA0) DT_FN(001BC040) DT_FN(001BC0E0) DT_FN(001C29C0) DT_FN(001C2AA0) DT_FN(001C2EB0) DT_FN(001C3F10)
DT_FN(001C3FA0) DT_FN(001C4030) DT_FN(001C40F0) DT_FN(001C5BF0) DT_FN(001C6BA0) DT_FN(001C7600) DT_FN(001CA3C0)

DT_SUITE(a2_r6) {
    using namespace dt;
    X86Context c;
    Keep slots(0x00922150, 0xE00);
    Keep important(0x009236DC, 4);
    const uint32_t kSeq = 0x0011D640;
    const uint32_t imports[] = {
        0x00922188, 0x009221A4, 0x009221AC, 0x009221BC, 0x009221C0, 0x00922210, 0x00922214,
        0x00922224, 0x0092222C, 0x00922230, 0x00922290, 0x009222DC, 0x00922308, 0x0092230C,
        0x00922314, 0x009223C4, 0x00922540, 0x0092255C, 0x00922574, 0x00922584, 0x00922590,
        0x009225C8, 0x009225D8, 0x009225E0, 0x009225E4, 0x00922600, 0x0092260C, 0x0092261C,
        0x00922624, 0x00922640, 0x009226B0, 0x009226B8, 0x009226BC, 0x009226CC, 0x00922714,
        0x00922740, 0x00922748, 0x00922958, 0x00922968, 0x009229E0, 0x00922AA8, 0x00922AB8,
        0x00922AC0, 0x00922AC8, 0x00922B20, 0x00922B24, 0x00922B30, 0x00922B90, 0x00922B94,
        0x00922C88, 0x00922C8C, 0x00922D30, 0x00922DC0, 0x00922DF0, 0x00922DF4, 0x00922E2C};
    for (uint32_t s : imports) W32(s, kSeq);
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00180310);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00180820);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00180A10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00180AA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00181170);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00181250);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001812D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00181350);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00181610);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001817B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00181810);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001819C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00181BC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00181F20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001821F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001822E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00182670);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183170);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183220);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183310);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183370);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001833D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183430);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001835B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183810);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183930);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183EA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00184390);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018BA10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018BFF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018C0B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018C430);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018C540);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018C5F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018C6A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018C710);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018CE00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018CEF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018D660);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018D750);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018D840);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018DA70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018E100);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018E1B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018E220);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018E2B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018E4B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018E690);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018E9B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018EC20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018EF30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018F5A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018F650);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001912E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00191800);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00192140);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00192A20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00193040);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001931D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00193620);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001938E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00193F20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001943B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001949D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001950F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00195E70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00195EC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001964E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00196C10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00196ED0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00196F20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00197200);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00197250);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00197350);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001974C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00198030);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00198670);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001986C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001989D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00198A80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019B050);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019B940);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019B990);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019BA00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019BB60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019C660);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019CE50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019CF40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019D460);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019D7B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019E120);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019E260);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019E2D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019F320);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019F6F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019F9D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A0DC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A27D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001ABB00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001ABC70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001ABD00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001ABD90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001AC400);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001ACAE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001AECA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B3090);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B3130);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B5880);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B6020);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B7180);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B7BC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B9950);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001BA4E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001BA930);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001BBFA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001BC040);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001BC0E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C29C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C2AA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C2EB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C3F10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C3FA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C4030);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C40F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C5BF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C6BA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C7600);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001CA3C0);
        // the wait on 0x9236dc: 0, so the loop ends (the stand-in leaves it)
        W32(0x009236DC, 0), Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019CEB0);
        // the debug cvar wait: the string compare true or not, the time in turn below and past the end
        {
            Soup(), SoupFrame(c, live);
            const uint32_t t0 = Rand() % 100000;
            g_seq = {Rand(), Pick({0u, 1u}), Rand(), t0, t0 + Pick({1000u, 3000u, 5000u}), Rand(),
                     t0 + Pick({2999u, 3000u, 3001u, 50000u}), Rand(), t0 + 4000};
            DT_CASE(c, base, 0018BF00);
            g_seq.clear();
        }
        // the weapon table: n entries of 0x18 bytes, the weapon (the import's second result) among them or not, the
        // first result the undefined int or not
        for (int f = 0; f < 2; f++) {
            Soup(), SoupFrame(c, live);
            const uint32_t n = Rand() % 5, tbl = Buf(0x200), ent = Buf(0x20 + n * 0x18);
            const uint32_t key = Rand();
            for (uint32_t i = 0; i < n; i++) W32(ent + i * 0x18, Pick({key, Rand()}));
            W32(tbl + 0x130, ent), W32(tbl + 0x138, n), W32(0x00922EFC, tbl);
            g_seq = {Pick({R32(0x00922EB4), Rand(), Rand()}), Pick({key, Rand()})};
            if (f == 0) DT_CASE(c, base, 001A10C0);
            else DT_CASE(c, base, 001A1140);
            g_seq.clear();
        }
        // the keyed list: n entries of 12 bytes (+0 the key, +8 the entity; the arguments entity, key), the pair
        // there, the key only or neither
        {
            Soup(), SoupFrame(c, live);
            const uint32_t n = Rand() % 5, lvl = Buf(0x80), ent = Buf(0x10 + n * 12);
            const uint32_t key = Rand(), e = Rand();
            for (uint32_t i = 0; i < n; i++)
                W32(ent + i * 12, Pick({key, Rand()})), W32(ent + i * 12 + 8, Pick({e, Rand()}));
            W32(lvl + 0x50, ent), W32(lvl + 0x58, n), W32(0x00922EF8, lvl);
            W32(c.esp + 4, e), W32(c.esp + 8, key);
            DT_CASE(c, base, 00199B50);
        }
    }
}
