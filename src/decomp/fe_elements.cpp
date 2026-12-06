// The front end's elements (texts, text lines and pictures): their destructors, decompiled.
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
constexpr uint32_t kPtrVectorResize = 0x00013970;  // a pointer vector resized (esi the vector, ebx the size)
constexpr uint32_t kReleaseTexture = 0x00063630;   // a texture released (cdecl)

constexpr uint32_t kElementVtable = 0x00829244;   // UIElement
constexpr uint32_t kTextBaseVtable = 0x008298B8;  // UITextBase
constexpr uint32_t kTextVtable = 0x0082A450;      // UIText
constexpr uint32_t kPictureVtable = 0x0082A2C0;   // UIPicture

// a free of a block the object owns at off, the pointer cleared after
void FreeOwned(uint32_t object, uint32_t off) {
    if (const uint32_t block = at<uint32_t>(object, off)) {
        Call(kFree, {block});
        at<uint32_t>(object, off) = 0;
    }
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
