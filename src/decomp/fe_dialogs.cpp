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
#include "decomp/decomp.h"

#include <utility>

namespace decomp {
namespace {

constexpr uint32_t kDialogMgr = 0x0095F900;      // the dialog manager
constexpr uint32_t kShowDialog = 0x003319E0;     // UI_ShowDialog (eax the title; manager, 0, 0, text, flag; ret 0x14)
constexpr uint32_t kAddButton = 0x00012320;      // UI_DialogAddButton (eax the manager; text, callback; ret 8)
constexpr uint32_t kSetText = 0x00313F20;        // UIDialog_SetText (esi the contents; two script strings, ret 8)
constexpr uint32_t kStringCopy = 0x0011D5E0;     // ScriptString_Copy (thiscall: ecx the new string; ret 4)
constexpr uint32_t kSetPanel = 0x00313E40;       // the contents' panel sized to the rows (al, esi; the rows, ret 4)
constexpr uint32_t kCvarSet = 0x0029C030;        // Cvar_Set2 (cdecl)
constexpr uint32_t kExecCommand = 0x002B1EB0;    // Cmd_ExecuteRegisteredCommand (eax the name)
constexpr uint32_t kPauseOverlay = 0x0032DF90;   // CL_UpdatePauseOverlay (esi the contents; the time, ret 4)
constexpr uint32_t kEmpty = 0x0082DFEB;          // ""
constexpr uint32_t kTextOk = 0x0082B0B0;         // "MEM_DIALOG_OK"
constexpr uint32_t kTextYes = 0x0082C8B8;        // "MEM_DIALOG_YES"
constexpr uint32_t kTextNo = 0x0082C8A8;         // "MEM_DIALOG_NO"
constexpr uint32_t kReboot = 0x0082C894;         // "reboot"
constexpr uint32_t kReloading = 0x0082C89C;      // "g_reloading"
constexpr uint32_t kOne = 0x0082E058;            // "1"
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

// MissionSuccessFailMenu_OnRetryYes: the reload flag 0x95ee08 and g_reloading set, the "reboot" command run; al 0
uint32_t MissionSuccessFailMenu_OnRetryYes() {
    title_global<uint8_t>(0x0095EE08) = 1;
    Call(kCvarSet, {kReloading, kOne, 1});
    return CallEax(kExecCommand, kReboot, {}) & ~0xFFu;
}

// MissionSuccessFailMenu_ReloadCheckpoint: in the reload mode (0x8dd1cf) the same as a retry, al 1; else the front
// end's screen 7 put in mode 4, the game paused (0x95f919, cl_paused 1) and screen 7 opened (+0xc); al 0
uint32_t MissionSuccessFailMenu_ReloadCheckpoint() {
    if (title_global<uint8_t>(0x008DD1CF) == 1) {
        title_global<uint8_t>(0x0095EE08) = 1;
        Call(kCvarSet, {kReloading, kOne, 1});
        return (CallEax(kExecCommand, kReboot, {}) & ~0xFFu) | 1;
    }
    Frame frame({t_ctx->esi});
    at<uint32_t>(at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095F8FC), 4), 0x1C), 0x48) = 4;
    const uint32_t fe = title_global<uint32_t>(0x0095F8FC);
    title_global<uint8_t>(0x0095F919) = 1;
    Call(kCvarSet, {0x0082CA00, kOne, 1});  // "cl_paused"
    return VCall(fe, 0x0C, {7}) & ~0xFFu;
}

// Dialog_LayoutButtons: the dialog (edi) laid out with flag (al; +0x58 keeps it): the contents' panel (0x95f900
// +0x1c) sized for its rows (the buttons with the flag, else 1), every button item cleared (+0x4c, 0), then the
// buttons placed: with the flag one under another at x 320, y (rows + 2 * i + 25) * 10, the rows being the
// text's lines (+0x2c's +0xc4) and the title's (+0x28's, plus one when there is a title), at most 10; without the
// flag the first two side by side at x 280 and 360, y 10 * (5 * rows + 125). Then the default button selected
// (+0x88 with the index and 1) when +0x5a asks for it, else the dialog's own +0x34
uint32_t Dialog_LayoutButtons(uint32_t dialog, uint32_t eax) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    const uint32_t local = entry - 4;  // the game's push ecx: a word of its frame
    Frame frame({c.ecx, c.ebx, c.ebp, c.esi});
    const uint8_t flag = uint8_t(eax);
    at<uint8_t>(dialog, 0x58) = flag;
    const uint32_t rows = flag != 0 ? at<uint32_t>(dialog, 0x34) : 1;
    CallRegs(kSetPanel, {{&X86Context::eax, (rows & ~0xFFu) | at<uint8_t>(dialog, 0x59)}, {&X86Context::esi, at<uint32_t>(Mgr(), 0x1C)}},
             {rows});
    for (int32_t i = 0; i < at<int32_t>(dialog, 0x34); i++) VCall(at<uint32_t>(at<uint32_t>(dialog, 4), uint32_t(i) * 4), 0x4C, {0});
    // the rows of text: the text's lines (+0x2c) and the title's (+0x28) plus one when it has any, at most 10
    const auto lines = [&](uint32_t contents) {
        const int32_t text = int32_t(VCall(at<uint32_t>(contents, 0x2C), 0xC4));
        int32_t title = 0;
        if (int32_t(VCall(at<uint32_t>(contents, 0x28), 0xC4)) > 0) title = Wrap(VCall(at<uint32_t>(contents, 0x28), 0xC4) + 1);
        int32_t n = Wrap(uint32_t(title) + uint32_t(text));
        if (n > 10) n = 10;
        return std::pair<int32_t, uint32_t>(n, uint32_t(text));
    };
    if (flag != 0) {
        for (int32_t i = 0; i < at<int32_t>(dialog, 0x34); i++) {
            const auto [n, text] = lines(at<uint32_t>(Mgr(), 0x1C));
            kernel::W32(local, text);
            const uint32_t y = (uint32_t(n) + uint32_t(i) * 2 + 0x19) * 5 * 2;
            VCall(at<uint32_t>(at<uint32_t>(dialog, 4), uint32_t(i) * 4), 0x2C, {0x43A00000, Bits(float(Wrap(y)))});
        }
    } else {
        const auto [n, text] = lines(at<uint32_t>(Mgr(), 0x1C));
        const uint32_t y = Bits(float(Wrap((uint32_t(n) * 5 + 0x7D) * 2)));
        kernel::W32(local, y);
        VCall(at<uint32_t>(at<uint32_t>(dialog, 4), 0), 0x2C, {0x438C0000, y});
        VCall(at<uint32_t>(at<uint32_t>(dialog, 4), 4), 0x2C, {0x43B40000, y});
    }
    if (at<uint8_t>(dialog, 0x5A) == 0) {
        c.esp = entry;  // a tail call
        return VCall(dialog, 0x34);
    }
    c.esp = local;
    const uint32_t result = VCall(dialog, 0x88, {uint32_t(int32_t(at<int16_t>(dialog, 0x22))), 1});
    at<uint8_t>(dialog, 0x5A) = 0;
    return result;
}

// DialogMgr_CloseDialog (the manager in eax): when the second dialog is current (+0xc 1) and the manager is
// stacked (+0x20 bit 1), screen 0 made current again (+0xc), its title (+0x50) and text (+0x4c) given back to the
// contents (UIDialog_SetText, the two strings copied onto the stack), its buttons laid out in its own mode (+0x58)
// and the stacked bit cleared; else the contents (+0x1c) told to close (+0x44 bit 3)
uint32_t DialogMgr_CloseDialog(uint32_t mgr) {
    X86Context& c = *t_ctx;
    Frame frame({c.ebx, c.esi, c.edi});
    const bool second = at<uint32_t>(mgr, 0xC) == 1;
    if (second && (at<uint8_t>(mgr, 0x20) >> 1 & 1) != 0) {
        VCall(mgr, 0x0C, {0});
        const auto current = [&] { return at<uint32_t>(at<uint32_t>(mgr, 4), at<uint32_t>(mgr, 0xC) != 0 ? 4 : 0); };
        const uint32_t top = c.esp;
        c.esp = top - 4;
        CallReg(&X86Context::ecx, top - 4, kStringCopy, {current() + 0x50});
        c.esp = top - 8;
        CallReg(&X86Context::ecx, top - 8, kStringCopy, {current() + 0x4C});
        CallReg(&X86Context::esi, at<uint32_t>(mgr, 0x1C), kSetText, {});
        c.esp = top;
        const uint32_t dialog = current();
        const uint32_t eax = CallRegs(0x0031F4B0, {{&X86Context::eax, at<uint8_t>(dialog, 0x58)}, {&X86Context::edi, dialog}}, {});
        at<uint8_t>(mgr, 0x20) &= 0xFD;
        return eax;
    }
    const uint32_t contents = at<uint32_t>(mgr, 0x1C);
    at<uint8_t>(contents, 0x44) |= 0x08;
    return ((second ? 0 : mgr) & ~0xFFu) | at<uint8_t>(contents, 0x44);  // eax as the tests leave it, al the flags
}

// DialogMgr_OnButtonUp (thiscall; the button and the pad on the stack, ret 8): the current dialog (+0xc, when
// there is one) told first (+0x84, the pad first); then, while the contents (+0x1c) are scrolling (+0x44 bit 2), the up (4) or
// down (8) button stops that direction (bits 0 and 1) and its arrow's alpha (+0 for up, +4 for down) set to 0.5
void DialogMgr_OnButtonUp(uint32_t mgr, uint32_t button, uint32_t pad) {
    X86Context& c = *t_ctx;
    Frame frame({c.esi, c.edi});
    const int32_t current = at<int32_t>(mgr, 0xC);
    if (current >= 0 && at<uint32_t>(at<uint32_t>(mgr, 4), uint32_t(current) * 4) != 0)
        VCall(at<uint32_t>(at<uint32_t>(mgr, 4), uint32_t(current) * 4), 0x84, {pad, button});  // the two swapped
    const uint32_t contents = at<uint32_t>(mgr, 0x1C);
    const uint8_t flags = at<uint8_t>(contents, 0x44);
    if ((flags >> 2 & 1) == 0) return;
    if (button == 4) {
        at<uint8_t>(contents, 0x44) = flags & 0xFE;
        VCall(at<uint32_t>(contents, 0), 0x78, {0x3F000000});
    } else if (button == 8) {
        at<uint8_t>(contents, 0x44) = flags & 0xFD;
        VCall(at<uint32_t>(contents, 4), 0x78, {0x3F000000});
    }
}

// DialogMgr_Update (thiscall; the time on the stack, ret 4): the current dialog updated (+0x30), the manager's own
// update (+0x14), the contents' pause overlay (CL_UpdatePauseOverlay, esi the contents), then the manager drawn
// (+0x20) with 1 while the front end (0x95f8f8) exists, else 4; eax that call's
uint32_t DialogMgr_Update(uint32_t mgr, uint32_t time) {
    X86Context& c = *t_ctx;
    Frame frame({c.esi, c.edi});
    const int32_t current = at<int32_t>(mgr, 0xC);
    if (current >= 0 && at<uint32_t>(at<uint32_t>(mgr, 4), uint32_t(current) * 4) != 0)
        VCall(at<uint32_t>(at<uint32_t>(mgr, 4), uint32_t(current) * 4), 0x30, {time});
    VCall(mgr, 0x14);
    CallReg(&X86Context::esi, at<uint32_t>(mgr, 0x1C), kPauseOverlay, {time});
    const uint32_t fe = title_global<uint32_t>(0x0095F8F8);
    // eax at the call: the front end, else the manager's vtable (the method sets al only)
    return CallRegs(at<uint32_t>(at<uint32_t>(mgr, 0), 0x20), {{&X86Context::ecx, mgr}, {&X86Context::eax, fe != 0 ? fe : at<uint32_t>(mgr, 0)}},
                    {fe != 0 ? 1u : 4u});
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
}  // namespace decomp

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

DECOMP_FUNC(0032D340) {
    ctx.eax = decomp::MissionSuccessFailMenu_OnRetryYes();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(003307A0) {
    ctx.eax = decomp::MissionSuccessFailMenu_ReloadCheckpoint();
    decomp::ReturnCdecl(ctx);
}

// the flag in al, the dialog in edi
DECOMP_FUNC(0031F4B0) {
    ctx.eax = decomp::Dialog_LayoutButtons(ctx.edi, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the manager in eax
DECOMP_FUNC(0031F6E0) {
    ctx.eax = decomp::DialogMgr_CloseDialog(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the manager in ecx; the button and the pad on the stack (ret 8)
DECOMP_FUNC(0031F770) {
    decomp::DialogMgr_OnButtonUp(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the manager in ecx; the time on the stack (ret 4)
DECOMP_FUNC(00331C50) {
    ctx.eax = decomp::DialogMgr_Update(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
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
