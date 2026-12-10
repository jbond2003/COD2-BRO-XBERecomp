// hand cases for functions of src/decomp/{cg,g,qcom,eng}_small6.cpp whose branches the generated cases and the
// branch search miss: callee results picked (g_seq), the globals they test set (Keep), the values they compare made
DT_FN(002F2890) DT_FN(002F2AD0)
X86_EXTERN_FUNC(sub_002F1E60);

DT_SUITE(small6_extra) {
    using namespace dt;
    X86Context c;
    // one client frame first (0x2F1E60, which CL_MapLoading calls): the port's hook on it (src/game/fov.cpp) does
    // one-time host work on its first call, which the original's run of the first case would meet and the decomp's not
    {
        Soup(), SoupFrame(c, live);
        sub_002F1E60(c, base);
    }
    for (int k = 0; k < 200; k++) {
        // CG_PlayerRespawned: a live entity handle, its serial matching or not, or out of range
        Soup(), SoupFrame(c, live), W32(c.esp + 4, Handle()), DT_CASE(c, base, 002726B0);
        // BadPlace_AddFromArgs: the allocation made or not, the kind 1 or another
        Soup(), SoupFrame(c, live), g_seq = {Pick({0, Buf(0x40)})}, W32(c.esp + 8, Pick({1, 0, 2, 0x101}));
        DT_CASE(c, base, 00205D80);
        // BadPlace_AddRecord, Live_CreateStreamReader, Live_CreateStreamReader2, FX_NewTagOrigin, FX_InitEmitter,
        // Scr_AddWaitEntry: the allocation made or not
        Soup(), SoupFrame(c, live), g_seq = {Pick({0, Buf(0x40)})}, DT_CASE(c, base, 00206020);
        Soup(), SoupFrame(c, live), g_seq = {Pick({0, Buf(0x40)})}, DT_CASE(c, base, 00224490);
        Soup(), SoupFrame(c, live), g_seq = {Pick({0, Buf(0x40)})}, DT_CASE(c, base, 00224B10);
        Soup(), SoupFrame(c, live), g_seq = {Pick({0, Buf(0x40)})}, DT_CASE(c, base, 00247150);
        Soup(), SoupFrame(c, live), c.edi = Buf(0x40), g_seq = {Pick({0, Buf(0x40)})}, DT_CASE(c, base, 002A4660);
        Soup(), SoupFrame(c, live), c.esi = Buf(0x40), g_seq = {Pick({0, Buf(0x40)})}, DT_CASE(c, base, 0029AD00);
        // Scr_LinkWaitNode: the entity's wait list there or not, made or not
        {
            Soup(), SoupFrame(c, live);
            c.edi = Buf(0x240, true), c.esi = Buf(0x10);
            if (Rand() % 2) W32(c.edi + 0x230, Buf(0x40));
            g_seq = {Pick({0, Buf(0x40)})};
            DT_CASE(c, base, 002BE290);
        }
        // Com_GetLocalTime: no output, or the time broken down or not
        Soup(), SoupFrame(c, live), c.esi = Pick({0, Buf(0x40)}), g_seq = {Pick({0, Buf(0x40)})};
        DT_CASE(c, base, 00293C80);
        // Zone_FindValueByHash, Zone_FindHashValue: the hash table's finds (0x231F0, in Zone_FindByHash) give an
        // index 0 or nothing; the entry's +8 zero or not
        for (uint32_t fn : {0x0029AD60u, 0x002C02A0u}) {
            Soup(), SoupFrame(c, live);
            g_seq.clear();
            for (int i = 0; i < 100; i++) g_seq.push_back(Rand() % 4 ? 0 : Buf(4, true));
            if (fn == 0x0029AD60u) DT_CASE(c, base, 0029AD60);
            else DT_CASE(c, base, 002C02A0);
        }
        // Stream_SetLoadPercent, Cvar_ResetFromString: the client count (0x934248) 0, 1 or more
        {
            Keep k1(0x00934248, 4);
            Soup(), SoupFrame(c, live), W32(0x00934248, Pick({0, 1, 2, 4, 0x80000000u}));
            DT_CASE(c, base, 0028C430);
            Soup(), SoupFrame(c, live), W32(0x00934248, Pick({0, 1, 2, 4, 0x80000000u}));
            g_seq = {Pick({0, Buf(0x20)})};
            DT_CASE(c, base, 0029E630);
        }
        // Quat_UnpackW1: the packed value -32768 (its square past 0x3FFF0001) or others
        {
            Soup(), SoupFrame(c, live);
            c.eax = Buf(4), c.esi = Buf(8);
            W32(c.eax, Pick({0x8000, 0x7FFF, 0x8001, 0, Rand() & 0xFFFF}));
            DT_CASE(c, base, 002381F0);
        }
        // Snd_IsAliasDefault: an alias whose volume range and distances are the defaults or not
        {
            const uint32_t i = 1 + Rand() % 200, e = 0x00965D00 + i * 0x30;
            Keep k2(e, 0x30);
            Soup(), SoupFrame(c, live);
            c.eax = Rand() % 8, c.ecx = Buf(0x40);
            W32(c.ecx + 0x18 + c.eax * 2, Rand() % 8 ? i : 0);
            const float lo = Rand() % 2 ? 1.0f : RandF(0.0f, 2.0f);
            WF(e, lo), WF(e + 4, Rand() % 3 ? lo : RandF(0.0f, 2.0f));
            W32(e + 8, Pick({0x00010001, 0x00020001, 0x00010002, Rand()}));
            DT_CASE(c, base, 002A8290);
        }
        // Com_FreeChecked: a block already freed (0xDEADDEAD) or not
        Soup(), SoupFrame(c, live), c.eax = Buf(0x10), W32(c.eax, Pick({0xDEADDEAD, Rand()}));
        DT_CASE(c, base, 002B2700);
        // CG_SelectWeaponSlot: allowed (0x971AA8 set, no blocking flags, the switch delay past) or not, every slot
        // from -1 to 8
        {
            Keep k4(0x00971AA8, 4), k5(0x0097257C, 4), k6(0x00972610, 4), k7(0x0097253C, 4), k8(0x0094C23C, 4);
            Keep k9(0x0094ABB4, 4), k10(0x00972948, 8);
            Soup(), SoupFrame(c, live);
            W32(0x00971AA8, Rand() % 8 ? 1 : 0), W32(0x0097257C, Rand() % 8 ? 0 : 0x4000);
            W32(0x00972610, Rand() % 8 ? 0 : 0x2000), W32(0x0097253C, 5000), W32(0x0094C23C, 1000);
            W32(0x0094ABB4, Rand() % 8 ? 300 : 9000);
            for (uint32_t i = 0; i < 8; i++) W8(0x00972948 + i, uint8_t(Rand() % 4 ? Rand() % 5 : 0));
            c.eax = uint32_t(int32_t(k % 10) - 1);
            g_seq = {Rand(), Rand(), Pick({0, 1}), Pick({0, 1})};
            DT_CASE(c, base, 0027C0F0);
        }
        // CL_FinishLoading: no branches (its client frame, 0x2F1E60, runs as itself)
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002F2AD0);
        // CL_MapLoading: no client game record, one with +0x20 clear, or set
        {
            Keep k3(0x00947704, 4);
            Soup(), SoupFrame(c, live);
            const uint32_t r = Buf(0x40);
            W32(r + 0x20, Pick({0, 1}));
            W32(0x00947704, Pick({0, r}));
            DT_CASE(c, base, 002F2890);
        }
    }
}
