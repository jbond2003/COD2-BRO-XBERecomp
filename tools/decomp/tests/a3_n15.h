// cases for agent 3 round 15: the script runtime's vector of 0x34-byte elements and word vector insert (0x1E5CE0,
// 0x1E6510) on hand-built vectors, the player's damage feedback (0x253B30), a sentient's aim with a random miss
// (0x206DC0), the actor slot freeing (0x20E0E0: a made-up actor table and the iterators' results from g_seq), the prone
// check (0x2DC6F0, its trace function the stand-in of 0x11D640) and the key event (0x2CD0C0: the key table and the
// client's state made up; Cbuf_AddText, overridden by src/game/pad_layout.cpp, runs as itself).
DT_FN(001E5CE0) DT_FN(001E6510) DT_FN(00253B30) DT_FN(00206DC0) DT_FN(0020E0E0) DT_FN(002DC6F0)
DT_FN(002CD0C0)

namespace a3_n15 {
using namespace dt;

// a vector {first, capacity, count} of `cap` elements of `size` bytes (first 0 sometimes when cap is 0)
inline uint32_t Vec3(uint32_t size, uint32_t cap, uint32_t count) {
    const uint32_t v = Buf(12);
    W32(v, cap || Rand() % 2 ? Buf(cap * size + 16) : 0), W32(v + 4, cap), W32(v + 8, count);
    return v;
}
// a zero-ended string in a block of its own
inline uint32_t Str(const char* s) {
    const uint32_t n = uint32_t(std::strlen(s)) + 1, a = Buf(n + 4);
    for (uint32_t i = 0; i < n; i++) W8(a + i, uint8_t(s[i]));
    return a;
}
}  // namespace a3_n15

DT_SUITE(a3_n15) {
    using namespace dt;
    using namespace a3_n15;
    X86Context c;

    for (int k = 0; k < 300; k++) {
        // DynArray_Resize52: as DynArray_Reserve28 with elements of 0x34 bytes (new ones set to the defaults)
        Reset();
        const uint32_t cap = Rand() % 6 ? Rand() % 10 : 0, cnt = cap ? Rand() % (cap + 1) : 0;
        const uint32_t v = Vec3(0x34, cap, cnt);
        const uint32_t n = Pick({0u, cnt, cnt + 1, cap, cap + 1, Rand() % 12});
        const uint32_t ncap = n + Rand() % 3;
        g_force = true, g_force_eax = Buf(ncap * 0x34 + 16);
        Frame(c, live, {n, ncap});
        c.ecx = v;
        DT_CASE(c, base, 001E5CE0);
        g_force = false;
    }
    for (int k = 0; k < 300; k++) {
        // std_vector_InsertN4_7: a word vector {+4 first, +8 last, +0xC end} (first 0 sometimes: an empty vector),
        // the position anywhere in it, a count of 0 to 12 (past the room or not; now and then huge, so the length
        // check throws), the value in a word
        Reset();
        const uint32_t v = Buf(16), size = Rand() % 10, room = size + Pick({0u, 1u, Rand() % 8, Rand() % 16});
        const uint32_t first = room == 0 && Rand() % 2 ? 0 : Buf(room * 4 + 16);
        W32(v + 4, first), W32(v + 8, first ? first + size * 4 : 0), W32(v + 0xC, first ? first + room * 4 : 0);
        const uint32_t pos = first ? first + (Rand() % (size + 1)) * 4 : 0, val = Buf(4);
        const uint32_t cnt = Rand() % 12 ? Pick({0u, 1u, Rand() % 4, Rand() % 13}) : 0x3FFFFFF0u + Rand() % 32;
        g_force = true, g_force_eax = Buf((room * 2 + cnt % 64 + 4) * 4);
        Frame(c, live, {pos, cnt, val});
        c.ecx = v;
        DT_CASE(c, base, 001E6510);
        g_force = false;
    }
    for (int k = 0; k < 300; k++) {
        // P_DamageFeedback: the entity (argument) and its client (+0x23C): the move type (+0x24, under 4 or not),
        // the damage count (+0x5D4) and health (+0x580) at, below or above 0, the blend (+0x4F0) near its cap,
        // the no-direction flag (+0x5E4), the rumble's next time (+0x634) against the level time, god mode (bit 0
        // of the entity's +0x2A4) and the health and its maximum (+0x100, +0x108, the maximum 0 sometimes)
        Reset();
        Keep k1(0x0098540C, 4);
        const uint32_t ent = Buf(0x300), cl = Buf(0x700);
        W32(ent + 0x23C, cl);
        W32(cl + 0x24, Pick({0u, 1u, 2u, 3u, 4u, 5u}));
        W32(cl + 0x5D4, Pick({0u, 1u, 1u + Rand() % 60, uint32_t(-1), 200u + Rand() % 100}));
        W32(cl + 0x580, Pick({0u, 1u + Rand() % 100, 1u + Rand() % 100, uint32_t(-5)}));
        WF(cl + 0x4F0, Rand() % 4 ? RandF(0, 200) : OddFloat());
        W32(cl + 0x5E4, Pick({0u, 0u, 1u}));
        for (uint32_t o = 0x5D8; o < 0x5E4; o += 4) WF(cl + o, RandF(-1, 1));
        const uint32_t now = Rand() % 100000;
        W32(0x0098540C, now);
        W32(cl + 0x634, Pick({now, now + 1, now - 1, now + Rand() % 1000, now - Rand() % 1000}));
        W32(ent + 0x2A4, Rand());
        W32(cl + 0x100, Pick({0u, Rand() % 200, uint32_t(-int(Rand() % 50)), Rand() % 200}));
        W32(cl + 0x108, Pick({0u, 100u, 1u + Rand() % 200}));
        Frame(c, live, {ent});
        DT_CASE(c, base, 00253B30);
    }
    for (int k = 0; k < 300; k++) {
        // Sentient_AimDirWithRandomMiss: the miss scale (0x8FF048) unset (0x83EE24's value) or set; the entity's
        // client (+0x23C) there or not, the AI flag (+0x240); the aim record's vectors random or zero
        Reset();
        Keep k1(0x008FF048, 4), k2(0x008DB488, 4), k3(0x0098A554, 8), k4(0x00984D00, 12);
        W32(0x008FF048, Rand() % 3 == 0 ? R32(0x0083EE24) : Bits(RandF(0, 2)));
        WF(0x0098A554, RandF(0, 1)), WF(0x0098A558, RandF(0, 5)), WF(0x00984D00, RandF(-1, 1));
        WF(0x00984D08, RandF(0, 10)), W32(0x008DB488, Rand());
        const uint32_t ent = Buf(0x300), cl = Buf(0x500), sent = Buf(0x40), rec = Buf(0x40);
        W32(ent + 0x23C, Rand() % 2 ? cl : 0), W32(ent + 0x240, Pick({0u, 0u, 1u})), W32(cl + 0x428, Rand() % 100);
        W32(sent, ent);
        for (uint32_t o = 0; o < 0x40; o += 4) WF(rec + o, Rand() % 6 ? RandF(-100, 100) : 0.0f);
        if (Rand() % 4 == 0) W32(rec + 0x18, 0), W32(rec + 0x1C, 0), W32(rec + 0x20, 0);
        Frame(c, live, {});
        c.edi = sent, c.esi = rec;
        DT_CASE(c, base, 00206DC0);
    }

    for (int k = 0; k < 400; k++) {
        // Actor_ForceFreeSlot: the actor table (0x985384, 32 entries, some empty or with +0x1360 below 0; +0x1382
        // the entry's index), the player from 0x24D700 (g_seq), then the iterators' (0x1FC0C0, 0x1FC060) and the
        // sight test's (0x209FC0) results: nodes of made-up entities or 0; the run cut off at the 38th call
        Reset();
        Keep k1(0x00985FE0, 4), k2(0x00985384, 0x80);
        const auto Ent = [&] {
            const uint32_t e = Buf(0x300);
            W32(e + 0x2A0, Rand() % 4 == 0 ? 4u : Rand() & ~4u);
            for (uint32_t o = 0x140; o < 0x14C; o += 4) WF(e + o, RandF(-500, 500));
            W32(e + 0x224, Rand() % 4);
            return e;
        };
        W32(0x00985FE0, Rand() % 8 == 0);
        for (uint32_t i = 0; i < 32; i++) {
            uint32_t a = 0;
            if (Rand() % 3 == 0) {
                a = Buf(0x1390);
                W32(a, Ent()), W32(a + 0x1360, Pick({0u, 3u, uint32_t(-1)}));
                const uint32_t info = Buf(8);
                W32(info + 4, Rand() % 40), W32(a + 4, info), W16(a + 0x1382, uint16_t(i));
            }
            W32(0x00985384 + i * 4, a);
        }
        const uint32_t player = Ent(), pc = Buf(0x100);
        W32(player + 0x244, Buf(16)), W32(player + 0x23C, pc);
        WF(pc + 0x9C, RandF(-180, 180)), WF(pc + 0xA0, RandF(-180, 180));
        if (R32(0x00985FE0)) g_seq.push_back(0);
        g_seq.push_back(player), g_seq.push_back(0);
        const uint32_t zero = Pick({2u, 4u, 8u});
        while (g_seq.size() < 40) {
            const uint32_t node = Buf(8);
            W32(node, Ent());
            g_seq.push_back(Rand() % zero == 0 ? 0 : node);
        }
        g_end_after = 38;
        Frame(c, live, {});
        DT_CASE(c, base, 0020E0E0);
    }

    for (int k = 0; k < 300; k++) {
        // BG_CheckProneValid: a dead body's mask or not (eax), the origin, radius, yaw and length, the outs there or
        // not, the trace function the stand-in of 0x11D640, the debug lines (0x950BCC) on or off
        Reset();
        Keep k1(0x00950BCC, 4);
        W32(0x00950BCC, Pick({0u, 0u, 1u}));
        const uint32_t org = Buf(16);
        for (uint32_t o = 0; o < 12; o += 4) WF(org + o, RandF(-1000, 1000));
        const auto Out = [&] { return Rand() % 3 ? Buf(4) : 0u; };
        const uint32_t o1 = Out(), o2 = Out(), o3 = Out();
        Frame(c, live, {Rand() % 64, org, Bits(RandF(5, 30)), Bits(RandF(-360, 360)), o1, o2, o3, 0x0011D640u,
                        Bits(RandF(0, 60)), Rand() % 4 ? Rand() & 0x0101u : Rand()});
        c.eax = Rand() % 2 ? 0 : Rand();
        DT_CASE(c, base, 002DC6F0);
    }

    for (int k = 0; k < 500; k++) {
        // CL_KeyEvent: the key (ecx: escape, space, enter, the console keys, 0xA2, 0x80 up, 0xC8, ';', '"', any
        // under 0x100), down or up (eax), the time; the key's entry (0x934258: down and repeats; its binding a +/-
        // command, a plain one or none), the down count (0x92EFF0), the client state (0x92BDF0) and catchers
        // (0x92BDF4), 0x9617A8, 0x934880, the menu flag 0x95F919; 0x29C2D0's result (g_force) with +0x20 set or not
        Reset();
        Keep k1(0x00934258, 0x800), k2(0x0092EFF0, 4), k3(0x0092BDF0, 8), k4(0x009617A8, 4), k5(0x00934880, 4);
        Keep k6(0x0095F919, 1), k7(0x00934330, 4), k8(0x0098B5C8, 8);
        const uint32_t key = Rand() % 3 ? Pick({0x1Bu, 0x20u, 0x0Du, 0x60u, 0x7Eu, 0xA2u, 0x80u, 0x81u, 0xC8u, 0xC9u,
                                                0x3Bu, 0x22u, 0x7Fu, 0xFFu, 0x41u})
                                        : Rand() % 0x100;
        W32(0x00934258 + key * 8, Pick({0u, 1u, 4u, 5u, 8u, Rand() % 64}));
        W32(0x0093425C + key * 8, Pick({0u, 0u, Str("+attack"), Str("+speed"), Str("toggleconsole"), Str("")}));
        W32(0x0092EFF0, Pick({0u, 1u, uint32_t(-1), 5u}));
        W32(0x0092BDF0, Pick({0u, 1u, 2u, 3u, 4u, 5u}));
        W32(0x0092BDF4, Rand() % 3 ? 0u : Rand() % 16);
        W32(0x009617A8, Pick({0u, 0u, 1u}));
        W8(0x00934880, uint8_t(Rand()));
        W8(0x0095F919, uint8_t(Pick({0u, 0u, 1u})));
        const uint32_t menu = Buf(0x40);
        W32(menu + 0x20, Pick({0u, 0u, 1u}));
        g_force = true, g_force_eax = menu;
        Frame(c, live, {Rand() % 100000});
        c.ecx = key, c.eax = Rand() % 2 ? 0 : Pick({1u, Rand()});
        DT_CASE(c, base, 002CD0C0);
        g_force = false;
    }
}
