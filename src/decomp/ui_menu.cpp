// The front end's menus, dialogs and screen managers: their destructors, updates and small helpers, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The menus are C++ objects of the game (thiscall: the object in ecx, some of the game's own helpers take it in eax or
// esi). A UIMenu: +0 the vtable, +4 its items (an array of pointers), +0x22 the selected item (a short), +0x26 the
// item count (a short), +0x2c the handle of its select sound. A screen manager: +4 its screens, +0xc the active one,
// +0x14 their count. Slot 0 of every vtable is the deleting destructor (flags on the stack, bit 0 frees).
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kFree = 0x000428D0;             // Z_Free (cdecl)
constexpr uint32_t kAlignedFree = 0x000939B0;      // Mem_AlignedFree (cdecl)
constexpr uint32_t kStringRelease = 0x0011D640;    // ScriptString_Release (thiscall: ecx the string)
constexpr uint32_t kStopChannel = 0x002C3400;      // S_StopChannel (edi the channel)
constexpr uint32_t kPtrVectorResize = 0x00013970;  // a pointer vector resized (esi the vector, ebx the size)
constexpr uint32_t kLayoutButtons = 0x0031F4B0;    // Dialog_LayoutButtons (al the flag, edi the dialog)
constexpr uint32_t kStrncpy = 0x001EED80;          // _strncpy (cdecl)
constexpr uint32_t kFindFont = 0x0030F2B0;         // R_FindFont (eax the name; the flag on the stack, ret 4)
constexpr uint32_t kFixedString = 0x00011060;     // a fixed (hashed) string made from a name (thiscall, ret 4)
constexpr uint32_t kFindTexture = 0x00063530;     // nglFindTexture (cdecl)
constexpr uint32_t kFindFontAddRef = 0x000658C0;  // nglFindFontAddRef (cdecl)
constexpr uint32_t kStickHeld = 0x0030EA00;        // whether the active pad points in a UI direction bit (cdecl)

constexpr uint32_t kMenuVtable = 0x0082A628;      // UIMenu
constexpr uint32_t kMenuItemVtable = 0x008290C8;  // UIMenuItem
constexpr uint32_t kOptionVtable = 0x00829680;    // UIOptionItem
constexpr uint32_t kScreenMgrVtable = 0x0082A5F8; // UIScreenMgr

// the game's stack depth for the life of the scope with one register pushed there, as the game's push does, so that
// the calls made meanwhile run as deep as the game's own (some callees keep stack addresses)
struct Pushed {
    uint32_t saved;
    explicit Pushed(uint32_t value) : saved(t_ctx->esp) {
        t_ctx->esp -= 4;
        kernel::W32(t_ctx->esp, value);
    }
    ~Pushed() { t_ctx->esp = saved; }
};

// a menu's item i (+4)
uint32_t MenuItem(uint32_t menu, int32_t i) { return at<uint32_t>(at<uint32_t>(menu, 4), uint32_t(i) * 4); }

// the font index of a name, through a 31-character copy of it on the stack; 8 when there is none
uint32_t FontIndex(uint32_t name) {
    GuestArray<uint8_t, 0x20> copy({});
    Call(kStrncpy, {copy.addr(), name, 0x1F});
    at<uint8_t>(copy.addr(), 0x1F) = 0;
    return CallEax(kFindFont, copy.addr(), {1});
}

// a method of a game object by its vtable slot (thiscall: the object in ecx)
uint32_t VCall(uint32_t object, uint32_t slot, std::initializer_list<uint32_t> args = {}) {
    return CallReg(&X86Context::ecx, object, at<uint32_t>(at<uint32_t>(object, 0), slot), args);
}

// the same with eax as the game's code leaves it at the call (some of these methods hand back eax with only al set)
uint32_t VCallEax(uint32_t object, uint32_t slot, uint32_t eax, std::initializer_list<uint32_t> args = {}) {
    return CallRegs(at<uint32_t>(at<uint32_t>(object, 0), slot), {{&X86Context::ecx, object}, {&X86Context::eax, eax}}, args);
}

// an object's deleting destructor (vtable slot 0) with flags 1: destroyed and freed
uint32_t Delete(uint32_t object) { return VCall(object, 0, {1}); }

// the sound table's channel of a handle (0x962860: {channel, generation} per slot), 0 when the handle is stale
uint32_t LiveChannel(uint32_t handle) {
    const uint32_t slot = handle & 0xFFF;
    if (slot >= 0x200 || (handle >> 12) != title_global<uint32_t>(0x00962864 + slot * 8)) return 0;
    return title_global<uint32_t>(0x00962860 + slot * 8);
}

}  // namespace

// a panel's elements deleted: its pictures (a vector at +0, count +8) and texts (a vector at +0xc, count +0x14), each
// vector then cut to 0; the panel in eax; eax the last resize's
uint32_t Panel_FreeElements(uint32_t panel) {
    for (int32_t i = 0; i < at<int32_t>(panel, 8); i++)
        if (const uint32_t picture = at<uint32_t>(at<uint32_t>(panel, 0), uint32_t(i) * 4)) Delete(picture);
    CallRegs(kPtrVectorResize, {{&X86Context::esi, panel}, {&X86Context::ebx, 0}}, {});
    for (int32_t i = 0; i < at<int32_t>(panel, 0x14); i++)
        if (const uint32_t text = at<uint32_t>(at<uint32_t>(panel, 0xC), uint32_t(i) * 4)) Delete(text);
    return CallRegs(kPtrVectorResize, {{&X86Context::esi, panel + 0xC}, {&X86Context::ebx, 0}}, {});
}

// a panel's elements deleted and both vectors' storage freed (+0xc, then +0); eax the last free's, or 0
uint32_t Panel_Clear(uint32_t panel) {
    Panel_FreeElements(panel);
    uint32_t eax = at<uint32_t>(panel, 0xC);
    if (eax) {
        Call(kAlignedFree, {eax});
        at<uint32_t>(panel, 0xC) = 0;
    }
    eax = at<uint32_t>(panel, 0);
    if (eax) {
        eax = Call(kAlignedFree, {eax});
        at<uint32_t>(panel, 0) = 0;
    }
    return eax;
}

// a menu's panel (when it has one) cleared and freed, as the menus' destructors do it inline
uint32_t Panel_Delete(uint32_t panel) {
    Panel_Clear(panel);
    return Call(kFree, {panel});
}

// Panel's deleting destructor (the panel in esi): cleared, freed with flags bit 0; returns the panel
uint32_t Panel_DeletingDtor(uint32_t panel, uint32_t flags) {
    Panel_Clear(panel);
    if (flags & 1) Call(kFree, {panel});
    return panel;
}

// a menu's items deleted and their array freed (+4, count +0x26), its select sound (+0x2c) stopped while it plays,
// then the three cleared; the menu in esi. eax: the stop's result, else the sound's slot
uint32_t UIMenu_FreeItems(uint32_t menu) {
    for (int32_t i = 0; i < at<int16_t>(menu, 0x26); i++) {
        if (const uint32_t item = at<uint32_t>(at<uint32_t>(menu, 4), uint32_t(i) * 4)) Delete(item);
        at<uint32_t>(at<uint32_t>(menu, 4), uint32_t(i) * 4) = 0;
    }
    Call(kFree, {at<uint32_t>(menu, 4)});
    const uint32_t handle = at<uint32_t>(menu, 0x2C);
    uint32_t eax = handle & 0xFFF;
    if (const uint32_t channel = LiveChannel(handle)) eax = CallReg(&X86Context::edi, channel, kStopChannel, {});
    at<uint32_t>(menu, 0x2C) = 0;
    at<uint32_t>(menu, 4) = 0;
    at<int16_t>(menu, 0x26) = 0;
    return eax;
}

// UIMenu's destructor
uint32_t UIMenu_Dtor(uint32_t menu) {
    at<uint32_t>(menu, 0) = kMenuVtable;
    return UIMenu_FreeItems(menu);
}

uint32_t UIMenu_DeletingDtor(uint32_t menu, uint32_t flags) {
    UIMenu_Dtor(menu);
    if (flags & 1) Call(kFree, {menu});
    return menu;
}

// a dialog: its two strings (+0x50, +0x4c) released, then a menu's destruction
uint32_t UIDialog_DeletingDtor(uint32_t dialog, uint32_t flags) {
    at<uint32_t>(dialog, 0) = 0x00829D48;
    CallReg(&X86Context::ecx, dialog + 0x50, kStringRelease, {});
    CallReg(&X86Context::ecx, dialog + 0x4C, kStringRelease, {});
    UIMenu_Dtor(dialog);
    if (flags & 1) Call(kFree, {dialog});
    return dialog;
}

// a menu item: its sub-element (+0x10) deleted when it owns it (+0x17)
uint32_t UIMenuItem_DeletingDtor(uint32_t item, uint32_t flags) {
    at<uint32_t>(item, 0) = kMenuItemVtable;
    if (at<uint8_t>(item, 0x17) && at<uint32_t>(item, 0x10)) Delete(at<uint32_t>(item, 0x10));
    if (flags & 1) Call(kFree, {item});
    return item;
}

// an option item (stdcall): its choice strings released (an array at +0x20, its count in the word before it, from the
// last) and the array freed, its sound (+0x24) stopped while it plays, then a menu item's destruction. eax: the
// sub-element's delete, else the sound's result with its low byte the owns flag (+0x17). The delete is the game's tail
// jump, which first writes its flags 1 over the item's own argument slot (arg_slot, when the caller passed one there)
uint32_t UIOptionItem_Dtor(uint32_t item, uint32_t arg_slot) {
    at<uint32_t>(item, 0) = kOptionVtable;
    if (const uint32_t strings = at<uint32_t>(item, 0x20)) {
        const int32_t count = at<int32_t>(strings, uint32_t(-4));
        for (int32_t i = count - 1; i >= 0; i--) CallReg(&X86Context::ecx, strings + uint32_t(i) * 4, kStringRelease, {});
        Call(kFree, {strings - 4});
    }
    const uint32_t handle = at<uint32_t>(item, 0x24);
    uint32_t eax = handle & 0xFFF;
    if (const uint32_t channel = LiveChannel(handle)) eax = CallReg(&X86Context::edi, channel, kStopChannel, {});
    const uint8_t owns = at<uint8_t>(item, 0x17);
    eax = (eax & ~0xFFu) | owns;
    at<uint32_t>(item, 0) = kMenuItemVtable;
    if (owns && at<uint32_t>(item, 0x10)) {
        if (arg_slot) kernel::W32(arg_slot, 1);
        eax = Delete(at<uint32_t>(item, 0x10));
    }
    return eax;
}

uint32_t UIOptionItem_DeletingDtor(uint32_t item, uint32_t flags) {
    UIOptionItem_Dtor(item, 0);
    if (flags & 1) Call(kFree, {item});
    return item;
}

// a screen manager: its screens deleted (all but slot 0x10) and their array freed
uint32_t UIScreenMgr_Dtor(uint32_t mgr) {
    at<uint32_t>(mgr, 0) = kScreenMgrVtable;
    for (int32_t i = 0; i < at<int32_t>(mgr, 0x14); i++) {
        if (i == 0x10) continue;
        if (const uint32_t screen = at<uint32_t>(at<uint32_t>(mgr, 4), uint32_t(i) * 4)) Delete(screen);
    }
    return Call(kFree, {at<uint32_t>(mgr, 4)});
}

uint32_t UIScreenMgr_DeletingDtor(uint32_t mgr, uint32_t flags) {
    UIScreenMgr_Dtor(mgr);
    if (flags & 1) Call(kFree, {mgr});
    return mgr;
}

// the in-game screens: a screen manager with its own vtable
uint32_t InGameScreens_DeletingDtor(uint32_t mgr, uint32_t flags) {
    at<uint32_t>(mgr, 0) = 0x008286CC;
    UIScreenMgr_Dtor(mgr);
    if (flags & 1) Call(kFree, {mgr});
    return mgr;
}

// the root menu: its panel (+0x34) and its child (+0x38) deleted, then a menu's destruction; the menu in eax
uint32_t UIRootMenu_Dtor(uint32_t menu) {
    at<uint32_t>(menu, 0) = 0x00829280;
    if (const uint32_t panel = at<uint32_t>(menu, 0x34)) Panel_Delete(panel);
    if (const uint32_t child = at<uint32_t>(menu, 0x38)) Delete(child);
    return UIMenu_Dtor(menu);
}

uint32_t UIRootMenu_DeletingDtor(uint32_t menu, uint32_t flags) {
    UIRootMenu_Dtor(menu);
    if (flags & 1) Call(kFree, {menu});
    return menu;
}

// the title menu: its panel (+0x34) deleted, then a menu's destruction; the menu in eax
uint32_t TitleMenu_Dtor(uint32_t menu) {
    at<uint32_t>(menu, 0) = 0x008297F0;
    if (const uint32_t panel = at<uint32_t>(menu, 0x34)) Panel_Delete(panel);
    return UIMenu_Dtor(menu);
}

uint32_t TitleMenu_DeletingDtor(uint32_t menu, uint32_t flags) {
    TitleMenu_Dtor(menu);
    if (flags & 1) Call(kFree, {menu});
    return menu;
}

// the main menu: its panel (+0x38) and its child (+0x34) deleted, then a menu's destruction; the menu in eax
uint32_t MainMenu_Dtor(uint32_t menu) {
    at<uint32_t>(menu, 0) = 0x00829B80;
    if (const uint32_t panel = at<uint32_t>(menu, 0x38)) Panel_Delete(panel);
    if (const uint32_t child = at<uint32_t>(menu, 0x34)) Delete(child);
    return UIMenu_Dtor(menu);
}

uint32_t MainMenu_DeletingDtor(uint32_t menu, uint32_t flags) {
    MainMenu_Dtor(menu);
    if (flags & 1) Call(kFree, {menu});
    return menu;
}

// the UI root: its six screen managers deleted (+0x28, +0x2c, +0x30, +0x20, +0x24, +0x34); eax the last delete's, else
// the caller's
uint32_t UIRoot_Dtor(uint32_t root, uint32_t eax) {
    at<uint32_t>(root, 0) = 0x0082A5F4;
    for (uint32_t offset : {0x28u, 0x2Cu, 0x30u, 0x20u, 0x24u, 0x34u})
        if (const uint32_t mgr = at<uint32_t>(root, offset)) eax = Delete(mgr);
    return eax;
}

uint32_t UIRoot_DeletingDtor(uint32_t root, uint32_t flags, uint32_t eax) {
    UIRoot_Dtor(root, eax);
    if (flags & 1) Call(kFree, {root});
    return root;
}

// the dialog manager's contents (the manager's data in edi): its six pictures and texts (+0x28, +0x2c, +0, +4, +8,
// +0xc) deleted, its panel (+0x30) deleted, then +0x24; eax the last call's, else the caller's
uint32_t DialogMgr_DestroyContents(uint32_t data, uint32_t eax) {
    for (uint32_t offset : {0x28u, 0x2Cu, 0u, 4u, 8u, 0xCu})
        if (const uint32_t element = at<uint32_t>(data, offset)) eax = Delete(element);
    if (const uint32_t panel = at<uint32_t>(data, 0x30)) eax = Panel_Delete(panel);
    if (const uint32_t element = at<uint32_t>(data, 0x24)) eax = Delete(element);
    return eax;
}

// the dialog manager: its contents (+0x1c) destroyed and freed, its two dialogs (+4) deleted, then a screen
// manager's destruction
uint32_t DialogMgr_Dtor(uint32_t mgr, uint32_t eax) {
    at<uint32_t>(mgr, 0) = 0x0082881C;
    if (const uint32_t data = at<uint32_t>(mgr, 0x1C)) {
        DialogMgr_DestroyContents(data, eax);
        Call(kFree, {data});
    }
    for (uint32_t i = 0; i < 2; i++)
        if (const uint32_t dialog = at<uint32_t>(at<uint32_t>(mgr, 4), i * 4)) Delete(dialog);
    return UIScreenMgr_Dtor(mgr);
}

uint32_t DialogMgr_DeletingDtor(uint32_t mgr, uint32_t flags, uint32_t eax) {
    DialogMgr_Dtor(mgr, eax);
    if (flags & 1) Call(kFree, {mgr});
    return mgr;
}

// the dialog manager's current dialog (+4, the second while +0xc is set): its default button (+0x22) set and its
// layout marked dirty (+0x5a); the manager in eax; returns the dialog
uint32_t UI_DialogSetDefaultButton(uint32_t mgr, uint16_t button) {
    const uint32_t dialog = at<uint32_t>(at<uint32_t>(mgr, 4), at<uint32_t>(mgr, 0xC) != 0 ? 4 : 0);
    at<uint16_t>(dialog, 0x22) = button;
    at<uint8_t>(dialog, 0x5A) = 1;
    return dialog;
}

// the current dialog's buttons laid out (Dialog_LayoutButtons: the flag in al, the dialog in edi); the manager in eax
uint32_t UI_DialogLayoutButtons(uint32_t mgr, uint8_t flag) {
    const uint32_t dialog = at<uint32_t>(at<uint32_t>(mgr, 4), at<uint32_t>(mgr, 0xC) != 0 ? 4 : 0);
    return CallRegs(kLayoutButtons, {{&X86Context::eax, (mgr & ~0xFFu) | flag}, {&X86Context::edi, dialog}}, {});
}

// a menu's selected item (+0x22) accepted: when the item does not take it itself (its vtable +0x24 returns 0), the
// menu's own accept (+0x38) with the index; eax the last call's, else the caller's
uint32_t UIMenu_OnAccept(uint32_t menu, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    const int16_t selected = at<int16_t>(menu, 0x22);
    if (selected < 0) return eax;
    eax = VCallEax(MenuItem(menu, selected), 0x24, uint32_t(int32_t(selected)));
    if (eax & 0xFF) return eax;
    return VCallEax(menu, 0x38, at<uint32_t>(menu, 0), {uint32_t(int32_t(selected))});
}

// the first item that does not refuse selection (vtable +0x24 returning 0 stops the walk) selected through the
// menu's +0x88 (index, 0); eax the last call's, the count, or the caller's
uint32_t UIMenu_SelectFirst(uint32_t menu, uint32_t eax) {
    int32_t i = 0;
    for (; i < at<int16_t>(menu, 0x26); i++) {
        eax = VCallEax(MenuItem(menu, i), 0x24, at<uint32_t>(menu, 4));
        if (!(eax & 0xFF)) break;
        eax = uint32_t(int32_t(at<int16_t>(menu, 0x26)));
    }
    if (i < at<int16_t>(menu, 0x26)) eax = VCallEax(menu, 0x88, eax, {uint32_t(i), 0});
    return eax;
}

// every item's layer set (vtable +0x60 with both arguments); eax the count, else the caller's
uint32_t UIMenu_SetItemsLayer(uint32_t menu, uint32_t a, uint32_t b, uint32_t eax) {
    for (int32_t i = 0; i < at<int16_t>(menu, 0x26); i++) {
        VCallEax(MenuItem(menu, i), 0x60, at<uint32_t>(menu, 4), {a, b});
        eax = uint32_t(int32_t(at<int16_t>(menu, 0x26)));
    }
    return eax;
}

// every item's scale set (vtable +0x5c); eax the count, else the caller's
uint32_t UIMenu_SetItemsScale(uint32_t menu, uint32_t scale, uint32_t eax) {
    for (int32_t i = 0; i < at<int16_t>(menu, 0x26); i++) {
        VCallEax(MenuItem(menu, i), 0x5C, at<uint32_t>(menu, 4), {scale});
        eax = uint32_t(int32_t(at<int16_t>(menu, 0x26)));
    }
    return eax;
}

// a screen manager's frame: the active screen's update (vtable +0x30, the argument passed on), then the manager's
// own (+0x14); the in-game screens' update is the same code
uint32_t UIScreenMgr_Update(uint32_t mgr, uint32_t arg) {
    const int32_t active = at<int32_t>(mgr, 0xC);
    uint32_t eax = uint32_t(active);
    if (active >= 0) {
        if (const uint32_t screen = at<uint32_t>(at<uint32_t>(mgr, 4), uint32_t(active) * 4))
            eax = VCallEax(screen, 0x30, arg, {arg});
    }
    return VCallEax(mgr, 0x14, eax);
}

// the manager's layout (vtable +0x18), then each screen's (+0x1c); eax the count
uint32_t UIScreenMgr_LayoutAll(uint32_t mgr) {
    VCallEax(mgr, 0x18, at<uint32_t>(mgr, 0));
    for (int32_t i = 0; i < at<int32_t>(mgr, 0x14); i++)
        VCallEax(at<uint32_t>(at<uint32_t>(mgr, 4), uint32_t(i) * 4), 0x1C, uint32_t(at<int32_t>(mgr, 0x14)));
    return uint32_t(at<int32_t>(mgr, 0x14));
}

// the stick's UI directions (bits 4 to 32) read into the manager's held bits (+0x18, a short); eax the last read's,
// or the last bit's mask
uint32_t UIScreenMgr_ReadStickDirections(uint32_t mgr) {
    uint32_t eax = 0;
    for (uint32_t bit = 4; bit <= 0x20; bit <<= 1) {
        eax = Call(kStickHeld, {bit});
        if (eax & 0xFF) {
            at<uint16_t>(mgr, 0x18) |= uint16_t(bit);
        } else {
            eax = ~bit;
            at<uint16_t>(mgr, 0x18) &= uint16_t(eax);
        }
    }
    return eax;
}

// a font table's entry for a name (eax) set to a font (esi): the font (+4, 4 bytes an entry) and whether it is
// loaded (+0x3c, a byte an entry); the table in edi. Returns the index (8: no such font, nothing set)
uint32_t UIFontTable_SetByName(uint32_t table, uint32_t name, uint32_t font) {
    const uint32_t index = FontIndex(name);
    if (index == 8) return index;
    at<uint32_t>(table, index * 4 + 4) = font;
    at<uint8_t>(table, index + 0x3C) = font != 0;
    return index;
}

// the same on the UI's own font table (ui_fonts 0x95f8d4, ui_fontLoaded 0x95f90c)
uint32_t UI_SetFontByName(uint32_t name, uint32_t font) {
    const uint32_t index = FontIndex(name);
    if (index == 8) return index;
    title_global<uint32_t>(0x0095F8D4 + index * 4) = font;
    title_global<uint8_t>(0x0095F90C + index) = font != 0;
    return index;
}

// a grid menu's move: the neighbour (a short at off of the selected item: +8 up, +0xa down, +0xc left, +0xe right),
// then, unless flag 3 of +0x2a is set, past every item whose vtable +0x24 says so (hidden) along the same direction
// until back at the selection (+0x22, then nothing done); a neighbour found is selected with sound (vtable +0x88,
// (index, 1)). eax the select's, else the selection or the flag byte shifted as the game's code leaves them
uint32_t UIGridMenu_Move(uint32_t menu, uint32_t off) {
    int32_t index = at<int16_t>(MenuItem(menu, at<int16_t>(menu, 0x22)), off);
    uint32_t eax = uint32_t(at<uint8_t>(menu, 0x2A)) >> 3;
    if (!(eax & 1)) {
        while (index >= 0) {
            if (!(VCallEax(MenuItem(menu, index), 0x24, eax) & 0xFF)) break;
            eax = uint32_t(int32_t(at<int16_t>(menu, 0x22)));
            if (index == int32_t(eax)) break;
            index = at<int16_t>(MenuItem(menu, index), off);
        }
        eax = uint32_t(int32_t(at<int16_t>(menu, 0x22)));
        if (index == int32_t(eax)) return eax;
    }
    if (index >= 0) eax = VCallEax(menu, 0x88, eax, {uint32_t(index), 1});
    return eax;
}

// the UI button of a pad bit (eax): 1 -> 15, 4 -> 3, 8 -> 1, 0x10 -> 0, 0x20 -> 2, 0x40 -> 5, 0x80 -> 6, 0x100 -> 4,
// 0x200 -> 7, 0x400 -> 9, 0x800 -> 8, 0x1000 -> 11, 0x2000 -> 10, anything else 14
uint32_t UIScreenMgr_PadBitToButton(int32_t bit) {
    switch (bit) {
        case 1: return 15;
        case 4: return 3;
        case 8: return 1;
        case 0x10: return 0;
        case 0x20: return 2;
        case 0x40: return 5;
        case 0x80: return 6;
        case 0x100: return 4;
        case 0x200: return 7;
        case 0x400: return 9;
        case 0x800: return 8;
        case 0x1000: return 11;
        case 0x2000: return 10;
        default: return 14;
    }
}

// a menu's selection set (ecx the menu, the index on the stack; the second argument is not read): unless the menu is
// locked (+0x30), every item (+4, count +0x26 a short) told whether it is the selected one (vtable +0x1c,
// (selected, 1)) and recoloured (+0x94), then the index stored (+0x22). eax the last recolour's, else the caller's
// with its low byte the lock
uint32_t UIMenu_SetSelection(uint32_t menu, int32_t index, uint32_t eax) {
    const uint8_t locked = at<uint8_t>(menu, 0x30);
    eax = (eax & ~0xFFu) | locked;
    if (locked) return eax;
    for (int16_t i = 0; i < at<int16_t>(menu, 0x26); i++) {
        VCallEax(MenuItem(menu, i), 0x1C, at<uint32_t>(menu, 4), {int32_t(i) == index ? 1u : 0u, 1});
        eax = VCallEax(MenuItem(menu, i), 0x94, at<uint32_t>(menu, 4));
    }
    at<int16_t>(menu, 0x22) = int16_t(index);
    return eax;
}

// a menu item made (the item in esi): UIMenuItem's vtable, its text (+0x10, edi) and menu (+4, ecx), the menu's flag
// from its vtable +0xa4 at +0x14, +0x15 and its hidden flag (+0x16) cleared, its four neighbours (+8 .. +0xe)
// -1; its text told (vtable +0x40, 1) when there is one, then its colour updated (+0x94), and whether it owns its
// text (+0x17) set. Returns the item
uint32_t UIMenuItem_Ctor(uint32_t item, uint32_t text, uint32_t menu, uint8_t owns) {
    at<uint32_t>(item, 0) = kMenuItemVtable;
    at<uint32_t>(item, 0x10) = text;
    at<uint32_t>(item, 4) = menu;
    const uint32_t flag = VCallEax(menu, 0xA4, at<uint32_t>(menu, 0));
    at<uint8_t>(item, 0x14) = uint8_t(flag);
    at<uint8_t>(item, 0x15) = 0;
    at<uint8_t>(item, 0x16) = 0;
    for (uint32_t d = 0; d < 4; d++) at<int16_t>(item, 8 + d * 2) = -1;
    if (text) VCallEax(text, 0x40, 0xFFFFFFFFu, {1});
    VCallEax(item, 0x94, at<uint32_t>(item, 0));
    at<uint8_t>(item, 0x17) = owns;
    return item;
}

// a button added to the dialog manager's (eax) current dialog (+4: the first, or the second when +0xc is set): the
// next button (the dialog's items at +4, the count so far +0x34) given its text (vtable +0x30) and shown (+0x20, 0),
// its callback stored (+0x38, 4 bytes a button), the count raised. eax the show's
uint32_t UI_DialogAddButton(uint32_t mgr, uint32_t text, uint32_t callback) {
    const uint32_t dialog = at<uint32_t>(at<uint32_t>(mgr, 4), at<uint32_t>(mgr, 0xC) != 0 ? 4 : 0);
    VCallEax(MenuItem(dialog, at<int32_t>(dialog, 0x34)), 0x30, text, {text});
    at<uint32_t>(dialog, 0x38 + at<uint32_t>(dialog, 0x34) * 4) = callback;
    const uint32_t eax = VCallEax(MenuItem(dialog, at<int32_t>(dialog, 0x34)), 0x20, at<uint32_t>(dialog, 0x34), {0});
    at<uint32_t>(dialog, 0x34) += 1;
    return eax;
}

// a font of the UI's font names (0x95f7e8, 32 bytes a name; the index in edi) loaded into a font table (+4, 4 bytes
// a font): the name hashed into a fixed string in the game's frame (0x20 below the return address), its texture
// looked up (nglFindTexture), then hashed again and the font found with a reference (nglFindFontAddRef); the calls
// at the game's depth. eax the font
uint32_t UIFontTable_AcquireFont(uint32_t index, uint32_t table) {
    X86Context& ctx = *t_ctx;
    const uint32_t name = 0x0095F7E8 + index * 32;
    const uint32_t entry = ctx.esp, fixed = entry - 0x20;
    ctx.esp = entry - 0x24;
    CallReg(&X86Context::ecx, fixed, kFixedString, {name});
    Call(kFindTexture, {fixed});
    CallReg(&X86Context::ecx, fixed, kFixedString, {name});
    const uint32_t font = Call(kFindFontAddRef, {fixed});
    ctx.esp = entry;
    at<uint32_t>(table, index * 4 + 4) = font;
    return font;
}

}  // namespace decomp

// the panel in eax
DECOMP_FUNC(00316620) {
    ctx.eax = decomp::Panel_FreeElements(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the panel in esi, the flags on the stack (ret 4)
DECOMP_FUNC(000121D0) {
    ctx.eax = decomp::Panel_DeletingDtor(ctx.esi, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the menu in esi
DECOMP_FUNC(0032EA00) {
    ctx.eax = decomp::UIMenu_FreeItems(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0032EAB0) {
    ctx.eax = decomp::UIMenu_Dtor(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the deleting destructors: the object in ecx, the flags on the stack (ret 4); they return the object
DECOMP_FUNC(00013690) {
    ctx.eax = decomp::UIMenu_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000122E0) {
    ctx.eax = decomp::UIDialog_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00011E70) {
    ctx.eax = decomp::UIMenuItem_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// stdcall: the item on the stack (ret 4)
DECOMP_FUNC(0032E5E0) {
    ctx.eax = decomp::UIOptionItem_Dtor(decomp::Arg(ctx, 0), ctx.esp + 4);
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000136C0) {
    ctx.eax = decomp::UIOptionItem_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00314790) {
    ctx.eax = decomp::UIScreenMgr_Dtor(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00011F90) {
    ctx.eax = decomp::UIScreenMgr_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000122B0) {
    ctx.eax = decomp::InGameScreens_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the menu in eax
DECOMP_FUNC(00012140) {
    ctx.eax = decomp::UIRootMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000121B0) {
    ctx.eax = decomp::UIRootMenu_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the menu in eax
DECOMP_FUNC(00012220) {
    ctx.eax = decomp::TitleMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00012290) {
    ctx.eax = decomp::TitleMenu_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the menu in eax
DECOMP_FUNC(00012520) {
    ctx.eax = decomp::MainMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00012590) {
    ctx.eax = decomp::MainMenu_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0030F470) {
    ctx.eax = decomp::UIRoot_Dtor(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00013670) {
    ctx.eax = decomp::UIRoot_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), ctx.eax);
    ctx.esp += 4 + 4;
}

// the manager's data in edi
DECOMP_FUNC(0032A5C0) {
    ctx.eax = decomp::DialogMgr_DestroyContents(ctx.edi, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0032DF40) {
    ctx.eax = decomp::DialogMgr_Dtor(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000137A0) {
    ctx.eax = decomp::DialogMgr_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), ctx.eax);
    ctx.esp += 4 + 4;
}

// the manager in eax, the button on the stack (ret 4)
DECOMP_FUNC(00012370) {
    ctx.eax = decomp::UI_DialogSetDefaultButton(ctx.eax, uint16_t(decomp::Arg(ctx, 0)));
    ctx.esp += 4 + 4;
}

// the manager in eax, the flag on the stack (ret 4)
DECOMP_FUNC(00012390) {
    ctx.eax = decomp::UI_DialogLayoutButtons(ctx.eax, uint8_t(decomp::Arg(ctx, 0)));
    ctx.esp += 4 + 4;
}

// the menu in ecx, one unused stack argument (ret 4)
DECOMP_FUNC(0030EF20) {
    ctx.eax = decomp::UIMenu_OnAccept(ctx.ecx, ctx.eax);
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0030EF50) {
    ctx.eax = decomp::UIMenu_SelectFirst(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the menu in ecx, two stack arguments (ret 8)
DECOMP_FUNC(0030EF90) {
    ctx.eax = decomp::UIMenu_SetItemsLayer(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.eax);
    ctx.esp += 4 + 8;
}

// the menu in ecx, the scale on the stack (ret 4)
DECOMP_FUNC(0030EFD0) {
    ctx.eax = decomp::UIMenu_SetItemsScale(ctx.ecx, decomp::Arg(ctx, 0), ctx.eax);
    ctx.esp += 4 + 4;
}

// the manager in ecx, the argument on the stack (ret 4)
DECOMP_FUNC(0030EEA0) {
    ctx.eax = decomp::UIScreenMgr_Update(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00313CE0) {
    ctx.eax = decomp::UIScreenMgr_Update(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0030EED0) {
    ctx.eax = decomp::UIScreenMgr_LayoutAll(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00314750) {
    ctx.eax = decomp::UIScreenMgr_ReadStickDirections(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the table in edi, the name in eax, the font in esi
DECOMP_FUNC(0030F380) {
    ctx.eax = decomp::UIFontTable_SetByName(ctx.edi, ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the name in eax, the font in esi
DECOMP_FUNC(00315360) {
    ctx.eax = decomp::UI_SetFontByName(ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the grid moves: the menu in ecx
DECOMP_FUNC(003148B0) {
    ctx.eax = decomp::UIGridMenu_Move(ctx.ecx, 0xE);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00314920) {
    ctx.eax = decomp::UIGridMenu_Move(ctx.ecx, 0xC);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00314990) {
    ctx.eax = decomp::UIGridMenu_Move(ctx.ecx, 0xA);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00314A00) {
    ctx.eax = decomp::UIGridMenu_Move(ctx.ecx, 0x8);
    decomp::ReturnCdecl(ctx);
}

// the bit in eax
DECOMP_FUNC(0030EB40) {
    ctx.eax = decomp::UIScreenMgr_PadBitToButton(int32_t(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// the menu in ecx, the index and a flag on the stack (ret 8)
DECOMP_FUNC(0030F020) {
    ctx.eax = decomp::UIMenu_SetSelection(ctx.ecx, int32_t(decomp::Arg(ctx, 0)), ctx.eax);
    ctx.esp += 4 + 8;
}

// the item in esi, its text in edi, its menu in ecx, whether it owns the text on the stack (ret 4)
DECOMP_FUNC(00011BA0) {
    ctx.eax = decomp::UIMenuItem_Ctor(ctx.esi, ctx.edi, ctx.ecx, uint8_t(decomp::Arg(ctx, 0)));
    ctx.ecx = (ctx.ecx & ~0xFFu) | (decomp::Arg(ctx, 0) & 0xFF);
    ctx.esp += 4 + 4;
}

// the manager in eax, the text and the callback on the stack (ret 8)
DECOMP_FUNC(00012320) {
    ctx.eax = decomp::UI_DialogAddButton(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the index in edi, the table on the stack (ret 4)
DECOMP_FUNC(00320120) {
    ctx.eax = decomp::UIFontTable_AcquireFont(ctx.edi, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}
