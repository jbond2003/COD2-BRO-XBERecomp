// The renderer's text helpers: fonts found by name, text drawn with a shadow, button tokens in a string, the text
// cursor's tokens, a font file's integer keys and the formatted list text, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A font name is held as the game's short string: 31 characters and its length in the last byte (+0x1f).
#include "decomp/decomp.h"

#include <utility>

namespace decomp {
namespace {

constexpr uint32_t kFtol = 0x001F0BF4;         // _ftol (the x87 top popped into eax)
constexpr uint32_t kStrncpy = 0x001EED80;      // strncpy
constexpr uint32_t kStrchr = 0x001EF5E0;       // strchr
constexpr uint32_t kIsSpace = 0x001EEFA0;      // isspace
constexpr uint32_t kStrtol = 0x001F0ECF;       // strtol
constexpr uint32_t kVsprintf = 0x001EEA95;     // vsprintf
constexpr uint32_t kStricmp = 0x001F1443;      // stricmp
constexpr uint32_t kListAddText = 0x000661C0;  // nglListAddText
constexpr uint32_t kFonts = 0x0095F7E8;        // the renderer's eight fonts (0x20 bytes each, the name first)
constexpr uint32_t kFontHandles = 0x0095F8D4;  // their ngl fonts

// x times 255 (0x83eb8c) at the x87's precision, truncated by _ftol
uint32_t Byte255(float x) {
    x87_push(*t_ctx, X87(double(x) * double(g(0x0083EB8C))));
    return Call(kFtol, {});
}

}  // namespace

// R_FindFont: the index of the font with this name (eax), 8 when none has it. With strip set the name is cut at its
// first '.' (the short string's substring 0x443e0, whose length goes through the strip argument's own slot)
uint32_t R_FindFont(uint32_t name, uint32_t strip_slot) {
    GuestArray<uint32_t, 0x14> frame({});
    const uint32_t len_slot = frame.addr(), buf = frame.addr() + 4, sub = frame.addr() + 0x24;
    Call(0x000442E0, {buf, len_slot, 0x1F, name});  // the short string from the name
    at<uint8_t>(buf, 0x1F) = at<uint8_t>(len_slot, 0);
    if (at<uint8_t>(strip_slot, 0)) {
        const uint32_t len = at<uint8_t>(buf, 0x1F);
        uint32_t dot = 0;
        while (dot < len && at<uint8_t>(buf, dot) != '.') dot++;
        if (dot < len && dot != 0xFFFFFFFF) {
            at<uint8_t>(sub, 0x1F) = 0;
            at<uint8_t>(sub, 0) = 0;
            Call(0x000443E0, {sub, strip_slot, buf, 0, dot, 0x1F});
            at<uint8_t>(sub, 0x1F) = at<uint8_t>(strip_slot, 0);
            for (uint32_t i = 0; i < 0x20; i += 4) at<uint32_t>(buf, i) = at<uint32_t>(sub, i);
        }
    }
    for (uint32_t i = 0; i < 8; i++)
        if (Call(kStricmp, {buf, kFonts + i * 0x20}) == 0) return i;
    return 8;
}

// R_DrawTextWithShadow: text at (x, y) in the default font (0x82d248; none for fonts 7 and 8), first black with the
// colour's alpha, then in the colour (eax, r g b a floats), each byte the colour times 255 through _ftol. The x
// position as a float goes through the y argument's slot, as the game's code leaves it there
uint32_t R_DrawTextWithShadow(uint32_t color, uint32_t args) {
    GuestArray<uint32_t, 1> no_strip({0});
    const uint32_t font_index = R_FindFont(0x0082D248, no_strip.addr());
    const uint32_t font = (font_index == 7 || font_index == 8) ? 0 : title_global<uint32_t>(kFontHandles + font_index * 4);
    const uint32_t text = at<uint32_t>(args, 0), size = at<uint32_t>(args, 0x10), style = at<uint32_t>(args, 0xC);
    const uint32_t fy = Bits(float(int32_t(at<uint32_t>(args, 8))));
    const uint32_t fx = Bits(float(int32_t(at<uint32_t>(args, 4))));
    at<uint32_t>(args, 8) = fx;
    const float r = at<float>(color, 0), gr = at<float>(color, 4), b = at<float>(color, 8), a = at<float>(color, 0xC);
    const uint32_t shadow = Byte255(a) << 24;
    Call(kListAddText, {font, text, fx, fy, style, shadow, size, size});
    uint32_t c = Byte255(a) << 8;
    c = (c | Byte255(r)) << 8;
    c = (c | Byte255(gr)) << 8;
    c |= Byte255(b);
    return Call(kListAddText, {font, text, fx, fy, style, c, size, size});
}

// RE_ParseButtonToken: a "{name}" token in text: the name (out, ebx) looked up as a button (Key_TranslateButtonName
// 0x292ee0, its text written to the first argument's buffer) into *button, the text before the token copied to out
// and *next set past it; true when found. Otherwise out empty, *next the text and *button 0. The end of the token
// goes through the text argument's slot
uint32_t RE_ParseButtonToken(uint32_t eax, uint32_t out, uint32_t args) {
    const uint32_t text = at<uint32_t>(args, 4), next = at<uint32_t>(args, 8), button = at<uint32_t>(args, 0xC);
    auto fail = [&](uint32_t e) {
        at<uint8_t>(out, 0) = 0;
        at<uint32_t>(next, 0) = text;
        at<uint32_t>(button, 0) = 0;
        return e & ~0xFFu;
    };
    if (!text) return fail(eax);
    const uint32_t open = Call(kStrchr, {text, '{'});
    if (!open) return fail(0);
    const uint32_t close = Call(kStrchr, {open, '}'});
    at<uint32_t>(args, 4) = close;
    if (!close) return fail(0);
    uint32_t n = close - open;
    if (n <= 1) return fail(close);
    n--;
    Call(kStrncpy, {out, open + 1, n});
    at<uint8_t>(out + n, 0) = 0;
    const uint32_t found = CallRegs(0x00292EE0, {{&X86Context::eax, out}, {&X86Context::ecx, at<uint32_t>(args, 0)}}, {});
    at<uint32_t>(button, 0) = found;
    if (!found) return fail(0);
    const uint32_t before = open - text;
    Call(kStrncpy, {out, text, before});
    at<uint8_t>(out + before, 0) = 0;
    at<uint32_t>(next, 0) = at<uint32_t>(args, 4) + 1;
    return (next & ~0xFFu) | 1;
}

// nglTextCursor_NextToken: the cursor (ecx: +0 where it is, +4 the text, +8 its length) moved past spaces (not past
// a newline), the word up to the next space copied to out (at most size - 1 characters) and ended; eax its length
uint32_t nglTextCursor_NextToken(uint32_t cursor, uint32_t out, uint32_t size) {
    auto in_text = [&] { return Wrap(at<uint32_t>(cursor, 0) - at<uint32_t>(cursor, 4)) < int32_t(at<uint32_t>(cursor, 8)); };
    while (in_text()) {
        const uint32_t p = at<uint32_t>(cursor, 0);
        if (!Call(kIsSpace, {uint32_t(int32_t(at<int8_t>(p, 0)))})) break;
        if (at<uint8_t>(p, 0) == '\n') break;
        at<uint32_t>(cursor, 0) = p + 1;
    }
    const uint32_t start = at<uint32_t>(cursor, 0);
    while (in_text()) {
        const uint32_t p = at<uint32_t>(cursor, 0);
        if (Call(kIsSpace, {uint32_t(int32_t(at<int8_t>(p, 0)))})) break;
        at<uint32_t>(cursor, 0) = p + 1;
    }
    int32_t n = Wrap(at<uint32_t>(cursor, 0) - start);
    const int32_t max = Wrap(size - 1);
    if (n >= max) n = max;
    Call(kStrncpy, {out, start, uint32_t(n)});
    at<uint8_t>(uint32_t(n) + out, 0) = 0;
    return uint32_t(n);
}

// nglFontParseKeyInt: the text (*cursor, edx) searched for the key (eax); found, the cursor moved past it and the
// number after it read by strtol (the cursor its end, in the given base); eax 0 when the key is not there
uint32_t nglFontParseKeyInt(uint32_t key, uint32_t cursor, uint32_t base) {
    uint32_t len = 0;
    while (at<uint8_t>(key, len)) len++;
    if (!at<uint8_t>(at<uint32_t>(cursor, 0), 0)) return 0;
    for (;;) {
        uint32_t i = 0;
        const uint32_t s = at<uint32_t>(cursor, 0);
        while (i < len) {
            const uint8_t c = at<uint8_t>(s, i);
            if (!c || c != at<uint8_t>(key, i)) break;
            i++;
        }
        if (i == len) {
            const uint32_t p = at<uint32_t>(cursor, 0) + len;
            at<uint32_t>(cursor, 0) = p;
            return Call(kStrtol, {p, cursor, base});
        }
        const uint32_t p = at<uint32_t>(cursor, 0) + 1;
        at<uint32_t>(cursor, 0) = p;
        if (!at<uint8_t>(p, 0)) return 0;
    }
}

// nglListAddTextf: the format (8th argument) printed with the arguments after it into a 1 KB buffer, then added as
// nglListAddText (font, buffer, the six arguments between)
uint32_t nglListAddTextf(uint32_t args) {
    GuestArray<uint8_t, 0x400> buf({});
    Call(kVsprintf, {buf.addr(), at<uint32_t>(args, 0x1C), args + 0x20});
    return Call(kListAddText, {at<uint32_t>(args, 0), buf.addr(), at<uint32_t>(args, 4), at<uint32_t>(args, 8),
                               at<uint32_t>(args, 0xC), at<uint32_t>(args, 0x10), at<uint32_t>(args, 0x14),
                               at<uint32_t>(args, 0x18)});
}

// R_LayoutTextWithIcons: a run of 16-bit characters (high byte the colour code, low byte the character) laid out
// as text in the shared buffer 0x98b5d8 (*out set to it), at most 255 characters (*count clamped): a new colour code
// as "^" and code + '0'; codes 10, 11 and 12 set the colour (rgb, ebx when given) to the low byte times 0x83eb30;
// codes 13, 16, 17 and 18 (an icon) stop it with *next at that character. The text ends after the last character, or
// at a run of spaces it ends in. *count less the characters used; *next 0 when all were. eax whether it stopped; the
// count argument's slot holds the same
uint32_t R_LayoutTextWithIcons(uint32_t out, uint32_t rgb, uint32_t args, X86Context& ctx) {
    constexpr uint32_t kBuf = 0x0098B5D8;
    const uint32_t text = at<uint32_t>(args, 0), count = at<uint32_t>(args, 4), next = at<uint32_t>(args, 8);
    at<uint32_t>(out, 0) = kBuf;
    if (Wrap(at<uint32_t>(count, 0)) > 0xFF) at<uint32_t>(count, 0) = 0xFF;
    title_global<uint8_t>(kBuf) = 0;
    uint32_t pos = 0, space = 0xFFFFFFFF, i = 0, code_now = 7;
    at<uint32_t>(args, 4) = 0;
    if (Wrap(at<uint32_t>(count, 0)) > 0) {
        const float k = g(0x0083EB30);
        ctx.xmm[0].f[0] = k, ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
        do {
            const uint16_t ch = at<uint16_t>(text, i * 2);
            const uint32_t code = ch >> 8;
            if (code != code_now) {
                if (code == 0xD || code == 0x10 || code == 0x11 || code == 0x12) {
                    at<uint32_t>(next, 0) = text + i * 2;
                    space = 0xFFFFFFFF;
                    at<uint32_t>(args, 4) = 1;
                    break;
                }
                if (code == 0xA || code == 0xB || code == 0xC) {
                    if (rgb) {
                        const float v = float(int32_t(ch & 0xFF)) * k;
                        at<float>(rgb, (code - 0xA) * 4) = v;
                    }
                    i++;
                    continue;
                }
                title_global<uint8_t>(kBuf + pos) = '^';
                code_now = code;
                pos++;
                title_global<uint8_t>(kBuf + pos) = uint8_t(code + 0x30);
                pos++;
            }
            const uint8_t c = at<uint8_t>(text, i * 2);
            title_global<uint8_t>(kBuf + pos) = c;
            if (c == ' ') {
                if (space == 0xFFFFFFFF) space = pos;
            } else {
                space = 0xFFFFFFFF;
            }
            pos++;
            i++;
        } while (Wrap(i) < Wrap(at<uint32_t>(count, 0)));
    }
    title_global<uint8_t>(kBuf + pos) = 0;
    if (Wrap(space) >= 0) title_global<uint8_t>(kBuf + space) = 0;
    if (i == at<uint32_t>(count, 0)) {
        at<uint32_t>(next, 0) = 0;
    } else {
        at<uint32_t>(next, 0) = text + i * 2;
    }
    at<uint32_t>(count, 0) -= i;
    return at<uint32_t>(args, 4);
}

// nglGetTextExtent: a text's width and height in a font (+0x28 the glyphs, 0x1c bytes each from the first character
// +0x38: +8 the left, +0x10 the right, +0x18 the advance; +0x30 the line height), as _ftol'd integers to *width and
// *height when given. Glyph advances times the character scale add up at the x87's precision (unsigned); a tab is
// four spaces; a line ends with its last glyph's overhang and takes the largest width; code 1 skips a hex colour
// (strtol base 16), code 2 a scale (strtod) for both scales, code 3 two (the character and the line's), a line as
// high as its largest line scale. The cursor, both scales and the width go through the argument slots as the game
// leaves them. eax as the game's code leaves it
uint32_t nglGetTextExtent(uint32_t a, uint32_t eax_in) {
    X86Context& ctx = *t_ctx;
    const uint32_t font = at<uint32_t>(a, 0);
    uint32_t p = at<uint32_t>(a, 4);
    float line_scale = at<float>(a, 0x14), w = 0.0f, maxw = 0.0f, h = 0.0f;
    uint8_t last = 0;
    uint32_t eax = (eax_in & ~0xFFu) | at<uint8_t>(p, 0);
    auto glyph = [&](uint32_t c) { return (c - at<uint32_t>(font, 0x38)) * 0x1C + at<uint32_t>(font, 0x28); };
    auto overhang = [&] {
        const uint32_t gl = glyph(last);
        const int32_t d = Wrap(at<uint32_t>(gl, 0x10) - at<uint32_t>(gl, 0x18) + at<uint32_t>(gl, 8));
        const float t = float(d) * at<float>(a, 0x10);
        w = t + w;
        eax = gl;
    };
    auto strtod = [&](uint32_t s) {
        const uint32_t r = Call(0x001F0EFD, {s, a + 4});
        const float v = float(ctx.st[ctx.top]);
        x87_pop(ctx);
        return std::pair<float, uint32_t>(v, r);
    };
    if (at<uint8_t>(p, 0)) {
        do {
            const uint8_t c = at<uint8_t>(p, 0);
            p++;
            at<uint32_t>(a, 4) = p;
            eax = c;
            if (c == 1) {
                p++;
                at<uint32_t>(a, 4) = p;
                eax = Call(0x001F0EE6, {p, a + 4, 0x10});
                p = at<uint32_t>(a, 4) + 1;
                at<uint32_t>(a, 4) = p;
            } else if (c == 2) {
                p++;
                at<uint32_t>(a, 4) = p;
                const float v = strtod(p).first;
                at<float>(a, 0x10) = v;
                p = at<uint32_t>(a, 4) + 1;
                at<uint32_t>(a, 4) = p;
                at<float>(a, 0x14) = v;
                eax = Bits(v);
                if (v > line_scale) line_scale = v;
            } else if (c == 3) {
                p++;
                at<uint32_t>(a, 4) = p;
                at<float>(a, 0x10) = strtod(p).first;
                p = at<uint32_t>(a, 4) + 1;
                at<uint32_t>(a, 4) = p;
                const auto v2 = strtod(p);
                eax = v2.second;
                at<float>(a, 0x14) = v2.first;
                p = at<uint32_t>(a, 4) + 1;
                at<uint32_t>(a, 4) = p;
                if (v2.first > line_scale) line_scale = v2.first;
            } else if (c == 10) {
                if (last) overhang();
                if (w > maxw) maxw = w;
                const float t = float(Wrap(at<uint32_t>(font, 0x30))) * line_scale;
                h = t + h;
                line_scale = at<float>(a, 0x14);
                w = 0.0f;
                last = 0;
            } else {
                double x;
                if (c == 9) {
                    const uint32_t t = at<uint32_t>(at<uint32_t>(font, 0x28) - at<uint32_t>(font, 0x38) * 0x1C, 0x398);
                    eax = t;
                    x = X87(double(t) * double(at<float>(a, 0x10)));
                    x = X87(x * double(g(0x007BD0C8)));
                    last = 0x20;
                } else {
                    const uint32_t t = at<uint32_t>(glyph(c), 0x18);
                    eax = t;
                    x = X87(double(t) * double(at<float>(a, 0x10)));
                    last = c;
                }
                w = float(X87(x + double(w)));
            }
        } while (at<uint8_t>(p, 0));
        if (last) overhang();
    }
    if (const uint32_t out_w = at<uint32_t>(a, 8)) {
        const float v = w > maxw ? w : maxw;
        at<float>(a, 0x14) = v;
        x87_push(ctx, double(v));
        eax = Call(kFtol, {});
        at<uint32_t>(out_w, 0) = eax;
    }
    if (const uint32_t out_h = at<uint32_t>(a, 0xC)) {
        const double t = X87(double(Wrap(at<uint32_t>(font, 0x30))) * double(line_scale));
        x87_push(ctx, X87(t + double(h)));
        eax = Call(kFtol, {});
        at<uint32_t>(out_h, 0) = eax;
    }
    return eax;
}

}  // namespace decomp

// R_FindFont (eax the name, strip; ret 4): eax the index
DECOMP_FUNC(0030F2B0) {
    ctx.eax = decomp::R_FindFont(ctx.eax, ctx.esp + 4);
    ctx.esp += 4 + 4;
}

// R_DrawTextWithShadow (eax the colour; text, x, y, style, size; cdecl): eax as nglListAddText leaves it
DECOMP_FUNC(0023BF30) {
    ctx.eax = decomp::R_DrawTextWithShadow(ctx.eax, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// the same, a second copy of it
DECOMP_FUNC(0028F740) {
    ctx.eax = decomp::R_DrawTextWithShadow(ctx.eax, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// RE_ParseButtonToken (ebx out; button text, text, next, button; ret 0x10): al true when found
DECOMP_FUNC(00296350) {
    ctx.eax = decomp::RE_ParseButtonToken(ctx.eax, ctx.ebx, ctx.esp + 4);
    ctx.esp += 4 + 0x10;
}

// nglTextCursor_NextToken (ecx the cursor; out, size; ret 8): eax the length
DECOMP_FUNC(00063B80) {
    ctx.eax = decomp::nglTextCursor_NextToken(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// nglFontParseKeyInt (eax the key, edx the cursor; base; cdecl): eax the number, 0 when not found
DECOMP_FUNC(000654E0) {
    ctx.eax = decomp::nglFontParseKeyInt(ctx.eax, ctx.edx, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// nglListAddTextf (font, x, y, ..., format, ...; cdecl)
DECOMP_FUNC(00066490) {
    ctx.eax = decomp::nglListAddTextf(ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// R_LayoutTextWithIcons (eax out, ebx the colour or 0; text, count, next; cdecl): eax whether an icon stopped it
DECOMP_FUNC(002375E0) {
    ctx.eax = decomp::R_LayoutTextWithIcons(ctx.eax, ctx.ebx, ctx.esp + 4, ctx);
    decomp::ReturnCdecl(ctx);
}

// nglGetTextExtent (font, text, width, height, char scale, scale; cdecl): eax as the game leaves it
DECOMP_FUNC(00065F00) {
    ctx.eax = decomp::nglGetTextExtent(ctx.esp + 4, ctx.eax);
    decomp::ReturnCdecl(ctx);
}
