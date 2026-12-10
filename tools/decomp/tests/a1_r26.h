// made-up cases for the front end functions of src/decomp/a1_r26.cpp whose branches the search (autotest.py) does
// not reach: the screens at [0x95F8F8] and [0x95F8FC] and the dialog manager at [0x95F900] made up (the snapshot's
// may be null), menu and HUD objects with their arrays, the save request's four file slots and sizes, the storage
// check's results in turn (g_seq) and its stack result word, and objects whose vtables point at small decompiled
// methods (0x30F000 a bare ret, 0x30C690 a ret 4 that reads +0x1B0) for the two tail jumps into the game's menu
// code (0x314B20, 0x32E6A0), which run as themselves.

DT_FN(00312620) DT_FN(00316A90) DT_FN(00318C90) DT_FN(0031ACF0) DT_FN(0031B6A0) DT_FN(00331C30) DT_FN(00334B10)
DT_FN(00338960)

DT_SUITE(a1_r26) {
    using namespace dt;
    X86Context c;
    Keep screens(0x0095F8F8, 0x10), save(0x0095F480, 4), flag(0x008DD1D0, 4);
    const auto F = [](float lo, float hi) { return Bits(RandF(lo, hi)); };
    // a block of small random words (flags, counts, zeros)
    const auto Fill = [](uint32_t a, uint32_t n) {
        for (uint32_t i = 0; i < n; i += 4) W32(a + i, Rand() % 3 ? 0 : Rand() % 4 ? Rand() % 4 : Rand());
        return a;
    };
    // a vtable whose every slot is the bare ret at 0x30F000, but one
    const auto Vtbl = [](uint32_t slot = 0, uint32_t fn = 0) {
        const uint32_t v = Buf(0x100);
        for (uint32_t i = 0; i < 0x100; i += 4) W32(v + i, 0x0030F000);
        if (fn) W32(v + slot, fn);
        return v;
    };
    // a dialog manager: +0x0c the active dialog (or -1), +0x04 its dialogs
    const auto DialogMgr = [&]() {
        const uint32_t m = Fill(Buf(0x40), 0x40), arr = Buf(0x10);
        for (int i = 0; i < 4; i++) W32(arr + i * 4, Fill(Buf(0x80), 0x80));
        W32(m + 0xC, Pick({0xFFFFFFFF, 0, 1}));
        W32(m + 0x4, arr);
        return m;
    };
    for (int k = 0; k < 300; k++) {
        Reset();
        // the dialog button handler: the screen at [0x95F8F8] or none (then [0x95F8FC]), its state 0xf or not, the
        // button 0, 1 or another
        {
            const uint32_t menu = Fill(Buf(0x100), 0x100), s = Fill(Buf(0x40), 0x40), sub = Fill(Buf(0x40), 0x40);
            W32(sub + 0x3C, menu);
            W32(sub + 0x1C, menu);
            W32(s + 0x4, sub);
            W32(s + 0xC, Pick({0xF, 0xF, 3}));
            W32(0x0095F8F8, Rand() % 2 ? s : 0);
            W32(0x0095F8FC, s);
            Frame(c, live, {Pick({0, 1, 2}), Rand()});
            DT_CASE(c, base, 00312620);
        }
        Reset();
        // the picture scale: sizes 0 or not, quads to rescale (a stand-in each) and the frame at +0x2c or none
        {
            const uint32_t p = Fill(Buf(0x60), 0x60), arr = Buf(0x10);
            W32(p + 0x28, Rand() % 4);
            W32(p + 0x20, arr);
            WF(p + 0x34, RandF(0.5f, 4));
            WF(p + 0x38, RandF(0.5f, 4));
            W32(p + 0x2C, Rand() % 2 ? Fill(Buf(0x40), 0x40) : 0);
            Frame(c, live, {Pick({0, F(0, 3)}), Pick({0, F(0, 3)})});
            c.ecx = p;
            DT_CASE(c, base, 00316A90);
        }
        Reset();
        // the HUD scale: seven components with 0..3 elements each, the flag set or clear
        {
            const uint32_t h = Buf(0x40);
            for (int i = 0; i < 7; i++) {
                const uint32_t comp = Buf(0x40), n = Rand() % 4, arr = Buf(0x10);
                for (uint32_t j = 0; j < n; j++) {
                    const uint32_t el = Buf(0x80);
                    for (uint32_t o = 0x40; o < 0x80; o += 4) WF(el + o, RandF(-100, 100));
                    W32(arr + j * 4, el);
                }
                W32(comp + 0x28, n);
                W32(comp + 0x20, arr);
                WF(comp + 0x14, RandF(-100, 100));
                W32(h + 8 + i * 4, comp);
            }
            Frame(c, live, {Rand() % 2, F(-50, 50)});
            c.ecx = h;
            DT_CASE(c, base, 00318C90);
        }
        Reset();
        // the save request: the size (0x0d1e10), the four file slots allocated or not (0x042c50 then), the save
        // name's rep (the stack word the string calls would fill) none or not
        {
            const uint32_t o = Fill(Buf(0x1200), 0x1200), size = Pick({0, 3, 0x20, 0x2B});
            std::vector<uint32_t> seq = {0, size, 0, 0, 0, 0};
            for (int i = 0; i < 4; i++) {
                const bool have = Rand() % 2;
                W32(o + 0x11C0 + i * 4, have ? Buf(0x40) : 0);
                if (!have) seq.push_back(Buf(0x40));
                seq.push_back(0x10), seq.push_back(0);
            }
            g_seq = seq;
            Frame(c, live, {});
            W32(c.esp - 0x108, Rand() % 3 ? Buf(0x20) : 0);
            c.eax = o;
            DT_CASE(c, base, 0031ACF0);
        }
        Reset();
        // the selection restore (a tail jump into 0x314b20): no selection, the menu's virtuals bare rets
        {
            const uint32_t m = Fill(Buf(0x40), 0x40);
            W32(m, Vtbl());
            W16(m + 0x22, 0xFFFF);
            W16(m + 0x24, 0xFFFF);
            W8(m + 0x2A, 0);
            Frame(c, live, {});
            c.ecx = m;
            DT_CASE(c, base, 0031B6A0);
        }
        Reset();
        // the screen activation (a tail jump into 0x32e6a0): no active screen or one (whose +0x44 virtual is the
        // ret 4 at 0x30c690), the new index negative
        {
            const uint32_t s = Fill(Buf(0x40), 0x40), arr = Buf(0x20), fade = Fill(Buf(0x60), 0x60);
            W32(s, Vtbl());
            for (int i = 0; i < 8; i++) {
                const uint32_t it = Buf(0x200, true);
                W32(it, Vtbl(0x44, 0x0030C690));
                W32(arr + i * 4, it);
            }
            W32(s + 0x4, arr);
            W32(s + 0xC, Pick({0xFFFFFFFF, Rand() % 8}));
            W32(s + 0x1C, fade);
            Frame(c, live, {0xFFFFFFFF - Rand() % 4});
            c.ecx = s;
            DT_CASE(c, base, 00331C30);
        }
        Reset();
        // the load storage check: the device check (0x0d26f0) failing or not, the dialog manager made up
        {
            W32(0x0095F900, DialogMgr());
            W32(0x0095F480, Buf(0x40));
            g_seq = {Rand(), Pick({0, 1})};
            Frame(c, live, {});
            DT_CASE(c, base, 00334B10);
        }
        Reset();
        // the profile storage check: the device result (0x0d1b40) -2, 0 or other and its stack word, the menu's
        // step and request (+0x48, +0x4c), the free space and load checks in turn, the 0x8dd1d0 flag
        {
            const uint32_t m = Fill(Buf(0x100), 0x100);
            W32(m + 0x4C, Rand() % 5);
            W32(m + 0x48, Rand() % 4);
            W8(0x008DD1D0, uint8_t(Rand() % 2));
            g_seq = {Rand(), 0, Pick({0xFFFFFFFE, 0, 1}), Pick({0, 1}), Pick({0, 1}), Pick({0, 1})};
            Frame(c, live, {});
            W32(c.esp - 8, Pick({0, 1}));
            c.esi = m;
            DT_CASE(c, base, 00338960);
        }
    }
}
