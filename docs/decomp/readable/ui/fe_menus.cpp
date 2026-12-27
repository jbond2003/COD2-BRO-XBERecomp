// Reference only, not compiled: the readable versions of functions of src/decomp/ui/fe_menus.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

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

// an object's draw (+0x3c) when there is one
void DrawIf(uint32_t object, bool edx) {
    if (!object) return;
    if (edx) MethodEdx(object, 0x3C, object);
    else Method_fe_draw(object, 0x3C);
}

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

// the pause menu wraps between its first and fifth items
uint32_t PauseMenu_OnDown(uint32_t menu) { return MoveWrapping(menu, 0xB4, 4, 0); }

uint32_t PauseMenu_OnUp(uint32_t menu) { return MoveWrapping(menu, 0xB0, 0, 4); }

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

DECOMP_FUNC(0002BD30) {
    const uint32_t menu = ctx.ecx;
    decomp::InGameLiveOptionsMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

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

// the stored bests (0x8dce90..0x8dced0) copied into out in the game's order, an 18th 0; eax out
uint32_t FE_GetStoredBests(uint32_t out) {
    static constexpr uint32_t kFrom[17] = {0x008DCE90, 0x008DCE94, 0x008DCE98, 0x008DCE9C, 0x008DCEA0, 0x008DCEA4,
                                           0x008DCEA8, 0x008DCEAC, 0x008DCEB0, 0x008DCEB4, 0x008DCEB8, 0x008DCEBC,
                                           0x008DCEC8, 0x008DCEC4, 0x008DCEC0, 0x008DCECC, 0x008DCED0};
    uint32_t v[18];
    for (uint32_t k = 0; k < 17; k++) v[k] = title_global<uint32_t>(kFrom[k]);
    v[17] = 0;
    for (uint32_t k = 0; k < 18; k++) at<uint32_t>(out, k * 4) = v[k];
    return out;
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
DECOMP_FUNC(00312D60) {
    ctx.eax = decomp::FE_GetStoredBests(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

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
