// Reference only, not compiled: the readable versions of functions of src/decomp/cgame/cg_hud.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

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

// the HUD manager's layout (this +0x5c) set to mode when it changes: 0 the default layout, 1 everything hidden, 2 the
// second layout, 3 the third (below); other modes only stored. eax: the
// mode, or the layout call's answer
uint32_t HudManager_SetLayoutMode(uint32_t self, uint32_t mode) {
    if (mode == at<uint32_t>(self, 0x5C)) return mode;
    at<uint32_t>(self, 0x5C) = mode;
    switch (mode) {
    case 0: return HudManager_LayoutDefault(self);
    case 1: return HudManager_HideAll(self);
    case 2: return HudManager_Layout2(self);
    case 3: {
        // the game's code at 0x003246c0 (reached only by this jump, so not a function of its own): the default layout,
        // then the components +0x08, +0x0c, +0x30, +0x34 hidden and +0x28, +0x2c, +0x38 shown
        HudManager_LayoutDefault(self);
        uint32_t r = 0, i = 0;
        for (const ShowEntry& e : {ShowEntry{0x08, 0}, {0x0C, 0}, {0x28, 1}, {0x2C, 1}, {0x30, 0}, {0x34, 0}, {0x38, 1}}) {
            const uint32_t comp = at<uint32_t>(self, e.offset);
            const uint32_t vtable = at<uint32_t>(comp, 0);  // the game loads it into eax and edx in turn
            r = ShowCall(comp, vtable, i++ % 2 != 0, r, e.show);
        }
        return r;
    }
    default: return mode;
    }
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
DECOMP_FUNC(003111A0) {
    decomp::HudCompCompass_UpdateMarkerPulse(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// this in ecx, one stack argument (unused) that the callee removes
DECOMP_FUNC(003116F0) {
    decomp::HudCompStance_Update(ctx.ecx);
    ctx.esp += 4 + 4;
}

// this in ecx, the mode in eax
DECOMP_FUNC(0032CE80) {
    ctx.eax = decomp::HudManager_SetLayoutMode(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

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

// HudCompAmmo_Setup (thiscall; the HUD panel on the stack, ret 4): the "hudammo" picture of the panel's pictures
// (0x321650, the panel in eax) kept at +8; the "clipammo" and "totalammo" texts (0x3215c0, the name in ebx) at +0xc
// and +0x10, each coloured 0xffb8b89b (+0x90) and scaled 0.6 (+0x60). The colour and the scale are built in the
// argument's own slot, as the game's code does; eax the last call's
uint32_t HudCompAmmo_Setup(uint32_t comp, uint32_t panel) {
    X86Context& c = *t_ctx;
    const uint32_t slot = c.esp + 4;
    Frame frame({c.ebx, c.esi, c.edi});
    at<uint32_t>(comp, 8) = CallRegs(0x00321650, {{&X86Context::eax, panel}}, {0x0082DEF4});  // "hudammo"
    const uint32_t clip = CallReg(&X86Context::ebx, 0x0082DEE8, 0x003215C0, {panel});    // "clipammo"
    kernel::W32(slot, 0xFFB8B89B);
    at<uint32_t>(comp, 0xC) = clip;
    VCall(clip, 0x90, {0xFFB8B89B});
    VCall(at<uint32_t>(comp, 0xC), 0x60, {0x3F19999A});
    const uint32_t total = CallReg(&X86Context::ebx, 0x0082DEDC, 0x003215C0, {panel});  // "totalammo"
    kernel::W32(slot, 0xFFB8B89B);
    at<uint32_t>(comp, 0x10) = total;
    VCall(total, 0x90, {0xFFB8B89B});
    kernel::W32(slot, 0x3F19999A);
    return VCall(at<uint32_t>(comp, 0x10), 0x60, {0x3F19999A});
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

// the component in ecx; the panel on the stack (ret 4)
DECOMP_FUNC(003244C0) {
    ctx.eax = decomp::HudCompAmmo_Setup(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the component in ecx
DECOMP_FUNC(00310D60) {
    ctx.eax = decomp::HudCompBomberMap_Draw(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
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

// the component in edi
DECOMP_FUNC(00318BF0) {
    ctx.eax = decomp::HudCompWeaponName_Ctor(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

void DrawText(uint32_t element) { VCall_hud(element, 0x3C); }

// the component's own "shown" test (vtable +0x10), a byte
bool Shown(uint32_t self) { return (VCall_hud(self, 0x10) & 0xFF) != 0; }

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
        VCall_hud(Element(self, 0xC + uint32_t(i) * 8), 0x34, {word});
        VCall_hud(Element(self, 0x10 + uint32_t(i) * 8), 0x34, {(word & 0xFFFFFF00u) | (on ? 0u : 1u)});
    }
}

// the attached component (+0x3c) destroyed (its deleting destructor, vtable +0, with 1) and let go, +0x44 cleared
void HudManager_Detach(uint32_t self) {
    Pushed esi(self);
    const uint32_t component = Element(self, 0x3C);
    at<uint32_t>(self, 0x44) = 0;
    if (component != 0) VCall_hud(component, 0, {1});
    at<uint32_t>(self, 0x3C) = 0;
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

// the grenades from the panel: two pictures (0x82dec8, 0x82deb8) and the count's text (0x3215c0, ebx the name 0x82dea8)
uint32_t HudCompGrenades_Setup(uint32_t self, uint32_t panel) {
    Pushed push_ebx(t_ctx->ebx), push_esi(self), push_edi(panel);
    at<uint32_t>(self, 8) = FindPicture(panel, 0x0082DEC8);
    at<uint32_t>(self, 0xC) = FindPicture(panel, 0x0082DEB8);
    const uint32_t count = CallRegs(0x003215C0, {{&X86Context::ebx, 0x0082DEA8}}, {panel});
    at<uint32_t>(self, 0x10) = count;
    return count;
}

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

// the manager in esi, the setting on the stack (ret 4)
DECOMP_FUNC(00311800) {
    decomp::HudManager_SetWidescreen(ctx.esi, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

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
