// cases for agent 3 round 2 (script functors, script key tables and other game functions of 0x1E0000 and above).
// The ones without loops or calls through pointers get generated inputs (dt::Soup); the ones with loops or calls through
// pointers get their made-up cases from the branch search (autotest.py, which stops a run that hangs), with hand cases
// below for the branches it misses.
DT_FN(001E3DC0) DT_FN(001E3DF0) DT_FN(001E3E70) DT_FN(001E3EC0) DT_FN(001E3F30) DT_FN(001E3F70) DT_FN(001E3FB0) DT_FN(001E4030)
DT_FN(001E4080) DT_FN(001E40E0) DT_FN(001E4130) DT_FN(001E4280) DT_FN(001E42F0) DT_FN(001E4330) DT_FN(001E43A0) DT_FN(001E4880)
DT_FN(001E4C00) DT_FN(001E4C80) DT_FN(001E4DC0) DT_FN(001E4F00) DT_FN(001E4F80) DT_FN(001E5000) DT_FN(001E5080) DT_FN(001E5270)
DT_FN(001E52F0) DT_FN(001E5370) DT_FN(001E55C0) DT_FN(001E5660) DT_FN(001E5680) DT_FN(001E56D0) DT_FN(001E56F0) DT_FN(001E57C0)
DT_FN(001E57E0) DT_FN(001E58A0) DT_FN(001E5F20) DT_FN(001E5FA0) DT_FN(001E6020) DT_FN(001E6070) DT_FN(001E60D0) DT_FN(001E6120)
DT_FN(001E61A0) DT_FN(001E61F0) DT_FN(001E6250) DT_FN(001E62B0) DT_FN(001E6470) DT_FN(001E6990) DT_FN(001FB340) DT_FN(001FB360)
DT_FN(001FB470) DT_FN(001FBED0) DT_FN(001FDDA0) DT_FN(001FF2E0) DT_FN(00221EB0) DT_FN(00221FC0) DT_FN(00225A40) DT_FN(00225A90)
DT_FN(0022C890) DT_FN(00233BD0) DT_FN(0028E0B0) DT_FN(0028E610) DT_FN(00292650) DT_FN(002931C0) DT_FN(0029ACB0) DT_FN(0029ED00)
DT_FN(002A8260) DT_FN(002A8D30) DT_FN(002AE950) DT_FN(002BDE90) DT_FN(002C4070) DT_FN(002C40C0) DT_FN(0030E390) DT_FN(0030F190)
DT_FN(003154B0) DT_FN(003217B0) DT_FN(00331D80) DT_FN(003352D0) DT_FN(00373230) DT_FN(003732B0) DT_FN(00376690) DT_FN(003766D0)
DT_FN(00376710) DT_FN(00376E40) DT_FN(00376E80) DT_FN(00376EC0) DT_FN(00377290) DT_FN(003772D0) DT_FN(00377660) DT_FN(00377870)
DT_FN(00377B80) DT_FN(00377BC0) DT_FN(00377C00) DT_FN(00379900) DT_FN(003799C0) DT_FN(00379A50) DT_FN(00379A80) DT_FN(00379AB0)
DT_FN(00379AE0) DT_FN(00379D50)

DT_SUITE(a3_r2) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E3DF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E3EC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E3FB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E4080);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E4280);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E4330);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E5680);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E56F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E57E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E5F20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E5FA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E6020);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E6070);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E60D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E6120);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E61A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E61F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E6250);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E62B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E6470);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E6990);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001FDDA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001FF2E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00331D80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00373230);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 003732B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00376690);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 003766D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00376710);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00376E40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00376E80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00376EC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00377290);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 003772D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00377660);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00377870);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00377B80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00377BC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00377C00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 003799C0);
    }
}
// hand cases for branches the search misses: the script interface slots (0x922928 allocator, 0x922168 call,
// 0x92218C still running) at a stand-in (0x15540, cdecl), the allocator failing or not and the thread still running
// or not; the cod note list (0x8DDA50) empty, of one or two notes; a menu's five option items and labels with
// vtables at a stand-in (0x13D90, ret 4) whose first result is a pointer; the rumble name lookup with an effect
// table (0x95F5C4) or none (each note's first word the end mark, which the unlinking carries to the head); a panel's picture list with the found picture anywhere or none; an array of 28-byte
// records erasing any of them or none
DT_SUITE(a3_r2_hand) {
    using namespace dt;
    X86Context c;
    Keep slots(0x00922150, 0xE00);
    Keep notes(0x008DDA40, 0x20);
    Keep fx(0x0095F5C4, 4);
    const uint32_t kS = 0x00015540, kS4 = 0x00013D90;
    const uint32_t calls[] = {0x001E4C00, 0x001E4F80, 0x001E5000, 0x001E5080, 0x001E5270, 0x001E52F0, 0x001E55C0};
    for (int k = 0; k < 120; k++) {
        // Scr_CallThread_*: the functor allocator failing or not, the thread still running or not
        for (uint32_t fn : calls) {
            Reset();
            Soup(), SoupFrame(c, live);
            W32(0x922928, kS), W32(0x922168, kS), W32(0x92218C, kS);
            g_seq = {Pick({0u, Buf(0x40)}), Rand(), Pick({0u, 1u}), Rand()};
            switch (fn) {
            case 0x001E4C00: DT_CASE(c, base, 001E4C00); break;
            case 0x001E4F80: DT_CASE(c, base, 001E4F80); break;
            case 0x001E5000: DT_CASE(c, base, 001E5000); break;
            case 0x001E5080: DT_CASE(c, base, 001E5080); break;
            case 0x001E5270: DT_CASE(c, base, 001E5270); break;
            case 0x001E52F0: DT_CASE(c, base, 001E52F0); break;
            default: DT_CASE(c, base, 001E55C0); break;
            }
        }
        // G_FreeAllCodNotes: the list empty, or one or two notes ending at the head
        {
            Reset();
            Soup(), SoupFrame(c, live);
            const uint32_t n = Rand() % 3, a = Buf(8), b = Buf(8);
            W32(0x8DDA4C, Rand() % 8);
            if (n == 0) {
                W32(0x8DDA50, 0x8DDA54), W32(0x8DDA58, Pick({0x8DDA50u, a}));
            } else if (n == 1) {
                W32(0x8DDA50, a), W32(0x8DDA58, a), W32(a, 0x8DDA54), W32(a + 4, 0x8DDA50);
            } else {
                W32(0x8DDA50, a), W32(0x8DDA58, a), W32(a, 0x8DDA54), W32(a + 4, b);
                W32(b, 0x8DDA54), W32(b + 4, 0x8DDA50);
            }
            DT_CASE(c, base, 002C4070);
        }
        // GameplayMenu_UpdateLabelColors: five items (+4) and labels (+0x3C), each value read through a pointer
        {
            Reset();
            Soup(), SoupFrame(c, live);
            const uint32_t menu = Buf(0x60), items = Buf(0x14), vt = Buf(0x100), val = Buf(4);
            W32(vt + 0x84, kS4), W32(vt + 0x90, kS4);
            W32(menu + 4, items);
            for (uint32_t i = 0; i < 5; i++) {
                const uint32_t it = Buf(8), lb = Buf(8);
                W32(it, vt), W32(lb, vt);
                W32(items + 4 * i, it), W32(menu + 0x3C + 4 * i, lb);
            }
            for (uint32_t i = 0; i < 5; i++) g_seq.push_back(val), g_seq.push_back(Rand());
            c.ebx = menu;
            DT_CASE(c, base, 0030E390);
        }
        // ShakeRumble_StartByName: an effect table or none
        {
            Reset();
            Soup(), SoupFrame(c, live);
            W32(0x95F5C4, Pick({0u, Buf(0x40)}));
            DT_CASE(c, base, 002BDE90);
        }
        // Panel_SetPictureVisibleByName: 0 to 4 pictures, the one looked for (the stood-in Panel_FindPicture's
        // result) among them or not; the slot before the list read when not found
        {
            Reset();
            Soup(), SoupFrame(c, live);
            const uint32_t n = Rand() % 5, list = Buf(4 * 6), vt = Buf(0x40), panel = Buf(0x10);
            W32(vt + 0x34, kS);
            for (uint32_t i = 0; i < 6; i++) {
                const uint32_t pic = Buf(8);
                W32(pic, vt), W32(list + 4 * i, pic);
            }
            W32(panel, list + 4), W32(panel + 8, n);
            g_seq = {n && Rand() % 3 ? R32(list + 4 + 4 * (Rand() % n)) : Rand()};
            c.ecx = panel;
            DT_CASE(c, base, 003217B0);
        }
        // DynArray_Erase28: 1 to 4 records, erasing any of them or the end
        {
            Reset();
            Soup(), SoupFrame(c, live);
            const uint32_t n = 1 + Rand() % 4, recs = Buf(28 * n), arr = Buf(0x10);
            W32(arr, recs), W32(arr + 8, n);
            W32(c.esp + 4, recs + 28 * (Rand() % (n + 1)));
            c.ecx = arr;
            DT_CASE(c, base, 001E4880);
        }
    }
}
