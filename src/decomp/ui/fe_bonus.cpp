// ui / fe_bonus: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include <utility>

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

// UIMenu_Init: a menu (vtable 0x0082a628) with room for count items (a cleared table of pointers), its owner, size,
// a word (+0x28) and flags (less 0x200); no selection (+0x22 and +0x24 -1), +0x14 0x1c, +0x31 on; +0x33 the owner's
// +0x24 method's answer (0 without an owner)
uint32_t UIMenu_Init(uint32_t self, int32_t count, uint32_t owner, uint32_t width, uint32_t height, uint16_t word,
                     uint32_t flags) {
    at<uint32_t>(self, 0) = 0x0082A628;
    at<uint32_t>(self, 0x2C) = 0;
    at<uint32_t>(self, 4) = Call(kAlloc16, {uint32_t(count) * 4});
    for (int32_t i = 0; i < count; i++) at<uint32_t>(at<uint32_t>(self, 4), uint32_t(i) * 4) = 0;
    at<uint32_t>(self, 0xC) = width;
    at<uint32_t>(self, 0x10) = height;
    at<uint16_t>(self, 0x20) = 0;
    at<uint16_t>(self, 0x22) = 0xFFFF;
    at<uint32_t>(self, 8) = owner;
    at<uint16_t>(self, 0x2A) = uint16_t(flags & 0xFFFFFDFF);
    at<uint16_t>(self, 0x26) = uint16_t(count);
    at<uint32_t>(self, 0x14) = 0x1C;
    at<uint32_t>(self, 0x18) = 0;
    at<uint16_t>(self, 0x28) = word;
    at<uint16_t>(self, 0x24) = 0xFFFF;
    at<uint8_t>(self, 0x31) = 1;
    at<uint8_t>(self, 0x30) = 0;
    at<uint8_t>(self, 0x33) = owner != 0 ? uint8_t(Method(owner, 0x24)) : 0;
    return self;
}
namespace {

// the usual front-end menu: count items, 320 by 240, word 8, no flags
void MenuInit(uint32_t self, uint32_t owner, int32_t count) { UIMenu_Init(self, count, owner, 0x140, 0xF0, 8, 0); }

void SetXmm0(float v) { t_ctx->xmm[0].f[0] = v, t_ctx->xmm[0].u[1] = t_ctx->xmm[0].u[2] = t_ctx->xmm[0].u[3] = 0; }
}  // namespace

// the bonus menus with a picture per item: count items, an alpha of 1 (0x0083eb20) at its offset, a cleared word
// table and byte table of count entries, -1 at the selection; per menu the offsets differ
struct BonusLayout {
    uint32_t vtable;
    int32_t count;
    std::initializer_list<uint32_t> zero32;
    std::initializer_list<uint32_t> zero8;
    uint32_t alpha, none, words, bytes, words2;  // words2: a second word table (0 for none)
};

uint32_t BonusMenu_Construct(uint32_t self, uint32_t owner, const BonusLayout& l) {
    MenuInit(self, owner, l.count);
    at<uint32_t>(self, 0) = l.vtable;
    at<uint8_t>(self, 0x33) = 5;
    Zero32(self, l.zero32);
    at<float>(self, l.alpha) = g(0x0083EB20);
    Zero8(self, l.zero8);
    at<uint32_t>(self, l.none) = 0xFFFFFFFF;
    for (int32_t i = 0; i < l.count; i++) {
        at<uint32_t>(self, l.words + uint32_t(i) * 4) = 0;
        at<uint8_t>(self, l.bytes + uint32_t(i)) = 0;
        if (l.words2) at<uint32_t>(self, l.words2 + uint32_t(i) * 4) = 0;
    }
    SetXmm0(g(0x0083EB20));
    return self;
}
}  // namespace
namespace {

const decomp::BonusLayout kBonusConcepts{0x00828F98, 13, {0x34, 0x38, 0x3C, 0xC8, 0xCC}, {0x44, 0xC0}, 0x40, 0xC4, 0x48, 0x7C, 0x8C};
const decomp::BonusLayout kBonusCharacters{0x00829728, 7, {0x34, 0x38, 0x70, 0x6C, 0x68, 0x78, 0x7C}, {0x40}, 0x3C, 0x74, 0x44, 0x60, 0};
const decomp::BonusLayout kBonusVehicles{0x00829AB8, 6, {0x34, 0x38, 0x3C, 0x44, 0x40, 0x90, 0x94}, {0x4C, 0x88}, 0x48, 0x8C, 0x50, 0x68, 0x70};
const decomp::BonusLayout kBonusWeapons{0x00828868, 10, {0x34, 0x38, 0x3C, 0x44, 0x40, 0xB4, 0xB8}, {0x4C, 0xAC}, 0x48, 0xB0, 0x50, 0x78, 0x84};
const decomp::BonusLayout kBonusMaterials{0x0082A708, 6, {0x34, 0x38, 0x68, 0x6C, 0x70, 0x74, 0x80, 0x84, 0x78, 0x7C, 0x8C, 0x90}, {0x3C, 0x44}, 0x40, 0x88, 0x48, 0x60, 0};
}  // namespace
#define MENU_CTOR(addr, call)                 \
    DECOMP_FUNC(addr) {                       \
        const uint32_t self = ctx.ecx;        \
        const uint32_t owner = ctx.eax;       \
        ctx.eax = (call);                     \
        (void)self, (void)owner;              \
        decomp::ReturnCdecl(ctx);             \
    }
MENU_CTOR(00330AB0, decomp::BonusMenu_Construct(self, owner, kBonusConcepts))
MENU_CTOR(00330D60, decomp::BonusMenu_Construct(self, owner, kBonusCharacters))
MENU_CTOR(00330BB0, decomp::BonusMenu_Construct(self, owner, kBonusVehicles))
MENU_CTOR(00330C40, decomp::BonusMenu_Construct(self, owner, kBonusWeapons))
MENU_CTOR(00330DE0, decomp::BonusMenu_Construct(self, owner, kBonusMaterials))

// ---- from fe_dialogs.cpp ----
// The front end's message dialogs, decompiled: the save, load, format and delete messages of the profile and
// autosave screens, the pause menu's restart and quit questions, the mission end's retry question and the in-game
// Live questions, the dialog manager's own layout, close, button and update steps, and the bonus materials screen's
// selection.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The dialog manager (0x95f900) is a screen manager of two dialogs (+4; the second is current while +0xc is set),
// +0x1c the shared dialog contents (text panel, title). A dialog: +4 its button items, +0x22 the default button (a
// short), +0x34 the button count, +0x38 the buttons' callbacks (4 bytes each), +0x58 the button row's mode, +0x5a set
// when the default button must be selected again. A message is opened with UI_ShowDialog (its title text in eax), its
// buttons added, then laid out (Dialog_LayoutButtons, the flag in al and the dialog in edi).
namespace decomp {
namespace {

// the game's stack depth for the life of the scope with its registers pushed, as the function's own pushes do, so
// that the calls made meanwhile run as deep as the game's own
struct Frame {
    uint32_t saved;
    Frame(std::initializer_list<uint32_t> values) : saved(t_ctx->esp) {
        for (const uint32_t v : values) {
            t_ctx->esp -= 4;
            kernel::W32(t_ctx->esp, v);
        }
    }
    ~Frame() { t_ctx->esp = saved; }
};

// a method of a game object by its vtable slot (thiscall: the object in ecx)
uint32_t VCall(uint32_t object, uint32_t slot, std::initializer_list<uint32_t> args = {}) {
    return CallReg(&X86Context::ecx, object, at<uint32_t>(at<uint32_t>(object, 0), slot), args);
}

// BonusMaterialsMenu_HandleSelect (thiscall, the item in eax): unless the screen is busy (+0x3c), the selection
// (+0x22) kept in +0x80; items 0 and 1 play the selected movie (0x335640, the menu in edi), items 2 to 5 open the
// front end's screens 9 to 12 (0x95f8f8 +0xc). eax the call's, else as the tests leave it
uint32_t BonusMaterialsMenu_HandleSelect(uint32_t menu, uint32_t item) {
    X86Context& c = *t_ctx;
    Frame frame({c.edi});
    if (at<uint8_t>(menu, 0x3C) != 0) return item;
    at<uint32_t>(menu, 0x80) = uint32_t(int32_t(at<int16_t>(menu, 0x22)));
    if (item > 5) return item;
    if (item <= 1) return CallRegs(0x00335640, {{&X86Context::edi, menu}}, {});
    return VCall(title_global<uint32_t>(0x0095F8F8), 0x0C, {item + 7});
}
}  // namespace
}  // namespace

// the menu in ecx, the item in eax
DECOMP_FUNC(00335730) {
    ctx.eax = decomp::BonusMaterialsMenu_HandleSelect(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// its select method (vtable entry): the menu in ecx, the item on the stack (ret 4)
DECOMP_FUNC(00012FF0) {
    ctx.eax = decomp::CallRegs(0x00335730, {{&X86Context::ecx, ctx.ecx}, {&X86Context::eax, decomp::Arg(ctx, 0)}}, {});
    ctx.esp += 4 + 4;
}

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

// the bonus characters: the panel, the objects +0x38, +0x68, +0x6c, +0x70, the quad +0x80 listed, the items
uint32_t BonusCharactersMenu_Draw(uint32_t menu, uint32_t eax) {
    {
        Depth depth(8);
        if (const uint32_t panel = at<uint32_t>(menu, 0x34)) eax = CallPanelDraw(panel);
        for (uint32_t off : {0x38u, 0x68u, 0x6Cu, 0x70u}) {
            eax = at<uint32_t>(menu, off);
            if (eax) eax = (off == 0x38 || off == 0x6C) ? Method_fe_draw(eax, 0x3C) : MethodEdx(eax, 0x3C, eax);
        }
        eax = CallEax(kListAddQuad, menu + 0x80, {menu + 0x80});
    }
    return UIMenu_Draw(menu, eax);
}
}  // namespace

DECOMP_FUNC(0031D820) {
    ctx.eax = decomp::BonusCharactersMenu_Draw(ctx.ecx, ctx.eax);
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
constexpr uint32_t kHelpBack = 0x0082B618;       // the help bar's text on the bonus list
constexpr uint32_t kCharactersSeen = 0x008DCED0; // how many bonus characters were looked at
constexpr uint32_t kMaterialsSeen = 0x008DCF0C;  // how many bonus material pages were looked at

constexpr uint32_t X86Context::*kEax = &X86Context::eax;
constexpr uint32_t X86Context::*kEcx = &X86Context::ecx;
constexpr uint32_t X86Context::*kEsi = &X86Context::esi;
constexpr uint32_t X86Context::*kEdi = &X86Context::edi;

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

// back out of the screen: the game's jmp to the screen manager's (+8) close (vtable +0x0c) with the argument slot
// rewritten to 8, run at the caller's own depth
uint32_t CloseScreen(uint32_t menu, uint32_t eax, bool vtable_in_eax) {
    X86Context& c = *t_ctx;
    const uint32_t mgr = at<uint32_t>(menu, 8);
    const uint32_t vtable = at<uint32_t>(mgr, 0);
    if (vtable_in_eax) eax = vtable;
    const uint32_t return_slot = kernel::R32(c.esp);  // the call below puts its own return address there
    kernel::W32(c.esp + 4, 8);
    c.esp += 8;
    eax = CallRegs(at<uint32_t>(vtable, 0x0C), {{kEcx, mgr}, {kEax, eax}, {&X86Context::edx, vtable}}, {8});
    c.esp -= 8;
    kernel::W32(c.esp, return_slot);
    return eax;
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

// the bonus vehicles or weapons stepped left (dir 2) or right (dir 1) unless a picture is shown (the flag): the item's
// value stepped, its category label and the picture refreshed
uint32_t BonusVehiclesMenu_Step(uint32_t menu, uint32_t dir, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    eax = WithAl(eax, at<uint8_t>(menu, 0x88));
    if (eax & 0xFF) return eax;
    Pushed edi(t_ctx->edi);
    eax = CallRegs(0x0031BC50, {{kEax, menu}, {kEsi, menu}, {kEdi, dir}}, {});
    eax = CallRegs(0x0031C0E0, {{kEax, eax}, {kEsi, menu}, {kEdi, dir}}, {menu});
    return CallRegs(0x0031BF70, {{kEax, menu}, {kEsi, menu}, {kEdi, dir}}, {});  // FE_BonusVehicleLoadImage
}

// the weapons' three helpers after a change: the value stepped (0x31c870, edi the direction or 0), the category
// labels (0x31ceb0, edi the menu) and the picture (FE_BonusWeaponLoadImage)
uint32_t BonusWeaponsMenu_Refresh(uint32_t menu, uint32_t dir) {
    uint32_t eax = CallRegs(0x0031C870, {{kEax, menu}, {kEsi, menu}, {kEdi, dir}}, {});
    eax = CallRegs(0x0031CEB0, {{kEax, eax}, {kEsi, menu}, {kEdi, menu}}, {});
    return CallRegs(0x0031CD50, {{kEax, menu}, {kEsi, menu}, {kEdi, menu}}, {});
}

uint32_t BonusWeaponsMenu_Step(uint32_t menu, uint32_t dir, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    eax = WithAl(eax, at<uint8_t>(menu, 0xAC));
    if (eax & 0xFF) return eax;
    Pushed edi(t_ctx->edi);
    return BonusWeaponsMenu_Refresh(menu, dir);
}

// the weapons list moved up or down unless a picture is shown; a change refreshes it (direction 0)
uint32_t BonusWeaponsMenu_Move(uint32_t menu, uint32_t slot, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    eax = WithAl(eax, at<uint8_t>(menu, 0xAC));
    if (eax & 0xFF) return eax;
    Pushed edi(t_ctx->edi);
    const int32_t old = Selected(menu);
    eax = Method_fe_input(menu, slot);
    if (Selected(menu) != old) eax = BonusWeaponsMenu_Refresh(menu, 0);
    return eax;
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

// B on a bonus screen: with a picture shown, the help bar's text back (its offset back to 0 when offset), the flag
// cleared, the picture dropped by release (the menu in esi) and loaded again by load; else the screen closed
uint32_t BonusMenu_Back(uint32_t menu, uint32_t flag, bool offset, uint32_t (*release)(uint32_t), uint32_t load,
                        uint32_t eax) {
    {
        Pushed esi(t_ctx->esi);
        eax = WithAl(eax, at<uint8_t>(menu, flag));
        if (eax & 0xFF) {
            eax = SetHelp(menu, kHelpBack);
            if (offset) SetHelpOffset(menu, 0, eax);
            at<uint8_t>(menu, flag) = 0;
            release(menu);
            return Helper(load, menu);
        }
    }
    return CloseScreen(menu, eax, offset);
}

// the selection set to the first item again (vtable +0x88 with 0, 1)
uint32_t SelectFirst(uint32_t menu, uint32_t eax) { return MethodEdx_fe_input(menu, 0x88, eax, {0, 1}); }
}  // namespace

// the bonus vehicles' picture dropped (texture +0x94 cleared, file +0x8c, buffer +0x90)
uint32_t FE_BonusVehicleReleaseImage(uint32_t menu) {
    Pushed edi(t_ctx->edi);
    return ReleaseImage(menu, 0x94, 0x8C, 0x90, true);
}

// the bonus concepts' picture dropped (texture +0xcc cleared, file +0xc4, buffer +0xc8)
uint32_t FE_BonusConceptReleaseImage(uint32_t menu) {
    Pushed edi(t_ctx->edi);
    return ReleaseImage(menu, 0xCC, 0xC4, 0xC8, true);
}

// the bonus weapons' picture dropped (texture +0xb8 cleared, file +0xb0, buffer +0xb4)
uint32_t FE_BonusWeaponReleaseImage(uint32_t menu) {
    Pushed edi(t_ctx->edi);
    return ReleaseImage(menu, 0xB8, 0xB0, 0xB4, true);
}
uint32_t FE_BonusMainReleaseImage(uint32_t menu);

// the bonus materials' list moved, the picture loaded again (FE_BonusMainLoadImage) when it changed
uint32_t BonusMaterialsMenu_OnUp(uint32_t menu) { return MoveThenLoad(menu, 0xB0, 0x0031D9D0); }
uint32_t BonusMaterialsMenu_OnDown(uint32_t menu) { return MoveThenLoad(menu, 0xB4, 0x0031D9D0); }

// the materials' second row (+0x22 == 1) pages back through the movies (+0x7c), refreshed and loaded again
uint32_t BonusMaterialsMenu_OnLeft(uint32_t menu, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    if (at<int16_t>(menu, 0x22) != 1) return eax;
    eax = at<uint32_t>(menu, 0x7C);
    if (int32_t(eax) <= 0) return eax;
    at<uint32_t>(menu, 0x7C) = eax - 1;
    Method_fe_input(menu, 0x10);
    return Helper(0x0031D9D0, menu);
}

// ... and forward, below the count (+0x78): the pages looked at counted, +0x61 whether more are left to see
uint32_t BonusMaterialsMenu_OnRight(uint32_t menu, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    if (at<int16_t>(menu, 0x22) != 1) return eax;
    eax = at<uint32_t>(menu, 0x7C) + 1;
    if (int32_t(eax) >= int32_t(at<uint32_t>(menu, 0x78))) return eax;
    at<uint32_t>(menu, 0x7C) = eax;
    Method_fe_input(menu, 0x10);
    Helper(0x0031D9D0, menu);
    uint32_t seen = title_global<uint32_t>(kMaterialsSeen);
    eax = at<uint32_t>(menu, 0x7C);
    if (Wrap(seen - 1) < int32_t(eax)) {
        seen = eax + 1;
        title_global<uint32_t>(kMaterialsSeen) = seen;
    }
    const uint8_t more = seen != at<uint32_t>(menu, 0x78);
    at<uint8_t>(menu, 0x61) = more;
    return WithAl(eax, more);
}

// leaving the bonus materials: their picture dropped
uint32_t BonusMaterialsMenu_OnLeave(uint32_t menu) {
    Pushed esi(t_ctx->esi);
    return FE_BonusMainReleaseImage(menu);
}

// the bonus characters' list moved, the picture loaded again (FE_BonusCharacterLoadImage) when it changed; moving down
// counts the characters looked at and marks the seen ones (0x31d6b0, edi the menu)
uint32_t BonusCharactersMenu_OnUp(uint32_t menu) { return MoveThenLoad(menu, 0xB0, 0x0031D5B0); }

uint32_t BonusCharactersMenu_OnDown(uint32_t menu) {
    Pushed esi(t_ctx->esi);
    Pushed edi(t_ctx->edi);
    const int32_t old = Selected(menu);
    uint32_t eax = Method_fe_input(menu, 0xB4);
    eax = uint32_t(Selected(menu));
    if (int32_t(eax) == old) return eax;
    const uint32_t seen = title_global<uint32_t>(kCharactersSeen);
    eax += 1;
    if (int32_t(seen) < int32_t(eax)) title_global<uint32_t>(kCharactersSeen) = eax;
    eax = CallRegs(0x0031D6B0, {{kEax, eax}, {kEcx, seen}, {kEsi, uint32_t(old)}, {kEdi, menu}}, {});
    return CallRegs(0x0031D5B0, {{kEax, menu}, {kEsi, uint32_t(old)}, {kEdi, menu}}, {});
}

// leaving the bonus characters: their picture dropped (texture +0x7c kept, file +0x74, buffer +0x78), the first item
// selected
uint32_t BonusCharactersMenu_OnLeave(uint32_t menu) {
    Pushed esi(t_ctx->esi);
    const uint32_t eax = ReleaseImage(menu, 0x7C, 0x74, 0x78, false);
    (void)eax;
    return Method_fe_input(menu, 0x88, {0, 1});
}

// the bonus characters shown again: no picture (file -1, buffer and page 0), the first item selected, at least one
// character counted as seen, the labels (0x31d880) and the picture loaded, the selection restored
uint32_t BonusCharactersMenu_RestoreSelection(uint32_t menu) {
    uint32_t eax;
    {
        Pushed esi(t_ctx->esi);
        at<uint32_t>(menu, 0x74) = 0xFFFFFFFFu;
        at<uint32_t>(menu, 0x78) = 0;
        at<uint32_t>(menu, 0x7C) = 0;
        at<int16_t>(menu, 0x22) = 0;
        SelectFirst(menu, 0);
        if (int32_t(title_global<uint32_t>(kCharactersSeen)) < 1) title_global<uint32_t>(kCharactersSeen) = 1;
        Helper(0x0031D880, menu);
        eax = Helper(0x0031D5B0, menu);
    }
    return CallRegs(kRestoreSelection, {{kEcx, menu}, {kEsi, menu}, {kEax, eax}}, {});
}

// the bonus vehicles stepped left (2) or right (1)
uint32_t BonusVehiclesMenu_OnLeft(uint32_t menu, uint32_t eax) { return BonusVehiclesMenu_Step(menu, 2, eax); }
uint32_t BonusVehiclesMenu_OnRight(uint32_t menu, uint32_t eax) { return BonusVehiclesMenu_Step(menu, 1, eax); }

// A: the vehicle's picture shown (flag +0x88, FE_BonusVehicleLoadImage)
uint32_t BonusVehiclesMenu_OnA(uint32_t menu) { return BonusMenu_ShowPicture(menu, 0x88, true, 0x0031BF70); }

// B: the picture closed (FE_BonusVehicleReleaseImage, then loaded again) or the screen left
uint32_t BonusVehiclesMenu_OnBack(uint32_t menu, uint32_t eax) {
    return BonusMenu_Back(menu, 0x88, true, FE_BonusVehicleReleaseImage, 0x0031BF70, eax);
}

// leaving the bonus vehicles: the background fade (0x95f478, vtable +0x88) back to 1, the front end's help bar back
// to its text, the picture dropped, the first item selected and an open picture closed
uint32_t BonusVehiclesMenu_OnLeave(uint32_t menu) {
    Pushed esi(t_ctx->esi);
    uint32_t eax = Method_fe_input(title_global<uint32_t>(0x0095F478), 0x88, {0x3F800000});
    eax = MethodEdx_fe_input(at<uint32_t>(title_global<uint32_t>(0x0095F8F8), 0x1C), 0x6C, eax, {0x0082CAA4});
    FE_BonusVehicleReleaseImage(menu);
    eax = Method_fe_input(menu, 0x88, {0, 1});
    eax = WithAl(eax, at<uint8_t>(menu, 0x88));
    if (!(eax & 0xFF)) return eax;
    MethodEdx_fe_input(at<uint32_t>(menu, 0x38), 0x6C, eax, {kHelpBack});
    Method_fe_input(at<uint32_t>(menu, 0x38), 0x70, {0, 0});
    at<uint8_t>(menu, 0x88) = 0;
    FE_BonusVehicleReleaseImage(menu);
    return Helper(0x0031BF70, menu);
}

// the bonus vehicles shown again: the first item selected, the page (+0x70) 1, no picture, the category label
// (FE_BonusVehicleCategoryLabel, the menu in esi) and the picture loaded, the selection restored
uint32_t BonusVehiclesMenu_RestoreSelection(uint32_t menu, uint32_t eax) {
    {
        Pushed esi(t_ctx->esi);
        at<int16_t>(menu, 0x22) = 0;
        eax = MethodEdx_fe_input(menu, 0x88, at<uint32_t>(menu, 0), {0, 1});
        at<uint32_t>(menu, 0x70) = 1;
        at<uint8_t>(menu, 0x88) = 0;
        eax = HelperEsi(0x0031C5D0, menu, eax);
        eax = Helper(0x0031BF70, menu);
    }
    return CallRegs(kRestoreSelection, {{kEcx, menu}, {kEsi, menu}, {kEax, eax}}, {});
}

uint32_t BonusWeaponsMenu_OnLeft(uint32_t menu, uint32_t eax) { return BonusWeaponsMenu_Step(menu, 2, eax); }
uint32_t BonusWeaponsMenu_OnRight(uint32_t menu, uint32_t eax) { return BonusWeaponsMenu_Step(menu, 1, eax); }
uint32_t BonusWeaponsMenu_OnUp(uint32_t menu, uint32_t eax) { return BonusWeaponsMenu_Move(menu, 0xB0, eax); }
uint32_t BonusWeaponsMenu_OnDown(uint32_t menu, uint32_t eax) { return BonusWeaponsMenu_Move(menu, 0xB4, eax); }

// A: the weapon's picture shown (flag +0xac, FE_BonusWeaponLoadImage)
uint32_t BonusWeaponsMenu_OnA(uint32_t menu) { return BonusMenu_ShowPicture(menu, 0xAC, false, 0x0031CD50); }

// B: the picture closed or the screen left
uint32_t BonusWeaponsMenu_OnBack(uint32_t menu, uint32_t eax) {
    return BonusMenu_Back(menu, 0xAC, false, FE_BonusWeaponReleaseImage, 0x0031CD50, eax);
}

// leaving the bonus weapons: the picture dropped, the first item selected, an open picture closed
uint32_t BonusWeaponsMenu_OnLeave(uint32_t menu) {
    Pushed esi(t_ctx->esi);
    FE_BonusWeaponReleaseImage(menu);
    uint32_t eax = Method_fe_input(menu, 0x88, {0, 1});
    eax = WithAl(eax, at<uint8_t>(menu, 0xAC));
    if (!(eax & 0xFF)) return eax;
    MethodEdx_fe_input(at<uint32_t>(menu, 0x38), 0x6C, eax, {kHelpBack});
    at<uint8_t>(menu, 0xAC) = 0;
    FE_BonusWeaponReleaseImage(menu);
    return Helper(0x0031CD50, menu);
}

// the bonus weapons shown again: the first item selected, the page (+0x84) 1, no picture, the category labels
// (FE_BonusWeaponCategoryLabel) and the picture loaded, the selection restored
uint32_t BonusWeaponsMenu_RestoreSelection(uint32_t menu) {
    uint32_t eax;
    {
        Pushed esi(t_ctx->esi);
        at<int16_t>(menu, 0x22) = 0;
        eax = Method_fe_input(menu, 0x88, {0, 1});
        at<uint32_t>(menu, 0x84) = 1;
        at<uint8_t>(menu, 0xAC) = 0;
        Helper(0x0031D250, menu);
        eax = Helper(0x0031CD50, menu);
    }
    return CallRegs(kRestoreSelection, {{kEcx, menu}, {kEsi, menu}, {kEax, eax}}, {});
}

// the bonus concepts stepped right unless a picture is shown: the category's page counts (0x3129e0, eax 1), the
// labels (0x312b40) and the picture (FE_BonusConceptLoadImage)
uint32_t BonusConceptsMenu_OnRight(uint32_t menu, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    eax = WithAl(eax, at<uint8_t>(menu, 0xC0));
    if (eax & 0xFF) return eax;
    eax = CallRegs(0x003129E0, {{kEax, 1}, {kEcx, menu}, {kEsi, menu}}, {menu});
    CallRegs(0x00312B40, {{kEax, eax}, {kEsi, menu}}, {menu});
    return Helper(0x0031B730, menu);
}

// ... left: the selected category's page (+0x8c, 13 of them) back by one, not below 1
uint32_t BonusConceptsMenu_OnLeft(uint32_t menu, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    eax = WithAl(eax, at<uint8_t>(menu, 0xC0));
    if (eax & 0xFF) return eax;
    uint32_t edx = 0;
    for (int32_t i = 0; i < 13; i++) {
        edx = uint32_t(Selected(menu));
        if (i == int32_t(edx)) {
            edx = at<uint32_t>(menu, 0x8C + i * 4);
            if (int32_t(edx) > 1) at<uint32_t>(menu, 0x8C + i * 4) = --edx;
        }
    }
    CallRegs(0x00312B40, {{kEax, menu + 0xC0}, {kEcx, 13}, {&X86Context::edx, edx}, {kEsi, menu}}, {menu});
    return Helper(0x0031B730, menu);
}

// A: the concept's picture shown (flag +0xc0, FE_BonusConceptLoadImage)
uint32_t BonusConceptsMenu_OnA(uint32_t menu) { return BonusMenu_ShowPicture(menu, 0xC0, true, 0x0031B730); }

// B: the picture closed or the screen left
uint32_t BonusConceptsMenu_OnBack(uint32_t menu, uint32_t eax) {
    return BonusMenu_Back(menu, 0xC0, true, FE_BonusConceptReleaseImage, 0x0031B730, eax);
}

// leaving the bonus concepts: the picture dropped, the first item selected, an open picture closed
uint32_t BonusConceptsMenu_OnLeave(uint32_t menu) {
    Pushed esi(t_ctx->esi);
    FE_BonusConceptReleaseImage(menu);
    uint32_t eax = Method_fe_input(menu, 0x88, {0, 1});
    eax = WithAl(eax, at<uint8_t>(menu, 0xC0));
    if (!(eax & 0xFF)) return eax;
    MethodEdx_fe_input(at<uint32_t>(menu, 0x38), 0x6C, eax, {kHelpBack});
    Method_fe_input(at<uint32_t>(menu, 0x38), 0x70, {0, 0});
    at<uint8_t>(menu, 0xC0) = 0;
    FE_BonusConceptReleaseImage(menu);
    return Helper(0x0031B730, menu);
}
}  // namespace
#define FE_HANDLER(addr, call)       \
    DECOMP_FUNC(addr) {              \
        ctx.eax = decomp::call;      \
        ctx.esp += 4 + 4;            \
    }
FE_HANDLER(0031DCE0, BonusMaterialsMenu_OnUp(ctx.ecx))
FE_HANDLER(0031DCB0, BonusMaterialsMenu_OnDown(ctx.ecx))
FE_HANDLER(0031DD60, BonusMaterialsMenu_OnLeft(ctx.ecx, ctx.eax))
FE_HANDLER(0031DD10, BonusMaterialsMenu_OnRight(ctx.ecx, ctx.eax))
FE_HANDLER(00312D50, BonusMaterialsMenu_OnLeave(ctx.ecx))
FE_HANDLER(0031D730, BonusCharactersMenu_OnUp(ctx.ecx))
FE_HANDLER(0031D6F0, BonusCharactersMenu_OnDown(ctx.ecx))
FE_HANDLER(00312CF0, BonusCharactersMenu_OnLeave(ctx.ecx))
FE_HANDLER(0031C290, BonusVehiclesMenu_OnLeft(ctx.ecx, ctx.eax))
FE_HANDLER(0031C260, BonusVehiclesMenu_OnRight(ctx.ecx, ctx.eax))
FE_HANDLER(000131C0, BonusVehiclesMenu_OnA(ctx.ecx))
FE_HANDLER(00013170, BonusVehiclesMenu_OnBack(ctx.ecx, ctx.eax))
FE_HANDLER(0031C7B0, BonusVehiclesMenu_OnLeave(ctx.ecx))
FE_HANDLER(0031D060, BonusWeaponsMenu_OnLeft(ctx.ecx, ctx.eax))
FE_HANDLER(0031D030, BonusWeaponsMenu_OnRight(ctx.ecx, ctx.eax))
FE_HANDLER(0031D0D0, BonusWeaponsMenu_OnUp(ctx.ecx, ctx.eax))
FE_HANDLER(0031D090, BonusWeaponsMenu_OnDown(ctx.ecx, ctx.eax))
FE_HANDLER(00013120, BonusWeaponsMenu_OnA(ctx.ecx))
FE_HANDLER(000130D0, BonusWeaponsMenu_OnBack(ctx.ecx, ctx.eax))
FE_HANDLER(0031D520, BonusWeaponsMenu_OnLeave(ctx.ecx))
FE_HANDLER(0031B960, BonusConceptsMenu_OnLeft(ctx.ecx, ctx.eax))
FE_HANDLER(0031B930, BonusConceptsMenu_OnRight(ctx.ecx, ctx.eax))
FE_HANDLER(00013250, BonusConceptsMenu_OnA(ctx.ecx))
FE_HANDLER(00013200, BonusConceptsMenu_OnBack(ctx.ecx, ctx.eax))
FE_HANDLER(0031BBC0, BonusConceptsMenu_OnLeave(ctx.ecx))

// shown again: the menu in ecx, no stack argument
DECOMP_FUNC(0031D980) {
    ctx.eax = decomp::BonusCharactersMenu_RestoreSelection(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0031C830) {
    ctx.eax = decomp::BonusVehiclesMenu_RestoreSelection(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0031D570) {
    ctx.eax = decomp::BonusWeaponsMenu_RestoreSelection(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}
namespace decomp {
namespace {

constexpr uint32_t kConceptsSeen = 0x008DCED8;  // the concept pages looked at, one word per level (13)
constexpr uint32_t kVehiclesSeen = 0x008DCEB8;  // the vehicle pages looked at, one word per category (6)

// the bonus concepts moved up or down unless a picture is shown (+0xc0); a newly selected level starts at page 1
// (+0x8c, one word per level), the pages looked at kept as the largest seen, the labels (0x312b40) and the picture
// (FE_BonusConceptLoadImage) refreshed
uint32_t BonusConceptsMenu_Move(uint32_t menu, uint32_t slot, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    eax = WithAl(eax, at<uint8_t>(menu, 0xC0));
    if (eax & 0xFF) return eax;
    Pushed edi(t_ctx->edi);
    const int32_t old = Selected(menu);
    Method_fe_input(menu, slot);
    const int32_t now = Selected(menu);
    if (now == old) return uint32_t(now);
    if (at<uint32_t>(menu, 0x8C + uint32_t(now) * 4) == 0) at<uint32_t>(menu, 0x8C + uint32_t(now) * 4) = 1;
    uint32_t pages = 0;
    for (uint32_t i = 0; i < 13; i++) {
        pages = at<uint32_t>(menu, 0x8C + i * 4);
        if (int32_t(title_global<uint32_t>(kConceptsSeen + i * 4)) < int32_t(pages))
            title_global<uint32_t>(kConceptsSeen + i * 4) = pages;
    }
    CallRegs(0x00312B40,
             {{kEax, kConceptsSeen + 13 * 4}, {kEcx, pages}, {&X86Context::edx, menu + 0x8C + 13 * 4}, {kEsi, menu},
              {kEdi, uint32_t(old)}},
             {menu});
    return CallRegs(0x0031B730, {{kEax, menu}, {kEsi, menu}, {kEdi, uint32_t(old)}}, {});
}

// the bonus vehicles moved up or down unless a picture is shown (+0x88); a newly selected category starts at page 1
// (+0x70, one word per category), the pages looked at kept as the largest seen (the game's order of the six words:
// +0x70, +0x74, +0x80, +0x7c, +0x78, +0x84), the labels (0x31c0e0) and the picture (FE_BonusVehicleLoadImage)
uint32_t BonusVehiclesMenu_Move(uint32_t menu, uint32_t slot, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    eax = WithAl(eax, at<uint8_t>(menu, 0x88));
    if (eax & 0xFF) return eax;
    int32_t old, now;
    {
        Pushed edi(t_ctx->edi);
        old = Selected(menu);
        Method_fe_input(menu, slot);
        now = Selected(menu);
    }
    if (now == old) return uint32_t(now);
    const uint32_t count = at<uint32_t>(menu, 0x70 + uint32_t(now) * 4);
    if (count == 0) at<uint32_t>(menu, 0x70 + uint32_t(now) * 4) = 1;
    static constexpr uint32_t kOrder[6] = {0x70, 0x74, 0x80, 0x7C, 0x78, 0x84};
    for (uint32_t i = 0; i < 6; i++) {
        eax = at<uint32_t>(menu, kOrder[i]);
        if (int32_t(title_global<uint32_t>(kVehiclesSeen + i * 4)) < int32_t(eax))
            title_global<uint32_t>(kVehiclesSeen + i * 4) = eax;
    }
    CallRegs(0x0031C0E0, {{kEax, eax}, {kEcx, count}, {kEsi, menu}}, {menu});
    return CallRegs(0x0031BF70, {{kEax, menu}, {kEsi, menu}}, {});
}
}  // namespace
}  // namespace

FE_HANDLER(0031B9B0, BonusConceptsMenu_Move(ctx.ecx, 0xB4, ctx.eax))
FE_HANDLER(0031BA20, BonusConceptsMenu_Move(ctx.ecx, 0xB0, ctx.eax))
FE_HANDLER(0031C2C0, BonusVehiclesMenu_Move(ctx.ecx, 0xB4, ctx.eax))
FE_HANDLER(0031C380, BonusVehiclesMenu_Move(ctx.ecx, 0xB0, ctx.eax))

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
uint32_t BonusMaterialsMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x0082A708, 0x34, false, {{0x38, false}}); }

// panel +0x34 (cleared), child +0x38 (cleared), child +0x44 (cleared)
uint32_t BonusWeaponsMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00828868, 0x34, true, {{0x38, true}, {0x44, true}}); }

// panel +0x34, child +0x38
uint32_t BonusConceptsMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00828F98, 0x34, false, {{0x38, false}}); }

// panel +0x34, child +0x38, child +0x44
uint32_t BonusVehiclesMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00829AB8, 0x34, false, {{0x38, false}, {0x44, false}}); }

// panel +0x34, child +0x38, child +0x6C, child +0x70
uint32_t BonusCharactersMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00829728, 0x34, false, {{0x38, false}, {0x6C, false}, {0x70, false}}); }
}  // namespace

DECOMP_FUNC(00012F80) {
    ctx.eax = decomp::BonusMaterialsMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00013050) {
    ctx.eax = decomp::BonusWeaponsMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00330A40) {
    ctx.eax = decomp::BonusConceptsMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00330B30) {
    ctx.eax = decomp::BonusVehiclesMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00330CD0) {
    ctx.eax = decomp::BonusCharactersMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00013020) {
    const uint32_t menu = ctx.ecx;
    decomp::BonusMaterialsMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00013150) {
    const uint32_t menu = ctx.ecx;
    decomp::BonusWeaponsMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000137C0) {
    const uint32_t menu = ctx.ecx;
    decomp::BonusCharactersMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000137E0) {
    const uint32_t menu = ctx.ecx;
    decomp::BonusVehiclesMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00013800) {
    const uint32_t menu = ctx.ecx;
    decomp::BonusConceptsMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}
