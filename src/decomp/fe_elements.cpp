// The front end's elements (texts, text lines and pictures): their destructors, setters and small getters, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The elements are C++ objects of the game (thiscall: the object in ecx; some of the game's own helpers take it in
// esi or edi). A UI element: +0 the vtable, +8 its depth. A UITextBase: +0x14 a block of its own, +0x1c its text
// (a script string), +0x2c its position (x, y, 0), +0x38 its scale (x, y, 0), +0x54 its name (a script string). A
// UIText adds +0x80 its lines (an array of 0x20-byte text lines, the count in the word before it). A text line: +0x14
// its text (a script string), +0x18 a block of its own. A UIPicture: +0x20 its quads (a pointer vector: data, capacity,
// count +0x28), +0x2c a block, +0x3c its name (a script string).
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kFree = 0x000428D0;             // Z_Free (cdecl)
constexpr uint32_t kAlignedFree = 0x000939B0;      // Mem_AlignedFree (cdecl)
constexpr uint32_t kStringRelease = 0x0011D640;    // ScriptString_Release (thiscall: ecx the string)
constexpr uint32_t kStringCopy = 0x0011D5E0;       // ScriptString_Copy (thiscall: ecx the copy, the source on the stack)
constexpr uint32_t kPtrVectorResize = 0x00013970;  // a pointer vector resized (esi the vector, ebx the size)
constexpr uint32_t kReleaseTexture = 0x00063630;   // a texture released (cdecl)
constexpr uint32_t kLayoutLines = 0x003202E0;      // UIText_LayoutLines (esi the text)
constexpr uint32_t kLineHeight = 0x00321030;       // UIText_GetLineHeight (ecx the text; on the x87 stack)
constexpr uint32_t kSetQuadVertexPos = 0x0005DF30; // a quad's vertex position (quad, vertex, x, y; cdecl)
constexpr uint32_t kSetQuadVertexUV = 0x0005DF60;  // a quad's vertex uv (quad, vertex, u, v; cdecl)
constexpr uint32_t kSetQuadVertexColor = 0x0005DF90; // a quad's vertex color (quad, vertex, color; cdecl)
constexpr uint32_t kSetQuadDepth = 0x0005DF20;     // a quad's depth (quad, depth; cdecl)
constexpr uint32_t kSetQuadFlags = 0x0005DE30;     // a quad's flags (quad, flags; cdecl)
constexpr uint32_t kSetQuadTexture = 0x0005DE20;   // a quad's texture (quad, texture; cdecl)
constexpr uint32_t kFtol = 0x001F0BF4;             // _ftol (the x87 top popped into eax)
constexpr uint32_t kBoundsMin = 0x0032C200;        // UIPicture_GetBoundsMin (eax the picture, the out on the stack, ret 4)
constexpr uint32_t kTextExtent = 0x00065F00;     // nglGetTextExtent (font, string, &w, &h, sx, sy; cdecl)
constexpr uint32_t kStringInit = 0x0011D5D0;     // a script string made (thiscall: ecx the string, ret 4)
constexpr uint32_t kStringAssign = 0x0011DD20;   // a script string set from a C string (thiscall, ret 4)
constexpr uint32_t kProjectPoint = 0x00062DB0;   // nglProjectPointCopy (out, point; cdecl)
constexpr uint32_t kBoundsMax = 0x0032C430;        // UIPicture_GetBoundsMax (the same)

constexpr uint32_t kElementVtable = 0x00829244;   // UIElement
constexpr uint32_t kTextBaseVtable = 0x008298B8;  // UITextBase
constexpr uint32_t kTextVtable = 0x0082A450;      // UIText
constexpr uint32_t kPictureVtable = 0x0082A2C0;   // UIPicture
constexpr uint32_t kWorldPictureVtable = 0x00828DF8;  // UIWorldPicture

// a method of a game object by its vtable slot (thiscall: the object in ecx), eax as the game's code leaves it
uint32_t VCallEax(uint32_t object, uint32_t vtable, uint32_t slot, uint32_t eax, std::initializer_list<uint32_t> args = {}) {
    return CallRegs(at<uint32_t>(vtable, slot), {{&X86Context::ecx, object}, {&X86Context::eax, eax}}, args);
}

// the value a call left on the x87 stack, popped
double PopSt0() {
    X86Context& ctx = *t_ctx;
    const double v = X87_ST(0);
    x87_pop(ctx);
    return v;
}

// a free of a block the object owns at off, the pointer cleared after
void FreeOwned(uint32_t object, uint32_t off) {
    if (const uint32_t block = at<uint32_t>(object, off)) {
        Call(kFree, {block});
        at<uint32_t>(object, off) = 0;
    }
}

// a vector of 3 floats set to (x, y, 0), copied as bits
void SetXY0(uint32_t v, uint32_t x, uint32_t y) {
    at<uint32_t>(v, 0) = x;
    at<uint32_t>(v, 4) = y;
    at<uint32_t>(v, 8) = 0;
}

}  // namespace

// a text line's destructor: its block (+0x18) freed, its text (+0x14) released; eax the release's
uint32_t UITextLine_Dtor(uint32_t line) {
    FreeOwned(line, 0x18);
    return CallReg(&X86Context::ecx, line + 0x14, kStringRelease, {});
}

// the text lines' vector deleting destructor (the lines in eax): with flags bit 1 every line of the array (the count
// in the word before it) destroyed from the last, and the array (from its count) freed with bit 0; without it one
// line destroyed and freed with bit 0. Returns what was freed or would be
uint32_t UITextLine_VecDeletingDtor(uint32_t lines, uint8_t flags) {
    if (flags & 2) {
        const uint32_t block = lines - 4;
        for (int32_t i = Wrap(at<uint32_t>(block, 0) - 1u); i >= 0; i--) UITextLine_Dtor(lines + uint32_t(i) * 0x20);
        if (flags & 1) Call(kFree, {block});
        return block;
    }
    UITextLine_Dtor(lines);
    if (flags & 1) Call(kFree, {lines});
    return lines;
}

// UITextBase's destructor: its block (+0x14) freed, its name (+0x54) and text (+0x1c) released, then the element's
// vtable; eax the last release's
uint32_t UITextBase_Dtor(uint32_t text) {
    at<uint32_t>(text, 0) = kTextBaseVtable;
    FreeOwned(text, 0x14);
    CallReg(&X86Context::ecx, text + 0x54, kStringRelease, {});
    const uint32_t eax = CallReg(&X86Context::ecx, text + 0x1C, kStringRelease, {});
    at<uint32_t>(text, 0) = kElementVtable;
    return eax;
}

uint32_t UITextBase_DeletingDtor(uint32_t text, uint32_t flags) {
    UITextBase_Dtor(text);
    if (flags & 1) Call(kFree, {text});
    return text;
}

// UIText's destructor (the text in esi): its lines (+0x80) deleted as an array, then UITextBase's
uint32_t UIText_Dtor(uint32_t text) {
    at<uint32_t>(text, 0) = kTextVtable;
    if (const uint32_t lines = at<uint32_t>(text, 0x80)) {
        UITextLine_VecDeletingDtor(lines, 3);
        at<uint32_t>(text, 0x80) = 0;
    }
    return UITextBase_Dtor(text);
}

uint32_t UIText_DeletingDtor(uint32_t text, uint32_t flags) {
    UIText_Dtor(text);
    if (flags & 1) Call(kFree, {text});
    return text;
}

// UIPicture's destructor (the picture in edi): the first quad's texture (+0xa0) released, every quad freed and the
// vector cut to 0, its block (+0x2c) freed, its name (+0x3c) released, the vector's storage freed; eax that free's, or 0
uint32_t UIPicture_Dtor(uint32_t picture) {
    const uint32_t quads = picture + 0x20;
    at<uint32_t>(picture, 0) = kPictureVtable;
    if (const uint32_t texture = at<uint32_t>(at<uint32_t>(at<uint32_t>(quads, 0), 0), 0xA0)) Call(kReleaseTexture, {texture});
    for (int32_t i = 0; i < at<int32_t>(picture, 0x28); i++) Call(kFree, {at<uint32_t>(at<uint32_t>(quads, 0), uint32_t(i) * 4)});
    CallRegs(kPtrVectorResize, {{&X86Context::esi, quads}, {&X86Context::ebx, 0}}, {});
    Call(kFree, {at<uint32_t>(picture, 0x2C)});
    CallReg(&X86Context::ecx, picture + 0x3C, kStringRelease, {});
    uint32_t eax = at<uint32_t>(quads, 0);
    if (eax) {
        eax = Call(kAlignedFree, {eax});
        at<uint32_t>(quads, 0) = 0;
    }
    at<uint32_t>(picture, 0) = kElementVtable;
    return eax;
}

// an element's depth (+8)
void UIElement_SetDepth(uint32_t element, uint32_t depth) { at<uint32_t>(element, 8) = depth; }

// a text's scale (+0x38) set to (x, y, 0); eax the third word (0)
uint32_t UITextBase_SetScale(uint32_t text, uint32_t x, uint32_t y) {
    SetXY0(text + 0x38, x, y);
    return 0;
}

// a text's position (+0x2c) set to (x, y, 0); eax the third word (0)
uint32_t UITextBase_SetPosition(uint32_t text, uint32_t x, uint32_t y) {
    SetXY0(text + 0x2C, x, y);
    return 0;
}

// a copy of a text's name (+0x54) or text (+0x1c) into out; returns out
uint32_t UITextBase_CopyString(uint32_t text, uint32_t off, uint32_t out) {
    CallReg(&X86Context::ecx, out, kStringCopy, {text + off});
    return out;
}

// a text moved by (dx, dy): its position (vtable +0xc8 x, +0xcc y, on the x87 stack) plus the move, at the game's
// precision, set through +0x7c (x, y); y is computed and pushed first. eax the set's
uint32_t UITextBase_MoveBy(uint32_t text, float dx, float dy) {
    const uint32_t vtable = at<uint32_t>(text, 0);
    VCallEax(text, vtable, 0xCC, t_ctx->eax);
    const float y = float(X87(PopSt0() + double(dy)));
    // y stays in its argument slot (the game's push) while x is computed
    const uint32_t saved_esp = t_ctx->esp;
    t_ctx->esp -= 4;
    at<float>(t_ctx->esp, 0) = y;
    const uint32_t vtable2 = at<uint32_t>(text, 0);
    VCallEax(text, vtable2, 0xC8, vtable2);
    const float x = float(X87(PopSt0() + double(dx)));
    const uint32_t eax = VCallEax(text, vtable, 0x7C, vtable2, {std::bit_cast<uint32_t>(x)});
    t_ctx->esp = saved_esp;
    return eax;
}

// UITextBase's alignment: the mask's flags cleared through vtable +0xdc (flags, 0), the given one set (flags, 1) when
// it is one of the two; eax the set's, else the alignment
uint32_t UITextBase_SetAlign(uint32_t text, uint32_t align, uint32_t mask, uint32_t a, uint32_t b) {
    const uint32_t vtable = at<uint32_t>(text, 0);
    VCallEax(text, vtable, 0xDC, vtable, {mask, 0});
    if (align == a || align == b) return VCallEax(text, at<uint32_t>(text, 0), 0xDC, align, {align, 1});
    return align;
}

// a text's horizontal (mask 0x30: bits 0x10, 0x20) or vertical (mask 0xc0: bits 0x40, 0x80) alignment: the mask's
// flags cleared through vtable +0xdc (flags, 0), the given one set (flags, 1) when it is one of the two, then the
// lines laid out (UITextBase's, then the layout); eax the layout's
uint32_t UIText_SetAlign(uint32_t text, uint32_t align, uint32_t mask, uint32_t a, uint32_t b) {
    UITextBase_SetAlign(text, align, mask, a, b);
    return CallReg(&X86Context::esi, text, kLayoutLines, {});
}

// a text's position (+0x2c) set to (x, y, 0), then its lines laid out; eax the layout's
uint32_t UIText_SetPosition(uint32_t text, uint32_t x, uint32_t y) {
    SetXY0(text + 0x2C, x, y);
    return CallReg(&X86Context::esi, text, kLayoutLines, {});
}

// a text's height: its line height (UIText_GetLineHeight, stored as a float) plus (line count (vtable +0xc4) - 1)
// times its line spacing (+0x6c), at the game's precision, left on the x87 stack; eax the count - 1
uint32_t UIText_GetTextHeight(uint32_t text) {
    CallReg(&X86Context::ecx, text, kLineHeight, {});
    const float line = float(PopSt0());
    const uint32_t vtable = at<uint32_t>(text, 0);
    const uint32_t n = VCallEax(text, vtable, 0xC4, vtable) - 1u;
    const double rows = X87(double(int32_t(n)) * double(at<float>(text, 0x6C)));
    x87_push(*t_ctx, X87(rows + double(line)));
    return n;
}

// a text's scale (+0x38) set to (x, y, 0), then its lines laid out; eax the layout's
uint32_t UIText_SetScale(uint32_t text, uint32_t x, uint32_t y) {
    SetXY0(text + 0x38, x, y);
    return CallReg(&X86Context::esi, text, kLayoutLines, {});
}

// a picture's width (index 0) or height (index 1): its bounds' max minus min, at the game's precision, left on the
// x87 stack; eax the min's (the pointer to it). The bounds go where the game's frame has them (0x18 and 0xc below
// the return address), the calls at the game's depth
uint32_t UIPicture_GetSize(uint32_t picture, uint32_t index) {
    const uint32_t entry = t_ctx->esp;
    t_ctx->esp = entry - 0x20;
    const uint32_t max = CallEax(kBoundsMax, picture, {entry - 0x18});
    const uint32_t min = CallEax(kBoundsMin, picture, {entry - 0xC});
    t_ctx->esp = entry;
    x87_push(*t_ctx, X87(double(at<float>(max, index * 4)) - double(at<float>(min, index * 4))));
    return min;
}

// an element's alignment flags (+0x10, bits 6 and 7): both cleared, then 0x40 for 0, 0x80 for 2 (a short); eax the
// caller's with its low byte the flags
uint32_t UIElement_SetAlign(uint32_t element, uint16_t align, uint32_t eax) {
    uint8_t flags = at<uint8_t>(element, 0x10) & 0x3F;
    if (align == 0) flags |= 0x40;
    else if (align == 2) flags |= 0x80;
    at<uint8_t>(element, 0x10) = flags;
    return (eax & ~0xFFu) | flags;
}

// a picture's rectangle (x0, y0, x1, y1): its corners' x (x0, x1, x0, x1) and y (y0, y0, y1, y1) passed to vtable +0x88,
// both in the game's own frame (0x10 and 0x20 below the return address), the call at the game's depth; eax its
uint32_t UIPicture_SetRect(uint32_t picture, uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, ys = entry - 0x20, xs = entry - 0x10;
    for (uint32_t i = 0; i < 4; i++) {
        at<uint32_t>(xs, i * 4) = (i & 1) ? x1 : x0;
        at<uint32_t>(ys, i * 4) = (i & 2) ? y1 : y0;
    }
    const uint32_t regs[4] = {x0, y0, x1, y1};
    for (uint32_t r = 0; r < 4; r++) ctx.xmm[r] = {}, ctx.xmm[r].u[0] = regs[r];
    ctx.esp = ys;
    const uint32_t vtable = at<uint32_t>(picture, 0);
    const uint32_t eax = VCallEax(picture, vtable, 0x88, vtable, {xs, ys});
    ctx.esp = entry;
    return eax;
}

// a quad's 4 vertices (the engine quad at +0x40) moved by (dx, dy) from where they are (x +0, y +4, 0x14 a vertex);
// eax the last set's
uint32_t UIQuad_Translate(uint32_t quad, float dx, float dy) {
    uint32_t eax = 0;
    for (uint32_t i = 0; i < 4; i++) {
        const uint32_t v = quad + 0x40 + i * 0x14;
        const float y = at<float>(v, 4) + dy;
        const float x = at<float>(v, 0) + dx;
        eax = Call(kSetQuadVertexPos, {quad + 0x40, i, Bits(x), Bits(y)});
    }
    return eax;
}

// a quad's 4 vertices set from 4 points (x, y of each 12-byte vector) through set (position or uv); eax the last set's
uint32_t UIQuad_SetFromVectors(uint32_t quad, uint32_t points, uint32_t set) {
    uint32_t eax = 0;
    for (uint32_t i = 0; i < 4; i++)
        eax = Call(set, {quad + 0x40, i, at<uint32_t>(points, i * 12), at<uint32_t>(points, i * 12 + 4)});
    return eax;
}

// a quad's 4 vertices set from two arrays of 4 floats (xs, ys) through set (position or uv); eax the last set's
uint32_t UIQuad_SetFromArrays(uint32_t quad, uint32_t xs, uint32_t ys, uint32_t set) {
    uint32_t eax = 0;
    for (uint32_t i = 0; i < 4; i++) eax = Call(set, {quad + 0x40, i, at<uint32_t>(xs, i * 4), at<uint32_t>(ys, i * 4)});
    return eax;
}

// a vertex's color set (the quad in ecx, the vertex in eax): the color's red, green and blue with the vertex's own
// alpha (the top byte of its color, +0x50 + 0x14 a vertex); eax the set's
uint32_t UIQuad_SetVertexColor(uint32_t quad, uint32_t vertex, uint32_t color) {
    const uint32_t alpha = at<uint8_t>(quad + (vertex * 5 + 0x14) * 4, 3);
    return Call(kSetQuadVertexColor, {quad + 0x40, vertex, (alpha << 24) | (color & 0xFFFFFF)});
}

// a vertex's alpha set (the quad in eax, the vertex in esi): alpha times 255 (0x83eb8c) at the game's precision,
// truncated by _ftol, over the vertex's own color; eax the set's
uint32_t UIQuad_SetVertexAlpha(uint32_t quad, uint32_t vertex, float alpha) {
    x87_push(*t_ctx, X87(double(alpha) * double(g(0x0083EB8C))));
    const uint32_t a = Call(kFtol, {});
    const uint32_t color = at<uint32_t>(quad + (vertex * 5 + 0x14) * 4, 0);
    return Call(kSetQuadVertexColor, {quad + 0x40, vertex, ((a & 0xFF) << 24) | (color & 0xFFFFFF)});
}

// a vertex's alpha set to its scale (+0x30, a float a vertex) times the given one (the quad in eax, the vertex in ecx)
uint32_t UIQuad_SetVertexAlphaScaled(uint32_t quad, uint32_t vertex, float scale) {
    const float alpha = at<float>(quad + vertex * 4, 0x30) * scale;
    t_ctx->xmm[0].f[0] = alpha;
    return UIQuad_SetVertexAlpha(quad, vertex, alpha);
}

// every quad of a picture (+0x20, count +0x28) given the same value through set (depth, flags or texture); eax the
// count
uint32_t UIPicture_ForEachQuad(uint32_t picture, uint32_t set, uint32_t value) {
    for (uint32_t i = 0; i < at<uint32_t>(picture, 0x28); i++)
        Call(set, {at<uint32_t>(at<uint32_t>(picture, 0x20), i * 4) + 0x40, value});
    return at<uint32_t>(picture, 0x28);
}

// a picture's depth (+8) and every quad's
uint32_t UIPicture_SetDepth(uint32_t picture, uint32_t depth) {
    at<uint32_t>(picture, 8) = depth;
    return UIPicture_ForEachQuad(picture, kSetQuadDepth, depth);
}

// a quad's corner minimum (min 1) or maximum (min 0) of its 4 vertices' x and y (the engine quad's at +0x40, 0x14 a
// vertex), z the constant at 0x922eb8, into out; compared as the game's code does, in pairs (3 with 2, 1 with 0) then
// the two winners, so a NaN falls through as it does there. xmm0 left with y's pair winner
void UIQuad_GetVertexExtent(uint32_t quad, uint32_t out, bool min) {
    float result[2];
    float winner = 0;
    for (uint32_t c = 0; c < 2; c++) {
        const float v0 = at<float>(quad, 0x40 + c * 4), v1 = at<float>(quad, 0x54 + c * 4);
        const float v2 = at<float>(quad, 0x68 + c * 4), v3 = at<float>(quad, 0x7C + c * 4);
        float a, b;
        if (min) {
            a = v3 > v2 ? v2 : v3;
            b = v1 > v0 ? v0 : v1;
            result[c] = a > b ? b : a;
        } else {
            a = v2 > v3 ? v2 : v3;
            b = v0 > v1 ? v0 : v1;
            result[c] = b > a ? b : a;
        }
        winner = a;
    }
    at<float>(out, 0) = result[0];
    at<float>(out, 4) = result[1];
    at<uint32_t>(out, 8) = title_global<uint32_t>(0x00922EB8);
    t_ctx->xmm[0].f[0] = winner;
}

// a text's line spacing (+0x68, copied to +0x6c): the given one, or with -1 the height of the string at 0x82d764 in
// the text's font (+0x18: none for 7 and 8, else the font table at 0x95f8d4) at its scale (+0x38, +0x3c), measured
// into the game's own frame (the width in its local, the height in the argument's slot) and stored unsigned as a
// float. eax the height or the spacing
uint32_t UIText_SetLineSpacing(uint32_t text, int32_t spacing) {
    X86Context& ctx = *t_ctx;
    if (spacing != -1) {
        const float f = float(spacing);
        ctx.xmm[0].f[0] = f;
        at<float>(text, 0x68) = f;
        at<uint32_t>(text, 0x6C) = at<uint32_t>(text, 0x68);
        return uint32_t(spacing);
    }
    const uint32_t index = at<uint32_t>(text, 0x18);
    const uint32_t font = index == 7 || index == 8 ? 0 : title_global<uint32_t>(0x0095F8D4 + index * 4);
    const uint32_t entry = ctx.esp;
    ctx.esp = entry - 8;
    Call(kTextExtent, {font, 0x0082D764, entry - 4, entry + 4, at<uint32_t>(text, 0x38), at<uint32_t>(text, 0x3C)});
    ctx.esp = entry;
    const int32_t height = at<int32_t>(entry + 4, 0);
    at<float>(text, 0x68) = height < 0 ? float(X87(double(height) + double(g(0x0083EB2C)))) : float(height);
    at<uint32_t>(text, 0x6C) = at<uint32_t>(text, 0x68);
    return uint32_t(height);
}

// a text line's constructor (the line in ecx): its text (+0x14) made and set to "" (0x82dfeb), its position (+4) set
// to the constant at 0x922eb8 and then (0, 0, 0), +0 to 8, its block (+0x18) cleared; returns the line
uint32_t UITextLine_Construct(uint32_t line) {
    const uint32_t c = title_global<uint32_t>(0x00922EB8);
    at<uint32_t>(line, 4) = c;
    at<uint32_t>(line, 8) = c;
    at<uint32_t>(line, 0xC) = c;
    CallReg(&X86Context::ecx, line + 0x14, kStringInit, {0});
    CallReg(&X86Context::ecx, line + 0x14, kStringAssign, {0x0082DFEB});
    t_ctx->xmm[0] = {};
    at<float>(line, 4) = 0.0f;
    at<float>(line, 8) = 0.0f;
    at<float>(line, 0xC) = 0.0f;
    at<uint32_t>(line, 0) = 8;
    at<uint32_t>(line, 0x18) = 0;
    return line;
}

// a text's line height: the height of its text (+0x1c, a script string; none for 0) in its font (+0x18: none for 7
// and 8, else the font table at 0x95f8d4) at its scale (+0x38, +0x3c), measured into the game's own frame (the
// height 8, the width 4 below the return address, the call 0xc below), left on the x87 stack as the game's fild
// (plus 2^32 at 0x83eb2c when negative, at the game's precision). eax the measure's
uint32_t UIText_GetLineHeight(uint32_t text) {
    X86Context& ctx = *t_ctx;
    const uint32_t string = at<uint32_t>(text, 0x1C);
    const uint32_t chars = string ? string + 6 : 0;
    const uint32_t index = at<uint32_t>(text, 0x18);
    const uint32_t font = index == 7 || index == 8 ? 0 : title_global<uint32_t>(0x0095F8D4 + index * 4);
    const uint32_t entry = ctx.esp;
    ctx.esp = entry - 0xC;
    const uint32_t eax = Call(kTextExtent, {font, chars, entry - 4, entry - 8, at<uint32_t>(text, 0x38), at<uint32_t>(text, 0x3C)});
    ctx.esp = entry;
    const int32_t height = at<int32_t>(entry - 8, 0);
    x87_push(ctx, height < 0 ? X87(double(height) + double(g(0x0083EB2C))) : double(height));
    return eax;
}

// a quad's largest u and v of its 4 vertices (+0x48, +0x4c, 0x14 a vertex), the first taken, each next one when
// greater (a NaN never is), z 0, into out. xmm0 left with the last vertex's v
void UIQuad_GetMaxUV(uint32_t quad, uint32_t out) {
    float u = at<float>(quad, 0x48), v = at<float>(quad, 0x4C);
    for (uint32_t i = 1; i < 4; i++) {
        const float nu = at<float>(quad, 0x48 + i * 0x14), nv = at<float>(quad, 0x4C + i * 0x14);
        if (nu > u) u = nu;
        if (nv > v) v = nv;
    }
    at<float>(out, 0) = u;
    at<float>(out, 4) = v;
    at<float>(out, 8) = 0.0f;
    t_ctx->xmm[0].f[0] = at<float>(quad, 0x88);
}

// a picture made (the picture in esi): its fade (+4) 1 (0x83eb20), flags (+0x10) 4, UIPicture's vtable, its quads'
// vector (+0x20) empty, its block (+0x2c) none, its name (+0x3c) made and set to the given one, its position (+0x14)
// the constant at 0x922eb8 and then (0, 0, 0), +0x30 0 and its scale (+0x34, +0x38) 1. Returns the picture
uint32_t UIPicture_Init(uint32_t picture, uint32_t name) {
    X86Context& ctx = *t_ctx;
    const float one = g(0x0083EB20);
    const uint32_t c = title_global<uint32_t>(0x00922EB8);
    at<float>(picture, 4) = one;
    at<uint8_t>(picture, 0x10) = 4;
    at<uint32_t>(picture, 0) = kPictureVtable;
    at<uint32_t>(picture, 0x14) = c;
    at<uint32_t>(picture, 0x18) = c;
    at<uint32_t>(picture, 0x1C) = c;
    at<uint32_t>(picture, 0x20) = 0;
    at<uint32_t>(picture, 0x24) = 0;
    at<uint32_t>(picture, 0x28) = 0;
    CallReg(&X86Context::ecx, picture + 0x3C, kStringInit, {0});
    CallReg(&X86Context::ecx, picture + 0x3C, kStringAssign, {name});
    at<float>(picture, 0x14) = 0.0f;
    at<float>(picture, 0x18) = 0.0f;
    at<uint32_t>(picture, 0x2C) = 0;
    at<float>(picture, 0x1C) = 0.0f;
    at<float>(picture, 0x30) = 0.0f;
    at<float>(picture, 0x34) = one;
    at<float>(picture, 0x38) = one;
    ctx.xmm[0] = {};
    ctx.xmm[1] = {};
    ctx.xmm[1].f[0] = one;
    return picture;
}

// a world picture made (the picture in ecx, its name in eax): a picture (UIPicture_Init), then its vtable 0x828df8
// and its world position (+0x40) the constant at 0x922eb8 and then (0, 0, 0). Returns the picture
uint32_t UIWorldPicture_Construct(uint32_t picture, uint32_t name) {
    UIPicture_Init(picture, name);
    const uint32_t c = title_global<uint32_t>(0x00922EB8);
    at<uint32_t>(picture, 0) = kWorldPictureVtable;
    at<uint32_t>(picture, 0x40) = c;
    at<uint32_t>(picture, 0x44) = c;
    at<uint32_t>(picture, 0x48) = c;
    t_ctx->xmm[0] = {};
    at<float>(picture, 0x40) = 0.0f;
    at<float>(picture, 0x44) = 0.0f;
    at<float>(picture, 0x48) = 0.0f;
    return picture;
}

// a world picture placed on screen: its world position (+0x40: x, y, z) projected (nglProjectPointCopy, from a copy
// (x, y, z, x) into it, both in the game's 16-aligned frame) and the screen x and y set through vtable +0x8c. eax
// the set's
uint32_t UIWorldPicture_UpdateScreenPos(uint32_t picture) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t frame = ((entry - 4) & ~15u) - 0x30;  // the game's esp after its pushes
    const uint32_t x = at<uint32_t>(picture, 0x40), y = at<uint32_t>(picture, 0x44), z = at<uint32_t>(picture, 0x48);
    const uint32_t point = frame + 0x10, copy = frame + 0x20;
    const uint32_t v[4] = {x, y, z, x};
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(point, i * 4) = v[i], at<uint32_t>(copy, i * 4) = v[i];
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].u[i] = v[i];
    ctx.xmm[1] = {};
    ctx.xmm[1].u[0] = y;
    ctx.esp = frame;
    Call(kProjectPoint, {point, copy});
    const uint32_t sy = at<uint32_t>(point, 4);
    const uint32_t eax = VCallEax(picture, at<uint32_t>(picture, 0), 0x8C, sy, {at<uint32_t>(point, 0), sy});
    ctx.esp = entry;
    return eax;
}

// an element's fade (the element in ecx, dt on the stack), when it is shown (vtable +0x30): fading in (flag 0x10 of
// +0x10) its fade (+4) goes up by dt / its time (+0xc), at 1 (0x83eb20) held there and the fade flags (0x30) cleared;
// fading out (0x20) it goes down, at 0 held there and flags 0x34 cleared. eax the show test's with its low byte the
// flags as left
uint32_t UIElement_UpdateFade(uint32_t element, float dt) {
    X86Context& ctx = *t_ctx;
    const uint32_t shown = VCallEax(element, at<uint32_t>(element, 0), 0x30, at<uint32_t>(element, 0));
    if (!(shown & 0xFF)) return shown;
    uint8_t flags = at<uint8_t>(element, 0x10);
    const uint32_t high = shown & ~0xFFu;
    if (flags & 0x10) {
        const float step = dt / at<float>(element, 0xC);
        const float fade = step + at<float>(element, 4);
        const float one = g(0x0083EB20);
        ctx.xmm[0] = {};
        ctx.xmm[0].f[0] = fade;
        at<float>(element, 4) = fade;
        if (fade >= one) {
            flags &= 0xCF;
            at<float>(element, 4) = one;
            at<uint8_t>(element, 0x10) = flags;
        }
    } else if (flags & 0x20) {
        const float step = dt / at<float>(element, 0xC);
        const float fade = at<float>(element, 4) - step;
        ctx.xmm[0] = {};
        ctx.xmm[0].f[0] = fade;
        at<float>(element, 4) = fade;
        if (0.0f >= fade) {
            flags &= 0xCB;
            at<float>(element, 4) = 0.0f;
            at<uint8_t>(element, 0x10) = flags;
        }
    }
    return high | flags;
}

// a picture's x squeezed or stretched for the screen's aspect about a centre (xmm0): each quad's 4 vertex xs (+0x40,
// 0x14 a vertex) and the picture's x (+0x14) become (x - centre) * scale + centre, scale 0.75 (0x83eb58) when wide
// (al), else 4/3 (0x83eb80). eax the quad count, or the last quad's pointer
uint32_t UIPicture_ScaleXForAspect(uint32_t picture, bool wide, float centre) {
    X86Context& ctx = *t_ctx;
    const float scale = wide ? g(0x0083EB58) : g(0x0083EB80);
    auto squeeze = [&](uint32_t addr) {
        float x = at<float>(addr, 0) - centre;
        x = x * scale;
        x = x + centre;
        at<float>(addr, 0) = x;
        return x;
    };
    uint32_t eax = at<uint32_t>(picture, 0x28);
    for (uint32_t i = 0; i < at<uint32_t>(picture, 0x28); i++) {
        const uint32_t quad = at<uint32_t>(at<uint32_t>(picture, 0x20), i * 4);
        for (uint32_t k = 0; k < 4; k++) squeeze(quad + 0x40 + k * 0x14);
        eax = at<uint32_t>(picture, 0x28);
    }
    const float last = squeeze(picture + 0x14);
    ctx.xmm[1] = {};
    ctx.xmm[1].f[0] = scale;
    ctx.xmm[2] = {};
    ctx.xmm[2].f[0] = last;
    return eax;
}

// every vertex of every quad of a picture given a colour's red, green and blue (the colour on the stack) with the
// vertex's own alpha; the green byte is left in the colour's own argument slot, as the game's code does. eax the
// quad count, or 0
uint32_t UIPicture_SetColorRGB(uint32_t picture, uint32_t color, uint32_t color_slot) {
    if (!at<uint32_t>(picture, 0x28)) return 0;
    const uint32_t r = (color >> 16) & 0xFF, gr = (color >> 8) & 0xFF, b = color & 0xFF;
    at<uint32_t>(color_slot, 0) = gr;
    for (uint32_t i = 0; i < at<uint32_t>(picture, 0x28); i++) {
        const uint32_t quad = at<uint32_t>(at<uint32_t>(picture, 0x20), i * 4);
        for (uint32_t v = 0; v < 4; v++) {
            const uint32_t alpha = at<uint8_t>(quad, 0x50 + v * 0x14 + 3);
            Call(kSetQuadVertexColor, {quad + 0x40, v, (((alpha << 8 | r) << 8) | gr) << 8 | b});
        }
    }
    return at<uint32_t>(picture, 0x28);
}

// every vertex of every quad of a picture given an alpha (times 255 (0x83eb8c) at the game's precision, truncated by
// _ftol) over its own colour. eax the quad count
uint32_t UIPicture_SetAlpha(uint32_t picture, float alpha) {
    X86Context& ctx = *t_ctx;
    uint32_t i = 0;
    if (!at<uint32_t>(picture, 0x28)) return 0;
    x87_push(ctx, X87(double(alpha) * double(g(0x0083EB8C))));
    const uint32_t entry = ctx.esp;
    ctx.esp = entry - 0x18;
    const uint32_t a = Call(kFtol, {}) & 0xFF;
    ctx.esp = entry;
    do {
        const uint32_t quad = at<uint32_t>(at<uint32_t>(picture, 0x20), i * 4);
        for (uint32_t v = 0; v < 4; v++) {
            const uint32_t color = at<uint32_t>(quad, 0x50 + v * 0x14);
            Call(kSetQuadVertexColor, {quad + 0x40, v, (a << 24) | (color & 0xFFFFFF)});
        }
        i++;
    } while (i < at<uint32_t>(picture, 0x28));
    return i;
}

// two colours multiplied byte by byte (each a * b / 255) into out (ecx); returns out
uint32_t Color_Modulate(uint32_t out, uint32_t a, uint32_t b) {
    for (uint32_t i = 0; i < 4; i++) {
        const int32_t product = int32_t(((a >> (i * 8)) & 0xFF) * ((b >> (i * 8)) & 0xFF));
        at<uint8_t>(out, i) = uint8_t(product / 255);
    }
    return out;
}

}  // namespace decomp

// the line in ecx
DECOMP_FUNC(003158A0) {
    ctx.eax = decomp::UITextLine_Dtor(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the lines in eax, the flags on the stack (ret 4)
DECOMP_FUNC(00012480) {
    ctx.eax = decomp::UITextLine_VecDeletingDtor(ctx.eax, uint8_t(decomp::Arg(ctx, 0)));
    ctx.esp += 4 + 4;
}

// the deleting destructors: the object in ecx, the flags on the stack (ret 4); they return the object
DECOMP_FUNC(00011700) {
    ctx.eax = decomp::UITextBase_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the text in esi
DECOMP_FUNC(00320790) {
    ctx.eax = decomp::UIText_Dtor(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00012460) {
    ctx.eax = decomp::UIText_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the picture in edi
DECOMP_FUNC(00316EC0) {
    ctx.eax = decomp::UIPicture_Dtor(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the setters: the object in ecx, the values on the stack (ret 4 or 8)
DECOMP_FUNC(000112F0) {
    decomp::UIElement_SetDepth(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.xmm[0].u[0] = decomp::Arg(ctx, 0), ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000113F0) {
    ctx.xmm[0] = {};
    ctx.eax = decomp::UITextBase_SetScale(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 0));
    ctx.ecx += 0x38;
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00011430) {
    ctx.xmm[0] = {};
    ctx.eax = decomp::UITextBase_SetScale(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.ecx += 0x38;
    ctx.edx = decomp::Arg(ctx, 1);
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(00011540) {
    ctx.xmm[0] = {};
    ctx.eax = decomp::UITextBase_SetPosition(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.ecx += 0x2C;
    ctx.edx = decomp::Arg(ctx, 1);
    ctx.esp += 4 + 8;
}

// the name and the text: ecx the text, the out on the stack (ret 4)
DECOMP_FUNC(000115D0) {
    ctx.eax = decomp::UITextBase_CopyString(ctx.ecx, 0x54, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000115F0) {
    ctx.eax = decomp::UITextBase_CopyString(ctx.ecx, 0x1C, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// ecx the text, dx and dy on the stack (ret 8)
DECOMP_FUNC(000114C0) {
    ctx.eax = decomp::UITextBase_MoveBy(ctx.ecx, decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1));
    ctx.esp += 4 + 8;
}

// ecx the text, the alignment on the stack (ret 4)
DECOMP_FUNC(000117A0) {
    ctx.eax = decomp::UIText_SetAlign(ctx.ecx, decomp::Arg(ctx, 0), 0x30, 0x10, 0x20);
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000117E0) {
    ctx.eax = decomp::UIText_SetAlign(ctx.ecx, decomp::Arg(ctx, 0), 0xC0, 0x40, 0x80);
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00011820) {
    ctx.xmm[0] = {};
    ctx.eax = decomp::UIText_SetScale(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00011870) {
    ctx.xmm[0] = {};
    ctx.eax = decomp::UIText_SetScale(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// ecx the picture; the size on the x87 stack
DECOMP_FUNC(00011A90) {
    ctx.eax = decomp::UIPicture_GetSize(ctx.ecx, 0);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00011AC0) {
    ctx.eax = decomp::UIPicture_GetSize(ctx.ecx, 1);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0030FB60) {
    ctx.eax = decomp::UITextBase_SetAlign(ctx.ecx, decomp::Arg(ctx, 0), 0xC0, 0x40, 0x80);
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0030FBA0) {
    ctx.eax = decomp::UITextBase_SetAlign(ctx.ecx, decomp::Arg(ctx, 0), 0x30, 0x10, 0x20);
    ctx.esp += 4 + 4;
}

// ecx the element, the alignment (a short) on the stack (ret 4)
DECOMP_FUNC(0030FC20) {
    ctx.eax = decomp::UIElement_SetAlign(ctx.ecx, uint16_t(decomp::Arg(ctx, 0)), ctx.eax);
    ctx.edx = (ctx.edx & 0xFFFF0000u) | (decomp::Arg(ctx, 0) & 0xFFFF);
    ctx.esp += 4 + 4;
}

// ecx the text, x and y on the stack (ret 8)
DECOMP_FUNC(00320570) {
    ctx.xmm[0] = {};
    ctx.eax = decomp::UIText_SetPosition(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// ecx the text; the height on the x87 stack
DECOMP_FUNC(0032BA80) {
    ctx.eax = decomp::UIText_GetTextHeight(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// ecx the picture, the rectangle on the stack (ret 0x10)
DECOMP_FUNC(00310110) {
    ctx.eax = decomp::UIPicture_SetRect(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    ctx.esp += 4 + 0x10;
}

// the quad in eax, dx and dy on the stack (ret 8)
DECOMP_FUNC(00310400) {
    ctx.eax = decomp::UIQuad_Translate(ctx.eax, decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1));
    ctx.esp += 4 + 8;
}

// the quad in eax: its vertices back at its own corner positions (+0)
DECOMP_FUNC(00310450) {
    ctx.eax = decomp::UIQuad_SetFromVectors(ctx.eax, ctx.eax, decomp::kSetQuadVertexPos);
    decomp::ReturnCdecl(ctx);
}

// the quad in eax, the corner positions in ecx
DECOMP_FUNC(00310480) {
    ctx.eax = decomp::UIQuad_SetFromVectors(ctx.eax, ctx.ecx, decomp::kSetQuadVertexPos);
    decomp::ReturnCdecl(ctx);
}

// the xs in eax, the quad and the ys on the stack (ret 8)
DECOMP_FUNC(003104B0) {
    ctx.eax = decomp::UIQuad_SetFromArrays(decomp::Arg(ctx, 0), ctx.eax, decomp::Arg(ctx, 1), decomp::kSetQuadVertexPos);
    ctx.esp += 4 + 8;
}

// the quad in eax, the corner uvs in ecx
DECOMP_FUNC(003104F0) {
    ctx.eax = decomp::UIQuad_SetFromVectors(ctx.eax, ctx.ecx, decomp::kSetQuadVertexUV);
    decomp::ReturnCdecl(ctx);
}

// the us in eax, the vs in ecx, the quad on the stack (ret 4)
DECOMP_FUNC(00310520) {
    ctx.eax = decomp::UIQuad_SetFromArrays(decomp::Arg(ctx, 0), ctx.eax, ctx.ecx, decomp::kSetQuadVertexUV);
    ctx.esp += 4 + 4;
}

// ecx the quad, eax the vertex, the color on the stack (ret 4)
DECOMP_FUNC(00317350) {
    ctx.eax = decomp::UIQuad_SetVertexColor(ctx.ecx, ctx.eax, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// eax the quad, esi the vertex, the alpha on the stack (ret 4)
DECOMP_FUNC(003172F0) {
    ctx.eax = decomp::UIQuad_SetVertexAlpha(ctx.eax, ctx.esi, decomp::ArgF(ctx, 0));
    ctx.esp += 4 + 4;
}

// eax the quad, ecx the vertex, the scale on the stack (ret 4)
DECOMP_FUNC(00322D10) {
    ctx.xmm[0] = {};
    ctx.eax = decomp::UIQuad_SetVertexAlphaScaled(ctx.eax, ctx.ecx, decomp::ArgF(ctx, 0));
    ctx.esp += 4 + 4;
}

// ecx the picture, the value on the stack (ret 4); eax the quad count
DECOMP_FUNC(003169C0) {
    ctx.xmm[0] = {};
    ctx.xmm[0].u[0] = decomp::Arg(ctx, 0);
    ctx.eax = decomp::UIPicture_SetDepth(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00316A10) {
    ctx.eax = decomp::UIPicture_ForEachQuad(ctx.ecx, decomp::kSetQuadFlags, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00316A50) {
    ctx.eax = decomp::UIPicture_ForEachQuad(ctx.ecx, decomp::kSetQuadTexture, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the quad in ecx, the out in eax
DECOMP_FUNC(00322BD0) {
    decomp::UIQuad_GetVertexExtent(ctx.ecx, ctx.eax, true);
    ctx.ecx = ctx.eax;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00322C70) {
    decomp::UIQuad_GetVertexExtent(ctx.ecx, ctx.eax, false);
    ctx.ecx = ctx.eax;
    decomp::ReturnCdecl(ctx);
}

// ecx the text, the spacing on the stack (ret 4)
DECOMP_FUNC(0030F880) {
    ctx.eax = decomp::UIText_SetLineSpacing(ctx.ecx, int32_t(decomp::Arg(ctx, 0)));
    ctx.esp += 4 + 4;
}

// the line in ecx
DECOMP_FUNC(003158D0) {
    ctx.eax = decomp::UITextLine_Construct(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// ecx the text; the height on the x87 stack
DECOMP_FUNC(00321030) {
    ctx.eax = decomp::UIText_GetLineHeight(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the quad in ecx, the out in eax
DECOMP_FUNC(00317240) {
    decomp::UIQuad_GetMaxUV(ctx.ecx, ctx.eax);
    ctx.ecx = ctx.eax;
    decomp::ReturnCdecl(ctx);
}

// the picture in esi, the name on the stack (ret 4)
DECOMP_FUNC(00317050) {
    ctx.eax = decomp::UIPicture_Init(ctx.esi, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the picture in ecx, the name in eax
DECOMP_FUNC(00321830) {
    ctx.eax = decomp::UIWorldPicture_Construct(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the picture in ecx
DECOMP_FUNC(0032C190) {
    ctx.eax = decomp::UIWorldPicture_UpdateScreenPos(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the element in ecx, dt on the stack (ret 4)
DECOMP_FUNC(00315E70) {
    ctx.eax = decomp::UIElement_UpdateFade(ctx.ecx, decomp::ArgF(ctx, 0));
    ctx.esp += 4 + 4;
}

// the picture in edx, wide in al, the centre in xmm0
DECOMP_FUNC(003166A0) {
    ctx.eax = decomp::UIPicture_ScaleXForAspect(ctx.edx, (ctx.eax & 0xFF) != 0, ctx.xmm[0].f[0]);
    decomp::ReturnCdecl(ctx);
}

// the picture in ecx, the colour on the stack (ret 4)
DECOMP_FUNC(00321940) {
    ctx.eax = decomp::UIPicture_SetColorRGB(ctx.ecx, decomp::Arg(ctx, 0), ctx.esp + 4);
    ctx.esp += 4 + 4;
}

// the picture in ecx, the alpha on the stack (ret 4)
DECOMP_FUNC(00321890) {
    ctx.eax = decomp::UIPicture_SetAlpha(ctx.ecx, decomp::ArgF(ctx, 0));
    ctx.esp += 4 + 4;
}

// the out in ecx, the two colours on the stack
DECOMP_FUNC(00316E20) {
    ctx.eax = decomp::Color_Modulate(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// A scrolling text, a text's alignment offsets, a picture's vertex alpha and transform reset, and a menu scrolled to
// an item.
namespace decomp {
namespace {

constexpr uint32_t X86Context::*kRegEax = &X86Context::eax;
constexpr uint32_t X86Context::*kRegEcx = &X86Context::ecx;
constexpr uint32_t X86Context::*kRegEdx = &X86Context::edx;

// a virtual method of an element (thiscall), the vtable in the register the game loads it into
uint32_t Virtual(uint32_t object, uint32_t slot, uint32_t X86Context::*vtable_reg, std::initializer_list<uint32_t> args,
                 std::initializer_list<RegArg> more = {}) {
    X86Context& c = *t_ctx;
    const uint32_t vtable = at<uint32_t>(object, 0);
    const uint32_t saved_eax = c.eax, saved_edx = c.edx;
    for (const RegArg& r : more) c.*r.reg = r.value;
    const uint32_t eax = c.eax, edx = c.edx;
    const uint32_t result = CallRegs(at<uint32_t>(vtable, slot),
                                     {{kRegEcx, object}, {kRegEax, vtable_reg == kRegEax ? vtable : eax},
                                      {kRegEdx, vtable_reg == kRegEdx ? vtable : edx}},
                                     args);
    c.eax = saved_eax, c.edx = saved_edx;
    return result;
}

// a method that leaves its float result on the x87 stack, taken as the game's fstp to a float takes it
float VirtualFloat(uint32_t object, uint32_t slot, uint32_t X86Context::*vtable_reg) {
    X86Context& ctx = *t_ctx;
    Virtual(object, slot, vtable_reg, {});
    const float v = float(X87_ST(0));
    x87_pop(ctx);
    return v;
}

// UIText_ScrollBy: a scrolling text (+0x94 set) moved by delta: its offset (+0x90) clamped between minus the text's
// height (its line count +0x78 times the line height +0x6c, less the box height +0x84 and at least it, or plus twice
// the box height when it wraps, +0x95) and 0 (the box height when it wraps); the lines moved by the change (vtable
// +0x70: 0, dy); the first (+0x88) and last (+0x8c) visible lines worked out again. eax the first line, or the flag
uint32_t UIText_ScrollBy(uint32_t text, float delta, uint32_t eax) {
    if (at<uint8_t>(text, 0x94) == 0) return eax & ~0xFFu;
    const float old = at<float>(text, 0x90);
    const bool wrap = at<uint8_t>(text, 0x95) != 0;
    const float pos = delta + old;
    at<float>(text, 0x90) = pos;
    float height = float(at<int32_t>(text, 0x78)) * at<float>(text, 0x6C);
    const int32_t box = at<int32_t>(text, 0x84);
    if (wrap) {
        const float twice = float(Wrap(uint32_t(box) * 2));
        height = height + twice;
    } else {
        const float b = float(box);
        height = height - b;
        if (b > height) height = b;
    }
    const float top = wrap ? float(box) : 0.0f;
    if (pos > top) at<float>(text, 0x90) = top;
    const float bottom = 0.0f - height;
    if (bottom > at<float>(text, 0x90)) at<float>(text, 0x90) = bottom;
    const float moved = at<float>(text, 0x90) - old;
    Virtual(text, 0x70, kRegEax, {0, Bits(moved)});
    const float one = g(0x0083EB20);
    const float inv = one / at<float>(text, 0x6C);
    const float scrolled = inv * at<float>(text, 0x90);
    const int32_t first = sse_cvtt(0.0f - scrolled);
    float last = float(at<int32_t>(text, 0x84)) * inv;
    last = last + float(first);
    last = last + one;
    at<int32_t>(text, 0x88) = first;
    at<int32_t>(text, 0x8C) = sse_cvtt(last);
    return uint32_t(first);
}

// UITextBase_ApplyAlignOffset: a point (x and y pointers) moved by the text's size for its alignment: by the whole
// width (vtable +0xd0) when right aligned (flag 0x20, vtable +0xd8), by half of it (0x83eb24) unless left aligned
// (0x10); the same for y by the height (vtable +0xd4) with 0x80 and 0x40. The script string passed by value (its
// argument slot) released at the end. eax the release's
uint32_t UITextBase_ApplyAlignOffset(uint32_t text, uint32_t x, uint32_t y, uint32_t string_slot) {
    const float height = VirtualFloat(text, 0xD4, kRegEax);
    const float width = VirtualFloat(text, 0xD0, kRegEdx);
    if (Virtual(text, 0xD8, kRegEax, {0x20}) & 0xFF) {
        at<float>(x, 0) = at<float>(x, 0) - width;
    } else if (!(Virtual(text, 0xD8, kRegEdx, {0x10}) & 0xFF)) {
        const float half = width * g(0x0083EB24);
        at<float>(x, 0) = at<float>(x, 0) - half;
    }
    if (Virtual(text, 0xD8, kRegEax, {0x80}) & 0xFF) {
        at<float>(y, 0) = at<float>(y, 0) - height;
    } else if (!(Virtual(text, 0xD8, kRegEdx, {0x40}) & 0xFF)) {
        const float half = height * g(0x0083EB24);
        at<float>(y, 0) = at<float>(y, 0) - half;
    }
    return CallRegs(kStringRelease, {{kRegEcx, string_slot}}, {});
}

// UIPicture_SetVertexScaledAlpha: every vertex of every quad given the alpha scale times its own alpha (the quad's
// +0x30, one float per vertex) times 255 (0x83eb8c) at the x87's precision, truncated by _ftol, over its colour.
// The game's frame at its depth for the call (entry the esp at entry). eax the quad count reached, or 0
uint32_t UIPicture_SetVertexScaledAlpha(uint32_t picture, float scale, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    uint32_t i = 0;
    if (!at<uint32_t>(picture, 0x28)) return 0;
    do {
        for (uint32_t v = 0; v < 4; v++) {
            const uint32_t quad = at<uint32_t>(at<uint32_t>(picture, 0x20), i * 4);
            const uint32_t color = at<uint32_t>(quad, 0x50 + v * 0x14);
            double a = X87(double(scale) * double(at<float>(quad, 0x30 + v * 4)));
            a = X87(a * double(g(0x0083EB8C)));
            x87_push(ctx, a);
            ctx.esp = entry - 0x20;
            const uint32_t alpha = Call(kFtol, {}) & 0xFF;
            ctx.esp = entry;
            Call(kSetQuadVertexColor, {quad + 0x40, v, (alpha << 24) | (color & 0xFFFFFF)});
        }
        i++;
    } while (i < at<uint32_t>(picture, 0x28));
    return i;
}

// UIPicture_ResetTransform: every quad's four vertices put back at their own positions (the quad's first 12 bytes per
// vertex: x, y), the centre (+0x14) set to the middle of the picture's bounds (UIPicture_GetBoundsMin and Max: min +
// (max - min) * 0.5, 0x83eb24), the scale (+0x34, +0x38) to 1 (0x83eb20) and the rotation (+0x30) to 0. eax the
// centre's address
uint32_t UIPicture_ResetTransform(uint32_t picture) {
    for (uint32_t i = 0; i < at<uint32_t>(picture, 0x28); i++) {
        const uint32_t quad = at<uint32_t>(at<uint32_t>(picture, 0x20), i * 4);
        for (uint32_t v = 0; v < 4; v++)
            Call(kSetQuadVertexPos, {quad + 0x40, v, at<uint32_t>(quad, v * 0xC), at<uint32_t>(quad, v * 0xC + 4)});
    }
    GuestArray<float, 8> buf({});
    const uint32_t lo = buf.addr(), hi = buf.addr() + 0x10;
    CallReg(kRegEax, picture, 0x0032C200, {lo});
    CallReg(kRegEax, picture, 0x0032C430, {hi});
    const float half = g(0x0083EB24);
    float c[3];
    for (uint32_t k = 0; k < 3; k++) {
        const float a = at<float>(lo, k * 4);
        float d = at<float>(hi, k * 4) - a;
        d = d * half;
        c[k] = d + a;
    }
    at<float>(picture, 0x14) = c[0];
    at<float>(picture, 0x34) = g(0x0083EB20);
    at<float>(picture, 0x38) = g(0x0083EB20);
    at<float>(picture, 0x18) = c[1];
    at<float>(picture, 0x30) = 0.0f;
    at<float>(picture, 0x1C) = c[2];
    return picture + 0x14;
}

// UIMenu_ScrollTo: the menu's first shown item (+0x20) set and its rows (+0x28) placed from it: hidden items (vtable
// +0x24, when the menu skips them, flag 0x40 of +0x2a) skipped, wrapping to item 0 past the count (+0x26) when the
// menu wraps (flag 2); each row at x +0xc and y +0x10 + row * the spacing (+0x14), less the margin (+0x18, twice it
// with flag 0x800) unless flag 0x400 (vtable +0x2c: x, y). eax the row count, or as given
uint32_t UIMenu_ScrollTo(uint32_t menu, uint32_t first, uint32_t eax) {
    int32_t item = int32_t(first);
    at<uint16_t>(menu, 0x20) = uint16_t(first);
    if (at<int16_t>(menu, 0x28) <= 0) return eax;
    int32_t row = 0;
    do {
        for (;;) {
            if (item < at<int16_t>(menu, 0x26)) {
                if (!((at<uint8_t>(menu, 0x2A) >> 6) & 1)) break;
                const uint32_t items = at<uint32_t>(menu, 4);
                const uint32_t it = at<uint32_t>(items, uint32_t(item) * 4);
                if (!(Virtual(it, 0x24, kRegEax, {}, {{kRegEdx, items}}) & 0xFF)) break;
            }
            item++;
            if (item < at<int16_t>(menu, 0x26)) continue;
            if (!((at<uint8_t>(menu, 0x2A) >> 1) & 1)) break;
            item = 0;
        }
        const uint32_t flags = uint32_t(int32_t(at<int16_t>(menu, 0x2A)));
        uint32_t y;
        if ((flags >> 10) & 1) {
            y = at<uint32_t>(menu, 0x14) * uint32_t(row);
        } else {
            uint32_t margin = at<uint32_t>(menu, 0x18);
            if ((flags >> 11) & 1) margin <<= 1;
            y = at<uint32_t>(menu, 0x14) * uint32_t(row) - margin;
        }
        y += at<uint32_t>(menu, 0x10);
        const uint32_t it = at<uint32_t>(at<uint32_t>(menu, 4), uint32_t(item) * 4);
        Virtual(it, 0x2C, kRegEdx, {Bits(float(at<int32_t>(menu, 0x0C))), Bits(float(int32_t(y)))}, {{kRegEax, y}});
        row++;
        item++;
    } while (row < at<int16_t>(menu, 0x28));
    return uint32_t(int32_t(at<int16_t>(menu, 0x28)));
}


// UITextBase_SetTransform: a text placed by a parent's matrix (m) and alpha. Relative (flag bit 0 of +0x10): its
// position (+0x2c, +0x30) moved by the matrix's translation (m +0x30, +0x34), its scale (+0x38, +0x3c) times the
// matrix's (m +0, +0x14), its alpha (vtable +0x88) its own (+4) times the parent's. Else its position the matrix's
// translation plus its base (+0x20, +0x24), its scale the matrix's times its base scale (+0x44, +0x48), its alpha the
// parent's
uint32_t UITextBase_SetTransform(uint32_t text, uint32_t m, float alpha) {
    const bool relative = at<uint8_t>(text, 0x10) & 1;
    if (relative) {
        at<float>(text, 0x2C) = at<float>(m, 0x30) + at<float>(text, 0x2C);
        at<float>(text, 0x30) = at<float>(m, 0x34) + at<float>(text, 0x30);
        at<float>(text, 0x38) = at<float>(m, 0) * at<float>(text, 0x38);
        at<float>(text, 0x3C) = at<float>(m, 0x14) * at<float>(text, 0x3C);
        const float a = at<float>(text, 4) * alpha;
        return Virtual(text, 0x88, kRegEax, {Bits(a)});
    }
    at<float>(text, 0x2C) = at<float>(m, 0x30) + at<float>(text, 0x20);
    at<float>(text, 0x30) = at<float>(text, 0x24) + at<float>(m, 0x34);
    at<float>(text, 0x38) = at<float>(m, 0) * at<float>(text, 0x44);
    at<float>(text, 0x3C) = at<float>(m, 0x14) * at<float>(text, 0x48);
    return Virtual(text, 0x88, kRegEdx, {Bits(alpha)}, {{kRegEax, Bits(alpha)}});
}

// UIPicture_SetTransform: every quad placed by the parent's matrix (0x332b90: ecx the matrix, the quad and the
// relative flag on the stack, xmm2 the picture's depth +8), then the alpha (vtable +0x7c) its own (+4) times the
// parent's when relative (flag bit 0 of +0x10), else the parent's; the flag's bit 0 set afterwards. eax the alpha
// call's with its low byte the new flags
uint32_t UIPicture_SetTransform(uint32_t picture, uint32_t m, float alpha) {
    X86Context& ctx = *t_ctx;
    for (uint32_t i = 0; i < at<uint32_t>(picture, 0x28); i++) {
        const uint32_t quad = at<uint32_t>(at<uint32_t>(picture, 0x20), i * 4);
        ctx.xmm[2] = {};
        ctx.xmm[2].f[0] = at<float>(picture, 8);
        CallRegs(0x00332B90, {{kRegEcx, m}, {kRegEdx, quad}, {kRegEax, at<uint8_t>(picture, 0x10) & 1u}},
                 {quad, at<uint8_t>(picture, 0x10) & 1u});
    }
    uint32_t eax;
    if (at<uint8_t>(picture, 0x10) & 1) {
        const float a = at<float>(picture, 4) * alpha;
        eax = Virtual(picture, 0x7C, kRegEax, {Bits(a)});
    } else {
        eax = Virtual(picture, 0x7C, kRegEdx, {Bits(alpha)}, {{kRegEax, Bits(alpha)}});
    }
    const uint8_t flags = at<uint8_t>(picture, 0x10) | 1;
    at<uint8_t>(picture, 0x10) = flags;
    return (eax & ~0xFFu) | flags;
}

// UIText_SetTransform: as UITextBase_SetTransform for a text of lines, its y scale the matrix's with the sign flipped
// (0x82e0b4): relative (flag bit 0 of +0x10), its position moved and its scale multiplied; else its position the
// matrix's translation plus its base (+0x20, +0x24) and its scale the matrix's (z 0); its line height (+0x6c) its
// spacing (+0x68) times the y scale, the alpha set (vtable +0x88) and the lines laid out again (UIText_LayoutLines,
// esi the text). eax the layout's
uint32_t UIText_SetTransform(uint32_t text, uint32_t m, float alpha) {
    const bool relative = at<uint8_t>(text, 0x10) & 1;
    const float flipped = std::bit_cast<float>(title_global<uint32_t>(0x0082E0B4) ^ at<uint32_t>(m, 0x14));
    if (relative) {
        const float y = at<float>(text, 0x30) + at<float>(m, 0x34);
        at<float>(text, 0x2C) = at<float>(m, 0x30) + at<float>(text, 0x2C);
        at<float>(text, 0x30) = y;
        at<float>(text, 0x34) = 0.0f;
        at<float>(text, 0x38) = at<float>(m, 0) * at<float>(text, 0x38);
        at<float>(text, 0x3C) = flipped * at<float>(text, 0x3C);
    } else {
        const float y = at<float>(text, 0x24) + at<float>(m, 0x34);
        at<float>(text, 0x2C) = at<float>(m, 0x30) + at<float>(text, 0x20);
        at<float>(text, 0x30) = y;
        at<float>(text, 0x34) = 0.0f;
        at<float>(text, 0x38) = at<float>(m, 0);
        at<float>(text, 0x3C) = flipped;
        at<float>(text, 0x40) = 0.0f;
    }
    at<float>(text, 0x6C) = at<float>(text, 0x68) * at<float>(text, 0x3C);
    uint32_t eax;
    if (relative) {
        const float a = at<float>(text, 4) * alpha;
        eax = Virtual(text, 0x88, kRegEax, {Bits(a)});
    } else {
        eax = Virtual(text, 0x88, kRegEdx, {Bits(alpha)}, {{kRegEax, Bits(alpha)}});
    }
    return CallRegs(kLayoutLines, {{&X86Context::esi, text}, {kRegEax, eax}}, {});
}
}  // namespace
}  // namespace decomp

// thiscall: the text in ecx, the delta on the stack (ret 4)
DECOMP_FUNC(0030F730) {
    ctx.eax = decomp::UIText_ScrollBy(ctx.ecx, decomp::ArgF(ctx, 0), ctx.eax);
    ctx.esp += 4 + 4;
}

// thiscall: the text in ecx; x, y and the string (by value) on the stack (ret 0xc)
DECOMP_FUNC(0030FA60) {
    ctx.eax = decomp::UITextBase_ApplyAlignOffset(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 12);
    ctx.esp += 4 + 12;
}

// thiscall: the picture in ecx, the scale on the stack (ret 4)
DECOMP_FUNC(0032CAD0) {
    ctx.eax = decomp::UIPicture_SetVertexScaledAlpha(ctx.ecx, decomp::ArgF(ctx, 0), ctx.esp);
    ctx.esp += 4 + 4;
}

// thiscall: the picture in ecx
DECOMP_FUNC(0032C660) {
    ctx.eax = decomp::UIPicture_ResetTransform(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// thiscall: the menu in ecx, the first item on the stack (ret 4)
DECOMP_FUNC(00314E70) {
    ctx.eax = decomp::UIMenu_ScrollTo(ctx.ecx, decomp::Arg(ctx, 0), ctx.eax);
    ctx.esp += 4 + 4;
}

// thiscall: the text in ecx; the matrix and the alpha on the stack (ret 8)
DECOMP_FUNC(0032BC00) {
    ctx.eax = decomp::UITextBase_SetTransform(ctx.ecx, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1));
    ctx.esp += 4 + 8;
}

// thiscall: the picture in ecx; the matrix and the alpha on the stack (ret 8)
DECOMP_FUNC(00337460) {
    ctx.eax = decomp::UIPicture_SetTransform(ctx.ecx, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1));
    ctx.esp += 4 + 8;
}

// thiscall: the text in ecx; the matrix and the alpha on the stack (ret 8)
DECOMP_FUNC(0032AF10) {
    ctx.eax = decomp::UIText_SetTransform(ctx.ecx, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1));
    ctx.esp += 4 + 8;
}

// UIText_DrawLines and its text colour.
namespace decomp {
namespace {

// UIText_DrawLines (thiscall: the text; the first line and the end, ret 8): when the text is shown (its +0x30 method)
// the lines from first (at least 0) to end (at most the count +0x78) drawn, each but a hidden one (+0 type 8) or an
// empty one (its text +0x14 against "", 0x11d7c0) by UITextLine_Draw (0x320ce0, esi the line): the depth (the
// element's +0x28 method, on the x87 stack), the colour (+0x50, through 0x315cd0 when flag 8 of +0x5c is set; its
// alpha times the fade +4), the button colour +0x60, the scale +0x38, +0x3c, the button scale +0x64 and drop +0x70.
// The game keeps the line's offset (32 per line) and the lines left in its two argument slots, and the colours in its
// frame
uint32_t UIText_DrawLines(uint32_t text) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t first_slot = entry + 4, end_slot = entry + 8;
    const uint32_t colour_local = entry - 0x0C, alpha_local = entry - 8;
    ctx.esp = entry - 0x10;  // sub esp 0xc, push edi
    auto done = [&](uint32_t eax) {
        ctx.esp = entry;
        return eax;
    };
    uint32_t vtable = at<uint32_t>(text, 0);
    uint32_t eax = CallRegs(at<uint32_t>(vtable, 0x30), {{&X86Context::ecx, text}, {&X86Context::eax, vtable}, {&X86Context::edi, text}}, {});
    if ((eax & 0xFF) == 0) return done(eax);
    if (int32_t(kernel::R32(first_slot)) < 0) kernel::W32(first_slot, 0);
    eax = at<uint32_t>(text, 0x78);
    if (int32_t(kernel::R32(end_slot)) > int32_t(eax)) kernel::W32(end_slot, eax);
    const uint32_t base_colour = at<uint32_t>(text, 0x50);
    ctx.esp = entry - 0x14;  // push esi
    kernel::W32(colour_local, base_colour);
    if (at<uint8_t>(text, 0x5C) & 8) {
        const uint32_t p = CallRegs(0x00315CD0, {{&X86Context::eax, at<uint32_t>(text, 0x14)}, {&X86Context::ecx, base_colour},
                                                 {&X86Context::edx, base_colour}, {&X86Context::esi, alpha_local},
                                                 {&X86Context::edi, text}}, {base_colour});
        kernel::W32(colour_local, kernel::R32(p));
    }
    const uint32_t alpha = kernel::R32(colour_local) >> 24;
    kernel::W32(alpha_local, alpha);
    ctx.esp = entry - 0x1C;  // push ebx, ebp
    x87_push(ctx, X87(double(int32_t(alpha)) * double(at<float>(text, 4))));
    const uint32_t faded = CallRegs(kFtol, {{&X86Context::ecx, alpha}, {&X86Context::edi, text}}, {});
    const uint32_t colour = ((faded & 0xFF) << 24) | (kernel::R32(colour_local) & 0x00FFFFFFu);
    const uint32_t button = at<uint32_t>(text, 0x60);
    kernel::W32(alpha_local, button);
    const uint32_t first = kernel::R32(first_slot);
    eax = kernel::R32(end_slot);
    if (int32_t(first) >= int32_t(eax)) return done(eax);
    uint32_t offset = first << 5;
    uint32_t left = eax - first;
    kernel::W32(first_slot, offset);
    kernel::W32(end_slot, left);
    do {
        const uint32_t line = at<uint32_t>(text, 0x80) + offset;
        if (at<uint32_t>(line, 0) != 8) {
            const uint32_t same = CallRegs(0x0011D7C0, {{&X86Context::eax, line + 0x14}, {&X86Context::ecx, at<uint32_t>(line, 0)},
                                                        {&X86Context::ebx, colour}, {&X86Context::esi, offset},
                                                        {&X86Context::edi, text}, {&X86Context::ebp, button}},
                                           {line + 0x14, 0x0082DFEB});
            if ((same & 0xFF) == 0) {
                const uint32_t drop = at<uint32_t>(text, 0x70), scale = at<uint32_t>(text, 0x64);
                const uint32_t sy = at<uint32_t>(text, 0x3C), sx = at<uint32_t>(text, 0x38);
                ctx.esp = entry - 0x34;  // the six arguments of UITextLine_Draw pushed before the depth is read
                kernel::W32(entry - 0x20, drop);
                kernel::W32(entry - 0x24, scale);
                kernel::W32(entry - 0x28, sy);
                kernel::W32(entry - 0x2C, sx);
                kernel::W32(entry - 0x30, button);
                kernel::W32(entry - 0x34, colour);
                vtable = at<uint32_t>(text, 0);
                CallRegs(at<uint32_t>(vtable, 0x28), {{&X86Context::ecx, text}, {&X86Context::edx, vtable}, {&X86Context::eax, sy},
                                                       {&X86Context::ebx, colour}, {&X86Context::esi, offset},
                                                       {&X86Context::edi, text}, {&X86Context::ebp, button}}, {});
                const float depth = float(PopSt0());
                ctx.esp = entry - 0x1C;
                CallRegs(0x00320CE0, {{&X86Context::eax, kernel::R32(first_slot)}, {&X86Context::ebx, colour},
                                      {&X86Context::esi, at<uint32_t>(text, 0x80) + kernel::R32(first_slot)},
                                      {&X86Context::edi, text}, {&X86Context::ebp, button}},
                         {std::bit_cast<uint32_t>(depth), colour, button, sx, sy, scale, drop});
                offset = kernel::R32(first_slot);
            }
        }
        left = kernel::R32(end_slot) - 1;
        offset += 0x20;
        kernel::W32(first_slot, offset);
        kernel::W32(end_slot, left);
    } while (left != 0);
    return done(left);
}

}  // namespace
}  // namespace decomp

// thiscall: the text in ecx; the first line and the end (ret 8)
DECOMP_FUNC(0032BAB0) {
    ctx.eax = decomp::UIText_DrawLines(ctx.ecx);
    ctx.esp += 4 + 8;
}
