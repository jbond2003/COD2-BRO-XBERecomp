// made-up cases for src/decomp/sys_small.cpp, scr_native_small.cpp and game_small.cpp: the functions whose branches
// the random search of autotest.py does not reach (callee results used as indexes or pointers, script imports called
// through the import table, objects with vtables). The rest of those files is checked by autotest.py's search and in
// play. Each case lists its stand-ins' results in call order (g_seq), worked out from the path the results choose.

DT_FN(000C5270) DT_FN(000C7220) DT_FN(000C9EA0) DT_FN(000CAC20) DT_FN(000DCE20) DT_FN(0011A390) DT_FN(0011F5D0)
DT_FN(00124A30) DT_FN(0012A500) DT_FN(0012BCF0) DT_FN(0017ADA0) DT_FN(0017B0C0) DT_FN(0017B270) DT_FN(0017B2F0)
DT_FN(0017E370) DT_FN(00198BA0) DT_FN(00198F00) DT_FN(0019E050) DT_FN(001A1600) DT_FN(001ACB60) DT_FN(001B4DA0)
DT_FN(002F4A50) DT_FN(00305330) DT_FN(00306030) DT_FN(003061E0)

namespace rest_t {
using namespace dt;
// a block whose first word is one of the values a caller tests (0, -1, or a made-up word)
inline uint32_t PB(uint32_t n = 0x400) {
    const uint32_t p = Buf(n);
    W32(p, Pick({0, 0xFFFFFFFF, Rand(), Rand()}));
    return p;
}
// a pointer result that may be null
inline uint32_t Z() { return Rand() % 3 ? PB() : 0; }
// the script string lookups: 0x11DB20 (object or null), 0x11DB70 (field or null), then 0x11EA10 (the field made)
// when it was null; the field's first word from `first`
inline void Field(std::vector<uint32_t>& s, uint32_t first) {
    s.push_back(Z());
    const uint32_t f = Z();
    s.push_back(f);
    const uint32_t made = f ? f : PB();
    if (!f) s.push_back(made);
    W32(made, first);
}
}  // namespace rest_t

DT_SUITE(rest_small) {
    using namespace dt;
    using namespace rest_t;
    X86Context c;
    Keep k1(0x0090A8E0, 4), k2(0x00920810, 4), k3(0x009222F0, 4), k4(0x009221C4, 4), k5(0x008CD4E8, 4),
        k6(0x008CD4F4, 4), k7(0x008CD500, 4), k8(0x00922928, 4), k9(0x0092216C, 4), k10(0x00922960, 4),
        k11(0x00922990, 4), k12(0x009224E0, 4);
    constexpr uint32_t kRet0 = 0x0002B0A0;  // a stand-in that pops nothing (the script imports are cdecl)
    constexpr uint32_t kRet0C = 0x001E76AA;  // a stand-in that pops 0x0C
    for (uint32_t a : {0x009222F0u, 0x009221C4u, 0x00922928u, 0x0092216Cu, 0x00922960u, 0x00922990u, 0x009224E0u})
        W32(a, kRet0);
    g_force = true;
    for (int k = 0; k < 60; k++) {
        // sound sources by handle: not found, a null table (index 0 only), the reference count below, at and past 1
        Reset();
        g_force_eax = PB();
        {
            const uint32_t tab = MaybeZero(Buf(0xF8 * 3));
            if (tab)
                for (uint32_t i = 0; i < 3; i++) W32(tab + i * 0xF8 + 0xF4, Pick({0, 1, 2, 0xFFFFFFFB}));
            W32(0x0090A8E0, tab);
            g_seq = {tab ? Pick({0xFFFFFFFF, 0, 1, 2}) : Pick({0xFFFFFFFF, 0})};
            Frame(c, live, {Rand()});
            DT_CASE(c, base, 000C5270);
        }
        // a stream packet read: the buffer's offset below or past the size, the read's status words
        Reset();
        g_force_eax = PB();
        {
            const uint32_t obj = Buf(0x200), stream = Buf(0x10), vt = Buf(0x40);
            for (uint32_t i = 0; i < 0x40; i += 4) W32(vt + i, kRet0C);
            W32(stream, vt);
            W32(obj + 0x2C, stream);
            W32(obj + 0x34, Buf(0x100));
            W32(obj + 0x60, 0x100 + Rand() % 0x2000);
            W32(obj + 0x58, Rand() % 0x4000);
            g_seq = {Pick({0, 1, 0x8000000A, 0x80004004, 0x80000001})};
            Frame(c, live, {Rand() % 4, Buf(8)});
            c.ecx = obj;
            DT_CASE(c, base, 000C7220);
        }
        // file request progress: not found, a null table (index 0), found
        Reset();
        g_force_eax = PB();
        {
            const uint32_t tab = MaybeZero(Buf(0x44 * 3));
            W32(0x00920810, tab);
            g_seq = {tab ? Pick({0xFFFFFFFF, 0, 1, 2}) : Pick({0xFFFFFFFF, 0}), Rand()};
            Frame(c, live, {Rand(), Buf(8)});
            DT_CASE(c, base, 000C9EA0);
        }
        // requests of a file aborted: the request list walked (CB5E0 first, then CB440 and CB600 by turns, CA0E0 for
        // each request of the file); a request found by its handle always (the game reads it unchecked)
        Reset();
        g_force_eax = PB();
        {
            const uint32_t tab = Buf(0x44 * 3), key = Rand();
            for (uint32_t i = 0; i < 3; i++) W32(tab + i * 0x44 + 0xC, Rand() % 2 ? key : Rand());
            W32(0x00920810, tab);
            std::vector<uint32_t> s;
            uint32_t cur = Pick({0xFFFFFFFF, 0, 1, 3});
            s.push_back(cur);
            for (int n = 0; cur != 0xFFFFFFFF; n++) {
                const uint32_t i = Rand() % 3;
                s.push_back(i);
                cur = n >= 4 || Rand() % 3 == 0 ? 0xFFFFFFFF : Rand() % 4;
                s.push_back(cur);
                if (R32(tab + i * 0x44 + 0xC) == key) s.push_back(Rand());
            }
            g_seq = s;
            Frame(c, live, {key});
            DT_CASE(c, base, 000CAC20);
        }
        // a DirectSound object made: the allocation or the constructor failing, or both working
        Reset();
        g_force_eax = PB();
        g_seq = {Rand() % 3 ? Buf(0x900) : 0, Rand() % 3 ? Buf(0x900) : 0};
        Frame(c, live, {Rand(), Buf(8)});
        DT_CASE(c, base, 000DCE20);
        // a script import through the table
        Reset();
        g_force_eax = Rand();
        Frame(c, live, {Buf(8), Rand(), Rand(), Rand()});
        DT_CASE(c, base, 0011A390);
        // the script's argument strings: none to five
        Reset();
        g_force_eax = Rand();
        g_seq = {0, Rand(), Rand() % 6};  // call 0 is _chkstk (stood in since 07ee71d)
        Frame(c, live, {Rand(), Rand(), Buf(0x20)});
        DT_CASE(c, base, 0011F5D0);
        // three fields by name hash, read into ecx or set from edx
        Reset();
        Frame(c, live, {});
        c.eax = Pick({0x0038B194, 0x0038B194 + 0x0A903F19, 0x0038B194 + 0x0A903F1A, Rand()});
        c.ecx = MaybeZero(Buf(8));
        DT_CASE(c, base, 00124A30);
        // vector fields: the object or the field missing (made with the default vector)
        for (int i = 0; i < 2; i++) {
            Reset();
            g_force_eax = PB();
            g_seq = {Z(), Z(), PB()};
            Frame(c, live, {Rand()});
            if (i == 0) DT_CASE(c, base, 0012A500); else DT_CASE(c, base, 0012BCF0);
        }
        // script threads started with 5, 9, 6 and 7 values: the allocation failing or not
        for (int i = 0; i < 4; i++) {
            Reset();
            g_force_eax = Rand();
            g_seq = {Z()};
            Frame(c, live, {Rand(), Rand(), Rand(), Rand(), Rand(), Rand(), Buf(8), Buf(8), Buf(8), Buf(8), Buf(8),
                            Buf(8), Buf(8), Buf(8), Buf(8), Buf(8)});
            switch (i) {
            case 0: DT_CASE(c, base, 0017ADA0); break;
            case 1: DT_CASE(c, base, 0017B0C0); break;
            case 2: DT_CASE(c, base, 0017B270); break;
            default: DT_CASE(c, base, 0017B2F0); break;
            }
        }
        // a pointer vector resized: empty, grown, the same, shrunk
        Reset();
        g_force_eax = Rand();
        {
            const uint32_t v = Buf(0x10), n = Rand() % 6;
            const uint32_t data = Rand() % 4 ? Buf(0x40) : 0;
            W32(v + 4, data);
            W32(v + 8, data ? data + n * 4 : Rand());
            Frame(c, live, {Rand() % 8, Rand()});
            c.ecx = v;
            DT_CASE(c, base, 0017E370);
        }
        // type tests: an undefined value, none, another type
        Reset();
        g_force_eax = Rand();
        g_seq = {Pick({R32(0x00922EC0), Rand()})};
        Frame(c, live, {Buf(8), Pick({0, 0xFFFFFFFF, Rand()})});
        DT_CASE(c, base, 00198BA0);
        Reset();
        g_force_eax = PB();
        g_seq = {PB()};
        Frame(c, live, {Buf(8), Pick({0xFFFFFFFF, Rand()})});
        DT_CASE(c, base, 00198F00);
        // counters reset unless a flag is set: each field found or made
        Reset();
        g_force_eax = PB();
        {
            std::vector<uint32_t> s;
            const uint32_t flag = Buf(8);
            kernel::G<uint8_t>(flag) = (Rand() % 2 ? 0 : uint8_t(Rand()));
            s.push_back(flag);
            if (!kernel::G<uint8_t>(flag)) {
                Field(s, Rand());
                s.push_back(Z());     // 0x11DB20
                s.push_back(PB());    // 0x458DA0
                s.push_back(Rand());  // 0x11D600
                Field(s, Rand());
            }
            g_seq = s;
            Frame(c, live, {Rand()});
            DT_CASE(c, base, 0019E050);
        }
        // a field tested when a flag is set
        Reset();
        g_force_eax = PB();
        {
            std::vector<uint32_t> s;
            const uint32_t flag = Buf(8);
            kernel::G<uint8_t>(flag) = (Rand() % 2 ? 0 : uint8_t(Rand()));
            s.push_back(flag);
            if (kernel::G<uint8_t>(flag)) Field(s, MaybeZero(Rand()));
            g_seq = s;
            Frame(c, live, {Buf(8), Rand()});
            DT_CASE(c, base, 001A1600);
        }
        // a timer field reset: its handle at +0x20 freed when there is one
        Reset();
        g_force_eax = PB();
        {
            std::vector<uint32_t> s;
            for (int i = 0; i < 4; i++) {
                s.push_back(Z());
                const uint32_t f = PB();
                s.push_back(f);
                if (i == 2) {
                    W32(f + 0x20, MaybeZero(Rand()));
                    if (R32(f + 0x20)) s.push_back(Rand());
                }
            }
            g_seq = s;
            Frame(c, live, {Rand()});
            DT_CASE(c, base, 001ACB60);
        }
        // a counter field updated when it is not the undefined value
        Reset();
        g_force_eax = PB();
        {
            std::vector<uint32_t> s = {Rand()};
            const uint32_t v = Rand() % 2 ? R32(0x00922EB4) : Rand();
            Field(s, v);
            if (v != R32(0x00922EB4)) {
                Field(s, Rand());
                s.push_back(Rand());
            }
            g_seq = s;
            Frame(c, live, {Rand()});
            DT_CASE(c, base, 001B4DA0);
        }
        // team names: each of the six or none
        Reset();
        g_force_eax = Rand();
        {
            std::vector<uint32_t> s;
            const int hit = Rand() % 7;
            for (int i = 0; i < 6; i++) s.push_back(i == hit ? (Rand() | 1) : (Rand() & ~0xFFu));
            g_seq = s;
            Frame(c, live, {});
            c.esi = Rand();
            c.edi = Buf(8);
            DT_CASE(c, base, 002F4A50);
        }
        // entities spawned at a point: with or without an owner, a name, a class name; the item spawn failing or not
        Reset();
        g_force_eax = Rand();
        {
            const uint32_t ent = Buf(0x400);
            W32(ent + 0x25C, MaybeZero(Rand()));
            g_seq = {ent};
            const uint32_t name = Buf(8);
            W32(name, MaybeZero(Rand()));
            Frame(c, live, {Rand(), Buf(0x10), name, MaybeZero(Buf(0x40))});
            DT_CASE(c, base, 00305330);
        }
        Reset();
        g_force_eax = Rand();
        {
            const uint32_t ent = Buf(0x400);
            W32(ent + 0x25C, MaybeZero(Rand()));
            W32(ent + 0x258, MaybeZero(Rand()));
            g_seq = {ent};
            const uint32_t n1 = Buf(8), n2 = Buf(8);
            W32(n1, MaybeZero(Rand()));
            W32(n2, MaybeZero(Rand()));
            Frame(c, live, {n1, Rand(), n2, Buf(0x10), Buf(0x10), MaybeZero(Buf(0x40))});
            DT_CASE(c, base, 00306030);
        }
        Reset();
        g_force_eax = Rand();
        {
            const uint32_t ent = Buf(0x400);
            W32(ent + 0x25C, MaybeZero(Rand()));
            g_seq = {ent, Rand(), Rand(), MaybeZero(Rand())};
            const uint32_t name = Buf(8);
            W32(name, MaybeZero(Rand()));
            Frame(c, live, {name, Buf(0x10), MaybeZero(Buf(0x40))});
            DT_CASE(c, base, 003061E0);
        }
    }
    g_force = false;
}
