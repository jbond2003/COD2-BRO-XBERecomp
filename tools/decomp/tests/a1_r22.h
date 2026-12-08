// made-up cases for Stream_FindAnim (0x2902A0, src/decomp/cg_com_small3.cpp) with zones to search: the zone list
// made by the real 0x28FB10 (with no zone manager at 0x95F638 it lists the second argument's zone, so the search over
// the zones runs), the zone's anim map null or not, the map lookup (0x25010, stood in) finding an entry or not; and
// the list made by 0x28FF70 (stood in, nothing listed) and the early return while 0x95F636 is set.


DT_SUITE(a1_r22) {
    using namespace dt;
    X86Context c;
    Keep k1(0x0095F636, 1), k2(0x0095F638, 4);
    // the zone list maker runs as it is, the map lookup is stood in (eax from g_seq)
    const bool had_fb10 = DStand().count(0x0028FB10) != 0;
    const uint32_t fb10_pop = had_fb10 ? DStand()[0x0028FB10] : 0;
    DStand().erase(0x0028FB10);
    DStand()[0x00025010] = 0;
    for (int k = 0; k < 400; k++) {
        Reset();
        W8(0x0095F636, uint8_t(Rand() % 8 == 0));
        const bool manager = Rand() % 4 == 0;
        W32(0x0095F638, manager ? Buf(0x40) : 0);
        const uint32_t zones = Buf(0x100);
        const uint32_t zone = Rand() % 6;
        for (uint32_t i = 0; i < 0x100; i += 4) W32(zones + i, Rand() % 3 ? Buf(0x100) : 0);
        const uint32_t entry = Buf(8);
        W32(entry, Rand());
        g_seq = {Rand() % 3 ? entry : 0, Rand()};
        const uint32_t name = Buf(0x20);
        W32(name, Rand() % 2 ? Rand() : 0);
        Frame(c, live, {zones, zone, uint32_t(Rand() % 2 ? 1 : 0), Rand()});
        c.ebx = name;
        DT_CASE(c, base, 002902A0);
    }
    DStand().erase(0x00025010);
    if (had_fb10) DStand()[0x0028FB10] = fb10_pop;
}
