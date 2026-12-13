// made-up cases for the functions of agent 1, round 17 (src/decomp/*/*_a1_r17.cpp): the front end's small methods on
// a made-up object over a soup (its vtable and its members' vtables all one stand-in, the pop count picked per case;
// out arguments pointing at scratch), the level record store with the front end kept, the menu entry constructor
// and the string exception's text for short and long strings.

DT_FN(000112C0) DT_FN(000112E0) DT_FN(00011310) DT_FN(00011360) DT_FN(000113B0) DT_FN(000113D0) DT_FN(00011470)
DT_FN(000114F0) DT_FN(00011590) DT_FN(00011620) DT_FN(00011630) DT_FN(00011660) DT_FN(00011670) DT_FN(00011680)
DT_FN(000116E0) DT_FN(00011770) DT_FN(00011780) DT_FN(00011790) DT_FN(000118D0) DT_FN(000118E0) DT_FN(000118F0)
DT_FN(00011910) DT_FN(00011960) DT_FN(00011980) DT_FN(000119A0) DT_FN(000119B0) DT_FN(00011A00) DT_FN(00011A40)
DT_FN(00011AF0) DT_FN(00011B20) DT_FN(00011B40) DT_FN(00011C20) DT_FN(00011C30) DT_FN(00011C50) DT_FN(00011C80)
DT_FN(00011CD0) DT_FN(00011D00) DT_FN(00011D10) DT_FN(00011D20) DT_FN(00011D40) DT_FN(00011D50) DT_FN(00011D90)
DT_FN(00011DA0) DT_FN(00011DC0) DT_FN(00011DF0) DT_FN(00011E10) DT_FN(00011E20) DT_FN(00011E50) DT_FN(00011E60)
DT_FN(00011EB0) DT_FN(00011ED0) DT_FN(00011EF0) DT_FN(00011F00) DT_FN(00011F40) DT_FN(00011F50) DT_FN(00011F60)
DT_FN(000126F0) DT_FN(00012700) DT_FN(000127A0) DT_FN(000127B0) DT_FN(00012890) DT_FN(000128D0) DT_FN(00012910)
DT_FN(00012920) DT_FN(00012AF0) DT_FN(00012B40) DT_FN(00012C60) DT_FN(00012C70) DT_FN(00012F20) DT_FN(00013000)
DT_FN(00013040) DT_FN(00013300) DT_FN(00013550) DT_FN(00013600) DT_FN(000136E0) DT_FN(00013DD0)

namespace {
// an object (ecx) over a soup: +0 a vtable whose every slot is one stand-in, the members +8, +0x10, +0x3C (objects
// with that vtable) and +4 (a pointer to one), the rest made up; stack arguments scratch blocks, soup words or floats
inline void Obj17(X86Context& c, const X86Context& live) {
    using namespace dt;
    Soup();
    const uint32_t st = Pick({0x0011D640u, 0x003E7EF0u, 0x003E8BF0u, 0x003E8B30u, 0x003EBE50u});
    const uint32_t vt = Buf(0x200), o = Buf(0x200);
    for (uint32_t i = 0; i < 0x200; i += 4) W32(vt + i, st);
    W32(o, vt);
    for (uint32_t off : {0x8u, 0x10u, 0x3Cu}) {
        const uint32_t sub = Buf(0x100);
        W32(sub, vt), W32(o + off, sub);
    }
    const uint32_t hold = Buf(0x10), sub4 = Buf(0x100);
    W32(sub4, vt), W32(hold, sub4), W32(o + 4, hold);
    W32(o + 0x24, Rand() % 0x20);
    SoupFrame(c, live);
    for (uint32_t i = 1; i <= 6; i++)
        W32(c.esp + 4 * i, Pick({Buf(0x40), Buf(0x40), SoupArg(), Bits(RandF(-100.0f, 100.0f)), Rand() % 4}));
    c.ecx = o;
}
}  // namespace

DT_SUITE(a1_r17) {
    using namespace dt;
    g_rng = 0xA1170017ull;  // the same cases whatever suites ran before
    X86Context c;
    for (int k = 0; k < 40; k++) {
        Obj17(c, live), DT_CASE(c, base, 000112C0);
        Obj17(c, live), DT_CASE(c, base, 000112E0);
        Obj17(c, live), DT_CASE(c, base, 00011310);
        Obj17(c, live), DT_CASE(c, base, 00011360);
        Obj17(c, live), DT_CASE(c, base, 000113B0);
        Obj17(c, live), DT_CASE(c, base, 000113D0);
        Obj17(c, live), DT_CASE(c, base, 00011470);
        Obj17(c, live), DT_CASE(c, base, 000114F0);
        Obj17(c, live), DT_CASE(c, base, 00011590);
        Obj17(c, live), DT_CASE(c, base, 00011620);
        Obj17(c, live), DT_CASE(c, base, 00011630);
        Obj17(c, live), DT_CASE(c, base, 00011660);
        Obj17(c, live), DT_CASE(c, base, 00011670);
        Obj17(c, live), DT_CASE(c, base, 00011680);
        Obj17(c, live), DT_CASE(c, base, 000116E0);
        Obj17(c, live), DT_CASE(c, base, 00011770);
        Obj17(c, live), DT_CASE(c, base, 00011780);
        Obj17(c, live), DT_CASE(c, base, 00011790);
        Obj17(c, live), DT_CASE(c, base, 000118D0);
        Obj17(c, live), DT_CASE(c, base, 000118E0);
        Obj17(c, live), DT_CASE(c, base, 000118F0);
        Obj17(c, live), DT_CASE(c, base, 00011910);
        Obj17(c, live), DT_CASE(c, base, 00011960);
        Obj17(c, live), DT_CASE(c, base, 00011980);
        Obj17(c, live), DT_CASE(c, base, 000119A0);
        Obj17(c, live), DT_CASE(c, base, 000119B0);
        Obj17(c, live), DT_CASE(c, base, 00011A00);
        Obj17(c, live), DT_CASE(c, base, 00011A40);
        Obj17(c, live), DT_CASE(c, base, 00011AF0);
        Obj17(c, live), DT_CASE(c, base, 00011B20);
        Obj17(c, live), DT_CASE(c, base, 00011B40);
        Obj17(c, live), DT_CASE(c, base, 00011C20);
        Obj17(c, live), DT_CASE(c, base, 00011C30);
        Obj17(c, live), DT_CASE(c, base, 00011C50);
        Obj17(c, live), DT_CASE(c, base, 00011C80);
        Obj17(c, live), DT_CASE(c, base, 00011CD0);
        Obj17(c, live), DT_CASE(c, base, 00011D00);
        Obj17(c, live), DT_CASE(c, base, 00011D10);
        Obj17(c, live), DT_CASE(c, base, 00011D20);
        Obj17(c, live), DT_CASE(c, base, 00011D40);
        Obj17(c, live), DT_CASE(c, base, 00011D50);
        Obj17(c, live), DT_CASE(c, base, 00011D90);
        Obj17(c, live), DT_CASE(c, base, 00011DA0);
        Obj17(c, live), DT_CASE(c, base, 00011DC0);
        Obj17(c, live), DT_CASE(c, base, 00011DF0);
        Obj17(c, live), DT_CASE(c, base, 00011E10);
        Obj17(c, live), DT_CASE(c, base, 00011E20);
        Obj17(c, live), DT_CASE(c, base, 00011E50);
        Obj17(c, live), DT_CASE(c, base, 00011E60);
        Obj17(c, live), DT_CASE(c, base, 00011EB0);
        Obj17(c, live), DT_CASE(c, base, 00011ED0);
        Obj17(c, live), DT_CASE(c, base, 00011EF0);
        Obj17(c, live), DT_CASE(c, base, 00011F00);
        Obj17(c, live), DT_CASE(c, base, 00011F40);
        Obj17(c, live), DT_CASE(c, base, 00011F50);
        Obj17(c, live), DT_CASE(c, base, 00011F60);
        Obj17(c, live), DT_CASE(c, base, 000126F0);
        Obj17(c, live), DT_CASE(c, base, 00012700);
        Obj17(c, live), DT_CASE(c, base, 000127A0);
        Obj17(c, live), DT_CASE(c, base, 000127B0);
        Obj17(c, live), DT_CASE(c, base, 00012890);
        Obj17(c, live), DT_CASE(c, base, 000128D0);
        Obj17(c, live), DT_CASE(c, base, 00012910);
        Obj17(c, live), DT_CASE(c, base, 00012920);
        Obj17(c, live), DT_CASE(c, base, 00012AF0);
        Obj17(c, live), DT_CASE(c, base, 00012B40);
        Obj17(c, live), DT_CASE(c, base, 00012C60);
        Obj17(c, live), DT_CASE(c, base, 00012C70);
        Obj17(c, live), DT_CASE(c, base, 00013000);
        Obj17(c, live), DT_CASE(c, base, 00013040);
        Obj17(c, live), DT_CASE(c, base, 00013300);
        Obj17(c, live), DT_CASE(c, base, 00013550);
        Obj17(c, live), DT_CASE(c, base, 00013600);
        Obj17(c, live), DT_CASE(c, base, 00013DD0);
        {  // the menu entry constructor: esi the entry, eax its first word
            Obj17(c, live);
            c.esi = Buf(0x20), c.eax = Rand();
            DT_CASE(c, base, 000136E0);
        }
        {  // the level choice: with +0x4C clear, +0x48 stored in the front end's level record
            Keep fe(0x0095F8F8, 4);
            Obj17(c, live);
            const uint32_t a = Buf(0x10), b = Buf(0x50), rec = Buf(0x1B0);
            W32(0x0095F8F8, a), W32(a + 4, b), W32(b + 0x44, rec);
            W8(c.ecx + 0x4C, Pick({0u, 0u, 1u}));
            DT_CASE(c, base, 00012F20);
        }
    }
}
