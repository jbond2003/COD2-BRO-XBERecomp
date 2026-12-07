// made-up cases for src/decomp/g_ents_small.cpp

DT_FN(00235C20) DT_FN(00235FE0) DT_FN(002368B0) DT_FN(00236A20) DT_FN(00236A70) DT_FN(002373F0)
DT_FN(0023D040) DT_FN(00243FB0) DT_FN(00248AA0) DT_FN(0024A050) DT_FN(0024ACB0) DT_FN(0024ADD0)
DT_FN(0024B610) DT_FN(0024B620) DT_FN(0024B860) DT_FN(0024C800) DT_FN(0024DC10) DT_FN(0024F520)
DT_FN(0024FD90) DT_FN(002512B0) DT_FN(00251700) DT_FN(00252290) DT_FN(00252490) DT_FN(002524D0)

DT_SUITE(g_ents_small) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Reset();
        {
            Keep k1(0x0095F6C0, 4), k2(0x0095F6BC, 4), k3(0x00897954, 4), k4(0x0093FCD8, 4);
            W32(0x0095F6C0, MaybeZero(1));
            W32(0x0093FCD8, Buf(0x40));
            Frame(c, live, {});
            DT_CASE(c, base, 00235C20);
        }
        Frame(c, live, {});
        DT_CASE(c, base, 00235FE0);
        Frame(c, live, {Rand() % 64});
        c.ecx = Buf(0x110);
        DT_CASE(c, base, 002368B0);
        {
            Keep k1(0x008DB104, 0x14), k2(0x0095F698, 4);
            Frame(c, live, {Rand(), Rand(), Rand()});
            DT_CASE(c, base, 00236A20);
            Frame(c, live, {Rand(), Rand()});
            DT_CASE(c, base, 00236A70);
        }
        {
            Keep k1(0x0098AD64, 4);
            W32(0x0098AD64, Rand());
            Frame(c, live, {});
            DT_CASE(c, base, 002373F0);
        }
        Frame(c, live, {Buf(0x100)});
        c.eax = Buf(0x40);
        c.esi = Rand() % 64;
        DT_CASE(c, base, 0023D040);
        Frame(c, live, {Rand(), Rand(), Rand()});
        DT_CASE(c, base, 00243FB0);
        {
            const uint32_t a = Buf(8), b = Buf(8);
            WF(a + 4, OddFloat());
            WF(b + 4, OddFloat());
            if (Rand() % 3 == 0) WF(a + 4, RandF(-3e9f, 3e9f));
            Frame(c, live, {a, b});
            DT_CASE(c, base, 00248AA0);
        }
        Frame(c, live, {Rand()});
        DT_CASE(c, base, 0024A050);
        Frame(c, live, {});
        DT_CASE(c, base, 0024ACB0);
        Frame(c, live, {});
        c.eax = MaybeZero(Rand());
        c.ecx = Buf(0x300);
        W32(c.ecx + 0x240, MaybeZero(Rand()));
        DT_CASE(c, base, 0024ADD0);
        Frame(c, live, {Rand(), Rand(), Rand()});
        DT_CASE(c, base, 0024B610);
        {
            Keep k1(0x0095F59C, 8);
            W32(0x0095F5A0, Pick({0, 1, 2}));
            W32(0x0095F59C, Rand());
            Frame(c, live, {MaybeZero(Rand())});
            DT_CASE(c, base, 0024B620);
        }
        {
            Keep k1(0x0095F524, 4);
            const uint32_t list = Buf(8), inner = Buf(8);
            W32(0x0095F524, list);
            W32(list + 4, inner);
            Frame(c, live, {});
            c.eax = Buf(0x10);
            if (Rand() % 2) W32(c.eax + 8, R32(inner + 4) + 12 * (Rand() % 5000));
            DT_CASE(c, base, 0024B860);
        }
        Frame(c, live, {Buf(0x400)});
        WF(R32(c.esp + 4) + 0x148, OddFloat());
        DT_CASE(c, base, 0024C800);
        {
            Frame(c, live, {});
            c.ecx = Buf(0x300);
            c.edx = Buf(0x400);
            W32(c.ecx + 0x23C, MaybeZero(Buf(0x100)));
            if (R32(c.ecx + 0x23C)) W32(R32(c.ecx + 0x23C) + 0xC0, Rand() % 2 ? 0 : Rand());
            W32(c.ecx + 0x1A0, Rand() % 4 ? 0 : Rand());
            W32(c.edx + 0x1A0, Rand() % 4 ? 0 : Rand());
            WF(c.edx + 0x2FC, Rand() % 2 ? OddFloat() : RandF(-2, 2));
            W32(c.edx + 0x350, Pick({0, 1, 100, 0xFFFFFFFF, Rand()}));
            DT_CASE(c, base, 0024DC10);
        }
        Frame(c, live, {Buf(0x400)});
        WF(R32(c.esp + 4) + 0x384, Rand() % 2 ? OddFloat() : float(int32_t(R32(0x0098540C)) + int32_t(Rand() % 3) - 1));
        DT_CASE(c, base, 0024F520);
        Frame(c, live, {});
        c.eax = Buf(0x300);
        W32(c.eax + 0x24C, Buf(0x20));
        DT_CASE(c, base, 0024FD90);  // +1 of the info random: both paths
        {
            Keep k1(0x00985414, 4), k2(0x00986004, 4);
            W32(0x00986004, MaybeZero(1));
            Frame(c, live, {});
            DT_CASE(c, base, 002512B0);
        }
        Frame(c, live, {Buf(0x200), Rand(), Rand(), Rand(), Rand(), Rand(), Rand(), Rand(), Rand(), Rand()});
        DT_CASE(c, base, 00251700);
        Frame(c, live, {Rand(), Rand()});
        DT_CASE(c, base, 00252290);
        Frame(c, live, {Rand(), Buf(0x300)});
        DT_CASE(c, base, 00252490);
        Frame(c, live, {Rand(), Rand()});
        DT_CASE(c, base, 002524D0);
    }
}
