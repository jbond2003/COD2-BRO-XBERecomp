// made-up cases for src/decomp/scr_fields.cpp: each copy run with the entity test, the key table and the found
// value made up in turn (dt::g_seq gives the stand-ins' results in order)

DT_FN(00129210) DT_FN(00129250) DT_FN(001292B0) DT_FN(00129350) DT_FN(00129830) DT_FN(00129BC0) DT_FN(00129C10)
DT_FN(00129CF0) DT_FN(00129ED0) DT_FN(00129F20) DT_FN(0012A9E0) DT_FN(0012AA30) DT_FN(0012AD00) DT_FN(0012B400)
DT_FN(0012B450) DT_FN(0012B580) DT_FN(0012B660) DT_FN(0012B690) DT_FN(0012B870) DT_FN(0012B970) DT_FN(0012BAF0)
DT_FN(0012BB80) DT_FN(0012BBD0) DT_FN(0012BE10) DT_FN(0012C010) DT_FN(0012C190) DT_FN(0012C1E0) DT_FN(0012C980)
DT_FN(0012DA10) DT_FN(0012DC90) DT_FN(0012DD40) DT_FN(0012DF40) DT_FN(0012DFE0) DT_FN(0012E100) DT_FN(0012E2A0)
DT_FN(0012E2F0) DT_FN(0012E510) DT_FN(0012EC30) DT_FN(001469C0) DT_FN(0018E320) DT_FN(0018E360) DT_FN(0018E400)
DT_FN(0018E820) DT_FN(0018EC80) DT_FN(0018ECB0) DT_FN(0018ED50) DT_FN(0018EDF0) DT_FN(0018F410) DT_FN(0018F450)
DT_FN(0018F890) DT_FN(0018F8D0) DT_FN(0018F970) DT_FN(0018FA70) DT_FN(0018FAB0) DT_FN(0018FB60) DT_FN(0018FCD0)
DT_FN(0018FE00) DT_FN(0018FE60) DT_FN(0018FEB0) DT_FN(0018FF80) DT_FN(00190070) DT_FN(00190270) DT_FN(00190450)
DT_FN(00190490) DT_FN(00190540) DT_FN(00190610) DT_FN(001909A0) DT_FN(00190A40) DT_FN(00190AD0) DT_FN(00190DD0)
DT_FN(00191230) DT_FN(001917A0) DT_FN(00191920) DT_FN(00191A30) DT_FN(00191B70) DT_FN(00191C10) DT_FN(00191D10)
DT_FN(00191E80) DT_FN(00191F20) DT_FN(001920E0) DT_FN(001923A0) DT_FN(001925B0) DT_FN(001925E0) DT_FN(001927C0)
DT_FN(00192B50) DT_FN(00192BF0) DT_FN(00192C90) DT_FN(00192DC0) DT_FN(001930F0) DT_FN(00193360) DT_FN(001935D0)
DT_FN(001937B0) DT_FN(00193AD0) DT_FN(00193B70) DT_FN(00193E30) DT_FN(00193E70) DT_FN(00194180) DT_FN(00194220)
DT_FN(00194280) DT_FN(001942C0) DT_FN(00194490) DT_FN(00194530) DT_FN(00194680) DT_FN(00194750) DT_FN(001947B0)
DT_FN(00194930) DT_FN(00194C50) DT_FN(00194E20) DT_FN(00194ED0) DT_FN(00195040) DT_FN(001950A0) DT_FN(001951F0)
DT_FN(00195230) DT_FN(001955D0) DT_FN(00195780) DT_FN(001958B0) DT_FN(001959E0) DT_FN(00195A80) DT_FN(00196060)
DT_FN(00196360) DT_FN(001963F0) DT_FN(00196740) DT_FN(00196780) DT_FN(00196830) DT_FN(00196C70) DT_FN(00196CC0)
DT_FN(00196E70) DT_FN(00196F80) DT_FN(00197470) DT_FN(00197550) DT_FN(001975F0) DT_FN(00197930) DT_FN(001979D0)
DT_FN(00197D00) DT_FN(00197EF0) DT_FN(00197F50) DT_FN(00198570) DT_FN(001A3E30) DT_FN(001A3F10) DT_FN(001A3FB0)
DT_FN(001A4050) DT_FN(001A40F0) DT_FN(001A4190) DT_FN(001A42C0) DT_FN(001A43A0) DT_FN(001A44E0)

namespace scr_fields_t {
constexpr uint32_t kPop0 = 0x0002AFB0;  // the entity test's stand-in
// a found value's address, or 0
inline uint32_t Found(uint32_t v) { const uint32_t a = dt::Buf(8); dt::W32(a, v); return dt::Rand() % 3 ? a : 0; }
}  // namespace scr_fields_t

// one case of a copy of the given kind
#define SF_INIT(addr)                                                              \
    Reset();                                                                       \
    g_seq = {MaybeZero(Buf(0x40)), Rand() % 2 ? Buf(8) : 0};                       \
    Frame(c, live, {Rand()});                                                      \
    DT_CASE(c, base, addr);
#define SF_TEST(addr, value)                                                       \
    Reset();                                                                       \
    g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, Found(value)};      \
    Frame(c, live, {Buf(8), Rand()});                                              \
    DT_CASE(c, base, addr);
#define SF_STRING(addr)                                                            \
    Reset();                                                                       \
    {                                                                              \
        const uint32_t s = Buf(8);                                                 \
        W32(s, MaybeZero(Rand()));                                                 \
        g_seq = {Pick({0, 1, Rand()}), Rand() % 4 ? Buf(0x40) : 0, s};             \
    }                                                                              \
    Frame(c, live, {Buf(8), Rand()});                                              \
    DT_CASE(c, base, addr);

DT_SUITE(scr_fields) {
    using namespace dt;
    using namespace scr_fields_t;
    X86Context c;
    Keep k1(0x00922214, 4);
    W32(0x00922214, kPop0);
    for (int k = 0; k < 40; k++) {
        SF_INIT(00129210)
        SF_TEST(00129250, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_INIT(001292B0)
        SF_INIT(00129350)
        SF_TEST(00129830, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_INIT(00129BC0)
        SF_TEST(00129C10, Rand() % 2 ? R32(0x00922EAC) : Bits(OddFloat()))
        SF_TEST(00129CF0, Rand() % 2 ? R32(0x00922EAC) : Bits(OddFloat()))
        SF_INIT(00129ED0)
        SF_TEST(00129F20, Rand() % 2 ? R32(0x00922EAC) : Bits(OddFloat()))
        SF_INIT(0012A9E0)
        SF_TEST(0012AA30, Rand() % 2 ? R32(0x00922EAC) : Bits(OddFloat()))
        SF_INIT(0012AD00)
        SF_INIT(0012B400)
        SF_TEST(0012B450, Rand() % 2 ? R32(0x00922EAC) : Bits(OddFloat()))
        SF_INIT(0012B580)
        SF_INIT(0012B660)
        SF_STRING(0012B690)
        SF_TEST(0012B870, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_INIT(0012B970)
        SF_INIT(0012BAF0)
        SF_INIT(0012BB80)
        SF_TEST(0012BBD0, Rand() % 2 ? R32(0x00922EAC) : Bits(OddFloat()))
        SF_INIT(0012BE10)
        SF_INIT(0012C010)
        SF_INIT(0012C190)
        SF_TEST(0012C1E0, Rand() % 2 ? R32(0x00922EAC) : Bits(OddFloat()))
        SF_INIT(0012C980)
        SF_INIT(0012DA10)
        SF_INIT(0012DC90)
        SF_INIT(0012DD40)
        SF_INIT(0012DF40)
        SF_INIT(0012DFE0)
        SF_TEST(0012E100, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_INIT(0012E2A0)
        SF_TEST(0012E2F0, Rand() % 2 ? R32(0x00922EAC) : Bits(OddFloat()))
        SF_TEST(0012E510, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_INIT(0012EC30)
        SF_INIT(001469C0)
        SF_INIT(0018E320)
        SF_TEST(0018E360, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_TEST(0018E400, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_INIT(0018E820)
        SF_INIT(0018EC80)
        SF_STRING(0018ECB0)
        SF_TEST(0018ED50, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_TEST(0018EDF0, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_INIT(0018F410)
        SF_TEST(0018F450, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_INIT(0018F890)
        SF_TEST(0018F8D0, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_TEST(0018F970, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_INIT(0018FA70)
        SF_TEST(0018FAB0, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_TEST(0018FB60, Rand() % 2 ? R32(0x00922EAC) : Bits(OddFloat()))
        SF_TEST(0018FCD0, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_TEST(0018FE00, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_INIT(0018FE60)
        SF_TEST(0018FEB0, Rand() % 2 ? R32(0x00922EAC) : Bits(OddFloat()))
        SF_TEST(0018FF80, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_INIT(00190070)
        SF_INIT(00190270)
        SF_INIT(00190450)
        SF_TEST(00190490, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_TEST(00190540, Rand() % 2 ? R32(0x00922EAC) : Bits(OddFloat()))
        SF_TEST(00190610, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_TEST(001909A0, Rand() % 2 ? R32(0x00922EB4) : Rand())
        SF_TEST(00190A40, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_STRING(00190AD0)
        SF_INIT(00190DD0)
        SF_TEST(00191230, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_STRING(001917A0)
        SF_INIT(00191920)
        SF_STRING(00191A30)
        SF_TEST(00191B70, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_TEST(00191C10, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_INIT(00191D10)
        SF_STRING(00191E80)
        SF_TEST(00191F20, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_TEST(001920E0, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_INIT(001923A0)
        SF_INIT(001925B0)
        SF_STRING(001925E0)
        SF_TEST(001927C0, Rand() % 2 ? R32(0x00922EAC) : Bits(OddFloat()))
        SF_STRING(00192B50)
        SF_TEST(00192BF0, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_TEST(00192C90, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_STRING(00192DC0)
        SF_TEST(001930F0, Rand() % 2 ? R32(0x00922EAC) : Bits(OddFloat()))
        SF_TEST(00193360, Rand() % 2 ? R32(0x00922EAC) : Bits(OddFloat()))
        SF_INIT(001935D0)
        SF_INIT(001937B0)
        SF_STRING(00193AD0)
        SF_TEST(00193B70, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_INIT(00193E30)
        SF_TEST(00193E70, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_TEST(00194180, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_TEST(00194220, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_INIT(00194280)
        SF_TEST(001942C0, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_STRING(00194490)
        SF_TEST(00194530, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_TEST(00194680, Rand() % 2 ? R32(0x00922EAC) : Bits(OddFloat()))
        SF_TEST(00194750, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_INIT(001947B0)
        SF_TEST(00194930, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_TEST(00194C50, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_TEST(00194E20, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_TEST(00194ED0, Rand() % 2 ? R32(0x00922EAC) : Bits(OddFloat()))
        SF_TEST(00195040, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_INIT(001950A0)
        SF_INIT(001951F0)
        SF_TEST(00195230, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_TEST(001955D0, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_STRING(00195780)
        SF_STRING(001958B0)
        SF_TEST(001959E0, Rand() % 2 ? R32(0x00922EB4) : Rand())
        SF_TEST(00195A80, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_INIT(00196060)
        SF_TEST(00196360, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_STRING(001963F0)
        SF_INIT(00196740)
        SF_TEST(00196780, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_TEST(00196830, Rand() % 2 ? R32(0x00922EAC) : Bits(OddFloat()))
        SF_INIT(00196C70)
        SF_TEST(00196CC0, Rand() % 2 ? R32(0x00922EAC) : Bits(OddFloat()))
        SF_TEST(00196E70, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_INIT(00196F80)
        SF_INIT(00197470)
        SF_STRING(00197550)
        SF_TEST(001975F0, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_TEST(00197930, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_TEST(001979D0, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_TEST(00197D00, Rand() % 2 ? R32(0x00922EAC) : Bits(OddFloat()))
        SF_STRING(00197EF0)
        SF_INIT(00197F50)
        SF_TEST(00198570, Rand() % 2 ? R32(0x00922EC0) : Rand())
        SF_INIT(001A3E30)
        SF_TEST(001A3F10, MaybeZero(Rand()))
        SF_TEST(001A3FB0, MaybeZero(Rand()))
        SF_TEST(001A4050, MaybeZero(Rand()))
        SF_TEST(001A40F0, MaybeZero(Rand()))
        SF_TEST(001A4190, MaybeZero(Rand()))
        SF_INIT(001A42C0)
        SF_TEST(001A43A0, MaybeZero(Rand()))
        SF_TEST(001A44E0, MaybeZero(Rand()))
    }
}
#undef SF_INIT
#undef SF_TEST
#undef SF_STRING
