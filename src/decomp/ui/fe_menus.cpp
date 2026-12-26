// ui / fe_menus: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include <utility>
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
namespace {

// the usual front-end menu: count items, 320 by 240, word 8, no flags
void MenuInit(uint32_t self, uint32_t owner, int32_t count) { UIMenu_Init(self, count, owner, 0x140, 0xF0, 8, 0); }
}  // namespace

// the Xbox Live menus (3 items): InGameLiveOptionsMenu (vtable 0x0083c8e0, +0x33 9) and XboxLiveMenu (vtable
// 0x0083c7e0, +0x33 5, flag 0x80)
uint32_t LiveMenu_Construct(uint32_t self, uint32_t owner, uint32_t vtable, uint8_t mode, bool flag) {
    MenuInit(self, owner, 3);
    if (flag) at<uint8_t>(self, 0x2A) |= 0x80;
    Zero8(self, {0x40, 0x48, 0x49});
    Zero32(self, {0x44, 0x34, 0x38});
    at<uint32_t>(self, 0) = vtable;
    at<uint32_t>(self, 0x3C) = 0xFFFFFFFF;
    at<uint8_t>(self, 0x33) = mode;
    return self;
}

// LoadMaubeugeMenu_Construct (no items, vtable 0x008295a0): +0x33, +0x34, +0x38, +0x3c and +0x40 cleared
uint32_t LoadMaubeugeMenu_Construct(uint32_t self, uint32_t owner) {
    MenuInit(self, owner, 0);
    at<uint8_t>(self, 0x33) = 0;
    at<uint32_t>(self, 0x34) = 0;
    at<uint8_t>(self, 0x38) = 0;
    Zero32(self, {0x3C, 0x40});
    at<uint32_t>(self, 0) = 0x008295A0;
    return self;
}

// MissionSuccessFailMenu_Construct (3 items, vtable 0x00828d18): its backdrop quad (+0x60) set up over the whole
// 640x480 screen, alpha 300 and black
uint32_t MissionSuccessFailMenu_Construct(uint32_t self, uint32_t owner) {
    MenuInit(self, owner, 3);
    const uint32_t quad = self + 0x60;
    at<uint32_t>(self, 0) = 0x00828D18;
    at<uint8_t>(self, 0x33) = 0;
    Zero32(self, {0x34, 0x38, 0x58, 0x3C});
    Zero8(self, {0x5C, 0x54, 0x5D});
    at<uint8_t>(self, 0x55) = 1;
    Call(0x0005DDB0, {quad});
    Call(0x0005DED0, {quad, 0, 0, 0x44200000, 0x43F00000});
    Call(0x0005DF20, {quad, 0x43960000});
    Call(0x0005DEB0, {quad, 0xFF000000});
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
MENU_CTOR(00223E80, decomp::LiveMenu_Construct(self, owner, 0x0083C8E0, 9, false))
MENU_CTOR(00330E80, decomp::LoadMaubeugeMenu_Construct(self, owner))
MENU_CTOR(00330820, decomp::MissionSuccessFailMenu_Construct(self, owner))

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

constexpr uint32_t kDialogMgr = 0x0095F900;      // the dialog manager
constexpr uint32_t kShowDialog = 0x003319E0;     // UI_ShowDialog (eax the title; manager, 0, 0, text, flag; ret 0x14)
constexpr uint32_t kAddButton = 0x00012320;      // UI_DialogAddButton (eax the manager; text, callback; ret 8)
constexpr uint32_t kCvarSet = 0x0029C030;        // Cvar_Set2 (cdecl)
constexpr uint32_t kExecCommand = 0x002B1EB0;    // Cmd_ExecuteRegisteredCommand (eax the name)
constexpr uint32_t kEmpty = 0x0082DFEB;          // ""
constexpr uint32_t kTextYes = 0x0082C8B8;        // "MEM_DIALOG_YES"
constexpr uint32_t kTextNo = 0x0082C8A8;         // "MEM_DIALOG_NO"
constexpr uint32_t kReboot = 0x0082C894;         // "reboot"
constexpr uint32_t kReloading = 0x0082C89C;      // "g_reloading"
constexpr uint32_t kOne = 0x0082E058;            // "1"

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

uint32_t Mgr() { return title_global<uint32_t>(kDialogMgr); }

// the manager's current dialog
uint32_t CurrentDialog() {
    const uint32_t mgr = Mgr();
    return at<uint32_t>(at<uint32_t>(mgr, 4), at<uint32_t>(mgr, 0xC) != 0 ? 4 : 0);
}

// a method of a game object by its vtable slot (thiscall: the object in ecx)
uint32_t VCall(uint32_t object, uint32_t slot, std::initializer_list<uint32_t> args = {}) {
    return CallReg(&X86Context::ecx, object, at<uint32_t>(at<uint32_t>(object, 0), slot), args);
}

// a message opened in the manager: its title text, no body
void ShowDialog(uint32_t title) { CallEax(kShowDialog, title, {Mgr(), 0, 0, kEmpty, 1}); }

// the current dialog's next button: its text (+0x30), its callback, shown (+0x20, 0), the count raised (the game's
// UI_DialogAddButton, written out in place)
void AddButton(uint32_t text, uint32_t callback) {
    const uint32_t dialog = CurrentDialog();
    const auto item = [&] { return at<uint32_t>(at<uint32_t>(dialog, 4), at<uint32_t>(dialog, 0x34) * 4); };
    VCall(item(), 0x30, {text});
    at<uint32_t>(dialog, 0x38 + at<uint32_t>(dialog, 0x34) * 4) = callback;
    VCall(item(), 0x20, {0});
    at<uint32_t>(dialog, 0x34) += 1;
}

// the current dialog's first button made the default
void SetDefaultButton() {
    const uint32_t dialog = CurrentDialog();
    at<uint16_t>(dialog, 0x22) = 1;
    at<uint8_t>(dialog, 0x5A) = 1;
}

// the current dialog laid out (Dialog_LayoutButtons with the flag 1); eax its
uint32_t Layout() {
    return CallRegs(0x0031F4B0, {{&X86Context::eax, 1}, {&X86Context::edi, CurrentDialog()}}, {});
}

// a question with YES and NO buttons, YES the default
uint32_t ShowYesNoDialog(uint32_t title, uint32_t yes, uint32_t no) {
    ShowDialog(title);
    AddButton(kTextYes, yes);
    AddButton(kTextNo, no);
    SetDefaultButton();
    return Layout();
}

uint32_t PauseMenu_ShowRestartDialog() {
    Frame frame({t_ctx->esi, t_ctx->edi});
    return ShowYesNoDialog(0x0082C880, 0x0032DC70, 0x0030E6A0);  // "MEM_RESTART_WARNING"
}

uint32_t PauseMenu_ShowQuitDialog() {
    Frame frame({t_ctx->esi, t_ctx->edi});
    return ShowYesNoDialog(0x0082C8C8, 0x0032DD00, 0x0030E6A0);  // "MEM_QUIT_WARNING"
}

// the in-game Live questions: "a friend's game joined?" and "boot to the dashboard?", with the in-game YES and NO;
// the dialog contents (+0x1c) marked in-game (+0x45). The dashboard one then clears the Live state's 0x44cb flag
// (0x95f6fc); eax that state
uint32_t InGameLiveDialog(uint32_t title, uint32_t yes, uint32_t no) {
    ShowDialog(title);
    AddButton(0x0082C9D8, yes);  // "INGAME_DIALOG_YES"
    AddButton(0x0082C9C4, no);   // "INGAME_DIALOG_NO"
    if (const uint32_t contents = at<uint32_t>(Mgr(), 0x1C)) at<uint8_t>(contents, 0x45) = 1;
    SetDefaultButton();
    return Layout();
}

uint32_t InGameLiveOptionsMenu_ShowConfirmDialog() {
    Frame frame({t_ctx->esi, t_ctx->edi});
    return InGameLiveDialog(0x0083C9A4, 0x0002BD10, 0x00024220);  // "MEM_CONFIRM_FRIEND_JOIN"
}

uint32_t InGameLiveOptionsMenu_ShowDashboardDialog() {
    Frame frame({t_ctx->esi, t_ctx->edi});
    InGameLiveDialog(0x0083C9BC, 0x002226C0, 0x00223A20);  // "MEM_BOOT_DASH"
    const uint32_t live = title_global<uint32_t>(0x0095F6FC);
    at<uint8_t>(live, 0x44CB) = 0;
    return live;
}

// MissionSuccessFailMenu_ShowRetryDialog: the mission end screen's question. In the reload mode (0x8dd1cf) "quit?"
// with YES reloading; else, when the menu (on the stack) has no checkpoint (+0x58), "save and quit?" with YES
// reloading the checkpoint and NO reloading; else "quit?" with YES reloading. YES the default
uint32_t MissionSuccessFailMenu_ShowRetryDialog(uint32_t menu) {
    X86Context& c = *t_ctx;
    Frame frame({c.ebx, c.esi, c.edi});
    if (title_global<uint8_t>(0x008DD1CF) == 1) {
        ShowDialog(0x0082C8C8);  // "MEM_QUIT_WARNING"
        AddButton(kTextYes, 0x0032D340);
        AddButton(kTextNo, 0x0030CF90);
    } else if (at<uint32_t>(menu, 0x58) == 0) {
        ShowDialog(0x0082ABCC);  // "MEM_SAVE_QUIT"
        CallEax(kAddButton, Mgr(), {kTextYes, 0x003307A0});
        CallEax(kAddButton, Mgr(), {kTextNo, 0x0032D340});
    } else {
        ShowDialog(0x0082C8C8);
        CallEax(kAddButton, Mgr(), {kTextYes, 0x0032D340});
        CallEax(kAddButton, Mgr(), {kTextNo, 0x0030CF90});
    }
    const uint32_t dialog = CurrentDialog();
    at<uint8_t>(dialog, 0x5A) = 1;
    at<uint16_t>(dialog, 0x22) = 1;
    return Layout();
}

}  // namespace
}  // namespace

DECOMP_FUNC(00336490) {
    ctx.eax = decomp::PauseMenu_ShowRestartDialog();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00336580) {
    ctx.eax = decomp::PauseMenu_ShowQuitDialog();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00224060) {
    ctx.eax = decomp::InGameLiveOptionsMenu_ShowConfirmDialog();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00224160) {
    ctx.eax = decomp::InGameLiveOptionsMenu_ShowDashboardDialog();
    decomp::ReturnCdecl(ctx);
}

// the menu on the stack (ret 4)
DECOMP_FUNC(00334070) {
    ctx.eax = decomp::MissionSuccessFailMenu_ShowRetryDialog(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// MissionSuccessFailMenu_OnRetryYes: the reload flag 0x95ee08 and g_reloading set, the "reboot" command run; al 0
static void MissionSuccessFailMenu_OnRetryYes(X86Context& c) {
    Push(c, 0x1u);  // 0032D340 push 0x01
    Push(c, 0x82E058u);  // 0032D342 push 0x82E058
    Push(c, 0x82C89Cu);  // 0032D347 push 0x82C89C
    W8(0x95EE08u, uint8_t(0x1u));  // 0032D34C mov byte ptr [0x0095EE08], 0x01
    CallAt(c, 0x0029C030, 0x0032D358);  // 0032D353 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 0032D358 add esp, 0x0C
    c.eax = 0x82C894u;  // 0032D35B mov eax, 0x82C894
    CallAt(c, 0x002B1EB0, 0x0032D365);  // 0032D360 call 0x002B1EB0
    SetLow8(c.eax, 0u);  // 0032D365 xor al, al
    return Ret(c);  // 0032D367 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0032D340) { decomp::exact::MissionSuccessFailMenu_OnRetryYes(ctx); }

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

// an object's draw (+0x3c) when there is one
void DrawIf(uint32_t object, bool edx) {
    if (!object) return;
    if (edx) MethodEdx(object, 0x3C, object);
    else Method_fe_draw(object, 0x3C);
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
uint32_t DrawMovieFrame(uint32_t eax);

// a chapter loading screen drawn: the title's alpha 0 (+0x7c), the panel, the items, the chapter text (+0x3c), then
// the mission texts' text drawn once per mission (+0x44 on +0x4c) and the current chapter's once per chapter
uint32_t LoadingScreen_Draw(uint32_t menu, uint32_t title, uint32_t chapter, uint32_t missions, uint32_t chapter_text, uint32_t chapters) {
    Depth depth(8);
    uint32_t eax = Method_fe_draw(at<uint32_t>(menu, title), 0x7C, {0});
    if (const uint32_t panel = at<uint32_t>(menu, 0x34)) eax = CallPanelDraw(panel);
    eax = CallMenuDraw(menu, eax);
    eax = MethodEdx(at<uint32_t>(menu, chapter), 0x3C, eax);
    for (uint32_t i = 0; i < missions; i++) eax = Method_fe_draw(at<uint32_t>(menu, 0x4C), 0x44);
    for (uint32_t i = 0; i < chapters; i++) eax = MethodEdx(at<uint32_t>(menu, chapter_text), 0x44, eax);
    return eax;
}

// the Maubeuge loading screen: the title's alpha 0 (+0x50), the panel, the items, the chapter text (+0x58), its three
// texts (+0x44..+0x4c)
uint32_t LoadMaubeugeMenu_Draw(uint32_t menu) {
    Depth depth(8);
    uint32_t eax = Method_fe_draw(at<uint32_t>(menu, 0x50), 0x7C, {0});
    if (const uint32_t panel = at<uint32_t>(menu, 0x34)) eax = CallPanelDraw(panel);
    eax = CallMenuDraw(menu, eax);
    eax = MethodEdx(at<uint32_t>(menu, 0x58), 0x3C, eax);
    for (uint32_t i = 0; i < 3; i++) eax = Method_fe_draw(at<uint32_t>(menu, 0x44 + i * 4), 0x44);
    return eax;
}

// the pause menu: its objects +0x38 and +0x3c, the panel, the items
uint32_t PauseMenu_Draw(uint32_t menu) {
    uint32_t eax;
    {
        Depth depth(8);
        eax = at<uint32_t>(menu, 0x38);
        if (eax) eax = Method_fe_draw(eax, 0x3C);
        if (const uint32_t object = at<uint32_t>(menu, 0x3C)) eax = MethodEdx(object, 0x3C, object);
        else eax = 0;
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
        if (eax) eax = Method_fe_draw(eax, 0x3C);
        eax = DrawMovieFrame(eax);
    }
    return UIMenu_Draw(menu, eax);
}
}  // namespace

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

// InGameLiveOptionsMenu_Draw, XboxLiveMenu_Draw
DECOMP_FUNC(002226E0) {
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
}  // namespace

// the pause menu wraps between its first and fifth items
uint32_t PauseMenu_OnDown(uint32_t menu) { return MoveWrapping(menu, 0xB4, 4, 0); }
uint32_t PauseMenu_OnUp(uint32_t menu) { return MoveWrapping(menu, 0xB0, 0, 4); }
}  // namespace
#define FE_HANDLER(addr, call)       \
    DECOMP_FUNC(addr) {              \
        ctx.eax = decomp::call;      \
        ctx.esp += 4 + 4;            \
    }
FE_HANDLER(00313C80, PauseMenu_OnDown(ctx.ecx))
FE_HANDLER(00313CB0, PauseMenu_OnUp(ctx.ecx))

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

uint32_t Panel_Delete(uint32_t panel);  // ui_menu.cpp
uint32_t UIMenu_Dtor(uint32_t menu);    // ui_menu.cpp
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

// panel +0x34
uint32_t PauseMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x008289F8, 0x34, false, {}); }

// panel +0x34
uint32_t LoadingMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00829180, 0x34, false, {}); }

// panel +0x34
uint32_t LoadAfricaMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x0082A1F8, 0x34, false, {}); }

// panel +0x34
uint32_t LoadSicilyMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00828718, 0x34, false, {}); }

// panel +0x34
uint32_t LoadMaubeugeMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x008295A0, 0x34, false, {}); }

// panel +0x34, child +0x38, child +0x3C
uint32_t MissionSuccessFailMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00828D18, 0x34, false, {{0x38, false}, {0x3C, false}}); }

// panel +0x34, child +0x38
uint32_t InGameLiveOptionsMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x0083C8E0, 0x34, false, {{0x38, false}}); }
}  // namespace

DECOMP_FUNC(00012B80) {
    ctx.eax = decomp::PauseMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00012CA0) {
    ctx.eax = decomp::LoadingMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00012D20) {
    ctx.eax = decomp::LoadAfricaMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00012DA0) {
    ctx.eax = decomp::LoadSicilyMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00012E20) {
    ctx.eax = decomp::LoadMaubeugeMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00013330) {
    ctx.eax = decomp::MissionSuccessFailMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00223E10) {
    ctx.eax = decomp::InGameLiveOptionsMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00012BE0) {
    const uint32_t menu = ctx.ecx;
    decomp::PauseMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00012D00) {
    const uint32_t menu = ctx.ecx;
    decomp::LoadingMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00012D80) {
    const uint32_t menu = ctx.ecx;
    decomp::LoadAfricaMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00012E00) {
    const uint32_t menu = ctx.ecx;
    decomp::LoadSicilyMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00012E80) {
    const uint32_t menu = ctx.ecx;
    decomp::LoadMaubeugeMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000133B0) {
    const uint32_t menu = ctx.ecx;
    decomp::MissionSuccessFailMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void InGameLiveOptionsMenu_Dtor(X86Context& c) {
    Push(c, c.esi);  // 0002BD30 push esi
    c.esi = c.ecx;  // 0002BD31 mov esi, ecx
    c.eax = c.esi;  // 0002BD33 mov eax, esi
    CallAt(c, 0x00223E10, 0x0002BD3A);  // 0002BD35 call 0x00223E10
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0002BD3F jz 0x0002BD4A
        Push(c, c.esi);  // 0002BD41 push esi
        CallAt(c, 0x000428D0, 0x0002BD47);  // 0002BD42 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0002BD47 add esp, 0x04
    }
    c.eax = c.esi;  // 0002BD4A mov eax, esi
    c.esi = Pop(c);  // 0002BD4C pop esi
    return Ret(c, 0x4);  // 0002BD4D ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(0002BD30) { decomp::exact::InGameLiveOptionsMenu_Dtor(ctx); }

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

constexpr uint32_t kRestoreSelection = 0x00314B20;  // UIMenu_RestoreSelection (ecx the menu)
constexpr uint32_t kMissionText = 0x0082BCF4;       // the loading screens' mission text
constexpr uint32_t kChapter = 0x008DCE48;           // the chapter reached
constexpr uint32_t X86Context::*kEdx = &X86Context::edx;
constexpr uint32_t X86Context::*kEbx = &X86Context::ebx;
constexpr uint32_t X86Context::*kEdi = &X86Context::edi;

// the game's stack depth for the life of the scope (its sub esp)
struct StackDepth {
    uint32_t saved;
    explicit StackDepth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~StackDepth() { t_ctx->esp = saved; }
};

uint32_t Vtable(uint32_t object) { return at<uint32_t>(object, 0); }
uint32_t Slot(uint32_t object, uint32_t slot) { return at<uint32_t>(Vtable(object), slot); }

// the selection restored through the game's own call (ecx the menu, the given register the menu too)
uint32_t RestoreSelection(uint32_t menu, uint32_t X86Context::*reg) {
    return CallRegs(kRestoreSelection, {{kEcx, menu}, {reg, menu}}, {});
}

// Maubeuge's loading screen shown again: the selection restored, its flag (+0x38) cleared, the mission text set, the
// first picture (+0x44) shown and the next two (+0x48, +0x4c) hidden, the mission (+0x3c) 0
uint32_t LoadMaubeugeMenu_RestoreSelection(uint32_t menu) {
    Pushed esi(t_ctx->esi);
    uint32_t eax = RestoreSelection(menu, kEsi);
    at<uint8_t>(menu, 0x38) = 0;
    uint32_t o = at<uint32_t>(menu, 0x58);
    eax = CallRegs(Slot(o, 0x6C), {{kEcx, o}, {kEax, Vtable(o)}, {kEsi, menu}}, {kMissionText});
    o = at<uint32_t>(menu, 0x44);
    eax = CallRegs(Slot(o, 0x7C), {{kEcx, o}, {kEax, eax}, {kEdx, Vtable(o)}, {kEsi, menu}}, {0x3F800000});  // 1.0f
    o = at<uint32_t>(menu, 0x48);
    eax = CallRegs(Slot(o, 0x7C), {{kEcx, o}, {kEax, Vtable(o)}, {kEsi, menu}}, {0});
    o = at<uint32_t>(menu, 0x4C);
    eax = CallRegs(Slot(o, 0x7C), {{kEcx, o}, {kEax, eax}, {kEdx, Vtable(o)}, {kEsi, menu}}, {0});
    at<uint32_t>(menu, 0x3C) = 0;
    return eax;
}

// a loading screen's missions for the chapter reached: the first (+0x3c) and the count (+0x40); when the first is 1 or
// more, the missions before it shown (show: eax the first - 1, bl 1, edi the menu). The last entry matches its
// chapter and every later one when or_later
struct MissionRange {
    uint32_t chapter, first, last;
};
template <size_t N>
uint32_t LoadMenu_SetMissionRange(uint32_t menu, const MissionRange (&ranges)[N], bool or_later, uint32_t show) {
    Pushed edi(t_ctx->edi);
    const int32_t chapter = title_global<int32_t>(kChapter);
    uint32_t eax = 0;
    for (size_t i = 0; i < N; i++) {
        const bool last = i + 1 == N;
        if (last && or_later ? chapter >= int32_t(ranges[i].chapter) : chapter == int32_t(ranges[i].chapter)) {
            at<uint32_t>(menu, 0x3C) = ranges[i].first;
            eax = ranges[i].last;
            break;
        }
    }
    const uint32_t first = at<uint32_t>(menu, 0x3C);
    eax = eax - first + 1;
    at<uint32_t>(menu, 0x40) = eax;
    if (int32_t(first) < 1) return eax;
    Pushed ebx(t_ctx->ebx);
    const uint32_t bl = (t_ctx->ebx & ~0xFFu) | 1;
    return CallRegs(show, {{kEax, first - 1}, {kEcx, first}, {kEbx, bl}, {kEdi, menu}}, {});
}

// a loading screen with a mission list shown again: the selection restored, its flag (+0x38), count and first mission
// cleared, its elements hidden (clear, ebx the menu), the mission text (on text) set, then the chapter's missions
template <size_t N>
uint32_t LoadMenu_RestoreSelection(uint32_t menu, uint32_t clear, uint32_t text, const MissionRange (&ranges)[N],
                                   bool or_later, uint32_t show) {
    {
        Pushed ebx(t_ctx->ebx);
        RestoreSelection(menu, kEbx);
        at<uint8_t>(menu, 0x38) = 0;
        at<uint32_t>(menu, 0x40) = 0;
        at<uint32_t>(menu, 0x3C) = 0;
        CallRegs(clear, {{kEax, 0}, {kEbx, menu}}, {});
        const uint32_t o = at<uint32_t>(menu, text);
        CallRegs(Slot(o, 0x6C), {{kEcx, o}, {kEax, Vtable(o)}, {kEbx, menu}}, {kMissionText});
    }
    return LoadMenu_SetMissionRange(menu, ranges, or_later, show);
}

constexpr MissionRange kSicily[] = {{6, 0, 5}, {7, 6, 0x0B}, {8, 0x0C, 0x12}};
constexpr MissionRange kAfrica[] = {{1, 0, 0x0C}, {2, 0x0D, 0x1D}, {3, 0x1E, 0x22}, {4, 0x23, 0x26}, {5, 0x27, 0x2F}};
constexpr MissionRange kLoading[] = {{9, 0, 0x0A}, {0x0A, 0x0B, 0x1A}, {0x0B, 0x1B, 0x20}, {0x0C, 0x21, 0x26},
                                     {0x0D, 0x27, 0x29}};

// Sicily's (LoadSicilyMenu_ClearElements, text +0xa8, its missions shown by 0x313120)
uint32_t LoadSicilyMenu_RestoreSelection(uint32_t menu) {
    return LoadMenu_RestoreSelection(menu, 0x0030DE20, 0xA8, kSicily, false, 0x00313120);
}

// Africa's (LoadAfricaMenu_ClearElements, text +0x124, shown by 0x313360)
uint32_t LoadAfricaMenu_RestoreSelection(uint32_t menu) {
    return LoadMenu_RestoreSelection(menu, 0x0030DE90, 0x124, kAfrica, true, 0x00313360);
}

// the last campaign's (LoadingMenu_ClearElements, text +0x10c, shown by 0x313610)
uint32_t LoadingMenu_RestoreSelection(uint32_t menu) {
    return LoadMenu_RestoreSelection(menu, 0x0030DF00, 0x10C, kLoading, true, 0x00313610);
}

// the bonus characters' locks (+0x60, one byte each of seven): a character past the number seen (the bests' 17th
// value, FE_GetStoredBests into the frame) that refuses selection (its +0x24) is locked. eax the last call's, else the
// frame's address
uint32_t FE_BonusCharacterLocks(uint32_t menu) {
    X86Context& c = *t_ctx;
    StackDepth frame(0x48);
    const uint32_t bests = c.esp;
    Pushed ebp(c.ebp);
    Pushed esi(c.esi);
    uint32_t eax = CallRegs(0x00312D60, {{kEax, bests}, {kEdi, menu}}, {});
    const int32_t seen = at<int32_t>(bests, 0x40);
    for (int32_t i = 0; i < 7; i++) {
        uint8_t locked = 0;
        if (seen <= i) {
            const uint32_t items = at<uint32_t>(menu, 4), item = at<uint32_t>(items, uint32_t(i) * 4);
            eax = CallRegs(Slot(item, 0x24),
                           {{kEcx, item}, {kEax, items}, {kEdx, Vtable(item)}, {kEsi, uint32_t(i)}, {kEdi, menu},
                            {&X86Context::ebp, uint32_t(seen)}},
                           {});
            locked = (eax & 0xFF) == 0;
        }
        at<uint8_t>(menu, 0x60 + uint32_t(i)) = locked;
    }
    return eax;
}

// a loading screen's elements hidden (alpha 0 through +0x7c, ebx the menu): its mission pictures from +0x48, its
// chapter pictures, then its text (+0x78) blanked. eax the last call's
uint32_t LoadMenu_ClearElements(uint32_t menu, uint32_t missions, uint32_t chapters, uint32_t chapter_count,
                                uint32_t text) {
    Pushed esi(t_ctx->esi);
    Pushed edi(t_ctx->edi);
    uint32_t eax = 0;
    for (uint32_t i = 0; i < missions; i++) {
        const uint32_t o = at<uint32_t>(menu, 0x48 + i * 4);
        eax = CallRegs(Slot(o, 0x7C), {{kEcx, o}, {kEax, Vtable(o)}, {kEbx, menu}}, {0});
    }
    for (uint32_t i = 0; i < chapter_count; i++) {
        const uint32_t o = at<uint32_t>(menu, chapters + i * 4);
        eax = CallRegs(Slot(o, 0x7C), {{kEcx, o}, {kEax, eax}, {kEdx, Vtable(o)}, {kEbx, menu}}, {0});
    }
    const uint32_t o = at<uint32_t>(menu, text);
    return CallRegs(Slot(o, 0x78), {{kEcx, o}, {kEax, Vtable(o)}, {kEbx, menu}}, {0x0082DFEB});
}

// a jmp to a method at the caller's own depth with the caller's one stack argument passed on (the method's ret 4 is
// the caller's): the call rewrites the dead return slot, which is put back after
uint32_t TailJumpArg(uint32_t fn, std::initializer_list<RegArg> regs) {
    X86Context& c = *t_ctx;
    const uint32_t return_slot = kernel::R32(c.esp), arg = kernel::R32(c.esp + 4);
    c.esp += 8;
    const uint32_t eax = CallRegs(fn, regs, {arg});
    c.esp -= 8;
    kernel::W32(c.esp, return_slot);
    return eax;
}

// the mission failed screen's texts: +0x40 the failed text, then a jmp to +0x44's text set with the caller's argument
uint32_t MissionSuccessFailMenu_SetFailedText(uint32_t menu) {
    const uint32_t o = at<uint32_t>(menu, 0x40);
    const uint32_t eax = CallRegs(Slot(o, 0x6C), {{kEcx, o}, {kEax, Vtable(o)}, {kEsi, menu}}, {0x0082AD18});
    const uint32_t o2 = at<uint32_t>(menu, 0x44);
    return TailJumpArg(Slot(o2, 0x6C), {{kEcx, o2}, {kEax, eax}, {kEdx, Vtable(o2)}});
}
}  // namespace
}  // namespace

// the loading screens shown again: the menu in ecx
DECOMP_FUNC(0031E050) {
    ctx.eax = decomp::LoadMaubeugeMenu_RestoreSelection(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0031E160) {
    ctx.eax = decomp::LoadSicilyMenu_RestoreSelection(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0031E270) {
    ctx.eax = decomp::LoadAfricaMenu_RestoreSelection(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0031E380) {
    ctx.eax = decomp::LoadingMenu_RestoreSelection(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// out in eax
namespace decomp::exact {
// the stored bests (0x8dce90..0x8dced0) copied into out in the game's order, an 18th 0; eax out
static void FE_GetStoredBests(X86Context& c) {
    c.esp = c.esp - 0x48u;  // 00312D60 sub esp, 0x48
    Push(c, c.esi);  // 00312D63 push esi
    Push(c, c.edi);  // 00312D64 push edi
    c.ecx = R32(0x8DCE90u);  // 00312D65 mov ecx, [0x008DCE90]
    c.edx = R32(0x8DCE94u);  // 00312D6B mov edx, [0x008DCE94]
    W32(c.esp + 0x8u, c.ecx);  // 00312D71 mov [esp+0x08], ecx
    c.ecx = R32(0x8DCE98u);  // 00312D75 mov ecx, [0x008DCE98]
    W32(c.esp + 0x10u, c.ecx);  // 00312D7B mov [esp+0x10], ecx
    c.ecx = R32(0x8DCEA0u);  // 00312D7F mov ecx, [0x008DCEA0]
    W32(c.esp + 0xCu, c.edx);  // 00312D85 mov [esp+0x0C], edx
    c.edx = R32(0x8DCE9Cu);  // 00312D89 mov edx, [0x008DCE9C]
    W32(c.esp + 0x18u, c.ecx);  // 00312D8F mov [esp+0x18], ecx
    c.ecx = R32(0x8DCEA8u);  // 00312D93 mov ecx, [0x008DCEA8]
    W32(c.esp + 0x14u, c.edx);  // 00312D99 mov [esp+0x14], edx
    c.edx = R32(0x8DCEA4u);  // 00312D9D mov edx, [0x008DCEA4]
    W32(c.esp + 0x20u, c.ecx);  // 00312DA3 mov [esp+0x20], ecx
    c.ecx = R32(0x8DCEB0u);  // 00312DA7 mov ecx, [0x008DCEB0]
    W32(c.esp + 0x1Cu, c.edx);  // 00312DAD mov [esp+0x1C], edx
    c.edx = R32(0x8DCEACu);  // 00312DB1 mov edx, [0x008DCEAC]
    W32(c.esp + 0x28u, c.ecx);  // 00312DB7 mov [esp+0x28], ecx
    c.ecx = R32(0x8DCEB8u);  // 00312DBB mov ecx, [0x008DCEB8]
    W32(c.esp + 0x24u, c.edx);  // 00312DC1 mov [esp+0x24], edx
    c.edx = R32(0x8DCEB4u);  // 00312DC5 mov edx, [0x008DCEB4]
    W32(c.esp + 0x30u, c.ecx);  // 00312DCB mov [esp+0x30], ecx
    c.ecx = R32(0x8DCEC0u);  // 00312DCF mov ecx, [0x008DCEC0]
    W32(c.esp + 0x2Cu, c.edx);  // 00312DD5 mov [esp+0x2C], edx
    c.edx = R32(0x8DCEBCu);  // 00312DD9 mov edx, [0x008DCEBC]
    W32(c.esp + 0x40u, c.ecx);  // 00312DDF mov [esp+0x40], ecx
    c.ecx = R32(0x8DCEC8u);  // 00312DE3 mov ecx, [0x008DCEC8]
    W32(c.esp + 0x34u, c.edx);  // 00312DE9 mov [esp+0x34], edx
    c.edx = R32(0x8DCEC4u);  // 00312DED mov edx, [0x008DCEC4]
    W32(c.esp + 0x38u, c.ecx);  // 00312DF3 mov [esp+0x38], ecx
    c.ecx = R32(0x8DCED0u);  // 00312DF7 mov ecx, [0x008DCED0]
    W32(c.esp + 0x3Cu, c.edx);  // 00312DFD mov [esp+0x3C], edx
    c.edx = R32(0x8DCECCu);  // 00312E01 mov edx, [0x008DCECC]
    W32(c.esp + 0x48u, c.ecx);  // 00312E07 mov [esp+0x48], ecx
    c.ecx = 0x12u;  // 00312E0B mov ecx, 0x12
    c.esi = c.esp + 0x8u;  // 00312E10 lea esi, [esp+0x08]
    c.edi = c.eax;  // 00312E14 mov edi, eax
    W32(c.esp + 0x4Cu, 0x0u);  // 00312E16 mov dword ptr [esp+0x4C], 0x00
    W32(c.esp + 0x44u, c.edx);  // 00312E1E mov [esp+0x44], edx
    x86_rep_movs(c, kernel::g_base, 4);  // 00312E22 rep movsd
    c.edi = Pop(c);  // 00312E24 pop edi
    c.esi = Pop(c);  // 00312E25 pop esi
    c.esp = c.esp + 0x48u;  // 00312E26 add esp, 0x48
    return Ret(c);  // 00312E29 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00312D60) { decomp::exact::FE_GetStoredBests(ctx); }

// the menu in edi
DECOMP_FUNC(0031D6B0) {
    ctx.eax = decomp::FE_BonusCharacterLocks(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the loading screens' elements hidden: the menu in ebx
DECOMP_FUNC(0030DE20) {
    ctx.eax = decomp::LoadMenu_ClearElements(ctx.ebx, 0x13, 0x98, 3, 0xA8);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0030DE90) {
    ctx.eax = decomp::LoadMenu_ClearElements(ctx.ebx, 0x30, 0x10C, 5, 0x124);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0030DF00) {
    ctx.eax = decomp::LoadMenu_ClearElements(ctx.ebx, 0x2A, 0xF4, 5, 0x10C);
    decomp::ReturnCdecl(ctx);
}

// the menu in esi, one stack argument passed on to the last text set (its ret 4)
DECOMP_FUNC(0030CFD0) {
    ctx.eax = decomp::MissionSuccessFailMenu_SetFailedText(ctx.esi);
    ctx.esp += 4 + 4;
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

// AutosaveMenu_ResetSlotsAndRefresh (0030CF70): marks the four save slots dirty and refreshes the autosave slot texts
void AutosaveMenu_ResetSlotsAndRefresh(X86Context& c) {
    Push(c, c.esi);  // 0030CF70 push esi
    c.esi = c.eax;  // 0030CF71 mov esi, eax
    c.eax = c.esi + 0x5Cu;  // 0030CF73 lea eax, [esi+0x5C]
    c.ecx = 0x4u;  // 0030CF76 mov ecx, 0x04
    goto loc_0030CF80;  // 0030CF7B jmp 0x0030CF80
loc_0030CF80:
    W8(c.eax, uint8_t(0x1u));  // 0030CF80 mov byte ptr [eax], 0x01
    c.eax = c.eax + 0xCu;  // 0030CF83 add eax, 0x0C
    c.ecx = c.ecx - 1u;  // 0030CF86 dec ecx
    if (c.ecx != 0) goto loc_0030CF80;  // 0030CF87 jnz 0x0030CF80
    CallAt(c, 0x0030CCB0, 0x0030CF8E);  // 0030CF89 call 0x0030CCB0
    c.esi = Pop(c);  // 0030CF8E pop esi
    return Ret(c);  // 0030CF8F ret
}

// MissionDlg_ReturnTrue_30CF90 (0030CF90): dialog button callback that returns true
void MissionDlg_ReturnTrue_30CF90(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 0030CF90 mov al, 0x01
    return Ret(c);  // 0030CF92 ret
}

// StorageDlg_ReturnTrue_30D040 (0030D040): dialog button callback that returns true
void StorageDlg_ReturnTrue_30D040(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 0030D040 mov al, 0x01
    return Ret(c);  // 0030D042 ret
}

// DialogMgr_ClearFlag8 (00313DB0): clears flag 8 on the dialog manager and returns true
void DialogMgr_ClearFlag8(X86Context& c) {
    c.eax = R32(0x95F900u);  // 00313DB0 mov eax, [0x0095F900]
    W8(c.eax + 0x20u, uint8_t(uint32_t(R8(c.eax + 0x20u)) & 0xF7u));  // 00313DB5 and byte ptr [eax+0x20], 0xF7
    SetLow8(c.eax, 0x1u);  // 00313DB9 mov al, 0x01
    return Ret(c);  // 00313DBB ret
}

// DialogMgr_SetFlag8 (00313DC0): sets flag 8 on the dialog manager and returns true
void DialogMgr_SetFlag8(X86Context& c) {
    c.eax = R32(0x95F900u);  // 00313DC0 mov eax, [0x0095F900]
    W8(c.eax + 0x20u, uint8_t(uint32_t(R8(c.eax + 0x20u)) | 0x8u));  // 00313DC5 or byte ptr [eax+0x20], 0x08
    SetLow8(c.eax, 0x1u);  // 00313DC9 mov al, 0x01
    return Ret(c);  // 00313DCB ret
}
}  // namespace
DECOMP_FUNC(0030CF70) { decomp::AutosaveMenu_ResetSlotsAndRefresh(ctx); }
DECOMP_FUNC(0030CF90) { decomp::MissionDlg_ReturnTrue_30CF90(ctx); }
DECOMP_FUNC(0030D040) { decomp::StorageDlg_ReturnTrue_30D040(ctx); }
DECOMP_FUNC(00313DB0) { decomp::DialogMgr_ClearFlag8(ctx); }
DECOMP_FUNC(00313DC0) { decomp::DialogMgr_SetFlag8(ctx); }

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

// MissionSuccessFailMenu_HandleSelect (003341E0): handles a choice on the mission end menu
void MissionSuccessFailMenu_HandleSelect(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 003341E0 push ebx
    Push(c, c.esi);  // 003341E1 push esi
    c.esi = c.ecx;  // 003341E2 mov esi, ecx
    c.eax = R32(c.esi + 0x58u);  // 003341E4 mov eax, [esi+0x58]
    c.ebx = 0u;  // 003341E7 xor ebx, ebx
    if (c.eax == 0x2u) {  // 003341EC jnz 0x0033425E
        if (uint32_t(R8(c.esi + 0x5Cu)) == (c.ebx & 0xFF)) goto loc_00334409;  // 003341F1 jz 0x00334409
        Push(c, 0x1u);  // 003341F7 push 0x01
        Push(c, 0x82E098u);  // 003341F9 push 0x82E098
        Push(c, 0x82CA00u);  // 003341FE push 0x82CA00
        W32(0x8D9D48u, 0x1u);  // 00334203 mov dword ptr [0x008D9D48], 0x01
        W8(c.esi + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0033420D mov byte ptr [esi+0x54], bl
        CallAt(c, 0x0029C030, 0x00334215);  // 00334210 call 0x0029C030
        c.eax = 0x82BC74u;  // 00334215 mov eax, 0x82BC74
        CallAt(c, 0x002AABB0, 0x0033421F);  // 0033421A call 0x002AABB0
        Push(c, 0x1u);  // 0033421F push 0x01
        Push(c, 0x82E098u);  // 00334221 push 0x82E098
        Push(c, 0x82BC68u);  // 00334226 push 0x82BC68
        CallAt(c, 0x0029C030, 0x00334230);  // 0033422B call 0x0029C030
        c.eax = R32(0x95F4C4u);  // 00334230 mov eax, [0x0095F4C4]
        c.esp = c.esp + 0x18u;  // 00334235 add esp, 0x18
        W8(0x95F919u, uint8_t((c.ebx & 0xFF)));  // 00334238 mov byte ptr [0x0095F919], bl
        CallAt(c, 0x002C8D30, 0x00334243);  // 0033423E call 0x002C8D30
        c.eax = R32(0x95F4C4u);  // 00334243 mov eax, [0x0095F4C4]
        CallAt(c, 0x002B6BA0, 0x0033424D);  // 00334248 call 0x002B6BA0
        W32(0x92BDF4u, R32(0x92BDF4u) & 0xFFFFFFFDu);  // 0033424D and dword ptr [0x0092BDF4], 0xFFFFFFFD
        CallAt(c, 0x002D57C0, 0x00334259);  // 00334254 call 0x002D57C0
        c.esi = Pop(c);  // 00334259 pop esi
        c.ebx = Pop(c);  // 0033425A pop ebx
        return Ret(c, 0x4);  // 0033425B ret 0x04
    }
    if (uint32_t(R8(c.esi + 0x5Du)) != (c.ebx & 0xFF)) {  // 00334261 jz 0x00334296
        c.ecx = R32(c.esi + 0x4Cu);  // 00334263 mov ecx, [esi+0x4C]
        c.eax = R32(c.ecx);  // 00334266 mov eax, [ecx]
        Push(c, 0x82DFEBu);  // 00334268 push 0x82DFEB
        CallAt(c, R32(c.eax + 0x78u), 0x00334270);  // 0033426D call [eax+0x78]
        c.eax = R32(c.esp + 0xCu);  // 00334270 mov eax, [esp+0x0C]
        ua = c.eax; ub = c.ebx;
        c.eax = c.eax - c.ebx;  // 00334274 sub eax, ebx
        W8(c.esi + 0x5Du, uint8_t((c.ebx & 0xFF)));  // 00334276 mov byte ptr [esi+0x5D], bl
        if (ua != ub) {  // 00334279 jz 0x0033428C
            c.eax = c.eax - 1u;  // 0033427B dec eax
            if (c.eax != 0) goto loc_00334409;  // 0033427C jnz 0x00334409
            CallAt(c, 0x0032D340, 0x00334287);  // 00334282 call 0x0032D340
            c.esi = Pop(c);  // 00334287 pop esi
            c.ebx = Pop(c);  // 00334288 pop ebx
            return Ret(c, 0x4);  // 00334289 ret 0x04
        }
        CallAt(c, 0x003307A0, 0x00334291);  // 0033428C call 0x003307A0
        c.esi = Pop(c);  // 00334291 pop esi
        c.ebx = Pop(c);  // 00334292 pop ebx
        return Ret(c, 0x4);  // 00334293 ret 0x04
    }
    c.ecx = R32(c.esp + 0xCu);  // 00334296 mov ecx, [esp+0x0C]
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ecx - c.ebx;  // 0033429A sub ecx, ebx
    if (ua == ub) goto loc_0033432B;  // 0033429C jz 0x0033432B
    c.ecx = c.ecx - 1u;  // 003342A2 dec ecx
    if (c.ecx == 0) goto loc_003342B7;  // 003342A3 jz 0x003342B7
    c.ecx = c.ecx - 1u;  // 003342A5 dec ecx
    if (c.ecx != 0) goto loc_00334409;  // 003342A6 jnz 0x00334409
loc_003342AC:
    Push(c, c.esi);  // 003342AC push esi
    CallAt(c, 0x00334070, 0x003342B2);  // 003342AD call 0x00334070
    c.esi = Pop(c);  // 003342B2 pop esi
    c.ebx = Pop(c);  // 003342B3 pop ebx
    return Ret(c, 0x4);  // 003342B4 ret 0x04
loc_003342B7:
    if (c.eax == c.ebx) goto loc_003342AC;  // 003342B9 jz 0x003342AC
    c.ecx = R32(0x95F4E0u);  // 003342BB mov ecx, [0x0095F4E0]
    if (uint32_t(R8(c.ecx + 0x390u)) == (c.ebx & 0xFF)) goto loc_003342AC;  // 003342C7 jz 0x003342AC
    c.edx = R32(0x95F900u);  // 003342C9 mov edx, [0x0095F900]
    Push(c, 0x1u);  // 003342CF push 0x01
    Push(c, 0x82DFEBu);  // 003342D1 push 0x82DFEB
    Push(c, c.ebx);  // 003342D6 push ebx
    Push(c, c.ebx);  // 003342D7 push ebx
    Push(c, c.edx);  // 003342D8 push edx
    c.eax = 0x82C880u;  // 003342D9 mov eax, 0x82C880
    CallAt(c, 0x003319E0, 0x003342E3);  // 003342DE call 0x003319E0
    c.eax = R32(0x95F900u);  // 003342E3 mov eax, [0x0095F900]
    Push(c, 0x32D370u);  // 003342E8 push 0x32D370
    Push(c, 0x82C8B8u);  // 003342ED push 0x82C8B8
    CallAt(c, 0x00012320, 0x003342F7);  // 003342F2 call 0x00012320
    c.eax = R32(0x95F900u);  // 003342F7 mov eax, [0x0095F900]
    Push(c, 0x30CF90u);  // 003342FC push 0x30CF90
    Push(c, 0x82C8A8u);  // 00334301 push 0x82C8A8
    CallAt(c, 0x00012320, 0x0033430B);  // 00334306 call 0x00012320
    c.eax = R32(0x95F900u);  // 0033430B mov eax, [0x0095F900]
    Push(c, 0x1u);  // 00334310 push 0x01
    CallAt(c, 0x00012370, 0x00334317);  // 00334312 call 0x00012370
    c.esi = Pop(c);  // 00334317 pop esi
    c.ebx = Pop(c);  // 00334318 pop ebx
    W32(c.esp + 0x4u, 0x1u);  // 00334319 mov dword ptr [esp+0x04], 0x01
    c.eax = R32(0x95F900u);  // 00334321 mov eax, [0x0095F900]
    return Jump(c, 0x00012390);  // 00334326 jmp 0x00012390
loc_0033432B:
    if (c.eax == c.ebx) {  // 0033432D jnz 0x00334377
        ua = uint32_t(R8(0x8DD1CFu)); ub = 0x1u;
        W32(0x8D9D48u, 0x1u);  // 00334336 mov dword ptr [0x008D9D48], 0x01
        if (ua == ub) {  // 00334340 jnz 0x00334357
            c.eax = 0x82C894u;  // 00334342 mov eax, 0x82C894
            W8(0x95EE08u, uint8_t((c.ebx & 0xFF)));  // 00334347 mov byte ptr [0x0095EE08], bl
            CallAt(c, 0x002B1EB0, 0x00334352);  // 0033434D call 0x002B1EB0
            c.esi = Pop(c);  // 00334352 pop esi
            c.ebx = Pop(c);  // 00334353 pop ebx
            return Ret(c, 0x4);  // 00334354 ret 0x04
        }
        c.eax = R32(0x95F8FCu);  // 00334357 mov eax, [0x0095F8FC]
        c.ecx = R32(c.eax + 0x4u);  // 0033435C mov ecx, [eax+0x04]
        c.edx = R32(c.ecx + 0x1Cu);  // 0033435F mov edx, [ecx+0x1C]
        W32(c.edx + 0x48u, c.ebx);  // 00334362 mov [edx+0x48], ebx
        c.esi = R32(0x95F8FCu);  // 00334365 mov esi, [0x0095F8FC]
        Push(c, 0x7u);  // 0033436B push 0x07
        CallAt(c, 0x0032DE50, 0x00334372);  // 0033436D call 0x0032DE50
        c.esi = Pop(c);  // 00334372 pop esi
        c.ebx = Pop(c);  // 00334373 pop ebx
        return Ret(c, 0x4);  // 00334374 ret 0x04
    }
    c.eax = R32(c.esi + 0x4u);  // 00334377 mov eax, [esi+0x04]
    W32(c.esi + 0x58u, 0x2u);  // 0033437A mov dword ptr [esi+0x58], 0x02
    c.ecx = R32(c.eax);  // 00334381 mov ecx, [eax]
    c.edx = R32(c.ecx);  // 00334383 mov edx, [ecx]
    Push(c, 0x82AD04u);  // 00334385 push 0x82AD04
    CallAt(c, R32(c.edx + 0x30u), 0x0033438D);  // 0033438A call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0033438D mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 00334390 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 00334393 mov edx, [ecx]
    Push(c, 0x82DFEBu);  // 00334395 push 0x82DFEB
    CallAt(c, R32(c.edx + 0x34u), 0x0033439D);  // 0033439A call [edx+0x34]
    c.eax = R32(c.esi + 0x4u);  // 0033439D mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 003343A0 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 003343A3 mov edx, [ecx]
    Push(c, 0x82DFEBu);  // 003343A5 push 0x82DFEB
    CallAt(c, R32(c.edx + 0x34u), 0x003343AD);  // 003343AA call [edx+0x34]
    c.eax = R32(c.esi + 0x4u);  // 003343AD mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 003343B0 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 003343B3 mov edx, [ecx]
    Push(c, 0x1u);  // 003343B5 push 0x01
    CallAt(c, R32(c.edx + 0x20u), 0x003343BA);  // 003343B7 call [edx+0x20]
    c.ecx = R32(c.esi + 0x38u);  // 003343BA mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 003343BD mov eax, [ecx]
    Push(c, 0x82DFEBu);  // 003343BF push 0x82DFEB
    CallAt(c, R32(c.eax + 0x78u), 0x003343C7);  // 003343C4 call [eax+0x78]
    CallAt(c, 0x0030CFB0, 0x003343CC);  // 003343C7 call 0x0030CFB0
    c.eax = R32(0x95F4C4u);  // 003343CC mov eax, [0x0095F4C4]
    CallAt(c, 0x002B6BA0, 0x003343D6);  // 003343D1 call 0x002B6BA0
    Push(c, 0x1u);  // 003343D6 push 0x01
    Push(c, 0x82E098u);  // 003343D8 push 0x82E098
    Push(c, 0x82CA00u);  // 003343DD push 0x82CA00
    CallAt(c, 0x0029C030, 0x003343E7);  // 003343E2 call 0x0029C030
    c.ecx = R32(0x95F4E0u);  // 003343E7 mov ecx, [0x0095F4E0]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x390u)));  // 003343ED mov al, byte ptr [ecx+0x390]
    c.esp = c.esp + 0xCu;  // 003343F3 add esp, 0x0C
    ua = (c.eax & 0xFF); ub = (c.ebx & 0xFF);
    c.eax = 0x82ABF4u;  // 003343F8 mov eax, 0x82ABF4
    if (ua == ub) {  // 003343FD jnz 0x00334404
        c.eax = 0x82ABDCu;  // 003343FF mov eax, 0x82ABDC
    }
    CallAt(c, 0x002B1EB0, 0x00334409);  // 00334404 call 0x002B1EB0
loc_00334409:
    c.esi = Pop(c);  // 00334409 pop esi
    c.ebx = Pop(c);  // 0033440A pop ebx
    return Ret(c, 0x4);  // 0033440B ret 0x04
}

// MainMenu_Update (003367A0): per-frame update of the main menu
void MainMenu_Update(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x18u;  // 003367A0 sub esp, 0x18
    Push(c, c.edi);  // 003367A3 push edi
    c.edi = c.ecx;  // 003367A4 mov edi, ecx
    c.eax = R32(c.edi + 0xCu);  // 003367A6 mov eax, [edi+0x0C]
    if (c.eax == 0x10u) {  // 003367AC jnz 0x003367D0
        c.eax = R32(c.edi + 0x4u);  // 003367AE mov eax, [edi+0x04]
        c.ecx = R32(c.eax + 0x40u);  // 003367B1 mov ecx, [eax+0x40]
        if (c.ecx != 0) {  // 003367B6 jz 0x003367C2
            c.edx = R32(c.esp + 0x20u);  // 003367B8 mov edx, [esp+0x20]
            c.eax = R32(c.ecx);  // 003367BC mov eax, [ecx]
            Push(c, c.edx);  // 003367BE push edx
            CallAt(c, R32(c.eax + 0x30u), 0x003367C2);  // 003367BF call [eax+0x30]
        }
        c.eax = R32(c.edi);  // 003367C2 mov eax, [edi]
        c.ecx = c.edi;  // 003367C4 mov ecx, edi
        CallAt(c, R32(c.eax + 0x14u), 0x003367C9);  // 003367C6 call [eax+0x14]
        c.edi = Pop(c);  // 003367C9 pop edi
        c.esp = c.esp + 0x18u;  // 003367CA add esp, 0x18
        return Ret(c, 0x4);  // 003367CD ret 0x04
    }
    if (c.eax != 0x14u) {  // 003367D3 jz 0x003367E7
        c.ecx = R32(0x95F6FCu);  // 003367D5 mov ecx, [0x0095F6FC]
        c.edx = R32(c.ecx + 0x4u);  // 003367DB mov edx, [ecx+0x04]
        c.eax = 0x1u;  // 003367DE mov eax, 0x01
        if (c.edx != c.eax) goto loc_003367E9;  // 003367E5 jnz 0x003367E9
    }
    c.eax = 0u;  // 003367E7 xor eax, eax
loc_003367E9:
    c.ecx = R32(0x95F478u);  // 003367E9 mov ecx, [0x0095F478]
    Push(c, c.ebx);  // 003367EF push ebx
    W8(c.edi + 0xF4u, uint8_t((c.eax & 0xFF)));  // 003367F0 mov byte ptr [edi+0xF4], al
    c.edx = R32(c.ecx);  // 003367F6 mov edx, [ecx]
    Push(c, c.esi);  // 003367F8 push esi
    c.eax = c.esp + 0x10u;  // 003367F9 lea eax, [esp+0x10]
    SetLow8(c.ebx, 0xFFu);  // 003367FD mov bl, 0xFF
    Push(c, c.eax);  // 003367FF push eax
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 00336800 mov byte ptr [esp+0x10], 0x00
    W8(c.esp + 0x11u, uint8_t(0x0u));  // 00336805 mov byte ptr [esp+0x11], 0x00
    W8(c.esp + 0x12u, uint8_t(0x0u));  // 0033680A mov byte ptr [esp+0x12], 0x00
    W8(c.esp + 0x13u, uint8_t((c.ebx & 0xFF)));  // 0033680F mov byte ptr [esp+0x13], bl
    CallAt(c, R32(c.edx + 0xB4u), 0x00336819);  // 00336813 call [edx+0xB4]
    c.ecx = R32(c.eax);  // 00336819 mov ecx, [eax]
    if (c.ecx == R32(c.esp + 0xCu)) {  // 0033681F jnz 0x00336844
        c.ecx = R32(0x95F478u);  // 00336821 mov ecx, [0x0095F478]
        c.edx = R32(c.ecx);  // 00336827 mov edx, [ecx]
        W8(c.esp + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00336829 mov byte ptr [esp+0x0C], bl
        W8(c.esp + 0xDu, uint8_t((c.ebx & 0xFF)));  // 0033682D mov byte ptr [esp+0x0D], bl
        W8(c.esp + 0xEu, uint8_t((c.ebx & 0xFF)));  // 00336831 mov byte ptr [esp+0x0E], bl
        W8(c.esp + 0xFu, uint8_t((c.ebx & 0xFF)));  // 00336835 mov byte ptr [esp+0x0F], bl
        c.eax = R32(c.esp + 0xCu);  // 00336839 mov eax, [esp+0x0C]
        Push(c, c.eax);  // 0033683D push eax
        CallAt(c, R32(c.edx + 0x90u), 0x00336844);  // 0033683E call [edx+0x90]
    }
    c.ecx = R32(0x95F478u);  // 00336844 mov ecx, [0x0095F478]
    ua = c.ecx;
    c.eax = R32(0x95F6FCu);  // 0033684C mov eax, [0x0095F6FC]
    if (ua == 0) goto loc_0033694B;  // 00336851 jz 0x0033694B
    c.edx = R32(c.eax + 0x4u);  // 00336857 mov edx, [eax+0x04]
    if (c.edx == R32(c.edi + 0xECu)) {  // 00336860 jnz 0x00336874
        c.esi = R32(c.eax + 0x446Cu);  // 00336862 mov esi, [eax+0x446C]
        if (c.esi == R32(c.edi + 0xF0u)) goto loc_0033694B;  // 0033686E jz 0x0033694B
    }
    W32(c.edi + 0xECu, c.edx);  // 00336874 mov [edi+0xEC], edx
    ua = c.edx; ub = 0x0u;
    c.edx = c.edx - 0x0u;  // 0033687A sub edx, 0x00
    c.eax = R32(c.eax + 0x446Cu);  // 0033687D mov eax, [eax+0x446C]
    W32(c.edi + 0xF0u, c.eax);  // 00336883 mov [edi+0xF0], eax
    if (ua == ub) goto loc_0033691C;  // 00336889 jz 0x0033691C
    c.edx = c.edx - 1u;  // 0033688F dec edx
    if (c.edx == 0) goto loc_00336910;  // 00336890 jz 0x00336910
    c.edx = c.edx - 1u;  // 00336892 dec edx
    if (c.edx != 0) goto loc_0033694B;  // 00336893 jnz 0x0033694B
    c.ecx = R32(0x95F6FCu);  // 00336899 mov ecx, [0x0095F6FC]
    CallAt(c, 0x00011220, 0x003368A4);  // 0033689F call 0x00011220
    c.eax = c.eax + 0x10u;  // 003368A4 add eax, 0x10
    Push(c, c.eax);  // 003368A7 push eax
    c.ecx = c.esp + 0x18u;  // 003368A8 lea ecx, [esp+0x18]
    Push(c, 0x82CB50u);  // 003368AC push 0x82CB50
    Push(c, c.ecx);  // 003368B1 push ecx
    CallAt(c, 0x001EE901, 0x003368B7);  // 003368B2 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 003368B7 add esp, 0x0C
    c.edx = c.esp + 0x14u;  // 003368BA lea edx, [esp+0x14]
    Push(c, c.edx);  // 003368BE push edx
    c.esi = 0x82CB3Cu;  // 003368BF mov esi, 0x82CB3C
    CallAt(c, 0x0029D5F0, 0x003368C9);  // 003368C4 call 0x0029D5F0
    Push(c, c.eax);  // 003368C9 push eax
    c.ecx = c.esp + 0x18u;  // 003368CA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x003368D3);  // 003368CE call 0x0011EB50
    Push(c, c.eax);  // 003368D3 push eax
    c.eax = c.esp + 0x14u;  // 003368D4 lea eax, [esp+0x14]
    Push(c, c.eax);  // 003368D8 push eax
    CallAt(c, 0x0011EEC0, 0x003368DE);  // 003368D9 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 003368DE add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 003368E1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x003368EA);  // 003368E5 call 0x0011D640
    c.eax = R32(c.esp + 0xCu);  // 003368EA mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 003368F0 jz 0x003368F7
        c.eax = c.eax + 0x6u;  // 003368F2 add eax, 0x06
        goto loc_003368F9;  // 003368F5 jmp 0x003368F9
    }
    c.eax = 0u;  // 003368F7 xor eax, eax
loc_003368F9:
    c.ecx = R32(0x95F478u);  // 003368F9 mov ecx, [0x0095F478]
    c.edx = R32(c.ecx);  // 003368FF mov edx, [ecx]
    Push(c, c.eax);  // 00336901 push eax
    CallAt(c, R32(c.edx + 0x78u), 0x00336905);  // 00336902 call [edx+0x78]
    c.ecx = c.esp + 0xCu;  // 00336905 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D640, 0x0033690E);  // 00336909 call 0x0011D640
    goto loc_0033694B;  // 0033690E jmp 0x0033694B
loc_00336910:
    c.eax = R32(c.ecx);  // 00336910 mov eax, [ecx]
    Push(c, 0x82CB54u);  // 00336912 push 0x82CB54
    CallAt(c, R32(c.eax + 0x6Cu), 0x0033691A);  // 00336917 call [eax+0x6C]
    goto loc_0033694B;  // 0033691A jmp 0x0033694B
loc_0033691C:
    if (c.eax == 0x80151080u) goto loc_00336941;  // 00336921 jz 0x00336941
    if (c.eax != 0x80151082u) {  // 00336928 jz 0x00336935
        if (c.eax == 0) goto loc_00336941;  // 0033692C jz 0x00336941
        Push(c, 0x82CB68u);  // 0033692E push 0x82CB68
        goto loc_00336946;  // 00336933 jmp 0x00336946
    }
    c.eax = R32(c.ecx);  // 00336935 mov eax, [ecx]
    Push(c, 0x82CB80u);  // 00336937 push 0x82CB80
    CallAt(c, R32(c.eax + 0x6Cu), 0x0033693F);  // 0033693C call [eax+0x6C]
    goto loc_0033694B;  // 0033693F jmp 0x0033694B
loc_00336941:
    Push(c, 0x82CB98u);  // 00336941 push 0x82CB98
loc_00336946:
    c.edx = R32(c.ecx);  // 00336946 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x6Cu), 0x0033694B);  // 00336948 call [edx+0x6C]
loc_0033694B:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0xF5u)));  // 0033694B mov al, byte ptr [edi+0xF5]
    if ((c.eax & 0xFF) == 0) goto loc_00336A3D;  // 00336953 jz 0x00336A3D
    SetLow8(c.eax, uint32_t(R8(0x95EE09u)));  // 00336959 mov al, byte ptr [0x0095EE09]
    if ((c.eax & 0xFF) != 0) goto loc_00336A34;  // 00336960 jnz 0x00336A34
    c.eax = R32(0x95F5DCu);  // 00336966 mov eax, [0x0095F5DC]
    ua = c.eax; ub = 0x2u;
    LoadSS(c, 0, R32(0x83EC28u));  // 0033696E movss xmm0, dword ptr [0x0083EC28]
    W32(0x95F460u, c.xmm[0].u[0]);  // 00336976 movss [0x0095F460], xmm0
    if (ua == ub) {  // 0033697E jnz 0x00336987
        c.esi = 0x82CB30u;  // 00336980 mov esi, 0x82CB30
        goto loc_003369A2;  // 00336985 jmp 0x003369A2
    }
    if (c.eax == 0x3u) {  // 0033698A jnz 0x00336993
        c.esi = 0x82CB24u;  // 0033698C mov esi, 0x82CB24
        goto loc_003369A2;  // 00336991 jmp 0x003369A2
    }
    ua = c.eax; ub = 0x4u;
    c.esi = 0x82CB18u;  // 00336996 mov esi, 0x82CB18
    if (ua == ub) goto loc_003369A2;  // 0033699B jz 0x003369A2
    c.esi = 0x82CB10u;  // 0033699D mov esi, 0x82CB10
loc_003369A2:
    Push(c, 0x82DFEBu);  // 003369A2 push 0x82DFEB
    CallAt(c, 0x00332230, 0x003369AC);  // 003369A7 call 0x00332230
    SetLow8(c.eax, uint32_t(R8(0x95F91Cu)));  // 003369AC mov al, byte ptr [0x0095F91C]
    c.xmm[0] = X86Xmm{};  // 003369B1 xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 003369B4 add esp, 0x04
    ua = (c.eax & 0xFF);
    W32(0x95F460u, c.xmm[0].u[0]);  // 003369B9 movss [0x0095F460], xmm0
    if (ua != 0) goto loc_00336A20;  // 003369C1 jnz 0x00336A20
    Push(c, 0x82DFEBu);  // 003369C3 push 0x82DFEB
    c.esi = 0x82CB08u;  // 003369C8 mov esi, 0x82CB08
    W8(0x95F46Du, uint8_t(0x1u));  // 003369CD mov byte ptr [0x0095F46D], 0x01
    CallAt(c, 0x00332230, 0x003369D9);  // 003369D4 call 0x00332230
    SetLow8(c.eax, uint32_t(R8(0x95F91Cu)));  // 003369D9 mov al, byte ptr [0x0095F91C]
    c.esp = c.esp + 0x4u;  // 003369DE add esp, 0x04
    if ((c.eax & 0xFF) != 0) goto loc_00336A20;  // 003369E3 jnz 0x00336A20
    Push(c, 0x82DFEBu);  // 003369E5 push 0x82DFEB
    c.esi = 0x82CAFCu;  // 003369EA mov esi, 0x82CAFC
    W8(0x95F46Du, uint8_t(0x1u));  // 003369EF mov byte ptr [0x0095F46D], 0x01
    CallAt(c, 0x00332230, 0x003369FB);  // 003369F6 call 0x00332230
    SetLow8(c.eax, uint32_t(R8(0x95F91Cu)));  // 003369FB mov al, byte ptr [0x0095F91C]
    c.esp = c.esp + 0x4u;  // 00336A00 add esp, 0x04
    if ((c.eax & 0xFF) != 0) goto loc_00336A20;  // 00336A05 jnz 0x00336A20
    Push(c, 0x82DFEBu);  // 00336A07 push 0x82DFEB
    c.esi = 0x82CBD8u;  // 00336A0C mov esi, 0x82CBD8
    W8(0x95F46Du, uint8_t(0x1u));  // 00336A11 mov byte ptr [0x0095F46D], 0x01
    CallAt(c, 0x00332230, 0x00336A1D);  // 00336A18 call 0x00332230
    c.esp = c.esp + 0x4u;  // 00336A1D add esp, 0x04
loc_00336A20:
    c.eax = R32(0x95F4CCu);  // 00336A20 mov eax, [0x0095F4CC]
    Push(c, 0x82CBE0u);  // 00336A25 push 0x82CBE0
    CallAt(c, 0x002CE520, 0x00336A2F);  // 00336A2A call 0x002CE520
    goto loc_00336AB7;  // 00336A2F jmp 0x00336AB7
loc_00336A34:
    W8(0x95EE09u, uint8_t(0x0u));  // 00336A34 mov byte ptr [0x0095EE09], 0x00
    goto loc_00336AB7;  // 00336A3B jmp 0x00336AB7
loc_00336A3D:
    c.eax = R32(c.edi + 0xCu);  // 00336A3D mov eax, [edi+0x0C]
    if (int32_t(c.eax) < 0) goto loc_00336A5E;  // 00336A42 jl 0x00336A5E
    c.ecx = R32(c.edi + 0x4u);  // 00336A44 mov ecx, [edi+0x04]
    c.eax = c.ecx + c.eax * 4;  // 00336A47 lea eax, [ecx+eax*4]
    c.ecx = R32(c.eax);  // 00336A4A mov ecx, [eax]
    if (c.ecx == 0) goto loc_00336A5E;  // 00336A4E jz 0x00336A5E
    c.eax = c.ecx;  // 00336A50 mov eax, ecx
    c.ecx = R32(c.esp + 0x28u);  // 00336A52 mov ecx, [esp+0x28]
    c.edx = R32(c.eax);  // 00336A56 mov edx, [eax]
    Push(c, c.ecx);  // 00336A58 push ecx
    c.ecx = c.eax;  // 00336A59 mov ecx, eax
    CallAt(c, R32(c.edx + 0x30u), 0x00336A5E);  // 00336A5B call [edx+0x30]
loc_00336A5E:
    c.edx = R32(c.edi);  // 00336A5E mov edx, [edi]
    c.ecx = c.edi;  // 00336A60 mov ecx, edi
    CallAt(c, R32(c.edx + 0x14u), 0x00336A65);  // 00336A62 call [edx+0x14]
    SetLow8(c.eax, uint32_t(R8(c.edi + 0xE8u)));  // 00336A65 mov al, byte ptr [edi+0xE8]
    if ((c.eax & 0xFF) != 0) goto loc_00336AB7;  // 00336A6D jnz 0x00336AB7
    Push(c, c.ebp);  // 00336A6F push ebp
    c.edx = 0x82CAECu;  // 00336A70 mov edx, 0x82CAEC
    CallAt(c, 0x0023EC30, 0x00336A7A);  // 00336A75 call 0x0023EC30
    c.edx = 0x82CAD8u;  // 00336A7A mov edx, 0x82CAD8
    c.esi = c.eax;  // 00336A7F mov esi, eax
    CallAt(c, 0x0023EC30, 0x00336A86);  // 00336A81 call 0x0023EC30
    c.ebp = c.eax;  // 00336A86 mov ebp, eax
    c.eax = R32(0x9026F8u);  // 00336A88 mov eax, [0x009026F8]
    if (c.esi == c.eax) goto loc_00336AB6;  // 00336A8F jz 0x00336AB6
    if (c.ebp == c.eax) goto loc_00336AB6;  // 00336A93 jz 0x00336AB6
    c.eax = c.edi + 0x20u;  // 00336A95 lea eax, [edi+0x20]
    Push(c, c.esi);  // 00336A98 push esi
    Push(c, c.eax);  // 00336A99 push eax
    CallAt(c, 0x0005DE20, 0x00336A9F);  // 00336A9A call 0x0005DE20
    c.ecx = c.edi + 0x84u;  // 00336A9F lea ecx, [edi+0x84]
    Push(c, c.ebp);  // 00336AA5 push ebp
    Push(c, c.ecx);  // 00336AA6 push ecx
    CallAt(c, 0x0005DE20, 0x00336AAC);  // 00336AA7 call 0x0005DE20
    c.esp = c.esp + 0x10u;  // 00336AAC add esp, 0x10
    W8(c.edi + 0xE8u, uint8_t(0x1u));  // 00336AAF mov byte ptr [edi+0xE8], 0x01
loc_00336AB6:
    c.ebp = Pop(c);  // 00336AB6 pop ebp
loc_00336AB7:
    c.esi = Pop(c);  // 00336AB7 pop esi
    W8(0x95F91Bu, uint8_t(0x1u));  // 00336AB8 mov byte ptr [0x0095F91B], 0x01
    c.ebx = Pop(c);  // 00336ABF pop ebx
    W8(c.edi + 0xF5u, uint8_t(0x0u));  // 00336AC0 mov byte ptr [edi+0xF5], 0x00
    c.edi = Pop(c);  // 00336AC7 pop edi
    c.esp = c.esp + 0x18u;  // 00336AC8 add esp, 0x18
    return Ret(c, 0x4);  // 00336ACB ret 0x04
}
}  // namespace decomp

DECOMP_FUNC(003341E0) { decomp::MissionSuccessFailMenu_HandleSelect(ctx); }
DECOMP_FUNC(003367A0) { decomp::MainMenu_Update(ctx); }
