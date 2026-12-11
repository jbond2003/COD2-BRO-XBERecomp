// cases for agent 3 round 6 (game functions of 0x1E0000 and above that the branch search found no cases for: its
// made-up pointers fault, or the functions call through objects' tables). Each case builds what the function reads:
// menus whose items are objects with tables of stand-ins (0x00015540 takes no arguments, 0x00013D90 one, 0x0031EE10
// two), actors, entities and compass markers in scratch buffers over a soup, and the stand-in results that bound the
// loops.
DT_FN(0021FC10) DT_FN(002520F0) DT_FN(00260480) DT_FN(0030C6F0) DT_FN(0031C5D0) DT_FN(0031D250) DT_FN(0031DE10)
DT_FN(003291A0) DT_FN(00339830)

DT_SUITE(a3_r6) {
    using namespace dt;
    X86Context c;
    // the live globals the cases set
    Keep k1(0x008DCE40, 0x60), k2(0x008DCF0C, 4), k3(0x0095F5DC, 4), k4(0x0095EE00, 4), k5(0x0095F8FC, 4);
    const uint32_t kS0 = 0x00015540, kS4 = 0x00013D90, kS8 = 0x0031EE10;
    // a table of stand-ins (one argument each, but the slots named), and an object using it
    const auto Table = [&](std::initializer_list<std::pair<uint32_t, uint32_t>> slots) {
        const uint32_t vt = Buf(0x200);
        for (uint32_t i = 0; i < 0x200; i += 4) W32(vt + i, kS4);
        for (const auto& s : slots) W32(vt + s.first, s.second);
        return vt;
    };
    const auto Obj = [&](uint32_t vt) {
        const uint32_t o = Buf(0x40);
        W32(o, vt);
        return o;
    };
    // a fresh case: the soup and its frame, the bonus and options globals random
    const auto Setup = [&](X86Context& c) {
        Soup(), SoupFrame(c, live);
        for (uint32_t a = 0x008DCE40; a < 0x008DCEA0; a += 4) W32(a, Pick({0u, 1u, 0x01010101u, Rand() % 16, Rand()}));
        W32(0x008DCF0C, Pick({0u, 1u, Rand()}));
        W32(0x0095F5DC, Pick({0u, 1u}));
        W8(0x0095EE00, uint8_t(Pick({0u, 1u})));
    };
    // a bonus menu: its item list (+4) of objects whose +0x24 slot takes nothing and answers in eax
    const auto BonusMenu = [&]() {
        const uint32_t vt = Table({{0x24, kS0}});
        const uint32_t menu = Buf(0x100), items = Buf(0x100);
        for (uint32_t i = 0; i < 0x100; i += 4) W32(items + i, Obj(vt));
        W32(menu + 4, items);
        for (int i = 0; i < 96; i++) g_seq.push_back(Rand() % 3 ? Rand() % 2 : Rand());
        return menu;
    };
    for (int k = 0; k < 120; k++) {
        // Actor_Exposed_ReacquireSidestep: the actor (eax), its entity, its sentient's enemy entity; the first
        // stand-in (Actor_Exposed_TryCombat) mostly lets it go on
        Setup(c);
        {
            const uint32_t actor = Buf(0x900), ent = Buf(0x200), sent = Buf(0x80), enemy = Buf(0x10), eent = Buf(0x300);
            W32(actor, ent), W32(actor + 4, sent), W32(sent + 0x3C, enemy), W32(enemy, eent);
            for (uint32_t o = 0x140; o < 0x14C; o += 4) WF(ent + o, RandF(-300, 300)), WF(eent + o, RandF(-300, 300));
            WF(actor + 0x82C, RandF(0, 64));
            c.eax = actor;
            W32(c.esp + 4, Bits(RandF(-4, 4))), W32(c.esp + 8, Bits(OddFloat()));
            g_seq.push_back(Rand() % 4 ? 0u : 1u);
            for (int i = 0; i < 32; i++) g_seq.push_back(Pick({0u, 1u, Rand()}));
        }
        DT_CASE(c, base, 0021FC10);

        // Player_FindMountTrigger: the point (ecx), the out flag (ebx); the area's entity count small
        Setup(c);
        {
            const uint32_t pt = Buf(16), out = Buf(16);
            for (uint32_t o = 0; o < 12; o += 4) WF(pt + o, RandF(-2000, 2000));
            c.ecx = pt, c.ebx = out;
            g_seq = {0u, Pick({0u, 1u, 2u, Rand()}), 0u, Rand() % 6};
        }
        DT_CASE(c, base, 002520F0);

        // Vehicle_ExitPlayer: the player (edi) linked to a vehicle entity through an entity slot made for it
        {
            Setup(c);
            const uint32_t slot = 0x500 + Rand() % 0x40, serial = Rand() % 4;
            Keep ks(0x0097A968 + slot * 8, 8);
            const uint32_t player = Buf(0x300), veh = Buf(0x300), info = Buf(0x300), client = Buf(0x500);
            W32(0x0097A968 + slot * 8, veh), W32(0x0097A96C + slot * 8, serial);
            W32(player + 0x1A0, Rand() % 4 ? slot | serial << 12 : Rand());
            W32(player + 0x23C, client);
            W32(veh + 0x248, info);
            W16(info + 0x178, uint16_t(Rand() % 4));
            W32(info + 0x2B4, Pick({0xFFFFFFFFu, 0u, 3u}));
            for (uint32_t o = 0x140; o < 0x14C; o += 4) WF(veh + o, RandF(-500, 500));
            c.edi = player;
            for (int i = 0; i < 24; i++) g_seq.push_back(Pick({0u, 1u, Rand()}));
            DT_CASE(c, base, 00260480);
        }

        // UIList_UpdateScrollLayout: the list (edi), its rows' objects in the columns from +0x3C
        Setup(c);
        {
            const uint32_t vt = Table({{0x9C, kS0}, {0xA0, kS0}, {0x8C, kS8}, {0x70, kS8}});
            const uint32_t list = Buf(0x200);
            for (uint32_t o = 0x30; o < 0x190; o += 4) W32(list + o, Obj(vt));
            W32(list + 0x190, Rand() % 14), W32(list + 0x194, Rand() % 14);
            WF(list + 0x19C, RandF(0.5f, 64)), WF(list + 0x1A4, RandF(0, 2));
            c.edi = list;
        }
        DT_CASE(c, base, 0030C6F0);

        // the bonus menus' labels: the menu in esi, eax and eax
        Setup(c);
        c.esi = BonusMenu();
        DT_CASE(c, base, 0031C5D0);
        Setup(c);
        c.eax = BonusMenu();
        DT_CASE(c, base, 0031D250);
        Setup(c);
        c.eax = BonusMenu();
        DT_CASE(c, base, 0031DE10);

        // AdvancedOptionsMenu_LoadSettings: the menu (esi) with its option labels from +0x38, the profile chain
        Setup(c);
        {
            const uint32_t vt = Table({});
            const uint32_t menu = Buf(0x100), p = Buf(16), q = Buf(16), r = Buf(0x80);
            for (uint32_t o = 0x38; o <= 0x50; o += 4) W32(menu + o, Obj(vt));
            W32(0x0095F8FC, p), W32(p + 4, q), W32(q, r);
            c.esi = menu;
        }
        DT_CASE(c, base, 003291A0);

        // HudCompCompass_UpdateActorMarkers: the compass (eax), its 32 markers from +0x4C
        Setup(c);
        {
            const uint32_t hud = Buf(0x1000);
            for (uint32_t i = 0; i < 32; i++) {
                const uint32_t m = hud + 0x4C + i * 0x28;
                W32(m + 4, Pick({0u, 1u, Rand()})), WF(m + 0xC, OddFloat()), WF(m + 0x10, OddFloat());
            }
            WF(hud + 0x38, RandF(0, 3000));
            c.eax = hud;
        }
        DT_CASE(c, base, 00339830);
    }
}
