// script / MONS1 mission section, agent 1 round 70: mons1 level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_mons1_CallScriptSlotsE30 (006D6BF0): a piece of FUN_006d6a70 (+0x180); calls the script interface's slots 0x922E30 to 0x922E58 by a selector; the script interface's 0x922E30, 0x922E34, 0x922E3C, 0x922E38, 0x922E40, 0x922E44, 0x922E48, 0x922E4C, 0x922E50, 0x922E54, 0x922E58
void BroLvl_mons1_CallScriptSlotsE30(X86Context& c) {
    Push(c, 0xC2FFFFE9u);  // 006D6BF0 push 0xC2FFFFE9
    Push(c, 0x0u);  // 006D6BF5 push 0x00
    CallAt(c, R32(0x922E30u), 0x006D6BFD);  // 006D6BF7 call [0x00922E30]
    Push(c, 0x3F800000u);  // 006D6BFD push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 006D6C02 push 0x3DCCCCCD
    Push(c, 0x0u);  // 006D6C07 push 0x00
    CallAt(c, R32(0x922E34u), 0x006D6C0F);  // 006D6C09 call [0x00922E34]
    Push(c, 0x3E1999DDu);  // 006D6C0F push 0x3E1999DD
    Push(c, 0x3D0F5C29u);  // 006D6C14 push 0x3D0F5C29
    Push(c, 0x0u);  // 006D6C19 push 0x00
    Push(c, 0x0u);  // 006D6C1B push 0x00
    CallAt(c, R32(0x922E3Cu), 0x006D6C23);  // 006D6C1D call [0x00922E3C]
    Push(c, 0x44490000u);  // 006D6C23 push 0x44490000
    Push(c, 0x44480000u);  // 006D6C28 push 0x44480000
    Push(c, 0x0u);  // 006D6C2D push 0x00
    Push(c, 0x0u);  // 006D6C2F push 0x00
    CallAt(c, R32(0x922E38u), 0x006D6C37);  // 006D6C31 call [0x00922E38]
    Push(c, 0x3E4CCCCDu);  // 006D6C37 push 0x3E4CCCCD
    Push(c, 0xBD0F5C29u);  // 006D6C3C push 0xBD0F5C29
    Push(c, 0x1u);  // 006D6C41 push 0x01
    Push(c, 0x0u);  // 006D6C43 push 0x00
    CallAt(c, R32(0x922E3Cu), 0x006D6C4B);  // 006D6C45 call [0x00922E3C]
    c.esp = c.esp + 0x44u;  // 006D6C4B add esp, 0x44
    Push(c, 0x44480000u);  // 006D6C4E push 0x44480000
    Push(c, 0x44480000u);  // 006D6C53 push 0x44480000
    Push(c, 0x1u);  // 006D6C58 push 0x01
    Push(c, 0x0u);  // 006D6C5A push 0x00
    CallAt(c, R32(0x922E38u), 0x006D6C62);  // 006D6C5C call [0x00922E38]
    Push(c, 0x3E4CCC47u);  // 006D6C62 push 0x3E4CCC47
    Push(c, 0xB6C9539Cu);  // 006D6C67 push 0xB6C9539C
    Push(c, 0x2u);  // 006D6C6C push 0x02
    Push(c, 0x0u);  // 006D6C6E push 0x00
    CallAt(c, R32(0x922E3Cu), 0x006D6C76);  // 006D6C70 call [0x00922E3C]
    Push(c, 0x44480000u);  // 006D6C76 push 0x44480000
    Push(c, 0x44480000u);  // 006D6C7B push 0x44480000
    Push(c, 0x2u);  // 006D6C80 push 0x02
    Push(c, 0x0u);  // 006D6C82 push 0x00
    CallAt(c, R32(0x922E38u), 0x006D6C8A);  // 006D6C84 call [0x00922E38]
    Push(c, 0xC5BB8000u);  // 006D6C8A push 0xC5BB8000
    Push(c, 0x46E74000u);  // 006D6C8F push 0x46E74000
    Push(c, 0x0u);  // 006D6C94 push 0x00
    Push(c, 0x0u);  // 006D6C96 push 0x00
    CallAt(c, R32(0x922E40u), 0x006D6C9E);  // 006D6C98 call [0x00922E40]
    c.esp = c.esp + 0x40u;  // 006D6C9E add esp, 0x40
    Push(c, 0x43340000u);  // 006D6CA1 push 0x43340000
    Push(c, 0x0u);  // 006D6CA6 push 0x00
    Push(c, 0x0u);  // 006D6CA8 push 0x00
    CallAt(c, R32(0x922E44u), 0x006D6CB0);  // 006D6CAA call [0x00922E44]
    Push(c, 0x479C5480u);  // 006D6CB0 push 0x479C5480
    Push(c, 0x0u);  // 006D6CB5 push 0x00
    Push(c, 0x0u);  // 006D6CB7 push 0x00
    CallAt(c, R32(0x922E48u), 0x006D6CBF);  // 006D6CB9 call [0x00922E48]
    Push(c, 0x42333430u);  // 006D6CBF push 0x42333430
    Push(c, 0x0u);  // 006D6CC4 push 0x00
    Push(c, 0x0u);  // 006D6CC6 push 0x00
    CallAt(c, R32(0x922E4Cu), 0x006D6CCE);  // 006D6CC8 call [0x00922E4C]
    Push(c, 0x40A19989u);  // 006D6CCE push 0x40A19989
    Push(c, 0x0u);  // 006D6CD3 push 0x00
    Push(c, 0x0u);  // 006D6CD5 push 0x00
    CallAt(c, R32(0x922E50u), 0x006D6CDD);  // 006D6CD7 call [0x00922E50]
    Push(c, 0x0u);  // 006D6CDD push 0x00
    Push(c, 0x0u);  // 006D6CDF push 0x00
    Push(c, 0x0u);  // 006D6CE1 push 0x00
    CallAt(c, R32(0x922E54u), 0x006D6CE9);  // 006D6CE3 call [0x00922E54]
    Push(c, 0x3DCCCCCDu);  // 006D6CE9 push 0x3DCCCCCD
    Push(c, 0x0u);  // 006D6CEE push 0x00
    Push(c, 0x0u);  // 006D6CF0 push 0x00
    CallAt(c, R32(0x922E58u), 0x006D6CF8);  // 006D6CF2 call [0x00922E58]
    c.esp = c.esp + 0x48u;  // 006D6CF8 add esp, 0x48
    Push(c, 0xC6EA6000u);  // 006D6CFB push 0xC6EA6000
    Push(c, 0x461C4000u);  // 006D6D00 push 0x461C4000
    Push(c, 0x1u);  // 006D6D05 push 0x01
    Push(c, 0x0u);  // 006D6D07 push 0x00
    CallAt(c, R32(0x922E40u), 0x006D6D0F);  // 006D6D09 call [0x00922E40]
    Push(c, 0x42B41991u);  // 006D6D0F push 0x42B41991
    Push(c, 0x1u);  // 006D6D14 push 0x01
    Push(c, 0x0u);  // 006D6D16 push 0x00
    CallAt(c, R32(0x922E44u), 0x006D6D1E);  // 006D6D18 call [0x00922E44]
    Push(c, 0x479C4080u);  // 006D6D1E push 0x479C4080
    Push(c, 0x1u);  // 006D6D23 push 0x01
    Push(c, 0x0u);  // 006D6D25 push 0x00
    CallAt(c, R32(0x922E48u), 0x006D6D2D);  // 006D6D27 call [0x00922E48]
    Push(c, 0x42B5332Cu);  // 006D6D2D push 0x42B5332C
    Push(c, 0x1u);  // 006D6D32 push 0x01
    Push(c, 0x0u);  // 006D6D34 push 0x00
    CallAt(c, R32(0x922E4Cu), 0x006D6D3C);  // 006D6D36 call [0x00922E4C]
    Push(c, 0x40C99922u);  // 006D6D3C push 0x40C99922
    Push(c, 0x1u);  // 006D6D41 push 0x01
    Push(c, 0x0u);  // 006D6D43 push 0x00
    CallAt(c, R32(0x922E50u), 0x006D6D4B);  // 006D6D45 call [0x00922E50]
    c.esp = c.esp + 0x40u;  // 006D6D4B add esp, 0x40
    Push(c, 0x0u);  // 006D6D4E push 0x00
    Push(c, 0x1u);  // 006D6D50 push 0x01
    Push(c, 0x0u);  // 006D6D52 push 0x00
    CallAt(c, R32(0x922E54u), 0x006D6D5A);  // 006D6D54 call [0x00922E54]
    Push(c, 0x3E7FF36Bu);  // 006D6D5A push 0x3E7FF36B
    Push(c, 0x1u);  // 006D6D5F push 0x01
    Push(c, 0x0u);  // 006D6D61 push 0x00
    CallAt(c, R32(0x922E58u), 0x006D6D69);  // 006D6D63 call [0x00922E58]
    Push(c, 0x0u);  // 006D6D69 push 0x00
    Push(c, 0x0u);  // 006D6D6B push 0x00
    Push(c, 0x2u);  // 006D6D6D push 0x02
    Push(c, 0x0u);  // 006D6D6F push 0x00
    CallAt(c, R32(0x922E40u), 0x006D6D77);  // 006D6D71 call [0x00922E40]
    Push(c, 0x0u);  // 006D6D77 push 0x00
    Push(c, 0x2u);  // 006D6D79 push 0x02
    Push(c, 0x0u);  // 006D6D7B push 0x00
    CallAt(c, R32(0x922E44u), 0x006D6D83);  // 006D6D7D call [0x00922E44]
    Push(c, 0x3F800000u);  // 006D6D83 push 0x3F800000
    Push(c, 0x2u);  // 006D6D88 push 0x02
    Push(c, 0x0u);  // 006D6D8A push 0x00
    CallAt(c, R32(0x922E48u), 0x006D6D92);  // 006D6D8C call [0x00922E48]
    c.esp = c.esp + 0x40u;  // 006D6D92 add esp, 0x40
    Push(c, 0x3F800000u);  // 006D6D95 push 0x3F800000
    Push(c, 0x2u);  // 006D6D9A push 0x02
    Push(c, 0x0u);  // 006D6D9C push 0x00
    CallAt(c, R32(0x922E4Cu), 0x006D6DA4);  // 006D6D9E call [0x00922E4C]
    Push(c, 0x0u);  // 006D6DA4 push 0x00
    Push(c, 0x2u);  // 006D6DA6 push 0x02
    Push(c, 0x0u);  // 006D6DA8 push 0x00
    CallAt(c, R32(0x922E50u), 0x006D6DB0);  // 006D6DAA call [0x00922E50]
    Push(c, 0x0u);  // 006D6DB0 push 0x00
    Push(c, 0x2u);  // 006D6DB2 push 0x02
    Push(c, 0x0u);  // 006D6DB4 push 0x00
    CallAt(c, R32(0x922E54u), 0x006D6DBC);  // 006D6DB6 call [0x00922E54]
    Push(c, 0x0u);  // 006D6DBC push 0x00
    Push(c, 0x2u);  // 006D6DBE push 0x02
    Push(c, 0x0u);  // 006D6DC0 push 0x00
    CallAt(c, R32(0x922E58u), 0x006D6DC8);  // 006D6DC2 call [0x00922E58]
    Push(c, 0x0u);  // 006D6DC8 push 0x00
    Push(c, 0x0u);  // 006D6DCA push 0x00
    Push(c, 0x3u);  // 006D6DCC push 0x03
    Push(c, 0x0u);  // 006D6DCE push 0x00
    CallAt(c, R32(0x922E40u), 0x006D6DD6);  // 006D6DD0 call [0x00922E40]
    c.esp = c.esp + 0x40u;  // 006D6DD6 add esp, 0x40
    Push(c, 0x0u);  // 006D6DD9 push 0x00
    Push(c, 0x3u);  // 006D6DDB push 0x03
    Push(c, 0x0u);  // 006D6DDD push 0x00
    CallAt(c, R32(0x922E44u), 0x006D6DE5);  // 006D6DDF call [0x00922E44]
    Push(c, 0x3F800000u);  // 006D6DE5 push 0x3F800000
    Push(c, 0x3u);  // 006D6DEA push 0x03
    Push(c, 0x0u);  // 006D6DEC push 0x00
    CallAt(c, R32(0x922E48u), 0x006D6DF4);  // 006D6DEE call [0x00922E48]
    Push(c, 0x3F800000u);  // 006D6DF4 push 0x3F800000
    Push(c, 0x3u);  // 006D6DF9 push 0x03
    Push(c, 0x0u);  // 006D6DFB push 0x00
    CallAt(c, R32(0x922E4Cu), 0x006D6E03);  // 006D6DFD call [0x00922E4C]
    Push(c, 0x0u);  // 006D6E03 push 0x00
    Push(c, 0x3u);  // 006D6E05 push 0x03
    Push(c, 0x0u);  // 006D6E07 push 0x00
    CallAt(c, R32(0x922E50u), 0x006D6E0F);  // 006D6E09 call [0x00922E50]
    Push(c, 0x0u);  // 006D6E0F push 0x00
    Push(c, 0x3u);  // 006D6E11 push 0x03
    Push(c, 0x0u);  // 006D6E13 push 0x00
    CallAt(c, R32(0x922E54u), 0x006D6E1B);  // 006D6E15 call [0x00922E54]
    Push(c, 0x0u);  // 006D6E1B push 0x00
    Push(c, 0x3u);  // 006D6E1D push 0x03
    Push(c, 0x0u);  // 006D6E1F push 0x00
    CallAt(c, R32(0x922E58u), 0x006D6E27);  // 006D6E21 call [0x00922E58]
    c.esp = c.esp + 0x48u;  // 006D6E27 add esp, 0x48
    Push(c, 0x41000000u);  // 006D6E2A push 0x41000000
    Push(c, 0x1u);  // 006D6E2F push 0x01
    CallAt(c, R32(0x922E30u), 0x006D6E37);  // 006D6E31 call [0x00922E30]
    Push(c, 0x3F800000u);  // 006D6E37 push 0x3F800000
    Push(c, 0x3ECCCCCDu);  // 006D6E3C push 0x3ECCCCCD
    Push(c, 0x1u);  // 006D6E41 push 0x01
    CallAt(c, R32(0x922E34u), 0x006D6E49);  // 006D6E43 call [0x00922E34]
    Push(c, 0x3CCCCCCDu);  // 006D6E49 push 0x3CCCCCCD
    Push(c, 0x3D4CCCCDu);  // 006D6E4E push 0x3D4CCCCD
    Push(c, 0x0u);  // 006D6E53 push 0x00
    Push(c, 0x1u);  // 006D6E55 push 0x01
    CallAt(c, R32(0x922E3Cu), 0x006D6E5D);  // 006D6E57 call [0x00922E3C]
    Push(c, 0x44480000u);  // 006D6E5D push 0x44480000
    Push(c, 0x44480000u);  // 006D6E62 push 0x44480000
    Push(c, 0x0u);  // 006D6E67 push 0x00
    Push(c, 0x1u);  // 006D6E69 push 0x01
    CallAt(c, R32(0x922E38u), 0x006D6E71);  // 006D6E6B call [0x00922E38]
    Push(c, 0xBD4CCCCDu);  // 006D6E71 push 0xBD4CCCCD
    Push(c, 0x3D851EB8u);  // 006D6E76 push 0x3D851EB8
    Push(c, 0x1u);  // 006D6E7B push 0x01
    Push(c, 0x1u);  // 006D6E7D push 0x01
    CallAt(c, R32(0x922E3Cu), 0x006D6E85);  // 006D6E7F call [0x00922E3C]
    c.esp = c.esp + 0x44u;  // 006D6E85 add esp, 0x44
    Push(c, 0x43C80000u);  // 006D6E88 push 0x43C80000
    Push(c, 0x43CA0000u);  // 006D6E8D push 0x43CA0000
    Push(c, 0x1u);  // 006D6E92 push 0x01
    Push(c, 0x1u);  // 006D6E94 push 0x01
    CallAt(c, R32(0x922E38u), 0x006D6E9C);  // 006D6E96 call [0x00922E38]
    Push(c, 0x0u);  // 006D6E9C push 0x00
    Push(c, 0x3D4CCCCDu);  // 006D6E9E push 0x3D4CCCCD
    Push(c, 0x2u);  // 006D6EA3 push 0x02
    Push(c, 0x1u);  // 006D6EA5 push 0x01
    CallAt(c, R32(0x922E3Cu), 0x006D6EAD);  // 006D6EA7 call [0x00922E3C]
    Push(c, 0x44480000u);  // 006D6EAD push 0x44480000
    Push(c, 0x44480000u);  // 006D6EB2 push 0x44480000
    Push(c, 0x2u);  // 006D6EB7 push 0x02
    Push(c, 0x1u);  // 006D6EB9 push 0x01
    CallAt(c, R32(0x922E38u), 0x006D6EC1);  // 006D6EBB call [0x00922E38]
    Push(c, 0xC6834000u);  // 006D6EC1 push 0xC6834000
    Push(c, 0x46C80000u);  // 006D6EC6 push 0x46C80000
    Push(c, 0x0u);  // 006D6ECB push 0x00
    Push(c, 0x1u);  // 006D6ECD push 0x01
    CallAt(c, R32(0x922E40u), 0x006D6ED5);  // 006D6ECF call [0x00922E40]
    c.esp = c.esp + 0x40u;  // 006D6ED5 add esp, 0x40
    Push(c, 0x0u);  // 006D6ED8 push 0x00
    Push(c, 0x0u);  // 006D6EDA push 0x00
    Push(c, 0x1u);  // 006D6EDC push 0x01
    CallAt(c, R32(0x922E44u), 0x006D6EE4);  // 006D6EDE call [0x00922E44]
    Push(c, 0x476A6100u);  // 006D6EE4 push 0x476A6100
    Push(c, 0x0u);  // 006D6EE9 push 0x00
    Push(c, 0x1u);  // 006D6EEB push 0x01
    CallAt(c, R32(0x922E48u), 0x006D6EF3);  // 006D6EED call [0x00922E48]
    Push(c, 0x44004000u);  // 006D6EF3 push 0x44004000
    Push(c, 0x0u);  // 006D6EF8 push 0x00
    Push(c, 0x1u);  // 006D6EFA push 0x01
    CallAt(c, R32(0x922E4Cu), 0x006D6F02);  // 006D6EFC call [0x00922E4C]
    Push(c, 0x4100CCC7u);  // 006D6F02 push 0x4100CCC7
    Push(c, 0x0u);  // 006D6F07 push 0x00
    Push(c, 0x1u);  // 006D6F09 push 0x01
    CallAt(c, R32(0x922E50u), 0x006D6F11);  // 006D6F0B call [0x00922E50]
    Push(c, 0x0u);  // 006D6F11 push 0x00
    Push(c, 0x0u);  // 006D6F13 push 0x00
    Push(c, 0x1u);  // 006D6F15 push 0x01
    CallAt(c, R32(0x922E54u), 0x006D6F1D);  // 006D6F17 call [0x00922E54]
    Push(c, 0x3E99999Au);  // 006D6F1D push 0x3E99999A
    Push(c, 0x0u);  // 006D6F22 push 0x00
    Push(c, 0x1u);  // 006D6F24 push 0x01
    CallAt(c, R32(0x922E58u), 0x006D6F2C);  // 006D6F26 call [0x00922E58]
    c.esp = c.esp + 0x48u;  // 006D6F2C add esp, 0x48
    Push(c, 0xC5ED8000u);  // 006D6F2F push 0xC5ED8000
    Push(c, 0x46866000u);  // 006D6F34 push 0x46866000
    Push(c, 0x1u);  // 006D6F39 push 0x01
    Push(c, 0x1u);  // 006D6F3B push 0x01
    CallAt(c, R32(0x922E40u), 0x006D6F43);  // 006D6F3D call [0x00922E40]
    Push(c, 0x42B80000u);  // 006D6F43 push 0x42B80000
    Push(c, 0x1u);  // 006D6F48 push 0x01
    Push(c, 0x1u);  // 006D6F4A push 0x01
    CallAt(c, R32(0x922E44u), 0x006D6F52);  // 006D6F4C call [0x00922E44]
    Push(c, 0x46EA6200u);  // 006D6F52 push 0x46EA6200
    Push(c, 0x1u);  // 006D6F57 push 0x01
    Push(c, 0x1u);  // 006D6F59 push 0x01
    CallAt(c, R32(0x922E48u), 0x006D6F61);  // 006D6F5B call [0x00922E48]
    Push(c, 0x43510000u);  // 006D6F61 push 0x43510000
    Push(c, 0x1u);  // 006D6F66 push 0x01
    Push(c, 0x1u);  // 006D6F68 push 0x01
    CallAt(c, R32(0x922E4Cu), 0x006D6F70);  // 006D6F6A call [0x00922E4C]
    Push(c, 0x40BFFFF1u);  // 006D6F70 push 0x40BFFFF1
    Push(c, 0x1u);  // 006D6F75 push 0x01
    Push(c, 0x1u);  // 006D6F77 push 0x01
    CallAt(c, R32(0x922E50u), 0x006D6F7F);  // 006D6F79 call [0x00922E50]
    c.esp = c.esp + 0x40u;  // 006D6F7F add esp, 0x40
    Push(c, 0x0u);  // 006D6F82 push 0x00
    Push(c, 0x1u);  // 006D6F84 push 0x01
    Push(c, 0x1u);  // 006D6F86 push 0x01
    CallAt(c, R32(0x922E54u), 0x006D6F8E);  // 006D6F88 call [0x00922E54]
    Push(c, 0x3E1EB852u);  // 006D6F8E push 0x3E1EB852
    Push(c, 0x1u);  // 006D6F93 push 0x01
    Push(c, 0x1u);  // 006D6F95 push 0x01
    CallAt(c, R32(0x922E58u), 0x006D6F9D);  // 006D6F97 call [0x00922E58]
    Push(c, 0x0u);  // 006D6F9D push 0x00
    Push(c, 0x0u);  // 006D6F9F push 0x00
    Push(c, 0x2u);  // 006D6FA1 push 0x02
    Push(c, 0x1u);  // 006D6FA3 push 0x01
    CallAt(c, R32(0x922E40u), 0x006D6FAB);  // 006D6FA5 call [0x00922E40]
    Push(c, 0x0u);  // 006D6FAB push 0x00
    Push(c, 0x2u);  // 006D6FAD push 0x02
    Push(c, 0x1u);  // 006D6FAF push 0x01
    CallAt(c, R32(0x922E44u), 0x006D6FB7);  // 006D6FB1 call [0x00922E44]
    Push(c, 0x3F800000u);  // 006D6FB7 push 0x3F800000
    Push(c, 0x2u);  // 006D6FBC push 0x02
    Push(c, 0x1u);  // 006D6FBE push 0x01
    CallAt(c, R32(0x922E48u), 0x006D6FC6);  // 006D6FC0 call [0x00922E48]
    c.esp = c.esp + 0x40u;  // 006D6FC6 add esp, 0x40
    Push(c, 0x3F800000u);  // 006D6FC9 push 0x3F800000
    Push(c, 0x2u);  // 006D6FCE push 0x02
    Push(c, 0x1u);  // 006D6FD0 push 0x01
    CallAt(c, R32(0x922E4Cu), 0x006D6FD8);  // 006D6FD2 call [0x00922E4C]
    Push(c, 0x0u);  // 006D6FD8 push 0x00
    Push(c, 0x2u);  // 006D6FDA push 0x02
    Push(c, 0x1u);  // 006D6FDC push 0x01
    CallAt(c, R32(0x922E50u), 0x006D6FE4);  // 006D6FDE call [0x00922E50]
    Push(c, 0x0u);  // 006D6FE4 push 0x00
    Push(c, 0x2u);  // 006D6FE6 push 0x02
    Push(c, 0x1u);  // 006D6FE8 push 0x01
    CallAt(c, R32(0x922E54u), 0x006D6FF0);  // 006D6FEA call [0x00922E54]
    Push(c, 0x0u);  // 006D6FF0 push 0x00
    Push(c, 0x2u);  // 006D6FF2 push 0x02
    Push(c, 0x1u);  // 006D6FF4 push 0x01
    CallAt(c, R32(0x922E58u), 0x006D6FFC);  // 006D6FF6 call [0x00922E58]
    Push(c, 0x0u);  // 006D6FFC push 0x00
    Push(c, 0x0u);  // 006D6FFE push 0x00
    Push(c, 0x3u);  // 006D7000 push 0x03
    Push(c, 0x1u);  // 006D7002 push 0x01
    CallAt(c, R32(0x922E40u), 0x006D700A);  // 006D7004 call [0x00922E40]
    c.esp = c.esp + 0x40u;  // 006D700A add esp, 0x40
    Push(c, 0x0u);  // 006D700D push 0x00
    Push(c, 0x3u);  // 006D700F push 0x03
    Push(c, 0x1u);  // 006D7011 push 0x01
    CallAt(c, R32(0x922E44u), 0x006D7019);  // 006D7013 call [0x00922E44]
    Push(c, 0x3F800000u);  // 006D7019 push 0x3F800000
    Push(c, 0x3u);  // 006D701E push 0x03
    Push(c, 0x1u);  // 006D7020 push 0x01
    CallAt(c, R32(0x922E48u), 0x006D7028);  // 006D7022 call [0x00922E48]
    Push(c, 0x3F800000u);  // 006D7028 push 0x3F800000
    Push(c, 0x3u);  // 006D702D push 0x03
    Push(c, 0x1u);  // 006D702F push 0x01
    CallAt(c, R32(0x922E4Cu), 0x006D7037);  // 006D7031 call [0x00922E4C]
    Push(c, 0x0u);  // 006D7037 push 0x00
    Push(c, 0x3u);  // 006D7039 push 0x03
    Push(c, 0x1u);  // 006D703B push 0x01
    CallAt(c, R32(0x922E50u), 0x006D7043);  // 006D703D call [0x00922E50]
    Push(c, 0x0u);  // 006D7043 push 0x00
    Push(c, 0x3u);  // 006D7045 push 0x03
    Push(c, 0x1u);  // 006D7047 push 0x01
    CallAt(c, R32(0x922E54u), 0x006D704F);  // 006D7049 call [0x00922E54]
    Push(c, 0x0u);  // 006D704F push 0x00
    Push(c, 0x3u);  // 006D7051 push 0x03
    Push(c, 0x1u);  // 006D7053 push 0x01
    CallAt(c, R32(0x922E58u), 0x006D705B);  // 006D7055 call [0x00922E58]
    c.esp = c.esp + 0x48u;  // 006D705B add esp, 0x48
    Push(c, 0xC32A0000u);  // 006D705E push 0xC32A0000
    Push(c, 0x2u);  // 006D7063 push 0x02
    CallAt(c, R32(0x922E30u), 0x006D706B);  // 006D7065 call [0x00922E30]
    Push(c, 0x3F800000u);  // 006D706B push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 006D7070 push 0x3DCCCCCD
    Push(c, 0x2u);  // 006D7075 push 0x02
    CallAt(c, R32(0x922E34u), 0x006D707D);  // 006D7077 call [0x00922E34]
    Push(c, 0x3E1999DDu);  // 006D707D push 0x3E1999DD
    Push(c, 0x3D0F5C29u);  // 006D7082 push 0x3D0F5C29
    Push(c, 0x0u);  // 006D7087 push 0x00
    Push(c, 0x2u);  // 006D7089 push 0x02
    CallAt(c, R32(0x922E3Cu), 0x006D7091);  // 006D708B call [0x00922E3C]
    Push(c, 0x44490000u);  // 006D7091 push 0x44490000
    Push(c, 0x44480000u);  // 006D7096 push 0x44480000
    Push(c, 0x0u);  // 006D709B push 0x00
    Push(c, 0x2u);  // 006D709D push 0x02
    CallAt(c, R32(0x922E38u), 0x006D70A5);  // 006D709F call [0x00922E38]
    Push(c, 0x3E4CCCCDu);  // 006D70A5 push 0x3E4CCCCD
    Push(c, 0xBD0F5C29u);  // 006D70AA push 0xBD0F5C29
    Push(c, 0x1u);  // 006D70AF push 0x01
    Push(c, 0x2u);  // 006D70B1 push 0x02
    CallAt(c, R32(0x922E3Cu), 0x006D70B9);  // 006D70B3 call [0x00922E3C]
    c.esp = c.esp + 0x44u;  // 006D70B9 add esp, 0x44
    Push(c, 0x44480000u);  // 006D70BC push 0x44480000
    Push(c, 0x44480000u);  // 006D70C1 push 0x44480000
    Push(c, 0x1u);  // 006D70C6 push 0x01
    Push(c, 0x2u);  // 006D70C8 push 0x02
    CallAt(c, R32(0x922E38u), 0x006D70D0);  // 006D70CA call [0x00922E38]
    Push(c, 0x3E4CCC47u);  // 006D70D0 push 0x3E4CCC47
    Push(c, 0xB6C9539Cu);  // 006D70D5 push 0xB6C9539C
    Push(c, 0x2u);  // 006D70DA push 0x02
    Push(c, 0x2u);  // 006D70DC push 0x02
    CallAt(c, R32(0x922E3Cu), 0x006D70E4);  // 006D70DE call [0x00922E3C]
    Push(c, 0x44480000u);  // 006D70E4 push 0x44480000
    Push(c, 0x44480000u);  // 006D70E9 push 0x44480000
    Push(c, 0x2u);  // 006D70EE push 0x02
    Push(c, 0x2u);  // 006D70F0 push 0x02
    CallAt(c, R32(0x922E38u), 0x006D70F8);  // 006D70F2 call [0x00922E38]
    Push(c, 0xC5BB8000u);  // 006D70F8 push 0xC5BB8000
    Push(c, 0x46E74000u);  // 006D70FD push 0x46E74000
    Push(c, 0x0u);  // 006D7102 push 0x00
    Push(c, 0x2u);  // 006D7104 push 0x02
    CallAt(c, R32(0x922E40u), 0x006D710C);  // 006D7106 call [0x00922E40]
    c.esp = c.esp + 0x40u;  // 006D710C add esp, 0x40
    Push(c, 0x43340000u);  // 006D710F push 0x43340000
    Push(c, 0x0u);  // 006D7114 push 0x00
    Push(c, 0x2u);  // 006D7116 push 0x02
    CallAt(c, R32(0x922E44u), 0x006D711E);  // 006D7118 call [0x00922E44]
    Push(c, 0x479C5480u);  // 006D711E push 0x479C5480
    Push(c, 0x0u);  // 006D7123 push 0x00
    Push(c, 0x2u);  // 006D7125 push 0x02
    CallAt(c, R32(0x922E48u), 0x006D712D);  // 006D7127 call [0x00922E48]
    Push(c, 0x42333430u);  // 006D712D push 0x42333430
    Push(c, 0x0u);  // 006D7132 push 0x00
    Push(c, 0x2u);  // 006D7134 push 0x02
    CallAt(c, R32(0x922E4Cu), 0x006D713C);  // 006D7136 call [0x00922E4C]
    Push(c, 0x40A19989u);  // 006D713C push 0x40A19989
    Push(c, 0x0u);  // 006D7141 push 0x00
    Push(c, 0x2u);  // 006D7143 push 0x02
    CallAt(c, R32(0x922E50u), 0x006D714B);  // 006D7145 call [0x00922E50]
    Push(c, 0x0u);  // 006D714B push 0x00
    Push(c, 0x0u);  // 006D714D push 0x00
    Push(c, 0x2u);  // 006D714F push 0x02
    CallAt(c, R32(0x922E54u), 0x006D7157);  // 006D7151 call [0x00922E54]
    Push(c, 0x3DCCCCCDu);  // 006D7157 push 0x3DCCCCCD
    Push(c, 0x0u);  // 006D715C push 0x00
    Push(c, 0x2u);  // 006D715E push 0x02
    CallAt(c, R32(0x922E58u), 0x006D7166);  // 006D7160 call [0x00922E58]
    c.esp = c.esp + 0x48u;  // 006D7166 add esp, 0x48
    Push(c, 0xC6EA6000u);  // 006D7169 push 0xC6EA6000
    Push(c, 0x461C4000u);  // 006D716E push 0x461C4000
    Push(c, 0x1u);  // 006D7173 push 0x01
    Push(c, 0x2u);  // 006D7175 push 0x02
    CallAt(c, R32(0x922E40u), 0x006D717D);  // 006D7177 call [0x00922E40]
    Push(c, 0x42B41991u);  // 006D717D push 0x42B41991
    Push(c, 0x1u);  // 006D7182 push 0x01
    Push(c, 0x2u);  // 006D7184 push 0x02
    CallAt(c, R32(0x922E44u), 0x006D718C);  // 006D7186 call [0x00922E44]
    Push(c, 0x479C4080u);  // 006D718C push 0x479C4080
    Push(c, 0x1u);  // 006D7191 push 0x01
    Push(c, 0x2u);  // 006D7193 push 0x02
    CallAt(c, R32(0x922E48u), 0x006D719B);  // 006D7195 call [0x00922E48]
    Push(c, 0x42B5332Cu);  // 006D719B push 0x42B5332C
    Push(c, 0x1u);  // 006D71A0 push 0x01
    Push(c, 0x2u);  // 006D71A2 push 0x02
    CallAt(c, R32(0x922E4Cu), 0x006D71AA);  // 006D71A4 call [0x00922E4C]
    Push(c, 0x40C99922u);  // 006D71AA push 0x40C99922
    Push(c, 0x1u);  // 006D71AF push 0x01
    Push(c, 0x2u);  // 006D71B1 push 0x02
    CallAt(c, R32(0x922E50u), 0x006D71B9);  // 006D71B3 call [0x00922E50]
    c.esp = c.esp + 0x40u;  // 006D71B9 add esp, 0x40
    Push(c, 0x0u);  // 006D71BC push 0x00
    Push(c, 0x1u);  // 006D71BE push 0x01
    Push(c, 0x2u);  // 006D71C0 push 0x02
    CallAt(c, R32(0x922E54u), 0x006D71C8);  // 006D71C2 call [0x00922E54]
    Push(c, 0x3E7FF36Bu);  // 006D71C8 push 0x3E7FF36B
    Push(c, 0x1u);  // 006D71CD push 0x01
    Push(c, 0x2u);  // 006D71CF push 0x02
    CallAt(c, R32(0x922E58u), 0x006D71D7);  // 006D71D1 call [0x00922E58]
    Push(c, 0x0u);  // 006D71D7 push 0x00
    Push(c, 0x0u);  // 006D71D9 push 0x00
    Push(c, 0x2u);  // 006D71DB push 0x02
    Push(c, 0x2u);  // 006D71DD push 0x02
    CallAt(c, R32(0x922E40u), 0x006D71E5);  // 006D71DF call [0x00922E40]
    Push(c, 0x0u);  // 006D71E5 push 0x00
    Push(c, 0x2u);  // 006D71E7 push 0x02
    Push(c, 0x2u);  // 006D71E9 push 0x02
    CallAt(c, R32(0x922E44u), 0x006D71F1);  // 006D71EB call [0x00922E44]
    Push(c, 0x3F800000u);  // 006D71F1 push 0x3F800000
    Push(c, 0x2u);  // 006D71F6 push 0x02
    Push(c, 0x2u);  // 006D71F8 push 0x02
    CallAt(c, R32(0x922E48u), 0x006D7200);  // 006D71FA call [0x00922E48]
    c.esp = c.esp + 0x40u;  // 006D7200 add esp, 0x40
    Push(c, 0x3F800000u);  // 006D7203 push 0x3F800000
    Push(c, 0x2u);  // 006D7208 push 0x02
    Push(c, 0x2u);  // 006D720A push 0x02
    CallAt(c, R32(0x922E4Cu), 0x006D7212);  // 006D720C call [0x00922E4C]
    Push(c, 0x0u);  // 006D7212 push 0x00
    Push(c, 0x2u);  // 006D7214 push 0x02
    Push(c, 0x2u);  // 006D7216 push 0x02
    CallAt(c, R32(0x922E50u), 0x006D721E);  // 006D7218 call [0x00922E50]
    Push(c, 0x0u);  // 006D721E push 0x00
    Push(c, 0x2u);  // 006D7220 push 0x02
    Push(c, 0x2u);  // 006D7222 push 0x02
    CallAt(c, R32(0x922E54u), 0x006D722A);  // 006D7224 call [0x00922E54]
    Push(c, 0x0u);  // 006D722A push 0x00
    Push(c, 0x2u);  // 006D722C push 0x02
    Push(c, 0x2u);  // 006D722E push 0x02
    CallAt(c, R32(0x922E58u), 0x006D7236);  // 006D7230 call [0x00922E58]
    Push(c, 0x0u);  // 006D7236 push 0x00
    Push(c, 0x0u);  // 006D7238 push 0x00
    Push(c, 0x3u);  // 006D723A push 0x03
    Push(c, 0x2u);  // 006D723C push 0x02
    CallAt(c, R32(0x922E40u), 0x006D7244);  // 006D723E call [0x00922E40]
    c.esp = c.esp + 0x40u;  // 006D7244 add esp, 0x40
    Push(c, 0x0u);  // 006D7247 push 0x00
    Push(c, 0x3u);  // 006D7249 push 0x03
    Push(c, 0x2u);  // 006D724B push 0x02
    CallAt(c, R32(0x922E44u), 0x006D7253);  // 006D724D call [0x00922E44]
    Push(c, 0x3F800000u);  // 006D7253 push 0x3F800000
    Push(c, 0x3u);  // 006D7258 push 0x03
    Push(c, 0x2u);  // 006D725A push 0x02
    CallAt(c, R32(0x922E48u), 0x006D7262);  // 006D725C call [0x00922E48]
    Push(c, 0x3F800000u);  // 006D7262 push 0x3F800000
    Push(c, 0x3u);  // 006D7267 push 0x03
    Push(c, 0x2u);  // 006D7269 push 0x02
    CallAt(c, R32(0x922E4Cu), 0x006D7271);  // 006D726B call [0x00922E4C]
    Push(c, 0x0u);  // 006D7271 push 0x00
    Push(c, 0x3u);  // 006D7273 push 0x03
    Push(c, 0x2u);  // 006D7275 push 0x02
    CallAt(c, R32(0x922E50u), 0x006D727D);  // 006D7277 call [0x00922E50]
    Push(c, 0x0u);  // 006D727D push 0x00
    Push(c, 0x3u);  // 006D727F push 0x03
    Push(c, 0x2u);  // 006D7281 push 0x02
    CallAt(c, R32(0x922E54u), 0x006D7289);  // 006D7283 call [0x00922E54]
    Push(c, 0x0u);  // 006D7289 push 0x00
    Push(c, 0x3u);  // 006D728B push 0x03
    Push(c, 0x2u);  // 006D728D push 0x02
    CallAt(c, R32(0x922E58u), 0x006D7295);  // 006D728F call [0x00922E58]
    c.esp = c.esp + 0x48u;  // 006D7295 add esp, 0x48
    return Ret(c);  // 006D7298 ret
}

// BroLvl_mons1_DebugSquadRadius (006EA520): the texts debug_squad_overall_radius, line_border1, line_border2, line_border3, line_border4, line_border5, line_border6, line_border7, line_border8; calls PtrVector_Assign_PROLOGUE_45C270, DynArray_Resize, ScriptString_FromText, Scr_StartThread_ent_arrent_hash_vec_vec_MONS1, ScriptString_Release, Scr_Free; the script interface's 0x922B20, 0x922268, 0x9222DC; a loop; an SEH frame
void BroLvl_mons1_DebugSquadRadius(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 006EA520 push 0xFFFFFFFF
    Push(c, 0x360E53u);  // 006EA522 push 0x360E53
    c.eax = R32(c.fs_base);  // 006EA527 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EA52D push eax
    W32(c.fs_base, c.esp);  // 006EA52E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xC0u;  // 006EA535 sub esp, 0xC0
    Push(c, c.ebx);  // 006EA53B push ebx
    Push(c, c.esi);  // 006EA53C push esi
    Push(c, c.edi);  // 006EA53D push edi
    c.eax = R32(c.esp + 0xECu);  // 006EA53E mov eax, [esp+0xEC]
    c.ebx = 0u;  // 006EA545 xor ebx, ebx
    W32(c.esp + 0x1Cu, c.eax);  // 006EA547 mov [esp+0x1C], eax
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 006EA54B movss xmm0, dword ptr [esp+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006EA558 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0xD4u, c.ebx);  // 006EA55C mov [esp+0xD4], ebx
    if (!EvenParity(ua & ub)) {  // 006EA563 jp 0x006EA576
        LoadSS(c, 0, R32(0x83EB20u));  // 006EA565 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 006EA56D movss [esp+0xEC], xmm0
    }
    c.ecx = c.esp + 0xE0u;  // 006EA576 lea ecx, [esp+0xE0]
    Push(c, c.ecx);  // 006EA57D push ecx
    c.ecx = R32(0x921FDCu);  // 006EA57E mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x9A4u;  // 006EA584 add ecx, 0x9A4
    CallAt(c, 0x0045C270, 0x006EA58F);  // 006EA58A call 0x0045C270
    c.esi = R32(0x921FDCu);  // 006EA58F mov esi, [0x00921FDC]
    c.eax = R32(c.esi + 0x9ACu);  // 006EA595 mov eax, [esi+0x9AC]
    c.esi = c.esi + 0x9A4u;  // 006EA59B add esi, 0x9A4
    if (c.eax <= c.ebx) {  // 006EA5A3 jnbe 0x006EA5B0
        Push(c, 0x4u);  // 006EA5A5 push 0x04
        Push(c, 0x1u);  // 006EA5A7 push 0x01
        c.ecx = c.esi;  // 006EA5A9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006EA5B0);  // 006EA5AB call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006EA5B0 mov esi, [esi]
    c.edx = R32(c.esi);  // 006EA5B2 mov edx, [esi]
    Push(c, c.edx);  // 006EA5B4 push edx
    c.eax = c.esp + 0x58u;  // 006EA5B5 lea eax, [esp+0x58]
    Push(c, c.eax);  // 006EA5B9 push eax
    CallAt(c, R32(0x922B20u), 0x006EA5C0);  // 006EA5BA call [0x00922B20]
    c.ecx = R32(c.eax);  // 006EA5C0 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006EA5C2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006EA5C5 mov eax, [eax+0x08]
    c.esi = R32(0x921FDCu);  // 006EA5C8 mov esi, [0x00921FDC]
    c.esi = c.esi + 0x9A4u;  // 006EA5CE add esi, 0x9A4
    W32(c.esp + 0x30u, c.eax);  // 006EA5D4 mov [esp+0x30], eax
    c.eax = R32(c.esi + 0x8u);  // 006EA5D8 mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 006EA5DB add esp, 0x08
    ua = c.eax; ub = 0x1u;
    W32(c.esp + 0x20u, c.ecx);  // 006EA5E1 mov [esp+0x20], ecx
    W32(c.esp + 0x24u, c.edx);  // 006EA5E5 mov [esp+0x24], edx
    if (ua <= ub) {  // 006EA5E9 jnbe 0x006EA5F6
        Push(c, 0x5u);  // 006EA5EB push 0x05
        Push(c, 0x2u);  // 006EA5ED push 0x02
        c.ecx = c.esi;  // 006EA5EF mov ecx, esi
        CallAt(c, 0x00015A90, 0x006EA5F6);  // 006EA5F1 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006EA5F6 mov eax, [esi]
    c.ecx = R32(c.eax + 0x4u);  // 006EA5F8 mov ecx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 006EA5FB add eax, 0x04
    Push(c, c.ecx);  // 006EA5FE push ecx
    c.edx = c.esp + 0x58u;  // 006EA5FF lea edx, [esp+0x58]
    Push(c, c.edx);  // 006EA603 push edx
    CallAt(c, R32(0x922B20u), 0x006EA60A);  // 006EA604 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006EA60A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006EA60C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006EA60F mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 006EA612 movss xmm0, dword ptr [esp+0x28]
    W32(c.esp + 0x70u, c.eax);  // 006EA618 mov [esp+0x70], eax
    c.eax = R32(0x921FDCu);  // 006EA61C mov eax, [0x00921FDC]
    W32(c.esp + 0x68u, c.ecx);  // 006EA621 mov [esp+0x68], ecx
    c.ecx = R32(c.eax + 0x9ACu);  // 006EA625 mov ecx, [eax+0x9AC]
    W32(c.esp + 0x6Cu, c.edx);  // 006EA62B mov [esp+0x6C], edx
    c.edx = 0u;  // 006EA62F xor edx, edx
    c.esp = c.esp + 0x8u;  // 006EA631 add esp, 0x08
    c.edi = 0u;  // 006EA634 xor edi, edi
    ua = c.ecx; ub = c.ebx;
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006EA638 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 006EA63E movss xmm0, dword ptr [esp+0x24]
    SetLow8(c.edx, (int32_t(ua) > int32_t(ub)) ? 1u : 0u);  // 006EA644 setnle dl
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006EA647 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 006EA64D movss xmm0, dword ptr [esp+0x28]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006EA653 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 006EA659 movss xmm0, dword ptr [esp+0x60]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006EA65F movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 006EA665 movss xmm0, dword ptr [esp+0x64]
    c.ecx = c.edx;  // 006EA66B mov ecx, edx
    ua = c.ecx; ub = c.ebx;
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006EA66F movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 006EA675 movss xmm0, dword ptr [esp+0x68]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006EA67B movss [esp+0x40], xmm0
    if (ua == ub) goto loc_006EA81B;  // 006EA681 jz 0x006EA81B
    goto loc_006EA690;  // 006EA687 jmp 0x006EA690
loc_006EA690:
    c.esi = c.eax + 0x9A4u;  // 006EA690 lea esi, [eax+0x9A4]
    if (c.edi < R32(c.esi + 0x8u)) {  // 006EA699 jnb 0x006EA6A2
        c.eax = R32(c.esi);  // 006EA69B mov eax, [esi]
        c.eax = c.eax + c.edi * 4;  // 006EA69D lea eax, [eax+edi*4]
        goto loc_006EA6B6;  // 006EA6A0 jmp 0x006EA6B6
    }
    c.eax = c.edi + 0x1u;  // 006EA6A2 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 006EA6A5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006EA6A8 push ecx
    Push(c, c.eax);  // 006EA6A9 push eax
    c.ecx = c.esi;  // 006EA6AA mov ecx, esi
    CallAt(c, 0x00015A90, 0x006EA6B1);  // 006EA6AC call 0x00015A90
    c.edx = R32(c.esi);  // 006EA6B1 mov edx, [esi]
    c.eax = c.edx + c.edi * 4;  // 006EA6B3 lea eax, [edx+edi*4]
loc_006EA6B6:
    c.eax = R32(c.eax);  // 006EA6B6 mov eax, [eax]
    Push(c, c.eax);  // 006EA6B8 push eax
    c.ecx = c.esp + 0x58u;  // 006EA6B9 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 006EA6BD push ecx
    CallAt(c, R32(0x922B20u), 0x006EA6C4);  // 006EA6BE call [0x00922B20]
    c.edx = R32(c.eax);  // 006EA6C4 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006EA6C6 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 006EA6C9 mov [esp+0x28], edx
    c.edx = R32(c.eax + 0x8u);  // 006EA6CD mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x4Cu);  // 006EA6D0 mov eax, [esp+0x4C]
    LoadSS(c, 4, R32(c.esp + 0x28u));  // 006EA6D4 movss xmm4, dword ptr [esp+0x28]
    W32(c.esp + 0x24u, c.eax);  // 006EA6DA mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 006EA6DE movss xmm0, dword ptr [esp+0x24]
    c.esp = c.esp + 0x8u;  // 006EA6E4 add esp, 0x08
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp + 0x24u, c.ecx);  // 006EA6EA mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.edx);  // 006EA6EE mov [esp+0x28], edx
    if (fa > fb) {  // 006EA6F2 jbe 0x006EA6FB
        c.eax = 0x1u;  // 006EA6F4 mov eax, 0x01
        goto loc_006EA6FD;  // 006EA6F9 jmp 0x006EA6FD
    }
    c.eax = 0u;  // 006EA6FB xor eax, eax
loc_006EA6FD:
    c.xmm[0] = X86Xmm{};  // 006EA6FD xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006EA700 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006EA707 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006EA70B jnp 0x006EA713
        W32(c.esp + 0x44u, c.xmm[4].u[0]);  // 006EA70D movss [esp+0x44], xmm4
    }
    c.ecx = R32(c.esp + 0x30u);  // 006EA713 mov ecx, [esp+0x30]
    LoadSS(c, 3, R32(c.esp + 0x24u));  // 006EA717 movss xmm3, dword ptr [esp+0x24]
    W32(c.esp + 0x1Cu, c.ecx);  // 006EA71D mov [esp+0x1C], ecx
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 006EA721 movss xmm1, dword ptr [esp+0x1C]
    if (c.xmm[1].f[0] > c.xmm[3].f[0]) {  // 006EA72A jbe 0x006EA733
        c.eax = 0x1u;  // 006EA72C mov eax, 0x01
        goto loc_006EA735;  // 006EA731 jmp 0x006EA735
    }
    c.eax = 0u;  // 006EA733 xor eax, eax
loc_006EA735:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006EA735 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006EA73C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006EA740 jnp 0x006EA748
        W32(c.esp + 0x30u, c.xmm[3].u[0]);  // 006EA742 movss [esp+0x30], xmm3
    }
    c.edx = R32(c.esp + 0x38u);  // 006EA748 mov edx, [esp+0x38]
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 006EA74C movss xmm2, dword ptr [esp+0x28]
    W32(c.esp + 0x1Cu, c.edx);  // 006EA752 mov [esp+0x1C], edx
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 006EA756 movss xmm1, dword ptr [esp+0x1C]
    if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 006EA75F jbe 0x006EA768
        c.eax = 0x1u;  // 006EA761 mov eax, 0x01
        goto loc_006EA76A;  // 006EA766 jmp 0x006EA76A
    }
    c.eax = 0u;  // 006EA768 xor eax, eax
loc_006EA76A:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006EA76A cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006EA771 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006EA775 jnp 0x006EA77D
        W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 006EA777 movss [esp+0x38], xmm2
    }
    c.eax = R32(c.esp + 0x3Cu);  // 006EA77D mov eax, [esp+0x3C]
    W32(c.esp + 0x1Cu, c.eax);  // 006EA781 mov [esp+0x1C], eax
    if (c.xmm[4].f[0] > F(c.esp + 0x1Cu)) {  // 006EA78A jbe 0x006EA793
        c.eax = 0x1u;  // 006EA78C mov eax, 0x01
        goto loc_006EA795;  // 006EA791 jmp 0x006EA795
    }
    c.eax = 0u;  // 006EA793 xor eax, eax
loc_006EA795:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006EA795 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006EA79C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006EA7A0 jnp 0x006EA7A8
        W32(c.esp + 0x3Cu, c.xmm[4].u[0]);  // 006EA7A2 movss [esp+0x3C], xmm4
    }
    c.ecx = R32(c.esp + 0x34u);  // 006EA7A8 mov ecx, [esp+0x34]
    W32(c.esp + 0x1Cu, c.ecx);  // 006EA7AC mov [esp+0x1C], ecx
    if (c.xmm[3].f[0] > F(c.esp + 0x1Cu)) {  // 006EA7B5 jbe 0x006EA7BE
        c.eax = 0x1u;  // 006EA7B7 mov eax, 0x01
        goto loc_006EA7C0;  // 006EA7BC jmp 0x006EA7C0
    }
    c.eax = 0u;  // 006EA7BE xor eax, eax
loc_006EA7C0:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006EA7C0 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006EA7C7 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006EA7CB jnp 0x006EA7D3
        W32(c.esp + 0x34u, c.xmm[3].u[0]);  // 006EA7CD movss [esp+0x34], xmm3
    }
    c.edx = R32(c.esp + 0x40u);  // 006EA7D3 mov edx, [esp+0x40]
    W32(c.esp + 0x1Cu, c.edx);  // 006EA7D7 mov [esp+0x1C], edx
    if (c.xmm[2].f[0] > F(c.esp + 0x1Cu)) {  // 006EA7E0 jbe 0x006EA7E9
        c.eax = 0x1u;  // 006EA7E2 mov eax, 0x01
        goto loc_006EA7EB;  // 006EA7E7 jmp 0x006EA7EB
    }
    c.eax = 0u;  // 006EA7E9 xor eax, eax
loc_006EA7EB:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006EA7EB cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006EA7F2 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006EA7F6 jnp 0x006EA7FE
        W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 006EA7F8 movss [esp+0x40], xmm2
    }
    c.eax = R32(0x921FDCu);  // 006EA7FE mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x9ACu);  // 006EA803 mov ecx, [eax+0x9AC]
    c.edx = 0u;  // 006EA809 xor edx, edx
    c.edi = c.edi + 1u;  // 006EA80B inc edi
    SetLow8(c.edx, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 006EA80E setl dl
    c.ecx = c.edx;  // 006EA811 mov ecx, edx
    if (c.ecx != c.ebx) goto loc_006EA690;  // 006EA815 jnz 0x006EA690
loc_006EA81B:
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 006EA81B movss xmm0, dword ptr [esp+0x44]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006EA821 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 006EA827 movss xmm0, dword ptr [esp+0x30]
    c.eax = R32(c.esp + 0x20u);  // 006EA82D mov eax, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006EA831 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006EA837 movss xmm0, dword ptr [esp+0x38]
    c.ecx = R32(c.esp + 0x24u);  // 006EA83D mov ecx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006EA841 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 006EA847 movss xmm0, dword ptr [esp+0x3C]
    c.edx = R32(c.esp + 0x28u);  // 006EA84D mov edx, [esp+0x28]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006EA851 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 006EA857 movss xmm0, dword ptr [esp+0x34]
    W32(c.esp + 0x6Cu, c.eax);  // 006EA85D mov [esp+0x6C], eax
    c.eax = R32(c.esp + 0x20u);  // 006EA861 mov eax, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006EA865 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 006EA86B movss xmm0, dword ptr [esp+0x40]
    W32(c.esp + 0x70u, c.ecx);  // 006EA871 mov [esp+0x70], ecx
    c.ecx = R32(c.esp + 0x24u);  // 006EA875 mov ecx, [esp+0x24]
    W32(c.esp + 0xA8u, c.eax);  // 006EA879 mov [esp+0xA8], eax
    LoadSS(c, 2, R32(c.esp + 0xA8u));  // 006EA880 movss xmm2, dword ptr [esp+0xA8]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x6Cu);  // 006EA889 subss xmm2, [esp+0x6C]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006EA88F movss [esp+0x28], xmm0
    W32(c.esp + 0xACu, c.ecx);  // 006EA895 mov [esp+0xAC], ecx
    LoadSS(c, 1, R32(c.esp + 0xACu));  // 006EA89C movss xmm1, dword ptr [esp+0xAC]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x70u);  // 006EA8A5 subss xmm1, [esp+0x70]
    W32(c.esp + 0x74u, c.edx);  // 006EA8AB mov [esp+0x74], edx
    c.edx = R32(c.esp + 0x28u);  // 006EA8AF mov edx, [esp+0x28]
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 006EA8B3 movss [esp+0x20], xmm2
    c.eax = R32(c.esp + 0x20u);  // 006EA8B9 mov eax, [esp+0x20]
    LoadSS(c, 2, R32(0x83EB24u));  // 006EA8BD movss xmm2, dword ptr [0x0083EB24]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 006EA8C5 movss [esp+0x24], xmm1
    c.ecx = R32(c.esp + 0x24u);  // 006EA8CB mov ecx, [esp+0x24]
    W32(c.esp + 0xCu, c.eax);  // 006EA8CF mov [esp+0x0C], eax
    LoadSS(c, 3, R32(c.esp + 0xCu));  // 006EA8D3 movss xmm3, dword ptr [esp+0x0C]
    W32(c.esp + 0xB0u, c.edx);  // 006EA8D9 mov [esp+0xB0], edx
    LoadSS(c, 0, R32(c.esp + 0xB0u));  // 006EA8E0 movss xmm0, dword ptr [esp+0xB0]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x74u);  // 006EA8E9 subss xmm0, [esp+0x74]
    W32(c.esp + 0x10u, c.ecx);  // 006EA8EF mov [esp+0x10], ecx
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 006EA8F3 movss xmm1, dword ptr [esp+0x10]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006EA8F9 movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 006EA8FF mov edx, [esp+0x28]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 006EA903 mulss xmm3, xmm2
    W32(c.esp + 0xCu, c.xmm[3].u[0]);  // 006EA907 movss [esp+0x0C], xmm3
    c.eax = R32(c.esp + 0xCu);  // 006EA90D mov eax, [esp+0x0C]
    W32(c.esp + 0x14u, c.edx);  // 006EA911 mov [esp+0x14], edx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 006EA915 movss xmm0, dword ptr [esp+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 006EA91B mulss xmm1, xmm2
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 006EA91F movss [esp+0x10], xmm1
    c.ecx = R32(c.esp + 0x10u);  // 006EA925 mov ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.eax);  // 006EA929 mov [esp+0x20], eax
    c.eax = c.esp + 0x6Cu;  // 006EA92D lea eax, [esp+0x6C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 006EA931 mulss xmm0, xmm2
    W32(c.esp + 0x24u, c.ecx);  // 006EA935 mov [esp+0x24], ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006EA939 movss [esp+0x14], xmm0
    c.edx = R32(c.esp + 0x14u);  // 006EA93F mov edx, [esp+0x14]
    Push(c, c.eax);  // 006EA943 push eax
    c.ecx = c.esp + 0xACu;  // 006EA944 lea ecx, [esp+0xAC]
    Push(c, c.ecx);  // 006EA94B push ecx
    W32(c.esp + 0x30u, c.edx);  // 006EA94C mov [esp+0x30], edx
    CallAt(c, R32(0x922268u), 0x006EA956);  // 006EA950 call [0x00922268]
    c.edx = R32(c.esp + 0xF4u);  // 006EA956 mov edx, [esp+0xF4]
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 006EA95D movss xmm1, dword ptr [esp+0x2C]
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 006EA963 movss xmm2, dword ptr [esp+0x28]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x78u));  // 006EA969 addss xmm1, [esp+0x78]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x74u));  // 006EA96F addss xmm2, [esp+0x74]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006EA975 fmul [0x0083EB24]
    W32(c.esp + 0x34u, c.edx);  // 006EA97B mov [esp+0x34], edx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 006EA97F movss xmm0, dword ptr [esp+0x34]
    FstpF(c, c.esp + 0x24u);  // 006EA985 fstp [esp+0x24]
    c.eax = R32(c.esp + 0x24u);  // 006EA989 mov eax, [esp+0x24]
    W32(c.esp + 0x20u, c.eax);  // 006EA98D mov [esp+0x20], eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 006EA991 mulss xmm0, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006EA997 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 006EA99D movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x7Cu));  // 006EA9A3 addss xmm0, [esp+0x7C]
    W32(c.esp + 0xBCu, c.xmm[2].u[0]);  // 006EA9A9 movss [esp+0xBC], xmm2
    W32(c.esp + 0xC0u, c.xmm[1].u[0]);  // 006EA9B2 movss [esp+0xC0], xmm1
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 006EA9BB movss [esp+0xC4], xmm0
    Push(c, 0x81AFE0u);  // 006EA9C4 push 0x81AFE0
    CallAt(c, R32(0x9222DCu), 0x006EA9CF);  // 006EA9C9 call [0x009222DC]
    c.esp = c.esp + 0xCu;  // 006EA9CF add esp, 0x0C
    if (int32_t(c.eax) <= 0) goto loc_006EAF9D;  // 006EA9D4 jle 0x006EAF9D
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006EA9DA movss xmm0, dword ptr [esp+0x38]
    LoadSS(c, 4, R32(c.esp + 0x44u));  // 006EA9E0 movss xmm4, dword ptr [esp+0x44]
    LoadSS(c, 3, R32(c.esp + 0x30u));  // 006EA9E6 movss xmm3, dword ptr [esp+0x30]
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 006EA9EC movss xmm1, dword ptr [esp+0x34]
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 006EA9F2 movss xmm2, dword ptr [esp+0x3C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006EA9F8 movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 006EA9FE mov eax, [esp+0x14]
    W32(c.esp + 0x68u, c.eax);  // 006EAA02 mov [esp+0x68], eax
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006EAA06 movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 006EAA0C mov eax, [esp+0x14]
    W32(c.esp + 0x28u, c.eax);  // 006EAA10 mov [esp+0x28], eax
    W32(c.esp + 0xCu, c.xmm[4].u[0]);  // 006EAA14 movss [esp+0x0C], xmm4
    c.ecx = R32(c.esp + 0xCu);  // 006EAA1A mov ecx, [esp+0x0C]
    W32(c.esp + 0x60u, c.ecx);  // 006EAA1E mov [esp+0x60], ecx
    W32(c.esp + 0x10u, c.xmm[3].u[0]);  // 006EAA22 movss [esp+0x10], xmm3
    c.edx = R32(c.esp + 0x10u);  // 006EAA28 mov edx, [esp+0x10]
    W32(c.esp + 0x64u, c.edx);  // 006EAA2C mov [esp+0x64], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006EAA30 movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 006EAA36 mov eax, [esp+0x14]
    W32(c.esp + 0x50u, c.eax);  // 006EAA3A mov [esp+0x50], eax
    W32(c.esp + 0xCu, c.xmm[4].u[0]);  // 006EAA3E movss [esp+0x0C], xmm4
    c.ecx = R32(c.esp + 0xCu);  // 006EAA44 mov ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.ecx);  // 006EAA48 mov [esp+0x20], ecx
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 006EAA4C movss [esp+0x10], xmm1
    c.edx = R32(c.esp + 0x10u);  // 006EAA52 mov edx, [esp+0x10]
    W32(c.esp + 0x24u, c.edx);  // 006EAA56 mov [esp+0x24], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006EAA5A movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 006EAA60 mov eax, [esp+0x14]
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 006EAA64 movss xmm0, dword ptr [esp+0x40]
    W32(c.esp + 0xA4u, c.eax);  // 006EAA6A mov [esp+0xA4], eax
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 006EAA71 movss [esp+0x0C], xmm2
    c.ecx = R32(c.esp + 0xCu);  // 006EAA77 mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[3].u[0]);  // 006EAA7B movss [esp+0x10], xmm3
    c.edx = R32(c.esp + 0x10u);  // 006EAA81 mov edx, [esp+0x10]
    W32(c.esp + 0x48u, c.ecx);  // 006EAA85 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 006EAA89 mov [esp+0x4C], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006EAA8D movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 006EAA93 mov eax, [esp+0x14]
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 006EAA97 movss [esp+0x0C], xmm2
    c.ecx = R32(c.esp + 0xCu);  // 006EAA9D mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 006EAAA1 movss [esp+0x10], xmm1
    c.edx = R32(c.esp + 0x10u);  // 006EAAA7 mov edx, [esp+0x10]
    W32(c.esp + 0x98u, c.eax);  // 006EAAAB mov [esp+0x98], eax
    W32(c.esp + 0x9Cu, c.ecx);  // 006EAAB2 mov [esp+0x9C], ecx
    W32(c.esp + 0xA0u, c.edx);  // 006EAAB9 mov [esp+0xA0], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006EAAC0 movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 006EAAC6 mov eax, [esp+0x14]
    W32(c.esp + 0xCu, c.xmm[4].u[0]);  // 006EAACA movss [esp+0x0C], xmm4
    c.ecx = R32(c.esp + 0xCu);  // 006EAAD0 mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[3].u[0]);  // 006EAAD4 movss [esp+0x10], xmm3
    c.edx = R32(c.esp + 0x10u);  // 006EAADA mov edx, [esp+0x10]
    W32(c.esp + 0x8Cu, c.eax);  // 006EAADE mov [esp+0x8C], eax
    W32(c.esp + 0x90u, c.ecx);  // 006EAAE5 mov [esp+0x90], ecx
    W32(c.esp + 0x94u, c.edx);  // 006EAAEC mov [esp+0x94], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006EAAF3 movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 006EAAF9 mov eax, [esp+0x14]
    W32(c.esp + 0xCu, c.xmm[4].u[0]);  // 006EAAFD movss [esp+0x0C], xmm4
    c.ecx = R32(c.esp + 0xCu);  // 006EAB03 mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 006EAB07 movss [esp+0x10], xmm1
    c.edx = R32(c.esp + 0x10u);  // 006EAB0D mov edx, [esp+0x10]
    W32(c.esp + 0x5Cu, c.eax);  // 006EAB11 mov [esp+0x5C], eax
    W32(c.esp + 0x84u, c.ecx);  // 006EAB15 mov [esp+0x84], ecx
    W32(c.esp + 0x88u, c.edx);  // 006EAB1C mov [esp+0x88], edx
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 006EAB23 movss [esp+0x0C], xmm2
    c.ecx = R32(c.esp + 0xCu);  // 006EAB29 mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[3].u[0]);  // 006EAB2D movss [esp+0x10], xmm3
    c.edx = R32(c.esp + 0x10u);  // 006EAB33 mov edx, [esp+0x10]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006EAB37 movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 006EAB3D mov eax, [esp+0x14]
    W32(c.esp + 0x80u, c.eax);  // 006EAB41 mov [esp+0x80], eax
    c.eax = R32(0x921FDCu);  // 006EAB48 mov eax, [0x00921FDC]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x54u, c.ecx);  // 006EAB4F mov [esp+0x54], ecx
    W32(c.esp + 0x58u, c.edx);  // 006EAB53 mov [esp+0x58], edx
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 006EAB57 movss [esp+0x0C], xmm2
    c.ecx = R32(c.esp + 0xCu);  // 006EAB5D mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 006EAB61 movss [esp+0x10], xmm1
    c.edx = R32(c.esp + 0x10u);  // 006EAB67 mov edx, [esp+0x10]
    W32(c.esp + 0x78u, c.ecx);  // 006EAB6B mov [esp+0x78], ecx
    W32(c.esp + 0x7Cu, c.edx);  // 006EAB6F mov [esp+0x7C], edx
    if (ua != ub) {  // 006EAB73 jz 0x006EAB7A
        c.esi = c.eax + 0x4u;  // 006EAB75 lea esi, [eax+0x04]
        goto loc_006EAB7C;  // 006EAB78 jmp 0x006EAB7C
    }
    c.esi = 0u;  // 006EAB7A xor esi, esi
loc_006EAB7C:
    Push(c, 0x81AFD0u);  // 006EAB7C push 0x81AFD0
    c.ecx = c.esp + 0x1Cu;  // 006EAB81 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006EAB8A);  // 006EAB85 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 006EAB8A movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.eax);  // 006EAB92 push eax
    c.ecx = c.esp + 0x10u;  // 006EAB93 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006EAB97 push ecx
    c.edx = c.esp + 0x28u;  // 006EAB98 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006EAB9C push edx
    c.eax = c.esp + 0x6Cu;  // 006EAB9D lea eax, [esp+0x6C]
    Push(c, c.eax);  // 006EABA1 push eax
    Push(c, c.ecx);  // 006EABA2 push ecx
    c.ecx = R32(c.esi);  // 006EABA3 mov ecx, [esi]
    c.eax = c.esp;  // 006EABA5 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006EABA7 mov [esp+0x40], esp
    Push(c, 0x6D2D60u);  // 006EABAB push 0x6D2D60
    Push(c, c.ebx);  // 006EABB0 push ebx
    Push(c, c.ebx);  // 006EABB1 push ebx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006EABB2 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006EABB8 movss [esp+0x30], xmm0
    c.xmm[0] = X86Xmm{};  // 006EABBE xorps xmm0, xmm0
    Push(c, c.ebx);  // 006EABC1 push ebx
    Push(c, c.ebx);  // 006EABC2 push ebx
    W8(c.esp + 0xFCu, uint8_t(0x1u));  // 006EABC3 mov byte ptr [esp+0xFC], 0x01
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006EABCB movss [esp+0x3C], xmm0
    W32(c.eax, c.ecx);  // 006EABD1 mov [eax], ecx
    CallAt(c, 0x0073AFD0, 0x006EABD8);  // 006EABD3 call 0x0073AFD0
    c.esp = c.esp + 0x28u;  // 006EABD8 add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 006EABDB lea ecx, [esp+0x18]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 006EABDF mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x006EABEB);  // 006EABE6 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006EABEB mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006EABF2 jz 0x006EABF9
        c.esi = c.eax + 0x4u;  // 006EABF4 lea esi, [eax+0x04]
        goto loc_006EABFB;  // 006EABF7 jmp 0x006EABFB
    }
    c.esi = 0u;  // 006EABF9 xor esi, esi
loc_006EABFB:
    Push(c, 0x81AFC0u);  // 006EABFB push 0x81AFC0
    c.ecx = c.esp + 0x1Cu;  // 006EAC00 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006EAC09);  // 006EAC04 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 006EAC09 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.eax);  // 006EAC11 push eax
    c.edx = c.esp + 0x10u;  // 006EAC12 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006EAC16 push edx
    c.edx = R32(c.esi);  // 006EAC17 mov edx, [esi]
    c.eax = c.esp + 0xA4u;  // 006EAC19 lea eax, [esp+0xA4]
    Push(c, c.eax);  // 006EAC20 push eax
    c.ecx = c.esp + 0x2Cu;  // 006EAC21 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006EAC25 push ecx
    Push(c, c.ecx);  // 006EAC26 push ecx
    c.eax = c.esp;  // 006EAC27 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006EAC29 mov [esp+0x40], esp
    Push(c, 0x6D2D60u);  // 006EAC2D push 0x6D2D60
    Push(c, c.ebx);  // 006EAC32 push ebx
    Push(c, c.ebx);  // 006EAC33 push ebx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006EAC34 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006EAC3A movss [esp+0x30], xmm0
    c.xmm[0] = X86Xmm{};  // 006EAC40 xorps xmm0, xmm0
    Push(c, c.ebx);  // 006EAC43 push ebx
    Push(c, c.ebx);  // 006EAC44 push ebx
    W8(c.esp + 0xFCu, uint8_t(0x2u));  // 006EAC45 mov byte ptr [esp+0xFC], 0x02
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006EAC4D movss [esp+0x3C], xmm0
    W32(c.eax, c.edx);  // 006EAC53 mov [eax], edx
    CallAt(c, 0x0073AFD0, 0x006EAC5A);  // 006EAC55 call 0x0073AFD0
    c.esp = c.esp + 0x28u;  // 006EAC5A add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 006EAC5D lea ecx, [esp+0x18]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 006EAC61 mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x006EAC6D);  // 006EAC68 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006EAC6D mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006EAC74 jz 0x006EAC7B
        c.esi = c.eax + 0x4u;  // 006EAC76 lea esi, [eax+0x04]
        goto loc_006EAC7D;  // 006EAC79 jmp 0x006EAC7D
    }
    c.esi = 0u;  // 006EAC7B xor esi, esi
loc_006EAC7D:
    Push(c, 0x81AFB0u);  // 006EAC7D push 0x81AFB0
    c.ecx = c.esp + 0x1Cu;  // 006EAC82 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006EAC8B);  // 006EAC86 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 006EAC8B movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.eax);  // 006EAC93 push eax
    c.eax = c.esp + 0x10u;  // 006EAC94 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006EAC98 push eax
    c.ecx = c.esp + 0xA4u;  // 006EAC99 lea ecx, [esp+0xA4]
    Push(c, c.ecx);  // 006EACA0 push ecx
    c.edx = c.esp + 0x54u;  // 006EACA1 lea edx, [esp+0x54]
    Push(c, c.edx);  // 006EACA5 push edx
    Push(c, c.ecx);  // 006EACA6 push ecx
    c.ecx = R32(c.esi);  // 006EACA7 mov ecx, [esi]
    c.eax = c.esp;  // 006EACA9 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006EACAB mov [esp+0x40], esp
    Push(c, 0x6D2D60u);  // 006EACAF push 0x6D2D60
    Push(c, c.ebx);  // 006EACB4 push ebx
    Push(c, c.ebx);  // 006EACB5 push ebx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006EACB6 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006EACBC movss [esp+0x30], xmm0
    c.xmm[0] = X86Xmm{};  // 006EACC2 xorps xmm0, xmm0
    Push(c, c.ebx);  // 006EACC5 push ebx
    Push(c, c.ebx);  // 006EACC6 push ebx
    W8(c.esp + 0xFCu, uint8_t(0x3u));  // 006EACC7 mov byte ptr [esp+0xFC], 0x03
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006EACCF movss [esp+0x3C], xmm0
    W32(c.eax, c.ecx);  // 006EACD5 mov [eax], ecx
    CallAt(c, 0x0073AFD0, 0x006EACDC);  // 006EACD7 call 0x0073AFD0
    c.esp = c.esp + 0x28u;  // 006EACDC add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 006EACDF lea ecx, [esp+0x18]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 006EACE3 mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x006EACEF);  // 006EACEA call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006EACEF mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006EACF6 jz 0x006EACFD
        c.esi = c.eax + 0x4u;  // 006EACF8 lea esi, [eax+0x04]
        goto loc_006EACFF;  // 006EACFB jmp 0x006EACFF
    }
    c.esi = 0u;  // 006EACFD xor esi, esi
loc_006EACFF:
    Push(c, 0x81AFA0u);  // 006EACFF push 0x81AFA0
    c.ecx = c.esp + 0x1Cu;  // 006EAD04 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006EAD0D);  // 006EAD08 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 006EAD0D movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.eax);  // 006EAD15 push eax
    c.edx = c.esp + 0xA0u;  // 006EAD16 lea edx, [esp+0xA0]
    Push(c, c.edx);  // 006EAD1D push edx
    c.edx = R32(c.esi);  // 006EAD1E mov edx, [esi]
    c.eax = c.esp + 0x68u;  // 006EAD20 lea eax, [esp+0x68]
    Push(c, c.eax);  // 006EAD24 push eax
    c.ecx = c.esp + 0x54u;  // 006EAD25 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 006EAD29 push ecx
    Push(c, c.ecx);  // 006EAD2A push ecx
    c.eax = c.esp;  // 006EAD2B mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006EAD2D mov [esp+0x40], esp
    Push(c, 0x6D2D60u);  // 006EAD31 push 0x6D2D60
    Push(c, c.ebx);  // 006EAD36 push ebx
    Push(c, c.ebx);  // 006EAD37 push ebx
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 006EAD38 movss [esp+0xBC], xmm0
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 006EAD41 movss [esp+0xC0], xmm0
    c.xmm[0] = X86Xmm{};  // 006EAD4A xorps xmm0, xmm0
    Push(c, c.ebx);  // 006EAD4D push ebx
    Push(c, c.ebx);  // 006EAD4E push ebx
    W8(c.esp + 0xFCu, uint8_t(0x4u));  // 006EAD4F mov byte ptr [esp+0xFC], 0x04
    W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 006EAD57 movss [esp+0xCC], xmm0
    W32(c.eax, c.edx);  // 006EAD60 mov [eax], edx
    CallAt(c, 0x0073AFD0, 0x006EAD67);  // 006EAD62 call 0x0073AFD0
    c.esp = c.esp + 0x28u;  // 006EAD67 add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 006EAD6A lea ecx, [esp+0x18]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 006EAD6E mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x006EAD7A);  // 006EAD75 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006EAD7A mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006EAD81 jz 0x006EAD88
        c.esi = c.eax + 0x4u;  // 006EAD83 lea esi, [eax+0x04]
        goto loc_006EAD8A;  // 006EAD86 jmp 0x006EAD8A
    }
    c.esi = 0u;  // 006EAD88 xor esi, esi
loc_006EAD8A:
    Push(c, 0x81AF90u);  // 006EAD8A push 0x81AF90
    c.ecx = c.esp + 0x1Cu;  // 006EAD8F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006EAD98);  // 006EAD93 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 006EAD98 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.eax);  // 006EADA0 push eax
    c.eax = c.esp + 0x4Cu;  // 006EADA1 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 006EADA5 push eax
    c.ecx = c.esp + 0x8Cu;  // 006EADA6 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 006EADAD push ecx
    c.edx = c.esp + 0x9Cu;  // 006EADAE lea edx, [esp+0x9C]
    Push(c, c.edx);  // 006EADB5 push edx
    Push(c, c.ecx);  // 006EADB6 push ecx
    c.ecx = R32(c.esi);  // 006EADB7 mov ecx, [esi]
    c.eax = c.esp;  // 006EADB9 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006EADBB mov [esp+0x40], esp
    Push(c, 0x6D2D60u);  // 006EADBF push 0x6D2D60
    Push(c, c.ebx);  // 006EADC4 push ebx
    Push(c, c.ebx);  // 006EADC5 push ebx
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 006EADC6 movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 006EADCC movss [esp+0x6C], xmm0
    c.xmm[0] = X86Xmm{};  // 006EADD2 xorps xmm0, xmm0
    Push(c, c.ebx);  // 006EADD5 push ebx
    Push(c, c.ebx);  // 006EADD6 push ebx
    W8(c.esp + 0xFCu, uint8_t(0x5u));  // 006EADD7 mov byte ptr [esp+0xFC], 0x05
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 006EADDF movss [esp+0x78], xmm0
    W32(c.eax, c.ecx);  // 006EADE5 mov [eax], ecx
    CallAt(c, 0x0073AFD0, 0x006EADEC);  // 006EADE7 call 0x0073AFD0
    c.esp = c.esp + 0x28u;  // 006EADEC add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 006EADEF lea ecx, [esp+0x18]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 006EADF3 mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x006EADFF);  // 006EADFA call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006EADFF mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006EAE06 jz 0x006EAE0D
        c.esi = c.eax + 0x4u;  // 006EAE08 lea esi, [eax+0x04]
        goto loc_006EAE0F;  // 006EAE0B jmp 0x006EAE0F
    }
    c.esi = 0u;  // 006EAE0D xor esi, esi
loc_006EAE0F:
    Push(c, 0x81AF80u);  // 006EAE0F push 0x81AF80
    c.ecx = c.esp + 0x1Cu;  // 006EAE14 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006EAE1D);  // 006EAE18 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 006EAE1D movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.eax);  // 006EAE25 push eax
    c.edx = c.esp + 0x4Cu;  // 006EAE26 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 006EAE2A push edx
    c.edx = R32(c.esi);  // 006EAE2B mov edx, [esi]
    c.eax = c.esp + 0x80u;  // 006EAE2D lea eax, [esp+0x80]
    Push(c, c.eax);  // 006EAE34 push eax
    c.ecx = c.esp + 0x90u;  // 006EAE35 lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 006EAE3C push ecx
    Push(c, c.ecx);  // 006EAE3D push ecx
    c.eax = c.esp;  // 006EAE3E mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006EAE40 mov [esp+0x40], esp
    Push(c, 0x6D2D60u);  // 006EAE44 push 0x6D2D60
    Push(c, c.ebx);  // 006EAE49 push ebx
    Push(c, c.ebx);  // 006EAE4A push ebx
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 006EAE4B movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 006EAE51 movss [esp+0x6C], xmm0
    c.xmm[0] = X86Xmm{};  // 006EAE57 xorps xmm0, xmm0
    Push(c, c.ebx);  // 006EAE5A push ebx
    Push(c, c.ebx);  // 006EAE5B push ebx
    W8(c.esp + 0xFCu, uint8_t(0x6u));  // 006EAE5C mov byte ptr [esp+0xFC], 0x06
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 006EAE64 movss [esp+0x78], xmm0
    W32(c.eax, c.edx);  // 006EAE6A mov [eax], edx
    CallAt(c, 0x0073AFD0, 0x006EAE71);  // 006EAE6C call 0x0073AFD0
    c.esp = c.esp + 0x28u;  // 006EAE71 add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 006EAE74 lea ecx, [esp+0x18]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 006EAE78 mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x006EAE84);  // 006EAE7F call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006EAE84 mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006EAE8B jz 0x006EAE92
        c.esi = c.eax + 0x4u;  // 006EAE8D lea esi, [eax+0x04]
        goto loc_006EAE94;  // 006EAE90 jmp 0x006EAE94
    }
    c.esi = 0u;  // 006EAE92 xor esi, esi
loc_006EAE94:
    Push(c, 0x81AF70u);  // 006EAE94 push 0x81AF70
    c.ecx = c.esp + 0x1Cu;  // 006EAE99 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006EAEA2);  // 006EAE9D call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 006EAEA2 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.eax);  // 006EAEAA push eax
    c.eax = c.esp + 0x88u;  // 006EAEAB lea eax, [esp+0x88]
    Push(c, c.eax);  // 006EAEB2 push eax
    c.ecx = c.esp + 0x80u;  // 006EAEB3 lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 006EAEBA push ecx
    c.edx = c.esp + 0x60u;  // 006EAEBB lea edx, [esp+0x60]
    Push(c, c.edx);  // 006EAEBF push edx
    Push(c, c.ecx);  // 006EAEC0 push ecx
    c.ecx = R32(c.esi);  // 006EAEC1 mov ecx, [esi]
    c.eax = c.esp;  // 006EAEC3 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006EAEC5 mov [esp+0x40], esp
    Push(c, 0x6D2D60u);  // 006EAEC9 push 0x6D2D60
    Push(c, c.ebx);  // 006EAECE push ebx
    Push(c, c.ebx);  // 006EAECF push ebx
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 006EAED0 movss [esp+0xA4], xmm0
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 006EAED9 movss [esp+0xA8], xmm0
    c.xmm[0] = X86Xmm{};  // 006EAEE2 xorps xmm0, xmm0
    Push(c, c.ebx);  // 006EAEE5 push ebx
    Push(c, c.ebx);  // 006EAEE6 push ebx
    W8(c.esp + 0xFCu, uint8_t(0x7u));  // 006EAEE7 mov byte ptr [esp+0xFC], 0x07
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 006EAEEF movss [esp+0xB4], xmm0
    W32(c.eax, c.ecx);  // 006EAEF8 mov [eax], ecx
    CallAt(c, 0x0073AFD0, 0x006EAEFF);  // 006EAEFA call 0x0073AFD0
    c.esp = c.esp + 0x28u;  // 006EAEFF add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 006EAF02 lea ecx, [esp+0x18]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 006EAF06 mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x006EAF12);  // 006EAF0D call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006EAF12 mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006EAF19 jz 0x006EAF20
        c.esi = c.eax + 0x4u;  // 006EAF1B lea esi, [eax+0x04]
        goto loc_006EAF22;  // 006EAF1E jmp 0x006EAF22
    }
    c.esi = 0u;  // 006EAF20 xor esi, esi
loc_006EAF22:
    Push(c, 0x81AF60u);  // 006EAF22 push 0x81AF60
    c.ecx = c.esp + 0x1Cu;  // 006EAF27 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006EAF30);  // 006EAF2B call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 006EAF30 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.eax);  // 006EAF38 push eax
    c.edx = c.esp + 0x7Cu;  // 006EAF39 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 006EAF3D push edx
    c.edx = R32(c.esi);  // 006EAF3E mov edx, [esi]
    c.eax = c.esp + 0x98u;  // 006EAF40 lea eax, [esp+0x98]
    Push(c, c.eax);  // 006EAF47 push eax
    c.ecx = c.esp + 0x60u;  // 006EAF48 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 006EAF4C push ecx
    Push(c, c.ecx);  // 006EAF4D push ecx
    c.eax = c.esp;  // 006EAF4E mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006EAF50 mov [esp+0x40], esp
    Push(c, 0x6D2D60u);  // 006EAF54 push 0x6D2D60
    Push(c, c.ebx);  // 006EAF59 push ebx
    Push(c, c.ebx);  // 006EAF5A push ebx
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 006EAF5B movss [esp+0x98], xmm0
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 006EAF64 movss [esp+0x9C], xmm0
    c.xmm[0] = X86Xmm{};  // 006EAF6D xorps xmm0, xmm0
    Push(c, c.ebx);  // 006EAF70 push ebx
    Push(c, c.ebx);  // 006EAF71 push ebx
    W8(c.esp + 0xFCu, uint8_t(0x8u));  // 006EAF72 mov byte ptr [esp+0xFC], 0x08
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 006EAF7A movss [esp+0xA8], xmm0
    W32(c.eax, c.edx);  // 006EAF83 mov [eax], edx
    CallAt(c, 0x0073AFD0, 0x006EAF8A);  // 006EAF85 call 0x0073AFD0
    c.esp = c.esp + 0x28u;  // 006EAF8A add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 006EAF8D lea ecx, [esp+0x18]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 006EAF91 mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x006EAF9D);  // 006EAF98 call 0x0011D640
loc_006EAF9D:
    c.eax = R32(0x921FFCu);  // 006EAF9D mov eax, [0x00921FFC]
    Push(c, c.eax);  // 006EAFA2 push eax
    c.ecx = c.esp + 0x7Cu;  // 006EAFA3 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 006EAFA7 push ecx
    CallAt(c, R32(0x922B20u), 0x006EAFAE);  // 006EAFA8 call [0x00922B20]
    c.edx = R32(c.eax);  // 006EAFAE mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006EAFB0 mov ecx, [eax+0x04]
    W32(c.esp + 0x98u, c.edx);  // 006EAFB3 mov [esp+0x98], edx
    c.edx = R32(c.eax + 0x8u);  // 006EAFBA mov edx, [eax+0x08]
    c.eax = R32(0x921FFCu);  // 006EAFBD mov eax, [0x00921FFC]
    W32(c.esp + 0x9Cu, c.ecx);  // 006EAFC2 mov [esp+0x9C], ecx
    Push(c, c.eax);  // 006EAFC9 push eax
    c.ecx = c.esp + 0x90u;  // 006EAFCA lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 006EAFD1 push ecx
    W32(c.esp + 0xA8u, c.edx);  // 006EAFD2 mov [esp+0xA8], edx
    CallAt(c, R32(0x922B20u), 0x006EAFDF);  // 006EAFD9 call [0x00922B20]
    c.edx = R32(c.eax);  // 006EAFDF mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006EAFE1 mov ecx, [eax+0x04]
    W32(c.esp + 0x64u, c.edx);  // 006EAFE4 mov [esp+0x64], edx
    c.edx = R32(c.eax + 0x8u);  // 006EAFE8 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 006EAFEB movss xmm0, dword ptr [esp+0x64]
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 006EAFF1 movss [esp+0xD0], xmm0
    LoadSS(c, 0, R32(c.esp + 0xA4u));  // 006EAFFA movss xmm0, dword ptr [esp+0xA4]
    c.eax = c.esp + 0xC4u;  // 006EB003 lea eax, [esp+0xC4]
    W32(c.esp + 0x68u, c.ecx);  // 006EB00A mov [esp+0x68], ecx
    Push(c, c.eax);  // 006EB00E push eax
    c.ecx = c.esp + 0xD4u;  // 006EB00F lea ecx, [esp+0xD4]
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 006EB016 movss [esp+0xD8], xmm0
    LoadSS(c, 0, R32(c.esp + 0xD0u));  // 006EB01F movss xmm0, dword ptr [esp+0xD0]
    Push(c, c.ecx);  // 006EB028 push ecx
    W32(c.esp + 0x74u, c.edx);  // 006EB029 mov [esp+0x74], edx
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 006EB02D movss [esp+0xE0], xmm0
    CallAt(c, R32(0x922268u), 0x006EB03C);  // 006EB036 call [0x00922268]
    c.edx = R32(c.esp + 0x34u);  // 006EB03C mov edx, [esp+0x34]
    FstpF(c, c.esp + 0x30u);  // 006EB040 fstp [esp+0x30]
    c.eax = R32(c.esp + 0x30u);  // 006EB044 mov eax, [esp+0x30]
    W32(c.esp + 0x30u, c.eax);  // 006EB048 mov [esp+0x30], eax
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 006EB04C movss xmm0, dword ptr [esp+0x30]
    c.esp = c.esp + 0x18u;  // 006EB052 add esp, 0x18
    W32(c.esp + 0x2Cu, c.edx);  // 006EB055 mov [esp+0x2C], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x2Cu)) {  // 006EB05E jbe 0x006EB067
        c.eax = 0x1u;  // 006EB060 mov eax, 0x01
        goto loc_006EB069;  // 006EB065 jmp 0x006EB069
    }
    c.eax = 0u;  // 006EB067 xor eax, eax
loc_006EB069:
    c.esi = R32(c.esp + 0xDCu);  // 006EB069 mov esi, [esp+0xDC]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006EB070 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006EB07B lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.eax = R32(c.esp + 0xE0u);  // 006EB07F mov eax, [esp+0xE0]
    W32(c.esp + 0xD4u, 0xFFFFFFFFu);  // 006EB086 mov dword ptr [esp+0xD4], 0xFFFFFFFF
    if (EvenParity(ua & ub)) {  // 006EB091 jnp 0x006EB097
        W8(c.esi, uint8_t((c.ebx & 0xFF)));  // 006EB093 mov byte ptr [esi], bl
        goto loc_006EB09A;  // 006EB095 jmp 0x006EB09A
    }
    W8(c.esi, uint8_t(0x1u));  // 006EB097 mov byte ptr [esi], 0x01
loc_006EB09A:
    if (c.eax != c.ebx) {  // 006EB09C jz 0x006EB0A7
        Push(c, c.eax);  // 006EB09E push eax
        CallAt(c, 0x002F5E10, 0x006EB0A4);  // 006EB09F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EB0A4 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xCCu);  // 006EB0A7 mov ecx, [esp+0xCC]
    c.edi = Pop(c);  // 006EB0AE pop edi
    c.eax = c.esi;  // 006EB0AF mov eax, esi
    c.esi = Pop(c);  // 006EB0B1 pop esi
    W32(c.fs_base, c.ecx);  // 006EB0B2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006EB0B9 pop ebx
    c.esp = c.esp + 0xCCu;  // 006EB0BA add esp, 0xCC
    return Ret(c);  // 006EB0C0 ret
}

// BroLvl_mons1_DebugSquadRadiusTail (006EA689): a piece of BroLvl_mons1_DebugSquadRadius (+0x169); the texts debug_squad_overall_radius, line_border1, line_border2, line_border3, line_border4, line_border5, line_border6, line_border7, line_border8; calls DynArray_Resize, ScriptString_FromText, Scr_StartThread_ent_arrent_hash_vec_vec_MONS1, ScriptString_Release, Scr_Free; the script interface's 0x922B20, 0x922268, 0x9222DC; a loop
void BroLvl_mons1_DebugSquadRadiusTail(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp;  // 006EA689 lea esp, [esp]
loc_006EA690:
    c.esi = c.eax + 0x9A4u;  // 006EA690 lea esi, [eax+0x9A4]
    if (c.edi < R32(c.esi + 0x8u)) {  // 006EA699 jnb 0x006EA6A2
        c.eax = R32(c.esi);  // 006EA69B mov eax, [esi]
        c.eax = c.eax + c.edi * 4;  // 006EA69D lea eax, [eax+edi*4]
        goto loc_006EA6B6;  // 006EA6A0 jmp 0x006EA6B6
    }
    c.eax = c.edi + 0x1u;  // 006EA6A2 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 006EA6A5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006EA6A8 push ecx
    Push(c, c.eax);  // 006EA6A9 push eax
    c.ecx = c.esi;  // 006EA6AA mov ecx, esi
    CallAt(c, 0x00015A90, 0x006EA6B1);  // 006EA6AC call 0x00015A90
    c.edx = R32(c.esi);  // 006EA6B1 mov edx, [esi]
    c.eax = c.edx + c.edi * 4;  // 006EA6B3 lea eax, [edx+edi*4]
loc_006EA6B6:
    c.eax = R32(c.eax);  // 006EA6B6 mov eax, [eax]
    Push(c, c.eax);  // 006EA6B8 push eax
    c.ecx = c.esp + 0x58u;  // 006EA6B9 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 006EA6BD push ecx
    CallAt(c, R32(0x922B20u), 0x006EA6C4);  // 006EA6BE call [0x00922B20]
    c.edx = R32(c.eax);  // 006EA6C4 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006EA6C6 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 006EA6C9 mov [esp+0x28], edx
    c.edx = R32(c.eax + 0x8u);  // 006EA6CD mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x4Cu);  // 006EA6D0 mov eax, [esp+0x4C]
    LoadSS(c, 4, R32(c.esp + 0x28u));  // 006EA6D4 movss xmm4, dword ptr [esp+0x28]
    W32(c.esp + 0x24u, c.eax);  // 006EA6DA mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 006EA6DE movss xmm0, dword ptr [esp+0x24]
    c.esp = c.esp + 0x8u;  // 006EA6E4 add esp, 0x08
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp + 0x24u, c.ecx);  // 006EA6EA mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.edx);  // 006EA6EE mov [esp+0x28], edx
    if (fa > fb) {  // 006EA6F2 jbe 0x006EA6FB
        c.eax = 0x1u;  // 006EA6F4 mov eax, 0x01
        goto loc_006EA6FD;  // 006EA6F9 jmp 0x006EA6FD
    }
    c.eax = 0u;  // 006EA6FB xor eax, eax
loc_006EA6FD:
    c.xmm[0] = X86Xmm{};  // 006EA6FD xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006EA700 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006EA707 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006EA70B jnp 0x006EA713
        W32(c.esp + 0x44u, c.xmm[4].u[0]);  // 006EA70D movss [esp+0x44], xmm4
    }
    c.ecx = R32(c.esp + 0x30u);  // 006EA713 mov ecx, [esp+0x30]
    LoadSS(c, 3, R32(c.esp + 0x24u));  // 006EA717 movss xmm3, dword ptr [esp+0x24]
    W32(c.esp + 0x1Cu, c.ecx);  // 006EA71D mov [esp+0x1C], ecx
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 006EA721 movss xmm1, dword ptr [esp+0x1C]
    if (c.xmm[1].f[0] > c.xmm[3].f[0]) {  // 006EA72A jbe 0x006EA733
        c.eax = 0x1u;  // 006EA72C mov eax, 0x01
        goto loc_006EA735;  // 006EA731 jmp 0x006EA735
    }
    c.eax = 0u;  // 006EA733 xor eax, eax
loc_006EA735:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006EA735 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006EA73C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006EA740 jnp 0x006EA748
        W32(c.esp + 0x30u, c.xmm[3].u[0]);  // 006EA742 movss [esp+0x30], xmm3
    }
    c.edx = R32(c.esp + 0x38u);  // 006EA748 mov edx, [esp+0x38]
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 006EA74C movss xmm2, dword ptr [esp+0x28]
    W32(c.esp + 0x1Cu, c.edx);  // 006EA752 mov [esp+0x1C], edx
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 006EA756 movss xmm1, dword ptr [esp+0x1C]
    if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 006EA75F jbe 0x006EA768
        c.eax = 0x1u;  // 006EA761 mov eax, 0x01
        goto loc_006EA76A;  // 006EA766 jmp 0x006EA76A
    }
    c.eax = 0u;  // 006EA768 xor eax, eax
loc_006EA76A:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006EA76A cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006EA771 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006EA775 jnp 0x006EA77D
        W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 006EA777 movss [esp+0x38], xmm2
    }
    c.eax = R32(c.esp + 0x3Cu);  // 006EA77D mov eax, [esp+0x3C]
    W32(c.esp + 0x1Cu, c.eax);  // 006EA781 mov [esp+0x1C], eax
    if (c.xmm[4].f[0] > F(c.esp + 0x1Cu)) {  // 006EA78A jbe 0x006EA793
        c.eax = 0x1u;  // 006EA78C mov eax, 0x01
        goto loc_006EA795;  // 006EA791 jmp 0x006EA795
    }
    c.eax = 0u;  // 006EA793 xor eax, eax
loc_006EA795:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006EA795 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006EA79C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006EA7A0 jnp 0x006EA7A8
        W32(c.esp + 0x3Cu, c.xmm[4].u[0]);  // 006EA7A2 movss [esp+0x3C], xmm4
    }
    c.ecx = R32(c.esp + 0x34u);  // 006EA7A8 mov ecx, [esp+0x34]
    W32(c.esp + 0x1Cu, c.ecx);  // 006EA7AC mov [esp+0x1C], ecx
    if (c.xmm[3].f[0] > F(c.esp + 0x1Cu)) {  // 006EA7B5 jbe 0x006EA7BE
        c.eax = 0x1u;  // 006EA7B7 mov eax, 0x01
        goto loc_006EA7C0;  // 006EA7BC jmp 0x006EA7C0
    }
    c.eax = 0u;  // 006EA7BE xor eax, eax
loc_006EA7C0:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006EA7C0 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006EA7C7 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006EA7CB jnp 0x006EA7D3
        W32(c.esp + 0x34u, c.xmm[3].u[0]);  // 006EA7CD movss [esp+0x34], xmm3
    }
    c.edx = R32(c.esp + 0x40u);  // 006EA7D3 mov edx, [esp+0x40]
    W32(c.esp + 0x1Cu, c.edx);  // 006EA7D7 mov [esp+0x1C], edx
    if (c.xmm[2].f[0] > F(c.esp + 0x1Cu)) {  // 006EA7E0 jbe 0x006EA7E9
        c.eax = 0x1u;  // 006EA7E2 mov eax, 0x01
        goto loc_006EA7EB;  // 006EA7E7 jmp 0x006EA7EB
    }
    c.eax = 0u;  // 006EA7E9 xor eax, eax
loc_006EA7EB:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006EA7EB cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006EA7F2 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006EA7F6 jnp 0x006EA7FE
        W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 006EA7F8 movss [esp+0x40], xmm2
    }
    c.eax = R32(0x921FDCu);  // 006EA7FE mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x9ACu);  // 006EA803 mov ecx, [eax+0x9AC]
    c.edx = 0u;  // 006EA809 xor edx, edx
    c.edi = c.edi + 1u;  // 006EA80B inc edi
    SetLow8(c.edx, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 006EA80E setl dl
    c.ecx = c.edx;  // 006EA811 mov ecx, edx
    if (c.ecx != c.ebx) goto loc_006EA690;  // 006EA815 jnz 0x006EA690
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 006EA81B movss xmm0, dword ptr [esp+0x44]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006EA821 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 006EA827 movss xmm0, dword ptr [esp+0x30]
    c.eax = R32(c.esp + 0x20u);  // 006EA82D mov eax, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006EA831 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006EA837 movss xmm0, dword ptr [esp+0x38]
    c.ecx = R32(c.esp + 0x24u);  // 006EA83D mov ecx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006EA841 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 006EA847 movss xmm0, dword ptr [esp+0x3C]
    c.edx = R32(c.esp + 0x28u);  // 006EA84D mov edx, [esp+0x28]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006EA851 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 006EA857 movss xmm0, dword ptr [esp+0x34]
    W32(c.esp + 0x6Cu, c.eax);  // 006EA85D mov [esp+0x6C], eax
    c.eax = R32(c.esp + 0x20u);  // 006EA861 mov eax, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006EA865 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 006EA86B movss xmm0, dword ptr [esp+0x40]
    W32(c.esp + 0x70u, c.ecx);  // 006EA871 mov [esp+0x70], ecx
    c.ecx = R32(c.esp + 0x24u);  // 006EA875 mov ecx, [esp+0x24]
    W32(c.esp + 0xA8u, c.eax);  // 006EA879 mov [esp+0xA8], eax
    LoadSS(c, 2, R32(c.esp + 0xA8u));  // 006EA880 movss xmm2, dword ptr [esp+0xA8]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x6Cu);  // 006EA889 subss xmm2, [esp+0x6C]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006EA88F movss [esp+0x28], xmm0
    W32(c.esp + 0xACu, c.ecx);  // 006EA895 mov [esp+0xAC], ecx
    LoadSS(c, 1, R32(c.esp + 0xACu));  // 006EA89C movss xmm1, dword ptr [esp+0xAC]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x70u);  // 006EA8A5 subss xmm1, [esp+0x70]
    W32(c.esp + 0x74u, c.edx);  // 006EA8AB mov [esp+0x74], edx
    c.edx = R32(c.esp + 0x28u);  // 006EA8AF mov edx, [esp+0x28]
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 006EA8B3 movss [esp+0x20], xmm2
    c.eax = R32(c.esp + 0x20u);  // 006EA8B9 mov eax, [esp+0x20]
    LoadSS(c, 2, R32(0x83EB24u));  // 006EA8BD movss xmm2, dword ptr [0x0083EB24]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 006EA8C5 movss [esp+0x24], xmm1
    c.ecx = R32(c.esp + 0x24u);  // 006EA8CB mov ecx, [esp+0x24]
    W32(c.esp + 0xCu, c.eax);  // 006EA8CF mov [esp+0x0C], eax
    LoadSS(c, 3, R32(c.esp + 0xCu));  // 006EA8D3 movss xmm3, dword ptr [esp+0x0C]
    W32(c.esp + 0xB0u, c.edx);  // 006EA8D9 mov [esp+0xB0], edx
    LoadSS(c, 0, R32(c.esp + 0xB0u));  // 006EA8E0 movss xmm0, dword ptr [esp+0xB0]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x74u);  // 006EA8E9 subss xmm0, [esp+0x74]
    W32(c.esp + 0x10u, c.ecx);  // 006EA8EF mov [esp+0x10], ecx
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 006EA8F3 movss xmm1, dword ptr [esp+0x10]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006EA8F9 movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 006EA8FF mov edx, [esp+0x28]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 006EA903 mulss xmm3, xmm2
    W32(c.esp + 0xCu, c.xmm[3].u[0]);  // 006EA907 movss [esp+0x0C], xmm3
    c.eax = R32(c.esp + 0xCu);  // 006EA90D mov eax, [esp+0x0C]
    W32(c.esp + 0x14u, c.edx);  // 006EA911 mov [esp+0x14], edx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 006EA915 movss xmm0, dword ptr [esp+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 006EA91B mulss xmm1, xmm2
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 006EA91F movss [esp+0x10], xmm1
    c.ecx = R32(c.esp + 0x10u);  // 006EA925 mov ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.eax);  // 006EA929 mov [esp+0x20], eax
    c.eax = c.esp + 0x6Cu;  // 006EA92D lea eax, [esp+0x6C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 006EA931 mulss xmm0, xmm2
    W32(c.esp + 0x24u, c.ecx);  // 006EA935 mov [esp+0x24], ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006EA939 movss [esp+0x14], xmm0
    c.edx = R32(c.esp + 0x14u);  // 006EA93F mov edx, [esp+0x14]
    Push(c, c.eax);  // 006EA943 push eax
    c.ecx = c.esp + 0xACu;  // 006EA944 lea ecx, [esp+0xAC]
    Push(c, c.ecx);  // 006EA94B push ecx
    W32(c.esp + 0x30u, c.edx);  // 006EA94C mov [esp+0x30], edx
    CallAt(c, R32(0x922268u), 0x006EA956);  // 006EA950 call [0x00922268]
    c.edx = R32(c.esp + 0xF4u);  // 006EA956 mov edx, [esp+0xF4]
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 006EA95D movss xmm1, dword ptr [esp+0x2C]
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 006EA963 movss xmm2, dword ptr [esp+0x28]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x78u));  // 006EA969 addss xmm1, [esp+0x78]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x74u));  // 006EA96F addss xmm2, [esp+0x74]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006EA975 fmul [0x0083EB24]
    W32(c.esp + 0x34u, c.edx);  // 006EA97B mov [esp+0x34], edx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 006EA97F movss xmm0, dword ptr [esp+0x34]
    FstpF(c, c.esp + 0x24u);  // 006EA985 fstp [esp+0x24]
    c.eax = R32(c.esp + 0x24u);  // 006EA989 mov eax, [esp+0x24]
    W32(c.esp + 0x20u, c.eax);  // 006EA98D mov [esp+0x20], eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 006EA991 mulss xmm0, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006EA997 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 006EA99D movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x7Cu));  // 006EA9A3 addss xmm0, [esp+0x7C]
    W32(c.esp + 0xBCu, c.xmm[2].u[0]);  // 006EA9A9 movss [esp+0xBC], xmm2
    W32(c.esp + 0xC0u, c.xmm[1].u[0]);  // 006EA9B2 movss [esp+0xC0], xmm1
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 006EA9BB movss [esp+0xC4], xmm0
    Push(c, 0x81AFE0u);  // 006EA9C4 push 0x81AFE0
    CallAt(c, R32(0x9222DCu), 0x006EA9CF);  // 006EA9C9 call [0x009222DC]
    c.esp = c.esp + 0xCu;  // 006EA9CF add esp, 0x0C
    if (int32_t(c.eax) <= 0) goto loc_006EAF9D;  // 006EA9D4 jle 0x006EAF9D
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006EA9DA movss xmm0, dword ptr [esp+0x38]
    LoadSS(c, 4, R32(c.esp + 0x44u));  // 006EA9E0 movss xmm4, dword ptr [esp+0x44]
    LoadSS(c, 3, R32(c.esp + 0x30u));  // 006EA9E6 movss xmm3, dword ptr [esp+0x30]
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 006EA9EC movss xmm1, dword ptr [esp+0x34]
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 006EA9F2 movss xmm2, dword ptr [esp+0x3C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006EA9F8 movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 006EA9FE mov eax, [esp+0x14]
    W32(c.esp + 0x68u, c.eax);  // 006EAA02 mov [esp+0x68], eax
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006EAA06 movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 006EAA0C mov eax, [esp+0x14]
    W32(c.esp + 0x28u, c.eax);  // 006EAA10 mov [esp+0x28], eax
    W32(c.esp + 0xCu, c.xmm[4].u[0]);  // 006EAA14 movss [esp+0x0C], xmm4
    c.ecx = R32(c.esp + 0xCu);  // 006EAA1A mov ecx, [esp+0x0C]
    W32(c.esp + 0x60u, c.ecx);  // 006EAA1E mov [esp+0x60], ecx
    W32(c.esp + 0x10u, c.xmm[3].u[0]);  // 006EAA22 movss [esp+0x10], xmm3
    c.edx = R32(c.esp + 0x10u);  // 006EAA28 mov edx, [esp+0x10]
    W32(c.esp + 0x64u, c.edx);  // 006EAA2C mov [esp+0x64], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006EAA30 movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 006EAA36 mov eax, [esp+0x14]
    W32(c.esp + 0x50u, c.eax);  // 006EAA3A mov [esp+0x50], eax
    W32(c.esp + 0xCu, c.xmm[4].u[0]);  // 006EAA3E movss [esp+0x0C], xmm4
    c.ecx = R32(c.esp + 0xCu);  // 006EAA44 mov ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.ecx);  // 006EAA48 mov [esp+0x20], ecx
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 006EAA4C movss [esp+0x10], xmm1
    c.edx = R32(c.esp + 0x10u);  // 006EAA52 mov edx, [esp+0x10]
    W32(c.esp + 0x24u, c.edx);  // 006EAA56 mov [esp+0x24], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006EAA5A movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 006EAA60 mov eax, [esp+0x14]
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 006EAA64 movss xmm0, dword ptr [esp+0x40]
    W32(c.esp + 0xA4u, c.eax);  // 006EAA6A mov [esp+0xA4], eax
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 006EAA71 movss [esp+0x0C], xmm2
    c.ecx = R32(c.esp + 0xCu);  // 006EAA77 mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[3].u[0]);  // 006EAA7B movss [esp+0x10], xmm3
    c.edx = R32(c.esp + 0x10u);  // 006EAA81 mov edx, [esp+0x10]
    W32(c.esp + 0x48u, c.ecx);  // 006EAA85 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 006EAA89 mov [esp+0x4C], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006EAA8D movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 006EAA93 mov eax, [esp+0x14]
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 006EAA97 movss [esp+0x0C], xmm2
    c.ecx = R32(c.esp + 0xCu);  // 006EAA9D mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 006EAAA1 movss [esp+0x10], xmm1
    c.edx = R32(c.esp + 0x10u);  // 006EAAA7 mov edx, [esp+0x10]
    W32(c.esp + 0x98u, c.eax);  // 006EAAAB mov [esp+0x98], eax
    W32(c.esp + 0x9Cu, c.ecx);  // 006EAAB2 mov [esp+0x9C], ecx
    W32(c.esp + 0xA0u, c.edx);  // 006EAAB9 mov [esp+0xA0], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006EAAC0 movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 006EAAC6 mov eax, [esp+0x14]
    W32(c.esp + 0xCu, c.xmm[4].u[0]);  // 006EAACA movss [esp+0x0C], xmm4
    c.ecx = R32(c.esp + 0xCu);  // 006EAAD0 mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[3].u[0]);  // 006EAAD4 movss [esp+0x10], xmm3
    c.edx = R32(c.esp + 0x10u);  // 006EAADA mov edx, [esp+0x10]
    W32(c.esp + 0x8Cu, c.eax);  // 006EAADE mov [esp+0x8C], eax
    W32(c.esp + 0x90u, c.ecx);  // 006EAAE5 mov [esp+0x90], ecx
    W32(c.esp + 0x94u, c.edx);  // 006EAAEC mov [esp+0x94], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006EAAF3 movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 006EAAF9 mov eax, [esp+0x14]
    W32(c.esp + 0xCu, c.xmm[4].u[0]);  // 006EAAFD movss [esp+0x0C], xmm4
    c.ecx = R32(c.esp + 0xCu);  // 006EAB03 mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 006EAB07 movss [esp+0x10], xmm1
    c.edx = R32(c.esp + 0x10u);  // 006EAB0D mov edx, [esp+0x10]
    W32(c.esp + 0x5Cu, c.eax);  // 006EAB11 mov [esp+0x5C], eax
    W32(c.esp + 0x84u, c.ecx);  // 006EAB15 mov [esp+0x84], ecx
    W32(c.esp + 0x88u, c.edx);  // 006EAB1C mov [esp+0x88], edx
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 006EAB23 movss [esp+0x0C], xmm2
    c.ecx = R32(c.esp + 0xCu);  // 006EAB29 mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[3].u[0]);  // 006EAB2D movss [esp+0x10], xmm3
    c.edx = R32(c.esp + 0x10u);  // 006EAB33 mov edx, [esp+0x10]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006EAB37 movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 006EAB3D mov eax, [esp+0x14]
    W32(c.esp + 0x80u, c.eax);  // 006EAB41 mov [esp+0x80], eax
    c.eax = R32(0x921FDCu);  // 006EAB48 mov eax, [0x00921FDC]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x54u, c.ecx);  // 006EAB4F mov [esp+0x54], ecx
    W32(c.esp + 0x58u, c.edx);  // 006EAB53 mov [esp+0x58], edx
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 006EAB57 movss [esp+0x0C], xmm2
    c.ecx = R32(c.esp + 0xCu);  // 006EAB5D mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 006EAB61 movss [esp+0x10], xmm1
    c.edx = R32(c.esp + 0x10u);  // 006EAB67 mov edx, [esp+0x10]
    W32(c.esp + 0x78u, c.ecx);  // 006EAB6B mov [esp+0x78], ecx
    W32(c.esp + 0x7Cu, c.edx);  // 006EAB6F mov [esp+0x7C], edx
    if (ua != ub) {  // 006EAB73 jz 0x006EAB7A
        c.esi = c.eax + 0x4u;  // 006EAB75 lea esi, [eax+0x04]
        goto loc_006EAB7C;  // 006EAB78 jmp 0x006EAB7C
    }
    c.esi = 0u;  // 006EAB7A xor esi, esi
loc_006EAB7C:
    Push(c, 0x81AFD0u);  // 006EAB7C push 0x81AFD0
    c.ecx = c.esp + 0x1Cu;  // 006EAB81 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006EAB8A);  // 006EAB85 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 006EAB8A movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.eax);  // 006EAB92 push eax
    c.ecx = c.esp + 0x10u;  // 006EAB93 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006EAB97 push ecx
    c.edx = c.esp + 0x28u;  // 006EAB98 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006EAB9C push edx
    c.eax = c.esp + 0x6Cu;  // 006EAB9D lea eax, [esp+0x6C]
    Push(c, c.eax);  // 006EABA1 push eax
    Push(c, c.ecx);  // 006EABA2 push ecx
    c.ecx = R32(c.esi);  // 006EABA3 mov ecx, [esi]
    c.eax = c.esp;  // 006EABA5 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006EABA7 mov [esp+0x40], esp
    Push(c, 0x6D2D60u);  // 006EABAB push 0x6D2D60
    Push(c, c.ebx);  // 006EABB0 push ebx
    Push(c, c.ebx);  // 006EABB1 push ebx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006EABB2 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006EABB8 movss [esp+0x30], xmm0
    c.xmm[0] = X86Xmm{};  // 006EABBE xorps xmm0, xmm0
    Push(c, c.ebx);  // 006EABC1 push ebx
    Push(c, c.ebx);  // 006EABC2 push ebx
    W8(c.esp + 0xFCu, uint8_t(0x1u));  // 006EABC3 mov byte ptr [esp+0xFC], 0x01
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006EABCB movss [esp+0x3C], xmm0
    W32(c.eax, c.ecx);  // 006EABD1 mov [eax], ecx
    CallAt(c, 0x0073AFD0, 0x006EABD8);  // 006EABD3 call 0x0073AFD0
    c.esp = c.esp + 0x28u;  // 006EABD8 add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 006EABDB lea ecx, [esp+0x18]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 006EABDF mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x006EABEB);  // 006EABE6 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006EABEB mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006EABF2 jz 0x006EABF9
        c.esi = c.eax + 0x4u;  // 006EABF4 lea esi, [eax+0x04]
        goto loc_006EABFB;  // 006EABF7 jmp 0x006EABFB
    }
    c.esi = 0u;  // 006EABF9 xor esi, esi
loc_006EABFB:
    Push(c, 0x81AFC0u);  // 006EABFB push 0x81AFC0
    c.ecx = c.esp + 0x1Cu;  // 006EAC00 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006EAC09);  // 006EAC04 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 006EAC09 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.eax);  // 006EAC11 push eax
    c.edx = c.esp + 0x10u;  // 006EAC12 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006EAC16 push edx
    c.edx = R32(c.esi);  // 006EAC17 mov edx, [esi]
    c.eax = c.esp + 0xA4u;  // 006EAC19 lea eax, [esp+0xA4]
    Push(c, c.eax);  // 006EAC20 push eax
    c.ecx = c.esp + 0x2Cu;  // 006EAC21 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006EAC25 push ecx
    Push(c, c.ecx);  // 006EAC26 push ecx
    c.eax = c.esp;  // 006EAC27 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006EAC29 mov [esp+0x40], esp
    Push(c, 0x6D2D60u);  // 006EAC2D push 0x6D2D60
    Push(c, c.ebx);  // 006EAC32 push ebx
    Push(c, c.ebx);  // 006EAC33 push ebx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006EAC34 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006EAC3A movss [esp+0x30], xmm0
    c.xmm[0] = X86Xmm{};  // 006EAC40 xorps xmm0, xmm0
    Push(c, c.ebx);  // 006EAC43 push ebx
    Push(c, c.ebx);  // 006EAC44 push ebx
    W8(c.esp + 0xFCu, uint8_t(0x2u));  // 006EAC45 mov byte ptr [esp+0xFC], 0x02
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006EAC4D movss [esp+0x3C], xmm0
    W32(c.eax, c.edx);  // 006EAC53 mov [eax], edx
    CallAt(c, 0x0073AFD0, 0x006EAC5A);  // 006EAC55 call 0x0073AFD0
    c.esp = c.esp + 0x28u;  // 006EAC5A add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 006EAC5D lea ecx, [esp+0x18]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 006EAC61 mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x006EAC6D);  // 006EAC68 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006EAC6D mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006EAC74 jz 0x006EAC7B
        c.esi = c.eax + 0x4u;  // 006EAC76 lea esi, [eax+0x04]
        goto loc_006EAC7D;  // 006EAC79 jmp 0x006EAC7D
    }
    c.esi = 0u;  // 006EAC7B xor esi, esi
loc_006EAC7D:
    Push(c, 0x81AFB0u);  // 006EAC7D push 0x81AFB0
    c.ecx = c.esp + 0x1Cu;  // 006EAC82 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006EAC8B);  // 006EAC86 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 006EAC8B movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.eax);  // 006EAC93 push eax
    c.eax = c.esp + 0x10u;  // 006EAC94 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006EAC98 push eax
    c.ecx = c.esp + 0xA4u;  // 006EAC99 lea ecx, [esp+0xA4]
    Push(c, c.ecx);  // 006EACA0 push ecx
    c.edx = c.esp + 0x54u;  // 006EACA1 lea edx, [esp+0x54]
    Push(c, c.edx);  // 006EACA5 push edx
    Push(c, c.ecx);  // 006EACA6 push ecx
    c.ecx = R32(c.esi);  // 006EACA7 mov ecx, [esi]
    c.eax = c.esp;  // 006EACA9 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006EACAB mov [esp+0x40], esp
    Push(c, 0x6D2D60u);  // 006EACAF push 0x6D2D60
    Push(c, c.ebx);  // 006EACB4 push ebx
    Push(c, c.ebx);  // 006EACB5 push ebx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006EACB6 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006EACBC movss [esp+0x30], xmm0
    c.xmm[0] = X86Xmm{};  // 006EACC2 xorps xmm0, xmm0
    Push(c, c.ebx);  // 006EACC5 push ebx
    Push(c, c.ebx);  // 006EACC6 push ebx
    W8(c.esp + 0xFCu, uint8_t(0x3u));  // 006EACC7 mov byte ptr [esp+0xFC], 0x03
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006EACCF movss [esp+0x3C], xmm0
    W32(c.eax, c.ecx);  // 006EACD5 mov [eax], ecx
    CallAt(c, 0x0073AFD0, 0x006EACDC);  // 006EACD7 call 0x0073AFD0
    c.esp = c.esp + 0x28u;  // 006EACDC add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 006EACDF lea ecx, [esp+0x18]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 006EACE3 mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x006EACEF);  // 006EACEA call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006EACEF mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006EACF6 jz 0x006EACFD
        c.esi = c.eax + 0x4u;  // 006EACF8 lea esi, [eax+0x04]
        goto loc_006EACFF;  // 006EACFB jmp 0x006EACFF
    }
    c.esi = 0u;  // 006EACFD xor esi, esi
loc_006EACFF:
    Push(c, 0x81AFA0u);  // 006EACFF push 0x81AFA0
    c.ecx = c.esp + 0x1Cu;  // 006EAD04 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006EAD0D);  // 006EAD08 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 006EAD0D movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.eax);  // 006EAD15 push eax
    c.edx = c.esp + 0xA0u;  // 006EAD16 lea edx, [esp+0xA0]
    Push(c, c.edx);  // 006EAD1D push edx
    c.edx = R32(c.esi);  // 006EAD1E mov edx, [esi]
    c.eax = c.esp + 0x68u;  // 006EAD20 lea eax, [esp+0x68]
    Push(c, c.eax);  // 006EAD24 push eax
    c.ecx = c.esp + 0x54u;  // 006EAD25 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 006EAD29 push ecx
    Push(c, c.ecx);  // 006EAD2A push ecx
    c.eax = c.esp;  // 006EAD2B mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006EAD2D mov [esp+0x40], esp
    Push(c, 0x6D2D60u);  // 006EAD31 push 0x6D2D60
    Push(c, c.ebx);  // 006EAD36 push ebx
    Push(c, c.ebx);  // 006EAD37 push ebx
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 006EAD38 movss [esp+0xBC], xmm0
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 006EAD41 movss [esp+0xC0], xmm0
    c.xmm[0] = X86Xmm{};  // 006EAD4A xorps xmm0, xmm0
    Push(c, c.ebx);  // 006EAD4D push ebx
    Push(c, c.ebx);  // 006EAD4E push ebx
    W8(c.esp + 0xFCu, uint8_t(0x4u));  // 006EAD4F mov byte ptr [esp+0xFC], 0x04
    W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 006EAD57 movss [esp+0xCC], xmm0
    W32(c.eax, c.edx);  // 006EAD60 mov [eax], edx
    CallAt(c, 0x0073AFD0, 0x006EAD67);  // 006EAD62 call 0x0073AFD0
    c.esp = c.esp + 0x28u;  // 006EAD67 add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 006EAD6A lea ecx, [esp+0x18]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 006EAD6E mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x006EAD7A);  // 006EAD75 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006EAD7A mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006EAD81 jz 0x006EAD88
        c.esi = c.eax + 0x4u;  // 006EAD83 lea esi, [eax+0x04]
        goto loc_006EAD8A;  // 006EAD86 jmp 0x006EAD8A
    }
    c.esi = 0u;  // 006EAD88 xor esi, esi
loc_006EAD8A:
    Push(c, 0x81AF90u);  // 006EAD8A push 0x81AF90
    c.ecx = c.esp + 0x1Cu;  // 006EAD8F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006EAD98);  // 006EAD93 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 006EAD98 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.eax);  // 006EADA0 push eax
    c.eax = c.esp + 0x4Cu;  // 006EADA1 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 006EADA5 push eax
    c.ecx = c.esp + 0x8Cu;  // 006EADA6 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 006EADAD push ecx
    c.edx = c.esp + 0x9Cu;  // 006EADAE lea edx, [esp+0x9C]
    Push(c, c.edx);  // 006EADB5 push edx
    Push(c, c.ecx);  // 006EADB6 push ecx
    c.ecx = R32(c.esi);  // 006EADB7 mov ecx, [esi]
    c.eax = c.esp;  // 006EADB9 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006EADBB mov [esp+0x40], esp
    Push(c, 0x6D2D60u);  // 006EADBF push 0x6D2D60
    Push(c, c.ebx);  // 006EADC4 push ebx
    Push(c, c.ebx);  // 006EADC5 push ebx
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 006EADC6 movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 006EADCC movss [esp+0x6C], xmm0
    c.xmm[0] = X86Xmm{};  // 006EADD2 xorps xmm0, xmm0
    Push(c, c.ebx);  // 006EADD5 push ebx
    Push(c, c.ebx);  // 006EADD6 push ebx
    W8(c.esp + 0xFCu, uint8_t(0x5u));  // 006EADD7 mov byte ptr [esp+0xFC], 0x05
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 006EADDF movss [esp+0x78], xmm0
    W32(c.eax, c.ecx);  // 006EADE5 mov [eax], ecx
    CallAt(c, 0x0073AFD0, 0x006EADEC);  // 006EADE7 call 0x0073AFD0
    c.esp = c.esp + 0x28u;  // 006EADEC add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 006EADEF lea ecx, [esp+0x18]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 006EADF3 mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x006EADFF);  // 006EADFA call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006EADFF mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006EAE06 jz 0x006EAE0D
        c.esi = c.eax + 0x4u;  // 006EAE08 lea esi, [eax+0x04]
        goto loc_006EAE0F;  // 006EAE0B jmp 0x006EAE0F
    }
    c.esi = 0u;  // 006EAE0D xor esi, esi
loc_006EAE0F:
    Push(c, 0x81AF80u);  // 006EAE0F push 0x81AF80
    c.ecx = c.esp + 0x1Cu;  // 006EAE14 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006EAE1D);  // 006EAE18 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 006EAE1D movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.eax);  // 006EAE25 push eax
    c.edx = c.esp + 0x4Cu;  // 006EAE26 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 006EAE2A push edx
    c.edx = R32(c.esi);  // 006EAE2B mov edx, [esi]
    c.eax = c.esp + 0x80u;  // 006EAE2D lea eax, [esp+0x80]
    Push(c, c.eax);  // 006EAE34 push eax
    c.ecx = c.esp + 0x90u;  // 006EAE35 lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 006EAE3C push ecx
    Push(c, c.ecx);  // 006EAE3D push ecx
    c.eax = c.esp;  // 006EAE3E mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006EAE40 mov [esp+0x40], esp
    Push(c, 0x6D2D60u);  // 006EAE44 push 0x6D2D60
    Push(c, c.ebx);  // 006EAE49 push ebx
    Push(c, c.ebx);  // 006EAE4A push ebx
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 006EAE4B movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 006EAE51 movss [esp+0x6C], xmm0
    c.xmm[0] = X86Xmm{};  // 006EAE57 xorps xmm0, xmm0
    Push(c, c.ebx);  // 006EAE5A push ebx
    Push(c, c.ebx);  // 006EAE5B push ebx
    W8(c.esp + 0xFCu, uint8_t(0x6u));  // 006EAE5C mov byte ptr [esp+0xFC], 0x06
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 006EAE64 movss [esp+0x78], xmm0
    W32(c.eax, c.edx);  // 006EAE6A mov [eax], edx
    CallAt(c, 0x0073AFD0, 0x006EAE71);  // 006EAE6C call 0x0073AFD0
    c.esp = c.esp + 0x28u;  // 006EAE71 add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 006EAE74 lea ecx, [esp+0x18]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 006EAE78 mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x006EAE84);  // 006EAE7F call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006EAE84 mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006EAE8B jz 0x006EAE92
        c.esi = c.eax + 0x4u;  // 006EAE8D lea esi, [eax+0x04]
        goto loc_006EAE94;  // 006EAE90 jmp 0x006EAE94
    }
    c.esi = 0u;  // 006EAE92 xor esi, esi
loc_006EAE94:
    Push(c, 0x81AF70u);  // 006EAE94 push 0x81AF70
    c.ecx = c.esp + 0x1Cu;  // 006EAE99 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006EAEA2);  // 006EAE9D call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 006EAEA2 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.eax);  // 006EAEAA push eax
    c.eax = c.esp + 0x88u;  // 006EAEAB lea eax, [esp+0x88]
    Push(c, c.eax);  // 006EAEB2 push eax
    c.ecx = c.esp + 0x80u;  // 006EAEB3 lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 006EAEBA push ecx
    c.edx = c.esp + 0x60u;  // 006EAEBB lea edx, [esp+0x60]
    Push(c, c.edx);  // 006EAEBF push edx
    Push(c, c.ecx);  // 006EAEC0 push ecx
    c.ecx = R32(c.esi);  // 006EAEC1 mov ecx, [esi]
    c.eax = c.esp;  // 006EAEC3 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006EAEC5 mov [esp+0x40], esp
    Push(c, 0x6D2D60u);  // 006EAEC9 push 0x6D2D60
    Push(c, c.ebx);  // 006EAECE push ebx
    Push(c, c.ebx);  // 006EAECF push ebx
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 006EAED0 movss [esp+0xA4], xmm0
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 006EAED9 movss [esp+0xA8], xmm0
    c.xmm[0] = X86Xmm{};  // 006EAEE2 xorps xmm0, xmm0
    Push(c, c.ebx);  // 006EAEE5 push ebx
    Push(c, c.ebx);  // 006EAEE6 push ebx
    W8(c.esp + 0xFCu, uint8_t(0x7u));  // 006EAEE7 mov byte ptr [esp+0xFC], 0x07
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 006EAEEF movss [esp+0xB4], xmm0
    W32(c.eax, c.ecx);  // 006EAEF8 mov [eax], ecx
    CallAt(c, 0x0073AFD0, 0x006EAEFF);  // 006EAEFA call 0x0073AFD0
    c.esp = c.esp + 0x28u;  // 006EAEFF add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 006EAF02 lea ecx, [esp+0x18]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 006EAF06 mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x006EAF12);  // 006EAF0D call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006EAF12 mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006EAF19 jz 0x006EAF20
        c.esi = c.eax + 0x4u;  // 006EAF1B lea esi, [eax+0x04]
        goto loc_006EAF22;  // 006EAF1E jmp 0x006EAF22
    }
    c.esi = 0u;  // 006EAF20 xor esi, esi
loc_006EAF22:
    Push(c, 0x81AF60u);  // 006EAF22 push 0x81AF60
    c.ecx = c.esp + 0x1Cu;  // 006EAF27 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006EAF30);  // 006EAF2B call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 006EAF30 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.eax);  // 006EAF38 push eax
    c.edx = c.esp + 0x7Cu;  // 006EAF39 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 006EAF3D push edx
    c.edx = R32(c.esi);  // 006EAF3E mov edx, [esi]
    c.eax = c.esp + 0x98u;  // 006EAF40 lea eax, [esp+0x98]
    Push(c, c.eax);  // 006EAF47 push eax
    c.ecx = c.esp + 0x60u;  // 006EAF48 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 006EAF4C push ecx
    Push(c, c.ecx);  // 006EAF4D push ecx
    c.eax = c.esp;  // 006EAF4E mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006EAF50 mov [esp+0x40], esp
    Push(c, 0x6D2D60u);  // 006EAF54 push 0x6D2D60
    Push(c, c.ebx);  // 006EAF59 push ebx
    Push(c, c.ebx);  // 006EAF5A push ebx
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 006EAF5B movss [esp+0x98], xmm0
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 006EAF64 movss [esp+0x9C], xmm0
    c.xmm[0] = X86Xmm{};  // 006EAF6D xorps xmm0, xmm0
    Push(c, c.ebx);  // 006EAF70 push ebx
    Push(c, c.ebx);  // 006EAF71 push ebx
    W8(c.esp + 0xFCu, uint8_t(0x8u));  // 006EAF72 mov byte ptr [esp+0xFC], 0x08
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 006EAF7A movss [esp+0xA8], xmm0
    W32(c.eax, c.edx);  // 006EAF83 mov [eax], edx
    CallAt(c, 0x0073AFD0, 0x006EAF8A);  // 006EAF85 call 0x0073AFD0
    c.esp = c.esp + 0x28u;  // 006EAF8A add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 006EAF8D lea ecx, [esp+0x18]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 006EAF91 mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x006EAF9D);  // 006EAF98 call 0x0011D640
loc_006EAF9D:
    c.eax = R32(0x921FFCu);  // 006EAF9D mov eax, [0x00921FFC]
    Push(c, c.eax);  // 006EAFA2 push eax
    c.ecx = c.esp + 0x7Cu;  // 006EAFA3 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 006EAFA7 push ecx
    CallAt(c, R32(0x922B20u), 0x006EAFAE);  // 006EAFA8 call [0x00922B20]
    c.edx = R32(c.eax);  // 006EAFAE mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006EAFB0 mov ecx, [eax+0x04]
    W32(c.esp + 0x98u, c.edx);  // 006EAFB3 mov [esp+0x98], edx
    c.edx = R32(c.eax + 0x8u);  // 006EAFBA mov edx, [eax+0x08]
    c.eax = R32(0x921FFCu);  // 006EAFBD mov eax, [0x00921FFC]
    W32(c.esp + 0x9Cu, c.ecx);  // 006EAFC2 mov [esp+0x9C], ecx
    Push(c, c.eax);  // 006EAFC9 push eax
    c.ecx = c.esp + 0x90u;  // 006EAFCA lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 006EAFD1 push ecx
    W32(c.esp + 0xA8u, c.edx);  // 006EAFD2 mov [esp+0xA8], edx
    CallAt(c, R32(0x922B20u), 0x006EAFDF);  // 006EAFD9 call [0x00922B20]
    c.edx = R32(c.eax);  // 006EAFDF mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006EAFE1 mov ecx, [eax+0x04]
    W32(c.esp + 0x64u, c.edx);  // 006EAFE4 mov [esp+0x64], edx
    c.edx = R32(c.eax + 0x8u);  // 006EAFE8 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 006EAFEB movss xmm0, dword ptr [esp+0x64]
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 006EAFF1 movss [esp+0xD0], xmm0
    LoadSS(c, 0, R32(c.esp + 0xA4u));  // 006EAFFA movss xmm0, dword ptr [esp+0xA4]
    c.eax = c.esp + 0xC4u;  // 006EB003 lea eax, [esp+0xC4]
    W32(c.esp + 0x68u, c.ecx);  // 006EB00A mov [esp+0x68], ecx
    Push(c, c.eax);  // 006EB00E push eax
    c.ecx = c.esp + 0xD4u;  // 006EB00F lea ecx, [esp+0xD4]
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 006EB016 movss [esp+0xD8], xmm0
    LoadSS(c, 0, R32(c.esp + 0xD0u));  // 006EB01F movss xmm0, dword ptr [esp+0xD0]
    Push(c, c.ecx);  // 006EB028 push ecx
    W32(c.esp + 0x74u, c.edx);  // 006EB029 mov [esp+0x74], edx
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 006EB02D movss [esp+0xE0], xmm0
    CallAt(c, R32(0x922268u), 0x006EB03C);  // 006EB036 call [0x00922268]
    c.edx = R32(c.esp + 0x34u);  // 006EB03C mov edx, [esp+0x34]
    FstpF(c, c.esp + 0x30u);  // 006EB040 fstp [esp+0x30]
    c.eax = R32(c.esp + 0x30u);  // 006EB044 mov eax, [esp+0x30]
    W32(c.esp + 0x30u, c.eax);  // 006EB048 mov [esp+0x30], eax
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 006EB04C movss xmm0, dword ptr [esp+0x30]
    c.esp = c.esp + 0x18u;  // 006EB052 add esp, 0x18
    W32(c.esp + 0x2Cu, c.edx);  // 006EB055 mov [esp+0x2C], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x2Cu)) {  // 006EB05E jbe 0x006EB067
        c.eax = 0x1u;  // 006EB060 mov eax, 0x01
        goto loc_006EB069;  // 006EB065 jmp 0x006EB069
    }
    c.eax = 0u;  // 006EB067 xor eax, eax
loc_006EB069:
    c.esi = R32(c.esp + 0xDCu);  // 006EB069 mov esi, [esp+0xDC]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006EB070 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006EB07B lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.eax = R32(c.esp + 0xE0u);  // 006EB07F mov eax, [esp+0xE0]
    W32(c.esp + 0xD4u, 0xFFFFFFFFu);  // 006EB086 mov dword ptr [esp+0xD4], 0xFFFFFFFF
    if (EvenParity(ua & ub)) {  // 006EB091 jnp 0x006EB097
        W8(c.esi, uint8_t((c.ebx & 0xFF)));  // 006EB093 mov byte ptr [esi], bl
        goto loc_006EB09A;  // 006EB095 jmp 0x006EB09A
    }
    W8(c.esi, uint8_t(0x1u));  // 006EB097 mov byte ptr [esi], 0x01
loc_006EB09A:
    if (c.eax != c.ebx) {  // 006EB09C jz 0x006EB0A7
        Push(c, c.eax);  // 006EB09E push eax
        CallAt(c, 0x002F5E10, 0x006EB0A4);  // 006EB09F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EB0A4 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xCCu);  // 006EB0A7 mov ecx, [esp+0xCC]
    c.edi = Pop(c);  // 006EB0AE pop edi
    c.eax = c.esi;  // 006EB0AF mov eax, esi
    c.esi = Pop(c);  // 006EB0B1 pop esi
    W32(c.fs_base, c.ecx);  // 006EB0B2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006EB0B9 pop ebx
    c.esp = c.esp + 0xCCu;  // 006EB0BA add esp, 0xCC
    return Ret(c);  // 006EB0C0 ret
}

// BroLvl_mons1_InitJeepGunnerTable (0070A3D0): fills the level object's hash map (hash to value), mons1_jeep_gunner_dummies; the texts mons1_jeep_gunner_dummies; calls StringMap_Index_PROLOGUE_461120, ScriptString_SetText, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE
void BroLvl_mons1_InitJeepGunnerTable(X86Context& c) {
    Push(c, c.ebp);  // 0070A3D0 push ebp
    c.ebp = c.esp;  // 0070A3D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0070A3D3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 0070A3D6 sub esp, 0x10
    c.ecx = R32(0x921FDCu);  // 0070A3D9 mov ecx, [0x00921FDC]
    Push(c, c.ebx);  // 0070A3DF push ebx
    Push(c, c.ebp);  // 0070A3E0 push ebp
    Push(c, c.esi);  // 0070A3E1 push esi
    Push(c, c.edi);  // 0070A3E2 push edi
    Push(c, 0x81A2ECu);  // 0070A3E3 push 0x81A2EC
    c.eax = c.esp + 0x14u;  // 0070A3E8 lea eax, [esp+0x14]
    c.edi = 0xC966B4D2u;  // 0070A3EC mov edi, 0xC966B4D2
    Push(c, c.eax);  // 0070A3F1 push eax
    c.ecx = c.ecx + 0x238u;  // 0070A3F2 add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 0070A3F8 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x0070A401);  // 0070A3FC call 0x00461120
    c.ecx = c.eax;  // 0070A401 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070A408);  // 0070A403 call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 0070A408 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070A40C push ecx
    c.ecx = R32(0x921FDCu);  // 0070A40D mov ecx, [0x00921FDC]
    c.ebx = 0x66022405u;  // 0070A413 mov ebx, 0x66022405
    c.ecx = c.ecx + 0x19Cu;  // 0070A418 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 0070A41E mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 0070A422 mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x0070A42B);  // 0070A426 call 0x004641E0
    c.esi = c.eax;  // 0070A42B mov esi, eax
    c.edx = c.esp + 0x18u;  // 0070A42D lea edx, [esp+0x18]
    Push(c, c.edx);  // 0070A431 push edx
    c.eax = c.esp + 0x14u;  // 0070A432 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0070A436 push eax
    c.ecx = c.esi;  // 0070A437 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A43E);  // 0070A439 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0070A43E mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 0070A442 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 0070A445 xor ebp, ebp
    if (c.eax == c.ecx) {  // 0070A449 jnz 0x0070A466
        c.ecx = c.esp + 0x18u;  // 0070A44B lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0070A44F push ecx
        c.edx = c.esp + 0x14u;  // 0070A450 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0070A454 push edx
        c.ecx = c.esi;  // 0070A455 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A457 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A45B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A464);  // 0070A45F call 0x004608A0
        c.eax = R32(c.eax);  // 0070A464 mov eax, [eax]
    }
    c.ecx = R32(0x8CB828u);  // 0070A466 mov ecx, [0x008CB828]
    W32(c.eax + 0xCu, c.ecx);  // 0070A46C mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070A46F mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070A475 lea edx, [esp+0x18]
    c.ebx = 0x66022406u;  // 0070A479 mov ebx, 0x66022406
    Push(c, c.edx);  // 0070A47E push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070A47F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070A485 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070A489 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070A492);  // 0070A48D call 0x004641E0
    c.esi = c.eax;  // 0070A492 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070A494 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070A498 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070A499 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070A49D push ecx
    c.ecx = c.esi;  // 0070A49E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A4A5);  // 0070A4A0 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070A4A5 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070A4AC jnz 0x0070A4C9
        c.edx = c.esp + 0x18u;  // 0070A4AE lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070A4B2 push edx
        c.eax = c.esp + 0x14u;  // 0070A4B3 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070A4B7 push eax
        c.ecx = c.esi;  // 0070A4B8 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A4BA mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A4BE mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A4C7);  // 0070A4C2 call 0x004608A0
        c.eax = R32(c.eax);  // 0070A4C7 mov eax, [eax]
    }
    c.ecx = R32(0x8CB834u);  // 0070A4C9 mov ecx, [0x008CB834]
    W32(c.eax + 0xCu, c.ecx);  // 0070A4CF mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070A4D2 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070A4D8 lea edx, [esp+0x18]
    c.ebx = 0x66022407u;  // 0070A4DC mov ebx, 0x66022407
    Push(c, c.edx);  // 0070A4E1 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070A4E2 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070A4E8 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070A4EC mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070A4F5);  // 0070A4F0 call 0x004641E0
    c.esi = c.eax;  // 0070A4F5 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070A4F7 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070A4FB push eax
    c.ecx = c.esp + 0x1Cu;  // 0070A4FC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070A500 push ecx
    c.ecx = c.esi;  // 0070A501 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A508);  // 0070A503 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070A508 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070A50F jnz 0x0070A52C
        c.edx = c.esp + 0x18u;  // 0070A511 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070A515 push edx
        c.eax = c.esp + 0x14u;  // 0070A516 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070A51A push eax
        c.ecx = c.esi;  // 0070A51B mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A51D mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A521 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A52A);  // 0070A525 call 0x004608A0
        c.eax = R32(c.eax);  // 0070A52A mov eax, [eax]
    }
    c.ecx = R32(0x8CB840u);  // 0070A52C mov ecx, [0x008CB840]
    W32(c.eax + 0xCu, c.ecx);  // 0070A532 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070A535 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070A53B lea edx, [esp+0x18]
    c.ebx = 0x200B231Cu;  // 0070A53F mov ebx, 0x200B231C
    Push(c, c.edx);  // 0070A544 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070A545 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070A54B mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070A54F mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070A558);  // 0070A553 call 0x004641E0
    c.esi = c.eax;  // 0070A558 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070A55A lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070A55E push eax
    c.ecx = c.esp + 0x1Cu;  // 0070A55F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070A563 push ecx
    c.ecx = c.esi;  // 0070A564 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A56B);  // 0070A566 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070A56B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070A572 jnz 0x0070A58F
        c.edx = c.esp + 0x18u;  // 0070A574 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070A578 push edx
        c.eax = c.esp + 0x14u;  // 0070A579 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070A57D push eax
        c.ecx = c.esi;  // 0070A57E mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A580 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A584 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A58D);  // 0070A588 call 0x004608A0
        c.eax = R32(c.eax);  // 0070A58D mov eax, [eax]
    }
    c.ecx = R32(0x8CB924u);  // 0070A58F mov ecx, [0x008CB924]
    W32(c.eax + 0xCu, c.ecx);  // 0070A595 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070A598 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070A59E lea edx, [esp+0x18]
    c.ebx = 0x200B2302u;  // 0070A5A2 mov ebx, 0x200B2302
    Push(c, c.edx);  // 0070A5A7 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070A5A8 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070A5AE mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070A5B2 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070A5BB);  // 0070A5B6 call 0x004641E0
    c.esi = c.eax;  // 0070A5BB mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070A5BD lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070A5C1 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070A5C2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070A5C6 push ecx
    c.ecx = c.esi;  // 0070A5C7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A5CE);  // 0070A5C9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070A5CE mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070A5D5 jnz 0x0070A5F2
        c.edx = c.esp + 0x18u;  // 0070A5D7 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070A5DB push edx
        c.eax = c.esp + 0x14u;  // 0070A5DC lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070A5E0 push eax
        c.ecx = c.esi;  // 0070A5E1 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A5E3 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A5E7 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A5F0);  // 0070A5EB call 0x004608A0
        c.eax = R32(c.eax);  // 0070A5F0 mov eax, [eax]
    }
    c.ecx = R32(0x8CB918u);  // 0070A5F2 mov ecx, [0x008CB918]
    W32(c.eax + 0xCu, c.ecx);  // 0070A5F8 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070A5FB mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070A601 lea edx, [esp+0x18]
    c.ebx = 0xDF3DBDCBu;  // 0070A605 mov ebx, 0xDF3DBDCB
    Push(c, c.edx);  // 0070A60A push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070A60B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070A611 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070A615 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070A61E);  // 0070A619 call 0x004641E0
    c.esi = c.eax;  // 0070A61E mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070A620 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070A624 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070A625 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070A629 push ecx
    c.ecx = c.esi;  // 0070A62A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A631);  // 0070A62C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070A631 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070A638 jnz 0x0070A655
        c.edx = c.esp + 0x18u;  // 0070A63A lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070A63E push edx
        c.eax = c.esp + 0x14u;  // 0070A63F lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070A643 push eax
        c.ecx = c.esi;  // 0070A644 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A646 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A64A mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A653);  // 0070A64E call 0x004608A0
        c.eax = R32(c.eax);  // 0070A653 mov eax, [eax]
    }
    c.ecx = R32(0x8CB81Cu);  // 0070A655 mov ecx, [0x008CB81C]
    W32(c.eax + 0xCu, c.ecx);  // 0070A65B mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070A65E mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070A664 lea edx, [esp+0x18]
    c.ebx = 0x3E30571Cu;  // 0070A668 mov ebx, 0x3E30571C
    Push(c, c.edx);  // 0070A66D push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070A66E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070A674 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070A678 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070A681);  // 0070A67C call 0x004641E0
    c.esi = c.eax;  // 0070A681 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070A683 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070A687 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070A688 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070A68C push ecx
    c.ecx = c.esi;  // 0070A68D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A694);  // 0070A68F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070A694 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070A69B jnz 0x0070A6B8
        c.edx = c.esp + 0x18u;  // 0070A69D lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070A6A1 push edx
        c.eax = c.esp + 0x14u;  // 0070A6A2 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070A6A6 push eax
        c.ecx = c.esi;  // 0070A6A7 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A6A9 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A6AD mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A6B6);  // 0070A6B1 call 0x004608A0
        c.eax = R32(c.eax);  // 0070A6B6 mov eax, [eax]
    }
    c.ecx = R32(0x8CB8E8u);  // 0070A6B8 mov ecx, [0x008CB8E8]
    W32(c.eax + 0xCu, c.ecx);  // 0070A6BE mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070A6C1 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070A6C7 lea edx, [esp+0x18]
    c.ebx = 0x948F8C16u;  // 0070A6CB mov ebx, 0x948F8C16
    Push(c, c.edx);  // 0070A6D0 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070A6D1 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070A6D7 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070A6DB mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070A6E4);  // 0070A6DF call 0x004641E0
    c.esi = c.eax;  // 0070A6E4 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070A6E6 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070A6EA push eax
    c.ecx = c.esp + 0x1Cu;  // 0070A6EB lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070A6EF push ecx
    c.ecx = c.esi;  // 0070A6F0 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A6F7);  // 0070A6F2 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070A6F7 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070A6FE jnz 0x0070A71B
        c.edx = c.esp + 0x18u;  // 0070A700 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070A704 push edx
        c.eax = c.esp + 0x14u;  // 0070A705 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070A709 push eax
        c.ecx = c.esi;  // 0070A70A mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A70C mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A710 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A719);  // 0070A714 call 0x004608A0
        c.eax = R32(c.eax);  // 0070A719 mov eax, [eax]
    }
    c.ecx = R32(0x8CB8DCu);  // 0070A71B mov ecx, [0x008CB8DC]
    W32(c.eax + 0xCu, c.ecx);  // 0070A721 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070A724 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070A72A lea edx, [esp+0x18]
    c.ebx = 0x2A3A17E1u;  // 0070A72E mov ebx, 0x2A3A17E1
    Push(c, c.edx);  // 0070A733 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070A734 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070A73A mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070A73E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070A747);  // 0070A742 call 0x004641E0
    c.esi = c.eax;  // 0070A747 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070A749 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070A74D push eax
    c.ecx = c.esp + 0x1Cu;  // 0070A74E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070A752 push ecx
    c.ecx = c.esi;  // 0070A753 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A75A);  // 0070A755 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070A75A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070A761 jnz 0x0070A77E
        c.edx = c.esp + 0x18u;  // 0070A763 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070A767 push edx
        c.eax = c.esp + 0x14u;  // 0070A768 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070A76C push eax
        c.ecx = c.esi;  // 0070A76D mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A76F mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A773 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A77C);  // 0070A777 call 0x004608A0
        c.eax = R32(c.eax);  // 0070A77C mov eax, [eax]
    }
    c.ecx = R32(0x8CB900u);  // 0070A77E mov ecx, [0x008CB900]
    W32(c.eax + 0xCu, c.ecx);  // 0070A784 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070A787 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070A78D lea edx, [esp+0x18]
    c.ebx = 0xC60AF893u;  // 0070A791 mov ebx, 0xC60AF893
    Push(c, c.edx);  // 0070A796 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070A797 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070A79D mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070A7A1 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070A7AA);  // 0070A7A5 call 0x004641E0
    c.esi = c.eax;  // 0070A7AA mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070A7AC lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070A7B0 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070A7B1 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070A7B5 push ecx
    c.ecx = c.esi;  // 0070A7B6 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A7BD);  // 0070A7B8 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070A7BD mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070A7C4 jnz 0x0070A7E1
        c.edx = c.esp + 0x18u;  // 0070A7C6 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070A7CA push edx
        c.eax = c.esp + 0x14u;  // 0070A7CB lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070A7CF push eax
        c.ecx = c.esi;  // 0070A7D0 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A7D2 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A7D6 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A7DF);  // 0070A7DA call 0x004608A0
        c.eax = R32(c.eax);  // 0070A7DF mov eax, [eax]
    }
    c.ecx = R32(0x8CB8F4u);  // 0070A7E1 mov ecx, [0x008CB8F4]
    W32(c.eax + 0xCu, c.ecx);  // 0070A7E7 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070A7EA mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070A7F0 lea edx, [esp+0x18]
    c.ebx = 0x3E302F1Cu;  // 0070A7F4 mov ebx, 0x3E302F1C
    Push(c, c.edx);  // 0070A7F9 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070A7FA add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070A800 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070A804 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070A80D);  // 0070A808 call 0x004641E0
    c.esi = c.eax;  // 0070A80D mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070A80F lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070A813 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070A814 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070A818 push ecx
    c.ecx = c.esi;  // 0070A819 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A820);  // 0070A81B call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070A820 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070A827 jnz 0x0070A844
        c.edx = c.esp + 0x18u;  // 0070A829 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070A82D push edx
        c.eax = c.esp + 0x14u;  // 0070A82E lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070A832 push eax
        c.ecx = c.esi;  // 0070A833 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A835 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A839 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A842);  // 0070A83D call 0x004608A0
        c.eax = R32(c.eax);  // 0070A842 mov eax, [eax]
    }
    c.ecx = R32(0x8CB8B8u);  // 0070A844 mov ecx, [0x008CB8B8]
    W32(c.eax + 0xCu, c.ecx);  // 0070A84A mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070A84D mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070A853 lea edx, [esp+0x18]
    c.ebx = 0x948F8C08u;  // 0070A857 mov ebx, 0x948F8C08
    Push(c, c.edx);  // 0070A85C push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070A85D add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070A863 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070A867 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070A870);  // 0070A86B call 0x004641E0
    c.esi = c.eax;  // 0070A870 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070A872 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070A876 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070A877 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070A87B push ecx
    c.ecx = c.esi;  // 0070A87C mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A883);  // 0070A87E call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070A883 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070A88A jnz 0x0070A8A7
        c.edx = c.esp + 0x18u;  // 0070A88C lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070A890 push edx
        c.eax = c.esp + 0x14u;  // 0070A891 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070A895 push eax
        c.ecx = c.esi;  // 0070A896 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A898 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A89C mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A8A5);  // 0070A8A0 call 0x004608A0
        c.eax = R32(c.eax);  // 0070A8A5 mov eax, [eax]
    }
    c.ecx = R32(0x8CB8ACu);  // 0070A8A7 mov ecx, [0x008CB8AC]
    W32(c.eax + 0xCu, c.ecx);  // 0070A8AD mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070A8B0 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070A8B6 lea edx, [esp+0x18]
    c.ebx = 0x163A17E1u;  // 0070A8BA mov ebx, 0x163A17E1
    Push(c, c.edx);  // 0070A8BF push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070A8C0 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070A8C6 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070A8CA mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070A8D3);  // 0070A8CE call 0x004641E0
    c.esi = c.eax;  // 0070A8D3 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070A8D5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070A8D9 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070A8DA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070A8DE push ecx
    c.ecx = c.esi;  // 0070A8DF mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A8E6);  // 0070A8E1 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070A8E6 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070A8ED jnz 0x0070A90A
        c.edx = c.esp + 0x18u;  // 0070A8EF lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070A8F3 push edx
        c.eax = c.esp + 0x14u;  // 0070A8F4 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070A8F8 push eax
        c.ecx = c.esi;  // 0070A8F9 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A8FB mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A8FF mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A908);  // 0070A903 call 0x004608A0
        c.eax = R32(c.eax);  // 0070A908 mov eax, [eax]
    }
    c.ecx = R32(0x8CB8D0u);  // 0070A90A mov ecx, [0x008CB8D0]
    W32(c.eax + 0xCu, c.ecx);  // 0070A910 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070A913 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070A919 lea edx, [esp+0x18]
    c.ebx = 0xC605F893u;  // 0070A91D mov ebx, 0xC605F893
    Push(c, c.edx);  // 0070A922 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070A923 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070A929 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070A92D mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070A936);  // 0070A931 call 0x004641E0
    c.esi = c.eax;  // 0070A936 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070A938 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070A93C push eax
    c.ecx = c.esp + 0x1Cu;  // 0070A93D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070A941 push ecx
    c.ecx = c.esi;  // 0070A942 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A949);  // 0070A944 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070A949 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070A950 jnz 0x0070A96D
        c.edx = c.esp + 0x18u;  // 0070A952 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070A956 push edx
        c.eax = c.esp + 0x14u;  // 0070A957 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070A95B push eax
        c.ecx = c.esi;  // 0070A95C mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A95E mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A962 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A96B);  // 0070A966 call 0x004608A0
        c.eax = R32(c.eax);  // 0070A96B mov eax, [eax]
    }
    c.ecx = R32(0x8CB8C4u);  // 0070A96D mov ecx, [0x008CB8C4]
    W32(c.eax + 0xCu, c.ecx);  // 0070A973 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070A976 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070A97C lea edx, [esp+0x18]
    c.ebx = 0x2618256u;  // 0070A980 mov ebx, 0x2618256
    Push(c, c.edx);  // 0070A985 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070A986 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070A98C mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070A990 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070A999);  // 0070A994 call 0x004641E0
    c.esi = c.eax;  // 0070A999 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070A99B lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070A99F push eax
    c.ecx = c.esp + 0x1Cu;  // 0070A9A0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070A9A4 push ecx
    c.ecx = c.esi;  // 0070A9A5 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070A9AC);  // 0070A9A7 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070A9AC mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070A9B3 jnz 0x0070A9D0
        c.edx = c.esp + 0x18u;  // 0070A9B5 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070A9B9 push edx
        c.eax = c.esp + 0x14u;  // 0070A9BA lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070A9BE push eax
        c.ecx = c.esi;  // 0070A9BF mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070A9C1 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070A9C5 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070A9CE);  // 0070A9C9 call 0x004608A0
        c.eax = R32(c.eax);  // 0070A9CE mov eax, [eax]
    }
    c.ecx = R32(0x8CB888u);  // 0070A9D0 mov ecx, [0x008CB888]
    W32(c.eax + 0xCu, c.ecx);  // 0070A9D6 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070A9D9 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070A9DF lea edx, [esp+0x18]
    c.ebx = 0xC6009863u;  // 0070A9E3 mov ebx, 0xC6009863
    Push(c, c.edx);  // 0070A9E8 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070A9E9 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070A9EF mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070A9F3 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070A9FC);  // 0070A9F7 call 0x004641E0
    c.esi = c.eax;  // 0070A9FC mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070A9FE lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070AA02 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070AA03 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070AA07 push ecx
    c.ecx = c.esi;  // 0070AA08 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070AA0F);  // 0070AA0A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070AA0F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070AA16 jnz 0x0070AA33
        c.edx = c.esp + 0x18u;  // 0070AA18 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070AA1C push edx
        c.eax = c.esp + 0x14u;  // 0070AA1D lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070AA21 push eax
        c.ecx = c.esi;  // 0070AA22 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070AA24 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070AA28 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070AA31);  // 0070AA2C call 0x004608A0
        c.eax = R32(c.eax);  // 0070AA31 mov eax, [eax]
    }
    c.ecx = R32(0x8CB87Cu);  // 0070AA33 mov ecx, [0x008CB87C]
    W32(c.eax + 0xCu, c.ecx);  // 0070AA39 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070AA3C mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070AA42 lea edx, [esp+0x18]
    c.ebx = 0xC09F09C9u;  // 0070AA46 mov ebx, 0xC09F09C9
    Push(c, c.edx);  // 0070AA4B push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070AA4C add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070AA52 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070AA56 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070AA5F);  // 0070AA5A call 0x004641E0
    c.esi = c.eax;  // 0070AA5F mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070AA61 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070AA65 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070AA66 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070AA6A push ecx
    c.ecx = c.esi;  // 0070AA6B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070AA72);  // 0070AA6D call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070AA72 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070AA79 jnz 0x0070AA96
        c.edx = c.esp + 0x18u;  // 0070AA7B lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070AA7F push edx
        c.eax = c.esp + 0x14u;  // 0070AA80 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070AA84 push eax
        c.ecx = c.esi;  // 0070AA85 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070AA87 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070AA8B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070AA94);  // 0070AA8F call 0x004608A0
        c.eax = R32(c.eax);  // 0070AA94 mov eax, [eax]
    }
    c.ecx = R32(0x8CB8A0u);  // 0070AA96 mov ecx, [0x008CB8A0]
    W32(c.eax + 0xCu, c.ecx);  // 0070AA9C mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070AA9F mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070AAA5 lea edx, [esp+0x18]
    c.ebx = 0x4C3051D4u;  // 0070AAA9 mov ebx, 0x4C3051D4
    Push(c, c.edx);  // 0070AAAE push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070AAAF add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070AAB5 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070AAB9 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070AAC2);  // 0070AABD call 0x004641E0
    c.esi = c.eax;  // 0070AAC2 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070AAC4 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070AAC8 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070AAC9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070AACD push ecx
    c.ecx = c.esi;  // 0070AACE mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070AAD5);  // 0070AAD0 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070AAD5 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070AADC jnz 0x0070AAF9
        c.edx = c.esp + 0x18u;  // 0070AADE lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070AAE2 push edx
        c.eax = c.esp + 0x14u;  // 0070AAE3 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070AAE7 push eax
        c.ecx = c.esi;  // 0070AAE8 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070AAEA mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070AAEE mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070AAF7);  // 0070AAF2 call 0x004608A0
        c.eax = R32(c.eax);  // 0070AAF7 mov eax, [eax]
    }
    c.ecx = R32(0x8CB894u);  // 0070AAF9 mov ecx, [0x008CB894]
    W32(c.eax + 0xCu, c.ecx);  // 0070AAFF mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070AB02 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070AB08 lea edx, [esp+0x18]
    c.ebx = 0xC602EB09u;  // 0070AB0C mov ebx, 0xC602EB09
    Push(c, c.edx);  // 0070AB11 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070AB12 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070AB18 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070AB1C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070AB25);  // 0070AB20 call 0x004641E0
    c.esi = c.eax;  // 0070AB25 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070AB27 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070AB2B push eax
    c.ecx = c.esp + 0x1Cu;  // 0070AB2C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070AB30 push ecx
    c.ecx = c.esi;  // 0070AB31 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070AB38);  // 0070AB33 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070AB38 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070AB3F jnz 0x0070AB5C
        c.edx = c.esp + 0x18u;  // 0070AB41 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070AB45 push edx
        c.eax = c.esp + 0x14u;  // 0070AB46 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070AB4A push eax
        c.ecx = c.esi;  // 0070AB4B mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070AB4D mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070AB51 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070AB5A);  // 0070AB55 call 0x004608A0
        c.eax = R32(c.eax);  // 0070AB5A mov eax, [eax]
    }
    c.ecx = R32(0x8CB858u);  // 0070AB5C mov ecx, [0x008CB858]
    W32(c.eax + 0xCu, c.ecx);  // 0070AB62 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070AB65 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070AB6B lea edx, [esp+0x18]
    c.ebx = 0x91F180B9u;  // 0070AB6F mov ebx, 0x91F180B9
    Push(c, c.edx);  // 0070AB74 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070AB75 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070AB7B mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070AB7F mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070AB88);  // 0070AB83 call 0x004641E0
    c.esi = c.eax;  // 0070AB88 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070AB8A lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070AB8E push eax
    c.ecx = c.esp + 0x1Cu;  // 0070AB8F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070AB93 push ecx
    c.ecx = c.esi;  // 0070AB94 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070AB9B);  // 0070AB96 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070AB9B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070ABA2 jnz 0x0070ABBF
        c.edx = c.esp + 0x18u;  // 0070ABA4 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070ABA8 push edx
        c.eax = c.esp + 0x14u;  // 0070ABA9 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070ABAD push eax
        c.ecx = c.esi;  // 0070ABAE mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070ABB0 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070ABB4 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070ABBD);  // 0070ABB8 call 0x004608A0
        c.eax = R32(c.eax);  // 0070ABBD mov eax, [eax]
    }
    c.ecx = R32(0x8CB84Cu);  // 0070ABBF mov ecx, [0x008CB84C]
    W32(c.eax + 0xCu, c.ecx);  // 0070ABC5 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070ABC8 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070ABCE lea edx, [esp+0x18]
    c.ebx = 0xC05D7A2Cu;  // 0070ABD2 mov ebx, 0xC05D7A2C
    Push(c, c.edx);  // 0070ABD7 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070ABD8 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070ABDE mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070ABE2 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070ABEB);  // 0070ABE6 call 0x004641E0
    c.esi = c.eax;  // 0070ABEB mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070ABED lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070ABF1 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070ABF2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070ABF6 push ecx
    c.ecx = c.esi;  // 0070ABF7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070ABFE);  // 0070ABF9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070ABFE mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070AC05 jnz 0x0070AC22
        c.edx = c.esp + 0x18u;  // 0070AC07 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070AC0B push edx
        c.eax = c.esp + 0x14u;  // 0070AC0C lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070AC10 push eax
        c.ecx = c.esi;  // 0070AC11 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070AC13 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070AC17 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070AC20);  // 0070AC1B call 0x004608A0
        c.eax = R32(c.eax);  // 0070AC20 mov eax, [eax]
    }
    c.ecx = R32(0x8CB864u);  // 0070AC22 mov ecx, [0x008CB864]
    W32(c.eax + 0xCu, c.ecx);  // 0070AC28 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070AC2B mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070AC31 lea edx, [esp+0x18]
    c.ebx = 0x7430EBF8u;  // 0070AC35 mov ebx, 0x7430EBF8
    Push(c, c.edx);  // 0070AC3A push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070AC3B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070AC41 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070AC45 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070AC4E);  // 0070AC49 call 0x004641E0
    c.esi = c.eax;  // 0070AC4E mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070AC50 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070AC54 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070AC55 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070AC59 push ecx
    c.ecx = c.esi;  // 0070AC5A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070AC61);  // 0070AC5C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070AC61 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070AC68 jnz 0x0070AC85
        c.edx = c.esp + 0x18u;  // 0070AC6A lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070AC6E push edx
        c.eax = c.esp + 0x14u;  // 0070AC6F lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070AC73 push eax
        c.ecx = c.esi;  // 0070AC74 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070AC76 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070AC7A mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070AC83);  // 0070AC7E call 0x004608A0
        c.eax = R32(c.eax);  // 0070AC83 mov eax, [eax]
    }
    c.ecx = R32(0x8CB870u);  // 0070AC85 mov ecx, [0x008CB870]
    W32(c.eax + 0xCu, c.ecx);  // 0070AC8B mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070AC8E mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070AC94 lea edx, [esp+0x18]
    c.ebx = 0x20636EAFu;  // 0070AC98 mov ebx, 0x20636EAF
    Push(c, c.edx);  // 0070AC9D push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070AC9E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070ACA4 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070ACA8 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070ACB1);  // 0070ACAC call 0x004641E0
    c.esi = c.eax;  // 0070ACB1 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070ACB3 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070ACB7 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070ACB8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070ACBC push ecx
    c.ecx = c.esi;  // 0070ACBD mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070ACC4);  // 0070ACBF call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070ACC4 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070ACCB jnz 0x0070ACE8
        c.edx = c.esp + 0x18u;  // 0070ACCD lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070ACD1 push edx
        c.eax = c.esp + 0x14u;  // 0070ACD2 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070ACD6 push eax
        c.ecx = c.esi;  // 0070ACD7 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070ACD9 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070ACDD mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070ACE6);  // 0070ACE1 call 0x004608A0
        c.eax = R32(c.eax);  // 0070ACE6 mov eax, [eax]
    }
    c.ecx = R32(0x8CB90Cu);  // 0070ACE8 mov ecx, [0x008CB90C]
    W32(c.eax + 0xCu, c.ecx);  // 0070ACEE mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070ACF1 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070ACF7 lea edx, [esp+0x18]
    c.ebx = 0xA93D9EF3u;  // 0070ACFB mov ebx, 0xA93D9EF3
    Push(c, c.edx);  // 0070AD00 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070AD01 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070AD07 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070AD0B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070AD14);  // 0070AD0F call 0x004641E0
    c.esi = c.eax;  // 0070AD14 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070AD16 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070AD1A push eax
    c.ecx = c.esp + 0x1Cu;  // 0070AD1B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070AD1F push ecx
    c.ecx = c.esi;  // 0070AD20 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070AD27);  // 0070AD22 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070AD27 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070AD2E jnz 0x0070AD5C
        c.edx = c.esp + 0x18u;  // 0070AD30 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070AD34 push edx
        c.eax = c.esp + 0x14u;  // 0070AD35 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070AD39 push eax
        c.ecx = c.esi;  // 0070AD3A mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070AD3C mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070AD40 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070AD49);  // 0070AD44 call 0x004608A0
        c.eax = R32(c.eax);  // 0070AD49 mov eax, [eax]
        c.ecx = R32(0x8CB930u);  // 0070AD4B mov ecx, [0x008CB930]
        W32(c.eax + 0xCu, c.ecx);  // 0070AD51 mov [eax+0x0C], ecx
        c.edi = Pop(c);  // 0070AD54 pop edi
        c.esi = Pop(c);  // 0070AD55 pop esi
        c.ebp = Pop(c);  // 0070AD56 pop ebp
        c.ebx = Pop(c);  // 0070AD57 pop ebx
        c.esp = c.ebp;  // 0070AD58 mov esp, ebp
        c.ebp = Pop(c);  // 0070AD5A pop ebp
        return Ret(c);  // 0070AD5B ret
    }
    c.edx = R32(0x8CB930u);  // 0070AD5C mov edx, [0x008CB930]
    c.edi = Pop(c);  // 0070AD62 pop edi
    W32(c.eax + 0xCu, c.edx);  // 0070AD63 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 0070AD66 pop esi
    c.ebp = Pop(c);  // 0070AD67 pop ebp
    c.ebx = Pop(c);  // 0070AD68 pop ebx
    c.esp = c.ebp;  // 0070AD69 mov esp, ebp
    c.ebp = Pop(c);  // 0070AD6B pop ebp
    return Ret(c);  // 0070AD6C ret
}

// BroLvl_mons1_InitJeepPassengerTable (0070AD70): fills the level object's hash maps (hash to value), mons1_jeep_passenger_dummies; the texts mons1_jeep_passenger_dummies, mons1_smith_death; calls StringMap_Index_PROLOGUE_461120, ScriptString_SetText, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_464110
void BroLvl_mons1_InitJeepPassengerTable(X86Context& c) {
    Push(c, c.ebp);  // 0070AD70 push ebp
    c.ebp = c.esp;  // 0070AD71 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0070AD73 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 0070AD76 sub esp, 0x10
    c.ecx = R32(0x921FDCu);  // 0070AD79 mov ecx, [0x00921FDC]
    Push(c, c.ebx);  // 0070AD7F push ebx
    Push(c, c.ebp);  // 0070AD80 push ebp
    Push(c, c.esi);  // 0070AD81 push esi
    Push(c, c.edi);  // 0070AD82 push edi
    Push(c, 0x81A2CCu);  // 0070AD83 push 0x81A2CC
    c.eax = c.esp + 0x14u;  // 0070AD88 lea eax, [esp+0x14]
    c.edi = 0x2066E3C6u;  // 0070AD8C mov edi, 0x2066E3C6
    Push(c, c.eax);  // 0070AD91 push eax
    c.ecx = c.ecx + 0x238u;  // 0070AD92 add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 0070AD98 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x0070ADA1);  // 0070AD9C call 0x00461120
    c.ecx = c.eax;  // 0070ADA1 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070ADA8);  // 0070ADA3 call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 0070ADA8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070ADAC push ecx
    c.ecx = R32(0x921FDCu);  // 0070ADAD mov ecx, [0x00921FDC]
    c.ebx = 0xAD46D412u;  // 0070ADB3 mov ebx, 0xAD46D412
    c.ecx = c.ecx + 0x19Cu;  // 0070ADB8 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 0070ADBE mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 0070ADC2 mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x0070ADCB);  // 0070ADC6 call 0x004641E0
    c.esi = c.eax;  // 0070ADCB mov esi, eax
    c.edx = c.esp + 0x18u;  // 0070ADCD lea edx, [esp+0x18]
    Push(c, c.edx);  // 0070ADD1 push edx
    c.eax = c.esp + 0x14u;  // 0070ADD2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0070ADD6 push eax
    c.ecx = c.esi;  // 0070ADD7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070ADDE);  // 0070ADD9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0070ADDE mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 0070ADE2 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 0070ADE5 xor ebp, ebp
    if (c.eax == c.ecx) {  // 0070ADE9 jnz 0x0070AE06
        c.ecx = c.esp + 0x18u;  // 0070ADEB lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0070ADEF push ecx
        c.edx = c.esp + 0x14u;  // 0070ADF0 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0070ADF4 push edx
        c.ecx = c.esi;  // 0070ADF5 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070ADF7 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070ADFB mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070AE04);  // 0070ADFF call 0x004608A0
        c.eax = R32(c.eax);  // 0070AE04 mov eax, [eax]
    }
    c.ecx = R32(0x8CBFE4u);  // 0070AE06 mov ecx, [0x008CBFE4]
    W32(c.eax + 0xCu, c.ecx);  // 0070AE0C mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070AE0F mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070AE15 lea edx, [esp+0x18]
    c.ebx = 0x1B5047FBu;  // 0070AE19 mov ebx, 0x1B5047FB
    Push(c, c.edx);  // 0070AE1E push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070AE1F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070AE25 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070AE29 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070AE32);  // 0070AE2D call 0x004641E0
    c.esi = c.eax;  // 0070AE32 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070AE34 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070AE38 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070AE39 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070AE3D push ecx
    c.ecx = c.esi;  // 0070AE3E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070AE45);  // 0070AE40 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070AE45 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070AE4C jnz 0x0070AE69
        c.edx = c.esp + 0x18u;  // 0070AE4E lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070AE52 push edx
        c.eax = c.esp + 0x14u;  // 0070AE53 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070AE57 push eax
        c.ecx = c.esi;  // 0070AE58 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070AE5A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070AE5E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070AE67);  // 0070AE62 call 0x004608A0
        c.eax = R32(c.eax);  // 0070AE67 mov eax, [eax]
    }
    c.ecx = R32(0x8CBFF0u);  // 0070AE69 mov ecx, [0x008CBFF0]
    W32(c.eax + 0xCu, c.ecx);  // 0070AE6F mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070AE72 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070AE78 lea edx, [esp+0x18]
    c.ebx = 0x6A08E477u;  // 0070AE7C mov ebx, 0x6A08E477
    Push(c, c.edx);  // 0070AE81 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070AE82 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070AE88 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070AE8C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070AE95);  // 0070AE90 call 0x004641E0
    c.esi = c.eax;  // 0070AE95 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070AE97 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070AE9B push eax
    c.ecx = c.esp + 0x1Cu;  // 0070AE9C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070AEA0 push ecx
    c.ecx = c.esi;  // 0070AEA1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070AEA8);  // 0070AEA3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070AEA8 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070AEAF jnz 0x0070AECC
        c.edx = c.esp + 0x18u;  // 0070AEB1 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070AEB5 push edx
        c.eax = c.esp + 0x14u;  // 0070AEB6 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070AEBA push eax
        c.ecx = c.esi;  // 0070AEBB mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070AEBD mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070AEC1 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070AECA);  // 0070AEC5 call 0x004608A0
        c.eax = R32(c.eax);  // 0070AECA mov eax, [eax]
    }
    c.ecx = R32(0x8CBFFCu);  // 0070AECC mov ecx, [0x008CBFFC]
    W32(c.eax + 0xCu, c.ecx);  // 0070AED2 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070AED5 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070AEDB lea edx, [esp+0x18]
    c.ebx = 0x30ABD3EDu;  // 0070AEDF mov ebx, 0x30ABD3ED
    Push(c, c.edx);  // 0070AEE4 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070AEE5 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070AEEB mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070AEEF mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070AEF8);  // 0070AEF3 call 0x004641E0
    c.esi = c.eax;  // 0070AEF8 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070AEFA lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070AEFE push eax
    c.ecx = c.esp + 0x1Cu;  // 0070AEFF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070AF03 push ecx
    c.ecx = c.esi;  // 0070AF04 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070AF0B);  // 0070AF06 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070AF0B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070AF12 jnz 0x0070AF2F
        c.edx = c.esp + 0x18u;  // 0070AF14 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070AF18 push edx
        c.eax = c.esp + 0x14u;  // 0070AF19 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070AF1D push eax
        c.ecx = c.esi;  // 0070AF1E mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070AF20 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070AF24 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070AF2D);  // 0070AF28 call 0x004608A0
        c.eax = R32(c.eax);  // 0070AF2D mov eax, [eax]
    }
    c.ecx = R32(0x8CC008u);  // 0070AF2F mov ecx, [0x008CC008]
    W32(c.eax + 0xCu, c.ecx);  // 0070AF35 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070AF38 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070AF3E lea edx, [esp+0x18]
    c.ebx = 0x94CFE0D8u;  // 0070AF42 mov ebx, 0x94CFE0D8
    Push(c, c.edx);  // 0070AF47 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070AF48 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070AF4E mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070AF52 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070AF5B);  // 0070AF56 call 0x004641E0
    c.esi = c.eax;  // 0070AF5B mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070AF5D lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070AF61 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070AF62 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070AF66 push ecx
    c.ecx = c.esi;  // 0070AF67 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070AF6E);  // 0070AF69 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070AF6E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070AF75 jnz 0x0070AF92
        c.edx = c.esp + 0x18u;  // 0070AF77 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070AF7B push edx
        c.eax = c.esp + 0x14u;  // 0070AF7C lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070AF80 push eax
        c.ecx = c.esi;  // 0070AF81 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070AF83 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070AF87 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070AF90);  // 0070AF8B call 0x004608A0
        c.eax = R32(c.eax);  // 0070AF90 mov eax, [eax]
    }
    c.ecx = R32(0x8CC014u);  // 0070AF92 mov ecx, [0x008CC014]
    W32(c.eax + 0xCu, c.ecx);  // 0070AF98 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070AF9B mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070AFA1 lea edx, [esp+0x18]
    c.ebx = 0x94CFE0DBu;  // 0070AFA5 mov ebx, 0x94CFE0DB
    Push(c, c.edx);  // 0070AFAA push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070AFAB add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070AFB1 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070AFB5 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070AFBE);  // 0070AFB9 call 0x004641E0
    c.esi = c.eax;  // 0070AFBE mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070AFC0 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070AFC4 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070AFC5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070AFC9 push ecx
    c.ecx = c.esi;  // 0070AFCA mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070AFD1);  // 0070AFCC call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070AFD1 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070AFD8 jnz 0x0070AFF5
        c.edx = c.esp + 0x18u;  // 0070AFDA lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070AFDE push edx
        c.eax = c.esp + 0x14u;  // 0070AFDF lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070AFE3 push eax
        c.ecx = c.esi;  // 0070AFE4 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070AFE6 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070AFEA mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070AFF3);  // 0070AFEE call 0x004608A0
        c.eax = R32(c.eax);  // 0070AFF3 mov eax, [eax]
    }
    c.ecx = R32(0x8CC020u);  // 0070AFF5 mov ecx, [0x008CC020]
    W32(c.eax + 0xCu, c.ecx);  // 0070AFFB mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070AFFE mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070B004 lea edx, [esp+0x18]
    c.ebx = 0x94CFE0DAu;  // 0070B008 mov ebx, 0x94CFE0DA
    Push(c, c.edx);  // 0070B00D push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070B00E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070B014 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B018 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070B021);  // 0070B01C call 0x004641E0
    c.esi = c.eax;  // 0070B021 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070B023 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070B027 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070B028 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070B02C push ecx
    c.ecx = c.esi;  // 0070B02D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B034);  // 0070B02F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070B034 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070B03B jnz 0x0070B058
        c.edx = c.esp + 0x18u;  // 0070B03D lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070B041 push edx
        c.eax = c.esp + 0x14u;  // 0070B042 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070B046 push eax
        c.ecx = c.esi;  // 0070B047 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B049 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B04D mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B056);  // 0070B051 call 0x004608A0
        c.eax = R32(c.eax);  // 0070B056 mov eax, [eax]
    }
    c.ecx = R32(0x8CC020u);  // 0070B058 mov ecx, [0x008CC020]
    W32(c.eax + 0xCu, c.ecx);  // 0070B05E mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070B061 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070B067 lea edx, [esp+0x18]
    c.ebx = 0xA1DA04FCu;  // 0070B06B mov ebx, 0xA1DA04FC
    Push(c, c.edx);  // 0070B070 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070B071 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070B077 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B07B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070B084);  // 0070B07F call 0x004641E0
    c.esi = c.eax;  // 0070B084 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070B086 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070B08A push eax
    c.ecx = c.esp + 0x1Cu;  // 0070B08B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070B08F push ecx
    c.ecx = c.esi;  // 0070B090 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B097);  // 0070B092 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070B097 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070B09E jnz 0x0070B0BB
        c.edx = c.esp + 0x18u;  // 0070B0A0 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070B0A4 push edx
        c.eax = c.esp + 0x14u;  // 0070B0A5 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070B0A9 push eax
        c.ecx = c.esi;  // 0070B0AA mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B0AC mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B0B0 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B0B9);  // 0070B0B4 call 0x004608A0
        c.eax = R32(c.eax);  // 0070B0B9 mov eax, [eax]
    }
    c.ecx = R32(0x8CC02Cu);  // 0070B0BB mov ecx, [0x008CC02C]
    W32(c.eax + 0xCu, c.ecx);  // 0070B0C1 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070B0C4 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070B0CA lea edx, [esp+0x18]
    c.ebx = 0xF1119CC2u;  // 0070B0CE mov ebx, 0xF1119CC2
    Push(c, c.edx);  // 0070B0D3 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070B0D4 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070B0DA mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B0DE mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070B0E7);  // 0070B0E2 call 0x004641E0
    c.esi = c.eax;  // 0070B0E7 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070B0E9 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070B0ED push eax
    c.ecx = c.esp + 0x1Cu;  // 0070B0EE lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070B0F2 push ecx
    c.ecx = c.esi;  // 0070B0F3 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B0FA);  // 0070B0F5 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070B0FA mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070B101 jnz 0x0070B11E
        c.edx = c.esp + 0x18u;  // 0070B103 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070B107 push edx
        c.eax = c.esp + 0x14u;  // 0070B108 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070B10C push eax
        c.ecx = c.esi;  // 0070B10D mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B10F mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B113 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B11C);  // 0070B117 call 0x004608A0
        c.eax = R32(c.eax);  // 0070B11C mov eax, [eax]
    }
    c.ecx = R32(0x8CC038u);  // 0070B11E mov ecx, [0x008CC038]
    W32(c.eax + 0xCu, c.ecx);  // 0070B124 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070B127 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070B12D lea edx, [esp+0x18]
    c.ebx = 0x2233834Au;  // 0070B131 mov ebx, 0x2233834A
    Push(c, c.edx);  // 0070B136 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070B137 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070B13D mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B141 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070B14A);  // 0070B145 call 0x004641E0
    c.esi = c.eax;  // 0070B14A mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070B14C lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070B150 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070B151 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070B155 push ecx
    c.ecx = c.esi;  // 0070B156 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B15D);  // 0070B158 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070B15D mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070B164 jnz 0x0070B181
        c.edx = c.esp + 0x18u;  // 0070B166 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070B16A push edx
        c.eax = c.esp + 0x14u;  // 0070B16B lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070B16F push eax
        c.ecx = c.esi;  // 0070B170 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B172 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B176 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B17F);  // 0070B17A call 0x004608A0
        c.eax = R32(c.eax);  // 0070B17F mov eax, [eax]
    }
    c.ecx = R32(0x8CC044u);  // 0070B181 mov ecx, [0x008CC044]
    W32(c.eax + 0xCu, c.ecx);  // 0070B187 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070B18A mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070B190 lea edx, [esp+0x18]
    c.ebx = 0xF113EFA8u;  // 0070B194 mov ebx, 0xF113EFA8
    Push(c, c.edx);  // 0070B199 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070B19A add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070B1A0 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B1A4 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070B1AD);  // 0070B1A8 call 0x004641E0
    c.esi = c.eax;  // 0070B1AD mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070B1AF lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070B1B3 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070B1B4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070B1B8 push ecx
    c.ecx = c.esi;  // 0070B1B9 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B1C0);  // 0070B1BB call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070B1C0 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070B1C7 jnz 0x0070B1E4
        c.edx = c.esp + 0x18u;  // 0070B1C9 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070B1CD push edx
        c.eax = c.esp + 0x14u;  // 0070B1CE lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070B1D2 push eax
        c.ecx = c.esi;  // 0070B1D3 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B1D5 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B1D9 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B1E2);  // 0070B1DD call 0x004608A0
        c.eax = R32(c.eax);  // 0070B1E2 mov eax, [eax]
    }
    c.ecx = R32(0x8CC050u);  // 0070B1E4 mov ecx, [0x008CC050]
    W32(c.eax + 0xCu, c.ecx);  // 0070B1EA mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070B1ED mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070B1F3 lea edx, [esp+0x18]
    c.ebx = 0x4FBEAE8Au;  // 0070B1F7 mov ebx, 0x4FBEAE8A
    Push(c, c.edx);  // 0070B1FC push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070B1FD add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070B203 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B207 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070B210);  // 0070B20B call 0x004641E0
    c.esi = c.eax;  // 0070B210 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070B212 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070B216 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070B217 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070B21B push ecx
    c.ecx = c.esi;  // 0070B21C mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B223);  // 0070B21E call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070B223 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070B22A jnz 0x0070B247
        c.edx = c.esp + 0x18u;  // 0070B22C lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070B230 push edx
        c.eax = c.esp + 0x14u;  // 0070B231 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070B235 push eax
        c.ecx = c.esi;  // 0070B236 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B238 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B23C mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B245);  // 0070B240 call 0x004608A0
        c.eax = R32(c.eax);  // 0070B245 mov eax, [eax]
    }
    c.ecx = R32(0x8CC05Cu);  // 0070B247 mov ecx, [0x008CC05C]
    W32(c.eax + 0xCu, c.ecx);  // 0070B24D mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070B250 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070B256 lea edx, [esp+0x18]
    c.ebx = 0xF7D5CA5Du;  // 0070B25A mov ebx, 0xF7D5CA5D
    Push(c, c.edx);  // 0070B25F push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070B260 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070B266 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B26A mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070B273);  // 0070B26E call 0x004641E0
    c.esi = c.eax;  // 0070B273 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070B275 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070B279 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070B27A lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070B27E push ecx
    c.ecx = c.esi;  // 0070B27F mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B286);  // 0070B281 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070B286 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070B28D jnz 0x0070B2AA
        c.edx = c.esp + 0x18u;  // 0070B28F lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070B293 push edx
        c.eax = c.esp + 0x14u;  // 0070B294 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070B298 push eax
        c.ecx = c.esi;  // 0070B299 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B29B mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B29F mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B2A8);  // 0070B2A3 call 0x004608A0
        c.eax = R32(c.eax);  // 0070B2A8 mov eax, [eax]
    }
    c.ecx = R32(0x8CC068u);  // 0070B2AA mov ecx, [0x008CC068]
    W32(c.eax + 0xCu, c.ecx);  // 0070B2B0 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070B2B3 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070B2B9 lea edx, [esp+0x18]
    c.ebx = 0x56F12F26u;  // 0070B2BD mov ebx, 0x56F12F26
    Push(c, c.edx);  // 0070B2C2 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070B2C3 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070B2C9 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B2CD mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070B2D6);  // 0070B2D1 call 0x004641E0
    c.esi = c.eax;  // 0070B2D6 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070B2D8 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070B2DC push eax
    c.ecx = c.esp + 0x1Cu;  // 0070B2DD lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070B2E1 push ecx
    c.ecx = c.esi;  // 0070B2E2 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B2E9);  // 0070B2E4 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070B2E9 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070B2F0 jnz 0x0070B30D
        c.edx = c.esp + 0x18u;  // 0070B2F2 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070B2F6 push edx
        c.eax = c.esp + 0x14u;  // 0070B2F7 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070B2FB push eax
        c.ecx = c.esi;  // 0070B2FC mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B2FE mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B302 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B30B);  // 0070B306 call 0x004608A0
        c.eax = R32(c.eax);  // 0070B30B mov eax, [eax]
    }
    c.ecx = R32(0x8CC074u);  // 0070B30D mov ecx, [0x008CC074]
    W32(c.eax + 0xCu, c.ecx);  // 0070B313 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070B316 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070B31C lea edx, [esp+0x18]
    c.ebx = 0xA7D36D69u;  // 0070B320 mov ebx, 0xA7D36D69
    Push(c, c.edx);  // 0070B325 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070B326 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070B32C mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B330 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070B339);  // 0070B334 call 0x004641E0
    c.esi = c.eax;  // 0070B339 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070B33B lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070B33F push eax
    c.ecx = c.esp + 0x1Cu;  // 0070B340 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070B344 push ecx
    c.ecx = c.esi;  // 0070B345 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B34C);  // 0070B347 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070B34C mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070B353 jnz 0x0070B370
        c.edx = c.esp + 0x18u;  // 0070B355 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070B359 push edx
        c.eax = c.esp + 0x14u;  // 0070B35A lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070B35E push eax
        c.ecx = c.esi;  // 0070B35F mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B361 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B365 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B36E);  // 0070B369 call 0x004608A0
        c.eax = R32(c.eax);  // 0070B36E mov eax, [eax]
    }
    c.ecx = R32(0x8CC080u);  // 0070B370 mov ecx, [0x008CC080]
    W32(c.eax + 0xCu, c.ecx);  // 0070B376 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070B379 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070B37F lea edx, [esp+0x18]
    c.ebx = 0x6788CCA2u;  // 0070B383 mov ebx, 0x6788CCA2
    Push(c, c.edx);  // 0070B388 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070B389 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070B38F mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B393 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070B39C);  // 0070B397 call 0x004641E0
    c.esi = c.eax;  // 0070B39C mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070B39E lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070B3A2 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070B3A3 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070B3A7 push ecx
    c.ecx = c.esi;  // 0070B3A8 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B3AF);  // 0070B3AA call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070B3AF mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070B3B6 jnz 0x0070B3D3
        c.edx = c.esp + 0x18u;  // 0070B3B8 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070B3BC push edx
        c.eax = c.esp + 0x14u;  // 0070B3BD lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070B3C1 push eax
        c.ecx = c.esi;  // 0070B3C2 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B3C4 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B3C8 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B3D1);  // 0070B3CC call 0x004608A0
        c.eax = R32(c.eax);  // 0070B3D1 mov eax, [eax]
    }
    c.ecx = R32(0x8CC08Cu);  // 0070B3D3 mov ecx, [0x008CC08C]
    W32(c.eax + 0xCu, c.ecx);  // 0070B3D9 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070B3DC mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070B3E2 lea edx, [esp+0x18]
    c.ebx = 0xF1198F58u;  // 0070B3E6 mov ebx, 0xF1198F58
    Push(c, c.edx);  // 0070B3EB push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070B3EC add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070B3F2 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B3F6 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070B3FF);  // 0070B3FA call 0x004641E0
    c.esi = c.eax;  // 0070B3FF mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070B401 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070B405 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070B406 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070B40A push ecx
    c.ecx = c.esi;  // 0070B40B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B412);  // 0070B40D call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070B412 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070B419 jnz 0x0070B436
        c.edx = c.esp + 0x18u;  // 0070B41B lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070B41F push edx
        c.eax = c.esp + 0x14u;  // 0070B420 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070B424 push eax
        c.ecx = c.esi;  // 0070B425 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B427 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B42B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B434);  // 0070B42F call 0x004608A0
        c.eax = R32(c.eax);  // 0070B434 mov eax, [eax]
    }
    c.ecx = R32(0x8CC098u);  // 0070B436 mov ecx, [0x008CC098]
    W32(c.eax + 0xCu, c.ecx);  // 0070B43C mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070B43F mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070B445 lea edx, [esp+0x18]
    c.ebx = 0x67E53B3Du;  // 0070B449 mov ebx, 0x67E53B3D
    Push(c, c.edx);  // 0070B44E push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070B44F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070B455 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B459 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070B462);  // 0070B45D call 0x004641E0
    c.esi = c.eax;  // 0070B462 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070B464 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070B468 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070B469 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070B46D push ecx
    c.ecx = c.esi;  // 0070B46E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B475);  // 0070B470 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070B475 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070B47C jnz 0x0070B499
        c.edx = c.esp + 0x18u;  // 0070B47E lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070B482 push edx
        c.eax = c.esp + 0x14u;  // 0070B483 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070B487 push eax
        c.ecx = c.esi;  // 0070B488 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B48A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B48E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B497);  // 0070B492 call 0x004608A0
        c.eax = R32(c.eax);  // 0070B497 mov eax, [eax]
    }
    c.ecx = R32(0x8CC0A4u);  // 0070B499 mov ecx, [0x008CC0A4]
    W32(c.eax + 0xCu, c.ecx);  // 0070B49F mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070B4A2 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070B4A8 lea edx, [esp+0x18]
    c.ebx = 0x3B116454u;  // 0070B4AC mov ebx, 0x3B116454
    Push(c, c.edx);  // 0070B4B1 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070B4B2 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070B4B8 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B4BC mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070B4C5);  // 0070B4C0 call 0x004641E0
    c.esi = c.eax;  // 0070B4C5 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070B4C7 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070B4CB push eax
    c.ecx = c.esp + 0x1Cu;  // 0070B4CC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070B4D0 push ecx
    c.ecx = c.esi;  // 0070B4D1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B4D8);  // 0070B4D3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070B4D8 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070B4DF jnz 0x0070B4FC
        c.edx = c.esp + 0x18u;  // 0070B4E1 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070B4E5 push edx
        c.eax = c.esp + 0x14u;  // 0070B4E6 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070B4EA push eax
        c.ecx = c.esi;  // 0070B4EB mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B4ED mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B4F1 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B4FA);  // 0070B4F5 call 0x004608A0
        c.eax = R32(c.eax);  // 0070B4FA mov eax, [eax]
    }
    c.ecx = R32(0x8CC0B0u);  // 0070B4FC mov ecx, [0x008CC0B0]
    W32(c.eax + 0xCu, c.ecx);  // 0070B502 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070B505 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070B50B lea edx, [esp+0x18]
    c.ebx = 0xA9C00901u;  // 0070B50F mov ebx, 0xA9C00901
    Push(c, c.edx);  // 0070B514 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070B515 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070B51B mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B51F mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070B528);  // 0070B523 call 0x004641E0
    c.esi = c.eax;  // 0070B528 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070B52A lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070B52E push eax
    c.ecx = c.esp + 0x1Cu;  // 0070B52F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070B533 push ecx
    c.ecx = c.esi;  // 0070B534 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B53B);  // 0070B536 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070B53B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070B542 jnz 0x0070B55F
        c.edx = c.esp + 0x18u;  // 0070B544 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070B548 push edx
        c.eax = c.esp + 0x14u;  // 0070B549 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070B54D push eax
        c.ecx = c.esi;  // 0070B54E mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B550 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B554 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B55D);  // 0070B558 call 0x004608A0
        c.eax = R32(c.eax);  // 0070B55D mov eax, [eax]
    }
    c.ecx = R32(0x8CC0BCu);  // 0070B55F mov ecx, [0x008CC0BC]
    W32(c.eax + 0xCu, c.ecx);  // 0070B565 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070B568 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070B56E lea edx, [esp+0x18]
    c.ebx = 0xA9B0C699u;  // 0070B572 mov ebx, 0xA9B0C699
    Push(c, c.edx);  // 0070B577 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070B578 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070B57E mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B582 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070B58B);  // 0070B586 call 0x004641E0
    c.esi = c.eax;  // 0070B58B mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070B58D lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070B591 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070B592 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070B596 push ecx
    c.ecx = c.esi;  // 0070B597 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B59E);  // 0070B599 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070B59E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070B5A5 jnz 0x0070B5C2
        c.edx = c.esp + 0x18u;  // 0070B5A7 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070B5AB push edx
        c.eax = c.esp + 0x14u;  // 0070B5AC lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070B5B0 push eax
        c.ecx = c.esi;  // 0070B5B1 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B5B3 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B5B7 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B5C0);  // 0070B5BB call 0x004608A0
        c.eax = R32(c.eax);  // 0070B5C0 mov eax, [eax]
    }
    c.ecx = R32(0x8CC0C8u);  // 0070B5C2 mov ecx, [0x008CC0C8]
    W32(c.eax + 0xCu, c.ecx);  // 0070B5C8 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070B5CB mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070B5D1 lea edx, [esp+0x18]
    c.ebx = 0xC31A6BE8u;  // 0070B5D5 mov ebx, 0xC31A6BE8
    Push(c, c.edx);  // 0070B5DA push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070B5DB add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070B5E1 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B5E5 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070B5EE);  // 0070B5E9 call 0x004641E0
    c.esi = c.eax;  // 0070B5EE mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070B5F0 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070B5F4 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070B5F5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070B5F9 push ecx
    c.ecx = c.esi;  // 0070B5FA mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B601);  // 0070B5FC call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070B601 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070B608 jnz 0x0070B625
        c.edx = c.esp + 0x18u;  // 0070B60A lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070B60E push edx
        c.eax = c.esp + 0x14u;  // 0070B60F lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070B613 push eax
        c.ecx = c.esi;  // 0070B614 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B616 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B61A mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B623);  // 0070B61E call 0x004608A0
        c.eax = R32(c.eax);  // 0070B623 mov eax, [eax]
    }
    c.ecx = R32(0x8CC0D4u);  // 0070B625 mov ecx, [0x008CC0D4]
    W32(c.eax + 0xCu, c.ecx);  // 0070B62B mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070B62E mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070B634 lea edx, [esp+0x18]
    c.ebx = 0x634D660Cu;  // 0070B638 mov ebx, 0x634D660C
    Push(c, c.edx);  // 0070B63D push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070B63E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070B644 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B648 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070B651);  // 0070B64C call 0x004641E0
    c.esi = c.eax;  // 0070B651 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070B653 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070B657 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070B658 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070B65C push ecx
    c.ecx = c.esi;  // 0070B65D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B664);  // 0070B65F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070B664 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070B66B jnz 0x0070B688
        c.edx = c.esp + 0x18u;  // 0070B66D lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070B671 push edx
        c.eax = c.esp + 0x14u;  // 0070B672 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070B676 push eax
        c.ecx = c.esi;  // 0070B677 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B679 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B67D mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B686);  // 0070B681 call 0x004608A0
        c.eax = R32(c.eax);  // 0070B686 mov eax, [eax]
    }
    c.ecx = R32(0x8CC0E0u);  // 0070B688 mov ecx, [0x008CC0E0]
    W32(c.eax + 0xCu, c.ecx);  // 0070B68E mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070B691 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070B697 lea edx, [esp+0x18]
    c.ebx = 0xA9B0C687u;  // 0070B69B mov ebx, 0xA9B0C687
    Push(c, c.edx);  // 0070B6A0 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070B6A1 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070B6A7 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B6AB mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070B6B4);  // 0070B6AF call 0x004641E0
    c.esi = c.eax;  // 0070B6B4 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070B6B6 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070B6BA push eax
    c.ecx = c.esp + 0x1Cu;  // 0070B6BB lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070B6BF push ecx
    c.ecx = c.esi;  // 0070B6C0 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B6C7);  // 0070B6C2 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070B6C7 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070B6CE jnz 0x0070B6EB
        c.edx = c.esp + 0x18u;  // 0070B6D0 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070B6D4 push edx
        c.eax = c.esp + 0x14u;  // 0070B6D5 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070B6D9 push eax
        c.ecx = c.esi;  // 0070B6DA mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B6DC mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B6E0 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B6E9);  // 0070B6E4 call 0x004608A0
        c.eax = R32(c.eax);  // 0070B6E9 mov eax, [eax]
    }
    c.ecx = R32(0x8CC0ECu);  // 0070B6EB mov ecx, [0x008CC0EC]
    W32(c.eax + 0xCu, c.ecx);  // 0070B6F1 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070B6F4 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070B6FA lea edx, [esp+0x18]
    c.ebx = 0xC31A13E8u;  // 0070B6FE mov ebx, 0xC31A13E8
    Push(c, c.edx);  // 0070B703 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070B704 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070B70A mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B70E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070B717);  // 0070B712 call 0x004641E0
    c.esi = c.eax;  // 0070B717 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070B719 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070B71D push eax
    c.ecx = c.esp + 0x1Cu;  // 0070B71E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070B722 push ecx
    c.ecx = c.esi;  // 0070B723 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B72A);  // 0070B725 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070B72A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070B731 jnz 0x0070B74E
        c.edx = c.esp + 0x18u;  // 0070B733 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070B737 push edx
        c.eax = c.esp + 0x14u;  // 0070B738 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070B73C push eax
        c.ecx = c.esi;  // 0070B73D mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B73F mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B743 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B74C);  // 0070B747 call 0x004608A0
        c.eax = R32(c.eax);  // 0070B74C mov eax, [eax]
    }
    c.ecx = R32(0x8CC0F8u);  // 0070B74E mov ecx, [0x008CC0F8]
    W32(c.eax + 0xCu, c.ecx);  // 0070B754 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070B757 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070B75D lea edx, [esp+0x18]
    c.ebx = 0x6342660Cu;  // 0070B761 mov ebx, 0x6342660C
    Push(c, c.edx);  // 0070B766 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070B767 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070B76D mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B771 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070B77A);  // 0070B775 call 0x004641E0
    c.esi = c.eax;  // 0070B77A mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070B77C lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070B780 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070B781 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070B785 push ecx
    c.ecx = c.esi;  // 0070B786 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B78D);  // 0070B788 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070B78D mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070B794 jnz 0x0070B7B1
        c.edx = c.esp + 0x18u;  // 0070B796 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070B79A push edx
        c.eax = c.esp + 0x14u;  // 0070B79B lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070B79F push eax
        c.ecx = c.esi;  // 0070B7A0 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B7A2 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B7A6 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B7AF);  // 0070B7AA call 0x004608A0
        c.eax = R32(c.eax);  // 0070B7AF mov eax, [eax]
    }
    c.ecx = R32(0x8CC104u);  // 0070B7B1 mov ecx, [0x008CC104]
    W32(c.eax + 0xCu, c.ecx);  // 0070B7B7 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070B7BA mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070B7C0 lea edx, [esp+0x18]
    c.ebx = 0x37F34A02u;  // 0070B7C4 mov ebx, 0x37F34A02
    Push(c, c.edx);  // 0070B7C9 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070B7CA add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070B7D0 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B7D4 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070B7DD);  // 0070B7D8 call 0x004641E0
    c.esi = c.eax;  // 0070B7DD mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070B7DF lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070B7E3 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070B7E4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070B7E8 push ecx
    c.ecx = c.esi;  // 0070B7E9 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B7F0);  // 0070B7EB call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070B7F0 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070B7F7 jnz 0x0070B814
        c.edx = c.esp + 0x18u;  // 0070B7F9 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070B7FD push edx
        c.eax = c.esp + 0x14u;  // 0070B7FE lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070B802 push eax
        c.ecx = c.esi;  // 0070B803 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B805 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B809 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B812);  // 0070B80D call 0x004608A0
        c.eax = R32(c.eax);  // 0070B812 mov eax, [eax]
    }
    c.ecx = R32(0x8CC11Cu);  // 0070B814 mov ecx, [0x008CC11C]
    W32(c.eax + 0xCu, c.ecx);  // 0070B81A mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070B81D mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070B823 lea edx, [esp+0x18]
    c.ebx = 0xAA0EB349u;  // 0070B827 mov ebx, 0xAA0EB349
    Push(c, c.edx);  // 0070B82C push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070B82D add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070B833 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B837 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070B840);  // 0070B83B call 0x004641E0
    c.esi = c.eax;  // 0070B840 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070B842 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070B846 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070B847 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070B84B push ecx
    c.ecx = c.esi;  // 0070B84C mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B853);  // 0070B84E call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070B853 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070B85A jnz 0x0070B877
        c.edx = c.esp + 0x18u;  // 0070B85C lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070B860 push edx
        c.eax = c.esp + 0x14u;  // 0070B861 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070B865 push eax
        c.ecx = c.esi;  // 0070B866 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B868 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B86C mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B875);  // 0070B870 call 0x004608A0
        c.eax = R32(c.eax);  // 0070B875 mov eax, [eax]
    }
    c.ecx = R32(0x8CC110u);  // 0070B877 mov ecx, [0x008CC110]
    W32(c.eax + 0xCu, c.ecx);  // 0070B87D mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070B880 mov ecx, [0x00921FDC]
    Push(c, 0x81C58Cu);  // 0070B886 push 0x81C58C
    c.edx = c.esp + 0x1Cu;  // 0070B88B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070B88F push edx
    c.eax = c.esp + 0x18u;  // 0070B890 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070B894 push eax
    c.ecx = c.ecx + 0x124u;  // 0070B895 add ecx, 0x124
    W32(c.esp + 0x24u, c.ebx);  // 0070B89B mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B89F mov [esp+0x1C], edi
    CallAt(c, 0x00464110, 0x0070B8A8);  // 0070B8A3 call 0x00464110
    c.ecx = c.eax;  // 0070B8A8 mov ecx, eax
    CallAt(c, 0x00461120, 0x0070B8AF);  // 0070B8AA call 0x00461120
    c.ecx = c.eax;  // 0070B8AF mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070B8B6);  // 0070B8B1 call 0x0011DD20
    c.edi = Pop(c);  // 0070B8B6 pop edi
    c.esi = Pop(c);  // 0070B8B7 pop esi
    c.ebp = Pop(c);  // 0070B8B8 pop ebp
    c.ebx = Pop(c);  // 0070B8B9 pop ebx
    c.esp = c.ebp;  // 0070B8BA mov esp, ebp
    c.ebp = Pop(c);  // 0070B8BC pop ebp
    return Ret(c);  // 0070B8BD ret
}

// BroLvl_mons1_InitDriverSorryTable (0070B8C0): fills the level object's hash maps (hash to value), mons1_driver_sorry; the texts mons1_driver_sorry; calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_464110, StringMap_Index_PROLOGUE_461120, ScriptString_SetText
void BroLvl_mons1_InitDriverSorryTable(X86Context& c) {
    Push(c, c.ebp);  // 0070B8C0 push ebp
    c.ebp = c.esp;  // 0070B8C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0070B8C3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 0070B8C6 sub esp, 0x10
    c.ecx = R32(0x921FDCu);  // 0070B8C9 mov ecx, [0x00921FDC]
    Push(c, c.ebx);  // 0070B8CF push ebx
    Push(c, c.ebp);  // 0070B8D0 push ebp
    Push(c, c.esi);  // 0070B8D1 push esi
    Push(c, c.edi);  // 0070B8D2 push edi
    c.eax = c.esp + 0x10u;  // 0070B8D3 lea eax, [esp+0x10]
    c.ebx = 0x7D37213Cu;  // 0070B8D7 mov ebx, 0x7D37213C
    c.edi = 0xF15368Du;  // 0070B8DC mov edi, 0xF15368D
    Push(c, c.eax);  // 0070B8E1 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070B8E2 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 0070B8E8 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 0070B8EC mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x0070B8F5);  // 0070B8F0 call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 0070B8F5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0070B8F9 push ecx
    c.esi = c.eax;  // 0070B8FA mov esi, eax
    c.edx = c.esp + 0x14u;  // 0070B8FC lea edx, [esp+0x14]
    Push(c, c.edx);  // 0070B900 push edx
    c.ecx = c.esi;  // 0070B901 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B908);  // 0070B903 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0070B908 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 0070B90C mov ecx, [esi+0x08]
    c.ebp = 0u;  // 0070B90F xor ebp, ebp
    if (c.eax == c.ecx) {  // 0070B913 jnz 0x0070B930
        c.eax = c.esp + 0x18u;  // 0070B915 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070B919 push eax
        c.ecx = c.esp + 0x14u;  // 0070B91A lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070B91E push ecx
        c.ecx = c.esi;  // 0070B91F mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B921 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B925 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B92E);  // 0070B929 call 0x004608A0
        c.eax = R32(c.eax);  // 0070B92E mov eax, [eax]
    }
    c.edx = R32(0x8CBAB0u);  // 0070B930 mov edx, [0x008CBAB0]
    W32(c.eax + 0xCu, c.edx);  // 0070B936 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070B939 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070B93F lea eax, [esp+0x18]
    c.ebx = 0xDC84FCBAu;  // 0070B943 mov ebx, 0xDC84FCBA
    Push(c, c.eax);  // 0070B948 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070B949 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070B94F mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B953 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070B95C);  // 0070B957 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070B95C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070B960 push ecx
    c.esi = c.eax;  // 0070B961 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070B963 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070B967 push edx
    c.ecx = c.esi;  // 0070B968 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B96F);  // 0070B96A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070B96F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070B976 jnz 0x0070B993
        c.eax = c.esp + 0x18u;  // 0070B978 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070B97C push eax
        c.ecx = c.esp + 0x14u;  // 0070B97D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070B981 push ecx
        c.ecx = c.esi;  // 0070B982 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B984 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B988 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B991);  // 0070B98C call 0x004608A0
        c.eax = R32(c.eax);  // 0070B991 mov eax, [eax]
    }
    c.edx = R32(0x8CBABCu);  // 0070B993 mov edx, [0x008CBABC]
    W32(c.eax + 0xCu, c.edx);  // 0070B999 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070B99C mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070B9A2 lea eax, [esp+0x18]
    c.ebx = 0x909F8C4Fu;  // 0070B9A6 mov ebx, 0x909F8C4F
    Push(c, c.eax);  // 0070B9AB push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070B9AC add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070B9B2 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070B9B6 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070B9BF);  // 0070B9BA call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070B9BF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070B9C3 push ecx
    c.esi = c.eax;  // 0070B9C4 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070B9C6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070B9CA push edx
    c.ecx = c.esi;  // 0070B9CB mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070B9D2);  // 0070B9CD call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070B9D2 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070B9D9 jnz 0x0070B9F6
        c.eax = c.esp + 0x18u;  // 0070B9DB lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070B9DF push eax
        c.ecx = c.esp + 0x14u;  // 0070B9E0 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070B9E4 push ecx
        c.ecx = c.esi;  // 0070B9E5 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070B9E7 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070B9EB mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070B9F4);  // 0070B9EF call 0x004608A0
        c.eax = R32(c.eax);  // 0070B9F4 mov eax, [eax]
    }
    c.edx = R32(0x8CBAC8u);  // 0070B9F6 mov edx, [0x008CBAC8]
    W32(c.eax + 0xCu, c.edx);  // 0070B9FC mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070B9FF mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070BA05 lea eax, [esp+0x18]
    c.ebx = 0x7D372122u;  // 0070BA09 mov ebx, 0x7D372122
    Push(c, c.eax);  // 0070BA0E push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070BA0F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070BA15 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070BA19 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070BA22);  // 0070BA1D call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070BA22 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070BA26 push ecx
    c.esi = c.eax;  // 0070BA27 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070BA29 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070BA2D push edx
    c.ecx = c.esi;  // 0070BA2E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070BA35);  // 0070BA30 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070BA35 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070BA3C jnz 0x0070BA59
        c.eax = c.esp + 0x18u;  // 0070BA3E lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070BA42 push eax
        c.ecx = c.esp + 0x14u;  // 0070BA43 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070BA47 push ecx
        c.ecx = c.esi;  // 0070BA48 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070BA4A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070BA4E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070BA57);  // 0070BA52 call 0x004608A0
        c.eax = R32(c.eax);  // 0070BA57 mov eax, [eax]
    }
    c.edx = R32(0x8CBAB0u);  // 0070BA59 mov edx, [0x008CBAB0]
    W32(c.eax + 0xCu, c.edx);  // 0070BA5F mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070BA62 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070BA68 lea eax, [esp+0x18]
    c.ebx = 0xDC8484BAu;  // 0070BA6C mov ebx, 0xDC8484BA
    Push(c, c.eax);  // 0070BA71 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070BA72 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070BA78 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070BA7C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070BA85);  // 0070BA80 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070BA85 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070BA89 push ecx
    c.esi = c.eax;  // 0070BA8A mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070BA8C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070BA90 push edx
    c.ecx = c.esi;  // 0070BA91 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070BA98);  // 0070BA93 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070BA98 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070BA9F jnz 0x0070BABC
        c.eax = c.esp + 0x18u;  // 0070BAA1 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070BAA5 push eax
        c.ecx = c.esp + 0x14u;  // 0070BAA6 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070BAAA push ecx
        c.ecx = c.esi;  // 0070BAAB mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070BAAD mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070BAB1 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070BABA);  // 0070BAB5 call 0x004608A0
        c.eax = R32(c.eax);  // 0070BABA mov eax, [eax]
    }
    c.edx = R32(0x8CBAD4u);  // 0070BABC mov edx, [0x008CBAD4]
    W32(c.eax + 0xCu, c.edx);  // 0070BAC2 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070BAC5 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070BACB lea eax, [esp+0x18]
    c.ebx = 0x90908C4Fu;  // 0070BACF mov ebx, 0x90908C4F
    Push(c, c.eax);  // 0070BAD4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070BAD5 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070BADB mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070BADF mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070BAE8);  // 0070BAE3 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070BAE8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070BAEC push ecx
    c.esi = c.eax;  // 0070BAED mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070BAEF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070BAF3 push edx
    c.ecx = c.esi;  // 0070BAF4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070BAFB);  // 0070BAF6 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070BAFB mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070BB02 jnz 0x0070BB1F
        c.eax = c.esp + 0x18u;  // 0070BB04 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070BB08 push eax
        c.ecx = c.esp + 0x14u;  // 0070BB09 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070BB0D push ecx
        c.ecx = c.esi;  // 0070BB0E mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070BB10 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070BB14 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070BB1D);  // 0070BB18 call 0x004608A0
        c.eax = R32(c.eax);  // 0070BB1D mov eax, [eax]
    }
    c.edx = R32(0x8CBAE0u);  // 0070BB1F mov edx, [0x008CBAE0]
    W32(c.eax + 0xCu, c.edx);  // 0070BB25 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070BB28 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070BB2E lea eax, [esp+0x18]
    c.ebx = 0x671D0A9Bu;  // 0070BB32 mov ebx, 0x671D0A9B
    Push(c, c.eax);  // 0070BB37 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070BB38 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070BB3E mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070BB42 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070BB4B);  // 0070BB46 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070BB4B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070BB4F push ecx
    c.esi = c.eax;  // 0070BB50 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070BB52 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070BB56 push edx
    c.ecx = c.esi;  // 0070BB57 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070BB5E);  // 0070BB59 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070BB5E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070BB65 jnz 0x0070BB82
        c.eax = c.esp + 0x18u;  // 0070BB67 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070BB6B push eax
        c.ecx = c.esp + 0x14u;  // 0070BB6C lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070BB70 push ecx
        c.ecx = c.esi;  // 0070BB71 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070BB73 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070BB77 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070BB80);  // 0070BB7B call 0x004608A0
        c.eax = R32(c.eax);  // 0070BB80 mov eax, [eax]
    }
    c.edx = R32(0x8CBA68u);  // 0070BB82 mov edx, [0x008CBA68]
    W32(c.eax + 0xCu, c.edx);  // 0070BB88 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070BB8B mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070BB91 lea eax, [esp+0x18]
    c.ebx = 0x671D0A98u;  // 0070BB95 mov ebx, 0x671D0A98
    Push(c, c.eax);  // 0070BB9A push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070BB9B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070BBA1 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070BBA5 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070BBAE);  // 0070BBA9 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070BBAE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070BBB2 push ecx
    c.esi = c.eax;  // 0070BBB3 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070BBB5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070BBB9 push edx
    c.ecx = c.esi;  // 0070BBBA mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070BBC1);  // 0070BBBC call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070BBC1 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070BBC8 jnz 0x0070BBE5
        c.eax = c.esp + 0x18u;  // 0070BBCA lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070BBCE push eax
        c.ecx = c.esp + 0x14u;  // 0070BBCF lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070BBD3 push ecx
        c.ecx = c.esi;  // 0070BBD4 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070BBD6 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070BBDA mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070BBE3);  // 0070BBDE call 0x004608A0
        c.eax = R32(c.eax);  // 0070BBE3 mov eax, [eax]
    }
    c.edx = R32(0x8CBA74u);  // 0070BBE5 mov edx, [0x008CBA74]
    W32(c.eax + 0xCu, c.edx);  // 0070BBEB mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070BBEE mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070BBF4 lea eax, [esp+0x18]
    c.ebx = 0x671D0A99u;  // 0070BBF8 mov ebx, 0x671D0A99
    Push(c, c.eax);  // 0070BBFD push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070BBFE add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070BC04 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070BC08 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070BC11);  // 0070BC0C call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070BC11 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070BC15 push ecx
    c.esi = c.eax;  // 0070BC16 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070BC18 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070BC1C push edx
    c.ecx = c.esi;  // 0070BC1D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070BC24);  // 0070BC1F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070BC24 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070BC2B jnz 0x0070BC48
        c.eax = c.esp + 0x18u;  // 0070BC2D lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070BC31 push eax
        c.ecx = c.esp + 0x14u;  // 0070BC32 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070BC36 push ecx
        c.ecx = c.esi;  // 0070BC37 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070BC39 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070BC3D mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070BC46);  // 0070BC41 call 0x004608A0
        c.eax = R32(c.eax);  // 0070BC46 mov eax, [eax]
    }
    c.edx = R32(0x8CBA80u);  // 0070BC48 mov edx, [0x008CBA80]
    W32(c.eax + 0xCu, c.edx);  // 0070BC4E mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070BC51 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070BC57 lea eax, [esp+0x18]
    c.ebx = 0x8BACB341u;  // 0070BC5B mov ebx, 0x8BACB341
    Push(c, c.eax);  // 0070BC60 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070BC61 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070BC67 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070BC6B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070BC74);  // 0070BC6F call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070BC74 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070BC78 push ecx
    c.esi = c.eax;  // 0070BC79 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070BC7B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070BC7F push edx
    c.ecx = c.esi;  // 0070BC80 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070BC87);  // 0070BC82 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070BC87 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070BC8E jnz 0x0070BCAB
        c.eax = c.esp + 0x18u;  // 0070BC90 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070BC94 push eax
        c.ecx = c.esp + 0x14u;  // 0070BC95 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070BC99 push ecx
        c.ecx = c.esi;  // 0070BC9A mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070BC9C mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070BCA0 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070BCA9);  // 0070BCA4 call 0x004608A0
        c.eax = R32(c.eax);  // 0070BCA9 mov eax, [eax]
    }
    c.edx = R32(0x8CBA44u);  // 0070BCAB mov edx, [0x008CBA44]
    W32(c.eax + 0xCu, c.edx);  // 0070BCB1 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070BCB4 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070BCBA lea eax, [esp+0x18]
    c.ebx = 0x83E2EB2Fu;  // 0070BCBE mov ebx, 0x83E2EB2F
    Push(c, c.eax);  // 0070BCC3 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070BCC4 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070BCCA mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070BCCE mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070BCD7);  // 0070BCD2 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070BCD7 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070BCDB push ecx
    c.esi = c.eax;  // 0070BCDC mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070BCDE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070BCE2 push edx
    c.ecx = c.esi;  // 0070BCE3 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070BCEA);  // 0070BCE5 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070BCEA mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070BCF1 jnz 0x0070BD0E
        c.eax = c.esp + 0x18u;  // 0070BCF3 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070BCF7 push eax
        c.ecx = c.esp + 0x14u;  // 0070BCF8 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070BCFC push ecx
        c.ecx = c.esi;  // 0070BCFD mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070BCFF mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070BD03 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070BD0C);  // 0070BD07 call 0x004608A0
        c.eax = R32(c.eax);  // 0070BD0C mov eax, [eax]
    }
    c.edx = R32(0x8CBA38u);  // 0070BD0E mov edx, [0x008CBA38]
    W32(c.eax + 0xCu, c.edx);  // 0070BD14 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070BD17 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070BD1D lea eax, [esp+0x18]
    c.ebx = 0x75967325u;  // 0070BD21 mov ebx, 0x75967325
    Push(c, c.eax);  // 0070BD26 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070BD27 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070BD2D mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070BD31 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070BD3A);  // 0070BD35 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070BD3A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070BD3E push ecx
    c.esi = c.eax;  // 0070BD3F mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070BD41 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070BD45 push edx
    c.ecx = c.esi;  // 0070BD46 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070BD4D);  // 0070BD48 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070BD4D mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070BD54 jnz 0x0070BD71
        c.eax = c.esp + 0x18u;  // 0070BD56 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070BD5A push eax
        c.ecx = c.esp + 0x14u;  // 0070BD5B lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070BD5F push ecx
        c.ecx = c.esi;  // 0070BD60 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070BD62 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070BD66 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070BD6F);  // 0070BD6A call 0x004608A0
        c.eax = R32(c.eax);  // 0070BD6F mov eax, [eax]
    }
    c.edx = R32(0x8CBA50u);  // 0070BD71 mov edx, [0x008CBA50]
    W32(c.eax + 0xCu, c.edx);  // 0070BD77 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070BD7A mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070BD80 lea eax, [esp+0x18]
    c.ebx = 0x7D47EEA4u;  // 0070BD84 mov ebx, 0x7D47EEA4
    Push(c, c.eax);  // 0070BD89 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070BD8A add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070BD90 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070BD94 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070BD9D);  // 0070BD98 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070BD9D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070BDA1 push ecx
    c.esi = c.eax;  // 0070BDA2 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070BDA4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070BDA8 push edx
    c.ecx = c.esi;  // 0070BDA9 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070BDB0);  // 0070BDAB call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070BDB0 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070BDB7 jnz 0x0070BDD4
        c.eax = c.esp + 0x18u;  // 0070BDB9 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070BDBD push eax
        c.ecx = c.esp + 0x14u;  // 0070BDBE lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070BDC2 push ecx
        c.ecx = c.esi;  // 0070BDC3 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070BDC5 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070BDC9 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070BDD2);  // 0070BDCD call 0x004608A0
        c.eax = R32(c.eax);  // 0070BDD2 mov eax, [eax]
    }
    c.edx = R32(0x8CBA98u);  // 0070BDD4 mov edx, [0x008CBA98]
    W32(c.eax + 0xCu, c.edx);  // 0070BDDA mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070BDDD mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070BDE3 lea eax, [esp+0x18]
    c.ebx = 0x83EA3EB4u;  // 0070BDE7 mov ebx, 0x83EA3EB4
    Push(c, c.eax);  // 0070BDEC push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070BDED add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070BDF3 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070BDF7 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070BE00);  // 0070BDFB call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070BE00 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070BE04 push ecx
    c.esi = c.eax;  // 0070BE05 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070BE07 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070BE0B push edx
    c.ecx = c.esi;  // 0070BE0C mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070BE13);  // 0070BE0E call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070BE13 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070BE1A jnz 0x0070BE37
        c.eax = c.esp + 0x18u;  // 0070BE1C lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070BE20 push eax
        c.ecx = c.esp + 0x14u;  // 0070BE21 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070BE25 push ecx
        c.ecx = c.esi;  // 0070BE26 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070BE28 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070BE2C mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070BE35);  // 0070BE30 call 0x004608A0
        c.eax = R32(c.eax);  // 0070BE35 mov eax, [eax]
    }
    c.edx = R32(0x8CBAA4u);  // 0070BE37 mov edx, [0x008CBAA4]
    W32(c.eax + 0xCu, c.edx);  // 0070BE3D mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070BE40 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070BE46 lea eax, [esp+0x18]
    c.ebx = 0x2F3544BFu;  // 0070BE4A mov ebx, 0x2F3544BF
    Push(c, c.eax);  // 0070BE4F push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070BE50 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070BE56 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070BE5A mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070BE63);  // 0070BE5E call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070BE63 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070BE67 push ecx
    c.esi = c.eax;  // 0070BE68 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070BE6A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070BE6E push edx
    c.ecx = c.esi;  // 0070BE6F mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070BE76);  // 0070BE71 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070BE76 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070BE7D jnz 0x0070BE9A
        c.eax = c.esp + 0x18u;  // 0070BE7F lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070BE83 push eax
        c.ecx = c.esp + 0x14u;  // 0070BE84 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070BE88 push ecx
        c.ecx = c.esi;  // 0070BE89 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070BE8B mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070BE8F mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070BE98);  // 0070BE93 call 0x004608A0
        c.eax = R32(c.eax);  // 0070BE98 mov eax, [eax]
    }
    c.edx = R32(0x8CBA5Cu);  // 0070BE9A mov edx, [0x008CBA5C]
    W32(c.eax + 0xCu, c.edx);  // 0070BEA0 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070BEA3 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070BEA9 lea eax, [esp+0x18]
    c.ebx = 0xBFD0402Cu;  // 0070BEAD mov ebx, 0xBFD0402C
    Push(c, c.eax);  // 0070BEB2 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070BEB3 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070BEB9 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070BEBD mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070BEC6);  // 0070BEC1 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070BEC6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070BECA push ecx
    c.esi = c.eax;  // 0070BECB mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070BECD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070BED1 push edx
    c.ecx = c.esi;  // 0070BED2 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070BED9);  // 0070BED4 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070BED9 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070BEE0 jnz 0x0070BEFD
        c.eax = c.esp + 0x18u;  // 0070BEE2 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070BEE6 push eax
        c.ecx = c.esp + 0x14u;  // 0070BEE7 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070BEEB push ecx
        c.ecx = c.esi;  // 0070BEEC mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070BEEE mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070BEF2 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070BEFB);  // 0070BEF6 call 0x004608A0
        c.eax = R32(c.eax);  // 0070BEFB mov eax, [eax]
    }
    c.edx = R32(0x8CBA8Cu);  // 0070BEFD mov edx, [0x008CBA8C]
    W32(c.eax + 0xCu, c.edx);  // 0070BF03 mov [eax+0x0C], edx
    Push(c, 0x81C5A0u);  // 0070BF06 push 0x81C5A0
    c.eax = c.esp + 0x1Cu;  // 0070BF0B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0070BF0F push eax
    c.ecx = c.esp + 0x18u;  // 0070BF10 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0070BF14 push ecx
    c.ecx = R32(0x921FDCu);  // 0070BF15 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x124u;  // 0070BF1B add ecx, 0x124
    W32(c.esp + 0x24u, 0xF70F7FAAu);  // 0070BF21 mov dword ptr [esp+0x24], 0xF70F7FAA
    W32(c.esp + 0x1Cu, c.edi);  // 0070BF29 mov [esp+0x1C], edi
    CallAt(c, 0x00464110, 0x0070BF32);  // 0070BF2D call 0x00464110
    c.ecx = c.eax;  // 0070BF32 mov ecx, eax
    CallAt(c, 0x00461120, 0x0070BF39);  // 0070BF34 call 0x00461120
    c.ecx = c.eax;  // 0070BF39 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070BF40);  // 0070BF3B call 0x0011DD20
    c.edi = Pop(c);  // 0070BF40 pop edi
    c.esi = Pop(c);  // 0070BF41 pop esi
    c.ebp = Pop(c);  // 0070BF42 pop ebp
    c.ebx = Pop(c);  // 0070BF43 pop ebx
    c.esp = c.ebp;  // 0070BF44 mov esp, ebp
    c.ebp = Pop(c);  // 0070BF46 pop ebp
    return Ret(c);  // 0070BF47 ret
}

// BroLvl_mons1_InitLevelHashTable (0070BF50): fills the level object's hash map (hash to value); calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE
void BroLvl_mons1_InitLevelHashTable(X86Context& c) {
    Push(c, c.ebp);  // 0070BF50 push ebp
    c.ebp = c.esp;  // 0070BF51 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0070BF53 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 0070BF56 sub esp, 0x10
    c.ecx = R32(0x921FDCu);  // 0070BF59 mov ecx, [0x00921FDC]
    Push(c, c.ebx);  // 0070BF5F push ebx
    Push(c, c.ebp);  // 0070BF60 push ebp
    Push(c, c.esi);  // 0070BF61 push esi
    Push(c, c.edi);  // 0070BF62 push edi
    c.eax = c.esp + 0x10u;  // 0070BF63 lea eax, [esp+0x10]
    c.ebx = 0xAD46D412u;  // 0070BF67 mov ebx, 0xAD46D412
    c.edi = 0x114903C6u;  // 0070BF6C mov edi, 0x114903C6
    Push(c, c.eax);  // 0070BF71 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070BF72 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 0070BF78 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 0070BF7C mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x0070BF85);  // 0070BF80 call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 0070BF85 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0070BF89 push ecx
    c.esi = c.eax;  // 0070BF8A mov esi, eax
    c.edx = c.esp + 0x14u;  // 0070BF8C lea edx, [esp+0x14]
    Push(c, c.edx);  // 0070BF90 push edx
    c.ecx = c.esi;  // 0070BF91 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070BF98);  // 0070BF93 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0070BF98 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 0070BF9C mov ecx, [esi+0x08]
    c.ebp = 0u;  // 0070BF9F xor ebp, ebp
    if (c.eax == c.ecx) {  // 0070BFA3 jnz 0x0070BFC0
        c.eax = c.esp + 0x18u;  // 0070BFA5 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070BFA9 push eax
        c.ecx = c.esp + 0x14u;  // 0070BFAA lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070BFAE push ecx
        c.ecx = c.esi;  // 0070BFAF mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070BFB1 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070BFB5 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070BFBE);  // 0070BFB9 call 0x004608A0
        c.eax = R32(c.eax);  // 0070BFBE mov eax, [eax]
    }
    c.edx = R32(0x8CBC0Cu);  // 0070BFC0 mov edx, [0x008CBC0C]
    W32(c.eax + 0xCu, c.edx);  // 0070BFC6 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070BFC9 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070BFCF lea eax, [esp+0x18]
    c.ebx = 0x1B5047FBu;  // 0070BFD3 mov ebx, 0x1B5047FB
    Push(c, c.eax);  // 0070BFD8 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070BFD9 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070BFDF mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070BFE3 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070BFEC);  // 0070BFE7 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070BFEC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070BFF0 push ecx
    c.esi = c.eax;  // 0070BFF1 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070BFF3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070BFF7 push edx
    c.ecx = c.esi;  // 0070BFF8 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070BFFF);  // 0070BFFA call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070BFFF mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C006 jnz 0x0070C023
        c.eax = c.esp + 0x18u;  // 0070C008 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C00C push eax
        c.ecx = c.esp + 0x14u;  // 0070C00D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C011 push ecx
        c.ecx = c.esi;  // 0070C012 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C014 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C018 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C021);  // 0070C01C call 0x004608A0
        c.eax = R32(c.eax);  // 0070C021 mov eax, [eax]
    }
    c.edx = R32(0x8CBC18u);  // 0070C023 mov edx, [0x008CBC18]
    W32(c.eax + 0xCu, c.edx);  // 0070C029 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070C02C mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070C032 lea eax, [esp+0x18]
    c.ebx = 0x6A08E477u;  // 0070C036 mov ebx, 0x6A08E477
    Push(c, c.eax);  // 0070C03B push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C03C add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070C042 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070C046 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070C04F);  // 0070C04A call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070C04F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070C053 push ecx
    c.esi = c.eax;  // 0070C054 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070C056 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070C05A push edx
    c.ecx = c.esi;  // 0070C05B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C062);  // 0070C05D call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070C062 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C069 jnz 0x0070C086
        c.eax = c.esp + 0x18u;  // 0070C06B lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C06F push eax
        c.ecx = c.esp + 0x14u;  // 0070C070 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C074 push ecx
        c.ecx = c.esi;  // 0070C075 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C077 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C07B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C084);  // 0070C07F call 0x004608A0
        c.eax = R32(c.eax);  // 0070C084 mov eax, [eax]
    }
    c.edx = R32(0x8CBC24u);  // 0070C086 mov edx, [0x008CBC24]
    W32(c.eax + 0xCu, c.edx);  // 0070C08C mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070C08F mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070C095 lea eax, [esp+0x18]
    c.ebx = 0x30ABD3EDu;  // 0070C099 mov ebx, 0x30ABD3ED
    Push(c, c.eax);  // 0070C09E push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C09F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070C0A5 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070C0A9 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070C0B2);  // 0070C0AD call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070C0B2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070C0B6 push ecx
    c.esi = c.eax;  // 0070C0B7 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070C0B9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070C0BD push edx
    c.ecx = c.esi;  // 0070C0BE mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C0C5);  // 0070C0C0 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070C0C5 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C0CC jnz 0x0070C0E9
        c.eax = c.esp + 0x18u;  // 0070C0CE lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C0D2 push eax
        c.ecx = c.esp + 0x14u;  // 0070C0D3 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C0D7 push ecx
        c.ecx = c.esi;  // 0070C0D8 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C0DA mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C0DE mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C0E7);  // 0070C0E2 call 0x004608A0
        c.eax = R32(c.eax);  // 0070C0E7 mov eax, [eax]
    }
    c.edx = R32(0x8CBC30u);  // 0070C0E9 mov edx, [0x008CBC30]
    W32(c.eax + 0xCu, c.edx);  // 0070C0EF mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070C0F2 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070C0F8 lea eax, [esp+0x18]
    c.ebx = 0x94CFE0D8u;  // 0070C0FC mov ebx, 0x94CFE0D8
    Push(c, c.eax);  // 0070C101 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C102 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070C108 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070C10C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070C115);  // 0070C110 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070C115 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070C119 push ecx
    c.esi = c.eax;  // 0070C11A mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070C11C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070C120 push edx
    c.ecx = c.esi;  // 0070C121 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C128);  // 0070C123 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070C128 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C12F jnz 0x0070C14C
        c.eax = c.esp + 0x18u;  // 0070C131 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C135 push eax
        c.ecx = c.esp + 0x14u;  // 0070C136 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C13A push ecx
        c.ecx = c.esi;  // 0070C13B mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C13D mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C141 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C14A);  // 0070C145 call 0x004608A0
        c.eax = R32(c.eax);  // 0070C14A mov eax, [eax]
    }
    c.edx = R32(0x8CBC3Cu);  // 0070C14C mov edx, [0x008CBC3C]
    W32(c.eax + 0xCu, c.edx);  // 0070C152 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070C155 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070C15B lea eax, [esp+0x18]
    c.ebx = 0x94CFE0DBu;  // 0070C15F mov ebx, 0x94CFE0DB
    Push(c, c.eax);  // 0070C164 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C165 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070C16B mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070C16F mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070C178);  // 0070C173 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070C178 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070C17C push ecx
    c.esi = c.eax;  // 0070C17D mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070C17F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070C183 push edx
    c.ecx = c.esi;  // 0070C184 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C18B);  // 0070C186 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070C18B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C192 jnz 0x0070C1AF
        c.eax = c.esp + 0x18u;  // 0070C194 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C198 push eax
        c.ecx = c.esp + 0x14u;  // 0070C199 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C19D push ecx
        c.ecx = c.esi;  // 0070C19E mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C1A0 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C1A4 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C1AD);  // 0070C1A8 call 0x004608A0
        c.eax = R32(c.eax);  // 0070C1AD mov eax, [eax]
    }
    c.edx = R32(0x8CBC48u);  // 0070C1AF mov edx, [0x008CBC48]
    W32(c.eax + 0xCu, c.edx);  // 0070C1B5 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070C1B8 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070C1BE lea eax, [esp+0x18]
    c.ebx = 0x94CFE0DAu;  // 0070C1C2 mov ebx, 0x94CFE0DA
    Push(c, c.eax);  // 0070C1C7 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C1C8 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070C1CE mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070C1D2 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070C1DB);  // 0070C1D6 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070C1DB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070C1DF push ecx
    c.esi = c.eax;  // 0070C1E0 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070C1E2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070C1E6 push edx
    c.ecx = c.esi;  // 0070C1E7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C1EE);  // 0070C1E9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070C1EE mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C1F5 jnz 0x0070C212
        c.eax = c.esp + 0x18u;  // 0070C1F7 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C1FB push eax
        c.ecx = c.esp + 0x14u;  // 0070C1FC lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C200 push ecx
        c.ecx = c.esi;  // 0070C201 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C203 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C207 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C210);  // 0070C20B call 0x004608A0
        c.eax = R32(c.eax);  // 0070C210 mov eax, [eax]
    }
    c.edx = R32(0x8CBC48u);  // 0070C212 mov edx, [0x008CBC48]
    W32(c.eax + 0xCu, c.edx);  // 0070C218 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070C21B mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070C221 lea eax, [esp+0x18]
    c.ebx = 0xA1DA04FCu;  // 0070C225 mov ebx, 0xA1DA04FC
    Push(c, c.eax);  // 0070C22A push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C22B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070C231 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070C235 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070C23E);  // 0070C239 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070C23E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070C242 push ecx
    c.esi = c.eax;  // 0070C243 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070C245 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070C249 push edx
    c.ecx = c.esi;  // 0070C24A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C251);  // 0070C24C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070C251 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C258 jnz 0x0070C275
        c.eax = c.esp + 0x18u;  // 0070C25A lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C25E push eax
        c.ecx = c.esp + 0x14u;  // 0070C25F lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C263 push ecx
        c.ecx = c.esi;  // 0070C264 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C266 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C26A mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C273);  // 0070C26E call 0x004608A0
        c.eax = R32(c.eax);  // 0070C273 mov eax, [eax]
    }
    c.edx = R32(0x8CBC54u);  // 0070C275 mov edx, [0x008CBC54]
    W32(c.eax + 0xCu, c.edx);  // 0070C27B mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070C27E mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070C284 lea eax, [esp+0x18]
    c.ebx = 0xF1119CC2u;  // 0070C288 mov ebx, 0xF1119CC2
    Push(c, c.eax);  // 0070C28D push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C28E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070C294 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070C298 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070C2A1);  // 0070C29C call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070C2A1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070C2A5 push ecx
    c.esi = c.eax;  // 0070C2A6 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070C2A8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070C2AC push edx
    c.ecx = c.esi;  // 0070C2AD mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C2B4);  // 0070C2AF call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070C2B4 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C2BB jnz 0x0070C2D8
        c.eax = c.esp + 0x18u;  // 0070C2BD lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C2C1 push eax
        c.ecx = c.esp + 0x14u;  // 0070C2C2 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C2C6 push ecx
        c.ecx = c.esi;  // 0070C2C7 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C2C9 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C2CD mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C2D6);  // 0070C2D1 call 0x004608A0
        c.eax = R32(c.eax);  // 0070C2D6 mov eax, [eax]
    }
    c.edx = R32(0x8CBC60u);  // 0070C2D8 mov edx, [0x008CBC60]
    W32(c.eax + 0xCu, c.edx);  // 0070C2DE mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070C2E1 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070C2E7 lea eax, [esp+0x18]
    c.ebx = 0x2233834Au;  // 0070C2EB mov ebx, 0x2233834A
    Push(c, c.eax);  // 0070C2F0 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C2F1 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070C2F7 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070C2FB mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070C304);  // 0070C2FF call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070C304 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070C308 push ecx
    c.esi = c.eax;  // 0070C309 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070C30B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070C30F push edx
    c.ecx = c.esi;  // 0070C310 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C317);  // 0070C312 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070C317 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C31E jnz 0x0070C33B
        c.eax = c.esp + 0x18u;  // 0070C320 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C324 push eax
        c.ecx = c.esp + 0x14u;  // 0070C325 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C329 push ecx
        c.ecx = c.esi;  // 0070C32A mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C32C mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C330 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C339);  // 0070C334 call 0x004608A0
        c.eax = R32(c.eax);  // 0070C339 mov eax, [eax]
    }
    c.edx = R32(0x8CBC6Cu);  // 0070C33B mov edx, [0x008CBC6C]
    W32(c.eax + 0xCu, c.edx);  // 0070C341 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070C344 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070C34A lea eax, [esp+0x18]
    c.ebx = 0xF113EFA8u;  // 0070C34E mov ebx, 0xF113EFA8
    Push(c, c.eax);  // 0070C353 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C354 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070C35A mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070C35E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070C367);  // 0070C362 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070C367 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070C36B push ecx
    c.esi = c.eax;  // 0070C36C mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070C36E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070C372 push edx
    c.ecx = c.esi;  // 0070C373 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C37A);  // 0070C375 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070C37A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C381 jnz 0x0070C39E
        c.eax = c.esp + 0x18u;  // 0070C383 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C387 push eax
        c.ecx = c.esp + 0x14u;  // 0070C388 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C38C push ecx
        c.ecx = c.esi;  // 0070C38D mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C38F mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C393 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C39C);  // 0070C397 call 0x004608A0
        c.eax = R32(c.eax);  // 0070C39C mov eax, [eax]
    }
    c.edx = R32(0x8CBC78u);  // 0070C39E mov edx, [0x008CBC78]
    W32(c.eax + 0xCu, c.edx);  // 0070C3A4 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070C3A7 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070C3AD lea eax, [esp+0x18]
    c.ebx = 0x4FBEAE8Au;  // 0070C3B1 mov ebx, 0x4FBEAE8A
    Push(c, c.eax);  // 0070C3B6 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C3B7 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070C3BD mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070C3C1 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070C3CA);  // 0070C3C5 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070C3CA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070C3CE push ecx
    c.esi = c.eax;  // 0070C3CF mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070C3D1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070C3D5 push edx
    c.ecx = c.esi;  // 0070C3D6 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C3DD);  // 0070C3D8 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070C3DD mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C3E4 jnz 0x0070C401
        c.eax = c.esp + 0x18u;  // 0070C3E6 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C3EA push eax
        c.ecx = c.esp + 0x14u;  // 0070C3EB lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C3EF push ecx
        c.ecx = c.esi;  // 0070C3F0 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C3F2 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C3F6 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C3FF);  // 0070C3FA call 0x004608A0
        c.eax = R32(c.eax);  // 0070C3FF mov eax, [eax]
    }
    c.edx = R32(0x8CBC84u);  // 0070C401 mov edx, [0x008CBC84]
    W32(c.eax + 0xCu, c.edx);  // 0070C407 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070C40A mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070C410 lea eax, [esp+0x18]
    c.ebx = 0xF7D5CA5Du;  // 0070C414 mov ebx, 0xF7D5CA5D
    Push(c, c.eax);  // 0070C419 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C41A add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070C420 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070C424 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070C42D);  // 0070C428 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070C42D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070C431 push ecx
    c.esi = c.eax;  // 0070C432 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070C434 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070C438 push edx
    c.ecx = c.esi;  // 0070C439 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C440);  // 0070C43B call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070C440 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C447 jnz 0x0070C464
        c.eax = c.esp + 0x18u;  // 0070C449 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C44D push eax
        c.ecx = c.esp + 0x14u;  // 0070C44E lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C452 push ecx
        c.ecx = c.esi;  // 0070C453 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C455 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C459 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C462);  // 0070C45D call 0x004608A0
        c.eax = R32(c.eax);  // 0070C462 mov eax, [eax]
    }
    c.edx = R32(0x8CBC90u);  // 0070C464 mov edx, [0x008CBC90]
    W32(c.eax + 0xCu, c.edx);  // 0070C46A mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070C46D mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070C473 lea eax, [esp+0x18]
    c.ebx = 0x56F12F26u;  // 0070C477 mov ebx, 0x56F12F26
    Push(c, c.eax);  // 0070C47C push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C47D add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070C483 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070C487 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070C490);  // 0070C48B call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070C490 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070C494 push ecx
    c.esi = c.eax;  // 0070C495 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070C497 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070C49B push edx
    c.ecx = c.esi;  // 0070C49C mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C4A3);  // 0070C49E call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070C4A3 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C4AA jnz 0x0070C4C7
        c.eax = c.esp + 0x18u;  // 0070C4AC lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C4B0 push eax
        c.ecx = c.esp + 0x14u;  // 0070C4B1 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C4B5 push ecx
        c.ecx = c.esi;  // 0070C4B6 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C4B8 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C4BC mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C4C5);  // 0070C4C0 call 0x004608A0
        c.eax = R32(c.eax);  // 0070C4C5 mov eax, [eax]
    }
    c.edx = R32(0x8CBC9Cu);  // 0070C4C7 mov edx, [0x008CBC9C]
    W32(c.eax + 0xCu, c.edx);  // 0070C4CD mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070C4D0 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070C4D6 lea eax, [esp+0x18]
    c.ebx = 0xA7D36D69u;  // 0070C4DA mov ebx, 0xA7D36D69
    Push(c, c.eax);  // 0070C4DF push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C4E0 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070C4E6 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070C4EA mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070C4F3);  // 0070C4EE call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070C4F3 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070C4F7 push ecx
    c.esi = c.eax;  // 0070C4F8 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070C4FA lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070C4FE push edx
    c.ecx = c.esi;  // 0070C4FF mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C506);  // 0070C501 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070C506 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C50D jnz 0x0070C52A
        c.eax = c.esp + 0x18u;  // 0070C50F lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C513 push eax
        c.ecx = c.esp + 0x14u;  // 0070C514 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C518 push ecx
        c.ecx = c.esi;  // 0070C519 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C51B mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C51F mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C528);  // 0070C523 call 0x004608A0
        c.eax = R32(c.eax);  // 0070C528 mov eax, [eax]
    }
    c.edx = R32(0x8CBCA8u);  // 0070C52A mov edx, [0x008CBCA8]
    W32(c.eax + 0xCu, c.edx);  // 0070C530 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070C533 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070C539 lea eax, [esp+0x18]
    c.ebx = 0x6788CCA2u;  // 0070C53D mov ebx, 0x6788CCA2
    Push(c, c.eax);  // 0070C542 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C543 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070C549 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070C54D mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070C556);  // 0070C551 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070C556 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070C55A push ecx
    c.esi = c.eax;  // 0070C55B mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070C55D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070C561 push edx
    c.ecx = c.esi;  // 0070C562 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C569);  // 0070C564 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070C569 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C570 jnz 0x0070C58D
        c.eax = c.esp + 0x18u;  // 0070C572 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C576 push eax
        c.ecx = c.esp + 0x14u;  // 0070C577 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C57B push ecx
        c.ecx = c.esi;  // 0070C57C mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C57E mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C582 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C58B);  // 0070C586 call 0x004608A0
        c.eax = R32(c.eax);  // 0070C58B mov eax, [eax]
    }
    c.edx = R32(0x8CBCB4u);  // 0070C58D mov edx, [0x008CBCB4]
    W32(c.eax + 0xCu, c.edx);  // 0070C593 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070C596 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070C59C lea eax, [esp+0x18]
    c.ebx = 0xF1198F58u;  // 0070C5A0 mov ebx, 0xF1198F58
    Push(c, c.eax);  // 0070C5A5 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C5A6 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070C5AC mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070C5B0 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070C5B9);  // 0070C5B4 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070C5B9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070C5BD push ecx
    c.esi = c.eax;  // 0070C5BE mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070C5C0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070C5C4 push edx
    c.ecx = c.esi;  // 0070C5C5 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C5CC);  // 0070C5C7 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070C5CC mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C5D3 jnz 0x0070C5F0
        c.eax = c.esp + 0x18u;  // 0070C5D5 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C5D9 push eax
        c.ecx = c.esp + 0x14u;  // 0070C5DA lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C5DE push ecx
        c.ecx = c.esi;  // 0070C5DF mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C5E1 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C5E5 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C5EE);  // 0070C5E9 call 0x004608A0
        c.eax = R32(c.eax);  // 0070C5EE mov eax, [eax]
    }
    c.edx = R32(0x8CBCC0u);  // 0070C5F0 mov edx, [0x008CBCC0]
    W32(c.eax + 0xCu, c.edx);  // 0070C5F6 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070C5F9 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070C5FF lea eax, [esp+0x18]
    c.ebx = 0x67E53B3Du;  // 0070C603 mov ebx, 0x67E53B3D
    Push(c, c.eax);  // 0070C608 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C609 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070C60F mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070C613 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070C61C);  // 0070C617 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070C61C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070C620 push ecx
    c.esi = c.eax;  // 0070C621 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070C623 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070C627 push edx
    c.ecx = c.esi;  // 0070C628 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C62F);  // 0070C62A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070C62F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C636 jnz 0x0070C653
        c.eax = c.esp + 0x18u;  // 0070C638 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C63C push eax
        c.ecx = c.esp + 0x14u;  // 0070C63D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C641 push ecx
        c.ecx = c.esi;  // 0070C642 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C644 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C648 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C651);  // 0070C64C call 0x004608A0
        c.eax = R32(c.eax);  // 0070C651 mov eax, [eax]
    }
    c.edx = R32(0x8CBCCCu);  // 0070C653 mov edx, [0x008CBCCC]
    W32(c.eax + 0xCu, c.edx);  // 0070C659 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070C65C mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070C662 lea eax, [esp+0x18]
    c.ebx = 0x3B116454u;  // 0070C666 mov ebx, 0x3B116454
    Push(c, c.eax);  // 0070C66B push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C66C add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070C672 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070C676 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070C67F);  // 0070C67A call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070C67F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070C683 push ecx
    c.esi = c.eax;  // 0070C684 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070C686 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070C68A push edx
    c.ecx = c.esi;  // 0070C68B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C692);  // 0070C68D call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070C692 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C699 jnz 0x0070C6B6
        c.eax = c.esp + 0x18u;  // 0070C69B lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C69F push eax
        c.ecx = c.esp + 0x14u;  // 0070C6A0 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C6A4 push ecx
        c.ecx = c.esi;  // 0070C6A5 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C6A7 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C6AB mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C6B4);  // 0070C6AF call 0x004608A0
        c.eax = R32(c.eax);  // 0070C6B4 mov eax, [eax]
    }
    c.edx = R32(0x8CBCD8u);  // 0070C6B6 mov edx, [0x008CBCD8]
    W32(c.eax + 0xCu, c.edx);  // 0070C6BC mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070C6BF mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070C6C5 lea eax, [esp+0x18]
    c.ebx = 0xA9C00901u;  // 0070C6C9 mov ebx, 0xA9C00901
    Push(c, c.eax);  // 0070C6CE push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C6CF add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070C6D5 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070C6D9 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070C6E2);  // 0070C6DD call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070C6E2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070C6E6 push ecx
    c.esi = c.eax;  // 0070C6E7 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070C6E9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070C6ED push edx
    c.ecx = c.esi;  // 0070C6EE mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C6F5);  // 0070C6F0 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070C6F5 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C6FC jnz 0x0070C719
        c.eax = c.esp + 0x18u;  // 0070C6FE lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C702 push eax
        c.ecx = c.esp + 0x14u;  // 0070C703 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C707 push ecx
        c.ecx = c.esi;  // 0070C708 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C70A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C70E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C717);  // 0070C712 call 0x004608A0
        c.eax = R32(c.eax);  // 0070C717 mov eax, [eax]
    }
    c.edx = R32(0x8CBCE4u);  // 0070C719 mov edx, [0x008CBCE4]
    W32(c.eax + 0xCu, c.edx);  // 0070C71F mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070C722 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070C728 lea eax, [esp+0x18]
    c.ebx = 0xA9B0C699u;  // 0070C72C mov ebx, 0xA9B0C699
    Push(c, c.eax);  // 0070C731 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C732 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070C738 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070C73C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070C745);  // 0070C740 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070C745 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070C749 push ecx
    c.esi = c.eax;  // 0070C74A mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070C74C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070C750 push edx
    c.ecx = c.esi;  // 0070C751 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C758);  // 0070C753 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070C758 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C75F jnz 0x0070C77C
        c.eax = c.esp + 0x18u;  // 0070C761 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C765 push eax
        c.ecx = c.esp + 0x14u;  // 0070C766 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C76A push ecx
        c.ecx = c.esi;  // 0070C76B mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C76D mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C771 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C77A);  // 0070C775 call 0x004608A0
        c.eax = R32(c.eax);  // 0070C77A mov eax, [eax]
    }
    c.edx = R32(0x8CBCF0u);  // 0070C77C mov edx, [0x008CBCF0]
    W32(c.eax + 0xCu, c.edx);  // 0070C782 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070C785 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070C78B lea eax, [esp+0x18]
    c.ebx = 0xC31A6BE8u;  // 0070C78F mov ebx, 0xC31A6BE8
    Push(c, c.eax);  // 0070C794 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C795 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070C79B mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070C79F mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070C7A8);  // 0070C7A3 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070C7A8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070C7AC push ecx
    c.esi = c.eax;  // 0070C7AD mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070C7AF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070C7B3 push edx
    c.ecx = c.esi;  // 0070C7B4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C7BB);  // 0070C7B6 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070C7BB mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C7C2 jnz 0x0070C7DF
        c.eax = c.esp + 0x18u;  // 0070C7C4 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C7C8 push eax
        c.ecx = c.esp + 0x14u;  // 0070C7C9 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C7CD push ecx
        c.ecx = c.esi;  // 0070C7CE mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C7D0 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C7D4 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C7DD);  // 0070C7D8 call 0x004608A0
        c.eax = R32(c.eax);  // 0070C7DD mov eax, [eax]
    }
    c.edx = R32(0x8CBCFCu);  // 0070C7DF mov edx, [0x008CBCFC]
    W32(c.eax + 0xCu, c.edx);  // 0070C7E5 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070C7E8 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070C7EE lea eax, [esp+0x18]
    c.ebx = 0x634D660Cu;  // 0070C7F2 mov ebx, 0x634D660C
    Push(c, c.eax);  // 0070C7F7 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C7F8 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070C7FE mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070C802 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070C80B);  // 0070C806 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070C80B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070C80F push ecx
    c.esi = c.eax;  // 0070C810 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070C812 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070C816 push edx
    c.ecx = c.esi;  // 0070C817 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C81E);  // 0070C819 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070C81E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C825 jnz 0x0070C842
        c.eax = c.esp + 0x18u;  // 0070C827 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C82B push eax
        c.ecx = c.esp + 0x14u;  // 0070C82C lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C830 push ecx
        c.ecx = c.esi;  // 0070C831 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C833 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C837 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C840);  // 0070C83B call 0x004608A0
        c.eax = R32(c.eax);  // 0070C840 mov eax, [eax]
    }
    c.edx = R32(0x8CBD08u);  // 0070C842 mov edx, [0x008CBD08]
    W32(c.eax + 0xCu, c.edx);  // 0070C848 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070C84B mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070C851 lea eax, [esp+0x18]
    c.ebx = 0xA9B0C687u;  // 0070C855 mov ebx, 0xA9B0C687
    Push(c, c.eax);  // 0070C85A push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C85B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070C861 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070C865 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070C86E);  // 0070C869 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070C86E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070C872 push ecx
    c.esi = c.eax;  // 0070C873 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070C875 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070C879 push edx
    c.ecx = c.esi;  // 0070C87A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C881);  // 0070C87C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070C881 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C888 jnz 0x0070C8A5
        c.eax = c.esp + 0x18u;  // 0070C88A lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C88E push eax
        c.ecx = c.esp + 0x14u;  // 0070C88F lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C893 push ecx
        c.ecx = c.esi;  // 0070C894 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C896 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C89A mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C8A3);  // 0070C89E call 0x004608A0
        c.eax = R32(c.eax);  // 0070C8A3 mov eax, [eax]
    }
    c.edx = R32(0x8CBD14u);  // 0070C8A5 mov edx, [0x008CBD14]
    W32(c.eax + 0xCu, c.edx);  // 0070C8AB mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070C8AE mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070C8B4 lea eax, [esp+0x18]
    c.ebx = 0xC31A13E8u;  // 0070C8B8 mov ebx, 0xC31A13E8
    Push(c, c.eax);  // 0070C8BD push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C8BE add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070C8C4 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070C8C8 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070C8D1);  // 0070C8CC call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070C8D1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070C8D5 push ecx
    c.esi = c.eax;  // 0070C8D6 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070C8D8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070C8DC push edx
    c.ecx = c.esi;  // 0070C8DD mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C8E4);  // 0070C8DF call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070C8E4 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C8EB jnz 0x0070C908
        c.eax = c.esp + 0x18u;  // 0070C8ED lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C8F1 push eax
        c.ecx = c.esp + 0x14u;  // 0070C8F2 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C8F6 push ecx
        c.ecx = c.esi;  // 0070C8F7 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C8F9 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C8FD mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C906);  // 0070C901 call 0x004608A0
        c.eax = R32(c.eax);  // 0070C906 mov eax, [eax]
    }
    c.edx = R32(0x8CBD20u);  // 0070C908 mov edx, [0x008CBD20]
    W32(c.eax + 0xCu, c.edx);  // 0070C90E mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070C911 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070C917 lea eax, [esp+0x18]
    c.ebx = 0x6342660Cu;  // 0070C91B mov ebx, 0x6342660C
    Push(c, c.eax);  // 0070C920 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070C921 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070C927 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070C92B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070C934);  // 0070C92F call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070C934 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070C938 push ecx
    c.esi = c.eax;  // 0070C939 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070C93B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070C93F push edx
    c.ecx = c.esi;  // 0070C940 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070C947);  // 0070C942 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070C947 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070C94E jnz 0x0070C97C
        c.eax = c.esp + 0x18u;  // 0070C950 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070C954 push eax
        c.ecx = c.esp + 0x14u;  // 0070C955 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070C959 push ecx
        c.ecx = c.esi;  // 0070C95A mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070C95C mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070C960 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070C969);  // 0070C964 call 0x004608A0
        c.eax = R32(c.eax);  // 0070C969 mov eax, [eax]
        c.edx = R32(0x8CBD2Cu);  // 0070C96B mov edx, [0x008CBD2C]
        W32(c.eax + 0xCu, c.edx);  // 0070C971 mov [eax+0x0C], edx
        c.edi = Pop(c);  // 0070C974 pop edi
        c.esi = Pop(c);  // 0070C975 pop esi
        c.ebp = Pop(c);  // 0070C976 pop ebp
        c.ebx = Pop(c);  // 0070C977 pop ebx
        c.esp = c.ebp;  // 0070C978 mov esp, ebp
        c.ebp = Pop(c);  // 0070C97A pop ebp
        return Ret(c);  // 0070C97B ret
    }
    c.ecx = R32(0x8CBD2Cu);  // 0070C97C mov ecx, [0x008CBD2C]
    c.edi = Pop(c);  // 0070C982 pop edi
    W32(c.eax + 0xCu, c.ecx);  // 0070C983 mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 0070C986 pop esi
    c.ebp = Pop(c);  // 0070C987 pop ebp
    c.ebx = Pop(c);  // 0070C988 pop ebx
    c.esp = c.ebp;  // 0070C989 mov esp, ebp
    c.ebp = Pop(c);  // 0070C98B pop ebp
    return Ret(c);  // 0070C98C ret
}

// BroLvl_mons1_SetupDrones_2 (0070D7D0): the texts mons1_drones, c_1stInffall_Multi_4M, worldmodel_m1, w_ge_RFL_WORLD; calls StringMap_Index_PROLOGUE_461120, ScriptString_SetText, HashMap_Index_PROLOGUE_4642B0, StringMap_Index_PROLOGUE_461230, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_KASSPASS_530090, EntArrayMap_Index_KASSPASS_52F830, DynArray_Reserve_KASSPASS, HashMap_Index_PROLOGUE_4641E0
void BroLvl_mons1_SetupDrones_2(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0070D7D0 sub esp, 0x10
    c.ecx = R32(0x921FDCu);  // 0070D7D3 mov ecx, [0x00921FDC]
    Push(c, c.ebx);  // 0070D7D9 push ebx
    Push(c, c.ebp);  // 0070D7DA push ebp
    Push(c, c.esi);  // 0070D7DB push esi
    Push(c, c.edi);  // 0070D7DC push edi
    Push(c, 0x81A328u);  // 0070D7DD push 0x81A328
    c.eax = c.esp + 0x14u;  // 0070D7E2 lea eax, [esp+0x14]
    c.edi = 0x658F814Au;  // 0070D7E6 mov edi, 0x658F814A
    Push(c, c.eax);  // 0070D7EB push eax
    c.ecx = c.ecx + 0x238u;  // 0070D7EC add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 0070D7F2 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x0070D7FB);  // 0070D7F6 call 0x00461120
    c.ecx = c.eax;  // 0070D7FB mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070D802);  // 0070D7FD call 0x0011DD20
    Push(c, 0x81BE5Cu);  // 0070D802 push 0x81BE5C
    c.ecx = c.esp + 0x14u;  // 0070D807 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070D80B push ecx
    c.ecx = R32(0x921FDCu);  // 0070D80C mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x20u;  // 0070D812 lea edx, [esp+0x20]
    c.esi = 0u;  // 0070D816 xor esi, esi
    Push(c, c.edx);  // 0070D818 push edx
    c.ecx = c.ecx + 0x814u;  // 0070D819 add ecx, 0x814
    W32(c.esp + 0x1Cu, c.esi);  // 0070D81F mov [esp+0x1C], esi
    W32(c.esp + 0x24u, c.edi);  // 0070D823 mov [esp+0x24], edi
    CallAt(c, 0x004642B0, 0x0070D82C);  // 0070D827 call 0x004642B0
    c.ecx = c.eax;  // 0070D82C mov ecx, eax
    CallAt(c, 0x00461230, 0x0070D833);  // 0070D82E call 0x00461230
    c.ecx = c.eax;  // 0070D833 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070D83A);  // 0070D835 call 0x0011DD20
    Push(c, 0x81BE5Cu);  // 0070D83A push 0x81BE5C
    c.eax = c.esp + 0x1Cu;  // 0070D83F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0070D843 push eax
    c.ecx = c.esp + 0x18u;  // 0070D844 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0070D848 push ecx
    c.ecx = R32(0x921FDCu);  // 0070D849 mov ecx, [0x00921FDC]
    c.ebp = 0x1u;  // 0070D84F mov ebp, 0x01
    c.ecx = c.ecx + 0x814u;  // 0070D854 add ecx, 0x814
    W32(c.esp + 0x24u, c.ebp);  // 0070D85A mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 0070D85E mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x0070D867);  // 0070D862 call 0x004642B0
    c.ecx = c.eax;  // 0070D867 mov ecx, eax
    CallAt(c, 0x00461230, 0x0070D86E);  // 0070D869 call 0x00461230
    c.ecx = c.eax;  // 0070D86E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070D875);  // 0070D870 call 0x0011DD20
    c.ecx = R32(0x921FDCu);  // 0070D875 mov ecx, [0x00921FDC]
    Push(c, 0x7F8584u);  // 0070D87B push 0x7F8584
    c.edx = c.esp + 0x1Cu;  // 0070D880 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070D884 push edx
    c.eax = c.esp + 0x18u;  // 0070D885 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070D889 push eax
    c.ecx = c.ecx + 0x274u;  // 0070D88A add ecx, 0x274
    W32(c.esp + 0x24u, c.esi);  // 0070D890 mov [esp+0x24], esi
    W32(c.esp + 0x1Cu, c.edi);  // 0070D894 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x0070D89D);  // 0070D898 call 0x004642B0
    c.ecx = c.eax;  // 0070D89D mov ecx, eax
    CallAt(c, 0x00461230, 0x0070D8A4);  // 0070D89F call 0x00461230
    c.ecx = c.eax;  // 0070D8A4 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070D8AB);  // 0070D8A6 call 0x0011DD20
    Push(c, 0x804384u);  // 0070D8AB push 0x804384
    c.ecx = c.esp + 0x1Cu;  // 0070D8B0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070D8B4 push ecx
    c.ecx = R32(0x921FDCu);  // 0070D8B5 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070D8BB lea edx, [esp+0x18]
    Push(c, c.edx);  // 0070D8BF push edx
    c.ecx = c.ecx + 0x274u;  // 0070D8C0 add ecx, 0x274
    W32(c.esp + 0x24u, c.ebp);  // 0070D8C6 mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 0070D8CA mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x0070D8D3);  // 0070D8CE call 0x004642B0
    c.ecx = c.eax;  // 0070D8D3 mov ecx, eax
    CallAt(c, 0x00461230, 0x0070D8DA);  // 0070D8D5 call 0x00461230
    c.ecx = c.eax;  // 0070D8DA mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070D8E1);  // 0070D8DC call 0x0011DD20
    c.esi = R32(0x921FDCu);  // 0070D8E1 mov esi, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070D8E7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070D8EB push eax
    c.ecx = c.esp + 0x14u;  // 0070D8EC lea ecx, [esp+0x14]
    c.esi = c.esi + 0x7C8u;  // 0070D8F0 add esi, 0x7C8
    Push(c, c.ecx);  // 0070D8F6 push ecx
    c.ecx = c.esi;  // 0070D8F7 mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 0070D8F9 mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x0070D902);  // 0070D8FD call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0070D902 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070D909 jnz 0x0070D92C
        c.edx = R32(0x922EC0u);  // 0070D90B mov edx, [0x00922EC0]
        c.eax = c.esp + 0x18u;  // 0070D911 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070D915 push eax
        c.ecx = c.esp + 0x14u;  // 0070D916 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070D91A push ecx
        c.ecx = c.esi;  // 0070D91B mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0070D91D mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.edx);  // 0070D921 mov [esp+0x24], edx
        CallAt(c, 0x004608A0, 0x0070D92A);  // 0070D925 call 0x004608A0
        c.eax = R32(c.eax);  // 0070D92A mov eax, [eax]
    }
    c.edx = R32(0x8CBEC4u);  // 0070D92C mov edx, [0x008CBEC4]
    W32(c.eax + 0xCu, c.edx);  // 0070D932 mov [eax+0x0C], edx
    c.eax = c.esp + 0x18u;  // 0070D935 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070D939 push eax
    c.ecx = c.esp + 0x14u;  // 0070D93A lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070D93E push ecx
    c.ecx = R32(0x921FDCu);  // 0070D93F mov ecx, [0x00921FDC]
    c.ebx = 0x6E28ADC5u;  // 0070D945 mov ebx, 0x6E28ADC5
    c.ecx = c.ecx + 0x744u;  // 0070D94A add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0070D950 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0070D954 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0070D95D);  // 0070D958 call 0x00464380
    c.ecx = c.eax;  // 0070D95D mov ecx, eax
    CallAt(c, 0x004612F0, 0x0070D964);  // 0070D95F call 0x004612F0
    c.esi = c.eax;  // 0070D964 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0070D966 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0070D96B jnbe 0x0070D977
        Push(c, 0x4u);  // 0070D96D push 0x04
        Push(c, c.ebp);  // 0070D96F push ebp
        c.ecx = c.esi;  // 0070D970 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0070D977);  // 0070D972 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 0070D977 mov esi, [esi]
    c.edx = R32(0x8CBEACu);  // 0070D979 mov edx, [0x008CBEAC]
    c.eax = c.esp + 0x18u;  // 0070D97F lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070D983 push eax
    c.ecx = c.esp + 0x14u;  // 0070D984 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070D988 push ecx
    W32(c.esi, c.edx);  // 0070D989 mov [esi], edx
    c.ecx = R32(0x921FDCu);  // 0070D98B mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x744u;  // 0070D991 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0070D997 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0070D99B mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0070D9A4);  // 0070D99F call 0x00464380
    c.ecx = c.eax;  // 0070D9A4 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0070D9AB);  // 0070D9A6 call 0x004612F0
    c.esi = c.eax;  // 0070D9AB mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 0070D9B0 jnbe 0x0070D9BD
        Push(c, 0x5u);  // 0070D9B2 push 0x05
        Push(c, 0x2u);  // 0070D9B4 push 0x02
        c.ecx = c.esi;  // 0070D9B6 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0070D9BD);  // 0070D9B8 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0070D9BD mov eax, [esi]
    c.edx = R32(0x8CBEA0u);  // 0070D9BF mov edx, [0x008CBEA0]
    c.eax = c.eax + 0x4u;  // 0070D9C5 add eax, 0x04
    W32(c.eax, c.edx);  // 0070D9C8 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 0070D9CA lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070D9CE push eax
    c.ecx = c.esp + 0x14u;  // 0070D9CF lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070D9D3 push ecx
    c.ecx = R32(0x921FDCu);  // 0070D9D4 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x744u;  // 0070D9DA add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0070D9E0 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0070D9E4 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0070D9ED);  // 0070D9E8 call 0x00464380
    c.ecx = c.eax;  // 0070D9ED mov ecx, eax
    CallAt(c, 0x004612F0, 0x0070D9F4);  // 0070D9EF call 0x004612F0
    c.esi = c.eax;  // 0070D9F4 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 0070D9FA jnbe 0x0070DA07
        Push(c, 0x6u);  // 0070D9FC push 0x06
        Push(c, 0x3u);  // 0070D9FE push 0x03
        c.ecx = c.esi;  // 0070DA00 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0070DA07);  // 0070DA02 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0070DA07 mov eax, [esi]
    c.edx = R32(0x8CBE94u);  // 0070DA09 mov edx, [0x008CBE94]
    c.eax = c.eax + 0x8u;  // 0070DA0F add eax, 0x08
    W32(c.eax, c.edx);  // 0070DA12 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 0070DA14 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070DA18 push eax
    c.ecx = c.esp + 0x14u;  // 0070DA19 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070DA1D push ecx
    c.ecx = R32(0x921FDCu);  // 0070DA1E mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x2A8u;  // 0070DA24 add ecx, 0x2A8
    W32(c.esp + 0x20u, c.ebx);  // 0070DA2A mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0070DA2E mov [esp+0x18], edi
    CallAt(c, 0x00530090, 0x0070DA37);  // 0070DA32 call 0x00530090
    c.ecx = c.eax;  // 0070DA37 mov ecx, eax
    CallAt(c, 0x0052F830, 0x0070DA3E);  // 0070DA39 call 0x0052F830
    c.esi = c.eax;  // 0070DA3E mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0070DA40 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0070DA45 jnbe 0x0070DA51
        Push(c, 0x4u);  // 0070DA47 push 0x04
        Push(c, c.ebp);  // 0070DA49 push ebp
        c.ecx = c.esi;  // 0070DA4A mov ecx, esi
        CallAt(c, 0x0052D530, 0x0070DA51);  // 0070DA4C call 0x0052D530
    }
    c.esi = R32(c.esi);  // 0070DA51 mov esi, [esi]
    LoadSS(c, 0, R32(0x83EC84u));  // 0070DA53 movss xmm0, dword ptr [0x0083EC84]
    c.edx = c.esp + 0x18u;  // 0070DA5B lea edx, [esp+0x18]
    W32(c.esi, c.xmm[0].u[0]);  // 0070DA5F movss [esi], xmm0
    c.ecx = R32(0x921FDCu);  // 0070DA63 mov ecx, [0x00921FDC]
    Push(c, c.edx);  // 0070DA69 push edx
    c.eax = c.esp + 0x14u;  // 0070DA6A lea eax, [esp+0x14]
    Push(c, c.eax);  // 0070DA6E push eax
    c.ecx = c.ecx + 0x2A8u;  // 0070DA6F add ecx, 0x2A8
    W32(c.esp + 0x20u, c.ebx);  // 0070DA75 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0070DA79 mov [esp+0x18], edi
    CallAt(c, 0x00530090, 0x0070DA82);  // 0070DA7D call 0x00530090
    c.ecx = c.eax;  // 0070DA82 mov ecx, eax
    CallAt(c, 0x0052F830, 0x0070DA89);  // 0070DA84 call 0x0052F830
    c.esi = c.eax;  // 0070DA89 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 0070DA8E jnbe 0x0070DA9B
        Push(c, 0x5u);  // 0070DA90 push 0x05
        Push(c, 0x2u);  // 0070DA92 push 0x02
        c.ecx = c.esi;  // 0070DA94 mov ecx, esi
        CallAt(c, 0x0052D530, 0x0070DA9B);  // 0070DA96 call 0x0052D530
    }
    c.eax = R32(c.esi);  // 0070DA9B mov eax, [esi]
    LoadSS(c, 0, R32(0x83EC84u));  // 0070DA9D movss xmm0, dword ptr [0x0083EC84]
    c.eax = c.eax + 0x4u;  // 0070DAA5 add eax, 0x04
    c.ecx = c.esp + 0x18u;  // 0070DAA8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0070DAAC push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0070DAAD movss [eax], xmm0
    c.ecx = R32(0x921FDCu);  // 0070DAB1 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x14u;  // 0070DAB7 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0070DABB push edx
    c.ecx = c.ecx + 0x2A8u;  // 0070DABC add ecx, 0x2A8
    W32(c.esp + 0x20u, c.ebx);  // 0070DAC2 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0070DAC6 mov [esp+0x18], edi
    CallAt(c, 0x00530090, 0x0070DACF);  // 0070DACA call 0x00530090
    c.ecx = c.eax;  // 0070DACF mov ecx, eax
    CallAt(c, 0x0052F830, 0x0070DAD6);  // 0070DAD1 call 0x0052F830
    c.esi = c.eax;  // 0070DAD6 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 0070DADC jnbe 0x0070DAE9
        Push(c, 0x6u);  // 0070DADE push 0x06
        Push(c, 0x3u);  // 0070DAE0 push 0x03
        c.ecx = c.esi;  // 0070DAE2 mov ecx, esi
        CallAt(c, 0x0052D530, 0x0070DAE9);  // 0070DAE4 call 0x0052D530
    }
    c.eax = R32(c.esi);  // 0070DAE9 mov eax, [esi]
    LoadSS(c, 0, R32(0x83EC84u));  // 0070DAEB movss xmm0, dword ptr [0x0083EC84]
    c.eax = c.eax + 0x8u;  // 0070DAF3 add eax, 0x08
    W32(c.eax, c.xmm[0].u[0]);  // 0070DAF6 movss [eax], xmm0
    c.eax = c.esp + 0x18u;  // 0070DAFA lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070DAFE push eax
    c.ecx = c.esp + 0x14u;  // 0070DAFF lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070DB03 push ecx
    c.ecx = R32(0x921FDCu);  // 0070DB04 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x744u;  // 0070DB0A add ecx, 0x744
    W32(c.esp + 0x20u, 0xD5CDD358u);  // 0070DB10 mov dword ptr [esp+0x20], 0xD5CDD358
    W32(c.esp + 0x18u, c.edi);  // 0070DB18 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0070DB21);  // 0070DB1C call 0x00464380
    c.ecx = c.eax;  // 0070DB21 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0070DB28);  // 0070DB23 call 0x004612F0
    c.esi = c.eax;  // 0070DB28 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0070DB2A mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0070DB2F jnbe 0x0070DB3B
        Push(c, 0x4u);  // 0070DB31 push 0x04
        Push(c, c.ebp);  // 0070DB33 push ebp
        c.ecx = c.esi;  // 0070DB34 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0070DB3B);  // 0070DB36 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 0070DB3B mov esi, [esi]
    c.edx = R32(0x8CBE88u);  // 0070DB3D mov edx, [0x008CBE88]
    c.eax = c.esp + 0x18u;  // 0070DB43 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070DB47 push eax
    c.ecx = c.esp + 0x14u;  // 0070DB48 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070DB4C push ecx
    W32(c.esi, c.edx);  // 0070DB4D mov [esi], edx
    c.ecx = R32(0x921FDCu);  // 0070DB4F mov ecx, [0x00921FDC]
    c.ebx = 0xFC1193Cu;  // 0070DB55 mov ebx, 0xFC1193C
    c.ecx = c.ecx + 0x744u;  // 0070DB5A add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0070DB60 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0070DB64 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0070DB6D);  // 0070DB68 call 0x00464380
    c.ecx = c.eax;  // 0070DB6D mov ecx, eax
    CallAt(c, 0x004612F0, 0x0070DB74);  // 0070DB6F call 0x004612F0
    c.esi = c.eax;  // 0070DB74 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0070DB76 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0070DB7B jnbe 0x0070DB87
        Push(c, 0x4u);  // 0070DB7D push 0x04
        Push(c, c.ebp);  // 0070DB7F push ebp
        c.ecx = c.esi;  // 0070DB80 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0070DB87);  // 0070DB82 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 0070DB87 mov esi, [esi]
    c.edx = R32(0x8CBE7Cu);  // 0070DB89 mov edx, [0x008CBE7C]
    c.eax = c.esp + 0x18u;  // 0070DB8F lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070DB93 push eax
    c.ecx = c.esp + 0x14u;  // 0070DB94 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070DB98 push ecx
    W32(c.esi, c.edx);  // 0070DB99 mov [esi], edx
    c.ecx = R32(0x921FDCu);  // 0070DB9B mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x744u;  // 0070DBA1 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0070DBA7 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0070DBAB mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0070DBB4);  // 0070DBAF call 0x00464380
    c.ecx = c.eax;  // 0070DBB4 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0070DBBB);  // 0070DBB6 call 0x004612F0
    c.esi = c.eax;  // 0070DBBB mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 0070DBC0 jnbe 0x0070DBCD
        Push(c, 0x5u);  // 0070DBC2 push 0x05
        Push(c, 0x2u);  // 0070DBC4 push 0x02
        c.ecx = c.esi;  // 0070DBC6 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0070DBCD);  // 0070DBC8 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0070DBCD mov eax, [esi]
    c.edx = R32(0x8CBE4Cu);  // 0070DBCF mov edx, [0x008CBE4C]
    c.eax = c.eax + 0x4u;  // 0070DBD5 add eax, 0x04
    W32(c.eax, c.edx);  // 0070DBD8 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 0070DBDA lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070DBDE push eax
    c.ecx = c.esp + 0x14u;  // 0070DBDF lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070DBE3 push ecx
    c.ecx = R32(0x921FDCu);  // 0070DBE4 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x744u;  // 0070DBEA add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0070DBF0 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0070DBF4 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0070DBFD);  // 0070DBF8 call 0x00464380
    c.ecx = c.eax;  // 0070DBFD mov ecx, eax
    CallAt(c, 0x004612F0, 0x0070DC04);  // 0070DBFF call 0x004612F0
    c.esi = c.eax;  // 0070DC04 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 0070DC0A jnbe 0x0070DC17
        Push(c, 0x6u);  // 0070DC0C push 0x06
        Push(c, 0x3u);  // 0070DC0E push 0x03
        c.ecx = c.esi;  // 0070DC10 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0070DC17);  // 0070DC12 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0070DC17 mov eax, [esi]
    c.edx = R32(0x8CBE58u);  // 0070DC19 mov edx, [0x008CBE58]
    c.eax = c.eax + 0x8u;  // 0070DC1F add eax, 0x08
    W32(c.eax, c.edx);  // 0070DC22 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 0070DC24 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070DC28 push eax
    c.ecx = c.esp + 0x14u;  // 0070DC29 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070DC2D push ecx
    c.ecx = R32(0x921FDCu);  // 0070DC2E mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x744u;  // 0070DC34 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0070DC3A mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0070DC3E mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0070DC47);  // 0070DC42 call 0x00464380
    c.ecx = c.eax;  // 0070DC47 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0070DC4E);  // 0070DC49 call 0x004612F0
    c.esi = c.eax;  // 0070DC4E mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x3u) {  // 0070DC54 jnbe 0x0070DC61
        Push(c, 0x7u);  // 0070DC56 push 0x07
        Push(c, 0x4u);  // 0070DC58 push 0x04
        c.ecx = c.esi;  // 0070DC5A mov ecx, esi
        CallAt(c, 0x0045D480, 0x0070DC61);  // 0070DC5C call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0070DC61 mov eax, [esi]
    c.edx = R32(0x8CBE64u);  // 0070DC63 mov edx, [0x008CBE64]
    c.eax = c.eax + 0xCu;  // 0070DC69 add eax, 0x0C
    W32(c.eax, c.edx);  // 0070DC6C mov [eax], edx
    c.eax = c.esp + 0x18u;  // 0070DC6E lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070DC72 push eax
    c.ecx = c.esp + 0x14u;  // 0070DC73 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070DC77 push ecx
    c.ecx = R32(0x921FDCu);  // 0070DC78 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x744u;  // 0070DC7E add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0070DC84 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0070DC88 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0070DC91);  // 0070DC8C call 0x00464380
    c.ecx = c.eax;  // 0070DC91 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0070DC98);  // 0070DC93 call 0x004612F0
    c.esi = c.eax;  // 0070DC98 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x4u) {  // 0070DC9E jnbe 0x0070DCAB
        Push(c, 0x8u);  // 0070DCA0 push 0x08
        Push(c, 0x5u);  // 0070DCA2 push 0x05
        c.ecx = c.esi;  // 0070DCA4 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0070DCAB);  // 0070DCA6 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0070DCAB mov eax, [esi]
    c.edx = R32(0x8CBE70u);  // 0070DCAD mov edx, [0x008CBE70]
    c.eax = c.eax + 0x10u;  // 0070DCB3 add eax, 0x10
    W32(c.eax, c.edx);  // 0070DCB6 mov [eax], edx
    c.ecx = R32(0x921FDCu);  // 0070DCB8 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070DCBE lea eax, [esp+0x18]
    c.ebx = 0xFBC50A8Cu;  // 0070DCC2 mov ebx, 0xFBC50A8C
    Push(c, c.eax);  // 0070DCC7 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070DCC8 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070DCCE mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070DCD2 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070DCDB);  // 0070DCD6 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070DCDB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070DCDF push ecx
    c.esi = c.eax;  // 0070DCE0 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070DCE2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070DCE6 push edx
    c.ecx = c.esi;  // 0070DCE7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070DCEE);  // 0070DCE9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070DCEE mov eax, [esp+0x18]
    c.ecx = R32(c.esi + 0x8u);  // 0070DCF2 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 0070DCF5 xor ebp, ebp
    if (c.eax == c.ecx) {  // 0070DCF9 jnz 0x0070DD16
        c.eax = c.esp + 0x18u;  // 0070DCFB lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070DCFF push eax
        c.ecx = c.esp + 0x14u;  // 0070DD00 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070DD04 push ecx
        c.ecx = c.esi;  // 0070DD05 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070DD07 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070DD0B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070DD14);  // 0070DD0F call 0x004608A0
        c.eax = R32(c.eax);  // 0070DD14 mov eax, [eax]
    }
    c.edx = R32(0x8CBE28u);  // 0070DD16 mov edx, [0x008CBE28]
    W32(c.eax + 0xCu, c.edx);  // 0070DD1C mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070DD1F mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070DD25 lea eax, [esp+0x18]
    c.ebx = 0xDF3DBDCBu;  // 0070DD29 mov ebx, 0xDF3DBDCB
    Push(c, c.eax);  // 0070DD2E push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070DD2F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070DD35 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070DD39 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070DD42);  // 0070DD3D call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070DD42 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070DD46 push ecx
    c.esi = c.eax;  // 0070DD47 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070DD49 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070DD4D push edx
    c.ecx = c.esi;  // 0070DD4E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070DD55);  // 0070DD50 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070DD55 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070DD5C jnz 0x0070DD79
        c.eax = c.esp + 0x18u;  // 0070DD5E lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070DD62 push eax
        c.ecx = c.esp + 0x14u;  // 0070DD63 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070DD67 push ecx
        c.ecx = c.esi;  // 0070DD68 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070DD6A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070DD6E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070DD77);  // 0070DD72 call 0x004608A0
        c.eax = R32(c.eax);  // 0070DD77 mov eax, [eax]
    }
    c.edx = R32(0x8CBE1Cu);  // 0070DD79 mov edx, [0x008CBE1C]
    W32(c.eax + 0xCu, c.edx);  // 0070DD7F mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 0070DD82 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070DD88 lea eax, [esp+0x18]
    c.ebx = 0x2F3544BFu;  // 0070DD8C mov ebx, 0x2F3544BF
    Push(c, c.eax);  // 0070DD91 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070DD92 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070DD98 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070DD9C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070DDA5);  // 0070DDA0 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0070DDA5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070DDA9 push ecx
    c.esi = c.eax;  // 0070DDAA mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0070DDAC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070DDB0 push edx
    c.ecx = c.esi;  // 0070DDB1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070DDB8);  // 0070DDB3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070DDB8 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070DDBF jnz 0x0070DDED
        c.eax = c.esp + 0x18u;  // 0070DDC1 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070DDC5 push eax
        c.ecx = c.esp + 0x14u;  // 0070DDC6 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070DDCA push ecx
        c.ecx = c.esi;  // 0070DDCB mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070DDCD mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070DDD1 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070DDDA);  // 0070DDD5 call 0x004608A0
        c.eax = R32(c.eax);  // 0070DDDA mov eax, [eax]
        c.edx = R32(0x8CBE10u);  // 0070DDDC mov edx, [0x008CBE10]
        c.edi = Pop(c);  // 0070DDE2 pop edi
        c.esi = Pop(c);  // 0070DDE3 pop esi
        c.ebp = Pop(c);  // 0070DDE4 pop ebp
        W32(c.eax + 0xCu, c.edx);  // 0070DDE5 mov [eax+0x0C], edx
        c.ebx = Pop(c);  // 0070DDE8 pop ebx
        c.esp = c.esp + 0x10u;  // 0070DDE9 add esp, 0x10
        return Ret(c);  // 0070DDEC ret
    }
    c.ecx = R32(0x8CBE10u);  // 0070DDED mov ecx, [0x008CBE10]
    c.edi = Pop(c);  // 0070DDF3 pop edi
    c.esi = Pop(c);  // 0070DDF4 pop esi
    c.ebp = Pop(c);  // 0070DDF5 pop ebp
    W32(c.eax + 0xCu, c.ecx);  // 0070DDF6 mov [eax+0x0C], ecx
    c.ebx = Pop(c);  // 0070DDF9 pop ebx
    c.esp = c.esp + 0x10u;  // 0070DDFA add esp, 0x10
    return Ret(c);  // 0070DDFD ret
}

// BroLvl_mons1_InitWillyJeepTable (0070E220): fills the level object's hash map (hash to value), willyjeep; the texts willyjeep; calls StringMap_Index_PROLOGUE_461120, ScriptString_SetText, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE
void BroLvl_mons1_InitWillyJeepTable(X86Context& c) {
    Push(c, c.ebp);  // 0070E220 push ebp
    c.ebp = c.esp;  // 0070E221 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0070E223 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 0070E226 sub esp, 0x10
    c.ecx = R32(0x921FDCu);  // 0070E229 mov ecx, [0x00921FDC]
    Push(c, c.ebx);  // 0070E22F push ebx
    Push(c, c.ebp);  // 0070E230 push ebp
    Push(c, c.esi);  // 0070E231 push esi
    Push(c, c.edi);  // 0070E232 push edi
    Push(c, 0x7F4948u);  // 0070E233 push 0x7F4948
    c.eax = c.esp + 0x14u;  // 0070E238 lea eax, [esp+0x14]
    c.edi = 0x3498D0u;  // 0070E23C mov edi, 0x3498D0
    Push(c, c.eax);  // 0070E241 push eax
    c.ecx = c.ecx + 0x238u;  // 0070E242 add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 0070E248 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x0070E251);  // 0070E24C call 0x00461120
    c.ecx = c.eax;  // 0070E251 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070E258);  // 0070E253 call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 0070E258 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070E25C push ecx
    c.ecx = R32(0x921FDCu);  // 0070E25D mov ecx, [0x00921FDC]
    c.ebx = 0x9B3AEB9Bu;  // 0070E263 mov ebx, 0x9B3AEB9B
    c.ecx = c.ecx + 0x19Cu;  // 0070E268 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 0070E26E mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 0070E272 mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x0070E27B);  // 0070E276 call 0x004641E0
    c.esi = c.eax;  // 0070E27B mov esi, eax
    c.edx = c.esp + 0x18u;  // 0070E27D lea edx, [esp+0x18]
    Push(c, c.edx);  // 0070E281 push edx
    c.eax = c.esp + 0x14u;  // 0070E282 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0070E286 push eax
    c.ecx = c.esi;  // 0070E287 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070E28E);  // 0070E289 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0070E28E mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 0070E292 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 0070E295 xor ebp, ebp
    if (c.eax == c.ecx) {  // 0070E299 jnz 0x0070E2B6
        c.ecx = c.esp + 0x18u;  // 0070E29B lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0070E29F push ecx
        c.edx = c.esp + 0x14u;  // 0070E2A0 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0070E2A4 push edx
        c.ecx = c.esi;  // 0070E2A5 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070E2A7 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070E2AB mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070E2B4);  // 0070E2AF call 0x004608A0
        c.eax = R32(c.eax);  // 0070E2B4 mov eax, [eax]
    }
    c.ecx = R32(0x8CC170u);  // 0070E2B6 mov ecx, [0x008CC170]
    W32(c.eax + 0xCu, c.ecx);  // 0070E2BC mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070E2BF mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070E2C5 lea edx, [esp+0x18]
    c.ebx = 0xDB2B6D68u;  // 0070E2C9 mov ebx, 0xDB2B6D68
    Push(c, c.edx);  // 0070E2CE push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070E2CF add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070E2D5 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070E2D9 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070E2E2);  // 0070E2DD call 0x004641E0
    c.esi = c.eax;  // 0070E2E2 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070E2E4 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070E2E8 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070E2E9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070E2ED push ecx
    c.ecx = c.esi;  // 0070E2EE mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070E2F5);  // 0070E2F0 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070E2F5 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070E2FC jnz 0x0070E319
        c.edx = c.esp + 0x18u;  // 0070E2FE lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070E302 push edx
        c.eax = c.esp + 0x14u;  // 0070E303 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070E307 push eax
        c.ecx = c.esi;  // 0070E308 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070E30A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070E30E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070E317);  // 0070E312 call 0x004608A0
        c.eax = R32(c.eax);  // 0070E317 mov eax, [eax]
    }
    c.ecx = R32(0x8CC17Cu);  // 0070E319 mov ecx, [0x008CC17C]
    W32(c.eax + 0xCu, c.ecx);  // 0070E31F mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070E322 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070E328 lea edx, [esp+0x18]
    c.ebx = 0xE6D306B4u;  // 0070E32C mov ebx, 0xE6D306B4
    Push(c, c.edx);  // 0070E331 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070E332 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070E338 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070E33C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070E345);  // 0070E340 call 0x004641E0
    c.esi = c.eax;  // 0070E345 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070E347 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070E34B push eax
    c.ecx = c.esp + 0x1Cu;  // 0070E34C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070E350 push ecx
    c.ecx = c.esi;  // 0070E351 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070E358);  // 0070E353 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070E358 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070E35F jnz 0x0070E37C
        c.edx = c.esp + 0x18u;  // 0070E361 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070E365 push edx
        c.eax = c.esp + 0x14u;  // 0070E366 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070E36A push eax
        c.ecx = c.esi;  // 0070E36B mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070E36D mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070E371 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070E37A);  // 0070E375 call 0x004608A0
        c.eax = R32(c.eax);  // 0070E37A mov eax, [eax]
    }
    c.ecx = R32(0x8CC188u);  // 0070E37C mov ecx, [0x008CC188]
    W32(c.eax + 0xCu, c.ecx);  // 0070E382 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070E385 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070E38B lea edx, [esp+0x18]
    c.ebx = 0x8DE93BCEu;  // 0070E38F mov ebx, 0x8DE93BCE
    Push(c, c.edx);  // 0070E394 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070E395 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070E39B mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070E39F mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070E3A8);  // 0070E3A3 call 0x004641E0
    c.esi = c.eax;  // 0070E3A8 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070E3AA lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070E3AE push eax
    c.ecx = c.esp + 0x1Cu;  // 0070E3AF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070E3B3 push ecx
    c.ecx = c.esi;  // 0070E3B4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070E3BB);  // 0070E3B6 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070E3BB mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070E3C2 jnz 0x0070E3DF
        c.edx = c.esp + 0x18u;  // 0070E3C4 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070E3C8 push edx
        c.eax = c.esp + 0x14u;  // 0070E3C9 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070E3CD push eax
        c.ecx = c.esi;  // 0070E3CE mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070E3D0 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070E3D4 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070E3DD);  // 0070E3D8 call 0x004608A0
        c.eax = R32(c.eax);  // 0070E3DD mov eax, [eax]
    }
    c.ecx = R32(0x8CD4DCu);  // 0070E3DF mov ecx, [0x008CD4DC]
    W32(c.eax + 0xCu, c.ecx);  // 0070E3E5 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070E3E8 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070E3EE lea edx, [esp+0x18]
    c.ebx = 0x8DE93BD0u;  // 0070E3F2 mov ebx, 0x8DE93BD0
    Push(c, c.edx);  // 0070E3F7 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070E3F8 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070E3FE mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070E402 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070E40B);  // 0070E406 call 0x004641E0
    c.esi = c.eax;  // 0070E40B mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070E40D lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070E411 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070E412 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070E416 push ecx
    c.ecx = c.esi;  // 0070E417 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070E41E);  // 0070E419 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070E41E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070E425 jnz 0x0070E442
        c.edx = c.esp + 0x18u;  // 0070E427 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070E42B push edx
        c.eax = c.esp + 0x14u;  // 0070E42C lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070E430 push eax
        c.ecx = c.esi;  // 0070E431 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070E433 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070E437 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070E440);  // 0070E43B call 0x004608A0
        c.eax = R32(c.eax);  // 0070E440 mov eax, [eax]
    }
    c.ecx = R32(0x8CC1DCu);  // 0070E442 mov ecx, [0x008CC1DC]
    W32(c.eax + 0xCu, c.ecx);  // 0070E448 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070E44B mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070E451 lea edx, [esp+0x18]
    c.ebx = 0x8DE82FCEu;  // 0070E455 mov ebx, 0x8DE82FCE
    Push(c, c.edx);  // 0070E45A push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070E45B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070E461 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070E465 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070E46E);  // 0070E469 call 0x004641E0
    c.esi = c.eax;  // 0070E46E mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070E470 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070E474 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070E475 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070E479 push ecx
    c.ecx = c.esi;  // 0070E47A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070E481);  // 0070E47C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070E481 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070E488 jnz 0x0070E4A5
        c.edx = c.esp + 0x18u;  // 0070E48A lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070E48E push edx
        c.eax = c.esp + 0x14u;  // 0070E48F lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070E493 push eax
        c.ecx = c.esi;  // 0070E494 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070E496 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070E49A mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070E4A3);  // 0070E49E call 0x004608A0
        c.eax = R32(c.eax);  // 0070E4A3 mov eax, [eax]
    }
    c.ecx = R32(0x8CC1C4u);  // 0070E4A5 mov ecx, [0x008CC1C4]
    W32(c.eax + 0xCu, c.ecx);  // 0070E4AB mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070E4AE mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070E4B4 lea edx, [esp+0x18]
    c.ebx = 0x8DE82FD0u;  // 0070E4B8 mov ebx, 0x8DE82FD0
    Push(c, c.edx);  // 0070E4BD push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070E4BE add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070E4C4 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070E4C8 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070E4D1);  // 0070E4CC call 0x004641E0
    c.esi = c.eax;  // 0070E4D1 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070E4D3 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070E4D7 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070E4D8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070E4DC push ecx
    c.ecx = c.esi;  // 0070E4DD mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070E4E4);  // 0070E4DF call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070E4E4 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070E4EB jnz 0x0070E508
        c.edx = c.esp + 0x18u;  // 0070E4ED lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070E4F1 push edx
        c.eax = c.esp + 0x14u;  // 0070E4F2 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070E4F6 push eax
        c.ecx = c.esi;  // 0070E4F7 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070E4F9 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070E4FD mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070E506);  // 0070E501 call 0x004608A0
        c.eax = R32(c.eax);  // 0070E506 mov eax, [eax]
    }
    c.ecx = R32(0x8CC1D0u);  // 0070E508 mov ecx, [0x008CC1D0]
    W32(c.eax + 0xCu, c.ecx);  // 0070E50E mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070E511 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070E517 lea edx, [esp+0x18]
    c.ebx = 0xBDAA5C1Bu;  // 0070E51B mov ebx, 0xBDAA5C1B
    Push(c, c.edx);  // 0070E520 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070E521 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070E527 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070E52B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070E534);  // 0070E52F call 0x004641E0
    c.esi = c.eax;  // 0070E534 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070E536 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070E53A push eax
    c.ecx = c.esp + 0x1Cu;  // 0070E53B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070E53F push ecx
    c.ecx = c.esi;  // 0070E540 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070E547);  // 0070E542 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070E547 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070E54E jnz 0x0070E56B
        c.edx = c.esp + 0x18u;  // 0070E550 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070E554 push edx
        c.eax = c.esp + 0x14u;  // 0070E555 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070E559 push eax
        c.ecx = c.esi;  // 0070E55A mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070E55C mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070E560 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070E569);  // 0070E564 call 0x004608A0
        c.eax = R32(c.eax);  // 0070E569 mov eax, [eax]
    }
    c.ecx = R32(0x8CC1A0u);  // 0070E56B mov ecx, [0x008CC1A0]
    W32(c.eax + 0xCu, c.ecx);  // 0070E571 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070E574 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070E57A lea edx, [esp+0x18]
    c.ebx = 0x555537BDu;  // 0070E57E mov ebx, 0x555537BD
    Push(c, c.edx);  // 0070E583 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070E584 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070E58A mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070E58E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070E597);  // 0070E592 call 0x004641E0
    c.esi = c.eax;  // 0070E597 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070E599 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070E59D push eax
    c.ecx = c.esp + 0x1Cu;  // 0070E59E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070E5A2 push ecx
    c.ecx = c.esi;  // 0070E5A3 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070E5AA);  // 0070E5A5 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070E5AA mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070E5B1 jnz 0x0070E5CE
        c.edx = c.esp + 0x18u;  // 0070E5B3 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070E5B7 push edx
        c.eax = c.esp + 0x14u;  // 0070E5B8 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070E5BC push eax
        c.ecx = c.esi;  // 0070E5BD mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070E5BF mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070E5C3 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070E5CC);  // 0070E5C7 call 0x004608A0
        c.eax = R32(c.eax);  // 0070E5CC mov eax, [eax]
    }
    c.ecx = R32(0x8CC134u);  // 0070E5CE mov ecx, [0x008CC134]
    W32(c.eax + 0xCu, c.ecx);  // 0070E5D4 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070E5D7 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070E5DD lea edx, [esp+0x18]
    c.ebx = 0xEC431567u;  // 0070E5E1 mov ebx, 0xEC431567
    Push(c, c.edx);  // 0070E5E6 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070E5E7 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070E5ED mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070E5F1 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070E5FA);  // 0070E5F5 call 0x004641E0
    c.esi = c.eax;  // 0070E5FA mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070E5FC lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070E600 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070E601 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070E605 push ecx
    c.ecx = c.esi;  // 0070E606 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070E60D);  // 0070E608 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070E60D mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070E614 jnz 0x0070E631
        c.edx = c.esp + 0x18u;  // 0070E616 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070E61A push edx
        c.eax = c.esp + 0x14u;  // 0070E61B lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070E61F push eax
        c.ecx = c.esi;  // 0070E620 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070E622 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070E626 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070E62F);  // 0070E62A call 0x004608A0
        c.eax = R32(c.eax);  // 0070E62F mov eax, [eax]
    }
    c.ecx = R32(0x8CC140u);  // 0070E631 mov ecx, [0x008CC140]
    W32(c.eax + 0xCu, c.ecx);  // 0070E637 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070E63A mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070E640 lea edx, [esp+0x18]
    c.ebx = 0x555537BEu;  // 0070E644 mov ebx, 0x555537BE
    Push(c, c.edx);  // 0070E649 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070E64A add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070E650 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070E654 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070E65D);  // 0070E658 call 0x004641E0
    c.esi = c.eax;  // 0070E65D mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070E65F lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070E663 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070E664 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070E668 push ecx
    c.ecx = c.esi;  // 0070E669 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070E670);  // 0070E66B call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070E670 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070E677 jnz 0x0070E694
        c.edx = c.esp + 0x18u;  // 0070E679 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070E67D push edx
        c.eax = c.esp + 0x14u;  // 0070E67E lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070E682 push eax
        c.ecx = c.esi;  // 0070E683 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070E685 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070E689 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070E692);  // 0070E68D call 0x004608A0
        c.eax = R32(c.eax);  // 0070E692 mov eax, [eax]
    }
    c.ecx = R32(0x8CC14Cu);  // 0070E694 mov ecx, [0x008CC14C]
    W32(c.eax + 0xCu, c.ecx);  // 0070E69A mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070E69D mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070E6A3 lea edx, [esp+0x18]
    c.ebx = 0x555537BFu;  // 0070E6A7 mov ebx, 0x555537BF
    Push(c, c.edx);  // 0070E6AC push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070E6AD add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070E6B3 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070E6B7 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070E6C0);  // 0070E6BB call 0x004641E0
    c.esi = c.eax;  // 0070E6C0 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070E6C2 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070E6C6 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070E6C7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070E6CB push ecx
    c.ecx = c.esi;  // 0070E6CC mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070E6D3);  // 0070E6CE call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070E6D3 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070E6DA jnz 0x0070E6F7
        c.edx = c.esp + 0x18u;  // 0070E6DC lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070E6E0 push edx
        c.eax = c.esp + 0x14u;  // 0070E6E1 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070E6E5 push eax
        c.ecx = c.esi;  // 0070E6E6 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070E6E8 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070E6EC mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070E6F5);  // 0070E6F0 call 0x004608A0
        c.eax = R32(c.eax);  // 0070E6F5 mov eax, [eax]
    }
    c.ecx = R32(0x8CC158u);  // 0070E6F7 mov ecx, [0x008CC158]
    W32(c.eax + 0xCu, c.ecx);  // 0070E6FD mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070E700 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070E706 lea edx, [esp+0x18]
    c.ebx = 0xEE5E0B8Au;  // 0070E70A mov ebx, 0xEE5E0B8A
    Push(c, c.edx);  // 0070E70F push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070E710 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070E716 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070E71A mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070E723);  // 0070E71E call 0x004641E0
    c.esi = c.eax;  // 0070E723 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070E725 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070E729 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070E72A lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070E72E push ecx
    c.ecx = c.esi;  // 0070E72F mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070E736);  // 0070E731 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070E736 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070E73D jnz 0x0070E75A
        c.edx = c.esp + 0x18u;  // 0070E73F lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070E743 push edx
        c.eax = c.esp + 0x14u;  // 0070E744 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070E748 push eax
        c.ecx = c.esi;  // 0070E749 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070E74B mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070E74F mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070E758);  // 0070E753 call 0x004608A0
        c.eax = R32(c.eax);  // 0070E758 mov eax, [eax]
    }
    c.ecx = R32(0x8CC164u);  // 0070E75A mov ecx, [0x008CC164]
    W32(c.eax + 0xCu, c.ecx);  // 0070E760 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070E763 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070E769 lea edx, [esp+0x18]
    c.ebx = 0xEB4C5883u;  // 0070E76D mov ebx, 0xEB4C5883
    Push(c, c.edx);  // 0070E772 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070E773 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070E779 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070E77D mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070E786);  // 0070E781 call 0x004641E0
    c.esi = c.eax;  // 0070E786 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070E788 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070E78C push eax
    c.ecx = c.esp + 0x1Cu;  // 0070E78D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070E791 push ecx
    c.ecx = c.esi;  // 0070E792 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070E799);  // 0070E794 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070E799 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070E7A0 jnz 0x0070E7BD
        c.edx = c.esp + 0x18u;  // 0070E7A2 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070E7A6 push edx
        c.eax = c.esp + 0x14u;  // 0070E7A7 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070E7AB push eax
        c.ecx = c.esi;  // 0070E7AC mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070E7AE mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070E7B2 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070E7BB);  // 0070E7B6 call 0x004608A0
        c.eax = R32(c.eax);  // 0070E7BB mov eax, [eax]
    }
    c.ecx = R32(0x8CC1ACu);  // 0070E7BD mov ecx, [0x008CC1AC]
    W32(c.eax + 0xCu, c.ecx);  // 0070E7C3 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070E7C6 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070E7CC lea edx, [esp+0x18]
    c.ebx = 0x8DEAAFCEu;  // 0070E7D0 mov ebx, 0x8DEAAFCE
    Push(c, c.edx);  // 0070E7D5 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070E7D6 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070E7DC mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070E7E0 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070E7E9);  // 0070E7E4 call 0x004641E0
    c.esi = c.eax;  // 0070E7E9 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070E7EB lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070E7EF push eax
    c.ecx = c.esp + 0x1Cu;  // 0070E7F0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070E7F4 push ecx
    c.ecx = c.esi;  // 0070E7F5 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070E7FC);  // 0070E7F7 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070E7FC mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070E803 jnz 0x0070E820
        c.edx = c.esp + 0x18u;  // 0070E805 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070E809 push edx
        c.eax = c.esp + 0x14u;  // 0070E80A lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070E80E push eax
        c.ecx = c.esi;  // 0070E80F mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070E811 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070E815 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070E81E);  // 0070E819 call 0x004608A0
        c.eax = R32(c.eax);  // 0070E81E mov eax, [eax]
    }
    c.ecx = R32(0x8CC1E8u);  // 0070E820 mov ecx, [0x008CC1E8]
    W32(c.eax + 0xCu, c.ecx);  // 0070E826 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070E829 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070E82F lea edx, [esp+0x18]
    c.ebx = 0x8DEADCD0u;  // 0070E833 mov ebx, 0x8DEADCD0
    Push(c, c.edx);  // 0070E838 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070E839 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070E83F mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070E843 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070E84C);  // 0070E847 call 0x004641E0
    c.esi = c.eax;  // 0070E84C mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070E84E lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070E852 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070E853 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070E857 push ecx
    c.ecx = c.esi;  // 0070E858 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070E85F);  // 0070E85A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070E85F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070E866 jnz 0x0070E883
        c.edx = c.esp + 0x18u;  // 0070E868 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070E86C push edx
        c.eax = c.esp + 0x14u;  // 0070E86D lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070E871 push eax
        c.ecx = c.esi;  // 0070E872 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070E874 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070E878 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070E881);  // 0070E87C call 0x004608A0
        c.eax = R32(c.eax);  // 0070E881 mov eax, [eax]
    }
    c.ecx = R32(0x8CC1F4u);  // 0070E883 mov ecx, [0x008CC1F4]
    W32(c.eax + 0xCu, c.ecx);  // 0070E889 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070E88C mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070E892 lea edx, [esp+0x18]
    c.ebx = 0x70B8A34u;  // 0070E896 mov ebx, 0x70B8A34
    Push(c, c.edx);  // 0070E89B push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070E89C add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070E8A2 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070E8A6 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070E8AF);  // 0070E8AA call 0x004641E0
    c.esi = c.eax;  // 0070E8AF mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070E8B1 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070E8B5 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070E8B6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070E8BA push ecx
    c.ecx = c.esi;  // 0070E8BB mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070E8C2);  // 0070E8BD call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070E8C2 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070E8C9 jnz 0x0070E8E6
        c.edx = c.esp + 0x18u;  // 0070E8CB lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070E8CF push edx
        c.eax = c.esp + 0x14u;  // 0070E8D0 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070E8D4 push eax
        c.ecx = c.esi;  // 0070E8D5 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070E8D7 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070E8DB mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070E8E4);  // 0070E8DF call 0x004608A0
        c.eax = R32(c.eax);  // 0070E8E4 mov eax, [eax]
    }
    c.ecx = R32(0x8CC200u);  // 0070E8E6 mov ecx, [0x008CC200]
    W32(c.eax + 0xCu, c.ecx);  // 0070E8EC mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070E8EF mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070E8F5 lea edx, [esp+0x18]
    c.ebx = 0x385D90u;  // 0070E8F9 mov ebx, 0x385D90
    Push(c, c.edx);  // 0070E8FE push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070E8FF add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070E905 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070E909 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070E912);  // 0070E90D call 0x004641E0
    c.esi = c.eax;  // 0070E912 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070E914 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070E918 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070E919 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070E91D push ecx
    c.ecx = c.esi;  // 0070E91E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070E925);  // 0070E920 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070E925 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070E92C jnz 0x0070E949
        c.edx = c.esp + 0x18u;  // 0070E92E lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070E932 push edx
        c.eax = c.esp + 0x14u;  // 0070E933 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070E937 push eax
        c.ecx = c.esi;  // 0070E938 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070E93A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070E93E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070E947);  // 0070E942 call 0x004608A0
        c.eax = R32(c.eax);  // 0070E947 mov eax, [eax]
    }
    c.ecx = R32(0x8CC20Cu);  // 0070E949 mov ecx, [0x008CC20C]
    W32(c.eax + 0xCu, c.ecx);  // 0070E94F mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070E952 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070E958 lea edx, [esp+0x18]
    c.ebx = 0xF904205Cu;  // 0070E95C mov ebx, 0xF904205C
    Push(c, c.edx);  // 0070E961 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070E962 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070E968 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070E96C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070E975);  // 0070E970 call 0x004641E0
    c.esi = c.eax;  // 0070E975 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070E977 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070E97B push eax
    c.ecx = c.esp + 0x1Cu;  // 0070E97C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070E980 push ecx
    c.ecx = c.esi;  // 0070E981 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070E988);  // 0070E983 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070E988 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070E98F jnz 0x0070E9AC
        c.edx = c.esp + 0x18u;  // 0070E991 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070E995 push edx
        c.eax = c.esp + 0x14u;  // 0070E996 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070E99A push eax
        c.ecx = c.esi;  // 0070E99B mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070E99D mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070E9A1 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070E9AA);  // 0070E9A5 call 0x004608A0
        c.eax = R32(c.eax);  // 0070E9AA mov eax, [eax]
    }
    c.ecx = R32(0x8CC1B8u);  // 0070E9AC mov ecx, [0x008CC1B8]
    W32(c.eax + 0xCu, c.ecx);  // 0070E9B2 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070E9B5 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070E9BB lea edx, [esp+0x18]
    c.ebx = 0x6E548578u;  // 0070E9BF mov ebx, 0x6E548578
    Push(c, c.edx);  // 0070E9C4 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070E9C5 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070E9CB mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070E9CF mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070E9D8);  // 0070E9D3 call 0x004641E0
    c.esi = c.eax;  // 0070E9D8 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070E9DA lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070E9DE push eax
    c.ecx = c.esp + 0x1Cu;  // 0070E9DF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070E9E3 push ecx
    c.ecx = c.esi;  // 0070E9E4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070E9EB);  // 0070E9E6 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070E9EB mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070E9F2 jnz 0x0070EA20
        c.edx = c.esp + 0x18u;  // 0070E9F4 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070E9F8 push edx
        c.eax = c.esp + 0x14u;  // 0070E9F9 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070E9FD push eax
        c.ecx = c.esi;  // 0070E9FE mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070EA00 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070EA04 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070EA0D);  // 0070EA08 call 0x004608A0
        c.eax = R32(c.eax);  // 0070EA0D mov eax, [eax]
        c.ecx = R32(0x8CC194u);  // 0070EA0F mov ecx, [0x008CC194]
        W32(c.eax + 0xCu, c.ecx);  // 0070EA15 mov [eax+0x0C], ecx
        c.edi = Pop(c);  // 0070EA18 pop edi
        c.esi = Pop(c);  // 0070EA19 pop esi
        c.ebp = Pop(c);  // 0070EA1A pop ebp
        c.ebx = Pop(c);  // 0070EA1B pop ebx
        c.esp = c.ebp;  // 0070EA1C mov esp, ebp
        c.ebp = Pop(c);  // 0070EA1E pop ebp
        return Ret(c);  // 0070EA1F ret
    }
    c.edx = R32(0x8CC194u);  // 0070EA20 mov edx, [0x008CC194]
    c.edi = Pop(c);  // 0070EA26 pop edi
    W32(c.eax + 0xCu, c.edx);  // 0070EA27 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 0070EA2A pop esi
    c.ebp = Pop(c);  // 0070EA2B pop ebp
    c.ebx = Pop(c);  // 0070EA2C pop ebx
    c.esp = c.ebp;  // 0070EA2D mov esp, ebp
    c.ebp = Pop(c);  // 0070EA2F pop ebp
    return Ret(c);  // 0070EA30 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006D6BF0) { decomp::BroLvl_mons1_CallScriptSlotsE30(ctx); }
DECOMP_FUNC(006EA520) { decomp::BroLvl_mons1_DebugSquadRadius(ctx); }
DECOMP_FUNC(006EA689) { decomp::BroLvl_mons1_DebugSquadRadiusTail(ctx); }
DECOMP_FUNC(0070A3D0) { decomp::BroLvl_mons1_InitJeepGunnerTable(ctx); }
DECOMP_FUNC(0070AD70) { decomp::BroLvl_mons1_InitJeepPassengerTable(ctx); }
DECOMP_FUNC(0070B8C0) { decomp::BroLvl_mons1_InitDriverSorryTable(ctx); }
DECOMP_FUNC(0070BF50) { decomp::BroLvl_mons1_InitLevelHashTable(ctx); }
DECOMP_FUNC(0070D7D0) { decomp::BroLvl_mons1_SetupDrones_2(ctx); }
DECOMP_FUNC(0070E220) { decomp::BroLvl_mons1_InitWillyJeepTable(ctx); }
