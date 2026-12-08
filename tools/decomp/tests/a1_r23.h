// made-up cases for the entity handle functions of src/decomp/scr_game_api.cpp whose branches the search
// (autotest.py) does not reach: entities in the handle table at 0x97a968 (index in the low 12 bits, the slot's
// serial above), stale handles, handles out of range and free slots. Client_IsLinkedTo (0x2F79D0: the second handle valid, stale,
// out of range or of a free slot, linked or not), Actor_GetGoalPos (0x2F8480: no path, a path without or with a goal
// node, whose lookup 0x145D0 is stood in), Actor_SetGoalRadius (0x2F86B0: no actor, radii around 20, NaN) and
// Actor_Set268ByName (0x2F8B20: each of the three name compares, 0x11D820 stood in, true or false). Then
// src/decomp/scr_ent_api.cpp: Ent_GetAttachModel (0x2FACD0: attachments whose model's name goes to the out string,
// 0x11DD20 stood in) and Ent_GetTeamString (0x2FB2B0: no handle, a live entity with the flag set or not, a stale or
// out of range handle, whose null entity's +0x2a4 the runner's flat guest space reads as 0).

DT_FN(002F79D0) DT_FN(002F8480) DT_FN(002F86B0) DT_FN(002F8B20) DT_FN(002FACD0) DT_FN(002FB2B0)

DT_SUITE(a1_r23) {
    using namespace dt;
    X86Context c;
    Keep table(0x0097A968, 0x540 * 8);
    // an entity put in a random slot: its handle, or a stale or out of range one now and then
    const auto Ent = [](uint32_t ent) {
        const uint32_t i = Rand() % 0x540, serial = Rand() % 0x100000;
        W32(0x0097A968 + i * 8, Rand() % 10 ? ent : 0);  // a free slot now and then
        W32(0x0097A96C + i * 8, serial);
        switch (Rand() % 8) {
        case 0: return (serial + 1) << 12 | i;  // stale
        case 1: return serial << 12 | (0x540 + Rand() % 0xAC0);  // out of range
        default: return serial << 12 | i;
        }
    };
    const auto Float = []() {
        switch (Rand() % 6) {
        case 0: return 0x41A00000u;  // 20
        case 1: return 0x7FC00000u;  // NaN
        case 2: return Rand() % 2 ? 0x41A00001u : 0x419FFFFFu;
        default: return Bits(RandF(-100.0f, 100.0f));
        }
    };
    for (int k = 0; k < 300; k++) {
        Reset();
        // Client_IsLinkedTo
        {
            const uint32_t client = Buf(0x800), e1 = Buf(0x300), e2 = Rand() % 6 ? Buf(0x300) : 0;
            W32(e1 + 0x23C, Rand() % 6 ? client : 0);
            const uint32_t h1 = Ent(e1), h2 = Ent(e2);
            W32(client + 0x5F4, Rand() % 2 ? e2 : Rand());
            Frame(c, live, {h1, h2});
            DT_CASE(c, base, 002F79D0);
        }
        // Actor_GetGoalPos
        {
            const uint32_t actor = Buf(0x800), e = Buf(0x300), out = Buf(16);
            W32(e + 0x240, Rand() % 6 ? actor : 0);
            W32(actor, e);
            W16(actor + 0x740, uint16_t(Pick({0, 1, 2, 0xFFFF, 0x8000})));
            W16(actor + 0x746, uint16_t(Rand() % 2 ? 0 : Rand()));
            g_seq = {Buf(0x60)};
            Frame(c, live, {Ent(e), out});
            DT_CASE(c, base, 002F8480);
        }
        // Actor_SetGoalRadius
        {
            const uint32_t actor = Buf(0x400), e = Buf(0x300);
            W32(e + 0x240, actor);
            Frame(c, live, {Rand() % 8 ? Ent(e) : 0, Float()});
            DT_CASE(c, base, 002F86B0);
        }
        // Actor_Set268ByName
        {
            const uint32_t actor = Buf(0x400), e = Buf(0x300);
            W32(e + 0x240, Rand() % 6 ? actor : 0);
            g_seq = {Pick({0, 1, 0x100}), Pick({0, 1, 0x100}), Pick({0, 1, 0x100})};
            Frame(c, live, {Ent(e), Buf(8)});
            DT_CASE(c, base, 002F8B20);
        }
    }
    for (int k = 0; k < 300; k++) {
        Reset();
        // Ent_GetAttachModel: handle, out string, attachment index
        {
            const uint32_t e = Buf(0x500), idx = Rand() % 8;
            W32(e + 0x3D8 + idx * 8, Buf(0x60));
            Frame(c, live, {Ent(e), Buf(8), idx});
            DT_CASE(c, base, 002FACD0);
        }
        // Ent_GetTeamString: handle (none, live, stale, out of range), out string in ecx
        {
            const uint32_t e = Buf(0x300);
            W32(e + 0x2A4, Rand() % 2 ? 0x4000u : Rand() & ~0x4000u);
            const uint32_t i = Rand() % 0x540, serial = Rand() % 0x100000;
            W32(0x0097A968 + i * 8, e);
            W32(0x0097A96C + i * 8, serial);
            Frame(c, live, {Pick({0, serial << 12 | i, serial << 12 | i, (serial + 1) << 12 | i, serial << 12 | 0x7FF})});
            c.ecx = Buf(8);
            DT_CASE(c, base, 002FB2B0);
        }
    }
}
