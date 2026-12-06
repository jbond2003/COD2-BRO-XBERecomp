// The front end's menus drawn and updated: the menu's items (all, or a scrolling window of them), a panel's pictures
// and texts, the dialog, the background movie's frame and each screen's own draw (the loading screens, pause, the
// options screens, bonus characters, the Live menus), decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A UIMenu (ui_menu.cpp): +4 its items (an array of pointers), +0x1c a timer, +0x20 its first shown item, +0x22 the
// selected one, +0x26 the item count, +0x28 how many are shown at once (all 16-bit), +0x2a its flags (bit 0 a
// scrolling window, bit 1 the window wraps, bit 6 hidden items skipped, bit 7 the timer runs, bit 8 a short timer),
// +0x32 a byte (0xff: the timer stopped), +0x34 its panel. An item: vtable +0x0c draw, +0x10 update (the time),
// +0x24 whether hidden (al). A panel: +0 its pictures, +8 their count, +0xc its texts, +0x14 their count, +0x18 a
// picture not drawn, +0x1c texts hidden. UI objects: vtable +0x3c draw, +0x44 draw (a text; al whether it drew
// nothing), +0x58 set layer, +0x6c set label, +0x7c set alpha. Every method is thiscall; the vtable goes to the
// callee in the register the game's code loads it into.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kListAddQuad = 0x0005E270;   // nglListAddQuad (quad; cdecl)
constexpr uint32_t kSubtitles = 0x0030FCA0;     // the background movie's subtitles drawn
constexpr uint32_t kMovieTexture = 0x000CF100;  // a movie's frame texture (ecx the movie)
constexpr uint32_t kNoMovie = 0x0095F916;       // the background movie off
constexpr uint32_t kMovie = 0x0095F454;         // the background movie
constexpr uint32_t kMovieQuad = 0x0095F458;     // the quad it is drawn on
constexpr uint32_t kHelpBack = 0x0082C560;      // FEMENU_HELPBAR_BACK
constexpr uint32_t kHelpOptions = 0x0082C37C;   // FEMENU_OP_HELPBAR

// a method of a UI object by its vtable slot (thiscall), the vtable in eax (or in edx, eax then as given)
uint32_t Method(uint32_t object, uint32_t slot, std::initializer_list<uint32_t> args = {}) {
    const uint32_t vtable = at<uint32_t>(object, 0);
    return CallRegs(at<uint32_t>(vtable, slot), {{&X86Context::ecx, object}, {&X86Context::eax, vtable}}, args);
}
uint32_t MethodEdx(uint32_t object, uint32_t slot, uint32_t eax, std::initializer_list<uint32_t> args = {}) {
    const uint32_t vtable = at<uint32_t>(object, 0);
    return CallRegs(at<uint32_t>(vtable, slot), {{&X86Context::ecx, object}, {&X86Context::eax, eax}, {&X86Context::edx, vtable}}, args);
}

// the game's stack depth for the calls made in a scope (the registers its code pushed)
struct Depth {
    uint32_t entry;
    explicit Depth(uint32_t bytes) : entry(t_ctx->esp) { t_ctx->esp = entry - bytes; }
    ~Depth() { t_ctx->esp = entry; }
};

// an object's draw (+0x3c) when there is one
void DrawIf(uint32_t object, bool edx) {
    if (!object) return;
    if (edx) MethodEdx(object, 0x3C, object);
    else Method(object, 0x3C);
}

}  // namespace

// a menu's items drawn (+0xc). All of them, those hidden (+0x24) skipped when flag bit 6 is set; with a scrolling
// window (bit 0) as many as are shown (+0x28) from the first shown (+0x20) on, hidden ones skipped (bit 6), past the
// last back to the first when the window wraps (bit 1; without, the index past the last is drawn as the game's code
// does). eax as the game's code leaves it
uint32_t UIMenu_Draw(uint32_t menu, uint32_t eax) {
    Depth depth(8);
    const uint32_t items = menu + 4;
    if (!(at<uint8_t>(menu, 0x2A) & 1)) {
        if (at<int16_t>(menu, 0x26) <= 0) return eax;
        for (int32_t i = 0; i < at<int16_t>(menu, 0x26); i++) {
            eax = uint32_t(at<uint8_t>(menu, 0x2A)) >> 6;
            if (eax & 1) {
                const uint32_t item = at<uint32_t>(at<uint32_t>(items, 0), uint32_t(i) * 4);
                eax = MethodEdx(item, 0x24, eax);
                if (eax & 0xFF) continue;
            }
            MethodEdx(at<uint32_t>(at<uint32_t>(items, 0), uint32_t(i) * 4), 0xC, at<uint32_t>(items, 0));
        }
        return uint32_t(int32_t(at<int16_t>(menu, 0x26)));
    }
    Depth more(4);
    int32_t index = at<int16_t>(menu, 0x20);
    for (int32_t shown = 0; shown < at<int16_t>(menu, 0x28);) {
        bool skip = index >= at<int16_t>(menu, 0x26);
        if (!skip && ((uint32_t(at<uint8_t>(menu, 0x2A)) >> 6) & 1)) {
            const uint32_t item = at<uint32_t>(at<uint32_t>(items, 0), uint32_t(index) * 4);
            eax = MethodEdx(item, 0x24, at<uint32_t>(items, 0));
            skip = (eax & 0xFF) != 0;
        }
        if (skip) {
            index++;
            if (index < at<int16_t>(menu, 0x26)) continue;
            if ((uint32_t(at<uint8_t>(menu, 0x2A)) >> 1) & 1) {
                index = 0;
                continue;
            }
        }
        const uint32_t item = at<uint32_t>(at<uint32_t>(items, 0), uint32_t(index) * 4);
        const uint32_t vtable = at<uint32_t>(item, 0);
        eax = CallRegs(at<uint32_t>(vtable, 0xC), {{&X86Context::ecx, item}, {&X86Context::eax, vtable}, {&X86Context::edx, at<uint32_t>(items, 0)}}, {});
        shown++;
        index++;
    }
    return eax;
}

// a menu's update (the time on the stack): when its timer runs (flag bit 7, +0x32 not 0xff) the time is taken off it,
// and once it is used up (0 or less) the menu's timer method (+0xc0) runs and the timer starts again (0x83ebf8, or
// 0x83edd0 with flag bit 8); then every item updated (+0x10, the time). xmm0 and eax as the game's code leaves them
uint32_t UIMenu_Update(uint32_t menu, uint32_t time, uint32_t eax) {
    X86Context& ctx = *t_ctx;
    Depth depth(8);
    eax = uint32_t(at<uint8_t>(menu, 0x2A)) >> 7;
    if ((eax & 1) && at<uint8_t>(menu, 0x32) != 0xFF) {
        const float left = at<float>(menu, 0x1C) - std::bit_cast<float>(time);
        ctx.xmm[0] = {};
        ctx.xmm[0].f[0] = left;
        ctx.xmm[1] = {};
        at<float>(menu, 0x1C) = left;
        if (left <= 0.0f) {
            MethodEdx(menu, 0xC0, eax);
            ctx.xmm[0] = {};
            ctx.xmm[0].u[0] = title_global<uint32_t>(0x0083EBF8);
            eax = uint32_t(at<uint16_t>(menu, 0x2A)) >> 8;
            at<uint32_t>(menu, 0x1C) = title_global<uint32_t>(0x0083EBF8);
            if (eax & 1) {
                ctx.xmm[0].u[0] = title_global<uint32_t>(0x0083EDD0);
                at<uint32_t>(menu, 0x1C) = title_global<uint32_t>(0x0083EDD0);
            }
        }
    }
    if (at<int16_t>(menu, 0x26) <= 0) return eax;
    Depth more(4);
    for (int32_t i = 0; i < at<int16_t>(menu, 0x26); i++) {
        MethodEdx(at<uint32_t>(at<uint32_t>(menu, 4), uint32_t(i) * 4), 0x10, eax, {time});
        eax = uint32_t(int32_t(at<int16_t>(menu, 0x26)));
    }
    return eax;
}

// a panel drawn: its pictures (+0x44) but the one at +0x18, then, unless its texts are hidden (+0x1c), each text
// (+0x44, and +0x3c when that drew nothing). eax as the game's code leaves it
uint32_t Panel_Draw(uint32_t panel) {
    Depth depth(4);
    uint32_t eax = at<uint32_t>(panel, 8);
    for (uint32_t i = 0; i < eax; i++) {
        if (i != at<uint32_t>(panel, 0x18)) MethodEdx(at<uint32_t>(at<uint32_t>(panel, 0), i * 4), 0x44, at<uint32_t>(panel, 0));
        eax = at<uint32_t>(panel, 8);
    }
    eax = (eax & ~0xFFu) | at<uint8_t>(panel, 0x1C);
    if (eax & 0xFF) return eax;
    eax = at<uint32_t>(panel, 0x14);
    for (uint32_t i = 0; i < eax; i++) {
        const uint32_t drew = MethodEdx(at<uint32_t>(at<uint32_t>(panel, 0xC), i * 4), 0x44, at<uint32_t>(panel, 0xC));
        if (!(drew & 0xFF)) MethodEdx(at<uint32_t>(at<uint32_t>(panel, 0xC), i * 4), 0x3C, at<uint32_t>(panel, 0xC));
        eax = at<uint32_t>(panel, 0x14);
    }
    return eax;
}

namespace {

// Panel_Draw and UIMenu_Draw as the game's code calls them (a call: its return address below the caller's esp)
uint32_t CallPanelDraw(uint32_t panel) {
    Depth ret(4);
    return Panel_Draw(panel);
}
uint32_t CallMenuDraw(uint32_t menu, uint32_t eax) {
    Depth ret(4);
    return UIMenu_Draw(menu, eax);
}

}  // namespace

// the background movie's frame drawn when it plays (not 0x95f916, a movie at 0x95f454): its frame step (vtable +8),
// the subtitles, its texture onto the movie quad, the quad listed. eax the list's
uint32_t DrawMovieFrame(uint32_t eax) {
    eax = (eax & ~0xFFu) | title_global<uint8_t>(kNoMovie);
    if (eax & 0xFF) return eax;
    const uint32_t movie = title_global<uint32_t>(kMovie);
    if (!movie) return eax;
    eax = MethodEdx(movie, 8, eax);
    eax = CallEax(kSubtitles, eax, {});
    eax = CallRegs(kMovieTexture, {{&X86Context::ecx, title_global<uint32_t>(kMovie)}, {&X86Context::eax, eax}}, {});
    const uint32_t quad = title_global<uint32_t>(kMovieQuad);
    at<uint32_t>(quad, 0x60) = eax;
    return CallRegs(kListAddQuad, {{&X86Context::ecx, quad}, {&X86Context::eax, eax}}, {quad});
}

// Movie_DrawFrame: the same, eax 4 with the movie off, -1 without a movie, else the movie's frame step's
uint32_t Movie_DrawFrame() {
    if (title_global<uint8_t>(kNoMovie)) return 4;
    const uint32_t movie = title_global<uint32_t>(kMovie);
    if (!movie) return 0xFFFFFFFF;
    Depth depth(4);
    const uint32_t step = Method(movie, 8);
    CallEax(kSubtitles, step, {});
    const uint32_t texture = CallRegs(kMovieTexture, {{&X86Context::ecx, title_global<uint32_t>(kMovie)}, {&X86Context::eax, step}}, {});
    const uint32_t quad = title_global<uint32_t>(kMovieQuad);
    at<uint32_t>(quad, 0x60) = texture;
    CallRegs(kListAddQuad, {{&X86Context::ecx, quad}, {&X86Context::eax, texture}}, {quad});
    return step;
}

// the dialog drawn: its three buttons' layer (+0x58: 3 while a dialog is up at 0x95f8f8, else 4), then, when the
// dialog manager's dialog (+0x1c) is shown (its alpha +0x40 at least 0x83eafc), its items. xmm0 that alpha
uint32_t UIDialog_Draw(uint32_t dialog) {
    {
        Depth depth(8);
        for (uint32_t i = 0; i < 3; i++) {
            const uint32_t layer = title_global<uint32_t>(0x0095F8F8) ? 3 : 4;
            MethodEdx(at<uint32_t>(at<uint32_t>(dialog, 4), i * 4), 0x58, at<uint32_t>(dialog, 4), {layer});
        }
    }
    const uint32_t manager = title_global<uint32_t>(0x0095F900);
    const float alpha = at<float>(at<uint32_t>(manager, 0x1C), 0x40);
    t_ctx->xmm[0] = {};
    t_ctx->xmm[0].f[0] = alpha;
    if (!(alpha >= g(0x0083EAFC))) return manager;
    return UIMenu_Draw(dialog, manager);
}

// a chapter loading screen drawn: the title's alpha 0 (+0x7c), the panel, the items, the chapter text (+0x3c), then
// the mission texts' text drawn once per mission (+0x44 on +0x4c) and the current chapter's once per chapter
uint32_t LoadingScreen_Draw(uint32_t menu, uint32_t title, uint32_t chapter, uint32_t missions, uint32_t chapter_text, uint32_t chapters) {
    Depth depth(8);
    uint32_t eax = Method(at<uint32_t>(menu, title), 0x7C, {0});
    if (const uint32_t panel = at<uint32_t>(menu, 0x34)) eax = CallPanelDraw(panel);
    eax = CallMenuDraw(menu, eax);
    eax = MethodEdx(at<uint32_t>(menu, chapter), 0x3C, eax);
    for (uint32_t i = 0; i < missions; i++) eax = Method(at<uint32_t>(menu, 0x4C), 0x44);
    for (uint32_t i = 0; i < chapters; i++) eax = MethodEdx(at<uint32_t>(menu, chapter_text), 0x44, eax);
    return eax;
}

// the Maubeuge loading screen: the title's alpha 0 (+0x50), the panel, the items, the chapter text (+0x58), its three
// texts (+0x44..+0x4c)
uint32_t LoadMaubeugeMenu_Draw(uint32_t menu) {
    Depth depth(8);
    uint32_t eax = Method(at<uint32_t>(menu, 0x50), 0x7C, {0});
    if (const uint32_t panel = at<uint32_t>(menu, 0x34)) eax = CallPanelDraw(panel);
    eax = CallMenuDraw(menu, eax);
    eax = MethodEdx(at<uint32_t>(menu, 0x58), 0x3C, eax);
    for (uint32_t i = 0; i < 3; i++) eax = Method(at<uint32_t>(menu, 0x44 + i * 4), 0x44);
    return eax;
}

// the pause menu: its objects +0x38 and +0x3c, the panel, the items
uint32_t PauseMenu_Draw(uint32_t menu) {
    uint32_t eax;
    {
        Depth depth(8);
        eax = at<uint32_t>(menu, 0x38);
        if (eax) eax = Method(eax, 0x3C);
        if (const uint32_t object = at<uint32_t>(menu, 0x3C)) eax = MethodEdx(object, 0x3C, object);
        else eax = 0;
        if (const uint32_t panel = at<uint32_t>(menu, 0x34)) eax = CallPanelDraw(panel);
    }
    return UIMenu_Draw(menu, eax);
}

// the advanced options: the texts +0x98, +0x9c (from row 10 on) and +0xa0, the panel, the items
uint32_t AdvancedOptionsMenu_Draw(uint32_t menu) {
    uint32_t eax;
    {
        Depth depth(8);
        eax = at<uint32_t>(menu, 0x98);
        if (eax) eax = Method(eax, 0x3C);
        if (at<int16_t>(menu, 0x22) >= 10) {
            eax = at<uint32_t>(menu, 0x9C);
            if (eax) eax = MethodEdx(eax, 0x3C, eax);
        }
        eax = at<uint32_t>(menu, 0xA0);
        if (eax) eax = Method(eax, 0x3C);
        if (const uint32_t panel = at<uint32_t>(menu, 0x34)) eax = CallPanelDraw(panel);
    }
    return UIMenu_Draw(menu, eax);
}

// the Live menus: the panel, the object +0x38, the background movie's frame, the items
uint32_t LiveMenu_Draw(uint32_t menu, uint32_t eax) {
    {
        Depth depth(8);
        if (const uint32_t panel = at<uint32_t>(menu, 0x34)) eax = CallPanelDraw(panel);
        eax = at<uint32_t>(menu, 0x38);
        if (eax) eax = Method(eax, 0x3C);
        eax = DrawMovieFrame(eax);
    }
    return UIMenu_Draw(menu, eax);
}

// the bonus characters: the panel, the objects +0x38, +0x68, +0x6c, +0x70, the quad +0x80 listed, the items
uint32_t BonusCharactersMenu_Draw(uint32_t menu, uint32_t eax) {
    {
        Depth depth(8);
        if (const uint32_t panel = at<uint32_t>(menu, 0x34)) eax = CallPanelDraw(panel);
        for (uint32_t off : {0x38u, 0x68u, 0x6Cu, 0x70u}) {
            eax = at<uint32_t>(menu, off);
            if (eax) eax = (off == 0x38 || off == 0x6C) ? Method(eax, 0x3C) : MethodEdx(eax, 0x3C, eax);
        }
        eax = CallEax(kListAddQuad, menu + 0x80, {menu + 0x80});
    }
    return UIMenu_Draw(menu, eax);
}

// the options screens: the panel, the help bar +0x38 (back above the given row, else the options help) drawn (when
// there is one, for the gameplay menu), the items, then the background movie's frame
uint32_t OptionsScreen_Draw(uint32_t menu, int16_t row, bool check_bar, uint32_t eax) {
    {
        Depth depth(8);
        if (const uint32_t panel = at<uint32_t>(menu, 0x34)) eax = CallPanelDraw(panel);
        const uint32_t bar = at<uint32_t>(menu, 0x38);
        if (at<int16_t>(menu, 0x22) < row) eax = Method(bar, 0x6C, {kHelpBack});
        else eax = MethodEdx(bar, 0x6C, eax, {kHelpOptions});
        eax = at<uint32_t>(menu, 0x38);
        if (eax || !check_bar) eax = Method(eax, 0x3C);
        eax = CallMenuDraw(menu, eax);
    }
    return DrawMovieFrame(eax);
}

}  // namespace decomp

// the menu in ecx
DECOMP_FUNC(00314C30) {
    ctx.eax = decomp::UIMenu_Draw(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the menu in ecx, the time on the stack (ret 4)
DECOMP_FUNC(00314BA0) {
    ctx.eax = decomp::UIMenu_Update(ctx.ecx, decomp::Arg(ctx, 0), ctx.eax);
    ctx.esp += 4 + 4;
}

// the panel in esi
DECOMP_FUNC(00310010) {
    ctx.eax = decomp::Panel_Draw(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0030FE00) {
    ctx.eax = decomp::Movie_DrawFrame();
    decomp::ReturnCdecl(ctx);
}

// the draws: the menu (or dialog) in ecx
DECOMP_FUNC(0031F690) {
    ctx.eax = decomp::UIDialog_Draw(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0031E100) {
    ctx.eax = decomp::LoadingScreen_Draw(ctx.ecx, 0x94, 0xA8, 0x13, 0x9C, 3);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0031E210) {
    ctx.eax = decomp::LoadingScreen_Draw(ctx.ecx, 0x108, 0x124, 0x30, 0x110, 5);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0031E320) {
    ctx.eax = decomp::LoadingScreen_Draw(ctx.ecx, 0xF0, 0x10C, 0x2A, 0xF8, 5);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0031E000) {
    ctx.eax = decomp::LoadMaubeugeMenu_Draw(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0031F440) {
    ctx.eax = decomp::PauseMenu_Draw(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0031F3E0) {
    ctx.eax = decomp::AdvancedOptionsMenu_Draw(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// InGameLiveOptionsMenu_Draw, XboxLiveMenu_Draw
DECOMP_FUNC(002226E0) {
    ctx.eax = decomp::LiveMenu_Draw(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00222750) {
    ctx.eax = decomp::LiveMenu_Draw(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0031D820) {
    ctx.eax = decomp::BonusCharactersMenu_Draw(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// ScreenMenu_Draw (back above row 1), ControllerConfigMenu_Draw (row 5), GameplayMenu_Draw (row 5, the bar checked)
DECOMP_FUNC(0031E790) {
    ctx.eax = decomp::OptionsScreen_Draw(ctx.ecx, 1, false, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0031EB90) {
    ctx.eax = decomp::OptionsScreen_Draw(ctx.ecx, 5, false, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0031EC10) {
    ctx.eax = decomp::OptionsScreen_Draw(ctx.ecx, 5, true, ctx.eax);
    decomp::ReturnCdecl(ctx);
}
