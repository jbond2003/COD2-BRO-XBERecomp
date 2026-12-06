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

// a picture's x for the screen's aspect (0x3166a0: al wide or not, edx the picture, xmm0 the centre x; only al is read)
uint32_t ScaleXForAspect(uint32_t wide_byte, uint32_t picture, float center_x) {
    X86Context& ctx = *t_ctx;
    ctx.xmm[0].u[0] = Bits(center_x), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    return CallRegs(0x003166A0, {{&X86Context::eax, wide_byte}, {&X86Context::edx, picture}}, {});
}

// the tank's shells for a wide screen or not: both pictures (+8, +0xc) about the centre x
uint32_t HudCompTankShells_SetWidescreen(uint32_t self, uint32_t wide, float center_x) {
    X86Context& ctx = *t_ctx;
    Pushed push_ebx(ctx.ebx), push_esi(self);
    ctx.xmm[3].u[0] = Bits(center_x), ctx.xmm[3].u[1] = 0, ctx.xmm[3].u[2] = 0, ctx.xmm[3].u[3] = 0;
    ScaleXForAspect(wide & 0xFF, Element(self, 8), center_x);
    return ScaleXForAspect(wide & 0xFF, Element(self, 0xC), center_x);
}

// an icon with a count for a wide screen or not: both pictures (+8, +0xc) about the centre x, when it has +0xc
uint32_t HudCompIconCount_SetWidescreen(uint32_t self, uint32_t wide, float center_x) {
    X86Context& ctx = *t_ctx;
    Pushed push_esi(self);
    if (Element(self, 0xC) == 0) return 0;
    Pushed push_ebx(ctx.ebx);
    ctx.xmm[3].u[0] = Bits(center_x), ctx.xmm[3].u[1] = 0, ctx.xmm[3].u[2] = 0, ctx.xmm[3].u[3] = 0;
    ScaleXForAspect(wide & 0xFF, Element(self, 8), center_x);
    return ScaleXForAspect(wide & 0xFF, Element(self, 0xC), center_x);
}

// the compass for a wide screen or not: the needle (+8) reset (+0x90) and turned to the heading (+0x38, degrees to
// radians by 0x83edd8; +0x4c with 1); on a wide screen it is scaled about (50, its y) (+0xa0 gives the y on the x87
// stack; +0x50 with 50, y, 0.75, 1, 1); then both pictures (+0xc, +0x10) about the centre x
uint32_t HudCompCompass_SetWidescreen(uint32_t self, uint32_t wide, float center_x) {
    X86Context& ctx = *t_ctx;
    Pushed push_ebx(ctx.ebx), push_esi(self);
    {
        const uint32_t needle = Element(self, 8);
        const uint32_t vt = at<uint32_t>(needle, 0);
        CallRegs(at<uint32_t>(vt, 0x90), {{&X86Context::ecx, needle}, {&X86Context::eax, vt}}, {});
    }
    {
        const uint32_t needle = Element(self, 8);
        const float angle = at<float>(self, 0x38) * g(0x0083EDD8);
        ctx.xmm[0].u[0] = Bits(angle), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
        const uint32_t vt = at<uint32_t>(needle, 0);
        CallRegs(at<uint32_t>(vt, 0x4C), {{&X86Context::ecx, needle}, {&X86Context::edx, vt}}, {Bits(angle), 1});
    }
    if (wide & 0xFF) {
        Pushed push_edi(ctx.edi);
        const uint32_t needle = Element(self, 8);
        const uint32_t vt = at<uint32_t>(needle, 0);
        CallRegs(at<uint32_t>(vt, 0xA0), {{&X86Context::ecx, needle}, {&X86Context::edx, vt}, {&X86Context::eax, needle},
                                          {&X86Context::edi, vt}},
                 {});
        const float y = float(X87_ST(0));
        x87_pop(ctx);
        CallRegs(at<uint32_t>(vt, 0x50), {{&X86Context::ecx, Element(self, 8)}, {&X86Context::edi, vt}},
                 {0x42480000, Bits(y), 0x3F400000, 0x3F800000, 1});
    }
    ctx.xmm[3].u[0] = Bits(center_x), ctx.xmm[3].u[1] = 0, ctx.xmm[3].u[2] = 0, ctx.xmm[3].u[3] = 0;
    ScaleXForAspect(wide & 0xFF, Element(self, 0xC), center_x);
    return ScaleXForAspect(wide & 0xFF, Element(self, 0x10), center_x);
}

// HudCompCompass's constructor (this in edx): visible, its vtable 0x82884c, the pictures (+8..+0x30) none, the
// heading and +0x34 zero, the marker lists (actors +0x40, firing enemies +0x540, +0xa40, tanks +0xe28, objectives
// +0x1210) and the counts after them cleared. eax this, ecx 0 and xmm0 zero as the game leaves them
uint32_t HudCompCompass_Ctor(uint32_t self) {
    for (uint32_t o = 8; o <= 0x30; o += 4) at<uint32_t>(self, o) = 0;
    at<uint8_t>(self, 0x3C) = 0;
    at<uint8_t>(self, 4) = 1;
    at<uint32_t>(self, 0) = 0x0082884C;
    at<float>(self, 0x34) = 0.0f;
    at<float>(self, 0x38) = 0.0f;
    std::memset(kernel::HostPtr(self + 0x40), 0, 0x500);
    std::memset(kernel::HostPtr(self + 0x540), 0, 0x500);
    std::memset(kernel::HostPtr(self + 0xA40), 0, 0x3E8);
    std::memset(kernel::HostPtr(self + 0xE28), 0, 0x3E8);
    std::memset(kernel::HostPtr(self + 0x1210), 0, 0x1C0);
    at<uint16_t>(self, 0x13D0) = 0;
    at<uint16_t>(self, 0x13D2) = 0;
    at<uint32_t>(self, 0x13D4) = 0;
    at<uint32_t>(self, 0x13D8) = 0;
    X86Context& ctx = *t_ctx;
    ctx.ecx = 0;
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
    return self;
}

// a marker's angle on the compass: the view's yaw (0x972bf4) less the marker's, through the 16-bit angle (182.04 per
// degree 0x83ebd8, & 0xffff, 360 / 65536 0x83ebd4)
float CompassMarkerAngle(float yaw) {
    float d = g(0x00972BF4) - yaw;
    d = d * g(0x0083EBD8);
    const int32_t n = sse_cvtt(d) & 0xFFFF;
    return float(n) * g(0x0083EBD4);
}

// the actor markers (+0x40) or the firing enemies (+0x540), 32 of 0x28 bytes (+0 x, +4 y, +8 alpha, +0xc shown, +0x14
// yaw), each drawn with the list's picture (+0x14 or +0x2c)
void HudCompCompass_DrawMarkers(uint32_t self, uint32_t list, uint32_t picture) {
    for (uint32_t i = 0; i < 32; i++) {
        const uint32_t m = self + list + i * 0x28;
        if (at<uint8_t>(m, 0xC) == 0) continue;
        const uint32_t pic = at<uint32_t>(self, picture);
        const uint32_t vt = at<uint32_t>(pic, 0);
        CallRegs(at<uint32_t>(vt, 0x90), {{&X86Context::ecx, pic}, {&X86Context::eax, vt}}, {});
        const float angle = CompassMarkerAngle(at<float>(m, 0x14));
        t_ctx->xmm[0].u[0] = Bits(angle);
        const uint32_t vt1 = at<uint32_t>(pic, 0);
        CallRegs(at<uint32_t>(vt1, 0x8C), {{&X86Context::ecx, pic}, {&X86Context::edx, vt1}, {&X86Context::eax, at<uint32_t>(m, 4)}},
                 {at<uint32_t>(m, 0), at<uint32_t>(m, 4)});
        float r = angle * g(0x0083ED00);
        r = r / g(0x0083EB60);
        t_ctx->xmm[0].u[0] = Bits(r);
        const uint32_t vt2 = at<uint32_t>(pic, 0);
        CallRegs(at<uint32_t>(vt2, 0x4C), {{&X86Context::ecx, pic}, {&X86Context::edx, vt2}}, {Bits(r), 1});
        const uint32_t alpha = at<uint32_t>(m, 8);
        const uint32_t vt3 = at<uint32_t>(pic, 0);
        CallRegs(at<uint32_t>(vt3, 0x78), {{&X86Context::ecx, pic}, {&X86Context::eax, vt3}}, {alpha});
        const uint32_t vt4 = at<uint32_t>(pic, 0);
        CallRegs(at<uint32_t>(vt4, 0x44), {{&X86Context::ecx, pic}, {&X86Context::edx, vt4}}, {});
    }
}

// the tank markers (+0xe28, 25 of 0x28 bytes, the same fields and their own picture at +0x24), turned a further 90
// degrees (0x83eb64)
void HudCompCompass_DrawTankMarkers(uint32_t self) {
    for (uint32_t i = 0; i < 25; i++) {
        const uint32_t m = self + 0xE28 + i * 0x28;
        if (at<uint8_t>(m, 0xC) == 0 || at<uint32_t>(m, 0x24) == 0) continue;
        const uint32_t pic = at<uint32_t>(m, 0x24);
        const float angle = CompassMarkerAngle(at<float>(m, 0x14));
        t_ctx->xmm[0].u[0] = Bits(angle);
        const uint32_t vt = at<uint32_t>(pic, 0);
        CallRegs(at<uint32_t>(vt, 0x90), {{&X86Context::ecx, pic}, {&X86Context::edx, vt}}, {});
        const uint32_t x = at<uint32_t>(m, 0), y = at<uint32_t>(m, 4);
        const uint32_t vt1 = at<uint32_t>(pic, 0);
        CallRegs(at<uint32_t>(vt1, 0x8C), {{&X86Context::ecx, pic}, {&X86Context::eax, vt1}, {&X86Context::edx, x}}, {x, y});
        float r = angle + g(0x0083EB64);
        r = r * g(0x0083ED00);
        r = r / g(0x0083EB60);
        t_ctx->xmm[0].u[0] = Bits(r);
        const uint32_t vt2 = at<uint32_t>(pic, 0);
        CallRegs(at<uint32_t>(vt2, 0x4C), {{&X86Context::ecx, pic}, {&X86Context::eax, vt2}}, {Bits(r), 1});
        const uint32_t alpha = at<uint32_t>(m, 8);
        const uint32_t vt3 = at<uint32_t>(pic, 0);
        CallRegs(at<uint32_t>(vt3, 0x78), {{&X86Context::ecx, pic}, {&X86Context::edx, vt3}, {&X86Context::eax, alpha}}, {alpha});
        const uint32_t vt4 = at<uint32_t>(pic, 0);
        CallRegs(at<uint32_t>(vt4, 0x44), {{&X86Context::ecx, pic}, {&X86Context::edx, vt4}}, {});
    }
}

// the objective markers (+0x1210, 16 of 0x1c bytes: +0 x, +4 y, +8 alpha, +0xc shown, +0x10 the arrow's alpha, +0x14
// its angle, +0x18 the arrow shown, +0x19 and +0x1a the kind): each placed and drawn with the picture of its kind (+0x20,
// +0x24, else +0x28), then with the arrow shown the arrow picture (+0x1c) reset, faded, placed, turned (+0x5c with 1)
// and drawn
void HudCompCompass_DrawMarkerList(uint32_t self) {
    constexpr auto kEcx = &X86Context::ecx;
    constexpr auto kEax = &X86Context::eax;
    constexpr auto kEdx = &X86Context::edx;
    for (uint32_t i = 0; i < 16; i++) {
        const uint32_t m = self + 0x1210 + i * 0x1C;
        if (at<uint8_t>(m, 0xC) == 0) continue;
        const uint32_t pic = at<uint8_t>(m, 0x19) ? Element(self, 0x20) : at<uint8_t>(m, 0x1A) ? Element(self, 0x24) : Element(self, 0x28);
        if (pic != 0) {
            const uint32_t vt = at<uint32_t>(pic, 0);
            CallRegs(at<uint32_t>(vt, 0x8C), {{kEcx, pic}, {kEax, vt}}, {at<uint32_t>(m, 0), at<uint32_t>(m, 4)});
            const uint32_t vt1 = at<uint32_t>(pic, 0);
            CallRegs(at<uint32_t>(vt1, 0x78), {{kEcx, pic}, {kEax, vt1}}, {at<uint32_t>(m, 8)});
            const uint32_t vt2 = at<uint32_t>(pic, 0);
            CallRegs(at<uint32_t>(vt2, 0x44), {{kEcx, pic}, {kEdx, vt2}}, {});
        }
        if (at<uint8_t>(m, 0x18) == 0) continue;
        uint32_t arrow = Element(self, 0x1C);
        uint32_t vt = at<uint32_t>(arrow, 0);
        CallRegs(at<uint32_t>(vt, 0x90), {{kEcx, arrow}, {kEax, vt}}, {});
        arrow = Element(self, 0x1C);
        vt = at<uint32_t>(arrow, 0);
        CallRegs(at<uint32_t>(vt, 0x78), {{kEcx, arrow}, {kEdx, vt}, {kEax, at<uint32_t>(m, 0x10)}}, {at<uint32_t>(m, 0x10)});
        arrow = Element(self, 0x1C);
        vt = at<uint32_t>(arrow, 0);
        CallRegs(at<uint32_t>(vt, 0x8C), {{kEcx, arrow}, {kEdx, vt}, {kEax, at<uint32_t>(m, 0)}}, {at<uint32_t>(m, 0), at<uint32_t>(m, 4)});
        arrow = Element(self, 0x1C);
        vt = at<uint32_t>(arrow, 0);
        CallRegs(at<uint32_t>(vt, 0x5C), {{kEcx, arrow}, {kEdx, vt}, {kEax, at<uint32_t>(m, 0x14)}}, {at<uint32_t>(m, 0x14), 1});
        arrow = Element(self, 0x1C);
        vt = at<uint32_t>(arrow, 0);
        CallRegs(at<uint32_t>(vt, 0x44), {{kEcx, arrow}, {kEdx, vt}}, {});
    }
}

// an icon with a count: its count (+0x10, one more with the extra icon +0x14) of icons in rows of 8 leftwards and
// upwards from (580, 410), 24 pixels apart; the extra one (+0x18 its place) drawn with the second picture (+0xc),
// the others with the first (+8); nothing when hidden or without the second picture
void HudCompIconCount_Draw(uint32_t self) {
    if (!Visible(self) || Element(self, 0xC) == 0) return;
    int32_t n = at<int32_t>(self, 0x10);
    if (at<uint8_t>(self, 0x14)) n++;
    for (int32_t i = 0; i < n; i++) {
        const uint32_t col = uint32_t(i) % 8, row = uint32_t(i) / 8;
        const float x = float(int32_t(0x244 - col * 24));
        const float y = float(int32_t(0x19A - row * 24));
        const bool extra = at<uint8_t>(self, 0x14) && uint32_t(i) == at<uint32_t>(self, 0x18);
        const uint32_t pic = Element(self, extra ? 0xC : 8);
        const uint32_t vt = at<uint32_t>(pic, 0);
        CallRegs(at<uint32_t>(vt, 0x8C), {{&X86Context::ecx, pic}, {extra ? &X86Context::edx : &X86Context::eax, vt}},
                 {Bits(x), Bits(y)});
        const uint32_t pic2 = Element(self, extra ? 0xC : 8);
        const uint32_t vt2 = at<uint32_t>(pic2, 0);
        CallRegs(at<uint32_t>(vt2, 0x44), {{&X86Context::ecx, pic2}, {extra ? &X86Context::edx : &X86Context::eax, vt2}}, {});
    }
}

// HudCompMeter's constructor: visible, its vtable 0x8299b8, no panel (+8), the 12 pip pairs (+0xc..) empty,
// +0xe4, +0xe8 and the float +0xec zero
void HudCompMeter_Ctor(uint32_t self) {
    at<uint8_t>(self, 4) = 1;
    at<uint32_t>(self, 0) = 0x008299B8;
    at<uint32_t>(self, 8) = 0;
    for (uint32_t i = 0; i < 12; i++) {
        at<uint32_t>(self, 0xC + i * 8) = 0;
        at<uint32_t>(self, 0x10 + i * 8) = 0;
    }
    at<uint32_t>(self, 0xE4) = 0;
    at<uint32_t>(self, 0xE8) = 0;
    at<float>(self, 0xEC) = 0.0f;
}

// a panel's picture by name (0x321650: eax the panel, the name on the stack)
uint32_t FindPicture(uint32_t panel, uint32_t name) { return CallEax(0x00321650, panel, {name}); }

// the tank's shells from the panel: the loaded (0x82dd8c) and empty (0x82dd7c) pictures
uint32_t HudCompTankShells_Setup(uint32_t self, uint32_t panel) {
    Pushed push_esi(self), push_edi(panel);
    at<uint32_t>(self, 8) = FindPicture(panel, 0x0082DD8C);
    const uint32_t empty = FindPicture(panel, 0x0082DD7C);
    at<uint32_t>(self, 0xC) = empty;
    return empty;
}

// the grenades from the panel: two pictures (0x82dec8, 0x82deb8) and the count's text (0x3215c0, ebx the name 0x82dea8)
uint32_t HudCompGrenades_Setup(uint32_t self, uint32_t panel) {
    Pushed push_ebx(t_ctx->ebx), push_esi(self), push_edi(panel);
    at<uint32_t>(self, 8) = FindPicture(panel, 0x0082DEC8);
    at<uint32_t>(self, 0xC) = FindPicture(panel, 0x0082DEB8);
    const uint32_t count = CallRegs(0x003215C0, {{&X86Context::ebx, 0x0082DEA8}}, {panel});
    at<uint32_t>(self, 0x10) = count;
    return count;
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

// the component in ecx; the flag and the centre x on the stack (ret 8); eax as the last call left it
DECOMP_FUNC(00318750) {
    ctx.eax = decomp::HudCompTankShells_SetWidescreen(ctx.ecx, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1));
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(00317550) {
    ctx.eax = decomp::HudCompIconCount_SetWidescreen(ctx.ecx, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1));
    ctx.esp += 4 + 8;
}

// the meter in eax, which it returns; xmm0 left zero
DECOMP_FUNC(00317BD0) {
    decomp::HudCompMeter_Ctor(ctx.eax);
    ctx.xmm[0].u[0] = 0, ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// the component in ecx, the panel on the stack (ret 4); eax the last element found
DECOMP_FUNC(003242B0) {
    ctx.eax = decomp::HudCompTankShells_Setup(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00324480) {
    ctx.eax = decomp::HudCompGrenades_Setup(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the compass in ecx; the flag and the centre x on the stack (ret 8); eax as the last call left it
DECOMP_FUNC(00317FB0) {
    ctx.eax = decomp::HudCompCompass_SetWidescreen(ctx.ecx, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1));
    ctx.esp += 4 + 8;
}

// this in edx; eax this
DECOMP_FUNC(00318400) {
    ctx.eax = decomp::HudCompCompass_Ctor(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the compass in ebx
DECOMP_FUNC(00317E50) {
    decomp::HudCompCompass_DrawMarkers(ctx.ebx, 0x40, 0x14);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00317F00) {
    decomp::HudCompCompass_DrawMarkers(ctx.ebx, 0x540, 0x2C);
    decomp::ReturnCdecl(ctx);
}

// the compass in eax
DECOMP_FUNC(00317D90) {
    decomp::HudCompCompass_DrawTankMarkers(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the compass in edi
DECOMP_FUNC(00311270) {
    decomp::HudCompCompass_DrawMarkerList(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// this in ecx
DECOMP_FUNC(00310B80) {
    decomp::HudCompIconCount_Draw(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}
