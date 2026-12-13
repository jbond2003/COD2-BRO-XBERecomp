// cases for agent 3 round 22: front end and HUD methods the autotest search cannot reach, on made-up objects. Every
// object a method is called on has a vtable of stand-ins popping 4 unless the slot takes other arguments (kPop0, 8,
// 0x14); the panels the fade loops walk (0x317C10, 0x3198B0) have 0 to 3 quads of random floats. The tail-jumped
// screen refreshes (0x31A490, 0x31B730, 0x31BF70, 0x31CD50, 0x319CB0) and the image frees are stand-ins.
DT_FN(00317C10) DT_FN(003198B0) DT_FN(0031A710) DT_FN(0031B880) DT_FN(0031B8B0) DT_FN(0031BA90) DT_FN(0031C1B0)
DT_FN(0031C1E0) DT_FN(0031CFA0) DT_FN(0031CFD0) DT_FN(0031D110) DT_FN(00322D30) DT_FN(00324710) DT_FN(0032D370)
DT_FN(0032D450)

namespace a3_n22 {
using namespace dt;
constexpr uint32_t kPop0 = 0x0011E4F0, kPop4 = 0x003E7EF0, kPop8 = 0x0045C2E0, kPop14 = 0x0020C040;

// an object whose vtable's slots are stand-ins popping 4, except the listed {slot, stand-in} ones
inline uint32_t VObj(std::initializer_list<std::pair<uint32_t, uint32_t>> slots = {}) {
    const uint32_t vt = Buf(0x200), o = Buf(0x100);
    for (uint32_t i = 0; i < 0x200; i += 4) W32(vt + i, kPop4);
    for (const auto& s : slots) W32(vt + s.first, s.second);
    W32(o, vt);
    return o;
}
// a panel: +0x14 its alpha, +0x20 its quads (floats at +0x40, +0x54, +0x68, +0x7C), +0x28 their count
inline uint32_t Panel() {
    const uint32_t p = Buf(0x40), n = Rand() % 4, arr = Buf(4 * n + 4);
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t q = Buf(0x90);
        for (uint32_t off : {0x40u, 0x54u, 0x68u, 0x7Cu}) WF(q + off, RandF(-2.0f, 2.0f));
        W32(arr + 4 * i, q);
    }
    W32(p + 0x20, arr), W32(p + 0x28, n), WF(p + 0x14, RandF(0.0f, 1.0f));
    return p;
}
// a bonus screen: +0x38 its text item (method 0x6C takes one argument, 0x70 two)
inline uint32_t Screen() {
    const uint32_t s = Buf(0x100);
    W32(s + 0x38, VObj({{0x70u, kPop8}}));
    return s;
}
// the fade flag and the time step
inline uint32_t Flag() { return Rand() % 2 ? 0u : Rand() % 256; }
}  // namespace a3_n22

DT_SUITE(a3_n22) {
    using namespace dt;
    using namespace a3_n22;
    g_rng = 0xA3220022ull;
    X86Context c;

    for (int k = 0; k < 40; k++) {
        // HUD_MeterUpdate: 0x84 slots, a quarter of them panels; +0x218 the meter text (0x60 one argument, 0x5C two)
        Reset();
        const uint32_t o = Buf(0x220);
        for (uint32_t i = 0; i < 0x84; i++) W32(o + 8 + 4 * i, Rand() % 4 ? 0u : Panel());
        W32(o + 0x218, VObj({{0x5Cu, kPop8}}));
        Frame(c, live, {Flag(), Bits(RandF(0.0f, 1.0f))});
        c.ecx = o;
        DT_CASE(c, base, 00317C10);
    }
    for (int k = 0; k < 60; k++) {
        // Scr_MeterUpdate: panels at +8..+0x1C and +0x20
        Reset();
        const uint32_t o = Buf(0x40);
        for (uint32_t off = 8; off <= 0x20; off += 4) W32(o + off, Panel());
        Frame(c, live, {Flag(), Bits(RandF(0.0f, 1.0f))});
        c.ecx = o;
        DT_CASE(c, base, 003198B0);
    }
    for (int k = 0; k < 40; k++) {
        // the bonus screens' open and close (esi or eax the screen)
        Reset(), Frame(c, live, {}), c.esi = Screen();
        DT_CASE(c, base, 0031A710);
        Reset(), Frame(c, live, {}), c.eax = Screen();
        DT_CASE(c, base, 0031B880);
        Reset(), Frame(c, live, {}), c.esi = Screen();
        DT_CASE(c, base, 0031B8B0);
        Reset(), Frame(c, live, {}), c.eax = Screen();
        DT_CASE(c, base, 0031C1B0);
        Reset(), Frame(c, live, {}), c.esi = Screen();
        DT_CASE(c, base, 0031C1E0);
        Reset(), Frame(c, live, {}), c.eax = Screen();
        DT_CASE(c, base, 0031CFA0);
        Reset(), Frame(c, live, {}), c.esi = Screen();
        DT_CASE(c, base, 0031CFD0);
        Reset(), Soup(), SoupFrame(c, live);
        DT_CASE(c, base, 00324710);
    }
    for (int k = 0; k < 100; k++) {
        // FE_BonusConceptUpdate: +0x40 the fade, +0x44 its direction, 13 items from +0x48, their shown bytes at +0x7C
        Reset();
        const uint32_t s = Buf(0x100);
        WF(s + 0x40, RandF(-0.2f, 1.2f)), W8(s + 0x44, Rand() % 2);
        for (uint32_t i = 0; i < 13; i++) W32(s + 0x48 + 4 * i, VObj()), W8(s + 0x7C + i, Rand() % 2);
        Frame(c, live, {Bits(RandF(0.0f, 0.6f))});
        c.ecx = s;
        DT_CASE(c, base, 0031BA90);
        // FE_BonusWeaponUpdate: the same with the fade at +0x48, 10 items from +0x50 and their bytes at +0x78
        Reset();
        const uint32_t w = Buf(0x100);
        WF(w + 0x48, RandF(-0.2f, 1.2f)), W8(w + 0x4C, Rand() % 2);
        for (uint32_t i = 0; i < 10; i++) W32(w + 0x50 + 4 * i, VObj()), W8(w + 0x78 + i, Rand() % 2);
        Frame(c, live, {Bits(RandF(0.0f, 0.6f))});
        c.ecx = w;
        DT_CASE(c, base, 0031D110);
    }
    for (int k = 0; k < 30; k++) {
        // FE_OptionsBuild: every named item (0x321650) and allocation (Z_Malloc, 0x317050) the same made-up object
        Reset();
        g_force = true;
        g_force_eax = VObj({{0x3Cu, kPop14}, {0x8Cu, kPop8}, {0x9Cu, kPop0}, {0xA0u, kPop0}});
        const uint32_t o = Buf(0x80);
        Frame(c, live, {Buf(0x40)});
        c.ecx = o;
        DT_CASE(c, base, 00322D30);
        g_force = false;
    }
    for (int k = 0; k < 60; k++) {
        // FE_PauseMenuOpen: the front end (0x95F8FC) +4 +0x18 the pause screen, its +4 list of three items and the
        // +0x50 and +0x38 items
        Reset();
        const uint32_t fe = Buf(0x20), m = Buf(0x20), sc = Buf(0x80), arr = Buf(0x10);
        for (uint32_t i = 0; i < 3; i++) W32(arr + 4 * i, VObj());
        W32(sc + 4, arr), W32(sc + 0x50, VObj()), W32(sc + 0x38, VObj());
        W32(m + 0x18, sc), W32(fe + 4, m), W32(0x95F8FCu, fe);
        Frame(c, live, {});
        DT_CASE(c, base, 0032D370);
    }
    for (int k = 0; k < 200; k++) {
        // FE_PauseMenuBuild: the menu (0x95F8F0, +0x3C an item), the screen (ecx: +4 three items, +0x38, +0x48, +0x50
        // items, +0x55 a flag, +0x58 the state 0 to 3), the save counters at 0x8DCE44/48 and the flag 0x95F4E0 +0x390
        Reset();
        const uint32_t g = Buf(0x80), s = Buf(0x80), arr = Buf(0x10), f = Buf(0x400);
        W32(g + 0x3C, VObj()), W32(0x95F8F0u, g);
        for (uint32_t i = 0; i < 3; i++) W32(arr + 4 * i, VObj());
        W32(s + 4, arr), W32(s + 0x38, VObj()), W32(s + 0x48, VObj()), W32(s + 0x50, VObj());
        W8(s + 0x55, Rand() % 2), W32(s + 0x58, Rand() % 4);
        W8(f + 0x390, Rand() % 2), W32(0x95F4E0u, f);
        W32(0x8DCE44u, Rand() % 16), W32(0x8DCE48u, Rand() % 16);
        Frame(c, live, {});
        c.ecx = s;
        DT_CASE(c, base, 0032D450);
    }
}
