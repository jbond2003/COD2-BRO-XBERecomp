// The front end's menus (pause, loading, options, bonus, profile, special materials and the rest): their destructors,
// decompiled. Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under
// GPL-3.0); the code is rebuilt from the game's own code.
//
// Every one of these menus is a UIMenu (ui_menu.cpp) with a panel of pictures and texts and up to three child
// objects of its own. Each destructor (the menu in eax) puts its vtable back, deletes the panel and the children
// (some of them clearing the pointers as they go), then destroys the menu; each deleting destructor (thiscall, the
// flags on the stack) calls it and frees the menu on request.
#include "decomp/decomp.h"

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

// panel +0x38, child +0x34
uint32_t SinglePlayerMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00829410, 0x38, false, {{0x34, false}}); }

// panel +0x34, child +0x38
uint32_t GameplayMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00828930, 0x34, false, {{0x38, false}}); }

// panel +0x34, child +0x38
uint32_t ControllerConfigMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00829C48, 0x34, false, {{0x38, false}}); }

// panel +0x34, child +0x38
uint32_t ScreenMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00828B88, 0x34, false, {{0x38, false}}); }

// panel +0x34, child +0x38
uint32_t OptionsMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00829348, 0x34, false, {{0x38, false}}); }

// panel +0x34
uint32_t PauseMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x008289F8, 0x34, false, {}); }

// panel +0x34
uint32_t AdvancedOptionsMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x0082A388, 0x34, false, {}); }

// panel +0x34
uint32_t LoadingMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00829180, 0x34, false, {}); }

// panel +0x34
uint32_t LoadAfricaMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x0082A1F8, 0x34, false, {}); }

// panel +0x34
uint32_t LoadSicilyMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00828718, 0x34, false, {}); }

// panel +0x34
uint32_t LoadMaubeugeMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x008295A0, 0x34, false, {}); }

// panel +0x34, child +0x38
uint32_t DifficultyMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00828C50, 0x34, false, {{0x38, false}}); }

// panel +0x34, child +0x38
uint32_t BonusMaterialsMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x0082A708, 0x34, false, {{0x38, false}}); }

// panel +0x34 (cleared), child +0x38 (cleared), child +0x44 (cleared)
uint32_t BonusWeaponsMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00828868, 0x34, true, {{0x38, true}, {0x44, true}}); }

// panel +0x3C, child +0x40
uint32_t ProfileMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00828ED0, 0x3C, false, {{0x40, false}}); }

// panel +0x34, child +0x38, child +0x3C
uint32_t MissionSuccessFailMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00828D18, 0x34, false, {{0x38, false}, {0x3C, false}}); }

// panel +0x3C, child +0x40
uint32_t AutosaveMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x0082A130, 0x3C, false, {{0x40, false}}); }

// panel +0x34
uint32_t ChapterMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x008299F0, 0x34, false, {}); }

// panel +0x34, child +0x38
uint32_t SpecialMaterialsMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00828AC0, 0x34, false, {{0x38, false}}); }

// panel +0x34 (cleared), child +0x38 (cleared)
uint32_t SpecialConceptMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00829ED8, 0x34, true, {{0x38, true}}); }

// panel +0x34, child +0x38
uint32_t InGameLiveOptionsMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x0083C8E0, 0x34, false, {{0x38, false}}); }

// panel +0x38, child +0x3C
uint32_t CreateProfileMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x0082A068, 0x38, false, {{0x3C, false}}); }

// panel +0x34, child +0x38
uint32_t BonusConceptsMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00828F98, 0x34, false, {{0x38, false}}); }

// panel +0x34, child +0x38, child +0x44
uint32_t BonusVehiclesMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00829AB8, 0x34, false, {{0x38, false}, {0x44, false}}); }

// panel +0x34, child +0x38, child +0x6C, child +0x70
uint32_t BonusCharactersMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00829728, 0x34, false, {{0x38, false}, {0x6C, false}, {0x70, false}}); }

}  // namespace decomp

// the destructors: the menu in eax
DECOMP_FUNC(000125B0) {
    ctx.eax = decomp::SinglePlayerMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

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

DECOMP_FUNC(00012B80) {
    ctx.eax = decomp::PauseMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00012C00) {
    ctx.eax = decomp::AdvancedOptionsMenu_Dtor(ctx.eax);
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

DECOMP_FUNC(00012EA0) {
    ctx.eax = decomp::DifficultyMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00012F80) {
    ctx.eax = decomp::BonusMaterialsMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00013050) {
    ctx.eax = decomp::BonusWeaponsMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00013290) {
    ctx.eax = decomp::ProfileMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00013330) {
    ctx.eax = decomp::MissionSuccessFailMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000133D0) {
    ctx.eax = decomp::AutosaveMenu_Dtor(ctx.eax);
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

DECOMP_FUNC(00223E10) {
    ctx.eax = decomp::InGameLiveOptionsMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00330980) {
    ctx.eax = decomp::CreateProfileMenu_Dtor(ctx.eax);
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

// the deleting destructors: the menu in ecx, the flags on the stack (ret 4); they return the menu
DECOMP_FUNC(00012620) {
    const uint32_t menu = ctx.ecx;
    decomp::SinglePlayerMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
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

DECOMP_FUNC(00012BE0) {
    const uint32_t menu = ctx.ecx;
    decomp::PauseMenu_Dtor(menu);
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

DECOMP_FUNC(00012F60) {
    const uint32_t menu = ctx.ecx;
    decomp::DifficultyMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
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

DECOMP_FUNC(00013310) {
    const uint32_t menu = ctx.ecx;
    decomp::ProfileMenu_Dtor(menu);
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

DECOMP_FUNC(00013440) {
    const uint32_t menu = ctx.ecx;
    decomp::AutosaveMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000134C0) {
    const uint32_t menu = ctx.ecx;
    decomp::ChapterMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00013560) {
    const uint32_t menu = ctx.ecx;
    decomp::SpecialMaterialsMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00013650) {
    const uint32_t menu = ctx.ecx;
    decomp::SpecialConceptMenu_Dtor(menu);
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

DECOMP_FUNC(00013820) {
    const uint32_t menu = ctx.ecx;
    decomp::CreateProfileMenu_Dtor(menu);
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
