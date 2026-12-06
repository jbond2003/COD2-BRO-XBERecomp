// Front-end drawing helpers, decompiled: a menu item's colour set from its state, the dialog manager's backdrop and
// panel drawn, the pause overlay's fades and colours updated, a text element set up and the difficulty menu's
// pictures shown.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The UI elements are C++ objects of the game (thiscall: the object in ecx): vtable +0x3c draws a text, +0x44 a
// picture, +0x7c places an element (x, y) or sets a picture's alpha, +0x90 sets a colour (one packed word),
// +0xa0 gets a text's string (into a script string the caller releases with 0x11D640).
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kEmpty = 0x0082DFEB;      // ""
constexpr uint32_t kFlush = 0x0005E730;      // the queued 2D draws flushed
constexpr uint32_t kDialogMgr = 0x0095F900;  // the dialog manager
constexpr uint32_t kInGame = 0x0095F8F8;     // the front end runs over a game (the pause menus)

uint32_t VCall(uint32_t object, uint32_t slot, std::initializer_list<uint32_t> args = {}) {
    return CallReg(&X86Context::ecx, object, at<uint32_t>(at<uint32_t>(object, 0), slot), args);
}

// a method called with nothing put back but the callee-saved registers; the ecx it leaves
uint32_t VCallEcx(uint32_t object, uint32_t slot) {
    X86Context& c = *t_ctx;
    const uint32_t saved[6] = {c.ebx, c.esi, c.edi, c.ebp, c.esp, c.eax};
    c.ecx = object;
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, at<uint32_t>(at<uint32_t>(object, 0), slot));
    }
    const uint32_t ecx = c.ecx;
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return ecx;
}

// the 2D render states the front end draws with, each set to 0 by a push and a call, the four arguments left on the
// stack for the life of the scope as the game leaves them until its one add esp (the renderer keeps the address of
// a later call's arguments, so the depth must be the game's)
struct DrawStates {
    uint32_t saved;
    DrawStates() : saved(t_ctx->esp) {
        for (uint32_t fn : {0x00062FC0u, 0x0005E430u, 0x0005E4B0u, 0x0005E490u}) {
            t_ctx->esp -= 4;
            kernel::W32(t_ctx->esp, 0);
            Call(fn, {});
        }
    }
    ~DrawStates() { t_ctx->esp = saved; }
};
void SetDrawStates() { DrawStates states; }

// the game's stack depth for the life of the scope (the calls made meanwhile run as deep as the game's own)
struct Depth {
    uint32_t saved;
    explicit Depth(uint32_t esp) : saved(t_ctx->esp) { t_ctx->esp = esp; }
    ~Depth() { t_ctx->esp = saved; }
};

// a text's string not empty: its string fetched into the scratch script string tmp, compared with "" (0x11D7C0)
// and released
bool HasText(uint32_t text, uint32_t tmp) {
    const uint32_t s = VCall(text, 0xA0, {tmp});
    const bool has = (Call(0x0011D7C0, {s, kEmpty}) & 0xFF) == 0;
    CallReg(&X86Context::ecx, tmp, 0x0011D640, {});
    return has;
}

}  // namespace

// UIMenuItem_UpdateColor: a menu item's element (+0x10) coloured by its state (+0x14): state 11 takes the element's
// own colour (+0xb4) through the item's alpha (+0x90; 0x8c, then 0xff for the second), the others the colour table
// 0x95FD30 (16 bytes a state: two colours, a third, and a "no fade" byte). A selected item (+0x15) of a menu
// (+4, its flags +0x2a) blinks between the two (+0x94, 0.4) unless the menu has flag 0x10 or the state no fade;
// highlighted (+0x16, with menu flag 8) it is the first colour at alpha 0x64, else the second (the first with menu
// flag 0x20). An item not selected takes the first colour (at alpha 0x64 when highlighted)
void UIMenuItem_UpdateColor(uint32_t item) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    Depth frame(entry - 0x18);
    const uint32_t tmp_a = entry - 8, tmp_b = entry - 4;
    const uint8_t state = at<uint8_t>(item, 0x14);
    uint32_t first, second, third = 0;
    bool no_fade;
    if (state == 0x0B) {
        no_fade = true;
        uint32_t color = kernel::R32(VCall(at<uint32_t>(item, 0x10), 0xB4, {tmp_a}));
        first = kernel::R32(VCall(item, 0x90, {tmp_b, color, 0x8C}));
        color = kernel::R32(VCall(at<uint32_t>(item, 0x10), 0xB4, {tmp_b}));
        second = kernel::R32(VCall(item, 0x90, {tmp_a, color, 0xFF}));
        third = second;
    } else {
        const uint32_t row = 0x0095FD30 + uint32_t(int32_t(int8_t(state)) * 16);
        no_fade = title_global<uint8_t>(row + 0xC) == 0;
        first = title_global<uint32_t>(row);
        second = title_global<uint32_t>(row + 4);
        third = title_global<uint32_t>(row + 8);
    }
    const uint32_t element = at<uint32_t>(item, 0x10);
    if (at<uint8_t>(item, 0x15) != 0) {
        const int32_t flags = at<int16_t>(at<uint32_t>(item, 4), 0x2A);
        if (((flags >> 3) & 1) && at<uint8_t>(item, 0x16) != 0) {
            const uint32_t dim = kernel::R32(VCall(item, 0x90, {tmp_b, first, 0x64}));
            VCall(at<uint32_t>(item, 0x10), 0x90, {dim});
            return;
        }
        if (!((flags >> 4) & 1) && !no_fade) {
            VCall(element, 0x94, {second, third, 0x3ECCCCCD});
            return;
        }
        VCall(element, 0x90, {((flags >> 5) & 1) ? first : second});
        return;
    }
    if (element == 0) return;
    if (at<uint8_t>(item, 0x16) != 0) {
        const uint32_t dim = kernel::R32(VCall(item, 0x90, {tmp_b, first, 0x64}));
        VCall(at<uint32_t>(item, 0x10), 0x90, {dim});
        return;
    }
    VCall(element, 0x90, {first});
}

// DialogMgr_DrawBackground: a dialog's backdrop: over a game (0x95F8F8) its frame (+0x30) has +0x18 = -1 and only
// its own picture (+0x10, alpha 1; +0x14 hidden) is drawn; else the picture hidden and either the two wide pictures
// (+0x1c, +0x20; with +0x45) or the normal one (+0x14) shown and drawn; then the border (+0x18) and, while the top
// screen of the dialog manager has items (+0x34), the title text (+0x24)
void DialogMgr_DrawBackground(uint32_t dialog) {
    Depth pushed(t_ctx->esp - 4);  // under its push of ecx
    SetDrawStates();
    const uint32_t frame = at<uint32_t>(dialog, 0x30);
    const uint32_t one = Bits(g(0x0083EB20));
    if (title_global<uint32_t>(kInGame) != 0) {
        at<uint32_t>(frame, 0x18) = 0xFFFFFFFF;
        if (at<uint32_t>(dialog, 0x10) != 0) VCall(at<uint32_t>(dialog, 0x10), 0x7C, {0x3F800000});
        if (at<uint32_t>(dialog, 0x14) != 0) VCall(at<uint32_t>(dialog, 0x14), 0x7C, {0});
        VCall(at<uint32_t>(dialog, 0x10), 0x44);
    } else {
        at<uint32_t>(frame, 0x18) = 0;
        const bool wide = at<uint8_t>(dialog, 0x45) != 0;
        if (at<uint32_t>(dialog, 0x10) != 0) VCall(at<uint32_t>(dialog, 0x10), 0x7C, {0});
        if (at<uint32_t>(dialog, 0x14) != 0) VCall(at<uint32_t>(dialog, 0x14), 0x7C, {wide ? 0u : one});
        if (at<uint32_t>(dialog, 0x1C) != 0) VCall(at<uint32_t>(dialog, 0x1C), 0x7C, {wide ? one : 0u});
        if (at<uint32_t>(dialog, 0x20) != 0) VCall(at<uint32_t>(dialog, 0x20), 0x7C, {wide ? one : 0u});
        if (at<uint8_t>(dialog, 0x45) != 0) {
            VCall(at<uint32_t>(dialog, 0x1C), 0x44);
            VCall(at<uint32_t>(dialog, 0x20), 0x44);
        } else {
            VCall(at<uint32_t>(dialog, 0x14), 0x44);
        }
    }
    VCall(at<uint32_t>(dialog, 0x18), 0x44);
    Call(kFlush, {});
    const uint32_t mgr = title_global<uint32_t>(kDialogMgr);
    const uint32_t top = at<uint32_t>(at<uint32_t>(mgr, 4), at<uint32_t>(mgr, 0xC) != 0 ? 4 : 0);
    if (at<int32_t>(top, 0x34) <= 0) return;
    SetDrawStates();
    VCall(at<uint32_t>(dialog, 0x24), 0x3C);
    Call(kFlush, {});
}

// DialogMgr_Draw: the selected button (+4 by +0xc, none below 0) drawn (+0x28), then the dialog (+0x1c, the inlined
// 0x314340): its backdrop; a normal dialog (+0x44 bit 2 clear) its body text (+0x2c) and its title (+0x28) when that
// has a string; a scrolling one, clipped to 180,140..460,340, its title placed at 320 and the scroll (+0x3c) plus
// 0x83EDCC, the body 0x8c below plus 20 a title line (+0xc4), and the body's window (+0x100) from the scroll
// (0x83EDC8) less the title's lines
void DialogMgr_Draw(uint32_t mgr) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    const int32_t button = at<int32_t>(mgr, 0xC);
    uint32_t ecx = mgr;  // ecx as the head leaves it: the manager, or what the button's draw leaves
    if (button >= 0) {
        Depth head(entry - 4);  // under its push of esi
        const uint32_t object = at<uint32_t>(at<uint32_t>(mgr, 4), uint32_t(button) * 4);
        ecx = VCallEcx(object, 0x28);
    }
    // the body's pushes (ecx, ebx, esi): its scratch string slot starts as the pushed ecx
    kernel::W32(entry - 4, ecx);
    kernel::W32(entry - 8, c.ebx);
    kernel::W32(entry - 0xC, c.esi);
    const uint32_t dialog = at<uint32_t>(mgr, 0x1C);
    const uint32_t tmp = entry - 4;
    Depth frame(entry - 0xC);
    CallReg(&X86Context::esi, dialog, 0x003141C0, {});
    if (!((at<uint8_t>(dialog, 0x44) >> 2) & 1)) {
        SetDrawStates();
        VCall(at<uint32_t>(dialog, 0x2C), 0x3C);
        if (HasText(at<uint32_t>(dialog, 0x28), tmp)) VCall(at<uint32_t>(dialog, 0x28), 0x3C);
        Call(kFlush, {});
    }
    if (!((at<uint8_t>(dialog, 0x44) >> 2) & 1)) return;
    Depth inner(entry - 0x10);
    {
        DrawStates states;
        Call(0x00061B70, {0x43340000, 0x430C0000, 0x43E60000, 0x43AA0000});
    }
    int32_t y = 0;
    if (HasText(at<uint32_t>(dialog, 0x28), tmp)) y = Wrap((VCall(at<uint32_t>(dialog, 0x28), 0xC4) + 1) * 20);
    float title_y = at<float>(dialog, 0x3C);
    title_y = title_y + g(0x0083EDCC);
    VCall(at<uint32_t>(dialog, 0x28), 0x7C, {0x43A00000, Bits(title_y)});
    y += 0x8C;
    float body_y = float(y);
    body_y = body_y + at<float>(dialog, 0x3C);
    VCall(at<uint32_t>(dialog, 0x2C), 0x7C, {0x43A00000, Bits(body_y)});
    const float scroll = at<float>(dialog, 0x3C) * g(0x0083EDC8);
    int32_t top = Wrap(0xFFFFFFFFu - uint32_t(sse_cvtt(scroll)));
    if (HasText(at<uint32_t>(dialog, 0x28), tmp)) {
        VCall(at<uint32_t>(dialog, 0x28), 0x3C);
        top = Wrap(uint32_t(top) - VCall(at<uint32_t>(dialog, 0x28), 0xC4));
    }
    VCall(at<uint32_t>(dialog, 0x2C), 0x100, {uint32_t(top), uint32_t(top + 0xC)});
    Call(kFlush, {});
}

// CL_UpdatePauseOverlay: the pause overlay's update with the frame time: a closing overlay (+0x44 bit 3) closes the
// dialogs (+0xc of the dialog manager, -1) and, unless the manager is busy (+0x20 bit 0), unpauses (0x2B6BA0 with
// 0x95F4C4) and sets cl_paused (0x82CA00) to "0"; the manager's bit 2 cleared. Its four pictures shown (+0x34, 1)
// once its fade (+0x40) is exactly 0 while open (bit 2); a fade below 0 runs up by the time. Its slide (+0x3c) runs
// up to 0 (bit 0) or down to +0x38 (bit 1) by the time / 0x83EB94 * 0x83EC9C, the background's alpha (+0xc vtable
// +0x8c, with +0x34) set from it. Its two texts (+0x28, +0x2c) black over a game (0x95F8F8), else white; the second
// set by a tail call with the colour in the time's own argument slot
void CL_UpdatePauseOverlay(uint32_t self, uint32_t arg_slot) {
    if ((at<uint8_t>(self, 0x44) >> 3) & 1) {
        const uint32_t mgr = title_global<uint32_t>(kDialogMgr);
        VCall(mgr, 0xC, {0xFFFFFFFF});
        if (!(at<uint8_t>(mgr, 0x20) & 1)) {
            CallEax(0x002B6BA0, title_global<uint32_t>(0x0095F4C4), {});
            Call(0x0029C030, {0x0082CA00, 0x0082E098, 1});
        }
        at<uint8_t>(mgr, 0x20) &= 0xFB;
    }
    if (at<float>(self, 0x40) == 0.0f && ((at<uint8_t>(self, 0x44) >> 2) & 1)) {
        for (uint32_t k = 0; k < 4; k++) VCall(at<uint32_t>(self, k * 4), 0x34, {1});
    }
    const float dt = kernel::G<float>(arg_slot);
    if (0.0f > at<float>(self, 0x40)) at<float>(self, 0x40) = at<float>(self, 0x40) + dt;
    const uint8_t flags = at<uint8_t>(self, 0x44);
    const bool open = (flags >> 2) & 1;
    bool fade = false;
    if (open && (flags & 1) && 0.0f > at<float>(self, 0x3C)) {
        float step = dt / g(0x0083EB94);
        step = step * g(0x0083EC9C);
        const float v = step + at<float>(self, 0x3C);
        at<float>(self, 0x3C) = v;
        if (v > 0.0f) at<float>(self, 0x3C) = 0.0f;
        fade = true;
    } else if (open && ((flags >> 1) & 1) && at<float>(self, 0x3C) > at<float>(self, 0x38)) {
        float step = dt / g(0x0083EB94);
        step = step * g(0x0083EC9C);
        const float v = at<float>(self, 0x3C) - step;
        at<float>(self, 0x3C) = v;
        if (at<float>(self, 0x38) > v) at<uint32_t>(self, 0x3C) = at<uint32_t>(self, 0x38);
        fade = true;
    }
    if (fade) {
        float alpha = at<float>(self, 0x3C) / at<float>(self, 0x38);
        alpha = alpha * g(0x0083EF98);
        alpha = alpha + g(0x0083EF94);
        kernel::G<float>(arg_slot) = alpha;
        VCall(at<uint32_t>(self, 0xC), 0x8C, {at<uint32_t>(self, 0x34), Bits(alpha)});
    }
    const uint32_t color = title_global<uint32_t>(kInGame) != 0 ? 0xFF000000u : 0xFFFFFFFFu;
    kernel::W32(arg_slot, color);
    VCall(at<uint32_t>(self, 0x28), 0x90, {color});
    VCall(at<uint32_t>(self, 0x2C), 0x90, {color});
}

// UIText_Init: a text element set up in place (vtable 0x8298B8): its strings (+0x1c the text from text, +0x54 empty),
// its id (+0x18), position (+0x2c, +0x30), scales (+0x38.. from scale, the others 0x922EB8), font flags (+0x50),
// its style (+0x5c: the two flag bytes and 4, 1 more with +0x53), alpha 1, layer 4; a fade (+0x24 vtable, the time
// clamped to 0..0x83EB9C plus seconds * 1000, by 0x83EC68) unless the style is 8 (then +8 the raw time)
uint32_t UIText_Init(uint32_t self, uint32_t id, uint32_t text, uint32_t x, uint32_t y, int32_t time, int32_t seconds,
                     uint32_t scale, uint8_t flags_a, uint8_t flags_b, uint32_t font) {
    at<uint8_t>(self, 0x10) = 4;
    at<uint32_t>(self, 4) = Bits(g(0x0083EB20));
    at<uint32_t>(self, 0) = 0x008298B8;
    CallReg(&X86Context::ecx, self + 0x1C, 0x0011D5D0, {0});
    const uint32_t dflt = title_global<uint32_t>(0x00922EB8);
    for (uint32_t k = 0x20; k <= 0x4C; k += 4) at<uint32_t>(self, k) = dflt;
    at<uint32_t>(self, 0x50) = 0;
    CallReg(&X86Context::ecx, self + 0x54, 0x0011D5D0, {0});
    at<uint32_t>(self, 0x18) = id;
    CallReg(&X86Context::ecx, self + 0x1C, 0x0011DD20, {text});
    at<uint32_t>(self, 0x2C) = x;
    at<uint32_t>(self, 0x30) = y;
    at<uint32_t>(self, 0x34) = 0;
    float t = float(time);
    if (seconds == 8) {
        at<float>(self, 8) = t;
    } else {
        if (0.0f > t) t = 0.0f;
        else if (t > g(0x0083EB9C)) t = g(0x0083EB9C);
        float fade = float(Wrap(uint32_t(seconds) * 1000u));
        fade = fade + t;
        fade = fade * g(0x0083EC68);
        VCall(self, 0x24, {Bits(fade)});
    }
    at<uint32_t>(self, 0x38) = scale;
    at<uint32_t>(self, 0x3C) = scale;
    at<uint32_t>(self, 0x40) = 0;
    at<uint32_t>(self, 0x44) = scale;
    at<uint32_t>(self, 0x48) = scale;
    at<uint32_t>(self, 0x4C) = 0;
    at<uint32_t>(self, 0x58) = 0xFFFFFFFF;
    at<uint32_t>(self, 0x50) = font;
    CallReg(&X86Context::ecx, self + 0x54, 0x0011DD20, {kEmpty});
    const uint8_t style = uint8_t(flags_b | flags_a | 4);
    at<uint32_t>(self, 0x14) = 0;
    at<uint8_t>(self, 0x5C) = style;
    if (at<uint8_t>(self, 0x53) != 0) at<uint8_t>(self, 0x5C) = style | 1;
    return self;
}

// FE_SetDifficultyPicture: the difficulty menu's three pictures (named by 0x82B24C and the number, found in the
// panel +0x34 by 0x321650 and then by their place in its list; not found reads the slot before the list) shown for
// selected and hidden for the others; the menu's two arrows (+0x3c, +0x40) by its selection (+0x22: first, last or
// between)
void FE_SetDifficultyPicture(uint32_t menu, int32_t selected) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    const uint32_t name = entry - 0xC;  // the game's 12-byte frame buffer
    Depth frame(entry - 0x18);
    for (int32_t i = 0; i < 3; i++) {
        Call(0x001EE901, {name, 0x0082B24C, uint32_t(i)});
        const uint32_t panel = at<uint32_t>(menu, 0x34);
        const uint32_t found = CallEax(0x00321650, panel, {name});
        const uint32_t list = at<uint32_t>(panel, 0);
        const uint32_t end = list + at<uint32_t>(panel, 8) * 4;
        int32_t index = -1;
        for (uint32_t p = list; p != end; p += 4) {
            if (kernel::R32(p) == found) {
                index = int32_t((p - list) >> 2);
                break;
            }
        }
        VCall(kernel::R32(list + uint32_t(index) * 4), 0x34, {i == selected ? 1u : 0u});
    }
    const int16_t selection = at<int16_t>(menu, 0x22);
    const uint32_t first = selection == 0 ? 0u : 0x3F800000u;
    const uint32_t second = selection == 0 || selection == 1 ? 0x3F800000u : 0u;
    VCall(at<uint32_t>(menu, 0x3C), 0x7C, {first});
    VCall(at<uint32_t>(menu, 0x40), 0x7C, {second});
}

}  // namespace decomp

// the text in esi, ten arguments (ret 0x28); eax the text
DECOMP_FUNC(00315B10) {
    using decomp::Arg;
    ctx.eax = decomp::UIText_Init(ctx.esi, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), int32_t(Arg(ctx, 4)),
                                  int32_t(Arg(ctx, 5)), Arg(ctx, 6), uint8_t(Arg(ctx, 7)), uint8_t(Arg(ctx, 8)),
                                  Arg(ctx, 9));
    ctx.esp += 4 + 0x28;
}

// the menu in edi, the selected one on the stack (ret 4)
DECOMP_FUNC(00325D60) {
    decomp::FE_SetDifficultyPicture(ctx.edi, int32_t(decomp::Arg(ctx, 0)));
    ctx.esp += 4 + 4;
}

// the item in ecx
DECOMP_FUNC(0031FD80) {
    decomp::UIMenuItem_UpdateColor(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the dialog in esi
DECOMP_FUNC(003141C0) {
    decomp::DialogMgr_DrawBackground(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the manager in ecx
DECOMP_FUNC(0031F890) {
    decomp::DialogMgr_Draw(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the overlay in esi, the frame time on the stack; the tail call's thiscall pops the argument (as ret 4)
DECOMP_FUNC(0032DF90) {
    decomp::CL_UpdatePauseOverlay(ctx.esi, ctx.esp + 4);
    ctx.esp += 4 + 4;
}
