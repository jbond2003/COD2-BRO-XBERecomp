// Reference only, not compiled: the readable versions of functions of src/decomp/game/g_vehicle.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

// the footstep scale's stance test, which comes out 1 whatever the stance (the game compares and drops the result)
uint32_t PM_FootstepStanceScale() { return 1; }

// how far the view is through its change of height (ps +0xb0 the start time, +0xb4 the height it heads for, +0xb8
// fast), by the command's time, 0 to 1 (by PM_ViewHeightLerpTime); 0 with no change under way, and for a and b (-1
// for any) that do not match the change as the branches below test it; whole: the answer fills all of xmm0
float PM_ViewHeightLerpFrac(int32_t a, int32_t b, bool* whole) {
    const uint32_t pm = Pm();
    const uint32_t ps = at<uint32_t>(pm, 0);
    const int32_t start = at<int32_t>(ps, 0xB0);
    *whole = true;
    if (start == 0) return 0.0f;
    if (a != -1 && b != -1) {
        if (b != at<int32_t>(ps, 0xB4)) return 0.0f;
        if (b == at<int32_t>(ps, 0x424)) {
            bool lerp = a == at<int32_t>(ps, 0x420) && at<uint32_t>(ps, 0xB8) == 0;
            if (!lerp) {
                if (a != at<int32_t>(ps, 0x428)) return 0.0f;
                if (at<uint32_t>(ps, 0xB8) == 0) return 0.0f;
            }
        }
    }
    const int32_t time = int32_t(PM_ViewHeightLerpTime(ps, at<int32_t>(ps, 0xB4), at<uint32_t>(ps, 0xB8)));
    const float frac = float(Wrap(at<uint32_t>(pm, 0x04) - uint32_t(start))) / float(time);
    if (0.0f > frac) return 0.0f;
    if (frac > g(0x0083EB20)) return g(0x0083EB20);
    *whole = false;
    return frac;
}

// a weapon taken from the player (BG_RemoveWeaponFromSlot): 0 when not owned; else its slot (BG_GetWeaponSlot) given
// the first owned weapon with no slot of its own when its def has +0xa0, else emptied; the weapon and its chain of
// alternates (+0x718) no longer owned; 1
uint32_t BG_RemoveWeaponFromSlot(uint32_t weapon, uint32_t ps) {
    const uint32_t bit = 1u << (weapon & 0x1F);
    const uint32_t word = uint32_t(int32_t(weapon) >> 5);
    if (!(at<uint32_t>(ps, 0x3F0 + word * 4) & bit)) return 0;
    const uint32_t def = at<uint32_t>(title_global<uint32_t>(kWeaponDefs), weapon * 4);
    const uint32_t slot = CallRegs(0x002B5400, {{&X86Context::edi, ps}}, {weapon, 1});
    if (slot) {
        uint32_t fill = 0;
        if (at<uint32_t>(def, 0xA0)) {
            for (int32_t w = 1; w <= title_global<int32_t>(0x0095F4D4); w++) {
                if (Owns(ps, uint32_t(w)) && CallRegs(0x002B5400, {{&X86Context::edi, ps}}, {uint32_t(w), 1}) == 0) {
                    fill = uint32_t(w);
                    break;
                }
            }
        }
        at<uint8_t>(ps, 0x3F8 + slot) = uint8_t(fill);
    }
    at<uint32_t>(ps, 0x3F0 + word * 4) = at<uint32_t>(ps, 0x3F0 + word * 4) & ~bit;
    uint32_t alt = at<uint32_t>(def, 0x718);
    while (alt) {
        const uint32_t a = ps + 0x3F0 + uint32_t(int32_t(alt) >> 5) * 4;
        const uint32_t abit = 1u << (alt & 0x1F);
        if (!(at<uint32_t>(a, 0) & abit)) break;
        at<uint32_t>(a, 0) = at<uint32_t>(a, 0) & ~abit;
        alt = at<uint32_t>(at<uint32_t>(title_global<uint32_t>(kWeaponDefs), alt * 4), 0x718);
    }
    return 1;
}

DECOMP_FUNC(002B5EA0) {
    ctx.eax = decomp::PM_FootstepStanceScale();
    decomp::ReturnCdecl(ctx);
}

// a in eax, b in ecx; the fraction in xmm0
DECOMP_FUNC(002B5ED0) {
    bool whole = false;
    const float frac = decomp::PM_ViewHeightLerpFrac(int32_t(ctx.eax), int32_t(ctx.ecx), &whole);
    if (whole) ctx.xmm[0] = {};
    ctx.xmm[0].f[0] = frac;
    decomp::ReturnCdecl(ctx);
}

// the weapon in eax, the player state in ecx; 1 when it was owned
DECOMP_FUNC(002B5530) {
    ctx.eax = decomp::BG_RemoveWeaponFromSlot(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// G_TestEntityPosition(ent, origin) with the game's registers at its calls: ebx the entity, esi the pusher, edi 0,
// ebp the frame, ecx as given (edx as it is: the previous callee's, or the first call's own)
uint32_t TestPosition(uint32_t ret, uint32_t ent, uint32_t pusher, uint32_t ebp, uint32_t ecx, uint32_t origin) {
    return CallScratch(ret, kTestEntityPosition,
                       {{&X86Context::eax, ent}, {&X86Context::ecx, ecx}, {&X86Context::ebx, ent},
                        {&X86Context::esi, pusher}, {&X86Context::edi, 0}, {&X86Context::ebp, ebp}},
                       {origin});
}

// the entity at its new place: ground entity (+0xc) cleared unless it is the pusher's, the origin set in the entity
// (+0x140) and its current origin (+0x20); a client (+0x23c) turns by the pusher's yaw (amove[1] as a short angle added
// to its +0x58) and takes the origin, else an actor (+0x240) turns its two yaws (+0x138, +0x14c) to the nearest short
// angle; then pushed_p moves on a record (0x14). `probe` is the shell's search, which leaves other registers than the
// first place's
uint32_t PushedTo(uint32_t ent, uint32_t pusher, uint32_t amove, uint32_t origin, bool probe) {
    X86Context& ctx = *t_ctx;
    const uint32_t ground = at<uint32_t>(ent, 0xC);
    if (probe) ctx.edx = ground;
    else ctx.ecx = ground;
    if (ground != at<uint32_t>(pusher, 0x224)) at<uint32_t>(ent, 0xC) = 0;
    const float x = at<float>(origin, 0), y = at<float>(origin, 4), z = at<float>(origin, 8);
    at<float>(ent, 0x140) = x;
    at<float>(ent, 0x144) = y;
    at<float>(ent, 0x148) = z;
    const uint32_t client = at<uint32_t>(ent, 0x23C);
    at<float>(ent, 0x20) = x;
    at<float>(ent, 0x24) = y;
    at<float>(ent, 0x28) = z;
    SetXmmLow(probe ? 1 : 0, x);
    SetXmmLow(probe ? 0 : 1, y);
    SetXmmLow(2, z);
    if (client != 0) {
        const float yaw = at<float>(amove, 4) * g(0x0083EBD8);
        SetXmmLow(3, yaw);
        const uint32_t turn = uint32_t(sse_cvtt(yaw)) & 0xFFFF;
        at<uint32_t>(client, 0x58) = at<uint32_t>(client, 0x58) + turn;
        const uint32_t p0 = at<uint32_t>(ent, 0x23C);
        at<float>(p0, 0) = x;
        const uint32_t p1 = at<uint32_t>(ent, 0x23C);
        at<float>(p1, 4) = y;
        const uint32_t p2 = at<uint32_t>(ent, 0x23C);
        at<float>(p2, 8) = z;
        if (probe) ctx.ecx = p1, ctx.edx = p2;
        else ctx.ecx = p2, ctx.edx = p0;
    } else if (const uint32_t actor = at<uint32_t>(ent, 0x240); actor != 0) {
        ctx.ecx = amove;
        const float to_short = g(0x0083EBD8), to_angle = g(0x0083EBD4);
        float v = at<float>(amove, 4) + at<float>(actor, 0x138);
        v = v * to_short;
        const uint32_t s1 = uint32_t(sse_cvtt(v)) & 0xFFFF;
        ctx.edx = s1;
        at<float>(actor, 0x138) = float(int32_t(s1)) * to_angle;
        const uint32_t same = at<uint32_t>(ent, 0x240);
        float w = at<float>(same, 0x14C) + at<float>(amove, 4);
        w = w * to_short;
        const uint32_t s2 = uint32_t(sse_cvtt(w)) & 0xFFFF;
        const float yaw = float(int32_t(s2)) * to_angle;
        at<float>(same, 0x14C) = yaw;
        SetXmmLow(0, yaw);
        SetXmmLow(1, to_short);
        SetXmmLow(2, to_angle);
    }
    title_global<uint32_t>(kPushedP) = title_global<uint32_t>(kPushedP) + 0x14;
    return 1;
}

// G_TryPushingEntity: ent moved by the pusher's move (eax) and turned about the pusher's origin by its amove (the
// transposed axes of amove, right negated). A pusher with contents flag 0x4000000 pushes only what stands on it. Where
// the entity is not blocked there it goes (PushedTo). Otherwise, while half its size (+0xf0, x87) is over 4 and over 0,
// it is tried at offsets in shells: z by -a..+a for a = 0, 4, 8, ..., x by -c..+c and y by -e..+e for c, e = 4, 8, ...
// below that half size, stepping by 2a, 2c and 2e (an offset of 0 in z tried once). No place free: 0 when the entity is
// blocked where it stands, else it loses its ground entity and stays (1, pushed_p left as it is). The frame, locals
// and calls sit where the game's do
uint32_t G_TryPushingEntity(uint32_t move, uint32_t ent, uint32_t pusher, uint32_t amove, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t ebp = entry - 4;
    const uint32_t s = ((ebp & ~15u) - 0x94) - 12;  // esp after the three pushes
    kernel::W32(ebp, ctx.ebp);
    kernel::W32(s + 8, ctx.ebx);
    kernel::W32(s + 4, ctx.esi);
    kernel::W32(s, ctx.edi);
    if (at<uint32_t>(pusher, 0x10) & 0x4000000) {
        const uint32_t ground = at<uint32_t>(ent, 0xC);
        ctx.edx = ground;
        if (ground != at<uint32_t>(pusher, 0x224)) {
            ctx.ecx = pusher;
            return 0;
        }
    }
    const uint32_t org = s + 0x20, probe = s + 0x40;
    const uint32_t fwd = s + 0x58, right = s + 0x64, up = s + 0x70, t = s + 0x7C;
    at<float>(org, 0) = at<float>(move, 0) + at<float>(ent, 0x140);
    at<float>(org, 4) = at<float>(move, 4) + at<float>(ent, 0x144);
    at<float>(org, 8) = at<float>(move, 8) + at<float>(ent, 0x148);
    {
        GameEsp game(s);
        CallScratch(0x0026709B, kAngleVectors,
                    {{&X86Context::eax, fwd}, {&X86Context::ecx, amove}, {&X86Context::ebx, ent},
                     {&X86Context::esi, up}, {&X86Context::edi, right}, {&X86Context::ebp, ebp}},
                    {amove, fwd});
    }
    for (uint32_t i = 0; i < 3; i++) at<float>(right, i * 4) = 0.0f - at<float>(right, i * 4);
    for (uint32_t i = 0; i < 3; i++) {
        at<uint32_t>(t, i * 12) = at<uint32_t>(fwd, i * 4);
        at<uint32_t>(t, i * 12 + 4) = at<uint32_t>(right, i * 4);
        at<uint32_t>(t, i * 12 + 8) = at<uint32_t>(up, i * 4);
    }
    // the offset from the pusher turned by the transposed axes, the difference added to the origin
    {
        const float ox = at<float>(org, 0), oy = at<float>(org, 4), oz = at<float>(org, 8);
        const float z = oz - at<float>(pusher, 0x148);
        const float y = oy - at<float>(pusher, 0x144);
        const float x = ox - at<float>(pusher, 0x140);
        auto m = [&](uint32_t i) { return at<float>(t, i * 4); };
        float a = x * m(0);
        float p = m(2) * z;
        a = a + p;
        p = m(1) * y;
        a = a + p;
        float b = m(5) * z;
        p = m(4) * y;
        b = b + p;
        p = m(3) * x;
        b = b + p;
        a = a - x;
        const float nx = ox + a;
        float c = m(8) * z;
        p = m(7) * y;
        c = c + p;
        b = b - y;
        at<float>(org, 4) = oy + b;
        p = m(6) * x;
        c = c + p;
        c = c - z;
        at<float>(org, 0) = nx;
        at<float>(org, 8) = oz + c;
    }
    uint32_t blocked;
    {
        GameEsp game(s);
        ctx.edx = at<uint32_t>(up, 8);  // the transpose's last word, its pointer in ecx
        blocked = TestPosition(0x002671F8, ent, pusher, ebp, t + 0x28, org);
    }
    if (blocked == 0) return PushedTo(ent, pusher, amove, org, false);

    const double four = title_global<double>(0x0083F1E0);
    const float step = g(0x0083100C), two = g(0x0083EBA8);
    auto radius = [&]() { return X87(double(at<float>(ent, 0xF0)) / title_global<double>(0x0083ED38)); };
    auto add_step = [&](float v) { return float(X87(double(v) + double(step))); };
    const double r = radius();
    at<double>(s, 0x38) = r;
    if (r > four) {
        at<float>(s, 0x18) = 0.0f;
        if (r > title_global<double>(0x0083ED20)) {
            for (float a = 0.0f;;) {
                float b = 0.0f - a;
                at<float>(s, 0x38) = b;
                if (!Below(a, b)) {
                    for (;;) {
                        float c = step;
                        at<float>(s, 0x14) = c;
                        if (radius() > four) {
                            for (;;) {
                                float d = 0.0f - c;
                                at<float>(s, 0x30) = d;
                                if (!Below(c, d)) {
                                    for (;;) {
                                        float e = step;
                                        at<float>(s, 0x1C) = e;
                                        if (radius() > four) {
                                            for (;;) {
                                                float f = 0.0f - e;
                                                at<float>(s, 0x34) = f;
                                                if (!Below(e, f)) {
                                                    at<float>(probe, 0) = at<float>(org, 0) + d;
                                                    at<float>(probe, 8) = at<float>(org, 8) + b;
                                                    for (;;) {
                                                        at<float>(probe, 4) = at<float>(org, 4) + f;
                                                        uint32_t hit;
                                                        {
                                                            GameEsp game(s);
                                                            hit = TestPosition(0x002673FC, ent, pusher, ebp, probe, probe);
                                                        }
                                                        if (hit == 0) return PushedTo(ent, pusher, amove, probe, true);
                                                        f = e * two;
                                                        f = f + at<float>(s, 0x34);
                                                        at<float>(s, 0x34) = f;
                                                        if (Below(e, f)) break;
                                                    }
                                                }
                                                e = add_step(e);
                                                at<float>(s, 0x1C) = e;
                                                if (!(radius() > double(e))) break;
                                            }
                                        }
                                        d = c * two;
                                        d = d + at<float>(s, 0x30);
                                        at<float>(s, 0x30) = d;
                                        if (Below(c, d)) break;
                                    }
                                }
                                c = add_step(c);
                                at<float>(s, 0x14) = c;
                                if (!(radius() > double(c))) break;
                            }
                        }
                        if (b == 0.0f) break;
                        b = a * two;
                        b = b + at<float>(s, 0x38);
                        at<float>(s, 0x38) = b;
                        if (Below(a, b)) break;
                    }
                }
                a = add_step(a);
                at<float>(s, 0x18) = a;
                if (!(radius() > double(a))) break;
            }
        }
    }
    uint32_t stuck;
    {
        GameEsp game(s);
        stuck = TestPosition(0x0026750F, ent, pusher, ebp, ctx.ecx, ent + 0x140);
    }
    if (stuck != 0) return 0;
    at<uint32_t>(ent, 0xC) = 0;
    return 1;
}

// the move in eax; the entity, the pusher and its amove on the stack
DECOMP_FUNC(00267020) {
    using decomp::Arg;
    ctx.eax = decomp::G_TryPushingEntity(ctx.eax, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// Vehicle_ApplyPush(self, push, 1, 0, 0) with the push {x, y, z, x} 16-byte aligned at base - 0x10, as the pain and
// die callbacks build it
void PushFromDir(uint32_t self, uint32_t dir, uint32_t base) {
    const uint32_t x = at<uint32_t>(dir, 0), y = at<uint32_t>(dir, 4), z = at<uint32_t>(dir, 8);
    title_global<uint32_t>(base - 0x10) = x;
    title_global<uint32_t>(base - 0x0C) = y;
    title_global<uint32_t>(base - 0x08) = z;
    title_global<uint32_t>(base - 0x04) = x;
    Call(0x0025A400, {self, base - 0x10, 0x3F800000, 0, 0});
}

// fmod through the game's C library (__CIfmod: x and y on the x87 stack, the result left there), as the game takes it
double CrtFmod(double x, double y) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, x);
    x87_push(ctx, y);
    Call(0x0033ACDA, {});
    const double result = X87_ST(0);
    x87_pop(ctx);
    return result;
}

// fmod(a - b, 360) as a float, into (-180, 180] by the game's compares
float AngleWrap360(float a, float b) {
    float v = float(CrtFmod(X87(double(a) - double(b)), title_global<double>(0x0083ED40)));
    if (v > g(0x0083EB60)) v = v - g(0x0083EBCC);
    if (g(0x0083EBD0) > v) v = v + g(0x0083EBCC);
    return v;
}

// how many vehicle slots are in use (+0x170)
uint32_t Vehicle_CountActive() {
    uint32_t used = 0;
    const uint32_t count = title_global<uint16_t>(kVehicleCount);
    uint32_t vehicle = title_global<uint32_t>(kVehicles);
    for (uint32_t i = 0; i < count; i++, vehicle += 0x340) {
        if (at<uint32_t>(vehicle, 0x170) != 0) used++;
    }
    return used;
}

// the index of the vehicle def named name (_stricmp) in ax, -1 when none (or no name); eax is what the game leaves
// there: its upper half from before (or the last _stricmp)
uint32_t Vehicle_FindDefIndex(uint32_t name, uint32_t eax) {
    if (name == 0 || at<uint8_t>(name, 0) == 0) return eax | 0xFFFF;
    for (int16_t i = 0; i < title_global<int16_t>(kVehicleDefCount); i = int16_t(i + 1)) {
        eax = Call(kStricmp, {name, title_global<uint32_t>(kVehicleDefs + uint32_t(int32_t(i)) * 4)});
        if (eax == 0) return uint16_t(i);
    }
    return eax | 0xFFFF;
}

// frees the vehicle defs (Z_Free) and clears their count
void Vehicle_FreeDefs() {
    for (int32_t i = 0; i < int32_t(title_global<int16_t>(kVehicleDefCount)); i++)
        Call(0x000428D0, {title_global<uint32_t>(kVehicleDefs + uint32_t(i) * 4)});
    title_global<uint16_t>(kVehicleDefCount) = 0;
}

// a new weapon def at index (0x870 bytes, zeroed) in bg_weaponDefs: its index (+0), name hash of 0x0082dfeb (+4) and
// name (+8) "", and each string field (fields of 12 bytes: +4 offset, +8 type 0) set to ""; returns it
uint32_t BG_AllocWeaponDef(uint32_t index, uint32_t fields, int32_t count) {
    uint32_t def = Call(0x00042C10, {0x870});
    if (def != 0) {
        at<uint32_t>(def, 0xAC) = 0;
        at<uint32_t>(def, 0x1B0) = 0;
        at<uint32_t>(def, 0x2B4) = 0;
        at<uint32_t>(def, 0x3B8) = 0;
    }
    for (uint32_t i = 0; i < 0x870; i += 4) at<uint32_t>(def, i) = 0;
    at<uint32_t>(title_global<uint32_t>(0x0095F4D8), index * 4) = def;
    at<uint32_t>(def, 0) = index;
    at<uint32_t>(def, 8) = kEmptyString;
    at<uint32_t>(def, 4) = CallReg(&X86Context::edx, 0x0082DFEB, 0x00292FE0, {});
    for (int32_t i = 0; i < count; i++) {
        const uint32_t field = fields + uint32_t(i) * 12;
        if (at<uint32_t>(field, 8) == 0) at<uint32_t>(def, at<uint32_t>(field, 4)) = kEmptyString;
    }
    return def;
}

// each physics vehicle (list 0x008feb70, count 0x008feb9c): its pose (16 words at +0x170) copied to its entity
// (+0x154 -> +0x160), then the entity's physics frame (0x002ddf80, eax entity)
void Vehicle_PhysicsPreFrame() {
    const uint32_t count = title_global<uint32_t>(0x008FEB9C);
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t record = title_global<uint32_t>(0x008FEB70 + i * 4);
        const uint32_t ent = at<uint32_t>(record, 0x154);
        for (uint32_t j = 0; j < 0x40; j += 4) at<uint32_t>(ent, 0x160 + j) = at<uint32_t>(record, 0x170 + j);
        CallReg(&X86Context::eax, at<uint32_t>(record, 0x154), 0x002DDF80, {});
    }
}

// whether the player can use the turret: its def (+0x24c) allows it (flag 0x10 of byte +3), it is no vehicle
// (+0x297 0), it has a use target (+0x29c), the player is in its arc (0x00254bd0, esi turret, edi player) and the
// player's client is free (+0x3c 0) with +0x60 set
bool Turret_IsUsableBy(uint32_t player, uint32_t turret) {
    const uint32_t info = at<uint32_t>(turret, 0x24C);
    if (!(at<uint8_t>(info, 3) & 0x10)) return false;
    if (at<uint8_t>(turret, 0x297) != 0) return false;
    if (info == 0) return false;
    const uint32_t target = at<uint32_t>(turret, 0x29C);
    if (target == 0) return false;
    if (CallRegs(0x00254BD0, {{&X86Context::esi, turret}, {&X86Context::edi, player}, {&X86Context::eax, target}}, {}) == 0)
        return false;
    const uint32_t client = at<uint32_t>(player, 0x23C);
    if (at<uint32_t>(client, 0x3C) != 0) return false;
    return at<uint32_t>(client, 0x60) != 0;
}

// a vehicle used by other: a client in a vehicle (+0xc0 flag 0x100000) gets out (0x00260480), else in (0x0025bb60);
// both called on the game's stack (edi pushed)
void Vehicle_Use(uint32_t self, uint32_t other) {
    const uint32_t client = at<uint32_t>(other, 0x23C);
    if (client == 0) return;
    Pushed saved(t_ctx->edi);
    if (at<uint32_t>(client, 0xC0) & 0x100000)
        CallRegs(0x00260480, {{&X86Context::eax, client}, {&X86Context::edi, other}}, {});
    else
        CallRegs(0x0025BB60, {{&X86Context::eax, self}, {&X86Context::edi, other}}, {});
}

// a turret entity's use this frame: while its user (+0x1a0) is on a turret (+0x297 1) with health (+0x350), the
// turret's frame through 0x00271b60 (ebx the turret, the user its argument); returns false when the game goes on to
// G_ClientStopUsingTurret (0x0025b3f0, a jump, the turret in eax) instead
bool Player_UpdateTurretUse(uint32_t turret) {
    const uint32_t user = HandleEnt(at<uint32_t>(turret, 0x1A0));
    if (at<uint8_t>(user, 0x297) == 1 && at<int32_t>(user, 0x350) > 0) {
        Pushed ebx(t_ctx->ebx);
        Pushed esi(t_ctx->esi);
        CallRegs(0x00271B60, {{&X86Context::ebx, turret}, {&X86Context::eax, turret}, {&X86Context::esi, user}}, {user});
        return true;
    }
    return false;
}

// runs the think of every vehicle slot's entity (+0x170 handle) that is a vehicle (+0x297 2), with 0x0095f684 set
// meanwhile; G_RunThink gets the caller's ebx pushed as its stack word, as in the game
void G_RunPlayerVehicleThinks() {
    title_global<uint32_t>(0x0095F684) = 1;
    if (title_global<uint16_t>(kVehicleCount) == 0) {
        title_global<uint32_t>(0x0095F684) = 0;
        return;
    }
    for (int32_t i = 0; i < int32_t(title_global<uint16_t>(kVehicleCount)); i++) {
        const uint32_t handle = at<uint32_t>(title_global<uint32_t>(kVehicles), uint32_t(i) * 0x340 + 0x170);
        if (handle == 0) continue;
        const uint32_t ent = HandleEnt(handle);
        if (at<uint8_t>(ent, 0x297) != 2) continue;
        CallReg(&X86Context::esi, ent, kRunThink, {t_ctx->ebx});
    }
    title_global<uint32_t>(0x0095F684) = 0;
}

// a push on a vehicle entity (+0x248): the push against its forward and right axes (from its angles +0xe0) into
// +0x1e8 / +0x1ec (normalised unless 0), +0x1f0 = 1, +0x1f4 = 0, then scaled by its def's +0x54 / +0x58 and by
// scale (kept from 0 to 1, in its argument slot, slot); +0x1f8 = the entity's +0x2fc * a3, +0x1fc = a4
void Vehicle_ApplyPush(uint32_t ent, uint32_t dir, float scale, float a3, uint32_t a4, uint32_t slot) {
    const uint32_t v = at<uint32_t>(ent, 0x248);
    if (v == 0) return;
    const uint32_t def = title_global<uint32_t>(kVehicleDefs + uint32_t(int32_t(at<int16_t>(v, 0x178))) * 4);
    if (0.0f > scale) {
        scale = 0.0f;
        title_global<float>(slot) = scale;
    } else if (scale > g(0x0083EB20)) {
        scale = g(0x0083EB20);
        title_global<float>(slot) = scale;
    }
    GuestArray<float, 9> axes({});  // forward, right, up
    const uint32_t forward = axes.addr(), right = axes.addr() + 12;
    CallRegs(0x002A2AF0, {{&X86Context::edi, right}, {&X86Context::esi, axes.addr() + 24}}, {v + 0xE0, forward});
    const float dx = at<float>(dir, 0), dy = at<float>(dir, 4), dz = at<float>(dir, 8);
    float f = dz * g(forward + 8);
    const float fy = dy * g(forward + 4);
    f = f + fy;
    const float fx = dx * g(forward);
    f = f + fx;
    at<float>(v, 0x1E8) = f;
    const float rz = dz * (0.0f - g(right + 8));
    const float ry = dy * (0.0f - g(right + 4));
    const float rx = dx * (0.0f - g(right));
    float r = rz + ry;
    r = r + rx;
    at<float>(v, 0x1EC) = 0.0f - r;
    at<float>(v, 0x1F0) = g(0x0083EB20);
    at<float>(v, 0x1F4) = 0.0f;
    const float a = at<float>(v, 0x1E8), b = at<float>(v, 0x1EC);
    const float aa = a * a;
    const float bb = b * b;
    const float sum = aa + bb;
    X86Context& ctx = *t_ctx;
    x87_push(ctx, double(sum));
    Call(0x0033ACF4, {});
    const float length = float(X87_ST(0));
    x87_pop(ctx);
    if (!(double(length) == double(g(0x0083EAFC)))) {
        const float inverse = g(0x0083EB20) / length;
        at<float>(v, 0x1E8) = at<float>(v, 0x1E8) * inverse;
        at<float>(v, 0x1EC) = inverse * at<float>(v, 0x1EC);
    }
    float push = at<float>(def, 0x54) * at<float>(v, 0x1E8);
    at<float>(v, 0x1E8) = push * scale;
    push = at<float>(def, 0x58) * at<float>(v, 0x1EC);
    at<float>(v, 0x1EC) = push * scale;
    at<float>(v, 0x1F8) = at<float>(ent, 0x2FC) * a3;
    at<uint32_t>(v, 0x1FC) = a4;
}

// a vehicle's pain: bullets and grenades push it along the damage direction (arg 5)
void Vehicle_Pain(uint32_t self, uint32_t attacker, uint32_t dir) {
    AlignedFrame frame(0x10);
    if (!PushingWeapon(attacker)) return;
    PushFromDir(self, dir, frame.base());
}

// a vehicle's death: its +0x200 cleared, its effects stopped, its driver (+0x1a0) put out (0x00260480, edi the
// driver, esi the vehicle), and bullets and grenades push the wreck along the damage direction (arg 7)
void Vehicle_Die(uint32_t self, uint32_t attacker, uint32_t dir) {
    AlignedFrame frame(0x18);
    frame.Push(t_ctx->esi);
    at<uint32_t>(at<uint32_t>(self, 0x248), 0x200) = 0;
    frame.Push(t_ctx->edi);
    CallReg(&X86Context::eax, self, 0x002511C0, {});
    const uint32_t driver = at<uint32_t>(self, 0x1A0);
    if (driver != 0)
        CallRegs(0x00260480, {{&X86Context::eax, driver & 0xFFF}, {&X86Context::edi, HandleEnt(driver)}, {&X86Context::esi, self}}, {});
    if (!PushingWeapon(attacker)) return;
    PushFromDir(self, dir, frame.base());
}

// each vehicle's collision brush model: the script_vehicle_collmap named by its def (+0x258 -> +0x48) gives the
// entity its model (+6), it is linked (0x002d87a0) and its contents set (0x800000, 0xa00000 with spawnflag 1)
void Vehicle_InitBrushModels() {
    if (title_global<uint16_t>(kVehicleCount) == 0) return;
    Pushed edi(t_ctx->edi);
    Pushed esi(t_ctx->esi);
    int16_t i = 0;
    do {
        const uint32_t handle = at<uint32_t>(title_global<uint32_t>(kVehicles), uint32_t(int32_t(i)) * 0x340 + 0x170);
        if (handle != 0) {
            const uint32_t ent = Call(0x0024C330, {handle});
            Pushed arg(handle);
            const uint32_t collmap = Call(0x0024C2C0, {at<uint32_t>(at<uint32_t>(ent, 0x258), 0x48)});
            if (collmap != 0 && at<uint16_t>(collmap, 6) != 0) {
                at<uint16_t>(ent, 6) = at<uint16_t>(collmap, 6);
                CallReg(&X86Context::eax, ent, 0x002D87A0, {});
                at<uint32_t>(ent, 0x134) = 0x800000;
                if (at<uint8_t>(ent, 0x2A0) & 1) at<uint32_t>(ent, 0x134) = 0xA00000;
            }
        }
        i = int16_t(i + 1);
    } while (int32_t(i) < int32_t(title_global<uint16_t>(kVehicleCount)));
}

// the turret's user (+0x1a0) stops using it: a client through 0x0025b3f0 (eax the turret), an actor (+0x240)
// through 0x00205ef0 (esi the actor); then the turret is free (+0x297 0, its info byte and pointer +0x24c cleared)
void G_ReleaseTurretUser(uint32_t turret) {
    const uint32_t user = HandleEnt(at<uint32_t>(turret, 0x1A0));
    if (user != 0) {
        if (at<uint32_t>(user, 0x23C) != 0) {
            CallReg(&X86Context::eax, turret, 0x0025B3F0, {});
        } else if (at<uint32_t>(user, 0x240) != 0) {
            Pushed esi(t_ctx->esi);
            CallReg(&X86Context::esi, at<uint32_t>(user, 0x240), 0x00205EF0, {});
        }
    }
    const uint32_t info = at<uint32_t>(turret, 0x24C);
    at<uint8_t>(turret, 0x297) = 0;
    at<uint8_t>(info, 0) = 0;
    at<uint32_t>(turret, 0x24C) = 0;
}

// a vehicle's turret this frame: with a turret (+0x1a4), its trigger (+0x2fc) is the player driver's attack button
// (client +0x528 bit 1, off while +0x2c has 0x4000; off without a driver); the fire delay (+0x184) counts down by
// msec and at 0 fires (0x00270560) while triggered and not overheated (+0x19c)
void Vehicle_UpdateTurret(uint32_t ent, int32_t msec) {
    Pushed ebp(t_ctx->ebp);
    Pushed esi(t_ctx->esi);
    const uint32_t v = at<uint32_t>(ent, 0x248);
    if (at<uint32_t>(v, 0x1A4) == 0) return;
    const uint32_t handle = at<uint32_t>(ent, 0x1A0);
    if (handle == 0) {
        at<uint32_t>(v, 0x2FC) = 0;
    } else if (HandleEnt(handle) == at<uint32_t>(title_global<uint32_t>(0x0095F534), 4)) {
        const uint32_t driver = CallReg(&X86Context::eax, ent + 0x1A0, 0x00013860, {});
        at<uint32_t>(v, 0x2FC) = at<uint8_t>(at<uint32_t>(driver, 0x23C), 0x528) & 2;
        if (at<uint32_t>(at<uint32_t>(driver, 0x23C), 0x2C) & 0x4000) at<uint32_t>(v, 0x2FC) = 0;
    }
    const int32_t delay = Wrap(at<uint32_t>(v, 0x184) - uint32_t(msec));
    at<int32_t>(v, 0x184) = delay;
    if (delay > 0) return;
    at<uint32_t>(v, 0x184) = 0;
    if (at<uint32_t>(v, 0x2FC) == 0 || at<uint8_t>(v, 0x19C) != 0) return;
    Call(0x00270560, {ent});
}

// a vehicle's bone controller: the body's pitch and roll (+0x280, +0x288) on tag +0x2bc, the turret's yaw (+0x294)
// on tag +0x2c0 and pitch (+0x290) on tag +0x2c4 (DObj_SetControlTagAngles 0x002de420; tags below 0 skipped), the
// angles in the game's own stack places
void Vehicle_Controller(uint32_t self) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    ctx.esp -= 0x18;
    const uint32_t body = ctx.esp, turret = ctx.esp + 0x0C;
    ctx.esp -= 8;
    title_global<uint32_t>(ctx.esp + 4) = ctx.esi;
    title_global<uint32_t>(ctx.esp) = ctx.edi;
    const uint32_t v = at<uint32_t>(self, 0x248);
    title_global<float>(body) = at<float>(v, 0x280);
    title_global<float>(body + 4) = 0.0f;
    title_global<float>(body + 8) = at<float>(v, 0x288);
    const int32_t body_tag = at<int32_t>(v, 0x2BC);
    if (body_tag >= 0) Call(0x002DE420, {self, 0x0082EEC0, body, uint32_t(body_tag), 0});
    title_global<float>(body + 4) = at<float>(v, 0x294);
    title_global<float>(body) = 0.0f;
    title_global<float>(body + 8) = 0.0f;
    title_global<float>(turret) = at<float>(v, 0x290);
    title_global<float>(turret + 4) = 0.0f;
    title_global<float>(turret + 8) = 0.0f;
    const int32_t yaw_tag = at<int32_t>(v, 0x2C0);
    if (yaw_tag >= 0) Call(0x002DE420, {self, 0x0082EEC0, body, uint32_t(yaw_tag), 0});
    const int32_t pitch_tag = at<int32_t>(v, 0x2C4);
    if (pitch_tag >= 0) Call(0x002DE420, {self, 0x0082EEC0, turret, uint32_t(pitch_tag), 0});
    ctx.esp = entry;
}

// gives the player state the weapon and its alternates (+0x718 chain, until one it has): each registered
// (G_RegisterWeapon, precache), its bit set in +0x3f0 and the weapon's own bit cleared in +0x400, the weapon into a
// free slot by its slot type (the game's jump table); false when it has it or it is a turret or class 9
bool BG_GivePlayerWeapon(uint32_t ps, uint32_t weapon) {
    const uint32_t bit = 1u << (weapon & 31);
    const uint32_t word = uint32_t(int32_t(weapon) >> 5) * 4;
    if (at<uint32_t>(ps, 0x3F0 + word) & bit) return false;
    const uint32_t def = at<uint32_t>(title_global<uint32_t>(0x0095F4D8), weapon * 4);
    const uint32_t cls = at<uint32_t>(def, 0x98);
    if (cls == 7 || cls == 9) return false;
    CallReg(&X86Context::ecx, weapon, 0x0024ACC0, {1});
    at<uint32_t>(ps, 0x3F0 + word) |= bit;
    at<uint32_t>(ps, 0x400 + word) &= ~bit;
    const uint32_t type = at<uint32_t>(def, 0x9C);
    if (type - 1 <= 5) {
        if (title_global<uint32_t>(0x002B57D0 + (type - 1) * 4) == 0x002B571C) {
            if (at<uint8_t>(ps, 0x3F9) == 0) at<uint8_t>(ps, 0x3F9) = uint8_t(weapon);
            else if (at<uint8_t>(ps, 0x3FA) == 0) at<uint8_t>(ps, 0x3FA) = uint8_t(weapon);
        } else if (at<uint8_t>(ps, 0x3F8 + type) == 0) {
            at<uint8_t>(ps, 0x3F8 + type) = uint8_t(weapon);
        }
    }
    for (uint32_t alt = at<uint32_t>(def, 0x718); alt != 0;) {
        const uint32_t alt_bit = 1u << (alt & 31);
        const uint32_t alt_word = uint32_t(int32_t(alt) >> 5) * 4;
        if (at<uint32_t>(ps, 0x3F0 + alt_word) & alt_bit) break;
        CallReg(&X86Context::ecx, alt, 0x0024ACC0, {1});
        at<uint32_t>(ps, 0x3F0 + alt_word) |= alt_bit;
        at<uint32_t>(ps, 0x400 + word) &= ~bit;
        alt = at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095F4D8), alt * 4), 0x718);
    }
    return true;
}

// a used turret's frame (0x0026ce50, then 0x00258a70 for the user): the user's client +0x464 = 1, the refire timer
// (word +4 of the turret info +0x24c) counts down by the frame time (0x008dda9c); when it runs out with the attack
// button held (client +0x594 bit 0) and the turret not overheated (info +0x7c), the heat (+0x78) and 0x0095f648
// grow by the weapon's fire time (+0x5dc) times +0x84c, the timer restarts and the turret fires (0x002712a0); eax and
// xmm0 lane 0 as the game leaves them
uint32_t Turret_UpdateFire(uint32_t turret, uint32_t user) {
    X86Context& ctx = *t_ctx;
    const uint32_t info = at<uint32_t>(turret, 0x24C);
    CallEax(0x0026CE50, turret, {user});
    CallRegs(0x00258A70, {{&X86Context::eax, user}, {&X86Context::esi, turret}}, {});
    const uint32_t def = title_global<uint32_t>(title_global<uint32_t>(0x0095F4D8) + uint32_t(at<uint8_t>(turret, 3)) * 4);
    at<uint32_t>(at<uint32_t>(user, 0x23C), 0x464) = 1;
    at<uint16_t>(info, 4) = uint16_t(at<uint16_t>(info, 4) - title_global<uint16_t>(0x008DDA9C));
    if (at<int16_t>(info, 4) > 0) return def;
    at<uint16_t>(info, 4) = 0;
    const uint32_t client = at<uint32_t>(user, 0x23C);
    if (!(at<uint8_t>(client, 0x594) & 1)) return def;
    if (at<uint8_t>(info, 0x7C) != 0) return def;
    float heat = float(at<int32_t>(def, 0x5DC));
    heat = heat * at<float>(def, 0x84C);
    heat = heat * g(0x0083EB4C);
    heat = heat + at<float>(info, 0x78);
    at<float>(info, 0x78) = heat;
    float total = float(at<int32_t>(def, 0x5DC));
    total = total * at<float>(def, 0x84C);
    total = total * g(0x0083EB88);
    total = total + title_global<float>(0x0095F648);
    title_global<float>(0x0095F648) = total;
    ctx.xmm[0].f[0] = total;
    const uint16_t time = at<uint16_t>(def, 0x5DC);
    at<uint16_t>(info, 4) = time;
    return CallRegs(0x002712A0, {{&X86Context::eax, turret}, {&X86Context::ecx, client & ~0xFFu},
                                 {&X86Context::edx, time}, {&X86Context::esi, user}, {&X86Context::edi, info},
                                 {&X86Context::ebp, user}}, {});
}

// the used turret follows its user's view: each of pitch and yaw (the client's +0x9c against the turret's +0x150)
// is kept within the turret info's limits (+0x2c min, +0x34 max) and turns from the turret's angles (+0x90) by at
// most the frame's turn (0x008ddaa0 times 0x0083ed04); the client +0x464 = 1, +0x468 = the turret's number; flag
// 0x800 of the info's +2 moves to the entity's +0x10 bit 8; when held back the user's view is set back
// (0x0024ebf0); then 0x00288df0; eax as the game leaves it
uint32_t Turret_TrackUserView(uint32_t turret, uint32_t user) {
    const uint32_t info = at<uint32_t>(turret, 0x24C);
    at<uint32_t>(at<uint32_t>(user, 0x23C), 0x464) = 1;
    at<uint32_t>(at<uint32_t>(user, 0x23C), 0x468) = at<uint32_t>(turret, 0x224);
    float rate = g(0x008DDAA0);
    rate = rate * g(0x0083ED04);
    const uint32_t client = at<uint32_t>(user, 0x23C);
    bool held = false;
    float angles[2];
    for (uint32_t i = 0; i < 2; i++) {
        float a = AngleWrap360(at<float>(client, 0x9C + i * 4), at<float>(turret, 0x150 + i * 4));
        angles[i] = a;
        const float max = at<float>(info, 0x34 + i * 4), min = at<float>(info, 0x2C + i * 4);
        if (a > max) {
            angles[i] = max;
            held = true;
        } else if (min > a) {
            angles[i] = min;
            held = true;
        }
        const float current = at<float>(turret, 0x90 + i * 4);
        const float d = AngleWrap360(angles[i], current);
        const float size = std::bit_cast<float>(Bits(d) & 0x7FFFFFFFu);
        if (size > rate) {
            held = true;
            angles[i] = d > 0.0f ? rate + current : current - rate;
        }
    }
    at<float>(turret, 0x90) = angles[0];
    at<float>(turret, 0x94) = angles[1];
    at<float>(turret, 0x98) = 0.0f;
    SetXmmScalar(0, Bits(angles[0]));
    SetXmmScalar(1, Bits(angles[1]));
    SetXmmScalar(2, 0);
    uint32_t eax = at<uint16_t>(info, 2);
    if (eax & 0x800) {
        eax &= 0xF7FF;
        at<uint16_t>(info, 2) = uint16_t(eax);
        at<uint32_t>(turret, 0x10) ^= 8;
    }
    if (held) {
        const float pitch = at<float>(turret, 0x150) + angles[0];
        const float yaw = at<float>(turret, 0x154) + angles[1];
        GuestArray<float, 3> view({pitch, yaw, 0.0f});
        SetXmmScalar(0, Bits(yaw));
        SetXmmScalar(3, Bits(pitch));
        eax = CallRegs(0x0024EBF0, {{&X86Context::eax, view.addr()}, {&X86Context::edx, user}, {&X86Context::ecx, info},
                                    {&X86Context::edi, turret}}, {});
    }
    return CallRegs(0x00288DF0, {{&X86Context::eax, eax}, {&X86Context::edx, 1}, {&X86Context::ecx, info},
                                 {&X86Context::edi, turret}}, {});
}

// Vehicle_ApproachAtRate: the value in xmm0 moved toward the goal in xmm3 by the rate (stack 0) times the frame
// time (0x008ddaa0); xmm0 left alone when the difference is within 0.001 or the step is the longer. xmm1 and xmm2
// as the game leaves them
void Vehicle_ApproachAtRate(X86Context& c) {
    const uint32_t sp = c.esp;
    X86Xmm x2{};
    X86Xmm x1 = c.xmm[0];
    x1.f[0] = x1.f[0] - c.xmm[3].f[0];
    const float diff = x1.f[0];
    at<float>(sp - 4, 0) = diff;
    if (diff > 0.0f) {
        x2.f[0] = g(0x008DDAA0);
        x2.f[0] = x2.f[0] * ArgF(c, 0);
    } else {
        x1 = X86Xmm{};
        x1.f[0] = g(0x008DDAA0);
        x1.f[0] = x1.f[0] * ArgF(c, 0);
        x2.f[0] = x2.f[0] - x1.f[0];
    }
    at<float>(sp - 8, 0) = x2.f[0];
    c.xmm[1] = x1;
    c.xmm[2] = x2;
    const double away = std::fabs(double(diff));
    if (!(away > double(g(0x0083EB88)))) return;
    if (std::fabs(double(x2.f[0])) > away) return;
    c.xmm[0] = x2;
    c.xmm[0].f[0] = x2.f[0] + c.xmm[3].f[0];
}

// Vehicle_InitWheelTags: the vehicle's eight wheel bones (+0..+0x1c) found by the names at 0x008db414 in its model
// (the entity +0x440, its model +0x22c); for each found one the model's matrix of that wheel's number (0x00237cd0,
// 12 words then 4 more) kept as a 4x4 at +0x220 + wheel * 0x40, the game's copy shifting its rows by one word
void Vehicle_InitWheelTags(uint32_t veh) {
    for (uint32_t i = 0; i < 8; i++) {
        const uint32_t model = at<uint32_t>(at<uint32_t>(veh, 0x440), 0x22C);
        at<uint32_t>(veh, i * 4) = Call(0x0023A340, {model, title_global<uint32_t>(0x008DB414 + i * 4)});
    }
    for (uint32_t i = 0; i < 8; i++) {
        if (int32_t(at<uint32_t>(veh, i * 4)) < 0) continue;
        const uint32_t m = Call(0x00237CD0, {at<uint32_t>(at<uint32_t>(veh, 0x440), 0x22C), i});
        uint32_t w[9];
        for (uint32_t k = 0; k < 9; k++) w[k] = at<uint32_t>(m, k * 4);
        const uint32_t out = veh + 0x220 + i * 0x40;
        const uint32_t rows[12] = {w[0], w[1], w[2], w[3], w[3], w[4], w[5], w[6], w[6], w[7], w[8], w[0]};
        for (uint32_t k = 0; k < 12; k++) at<uint32_t>(out, k * 4) = rows[k];
        for (uint32_t k = 0; k < 4; k++) {
            t_ctx->xmm[0].u[k] = at<uint32_t>(m, 0x24 + k * 4);  // xmm0 as the game's copy leaves it
            at<uint32_t>(out, 0x30 + k * 4) = t_ctx->xmm[0].u[k];
        }
    }
}

// Turret_UpdateTargetAngles: a turret's angles (+0x90 pitch and yaw, +0x98 the pitch offset first added in) turned
// toward the target angles at most by its speeds a frame (the frame time 0x008ddaa0): with usespeed the weapon def's
// pitch and yaw speeds (+0x828, +0x82c; the pitch speed scaled by 0x0083ec9c past the pitch 0x0083eed0, else both by
// 0x0083eb24 unless the turret's owner +0xc has a record +0x244 without +0x30), else 0x0083ef08 for both; a turret with
// both flags 0x300 in +2 turns its pitch at least at 0x0083ebcc. The pitch offset is then taken back out of the turned
// pitch, within the pitch speed. When nothing was held back by a speed the turret is notified (0x0097a834) and 1
// returned, else 0. The game keeps the last difference in the entity's argument slot (ent_slot)
uint32_t Turret_UpdateTargetAngles(uint32_t ent, uint32_t target, bool usespeed, uint32_t ent_slot) {
    X86Context& c = *t_ctx;
    if (ent == 0 || at<uint32_t>(ent, 0x24C) == 0) return 0;
    const uint32_t turret = at<uint32_t>(ent, 0x24C);
    const uint32_t angles = ent + 0x90;
    const float pitch0 = at<float>(ent, 0x90);
    float x = pitch0 + at<float>(ent, 0x98);
    at<float>(angles, 0) = x;
    uint32_t done = 1;
    float speed[2];
    if (usespeed) {
        const uint32_t def = at<uint32_t>(title_global<uint32_t>(0x0095F4D8), uint32_t(at<uint8_t>(ent, 3)) * 4);
        x = at<float>(def, 0x828);
        speed[0] = x;
        speed[1] = at<float>(def, 0x82C);
        const float pitch = std::fabs(at<float>(angles, 0));
        if (pitch > g(0x0083EED0)) {
            x = x * g(0x0083EC9C);
            speed[0] = x;
        } else {
            const uint32_t owner = at<uint32_t>(turret, 0x0C);
            const uint32_t rec = owner ? at<uint32_t>(owner, 0x244) : 0;
            if (owner == 0 || (rec != 0 && at<uint32_t>(rec, 0x30) != 0)) {
                const float k = g(0x0083EB24);
                speed[1] = speed[1] * k;
                x = x * k;
                speed[0] = x;
            }
        }
    } else {
        x = g(0x0083EF08);
        speed[1] = x;
        speed[0] = x;
    }
    const uint16_t flags = at<uint16_t>(turret, 2);
    if ((flags & 0x200) && (flags & 0x100) && g(0x0083EBCC) > x) speed[0] = g(0x0083EBCC);
    for (uint32_t i = 0; i < 2; i++) {
        const float step = speed[i] * g(0x008DDAA0);
        speed[i] = step;
        float d = AngleWrap360(at<float>(target, i * 4), at<float>(angles, i * 4));
        if (d > step) {
            d = step;
            done = 0;
        } else if (0.0f - step > d) {
            d = 0.0f - step;
            done = 0;
        }
        at<float>(angles, i * 4) = d + at<float>(angles, i * 4);
    }
    const float pitch = at<float>(angles, 0);
    at<float>(ent, 0x98) = pitch;
    float d = float(CrtFmod(X87(double(pitch) - double(pitch0)), title_global<double>(0x0083ED40)));
    title_global<float>(ent_slot) = d;
    if (d > g(0x0083EB60)) d = d - g(0x0083EBCC);
    if (g(0x0083EBD0) > d) d = d + g(0x0083EBCC);
    uint32_t result = done;
    if (d > speed[0]) {
        result = 0;
        d = speed[0];
    } else if (0.0f - speed[0] > d) {
        result = 0;
        d = 0.0f - speed[0];
    }
    const float turned = d + pitch0;
    at<float>(angles, 0) = turned;
    const float offset = at<float>(ent, 0x98) - turned;
    at<float>(ent, 0x98) = offset;
    SetXmmScalar(0, Bits(turned));
    SetXmmScalar(1, Bits(offset));
    SetXmmScalar(2, Bits(speed[0]));
    if (result) CallReg(&X86Context::esi, ent, 0x002B75C0, {title_global<uint32_t>(0x0097A834)});
    return result;
}

// Vehicle_CacheTags: the bones of a vehicle's model (+0x22c) kept in its vehicle record (+0x248): seven by fixed
// names (+0x2b0..+0x2c8, their hashes made the first time and kept at 0x0098bc28 down to 0x0098bc10 with bits of
// 0x0098bc2c; 0x0023aea0 finds each), then four by the names at 0x009886e8 (+0x2cc) and six by those at 0x009886f8
// (+0x2dc); -1 for each when there is no model. Returns the last one
uint32_t Vehicle_CacheTags(uint32_t ent) {
    const uint32_t rec = at<uint32_t>(ent, 0x248);
    static constexpr uint32_t kNames[7] = {0x00838A54, 0x00839FE0, 0x00839FD4, 0x0083A0E0, 0x00838A48, 0x00838A28, 0x0083872C};
    uint32_t made = title_global<uint32_t>(0x0098BC2C);
    for (uint32_t i = 0; i < 7; i++) {
        const uint32_t hash = 0x0098BC28 - i * 4;
        if (!(made & (1u << i))) {
            made |= 1u << i;
            title_global<uint32_t>(0x0098BC2C) = made;
            title_global<uint32_t>(hash) = CallReg(&X86Context::edx, kNames[i], 0x00292FE0, {});
        }
        const uint32_t model = at<uint32_t>(ent, 0x22C);
        at<uint32_t>(rec, 0x2B0 + i * 4) = model ? CallRegs(0x0023AEA0, {{&X86Context::eax, model}, {&X86Context::esi, title_global<uint32_t>(hash)}}, {})
                                                 : 0xFFFFFFFFu;
    }
    uint32_t last = 0;
    for (uint32_t i = 0; i < 10; i++) {
        last = uint32_t(BoneByHash(at<uint32_t>(ent, 0x22C), title_global<uint32_t>(0x009886E8 + i * 4)));
        at<uint32_t>(rec, 0x2CC + i * 4) = last;
    }
    return last;
}

// the answer in eax
DECOMP_FUNC(002FD650) {
    ctx.eax = decomp::Vehicle_CountActive();
    ctx.edx = 0;
    decomp::ReturnCdecl(ctx);
}

// the name in edi; the index in ax
DECOMP_FUNC(002487D0) {
    ctx.eax = decomp::Vehicle_FindDefIndex(ctx.edi, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00249E70) {
    decomp::Vehicle_FreeDefs();
    decomp::ReturnCdecl(ctx);
}

// the index in ebx, the fields and their count on the stack; the def in eax
DECOMP_FUNC(002B5DF0) {
    ctx.eax = decomp::BG_AllocWeaponDef(ctx.ebx, decomp::Arg(ctx, 0), int32_t(decomp::Arg(ctx, 1)));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002314C0) {
    decomp::Vehicle_PhysicsPreFrame();
    decomp::ReturnCdecl(ctx);
}

// the player in eax, the turret in ecx; the answer in eax
DECOMP_FUNC(00258A10) {
    ctx.eax = decomp::Turret_IsUsableBy(ctx.eax, ctx.ecx) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// self and other on the stack
DECOMP_FUNC(00266470) {
    decomp::Vehicle_Use(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the turret in eax; the game's jump to 0x0025b3f0 runs it in place of this function's own return
DECOMP_FUNC(00272360) {
    if (decomp::Player_UpdateTurretUse(ctx.eax)) {
        decomp::ReturnCdecl(ctx);
        return;
    }
    x86_icall(ctx, mem::Base(), 0x0025B3F0);
}

DECOMP_FUNC(0024BB70) {
    decomp::G_RunPlayerVehicleThinks();
    decomp::ReturnCdecl(ctx);
}

// ent, push, scale, a3 and a4 on the stack (scale's slot kept clamped)
DECOMP_FUNC(0025A400) {
    using decomp::Arg;
    decomp::Vehicle_ApplyPush(Arg(ctx, 0), Arg(ctx, 1), decomp::ArgF(ctx, 2), decomp::ArgF(ctx, 3), Arg(ctx, 4), ctx.esp + 12);
    decomp::ReturnCdecl(ctx);
}

// the pain callback's arguments on the stack: self, attacker, ..., the direction sixth
DECOMP_FUNC(0025B810) {
    decomp::Vehicle_Pain(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 5));
    decomp::ReturnCdecl(ctx);
}

// the die callback's arguments on the stack: self, inflictor, attacker, ..., the direction eighth
DECOMP_FUNC(00266390) {
    decomp::Vehicle_Die(decomp::Arg(ctx, 0), decomp::Arg(ctx, 2), decomp::Arg(ctx, 7));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00259D60) {
    decomp::Vehicle_InitBrushModels();
    decomp::ReturnCdecl(ctx);
}

// the turret in edi
DECOMP_FUNC(0025CC60) {
    decomp::G_ReleaseTurretUser(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the entity and msec on the stack
DECOMP_FUNC(00270F90) {
    decomp::Vehicle_UpdateTurret(decomp::Arg(ctx, 0), int32_t(decomp::Arg(ctx, 1)));
    decomp::ReturnCdecl(ctx);
}

// self on the stack
DECOMP_FUNC(0025B950) {
    decomp::Vehicle_Controller(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the weapon in eax, the player state in esi; whether it was given in eax
DECOMP_FUNC(002B5690) {
    ctx.eax = decomp::BG_GivePlayerWeapon(ctx.esi, ctx.eax) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the turret in ebx, the user on the stack
DECOMP_FUNC(00271B60) {
    ctx.eax = decomp::Turret_UpdateFire(ctx.ebx, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the turret in eax, the user on the stack
DECOMP_FUNC(0026CE50) {
    ctx.eax = decomp::Turret_TrackUserView(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the value in xmm0, the goal in xmm3; the rate and the frame time on the stack
DECOMP_FUNC(00249F00) {
    decomp::Vehicle_ApproachProportional(ctx);
    decomp::ReturnCdecl(ctx);
}

// the value in xmm0, the goal in xmm3; the rate on the stack
DECOMP_FUNC(00249F60) {
    decomp::Vehicle_ApproachAtRate(ctx);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax, the angles in ecx
DECOMP_FUNC(00249EB0) {
    decomp::Vehicle_GetBodyRock(ctx);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax
DECOMP_FUNC(00248850) {
    ctx.eax = decomp::Vehicle_HasDefType1(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00248E10) {
    ctx.eax = decomp::G_EntityWeaponRecordFlag(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax, the other in ecx
DECOMP_FUNC(00247AD0) {
    ctx.eax = decomp::G_CheckOtherClientField100(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax, the means of death on the stack
DECOMP_FUNC(00248620) {
    ctx.eax = decomp::Vehicle_TakesDamageFromMod(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the segment in edi
DECOMP_FUNC(00247D50) {
    decomp::VehPath_GetFlagBlend(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the vehicle on the stack (ret 4)
DECOMP_FUNC(00226720) {
    decomp::Vehicle_InitWheelTags(decomp::Arg(ctx, 0));
    ctx.eax = 8;
    ctx.esp += 8;
}

// the entity and the target angles on the stack, usespeed in edx
DECOMP_FUNC(0024E300) {
    ctx.eax = decomp::Turret_UpdateTargetAngles(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.edx != 0, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// the entity on the stack
DECOMP_FUNC(0024DC70) {
    ctx.eax = decomp::Vehicle_CacheTags(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_HOOKED_FUNC(002C2AA0) {
    ctx.eax = decomp::BG_InitDefaultWeapon();
    decomp::ReturnCdecl(ctx);
}

uint32_t R32_g_vehicle_input(uint32_t a) { return kernel::R32(a); }

void W32_g_vehicle_input(uint32_t a, uint32_t v) { kernel::W32(a, v); }

float F32(uint32_t a) { return kernel::G<float>(a); }

void WF32(uint32_t a, float v) { kernel::G<float>(a) = v; }

void Zero(X86Context& c, int r) { c.xmm[r] = {}; }               // xorps xmm, xmm

void Copy(X86Context& c, int d, int s) { c.xmm[d] = c.xmm[s]; }  // movaps

// the x87 registers as the game's code uses them: fld m32, fabs, fstp m32 and the compare pair
// fcomip st0, st1; fstp st0 (true when st0 is above st1, false when below, equal or unordered: the game's jbe)
double& St(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

void Fld(X86Context& c, float v) { x87_push(c, double(v)); }

void Fabs(X86Context& c) { St(c, 0) = std::fabs(St(c, 0)); }

float Fstp(X86Context& c, uint32_t addr) {
    const float v = float(St(c, 0));
    WF32(addr, v);
    x87_pop(c);
    return v;
}

bool AbovePop2(X86Context& c) {
    const bool above = St(c, 0) > St(c, 1);
    x87_pop(c);
    x87_pop(c);
    return above;
}

// the vehicle entity in eax; the command and the frame's milliseconds on the stack
DECOMP_FUNC(00254060) {
    decomp::Vehicle_PlayerInputToMove(ctx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// Vehicle_ClipAgainstEntities(self, triangles, brushes, entities, point, radius, out): the point (a sphere of radius)
// pushed out of what is around the vehicle, into out (first a copy of the point). Each listed entity (numbers from
// +0x30 of the entities list, its count at +0) still alive, not self, with collision data (+0xdc): the point is taken
// into the entity's space (G_GetEntityMatrix); a box (its +0x134 flag 0x800000) pushes it out to the radius when it is
// within the radius of the box (+0x10 .. +0x20) and below its top along the third axis (closer than 0x83eef8), a
// brush model pushes it out of each of its brushes (+0x04, 0x40 bytes each) it is below the top of
// (CM_PushPointOutOfBrush), and the result goes back to world space. Then the static brushes ({list +0x800, count
// +0x804}) below whose top the point is, and the triangles ({list +0x1000 of {model, triangle}, count +0x1004}) whose
// plane is not near flat (|normal z| up to 0x83ed28) and that the point is not behind
// (CM_PushSphereOutOfTriangle). Returns al: something pushed it. The frame (0x104 bytes, aligned) and its locals, the
// calls and their registers are the game's, as are the registers it leaves
uint32_t Vehicle_ClipAgainstEntities(uint32_t entry) {
    X86Context& ctx = *t_ctx;
    X86Xmm* x = ctx.xmm;
    // push ebp; mov ebp, esp; and esp, -16; sub esp, 0x104; push ebx; push esi; push edi
    const uint32_t frame = entry - 4;
    W32_g_vehicle_move(frame, ctx.ebp);
    ctx.ebp = frame;
    const uint32_t aligned = frame & ~15u;
    auto arg = [&](uint32_t i) { return R32_g_vehicle_move(frame + 8 + i * 4); };
    const uint32_t s = aligned - 0x110;
    W32_g_vehicle_move(s + 8, ctx.ebx);
    W32_g_vehicle_move(s + 4, ctx.esi);
    uint8_t& hit = title_global<uint8_t>(s + 0x17);
    // out = point
    {
        const uint32_t point = arg(4);
        ctx.esi = ctx.ecx = arg(6);
        uint32_t w[4];
        for (uint32_t i = 0; i < 4; i++) {
            w[i] = R32_g_vehicle_move(point + i * 4);
            W32_g_vehicle_move(ctx.ecx + i * 4, w[i]);
        }
        ctx.edx = w[2];
    }
    ctx.eax = arg(3);
    W32_g_vehicle_move(s, ctx.edi);
    hit = 0;
    W32_g_vehicle_move(s + 0x4C, 0);

    // the entities
    if (int32_t(R32_g_vehicle_move(ctx.eax)) > 0) {
        ctx.eax += 0x30;
        W32_g_vehicle_move(s + 0x18, ctx.eax);
        do {
            const bool reached = [&] {
                ctx.ecx = R32_g_vehicle_move(R32_g_vehicle_move(s + 0x18));
                ctx.eax = ctx.ecx & 0xFFF;
                if (int32_t(ctx.eax) >= 0x540) return false;
                ctx.edx = R32_g_vehicle_move(ctx.eax * 8 + kEntityHandles + 4);
                ctx.ecx >>= 12;
                if (ctx.ecx != ctx.edx) return false;  // a stale handle
                ctx.ebx = R32_g_vehicle_move(ctx.eax * 8 + kEntityHandles);
                if (ctx.ebx == 0 || ctx.ebx == arg(0)) return false;
                ctx.eax = at<uint32_t>(ctx.ebx, 0xDC);
                if (ctx.eax == 0) return false;
                // its matrix: axes at s + 0x90, 0xa0, 0xb0, origin at s + 0xc0; a copy of the axes at s + 0xe0
                const uint32_t matrix = s + 0x90;
                ctx.edx = matrix;
                GameCall(s, 0x00259E9E, kGetEntityMatrix, {ctx.ebx, matrix});
                const uint32_t out = ctx.esi;
                ctx.eax = R32_g_vehicle_move(out);
                ctx.ecx = R32_g_vehicle_move(out + 4);
                ctx.edx = R32_g_vehicle_move(out + 8);
                W32_g_vehicle_move(s + 0x50, ctx.eax);
                ctx.eax = R32_g_vehicle_move(out + 12);
                W32_g_vehicle_move(s + 0x54, ctx.ecx);
                for (uint32_t i = 0; i < 0x30; i += 4) W32_g_vehicle_move(s + 0xE0 + i, R32_g_vehicle_move(matrix + i));
                ctx.ecx = 0, ctx.esi = s + 0xC0, ctx.edi = s + 0x110;
                // the axes' columns
                x[5] = Load4(s + 0xF0);
                x[2] = Load4(s + 0xE0);
                x[4] = Load4(s + 0x100);
                const uint32_t model = ctx.edi = at<uint32_t>(ctx.ebx, 0xDC);
                x[0] = Shuf(x[2], x[5], 0x44);
                x[2] = Shuf(x[2], x[5], 0xEE);
                x[1] = x[0];
                x[0] = Shuf(x[0], x[4], 0x5D);
                x[3] = x[0];
                x[1] = Shuf(x[1], x[4], 0x08);
                W32_g_vehicle_move(s + 0x5C, ctx.eax);
                const bool box = (at<uint32_t>(ctx.ebx, 0x134) & 0x800000) != 0;
                x[2] = Shuf(x[2], x[4], 0xA8);
                x[4] = Load4(s + 0xC0);
                W32_g_vehicle_move(s + 0x58, ctx.edx);
                // the point in the entity's space (s + 0x60)
                x[0] = Sub(Load4(s + 0x50), x[4]);
                x[5] = Lane(x[0], 2);
                x[2] = Mul(x[2], x[5]);
                x[5] = Lane(x[0], 1);
                x[3] = Mul(x[3], x[5]);
                x[5] = Lane(x[0], 0);
                x[1] = Mul(x[1], x[5]);
                x[1] = Add(x[1], x[3]);
                x[0] = Add(x[1], x[2]);
                Store4(s + 0x60, x[0]);
                if (box) {
                    // below the box's top along the third axis
                    x[2] = Load4(model + 0x20);
                    x[3] = Load4(s + 0xB0);
                    x[1] = Mul(Sub(x[0], x[2]), x[3]);
                    x[1] = Sum3(x[1], ctx, 6, 5);
                    Store4(s + 0xD0, x[1]);
                    x[1] = Low(g(0x0083EEF8));
                    if (!(x[1].f[0] > F32_g_vehicle_move(s + 0xD0))) return true;
                    // the box's nearest point, within the radius (and not at the point)
                    x[1] = Load4(model + 0x10);
                    x[5] = Min(Max(x[0], x[1]), x[2]);
                    x[2] = Sub(x[0], x[5]);
                    x[1] = Mul(x[2], x[2]);
                    x[1] = Sum3(x[1], ctx, 6, 5);
                    Store4(s + 0x80, x[1]);
                    x[1] = Low(F32_g_vehicle_move(frame + 0x1C));
                    x[5] = x[1];
                    x[5].f[0] = x[5].f[0] * x[1].f[0];
                    x[1] = Low(F32_g_vehicle_move(s + 0x80));
                    if (!(x[5].f[0] > x[1].f[0])) return true;
                    if (!(x[1].f[0] > g(0x0083EB4C))) return true;
                    // pushed out along it to the radius (plus 0x83eb94)
                    x87_push(ctx, double(F32_g_vehicle_move(s + 0x80)));
                    ctx.ecx = arg(6);
                    X87_ST(0) = X87(std::sqrt(X87_ST(0)));
                    hit = 1;
                    WF32_g_vehicle_move(s + 0x1C, float(X87_ST(0)));
                    x87_push(ctx, double(F32_g_vehicle_move(frame + 0x1C)));
                    X87_ST(0) = X87(X87_ST(0) - X87_ST(1));
                    x[1] = Splat(F32_g_vehicle_move(s + 0x1C));
                    x[5] = x[1];
                    X87_ST(0) = X87(X87_ST(0) + double(g(0x0083EB94)));
                    x[2] = Div(x[2], x[5]);
                    WF32_g_vehicle_move(s + 0x1C, float(X87_ST(0)));
                    x87_pop(ctx);
                    x[1] = Splat(F32_g_vehicle_move(s + 0x1C));
                    x87_pop(ctx);
                    x[1] = Mul(x[1], x[2]);
                    x[2] = Load4(s + 0xA0);
                    x[0] = Add(x[0], x[1]);
                    // back to world space
                    x[1] = Lane(x[0], 2);
                    x[3] = Mul(x[3], x[1]);
                    x[1] = Lane(x[0], 1);
                    x[2] = Mul(x[2], x[1]);
                    x[1] = Lane(x[0], 0);
                    x[0] = Mul(Load4(s + 0x90), x[1]);
                    x[4] = Add(x[4], x[0]);
                    x[4] = Add(x[4], x[2]);
                    x[4] = Add(x[4], x[3]);
                    Store4(ctx.ecx, x[4]);
                    return true;
                }
                // a brush model: each brush it is below the top of
                ctx.eax = R32_g_vehicle_move(model);
                ctx.ebx = 0;
                W32_g_vehicle_move(s + 0x1C, 0);
                if (ctx.eax != 0) {
                    do {
                        const uint32_t brush = ctx.eax = R32_g_vehicle_move(model + 4) + ctx.ebx;
                        ctx.edx = brush + 0x20;
                        for (uint32_t i = 0; i < 16; i += 4) W32_g_vehicle_move(s + 0x30 + i, R32_g_vehicle_move(brush + 0x20 + i));
                        ctx.ecx = R32_g_vehicle_move(brush + 0x28);
                        ctx.edx = R32_g_vehicle_move(brush + 0x2C);
                        x[1] = Load4(s + 0x30);
                        ctx.ecx = brush + 0x10;
                        for (uint32_t i = 0; i < 16; i += 4) W32_g_vehicle_move(s + 0x20 + i, R32_g_vehicle_move(brush + 0x10 + i));
                        ctx.edx = R32_g_vehicle_move(brush + 0x18);
                        ctx.ecx = R32_g_vehicle_move(brush + 0x1C);
                        x[2] = Add(Load4(s + 0x20), x[1]);
                        x[1] = Mul(Sub(x[0], x[2]), Load4(s + 0xB0));
                        x[1] = Sum3(x[1], ctx, 3, 2);
                        Store4(s + 0x70, x[1]);
                        x[1] = Low(g(0x0083EEF8));
                        if (x[1].f[0] > F32_g_vehicle_move(s + 0x70)) {
                            x[2] = Low(F32_g_vehicle_move(frame + 0x1C));
                            ctx.edx = s + 0x60;
                            ctx.esi = ctx.edx;
                            GameCall(s, 0x0025A137, kPushPointOutOfBrush, {s + 0x60});
                            const uint8_t was = hit;
                            x[0] = Load4(s + 0x60);
                            x[4] = Load4(s + 0xC0);
                            ctx.ecx = (ctx.ecx & 0xFFFFFF00u) | uint8_t(was | uint8_t(ctx.eax));
                            hit = uint8_t(ctx.ecx);
                        }
                        ctx.eax = R32_g_vehicle_move(s + 0x1C) + 1;
                        ctx.ecx = R32_g_vehicle_move(model);
                        ctx.ebx += 0x40;
                        W32_g_vehicle_move(s + 0x1C, ctx.eax);
                    } while (ctx.eax < ctx.ecx);
                }
                // back to world space
                x[3] = Load4(s + 0xA0);
                ctx.eax = arg(6);
                x[2] = Lane(x[0], 2);
                x[1] = Mul(Load4(s + 0xB0), x[2]);
                x[2] = Lane(x[0], 1);
                x[3] = Mul(x[3], x[2]);
                x[2] = Lane(x[0], 0);
                x[0] = Mul(Load4(s + 0x90), x[2]);
                x[4] = Add(x[4], x[0]);
                x[4] = Add(x[4], x[3]);
                x[4] = Add(x[4], x[1]);
                Store4(ctx.eax, x[4]);
                return true;
            }();
            if (reached) ctx.esi = arg(6);
            ctx.eax = R32_g_vehicle_move(s + 0x4C) + 1;
            ctx.edi = R32_g_vehicle_move(s + 0x18) + 4;
            ctx.ecx = arg(3);
            ctx.edx = R32_g_vehicle_move(ctx.ecx);
            W32_g_vehicle_move(s + 0x4C, ctx.eax);
            W32_g_vehicle_move(s + 0x18, ctx.edi);
        } while (int32_t(ctx.eax) < int32_t(ctx.edx));
    }

    // the static brushes the point is below the top of
    ctx.ebx = arg(2);
    ctx.eax = at<uint32_t>(ctx.ebx, 0x804);
    ctx.edi = 0;
    W32_g_vehicle_move(s + 0x18, ctx.eax);
    if (int32_t(ctx.eax) > 0) {
        do {
            const uint32_t brush = ctx.eax = R32_g_vehicle_move(at<uint32_t>(ctx.ebx, 0x800) + ctx.edi * 4);
            for (uint32_t i = 0; i < 16; i += 4) W32_g_vehicle_move(s + 0x20 + i, R32_g_vehicle_move(brush + 0x20 + i));
            x[0] = Load4(s + 0x20);
            for (uint32_t i = 0; i < 16; i += 4) W32_g_vehicle_move(s + 0x30 + i, R32_g_vehicle_move(brush + 0x10 + i));
            ctx.ecx = R32_g_vehicle_move(brush + 0x18);
            ctx.edx = R32_g_vehicle_move(brush + 0x1C);
            x[1] = Add(Load4(s + 0x30), x[0]);
            x[0] = Low(at<float>(ctx.esi, 8));
            Store4(s + 0x70, x[1]);
            x[0].f[0] = x[0].f[0] - F32_g_vehicle_move(s + 0x78);
            x[1] = Low(g(0x0083EEF8));
            if (x[1].f[0] > x[0].f[0]) {
                x[2] = Low(F32_g_vehicle_move(frame + 0x1C));
                GameCall(s, 0x0025A26A, kPushPointOutOfBrush, {ctx.esi});
                if (ctx.eax & 0xFF) hit = 1;
            }
            ctx.eax = R32_g_vehicle_move(s + 0x18);
            ctx.edi++;
        } while (int32_t(ctx.edi) < int32_t(ctx.eax));
    }

    // the triangles
    ctx.eax = at<uint32_t>(arg(1), 0x1004);
    ctx.edi = 0;
    W32_g_vehicle_move(s + 0x18, ctx.eax);
    if (int32_t(ctx.eax) > 0) {
        do {
            const uint32_t pair = at<uint32_t>(arg(1), 0x1000) + ctx.edi * 8;
            const uint32_t tris = ctx.ecx = R32_g_vehicle_move(pair);
            const uint32_t tri = ctx.eax = R32_g_vehicle_move(pair + 4);
            ctx.edx = pair;
            // its plane (s + 0x50): not near flat
            const uint32_t plane = (tri << 4) + at<uint32_t>(tris, 0x44);
            W32_g_vehicle_move(s + 0x50, R32_g_vehicle_move(plane));
            W32_g_vehicle_move(s + 0x54, R32_g_vehicle_move(plane + 4));
            ctx.ebx = R32_g_vehicle_move(plane + 8);
            ctx.edx = R32_g_vehicle_move(plane + 12);
            W32_g_vehicle_move(s + 0x58, ctx.ebx);
            x87_push(ctx, double(F32_g_vehicle_move(s + 0x58)));
            X87_ST(0) = std::fabs(X87_ST(0));
            W32_g_vehicle_move(s + 0x5C, ctx.edx);
            x87_push(ctx, double(g(0x0083ED28)));
            std::swap(X87_ST(0), X87_ST(1));
            const double nz = X87_ST(0), flat = X87_ST(1);
            x87_pop(ctx);
            x87_pop(ctx);
            if (nz > flat) continue;
            // and the point not behind it
            x[1] = Load4(s + 0x50);
            x[0] = Mul(x[1], Load4(ctx.esi));
            x[2] = Lane(x[1], 3);
            x[0] = Sum3(x[0], ctx, 3, 1);
            x[0] = Add(x[0], x[2]);
            Store4(s + 0x70, x[0]);
            x[0] = X86Xmm{};
            if (0.0f > F32_g_vehicle_move(s + 0x70)) continue;
            // its corners (s + 0x60, 0x30, 0x20), six bits each
            const uint32_t corners = R32_g_vehicle_move(at<uint32_t>(tris, 0x3C) + tri * 4);
            const uint32_t verts = at<uint32_t>(tris, 0x34);
            const uint32_t v0 = ((corners & 0x3F) << 4) + verts;
            const uint32_t v1 = (((corners >> 6) & 0x3F) << 4) + verts;
            const uint32_t v2 = (((corners >> 12) & 0x3F) << 4) + verts;
            for (uint32_t i = 0; i < 16; i += 4) W32_g_vehicle_move(s + 0x60 + i, R32_g_vehicle_move(v0 + i));
            for (uint32_t i = 0; i < 16; i += 4) W32_g_vehicle_move(s + 0x30 + i, R32_g_vehicle_move(v1 + i));
            for (uint32_t i = 0; i < 16; i += 4) W32_g_vehicle_move(s + 0x20 + i, R32_g_vehicle_move(v2 + i));
            ctx.ebx = R32_g_vehicle_move(v1 + 8);
            ctx.edx = s + 0x30;
            ctx.eax = ctx.ecx = ctx.esi;
            GameCall(s, 0x0025A3CD, kPushSphereOutOfTriangle, {arg(5), s + 0x60, s + 0x30, s + 0x20, s + 0x50});
            ctx.ecx = (ctx.ecx & 0xFFFFFF00u) | uint8_t(hit | uint8_t(ctx.eax));
            hit = uint8_t(ctx.ecx);
        } while ((ctx.eax = R32_g_vehicle_move(s + 0x18), int32_t(++ctx.edi) < int32_t(ctx.eax)));
    }

    ctx.eax = (ctx.eax & 0xFFFFFF00u) | hit;
    ctx.edi = R32_g_vehicle_move(s);
    ctx.esi = R32_g_vehicle_move(s + 4);
    ctx.ebx = R32_g_vehicle_move(s + 8);
    ctx.ebp = R32_g_vehicle_move(frame);
    ctx.esp = entry;
    return ctx.eax & 0xFF;
}

// Vehicle_SlideMove(ent in ebx, msec, move, force): the vehicle slot's (ent +0x248) position (+0xc0) moved by its
// velocity (+0x100) over msec when move is set, then kept off the entities within 200 units (gathered into two lists
// in the frame, the static clip list at 0x98e960). Three probes go out from the position along the vehicle's axes (the
// tag matrix of its +0x2bc: forward plus side, side minus forward, side), each as long as the def's (+0x70 scaled less
// +0x68; the last scaled again); the next one starts where a probe stopped, pulled back along it by its length (plus
// one after a hit), and a hit starts the probes over from the second; at most three hits. With move set the new
// position is kept when fewer than three probes hit (or force is set) and its height changed by less than 0x83f01c;
// after a hit a vehicle faster than 0x83ec84 whose +0x304 time is over a second old takes a push (Vehicle_ApplyPush)
// along the last hit's normal, as strong as its speed less 0x83eb5c over 0x83ed04, times one less the velocity's
// direction along that normal (clamped to 0..1), kept in +0x334 with +0x330 set. Returns the hits. The frame (an
// aligned 0x1908 bytes), its locals, the calls and their registers sit where the game's do: the clip keeps pointers
// into the frame
uint32_t Vehicle_SlideMove(uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t ent = ctx.ebx;
    // push ebp; mov ebp, esp; and esp, -16; _chkstk(0x1908); push esi; push edi
    const uint32_t frame = entry - 4;
    W32_g_vehicle_move(frame, ctx.ebp);
    ctx.ebp = frame;
    const uint32_t aligned = frame & ~15u;
    W32_g_vehicle_move(aligned - 4, 0x0025BD20);
    W32_g_vehicle_move(aligned - 8, ctx.ecx);
    const uint32_t s = aligned - 0x1908 - 8;
    W32_g_vehicle_move(s + 4, 0x0025BD20);
    auto arg = [&](uint32_t i) { return R32_g_vehicle_move(frame + 8 + i * 4); };

    const uint32_t veh = at<uint32_t>(ent, 0x248);
    const float dt = float(int32_t(arg(0)));
    ctx.xmm[0].f[0] = dt;
    const float seconds = dt * g(0x0083EB4C);
    ctx.xmm[0].f[0] = seconds;
    W32_g_vehicle_move(s + 0x18, veh);
    const uint32_t pos = veh + 0xC0;
    const uint32_t def = R32_g_vehicle_move(uint32_t(int32_t(at<int16_t>(veh, 0x178))) * 4 + kVehicleDefs);
    W32_g_vehicle_move(s + 4, ctx.esi);
    W32_g_vehicle_move(s, ctx.edi);
    ctx.esi = def;
    // the start: the position, moved by the velocity over msec
    const uint32_t start = s + 0x40;
    if (arg(1) != 0) {
        float v = at<float>(pos, 0x40) * seconds;
        v = v + at<float>(pos, 0);
        WF32_g_vehicle_move(start, v);
        v = at<float>(pos, 0x44) * seconds;
        v = v + at<float>(pos, 4);
        WF32_g_vehicle_move(start + 4, v);
        v = at<float>(pos, 0x48) * seconds;
        v = v + at<float>(pos, 8);
        WF32_g_vehicle_move(start + 8, v);
        ctx.xmm[1] = Low(v);
    } else {
        W32_g_vehicle_move(start, R32_g_vehicle_move(pos));
        W32_g_vehicle_move(start + 4, R32_g_vehicle_move(pos + 4));
        W32_g_vehicle_move(start + 8, R32_g_vehicle_move(pos + 8));
        ctx.xmm[0] = Low(F32_g_vehicle_move(pos + 8));
    }
    // the two entity lists in the frame: {list, count}
    const uint32_t list_a = s + 0x900, list_b = s + 0xF0;
    W32_g_vehicle_move(s + 0x1904, 0);
    W32_g_vehicle_move(s + 0x8F4, 0);
    W32_g_vehicle_move(s + 0x1900, list_a);
    W32_g_vehicle_move(s + 0x8F0, list_b);
    if (!(title_global<uint8_t>(kClipEntitiesOnce) & 1)) {
        title_global<uint32_t>(kClipEntitiesOnce) |= 1;
        for (uint32_t i = 0; i < 0x200; i += 4) title_global<uint32_t>(kClipEntities + 0x30 + i) = 0;
        ctx.edi = kClipEntitiesOnce;
    }
    ctx.eax = ctx.ecx = ctx.edx = pos;
    GameCall(s, 0x0025BE26, kGatherEntities,
             {ent, 0x43480000, at<uint32_t>(ent, 0x2A8), list_a, list_b, kClipEntities});  // 200.0

    // the vehicle's axes: its tag matrix (rows of 16 bytes)
    const uint32_t matrix = s + 0xB0;
    {
        const uint32_t v = R32_g_vehicle_move(s + 0x18);
        ctx.edx = v;
        ctx.eax = at<uint32_t>(v, 0x2BC);
        ctx.ecx = matrix;
        GameCall(s - 0x18, 0x0025BE3F, kGetWorldTagMatrix, {ent, ctx.eax, matrix});
    }
    const uint32_t forward = s + 0x60, side = s + 0x30;
    for (uint32_t i = 0; i < 12; i += 4) W32_g_vehicle_move(forward + i, R32_g_vehicle_move(matrix + i));
    const float reach0 = at<float>(def, 0x70) * g(0x0083EB24);
    for (uint32_t i = 0; i < 12; i += 4) W32_g_vehicle_move(side + i, R32_g_vehicle_move(matrix + 0x20 + i));
    const float back = at<float>(def, 0x68);
    const float reach = reach0 - back;
    WF32_g_vehicle_move(s + 0x2C, reach);
    // the three probe directions in the matrix's place, each probe's length (s + 0x54)
    const float along = g(0x008FEFFC), across = g(0x008FF000);
    const X86Xmm f4 = Load4(forward), side4 = Mul(Splat(along), Load4(side));
    Store4(matrix, Add(Mul(Splat(across), f4), side4));
    const uint32_t lengths = s + 0x54;
    WF32_g_vehicle_move(lengths, back);
    WF32_g_vehicle_move(lengths + 4, back);
    Store4(matrix + 0x20, side4);
    W32_g_vehicle_move(s + 0x50, 0);
    Store4(matrix + 0x10, Add(Mul(Splat(0.0f - across), f4), side4));
    WF32_g_vehicle_move(lengths + 8, back * g(0x0083F008));

    // the probes
    const uint32_t dir = s + 0x70, end = s + 0x60, stop = s + 0x30, scaled = s + 0x10;
    int32_t hits = 0, probe = 0;
    ctx.esi = 0;
    ctx.edi = 0;
    while (hits < 3) {
        W32_g_vehicle_move(s + 0x1C, R32_g_vehicle_move(lengths + uint32_t(probe) * 4));
        Store4(dir, Load4(matrix + uint32_t(probe) * 16));
        // the direction normalized: 1/sqrt by the rsqrt step (rsqrtss, one Newton step), as the game does it
        const X86Xmm d = Load4(dir);
        X86Xmm sq = Mul(d, d);
        const X86Xmm spread1 = Splat(sq.f[1]);
        float len2 = sq.f[0] + sq.f[1];
        len2 = len2 + sq.f[2];
        sq.f[0] = len2;
        const X86Xmm zero = Load4(0x0082E680);
        Store4(s + 0xA0, sq);
        X86Xmm length = sq;
        if (len2 == zero.f[0] || std::isnan(len2) || std::isnan(zero.f[0])) {
            Store4(s + 0x80, Load4(s + 0xA0));
            length = Load4(s + 0x80);
            ctx.xmm[4] = spread1;
        } else {
            const X86Xmm half = Load4(0x0082E670);
            Store4(s + 0x90, sq);
            const float rs = 1.0f / std::sqrt(len2);
            WF32_g_vehicle_move(s + 0x90, rs);
            const X86Xmm r = Load4(s + 0x90);
            const float a = len2 * r.f[0];
            X86Xmm a2 = sq;
            a2.f[0] = a * r.f[0];
            X86Xmm t = Load4(0x0082E660);
            t.f[0] = t.f[0] - a2.f[0];
            t.f[0] = t.f[0] * a;
            t.f[0] = t.f[0] * half.f[0];
            length = t;
            Store4(s + 0x80, length);
            ctx.xmm[4] = half;
            ctx.xmm[5] = a2;
        }
        const X86Xmm n = Div(d, Splat(length.f[0]));
        Store4(dir, n);
        const float k = probe == 2 ? g(0x0083ED28) : g(0x0083EB20);
        const float step = k * F32_g_vehicle_move(s + 0x2C);
        WF32_g_vehicle_move(scaled, step);
        const X86Xmm offset = Mul(n, Splat(step));
        const X86Xmm to = Add(Load4(start), offset);
        Store4(end, to);
        ctx.xmm[0] = Splat(step);
        ctx.xmm[1] = to;
        ctx.xmm[2] = offset;
        ctx.xmm[3] = Splat(length.f[0]);
        ctx.eax = list_b, ctx.ecx = list_a, ctx.edx = end;
        ctx.esi = uint32_t(hits), ctx.edi = uint32_t(probe);
        GameCall(s, 0x0025C0B4, kClipAgainstEntities, {ent, list_a, list_b, kClipEntities, end, R32_g_vehicle_move(s + 0x1C), stop});
        float pull;
        if (ctx.eax & 0xFF) {
            // the hit's normal (s + 0x20): from the probe's end back to where it stopped
            const float dz = F32_g_vehicle_move(stop + 8) - F32_g_vehicle_move(end + 8);
            const float dy = F32_g_vehicle_move(stop + 4) - F32_g_vehicle_move(end + 4);
            const float dx = F32_g_vehicle_move(stop) - F32_g_vehicle_move(end);
            const float zz = dz * dz;
            WF32_g_vehicle_move(s + 0x28, dz);
            const float yy = dy * dy;
            WF32_g_vehicle_move(s + 0x24, dy);
            float sum = zz + yy;
            const float xx = dx * dx;
            sum = sum + xx;
            WF32_g_vehicle_move(s + 0x14, sum);
            x87_push(ctx, double(F32_g_vehicle_move(s + 0x14)));
            hits++;
            ctx.esi = uint32_t(hits);
            W32_g_vehicle_move(s + 0x50, uint32_t(hits));
            WF32_g_vehicle_move(s + 0x20, dx);
            ctx.xmm[0] = Low(dx);
            ctx.xmm[1] = Low(xx);
            ctx.xmm[2] = Low(yy);
            ctx.xmm[3] = Low(sum);
            GameCall(s, 0x0025C126, kCrtSqrt, {});
            WF32_g_vehicle_move(s + 0x14, float(X87_ST(0)));
            x87_pop(ctx);
            x87_push(ctx, double(F32_g_vehicle_move(s + 0x14)));
            WF32_g_vehicle_move(s + 0x14, float(X87_ST(0)));
            x87_pop(ctx);
            x87_push(ctx, double(g(0x0083EAFC)));
            x87_push(ctx, double(F32_g_vehicle_move(s + 0x14)));
            const double len = X87_ST(0), none = X87_ST(1);
            x87_pop(ctx);
            x87_pop(ctx);
            if (!(len == none)) {
                const float inv = g(0x0083EB20) / F32_g_vehicle_move(s + 0x14);
                WF32_g_vehicle_move(s + 0x20, inv * F32_g_vehicle_move(s + 0x20));
                const float ny = inv * F32_g_vehicle_move(s + 0x24);
                const float nz = inv * F32_g_vehicle_move(s + 0x28);
                WF32_g_vehicle_move(s + 0x24, ny);
                WF32_g_vehicle_move(s + 0x28, nz);
            }
            pull = g(0x0083EB20);
            probe = 0;
        } else {
            pull = 0.0f;
        }
        // the next start: where the probe stopped, pulled back along it
        pull = pull + F32_g_vehicle_move(scaled);
        const X86Xmm by = Mul(Load4(dir), Splat(0.0f - pull));
        const X86Xmm next = Add(Load4(stop), by);
        Store4(start, next);
        ctx.xmm[0] = by;
        ctx.xmm[1] = next;
        probe++;
        ctx.edi = uint32_t(probe);
        if (probe >= 3) break;
    }

    auto leave = [&](uint32_t eax) {
        ctx.eax = eax;
        ctx.edi = R32_g_vehicle_move(s);
        ctx.esi = R32_g_vehicle_move(s + 4);
        ctx.ebp = R32_g_vehicle_move(frame);
        ctx.esp = entry;
        return eax;
    };
    if (arg(1) == 0) return leave(ctx.esi);
    if (hits < 3 || arg(2) != 0) {
        // the new position kept when its height moved by less than 0x83f01c
        const uint32_t v = R32_g_vehicle_move(s + 0x18);
        WF32_g_vehicle_move(s + 0x10, at<float>(v, 0xC8) - F32_g_vehicle_move(start + 8));
        ctx.edx = R32_g_vehicle_move(s + 0x10) & 0x7FFFFFFF;
        W32_g_vehicle_move(s + 0x10, ctx.edx);
        const float limit = g(0x0083F01C);
        ctx.xmm[0] = Low(limit);
        const float moved = F32_g_vehicle_move(s + 0x10);
        if (limit > moved) {
            ctx.ecx = R32_g_vehicle_move(start + 8), ctx.edx = R32_g_vehicle_move(start + 12);
            at<uint32_t>(v, 0xC0) = R32_g_vehicle_move(start);
            at<uint32_t>(v, 0xC4) = R32_g_vehicle_move(start + 4);
            at<uint32_t>(v, 0xC8) = ctx.ecx;
            at<uint32_t>(v, 0xCC) = ctx.edx;
        }
    }
    if (hits == 0) return leave(ctx.esi);

    // the push of a hit: the speed
    const uint32_t v = R32_g_vehicle_move(s + 0x18), velocity = v + 0x100;
    {
        const float vy = at<float>(v, 0x104), vz = at<float>(v, 0x108), vx = at<float>(velocity, 0);
        const float yy = vy * vy;
        float sum = vz * vz;
        sum = sum + yy;
        const float xx = vx * vx;
        sum = sum + xx;
        WF32_g_vehicle_move(s + 0x10, sum);
        W32_g_vehicle_move(s + 0x2C, velocity);
        WF32_g_vehicle_move(s + 0x1C, sum);
        ctx.eax = velocity;
        ctx.xmm[0] = Low(sum);
        ctx.xmm[1] = Low(xx);
        ctx.xmm[2] = Low(vx);
        ctx.xmm[3] = Low(yy);
    }
    x87_push(ctx, double(F32_g_vehicle_move(s + 0x10)));
    GameCall(s, 0x0025C288, kCrtSqrt, {});
    WF32_g_vehicle_move(s + 0x10, float(X87_ST(0)));
    x87_pop(ctx);
    x87_push(ctx, double(F32_g_vehicle_move(s + 0x10)));
    x87_push(ctx, double(g(0x0083EC84)));
    std::swap(X87_ST(0), X87_ST(1));
    const bool fast = X87_ST(0) > X87_ST(1);
    x87_pop(ctx);
    x87_pop(ctx);
    if (!fast) return leave(ctx.esi);
    ctx.eax = title_global<uint32_t>(kLevelTime) + 0xFFFFFC18u;
    ctx.ecx = R32_g_vehicle_move(s + 0x18);
    ctx.edx = at<uint32_t>(ctx.ecx, 0x304);
    if (int32_t(ctx.edx) >= int32_t(ctx.eax)) return leave(ctx.esi);  // pushed in the last second
    ctx.edx = R32_g_vehicle_move(s + 0x1C);
    W32_g_vehicle_move(s + 0x10, ctx.edx);
    Sqrt(s, 0x0025C2CF, s + 0x10);
    x87_push(ctx, double(F32_g_vehicle_move(s + 0x10)));
    ctx.esi = R32_g_vehicle_move(s + 0x2C);
    ctx.edi = lengths;
    X87_ST(0) = X87(X87_ST(0) - double(g(0x0083EB5C)));
    X87_ST(0) = X87(X87_ST(0) / double(g(0x0083ED04)));
    WF32_g_vehicle_move(s + 0x14, float(X87_ST(0)));
    x87_pop(ctx);
    // the velocity's direction (into s + 0x54) against the hit's normal: how much of the move went into it, 0..1
    GameCall(s, 0x0025C2F4, kVectorNormalize2, {});
    const uint32_t vdir = lengths;
    const float n2 = F32_g_vehicle_move(s + 0x28), n1 = F32_g_vehicle_move(s + 0x24), n0 = F32_g_vehicle_move(s + 0x20);
    const float one = g(0x0083EB20);
    const float d1 = F32_g_vehicle_move(vdir + 4) * n1;
    float dot = F32_g_vehicle_move(vdir + 8) * n2;
    dot = dot + d1;
    const float d0 = F32_g_vehicle_move(vdir) * n0;
    dot = dot + d0;
    float into = one - dot;
    if (0.0f > into) into = 0.0f;
    else if (into > one) into = one;
    const float strength = into * F32_g_vehicle_move(s + 0x14);
    ctx.esi = R32_g_vehicle_move(s + 0x18);
    WF32_g_vehicle_move(s + 0x14, strength);
    ctx.eax = R32_g_vehicle_move(s + 0x14);
    ctx.ecx = s + 0x90;
    at<float>(ctx.esi, 0x334) = strength;
    const uint32_t normal = s + 0x30;
    WF32_g_vehicle_move(normal + 12, n0);
    WF32_g_vehicle_move(normal + 8, n2);
    WF32_g_vehicle_move(normal + 4, n1);
    WF32_g_vehicle_move(normal, n0);
    const X86Xmm normal4 = Load4(normal);
    ctx.xmm[0] = normal4;
    ctx.xmm[1] = Low(n0);
    ctx.xmm[2] = Low(one);
    ctx.xmm[3] = Low(0.0f);
    ctx.xmm[4] = Low(n1);
    ctx.xmm[5] = Low(n2);
    Store4(s + 0x90, normal4);
    GameCall(s, 0x0025C3A4, kApplyPush, {ent, s + 0x90, ctx.eax, 0, 0});
    const uint32_t result = R32_g_vehicle_move(s + 0x50);
    at<uint32_t>(ctx.esi, 0x330) = 1;
    return leave(result);
}

// Vehicle_PlaneSlideMove(ent, gravity, msec): Quake's PM_SlideMove on a vehicle slot (ent +0x248): its position (+0xc0)
// moved by its velocity (+0x100) over msec, in up to four traces (SV_Trace with the def's mins +0x1a0 and maxs +0x1b0,
// the entity's number +0x224 and mask +0x2a8), the velocity clipped against each plane hit. With gravity, the end
// velocity (the frame's +0x30) loses 0x83f194 * msec / 1000 from its z, the velocity takes the mean of the two, and
// both are clipped on the ground's normal when the ground trace hit a plane (that normal also the first plane). The
// velocity's own direction is a plane too. A trace that starts solid stops the vehicle's fall and returns 1; a plane
// already in the list nudges the velocity by its normal; a sixth plane, or a crease of two planes the move goes into
// a third, stops the velocity. Clipping scales the dot product by 0x83ee34 into a plane and 0x83ee30 out of it
// (overbounce). With gravity the velocity ends as the end velocity. Returns 1 when a trace hit something and none hit
// an entity whose type (its first byte) is 0x0e or 1, else 0. The frame (an aligned 0x124 bytes), its locals, the
// calls and their registers are the game's, as are the registers it leaves (the original is never called)
uint32_t Vehicle_PlaneSlideMove(uint32_t entry) {
    X86Context& ctx = *t_ctx;
    X86Xmm* x = ctx.xmm;
    const X86Xmm zero{};
    // push ebp; mov ebp, esp; and esp, -16; sub esp, 0x124; push ebx; push esi; push edi
    const uint32_t frame = entry - 4;
    W32_g_vehicle_move(frame, ctx.ebp);
    ctx.ebp = frame;
    const uint32_t s = (frame & ~15u) - 0x130;
    auto arg = [&](uint32_t i) { return R32_g_vehicle_move(frame + 8 + i * 4); };
    const uint32_t ent = arg(0);
    const uint32_t veh = at<uint32_t>(ent, 0x248);
    ctx.edx = R32_g_vehicle_move(uint32_t(int32_t(at<int16_t>(veh, 0x178))) * 4 + kVehicleDefs);
    ctx.ecx = arg(1);
    x[0].f[0] = float(int32_t(arg(2)));
    x[0].f[0] = x[0].f[0] * g(0x0083EB4C);
    W32_g_vehicle_move(s + 8, ctx.ebx);
    const uint32_t pos = veh + 0xC0, vel = pos + 0x40;
    ctx.ebx = pos;
    ctx.eax = 0;
    W32_g_vehicle_move(s + 4, ctx.esi);
    W32_g_vehicle_move(s, ctx.edi);
    // the frame: +0x10 the velocity's address, +0x14 the planes, +0x18 the plane clipped against, +0x1c an entity of
    // type 0x0e or 1 hit, +0x20 the def then the next plane's address (+4), +0x24 the time left, +0x28 the bump,
    // +0x2c the second plane, +0x30 the end velocity, +0x40 the clipped velocity, +0x50/+0x54 mins and maxs, +0x58 and
    // +0x5c the first plane's z and y, +0x68 the clipped end velocity's z, +0x70 the crease, +0x80 the trace's end,
    // +0x90 the trace (+0x90 its end position, +0xa0 its normal, +0xb0 the fraction, +0xc0 the entity, +0xcc all
    // solid), +0xd0 the planes (16 bytes each, five at most)
    const uint32_t end_vel = s + 0x30, clip_vel = s + 0x40, end = s + 0x80, trace = s + 0x90, planes = s + 0xD0;
    W32_g_vehicle_move(s + 0x20, ctx.edx);
    W32_g_vehicle_move(trace + 0x30, 0);
    W32_g_vehicle_move(s + 0x1C, 0);
    WF32_g_vehicle_move(s + 0x24, x[0].f[0]);
    // the clip of a dot product (into the plane or out of it), compared with a register holding zero
    auto overclip = [](float zero_reg, float d) { return zero_reg > d ? g(0x0083EE34) : g(0x0083EE30); };

    if (ctx.ecx != 0) {
        // gravity: the end velocity falls, the velocity takes the mean of the two z
        x[1] = Low(F32_g_vehicle_move(vel));
        x[0].f[0] = x[0].f[0] * g(0x0083F194);
        WF32_g_vehicle_move(end_vel, x[1].f[0]);
        x[1] = Low(F32_g_vehicle_move(vel + 4));
        WF32_g_vehicle_move(end_vel + 4, x[1].f[0]);
        x[1] = Low(F32_g_vehicle_move(vel + 8));
        x[1].f[0] = x[1].f[0] - x[0].f[0];
        WF32_g_vehicle_move(end_vel + 8, x[1].f[0]);
        x[1].f[0] = x[1].f[0] + F32_g_vehicle_move(vel + 8);
        x[1].f[0] = x[1].f[0] * g(0x0083EB24);
        WF32_g_vehicle_move(vel + 8, x[1].f[0]);
        if (R32_g_vehicle_move(kGroundPlane) != 0) {
            // the velocity clipped on the ground's normal
            x[0] = Low(F32_g_vehicle_move(vel + 4));
            x[0].f[0] = x[0].f[0] * F32_g_vehicle_move(kGroundNormal + 4);
            x[1].f[0] = x[1].f[0] * F32_g_vehicle_move(kGroundNormal + 8);
            x[2] = Low(F32_g_vehicle_move(vel));
            x[0].f[0] = x[0].f[0] + x[1].f[0];
            x[1] = Low(F32_g_vehicle_move(kGroundNormal));
            x[2].f[0] = x[2].f[0] * x[1].f[0];
            x[0].f[0] = x[0].f[0] + x[2].f[0];
            x[2] = zero;
            x[0].f[0] = x[0].f[0] * overclip(x[2].f[0], x[0].f[0]);
            x[2] = x[0];
            x[2].f[0] = x[2].f[0] * x[1].f[0];
            x[1] = Low(F32_g_vehicle_move(vel));
            x[1].f[0] = x[1].f[0] - x[2].f[0];
            WF32_g_vehicle_move(vel, x[1].f[0]);
            x[2] = Low(F32_g_vehicle_move(vel + 4));
            x[1] = x[0];
            x[1].f[0] = x[1].f[0] * F32_g_vehicle_move(kGroundNormal + 4);
            x[2].f[0] = x[2].f[0] - x[1].f[0];
            WF32_g_vehicle_move(vel + 4, x[2].f[0]);
            x[0].f[0] = x[0].f[0] * F32_g_vehicle_move(kGroundNormal + 8);
            x[1] = Low(F32_g_vehicle_move(vel + 8));
            x[1].f[0] = x[1].f[0] - x[0].f[0];
            WF32_g_vehicle_move(vel + 8, x[1].f[0]);
        }
    }
    // the planes: the ground's normal, when the ground trace hit a plane, then the velocity's direction
    if (R32_g_vehicle_move(kGroundPlane) != 0) {
        for (uint32_t i = 0; i < 12; i += 4) {
            x[0] = Low(F32_g_vehicle_move(kGroundNormal + i));
            WF32_g_vehicle_move(planes + i, x[0].f[0]);
        }
        ctx.edi = 1;
    } else {
        W32_g_vehicle_move(s + 0x14, 0);
        ctx.edi = 0;
    }
    ctx.ecx = ctx.edi << 4;
    ctx.eax = vel;
    ctx.esi = planes + ctx.ecx;
    W32_g_vehicle_move(s + 0x10, vel);
    GameCall(s, 0x00261372, kVec4Normalize, {});
    x87_pop(ctx);
    ctx.eax = R32_g_vehicle_move(s + 0x20);
    ctx.edx = ctx.eax + 0x1B0;
    ctx.eax += 0x1A0;
    ctx.edi++;
    W32_g_vehicle_move(s + 0x50, ctx.eax);
    ctx.eax = ctx.edi << 4;
    ctx.ecx = planes + 4 + ctx.eax;
    W32_g_vehicle_move(s + 0x28, 0);
    W32_g_vehicle_move(s + 0x54, ctx.edx);
    W32_g_vehicle_move(s + 0x20, ctx.ecx);

    auto leave = [&](uint32_t eax) {
        ctx.eax = eax;
        ctx.edi = R32_g_vehicle_move(s);
        ctx.esi = R32_g_vehicle_move(s + 4);
        ctx.ebx = R32_g_vehicle_move(s + 8);
        ctx.ebp = R32_g_vehicle_move(frame);
        ctx.esp = entry;
        return eax;
    };
    // the velocity stopped: 1 unless an entity of type 0x0e or 1 was hit
    auto stop = [&](uint32_t v, uint32_t reg) {
        x[reg] = zero;
        ctx.ecx = R32_g_vehicle_move(s + 0x1C);
        WF32_g_vehicle_move(pos + 0x48, 0.0f);
        WF32_g_vehicle_move(pos + 0x44, 0.0f);
        WF32_g_vehicle_move(v, 0.0f);
        return leave(ctx.ecx == 0 ? 1u : 0u);
    };

    // the bumps
    for (;;) {
        const uint32_t mask = at<uint32_t>(ent, 0x2A8), number = at<uint32_t>(ent, 0x224);
        x[0] = Low(F32_g_vehicle_move(s + 0x24));
        ctx.esi = R32_g_vehicle_move(s + 0x10);
        ctx.ecx = R32_g_vehicle_move(s + 0x54);
        ctx.edx = R32_g_vehicle_move(s + 0x50);
        for (uint32_t i = 0; i < 12; i += 4) {
            x[1] = Low(F32_g_vehicle_move(ctx.esi + i));
            x[1].f[0] = x[1].f[0] * x[0].f[0];
            x[1].f[0] = x[1].f[0] + F32_g_vehicle_move(pos + i);
            WF32_g_vehicle_move(end + i, x[1].f[0]);
        }
        ctx.eax = trace;
        GameCall(s, 0x00261437, kSvTrace, {trace, ctx.edx, ctx.ecx, end, number, mask, 1, 0, 0, 0, 0});
        ctx.eax = (ctx.eax & ~0xFFu) | title_global<uint8_t>(trace + 0x3C);
        if (ctx.eax & 0xFF) {
            // all in solid: the vehicle stops falling
            x[0] = zero;
            WF32_g_vehicle_move(pos + 0x48, x[0].f[0]);
            return leave(1);
        }
        x[0] = Low(F32_g_vehicle_move(trace + 0x20));
        x[3] = zero;
        if (x[0].f[0] > x[3].f[0]) {
            for (uint32_t i = 0; i < 12; i += 4) {
                x[1] = Low(F32_g_vehicle_move(trace + i));
                WF32_g_vehicle_move(pos + i, x[1].f[0]);
            }
        }
        if (x[0].f[0] == g(0x0083EB20)) break;  // the whole move
        // the entity hit (G_GetEntity of its handle, looked up twice): type 0x0e or 1
        ctx.ecx = R32_g_vehicle_move(trace + 0x30);
        if (ctx.ecx != 0) {
            ctx.eax = ctx.ecx & 0xFFF;
            ctx.edx = 0;
            if (int32_t(ctx.eax) < 0x540) {
                ctx.esi = ctx.ecx >> 12;
                const bool live = ctx.esi == R32_g_vehicle_move(ctx.eax * 8 + kEntityHandles + 4);
                ctx.esi = R32_g_vehicle_move(s + 0x10);
                if (live) ctx.edx = R32_g_vehicle_move(ctx.eax * 8 + kEntityHandles);
            }
            bool hit = title_global<uint8_t>(ctx.edx) == 0x0E;
            if (!hit) {
                ctx.edx = 0;
                if (int32_t(ctx.eax) < 0x540) {
                    ctx.ecx >>= 12;
                    if (ctx.ecx == R32_g_vehicle_move(ctx.eax * 8 + kEntityHandles + 4)) ctx.edx = R32_g_vehicle_move(ctx.eax * 8 + kEntityHandles);
                }
                hit = title_global<uint8_t>(ctx.edx) == 0x01;
            }
            if (hit) W32_g_vehicle_move(s + 0x1C, 1);
        }
        x[1] = Low(F32_g_vehicle_move(s + 0x24));
        x[0].f[0] = x[0].f[0] * x[1].f[0];
        ctx.eax = 0;
        x[1].f[0] = x[1].f[0] - x[0].f[0];
        WF32_g_vehicle_move(s + 0x24, x[1].f[0]);
        if (int32_t(ctx.edi) >= 5) return stop(ctx.esi, 3);  // no room for another plane (x[3] is zero already)

        // the plane hit: one near a plane already in the list nudges the velocity out along it
        x[0] = Low(F32_g_vehicle_move(trace + 0x14));
        x[1] = Low(F32_g_vehicle_move(trace + 0x18));
        x[2] = Low(F32_g_vehicle_move(trace + 0x10));
        bool next = false;
        if (int32_t(ctx.edi) > 0) {
            ctx.ecx = planes + 4;
            do {
                x[4] = Low(F32_g_vehicle_move(ctx.ecx - 4));
                x[5] = Low(F32_g_vehicle_move(ctx.ecx + 4));
                x[5].f[0] = x[5].f[0] * x[1].f[0];
                x[4].f[0] = x[4].f[0] * x[2].f[0];
                x[4].f[0] = x[4].f[0] + x[5].f[0];
                x[5] = x[0];
                x[5].f[0] = x[5].f[0] * F32_g_vehicle_move(ctx.ecx);
                x[4].f[0] = x[4].f[0] + x[5].f[0];
                if (x[4].f[0] > g(0x0083ED08)) {
                    x[4] = Low(F32_g_vehicle_move(ctx.esi));
                    x[4].f[0] = x[4].f[0] + x[2].f[0];
                    WF32_g_vehicle_move(ctx.esi, x[4].f[0]);
                    x[4] = x[0];
                    x[4].f[0] = x[4].f[0] + F32_g_vehicle_move(pos + 0x44);
                    WF32_g_vehicle_move(pos + 0x44, x[4].f[0]);
                    x[4] = x[1];
                    x[4].f[0] = x[4].f[0] + F32_g_vehicle_move(pos + 0x48);
                    WF32_g_vehicle_move(pos + 0x48, x[4].f[0]);
                    next = int32_t(ctx.eax) < int32_t(ctx.edi);
                    break;
                }
                ctx.eax++;
                ctx.ecx += 16;
            } while (int32_t(ctx.eax) < int32_t(ctx.edi));
        }
        if (!next) {
            // a new plane
            ctx.eax = R32_g_vehicle_move(s + 0x20);
            WF32_g_vehicle_move(ctx.eax - 4, x[2].f[0]);
            WF32_g_vehicle_move(ctx.eax, x[0].f[0]);
            ctx.edi++;
            WF32_g_vehicle_move(ctx.eax + 4, x[1].f[0]);
            ctx.eax += 16;
            ctx.ecx = 0;
            W32_g_vehicle_move(s + 0x14, ctx.edi);
            W32_g_vehicle_move(s + 0x20, ctx.eax);
            W32_g_vehicle_move(s + 0x18, ctx.ecx);
            next = int32_t(ctx.edi) <= 0;
        }
        if (!next) {
            // the first plane the velocity goes into (closer than 0x83ebf8)
            ctx.eax = planes + 4;
            bool into = false;
            do {
                x[0] = Low(F32_g_vehicle_move(ctx.eax - 4));
                x[0].f[0] = x[0].f[0] * F32_g_vehicle_move(ctx.esi);
                x[1] = Low(F32_g_vehicle_move(ctx.eax + 4));
                x[1].f[0] = x[1].f[0] * F32_g_vehicle_move(pos + 0x48);
                x[0].f[0] = x[0].f[0] + x[1].f[0];
                x[1] = Low(F32_g_vehicle_move(ctx.eax));
                x[1].f[0] = x[1].f[0] * F32_g_vehicle_move(pos + 0x44);
                x[0].f[0] = x[0].f[0] + x[1].f[0];
                if (!(x[0].f[0] >= g(0x0083EBF8))) {
                    into = true;
                    break;
                }
                ctx.ecx++;
                ctx.eax += 16;
            } while (int32_t(ctx.ecx) < int32_t(ctx.edi));
            if (!into) W32_g_vehicle_move(s + 0x18, ctx.ecx);
            else {
                // the velocity (x4, x5, x6) and the end velocity (x3, x1, x2) clipped on plane i
                const uint32_t v = ctx.edx = R32_g_vehicle_move(s + 0x10);
                const uint32_t i = ctx.ecx;
                const uint32_t pi = planes + (i << 4);
                x[1] = Low(F32_g_vehicle_move(v + 8));
                ctx.eax = i << 4;
                x[1].f[0] = x[1].f[0] * F32_g_vehicle_move(pi + 8);
                x[0] = Low(F32_g_vehicle_move(pi + 4));
                x[0].f[0] = x[0].f[0] * F32_g_vehicle_move(v + 4);
                ctx.edi = pi;
                x[0].f[0] = x[0].f[0] + x[1].f[0];
                x[1] = Low(F32_g_vehicle_move(pi));
                x[1].f[0] = x[1].f[0] * F32_g_vehicle_move(v);
                x[0].f[0] = x[0].f[0] + x[1].f[0];
                W32_g_vehicle_move(s + 0x18, i);
                x[0].f[0] = x[0].f[0] * overclip(x[3].f[0], x[0].f[0]);
                x[1] = Low(F32_g_vehicle_move(pi));
                x[4] = Low(F32_g_vehicle_move(v));
                x[5] = Low(F32_g_vehicle_move(v + 4));
                x[6] = Low(F32_g_vehicle_move(v + 8));
                x[2] = Low(F32_g_vehicle_move(end_vel + 8));
                x[3] = Low(F32_g_vehicle_move(pi + 4));
                x[7] = Low(F32_g_vehicle_move(pi));
                x[1].f[0] = x[1].f[0] * x[0].f[0];
                x[4].f[0] = x[4].f[0] - x[1].f[0];
                x[1] = Low(F32_g_vehicle_move(pi + 4));
                x[1].f[0] = x[1].f[0] * x[0].f[0];
                x[0].f[0] = x[0].f[0] * F32_g_vehicle_move(pi + 8);
                x[6].f[0] = x[6].f[0] - x[0].f[0];
                x[0] = Low(F32_g_vehicle_move(pi + 8));
                x[5].f[0] = x[5].f[0] - x[1].f[0];
                x[1] = Low(F32_g_vehicle_move(end_vel + 4));
                x[0].f[0] = x[0].f[0] * x[2].f[0];
                x[3].f[0] = x[3].f[0] * x[1].f[0];
                x[0].f[0] = x[0].f[0] + x[3].f[0];
                x[3] = Low(F32_g_vehicle_move(end_vel));
                x[7].f[0] = x[7].f[0] * x[3].f[0];
                x[0].f[0] = x[0].f[0] + x[7].f[0];
                x[7] = zero;
                WF32_g_vehicle_move(clip_vel, x[4].f[0]);
                WF32_g_vehicle_move(clip_vel + 4, x[5].f[0]);
                WF32_g_vehicle_move(clip_vel + 8, x[6].f[0]);
                x[0].f[0] = x[0].f[0] * overclip(x[7].f[0], x[0].f[0]);
                x[7] = Low(F32_g_vehicle_move(pi));
                x[7].f[0] = x[7].f[0] * x[0].f[0];
                x[3].f[0] = x[3].f[0] - x[7].f[0];
                x[7] = Low(F32_g_vehicle_move(pi + 4));
                x[7].f[0] = x[7].f[0] * x[0].f[0];
                x[1].f[0] = x[1].f[0] - x[7].f[0];
                x[7] = Low(F32_g_vehicle_move(pi + 8));
                x[7].f[0] = x[7].f[0] * x[0].f[0];
                ctx.ecx = 0;
                ctx.eax = pi + 4;
                x[2].f[0] = x[2].f[0] - x[7].f[0];
                W32_g_vehicle_move(s + 0x58, pi + 8);
                WF32_g_vehicle_move(s + 0x68, x[2].f[0]);
                W32_g_vehicle_move(s + 0x2C, ctx.ecx);
                W32_g_vehicle_move(s + 0x5C, ctx.eax);
                // each other plane j the clipped velocity goes into: clipped on it too
                ctx.esi = planes + 8;
                for (;;) {
                    if (ctx.ecx != R32_g_vehicle_move(s + 0x18)) {
                        const uint32_t pj = ctx.esi - 8;
                        x[2] = Load4(pj);
                        x[0] = Mul(Load4(clip_vel), x[2]);
                        x[2] = Shuf(x[0], x[0], 0xAA);
                        x[7] = Shuf(x[0], x[0], 0x55);
                        x[0].f[0] = x[0].f[0] + x[7].f[0];
                        x[0].f[0] = x[0].f[0] + x[2].f[0];
                        Store4(s + 0x120, x[0]);
                        x[0] = Low(F32_g_vehicle_move(s + 0x120));
                        if (x[0].f[0] >= g(0x0083EBF8)) {
                            x[2] = Low(F32_g_vehicle_move(s + 0x68));
                        } else {
                            x[0] = x[4];
                            x[0].f[0] = x[0].f[0] * F32_g_vehicle_move(pj);
                            x[2] = x[5];
                            x[2].f[0] = x[2].f[0] * F32_g_vehicle_move(pj + 4);
                            x[0].f[0] = x[0].f[0] + x[2].f[0];
                            x[2] = x[6];
                            x[2].f[0] = x[2].f[0] * F32_g_vehicle_move(pj + 8);
                            x[0].f[0] = x[0].f[0] + x[2].f[0];
                            x[2] = zero;
                            x[0].f[0] = x[0].f[0] * overclip(x[2].f[0], x[0].f[0]);
                            for (uint32_t k = 0; k < 3; k++) {
                                x[2] = Low(F32_g_vehicle_move(pj + k * 4));
                                x[2].f[0] = x[2].f[0] * x[0].f[0];
                                x[4 + k].f[0] = x[4 + k].f[0] - x[2].f[0];
                            }
                            x[0] = x[3];
                            x[0].f[0] = x[0].f[0] * F32_g_vehicle_move(pj);
                            x[2] = x[1];
                            x[2].f[0] = x[2].f[0] * F32_g_vehicle_move(pj + 4);
                            x[0].f[0] = x[0].f[0] + x[2].f[0];
                            x[2] = Low(F32_g_vehicle_move(s + 0x68));
                            x[7] = x[2];
                            x[7].f[0] = x[7].f[0] * F32_g_vehicle_move(pj + 8);
                            x[0].f[0] = x[0].f[0] + x[7].f[0];
                            x[7] = zero;
                            WF32_g_vehicle_move(clip_vel, x[4].f[0]);
                            WF32_g_vehicle_move(clip_vel + 4, x[5].f[0]);
                            WF32_g_vehicle_move(clip_vel + 8, x[6].f[0]);
                            x[0].f[0] = x[0].f[0] * overclip(x[7].f[0], x[0].f[0]);
                            ctx.eax = R32_g_vehicle_move(s + 0x5C);
                            x[7] = x[0];
                            x[7].f[0] = x[7].f[0] * F32_g_vehicle_move(pj);
                            x[3].f[0] = x[3].f[0] - x[7].f[0];
                            x[7] = x[0];
                            x[7].f[0] = x[7].f[0] * F32_g_vehicle_move(pj + 4);
                            x[0].f[0] = x[0].f[0] * F32_g_vehicle_move(pj + 8);
                            x[2].f[0] = x[2].f[0] - x[0].f[0];
                            x[1].f[0] = x[1].f[0] - x[7].f[0];
                            // still going into plane i: slide along the crease of i and j
                            x[0] = x[4];
                            x[0].f[0] = x[0].f[0] * F32_g_vehicle_move(ctx.edi);
                            x[7] = x[5];
                            x[7].f[0] = x[7].f[0] * F32_g_vehicle_move(ctx.eax);
                            ctx.eax = R32_g_vehicle_move(s + 0x58);
                            x[0].f[0] = x[0].f[0] + x[7].f[0];
                            x[7] = x[6];
                            x[7].f[0] = x[7].f[0] * F32_g_vehicle_move(ctx.eax);
                            x[0].f[0] = x[0].f[0] + x[7].f[0];
                            WF32_g_vehicle_move(s + 0x68, x[2].f[0]);
                            if (!(x[0].f[0] >= g(0x0083EAFC))) {
                                // the crease: plane i cross plane j, normalized
                                x[1] = Load4(pj);
                                x[0] = Load4(ctx.edi);
                                x[2] = Shuf(x[0], x[0], 0xC9);
                                x[3] = Shuf(x[1], x[1], 0xC9);
                                x[2] = Mul(x[2], x[1]);
                                x[0] = Mul(x[0], x[3]);
                                x[0] = Sub(x[0], x[2]);
                                x[1] = Shuf(x[0], x[0], 0xC9);
                                const uint32_t dir = ctx.ecx = s + 0x70;
                                Store4(dir, x[1]);
                                GameCall(s, 0x002618D9, kVec3NormalizeSimd, {});
                                // the velocity and the end velocity along the crease
                                x[1] = Low(F32_g_vehicle_move(dir + 4));
                                x[2] = Low(F32_g_vehicle_move(dir + 8));
                                ctx.edx = R32_g_vehicle_move(s + 0x10);
                                x[4] = Low(F32_g_vehicle_move(ctx.edx));
                                x[0] = x[1];
                                x[0].f[0] = x[0].f[0] * F32_g_vehicle_move(pos + 0x44);
                                x[3] = x[2];
                                x[3].f[0] = x[3].f[0] * F32_g_vehicle_move(pos + 0x48);
                                x[0].f[0] = x[0].f[0] + x[3].f[0];
                                x[3] = Low(F32_g_vehicle_move(dir));
                                x[4].f[0] = x[4].f[0] * x[3].f[0];
                                x[0].f[0] = x[0].f[0] + x[4].f[0];
                                x[6] = x[2];
                                x[6].f[0] = x[6].f[0] * x[0].f[0];
                                WF32_g_vehicle_move(clip_vel + 8, x[6].f[0]);
                                x[4] = x[3];
                                x[4].f[0] = x[4].f[0] * x[0].f[0];
                                x[5] = x[1];
                                x[5].f[0] = x[5].f[0] * x[0].f[0];
                                x[0] = x[3];
                                x[0].f[0] = x[0].f[0] * F32_g_vehicle_move(end_vel);
                                x[6] = x[1];
                                x[6].f[0] = x[6].f[0] * F32_g_vehicle_move(end_vel + 4);
                                x[0].f[0] = x[0].f[0] + x[6].f[0];
                                x[6] = x[2];
                                x[6].f[0] = x[6].f[0] * F32_g_vehicle_move(end_vel + 8);
                                x[0].f[0] = x[0].f[0] + x[6].f[0];
                                x[6] = Low(F32_g_vehicle_move(clip_vel + 8));
                                x[2].f[0] = x[2].f[0] * x[0].f[0];
                                WF32_g_vehicle_move(clip_vel, x[4].f[0]);
                                WF32_g_vehicle_move(clip_vel + 4, x[5].f[0]);
                                x[3].f[0] = x[3].f[0] * x[0].f[0];
                                x[1].f[0] = x[1].f[0] * x[0].f[0];
                                WF32_g_vehicle_move(s + 0x68, x[2].f[0]);
                                // a third plane the crease goes into: stop
                                ctx.eax = 0;
                                ctx.ecx = planes + 4;
                                do {
                                    if (ctx.eax != R32_g_vehicle_move(s + 0x18) && ctx.eax != R32_g_vehicle_move(s + 0x2C)) {
                                        x[0] = Low(F32_g_vehicle_move(ctx.ecx - 4));
                                        x[7] = Low(F32_g_vehicle_move(ctx.ecx + 4));
                                        x[7].f[0] = x[7].f[0] * x[6].f[0];
                                        x[0].f[0] = x[0].f[0] * x[4].f[0];
                                        x[0].f[0] = x[0].f[0] + x[7].f[0];
                                        x[7] = x[5];
                                        x[7].f[0] = x[7].f[0] * F32_g_vehicle_move(ctx.ecx);
                                        x[0].f[0] = x[0].f[0] + x[7].f[0];
                                        if (!(x[0].f[0] >= g(0x0083EBF8))) return stop(ctx.edx, 0);
                                    }
                                    ctx.eax++;
                                    ctx.ecx += 16;
                                } while (int32_t(ctx.eax) < int32_t(R32_g_vehicle_move(s + 0x14)));
                                ctx.edx = R32_g_vehicle_move(s + 0x10);
                                ctx.ecx = R32_g_vehicle_move(s + 0x2C);
                            }
                        }
                    }
                    ctx.eax = R32_g_vehicle_move(s + 0x14);
                    ctx.ecx++;
                    ctx.esi += 16;
                    W32_g_vehicle_move(s + 0x2C, ctx.ecx);
                    if (!(int32_t(ctx.ecx) < int32_t(ctx.eax))) break;
                }
                WF32_g_vehicle_move(ctx.edx, x[4].f[0]);
                WF32_g_vehicle_move(pos + 0x44, x[5].f[0]);
                WF32_g_vehicle_move(pos + 0x48, x[6].f[0]);
                WF32_g_vehicle_move(end_vel, x[3].f[0]);
                WF32_g_vehicle_move(end_vel + 4, x[1].f[0]);
                WF32_g_vehicle_move(end_vel + 8, x[2].f[0]);
                ctx.edi = ctx.eax;
            }
        }
        // the next bump
        ctx.eax = R32_g_vehicle_move(s + 0x28) + 1;
        W32_g_vehicle_move(s + 0x28, ctx.eax);
        if (!(int32_t(ctx.eax) < 4)) {
            ctx.esi = R32_g_vehicle_move(s + 0x10);
            break;
        }
    }
    // with gravity the velocity ends as the end velocity
    ctx.eax = arg(1);
    if (ctx.eax != 0) {
        x[0] = Low(F32_g_vehicle_move(end_vel));
        WF32_g_vehicle_move(ctx.esi, x[0].f[0]);
        x[0] = Low(F32_g_vehicle_move(end_vel + 4));
        WF32_g_vehicle_move(pos + 0x44, x[0].f[0]);
        x[0] = Low(F32_g_vehicle_move(end_vel + 8));
        WF32_g_vehicle_move(pos + 0x48, x[0].f[0]);
    }
    if (R32_g_vehicle_move(s + 0x1C) != 0) return leave(0);
    return leave(R32_g_vehicle_move(s + 0x28) != 0 ? 1u : 0u);
}

// self, triangles, brushes, entities, point, radius and out on the stack
DECOMP_FUNC(00259DF0) {
    decomp::Vehicle_ClipAgainstEntities(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the entity in ebx; msec, move and force on the stack
DECOMP_FUNC(0025BD10) {
    decomp::Vehicle_SlideMove(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the entity, gravity and msec on the stack
DECOMP_FUNC(002611E0) {
    decomp::Vehicle_PlaneSlideMove(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

X86Xmm Load_veh_controller(uint32_t a) { return kernel::G<X86Xmm>(a); }

// a 12-byte row into a 16-byte frame slot (its fourth lane kept)
void Copy3(uint32_t dst, uint32_t src) {
    W32(dst, R32(src));
    W32(dst + 4, R32(src + 4));
    W32(dst + 8, R32(src + 8));
}

void Copy4(uint32_t dst, uint32_t src) {
    for (uint32_t i = 0; i < 16; i += 4) W32(dst + i, R32(src + i));
}

// rep movsd of three 16-byte rows
void Copy12(uint32_t dst, uint32_t src) {
    for (uint32_t i = 0; i < 48; i += 4) W32(dst + i, R32(src + i));
}

X86Xmm Splat_veh_controller(const X86Xmm& v, int lane) {  // shufps v, v, lane * 0x55
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.u[i] = v.u[lane];
    return r;
}

X86Xmm Mul_veh_controller(const X86Xmm& a, const X86Xmm& b) {  // mulps a, b
    X86Xmm r;
    for (int i = 0; i < 4; i++) {
        const float x = a.f[i], y = b.f[i];
        r.f[i] = x * y;
    }
    return r;
}

X86Xmm Add_veh_controller(const X86Xmm& a, const X86Xmm& b) {  // addps a, b
    X86Xmm r;
    for (int i = 0; i < 4; i++) {
        const float x = a.f[i], y = b.f[i];
        r.f[i] = x + y;
    }
    return r;
}

// a rotated row: (px + py) + pz
Combo Rotate(const X86Xmm& v, const X86Xmm& r0, const X86Xmm& r1, const X86Xmm& r2) {
    Combo c;
    c.pz = Mul_veh_controller(r2, Splat_veh_controller(v, 2));
    c.py = Mul_veh_controller(r1, Splat_veh_controller(v, 1));
    c.px = Mul_veh_controller(r0, Splat_veh_controller(v, 0));
    c.sum = Add_veh_controller(c.px, c.py);
    c.sum = Add_veh_controller(c.sum, c.pz);
    return c;
}

// a moved point: ((base + px) + py) + pz
Combo Translate(const X86Xmm& v, const X86Xmm& base, const X86Xmm& r0, const X86Xmm& r1, const X86Xmm& r2) {
    Combo c;
    c.pz = Mul_veh_controller(r2, Splat_veh_controller(v, 2));
    c.py = Mul_veh_controller(r1, Splat_veh_controller(v, 1));
    c.px = Mul_veh_controller(r0, Splat_veh_controller(v, 0));
    c.sum = Add_veh_controller(base, c.px);
    c.sum = Add_veh_controller(c.sum, c.py);
    c.sum = Add_veh_controller(c.sum, c.pz);
    return c;
}

// the first model of a DObj's model list (+0x24.., the first nonzero one)
uint32_t FirstModel(uint32_t models) {
    uint32_t i = 0;
    while (R32(models + 0x24 + i * 4) == 0) i++;
    return R32(models + 0x24 + i * 4);
}

// the vector constructor iterator on the frame's three rows at s + 0x80 (no effect but the call), stdcall
void ConstructRows(X86Context& c, uint32_t s, uint32_t ret) {
    Push(c, kVec4Ctor);
    Push(c, 3);
    Push(c, 0x10);
    Push(c, s + 0x80);
    CallAt(c, kVectorConstruct, ret);
}

DECOMP_FUNC(002DE420) {
    decomp::G_DObjSetBoneRotation(ctx);
    decomp::ReturnCdecl(ctx);
}

// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf_a3_r8(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}

// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a3_r8(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// Vehicle_UpdateThenTick (0022EBD0): 0xB3690 called, then on to 0x22C0F0
void Vehicle_UpdateThenTick(X86Context& c) {
    CallAt(c, 0x000B3690, 0x0022EBD5);
    return Jump(c, 0x0022C0F0);
}

DECOMP_FUNC(0022EBD0) { decomp::Vehicle_UpdateThenTick(ctx); }
