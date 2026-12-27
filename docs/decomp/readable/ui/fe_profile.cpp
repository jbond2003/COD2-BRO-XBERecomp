// Reference only, not compiled: the readable versions of functions of src/decomp/ui/fe_profile.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

uint32_t UIGridMenu_Init(uint32_t self, int32_t count, uint32_t owner, uint32_t flags);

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

// panel +0x3C, child +0x40
uint32_t AutosaveMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x0082A130, 0x3C, false, {{0x40, false}}); }

// panel +0x38, child +0x3C
uint32_t CreateProfileMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x0082A068, 0x38, false, {{0x3C, false}}); }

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

DECOMP_FUNC(00013310) {
    const uint32_t menu = ctx.ecx;
    decomp::ProfileMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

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

// CreateProfileMenu_Backspace (esi the menu): with a name typed (+0x198, length +0x1ac) its last letter dropped (the
// cursor "_" put in its place for the text shown: the name label found by 0x3215c0 under the panel +0x38 and set,
// +0x6c), the name ended; below 15 letters all 40 keys (the menu's +4) enabled again (+0x20 with 0); with the name
// empty the finish, space and backspace keys (items 0x26, 0x24, 0x27) disabled
uint32_t CreateProfileMenu_Backspace(uint32_t menu) {
    int32_t length = int32_t(at<uint32_t>(menu, 0x1AC));
    if (length <= 0) return uint32_t(length);
    length--;
    at<uint32_t>(menu, 0x1AC) = uint32_t(length);
    at<uint8_t>(menu, 0x198 + uint32_t(length)) = 0x5F;
    at<uint8_t>(menu, 0x199 + at<uint32_t>(menu, 0x1AC)) = 0;
    uint32_t eax;
    {
        Depth ebx(4);  // push ebx
        const uint32_t label =
            CallRegs(0x003215C0, {{kEbx, 0x0082B1BC}, {kEcx, at<uint32_t>(menu, 0x38)}, {kEsi, menu}}, {at<uint32_t>(menu, 0x38)});
        const uint32_t vtable = at<uint32_t>(label, 0);
        eax = CallRegs(at<uint32_t>(vtable, 0x6C), {{kEcx, label}, {kEdx, vtable}, {kEax, label}, {kEbx, 0x0082B1BC}, {kEsi, menu}},
                       {menu + 0x198});
    }
    at<uint8_t>(menu, 0x198 + at<uint32_t>(menu, 0x1AC)) = 0;
    if (int32_t(at<uint32_t>(menu, 0x1AC)) < 0x0F) {
        Depth edi(4);  // push edi
        for (uint32_t k = 0; k <= 0x9C; k += 4) {
            const uint32_t key = at<uint32_t>(at<uint32_t>(menu, 4), k);
            const uint32_t vtable = at<uint32_t>(key, 0);
            eax = CallRegs(at<uint32_t>(vtable, 0x20), {{kEcx, key}, {kEdx, vtable}, {kEax, at<uint32_t>(menu, 4)}, {kEsi, menu},
                                                         {&X86Context::edi, k}}, {0});
        }
    }
    eax = at<uint32_t>(menu, 0x1AC);
    if (eax != 0) return eax;
    for (const uint32_t k : {0x98u, 0x90u, 0x9Cu}) {
        const uint32_t key = at<uint32_t>(at<uint32_t>(menu, 4), k);
        const uint32_t vtable = at<uint32_t>(key, 0);
        eax = CallRegs(at<uint32_t>(vtable, 0x20), {{kEcx, key}, {kEdx, vtable}, {kEax, at<uint32_t>(menu, 4)}, {kEsi, menu}}, {1});
    }
    return eax;
}

// the menu in esi
DECOMP_FUNC(003258C0) {
    ctx.eax = decomp::CreateProfileMenu_Backspace(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the autosave menu in ebx
DECOMP_FUNC(003381C0) {
    ctx.eax = decomp::AutosaveMenu_OnProfilesRead(ctx.ebx);
    decomp::ReturnCdecl(ctx);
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

// the menu in esi
DECOMP_FUNC(0030D4C0) {
    decomp::CreateProfileMenu_ToggleCase(ctx.esi);
    decomp::ReturnCdecl(ctx);
}
