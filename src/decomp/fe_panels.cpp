// Front-end panels and texts, decompiled: a panel file's elements loaded into a new panel, a panel's text element made
// from the file, a text made and measured, texts and pictures copied, a text's lines made, and the bonus screens' item
// texts (characters, vehicles, weapons).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

#include <utility>

namespace decomp {
namespace {

constexpr uint32_t X86Context::*kEax = &X86Context::eax;
constexpr uint32_t X86Context::*kEcx = &X86Context::ecx;
constexpr uint32_t X86Context::*kEdx = &X86Context::edx;
constexpr uint32_t X86Context::*kEbx = &X86Context::ebx;
constexpr uint32_t X86Context::*kEsi = &X86Context::esi;
constexpr uint32_t X86Context::*kEdi = &X86Context::edi;

constexpr uint32_t kSprintf = 0x001EE901;   // sprintf (cdecl; keeps a stack address, so called at the game's esp)
constexpr uint32_t kStrncpy = 0x001EED80;   // strncpy (cdecl)
constexpr uint32_t kAlloc = 0x00042C10;     // Z_Malloc (cdecl, the size)

// Panel_Load (esi the panel file's data, edi the panel; the name, ret 4): false (al 0) without data; else the name
// copied into the panel (+0x1d, 0x40 bytes), the element defaults made in the 16-aligned frame (the three vectors
// 0x82e160, 0x82e170, 0x82e180 scaled by 0x82e140, the colour words 0x82e290..0x82e29c) and each element of the file
// (a little-endian count first) read by Panel_ParseElement (0x3370d0: ecx the panel; the data, the read offset, the
// defaults); true (al 1)
uint32_t Panel_Load(uint32_t data, uint32_t panel, uint32_t name, uint32_t eax) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t a = ((entry - 4) & ~15u) - 0x4C;  // push ebp, the aligned frame
    ctx.esp = a - 4;                                 // push ebx
    const uint32_t offset = a + 8, defaults = a + 0x0C;
    kernel::W32(offset, 0);
    if (data == 0) {
        ctx.esp = entry;
        return eax & ~0xFFu;
    }
    Call(kStrncpy, {panel + 0x1D, name, 0x40});
    const float scale = g(0x0082E140);
    for (int i = 0; i < 4; i++) ctx.xmm[0].f[i] = scale;
    for (uint32_t v = 0; v < 3; v++)
        for (uint32_t i = 0; i < 4; i++) {
            ctx.xmm[1].f[i] = at<float>(0x0082E160 + v * 0x10, i * 4) * scale;
            title_global<float>(defaults + v * 0x10 + i * 4) = ctx.xmm[1].f[i];
        }
    for (uint32_t i = 0; i < 4; i++) kernel::W32(defaults + 0x30 + i * 4, title_global<uint32_t>(0x0082E290 + i * 4));
    const uint32_t read = kernel::R32(offset);
    const uint32_t count = uint32_t(title_global<uint8_t>(data + read)) | uint32_t(title_global<uint8_t>(data + read + 1)) << 8 |
                           uint32_t(title_global<uint8_t>(data + read + 2)) << 16 | uint32_t(title_global<uint8_t>(data + read + 3)) << 24;
    eax = read + 4;
    kernel::W32(offset, eax);
    for (int32_t n = int32_t(count); n > 0; n--)
        eax = CallRegs(0x003370D0, {{kEax, defaults}, {kEcx, panel}, {kEbx, uint32_t(n)}, {kEsi, data}, {kEdi, panel}},
                       {data, offset, defaults});
    ctx.esp = entry;
    return (eax & ~0xFFu) | 1;
}

// FE_LoadPanel (the name and the panel file's data): a panel made (0x60 bytes: cleared, +0x18 -1), the file's
// elements loaded into it (Panel_Load), and the panel registered by its name (0x32a910: eax the panel, edx the name;
// the panel list 0x95f8d0)
uint32_t FE_LoadPanel(uint32_t name, uint32_t data) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    ctx.esp = entry - 0x0C;  // push ebx, esi, edi
    uint32_t panel = Call(kAlloc, {0x60});
    if (panel != 0) {
        for (uint32_t k = 0; k < 0x18; k += 4) at<uint32_t>(panel, k) = 0;
        at<uint32_t>(panel, 0x18) = 0xFFFFFFFFu;
        at<uint8_t>(panel, 0x1C) = 0;
    }
    CallRegs(0x00337380, {{kEax, panel}, {kEcx, 0}, {kEbx, name}, {kEsi, data}, {kEdi, panel}}, {name});
    const uint32_t result = CallRegs(0x0032A910, {{kEax, panel}, {kEdx, name}, {kEbx, name}, {kEsi, data}, {kEdi, panel}}, {0x0095F8D0});
    ctx.esp = entry;
    return result;
}

}  // namespace

// UIText_Construct (the text and seven stack words, ecx and edx too; ret 0x20): the text base made (0x315b10, esi the
// text: the first word, "" (0x82dfeb), words two to six, edx, ecx and the last word), then as a UIText (vtable
// 0x82a450): no lines (+0x78..+0x80), +0x84..+0x96 cleared, the button colour white (+0x60), the button scale 1 (+0x64),
// drop 0 (+0x70), +0x74 -1; its line height measured (nglGetTextExtent 0x65f00 of "W" (0x82d764) in its font, by
// its scale; the font from 0x95f8d4 by the type +0x18, none for 7 and 8) into +0x68 and +0x6c. The game builds the
// colour in its first argument's slot and has the extent written into its first and last
uint32_t UIText_Construct(uint32_t ecx, uint32_t edx) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t text = Arg(ctx, 0);
    uint32_t w[8];
    for (uint32_t i = 0; i < 8; i++) w[i] = Arg(ctx, i);
    ctx.esp = entry - 4;  // push esi
    CallRegs(0x00315B10, {{kEax, w[3]}, {kEcx, w[2]}, {kEdx, w[1]}, {kEsi, text}},
             {w[1], 0x0082DFEB, w[2], w[3], w[4], w[5], w[6], edx, ecx, w[7]});
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0, ctx.xmm[1].u[i] = 0;
    ctx.xmm[1].f[0] = g(0x0083EB20);
    at<uint32_t>(text, 0) = 0x0082A450;
    kernel::W32(entry + 4, 0xFFFFFFFFu);
    for (const uint32_t o : {0x78u, 0x7Cu, 0x80u, 0x84u, 0x88u, 0x8Cu, 0x90u}) at<uint32_t>(text, o) = 0;
    for (const uint32_t o : {0x94u, 0x95u, 0x96u}) at<uint8_t>(text, o) = 0;
    at<float>(text, 0x64) = g(0x0083EB20);
    at<uint32_t>(text, 0x70) = 0;
    at<uint32_t>(text, 0x60) = 0xFFFFFFFFu;
    const uint32_t type = at<uint32_t>(text, 0x18);
    at<uint32_t>(text, 0x74) = 0xFFFFFFFFu;
    const uint32_t font = (type == 7 || type == 8) ? 0 : title_global<uint32_t>(type * 4 + 0x0095F8D4);
    CallRegs(0x00065F00, {{kEax, font}, {kEcx, entry + 0x20}, {kEdx, entry + 4}, {kEsi, text}},
             {font, 0x0082D764, entry + 0x20, entry + 4, at<uint32_t>(text, 0x38), at<uint32_t>(text, 0x3C)});
    const int32_t height = int32_t(kernel::R32(entry + 4));
    double h = double(height);
    if (height < 0) h = X87(h + double(g(0x0083EB2C)));
    at<float>(text, 0x68) = float(h);
    at<float>(text, 0x6C) = float(h);
    ctx.esp = entry;
    return text;
}

namespace {

// a bonus screen's item texts (esi the menu; the item is its +0x22): its title "%d"-style text (the item number and
// name, the names at names) into the text +0x3c, its description into the text +0x44 (its +0x140 method: width 300,
// no limit), and its count line into the text +0x40: the name and the item's number read from the bonus stats
// (0x312e30 of 0x95f924 into the frame), picked by the game's jump table (cases up to max; 0 past it). The text is
// printed into the game's 0x68-byte frame, at its esp (sprintf)
uint32_t BonusItemSetText(uint32_t menu, uint32_t names, uint32_t title, uint32_t description, uint32_t max, uint32_t table,
                          std::initializer_list<std::pair<uint32_t, uint32_t>> cases) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t buffer = entry - 0x68, stats = entry - 0x48;
    ctx.esp = buffer;
    auto item = [&] { return uint32_t(int32_t(at<int16_t>(menu, 0x22))); };
    uint32_t i = item();
    Call(kSprintf, {buffer, title, i + 1, at<uint32_t>(menu, i * 4 + names)});
    uint32_t object = at<uint32_t>(menu, 0x3C), vtable = at<uint32_t>(object, 0);
    CallRegs(at<uint32_t>(vtable, 0x6C), {{kEax, vtable}, {kEcx, object}, {kEdx, buffer}, {kEsi, menu}}, {buffer});
    i = item();
    Call(kSprintf, {buffer, description, i + 1, at<uint32_t>(menu, i * 4 + names)});
    object = at<uint32_t>(menu, 0x44), vtable = at<uint32_t>(object, 0);
    CallRegs(at<uint32_t>(vtable, 0x140), {{kEax, vtable}, {kEcx, object}, {kEdx, buffer}, {kEsi, menu}}, {buffer, 0x12C, 0xBF800000});
    CallRegs(0x00312E30, {{kEax, stats}, {kEsi, menu}}, {0x0095F924, stats});
    i = item();
    uint32_t value = 0;
    if (i <= max) {
        const uint32_t target = at<uint32_t>(table, i * 4);
        for (const auto& [address, field] : cases)
            if (address == target) value = kernel::R32(stats + field);
    }
    Call(kSprintf, {buffer, 0x0082BB5C, at<uint32_t>(menu, i * 4 + names), value});
    object = at<uint32_t>(menu, 0x40), vtable = at<uint32_t>(object, 0);
    const uint32_t eax = CallRegs(at<uint32_t>(vtable, 0x6C), {{kEax, vtable}, {kEcx, object}, {kEdx, buffer}, {kEsi, menu}}, {buffer});
    ctx.esp = entry;
    return eax;
}

// FE_BonusCharacterSetText (esi the menu): the character's three texts, each the item number printed into the game's
// 0x20-byte frame: its name (0x82b7b4) into the text +0x68, its two descriptions (0x82b7a0, 0x82b78c) into the texts
// +0x6c and +0x70 by their +0x140 method (width 300, no limit)
uint32_t FE_BonusCharacterSetText(uint32_t menu) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t buffer = entry - 0x20;
    ctx.esp = buffer;
    uint32_t n = uint32_t(int32_t(at<int16_t>(menu, 0x22))) + 1;
    Call(kSprintf, {buffer, 0x0082B7B4, n});
    uint32_t object = at<uint32_t>(menu, 0x68), vtable = at<uint32_t>(object, 0);
    CallRegs(at<uint32_t>(vtable, 0x6C), {{kEax, buffer}, {kEcx, object}, {kEdx, vtable}, {kEsi, menu}}, {buffer});
    n = uint32_t(int32_t(at<int16_t>(menu, 0x22))) + 1;
    Call(kSprintf, {buffer, 0x0082B7A0, n});
    object = at<uint32_t>(menu, 0x6C), vtable = at<uint32_t>(object, 0);
    CallRegs(at<uint32_t>(vtable, 0x140), {{kEax, vtable}, {kEcx, object}, {kEdx, buffer}, {kEsi, menu}}, {buffer, 0x12C, 0xBF800000});
    n = uint32_t(int32_t(at<int16_t>(menu, 0x22))) + 1;
    Call(kSprintf, {buffer, 0x0082B78C, n});
    object = at<uint32_t>(menu, 0x70), vtable = at<uint32_t>(object, 0);
    const uint32_t eax = CallRegs(at<uint32_t>(vtable, 0x140), {{kEax, buffer}, {kEcx, object}, {kEdx, vtable}, {kEsi, menu}},
                                  {buffer, 0x12C, 0xBF800000});
    ctx.esp = entry;
    return eax;
}

// UITextBase_CopyFrom (thiscall: the text; the source, ret 4): the element's fields (+4..+0x10) copied, the text's
// own block (+0x14, 16 bytes) freed and copied anew, the type (+0x18), the text (+0x1c, a script string assigned by
// 0x11d600), the position, scale and the vectors at +0x2c..+0x4c, +0x50, the name (+0x54), +0x58 and +0x5c copied
uint32_t UITextBase_CopyFrom(uint32_t text, uint32_t source) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    ctx.esp = entry - 0x0C;  // push ebx, esi, edi
    for (const uint32_t o : {4u, 8u, 0x0Cu}) at<uint32_t>(text, o) = at<uint32_t>(source, o);
    at<uint8_t>(text, 0x10) = at<uint8_t>(source, 0x10);
    if (const uint32_t block = at<uint32_t>(text, 0x14)) {
        CallRegs(0x000428D0, {{kEbx, 0}, {kEsi, text}, {kEdi, source}}, {block});
        at<uint32_t>(text, 0x14) = 0;
    }
    if (at<uint32_t>(source, 0x14) != 0) {
        const uint32_t copy = CallRegs(kAlloc, {{kEbx, 0}, {kEsi, text}, {kEdi, source}}, {0x10});
        if (copy != 0) {
            const uint32_t from = at<uint32_t>(source, 0x14);
            for (uint32_t k = 0; k < 0x10; k += 4) at<uint32_t>(copy, k) = at<uint32_t>(from, k);
        }
        at<uint32_t>(text, 0x14) = copy;
    } else {
        at<uint32_t>(text, 0x14) = 0;
    }
    at<uint32_t>(text, 0x18) = at<uint32_t>(source, 0x18);
    CallRegs(0x0011D600, {{kEax, source + 0x1C}, {kEcx, text + 0x1C}, {kEsi, text}, {kEdi, source}}, {source + 0x1C});
    for (uint32_t k = 0x20; k < 0x50; k += 4) at<uint32_t>(text, k) = at<uint32_t>(source, k);
    at<uint32_t>(text, 0x50) = at<uint32_t>(source, 0x50);
    const uint32_t eax = CallRegs(0x0011D600, {{kEax, source + 0x54}, {kEcx, text + 0x54}, {kEsi, text}, {kEdi, source}}, {source + 0x54});
    at<uint8_t>(text, 0x5C) = at<uint8_t>(source, 0x5C);
    at<uint32_t>(text, 0x58) = at<uint32_t>(source, 0x58);
    ctx.esp = entry;
    return eax;
}

// UIPicture_CopyFrom (thiscall: the picture; the source, ret 4): the element's fields (+4..+0x10) copied, the name
// (+0x3c, assigned by 0x11d600), +0x30..+0x38, the block +0x2c (0x34 bytes) copied anew, each quad (0xa8 bytes) copied
// anew and added to the quads (+0x20, 0x138c0; the game keeps each copy in its argument's slot), the scale (+0x14,
// +0x18) copied and +0x1c 0
uint32_t UIPicture_CopyFrom(uint32_t picture, uint32_t source) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t slot = entry + 4;
    ctx.esp = entry - 0x20;  // sub esp 0x10, push ebx, ebp, esi, edi
    for (const uint32_t o : {4u, 8u, 0x0Cu}) at<uint32_t>(picture, o) = at<uint32_t>(source, o);
    at<uint8_t>(picture, 0x10) = at<uint8_t>(source, 0x10);
    CallRegs(0x0011D600, {{kEcx, picture + 0x3C}, {kEbx, source}, {&X86Context::ebp, picture}}, {source + 0x3C});
    for (const uint32_t o : {0x30u, 0x34u, 0x38u}) at<uint32_t>(picture, o) = at<uint32_t>(source, o);
    if (at<uint32_t>(source, 0x2C) != 0) {
        const uint32_t copy = CallRegs(kAlloc, {{kEbx, source}, {&X86Context::ebp, picture}}, {0x34});
        if (copy != 0) {
            const uint32_t from = at<uint32_t>(source, 0x2C);
            for (uint32_t k = 0; k < 0x34; k += 4) at<uint32_t>(copy, k) = at<uint32_t>(from, k);
        }
        at<uint32_t>(picture, 0x2C) = copy;
    } else {
        at<uint32_t>(picture, 0x2C) = 0;
    }
    kernel::W32(entry - 0x10, 0);
    for (uint32_t i = 0; int32_t(i) < int32_t(at<uint32_t>(source, 0x28)); i++) {
        const uint32_t quad = CallRegs(kAlloc, {{kEbx, source}, {&X86Context::ebp, picture}, {kEdi, i}}, {0xA8});
        if (quad != 0) {
            const uint32_t from = at<uint32_t>(at<uint32_t>(source, 0x20), i * 4);
            for (uint32_t k = 0; k < 0xA8; k += 4) at<uint32_t>(quad, k) = at<uint32_t>(from, k);
        }
        kernel::W32(slot, quad);
        CallRegs(0x000138C0, {{kEax, slot}, {kEbx, source}, {&X86Context::ebp, picture}, {kEsi, picture + 0x20}, {kEdi, i}}, {slot});
        kernel::W32(entry - 0x10, i + 1);
    }
    at<uint32_t>(picture, 0x14) = at<uint32_t>(source, 0x14);
    at<uint32_t>(picture, 0x18) = at<uint32_t>(source, 0x18);
    at<uint32_t>(picture, 0x1C) = 0;
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
    ctx.esp = entry;
    return 0;
}

// UIText_AllocLines (thiscall: the text; the line count, ret 4): the count kept (+0x7c), no lines used (+0x78); the
// old lines (+0x80, their count in the word before them) released from the last (each line's block +0x18 freed,
// its text +0x14 released) and freed; room for count lines allocated (16-aligned, the count first), each line made
// empty: type 8, its text "" (made by 0x11d5d0, set by 0x11dd20), its position 0 (after 0x922eb8 briefly), no block.
// The game keeps the new lines in its argument's slot
uint32_t UIText_AllocLines(uint32_t text, uint32_t count) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    ctx.esp = entry - 0x20;  // sub esp 0x10, push ebx, ebp, esi, edi
    at<uint32_t>(text, 0x7C) = count;
    at<uint32_t>(text, 0x78) = 0;
    if (const uint32_t lines = at<uint32_t>(text, 0x80)) {
        const uint32_t n = at<uint32_t>(lines - 4, 0);
        if (int32_t(n - 1) >= 0) {
            for (uint32_t i = n; i != 0; i--) {
                const uint32_t line = lines + (i - 1) * 0x20;
                if (const uint32_t block = at<uint32_t>(line, 0x18)) {
                    Call(0x000428D0, {block});
                    at<uint32_t>(line, 0x18) = 0;
                }
                CallRegs(0x0011D640, {{kEcx, line + 0x14}, {kEbx, text}, {kEsi, line + 0x18}, {kEdi, i}, {&X86Context::ebp, lines - 4}}, {});
            }
        }
        Call(0x000428D0, {lines - 4});
    }
    count = at<uint32_t>(text, 0x7C);
    const uint32_t block = Call(0x00042C30, {count * 32 + 4});
    if (block == 0) {
        at<uint32_t>(text, 0x80) = 0;
        ctx.esp = entry;
        return 0;
    }
    at<uint32_t>(block, 0) = count;
    const uint32_t lines = block + 4;
    kernel::W32(entry + 4, lines);
    uint32_t eax = count - 1;
    if (int32_t(eax) >= 0) {
        kernel::W32(entry - 0x0C, 0);
        kernel::W32(entry - 4, 0);
        for (uint32_t i = 0; i < count; i++) {
            const uint32_t line = lines + i * 0x20;
            for (int k = 0; k < 4; k++) ctx.xmm[0].u[k] = 0;
            ctx.xmm[0].f[0] = g(0x00922EB8);
            for (uint32_t k = 4; k <= 0x0C; k += 4) at<float>(line, k) = ctx.xmm[0].f[0];
            CallRegs(0x0011D5D0, {{kEcx, line + 0x14}, {kEbx, count - i}, {kEsi, line + 0x14}, {kEdi, line}, {&X86Context::ebp, 0}}, {0});
            CallRegs(0x0011DD20, {{kEcx, line + 0x14}, {kEbx, count - i}, {kEsi, line + 0x14}, {kEdi, line}, {&X86Context::ebp, 0}},
                     {0x0082DFEB});
            for (uint32_t k = 4; k <= 0x0C; k += 4) at<uint32_t>(line, k) = 0;
            at<uint32_t>(line, 0) = 8;
            at<uint32_t>(line, 0x18) = 0;
        }
        eax = 0;
    }
    at<uint32_t>(text, 0x80) = kernel::R32(entry + 4);
    ctx.esp = entry;
    return eax;
}

// Panel_CreateText (eax the read offset's address; the panel, the panel file's data, the element defaults, the name
// and the visibility, ret 0x14): a text element read from the file at the offset: its font's name (0x316580 into a
// script string made by 0x11d5d0 in the frame), its colour (four bytes, kept as b2 b1 b0 b3), its alignment byte, its
// wrap width (kept twice), its scale, its line count (a 16-bit word), its id and two vectors (0x316480: its position,
// then its size). The font's name is looked up among the fonts (0x30f2b0, eax the name past the string's 6-byte header
// or 0: its index at 0x95f7e8, 8 for none); the alignment's low two bits make the horizontal flag (0: 0x10, 3: 0x20,
// else 0) and bits 2-3 the vertical one (0: 0x40, 0xc: 0x80, else 0); the position moves left/right by the width and
// up/down by the height for those flags, its depth 0, and the defaults' vector (+0x30) is added lane by lane in the
// 16-aligned frame (x, y, and the depth truncated). One line makes a plain text base (0x60 bytes, 0x315b10, esi the
// text), more or none a UIText (0x98 bytes, UIText_Construct, ecx the vertical flag, edx the horizontal) given its
// lines (+0x13c, UIText_AllocLines), +0x96 1 (+0x130), the wrap width divided by the scale unless the scale is 0
// (0x83eafc; +0xe4) and the width times 2 (0x83eba8; +0x11c). Then the name (+0x68), the visibility (+0x18), the moved
// position (+0x20), the id (+0x8c), the text added to the panel's elements (+0xc, 0x138c0, from the frame slot) and
// the script string released (0x11d640, its eax returned). Allocation failures are not checked past the allocation
uint32_t Panel_CreateText(uint32_t offset_ptr, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t panel = kernel::R32(entry + 4), data = kernel::R32(entry + 8), defaults = kernel::R32(entry + 0x0C);
    const uint32_t name = kernel::R32(entry + 0x10), visibility = kernel::R32(entry + 0x14);
    const uint32_t saved[4] = {ctx.ebx, ctx.esi, ctx.edi, ctx.ebp};
    ctx.ebp = entry - 4;                               // push ebp; mov ebp, esp
    const uint32_t s = ((entry - 4) & ~15u) - 0x80;    // the aligned frame, after sub 0x74 and push ebx, esi, edi
    ctx.esp = s;
    ctx.ebx = data;
    ctx.esi = offset_ptr;
    const uint32_t str = s + 0x1C;  // the font's name
    CallRegs(0x0011D5D0, {{kEcx, str}}, {0});
    CallRegs(0x00316580, {{kEax, str}, {kEcx, str}, {kEdi, data}}, {str});
    auto byte = [&](uint32_t o) { return uint32_t(title_global<uint8_t>(data + o)); };
    auto le32 = [&](uint32_t o) { return byte(o) | byte(o + 1) << 8 | byte(o + 2) << 16 | byte(o + 3) << 24; };
    const uint32_t off = kernel::R32(offset_ptr);
    title_global<uint8_t>(s + 0x14) = uint8_t(byte(off + 2));
    title_global<uint8_t>(s + 0x16) = uint8_t(byte(off));
    title_global<uint8_t>(s + 0x15) = uint8_t(byte(off + 1));
    title_global<uint8_t>(s + 0x13) = uint8_t(byte(off + 4));  // the alignment
    title_global<uint8_t>(s + 0x17) = uint8_t(byte(off + 3));
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
    ctx.xmm[0].f[0] = g(0x00922EB8);
    for (const uint32_t o : {0x54u, 0x58u, 0x5Cu, 0x48u, 0x4Cu}) kernel::W32(s + o, ctx.xmm[0].u[0]);
    const uint32_t wrap = le32(off + 5);
    kernel::W32(s + 0x24, wrap);
    kernel::W32(s + 0x28, wrap);
    kernel::W32(s + 0x18, le32(off + 9));  // the scale
    kernel::W32(s + 0x20, uint32_t(int32_t(int16_t(uint16_t(byte(off + 13) | byte(off + 14) << 8)))));  // the lines
    const uint32_t id = le32(off + 15);
    kernel::W32(offset_ptr, off + 19);
    kernel::W32(s + 0x2C, id);
    CallRegs(0x00316480, {{kEax, data}, {kEcx, offset_ptr}, {kEdx, id}, {kEdi, s + 0x54}}, {});
    CallRegs(0x00316480, {{kEax, data}, {kEcx, offset_ptr}, {kEdi, s + 0x48}}, {});
    const uint32_t handle = kernel::R32(str);
    const uint32_t type = CallRegs(0x0030F2B0, {{kEax, handle ? handle + 6 : 0}, {kEdi, s + 0x48}}, {0});
    const uint32_t align = title_global<uint8_t>(s + 0x13);
    uint32_t halign = 0, valign = 0;
    switch (align & 3) {
    case 0: halign = 0x10; break;
    case 3: halign = 0x20; break;
    default: break;
    }
    switch (align & 0x0C) {
    case 0: valign = 0x40; break;
    case 0x0C: valign = 0x80; break;
    default: break;
    }
    ctx.ebx = type;
    ctx.esi = halign;
    ctx.edi = valign;
    for (const uint32_t o : {0u, 4u, 8u}) kernel::W32(s + 0x30 + o, kernel::R32(s + 0x54 + o));
    for (int i = 0; i < 4; i++) ctx.xmm[1].u[i] = 0;
    ctx.xmm[1].u[0] = kernel::R32(s + 0x30);
    if (halign == 0x10) ctx.xmm[1].f[0] = ctx.xmm[1].f[0] - title_global<float>(s + 0x48);
    else if (halign == 0x20) ctx.xmm[1].f[0] = ctx.xmm[1].f[0] + title_global<float>(s + 0x48);
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
    ctx.xmm[0].u[0] = kernel::R32(s + 0x34);
    if (valign == 0x40) ctx.xmm[0].f[0] = ctx.xmm[0].f[0] - title_global<float>(s + 0x4C);
    else if (valign == 0x80) ctx.xmm[0].f[0] = ctx.xmm[0].f[0] + title_global<float>(s + 0x4C);
    const float x = ctx.xmm[1].f[0], y = ctx.xmm[0].f[0];
    title_global<float>(s + 0x54) = x;
    title_global<float>(s + 0x58) = y;
    kernel::W32(s + 0x5C, 0);
    // the defaults' vector added to the position, lane by lane: x into +0x70, y into +0x60, the depth into +0x30
    const X86Xmm d = at<X86Xmm>(defaults, 0x30);
    X86Xmm v = d;
    v.f[0] = v.f[0] + x;
    at<X86Xmm>(s, 0x70) = v;
    for (int i = 0; i < 4; i++) ctx.xmm[0].f[i] = y + d.f[1];
    at<X86Xmm>(s, 0x60) = ctx.xmm[0];
    for (int i = 0; i < 4; i++) ctx.xmm[2].f[i] = d.f[1];
    const float z = title_global<float>(s + 0x38);
    for (int i = 0; i < 4; i++) ctx.xmm[1].f[i] = d.f[2];
    for (int i = 0; i < 4; i++) ctx.xmm[0].f[i] = z + d.f[2];
    at<X86Xmm>(s, 0x30) = ctx.xmm[0];
    const uint32_t colour = kernel::R32(s + 0x14), scale = kernel::R32(s + 0x18);
    const uint32_t px = kernel::R32(s + 0x70), py = kernel::R32(s + 0x60);
    const uint32_t depth = uint32_t(sse_cvtt(title_global<float>(s + 0x30)));
    uint32_t object = 0;
    if (kernel::R32(s + 0x20) == 1) {
        if (const uint32_t mem = Call(kAlloc, {0x60}))
            object = CallRegs(0x00315B10, {{kEax, mem}, {kEcx, px}, {kEdx, py}, {kEsi, mem}},
                              {type, 0x0082DFEB, px, py, depth, 8, scale, halign, valign, colour});
    } else {
        if (const uint32_t mem = Call(kAlloc, {0x98})) {
            const uint32_t args[8] = {mem, type, px, py, depth, 8, scale, colour};
            for (uint32_t i = 0; i < 8; i++) kernel::W32(s - 0x20 + i * 4, args[i]);
            kernel::W32(s - 0x24, 0x0032BFD7);
            ctx.esp = s - 0x24;
            const uint32_t eax = ctx.eax;
            ctx.eax = mem;
            object = UIText_Construct(valign, halign);
            ctx.eax = eax;
            ctx.esp = s;
        }
        uint32_t vt = at<uint32_t>(object, 0);
        CallRegs(at<uint32_t>(vt, 0x13C), {{kEax, vt}, {kEcx, object}, {kEsi, object}}, {kernel::R32(s + 0x20)});
        vt = at<uint32_t>(object, 0);
        CallRegs(at<uint32_t>(vt, 0x130), {{kEcx, object}, {kEdx, vt}, {kEsi, object}}, {1});
        for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
        ctx.xmm[0].u[0] = kernel::R32(s + 0x18);
        uint32_t wrapped;
        if (ctx.xmm[0].f[0] == g(0x0083EAFC)) {
            wrapped = kernel::R32(s + 0x28);
        } else {
            ctx.xmm[1].f[0] = float(int32_t(kernel::R32(s + 0x24)));
            ctx.xmm[1].f[0] = ctx.xmm[1].f[0] / ctx.xmm[0].f[0];
            wrapped = uint32_t(sse_cvtt(ctx.xmm[1].f[0]));
        }
        vt = at<uint32_t>(object, 0);
        CallRegs(at<uint32_t>(vt, 0xE4), {{kEax, wrapped}, {kEcx, object}, {kEdx, vt}, {kEsi, object}}, {wrapped});
        for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
        ctx.xmm[0].f[0] = title_global<float>(s + 0x48) * g(0x0083EBA8);
        vt = at<uint32_t>(object, 0);
        const uint32_t width = uint32_t(sse_cvtt(ctx.xmm[0].f[0]));
        CallRegs(at<uint32_t>(vt, 0x11C), {{kEax, vt}, {kEcx, object}, {kEsi, object}}, {width});
    }
    ctx.esi = object;
    kernel::W32(s + 0x18, object);
    uint32_t vt = at<uint32_t>(object, 0);
    CallRegs(at<uint32_t>(vt, 0x68), {{kEax, name}, {kEcx, object}, {kEdx, vt}}, {name});
    vt = at<uint32_t>(object, 0);
    CallRegs(at<uint32_t>(vt, 0x18), {{kEax, visibility}, {kEcx, object}, {kEdx, vt}}, {visibility});
    for (const uint32_t o : {0u, 4u, 8u}) at<uint32_t>(object, 0x20 + o) = kernel::R32(s + 0x54 + o);
    vt = at<uint32_t>(object, 0);
    CallRegs(at<uint32_t>(vt, 0x8C), {{kEax, vt}, {kEcx, object}, {kEdx, kernel::R32(s + 0x5C)}}, {kernel::R32(s + 0x2C)});
    CallRegs(0x000138C0, {{kEdx, s + 0x18}, {kEsi, panel + 0x0C}}, {s + 0x18});
    const uint32_t eax = CallRegs(0x0011D640, {{kEcx, str}, {kEsi, panel + 0x0C}}, {});
    ctx.ebx = saved[0], ctx.esi = saved[1], ctx.edi = saved[2], ctx.ebp = saved[3];
    ctx.esp = entry;
    return eax;
}

}  // namespace
}  // namespace decomp

// the panel file's data in esi, the panel in edi; the name (ret 4); al the answer
DECOMP_FUNC(00337380) {
    ctx.eax = decomp::Panel_Load(ctx.esi, ctx.edi, decomp::Arg(ctx, 0), ctx.eax);
    ctx.esp += 4 + 4;
}

// the name and the data (cdecl)
DECOMP_FUNC(003393F0) {
    ctx.eax = decomp::FE_LoadPanel(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the text and seven words on the stack, ecx and edx (ret 0x20)
DECOMP_FUNC(00320690) {
    ctx.eax = decomp::UIText_Construct(ctx.ecx, ctx.edx);
    ctx.esp += 4 + 0x20;
}

// the menu in esi
DECOMP_FUNC(0030DBC0) {
    ctx.eax = decomp::FE_BonusCharacterSetText(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the menu in esi: the vehicle's names at +0x70, the stats' six counts by the jump table 0x31bf50
DECOMP_FUNC(0031BE80) {
    ctx.eax = decomp::BonusItemSetText(ctx.esi, 0x70, 0x0082B3E0, 0x0082B3C8, 5, 0x0031BF50,
                                       {{0x0031BF02, 0x28}, {0x0031BF08, 0x2C}, {0x0031BF0E, 0x38}, {0x0031BF14, 0x34},
                                        {0x0031BF1A, 0x30}, {0x0031BF20, 0x3C}});
    decomp::ReturnCdecl(ctx);
}

// the menu in esi: the weapon's names at +0x84, the stats' ten counts by the jump table 0x31cd24
DECOMP_FUNC(0031CC30) {
    ctx.eax = decomp::BonusItemSetText(ctx.esi, 0x84, 0x0082B564, 0x0082B54C, 9, 0x0031CD24,
                                       {{0x0031CCB8, 0x00}, {0x0031CCBE, 0x04}, {0x0031CCC4, 0x08}, {0x0031CCCA, 0x0C},
                                        {0x0031CCD0, 0x10}, {0x0031CCD6, 0x14}, {0x0031CCDC, 0x18}, {0x0031CCE2, 0x1C},
                                        {0x0031CCE8, 0x20}, {0x0031CCEE, 0x24}});
    decomp::ReturnCdecl(ctx);
}

// thiscall: the text in ecx; the source (ret 4)
DECOMP_FUNC(003159C0) {
    ctx.eax = decomp::UITextBase_CopyFrom(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// thiscall: the picture in ecx; the source (ret 4)
DECOMP_FUNC(00316F40) {
    ctx.eax = decomp::UIPicture_CopyFrom(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// thiscall: the text in ecx; the line count (ret 4)
DECOMP_FUNC(0032B940) {
    ctx.eax = decomp::UIText_AllocLines(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// eax the read offset's address; the panel, the data, the defaults, the name and the visibility (ret 0x14)
DECOMP_FUNC(0032BD00) {
    ctx.eax = decomp::Panel_CreateText(ctx.eax, ctx.esp);
    ctx.esp += 4 + 0x14;
}
