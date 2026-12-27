// Reference only, not compiled: the readable versions of functions of src/decomp/ui/fe_bonus.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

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
