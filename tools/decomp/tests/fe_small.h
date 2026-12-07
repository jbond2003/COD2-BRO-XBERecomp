// made-up cases for src/decomp/fe_small.cpp: the objects are made-up blocks whose vtables point at stand-ins that pop
// what the game's callee pops (ret N)

DT_FN(00011050) DT_FN(00011270) DT_FN(00011300) DT_FN(00011330) DT_FN(00011380) DT_FN(000113A0) DT_FN(000113C0)
DT_FN(000114B0) DT_FN(00011530) DT_FN(00011580) DT_FN(000115A0) DT_FN(000115C0) DT_FN(00011610) DT_FN(00011640)
DT_FN(00011650) DT_FN(00011690) DT_FN(000116A0) DT_FN(00011750) DT_FN(00011760) DT_FN(000118C0) DT_FN(00011940)
DT_FN(00011A20) DT_FN(00011A30) DT_FN(00011A50) DT_FN(00011A60) DT_FN(00011C00) DT_FN(00011C10) DT_FN(00011C40)
DT_FN(00011C60) DT_FN(00011C70) DT_FN(00011CC0) DT_FN(00011D30) DT_FN(00011D60) DT_FN(00011D80) DT_FN(00011DD0)
DT_FN(00011DE0) DT_FN(00011E00) DT_FN(00011E30) DT_FN(00011EC0) DT_FN(00011EE0) DT_FN(00011F10) DT_FN(00011F20)
DT_FN(00011F30) DT_FN(00011F70) DT_FN(00011F80) DT_FN(00011FB0) DT_FN(00012120) DT_FN(00012F10) DT_FN(000142A0)
DT_FN(000148A0) DT_FN(00014B70) DT_FN(00301640) DT_FN(003039E0) DT_FN(00306FD0) DT_FN(0030CFB0) DT_FN(0030E770)
DT_FN(0030F090) DT_FN(0030F0B0) DT_FN(0030FBD0) DT_FN(00311AB0) DT_FN(00313D10) DT_FN(00314AE0) DT_FN(00315310)
DT_FN(00315520) DT_FN(003159A0) DT_FN(003184A0) DT_FN(00318590) DT_FN(00318810) DT_FN(00318AE0) DT_FN(0031ED00)
DT_FN(0031EDC0) DT_FN(0031F8B0) DT_FN(003242E0) DT_FN(00329FA0)

namespace fe_small_t {
// stand-ins to put in vtable slots, by what they pop past the return address
constexpr uint32_t kPop0 = 0x0002AFB0, kPop4 = 0x000B34A0, kPop8 = 0x002185C0, kPop14 = 0x000DD538;
// an object whose vtable's every slot is the pop-0 stand-in, with the slots given set to others
inline uint32_t Obj(std::initializer_list<std::pair<uint32_t, uint32_t>> slots = {}) {
    const uint32_t o = dt::Buf(0x100), vt = dt::Buf(0x100);
    for (uint32_t i = 0; i < 0x100; i += 4) dt::W32(vt + i, kPop0);
    for (auto& s : slots) dt::W32(vt + s.first, s.second);
    dt::W32(o, vt);
    return o;
}
}  // namespace fe_small_t

DT_SUITE(fe_small) {
    using namespace dt;
    using namespace fe_small_t;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Reset();
        // plain field getters and setters (ecx the object)
#define FS_PLAIN(addr)                                   \
    Frame(c, live, {Rand(), Rand(), Rand()});            \
    c.ecx = Buf(0x100);                                  \
    DT_CASE(c, base, addr);
        FS_PLAIN(00011300) FS_PLAIN(00011330) FS_PLAIN(000113C0) FS_PLAIN(00011580) FS_PLAIN(000115C0)
        FS_PLAIN(00011610) FS_PLAIN(00011640) FS_PLAIN(00011690) FS_PLAIN(00011750) FS_PLAIN(00011760)
        FS_PLAIN(000118C0) FS_PLAIN(00011A20) FS_PLAIN(00011A30) FS_PLAIN(00011A50) FS_PLAIN(00011C40)
        FS_PLAIN(00011EC0) FS_PLAIN(00011F10) FS_PLAIN(00011F20) FS_PLAIN(00011F30) FS_PLAIN(00011F70)
        FS_PLAIN(00011F80) FS_PLAIN(00011FB0) FS_PLAIN(0030E770) FS_PLAIN(003159A0)
#undef FS_PLAIN
        Frame(c, live, {Rand()});
        c.ecx = Buf(0x100);
        W8(c.ecx + 0x5C, uint8_t(Rand()));
        DT_CASE(c, base, 000116A0);
        Frame(c, live, {Bits(Rand() % 3 ? RandF(0, 1.2f) : OddFloat())});
        c.ecx = Buf(0x100);
        DT_CASE(c, base, 000115A0);
        Frame(c, live, {Buf(8)});
        c.ecx = Buf(0x100);
        DT_CASE(c, base, 00011650);
        Frame(c, live, {Buf(8)});
        c.ecx = Buf(0x100);
        W32(c.ecx + 0x20, Buf(8));
        W32(R32(c.ecx + 0x20), Buf(0x60));
        DT_CASE(c, base, 00011A60);
        Frame(c, live, {Rand(), Rand()});
        DT_CASE(c, base, 00011050);
        Frame(c, live, {Rand()});
        c.ecx = Buf(0x10);
        DT_CASE(c, base, 00011270);
        Frame(c, live, {Rand()});
        c.ecx = Buf(0x100);
        DT_CASE(c, base, 000114B0);
        Frame(c, live, {Rand()});
        c.ecx = Buf(0x100);
        DT_CASE(c, base, 00011530);
        // vtable calls
        Frame(c, live, {Rand(), Rand()});
        c.ecx = Obj({{0xDC, kPop8}});
        DT_CASE(c, base, 00011380);
        Frame(c, live, {Rand()});
        c.ecx = Obj({{0xD8, kPop4}});
        DT_CASE(c, base, 000113A0);
        Frame(c, live, {Rand(), Rand(), Rand()});
        c.ecx = Obj({{0x50, kPop14}});
        DT_CASE(c, base, 00011940);
        // a menu item's element (+0x10) forwarded to
#define FS_FWD(addr)                                     \
    Frame(c, live, {Rand(), Rand(), Rand()});            \
    c.ecx = Buf(0x100);                                  \
    W32(c.ecx + 0x10, Obj());                            \
    DT_CASE(c, base, addr);
        FS_FWD(00011C00) FS_FWD(00011C10) FS_FWD(00011C60) FS_FWD(00011C70) FS_FWD(00011CC0) FS_FWD(00011D30)
        FS_FWD(00011D80) FS_FWD(00011DD0) FS_FWD(00011DE0) FS_FWD(00011E00)
#undef FS_FWD
        Frame(c, live, {Buf(0x10)});
        c.ecx = Buf(0x100);
        W32(c.ecx + 0x10, Obj({{0xB4, kPop4}}));
        DT_CASE(c, base, 00011E30);
        Frame(c, live, {Rand()});
        c.ecx = Obj();
        DT_CASE(c, base, 00011D60);
        Frame(c, live, {Rand()});
        c.ecx = Obj();
        DT_CASE(c, base, 0030F090);
        Frame(c, live, {Rand()});
        c.ecx = Obj();
        DT_CASE(c, base, 00011EE0);
        Frame(c, live, {Pick({0, 1, Rand()}), Rand()});
        c.ecx = Obj({{0x98, kPop4}});
        DT_CASE(c, base, 0030F0B0);
        // HUD hint and the difficulty menu's sound
        Frame(c, live, {Rand(), Bits(RandF(0, 2))});
        c.ecx = Buf(0x20);
        W32(c.ecx + 8, MaybeZero(Buf(0x40)));
        DT_CASE(c, base, 00012120);
        Frame(c, live, {Rand()});
        c.ecx = Buf(0x40);
        DT_CASE(c, base, 00012F10);
        {
            Keep k1(0x0095F638, 4);
            W32(0x0095F638, Buf(0x40));
            Frame(c, live, {});
            c.eax = Buf(0x300);
            W32(c.eax + 0x220, Pick({0xFFFFFFFFu, 0, Rand()}));
            DT_CASE(c, base, 000142A0);
        }
        Frame(c, live, {Buf(0x20)});
        c.ecx = Buf(0x20);
        DT_CASE(c, base, 000148A0);
        Frame(c, live, {Buf(0x20)});
        c.ecx = Buf(0x20);
        DT_CASE(c, base, 00014B70);
        // HUD elements
        {
            Keep k1(0x0095F4E0, 4);
            W32(0x0095F4E0, Rand());
            Frame(c, live, {Rand(), Rand(), Rand()});
            DT_CASE(c, base, 00301640);
        }
        Frame(c, live, {Rand(), Rand(), Rand(), Rand(), Rand()});
        DT_CASE(c, base, 003039E0);
        {
            Keep k1(0x0098600C, 8), k2(0x0095F534, 4);
            W32(0x0095F534, Buf(0x20));
            W32(0x00986010, Rand());
            Frame(c, live, {Rand(), Rand(), Rand(), Rand()});
            DT_CASE(c, base, 00306FD0);
        }
        Frame(c, live, {});
        c.esi = Buf(0x60);
        W32(c.esi + 0x40, Obj({{0x78, kPop4}}));
        W32(c.esi + 0x44, Obj({{0x78, kPop4}}));
        DT_CASE(c, base, 0030CFB0);
        Frame(c, live, {Bits(Rand() % 2 ? OddFloat() : RandF(-1, 8)), Rand() % 6});
        c.ecx = Obj({{0x24, kPop4}});
        DT_CASE(c, base, 0030FBD0);
        Frame(c, live, {});
        c.ecx = Buf(0x80);
        W32(c.ecx + 0x3C, MaybeZero(Obj()));
        WF(c.ecx + 0x60, Rand() % 2 ? OddFloat() : RandF(-0.5f, 1.5f));
        DT_CASE(c, base, 00311AB0);
        {
            Frame(c, live, {Rand()});
            c.ecx = Buf(0x20);
            const uint32_t list = Buf(0x10);
            for (int i = 0; i < 4; i++) W32(list + i * 4, Obj());
            W32(c.ecx + 4, list);
            W32(c.ecx + 0xC, Pick({0xFFFFFFFFu, 0x80000000u, 0, 1, 2, 3}));
            DT_CASE(c, base, 00313D10);
        }
        // menu direction input
        for (int which = 0; which < 4; which++) {
            Frame(c, live, {Rand(), Pick({4, 8, 0x10, 0x20, 0, 1, 2, 0x40, 0x24, Rand()})});
            c.ecx = Buf(0x80);
            W8(c.ecx + 0x2A, uint8_t(Rand()));
            W32(c.ecx + 0x38, MaybeZero(Rand()));
            if (which == 0) DT_CASE(c, base, 00314AE0);
            if (which == 1) DT_CASE(c, base, 0031ED00);
            if (which == 2) DT_CASE(c, base, 0031EDC0);
            if (which == 3) DT_CASE(c, base, 0031F8B0);
        }
        Frame(c, live, {Buf(8), Rand(), Rand()});
        DT_CASE(c, base, 00315310);
        {
            Frame(c, live, {Rand()});
            c.esi = Buf(0x60);
            const uint32_t font = Obj({{0x10, kPop4}}), text = Obj({{0x10, kPop4}});
            W32(font + 0xC, Pick({0xFFFFFFFFu, 0, 3, 0x80000000u}));
            W32(text + 0xC, Pick({7, 3, 0}));
            W32(c.esi + 0x30, MaybeZero(font));
            W32(c.esi + 0x2C, text);
            DT_CASE(c, base, 00315520);
        }
        for (int which = 0; which < 3; which++) {
            Frame(c, live, {Rand(), Bits(RandF(0, 2))});
            c.ecx = Buf(0x40);
            if (which == 0) DT_CASE(c, base, 003184A0);
            if (which == 1) DT_CASE(c, base, 00318590);
            if (which == 2) DT_CASE(c, base, 00318810);
        }
        Frame(c, live, {Pick({0, 1, Rand()}), Bits(RandF(0, 2))});
        c.ecx = Buf(0x40);
        W32(c.ecx + 8, Obj({{0x60, kPop4}}));
        DT_CASE(c, base, 00318AE0);
        {
            Reset();  // the stand-in log page empty again: a full one leaves the stand-ins' eax unset
            const uint32_t elem = Obj();
            g_force = true, g_force_eax = elem;
            Frame(c, live, {Buf(0x40)});
            c.ecx = Buf(0x40);
            DT_CASE(c, base, 003242E0);
            g_force = false;
        }
        {
            Keep k1(0x0095F900, 4);
            const uint32_t mgr = Buf(0x40), hud = Buf(0x60);
            W32(0x0095F900, mgr);
            W32(mgr + 0x1C, hud);
            WF(hud + 0x40, Rand() % 2 ? OddFloat() : RandF(-0.5f, 1.5f));
            Frame(c, live, {Pick({0, 1, 2, 3, 4, 5})});
            c.ecx = Buf(0x60);
            W32(c.ecx + 0x34, Rand() % 5);
            for (int i = 0; i < 4; i++) W32(c.ecx + 0x38 + i * 4, kPop0);
            DT_CASE(c, base, 00329FA0);
        }
    }
}
