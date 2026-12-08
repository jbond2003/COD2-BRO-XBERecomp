// made-up cases for src/decomp/crt_hand.cpp and lahf_large.cpp: _ftol2 (an x87 argument, every rounding mode), the
// 12-byte long double multiply (exponents at its overflow and underflow edges, mantissas that carry), the anim
// parameter defaults (arguments at the unset value, defaults unset too), the script box test (made-up vectors
// through the vector getter) and FxOp1d5_Draw (a made-up element, view and quad batch). The rest of those files is checked by autotest.py's search and in play.

DT_FN(001F0BF4) DT_FN(001F9939) DT_FN(0016FA40) DT_FN(00131180) DT_FN(000A6E40)

namespace a1r21 {
using namespace dt;
// a double for _ftol2: integers, halves, fractions, both signs, large and tiny, zeros
inline double FtolArg() {
    const double s = Rand() & 1 ? -1.0 : 1.0;
    switch (Rand() % 8) {
        case 0: return s * double(Rand() % 1000);
        case 1: return s * (double(Rand() % 1000) + 0.5);
        case 2: return s * double(RandF(0.0f, 4.0f));
        case 3: return s * double(Rand()) * double(Rand() % 0x10000);
        case 4: return s * std::ldexp(1.0, int(Rand() % 63));
        case 5: return s * (std::ldexp(1.0, int(Rand() % 52)) + double(RandF(0.0f, 1.0f)));
        case 6: return s * 1e-30;
        default: return s * 0.0;
    }
}
// a 12-byte long double: five mantissa words (zero, random, all ones) and a sign and exponent word
inline uint32_t Ld12(uint32_t exp) {
    const uint32_t p = Buf(12);
    const uint32_t kind = Rand() % 4;
    for (uint32_t i = 0; i < 10; i += 2)
        W16(p + i, uint16_t(kind == 0 ? 0 : kind == 1 ? 0xFFFF : Rand()));
    if (kind == 3) W16(p + 8, uint16_t(R32(p + 8) | 0x8000));
    W16(p + 10, uint16_t((Rand() & 1 ? 0x8000 : 0) | (exp & 0x7FFF)));
    return p;
}
inline uint32_t Exp() {
    switch (Rand() % 7) {
        case 0: return 0;
        case 1: return 0x7FFF;
        case 2: return 0x3FFF + Rand() % 64 - 32;
        case 3: return 0x5FFE + Rand() % 8 - 4;  // two of them sum near 0xBFFD
        case 4: return 0x1FE0 + Rand() % 8 - 4;  // near 0x3FBF
        case 5: return Rand() % 0x7FFF;
        default: return 1 + Rand() % 4;
    }
}
// a word that is a float or the unset value
inline uint32_t FloatOr(uint32_t unset) { return Rand() % 2 ? unset : Bits(RandF(-100.0f, 100.0f)); }
}  // namespace a1r21

DT_SUITE(a1_r21) {
    using namespace dt;
    using namespace a1r21;
    X86Context c;
    Keep k1(0x00922EAC, 4), k2(0x00922EE0, 4), k3(0x00922B20, 4), k4(0x00922428, 4), k5(0x00922EEC, 4);
    constexpr uint32_t kRet0 = 0x0002B0A0;  // a stand-in that pops nothing (the vector getters are cdecl)
    W32(0x00922B20, kRet0);
    W32(0x00922428, kRet0);
    const uint32_t unset = Bits(-12345.5f);
    W32(0x00922EAC, unset);
    static const uint16_t kFcw[] = {0x027F, 0x037F, 0x067F, 0x0A7F, 0x0E7F, 0x007F};
    for (int k = 0; k < 400; k++) {
        // _ftol2: st0 truncated whatever the control word's rounding and precision
        Reset();
        Frame(c, live, {});
        c.fcw = kFcw[Rand() % 6];
        x87_push(c, FtolArg());
        DT_CASE(c, base, 001F0BF4);
    }
    for (int k = 0; k < 400; k++) {
        // the long double multiply: exponents and their sum at the edges, zero, infinite, carrying mantissas
        Reset();
        const uint32_t a = Ld12(Exp()), b = Ld12(Exp());
        Frame(c, live, {a, b});
        DT_CASE(c, base, 001F9939);
    }
    for (int k = 0; k < 200; k++) {
        // the anim parameter defaults: each of the three floats at the unset value or not, the defaults the lookups
        // return at the unset value or not; then the vector getters and the call on
        Reset();
        W32(0x00922EE0, Buf(0x800));
        g_seq.clear();
        for (int i = 0; i < 10; i++) {
            const uint32_t p = Buf(16);
            W32(p, FloatOr(unset));
            W32(p + 4, Bits(RandF(-100.0f, 100.0f)));
            W32(p + 8, Bits(RandF(-100.0f, 100.0f)));
            g_seq.push_back(p);
        }
        Frame(c, live, {Rand(), FloatOr(unset), FloatOr(unset), FloatOr(unset), Rand(), Rand(), Rand(), Rand()});
        DT_CASE(c, base, 0016FA40);
    }
    for (int k = 0; k < 200; k++) {
        // the script box test: made-up vectors from the getter (small, so the three bounds are met or not), the
        // field values from the stand-ins of 0x12A500 and 0x12BCF0
        Reset();
        W32(0x00922EEC, Rand());
        g_seq.clear();
        for (int i = 0; i < 12; i++) {
            const uint32_t p = Buf(16);
            for (uint32_t j = 0; j < 12; j += 4) W32(p + j, Bits(Rand() % 5 ? RandF(-4.0f, 4.0f) : 0.0f));
            g_seq.push_back(p);
        }
        Frame(c, live, {Buf(4), Rand(), Rand(), Rand(), Rand(), Rand()});
        DT_CASE(c, base, 00131180);
    }
    Keep k6(0x0090259C, 4), k7(0x00909984, 4);
    for (int k = 0; k < 300; k++) {
        // FxOp1d5_Draw: an element (ecx) with its material's sizes, 0 to 3 items and their data, a made-up view
        // matrix and scale, the quad batch reserve (third stand-in call) null or a buffer
        Reset();
        const uint32_t obj = Buf(0x100), mat = Buf(0x40), view = Buf(0x300), data = Buf(0x400);
        for (uint32_t i = 0; i < 0x100; i += 4) WF(obj + i, RandF(-2.0f, 2.0f));
        for (uint32_t i = 0; i < 0x300; i += 4) WF(view + i, Rand() % 4 ? RandF(-1.0f, 1.0f) : 0.0f);
        for (uint32_t i = 0; i < 0x400; i += 4) WF(data + i, RandF(-2.0f, 2.0f));
        W32(obj + 0x80, mat);
        W32(mat + 0x20, Rand());
        W32(mat + 0x24, Rand());
        for (uint32_t i = 0x28; i < 0x36; i += 2) W16(mat + i, uint16_t(int16_t(Rand() % 3 ? 1 + Rand() % 64 : -int(1 + Rand() % 64))));
        W32(obj + 0x74, Pick({0, 1, 2, 3}));
        W32(obj + 0x70, data);
        W32(0x0090259C, view);
        WF(0x00909984, Rand() % 4 ? RandF(0.0f, 2.0f) : 0.0f);
        g_seq = {Rand(), Rand(), Rand(), Rand() % 4 ? Buf(0x800) : 0, Rand(), Rand(), Rand(), Rand()};
        Frame(c, live, {Rand(), Rand()});
        c.ecx = obj;
        DT_CASE(c, base, 000A6E40);
    }
}
