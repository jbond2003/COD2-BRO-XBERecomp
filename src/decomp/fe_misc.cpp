// Front-end leftovers, decompiled: the memory unit's "not enough blocks" message and the three free space checks that
// show it, the profile keyboard's backspace, the HUD weapon name's construction, a save slot's set up and the profile
// menu's choice of a save slot.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t X86Context::*kEax = &X86Context::eax;
constexpr uint32_t X86Context::*kEcx = &X86Context::ecx;
constexpr uint32_t X86Context::*kEdx = &X86Context::edx;
constexpr uint32_t X86Context::*kEbx = &X86Context::ebx;
constexpr uint32_t X86Context::*kEsi = &X86Context::esi;

constexpr uint32_t kAlloc = 0x00042C10;    // Z_Malloc (cdecl, the size)
constexpr uint32_t kStrncpy = 0x001EED80;  // strncpy (cdecl)

// the game's stack depth below the entry esp for the life of the scope (its pushes and locals), so the calls run on
// the same stack addresses as in the game (the C library keeps a stack address in a global)
struct Depth {
    uint32_t saved;
    explicit Depth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~Depth() { t_ctx->esp = saved; }
};

// a localized string: the text's hash (0x24440, the text in eax) looked up in the string table 0x95f5d8 (0x2984f0,
// the table in eax); the entry's text, or 0x8379b4 for an entry without one, or the key itself when there is none
uint32_t Localize(uint32_t text) {
    const uint32_t hash = CallRegs(0x00024440, {{kEax, text}}, {});
    const uint32_t entry = CallRegs(0x002984F0, {{kEax, title_global<uint32_t>(0x0095F5D8)}}, {hash});
    if (entry == 0) return text;
    const uint32_t s = at<uint32_t>(entry, 8);
    return s != 0 ? s : 0x008379B4;
}

// MemDlg_FormatNotEnoughBlocks (two stack arguments, the first unused; ret 8): the save device's free blocks read
// (0xd1e10 with 0x400, then 0xd1ec0 twice), the message (0x82aabc) and the blocks unit (0x82aa9c) localized, and
// "%s %d"-style text 0x82b1c8 printed into the buffer with the message and the blocks needed (0x31ac10 of the unit)
uint32_t MemDlg_FormatNotEnoughBlocks(uint32_t buffer) {
    Depth d(8);  // push esi, edi
    Call(0x000D1E10, {0x400});
    Call(0x000D1EC0, {});
    Call(0x000D1EC0, {});
    const uint32_t message = Localize(0x0082AABC);
    uint32_t unit;
    {
        Depth ebx(4);  // push ebx
        unit = Localize(0x0082AA9C);
    }
    const uint32_t blocks = Call(0x0031AC10, {unit});
    Depth arg(4);  // the argument of 0x31ac10 left on the stack
    return Call(0x001EE901, {buffer, 0x0082B1C8, message, blocks});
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

// HudCompWeaponName_Ctor (edi the component): its vtable 0x829d28 and visible flag set, its text made (0x60 bytes,
// UIText_Construct 0x315b10: at 538, 362, depth 7, scale 0x3f0a3d71, 0x20 by 0x40, the colour b2 cf d2 ff) and its
// icon picture (0x40 bytes, 0x317050 with 0x82ddf0); the weapon -1, the shown flag 0. Answers the component
uint32_t HudCompWeaponName_Ctor(uint32_t self) {
    Depth d(8);  // push ecx (the colour), push esi
    at<uint8_t>(self, 4) = 1;
    at<uint32_t>(self, 0) = 0x00829D28;
    uint32_t text = Call(kAlloc, {0x60});
    if (text != 0) {
        const uint32_t colour = 0xFFD2CFB2u;
        kernel::W32(d.saved - 4, colour);
        text = CallRegs(0x00315B10, {{kEcx, colour}, {kEsi, text}},
                        {0, 0x0082DFEB, 0x44064000, 0x43B50000, 0, 7, 0x3F0A3D71, 0x20, 0x40, colour});
    }
    at<uint32_t>(self, 8) = text;
    at<uint8_t>(self, 0x14) = 0;
    at<uint32_t>(self, 0x10) = 0xFFFFFFFFu;
    uint32_t picture = Call(kAlloc, {0x40});
    if (picture != 0) picture = CallRegs(0x00317050, {{kEsi, picture}}, {0x0082DDF0});
    at<uint32_t>(self, 0x0C) = picture;
    return self;
}

// SaveSlot_Init (ebx the save list; the slot and a keep flag, ret 8): the slot's (0x3cc bytes each) name set to the
// new or the old default (0x82ab00 / 0x82aaf8 by 0x95e7f8, 0x19 bytes at +0x28c) and its device (+0x64c) to 0x920aa8;
// marked used (+0x11e7 + slot); without the flag the list's totals redone (0x30c1a0); the slot's save buffer
// (+0x11c0 + 4 slot) cleared (its size from 0xd1e10) and given the 0xf3 words from +0x28c, its byte +0x3cc the
// list's +0x11e6; the profile written (0xd2620 with the list's +4) and the slot made current (+0x11e0)
uint32_t SaveSlot_Init(uint32_t list, uint32_t slot, uint8_t keep) {
    Depth d(12);  // push ebp, esi, edi
    title_global<uint8_t>(0x008D50DD) = 0;
    const uint32_t base = slot * 0x3CC + list;
    const uint32_t name = base + 0x28C;
    Call(kStrncpy, {name, title_global<uint8_t>(0x0095E7F8) != 0 ? 0x0082AB00u : 0x0082AAF8u, 0x19});
    uint32_t device;
    {
        Depth arg(4);  // push 0xc, the strncpy's count, before the call that answers the source
        device = Call(0x000D0C80, {});
    }
    Call(kStrncpy, {base + 0x64C, device, 0x0C});
    at<uint8_t>(list, slot + 0x11E7) = 1;
    if (keep == 0) CallRegs(0x0030C1A0, {{kEcx, list}, {kEbx, list}}, {});
    const uint32_t size = Call(0x000D1E10, {0x400});
    Depth arg(4);  // the 0x400 left on the stack
    const uint32_t buffer = at<uint32_t>(list, slot * 4 + 0x11C0);
    for (uint32_t i = 0; i < size; i++) kernel::G<uint8_t>(buffer + i) = 0;
    for (uint32_t i = 0; i < 0xF3; i++) at<uint32_t>(buffer, i * 4) = at<uint32_t>(name, i * 4);
    at<uint8_t>(buffer, 0x3CC) = at<uint8_t>(list, 0x11E6);
    const uint32_t eax = CallRegs(0x000D2620, {{kEbx, list}}, {list + 4});
    at<uint32_t>(list, 0x11E0) = slot;
    return eax;
}


// the "not enough blocks" dialog of the three free space checks, from the game's push esi (and edi) on: the blocks
// needed (0xd1610 of the save's size in bytes: 4 x 0xd1e10 + 2 x 0xd1ec0 + 5 x 0xd1ec0, as a 64-bit value; kept in
// the screen's +0x38 when there is one), the message printed into the game's 0x200-byte frame buffer
// (MemDlg_FormatNotEnoughBlocks), the dialog shown (UI_ShowDialog) with the given button handlers (0x12320), its
// first button selected and highlighted (0x31f4b0). entry the function's entry esp; answers eax with al 0
uint32_t NotEnoughBlocksDialog(uint32_t entry, uint32_t screen, std::initializer_list<uint32_t> handlers) {
    X86Context& c = *t_ctx;
    const uint32_t buffer = entry - 0x200;
    c.esp = entry - 0x208;  // sub esp 0x200, push esi and edi (or edi and esi)
    uint32_t esi = Call(0x000D1E10, {0x400}) << 2;
    c.esp = entry - 0x20C;  // the 0x400 stays on the stack
    esi = esi + Call(0x000D1EC0, {}) * 2;
    const uint32_t n = Call(0x000D1EC0, {});
    const uint32_t bytes = esi + n * 4 + n;
    const uint32_t blocks = CallRegs(0x000D1610, {{kEsi, esi}}, {bytes, uint32_t(int32_t(bytes) >> 31)});
    c.esp = entry - 0x208;
    if (screen != 0) at<uint32_t>(screen, 0x38) = blocks;
    Call(0x0032D130, {title_global<uint32_t>(0x0095F480), buffer});
    if (screen != 0) at<uint8_t>(screen, 0x41) = 1;
    uint32_t mgr = title_global<uint32_t>(0x0095F900);
    CallRegs(0x003319E0, {{kEax, buffer}, {kEsi, esi}}, {mgr, 0, 0, 0x0082DFEB, 1});
    const uint32_t* h = handlers.begin();
    for (size_t i = 0; i + 1 < handlers.size(); i += 2) {
        mgr = title_global<uint32_t>(0x0095F900);
        CallRegs(0x00012320, {{kEax, mgr}, {kEsi, esi}}, {h[i], h[i + 1]});
    }
    mgr = title_global<uint32_t>(0x0095F900);
    const uint32_t index = at<uint32_t>(mgr, 0x0C) != 0 ? 1u : 0u;
    const uint32_t list = at<uint32_t>(mgr, 4);
    const uint32_t eax = CallRegs(0x0031F4B0, {{kEax, (mgr & ~0xFFu) | 1}, {kEcx, index}, {kEdx, list}, {kEsi, esi},
                                               {&X86Context::edi, at<uint32_t>(list, index * 4)}}, {});
    c.esp = entry;
    return eax & ~0xFFu;
}

// MemDlg_CheckFreeSpace3: true (al 1) when a save already exists (0x30c300) or the device has room (0x31ac60); else
// the "not enough blocks" dialog shown with its continue button (0x82b0f4: 0x3125d0) and false
uint32_t MemDlg_CheckFreeSpace3() {
    const uint32_t entry = t_ctx->esp;
    Depth d(0x200);
    uint32_t eax = Call(0x0030C300, {});
    if (eax & 0xFF) return (eax & ~0xFFu) | 1;
    eax = Call(0x0031AC60, {});
    if (eax & 0xFF) return (eax & ~0xFFu) | 1;
    return NotEnoughBlocksDialog(entry, 0, {0x0082B0F4, 0x003125D0});
}

// MemDlg_CheckFreeSpace2: with room (as above) the save menu's warning (0x312870) shown unless 0x8dd1d0, and true;
// else the dialog with its continue (0x31b2e0) and back (0x82b0d8: 0x335410) buttons, and false
uint32_t MemDlg_CheckFreeSpace2() {
    const uint32_t entry = t_ctx->esp;
    Depth d(0x200);
    uint32_t eax = Call(0x0030C300, {});
    if ((eax & 0xFF) == 0) {
        eax = Call(0x0031AC60, {});
        if ((eax & 0xFF) == 0) return NotEnoughBlocksDialog(entry, 0, {0x0082B0F4, 0x0031B2E0, 0x0082B0D8, 0x00335410});
    }
    eax = (eax & ~0xFFu) | title_global<uint8_t>(0x008DD1D0);
    if ((eax & 0xFF) == 0) eax = CallRegs(0x00312870, {{kEax, eax}}, {});  // it sets only al
    return (eax & ~0xFFu) | 1;
}

// MemDlg_CheckFreeSpace (ecx the screen, al whether to check): true unless asked to check and there is no room; then
// the dialog with its continue (0x334410) and back (0x30d040) buttons, the blocks kept in the screen's +0x38 and its
// +0x41 set, and false
uint32_t MemDlg_CheckFreeSpace(uint32_t screen, uint32_t eax) {
    const uint32_t entry = t_ctx->esp;
    if ((eax & 0xFF) == 0) return eax | 1;
    Depth d(0x204);  // sub esp 0x200, push edi
    eax = CallRegs(0x0030C300, {{&X86Context::edi, screen}}, {});
    if (eax & 0xFF) return (eax & ~0xFFu) | 1;
    eax = CallRegs(0x0031AC60, {{&X86Context::edi, screen}}, {});
    if (eax & 0xFF) return (eax & ~0xFFu) | 1;
    return NotEnoughBlocksDialog(entry, screen, {0x0082B0F4, 0x00334410, 0x0082B0D8, 0x0030D040});
}


// a button added to the open dialog (the screen manager's top screen): its text (+0x30) set, its handler kept at
// +0x38 + 4 n, the button enabled (+0x20 with 0) and the count (+0x34) moved on; answers the dialog
uint32_t DialogAddButton(uint32_t text, uint32_t handler) {
    const uint32_t mgr = title_global<uint32_t>(0x0095F900);
    const uint32_t dialog = at<uint32_t>(at<uint32_t>(mgr, 4), (at<uint32_t>(mgr, 0x0C) != 0 ? 1u : 0u) * 4);
    uint32_t n = at<uint32_t>(dialog, 0x34);
    uint32_t button = at<uint32_t>(at<uint32_t>(dialog, 4), n * 4);
    uint32_t vtable = at<uint32_t>(button, 0);
    CallRegs(at<uint32_t>(vtable, 0x30), {{kEcx, button}, {kEdx, vtable}, {kEax, n}, {kEsi, dialog}}, {text});
    n = at<uint32_t>(dialog, 0x34);
    at<uint32_t>(dialog, n * 4 + 0x38) = handler;
    n = at<uint32_t>(dialog, 0x34);
    button = at<uint32_t>(at<uint32_t>(dialog, 4), n * 4);
    vtable = at<uint32_t>(button, 0);
    CallRegs(at<uint32_t>(vtable, 0x20), {{kEcx, button}, {kEax, vtable}, {kEdx, at<uint32_t>(dialog, 4)}, {kEsi, dialog}}, {0});
    at<uint32_t>(dialog, 0x34) += 1;
    return dialog;
}

// MemDlg_CheckSaveDevice (eax the device status; the "device found" flag, ret 4): true (al 1) unless the status is
// -2 or no device was found; then the "no storage" dialog (0x82ad74) shown with its continue (0x334410) and retry
// (0x82af70: 0x338470) buttons, the first selected, and false
uint32_t MemDlg_CheckSaveDevice(uint32_t status, uint8_t found) {
    if (status != 0xFFFFFFFEu) {
        if (found != 0) return (status & ~0xFFu) | 1;
    }
    Depth d(8);  // push esi, edi
    uint32_t mgr = title_global<uint32_t>(0x0095F900);
    CallRegs(0x003319E0, {{kEax, 0x0082AD74}}, {mgr, 0, 0, 0x0082DFEB, 1});
    DialogAddButton(0x0082B0F4, 0x00334410);
    const uint32_t dialog = DialogAddButton(0x0082AF70, 0x00338470);
    mgr = title_global<uint32_t>(0x0095F900);
    const uint32_t index = at<uint32_t>(mgr, 0x0C) != 0 ? 1u : 0u;
    const uint32_t list = at<uint32_t>(mgr, 4);
    const uint32_t eax = CallRegs(0x0031F4B0, {{kEax, (mgr & ~0xFFu) | 1}, {kEcx, index}, {kEdx, list}, {kEsi, dialog},
                                               {&X86Context::edi, at<uint32_t>(list, index * 4)}}, {});
    return eax & ~0xFFu;
}

// FE_CheckStartupStorage (the screen, ret 4): at start up the save device checked: the profile's devices read
// (0x31acf0), the device 8 selected (0xd0c90) and its free space read into the game's frame (0xd1b40, 8 words, the
// device flag the seventh); without a device (MemDlg_CheckSaveDevice) the dialog's screen manager refreshed
// (0x31f6e0) and the screens (0x95f8f8) told (+0xc with 0); then with room (MemDlg_CheckFreeSpace, the screen, al the
// flag) the profile's +0x11e4 cleared and the same refresh
uint32_t FE_CheckStartupStorage(uint32_t screen) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    const uint32_t local = entry - 0x40;
    c.esp = entry - 0x48;  // sub esp 0x40, push esi, edi
    title_global<uint8_t>(0x008D50DD) = 0;
    CallRegs(0x0031ACF0, {{kEax, title_global<uint32_t>(0x0095F480)}}, {});
    for (uint32_t i = 0; i < 8; i++) kernel::W32(local + i * 4, 0);
    for (uint32_t i = 0; i < 8; i++) kernel::W32(local + 0x20 + i * 4, 0);
    Call(0x000D0C90, {8});
    c.esp = entry - 0x4C;  // the 8 stays on the stack
    const uint32_t status = Call(0x000D1B40, {local + 0x20});
    c.esp = entry - 0x48;
    uint32_t eax = CallRegs(0x003345D0, {{kEax, status}}, {kernel::R32(local + 0x38) != 0 ? 1u : 0u});
    c.esp = entry - 0x40;
    if ((eax & 0xFF) == 0) {
        CallRegs(0x0031F6E0, {{kEax, title_global<uint32_t>(0x0095F900)}}, {});
        const uint32_t screens = title_global<uint32_t>(0x0095F8F8);
        eax = CallRegs(at<uint32_t>(at<uint32_t>(screens, 0), 0x0C), {{kEcx, screens}, {kEax, at<uint32_t>(screens, 0)}}, {0});
    }
    eax = (eax & ~0xFFu) | (kernel::R32(local + 0x38) != 0 ? 1u : 0u);
    eax = CallRegs(0x003344E0, {{kEcx, screen}, {kEax, eax}}, {});
    if (eax & 0xFF) {
        at<uint8_t>(title_global<uint32_t>(0x0095F480), 0x11E4) = 0;
        CallRegs(0x0031F6E0, {{kEax, title_global<uint32_t>(0x0095F900)}}, {});
        const uint32_t screens = title_global<uint32_t>(0x0095F8F8);
        eax = CallRegs(at<uint32_t>(at<uint32_t>(screens, 0), 0x0C), {{kEcx, screens}, {kEdx, at<uint32_t>(screens, 0)}}, {0});
    }
    c.esp = entry;
    return eax;
}

// FE_ProfileSelect (eax the save slot; the profile menu, ret 4): the menu's +0x34 cleared; with room
// (MemDlg_CheckFreeSpace2) the slot made current (g_saves +0x11ec); a used slot (the menu's +0x6c + 12 slot) asks
// first: the overwrite question (0x82ae6c) with its yes (0x82c8b8: 0x334c70) and no (0x82c8a8: 0x30d2f0) buttons, the
// second selected (+0x22 1, +0x5a 1) and laid out (0x31f4b0); an empty one is taken at once: +0x54 cleared, for a new
// profile (+0x4c 3) a default profile made in the frame (0x32cf50, its +0 0 and +0xe8 -1), copied into the profile
// 0x8dce30 (0x311f90) and applied (0x332e20), then the menu's save started (0x334b70)
uint32_t FE_ProfileSelect(uint32_t slot, uint32_t menu) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    c.esp = entry - 0x3AC;  // sub esp 0x3a4, push ebp, esi
    at<uint8_t>(menu, 0x34) = 0;
    uint32_t eax = CallRegs(0x00335460, {{kEax, slot}, {kEsi, slot}, {&X86Context::ebp, menu}}, {});
    if ((eax & 0xFF) == 0) {
        c.esp = entry;
        return eax;
    }
    const uint32_t saves = title_global<uint32_t>(0x0095F480);
    at<uint32_t>(saves, 0x11EC) = slot;
    const uint32_t ecx = slot * 3 + 0x1B;
    c.esp = entry - 0x3B0;  // push edi
    if (at<uint8_t>(menu, ecx * 4) != 0) {
        at<uint8_t>(menu, 0x54) = 0;
        if (at<uint32_t>(menu, 0x4C) == 3) {
            const uint32_t profile = entry - 0x3A4;
            title_global<uint8_t>(profile) = 0;
            kernel::W32(profile + 0xE8, 0xFFFFFFFFu);
            CallRegs(0x0032CF50, {{kEax, saves}, {kEcx, ecx}, {kEsi, profile}, {&X86Context::ebp, menu}}, {});
            const uint32_t copy = CallRegs(0x00311F90, {{kEax, 0x008DCE30}, {kEcx, profile}, {kEsi, profile}, {&X86Context::ebp, menu}}, {});
            CallRegs(0x00332E20, {{kEax, copy}, {kEsi, profile}, {&X86Context::edi, copy}, {&X86Context::ebp, menu}}, {});
        }
        eax = CallRegs(0x00334B70, {{kEsi, menu}, {&X86Context::ebp, menu}}, {});
        c.esp = entry;
        return eax;
    }
    uint32_t mgr = title_global<uint32_t>(0x0095F900);
    CallRegs(0x003319E0, {{kEax, 0x0082AE6C}, {kEcx, ecx}, {kEdx, mgr}, {kEsi, slot}, {&X86Context::ebp, menu}},
             {mgr, 0, 0, 0x0082DFEB, 1});
    CallRegs(0x00012320, {{kEax, title_global<uint32_t>(0x0095F900)}, {kEsi, slot}, {&X86Context::ebp, menu}}, {0x0082C8B8, 0x00334C70});
    CallRegs(0x00012320, {{kEax, title_global<uint32_t>(0x0095F900)}, {kEsi, slot}, {&X86Context::ebp, menu}}, {0x0082C8A8, 0x0030D2F0});
    mgr = title_global<uint32_t>(0x0095F900);
    uint32_t dialog = at<uint32_t>(at<uint32_t>(mgr, 4), (at<uint32_t>(mgr, 0x0C) != 0 ? 1u : 0u) * 4);
    at<uint16_t>(dialog, 0x22) = 1;
    at<uint8_t>(dialog, 0x5A) = 1;
    mgr = title_global<uint32_t>(0x0095F900);
    const uint32_t index = at<uint32_t>(mgr, 0x0C) != 0 ? 1u : 0u;
    const uint32_t list = at<uint32_t>(mgr, 4);
    dialog = at<uint32_t>(list, index * 4);
    eax = CallRegs(0x0031F4B0, {{kEax, (mgr & ~0xFFu) | 1}, {kEcx, index}, {kEdx, list}, {kEsi, at<uint32_t>(mgr, 0x0C)},
                                {&X86Context::edi, dialog}, {&X86Context::ebp, menu}}, {});
    c.esp = entry;
    return eax;
}

}  // namespace
}  // namespace decomp

// two stack arguments, the buffer second (ret 8)
DECOMP_FUNC(0032D130) {
    ctx.eax = decomp::MemDlg_FormatNotEnoughBlocks(decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the menu in esi
DECOMP_FUNC(003258C0) {
    ctx.eax = decomp::CreateProfileMenu_Backspace(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the component in edi
DECOMP_FUNC(00318BF0) {
    ctx.eax = decomp::HudCompWeaponName_Ctor(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the list in ebx; the slot and the keep flag (ret 8)
DECOMP_FUNC(0030C4D0) {
    ctx.eax = decomp::SaveSlot_Init(ctx.ebx, decomp::Arg(ctx, 0), uint8_t(decomp::Arg(ctx, 1)));
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(00333E20) {
    ctx.eax = decomp::MemDlg_CheckFreeSpace3();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00335460) {
    ctx.eax = decomp::MemDlg_CheckFreeSpace2();
    decomp::ReturnCdecl(ctx);
}

// the screen in ecx, the check flag in al
DECOMP_FUNC(003344E0) {
    ctx.eax = decomp::MemDlg_CheckFreeSpace(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the device status in eax; the found flag (ret 4)
DECOMP_FUNC(003345D0) {
    ctx.eax = decomp::MemDlg_CheckSaveDevice(ctx.eax, uint8_t(decomp::Arg(ctx, 0)));
    ctx.esp += 4 + 4;
}

// the screen (ret 4)
DECOMP_FUNC(003346E0) {
    ctx.eax = decomp::FE_CheckStartupStorage(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the slot in eax; the profile menu (ret 4)
DECOMP_FUNC(00338710) {
    ctx.eax = decomp::FE_ProfileSelect(ctx.eax, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

