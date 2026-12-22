// made-up cases for the functions of agent 2, round 49 (src/decomp/script/*_a2_r49.cpp): soup frames (ecx a pointer
// into the soup), with every script interface slot the function calls (0x922xxx) and a functor's function (+4)
// pointed at a stand-in (0x44ED20, pops nothing), so no engine code runs on made-up arguments, and the globals it
// reads or writes kept and set to soup blocks. The stand-ins answer 0 or a soup block (dt::g_seq).

DT_FN(00460AF0) DT_FN(00462570) DT_FN(00462C60) DT_FN(004634C0) DT_FN(004639E0) DT_FN(004B2620) DT_FN(0052EF40)
DT_FN(0052F3E0) DT_FN(0052FE40) DT_FN(005B60C0) DT_FN(0078CBA0) DT_FN(0078CDF0) DT_FN(0078DB90) DT_FN(0078E4F0)

DT_SUITE(a2_r49) {
    using namespace dt;
    g_rng = 0xA2490049ull;  // the same cases whatever suites ran before
    X86Context c;
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    const uint32_t fs0 = R32(live.fs_base);  // the live SEH chain head
    (void)fs0, (void)kStand;
    for (int k = 0; k < 30; k++) {
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            { const uint32_t m = g_soup + 0x8000, S = g_soup + 0x8100, nd = g_soup + 0x8200, vb = g_soup + 0x8600, val = g_soup + 0x8700, out = g_soup + 0x8780; const uint32_t mi = 1 + Rand() % 4, mask = mi <= 2 ? 1u : 3u, n = Rand() % 5; uint32_t key[4], bk[4], ord[4]; for (uint32_t i = 0; i < n; i++) { key[i] = Rand(); uint32_t b = (key[i] ^ 0xDEADBEEFu) & mask; if (b >= mi) b -= (mask >> 1) + 1; bk[i] = b; ord[i] = i; } for (uint32_t i = 1; i < n; i++) for (uint32_t j = i; j > 0 && bk[ord[j - 1]] > bk[ord[j]]; j--) std::swap(ord[j - 1], ord[j]); uint32_t prev = S; for (uint32_t i = 0; i < n; i++) { const uint32_t p = nd + 0x20 * i; W32(p, S); W32(p + 4, prev); W32(p + 8, key[ord[i]]); W32(prev, p); prev = p; } W32(prev, S); W32(S + 4, prev); if (n == 0) W32(S, S); for (uint32_t b = 0; b < 12; b++) { uint32_t v = S; for (uint32_t i = 0; i < n; i++) if (bk[ord[i]] >= b && b < mi) { v = nd + 0x20 * i; break; } W32(vb + 4 * b, v); } W32(m + 0x8, S); W32(m + 0xC, Pick({n, 4 * mi + Rand() % 8})); W32(m + 0x14, vb); W32(m + 0x18, vb + 4 * (mi + 1 + Rand() % 4)); W32(m + 0x1C, vb + 0x30); W32(m + 0x20, mask); W32(m + 0x24, mi); W32(val, Pick({n ? key[Rand() % n] : 0u, Rand()})); c.ecx = m; W32(c.esp + 4, out); W32(c.esp + 8, val); }
            g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup());  // the allocator answers a block
            DT_CASE(c, base, 00460AF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            { const uint32_t m = g_soup + 0x8000, S = g_soup + 0x8100, nd = g_soup + 0x8200, vb = g_soup + 0x8600, val = g_soup + 0x8700, out = g_soup + 0x8780; const uint32_t mi = 1 + Rand() % 4, mask = mi <= 2 ? 1u : 3u, n = Rand() % 5; uint32_t key[4], bk[4], ord[4]; for (uint32_t i = 0; i < n; i++) { key[i] = Rand(); uint32_t b = (key[i] ^ 0xDEADBEEFu) & mask; if (b >= mi) b -= (mask >> 1) + 1; bk[i] = b; ord[i] = i; } for (uint32_t i = 1; i < n; i++) for (uint32_t j = i; j > 0 && bk[ord[j - 1]] > bk[ord[j]]; j--) std::swap(ord[j - 1], ord[j]); uint32_t prev = S; for (uint32_t i = 0; i < n; i++) { const uint32_t p = nd + 0x20 * i; W32(p, S); W32(p + 4, prev); W32(p + 8, key[ord[i]]); W32(prev, p); prev = p; } W32(prev, S); W32(S + 4, prev); if (n == 0) W32(S, S); for (uint32_t b = 0; b < 12; b++) { uint32_t v = S; for (uint32_t i = 0; i < n; i++) if (bk[ord[i]] >= b && b < mi) { v = nd + 0x20 * i; break; } W32(vb + 4 * b, v); } W32(m + 0x8, S); W32(m + 0xC, Pick({n, 4 * mi + Rand() % 8})); W32(m + 0x14, vb); W32(m + 0x18, vb + 4 * (mi + 1 + Rand() % 4)); W32(m + 0x1C, vb + 0x30); W32(m + 0x20, mask); W32(m + 0x24, mi); W32(val, Pick({n ? key[Rand() % n] : 0u, Rand()})); c.ecx = m; W32(c.esp + 4, out); W32(c.esp + 8, val); }
            g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup());  // the allocator answers a block
            DT_CASE(c, base, 00462570);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            { const uint32_t m = g_soup + 0x8000, S = g_soup + 0x8100, nd = g_soup + 0x8200, vb = g_soup + 0x8600, val = g_soup + 0x8700, out = g_soup + 0x8780; const uint32_t mi = 1 + Rand() % 4, mask = mi <= 2 ? 1u : 3u, n = Rand() % 5; uint32_t key[4], bk[4], ord[4]; for (uint32_t i = 0; i < n; i++) { key[i] = Rand(); uint32_t b = (key[i] ^ 0xDEADBEEFu) & mask; if (b >= mi) b -= (mask >> 1) + 1; bk[i] = b; ord[i] = i; } for (uint32_t i = 1; i < n; i++) for (uint32_t j = i; j > 0 && bk[ord[j - 1]] > bk[ord[j]]; j--) std::swap(ord[j - 1], ord[j]); uint32_t prev = S; for (uint32_t i = 0; i < n; i++) { const uint32_t p = nd + 0x20 * i; W32(p, S); W32(p + 4, prev); W32(p + 8, key[ord[i]]); W32(prev, p); prev = p; } W32(prev, S); W32(S + 4, prev); if (n == 0) W32(S, S); for (uint32_t b = 0; b < 12; b++) { uint32_t v = S; for (uint32_t i = 0; i < n; i++) if (bk[ord[i]] >= b && b < mi) { v = nd + 0x20 * i; break; } W32(vb + 4 * b, v); } W32(m + 0x8, S); W32(m + 0xC, Pick({n, 4 * mi + Rand() % 8})); W32(m + 0x14, vb); W32(m + 0x18, vb + 4 * (mi + 1 + Rand() % 4)); W32(m + 0x1C, vb + 0x30); W32(m + 0x20, mask); W32(m + 0x24, mi); W32(val, Pick({n ? key[Rand() % n] : 0u, Rand()})); c.ecx = m; W32(c.esp + 4, out); W32(c.esp + 8, val); }
            g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup());  // the allocator answers a block
            DT_CASE(c, base, 00462C60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            { const uint32_t m = g_soup + 0x8000, S = g_soup + 0x8100, nd = g_soup + 0x8200, vb = g_soup + 0x8600, val = g_soup + 0x8700, out = g_soup + 0x8780; const uint32_t mi = 1 + Rand() % 4, mask = mi <= 2 ? 1u : 3u, n = Rand() % 5; uint32_t key[4], bk[4], ord[4]; for (uint32_t i = 0; i < n; i++) { key[i] = Rand(); uint32_t b = (key[i] ^ 0xDEADBEEFu) & mask; if (b >= mi) b -= (mask >> 1) + 1; bk[i] = b; ord[i] = i; } for (uint32_t i = 1; i < n; i++) for (uint32_t j = i; j > 0 && bk[ord[j - 1]] > bk[ord[j]]; j--) std::swap(ord[j - 1], ord[j]); uint32_t prev = S; for (uint32_t i = 0; i < n; i++) { const uint32_t p = nd + 0x20 * i; W32(p, S); W32(p + 4, prev); W32(p + 8, key[ord[i]]); W32(prev, p); prev = p; } W32(prev, S); W32(S + 4, prev); if (n == 0) W32(S, S); for (uint32_t b = 0; b < 12; b++) { uint32_t v = S; for (uint32_t i = 0; i < n; i++) if (bk[ord[i]] >= b && b < mi) { v = nd + 0x20 * i; break; } W32(vb + 4 * b, v); } W32(m + 0x8, S); W32(m + 0xC, Pick({n, 4 * mi + Rand() % 8})); W32(m + 0x14, vb); W32(m + 0x18, vb + 4 * (mi + 1 + Rand() % 4)); W32(m + 0x1C, vb + 0x30); W32(m + 0x20, mask); W32(m + 0x24, mi); W32(val, Pick({n ? key[Rand() % n] : 0u, Rand()})); c.ecx = m; W32(c.esp + 4, out); W32(c.esp + 8, val); }
            g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup());  // the allocator answers a block
            DT_CASE(c, base, 004634C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            { const uint32_t m = g_soup + 0x8000, S = g_soup + 0x8100, nd = g_soup + 0x8200, vb = g_soup + 0x8600, val = g_soup + 0x8700, out = g_soup + 0x8780; const uint32_t mi = 1 + Rand() % 4, mask = mi <= 2 ? 1u : 3u, n = Rand() % 5; uint32_t key[4], bk[4], ord[4]; for (uint32_t i = 0; i < n; i++) { key[i] = Rand(); uint32_t b = (key[i] ^ 0xDEADBEEFu) & mask; if (b >= mi) b -= (mask >> 1) + 1; bk[i] = b; ord[i] = i; } for (uint32_t i = 1; i < n; i++) for (uint32_t j = i; j > 0 && bk[ord[j - 1]] > bk[ord[j]]; j--) std::swap(ord[j - 1], ord[j]); uint32_t prev = S; for (uint32_t i = 0; i < n; i++) { const uint32_t p = nd + 0x20 * i; W32(p, S); W32(p + 4, prev); W32(p + 8, key[ord[i]]); W32(prev, p); prev = p; } W32(prev, S); W32(S + 4, prev); if (n == 0) W32(S, S); for (uint32_t b = 0; b < 12; b++) { uint32_t v = S; for (uint32_t i = 0; i < n; i++) if (bk[ord[i]] >= b && b < mi) { v = nd + 0x20 * i; break; } W32(vb + 4 * b, v); } W32(m + 0x8, S); W32(m + 0xC, Pick({n, 4 * mi + Rand() % 8})); W32(m + 0x14, vb); W32(m + 0x18, vb + 4 * (mi + 1 + Rand() % 4)); W32(m + 0x1C, vb + 0x30); W32(m + 0x20, mask); W32(m + 0x24, mi); W32(val, Pick({n ? key[Rand() % n] : 0u, Rand()})); c.ecx = m; W32(c.esp + 4, out); W32(c.esp + 8, val); }
            g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup());  // the allocator answers a block
            DT_CASE(c, base, 004639E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            { const uint32_t m = g_soup + 0x8000, S = g_soup + 0x8100, nd = g_soup + 0x8200, vb = g_soup + 0x8600, val = g_soup + 0x8700, out = g_soup + 0x8780; const uint32_t mi = 1 + Rand() % 4, mask = mi <= 2 ? 1u : 3u, n = Rand() % 5; uint32_t key[4], bk[4], ord[4]; for (uint32_t i = 0; i < n; i++) { key[i] = Rand(); uint32_t b = (key[i] ^ 0xDEADBEEFu) & mask; if (b >= mi) b -= (mask >> 1) + 1; bk[i] = b; ord[i] = i; } for (uint32_t i = 1; i < n; i++) for (uint32_t j = i; j > 0 && bk[ord[j - 1]] > bk[ord[j]]; j--) std::swap(ord[j - 1], ord[j]); uint32_t prev = S; for (uint32_t i = 0; i < n; i++) { const uint32_t p = nd + 0x20 * i; W32(p, S); W32(p + 4, prev); W32(p + 8, key[ord[i]]); W32(prev, p); prev = p; } W32(prev, S); W32(S + 4, prev); if (n == 0) W32(S, S); for (uint32_t b = 0; b < 12; b++) { uint32_t v = S; for (uint32_t i = 0; i < n; i++) if (bk[ord[i]] >= b && b < mi) { v = nd + 0x20 * i; break; } W32(vb + 4 * b, v); } W32(m + 0x8, S); W32(m + 0xC, Pick({n, 4 * mi + Rand() % 8})); W32(m + 0x14, vb); W32(m + 0x18, vb + 4 * (mi + 1 + Rand() % 4)); W32(m + 0x1C, vb + 0x30); W32(m + 0x20, mask); W32(m + 0x24, mi); W32(val, Pick({n ? key[Rand() % n] : 0u, Rand()})); c.ecx = m; W32(c.esp + 4, out); W32(c.esp + 8, val); }
            g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup());  // the allocator answers a block
            DT_CASE(c, base, 004B2620);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            { const uint32_t m = g_soup + 0x8000, S = g_soup + 0x8100, nd = g_soup + 0x8200, vb = g_soup + 0x8600, val = g_soup + 0x8700, out = g_soup + 0x8780; const uint32_t mi = 1 + Rand() % 4, mask = mi <= 2 ? 1u : 3u, n = Rand() % 5; uint32_t key[4], bk[4], ord[4]; for (uint32_t i = 0; i < n; i++) { key[i] = Rand(); uint32_t b = (key[i] ^ 0xDEADBEEFu) & mask; if (b >= mi) b -= (mask >> 1) + 1; bk[i] = b; ord[i] = i; } for (uint32_t i = 1; i < n; i++) for (uint32_t j = i; j > 0 && bk[ord[j - 1]] > bk[ord[j]]; j--) std::swap(ord[j - 1], ord[j]); uint32_t prev = S; for (uint32_t i = 0; i < n; i++) { const uint32_t p = nd + 0x20 * i; W32(p, S); W32(p + 4, prev); W32(p + 8, key[ord[i]]); W32(prev, p); prev = p; } W32(prev, S); W32(S + 4, prev); if (n == 0) W32(S, S); for (uint32_t b = 0; b < 12; b++) { uint32_t v = S; for (uint32_t i = 0; i < n; i++) if (bk[ord[i]] >= b && b < mi) { v = nd + 0x20 * i; break; } W32(vb + 4 * b, v); } W32(m + 0x8, S); W32(m + 0xC, Pick({n, 4 * mi + Rand() % 8})); W32(m + 0x14, vb); W32(m + 0x18, vb + 4 * (mi + 1 + Rand() % 4)); W32(m + 0x1C, vb + 0x30); W32(m + 0x20, mask); W32(m + 0x24, mi); W32(val, Pick({n ? key[Rand() % n] : 0u, Rand()})); c.ecx = m; W32(c.esp + 4, out); W32(c.esp + 8, val); }
            g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup());  // the allocator answers a block
            DT_CASE(c, base, 0052EF40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            { const uint32_t m = g_soup + 0x8000, S = g_soup + 0x8100, nd = g_soup + 0x8200, vb = g_soup + 0x8600, val = g_soup + 0x8700, out = g_soup + 0x8780; const uint32_t mi = 1 + Rand() % 4, mask = mi <= 2 ? 1u : 3u, n = Rand() % 5; uint32_t key[4], bk[4], ord[4]; for (uint32_t i = 0; i < n; i++) { key[i] = Rand(); uint32_t b = (key[i] ^ 0xDEADBEEFu) & mask; if (b >= mi) b -= (mask >> 1) + 1; bk[i] = b; ord[i] = i; } for (uint32_t i = 1; i < n; i++) for (uint32_t j = i; j > 0 && bk[ord[j - 1]] > bk[ord[j]]; j--) std::swap(ord[j - 1], ord[j]); uint32_t prev = S; for (uint32_t i = 0; i < n; i++) { const uint32_t p = nd + 0x20 * i; W32(p, S); W32(p + 4, prev); W32(p + 8, key[ord[i]]); W32(prev, p); prev = p; } W32(prev, S); W32(S + 4, prev); if (n == 0) W32(S, S); for (uint32_t b = 0; b < 12; b++) { uint32_t v = S; for (uint32_t i = 0; i < n; i++) if (bk[ord[i]] >= b && b < mi) { v = nd + 0x20 * i; break; } W32(vb + 4 * b, v); } W32(m + 0x8, S); W32(m + 0xC, Pick({n, 4 * mi + Rand() % 8})); W32(m + 0x14, vb); W32(m + 0x18, vb + 4 * (mi + 1 + Rand() % 4)); W32(m + 0x1C, vb + 0x30); W32(m + 0x20, mask); W32(m + 0x24, mi); W32(val, Pick({n ? key[Rand() % n] : 0u, Rand()})); c.ecx = m; W32(c.esp + 4, out); W32(c.esp + 8, val); }
            g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup());  // the allocator answers a block
            DT_CASE(c, base, 0052F3E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            { const uint32_t m = g_soup + 0x8000, S = g_soup + 0x8100, nd = g_soup + 0x8200, vb = g_soup + 0x8600, val = g_soup + 0x8700, out = g_soup + 0x8780; const uint32_t mi = 1 + Rand() % 4, mask = mi <= 2 ? 1u : 3u, n = Rand() % 5; uint32_t key[4], bk[4], ord[4]; for (uint32_t i = 0; i < n; i++) { key[i] = Rand(); uint32_t b = (key[i] ^ 0xDEADBEEFu) & mask; if (b >= mi) b -= (mask >> 1) + 1; bk[i] = b; ord[i] = i; } for (uint32_t i = 1; i < n; i++) for (uint32_t j = i; j > 0 && bk[ord[j - 1]] > bk[ord[j]]; j--) std::swap(ord[j - 1], ord[j]); uint32_t prev = S; for (uint32_t i = 0; i < n; i++) { const uint32_t p = nd + 0x20 * i; W32(p, S); W32(p + 4, prev); W32(p + 8, key[ord[i]]); W32(prev, p); prev = p; } W32(prev, S); W32(S + 4, prev); if (n == 0) W32(S, S); for (uint32_t b = 0; b < 12; b++) { uint32_t v = S; for (uint32_t i = 0; i < n; i++) if (bk[ord[i]] >= b && b < mi) { v = nd + 0x20 * i; break; } W32(vb + 4 * b, v); } W32(m + 0x8, S); W32(m + 0xC, Pick({n, 4 * mi + Rand() % 8})); W32(m + 0x14, vb); W32(m + 0x18, vb + 4 * (mi + 1 + Rand() % 4)); W32(m + 0x1C, vb + 0x30); W32(m + 0x20, mask); W32(m + 0x24, mi); W32(val, Pick({n ? key[Rand() % n] : 0u, Rand()})); c.ecx = m; W32(c.esp + 4, out); W32(c.esp + 8, val); }
            g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup());  // the allocator answers a block
            DT_CASE(c, base, 0052FE40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            { const uint32_t m = g_soup + 0x8000, S = g_soup + 0x8100, nd = g_soup + 0x8200, vb = g_soup + 0x8600, val = g_soup + 0x8700, out = g_soup + 0x8780; const uint32_t mi = 1 + Rand() % 4, mask = mi <= 2 ? 1u : 3u, n = Rand() % 5; uint32_t key[4], bk[4], ord[4]; for (uint32_t i = 0; i < n; i++) { key[i] = Rand(); uint32_t b = (key[i] ^ 0xDEADBEEFu) & mask; if (b >= mi) b -= (mask >> 1) + 1; bk[i] = b; ord[i] = i; } for (uint32_t i = 1; i < n; i++) for (uint32_t j = i; j > 0 && bk[ord[j - 1]] > bk[ord[j]]; j--) std::swap(ord[j - 1], ord[j]); uint32_t prev = S; for (uint32_t i = 0; i < n; i++) { const uint32_t p = nd + 0x20 * i; W32(p, S); W32(p + 4, prev); W32(p + 8, key[ord[i]]); W32(prev, p); prev = p; } W32(prev, S); W32(S + 4, prev); if (n == 0) W32(S, S); for (uint32_t b = 0; b < 12; b++) { uint32_t v = S; for (uint32_t i = 0; i < n; i++) if (bk[ord[i]] >= b && b < mi) { v = nd + 0x20 * i; break; } W32(vb + 4 * b, v); } W32(m + 0x8, S); W32(m + 0xC, Pick({n, 4 * mi + Rand() % 8})); W32(m + 0x14, vb); W32(m + 0x18, vb + 4 * (mi + 1 + Rand() % 4)); W32(m + 0x1C, vb + 0x30); W32(m + 0x20, mask); W32(m + 0x24, mi); W32(val, Pick({n ? key[Rand() % n] : 0u, Rand()})); c.ecx = m; W32(c.esp + 4, out); W32(c.esp + 8, val); }
            g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup());  // the allocator answers a block
            DT_CASE(c, base, 005B60C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            { const uint32_t m = g_soup + 0x8000, S = g_soup + 0x8100, nd = g_soup + 0x8200, vb = g_soup + 0x8600, val = g_soup + 0x8700, out = g_soup + 0x8780; const uint32_t mi = 1 + Rand() % 4, mask = mi <= 2 ? 1u : 3u, n = Rand() % 5; uint32_t key[4], bk[4], ord[4]; for (uint32_t i = 0; i < n; i++) { key[i] = Rand(); uint32_t b = (key[i] ^ 0xDEADBEEFu) & mask; if (b >= mi) b -= (mask >> 1) + 1; bk[i] = b; ord[i] = i; } for (uint32_t i = 1; i < n; i++) for (uint32_t j = i; j > 0 && bk[ord[j - 1]] > bk[ord[j]]; j--) std::swap(ord[j - 1], ord[j]); uint32_t prev = S; for (uint32_t i = 0; i < n; i++) { const uint32_t p = nd + 0x20 * i; W32(p, S); W32(p + 4, prev); W32(p + 8, key[ord[i]]); W32(prev, p); prev = p; } W32(prev, S); W32(S + 4, prev); if (n == 0) W32(S, S); for (uint32_t b = 0; b < 12; b++) { uint32_t v = S; for (uint32_t i = 0; i < n; i++) if (bk[ord[i]] >= b && b < mi) { v = nd + 0x20 * i; break; } W32(vb + 4 * b, v); } W32(m + 0x8, S); W32(m + 0xC, Pick({n, 4 * mi + Rand() % 8})); W32(m + 0x14, vb); W32(m + 0x18, vb + 4 * (mi + 1 + Rand() % 4)); W32(m + 0x1C, vb + 0x30); W32(m + 0x20, mask); W32(m + 0x24, mi); W32(val, Pick({n ? key[Rand() % n] : 0u, Rand()})); c.ecx = m; W32(c.esp + 4, out); W32(c.esp + 8, val); }
            g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup());  // the allocator answers a block
            DT_CASE(c, base, 0078CBA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            { const uint32_t m = g_soup + 0x8000, S = g_soup + 0x8100, nd = g_soup + 0x8200, vb = g_soup + 0x8600, val = g_soup + 0x8700, out = g_soup + 0x8780; const uint32_t mi = 1 + Rand() % 4, mask = mi <= 2 ? 1u : 3u, n = Rand() % 5; uint32_t key[4], bk[4], ord[4]; for (uint32_t i = 0; i < n; i++) { key[i] = Rand(); uint32_t b = (key[i] ^ 0xDEADBEEFu) & mask; if (b >= mi) b -= (mask >> 1) + 1; bk[i] = b; ord[i] = i; } for (uint32_t i = 1; i < n; i++) for (uint32_t j = i; j > 0 && bk[ord[j - 1]] > bk[ord[j]]; j--) std::swap(ord[j - 1], ord[j]); uint32_t prev = S; for (uint32_t i = 0; i < n; i++) { const uint32_t p = nd + 0x20 * i; W32(p, S); W32(p + 4, prev); W32(p + 8, key[ord[i]]); W32(prev, p); prev = p; } W32(prev, S); W32(S + 4, prev); if (n == 0) W32(S, S); for (uint32_t b = 0; b < 12; b++) { uint32_t v = S; for (uint32_t i = 0; i < n; i++) if (bk[ord[i]] >= b && b < mi) { v = nd + 0x20 * i; break; } W32(vb + 4 * b, v); } W32(m + 0x8, S); W32(m + 0xC, Pick({n, 4 * mi + Rand() % 8})); W32(m + 0x14, vb); W32(m + 0x18, vb + 4 * (mi + 1 + Rand() % 4)); W32(m + 0x1C, vb + 0x30); W32(m + 0x20, mask); W32(m + 0x24, mi); W32(val, Pick({n ? key[Rand() % n] : 0u, Rand()})); c.ecx = m; W32(c.esp + 4, out); W32(c.esp + 8, val); }
            g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup());  // the allocator answers a block
            DT_CASE(c, base, 0078CDF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            { const uint32_t m = g_soup + 0x8000, S = g_soup + 0x8100, nd = g_soup + 0x8200, vb = g_soup + 0x8600, val = g_soup + 0x8700, out = g_soup + 0x8780; const uint32_t mi = 1 + Rand() % 4, mask = mi <= 2 ? 1u : 3u, n = Rand() % 5; uint32_t key[4], bk[4], ord[4]; for (uint32_t i = 0; i < n; i++) { key[i] = Rand(); uint32_t b = (key[i] ^ 0xDEADBEEFu) & mask; if (b >= mi) b -= (mask >> 1) + 1; bk[i] = b; ord[i] = i; } for (uint32_t i = 1; i < n; i++) for (uint32_t j = i; j > 0 && bk[ord[j - 1]] > bk[ord[j]]; j--) std::swap(ord[j - 1], ord[j]); uint32_t prev = S; for (uint32_t i = 0; i < n; i++) { const uint32_t p = nd + 0x20 * i; W32(p, S); W32(p + 4, prev); W32(p + 8, key[ord[i]]); W32(prev, p); prev = p; } W32(prev, S); W32(S + 4, prev); if (n == 0) W32(S, S); for (uint32_t b = 0; b < 12; b++) { uint32_t v = S; for (uint32_t i = 0; i < n; i++) if (bk[ord[i]] >= b && b < mi) { v = nd + 0x20 * i; break; } W32(vb + 4 * b, v); } W32(m + 0x8, S); W32(m + 0xC, Pick({n, 4 * mi + Rand() % 8})); W32(m + 0x14, vb); W32(m + 0x18, vb + 4 * (mi + 1 + Rand() % 4)); W32(m + 0x1C, vb + 0x30); W32(m + 0x20, mask); W32(m + 0x24, mi); W32(val, Pick({n ? key[Rand() % n] : 0u, Rand()})); c.ecx = m; W32(c.esp + 4, out); W32(c.esp + 8, val); }
            g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup());  // the allocator answers a block
            DT_CASE(c, base, 0078DB90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            { const uint32_t m = g_soup + 0x8000, S = g_soup + 0x8100, nd = g_soup + 0x8200, vb = g_soup + 0x8600, val = g_soup + 0x8700, out = g_soup + 0x8780; const uint32_t mi = 1 + Rand() % 4, mask = mi <= 2 ? 1u : 3u, n = Rand() % 5; uint32_t key[4], bk[4], ord[4]; for (uint32_t i = 0; i < n; i++) { key[i] = Rand(); uint32_t b = (key[i] ^ 0xDEADBEEFu) & mask; if (b >= mi) b -= (mask >> 1) + 1; bk[i] = b; ord[i] = i; } for (uint32_t i = 1; i < n; i++) for (uint32_t j = i; j > 0 && bk[ord[j - 1]] > bk[ord[j]]; j--) std::swap(ord[j - 1], ord[j]); uint32_t prev = S; for (uint32_t i = 0; i < n; i++) { const uint32_t p = nd + 0x20 * i; W32(p, S); W32(p + 4, prev); W32(p + 8, key[ord[i]]); W32(prev, p); prev = p; } W32(prev, S); W32(S + 4, prev); if (n == 0) W32(S, S); for (uint32_t b = 0; b < 12; b++) { uint32_t v = S; for (uint32_t i = 0; i < n; i++) if (bk[ord[i]] >= b && b < mi) { v = nd + 0x20 * i; break; } W32(vb + 4 * b, v); } W32(m + 0x8, S); W32(m + 0xC, Pick({n, 4 * mi + Rand() % 8})); W32(m + 0x14, vb); W32(m + 0x18, vb + 4 * (mi + 1 + Rand() % 4)); W32(m + 0x1C, vb + 0x30); W32(m + 0x20, mask); W32(m + 0x24, mi); W32(val, Pick({n ? key[Rand() % n] : 0u, Rand()})); c.ecx = m; W32(c.esp + 4, out); W32(c.esp + 8, val); }
            g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup());  // the allocator answers a block
            DT_CASE(c, base, 0078E4F0);
        }
    }
}
