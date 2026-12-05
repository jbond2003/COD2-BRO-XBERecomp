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

// a component shown or hidden (+4)
void HudComponent_SetVisible(uint32_t self, uint32_t on) { at<uint8_t>(self, 4) = uint8_t(on); }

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

// the tank's reticle (+8) while the player is in a vehicle (pm_flags 0x972610 bit 0x100000) and not in its third
// person view (0x972a38 == 1); with a lock (+0x40 >= 0) the four corner pictures (+0xc..+0x18) too
void HudCompTankReticle_Draw(uint32_t self) {
    Pushed esi(self);
    if (!Visible(self) || Element(self, 8) == 0) return;
    if (!(title_global<uint32_t>(0x00972610) & 0x100000) || title_global<int32_t>(0x00972A38) == 1) return;
    Draw(Element(self, 8));
    if (at<int32_t>(self, 0x40) < 0) return;
    Pushed edi(0);
    for (uint32_t i = 0; i < 4; i++) Draw(Element(self, 0xC + i * 4));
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

// the compass: with only the objectives shown (+0x3c) their markers alone (0x311270, edi the compass); else its three
// pictures (+8, +0xc, +0x10), the actors' markers (0x317e50, ebx), the firing enemies' (0x317f00, ebx; while
// 0x94d7d4 == 1), the tanks' (0x317d90, eax) and the objectives'
void HudCompCompass_Draw(uint32_t self) {
    Pushed edi(self);
    if (!Visible(self)) return;
    if (at<uint8_t>(self, 0x3C)) {
        CallReg(&X86Context::edi, self, 0x00311270, {});
        return;
    }
    Pushed ebx(t_ctx->ebx);
    Draw(Element(self, 8));
    Draw(Element(self, 0xC));
    Draw(Element(self, 0x10));
    CallRegs(0x00317E50, {{&X86Context::ebx, self}, {&X86Context::edi, self}}, {});
    if (title_global<int32_t>(0x0094D7D4) == 1)
        CallRegs(0x00317F00, {{&X86Context::ebx, self}, {&X86Context::edi, self}}, {});
    CallRegs(0x00317D90, {{&X86Context::eax, self}, {&X86Context::ebx, self}, {&X86Context::edi, self}}, {});
    CallRegs(0x00311270, {{&X86Context::eax, self}, {&X86Context::ebx, self}, {&X86Context::edi, self}}, {});
}

// the compass's update: unless only the objectives show (+0x3c), the needle (0x3180a0, esi), the actors' markers
// (0x339830, eax), the firing enemies' (0x337b70, the compass on the stack; while 0x94d7d4 == 1) and the tanks'
// (0x339450, eax); then the objectives' (0x3379b0, eax)
void HudCompCompass_Update(uint32_t self) {
    Pushed esi(self);
    if (!Visible(self)) return;
    if (!at<uint8_t>(self, 0x3C)) {
        CallRegs(0x003180A0, {{&X86Context::esi, self}}, {});
        CallRegs(0x00339830, {{&X86Context::eax, self}, {&X86Context::esi, self}}, {});
        if (title_global<int32_t>(0x0094D7D4) == 1) CallRegs(0x00337B70, {{&X86Context::esi, self}}, {self});
        CallRegs(0x00339450, {{&X86Context::eax, self}, {&X86Context::esi, self}}, {});
    }
    CallRegs(0x003379B0, {{&X86Context::eax, self}, {&X86Context::esi, self}}, {});
}

// a meter of 12 pips (pairs of on and off pictures from +0xc): the first `count` on (vtable +0x34 with 1 on the first,
// 0 on the second), the rest off. The game stores each flag byte into the count's own argument word (arg) and passes
// the whole word, so the upper bytes are the count's.
void HudCompMeter_SetCount(uint32_t self, uint32_t arg) {
    Pushed ebp(t_ctx->ebp), edi(t_ctx->edi);
    if (Element(self, 8) == 0) return;
    const int32_t count = int32_t(kernel::R32(arg));
    Pushed ebx(t_ctx->ebx), esi(t_ctx->esi);
    for (int32_t i = 0; i < 12; i++) {
        const uint8_t on = i < count ? 1 : 0;
        at<uint8_t>(arg, 0) = on;
        const uint32_t word = kernel::R32(arg);
        VCall(Element(self, 0xC + uint32_t(i) * 8), 0x34, {word});
        VCall(Element(self, 0x10 + uint32_t(i) * 8), 0x34, {(word & 0xFFFFFF00u) | (on ? 0u : 1u)});
    }
}

// the attached component (+0x3c) destroyed (its deleting destructor, vtable +0, with 1) and let go, +0x44 cleared
void HudManager_Detach(uint32_t self) {
    Pushed esi(self);
    const uint32_t component = Element(self, 0x3C);
    at<uint32_t>(self, 0x44) = 0;
    if (component != 0) VCall(component, 0, {1});
    at<uint32_t>(self, 0x3C) = 0;
}

}  // namespace decomp

// the component in ecx, the flag on the stack (ret 4)
DECOMP_FUNC(00011FC0) {
    decomp::HudComponent_SetVisible(ctx.ecx, decomp::Arg(ctx, 0) & 0xFF);
    ctx.esp += 4 + 4;
}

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

DECOMP_FUNC(00311350) {
    decomp::HudCompTankReticle_Draw(ctx.ecx);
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

DECOMP_FUNC(00318040) {
    decomp::HudCompCompass_Draw(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the compass in ecx, the frame time on the stack unused (ret 4)
DECOMP_FUNC(00339C30) {
    decomp::HudCompCompass_Update(ctx.ecx);
    ctx.esp += 4 + 4;
}

// the meter in eax, the count on the stack (ret 4)
DECOMP_FUNC(00311090) {
    decomp::HudCompMeter_SetCount(ctx.eax, ctx.esp + 4);
    ctx.esp += 4 + 4;
}

// the manager in ecx, one unused stack argument (ret 4)
DECOMP_FUNC(00311AE0) {
    decomp::HudManager_Detach(ctx.ecx);
    ctx.esp += 4 + 4;
}
