// made-up cases for the functions of agent 2, round 43 (src/decomp/script/*_a2_r43.cpp): soup frames (ecx a pointer
// into the soup), with every script interface slot the function calls (0x922xxx) and a functor's function (+4)
// pointed at a stand-in (0x44ED20, pops nothing), so no engine code runs on made-up arguments, and the globals it
// reads or writes kept and set to soup blocks. The stand-ins answer 0 or a soup block (dt::g_seq).

DT_FN(00423240) DT_FN(0042C870) DT_FN(0043F490) DT_FN(00441880) DT_FN(004418F9) DT_FN(004424C0) DT_FN(0044A8D0)
DT_FN(00453450) DT_FN(004539F0) DT_FN(00453F40) DT_FN(004571B0) DT_FN(004799A0) DT_FN(004906C0) DT_FN(0049B6F0)
DT_FN(0049BCD0) DT_FN(004A6060) DT_FN(004C7710) DT_FN(004CA580) DT_FN(004CB970) DT_FN(004D2C20) DT_FN(004D67F0)
DT_FN(004D6839) DT_FN(004E75A0) DT_FN(004F9ED0) DT_FN(005009D0) DT_FN(005021D0) DT_FN(00514360) DT_FN(0051CD30)
DT_FN(0051DE00) DT_FN(00520850) DT_FN(00523600) DT_FN(005251F0) DT_FN(00534520) DT_FN(00540090) DT_FN(005405D0)
DT_FN(00542BC0) DT_FN(005490A0) DT_FN(0054FE50) DT_FN(00573B70) DT_FN(00578B80) DT_FN(0057A740) DT_FN(0057C1F0)
DT_FN(00585F40) DT_FN(00593110) DT_FN(005985D0) DT_FN(0059AD50) DT_FN(005ACEA0) DT_FN(005BCA20) DT_FN(005CF040)
DT_FN(005CFCC0) DT_FN(005D0340) DT_FN(005D6C89) DT_FN(005D8F90) DT_FN(005DA810) DT_FN(005DCAE0) DT_FN(005E47E0)
DT_FN(005E8360) DT_FN(005E9610) DT_FN(005F2970) DT_FN(005F3110) DT_FN(005FA3E0) DT_FN(005FDA30) DT_FN(00612960)
DT_FN(00623BE0) DT_FN(00627360) DT_FN(00628200) DT_FN(006332F9) DT_FN(00645B80) DT_FN(00646B10) DT_FN(0064CEE0)
DT_FN(0065A370) DT_FN(0065CE10) DT_FN(0066AB20) DT_FN(0066FB90) DT_FN(00670770) DT_FN(00673B70) DT_FN(00676AA0)
DT_FN(00686D60) DT_FN(00688C10) DT_FN(006893D0) DT_FN(0068F180) DT_FN(00694410) DT_FN(006AAF00) DT_FN(006AEAC0)
DT_FN(006B0EA0) DT_FN(006B0EDD) DT_FN(006B90F0) DT_FN(006BAA38) DT_FN(006BD8B0) DT_FN(006C0AA0) DT_FN(006C5760)
DT_FN(006CA350) DT_FN(006F09A0) DT_FN(006F8580) DT_FN(006FCCF0) DT_FN(00726FC0) DT_FN(007279A0) DT_FN(0072B450)
DT_FN(00736080) DT_FN(00745920) DT_FN(0074AE00) DT_FN(0074B450) DT_FN(00758330) DT_FN(0075AC00) DT_FN(00773CD0)
DT_FN(007773D7) DT_FN(00783690) DT_FN(00785C20) DT_FN(00792D30) DT_FN(00795980)

DT_SUITE(a2_r43) {
    using namespace dt;
    g_rng = 0xA2430043ull;  // the same cases whatever suites ran before
    X86Context c;
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    const uint32_t fs0 = R32(live.fs_base);  // the live SEH chain head
    (void)fs0, (void)kStand;
    for (int k = 0; k < 30; k++) {
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s2(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s3(0x922620, 4);
            W32(0x922620, kStand);
            Keep g0(0x8C58FC, 4);
            W32(0x8C58FC, Pick({0u, soup()}));
            Keep g1(0x8C5914, 4);
            W32(0x8C5914, Pick({0u, soup()}));
            Keep g2(0x8C5920, 4);
            W32(0x8C5920, Pick({0u, soup()}));
            Keep g3(0x8C5938, 4);
            W32(0x8C5938, Pick({0u, soup()}));
            Keep g4(0x8C5944, 4);
            W32(0x8C5944, Pick({0u, soup()}));
            Keep g5(0x8C5950, 4);
            W32(0x8C5950, Pick({0u, soup()}));
            Keep g6(0x8C5968, 4);
            W32(0x8C5968, Pick({0u, soup()}));
            Keep g7(0x8C5980, 4);
            W32(0x8C5980, Pick({0u, soup()}));
            Keep g8(0x8C5998, 4);
            W32(0x8C5998, Pick({0u, soup()}));
            Keep g9(0x8C59A4, 4);
            W32(0x8C59A4, Pick({0u, soup()}));
            Keep g10(0x8C59BC, 4);
            W32(0x8C59BC, Pick({0u, soup()}));
            Keep g11(0x8C59C8, 4);
            W32(0x8C59C8, Pick({0u, soup()}));
            Keep g12(0x8C59D4, 4);
            W32(0x8C59D4, Pick({0u, soup()}));
            Keep g13(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            Keep g14(0x922EB4, 4);
            W32(0x922EB4, Pick({0u, soup()}));
            Keep g15(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00423240);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922188, 4);
            W32(0x922188, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s4(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s5(0x922238, 4);
            W32(0x922238, kStand);
            Keep s6(0x922290, 4);
            W32(0x922290, kStand);
            Keep s7(0x9223C4, 4);
            W32(0x9223C4, kStand);
            Keep s8(0x922414, 4);
            W32(0x922414, kStand);
            Keep s9(0x922454, 4);
            W32(0x922454, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s12(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            Keep g1(0x921CD0, 4);
            W32(0x921CD0, Pick({0u, soup()}));
            Keep g2(0x922E84, 4);
            W32(0x922E84, Pick({0u, soup()}));
            Keep g3(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            Keep g4(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            Keep g5(0x922ED0, 4);
            W32(0x922ED0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0042C870);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x922268, 4);
            W32(0x922268, kStand);
            Keep s4(0x9222DC, 4);
            W32(0x9222DC, kStand);
            Keep s5(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep s6(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s7(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s8(0x92252C, 4);
            W32(0x92252C, kStand);
            Keep s9(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s10(0x922588, 4);
            W32(0x922588, kStand);
            Keep s11(0x922600, 4);
            W32(0x922600, kStand);
            Keep s12(0x922624, 4);
            W32(0x922624, kStand);
            Keep s13(0x92262C, 4);
            W32(0x92262C, kStand);
            Keep s14(0x9227A4, 4);
            W32(0x9227A4, kStand);
            Keep s15(0x9227D0, 4);
            W32(0x9227D0, kStand);
            Keep s16(0x922928, 4);
            W32(0x922928, kStand);
            Keep s17(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s18(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            Keep g1(0x921CD0, 4);
            W32(0x921CD0, Pick({0u, soup()}));
            Keep g2(0x922EA4, 4);
            W32(0x922EA4, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0043F490);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922170, 4);
            W32(0x922170, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s4(0x92251C, 4);
            W32(0x92251C, kStand);
            Keep s5(0x922520, 4);
            W32(0x922520, kStand);
            Keep s6(0x922888, 4);
            W32(0x922888, kStand);
            Keep s7(0x922890, 4);
            W32(0x922890, kStand);
            Keep s8(0x922894, 4);
            W32(0x922894, kStand);
            Keep s9(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep s10(0x9228D4, 4);
            W32(0x9228D4, kStand);
            Keep s11(0x922928, 4);
            W32(0x922928, kStand);
            Keep s12(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s13(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s14(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00441880);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922170, 4);
            W32(0x922170, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s4(0x92251C, 4);
            W32(0x92251C, kStand);
            Keep s5(0x922520, 4);
            W32(0x922520, kStand);
            Keep s6(0x922888, 4);
            W32(0x922888, kStand);
            Keep s7(0x922890, 4);
            W32(0x922890, kStand);
            Keep s8(0x922894, 4);
            W32(0x922894, kStand);
            Keep s9(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep s10(0x9228D4, 4);
            W32(0x9228D4, kStand);
            Keep s11(0x922928, 4);
            W32(0x922928, kStand);
            Keep s12(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s13(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s14(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004418F9);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922188, 4);
            W32(0x922188, kStand);
            Keep s2(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s3(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s4(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s5(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s6(0x922548, 4);
            W32(0x922548, kStand);
            Keep s7(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s8(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s9(0x922880, 4);
            W32(0x922880, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s12(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s13(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s14(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            Keep g1(0x921CD0, 4);
            W32(0x921CD0, Pick({0u, soup()}));
            Keep g2(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            Keep g3(0x922ED0, 4);
            W32(0x922ED0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004424C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0044A8D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep s4(0x9221EC, 4);
            W32(0x9221EC, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922A30, 4);
            W32(0x922A30, kStand);
            Keep s7(0x922A34, 4);
            W32(0x922A34, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00453450);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004539F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s3(0x9227C4, 4);
            W32(0x9227C4, kStand);
            Keep s4(0x9227E0, 4);
            W32(0x9227E0, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            Keep g1(0x921CD0, 4);
            W32(0x921CD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00453F40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9224AC, 4);
            W32(0x9224AC, kStand);
            Keep s3(0x922558, 4);
            W32(0x922558, kStand);
            Keep s4(0x9227D0, 4);
            W32(0x9227D0, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s7(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s8(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            Keep g1(0x921CD0, 4);
            W32(0x921CD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004571B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x922288, 4);
            W32(0x922288, kStand);
            Keep s4(0x92228C, 4);
            W32(0x92228C, kStand);
            Keep s5(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s6(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s7(0x922530, 4);
            W32(0x922530, kStand);
            Keep s8(0x922540, 4);
            W32(0x922540, kStand);
            Keep s9(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s10(0x922794, 4);
            W32(0x922794, kStand);
            Keep s11(0x9227A8, 4);
            W32(0x9227A8, kStand);
            Keep s12(0x9227AC, 4);
            W32(0x9227AC, kStand);
            Keep s13(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s14(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004799A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s5(0x922540, 4);
            W32(0x922540, kStand);
            Keep s6(0x922574, 4);
            W32(0x922574, kStand);
            Keep s7(0x9227B0, 4);
            W32(0x9227B0, kStand);
            Keep s8(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x8C6210, 4);
            W32(0x8C6210, Pick({0u, soup()}));
            Keep g1(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            Keep g2(0x922EB4, 4);
            W32(0x922EB4, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004906C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s4(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s5(0x922684, 4);
            W32(0x922684, kStand);
            Keep s6(0x922688, 4);
            W32(0x922688, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s9(0x922AC0, 4);
            W32(0x922AC0, kStand);
            Keep s10(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s11(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0049B6F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s2(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s3(0x922320, 4);
            W32(0x922320, kStand);
            Keep s4(0x922494, 4);
            W32(0x922494, kStand);
            Keep s5(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s6(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s7(0x922520, 4);
            W32(0x922520, kStand);
            Keep s8(0x922540, 4);
            W32(0x922540, kStand);
            Keep s9(0x922688, 4);
            W32(0x922688, kStand);
            Keep s10(0x922710, 4);
            W32(0x922710, kStand);
            Keep s11(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s12(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s13(0x922D54, 4);
            W32(0x922D54, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0049BCD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x9224D0, 4);
            W32(0x9224D0, kStand);
            Keep s3(0x92254C, 4);
            W32(0x92254C, kStand);
            Keep s4(0x922674, 4);
            W32(0x922674, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s6(0x922B54, 4);
            W32(0x922B54, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004A6060);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s4(0x922688, 4);
            W32(0x922688, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004C7710);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x922434, 4);
            W32(0x922434, kStand);
            Keep s3(0x92248C, 4);
            W32(0x92248C, kStand);
            Keep s4(0x9228EC, 4);
            W32(0x9228EC, kStand);
            Keep s5(0x92290C, 4);
            W32(0x92290C, kStand);
            Keep s6(0x922A48, 4);
            W32(0x922A48, kStand);
            Keep s7(0x922A50, 4);
            W32(0x922A50, kStand);
            Keep s8(0x922A68, 4);
            W32(0x922A68, kStand);
            Keep s9(0x922A78, 4);
            W32(0x922A78, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            Keep g1(0x921D88, 4);
            W32(0x921D88, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004CA580);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9222DC, 4);
            W32(0x9222DC, kStand);
            Keep s3(0x922360, 4);
            W32(0x922360, kStand);
            Keep s4(0x922540, 4);
            W32(0x922540, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922A14, 4);
            W32(0x922A14, kStand);
            Keep s7(0x922A18, 4);
            W32(0x922A18, kStand);
            Keep s8(0x922A1C, 4);
            W32(0x922A1C, kStand);
            Keep s9(0x922A20, 4);
            W32(0x922A20, kStand);
            Keep s10(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            Keep g1(0x922EAC, 4);
            W32(0x922EAC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004CB970);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221BC, 4);
            W32(0x9221BC, kStand);
            Keep s2(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s3(0x922210, 4);
            W32(0x922210, kStand);
            Keep s4(0x922214, 4);
            W32(0x922214, kStand);
            Keep s5(0x922880, 4);
            W32(0x922880, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004D2C20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s4(0x922844, 4);
            W32(0x922844, kStand);
            Keep s5(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s6(0x922880, 4);
            W32(0x922880, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            Keep g1(0x921D88, 4);
            W32(0x921D88, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004D67F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s4(0x922844, 4);
            W32(0x922844, kStand);
            Keep s5(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s6(0x922880, 4);
            W32(0x922880, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            Keep g1(0x921D88, 4);
            W32(0x921D88, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004D6839);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x922520, 4);
            W32(0x922520, kStand);
            Keep s4(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004E75A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s3(0x922230, 4);
            W32(0x922230, kStand);
            Keep s4(0x922260, 4);
            W32(0x922260, kStand);
            Keep s5(0x922268, 4);
            W32(0x922268, kStand);
            Keep s6(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s7(0x922428, 4);
            W32(0x922428, kStand);
            Keep s8(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s9(0x922620, 4);
            W32(0x922620, kStand);
            Keep s10(0x922890, 4);
            W32(0x922890, kStand);
            Keep s11(0x922894, 4);
            W32(0x922894, kStand);
            Keep s12(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep s13(0x922928, 4);
            W32(0x922928, kStand);
            Keep s14(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s15(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep s16(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep g0(0x921DD0, 4);
            W32(0x921DD0, Pick({0u, soup()}));
            Keep g1(0x922EAC, 4);
            W32(0x922EAC, Pick({0u, soup()}));
            Keep g2(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004F9ED0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s4(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s5(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s6(0x92252C, 4);
            W32(0x92252C, kStand);
            Keep s7(0x922540, 4);
            W32(0x922540, kStand);
            Keep s8(0x922794, 4);
            W32(0x922794, kStand);
            Keep s9(0x9227F4, 4);
            W32(0x9227F4, kStand);
            Keep s10(0x92281C, 4);
            W32(0x92281C, kStand);
            Keep s11(0x922820, 4);
            W32(0x922820, kStand);
            Keep s12(0x922824, 4);
            W32(0x922824, kStand);
            Keep s13(0x922828, 4);
            W32(0x922828, kStand);
            Keep s14(0x922844, 4);
            W32(0x922844, kStand);
            Keep s15(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s16(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            Keep g1(0x921DD0, 4);
            W32(0x921DD0, Pick({0u, soup()}));
            Keep g2(0x922E84, 4);
            W32(0x922E84, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005009D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922188, 4);
            W32(0x922188, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s4(0x922210, 4);
            W32(0x922210, kStand);
            Keep s5(0x922520, 4);
            W32(0x922520, kStand);
            Keep s6(0x922588, 4);
            W32(0x922588, kStand);
            Keep s7(0x922590, 4);
            W32(0x922590, kStand);
            Keep s8(0x9225A4, 4);
            W32(0x9225A4, kStand);
            Keep s9(0x922688, 4);
            W32(0x922688, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s12(0x922B88, 4);
            W32(0x922B88, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            Keep g1(0x921DD0, 4);
            W32(0x921DD0, Pick({0u, soup()}));
            Keep g2(0x922ED0, 4);
            W32(0x922ED0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005021D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x922688, 4);
            W32(0x922688, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00514360);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x92219C, 4);
            W32(0x92219C, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s4(0x922A40, 4);
            W32(0x922A40, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s6(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            Keep g1(0x922EB4, 4);
            W32(0x922EB4, Pick({0u, soup()}));
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            Keep g3(0x922ED0, 4);
            W32(0x922ED0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0051CD30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x922320, 4);
            W32(0x922320, kStand);
            Keep s4(0x9225E4, 4);
            W32(0x9225E4, kStand);
            Keep s5(0x92289C, 4);
            W32(0x92289C, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x8C8774, 4);
            W32(0x8C8774, Pick({0u, soup()}));
            Keep g1(0x8C8780, 4);
            W32(0x8C8780, Pick({0u, soup()}));
            Keep g2(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0051DE00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s4(0x922494, 4);
            W32(0x922494, kStand);
            Keep s5(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s6(0x922688, 4);
            W32(0x922688, kStand);
            Keep s7(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep s9(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s10(0x922AC0, 4);
            W32(0x922AC0, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00520850);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922230, 4);
            W32(0x922230, kStand);
            Keep s2(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s3(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s4(0x922880, 4);
            W32(0x922880, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep s7(0x922AF8, 4);
            W32(0x922AF8, kStand);
            Keep s8(0x922C2C, 4);
            W32(0x922C2C, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00523600);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s4(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s5(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s6(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s7(0x922880, 4);
            W32(0x922880, kStand);
            Keep s8(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep s9(0x922928, 4);
            W32(0x922928, kStand);
            Keep s10(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep s11(0x922AF8, 4);
            W32(0x922AF8, kStand);
            Keep s12(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005251F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s3(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep s4(0x9221EC, 4);
            W32(0x9221EC, kStand);
            Keep s5(0x922234, 4);
            W32(0x922234, kStand);
            Keep s6(0x922238, 4);
            W32(0x922238, kStand);
            Keep s7(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s8(0x922290, 4);
            W32(0x922290, kStand);
            Keep s9(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s10(0x922414, 4);
            W32(0x922414, kStand);
            Keep s11(0x922558, 4);
            W32(0x922558, kStand);
            Keep s12(0x922794, 4);
            W32(0x922794, kStand);
            Keep s13(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s14(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            Keep g1(0x922E84, 4);
            W32(0x922E84, Pick({0u, soup()}));
            Keep g2(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00534520);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x922220, 4);
            W32(0x922220, kStand);
            Keep s4(0x922234, 4);
            W32(0x922234, kStand);
            Keep s5(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s6(0x922530, 4);
            W32(0x922530, kStand);
            Keep s7(0x922D74, 4);
            W32(0x922D74, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            Keep g2(0x922ED0, 4);
            W32(0x922ED0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00540090);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s2(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s3(0x922558, 4);
            W32(0x922558, kStand);
            Keep s4(0x922688, 4);
            W32(0x922688, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s8(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s9(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s10(0x922D74, 4);
            W32(0x922D74, kStand);
            Keep s11(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            Keep g1(0x922EAC, 4);
            W32(0x922EAC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005405D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x922520, 4);
            W32(0x922520, kStand);
            Keep s5(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s8(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep s9(0x922CA4, 4);
            W32(0x922CA4, kStand);
            Keep s10(0x922CAC, 4);
            W32(0x922CAC, kStand);
            Keep s11(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00542BC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221BC, 4);
            W32(0x9221BC, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x922520, 4);
            W32(0x922520, kStand);
            Keep s5(0x922540, 4);
            W32(0x922540, kStand);
            Keep s6(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s7(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s8(0x922CA4, 4);
            W32(0x922CA4, kStand);
            Keep s9(0x922CAC, 4);
            W32(0x922CAC, kStand);
            Keep s10(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005490A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s2(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s3(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s4(0x9224A8, 4);
            W32(0x9224A8, kStand);
            Keep s5(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s6(0x922540, 4);
            W32(0x922540, kStand);
            Keep s7(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s8(0x922674, 4);
            W32(0x922674, kStand);
            Keep s9(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s10(0x922880, 4);
            W32(0x922880, kStand);
            Keep s11(0x922928, 4);
            W32(0x922928, kStand);
            Keep s12(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s13(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0054FE50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221F4, 4);
            W32(0x9221F4, kStand);
            Keep s1(0x922540, 4);
            W32(0x922540, kStand);
            Keep g0(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00573B70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922230, 4);
            W32(0x922230, kStand);
            Keep s1(0x9223C8, 4);
            W32(0x9223C8, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s3(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00578B80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922230, 4);
            W32(0x922230, kStand);
            Keep s1(0x9223C8, 4);
            W32(0x9223C8, kStand);
            Keep s2(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s3(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s5(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0057A740);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221AC, 4);
            W32(0x9221AC, kStand);
            Keep s1(0x9221B4, 4);
            W32(0x9221B4, kStand);
            Keep s2(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s3(0x922888, 4);
            W32(0x922888, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0057C1F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s3(0x922230, 4);
            W32(0x922230, kStand);
            Keep s4(0x92228C, 4);
            W32(0x92228C, kStand);
            Keep s5(0x922290, 4);
            W32(0x922290, kStand);
            Keep s6(0x9228DC, 4);
            W32(0x9228DC, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s9(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00585F40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922188, 4);
            W32(0x922188, kStand);
            Keep s2(0x922548, 4);
            W32(0x922548, kStand);
            Keep s3(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922C30, 4);
            W32(0x922C30, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00593110);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922188, 4);
            W32(0x922188, kStand);
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s3(0x9221F4, 4);
            W32(0x9221F4, kStand);
            Keep s4(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s5(0x922230, 4);
            W32(0x922230, kStand);
            Keep s6(0x922438, 4);
            W32(0x922438, kStand);
            Keep s7(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s8(0x922588, 4);
            W32(0x922588, kStand);
            Keep s9(0x922624, 4);
            W32(0x922624, kStand);
            Keep s10(0x922794, 4);
            W32(0x922794, kStand);
            Keep s11(0x9227A8, 4);
            W32(0x9227A8, kStand);
            Keep s12(0x922928, 4);
            W32(0x922928, kStand);
            Keep s13(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s14(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g1(0x921E68, 4);
            W32(0x921E68, Pick({0u, soup()}));
            Keep g2(0x922EAC, 4);
            W32(0x922EAC, Pick({0u, soup()}));
            Keep g3(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005985D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922168, 4);
            W32(0x922168, kStand);
            Keep s1(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s2(0x92218C, 4);
            W32(0x92218C, kStand);
            Keep s3(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s4(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s5(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep s6(0x9222E8, 4);
            W32(0x9222E8, kStand);
            Keep s7(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s8(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s9(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s10(0x922540, 4);
            W32(0x922540, kStand);
            Keep s11(0x9227FC, 4);
            W32(0x9227FC, kStand);
            Keep s12(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s13(0x922880, 4);
            W32(0x922880, kStand);
            Keep s14(0x922928, 4);
            W32(0x922928, kStand);
            Keep s15(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep s16(0x922AF8, 4);
            W32(0x922AF8, kStand);
            Keep s17(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g1(0x921E68, 4);
            W32(0x921E68, Pick({0u, soup()}));
            Keep g2(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0059AD50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922188, 4);
            W32(0x922188, kStand);
            Keep s2(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s3(0x922880, 4);
            W32(0x922880, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005ACEA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9222B8, 4);
            W32(0x9222B8, kStand);
            Keep s1(0x9222BC, 4);
            W32(0x9222BC, kStand);
            Keep s2(0x9222C4, 4);
            W32(0x9222C4, kStand);
            Keep s3(0x9222CC, 4);
            W32(0x9222CC, kStand);
            Keep s4(0x9222D0, 4);
            W32(0x9222D0, kStand);
            Keep s5(0x9222D4, 4);
            W32(0x9222D4, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005BCA20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s4(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s5(0x922320, 4);
            W32(0x922320, kStand);
            Keep s6(0x922688, 4);
            W32(0x922688, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005CF040);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep s3(0x9221EC, 4);
            W32(0x9221EC, kStand);
            Keep s4(0x922268, 4);
            W32(0x922268, kStand);
            Keep s5(0x922524, 4);
            W32(0x922524, kStand);
            Keep s6(0x922540, 4);
            W32(0x922540, kStand);
            Keep s7(0x922564, 4);
            W32(0x922564, kStand);
            Keep s8(0x922568, 4);
            W32(0x922568, kStand);
            Keep s9(0x922570, 4);
            W32(0x922570, kStand);
            Keep s10(0x922574, 4);
            W32(0x922574, kStand);
            Keep s11(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005CFCC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s3(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep s4(0x9221EC, 4);
            W32(0x9221EC, kStand);
            Keep s5(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s6(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s7(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s8(0x922540, 4);
            W32(0x922540, kStand);
            Keep s9(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s10(0x922880, 4);
            W32(0x922880, kStand);
            Keep s11(0x922888, 4);
            W32(0x922888, kStand);
            Keep s12(0x922890, 4);
            W32(0x922890, kStand);
            Keep s13(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005D0340);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922234, 4);
            W32(0x922234, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005D6C89);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922540, 4);
            W32(0x922540, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s3(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005D8F90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s3(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s4(0x922494, 4);
            W32(0x922494, kStand);
            Keep s5(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s6(0x922520, 4);
            W32(0x922520, kStand);
            Keep s7(0x922548, 4);
            W32(0x922548, kStand);
            Keep s8(0x922568, 4);
            W32(0x922568, kStand);
            Keep s9(0x9225A4, 4);
            W32(0x9225A4, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005DA810);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s5(0x922520, 4);
            W32(0x922520, kStand);
            Keep s6(0x922710, 4);
            W32(0x922710, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep s9(0x922D0C, 4);
            W32(0x922D0C, kStand);
            Keep s10(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s11(0x922DF4, 4);
            W32(0x922DF4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005DCAE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s4(0x922548, 4);
            W32(0x922548, kStand);
            Keep s5(0x922688, 4);
            W32(0x922688, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005E47E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s3(0x922548, 4);
            W32(0x922548, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s6(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s7(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005E8360);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s3(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s4(0x92242C, 4);
            W32(0x92242C, kStand);
            Keep s5(0x922520, 4);
            W32(0x922520, kStand);
            Keep s6(0x922540, 4);
            W32(0x922540, kStand);
            Keep s7(0x922558, 4);
            W32(0x922558, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep s9(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s10(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005E9610);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x922320, 4);
            W32(0x922320, kStand);
            Keep s4(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s5(0x922520, 4);
            W32(0x922520, kStand);
            Keep s6(0x92252C, 4);
            W32(0x92252C, kStand);
            Keep s7(0x922540, 4);
            W32(0x922540, kStand);
            Keep s8(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s9(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s10(0x9227C4, 4);
            W32(0x9227C4, kStand);
            Keep s11(0x9227E0, 4);
            W32(0x9227E0, kStand);
            Keep s12(0x9227F4, 4);
            W32(0x9227F4, kStand);
            Keep s13(0x92281C, 4);
            W32(0x92281C, kStand);
            Keep s14(0x922824, 4);
            W32(0x922824, kStand);
            Keep s15(0x922828, 4);
            W32(0x922828, kStand);
            Keep s16(0x9228B8, 4);
            W32(0x9228B8, kStand);
            Keep s17(0x922928, 4);
            W32(0x922928, kStand);
            Keep s18(0x922A44, 4);
            W32(0x922A44, kStand);
            Keep s19(0x922D2C, 4);
            W32(0x922D2C, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005F2970);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s3(0x922230, 4);
            W32(0x922230, kStand);
            Keep s4(0x922268, 4);
            W32(0x922268, kStand);
            Keep s5(0x922524, 4);
            W32(0x922524, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x8C98B4, 4);
            W32(0x8C98B4, Pick({0u, soup()}));
            Keep g1(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            Keep g2(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005F3110);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep s2(0x922568, 4);
            W32(0x922568, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005FA3E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x9222DC, 4);
            W32(0x9222DC, kStand);
            Keep s4(0x922308, 4);
            W32(0x922308, kStand);
            Keep s5(0x922540, 4);
            W32(0x922540, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005FDA30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep s4(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s5(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s6(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s9(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00612960);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s3(0x92252C, 4);
            W32(0x92252C, kStand);
            Keep s4(0x922540, 4);
            W32(0x922540, kStand);
            Keep s5(0x922548, 4);
            W32(0x922548, kStand);
            Keep s6(0x922568, 4);
            W32(0x922568, kStand);
            Keep s7(0x92281C, 4);
            W32(0x92281C, kStand);
            Keep s8(0x9228B8, 4);
            W32(0x9228B8, kStand);
            Keep s9(0x922928, 4);
            W32(0x922928, kStand);
            Keep s10(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s11(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s12(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00623BE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9223C4, 4);
            W32(0x9223C4, kStand);
            Keep s1(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00627360);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s3(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s4(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s5(0x922540, 4);
            W32(0x922540, kStand);
            Keep s6(0x922570, 4);
            W32(0x922570, kStand);
            Keep s7(0x922618, 4);
            W32(0x922618, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00628200);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            Keep s3(0x922548, 4);
            W32(0x922548, kStand);
            Keep s4(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s7(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s8(0x922B88, 4);
            W32(0x922B88, kStand);
            Keep s9(0x922B8C, 4);
            W32(0x922B8C, kStand);
            Keep s10(0x922C1C, 4);
            W32(0x922C1C, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            c.edi = Rand() % 6;
            DT_CASE(c, base, 006332F9);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep s3(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s4(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s5(0x922540, 4);
            W32(0x922540, kStand);
            Keep s6(0x922618, 4);
            W32(0x922618, kStand);
            Keep s7(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s8(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s9(0x922928, 4);
            W32(0x922928, kStand);
            Keep s10(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s11(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            Keep g1(0x922EAC, 4);
            W32(0x922EAC, Pick({0u, soup()}));
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00645B80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep s2(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s3(0x922494, 4);
            W32(0x922494, kStand);
            Keep s4(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s5(0x922540, 4);
            W32(0x922540, kStand);
            Keep s6(0x922618, 4);
            W32(0x922618, kStand);
            Keep s7(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s8(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s9(0x922928, 4);
            W32(0x922928, kStand);
            Keep s10(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s11(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00646B10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s4(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s5(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s6(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s7(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s8(0x922618, 4);
            W32(0x922618, kStand);
            Keep s9(0x922688, 4);
            W32(0x922688, kStand);
            Keep s10(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s11(0x922710, 4);
            W32(0x922710, kStand);
            Keep s12(0x922928, 4);
            W32(0x922928, kStand);
            Keep s13(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s14(0x922AC0, 4);
            W32(0x922AC0, kStand);
            Keep s15(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x8C9FA4, 4);
            W32(0x8C9FA4, Pick({0u, soup()}));
            Keep g1(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0064CEE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s3(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s4(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s5(0x922210, 4);
            W32(0x922210, kStand);
            Keep s6(0x922214, 4);
            W32(0x922214, kStand);
            Keep s7(0x922618, 4);
            W32(0x922618, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0065A370);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922494, 4);
            W32(0x922494, kStand);
            Keep s3(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s4(0x9224A8, 4);
            W32(0x9224A8, kStand);
            Keep s5(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s8(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            Keep g1(0x922EAC, 4);
            W32(0x922EAC, Pick({0u, soup()}));
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0065CE10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s2(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s3(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0066AB20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922520, 4);
            W32(0x922520, kStand);
            Keep s1(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s2(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s3(0x922C5C, 4);
            W32(0x922C5C, kStand);
            Keep s4(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0066FB90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x922520, 4);
            W32(0x922520, kStand);
            Keep s5(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s8(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s9(0x922C1C, 4);
            W32(0x922C1C, kStand);
            Keep s10(0x922C5C, 4);
            W32(0x922C5C, kStand);
            Keep s11(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep s12(0x922D74, 4);
            W32(0x922D74, kStand);
            Keep s13(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00670770);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s2(0x922284, 4);
            W32(0x922284, kStand);
            Keep s3(0x922520, 4);
            W32(0x922520, kStand);
            Keep s4(0x922688, 4);
            W32(0x922688, kStand);
            Keep s5(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00673B70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s4(0x922520, 4);
            W32(0x922520, kStand);
            Keep s5(0x922540, 4);
            W32(0x922540, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s8(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00676AA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x922540, 4);
            W32(0x922540, kStand);
            Keep s5(0x922688, 4);
            W32(0x922688, kStand);
            Keep s6(0x9227FC, 4);
            W32(0x9227FC, kStand);
            Keep s7(0x922848, 4);
            W32(0x922848, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep s9(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s10(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00686D60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s1(0x922210, 4);
            W32(0x922210, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x922540, 4);
            W32(0x922540, kStand);
            Keep s4(0x922688, 4);
            W32(0x922688, kStand);
            Keep s5(0x9227FC, 4);
            W32(0x9227FC, kStand);
            Keep s6(0x922848, 4);
            W32(0x922848, kStand);
            Keep s7(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s8(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            Keep g1(0x922E84, 4);
            W32(0x922E84, Pick({0u, soup()}));
            Keep g2(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00688C10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s4(0x922210, 4);
            W32(0x922210, kStand);
            Keep s5(0x922214, 4);
            W32(0x922214, kStand);
            Keep s6(0x922540, 4);
            W32(0x922540, kStand);
            Keep s7(0x922688, 4);
            W32(0x922688, kStand);
            Keep s8(0x9227FC, 4);
            W32(0x9227FC, kStand);
            Keep s9(0x922848, 4);
            W32(0x922848, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s12(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            Keep g1(0x922E84, 4);
            W32(0x922E84, Pick({0u, soup()}));
            Keep g2(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006893D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0068F180);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9222B4, 4);
            W32(0x9222B4, kStand);
            Keep s1(0x9222BC, 4);
            W32(0x9222BC, kStand);
            Keep s2(0x9222D0, 4);
            W32(0x9222D0, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00694410);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s5(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s6(0x922564, 4);
            W32(0x922564, kStand);
            Keep s7(0x922568, 4);
            W32(0x922568, kStand);
            Keep s8(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s9(0x9227BC, 4);
            W32(0x9227BC, kStand);
            Keep s10(0x9227C0, 4);
            W32(0x9227C0, kStand);
            Keep s11(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s12(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x8CAC58, 4);
            W32(0x8CAC58, Pick({0u, soup()}));
            Keep g1(0x8CAC64, 4);
            W32(0x8CAC64, Pick({0u, soup()}));
            Keep g2(0x8CAC70, 4);
            W32(0x8CAC70, Pick({0u, soup()}));
            Keep g3(0x8CAC7C, 4);
            W32(0x8CAC7C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006AAF00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s3(0x922230, 4);
            W32(0x922230, kStand);
            Keep s4(0x922520, 4);
            W32(0x922520, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006AEAC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            Keep g1(0x921FA8, 4);
            W32(0x921FA8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006B0EA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            Keep g1(0x921FA8, 4);
            W32(0x921FA8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006B0EDD);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s4(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s5(0x922230, 4);
            W32(0x922230, kStand);
            Keep s6(0x9222BC, 4);
            W32(0x9222BC, kStand);
            Keep s7(0x922520, 4);
            W32(0x922520, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006B90F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9223A4, 4);
            W32(0x9223A4, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep s4(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006BAA38);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s3(0x922230, 4);
            W32(0x922230, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006BD8B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x8CD23C, 4);
            W32(0x8CD23C, Pick({0u, soup()}));
            Keep g1(0x8CD254, 4);
            W32(0x8CD254, Pick({0u, soup()}));
            Keep g2(0x8CD260, 4);
            W32(0x8CD260, Pick({0u, soup()}));
            Keep g3(0x8CD278, 4);
            W32(0x8CD278, Pick({0u, soup()}));
            Keep g4(0x8CD290, 4);
            W32(0x8CD290, Pick({0u, soup()}));
            Keep g5(0x8CD2F0, 4);
            W32(0x8CD2F0, Pick({0u, soup()}));
            Keep g6(0x8CD308, 4);
            W32(0x8CD308, Pick({0u, soup()}));
            Keep g7(0x8CD314, 4);
            W32(0x8CD314, Pick({0u, soup()}));
            Keep g8(0x8CD32C, 4);
            W32(0x8CD32C, Pick({0u, soup()}));
            Keep g9(0x8CD344, 4);
            W32(0x8CD344, Pick({0u, soup()}));
            Keep g10(0x8CD350, 4);
            W32(0x8CD350, Pick({0u, soup()}));
            Keep g11(0x8CD35C, 4);
            W32(0x8CD35C, Pick({0u, soup()}));
            Keep g12(0x8CD368, 4);
            W32(0x8CD368, Pick({0u, soup()}));
            Keep g13(0x8CD374, 4);
            W32(0x8CD374, Pick({0u, soup()}));
            Keep g14(0x8CD380, 4);
            W32(0x8CD380, Pick({0u, soup()}));
            Keep g15(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006C0AA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006C5760);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x922520, 4);
            W32(0x922520, kStand);
            Keep s5(0x92254C, 4);
            W32(0x92254C, kStand);
            Keep s6(0x922558, 4);
            W32(0x922558, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s9(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s10(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep s11(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            Keep g1(0x922EAC, 4);
            W32(0x922EAC, Pick({0u, soup()}));
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006CA350);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x922444, 4);
            W32(0x922444, kStand);
            Keep s4(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s5(0x922564, 4);
            W32(0x922564, kStand);
            Keep s6(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s8(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x8CB720, 4);
            W32(0x8CB720, Pick({0u, soup()}));
            Keep g1(0x8CB72C, 4);
            W32(0x8CB72C, Pick({0u, soup()}));
            Keep g2(0x8CB738, 4);
            W32(0x8CB738, Pick({0u, soup()}));
            Keep g3(0x8CB744, 4);
            W32(0x8CB744, Pick({0u, soup()}));
            Keep g4(0x8CB750, 4);
            W32(0x8CB750, Pick({0u, soup()}));
            Keep g5(0x8CB75C, 4);
            W32(0x8CB75C, Pick({0u, soup()}));
            Keep g6(0x8CB768, 4);
            W32(0x8CB768, Pick({0u, soup()}));
            Keep g7(0x8CB774, 4);
            W32(0x8CB774, Pick({0u, soup()}));
            Keep g8(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            Keep g9(0x921FFC, 4);
            W32(0x921FFC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006F09A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep s4(0x9221EC, 4);
            W32(0x9221EC, kStand);
            Keep s5(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s6(0x922574, 4);
            W32(0x922574, kStand);
            Keep s7(0x922684, 4);
            W32(0x922684, kStand);
            Keep s8(0x922688, 4);
            W32(0x922688, kStand);
            Keep s9(0x922A30, 4);
            W32(0x922A30, kStand);
            Keep s10(0x922A34, 4);
            W32(0x922A34, kStand);
            Keep s11(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s12(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s13(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep s14(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep s15(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            Keep g1(0x922ED0, 4);
            W32(0x922ED0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006F8580);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x9221E0, 4);
            W32(0x9221E0, kStand);
            Keep s3(0x922238, 4);
            W32(0x922238, kStand);
            Keep s4(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s5(0x922540, 4);
            W32(0x922540, kStand);
            Keep s6(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s7(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006FCCF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s4(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s5(0x9223C4, 4);
            W32(0x9223C4, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            Keep g1(0x921FFC, 4);
            W32(0x921FFC, Pick({0u, soup()}));
            Keep g2(0x922EBC, 4);
            W32(0x922EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00726FC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x92249C, 4);
            W32(0x92249C, kStand);
            Keep s4(0x922520, 4);
            W32(0x922520, kStand);
            Keep s5(0x922540, 4);
            W32(0x922540, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s8(0x922D0C, 4);
            W32(0x922D0C, kStand);
            Keep s9(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep s10(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 007279A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s3(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s4(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s5(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s6(0x922320, 4);
            W32(0x922320, kStand);
            Keep s7(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s8(0x922880, 4);
            W32(0x922880, kStand);
            Keep s9(0x922888, 4);
            W32(0x922888, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep s12(0x922AF8, 4);
            W32(0x922AF8, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0072B450);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s3(0x922540, 4);
            W32(0x922540, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00736080);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s5(0x922238, 4);
            W32(0x922238, kStand);
            Keep s6(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s9(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, Pick({0u, soup()}));
            Keep g1(0x922044, 4);
            W32(0x922044, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00745920);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s4(0x9222CC, 4);
            W32(0x9222CC, kStand);
            Keep s5(0x922618, 4);
            W32(0x922618, kStand);
            Keep s6(0x922688, 4);
            W32(0x922688, kStand);
            Keep s7(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep s9(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, Pick({0u, soup()}));
            Keep g1(0x922044, 4);
            W32(0x922044, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0074AE00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x922520, 4);
            W32(0x922520, kStand);
            Keep s5(0x922688, 4);
            W32(0x922688, kStand);
            Keep s6(0x922730, 4);
            W32(0x922730, kStand);
            Keep s7(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s8(0x922C1C, 4);
            W32(0x922C1C, kStand);
            Keep s9(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0074B450);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s4(0x922214, 4);
            W32(0x922214, kStand);
            Keep s5(0x9222B0, 4);
            W32(0x9222B0, kStand);
            Keep s6(0x922618, 4);
            W32(0x922618, kStand);
            Keep s7(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s8(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s9(0x9227F4, 4);
            W32(0x9227F4, kStand);
            Keep s10(0x9227FC, 4);
            W32(0x9227FC, kStand);
            Keep s11(0x922928, 4);
            W32(0x922928, kStand);
            Keep s12(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, Pick({0u, soup()}));
            Keep g1(0x922044, 4);
            W32(0x922044, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00758330);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x9222B0, 4);
            W32(0x9222B0, kStand);
            Keep s4(0x9222B4, 4);
            W32(0x9222B4, kStand);
            Keep s5(0x9222D0, 4);
            W32(0x9222D0, kStand);
            Keep s6(0x922618, 4);
            W32(0x922618, kStand);
            Keep s7(0x922688, 4);
            W32(0x922688, kStand);
            Keep s8(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s9(0x9227F4, 4);
            W32(0x9227F4, kStand);
            Keep s10(0x9227FC, 4);
            W32(0x9227FC, kStand);
            Keep s11(0x922928, 4);
            W32(0x922928, kStand);
            Keep s12(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s13(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, Pick({0u, soup()}));
            Keep g1(0x922044, 4);
            W32(0x922044, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0075AC00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s3(0x922230, 4);
            W32(0x922230, kStand);
            Keep s4(0x922234, 4);
            W32(0x922234, kStand);
            Keep s5(0x922260, 4);
            W32(0x922260, kStand);
            Keep s6(0x922268, 4);
            W32(0x922268, kStand);
            Keep s7(0x9223C4, 4);
            W32(0x9223C4, kStand);
            Keep s8(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep s9(0x9228D0, 4);
            W32(0x9228D0, kStand);
            Keep s10(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            Keep g1(0x922E84, 4);
            W32(0x922E84, Pick({0u, soup()}));
            Keep g2(0x922EAC, 4);
            W32(0x922EAC, Pick({0u, soup()}));
            Keep g3(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00773CD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x922210, 4);
            W32(0x922210, kStand);
            Keep s2(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s3(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s4(0x922880, 4);
            W32(0x922880, kStand);
            Keep s5(0x9228C0, 4);
            W32(0x9228C0, kStand);
            Keep s6(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 007773D7);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221EC, 4);
            W32(0x9221EC, kStand);
            Keep s2(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s3(0x922318, 4);
            W32(0x922318, kStand);
            Keep s4(0x92231C, 4);
            W32(0x92231C, kStand);
            Keep s5(0x922320, 4);
            W32(0x922320, kStand);
            Keep s6(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s7(0x922540, 4);
            W32(0x922540, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep s9(0x922A30, 4);
            W32(0x922A30, kStand);
            Keep s10(0x922A34, 4);
            W32(0x922A34, kStand);
            Keep s11(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s12(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            Keep g1(0x92208C, 4);
            W32(0x92208C, Pick({0u, soup()}));
            Keep g2(0x922EA4, 4);
            W32(0x922EA4, Pick({0u, soup()}));
            Keep g3(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00783690);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x922540, 4);
            W32(0x922540, kStand);
            Keep s5(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00785C20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922188, 4);
            W32(0x922188, kStand);
            Keep s2(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s3(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s4(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s5(0x922214, 4);
            W32(0x922214, kStand);
            Keep s6(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s7(0x922494, 4);
            W32(0x922494, kStand);
            Keep s8(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s9(0x922880, 4);
            W32(0x922880, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep s12(0x922AF8, 4);
            W32(0x922AF8, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00792D30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x922444, 4);
            W32(0x922444, kStand);
            Keep s3(0x922574, 4);
            W32(0x922574, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00795980);
        }
    }
}
