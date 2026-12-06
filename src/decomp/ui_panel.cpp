// The front end's panels (the pictures and texts loaded from a panel file): lookups by name, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A panel: +0 its pictures (a pointer vector: data, capacity, count +8), +0xc its texts (the same, count +0x14). A
// picture's name is a script string at +0x3c; a text hands a copy of its name out through vtable +0x9c. A script
// string is a pointer to a block whose characters start at +6.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kStringRelease = 0x0011D640;      // ScriptString_Release (thiscall: ecx the string)
constexpr uint32_t kDefaultPicture = 0x00320170;     // Panel_GetDefaultPicture (edi the UI's default panel)
constexpr uint32_t kDefaultPanel = 0x0095F8D0;       // the UI's default panel

// the characters of a script string's block (0 for none, as the game's code reads them)
uint32_t StringChars(uint32_t block) { return block ? block + 6 : 0; }

// whether two C strings in game memory are the same (the game's inline strcmp, only its equality used)
bool SameString(uint32_t a, uint32_t b) {
    for (uint32_t i = 0;; i++) {
        const uint8_t c = at<uint8_t>(a, i);
        if (c != at<uint8_t>(b, i)) return false;
        if (!c) return true;
    }
}

}  // namespace

// the text of a panel whose name (a copy through vtable +0x9c into the argument's own slot, released after each
// compare) is the given one (ebx); 0 when none. The calls go at the game's depth (3 registers pushed)
uint32_t Panel_FindText(uint32_t panel, uint32_t name, uint32_t slot) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    ctx.esp = entry - 0xC;
    uint32_t found = 0;
    for (uint32_t i = 0; i < at<uint32_t>(panel, 0x14); i++) {
        const uint32_t text = at<uint32_t>(at<uint32_t>(panel, 0xC), i * 4);
        const uint32_t copy = CallRegs(at<uint32_t>(at<uint32_t>(text, 0), 0x9C),
                                       {{&X86Context::ecx, text}, {&X86Context::eax, slot}}, {slot});
        const bool same = SameString(StringChars(at<uint32_t>(copy, 0)), name);
        CallReg(&X86Context::ecx, slot, kStringRelease, {});
        if (same) {
            found = at<uint32_t>(at<uint32_t>(panel, 0xC), i * 4);
            break;
        }
    }
    ctx.esp = entry;
    return found;
}

// the picture in a list (+0 the pictures, +8 their count) whose name (+0x3c) is the given one; when none, the UI's
// default picture (Panel_GetDefaultPicture on 0x95f8d0, at the game's depth: 5 registers pushed)
uint32_t Panel_FindPicture(uint32_t list, uint32_t name) {
    const uint32_t count = at<uint32_t>(list, 8);
    const uint32_t pictures = at<uint32_t>(list, 0);
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t picture = at<uint32_t>(pictures, i * 4);
        if (SameString(StringChars(at<uint32_t>(picture, 0x3C)), name)) return picture;
    }
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    ctx.esp = entry - 0x14;
    const uint32_t picture = CallReg(&X86Context::edi, kDefaultPanel, kDefaultPicture, {});
    ctx.esp = entry;
    return picture;
}

}  // namespace decomp

// the panel on the stack, the name in ebx (ret 4)
DECOMP_FUNC(003215C0) {
    ctx.eax = decomp::Panel_FindText(decomp::Arg(ctx, 0), ctx.ebx, ctx.esp + 4);
    ctx.esp += 4 + 4;
}

// the list in eax, the name on the stack (ret 4)
DECOMP_FUNC(00321650) {
    ctx.eax = decomp::Panel_FindPicture(ctx.eax, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}
