// made-up cases for a2 round 4 (src/decomp/qcommon/qcommon_fs.cpp, "a2 round 4"): the field function copies, as
// in scr_fields.h (the entity test, the key table and the found value made up in turn)

DT_FN(00196960) DT_FN(001969B0) DT_FN(00196A40) DT_FN(00196A90) DT_FN(00196B20) DT_FN(00196B60) DT_FN(00196BC0)
DT_FN(00196D50) DT_FN(00196DA0) DT_FN(00196E30) DT_FN(00196FC0) DT_FN(00197020) DT_FN(00197060) DT_FN(001970C0)
DT_FN(00197100) DT_FN(00197160) DT_FN(001971A0) DT_FN(001972B0) DT_FN(001972F0) DT_FN(00197520) DT_FN(001975B0)
DT_FN(00197650) DT_FN(001976A0) DT_FN(00197730) DT_FN(00197770) DT_FN(001977D0) DT_FN(00197800) DT_FN(00197860)
DT_FN(00197890) DT_FN(001978F0) DT_FN(00197990) DT_FN(00197A30) DT_FN(00197A70) DT_FN(00197AD0) DT_FN(00197B10)
DT_FN(00197B70) DT_FN(00197BB0) DT_FN(00197C10) DT_FN(00197C50) DT_FN(00197CB0) DT_FN(00197D90) DT_FN(00197DC0)
DT_FN(00197E20) DT_FN(00197E60) DT_FN(00197EC0) DT_FN(00197F90) DT_FN(00197FF0) DT_FN(001980A0) DT_FN(001980D0)
DT_FN(00198130) DT_FN(00198170) DT_FN(001981D0) DT_FN(00198210) DT_FN(00198270) DT_FN(001982B0) DT_FN(00198310)
DT_FN(00198360) DT_FN(001983F0) DT_FN(00198430) DT_FN(00198490) DT_FN(001984D0) DT_FN(00198530) DT_FN(001985D0)
DT_FN(00198610) DT_FN(00198720) DT_FN(00198760) DT_FN(001987C0) DT_FN(001987F0) DT_FN(00198850) DT_FN(00198890)
DT_FN(001988F0) DT_FN(00198930) DT_FN(00198990) DT_FN(001A3D90) DT_FN(001A3DD0) DT_FN(001A3E70) DT_FN(001A3ED0)
DT_FN(001A3F70) DT_FN(001A4010) DT_FN(001A40B0) DT_FN(001A4150) DT_FN(001A41F0) DT_FN(001A4230) DT_FN(001A4290)
DT_FN(001A4300) DT_FN(001A4360) DT_FN(001A4400) DT_FN(001A4440) DT_FN(001A44A0) DT_FN(001B3060) DT_FN(001B3100)
DT_FN(001BBF70) DT_FN(001BC010) DT_FN(001BC0B0)

DT_SUITE(a2_r4) {
    using namespace dt;
    using namespace scr_fields_t;
    X86Context c;
    Keep k1(0x00922214, 4);
    W32(0x00922214, kPop0);
    uint32_t s = 0;
    for (int k = 0; k < 40; k++) {
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00196960);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EAC) : Bits(OddFloat()))};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 001969B0);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00196A40);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EAC) : Bits(OddFloat()))};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 00196A90);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00196B20);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EC0) : Rand())};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 00196B60);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00196BC0);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00196D50);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EAC) : Bits(OddFloat()))};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 00196DA0);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00196E30);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EB4) : Rand())};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 00196FC0);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00197020);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EB4) : Rand())};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 00197060);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001970C0);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EC0) : Rand())};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 00197100);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00197160);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EC0) : Rand())};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 001971A0);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001972B0);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EB4) : Rand())};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 001972F0);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00197520);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001975B0);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00197650);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EAC) : Bits(OddFloat()))};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 001976A0);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00197730);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EC0) : Rand())};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 00197770);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001977D0);
        Reset(), s = Buf(8), W32(s, MaybeZero(Rand())), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, s};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 00197800);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00197860);
        Reset(), s = Buf(8), W32(s, MaybeZero(Rand())), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, s};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 00197890);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001978F0);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00197990);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00197A30);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EC0) : Rand())};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 00197A70);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00197AD0);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EC0) : Rand())};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 00197B10);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00197B70);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EC0) : Rand())};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 00197BB0);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00197C10);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EC0) : Rand())};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 00197C50);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00197CB0);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00197D90);
        Reset(), s = Buf(8), W32(s, MaybeZero(Rand())), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, s};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 00197DC0);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00197E20);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EC0) : Rand())};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 00197E60);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00197EC0);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EC0) : Rand())};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 00197F90);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00197FF0);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001980A0);
        Reset(), s = Buf(8), W32(s, MaybeZero(Rand())), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, s};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 001980D0);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00198130);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EC0) : Rand())};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 00198170);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001981D0);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EC0) : Rand())};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 00198210);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00198270);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EC0) : Rand())};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 001982B0);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00198310);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EAC) : Bits(OddFloat()))};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 00198360);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001983F0);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EB4) : Rand())};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 00198430);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00198490);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EC0) : Rand())};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 001984D0);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00198530);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001985D0);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EC0) : Rand())};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 00198610);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00198720);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EC0) : Rand())};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 00198760);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001987C0);
        Reset(), s = Buf(8), W32(s, MaybeZero(Rand())), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, s};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 001987F0);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00198850);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EC0) : Rand())};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 00198890);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001988F0);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(Rand() % 2 ? R32(0x00922EB4) : Rand())};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 00198930);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 00198990);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001A3D90);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(MaybeZero(Rand()))};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 001A3DD0);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(MaybeZero(Rand()))};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 001A3E70);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001A3ED0);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001A3F70);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001A4010);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001A40B0);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001A4150);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001A41F0);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(MaybeZero(Rand()))};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 001A4230);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001A4290);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(MaybeZero(Rand()))};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 001A4300);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001A4360);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001A4400);
        Reset(), g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(MaybeZero(Rand()))};
        Frame(c, live, {Buf(8), Rand()}), DT_CASE(c, base, 001A4440);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001A44A0);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001B3060);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001B3100);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001BBF70);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001BC010);
        Reset(), g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};
        Frame(c, live, {Rand()}), DT_CASE(c, base, 001BC0B0);
    }
    (void)s;
}
