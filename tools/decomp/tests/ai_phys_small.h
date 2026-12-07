// made-up cases for src/decomp/ai_phys_small.cpp

DT_FN(00204320) DT_FN(00204340) DT_FN(00206300) DT_FN(00206550) DT_FN(00206580) DT_FN(00207D40)
DT_FN(0020EC50) DT_FN(0020EC80) DT_FN(00213830) DT_FN(00214030) DT_FN(00214BA0) DT_FN(0021E7B0)
DT_FN(0021EBA0) DT_FN(00205760) DT_FN(00205AD0) DT_FN(00205EF0) DT_FN(00205FD0) DT_FN(0020D110)
DT_FN(0020ECB0) DT_FN(002227F0) DT_FN(00224FC0) DT_FN(002029D0) DT_FN(0020F810) DT_FN(0021AA50)
DT_FN(0021B360) DT_FN(00225520) DT_FN(00225A00) DT_FN(00226200) DT_FN(00228BC0) DT_FN(0022FB30)
DT_FN(002302D0) DT_FN(00233C30) DT_FN(00234330) DT_FN(00234560) DT_FN(002348A0) DT_FN(002348E0)

DT_SUITE(ai_phys_small) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        // eax actor: the anim, the copied eye (out in esi)
        Reset();
        Frame(c, live, {});
        c.eax = Buf(0x200);
        DT_CASE(c, base, 00204320);
        Frame(c, live, {});
        c.eax = Buf(0x200);
        DT_CASE(c, base, 00204340);
        Frame(c, live, {MaybeZero(Buf(0x400))});
        if (R32(c.esp + 4) == 0) W32(c.esp + 4, Buf(0x400));
        W32(R32(c.esp + 4) + 0x3CC, MaybeZero(Rand()));
        DT_CASE(c, base, 00206300);
        for (int which = 0; which < 3; which++) {
            Frame(c, live, {});
            c.eax = Buf(0x200);
            c.esi = Buf(0x10);
            if (which == 0) DT_CASE(c, base, 00206550);
            if (which == 1) DT_CASE(c, base, 00206580);
            if (which == 2) DT_CASE(c, base, 00207D40);
        }
        // can see point
        Frame(c, live, {Buf(0x10)});
        c.eax = Buf(0x900);
        c.ecx = Buf(0x300);
        DT_CASE(c, base, 0020EC50);
        Frame(c, live, {Buf(0x10)});
        c.eax = Buf(0x900);
        DT_CASE(c, base, 0020EC80);
        Frame(c, live, {});
        c.ecx = Buf(0x10);
        W32(c.ecx + 4, Buf(0x40));
        c.eax = Rand();
        DT_CASE(c, base, 00213830);
        Frame(c, live, {Rand()});
        c.eax = Buf(0x10);
        W32(c.eax, MaybeZero(Buf(0x300)));
        if (R32(c.eax)) W32(R32(c.eax) + 0x2A4, Pick({0, 0x8000000, 0xFFFFFFFF, 0xF7FFFFFF}));
        DT_CASE(c, base, 00214030);
        Frame(c, live, {Rand()});
        c.ecx = Buf(0x10);
        W32(c.ecx, Buf(0x200));
        DT_CASE(c, base, 00214BA0);
        Frame(c, live, {});
        c.edx = Pick({9, 8, 0, Rand()});
        DT_CASE(c, base, 0021E7B0);
        Frame(c, live, {});
        c.eax = Buf(0x10);
        DT_CASE(c, base, 0021EBA0);
        // bad places: the live table kept
        {
            Keep keep(0x0098A574, 0x28 * 64);
            for (int i = 0; i < 64; i++) W8(0x0098A578 + i * 0x28, uint8_t(Pick({0, 1, 2})));
            Frame(c, live, {});
            c.eax = Pick({uint32_t(Rand() % 64), 0xFFFFFFFFu, 0x80000000u});
            DT_CASE(c, base, 00205760);
        }
        {
            Keep keep(0x0098A574, 0x28 * 64);
            for (int i = 0; i < 64; i++) W8(0x0098A578 + i * 0x28, uint8_t(Pick({0, 1, 2})));
            Frame(c, live, {});
            c.ebx = Rand();
            g_force = true;
            g_force_eax = Pick({uint32_t(Rand() % 64), 0xFFFFFFFFu, 0x80000000u});
            DT_CASE(c, base, 00205AD0);
            g_force = false;
        }
        // turrets
        for (int which = 0; which < 2; which++) {
            Frame(c, live, {});
            const uint32_t actor = Buf(0x1400);
            const uint32_t turret = MaybeZero(Buf(0x200));
            W32(actor + 0x136C, turret);
            if (turret) {
                const uint32_t h = Handle();
                W32(turret + 0x1A0, h);
                const uint32_t i = h & 0xFFF;
                if (i < 0x540 && Rand() % 2) W32(actor, R32(0x0097A968 + i * 8));
                if (Rand() % 4 == 0) W32(actor, 0);
            }
            if (which == 0) c.esi = actor, DT_CASE(c, base, 00205EF0);
            else c.ecx = actor, DT_CASE(c, base, 00205FD0);
        }
        Frame(c, live, {});
        c.esi = Buf(0x900);
        W32(c.esi + 4, Buf(0x40));
        W32(R32(c.esi + 4) + 0x3C, Buf(0x10));
        W32(R32(R32(c.esi + 4) + 0x3C), Buf(0x300));
        DT_CASE(c, base, 0020D110);
        {
            Keep keep(0x0095F450, 4);
            const uint32_t m = Buf(0x40);
            for (int i = 0; i < 3; i++) WF(m + 0x34 + i * 4, RandF(-500, 500));
            W32(0x0095F450, m);
            Frame(c, live, {});
            DT_CASE(c, base, 0020ECB0);
        }
        Frame(c, live, {Pick({0, 1, 2, 3, 0xFFFFFFFF}), Rand()});
        c.ecx = Buf(0x4500);
        W32(c.ecx + 8, MaybeZero(1));
        W32(c.ecx + 0x44D0, Pick({0, 1, 2, 3, 0xFFFFFFFF}));
        DT_CASE(c, base, 002227F0);
        {
            Frame(c, live, {});
            c.ecx = Buf(0xC50);
            const uint32_t n = Rand() % 6;
            W32(c.ecx + 0xC44, n);
            for (uint32_t i = 0; i < n; i++) {
                const uint32_t cap = Buf(0x130);
                W32(cap + 0x128, Rand() % 8);
                W32(c.ecx + 0xBF0 + i * 4, cap);
            }
            c.edx = Rand() % 8;
            DT_CASE(c, base, 00224FC0);
        }
        {
            Keep keep(0x0095F420, 4);
            Frame(c, live, {});
            c.eax = Buf(0x60);
            W32(c.eax, Buf(0x300));
            DT_CASE(c, base, 002029D0);
        }
        {
            Frame(c, live, {});
            c.ecx = Buf(0x1400);
            W32(c.ecx, Rand());
            const uint32_t g = MaybeZero(Buf(0x400));
            W32(c.ecx + 0x1310, g);
            if (g && Rand() % 3) W32(g + 0x378, R32(c.ecx));
            DT_CASE(c, base, 0020F810);
        }
        Frame(c, live, {Rand()});
        c.eax = Buf(0x1400);
        W32(c.eax + 0x12A0, MaybeZero(Rand()));
        DT_CASE(c, base, 0021AA50);
        Frame(c, live, {});
        c.esi = Buf(0x800);
        W8(c.esi + 0x7DF, uint8_t(MaybeZero(Rand())));
        DT_CASE(c, base, 0021B360);  // +0x740 is random: both signs
        Frame(c, live, {});
        c.esi = Buf(0x40);
        W32(c.esi + 0x30, MaybeZero(Rand()));
        W32(c.esi + 0x34, MaybeZero(Rand()));
        DT_CASE(c, base, 00225520);
        Frame(c, live, {});
        c.edi = Buf(0x40);
        W32(c.edi + 0x28, Buf(0x28));
        for (int i = 0; i < 10; i++) W32(R32(c.edi + 0x28) + i * 4, MaybeZero(Rand()));
        DT_CASE(c, base, 00225A00);
        Frame(c, live, {});
        c.esi = Buf(0x1100);
        DT_CASE(c, base, 00226200);
        {
            Keep keep(0x008FEB70, 0x30);
            W32(0x008FEB9C, Rand() % 11);
            Frame(c, live, {});
            DT_CASE(c, base, 00228BC0);
        }
        for (int which = 0; which < 2; which++) {
            Frame(c, live, {});
            c.esi = Buf(0x600);
            W32(c.esi, Buf(0x300));
            W32(c.esi + 0x568, MaybeZero(Rand()));
            if (which == 0) DT_CASE(c, base, 0022FB30);
            else DT_CASE(c, base, 002348E0);
        }
        Frame(c, live, {});
        c.esi = Buf(0x600);
        W32(c.esi + 0x568, MaybeZero(Rand()));
        c.esp -= 4 * (Rand() % 4);  // every alignment
        W32(c.esp, 0x00C0FFEE);
        W32(c.esp + 4, Rand());
        DT_CASE(c, base, 002302D0);
        Frame(c, live, {});
        DT_CASE(c, base, 00233C30);
        Frame(c, live, {Rand(), Rand()});
        c.esi = Buf(0x1E00);
        DT_CASE(c, base, 00234330);
        Frame(c, live, {});
        c.esi = Buf(0x300);
        W32(c.esi + 0x248, Buf(0x400));
        W32(R32(c.esi + 0x248) + 0x300, MaybeZero(Rand()));
        DT_CASE(c, base, 00234560);
        {
            Keep keep(0x008FE0B0, 0x18);
            W32(0x008FE0C4, Rand() % 6);
            Frame(c, live, {Rand()});
            DT_CASE(c, base, 002348A0);
        }
    }
}
