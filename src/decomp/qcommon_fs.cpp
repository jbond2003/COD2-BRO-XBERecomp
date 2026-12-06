// The common engine's byte order helpers (the Xbox's little-endian "no swap" ones), the double-byte character sets'
// lead and trail byte tests the localized text uses (Korean KSC 5601, Japanese Shift-JIS, Chinese Big5 and GB 2312),
// two small constructors, a pak's top zone and its zone by key, the int hash map's lookup of a value, a vector
// scaled, a direction's byte, a string cleaned to lower case and a value taken out of a pointer array.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

// al set to 1 or 0, the rest of eax kept (the game's mov al / xor al)
uint32_t SetAl(uint32_t eax, bool v) { return (eax & ~0xFFu) | (v ? 1u : 0u); }

}  // namespace

// Loc_IsKsc5601Punct: a KSC 5601 punctuation character (0xa1a1 to 0xa1ad)
bool Loc_IsKsc5601Punct(uint32_t c) { return c > 0xA1A0 && c < 0xA1AE; }

// Loc_IsShiftJisPunct: a Shift-JIS punctuation character (0x8140 to 0x8151)
bool Loc_IsShiftJisPunct(uint32_t c) { return c >= 0x8140 && c < 0x8152; }

// Loc_IsBig5Punct: a Big5 punctuation character (0xa140 to 0xa153)
bool Loc_IsBig5Punct(uint32_t c) { return c >= 0xA140 && c < 0xA154; }

// Loc_IsKsc5601Char: a KSC 5601 Hangul pair: lead 0xb0 to 0xc8, trail 0xa1 to 0xfe
bool Loc_IsKsc5601Char(uint8_t lead, uint8_t trail) {
    return lead >= 0xB0 && lead <= 0xC8 && trail > 0xA0 && trail < 0xFF;
}

// Loc_IsShiftJisChar: a Shift-JIS pair: lead 0x81 to 0x9f or 0xe0 to 0xef, trail 0x40 to 0x7e or 0x80 to 0xfc
bool Loc_IsShiftJisChar(uint8_t lead, uint8_t trail) {
    if (!((lead >= 0x81 && lead <= 0x9F) || (lead >= 0xE0 && lead <= 0xEF))) return false;
    return (trail >= 0x40 && trail <= 0x7E) || (trail >= 0x80 && trail <= 0xFC);
}

// Loc_IsBig5Char: a Big5 pair (the character's high byte the lead): lead 0xa1 to 0xc6 or 0xc9 to 0xf9, trail 0x40
// to 0x7e or 0xa1 to 0xfe
bool Loc_IsBig5Char(uint32_t c) {
    const uint8_t lead = uint8_t(c >> 8), trail = uint8_t(c);
    if (!((lead >= 0xA1 && lead <= 0xC6) || (lead >= 0xC9 && lead <= 0xF9))) return false;
    return (trail >= 0x40 && trail <= 0x7E) || (trail >= 0xA1 && trail <= 0xFE);
}

// Loc_IsGb2312Char: a GB 2312 pair (the character's high byte the lead): lead 0xa1 to 0xf7, trail 0xa1 to 0xfe
bool Loc_IsGb2312Char(uint32_t c) {
    const uint8_t lead = uint8_t(c >> 8), trail = uint8_t(c);
    return lead >= 0xA1 && lead <= 0xF7 && trail > 0xA0 && trail < 0xFF;
}

}  // namespace decomp

using decomp::Arg;

// LongNoSwap: the int on the stack, as it is
DECOMP_FUNC(002A9770) {
    ctx.eax = Arg(ctx, 0);
    decomp::ReturnCdecl(ctx);
}

// ShortNoSwap: the short on the stack, as it is, into ax (the rest of eax kept)
DECOMP_FUNC(002A97B0) {
    ctx.eax = (ctx.eax & 0xFFFF0000u) | (Arg(ctx, 0) & 0xFFFFu);
    decomp::ReturnCdecl(ctx);
}

// Long64NoSwap: the 64-bit int on the stack, as it is, in edx:eax
DECOMP_FUNC(002A9700) {
    ctx.eax = Arg(ctx, 0);
    ctx.edx = Arg(ctx, 1);
    decomp::ReturnCdecl(ctx);
}

// the character in eax; the answer in al
DECOMP_FUNC(002A8B40) {
    ctx.eax = decomp::SetAl(ctx.eax, decomp::Loc_IsKsc5601Punct(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// the character in eax; the answer in al
DECOMP_FUNC(002A8B80) {
    ctx.eax = decomp::SetAl(ctx.eax, decomp::Loc_IsShiftJisPunct(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// the character in eax; the answer in al
DECOMP_FUNC(002A8BD0) {
    ctx.eax = decomp::SetAl(ctx.eax, decomp::Loc_IsBig5Punct(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// the lead byte in al, the trail byte in cl; 1 or 0 in eax
DECOMP_FUNC(002A8C20) {
    ctx.eax = decomp::Loc_IsKsc5601Char(uint8_t(ctx.eax), uint8_t(ctx.ecx)) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the lead byte in al, the trail byte in cl; the answer in al
DECOMP_FUNC(002A8BA0) {
    ctx.eax = decomp::SetAl(ctx.eax, decomp::Loc_IsShiftJisChar(uint8_t(ctx.eax), uint8_t(ctx.ecx)));
    decomp::ReturnCdecl(ctx);
}

// the character in ecx; the answer in al, eax's upper bytes from ecx shifted right by 8
DECOMP_FUNC(002A8BF0) {
    ctx.eax = decomp::SetAl(ctx.ecx >> 8, decomp::Loc_IsBig5Char(ctx.ecx));
    decomp::ReturnCdecl(ctx);
}

// the character in ecx; 1 or 0 in eax
DECOMP_FUNC(002AFA40) {
    ctx.eax = decomp::Loc_IsGb2312Char(ctx.ecx) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}
