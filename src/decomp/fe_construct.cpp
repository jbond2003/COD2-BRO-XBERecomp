// The front end's menus built, decompiled: the base menu's and the grid menu's set-up, the screen manager's, and the
// constructors of the front end's menus (each a menu set up for its owner, its vtable and its own fields cleared),
// the dialog, the dialog manager and the front end's root. FrontEndMenu_Construct calls each constructor with the
// new object in ecx and its owner (the screen manager) in eax; the object comes back in eax.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kAlloc = 0x00042C10;        // the front end's allocation (size)
constexpr uint32_t kAlloc16 = 0x00042C30;      // the same, 16-byte aligned (size)
constexpr uint32_t kMenuItemInit = 0x0032A7E0;  // UIMenuItem_Init(edi item, eax type, text, owner, flag)

// a virtual method with this in ecx and no arguments; its answer in eax
uint32_t Method(uint32_t self, uint32_t slot) {
    return CallReg(&X86Context::ecx, self, at<uint32_t>(at<uint32_t>(self, 0), slot), {});
}

// zeros in count bytes at offsets of the object
void Zero32(uint32_t self, std::initializer_list<uint32_t> offsets) {
    for (uint32_t o : offsets) at<uint32_t>(self, o) = 0;
}
void Zero8(uint32_t self, std::initializer_list<uint32_t> offsets) {
    for (uint32_t o : offsets) at<uint8_t>(self, o) = 0;
}

}  // namespace

// UIMenu_Init: a menu (vtable 0x0082a628) with room for count items (a cleared table of pointers), its owner, size,
// a word (+0x28) and flags (less 0x200); no selection (+0x22 and +0x24 -1), +0x14 0x1c, +0x31 on; +0x33 the owner's
// +0x24 method's answer (0 without an owner)
uint32_t UIMenu_Init(uint32_t self, int32_t count, uint32_t owner, uint32_t width, uint32_t height, uint16_t word,
                     uint32_t flags) {
    at<uint32_t>(self, 0) = 0x0082A628;
    at<uint32_t>(self, 0x2C) = 0;
    at<uint32_t>(self, 4) = Call(kAlloc16, {uint32_t(count) * 4});
    for (int32_t i = 0; i < count; i++) at<uint32_t>(at<uint32_t>(self, 4), uint32_t(i) * 4) = 0;
    at<uint32_t>(self, 0xC) = width;
    at<uint32_t>(self, 0x10) = height;
    at<uint16_t>(self, 0x20) = 0;
    at<uint16_t>(self, 0x22) = 0xFFFF;
    at<uint32_t>(self, 8) = owner;
    at<uint16_t>(self, 0x2A) = uint16_t(flags & 0xFFFFFDFF);
    at<uint16_t>(self, 0x26) = uint16_t(count);
    at<uint32_t>(self, 0x14) = 0x1C;
    at<uint32_t>(self, 0x18) = 0;
    at<uint16_t>(self, 0x28) = word;
    at<uint16_t>(self, 0x24) = 0xFFFF;
    at<uint8_t>(self, 0x31) = 1;
    at<uint8_t>(self, 0x30) = 0;
    at<uint8_t>(self, 0x33) = owner != 0 ? uint8_t(Method(owner, 0x24)) : 0;
    return self;
}

// UIGridMenu_Init: as UIMenu_Init for a grid menu (vtable 0x008294d8): no size, +0x28 1, every field cleared first;
// the owner's +0x24 method is asked without a check for none
uint32_t UIGridMenu_Init(uint32_t self, int32_t count, uint32_t owner, uint32_t flags) {
    at<uint32_t>(self, 0x2C) = 0;
    at<uint16_t>(self, 0x28) = 1;
    at<uint8_t>(self, 0x31) = 1;
    Zero32(self, {0x0C, 0x10, 0x14, 0x18, 0x04, 0x08});
    at<uint16_t>(self, 0x26) = 0;
    at<uint16_t>(self, 0x2A) = 0;
    at<uint16_t>(self, 0x20) = 0;
    at<uint16_t>(self, 0x22) = 0xFFFF;
    at<uint16_t>(self, 0x24) = 0xFFFF;
    at<uint8_t>(self, 0x30) = 0;
    at<uint32_t>(self, 0) = 0x008294D8;
    at<uint32_t>(self, 4) = Call(kAlloc16, {uint32_t(count) * 4});
    for (int32_t i = 0; i < count; i++) at<uint32_t>(at<uint32_t>(self, 4), uint32_t(i) * 4) = 0;
    at<uint16_t>(self, 0x20) = 0;
    at<uint16_t>(self, 0x22) = 0xFFFF;
    at<uint32_t>(self, 8) = owner;
    at<uint16_t>(self, 0x2A) = uint16_t(flags & 0xFFFFFDFF);
    at<uint16_t>(self, 0x26) = uint16_t(count);
    at<uint32_t>(self, 0x14) = 0x1C;
    at<uint32_t>(self, 0x18) = 0;
    at<uint8_t>(self, 0x33) = uint8_t(Method(owner, 0x24));
    return self;
}

// UIScreenMgr_Init: a screen manager (vtable 0x0082a5f8) with room for count screens, its +0x08, no screen active
// (+0x0c -1); its +0x18 method adds the screens, then each screen's +0x1c method runs
uint32_t UIScreenMgr_Init(uint32_t self, uint32_t count, uint32_t arg) {
    at<uint32_t>(self, 0x10) = count;
    at<uint32_t>(self, 0) = 0x0082A5F8;
    at<uint32_t>(self, 4) = Call(kAlloc16, {count << 2});
    at<uint32_t>(self, 0x14) = 0;
    at<uint32_t>(self, 8) = arg;
    at<uint32_t>(self, 0xC) = 0xFFFFFFFF;
    at<uint8_t>(self, 0x1A) = 0;
    Method(self, 0x18);
    for (int32_t i = 0; i < at<int32_t>(self, 0x14); i++) Method(at<uint32_t>(at<uint32_t>(self, 4), uint32_t(i) * 4), 0x1C);
    return self;
}

namespace {

// the usual front-end menu: count items, 320 by 240, word 8, no flags
void MenuInit(uint32_t self, uint32_t owner, int32_t count) { UIMenu_Init(self, count, owner, 0x140, 0xF0, 8, 0); }

void SetXmm0(float v) { t_ctx->xmm[0].f[0] = v, t_ctx->xmm[0].u[1] = t_ctx->xmm[0].u[2] = t_ctx->xmm[0].u[3] = 0; }

}  // namespace

// AdvancedOptionsMenu_Construct (12 items, vtable 0x0082a388; flags 0x180)
uint32_t AdvancedOptionsMenu_Construct(uint32_t self, uint32_t owner) {
    MenuInit(self, owner, 12);
    at<uint32_t>(self, 0) = 0x0082A388;
    at<uint32_t>(self, 0xB4) = 0;
    at<uint16_t>(self, 0x2A) |= 0x180;
    at<uint8_t>(self, 0x33) = 0;
    at<uint32_t>(self, 0x34) = 0;
    at<float>(self, 0xB8) = 0.0f;
    at<uint32_t>(self, 0xB0) = 0xFFFFFFFF;
    SetXmm0(0.0f);
    return self;
}

// ScreenMenu_Construct (3 items, vtable 0x00828b88; flag 0x40)
uint32_t ScreenMenu_Construct(uint32_t self, uint32_t owner) {
    MenuInit(self, owner, 3);
    at<uint32_t>(self, 0) = 0x00828B88;
    at<uint32_t>(self, 0x4C) = 0;
    at<uint8_t>(self, 0x2A) |= 0x40;
    at<uint8_t>(self, 0x33) = 5;
    Zero32(self, {0x34, 0x38});
    at<float>(self, 0x54) = 0.0f;
    at<uint32_t>(self, 0x58) = 0xFFFFFFFF;
    at<uint8_t>(self, 0x50) = 1;
    SetXmm0(0.0f);
    return self;
}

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

// the Xbox Live menus (3 items): InGameLiveOptionsMenu (vtable 0x0083c8e0, +0x33 9) and XboxLiveMenu (vtable
// 0x0083c7e0, +0x33 5, flag 0x80)
uint32_t LiveMenu_Construct(uint32_t self, uint32_t owner, uint32_t vtable, uint8_t mode, bool flag) {
    MenuInit(self, owner, 3);
    if (flag) at<uint8_t>(self, 0x2A) |= 0x80;
    Zero8(self, {0x40, 0x48, 0x49});
    Zero32(self, {0x44, 0x34, 0x38});
    at<uint32_t>(self, 0) = vtable;
    at<uint32_t>(self, 0x3C) = 0xFFFFFFFF;
    at<uint8_t>(self, 0x33) = mode;
    return self;
}

// the single-player and main menus (5 items): vtable 0x00829410 or 0x00829b80
uint32_t MainMenu_Construct(uint32_t self, uint32_t owner, uint32_t vtable) {
    MenuInit(self, owner, 5);
    Zero32(self, {0x34, 0x38, 0x3C, 0x48});
    at<uint8_t>(self, 0x44) = 0;
    at<uint32_t>(self, 0) = vtable;
    at<uint8_t>(self, 0x33) = 5;
    at<float>(self, 0x40) = 0.0f;
    SetXmm0(0.0f);
    return self;
}

// SpecialMaterialsMenu_Construct (5 items, vtable 0x00828ac0)
uint32_t SpecialMaterialsMenu_Construct(uint32_t self, uint32_t owner) {
    MenuInit(self, owner, 5);
    Zero32(self, {0x34, 0x38, 0x4C, 0x50, 0x54, 0x58, 0x40, 0x44, 0x48, 0x60, 0x64});
    at<uint32_t>(self, 0) = 0x00828AC0;
    at<uint8_t>(self, 0x33) = 5;
    at<uint32_t>(self, 0x5C) = 0xFFFFFFFF;
    return self;
}

// GameplayMenu_Construct (7 items, vtable 0x00828930)
uint32_t GameplayMenu_Construct(uint32_t self, uint32_t owner) {
    MenuInit(self, owner, 7);
    at<uint32_t>(self, 0) = 0x00828930;
    at<uint32_t>(self, 0x78) = 0;
    at<uint8_t>(self, 0x7D) = 1;
    at<uint8_t>(self, 0x7E) = 1;
    Zero32(self, {0x34, 0x38});
    Zero8(self, {0x7C, 0x7F, 0x80});
    at<uint8_t>(self, 0x33) = 5;
    at<float>(self, 0x84) = 0.0f;
    at<uint32_t>(self, 0x88) = 0xFFFFFFFF;
    SetXmm0(0.0f);
    return self;
}

// ChapterMenu_Construct (a grid of 14, vtable 0x008299f0; flag 0x80; three floats from 0x0083066c, 0x0083ec64,
// 0x00830f60)
uint32_t ChapterMenu_Construct(uint32_t self, uint32_t owner) {
    UIGridMenu_Init(self, 0x0E, owner, 0);
    at<uint8_t>(self, 0x2A) |= 0x80;
    at<float>(self, 0x19C) = g(0x0083066C);
    at<float>(self, 0x1A0) = g(0x0083EC64);
    Zero32(self, {0x38, 0x34, 0x18C, 0x190, 0x194, 0x1AC, 0x1B4});
    Zero8(self, {0x1A8, 0x1B0});
    at<uint32_t>(self, 0) = 0x008299F0;
    at<uint8_t>(self, 0x33) = 5;
    at<float>(self, 0x1A4) = g(0x00830F60);
    SetXmm0(g(0x00830F60));
    return self;
}

// ControllerConfigMenu_Construct (7 items, vtable 0x00829c48; flags 0x180; +0xb8 and +0xbc 25)
uint32_t ControllerConfigMenu_Construct(uint32_t self, uint32_t owner) {
    MenuInit(self, owner, 7);
    at<uint32_t>(self, 0) = 0x00829C48;
    at<uint32_t>(self, 0xC4) = 0;
    at<uint16_t>(self, 0x2A) |= 0x180;
    at<uint32_t>(self, 0xB8) = 0x19;
    at<uint32_t>(self, 0xBC) = 0x19;
    Zero32(self, {0x34, 0x38, 0xC0, 0xD4});
    at<uint8_t>(self, 0xCC) = 0;
    at<uint8_t>(self, 0x33) = 5;
    at<float>(self, 0xC8) = 0.0f;
    at<uint32_t>(self, 0xD0) = 0xFFFFFFFF;
    at<uint8_t>(self, 0xCD) = 1;
    SetXmm0(0.0f);
    return self;
}

// SpecialConceptMenu_Construct (6 items, vtable 0x00829ed8)
uint32_t SpecialConceptMenu_Construct(uint32_t self, uint32_t owner) {
    MenuInit(self, owner, 6);
    Zero32(self, {0x34, 0x38, 0x3C, 0x128, 0x12C, 0x48, 0x4C});
    at<uint8_t>(self, 0x40) = 0;
    at<uint32_t>(self, 0) = 0x00829ED8;
    at<uint8_t>(self, 0x33) = 5;
    at<uint32_t>(self, 0x44) = 0xFFFFFFFF;
    Zero32(self, {0x130, 0x134, 0x138, 0x13C, 0x140, 0x144});
    return self;
}

// the bonus menus with a picture per item: count items, an alpha of 1 (0x0083eb20) at its offset, a cleared word
// table and byte table of count entries, -1 at the selection; per menu the offsets differ
struct BonusLayout {
    uint32_t vtable;
    int32_t count;
    std::initializer_list<uint32_t> zero32;
    std::initializer_list<uint32_t> zero8;
    uint32_t alpha, none, words, bytes, words2;  // words2: a second word table (0 for none)
};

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

// UIDialog_Construct (3 items, no size, vtable 0x00829d48): two cleared string slots (+0x4c, +0x50, through
// 0x0011d5d0), three empty menu items of type 8 made for it, each item's +0x5c method given 0.6; flag 0x40, +0x54 -1
uint32_t UIDialog_Construct(uint32_t self, uint32_t owner) {
    UIMenu_Init(self, 3, owner, 0, 0, 8, 0);
    at<uint32_t>(self, 0) = 0x00829D48;
    CallReg(&X86Context::ecx, self + 0x4C, 0x0011D5D0, {0});
    CallReg(&X86Context::ecx, self + 0x50, 0x0011D5D0, {0});
    at<uint8_t>(self, 0x33) = 3;
    for (uint32_t k = 0; k < 0x0C; k += 4) {
        const uint32_t item = Call(kAlloc, {0x18});
        uint32_t made = 0;
        if (item != 0) made = CallRegs(kMenuItemInit, {{&X86Context::edi, item}, {&X86Context::eax, 8}}, {0x0082DFEB, self, 1});
        at<uint32_t>(at<uint32_t>(self, 4), k) = made;
    }
    for (int32_t i = 0; i < int32_t(at<int16_t>(self, 0x26)); i++) {
        const uint32_t item = at<uint32_t>(at<uint32_t>(self, 4), uint32_t(i) * 4);
        CallReg(&X86Context::ecx, item, at<uint32_t>(at<uint32_t>(item, 0), 0x5C), {0x3F19999A});
    }
    at<uint8_t>(self, 0x2A) |= 0x40;
    at<uint32_t>(self, 0x34) = 0;
    Zero8(self, {0x58, 0x59, 0x5A});
    Zero32(self, {0x44, 0x48});
    at<float>(self, 0x54) = g(0x0083EB34);
    SetXmm0(g(0x0083EB34));
    return self;
}

// DialogMgr_Construct: a screen manager of 2 (vtable 0x0082881c, +0x1a on) with its cleared 0x48-byte state (+0x1c)
// and two dialogs added
uint32_t DialogMgr_Construct(uint32_t self) {
    UIScreenMgr_Init(self, 2, 0);
    at<uint32_t>(self, 0) = 0x0082881C;
    at<uint8_t>(self, 0x1A) = 1;
    const uint32_t state = Call(kAlloc, {0x48});
    if (state != 0) {
        Zero32(state, {0, 4, 8, 0x0C});
        at<float>(state, 0x3C) = 0.0f;
        at<float>(state, 0x40) = 0.0f;
        Zero32(state, {0x30, 0x10, 0x14, 0x24, 0x28, 0x2C, 0x1C, 0x20});
        Zero8(state, {0x44, 0x45});
        SetXmm0(0.0f);
    }
    at<uint32_t>(self, 0x1C) = state;
    for (int k = 0; k < 2; k++) {
        const uint32_t mem = Call(kAlloc, {0x5C});
        const uint32_t dialog = mem != 0 ? UIDialog_Construct(mem, self) : 0;
        at<uint32_t>(at<uint32_t>(self, 4), at<uint32_t>(self, 0x14) * 4) = dialog;
        at<uint32_t>(self, 0x14) += 1;
    }
    at<uint8_t>(self, 0x20) = 0;
    return self;
}

// UIRoot_Construct (vtable 0x0082a5f4): its table at +0x54 set up (0x00312f60), every field cleared, +0x47 on,
// +0x50 -1, and its 0x3c-byte empty menu (vtable 0x00829280) made at +0x24
uint32_t UIRoot_Construct(uint32_t self) {
    at<uint32_t>(self, 0) = 0x0082A5F4;
    CallEax(0x00312F60, self + 0x54, {});
    Zero32(self, {0x28, 0x2C, 0x30, 0x34});
    at<uint8_t>(self, 0x43) = 0;
    at<float>(self, 0x38) = 0.0f;
    Zero8(self, {0x48, 0x49});
    at<float>(self, 0x444) = 0.0f;
    Zero8(self, {0x45, 0x44, 0x4A, 0x4B, 0x4C, 0x4D, 0x46, 0x4F, 0x4E});
    at<uint8_t>(self, 0x47) = 1;
    at<uint32_t>(self, 0x50) = 0xFFFFFFFF;
    for (uint32_t i = 0; i < 7; i++) {
        at<uint32_t>(self, 4 + i * 4) = 0;
        at<uint8_t>(self, 0x3C + i) = 0;
    }
    SetXmm0(0.0f);
    const uint32_t menu = Call(kAlloc, {0x3C});
    if (menu != 0) {
        Zero32(menu, {0x2C, 0x0C, 0x10, 0x14, 0x18, 0x04, 0x08, 0x34, 0x38});
        at<uint16_t>(menu, 0x26) = 0;
        at<uint16_t>(menu, 0x2A) = 0;
        at<uint16_t>(menu, 0x20) = 0;
        Zero8(menu, {0x30, 0x33});
        at<uint16_t>(menu, 0x28) = 1;
        at<uint16_t>(menu, 0x22) = 0xFFFF;
        at<uint16_t>(menu, 0x24) = 0xFFFF;
        at<uint8_t>(menu, 0x31) = 1;
        at<uint32_t>(menu, 0) = 0x00829280;
    }
    at<uint32_t>(self, 0x24) = menu;
    return self;
}

// in fe_panels.cpp and fe_elements.cpp
uint32_t UIText_Construct(uint32_t ecx, uint32_t edx);
uint32_t UIPicture_Init(uint32_t picture, uint32_t name);

namespace {

constexpr uint32_t X86Context::*kEax = &X86Context::eax;
constexpr uint32_t X86Context::*kEcx = &X86Context::ecx;
constexpr uint32_t X86Context::*kEdx = &X86Context::edx;

// a virtual method of obj with one argument, the vtable in vreg as the game's call has it (more registers optional)
void ScrollMethod(uint32_t obj, uint32_t X86Context::*vreg, uint32_t slot, uint32_t arg) {
    const uint32_t vt = at<uint32_t>(obj, 0);
    CallRegs(at<uint32_t>(vt, slot), {{vreg, vt}, {kEcx, obj}}, {arg});
}

// one of the scroll bar's texts: a UIText (0x98 bytes) at (x, y), depth 0, 1, scale 0.6, the colour 0 and both
// alignments 0, its arguments pushed below the frame (esp) as the game's call at ret has them
uint32_t ScrollText(uint32_t frame, uint32_t x, uint32_t y, uint32_t ret) {
    X86Context& ctx = *t_ctx;
    uint32_t text = Call(kAlloc, {0x98});
    if (text == 0) return 0;
    at<uint32_t>(frame, 0) = 0;
    const uint32_t args[8] = {text, 0, x, y, 0, 1, 0x3F19999A, 0};
    for (uint32_t i = 0; i < 8; i++) kernel::W32(frame - 0x20 + i * 4, args[i]);
    kernel::W32(frame - 0x24, ret);
    const uint32_t eax = ctx.eax, ecx = ctx.ecx, edx = ctx.edx;
    ctx.esp = frame - 0x24;
    ctx.eax = text, ctx.ecx = 0, ctx.edx = 0;
    text = UIText_Construct(0, 0);
    ctx.eax = eax, ctx.ecx = ecx, ctx.edx = edx;
    ctx.esp = frame;
    return text;
}

// the text's set-up: its +0x50 method given 0x40, its colour (+0x90) black and opaque (the dword at the frame's
// base), its +0xe4 method 0x14, then the last method (with the vtable in edx) and its argument
void ScrollTextSetup(uint32_t self, uint32_t slot, uint32_t frame, uint32_t last, uint32_t arg) {
    uint32_t text = at<uint32_t>(self, slot);
    uint32_t vt = at<uint32_t>(text, 0);
    CallRegs(at<uint32_t>(vt, 0x50), {{kEax, text}, {kEcx, text}, {kEdx, vt}}, {0x40});
    text = at<uint32_t>(self, slot);
    vt = at<uint32_t>(text, 0);
    at<uint8_t>(frame, 0) = 0;
    at<uint8_t>(frame, 1) = 0;
    at<uint8_t>(frame, 2) = 0;
    at<uint8_t>(frame, 3) = 0xFF;
    const uint32_t colour = at<uint32_t>(frame, 0);
    CallRegs(at<uint32_t>(vt, 0x90), {{kEax, vt}, {kEcx, text}, {kEdx, colour}}, {colour});
    ScrollMethod(at<uint32_t>(self, slot), kEax, 0xE4, 0x14);
    ScrollMethod(at<uint32_t>(self, slot), kEdx, last, arg);
}

// a quad's four corners (x, y, 0) at the address, x and y from the constants' addresses
void ScrollCorners(uint32_t quad, const uint32_t (&xy)[8]) {
    for (uint32_t i = 0; i < 4; i++) {
        at<float>(quad, i * 12) = g(xy[i * 2]);
        at<float>(quad, i * 12 + 4) = g(xy[i * 2 + 1]);
        at<float>(quad, i * 12 + 8) = 0.0f;
    }
}

// the colour c8 c8 c8 ff at the four corners, at the address
void ScrollColours(uint32_t colours) {
    for (uint32_t i = 0; i < 16; i++) at<uint8_t>(colours, i) = (i & 3) == 3 ? 0xFF : 0xC8;
}

// the xmm registers as the game leaves them before a picture's allocation: xmm0 0, xmm1 up from the constants
// (an address 0 leaves the register as it is)
void ScrollXmm(uint32_t x1, uint32_t x2, uint32_t x3) {
    X86Context& ctx = *t_ctx;
    const uint32_t v[4] = {0, x1, x2, x3};
    for (int r = 0; r < 4; r++) {
        if (r > 0 && v[r] == 0) continue;
        for (int i = 0; i < 4; i++) ctx.xmm[r].u[i] = 0;
        if (v[r] != 0) ctx.xmm[r].f[0] = g(v[r]);
    }
}

// one of the scroll bar's pictures (0x40 bytes) of the given name, stored in the slot, its +0x3c method given the
// quad, the colours, 1, the size and the empty string (its answer returned). The picture stays in esi as in the game
uint32_t ScrollPicture(uint32_t self, uint32_t slot, uint32_t name, uint32_t quad, uint32_t colours, uint32_t size) {
    X86Context& ctx = *t_ctx;
    uint32_t picture = Call(kAlloc, {0x40});
    if (picture != 0) {
        kernel::W32(ctx.esp - 4, name);
        ctx.esi = picture;
        const uint32_t eax = ctx.eax;
        ctx.eax = picture;
        picture = UIPicture_Init(picture, name);
        ctx.eax = eax;
    }
    at<uint32_t>(self, slot) = picture;
    const uint32_t vt = at<uint32_t>(picture, 0);
    return CallRegs(at<uint32_t>(vt, 0x3C), {{kEax, picture}, {kEcx, picture}, {kEdx, vt}}, {quad, colours, 1, size, 0x0082DFEB});
}

}  // namespace

// UIScrollBar_Construct: the front end's scroll bar (this in edi): two texts, at (0, 0) (+0x28, its +0x13c method
// 3) and at (-40, -40) (+0x2c, its +0x110 method 0.8), then its four pictures, each four corners in screen space with
// the colour c8 c8 c8 ff at each: scroll_back (+0x08, x 471..475, y 132..348, size 80), scroll_arrow_top (+0x00, a
// triangle: the tip (472.5, 125) twice, the base 467.5..477.5 at y 130), scroll_arrow_bottom (+0x04, the base at y
// 350, the tip (472.5, 355) twice) and scroll_indicator (+0x0c, x 467.5..477.5, y 130..135, size 50); +0x34 472.5
// (xmm0 too). The corners and colours are built in the game's own stack frame; eax is left as the last picture's
// method answered
uint32_t UIScrollBar_Construct(uint32_t self) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t frame = entry - 0xE4;  // sub esp, 0xe4
    ctx.esp = frame;
    at<uint32_t>(self, 0x28) = ScrollText(frame, 0, 0, 0x0032A127);
    ScrollTextSetup(self, 0x28, frame, 0x13C, 3);
    const uint32_t text = ScrollText(frame, 0xC2200000, 0xC2200000, 0x0032A1BA);
    const uint32_t ebx = ctx.ebx, esi = ctx.esi;
    kernel::W32(frame - 4, ebx);  // push ebx
    kernel::W32(frame - 8, esi);  // push esi
    ctx.esp = frame - 8;
    at<uint32_t>(self, 0x2C) = text;
    ScrollTextSetup(self, 0x2C, frame, 0x110, 0x3F4CCCCD);
    ctx.ebx = (ebx & 0xFFFFFF00u) | 0xC8;  // mov bl, 0xc8

    ScrollCorners(frame + 0x24, {0x0083EF5C, 0x0083EF58, 0x0083EF54, 0x0083EF58, 0x0083EF5C, 0x0083EF50, 0x0083EF54, 0x0083EF50});
    ScrollColours(frame + 4);
    ScrollXmm(0x0083EF50, 0x0083EF58, 0x0083EF54);
    ScrollPicture(self, 0x08, 0x0082CA98, frame + 0x24, frame + 4, 0x42A00000);
    ScrollCorners(frame + 0x84, {0x0083EF48, 0x0083EF4C, 0x0083EF48, 0x0083EF4C, 0x0083EF44, 0x0083EF3C, 0x0083EF40, 0x0083EF3C});
    ScrollXmm(0x0083EF3C, 0x0083EF40, 0);
    ScrollPicture(self, 0x00, 0x0082CA84, frame + 0x84, frame + 4, 0x42A00000);
    ScrollCorners(frame + 0x54, {0x0083EF44, 0x0083EF38, 0x0083EF40, 0x0083EF38, 0x0083EF48, 0x0083EF34, 0x0083EF48, 0x0083EF34});
    ScrollXmm(0x0083EF34, 0x0083EF48, 0);
    ScrollPicture(self, 0x04, 0x0082CA70, frame + 0x54, frame + 4, 0x42A00000);
    ScrollCorners(frame + 0xB4, {0x0083EF44, 0x0083EF3C, 0x0083EF40, 0x0083EF3C, 0x0083EF44, 0x0083EF30, 0x0083EF40, 0x0083EF30});
    ScrollColours(frame + 0x14);
    ScrollXmm(0x0083EF30, 0x0083EF3C, 0x0083EF40);
    const uint32_t result = ScrollPicture(self, 0x0C, 0x0082CA5C, frame + 0xB4, frame + 0x14, 0x42480000);

    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
    ctx.xmm[0].f[0] = g(0x0083EF48);
    at<float>(self, 0x34) = ctx.xmm[0].f[0];
    ctx.esi = esi;  // pop esi
    ctx.ebx = ebx;  // pop ebx
    ctx.esp = entry;
    return result;
}

}  // namespace decomp

namespace {

const decomp::BonusLayout kBonusConcepts{0x00828F98, 13, {0x34, 0x38, 0x3C, 0xC8, 0xCC}, {0x44, 0xC0}, 0x40, 0xC4, 0x48, 0x7C, 0x8C};
const decomp::BonusLayout kBonusCharacters{0x00829728, 7, {0x34, 0x38, 0x70, 0x6C, 0x68, 0x78, 0x7C}, {0x40}, 0x3C, 0x74, 0x44, 0x60, 0};
const decomp::BonusLayout kBonusVehicles{0x00829AB8, 6, {0x34, 0x38, 0x3C, 0x44, 0x40, 0x90, 0x94}, {0x4C, 0x88}, 0x48, 0x8C, 0x50, 0x68, 0x70};
const decomp::BonusLayout kBonusWeapons{0x00828868, 10, {0x34, 0x38, 0x3C, 0x44, 0x40, 0xB4, 0xB8}, {0x4C, 0xAC}, 0x48, 0xB0, 0x50, 0x78, 0x84};
const decomp::BonusLayout kBonusMaterials{0x0082A708, 6, {0x34, 0x38, 0x68, 0x6C, 0x70, 0x74, 0x80, 0x84, 0x78, 0x7C, 0x8C, 0x90}, {0x3C, 0x44}, 0x40, 0x88, 0x48, 0x60, 0};

}  // namespace

namespace decomp {
namespace {

constexpr uint32_t kQuadInit = 0x0005DDB0;   // nglInitQuad (quad; cdecl)
constexpr uint32_t kQuadRect = 0x0005DED0;   // nglSetQuadRect (quad, x, y, w, h; cdecl)
constexpr uint32_t kQuadDepth = 0x0005DF20;  // a quad's depth (quad, depth; cdecl)

// a screen added to the manager's table at its count (read after it was built), and the count up by one
void AddScreen(uint32_t self, uint32_t screen) {
    at<uint32_t>(at<uint32_t>(self, 4), at<uint32_t>(self, 0x14) * 4) = screen;
    at<uint32_t>(self, 0x14) += 1;
}

// a screen allocated and built by its constructor (this in ecx, the owner in eax), or none if the allocation failed
uint32_t NewScreen(uint32_t self, uint32_t size, uint32_t (*construct)(uint32_t, uint32_t)) {
    const uint32_t screen = Call(kAlloc, {size});
    return screen != 0 ? construct(screen, self) : 0;
}
uint32_t NewScreenAt(uint32_t self, uint32_t size, uint32_t fn) {
    const uint32_t screen = Call(kAlloc, {size});
    return screen != 0 ? CallRegs(fn, {{&X86Context::ecx, screen}, {&X86Context::eax, self}}, {}) : 0;
}

}  // namespace

// FrontEndMenu_Construct: the front end's screen manager (vtable 0x0082905c, room for 21 screens) and its screens: a
// blank menu (vtable 0x008297f0), the two main menus, an options menu (0x00829348), the gameplay, controller, screen,
// sound, bonus, profile and chapter menus, a grid menu (0x00828c50), the special and live menus, each added in turn;
// two full-screen quads (the left and right halves of 640 by 480) at depth 300, its fields cleared, its +0x18 method
// run, then each screen's +0x1c method
uint32_t FrontEndMenu_Construct(uint32_t self) {
    UIScreenMgr_Init(self, 0x15, 0);
    at<uint32_t>(self, 0) = 0x0082905C;

    uint32_t screen = Call(kAlloc, {0x44});
    if (screen != 0) {
        MenuInit(screen, self, 0);
        SetXmm0(0.0f);
        at<uint8_t>(screen, 0x2A) |= 0x40;
        at<uint32_t>(screen, 0) = 0x008297F0;
        at<uint8_t>(screen, 0x33) = 0;
        at<float>(screen, 0x38) = 0.0f;
        at<uint8_t>(screen, 0x3C) = 0;
        Zero32(screen, {0x40, 0x34});
    }
    AddScreen(self, screen);
    AddScreen(self, NewScreen(self, 0x4C, [](uint32_t s, uint32_t o) { return MainMenu_Construct(s, o, 0x00829B80); }));
    AddScreen(self, NewScreen(self, 0x4C, [](uint32_t s, uint32_t o) { return MainMenu_Construct(s, o, 0x00829410); }));

    screen = Call(kAlloc, {0x40});
    if (screen != 0) {
        MenuInit(screen, self, 3);
        at<uint8_t>(screen, 0x2A) |= 0x80;
        at<uint32_t>(screen, 0) = 0x00829348;
        at<uint8_t>(screen, 0x33) = 7;
        Zero32(screen, {0x34, 0x38, 0x3C});
    }
    AddScreen(self, screen);
    AddScreen(self, NewScreen(self, 0x8C, GameplayMenu_Construct));
    AddScreen(self, NewScreen(self, 0xD8, ControllerConfigMenu_Construct));
    AddScreen(self, NewScreen(self, 0x5C, ScreenMenu_Construct));
    AddScreen(self, NewScreenAt(self, 0x44, 0x00330F80));  // SoundMenu_Construct
    AddScreen(self, NewScreen(self, 0x108, [](uint32_t s, uint32_t o) { return BonusMenu_Construct(s, o, kBonusMaterials); }));
    AddScreen(self, NewScreen(self, 0xF4, [](uint32_t s, uint32_t o) { return BonusMenu_Construct(s, o, kBonusCharacters); }));
    AddScreen(self, NewScreen(self, 0x194, [](uint32_t s, uint32_t o) { return BonusMenu_Construct(s, o, kBonusWeapons); }));
    AddScreen(self, NewScreen(self, 0x1D4, [](uint32_t s, uint32_t o) { return BonusMenu_Construct(s, o, kBonusVehicles); }));
    AddScreen(self, NewScreen(self, 0x20C, [](uint32_t s, uint32_t o) { return BonusMenu_Construct(s, o, kBonusConcepts); }));

    screen = Call(kAlloc, {0x54});
    if (screen != 0) {
        UIGridMenu_Init(screen, 3, self, 0);
        at<uint32_t>(screen, 0) = 0x00828C50;
        at<uint8_t>(screen, 0x33) = 0;
        Zero32(screen, {0x34, 0x38});
        at<uint32_t>(screen, 0x48) = 0xFFFFFFFF;
        at<uint32_t>(screen, 0x50) = 1;
    }
    AddScreen(self, screen);
    AddScreen(self, NewScreen(self, 0x1B4, CreateProfileMenu_Construct));
    AddScreen(self, NewScreen(self, 0x9C, ProfileMenu_Construct));
    AddScreen(self, NewScreenAt(self, 0x44, 0x003308A0));
    AddScreen(self, NewScreen(self, 0x1B8, ChapterMenu_Construct));
    AddScreen(self, NewScreen(self, 0xDC, SpecialMaterialsMenu_Construct));
    AddScreen(self, NewScreen(self, 0x148, SpecialConceptMenu_Construct));
    AddScreen(self, NewScreen(self, 0x4C, [](uint32_t s, uint32_t o) { return LiveMenu_Construct(s, o, 0x0083C7E0, 5, true); }));

    const uint32_t left = self + 0x20, right = self + 0x84;
    Call(kQuadInit, {left});
    Call(kQuadInit, {right});
    Call(kQuadRect, {left, 0, 0, 0x44200000, 0x43A00000});
    Call(kQuadRect, {right, 0, 0x43A00000, 0x44200000, 0x43F00000});
    at<uint8_t>(self, 0xE8) = 0;
    at<uint8_t>(self, 0xF5) = 1;
    at<uint8_t>(self, 0xF4) = 0;
    Zero32(self, {0xF0, 0xEC, 0x1C});
    at<uint32_t>(self, 0x0C) = 0xFFFFFFFF;
    Method(self, 0x18);
    for (int32_t i = 0; i < at<int32_t>(self, 0x14); i++) Method(at<uint32_t>(at<uint32_t>(self, 4), uint32_t(i) * 4), 0x1C);
    Call(kQuadDepth, {left, 0x43960000});
    Call(kQuadDepth, {right, 0x43960000});
    return self;
}

}  // namespace decomp

// this in esi, the item count in edi; owner, width, height, word and flags on the stack (ret 0x14)
DECOMP_FUNC(00315210) {
    ctx.eax = decomp::UIMenu_Init(ctx.esi, int32_t(ctx.edi), decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                  uint16_t(decomp::Arg(ctx, 3)), decomp::Arg(ctx, 4));
    ctx.esp += 4 + 0x14;
}

// this in esi, the item count in edi; owner and flags on the stack (ret 8)
DECOMP_FUNC(00331DC0) {
    ctx.eax = decomp::UIGridMenu_Init(ctx.esi, int32_t(ctx.edi), decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// this in esi, the count in eax; one stack argument (ret 4)
DECOMP_FUNC(003147D0) {
    ctx.eax = decomp::UIScreenMgr_Init(ctx.esi, ctx.eax, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the menu constructors: the new object in ecx, its owner in eax
#define MENU_CTOR(addr, call)                 \
    DECOMP_FUNC(addr) {                       \
        const uint32_t self = ctx.ecx;        \
        const uint32_t owner = ctx.eax;       \
        ctx.eax = (call);                     \
        (void)self, (void)owner;              \
        decomp::ReturnCdecl(ctx);             \
    }

MENU_CTOR(003315E0, decomp::AdvancedOptionsMenu_Construct(self, owner))
MENU_CTOR(00330FD0, decomp::ScreenMenu_Construct(self, owner))
MENU_CTOR(00335570, decomp::CreateProfileMenu_Construct(self, owner))
MENU_CTOR(00223E80, decomp::LiveMenu_Construct(self, owner, 0x0083C8E0, 9, false))
MENU_CTOR(00223ED0, decomp::LiveMenu_Construct(self, owner, 0x0083C7E0, 5, true))
MENU_CTOR(00331210, decomp::MainMenu_Construct(self, owner, 0x00829410))
MENU_CTOR(003312F0, decomp::MainMenu_Construct(self, owner, 0x00829B80))
MENU_CTOR(003305E0, decomp::SpecialMaterialsMenu_Construct(self, owner))
MENU_CTOR(00331150, decomp::GameplayMenu_Construct(self, owner))
MENU_CTOR(00333380, decomp::ChapterMenu_Construct(self, owner))
MENU_CTOR(003310D0, decomp::ControllerConfigMenu_Construct(self, owner))
MENU_CTOR(00330560, decomp::SpecialConceptMenu_Construct(self, owner))
MENU_CTOR(00330AB0, decomp::BonusMenu_Construct(self, owner, kBonusConcepts))
MENU_CTOR(00330D60, decomp::BonusMenu_Construct(self, owner, kBonusCharacters))
MENU_CTOR(00330BB0, decomp::BonusMenu_Construct(self, owner, kBonusVehicles))
MENU_CTOR(00330C40, decomp::BonusMenu_Construct(self, owner, kBonusWeapons))
MENU_CTOR(00330DE0, decomp::BonusMenu_Construct(self, owner, kBonusMaterials))
MENU_CTOR(00330E80, decomp::LoadMaubeugeMenu_Construct(self, owner))
MENU_CTOR(00330730, decomp::AutosaveMenu_Construct(self, owner))
MENU_CTOR(003308F0, decomp::ProfileMenu_Construct(self, owner))
MENU_CTOR(00330820, decomp::MissionSuccessFailMenu_Construct(self, owner))
MENU_CTOR(00331920, decomp::UIDialog_Construct(self, owner))

// the dialog manager in eax
DECOMP_FUNC(00331CB0) {
    ctx.eax = decomp::DialogMgr_Construct(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the root in esi
DECOMP_FUNC(00331E90) {
    ctx.eax = decomp::UIRoot_Construct(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the scroll bar in edi
DECOMP_FUNC(0032A0E0) {
    ctx.eax = decomp::UIScrollBar_Construct(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the manager on the stack (ret 4)
DECOMP_FUNC(00336AD0) {
    ctx.eax = decomp::FrontEndMenu_Construct(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}
