// ui/movie_vid: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_000CBA30 (000CBA30): not in the symbol list
void Func_000CBA30(X86Context& c) {
    c.eax = R32(c.eax);  // 000CBA30 mov eax, [eax]
    return Ret(c);  // 000CBA32 ret
}

// Func_000D0920 (000D0920): not in the symbol list
void Func_000D0920(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000D0920 mov ecx, [esp+0x04]
    { uint32_t ea = (uint32_t)(0x8C02C8u); c.mm[0] &= kernel::G<uint64_t>(ea); }  // 000D0924 pand mm0, [0x008C02C8]
    { uint32_t ea = (uint32_t)(0x8C02C0u); c.mm[1] &= kernel::G<uint64_t>(ea); }  // 000D092B pand mm1, [0x008C02C0]
    { uint32_t ea = (uint32_t)(0x8C02C8u); c.mm[2] &= kernel::G<uint64_t>(ea); }  // 000D0932 pand mm2, [0x008C02C8]
    c.mm[3] = 0;  // pxor mm3, mm3
    { uint64_t n = 3ull; c.mm[2] = n >= 64 ? 0 : c.mm[2] >> n; }  // 000D093C psrlq mm2, 0x03
    { c.mm[7] = c.mm[1]; }  // 000D0940 movq mm7, mm1
    { c.mm[4] = c.mm[2]; }  // 000D0943 movq mm4, mm2
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[1], y = c.mm[3]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 0 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 0 + i * 1, 1); } std::memcpy(&c.mm[1], r, 8); }  // 000D0946 punpcklbw mm1, mm3
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[2], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 0 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 0 + i * 1, 1); } std::memcpy(&c.mm[2], r, 8); }  // 000D0949 punpcklbw mm2, mm0
    { uint64_t n = 3ull; c.mm[1] = n >= 64 ? 0 : c.mm[1] << n; }  // 000D094C psllq mm1, 0x03
    { c.mm[2] |= c.mm[1]; }  // 000D0950 por mm2, mm1
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<uint64_t>(ea) = c.mm[2]; }  // 000D0953 movntq [ecx], mm2
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[7], y = c.mm[3]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 4 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 4 + i * 1, 1); } std::memcpy(&c.mm[7], r, 8); }  // 000D0956 punpckhbw mm7, mm3
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[4], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 4 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 4 + i * 1, 1); } std::memcpy(&c.mm[4], r, 8); }  // 000D0959 punpckhbw mm4, mm0
    { uint64_t n = 3ull; c.mm[7] = n >= 64 ? 0 : c.mm[7] << n; }  // 000D095C psllq mm7, 0x03
    { c.mm[4] |= c.mm[7]; }  // 000D0960 por mm4, mm7
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); kernel::G<uint64_t>(ea) = c.mm[4]; }  // 000D0963 movntq [ecx+0x08], mm4
    return Ret(c);  // 000D0967 ret
}

// Func_000D0970 (000D0970): not in the symbol list
void Func_000D0970(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000D0970 mov ecx, [esp+0x04]
    c.mm[5] = 0;  // pxor mm5, mm5
    { c.mm[6] = c.mm[2]; }  // 000D0977 movq mm6, mm2
    { c.mm[7] = c.mm[0]; }  // 000D097A movq mm7, mm0
    { c.mm[3] = c.mm[2]; }  // 000D097D movq mm3, mm2
    { c.mm[4] = c.mm[0]; }  // 000D0980 movq mm4, mm0
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[6], y = c.mm[1]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 0 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 0 + i * 1, 1); } std::memcpy(&c.mm[6], r, 8); }  // 000D0983 punpcklbw mm6, mm1
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[7], y = c.mm[5]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 0 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 0 + i * 1, 1); } std::memcpy(&c.mm[7], r, 8); }  // 000D0986 punpcklbw mm7, mm5
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[6], y = c.mm[7]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 2; i++) { std::memcpy(r + i * 4, a + 0 + i * 2, 2); std::memcpy(r + i * 4 + 2, b + 0 + i * 2, 2); } std::memcpy(&c.mm[6], r, 8); }  // 000D0989 punpcklwd mm6, mm7
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<uint64_t>(ea) = c.mm[6]; }  // 000D098C movntq [ecx], mm6
    { c.mm[6] = c.mm[2]; }  // 000D098F movq mm6, mm2
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[6], y = c.mm[1]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 0 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 0 + i * 1, 1); } std::memcpy(&c.mm[6], r, 8); }  // 000D0992 punpcklbw mm6, mm1
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[6], y = c.mm[7]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 2; i++) { std::memcpy(r + i * 4, a + 4 + i * 2, 2); std::memcpy(r + i * 4 + 2, b + 4 + i * 2, 2); } std::memcpy(&c.mm[6], r, 8); }  // 000D0995 punpckhwd mm6, mm7
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); kernel::G<uint64_t>(ea) = c.mm[6]; }  // 000D0998 movntq [ecx+0x08], mm6
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[3], y = c.mm[1]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 4 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 4 + i * 1, 1); } std::memcpy(&c.mm[3], r, 8); }  // 000D099C punpckhbw mm3, mm1
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[4], y = c.mm[5]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 4 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 4 + i * 1, 1); } std::memcpy(&c.mm[4], r, 8); }  // 000D099F punpckhbw mm4, mm5
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[3], y = c.mm[4]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 2; i++) { std::memcpy(r + i * 4, a + 0 + i * 2, 2); std::memcpy(r + i * 4 + 2, b + 0 + i * 2, 2); } std::memcpy(&c.mm[3], r, 8); }  // 000D09A2 punpcklwd mm3, mm4
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); kernel::G<uint64_t>(ea) = c.mm[3]; }  // 000D09A5 movntq [ecx+0x10], mm3
    { c.mm[3] = c.mm[2]; }  // 000D09A9 movq mm3, mm2
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[3], y = c.mm[1]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 4 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 4 + i * 1, 1); } std::memcpy(&c.mm[3], r, 8); }  // 000D09AC punpckhbw mm3, mm1
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[3], y = c.mm[4]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 2; i++) { std::memcpy(r + i * 4, a + 4 + i * 2, 2); std::memcpy(r + i * 4 + 2, b + 4 + i * 2, 2); } std::memcpy(&c.mm[3], r, 8); }  // 000D09AF punpckhwd mm3, mm4
    { uint32_t ea = (uint32_t)(c.ecx + 0x18u); kernel::G<uint64_t>(ea) = c.mm[3]; }  // 000D09B2 movntq [ecx+0x18], mm3
    return Ret(c);  // 000D09B6 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000CBA30) { decomp::exact::Func_000CBA30(ctx); }
DECOMP_FUNC(000D0920) { decomp::exact::Func_000D0920(ctx); }
DECOMP_FUNC(000D0970) { decomp::exact::Func_000D0970(ctx); }
