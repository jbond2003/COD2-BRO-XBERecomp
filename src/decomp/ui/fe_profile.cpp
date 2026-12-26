// ui / fe_profile: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include <utility>
#include "decomp/regs.h"
#include <cmath>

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

// CreateProfileMenu_Construct (a grid of 40 keys, vtable 0x0082a068; flag 0x80)
uint32_t CreateProfileMenu_Construct(uint32_t self, uint32_t owner) {
    UIGridMenu_Init(self, 0x28, owner, 0);
    at<uint8_t>(self, 0x2A) |= 0x80;
    Zero32(self, {0x3C, 0x38, 0x1AC, 0x194});
    Zero8(self, {0x198, 0x1A8, 0x1B0, 0x34});
    at<uint32_t>(self, 0) = 0x0082A068;
    at<uint8_t>(self, 0x33) = 8;
    return self;
}

// AutosaveMenu_Construct and ProfileMenu_Construct: 4 slots, each slot's +0 flag (12 bytes apart) set
uint32_t AutosaveMenu_Construct(uint32_t self, uint32_t owner) {
    MenuInit(self, owner, 4);
    at<uint32_t>(self, 0) = 0x0082A130;
    at<uint8_t>(self, 0x33) = 0;
    Zero32(self, {0x3C, 0x40, 0x44});
    at<uint32_t>(self, 0x48) = 1;
    Zero8(self, {0x84, 0x85, 0x50, 0x51, 0x52, 0x37, 0x34, 0x38, 0x39});
    for (uint32_t i = 0; i < 4; i++) at<uint8_t>(self, 0x5C + i * 0x0C) = 1;
    return self;
}

uint32_t ProfileMenu_Construct(uint32_t self, uint32_t owner) {
    MenuInit(self, owner, 4);
    at<uint32_t>(self, 0) = 0x00828ED0;
    at<uint8_t>(self, 0x33) = 5;
    Zero32(self, {0x3C, 0x40, 0x44, 0x48});
    at<uint32_t>(self, 0x4C) = 1;
    Zero8(self, {0x95, 0x96, 0x97});
    at<float>(self, 0x98) = 0.0f;
    at<uint8_t>(self, 0x54) = 0;
    for (uint32_t i = 0; i < 4; i++) at<uint8_t>(self, 0x6C + i * 0x0C) = 1;
    at<uint32_t>(self, 0x5C) = 0;
    Zero8(self, {0x60, 0x34, 0x61, 0x35, 0x94, 0x37, 0x38, 0x39});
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
MENU_CTOR(00335570, decomp::CreateProfileMenu_Construct(self, owner))
MENU_CTOR(00330730, decomp::AutosaveMenu_Construct(self, owner))
MENU_CTOR(003308F0, decomp::ProfileMenu_Construct(self, owner))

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
constexpr uint32_t kExecCommand = 0x002B1EB0;    // Cmd_ExecuteRegisteredCommand (eax the name)
constexpr uint32_t kEmpty = 0x0082DFEB;          // ""
constexpr uint32_t kTextOk = 0x0082B0B0;         // "MEM_DIALOG_OK"
constexpr uint32_t kTextYes = 0x0082C8B8;        // "MEM_DIALOG_YES"
constexpr uint32_t kTextNo = 0x0082C8A8;         // "MEM_DIALOG_NO"
constexpr uint32_t kReboot = 0x0082C894;         // "reboot"
constexpr uint32_t kSaveSuccess = 0x0082AFDC;    // "MEM_SAVE_SUCCESS"
constexpr uint32_t kOverwriteSuccess = 0x0082AFF0;  // "MEM_OVERWRITE_SUCCESS"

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

// a message with one OK button
uint32_t ShowOkDialog(uint32_t title, uint32_t callback) {
    ShowDialog(title);
    AddButton(kTextOk, callback);
    return Layout();
}

// a question with YES and NO buttons, YES the default
uint32_t ShowYesNoDialog(uint32_t title, uint32_t yes, uint32_t no) {
    ShowDialog(title);
    AddButton(kTextYes, yes);
    AddButton(kTextNo, no);
    SetDefaultButton();
    return Layout();
}

// AutosaveMenu_StartProfileLoad, ProfileMenu_StartProfileLoad: the "checking the Xbox" message without buttons, then
// the profile (0x95f480) read: the saved-games flag 0x8d50dd cleared, its file list built (eax and esi the profile)
// and the read of its storage started (0xd26f0 on the profile + 4); eax the last call's
uint32_t StartProfileLoad() {
    Frame frame({t_ctx->esi, t_ctx->edi});
    ShowDialog(0x0082B064);  // "MEM_XBOX_CHECK_WARNING"
    Layout();
    const uint32_t profile = title_global<uint32_t>(0x0095F480);
    title_global<uint8_t>(0x008D50DD) = 0;
    CallRegs(0x0031ACF0, {{&X86Context::eax, profile}, {&X86Context::esi, profile}}, {});
    return Call(0x000D26F0, {profile + 4});
}

// ProfileMenu_ShowFormatSuccessDialog: "format succeeded" without buttons, closed by itself: its timer (+0x54) from
// 0x83eba8 and its timeout handler (+0x48) 0x3388c0
uint32_t ProfileMenu_ShowFormatSuccessDialog() {
    Frame frame({t_ctx->edi});
    ShowDialog(0x0082AFC8);  // "MEM_FORMAT_SUCCESS"
    const uint32_t dialog = CurrentDialog();
    at<uint32_t>(dialog, 0x54) = title_global<uint32_t>(0x0083EBA8);
    at<uint32_t>(dialog, 0x48) = 0x003388C0;
    return Layout();
}

// the autosave screen's OK messages: no save data, format succeeded, delete succeeded (that one first clears the
// menu's +0x39, the menu in eax)
uint32_t AutosaveMenu_ShowNoSaveDataDialog() {
    Frame frame({t_ctx->esi, t_ctx->edi});
    return ShowOkDialog(0x0082B094, 0x003125D0);  // "MEM_XBOX_ERROR_NO_SAVE_DATA"
}

uint32_t AutosaveMenu_ShowFormatSuccessDialog() {
    Frame frame({t_ctx->esi, t_ctx->edi});
    return ShowOkDialog(0x0082AFC8, 0x003380D0);  // "MEM_FORMAT_SUCCESS"
}

uint32_t AutosaveMenu_ShowDeleteSuccessDialog(uint32_t menu) {
    Frame frame({t_ctx->esi, t_ctx->edi});
    at<uint8_t>(menu, 0x39) = 0;
    return ShowOkDialog(0x0082AFAC, 0x00338300);  // "MEM_DELETE_SUCCESSFUL_XBOX"
}

// AutosaveMenu_ShowNoSaveDialog: unless the menu (eax) has already warned (+0x34), "insert a memory unit" with
// "continue without saving"; eax the menu when skipped
uint32_t AutosaveMenu_ShowNoSaveDialog(uint32_t menu) {
    if (at<uint8_t>(menu, 0x34) != 0) return menu;
    Frame frame({t_ctx->esi, t_ctx->edi});
    ShowDialog(0x0082B0C0);  // "MEM_ERROR_INSERT_CARD"
    AddButton(0x0082B0F4, 0x003125D0);  // "MEM_CONTINUE_WO_SAVING"
    return Layout();
}

// ProfileMenu_ShowDeleteSuccessDialog: the profile screen (screen 0xf of the front end, 0x95f8f8 +4) told the
// delete went through (+0x39), then "delete succeeded"
uint32_t ProfileMenu_ShowDeleteSuccessDialog() {
    const uint32_t screen = at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095F8F8), 4), 0x3C);
    Frame frame({t_ctx->esi, t_ctx->edi});
    at<uint8_t>(screen, 0x39) = 1;
    return ShowOkDialog(0x0082AFAC, 0x00339F20);  // "MEM_DELETE_SUCCESSFUL_XBOX"
}

// ProfileMenu_ShowSaveSuccessDialog: the saved slot (+0x50) kept in 0x8dce40, the menu (eax) marked saved (+0x38),
// then "save succeeded" or, when a save was overwritten (+0x54), "overwrite succeeded"
uint32_t ProfileMenu_ShowSaveSuccessDialog(uint32_t menu) {
    title_global<uint32_t>(0x008DCE40) = at<uint32_t>(menu, 0x50);
    at<uint8_t>(menu, 0x38) = 1;
    const uint32_t title = at<uint8_t>(menu, 0x54) != 0 ? kOverwriteSuccess : kSaveSuccess;
    Frame frame({t_ctx->esi, t_ctx->edi});
    return ShowOkDialog(title, 0x0030D240);
}

// AutosaveMenu_OnSaveSucceeded: the menu in eax. Unless it shows a result (+0x36), the reload flag 0x95ee08 set when
// the front end's screen 7 is in mode 4 and the "reboot" command run (eax its); else "save succeeded" or
// "overwrite succeeded" (+0x50) with OK
uint32_t AutosaveMenu_OnSaveSucceeded(uint32_t menu) {
    if (at<uint8_t>(menu, 0x36) == 0) {
        const uint32_t screen = at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095F8FC), 4), 0x1C);
        title_global<uint8_t>(0x0095EE08) = at<uint32_t>(screen, 0x48) == 4 ? 1 : 0;
        return CallEax(kExecCommand, kReboot, {});
    }
    const uint32_t title = at<uint8_t>(menu, 0x50) != 0 ? kOverwriteSuccess : kSaveSuccess;
    Frame frame({t_ctx->esi, t_ctx->edi});
    return ShowOkDialog(title, 0x00312580);
}

// AutosaveMenu_ShowSaveWarning, ProfileMenu_ShowSaveWarning (the menu in esi): the play time so far (0x95fd14 made
// the time since 0x8ddaa8, less what it held), plus the slot's saved time when the slot is used (the profile's
// used flags +0x11e7, its slots +0x28c, 0x3cc bytes each: days +0x50, hours +0x4c, minutes +0x48, seconds +0x44),
// split into days, hours, minutes and seconds (0x8dce58..64, the seconds in eax), the slot's labels set up
// (SaveSlot_Init), then "save" or, over a used slot, "overwrite" asked without buttons; eax the layout's
uint32_t ShowSaveWarning(uint32_t menu, uint32_t flag_off, bool profile_menu) {
    X86Context& c = *t_ctx;
    float t = g(0x008DDAA8);
    t = t - g(0x0095FD14);
    title_global<float>(0x0095FD14) = t;
    const uint32_t profile = title_global<uint32_t>(0x0095F480);
    Frame frame({c.ebx, c.edi});
    const auto index = [&] { return profile_menu ? uint32_t(int32_t(at<int16_t>(menu, 0x22))) : at<uint32_t>(menu, 0x4C); };
    if (at<uint8_t>(menu, flag_off) != 0) {
        const uint32_t i = index();
        if (at<uint8_t>(i + profile, 0x11E7) != 0) {
            const uint32_t slot = at<uint8_t>(profile + i, 0x11E7) != 0 ? i * 0x3CC + profile + 0x28C : 0;
            uint32_t total = at<uint32_t>(slot, 0x4C) + at<uint32_t>(slot, 0x50) * 24;
            total = total * 0x3C + at<uint32_t>(slot, 0x48);
            total = total * 0x3C + at<uint32_t>(slot, 0x44);
            const float saved = float(Wrap(total));
            t = saved + t;
        }
    }
    CallEax(profile_menu ? 0x0030D140 : 0x0030CDF0, uint32_t(sse_cvtt(t)), {0x008DCE58, 0x008DCE5C, 0x008DCE60, 0x008DCE64});
    CallReg(&X86Context::ebx, profile, 0x0030C4D0, {index(), 0});  // SaveSlot_Init (ebx the profile)
    ShowDialog(at<uint8_t>(menu, flag_off) != 0 ? 0x0082AE24 : 0x0082AE0C);  // "MEM_XBOX_OVERWRITE_WARNING", "..._SAVE_WARNING"
    return Layout();
}

// the YES/NO questions
uint32_t AutosaveMenu_ShowUnformattedDialog() {
    Frame frame({t_ctx->esi, t_ctx->edi});
    return ShowYesNoDialog(0x0082B07C, 0x0030CEE0, 0x003125D0);  // "MEM_ERROR_UNFORMATTED"
}

uint32_t ProfileMenu_ShowUnformattedDialog() {
    Frame frame({t_ctx->esi, t_ctx->edi});
    return ShowYesNoDialog(0x0082B07C, 0x0030D2E0, 0x0031B250);
}

// AutosaveMenu_CheckStorage (the menu in esi): the profile's file list rebuilt, the menu's pending flags cleared
// (+0x84, +0x85, +0x38, +0x52), the storage's device changes polled (0xd0c90 with 8, then 0xd1b40 into a frame
// record). Nothing there (-2, or 0 with no device in the record's +0x18): by the menu's mode (+0x48) the slots
// opened (1), "no save data" (2) or "unformatted" (0); else the profile's save looked for (0x30c300): when found
// the profile load starts, else by the mode the slots opened (0, 1) or "no save data" with the menu marked (2).
// The menu's state (+0x44) is 1 once the slots are opened; eax the last call's
uint32_t AutosaveMenu_CheckStorage(uint32_t menu) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    const uint32_t record = entry - 0x20;
    Frame frame({});
    kernel::W32(entry - 0x24, c.ebx);
    c.esp = entry - 0x24;
    uint32_t eax = CallEax(0x0031ACF0, title_global<uint32_t>(0x0095F480), {});
    at<uint8_t>(menu, 0x84) = 0;
    at<uint8_t>(menu, 0x85) = 0;
    at<uint8_t>(menu, 0x38) = 0;
    Call(0x000D0C90, {8});
    at<uint8_t>(menu, 0x52) = 0;
    c.esp = entry - 0x28;  // the game's 8 still pushed
    const uint32_t r = Call(0x000D1B40, {record});
    c.esp = entry - 0x24;
    const auto open_slots = [&] {
        eax = CallEax(0x0030CF70, menu, {});
        at<uint32_t>(menu, 0x44) = 1;
    };
    if (r == 0xFFFFFFFEu || (r == 0 && kernel::R32(entry - 8) == 0)) {
        const uint32_t mode = at<uint32_t>(menu, 0x48);
        if (mode == 1) open_slots();
        else if (mode == 2) eax = Call(0x00333D00, {});  // AutosaveMenu_ShowNoSaveDataDialog
        else if (mode == 0) eax = Call(0x00333C10, {});  // AutosaveMenu_ShowUnformattedDialog
        else eax = r;
        return eax;
    }
    eax = Call(0x0030C300, {});
    if (uint8_t(eax) != 0) return Call(0x00333BB0, {});  // AutosaveMenu_StartProfileLoad
    const uint32_t mode = at<uint32_t>(menu, 0x48);
    if (mode == 1 || mode == 0) {
        open_slots();
    } else if (mode == 2) {
        at<uint8_t>(menu, 0x38) = 1;
        eax = Call(0x00333D00, {});
    }
    return eax;
}

// AutosaveMenu_Update (thiscall; the time on the stack, ret 4): the storage polled (0xd24a0); a pending "no memory
// unit" warning (+0x84) shown; a pending storage check (+0x85) done: closed (+0x40) once a result is shown (+0x38)
// or in state 1, checked again in state 2, else closed when the mode (+0x48) is 0 or 2. Then, unless the front end
// is paused (0x95f91e), the menu's own update (UIMenu_Update)
void AutosaveMenu_Update(uint32_t menu, uint32_t time) {
    X86Context& c = *t_ctx;
    Frame frame({c.esi});
    Call(0x000D24A0, {});
    if (at<uint8_t>(menu, 0x84) != 0) {
        at<uint8_t>(menu, 0x84) = 0;
        CallEax(0x00333640, menu, {});  // AutosaveMenu_ShowNoSaveDialog
    }
    if (at<uint8_t>(menu, 0x85) != 0) {
        const uint8_t shown = at<uint8_t>(menu, 0x38);
        at<uint8_t>(menu, 0x85) = 0;
        const uint32_t state = at<uint32_t>(menu, 0x44);
        if (shown != 0 || state == 1) {
            VCall(menu, 0x40);
        } else if (state == 2) {
            CallReg(&X86Context::esi, menu, 0x00333EE0, {});  // AutosaveMenu_CheckStorage
        } else {
            const uint32_t mode = at<uint32_t>(menu, 0x48);
            if (mode == 0 || mode == 2) VCall(menu, 0x40);
        }
    }
    if (title_global<uint8_t>(0x0095F91E) == 0) CallReg(&X86Context::ecx, menu, 0x00314BA0, {time});
}
}  // namespace
}  // namespace

DECOMP_FUNC(00333BB0) {
    ctx.eax = decomp::StartProfileLoad();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00335180) {
    ctx.eax = decomp::StartProfileLoad();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(003388F0) {
    ctx.eax = decomp::ProfileMenu_ShowFormatSuccessDialog();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00333D00) {
    ctx.eax = decomp::AutosaveMenu_ShowNoSaveDataDialog();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00338100) {
    ctx.eax = decomp::AutosaveMenu_ShowFormatSuccessDialog();
    decomp::ReturnCdecl(ctx);
}

// the menu in eax
DECOMP_FUNC(00339C70) {
    ctx.eax = decomp::AutosaveMenu_ShowDeleteSuccessDialog(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the menu in eax
DECOMP_FUNC(00333640) {
    ctx.eax = decomp::AutosaveMenu_ShowNoSaveDialog(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00339FA0) {
    ctx.eax = decomp::ProfileMenu_ShowDeleteSuccessDialog();
    decomp::ReturnCdecl(ctx);
}

// the menu in eax
DECOMP_FUNC(00334FE0) {
    ctx.eax = decomp::ProfileMenu_ShowSaveSuccessDialog(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the menu in eax
DECOMP_FUNC(003339F0) {
    ctx.eax = decomp::AutosaveMenu_OnSaveSucceeded(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the menu in esi
DECOMP_FUNC(003334B0) {
    ctx.eax = decomp::ShowSaveWarning(ctx.esi, 0x50, false);
    decomp::ReturnCdecl(ctx);
}

// the menu in esi
DECOMP_FUNC(00334B70) {
    ctx.eax = decomp::ShowSaveWarning(ctx.esi, 0x54, true);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00333C10) {
    ctx.eax = decomp::AutosaveMenu_ShowUnformattedDialog();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(003351E0) {
    ctx.eax = decomp::ProfileMenu_ShowUnformattedDialog();
    decomp::ReturnCdecl(ctx);
}

// the menu in esi
DECOMP_FUNC(00333EE0) {
    ctx.eax = decomp::AutosaveMenu_CheckStorage(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the menu in ecx; the time on the stack (ret 4)
DECOMP_FUNC(00338040) {
    decomp::AutosaveMenu_Update(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// ---- from fe_hud_r22.cpp ----
// Front end and HUD screen functions (agent 1, round 22): the HUD components' setups (use hint, tank icon, health),
// the led pulse and a component's show/hide, a profile slot made current, the save space check, a localized texture
// lookup, the tween of an element, the bonus viewer's close, the pause menu's resume, restart and reboot, and the
// screens' entry, exit, update, command and message functions around them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses (methods
// through their vtables, as the game does), and the branches are the game's.
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// UIScreen_ExitResetItems (0031B5F0): a screen's (ecx) exit: with a panel +0x38, it hidden (0x310010) and the base exit; the panel +0x3c hidden (vtable +0x3c); the background movie restarted unless 0x95f916 is set (as UIScreen_ExitA); then its four items (+0x184 .. +0x190) reset (their vtable +0x44, the last jumped to)
void UIScreen_ExitResetItems(X86Context& c) {
    Push(c, c.esi);  // 0031B5F0 push esi
    Push(c, c.edi);  // 0031B5F1 push edi
    c.edi = c.ecx;  // 0031B5F2 mov edi, ecx
    c.esi = R32(c.edi + 0x38u);  // 0031B5F4 mov esi, [edi+0x38]
    if (c.esi != 0) {  // 0031B5F9 jz 0x0031B607
        CallAt(c, 0x00310010, 0x0031B600);  // 0031B5FB call 0x00310010
        c.ecx = c.edi;  // 0031B600 mov ecx, edi
        CallAt(c, 0x00314C30, 0x0031B607);  // 0031B602 call 0x00314C30
    }
    c.eax = R32(c.edi + 0x3Cu);  // 0031B607 mov eax, [edi+0x3C]
    if (c.eax != 0) {  // 0031B60C jz 0x0031B615
        c.ecx = c.eax;  // 0031B60E mov ecx, eax
        c.eax = R32(c.ecx);  // 0031B610 mov eax, [ecx]
        CallAt(c, R32(c.eax + 0x3Cu), 0x0031B615);  // 0031B612 call [eax+0x3C]
    }
    SetLow8(c.eax, uint32_t(R8(0x95F916u)));  // 0031B615 mov al, byte ptr [0x0095F916]
    if ((c.eax & 0xFF) != 0) goto loc_0031B64F;  // 0031B61C jnz 0x0031B64F
    c.ecx = R32(0x95F454u);  // 0031B61E mov ecx, [0x0095F454]
    if (c.ecx == 0) goto loc_0031B64F;  // 0031B626 jz 0x0031B64F
    c.edx = R32(c.ecx);  // 0031B628 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x8u), 0x0031B62D);  // 0031B62A call [edx+0x08]
    CallAt(c, 0x0030FCA0, 0x0031B632);  // 0031B62D call 0x0030FCA0
    c.ecx = R32(0x95F454u);  // 0031B632 mov ecx, [0x0095F454]
    CallAt(c, 0x000CF100, 0x0031B63D);  // 0031B638 call 0x000CF100
    c.ecx = R32(0x95F458u);  // 0031B63D mov ecx, [0x0095F458]
    Push(c, c.ecx);  // 0031B643 push ecx
    W32(c.ecx + 0x60u, c.eax);  // 0031B644 mov [ecx+0x60], eax
    CallAt(c, 0x0005E270, 0x0031B64C);  // 0031B647 call 0x0005E270
    c.esp = c.esp + 0x4u;  // 0031B64C add esp, 0x04
loc_0031B64F:
    c.ecx = R32(c.edi + 0x184u);  // 0031B64F mov ecx, [edi+0x184]
    c.eax = R32(c.ecx);  // 0031B655 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x44u), 0x0031B65A);  // 0031B657 call [eax+0x44]
    c.ecx = R32(c.edi + 0x188u);  // 0031B65A mov ecx, [edi+0x188]
    c.edx = R32(c.ecx);  // 0031B660 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x44u), 0x0031B665);  // 0031B662 call [edx+0x44]
    c.ecx = R32(c.edi + 0x18Cu);  // 0031B665 mov ecx, [edi+0x18C]
    c.eax = R32(c.ecx);  // 0031B66B mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x44u), 0x0031B670);  // 0031B66D call [eax+0x44]
    c.ecx = R32(c.edi + 0x190u);  // 0031B670 mov ecx, [edi+0x190]
    c.edx = R32(c.ecx);  // 0031B676 mov edx, [ecx]
    c.edi = Pop(c);  // 0031B678 pop edi
    c.esi = Pop(c);  // 0031B679 pop esi
    return Jump(c, R32(c.edx + 0x44u));  // 0031B67A jmp [edx+0x44]
}
}  // namespace
DECOMP_FUNC(0031B5F0) { decomp::UIScreen_ExitResetItems(ctx); }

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
uint32_t MethodEdx(uint32_t object, uint32_t slot, uint32_t eax, std::initializer_list<uint32_t> args = {}) {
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

// the keyboard's item at an index of the item list (+4)
uint32_t Item(uint32_t menu, uint32_t index) { return at<uint32_t>(at<uint32_t>(menu, 4), index * 4); }

// whether the keyboard's item at a byte offset of the item list can be selected (its vtable +0x24, the list in eax)
uint32_t ItemSelectable(uint32_t menu, uint32_t off) {
    const uint32_t items = at<uint32_t>(menu, 4);
    const uint32_t item = at<uint32_t>(items, off);
    const uint32_t vtable = at<uint32_t>(item, 0);
    return CallRegs(at<uint32_t>(vtable, 0x24), {{kEcx, item}, {&X86Context::edx, vtable}, {kEax, items}}, {});
}

// the selected item's neighbour link (+8 up, +0xa down, +0xc left, +0xe right) set; eax the selection, as the game's
// movsx leaves it
uint32_t Link(uint32_t menu, uint32_t field, uint16_t to) {
    const int32_t sel = Selected(menu);
    at<uint16_t>(Item(menu, uint32_t(sel)), field) = to;
    return uint32_t(sel);
}

// the grid move (ecx the menu), then the refresh (vtable +0x10, the vtable in edx, eax the selection) when the
// selection changed; eax as the last call leaves it
uint32_t GridMove(uint32_t menu, uint32_t move, int32_t old, uint32_t eax) {
    eax = CallRegs(move, {{kEcx, menu}, {kEax, eax}}, {});
    eax = uint32_t(Selected(menu));
    if (int32_t(eax) != old) eax = MethodEdx(menu, 0x10, eax);
    return eax;
}

// The profile name keyboard (CreateProfileMenu): letters and digits in a grid, the space bar (0x1b), the last row
// (0x1c-0x23), the backspace (0x24), the case key (0x25), the done key (0x27). Before each grid move a key whose
// neighbour is not selectable gets another neighbour; after it the links are put back.

// up: from the case key the backspace's place is taken by the letters (0x13) when 0x24 can be selected
uint32_t CreateProfileMenu_MoveUp(uint32_t menu, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    eax = (eax & 0xFFFF0000u) | at<uint16_t>(menu, 0x22);
    Pushed edi(t_ctx->edi);
    const int32_t old = Selected(menu);
    if (old == 0x25) {
        eax = ItemSelectable(menu, 0x90);
        if (eax & 0xFF) eax = Link(menu, 0x08, 0x13);
    }
    eax = GridMove(menu, 0x00314A00, old, eax);
    if (Selected(menu) == 0x25) {
        eax = at<uint32_t>(menu, 4);
        at<uint16_t>(at<uint32_t>(eax, 0x94), 0x08) = 0x24;
    }
    return eax;
}

// down: the last row goes to the case key (0x25) or, when that and the done key (0x27) can be chosen, to the done
// key; the space bar to 0x23
uint32_t CreateProfileMenu_MoveDown(uint32_t menu, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    const uint16_t ax = at<uint16_t>(menu, 0x22);
    eax = (eax & 0xFFFF0000u) | ax;
    Pushed edi(t_ctx->edi);
    const int32_t old = int16_t(ax);
    if (old >= 0x1C && old <= 0x23) {
        eax = ItemSelectable(menu, 0x98);
        if (eax & 0xFF) {
            Link(menu, 0x0A, 0x25);
            eax = ItemSelectable(menu, 0x94);
            if (eax & 0xFF) eax = Link(menu, 0x0A, 0x27);
        }
    }
    if (Selected(menu) == 0x1B) {
        eax = ItemSelectable(menu, 0x9C);
        if (eax & 0xFF) eax = Link(menu, 0x0A, 0x23);
    }
    eax = GridMove(menu, 0x00314990, old, eax);
    const int16_t now = at<int16_t>(menu, 0x22);
    eax = (eax & 0xFFFF0000u) | uint16_t(now);
    if (now >= 0x1C && now <= 0x23) eax = Link(menu, 0x0A, 0x26);
    if (Selected(menu) == 0x1B) {
        eax = at<uint32_t>(menu, 4);
        at<uint16_t>(at<uint32_t>(eax, 0x6C), 0x0A) = 0x27;
    }
    return eax;
}

// left: the done key goes to the case key (0x25), or to the backspace (0x24) when that can be chosen; from the
// backspace nothing moves when the space bar (0x1b) cannot be chosen; the case key goes to 0x23
uint32_t CreateProfileMenu_MoveLeft(uint32_t menu, uint32_t eax) {
    Pushed ebx(t_ctx->ebx);
    Pushed esi(t_ctx->esi);
    const uint16_t ax = at<uint16_t>(menu, 0x22);
    eax = (eax & 0xFFFF0000u) | ax;
    const int32_t old = int16_t(ax);
    if (old == 0x27) {
        eax = ItemSelectable(menu, 0x8C);
        if (eax & 0xFF) {
            Link(menu, 0x0C, 0x25);
            eax = ItemSelectable(menu, 0x94);
            if (eax & 0xFF) eax = Link(menu, 0x0C, 0x24);
        }
    }
    if (Selected(menu) == 0x24) {
        eax = ItemSelectable(menu, 0x6C);
        if (eax & 0xFF) return eax;
    }
    if (Selected(menu) == 0x25) {
        eax = ItemSelectable(menu, 0x9C);
        if (eax & 0xFF) eax = Link(menu, 0x0C, 0x23);
    }
    GridMove(menu, 0x00314920, old, eax);
    eax = 0x27;
    if (at<uint16_t>(menu, 0x22) == 0x27) {
        at<uint16_t>(at<uint32_t>(at<uint32_t>(menu, 4), 0x9C), 0x0C) = 0x23;
    }
    if (Selected(menu) == 0x25) {
        at<uint16_t>(at<uint32_t>(at<uint32_t>(menu, 4), 0x94), 0x0C) = 0x27;
    }
    return eax;
}

// right: the backspace goes to the done key (0x27) when 0x13 can be chosen, the space bar to the letters (0x13) when
// 0x24 can be chosen; nothing moves from the done key when the case key cannot be chosen
uint32_t CreateProfileMenu_MoveRight(uint32_t menu, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    const uint16_t ax = at<uint16_t>(menu, 0x22);
    eax = (eax & 0xFFFF0000u) | ax;
    Pushed edi(t_ctx->edi);
    const int32_t old = int16_t(ax);
    if (old == 0x24) {
        eax = ItemSelectable(menu, 0x4C);
        if (eax & 0xFF) eax = Link(menu, 0x0E, 0x27);
    }
    if (Selected(menu) == 0x1B) {
        eax = ItemSelectable(menu, 0x90);
        if (eax & 0xFF) eax = Link(menu, 0x0E, 0x13);
    }
    if (Selected(menu) == 0x27) {
        eax = ItemSelectable(menu, 0x94);
        if (eax & 0xFF) return eax;
    }
    GridMove(menu, 0x003148B0, old, eax);
    eax = 0x24;
    if (at<uint16_t>(menu, 0x22) == 0x24) {
        at<uint16_t>(at<uint32_t>(at<uint32_t>(menu, 4), 0x90), 0x0E) = 0x13;
    }
    if (Selected(menu) == 0x1B) {
        at<uint16_t>(at<uint32_t>(at<uint32_t>(menu, 4), 0x6C), 0x0E) = 0x24;
    }
    return eax;
}
}  // namespace
}  // namespace
#define FE_KEYBOARD(addr, call)  \
    DECOMP_FUNC(addr) {          \
        ctx.eax = decomp::call;  \
        decomp::ReturnCdecl(ctx); \
    }

FE_KEYBOARD(0031B580, CreateProfileMenu_MoveUp(ctx.ecx, ctx.eax))
FE_KEYBOARD(0031B4B0, CreateProfileMenu_MoveDown(ctx.ecx, ctx.eax))
FE_KEYBOARD(0031B3D0, CreateProfileMenu_MoveLeft(ctx.ecx, ctx.eax))
FE_KEYBOARD(0031B310, CreateProfileMenu_MoveRight(ctx.ecx, ctx.eax))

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

// panel +0x3C, child +0x40
uint32_t ProfileMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00828ED0, 0x3C, false, {{0x40, false}}); }

// panel +0x3C, child +0x40
uint32_t AutosaveMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x0082A130, 0x3C, false, {{0x40, false}}); }

// panel +0x38, child +0x3C
uint32_t CreateProfileMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x0082A068, 0x38, false, {{0x3C, false}}); }
}  // namespace

DECOMP_FUNC(00013290) {
    ctx.eax = decomp::ProfileMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000133D0) {
    ctx.eax = decomp::AutosaveMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00330980) {
    ctx.eax = decomp::CreateProfileMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void ProfileMenu_Dtor(X86Context& c) {
    Push(c, c.esi);  // 00013310 push esi
    c.esi = c.ecx;  // 00013311 mov esi, ecx
    c.eax = c.esi;  // 00013313 mov eax, esi
    CallAt(c, 0x00013290, 0x0001331A);  // 00013315 call 0x00013290
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001331F jz 0x0001332A
        Push(c, c.esi);  // 00013321 push esi
        CallAt(c, 0x000428D0, 0x00013327);  // 00013322 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00013327 add esp, 0x04
    }
    c.eax = c.esi;  // 0001332A mov eax, esi
    c.esi = Pop(c);  // 0001332C pop esi
    return Ret(c, 0x4);  // 0001332D ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00013310) { decomp::exact::ProfileMenu_Dtor(ctx); }

DECOMP_FUNC(00013440) {
    const uint32_t menu = ctx.ecx;
    decomp::AutosaveMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00013820) {
    const uint32_t menu = ctx.ecx;
    decomp::CreateProfileMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

// ---- from fe_misc.cpp ----
// Front-end leftovers, decompiled: the memory unit's "not enough blocks" message and the three free space checks that
// show it, the profile keyboard's backspace, the HUD weapon name's construction, a save slot's (and every slot's) set
// up, a profile's defaults, the profile menu's choice of a save slot and its slot texts, the autosave menu's slots
// read, and the difficulty menu's set up.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t X86Context::*kEdx = &X86Context::edx;
constexpr uint32_t X86Context::*kEbx = &X86Context::ebx;
constexpr uint32_t X86Context::*kEsi = &X86Context::esi;

// the game's stack depth below the entry esp for the life of the scope (its pushes and locals), so the calls run on
// the same stack addresses as in the game (the C library keeps a stack address in a global)
struct Depth {
    uint32_t saved;
    explicit Depth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~Depth() { t_ctx->esp = saved; }
};

// a jump to another function at the end of this one (the game's jmp): it runs at the entry esp, on the caller's return
// address, and leaves eax, ecx and edx as it leaves them
uint32_t TailCall(uint32_t fn, std::initializer_list<RegArg> regs) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

// AutosaveMenu_OnProfilesRead (ebx the autosave menu): after a pending save (+0x51, cleared) the save of the slot
// +0x4c goes on (0x337f00, a jump: eax the slot, ecx the menu); else the slots looked at (0x8d50dd set, +0x36 cleared):
// a used slot with a name gives its name (+0x5c - 8) and its time (0x30cd70, +0x5c - 4) and is not free (+0x5c 0;
// 0x95fd14 from 0x8ddaa8), the autosave slot 0x8dce40 marked changed (+0x36, its id +0x38c kept in 0x8dcf14) when
// autosaving (0x8dcf10); a used slot without a name is freed; a free slot gets +0x5c 1; when autosaving with every slot
// free the id is cleared and +0x36 set. Then the texts redone (0x30ccb0), the dialogs refreshed (0x31f6e0) and the front
// end's save screen told (+0x44 1), or when autosaving told 2 and the save of the slot 0x8dce40 goes on (a jump)
uint32_t AutosaveMenu_OnProfilesRead(uint32_t menu) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    if (at<uint8_t>(menu, 0x51) != 0) {
        at<uint8_t>(menu, 0x51) = 0;
        return TailCall(0x00337F00, {{kEax, at<uint32_t>(menu, 0x4C)}, {kEcx, menu}});
    }
    c.esp = entry - 0x0C;  // push ebp, esi, edi
    uint32_t saves = title_global<uint32_t>(0x0095F480);
    title_global<uint8_t>(0x008D50DD) = 1;
    at<uint8_t>(menu, 0x36) = 0;
    uint32_t eax = 0;
    for (uint32_t slot = 0; slot < 4; slot++) {
        const uint32_t off = slot * 0x3CC, flag = menu + 0x5C + slot * 12;
        if (at<uint8_t>(saves, slot + 0x11E7) != 0) {
            eax = saves + off + 0x2A8;
            if (at<uint8_t>(saves, off + 0x2A8) != 0) {
                if (title_global<uint8_t>(0x008DCF10) != 0 && slot == title_global<uint32_t>(0x008DCE40) &&
                    at<uint32_t>(saves, off + 0x38C) != title_global<uint32_t>(0x008DCF14)) {
                    title_global<uint32_t>(0x008DCF14) = at<uint32_t>(saves, off + 0x38C);
                    at<uint8_t>(menu, 0x36) = 1;
                }
                at<uint32_t>(flag, -8u) = eax;
                eax = CallRegs(0x0030CD70, {{kEax, eax}, {kEcx, saves}, {kEbx, menu}, {kEsi, slot}, {&X86Context::edi, flag},
                                            {&X86Context::ebp, off}}, {});
                saves = title_global<uint32_t>(0x0095F480);
                at<uint32_t>(flag, -4u) = eax;
                at<uint8_t>(flag, 0) = 0;
                c.xmm[0].u[0] = title_global<uint32_t>(0x008DDAA8);  // movss: xmm0 the float, its upper lanes 0
                c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
                title_global<uint32_t>(0x0095FD14) = c.xmm[0].u[0];
                continue;
            }
            at<uint8_t>(saves, slot + 0x11E7) = 0;
        }
        at<uint8_t>(flag, 0) = 1;
    }
    if (title_global<uint8_t>(0x008DCF10) != 0) {
        bool all_free = true;
        for (uint32_t slot = 0; slot < 4; slot++)
            if (at<uint8_t>(menu, 0x5C + slot * 12) == 0) all_free = false;
        if (all_free) {
            title_global<uint32_t>(0x008DCF14) = 0;
            at<uint8_t>(menu, 0x36) = 1;
        }
    }
    CallRegs(0x0030CCB0, {{kEsi, menu}}, {});
    eax = CallRegs(0x0031F6E0, {{kEax, title_global<uint32_t>(0x0095F900)}, {kEsi, menu}}, {});
    const uint32_t screen = at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095F8FC), 4), 0x1C);
    c.esp = entry;
    if (title_global<uint8_t>(0x008DCF10) == 0) {
        at<uint32_t>(screen, 0x44) = 1;
        return title_global<uint32_t>(0x0095F8FC);
    }
    at<uint32_t>(screen, 0x44) = 2;
    return TailCall(0x00337F00, {{kEax, title_global<uint32_t>(0x008DCE40)}, {kEcx, menu}});
}
}  // namespace
}  // namespace

// the menu in esi
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// CreateProfileMenu_Backspace (esi the menu): with a name typed (+0x198, length +0x1ac) its last letter dropped (the
// cursor "_" put in its place for the text shown: the name label found by 0x3215c0 under the panel +0x38 and set,
// +0x6c), the name ended; below 15 letters all 40 keys (the menu's +4) enabled again (+0x20 with 0); with the name
// empty the finish, space and backspace keys (items 0x26, 0x24, 0x27) disabled
static void CreateProfileMenu_Backspace(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x1ACu);  // 003258C0 mov eax, [esi+0x1AC]
    if (int32_t(c.eax) <= 0) goto loc_00325976;  // 003258C8 jle 0x00325976
    c.eax = c.eax - 1u;  // 003258CE dec eax
    W32(c.esi + 0x1ACu, c.eax);  // 003258CF mov [esi+0x1AC], eax
    W8(c.eax + c.esi * 1 + 0x198u, uint8_t(0x5Fu));  // 003258D5 mov byte ptr [eax+esi*1+0x198], 0x5F
    c.eax = R32(c.esi + 0x1ACu);  // 003258DD mov eax, [esi+0x1AC]
    Push(c, c.ebx);  // 003258E3 push ebx
    W8(c.esi + c.eax * 1 + 0x199u, uint8_t(0x0u));  // 003258E4 mov byte ptr [esi+eax*1+0x199], 0x00
    c.ecx = R32(c.esi + 0x38u);  // 003258EC mov ecx, [esi+0x38]
    Push(c, c.ecx);  // 003258EF push ecx
    c.ebx = 0x82B1BCu;  // 003258F0 mov ebx, 0x82B1BC
    CallAt(c, 0x003215C0, 0x003258FA);  // 003258F5 call 0x003215C0
    c.edx = R32(c.eax);  // 003258FA mov edx, [eax]
    c.ecx = c.esi + 0x198u;  // 003258FC lea ecx, [esi+0x198]
    Push(c, c.ecx);  // 00325902 push ecx
    c.ecx = c.eax;  // 00325903 mov ecx, eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x00325908);  // 00325905 call [edx+0x6C]
    c.edx = R32(c.esi + 0x1ACu);  // 00325908 mov edx, [esi+0x1AC]
    W8(c.esi + c.edx * 1 + 0x198u, uint8_t(0x0u));  // 0032590E mov byte ptr [esi+edx*1+0x198], 0x00
    ua = R32(c.esi + 0x1ACu); ub = 0xFu;
    c.ebx = Pop(c);  // 0032591D pop ebx
    if (int32_t(ua) >= int32_t(ub)) goto loc_0032593C;  // 0032591E jnl 0x0032593C
    Push(c, c.edi);  // 00325920 push edi
    c.edi = 0u;  // 00325921 xor edi, edi
loc_00325923:
    c.eax = R32(c.esi + 0x4u);  // 00325923 mov eax, [esi+0x04]
    c.ecx = R32(c.edi + c.eax * 1);  // 00325926 mov ecx, [edi+eax*1]
    c.edx = R32(c.ecx);  // 00325929 mov edx, [ecx]
    Push(c, 0x0u);  // 0032592B push 0x00
    CallAt(c, R32(c.edx + 0x20u), 0x00325930);  // 0032592D call [edx+0x20]
    c.edi = c.edi + 0x4u;  // 00325930 add edi, 0x04
    if (int32_t(c.edi) <= int32_t(0x9Cu)) goto loc_00325923;  // 00325939 jle 0x00325923
    c.edi = Pop(c);  // 0032593B pop edi
loc_0032593C:
    c.eax = R32(c.esi + 0x1ACu);  // 0032593C mov eax, [esi+0x1AC]
    if (c.eax != 0) goto loc_00325976;  // 00325944 jnz 0x00325976
    c.eax = R32(c.esi + 0x4u);  // 00325946 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x98u);  // 00325949 mov ecx, [eax+0x98]
    c.edx = R32(c.ecx);  // 0032594F mov edx, [ecx]
    Push(c, 0x1u);  // 00325951 push 0x01
    CallAt(c, R32(c.edx + 0x20u), 0x00325956);  // 00325953 call [edx+0x20]
    c.eax = R32(c.esi + 0x4u);  // 00325956 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x90u);  // 00325959 mov ecx, [eax+0x90]
    c.edx = R32(c.ecx);  // 0032595F mov edx, [ecx]
    Push(c, 0x1u);  // 00325961 push 0x01
    CallAt(c, R32(c.edx + 0x20u), 0x00325966);  // 00325963 call [edx+0x20]
    c.eax = R32(c.esi + 0x4u);  // 00325966 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x9Cu);  // 00325969 mov ecx, [eax+0x9C]
    c.edx = R32(c.ecx);  // 0032596F mov edx, [ecx]
    Push(c, 0x1u);  // 00325971 push 0x01
    CallAt(c, R32(c.edx + 0x20u), 0x00325976);  // 00325973 call [edx+0x20]
loc_00325976:
    return Ret(c);  // 00325976 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(003258C0) { decomp::exact::CreateProfileMenu_Backspace(ctx); }

// the autosave menu in ebx
DECOMP_FUNC(003381C0) {
    ctx.eax = decomp::AutosaveMenu_OnProfilesRead(ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// ---- from fe_options.cpp ----
// The front end's options and profile screens, decompiled: the options and gameplay screens' selection restored (with
// the background movie opened once), the advanced options' resume, the single player screen's update, an option
// item's next value, the create profile screen's select and finish, the autosave slot.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t X86Context::*kEdi = &X86Context::edi;
constexpr uint32_t kMovieOpen = 0x00332030;         // Movie_Open (cdecl, the name; answers in al)
constexpr uint32_t kSetQuadRect = 0x0005DED0;       // nglSetQuadRect (cdecl: quad, x, y, w, h)

uint32_t WithAl(uint32_t eax, uint8_t al) { return (eax & ~0xFFu) | al; }

// a method of a UI object by its vtable slot (thiscall), the vtable in the given register
uint32_t Method_fe_options(uint32_t object, uint32_t slot, std::initializer_list<uint32_t> args, uint32_t X86Context::*vt_reg) {
    const uint32_t vtable = at<uint32_t>(object, 0);
    return CallRegs(at<uint32_t>(vtable, slot), {{kEcx, object}, {vt_reg, vtable}}, args);
}

// CreateProfileMenu_HandleSelect: the type sound played; a key below 0x24 typed (0x325980, the key in ebx), else
// 0x24 to 0x27 through the game's jump table: backspace, the case switched, the name finished
uint32_t CreateProfileMenu_HandleSelect(uint32_t menu, uint32_t key) {
    Depth d(4);  // push esi
    CallRegs(0x0032D660, {{kEsi, menu}}, {});
    if (int32_t(key) <= 0x23) return CallRegs(0x00325980, {{kEax, key}, {kEsi, menu}}, {});
    const uint32_t i = key - 0x24;
    if (i > 3) return key;
    // the game's jump table (0x338c84): one of the targets above, read as the game reads it
    switch (title_global<uint32_t>(0x00338C84 + i * 4)) {
    case 0x00338C60: return CallRegs(0x00325980, {{kEax, key}, {kEsi, menu}, {kEcx, i}}, {});
    case 0x00338C69: return CallRegs(0x003258C0, {{kEax, key}, {kEsi, menu}, {kEcx, i}}, {});
    case 0x00338C72: return CallRegs(0x0030D4C0, {{kEax, key}, {kEsi, menu}, {kEcx, i}}, {});
    case 0x00338C7B: return CallRegs(0x00338B70, {{kEax, key}, {kEsi, menu}, {kEcx, i}}, {});
    default: return key;
    }
}


// CreateProfileMenu_Finish: the typed name (+0x198, length +0x1ac) stripped of trailing blanks and copied to the
// profile name 0x8dce30 (16 bytes), the keyboard closed (0x316320), the background movie opened (no flag check
// here); then the screen manager closed with 1 when the profile was made from the in-game menu (0x8dd1cf) or the
// screen asked so once (+0x34), else the dialog state set to 3 and the menu's owner closed with 15
uint32_t CreateProfileMenu_Finish(uint32_t menu) {
    X86Context& c = *t_ctx;
    int32_t n = int32_t(at<uint32_t>(menu, 0x1AC)) - 1;
    if (n > 0) {
        c.ecx = WithAl(c.ecx, 0x20);
        while (at<uint8_t>(menu, 0x198 + uint32_t(n)) == 0x20) {
            at<uint8_t>(menu, 0x198 + uint32_t(n)) = 0;
            if (--n <= 0) break;
        }
    }
    for (uint32_t i = 0; i < 0x10; i++) title_global<uint8_t>(0x008DCE30 + i) = at<uint8_t>(menu, 0x198 + i);
    Call(0x00316320, {0});
    if (Call(kMovieOpen, {0x0082CACC}) & 0xFF) {
        Call(kSetQuadRect, {title_global<uint32_t>(0x0095F458), 0, 0, 0x44200000, 0x43F00000});
        title_global<uint8_t>(0x0095F91A) = 1;
    }
    if (title_global<uint8_t>(0x008DD1CF) == 1) return Method_fe_options(title_global<uint32_t>(0x0095F8F8), 0x0C, {1}, kEax);
    if (at<uint8_t>(menu, 0x34) != 0) {
        at<uint8_t>(menu, 0x34) = 0;
        return Method_fe_options(title_global<uint32_t>(0x0095F8F8), 0x0C, {1}, kEdx);
    }
    const uint32_t screens = title_global<uint32_t>(0x0095F8F8);
    at<uint32_t>(at<uint32_t>(at<uint32_t>(screens, 4), 0x3C), 0x4C) = 3;
    return Method_fe_options(at<uint32_t>(menu, 8), 0x0C, {0x0F}, kEax);
}

// AutosaveMenu_SelectSlot: when the save device has room (0x333e20) the slot taken (the profile's +0x11ec and the
// menu's +0x4c); with no device trouble (+0x36, +0x37) the save started (0x3334b0), else the overwrite dialog shown,
// its two buttons given their handlers and the first button selected and highlighted
uint32_t AutosaveMenu_SelectSlot(uint32_t menu, uint32_t slot) {
    Depth d(8);  // push esi, edi
    uint32_t eax = CallRegs(0x00333E20, {{kEsi, menu}, {kEdi, slot}}, {});
    if ((eax & 0xFF) == 0) return eax;
    at<uint32_t>(title_global<uint32_t>(0x0095F480), 0x11EC) = slot;
    at<uint32_t>(menu, 0x4C) = slot;
    if (at<uint8_t>(menu, 0x36) == 0 && at<uint8_t>(menu, 0x37) == 0) {
        at<uint8_t>(menu, 0x50) = 0;
        return CallRegs(0x003334B0, {{kEsi, menu}, {kEdi, slot}}, {});
    }
    at<uint8_t>(menu, 0x50) = 1;
    uint32_t mgr = title_global<uint32_t>(0x0095F900);
    CallRegs(0x003319E0, {{kEax, 0x0082AE6C}, {kEcx, mgr}, {kEsi, menu}, {kEdi, slot}}, {mgr, 0, 0, 0x0082DFEB, 1});
    mgr = title_global<uint32_t>(0x0095F900);
    CallRegs(0x00012320, {{kEax, mgr}, {kEsi, menu}, {kEdi, slot}}, {0x0082C8B8, 0x003335A0});
    mgr = title_global<uint32_t>(0x0095F900);
    CallRegs(0x00012320, {{kEax, mgr}, {kEsi, menu}, {kEdi, slot}}, {0x0082C8A8, 0x003125D0});
    mgr = title_global<uint32_t>(0x0095F900);
    const uint32_t button = at<uint32_t>(at<uint32_t>(mgr, 4), (at<uint32_t>(mgr, 0x0C) != 0 ? 1u : 0u) * 4);
    at<uint16_t>(button, 0x22) = 1;
    at<uint8_t>(button, 0x5A) = 1;
    mgr = title_global<uint32_t>(0x0095F900);
    const uint32_t index = at<uint32_t>(mgr, 0x0C) != 0 ? 1u : 0u;
    const uint32_t list = at<uint32_t>(mgr, 4);
    return CallRegs(0x0031F4B0, {{kEax, WithAl(mgr, 1)}, {kEcx, index}, {kEdx, list}, {kEsi, at<uint32_t>(mgr, 0x0C)},
                                 {kEdi, at<uint32_t>(list, index * 4)}}, {});
}
}  // namespace
}  // namespace

// the menu in ecx, the key (ret 4)
DECOMP_FUNC(00338C40) {
    ctx.eax = decomp::CreateProfileMenu_HandleSelect(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the menu in esi
DECOMP_FUNC(00338B70) {
    ctx.eax = decomp::CreateProfileMenu_Finish(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the menu in ecx, the slot in eax
DECOMP_FUNC(00337F00) {
    ctx.eax = decomp::AutosaveMenu_SelectSlot(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// ---- from fe_profile.cpp ----
// The create profile screen's keyboard, decompiled: its letter keys switched between lower and upper case.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// a call that leaves eax, ecx and edx as the callee leaves them (the caller reads them on); the regs set first
uint32_t CallLeave(uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

// CreateProfileMenu_ToggleCase: the keyboard's case flag (+0x1a8) flipped and its 26 letter keys (items 10 to 35 of
// the menu's +4) given their letter (+0x30 text): lower case when the flag was set, else upper. The one-letter text
// is built in the game's own frame (a word below the return address, its slot first holding ecx), so the keys get
// the same pointer; eax and edx as the last call leaves them, ecx that frame word
void CreateProfileMenu_ToggleCase(uint32_t menu) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    const uint32_t slot = entry - 4;  // the game's push ecx
    kernel::W32(slot, c.ecx);
    kernel::G<uint8_t>(entry - 1) = 0;
    const uint32_t text = entry - 2;
    const bool was_lower = at<uint8_t>(menu, 0x1A8) != 0;
    at<uint8_t>(menu, 0x1A8) = was_lower ? 0 : 1;
    c.esp = entry - 8;  // the game's depth at its calls (push ecx, push ebx)
    for (uint32_t key = 10; key <= 0x23; key++) {
        kernel::G<uint8_t>(text) = uint8_t(key + (was_lower ? 0x57 : 0x37));
        const uint32_t item = at<uint32_t>(at<uint32_t>(menu, 4), key * 4);
        const uint32_t vt = at<uint32_t>(item, 0);
        if (was_lower)
            CallLeave(at<uint32_t>(vt, 0x30), {{&X86Context::ecx, item}, {&X86Context::edx, vt}, {&X86Context::eax, text}},
                      {text});
        else
            CallLeave(at<uint32_t>(vt, 0x30), {{&X86Context::ecx, item}, {&X86Context::eax, vt}, {&X86Context::edx, text}},
                      {text});
    }
    c.esp = entry;
    c.ecx = kernel::R32(slot);
}
}  // namespace
}  // namespace

// the menu in esi
DECOMP_FUNC(0030D4C0) {
    decomp::CreateProfileMenu_ToggleCase(ctx.esi);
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

// ProfileMenu_StopMovieIfIdle (0031B680): stops the movie unless one is being kept
void ProfileMenu_StopMovieIfIdle(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x95F91Au)));  // 0031B680 mov al, byte ptr [0x0095F91A]
    if ((c.eax & 0xFF) == 0) {  // 0031B687 jnz 0x0031B691
        Push(c, 0x0u);  // 0031B689 push 0x00
        CallAt(c, 0x00316320, 0x0031B690);  // 0031B68B call 0x00316320
        c.ecx = Pop(c);  // 0031B690 pop ecx
    }
    return Ret(c, 0x4);  // 0031B691 ret 0x04
}

// ProfileMenu_RetrySaveAfterError (00325870): closes the dialog, marks the profile slots dirty and refreshes them
void ProfileMenu_RetrySaveAfterError(X86Context& c) {
    c.eax = R32(0x95F900u);  // 00325870 mov eax, [0x0095F900]
    Push(c, c.esi);  // 00325875 push esi
    CallAt(c, 0x0031F6E0, 0x0032587B);  // 00325876 call 0x0031F6E0
    c.eax = R32(0x95F8F8u);  // 0032587B mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 00325880 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x3Cu);  // 00325883 mov edx, [ecx+0x3C]
    W32(c.edx + 0x48u, 0x1u);  // 00325886 mov dword ptr [edx+0x48], 0x01
    c.eax = R32(0x95F8F8u);  // 0032588D mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 00325892 mov ecx, [eax+0x04]
    c.esi = R32(c.ecx + 0x3Cu);  // 00325895 mov esi, [ecx+0x3C]
    c.eax = c.esi + 0x6Cu;  // 00325898 lea eax, [esi+0x6C]
    c.ecx = 0x4u;  // 0032589B mov ecx, 0x04
loc_003258A0:
    W8(c.eax, uint8_t(0x1u));  // 003258A0 mov byte ptr [eax], 0x01
    c.eax = c.eax + 0xCu;  // 003258A3 add eax, 0x0C
    c.ecx = c.ecx - 1u;  // 003258A6 dec ecx
    if (c.ecx != 0) goto loc_003258A0;  // 003258A7 jnz 0x003258A0
    CallAt(c, 0x00312690, 0x003258AE);  // 003258A9 call 0x00312690
    SetLow8(c.eax, 0x1u);  // 003258AE mov al, 0x01
    c.esi = Pop(c);  // 003258B0 pop esi
    return Ret(c);  // 003258B1 ret
}

// AutosaveDlg_ShowSaveWarning (003335A0): clears the autosave menu's busy flag and shows the save warning
void AutosaveDlg_ShowSaveWarning(X86Context& c) {
    c.eax = R32(0x95F8FCu);  // 003335A0 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 003335A5 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x1Cu);  // 003335A8 mov edx, [ecx+0x1C]
    W8(c.edx + 0x50u, uint8_t(0x0u));  // 003335AB mov byte ptr [edx+0x50], 0x00
    c.eax = R32(0x95F8FCu);  // 003335AF mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 003335B4 mov ecx, [eax+0x04]
    Push(c, c.esi);  // 003335B7 push esi
    c.esi = R32(c.ecx + 0x1Cu);  // 003335B8 mov esi, [ecx+0x1C]
    CallAt(c, 0x003334B0, 0x003335C0);  // 003335BB call 0x003334B0
    SetLow8(c.eax, 0u);  // 003335C0 xor al, al
    c.esi = Pop(c);  // 003335C2 pop esi
    return Ret(c);  // 003335C3 ret
}

// AutosaveDlg_ShowDeleteWarning (003335D0): shows MEM_XBOX_DELETE_WARNING and rescans the save slots for the autosave menu
void AutosaveDlg_ShowDeleteWarning(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 003335D0 mov eax, [0x0095F900]
    Push(c, c.edi);  // 003335D5 push edi
    Push(c, 0x1u);  // 003335D6 push 0x01
    Push(c, 0x82DFEBu);  // 003335D8 push 0x82DFEB
    Push(c, 0x0u);  // 003335DD push 0x00
    Push(c, 0x0u);  // 003335DF push 0x00
    Push(c, c.eax);  // 003335E1 push eax
    c.eax = 0x82ADC4u;  // 003335E2 mov eax, 0x82ADC4
    CallAt(c, 0x003319E0, 0x003335EC);  // 003335E7 call 0x003319E0
    c.eax = R32(0x95F900u);  // 003335EC mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 003335F1 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 003335F4 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 003335F8 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 003335FB setnz cl
    SetLow8(c.eax, 0x1u);  // 003335FE mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00333600 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00333608);  // 00333603 call 0x0031F4B0
    c.eax = R32(0x95F8FCu);  // 00333608 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0033360D mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x1Cu);  // 00333610 mov edx, [ecx+0x1C]
    W8(c.edx + 0x39u, uint8_t(0x1u));  // 00333613 mov byte ptr [edx+0x39], 0x01
    c.eax = R32(0x95F8FCu);  // 00333617 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0033361C mov ecx, [eax+0x04]
    c.eax = R32(0x95F480u);  // 0033361F mov eax, [0x0095F480]
    c.edx = R32(c.ecx + 0x1Cu);  // 00333624 mov edx, [ecx+0x1C]
    Push(c, c.eax);  // 00333627 push eax
    W32(c.edx + 0x44u, 0x2u);  // 00333628 mov dword ptr [edx+0x44], 0x02
    CallAt(c, 0x0032D200, 0x00333634);  // 0033362F call 0x0032D200
    SetLow8(c.eax, 0u);  // 00333634 xor al, al
    c.edi = Pop(c);  // 00333636 pop edi
    return Ret(c);  // 00333637 ret
}

// ProfileDlg_ShowSaveWarning (00334C70): clears the profile menu's busy flag and shows the save warning
void ProfileDlg_ShowSaveWarning(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 00334C70 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 00334C75 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x3Cu);  // 00334C78 mov edx, [ecx+0x3C]
    W8(c.edx + 0x54u, uint8_t(0x0u));  // 00334C7B mov byte ptr [edx+0x54], 0x00
    c.eax = R32(0x95F8F8u);  // 00334C7F mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 00334C84 mov ecx, [eax+0x04]
    Push(c, c.esi);  // 00334C87 push esi
    c.esi = R32(c.ecx + 0x3Cu);  // 00334C88 mov esi, [ecx+0x3C]
    CallAt(c, 0x00334B70, 0x00334C90);  // 00334C8B call 0x00334B70
    SetLow8(c.eax, 0u);  // 00334C90 xor al, al
    c.esi = Pop(c);  // 00334C92 pop esi
    return Ret(c);  // 00334C93 ret
}

// ProfileScreen_Update (00335550): updates the menu, pumps the loading screen and polls the storage
void ProfileScreen_Update(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00335550 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00335554 push esi
    Push(c, c.eax);  // 00335555 push eax
    c.esi = c.ecx;  // 00335556 mov esi, ecx
    CallAt(c, 0x00314BA0, 0x0033555D);  // 00335558 call 0x00314BA0
    CallAt(c, 0x00331FB0, 0x00335562);  // 0033555D call 0x00331FB0
    CallAt(c, 0x0030D3E0, 0x00335567);  // 00335562 call 0x0030D3E0
    c.esi = Pop(c);  // 00335567 pop esi
    return Ret(c, 0x4);  // 00335568 ret 0x04
}

// AutosaveMenu_OnSelect (00337FD0): picks the save slot when no dialog is up
void AutosaveMenu_OnSelect(X86Context& c) {
    c.eax = R32(0x95F900u);  // 00337FD0 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00337FD5 mov edx, [eax+0x0C]
    if (int32_t(c.edx) < 0) {  // 00337FDA jnl 0x00337FF3
        c.eax = R32(c.esp + 0x4u);  // 00337FDC mov eax, [esp+0x04]
        W8(c.ecx + 0x37u, uint8_t(0x1u));  // 00337FE0 mov byte ptr [ecx+0x37], 0x01
        W32(c.ecx + 0x44u, 0x2u);  // 00337FE4 mov dword ptr [ecx+0x44], 0x02
        W32(c.ecx + 0x4Cu, c.eax);  // 00337FEB mov [ecx+0x4C], eax
        CallAt(c, 0x00337F00, 0x00337FF3);  // 00337FEE call 0x00337F00
    }
    return Ret(c, 0x4);  // 00337FF3 ret 0x04
}

// AutosaveDlg_SelectSlotNo (003380D0): answers no and picks the remembered slot
void AutosaveDlg_SelectSlotNo(X86Context& c) {
    c.eax = R32(0x95F8FCu);  // 003380D0 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 003380D5 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x1Cu);  // 003380D8 mov edx, [ecx+0x1C]
    W32(c.edx + 0x48u, 0x0u);  // 003380DB mov dword ptr [edx+0x48], 0x00
    c.eax = R32(0x95F8FCu);  // 003380E2 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 003380E7 mov ecx, [eax+0x04]
    c.ecx = R32(c.ecx + 0x1Cu);  // 003380EA mov ecx, [ecx+0x1C]
    c.eax = R32(c.ecx + 0x4Cu);  // 003380ED mov eax, [ecx+0x4C]
    CallAt(c, 0x00337F00, 0x003380F5);  // 003380F0 call 0x00337F00
    SetLow8(c.eax, 0u);  // 003380F5 xor al, al
    return Ret(c);  // 003380F7 ret
}

// AutosaveDlg_SelectCurrentSlot (00338190): answers yes and picks the current slot
void AutosaveDlg_SelectCurrentSlot(X86Context& c) {
    c.eax = R32(0x95F8FCu);  // 00338190 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 00338195 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x1Cu);  // 00338198 mov edx, [ecx+0x1C]
    W32(c.edx + 0x44u, 0x2u);  // 0033819B mov dword ptr [edx+0x44], 0x02
    c.eax = R32(0x95F8FCu);  // 003381A2 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 003381A7 mov ecx, [eax+0x04]
    c.eax = R32(0x8DCE40u);  // 003381AA mov eax, [0x008DCE40]
    c.ecx = R32(c.ecx + 0x1Cu);  // 003381AF mov ecx, [ecx+0x1C]
    CallAt(c, 0x00337F00, 0x003381B7);  // 003381B2 call 0x00337F00
    SetLow8(c.eax, 0u);  // 003381B7 xor al, al
    return Ret(c);  // 003381B9 ret
}

// AutosaveDlg_CheckStorage (00338300): clears the result and checks the storage again
void AutosaveDlg_CheckStorage(X86Context& c) {
    c.eax = R32(0x95F8FCu);  // 00338300 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 00338305 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x1Cu);  // 00338308 mov edx, [ecx+0x1C]
    W32(c.edx + 0x44u, 0x0u);  // 0033830B mov dword ptr [edx+0x44], 0x00
    c.eax = R32(0x95F8FCu);  // 00338312 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 00338317 mov ecx, [eax+0x04]
    Push(c, c.esi);  // 0033831A push esi
    c.esi = R32(c.ecx + 0x1Cu);  // 0033831B mov esi, [ecx+0x1C]
    CallAt(c, 0x00333EE0, 0x00338323);  // 0033831E call 0x00333EE0
    SetLow8(c.eax, 0u);  // 00338323 xor al, al
    c.esi = Pop(c);  // 00338325 pop esi
    return Ret(c);  // 00338326 ret
}

// ProfileDlg_SelectProfile (003388C0): clears the result and selects the remembered profile
void ProfileDlg_SelectProfile(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 003388C0 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 003388C5 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x3Cu);  // 003388C8 mov edx, [ecx+0x3C]
    W32(c.edx + 0x4Cu, 0x0u);  // 003388CB mov dword ptr [edx+0x4C], 0x00
    c.eax = R32(0x95F8F8u);  // 003388D2 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 003388D7 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x3Cu);  // 003388DA mov eax, [ecx+0x3C]
    Push(c, c.eax);  // 003388DD push eax
    c.eax = R32(c.eax + 0x50u);  // 003388DE mov eax, [eax+0x50]
    CallAt(c, 0x00338710, 0x003388E6);  // 003388E1 call 0x00338710
    return Ret(c);  // 003388E6 ret
}

// ProfileMenu_CheckStorage (00338960): checks the storage device and moves the profile menu to its next step
void ProfileMenu_CheckStorage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x95F480u);  // 00338960 mov eax, [0x0095F480]
    c.esp = c.esp - 0x20u;  // 00338965 sub esp, 0x20
    Push(c, c.ebx);  // 00338968 push ebx
    CallAt(c, 0x0031ACF0, 0x0033896E);  // 00338969 call 0x0031ACF0
    c.ebx = 0u;  // 0033896E xor ebx, ebx
    Push(c, 0x8u);  // 00338970 push 0x08
    W8(c.esi + 0x95u, uint8_t((c.ebx & 0xFF)));  // 00338972 mov byte ptr [esi+0x95], bl
    W8(c.esi + 0x96u, uint8_t((c.ebx & 0xFF)));  // 00338978 mov byte ptr [esi+0x96], bl
    W8(c.esi + 0x37u, uint8_t((c.ebx & 0xFF)));  // 0033897E mov byte ptr [esi+0x37], bl
    CallAt(c, 0x000D0C90, 0x00338986);  // 00338981 call 0x000D0C90
    c.eax = c.esp + 0x8u;  // 00338986 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0033898A push eax
    W8(c.esi + 0x61u, uint8_t((c.ebx & 0xFF)));  // 0033898B mov byte ptr [esi+0x61], bl
    CallAt(c, 0x000D1B40, 0x00338993);  // 0033898E call 0x000D1B40
    c.esp = c.esp + 0x8u;  // 00338993 add esp, 0x08
    if (c.eax != 0xFFFFFFFEu) {  // 00338999 jz 0x003389A5
        if (c.eax != c.ebx) goto loc_003389DC;  // 0033899D jnz 0x003389DC
        if (R32(c.esp + 0x1Cu) != c.ebx) goto loc_003389DC;  // 003389A3 jnz 0x003389DC
    }
    c.eax = R32(c.esi + 0x4Cu);  // 003389A5 mov eax, [esi+0x4C]
    if (c.eax != 0x1u) goto loc_003389C0;  // 003389AB jnz 0x003389C0
loc_003389AD:
    c.eax = c.esi;  // 003389AD mov eax, esi
    CallAt(c, 0x00312850, 0x003389B4);  // 003389AF call 0x00312850
    W32(c.esi + 0x48u, 0x1u);  // 003389B4 mov dword ptr [esi+0x48], 0x01
    c.ebx = Pop(c);  // 003389BB pop ebx
    c.esp = c.esp + 0x20u;  // 003389BC add esp, 0x20
    return Ret(c);  // 003389BF ret
loc_003389C0:
    if (c.eax == 0x2u) goto loc_00338A2C;  // 003389C3 jz 0x00338A2C
    if (c.eax != c.ebx) {  // 003389C7 jz 0x003389CE
        if (c.eax != 0x3u) goto loc_00338A3B;  // 003389CC jnz 0x00338A3B
    }
    W8(c.esi + 0x37u, uint8_t(0x1u));  // 003389CE mov byte ptr [esi+0x37], 0x01
    CallAt(c, 0x003351E0, 0x003389D7);  // 003389D2 call 0x003351E0
    c.ebx = Pop(c);  // 003389D7 pop ebx
    c.esp = c.esp + 0x20u;  // 003389D8 add esp, 0x20
    return Ret(c);  // 003389DB ret
loc_003389DC:
    if (uint32_t(R8(0x8DD1D0u)) == (c.ebx & 0xFF)) {  // 003389E2 jnz 0x003389ED
        CallAt(c, 0x00335460, 0x003389E9);  // 003389E4 call 0x00335460
        if ((c.eax & 0xFF) == 0) goto loc_00338A3B;  // 003389EB jz 0x00338A3B
    }
    CallAt(c, 0x0030C300, 0x003389F2);  // 003389ED call 0x0030C300
    if ((c.eax & 0xFF) != 0) goto loc_00338A36;  // 003389F4 jnz 0x00338A36
    ua = R32(c.esi + 0x48u); ub = 0x2u;
    W8(c.esi + 0x39u, uint8_t((c.ebx & 0xFF)));  // 003389FA mov byte ptr [esi+0x39], bl
    if (ua != ub) goto loc_00338A16;  // 003389FD jnz 0x00338A16
    if (R32(c.esi + 0x4Cu) != 0x3u) goto loc_00338A16;  // 00338A03 jnz 0x00338A16
    c.eax = R32(c.esi + 0x50u);  // 00338A05 mov eax, [esi+0x50]
    Push(c, c.esi);  // 00338A08 push esi
    W8(c.esi + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00338A09 mov byte ptr [esi+0x34], bl
    CallAt(c, 0x00338710, 0x00338A11);  // 00338A0C call 0x00338710
    c.ebx = Pop(c);  // 00338A11 pop ebx
    c.esp = c.esp + 0x20u;  // 00338A12 add esp, 0x20
    return Ret(c);  // 00338A15 ret
loc_00338A16:
    c.eax = R32(c.esi + 0x4Cu);  // 00338A16 mov eax, [esi+0x4C]
    if (c.eax == c.ebx) goto loc_003389AD;  // 00338A1B jz 0x003389AD
    if (c.eax == 0x3u) goto loc_003389AD;  // 00338A20 jz 0x003389AD
    if (c.eax == 0x1u) goto loc_003389AD;  // 00338A25 jz 0x003389AD
    if (c.eax != 0x2u) goto loc_00338A3B;  // 00338A2A jnz 0x00338A3B
loc_00338A2C:
    CallAt(c, 0x003352D0, 0x00338A31);  // 00338A2C call 0x003352D0
    c.ebx = Pop(c);  // 00338A31 pop ebx
    c.esp = c.esp + 0x20u;  // 00338A32 add esp, 0x20
    return Ret(c);  // 00338A35 ret
loc_00338A36:
    CallAt(c, 0x00335180, 0x00338A3B);  // 00338A36 call 0x00335180
loc_00338A3B:
    c.ebx = Pop(c);  // 00338A3B pop ebx
    c.esp = c.esp + 0x20u;  // 00338A3C add esp, 0x20
    return Ret(c);  // 00338A3F ret
}
}  // namespace
DECOMP_FUNC(0031B680) { decomp::ProfileMenu_StopMovieIfIdle(ctx); }
DECOMP_FUNC(00325870) { decomp::ProfileMenu_RetrySaveAfterError(ctx); }
DECOMP_FUNC(003335A0) { decomp::AutosaveDlg_ShowSaveWarning(ctx); }
DECOMP_FUNC(003335D0) { decomp::AutosaveDlg_ShowDeleteWarning(ctx); }
DECOMP_FUNC(00334C70) { decomp::ProfileDlg_ShowSaveWarning(ctx); }
DECOMP_FUNC(00335550) { decomp::ProfileScreen_Update(ctx); }
DECOMP_FUNC(00337FD0) { decomp::AutosaveMenu_OnSelect(ctx); }
DECOMP_FUNC(003380D0) { decomp::AutosaveDlg_SelectSlotNo(ctx); }
DECOMP_FUNC(00338190) { decomp::AutosaveDlg_SelectCurrentSlot(ctx); }
DECOMP_FUNC(00338300) { decomp::AutosaveDlg_CheckStorage(ctx); }
DECOMP_FUNC(003388C0) { decomp::ProfileDlg_SelectProfile(ctx); }
DECOMP_FUNC(00338960) { decomp::ProfileMenu_CheckStorage(ctx); }

// ---- a3 round 2 ----
// Agent 3, round 2: small functions of 0x1E0000 and above: a profile dialog.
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

// UI_ShowProfileDialog (003352D0): shows the dialog 0x82B094 (UI_ShowDialog), adds its button 0x82B0B0 with the handler 0x31B250 and lays out its buttons (Dialog_LayoutButtons)
void UI_ShowProfileDialog(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 003352D0 mov eax, [0x0095F900]
    Push(c, c.esi);  // 003352D5 push esi
    Push(c, c.edi);  // 003352D6 push edi
    Push(c, 0x1u);  // 003352D7 push 0x01
    Push(c, 0x82DFEBu);  // 003352D9 push 0x82DFEB
    Push(c, 0x0u);  // 003352DE push 0x00
    Push(c, 0x0u);  // 003352E0 push 0x00
    Push(c, c.eax);  // 003352E2 push eax
    c.eax = 0x82B094u;  // 003352E3 mov eax, 0x82B094
    CallAt(c, 0x003319E0, 0x003352ED);  // 003352E8 call 0x003319E0
    c.eax = R32(0x95F900u);  // 003352ED mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 003352F2 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 003352F5 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 003352F9 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 003352FC setnz cl
    Push(c, 0x82B0B0u);  // 003352FF push 0x82B0B0
    c.esi = R32(c.edx + c.ecx * 4);  // 00335304 mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00335307 mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 0033530A mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 0033530D mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00335310 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x00335315);  // 00335312 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00335315 mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x31B250u);  // 00335318 mov dword ptr [esi+eax*4+0x38], 0x31B250
    c.ecx = R32(c.esi + 0x34u);  // 00335320 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00335323 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00335326 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00335329 mov eax, [ecx]
    Push(c, 0x0u);  // 0033532B push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00335330);  // 0033532D call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00335330 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00335333 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00335338 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 0033533B xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 0033533F mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00335342 setnz cl
    SetLow8(c.eax, 0x1u);  // 00335345 mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00335347 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x0033534F);  // 0033534A call 0x0031F4B0
    c.edi = Pop(c);  // 0033534F pop edi
    c.esi = Pop(c);  // 00335350 pop esi
    return Ret(c);  // 00335351 ret
}
}  // namespace decomp

DECOMP_FUNC(003352D0) { decomp::UI_ShowProfileDialog(ctx); }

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

// ProfileSave_OnProfilesRead (0033A490): the profiles read (the save object in the argument, ret 4): each of the four profiles (pointers from +0x11c0) copied (0xf3 words) to +0x28c and its version checked (Save_CheckVersion) into +0x11e7; +0x11e5 cleared; then the open menu told (ProfileMenu_OnProfilesRead when menu 0xf is up, else the autosave menu's AutosaveMenu_OnProfilesRead)
void ProfileSave_OnProfilesRead(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0033A490 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0033A491 mov eax, [esp+0x08]
    Push(c, c.ebx);  // 0033A495 push ebx
    Push(c, c.ebp);  // 0033A496 push ebp
    c.ebx = 0u;  // 0033A497 xor ebx, ebx
    c.ebp = c.eax + 0x28Cu;  // 0033A499 lea ebp, [eax+0x28C]
    c.eax = c.eax + 0x11C0u;  // 0033A49F add eax, 0x11C0
    Push(c, c.esi);  // 0033A4A4 push esi
    W32(c.esp + 0xCu, c.eax);  // 0033A4A5 mov [esp+0x0C], eax
    Push(c, c.edi);  // 0033A4A9 push edi
    c.ebx = c.ebx;  // 0033A4AA lea ebx, [ebx]
loc_0033A4B0:
    c.eax = R32(c.esp + 0x10u);  // 0033A4B0 mov eax, [esp+0x10]
    c.esi = R32(c.eax);  // 0033A4B4 mov esi, [eax]
    c.ecx = 0xF3u;  // 0033A4B6 mov ecx, 0xF3
    c.edi = c.ebp;  // 0033A4BB mov edi, ebp
    x86_rep_movs(c, kernel::g_base, 4);  // 0033A4BD rep movsd
    c.edi = c.ebp;  // 0033A4BF mov edi, ebp
    CallAt(c, 0x0030C240, 0x0033A4C6);  // 0033A4C1 call 0x0030C240
    c.ecx = R32(c.esp + 0x18u);  // 0033A4C6 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x10u);  // 0033A4CA mov edx, [esp+0x10]
    W8(c.ecx + c.ebx * 1 + 0x11E7u, uint8_t((c.eax & 0xFF)));  // 0033A4CE mov byte ptr [ecx+ebx*1+0x11E7], al
    c.ebx = c.ebx + 1u;  // 0033A4D5 inc ebx
    c.edx = c.edx + 0x4u;  // 0033A4D6 add edx, 0x04
    c.ebp = c.ebp + 0x3CCu;  // 0033A4D9 add ebp, 0x3CC
    ua = c.ebx; ub = 0x4u;
    W32(c.esp + 0x10u, c.edx);  // 0033A4E2 mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0033A4B0;  // 0033A4E6 jl 0x0033A4B0
    c.edx = c.ecx;  // 0033A4E8 mov edx, ecx
    W8(c.edx + 0x11E5u, uint8_t(0x0u));  // 0033A4EA mov byte ptr [edx+0x11E5], 0x00
    c.eax = R32(0x95F8F8u);  // 0033A4F1 mov eax, [0x0095F8F8]
    ua = c.eax;
    c.edi = Pop(c);  // 0033A4F8 pop edi
    c.esi = Pop(c);  // 0033A4F9 pop esi
    if (ua != 0) {  // 0033A4FA jz 0x0033A516
        if (R32(c.eax + 0xCu) != 0xFu) goto loc_0033A527;  // 0033A500 jnz 0x0033A527
        c.eax = R32(c.eax + 0x4u);  // 0033A502 mov eax, [eax+0x04]
        c.ecx = R32(c.eax + 0x3Cu);  // 0033A505 mov ecx, [eax+0x3C]
        c.ebp = Pop(c);  // 0033A508 pop ebp
        c.ebx = Pop(c);  // 0033A509 pop ebx
        c.esp = c.esp + 0x4u;  // 0033A50A add esp, 0x04
        W32(c.esp + 0x4u, c.ecx);  // 0033A50D mov [esp+0x04], ecx
        return Jump(c, 0x0033A2A0);  // 0033A511 jmp 0x0033A2A0
    }
    c.edx = R32(0x95F8FCu);  // 0033A516 mov edx, [0x0095F8FC]
    c.eax = R32(c.edx + 0x4u);  // 0033A51C mov eax, [edx+0x04]
    c.ebx = R32(c.eax + 0x1Cu);  // 0033A51F mov ebx, [eax+0x1C]
    CallAt(c, 0x003381C0, 0x0033A527);  // 0033A522 call 0x003381C0
loc_0033A527:
    c.ebp = Pop(c);  // 0033A527 pop ebp
    c.ebx = Pop(c);  // 0033A528 pop ebx
    c.ecx = Pop(c);  // 0033A529 pop ecx
    return Ret(c, 0x4);  // 0033A52A ret 0x04
}
}  // namespace decomp

DECOMP_FUNC(0033A490) { decomp::ProfileSave_OnProfilesRead(ctx); }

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
}  // namespace

// ProfileSave_OnSaveOpComplete (0033A530): a save operation (the argument: 1 read, 2 save, 3 delete, 4 format; ret 4) finished for the save object ecx: on failure (Save_GetLastResult, except -13 on a save) the open profile or autosave menu told of it; on success the matching menu's read, save, delete or format success handled
void ProfileSave_OnSaveOpComplete(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0033A530 push esi
    c.esi = c.ecx;  // 0033A531 mov esi, ecx
    W8(0x8D50DDu, uint8_t(0x1u));  // 0033A533 mov byte ptr [0x008D50DD], 0x01
    CallAt(c, 0x000D0C40, 0x0033A53F);  // 0033A53A call 0x000D0C40
    ua = c.eax;
    c.ecx = R32(c.esp + 0x8u);  // 0033A541 mov ecx, [esp+0x08]
    if (ua == 0) goto loc_0033A595;  // 0033A545 jz 0x0033A595
    if (c.eax == 0xFFFFFFF3u) {  // 0033A54A jnz 0x0033A551
        if (c.ecx == 0x2u) goto loc_0033A595;  // 0033A54F jz 0x0033A595
    }
    if (c.ecx == 0x1u) {  // 0033A554 jnz 0x0033A55D
        W8(c.esi + 0x11E5u, uint8_t(0x0u));  // 0033A556 mov byte ptr [esi+0x11E5], 0x00
    }
    c.edx = R32(0x95F8F8u);  // 0033A55D mov edx, [0x0095F8F8]
    if (c.edx != 0) {  // 0033A565 jz 0x0033A580
        if (R32(c.edx + 0xCu) != 0xFu) goto loc_0033A622;  // 0033A56B jnz 0x0033A622
        c.edx = R32(c.edx + 0x4u);  // 0033A571 mov edx, [edx+0x04]
        c.esi = R32(c.edx + 0x3Cu);  // 0033A574 mov esi, [edx+0x3C]
        CallAt(c, 0x0033A130, 0x0033A57C);  // 0033A577 call 0x0033A130
        c.esi = Pop(c);  // 0033A57C pop esi
        return Ret(c, 0x4);  // 0033A57D ret 0x04
    }
    c.edx = R32(0x95F8FCu);  // 0033A580 mov edx, [0x0095F8FC]
    c.edx = R32(c.edx + 0x4u);  // 0033A586 mov edx, [edx+0x04]
    c.esi = R32(c.edx + 0x1Cu);  // 0033A589 mov esi, [edx+0x1C]
    CallAt(c, 0x00333860, 0x0033A591);  // 0033A58C call 0x00333860
    c.esi = Pop(c);  // 0033A591 pop esi
    return Ret(c, 0x4);  // 0033A592 ret 0x04
loc_0033A595:
    c.eax = c.ecx - 0x1u;  // 0033A595 lea eax, [ecx-0x01]
    if (c.eax > 0x3u) goto loc_0033A622;  // 0033A59B jnbe 0x0033A622
    switch (R32(c.eax * 4 + 0x33A628u)) {  // 0033A5A1 jmp [eax*4+0x33A628]
    case 0x33A5A8u: goto loc_0033A5A8;
    case 0x33A5B2u: goto loc_0033A5B2;
    case 0x33A5CEu: goto loc_0033A5CE;
    case 0x33A605u: goto loc_0033A605;
    default: return Jump(c, R32(c.eax * 4 + 0x33A628u));
    }
loc_0033A5A8:
    Push(c, c.esi);  // 0033A5A8 push esi
    CallAt(c, 0x0033A490, 0x0033A5AE);  // 0033A5A9 call 0x0033A490
    c.esi = Pop(c);  // 0033A5AE pop esi
    return Ret(c, 0x4);  // 0033A5AF ret 0x04
loc_0033A5B2:
    c.eax = R32(0x95F8F8u);  // 0033A5B2 mov eax, [0x0095F8F8]
    if (c.eax == 0) goto loc_0033A5E0;  // 0033A5B9 jz 0x0033A5E0
    if (R32(c.eax + 0xCu) != 0xFu) goto loc_0033A622;  // 0033A5BF jnz 0x0033A622
    c.eax = R32(c.eax + 0x4u);  // 0033A5C1 mov eax, [eax+0x04]
    c.eax = R32(c.eax + 0x3Cu);  // 0033A5C4 mov eax, [eax+0x3C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x34u)));  // 0033A5C7 mov cl, byte ptr [eax+0x34]
    if ((c.ecx & 0xFF) == 0) goto loc_0033A5D7;  // 0033A5CC jz 0x0033A5D7
loc_0033A5CE:
    CallAt(c, 0x00339FA0, 0x0033A5D3);  // 0033A5CE call 0x00339FA0
    c.esi = Pop(c);  // 0033A5D3 pop esi
    return Ret(c, 0x4);  // 0033A5D4 ret 0x04
loc_0033A5D7:
    CallAt(c, 0x00334FE0, 0x0033A5DC);  // 0033A5D7 call 0x00334FE0
    c.esi = Pop(c);  // 0033A5DC pop esi
    return Ret(c, 0x4);  // 0033A5DD ret 0x04
loc_0033A5E0:
    c.ecx = R32(0x95F8FCu);  // 0033A5E0 mov ecx, [0x0095F8FC]
    c.edx = R32(c.ecx + 0x4u);  // 0033A5E6 mov edx, [ecx+0x04]
    c.eax = R32(c.edx + 0x1Cu);  // 0033A5E9 mov eax, [edx+0x1C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x39u)));  // 0033A5EC mov cl, byte ptr [eax+0x39]
    if ((c.ecx & 0xFF) != 0) {  // 0033A5F1 jz 0x0033A5FC
        CallAt(c, 0x00339C70, 0x0033A5F8);  // 0033A5F3 call 0x00339C70
        c.esi = Pop(c);  // 0033A5F8 pop esi
        return Ret(c, 0x4);  // 0033A5F9 ret 0x04
    }
    CallAt(c, 0x003339F0, 0x0033A601);  // 0033A5FC call 0x003339F0
    c.esi = Pop(c);  // 0033A601 pop esi
    return Ret(c, 0x4);  // 0033A602 ret 0x04
loc_0033A605:
    c.eax = R32(0x95F8F8u);  // 0033A605 mov eax, [0x0095F8F8]
    if (c.eax != 0) {  // 0033A60C jz 0x0033A61D
        if (R32(c.eax + 0xCu) != 0xFu) goto loc_0033A622;  // 0033A612 jnz 0x0033A622
        CallAt(c, 0x003388F0, 0x0033A619);  // 0033A614 call 0x003388F0
        c.esi = Pop(c);  // 0033A619 pop esi
        return Ret(c, 0x4);  // 0033A61A ret 0x04
    }
    CallAt(c, 0x00338100, 0x0033A622);  // 0033A61D call 0x00338100
loc_0033A622:
    c.esi = Pop(c);  // 0033A622 pop esi
    return Ret(c, 0x4);  // 0033A623 ret 0x04
}
}  // namespace decomp

DECOMP_FUNC(0033A530) { decomp::ProfileSave_OnSaveOpComplete(ctx); }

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
inline double& ST_a3r9(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF_a3r9(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3r9(c, 0));
    x87_pop(c);
}
}  // namespace

// ProfileMenu_ShowSaveErrorDialog (00334CA0): shows the save error dialog
void ProfileMenu_ShowSaveErrorDialog(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00334CA0 push esi
    c.esi = c.eax;  // 00334CA1 mov esi, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x35u)));  // 00334CA3 mov al, byte ptr [esi+0x35]
    if ((c.eax & 0xFF) != 0) goto loc_00334E43;  // 00334CA8 jnz 0x00334E43
    c.eax = R32(c.esi + 0x48u);  // 00334CAE mov eax, [esi+0x48]
    ua = c.eax; ub = 0x1u;
    Push(c, c.edi);  // 00334CB4 push edi
    if (ua == ub) {  // 00334CB5 jnz 0x00334D53
        c.esi = R32(c.esi + 0x4Cu);  // 00334CBB mov esi, [esi+0x4C]
        ua = c.esi; ub = c.eax;
        Push(c, c.eax);  // 00334CC0 push eax
        Push(c, 0x82DFEBu);  // 00334CC1 push 0x82DFEB
        Push(c, 0x0u);  // 00334CC6 push 0x00
        Push(c, 0x0u);  // 00334CC8 push 0x00
        if (ua == ub) {  // 00334CCA jnz 0x00334D0F
            c.eax = R32(0x95F900u);  // 00334CCC mov eax, [0x0095F900]
            Push(c, c.eax);  // 00334CD1 push eax
            c.eax = 0x82B0C0u;  // 00334CD2 mov eax, 0x82B0C0
            CallAt(c, 0x003319E0, 0x00334CDC);  // 00334CD7 call 0x003319E0
            c.eax = R32(0x95F900u);  // 00334CDC mov eax, [0x0095F900]
            Push(c, 0x325870u);  // 00334CE1 push 0x325870
            Push(c, 0x82B0B0u);  // 00334CE6 push 0x82B0B0
            CallAt(c, 0x00012320, 0x00334CF0);  // 00334CEB call 0x00012320
            c.eax = R32(0x95F900u);  // 00334CF0 mov eax, [0x0095F900]
            c.edx = R32(c.eax + 0xCu);  // 00334CF5 mov edx, [eax+0x0C]
            c.ecx = 0u;  // 00334CF8 xor ecx, ecx
            ua = c.edx;
            c.edx = R32(c.eax + 0x4u);  // 00334CFC mov edx, [eax+0x04]
            SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00334CFF setnz cl
            SetLow8(c.eax, 0x1u);  // 00334D02 mov al, 0x01
            c.edi = R32(c.edx + c.ecx * 4);  // 00334D04 mov edi, [edx+ecx*4]
            CallAt(c, 0x0031F4B0, 0x00334D0C);  // 00334D07 call 0x0031F4B0
            c.edi = Pop(c);  // 00334D0C pop edi
            c.esi = Pop(c);  // 00334D0D pop esi
            return Ret(c);  // 00334D0E ret
        }
        if (c.esi == 0x2u) {  // 00334D12 jnz 0x00334D33
            c.eax = R32(0x95F900u);  // 00334D14 mov eax, [0x0095F900]
            Push(c, c.eax);  // 00334D19 push eax
            c.eax = 0x82B0C0u;  // 00334D1A mov eax, 0x82B0C0
            CallAt(c, 0x003319E0, 0x00334D24);  // 00334D1F call 0x003319E0
            Push(c, 0x30D2F0u);  // 00334D24 push 0x30D2F0
            Push(c, 0x82AEC0u);  // 00334D29 push 0x82AEC0
            goto loc_00334E2C;  // 00334D2E jmp 0x00334E2C
        }
        c.ecx = R32(0x95F900u);  // 00334D33 mov ecx, [0x0095F900]
        Push(c, c.ecx);  // 00334D39 push ecx
        c.eax = 0x82B0C0u;  // 00334D3A mov eax, 0x82B0C0
        CallAt(c, 0x003319E0, 0x00334D44);  // 00334D3F call 0x003319E0
        Push(c, 0x31B250u);  // 00334D44 push 0x31B250
        Push(c, 0x82B0F4u);  // 00334D49 push 0x82B0F4
        goto loc_00334E2C;  // 00334D4E jmp 0x00334E2C
    }
    if (c.eax == 0x2u) {  // 00334D56 jnz 0x00334DA8
        ua = R32(c.esi + 0x4Cu); ub = 0x2u;
        Push(c, 0x1u);  // 00334D5C push 0x01
        Push(c, 0x82DFEBu);  // 00334D5E push 0x82DFEB
        Push(c, 0x0u);  // 00334D63 push 0x00
        Push(c, 0x0u);  // 00334D65 push 0x00
        if (ua == ub) {  // 00334D67 jnz 0x00334D89
            c.edx = R32(0x95F900u);  // 00334D69 mov edx, [0x0095F900]
            Push(c, c.edx);  // 00334D6F push edx
            c.eax = 0x82B0C0u;  // 00334D70 mov eax, 0x82B0C0
            CallAt(c, 0x003319E0, 0x00334D7A);  // 00334D75 call 0x003319E0
            Push(c, 0x30D2F0u);  // 00334D7A push 0x30D2F0
            Push(c, 0x82AEC0u);  // 00334D7F push 0x82AEC0
            goto loc_00334E2C;  // 00334D84 jmp 0x00334E2C
        }
        c.eax = R32(0x95F900u);  // 00334D89 mov eax, [0x0095F900]
        Push(c, c.eax);  // 00334D8E push eax
        c.eax = 0x82B0C0u;  // 00334D8F mov eax, 0x82B0C0
        CallAt(c, 0x003319E0, 0x00334D99);  // 00334D94 call 0x003319E0
        Push(c, 0x31B250u);  // 00334D99 push 0x31B250
        Push(c, 0x82B0F4u);  // 00334D9E push 0x82B0F4
        goto loc_00334E2C;  // 00334DA3 jmp 0x00334E2C
    }
    c.eax = R32(c.esi + 0x4Cu);  // 00334DA8 mov eax, [esi+0x4C]
    if (c.eax != 0) {  // 00334DAD jz 0x00334DB4
        if (c.eax != 0x2u) goto loc_00334E00;  // 00334DB2 jnz 0x00334E00
    }
    c.ecx = R32(0x95F900u);  // 00334DB4 mov ecx, [0x0095F900]
    Push(c, 0x1u);  // 00334DBA push 0x01
    Push(c, 0x82DFEBu);  // 00334DBC push 0x82DFEB
    Push(c, 0x0u);  // 00334DC1 push 0x00
    Push(c, 0x0u);  // 00334DC3 push 0x00
    Push(c, c.ecx);  // 00334DC5 push ecx
    c.eax = 0x82B0C0u;  // 00334DC6 mov eax, 0x82B0C0
    CallAt(c, 0x003319E0, 0x00334DD0);  // 00334DCB call 0x003319E0
    c.eax = R32(0x95F900u);  // 00334DD0 mov eax, [0x0095F900]
    Push(c, 0x30D2F0u);  // 00334DD5 push 0x30D2F0
    Push(c, 0x82AEC0u);  // 00334DDA push 0x82AEC0
    CallAt(c, 0x00012320, 0x00334DE4);  // 00334DDF call 0x00012320
    c.eax = R32(0x95F900u);  // 00334DE4 mov eax, [0x0095F900]
    c.ecx = R32(c.eax + 0xCu);  // 00334DE9 mov ecx, [eax+0x0C]
    c.edx = 0u;  // 00334DEC xor edx, edx
    ua = c.ecx;
    c.ecx = R32(c.eax + 0x4u);  // 00334DF0 mov ecx, [eax+0x04]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 00334DF3 setnz dl
    SetLow8(c.eax, 0x1u);  // 00334DF6 mov al, 0x01
    c.edi = R32(c.ecx + c.edx * 4);  // 00334DF8 mov edi, [ecx+edx*4]
    CallAt(c, 0x0031F4B0, 0x00334E00);  // 00334DFB call 0x0031F4B0
loc_00334E00:
    if (R32(c.esi + 0x4Cu) != 0x1u) goto loc_00334E42;  // 00334E04 jnz 0x00334E42
    c.edx = R32(0x95F900u);  // 00334E06 mov edx, [0x0095F900]
    Push(c, 0x1u);  // 00334E0C push 0x01
    Push(c, 0x82DFEBu);  // 00334E0E push 0x82DFEB
    Push(c, 0x0u);  // 00334E13 push 0x00
    Push(c, 0x0u);  // 00334E15 push 0x00
    Push(c, c.edx);  // 00334E17 push edx
    c.eax = 0x82B0C0u;  // 00334E18 mov eax, 0x82B0C0
    CallAt(c, 0x003319E0, 0x00334E22);  // 00334E1D call 0x003319E0
    Push(c, 0x325870u);  // 00334E22 push 0x325870
    Push(c, 0x82B0B0u);  // 00334E27 push 0x82B0B0
loc_00334E2C:
    c.eax = R32(0x95F900u);  // 00334E2C mov eax, [0x0095F900]
    CallAt(c, 0x00012320, 0x00334E36);  // 00334E31 call 0x00012320
    c.eax = R32(0x95F900u);  // 00334E36 mov eax, [0x0095F900]
    Push(c, 0x1u);  // 00334E3B push 0x01
    CallAt(c, 0x00012390, 0x00334E42);  // 00334E3D call 0x00012390
loc_00334E42:
    c.edi = Pop(c);  // 00334E42 pop edi
loc_00334E43:
    c.esi = Pop(c);  // 00334E43 pop esi
    return Ret(c);  // 00334E44 ret
}

// ProfileMenu_OnProfilesRead (0033A2A0): handles the end of the profiles read
void ProfileMenu_OnProfilesRead(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0033A2A0 push ecx
    Push(c, c.edi);  // 0033A2A1 push edi
    c.edi = R32(c.esp + 0xCu);  // 0033A2A2 mov edi, [esp+0x0C]
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x97u)));  // 0033A2A6 mov al, byte ptr [edi+0x97]
    if ((c.eax & 0xFF) == 0) {  // 0033A2AE jnz 0x0033A2D3
        W8(c.edi + 0x97u, uint8_t(0x1u));  // 0033A2B0 mov byte ptr [edi+0x97], 0x01
        LoadSS(c, 0, R32(0x8DDAA8u));  // 0033A2B7 movss xmm0, dword ptr [0x008DDAA8]
        W32(c.edi + 0x98u, c.xmm[0].u[0]);  // 0033A2BF movss [edi+0x98], xmm0
        W8(0x8D50DDu, uint8_t(0x0u));  // 0033A2C7 mov byte ptr [0x008D50DD], 0x00
        c.edi = Pop(c);  // 0033A2CE pop edi
        c.ecx = Pop(c);  // 0033A2CF pop ecx
        return Ret(c, 0x4);  // 0033A2D0 ret 0x04
    }
    ua = R32(c.edi + 0x4Cu); ub = 0x3u;
    W8(c.edi + 0x97u, uint8_t(0x0u));  // 0033A2D7 mov byte ptr [edi+0x97], 0x00
    W8(0x8D50DDu, uint8_t(0x1u));  // 0033A2DE mov byte ptr [0x008D50DD], 0x01
    if (ua == ub) goto loc_0033A479;  // 0033A2E5 jz 0x0033A479
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x60u)));  // 0033A2EB mov al, byte ptr [edi+0x60]
    if ((c.eax & 0xFF) != 0) goto loc_0033A479;  // 0033A2F0 jnz 0x0033A479
    c.eax = R32(0x95F480u);  // 0033A2F6 mov eax, [0x0095F480]
    Push(c, c.ebx);  // 0033A2FB push ebx
    Push(c, c.ebp);  // 0033A2FC push ebp
    Push(c, c.esi);  // 0033A2FD push esi
    c.ebx = 0u;  // 0033A2FE xor ebx, ebx
    c.esi = 0u;  // 0033A300 xor esi, esi
    W32(c.esp + 0x10u, c.esi);  // 0033A302 mov [esp+0x10], esi
    c.ebp = c.edi + 0x6Cu;  // 0033A306 lea ebp, [edi+0x6C]
    c.esp = c.esp;  // 0033A309 lea esp, [esp]
loc_0033A310:
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1 + 0x11E7u)));  // 0033A310 mov cl, byte ptr [eax+ebx*1+0x11E7]
    if ((c.ecx & 0xFF) != 0) {  // 0033A319 jz 0x0033A335
        SetLow8(c.ecx, uint32_t(R8(c.esi + c.eax * 1 + 0x2A8u)));  // 0033A31B mov cl, byte ptr [esi+eax*1+0x2A8]
        ua = (c.ecx & 0xFF);
        c.esi = c.esi + c.eax * 1 + 0x2A8u;  // 0033A324 lea esi, [esi+eax*1+0x2A8]
        if (ua != 0) goto loc_0033A33B;  // 0033A32B jnz 0x0033A33B
        W8(c.eax + c.ebx * 1 + 0x11E7u, uint8_t(0x0u));  // 0033A32D mov byte ptr [eax+ebx*1+0x11E7], 0x00
    }
    W8(c.ebp, uint8_t(0x1u));  // 0033A335 mov byte ptr [ebp], 0x01
    goto loc_0033A397;  // 0033A339 jmp 0x0033A397
loc_0033A33B:
    c.eax = c.esi;  // 0033A33B mov eax, esi
    W32(c.ebp - 0x8u, c.esi);  // 0033A33D mov [ebp-0x08], esi
    CallAt(c, 0x0030D0B0, 0x0033A345);  // 0033A340 call 0x0030D0B0
    W32(c.ebp - 0x4u, c.eax);  // 0033A345 mov [ebp-0x04], eax
    W8(c.ebp, uint8_t(0x0u));  // 0033A348 mov byte ptr [ebp], 0x00
    LoadSS(c, 0, R32(0x8DDAA8u));  // 0033A34C movss xmm0, dword ptr [0x008DDAA8]
    W32(0x95FD14u, c.xmm[0].u[0]);  // 0033A354 movss [0x0095FD14], xmm0
    if (R32(c.edi + 0x48u) != 0x2u) goto loc_0033A392;  // 0033A360 jnz 0x0033A392
    if (c.ebx != R32(c.edi + 0x50u)) goto loc_0033A392;  // 0033A365 jnz 0x0033A392
    c.ecx = c.esi;  // 0033A367 mov ecx, esi
    c.eax = 0x8DCE30u;  // 0033A369 mov eax, 0x8DCE30
    CallAt(c, 0x00312130, 0x0033A373);  // 0033A36E call 0x00312130
    c.edi = c.eax;  // 0033A373 mov edi, eax
    W8(0x8DCF10u, uint8_t(0x1u));  // 0033A375 mov byte ptr [0x008DCF10], 0x01
    W32(0x8DCE40u, c.ebx);  // 0033A37C mov [0x008DCE40], ebx
    CallAt(c, 0x00332E20, 0x0033A387);  // 0033A382 call 0x00332E20
    c.esi = c.edi;  // 0033A387 mov esi, edi
    CallAt(c, 0x003304F0, 0x0033A38E);  // 0033A389 call 0x003304F0
    c.edi = R32(c.esp + 0x18u);  // 0033A38E mov edi, [esp+0x18]
loc_0033A392:
    c.eax = R32(0x95F480u);  // 0033A392 mov eax, [0x0095F480]
loc_0033A397:
    c.esi = R32(c.esp + 0x10u);  // 0033A397 mov esi, [esp+0x10]
    c.esi = c.esi + 0x3CCu;  // 0033A39B add esi, 0x3CC
    c.ebx = c.ebx + 1u;  // 0033A3A1 inc ebx
    c.ebp = c.ebp + 0xCu;  // 0033A3A2 add ebp, 0x0C
    ua = c.esi; ub = 0xF30u;
    W32(c.esp + 0x10u, c.esi);  // 0033A3AB mov [esp+0x10], esi
    if (int32_t(ua) < int32_t(ub)) goto loc_0033A310;  // 0033A3AF jl 0x0033A310
    if (R32(c.edi + 0x4Cu) != 0x2u) goto loc_0033A3E3;  // 0033A3B9 jnz 0x0033A3E3
    SetLow8(c.edx, 0x1u);  // 0033A3BB mov dl, 0x01
    c.eax = c.edi + 0x6Cu;  // 0033A3BD lea eax, [edi+0x6C]
    c.ecx = 0x4u;  // 0033A3C0 mov ecx, 0x04
loc_0033A3C5:
    if (uint32_t(R8(c.eax)) == 0x0u) {  // 0033A3C8 jnz 0x0033A3CC
        SetLow8(c.edx, 0u);  // 0033A3CA xor dl, dl
    }
    c.eax = c.eax + 0xCu;  // 0033A3CC add eax, 0x0C
    c.ecx = c.ecx - 1u;  // 0033A3CF dec ecx
    if (c.ecx != 0) goto loc_0033A3C5;  // 0033A3D0 jnz 0x0033A3C5
    if ((c.edx & 0xFF) == 0) goto loc_0033A3E3;  // 0033A3D4 jz 0x0033A3E3
    CallAt(c, 0x003352D0, 0x0033A3DB);  // 0033A3D6 call 0x003352D0
    c.esi = Pop(c);  // 0033A3DB pop esi
    c.ebp = Pop(c);  // 0033A3DC pop ebp
    c.ebx = Pop(c);  // 0033A3DD pop ebx
    c.edi = Pop(c);  // 0033A3DE pop edi
    c.ecx = Pop(c);  // 0033A3DF pop ecx
    return Ret(c, 0x4);  // 0033A3E0 ret 0x04
loc_0033A3E3:
    c.esi = c.edi;  // 0033A3E3 mov esi, edi
    CallAt(c, 0x00312690, 0x0033A3EA);  // 0033A3E5 call 0x00312690
    c.eax = R32(c.edi + 0x48u);  // 0033A3EA mov eax, [edi+0x48]
    if (c.eax == 0) goto loc_0033A455;  // 0033A3EF jz 0x0033A455
    c.eax = R32(c.edi + 0x4Cu);  // 0033A3F1 mov eax, [edi+0x4C]
    if (c.eax != 0x1u) {  // 0033A3F7 jz 0x0033A3FE
        if (c.eax != 0x2u) goto loc_0033A455;  // 0033A3FC jnz 0x0033A455
    }
    Push(c, 0x1u);  // 0033A3FE push 0x01
    Push(c, 0x82DFEBu);  // 0033A400 push 0x82DFEB
    Push(c, 0x0u);  // 0033A405 push 0x00
    W8(c.edi + 0x38u, uint8_t(0x1u));  // 0033A407 mov byte ptr [edi+0x38], 0x01
    c.eax = R32(0x95F900u);  // 0033A40B mov eax, [0x0095F900]
    Push(c, 0x0u);  // 0033A410 push 0x00
    Push(c, c.eax);  // 0033A412 push eax
    c.eax = 0x82B008u;  // 0033A413 mov eax, 0x82B008
    CallAt(c, 0x003319E0, 0x0033A41D);  // 0033A418 call 0x003319E0
    c.eax = R32(0x95F900u);  // 0033A41D mov eax, [0x0095F900]
    Push(c, 0x30D1E0u);  // 0033A422 push 0x30D1E0
    Push(c, 0x82B0B0u);  // 0033A427 push 0x82B0B0
    CallAt(c, 0x00012320, 0x0033A431);  // 0033A42C call 0x00012320
    c.eax = R32(0x95F900u);  // 0033A431 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 0033A436 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 0033A439 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 0033A43D mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0033A440 setnz cl
    SetLow8(c.eax, 0x1u);  // 0033A443 mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 0033A445 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x0033A44D);  // 0033A448 call 0x0031F4B0
    c.esi = Pop(c);  // 0033A44D pop esi
    c.ebp = Pop(c);  // 0033A44E pop ebp
    c.ebx = Pop(c);  // 0033A44F pop ebx
    c.edi = Pop(c);  // 0033A450 pop edi
    c.ecx = Pop(c);  // 0033A451 pop ecx
    return Ret(c, 0x4);  // 0033A452 ret 0x04
loc_0033A455:
    c.eax = R32(0x95F900u);  // 0033A455 mov eax, [0x0095F900]
    CallAt(c, 0x0031F6E0, 0x0033A45F);  // 0033A45A call 0x0031F6E0
    c.eax = R32(0x95F8F8u);  // 0033A45F mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0033A464 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x3Cu);  // 0033A467 mov edx, [ecx+0x3C]
    c.esi = Pop(c);  // 0033A46A pop esi
    c.ebp = Pop(c);  // 0033A46B pop ebp
    c.ebx = Pop(c);  // 0033A46C pop ebx
    W32(c.edx + 0x48u, 0x1u);  // 0033A46D mov dword ptr [edx+0x48], 0x01
    c.edi = Pop(c);  // 0033A474 pop edi
    c.ecx = Pop(c);  // 0033A475 pop ecx
    return Ret(c, 0x4);  // 0033A476 ret 0x04
loc_0033A479:
    c.eax = R32(c.edi + 0x50u);  // 0033A479 mov eax, [edi+0x50]
    Push(c, c.edi);  // 0033A47C push edi
    W8(c.edi + 0x60u, uint8_t(0x0u));  // 0033A47D mov byte ptr [edi+0x60], 0x00
    CallAt(c, 0x00338710, 0x0033A486);  // 0033A481 call 0x00338710
    c.edi = Pop(c);  // 0033A486 pop edi
    c.ecx = Pop(c);  // 0033A487 pop ecx
    return Ret(c, 0x4);  // 0033A488 ret 0x04
}

// UI_ShowDamagedDiscScreen (0033AA20): shows the damaged disc screen
void UI_ShowDamagedDiscScreen(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x74u;  // 0033AA20 sub esp, 0x74
    Push(c, c.edi);  // 0033AA23 push edi
    c.edi = R32(0x95F5D8u);  // 0033AA24 mov edi, [0x0095F5D8]
    if (c.edi == 0) goto loc_0033ABFD;  // 0033AA2C jz 0x0033ABFD
    c.eax = R32(0x95F8E0u);  // 0033AA32 mov eax, [0x0095F8E0]
    if (c.eax == 0) goto loc_0033ABFD;  // 0033AA39 jz 0x0033ABFD
    c.esi = 0x82D04Cu;  // 0033AA3F mov esi, 0x82D04C
    c.eax = c.esi;  // 0033AA44 mov eax, esi
    CallAt(c, 0x00024440, 0x0033AA4B);  // 0033AA46 call 0x00024440
    Push(c, c.eax);  // 0033AA4B push eax
    c.eax = c.edi;  // 0033AA4C mov eax, edi
    CallAt(c, 0x002984F0, 0x0033AA53);  // 0033AA4E call 0x002984F0
    if (c.eax == 0) goto loc_0033AA63;  // 0033AA55 jz 0x0033AA63
    c.esi = R32(c.eax + 0x8u);  // 0033AA57 mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_0033AA63;  // 0033AA5C jnz 0x0033AA63
    c.esi = 0x8379B4u;  // 0033AA5E mov esi, 0x8379B4
loc_0033AA63:
    c.edi = 0x82D02Cu;  // 0033AA63 mov edi, 0x82D02C
    Push(c, c.ebx);  // 0033AA68 push ebx
    c.ebx = R32(0x95F5D8u);  // 0033AA69 mov ebx, [0x0095F5D8]
    c.eax = c.edi;  // 0033AA6F mov eax, edi
    CallAt(c, 0x00024440, 0x0033AA76);  // 0033AA71 call 0x00024440
    Push(c, c.eax);  // 0033AA76 push eax
    c.eax = c.ebx;  // 0033AA77 mov eax, ebx
    CallAt(c, 0x002984F0, 0x0033AA7E);  // 0033AA79 call 0x002984F0
    if (c.eax == 0) goto loc_0033AA8E;  // 0033AA80 jz 0x0033AA8E
    c.edi = R32(c.eax + 0x8u);  // 0033AA82 mov edi, [eax+0x08]
    if (c.edi != 0) goto loc_0033AA8E;  // 0033AA87 jnz 0x0033AA8E
    c.edi = 0x8379B4u;  // 0033AA89 mov edi, 0x8379B4
loc_0033AA8E:
    c.eax = R32(0x95F8E0u);  // 0033AA8E mov eax, [0x0095F8E0]
    Push(c, c.esi);  // 0033AA93 push esi
    c.ecx = c.esp + 0x18u;  // 0033AA94 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0033AA98 push ecx
    c.edx = c.esp + 0x10u;  // 0033AA99 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0033AA9D push edx
    Push(c, c.eax);  // 0033AA9E push eax
    CallAt(c, 0x000662C0, 0x0033AAA4);  // 0033AA9F call 0x000662C0
    c.ebx = R32(c.esp + 0x18u);  // 0033AAA4 mov ebx, [esp+0x18]
    c.eax = 0x280u;  // 0033AAA8 mov eax, 0x280
    c.eax = c.eax - c.ebx;  // 0033AAAD sub eax, ebx
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.eax);  // 0033AAB1 mov [esp+0x1C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0033AAB5 fild [esp+0x1C]
    if (int32_t(ua) < 0) {  // 0033AAB9 jnl 0x0033AAC1
        { uint32_t ea = (uint32_t)(0x83ECC0u); double s = kernel::G<double>(ea); double d = ST_a3r9(c, 0); ST_a3r9(c, 0) = x87_prec(c, (d + s)); }  // 0033AABB fadd [0x0083ECC0]
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); kernel::G<double>(ea) = ST_a3r9(c, 0); x87_pop(c); }  // 0033AAC1 fstp [esp+0x1C]
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, kernel::G<double>(ea)); }  // 0033AAC5 fld [esp+0x1C]
    { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST_a3r9(c, 0); ST_a3r9(c, 0) = x87_prec(c, (d * s)); }  // 0033AAC9 fmul [0x0083ECB0]
    CallAt(c, 0x001F0BF4, 0x0033AAD4);  // 0033AACF call 0x001F0BF4
    c.ecx = c.esp + 0x28u;  // 0033AAD4 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0033AAD8 push ecx
    W32(c.esp + 0x1Cu, c.eax);  // 0033AAD9 mov [esp+0x1C], eax
    CallAt(c, 0x0005DDB0, 0x0033AAE2);  // 0033AADD call 0x0005DDB0
    Push(c, 0x43F00000u);  // 0033AAE2 push 0x43F00000
    Push(c, 0x44200000u);  // 0033AAE7 push 0x44200000
    Push(c, 0x0u);  // 0033AAEC push 0x00
    c.edx = c.esp + 0x38u;  // 0033AAEE lea edx, [esp+0x38]
    Push(c, 0x0u);  // 0033AAF2 push 0x00
    Push(c, c.edx);  // 0033AAF4 push edx
    CallAt(c, 0x0005DED0, 0x0033AAFA);  // 0033AAF5 call 0x0005DED0
    c.eax = c.esp + 0x40u;  // 0033AAFA lea eax, [esp+0x40]
    Push(c, 0x0u);  // 0033AAFE push 0x00
    Push(c, c.eax);  // 0033AB00 push eax
    CallAt(c, 0x0005DEB0, 0x0033AB06);  // 0033AB01 call 0x0005DEB0
    c.ecx = c.esp + 0x48u;  // 0033AB06 lea ecx, [esp+0x48]
    Push(c, 0x43960000u);  // 0033AB0A push 0x43960000
    Push(c, c.ecx);  // 0033AB0F push ecx
    CallAt(c, 0x0005DF20, 0x0033AB15);  // 0033AB10 call 0x0005DF20
    c.esp = c.esp + 0x38u;  // 0033AB15 add esp, 0x38
    c.ebx = 0x2u;  // 0033AB18 mov ebx, 0x02
    c.ecx = c.ecx;  // 0033AB1D lea ecx, [ecx]
loc_0033AB20:
    CallAt(c, 0x00064690, 0x0033AB25);  // 0033AB20 call 0x00064690
    Push(c, 0x0u);  // 0033AB25 push 0x00
    CallAt(c, 0x00062FC0, 0x0033AB2C);  // 0033AB27 call 0x00062FC0
    Push(c, 0xF3u);  // 0033AB2C push 0xF3
    CallAt(c, 0x0005E430, 0x0033AB36);  // 0033AB31 call 0x0005E430
    Push(c, 0x0u);  // 0033AB36 push 0x00
    CallAt(c, 0x0005E490, 0x0033AB3D);  // 0033AB38 call 0x0005E490
    c.edx = c.esp + 0x24u;  // 0033AB3D lea edx, [esp+0x24]
    Push(c, c.edx);  // 0033AB41 push edx
    CallAt(c, 0x0005E270, 0x0033AB47);  // 0033AB42 call 0x0005E270
    c.esp = c.esp + 0x10u;  // 0033AB47 add esp, 0x10
    CallAt(c, 0x0005E730, 0x0033AB4F);  // 0033AB4A call 0x0005E730
    CallAt(c, 0x00064EC0, 0x0033AB54);  // 0033AB4F call 0x00064EC0
    c.ebx = c.ebx - 1u;  // 0033AB54 dec ebx
    if (c.ebx != 0) goto loc_0033AB20;  // 0033AB55 jnz 0x0033AB20
    CallAt(c, 0x00064660, 0x0033AB5C);  // 0033AB57 call 0x00064660
    c.ebx = Pop(c);  // 0033AB5C pop ebx
    c.ecx = c.ecx;  // 0033AB5D lea ecx, [ecx]
loc_0033AB60:
    CallAt(c, 0x00064690, 0x0033AB65);  // 0033AB60 call 0x00064690
    Push(c, 0x3u);  // 0033AB65 push 0x03
    CallAt(c, 0x0005E430, 0x0033AB6C);  // 0033AB67 call 0x0005E430
    c.eax = c.esp + 0x18u;  // 0033AB6C lea eax, [esp+0x18]
    Push(c, c.eax);  // 0033AB70 push eax
    CallAt(c, 0x0005E270, 0x0033AB76);  // 0033AB71 call 0x0005E270
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0033AB76 fild [esp+0x0C]
    c.ecx = R32(c.esp + 0xCu);  // 0033AB7A mov ecx, [esp+0x0C]
    ua = c.ecx;
    c.eax = R32(0x95F8D4u);  // 0033AB80 mov eax, [0x0095F8D4]
    Push(c, c.esi);  // 0033AB85 push esi
    Push(c, 0x3F000000u);  // 0033AB86 push 0x3F000000
    Push(c, 0x3F000000u);  // 0033AB8B push 0x3F000000
    Push(c, 0xE0FFFFFFu);  // 0033AB90 push 0xE0FFFFFF
    Push(c, 0x0u);  // 0033AB95 push 0x00
    Push(c, 0x43480000u);  // 0033AB97 push 0x43480000
    if (int32_t(ua) < 0) {  // 0033AB9C jnl 0x0033ABA4
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3r9(c, 0); ST_a3r9(c, 0) = x87_prec(c, (d + s)); }  // 0033AB9E fadd [0x0083EB2C]
    }
    FstpF_a3r9(c, c.esp + 0x28u);  // 0033ABA4 fstp [esp+0x28]
    c.edx = R32(c.esp + 0x28u);  // 0033ABA8 mov edx, [esp+0x28]
    Push(c, c.edx);  // 0033ABAC push edx
    Push(c, c.eax);  // 0033ABAD push eax
    CallAt(c, 0x00066490, 0x0033ABB3);  // 0033ABAE call 0x00066490
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0033ABB3 fild [esp+0x2C]
    c.ecx = R32(c.esp + 0x2Cu);  // 0033ABB7 mov ecx, [esp+0x2C]
    ua = c.ecx;
    c.eax = R32(0x95F8D4u);  // 0033ABBD mov eax, [0x0095F8D4]
    Push(c, c.edi);  // 0033ABC2 push edi
    Push(c, 0x3F000000u);  // 0033ABC3 push 0x3F000000
    Push(c, 0x3F000000u);  // 0033ABC8 push 0x3F000000
    Push(c, 0xE0FFFFFFu);  // 0033ABCD push 0xE0FFFFFF
    Push(c, 0x0u);  // 0033ABD2 push 0x00
    Push(c, 0x43660000u);  // 0033ABD4 push 0x43660000
    if (int32_t(ua) < 0) {  // 0033ABD9 jnl 0x0033ABE1
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3r9(c, 0); ST_a3r9(c, 0) = x87_prec(c, (d + s)); }  // 0033ABDB fadd [0x0083EB2C]
    }
    FstpF_a3r9(c, c.esp + 0x48u);  // 0033ABE1 fstp [esp+0x48]
    c.edx = R32(c.esp + 0x48u);  // 0033ABE5 mov edx, [esp+0x48]
    Push(c, c.edx);  // 0033ABE9 push edx
    Push(c, c.eax);  // 0033ABEA push eax
    CallAt(c, 0x00066490, 0x0033ABF0);  // 0033ABEB call 0x00066490
    c.esp = c.esp + 0x48u;  // 0033ABF0 add esp, 0x48
    CallAt(c, 0x00064EC0, 0x0033ABF8);  // 0033ABF3 call 0x00064EC0
    goto loc_0033AB60;  // 0033ABF8 jmp 0x0033AB60
loc_0033ABFD:
    CallAt(c, 0x0033A750, 0x0033AC02);  // 0033ABFD call 0x0033A750
    c.edi = Pop(c);  // 0033AC02 pop edi
    x86_trap(c, 0x33AC03, "int3");  // 0033AC03 int3
}
}  // namespace decomp

DECOMP_FUNC(00334CA0) { decomp::ProfileMenu_ShowSaveErrorDialog(ctx); }
DECOMP_FUNC(0033A2A0) { decomp::ProfileMenu_OnProfilesRead(ctx); }
DECOMP_FUNC(0033AA20) { decomp::UI_ShowDamagedDiscScreen(ctx); }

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

// AutosaveMenu_OnSaveOpFailed (00333860): handles a failed autosave
void AutosaveMenu_OnSaveOpFailed(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_00333860;
loc_003337C0:
    W8(c.eax + 0x34u, uint8_t(0x0u));  // 003337C0 mov byte ptr [eax+0x34], 0x00
    W8(c.eax + 0x35u, uint8_t(0x1u));  // 003337C4 mov byte ptr [eax+0x35], 0x01
    c.eax = R32(c.eax + 0x44u);  // 003337C8 mov eax, [eax+0x44]
    if (c.eax != 0) {  // 003337CD jz 0x003337D8
        if (c.eax != 0x2u) goto loc_00333859;  // 003337D2 jnz 0x00333859
    }
    c.eax = R32(0x95F900u);  // 003337D8 mov eax, [0x0095F900]
    Push(c, c.esi);  // 003337DD push esi
    Push(c, c.edi);  // 003337DE push edi
    Push(c, 0x1u);  // 003337DF push 0x01
    Push(c, 0x82DFEBu);  // 003337E1 push 0x82DFEB
    Push(c, 0x0u);  // 003337E6 push 0x00
    Push(c, 0x0u);  // 003337E8 push 0x00
    Push(c, c.eax);  // 003337EA push eax
    c.eax = 0x82AB84u;  // 003337EB mov eax, 0x82AB84
    CallAt(c, 0x003319E0, 0x003337F5);  // 003337F0 call 0x003319E0
    c.eax = R32(0x95F900u);  // 003337F5 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 003337FA mov edx, [eax+0x0C]
    c.ecx = 0u;  // 003337FD xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00333801 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00333804 setnz cl
    Push(c, 0x82B0B0u);  // 00333807 push 0x82B0B0
    c.esi = R32(c.edx + c.ecx * 4);  // 0033380C mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 0033380F mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 00333812 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00333815 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00333818 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x0033381D);  // 0033381A call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 0033381D mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x3336D0u);  // 00333820 mov dword ptr [esi+eax*4+0x38], 0x3336D0
    c.ecx = R32(c.esi + 0x34u);  // 00333828 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 0033382B mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 0033382E mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00333831 mov eax, [ecx]
    Push(c, 0x0u);  // 00333833 push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00333838);  // 00333835 call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00333838 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 0033383B mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00333840 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00333843 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00333847 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0033384A setnz cl
    SetLow8(c.eax, 0x1u);  // 0033384D mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 0033384F mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00333857);  // 00333852 call 0x0031F4B0
    c.edi = Pop(c);  // 00333857 pop edi
    c.esi = Pop(c);  // 00333858 pop esi
loc_00333859:
    return Ret(c);  // 00333859 ret
loc_00333860:
    ua = c.eax; ub = 0xFFFFFFF4u;
    Push(c, c.ebx);  // 00333863 push ebx
    c.ebx = 0x1u;  // 00333864 mov ebx, 0x01
    W8(c.esi + 0x84u, uint8_t(0x0u));  // 00333869 mov byte ptr [esi+0x84], 0x00
    W8(c.esi + 0x85u, uint8_t(0x0u));  // 00333870 mov byte ptr [esi+0x85], 0x00
    W8(0x8D50DDu, uint8_t((c.ebx & 0xFF)));  // 00333877 mov byte ptr [0x008D50DD], bl
    if (ua != ub) {  // 0033387D jz 0x00333890
        ua = c.eax; ub = 0xFFFFFFF5u;
        c.eax = R32(c.esi + 0x44u);  // 00333882 mov eax, [esi+0x44]
        c.edx = 0x2u;  // 00333885 mov edx, 0x02
        if (ua != ub) goto loc_00333898;  // 0033388A jnz 0x00333898
        if (c.eax != c.edx) goto loc_0033389C;  // 0033388E jnz 0x0033389C
    }
    c.eax = c.esi;  // 00333890 mov eax, esi
    c.ebx = Pop(c);  // 00333892 pop ebx
    goto loc_003337C0;  // 00333893 jmp 0x003337C0
loc_00333898:
    if (c.eax == c.edx) goto loc_003338B6;  // 0033389A jz 0x003338B6
loc_0033389C:
    if (c.ecx == 0x4u) goto loc_003338B6;  // 0033389F jz 0x003338B6
    c.eax = c.esi;  // 003338A1 mov eax, esi
    CallAt(c, 0x0030CF70, 0x003338A8);  // 003338A3 call 0x0030CF70
    W32(c.esi + 0x44u, c.ebx);  // 003338A8 mov [esi+0x44], ebx
    c.eax = R32(0x95F900u);  // 003338AB mov eax, [0x0095F900]
    c.ebx = Pop(c);  // 003338B0 pop ebx
    return Jump(c, 0x0031F6E0);  // 003338B1 jmp 0x0031F6E0
loc_003338B6:
    ua = c.ecx; ub = c.ebx;
    Push(c, c.edi);  // 003338B8 push edi
    if (ua == ub) {  // 003338B9 jnz 0x00333915
        if (R32(c.esi + 0x48u) == 0x3u) goto loc_0033396A;  // 003338BF jz 0x0033396A
        c.eax = R32(0x95F900u);  // 003338C5 mov eax, [0x0095F900]
        Push(c, c.ebx);  // 003338CA push ebx
        Push(c, 0x82DFEBu);  // 003338CB push 0x82DFEB
        Push(c, 0x0u);  // 003338D0 push 0x00
        Push(c, 0x0u);  // 003338D2 push 0x00
        Push(c, c.eax);  // 003338D4 push eax
        c.eax = 0x82AF94u;  // 003338D5 mov eax, 0x82AF94
        CallAt(c, 0x003319E0, 0x003338DF);  // 003338DA call 0x003319E0
        c.eax = R32(0x95F900u);  // 003338DF mov eax, [0x0095F900]
        Push(c, 0x3125D0u);  // 003338E4 push 0x3125D0
        Push(c, 0x82AF7Cu);  // 003338E9 push 0x82AF7C
        CallAt(c, 0x00012320, 0x003338F3);  // 003338EE call 0x00012320
        c.eax = R32(0x95F900u);  // 003338F3 mov eax, [0x0095F900]
        c.edx = R32(c.eax + 0xCu);  // 003338F8 mov edx, [eax+0x0C]
        c.ecx = 0u;  // 003338FB xor ecx, ecx
        ua = c.edx;
        c.edx = R32(c.eax + 0x4u);  // 003338FF mov edx, [eax+0x04]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00333902 setnz cl
        SetLow8(c.eax, (c.ebx & 0xFF));  // 00333905 mov al, bl
        c.edi = R32(c.edx + c.ecx * 4);  // 00333907 mov edi, [edx+ecx*4]
        CallAt(c, 0x0031F4B0, 0x0033390F);  // 0033390A call 0x0031F4B0
        c.edi = Pop(c);  // 0033390F pop edi
        W8(c.esi + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00333910 mov byte ptr [esi+0x34], bl
        c.ebx = Pop(c);  // 00333913 pop ebx
        return Ret(c);  // 00333914 ret
    }
    if (c.ecx != 0x4u) goto loc_0033396A;  // 00333918 jnz 0x0033396A
    c.eax = R32(0x95F900u);  // 0033391A mov eax, [0x0095F900]
    Push(c, c.ebx);  // 0033391F push ebx
    Push(c, 0x82DFEBu);  // 00333920 push 0x82DFEB
    Push(c, 0x0u);  // 00333925 push 0x00
    Push(c, 0x0u);  // 00333927 push 0x00
    Push(c, c.eax);  // 00333929 push eax
    c.eax = 0x82B050u;  // 0033392A mov eax, 0x82B050
    CallAt(c, 0x003319E0, 0x00333934);  // 0033392F call 0x003319E0
    c.eax = R32(0x95F900u);  // 00333934 mov eax, [0x0095F900]
    Push(c, 0x3125D0u);  // 00333939 push 0x3125D0
    Push(c, 0x82B034u);  // 0033393E push 0x82B034
    CallAt(c, 0x00012320, 0x00333948);  // 00333943 call 0x00012320
    c.eax = R32(0x95F900u);  // 00333948 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 0033394D mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00333950 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00333954 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00333957 setnz cl
    SetLow8(c.eax, (c.ebx & 0xFF));  // 0033395A mov al, bl
    c.edi = R32(c.edx + c.ecx * 4);  // 0033395C mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00333964);  // 0033395F call 0x0031F4B0
    c.edi = Pop(c);  // 00333964 pop edi
    W8(c.esi + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00333965 mov byte ptr [esi+0x34], bl
    c.ebx = Pop(c);  // 00333968 pop ebx
    return Ret(c);  // 00333969 ret
loc_0033396A:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x50u)));  // 0033396A mov al, byte ptr [esi+0x50]
    ua = (c.eax & 0xFF);
    Push(c, c.ebx);  // 0033396F push ebx
    Push(c, 0x82DFEBu);  // 00333970 push 0x82DFEB
    Push(c, 0x0u);  // 00333975 push 0x00
    Push(c, 0x0u);  // 00333977 push 0x00
    if (ua != 0) {  // 00333979 jz 0x00333988
        c.eax = R32(0x95F900u);  // 0033397B mov eax, [0x0095F900]
        Push(c, c.eax);  // 00333980 push eax
        c.eax = 0x82AF40u;  // 00333981 mov eax, 0x82AF40
        goto loc_00333994;  // 00333986 jmp 0x00333994
    }
    c.ecx = R32(0x95F900u);  // 00333988 mov ecx, [0x0095F900]
    Push(c, c.ecx);  // 0033398E push ecx
    c.eax = 0x82AF28u;  // 0033398F mov eax, 0x82AF28
loc_00333994:
    CallAt(c, 0x003319E0, 0x00333999);  // 00333994 call 0x003319E0
    c.eax = R32(0x95F900u);  // 00333999 mov eax, [0x0095F900]
    Push(c, 0x3125D0u);  // 0033399E push 0x3125D0
    Push(c, 0x82B0F4u);  // 003339A3 push 0x82B0F4
    CallAt(c, 0x00012320, 0x003339AD);  // 003339A8 call 0x00012320
    c.eax = R32(0x95F900u);  // 003339AD mov eax, [0x0095F900]
    Push(c, 0x30CEF0u);  // 003339B2 push 0x30CEF0
    Push(c, 0x82AF70u);  // 003339B7 push 0x82AF70
    CallAt(c, 0x00012320, 0x003339C1);  // 003339BC call 0x00012320
    c.eax = R32(0x95F900u);  // 003339C1 mov eax, [0x0095F900]
    c.ecx = R32(c.eax + 0xCu);  // 003339C6 mov ecx, [eax+0x0C]
    c.edx = 0u;  // 003339C9 xor edx, edx
    ua = c.ecx;
    c.ecx = R32(c.eax + 0x4u);  // 003339CD mov ecx, [eax+0x04]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 003339D0 setnz dl
    SetLow8(c.eax, (c.ebx & 0xFF));  // 003339D3 mov al, bl
    c.edi = R32(c.ecx + c.edx * 4);  // 003339D5 mov edi, [ecx+edx*4]
    CallAt(c, 0x0031F4B0, 0x003339DD);  // 003339D8 call 0x0031F4B0
    c.edi = Pop(c);  // 003339DD pop edi
    W8(c.esi + 0x34u, uint8_t((c.ebx & 0xFF)));  // 003339DE mov byte ptr [esi+0x34], bl
    c.ebx = Pop(c);  // 003339E1 pop ebx
    return Ret(c);  // 003339E2 ret
}

// ProfileMenu_OnSaveOpFailed (0033A130): handles a failed profile save
void ProfileMenu_OnSaveOpFailed(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_0033A130;
loc_00334F40:
    W8(c.eax + 0x36u, uint8_t(0x1u));  // 00334F40 mov byte ptr [eax+0x36], 0x01
    W8(c.eax + 0x35u, uint8_t(0x0u));  // 00334F44 mov byte ptr [eax+0x35], 0x00
    c.eax = R32(c.eax + 0x48u);  // 00334F48 mov eax, [eax+0x48]
    if (c.eax != 0) {  // 00334F4D jz 0x00334F58
        if (c.eax != 0x2u) goto loc_00334FD9;  // 00334F52 jnz 0x00334FD9
    }
    c.eax = R32(0x95F900u);  // 00334F58 mov eax, [0x0095F900]
    Push(c, c.esi);  // 00334F5D push esi
    Push(c, c.edi);  // 00334F5E push edi
    Push(c, 0x1u);  // 00334F5F push 0x01
    Push(c, 0x82DFEBu);  // 00334F61 push 0x82DFEB
    Push(c, 0x0u);  // 00334F66 push 0x00
    Push(c, 0x0u);  // 00334F68 push 0x00
    Push(c, c.eax);  // 00334F6A push eax
    c.eax = 0x82AF10u;  // 00334F6B mov eax, 0x82AF10
    CallAt(c, 0x003319E0, 0x00334F75);  // 00334F70 call 0x003319E0
    c.eax = R32(0x95F900u);  // 00334F75 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00334F7A mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00334F7D xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00334F81 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00334F84 setnz cl
    Push(c, 0x82B0B0u);  // 00334F87 push 0x82B0B0
    c.esi = R32(c.edx + c.ecx * 4);  // 00334F8C mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00334F8F mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 00334F92 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00334F95 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00334F98 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x00334F9D);  // 00334F9A call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00334F9D mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x334E50u);  // 00334FA0 mov dword ptr [esi+eax*4+0x38], 0x334E50
    c.ecx = R32(c.esi + 0x34u);  // 00334FA8 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00334FAB mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00334FAE mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00334FB1 mov eax, [ecx]
    Push(c, 0x0u);  // 00334FB3 push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00334FB8);  // 00334FB5 call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00334FB8 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00334FBB mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00334FC0 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00334FC3 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00334FC7 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00334FCA setnz cl
    SetLow8(c.eax, 0x1u);  // 00334FCD mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00334FCF mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00334FD7);  // 00334FD2 call 0x0031F4B0
    c.edi = Pop(c);  // 00334FD7 pop edi
    c.esi = Pop(c);  // 00334FD8 pop esi
loc_00334FD9:
    return Ret(c);  // 00334FD9 ret
loc_0033A130:
    c.edx = 0u;  // 0033A130 xor edx, edx
    ua = c.eax; ub = 0xFFFFFFF4u;
    Push(c, c.ebx);  // 0033A135 push ebx
    c.ebx = 0x1u;  // 0033A136 mov ebx, 0x01
    W8(c.esi + 0x95u, uint8_t((c.edx & 0xFF)));  // 0033A13B mov byte ptr [esi+0x95], dl
    W8(c.esi + 0x96u, uint8_t((c.edx & 0xFF)));  // 0033A141 mov byte ptr [esi+0x96], dl
    W8(0x8D50DDu, uint8_t((c.ebx & 0xFF)));  // 0033A147 mov byte ptr [0x008D50DD], bl
    if (ua == ub) goto loc_0033A161;  // 0033A14D jz 0x0033A161
    if (c.eax == 0xFFFFFFFFu) goto loc_0033A161;  // 0033A152 jz 0x0033A161
    ua = c.eax; ub = 0xFFFFFFF5u;
    c.eax = R32(c.esi + 0x48u);  // 0033A157 mov eax, [esi+0x48]
    if (ua != ub) goto loc_0033A169;  // 0033A15A jnz 0x0033A169
    if (c.eax != 0x2u) goto loc_0033A16E;  // 0033A15F jnz 0x0033A16E
loc_0033A161:
    c.eax = c.esi;  // 0033A161 mov eax, esi
    c.ebx = Pop(c);  // 0033A163 pop ebx
    goto loc_00334F40;  // 0033A164 jmp 0x00334F40
loc_0033A169:
    if (c.eax == 0x2u) goto loc_0033A188;  // 0033A16C jz 0x0033A188
loc_0033A16E:
    if (c.ecx == 0x4u) goto loc_0033A188;  // 0033A171 jz 0x0033A188
    c.eax = c.esi;  // 0033A173 mov eax, esi
    CallAt(c, 0x00312850, 0x0033A17A);  // 0033A175 call 0x00312850
    W32(c.esi + 0x48u, c.ebx);  // 0033A17A mov [esi+0x48], ebx
    c.eax = R32(0x95F900u);  // 0033A17D mov eax, [0x0095F900]
    c.ebx = Pop(c);  // 0033A182 pop ebx
    return Jump(c, 0x0031F6E0);  // 0033A183 jmp 0x0031F6E0
loc_0033A188:
    if (c.ecx != c.ebx) goto loc_0033A1EF;  // 0033A18A jnz 0x0033A1EF
    c.eax = R32(c.esi + 0x4Cu);  // 0033A18C mov eax, [esi+0x4C]
    if (c.eax != 0x3u) {  // 0033A192 jz 0x0033A1BF
        if (c.eax == c.ebx) goto loc_0033A1C7;  // 0033A196 jz 0x0033A1C7
        c.eax = R32(0x95F900u);  // 0033A198 mov eax, [0x0095F900]
        Push(c, c.ebx);  // 0033A19D push ebx
        Push(c, 0x82DFEBu);  // 0033A19E push 0x82DFEB
        Push(c, c.edx);  // 0033A1A3 push edx
        Push(c, c.edx);  // 0033A1A4 push edx
        Push(c, c.eax);  // 0033A1A5 push eax
        c.eax = 0x82AF94u;  // 0033A1A6 mov eax, 0x82AF94
        CallAt(c, 0x003319E0, 0x0033A1B0);  // 0033A1AB call 0x003319E0
        Push(c, 0x31B250u);  // 0033A1B0 push 0x31B250
        Push(c, 0x82AF7Cu);  // 0033A1B5 push 0x82AF7C
        goto loc_0033A280;  // 0033A1BA jmp 0x0033A280
    }
    if (c.eax != c.ebx) goto loc_0033A24A;  // 0033A1C1 jnz 0x0033A24A
loc_0033A1C7:
    c.ecx = R32(0x95F900u);  // 0033A1C7 mov ecx, [0x0095F900]
    Push(c, c.ebx);  // 0033A1CD push ebx
    Push(c, 0x82DFEBu);  // 0033A1CE push 0x82DFEB
    Push(c, c.edx);  // 0033A1D3 push edx
    Push(c, c.edx);  // 0033A1D4 push edx
    Push(c, c.ecx);  // 0033A1D5 push ecx
    c.eax = 0x82AF94u;  // 0033A1D6 mov eax, 0x82AF94
    CallAt(c, 0x003319E0, 0x0033A1E0);  // 0033A1DB call 0x003319E0
    Push(c, 0x312800u);  // 0033A1E0 push 0x312800
    Push(c, 0x82AF70u);  // 0033A1E5 push 0x82AF70
    goto loc_0033A280;  // 0033A1EA jmp 0x0033A280
loc_0033A1EF:
    if (c.ecx == 0x2u) {  // 0033A1F2 jnz 0x0033A221
        if (uint32_t(R8(c.esi + 0x34u)) == (c.edx & 0xFF)) goto loc_0033A24A;  // 0033A1F7 jz 0x0033A24A
        Push(c, c.ebx);  // 0033A1F9 push ebx
        Push(c, 0x82DFEBu);  // 0033A1FA push 0x82DFEB
        Push(c, c.edx);  // 0033A1FF push edx
        Push(c, c.edx);  // 0033A200 push edx
        W8(c.esi + 0x34u, uint8_t((c.edx & 0xFF)));  // 0033A201 mov byte ptr [esi+0x34], dl
        c.edx = R32(0x95F900u);  // 0033A204 mov edx, [0x0095F900]
        Push(c, c.edx);  // 0033A20A push edx
        c.eax = 0x82AF5Cu;  // 0033A20B mov eax, 0x82AF5C
        CallAt(c, 0x003319E0, 0x0033A215);  // 0033A210 call 0x003319E0
        Push(c, 0x33A090u);  // 0033A215 push 0x33A090
        Push(c, 0x82B0B0u);  // 0033A21A push 0x82B0B0
        goto loc_0033A280;  // 0033A21F jmp 0x0033A280
    }
    if (c.ecx != 0x4u) goto loc_0033A24A;  // 0033A224 jnz 0x0033A24A
    c.eax = R32(0x95F900u);  // 0033A226 mov eax, [0x0095F900]
    Push(c, c.ebx);  // 0033A22B push ebx
    Push(c, 0x82DFEBu);  // 0033A22C push 0x82DFEB
    Push(c, c.edx);  // 0033A231 push edx
    Push(c, c.edx);  // 0033A232 push edx
    Push(c, c.eax);  // 0033A233 push eax
    c.eax = 0x82B050u;  // 0033A234 mov eax, 0x82B050
    CallAt(c, 0x003319E0, 0x0033A23E);  // 0033A239 call 0x003319E0
    Push(c, 0x31B250u);  // 0033A23E push 0x31B250
    Push(c, 0x82B034u);  // 0033A243 push 0x82B034
    goto loc_0033A280;  // 0033A248 jmp 0x0033A280
loc_0033A24A:
    ua = uint32_t(R8(c.esi + 0x54u)); ub = (c.edx & 0xFF);
    Push(c, c.ebx);  // 0033A24D push ebx
    Push(c, 0x82DFEBu);  // 0033A24E push 0x82DFEB
    Push(c, c.edx);  // 0033A253 push edx
    Push(c, c.edx);  // 0033A254 push edx
    if (ua != ub) {  // 0033A255 jz 0x0033A265
        c.ecx = R32(0x95F900u);  // 0033A257 mov ecx, [0x0095F900]
        Push(c, c.ecx);  // 0033A25D push ecx
        c.eax = 0x82AF40u;  // 0033A25E mov eax, 0x82AF40
        goto loc_0033A271;  // 0033A263 jmp 0x0033A271
    }
    c.edx = R32(0x95F900u);  // 0033A265 mov edx, [0x0095F900]
    Push(c, c.edx);  // 0033A26B push edx
    c.eax = 0x82AF28u;  // 0033A26C mov eax, 0x82AF28
loc_0033A271:
    CallAt(c, 0x003319E0, 0x0033A276);  // 0033A271 call 0x003319E0
    Push(c, 0x31B250u);  // 0033A276 push 0x31B250
    Push(c, 0x82B0F4u);  // 0033A27B push 0x82B0F4
loc_0033A280:
    c.eax = R32(0x95F900u);  // 0033A280 mov eax, [0x0095F900]
    CallAt(c, 0x00012320, 0x0033A28A);  // 0033A285 call 0x00012320
    c.eax = R32(0x95F900u);  // 0033A28A mov eax, [0x0095F900]
    Push(c, c.ebx);  // 0033A28F push ebx
    CallAt(c, 0x00012390, 0x0033A295);  // 0033A290 call 0x00012390
    W8(c.esi + 0x35u, uint8_t((c.ebx & 0xFF)));  // 0033A295 mov byte ptr [esi+0x35], bl
    W8(c.esi + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0033A298 mov byte ptr [esi+0x38], bl
    c.ebx = Pop(c);  // 0033A29B pop ebx
    return Ret(c);  // 0033A29C ret
}

// UI_ShowDiscErrorScreen (0033A750): shows the disc error screen
void UI_ShowDiscErrorScreen(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x4C0u;  // 0033A750 sub esp, 0x4C0
    Push(c, c.ebx);  // 0033A756 push ebx
    Push(c, c.ebp);  // 0033A757 push ebp
    Push(c, c.esi);  // 0033A758 push esi
    Push(c, c.edi);  // 0033A759 push edi
    CallAt(c, 0x0030F210, 0x0033A75F);  // 0033A75A call 0x0030F210
    c.eax = c.esp + 0x10u;  // 0033A75F lea eax, [esp+0x10]
    Push(c, c.eax);  // 0033A763 push eax
    Push(c, 0x1525u);  // 0033A764 push 0x1525
    c.ecx = 0x83D4F0u;  // 0033A769 mov ecx, 0x83D4F0
    CallAt(c, 0x0002C041, 0x0033A773);  // 0033A76E call 0x0002C041
    c.ecx = R32(0x3F8318u);  // 0033A773 mov ecx, [0x003F8318]
    c.edi = R32(c.ecx + 0x1A04u);  // 0033A779 mov edi, [ecx+0x1A04]
    if (c.edi == 0) goto loc_0033A7A7;  // 0033A781 jz 0x0033A7A7
    c.eax = R32(c.edi);  // 0033A783 mov eax, [edi]
    if ((c.eax & 0xFFFFu) != 0) goto loc_0033A7A5;  // 0033A78A jnz 0x0033A7A5
    c.eax = c.eax & 0x70000u;  // 0033A78C and eax, 0x70000
    if (c.eax != 0x50000u) goto loc_0033A7A5;  // 0033A796 jnz 0x0033A7A5
    c.eax = R32(c.edi + 0x14u);  // 0033A798 mov eax, [edi+0x14]
    if (c.eax == 0) goto loc_0033A7A5;  // 0033A79D jz 0x0033A7A5
    Push(c, c.eax);  // 0033A79F push eax
    CallAt(c, 0x003E7EB0, 0x0033A7A5);  // 0033A7A0 call 0x003E7EB0
loc_0033A7A5:
    W32(c.edi, R32(c.edi) + 1u);  // 0033A7A5 inc [edi]
loc_0033A7A7:
    c.eax = R32(0x95F5DCu);  // 0033A7A7 mov eax, [0x0095F5DC]
    c.ebp = 0u;  // 0033A7AC xor ebp, ebp
    if (c.eax == 0x2u) {  // 0033A7B1 jnz 0x0033A7B7
        c.ebp = c.eax;  // 0033A7B3 mov ebp, eax
        goto loc_0033A7D9;  // 0033A7B5 jmp 0x0033A7D9
    }
    if (c.eax == 0x1u) {  // 0033A7BA jnz 0x0033A7C3
        c.ebp = 0x4u;  // 0033A7BC mov ebp, 0x04
        goto loc_0033A7D9;  // 0033A7C1 jmp 0x0033A7D9
    }
    if (c.eax == 0x4u) {  // 0033A7C6 jnz 0x0033A7CF
        c.ebp = 0x6u;  // 0033A7C8 mov ebp, 0x06
        goto loc_0033A7D9;  // 0033A7CD jmp 0x0033A7D9
    }
    if (c.eax != 0x3u) goto loc_0033A7D9;  // 0033A7D2 jnz 0x0033A7D9
    c.ebp = 0x8u;  // 0033A7D4 mov ebp, 0x08
loc_0033A7D9:
    c.ecx = R32(c.ebp * 4 + 0x8D20A8u);  // 0033A7D9 mov ecx, [ebp*4+0x8D20A8]
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 0033A7E0 mov al, byte ptr [ecx]
    ua = (c.eax & 0xFF);
    c.esi = c.ebp * 4 + 0x8D20A8u;  // 0033A7E4 lea esi, [ebp*4+0x8D20A8]
    c.edx = c.esp + 0xD0u;  // 0033A7EB lea edx, [esp+0xD0]
    W32(c.esp + 0x30u, c.esi);  // 0033A7F2 mov [esp+0x30], esi
    if (ua == 0) goto loc_0033A809;  // 0033A7F6 jz 0x0033A809
loc_0033A7F8:
    SetLow16(c.eax, uint32_t(int32_t(int8_t((c.eax & 0xFF)))));  // 0033A7F8 movsx ax, al
    c.ecx = c.ecx + 1u;  // 0033A7FC inc ecx
    W16(c.edx, uint16_t((c.eax & 0xFFFF)));  // 0033A7FD mov word ptr [edx], ax
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 0033A800 mov al, byte ptr [ecx]
    c.edx = c.edx + 0x2u;  // 0033A802 add edx, 0x02
    if ((c.eax & 0xFF) != 0) goto loc_0033A7F8;  // 0033A807 jnz 0x0033A7F8
loc_0033A809:
    c.ecx = c.esp + 0x6Cu;  // 0033A809 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 0033A80D push ecx
    W16(c.edx, uint16_t(0x0u));  // 0033A80E mov word ptr [edx], 0x00
    CallAt(c, 0x0005DDB0, 0x0033A818);  // 0033A813 call 0x0005DDB0
    Push(c, 0x43F00000u);  // 0033A818 push 0x43F00000
    Push(c, 0x44200000u);  // 0033A81D push 0x44200000
    Push(c, 0x0u);  // 0033A822 push 0x00
    c.edx = c.esp + 0x7Cu;  // 0033A824 lea edx, [esp+0x7C]
    Push(c, 0x0u);  // 0033A828 push 0x00
    Push(c, c.edx);  // 0033A82A push edx
    CallAt(c, 0x0005DED0, 0x0033A830);  // 0033A82B call 0x0005DED0
    c.eax = c.esp + 0x84u;  // 0033A830 lea eax, [esp+0x84]
    Push(c, 0x0u);  // 0033A837 push 0x00
    Push(c, c.eax);  // 0033A839 push eax
    CallAt(c, 0x0005DEB0, 0x0033A83F);  // 0033A83A call 0x0005DEB0
    c.ecx = c.esp + 0x8Cu;  // 0033A83F lea ecx, [esp+0x8C]
    Push(c, 0x43960000u);  // 0033A846 push 0x43960000
    Push(c, c.ecx);  // 0033A84B push ecx
    CallAt(c, 0x0005DF20, 0x0033A851);  // 0033A84C call 0x0005DF20
    c.esp = c.esp + 0x28u;  // 0033A851 add esp, 0x28
    c.ebx = 0x2u;  // 0033A854 mov ebx, 0x02
    c.esp = c.esp;  // 0033A859 lea esp, [esp]
loc_0033A860:
    CallAt(c, 0x00064690, 0x0033A865);  // 0033A860 call 0x00064690
    Push(c, 0x0u);  // 0033A865 push 0x00
    CallAt(c, 0x00062FC0, 0x0033A86C);  // 0033A867 call 0x00062FC0
    Push(c, 0xF3u);  // 0033A86C push 0xF3
    CallAt(c, 0x0005E430, 0x0033A876);  // 0033A871 call 0x0005E430
    Push(c, 0x0u);  // 0033A876 push 0x00
    CallAt(c, 0x0005E490, 0x0033A87D);  // 0033A878 call 0x0005E490
    c.edx = c.esp + 0x78u;  // 0033A87D lea edx, [esp+0x78]
    Push(c, c.edx);  // 0033A881 push edx
    CallAt(c, 0x0005E270, 0x0033A887);  // 0033A882 call 0x0005E270
    c.esp = c.esp + 0x10u;  // 0033A887 add esp, 0x10
    CallAt(c, 0x0005E730, 0x0033A88F);  // 0033A88A call 0x0005E730
    CallAt(c, 0x00064EC0, 0x0033A894);  // 0033A88F call 0x00064EC0
    c.ebx = c.ebx - 1u;  // 0033A894 dec ebx
    if (c.ebx != 0) goto loc_0033A860;  // 0033A895 jnz 0x0033A860
    CallAt(c, 0x00064660, 0x0033A89C);  // 0033A897 call 0x00064660
    c.eax = c.ebp * 4 + 0x8D20ACu;  // 0033A89C lea eax, [ebp*4+0x8D20AC]
    c.ebp = R32(c.esp + 0x10u);  // 0033A8A3 mov ebp, [esp+0x10]
    W32(c.esp + 0x28u, c.eax);  // 0033A8A7 mov [esp+0x28], eax
    goto loc_0033A8B0;  // 0033A8AB jmp 0x0033A8B0
loc_0033A8B0:
    CallAt(c, 0x00064690, 0x0033A8B5);  // 0033A8B0 call 0x00064690
    Push(c, 0x0u);  // 0033A8B5 push 0x00
    CallAt(c, 0x00062FC0, 0x0033A8BC);  // 0033A8B7 call 0x00062FC0
    Push(c, 0x0u);  // 0033A8BC push 0x00
    CallAt(c, 0x0005E430, 0x0033A8C3);  // 0033A8BE call 0x0005E430
    Push(c, 0x0u);  // 0033A8C3 push 0x00
    CallAt(c, 0x0005E4B0, 0x0033A8CA);  // 0033A8C5 call 0x0005E4B0
    Push(c, 0x0u);  // 0033A8CA push 0x00
    CallAt(c, 0x0005E490, 0x0033A8D1);  // 0033A8CC call 0x0005E490
    c.edx = R32(c.esi);  // 0033A8D1 mov edx, [esi]
    SetLow8(c.eax, uint32_t(R8(c.edx)));  // 0033A8D3 mov al, byte ptr [edx]
    c.esp = c.esp + 0x10u;  // 0033A8D5 add esp, 0x10
    ua = (c.eax & 0xFF);
    c.ecx = c.esp + 0xD0u;  // 0033A8DA lea ecx, [esp+0xD0]
    if (ua == 0) goto loc_0033A8F4;  // 0033A8E1 jz 0x0033A8F4
loc_0033A8E3:
    SetLow16(c.eax, uint32_t(int32_t(int8_t((c.eax & 0xFF)))));  // 0033A8E3 movsx ax, al
    c.edx = c.edx + 1u;  // 0033A8E7 inc edx
    W16(c.ecx, uint16_t((c.eax & 0xFFFF)));  // 0033A8E8 mov word ptr [ecx], ax
    SetLow8(c.eax, uint32_t(R8(c.edx)));  // 0033A8EB mov al, byte ptr [edx]
    c.ecx = c.ecx + 0x2u;  // 0033A8ED add ecx, 0x02
    if ((c.eax & 0xFF) != 0) goto loc_0033A8E3;  // 0033A8F2 jnz 0x0033A8E3
loc_0033A8F4:
    c.esi = c.esp + 0x34u;  // 0033A8F4 lea esi, [esp+0x34]
    c.ebx = 0u;  // 0033A8F8 xor ebx, ebx
    W16(c.ecx, uint16_t(0x0u));  // 0033A8FA mov word ptr [ecx], 0x00
    CallAt(c, 0x003EE8C0, 0x0033A904);  // 0033A8FF call 0x003EE8C0
    c.ecx = c.edi;  // 0033A904 mov ecx, edi
    CallAt(c, 0x003EB910, 0x0033A90B);  // 0033A906 call 0x003EB910
    c.ecx = c.esp + 0x18u;  // 0033A90B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0033A90F push ecx
    c.edx = c.esp + 0x20u;  // 0033A910 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0033A914 push edx
    c.eax = c.esp + 0x28u;  // 0033A915 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0033A919 push eax
    c.ecx = c.esp + 0x38u;  // 0033A91A lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0033A91E push ecx
    c.edx = c.esp + 0x24u;  // 0033A91F lea edx, [esp+0x24]
    Push(c, c.edx);  // 0033A923 push edx
    Push(c, c.ebx);  // 0033A924 push ebx
    Push(c, c.ebx);  // 0033A925 push ebx
    Push(c, c.edi);  // 0033A926 push edi
    CallAt(c, 0x003EE960, 0x0033A92C);  // 0033A927 call 0x003EE960
    c.edx = R32(c.esp + 0x34u);  // 0033A92C mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x14u);  // 0033A930 mov eax, [esp+0x14]
    Push(c, 0xFFFFFFFFu);  // 0033A934 push 0xFFFFFFFF
    c.ecx = c.esp + 0xD4u;  // 0033A936 lea ecx, [esp+0xD4]
    Push(c, c.ecx);  // 0033A93D push ecx
    c.ecx = R32(c.esp + 0x54u);  // 0033A93E mov ecx, [esp+0x54]
    Push(c, c.edx);  // 0033A942 push edx
    c.edx = R32(c.esp + 0x54u);  // 0033A943 mov edx, [esp+0x54]
    Push(c, c.ecx);  // 0033A947 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0033A948 mov ecx, [esp+0x3C]
    Push(c, c.edx);  // 0033A94C push edx
    c.eax = c.eax | 0xF0000000u;  // 0033A94D or eax, 0xF0000000
    Push(c, c.ecx);  // 0033A952 push ecx
    W32(c.esp + 0x2Cu, c.eax);  // 0033A953 mov [esp+0x2C], eax
    Push(c, c.eax);  // 0033A957 push eax
    c.edx = 0x64u;  // 0033A958 mov edx, 0x64
    c.eax = 0x32u;  // 0033A95D mov eax, 0x32
    c.ecx = c.ebp;  // 0033A962 mov ecx, ebp
    CallAt(c, 0x0002C125, 0x0033A969);  // 0033A964 call 0x0002C125
    c.eax = R32(c.esp + 0x28u);  // 0033A969 mov eax, [esp+0x28]
    c.ecx = R32(c.eax);  // 0033A96D mov ecx, [eax]
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 0033A96F mov al, byte ptr [ecx]
    ua = (c.eax & 0xFF);
    c.edx = c.esp + 0xD0u;  // 0033A973 lea edx, [esp+0xD0]
    if (ua == 0) goto loc_0033A991;  // 0033A97A jz 0x0033A991
    c.esp = c.esp;  // 0033A97C lea esp, [esp]
loc_0033A980:
    SetLow16(c.eax, uint32_t(int32_t(int8_t((c.eax & 0xFF)))));  // 0033A980 movsx ax, al
    c.ecx = c.ecx + 1u;  // 0033A984 inc ecx
    W16(c.edx, uint16_t((c.eax & 0xFFFF)));  // 0033A985 mov word ptr [edx], ax
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 0033A988 mov al, byte ptr [ecx]
    c.edx = c.edx + 0x2u;  // 0033A98A add edx, 0x02
    if ((c.eax & 0xFF) != 0) goto loc_0033A980;  // 0033A98F jnz 0x0033A980
loc_0033A991:
    c.esi = c.esp + 0x50u;  // 0033A991 lea esi, [esp+0x50]
    c.ebx = 0u;  // 0033A995 xor ebx, ebx
    W16(c.edx, uint16_t(0x0u));  // 0033A997 mov word ptr [edx], 0x00
    CallAt(c, 0x003EE8C0, 0x0033A9A1);  // 0033A99C call 0x003EE8C0
    c.ecx = c.edi;  // 0033A9A1 mov ecx, edi
    CallAt(c, 0x003EB910, 0x0033A9A8);  // 0033A9A3 call 0x003EB910
    c.ecx = c.esp + 0x20u;  // 0033A9A8 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0033A9AC push ecx
    c.edx = c.esp + 0x20u;  // 0033A9AD lea edx, [esp+0x20]
    Push(c, c.edx);  // 0033A9B1 push edx
    c.eax = c.esp + 0x20u;  // 0033A9B2 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0033A9B6 push eax
    c.ecx = c.esp + 0x30u;  // 0033A9B7 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0033A9BB push ecx
    c.edx = c.esp + 0x20u;  // 0033A9BC lea edx, [esp+0x20]
    Push(c, c.edx);  // 0033A9C0 push edx
    Push(c, c.ebx);  // 0033A9C1 push ebx
    Push(c, c.ebx);  // 0033A9C2 push ebx
    Push(c, c.edi);  // 0033A9C3 push edi
    CallAt(c, 0x003EE960, 0x0033A9C9);  // 0033A9C4 call 0x003EE960
    c.edx = R32(c.esp + 0x50u);  // 0033A9C9 mov edx, [esp+0x50]
    c.eax = R32(c.esp + 0x10u);  // 0033A9CD mov eax, [esp+0x10]
    Push(c, 0xFFFFFFFFu);  // 0033A9D1 push 0xFFFFFFFF
    c.ecx = c.esp + 0xD4u;  // 0033A9D3 lea ecx, [esp+0xD4]
    Push(c, c.ecx);  // 0033A9DA push ecx
    c.ecx = R32(c.esp + 0x70u);  // 0033A9DB mov ecx, [esp+0x70]
    Push(c, c.edx);  // 0033A9DF push edx
    c.edx = R32(c.esp + 0x70u);  // 0033A9E0 mov edx, [esp+0x70]
    Push(c, c.ecx);  // 0033A9E4 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 0033A9E5 mov ecx, [esp+0x34]
    Push(c, c.edx);  // 0033A9E9 push edx
    c.eax = c.eax | 0xF0000000u;  // 0033A9EA or eax, 0xF0000000
    Push(c, c.ecx);  // 0033A9EF push ecx
    W32(c.esp + 0x28u, c.eax);  // 0033A9F0 mov [esp+0x28], eax
    Push(c, c.eax);  // 0033A9F4 push eax
    c.edx = 0x82u;  // 0033A9F5 mov edx, 0x82
    c.eax = 0x32u;  // 0033A9FA mov eax, 0x32
    c.ecx = c.ebp;  // 0033A9FF mov ecx, ebp
    CallAt(c, 0x0002C125, 0x0033AA06);  // 0033AA01 call 0x0002C125
    CallAt(c, 0x0005E730, 0x0033AA0B);  // 0033AA06 call 0x0005E730
    CallAt(c, 0x00064EC0, 0x0033AA10);  // 0033AA0B call 0x00064EC0
    c.esi = R32(c.esp + 0x30u);  // 0033AA10 mov esi, [esp+0x30]
    goto loc_0033A8B0;  // 0033AA14 jmp 0x0033A8B0
}
}  // namespace decomp

DECOMP_FUNC(00333860) { decomp::AutosaveMenu_OnSaveOpFailed(ctx); }
DECOMP_FUNC(0033A130) { decomp::ProfileMenu_OnSaveOpFailed(ctx); }
DECOMP_FUNC(0033A750) { decomp::UI_ShowDiscErrorScreen(ctx); }
