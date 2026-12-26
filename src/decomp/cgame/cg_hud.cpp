// cgame / cg_hud: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include "decomp/regs.h"
#include <cmath>

// ---- from cg_hud.cpp ----
// The client game's HUD, decompiled. Adapted from cgame.cpp of SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); names and addresses are his. His side anchoring for wide screens is
// left out: this port's ultrawide HUD (src/game/ultrawide.cpp) places these texts where the game draws them.
namespace decomp {

// a HUD component's colour (the manager's components from +8, the component's SetColor, virtual +0x70) from the
// four colours green, green-yellow (0x7d blue), cyan and blue by index; an index out of 0..3 takes blue. eax: as the
// component's SetColor leaves it (the component, 0, without one)
uint32_t HudManager_SetComponentColor(uint32_t manager, uint32_t component, int32_t color) {
    static constexpr uint32_t kColors[4] = {0xFF00FF00, 0xFF7DFF00, 0xFFFFFF00, 0xFFFF0000};  // RGBA bytes
    const uint32_t comp = at<uint32_t>(manager, 0x08 + component * 4);
    if (comp == 0) return 0;
    const uint32_t rgba = color >= 0 && color <= 3 ? kColors[color] : kColors[3];
    return CallReg(&X86Context::ecx, comp, at<uint32_t>(at<uint32_t>(comp, 0), 0x70), {rgba});
}

// the tank shells count's frame: while shown (+4) with an element (+8), the "tankshells" ammo (the game's ammo lookup,
// the interface 0x0095f49c +0x84, for the player 0x0095f8c8, by a script string made of 0x0082dd9c) and, when there
// is one, its count (+0x798) into +0x10
void HudCompTankShells_Update(uint32_t self) {
    if (at<uint8_t>(self, 4) == 0 || at<uint32_t>(self, 8) == 0) return;
    GuestArray<uint32_t, 1> name({0});
    CallReg(&X86Context::ecx, name.addr(), 0x0011EB50, {0x0082DD9C});  // ScriptString(text)
    const uint32_t player = title_global<uint32_t>(0x0095F8C8);
    const uint32_t ammo = CallReg(&X86Context::ecx, name.addr(), at<uint32_t>(title_global<uint32_t>(0x0095F49C), 0x84),
                                  {name.addr(), player, 0, 0, 0});
    CallReg(&X86Context::ecx, name.addr(), 0x0011D640, {});  // ScriptString_Release
    if (ammo != 0) at<uint8_t>(self, 0x10) = uint8_t(Call(at<uint32_t>(title_global<uint32_t>(0x0095F49C), 0x798), {ammo}));
}

// a scalar SSE load (movss from memory): the value in lane 0, the other lanes cleared
static X86Xmm SsLoad(uint32_t va) {
    X86Xmm r;
    r.u[0] = title_global<uint32_t>(va), r.u[1] = r.u[2] = r.u[3] = 0;
    return r;
}

// the compass marker's pulse (this: +0x10 its scale, +0x14 its phase, +0x18 on) from its start time (xmm2): the pulse
// count (0x0094bd2c) and length in ms (0x0094ac44) give the step; while cg.time (0x0097253c) is within the length after
// a start above -1 (0x0083eb34), the time since the start is reduced step by step, the phase is the rest over the
// step, the scale rises to 1 (0x0083eb20) by twice (0x0083eba8) the phase up to a half (0x0083eb24) and falls after it,
// and a phase past the first step is halved. eax: the steps taken (or the count); edx: the length; xmm0..xmm3 as the
// game's code leaves them
void HudCompCompass_UpdateMarkerPulse(uint32_t self) {
    X86Context& ctx = *t_ctx;
    X86Xmm &x0 = ctx.xmm[0], &x1 = ctx.xmm[1], &x2 = ctx.xmm[2], &x3 = ctx.xmm[3];
    at<uint8_t>(self, 0x18) = 0;
    const int32_t count = title_global<int32_t>(0x0094BD2C);
    ctx.eax = uint32_t(count);
    if (count <= 0) return;
    const int32_t length = title_global<int32_t>(0x0094AC44);
    ctx.edx = uint32_t(length);
    if (length <= 0) return;
    x0 = SsLoad(0x0083EB34);
    const float start = x2.f[0];
    if (x0.f[0] >= start) return;
    x0.f[0] = float(title_global<int32_t>(0x0097253C));
    x1.f[0] = float(length);
    x3 = x1;
    x3.f[0] = x3.f[0] + start;
    if (x0.f[0] >= x3.f[0]) return;
    x3.f[0] = float(count);
    x1.f[0] = x1.f[0] / x3.f[0];
    x0.f[0] = x0.f[0] - start;
    uint32_t steps = 0;
    while (x0.f[0] > x1.f[0]) {
        x0.f[0] = x0.f[0] - x1.f[0];
        steps++;
    }
    x0.f[0] = x0.f[0] / x1.f[0];
    x1 = SsLoad(0x0083EB24);
    x2 = x0;
    if (x0.f[0] > x1.f[0]) {
        x3 = SsLoad(0x0083EB20);
        x2.f[0] = x2.f[0] - x1.f[0];
        x2.f[0] = x2.f[0] * g(0x0083EBA8);
        x3.f[0] = x3.f[0] - x2.f[0];
        at<float>(self, 0x10) = x3.f[0];
    } else {
        x2.f[0] = x2.f[0] * g(0x0083EBA8);
        at<float>(self, 0x10) = x2.f[0];
    }
    at<float>(self, 0x14) = x0.f[0];
    if (steps != 0) {
        x0.f[0] = x0.f[0] * x1.f[0];
        at<float>(self, 0x14) = x0.f[0];
    }
    at<uint8_t>(self, 0x18) = 1;
    ctx.eax = steps;
}

// a method of the compass's frame (+0x10) that answers on the x87 stack (+0x9c its centre x, +0xa0 its centre y)
static double FrameCentre(uint32_t compass, uint32_t slot) {
    X86Context& ctx = *t_ctx;
    const uint32_t frame = at<uint32_t>(compass, 0x10);
    CallReg(&X86Context::ecx, frame, at<uint32_t>(at<uint32_t>(frame, 0), slot), {});
    const double v = X87_ST(0);
    x87_pop(ctx);
    return v;
}

// a compass marker (+0 x, +4 y, +8 alpha, +0xc shown) placed for a distance and an angle in degrees: the distance
// clamped between the far (0x00949080) and near (0x00947cd0) cvars gives the alpha (1 at near to 0x009486f0 at
// far), clamped between near and the inner cvar (0x00949620) the radius (0x0094ab20 to 1, times 0x0094bc08 and
// 0x0083f020); the marker sits about the frame's centre along the angle, x scaled by 0.75 (0x0083eb58) in
// widescreen (0x00948f64), a scale the game keeps in the angle's argument slot (angle_slot, when there is one).
// With pulse set, the pulse is updated from its start time. The cvars are read as truncated integers
void HudCompCompass_PlaceMarker(uint32_t compass, uint32_t marker, float distance, float angle, float pulse_start,
                                uint8_t pulse, uint32_t angle_slot) {
    X86Context& ctx = *t_ctx;
    const int32_t far_limit = sse_cvtt(g(0x00949080));
    const int32_t near_limit = sse_cvtt(g(0x00947CD0));
    const int32_t inner_limit = sse_cvtt(g(0x00949620));
    const int32_t inner_scale = sse_cvtt(g(0x0094AB20));
    const int32_t far_alpha = sse_cvtt(g(0x009486F0));
    float clamped = distance;
    if (distance > float(far_limit))
        clamped = float(far_limit);
    else if (float(near_limit) > distance)
        clamped = float(near_limit);
    const float one = g(0x0083EB20);
    const float alpha_range = float(Wrap(uint32_t(far_limit) - uint32_t(near_limit)));
    float alpha = 0.0f;
    if (!(alpha_range == 0.0f)) {
        alpha = clamped - float(near_limit);
        alpha = alpha / alpha_range;
        alpha = alpha * (float(far_alpha) - one);
        alpha = alpha + one;
    }
    float near_clamped = distance;
    if (distance > float(near_limit))
        near_clamped = float(near_limit);
    else if (float(inner_limit) > distance)
        near_clamped = float(inner_limit);
    const float radius_range = float(Wrap(uint32_t(near_limit) - uint32_t(inner_limit)));
    float radius = 0.0f;
    if (!(radius_range == 0.0f)) {
        const float inner = float(inner_scale);
        radius = near_clamped - float(inner_limit);
        radius = radius / radius_range;
        radius = radius * (one - inner);
        radius = radius + inner;
        radius = radius * g(0x0094BC08);
        radius = radius * g(0x0083F020);
    }
    float radians = angle * g(0x0083ED00);
    radians = radians * g(0x0083ECFC);
    GuestArray<float, 2> sc({0.0f, 0.0f});
    CallRegs(0x000110F0, {{&X86Context::eax, sc.addr()}, {&X86Context::ecx, sc.addr() + 4}}, {Bits(radians)});
    const float sine = at<float>(sc.addr(), 0), cosine = at<float>(sc.addr(), 4);
    const float scale = title_global<uint32_t>(0x00948F64) != 0 ? g(0x0083EB58) : one;
    if (angle_slot) kernel::G<float>(angle_slot) = scale;
    const double cx = FrameCentre(compass, 0x9C);
    at<float>(marker, 0) = float(X87(cx - X87(X87(double(scale) * double(sine)) * double(radius))));
    const double cy = FrameCentre(compass, 0xA0);
    at<float>(marker, 8) = alpha;
    at<uint8_t>(marker, 0xC) = 1;
    at<float>(marker, 4) = float(X87(cy - X87(double(cosine) * double(radius))));
    if (pulse != 0) {
        ctx.xmm[2].f[0] = pulse_start;
        HudCompCompass_UpdateMarkerPulse(marker);
    }
}

// the compass's objective markers (this +0x1210, 0x1c bytes each): each active objective (0x009730c8, 16 of 0x98
// bytes: state 4, a position not all zero) but the one hidden (+0x13d0 on, +0x13d2 its index) is placed by its yaw
// from the view origin (0x00972bb0) less the compass's reference yaw (this +0x38 with 0x00948db4 set, else the
// view's 0x00972bf4), in 1/65536 turns, and its flat distance (through __CIsqrt), pulsing from its start time
// (+0x10); +0x19 set when it lies above (height past 0x0094aa00), +0x1a when below (under 0x00948660)
void HudCompCompass_UpdateObjectives(uint32_t compass) {
    X86Context& ctx = *t_ctx;
    for (int32_t i = 0; i < 16; i++) {
        const uint32_t objective = 0x009730C8 + uint32_t(i) * 0x98;
        const uint32_t marker = compass + 0x1210 + uint32_t(i) * 0x1C;
        at<uint8_t>(marker, 0xC) = 0;
        if (at<int32_t>(objective, 0) != 4) continue;
        if (at<int16_t>(compass, 0x13D0) != 0 && int32_t(at<int16_t>(compass, 0x13D2)) == i) continue;
        if (at<float>(objective, 4) == 0.0f && at<float>(objective, 8) == 0.0f && at<float>(objective, 0xC) == 0.0f) continue;
        GuestArray<float, 3> delta({at<float>(objective, 4) - g(0x00972BB0), at<float>(objective, 8) - g(0x00972BB4), 0.0f});
        const float height = at<float>(objective, 0xC) - g(0x00972BB8);
        const float reference = title_global<uint32_t>(0x00948DB4) != 0 ? at<float>(compass, 0x38) : g(0x00972BF4);
        CallReg(&X86Context::ecx, delta.addr(), 0x002A1830, {});
        float yaw = ctx.xmm[0].f[0] - reference;
        yaw = yaw * g(0x0083EBD8);
        const uint32_t turns = uint32_t(sse_cvtt(yaw)) & 0xFFFF;
        const float angle = float(X87(double(float(int32_t(turns))) * double(g(0x0083EBD4))));
        const double dx = double(at<float>(delta.addr(), 0)), dy = double(at<float>(delta.addr(), 4));
        double sum = X87(X87(dy * dy) + X87(dx * dx));
        sum = X87(sum + X87(double(g(0x0083EAFC)) * double(g(0x0083EAFC))));
        x87_push(ctx, double(float(sum)));
        Call(0x0033ACF4, {});
        const float distance = float(X87_ST(0));
        x87_pop(ctx);
        const float pulse_start = float(at<int32_t>(objective, 0x10));
        HudCompCompass_PlaceMarker(compass, marker, distance, angle, pulse_start, 1, 0);
        at<uint8_t>(marker, 0x19) = 0;
        at<uint8_t>(marker, 0x1A) = 0;
        if (height > g(0x0094AA00))
            at<uint8_t>(marker, 0x19) = 1;
        else if (g(0x00948660) > height)
            at<uint8_t>(marker, 0x1A) = 1;
    }
}

// the stance icon (this: +0x04 shown, +0x0c its three pictures 8 bytes apart, +0x24 the stance, +0x28 the time it
// changed, +0x2c the last flags, +0x30 fading): the stance from the player's flags (0x0097257c & 0x10003: 1 prone 2,
// 2 crouched 1, else standing 0), the change time reset to cg.time (0x0097253c) when the flags change or it lies
// ahead; for a second after a change the stance's picture faded by its virtual +0x78 (the ms left times 0.001 and
// 0.8, 0x0083eb4c and 0x0083ebc0). eax, ecx and edx as the game's code leaves them where no call follows
void HudCompStance_Update(uint32_t self) {
    X86Context& ctx = *t_ctx;
    if (at<uint8_t>(self, 0x04) == 0) {
        ctx.eax &= ~0xFFu;
        ctx.ecx = 0;
        return;
    }
    const int32_t now = title_global<int32_t>(0x0097253C);
    if (at<int32_t>(self, 0x28) > now || at<uint32_t>(self, 0x2C) != (title_global<uint32_t>(0x0097257C) & 0x10003))
        at<int32_t>(self, 0x28) = now;
    const uint32_t flags = title_global<uint32_t>(0x0097257C) & 0x10003;
    at<uint32_t>(self, 0x2C) = flags;
    at<uint32_t>(self, 0x24) = (flags & 1) ? 2 : (flags & 2) ? 1 : 0;
    const uint32_t changed = at<uint32_t>(self, 0x28);
    const uint32_t time = title_global<uint32_t>(0x0097253C);
    if (Wrap(changed + 1000) <= Wrap(time)) {
        at<uint8_t>(self, 0x30) = 0;
        ctx.eax = changed, ctx.ecx = 0, ctx.edx = time;
        return;
    }
    const uint32_t picture = at<uint32_t>(self, 0x0C + at<uint32_t>(self, 0x24) * 8);
    float fade = float(Wrap(changed - time + 1000));
    fade = fade * g(0x0083EB4C);
    fade = fade * g(0x0083EBC0);
    ctx.xmm[0].f[0] = fade;
    ctx.eax = CallReg(&X86Context::ecx, picture, at<uint32_t>(at<uint32_t>(picture, 0), 0x78), {Bits(fade)});
    at<uint8_t>(self, 0x30) = 1;
}

// the HUD manager's components (this +0x04 ... +0x40) shown (1) or hidden (0) in the order given, each by its virtual
// +0x14 (the game loads the virtual tables into eax and edx in turn); after the first, the compass (+0x04) gets its
// +0x3c flag. eax: the last call's answer
// one show or hide call: the virtual table in eax, or in edx with eax still the previous call's answer
static uint32_t ShowCall(uint32_t comp, uint32_t vtable, bool in_edx, uint32_t previous, uint32_t show) {
    if (in_edx)
        return CallRegs(at<uint32_t>(vtable, 0x14),
                        {{&X86Context::ecx, comp}, {&X86Context::edx, vtable}, {&X86Context::eax, previous}}, {show});
    return CallRegs(at<uint32_t>(vtable, 0x14), {{&X86Context::ecx, comp}, {&X86Context::eax, vtable}}, {show});
}
struct ShowEntry {
    uint32_t offset, show;
};
static uint32_t HudManager_ShowComponents(uint32_t self, uint8_t compass_flag, std::initializer_list<ShowEntry> list) {
    uint32_t r = 0, i = 0;
    for (const ShowEntry& e : list) {
        const uint32_t comp = at<uint32_t>(self, e.offset);
        const uint32_t vtable = at<uint32_t>(comp, 0);
        r = ShowCall(comp, vtable, i % 2 != 0, r, e.show);
        if (i++ == 0) at<uint8_t>(at<uint32_t>(self, 0x04), 0x3C) = compass_flag;
    }
    return r;
}

// the second layout: the compass (its flag set) and +0x08, +0x0c, +0x18, +0x1c, +0x20 shown, the rest hidden
uint32_t HudManager_Layout2(uint32_t self) {
    return HudManager_ShowComponents(self, 1, {{0x04, 1}, {0x08, 1}, {0x0C, 1}, {0x10, 0}, {0x14, 0}, {0x18, 1}, {0x1C, 1},
                                               {0x20, 1}, {0x28, 0}, {0x2C, 0}, {0x30, 0}, {0x34, 0}, {0x38, 0}});
}

// every component hidden (the compass' flag cleared)
uint32_t HudManager_HideAll(uint32_t self) {
    return HudManager_ShowComponents(self, 0, {{0x04, 0}, {0x08, 0}, {0x0C, 0}, {0x10, 0}, {0x14, 0}, {0x18, 0}, {0x1C, 0},
                                               {0x20, 0}, {0x28, 0}, {0x2C, 0}, {0x30, 0}, {0x34, 0}, {0x38, 0}, {0x40, 0}});
}

// the default layout: the compass (its flag cleared) and +0x08 ... +0x18, +0x30, +0x34 shown, the rest hidden, +0x40
// hidden and shown again
uint32_t HudManager_LayoutDefault(uint32_t self) {
    return HudManager_ShowComponents(self, 0, {{0x04, 1}, {0x08, 1}, {0x0C, 1}, {0x10, 1}, {0x14, 1}, {0x18, 1}, {0x1C, 0},
                                               {0x20, 0}, {0x28, 0}, {0x2C, 0}, {0x30, 1}, {0x34, 1}, {0x38, 0}, {0x40, 0},
                                               {0x40, 1}});
}

// the weapon name text's style (this +0x0c, its virtual +0x3c): white (four 0xff bytes, four times over), font 7,
// scale 10, the shader 0x0082dde0 and the vectors (0, 0, 0, 1), (0, 0, 0, 1), (0, 1, 1, 0), all in the game's frame
// below the return address (esp, at entry) since the call takes their addresses. eax: the call's answer
uint32_t HudCompWeaponName_Setup(uint32_t self, uint32_t esp) {
    X86Context& ctx = *t_ctx;
    const uint32_t frame = esp - 0x40;
    const uint32_t zero = 0, one = title_global<uint32_t>(0x0083EB20);
    const uint32_t vectors[12] = {zero, zero, zero, one, zero, zero, zero, one, zero, one, one, zero};
    for (uint32_t i = 0; i < 12; i++) title_global<uint32_t>(frame + 0x10 + i * 4) = vectors[i];
    for (uint32_t i = 0; i < 16; i++) title_global<uint8_t>(frame + i) = 0xFF;
    ctx.xmm[0] = X86Xmm{};
    ctx.xmm[1] = SsLoad(0x0083EB20);
    const uint32_t text = at<uint32_t>(self, 0x0C);
    const uint32_t saved_esp = ctx.esp;
    ctx.esp = frame;
    const uint32_t vtable = at<uint32_t>(text, 0);
    const uint32_t r = CallRegs(at<uint32_t>(vtable, 0x3C),
                                {{&X86Context::ecx, text}, {&X86Context::eax, vtable}, {&X86Context::edx, frame + 0x10}},
                                {frame + 0x10, frame, 7, 0x41200000, 0x0082DDE0});
    ctx.esp = saved_esp;
    return r;
}
}  // namespace

// the manager in esi, the component in edx, the colour index in edi
DECOMP_FUNC(00317AC0) {
    ctx.eax = decomp::HudManager_SetComponentColor(ctx.esi, ctx.edx, int32_t(ctx.edi));
    decomp::ReturnCdecl(ctx);
}

// thiscall: the component in ecx, one unused stack argument (ret 4)
DECOMP_FUNC(00318780) {
    decomp::HudCompTankShells_Update(ctx.ecx);
    ctx.esp += 4 + 4;
}

// this in ecx, the start time in xmm2
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void HudCompCompass_UpdateMarkerPulse(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    W8(c.ecx + 0x18u, uint8_t(0x0u));  // 003111A0 mov byte ptr [ecx+0x18], 0x00
    c.eax = R32(0x94BD2Cu);  // 003111A4 mov eax, [0x0094BD2C]
    if (int32_t(c.eax) <= 0) goto loc_00311260;  // 003111AB jle 0x00311260
    c.edx = R32(0x94AC44u);  // 003111B1 mov edx, [0x0094AC44]
    if (int32_t(c.edx) <= 0) goto loc_00311260;  // 003111B9 jle 0x00311260
    LoadSS(c, 0, R32(0x83EB34u));  // 003111BF movss xmm0, dword ptr [0x0083EB34]
    if (c.xmm[0].f[0] >= c.xmm[2].f[0]) goto loc_00311260;  // 003111CA jnb 0x00311260
    c.xmm[0].f[0] = float(int32_t(R32(0x97253Cu)));  // 003111D0 cvtsi2ss xmm0, [0x0097253C]
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 003111D8 cvtsi2ss xmm1, edx
    c.xmm[3] = c.xmm[1];  // 003111DC movaps xmm3, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 003111DF addss xmm3, xmm2
    if (c.xmm[0].f[0] >= c.xmm[3].f[0]) goto loc_00311260;  // 003111E6 jnb 0x00311260
    c.xmm[3].f[0] = float(int32_t(c.eax));  // 003111E8 cvtsi2ss xmm3, eax
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[3].f[0];  // 003111EC divss xmm1, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 003111F0 subss xmm0, xmm2
    c.eax = 0u;  // 003111F4 xor eax, eax
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_0031120A;  // 003111F9 jbe 0x0031120A
    goto loc_00311200;  // 003111FB jmp 0x00311200
loc_00311200:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00311200 subss xmm0, xmm1
    c.eax = c.eax + 1u;  // 00311204 inc eax
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_00311200;  // 00311208 jnbe 0x00311200
loc_0031120A:
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0031120A divss xmm0, xmm1
    LoadSS(c, 1, R32(0x83EB24u));  // 0031120E movss xmm1, dword ptr [0x0083EB24]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    c.xmm[2] = c.xmm[0];  // 00311219 movaps xmm2, xmm0
    if (fa > fb) {  // 0031121C jbe 0x0031123D
        LoadSS(c, 3, R32(0x83EB20u));  // 0031121E movss xmm3, dword ptr [0x0083EB20]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 00311226 subss xmm2, xmm1
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EBA8u);  // 0031122A mulss xmm2, [0x0083EBA8]
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 00311232 subss xmm3, xmm2
        W32(c.ecx + 0x10u, c.xmm[3].u[0]);  // 00311236 movss [ecx+0x10], xmm3
        goto loc_0031124A;  // 0031123B jmp 0x0031124A
    }
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EBA8u);  // 0031123D mulss xmm2, [0x0083EBA8]
    W32(c.ecx + 0x10u, c.xmm[2].u[0]);  // 00311245 movss [ecx+0x10], xmm2
loc_0031124A:
    ua = c.eax;
    W32(c.ecx + 0x14u, c.xmm[0].u[0]);  // 0031124C movss [ecx+0x14], xmm0
    if (ua != 0) {  // 00311251 jz 0x0031125C
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00311253 mulss xmm0, xmm1
        W32(c.ecx + 0x14u, c.xmm[0].u[0]);  // 00311257 movss [ecx+0x14], xmm0
    }
    W8(c.ecx + 0x18u, uint8_t(0x1u));  // 0031125C mov byte ptr [ecx+0x18], 0x01
loc_00311260:
    return Ret(c);  // 00311260 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(003111A0) { decomp::exact::HudCompCompass_UpdateMarkerPulse(ctx); }

// this in ecx, one stack argument (unused) that the callee removes
DECOMP_FUNC(003116F0) {
    decomp::HudCompStance_Update(ctx.ecx);
    ctx.esp += 4 + 4;
}

// this in ecx, the mode in eax
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// the HUD manager's layout (this +0x5c) set to mode when it changes: 0 the default layout, 1 everything hidden, 2 the
// second layout, 3 the third (below); other modes only stored. eax: the
// mode, or the layout call's answer
static void HudManager_SetLayoutMode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_0032CE80;
loc_003246C0:
    Push(c, c.esi);  // 003246C0 push esi
    c.esi = c.eax;  // 003246C1 mov esi, eax
    CallAt(c, 0x00319D50, 0x003246C8);  // 003246C3 call 0x00319D50
    c.ecx = R32(c.esi + 0x8u);  // 003246C8 mov ecx, [esi+0x08]
    c.eax = R32(c.ecx);  // 003246CB mov eax, [ecx]
    Push(c, 0x0u);  // 003246CD push 0x00
    CallAt(c, R32(c.eax + 0x14u), 0x003246D2);  // 003246CF call [eax+0x14]
    c.ecx = R32(c.esi + 0xCu);  // 003246D2 mov ecx, [esi+0x0C]
    c.edx = R32(c.ecx);  // 003246D5 mov edx, [ecx]
    Push(c, 0x0u);  // 003246D7 push 0x00
    CallAt(c, R32(c.edx + 0x14u), 0x003246DC);  // 003246D9 call [edx+0x14]
    c.ecx = R32(c.esi + 0x28u);  // 003246DC mov ecx, [esi+0x28]
    c.eax = R32(c.ecx);  // 003246DF mov eax, [ecx]
    Push(c, 0x1u);  // 003246E1 push 0x01
    CallAt(c, R32(c.eax + 0x14u), 0x003246E6);  // 003246E3 call [eax+0x14]
    c.ecx = R32(c.esi + 0x2Cu);  // 003246E6 mov ecx, [esi+0x2C]
    c.edx = R32(c.ecx);  // 003246E9 mov edx, [ecx]
    Push(c, 0x1u);  // 003246EB push 0x01
    CallAt(c, R32(c.edx + 0x14u), 0x003246F0);  // 003246ED call [edx+0x14]
    c.ecx = R32(c.esi + 0x30u);  // 003246F0 mov ecx, [esi+0x30]
    c.eax = R32(c.ecx);  // 003246F3 mov eax, [ecx]
    Push(c, 0x0u);  // 003246F5 push 0x00
    CallAt(c, R32(c.eax + 0x14u), 0x003246FA);  // 003246F7 call [eax+0x14]
    c.ecx = R32(c.esi + 0x34u);  // 003246FA mov ecx, [esi+0x34]
    c.edx = R32(c.ecx);  // 003246FD mov edx, [ecx]
    Push(c, 0x0u);  // 003246FF push 0x00
    CallAt(c, R32(c.edx + 0x14u), 0x00324704);  // 00324701 call [edx+0x14]
    c.ecx = R32(c.esi + 0x38u);  // 00324704 mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 00324707 mov eax, [ecx]
    Push(c, 0x1u);  // 00324709 push 0x01
    CallAt(c, R32(c.eax + 0x14u), 0x0032470E);  // 0032470B call [eax+0x14]
    c.esi = Pop(c);  // 0032470E pop esi
    return Ret(c);  // 0032470F ret
loc_0032CE80:
    Push(c, c.esi);  // 0032CE80 push esi
    c.esi = c.ecx;  // 0032CE81 mov esi, ecx
    if (c.eax == R32(c.esi + 0x5Cu)) goto loc_0032CE9C;  // 0032CE86 jz 0x0032CE9C
    ua = c.eax; ub = 0x3u;
    W32(c.esi + 0x5Cu, c.eax);  // 0032CE8B mov [esi+0x5C], eax
    if (ua > ub) goto loc_0032CE9C;  // 0032CE8E jnbe 0x0032CE9C
    switch (R32(c.eax * 4 + 0x32CEB4u)) {  // 0032CE90 jmp [eax*4+0x32CEB4]
    case 0x32CE97u: goto loc_0032CE97;
    case 0x32CE9Eu: goto loc_0032CE9E;
    case 0x32CEA5u: goto loc_0032CEA5;
    case 0x32CEACu: goto loc_0032CEAC;
    default: return Jump(c, R32(c.eax * 4 + 0x32CEB4u));
    }
loc_0032CE97:
    CallAt(c, 0x00319D50, 0x0032CE9C);  // 0032CE97 call 0x00319D50
loc_0032CE9C:
    c.esi = Pop(c);  // 0032CE9C pop esi
    return Ret(c);  // 0032CE9D ret
loc_0032CE9E:
    CallAt(c, 0x00319CB0, 0x0032CEA3);  // 0032CE9E call 0x00319CB0
    c.esi = Pop(c);  // 0032CEA3 pop esi
    return Ret(c);  // 0032CEA4 ret
loc_0032CEA5:
    CallAt(c, 0x00319C20, 0x0032CEAA);  // 0032CEA5 call 0x00319C20
    c.esi = Pop(c);  // 0032CEAA pop esi
    return Ret(c);  // 0032CEAB ret
loc_0032CEAC:
    c.eax = c.esi;  // 0032CEAC mov eax, esi
    c.esi = Pop(c);  // 0032CEAE pop esi
    goto loc_003246C0;  // 0032CEAF jmp 0x003246C0
}
}  // namespace decomp::exact
DECOMP_FUNC(0032CE80) { decomp::exact::HudManager_SetLayoutMode(ctx); }

// this in ecx, one stack argument (unused) that the callee removes; its frame from the entry esp
DECOMP_FUNC(00318B30) {
    ctx.eax = decomp::HudCompWeaponName_Setup(ctx.ecx, ctx.esp);
    ctx.esp += 4 + 4;
}

// this in esi
DECOMP_FUNC(00319C20) {
    ctx.eax = decomp::HudManager_Layout2(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// this in esi
DECOMP_FUNC(00319CB0) {
    ctx.eax = decomp::HudManager_HideAll(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// this in esi
DECOMP_FUNC(00319D50) {
    ctx.eax = decomp::HudManager_LayoutDefault(ctx.esi);
    decomp::ReturnCdecl(ctx);
}
namespace decomp {
namespace {

constexpr uint32_t kZFree = 0x000428D0;          // Z_Free(pointer)
constexpr uint32_t kHudComponentVtable = 0x008286FC;

// a child's deleting destructor (its vtable slot 0) with flag 1, when there is a child; the game loads the vtable
// into eax or edx in turn
void DeleteChild(uint32_t child, bool vtable_in_edx) {
    if (child == 0) return;
    const uint32_t vtable = at<uint32_t>(child, 0);
    CallRegs(at<uint32_t>(vtable, 0),
             {{&X86Context::ecx, child}, {vtable_in_edx ? &X86Context::edx : &X86Context::eax, vtable}}, {1});
}

// the children at the given offsets deleted in order, the vtable in eax, edx, eax, ...
void DeleteChildren(uint32_t self, std::initializer_list<uint32_t> offsets) {
    bool in_edx = false;
    for (const uint32_t off : offsets) {
        DeleteChild(at<uint32_t>(self, off), in_edx);
        in_edx = !in_edx;
    }
}

// the object freed when bit 0 of the flags is set; the object back in eax
uint32_t DeleteIfFlagged(uint32_t self, uint32_t flags) {
    if (flags & 1) Call(kZFree, {self});
    return self;
}

// a component deleted: its vtable, its children, the base vtable, the object freed by the flags
uint32_t HudComp_DeletingDtor(uint32_t self, uint32_t flags, uint32_t vtable, std::initializer_list<uint32_t> children) {
    at<uint32_t>(self, 0) = vtable;
    DeleteChildren(self, children);
    at<uint32_t>(self, 0) = kHudComponentVtable;
    return DeleteIfFlagged(self, flags);
}

// HudCompCompass_Dtor (and HudCompGrenadeCook_Dtor below; eax not kept by either, their one caller sets it): the
// compass's eight pictures deleted (+0x14, +0x18, +0x2c, +0x30, +0x20, +0x24, +0x28, +0x1c)
void HudCompCompass_Dtor(uint32_t self) {
    at<uint32_t>(self, 0) = 0x0082884C;
    DeleteChildren(self, {0x14, 0x18, 0x2C, 0x30, 0x20, 0x24, 0x28, 0x1C});
    at<uint32_t>(self, 0) = kHudComponentVtable;
}

// HudCompGrenadeCook_Dtor: the six pictures at +0x08.. (the vtable always in eax) and the text at +0x20 deleted
void HudCompGrenadeCook_Dtor(uint32_t self) {
    at<uint32_t>(self, 0) = 0x0082A5BC;
    for (uint32_t i = 0; i < 6; i++) DeleteChild(at<uint32_t>(self, 0x08 + i * 4), false);
    DeleteChild(at<uint32_t>(self, 0x20), true);
    at<uint32_t>(self, 0) = kHudComponentVtable;
}

// HudManager_Dtor: the manager's fifteen components deleted (+0x04 to +0x38, then +0x40, +0x3c) and its three
// arrays (+0x48, +0x4c, +0x50) freed (eax not kept: no caller reads it)
void HudManager_Dtor(uint32_t self) {
    at<uint32_t>(self, 0) = 0x0082A5D8;
    DeleteChildren(self, {0x04, 0x08, 0x0C, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x40, 0x3C});
    Call(kZFree, {at<uint32_t>(self, 0x48)});
    Call(kZFree, {at<uint32_t>(self, 0x4C)});
    Call(kZFree, {at<uint32_t>(self, 0x50)});
}
}  // namespace
}  // namespace
#define HUD_DELETING_DTOR(addr, vtable, ...)                                                                \
    DECOMP_FUNC(addr) {                                                                                     \
        ctx.eax = decomp::HudComp_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), vtable, {__VA_ARGS__});       \
        ctx.esp += 4 + 4;                                                                                   \
    }

HUD_DELETING_DTOR(00011FD0, 0x008290A8, 0x14)              // HudCompHealth
HUD_DELETING_DTOR(00012010, 0x00828DDC, 0x0C, 0x10)        // HudCompAmmo
HUD_DELETING_DTOR(00012050, 0x008287E4, 0x10, 0x08, 0x0C)  // HudCompGrenades
HUD_DELETING_DTOR(000120A0, 0x00829D28, 0x08, 0x0C)        // HudCompWeaponName
HUD_DELETING_DTOR(000120E0, 0x00829D0C, 0x218)             // HudCompHint

// HudCompTankShells: no children
DECOMP_FUNC(00012400) {
    ctx.eax = decomp::HudComp_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x008286FC, {});
    ctx.esp += 4 + 4;
}

// HudManager: HudManager_Dtor, then freed by the flags
DECOMP_FUNC(000123B0) {
    decomp::HudManager_Dtor(ctx.ecx);
    ctx.eax = decomp::DeleteIfFlagged(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// HudCompGrenadeCook: its destructor (this in edi), then freed by the flags
DECOMP_FUNC(00012420) {
    decomp::HudCompGrenadeCook_Dtor(ctx.ecx);
    ctx.eax = decomp::DeleteIfFlagged(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// HudCompCompass: its destructor (this in esi), then freed by the flags
DECOMP_FUNC(00012440) {
    decomp::HudCompCompass_Dtor(ctx.ecx);
    ctx.eax = decomp::DeleteIfFlagged(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// this in esi
DECOMP_FUNC(00318380) {
    decomp::HudCompCompass_Dtor(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// this in edi
DECOMP_FUNC(00318F30) {
    decomp::HudCompGrenadeCook_Dtor(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// this in ecx
DECOMP_FUNC(00319F20) {
    decomp::HudManager_Dtor(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the compass in ebx, the marker in esi, the distance in xmm0; the angle, pulse start and pulse flag on the stack
// (ret 0x0c)
DECOMP_FUNC(00337810) {
    decomp::HudCompCompass_PlaceMarker(ctx.ebx, ctx.esi, ctx.xmm[0].f[0], decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1),
                                       uint8_t(decomp::Arg(ctx, 2)), ctx.esp + 4);
    ctx.esp += 4 + 0x0C;
}

// the compass in eax
DECOMP_FUNC(003379B0) {
    decomp::HudCompCompass_UpdateObjectives(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// ---- from cg_setup.cpp ----
// The client game's leftovers, decompiled: the ammo HUD set up from its panel, the bomber map drawn, the effects
// restarted, and the client game shut down.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// the game's stack depth for the life of the scope with its registers pushed, as the function's own pushes do
struct Frame {
    uint32_t saved;
    Frame(std::initializer_list<uint32_t> values) : saved(t_ctx->esp) {
        for (const uint32_t v : values) {
            t_ctx->esp -= 4;
            kernel::W32(t_ctx->esp, v);
        }
    }
    ~Frame() { t_ctx->esp = saved; }
};

// a method of a game object by its vtable slot (thiscall: the object in ecx)
uint32_t VCall(uint32_t object, uint32_t slot, std::initializer_list<uint32_t> args = {}) {
    return CallReg(&X86Context::ecx, object, at<uint32_t>(at<uint32_t>(object, 0), slot), args);
}

// the draw state reset for a pass of 2D pictures: 0x62fc0, 0x5e430, 0x5e4b0 and 0x5e490, each with 0
void ResetDrawState() {
    Call(0x00062FC0, {0});
    Call(0x0005E430, {0});
    Call(0x0005E4B0, {0});
    Call(0x0005E490, {0});
}

// HudCompBomberMap_Draw (thiscall): while shown (+4) and with its map (+0x30): the map, then its ten markers (+8..)
// drawn (+0x44), the draw state popped (0x5e730); then its three overlay pictures (+0x34, +0x38, +0x3c) the same
// way. eax the last call's, else as the tests leave it
uint32_t HudCompBomberMap_Draw(uint32_t comp, uint32_t eax) {
    X86Context& c = *t_ctx;
    Frame frame({c.esi});
    if (at<uint8_t>(comp, 4) == 0) return (eax & ~0xFFu);
    if (at<uint32_t>(comp, 0x30) == 0) return 0;
    Frame regs({c.ebx, c.edi});
    ResetDrawState();
    VCall(at<uint32_t>(comp, 0x30), 0x44);
    for (uint32_t i = 0; i < 10; i++) VCall(at<uint32_t>(comp, 8 + i * 4), 0x44);
    Call(0x0005E730, {});
    ResetDrawState();
    VCall(at<uint32_t>(comp, 0x34), 0x44);
    VCall(at<uint32_t>(comp, 0x38), 0x44);
    VCall(at<uint32_t>(comp, 0x3C), 0x44);
    return Call(0x0005E730, {});
}
}  // namespace
}  // namespace

// the component in ecx; the panel on the stack (ret 4)
namespace decomp::exact {
static void HudCompAmmo_Setup(X86Context& c) {
    Push(c, c.ebx);  // 003244C0 push ebx
    Push(c, c.esi);  // 003244C1 push esi
    Push(c, c.edi);  // 003244C2 push edi
    c.edi = R32(c.esp + 0x10u);  // 003244C3 mov edi, [esp+0x10]
    Push(c, 0x82DEF4u);  // 003244C7 push 0x82DEF4
    c.eax = c.edi;  // 003244CC mov eax, edi
    c.esi = c.ecx;  // 003244CE mov esi, ecx
    CallAt(c, 0x00321650, 0x003244D5);  // 003244D0 call 0x00321650
    Push(c, c.edi);  // 003244D5 push edi
    c.ebx = 0x82DEE8u;  // 003244D6 mov ebx, 0x82DEE8
    W32(c.esi + 0x8u, c.eax);  // 003244DB mov [esi+0x08], eax
    CallAt(c, 0x003215C0, 0x003244E3);  // 003244DE call 0x003215C0
    SetLow8(c.ecx, 0xB8u);  // 003244E3 mov cl, 0xB8
    W8(c.esp + 0x11u, uint8_t((c.ecx & 0xFF)));  // 003244E5 mov byte ptr [esp+0x11], cl
    W8(c.esp + 0x12u, uint8_t((c.ecx & 0xFF)));  // 003244E9 mov byte ptr [esp+0x12], cl
    W8(c.esp + 0x10u, uint8_t(0x9Bu));  // 003244ED mov byte ptr [esp+0x10], 0x9B
    W8(c.esp + 0x13u, uint8_t(0xFFu));  // 003244F2 mov byte ptr [esp+0x13], 0xFF
    c.ecx = R32(c.esp + 0x10u);  // 003244F7 mov ecx, [esp+0x10]
    W32(c.esi + 0xCu, c.eax);  // 003244FB mov [esi+0x0C], eax
    c.edx = R32(c.eax);  // 003244FE mov edx, [eax]
    Push(c, c.ecx);  // 00324500 push ecx
    c.ecx = c.eax;  // 00324501 mov ecx, eax
    CallAt(c, R32(c.edx + 0x90u), 0x00324509);  // 00324503 call [edx+0x90]
    c.ecx = R32(c.esi + 0xCu);  // 00324509 mov ecx, [esi+0x0C]
    c.edx = R32(c.ecx);  // 0032450C mov edx, [ecx]
    Push(c, 0x3F19999Au);  // 0032450E push 0x3F19999A
    CallAt(c, R32(c.edx + 0x60u), 0x00324516);  // 00324513 call [edx+0x60]
    Push(c, c.edi);  // 00324516 push edi
    c.ebx = 0x82DEDCu;  // 00324517 mov ebx, 0x82DEDC
    CallAt(c, 0x003215C0, 0x00324521);  // 0032451C call 0x003215C0
    SetLow8(c.ecx, 0xB8u);  // 00324521 mov cl, 0xB8
    W8(c.esp + 0x11u, uint8_t((c.ecx & 0xFF)));  // 00324523 mov byte ptr [esp+0x11], cl
    W8(c.esp + 0x12u, uint8_t((c.ecx & 0xFF)));  // 00324527 mov byte ptr [esp+0x12], cl
    W8(c.esp + 0x10u, uint8_t(0x9Bu));  // 0032452B mov byte ptr [esp+0x10], 0x9B
    W8(c.esp + 0x13u, uint8_t(0xFFu));  // 00324530 mov byte ptr [esp+0x13], 0xFF
    c.ecx = R32(c.esp + 0x10u);  // 00324535 mov ecx, [esp+0x10]
    W32(c.esi + 0x10u, c.eax);  // 00324539 mov [esi+0x10], eax
    c.edx = R32(c.eax);  // 0032453C mov edx, [eax]
    Push(c, c.ecx);  // 0032453E push ecx
    c.ecx = c.eax;  // 0032453F mov ecx, eax
    CallAt(c, R32(c.edx + 0x90u), 0x00324547);  // 00324541 call [edx+0x90]
    c.ecx = R32(c.esi + 0x10u);  // 00324547 mov ecx, [esi+0x10]
    c.edx = R32(c.ecx);  // 0032454A mov edx, [ecx]
    c.edi = Pop(c);  // 0032454C pop edi
    c.esi = Pop(c);  // 0032454D pop esi
    c.ebx = Pop(c);  // 0032454E pop ebx
    W32(c.esp + 0x4u, 0x3F19999Au);  // 0032454F mov dword ptr [esp+0x04], 0x3F19999A
    return Jump(c, R32(c.edx + 0x60u));  // 00324557 jmp [edx+0x60]
}
}  // namespace decomp::exact
DECOMP_FUNC(003244C0) { decomp::exact::HudCompAmmo_Setup(ctx); }

// the component in ecx
DECOMP_FUNC(00310D60) {
    ctx.eax = decomp::HudCompBomberMap_Draw(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// ---- from fe_hud_r22.cpp ----
// Front end and HUD screen functions (agent 1, round 22): the HUD components' setups (use hint, tank icon, health),
// the led pulse and a component's show/hide, a profile slot made current, the save space check, a localized texture
// lookup, the tween of an element, the bonus viewer's close, the pause menu's resume, restart and reboot, and the
// screens' entry, exit, update, command and message functions around them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses (methods
// through their vtables, as the game does), and the branches are the game's.
namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
}  // namespace

// HudCompUseHint_Setup (00323970): the use hint component (ecx; the HUD panel on the stack, ret 4): its pictures hint_usable (+0xc), hint_health (+8), hud_ammo2.tga (+0x10) and hint_usable_MG (+0x14), and a copy of the panel's Press[Use] text (0x98 bytes, UIText_Construct 0x320690, sized and placed from the original's vtable getters) kept at +0x218, set to layer 3 and coloured white (its vtable +0x90, jumped to)
void HudCompUseHint_Setup(X86Context& c) {
    Push(c, c.ebx);  // 00323970 push ebx
    Push(c, c.esi);  // 00323971 push esi
    c.esi = R32(c.esp + 0xCu);  // 00323972 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 00323976 push edi
    Push(c, 0x82DC4Cu);  // 00323977 push 0x82DC4C
    c.eax = c.esi;  // 0032397C mov eax, esi
    c.edi = c.ecx;  // 0032397E mov edi, ecx
    CallAt(c, 0x00321650, 0x00323985);  // 00323980 call 0x00321650
    W32(c.edi + 0xCu, c.eax);  // 00323985 mov [edi+0x0C], eax
    Push(c, 0x82DC40u);  // 00323988 push 0x82DC40
    c.eax = c.esi;  // 0032398D mov eax, esi
    CallAt(c, 0x00321650, 0x00323994);  // 0032398F call 0x00321650
    W32(c.edi + 0x8u, c.eax);  // 00323994 mov [edi+0x08], eax
    Push(c, 0x82DC30u);  // 00323997 push 0x82DC30
    c.eax = c.esi;  // 0032399C mov eax, esi
    CallAt(c, 0x00321650, 0x003239A3);  // 0032399E call 0x00321650
    W32(c.edi + 0x10u, c.eax);  // 003239A3 mov [edi+0x10], eax
    Push(c, 0x82DC20u);  // 003239A6 push 0x82DC20
    c.eax = c.esi;  // 003239AB mov eax, esi
    CallAt(c, 0x00321650, 0x003239B2);  // 003239AD call 0x00321650
    Push(c, c.esi);  // 003239B2 push esi
    c.ebx = 0x82DC14u;  // 003239B3 mov ebx, 0x82DC14
    W32(c.edi + 0x14u, c.eax);  // 003239B8 mov [edi+0x14], eax
    CallAt(c, 0x003215C0, 0x003239C0);  // 003239BB call 0x003215C0
    Push(c, 0x98u);  // 003239C0 push 0x98
    c.esi = c.eax;  // 003239C5 mov esi, eax
    CallAt(c, 0x00042C10, 0x003239CC);  // 003239C7 call 0x00042C10
    c.ebx = c.eax;  // 003239CC mov ebx, eax
    c.esp = c.esp + 0x4u;  // 003239CE add esp, 0x04
    if (c.ebx != 0) {  // 003239D3 jz 0x00323A2C
        c.eax = R32(c.esi);  // 003239D5 mov eax, [esi]
        c.ecx = c.esp + 0x10u;  // 003239D7 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 003239DB push ecx
        c.ecx = c.esi;  // 003239DC mov ecx, esi
        CallAt(c, R32(c.eax + 0xB4u), 0x003239E4);  // 003239DE call [eax+0xB4]
        c.edx = R32(c.eax);  // 003239E4 mov edx, [eax]
        c.eax = R32(c.esi);  // 003239E6 mov eax, [esi]
        Push(c, c.edx);  // 003239E8 push edx
        c.ecx = c.esi;  // 003239E9 mov ecx, esi
        CallAt(c, R32(c.eax + 0xA4u), 0x003239F1);  // 003239EB call [eax+0xA4]
        c.edx = R32(c.esi);  // 003239F1 mov edx, [esi]
        Push(c, c.ecx);  // 003239F3 push ecx
        FstpF(c, c.esp);  // 003239F4 fstp [esp]
        Push(c, 0x0u);  // 003239F7 push 0x00
        Push(c, 0x0u);  // 003239F9 push 0x00
        c.ecx = c.esi;  // 003239FB mov ecx, esi
        CallAt(c, R32(c.edx + 0xCCu), 0x00323A03);  // 003239FD call [edx+0xCC]
        c.eax = R32(c.esi);  // 00323A03 mov eax, [esi]
        Push(c, c.ecx);  // 00323A05 push ecx
        c.ecx = c.esi;  // 00323A06 mov ecx, esi
        FstpF(c, c.esp);  // 00323A08 fstp [esp]
        CallAt(c, R32(c.eax + 0xC8u), 0x00323A11);  // 00323A0B call [eax+0xC8]
        c.edx = R32(c.esi);  // 00323A11 mov edx, [esi]
        Push(c, c.ecx);  // 00323A13 push ecx
        c.ecx = c.esi;  // 00323A14 mov ecx, esi
        FstpF(c, c.esp);  // 00323A16 fstp [esp]
        CallAt(c, R32(c.edx + 0xB0u), 0x00323A1F);  // 00323A19 call [edx+0xB0]
        Push(c, c.eax);  // 00323A1F push eax
        Push(c, c.ebx);  // 00323A20 push ebx
        c.ecx = 0u;  // 00323A21 xor ecx, ecx
        c.edx = 0u;  // 00323A23 xor edx, edx
        CallAt(c, 0x00320690, 0x00323A2A);  // 00323A25 call 0x00320690
        goto loc_00323A2E;  // 00323A2A jmp 0x00323A2E
    }
    c.eax = 0u;  // 00323A2C xor eax, eax
loc_00323A2E:
    W32(c.edi + 0x218u, c.eax);  // 00323A2E mov [edi+0x218], eax
    c.edx = R32(c.eax);  // 00323A34 mov edx, [eax]
    Push(c, 0x3u);  // 00323A36 push 0x03
    c.ecx = c.eax;  // 00323A38 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x00323A40);  // 00323A3A call [edx+0x13C]
    c.ecx = R32(c.edi + 0x218u);  // 00323A40 mov ecx, [edi+0x218]
    SetLow8(c.eax, 0xFFu);  // 00323A46 mov al, 0xFF
    c.edi = Pop(c);  // 00323A48 pop edi
    W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 00323A49 mov byte ptr [esp+0x0C], al
    W8(c.esp + 0xDu, uint8_t((c.eax & 0xFF)));  // 00323A4D mov byte ptr [esp+0x0D], al
    W8(c.esp + 0xEu, uint8_t((c.eax & 0xFF)));  // 00323A51 mov byte ptr [esp+0x0E], al
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 00323A55 mov byte ptr [esp+0x0F], al
    c.eax = R32(c.ecx);  // 00323A59 mov eax, [ecx]
    c.edx = R32(c.esp + 0xCu);  // 00323A5B mov edx, [esp+0x0C]
    c.esi = Pop(c);  // 00323A5F pop esi
    c.ebx = Pop(c);  // 00323A60 pop ebx
    W32(c.esp + 0x4u, c.edx);  // 00323A61 mov [esp+0x04], edx
    return Jump(c, R32(c.eax + 0x90u));  // 00323A65 jmp [eax+0x90]
}

// HudCompLed_Update (00323730): the led1 picture of a component (ecx; dt on the stack, ret 4) while it is shown (+4) with a panel (+8): the timer +0xec run down by dt to 0, and the picture's alpha (its vtable +0x7c, jumped to) 1 at 0, else a triangle wave of the timer over the four bounds 0x83ed38, 0x83eeb8, 0x83eb10, 0x83ecb0
void HudCompLed_Update(X86Context& c) {
    double da = 0, db = 0;
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x4u)));  // 00323730 mov al, byte ptr [ecx+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_00323799;  // 00323735 jz 0x00323799
    c.edx = R32(c.ecx + 0x8u);  // 00323737 mov edx, [ecx+0x08]
    if (c.edx == 0) goto loc_00323799;  // 0032373C jz 0x00323799
    LoadSS(c, 1, R32(c.ecx + 0xECu));  // 0032373E movss xmm1, dword ptr [ecx+0xEC]
    c.xmm[0] = X86Xmm{};  // 00323746 xorps xmm0, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0032374C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00323750 jp 0x0032376D
        Push(c, 0x82DAF4u);  // 00323752 push 0x82DAF4
        c.eax = c.edx;  // 00323757 mov eax, edx
        CallAt(c, 0x00321650, 0x0032375E);  // 00323759 call 0x00321650
        c.edx = R32(c.eax);  // 0032375E mov edx, [eax]
        W32(c.esp + 0x4u, 0x3F800000u);  // 00323760 mov dword ptr [esp+0x04], 0x3F800000
        c.ecx = c.eax;  // 00323768 mov ecx, eax
        return Jump(c, R32(c.edx + 0x7Cu));  // 0032376A jmp [edx+0x7C]
    }
    LoadSS(c, 1, R32(c.ecx + 0xECu));  // 0032376D movss xmm1, dword ptr [ecx+0xEC]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00323778 jbe 0x00323788
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x4u);  // 0032377A subss xmm1, [esp+0x04]
        W32(c.ecx + 0xECu, c.xmm[1].u[0]);  // 00323780 movss [ecx+0xEC], xmm1
    }
    if (!(c.xmm[0].f[0] > F(c.ecx + 0xECu))) goto loc_0032379C;  // 0032378F jbe 0x0032379C
    W32(c.ecx + 0xECu, c.xmm[0].u[0]);  // 00323791 movss [ecx+0xEC], xmm0
loc_00323799:
    return Ret(c, 0x4);  // 00323799 ret 0x04
loc_0032379C:
    x87_push(c, double(F(c.ecx + 0xECu)));  // 0032379C fld [ecx+0xEC]
    { uint32_t ea = (uint32_t)(0x83ED38u); x87_push(c, kernel::G<double>(ea)); }  // 003237A2 fld [0x0083ED38]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 003237A8 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 003237AA fstp st0
    if (!(da >= db)) goto loc_003237D0;  // 003237AC jb 0x003237D0
    { uint32_t ea = (uint32_t)(0x83EEB8u); x87_push(c, kernel::G<double>(ea)); }  // 003237AE fld [0x0083EEB8]
    x87_push(c, double(F(c.ecx + 0xECu)));  // 003237B4 fld [ecx+0xEC]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 003237BA fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 003237BC fstp st0
    if (!(da > db)) goto loc_003237D0;  // 003237BE jbe 0x003237D0
    x87_push(c, double(F(c.ecx + 0xECu)));  // 003237C0 fld [ecx+0xEC]
    { uint32_t ea = (uint32_t)(0x83EEB8u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 003237C6 fsub [0x0083EEB8]
    { double s = ST(c, 0); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 003237CC fadd st0, st0
    goto loc_00323844;  // 003237CE jmp 0x00323844
loc_003237D0:
    x87_push(c, double(F(c.ecx + 0xECu)));  // 003237D0 fld [ecx+0xEC]
    { uint32_t ea = (uint32_t)(0x83EEB8u); x87_push(c, kernel::G<double>(ea)); }  // 003237D6 fld [0x0083EEB8]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 003237DC fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 003237DE fstp st0
    if (!(da >= db)) goto loc_00323802;  // 003237E0 jb 0x00323802
    { uint32_t ea = (uint32_t)(0x83EB10u); x87_push(c, kernel::G<double>(ea)); }  // 003237E2 fld [0x0083EB10]
    x87_push(c, double(F(c.ecx + 0xECu)));  // 003237E8 fld [ecx+0xEC]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 003237EE fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 003237F0 fstp st0
    if (!(da > db)) goto loc_00323802;  // 003237F2 jbe 0x00323802
    x87_push(c, double(F(c.ecx + 0xECu)));  // 003237F4 fld [ecx+0xEC]
    { uint32_t ea = (uint32_t)(0x83EB10u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 003237FA fsub [0x0083EB10]
    goto loc_0032383C;  // 00323800 jmp 0x0032383C
loc_00323802:
    x87_push(c, double(F(c.ecx + 0xECu)));  // 00323802 fld [ecx+0xEC]
    { uint32_t ea = (uint32_t)(0x83EB10u); x87_push(c, kernel::G<double>(ea)); }  // 00323808 fld [0x0083EB10]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0032380E fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00323810 fstp st0
    if (!(da >= db)) goto loc_00323836;  // 00323812 jb 0x00323836
    { uint32_t ea = (uint32_t)(0x83ECB0u); x87_push(c, kernel::G<double>(ea)); }  // 00323814 fld [0x0083ECB0]
    x87_push(c, double(F(c.ecx + 0xECu)));  // 0032381A fld [ecx+0xEC]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00323820 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00323822 fstp st0
    if (!(da > db)) goto loc_00323836;  // 00323824 jbe 0x00323836
    x87_push(c, double(F(c.ecx + 0xECu)));  // 00323826 fld [ecx+0xEC]
    { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0032382C fsub [0x0083ECB0]
    { double s = ST(c, 0); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00323832 fadd st0, st0
    goto loc_00323844;  // 00323834 jmp 0x00323844
loc_00323836:
    x87_push(c, double(F(c.ecx + 0xECu)));  // 00323836 fld [ecx+0xEC]
loc_0032383C:
    { double s = ST(c, 0); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0032383C fadd st0, st0
    { uint32_t ea = (uint32_t)(0x83EB10u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 0032383E fsubr [0x0083EB10]
loc_00323844:
    Push(c, 0x82DAF4u);  // 00323844 push 0x82DAF4
    FstpF(c, c.esp + 0x8u);  // 00323849 fstp [esp+0x08]
    c.eax = c.edx;  // 0032384D mov eax, edx
    CallAt(c, 0x00321650, 0x00323854);  // 0032384F call 0x00321650
    c.ecx = R32(c.esp + 0x4u);  // 00323854 mov ecx, [esp+0x04]
    c.edx = R32(c.eax);  // 00323858 mov edx, [eax]
    W32(c.esp + 0x4u, c.ecx);  // 0032385A mov [esp+0x04], ecx
    c.ecx = c.eax;  // 0032385E mov ecx, eax
    return Jump(c, R32(c.edx + 0x7Cu));  // 00323860 jmp [edx+0x7C]
}

// HudCompTankIcon_Setup (00323FA0): the tank icon component (ecx; the HUD panel on the stack, ret 4): the stance_stand picture's position read, two pictures made (0x40 bytes each, 0x317050: Tank_Base at +8, Tank_Turret at +0xc), each given its texture (tankbody, tankturret: vtable +0x3c with a white colour and a unit square) and placed by the stance picture with offsets 0x83eb5c, 0x83ece8 and 0x83eed0 (vtable +0x8c)
void HudCompTankIcon_Setup(X86Context& c) {
    c.esp = c.esp - 0x44u;  // 00323FA0 sub esp, 0x44
    c.eax = R32(c.esp + 0x48u);  // 00323FA3 mov eax, [esp+0x48]
    Push(c, c.esi);  // 00323FA7 push esi
    Push(c, c.edi);  // 00323FA8 push edi
    Push(c, 0x82DF98u);  // 00323FA9 push 0x82DF98
    c.edi = c.ecx;  // 00323FAE mov edi, ecx
    CallAt(c, 0x00321650, 0x00323FB5);  // 00323FB0 call 0x00321650
    c.esi = c.eax;  // 00323FB5 mov esi, eax
    c.eax = R32(c.esi);  // 00323FB7 mov eax, [esi]
    c.ecx = c.esi;  // 00323FB9 mov ecx, esi
    CallAt(c, R32(c.eax + 0x9Cu), 0x00323FC1);  // 00323FBB call [eax+0x9C]
    FstpF(c, c.esp + 0x8u);  // 00323FC1 fstp [esp+0x08]
    c.edx = R32(c.esi);  // 00323FC5 mov edx, [esi]
    c.ecx = c.esi;  // 00323FC7 mov ecx, esi
    CallAt(c, R32(c.edx + 0xA0u), 0x00323FCF);  // 00323FC9 call [edx+0xA0]
    FstpF(c, c.esp + 0x50u);  // 00323FCF fstp [esp+0x50]
    c.xmm[0] = X86Xmm{};  // 00323FD3 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x830C1Cu));  // 00323FD6 movss xmm1, dword ptr [0x00830C1C]
    SetLow8(c.eax, 0xFFu);  // 00323FDE mov al, 0xFF
    Push(c, 0x40u);  // 00323FE0 push 0x40
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00323FE2 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00323FE8 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00323FEE movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00323FF4 movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00323FFA movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00324000 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00324006 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 0032400C movss [esp+0x3C], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00324012 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00324018 movss [esp+0x44], xmm1
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0032401E movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00324024 movss [esp+0x4C], xmm0
    W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 0032402A mov byte ptr [esp+0x10], al
    W8(c.esp + 0x11u, uint8_t((c.eax & 0xFF)));  // 0032402E mov byte ptr [esp+0x11], al
    W8(c.esp + 0x12u, uint8_t((c.eax & 0xFF)));  // 00324032 mov byte ptr [esp+0x12], al
    W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 00324036 mov byte ptr [esp+0x13], al
    W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 0032403A mov byte ptr [esp+0x14], al
    W8(c.esp + 0x15u, uint8_t((c.eax & 0xFF)));  // 0032403E mov byte ptr [esp+0x15], al
    W8(c.esp + 0x16u, uint8_t((c.eax & 0xFF)));  // 00324042 mov byte ptr [esp+0x16], al
    W8(c.esp + 0x17u, uint8_t((c.eax & 0xFF)));  // 00324046 mov byte ptr [esp+0x17], al
    W8(c.esp + 0x18u, uint8_t((c.eax & 0xFF)));  // 0032404A mov byte ptr [esp+0x18], al
    W8(c.esp + 0x19u, uint8_t((c.eax & 0xFF)));  // 0032404E mov byte ptr [esp+0x19], al
    W8(c.esp + 0x1Au, uint8_t((c.eax & 0xFF)));  // 00324052 mov byte ptr [esp+0x1A], al
    W8(c.esp + 0x1Bu, uint8_t((c.eax & 0xFF)));  // 00324056 mov byte ptr [esp+0x1B], al
    W8(c.esp + 0x1Cu, uint8_t((c.eax & 0xFF)));  // 0032405A mov byte ptr [esp+0x1C], al
    W8(c.esp + 0x1Du, uint8_t((c.eax & 0xFF)));  // 0032405E mov byte ptr [esp+0x1D], al
    W8(c.esp + 0x1Eu, uint8_t((c.eax & 0xFF)));  // 00324062 mov byte ptr [esp+0x1E], al
    W8(c.esp + 0x1Fu, uint8_t((c.eax & 0xFF)));  // 00324066 mov byte ptr [esp+0x1F], al
    CallAt(c, 0x00042C10, 0x0032406F);  // 0032406A call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0032406F add esp, 0x04
    if (c.eax != 0) {  // 00324074 jz 0x00324084
        Push(c, 0x82DD30u);  // 00324076 push 0x82DD30
        c.esi = c.eax;  // 0032407B mov esi, eax
        CallAt(c, 0x00317050, 0x00324082);  // 0032407D call 0x00317050
        goto loc_00324086;  // 00324082 jmp 0x00324086
    }
    c.eax = 0u;  // 00324084 xor eax, eax
loc_00324086:
    Push(c, 0x40u);  // 00324086 push 0x40
    W32(c.edi + 0x8u, c.eax);  // 00324088 mov [edi+0x08], eax
    CallAt(c, 0x00042C10, 0x00324090);  // 0032408B call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00324090 add esp, 0x04
    if (c.eax != 0) {  // 00324095 jz 0x003240A5
        Push(c, 0x82DD24u);  // 00324097 push 0x82DD24
        c.esi = c.eax;  // 0032409C mov esi, eax
        CallAt(c, 0x00317050, 0x003240A3);  // 0032409E call 0x00317050
        goto loc_003240A7;  // 003240A3 jmp 0x003240A7
    }
    c.eax = 0u;  // 003240A5 xor eax, eax
loc_003240A7:
    c.ecx = R32(c.edi + 0x8u);  // 003240A7 mov ecx, [edi+0x08]
    Push(c, 0x82DD18u);  // 003240AA push 0x82DD18
    Push(c, 0x0u);  // 003240AF push 0x00
    Push(c, 0x7u);  // 003240B1 push 0x07
    c.edx = c.esp + 0x18u;  // 003240B3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 003240B7 push edx
    c.edx = c.esp + 0x2Cu;  // 003240B8 lea edx, [esp+0x2C]
    W32(c.edi + 0xCu, c.eax);  // 003240BC mov [edi+0x0C], eax
    c.eax = R32(c.ecx);  // 003240BF mov eax, [ecx]
    Push(c, c.edx);  // 003240C1 push edx
    CallAt(c, R32(c.eax + 0x3Cu), 0x003240C5);  // 003240C2 call [eax+0x3C]
    c.ecx = R32(c.edi + 0xCu);  // 003240C5 mov ecx, [edi+0x0C]
    c.eax = R32(c.ecx);  // 003240C8 mov eax, [ecx]
    Push(c, 0x82DD0Cu);  // 003240CA push 0x82DD0C
    Push(c, 0x0u);  // 003240CF push 0x00
    Push(c, 0x7u);  // 003240D1 push 0x07
    c.edx = c.esp + 0x18u;  // 003240D3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 003240D7 push edx
    c.edx = c.esp + 0x2Cu;  // 003240D8 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 003240DC push edx
    CallAt(c, R32(c.eax + 0x3Cu), 0x003240E0);  // 003240DD call [eax+0x3C]
    x87_push(c, double(F(c.esp + 0x8u)));  // 003240E0 fld [esp+0x08]
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 003240E4 movss xmm0, dword ptr [esp+0x50]
    { uint32_t ea = (uint32_t)(0x83EB5Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 003240EA fadd [0x0083EB5C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ECE8u);  // 003240F0 subss xmm0, [0x0083ECE8]
    c.ecx = R32(c.edi + 0x8u);  // 003240F8 mov ecx, [edi+0x08]
    c.eax = R32(c.ecx);  // 003240FB mov eax, [ecx]
    FstpF(c, c.esp + 0x8u);  // 003240FD fstp [esp+0x08]
    c.esi = R32(c.esp + 0x8u);  // 00324101 mov esi, [esp+0x08]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00324105 movss [esp+0x50], xmm0
    c.edx = R32(c.esp + 0x50u);  // 0032410B mov edx, [esp+0x50]
    Push(c, c.edx);  // 0032410F push edx
    Push(c, c.esi);  // 00324110 push esi
    CallAt(c, R32(c.eax + 0x8Cu), 0x00324117);  // 00324111 call [eax+0x8C]
    c.ecx = R32(c.edi + 0xCu);  // 00324117 mov ecx, [edi+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 0032411A movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EED0u);  // 00324120 subss xmm0, [0x0083EED0]
    c.eax = R32(c.ecx);  // 00324128 mov eax, [ecx]
    Push(c, c.ecx);  // 0032412A push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0032412B movss [esp], xmm0
    Push(c, c.esi);  // 00324130 push esi
    CallAt(c, R32(c.eax + 0x8Cu), 0x00324137);  // 00324131 call [eax+0x8C]
    c.edi = Pop(c);  // 00324137 pop edi
    c.esi = Pop(c);  // 00324138 pop esi
    c.esp = c.esp + 0x44u;  // 00324139 add esp, 0x44
    return Ret(c, 0x4);  // 0032413C ret 0x04
}

// HudCompHealth_Setup (00324560): the health component (ecx; the HUD panel on the stack, ret 4): the hudhealthbar (+8), hudhealthback (+0xc) and hudhealthcross (+0x10) pictures, and a 0x40-byte bar object made (vtable 0x82a2c0, kept at +0x14) on the bar picture, its width set from its own width getter plus 1
void HudCompHealth_Setup(X86Context& c) {
    Push(c, c.ebx);  // 00324560 push ebx
    Push(c, c.esi);  // 00324561 push esi
    c.esi = R32(c.esp + 0xCu);  // 00324562 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 00324566 push edi
    Push(c, 0x82DF1Cu);  // 00324567 push 0x82DF1C
    c.eax = c.esi;  // 0032456C mov eax, esi
    c.edi = c.ecx;  // 0032456E mov edi, ecx
    CallAt(c, 0x00321650, 0x00324575);  // 00324570 call 0x00321650
    W32(c.edi + 0x8u, c.eax);  // 00324575 mov [edi+0x08], eax
    Push(c, 0x82DF0Cu);  // 00324578 push 0x82DF0C
    c.eax = c.esi;  // 0032457D mov eax, esi
    CallAt(c, 0x00321650, 0x00324584);  // 0032457F call 0x00321650
    W32(c.edi + 0xCu, c.eax);  // 00324584 mov [edi+0x0C], eax
    Push(c, 0x82DEFCu);  // 00324587 push 0x82DEFC
    c.eax = c.esi;  // 0032458C mov eax, esi
    CallAt(c, 0x00321650, 0x00324593);  // 0032458E call 0x00321650
    Push(c, 0x40u);  // 00324593 push 0x40
    W32(c.edi + 0x10u, c.eax);  // 00324595 mov [edi+0x10], eax
    CallAt(c, 0x00042C10, 0x0032459D);  // 00324598 call 0x00042C10
    c.esi = c.eax;  // 0032459D mov esi, eax
    c.ebx = 0u;  // 0032459F xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 003245A1 add esp, 0x04
    if (c.esi != c.ebx) {  // 003245A6 jz 0x00324609
        LoadSS(c, 0, R32(0x83EB20u));  // 003245A8 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 003245B0 movss [esi+0x04], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 003245B5 movss xmm0, dword ptr [0x00922EB8]
        W8(c.esi + 0x10u, uint8_t(0x4u));  // 003245BD mov byte ptr [esi+0x10], 0x04
        W32(c.esi, 0x82A2C0u);  // 003245C1 mov dword ptr [esi], 0x82A2C0
        W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 003245C7 movss [esi+0x14], xmm0
        W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 003245CC movss [esi+0x18], xmm0
        W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 003245D1 movss [esi+0x1C], xmm0
        Push(c, c.ebx);  // 003245D6 push ebx
        c.ecx = c.esi + 0x3Cu;  // 003245D7 lea ecx, [esi+0x3C]
        W32(c.esi + 0x20u, c.ebx);  // 003245DA mov [esi+0x20], ebx
        W32(c.esi + 0x24u, c.ebx);  // 003245DD mov [esi+0x24], ebx
        W32(c.esi + 0x28u, c.ebx);  // 003245E0 mov [esi+0x28], ebx
        CallAt(c, 0x0011D5D0, 0x003245E8);  // 003245E3 call 0x0011D5D0
        c.xmm[0] = X86Xmm{};  // 003245E8 xorps xmm0, xmm0
        W32(c.esi + 0x30u, c.xmm[0].u[0]);  // 003245EB movss [esi+0x30], xmm0
        LoadSS(c, 0, R32(0x83EB20u));  // 003245F0 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esi + 0x34u, c.xmm[0].u[0]);  // 003245F8 movss [esi+0x34], xmm0
        W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 003245FD movss [esi+0x38], xmm0
        W32(c.esi + 0x2Cu, c.ebx);  // 00324602 mov [esi+0x2C], ebx
        c.ecx = c.esi;  // 00324605 mov ecx, esi
        goto loc_0032460B;  // 00324607 jmp 0x0032460B
    }
    c.ecx = 0u;  // 00324609 xor ecx, ecx
loc_0032460B:
    c.edx = R32(c.edi + 0x8u);  // 0032460B mov edx, [edi+0x08]
    W32(c.edi + 0x14u, c.ecx);  // 0032460E mov [edi+0x14], ecx
    c.eax = R32(c.ecx);  // 00324611 mov eax, [ecx]
    Push(c, c.edx);  // 00324613 push edx
    CallAt(c, R32(c.eax + 0x38u), 0x00324617);  // 00324614 call [eax+0x38]
    c.ecx = R32(c.edi + 0x14u);  // 00324617 mov ecx, [edi+0x14]
    c.esi = R32(c.ecx);  // 0032461A mov esi, [ecx]
    CallAt(c, R32(c.esi + 0x28u), 0x0032461F);  // 0032461C call [esi+0x28]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0032461F fadd [0x0083EB20]
    Push(c, c.ecx);  // 00324625 push ecx
    c.ecx = R32(c.edi + 0x14u);  // 00324626 mov ecx, [edi+0x14]
    FstpF(c, c.esp);  // 00324629 fstp [esp]
    CallAt(c, R32(c.esi + 0x24u), 0x0032462F);  // 0032462C call [esi+0x24]
    c.edi = Pop(c);  // 0032462F pop edi
    c.esi = Pop(c);  // 00324630 pop esi
    c.ebx = Pop(c);  // 00324631 pop ebx
    return Ret(c, 0x4);  // 00324632 ret 0x04
}

// HudCompPair_SetShown (00318FB0): a HUD component's (ecx) two pictures (+8, +0xc) shown or hidden (the first argument's low byte) with the alpha (the second argument, a float) by 0x3166a0; its third element (+0x10) faded to 0.75 over 1 (vtable +0x5c, jumped to) when shown, else set to 1 (vtable +0x60); ret 8
void HudCompPair_SetShown(X86Context& c) {
    uint32_t ua = 0;
    LoadSS(c, 3, R32(c.esp + 0x8u));  // 00318FB0 movss xmm3, dword ptr [esp+0x08]
    Push(c, c.ebx);  // 00318FB6 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x8u)));  // 00318FB7 mov bl, byte ptr [esp+0x08]
    Push(c, c.esi);  // 00318FBB push esi
    c.esi = c.ecx;  // 00318FBC mov esi, ecx
    c.edx = R32(c.esi + 0x8u);  // 00318FBE mov edx, [esi+0x08]
    SetLow8(c.eax, (c.ebx & 0xFF));  // 00318FC1 mov al, bl
    c.xmm[0] = c.xmm[3];  // 00318FC3 movaps xmm0, xmm3
    CallAt(c, 0x003166A0, 0x00318FCB);  // 00318FC6 call 0x003166A0
    c.edx = R32(c.esi + 0xCu);  // 00318FCB mov edx, [esi+0x0C]
    SetLow8(c.eax, (c.ebx & 0xFF));  // 00318FCE mov al, bl
    CallAt(c, 0x003166A0, 0x00318FD5);  // 00318FD0 call 0x003166A0
    ua = (c.ebx & 0xFF);
    c.ecx = R32(c.esi + 0x10u);  // 00318FD7 mov ecx, [esi+0x10]
    if (ua != 0) {  // 00318FDA jz 0x00318FF3
        c.eax = R32(c.ecx);  // 00318FDC mov eax, [ecx]
        c.esi = Pop(c);  // 00318FDE pop esi
        c.ebx = Pop(c);  // 00318FDF pop ebx
        W32(c.esp + 0x8u, 0x3F800000u);  // 00318FE0 mov dword ptr [esp+0x08], 0x3F800000
        W32(c.esp + 0x4u, 0x3F400000u);  // 00318FE8 mov dword ptr [esp+0x04], 0x3F400000
        return Jump(c, R32(c.eax + 0x5Cu));  // 00318FF0 jmp [eax+0x5C]
    }
    c.edx = R32(c.ecx);  // 00318FF3 mov edx, [ecx]
    Push(c, 0x3F800000u);  // 00318FF5 push 0x3F800000
    CallAt(c, R32(c.edx + 0x60u), 0x00318FFD);  // 00318FFA call [edx+0x60]
    c.esi = Pop(c);  // 00318FFD pop esi
    c.ebx = Pop(c);  // 00318FFE pop ebx
    return Ret(c, 0x8);  // 00318FFF ret 0x08
}
}  // namespace

DECOMP_FUNC(00323970) { decomp::HudCompUseHint_Setup(ctx); }
DECOMP_FUNC(00323730) { decomp::HudCompLed_Update(ctx); }
DECOMP_FUNC(00323FA0) { decomp::HudCompTankIcon_Setup(ctx); }
DECOMP_FUNC(00324560) { decomp::HudCompHealth_Setup(ctx); }
DECOMP_FUNC(00318FB0) { decomp::HudCompPair_SetShown(ctx); }

// ---- from fe_misc.cpp ----
// Front-end leftovers, decompiled: the memory unit's "not enough blocks" message and the three free space checks that
// show it, the profile keyboard's backspace, the HUD weapon name's construction, a save slot's (and every slot's) set
// up, a profile's defaults, the profile menu's choice of a save slot and its slot texts, the autosave menu's slots
// read, and the difficulty menu's set up.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t X86Context::*kEcx_fe_misc = &X86Context::ecx;
constexpr uint32_t X86Context::*kEsi = &X86Context::esi;

constexpr uint32_t kAlloc = 0x00042C10;    // Z_Malloc (cdecl, the size)

// the game's stack depth below the entry esp for the life of the scope (its pushes and locals), so the calls run on
// the same stack addresses as in the game (the C library keeps a stack address in a global)
struct Depth {
    uint32_t saved;
    explicit Depth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~Depth() { t_ctx->esp = saved; }
};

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
        text = CallRegs(0x00315B10, {{kEcx_fe_misc, colour}, {kEsi, text}},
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
}  // namespace
}  // namespace

// the component in edi
DECOMP_FUNC(00318BF0) {
    ctx.eax = decomp::HudCompWeaponName_Ctor(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// ---- from hud.cpp ----
// The HUD's manager and its components (health, ammo, grenades, stance, hint, compass, the tank's parts), decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The components are C++ objects of the game: +0 the vtable, +4 visible (a byte), then pointers to the UI elements
// they draw (vtable +0x44 draws a picture, +0x3c a text). Their methods are thiscall (the object in ecx).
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
uint32_t VCall_hud(uint32_t object, uint32_t slot, std::initializer_list<uint32_t> args = {}) {
    return CallReg(&X86Context::ecx, object, at<uint32_t>(at<uint32_t>(object, 0), slot), args);
}

// a UI element's draw: a picture (vtable +0x44) or a text (+0x3c)
void Draw(uint32_t element) { VCall_hud(element, 0x44); }
void DrawText(uint32_t element) { VCall_hud(element, 0x3C); }

bool Visible(uint32_t self) { return at<uint8_t>(self, 4) != 0; }
// the component's own "shown" test (vtable +0x10), a byte
bool Shown(uint32_t self) { return (VCall_hud(self, 0x10) & 0xFF) != 0; }
uint32_t Element(uint32_t self, uint32_t offset) { return at<uint32_t>(self, offset); }
}  // namespace

// a component shown or hidden (+4)
void HudComponent_SetVisible(uint32_t self, uint32_t on) { at<uint8_t>(self, 4) = uint8_t(on); }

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
        VCall_hud(Element(self, 0xC + uint32_t(i) * 8), 0x34, {word});
        VCall_hud(Element(self, 0x10 + uint32_t(i) * 8), 0x34, {(word & 0xFFFFFF00u) | (on ? 0u : 1u)});
    }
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

}  // namespace

// the component in ecx, the flag on the stack (ret 4)
namespace decomp::exact {
static void HudComponent_SetVisible(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 00011FC0 mov al, byte ptr [esp+0x04]
    W8(c.ecx + 0x4u, uint8_t((c.eax & 0xFF)));  // 00011FC4 mov byte ptr [ecx+0x04], al
    return Ret(c, 0x4);  // 00011FC7 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00011FC0) { decomp::exact::HudComponent_SetVisible(ctx); }

// the component in ecx in each of these
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// the tank icon: its two pictures (+8, +0xc)
static void HudCompTankIcon_Draw(X86Context& c) {
    Push(c, c.esi);  // 00311330 push esi
    c.esi = c.ecx;  // 00311331 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4u)));  // 00311333 mov al, byte ptr [esi+0x04]
    if ((c.eax & 0xFF) != 0) {  // 00311338 jz 0x0031134B
        c.ecx = R32(c.esi + 0x8u);  // 0031133A mov ecx, [esi+0x08]
        c.eax = R32(c.ecx);  // 0031133D mov eax, [ecx]
        CallAt(c, R32(c.eax + 0x44u), 0x00311342);  // 0031133F call [eax+0x44]
        c.ecx = R32(c.esi + 0xCu);  // 00311342 mov ecx, [esi+0x0C]
        c.edx = R32(c.ecx);  // 00311345 mov edx, [ecx]
        c.esi = Pop(c);  // 00311347 pop esi
        return Jump(c, R32(c.edx + 0x44u));  // 00311348 jmp [edx+0x44]
    }
    c.esi = Pop(c);  // 0031134B pop esi
    return Ret(c);  // 0031134C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00311330) { decomp::exact::HudCompTankIcon_Draw(ctx); }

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
namespace decomp::exact {
// the attached component (+0x3c) destroyed (its deleting destructor, vtable +0, with 1) and let go, +0x44 cleared
static void HudManager_Detach(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00311AE0 push esi
    c.esi = c.ecx;  // 00311AE1 mov esi, ecx
    c.ecx = R32(c.esi + 0x3Cu);  // 00311AE3 mov ecx, [esi+0x3C]
    ua = c.ecx;
    W32(c.esi + 0x44u, 0x0u);  // 00311AE8 mov dword ptr [esi+0x44], 0x00
    if (ua != 0) {  // 00311AEF jz 0x00311AF7
        c.eax = R32(c.ecx);  // 00311AF1 mov eax, [ecx]
        Push(c, 0x1u);  // 00311AF3 push 0x01
        CallAt(c, R32(c.eax), 0x00311AF7);  // 00311AF5 call [eax]
    }
    W32(c.esi + 0x3Cu, 0x0u);  // 00311AF7 mov dword ptr [esi+0x3C], 0x00
    c.esi = Pop(c);  // 00311AFE pop esi
    return Ret(c, 0x4);  // 00311AFF ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00311AE0) { decomp::exact::HudManager_Detach(ctx); }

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
namespace decomp::exact {
static void HudCompTankShells_Setup(X86Context& c) {
    Push(c, c.esi);  // 003242B0 push esi
    Push(c, c.edi);  // 003242B1 push edi
    c.edi = R32(c.esp + 0xCu);  // 003242B2 mov edi, [esp+0x0C]
    Push(c, 0x82DD8Cu);  // 003242B6 push 0x82DD8C
    c.eax = c.edi;  // 003242BB mov eax, edi
    c.esi = c.ecx;  // 003242BD mov esi, ecx
    CallAt(c, 0x00321650, 0x003242C4);  // 003242BF call 0x00321650
    W32(c.esi + 0x8u, c.eax);  // 003242C4 mov [esi+0x08], eax
    Push(c, 0x82DD7Cu);  // 003242C7 push 0x82DD7C
    c.eax = c.edi;  // 003242CC mov eax, edi
    CallAt(c, 0x00321650, 0x003242D3);  // 003242CE call 0x00321650
    c.edi = Pop(c);  // 003242D3 pop edi
    W32(c.esi + 0xCu, c.eax);  // 003242D4 mov [esi+0x0C], eax
    c.esi = Pop(c);  // 003242D7 pop esi
    return Ret(c, 0x4);  // 003242D8 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(003242B0) { decomp::exact::HudCompTankShells_Setup(ctx); }

namespace decomp::exact {
// the grenades from the panel: two pictures (0x82dec8, 0x82deb8) and the count's text (0x3215c0, ebx the name 0x82dea8)
static void HudCompGrenades_Setup(X86Context& c) {
    Push(c, c.ebx);  // 00324480 push ebx
    Push(c, c.esi);  // 00324481 push esi
    Push(c, c.edi);  // 00324482 push edi
    c.edi = R32(c.esp + 0x10u);  // 00324483 mov edi, [esp+0x10]
    Push(c, 0x82DEC8u);  // 00324487 push 0x82DEC8
    c.eax = c.edi;  // 0032448C mov eax, edi
    c.esi = c.ecx;  // 0032448E mov esi, ecx
    CallAt(c, 0x00321650, 0x00324495);  // 00324490 call 0x00321650
    W32(c.esi + 0x8u, c.eax);  // 00324495 mov [esi+0x08], eax
    Push(c, 0x82DEB8u);  // 00324498 push 0x82DEB8
    c.eax = c.edi;  // 0032449D mov eax, edi
    CallAt(c, 0x00321650, 0x003244A4);  // 0032449F call 0x00321650
    Push(c, c.edi);  // 003244A4 push edi
    c.ebx = 0x82DEA8u;  // 003244A5 mov ebx, 0x82DEA8
    W32(c.esi + 0xCu, c.eax);  // 003244AA mov [esi+0x0C], eax
    CallAt(c, 0x003215C0, 0x003244B2);  // 003244AD call 0x003215C0
    c.edi = Pop(c);  // 003244B2 pop edi
    W32(c.esi + 0x10u, c.eax);  // 003244B3 mov [esi+0x10], eax
    c.esi = Pop(c);  // 003244B6 pop esi
    c.ebx = Pop(c);  // 003244B7 pop ebx
    return Ret(c, 0x4);  // 003244B8 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00324480) { decomp::exact::HudCompGrenades_Setup(ctx); }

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

// ---- from hud_update.cpp ----
// The HUD's per-frame updates, decompiled: the HUD manager's update of each component, its widescreen placement and
// the ammo counter's texts.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The HUD manager and its components are C++ objects of the game (thiscall: the object in ecx). The manager holds
// its components at +4..+0x40; each component's vtable +8 is its update (the frame time on the stack), +0x18 its
// widescreen placement, and a text element's vtable +0x78 sets its string.
namespace decomp {
namespace {

constexpr uint32_t kSprintf = 0x001EE901;            // sprintf(buffer, format, ...)
constexpr uint32_t kEmpty = 0x0082DFEB;              // ""
constexpr uint32_t kWidescreen = 0x00948F64;         // the widescreen setting
constexpr uint32_t kKeyNameForCommand = 0x00319B40;  // the manager's key names looked up (the manager in ebx)

// a call that leaves eax, ecx and edx as the callee leaves them (the caller reads them on)
uint32_t CallLeave(uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

// a method of a game object by its vtable slot (thiscall: the object in ecx), eax, ecx and edx left as it leaves them
uint32_t VCall_hud_update(uint32_t object, uint32_t slot, std::initializer_list<uint32_t> args = {}) {
    t_ctx->ecx = object;
    return CallLeave(at<uint32_t>(at<uint32_t>(object, 0), slot), args);
}
}  // namespace

// HudManager_SetWidescreen: each component placed for the widescreen setting (on, the whole word the caller
// pushed): vtable +0x18 with its width, 50 (0x42480000), 590 (0x44138000) or 320 (0x43A00000); +0x3c has none
void HudManager_SetWidescreen(uint32_t self, uint32_t on) {
    static const struct {
        uint32_t offset, width;
    } kParts[] = {{0x04, 0x42480000}, {0x08, 0x42480000}, {0x0C, 0x44138000}, {0x10, 0x44138000},
                  {0x14, 0x44138000}, {0x18, 0x43A00000}, {0x1C, 0x42480000}, {0x20, 0x44138000},
                  {0x24, 0x43A00000}, {0x28, 0x44138000}, {0x2C, 0x44138000}, {0x30, 0x44138000},
                  {0x34, 0x43A00000}, {0x38, 0x42480000}, {0x40, 0x43A00000}};
    for (const auto& p : kParts) {
        const uint32_t part = at<uint32_t>(self, p.offset);
        t_ctx->eax = part != 0 ? at<uint32_t>(part, 0) : 0;  // eax as the game leaves it: the vtable, or 0
        if (part != 0) VCall_hud_update(part, 0x18, {on, p.width});
    }
}

// HudManager_Update: the key names looked up once (+0x54 clear), each component updated with the frame time
// (+4..+0x18, +0x30..+0x38), the widescreen placement redone when the setting changed (+0x58 the last one), the
// layout's own components (+0x5c: 1 the +0x24 one, 2 the +0x1c one, 3 the +0x28 and +0x2c ones), the fade timer
// +0x60 run up to 0x83ED78 and back to 0 (0x83EB34) once there, and the +0x40 component last
void HudManager_Update(uint32_t self, uint32_t dt) {
    if (at<uint8_t>(self, 0x54) == 0) CallReg(&X86Context::ebx, self, kKeyNameForCommand, {});
    uint32_t ecx = 0;
    for (uint32_t offset : {0x04u, 0x08u, 0x0Cu, 0x10u, 0x14u, 0x18u, 0x30u, 0x34u, 0x38u}) {
        ecx = at<uint32_t>(self, offset);
        if (ecx != 0) {
            VCall_hud_update(ecx, 8, {dt});
            ecx = t_ctx->ecx;
        }
    }
    const uint32_t widescreen = title_global<uint32_t>(kWidescreen);
    if (at<uint32_t>(self, 0x58) != widescreen) {
        // setnz cl: the low byte of ecx as the last call left it
        HudManager_SetWidescreen(self, (ecx & ~0xFFu) | (widescreen != 0 ? 1u : 0u));
        at<uint32_t>(self, 0x58) = title_global<uint32_t>(kWidescreen);
    }
    if (at<int32_t>(self, 0x5C) == 1) VCall_hud_update(at<uint32_t>(self, 0x24), 8, {dt});
    if (at<uint32_t>(self, 0x1C) != 0 && at<int32_t>(self, 0x5C) == 2) VCall_hud_update(at<uint32_t>(self, 0x1C), 8, {dt});
    if (at<int32_t>(self, 0x5C) == 3) {
        if (at<uint32_t>(self, 0x28) != 0) VCall_hud_update(at<uint32_t>(self, 0x28), 8, {dt});
        if (at<uint32_t>(self, 0x2C) != 0) VCall_hud_update(at<uint32_t>(self, 0x2C), 8, {dt});
    }
    const float fade = at<float>(self, 0x60);
    const float zero = g(0x0083EB34);
    if (fade > zero) {
        const float next = fade + std::bit_cast<float>(dt);
        at<float>(self, 0x60) = next;
        if (next >= g(0x0083ED78)) at<float>(self, 0x60) = zero;
    }
    if (at<uint32_t>(self, 0x40) != 0) VCall_hud_update(at<uint32_t>(self, 0x40), 8, {dt});
}

// HudCompAmmo_Update: the ammo counter's texts: nothing while hidden (+4); none (+0x1c set) in a vehicle (pm_flags
// 0x972610 bit 0x100000), without a player (0x971AA8) or a weapon. The weapon is the selected one (0x947FA4) when the
// player owns it (bit set 0x972940, below the weapon count 0x95F4D4), else the player state's (via 0x13860, byte 3).
// A grenade type (+0x98 == 5) is left as it was; else the clip (+0x14: the weapon's +0x5a0 ammo slot 0x9727D0, -1
// when it has +0x6ec) and the reserve (+0x18: BG_GetAmmoNotInClip 0x2B4FD0) capped at 999 and written with "%i"
// formats (0x82DED8, 0x82DED4) into the two texts (+0xc, +0x10); a weapon of type 8 shows no clip, and no reserve
// unless it has +0x6f4
void HudCompAmmo_Update(uint32_t self) {
    if (at<uint8_t>(self, 4) == 0) return;
    const uint32_t player = title_global<uint32_t>(0x00971AA8);
    if ((title_global<uint32_t>(0x00972610) & 0x100000) != 0 || player == 0) {
        at<uint8_t>(self, 0x1C) = 1;
        return;
    }
    int32_t weapon = title_global<int32_t>(0x00947FA4);
    if (weapon < 0 || weapon >= title_global<int32_t>(0x0095F4D4) ||
        (title_global<uint32_t>(0x00972940 + uint32_t(weapon >> 5) * 4) & (1u << (weapon & 0x1F))) == 0)
        weapon = at<uint8_t>(CallEax(0x00013860, player + 0x8C, {}), 3);
    if (weapon == 0) {
        at<uint8_t>(self, 0x1C) = 1;
        return;
    }
    const uint32_t defs = title_global<uint32_t>(0x0095F4D8);
    const uint32_t def = at<uint32_t>(defs, uint32_t(weapon) * 4);
    if (at<int32_t>(def, 0x98) == 5) return;
    const int32_t reserve = int32_t(CallEax(0x002B4FD0, uint32_t(weapon), {0x00972550}));
    at<int32_t>(self, 0x18) = reserve;
    at<int32_t>(self, 0x14) = -1;
    const uint32_t def2 = at<uint32_t>(defs, uint32_t(weapon) * 4);
    if (at<uint32_t>(def2, 0x6EC) == 0)
        at<uint32_t>(self, 0x14) = title_global<uint32_t>(0x009727D0 + at<uint32_t>(def2, 0x5A0) * 4);
    const int32_t clip = at<int32_t>(self, 0x14);
    bool show_clip = clip >= 0;
    bool show_reserve = reserve >= 0;
    if (clip > 999) at<int32_t>(self, 0x14) = 999;
    if (reserve > 999) at<int32_t>(self, 0x18) = 999;
    if (at<int32_t>(def, 0x98) == 8) {
        show_clip = false;
        if (at<uint32_t>(def, 0x6F4) == 0) show_reserve = false;
    }
    // the text buffer where the game's frame has it (esp+0x14 under its four pushes), the calls at its depth
    const uint32_t entry_esp = t_ctx->esp;
    const uint32_t buffer = entry_esp - 0x20;
    t_ctx->esp = entry_esp - 0x34;
    at<uint8_t>(buffer, 0) = 0;
    if (show_clip) {
        Call(kSprintf, {buffer, 0x0082DED8, at<uint32_t>(self, 0x14)});
        VCall_hud_update(at<uint32_t>(self, 0x0C), 0x78, {buffer});
        if (show_reserve) {
            Call(kSprintf, {buffer, 0x0082DED4, at<uint32_t>(self, 0x18)});
            VCall_hud_update(at<uint32_t>(self, 0x10), 0x78, {buffer});
        } else {
            VCall_hud_update(at<uint32_t>(self, 0x10), 0x78, {kEmpty});
        }
    } else if (show_reserve) {
        Call(kSprintf, {buffer, 0x0082DED4, at<uint32_t>(self, 0x18)});
        VCall_hud_update(at<uint32_t>(self, 0x0C), 0x78, {kEmpty});
        VCall_hud_update(at<uint32_t>(self, 0x10), 0x78, {buffer});
    }
    t_ctx->esp = entry_esp;
    at<uint8_t>(self, 0x1C) = 0;
}
}  // namespace

// the manager in esi, the setting on the stack (ret 4)
namespace decomp::exact {
static void HudManager_SetWidescreen(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esi + 0x4u);  // 00311800 mov eax, [esi+0x04]
    ua = c.eax;
    Push(c, c.edi);  // 00311805 push edi
    c.edi = R32(c.esp + 0x8u);  // 00311806 mov edi, [esp+0x08]
    if (ua != 0) {  // 0031180A jz 0x00311819
        c.ecx = c.eax;  // 0031180C mov ecx, eax
        c.eax = R32(c.ecx);  // 0031180E mov eax, [ecx]
        Push(c, 0x42480000u);  // 00311810 push 0x42480000
        Push(c, c.edi);  // 00311815 push edi
        CallAt(c, R32(c.eax + 0x18u), 0x00311819);  // 00311816 call [eax+0x18]
    }
    c.eax = R32(c.esi + 0x8u);  // 00311819 mov eax, [esi+0x08]
    if (c.eax != 0) {  // 0031181E jz 0x0031182D
        c.ecx = c.eax;  // 00311820 mov ecx, eax
        c.edx = R32(c.ecx);  // 00311822 mov edx, [ecx]
        Push(c, 0x42480000u);  // 00311824 push 0x42480000
        Push(c, c.edi);  // 00311829 push edi
        CallAt(c, R32(c.edx + 0x18u), 0x0031182D);  // 0031182A call [edx+0x18]
    }
    c.eax = R32(c.esi + 0xCu);  // 0031182D mov eax, [esi+0x0C]
    if (c.eax != 0) {  // 00311832 jz 0x00311841
        c.ecx = c.eax;  // 00311834 mov ecx, eax
        c.eax = R32(c.ecx);  // 00311836 mov eax, [ecx]
        Push(c, 0x44138000u);  // 00311838 push 0x44138000
        Push(c, c.edi);  // 0031183D push edi
        CallAt(c, R32(c.eax + 0x18u), 0x00311841);  // 0031183E call [eax+0x18]
    }
    c.eax = R32(c.esi + 0x10u);  // 00311841 mov eax, [esi+0x10]
    if (c.eax != 0) {  // 00311846 jz 0x00311855
        c.ecx = c.eax;  // 00311848 mov ecx, eax
        c.edx = R32(c.ecx);  // 0031184A mov edx, [ecx]
        Push(c, 0x44138000u);  // 0031184C push 0x44138000
        Push(c, c.edi);  // 00311851 push edi
        CallAt(c, R32(c.edx + 0x18u), 0x00311855);  // 00311852 call [edx+0x18]
    }
    c.eax = R32(c.esi + 0x14u);  // 00311855 mov eax, [esi+0x14]
    if (c.eax != 0) {  // 0031185A jz 0x00311869
        c.ecx = c.eax;  // 0031185C mov ecx, eax
        c.eax = R32(c.ecx);  // 0031185E mov eax, [ecx]
        Push(c, 0x44138000u);  // 00311860 push 0x44138000
        Push(c, c.edi);  // 00311865 push edi
        CallAt(c, R32(c.eax + 0x18u), 0x00311869);  // 00311866 call [eax+0x18]
    }
    c.eax = R32(c.esi + 0x18u);  // 00311869 mov eax, [esi+0x18]
    if (c.eax != 0) {  // 0031186E jz 0x0031187D
        c.ecx = c.eax;  // 00311870 mov ecx, eax
        c.edx = R32(c.ecx);  // 00311872 mov edx, [ecx]
        Push(c, 0x43A00000u);  // 00311874 push 0x43A00000
        Push(c, c.edi);  // 00311879 push edi
        CallAt(c, R32(c.edx + 0x18u), 0x0031187D);  // 0031187A call [edx+0x18]
    }
    c.eax = R32(c.esi + 0x1Cu);  // 0031187D mov eax, [esi+0x1C]
    if (c.eax != 0) {  // 00311882 jz 0x00311891
        c.ecx = c.eax;  // 00311884 mov ecx, eax
        c.eax = R32(c.ecx);  // 00311886 mov eax, [ecx]
        Push(c, 0x42480000u);  // 00311888 push 0x42480000
        Push(c, c.edi);  // 0031188D push edi
        CallAt(c, R32(c.eax + 0x18u), 0x00311891);  // 0031188E call [eax+0x18]
    }
    c.eax = R32(c.esi + 0x20u);  // 00311891 mov eax, [esi+0x20]
    if (c.eax != 0) {  // 00311896 jz 0x003118A5
        c.ecx = c.eax;  // 00311898 mov ecx, eax
        c.edx = R32(c.ecx);  // 0031189A mov edx, [ecx]
        Push(c, 0x44138000u);  // 0031189C push 0x44138000
        Push(c, c.edi);  // 003118A1 push edi
        CallAt(c, R32(c.edx + 0x18u), 0x003118A5);  // 003118A2 call [edx+0x18]
    }
    c.eax = R32(c.esi + 0x24u);  // 003118A5 mov eax, [esi+0x24]
    if (c.eax != 0) {  // 003118AA jz 0x003118B9
        c.ecx = c.eax;  // 003118AC mov ecx, eax
        c.eax = R32(c.ecx);  // 003118AE mov eax, [ecx]
        Push(c, 0x43A00000u);  // 003118B0 push 0x43A00000
        Push(c, c.edi);  // 003118B5 push edi
        CallAt(c, R32(c.eax + 0x18u), 0x003118B9);  // 003118B6 call [eax+0x18]
    }
    c.eax = R32(c.esi + 0x28u);  // 003118B9 mov eax, [esi+0x28]
    if (c.eax != 0) {  // 003118BE jz 0x003118CD
        c.ecx = c.eax;  // 003118C0 mov ecx, eax
        c.edx = R32(c.ecx);  // 003118C2 mov edx, [ecx]
        Push(c, 0x44138000u);  // 003118C4 push 0x44138000
        Push(c, c.edi);  // 003118C9 push edi
        CallAt(c, R32(c.edx + 0x18u), 0x003118CD);  // 003118CA call [edx+0x18]
    }
    c.eax = R32(c.esi + 0x2Cu);  // 003118CD mov eax, [esi+0x2C]
    if (c.eax != 0) {  // 003118D2 jz 0x003118E1
        c.ecx = c.eax;  // 003118D4 mov ecx, eax
        c.eax = R32(c.ecx);  // 003118D6 mov eax, [ecx]
        Push(c, 0x44138000u);  // 003118D8 push 0x44138000
        Push(c, c.edi);  // 003118DD push edi
        CallAt(c, R32(c.eax + 0x18u), 0x003118E1);  // 003118DE call [eax+0x18]
    }
    c.eax = R32(c.esi + 0x30u);  // 003118E1 mov eax, [esi+0x30]
    if (c.eax != 0) {  // 003118E6 jz 0x003118F5
        c.ecx = c.eax;  // 003118E8 mov ecx, eax
        c.edx = R32(c.ecx);  // 003118EA mov edx, [ecx]
        Push(c, 0x44138000u);  // 003118EC push 0x44138000
        Push(c, c.edi);  // 003118F1 push edi
        CallAt(c, R32(c.edx + 0x18u), 0x003118F5);  // 003118F2 call [edx+0x18]
    }
    c.eax = R32(c.esi + 0x34u);  // 003118F5 mov eax, [esi+0x34]
    if (c.eax != 0) {  // 003118FA jz 0x00311909
        c.ecx = c.eax;  // 003118FC mov ecx, eax
        c.eax = R32(c.ecx);  // 003118FE mov eax, [ecx]
        Push(c, 0x43A00000u);  // 00311900 push 0x43A00000
        Push(c, c.edi);  // 00311905 push edi
        CallAt(c, R32(c.eax + 0x18u), 0x00311909);  // 00311906 call [eax+0x18]
    }
    c.eax = R32(c.esi + 0x38u);  // 00311909 mov eax, [esi+0x38]
    if (c.eax != 0) {  // 0031190E jz 0x0031191D
        c.ecx = c.eax;  // 00311910 mov ecx, eax
        c.edx = R32(c.ecx);  // 00311912 mov edx, [ecx]
        Push(c, 0x42480000u);  // 00311914 push 0x42480000
        Push(c, c.edi);  // 00311919 push edi
        CallAt(c, R32(c.edx + 0x18u), 0x0031191D);  // 0031191A call [edx+0x18]
    }
    c.eax = R32(c.esi + 0x40u);  // 0031191D mov eax, [esi+0x40]
    if (c.eax != 0) {  // 00311922 jz 0x00311931
        c.ecx = c.eax;  // 00311924 mov ecx, eax
        c.eax = R32(c.ecx);  // 00311926 mov eax, [ecx]
        Push(c, 0x43A00000u);  // 00311928 push 0x43A00000
        Push(c, c.edi);  // 0031192D push edi
        CallAt(c, R32(c.eax + 0x18u), 0x00311931);  // 0031192E call [eax+0x18]
    }
    c.edi = Pop(c);  // 00311931 pop edi
    return Ret(c, 0x4);  // 00311932 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00311800) { decomp::exact::HudManager_SetWidescreen(ctx); }

// the manager in ecx, the frame time on the stack (ret 4)
DECOMP_FUNC(00319DF0) {
    decomp::HudManager_Update(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the component in ecx, the frame time on the stack (ret 4, unused)
DECOMP_FUNC(00319110) {
    decomp::HudCompAmmo_Update(ctx.ecx);
    ctx.esp += 4 + 4;
}

// ---- from mixed_small6.cpp ----
// Small free functions of the engine (ngl matrices and lights, particle actions, bounds), game script builtins, hud
// components and the CRT qsort (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// HudCompGrenadeCook_Update: the grenade cook hud component's update (0x3166a0): its two pictures' colours (+0x5c, +0x60 methods, 0.45 and 0.6 alpha) by whether it is shown, and its meter's fill (+0x9c, +0xb0 methods) from the cook time against the fuse (x87, the constants at 0x83ee10 and 0x83ec64)
void HudCompGrenadeCook_Update(X86Context& c) {
    uint32_t ua = 0;
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00319030 movss xmm0, dword ptr [esp+0x08]
    c.esp = c.esp - 0x8u;  // 00319036 sub esp, 0x08
    Push(c, c.ebx);  // 00319039 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x10u)));  // 0031903A mov bl, byte ptr [esp+0x10]
    Push(c, c.esi);  // 0031903E push esi
    c.esi = c.ecx;  // 0031903F mov esi, ecx
    c.edx = R32(c.esi + 0x8u);  // 00319041 mov edx, [esi+0x08]
    Push(c, c.edi);  // 00319044 push edi
    SetLow8(c.eax, (c.ebx & 0xFF));  // 00319045 mov al, bl
    CallAt(c, 0x003166A0, 0x0031904C);  // 00319047 call 0x003166A0
    ua = (c.ebx & 0xFF);
    Push(c, 0x3F19999Au);  // 0031904E push 0x3F19999A
    if (ua != 0) {  // 00319053 jz 0x00319076
        c.ecx = R32(c.esi + 0xCu);  // 00319055 mov ecx, [esi+0x0C]
        c.eax = R32(c.ecx);  // 00319058 mov eax, [ecx]
        Push(c, 0x3EE66667u);  // 0031905A push 0x3EE66667
        CallAt(c, R32(c.eax + 0x5Cu), 0x00319062);  // 0031905F call [eax+0x5C]
        c.ecx = R32(c.esi + 0x10u);  // 00319062 mov ecx, [esi+0x10]
        c.edx = R32(c.ecx);  // 00319065 mov edx, [ecx]
        Push(c, 0x3F19999Au);  // 00319067 push 0x3F19999A
        Push(c, 0x3EE66667u);  // 0031906C push 0x3EE66667
        CallAt(c, R32(c.edx + 0x5Cu), 0x00319074);  // 00319071 call [edx+0x5C]
        goto loc_0031908B;  // 00319074 jmp 0x0031908B
    }
    c.ecx = R32(c.esi + 0x10u);  // 00319076 mov ecx, [esi+0x10]
    c.eax = R32(c.ecx);  // 00319079 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x60u), 0x0031907E);  // 0031907B call [eax+0x60]
    c.ecx = R32(c.esi + 0xCu);  // 0031907E mov ecx, [esi+0x0C]
    c.edx = R32(c.ecx);  // 00319081 mov edx, [ecx]
    Push(c, 0x3F19999Au);  // 00319083 push 0x3F19999A
    CallAt(c, R32(c.edx + 0x60u), 0x0031908B);  // 00319088 call [edx+0x60]
loc_0031908B:
    c.ecx = R32(c.esi + 0x8u);  // 0031908B mov ecx, [esi+0x08]
    c.eax = R32(c.esi + 0xCu);  // 0031908E mov eax, [esi+0x0C]
    c.edx = R32(c.ecx);  // 00319091 mov edx, [ecx]
    c.ebx = R32(c.eax);  // 00319093 mov ebx, [eax]
    c.edi = c.ecx;  // 00319095 mov edi, ecx
    CallAt(c, R32(c.edx + 0x9Cu), 0x0031909D);  // 00319097 call [edx+0x9C]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0031909D fstp [esp+0x0C]
    c.eax = R32(c.edi);  // 003190A1 mov eax, [edi]
    c.ecx = c.edi;  // 003190A3 mov ecx, edi
    CallAt(c, R32(c.eax + 0xB0u), 0x003190AB);  // 003190A5 call [eax+0xB0]
    { uint32_t ea = (uint32_t)(0x83EE10u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 003190AB fmul [0x0083EE10]
    Push(c, c.ecx);  // 003190B1 push ecx
    c.ecx = R32(c.esi + 0xCu);  // 003190B2 mov ecx, [esi+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 003190B5 fsubr [esp+0x10]
    FstpF(c, c.esp);  // 003190B9 fstp [esp]
    CallAt(c, R32(c.ebx + 0x80u), 0x003190C2);  // 003190BC call [ebx+0x80]
    c.ecx = R32(c.esi + 0x8u);  // 003190C2 mov ecx, [esi+0x08]
    c.edx = R32(c.esi + 0x10u);  // 003190C5 mov edx, [esi+0x10]
    c.eax = R32(c.ecx);  // 003190C8 mov eax, [ecx]
    c.ebx = R32(c.edx);  // 003190CA mov ebx, [edx]
    c.edi = c.ecx;  // 003190CC mov edi, ecx
    CallAt(c, R32(c.eax + 0xB0u), 0x003190D4);  // 003190CE call [eax+0xB0]
    { uint32_t ea = (uint32_t)(0x83EE08u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 003190D4 fmul [0x0083EE08]
    c.edx = R32(c.edi);  // 003190DA mov edx, [edi]
    c.ecx = c.edi;  // 003190DC mov ecx, edi
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 003190DE fstp [esp+0x0C]
    CallAt(c, R32(c.edx + 0x9Cu), 0x003190E8);  // 003190E2 call [edx+0x9C]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 003190E8 fadd [esp+0x0C]
    Push(c, c.ecx);  // 003190EC push ecx
    c.ecx = R32(c.esi + 0x10u);  // 003190ED mov ecx, [esi+0x10]
    FstpF(c, c.esp);  // 003190F0 fstp [esp]
    CallAt(c, R32(c.ebx + 0x80u), 0x003190F9);  // 003190F3 call [ebx+0x80]
    c.edi = Pop(c);  // 003190F9 pop edi
    c.esi = Pop(c);  // 003190FA pop esi
    c.ebx = Pop(c);  // 003190FB pop ebx
    c.esp = c.esp + 0x8u;  // 003190FC add esp, 0x08
    return Ret(c, 0x8);  // 003190FF ret 0x08
}

// HudCompGrenadeCook_Setup: the grenade cook component's pictures (the names at 0x82dd.., through 0x321650) and its meter set up: sizes, positions and colours (their +0x78, +0x8c, +0x9c, +0xa0 methods) with the x87 layout constants
void HudCompGrenadeCook_Setup(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 00324330 sub esp, 0x08
    Push(c, c.ebx);  // 00324333 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 00324334 mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 00324338 push ebp
    Push(c, c.esi);  // 00324339 push esi
    Push(c, c.edi);  // 0032433A push edi
    c.edi = c.ecx;  // 0032433B mov edi, ecx
    Push(c, 0x82DE68u);  // 0032433D push 0x82DE68
    c.eax = c.ebx;  // 00324342 mov eax, ebx
    c.esi = c.edi + 0x8u;  // 00324344 lea esi, [edi+0x08]
    CallAt(c, 0x00321650, 0x0032434C);  // 00324347 call 0x00321650
    W32(c.esi, c.eax);  // 0032434C mov [esi], eax
    Push(c, 0x82DE58u);  // 0032434E push 0x82DE58
    c.eax = c.ebx;  // 00324353 mov eax, ebx
    CallAt(c, 0x00321650, 0x0032435A);  // 00324355 call 0x00321650
    W32(c.edi + 0xCu, c.eax);  // 0032435A mov [edi+0x0C], eax
    Push(c, 0x82DE48u);  // 0032435D push 0x82DE48
    c.eax = c.ebx;  // 00324362 mov eax, ebx
    CallAt(c, 0x00321650, 0x00324369);  // 00324364 call 0x00321650
    W32(c.edi + 0x10u, c.eax);  // 00324369 mov [edi+0x10], eax
    Push(c, 0x82DE38u);  // 0032436C push 0x82DE38
    c.eax = c.ebx;  // 00324371 mov eax, ebx
    CallAt(c, 0x00321650, 0x00324378);  // 00324373 call 0x00321650
    W32(c.edi + 0x14u, c.eax);  // 00324378 mov [edi+0x14], eax
    Push(c, 0x82DE28u);  // 0032437B push 0x82DE28
    c.eax = c.ebx;  // 00324380 mov eax, ebx
    CallAt(c, 0x00321650, 0x00324387);  // 00324382 call 0x00321650
    W32(c.edi + 0x18u, c.eax);  // 00324387 mov [edi+0x18], eax
    Push(c, 0x82DE18u);  // 0032438A push 0x82DE18
    c.eax = c.ebx;  // 0032438F mov eax, ebx
    CallAt(c, 0x00321650, 0x00324396);  // 00324391 call 0x00321650
    W32(c.edi + 0x1Cu, c.eax);  // 00324396 mov [edi+0x1C], eax
    Push(c, 0x82DE08u);  // 00324399 push 0x82DE08
    c.eax = c.ebx;  // 0032439E mov eax, ebx
    CallAt(c, 0x00321650, 0x003243A5);  // 003243A0 call 0x00321650
    W32(c.edi + 0x20u, c.eax);  // 003243A5 mov [edi+0x20], eax
    c.edx = R32(c.eax);  // 003243A8 mov edx, [eax]
    c.ecx = c.eax;  // 003243AA mov ecx, eax
    CallAt(c, R32(c.edx + 0x9Cu), 0x003243B2);  // 003243AC call [edx+0x9C]
    x87_push(c, double(F(0x83EC64u)));  // 003243B2 fld [0x0083EC64]
    c.ecx = R32(c.edi + 0x20u);  // 003243B8 mov ecx, [edi+0x20]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 003243BB fsub st0, st1
    c.eax = R32(c.ecx);  // 003243BD mov eax, [ecx]
    FstpF(c, c.esp + 0x14u);  // 003243BF fstp [esp+0x14]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 003243C3 fstp st0
    CallAt(c, R32(c.eax + 0xA0u), 0x003243CB);  // 003243C5 call [eax+0xA0]
    { uint32_t ea = (uint32_t)(0x83EED4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 003243CB fsubr [0x0083EED4]
    W32(c.esp + 0x1Cu, 0x6u);  // 003243D1 mov dword ptr [esp+0x1C], 0x06
    FstpF(c, c.esp + 0x10u);  // 003243D9 fstp [esp+0x10]
    c.ecx = c.ecx;  // 003243DD lea ecx, [ecx]
loc_003243E0:
    c.ecx = R32(c.esi);  // 003243E0 mov ecx, [esi]
    c.eax = R32(c.ecx);  // 003243E2 mov eax, [ecx]
    c.edx = c.ecx;  // 003243E4 mov edx, ecx
    c.ebp = R32(c.edx);  // 003243E6 mov ebp, [edx]
    c.ebx = c.ecx;  // 003243E8 mov ebx, ecx
    CallAt(c, R32(c.eax + 0xA0u), 0x003243F0);  // 003243EA call [eax+0xA0]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 003243F0 fadd [esp+0x10]
    c.edx = R32(c.ebx);  // 003243F4 mov edx, [ebx]
    Push(c, c.ecx);  // 003243F6 push ecx
    c.ecx = c.ebx;  // 003243F7 mov ecx, ebx
    FstpF(c, c.esp);  // 003243F9 fstp [esp]
    CallAt(c, R32(c.edx + 0x9Cu), 0x00324402);  // 003243FC call [edx+0x9C]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00324402 fadd [esp+0x18]
    Push(c, c.ecx);  // 00324406 push ecx
    c.ecx = R32(c.esi);  // 00324407 mov ecx, [esi]
    FstpF(c, c.esp);  // 00324409 fstp [esp]
    CallAt(c, R32(c.ebp + 0x8Cu), 0x00324412);  // 0032440C call [ebp+0x8C]
    c.ecx = R32(c.esi);  // 00324412 mov ecx, [esi]
    c.eax = R32(c.ecx);  // 00324414 mov eax, [ecx]
    Push(c, 0x42C80000u);  // 00324416 push 0x42C80000
    CallAt(c, R32(c.eax + 0x78u), 0x0032441E);  // 0032441B call [eax+0x78]
    c.eax = R32(c.esp + 0x1Cu);  // 0032441E mov eax, [esp+0x1C]
    c.esi = c.esi + 0x4u;  // 00324422 add esi, 0x04
    c.eax = c.eax - 1u;  // 00324425 dec eax
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.eax);  // 00324426 mov [esp+0x1C], eax
    if (ua != 0) goto loc_003243E0;  // 0032442A jnz 0x003243E0
    c.eax = R32(c.edi + 0x20u);  // 0032442C mov eax, [edi+0x20]
    c.ebx = R32(c.eax);  // 0032442F mov ebx, [eax]
    c.esi = c.eax;  // 00324431 mov esi, eax
    c.ecx = c.eax;  // 00324433 mov ecx, eax
    CallAt(c, R32(c.ebx + 0xA0u), 0x0032443B);  // 00324435 call [ebx+0xA0]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0032443B fadd [esp+0x10]
    c.edx = R32(c.esi);  // 0032443F mov edx, [esi]
    Push(c, c.ecx);  // 00324441 push ecx
    c.ecx = c.esi;  // 00324442 mov ecx, esi
    FstpF(c, c.esp);  // 00324444 fstp [esp]
    CallAt(c, R32(c.edx + 0x9Cu), 0x0032444D);  // 00324447 call [edx+0x9C]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0032444D fadd [esp+0x18]
    Push(c, c.ecx);  // 00324451 push ecx
    c.ecx = R32(c.edi + 0x20u);  // 00324452 mov ecx, [edi+0x20]
    FstpF(c, c.esp);  // 00324455 fstp [esp]
    CallAt(c, R32(c.ebx + 0x8Cu), 0x0032445E);  // 00324458 call [ebx+0x8C]
    c.edi = R32(c.edi + 0x20u);  // 0032445E mov edi, [edi+0x20]
    c.eax = R32(c.edi);  // 00324461 mov eax, [edi]
    Push(c, 0x42C80000u);  // 00324463 push 0x42C80000
    c.ecx = c.edi;  // 00324468 mov ecx, edi
    CallAt(c, R32(c.eax + 0x78u), 0x0032446D);  // 0032446A call [eax+0x78]
    c.edi = Pop(c);  // 0032446D pop edi
    c.esi = Pop(c);  // 0032446E pop esi
    c.ebp = Pop(c);  // 0032446F pop ebp
    c.ebx = Pop(c);  // 00324470 pop ebx
    c.esp = c.esp + 0x8u;  // 00324471 add esp, 0x08
    return Ret(c, 0x4);  // 00324474 ret 0x04
}

// HudCompTankIcon_Setup_mixed_small6: the tank icon component's five pictures (the names 0x82dd6c..0x82dd3c through 0x321650) set up: sizes, positions and colours through their +0x8c, +0x9c, +0xa0 and +0xb4 methods with the x87 layout constants
void HudCompTankIcon_Setup_mixed_small6(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x24u;  // 00324140 sub esp, 0x24
    Push(c, c.ebx);  // 00324143 push ebx
    Push(c, c.esi);  // 00324144 push esi
    Push(c, c.edi);  // 00324145 push edi
    c.edi = R32(c.esp + 0x34u);  // 00324146 mov edi, [esp+0x34]
    Push(c, 0x82DD6Cu);  // 0032414A push 0x82DD6C
    c.eax = c.edi;  // 0032414F mov eax, edi
    c.esi = c.ecx;  // 00324151 mov esi, ecx
    CallAt(c, 0x00321650, 0x00324158);  // 00324153 call 0x00321650
    W32(c.esi + 0x8u, c.eax);  // 00324158 mov [esi+0x08], eax
    Push(c, 0x82DD60u);  // 0032415B push 0x82DD60
    c.eax = c.edi;  // 00324160 mov eax, edi
    c.ebx = c.esi + 0xCu;  // 00324162 lea ebx, [esi+0x0C]
    CallAt(c, 0x00321650, 0x0032416A);  // 00324165 call 0x00321650
    W32(c.ebx, c.eax);  // 0032416A mov [ebx], eax
    Push(c, 0x82DD54u);  // 0032416C push 0x82DD54
    c.eax = c.edi;  // 00324171 mov eax, edi
    CallAt(c, 0x00321650, 0x00324178);  // 00324173 call 0x00321650
    W32(c.esi + 0x10u, c.eax);  // 00324178 mov [esi+0x10], eax
    Push(c, 0x82DD48u);  // 0032417B push 0x82DD48
    c.eax = c.edi;  // 00324180 mov eax, edi
    CallAt(c, 0x00321650, 0x00324187);  // 00324182 call 0x00321650
    W32(c.esi + 0x14u, c.eax);  // 00324187 mov [esi+0x14], eax
    Push(c, 0x82DD3Cu);  // 0032418A push 0x82DD3C
    c.eax = c.edi;  // 0032418F mov eax, edi
    CallAt(c, 0x00321650, 0x00324196);  // 00324191 call 0x00321650
    c.ecx = R32(c.esi + 0x8u);  // 00324196 mov ecx, [esi+0x08]
    W32(c.esi + 0x18u, c.eax);  // 00324199 mov [esi+0x18], eax
    c.eax = R32(c.ecx);  // 0032419C mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x9Cu), 0x003241A4);  // 0032419E call [eax+0x9C]
    FstpF(c, c.esp + 0xCu);  // 003241A4 fstp [esp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 003241A8 mov ecx, [esi+0x08]
    c.edx = R32(c.ecx);  // 003241AB mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xA0u), 0x003241B3);  // 003241AD call [edx+0xA0]
    FstpF(c, c.esp + 0x34u);  // 003241B3 fstp [esp+0x34]
    c.edi = 0u;  // 003241B7 xor edi, edi
    c.esp = c.esp;  // 003241B9 lea esp, [esp]
loc_003241C0:
    c.ecx = R32(c.ebx);  // 003241C0 mov ecx, [ebx]
    c.eax = R32(c.ecx);  // 003241C2 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x9Cu), 0x003241CA);  // 003241C4 call [eax+0x9C]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 003241CA fsubr [esp+0x0C]
    c.ecx = R32(c.ebx);  // 003241CE mov ecx, [ebx]
    c.edx = R32(c.ecx);  // 003241D0 mov edx, [ecx]
    FstpF(c, c.esp + c.edi + 0x10u);  // 003241D2 fstp [esp+edi*1+0x10]
    CallAt(c, R32(c.edx + 0xA0u), 0x003241DC);  // 003241D6 call [edx+0xA0]
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 003241DC fsubr [esp+0x34]
    c.edi = c.edi + 0x4u;  // 003241E0 add edi, 0x04
    c.ebx = c.ebx + 0x4u;  // 003241E3 add ebx, 0x04
    ua = c.edi; ub = 0x10u;
    FstpF(c, c.esp + c.edi + 0x1Cu);  // 003241E9 fstp [esp+edi*1+0x1C]
    if (int32_t(ua) < int32_t(ub)) goto loc_003241C0;  // 003241ED jl 0x003241C0
    c.ecx = R32(c.esi + 0x8u);  // 003241EF mov ecx, [esi+0x08]
    c.eax = R32(c.ecx);  // 003241F2 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0xB4u), 0x003241FA);  // 003241F4 call [eax+0xB4]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 003241FA fmul [0x0083EB24]
    c.edi = R32(c.esi + 0x8u);  // 00324200 mov edi, [esi+0x08]
    c.ebx = R32(c.edi);  // 00324203 mov ebx, [edi]
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 00324205 fsubr [esp+0x34]
    c.edx = c.ebx;  // 00324209 mov edx, ebx
    c.ecx = c.edi;  // 0032420B mov ecx, edi
    { uint32_t ea = (uint32_t)(0x83EED4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 0032420D fsubr [0x0083EED4]
    FstpF(c, c.esp + 0x34u);  // 00324213 fstp [esp+0x34]
    CallAt(c, R32(c.edx + 0xA0u), 0x0032421D);  // 00324217 call [edx+0xA0]
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0032421D fadd [esp+0x34]
    c.eax = R32(c.edi);  // 00324221 mov eax, [edi]
    Push(c, c.ecx);  // 00324223 push ecx
    c.ecx = c.edi;  // 00324224 mov ecx, edi
    FstpF(c, c.esp);  // 00324226 fstp [esp]
    CallAt(c, R32(c.eax + 0x9Cu), 0x0032422F);  // 00324229 call [eax+0x9C]
    x87_push(c, double(F(0x83EC64u)));  // 0032422F fld [0x0083EC64]
    Push(c, c.ecx);  // 00324235 push ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 00324236 fsub [esp+0x14]
    c.ecx = c.edi;  // 0032423A mov ecx, edi
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0032423C faddp st1, st0
    FstpF(c, c.esp);  // 0032423E fstp [esp]
    CallAt(c, R32(c.ebx + 0x8Cu), 0x00324247);  // 00324241 call [ebx+0x8C]
    c.edi = c.esi + 0x1Cu;  // 00324247 lea edi, [esi+0x1C]
    c.ebx = 0u;  // 0032424A xor ebx, ebx
    c.esp = c.esp;  // 0032424C lea esp, [esp]
loc_00324250:
    c.ecx = R32(c.esi + 0x8u);  // 00324250 mov ecx, [esi+0x08]
    c.edx = R32(c.ecx);  // 00324253 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x9Cu), 0x0032425B);  // 00324255 call [edx+0x9C]
    { uint32_t ea = (uint32_t)(c.esp + c.ebx + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0032425B fsub [esp+ebx*1+0x10]
    FstpF(c, c.edi);  // 0032425F fstp [edi]
    c.ecx = R32(c.esi + 0x8u);  // 00324261 mov ecx, [esi+0x08]
    c.eax = R32(c.ecx);  // 00324264 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0xA0u), 0x0032426C);  // 00324266 call [eax+0xA0]
    { uint32_t ea = (uint32_t)(c.esp + c.ebx + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0032426C fsub [esp+ebx*1+0x20]
    c.ecx = R32(c.edi - 0x10u);  // 00324270 mov ecx, [edi-0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 00324273 fst [esp+0x34]
    c.eax = R32(c.esp + 0x34u);  // 00324277 mov eax, [esp+0x34]
    FstpF(c, c.edi + 0x10u);  // 0032427B fstp [edi+0x10]
    c.edx = R32(c.ecx);  // 0032427E mov edx, [ecx]
    Push(c, c.eax);  // 00324280 push eax
    c.eax = R32(c.edi);  // 00324281 mov eax, [edi]
    Push(c, c.eax);  // 00324283 push eax
    CallAt(c, R32(c.edx + 0x8Cu), 0x0032428A);  // 00324284 call [edx+0x8C]
    c.ebx = c.ebx + 0x4u;  // 0032428A add ebx, 0x04
    c.edi = c.edi + 0x4u;  // 0032428D add edi, 0x04
    if (int32_t(c.ebx) < int32_t(0x10u)) goto loc_00324250;  // 00324293 jl 0x00324250
    c.edi = Pop(c);  // 00324295 pop edi
    W32(c.esi + 0x3Cu, 0x4u);  // 00324296 mov dword ptr [esi+0x3C], 0x04
    c.esi = Pop(c);  // 0032429D pop esi
    c.ebx = Pop(c);  // 0032429E pop ebx
    c.esp = c.esp + 0x24u;  // 0032429F add esp, 0x24
    return Ret(c, 0x4);  // 003242A2 ret 0x04
}

// HudCompWeaponName_Draw_mixed_small6: the weapon name hud element's draw (its +0x10 method first): unless the hud is off (0x972610 bit 0x100000), the current weapon's (0x947fa4 below 0x95f4d4, enabled in 0x972940) name fading by the time since it changed (0x83eb90, 0x83eb94), its text set and drawn through its +0x78, +0x84, +0x88 and +0xd0 methods; an error (0x2a93d0) for a bad weapon
void HudCompWeaponName_Draw_mixed_small6(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ecx);  // 00311430 push ecx
    Push(c, c.esi);  // 00311431 push esi
    c.esi = c.ecx;  // 00311432 mov esi, ecx
    c.eax = R32(c.esi);  // 00311434 mov eax, [esi]
    CallAt(c, R32(c.eax + 0x10u), 0x00311439);  // 00311436 call [eax+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_00311593;  // 0031143B jz 0x00311593
    c.ecx = R32(0x94C23Cu);  // 00311441 mov ecx, [0x0094C23C]
    c.edx = R32(0x97253Cu);  // 00311447 mov edx, [0x0097253C]
    c.xmm[1] = X86Xmm{};  // 0031144D xorps xmm1, xmm1
    c.ecx = c.ecx - c.edx;  // 00311450 sub ecx, edx
    c.ecx = c.ecx + 0x708u;  // 00311452 add ecx, 0x708
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00311458 cvtsi2ss xmm0, ecx
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_003115A3;  // 0031145F jnbe 0x003115A3
    if ((R32(0x972610u) & 0x100000u) != 0) goto loc_003115A3;  // 0031146F jnz 0x003115A3
    c.eax = R32(0x947FA4u);  // 00311475 mov eax, [0x00947FA4]
    ua = c.eax;
    Push(c, c.ebx);  // 0031147C push ebx
    Push(c, c.edi);  // 0031147D push edi
    c.edi = R32(0x972ACCu);  // 0031147E mov edi, [0x00972ACC]
    if (int32_t(ua) < 0) goto loc_003114B1;  // 00311484 jl 0x003114B1
    if (int32_t(c.eax) >= int32_t(R32(0x95F4D4u))) goto loc_003114B1;  // 0031148C jnl 0x003114B1
    c.ecx = c.eax;  // 0031148E mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 00311490 and ecx, 0x1F
    c.edx = 0x1u;  // 00311493 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 00311498 shl edx, cl
    c.ecx = c.eax;  // 0031149A mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0031149C sar ecx, 0x05
    if ((R32(c.ecx * 4 + 0x972940u) & c.edx) == 0) goto loc_003114B1;  // 003114A6 jz 0x003114B1
    c.edx = R32(0x95F4D8u);  // 003114A8 mov edx, [0x0095F4D8]
    c.edi = R32(c.edx + c.eax * 4);  // 003114AE mov edi, [edx+eax*4]
loc_003114B1:
    if (c.edi == 0) goto loc_00311598;  // 003114B3 jz 0x00311598
    if (R32(c.edi) == 0x0u) goto loc_00311598;  // 003114BC jz 0x00311598
    LoadSS(c, 1, R32(0x83EB90u));  // 003114C2 movss xmm1, dword ptr [0x0083EB90]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB94u);  // 003114CD mulss xmm0, [0x0083EB94]
    if (!(fa > fb)) {  // 003114D5 jnbe 0x003114DF
        LoadSS(c, 0, R32(0x83EB20u));  // 003114D7 movss xmm0, dword ptr [0x0083EB20]
    }
    c.ecx = R32(c.esi + 0x8u);  // 003114DF mov ecx, [esi+0x08]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003114E2 movss [esp+0x0C], xmm0
    c.ebx = R32(c.esp + 0xCu);  // 003114E8 mov ebx, [esp+0x0C]
    W8(c.esi + 0x14u, uint8_t(0x0u));  // 003114EC mov byte ptr [esi+0x14], 0x00
    c.eax = R32(c.ecx);  // 003114F0 mov eax, [ecx]
    Push(c, c.ebx);  // 003114F2 push ebx
    CallAt(c, R32(c.eax + 0x88u), 0x003114F9);  // 003114F3 call [eax+0x88]
    c.ecx = R32(c.esi + 0xCu);  // 003114F9 mov ecx, [esi+0x0C]
    c.edx = R32(c.ecx);  // 003114FC mov edx, [ecx]
    Push(c, c.ebx);  // 003114FE push ebx
    CallAt(c, R32(c.edx + 0x78u), 0x00311502);  // 003114FF call [edx+0x78]
    c.eax = R32(c.edi);  // 00311502 mov eax, [edi]
    if (R32(c.esi + 0x10u) == c.eax) goto loc_00311591;  // 00311507 jz 0x00311591
    c.ecx = R32(c.edi + 0x90u);  // 0031150D mov ecx, [edi+0x90]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xC4u));  // 00311513 imul eax, eax, 0xC4
    if (uint32_t(R8(c.ecx)) != 0x0u) {  // 0031151C jz 0x0031153B
        c.edx = R32(c.eax + 0x976038u);  // 0031151E mov edx, [eax+0x976038]
        c.eax = R32(c.eax + 0x976034u);  // 00311524 mov eax, [eax+0x976034]
        Push(c, c.edx);  // 0031152A push edx
        Push(c, c.eax);  // 0031152B push eax
        Push(c, 0x82DDD8u);  // 0031152C push 0x82DDD8
        CallAt(c, 0x002A93D0, 0x00311536);  // 00311531 call 0x002A93D0
        c.esp = c.esp + 0xCu;  // 00311536 add esp, 0x0C
        goto loc_0031154F;  // 00311539 jmp 0x0031154F
    }
    c.ecx = R32(c.eax + 0x976034u);  // 0031153B mov ecx, [eax+0x976034]
    Push(c, c.ecx);  // 00311541 push ecx
    Push(c, 0x82DDD4u);  // 00311542 push 0x82DDD4
    CallAt(c, 0x002A93D0, 0x0031154C);  // 00311547 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 0031154C add esp, 0x08
loc_0031154F:
    c.ecx = R32(c.esi + 0x8u);  // 0031154F mov ecx, [esi+0x08]
    c.edx = R32(c.ecx);  // 00311552 mov edx, [ecx]
    Push(c, c.eax);  // 00311554 push eax
    CallAt(c, R32(c.edx + 0x78u), 0x00311558);  // 00311555 call [edx+0x78]
    c.ecx = R32(c.esi + 0x8u);  // 00311558 mov ecx, [esi+0x08]
    c.eax = R32(c.ecx);  // 0031155B mov eax, [ecx]
    CallAt(c, R32(c.eax + 0xD0u), 0x00311563);  // 0031155D call [eax+0xD0]
    { uint32_t ea = (uint32_t)(0x83EBB8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00311563 fadd [0x0083EBB8]
    c.ecx = R32(c.esi + 0xCu);  // 00311569 mov ecx, [esi+0x0C]
    x87_push(c, double(F(0x83EC7Cu)));  // 0031156C fld [0x0083EC7C]
    c.edx = R32(c.ecx);  // 00311572 mov edx, [ecx]
    Push(c, 0x43C08000u);  // 00311574 push 0x43C08000
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 00311579 fsub st0, st1
    Push(c, 0x44084000u);  // 0031157B push 0x44084000
    Push(c, 0x43B68000u);  // 00311580 push 0x43B68000
    Push(c, c.ecx);  // 00311585 push ecx
    FstpF(c, c.esp);  // 00311586 fstp [esp]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00311589 fstp st0
    CallAt(c, R32(c.edx + 0x84u), 0x00311591);  // 0031158B call [edx+0x84]
loc_00311591:
    c.edi = Pop(c);  // 00311591 pop edi
    c.ebx = Pop(c);  // 00311592 pop ebx
loc_00311593:
    c.esi = Pop(c);  // 00311593 pop esi
    c.ecx = Pop(c);  // 00311594 pop ecx
    return Ret(c, 0x4);  // 00311595 ret 0x04
loc_00311598:
    c.edi = Pop(c);  // 00311598 pop edi
    c.ebx = Pop(c);  // 00311599 pop ebx
    W8(c.esi + 0x14u, uint8_t(0x1u));  // 0031159A mov byte ptr [esi+0x14], 0x01
    c.esi = Pop(c);  // 0031159E pop esi
    c.ecx = Pop(c);  // 0031159F pop ecx
    return Ret(c, 0x4);  // 003115A0 ret 0x04
loc_003115A3:
    W8(c.esi + 0x14u, uint8_t(0x1u));  // 003115A3 mov byte ptr [esi+0x14], 0x01
    c.esi = Pop(c);  // 003115A7 pop esi
    c.ecx = Pop(c);  // 003115A8 pop ecx
    return Ret(c, 0x4);  // 003115A9 ret 0x04
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(00311430) { HudCompWeaponName_Draw_mixed_small6(ctx); }
DECOMP_FUNC(00319030) { HudCompGrenadeCook_Update(ctx); }
DECOMP_FUNC(00324140) { HudCompTankIcon_Setup_mixed_small6(ctx); }
DECOMP_FUNC(00324330) { HudCompGrenadeCook_Setup(ctx); }

// ---- from a1_r26.cpp ----
// Agent 1, round 26: small front end functions (0x30BE60-0x338960): menu and dialog callbacks, save and profile
// storage checks, bonus image loaders, UI text, picture and HUD element methods, pause screen unpausing and the
// launch loading screen.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0) where
// it names them; the others are named from what the code does. The code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Methods take their object in ecx (thiscall)
// unless a comment says otherwise; menu objects hang off the screens at [0x95F8F8]+4 (+0x3C, +0x40) and
// [0x95F8FC]+4 (+0x1C), and the dialog manager is [0x95F900].
//
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// HudManager_EmptyHook (00311AD0): empty HudManager virtual
void HudManager_EmptyHook(X86Context& c) {
    return Ret(c);  // 00311AD0 ret
}

// HudComponent_SetEnabled (00317590): sets the enabled byte and resets the timer fields when enabled
void HudComponent_SetEnabled(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 00317590 mov al, byte ptr [esp+0x04]
    c.edx = 0u;  // 00317594 xor edx, edx
    ua = (c.eax & 0xFF); ub = (c.edx & 0xFF);
    W8(c.ecx + 0x4u, uint8_t((c.eax & 0xFF)));  // 00317598 mov byte ptr [ecx+0x04], al
    if (ua != ub) {  // 0031759B jz 0x003175A3
        W8(c.ecx + 0x14u, uint8_t((c.edx & 0xFF)));  // 0031759D mov byte ptr [ecx+0x14], dl
        W32(c.ecx + 0x10u, c.edx);  // 003175A0 mov [ecx+0x10], edx
    }
    return Ret(c, 0x4);  // 003175A3 ret 0x04
}

// HudManager_ScaleComponents (00318C90): applies a scale to the six HUD components
void HudManager_ScaleComponents(X86Context& c) {
    uint32_t ua = 0;
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00318C90 movss xmm0, dword ptr [esp+0x08]
    LoadSS(c, 2, R32(0x83EB58u));  // 00318C96 movss xmm2, dword ptr [0x0083EB58]
    LoadSS(c, 3, R32(0x83EB80u));  // 00318C9E movss xmm3, dword ptr [0x0083EB80]
    Push(c, c.ebx);  // 00318CA6 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x8u)));  // 00318CA7 mov bl, byte ptr [esp+0x08]
    Push(c, c.ebp);  // 00318CAB push ebp
    Push(c, c.esi);  // 00318CAC push esi
    Push(c, c.edi);  // 00318CAD push edi
    c.edi = c.ecx + 0x8u;  // 00318CAE lea edi, [ecx+0x08]
    c.ebp = 0x6u;  // 00318CB1 mov ebp, 0x06
loc_00318CB6:
    ua = (c.ebx & 0xFF);
    c.edx = R32(c.edi);  // 00318CB8 mov edx, [edi]
    c.xmm[1] = c.xmm[2];  // 00318CBA movaps xmm1, xmm2
    if (ua == 0) {  // 00318CBD jnz 0x00318CC2
        c.xmm[1] = c.xmm[3];  // 00318CBF movaps xmm1, xmm3
    }
    c.eax = R32(c.edx + 0x28u);  // 00318CC2 mov eax, [edx+0x28]
    c.esi = 0u;  // 00318CC5 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_00318D36;  // 00318CC9 jbe 0x00318D36
    goto loc_00318CD0;  // 00318CCB jmp 0x00318CD0
loc_00318CD0:
    c.eax = R32(c.edx + 0x20u);  // 00318CD0 mov eax, [edx+0x20]
    c.eax = R32(c.eax + c.esi * 4);  // 00318CD3 mov eax, [eax+esi*4]
    LoadSS(c, 4, R32(c.eax + 0x40u));  // 00318CD6 movss xmm4, dword ptr [eax+0x40]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00318CDB subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00318CDF mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00318CE3 addss xmm4, xmm0
    W32(c.eax + 0x40u, c.xmm[4].u[0]);  // 00318CE7 movss [eax+0x40], xmm4
    LoadSS(c, 4, R32(c.eax + 0x54u));  // 00318CEC movss xmm4, dword ptr [eax+0x54]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00318CF1 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00318CF5 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00318CF9 addss xmm4, xmm0
    W32(c.eax + 0x54u, c.xmm[4].u[0]);  // 00318CFD movss [eax+0x54], xmm4
    LoadSS(c, 4, R32(c.eax + 0x68u));  // 00318D02 movss xmm4, dword ptr [eax+0x68]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00318D07 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00318D0B mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00318D0F addss xmm4, xmm0
    W32(c.eax + 0x68u, c.xmm[4].u[0]);  // 00318D13 movss [eax+0x68], xmm4
    LoadSS(c, 4, R32(c.eax + 0x7Cu));  // 00318D18 movss xmm4, dword ptr [eax+0x7C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00318D1D subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00318D21 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00318D25 addss xmm4, xmm0
    W32(c.eax + 0x7Cu, c.xmm[4].u[0]);  // 00318D29 movss [eax+0x7C], xmm4
    c.eax = R32(c.edx + 0x28u);  // 00318D2E mov eax, [edx+0x28]
    c.esi = c.esi + 1u;  // 00318D31 inc esi
    if (c.esi < c.eax) goto loc_00318CD0;  // 00318D34 jb 0x00318CD0
loc_00318D36:
    LoadSS(c, 4, R32(c.edx + 0x14u));  // 00318D36 movss xmm4, dword ptr [edx+0x14]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00318D3B subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00318D3F mulss xmm4, xmm1
    c.edi = c.edi + 0x4u;  // 00318D43 add edi, 0x04
    c.ebp = c.ebp - 1u;  // 00318D46 dec ebp
    ua = c.ebp;
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00318D47 addss xmm4, xmm0
    W32(c.edx + 0x14u, c.xmm[4].u[0]);  // 00318D4B movss [edx+0x14], xmm4
    if (ua != 0) goto loc_00318CB6;  // 00318D50 jnz 0x00318CB6
    c.edx = R32(c.ecx + 0x20u);  // 00318D56 mov edx, [ecx+0x20]
    c.edi = Pop(c);  // 00318D59 pop edi
    c.esi = Pop(c);  // 00318D5A pop esi
    c.ebp = Pop(c);  // 00318D5B pop ebp
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 00318D5E pop ebx
    c.xmm[1] = c.xmm[2];  // 00318D5F movaps xmm1, xmm2
    if (ua == 0) {  // 00318D62 jnz 0x00318D67
        c.xmm[1] = c.xmm[3];  // 00318D64 movaps xmm1, xmm3
    }
    c.eax = R32(c.edx + 0x28u);  // 00318D67 mov eax, [edx+0x28]
    c.ecx = 0u;  // 00318D6A xor ecx, ecx
    if (int32_t(c.eax) == 0) goto loc_00318DD6;  // 00318D6E jbe 0x00318DD6
loc_00318D70:
    c.eax = R32(c.edx + 0x20u);  // 00318D70 mov eax, [edx+0x20]
    c.eax = R32(c.eax + c.ecx * 4);  // 00318D73 mov eax, [eax+ecx*4]
    LoadSS(c, 2, R32(c.eax + 0x40u));  // 00318D76 movss xmm2, dword ptr [eax+0x40]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00318D7B subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00318D7F mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00318D83 addss xmm2, xmm0
    W32(c.eax + 0x40u, c.xmm[2].u[0]);  // 00318D87 movss [eax+0x40], xmm2
    LoadSS(c, 2, R32(c.eax + 0x54u));  // 00318D8C movss xmm2, dword ptr [eax+0x54]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00318D91 subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00318D95 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00318D99 addss xmm2, xmm0
    W32(c.eax + 0x54u, c.xmm[2].u[0]);  // 00318D9D movss [eax+0x54], xmm2
    LoadSS(c, 2, R32(c.eax + 0x68u));  // 00318DA2 movss xmm2, dword ptr [eax+0x68]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00318DA7 subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00318DAB mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00318DAF addss xmm2, xmm0
    W32(c.eax + 0x68u, c.xmm[2].u[0]);  // 00318DB3 movss [eax+0x68], xmm2
    LoadSS(c, 2, R32(c.eax + 0x7Cu));  // 00318DB8 movss xmm2, dword ptr [eax+0x7C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00318DBD subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00318DC1 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00318DC5 addss xmm2, xmm0
    W32(c.eax + 0x7Cu, c.xmm[2].u[0]);  // 00318DC9 movss [eax+0x7C], xmm2
    c.eax = R32(c.edx + 0x28u);  // 00318DCE mov eax, [edx+0x28]
    c.ecx = c.ecx + 1u;  // 00318DD1 inc ecx
    if (c.ecx < c.eax) goto loc_00318D70;  // 00318DD4 jb 0x00318D70
loc_00318DD6:
    LoadSS(c, 2, R32(c.edx + 0x14u));  // 00318DD6 movss xmm2, dword ptr [edx+0x14]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00318DDB subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00318DDF mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00318DE3 addss xmm2, xmm0
    W32(c.edx + 0x14u, c.xmm[2].u[0]);  // 00318DE7 movss [edx+0x14], xmm2
    return Ret(c, 0x8);  // 00318DEC ret 0x08
}
}  // namespace
DECOMP_FUNC(00311AD0) { decomp::HudManager_EmptyHook(ctx); }
DECOMP_FUNC(00317590) { decomp::HudComponent_SetEnabled(ctx); }
DECOMP_FUNC(00318C90) { decomp::HudManager_ScaleComponents(ctx); }

// ---- a3 round 4 ----
// Agent 3, round 4: game functions of 0x1E0000 and above: HUD tank health and compass firing enemies.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r4.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// HudCompTankHealth_Update (00318840): the tank health HUD: the bar quads from the vehicle's health
void HudCompTankHealth_Update(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x28u;  // 00318840 sub esp, 0x28
    Push(c, c.esi);  // 00318843 push esi
    c.esi = c.ecx;  // 00318844 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4u)));  // 00318846 mov al, byte ptr [esi+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_00318A9D;  // 0031884B jz 0x00318A9D
    c.eax = R32(c.esi + 0xCu);  // 00318851 mov eax, [esi+0x0C]
    if (c.eax == 0) goto loc_00318A9D;  // 00318856 jz 0x00318A9D
    c.xmm[0] = X86Xmm{};  // 0031885C xorps xmm0, xmm0
    Push(c, c.ebx);  // 0031885F push ebx
    Push(c, c.ebp);  // 00318860 push ebp
    Push(c, c.edi);  // 00318861 push edi
    Push(c, 0x82DD9Cu);  // 00318862 push 0x82DD9C
    c.ecx = c.esp + 0x14u;  // 00318867 lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0031886B movss [esp+0x18], xmm0
    CallAt(c, 0x0011EB50, 0x00318876);  // 00318871 call 0x0011EB50
    c.eax = R32(0x95F8C8u);  // 00318876 mov eax, [0x0095F8C8]
    c.edx = R32(0x95F49Cu);  // 0031887B mov edx, [0x0095F49C]
    Push(c, 0x0u);  // 00318881 push 0x00
    Push(c, 0x0u);  // 00318883 push 0x00
    Push(c, 0x0u);  // 00318885 push 0x00
    Push(c, c.eax);  // 00318887 push eax
    c.ecx = c.esp + 0x20u;  // 00318888 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0031888C push ecx
    CallAt(c, R32(c.edx + 0x84u), 0x00318893);  // 0031888D call [edx+0x84]
    c.esp = c.esp + 0x14u;  // 00318893 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00318896 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0031889A mov edi, eax
    CallAt(c, 0x0011D640, 0x003188A1);  // 0031889C call 0x0011D640
    if (c.edi == 0) goto loc_003188FC;  // 003188A3 jz 0x003188FC
    LoadSS(c, 0, R32(c.esi + 0x18u));  // 003188A5 movss xmm0, dword ptr [esi+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB34u)));  // 003188B1 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x10u, c.edi);  // 003188B5 mov [esp+0x10], edi
    if (EvenParity(ua & ub)) goto loc_003188E4;  // 003188B9 jp 0x003188E4
    c.eax = c.esp + 0x10u;  // 003188BB lea eax, [esp+0x10]
    CallAt(c, 0x00013860, 0x003188C4);  // 003188BF call 0x00013860
    c.ecx = R32(c.eax + 0x350u);  // 003188C4 mov ecx, [eax+0x350]
    if (int32_t(c.ecx) <= 0) goto loc_003188E4;  // 003188CC jle 0x003188E4
    c.eax = c.esp + 0x10u;  // 003188CE lea eax, [esp+0x10]
    CallAt(c, 0x00013860, 0x003188D7);  // 003188D2 call 0x00013860
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x350u)));  // 003188D7 cvtsi2ss xmm0, [eax+0x350]
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 003188DF movss [esi+0x18], xmm0
loc_003188E4:
    c.eax = c.esp + 0x10u;  // 003188E4 lea eax, [esp+0x10]
    CallAt(c, 0x00013860, 0x003188ED);  // 003188E8 call 0x00013860
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x350u)));  // 003188ED cvtsi2ss xmm0, [eax+0x350]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esi + 0x18u);  // 003188F5 divss xmm0, [esi+0x18]
    goto loc_00318902;  // 003188FA jmp 0x00318902
loc_003188FC:
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 003188FC movss xmm0, dword ptr [esp+0x14]
loc_00318902:
    c.xmm[1] = X86Xmm{};  // 00318902 xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.esi = R32(c.esi + 0xCu);  // 00318908 mov esi, [esi+0x0C]
    LoadSS(c, 2, R32(0x83EB20u));  // 0031890B movss xmm2, dword ptr [0x0083EB20]
    if (fa > fb) {  // 00318913 jbe 0x0031891A
        c.xmm[0] = c.xmm[1];  // 00318915 movaps xmm0, xmm1
        goto loc_00318922;  // 00318918 jmp 0x00318922
    }
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_00318922;  // 0031891D jbe 0x00318922
    c.xmm[0] = c.xmm[2];  // 0031891F movaps xmm0, xmm2
loc_00318922:
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    c.eax = R32(c.esi + 0x20u);  // 00318925 mov eax, [esi+0x20]
    LoadSS(c, 1, R32(c.esi + 0x34u));  // 00318928 movss xmm1, dword ptr [esi+0x34]
    c.edi = R32(c.eax);  // 0031892D mov edi, [eax]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0031892F movss [esp+0x10], xmm0
    if (fa > fb) {  // 00318935 jbe 0x00318949
        LoadSS(c, 2, R32(0x83EBA8u));  // 00318937 movss xmm2, dword ptr [0x0083EBA8]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0031893F subss xmm2, xmm0
        W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 00318943 movss [esp+0x10], xmm2
    }
    LoadSS(c, 0, R32(c.edi + 0x24u));  // 00318949 movss xmm0, dword ptr [edi+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi);  // 0031894E subss xmm0, [edi]
    LoadSS(c, 3, R32(c.edi + 0x40u));  // 00318952 movss xmm3, dword ptr [edi+0x40]
    LoadSS(c, 2, R32(c.edi + 0x48u));  // 00318957 movss xmm2, dword ptr [edi+0x48]
    LoadSS(c, 4, R32(c.edi + 0x44u));  // 0031895C movss xmm4, dword ptr [edi+0x44]
    LoadSS(c, 5, R32(c.edi + 0x80u));  // 00318961 movss xmm5, dword ptr [edi+0x80]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00318969 mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x10u);  // 0031896D mulss xmm0, [esp+0x10]
    LoadSS(c, 1, R32(c.edi + 0x5Cu));  // 00318973 movss xmm1, dword ptr [edi+0x5C]
    fa = c.xmm[2].f[0]; fb = c.xmm[1].f[0];
    c.ebp = c.edi + 0x40u;  // 0031897B lea ebp, [edi+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0031897E addss xmm0, xmm3
    W32(c.esp + 0x28u, c.xmm[3].u[0]);  // 00318982 movss [esp+0x28], xmm3
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00318988 movss [esp+0x34], xmm0
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 0031898E movss [esp+0x18], xmm4
    W32(c.esp + 0x24u, c.xmm[5].u[0]);  // 00318994 movss [esp+0x24], xmm5
    if (!(fa >= fb)) goto loc_003189C9;  // 0031899A jb 0x003189C9
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0031899C subss xmm2, xmm1
    LoadSS(c, 1, R32(0x83EB4Cu));  // 003189A0 movss xmm1, dword ptr [0x0083EB4C]
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_003189DA;  // 003189AB jbe 0x003189DA
loc_003189AD:
    SetLow8(c.ebx, 0x1u);  // 003189AD mov bl, 0x01
    W32(c.esp + 0x2Cu, c.xmm[3].u[0]);  // 003189AF movss [esp+0x2C], xmm3
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 003189B5 movss [esp+0x30], xmm0
    W32(c.esp + 0x20u, c.xmm[4].u[0]);  // 003189BB movss [esp+0x20], xmm4
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 003189C1 movss [esp+0x1C], xmm5
    goto loc_003189F4;  // 003189C7 jmp 0x003189F4
loc_003189C9:
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 003189C9 subss xmm1, xmm2
    LoadSS(c, 2, R32(0x83EB4Cu));  // 003189CD movss xmm2, dword ptr [0x0083EB4C]
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) goto loc_003189AD;  // 003189D8 jnbe 0x003189AD
loc_003189DA:
    SetLow8(c.ebx, 0u);  // 003189DA xor bl, bl
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 003189DC movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[3].u[0]);  // 003189E2 movss [esp+0x30], xmm3
    W32(c.esp + 0x20u, c.xmm[5].u[0]);  // 003189E8 movss [esp+0x20], xmm5
    W32(c.esp + 0x1Cu, c.xmm[4].u[0]);  // 003189EE movss [esp+0x1C], xmm4
loc_003189F4:
    c.esi = 0u;  // 003189F4 xor esi, esi
loc_003189F6:
    c.ecx = R32(c.esp + c.esi * 4 + 0x18u);  // 003189F6 mov ecx, [esp+esi*4+0x18]
    c.edx = R32(c.esp + c.esi * 4 + 0x28u);  // 003189FA mov edx, [esp+esi*4+0x28]
    Push(c, c.ecx);  // 003189FE push ecx
    Push(c, c.edx);  // 003189FF push edx
    Push(c, c.esi);  // 00318A00 push esi
    Push(c, c.ebp);  // 00318A01 push ebp
    CallAt(c, 0x0005DF30, 0x00318A07);  // 00318A02 call 0x0005DF30
    c.esp = c.esp + 0x10u;  // 00318A07 add esp, 0x10
    c.esi = c.esi + 1u;  // 00318A0A inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_003189F6;  // 00318A0E jl 0x003189F6
    ua = (c.ebx & 0xFF);
    LoadSS(c, 1, R32(c.edi + 0x48u));  // 00318A12 movss xmm1, dword ptr [edi+0x48]
    LoadSS(c, 2, R32(c.edi + 0x4Cu));  // 00318A17 movss xmm2, dword ptr [edi+0x4C]
    LoadSS(c, 3, R32(c.edi + 0x88u));  // 00318A1C movss xmm3, dword ptr [edi+0x88]
    c.xmm[0] = c.xmm[1];  // 00318A24 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x10u);  // 00318A27 addss xmm0, [esp+0x10]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00318A2D movss [esp+0x18], xmm1
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00318A33 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 00318A39 movss [esp+0x28], xmm2
    W32(c.esp + 0x34u, c.xmm[3].u[0]);  // 00318A3F movss [esp+0x34], xmm3
    if (ua != 0) {  // 00318A45 jz 0x00318A61
        W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00318A47 movss [esp+0x1C], xmm1
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00318A4D movss [esp+0x20], xmm0
        W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 00318A53 movss [esp+0x30], xmm2
        W32(c.esp + 0x2Cu, c.xmm[3].u[0]);  // 00318A59 movss [esp+0x2C], xmm3
        goto loc_00318A79;  // 00318A5F jmp 0x00318A79
    }
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00318A61 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 00318A67 movss [esp+0x20], xmm1
    W32(c.esp + 0x30u, c.xmm[3].u[0]);  // 00318A6D movss [esp+0x30], xmm3
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 00318A73 movss [esp+0x2C], xmm2
loc_00318A79:
    c.esi = 0u;  // 00318A79 xor esi, esi
    goto loc_00318A80;  // 00318A7B jmp 0x00318A80
loc_00318A80:
    c.eax = R32(c.esp + c.esi * 4 + 0x28u);  // 00318A80 mov eax, [esp+esi*4+0x28]
    c.ecx = R32(c.esp + c.esi * 4 + 0x18u);  // 00318A84 mov ecx, [esp+esi*4+0x18]
    Push(c, c.eax);  // 00318A88 push eax
    Push(c, c.ecx);  // 00318A89 push ecx
    Push(c, c.esi);  // 00318A8A push esi
    Push(c, c.ebp);  // 00318A8B push ebp
    CallAt(c, 0x0005DF60, 0x00318A91);  // 00318A8C call 0x0005DF60
    c.esp = c.esp + 0x10u;  // 00318A91 add esp, 0x10
    c.esi = c.esi + 1u;  // 00318A94 inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_00318A80;  // 00318A98 jl 0x00318A80
    c.edi = Pop(c);  // 00318A9A pop edi
    c.ebp = Pop(c);  // 00318A9B pop ebp
    c.ebx = Pop(c);  // 00318A9C pop ebx
loc_00318A9D:
    c.esi = Pop(c);  // 00318A9D pop esi
    c.esp = c.esp + 0x28u;  // 00318A9E add esp, 0x28
    return Ret(c, 0x4);  // 00318AA1 ret 0x04
}

// HudCompCompass_UpdateFiringEnemies (00337B70): places the compass markers of the enemies firing near the player
void HudCompCompass_UpdateFiringEnemies(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(0x971AACu);  // 00337B70 mov eax, [0x00971AAC]
    c.esp = c.esp - 0x2Cu;  // 00337B75 sub esp, 0x2C
    Push(c, c.ebx);  // 00337B78 push ebx
    c.ebx = 0u;  // 00337B79 xor ebx, ebx
    if (c.eax == c.ebx) goto loc_00337DF6;  // 00337B7D jz 0x00337DF6
    c.eax = R32(0x95F534u);  // 00337B83 mov eax, [0x0095F534]
    c.eax = R32(c.eax + 0x4u);  // 00337B88 mov eax, [eax+0x04]
    if (c.eax == c.ebx) goto loc_00337DF6;  // 00337B8D jz 0x00337DF6
    c.eax = R32(c.eax + 0x244u);  // 00337B93 mov eax, [eax+0x244]
    if (c.eax == c.ebx) goto loc_00337DF6;  // 00337B9B jz 0x00337DF6
    c.ecx = R32(c.eax + 0x4u);  // 00337BA1 mov ecx, [eax+0x04]
    Push(c, c.ebp);  // 00337BA4 push ebp
    Push(c, c.esi);  // 00337BA5 push esi
    c.esi = R32(c.esp + 0x3Cu);  // 00337BA6 mov esi, [esp+0x3C]
    Push(c, c.edi);  // 00337BAA push edi
    W32(c.esp + 0x28u, c.ebx);  // 00337BAB mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, 0x2u);  // 00337BAF mov dword ptr [esp+0x2C], 0x02
    W32(c.esp + 0x30u, 0x1u);  // 00337BB7 mov dword ptr [esp+0x30], 0x01
    W32(c.esp + 0x34u, c.ebx);  // 00337BBF mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 00337BC3 mov [esp+0x38], ebx
    c.edx = R32(c.esp + c.ecx * 4 + 0x28u);  // 00337BC7 mov edx, [esp+ecx*4+0x28]
    c.eax = 0u;  // 00337BCB xor eax, eax
    c.ecx = 0x140u;  // 00337BCD mov ecx, 0x140
    c.edi = c.esi + 0x540u;  // 00337BD2 lea edi, [esi+0x540]
    x86_rep_stos(c, kernel::g_base, 4);  // 00337BD8 rep stosd
    c.ebp = R32(0x97D36Cu);  // 00337BDA mov ebp, [0x0097D36C]
    c.edi = 0x97D370u;  // 00337BE0 mov edi, 0x97D370
    c.ebp = c.ebp * 4 + 0x97D370u;  // 00337BE5 lea ebp, [ebp*4+0x97D370]
    ua = c.ebp; ub = c.edi;
    W32(c.esp + 0x14u, c.edx);  // 00337BEE mov [esp+0x14], edx
    if (ua == ub) goto loc_00337C7B;  // 00337BF2 jz 0x00337C7B
    c.esi = c.esi + 0x554u;  // 00337BF8 add esi, 0x554
    c.edi = c.edi;  // 00337BFE mov edi, edi
loc_00337C00:
    c.ecx = R32(c.edi);  // 00337C00 mov ecx, [edi]
    if (c.ecx == 0) goto loc_00337C74;  // 00337C04 jz 0x00337C74
    c.eax = R32(c.ecx + 0x244u);  // 00337C06 mov eax, [ecx+0x244]
    if (c.eax == 0) goto loc_00337C74;  // 00337C0E jz 0x00337C74
    c.edx = R32(c.esp + 0x14u);  // 00337C10 mov edx, [esp+0x14]
    if (c.edx != R32(c.eax + 0x4u)) goto loc_00337C74;  // 00337C17 jnz 0x00337C74
    c.eax = R32(c.ecx + 0x240u);  // 00337C19 mov eax, [ecx+0x240]
    if (c.eax == 0) goto loc_00337C74;  // 00337C21 jz 0x00337C74
    c.eax = R32(c.eax + 0xE8u);  // 00337C23 mov eax, [eax+0xE8]
    c.edx = R32(0x98540Cu);  // 00337C29 mov edx, [0x0098540C]
    c.eax = c.eax + 0x7D0u;  // 00337C2F add eax, 0x7D0
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_00337C74;  // 00337C36 jl 0x00337C74
    c.ebx = c.ebx + 1u;  // 00337C38 inc ebx
    c.esi = c.esi + 0x28u;  // 00337C39 add esi, 0x28
    if (int32_t(c.ebx) >= int32_t(0x20u)) goto loc_00337C7B;  // 00337C3F jnl 0x00337C7B
    c.edx = R32(0x97253Cu);  // 00337C41 mov edx, [0x0097253C]
    W32(c.esi - 0x4u, c.edx);  // 00337C47 mov [esi-0x04], edx
    c.eax = R32(c.ecx + 0x74u);  // 00337C4A mov eax, [ecx+0x74]
    W32(c.esi, c.eax);  // 00337C4D mov [esi], eax
    c.ecx = R32(c.ecx + 0x244u);  // 00337C4F mov ecx, [ecx+0x244]
    c.eax = c.esp + 0x28u;  // 00337C55 lea eax, [esp+0x28]
    CallAt(c, 0x001FE040, 0x00337C5E);  // 00337C59 call 0x001FE040
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00337C5E movss xmm0, dword ptr [esp+0x28]
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 00337C64 movss [esi+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00337C69 movss xmm0, dword ptr [esp+0x2C]
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 00337C6F movss [esi+0x08], xmm0
loc_00337C74:
    c.edi = c.edi + 0x4u;  // 00337C74 add edi, 0x04
    if (c.edi != c.ebp) goto loc_00337C00;  // 00337C79 jnz 0x00337C00
loc_00337C7B:
    c.eax = R32(0x948DB4u);  // 00337C7B mov eax, [0x00948DB4]
    if (c.eax != 0) {  // 00337C82 jz 0x00337C8F
        c.ecx = R32(c.esp + 0x40u);  // 00337C84 mov ecx, [esp+0x40]
        LoadSS(c, 0, R32(c.ecx + 0x38u));  // 00337C88 movss xmm0, dword ptr [ecx+0x38]
        goto loc_00337C97;  // 00337C8D jmp 0x00337C97
    }
    LoadSS(c, 0, R32(0x972BF4u));  // 00337C8F movss xmm0, dword ptr [0x00972BF4]
loc_00337C97:
    c.edi = R32(c.esp + 0x40u);  // 00337C97 mov edi, [esp+0x40]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00337C9B movss [esp+0x10], xmm0
    c.edi = c.edi + 0x558u;  // 00337CA1 add edi, 0x558
    c.ebp = 0x20u;  // 00337CA7 mov ebp, 0x20
    c.esp = c.esp;  // 00337CAC lea esp, [esp]
loc_00337CB0:
    c.eax = R32(c.edi - 0x8u);  // 00337CB0 mov eax, [edi-0x08]
    if (c.eax == 0) goto loc_00337DE9;  // 00337CB5 jz 0x00337DE9
    c.edx = R32(c.edi);  // 00337CBB mov edx, [edi]
    W32(c.esp + 0x18u, c.edx);  // 00337CBD mov [esp+0x18], edx
    x87_push(c, double(F(c.esp + 0x18u)));  // 00337CC1 fld [esp+0x18]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00337CC5 fabs
    FstpF(c, c.esp + 0x1Cu);  // 00337CC7 fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 00337CCB fld [esp+0x1C]
    x87_push(c, double(F(0x83EB20u)));  // 00337CCF fld [0x0083EB20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00337CD5 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00337CD7 fstp st0
    if (!(da >= db)) goto loc_00337D3A;  // 00337CD9 jb 0x00337D3A
    c.eax = R32(c.edi + 0x4u);  // 00337CDB mov eax, [edi+0x04]
    W32(c.esp + 0x20u, c.eax);  // 00337CDE mov [esp+0x20], eax
    x87_push(c, double(F(c.esp + 0x20u)));  // 00337CE2 fld [esp+0x20]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00337CE6 fabs
    FstpF(c, c.esp + 0x1Cu);  // 00337CE8 fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 00337CEC fld [esp+0x1C]
    x87_push(c, double(F(0x83EB20u)));  // 00337CF0 fld [0x0083EB20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00337CF6 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00337CF8 fstp st0
    if (!(da >= db)) goto loc_00337D3A;  // 00337CFA jb 0x00337D3A
    c.ecx = c.edi;  // 00337CFC mov ecx, edi
    CallAt(c, 0x002A1830, 0x00337D03);  // 00337CFE call 0x002A1830
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);  // 00337D03 subss xmm0, [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD8u);  // 00337D09 mulss xmm0, [0x0083EBD8]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00337D11 cvttss2si ecx, xmm0
    c.ecx = c.ecx & 0xFFFFu;  // 00337D15 and ecx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00337D1B cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD4u);  // 00337D1F mulss xmm0, [0x0083EBD4]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00337D27 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x947CD0u));  // 00337D2D movss xmm0, dword ptr [0x00947CD0]
    goto loc_00337DD1;  // 00337D35 jmp 0x00337DD1
loc_00337D3A:
    LoadSS(c, 0, R32(c.edi));  // 00337D3A movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x972BB0u);  // 00337D3E subss xmm0, [0x00972BB0]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00337D46 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 00337D4C movss xmm0, dword ptr [edi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x972BB4u);  // 00337D51 subss xmm0, [0x00972BB4]
    c.ecx = c.esp + 0x28u;  // 00337D59 lea ecx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00337D5D movss [esp+0x2C], xmm0
    CallAt(c, 0x002A1830, 0x00337D68);  // 00337D63 call 0x002A1830
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);  // 00337D68 subss xmm0, [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD8u);  // 00337D6E mulss xmm0, [0x0083EBD8]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00337D76 cvttss2si edx, xmm0
    c.edx = c.edx & 0xFFFFu;  // 00337D7A and edx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00337D80 cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD4u);  // 00337D84 mulss xmm0, [0x0083EBD4]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00337D8C movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00337D92 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[1] = c.xmm[0];  // 00337D98 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00337D9B mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00337D9F movss xmm0, dword ptr [esp+0x28]
    c.xmm[2] = c.xmm[0];  // 00337DA5 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 00337DA8 mulss xmm2, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 00337DAC addss xmm1, xmm2
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00337DB0 movss [esp+0x24], xmm1
    x87_push(c, double(F(c.esp + 0x24u)));  // 00337DB6 fld [esp+0x24]
    CallAt(c, 0x0033ACF4, 0x00337DBF);  // 00337DBA call 0x0033ACF4
    FstpF(c, c.esp + 0x1Cu);  // 00337DBF fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 00337DC3 fld [esp+0x1C]
    FstpF(c, c.esp + 0x1Cu);  // 00337DC7 fstp [esp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00337DCB movss xmm0, dword ptr [esp+0x1C]
loc_00337DD1:
    c.eax = R32(c.esp + 0x14u);  // 00337DD1 mov eax, [esp+0x14]
    c.ebx = R32(c.esp + 0x40u);  // 00337DD5 mov ebx, [esp+0x40]
    Push(c, 0x0u);  // 00337DD9 push 0x00
    Push(c, 0xBF800000u);  // 00337DDB push 0xBF800000
    Push(c, c.eax);  // 00337DE0 push eax
    c.esi = c.edi - 0x18u;  // 00337DE1 lea esi, [edi-0x18]
    CallAt(c, 0x00337810, 0x00337DE9);  // 00337DE4 call 0x00337810
loc_00337DE9:
    c.edi = c.edi + 0x28u;  // 00337DE9 add edi, 0x28
    c.ebp = c.ebp - 1u;  // 00337DEC dec ebp
    if (c.ebp != 0) goto loc_00337CB0;  // 00337DED jnz 0x00337CB0
    c.edi = Pop(c);  // 00337DF3 pop edi
    c.esi = Pop(c);  // 00337DF4 pop esi
    c.ebp = Pop(c);  // 00337DF5 pop ebp
loc_00337DF6:
    c.ebx = Pop(c);  // 00337DF6 pop ebx
    c.esp = c.esp + 0x2Cu;  // 00337DF7 add esp, 0x2C
    return Ret(c, 0x4);  // 00337DFA ret 0x04
}
}  // namespace decomp

DECOMP_FUNC(00318840) { decomp::HudCompTankHealth_Update(ctx); }
DECOMP_FUNC(00337B70) { decomp::HudCompCompass_UpdateFiringEnemies(ctx); }

// ---- a3 round 5 ----
// Agent 3, round 5: game functions of 0x1E0000 and above: the bomber map and compass tank and actor markers.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r5.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// HudCompBomberMap_Update (003374E0): updates the bomber map HUD component
void HudCompBomberMap_Update(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x14u;  // 003374E0 sub esp, 0x14
    Push(c, c.esi);  // 003374E3 push esi
    c.esi = c.ecx;  // 003374E4 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4u)));  // 003374E6 mov al, byte ptr [esi+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_003377FA;  // 003374EB jz 0x003377FA
    c.eax = R32(c.esi + 0x30u);  // 003374F1 mov eax, [esi+0x30]
    if (c.eax == 0) goto loc_003377FA;  // 003374F6 jz 0x003377FA
    c.eax = R32(0x95F534u);  // 003374FC mov eax, [0x0095F534]
    c.ecx = R32(c.eax + 0x4u);  // 00337501 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x23Cu);  // 00337504 mov edx, [ecx+0x23C]
    LoadSS(c, 0, R32(c.edx + 0xA0u));  // 0033750A movss xmm0, dword ptr [edx+0xA0]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD8u);  // 00337512 mulss xmm0, [0x0083EBD8]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0033751A cvttss2si eax, xmm0
    c.eax = c.eax & 0xFFFFu;  // 0033751E and eax, 0xFFFF
    Push(c, c.ebx);  // 00337523 push ebx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00337524 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD4u);  // 00337528 mulss xmm0, [0x0083EBD4]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83ED00u);  // 00337530 mulss xmm0, [0x0083ED00]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EB60u);  // 00337538 divss xmm0, [0x0083EB60]
    Push(c, c.edi);  // 00337540 push edi
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00337541 movss [esp+0x18], xmm0
    c.ebx = R32(c.esp + 0x18u);  // 00337547 mov ebx, [esp+0x18]
    c.edi = c.esi + 0x8u;  // 0033754B lea edi, [esi+0x08]
    W32(c.esp + 0x14u, 0xAu);  // 0033754E mov dword ptr [esp+0x14], 0x0A
    Push(c, c.ebp);  // 00337556 push ebp
loc_00337557:
    c.eax = R32(0x948F64u);  // 00337557 mov eax, [0x00948F64]
    ua = c.eax;
    c.ecx = R32(c.edi);  // 0033755E mov ecx, [edi]
    c.edx = R32(c.ecx);  // 00337560 mov edx, [ecx]
    if (ua != 0) {  // 00337562 jz 0x003375B0
        CallAt(c, R32(c.edx + 0x90u), 0x0033756A);  // 00337564 call [edx+0x90]
        c.edx = R32(c.esi + 0x5Cu);  // 0033756A mov edx, [esi+0x5C]
        c.ecx = R32(c.edi);  // 0033756D mov ecx, [edi]
        c.eax = R32(c.ecx);  // 0033756F mov eax, [ecx]
        Push(c, c.edx);  // 00337571 push edx
        c.edx = R32(c.esi + 0x58u);  // 00337572 mov edx, [esi+0x58]
        Push(c, c.edx);  // 00337575 push edx
        CallAt(c, R32(c.eax + 0x8Cu), 0x0033757C);  // 00337576 call [eax+0x8C]
        c.ecx = R32(c.edi);  // 0033757C mov ecx, [edi]
        c.eax = R32(c.ecx);  // 0033757E mov eax, [ecx]
        Push(c, 0x1u);  // 00337580 push 0x01
        Push(c, c.ebx);  // 00337582 push ebx
        CallAt(c, R32(c.eax + 0x4Cu), 0x00337586);  // 00337583 call [eax+0x4C]
        c.ecx = R32(c.edi);  // 00337586 mov ecx, [edi]
        c.eax = R32(c.ecx);  // 00337588 mov eax, [ecx]
        Push(c, 0x1u);  // 0033758A push 0x01
        Push(c, 0x3F800000u);  // 0033758C push 0x3F800000
        c.edx = c.ecx;  // 00337591 mov edx, ecx
        c.ebp = R32(c.edx);  // 00337593 mov ebp, [edx]
        Push(c, 0x3F400000u);  // 00337595 push 0x3F400000
        CallAt(c, R32(c.eax + 0xA0u), 0x003375A0);  // 0033759A call [eax+0xA0]
        Push(c, c.ecx);  // 003375A0 push ecx
        c.ecx = R32(c.edi);  // 003375A1 mov ecx, [edi]
        FstpF(c, c.esp);  // 003375A3 fstp [esp]
        Push(c, 0x42480000u);  // 003375A6 push 0x42480000
        CallAt(c, R32(c.ebp + 0x50u), 0x003375AE);  // 003375AB call [ebp+0x50]
        goto loc_003375B6;  // 003375AE jmp 0x003375B6
    }
    Push(c, 0x1u);  // 003375B0 push 0x01
    Push(c, c.ebx);  // 003375B2 push ebx
    CallAt(c, R32(c.edx + 0x4Cu), 0x003375B6);  // 003375B3 call [edx+0x4C]
loc_003375B6:
    c.eax = R32(c.esp + 0x18u);  // 003375B6 mov eax, [esp+0x18]
    c.edi = c.edi + 0x4u;  // 003375BA add edi, 0x04
    c.eax = c.eax - 1u;  // 003375BD dec eax
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 003375BE mov [esp+0x18], eax
    if (ua != 0) goto loc_00337557;  // 003375C2 jnz 0x00337557
    c.eax = R32(0x948F64u);  // 003375C4 mov eax, [0x00948F64]
    c.ecx = R32(c.esi + 0x30u);  // 003375C9 mov ecx, [esi+0x30]
    ua = c.eax;
    c.eax = R32(c.ecx);  // 003375CE mov eax, [ecx]
    c.ebp = Pop(c);  // 003375D0 pop ebp
    if (ua != 0) {  // 003375D1 jz 0x0033761F
        CallAt(c, R32(c.eax + 0x90u), 0x003375D9);  // 003375D3 call [eax+0x90]
        c.eax = R32(c.esi + 0x5Cu);  // 003375D9 mov eax, [esi+0x5C]
        c.ecx = R32(c.esi + 0x30u);  // 003375DC mov ecx, [esi+0x30]
        c.edx = R32(c.ecx);  // 003375DF mov edx, [ecx]
        Push(c, c.eax);  // 003375E1 push eax
        c.eax = R32(c.esi + 0x58u);  // 003375E2 mov eax, [esi+0x58]
        Push(c, c.eax);  // 003375E5 push eax
        CallAt(c, R32(c.edx + 0x8Cu), 0x003375EC);  // 003375E6 call [edx+0x8C]
        c.ecx = R32(c.esi + 0x30u);  // 003375EC mov ecx, [esi+0x30]
        c.edx = R32(c.ecx);  // 003375EF mov edx, [ecx]
        Push(c, 0x1u);  // 003375F1 push 0x01
        Push(c, c.ebx);  // 003375F3 push ebx
        CallAt(c, R32(c.edx + 0x4Cu), 0x003375F7);  // 003375F4 call [edx+0x4C]
        c.ecx = R32(c.esi + 0x30u);  // 003375F7 mov ecx, [esi+0x30]
        c.edi = R32(c.ecx);  // 003375FA mov edi, [ecx]
        Push(c, 0x1u);  // 003375FC push 0x01
        Push(c, 0x3F800000u);  // 003375FE push 0x3F800000
        Push(c, 0x3F400000u);  // 00337603 push 0x3F400000
        CallAt(c, R32(c.edi + 0xA0u), 0x0033760E);  // 00337608 call [edi+0xA0]
        Push(c, c.ecx);  // 0033760E push ecx
        c.ecx = R32(c.esi + 0x30u);  // 0033760F mov ecx, [esi+0x30]
        FstpF(c, c.esp);  // 00337612 fstp [esp]
        Push(c, 0x42480000u);  // 00337615 push 0x42480000
        CallAt(c, R32(c.edi + 0x50u), 0x0033761D);  // 0033761A call [edi+0x50]
        goto loc_00337625;  // 0033761D jmp 0x00337625
    }
    Push(c, 0x1u);  // 0033761F push 0x01
    Push(c, c.ebx);  // 00337621 push ebx
    CallAt(c, R32(c.eax + 0x4Cu), 0x00337625);  // 00337622 call [eax+0x4C]
loc_00337625:
    c.edi = 0u;  // 00337625 xor edi, edi
loc_00337627:
    ua = c.edi; ub = 0x2u;
    c.eax = c.esp + 0x14u;  // 0033762A lea eax, [esp+0x14]
    if (ua == ub) {  // 0033762E jnz 0x00337690
        LoadSS(c, 0, R32(c.esp + 0x18u));  // 00337630 movss xmm0, dword ptr [esp+0x18]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83ED00u);  // 00337636 addss xmm0, [0x0083ED00]
        Push(c, c.ecx);  // 0033763E push ecx
        c.ecx = c.esp + 0x14u;  // 0033763F lea ecx, [esp+0x14]
        W32(c.esp, c.xmm[0].u[0]);  // 00337643 movss [esp], xmm0
        CallAt(c, 0x000110F0, 0x0033764D);  // 00337648 call 0x000110F0
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 0033764D movss xmm0, dword ptr [esp+0x14]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x50u);  // 00337653 mulss xmm0, [esi+0x50]
        c.eax = R32(0x948F64u);  // 00337658 mov eax, [0x00948F64]
        LoadSS(c, 1, R32(c.esi + 0x5Cu));  // 0033765D movss xmm1, dword ptr [esi+0x5C]
        c.esp = c.esp + 0x4u;  // 00337662 add esp, 0x04
        ua = c.eax;
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00337667 subss xmm1, xmm0
        LoadSS(c, 0, R32(0x83EB58u));  // 0033766B movss xmm0, dword ptr [0x0083EB58]
        W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00337673 movss [esp+0x1C], xmm1
        if (ua == 0) {  // 00337679 jnz 0x00337683
            LoadSS(c, 0, R32(0x83EB20u));  // 0033767B movss xmm0, dword ptr [0x0083EB20]
        }
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x14u);  // 00337683 mulss xmm0, [esp+0x14]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x50u);  // 00337689 mulss xmm0, [esi+0x50]
        goto loc_003376DD;  // 0033768E jmp 0x003376DD
    }
    Push(c, c.ebx);  // 00337690 push ebx
    c.ecx = c.esp + 0x14u;  // 00337691 lea ecx, [esp+0x14]
    CallAt(c, 0x000110F0, 0x0033769A);  // 00337695 call 0x000110F0
    LoadSS(c, 0, R32(c.esi + c.edi * 4 + 0x48u));  // 0033769A movss xmm0, dword ptr [esi+edi*4+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x14u);  // 003376A0 mulss xmm0, [esp+0x14]
    c.eax = R32(0x948F64u);  // 003376A6 mov eax, [0x00948F64]
    LoadSS(c, 1, R32(c.esi + 0x5Cu));  // 003376AB movss xmm1, dword ptr [esi+0x5C]
    c.esp = c.esp + 0x4u;  // 003376B0 add esp, 0x04
    ua = c.eax;
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 003376B5 subss xmm1, xmm0
    LoadSS(c, 0, R32(0x83EB58u));  // 003376B9 movss xmm0, dword ptr [0x0083EB58]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 003376C1 movss [esp+0x1C], xmm1
    if (ua == 0) {  // 003376C7 jnz 0x003376D1
        LoadSS(c, 0, R32(0x83EB20u));  // 003376C9 movss xmm0, dword ptr [0x0083EB20]
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + c.edi * 4 + 0x48u);  // 003376D1 mulss xmm0, [esi+edi*4+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x14u);  // 003376D7 mulss xmm0, [esp+0x14]
loc_003376DD:
    ua = c.eax;
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x58u);  // 003376DF addss xmm0, [esi+0x58]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003376E4 movss [esp+0x0C], xmm0
    if (ua != 0) {  // 003376EA jz 0x003376FA
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EC9Cu);  // 003376EC subss xmm0, [0x0083EC9C]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003376F4 movss [esp+0x0C], xmm0
    }
    c.eax = R32(c.esp + 0x1Cu);  // 003376FA mov eax, [esp+0x1C]
    c.ecx = R32(c.esi + c.edi * 4 + 0x34u);  // 003376FE mov ecx, [esi+edi*4+0x34]
    c.edx = R32(c.ecx);  // 00337702 mov edx, [ecx]
    Push(c, c.eax);  // 00337704 push eax
    c.eax = R32(c.esp + 0x10u);  // 00337705 mov eax, [esp+0x10]
    Push(c, c.eax);  // 00337709 push eax
    CallAt(c, R32(c.edx + 0x8Cu), 0x00337710);  // 0033770A call [edx+0x8C]
    ua = c.edi; ub = R32(c.esi + 0x44u);
    c.ecx = R32(c.esi + c.edi * 4 + 0x34u);  // 00337713 mov ecx, [esi+edi*4+0x34]
    if (ua == ub) {  // 00337717 jnz 0x00337725
        c.edx = R32(c.ecx);  // 00337719 mov edx, [ecx]
        Push(c, 0x3F800000u);  // 0033771B push 0x3F800000
        CallAt(c, R32(c.edx + 0x7Cu), 0x00337723);  // 00337720 call [edx+0x7C]
        goto loc_0033772C;  // 00337723 jmp 0x0033772C
    }
    c.eax = R32(c.ecx);  // 00337725 mov eax, [ecx]
    Push(c, 0x0u);  // 00337727 push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x0033772C);  // 00337729 call [eax+0x7C]
loc_0033772C:
    c.edi = c.edi + 1u;  // 0033772C inc edi
    if (int32_t(c.edi) < int32_t(0x3u)) goto loc_00337627;  // 00337730 jl 0x00337627
    c.eax = R32(c.esi + 0x44u);  // 00337736 mov eax, [esi+0x44]
    if (int32_t(c.eax) >= 0) {  // 0033773B jl 0x003377F8
        c.ecx = R32(c.esi + c.eax * 4 + 0x34u);  // 00337741 mov ecx, [esi+eax*4+0x34]
        c.edx = c.eax;  // 00337745 mov edx, eax
        c.edi = R32(c.esi + c.edx * 4 + 0x34u);  // 00337747 mov edi, [esi+edx*4+0x34]
        c.eax = R32(c.esi + 0x40u);  // 0033774B mov eax, [esi+0x40]
        c.edx = R32(c.ecx);  // 0033774E mov edx, [ecx]
        c.ebx = R32(c.eax);  // 00337750 mov ebx, [eax]
        CallAt(c, R32(c.edx + 0xA0u), 0x00337758);  // 00337752 call [edx+0xA0]
        c.eax = R32(c.edi);  // 00337758 mov eax, [edi]
        Push(c, c.ecx);  // 0033775A push ecx
        c.ecx = c.edi;  // 0033775B mov ecx, edi
        FstpF(c, c.esp);  // 0033775D fstp [esp]
        CallAt(c, R32(c.eax + 0x9Cu), 0x00337766);  // 00337760 call [eax+0x9C]
        Push(c, c.ecx);  // 00337766 push ecx
        c.ecx = R32(c.esi + 0x40u);  // 00337767 mov ecx, [esi+0x40]
        FstpF(c, c.esp);  // 0033776A fstp [esp]
        CallAt(c, R32(c.ebx + 0x8Cu), 0x00337773);  // 0033776D call [ebx+0x8C]
        LoadSS(c, 1, R32(c.esi + 0x54u));  // 00337773 movss xmm1, dword ptr [esi+0x54]
        LoadSS(c, 0, R32(0x83EB20u));  // 00337778 movss xmm0, dword ptr [0x0083EB20]
        if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00337783 jbe 0x0033778A
            W32(c.esi + 0x54u, c.xmm[0].u[0]);  // 00337785 movss [esi+0x54], xmm0
        }
        LoadSS(c, 1, R32(c.esi + 0x54u));  // 0033778A movss xmm1, dword ptr [esi+0x54]
        c.xmm[0] = X86Xmm{};  // 0033778F xorps xmm0, xmm0
        if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00337795 jbe 0x003377A2
            c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x24u);  // 00337797 subss xmm1, [esp+0x24]
            W32(c.esi + 0x54u, c.xmm[1].u[0]);  // 0033779D movss [esi+0x54], xmm1
        }
        if (c.xmm[0].f[0] > F(c.esi + 0x54u)) {  // 003377A6 jbe 0x003377AD
            W32(c.esi + 0x54u, c.xmm[0].u[0]);  // 003377A8 movss [esi+0x54], xmm0
        }
        LoadSS(c, 1, R32(c.esi + 0x54u));  // 003377AD movss xmm1, dword ptr [esi+0x54]
        if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 003377B5 jbe 0x003377EC
            x87_push(c, double(F(c.esi + 0x54u)));  // 003377B7 fld [esi+0x54]
            c.ecx = R32(c.esi + 0x40u);  // 003377BA mov ecx, [esi+0x40]
            { uint32_t ea = (uint32_t)(0x83EB10u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 003377BD fsubr [0x0083EB10]
            c.edx = R32(c.ecx);  // 003377C3 mov edx, [ecx]
            Push(c, c.ecx);  // 003377C5 push ecx
            FstpF(c, c.esp + 0x28u);  // 003377C6 fstp [esp+0x28]
            x87_push(c, double(F(c.esp + 0x28u)));  // 003377CA fld [esp+0x28]
            FstpF(c, c.esp);  // 003377CE fstp [esp]
            CallAt(c, R32(c.edx + 0x64u), 0x003377D4);  // 003377D1 call [edx+0x64]
            c.esi = R32(c.esi + 0x40u);  // 003377D4 mov esi, [esi+0x40]
            c.eax = R32(c.esi);  // 003377D7 mov eax, [esi]
            Push(c, 0x3F800000u);  // 003377D9 push 0x3F800000
            c.ecx = c.esi;  // 003377DE mov ecx, esi
            CallAt(c, R32(c.eax + 0x7Cu), 0x003377E3);  // 003377E0 call [eax+0x7C]
            c.edi = Pop(c);  // 003377E3 pop edi
            c.ebx = Pop(c);  // 003377E4 pop ebx
            c.esi = Pop(c);  // 003377E5 pop esi
            c.esp = c.esp + 0x14u;  // 003377E6 add esp, 0x14
            return Ret(c, 0x4);  // 003377E9 ret 0x04
        }
        c.esi = R32(c.esi + 0x40u);  // 003377EC mov esi, [esi+0x40]
        c.edx = R32(c.esi);  // 003377EF mov edx, [esi]
        Push(c, 0x0u);  // 003377F1 push 0x00
        c.ecx = c.esi;  // 003377F3 mov ecx, esi
        CallAt(c, R32(c.edx + 0x7Cu), 0x003377F8);  // 003377F5 call [edx+0x7C]
    }
    c.edi = Pop(c);  // 003377F8 pop edi
    c.ebx = Pop(c);  // 003377F9 pop ebx
loc_003377FA:
    c.esi = Pop(c);  // 003377FA pop esi
    c.esp = c.esp + 0x14u;  // 003377FB add esp, 0x14
    return Ret(c, 0x4);  // 003377FE ret 0x04
}

// HudCompCompass_UpdateTankMarkers (00339450): places the compass's tank markers
void HudCompCompass_UpdateTankMarkers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x28u;  // 00339450 sub esp, 0x28
    Push(c, c.ebx);  // 00339453 push ebx
    c.ebx = c.eax;  // 00339454 mov ebx, eax
    c.eax = R32(0x971AACu);  // 00339456 mov eax, [0x00971AAC]
    if (c.eax == 0) goto loc_00339827;  // 0033945D jz 0x00339827
    c.ecx = R32(0x97D36Cu);  // 00339463 mov ecx, [0x0097D36C]
    Push(c, c.ebp);  // 00339469 push ebp
    c.eax = 0x97D370u;  // 0033946A mov eax, 0x97D370
    c.ecx = c.ecx * 4 + 0x97D370u;  // 0033946F lea ecx, [ecx*4+0x97D370]
    ua = c.ecx; ub = c.eax;
    Push(c, c.esi);  // 00339478 push esi
    Push(c, c.edi);  // 00339479 push edi
    W32(c.esp + 0x14u, c.eax);  // 0033947A mov [esp+0x14], eax
    W32(c.esp + 0x1Cu, c.ecx);  // 0033947E mov [esp+0x1C], ecx
    if (ua == ub) goto loc_00339524;  // 00339482 jz 0x00339524
loc_00339488:
    c.ebp = R32(c.eax);  // 00339488 mov ebp, [eax]
    if (c.ebp == 0) goto loc_0033950D;  // 0033948C jz 0x0033950D
    if (uint32_t(R8(c.ebp)) != 0xEu) goto loc_0033950D;  // 00339492 jnz 0x0033950D
    c.eax = R32(c.ebp + 0x224u);  // 00339494 mov eax, [ebp+0x224]
    Push(c, c.eax);  // 0033949A push eax
    c.edi = c.esp + 0x17u;  // 0033949B lea edi, [esp+0x17]
    c.esi = c.esp + 0x1Cu;  // 0033949F lea esi, [esp+0x1C]
    CallAt(c, 0x0024DB50, 0x003394A8);  // 003394A3 call 0x0024DB50
    c.esp = c.esp + 0x4u;  // 003394A8 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_0033950D;  // 003394AD jz 0x0033950D
    c.eax = R32(0x94D7D4u);  // 003394AF mov eax, [0x0094D7D4]
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x13u)));  // 003394B6 mov cl, byte ptr [esp+0x13]
    if (ua == 0) {  // 003394BA jnz 0x003394C0
        if ((c.ecx & 0xFF) != 0) goto loc_0033950D;  // 003394BE jnz 0x0033950D
    }
    ua = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x18u);  // 003394C2 mov eax, [esp+0x18]
    c.esi = R32(0x97253Cu);  // 003394C6 mov esi, [0x0097253C]
    c.edx = c.eax + c.eax * 4 + 0x1C7u;  // 003394CC lea edx, [eax+eax*4+0x1C7]
    W32(c.ebx + c.edx * 8, c.esi);  // 003394D3 mov [ebx+edx*8], esi
    c.edx = R32(c.ebp + 0x60u);  // 003394D6 mov edx, [ebp+0x60]
    c.eax = c.eax + c.eax * 4;  // 003394D9 lea eax, [eax+eax*4]
    c.eax = c.ebx + c.eax * 8;  // 003394DC lea eax, [ebx+eax*8]
    W32(c.eax + 0xE40u, c.edx);  // 003394DF mov [eax+0xE40], edx
    c.edx = R32(c.ebp + 0x64u);  // 003394E5 mov edx, [ebp+0x64]
    W32(c.eax + 0xE44u, c.edx);  // 003394E8 mov [eax+0xE44], edx
    c.edx = R32(c.ebp + 0x74u);  // 003394EE mov edx, [ebp+0x74]
    W32(c.eax + 0xE3Cu, c.edx);  // 003394F1 mov [eax+0xE3C], edx
    if (ua != 0) {  // 003394F7 jz 0x00339504
        c.ecx = R32(c.ebx + 0x30u);  // 003394F9 mov ecx, [ebx+0x30]
        W32(c.eax + 0xE4Cu, c.ecx);  // 003394FC mov [eax+0xE4C], ecx
        goto loc_0033950D;  // 00339502 jmp 0x0033950D
    }
    c.edx = R32(c.ebx + 0x18u);  // 00339504 mov edx, [ebx+0x18]
    W32(c.eax + 0xE4Cu, c.edx);  // 00339507 mov [eax+0xE4C], edx
loc_0033950D:
    c.eax = R32(c.esp + 0x14u);  // 0033950D mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x1Cu);  // 00339511 mov ecx, [esp+0x1C]
    c.eax = c.eax + 0x4u;  // 00339515 add eax, 0x04
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x14u, c.eax);  // 0033951A mov [esp+0x14], eax
    if (ua != ub) goto loc_00339488;  // 0033951E jnz 0x00339488
loc_00339524:
    c.eax = R32(0x971AACu);  // 00339524 mov eax, [0x00971AAC]
    c.esi = R32(c.eax + 0x4E4u);  // 00339529 mov esi, [eax+0x4E4]
    if (c.esi == 0) goto loc_0033969B;  // 00339531 jz 0x0033969B
    c.edx = R32(0x97253Cu);  // 00339537 mov edx, [0x0097253C]
    LoadSS(c, 0, R32(0x83EFF8u));  // 0033953D movss xmm0, dword ptr [0x0083EFF8]
    c.esi = c.esi & 0x3Fu;  // 00339545 and esi, 0x3F
    c.ecx = c.esi + c.esi * 4 + 0x1C7u;  // 00339548 lea ecx, [esi+esi*4+0x1C7]
    W32(c.ebx + c.ecx * 8, c.edx);  // 0033954F mov [ebx+ecx*8], edx
    c.ecx = R32(0x971AACu);  // 00339552 mov ecx, [0x00971AAC]
    c.eax = R32(c.ecx + 0x4E4u);  // 00339558 mov eax, [ecx+0x4E4]
    c.edx = c.eax;  // 0033955E mov edx, eax
    c.edx = uint32_t(int32_t(c.edx) >> 6u);  // 00339560 sar edx, 0x06
    c.eax = uint32_t(int32_t(c.eax) >> 15u);  // 00339563 sar eax, 0x0F
    c.edx = c.edx & 0x1FFu;  // 00339566 and edx, 0x1FF
    c.eax = c.eax & 0x1FFu;  // 0033956C and eax, 0x1FF
    c.edx = c.edx * 4 - 0x3FCu;  // 00339571 lea edx, [edx*4-0x3FC]
    c.eax = c.eax * 4 - 0x3FCu;  // 00339578 lea eax, [eax*4-0x3FC]
    c.xmm[2].f[0] = float(int32_t(c.edx));  // 0033957F cvtsi2ss xmm2, edx
    c.xmm[3].f[0] = float(int32_t(c.eax));  // 00339583 cvtsi2ss xmm3, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0033958A lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0033958E movss [esp+0x2C], xmm2
    W32(c.esp + 0x30u, c.xmm[3].u[0]);  // 00339594 movss [esp+0x30], xmm3
    if (!EvenParity(ua & ub)) goto loc_003395EC;  // 0033959A jnp 0x003395EC
    LoadSS(c, 1, R32(0x83F0B8u));  // 0033959C movss xmm1, dword ptr [0x0083F0B8]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 003395A7 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_003395EC;  // 003395AB jnp 0x003395EC
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[0].f[0]));  // 003395B0 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_003395EC;  // 003395B4 jnp 0x003395EC
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[1].f[0]));  // 003395B9 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_003395EC;  // 003395BD jnp 0x003395EC
    LoadSS(c, 0, R32(c.ecx + 0x10u));  // 003395BF movss xmm0, dword ptr [ecx+0x10]
    LoadSS(c, 1, R32(c.ecx + 0x14u));  // 003395C4 movss xmm1, dword ptr [ecx+0x14]
    c.ecx = c.esi + c.esi * 4;  // 003395C9 lea ecx, [esi+esi*4]
    c.eax = c.ebx + c.ecx * 8;  // 003395CC lea eax, [ebx+ecx*8]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 003395CF addss xmm0, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];  // 003395D3 addss xmm1, xmm3
    W32(c.eax + 0xE40u, c.xmm[0].u[0]);  // 003395D7 movss [eax+0xE40], xmm0
    W32(c.eax + 0xE44u, c.xmm[1].u[0]);  // 003395DF movss [eax+0xE44], xmm1
    goto loc_0033967A;  // 003395E7 jmp 0x0033967A
loc_003395EC:
    x87_push(c, double(F(c.esp + 0x30u)));  // 003395EC fld [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 003395F0 fmul [esp+0x30]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 003395F4 fld [esp+0x2C]
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 003395F8 fmul [esp+0x2C]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 003395FC faddp st1, st0
    FstpF(c, c.esp + 0x14u);  // 003395FE fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 00339602 fld [esp+0x14]
    CallAt(c, 0x0033ACF4, 0x0033960B);  // 00339606 call 0x0033ACF4
    FstpF(c, c.esp + 0x1Cu);  // 0033960B fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0033960F fld [esp+0x1C]
    FstpF(c, c.esp + 0x14u);  // 00339613 fstp [esp+0x14]
    x87_push(c, double(F(0x83EAFCu)));  // 00339617 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x14u)));  // 0033961D fld [esp+0x14]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00339621 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00339623 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00339625 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00339629 jnp 0x0033964A
        LoadSS(c, 0, R32(0x83EB20u));  // 0033962B movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x14u);  // 00339633 divss xmm0, [esp+0x14]
        c.xmm[1] = c.xmm[0];  // 00339639 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x2Cu);  // 0033963C mulss xmm1, [esp+0x2C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x30u);  // 00339642 mulss xmm0, [esp+0x30]
        goto loc_00339656;  // 00339648 jmp 0x00339656
    }
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0033964A movss xmm1, dword ptr [esp+0x2C]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00339650 movss xmm0, dword ptr [esp+0x30]
loc_00339656:
    c.edx = c.esi + c.esi * 4;  // 00339656 lea edx, [esi+esi*4]
    c.eax = c.ebx + c.edx * 8;  // 00339659 lea eax, [ebx+edx*8]
    W32(c.eax + 0xE44u, c.xmm[0].u[0]);  // 0033965C movss [eax+0xE44], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00339664 movss xmm0, dword ptr [esp+0x34]
    W32(c.eax + 0xE40u, c.xmm[1].u[0]);  // 0033966A movss [eax+0xE40], xmm1
    W32(c.eax + 0xE48u, c.xmm[0].u[0]);  // 00339672 movss [eax+0xE48], xmm0
loc_0033967A:
    c.ecx = R32(0x971AACu);  // 0033967A mov ecx, [0x00971AAC]
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + 0x4E7u)))));  // 00339680 movsx edx, byte ptr [ecx+0x4E7]
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00339687 cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83F0B4u);  // 0033968B mulss xmm0, [0x0083F0B4]
    W32(c.eax + 0xE3Cu, c.xmm[0].u[0]);  // 00339693 movss [eax+0xE3C], xmm0
loc_0033969B:
    c.eax = R32(0x948DB4u);  // 0033969B mov eax, [0x00948DB4]
    if (c.eax != 0) {  // 003396A2 jz 0x003396AB
        LoadSS(c, 0, R32(c.ebx + 0x38u));  // 003396A4 movss xmm0, dword ptr [ebx+0x38]
        goto loc_003396B3;  // 003396A9 jmp 0x003396B3
    }
    LoadSS(c, 0, R32(0x972BF4u));  // 003396AB movss xmm0, dword ptr [0x00972BF4]
loc_003396B3:
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 003396B3 movss [esp+0x14], xmm0
    c.edi = c.ebx + 0xE38u;  // 003396B9 lea edi, [ebx+0xE38]
    c.ebp = 0x19u;  // 003396BF mov ebp, 0x19
loc_003396C4:
    c.eax = R32(c.edi);  // 003396C4 mov eax, [edi]
    W8(c.edi - 0x4u, uint8_t(0x0u));  // 003396C6 mov byte ptr [edi-0x04], 0x00
    if (int32_t(c.eax) > int32_t(R32(0x97253Cu))) {  // 003396D0 jle 0x003396D8
        W32(c.edi, 0x0u);  // 003396D2 mov dword ptr [edi], 0x00
    }
    c.ecx = R32(0x97253Cu);  // 003396D8 mov ecx, [0x0097253C]
    c.eax = R32(c.edi);  // 003396DE mov eax, [edi]
    c.ecx = c.ecx + 0xFFFFFCE0u;  // 003396E0 add ecx, 0xFFFFFCE0
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_0033981A;  // 003396E8 jl 0x0033981A
    c.edx = R32(c.edi + 0x8u);  // 003396EE mov edx, [edi+0x08]
    c.ecx = c.edi + 0x8u;  // 003396F1 lea ecx, [edi+0x08]
    W32(c.esp + 0x1Cu, c.edx);  // 003396F4 mov [esp+0x1C], edx
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 003396F8 fld [esp+0x1C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 003396FC fabs
    FstpF(c, c.esp + 0x20u);  // 003396FE fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 00339702 fld [esp+0x20]
    x87_push(c, double(F(0x83EB20u)));  // 00339706 fld [0x0083EB20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0033970C fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0033970E fstp st0
    if (!(da >= db)) goto loc_0033976F;  // 00339710 jb 0x0033976F
    c.eax = R32(c.edi + 0xCu);  // 00339712 mov eax, [edi+0x0C]
    W32(c.esp + 0x24u, c.eax);  // 00339715 mov [esp+0x24], eax
    x87_push(c, double(F(c.esp + 0x24u)));  // 00339719 fld [esp+0x24]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0033971D fabs
    FstpF(c, c.esp + 0x20u);  // 0033971F fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 00339723 fld [esp+0x20]
    x87_push(c, double(F(0x83EB20u)));  // 00339727 fld [0x0083EB20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0033972D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0033972F fstp st0
    if (!(da >= db)) goto loc_0033976F;  // 00339731 jb 0x0033976F
    CallAt(c, 0x002A1830, 0x00339738);  // 00339733 call 0x002A1830
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 00339738 subss xmm0, [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD8u);  // 0033973E mulss xmm0, [0x0083EBD8]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00339746 cvttss2si ecx, xmm0
    c.ecx = c.ecx & 0xFFFFu;  // 0033974A and ecx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00339750 cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD4u);  // 00339754 mulss xmm0, [0x0083EBD4]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0033975C movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x947CD0u));  // 00339762 movss xmm0, dword ptr [0x00947CD0]
    goto loc_00339806;  // 0033976A jmp 0x00339806
loc_0033976F:
    LoadSS(c, 0, R32(c.ecx));  // 0033976F movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x972BB0u);  // 00339773 subss xmm0, [0x00972BB0]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0033977B movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.edi + 0xCu));  // 00339781 movss xmm0, dword ptr [edi+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x972BB4u);  // 00339786 subss xmm0, [0x00972BB4]
    c.ecx = c.esp + 0x2Cu;  // 0033978E lea ecx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00339792 movss [esp+0x30], xmm0
    CallAt(c, 0x002A1830, 0x0033979D);  // 00339798 call 0x002A1830
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 0033979D subss xmm0, [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD8u);  // 003397A3 mulss xmm0, [0x0083EBD8]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 003397AB cvttss2si edx, xmm0
    c.edx = c.edx & 0xFFFFu;  // 003397AF and edx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 003397B5 cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD4u);  // 003397B9 mulss xmm0, [0x0083EBD4]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 003397C1 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 003397C7 movss xmm0, dword ptr [esp+0x30]
    c.xmm[1] = c.xmm[0];  // 003397CD movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 003397D0 mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 003397D4 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[2] = c.xmm[0];  // 003397DA movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 003397DD mulss xmm2, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 003397E1 addss xmm1, xmm2
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 003397E5 movss [esp+0x28], xmm1
    x87_push(c, double(F(c.esp + 0x28u)));  // 003397EB fld [esp+0x28]
    CallAt(c, 0x0033ACF4, 0x003397F4);  // 003397EF call 0x0033ACF4
    FstpF(c, c.esp + 0x20u);  // 003397F4 fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 003397F8 fld [esp+0x20]
    FstpF(c, c.esp + 0x20u);  // 003397FC fstp [esp+0x20]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00339800 movss xmm0, dword ptr [esp+0x20]
loc_00339806:
    c.eax = R32(c.esp + 0x18u);  // 00339806 mov eax, [esp+0x18]
    Push(c, 0x0u);  // 0033980A push 0x00
    Push(c, 0xBF800000u);  // 0033980C push 0xBF800000
    Push(c, c.eax);  // 00339811 push eax
    c.esi = c.edi - 0x10u;  // 00339812 lea esi, [edi-0x10]
    CallAt(c, 0x00337810, 0x0033981A);  // 00339815 call 0x00337810
loc_0033981A:
    c.edi = c.edi + 0x28u;  // 0033981A add edi, 0x28
    c.ebp = c.ebp - 1u;  // 0033981D dec ebp
    if (c.ebp != 0) goto loc_003396C4;  // 0033981E jnz 0x003396C4
    c.edi = Pop(c);  // 00339824 pop edi
    c.esi = Pop(c);  // 00339825 pop esi
    c.ebp = Pop(c);  // 00339826 pop ebp
loc_00339827:
    c.ebx = Pop(c);  // 00339827 pop ebx
    c.esp = c.esp + 0x28u;  // 00339828 add esp, 0x28
    return Ret(c);  // 0033982B ret
}

}  // namespace decomp

DECOMP_FUNC(003374E0) { decomp::HudCompBomberMap_Update(ctx); }
DECOMP_FUNC(00339450) { decomp::HudCompCompass_UpdateTankMarkers(ctx); }

// ---- a3 round 6 ----
// Agent 3, round 6: game functions of 0x1E0000 and above: compass actor markers.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// The branch search found no cases for these (its made-up pointers fault or call through unknown pointers), so they
// are checked with hand-written cases (tools/decomp/tests/a3_r6.h) that build the objects they read.
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// HudCompCompass_UpdateActorMarkers (00339830): places the compass's actor markers
void HudCompCompass_UpdateActorMarkers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x30u;  // 00339830 sub esp, 0x30
    Push(c, c.ebx);  // 00339833 push ebx
    c.ebx = c.eax;  // 00339834 mov ebx, eax
    c.eax = R32(0x971AACu);  // 00339836 mov eax, [0x00971AAC]
    if (c.eax == 0) goto loc_00339C21;  // 0033983D jz 0x00339C21
    Push(c, c.ebp);  // 00339843 push ebp
    Push(c, c.esi);  // 00339844 push esi
    c.esi = R32(0x97D36Cu);  // 00339845 mov esi, [0x0097D36C]
    c.edx = 0x97D370u;  // 0033984B mov edx, 0x97D370
    c.esi = c.esi * 4 + 0x97D370u;  // 00339850 lea esi, [esi*4+0x97D370]
    ua = c.esi; ub = c.edx;
    Push(c, c.edi);  // 00339859 push edi
    if (ua == ub) goto loc_003398CB;  // 0033985A jz 0x003398CB
    c.esp = c.esp;  // 0033985C lea esp, [esp]
loc_00339860:
    c.ecx = R32(c.edx);  // 00339860 mov ecx, [edx]
    if (c.ecx == 0) goto loc_003398C4;  // 00339864 jz 0x003398C4
    if (uint32_t(R8(c.ecx)) != 0xBu) goto loc_003398C4;  // 00339869 jnz 0x003398C4
    c.eax = R32(0x986008u);  // 0033986B mov eax, [0x00986008]
    if (c.eax == 0) goto loc_003398C4;  // 00339872 jz 0x003398C4
    c.eax = R32(c.ecx + 0x240u);  // 00339874 mov eax, [ecx+0x240]
    if (c.eax == 0) goto loc_003398C4;  // 0033987C jz 0x003398C4
    c.edi = R32(c.eax + 0x137Cu);  // 0033987E mov edi, [eax+0x137C]
    if (c.edi == 0) goto loc_003398C4;  // 00339886 jz 0x003398C4
    c.edi = R32(c.ecx + 0x244u);  // 00339888 mov edi, [ecx+0x244]
    if (R32(c.edi + 0x4u) != 0x2u) goto loc_003398C4;  // 00339892 jnz 0x003398C4
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x1382u)))));  // 00339894 movsx eax, word ptr [eax+0x1382]
    if (int32_t(c.eax) < 0) goto loc_003398C4;  // 0033989D jl 0x003398C4
    c.ebp = R32(0x97253Cu);  // 0033989F mov ebp, [0x0097253C]
    c.edi = c.eax + c.eax * 4 + 0xAu;  // 003398A5 lea edi, [eax+eax*4+0x0A]
    W32(c.ebx + c.edi * 8, c.ebp);  // 003398A9 mov [ebx+edi*8], ebp
    c.edi = R32(c.ecx + 0x74u);  // 003398AC mov edi, [ecx+0x74]
    c.eax = c.eax + c.eax * 4;  // 003398AF lea eax, [eax+eax*4]
    c.eax = c.ebx + c.eax * 8;  // 003398B2 lea eax, [ebx+eax*8]
    W32(c.eax + 0x54u, c.edi);  // 003398B5 mov [eax+0x54], edi
    c.edi = R32(c.ecx + 0x60u);  // 003398B8 mov edi, [ecx+0x60]
    W32(c.eax + 0x58u, c.edi);  // 003398BB mov [eax+0x58], edi
    c.ecx = R32(c.ecx + 0x64u);  // 003398BE mov ecx, [ecx+0x64]
    W32(c.eax + 0x5Cu, c.ecx);  // 003398C1 mov [eax+0x5C], ecx
loc_003398C4:
    c.edx = c.edx + 0x4u;  // 003398C4 add edx, 0x04
    if (c.edx != c.esi) goto loc_00339860;  // 003398C9 jnz 0x00339860
loc_003398CB:
    c.edx = R32(0x971AACu);  // 003398CB mov edx, [0x00971AAC]
    c.edi = R32(c.edx + 0x4E0u);  // 003398D1 mov edi, [edx+0x4E0]
    if (c.edi == 0) goto loc_00339A8F;  // 003398D9 jz 0x00339A8F
    c.ecx = R32(0x97253Cu);  // 003398DF mov ecx, [0x0097253C]
    LoadSS(c, 2, R32(0x83EFF8u));  // 003398E5 movss xmm2, dword ptr [0x0083EFF8]
    c.edi = c.edi & 0x3Fu;  // 003398ED and edi, 0x3F
    c.eax = c.edi + c.edi * 4 + 0xAu;  // 003398F0 lea eax, [edi+edi*4+0x0A]
    W32(c.ebx + c.eax * 8, c.ecx);  // 003398F4 mov [ebx+eax*8], ecx
    c.ecx = R32(0x971AACu);  // 003398F7 mov ecx, [0x00971AAC]
    c.eax = R32(c.ecx + 0x4E0u);  // 003398FD mov eax, [ecx+0x4E0]
    c.edx = c.eax;  // 00339903 mov edx, eax
    c.edx = uint32_t(int32_t(c.edx) >> 6u);  // 00339905 sar edx, 0x06
    c.eax = uint32_t(int32_t(c.eax) >> 15u);  // 00339908 sar eax, 0x0F
    c.edx = c.edx & 0x1FFu;  // 0033990B and edx, 0x1FF
    c.eax = c.eax & 0x1FFu;  // 00339911 and eax, 0x1FF
    c.edx = c.edx * 4 - 0x3FCu;  // 00339916 lea edx, [edx*4-0x3FC]
    c.eax = c.eax * 4 - 0x3FCu;  // 0033991D lea eax, [eax*4-0x3FC]
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00339924 cvtsi2ss xmm0, edx
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00339928 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 0033992F lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00339933 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00339939 movss [esp+0x2C], xmm1
    if (!EvenParity(ua & ub)) goto loc_003399EC;  // 0033993F jnp 0x003399EC
    LoadSS(c, 3, R32(0x83F0B8u));  // 00339945 movss xmm3, dword ptr [0x0083F0B8]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 00339950 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_003399EC;  // 00339954 jnp 0x003399EC
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 0033995D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_003399EC;  // 00339961 jnp 0x003399EC
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[3].f[0]));  // 0033996A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_003399EC;  // 0033996E jnp 0x003399EC
    LoadSS(c, 0, R32(c.ecx + 0x10u));  // 00339970 movss xmm0, dword ptr [ecx+0x10]
    LoadSS(c, 1, R32(c.ecx + 0xBCu));  // 00339975 movss xmm1, dword ptr [ecx+0xBC]
    c.edx = R32(c.ecx + 0xB0u);  // 0033997D mov edx, [ecx+0xB0]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00339983 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x14u));  // 00339989 movss xmm0, dword ptr [ecx+0x14]
    Push(c, 0x41A00000u);  // 0033998E push 0x41A00000
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00339993 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x18u));  // 00339999 movss xmm0, dword ptr [ecx+0x18]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 0033999E addss xmm1, xmm0
    Push(c, 0x41800000u);  // 003399A2 push 0x41800000
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 003399A7 movss [esp+0x44], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x5Cu));  // 003399AD movss xmm1, dword ptr [ecx+0x5C]
    Push(c, c.edx);  // 003399B2 push edx
    c.esi = c.esp + 0x40u;  // 003399B3 lea esi, [esp+0x40]
    CallAt(c, 0x002D9CC0, 0x003399BC);  // 003399B7 call 0x002D9CC0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 003399BC movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x34u);  // 003399C2 addss xmm0, [esp+0x34]
    c.eax = c.edi + c.edi * 4;  // 003399C8 lea eax, [edi+edi*4]
    c.eax = c.ebx + c.eax * 8;  // 003399CB lea eax, [ebx+eax*8]
    W32(c.eax + 0x58u, c.xmm[0].u[0]);  // 003399CE movss [eax+0x58], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 003399D3 movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x38u);  // 003399D9 addss xmm0, [esp+0x38]
    c.esp = c.esp + 0xCu;  // 003399DF add esp, 0x0C
    W32(c.eax + 0x5Cu, c.xmm[0].u[0]);  // 003399E2 movss [eax+0x5C], xmm0
    goto loc_00339A71;  // 003399E7 jmp 0x00339A71
loc_003399EC:
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 003399EC fld [esp+0x2C]
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 003399F0 fmul [esp+0x2C]
    x87_push(c, double(F(c.esp + 0x28u)));  // 003399F4 fld [esp+0x28]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 003399F8 fmul [esp+0x28]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 003399FC faddp st1, st0
    FstpF(c, c.esp + 0x10u);  // 003399FE fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 00339A02 fld [esp+0x10]
    CallAt(c, 0x0033ACF4, 0x00339A0B);  // 00339A06 call 0x0033ACF4
    FstpF(c, c.esp + 0x14u);  // 00339A0B fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 00339A0F fld [esp+0x14]
    FstpF(c, c.esp + 0x10u);  // 00339A13 fstp [esp+0x10]
    x87_push(c, double(F(0x83EAFCu)));  // 00339A17 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x10u)));  // 00339A1D fld [esp+0x10]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00339A21 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00339A23 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00339A25 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00339A29 jnp 0x00339A4A
        LoadSS(c, 0, R32(0x83EB20u));  // 00339A2B movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x10u);  // 00339A33 divss xmm0, [esp+0x10]
        c.xmm[1] = c.xmm[0];  // 00339A39 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x28u);  // 00339A3C mulss xmm1, [esp+0x28]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x2Cu);  // 00339A42 mulss xmm0, [esp+0x2C]
        goto loc_00339A56;  // 00339A48 jmp 0x00339A56
    }
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00339A4A movss xmm1, dword ptr [esp+0x28]
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00339A50 movss xmm0, dword ptr [esp+0x2C]
loc_00339A56:
    c.ecx = c.edi + c.edi * 4;  // 00339A56 lea ecx, [edi+edi*4]
    c.eax = c.ebx + c.ecx * 8;  // 00339A59 lea eax, [ebx+ecx*8]
    W32(c.eax + 0x5Cu, c.xmm[0].u[0]);  // 00339A5C movss [eax+0x5C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00339A61 movss xmm0, dword ptr [esp+0x30]
    W32(c.eax + 0x58u, c.xmm[1].u[0]);  // 00339A67 movss [eax+0x58], xmm1
    W32(c.eax + 0x60u, c.xmm[0].u[0]);  // 00339A6C movss [eax+0x60], xmm0
loc_00339A71:
    c.edx = R32(0x971AACu);  // 00339A71 mov edx, [0x00971AAC]
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.edx + 0x4E3u)))));  // 00339A77 movsx ecx, byte ptr [edx+0x4E3]
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00339A7E cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83F0B4u);  // 00339A82 mulss xmm0, [0x0083F0B4]
    W32(c.eax + 0x54u, c.xmm[0].u[0]);  // 00339A8A movss [eax+0x54], xmm0
loc_00339A8F:
    c.eax = R32(0x948DB4u);  // 00339A8F mov eax, [0x00948DB4]
    if (c.eax != 0) {  // 00339A96 jz 0x00339A9F
        LoadSS(c, 0, R32(c.ebx + 0x38u));  // 00339A98 movss xmm0, dword ptr [ebx+0x38]
        goto loc_00339AA7;  // 00339A9D jmp 0x00339AA7
    }
    LoadSS(c, 0, R32(0x972BF4u));  // 00339A9F movss xmm0, dword ptr [0x00972BF4]
loc_00339AA7:
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00339AA7 movss [esp+0x10], xmm0
    c.edi = c.ebx + 0x50u;  // 00339AAD lea edi, [ebx+0x50]
    c.ebp = 0x20u;  // 00339AB0 mov ebp, 0x20
    goto loc_00339AC0;  // 00339AB5 jmp 0x00339AC0
loc_00339AC0:
    c.edx = R32(c.edi);  // 00339AC0 mov edx, [edi]
    W8(c.edi - 0x4u, uint8_t(0x0u));  // 00339AC2 mov byte ptr [edi-0x04], 0x00
    if (int32_t(c.edx) > int32_t(R32(0x97253Cu))) {  // 00339ACC jle 0x00339AD4
        W32(c.edi, 0x0u);  // 00339ACE mov dword ptr [edi], 0x00
    }
    c.eax = R32(0x97253Cu);  // 00339AD4 mov eax, [0x0097253C]
    c.ecx = R32(c.edi);  // 00339AD9 mov ecx, [edi]
    c.eax = c.eax + 0xFFFFFCE0u;  // 00339ADB add eax, 0xFFFFFCE0
    if (int32_t(c.ecx) < int32_t(c.eax)) goto loc_00339C14;  // 00339AE2 jl 0x00339C14
    c.edx = R32(c.edi + 0x8u);  // 00339AE8 mov edx, [edi+0x08]
    c.ecx = c.edi + 0x8u;  // 00339AEB lea ecx, [edi+0x08]
    W32(c.esp + 0x18u, c.edx);  // 00339AEE mov [esp+0x18], edx
    x87_push(c, double(F(c.esp + 0x18u)));  // 00339AF2 fld [esp+0x18]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00339AF6 fabs
    FstpF(c, c.esp + 0x1Cu);  // 00339AF8 fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 00339AFC fld [esp+0x1C]
    x87_push(c, double(F(0x83EB20u)));  // 00339B00 fld [0x0083EB20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00339B06 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00339B08 fstp st0
    if (!(da >= db)) goto loc_00339B69;  // 00339B0A jb 0x00339B69
    c.eax = R32(c.edi + 0xCu);  // 00339B0C mov eax, [edi+0x0C]
    W32(c.esp + 0x20u, c.eax);  // 00339B0F mov [esp+0x20], eax
    x87_push(c, double(F(c.esp + 0x20u)));  // 00339B13 fld [esp+0x20]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00339B17 fabs
    FstpF(c, c.esp + 0x1Cu);  // 00339B19 fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 00339B1D fld [esp+0x1C]
    x87_push(c, double(F(0x83EB20u)));  // 00339B21 fld [0x0083EB20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00339B27 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00339B29 fstp st0
    if (!(da >= db)) goto loc_00339B69;  // 00339B2B jb 0x00339B69
    CallAt(c, 0x002A1830, 0x00339B32);  // 00339B2D call 0x002A1830
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);  // 00339B32 subss xmm0, [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD8u);  // 00339B38 mulss xmm0, [0x0083EBD8]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00339B40 cvttss2si ecx, xmm0
    c.ecx = c.ecx & 0xFFFFu;  // 00339B44 and ecx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00339B4A cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD4u);  // 00339B4E mulss xmm0, [0x0083EBD4]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00339B56 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x947CD0u));  // 00339B5C movss xmm0, dword ptr [0x00947CD0]
    goto loc_00339C00;  // 00339B64 jmp 0x00339C00
loc_00339B69:
    LoadSS(c, 0, R32(c.ecx));  // 00339B69 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x972BB0u);  // 00339B6D subss xmm0, [0x00972BB0]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00339B75 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.edi + 0xCu));  // 00339B7B movss xmm0, dword ptr [edi+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x972BB4u);  // 00339B80 subss xmm0, [0x00972BB4]
    c.ecx = c.esp + 0x28u;  // 00339B88 lea ecx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00339B8C movss [esp+0x2C], xmm0
    CallAt(c, 0x002A1830, 0x00339B97);  // 00339B92 call 0x002A1830
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);  // 00339B97 subss xmm0, [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD8u);  // 00339B9D mulss xmm0, [0x0083EBD8]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00339BA5 cvttss2si edx, xmm0
    c.edx = c.edx & 0xFFFFu;  // 00339BA9 and edx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00339BAF cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD4u);  // 00339BB3 mulss xmm0, [0x0083EBD4]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00339BBB movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00339BC1 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[1] = c.xmm[0];  // 00339BC7 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00339BCA mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00339BCE movss xmm0, dword ptr [esp+0x28]
    c.xmm[2] = c.xmm[0];  // 00339BD4 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 00339BD7 mulss xmm2, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 00339BDB addss xmm1, xmm2
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00339BDF movss [esp+0x24], xmm1
    x87_push(c, double(F(c.esp + 0x24u)));  // 00339BE5 fld [esp+0x24]
    CallAt(c, 0x0033ACF4, 0x00339BEE);  // 00339BE9 call 0x0033ACF4
    FstpF(c, c.esp + 0x1Cu);  // 00339BEE fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 00339BF2 fld [esp+0x1C]
    FstpF(c, c.esp + 0x1Cu);  // 00339BF6 fstp [esp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00339BFA movss xmm0, dword ptr [esp+0x1C]
loc_00339C00:
    c.eax = R32(c.esp + 0x14u);  // 00339C00 mov eax, [esp+0x14]
    Push(c, 0x0u);  // 00339C04 push 0x00
    Push(c, 0xBF800000u);  // 00339C06 push 0xBF800000
    Push(c, c.eax);  // 00339C0B push eax
    c.esi = c.edi - 0x10u;  // 00339C0C lea esi, [edi-0x10]
    CallAt(c, 0x00337810, 0x00339C14);  // 00339C0F call 0x00337810
loc_00339C14:
    c.edi = c.edi + 0x28u;  // 00339C14 add edi, 0x28
    c.ebp = c.ebp - 1u;  // 00339C17 dec ebp
    if (c.ebp != 0) goto loc_00339AC0;  // 00339C18 jnz 0x00339AC0
    c.edi = Pop(c);  // 00339C1E pop edi
    c.esi = Pop(c);  // 00339C1F pop esi
    c.ebp = Pop(c);  // 00339C20 pop ebp
loc_00339C21:
    c.ebx = Pop(c);  // 00339C21 pop ebx
    c.esp = c.esp + 0x30u;  // 00339C22 add esp, 0x30
    return Ret(c);  // 00339C25 ret
}
}  // namespace decomp

DECOMP_FUNC(00339830) { decomp::HudCompCompass_UpdateActorMarkers(ctx); }

// ---- a3 round 10 ----
// Agent 3, round 10: actor, vehicle, mover, cgame, file system, stream, input and front end functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n10.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
inline double& ST_a3r10(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF_a3r10(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3r10(c, 0));
    x87_pop(c);
}
}  // namespace

// HudCompCompass_UpdateNeedle (003180A0): turns the compass needle toward its goal
void HudCompCompass_UpdateNeedle(X86Context& c) {
    float ja = 0, jb = 0;
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x10u;  // 003180A0 sub esp, 0x10
    LoadSS(c, 0, R32(0x972BF4u));  // 003180A3 movss xmm0, dword ptr [0x00972BF4]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x9730A4u);  // 003180AB subss xmm0, [0x009730A4]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD8u);  // 003180B3 mulss xmm0, [0x0083EBD8]
    c.ecx = R32(0x98AD14u);  // 003180BB mov ecx, [0x0098AD14]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 003180C1 cvttss2si eax, xmm0
    c.eax = c.eax & 0xFFFFu;  // 003180C5 and eax, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 003180CA cvtsi2ss xmm0, eax
    c.eax = R32(0x97253Cu);  // 003180CE mov eax, [0x0097253C]
    ua = c.ecx; ub = c.eax;
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD4u);  // 003180D5 mulss xmm0, [0x0083EBD4]
    Push(c, c.edi);  // 003180DD push edi
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 003180DE movss [esp+0x04], xmm0
    if (int32_t(ua) > int32_t(ub)) goto loc_0031835F;  // 003180E4 jnle 0x0031835F
    c.edi = c.eax;  // 003180EA mov edi, eax
    c.edi = c.edi - c.ecx;  // 003180EC sub edi, ecx
    c.xmm[1].f[0] = float(int32_t(c.edi));  // 003180EE cvtsi2ss xmm1, edi
    if (c.xmm[1].f[0] > F(0x83EBECu)) goto loc_0031835F;  // 003180F9 jnbe 0x0031835F
    c.ecx = R32(c.esp + 0x4u);  // 003180FF mov ecx, [esp+0x04]
    c.edx = R32(c.esi + 0x38u);  // 00318103 mov edx, [esi+0x38]
    Push(c, c.ecx);  // 00318106 push ecx
    Push(c, c.edx);  // 00318107 push edx
    W32(0x98AD14u, c.eax);  // 00318108 mov [0x0098AD14], eax
    CallAt(c, 0x002974A0, 0x00318112);  // 0031810D call 0x002974A0
    c.esp = c.esp + 0x8u;  // 00318112 add esp, 0x08
    ua = c.edi;
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00318117 movss [esp+0x08], xmm0
    if (int32_t(ua) <= 0) goto loc_003182B4;  // 0031811D jle 0x003182B4
    LoadSS(c, 4, R32(0x83EB60u));  // 00318123 movss xmm4, dword ptr [0x0083EB60]
    c.xmm[3] = X86Xmm{};  // 0031812B xorps xmm3, xmm3
    LoadSS(c, 6, R32(0x83EB9Cu));  // 0031812E movss xmm6, dword ptr [0x0083EB9C]
    LoadSS(c, 5, R32(0x83EC98u));  // 00318136 movss xmm5, dword ptr [0x0083EC98]
    c.edi = c.edi;  // 0031813E mov edi, edi
loc_00318140:
    if (int32_t(c.edi) > int32_t(0x5u)) {  // 00318143 jle 0x0031814E
        c.eax = 0x5u;  // 00318145 mov eax, 0x05
        c.edi = c.edi - c.eax;  // 0031814A sub edi, eax
        goto loc_00318152;  // 0031814C jmp 0x00318152
    }
    c.eax = c.edi;  // 0031814E mov eax, edi
    c.edi = 0u;  // 00318150 xor edi, edi
loc_00318152:
    x87_push(c, double(F(c.esp + 0x8u)));  // 00318152 fld [esp+0x08]
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 00318156 cvtsi2ss xmm2, eax
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EB4Cu);  // 0031815A mulss xmm2, [0x0083EB4C]
    { ST_a3r10(c, 0) = std::fabs(ST_a3r10(c, 0)); }  // 00318162 fabs
    FstpF_a3r10(c, c.esp + 0xCu);  // 00318164 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00318168 fld [esp+0x0C]
    x87_push(c, double(F(0x83EC24u)));  // 0031816C fld [0x0083EC24]
    da = ST_a3r10(c, 0); db = ST_a3r10(c, 1); x87_pop(c);  // 00318172 fcomip st0, st1
    { ST_a3r10(c, 0) = ST_a3r10(c, 0); x87_pop(c); }  // 00318174 fstp st0
    if (da > db) {  // 00318176 jbe 0x0031819D
        c.eax = R32(c.esi + 0x34u);  // 00318178 mov eax, [esi+0x34]
        W32(c.esp + 0x10u, c.eax);  // 0031817B mov [esp+0x10], eax
        x87_push(c, double(F(c.esp + 0x10u)));  // 0031817F fld [esp+0x10]
        { ST_a3r10(c, 0) = std::fabs(ST_a3r10(c, 0)); }  // 00318183 fabs
        FstpF_a3r10(c, c.esp + 0xCu);  // 00318185 fstp [esp+0x0C]
        x87_push(c, double(F(c.esp + 0xCu)));  // 00318189 fld [esp+0x0C]
        x87_push(c, double(F(0x83EB20u)));  // 0031818D fld [0x0083EB20]
        da = ST_a3r10(c, 0); db = ST_a3r10(c, 1); x87_pop(c);  // 00318193 fcomip st0, st1
        { ST_a3r10(c, 0) = ST_a3r10(c, 0); x87_pop(c); }  // 00318195 fstp st0
        if (da > db) goto loc_00318339;  // 00318197 jnbe 0x00318339
    }
    c.xmm[1] = c.xmm[2];  // 0031819D movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi + 0x34u);  // 003181A0 mulss xmm1, [esi+0x34]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 003181A5 addss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EBD8u);  // 003181A9 mulss xmm1, [0x0083EBD8]
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 003181B1 cvttss2si ecx, xmm1
    c.ecx = c.ecx & 0xFFFFu;  // 003181B5 and ecx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 003181BB cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD4u);  // 003181BF mulss xmm0, [0x0083EBD4]
    if (c.xmm[0].f[0] > c.xmm[4].f[0]) {  // 003181CA jbe 0x003181D4
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 003181CC subss xmm0, [0x0083EBCC]
    }
    fa = c.xmm[0].f[0]; fb = c.xmm[3].f[0];
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 003181D7 movss [esp+0x08], xmm0
    if (fa > fb) {  // 003181DD jbe 0x003181F6
        LoadSS(c, 7, R32(c.esi + 0x34u));  // 003181DF movss xmm7, dword ptr [esi+0x34]
        c.xmm[1] = c.xmm[2];  // 003181E4 movaps xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[6].f[0];  // 003181E7 mulss xmm1, xmm6
        c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[1].f[0];  // 003181EB subss xmm7, xmm1
        W32(c.esi + 0x34u, c.xmm[7].u[0]);  // 003181EF movss [esi+0x34], xmm7
        goto loc_0031820C;  // 003181F4 jmp 0x0031820C
    }
    if (!(c.xmm[3].f[0] > c.xmm[0].f[0])) goto loc_0031820C;  // 003181F9 jbe 0x0031820C
    c.xmm[1] = c.xmm[2];  // 003181FB movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[6].f[0];  // 003181FE mulss xmm1, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esi + 0x34u);  // 00318202 addss xmm1, [esi+0x34]
    W32(c.esi + 0x34u, c.xmm[1].u[0]);  // 00318207 movss [esi+0x34], xmm1
loc_0031820C:
    LoadSS(c, 1, R32(c.esi + 0x34u));  // 0031820C movss xmm1, dword ptr [esi+0x34]
    c.xmm[7] = c.xmm[2];  // 00318211 movaps xmm7, xmm2
    c.xmm[7].f[0] = c.xmm[7].f[0] * F(c.esi + 0x34u);  // 00318214 mulss xmm7, [esi+0x34]
    c.xmm[7].f[0] = c.xmm[7].f[0] * F(0x83EBA8u);  // 00318219 mulss xmm7, [0x0083EBA8]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[7].f[0];  // 00318221 subss xmm1, xmm7
    fa = c.xmm[1].f[0]; fb = c.xmm[3].f[0];
    W32(c.esi + 0x34u, c.xmm[1].u[0]);  // 00318228 movss [esi+0x34], xmm1
    if (fa > fb) {  // 0031822D jbe 0x0031825B
        if (c.xmm[0].f[0] > c.xmm[3].f[0]) {  // 00318232 jbe 0x00318248
            c.xmm[7] = c.xmm[1];  // 00318234 movaps xmm7, xmm1
            c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[2].f[0];  // 00318237 mulss xmm7, xmm2
            c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[5].f[0];  // 0031823B mulss xmm7, xmm5
            c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[7].f[0];  // 0031823F subss xmm1, xmm7
            W32(c.esi + 0x34u, c.xmm[1].u[0]);  // 00318243 movss [esi+0x34], xmm1
        }
        LoadSS(c, 1, R32(c.esi + 0x34u));  // 00318248 movss xmm1, dword ptr [esi+0x34]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0031824D subss xmm1, xmm2
        W32(c.esi + 0x34u, c.xmm[1].u[0]);  // 00318251 movss [esi+0x34], xmm1
        ja = c.xmm[3].f[0]; jb = c.xmm[1].f[0];  // 00318256 comiss xmm3, xmm1
        goto loc_00318281;  // 00318259 jmp 0x00318281
    }
    if (c.xmm[3].f[0] > c.xmm[0].f[0]) {  // 0031825E jbe 0x00318274
        c.xmm[7] = c.xmm[1];  // 00318260 movaps xmm7, xmm1
        c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[2].f[0];  // 00318263 mulss xmm7, xmm2
        c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[5].f[0];  // 00318267 mulss xmm7, xmm5
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[7].f[0];  // 0031826B subss xmm1, xmm7
        W32(c.esi + 0x34u, c.xmm[1].u[0]);  // 0031826F movss [esi+0x34], xmm1
    }
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.esi + 0x34u);  // 00318274 addss xmm2, [esi+0x34]
    W32(c.esi + 0x34u, c.xmm[2].u[0]);  // 00318279 movss [esi+0x34], xmm2
    ja = c.xmm[2].f[0]; jb = c.xmm[3].f[0];  // 0031827E comiss xmm2, xmm3
loc_00318281:
    if (ja > jb) {  // 00318281 jbe 0x00318288 (on the comiss of either path)
        W32(c.esi + 0x34u, c.xmm[3].u[0]);  // 00318283 movss [esi+0x34], xmm3
    }
    LoadSS(c, 2, R32(c.esi + 0x34u));  // 00318288 movss xmm2, dword ptr [esi+0x34]
    LoadSS(c, 1, R32(0x83EDE0u));  // 0031828D movss xmm1, dword ptr [0x0083EDE0]
    if (!(c.xmm[2].f[0] > c.xmm[1].f[0])) {  // 00318298 jnbe 0x003182A7
        LoadSS(c, 1, R32(0x83EDDCu));  // 0031829A movss xmm1, dword ptr [0x0083EDDC]
        if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_003182AC;  // 003182A5 jbe 0x003182AC
    }
    W32(c.esi + 0x34u, c.xmm[1].u[0]);  // 003182A7 movss [esi+0x34], xmm1
loc_003182AC:
    if (int32_t(c.edi) > 0) goto loc_00318140;  // 003182AE jnle 0x00318140
loc_003182B4:
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x4u);  // 003182B4 addss xmm0, [esp+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD8u);  // 003182BA mulss xmm0, [0x0083EBD8]
    c.ecx = R32(c.esi + 0x8u);  // 003182C2 mov ecx, [esi+0x08]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 003182C5 cvttss2si edx, xmm0
    c.edx = c.edx & 0xFFFFu;  // 003182C9 and edx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 003182CF cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD4u);  // 003182D3 mulss xmm0, [0x0083EBD4]
    W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 003182DB movss [esi+0x38], xmm0
    c.eax = R32(0x948F64u);  // 003182E0 mov eax, [0x00948F64]
    ua = c.eax;
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EDD8u);  // 003182E7 mulss xmm0, [0x0083EDD8]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 003182EF movss [esp+0x08], xmm0
    if (ua == 0) goto loc_0031834E;  // 003182F5 jz 0x0031834E
    c.eax = R32(c.ecx);  // 003182F7 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x90u), 0x003182FF);  // 003182F9 call [eax+0x90]
    c.ecx = R32(c.esi + 0x8u);  // 003182FF mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x8u);  // 00318302 mov eax, [esp+0x08]
    c.edx = R32(c.ecx);  // 00318306 mov edx, [ecx]
    Push(c, 0x1u);  // 00318308 push 0x01
    Push(c, c.eax);  // 0031830A push eax
    CallAt(c, R32(c.edx + 0x4Cu), 0x0031830E);  // 0031830B call [edx+0x4C]
    c.ecx = R32(c.esi + 0x8u);  // 0031830E mov ecx, [esi+0x08]
    c.edi = R32(c.ecx);  // 00318311 mov edi, [ecx]
    Push(c, 0x1u);  // 00318313 push 0x01
    Push(c, 0x3F800000u);  // 00318315 push 0x3F800000
    Push(c, 0x3F400000u);  // 0031831A push 0x3F400000
    CallAt(c, R32(c.edi + 0xA0u), 0x00318325);  // 0031831F call [edi+0xA0]
    Push(c, c.ecx);  // 00318325 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 00318326 mov ecx, [esi+0x08]
    FstpF_a3r10(c, c.esp);  // 00318329 fstp [esp]
    Push(c, 0x42480000u);  // 0031832C push 0x42480000
    CallAt(c, R32(c.edi + 0x50u), 0x00318334);  // 00318331 call [edi+0x50]
    c.edi = Pop(c);  // 00318334 pop edi
    c.esp = c.esp + 0x10u;  // 00318335 add esp, 0x10
    return Ret(c);  // 00318338 ret
loc_00318339:
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 00318339 movss xmm0, dword ptr [esp+0x04]
    W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 0031833F movss [esi+0x38], xmm0
    W32(c.esi + 0x34u, c.xmm[3].u[0]);  // 00318344 movss [esi+0x34], xmm3
    c.edi = Pop(c);  // 00318349 pop edi
    c.esp = c.esp + 0x10u;  // 0031834A add esp, 0x10
    return Ret(c);  // 0031834D ret
loc_0031834E:
    c.eax = R32(c.esp + 0x8u);  // 0031834E mov eax, [esp+0x08]
    c.edx = R32(c.ecx);  // 00318352 mov edx, [ecx]
    Push(c, 0x1u);  // 00318354 push 0x01
    Push(c, c.eax);  // 00318356 push eax
    CallAt(c, R32(c.edx + 0x4Cu), 0x0031835A);  // 00318357 call [edx+0x4C]
    c.edi = Pop(c);  // 0031835A pop edi
    c.esp = c.esp + 0x10u;  // 0031835B add esp, 0x10
    return Ret(c);  // 0031835E ret
loc_0031835F:
    W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 0031835F movss [esi+0x38], xmm0
    c.xmm[0] = X86Xmm{};  // 00318364 xorps xmm0, xmm0
    W32(0x98AD14u, c.eax);  // 00318367 mov [0x0098AD14], eax
    W32(c.esi + 0x34u, c.xmm[0].u[0]);  // 0031836C movss [esi+0x34], xmm0
    c.edi = Pop(c);  // 00318371 pop edi
    c.esp = c.esp + 0x10u;  // 00318372 add esp, 0x10
    return Ret(c);  // 00318375 ret
}

// HudManager_Create (0031A020): creates the HUD manager
void HudManager_Create(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0031A020 push ebx
    Push(c, 0x13DCu);  // 0031A021 push 0x13DC
    W32(c.esi, 0x82A5D8u);  // 0031A026 mov dword ptr [esi], 0x82A5D8
    CallAt(c, 0x00042C10, 0x0031A031);  // 0031A02C call 0x00042C10
    c.ebx = 0u;  // 0031A031 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 0031A033 add esp, 0x04
    if (c.eax != c.ebx) {  // 0031A038 jz 0x0031A043
        c.edx = c.eax;  // 0031A03A mov edx, eax
        CallAt(c, 0x00318400, 0x0031A041);  // 0031A03C call 0x00318400
        goto loc_0031A045;  // 0031A041 jmp 0x0031A045
    }
    c.eax = 0u;  // 0031A043 xor eax, eax
loc_0031A045:
    Push(c, c.ebp);  // 0031A045 push ebp
    Push(c, 0x34u);  // 0031A046 push 0x34
    W32(c.esi + 0x4u, c.eax);  // 0031A048 mov [esi+0x04], eax
    CallAt(c, 0x00042C10, 0x0031A050);  // 0031A04B call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0031A050 add esp, 0x04
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0031A053 or ebp, 0xFFFFFFFF
    if (c.eax != c.ebx) {  // 0031A058 jz 0x0031A084
        W8(c.eax + 0x4u, uint8_t(0x1u));  // 0031A05A mov byte ptr [eax+0x04], 0x01
        W32(c.eax, 0x82A5A0u);  // 0031A05E mov dword ptr [eax], 0x82A5A0
        W32(c.eax + 0x8u, c.ebx);  // 0031A064 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.ebx);  // 0031A067 mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.ebx);  // 0031A06A mov [eax+0x10], ebx
        W32(c.eax + 0x14u, c.ebx);  // 0031A06D mov [eax+0x14], ebx
        W32(c.eax + 0x18u, c.ebx);  // 0031A070 mov [eax+0x18], ebx
        W32(c.eax + 0x1Cu, c.ebx);  // 0031A073 mov [eax+0x1C], ebx
        W32(c.eax + 0x20u, c.ebx);  // 0031A076 mov [eax+0x20], ebx
        W32(c.eax + 0x24u, c.ebx);  // 0031A079 mov [eax+0x24], ebx
        W32(c.eax + 0x28u, c.ebp);  // 0031A07C mov [eax+0x28], ebp
        W32(c.eax + 0x2Cu, c.ebp);  // 0031A07F mov [eax+0x2C], ebp
        goto loc_0031A086;  // 0031A082 jmp 0x0031A086
    }
    c.eax = 0u;  // 0031A084 xor eax, eax
loc_0031A086:
    Push(c, 0x24u);  // 0031A086 push 0x24
    W32(c.esi + 0x8u, c.eax);  // 0031A088 mov [esi+0x08], eax
    CallAt(c, 0x00042C10, 0x0031A090);  // 0031A08B call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0031A090 add esp, 0x04
    if (c.eax != c.ebx) {  // 0031A095 jz 0x0031A0BF
        c.xmm[0] = X86Xmm{};  // 0031A097 xorps xmm0, xmm0
        W8(c.eax + 0x4u, uint8_t(0x1u));  // 0031A09A mov byte ptr [eax+0x04], 0x01
        W32(c.eax, 0x8290A8u);  // 0031A09E mov dword ptr [eax], 0x8290A8
        W32(c.eax + 0x8u, c.ebx);  // 0031A0A4 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.ebx);  // 0031A0A7 mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.ebx);  // 0031A0AA mov [eax+0x10], ebx
        W32(c.eax + 0x14u, c.ebx);  // 0031A0AD mov [eax+0x14], ebx
        W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 0031A0B0 movss [eax+0x1C], xmm0
        W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 0031A0B5 movss [eax+0x18], xmm0
        W8(c.eax + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0031A0BA mov byte ptr [eax+0x20], bl
        goto loc_0031A0C1;  // 0031A0BD jmp 0x0031A0C1
    }
    c.eax = 0u;  // 0031A0BF xor eax, eax
loc_0031A0C1:
    Push(c, 0x20u);  // 0031A0C1 push 0x20
    W32(c.esi + 0xCu, c.eax);  // 0031A0C3 mov [esi+0x0C], eax
    CallAt(c, 0x00042C10, 0x0031A0CB);  // 0031A0C6 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0031A0CB add esp, 0x04
    if (c.eax != c.ebx) {  // 0031A0D0 jz 0x0031A0E7
        W8(c.eax + 0x4u, uint8_t(0x1u));  // 0031A0D2 mov byte ptr [eax+0x04], 0x01
        W32(c.eax, 0x828DDCu);  // 0031A0D6 mov dword ptr [eax], 0x828DDC
        W32(c.eax + 0x8u, c.ebx);  // 0031A0DC mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.ebx);  // 0031A0DF mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.ebx);  // 0031A0E2 mov [eax+0x10], ebx
        goto loc_0031A0E9;  // 0031A0E5 jmp 0x0031A0E9
    }
    c.eax = 0u;  // 0031A0E7 xor eax, eax
loc_0031A0E9:
    Push(c, c.edi);  // 0031A0E9 push edi
    Push(c, 0x18u);  // 0031A0EA push 0x18
    W32(c.esi + 0x10u, c.eax);  // 0031A0EC mov [esi+0x10], eax
    CallAt(c, 0x00042C10, 0x0031A0F4);  // 0031A0EF call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0031A0F4 add esp, 0x04
    if (c.eax != c.ebx) {  // 0031A0F9 jz 0x0031A104
        c.edi = c.eax;  // 0031A0FB mov edi, eax
        CallAt(c, 0x00318BF0, 0x0031A102);  // 0031A0FD call 0x00318BF0
        goto loc_0031A106;  // 0031A102 jmp 0x0031A106
    }
    c.eax = 0u;  // 0031A104 xor eax, eax
loc_0031A106:
    Push(c, 0x20u);  // 0031A106 push 0x20
    W32(c.esi + 0x14u, c.eax);  // 0031A108 mov [esi+0x14], eax
    CallAt(c, 0x00042C10, 0x0031A110);  // 0031A10B call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0031A110 add esp, 0x04
    if (c.eax != c.ebx) {  // 0031A115 jz 0x0031A12F
        W8(c.eax + 0x4u, uint8_t(0x1u));  // 0031A117 mov byte ptr [eax+0x04], 0x01
        W32(c.eax, 0x8287E4u);  // 0031A11B mov dword ptr [eax], 0x8287E4
        W32(c.eax + 0x8u, c.ebx);  // 0031A121 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.ebx);  // 0031A124 mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.ebx);  // 0031A127 mov [eax+0x10], ebx
        W32(c.eax + 0x1Cu, c.ebx);  // 0031A12A mov [eax+0x1C], ebx
        goto loc_0031A131;  // 0031A12D jmp 0x0031A131
    }
    c.eax = 0u;  // 0031A12F xor eax, eax
loc_0031A131:
    Push(c, 0x30u);  // 0031A131 push 0x30
    W32(c.esi + 0x30u, c.eax);  // 0031A133 mov [esi+0x30], eax
    CallAt(c, 0x00042C10, 0x0031A13B);  // 0031A136 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0031A13B add esp, 0x04
    if (c.eax != c.ebx) {  // 0031A140 jz 0x0031A17E
        LoadSS(c, 0, R32(0x83EB34u));  // 0031A142 movss xmm0, dword ptr [0x0083EB34]
        W8(c.eax + 0x4u, uint8_t(0x1u));  // 0031A14A mov byte ptr [eax+0x04], 0x01
        W32(c.eax, 0x82A5BCu);  // 0031A14E mov dword ptr [eax], 0x82A5BC
        W32(c.eax + 0x8u, c.ebx);  // 0031A154 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.ebx);  // 0031A157 mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.ebx);  // 0031A15A mov [eax+0x10], ebx
        W32(c.eax + 0x14u, c.ebx);  // 0031A15D mov [eax+0x14], ebx
        W32(c.eax + 0x18u, c.ebx);  // 0031A160 mov [eax+0x18], ebx
        W32(c.eax + 0x1Cu, c.ebx);  // 0031A163 mov [eax+0x1C], ebx
        W32(c.eax + 0x20u, c.ebx);  // 0031A166 mov [eax+0x20], ebx
        W32(c.eax + 0x24u, c.xmm[0].u[0]);  // 0031A169 movss [eax+0x24], xmm0
        W32(c.eax + 0x28u, c.xmm[0].u[0]);  // 0031A16E movss [eax+0x28], xmm0
        SetLow8(c.ecx, uint32_t(R8(0x8DCE69u)));  // 0031A173 mov cl, byte ptr [0x008DCE69]
        W8(c.eax + 0x2Cu, uint8_t((c.ecx & 0xFF)));  // 0031A179 mov byte ptr [eax+0x2C], cl
        goto loc_0031A180;  // 0031A17C jmp 0x0031A180
    }
    c.eax = 0u;  // 0031A17E xor eax, eax
loc_0031A180:
    Push(c, 0x228u);  // 0031A180 push 0x228
    W32(c.esi + 0x34u, c.eax);  // 0031A185 mov [esi+0x34], eax
    CallAt(c, 0x00042C10, 0x0031A18D);  // 0031A188 call 0x00042C10
    c.edx = c.eax;  // 0031A18D mov edx, eax
    c.esp = c.esp + 0x4u;  // 0031A18F add esp, 0x04
    if (c.edx != c.ebx) {  // 0031A194 jz 0x0031A1D0
        c.edi = c.edx + 0x8u;  // 0031A196 lea edi, [edx+0x08]
        c.ecx = 0x84u;  // 0031A199 mov ecx, 0x84
        c.eax = 0u;  // 0031A19E xor eax, eax
        W8(c.edx + 0x4u, uint8_t(0x1u));  // 0031A1A0 mov byte ptr [edx+0x04], 0x01
        W32(c.edx, 0x829D0Cu);  // 0031A1A4 mov dword ptr [edx], 0x829D0C
        x86_rep_stos(c, kernel::g_base, 4);  // 0031A1AA rep stosd
        W32(c.edx + 0x218u, c.ebx);  // 0031A1AC mov [edx+0x218], ebx
        W32(c.edx + 0x21Cu, c.ebp);  // 0031A1B2 mov [edx+0x21C], ebp
        W32(c.edx + 0x220u, 0xFFFFFFFEu);  // 0031A1B8 mov dword ptr [edx+0x220], 0xFFFFFFFE
        W8(c.edx + 0x224u, uint8_t((c.ebx & 0xFF)));  // 0031A1C2 mov byte ptr [edx+0x224], bl
        W8(c.edx + 0x225u, uint8_t((c.ebx & 0xFF)));  // 0031A1C8 mov byte ptr [edx+0x225], bl
        goto loc_0031A1D2;  // 0031A1CE jmp 0x0031A1D2
    }
    c.edx = 0u;  // 0031A1D0 xor edx, edx
loc_0031A1D2:
    Push(c, 0x60u);  // 0031A1D2 push 0x60
    W32(c.esi + 0x18u, c.edx);  // 0031A1D4 mov [esi+0x18], edx
    CallAt(c, 0x00042C10, 0x0031A1DC);  // 0031A1D7 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0031A1DC add esp, 0x04
    ua = c.eax; ub = c.ebx;
    c.edi = Pop(c);  // 0031A1E1 pop edi
    if (ua != ub) {  // 0031A1E2 jz 0x0031A23E
        c.xmm[0] = X86Xmm{};  // 0031A1E4 xorps xmm0, xmm0
        W8(c.eax + 0x4u, uint8_t(0x1u));  // 0031A1E7 mov byte ptr [eax+0x04], 0x01
        W32(c.eax, 0x82908Cu);  // 0031A1EB mov dword ptr [eax], 0x82908C
        W32(c.eax + 0x30u, c.ebx);  // 0031A1F1 mov [eax+0x30], ebx
        W32(c.eax + 0x8u, c.ebx);  // 0031A1F4 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.ebx);  // 0031A1F7 mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.ebx);  // 0031A1FA mov [eax+0x10], ebx
        W32(c.eax + 0x14u, c.ebx);  // 0031A1FD mov [eax+0x14], ebx
        W32(c.eax + 0x18u, c.ebx);  // 0031A200 mov [eax+0x18], ebx
        W32(c.eax + 0x1Cu, c.ebx);  // 0031A203 mov [eax+0x1C], ebx
        W32(c.eax + 0x20u, c.ebx);  // 0031A206 mov [eax+0x20], ebx
        W32(c.eax + 0x24u, c.ebx);  // 0031A209 mov [eax+0x24], ebx
        W32(c.eax + 0x28u, c.ebx);  // 0031A20C mov [eax+0x28], ebx
        W32(c.eax + 0x2Cu, c.ebx);  // 0031A20F mov [eax+0x2C], ebx
        W32(c.eax + 0x34u, c.ebx);  // 0031A212 mov [eax+0x34], ebx
        W32(c.eax + 0x38u, c.ebx);  // 0031A215 mov [eax+0x38], ebx
        W32(c.eax + 0x3Cu, c.ebx);  // 0031A218 mov [eax+0x3C], ebx
        W32(c.eax + 0x48u, c.xmm[0].u[0]);  // 0031A21B movss [eax+0x48], xmm0
        W32(c.eax + 0x4Cu, c.xmm[0].u[0]);  // 0031A220 movss [eax+0x4C], xmm0
        W32(c.eax + 0x50u, c.xmm[0].u[0]);  // 0031A225 movss [eax+0x50], xmm0
        W32(c.eax + 0x54u, c.xmm[0].u[0]);  // 0031A22A movss [eax+0x54], xmm0
        W32(c.eax + 0x58u, c.xmm[0].u[0]);  // 0031A22F movss [eax+0x58], xmm0
        W32(c.eax + 0x5Cu, c.xmm[0].u[0]);  // 0031A234 movss [eax+0x5C], xmm0
        W32(c.eax + 0x44u, c.ebp);  // 0031A239 mov [eax+0x44], ebp
        goto loc_0031A240;  // 0031A23C jmp 0x0031A240
    }
    c.eax = 0u;  // 0031A23E xor eax, eax
loc_0031A240:
    Push(c, 0x1Cu);  // 0031A240 push 0x1C
    W32(c.esi + 0x1Cu, c.eax);  // 0031A242 mov [esi+0x1C], eax
    CallAt(c, 0x00042C10, 0x0031A24A);  // 0031A245 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0031A24A add esp, 0x04
    ua = c.eax; ub = c.ebx;
    c.ebp = Pop(c);  // 0031A24F pop ebp
    if (ua != ub) {  // 0031A250 jz 0x0031A26D
        W8(c.eax + 0x4u, uint8_t(0x1u));  // 0031A252 mov byte ptr [eax+0x04], 0x01
        W32(c.eax, 0x828800u);  // 0031A256 mov dword ptr [eax], 0x828800
        W32(c.eax + 0x8u, c.ebx);  // 0031A25C mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.ebx);  // 0031A25F mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.ebx);  // 0031A262 mov [eax+0x10], ebx
        W8(c.eax + 0x14u, uint8_t((c.ebx & 0xFF)));  // 0031A265 mov byte ptr [eax+0x14], bl
        W32(c.eax + 0x18u, c.ebx);  // 0031A268 mov [eax+0x18], ebx
        goto loc_0031A26F;  // 0031A26B jmp 0x0031A26F
    }
    c.eax = 0u;  // 0031A26D xor eax, eax
loc_0031A26F:
    Push(c, 0xF0u);  // 0031A26F push 0xF0
    W32(c.esi + 0x20u, c.eax);  // 0031A274 mov [esi+0x20], eax
    CallAt(c, 0x00042C10, 0x0031A27C);  // 0031A277 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0031A27C add esp, 0x04
    if (c.eax != c.ebx) {  // 0031A281 jz 0x0031A28A
        CallAt(c, 0x00317BD0, 0x0031A288);  // 0031A283 call 0x00317BD0
        goto loc_0031A28C;  // 0031A288 jmp 0x0031A28C
    }
    c.eax = 0u;  // 0031A28A xor eax, eax
loc_0031A28C:
    Push(c, 0x1Cu);  // 0031A28C push 0x1C
    W32(c.esi + 0x24u, c.eax);  // 0031A28E mov [esi+0x24], eax
    CallAt(c, 0x00042C10, 0x0031A296);  // 0031A291 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0031A296 add esp, 0x04
    if (c.eax != c.ebx) {  // 0031A29B jz 0x0031A2C6
        LoadSS(c, 0, R32(0x83EB34u));  // 0031A29D movss xmm0, dword ptr [0x0083EB34]
        W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 0031A2A5 movss [eax+0x18], xmm0
        c.xmm[0] = X86Xmm{};  // 0031A2AA xorps xmm0, xmm0
        W32(c.eax, 0x8299D4u);  // 0031A2AD mov dword ptr [eax], 0x8299D4
        W32(c.eax + 0x8u, c.ebx);  // 0031A2B3 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.ebx);  // 0031A2B6 mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.ebx);  // 0031A2B9 mov [eax+0x10], ebx
        W8(c.eax + 0x4u, uint8_t((c.ebx & 0xFF)));  // 0031A2BC mov byte ptr [eax+0x04], bl
        W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 0031A2BF movss [eax+0x14], xmm0
        goto loc_0031A2C8;  // 0031A2C4 jmp 0x0031A2C8
    }
    c.eax = 0u;  // 0031A2C6 xor eax, eax
loc_0031A2C8:
    Push(c, 0x14u);  // 0031A2C8 push 0x14
    W32(c.esi + 0x28u, c.eax);  // 0031A2CA mov [esi+0x28], eax
    CallAt(c, 0x00042C10, 0x0031A2D2);  // 0031A2CD call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0031A2D2 add esp, 0x04
    if (c.eax != c.ebx) {  // 0031A2D7 jz 0x0031A2EE
        W32(c.eax, 0x829664u);  // 0031A2D9 mov dword ptr [eax], 0x829664
        W32(c.eax + 0x8u, c.ebx);  // 0031A2DF mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.ebx);  // 0031A2E2 mov [eax+0x0C], ebx
        W8(c.eax + 0x4u, uint8_t((c.ebx & 0xFF)));  // 0031A2E5 mov byte ptr [eax+0x04], bl
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 0031A2E8 mov byte ptr [eax+0x10], 0x01
        goto loc_0031A2F0;  // 0031A2EC jmp 0x0031A2F0
    }
    c.eax = 0u;  // 0031A2EE xor eax, eax
loc_0031A2F0:
    Push(c, 0x10u);  // 0031A2F0 push 0x10
    W32(c.esi + 0x2Cu, c.eax);  // 0031A2F2 mov [esi+0x2C], eax
    CallAt(c, 0x00042C10, 0x0031A2FA);  // 0031A2F5 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0031A2FA add esp, 0x04
    if (c.eax != c.ebx) {  // 0031A2FF jz 0x0031A312
        W32(c.eax, 0x829164u);  // 0031A301 mov dword ptr [eax], 0x829164
        W32(c.eax + 0x8u, c.ebx);  // 0031A307 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.ebx);  // 0031A30A mov [eax+0x0C], ebx
        W8(c.eax + 0x4u, uint8_t((c.ebx & 0xFF)));  // 0031A30D mov byte ptr [eax+0x04], bl
        goto loc_0031A314;  // 0031A310 jmp 0x0031A314
    }
    c.eax = 0u;  // 0031A312 xor eax, eax
loc_0031A314:
    Push(c, 0x48u);  // 0031A314 push 0x48
    W32(c.esi + 0x38u, c.eax);  // 0031A316 mov [esi+0x38], eax
    CallAt(c, 0x00042C10, 0x0031A31E);  // 0031A319 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0031A31E add esp, 0x04
    if (c.eax != c.ebx) {  // 0031A323 jz 0x0031A33C
        W32(c.eax, 0x82A6ECu);  // 0031A325 mov dword ptr [eax], 0x82A6EC
        W32(c.eax + 0x8u, c.ebx);  // 0031A32B mov [eax+0x08], ebx
        W32(c.eax + 0x10u, c.ebx);  // 0031A32E mov [eax+0x10], ebx
        W32(c.eax + 0x14u, c.ebx);  // 0031A331 mov [eax+0x14], ebx
        W32(c.eax + 0xCu, c.ebx);  // 0031A334 mov [eax+0x0C], ebx
        W8(c.eax + 0x4u, uint8_t((c.ebx & 0xFF)));  // 0031A337 mov byte ptr [eax+0x04], bl
        goto loc_0031A33E;  // 0031A33A jmp 0x0031A33E
    }
    c.eax = 0u;  // 0031A33C xor eax, eax
loc_0031A33E:
    Push(c, 0x8u);  // 0031A33E push 0x08
    W32(c.esi + 0x40u, c.eax);  // 0031A340 mov [esi+0x40], eax
    W32(c.esi + 0x3Cu, c.ebx);  // 0031A343 mov [esi+0x3C], ebx
    W32(c.esi + 0x44u, c.ebx);  // 0031A346 mov [esi+0x44], ebx
    CallAt(c, 0x00042C30, 0x0031A34E);  // 0031A349 call 0x00042C30
    W32(c.esi + 0x48u, c.eax);  // 0031A34E mov [esi+0x48], eax
    Push(c, 0x8u);  // 0031A351 push 0x08
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 0031A353 mov byte ptr [eax], bl
    CallAt(c, 0x00042C30, 0x0031A35A);  // 0031A355 call 0x00042C30
    W32(c.esi + 0x4Cu, c.eax);  // 0031A35A mov [esi+0x4C], eax
    Push(c, 0x8u);  // 0031A35D push 0x08
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 0031A35F mov byte ptr [eax], bl
    CallAt(c, 0x00042C30, 0x0031A366);  // 0031A361 call 0x00042C30
    LoadSS(c, 0, R32(0x83EB34u));  // 0031A366 movss xmm0, dword ptr [0x0083EB34]
    W32(c.esi + 0x50u, c.eax);  // 0031A36E mov [esi+0x50], eax
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 0031A371 mov byte ptr [eax], bl
    c.esp = c.esp + 0xCu;  // 0031A373 add esp, 0x0C
    W8(c.esi + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0031A376 mov byte ptr [esi+0x54], bl
    W32(c.esi + 0x58u, c.ebx);  // 0031A379 mov [esi+0x58], ebx
    W32(c.esi + 0x5Cu, c.ebx);  // 0031A37C mov [esi+0x5C], ebx
    W32(c.esi + 0x60u, c.xmm[0].u[0]);  // 0031A37F movss [esi+0x60], xmm0
    c.eax = c.esi;  // 0031A384 mov eax, esi
    c.ebx = Pop(c);  // 0031A386 pop ebx
    return Ret(c);  // 0031A387 ret
}
}  // namespace decomp

DECOMP_FUNC(003180A0) { decomp::HudCompCompass_UpdateNeedle(ctx); }
DECOMP_FUNC(0031A020) { decomp::HudManager_Create(ctx); }
