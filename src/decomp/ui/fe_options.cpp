// ui / fe_options: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include <cmath>
#include "decomp/regs.h"

// the port's hook inside ControllerConfigMenu_RestoreSelection (src/game/pad_layout.cpp), called where the game's
// code has it
bool ControllerChoiceOpen(X86Context& ctx, uint8_t* base);

// ---- from fe_construct.cpp ----
// The front end's menus built, decompiled: the base menu's and the grid menu's set-up, the screen manager's, and the
// constructors of the front end's menus (each a menu set up for its owner, its vtable and its own fields cleared),
// the dialog, the dialog manager and the front end's root. FrontEndMenu_Construct calls each constructor with the
// new object in ecx and its owner (the screen manager) in eax; the object comes back in eax.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t kAlloc16 = 0x00042C30;      // the same, 16-byte aligned (size)

// a virtual method with this in ecx and no arguments; its answer in eax
uint32_t Method(uint32_t self, uint32_t slot) {
    return CallReg(&X86Context::ecx, self, at<uint32_t>(at<uint32_t>(self, 0), slot), {});
}

// zeros in count bytes at offsets of the object
void Zero32(uint32_t self, std::initializer_list<uint32_t> offsets) {
    for (uint32_t o : offsets) at<uint32_t>(self, o) = 0;
}
void Zero8(uint32_t self, std::initializer_list<uint32_t> offsets) {
    for (uint32_t o : offsets) at<uint8_t>(self, o) = 0;
}
}  // namespace
uint32_t UIMenu_Init(uint32_t self, int32_t count, uint32_t owner, uint32_t width, uint32_t height, uint16_t word,
                     uint32_t flags);
namespace {

// the usual front-end menu: count items, 320 by 240, word 8, no flags
void MenuInit(uint32_t self, uint32_t owner, int32_t count) { UIMenu_Init(self, count, owner, 0x140, 0xF0, 8, 0); }

void SetXmm0(float v) { t_ctx->xmm[0].f[0] = v, t_ctx->xmm[0].u[1] = t_ctx->xmm[0].u[2] = t_ctx->xmm[0].u[3] = 0; }
}  // namespace

// AdvancedOptionsMenu_Construct (12 items, vtable 0x0082a388; flags 0x180)
uint32_t AdvancedOptionsMenu_Construct(uint32_t self, uint32_t owner) {
    MenuInit(self, owner, 12);
    at<uint32_t>(self, 0) = 0x0082A388;
    at<uint32_t>(self, 0xB4) = 0;
    at<uint16_t>(self, 0x2A) |= 0x180;
    at<uint8_t>(self, 0x33) = 0;
    at<uint32_t>(self, 0x34) = 0;
    at<float>(self, 0xB8) = 0.0f;
    at<uint32_t>(self, 0xB0) = 0xFFFFFFFF;
    SetXmm0(0.0f);
    return self;
}

// ScreenMenu_Construct (3 items, vtable 0x00828b88; flag 0x40)
uint32_t ScreenMenu_Construct(uint32_t self, uint32_t owner) {
    MenuInit(self, owner, 3);
    at<uint32_t>(self, 0) = 0x00828B88;
    at<uint32_t>(self, 0x4C) = 0;
    at<uint8_t>(self, 0x2A) |= 0x40;
    at<uint8_t>(self, 0x33) = 5;
    Zero32(self, {0x34, 0x38});
    at<float>(self, 0x54) = 0.0f;
    at<uint32_t>(self, 0x58) = 0xFFFFFFFF;
    at<uint8_t>(self, 0x50) = 1;
    SetXmm0(0.0f);
    return self;
}

// GameplayMenu_Construct (7 items, vtable 0x00828930)
uint32_t GameplayMenu_Construct(uint32_t self, uint32_t owner) {
    MenuInit(self, owner, 7);
    at<uint32_t>(self, 0) = 0x00828930;
    at<uint32_t>(self, 0x78) = 0;
    at<uint8_t>(self, 0x7D) = 1;
    at<uint8_t>(self, 0x7E) = 1;
    Zero32(self, {0x34, 0x38});
    Zero8(self, {0x7C, 0x7F, 0x80});
    at<uint8_t>(self, 0x33) = 5;
    at<float>(self, 0x84) = 0.0f;
    at<uint32_t>(self, 0x88) = 0xFFFFFFFF;
    SetXmm0(0.0f);
    return self;
}

// ControllerConfigMenu_Construct (7 items, vtable 0x00829c48; flags 0x180; +0xb8 and +0xbc 25)
uint32_t ControllerConfigMenu_Construct(uint32_t self, uint32_t owner) {
    MenuInit(self, owner, 7);
    at<uint32_t>(self, 0) = 0x00829C48;
    at<uint32_t>(self, 0xC4) = 0;
    at<uint16_t>(self, 0x2A) |= 0x180;
    at<uint32_t>(self, 0xB8) = 0x19;
    at<uint32_t>(self, 0xBC) = 0x19;
    Zero32(self, {0x34, 0x38, 0xC0, 0xD4});
    at<uint8_t>(self, 0xCC) = 0;
    at<uint8_t>(self, 0x33) = 5;
    at<float>(self, 0xC8) = 0.0f;
    at<uint32_t>(self, 0xD0) = 0xFFFFFFFF;
    at<uint8_t>(self, 0xCD) = 1;
    SetXmm0(0.0f);
    return self;
}
}  // namespace
#define MENU_CTOR(addr, call)                 \
    DECOMP_FUNC(addr) {                       \
        const uint32_t self = ctx.ecx;        \
        const uint32_t owner = ctx.eax;       \
        ctx.eax = (call);                     \
        (void)self, (void)owner;              \
        decomp::ReturnCdecl(ctx);             \
    }

MENU_CTOR(003315E0, decomp::AdvancedOptionsMenu_Construct(self, owner))
MENU_CTOR(00330FD0, decomp::ScreenMenu_Construct(self, owner))
MENU_CTOR(00331150, decomp::GameplayMenu_Construct(self, owner))
MENU_CTOR(003310D0, decomp::ControllerConfigMenu_Construct(self, owner))

// ---- from fe_draw.cpp ----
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
uint32_t Method_fe_draw(uint32_t object, uint32_t slot, std::initializer_list<uint32_t> args = {}) {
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
}  // namespace
uint32_t UIMenu_Draw(uint32_t menu, uint32_t eax);
uint32_t Panel_Draw(uint32_t panel);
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

// the advanced options: the texts +0x98, +0x9c (from row 10 on) and +0xa0, the panel, the items
uint32_t AdvancedOptionsMenu_Draw(uint32_t menu) {
    uint32_t eax;
    {
        Depth depth(8);
        eax = at<uint32_t>(menu, 0x98);
        if (eax) eax = Method_fe_draw(eax, 0x3C);
        if (at<int16_t>(menu, 0x22) >= 10) {
            eax = at<uint32_t>(menu, 0x9C);
            if (eax) eax = MethodEdx(eax, 0x3C, eax);
        }
        eax = at<uint32_t>(menu, 0xA0);
        if (eax) eax = Method_fe_draw(eax, 0x3C);
        if (const uint32_t panel = at<uint32_t>(menu, 0x34)) eax = CallPanelDraw(panel);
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
        if (at<int16_t>(menu, 0x22) < row) eax = Method_fe_draw(bar, 0x6C, {kHelpBack});
        else eax = MethodEdx(bar, 0x6C, eax, {kHelpOptions});
        eax = at<uint32_t>(menu, 0x38);
        if (eax || !check_bar) eax = Method_fe_draw(eax, 0x3C);
        eax = CallMenuDraw(menu, eax);
    }
    return DrawMovieFrame(eax);
}
}  // namespace

DECOMP_FUNC(0031F3E0) {
    ctx.eax = decomp::AdvancedOptionsMenu_Draw(ctx.ecx);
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

// ---- from fe_input.cpp ----
// The front end's menus answering the pad: up, down, left, right, A and back on the bonus, special, gameplay,
// controller, pause and advanced options screens, what each does when it is left or shown again (its selection
// restored), and the small helpers that drop a bonus screen's loaded picture, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Every screen is a UIMenu (ui_menu.cpp, fe_draw.cpp): +8 its screen manager, +0x22 the selected item (16-bit), +0x38
// its help bar. Its vtable: +0x10 refresh, +0x88 select (index, flag), +0xb0 / +0xb4 the previous / next item; the
// handlers sit at +0x40 (shown again), +0x44 (left), +0x50 up, +0x54 down, +0x58 left, +0x5c right, +0x60 A, +0x64
// back, each thiscall taking one stack argument it does not read. A bonus screen streams one picture at a time from
// the disc: a texture, the open file's handle and its buffer, which the release helpers drop (the bound textures
// reset first). The screens' own helpers take the menu in a register (eax, esi, ebx or edi, as the game's code
// passes it); every method gets the vtable in the register the game's code loads it into.
namespace decomp {
namespace {
constexpr uint32_t kRestoreSelection = 0x00314B20;  // UIMenu_RestoreSelection (ecx the menu)

constexpr uint32_t X86Context::*kEax = &X86Context::eax;
constexpr uint32_t X86Context::*kEcx = &X86Context::ecx;
constexpr uint32_t X86Context::*kEbx = &X86Context::ebx;
constexpr uint32_t X86Context::*kEsi = &X86Context::esi;

// a method of a UI object by its vtable slot (thiscall), the vtable in eax (or in edx, eax then as given)
uint32_t Method_fe_input(uint32_t object, uint32_t slot, std::initializer_list<uint32_t> args = {}) {
    const uint32_t vtable = at<uint32_t>(object, 0);
    return CallRegs(at<uint32_t>(vtable, slot), {{kEcx, object}, {kEax, vtable}}, args);
}
uint32_t MethodEdx_fe_input(uint32_t object, uint32_t slot, uint32_t eax, std::initializer_list<uint32_t> args = {}) {
    const uint32_t vtable = at<uint32_t>(object, 0);
    return CallRegs(at<uint32_t>(vtable, slot), {{kEcx, object}, {kEax, eax}, {&X86Context::edx, vtable}}, args);
}

// the game's stack depth for the life of the scope with one register pushed there, as the game's push does
struct Pushed {
    uint32_t saved;
    explicit Pushed(uint32_t value) : saved(t_ctx->esp) {
        t_ctx->esp -= 4;
        kernel::W32(t_ctx->esp, value);
    }
    ~Pushed() { t_ctx->esp = saved; }
};

int32_t Selected(uint32_t menu) { return at<int16_t>(menu, 0x22); }

// a screen's helper taking the menu in esi, eax as the game's code leaves it
uint32_t HelperEsi(uint32_t fn, uint32_t menu, uint32_t eax) { return CallRegs(fn, {{kEax, eax}, {kEsi, menu}}, {}); }

// the pause and advanced options lists wrap: moving down from the last item (or up from the first) selects the first
// (or the last) one and refreshes the screen; then (when given) a helper taking the menu in esi
uint32_t MoveWrapping(uint32_t menu, uint32_t slot, int32_t from, uint32_t to, uint32_t then = 0) {
    Pushed esi(t_ctx->esi);
    Pushed edi(t_ctx->edi);
    const int32_t old = Selected(menu);
    uint32_t eax = Method_fe_input(menu, slot);
    if (old == from) {
        eax = MethodEdx_fe_input(menu, 0x88, eax, {to, 1});
        eax = Method_fe_input(menu, 0x10);
    }
    if (then) eax = HelperEsi(then, menu, eax);
    return eax;
}

// the gameplay screen moved up or down, its option texts refreshed (0x30e390, the menu in ebx)
uint32_t GameplayMenu_Move(uint32_t menu, uint32_t slot) {
    Pushed ebx(t_ctx->ebx);
    const uint32_t eax = Method_fe_input(menu, slot);
    return CallRegs(0x0030E390, {{kEbx, menu}, {kEax, eax}}, {});
}

// the controller screen moved up or down, its label colors refreshed (ControllerConfigMenu_UpdateLabelColors)
uint32_t ControllerConfigMenu_Move(uint32_t menu, uint32_t slot) {
    Pushed esi(t_ctx->esi);
    const uint32_t eax = Method_fe_input(menu, slot);
    return HelperEsi(0x0030E080, menu, eax);
}
}  // namespace

uint32_t GameplayMenu_OnUp(uint32_t menu) { return GameplayMenu_Move(menu, 0xB0); }
uint32_t GameplayMenu_OnDown(uint32_t menu) { return GameplayMenu_Move(menu, 0xB4); }
uint32_t ControllerConfigMenu_OnUp(uint32_t menu) { return ControllerConfigMenu_Move(menu, 0xB0); }
uint32_t ControllerConfigMenu_OnDown(uint32_t menu) { return ControllerConfigMenu_Move(menu, 0xB4); }

// the advanced options wrap between their first and twelfth items, then their values are shown (0x30e4c0, esi)
uint32_t AdvancedOptionsMenu_OnDown(uint32_t menu) { return MoveWrapping(menu, 0xB4, 0x0B, 0, 0x0030E4C0); }
uint32_t AdvancedOptionsMenu_OnUp(uint32_t menu) { return MoveWrapping(menu, 0xB0, 0, 0x0B, 0x0030E4C0); }

// the advanced options shown again: the selection restored, a sound flag (0x56720 on the sound object from 0x55e40,
// with [0x8dcf18] and 14) cleared, the settings read back (AdvancedOptionsMenu_LoadSettings) and shown (0x30e4c0)
uint32_t AdvancedOptionsMenu_RestoreSelection(uint32_t menu) {
    Pushed esi(t_ctx->esi);
    CallRegs(kRestoreSelection, {{kEcx, menu}, {kEsi, menu}}, {});
    const uint32_t id = title_global<uint32_t>(0x008DCF18);
    const uint32_t sound = CallRegs(0x00055E40, {{kEax, id}, {kEsi, menu}}, {id, 0x0E});
    uint32_t eax = CallRegs(0x00056720, {{kEax, sound}, {kEcx, sound}, {kEsi, menu}}, {id, 0x0E});
    eax = HelperEsi(0x003291A0, menu, eax);
    return HelperEsi(0x0030E4C0, menu, eax);
}
}  // namespace
#define FE_HANDLER(addr, call)       \
    DECOMP_FUNC(addr) {              \
        ctx.eax = decomp::call;      \
        ctx.esp += 4 + 4;            \
    }

FE_HANDLER(000126B0, GameplayMenu_OnUp(ctx.ecx))
FE_HANDLER(000126D0, GameplayMenu_OnDown(ctx.ecx))
FE_HANDLER(000127C0, ControllerConfigMenu_OnUp(ctx.ecx))
FE_HANDLER(000127E0, ControllerConfigMenu_OnDown(ctx.ecx))
FE_HANDLER(00313BC0, AdvancedOptionsMenu_OnDown(ctx.ecx))
FE_HANDLER(00313C00, AdvancedOptionsMenu_OnUp(ctx.ecx))

DECOMP_FUNC(00329C50) {
    ctx.eax = decomp::AdvancedOptionsMenu_RestoreSelection(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// ---- from fe_menus.cpp ----
// The front end's menus (pause, loading, options, bonus, profile, special materials and the rest): their destructors,
// decompiled. Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under
// GPL-3.0); the code is rebuilt from the game's own code.
//
// Every one of these menus is a UIMenu (ui_menu.cpp) with a panel of pictures and texts and up to three child
// objects of its own. Each destructor (the menu in eax) puts its vtable back, deletes the panel and the children
// (some of them clearing the pointers as they go), then destroys the menu; each deleting destructor (thiscall, the
// flags on the stack) calls it and frees the menu on request.
namespace decomp {
uint32_t Panel_Delete(uint32_t panel);;
uint32_t UIMenu_Dtor(uint32_t menu);;
namespace {

struct Child {
    uint32_t offset;
    bool clear;  // the pointer set to 0 once deleted
};

// a menu's own vtable, its panel deleted (the pointer cleared after when clear_panel), its children deleted (each
// through its deleting destructor, flags 1), then the UIMenu destructor; eax the menu items' free
uint32_t FrontEndMenu_Dtor(uint32_t menu, uint32_t vtable, uint32_t panel_offset, bool clear_panel,
                           std::initializer_list<Child> children) {
    at<uint32_t>(menu, 0) = vtable;
    if (const uint32_t panel = at<uint32_t>(menu, panel_offset)) {
        Panel_Delete(panel);
        if (clear_panel) at<uint32_t>(menu, panel_offset) = 0;
    }
    for (const Child& c : children) {
        if (const uint32_t child = at<uint32_t>(menu, c.offset)) {
            CallReg(&X86Context::ecx, child, at<uint32_t>(at<uint32_t>(child, 0), 0), {1});
            if (c.clear) at<uint32_t>(menu, c.offset) = 0;
        }
    }
    return UIMenu_Dtor(menu);
}
}  // namespace

// panel +0x34, child +0x38
uint32_t GameplayMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00828930, 0x34, false, {{0x38, false}}); }

// panel +0x34, child +0x38
uint32_t ControllerConfigMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00829C48, 0x34, false, {{0x38, false}}); }

// panel +0x34, child +0x38
uint32_t ScreenMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00828B88, 0x34, false, {{0x38, false}}); }

// panel +0x34, child +0x38
uint32_t OptionsMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00829348, 0x34, false, {{0x38, false}}); }

// panel +0x34
uint32_t AdvancedOptionsMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x0082A388, 0x34, false, {}); }
}  // namespace

DECOMP_FUNC(00012640) {
    ctx.eax = decomp::GameplayMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00012730) {
    ctx.eax = decomp::ControllerConfigMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00012820) {
    ctx.eax = decomp::ScreenMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00012A80) {
    ctx.eax = decomp::OptionsMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00012C00) {
    ctx.eax = decomp::AdvancedOptionsMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00012710) {
    const uint32_t menu = ctx.ecx;
    decomp::GameplayMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00012800) {
    const uint32_t menu = ctx.ecx;
    decomp::ControllerConfigMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00012930) {
    const uint32_t menu = ctx.ecx;
    decomp::ScreenMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00012B60) {
    const uint32_t menu = ctx.ecx;
    decomp::OptionsMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00012C80) {
    const uint32_t menu = ctx.ecx;
    decomp::AdvancedOptionsMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

// ---- from fe_options.cpp ----
// The front end's options and profile screens, decompiled: the options and gameplay screens' selection restored (with
// the background movie opened once), the advanced options' resume, the single player screen's update, an option
// item's next value, the create profile screen's select and finish, the autosave slot.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t X86Context::*kEdx = &X86Context::edx;
constexpr uint32_t kMovieOpen = 0x00332030;         // Movie_Open (cdecl, the name; answers in al)
constexpr uint32_t kSetQuadRect = 0x0005DED0;       // nglSetQuadRect (cdecl: quad, x, y, w, h)
constexpr uint32_t kOn = 0x0082C550;                // the "on" text of an option
constexpr uint32_t kOff = 0x0082C540;               // the "off" text

uint32_t WithAl(uint32_t eax, uint8_t al) { return (eax & ~0xFFu) | al; }

// the game's stack depth below the entry esp for the life of the scope (its pushes and locals), so the calls run on
// the same stack addresses as in the game (some callees keep a stack address in a global)
struct Depth_fe_options {
    uint32_t saved;
    explicit Depth_fe_options(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~Depth_fe_options() { t_ctx->esp = saved; }
};

// a method of a UI object by its vtable slot (thiscall), the vtable in the given register
uint32_t Method_fe_options(uint32_t object, uint32_t slot, std::initializer_list<uint32_t> args, uint32_t X86Context::*vt_reg) {
    const uint32_t vtable = at<uint32_t>(object, 0);
    return CallRegs(at<uint32_t>(vtable, slot), {{kEcx, object}, {vt_reg, vtable}}, args);
}

// the background movie ("Propgnda") opened once, full screen (0x95f91a its flag); eax as the game's code leaves it
uint32_t OpenBackgroundMovie(uint32_t eax) {
    eax = WithAl(eax, title_global<uint8_t>(0x0095F91A));
    if (eax & 0xFF) return eax;
    eax = Call(kMovieOpen, {0x0082CACC});
    if ((eax & 0xFF) == 0) return eax;
    eax = title_global<uint32_t>(0x0095F458);
    eax = Call(kSetQuadRect, {eax, 0, 0, 0x44200000, 0x43F00000});
    title_global<uint8_t>(0x0095F91A) = 1;
    return eax;
}

// an option's on or off text shown (the label's +0x6c), the vtable in edx and the text in eax
uint32_t ShowOnOff(uint32_t label, uint8_t on) {
    const uint32_t text = on ? kOn : kOff;
    const uint32_t vtable = at<uint32_t>(label, 0);
    return CallRegs(at<uint32_t>(vtable, 0x6C), {{kEcx, label}, {kEdx, vtable}, {kEax, text}}, {text});
}

// OptionsMenu_RestoreSelection: the selection restored, the remembered row (+0x3c) selected again (+0x88), the
// background movie opened
uint32_t OptionsMenu_RestoreSelection(uint32_t menu) {
    uint32_t eax;
    {
        Depth_fe_options d(4);  // push esi
        CallRegs(kRestoreSelection, {{kEcx, menu}, {kEsi, menu}}, {});
        eax = Method_fe_options(menu, 0x88, {at<uint32_t>(menu, 0x3C), 1}, kEax);
    }
    return OpenBackgroundMovie(eax);
}

// GameplayMenu_RestoreSelection: the selection restored, the background movie opened, the five gameplay switches
// copied from the settings (+0x7c..+0x80) and shown on or off (the first one only in language 0), the labels coloured
uint32_t GameplayMenu_RestoreSelection(uint32_t menu) {
    Depth_fe_options d(12);  // push ebx, esi, edi
    uint32_t eax = CallRegs(kRestoreSelection, {{kEcx, menu}, {kEbx, menu}}, {});
    OpenBackgroundMovie(eax);
    at<uint8_t>(menu, 0x7C) = title_global<uint8_t>(0x008DCE68);
    at<uint8_t>(menu, 0x7E) = title_global<uint8_t>(0x008DCE6A);
    at<uint8_t>(menu, 0x7D) = title_global<uint8_t>(0x008DCE69);
    at<uint8_t>(menu, 0x7F) = title_global<uint32_t>(0x008DCE6C) != 0;
    at<uint8_t>(menu, 0x80) = title_global<uint8_t>(0x008DCE70);
    for (uint32_t i = 0; i < 5; i++) {
        if (title_global<uint32_t>(0x0095F5DC) != 0 && i == 0) continue;
        ShowOnOff(at<uint32_t>(menu, 0x3C + i * 4), at<uint8_t>(menu, 0x7C + i));
    }
    return CallRegs(0x0030E390, {{kEbx, menu}}, {});
}

// AdvancedOptionsMenu_ResumeGame: the advanced settings applied (0x331340), the pause flag 0x95f919 cleared, the
// bindings rebuilt (0x2b6ba0 with the table 0x95f4c4 in eax), the config written, the subtitle setting taken from
// the profile
uint32_t AdvancedOptionsMenu_ResumeGame(uint32_t menu) {
    Depth_fe_options d(4);  // push esi
    CallRegs(0x00331340, {{kEcx, menu}, {kEsi, menu}}, {});
    title_global<uint8_t>(0x0095F919) = 0;
    CallRegs(0x002B6BA0, {{kEax, title_global<uint32_t>(0x0095F4C4)}, {kEsi, menu}}, {});
    Call(0x0029C030, {0x0082CA00, 0x0082E098, 1});
    const uint32_t profiles = title_global<uint32_t>(0x0095F8FC);
    const uint8_t subtitles = at<uint8_t>(at<uint32_t>(at<uint32_t>(profiles, 4), 0), 0x40);
    title_global<uint8_t>(0x008DCE69) = subtitles;
    return WithAl(profiles, subtitles);
}
}  // namespace
}  // namespace

// the menu in ecx
DECOMP_FUNC(00339110) {
    ctx.eax = decomp::OptionsMenu_RestoreSelection(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00339050) {
    ctx.eax = decomp::GameplayMenu_RestoreSelection(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the menu in ecx, one stack argument not read (ret 4)
DECOMP_FUNC(00331590) {
    ctx.eax = decomp::AdvancedOptionsMenu_ResumeGame(ctx.ecx);
    ctx.esp += 8;
}

// ---- from fe_screens.cpp ----
// The front end's screens shown again (their selection restored): the generic UIMenu one, the mission loading
// screens with their mission ranges, the bonus characters' labels, the special concept art's pages and the chapter
// menu's left and right, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Every screen is a UIMenu (ui_menu.cpp): +0 the vtable, +4 its items, +0x22 the selected item and +0x24 the one to
// fall back to (16-bit, -1 none), +0x2a flags, +0x32 a byte reset to 0xff. Menu vtable: +0x10 refresh, +0x1c, +0x34
// (nothing selectable), +0x88 select (index, flag), +0x8c. Item vtable: +0x20 enable (flag), +0x24 whether it refuses
// selection (al), +0x30 text, +0x6c text, +0x7c alpha, +0x9c a float. Every call gets the registers the game's code
// leaves at it (the vtable in eax or edx, the object in ecx, the menu in esi, edi or ebx as the game keeps it).
namespace decomp {
namespace {
constexpr uint32_t kChapter = 0x008DCE48;           // the chapter reached
constexpr uint32_t X86Context::*kEdi = &X86Context::edi;

uint32_t Vtable(uint32_t object) { return at<uint32_t>(object, 0); }
uint32_t Slot(uint32_t object, uint32_t slot) { return at<uint32_t>(Vtable(object), slot); }

// a chapter picture of a loading screen: its field, the chapter from which it is shown, whether the game's code reads
// the chapter into eax before it and whether it calls through eax (else edx) holding the vtable
struct ChapterPicture {
    uint32_t field;
    int32_t from;
    bool loads_chapter, vtable_in_eax;
};

// a loading screen's missions up to first (eax, from 0) shown (alpha 1 through +0x7c) and, with bl, given the
// screen's color (+0x70: the 4 bytes before flag, set to 0x40 0x40 0x40 0xff once, bit 0 of flag); its chapter
// pictures shown from their chapters and, with bl, colored from the next one past. edi the menu; eax the last call's,
// the chapter or as given
template <size_t N>
uint32_t LoadMenu_ShowMissions(uint32_t menu, int32_t first, uint8_t bl, uint32_t flag,
                               const ChapterPicture (&pictures)[N]) {
    const uint32_t color = flag - 4;
    uint32_t eax = uint32_t(first);
    if (!(title_global<uint8_t>(flag) & 1)) {
        title_global<uint32_t>(flag) |= 1;
        title_global<uint8_t>(color) = 0x40;
        title_global<uint8_t>(color + 1) = 0x40;
        title_global<uint8_t>(color + 2) = 0x40;
        title_global<uint8_t>(color + 3) = 0xFF;
    }
    Pushed ebp(t_ctx->ebp);
    Pushed esi(t_ctx->esi);
    if (first >= 0) {
        for (int32_t i = 0; i <= first; i++) {
            const uint32_t o = at<uint32_t>(menu, 0x48 + uint32_t(i) * 4);
            eax = CallRegs(Slot(o, 0x7C), {{kEcx, o}, {kEax, Vtable(o)}, {kEdi, menu}}, {0x3F800000});  // 1.0f
            if (bl) {
                const uint32_t rgba = title_global<uint32_t>(color);
                eax = CallRegs(Slot(o, 0x70), {{kEcx, o}, {kEax, rgba}, {kEdx, Vtable(o)}, {kEdi, menu}}, {rgba});
            }
        }
    }
    for (const ChapterPicture& p : pictures) {
        if (p.loads_chapter) eax = title_global<uint32_t>(kChapter);
        if (title_global<int32_t>(kChapter) < p.from) continue;
        const uint32_t o = at<uint32_t>(menu, p.field);
        if (p.vtable_in_eax)
            eax = CallRegs(Slot(o, 0x7C), {{kEcx, o}, {kEax, Vtable(o)}, {kEdi, menu}}, {0x3F800000});
        else
            eax = CallRegs(Slot(o, 0x7C), {{kEcx, o}, {kEax, eax}, {kEdx, Vtable(o)}, {kEdi, menu}}, {0x3F800000});
    }
    if (!bl) return eax;
    for (const ChapterPicture& p : pictures) {
        if (title_global<int32_t>(kChapter) <= p.from + 1) continue;
        const uint32_t o = at<uint32_t>(menu, p.field), rgba = title_global<uint32_t>(color);
        eax = CallRegs(Slot(o, 0x70), {{kEcx, o}, {kEax, Vtable(o)}, {kEdx, rgba}, {kEdi, menu}}, {rgba});
    }
    return eax;
}
constexpr ChapterPicture kLoadingPictures[] = {{0xF4, 9, false, false}, {0xF8, 0x0A, false, true},
                                               {0xFC, 0x0B, false, false}, {0x100, 0x0C, true, true},
                                               {0x104, 0x0D, true, false}};

// a text set on an element (its vtable +0x6c), the vtable in edx and eax the text (as the game's code loads them)
uint32_t SetTextEdx(uint32_t o, uint32_t text, uint32_t menu) {
    return CallRegs(Slot(o, 0x6C), {{kEcx, o}, {kEax, text}, {kEdx, Vtable(o)}, {kEsi, menu}}, {text});
}

// the first items' value (their +0x84 into a word on the stack) shown on labels (+0x90): item 0, 1 and 4 onto the
// controller screen's labels +0x3c, +0x40 and +0x44 (the menu in esi)
uint32_t ControllerConfigMenu_UpdateLabelColors(uint32_t menu) {
    X86Context& c = *t_ctx;
    Pushed slot(c.ecx);
    static constexpr uint32_t kPairs[3][2] = {{0, 0x3C}, {1, 0x40}, {4, 0x44}};
    uint32_t eax = 0;
    for (const auto& p : kPairs) {
        const uint32_t item = at<uint32_t>(at<uint32_t>(menu, 4), p[0] * 4);
        eax = CallRegs(Slot(item, 0x84), {{kEcx, item}, {kEax, c.esp}, {kEdx, Vtable(item)}, {kEsi, menu}}, {c.esp});
        const uint32_t value = at<uint32_t>(eax, 0), label = at<uint32_t>(menu, p[1]);
        eax = CallRegs(Slot(label, 0x90), {{kEcx, label}, {kEax, value}, {kEdx, Vtable(label)}, {kEsi, menu}},
                       {value});
    }
    return eax;
}

// a controller option's on or off text (0x82c550 on, 0x82c540 off) by its flag, on its label, then the labels'
// colors (the menu in eax)
uint32_t ControllerConfigMenu_UpdateOptionText(uint32_t menu, uint32_t flag, uint32_t label) {
    Pushed esi(t_ctx->esi);
    const uint32_t text = at<uint8_t>(menu, flag) ? 0x0082C550u : 0x0082C540u;
    const uint32_t eax = SetTextEdx(at<uint32_t>(menu, label), text, menu);
    return CallRegs(0x0030E080, {{kEax, eax}, {kEsi, menu}}, {});
}
}  // namespace
}  // namespace

DECOMP_FUNC(00313610) {
    ctx.eax = decomp::LoadMenu_ShowMissions(ctx.edi, int32_t(ctx.eax), uint8_t(ctx.ebx), 0x0098B830,
                                            decomp::kLoadingPictures);
    decomp::ReturnCdecl(ctx);
}

// the menu in esi
DECOMP_FUNC(0030E080) {
    ctx.eax = decomp::ControllerConfigMenu_UpdateLabelColors(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the vibration (+0xcd on +0x40) and invert aim (+0xcc on +0x3c) texts: the menu in eax
DECOMP_FUNC(0030E2F0) {
    ctx.eax = decomp::ControllerConfigMenu_UpdateOptionText(ctx.eax, 0xCD, 0x40);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0030E320) {
    ctx.eax = decomp::ControllerConfigMenu_UpdateOptionText(ctx.eax, 0xCC, 0x3C);
    decomp::ReturnCdecl(ctx);
}

// ---- from a1_r26.cpp ----
// Agent 1, round 26: small front end functions (0x30BE60-0x338960): menu and dialog callbacks, save and profile
// storage checks, bonus image loaders, UI text, picture and HUD element methods, pause screen unpausing and the
// launch loading screen.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0) where
// it names them; the others are named from what the code does. The code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Methods take their object in ecx (thiscall)
// unless a comment says otherwise; menu objects hang off the screens at [0x95F8F8]+4 (+0x3C, +0x40) and
// [0x95F8FC]+4 (+0x1C), and the dialog manager is [0x95F900].
//
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// OptionsDlg_ReturnTrue_30E6A0 (0030E6A0): dialog button callback that returns true
void OptionsDlg_ReturnTrue_30E6A0(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 0030E6A0 mov al, 0x01
    return Ret(c);  // 0030E6A2 ret
}
}  // namespace
DECOMP_FUNC(0030E6A0) { decomp::OptionsDlg_ReturnTrue_30E6A0(ctx); }

// ---- a3 round 2 ----
// Agent 3, round 2: small functions of 0x1E0000 and above: the gameplay menu labels.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r2.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// GameplayMenu_UpdateLabelColors (0030E390): for each of the five option items of the menu ebx: the item's value (vtable +0x84) given to its label (+0x3C list, vtable +0x90)
void GameplayMenu_UpdateLabelColors(X86Context& c) {
    Push(c, c.ecx);  // 0030E390 push ecx
    Push(c, c.esi);  // 0030E391 push esi
    Push(c, c.edi);  // 0030E392 push edi
    c.esi = 0u;  // 0030E393 xor esi, esi
    c.edi = c.ebx + 0x3Cu;  // 0030E395 lea edi, [ebx+0x3C]
loc_0030E398:
    c.eax = R32(c.ebx + 0x4u);  // 0030E398 mov eax, [ebx+0x04]
    c.ecx = R32(c.esi + c.eax * 1);  // 0030E39B mov ecx, [esi+eax*1]
    c.edx = R32(c.ecx);  // 0030E39E mov edx, [ecx]
    c.eax = c.esp + 0x8u;  // 0030E3A0 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0030E3A4 push eax
    CallAt(c, R32(c.edx + 0x84u), 0x0030E3AB);  // 0030E3A5 call [edx+0x84]
    c.ecx = R32(c.edi);  // 0030E3AB mov ecx, [edi]
    c.eax = R32(c.eax);  // 0030E3AD mov eax, [eax]
    c.edx = R32(c.ecx);  // 0030E3AF mov edx, [ecx]
    Push(c, c.eax);  // 0030E3B1 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x0030E3B8);  // 0030E3B2 call [edx+0x90]
    c.esi = c.esi + 0x4u;  // 0030E3B8 add esi, 0x04
    c.edi = c.edi + 0x4u;  // 0030E3BB add edi, 0x04
    if (int32_t(c.esi) < int32_t(0x14u)) goto loc_0030E398;  // 0030E3C1 jl 0x0030E398
    c.edi = Pop(c);  // 0030E3C3 pop edi
    c.esi = Pop(c);  // 0030E3C4 pop esi
    c.ecx = Pop(c);  // 0030E3C5 pop ecx
    return Ret(c);  // 0030E3C6 ret
}
}  // namespace decomp

DECOMP_FUNC(0030E390) { decomp::GameplayMenu_UpdateLabelColors(ctx); }

// ---- a3 round 3 ----
// Agent 3, round 3: game functions of 0x1E0000 and above: the advanced options and controller menus.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r3.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// AdvancedOptionsMenu_UpdateLabelColors (0030E4C0): the colours of the advanced options menu's labels: the selected one highlighted, the others normal (vtable +0x84, +0x90)
void AdvancedOptionsMenu_UpdateLabelColors(X86Context& c) {
    Push(c, c.ecx);  // 0030E4C0 push ecx
    c.eax = R32(c.esi + 0x4u);  // 0030E4C1 mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 0030E4C4 mov ecx, [eax]
    c.edx = R32(c.ecx);  // 0030E4C6 mov edx, [ecx]
    c.eax = c.esp;  // 0030E4C8 lea eax, [esp]
    Push(c, c.eax);  // 0030E4CB push eax
    CallAt(c, R32(c.edx + 0x84u), 0x0030E4D2);  // 0030E4CC call [edx+0x84]
    c.ecx = R32(c.esi + 0x38u);  // 0030E4D2 mov ecx, [esi+0x38]
    c.eax = R32(c.eax);  // 0030E4D5 mov eax, [eax]
    c.edx = R32(c.ecx);  // 0030E4D7 mov edx, [ecx]
    Push(c, c.eax);  // 0030E4D9 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x0030E4E0);  // 0030E4DA call [edx+0x90]
    c.ecx = R32(c.esi + 0x4u);  // 0030E4E0 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 0030E4E3 mov ecx, [ecx+0x04]
    c.edx = R32(c.ecx);  // 0030E4E6 mov edx, [ecx]
    c.eax = c.esp;  // 0030E4E8 lea eax, [esp]
    Push(c, c.eax);  // 0030E4EB push eax
    CallAt(c, R32(c.edx + 0x84u), 0x0030E4F2);  // 0030E4EC call [edx+0x84]
    c.ecx = R32(c.esi + 0x3Cu);  // 0030E4F2 mov ecx, [esi+0x3C]
    c.eax = R32(c.eax);  // 0030E4F5 mov eax, [eax]
    c.edx = R32(c.ecx);  // 0030E4F7 mov edx, [ecx]
    Push(c, c.eax);  // 0030E4F9 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x0030E500);  // 0030E4FA call [edx+0x90]
    c.ecx = R32(c.esi + 0x4u);  // 0030E500 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x10u);  // 0030E503 mov ecx, [ecx+0x10]
    c.edx = R32(c.ecx);  // 0030E506 mov edx, [ecx]
    c.eax = c.esp;  // 0030E508 lea eax, [esp]
    Push(c, c.eax);  // 0030E50B push eax
    CallAt(c, R32(c.edx + 0x84u), 0x0030E512);  // 0030E50C call [edx+0x84]
    c.ecx = R32(c.esi + 0x40u);  // 0030E512 mov ecx, [esi+0x40]
    c.eax = R32(c.eax);  // 0030E515 mov eax, [eax]
    c.edx = R32(c.ecx);  // 0030E517 mov edx, [ecx]
    Push(c, c.eax);  // 0030E519 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x0030E520);  // 0030E51A call [edx+0x90]
    c.ecx = R32(c.esi + 0x4u);  // 0030E520 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x14u);  // 0030E523 mov ecx, [ecx+0x14]
    c.edx = R32(c.ecx);  // 0030E526 mov edx, [ecx]
    c.eax = c.esp;  // 0030E528 lea eax, [esp]
    Push(c, c.eax);  // 0030E52B push eax
    CallAt(c, R32(c.edx + 0x84u), 0x0030E532);  // 0030E52C call [edx+0x84]
    c.ecx = R32(c.esi + 0x44u);  // 0030E532 mov ecx, [esi+0x44]
    c.eax = R32(c.eax);  // 0030E535 mov eax, [eax]
    c.edx = R32(c.ecx);  // 0030E537 mov edx, [ecx]
    Push(c, c.eax);  // 0030E539 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x0030E540);  // 0030E53A call [edx+0x90]
    c.ecx = R32(c.esi + 0x4u);  // 0030E540 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x1Cu);  // 0030E543 mov ecx, [ecx+0x1C]
    c.edx = R32(c.ecx);  // 0030E546 mov edx, [ecx]
    c.eax = c.esp;  // 0030E548 lea eax, [esp]
    Push(c, c.eax);  // 0030E54B push eax
    CallAt(c, R32(c.edx + 0x84u), 0x0030E552);  // 0030E54C call [edx+0x84]
    c.ecx = R32(c.esi + 0x48u);  // 0030E552 mov ecx, [esi+0x48]
    c.eax = R32(c.eax);  // 0030E555 mov eax, [eax]
    c.edx = R32(c.ecx);  // 0030E557 mov edx, [ecx]
    Push(c, c.eax);  // 0030E559 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x0030E560);  // 0030E55A call [edx+0x90]
    c.ecx = R32(c.esi + 0x4u);  // 0030E560 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x20u);  // 0030E563 mov ecx, [ecx+0x20]
    c.edx = R32(c.ecx);  // 0030E566 mov edx, [ecx]
    c.eax = c.esp;  // 0030E568 lea eax, [esp]
    Push(c, c.eax);  // 0030E56B push eax
    CallAt(c, R32(c.edx + 0x84u), 0x0030E572);  // 0030E56C call [edx+0x84]
    c.ecx = R32(c.esi + 0x4Cu);  // 0030E572 mov ecx, [esi+0x4C]
    c.eax = R32(c.eax);  // 0030E575 mov eax, [eax]
    c.edx = R32(c.ecx);  // 0030E577 mov edx, [ecx]
    Push(c, c.eax);  // 0030E579 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x0030E580);  // 0030E57A call [edx+0x90]
    c.ecx = R32(c.esi + 0x4u);  // 0030E580 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x24u);  // 0030E583 mov ecx, [ecx+0x24]
    c.edx = R32(c.ecx);  // 0030E586 mov edx, [ecx]
    c.eax = c.esp;  // 0030E588 lea eax, [esp]
    Push(c, c.eax);  // 0030E58B push eax
    CallAt(c, R32(c.edx + 0x84u), 0x0030E592);  // 0030E58C call [edx+0x84]
    c.ecx = R32(c.esi + 0x50u);  // 0030E592 mov ecx, [esi+0x50]
    c.eax = R32(c.eax);  // 0030E595 mov eax, [eax]
    c.edx = R32(c.ecx);  // 0030E597 mov edx, [ecx]
    Push(c, c.eax);  // 0030E599 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x0030E5A0);  // 0030E59A call [edx+0x90]
    c.ecx = Pop(c);  // 0030E5A0 pop ecx
    return Ret(c);  // 0030E5A1 ret
}

// AdvancedOptionsMenu_ResetDefaults (00329330): resets the advanced options to their defaults and redraws their sliders
void AdvancedOptionsMenu_ResetDefaults(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00329330 push ebx
    c.ecx = 0x19u;  // 00329331 mov ecx, 0x19
    SetLow8(c.eax, 0x1u);  // 00329336 mov al, 0x01
    c.ebx = 0u;  // 00329338 xor ebx, ebx
    Push(c, c.ecx);  // 0032933A push ecx
    W8(c.esi + 0xBFu, uint8_t((c.eax & 0xFF)));  // 0032933B mov byte ptr [esi+0xBF], al
    W8(c.esi + 0xBCu, uint8_t((c.eax & 0xFF)));  // 00329341 mov byte ptr [esi+0xBC], al
    W8(c.esi + 0xBDu, uint8_t((c.eax & 0xFF)));  // 00329347 mov byte ptr [esi+0xBD], al
    c.eax = R32(c.esi + 0x8Cu);  // 0032934D mov eax, [esi+0x8C]
    Push(c, c.esi);  // 00329353 push esi
    W8(c.esi + 0xBEu, uint8_t((c.ebx & 0xFF)));  // 00329354 mov byte ptr [esi+0xBE], bl
    W32(c.esi + 0xA4u, c.ecx);  // 0032935A mov [esi+0xA4], ecx
    W32(c.esi + 0xA8u, c.ecx);  // 00329360 mov [esi+0xA8], ecx
    W32(c.esi + 0xACu, 0x32u);  // 00329366 mov dword ptr [esi+0xAC], 0x32
    W8(c.esi + 0xC0u, uint8_t((c.ebx & 0xFF)));  // 00329370 mov byte ptr [esi+0xC0], bl
    W8(c.esi + 0xC1u, uint8_t((c.ebx & 0xFF)));  // 00329376 mov byte ptr [esi+0xC1], bl
    W8(c.esi + 0xC2u, uint8_t((c.ebx & 0xFF)));  // 0032937C mov byte ptr [esi+0xC2], bl
    CallAt(c, 0x0031EE10, 0x00329387);  // 00329382 call 0x0031EE10
    c.eax = R32(c.esi + 0xA8u);  // 00329387 mov eax, [esi+0xA8]
    Push(c, c.eax);  // 0032938D push eax
    c.eax = R32(c.esi + 0x90u);  // 0032938E mov eax, [esi+0x90]
    Push(c, c.esi);  // 00329394 push esi
    CallAt(c, 0x0031EE10, 0x0032939A);  // 00329395 call 0x0031EE10
    c.ecx = R32(c.esi + 0xACu);  // 0032939A mov ecx, [esi+0xAC]
    c.eax = R32(c.esi + 0x94u);  // 003293A0 mov eax, [esi+0x94]
    Push(c, c.ecx);  // 003293A6 push ecx
    Push(c, c.esi);  // 003293A7 push esi
    CallAt(c, 0x0031EE10, 0x003293AD);  // 003293A8 call 0x0031EE10
    ua = uint32_t(R8(c.esi + 0xBEu)); ub = (c.ebx & 0xFF);
    c.eax = 0x82C550u;  // 003293B3 mov eax, 0x82C550
    if (ua == ub) {  // 003293B8 jnz 0x003293BF
        c.eax = 0x82C540u;  // 003293BA mov eax, 0x82C540
    }
    c.ecx = R32(c.esi + 0x38u);  // 003293BF mov ecx, [esi+0x38]
    c.edx = R32(c.ecx);  // 003293C2 mov edx, [ecx]
    Push(c, c.eax);  // 003293C4 push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x003293C8);  // 003293C5 call [edx+0x6C]
    ua = uint32_t(R8(c.esi + 0xBFu)); ub = (c.ebx & 0xFF);
    c.eax = 0x82C550u;  // 003293CE mov eax, 0x82C550
    if (ua == ub) {  // 003293D3 jnz 0x003293DA
        c.eax = 0x82C540u;  // 003293D5 mov eax, 0x82C540
    }
    c.ecx = R32(c.esi + 0x3Cu);  // 003293DA mov ecx, [esi+0x3C]
    c.edx = R32(c.ecx);  // 003293DD mov edx, [ecx]
    Push(c, c.eax);  // 003293DF push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x003293E3);  // 003293E0 call [edx+0x6C]
    ua = uint32_t(R8(c.esi + 0xBCu)); ub = (c.ebx & 0xFF);
    c.eax = 0x82C550u;  // 003293E9 mov eax, 0x82C550
    if (ua == ub) {  // 003293EE jnz 0x003293F5
        c.eax = 0x82C540u;  // 003293F0 mov eax, 0x82C540
    }
    c.ecx = R32(c.esi + 0x40u);  // 003293F5 mov ecx, [esi+0x40]
    c.edx = R32(c.ecx);  // 003293F8 mov edx, [ecx]
    Push(c, c.eax);  // 003293FA push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x003293FE);  // 003293FB call [edx+0x6C]
    ua = uint32_t(R8(c.esi + 0xBDu)); ub = (c.ebx & 0xFF);
    c.eax = 0x82C550u;  // 00329404 mov eax, 0x82C550
    if (ua == ub) {  // 00329409 jnz 0x00329410
        c.eax = 0x82C540u;  // 0032940B mov eax, 0x82C540
    }
    c.ecx = R32(c.esi + 0x44u);  // 00329410 mov ecx, [esi+0x44]
    c.edx = R32(c.ecx);  // 00329413 mov edx, [ecx]
    Push(c, c.eax);  // 00329415 push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x00329419);  // 00329416 call [edx+0x6C]
    if (R32(0x95F5DCu) == c.ebx) {  // 0032941F jnz 0x0032943C
        ua = uint32_t(R8(c.esi + 0xC0u)); ub = (c.ebx & 0xFF);
        c.eax = 0x82C550u;  // 00329427 mov eax, 0x82C550
        if (ua == ub) {  // 0032942C jnz 0x00329433
            c.eax = 0x82C540u;  // 0032942E mov eax, 0x82C540
        }
        c.ecx = R32(c.esi + 0x48u);  // 00329433 mov ecx, [esi+0x48]
        c.edx = R32(c.ecx);  // 00329436 mov edx, [ecx]
        Push(c, c.eax);  // 00329438 push eax
        CallAt(c, R32(c.edx + 0x6Cu), 0x0032943C);  // 00329439 call [edx+0x6C]
    }
    ua = uint32_t(R8(c.esi + 0xC1u)); ub = (c.ebx & 0xFF);
    c.eax = 0x82C550u;  // 00329442 mov eax, 0x82C550
    if (ua == ub) {  // 00329447 jnz 0x0032944E
        c.eax = 0x82C540u;  // 00329449 mov eax, 0x82C540
    }
    c.ecx = R32(c.esi + 0x4Cu);  // 0032944E mov ecx, [esi+0x4C]
    c.edx = R32(c.ecx);  // 00329451 mov edx, [ecx]
    Push(c, c.eax);  // 00329453 push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x00329457);  // 00329454 call [edx+0x6C]
    ua = uint32_t(R8(c.esi + 0xC2u)); ub = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 0032945D pop ebx
    c.eax = 0x82C550u;  // 0032945E mov eax, 0x82C550
    if (ua == ub) {  // 00329463 jnz 0x0032946A
        c.eax = 0x82C540u;  // 00329465 mov eax, 0x82C540
    }
    c.ecx = R32(c.esi + 0x50u);  // 0032946A mov ecx, [esi+0x50]
    c.edx = R32(c.ecx);  // 0032946D mov edx, [ecx]
    Push(c, c.eax);  // 0032946F push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x00329473);  // 00329470 call [edx+0x6C]
    return Ret(c);  // 00329473 ret
}

}  // namespace decomp

DECOMP_FUNC(0030E4C0) { decomp::AdvancedOptionsMenu_UpdateLabelColors(ctx); }
DECOMP_FUNC(00329330) { decomp::AdvancedOptionsMenu_ResetDefaults(ctx); }

// ---- a3 round 4 ----
// Agent 3, round 4: game functions of 0x1E0000 and above: option and controller sliders.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r4.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// ControllerConfigMenu_UpdateSliderB (0031E810): the controller menu's second slider: its bar quad's vertices and UVs from the value
void ControllerConfigMenu_UpdateSliderB(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0xBCu)));  // 0031E810 cvtsi2ss xmm0, [eax+0xBC]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x830670u);  // 0031E818 mulss xmm0, [0x00830670]
    c.xmm[1] = X86Xmm{};  // 0031E820 xorps xmm1, xmm1
    c.eax = R32(c.eax + 0x64u);  // 0031E823 mov eax, [eax+0x64]
    LoadSS(c, 2, R32(0x83EB20u));  // 0031E826 movss xmm2, dword ptr [0x0083EB20]
    c.esp = c.esp - 0x24u;  // 0031E82E sub esp, 0x24
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0031E834 jbe 0x0031E83B
        c.xmm[0] = c.xmm[1];  // 0031E836 movaps xmm0, xmm1
        goto loc_0031E843;  // 0031E839 jmp 0x0031E843
    }
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_0031E843;  // 0031E83E jbe 0x0031E843
    c.xmm[0] = c.xmm[2];  // 0031E840 movaps xmm0, xmm2
loc_0031E843:
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    LoadSS(c, 1, R32(c.eax + 0x34u));  // 0031E846 movss xmm1, dword ptr [eax+0x34]
    c.eax = R32(c.eax + 0x20u);  // 0031E84B mov eax, [eax+0x20]
    Push(c, c.ebx);  // 0031E84E push ebx
    Push(c, c.ebp);  // 0031E84F push ebp
    Push(c, c.esi);  // 0031E850 push esi
    Push(c, c.edi);  // 0031E851 push edi
    c.edi = R32(c.eax);  // 0031E852 mov edi, [eax]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0031E854 movss [esp+0x10], xmm0
    if (fa > fb) {  // 0031E85A jbe 0x0031E86E
        LoadSS(c, 2, R32(0x83EBA8u));  // 0031E85C movss xmm2, dword ptr [0x0083EBA8]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0031E864 subss xmm2, xmm0
        W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0031E868 movss [esp+0x10], xmm2
    }
    LoadSS(c, 0, R32(c.edi + 0x24u));  // 0031E86E movss xmm0, dword ptr [edi+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi);  // 0031E873 subss xmm0, [edi]
    LoadSS(c, 3, R32(c.edi + 0x40u));  // 0031E877 movss xmm3, dword ptr [edi+0x40]
    LoadSS(c, 2, R32(c.edi + 0x48u));  // 0031E87C movss xmm2, dword ptr [edi+0x48]
    LoadSS(c, 4, R32(c.edi + 0x44u));  // 0031E881 movss xmm4, dword ptr [edi+0x44]
    LoadSS(c, 5, R32(c.edi + 0x80u));  // 0031E886 movss xmm5, dword ptr [edi+0x80]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0031E88E mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x10u);  // 0031E892 mulss xmm0, [esp+0x10]
    LoadSS(c, 1, R32(c.edi + 0x5Cu));  // 0031E898 movss xmm1, dword ptr [edi+0x5C]
    fa = c.xmm[2].f[0]; fb = c.xmm[1].f[0];
    c.ebp = c.edi + 0x40u;  // 0031E8A0 lea ebp, [edi+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0031E8A3 addss xmm0, xmm3
    W32(c.esp + 0x24u, c.xmm[3].u[0]);  // 0031E8A7 movss [esp+0x24], xmm3
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0031E8AD movss [esp+0x30], xmm0
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 0031E8B3 movss [esp+0x14], xmm4
    W32(c.esp + 0x20u, c.xmm[5].u[0]);  // 0031E8B9 movss [esp+0x20], xmm5
    if (!(fa >= fb)) goto loc_0031E8EE;  // 0031E8BF jb 0x0031E8EE
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0031E8C1 subss xmm2, xmm1
    LoadSS(c, 1, R32(0x83EB4Cu));  // 0031E8C5 movss xmm1, dword ptr [0x0083EB4C]
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_0031E8FF;  // 0031E8D0 jbe 0x0031E8FF
loc_0031E8D2:
    SetLow8(c.ebx, 0x1u);  // 0031E8D2 mov bl, 0x01
    W32(c.esp + 0x28u, c.xmm[3].u[0]);  // 0031E8D4 movss [esp+0x28], xmm3
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0031E8DA movss [esp+0x2C], xmm0
    W32(c.esp + 0x1Cu, c.xmm[4].u[0]);  // 0031E8E0 movss [esp+0x1C], xmm4
    W32(c.esp + 0x18u, c.xmm[5].u[0]);  // 0031E8E6 movss [esp+0x18], xmm5
    goto loc_0031E919;  // 0031E8EC jmp 0x0031E919
loc_0031E8EE:
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0031E8EE subss xmm1, xmm2
    LoadSS(c, 2, R32(0x83EB4Cu));  // 0031E8F2 movss xmm2, dword ptr [0x0083EB4C]
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) goto loc_0031E8D2;  // 0031E8FD jnbe 0x0031E8D2
loc_0031E8FF:
    SetLow8(c.ebx, 0u);  // 0031E8FF xor bl, bl
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0031E901 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[3].u[0]);  // 0031E907 movss [esp+0x2C], xmm3
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 0031E90D movss [esp+0x1C], xmm5
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 0031E913 movss [esp+0x18], xmm4
loc_0031E919:
    c.esi = 0u;  // 0031E919 xor esi, esi
    goto loc_0031E920;  // 0031E91B jmp 0x0031E920
loc_0031E920:
    c.ecx = R32(c.esp + c.esi * 4 + 0x14u);  // 0031E920 mov ecx, [esp+esi*4+0x14]
    c.edx = R32(c.esp + c.esi * 4 + 0x24u);  // 0031E924 mov edx, [esp+esi*4+0x24]
    Push(c, c.ecx);  // 0031E928 push ecx
    Push(c, c.edx);  // 0031E929 push edx
    Push(c, c.esi);  // 0031E92A push esi
    Push(c, c.ebp);  // 0031E92B push ebp
    CallAt(c, 0x0005DF30, 0x0031E931);  // 0031E92C call 0x0005DF30
    c.esp = c.esp + 0x10u;  // 0031E931 add esp, 0x10
    c.esi = c.esi + 1u;  // 0031E934 inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_0031E920;  // 0031E938 jl 0x0031E920
    ua = (c.ebx & 0xFF);
    LoadSS(c, 1, R32(c.edi + 0x48u));  // 0031E93C movss xmm1, dword ptr [edi+0x48]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0031E941 movss xmm0, dword ptr [esp+0x10]
    LoadSS(c, 2, R32(c.edi + 0x4Cu));  // 0031E947 movss xmm2, dword ptr [edi+0x4C]
    LoadSS(c, 3, R32(c.edi + 0x88u));  // 0031E94C movss xmm3, dword ptr [edi+0x88]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0031E954 addss xmm0, xmm1
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0031E958 movss [esp+0x14], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0031E95E movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 0031E964 movss [esp+0x24], xmm2
    W32(c.esp + 0x30u, c.xmm[3].u[0]);  // 0031E96A movss [esp+0x30], xmm3
    if (ua != 0) {  // 0031E970 jz 0x0031E98C
        W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0031E972 movss [esp+0x18], xmm1
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0031E978 movss [esp+0x1C], xmm0
        W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0031E97E movss [esp+0x2C], xmm2
        W32(c.esp + 0x28u, c.xmm[3].u[0]);  // 0031E984 movss [esp+0x28], xmm3
        goto loc_0031E9A4;  // 0031E98A jmp 0x0031E9A4
    }
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0031E98C movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0031E992 movss [esp+0x1C], xmm1
    W32(c.esp + 0x2Cu, c.xmm[3].u[0]);  // 0031E998 movss [esp+0x2C], xmm3
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 0031E99E movss [esp+0x28], xmm2
loc_0031E9A4:
    c.esi = 0u;  // 0031E9A4 xor esi, esi
loc_0031E9A6:
    c.eax = R32(c.esp + c.esi * 4 + 0x24u);  // 0031E9A6 mov eax, [esp+esi*4+0x24]
    c.ecx = R32(c.esp + c.esi * 4 + 0x14u);  // 0031E9AA mov ecx, [esp+esi*4+0x14]
    Push(c, c.eax);  // 0031E9AE push eax
    Push(c, c.ecx);  // 0031E9AF push ecx
    Push(c, c.esi);  // 0031E9B0 push esi
    Push(c, c.ebp);  // 0031E9B1 push ebp
    CallAt(c, 0x0005DF60, 0x0031E9B7);  // 0031E9B2 call 0x0005DF60
    c.esp = c.esp + 0x10u;  // 0031E9B7 add esp, 0x10
    c.esi = c.esi + 1u;  // 0031E9BA inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_0031E9A6;  // 0031E9BE jl 0x0031E9A6
    c.edi = Pop(c);  // 0031E9C0 pop edi
    c.esi = Pop(c);  // 0031E9C1 pop esi
    c.ebp = Pop(c);  // 0031E9C2 pop ebp
    c.ebx = Pop(c);  // 0031E9C3 pop ebx
    c.esp = c.esp + 0x24u;  // 0031E9C4 add esp, 0x24
    return Ret(c);  // 0031E9C7 ret
}

// ControllerConfigMenu_UpdateSliderA (0031E9D0): the controller menu's first slider: its bar quad's vertices and UVs from the value
void ControllerConfigMenu_UpdateSliderA(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0xB8u)));  // 0031E9D0 cvtsi2ss xmm0, [eax+0xB8]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x830670u);  // 0031E9D8 mulss xmm0, [0x00830670]
    c.xmm[1] = X86Xmm{};  // 0031E9E0 xorps xmm1, xmm1
    c.eax = R32(c.eax + 0x60u);  // 0031E9E3 mov eax, [eax+0x60]
    LoadSS(c, 2, R32(0x83EB20u));  // 0031E9E6 movss xmm2, dword ptr [0x0083EB20]
    c.esp = c.esp - 0x24u;  // 0031E9EE sub esp, 0x24
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0031E9F4 jbe 0x0031E9FB
        c.xmm[0] = c.xmm[1];  // 0031E9F6 movaps xmm0, xmm1
        goto loc_0031EA03;  // 0031E9F9 jmp 0x0031EA03
    }
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_0031EA03;  // 0031E9FE jbe 0x0031EA03
    c.xmm[0] = c.xmm[2];  // 0031EA00 movaps xmm0, xmm2
loc_0031EA03:
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    LoadSS(c, 1, R32(c.eax + 0x34u));  // 0031EA06 movss xmm1, dword ptr [eax+0x34]
    c.eax = R32(c.eax + 0x20u);  // 0031EA0B mov eax, [eax+0x20]
    Push(c, c.ebx);  // 0031EA0E push ebx
    Push(c, c.ebp);  // 0031EA0F push ebp
    Push(c, c.esi);  // 0031EA10 push esi
    Push(c, c.edi);  // 0031EA11 push edi
    c.edi = R32(c.eax);  // 0031EA12 mov edi, [eax]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0031EA14 movss [esp+0x10], xmm0
    if (fa > fb) {  // 0031EA1A jbe 0x0031EA2E
        LoadSS(c, 2, R32(0x83EBA8u));  // 0031EA1C movss xmm2, dword ptr [0x0083EBA8]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0031EA24 subss xmm2, xmm0
        W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0031EA28 movss [esp+0x10], xmm2
    }
    LoadSS(c, 0, R32(c.edi + 0x24u));  // 0031EA2E movss xmm0, dword ptr [edi+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi);  // 0031EA33 subss xmm0, [edi]
    LoadSS(c, 3, R32(c.edi + 0x40u));  // 0031EA37 movss xmm3, dword ptr [edi+0x40]
    LoadSS(c, 2, R32(c.edi + 0x48u));  // 0031EA3C movss xmm2, dword ptr [edi+0x48]
    LoadSS(c, 4, R32(c.edi + 0x44u));  // 0031EA41 movss xmm4, dword ptr [edi+0x44]
    LoadSS(c, 5, R32(c.edi + 0x80u));  // 0031EA46 movss xmm5, dword ptr [edi+0x80]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0031EA4E mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x10u);  // 0031EA52 mulss xmm0, [esp+0x10]
    LoadSS(c, 1, R32(c.edi + 0x5Cu));  // 0031EA58 movss xmm1, dword ptr [edi+0x5C]
    fa = c.xmm[2].f[0]; fb = c.xmm[1].f[0];
    c.ebp = c.edi + 0x40u;  // 0031EA60 lea ebp, [edi+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0031EA63 addss xmm0, xmm3
    W32(c.esp + 0x24u, c.xmm[3].u[0]);  // 0031EA67 movss [esp+0x24], xmm3
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0031EA6D movss [esp+0x30], xmm0
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 0031EA73 movss [esp+0x14], xmm4
    W32(c.esp + 0x20u, c.xmm[5].u[0]);  // 0031EA79 movss [esp+0x20], xmm5
    if (!(fa >= fb)) goto loc_0031EAAE;  // 0031EA7F jb 0x0031EAAE
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0031EA81 subss xmm2, xmm1
    LoadSS(c, 1, R32(0x83EB4Cu));  // 0031EA85 movss xmm1, dword ptr [0x0083EB4C]
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_0031EABF;  // 0031EA90 jbe 0x0031EABF
loc_0031EA92:
    SetLow8(c.ebx, 0x1u);  // 0031EA92 mov bl, 0x01
    W32(c.esp + 0x28u, c.xmm[3].u[0]);  // 0031EA94 movss [esp+0x28], xmm3
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0031EA9A movss [esp+0x2C], xmm0
    W32(c.esp + 0x1Cu, c.xmm[4].u[0]);  // 0031EAA0 movss [esp+0x1C], xmm4
    W32(c.esp + 0x18u, c.xmm[5].u[0]);  // 0031EAA6 movss [esp+0x18], xmm5
    goto loc_0031EAD9;  // 0031EAAC jmp 0x0031EAD9
loc_0031EAAE:
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0031EAAE subss xmm1, xmm2
    LoadSS(c, 2, R32(0x83EB4Cu));  // 0031EAB2 movss xmm2, dword ptr [0x0083EB4C]
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) goto loc_0031EA92;  // 0031EABD jnbe 0x0031EA92
loc_0031EABF:
    SetLow8(c.ebx, 0u);  // 0031EABF xor bl, bl
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0031EAC1 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[3].u[0]);  // 0031EAC7 movss [esp+0x2C], xmm3
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 0031EACD movss [esp+0x1C], xmm5
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 0031EAD3 movss [esp+0x18], xmm4
loc_0031EAD9:
    c.esi = 0u;  // 0031EAD9 xor esi, esi
    goto loc_0031EAE0;  // 0031EADB jmp 0x0031EAE0
loc_0031EAE0:
    c.ecx = R32(c.esp + c.esi * 4 + 0x14u);  // 0031EAE0 mov ecx, [esp+esi*4+0x14]
    c.edx = R32(c.esp + c.esi * 4 + 0x24u);  // 0031EAE4 mov edx, [esp+esi*4+0x24]
    Push(c, c.ecx);  // 0031EAE8 push ecx
    Push(c, c.edx);  // 0031EAE9 push edx
    Push(c, c.esi);  // 0031EAEA push esi
    Push(c, c.ebp);  // 0031EAEB push ebp
    CallAt(c, 0x0005DF30, 0x0031EAF1);  // 0031EAEC call 0x0005DF30
    c.esp = c.esp + 0x10u;  // 0031EAF1 add esp, 0x10
    c.esi = c.esi + 1u;  // 0031EAF4 inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_0031EAE0;  // 0031EAF8 jl 0x0031EAE0
    ua = (c.ebx & 0xFF);
    LoadSS(c, 1, R32(c.edi + 0x48u));  // 0031EAFC movss xmm1, dword ptr [edi+0x48]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0031EB01 movss xmm0, dword ptr [esp+0x10]
    LoadSS(c, 2, R32(c.edi + 0x4Cu));  // 0031EB07 movss xmm2, dword ptr [edi+0x4C]
    LoadSS(c, 3, R32(c.edi + 0x88u));  // 0031EB0C movss xmm3, dword ptr [edi+0x88]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0031EB14 addss xmm0, xmm1
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0031EB18 movss [esp+0x14], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0031EB1E movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 0031EB24 movss [esp+0x24], xmm2
    W32(c.esp + 0x30u, c.xmm[3].u[0]);  // 0031EB2A movss [esp+0x30], xmm3
    if (ua != 0) {  // 0031EB30 jz 0x0031EB4C
        W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0031EB32 movss [esp+0x18], xmm1
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0031EB38 movss [esp+0x1C], xmm0
        W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0031EB3E movss [esp+0x2C], xmm2
        W32(c.esp + 0x28u, c.xmm[3].u[0]);  // 0031EB44 movss [esp+0x28], xmm3
        goto loc_0031EB64;  // 0031EB4A jmp 0x0031EB64
    }
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0031EB4C movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0031EB52 movss [esp+0x1C], xmm1
    W32(c.esp + 0x2Cu, c.xmm[3].u[0]);  // 0031EB58 movss [esp+0x2C], xmm3
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 0031EB5E movss [esp+0x28], xmm2
loc_0031EB64:
    c.esi = 0u;  // 0031EB64 xor esi, esi
loc_0031EB66:
    c.eax = R32(c.esp + c.esi * 4 + 0x24u);  // 0031EB66 mov eax, [esp+esi*4+0x24]
    c.ecx = R32(c.esp + c.esi * 4 + 0x14u);  // 0031EB6A mov ecx, [esp+esi*4+0x14]
    Push(c, c.eax);  // 0031EB6E push eax
    Push(c, c.ecx);  // 0031EB6F push ecx
    Push(c, c.esi);  // 0031EB70 push esi
    Push(c, c.ebp);  // 0031EB71 push ebp
    CallAt(c, 0x0005DF60, 0x0031EB77);  // 0031EB72 call 0x0005DF60
    c.esp = c.esp + 0x10u;  // 0031EB77 add esp, 0x10
    c.esi = c.esi + 1u;  // 0031EB7A inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_0031EB66;  // 0031EB7E jl 0x0031EB66
    c.edi = Pop(c);  // 0031EB80 pop edi
    c.esi = Pop(c);  // 0031EB81 pop esi
    c.ebp = Pop(c);  // 0031EB82 pop ebp
    c.ebx = Pop(c);  // 0031EB83 pop ebx
    c.esp = c.esp + 0x24u;  // 0031EB84 add esp, 0x24
    return Ret(c);  // 0031EB87 ret
}

// AdvancedOptionsMenu_SetSliderBar (0031EE10): an advanced options slider: its bar quad from the value and the volume it sets
void AdvancedOptionsMenu_SetSliderBar(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x24u;  // 0031EE10 sub esp, 0x24
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x2Cu)));  // 0031EE13 cvtsi2ss xmm0, [esp+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x830670u);  // 0031EE19 mulss xmm0, [0x00830670]
    c.xmm[1] = X86Xmm{};  // 0031EE21 xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 2, R32(0x83EB20u));  // 0031EE27 movss xmm2, dword ptr [0x0083EB20]
    W32(c.esp, c.xmm[0].u[0]);  // 0031EE2F movss [esp], xmm0
    if (fa > fb) {  // 0031EE34 jbe 0x0031EE3B
        c.xmm[0] = c.xmm[1];  // 0031EE36 movaps xmm0, xmm1
        goto loc_0031EE43;  // 0031EE39 jmp 0x0031EE43
    }
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_0031EE43;  // 0031EE3E jbe 0x0031EE43
    c.xmm[0] = c.xmm[2];  // 0031EE40 movaps xmm0, xmm2
loc_0031EE43:
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    LoadSS(c, 1, R32(c.eax + 0x34u));  // 0031EE46 movss xmm1, dword ptr [eax+0x34]
    c.eax = R32(c.eax + 0x20u);  // 0031EE4B mov eax, [eax+0x20]
    Push(c, c.ebx);  // 0031EE4E push ebx
    Push(c, c.ebp);  // 0031EE4F push ebp
    Push(c, c.esi);  // 0031EE50 push esi
    Push(c, c.edi);  // 0031EE51 push edi
    c.edi = R32(c.eax);  // 0031EE52 mov edi, [eax]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0031EE54 movss [esp+0x3C], xmm0
    if (fa > fb) {  // 0031EE5A jbe 0x0031EE6E
        LoadSS(c, 2, R32(0x83EBA8u));  // 0031EE5C movss xmm2, dword ptr [0x0083EBA8]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0031EE64 subss xmm2, xmm0
        W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 0031EE68 movss [esp+0x3C], xmm2
    }
    LoadSS(c, 0, R32(c.edi + 0x24u));  // 0031EE6E movss xmm0, dword ptr [edi+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi);  // 0031EE73 subss xmm0, [edi]
    LoadSS(c, 3, R32(c.edi + 0x40u));  // 0031EE77 movss xmm3, dword ptr [edi+0x40]
    LoadSS(c, 2, R32(c.edi + 0x48u));  // 0031EE7C movss xmm2, dword ptr [edi+0x48]
    LoadSS(c, 4, R32(c.edi + 0x44u));  // 0031EE81 movss xmm4, dword ptr [edi+0x44]
    LoadSS(c, 5, R32(c.edi + 0x80u));  // 0031EE86 movss xmm5, dword ptr [edi+0x80]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0031EE8E mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x3Cu);  // 0031EE92 mulss xmm0, [esp+0x3C]
    LoadSS(c, 1, R32(c.edi + 0x5Cu));  // 0031EE98 movss xmm1, dword ptr [edi+0x5C]
    fa = c.xmm[2].f[0]; fb = c.xmm[1].f[0];
    c.ebp = c.edi + 0x40u;  // 0031EEA0 lea ebp, [edi+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0031EEA3 addss xmm0, xmm3
    W32(c.esp + 0x24u, c.xmm[3].u[0]);  // 0031EEA7 movss [esp+0x24], xmm3
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0031EEAD movss [esp+0x30], xmm0
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 0031EEB3 movss [esp+0x14], xmm4
    W32(c.esp + 0x20u, c.xmm[5].u[0]);  // 0031EEB9 movss [esp+0x20], xmm5
    if (!(fa >= fb)) goto loc_0031EEEE;  // 0031EEBF jb 0x0031EEEE
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0031EEC1 subss xmm2, xmm1
    LoadSS(c, 1, R32(0x83EB4Cu));  // 0031EEC5 movss xmm1, dword ptr [0x0083EB4C]
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_0031EEFF;  // 0031EED0 jbe 0x0031EEFF
loc_0031EED2:
    SetLow8(c.ebx, 0x1u);  // 0031EED2 mov bl, 0x01
    W32(c.esp + 0x28u, c.xmm[3].u[0]);  // 0031EED4 movss [esp+0x28], xmm3
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0031EEDA movss [esp+0x2C], xmm0
    W32(c.esp + 0x1Cu, c.xmm[4].u[0]);  // 0031EEE0 movss [esp+0x1C], xmm4
    W32(c.esp + 0x18u, c.xmm[5].u[0]);  // 0031EEE6 movss [esp+0x18], xmm5
    goto loc_0031EF19;  // 0031EEEC jmp 0x0031EF19
loc_0031EEEE:
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0031EEEE subss xmm1, xmm2
    LoadSS(c, 2, R32(0x83EB4Cu));  // 0031EEF2 movss xmm2, dword ptr [0x0083EB4C]
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) goto loc_0031EED2;  // 0031EEFD jnbe 0x0031EED2
loc_0031EEFF:
    SetLow8(c.ebx, 0u);  // 0031EEFF xor bl, bl
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0031EF01 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[3].u[0]);  // 0031EF07 movss [esp+0x2C], xmm3
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 0031EF0D movss [esp+0x1C], xmm5
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 0031EF13 movss [esp+0x18], xmm4
loc_0031EF19:
    c.esi = 0u;  // 0031EF19 xor esi, esi
    goto loc_0031EF20;  // 0031EF1B jmp 0x0031EF20
loc_0031EF20:
    c.ecx = R32(c.esp + c.esi * 4 + 0x14u);  // 0031EF20 mov ecx, [esp+esi*4+0x14]
    c.edx = R32(c.esp + c.esi * 4 + 0x24u);  // 0031EF24 mov edx, [esp+esi*4+0x24]
    Push(c, c.ecx);  // 0031EF28 push ecx
    Push(c, c.edx);  // 0031EF29 push edx
    Push(c, c.esi);  // 0031EF2A push esi
    Push(c, c.ebp);  // 0031EF2B push ebp
    CallAt(c, 0x0005DF30, 0x0031EF31);  // 0031EF2C call 0x0005DF30
    c.esp = c.esp + 0x10u;  // 0031EF31 add esp, 0x10
    c.esi = c.esi + 1u;  // 0031EF34 inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_0031EF20;  // 0031EF38 jl 0x0031EF20
    ua = (c.ebx & 0xFF);
    LoadSS(c, 1, R32(c.edi + 0x48u));  // 0031EF3C movss xmm1, dword ptr [edi+0x48]
    LoadSS(c, 2, R32(c.edi + 0x4Cu));  // 0031EF41 movss xmm2, dword ptr [edi+0x4C]
    LoadSS(c, 3, R32(c.edi + 0x88u));  // 0031EF46 movss xmm3, dword ptr [edi+0x88]
    c.xmm[0] = c.xmm[1];  // 0031EF4E movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x3Cu);  // 0031EF51 addss xmm0, [esp+0x3C]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0031EF57 movss [esp+0x14], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0031EF5D movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 0031EF63 movss [esp+0x24], xmm2
    W32(c.esp + 0x30u, c.xmm[3].u[0]);  // 0031EF69 movss [esp+0x30], xmm3
    if (ua != 0) {  // 0031EF6F jz 0x0031EF8B
        W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0031EF71 movss [esp+0x18], xmm1
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0031EF77 movss [esp+0x1C], xmm0
        W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0031EF7D movss [esp+0x2C], xmm2
        W32(c.esp + 0x28u, c.xmm[3].u[0]);  // 0031EF83 movss [esp+0x28], xmm3
        goto loc_0031EFA3;  // 0031EF89 jmp 0x0031EFA3
    }
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0031EF8B movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0031EF91 movss [esp+0x1C], xmm1
    W32(c.esp + 0x2Cu, c.xmm[3].u[0]);  // 0031EF97 movss [esp+0x2C], xmm3
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 0031EF9D movss [esp+0x28], xmm2
loc_0031EFA3:
    c.esi = 0u;  // 0031EFA3 xor esi, esi
loc_0031EFA5:
    c.eax = R32(c.esp + c.esi * 4 + 0x24u);  // 0031EFA5 mov eax, [esp+esi*4+0x24]
    c.ecx = R32(c.esp + c.esi * 4 + 0x14u);  // 0031EFA9 mov ecx, [esp+esi*4+0x14]
    Push(c, c.eax);  // 0031EFAD push eax
    Push(c, c.ecx);  // 0031EFAE push ecx
    Push(c, c.esi);  // 0031EFAF push esi
    Push(c, c.ebp);  // 0031EFB0 push ebp
    CallAt(c, 0x0005DF60, 0x0031EFB6);  // 0031EFB1 call 0x0005DF60
    c.esp = c.esp + 0x10u;  // 0031EFB6 add esp, 0x10
    c.esi = c.esi + 1u;  // 0031EFB9 inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_0031EFA5;  // 0031EFBD jl 0x0031EFA5
    c.edx = R32(c.esp + 0x38u);  // 0031EFBF mov edx, [esp+0x38]
    ua = uint32_t(R16(c.edx + 0x22u)); ub = 0x6u;
    c.edi = Pop(c);  // 0031EFC8 pop edi
    c.esi = Pop(c);  // 0031EFC9 pop esi
    c.ebp = Pop(c);  // 0031EFCA pop ebp
    c.ebx = Pop(c);  // 0031EFCB pop ebx
    if (ua == ub) {  // 0031EFCC jnz 0x0031F040
        c.eax = R32(0x95F4CCu);  // 0031EFCE mov eax, [0x0095F4CC]
        LoadSS(c, 0, R32(c.esp));  // 0031EFD3 movss xmm0, dword ptr [esp]
        CallAt(c, 0x002BD140, 0x0031EFDD);  // 0031EFD8 call 0x002BD140
        LoadSS(c, 0, R32(c.esp));  // 0031EFDD movss xmm0, dword ptr [esp]
        c.eax = R32(0x95F4C4u);  // 0031EFE2 mov eax, [0x0095F4C4]
        c.xmm[1] = X86Xmm{};  // 0031EFE7 xorps xmm1, xmm1
        fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
        W32(c.eax + 0x6018u, c.xmm[0].u[0]);  // 0031EFED movss [eax+0x6018], xmm0
        if (fa >= fb) {  // 0031EFF5 jb 0x0031EFFF
            W32(c.eax + 0x6018u, c.xmm[1].u[0]);  // 0031EFF7 movss [eax+0x6018], xmm1
        }
        LoadSS(c, 0, R32(c.eax + 0x6018u));  // 0031EFFF movss xmm0, dword ptr [eax+0x6018]
        LoadSS(c, 1, R32(0x83EB20u));  // 0031F007 movss xmm1, dword ptr [0x0083EB20]
        if (c.xmm[0].f[0] >= c.xmm[1].f[0]) {  // 0031F012 jb 0x0031F01C
            W32(c.eax + 0x6018u, c.xmm[1].u[0]);  // 0031F014 movss [eax+0x6018], xmm1
        }
        c.xmm[0] = c.xmm[1];  // 0031F01C movaps xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x6018u);  // 0031F01F subss xmm0, [eax+0x6018]
        c.xmm[2] = c.xmm[0];  // 0031F027 movaps xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0031F02A mulss xmm2, xmm0
        Push(c, c.ecx);  // 0031F02E push ecx
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0031F02F subss xmm1, xmm2
        W32(c.esp, c.xmm[1].u[0]);  // 0031F033 movss [esp], xmm1
        CallAt(c, 0x000C6490, 0x0031F03D);  // 0031F038 call 0x000C6490
        c.esp = c.esp + 0x4u;  // 0031F03D add esp, 0x04
    }
    c.esp = c.esp + 0x24u;  // 0031F040 add esp, 0x24
    return Ret(c, 0x8);  // 0031F043 ret 0x08
}

}  // namespace decomp

DECOMP_FUNC(0031E810) { decomp::ControllerConfigMenu_UpdateSliderB(ctx); }
DECOMP_FUNC(0031E9D0) { decomp::ControllerConfigMenu_UpdateSliderA(ctx); }
DECOMP_FUNC(0031EE10) { decomp::AdvancedOptionsMenu_SetSliderBar(ctx); }

// ---- a3 round 5 ----
// Agent 3, round 5: game functions of 0x1E0000 and above: command display names.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r5.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// FE_CommandDisplayName (0030E0F0): looks up a command's display name
void FE_CommandDisplayName(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.edi; ub = 0xFFFFFFFFu;
    Push(c, c.esi);  // 0030E0F3 push esi
    if (ua != ub) goto loc_0030E114;  // 0030E0F4 jnz 0x0030E114
    c.esi = 0x82DFEBu;  // 0030E0F6 mov esi, 0x82DFEB
loc_0030E0FB:
    Push(c, 0x82D6ACu);  // 0030E0FB push 0x82D6AC
    Push(c, c.esi);  // 0030E100 push esi
    CallAt(c, 0x001F1443, 0x0030E106);  // 0030E101 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0030E106 add esp, 0x08
    if (c.eax != 0) goto loc_0030E126;  // 0030E10B jnz 0x0030E126
    c.eax = 0x82BF9Cu;  // 0030E10D mov eax, 0x82BF9C
    c.esi = Pop(c);  // 0030E112 pop esi
    return Ret(c);  // 0030E113 ret
loc_0030E114:
    c.esi = R32(c.edi * 8 + 0x93425Cu);  // 0030E114 mov esi, [edi*8+0x93425C]
    if (c.esi != 0) goto loc_0030E0FB;  // 0030E11D jnz 0x0030E0FB
    c.eax = 0x82DFEBu;  // 0030E11F mov eax, 0x82DFEB
    c.esi = Pop(c);  // 0030E124 pop esi
    return Ret(c);  // 0030E125 ret
loc_0030E126:
    Push(c, 0x82DFA8u);  // 0030E126 push 0x82DFA8
    Push(c, c.esi);  // 0030E12B push esi
    CallAt(c, 0x001F1443, 0x0030E131);  // 0030E12C call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0030E131 add esp, 0x08
    if (c.eax == 0) {  // 0030E136 jnz 0x0030E13F
        c.eax = 0x82BF88u;  // 0030E138 mov eax, 0x82BF88
        c.esi = Pop(c);  // 0030E13D pop esi
        return Ret(c);  // 0030E13E ret
    }
    Push(c, 0x82D694u);  // 0030E13F push 0x82D694
    Push(c, c.esi);  // 0030E144 push esi
    CallAt(c, 0x001F1443, 0x0030E14A);  // 0030E145 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0030E14A add esp, 0x08
    if (c.eax == 0) {  // 0030E14F jnz 0x0030E158
        c.eax = 0x82BF74u;  // 0030E151 mov eax, 0x82BF74
        c.esi = Pop(c);  // 0030E156 pop esi
        return Ret(c);  // 0030E157 ret
    }
    Push(c, 0x82D678u);  // 0030E158 push 0x82D678
    Push(c, c.esi);  // 0030E15D push esi
    CallAt(c, 0x001F1443, 0x0030E163);  // 0030E15E call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0030E163 add esp, 0x08
    if (c.eax == 0) {  // 0030E168 jnz 0x0030E171
        c.eax = 0x82BF60u;  // 0030E16A mov eax, 0x82BF60
        c.esi = Pop(c);  // 0030E16F pop esi
        return Ret(c);  // 0030E170 ret
    }
    Push(c, 0x82DFB0u);  // 0030E171 push 0x82DFB0
    Push(c, c.esi);  // 0030E176 push esi
    CallAt(c, 0x001F1443, 0x0030E17C);  // 0030E177 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0030E17C add esp, 0x08
    if (c.eax == 0) {  // 0030E181 jnz 0x0030E18A
        c.eax = 0x82BF48u;  // 0030E183 mov eax, 0x82BF48
        c.esi = Pop(c);  // 0030E188 pop esi
        return Ret(c);  // 0030E189 ret
    }
    Push(c, 0x82D654u);  // 0030E18A push 0x82D654
    Push(c, c.esi);  // 0030E18F push esi
    CallAt(c, 0x001F1443, 0x0030E195);  // 0030E190 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0030E195 add esp, 0x08
    if (c.eax == 0) {  // 0030E19A jnz 0x0030E1A3
        c.eax = 0x82BF34u;  // 0030E19C mov eax, 0x82BF34
        c.esi = Pop(c);  // 0030E1A1 pop esi
        return Ret(c);  // 0030E1A2 ret
    }
    Push(c, 0x82DFC0u);  // 0030E1A3 push 0x82DFC0
    Push(c, c.esi);  // 0030E1A8 push esi
    CallAt(c, 0x001F1443, 0x0030E1AE);  // 0030E1A9 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0030E1AE add esp, 0x08
    if (c.eax == 0) {  // 0030E1B3 jnz 0x0030E1BC
        c.eax = 0x82BF20u;  // 0030E1B5 mov eax, 0x82BF20
        c.esi = Pop(c);  // 0030E1BA pop esi
        return Ret(c);  // 0030E1BB ret
    }
    Push(c, 0x82D5F4u);  // 0030E1BC push 0x82D5F4
    Push(c, c.esi);  // 0030E1C1 push esi
    CallAt(c, 0x001F1443, 0x0030E1C7);  // 0030E1C2 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0030E1C7 add esp, 0x08
    if (c.eax == 0) {  // 0030E1CC jnz 0x0030E1D5
        c.eax = 0x82BF0Cu;  // 0030E1CE mov eax, 0x82BF0C
        c.esi = Pop(c);  // 0030E1D3 pop esi
        return Ret(c);  // 0030E1D4 ret
    }
    Push(c, 0x82D640u);  // 0030E1D5 push 0x82D640
    Push(c, c.esi);  // 0030E1DA push esi
    CallAt(c, 0x001F1443, 0x0030E1E0);  // 0030E1DB call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0030E1E0 add esp, 0x08
    if (c.eax == 0) {  // 0030E1E5 jnz 0x0030E1EE
        c.eax = 0x82BEF8u;  // 0030E1E7 mov eax, 0x82BEF8
        c.esi = Pop(c);  // 0030E1EC pop esi
        return Ret(c);  // 0030E1ED ret
    }
    Push(c, 0x82D62Cu);  // 0030E1EE push 0x82D62C
    Push(c, c.esi);  // 0030E1F3 push esi
    CallAt(c, 0x001F1443, 0x0030E1F9);  // 0030E1F4 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0030E1F9 add esp, 0x08
    if (c.eax == 0) {  // 0030E1FE jnz 0x0030E207
        c.eax = 0x82BEE4u;  // 0030E200 mov eax, 0x82BEE4
        c.esi = Pop(c);  // 0030E205 pop esi
        return Ret(c);  // 0030E206 ret
    }
    Push(c, 0x82BED8u);  // 0030E207 push 0x82BED8
    Push(c, c.esi);  // 0030E20C push esi
    CallAt(c, 0x001F1443, 0x0030E212);  // 0030E20D call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0030E212 add esp, 0x08
    if (c.eax == 0) {  // 0030E217 jnz 0x0030E220
        c.eax = 0x82BEC0u;  // 0030E219 mov eax, 0x82BEC0
        c.esi = Pop(c);  // 0030E21E pop esi
        return Ret(c);  // 0030E21F ret
    }
    Push(c, 0x82D5D4u);  // 0030E220 push 0x82D5D4
    Push(c, c.esi);  // 0030E225 push esi
    CallAt(c, 0x001F1443, 0x0030E22B);  // 0030E226 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0030E22B add esp, 0x08
    if (c.eax == 0) {  // 0030E230 jnz 0x0030E239
        c.eax = 0x82BEA0u;  // 0030E232 mov eax, 0x82BEA0
        c.esi = Pop(c);  // 0030E237 pop esi
        return Ret(c);  // 0030E238 ret
    }
    Push(c, 0x82D5ACu);  // 0030E239 push 0x82D5AC
    Push(c, c.esi);  // 0030E23E push esi
    CallAt(c, 0x001F1443, 0x0030E244);  // 0030E23F call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0030E244 add esp, 0x08
    if (c.eax == 0) {  // 0030E249 jnz 0x0030E252
        c.eax = 0x82BE80u;  // 0030E24B mov eax, 0x82BE80
        c.esi = Pop(c);  // 0030E250 pop esi
        return Ret(c);  // 0030E251 ret
    }
    Push(c, 0x82D610u);  // 0030E252 push 0x82D610
    Push(c, c.esi);  // 0030E257 push esi
    CallAt(c, 0x001F1443, 0x0030E25D);  // 0030E258 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0030E25D add esp, 0x08
    if (c.eax == 0) {  // 0030E262 jnz 0x0030E26B
        c.eax = 0x82BE68u;  // 0030E264 mov eax, 0x82BE68
        c.esi = Pop(c);  // 0030E269 pop esi
        return Ret(c);  // 0030E26A ret
    }
    Push(c, 0x82BE5Cu);  // 0030E26B push 0x82BE5C
    Push(c, c.esi);  // 0030E270 push esi
    CallAt(c, 0x001F1443, 0x0030E276);  // 0030E271 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0030E276 add esp, 0x08
    if (c.eax == 0) {  // 0030E27B jnz 0x0030E284
        c.eax = 0x82BE44u;  // 0030E27D mov eax, 0x82BE44
        c.esi = Pop(c);  // 0030E282 pop esi
        return Ret(c);  // 0030E283 ret
    }
    Push(c, 0x82BE38u);  // 0030E284 push 0x82BE38
    Push(c, c.esi);  // 0030E289 push esi
    CallAt(c, 0x001F1443, 0x0030E28F);  // 0030E28A call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0030E28F add esp, 0x08
    if (c.eax == 0) {  // 0030E294 jnz 0x0030E29D
        c.eax = 0x82BE24u;  // 0030E296 mov eax, 0x82BE24
        c.esi = Pop(c);  // 0030E29B pop esi
        return Ret(c);  // 0030E29C ret
    }
    Push(c, 0x82D6CCu);  // 0030E29D push 0x82D6CC
    Push(c, c.esi);  // 0030E2A2 push esi
    CallAt(c, 0x001F1443, 0x0030E2A8);  // 0030E2A3 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0030E2A8 add esp, 0x08
    if (c.eax == 0) {  // 0030E2AD jnz 0x0030E2B6
        c.eax = 0x82BE08u;  // 0030E2AF mov eax, 0x82BE08
        c.esi = Pop(c);  // 0030E2B4 pop esi
        return Ret(c);  // 0030E2B5 ret
    }
    Push(c, 0x82BDFCu);  // 0030E2B6 push 0x82BDFC
    Push(c, c.esi);  // 0030E2BB push esi
    CallAt(c, 0x001F1443, 0x0030E2C1);  // 0030E2BC call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0030E2C1 add esp, 0x08
    if (c.eax == 0) {  // 0030E2C6 jnz 0x0030E2CF
        c.eax = 0x82BDE4u;  // 0030E2C8 mov eax, 0x82BDE4
        c.esi = Pop(c);  // 0030E2CD pop esi
        return Ret(c);  // 0030E2CE ret
    }
    if (c.edi == 0xDu) {  // 0030E2D2 jnz 0x0030E2DB
        c.eax = 0x82BFE8u;  // 0030E2D4 mov eax, 0x82BFE8
        c.esi = Pop(c);  // 0030E2D9 pop esi
        return Ret(c);  // 0030E2DA ret
    }
    ua = c.edi; ub = 0x1Bu;
    c.eax = 0x82BFD0u;  // 0030E2DE mov eax, 0x82BFD0
    if (ua != ub) {  // 0030E2E3 jz 0x0030E2EA
        c.eax = 0x82BDD8u;  // 0030E2E5 mov eax, 0x82BDD8
    }
    c.esi = Pop(c);  // 0030E2EA pop esi
    return Ret(c);  // 0030E2EB ret
}
}  // namespace decomp

DECOMP_FUNC(0030E0F0) { decomp::FE_CommandDisplayName(ctx); }

// ---- a3 round 6 ----
// Agent 3, round 6: game functions of 0x1E0000 and above: advanced option settings.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// The branch search found no cases for these (its made-up pointers fault or call through unknown pointers), so they
// are checked with hand-written cases (tools/decomp/tests/a3_r6.h) that build the objects they read.
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// AdvancedOptionsMenu_LoadSettings (003291A0): loads the advanced options from the profile into the menu's sliders
void AdvancedOptionsMenu_LoadSettings(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F8FCu);  // 003291A0 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 003291A5 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 003291A8 mov edx, [ecx]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x40u)));  // 003291AA mov al, byte ptr [edx+0x40]
    W8(c.esi + 0xBCu, uint8_t((c.eax & 0xFF)));  // 003291AD mov byte ptr [esi+0xBC], al
    SetLow8(c.ecx, uint32_t(R8(0x8DCE71u)));  // 003291B3 mov cl, byte ptr [0x008DCE71]
    W8(c.esi + 0xBEu, uint8_t((c.ecx & 0xFF)));  // 003291B9 mov byte ptr [esi+0xBE], cl
    SetLow8(c.edx, uint32_t(R8(0x8DCE72u)));  // 003291BF mov dl, byte ptr [0x008DCE72]
    W8(c.esi + 0xBFu, uint8_t((c.edx & 0xFF)));  // 003291C5 mov byte ptr [esi+0xBF], dl
    c.eax = R32(0x8DCE74u);  // 003291CB mov eax, [0x008DCE74]
    W32(c.esi + 0xA4u, c.eax);  // 003291D0 mov [esi+0xA4], eax
    c.ecx = R32(0x8DCE78u);  // 003291D6 mov ecx, [0x008DCE78]
    W32(c.esi + 0xA8u, c.ecx);  // 003291DC mov [esi+0xA8], ecx
    c.edx = R32(0x8DCE88u);  // 003291E2 mov edx, [0x008DCE88]
    W32(c.esi + 0xACu, c.edx);  // 003291E8 mov [esi+0xAC], edx
    SetLow8(c.eax, uint32_t(R8(0x8DCE6Au)));  // 003291EE mov al, byte ptr [0x008DCE6A]
    W8(c.esi + 0xBDu, uint8_t((c.eax & 0xFF)));  // 003291F3 mov byte ptr [esi+0xBD], al
    SetLow8(c.ecx, uint32_t(R8(0x8DCE68u)));  // 003291F9 mov cl, byte ptr [0x008DCE68]
    W8(c.esi + 0xC0u, uint8_t((c.ecx & 0xFF)));  // 003291FF mov byte ptr [esi+0xC0], cl
    c.ecx = R32(0x8DCE6Cu);  // 00329205 mov ecx, [0x008DCE6C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0032920D setnz dl
    W8(c.esi + 0xC1u, uint8_t((c.edx & 0xFF)));  // 00329210 mov byte ptr [esi+0xC1], dl
    SetLow8(c.eax, uint32_t(R8(0x8DCE70u)));  // 00329216 mov al, byte ptr [0x008DCE70]
    W8(c.esi + 0xC2u, uint8_t((c.eax & 0xFF)));  // 0032921B mov byte ptr [esi+0xC2], al
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xBEu)));  // 00329221 mov al, byte ptr [esi+0xBE]
    ua = (c.eax & 0xFF);
    c.eax = 0x82C550u;  // 00329229 mov eax, 0x82C550
    if (ua == 0) {  // 0032922E jnz 0x00329235
        c.eax = 0x82C540u;  // 00329230 mov eax, 0x82C540
    }
    c.ecx = R32(c.esi + 0x38u);  // 00329235 mov ecx, [esi+0x38]
    c.edx = R32(c.ecx);  // 00329238 mov edx, [ecx]
    Push(c, c.eax);  // 0032923A push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x0032923E);  // 0032923B call [edx+0x6C]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xBFu)));  // 0032923E mov al, byte ptr [esi+0xBF]
    ua = (c.eax & 0xFF);
    c.eax = 0x82C550u;  // 00329246 mov eax, 0x82C550
    if (ua == 0) {  // 0032924B jnz 0x00329252
        c.eax = 0x82C540u;  // 0032924D mov eax, 0x82C540
    }
    c.ecx = R32(c.esi + 0x3Cu);  // 00329252 mov ecx, [esi+0x3C]
    c.edx = R32(c.ecx);  // 00329255 mov edx, [ecx]
    Push(c, c.eax);  // 00329257 push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x0032925B);  // 00329258 call [edx+0x6C]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xBCu)));  // 0032925B mov al, byte ptr [esi+0xBC]
    ua = (c.eax & 0xFF);
    c.eax = 0x82C550u;  // 00329263 mov eax, 0x82C550
    if (ua == 0) {  // 00329268 jnz 0x0032926F
        c.eax = 0x82C540u;  // 0032926A mov eax, 0x82C540
    }
    c.ecx = R32(c.esi + 0x40u);  // 0032926F mov ecx, [esi+0x40]
    c.edx = R32(c.ecx);  // 00329272 mov edx, [ecx]
    Push(c, c.eax);  // 00329274 push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x00329278);  // 00329275 call [edx+0x6C]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xBDu)));  // 00329278 mov al, byte ptr [esi+0xBD]
    ua = (c.eax & 0xFF);
    c.eax = 0x82C550u;  // 00329280 mov eax, 0x82C550
    if (ua == 0) {  // 00329285 jnz 0x0032928C
        c.eax = 0x82C540u;  // 00329287 mov eax, 0x82C540
    }
    c.ecx = R32(c.esi + 0x44u);  // 0032928C mov ecx, [esi+0x44]
    c.edx = R32(c.ecx);  // 0032928F mov edx, [ecx]
    Push(c, c.eax);  // 00329291 push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x00329295);  // 00329292 call [edx+0x6C]
    c.eax = R32(0x95F5DCu);  // 00329295 mov eax, [0x0095F5DC]
    if (c.eax == 0) {  // 0032929C jnz 0x003292BB
        SetLow8(c.eax, uint32_t(R8(c.esi + 0xC0u)));  // 0032929E mov al, byte ptr [esi+0xC0]
        ua = (c.eax & 0xFF);
        c.eax = 0x82C550u;  // 003292A6 mov eax, 0x82C550
        if (ua == 0) {  // 003292AB jnz 0x003292B2
            c.eax = 0x82C540u;  // 003292AD mov eax, 0x82C540
        }
        c.ecx = R32(c.esi + 0x48u);  // 003292B2 mov ecx, [esi+0x48]
        c.edx = R32(c.ecx);  // 003292B5 mov edx, [ecx]
        Push(c, c.eax);  // 003292B7 push eax
        CallAt(c, R32(c.edx + 0x6Cu), 0x003292BB);  // 003292B8 call [edx+0x6C]
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xC1u)));  // 003292BB mov al, byte ptr [esi+0xC1]
    ua = (c.eax & 0xFF);
    c.eax = 0x82C550u;  // 003292C3 mov eax, 0x82C550
    if (ua == 0) {  // 003292C8 jnz 0x003292CF
        c.eax = 0x82C540u;  // 003292CA mov eax, 0x82C540
    }
    c.ecx = R32(c.esi + 0x4Cu);  // 003292CF mov ecx, [esi+0x4C]
    c.edx = R32(c.ecx);  // 003292D2 mov edx, [ecx]
    Push(c, c.eax);  // 003292D4 push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x003292D8);  // 003292D5 call [edx+0x6C]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xC2u)));  // 003292D8 mov al, byte ptr [esi+0xC2]
    ua = (c.eax & 0xFF);
    c.eax = 0x82C550u;  // 003292E0 mov eax, 0x82C550
    if (ua == 0) {  // 003292E5 jnz 0x003292EC
        c.eax = 0x82C540u;  // 003292E7 mov eax, 0x82C540
    }
    c.ecx = R32(c.esi + 0x50u);  // 003292EC mov ecx, [esi+0x50]
    c.edx = R32(c.ecx);  // 003292EF mov edx, [ecx]
    Push(c, c.eax);  // 003292F1 push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x003292F5);  // 003292F2 call [edx+0x6C]
    c.eax = R32(c.esi + 0xA4u);  // 003292F5 mov eax, [esi+0xA4]
    Push(c, c.eax);  // 003292FB push eax
    c.eax = R32(c.esi + 0x8Cu);  // 003292FC mov eax, [esi+0x8C]
    Push(c, c.esi);  // 00329302 push esi
    CallAt(c, 0x0031EE10, 0x00329308);  // 00329303 call 0x0031EE10
    c.ecx = R32(c.esi + 0xA8u);  // 00329308 mov ecx, [esi+0xA8]
    c.eax = R32(c.esi + 0x90u);  // 0032930E mov eax, [esi+0x90]
    Push(c, c.ecx);  // 00329314 push ecx
    Push(c, c.esi);  // 00329315 push esi
    CallAt(c, 0x0031EE10, 0x0032931B);  // 00329316 call 0x0031EE10
    c.edx = R32(c.esi + 0xACu);  // 0032931B mov edx, [esi+0xAC]
    c.eax = R32(c.esi + 0x94u);  // 00329321 mov eax, [esi+0x94]
    Push(c, c.edx);  // 00329327 push edx
    Push(c, c.esi);  // 00329328 push esi
    CallAt(c, 0x0031EE10, 0x0032932E);  // 00329329 call 0x0031EE10
    return Ret(c);  // 0032932E ret
}
}  // namespace decomp

DECOMP_FUNC(003291A0) { decomp::AdvancedOptionsMenu_LoadSettings(ctx); }

// ---- a3 round 7 ----
// Agent 3, round 7: game functions of 0x209000-0x373400 (Live and voice, streaming and file system, loading screens, menus, actors, doors, ragdolls, renderer and client init).
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n7.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// FE_AspectOptionToggle (00313900): the aspect option item esi selected (unless locked, +0x22): its 16:9 flag (+0x50) flipped and its label (+0x3c, method +0x6c) set to FEMENU_COP_4X3 or FEMENU_COP_16X9
void FE_AspectOptionToggle(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00313900 push ecx
    if (uint32_t(R16(c.esi + 0x22u)) != 0x0u) goto loc_003139A2;  // 00313906 jnz 0x003139A2
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x50u)));  // 0031390C mov dl, byte ptr [esi+0x50]
    SetLow8(c.eax, ((c.edx & 0xFF) == 0) ? 1u : 0u);  // 00313911 setz al
    W8(c.esi + 0x50u, uint8_t((c.eax & 0xFF)));  // 00313914 mov byte ptr [esi+0x50], al
    ua = (c.eax & 0xFF);
    c.eax = 0x82BD44u;  // 00313919 mov eax, 0x82BD44
    if (ua == 0) {  // 0031391E jnz 0x00313925
        c.eax = 0x82BD34u;  // 00313920 mov eax, 0x82BD34
    }
    c.ecx = R32(c.esi + 0x3Cu);  // 00313925 mov ecx, [esi+0x3C]
    c.edx = R32(c.ecx);  // 00313928 mov edx, [ecx]
    Push(c, c.eax);  // 0031392A push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x0031392E);  // 0031392B call [edx+0x6C]
    c.eax = R32(c.esi + 0x4u);  // 0031392E mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 00313931 mov ecx, [eax]
    c.edx = R32(c.ecx);  // 00313933 mov edx, [ecx]
    c.eax = c.esp;  // 00313935 lea eax, [esp]
    Push(c, c.eax);  // 00313938 push eax
    CallAt(c, R32(c.edx + 0x84u), 0x0031393F);  // 00313939 call [edx+0x84]
    c.ecx = R32(c.esi + 0x3Cu);  // 0031393F mov ecx, [esi+0x3C]
    c.eax = R32(c.eax);  // 00313942 mov eax, [eax]
    c.edx = R32(c.ecx);  // 00313944 mov edx, [ecx]
    Push(c, c.eax);  // 00313946 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x0031394D);  // 00313947 call [edx+0x90]
    c.edx = R32(c.esi);  // 0031394D mov edx, [esi]
    c.ecx = c.esi;  // 0031394F mov ecx, esi
    CallAt(c, R32(c.edx + 0x10u), 0x00313954);  // 00313951 call [edx+0x10]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x8u)));  // 00313954 mov dl, byte ptr [esp+0x08]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 00313958 movsx eax, word ptr [esi+0x22]
    LoadSS(c, 0, R32(0x83EBF8u));  // 0031395C movss xmm0, dword ptr [0x0083EBF8]
    c.ecx = 0u;  // 00313964 xor ecx, ecx
    SetLow8(c.ecx, ((c.edx & 0xFF) != 0) ? 1u : 0u);  // 00313968 setnz cl
    W32(c.esi + 0x58u, c.eax);  // 0031396B mov [esi+0x58], eax
    W32(c.esi + 0x54u, c.xmm[0].u[0]);  // 0031396E movss [esi+0x54], xmm0
    c.eax = c.ecx + c.eax * 2;  // 00313973 lea eax, [ecx+eax*2]
    c.ecx = R32(c.esi + c.eax * 4 + 0x44u);  // 00313976 mov ecx, [esi+eax*4+0x44]
    ua = c.ecx;
    c.eax = c.esi + c.eax * 4 + 0x44u;  // 0031397C lea eax, [esi+eax*4+0x44]
    if (ua == 0) goto loc_003139A2;  // 00313980 jz 0x003139A2
    c.eax = R32(c.eax);  // 00313982 mov eax, [eax]
    c.edx = R32(c.eax);  // 00313984 mov edx, [eax]
    SetLow8(c.ecx, 0xFFu);  // 00313986 mov cl, 0xFF
    W8(c.esp + 0x8u, uint8_t((c.ecx & 0xFF)));  // 00313988 mov byte ptr [esp+0x08], cl
    W8(c.esp + 0x9u, uint8_t((c.ecx & 0xFF)));  // 0031398C mov byte ptr [esp+0x09], cl
    W8(c.esp + 0xAu, uint8_t((c.ecx & 0xFF)));  // 00313990 mov byte ptr [esp+0x0A], cl
    W8(c.esp + 0xBu, uint8_t((c.ecx & 0xFF)));  // 00313994 mov byte ptr [esp+0x0B], cl
    c.ecx = R32(c.esp + 0x8u);  // 00313998 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 0031399C push ecx
    c.ecx = c.eax;  // 0031399D mov ecx, eax
    CallAt(c, R32(c.edx + 0x70u), 0x003139A2);  // 0031399F call [edx+0x70]
loc_003139A2:
    c.ecx = Pop(c);  // 003139A2 pop ecx
    return Ret(c, 0x4);  // 003139A3 ret 0x04
}
}  // namespace decomp

DECOMP_FUNC(00313900) { decomp::FE_AspectOptionToggle(ctx); }

// ---- a3 round 8 ----
// Agent 3, round 8: game, client, Live, stream, front end and file functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n8.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
inline double& ST_a3r8(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline uint32_t LahfOf_a3r8(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity_a3r8(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return (v & 1) == 0;
}
}  // namespace

// LoadingMenu_SetProgress (00313790): the third campaign's loading screen (eax, missions 9 .. 13) told the load progress in the argument (ret 4): at 2.0 (done) the mission's picture (+0xf4 .. +0x104) set to white (0x98b834, once) and the missions shown in full (LoadingMenu_ShowMissions); else the bar grown to the progress (+0x44) and on the loading screen (0x95f8fc state 2) the screen updated twice
void LoadingMenu_SetProgress(X86Context& c) {
    double da = 0, db = 0;
    x87_push(c, double(F(c.esp + 0x4u)));  // 00313790 fld [esp+0x04]
    Push(c, c.ebx);  // 00313794 push ebx
    { uint32_t ea = (uint32_t)(0x83ED38u); x87_push(c, kernel::G<double>(ea)); }  // 00313795 fld [0x0083ED38]
    Push(c, c.edi);  // 0031379B push edi
    da = ST_a3r8(c, 0); db = ST_a3r8(c, 1); x87_pop(c);  // 0031379C fucomip st0, st1
    { ST_a3r8(c, 0) = ST_a3r8(c, 0); x87_pop(c); }  // 0031379E fstp st0
    c.edi = c.eax;  // 003137A0 mov edi, eax
    SetHigh8(c.eax, LahfOf_a3r8(da, db));  // 003137A2 lahf
    if (EvenParity_a3r8(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00313845;  // 003137A6 jp 0x00313845
    SetLow8(c.ecx, uint32_t(R8(0x98B838u)));  // 003137AC mov cl, byte ptr [0x0098B838]
    c.eax = 0x1u;  // 003137B2 mov eax, 0x01
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {  // 003137B9 jnz 0x003137DF
        c.ecx = R32(0x98B838u);  // 003137BB mov ecx, [0x0098B838]
        c.ecx = c.ecx | c.eax;  // 003137C1 or ecx, eax
        SetLow8(c.eax, 0xFFu);  // 003137C3 mov al, 0xFF
        W32(0x98B838u, c.ecx);  // 003137C5 mov [0x0098B838], ecx
        W8(0x98B834u, uint8_t((c.eax & 0xFF)));  // 003137CB mov byte ptr [0x0098B834], al
        W8(0x98B835u, uint8_t((c.eax & 0xFF)));  // 003137D0 mov byte ptr [0x0098B835], al
        W8(0x98B836u, uint8_t((c.eax & 0xFF)));  // 003137D5 mov byte ptr [0x0098B836], al
        W8(0x98B837u, uint8_t((c.eax & 0xFF)));  // 003137DA mov byte ptr [0x0098B837], al
    }
    c.eax = R32(0x8DCE48u);  // 003137DF mov eax, [0x008DCE48]
    if (c.eax == 0x9u) {  // 003137E7 jnz 0x003137F1
        c.ecx = R32(c.edi + 0xF4u);  // 003137E9 mov ecx, [edi+0xF4]
        goto loc_00313823;  // 003137EF jmp 0x00313823
    }
    if (c.eax == 0xAu) {  // 003137F4 jnz 0x003137FE
        c.ecx = R32(c.edi + 0xF8u);  // 003137F6 mov ecx, [edi+0xF8]
        goto loc_00313823;  // 003137FC jmp 0x00313823
    }
    if (c.eax == 0xBu) {  // 00313801 jnz 0x0031380B
        c.ecx = R32(c.edi + 0xFCu);  // 00313803 mov ecx, [edi+0xFC]
        goto loc_00313823;  // 00313809 jmp 0x00313823
    }
    if (c.eax == 0xCu) {  // 0031380E jnz 0x00313818
        c.ecx = R32(c.edi + 0x100u);  // 00313810 mov ecx, [edi+0x100]
        goto loc_00313823;  // 00313816 jmp 0x00313823
    }
    if (int32_t(c.eax) < int32_t(0xDu)) goto loc_0031382F;  // 0031381B jl 0x0031382F
    c.ecx = R32(c.edi + 0x104u);  // 0031381D mov ecx, [edi+0x104]
loc_00313823:
    c.edx = R32(0x98B834u);  // 00313823 mov edx, [0x0098B834]
    c.eax = R32(c.ecx);  // 00313829 mov eax, [ecx]
    Push(c, c.edx);  // 0031382B push edx
    CallAt(c, R32(c.eax + 0x70u), 0x0031382F);  // 0031382C call [eax+0x70]
loc_0031382F:
    c.eax = R32(c.edi + 0x40u);  // 0031382F mov eax, [edi+0x40]
    c.ecx = R32(c.edi + 0x3Cu);  // 00313832 mov ecx, [edi+0x3C]
    c.eax = c.eax + c.ecx * 1 - 0x1u;  // 00313835 lea eax, [eax+ecx*1-0x01]
    SetLow8(c.ebx, 0u);  // 00313839 xor bl, bl
    CallAt(c, 0x00313610, 0x00313840);  // 0031383B call 0x00313610
    c.edi = Pop(c);  // 00313840 pop edi
    c.ebx = Pop(c);  // 00313841 pop ebx
    return Ret(c, 0x4);  // 00313842 ret 0x04
loc_00313845:
    c.xmm[0].f[0] = float(int32_t(R32(c.edi + 0x40u)));  // 00313845 cvtsi2ss xmm0, [edi+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0xCu);  // 0031384A mulss xmm0, [esp+0x0C]
    c.eax = R32(c.edi + 0x3Cu);  // 00313850 mov eax, [edi+0x3C]
    c.ecx = R32(c.edi + 0x44u);  // 00313853 mov ecx, [edi+0x44]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00313856 cvttss2si edx, xmm0
    c.eax = c.edx + c.eax * 1 - 0x1u;  // 0031385A lea eax, [edx+eax*1-0x01]
    if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_00313882;  // 00313860 jle 0x00313882
    SetLow8(c.ebx, 0u);  // 00313862 xor bl, bl
    W32(c.edi + 0x44u, c.eax);  // 00313864 mov [edi+0x44], eax
    CallAt(c, 0x00313610, 0x0031386C);  // 00313867 call 0x00313610
    c.ecx = R32(0x95F8FCu);  // 0031386C mov ecx, [0x0095F8FC]
    if (R32(c.ecx + 0xCu) != 0x2u) goto loc_00313882;  // 00313876 jnz 0x00313882
    CallAt(c, 0x002F1E60, 0x0031387D);  // 00313878 call 0x002F1E60
    CallAt(c, 0x002F1E60, 0x00313882);  // 0031387D call 0x002F1E60
loc_00313882:
    c.edi = Pop(c);  // 00313882 pop edi
    c.ebx = Pop(c);  // 00313883 pop ebx
    return Ret(c, 0x4);  // 00313884 ret 0x04
}

// ControllerConfigMenu_RestoreSelection (00338F50): the controller menu ecx opened: its selection restored, the Propgnda movie started once (0x95f91a) as a 640x480 quad, its settings taken from the profile (0x8dce71 .. 0x8dce7c: invert, vibration, sensitivities, layout 0 .. 3) and the labels, sliders and text updated
void ControllerConfigMenu_RestoreSelection(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00338F50 push esi
    c.esi = c.ecx;  // 00338F51 mov esi, ecx
    CallAt(c, 0x00314B20, 0x00338F58);  // 00338F53 call 0x00314B20
    SetLow8(c.eax, uint32_t(R8(0x95F91Au)));  // 00338F58 mov al, byte ptr [0x0095F91A]
    if ((c.eax & 0xFF) != 0) goto loc_00338F95;  // 00338F5F jnz 0x00338F95
    Push(c, 0x82CACCu);  // 00338F61 push 0x82CACC
    CallAt(c, 0x00332030, 0x00338F6B);  // 00338F66 call 0x00332030
    c.esp = c.esp + 0x4u;  // 00338F6B add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_00338F95;  // 00338F70 jz 0x00338F95
    c.eax = R32(0x95F458u);  // 00338F72 mov eax, [0x0095F458]
    Push(c, 0x43F00000u);  // 00338F77 push 0x43F00000
    Push(c, 0x44200000u);  // 00338F7C push 0x44200000
    Push(c, 0x0u);  // 00338F81 push 0x00
    Push(c, 0x0u);  // 00338F83 push 0x00
    Push(c, c.eax);  // 00338F85 push eax
    CallAt(c, 0x0005DED0, 0x00338F8B);  // 00338F86 call 0x0005DED0
    c.esp = c.esp + 0x14u;  // 00338F8B add esp, 0x14
    W8(0x95F91Au, uint8_t(0x1u));  // 00338F8E mov byte ptr [0x0095F91A], 0x01
loc_00338F95:
    SetLow8(c.ecx, uint32_t(R8(0x8DCE71u)));  // 00338F95 mov cl, byte ptr [0x008DCE71]
    W8(c.esi + 0xCCu, uint8_t((c.ecx & 0xFF)));  // 00338F9B mov byte ptr [esi+0xCC], cl
    SetLow8(c.edx, uint32_t(R8(0x8DCE72u)));  // 00338FA1 mov dl, byte ptr [0x008DCE72]
    W8(c.esi + 0xCDu, uint8_t((c.edx & 0xFF)));  // 00338FA7 mov byte ptr [esi+0xCD], dl
    c.eax = R32(0x8DCE74u);  // 00338FAD mov eax, [0x008DCE74]
    W32(c.esi + 0xB8u, c.eax);  // 00338FB2 mov [esi+0xB8], eax
    c.ecx = R32(0x8DCE78u);  // 00338FB8 mov ecx, [0x008DCE78]
    W32(c.esi + 0xBCu, c.ecx);  // 00338FBE mov [esi+0xBC], ecx
    c.edx = R32(0x8DCE7Cu);  // 00338FC4 mov edx, [0x008DCE7C]
    W32(c.esi + 0xD4u, c.edx);  // 00338FCA mov [esi+0xD4], edx
    c.eax = R32(0x8DCE7Cu);  // 00338FD0 mov eax, [0x008DCE7C]
    // 00338FD5: the port's hook (config/game.toml): true keeps the choice as it is
    if (!ControllerChoiceOpen(c, kernel::g_base) && c.eax == 0x4u) {  // 00338FD8 jnz 0x00338FE1
        c.eax = 0u;  // 00338FDA xor eax, eax
        W32(0x8DCE7Cu, c.eax);  // 00338FDC mov [0x008DCE7C], eax
    }
    W32(c.esi + 0xC0u, c.eax);  // 00338FE1 mov [esi+0xC0], eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xCCu)));  // 00338FE7 mov al, byte ptr [esi+0xCC]
    ua = (c.eax & 0xFF);
    c.eax = 0x82C550u;  // 00338FEF mov eax, 0x82C550
    if (ua == 0) {  // 00338FF4 jnz 0x00338FFB
        c.eax = 0x82C540u;  // 00338FF6 mov eax, 0x82C540
    }
    c.ecx = R32(c.esi + 0x3Cu);  // 00338FFB mov ecx, [esi+0x3C]
    c.edx = R32(c.ecx);  // 00338FFE mov edx, [ecx]
    Push(c, c.eax);  // 00339000 push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x00339004);  // 00339001 call [edx+0x6C]
    CallAt(c, 0x0030E080, 0x00339009);  // 00339004 call 0x0030E080
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xCDu)));  // 00339009 mov al, byte ptr [esi+0xCD]
    ua = (c.eax & 0xFF);
    c.eax = 0x82C550u;  // 00339011 mov eax, 0x82C550
    if (ua == 0) {  // 00339016 jnz 0x0033901D
        c.eax = 0x82C540u;  // 00339018 mov eax, 0x82C540
    }
    c.ecx = R32(c.esi + 0x40u);  // 0033901D mov ecx, [esi+0x40]
    c.edx = R32(c.ecx);  // 00339020 mov edx, [ecx]
    Push(c, c.eax);  // 00339022 push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x00339026);  // 00339023 call [edx+0x6C]
    CallAt(c, 0x0030E080, 0x0033902B);  // 00339026 call 0x0030E080
    c.eax = c.esi;  // 0033902B mov eax, esi
    CallAt(c, 0x0031E9D0, 0x00339032);  // 0033902D call 0x0031E9D0
    c.eax = c.esi;  // 00339032 mov eax, esi
    CallAt(c, 0x0031E810, 0x00339039);  // 00339034 call 0x0031E810
    c.eax = c.esi;  // 00339039 mov eax, esi
    c.esi = Pop(c);  // 0033903B pop esi
    return Jump(c, 0x00335D60);  // 0033903C jmp 0x00335D60
}
}  // namespace decomp

DECOMP_FUNC(00313790) { decomp::LoadingMenu_SetProgress(ctx); }
DECOMP_FUNC(00338F50) { decomp::ControllerConfigMenu_RestoreSelection(ctx); }

// ---- a3 round 10 ----
// Agent 3, round 10: actor, vehicle, mover, cgame, file system, stream, input and front end functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n10.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// AdvancedOptionsMenu_ToggleSelected (0031F050): toggles the selected advanced option
void AdvancedOptionsMenu_ToggleSelected(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0031F050 push ecx
    Push(c, c.esi);  // 0031F051 push esi
    c.esi = c.eax;  // 0031F052 mov esi, eax
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031F054 movsx eax, word ptr [esi+0x22]
    if (c.eax > 0x9u) goto loc_0031F336;  // 0031F05B jnbe 0x0031F336
    switch (R32(c.eax * 4 + 0x31F33Cu)) {  // 0031F061 jmp [eax*4+0x31F33C]
    case 0x31F068u: goto loc_0031F068;
    case 0x31F08Fu: goto loc_0031F08F;
    case 0x31F0EBu: goto loc_0031F0EB;
    case 0x31F142u: goto loc_0031F142;
    case 0x31F199u: goto loc_0031F199;
    case 0x31F1C0u: goto loc_0031F1C0;
    case 0x31F1E7u: goto loc_0031F1E7;
    case 0x31F0B6u: goto loc_0031F0B6;
    case 0x31F23Bu: goto loc_0031F23B;
    case 0x31F25Fu: goto loc_0031F25F;
    default: return Jump(c, R32(c.eax * 4 + 0x31F33Cu));
    }
loc_0031F068:
    SetLow8(c.edx, uint32_t(R8(c.esi + 0xBEu)));  // 0031F068 mov dl, byte ptr [esi+0xBE]
    SetLow8(c.eax, ((c.edx & 0xFF) == 0) ? 1u : 0u);  // 0031F070 setz al
    W8(c.esi + 0xBEu, uint8_t((c.eax & 0xFF)));  // 0031F073 mov byte ptr [esi+0xBE], al
    ua = (c.eax & 0xFF);
    c.eax = 0x82C550u;  // 0031F07B mov eax, 0x82C550
    if (ua == 0) {  // 0031F080 jnz 0x0031F087
        c.eax = 0x82C540u;  // 0031F082 mov eax, 0x82C540
    }
    c.ecx = R32(c.esi + 0x38u);  // 0031F087 mov ecx, [esi+0x38]
    goto loc_0031F281;  // 0031F08A jmp 0x0031F281
loc_0031F08F:
    SetLow8(c.edx, uint32_t(R8(c.esi + 0xBFu)));  // 0031F08F mov dl, byte ptr [esi+0xBF]
    SetLow8(c.eax, ((c.edx & 0xFF) == 0) ? 1u : 0u);  // 0031F097 setz al
    W8(c.esi + 0xBFu, uint8_t((c.eax & 0xFF)));  // 0031F09A mov byte ptr [esi+0xBF], al
    ua = (c.eax & 0xFF);
    c.eax = 0x82C550u;  // 0031F0A2 mov eax, 0x82C550
    if (ua == 0) {  // 0031F0A7 jnz 0x0031F0AE
        c.eax = 0x82C540u;  // 0031F0A9 mov eax, 0x82C540
    }
    c.ecx = R32(c.esi + 0x3Cu);  // 0031F0AE mov ecx, [esi+0x3C]
    goto loc_0031F281;  // 0031F0B1 jmp 0x0031F281
loc_0031F0B6:
    SetLow8(c.edx, uint32_t(R8(c.esi + 0xC0u)));  // 0031F0B6 mov dl, byte ptr [esi+0xC0]
    c.ecx = R32(0x95F5DCu);  // 0031F0BC mov ecx, [0x0095F5DC]
    SetLow8(c.eax, ((c.edx & 0xFF) == 0) ? 1u : 0u);  // 0031F0C4 setz al
    ua = c.ecx;
    W8(c.esi + 0xC0u, uint8_t((c.eax & 0xFF)));  // 0031F0C9 mov byte ptr [esi+0xC0], al
    if (ua != 0) goto loc_0031F287;  // 0031F0CF jnz 0x0031F287
    ua = (c.eax & 0xFF);
    c.eax = 0x82C550u;  // 0031F0D7 mov eax, 0x82C550
    if (ua == 0) {  // 0031F0DC jnz 0x0031F0E3
        c.eax = 0x82C540u;  // 0031F0DE mov eax, 0x82C540
    }
    c.ecx = R32(c.esi + 0x48u);  // 0031F0E3 mov ecx, [esi+0x48]
    goto loc_0031F281;  // 0031F0E6 jmp 0x0031F281
loc_0031F0EB:
    c.eax = R32(c.esi + 0xA4u);  // 0031F0EB mov eax, [esi+0xA4]
    c.ecx = 0u;  // 0031F0F1 xor ecx, ecx
    SetLow8(c.ecx, ((c.ebx & 0xFF) != 0) ? 1u : 0u);  // 0031F0F5 setnz cl
    c.ecx = c.ecx + c.ecx * 1 - 0x1u;  // 0031F0F8 lea ecx, [ecx+ecx*1-0x01]
    c.eax = c.eax + c.ecx;  // 0031F0FC add eax, ecx
    ua = c.eax;
    W32(c.esi + 0xA4u, c.eax);  // 0031F0FE mov [esi+0xA4], eax
    if (int32_t(ua) < 0) {  // 0031F104 jns 0x0031F112
        W32(c.esi + 0xA4u, 0x0u);  // 0031F106 mov dword ptr [esi+0xA4], 0x00
        goto loc_0031F12A;  // 0031F110 jmp 0x0031F12A
    }
    if (int32_t(c.eax) > int32_t(0x32u)) {  // 0031F115 jle 0x0031F123
        W32(c.esi + 0xA4u, 0x32u);  // 0031F117 mov dword ptr [esi+0xA4], 0x32
        goto loc_0031F12A;  // 0031F121 jmp 0x0031F12A
    }
    c.edx = R32(c.esi);  // 0031F123 mov edx, [esi]
    c.ecx = c.esi;  // 0031F125 mov ecx, esi
    CallAt(c, R32(c.edx + 0x14u), 0x0031F12A);  // 0031F127 call [edx+0x14]
loc_0031F12A:
    c.eax = R32(c.esi + 0xA4u);  // 0031F12A mov eax, [esi+0xA4]
    Push(c, c.eax);  // 0031F130 push eax
    c.eax = R32(c.esi + 0x8Cu);  // 0031F131 mov eax, [esi+0x8C]
    Push(c, c.esi);  // 0031F137 push esi
    CallAt(c, 0x0031EE10, 0x0031F13D);  // 0031F138 call 0x0031EE10
    goto loc_0031F28E;  // 0031F13D jmp 0x0031F28E
loc_0031F142:
    c.eax = R32(c.esi + 0xA8u);  // 0031F142 mov eax, [esi+0xA8]
    c.ecx = 0u;  // 0031F148 xor ecx, ecx
    SetLow8(c.ecx, ((c.ebx & 0xFF) != 0) ? 1u : 0u);  // 0031F14C setnz cl
    c.ecx = c.ecx + c.ecx * 1 - 0x1u;  // 0031F14F lea ecx, [ecx+ecx*1-0x01]
    c.eax = c.eax + c.ecx;  // 0031F153 add eax, ecx
    ua = c.eax;
    W32(c.esi + 0xA8u, c.eax);  // 0031F155 mov [esi+0xA8], eax
    if (int32_t(ua) < 0) {  // 0031F15B jns 0x0031F169
        W32(c.esi + 0xA8u, 0x0u);  // 0031F15D mov dword ptr [esi+0xA8], 0x00
        goto loc_0031F181;  // 0031F167 jmp 0x0031F181
    }
    if (int32_t(c.eax) > int32_t(0x32u)) {  // 0031F16C jle 0x0031F17A
        W32(c.esi + 0xA8u, 0x32u);  // 0031F16E mov dword ptr [esi+0xA8], 0x32
        goto loc_0031F181;  // 0031F178 jmp 0x0031F181
    }
    c.edx = R32(c.esi);  // 0031F17A mov edx, [esi]
    c.ecx = c.esi;  // 0031F17C mov ecx, esi
    CallAt(c, R32(c.edx + 0x14u), 0x0031F181);  // 0031F17E call [edx+0x14]
loc_0031F181:
    c.eax = R32(c.esi + 0xA8u);  // 0031F181 mov eax, [esi+0xA8]
    Push(c, c.eax);  // 0031F187 push eax
    c.eax = R32(c.esi + 0x90u);  // 0031F188 mov eax, [esi+0x90]
    Push(c, c.esi);  // 0031F18E push esi
    CallAt(c, 0x0031EE10, 0x0031F194);  // 0031F18F call 0x0031EE10
    goto loc_0031F28E;  // 0031F194 jmp 0x0031F28E
loc_0031F199:
    SetLow8(c.edx, uint32_t(R8(c.esi + 0xBCu)));  // 0031F199 mov dl, byte ptr [esi+0xBC]
    SetLow8(c.eax, ((c.edx & 0xFF) == 0) ? 1u : 0u);  // 0031F1A1 setz al
    W8(c.esi + 0xBCu, uint8_t((c.eax & 0xFF)));  // 0031F1A4 mov byte ptr [esi+0xBC], al
    ua = (c.eax & 0xFF);
    c.eax = 0x82C550u;  // 0031F1AC mov eax, 0x82C550
    if (ua == 0) {  // 0031F1B1 jnz 0x0031F1B8
        c.eax = 0x82C540u;  // 0031F1B3 mov eax, 0x82C540
    }
    c.ecx = R32(c.esi + 0x40u);  // 0031F1B8 mov ecx, [esi+0x40]
    goto loc_0031F281;  // 0031F1BB jmp 0x0031F281
loc_0031F1C0:
    SetLow8(c.edx, uint32_t(R8(c.esi + 0xBDu)));  // 0031F1C0 mov dl, byte ptr [esi+0xBD]
    SetLow8(c.eax, ((c.edx & 0xFF) == 0) ? 1u : 0u);  // 0031F1C8 setz al
    W8(c.esi + 0xBDu, uint8_t((c.eax & 0xFF)));  // 0031F1CB mov byte ptr [esi+0xBD], al
    ua = (c.eax & 0xFF);
    c.eax = 0x82C550u;  // 0031F1D3 mov eax, 0x82C550
    if (ua == 0) {  // 0031F1D8 jnz 0x0031F1DF
        c.eax = 0x82C540u;  // 0031F1DA mov eax, 0x82C540
    }
    c.ecx = R32(c.esi + 0x44u);  // 0031F1DF mov ecx, [esi+0x44]
    goto loc_0031F281;  // 0031F1E2 jmp 0x0031F281
loc_0031F1E7:
    c.eax = R32(c.esi + 0xACu);  // 0031F1E7 mov eax, [esi+0xAC]
    c.ecx = 0u;  // 0031F1ED xor ecx, ecx
    SetLow8(c.ecx, ((c.ebx & 0xFF) != 0) ? 1u : 0u);  // 0031F1F1 setnz cl
    c.ecx = c.ecx + c.ecx * 1 - 0x1u;  // 0031F1F4 lea ecx, [ecx+ecx*1-0x01]
    c.eax = c.eax + c.ecx;  // 0031F1F8 add eax, ecx
    ua = c.eax;
    W32(c.esi + 0xACu, c.eax);  // 0031F1FA mov [esi+0xAC], eax
    if (int32_t(ua) < 0) {  // 0031F200 jns 0x0031F20E
        W32(c.esi + 0xACu, 0x0u);  // 0031F202 mov dword ptr [esi+0xAC], 0x00
        goto loc_0031F226;  // 0031F20C jmp 0x0031F226
    }
    if (int32_t(c.eax) > int32_t(0x32u)) {  // 0031F211 jle 0x0031F21F
        W32(c.esi + 0xACu, 0x32u);  // 0031F213 mov dword ptr [esi+0xAC], 0x32
        goto loc_0031F226;  // 0031F21D jmp 0x0031F226
    }
    c.edx = R32(c.esi);  // 0031F21F mov edx, [esi]
    c.ecx = c.esi;  // 0031F221 mov ecx, esi
    CallAt(c, R32(c.edx + 0x14u), 0x0031F226);  // 0031F223 call [edx+0x14]
loc_0031F226:
    c.eax = R32(c.esi + 0xACu);  // 0031F226 mov eax, [esi+0xAC]
    Push(c, c.eax);  // 0031F22C push eax
    c.eax = R32(c.esi + 0x94u);  // 0031F22D mov eax, [esi+0x94]
    Push(c, c.esi);  // 0031F233 push esi
    CallAt(c, 0x0031EE10, 0x0031F239);  // 0031F234 call 0x0031EE10
    goto loc_0031F28E;  // 0031F239 jmp 0x0031F28E
loc_0031F23B:
    SetLow8(c.edx, uint32_t(R8(c.esi + 0xC1u)));  // 0031F23B mov dl, byte ptr [esi+0xC1]
    SetLow8(c.eax, ((c.edx & 0xFF) == 0) ? 1u : 0u);  // 0031F243 setz al
    W8(c.esi + 0xC1u, uint8_t((c.eax & 0xFF)));  // 0031F246 mov byte ptr [esi+0xC1], al
    ua = (c.eax & 0xFF);
    c.eax = 0x82C550u;  // 0031F24E mov eax, 0x82C550
    if (ua == 0) {  // 0031F253 jnz 0x0031F25A
        c.eax = 0x82C540u;  // 0031F255 mov eax, 0x82C540
    }
    c.ecx = R32(c.esi + 0x4Cu);  // 0031F25A mov ecx, [esi+0x4C]
    goto loc_0031F281;  // 0031F25D jmp 0x0031F281
loc_0031F25F:
    SetLow8(c.edx, uint32_t(R8(c.esi + 0xC2u)));  // 0031F25F mov dl, byte ptr [esi+0xC2]
    SetLow8(c.eax, ((c.edx & 0xFF) == 0) ? 1u : 0u);  // 0031F267 setz al
    W8(c.esi + 0xC2u, uint8_t((c.eax & 0xFF)));  // 0031F26A mov byte ptr [esi+0xC2], al
    ua = (c.eax & 0xFF);
    c.eax = 0x82C550u;  // 0031F272 mov eax, 0x82C550
    if (ua == 0) {  // 0031F277 jnz 0x0031F27E
        c.eax = 0x82C540u;  // 0031F279 mov eax, 0x82C540
    }
    c.ecx = R32(c.esi + 0x50u);  // 0031F27E mov ecx, [esi+0x50]
loc_0031F281:
    c.edx = R32(c.ecx);  // 0031F281 mov edx, [ecx]
    Push(c, c.eax);  // 0031F283 push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x0031F287);  // 0031F284 call [edx+0x6C]
loc_0031F287:
    c.eax = R32(c.esi);  // 0031F287 mov eax, [esi]
    c.ecx = c.esi;  // 0031F289 mov ecx, esi
    CallAt(c, R32(c.eax + 0x10u), 0x0031F28E);  // 0031F28B call [eax+0x10]
loc_0031F28E:
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x22u)));  // 0031F28E mov ax, word ptr [esi+0x22]
    if ((c.eax & 0xFFFF) == 0x2u) goto loc_0031F331;  // 0031F296 jz 0x0031F331
    if ((c.eax & 0xFFFF) == 0x3u) goto loc_0031F331;  // 0031F2A0 jz 0x0031F331
    if ((c.eax & 0xFFFF) == 0x6u) goto loc_0031F331;  // 0031F2AA jz 0x0031F331
    ua = (c.eax & 0xFFFF); ub = 0x4u;
    c.ecx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0031F2B4 movsx ecx, ax
    W32(c.esi + 0xB0u, c.ecx);  // 0031F2B7 mov [esi+0xB0], ecx
    if (ua == ub) goto loc_0031F2DC;  // 0031F2BD jz 0x0031F2DC
    if ((c.eax & 0xFFFF) == 0x5u) goto loc_0031F2DC;  // 0031F2C3 jz 0x0031F2DC
    if ((c.eax & 0xFFFF) == 0x7u) goto loc_0031F2D7;  // 0031F2C9 jz 0x0031F2D7
    if ((c.eax & 0xFFFF) == 0x8u) goto loc_0031F2D7;  // 0031F2CF jz 0x0031F2D7
    if ((c.eax & 0xFFFF) != 0x9u) goto loc_0031F2E5;  // 0031F2D5 jnz 0x0031F2E5
loc_0031F2D7:
    c.ecx = c.ecx + 0xFFFFFFFDu;  // 0031F2D7 add ecx, 0xFFFFFFFD
    goto loc_0031F2DF;  // 0031F2DA jmp 0x0031F2DF
loc_0031F2DC:
    c.ecx = c.ecx + 0xFFFFFFFEu;  // 0031F2DC add ecx, 0xFFFFFFFE
loc_0031F2DF:
    W32(c.esi + 0xB0u, c.ecx);  // 0031F2DF mov [esi+0xB0], ecx
loc_0031F2E5:
    c.ecx = R32(c.esi + 0xB0u);  // 0031F2E5 mov ecx, [esi+0xB0]
    LoadSS(c, 0, R32(0x83EBF8u));  // 0031F2EB movss xmm0, dword ptr [0x0083EBF8]
    c.eax = 0u;  // 0031F2F3 xor eax, eax
    SetLow8(c.eax, ((c.ebx & 0xFF) != 0) ? 1u : 0u);  // 0031F2F7 setnz al
    W32(c.esi + 0xB8u, c.xmm[0].u[0]);  // 0031F2FA movss [esi+0xB8], xmm0
    c.edx = c.eax + c.ecx * 2;  // 0031F302 lea edx, [eax+ecx*2]
    c.ecx = R32(c.esi + c.edx * 4 + 0x54u);  // 0031F305 mov ecx, [esi+edx*4+0x54]
    ua = c.ecx;
    c.eax = c.esi + c.edx * 4 + 0x54u;  // 0031F30B lea eax, [esi+edx*4+0x54]
    if (ua == 0) goto loc_0031F331;  // 0031F30F jz 0x0031F331
    c.eax = R32(c.eax);  // 0031F311 mov eax, [eax]
    c.edx = R32(c.eax);  // 0031F313 mov edx, [eax]
    SetLow8(c.ecx, 0xFFu);  // 0031F315 mov cl, 0xFF
    W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0031F317 mov byte ptr [esp+0x04], cl
    W8(c.esp + 0x5u, uint8_t((c.ecx & 0xFF)));  // 0031F31B mov byte ptr [esp+0x05], cl
    W8(c.esp + 0x6u, uint8_t((c.ecx & 0xFF)));  // 0031F31F mov byte ptr [esp+0x06], cl
    W8(c.esp + 0x7u, uint8_t((c.ecx & 0xFF)));  // 0031F323 mov byte ptr [esp+0x07], cl
    c.ecx = R32(c.esp + 0x4u);  // 0031F327 mov ecx, [esp+0x04]
    Push(c, c.ecx);  // 0031F32B push ecx
    c.ecx = c.eax;  // 0031F32C mov ecx, eax
    CallAt(c, R32(c.edx + 0x70u), 0x0031F331);  // 0031F32E call [edx+0x70]
loc_0031F331:
    CallAt(c, 0x0030E4C0, 0x0031F336);  // 0031F331 call 0x0030E4C0
loc_0031F336:
    c.esi = Pop(c);  // 0031F336 pop esi
    c.ecx = Pop(c);  // 0031F337 pop ecx
    return Ret(c);  // 0031F338 ret
}

// InGameScreens_Construct (00331680): constructs the in-game screens
void InGameScreens_Construct(X86Context& c) {
    Push(c, c.ebx);  // 00331680 push ebx
    Push(c, c.ebp);  // 00331681 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00331682 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00331686 push esi
    Push(c, c.edi);  // 00331687 push edi
    c.ebx = 0u;  // 00331688 xor ebx, ebx
    Push(c, c.ebx);  // 0033168A push ebx
    c.eax = 0x9u;  // 0033168B mov eax, 0x09
    c.esi = c.ebp;  // 00331690 mov esi, ebp
    CallAt(c, 0x003147D0, 0x00331697);  // 00331692 call 0x003147D0
    Push(c, 0x44u);  // 00331697 push 0x44
    W32(c.ebp, 0x8286CCu);  // 00331699 mov dword ptr [ebp], 0x8286CC
    CallAt(c, 0x00042C10, 0x003316A5);  // 003316A0 call 0x00042C10
    c.esi = c.eax;  // 003316A5 mov esi, eax
    c.esp = c.esp + 0x4u;  // 003316A7 add esp, 0x04
    if (c.esi != c.ebx) {  // 003316AC jz 0x003316DE
        Push(c, c.ebx);  // 003316AE push ebx
        Push(c, 0x8u);  // 003316AF push 0x08
        Push(c, 0xF0u);  // 003316B1 push 0xF0
        Push(c, 0x140u);  // 003316B6 push 0x140
        Push(c, c.ebp);  // 003316BB push ebp
        c.edi = 0x5u;  // 003316BC mov edi, 0x05
        CallAt(c, 0x00315210, 0x003316C6);  // 003316C1 call 0x00315210
        W16(c.esi + 0x2Au, uint16_t(uint32_t(R16(c.esi + 0x2Au)) | 0x180u));  // 003316C6 or word ptr [esi+0x2A], 0x180
        W32(c.esi, 0x8289F8u);  // 003316CC mov dword ptr [esi], 0x8289F8
        W8(c.esi + 0x33u, uint8_t((c.ebx & 0xFF)));  // 003316D2 mov byte ptr [esi+0x33], bl
        W32(c.esi + 0x34u, c.ebx);  // 003316D5 mov [esi+0x34], ebx
        W8(c.esi + 0x40u, uint8_t(0x1u));  // 003316D8 mov byte ptr [esi+0x40], 0x01
        goto loc_003316E0;  // 003316DC jmp 0x003316E0
    }
    c.esi = 0u;  // 003316DE xor esi, esi
loc_003316E0:
    c.eax = R32(c.ebp + 0x14u);  // 003316E0 mov eax, [ebp+0x14]
    c.ecx = R32(c.ebp + 0x4u);  // 003316E3 mov ecx, [ebp+0x04]
    W32(c.ecx + c.eax * 4, c.esi);  // 003316E6 mov [ecx+eax*4], esi
    c.esi = R32(c.ebp + 0x14u);  // 003316E9 mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 003316EC inc esi
    Push(c, 0xC4u);  // 003316ED push 0xC4
    W32(c.ebp + 0x14u, c.esi);  // 003316F2 mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x003316FA);  // 003316F5 call 0x00042C10
    c.ecx = c.eax;  // 003316FA mov ecx, eax
    c.esp = c.esp + 0x4u;  // 003316FC add esp, 0x04
    if (c.ecx != c.ebx) {  // 00331701 jz 0x0033170C
        c.eax = c.ebp;  // 00331703 mov eax, ebp
        CallAt(c, 0x003315E0, 0x0033170A);  // 00331705 call 0x003315E0
        goto loc_0033170E;  // 0033170A jmp 0x0033170E
    }
    c.eax = 0u;  // 0033170C xor eax, eax
loc_0033170E:
    c.edx = R32(c.ebp + 0x14u);  // 0033170E mov edx, [ebp+0x14]
    c.ecx = R32(c.ebp + 0x4u);  // 00331711 mov ecx, [ebp+0x04]
    W32(c.ecx + c.edx * 4, c.eax);  // 00331714 mov [ecx+edx*4], eax
    c.esi = R32(c.ebp + 0x14u);  // 00331717 mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 0033171A inc esi
    Push(c, 0x110u);  // 0033171B push 0x110
    W32(c.ebp + 0x14u, c.esi);  // 00331720 mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x00331728);  // 00331723 call 0x00042C10
    c.esi = c.eax;  // 00331728 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0033172A add esp, 0x04
    if (c.esi != c.ebx) {  // 0033172F jz 0x0033175E
        Push(c, c.ebx);  // 00331731 push ebx
        Push(c, 0x8u);  // 00331732 push 0x08
        Push(c, 0xF0u);  // 00331734 push 0xF0
        Push(c, 0x140u);  // 00331739 push 0x140
        Push(c, c.ebp);  // 0033173E push ebp
        c.edi = 0u;  // 0033173F xor edi, edi
        CallAt(c, 0x00315210, 0x00331746);  // 00331741 call 0x00315210
        W32(c.esi, 0x829180u);  // 00331746 mov dword ptr [esi], 0x829180
        W8(c.esi + 0x33u, uint8_t((c.ebx & 0xFF)));  // 0033174C mov byte ptr [esi+0x33], bl
        W32(c.esi + 0x34u, c.ebx);  // 0033174F mov [esi+0x34], ebx
        W8(c.esi + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00331752 mov byte ptr [esi+0x38], bl
        W32(c.esi + 0x44u, 0xFFFFFFFFu);  // 00331755 mov dword ptr [esi+0x44], 0xFFFFFFFF
        goto loc_00331760;  // 0033175C jmp 0x00331760
    }
    c.esi = 0u;  // 0033175E xor esi, esi
loc_00331760:
    c.edx = R32(c.ebp + 0x14u);  // 00331760 mov edx, [ebp+0x14]
    c.eax = R32(c.ebp + 0x4u);  // 00331763 mov eax, [ebp+0x04]
    W32(c.eax + c.edx * 4, c.esi);  // 00331766 mov [eax+edx*4], esi
    c.esi = R32(c.ebp + 0x14u);  // 00331769 mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 0033176C inc esi
    Push(c, 0x128u);  // 0033176D push 0x128
    W32(c.ebp + 0x14u, c.esi);  // 00331772 mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x0033177A);  // 00331775 call 0x00042C10
    c.esi = c.eax;  // 0033177A mov esi, eax
    c.esp = c.esp + 0x4u;  // 0033177C add esp, 0x04
    if (c.esi != c.ebx) {  // 00331781 jz 0x003317B0
        Push(c, c.ebx);  // 00331783 push ebx
        Push(c, 0x8u);  // 00331784 push 0x08
        Push(c, 0xF0u);  // 00331786 push 0xF0
        Push(c, 0x140u);  // 0033178B push 0x140
        Push(c, c.ebp);  // 00331790 push ebp
        c.edi = 0u;  // 00331791 xor edi, edi
        CallAt(c, 0x00315210, 0x00331798);  // 00331793 call 0x00315210
        W32(c.esi, 0x82A1F8u);  // 00331798 mov dword ptr [esi], 0x82A1F8
        W8(c.esi + 0x33u, uint8_t((c.ebx & 0xFF)));  // 0033179E mov byte ptr [esi+0x33], bl
        W32(c.esi + 0x34u, c.ebx);  // 003317A1 mov [esi+0x34], ebx
        W8(c.esi + 0x38u, uint8_t((c.ebx & 0xFF)));  // 003317A4 mov byte ptr [esi+0x38], bl
        W32(c.esi + 0x44u, 0xFFFFFFFFu);  // 003317A7 mov dword ptr [esi+0x44], 0xFFFFFFFF
        goto loc_003317B2;  // 003317AE jmp 0x003317B2
    }
    c.esi = 0u;  // 003317B0 xor esi, esi
loc_003317B2:
    c.ecx = R32(c.ebp + 0x14u);  // 003317B2 mov ecx, [ebp+0x14]
    c.edx = R32(c.ebp + 0x4u);  // 003317B5 mov edx, [ebp+0x04]
    W32(c.edx + c.ecx * 4, c.esi);  // 003317B8 mov [edx+ecx*4], esi
    c.esi = R32(c.ebp + 0x14u);  // 003317BB mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 003317BE inc esi
    Push(c, 0xACu);  // 003317BF push 0xAC
    W32(c.ebp + 0x14u, c.esi);  // 003317C4 mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x003317CC);  // 003317C7 call 0x00042C10
    c.esi = c.eax;  // 003317CC mov esi, eax
    c.esp = c.esp + 0x4u;  // 003317CE add esp, 0x04
    if (c.esi != c.ebx) {  // 003317D3 jz 0x00331802
        Push(c, c.ebx);  // 003317D5 push ebx
        Push(c, 0x8u);  // 003317D6 push 0x08
        Push(c, 0xF0u);  // 003317D8 push 0xF0
        Push(c, 0x140u);  // 003317DD push 0x140
        Push(c, c.ebp);  // 003317E2 push ebp
        c.edi = 0u;  // 003317E3 xor edi, edi
        CallAt(c, 0x00315210, 0x003317EA);  // 003317E5 call 0x00315210
        W32(c.esi, 0x828718u);  // 003317EA mov dword ptr [esi], 0x828718
        W8(c.esi + 0x33u, uint8_t((c.ebx & 0xFF)));  // 003317F0 mov byte ptr [esi+0x33], bl
        W32(c.esi + 0x34u, c.ebx);  // 003317F3 mov [esi+0x34], ebx
        W8(c.esi + 0x38u, uint8_t((c.ebx & 0xFF)));  // 003317F6 mov byte ptr [esi+0x38], bl
        W32(c.esi + 0x44u, 0xFFFFFFFFu);  // 003317F9 mov dword ptr [esi+0x44], 0xFFFFFFFF
        goto loc_00331804;  // 00331800 jmp 0x00331804
    }
    c.esi = 0u;  // 00331802 xor esi, esi
loc_00331804:
    c.eax = R32(c.ebp + 0x14u);  // 00331804 mov eax, [ebp+0x14]
    c.ecx = R32(c.ebp + 0x4u);  // 00331807 mov ecx, [ebp+0x04]
    W32(c.ecx + c.eax * 4, c.esi);  // 0033180A mov [ecx+eax*4], esi
    c.esi = R32(c.ebp + 0x14u);  // 0033180D mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 00331810 inc esi
    Push(c, 0x5Cu);  // 00331811 push 0x5C
    W32(c.ebp + 0x14u, c.esi);  // 00331813 mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x0033181B);  // 00331816 call 0x00042C10
    c.esi = c.eax;  // 0033181B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0033181D add esp, 0x04
    if (c.esi != c.ebx) {  // 00331822 jz 0x00331850
        Push(c, c.ebx);  // 00331824 push ebx
        Push(c, 0x8u);  // 00331825 push 0x08
        Push(c, 0xF0u);  // 00331827 push 0xF0
        Push(c, 0x140u);  // 0033182C push 0x140
        Push(c, c.ebp);  // 00331831 push ebp
        c.edi = 0u;  // 00331832 xor edi, edi
        CallAt(c, 0x00315210, 0x00331839);  // 00331834 call 0x00315210
        W32(c.esi, 0x8295A0u);  // 00331839 mov dword ptr [esi], 0x8295A0
        W8(c.esi + 0x33u, uint8_t((c.ebx & 0xFF)));  // 0033183F mov byte ptr [esi+0x33], bl
        W32(c.esi + 0x34u, c.ebx);  // 00331842 mov [esi+0x34], ebx
        W8(c.esi + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00331845 mov byte ptr [esi+0x38], bl
        W32(c.esi + 0x3Cu, c.ebx);  // 00331848 mov [esi+0x3C], ebx
        W32(c.esi + 0x40u, c.ebx);  // 0033184B mov [esi+0x40], ebx
        goto loc_00331852;  // 0033184E jmp 0x00331852
    }
    c.esi = 0u;  // 00331850 xor esi, esi
loc_00331852:
    c.edx = R32(c.ebp + 0x14u);  // 00331852 mov edx, [ebp+0x14]
    c.eax = R32(c.ebp + 0x4u);  // 00331855 mov eax, [ebp+0x04]
    W32(c.eax + c.edx * 4, c.esi);  // 00331858 mov [eax+edx*4], esi
    c.esi = R32(c.ebp + 0x14u);  // 0033185B mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 0033185E inc esi
    Push(c, 0xC4u);  // 0033185F push 0xC4
    W32(c.ebp + 0x14u, c.esi);  // 00331864 mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x0033186C);  // 00331867 call 0x00042C10
    c.ecx = c.eax;  // 0033186C mov ecx, eax
    c.esp = c.esp + 0x4u;  // 0033186E add esp, 0x04
    if (c.ecx != c.ebx) {  // 00331873 jz 0x0033187E
        c.eax = c.ebp;  // 00331875 mov eax, ebp
        CallAt(c, 0x00330820, 0x0033187C);  // 00331877 call 0x00330820
        goto loc_00331880;  // 0033187C jmp 0x00331880
    }
    c.eax = 0u;  // 0033187E xor eax, eax
loc_00331880:
    c.ecx = R32(c.ebp + 0x14u);  // 00331880 mov ecx, [ebp+0x14]
    c.edx = R32(c.ebp + 0x4u);  // 00331883 mov edx, [ebp+0x04]
    W32(c.edx + c.ecx * 4, c.eax);  // 00331886 mov [edx+ecx*4], eax
    c.esi = R32(c.ebp + 0x14u);  // 00331889 mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 0033188C inc esi
    Push(c, 0x88u);  // 0033188D push 0x88
    W32(c.ebp + 0x14u, c.esi);  // 00331892 mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x0033189A);  // 00331895 call 0x00042C10
    c.ecx = c.eax;  // 0033189A mov ecx, eax
    c.esp = c.esp + 0x4u;  // 0033189C add esp, 0x04
    if (c.ecx != c.ebx) {  // 003318A1 jz 0x003318AC
        c.eax = c.ebp;  // 003318A3 mov eax, ebp
        CallAt(c, 0x00330730, 0x003318AA);  // 003318A5 call 0x00330730
        goto loc_003318AE;  // 003318AA jmp 0x003318AE
    }
    c.eax = 0u;  // 003318AC xor eax, eax
loc_003318AE:
    c.ecx = R32(c.ebp + 0x14u);  // 003318AE mov ecx, [ebp+0x14]
    c.edx = R32(c.ebp + 0x4u);  // 003318B1 mov edx, [ebp+0x04]
    W32(c.edx + c.ecx * 4, c.eax);  // 003318B4 mov [edx+ecx*4], eax
    c.esi = R32(c.ebp + 0x14u);  // 003318B7 mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 003318BA inc esi
    Push(c, 0x4Cu);  // 003318BB push 0x4C
    W32(c.ebp + 0x14u, c.esi);  // 003318BD mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x003318C5);  // 003318C0 call 0x00042C10
    c.ecx = c.eax;  // 003318C5 mov ecx, eax
    c.esp = c.esp + 0x4u;  // 003318C7 add esp, 0x04
    if (c.ecx != c.ebx) {  // 003318CC jz 0x003318D7
        c.eax = c.ebp;  // 003318CE mov eax, ebp
        CallAt(c, 0x00223E80, 0x003318D5);  // 003318D0 call 0x00223E80
        goto loc_003318D9;  // 003318D5 jmp 0x003318D9
    }
    c.eax = 0u;  // 003318D7 xor eax, eax
loc_003318D9:
    c.ecx = R32(c.ebp + 0x14u);  // 003318D9 mov ecx, [ebp+0x14]
    c.edx = R32(c.ebp + 0x4u);  // 003318DC mov edx, [ebp+0x04]
    W32(c.edx + c.ecx * 4, c.eax);  // 003318DF mov [edx+ecx*4], eax
    c.ecx = R32(c.ebp + 0x14u);  // 003318E2 mov ecx, [ebp+0x14]
    c.eax = R32(c.ebp);  // 003318E5 mov eax, [ebp]
    c.ecx = c.ecx + 1u;  // 003318E8 inc ecx
    W32(c.ebp + 0x14u, c.ecx);  // 003318E9 mov [ebp+0x14], ecx
    c.ecx = c.ebp;  // 003318EC mov ecx, ebp
    CallAt(c, R32(c.eax + 0x18u), 0x003318F1);  // 003318EE call [eax+0x18]
    c.eax = R32(c.ebp + 0x14u);  // 003318F1 mov eax, [ebp+0x14]
    c.esi = 0u;  // 003318F4 xor esi, esi
    if (int32_t(c.eax) <= int32_t(c.ebx)) goto loc_00331913;  // 003318F8 jle 0x00331913
    // 003318FA lea ebx, [ebx] (filler)
loc_00331900:
    c.ecx = R32(c.ebp + 0x4u);  // 00331900 mov ecx, [ebp+0x04]
    c.ecx = R32(c.ecx + c.esi * 4);  // 00331903 mov ecx, [ecx+esi*4]
    c.edx = R32(c.ecx);  // 00331906 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x1Cu), 0x0033190B);  // 00331908 call [edx+0x1C]
    c.eax = R32(c.ebp + 0x14u);  // 0033190B mov eax, [ebp+0x14]
    c.esi = c.esi + 1u;  // 0033190E inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_00331900;  // 00331911 jl 0x00331900
loc_00331913:
    c.edi = Pop(c);  // 00331913 pop edi
    c.esi = Pop(c);  // 00331914 pop esi
    c.eax = c.ebp;  // 00331915 mov eax, ebp
    c.ebp = Pop(c);  // 00331917 pop ebp
    c.ebx = Pop(c);  // 00331918 pop ebx
    return Ret(c, 0x4);  // 00331919 ret 0x04
}

// UI_ShowDialog (003319E0): shows a dialog
void UI_ShowDialog(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 003319E0 push ecx
    Push(c, c.ebx);  // 003319E1 push ebx
    c.ebx = R32(0x95F5D8u);  // 003319E2 mov ebx, [0x0095F5D8]
    Push(c, c.ebp);  // 003319E8 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 003319E9 mov ebp, [esp+0x10]
    Push(c, c.esi);  // 003319ED push esi
    c.esi = c.eax;  // 003319EE mov esi, eax
    ua = c.esi;
    Push(c, c.edi);  // 003319F2 push edi
    c.edi = c.esi;  // 003319F3 mov edi, esi
    if (ua == 0) goto loc_00331A14;  // 003319F5 jz 0x00331A14
    CallAt(c, 0x00024440, 0x003319FC);  // 003319F7 call 0x00024440
    Push(c, c.eax);  // 003319FC push eax
    c.eax = c.ebx;  // 003319FD mov eax, ebx
    CallAt(c, 0x002984F0, 0x00331A04);  // 003319FF call 0x002984F0
    if (c.eax == 0) goto loc_00331A14;  // 00331A06 jz 0x00331A14
    c.edi = R32(c.eax + 0x8u);  // 00331A08 mov edi, [eax+0x08]
    if (c.edi != 0) goto loc_00331A14;  // 00331A0D jnz 0x00331A14
    c.edi = 0x8379B4u;  // 00331A0F mov edi, 0x8379B4
loc_00331A14:
    Push(c, c.edi);  // 00331A14 push edi
    c.ecx = c.esp + 0x1Cu;  // 00331A15 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00331A1E);  // 00331A19 call 0x0011EB50
    Push(c, 0x82DFEBu);  // 00331A1E push 0x82DFEB
    c.ecx = c.esp + 0x14u;  // 00331A23 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00331A2C);  // 00331A27 call 0x0011EB50
    c.eax = R32(c.esp + 0x24u);  // 00331A2C mov eax, [esp+0x24]
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 00331A33 jz 0x00331A3F
        Push(c, c.eax);  // 00331A35 push eax
        c.ecx = c.esp + 0x14u;  // 00331A36 lea ecx, [esp+0x14]
        CallAt(c, 0x0011DD20, 0x00331A3F);  // 00331A3A call 0x0011DD20
    }
    c.eax = R32(c.esp + 0x18u);  // 00331A3F mov eax, [esp+0x18]
    if (c.eax == 0) goto loc_00331AA3;  // 00331A45 jz 0x00331AA3
    c.eax = uint32_t(R16(c.eax + 0x2u));  // 00331A47 movzx eax, word ptr [eax+0x02]
    if (c.eax == 0) goto loc_00331AA3;  // 00331A4D jz 0x00331AA3
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x28u)));  // 00331A4F mov dl, byte ptr [esp+0x28]
    c.ecx = c.ebp;  // 00331A53 mov ecx, ebp
    CallAt(c, 0x0032DEC0, 0x00331A5A);  // 00331A55 call 0x0032DEC0
    Push(c, c.ecx);  // 00331A5A push ecx
    c.eax = c.esp + 0x14u;  // 00331A5B lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00331A5F mov ecx, esp
    Push(c, c.eax);  // 00331A61 push eax
    CallAt(c, 0x0011D5E0, 0x00331A67);  // 00331A62 call 0x0011D5E0
    Push(c, c.ecx);  // 00331A67 push ecx
    c.edx = c.esp + 0x20u;  // 00331A68 lea edx, [esp+0x20]
    c.ecx = c.esp;  // 00331A6C mov ecx, esp
    Push(c, c.edx);  // 00331A6E push edx
    CallAt(c, 0x0011D5E0, 0x00331A74);  // 00331A6F call 0x0011D5E0
    c.esi = R32(c.ebp + 0x1Cu);  // 00331A74 mov esi, [ebp+0x1C]
    CallAt(c, 0x00313F20, 0x00331A7C);  // 00331A77 call 0x00313F20
    c.ecx = R32(c.ebp + 0xCu);  // 00331A7C mov ecx, [ebp+0x0C]
    c.eax = 0u;  // 00331A7F xor eax, eax
    ua = c.ecx;
    c.ecx = R32(c.ebp + 0x4u);  // 00331A83 mov ecx, [ebp+0x04]
    SetLow8(c.eax, (ua != 0) ? 1u : 0u);  // 00331A86 setnz al
    Push(c, c.ecx);  // 00331A89 push ecx
    c.edx = c.esp + 0x14u;  // 00331A8A lea edx, [esp+0x14]
    c.edi = R32(c.ecx + c.eax * 4);  // 00331A8E mov edi, [ecx+eax*4]
    c.ecx = c.esp;  // 00331A91 mov ecx, esp
    Push(c, c.edx);  // 00331A93 push edx
    CallAt(c, 0x0011D5E0, 0x00331A99);  // 00331A94 call 0x0011D5E0
    Push(c, c.ecx);  // 00331A99 push ecx
    c.eax = c.esp + 0x20u;  // 00331A9A lea eax, [esp+0x20]
    c.ecx = c.esp;  // 00331A9E mov ecx, esp
    Push(c, c.eax);  // 00331AA0 push eax
    goto loc_00331AFF;  // 00331AA1 jmp 0x00331AFF
loc_00331AA3:
    Push(c, c.esi);  // 00331AA3 push esi
    c.ecx = c.esp + 0x1Cu;  // 00331AA4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011DD20, 0x00331AAD);  // 00331AA8 call 0x0011DD20
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x28u)));  // 00331AAD mov dl, byte ptr [esp+0x28]
    c.ecx = c.ebp;  // 00331AB1 mov ecx, ebp
    CallAt(c, 0x0032DEC0, 0x00331AB8);  // 00331AB3 call 0x0032DEC0
    Push(c, c.ecx);  // 00331AB8 push ecx
    c.edx = c.esp + 0x14u;  // 00331AB9 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00331ABD mov ecx, esp
    Push(c, c.edx);  // 00331ABF push edx
    CallAt(c, 0x0011D5E0, 0x00331AC5);  // 00331AC0 call 0x0011D5E0
    Push(c, c.ecx);  // 00331AC5 push ecx
    c.eax = c.esp + 0x20u;  // 00331AC6 lea eax, [esp+0x20]
    c.ecx = c.esp;  // 00331ACA mov ecx, esp
    Push(c, c.eax);  // 00331ACC push eax
    CallAt(c, 0x0011D5E0, 0x00331AD2);  // 00331ACD call 0x0011D5E0
    c.esi = R32(c.ebp + 0x1Cu);  // 00331AD2 mov esi, [ebp+0x1C]
    CallAt(c, 0x00313F20, 0x00331ADA);  // 00331AD5 call 0x00313F20
    c.edi = R32(c.ebp + 0xCu);  // 00331ADA mov edi, [ebp+0x0C]
    c.edx = R32(c.ebp + 0x4u);  // 00331ADD mov edx, [ebp+0x04]
    c.ecx = 0u;  // 00331AE0 xor ecx, ecx
    SetLow8(c.ecx, (c.edi != 0) ? 1u : 0u);  // 00331AE4 setnz cl
    c.eax = c.esp + 0x10u;  // 00331AE7 lea eax, [esp+0x10]
    c.edi = R32(c.edx + c.ecx * 4);  // 00331AEB mov edi, [edx+ecx*4]
    Push(c, c.ecx);  // 00331AEE push ecx
    c.ecx = c.esp;  // 00331AEF mov ecx, esp
    Push(c, c.eax);  // 00331AF1 push eax
    CallAt(c, 0x0011D5E0, 0x00331AF7);  // 00331AF2 call 0x0011D5E0
    Push(c, c.ecx);  // 00331AF7 push ecx
    c.edx = c.esp + 0x20u;  // 00331AF8 lea edx, [esp+0x20]
    c.ecx = c.esp;  // 00331AFC mov ecx, esp
    Push(c, c.edx);  // 00331AFE push edx
loc_00331AFF:
    CallAt(c, 0x0011D5E0, 0x00331B04);  // 00331AFF call 0x0011D5E0
    CallAt(c, 0x0030E6F0, 0x00331B09);  // 00331B04 call 0x0030E6F0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Cu)));  // 00331B09 mov al, byte ptr [esp+0x1C]
    if ((c.eax & 0xFF) != 0) {  // 00331B0F jz 0x00331B63
        c.ebx = R32(c.ebp + 0xCu);  // 00331B11 mov ebx, [ebp+0x0C]
        c.ecx = R32(c.ebp + 0x4u);  // 00331B14 mov ecx, [ebp+0x04]
        c.eax = 0u;  // 00331B17 xor eax, eax
        SetLow8(c.eax, (c.ebx != 0) ? 1u : 0u);  // 00331B1B setnz al
        Push(c, 0x82C9ECu);  // 00331B1E push 0x82C9EC
        c.esi = R32(c.ecx + c.eax * 4);  // 00331B23 mov esi, [ecx+eax*4]
        c.edx = R32(c.esi + 0x34u);  // 00331B26 mov edx, [esi+0x34]
        c.eax = R32(c.esi + 0x4u);  // 00331B29 mov eax, [esi+0x04]
        c.ecx = R32(c.eax + c.edx * 4);  // 00331B2C mov ecx, [eax+edx*4]
        c.edx = R32(c.ecx);  // 00331B2F mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x30u), 0x00331B34);  // 00331B31 call [edx+0x30]
        c.eax = R32(c.esi + 0x34u);  // 00331B34 mov eax, [esi+0x34]
        W32(c.esi + c.eax * 4 + 0x38u, 0x313DC0u);  // 00331B37 mov dword ptr [esi+eax*4+0x38], 0x313DC0
        c.ecx = R32(c.esi + 0x34u);  // 00331B3F mov ecx, [esi+0x34]
        c.edx = R32(c.esi + 0x4u);  // 00331B42 mov edx, [esi+0x04]
        c.ecx = R32(c.edx + c.ecx * 4);  // 00331B45 mov ecx, [edx+ecx*4]
        c.eax = R32(c.ecx);  // 00331B48 mov eax, [ecx]
        Push(c, 0x0u);  // 00331B4A push 0x00
        CallAt(c, R32(c.eax + 0x20u), 0x00331B4F);  // 00331B4C call [eax+0x20]
        W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00331B4F inc [esi+0x34]
        c.eax = R32(c.ebp + 0xCu);  // 00331B52 mov eax, [ebp+0x0C]
        c.ecx = 0u;  // 00331B55 xor ecx, ecx
        SetLow8(c.ecx, (c.eax != 0) ? 1u : 0u);  // 00331B59 setnz cl
        SetLow8(c.eax, 0x1u);  // 00331B5C mov al, 0x01
        goto loc_00331BFD;  // 00331B5E jmp 0x00331BFD
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x20u)));  // 00331B63 mov al, byte ptr [esp+0x20]
    if ((c.eax & 0xFF) == 0) goto loc_00331C08;  // 00331B69 jz 0x00331C08
    c.ebx = R32(c.ebp + 0xCu);  // 00331B6F mov ebx, [ebp+0x0C]
    c.ecx = R32(c.ebp + 0x4u);  // 00331B72 mov ecx, [ebp+0x04]
    c.eax = 0u;  // 00331B75 xor eax, eax
    SetLow8(c.eax, (c.ebx != 0) ? 1u : 0u);  // 00331B79 setnz al
    Push(c, 0x82C9D8u);  // 00331B7C push 0x82C9D8
    c.esi = R32(c.ecx + c.eax * 4);  // 00331B81 mov esi, [ecx+eax*4]
    c.edx = R32(c.esi + 0x34u);  // 00331B84 mov edx, [esi+0x34]
    c.eax = R32(c.esi + 0x4u);  // 00331B87 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + c.edx * 4);  // 00331B8A mov ecx, [eax+edx*4]
    c.edx = R32(c.ecx);  // 00331B8D mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x00331B92);  // 00331B8F call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00331B92 mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x313DC0u);  // 00331B95 mov dword ptr [esi+eax*4+0x38], 0x313DC0
    c.ecx = R32(c.esi + 0x34u);  // 00331B9D mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00331BA0 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00331BA3 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00331BA6 mov eax, [ecx]
    Push(c, 0x0u);  // 00331BA8 push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00331BAD);  // 00331BAA call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00331BAD inc [esi+0x34]
    c.ebx = R32(c.ebp + 0xCu);  // 00331BB0 mov ebx, [ebp+0x0C]
    c.edx = R32(c.ebp + 0x4u);  // 00331BB3 mov edx, [ebp+0x04]
    c.ecx = 0u;  // 00331BB6 xor ecx, ecx
    SetLow8(c.ecx, (c.ebx != 0) ? 1u : 0u);  // 00331BBA setnz cl
    Push(c, 0x82C9C4u);  // 00331BBD push 0x82C9C4
    c.esi = R32(c.edx + c.ecx * 4);  // 00331BC2 mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00331BC5 mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 00331BC8 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00331BCB mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00331BCE mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x00331BD3);  // 00331BD0 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00331BD3 mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x313DB0u);  // 00331BD6 mov dword ptr [esi+eax*4+0x38], 0x313DB0
    c.ecx = R32(c.esi + 0x34u);  // 00331BDE mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00331BE1 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00331BE4 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00331BE7 mov eax, [ecx]
    Push(c, 0x0u);  // 00331BE9 push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00331BEE);  // 00331BEB call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00331BEE inc [esi+0x34]
    c.eax = R32(c.ebp + 0xCu);  // 00331BF1 mov eax, [ebp+0x0C]
    c.ecx = 0u;  // 00331BF4 xor ecx, ecx
    SetLow8(c.ecx, (c.eax != 0) ? 1u : 0u);  // 00331BF8 setnz cl
    SetLow8(c.eax, 0u);  // 00331BFB xor al, al
loc_00331BFD:
    c.edx = R32(c.ebp + 0x4u);  // 00331BFD mov edx, [ebp+0x04]
    c.edi = R32(c.edx + c.ecx * 4);  // 00331C00 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00331C08);  // 00331C03 call 0x0031F4B0
loc_00331C08:
    c.ecx = c.esp + 0x10u;  // 00331C08 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x00331C11);  // 00331C0C call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00331C11 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x00331C1A);  // 00331C15 call 0x0011D640
    c.edi = Pop(c);  // 00331C1A pop edi
    c.esi = Pop(c);  // 00331C1B pop esi
    c.ebp = Pop(c);  // 00331C1C pop ebp
    c.ebx = Pop(c);  // 00331C1D pop ebx
    c.ecx = Pop(c);  // 00331C1E pop ecx
    return Ret(c, 0x14);  // 00331C1F ret 0x14
}
}  // namespace decomp

DECOMP_FUNC(0031F050) { decomp::AdvancedOptionsMenu_ToggleSelected(ctx); }
DECOMP_FUNC(00331680) { decomp::InGameScreens_Construct(ctx); }
DECOMP_FUNC(003319E0) { decomp::UI_ShowDialog(ctx); }
