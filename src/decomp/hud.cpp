// The HUD's manager and its components (health, ammo, grenades, stance, hint, compass, the tank's parts), decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The components are C++ objects of the game: +0 the vtable, +4 visible (a byte), then pointers to the UI elements
// they draw (vtable +0x44 draws a picture, +0x3c a text). Their methods are thiscall (the object in ecx).
#include "decomp/decomp.h"

namespace decomp {
namespace {

// the game's stack depth for the life of the scope with one register pushed there, as the game's push does, so that
// the calls made meanwhile run as deep as the game's own
struct Pushed {
    uint32_t saved;
    explicit Pushed(uint32_t value) : saved(t_ctx->esp) {
        t_ctx->esp -= 4;
        kernel::W32(t_ctx->esp, value);
    }
    ~Pushed() { t_ctx->esp = saved; }
};

// a method of a game object by its vtable slot (thiscall: the object in ecx)
uint32_t VCall(uint32_t object, uint32_t slot, std::initializer_list<uint32_t> args = {}) {
    return CallReg(&X86Context::ecx, object, at<uint32_t>(at<uint32_t>(object, 0), slot), args);
}

// a UI element's draw: a picture (vtable +0x44) or a text (+0x3c)
void Draw(uint32_t element) { VCall(element, 0x44); }
void DrawText(uint32_t element) { VCall(element, 0x3C); }

bool Visible(uint32_t self) { return at<uint8_t>(self, 4) != 0; }
// the component's own "shown" test (vtable +0x10), a byte
bool Shown(uint32_t self) { return (VCall(self, 0x10) & 0xFF) != 0; }
uint32_t Element(uint32_t self, uint32_t offset) { return at<uint32_t>(self, offset); }

}  // namespace

// the tank icon: its two pictures (+8, +0xc)
void HudCompTankIcon_Draw(uint32_t self) {
    Pushed esi(self);
    if (!Visible(self)) return;
    Draw(Element(self, 8));
    Draw(Element(self, 0xC));
}

// the tank's shells: the loaded picture (+8) while +0x10 is set, else the empty one (+0xc); nothing without +8
void HudCompTankShells_Draw(uint32_t self) {
    if (!Visible(self) || Element(self, 8) == 0) return;
    Draw(Element(self, at<uint8_t>(self, 0x10) ? 8 : 0xC));
}

// the tank's health: the bar's back (+0xc), the bar (+8), the frame (+0x10); nothing without +0xc
void HudCompTankHealth_Draw(uint32_t self) {
    Pushed esi(self);
    if (!Visible(self) || Element(self, 0xC) == 0) return;
    Draw(Element(self, 0xC));
    Draw(Element(self, 8));
    Draw(Element(self, 0x10));
}

// the weapon's name (a text, +8) and its picture (+0xc) while shown and not hidden by +0x14
void HudCompWeaponName_Draw(uint32_t self) {
    Pushed esi(self);
    if (!Shown(self) || at<uint8_t>(self, 0x14)) return;
    DrawText(Element(self, 8));
    Draw(Element(self, 0xC));
}

// the stance: the picture pair of the current stance (+0x24, 8 bytes a stance from +8), its second picture only
// while +0x30 is set
void HudCompStance_Draw(uint32_t self) {
    Pushed esi(self);
    if (!Visible(self)) return;
    Draw(Element(self, 8 + uint32_t(at<int32_t>(self, 0x24)) * 8));
    if (!at<uint8_t>(self, 0x30)) return;
    Draw(Element(self, 0xC + uint32_t(at<int32_t>(self, 0x24)) * 8));
}

// the grenades: two pictures (+8, +0xc) and the count (a text, +0x10), unless hidden by +0x18
void HudCompGrenades_Draw(uint32_t self) {
    Pushed esi(self);
    if (!Visible(self) || at<uint8_t>(self, 0x18)) return;
    Draw(Element(self, 8));
    Draw(Element(self, 0xC));
    DrawText(Element(self, 0x10));
}

// the ammo: its picture (+8) and the two counts (texts, +0xc and +0x10), unless hidden by +0x1c
void HudCompAmmo_Draw(uint32_t self) {
    Pushed esi(self);
    if (!Visible(self) || at<uint8_t>(self, 0x1C)) return;
    Draw(Element(self, 8));
    DrawText(Element(self, 0xC));
    DrawText(Element(self, 0x10));
}

// the hint: the button's picture (+0x21c, one of 0x84 from +8) and the hint's text (+0x218), while shown and not
// hidden by +0x224
void HudCompHint_Draw(uint32_t self) {
    Pushed esi(self);
    if (!Shown(self) || at<uint8_t>(self, 0x224)) return;
    const int32_t button = at<int32_t>(self, 0x21C);
    if (button >= 0 && button < 0x84) Draw(Element(self, 8 + uint32_t(button) * 4));
    DrawText(Element(self, 0x218));
}

// the health: the damage overlay (+8) while the damage (+0x18) is above 0 ([0x83eafc]), the two bar pictures (+0xc,
// +0x10), the flash (+0x14) while +0x20 is set
void HudCompHealth_Draw(uint32_t self) {
    Pushed esi(self);
    if (!Visible(self)) return;
    if (at<float>(self, 0x18) > g(0x0083EAFC)) Draw(Element(self, 8));
    Draw(Element(self, 0xC));
    Draw(Element(self, 0x10));
    if (at<uint8_t>(self, 0x20)) Draw(Element(self, 0x14));
}

// the grenade cooking meter: six pictures (+8..+0x1c) and the grenade (+0x20), unless hidden by +0x2d
void HudCompGrenadeCook_Draw(uint32_t self) {
    Pushed ebx(self);
    if (!Visible(self) || at<uint8_t>(self, 0x2D)) return;
    Pushed esi(0), edi(0);
    for (uint32_t i = 0; i < 6; i++) Draw(Element(self, 8 + i * 4));
    Draw(Element(self, 0x20));
}

}  // namespace decomp

// the component in ecx in each of these
DECOMP_FUNC(00311330) {
    decomp::HudCompTankIcon_Draw(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(003113A0) {
    decomp::HudCompTankShells_Draw(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(003113D0) {
    decomp::HudCompTankHealth_Draw(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00311400) {
    decomp::HudCompWeaponName_Draw(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(003116C0) {
    decomp::HudCompStance_Draw(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00311610) {
    decomp::HudCompGrenades_Draw(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00311640) {
    decomp::HudCompAmmo_Draw(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(003110E0) {
    decomp::HudCompHint_Draw(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00311670) {
    decomp::HudCompHealth_Draw(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(003115B0) {
    decomp::HudCompGrenadeCook_Draw(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}
