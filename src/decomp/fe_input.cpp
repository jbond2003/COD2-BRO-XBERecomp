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
#include "decomp/decomp.h"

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
constexpr uint32_t X86Context::*kEbx = &X86Context::ebx;
constexpr uint32_t X86Context::*kEsi = &X86Context::esi;
constexpr uint32_t X86Context::*kEdi = &X86Context::edi;

// a method of a UI object by its vtable slot (thiscall), the vtable in eax (or in edx, eax then as given)
uint32_t Method(uint32_t object, uint32_t slot, std::initializer_list<uint32_t> args = {}) {
    const uint32_t vtable = at<uint32_t>(object, 0);
    return CallRegs(at<uint32_t>(vtable, slot), {{kEcx, object}, {kEax, vtable}}, args);
}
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
uint32_t SetHelp(uint32_t menu, uint32_t text) { return Method(at<uint32_t>(menu, 0x38), 0x6C, {text}); }

// the help bar's offset set (its vtable +0x70: x, y), the vtable in edx, eax as given
uint32_t SetHelpOffset(uint32_t menu, uint32_t x, uint32_t eax) {
    return MethodEdx(at<uint32_t>(menu, 0x38), 0x70, eax, {x, 0});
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
    uint32_t eax = Method(menu, slot);
    if (Selected(menu) != old) eax = Helper(load, menu);
    return eax;
}

// the pause and advanced options lists wrap: moving down from the last item (or up from the first) selects the first
// (or the last) one and refreshes the screen; then (when given) a helper taking the menu in esi
uint32_t MoveWrapping(uint32_t menu, uint32_t slot, int32_t from, uint32_t to, uint32_t then = 0) {
    Pushed esi(t_ctx->esi);
    Pushed edi(t_ctx->edi);
    const int32_t old = Selected(menu);
    uint32_t eax = Method(menu, slot);
    if (old == from) {
        eax = MethodEdx(menu, 0x88, eax, {to, 1});
        eax = Method(menu, 0x10);
    }
    if (then) eax = HelperEsi(then, menu, eax);
    return eax;
}

// the gameplay screen moved up or down, its option texts refreshed (0x30e390, the menu in ebx)
uint32_t GameplayMenu_Move(uint32_t menu, uint32_t slot) {
    Pushed ebx(t_ctx->ebx);
    const uint32_t eax = Method(menu, slot);
    return CallRegs(0x0030E390, {{kEbx, menu}, {kEax, eax}}, {});
}

// the controller screen moved up or down, its label colors refreshed (ControllerConfigMenu_UpdateLabelColors)
uint32_t ControllerConfigMenu_Move(uint32_t menu, uint32_t slot) {
    Pushed esi(t_ctx->esi);
    const uint32_t eax = Method(menu, slot);
    return HelperEsi(0x0030E080, menu, eax);
}

// the special materials' third row (+0x22 == 2) pages its picture (+0x48, 0 to 2), loaded again and refreshed
uint32_t SpecialMaterialsMenu_Page(uint32_t menu, int32_t step, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    if (at<int16_t>(menu, 0x22) != 2) return eax;
    eax = at<uint32_t>(menu, 0x48);
    if (step > 0 ? int32_t(eax) >= 2 : int32_t(eax) <= 0) return eax;
    at<uint32_t>(menu, 0x48) = eax + uint32_t(step);
    Helper(0x0031A900, menu);  // FE_BonusCEMainLoadImage
    return Method(menu, 0x10);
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
    eax = Method(menu, slot);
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
uint32_t SelectFirst(uint32_t menu, uint32_t eax) { return MethodEdx(menu, 0x88, eax, {0, 1}); }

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

// the special concept's picture dropped (texture +0x4c cleared, file +0x44, buffer +0x48)
uint32_t FE_BonusCEReleaseImage(uint32_t menu) {
    Pushed edi(t_ctx->edi);
    return ReleaseImage(menu, 0x4C, 0x44, 0x48, true);
}

// the bonus materials' picture dropped (texture +0x90 left as it is, file +0x88, buffer +0x8c)
uint32_t FE_BonusMainReleaseImage(uint32_t menu) { return ReleaseImage(menu, 0x90, 0x88, 0x8C, false); }

uint32_t GameplayMenu_OnUp(uint32_t menu) { return GameplayMenu_Move(menu, 0xB0); }
uint32_t GameplayMenu_OnDown(uint32_t menu) { return GameplayMenu_Move(menu, 0xB4); }
uint32_t ControllerConfigMenu_OnUp(uint32_t menu) { return ControllerConfigMenu_Move(menu, 0xB0); }
uint32_t ControllerConfigMenu_OnDown(uint32_t menu) { return ControllerConfigMenu_Move(menu, 0xB4); }

// the special materials' list moved, the main picture loaded again (FE_BonusCEMainLoadImage) when it changed
uint32_t SpecialMaterialsMenu_OnUp(uint32_t menu) { return MoveThenLoad(menu, 0xB0, 0x0031A900); }
uint32_t SpecialMaterialsMenu_OnDown(uint32_t menu) { return MoveThenLoad(menu, 0xB4, 0x0031A900); }
uint32_t SpecialMaterialsMenu_OnLeft(uint32_t menu, uint32_t eax) { return SpecialMaterialsMenu_Page(menu, -1, eax); }
uint32_t SpecialMaterialsMenu_OnRight(uint32_t menu, uint32_t eax) { return SpecialMaterialsMenu_Page(menu, 1, eax); }

// leaving the special materials: their picture dropped (texture +0x64 kept, file +0x5c, buffer +0x60)
uint32_t SpecialMaterialsMenu_OnLeave(uint32_t menu) {
    Pushed esi(t_ctx->esi);
    return ReleaseImage(menu, 0x64, 0x5C, 0x60, false);
}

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
    Method(menu, 0x10);
    return Helper(0x0031D9D0, menu);
}

// ... and forward, below the count (+0x78): the pages looked at counted, +0x61 whether more are left to see
uint32_t BonusMaterialsMenu_OnRight(uint32_t menu, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    if (at<int16_t>(menu, 0x22) != 1) return eax;
    eax = at<uint32_t>(menu, 0x7C) + 1;
    if (int32_t(eax) >= int32_t(at<uint32_t>(menu, 0x78))) return eax;
    at<uint32_t>(menu, 0x7C) = eax;
    Method(menu, 0x10);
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
    uint32_t eax = Method(menu, 0xB4);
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
    return Method(menu, 0x88, {0, 1});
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
    uint32_t eax = Method(title_global<uint32_t>(0x0095F478), 0x88, {0x3F800000});
    eax = MethodEdx(at<uint32_t>(title_global<uint32_t>(0x0095F8F8), 0x1C), 0x6C, eax, {0x0082CAA4});
    FE_BonusVehicleReleaseImage(menu);
    eax = Method(menu, 0x88, {0, 1});
    eax = WithAl(eax, at<uint8_t>(menu, 0x88));
    if (!(eax & 0xFF)) return eax;
    MethodEdx(at<uint32_t>(menu, 0x38), 0x6C, eax, {kHelpBack});
    Method(at<uint32_t>(menu, 0x38), 0x70, {0, 0});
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
        eax = MethodEdx(menu, 0x88, at<uint32_t>(menu, 0), {0, 1});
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
    uint32_t eax = Method(menu, 0x88, {0, 1});
    eax = WithAl(eax, at<uint8_t>(menu, 0xAC));
    if (!(eax & 0xFF)) return eax;
    MethodEdx(at<uint32_t>(menu, 0x38), 0x6C, eax, {kHelpBack});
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
        eax = Method(menu, 0x88, {0, 1});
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
    uint32_t eax = Method(menu, 0x88, {0, 1});
    eax = WithAl(eax, at<uint8_t>(menu, 0xC0));
    if (!(eax & 0xFF)) return eax;
    MethodEdx(at<uint32_t>(menu, 0x38), 0x6C, eax, {kHelpBack});
    Method(at<uint32_t>(menu, 0x38), 0x70, {0, 0});
    at<uint8_t>(menu, 0xC0) = 0;
    FE_BonusConceptReleaseImage(menu);
    return Helper(0x0031B730, menu);
}

// the special concept art moved up or down unless a picture is shown; a newly selected category starts at page 1
// (+0x130, one per category), the picture loaded (FE_BonusCELoadImage)
uint32_t SpecialConceptMenu_Move(uint32_t menu, uint32_t slot, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    eax = WithAl(eax, at<uint8_t>(menu, 0x40));
    if (eax & 0xFF) return eax;
    {
        Pushed edi(t_ctx->edi);
        const int32_t old = Selected(menu);
        Method(menu, slot);
        eax = uint32_t(Selected(menu));
        if (int32_t(eax) == old) return eax;
    }
    const uint32_t page = menu + 0x130 + eax * 4;
    if (at<uint32_t>(page, 0) == 0) at<uint32_t>(page, 0) = 1;
    return Helper(0x0031A490, menu);
}

uint32_t SpecialConceptMenu_OnUp(uint32_t menu, uint32_t eax) { return SpecialConceptMenu_Move(menu, 0xB0, eax); }
uint32_t SpecialConceptMenu_OnDown(uint32_t menu, uint32_t eax) { return SpecialConceptMenu_Move(menu, 0xB4, eax); }

// right: the category's page forward (0x31a390, eax 1, ecx the menu), the picture loaded
uint32_t SpecialConceptMenu_OnRight(uint32_t menu, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    eax = WithAl(eax, at<uint8_t>(menu, 0x40));
    if (eax & 0xFF) return eax;
    CallRegs(0x0031A390, {{kEax, 1}, {kEcx, menu}, {kEsi, menu}}, {});
    return Helper(0x0031A490, menu);
}

// left: the category's page back by one, not below 1 (refreshed when it moved), the picture loaded
uint32_t SpecialConceptMenu_OnLeft(uint32_t menu, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    eax = WithAl(eax, at<uint8_t>(menu, 0x40));
    if (eax & 0xFF) return eax;
    const uint32_t page = menu + 0x130 + uint32_t(Selected(menu)) * 4;
    if (int32_t(at<uint32_t>(page, 0)) > 1) {
        at<uint32_t>(page, 0) -= 1;
        MethodEdx(menu, 0x10, page);
    }
    return Helper(0x0031A490, menu);
}

// A: the picture shown (flag +0x40, FE_BonusCELoadImage)
uint32_t SpecialConceptMenu_OnA(uint32_t menu) { return BonusMenu_ShowPicture(menu, 0x40, false, 0x0031A490); }

// leaving the special concept art: the picture dropped (texture +0x4c cleared, file +0x44, buffer +0x48), the first
// item selected
uint32_t SpecialConceptMenu_OnLeave(uint32_t menu) {
    Pushed esi(t_ctx->esi);
    ReleaseImage(menu, 0x4C, 0x44, 0x48, true);
    return Method(menu, 0x88, {0, 1});
}

// the special concept art shown again: the first item selected at page 1, no picture, the category texts
// (FE_BonusArtCategoryLabel, the menu in esi) and the picture loaded, the selection restored
uint32_t SpecialConceptMenu_RestoreSelection(uint32_t menu) {
    uint32_t eax;
    {
        Pushed esi(t_ctx->esi);
        const uint32_t vtable = at<uint32_t>(menu, 0);
        at<int16_t>(menu, 0x22) = 0;
        at<uint32_t>(menu, 0x130) = 1;
        eax = CallRegs(at<uint32_t>(vtable, 0x88), {{kEcx, menu}, {kEax, vtable}}, {0, 1});
        at<uint8_t>(menu, 0x40) = 0;
        eax = HelperEsi(0x0030C070, menu, eax);
        eax = Helper(0x0031A490, menu);
    }
    return CallRegs(kRestoreSelection, {{kEcx, menu}, {kEsi, menu}, {kEax, eax}}, {});
}

// the pause menu wraps between its first and fifth items
uint32_t PauseMenu_OnDown(uint32_t menu) { return MoveWrapping(menu, 0xB4, 4, 0); }
uint32_t PauseMenu_OnUp(uint32_t menu) { return MoveWrapping(menu, 0xB0, 0, 4); }

// the advanced options wrap between their first and twelfth items, then their values are shown (0x30e4c0, esi)
uint32_t AdvancedOptionsMenu_OnDown(uint32_t menu) { return MoveWrapping(menu, 0xB4, 0x0B, 0, 0x0030E4C0); }
uint32_t AdvancedOptionsMenu_OnUp(uint32_t menu) { return MoveWrapping(menu, 0xB0, 0, 0x0B, 0x0030E4C0); }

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

}  // namespace decomp

// the release helpers: the menu in esi
DECOMP_FUNC(0030DB00) {
    ctx.eax = decomp::FE_BonusVehicleReleaseImage(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0030DAA0) {
    ctx.eax = decomp::FE_BonusConceptReleaseImage(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0030DB60) {
    ctx.eax = decomp::FE_BonusWeaponReleaseImage(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0030C010) {
    ctx.eax = decomp::FE_BonusCEReleaseImage(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0030DCC0) {
    ctx.eax = decomp::FE_BonusMainReleaseImage(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the handlers: the menu in ecx, one stack argument not read (ret 4)
#define FE_HANDLER(addr, call)       \
    DECOMP_FUNC(addr) {              \
        ctx.eax = decomp::call;      \
        ctx.esp += 4 + 4;            \
    }

FE_HANDLER(000126B0, GameplayMenu_OnUp(ctx.ecx))
FE_HANDLER(000126D0, GameplayMenu_OnDown(ctx.ecx))
FE_HANDLER(000127C0, ControllerConfigMenu_OnUp(ctx.ecx))
FE_HANDLER(000127E0, ControllerConfigMenu_OnDown(ctx.ecx))
FE_HANDLER(0031AAB0, SpecialMaterialsMenu_OnUp(ctx.ecx))
FE_HANDLER(0031AA80, SpecialMaterialsMenu_OnDown(ctx.ecx))
FE_HANDLER(0031AA50, SpecialMaterialsMenu_OnLeft(ctx.ecx, ctx.eax))
FE_HANDLER(0031AA20, SpecialMaterialsMenu_OnRight(ctx.ecx, ctx.eax))
FE_HANDLER(00312340, SpecialMaterialsMenu_OnLeave(ctx.ecx))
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
FE_HANDLER(0031A800, SpecialConceptMenu_OnUp(ctx.ecx, ctx.eax))
FE_HANDLER(0031A7B0, SpecialConceptMenu_OnDown(ctx.ecx, ctx.eax))
FE_HANDLER(0031A770, SpecialConceptMenu_OnLeft(ctx.ecx, ctx.eax))
FE_HANDLER(0031A750, SpecialConceptMenu_OnRight(ctx.ecx, ctx.eax))
FE_HANDLER(00013630, SpecialConceptMenu_OnA(ctx.ecx))
FE_HANDLER(003122E0, SpecialConceptMenu_OnLeave(ctx.ecx))
FE_HANDLER(00313C80, PauseMenu_OnDown(ctx.ecx))
FE_HANDLER(00313CB0, PauseMenu_OnUp(ctx.ecx))
FE_HANDLER(00313BC0, AdvancedOptionsMenu_OnDown(ctx.ecx))
FE_HANDLER(00313C00, AdvancedOptionsMenu_OnUp(ctx.ecx))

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

DECOMP_FUNC(0031A8C0) {
    ctx.eax = decomp::SpecialConceptMenu_RestoreSelection(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00329C50) {
    ctx.eax = decomp::AdvancedOptionsMenu_RestoreSelection(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// The bonus concept and vehicle lists moved up or down, and the profile name keyboard's moves.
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
    Method(menu, slot);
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
        Method(menu, slot);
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
}  // namespace decomp

FE_HANDLER(0031B9B0, BonusConceptsMenu_Move(ctx.ecx, 0xB4, ctx.eax))
FE_HANDLER(0031BA20, BonusConceptsMenu_Move(ctx.ecx, 0xB0, ctx.eax))
FE_HANDLER(0031C2C0, BonusVehiclesMenu_Move(ctx.ecx, 0xB4, ctx.eax))
FE_HANDLER(0031C380, BonusVehiclesMenu_Move(ctx.ecx, 0xB0, ctx.eax))

// the keyboard's moves: thiscall, the menu in ecx, no stack argument
#define FE_KEYBOARD(addr, call)  \
    DECOMP_FUNC(addr) {          \
        ctx.eax = decomp::call;  \
        decomp::ReturnCdecl(ctx); \
    }

FE_KEYBOARD(0031B580, CreateProfileMenu_MoveUp(ctx.ecx, ctx.eax))
FE_KEYBOARD(0031B4B0, CreateProfileMenu_MoveDown(ctx.ecx, ctx.eax))
FE_KEYBOARD(0031B3D0, CreateProfileMenu_MoveLeft(ctx.ecx, ctx.eax))
FE_KEYBOARD(0031B310, CreateProfileMenu_MoveRight(ctx.ecx, ctx.eax))
