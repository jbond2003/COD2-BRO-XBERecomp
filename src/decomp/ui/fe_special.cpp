// ui / fe_special: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include <cmath>
#include "decomp/regs.h"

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
uint32_t UIGridMenu_Init(uint32_t self, int32_t count, uint32_t owner, uint32_t flags);
namespace {

// the usual front-end menu: count items, 320 by 240, word 8, no flags
void MenuInit(uint32_t self, uint32_t owner, int32_t count) { UIMenu_Init(self, count, owner, 0x140, 0xF0, 8, 0); }

void SetXmm0(float v) { t_ctx->xmm[0].f[0] = v, t_ctx->xmm[0].u[1] = t_ctx->xmm[0].u[2] = t_ctx->xmm[0].u[3] = 0; }
}  // namespace
uint32_t LiveMenu_Construct(uint32_t self, uint32_t owner, uint32_t vtable, uint8_t mode, bool flag);
uint32_t MainMenu_Construct(uint32_t self, uint32_t owner, uint32_t vtable);

// SpecialMaterialsMenu_Construct (5 items, vtable 0x00828ac0)
uint32_t SpecialMaterialsMenu_Construct(uint32_t self, uint32_t owner) {
    MenuInit(self, owner, 5);
    Zero32(self, {0x34, 0x38, 0x4C, 0x50, 0x54, 0x58, 0x40, 0x44, 0x48, 0x60, 0x64});
    at<uint32_t>(self, 0) = 0x00828AC0;
    at<uint8_t>(self, 0x33) = 5;
    at<uint32_t>(self, 0x5C) = 0xFFFFFFFF;
    return self;
}

// ChapterMenu_Construct (a grid of 14, vtable 0x008299f0; flag 0x80; three floats from 0x0083066c, 0x0083ec64,
// 0x00830f60)
uint32_t ChapterMenu_Construct(uint32_t self, uint32_t owner) {
    UIGridMenu_Init(self, 0x0E, owner, 0);
    at<uint8_t>(self, 0x2A) |= 0x80;
    at<float>(self, 0x19C) = g(0x0083066C);
    at<float>(self, 0x1A0) = g(0x0083EC64);
    Zero32(self, {0x38, 0x34, 0x18C, 0x190, 0x194, 0x1AC, 0x1B4});
    Zero8(self, {0x1A8, 0x1B0});
    at<uint32_t>(self, 0) = 0x008299F0;
    at<uint8_t>(self, 0x33) = 5;
    at<float>(self, 0x1A4) = g(0x00830F60);
    SetXmm0(g(0x00830F60));
    return self;
}

// SpecialConceptMenu_Construct (6 items, vtable 0x00829ed8)
uint32_t SpecialConceptMenu_Construct(uint32_t self, uint32_t owner) {
    MenuInit(self, owner, 6);
    Zero32(self, {0x34, 0x38, 0x3C, 0x128, 0x12C, 0x48, 0x4C});
    at<uint8_t>(self, 0x40) = 0;
    at<uint32_t>(self, 0) = 0x00829ED8;
    at<uint8_t>(self, 0x33) = 5;
    at<uint32_t>(self, 0x44) = 0xFFFFFFFF;
    Zero32(self, {0x130, 0x134, 0x138, 0x13C, 0x140, 0x144});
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
MENU_CTOR(00223ED0, decomp::LiveMenu_Construct(self, owner, 0x0083C7E0, 5, true))
MENU_CTOR(00331210, decomp::MainMenu_Construct(self, owner, 0x00829410))
MENU_CTOR(003305E0, decomp::SpecialMaterialsMenu_Construct(self, owner))
MENU_CTOR(00333380, decomp::ChapterMenu_Construct(self, owner))
MENU_CTOR(00330560, decomp::SpecialConceptMenu_Construct(self, owner))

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
}  // namespace
uint32_t DrawMovieFrame(uint32_t eax);
uint32_t LiveMenu_Draw(uint32_t menu, uint32_t eax);
}  // namespace

DECOMP_FUNC(00222750) {
    ctx.eax = decomp::LiveMenu_Draw(ctx.ecx, ctx.eax);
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

constexpr uint32_t kResetBindings = 0x00064660;  // nglResetDeviceBindings
constexpr uint32_t kReleaseTexture = 0x00063630; // nglReleaseTexture (cdecl)
constexpr uint32_t kCloseFile = 0x000CAC90;      // a pack file closed (cdecl)
constexpr uint32_t kAlignedFree = 0x000939B0;    // Mem_AlignedFree (cdecl)
constexpr uint32_t kRestoreSelection = 0x00314B20;  // UIMenu_RestoreSelection (ecx the menu)
constexpr uint32_t kHelpSelect = 0x0082B854;     // the help bar's text while a bonus item is looked at

constexpr uint32_t X86Context::*kEax = &X86Context::eax;
constexpr uint32_t X86Context::*kEcx = &X86Context::ecx;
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

// eax with its low byte loaded from a flag, as the game's mov al does
uint32_t WithAl(uint32_t eax, uint8_t al) { return (eax & ~0xFFu) | al; }

// a screen's helper taking the menu in eax (esi the menu too, as the game's code leaves it)
uint32_t Helper(uint32_t fn, uint32_t menu) { return CallRegs(fn, {{kEax, menu}, {kEsi, menu}}, {}); }

// a screen's helper taking the menu in esi, eax as the game's code leaves it
uint32_t HelperEsi(uint32_t fn, uint32_t menu, uint32_t eax) { return CallRegs(fn, {{kEax, eax}, {kEsi, menu}}, {}); }

// a bonus picture dropped: the bound textures reset, the texture released (the pointer cleared when clear_texture),
// the file closed and its buffer freed when one is open, the buffer pointer cleared; eax the last call's or value read
uint32_t ReleaseImage(uint32_t menu, uint32_t texture, uint32_t file, uint32_t buffer, bool clear_texture) {
    uint32_t eax = Call(kResetBindings, {});
    eax = at<uint32_t>(menu, texture);
    if (eax != 0) eax = Call(kReleaseTexture, {eax});
    eax = at<uint32_t>(menu, file);
    if (clear_texture) at<uint32_t>(menu, texture) = 0;
    if (eax != 0xFFFFFFFFu) {
        eax = Call(kCloseFile, {eax});
        eax = at<uint32_t>(menu, buffer);
        if (eax != 0) eax = Call(kAlignedFree, {eax});
    }
    at<uint32_t>(menu, buffer) = 0;
    return eax;
}

// the help bar's text set (its vtable +0x6c), eax the vtable
uint32_t SetHelp(uint32_t menu, uint32_t text) { return Method_fe_input(at<uint32_t>(menu, 0x38), 0x6C, {text}); }

// the help bar's offset set (its vtable +0x70: x, y), the vtable in edx, eax as given
uint32_t SetHelpOffset(uint32_t menu, uint32_t x, uint32_t eax) {
    return MethodEdx_fe_input(at<uint32_t>(menu, 0x38), 0x70, eax, {x, 0});
}

// the item before or after (vtable +0xb0 / +0xb4); when the selection moved, the picture loaded by load (eax the menu)
uint32_t MoveThenLoad(uint32_t menu, uint32_t slot, uint32_t load) {
    Pushed esi(t_ctx->esi);
    Pushed edi(t_ctx->edi);
    const int32_t old = Selected(menu);
    uint32_t eax = Method_fe_input(menu, slot);
    if (Selected(menu) != old) eax = Helper(load, menu);
    return eax;
}

// the special materials' third row (+0x22 == 2) pages its picture (+0x48, 0 to 2), loaded again and refreshed
uint32_t SpecialMaterialsMenu_Page(uint32_t menu, int32_t step, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    if (at<int16_t>(menu, 0x22) != 2) return eax;
    eax = at<uint32_t>(menu, 0x48);
    if (step > 0 ? int32_t(eax) >= 2 : int32_t(eax) <= 0) return eax;
    at<uint32_t>(menu, 0x48) = eax + uint32_t(step);
    Helper(0x0031A900, menu);  // FE_BonusCEMainLoadImage
    return Method_fe_input(menu, 0x10);
}

// A on a bonus item: the help bar shows the picture's text (moved 200 to the right when offset), the picture flag set,
// the picture loaded by load
uint32_t BonusMenu_ShowPicture(uint32_t menu, uint32_t flag, bool offset, uint32_t load) {
    Pushed esi(t_ctx->esi);
    uint32_t eax = SetHelp(menu, kHelpSelect);
    if (offset) eax = SetHelpOffset(menu, 0x43480000, eax);  // 200.0f
    at<uint8_t>(menu, flag) = 1;
    return Helper(load, menu);
}
}  // namespace

// the special materials' list moved, the main picture loaded again (FE_BonusCEMainLoadImage) when it changed
uint32_t SpecialMaterialsMenu_OnUp(uint32_t menu) { return MoveThenLoad(menu, 0xB0, 0x0031A900); }
uint32_t SpecialMaterialsMenu_OnDown(uint32_t menu) { return MoveThenLoad(menu, 0xB4, 0x0031A900); }
uint32_t SpecialMaterialsMenu_OnLeft(uint32_t menu, uint32_t eax) { return SpecialMaterialsMenu_Page(menu, -1, eax); }
uint32_t SpecialMaterialsMenu_OnRight(uint32_t menu, uint32_t eax) { return SpecialMaterialsMenu_Page(menu, 1, eax); }

// leaving the special materials: their picture dropped (texture +0x64 kept, file +0x5c, buffer +0x60)
uint32_t SpecialMaterialsMenu_OnLeave(uint32_t menu) {
    Pushed esi(t_ctx->esi);
    return ReleaseImage(menu, 0x64, 0x5C, 0x60, false);
}

// the special concept art moved up or down unless a picture is shown; a newly selected category starts at page 1
// (+0x130, one per category), the picture loaded (FE_BonusCELoadImage)
uint32_t SpecialConceptMenu_Move(uint32_t menu, uint32_t slot, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    eax = WithAl(eax, at<uint8_t>(menu, 0x40));
    if (eax & 0xFF) return eax;
    {
        Pushed edi(t_ctx->edi);
        const int32_t old = Selected(menu);
        Method_fe_input(menu, slot);
        eax = uint32_t(Selected(menu));
        if (int32_t(eax) == old) return eax;
    }
    const uint32_t page = menu + 0x130 + eax * 4;
    if (at<uint32_t>(page, 0) == 0) at<uint32_t>(page, 0) = 1;
    return Helper(0x0031A490, menu);
}

uint32_t SpecialConceptMenu_OnUp(uint32_t menu, uint32_t eax) { return SpecialConceptMenu_Move(menu, 0xB0, eax); }
uint32_t SpecialConceptMenu_OnDown(uint32_t menu, uint32_t eax) { return SpecialConceptMenu_Move(menu, 0xB4, eax); }

// right: the category's page forward (0x31a390, eax 1, ecx the menu), the picture loaded
uint32_t SpecialConceptMenu_OnRight(uint32_t menu, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    eax = WithAl(eax, at<uint8_t>(menu, 0x40));
    if (eax & 0xFF) return eax;
    CallRegs(0x0031A390, {{kEax, 1}, {kEcx, menu}, {kEsi, menu}}, {});
    return Helper(0x0031A490, menu);
}

// left: the category's page back by one, not below 1 (refreshed when it moved), the picture loaded
uint32_t SpecialConceptMenu_OnLeft(uint32_t menu, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    eax = WithAl(eax, at<uint8_t>(menu, 0x40));
    if (eax & 0xFF) return eax;
    const uint32_t page = menu + 0x130 + uint32_t(Selected(menu)) * 4;
    if (int32_t(at<uint32_t>(page, 0)) > 1) {
        at<uint32_t>(page, 0) -= 1;
        MethodEdx_fe_input(menu, 0x10, page);
    }
    return Helper(0x0031A490, menu);
}

// A: the picture shown (flag +0x40, FE_BonusCELoadImage)
uint32_t SpecialConceptMenu_OnA(uint32_t menu) { return BonusMenu_ShowPicture(menu, 0x40, false, 0x0031A490); }

// leaving the special concept art: the picture dropped (texture +0x4c cleared, file +0x44, buffer +0x48), the first
// item selected
uint32_t SpecialConceptMenu_OnLeave(uint32_t menu) {
    Pushed esi(t_ctx->esi);
    ReleaseImage(menu, 0x4C, 0x44, 0x48, true);
    return Method_fe_input(menu, 0x88, {0, 1});
}

// the special concept art shown again: the first item selected at page 1, no picture, the category texts
// (FE_BonusArtCategoryLabel, the menu in esi) and the picture loaded, the selection restored
uint32_t SpecialConceptMenu_RestoreSelection(uint32_t menu) {
    uint32_t eax;
    {
        Pushed esi(t_ctx->esi);
        const uint32_t vtable = at<uint32_t>(menu, 0);
        at<int16_t>(menu, 0x22) = 0;
        at<uint32_t>(menu, 0x130) = 1;
        eax = CallRegs(at<uint32_t>(vtable, 0x88), {{kEcx, menu}, {kEax, vtable}}, {0, 1});
        at<uint8_t>(menu, 0x40) = 0;
        eax = HelperEsi(0x0030C070, menu, eax);
        eax = Helper(0x0031A490, menu);
    }
    return CallRegs(kRestoreSelection, {{kEcx, menu}, {kEsi, menu}, {kEax, eax}}, {});
}
}  // namespace
#define FE_HANDLER(addr, call)       \
    DECOMP_FUNC(addr) {              \
        ctx.eax = decomp::call;      \
        ctx.esp += 4 + 4;            \
    }
FE_HANDLER(0031AAB0, SpecialMaterialsMenu_OnUp(ctx.ecx))
FE_HANDLER(0031AA80, SpecialMaterialsMenu_OnDown(ctx.ecx))
FE_HANDLER(0031AA50, SpecialMaterialsMenu_OnLeft(ctx.ecx, ctx.eax))
FE_HANDLER(0031AA20, SpecialMaterialsMenu_OnRight(ctx.ecx, ctx.eax))
FE_HANDLER(00312340, SpecialMaterialsMenu_OnLeave(ctx.ecx))
FE_HANDLER(0031A800, SpecialConceptMenu_OnUp(ctx.ecx, ctx.eax))
FE_HANDLER(0031A7B0, SpecialConceptMenu_OnDown(ctx.ecx, ctx.eax))
FE_HANDLER(0031A770, SpecialConceptMenu_OnLeft(ctx.ecx, ctx.eax))
FE_HANDLER(0031A750, SpecialConceptMenu_OnRight(ctx.ecx, ctx.eax))
FE_HANDLER(00013630, SpecialConceptMenu_OnA(ctx.ecx))
FE_HANDLER(003122E0, SpecialConceptMenu_OnLeave(ctx.ecx))

DECOMP_FUNC(0031A8C0) {
    ctx.eax = decomp::SpecialConceptMenu_RestoreSelection(ctx.ecx);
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

// panel +0x38, child +0x34
uint32_t SinglePlayerMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00829410, 0x38, false, {{0x34, false}}); }

// panel +0x34, child +0x38
uint32_t DifficultyMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00828C50, 0x34, false, {{0x38, false}}); }

// panel +0x34
uint32_t ChapterMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x008299F0, 0x34, false, {}); }

// panel +0x34, child +0x38
uint32_t SpecialMaterialsMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00828AC0, 0x34, false, {{0x38, false}}); }

// panel +0x34 (cleared), child +0x38 (cleared)
uint32_t SpecialConceptMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00829ED8, 0x34, true, {{0x38, true}}); }
}  // namespace

// the destructors: the menu in eax
DECOMP_FUNC(000125B0) {
    ctx.eax = decomp::SinglePlayerMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00012EA0) {
    ctx.eax = decomp::DifficultyMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00013460) {
    ctx.eax = decomp::ChapterMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000134E0) {
    ctx.eax = decomp::SpecialMaterialsMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00013580) {
    ctx.eax = decomp::SpecialConceptMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the deleting destructors: the menu in ecx, the flags on the stack (ret 4); they return the menu
DECOMP_FUNC(00012620) {
    const uint32_t menu = ctx.ecx;
    decomp::SinglePlayerMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void DifficultyMenu_Dtor(X86Context& c) {
    Push(c, c.esi);  // 00012F60 push esi
    c.esi = c.ecx;  // 00012F61 mov esi, ecx
    c.eax = c.esi;  // 00012F63 mov eax, esi
    CallAt(c, 0x00012EA0, 0x00012F6A);  // 00012F65 call 0x00012EA0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00012F6F jz 0x00012F7A
        Push(c, c.esi);  // 00012F71 push esi
        CallAt(c, 0x000428D0, 0x00012F77);  // 00012F72 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012F77 add esp, 0x04
    }
    c.eax = c.esi;  // 00012F7A mov eax, esi
    c.esi = Pop(c);  // 00012F7C pop esi
    return Ret(c, 0x4);  // 00012F7D ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00012F60) { decomp::exact::DifficultyMenu_Dtor(ctx); }

namespace decomp::exact {
static void ChapterMenu_Dtor(X86Context& c) {
    Push(c, c.esi);  // 000134C0 push esi
    c.esi = c.ecx;  // 000134C1 mov esi, ecx
    c.eax = c.esi;  // 000134C3 mov eax, esi
    CallAt(c, 0x00013460, 0x000134CA);  // 000134C5 call 0x00013460
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 000134CF jz 0x000134DA
        Push(c, c.esi);  // 000134D1 push esi
        CallAt(c, 0x000428D0, 0x000134D7);  // 000134D2 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000134D7 add esp, 0x04
    }
    c.eax = c.esi;  // 000134DA mov eax, esi
    c.esi = Pop(c);  // 000134DC pop esi
    return Ret(c, 0x4);  // 000134DD ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(000134C0) { decomp::exact::ChapterMenu_Dtor(ctx); }

namespace decomp::exact {
static void SpecialMaterialsMenu_Dtor(X86Context& c) {
    Push(c, c.esi);  // 00013560 push esi
    c.esi = c.ecx;  // 00013561 mov esi, ecx
    c.eax = c.esi;  // 00013563 mov eax, esi
    CallAt(c, 0x000134E0, 0x0001356A);  // 00013565 call 0x000134E0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001356F jz 0x0001357A
        Push(c, c.esi);  // 00013571 push esi
        CallAt(c, 0x000428D0, 0x00013577);  // 00013572 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00013577 add esp, 0x04
    }
    c.eax = c.esi;  // 0001357A mov eax, esi
    c.esi = Pop(c);  // 0001357C pop esi
    return Ret(c, 0x4);  // 0001357D ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00013560) { decomp::exact::SpecialMaterialsMenu_Dtor(ctx); }

namespace decomp::exact {
static void SpecialConceptMenu_Dtor(X86Context& c) {
    Push(c, c.esi);  // 00013650 push esi
    c.esi = c.ecx;  // 00013651 mov esi, ecx
    c.eax = c.esi;  // 00013653 mov eax, esi
    CallAt(c, 0x00013580, 0x0001365A);  // 00013655 call 0x00013580
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001365F jz 0x0001366A
        Push(c, c.esi);  // 00013661 push esi
        CallAt(c, 0x000428D0, 0x00013667);  // 00013662 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00013667 add esp, 0x04
    }
    c.eax = c.esi;  // 0001366A mov eax, esi
    c.esi = Pop(c);  // 0001366C pop esi
    return Ret(c, 0x4);  // 0001366D ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00013650) { decomp::exact::SpecialConceptMenu_Dtor(ctx); }

// ---- from fe_options.cpp ----
// The front end's options and profile screens, decompiled: the options and gameplay screens' selection restored (with
// the background movie opened once), the advanced options' resume, the single player screen's update, an option
// item's next value, the create profile screen's select and finish, the autosave slot.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t kMenuUpdate = 0x00314BA0;        // UIMenu_Update (ecx the menu, the time)
constexpr uint32_t kLoadingPump = 0x00331FB0;       // SCR_LoadingPump

// the game's stack depth below the entry esp for the life of the scope (its pushes and locals), so the calls run on
// the same stack addresses as in the game (some callees keep a stack address in a global)
struct Depth_fe_options {
    uint32_t saved;
    explicit Depth_fe_options(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~Depth_fe_options() { t_ctx->esp = saved; }
};

// SinglePlayerMenu_Update: the loading pump run; unless the front end is shut (0x95f91e) the menu updated and its
// +0x44 flag cleared
uint32_t SinglePlayerMenu_Update(uint32_t menu, uint32_t time) {
    Depth_fe_options d(4);  // push esi
    uint32_t eax = CallRegs(kLoadingPump, {{kEcx, menu}, {kEsi, menu}}, {});
    eax = WithAl(eax, title_global<uint8_t>(0x0095F91E));
    if (eax & 0xFF) return eax;
    eax = CallRegs(kMenuUpdate, {{kEcx, menu}, {kEsi, menu}}, {time});
    at<uint8_t>(menu, 0x44) = 0;
    return eax;
}
}  // namespace
}  // namespace

// the menu in ecx, the time (ret 4)
DECOMP_FUNC(00336460) {
    ctx.eax = decomp::SinglePlayerMenu_Update(ctx.ecx, decomp::Arg(ctx, 0));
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
constexpr uint32_t X86Context::*kEdx = &X86Context::edx;
constexpr uint32_t X86Context::*kEdi = &X86Context::edi;

uint32_t Vtable(uint32_t object) { return at<uint32_t>(object, 0); }
uint32_t Slot(uint32_t object, uint32_t slot) { return at<uint32_t>(Vtable(object), slot); }

// the chapter menu moved right or left: with its intro on (+0x1b0) the intro step (+0x1b4) advances past the given
// steps; unless at the edge item, the grid moved (move, edi the old item) and on a change the old and new items kept
// (+0x194, +0x190), the slide flag (+0x1a8) set, the new item's +0x9c value (x87) stored at +0x198 and the menu
// refreshed. eax the last call's, or the caller's with the intro step or the selection in it
uint32_t ChapterMenu_Move(uint32_t menu, uint32_t eax, std::initializer_list<uint32_t> steps, int16_t edge,
                          uint32_t move) {
    X86Context& ctx = *t_ctx;
    Pushed esi(ctx.esi);
    const uint8_t intro = at<uint8_t>(menu, 0x1B0);
    eax = (eax & ~0xFFu) | intro;
    if (intro) {
        eax = at<uint32_t>(menu, 0x1B4);
        for (uint32_t s : steps) {
            if (eax == s) {
                at<uint32_t>(menu, 0x1B4) = ++eax;
                break;
            }
        }
    }
    eax = (eax & 0xFFFF0000u) | at<uint16_t>(menu, 0x22);
    if (int16_t(eax) == edge) return eax;
    Pushed edi(ctx.edi);
    const uint32_t old = uint32_t(int32_t(int16_t(eax)));
    CallRegs(move, {{kEcx, menu}, {kEax, eax}, {kEsi, menu}, {kEdi, old}}, {});
    const uint32_t now = uint32_t(int32_t(at<int16_t>(menu, 0x22)));
    if (now == old) return now;
    at<uint32_t>(menu, 0x190) = now;
    at<uint32_t>(menu, 0x194) = old;
    at<uint8_t>(menu, 0x1A8) = 1;
    const uint32_t item = at<uint32_t>(menu + now * 4, 0x74);
    CallRegs(Slot(item, 0x9C), {{kEcx, item}, {kEax, item}, {kEdx, Vtable(item)}, {kEsi, menu}, {kEdi, old}}, {});
    const float value = float(X87_ST(0));
    x87_pop(ctx);
    at<float>(menu, 0x198) = value;
    const uint32_t vt = Vtable(menu);
    return CallRegs(at<uint32_t>(vt, 0x10), {{kEcx, menu}, {kEax, vt}, {kEsi, menu}, {kEdi, old}}, {});
}

// right: the intro steps 6, 7, 9 and 11 advance, the last item 13 (UIGridMenu_MoveRight)
uint32_t ChapterMenu_OnRight(uint32_t menu, uint32_t eax) {
    return ChapterMenu_Move(menu, eax, {6, 7, 9, 0x0B}, 0x0D, 0x003148B0);
}

// left: the intro steps 4 and 5 advance, the first item 0 (UIGridMenu_MoveLeft)
uint32_t ChapterMenu_OnLeft(uint32_t menu, uint32_t eax) {
    return ChapterMenu_Move(menu, eax, {4, 5}, 0, 0x00314920);
}
}  // namespace
}  // namespace

// the chapter menu's handlers: the menu in ecx, one stack argument not read (ret 4)
DECOMP_FUNC(0031AE10) {
    ctx.eax = decomp::ChapterMenu_OnRight(ctx.ecx, ctx.eax);
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0031AE90) {
    ctx.eax = decomp::ChapterMenu_OnLeft(ctx.ecx, ctx.eax);
    ctx.esp += 4 + 4;
}

// ---- from fe_special.cpp ----
// The chapter menu's hidden unlock, decompiled: a button pressed in the right order on the chapter screen.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

}  // namespace
}  // namespace

// the menu in ecx, the button on the stack (ret 4)
namespace decomp::exact {
// ChapterMenu_OnButton100: with the sequence armed (+0x1b0), the step (+0x1b4) at 8 or 10 moves on; at 12 every
// chapter is opened: the chapter reached 0x8dce44 set to 14 and the unlock flag 0x8dce54 set, then each of the 14
// lock pictures (+0x3c on) hidden (+0x7c with 0) and each item (the menu's +4) enabled (+0x20 with 0). The registers
// as the last call leaves them, or eax the step
static void ChapterMenu_OnButton100(X86Context& c) {
    Push(c, c.ebx);  // 0030CC20 push ebx
    c.ebx = c.ecx;  // 0030CC21 mov ebx, ecx
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x1B0u)));  // 0030CC23 mov al, byte ptr [ebx+0x1B0]
    if ((c.eax & 0xFF) == 0) goto loc_0030CC8E;  // 0030CC2B jz 0x0030CC8E
    c.eax = R32(c.ebx + 0x1B4u);  // 0030CC2D mov eax, [ebx+0x1B4]
    if (c.eax == 0x8u) goto loc_0030CC87;  // 0030CC36 jz 0x0030CC87
    if (c.eax == 0xAu) goto loc_0030CC87;  // 0030CC3B jz 0x0030CC87
    if (c.eax != 0xCu) goto loc_0030CC8E;  // 0030CC40 jnz 0x0030CC8E
    Push(c, c.esi);  // 0030CC42 push esi
    Push(c, c.edi);  // 0030CC43 push edi
    W32(0x8DCE44u, 0xEu);  // 0030CC44 mov dword ptr [0x008DCE44], 0x0E
    W8(0x8DCE54u, uint8_t(0x1u));  // 0030CC4E mov byte ptr [0x008DCE54], 0x01
    c.esi = 0u;  // 0030CC55 xor esi, esi
    c.edi = c.ebx + 0x3Cu;  // 0030CC57 lea edi, [ebx+0x3C]
    c.ebx = c.ebx;  // 0030CC5A lea ebx, [ebx]
loc_0030CC60:
    c.ecx = R32(c.edi);  // 0030CC60 mov ecx, [edi]
    c.eax = R32(c.ecx);  // 0030CC62 mov eax, [ecx]
    Push(c, 0x0u);  // 0030CC64 push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x0030CC69);  // 0030CC66 call [eax+0x7C]
    c.ecx = R32(c.ebx + 0x4u);  // 0030CC69 mov ecx, [ebx+0x04]
    c.ecx = R32(c.esi + c.ecx * 1);  // 0030CC6C mov ecx, [esi+ecx*1]
    c.edx = R32(c.ecx);  // 0030CC6F mov edx, [ecx]
    Push(c, 0x0u);  // 0030CC71 push 0x00
    CallAt(c, R32(c.edx + 0x20u), 0x0030CC76);  // 0030CC73 call [edx+0x20]
    c.esi = c.esi + 0x4u;  // 0030CC76 add esi, 0x04
    c.edi = c.edi + 0x4u;  // 0030CC79 add edi, 0x04
    if (int32_t(c.esi) < int32_t(0x38u)) goto loc_0030CC60;  // 0030CC7F jl 0x0030CC60
    c.edi = Pop(c);  // 0030CC81 pop edi
    c.esi = Pop(c);  // 0030CC82 pop esi
    c.ebx = Pop(c);  // 0030CC83 pop ebx
    return Ret(c, 0x4);  // 0030CC84 ret 0x04
loc_0030CC87:
    c.eax = c.eax + 1u;  // 0030CC87 inc eax
    W32(c.ebx + 0x1B4u, c.eax);  // 0030CC88 mov [ebx+0x1B4], eax
loc_0030CC8E:
    c.ebx = Pop(c);  // 0030CC8E pop ebx
    return Ret(c, 0x4);  // 0030CC8F ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(0030CC20) { decomp::exact::ChapterMenu_OnButton100(ctx); }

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

// SpecialMaterialsMenu_Update (0031A850): tail jump to UIMenu_Update
void SpecialMaterialsMenu_Update(X86Context& c) {
    return Jump(c, 0x00314BA0);  // 0031A850 jmp 0x00314BA0
}

// FrontEnd_Construct (00330640): constructs the front end save state: four profiles, save listener, default name "Alex"
void FrontEnd_Construct(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00330640 push ecx
    Push(c, c.ebx);  // 00330641 push ebx
    Push(c, c.ebp);  // 00330642 push ebp
    Push(c, c.esi);  // 00330643 push esi
    Push(c, 0x82DFEBu);  // 00330644 push 0x82DFEB
    c.ecx = c.edi + 0x4u;  // 00330649 lea ecx, [edi+0x04]
    W32(c.edi, 0x8287DCu);  // 0033064C mov dword ptr [edi], 0x8287DC
    CallAt(c, 0x000D11D0, 0x00330657);  // 00330652 call 0x000D11D0
    c.esi = c.edi + 0x2A8u;  // 00330657 lea esi, [edi+0x2A8]
    c.ebp = 0x4u;  // 0033065D mov ebp, 0x04
    c.ebx = 0u;  // 00330662 xor ebx, ebx
loc_00330664:
    W8(c.esi, uint8_t((c.ebx & 0xFF)));  // 00330664 mov byte ptr [esi], bl
    W32(c.esi + 0xE8u, 0xFFFFFFFFu);  // 00330666 mov dword ptr [esi+0xE8], 0xFFFFFFFF
    CallAt(c, 0x0032CF50, 0x00330675);  // 00330670 call 0x0032CF50
    CallAt(c, 0x0032CF50, 0x0033067A);  // 00330675 call 0x0032CF50
    c.eax = 0u;  // 0033067A xor eax, eax
    c.ecx = c.esi + 0x3A4u;  // 0033067C lea ecx, [esi+0x3A4]
    W32(c.ecx, c.eax);  // 00330682 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 00330684 mov [ecx+0x04], eax
    c.esi = c.esi + 0x3CCu;  // 00330687 add esi, 0x3CC
    c.ebp = c.ebp - 1u;  // 0033068D dec ebp
    ua = c.ebp;
    W32(c.ecx + 0x8u, c.eax);  // 0033068E mov [ecx+0x08], eax
    if (ua != 0) goto loc_00330664;  // 00330691 jnz 0x00330664
    W8(c.edi + 0x11E5u, uint8_t((c.ebx & 0xFF)));  // 00330693 mov byte ptr [edi+0x11E5], bl
    W32(c.edi + 0x11BCu, c.ebx);  // 00330699 mov [edi+0x11BC], ebx
    c.ecx = c.edi + 0x11C0u;  // 0033069F lea ecx, [edi+0x11C0]
loc_003306A5:
    W8(c.edi + c.eax * 1 + 0x11E7u, uint8_t((c.ebx & 0xFF)));  // 003306A5 mov byte ptr [edi+eax*1+0x11E7], bl
    W32(c.ecx, c.ebx);  // 003306AC mov [ecx], ebx
    c.eax = c.eax + 1u;  // 003306AE inc eax
    c.ecx = c.ecx + 0x4u;  // 003306AF add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0x4u)) goto loc_003306A5;  // 003306B5 jl 0x003306A5
    Push(c, c.ebx);  // 003306B7 push ebx
    CallAt(c, 0x000D1410, 0x003306BD);  // 003306B8 call 0x000D1410
    c.esp = c.esp + 0x4u;  // 003306BD add esp, 0x04
    Push(c, 0x82DFEBu);  // 003306C0 push 0x82DFEB
    c.ecx = c.esp + 0x10u;  // 003306C5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x003306CE);  // 003306C9 call 0x0011EB50
    c.eax = R32(c.esp + 0xCu);  // 003306CE mov eax, [esp+0x0C]
    if (c.eax != c.ebx) {  // 003306D4 jz 0x003306DB
        c.eax = c.eax + 0x6u;  // 003306D6 add eax, 0x06
        goto loc_003306DD;  // 003306D9 jmp 0x003306DD
    }
    c.eax = 0u;  // 003306DB xor eax, eax
loc_003306DD:
    Push(c, c.eax);  // 003306DD push eax
    CallAt(c, 0x000D0C60, 0x003306E3);  // 003306DE call 0x000D0C60
    Push(c, c.edi);  // 003306E3 push edi
    CallAt(c, 0x000D0CB0, 0x003306E9);  // 003306E4 call 0x000D0CB0
    Push(c, 0xCu);  // 003306E9 push 0x0C
    c.edx = c.edi + 0x11D0u;  // 003306EB lea edx, [edi+0x11D0]
    Push(c, 0x82AB0Cu);  // 003306F1 push 0x82AB0C
    Push(c, c.edx);  // 003306F6 push edx
    CallAt(c, 0x001EED80, 0x003306FC);  // 003306F7 call 0x001EED80
    c.esp = c.esp + 0x14u;  // 003306FC add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 003306FF lea ecx, [esp+0x0C]
    W8(c.edi + 0x11DBu, uint8_t((c.ebx & 0xFF)));  // 00330703 mov byte ptr [edi+0x11DB], bl
    W8(c.edi + 0x11E4u, uint8_t((c.ebx & 0xFF)));  // 00330709 mov byte ptr [edi+0x11E4], bl
    W32(c.edi + 0x11E0u, c.ebx);  // 0033070F mov [edi+0x11E0], ebx
    W32(c.edi + 0x11ECu, c.ebx);  // 00330715 mov [edi+0x11EC], ebx
    CallAt(c, 0x0011D640, 0x00330720);  // 0033071B call 0x0011D640
    c.esi = Pop(c);  // 00330720 pop esi
    c.ebp = Pop(c);  // 00330721 pop ebp
    c.eax = c.edi;  // 00330722 mov eax, edi
    c.ebx = Pop(c);  // 00330724 pop ebx
    c.ecx = Pop(c);  // 00330725 pop ecx
    return Ret(c);  // 00330726 ret
}

// ChapterMenu_UpdateWithCheat (003332F0): updates the menu and tracks the two-button cheat chord
void ChapterMenu_UpdateWithCheat(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 003332F0 mov al, byte ptr [0x0095F91E]
    ua = (c.eax & 0xFF);
    Push(c, c.edi);  // 003332F7 push edi
    c.edi = c.ecx;  // 003332F8 mov edi, ecx
    if (ua != 0) goto loc_0033331C;  // 003332FA jnz 0x0033331C
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x1A8u)));  // 003332FC mov al, byte ptr [edi+0x1A8]
    if ((c.eax & 0xFF) == 0) {  // 00333304 jnz 0x00333312
        c.eax = R32(c.esp + 0x8u);  // 00333306 mov eax, [esp+0x08]
        Push(c, c.eax);  // 0033330A push eax
        CallAt(c, 0x00314BA0, 0x00333310);  // 0033330B call 0x00314BA0
        goto loc_0033331C;  // 00333310 jmp 0x0033331C
    }
    c.ecx = R32(c.esp + 0x8u);  // 00333312 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00333316 push ecx
    CallAt(c, 0x0030C6F0, 0x0033331C);  // 00333317 call 0x0030C6F0
loc_0033331C:
    c.edx = R32(0x8D50D8u);  // 0033331C mov edx, [0x008D50D8]
    Push(c, 0x9u);  // 00333322 push 0x09
    Push(c, c.edx);  // 00333324 push edx
    CallAt(c, 0x00055E40, 0x0033332A);  // 00333325 call 0x00055E40
    c.ecx = c.eax;  // 0033332A mov ecx, eax
    CallAt(c, 0x00056100, 0x00333331);  // 0033332C call 0x00056100
    if (c.eax == 0) goto loc_0033335D;  // 00333333 jz 0x0033335D
    c.eax = R32(0x8D50D8u);  // 00333335 mov eax, [0x008D50D8]
    Push(c, 0x8u);  // 0033333A push 0x08
    Push(c, c.eax);  // 0033333C push eax
    CallAt(c, 0x00055E40, 0x00333342);  // 0033333D call 0x00055E40
    c.ecx = c.eax;  // 00333342 mov ecx, eax
    CallAt(c, 0x00056100, 0x00333349);  // 00333344 call 0x00056100
    if (c.eax == 0) goto loc_0033335D;  // 0033334B jz 0x0033335D
    W8(c.edi + 0x1B0u, uint8_t(0x1u));  // 0033334D mov byte ptr [edi+0x1B0], 0x01
    CallAt(c, 0x00331FB0, 0x00333359);  // 00333354 call 0x00331FB0
    c.edi = Pop(c);  // 00333359 pop edi
    return Ret(c, 0x4);  // 0033335A ret 0x04
loc_0033335D:
    W8(c.edi + 0x1B0u, uint8_t(0x0u));  // 0033335D mov byte ptr [edi+0x1B0], 0x00
    W32(c.edi + 0x1B4u, 0x0u);  // 00333364 mov dword ptr [edi+0x1B4], 0x00
    CallAt(c, 0x00331FB0, 0x00333373);  // 0033336E call 0x00331FB0
    c.edi = Pop(c);  // 00333373 pop edi
    return Ret(c, 0x4);  // 00333374 ret 0x04
}

// ExitMenu_Update (00336440): updates the menu unless a load is pending, then pumps the loading screen
void ExitMenu_Update(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 00336440 mov al, byte ptr [0x0095F91E]
    if ((c.eax & 0xFF) == 0) {  // 00336447 jnz 0x00336453
        c.eax = R32(c.esp + 0x4u);  // 00336449 mov eax, [esp+0x04]
        Push(c, c.eax);  // 0033644D push eax
        CallAt(c, 0x00314BA0, 0x00336453);  // 0033644E call 0x00314BA0
    }
    CallAt(c, 0x00331FB0, 0x00336458);  // 00336453 call 0x00331FB0
    return Ret(c, 0x4);  // 00336458 ret 0x04
}
}  // namespace
DECOMP_FUNC(0031A850) { decomp::SpecialMaterialsMenu_Update(ctx); }
DECOMP_FUNC(00330640) { decomp::FrontEnd_Construct(ctx); }
DECOMP_FUNC(003332F0) { decomp::ChapterMenu_UpdateWithCheat(ctx); }
DECOMP_FUNC(00336440) { decomp::ExitMenu_Update(ctx); }

// ---- a3 round 9 ----
// Agent 3, round 9: actor, Live, stream, client, server, localization and front end functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n9.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// ChapterMenu_Draw (0031AF60): draws the chapter menu with its title and quote
void ChapterMenu_Draw(X86Context& c) {
    c.esp = c.esp - 0x14u;  // 0031AF60 sub esp, 0x14
    Push(c, c.ebx);  // 0031AF63 push ebx
    Push(c, c.ebp);  // 0031AF64 push ebp
    Push(c, c.esi);  // 0031AF65 push esi
    c.ebx = c.ecx;  // 0031AF66 mov ebx, ecx
    Push(c, c.edi);  // 0031AF68 push edi
    c.ebp = 0xFFFFFEACu;  // 0031AF69 mov ebp, 0xFFFFFEAC
    c.edi = 0u;  // 0031AF6E xor edi, edi
    c.esi = c.ebx + 0x154u;  // 0031AF70 lea esi, [ebx+0x154]
    c.ebp = c.ebp - c.ebx;  // 0031AF76 sub ebp, ebx
    goto loc_0031AF80;  // 0031AF78 jmp 0x0031AF80
loc_0031AF80:
    c.eax = R32(c.ebx + 0x190u);  // 0031AF80 mov eax, [ebx+0x190]
    c.ecx = c.eax - 0x2u;  // 0031AF86 lea ecx, [eax-0x02]
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_0031AFDF;  // 0031AF8B jl 0x0031AFDF
    c.eax = c.eax + 0x2u;  // 0031AF8D add eax, 0x02
    if (int32_t(c.edi) > int32_t(c.eax)) goto loc_0031AFDF;  // 0031AF92 jnle 0x0031AFDF
    c.edx = c.edi + 0x1u;  // 0031AF94 lea edx, [edi+0x01]
    Push(c, c.edx);  // 0031AF97 push edx
    c.eax = c.esp + 0x14u;  // 0031AF98 lea eax, [esp+0x14]
    Push(c, 0x82AB74u);  // 0031AF9C push 0x82AB74
    Push(c, c.eax);  // 0031AFA1 push eax
    CallAt(c, 0x001EE901, 0x0031AFA7);  // 0031AFA2 call 0x001EE901
    c.edx = R32(c.ebx + 0x4u);  // 0031AFA7 mov edx, [ebx+0x04]
    c.ecx = c.esi + c.ebp * 1;  // 0031AFAA lea ecx, [esi+ebp*1]
    c.ecx = R32(c.ecx + c.edx * 1);  // 0031AFAD mov ecx, [ecx+edx*1]
    c.eax = R32(c.ecx);  // 0031AFB0 mov eax, [ecx]
    c.esp = c.esp + 0xCu;  // 0031AFB2 add esp, 0x0C
    c.edx = c.esp + 0x10u;  // 0031AFB5 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0031AFB9 push edx
    CallAt(c, R32(c.eax + 0x30u), 0x0031AFBD);  // 0031AFBA call [eax+0x30]
    Push(c, c.edi);  // 0031AFBD push edi
    c.eax = c.esp + 0x14u;  // 0031AFBE lea eax, [esp+0x14]
    Push(c, 0x82AB60u);  // 0031AFC2 push 0x82AB60
    Push(c, c.eax);  // 0031AFC7 push eax
    CallAt(c, 0x001EE901, 0x0031AFCD);  // 0031AFC8 call 0x001EE901
    c.ecx = R32(c.esi - 0x38u);  // 0031AFCD mov ecx, [esi-0x38]
    c.edx = R32(c.ecx);  // 0031AFD0 mov edx, [ecx]
    c.esp = c.esp + 0xCu;  // 0031AFD2 add esp, 0x0C
    c.eax = c.esp + 0x10u;  // 0031AFD5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0031AFD9 push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x0031AFDD);  // 0031AFDA call [edx+0x6C]
    goto loc_0031AFFF;  // 0031AFDD jmp 0x0031AFFF
loc_0031AFDF:
    c.ecx = R32(c.ebx + 0x4u);  // 0031AFDF mov ecx, [ebx+0x04]
    c.eax = c.esi + c.ebp * 1;  // 0031AFE2 lea eax, [esi+ebp*1]
    c.ecx = R32(c.eax + c.ecx * 1);  // 0031AFE5 mov ecx, [eax+ecx*1]
    c.edx = R32(c.ecx);  // 0031AFE8 mov edx, [ecx]
    Push(c, 0x82DFEBu);  // 0031AFEA push 0x82DFEB
    CallAt(c, R32(c.edx + 0x34u), 0x0031AFF2);  // 0031AFEF call [edx+0x34]
    c.ecx = R32(c.esi - 0x38u);  // 0031AFF2 mov ecx, [esi-0x38]
    c.eax = R32(c.ecx);  // 0031AFF5 mov eax, [ecx]
    Push(c, 0x82DFEBu);  // 0031AFF7 push 0x82DFEB
    CallAt(c, R32(c.eax + 0x78u), 0x0031AFFF);  // 0031AFFC call [eax+0x78]
loc_0031AFFF:
    c.ecx = R32(c.esi);  // 0031AFFF mov ecx, [esi]
    c.edx = R32(c.ecx);  // 0031B001 mov edx, [ecx]
    Push(c, 0x82DFEBu);  // 0031B003 push 0x82DFEB
    CallAt(c, R32(c.edx + 0x78u), 0x0031B00B);  // 0031B008 call [edx+0x78]
    c.edi = c.edi + 1u;  // 0031B00B inc edi
    c.esi = c.esi + 0x4u;  // 0031B00C add esi, 0x04
    if (int32_t(c.edi) < int32_t(0xEu)) goto loc_0031AF80;  // 0031B012 jl 0x0031AF80
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 0031B018 mov al, byte ptr [0x0095F91E]
    if ((c.eax & 0xFF) != 0) goto loc_0031B064;  // 0031B01F jnz 0x0031B064
    c.esi = R32(c.ebx + 0x34u);  // 0031B021 mov esi, [ebx+0x34]
    if (c.esi != 0) {  // 0031B026 jz 0x0031B02D
        CallAt(c, 0x00310010, 0x0031B02D);  // 0031B028 call 0x00310010
    }
    c.eax = R32(c.ebx + 0x18Cu);  // 0031B02D mov eax, [ebx+0x18C]
    if (c.eax != 0) {  // 0031B035 jz 0x0031B056
        c.ecx = c.eax;  // 0031B037 mov ecx, eax
        c.eax = R32(c.ecx);  // 0031B039 mov eax, [ecx]
        Push(c, 0x43700000u);  // 0031B03B push 0x43700000
        Push(c, 0x43A00000u);  // 0031B040 push 0x43A00000
        CallAt(c, R32(c.eax + 0x8Cu), 0x0031B04B);  // 0031B045 call [eax+0x8C]
        c.ecx = R32(c.ebx + 0x18Cu);  // 0031B04B mov ecx, [ebx+0x18C]
        c.edx = R32(c.ecx);  // 0031B051 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x44u), 0x0031B056);  // 0031B053 call [edx+0x44]
    }
    c.eax = R32(c.ebx + 0x38u);  // 0031B056 mov eax, [ebx+0x38]
    if (c.eax == 0) goto loc_0031B064;  // 0031B05B jz 0x0031B064
    c.ecx = c.eax;  // 0031B05D mov ecx, eax
    c.eax = R32(c.ecx);  // 0031B05F mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x3Cu), 0x0031B064);  // 0031B061 call [eax+0x3C]
loc_0031B064:
    SetLow8(c.eax, uint32_t(R8(0x95F916u)));  // 0031B064 mov al, byte ptr [0x0095F916]
    if ((c.eax & 0xFF) != 0) goto loc_0031B09E;  // 0031B06B jnz 0x0031B09E
    c.ecx = R32(0x95F454u);  // 0031B06D mov ecx, [0x0095F454]
    if (c.ecx == 0) goto loc_0031B09E;  // 0031B075 jz 0x0031B09E
    c.edx = R32(c.ecx);  // 0031B077 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x8u), 0x0031B07C);  // 0031B079 call [edx+0x08]
    CallAt(c, 0x0030FCA0, 0x0031B081);  // 0031B07C call 0x0030FCA0
    c.ecx = R32(0x95F454u);  // 0031B081 mov ecx, [0x0095F454]
    CallAt(c, 0x000CF100, 0x0031B08C);  // 0031B087 call 0x000CF100
    c.ecx = R32(0x95F458u);  // 0031B08C mov ecx, [0x0095F458]
    Push(c, c.ecx);  // 0031B092 push ecx
    W32(c.ecx + 0x60u, c.eax);  // 0031B093 mov [ecx+0x60], eax
    CallAt(c, 0x0005E270, 0x0031B09B);  // 0031B096 call 0x0005E270
    c.esp = c.esp + 0x4u;  // 0031B09B add esp, 0x04
loc_0031B09E:
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 0031B09E mov al, byte ptr [0x0095F91E]
    if ((c.eax & 0xFF) == 0) {  // 0031B0A5 jnz 0x0031B0AE
        c.ecx = c.ebx;  // 0031B0A7 mov ecx, ebx
        CallAt(c, 0x00314C30, 0x0031B0AE);  // 0031B0A9 call 0x00314C30
    }
    c.edi = Pop(c);  // 0031B0AE pop edi
    c.esi = Pop(c);  // 0031B0AF pop esi
    c.ebp = Pop(c);  // 0031B0B0 pop ebp
    c.ebx = Pop(c);  // 0031B0B1 pop ebx
    c.esp = c.esp + 0x14u;  // 0031B0B2 add esp, 0x14
    return Ret(c);  // 0031B0B5 ret
}
}  // namespace decomp

DECOMP_FUNC(0031AF60) { decomp::ChapterMenu_Draw(ctx); }
