// Reference only, not compiled: the readable versions of functions of src/decomp/ui/fe_bonus.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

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

DECOMP_FUNC(0031D820) {
    ctx.eax = decomp::BonusCharactersMenu_Draw(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the selection set to the first item again (vtable +0x88 with 0, 1)
uint32_t SelectFirst(uint32_t menu, uint32_t eax) { return MethodEdx_fe_input(menu, 0x88, eax, {0, 1}); }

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

// panel +0x34, child +0x38
uint32_t BonusMaterialsMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x0082A708, 0x34, false, {{0x38, false}}); }

// panel +0x34, child +0x38
uint32_t BonusConceptsMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00828F98, 0x34, false, {{0x38, false}}); }

// panel +0x34, child +0x38, child +0x44
uint32_t BonusVehiclesMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00829AB8, 0x34, false, {{0x38, false}, {0x44, false}}); }

// panel +0x34, child +0x38, child +0x6C, child +0x70
uint32_t BonusCharactersMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00829728, 0x34, false, {{0x38, false}, {0x6C, false}, {0x70, false}}); }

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
