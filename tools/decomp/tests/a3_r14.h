// cases for src/decomp/a3_r14.cpp. These functions loop over counts and lists in memory, and made-up memory
// (dt::Soup) gives them counts that never end, so their made-up cases come from the branch search (autotest.py, which
// stops a run that hangs); the hand cases below add the branches it misses
DT_FN(002374A0) DT_FN(0023CB30) DT_FN(0024F5F0) DT_FN(0027C290) DT_FN(0027C8F0) DT_FN(0027C990) DT_FN(0028C050)
DT_FN(0028F4B0) DT_FN(00290020) DT_FN(00297990) DT_FN(00297A60) DT_FN(00298E90) DT_FN(002991C0) DT_FN(00299670)
DT_FN(0029E3D0) DT_FN(0029EA50) DT_FN(002C3500) DT_FN(002C4020) DT_FN(002C5C60) DT_FN(002C77D0) DT_FN(002C9620)
DT_FN(002CD020) DT_FN(002EE600) DT_FN(002F0A50)

DT_SUITE(a3_r14_hand) {
    using namespace dt;
    X86Context c;
    constexpr uint32_t kSlot = 0x0097A968 + 0x53F * 8;  // the last entity handle slot
    for (int k = 0; k < 200; k++) {
        // FXCmd_Commit: no command, a command whose entity handle is live, stale or none, the instance count
        // (+0x910) 0 or not, the small heap's block (stood in) given or not, the list near its 0x200 limit
        {
            Keep k1(kSlot, 8);
            Soup(), SoupFrame(c, live);
            const uint32_t list = Buf(0x9000), cmd = Buf(0x200), inst = Buf(0x60), ent = Buf(0x300);
            c.esi = list;
            W32(list + 0x8D20, Pick({0, cmd, cmd, cmd}));
            W32(cmd + 0x1F0, Pick({0, 0x753F, 0x753F, 0x763F, 0x600}));
            W32(kSlot, ent), W32(kSlot + 4, 7);
            W32(list + 0x910, Pick({0, 0, 3}));
            W32(inst + 0x4C, Pick({0, 5, 0x1FF, 0x200}));
            W32(list, Pick({0, 5, 0x1FF, 0x200}));
            g_seq = {Pick({0, inst, inst}), Pick({0, inst}), Pick({0, inst}), Pick({0, 1})};
            DT_CASE(c, base, 00298E90);
        }
        // FS_Write: handle 0 or a live one (sync or not), lengths 0 to 100, fwrite (stood in) writing all, part,
        // nothing or failing
        {
            Keep k1(0x009477A0, 0x400);
            Soup(), SoupFrame(c, live);
            const uint32_t f = Pick({0, 1, 2, 3}), len = Pick({0, 1, 10, 100});
            W32(c.esp + 4, Buf(0x80)), W32(c.esp + 8, len), W32(c.esp + 12, f);
            for (uint32_t i = 0; i < 0x400; i += 4) W32(0x009477A0 + i, Rand() % 3 ? Buf(0x20) : 0);
            g_seq = {Pick({0, 0xFFFFFFFF, 1, len}), Pick({0, 0xFFFFFFFF, 1}), 0, 0, 0, 0};  // two 0s end the loop
            DT_CASE(c, base, 00297A60);
        }
        // Field_CharEvent: the control keys and the characters around the printable bounds, into a field (eax) with
        // its cursor and text (strlen) empty, short or full (255), overstrike on or off (0x92858C)
        {
            Keep k1(0x0092858C, 4);
            Soup(), SoupFrame(c, live);
            const uint32_t fld = Buf(0x140, true), n = Pick({0, 3, 10, 254, 255});
            for (uint32_t i = 0; i < n; i++) W8(fld + 0x1C + i, uint8_t('a' + i % 26));
            W32(fld, Pick({0, 1, n, n > 0 ? n - 1 : 0, 255}));
            W32(fld + 4, Pick({0, 2}));
            W32(0x0092858C, Pick({0, 1}));
            c.eax = fld;
            c.ebx = Pick({1, 3, 5, 8, 0x16, 0x1F, 0x20, 0x21, 0x41, 0x7E, 0x7F, 0x80, 0xFF});
            DT_CASE(c, base, 002C77D0);
        }
    }
}
