// Reference only, not compiled: the readable versions of functions of src/decomp/ui/fe_options.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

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
