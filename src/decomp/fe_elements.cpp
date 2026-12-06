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
constexpr uint32_t kSetQuadDepth = 0x0005DF20;     // a quad's depth (quad, depth; cdecl)
constexpr uint32_t kSetQuadFlags = 0x0005DE30;     // a quad's flags (quad, flags; cdecl)
constexpr uint32_t kSetQuadTexture = 0x0005DE20;   // a quad's texture (quad, texture; cdecl)
constexpr uint32_t kBoundsMin = 0x0032C200;        // UIPicture_GetBoundsMin (eax the picture, the out on the stack, ret 4)
constexpr uint32_t kBoundsMax = 0x0032C430;        // UIPicture_GetBoundsMax (the same)

constexpr uint32_t kElementVtable = 0x00829244;   // UIElement
constexpr uint32_t kTextBaseVtable = 0x008298B8;  // UITextBase
constexpr uint32_t kTextVtable = 0x0082A450;      // UIText
constexpr uint32_t kPictureVtable = 0x0082A2C0;   // UIPicture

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
