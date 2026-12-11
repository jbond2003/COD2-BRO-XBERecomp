// game / g_weapon: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include <cmath>
#include "decomp/regs.h"
#include "decomp/decomp.h"

// ---- from ai_game_small3.cpp ----
// Small actor, sentient, path, player, vehicle and game entity helpers, decompiled from drafts of tools/decomp/draft.py and checked against the original with made-up cases
// (tools/decomp/tests/ai_game_small3.h).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx, the SSE registers and the guest stack as
// the game leaves them, pushes land where the game's do, and calls are made at the game's stack depth with its
// return addresses. Each function ends with the game's own ret (or its jump into the next function, which returns
// to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Bullet_Fire (0026F670): (fire in EAX, attacker in EBX; cdecl target, spread, damage, flags): dead.
void Bullet_Fire(X86Context& c) {
    c.esp = c.esp - 0xCu;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.esp + 0x1Cu);
    Push(c, c.eax);
    c.esi = c.esp + 0xCu;
    CallAt(c, 0x00253CB0, 0x0026F685);
    c.esp = c.esp + 0x4u;
    if (c.ebx == 0) {
        c.ecx = R32(0x95F534u);
        c.edx = R32(c.ecx + 0x8u);
        c.eax = R32(c.edx + 0x224u);
        goto loc_0026F6A3;
    }
    c.eax = R32(c.ebx + 0x224u);
loc_0026F6A3:
    c.ecx = R32(c.esp + 0x24u);
    c.edx = R32(c.esp + 0x20u);
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, c.edi);
    Push(c, 0x0u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x2Cu);
    c.ecx = c.esp + 0x1Cu;
    Push(c, c.ecx);
    c.edi = c.edi + 0x24u;
    Push(c, c.edi);
    Push(c, c.edx);
    Push(c, c.eax);
    CallAt(c, 0x0026F0A0, 0x0026F6C5);
    c.esp = c.esp + 0x24u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0026F670) { decomp::Bullet_Fire(ctx); }

// ---- from bg_misc.cpp ----
// Shared player code of the game module: weapon lookups and ammo, the player's inventory slots, the pmove helpers
// (pm at 0x0092eff4, its player state first), player events, the player state copied into its entity state, the move
// scale, weapon spread and a trajectory's position and velocity.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

// Bullet_RandomSpreadFixed: the end of a bullet with spread, from the axis and start in edi (forward, right, up,
// then the start at +0x24) into esi: the start plus forward times the range (0x0083f010) plus right and up times
// the spread circle's point, its radius tan(spread degrees, stack 0) times the range times a random fraction, its
// angle random. In the game's frame: tan's result and then cos in the spread's slot, sin at -8, the fraction at
// -0xc, the radius at -4. eax and ecx are left at the sin and cos slots
void Bullet_RandomSpreadFixed(uint32_t out, uint32_t axis) {
    X86Context& ctx = *t_ctx;
    X86Context& c = ctx;
    const uint32_t entry = c.esp;
    struct EspGuard {
        uint32_t e;
        ~EspGuard() { t_ctx->esp = e; }
    } keep{entry};
    const uint32_t frame = entry - 0x0C;
    c.esp = frame;
    const uint32_t spread_slot = entry + 4, sin_slot = entry - 8, frac_slot = entry - 0x0C, radius_slot = entry - 4;
    double a = X87(double(at<float>(spread_slot, 0)) * double(g(0x0083ED00)));
    a = X87(a / double(g(0x0083EB60)));
    x87_push(c, a);
    Call(0x0033AF10, {});
    at<float>(spread_slot, 0) = float(X87_ST(0));
    x87_pop(c);
    const double r = X87(double(at<float>(spread_slot, 0)) * double(g(0x0083F010)));
    at<float>(radius_slot, 0) = float(r);
    float angle = float(Wrap(Call(0x001EFCC0, {})));
    angle = angle / g(0x0083EBC8);
    angle = angle * g(0x0083EBCC);
    at<float>(spread_slot, 0) = angle;
    float frac = float(Wrap(Call(0x001EFCC0, {})));
    frac = frac / g(0x0083EBC8);
    at<float>(frac_slot, 0) = frac;
    float rad = at<float>(spread_slot, 0);
    rad = rad * g(0x0083ED00);
    rad = rad / g(0x0083EB60);
    CallRegs(0x000110F0, {{&X86Context::eax, sin_slot}, {&X86Context::ecx, spread_slot}}, {Bits(rad)});
    c.eax = sin_slot;
    c.ecx = spread_slot;
    float x3 = at<float>(axis, 0);
    float x2 = at<float>(frac_slot, 0);
    float x0 = at<float>(spread_slot, 0);
    float x1 = at<float>(sin_slot, 0);
    x0 = x0 * x2;
    x1 = x1 * x2;
    x2 = at<float>(radius_slot, 0);
    x0 = x0 * x2;
    x1 = x1 * x2;
    x2 = g(0x0083F010);
    x3 = x3 * x2;
    x3 = x3 + at<float>(axis, 0x24);
    at<float>(out, 0) = x3;
    x3 = at<float>(axis, 4);
    x3 = x3 * x2;
    x3 = x3 + at<float>(axis, 0x28);
    at<float>(out, 4) = x3;
    x3 = at<float>(axis, 8);
    x3 = x3 * x2;
    x3 = x3 + at<float>(axis, 0x2C);
    at<float>(out, 8) = x3;
    x2 = at<float>(axis, 0x0C);
    x2 = x2 * x0;
    x2 = x2 + at<float>(out, 0);
    at<float>(out, 0) = x2;
    x2 = at<float>(axis, 0x10);
    x2 = x2 * x0;
    x2 = x2 + at<float>(out, 4);
    at<float>(out, 4) = x2;
    x2 = at<float>(axis, 0x14);
    x2 = x2 * x0;
    x2 = x2 + x3;
    at<float>(out, 8) = x2;
    x0 = at<float>(axis, 0x18);
    x0 = x0 * x1;
    x0 = x0 + at<float>(out, 0);
    at<float>(out, 0) = x0;
    x0 = at<float>(axis, 0x1C);
    x0 = x0 * x1;
    x0 = x0 + at<float>(out, 4);
    at<float>(out, 4) = x0;
    x0 = at<float>(axis, 0x20);
    x0 = x0 * x1;
    x0 = x0 + x2;
    at<float>(out, 8) = x0;
    const float xs[4] = {x0, x1, x2, x3};
    for (uint32_t i = 0; i < 4; i++) {
        c.xmm[i] = X86Xmm{};
        c.xmm[i].f[0] = xs[i];
    }
}
}  // namespace

// the end in esi, the axis and start in edi; the spread in degrees on the stack
DECOMP_FUNC(002D5BF0) {
    decomp::Bullet_RandomSpreadFixed(ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// ---- from eng_small4.cpp ----
// Small stream, zone, FX/sound component, network, path node, entity and client helpers in 0x270000-0x2F3FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small4.h) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Weapon_FireBullet (002704C0): one bullet: its random spread applied to the aim and the bullet trace run (in: EAX)
void Weapon_FireBullet(X86Context& c) {
    c.esp = c.esp - 0xCu;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x1Cu);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x18u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.esp + 0x24u);
    Push(c, c.eax);
    c.esi = c.esp + 0x14u;
    CallAt(c, 0x00253CB0, 0x002704DF);
    c.eax = R32(c.ebp + 0x240u);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) goto loc_00270510;
    c.eax = R32(c.edi + 0x3Cu);
    LoadSS(c, 0, R32(c.eax + 0x808u));
    if (!(c.xmm[0].f[0] > F(0x83EAFCu))) goto loc_00270510;
    c.xmm[0].f[0] = float(int32_t(c.ebx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x808u);
    c.ebx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
loc_00270510:
    c.eax = R32(c.esp + 0x2Cu);
    if (c.eax == 0) {
        c.ecx = R32(0x95F534u);
        c.edx = R32(c.ecx + 0x8u);
        c.eax = R32(c.edx + 0x224u);
        goto loc_0027052F;
    }
    c.eax = R32(c.eax + 0x224u);
loc_0027052F:
    c.ecx = R32(c.esp + 0x30u);
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, c.edi);
    Push(c, 0x0u);
    Push(c, c.ebx);
    c.edx = c.esp + 0x24u;
    Push(c, c.edx);
    c.edi = c.edi + 0x24u;
    Push(c, c.edi);
    Push(c, c.ebp);
    Push(c, c.eax);
    CallAt(c, 0x0026FCB0, 0x00270549);
    c.esp = c.esp + 0x24u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}
}  // namespace
}  // namespace

DECOMP_FUNC(002704C0) { decomp::Weapon_FireBullet(ctx); }

// ---- from g_bullet.cpp ----
// A bullet's path through the world, with its impacts and tracers (Bullet_Trace_r): a point trace from start to end,
// the impact effect where it hit (or a tracer when the surface takes none or the target is on the shooter's team), then
// on through a surface the bullet goes through, or on from an entity it passes (a vehicle's rider, a teammate, a thin
// entity hit from the side) by calling itself. And the server's bullet (Weapon_BulletTrace_r): the same path with the
// AI told of it, the damage to the entity it hits, and on through a sentient at half the damage.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kBulletTrace_r = 0x0026F0A0;      // this function: its recursion goes through the game's entry
constexpr uint32_t kLocationalTrace = 0x002600C0;    // G_LocationalTrace(results, start, end, pass, mask, priority, a7)
constexpr uint32_t kVectorNormalize = 0x00297770;    // VectorNormalize (v in esi)
constexpr uint32_t kBullet = 0x0028A370;             // CG_Bullet(end, surface type; normal in eax, cent in ecx, weapon in edi)
constexpr uint32_t kMaybeSpawnTracer = 0x0027AB40;   // CG_MaybeSpawnTracer(start, end; weapon in esi)
constexpr uint32_t kEntityHandles = 0x0097A968;      // {entity, its handle's upper bits} per entity number (0x540)
constexpr uint32_t kBulletMask = 0x0280E031;         // the contents a bullet stops at
constexpr uint32_t kPriorityPlayer = 0x008DA6F0;     // the hit location priorities: weapon def +0x6d0 clear
constexpr uint32_t kPriorityOther = 0x008DA704;      // and set
constexpr uint32_t kOne = 0x0083EB20;                // 1.0
constexpr uint32_t kMinusTwo = 0x0083EC5C;           // -2.0, the reflection
constexpr uint32_t kMinCos = 0x0083EC68;             // 0.125: the least -cos of the angle a bullet goes through at
constexpr uint32_t kStep = 0x0083EC24;               // 0.25: how far past the surface it goes on (over that cos)
constexpr uint32_t kSideDistance = 0x0083ED78;       // 8.0: the least sideways offset an entity is passed at
constexpr uint32_t kWeapon_BulletTrace_r = 0x0026FCB0;  // Weapon_BulletTrace_r: its recursion through the game's entry
constexpr uint32_t kPointEvent = 0x00214A90;   // stdcall (ent, 10, point, 0; team bits in eax): an AI event, a shot
constexpr uint32_t kLineEvent = 0x00204390;    // stdcall (ent, 0x10, team bits, start, end, 0): an AI event, a bullet
constexpr uint32_t kEntityTrace = 0x0025D960;  // (results, start, end, ent, damage, 1 or 2): the trace against entities
constexpr uint32_t kEntityTest = 0x0024BAD0;   // (ent in ecx): nonzero takes no impact
constexpr uint32_t kEntHandleToEnt = 0x00013860;           // G_EntHandleToEnt (the handle's address in eax)
constexpr uint32_t kBulletTracerAndWhizBy = 0x00289270;    // CG_BulletTracerAndWhizBy(handle, end, weapon; tag in eax)
constexpr uint32_t kDamage = 0x00250340;       // G_Damage(targ, inflictor, attacker, dir, damage, dflags, mod, hit
                                               // location, weapon; trace in eax)
constexpr uint32_t kTracerTag = 0x008DA6E0;    // the tag name CG_BulletTracerAndWhizBy gets

uint32_t R32_g_bullet(uint32_t a) { return kernel::R32(a); }
void W32_g_bullet(uint32_t a, uint32_t v) { kernel::W32(a, v); }
float F32(uint32_t a) { return title_global<float>(a); }

// movss loads (the upper lanes cleared) and stores; four lanes for movaps
void Ld(X86Xmm& r, uint32_t a) {
    r.u[0] = R32_g_bullet(a);
    r.u[1] = r.u[2] = r.u[3] = 0;
}
void St(uint32_t a, const X86Xmm& r) { W32_g_bullet(a, r.u[0]); }
X86Xmm Load4(uint32_t a) {
    X86Xmm v;
    for (uint32_t i = 0; i < 4; i++) v.u[i] = R32_g_bullet(a + i * 4);
    return v;
}
void Store4(uint32_t a, const X86Xmm& v) {
    for (uint32_t i = 0; i < 4; i++) W32_g_bullet(a + i * 4, v.u[i]);
}

// a call at the game's esp with its return address: the arguments pushed below esp, the registers as they stand in
// ctx; they, the xmm and the x87 registers come back as the callee leaves them
void GameCall(uint32_t esp, uint32_t ret, uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    c.esp = esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        W32_g_bullet(c.esp, *--p);
    }
    c.esp -= 4;
    W32_g_bullet(c.esp, ret);
    X86GuestFp guest_fp(c);
    x86_icall(c, kernel::g_base, fn);
}
}  // namespace

// Bullet_Trace_r(pass, cent, start, end, a4, depth, bullet, a7, a8): the shooter's centity, start (moved along as the
// bullet goes through surfaces), end; bullet +0x3c its weapon def (+0 the weapon number, +0x6d0 which hit location
// priorities), +0 and +4 the shot's forward x and y; a4 and a7 handed down; a8 handed to the trace, cleared past the
// first surface. Up to depth 12, in a loop:
// - G_LocationalTrace (results at s+0x30: end position, +0x10 normal, +0x20 fraction, +0x24 surface flags, +0x28 its
//   bit 0x10 the surface lets bullets through, +0x30 the entity's handle); the entity hit, when its handle is current.
// - A hit (fraction under 1): its direction reflected about the normal (s+0x24; nothing reads it after). Surface flag
//   4 (no impact), or the entity's team (+0x244, +4) the shooter's (cent +0x240 set, its +0x244): a tracer from start
//   to the hit. Else CG_Bullet at the hit with the surface type (flags bits 20-24; 7 for an entity with +0x29c set that
//   has +0x23c, or a team with surface flags 0). A miss: a tracer from start to end.
// - Bit 0x10 of the result: start is set past the surface (0.25 / -cos along the shot, the hit itself when the shot
//   grazes it, -cos under 0.125), depth one more, a8 cleared, and again.
// - Else an entity hit with +0x29c set is passed by calling itself from the hit with its +0x224 as the pass number:
//   the shooter's vehicle (cent +0x240 set, its +0x3cc pointing at the entity), a teammate, or one whose +0x23c (its
//   origin) is more than 8 units to the side of the shot.
// The frame (0x104 bytes, aligned) and its locals, the calls and their registers are the game's, as are the
// registers it leaves
void Bullet_Trace_r(uint32_t entry) {
    X86Context& ctx = *t_ctx;
    X86Xmm* x = ctx.xmm;
    uint32_t &eax = ctx.eax, &ecx = ctx.ecx, &edx = ctx.edx, &ebx = ctx.ebx, &esi = ctx.esi, &edi = ctx.edi;
    // push ebp; mov ebp, esp; and esp, -16; sub esp, 0x104; push ebx; push esi; push edi
    const uint32_t frame = entry - 4;
    W32_g_bullet(frame, ctx.ebp);
    ctx.ebp = frame;
    const uint32_t s = (frame & ~15u) - 0x110;
    auto arg = [&](uint32_t i) { return R32_g_bullet(frame + 8 + i * 4); };
    W32_g_bullet(s + 8, ebx);
    ebx = arg(2);  // start
    W32_g_bullet(s + 4, esi);
    W32_g_bullet(s, edi);
    ctx.esp = s;

    // the trace results and the entity hit
    const uint32_t trace = s + 0x30, endpos = s + 0x30, normal = s + 0x40, fraction = s + 0x50, flags = s + 0x54;
    const uint32_t hit_ent = s + 0x14;

    bool too_deep = false;
    for (;;) {
        ecx = arg(5);
        eax = 0;
        W32_g_bullet(s + 0x60, 0);
        W32_g_bullet(s + 0x64, 0);
        if (int32_t(ecx) > 12) {
            too_deep = true;
            break;
        }

        // the trace: end at s+0x100, start at s+0xc0 (16-byte vectors whose fourth lane is a copy of x)
        esi = arg(6);
        ecx = R32_g_bullet(esi + 0x3C);
        eax = R32_g_bullet(ecx + 0x6D0) != 0 ? kPriorityOther : kPriorityPlayer;
        edx = arg(8);
        edi = arg(3);
        Ld(x[0], edi);
        Ld(x[1], edi + 8);
        Ld(x[2], edi + 4);
        const uint32_t priority = eax;
        St(s + 0x8C, x[0]);
        St(s + 0x80, x[0]);
        eax = arg(0);
        St(s + 0x88, x[1]);
        Ld(x[1], ebx + 8);
        St(s + 0x84, x[2]);
        x[0] = Load4(s + 0x80);
        Ld(x[2], ebx + 4);
        ecx = s + 0x100;
        Store4(s + 0x100, x[0]);
        Ld(x[0], ebx);
        edx = s + 0xC0;
        St(s + 0xAC, x[0]);
        St(s + 0xA8, x[1]);
        St(s + 0xA4, x[2]);
        St(s + 0xA0, x[0]);
        x[0] = Load4(s + 0xA0);
        eax = trace;
        Store4(s + 0xC0, x[0]);
        GameCall(s, 0x0026F18F, kLocationalTrace, {trace, s + 0xC0, s + 0x100, arg(0), kBulletMask, priority, arg(8)});
        ecx = R32_g_bullet(s + 0x60);
        eax = ecx & 0xFFF;
        ctx.esp = s;
        W32_g_bullet(hit_ent, 0);
        if (int32_t(eax) < 0x540) {
            edx = R32_g_bullet(eax * 8 + kEntityHandles + 4);
            ecx >>= 12;
            if (ecx == edx) {
                ecx = R32_g_bullet(eax * 8 + kEntityHandles);
                W32_g_bullet(hit_ent, ecx);
            }
        }

        x[0].f[0] = g(kOne);  // comiss 1.0, fraction
        const bool hit = x[0].f[0] > F32(fraction);
        Ld(x[0], edi);
        bool tracer;  // a tracer from start to the hit (else the impact)
        if (hit) {
            // the shot's direction, normalized, reflected about the normal
            x[0].f[0] = x[0].f[0] - F32(ebx);
            St(s + 0x24, x[0]);
            Ld(x[0], edi + 4);
            x[0].f[0] = x[0].f[0] - F32(ebx + 4);
            St(s + 0x28, x[0]);
            Ld(x[0], edi + 8);
            x[0].f[0] = x[0].f[0] - F32(ebx + 8);
            esi = s + 0x24;
            St(s + 0x2C, x[0]);
            GameCall(s, 0x0026F20F, kVectorNormalize, {});
            ctx.esp = s;
            Ld(x[6], normal + 8);
            Ld(x[1], s + 0x2C);
            Ld(x[5], normal + 4);
            Ld(x[2], s + 0x28);
            Ld(x[4], normal);
            eax = R32_g_bullet(flags);
            x[0] = x[6];
            x[3] = x[5];
            x[0].f[0] = x[0].f[0] * x[1].f[0];
            x[3].f[0] = x[3].f[0] * x[2].f[0];
            x[0].f[0] = x[0].f[0] + x[3].f[0];
            Ld(x[3], s + 0x24);
            x[7] = x[4];
            x[7].f[0] = x[7].f[0] * x[3].f[0];
            x[0].f[0] = x[0].f[0] + x[7].f[0];
            x[0].f[0] = x[0].f[0] * g(kMinusTwo);
            x[4].f[0] = x[4].f[0] * x[0].f[0];
            x[5].f[0] = x[5].f[0] * x[0].f[0];
            x[6].f[0] = x[6].f[0] * x[0].f[0];
            x[4].f[0] = x[4].f[0] + x[3].f[0];
            x[5].f[0] = x[5].f[0] + x[2].f[0];
            x[6].f[0] = x[6].f[0] + x[1].f[0];
            St(s + 0x24, x[4]);
            St(s + 0x28, x[5]);
            St(s + 0x2C, x[6]);
            tracer = (eax & 4) != 0;  // no impact
            if (!tracer) {
                edx = R32_g_bullet(hit_ent);
                if (edx != 0) {
                    ecx = R32_g_bullet(edx + 0x244);
                    if (ecx != 0) {
                        esi = arg(1);
                        if (R32_g_bullet(esi + 0x240) != 0) {
                            edx = R32_g_bullet(esi + 0x244);
                            esi = R32_g_bullet(ecx + 4);
                            tracer = esi == R32_g_bullet(edx + 4);  // the shooter's team
                            edx = R32_g_bullet(hit_ent);
                        }
                    }
                    if (!tracer) {
                        esi = R32_g_bullet(edx + 0x23C);
                        if (esi != 0 || (ecx != 0 && eax == 0)) {
                            ecx = R32_g_bullet(edx + 0x29C);
                            if (ecx != 0) {
                                eax = 0x700000;
                                W32_g_bullet(flags, eax);
                            }
                        }
                    }
                }
            }
            if (!tracer) {
                // the impact: CG_Bullet(end position, surface type)
                eax = uint32_t(int32_t(eax) >> 20) & 0x1F;
                const uint32_t surface = eax;
                eax = arg(6);
                ecx = R32_g_bullet(eax + 0x3C);
                edi = R32_g_bullet(ecx);
                ecx = arg(1);
                edx = endpos;
                eax = normal;
                GameCall(s, 0x0026F2FF, kBullet, {endpos, surface});
                edi = arg(3);
            } else {
                // start at s+0xf0
                Ld(x[0], ebx);
                Ld(x[1], ebx + 8);
                Ld(x[2], ebx + 4);
                eax = arg(6);
                ecx = R32_g_bullet(eax + 0x3C);
                St(s + 0xBC, x[0]);
                St(s + 0xB8, x[1]);
                St(s + 0xB4, x[2]);
                St(s + 0xB0, x[0]);
                x[0] = Load4(s + 0xB0);
                Store4(s + 0xF0, x[0]);
                edx = endpos;
                eax = s + 0xF0;
            }
        } else {
            // a miss: end at s+0xd0, start at s+0xe0
            tracer = true;
            Ld(x[1], edi + 8);
            Ld(x[2], edi + 4);
            ecx = R32_g_bullet(esi + 0x3C);
            St(s + 0x7C, x[0]);
            St(s + 0x70, x[0]);
            St(s + 0x78, x[1]);
            Ld(x[1], ebx + 8);
            St(s + 0x74, x[2]);
            x[0] = Load4(s + 0x70);
            Ld(x[2], ebx + 4);
            Store4(s + 0xD0, x[0]);
            Ld(x[0], ebx);
            St(s + 0x9C, x[0]);
            St(s + 0x98, x[1]);
            St(s + 0x94, x[2]);
            St(s + 0x90, x[0]);
            x[0] = Load4(s + 0x90);
            Store4(s + 0xE0, x[0]);
            edx = s + 0xD0;
            eax = s + 0xE0;
        }
        if (tracer) {
            esi = R32_g_bullet(ecx);  // the weapon number
            GameCall(s, 0x0026F3EA, kMaybeSpawnTracer, {eax, edx});
        }
        eax = (eax & 0xFFFFFF00u) | title_global<uint8_t>(trace + 0x28);
        ctx.esp = s;
        if (!(eax & 0x10)) break;

        // through the surface: start just past it, along the shot
        Ld(x[0], edi);
        x[0].f[0] = x[0].f[0] - F32(ebx);
        St(s + 0x18, x[0]);
        Ld(x[0], edi + 4);
        x[0].f[0] = x[0].f[0] - F32(ebx + 4);
        St(s + 0x1C, x[0]);
        Ld(x[0], edi + 8);
        x[0].f[0] = x[0].f[0] - F32(ebx + 8);
        esi = s + 0x18;
        St(s + 0x20, x[0]);
        GameCall(s, 0x0026F430, kVectorNormalize, {});
        ctx.esp = s;
        Ld(x[3], s + 0x20);
        Ld(x[0], normal + 8);
        Ld(x[4], s + 0x1C);
        Ld(x[1], normal + 4);
        Ld(x[5], s + 0x18);
        x[2] = X86Xmm{};
        x[1].f[0] = x[1].f[0] * x[4].f[0];
        x[0].f[0] = x[0].f[0] * x[3].f[0];
        x[0].f[0] = x[0].f[0] + x[1].f[0];
        Ld(x[1], normal);
        x[1].f[0] = x[1].f[0] * x[5].f[0];
        x[0].f[0] = x[0].f[0] + x[1].f[0];
        x[1] = x[2];
        x[1].f[0] = x[1].f[0] - x[0].f[0];  // -cos
        if (x[1].f[0] >= g(kMinCos)) {  // comiss; jb (below or unordered) takes 0
            Ld(x[0], kStep);
            x[0].f[0] = x[0].f[0] / x[1].f[0];
        } else {
            x[0] = x[2];
        }
        eax = arg(5);
        x[1] = x[0];
        x[1].f[0] = x[1].f[0] * x[5].f[0];
        x[1].f[0] = x[1].f[0] + F32(endpos);
        St(ebx, x[1]);
        x[1] = x[0];
        x[1].f[0] = x[1].f[0] * x[4].f[0];
        x[1].f[0] = x[1].f[0] + F32(endpos + 4);
        x[0].f[0] = x[0].f[0] * x[3].f[0];
        x[0].f[0] = x[0].f[0] + F32(endpos + 8);
        eax++;
        St(ebx + 4, x[1]);
        St(ebx + 8, x[0]);
        St(frame + 0x28, x[2]);  // a8 = 0
        W32_g_bullet(frame + 0x1C, eax);  // depth + 1
    }

    // past an entity: Bullet_Trace_r again from the hit
    if (!too_deep) [&] {
        ebx = R32_g_bullet(hit_ent);
        if (ebx == 0) return;
        eax = R32_g_bullet(ebx + 0x29C);
        if (eax == 0) return;
        eax = arg(1);
        edx = R32_g_bullet(eax + 0x240);
        bool pass = false;
        if (edx != 0) {
            ecx = R32_g_bullet(eax + 0x3CC);
            if (ecx != 0 && R32_g_bullet(ecx) == ebx) {
                // the shooter's vehicle
                edx = arg(4);
                ecx = s + 0x18;
                pass = true;
            }
        }
        if (!pass) {
            ecx = R32_g_bullet(ebx + 0x244);
            if (ecx != 0 && edx != 0) {
                edx = R32_g_bullet(eax + 0x244);
                ecx = R32_g_bullet(ecx + 4);
                pass = ecx == R32_g_bullet(edx + 4);  // a teammate
            }
            if (!pass) {
                // one the shot passes to the side of: |side . (hit - its origin)| over 8, side = (fwd.y, -fwd.x, 0)
                eax = R32_g_bullet(ebx + 0x23C);
                if (eax == 0) return;
                Ld(x[0], endpos);
                x[0].f[0] = x[0].f[0] - F32(eax);
                St(s + 0x24, x[0]);
                Ld(x[0], endpos + 4);
                x[0].f[0] = x[0].f[0] - F32(eax + 4);
                St(s + 0x28, x[0]);
                Ld(x[0], endpos + 8);
                x[0].f[0] = x[0].f[0] - F32(eax + 8);
                eax = arg(6);
                St(s + 0x2C, x[0]);
                Ld(x[0], eax + 4);
                St(s + 0x18, x[0]);
                x[0] = X86Xmm{};
                x[1] = x[0];
                x[1].f[0] = x[1].f[0] - F32(eax);
                esi = s + 0x18;
                St(s + 0x1C, x[1]);
                St(s + 0x20, x[0]);
                GameCall(s, 0x0026F5BF, kVectorNormalize, {});
                ctx.esp = s;
                Ld(x[0], s + 0x20);
                x[0].f[0] = x[0].f[0] * F32(s + 0x2C);
                Ld(x[1], s + 0x1C);
                x[1].f[0] = x[1].f[0] * F32(s + 0x28);
                x[0].f[0] = x[0].f[0] + x[1].f[0];
                Ld(x[1], s + 0x18);
                x[1].f[0] = x[1].f[0] * F32(s + 0x24);
                x[0].f[0] = x[0].f[0] + x[1].f[0];
                St(s + 0x14, x[0]);
                eax = R32_g_bullet(s + 0x14) & 0x7FFFFFFF;
                W32_g_bullet(s + 0x14, eax);
                Ld(x[0], s + 0x14);
                if (!(x[0].f[0] > g(kSideDistance))) return;  // comiss; jbe
            }
            eax = arg(1);
            ecx = arg(4);
            edx = s + 0x18;
        }
        // from the hit (s+0x18), the entity's +0x224 as the pass number
        Ld(x[0], endpos);
        ebx = R32_g_bullet(ebx + 0x224);
        St(s + 0x18, x[0]);
        Ld(x[0], endpos + 4);
        St(s + 0x1C, x[0]);
        Ld(x[0], endpos + 8);
        St(s + 0x20, x[0]);
        GameCall(s, 0x0026F65A, kBulletTrace_r,
                 {ebx, eax, s + 0x18, edi, arg(4), arg(5) + 1, arg(6), arg(7), 0});
        ctx.esp = s;
    }();

    ctx.edi = R32_g_bullet(s);
    ctx.esi = R32_g_bullet(s + 4);
    ctx.ebx = R32_g_bullet(s + 8);
    ctx.ebp = R32_g_bullet(frame);
    ctx.esp = entry;
}

// Weapon_BulletTrace_r(pass, attacker, start, end, damage, depth, bullet, a7, a8): a bullet fired by the server, with
// its damage. Like Bullet_Trace_r: the attacker entity, start (moved along as the bullet goes through surfaces), end;
// bullet +0x3c its weapon def (+0 the weapon number, +0x6d0: a rifle bullet, mod 2 with dflags 0x40, else mod 1),
// +0 and +4 the shot's forward x and y; a7 handed down; a8 handed to the trace, cleared past the first surface. Up to
// depth 12, in a loop:
// - G_LocationalTrace (results at s+0x40: end position, +0x10 normal, +0x20 fraction, +0x24 surface flags, +0x28 its
//   bit 0x10 the surface lets bullets through, +0x30 the entity's handle, +0x38 the hit location); an attacker with a
//   team (+0x244, its +4) tells the AI of the shot and of the bullet's line, to the other teams; the trace against
//   entities (s+0x40 again); the entity hit, when its handle is current.
// - A hit (fraction under 1): its direction reflected about the normal (s+0x28; nothing reads it after). Surface flag
//   4 (no impact), or the entity's team the attacker's (attacker +0x240 set): a tracer from start to the hit. An
//   entity with +0x23c, or a team with surface flags 0, takes the impact unless the entity test says no (flesh, 7, when
//   it has +0x29c); else none when it has +0x23c. The impact: CG_Bullet at the hit with the surface type (flags bits
//   20-24) and the shooter's entity (pass's, else the attacker). A miss: a tracer from start to end.
// - Bit 0x10 of the result: start is set past the surface (0.25 / -cos along the shot, the hit itself when the shot
//   grazes it, -cos under 0.125), depth one more, a8 cleared, and again.
// - Else an entity hit with +0x29c set: the attacker's vehicle (attacker +0x240 set, its +0x3cc pointing at the
//   entity) or a teammate is passed by calling itself from the hit with its +0x224 (its handle) as the pass number.
//   Else it takes the damage (and, more than 8 units to the side of its origin +0x23c, the tracer and whiz-by); and a
//   rifle bullet goes on through one with +0x244 at half damage (when that is over 0).
// The frame (0x174 bytes, aligned) and its locals, the calls and their registers are the game's, as are the
// registers it leaves
void Weapon_BulletTrace_r(uint32_t entry) {
    X86Context& ctx = *t_ctx;
    X86Xmm* x = ctx.xmm;
    uint32_t &eax = ctx.eax, &ecx = ctx.ecx, &edx = ctx.edx, &ebx = ctx.ebx, &esi = ctx.esi, &edi = ctx.edi;
    // push ebp; mov ebp, esp; and esp, -16; sub esp, 0x174; push ebx; push esi; push edi
    const uint32_t frame = entry - 4;
    W32_g_bullet(frame, ctx.ebp);
    ctx.ebp = frame;
    const uint32_t s = (frame & ~15u) - 0x180;
    auto arg = [&](uint32_t i) { return R32_g_bullet(frame + 8 + i * 4); };
    W32_g_bullet(s + 8, ebx);
    ebx = arg(2);  // start
    W32_g_bullet(s + 4, esi);
    W32_g_bullet(s, edi);
    ctx.esp = s;

    // the trace results, the entity hit, the damage flags and means of death
    const uint32_t trace = s + 0x40, endpos = s + 0x40, normal = s + 0x50, fraction = s + 0x60, flags = s + 0x64;
    const uint32_t contents = s + 0x68, hit_location = s + 0x78;
    const uint32_t hit_ent = s + 0x24, dflags = s + 0x38, mod = s + 0x3C;

    // the recursion: from the hit (s+0x18), the entity's handle as the pass number
    auto recurse = [&](uint32_t pass, uint32_t damage) {
        Ld(x[0], endpos);
        St(s + 0x18, x[0]);
        Ld(x[0], endpos + 4);
        St(s + 0x1C, x[0]);
        Ld(x[0], endpos + 8);
        St(s + 0x20, x[0]);
        GameCall(s, 0x002704A8, kWeapon_BulletTrace_r,
                 {pass, edi, s + 0x18, arg(3), damage, arg(5) + 1, arg(6), arg(7), 0});
        ctx.esp = s;
    };

    for (;;) {
        eax = arg(5);
        ecx = 0;
        W32_g_bullet(trace + 0x30, 0);
        W32_g_bullet(trace + 0x34, 0);
        W32_g_bullet(dflags, 0);
        if (int32_t(eax) > 12) break;

        eax = arg(6);
        edx = R32_g_bullet(eax + 0x3C);
        eax = R32_g_bullet(edx + 0x6D0);
        if (eax != 0) {
            W32_g_bullet(mod, 2);
            W32_g_bullet(dflags, 0x40);
        } else {
            W32_g_bullet(mod, 1);
        }
        eax = eax != 0 ? kPriorityOther : kPriorityPlayer;

        // the trace: end at s+0x150, start at s+0x110 (16-byte vectors whose fourth lane is a copy of x)
        ecx = arg(8);
        esi = arg(3);
        Ld(x[0], esi);
        Ld(x[1], esi + 8);
        Ld(x[2], esi + 4);
        edx = arg(0);
        const uint32_t priority = eax;
        St(s + 0xCC, x[0]);
        St(s + 0xC0, x[0]);
        St(s + 0xC8, x[1]);
        Ld(x[1], ebx + 8);
        St(s + 0xC4, x[2]);
        x[0] = Load4(s + 0xC0);
        Ld(x[2], ebx + 4);
        eax = s + 0x150;
        Store4(s + 0x150, x[0]);
        Ld(x[0], ebx);
        ecx = s + 0x110;
        St(s + 0xAC, x[0]);
        St(s + 0xA8, x[1]);
        St(s + 0xA4, x[2]);
        St(s + 0xA0, x[0]);
        x[0] = Load4(s + 0xA0);
        edx = trace;
        Store4(s + 0x110, x[0]);
        GameCall(s, 0x0026FDC3, kLocationalTrace, {trace, s + 0x110, s + 0x150, arg(0), kBulletMask, priority, arg(8)});
        edi = arg(1);
        ecx = 0;
        ctx.esp = s;

        // the AI hear the shot and the bullet's line: every team but the attacker's (and the player's, 1 << its team,
        // when the attacker is a client)
        if (edi != 0 && (eax = R32_g_bullet(edi + 0x244)) != 0) {
            eax = R32_g_bullet(eax + 4);
            Ld(x[0], ebx);
            Ld(x[1], ebx + 8);
            Ld(x[2], ebx + 4);
            esi = 1;
            W32_g_bullet(s + 0xFC, ecx);
            W32_g_bullet(s + 0x108, ecx);
            W32_g_bullet(s + 0x10C, ecx);
            W32_g_bullet(s + 0x104, esi);
            W32_g_bullet(s + 0x100, 2);
            ecx = R32_g_bullet(s + eax * 4 + 0xFC);
            esi <<= ecx & 31;
            ecx = s + 0x170;
            St(s + 0xDC, x[0]);
            St(s + 0xD8, x[1]);
            St(s + 0xD4, x[2]);
            St(s + 0xD0, x[0]);
            x[0] = Load4(s + 0xD0);
            eax = esi;
            Store4(s + 0x170, x[0]);
            GameCall(s, 0x0026FE6F, kPointEvent, {edi, 0xA, s + 0x170, 0});
            eax = R32_g_bullet(edi + 0x23C);
            uint32_t bits;
            if (eax != 0) {
                eax = R32_g_bullet(edi + 0x244);
                ecx = R32_g_bullet(eax + 4);
                edx = 1u << (ecx & 31);
                edx |= esi;
                bits = edx;
            } else {
                eax = trace;
                bits = esi;
            }
            GameCall(s, 0x0026FEA5, kLineEvent, {edi, 0x10, bits, ebx, trace, 0});
            esi = arg(3);
        }

        // the trace against entities: start at s+0x160
        ecx = R32_g_bullet(mod);
        edx = arg(4);
        Ld(x[0], ebx);
        Ld(x[1], ebx + 8);
        Ld(x[2], ebx + 4);
        eax = trace;
        ecx = s + 0x160;
        St(s + 0xEC, x[0]);
        St(s + 0xE8, x[1]);
        St(s + 0xE4, x[2]);
        St(s + 0xE0, x[0]);
        x[0] = Load4(s + 0xE0);
        Store4(s + 0x160, x[0]);
        GameCall(s, 0x0026FF06, kEntityTrace, {edi, s + 0x160, trace, arg(4), R32_g_bullet(mod)});
        ecx = R32_g_bullet(trace + 0x30);
        eax = ecx & 0xFFF;
        ctx.esp = s;
        W32_g_bullet(hit_ent, 0);
        if (int32_t(eax) < 0x540) {
            edx = R32_g_bullet(eax * 8 + kEntityHandles + 4);
            ecx >>= 12;
            if (ecx == edx) {
                edx = R32_g_bullet(eax * 8 + kEntityHandles);
                W32_g_bullet(hit_ent, edx);
            }
        }

        x[0].f[0] = g(kOne);  // comiss 1.0, fraction
        const bool hit = x[0].f[0] > F32(fraction);
        Ld(x[0], esi);
        bool tracer = false;  // a tracer from start to the hit (else the impact, or nothing)
        bool impact = false;
        if (hit) {
            // the shot's direction, normalized, reflected about the normal
            x[0].f[0] = x[0].f[0] - F32(ebx);
            St(s + 0x28, x[0]);
            Ld(x[0], esi + 4);
            x[0].f[0] = x[0].f[0] - F32(ebx + 4);
            St(s + 0x2C, x[0]);
            Ld(x[0], esi + 8);
            x[0].f[0] = x[0].f[0] - F32(ebx + 8);
            esi = s + 0x28;
            St(s + 0x30, x[0]);
            GameCall(s, 0x0026FF89, kVectorNormalize, {});
            ctx.esp = s;
            Ld(x[6], normal + 8);
            Ld(x[1], s + 0x30);
            Ld(x[5], normal + 4);
            Ld(x[2], s + 0x2C);
            Ld(x[4], normal);
            const bool no_impact = (title_global<uint8_t>(flags) & 4) != 0;
            x[0] = x[6];
            x[3] = x[5];
            x[0].f[0] = x[0].f[0] * x[1].f[0];
            x[3].f[0] = x[3].f[0] * x[2].f[0];
            x[0].f[0] = x[0].f[0] + x[3].f[0];
            Ld(x[3], s + 0x28);
            x[7] = x[4];
            x[7].f[0] = x[7].f[0] * x[3].f[0];
            x[0].f[0] = x[0].f[0] + x[7].f[0];
            x[0].f[0] = x[0].f[0] * g(kMinusTwo);
            x[4].f[0] = x[4].f[0] * x[0].f[0];
            x[5].f[0] = x[5].f[0] * x[0].f[0];
            x[6].f[0] = x[6].f[0] * x[0].f[0];
            x[4].f[0] = x[4].f[0] + x[3].f[0];
            x[5].f[0] = x[5].f[0] + x[2].f[0];
            x[6].f[0] = x[6].f[0] + x[1].f[0];
            St(s + 0x28, x[4]);
            St(s + 0x2C, x[5]);
            St(s + 0x30, x[6]);
            if (no_impact) {
                tracer = true;
            } else {
                esi = R32_g_bullet(hit_ent);
                if (esi == 0) {
                    impact = true;
                } else [&] {
                    eax = R32_g_bullet(esi + 0x244);
                    if (eax != 0) {
                        ecx = R32_g_bullet(edi + 0x240);
                        if (ecx != 0) {
                            ecx = R32_g_bullet(edi + 0x244);
                            edx = R32_g_bullet(eax + 4);
                            if (edx == R32_g_bullet(ecx + 4)) {  // the attacker's team
                                tracer = true;
                                return;
                            }
                        }
                    }
                    ecx = R32_g_bullet(esi + 0x23C);
                    if (ecx != 0 || (eax != 0 && (eax = R32_g_bullet(flags)) == 0)) {
                        ecx = esi;
                        GameCall(s, 0x00270052, kEntityTest, {});
                        ctx.esp = s;
                        if (eax != 0) return;
                        eax = R32_g_bullet(esi + 0x29C);
                        if (eax == 0) return;
                        W32_g_bullet(flags, 0x700000);  // flesh
                    }
                    eax = R32_g_bullet(esi + 0x23C);
                    impact = eax == 0;
                }();
            }
        } else {
            // a miss: a tracer from start to end (end at s+0x120, start at s+0x130)
            Ld(x[1], esi + 8);
            Ld(x[2], esi + 4);
            edx = arg(6);
            eax = R32_g_bullet(edx + 0x3C);
            esi = R32_g_bullet(eax);  // the weapon number
            St(s + 0x9C, x[0]);
            St(s + 0x90, x[0]);
            St(s + 0x98, x[1]);
            Ld(x[1], ebx + 8);
            St(s + 0x94, x[2]);
            x[0] = Load4(s + 0x90);
            Ld(x[2], ebx + 4);
            Store4(s + 0x120, x[0]);
            Ld(x[0], ebx);
            ecx = s + 0x120;
            St(s + 0xBC, x[0]);
            St(s + 0xB8, x[1]);
            St(s + 0xB4, x[2]);
            St(s + 0xB0, x[0]);
            x[0] = Load4(s + 0xB0);
            edx = s + 0x130;
            Store4(s + 0x130, x[0]);
            GameCall(s, 0x002701AF, kMaybeSpawnTracer, {s + 0x130, s + 0x120});
            esi = R32_g_bullet(hit_ent);
            ctx.esp = s;
        }
        if (impact) {
            // the impact: CG_Bullet(end position, surface type), the shooter's entity in ecx
            eax = frame + 8;
            GameCall(s, 0x00270086, kEntHandleToEnt, {});
            ecx = eax;
            eax = R32_g_bullet(flags);
            if (ecx == 0) ecx = edi;
            eax = uint32_t(int32_t(eax) >> 20) & 0x1F;
            const uint32_t surface = eax;
            eax = arg(6);
            edx = R32_g_bullet(eax + 0x3C);
            edi = R32_g_bullet(edx);
            eax = normal;
            GameCall(s, 0x002700AE, kBullet, {endpos, surface});
            edi = arg(1);
            esi = R32_g_bullet(hit_ent);
            ctx.esp = s;
        } else if (tracer) {
            // start at s+0x140
            Ld(x[0], ebx);
            ecx = arg(6);
            Ld(x[1], ebx + 8);
            Ld(x[2], ebx + 4);
            edx = R32_g_bullet(ecx + 0x3C);
            esi = R32_g_bullet(edx);  // the weapon number
            eax = endpos;
            St(s + 0x8C, x[0]);
            St(s + 0x88, x[1]);
            St(s + 0x84, x[2]);
            St(s + 0x80, x[0]);
            x[0] = Load4(s + 0x80);
            ecx = s + 0x140;
            Store4(s + 0x140, x[0]);
            GameCall(s, 0x002701AF, kMaybeSpawnTracer, {s + 0x140, endpos});
            esi = R32_g_bullet(hit_ent);
            ctx.esp = s;
        }

        if (!(title_global<uint8_t>(contents) & 0x10)) {
            // the entity hit
            if (esi == 0) break;
            eax = R32_g_bullet(esi + 0x29C);
            if (eax == 0) break;
            ecx = R32_g_bullet(edi + 0x240);
            if (ecx != 0) {
                eax = R32_g_bullet(edi + 0x3CC);
                if (eax != 0 && R32_g_bullet(eax) == esi) {
                    // the attacker's vehicle: passed
                    eax = arg(7);
                    ecx = arg(6);
                    edx = arg(5) + 1;
                    eax = arg(4);
                    ecx = arg(3);
                    edx = s + 0x18;
                    esi = R32_g_bullet(esi + 0x224);
                    recurse(esi, arg(4));
                    break;
                }
            }
            eax = R32_g_bullet(esi + 0x244);
            if (eax != 0 && ecx != 0) {
                ecx = R32_g_bullet(edi + 0x244);
                edx = R32_g_bullet(eax + 4);
                if (edx == R32_g_bullet(ecx + 4)) {
                    // a teammate: passed
                    eax = arg(4);
                    ecx = arg(3);
                    edx = s + 0x18;
                    esi = R32_g_bullet(esi + 0x224);
                    recurse(esi, arg(4));
                    break;
                }
            }
            ebx = R32_g_bullet(esi + 0x23C);
            if (ebx != 0) {
                // |side . (hit - its origin)|, side = (fwd.y, -fwd.x, 0): over 8, the tracer and whiz-by
                Ld(x[0], endpos);
                eax = arg(6);
                esi = ebx;
                x[0].f[0] = x[0].f[0] - F32(esi);
                St(s + 0x28, x[0]);
                Ld(x[0], endpos + 4);
                x[0].f[0] = x[0].f[0] - F32(esi + 4);
                St(s + 0x2C, x[0]);
                Ld(x[0], endpos + 8);
                x[0].f[0] = x[0].f[0] - F32(esi + 8);
                St(s + 0x30, x[0]);
                Ld(x[0], eax + 4);
                St(s + 0x18, x[0]);
                x[0] = X86Xmm{};
                x[1] = x[0];
                x[1].f[0] = x[1].f[0] - F32(eax);
                esi = s + 0x18;
                St(s + 0x1C, x[1]);
                St(s + 0x20, x[0]);
                GameCall(s, 0x00270374, kVectorNormalize, {});
                ctx.esp = s;
                Ld(x[0], s + 0x20);
                x[0].f[0] = x[0].f[0] * F32(s + 0x30);
                Ld(x[1], s + 0x1C);
                x[1].f[0] = x[1].f[0] * F32(s + 0x2C);
                x[0].f[0] = x[0].f[0] + x[1].f[0];
                Ld(x[1], s + 0x18);
                x[1].f[0] = x[1].f[0] * F32(s + 0x28);
                x[0].f[0] = x[0].f[0] + x[1].f[0];
                St(s + 0x34, x[0]);
                eax = R32_g_bullet(s + 0x34) & 0x7FFFFFFF;
                W32_g_bullet(s + 0x34, eax);
                Ld(x[0], s + 0x34);
                if (x[0].f[0] > g(kSideDistance)) {  // comiss; jbe
                    // passed to the side
                    ecx = R32_g_bullet(hit_ent);
                    eax = R32_g_bullet(ecx + 0x224);
                    edx = arg(3);
                    ecx = s + 0x18;
                    recurse(eax, arg(4));
                    break;
                }
                esi = R32_g_bullet(hit_ent);
                ebx = arg(6);
                edx = R32_g_bullet(ebx + 0x3C);
                eax = R32_g_bullet(edx);
                edx = arg(0);
                const uint32_t weapon = eax;
                eax = R32_g_bullet(kTracerTag);
                ecx = endpos;
                GameCall(s, 0x00270413, kBulletTracerAndWhizBy, {edx, endpos, weapon});
                ctx.esp = s;
            } else {
                ebx = arg(6);
            }

            // the damage
            eax = R32_g_bullet(ebx + 0x3C);
            ecx = R32_g_bullet(eax);
            edx = R32_g_bullet(hit_location);
            eax = R32_g_bullet(mod);
            {
                const uint32_t weapon = ecx, location = edx, means = eax;
                ecx = R32_g_bullet(dflags);
                edx = arg(4);
                eax = trace;
                GameCall(s, 0x00270441, kDamage, {esi, edi, edi, ebx, edx, ecx, means, location, weapon});
            }
            eax = R32_g_bullet(esi + 0x244);
            ctx.esp = s;
            if (eax == 0) break;
            if (!(title_global<uint8_t>(dflags) & 0x40)) break;
            // a rifle bullet goes on through a sentient at half the damage
            eax = arg(4);
            edx = uint32_t(int32_t(eax) >> 31);
            eax -= edx;
            eax = uint32_t(int32_t(eax) >> 1);
            if (int32_t(eax) <= 0) break;
            const uint32_t half = eax;
            ecx = arg(7);
            edx = arg(5) + 1;
            eax = arg(3);
            ecx = s + 0x18;
            esi = R32_g_bullet(esi + 0x224);
            recurse(esi, half);
            break;
        }

        // through the surface: start just past it, along the shot
        eax = arg(3);
        Ld(x[0], eax);
        x[0].f[0] = x[0].f[0] - F32(ebx);
        St(s + 0x18, x[0]);
        Ld(x[0], eax + 4);
        x[0].f[0] = x[0].f[0] - F32(ebx + 4);
        St(s + 0x1C, x[0]);
        Ld(x[0], eax + 8);
        x[0].f[0] = x[0].f[0] - F32(ebx + 8);
        esi = s + 0x18;
        St(s + 0x20, x[0]);
        GameCall(s, 0x002701FB, kVectorNormalize, {});
        ctx.esp = s;
        Ld(x[3], s + 0x20);
        Ld(x[0], normal + 8);
        Ld(x[4], s + 0x1C);
        Ld(x[1], normal + 4);
        Ld(x[5], s + 0x18);
        x[2] = X86Xmm{};
        x[1].f[0] = x[1].f[0] * x[4].f[0];
        x[0].f[0] = x[0].f[0] * x[3].f[0];
        x[0].f[0] = x[0].f[0] + x[1].f[0];
        Ld(x[1], normal);
        x[1].f[0] = x[1].f[0] * x[5].f[0];
        x[0].f[0] = x[0].f[0] + x[1].f[0];
        x[1] = x[2];
        x[1].f[0] = x[1].f[0] - x[0].f[0];  // -cos
        if (x[1].f[0] >= g(kMinCos)) {  // comiss; jb (below or unordered) takes 0
            Ld(x[0], kStep);
            x[0].f[0] = x[0].f[0] / x[1].f[0];
        } else {
            x[0] = x[2];
        }
        eax = arg(5);
        x[1] = x[0];
        x[1].f[0] = x[1].f[0] * x[5].f[0];
        x[1].f[0] = x[1].f[0] + F32(endpos);
        St(ebx, x[1]);
        x[1] = x[0];
        x[1].f[0] = x[1].f[0] * x[4].f[0];
        x[1].f[0] = x[1].f[0] + F32(endpos + 4);
        x[0].f[0] = x[0].f[0] * x[3].f[0];
        x[0].f[0] = x[0].f[0] + F32(endpos + 8);
        eax++;
        St(ebx + 4, x[1]);
        St(ebx + 8, x[0]);
        St(frame + 0x28, x[2]);  // a8 = 0
        W32_g_bullet(frame + 0x1C, eax);  // depth + 1
    }

    ctx.edi = R32_g_bullet(s);
    ctx.esi = R32_g_bullet(s + 4);
    ctx.ebx = R32_g_bullet(s + 8);
    ctx.ebp = R32_g_bullet(frame);
    ctx.esp = entry;
}
}  // namespace

// pass, cent, start, end, a4, depth, bullet, a7, a8 on the stack
DECOMP_FUNC(0026F0A0) {
    decomp::Bullet_Trace_r(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// pass, attacker, start, end, damage, depth, bullet, a7, a8 on the stack
DECOMP_FUNC(0026FCB0) {
    decomp::Weapon_BulletTrace_r(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// ---- from g_melee.cpp ----
// A melee attack (Weapon_MeleeTrace): the trace from the attacker's eye along its aim, for a player first a search of
// the entities in a box in front of it for one whose bounds come within reach (traced to the nearest point of its
// bounds), then the trace against entities, the hit's effect (a temp entity with the surface's direction as a byte),
// and the damage (the weapon's melee damage plus 0 to 4) with, on the player, a sound, a camera shake and a rumble; or
// a notify to an entity that takes no damage.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t kAreaEntities = 0x002CC400;     // SV_AreaEntities(list, max, contents; maxs in eax, mins in ecx)
constexpr uint32_t kTempEntity = 0x002DE2D0;       // G_TempEntity(origin, event)
constexpr uint32_t kNotify = 0x00026670;           // stdcall (ent, string, 0 (s+0x4c), attacker's handle (s+0x2c))
constexpr uint32_t kRand = 0x001EFCC0;             // rand
                                                   // location, -1; trace in eax)
constexpr uint32_t kStringFromText = 0x0011EB50;   // ScriptString_FromCString (thiscall, ret 4)
constexpr uint32_t kStringRelease = 0x0011D640;    // ScriptString_Release (thiscall)
constexpr uint32_t kStartShakeCamera = 0x0027FE10; // CG_StartShakeCamera(duration, radius; origin in eax, scale xmm0)
constexpr uint32_t kRumbleInit = 0x000146A0;       // ShakeRumbleDesc_Init (desc in esi)
constexpr uint32_t kRumbleStart = 0x0029B1F0;      // ShakeRumble_Start (stdcall (manager, a1, 1.0); desc in ecx)
constexpr uint32_t kRumbleDestroy = 0x00014710;    // ShakeRumbleDesc_Destroy (desc in eax)
constexpr uint32_t kWeaponDefs = 0x0095F4D8;       // bg_weaponDefs
constexpr uint32_t kLevel = 0x0095F534;            // +4 the player's entity
constexpr uint32_t kGameImport = 0x0095F49C;       // +0x4e4: a sound on an entity (handle, name, volume)
constexpr uint32_t kRumbleManager = 0x0095F5C4;
constexpr uint32_t kNotifyString = 0x0097A67C;
constexpr uint32_t kByteDirs = 0x008D52D8;         // the 162 directions a byte names (x, y, z)
constexpr uint32_t kMeleeMask = 0x0280E031;
constexpr uint32_t kPriority = 0x008DA6F0;
constexpr uint32_t kSoundName = 0x00831F70;
constexpr uint32_t kRange = 0x0083EB64;            // the trace's length along the aim
constexpr uint32_t kBoxDistance = 0x0083EE38;      // the search box's centre along the aim
constexpr uint32_t kBoxHalf = 0x0083EB5C;          // and its half size
constexpr uint32_t kPointDistance = 0x0083EF1C;    // the point bounds are measured from, along the aim
constexpr uint32_t kReach = 0x008FEFE8;            // the reach from that point
constexpr uint32_t kHitFraction = 0x0083EB24;      // the fraction given to a hit found by the search
constexpr uint32_t kShakeScale = 0x0083ED28;
constexpr uint32_t kRumbleValue = 0x0083EBF8;

uint32_t R32_g_melee(uint32_t a) { return kernel::R32(a); }
void W32_g_melee(uint32_t a, uint32_t v) { kernel::W32(a, v); }
uint8_t R8_g_melee(uint32_t a) { return title_global<uint8_t>(a); }
void W8_g_melee(uint32_t a, uint8_t v) { title_global<uint8_t>(a) = v; }

// ucomiss a, b; lahf: ah as the game leaves it in eax; true when a == b (ordered), where `test ah, 0x44; jnp` jumps
bool UcomissLahf(uint32_t& eax, float a, float b) {
    const bool u = a != a || b != b;
    const uint32_t zf = u || a == b, pf = u, cf = u || a < b;
    eax = (eax & 0xFFFF00FFu) | ((zf << 6 | pf << 2 | 2u | cf) << 8);
    return zf && !pf;
}
}  // namespace

// Weapon_MeleeTrace(attacker; melee in eax): melee +0 the aim (forward), +0x24 the eye. The trace (results at s+0x50:
// end position, +0x10 normal, +0x20 fraction, +0x24 surface flags, +0x30 the entity's handle, +0x38 hit location)
// goes from the eye to kRange along the aim. For an attacker with a client (+0x23c), first the entities in a box in
// front of it (SV_AreaEntities, contents 0x200c000, up to 0x80): the first current one with a client or +0x240, not the
// attacker, whose bounds (+0x100 mins, +0x110 maxs) come within kReach of the point kPointDistance along the aim, is
// traced to: the nearest point of its bounds, and when the trace reaches it (its handle, or fraction 1) the hit is
// that point at kHitFraction with its handle. Then the trace against entities (the weapon def's +0x5cc damage, 7),
// and a hit (surface flag 0x10 clear, fraction not 1, a current entity): a temp entity at the hit, event 0xab for an
// entity with a client or +0x240 else 0xac, given the handle (+8), the normal as a byte direction (+4) and the weapon
// (+3). An entity with +0x29c takes the damage (mod 7), and the player then hears the sound, its camera shakes and
// the pad rumbles; else one not on the attacker's team is notified.
// The frame (0x2b4 bytes, aligned) and its locals, the calls and their registers are the game's, as are the
// registers it leaves
void Weapon_MeleeTrace(uint32_t entry) {
    X86Context& ctx = *t_ctx;
    X86Xmm* x = ctx.xmm;
    uint32_t &eax = ctx.eax, &ecx = ctx.ecx, &edx = ctx.edx, &ebx = ctx.ebx, &esi = ctx.esi, &edi = ctx.edi;
    // push ebp; mov ebp, esp; and esp, -16; sub esp, 0x2b4; push ebx; push esi; push edi
    const uint32_t frame = entry - 4;
    W32_g_melee(frame, ctx.ebp);
    ctx.ebp = frame;
    const uint32_t s = (frame & ~15u) - 0x2C0;
    Ld(x[0], kRange);
    W32_g_melee(s + 8, ebx);
    ebx = R32_g_melee(frame + 8);  // the attacker
    W32_g_melee(s + 4, esi);
    esi = eax;  // the melee: +0 aim, +0x24 eye
    eax = R32_g_melee(ebx + 0x23C);
    Ld(x[3], esi);
    Ld(x[4], esi + 4);
    Ld(x[5], esi + 8);
    ecx = 0;
    const bool client = eax != 0;
    // the end: eye + aim * range
    x[3].f[0] = x[3].f[0] * x[0].f[0];
    x[3].f[0] = x[3].f[0] + F32(esi + 0x24);
    x[4].f[0] = x[4].f[0] * x[0].f[0];
    x[4].f[0] = x[4].f[0] + F32(esi + 0x28);
    x[5].f[0] = x[5].f[0] * x[0].f[0];
    x[5].f[0] = x[5].f[0] + F32(esi + 0x2C);
    W32_g_melee(s, edi);
    ctx.esp = s;

    const uint32_t trace = s + 0x50, endpos = s + 0x50, normal = s + 0x60, fraction = s + 0x70, flags = s + 0x74;
    const uint32_t handle = s + 0x80, hit_location = s + 0x88;
    const uint32_t damage = s + 0x4C, temp = s + 0x2C, best = s + 0xF;
    W32_g_melee(handle, ecx);
    W32_g_melee(handle + 4, ecx);

    [&] {
        if (!client) {
            // the trace: end at s+0x30, start (the eye) at s+0x10 (16-byte vectors whose fourth lane is a copy of x)
            eax = R32_g_melee(ebx + 0x224);
            Ld(x[1], esi + 0x2C);
            Ld(x[2], esi + 0x28);
            const uint32_t pass = eax;
            St(s + 0x1C, x[3]);
            St(s + 0x18, x[5]);
            St(s + 0x14, x[4]);
            St(s + 0x10, x[3]);
            x[0] = Load4(s + 0x10);
            eax = s + 0x30;
            Store4(s + 0x30, x[0]);
            Ld(x[0], esi + 0x24);
            ecx = s + 0x10;
            St(s + 0x1C, x[0]);
            St(s + 0x18, x[1]);
            St(s + 0x14, x[2]);
            St(s + 0x10, x[0]);
            x[0] = Load4(s + 0x10);
            edx = trace;
            Store4(s + 0x10, x[0]);
            GameCall(s, 0x00265F7D, kLocationalTrace, {trace, s + 0x10, s + 0x30, pass, kMeleeMask, kPriority, 0});
            ctx.esp = s;
            return;
        }

        // the search box: the attacker's bounds moved kBoxDistance along the aim, kBoxHalf wider each way
        Ld(x[1], kBoxDistance);
        eax = 0;
        x[1].u[1] = x[1].u[2] = x[1].u[3] = x[1].u[0];
        ecx = 0x80;
        edi = s + 0xC0;
        for (uint32_t i = 0; i < 0x80; i++) W32_g_melee(s + 0xC0 + i * 4, 0);  // rep stosd
        edi = s + 0x2C0;
        ecx = 0;
        Ld(x[0], esi);
        Ld(x[2], esi + 8);
        Ld(x[6], esi + 4);
        St(s + 0x1C, x[0]);
        St(s + 0x10, x[0]);
        St(s + 0x18, x[2]);
        St(s + 0x14, x[6]);
        x[0] = Load4(s + 0x10);
        for (int i = 0; i < 4; i++) x[0].f[i] = x[0].f[i] * x[1].f[i];
        Ld(x[1], kBoxHalf);
        St(s + 0x1C, x[1]);
        St(s + 0x18, x[1]);
        St(s + 0x14, x[1]);
        St(s + 0x10, x[1]);
        x[2] = Load4(s + 0x10);
        eax = ebx + 0x100;
        ecx = R32_g_melee(eax);
        edx = R32_g_melee(eax + 4);
        W32_g_melee(s + 0x10, ecx);
        ecx = R32_g_melee(eax + 8);
        W32_g_melee(s + 0x14, edx);
        edx = R32_g_melee(eax + 0xC);
        W32_g_melee(s + 0x18, ecx);
        W32_g_melee(s + 0x1C, edx);
        x[6] = Load4(s + 0x10);
        eax = ebx + 0x110;
        ecx = R32_g_melee(eax);
        edx = R32_g_melee(eax + 4);
        W32_g_melee(s + 0x10, ecx);
        ecx = R32_g_melee(eax + 8);
        x[1] = x[0];
        for (int i = 0; i < 4; i++) x[1].f[i] = x[1].f[i] - x[2].f[i];
        for (int i = 0; i < 4; i++) x[6].f[i] = x[6].f[i] + x[1].f[i];
        W32_g_melee(s + 0x14, edx);
        edx = R32_g_melee(eax + 0xC);
        W32_g_melee(s + 0x18, ecx);
        for (int i = 0; i < 4; i++) x[0].f[i] = x[0].f[i] + x[2].f[i];
        W32_g_melee(s + 0x1C, edx);
        x[1] = Load4(s + 0x10);
        for (int i = 0; i < 4; i++) x[1].f[i] = x[1].f[i] + x[0].f[i];
        Ld(x[0], kPointDistance);
        Store4(s + 0xB0, x[1]);  // maxs
        // the point: eye + aim * kPointDistance, at s+0x30 (its fourth lane as the stack holds it)
        Ld(x[1], esi);
        x[1].f[0] = x[1].f[0] * x[0].f[0];
        x[1].f[0] = x[1].f[0] + F32(esi + 0x24);
        St(s + 0x30, x[1]);
        Ld(x[1], esi + 4);
        x[1].f[0] = x[1].f[0] * x[0].f[0];
        x[1].f[0] = x[1].f[0] + F32(esi + 0x28);
        St(s + 0x34, x[1]);
        Ld(x[1], esi + 8);
        x[1].f[0] = x[1].f[0] * x[0].f[0];
        x[1].f[0] = x[1].f[0] + F32(esi + 0x2C);
        eax = s + 0xB0;
        ecx = s + 0xA0;
        Store4(s + 0xA0, x[6]);  // mins
        St(s + 0x38, x[1]);
        GameCall(s, 0x00265E2A, kAreaEntities, {s + 0xC0, 0x80, 0x0200C000});
        edi = eax;  // the count
        ctx.esp = s;
        eax = 0;
        W32_g_melee(s + 0x90, edi);
        bool found = false;
        if (int32_t(edi) > 0) {
            Ld(x[2], kReach);
            x[6] = Load4(s + 0x30);
            do {
                edx = R32_g_melee(s + eax * 4 + 0xC0);
                ecx = edx & 0xFFF;
                if (int32_t(ecx) >= 0x540) continue;
                edx >>= 12;
                if (edx != R32_g_melee(ecx * 8 + kEntityHandles + 4)) continue;
                edi = R32_g_melee(ecx * 8 + kEntityHandles);
                [&] {
                    if (edi == 0) return;
                    ecx = R32_g_melee(edi + 0x23C);
                    if (ecx == 0) {
                        ecx = R32_g_melee(edi + 0x240);
                        if (ecx == 0) return;
                    }
                    if (ebx == edi) return;
                    // the squared distance from the point to the nearest point of the entity's bounds
                    x[1] = Load4(edi + 0x100);
                    x[0] = x[6];
                    for (int i = 0; i < 4; i++) x[0].f[i] = sse_max(x[0].f[i], x[1].f[i]);
                    x[1] = Load4(edi + 0x110);
                    for (int i = 0; i < 4; i++) x[0].f[i] = sse_min(x[0].f[i], x[1].f[i]);
                    x[1] = x[0];
                    x[0] = x[6];
                    for (int i = 0; i < 4; i++) x[0].f[i] = x[0].f[i] - x[1].f[i];
                    for (int i = 0; i < 4; i++) x[0].f[i] = x[0].f[i] * x[0].f[i];
                    x[7] = x[0];
                    Store4(s + 0x30, x[1]);  // the nearest point
                    x[1] = x[0];
                    {
                        const X86Xmm a = x[1], b = x[0];
                        x[1].u[0] = a.u[2], x[1].u[1] = a.u[2], x[1].u[2] = b.u[2], x[1].u[3] = b.u[2];
                    }
                    {
                        const X86Xmm a = x[7], b = x[0];
                        x[7].u[0] = a.u[1], x[7].u[1] = a.u[1], x[7].u[2] = b.u[1], x[7].u[3] = b.u[1];
                    }
                    x[0].f[0] = x[0].f[0] + x[7].f[0];
                    x[0].f[0] = x[0].f[0] + x[1].f[0];
                    Store4(s + 0x10, x[0]);
                    x[0] = x[2];
                    x[0].f[0] = x[0].f[0] * x[2].f[0];
                    found = x[0].f[0] > F32(s + 0x10);  // comiss; jnbe
                }();
                if (found) break;
                edi = R32_g_melee(s + 0x90);
            } while (++eax, int32_t(eax) < int32_t(edi));
        }

        if (!found) {
            // the trace: end at s+0x10, start (the eye) at s+0x30
            eax = R32_g_melee(ebx + 0x224);
            Ld(x[1], esi + 0x2C);
            Ld(x[2], esi + 0x28);
            St(s + 0x3C, x[3]);
            St(s + 0x38, x[5]);
            St(s + 0x34, x[4]);
            St(s + 0x30, x[3]);
            x[0] = Load4(s + 0x30);
            const uint32_t pass = eax;
            ecx = s + 0x10;
            Store4(s + 0x10, x[0]);
            Ld(x[0], esi + 0x24);
            edx = s + 0x30;
            St(s + 0x3C, x[0]);
            St(s + 0x38, x[1]);
            St(s + 0x34, x[2]);
            St(s + 0x30, x[0]);
            x[0] = Load4(s + 0x30);
            eax = trace;
            Store4(s + 0x30, x[0]);
            GameCall(s, 0x00265F7D, kLocationalTrace, {trace, s + 0x30, s + 0x10, pass, kMeleeMask, kPriority, 0});
            ctx.esp = s;
            return;
        }

        // the trace to the entity's nearest point (s+0x30), start (the eye) at s+0x10
        eax = R32_g_melee(ebx + 0x224);
        Ld(x[0], esi + 0x24);
        Ld(x[1], esi + 0x2C);
        Ld(x[2], esi + 0x28);
        const uint32_t pass = eax;
        ecx = s + 0x30;
        edx = s + 0x10;
        St(s + 0x1C, x[0]);
        St(s + 0x18, x[1]);
        St(s + 0x14, x[2]);
        St(s + 0x10, x[0]);
        x[0] = Load4(s + 0x10);
        eax = trace;
        Store4(s + 0x10, x[0]);
        GameCall(s, 0x002660C1, kLocationalTrace, {trace, s + 0x10, s + 0x30, pass, kMeleeMask, kPriority, 0});
        edi = R32_g_melee(edi + 0x224);  // its handle
        eax = R32_g_melee(handle);
        ctx.esp = s;
        if (eax != edi) {
            Ld(x[0], fraction);
            if (!UcomissLahf(eax, x[0].f[0], g(kOne))) return;
        }
        // reached: the hit is the nearest point, with the entity's handle
        Ld(x[0], kHitFraction);
        St(fraction, x[0]);
        Ld(x[0], s + 0x30);
        St(endpos, x[0]);
        Ld(x[0], s + 0x34);
        St(endpos + 4, x[0]);
        Ld(x[0], s + 0x38);
        W32_g_melee(handle, edi);
        St(endpos + 8, x[0]);
    }();

    [&] {
        // the trace against entities: start (the eye) at s+0x30, the weapon's melee damage
        ecx = R8_g_melee(ebx + 3);
        edx = R32_g_melee(kWeaponDefs);
        eax = R32_g_melee(edx + ecx * 4);
        eax = R32_g_melee(eax + 0x5CC);
        Ld(x[0], esi + 0x24);
        Ld(x[1], esi + 0x2C);
        Ld(x[2], esi + 0x28);
        const uint32_t amount = eax;
        ecx = trace;
        edx = s + 0x30;
        St(s + 0x3C, x[0]);
        St(s + 0x38, x[1]);
        St(s + 0x34, x[2]);
        St(s + 0x30, x[0]);
        x[0] = Load4(s + 0x30);
        W32_g_melee(damage, eax);
        Store4(s + 0x30, x[0]);
        GameCall(s, 0x00265FDB, kEntityTrace, {ebx, s + 0x30, trace, amount, 7});
        eax = (eax & 0xFFFFFF00u) | R8_g_melee(flags);
        ctx.esp = s;
        if (eax & 0x10) return;
        Ld(x[0], fraction);
        if (UcomissLahf(eax, x[0].f[0], g(kOne))) return;  // no hit
        ecx = R32_g_melee(handle);
        eax = ecx & 0xFFF;
        if (int32_t(eax) >= 0x540) return;
        edx = R32_g_melee(eax * 8 + kEntityHandles + 4);
        ecx >>= 12;
        if (ecx != edx) return;
        edi = R32_g_melee(eax * 8 + kEntityHandles);  // the entity hit
        if (edi == 0) return;

        // the hit's temp entity: the handle, the normal as a byte direction, the weapon
        uint32_t event;
        eax = R32_g_melee(edi + 0x23C);
        if (eax == 0) eax = R32_g_melee(edi + 0x240);
        if (eax != 0) {
            event = 0xAB;
            ecx = endpos;
        } else {
            event = 0xAC;
            eax = endpos;
        }
        GameCall(s, 0x00266139, kTempEntity, {endpos, event});
        edx = R32_g_melee(handle);
        x[1] = X86Xmm{};
        Ld(x[2], normal + 8);
        Ld(x[3], normal);
        Ld(x[4], normal + 4);
        ctx.esp = s;
        W32_g_melee(eax + 8, edx);
        W32_g_melee(temp, eax);
        W8_g_melee(best, 0);
        ecx &= 0xFFFFFF00u;
        edx = kByteDirs + 8;
        do {
            Ld(x[0], edx - 4);
            Ld(x[5], edx - 8);
            x[5].f[0] = x[5].f[0] * x[3].f[0];
            x[0].f[0] = x[0].f[0] * x[4].f[0];
            x[0].f[0] = x[0].f[0] + x[5].f[0];
            x[5] = x[2];
            x[5].f[0] = x[5].f[0] * F32(edx);
            x[0].f[0] = x[0].f[0] + x[5].f[0];
            if (x[0].f[0] > x[1].f[0]) {  // comiss; jbe
                eax = R32_g_melee(temp);
                x[1] = x[0];
                W8_g_melee(best, uint8_t(ecx));
            }
            ecx = (ecx & 0xFFFFFF00u) | uint8_t(ecx + 1);
            edx += 0xC;
        } while (uint8_t(ecx) < 0xA2);
        ecx = (ecx & 0xFFFFFF00u) | R8_g_melee(best);
        W8_g_melee(eax + 4, uint8_t(ecx));
        edx = (edx & 0xFFFFFF00u) | R8_g_melee(ebx + 3);
        W8_g_melee(eax + 3, uint8_t(edx));
        eax = R32_g_melee(handle);
        if (eax == 0) return;

        eax = R32_g_melee(edi + 0x29C);
        if (eax == 0) {
            // no damage: a notify, unless on the attacker's team
            ecx = R32_g_melee(ebx + 0x244);
            if (ecx != 0) {
                eax = R32_g_melee(edi + 0x244);
                if (eax != 0) {
                    ecx = R32_g_melee(ecx + 4);
                    if (ecx == R32_g_melee(eax + 4)) return;
                }
            }
            edx = R32_g_melee(ebx + 0x224);
            eax = temp;
            ecx = damage;
            W32_g_melee(temp, edx);
            edx = R32_g_melee(kNotifyString);
            W32_g_melee(damage, 0);
            GameCall(s, 0x0026621A, kNotify, {edi, edx, damage, temp});
            return;
        }

        // the damage: the weapon's plus rand % 5
        GameCall(s, 0x00266226, kRand, {});
        ctx.esp = s;
        {
            const int32_t r = int32_t(eax);
            ecx = 5;
            eax = uint32_t(r / 5);
            edx = uint32_t(r % 5);
        }
        eax = R32_g_melee(damage);
        eax += edx;
        edx = R32_g_melee(hit_location);
        {
            const uint32_t amount = eax, location = edx;
            eax = trace;
            GameCall(s, 0x00266250, kDamage, {edi, ebx, ebx, esi, amount, 0, 7, location, 0xFFFFFFFFu});
        }
        eax = R32_g_melee(kLevel);
        ecx = R32_g_melee(eax + 4);
        ctx.esp = s;
        if (edi != ecx) return;

        // the player: the sound, the camera shake and the rumble
        ecx = temp;
        GameCall(s, 0x00266271, kStringFromText, {kSoundName});
        eax = R32_g_melee(edi + 0x224);
        edx = R32_g_melee(kGameImport);
        ecx = temp;
        GameCall(s, 0x0026628E, R32_g_melee(edx + 0x4E4), {eax, temp, 0x3E99999Au});
        ctx.esp = s;
        ecx = temp;
        GameCall(s, 0x0026629A, kStringRelease, {});
        ctx.esp = s;
        edi = R32_g_melee(edi + 0x244);
        eax = R32_g_melee(edi);
        Ld(x[0], eax + 0x140);
        St(s + 0x10, x[0]);
        Ld(x[0], eax + 0x144);
        St(s + 0x14, x[0]);
        Ld(x[0], eax + 0x148);
        St(s + 0x18, x[0]);
        Ld(x[0], kShakeScale);
        eax = s + 0x10;
        GameCall(s, 0x002662E7, kStartShakeCamera, {0x1F4, 0x447A0000});
        eax = R32_g_melee(kRumbleManager);
        ctx.esp = s;
        if (eax == 0) return;
        esi = s + 0x50;
        GameCall(s, 0x00266300, kRumbleInit, {});
        ctx.esp = s;
        ecx = R32_g_melee(kRumbleManager);
        Ld(x[0], kHitFraction);
        x[1] = X86Xmm{};
        Ld(x[2], kShakeScale);
        eax = (eax & 0xFFFFFF00u) | 1;
        W8_g_melee(s + 0x50, 1);
        W8_g_melee(s + 0x70, 1);
        St(s + 0x58, x[0]);
        Ld(x[0], kRumbleValue);
        const uint32_t manager = ecx;
        ecx = s + 0x50;
        St(s + 0x60, x[0]);
        St(s + 0x54, x[1]);
        St(s + 0x78, x[2]);
        St(s + 0x74, x[1]);
        St(s + 0x80, x[0]);
        St(s + 0x7C, x[1]);
        St(s + 0x84, x[1]);
        eax = s + 0x4C;
        GameCall(s, 0x0026637E, kRumbleStart, {manager, s + 0x4C, 0x3F800000});
        eax = esi;
        GameCall(s, 0x00266385, kRumbleDestroy, {});
        ctx.esp = s;
    }();

    ctx.edi = R32_g_melee(s);
    ctx.esi = R32_g_melee(s + 4);
    ctx.ebx = R32_g_melee(s + 8);
    ctx.ebp = R32_g_melee(frame);
    ctx.esp = entry;
}
}  // namespace

// the attacker on the stack, the melee in eax
DECOMP_FUNC(00265C10) {
    decomp::Weapon_MeleeTrace(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// ---- from g_mid_small4.cpp ----
// Mid-sized actor, game entity, vehicle, weapon, path node and localisation functions with drafts complete in 0x200000-0x2F3FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_mid_small4.h) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Weapon_SpawnClusterGrenades (0025FD40): the cluster grenades of an explosion spawned
void Weapon_SpawnClusterGrenades(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);
    c.ecx = R32(c.eax + 0x3Cu);
    c.eax = R32(0x8D5A70u);
    c.esp = c.esp - 0xD0u;
    Push(c, c.ebx);
    c.ebx = R32(c.ecx + 0x754u);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xE4u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = 0u;
    goto loc_0025FD70;
loc_0025FD70:
    c.edx = R32(c.esp + 0xE8u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x343FDu));
    c.edi = R32(c.edx + 0x3Cu);
    c.eax = c.eax + 0x269EC3u;
    W32(0x8D5A70u, c.eax);
    c.eax = c.eax >> 17u;
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x168u));
    c.eax = uint32_t(int32_t(c.eax) >> 15u);
    W32(c.esp + c.esi * 1 + 0x68u, c.eax);
    CallAt(c, 0x001EFCC0, 0x0025FD9F);
    c.xmm[1].f[0] = float(int32_t(R32(c.edi + 0x750u)));
    c.ecx = R32(c.edi + 0x758u);
    c.edx = R32(c.edi + 0x75Cu);
    c.xmm[0].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EBC8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBA8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    W32(c.esp + c.esi * 1 + 0x2Cu, c.eax);
    c.eax = R32(0x8D5A70u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x343FDu));
    c.eax = c.eax + 0x269EC3u;
    c.edx = c.edx - c.ecx;
    c.edi = c.eax;
    c.edi = c.edi >> 17u;
    c.edx = uint32_t(int32_t(c.edx) * int32_t(c.edi));
    c.edx = uint32_t(int32_t(c.edx) >> 15u);
    c.edx = c.edx + c.ecx;
    W32(c.esp + c.esi * 1 + 0xA4u, c.edx);
    c.esi = c.esi + 0x4u;
    ua = c.esi; ub = 0x3Cu;
    W32(0x8D5A70u, c.eax);
    if (int32_t(ua) < int32_t(ub)) goto loc_0025FD70;
    c.xmm[0] = X86Xmm{};
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EDD8u);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    c.edi = R32(c.esp + 0x10u);
    c.esi = 0u;
    c.esp = c.esp;
loc_0025FE30:
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + c.esi * 1 + 0x68u)));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EDD8u);
    Push(c, c.ecx);
    c.ecx = c.esp + 0x20u;
    c.eax = c.esp + 0x1Cu;
    W32(c.esp, c.xmm[0].u[0]);
    CallAt(c, 0x000110F0, 0x0025FE51);
    Push(c, c.edi);
    c.ecx = c.esp + 0x18u;
    c.eax = c.esp + 0x1Cu;
    CallAt(c, 0x000110F0, 0x0025FE5F);
    LoadSS(c, 0, R32(c.esp + 0x18u));
    c.xmm[3] = X86Xmm{};
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esp + 0x1Cu);
    c.xmm[2] = c.xmm[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x20u);
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x24u);
    c.xmm[4] = c.xmm[0];
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + c.esi * 1 + 0x34u)));
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ebp);
    c.xmm[2] = c.xmm[0];
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));
    c.xmm[1].f[0] = float(int32_t(c.eax));
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.ebp + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebp + 0x8u);
    c.ecx = uint32_t(sse_cvtt(c.xmm[2].f[0]));
    W32(c.esp + 0x28u, c.xmm[1].u[0]);
    c.xmm[1].f[0] = float(int32_t(c.ecx));
    c.ecx = R32(c.esp + 0xECu);
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.xmm[0].f[0] = float(int32_t(c.edx));
    Push(c, c.ebx);
    c.eax = c.esp + 0x2Cu;
    W32(c.esp + 0x30u, c.xmm[1].u[0]);
    W32(c.esp + 0x34u, c.xmm[0].u[0]);
    CallAt(c, 0x0025E450, 0x0025FEE2);
    c.edx = R32(c.esp + c.esi * 1 + 0xB0u);
    c.esi = c.esi + 0x4u;
    c.esp = c.esp + 0xCu;
    c.ebx = c.ebx + c.edx;
    if (int32_t(c.esi) < int32_t(0x3Cu)) goto loc_0025FE30;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0xD0u;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0025FD40) { decomp::Weapon_SpawnClusterGrenades(ctx); }

// ---- from scr_misc_api.cpp ----
// Game script interface functions (agent 1, round 24): weapons by name, level changes, client names, queued
// script events and waits on entities, objectives, noclip, players' ammo and teleport, shakes and rumbles, hud
// timers, key bindings, hint strings, tracers, game messages, sounds, entity anims (goal weights, knobs, blends),
// models, bounds, contents and links, from the table the game's script interface fills at 0x302xxx-0x30bxxx (after
// those of scr_game_api.cpp and scr_ent_api.cpp).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
// Script strings hold a pointer to their rep, whose text starts at +6.
namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
}  // namespace

// Weapon_GetClassName (002FB620): out string and a weapon name: the class name (table 0x8d237c by the weapon def's +0x94) of the named weapon, "none" (0x832430) when no weapon has the name
void Weapon_GetClassName(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002FB620 mov eax, [esp+0x08]
    c.eax = R32(c.eax);  // 002FB624 mov eax, [eax]
    if (c.eax == 0) goto loc_002FB646;  // 002FB628 jz 0x002FB646
    c.edx = c.eax + 0x6u;  // 002FB62A lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002FB646;  // 002FB62F jz 0x002FB646
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002FB646;  // 002FB634 jz 0x002FB646
    Push(c, c.esi);  // 002FB636 push esi
    CallAt(c, 0x00292FE0, 0x002FB63C);  // 002FB637 call 0x00292FE0
    c.esi = c.eax;  // 002FB63C mov esi, eax
    CallAt(c, 0x002ACB00, 0x002FB643);  // 002FB63E call 0x002ACB00
    c.esi = Pop(c);  // 002FB643 pop esi
    goto loc_002FB648;  // 002FB644 jmp 0x002FB648
loc_002FB646:
    SetLow8(c.eax, 0u);  // 002FB646 xor al, al
loc_002FB648:
    c.eax = (c.eax & 0xFF);  // 002FB648 movzx eax, al
    if (c.eax == 0) {  // 002FB64D jnz 0x002FB65E
        c.ecx = R32(c.esp + 0x4u);  // 002FB64F mov ecx, [esp+0x04]
        Push(c, 0x832430u);  // 002FB653 push 0x832430
        CallAt(c, 0x0011DD20, 0x002FB65D);  // 002FB658 call 0x0011DD20
        return Ret(c);  // 002FB65D ret
    }
    c.ecx = R32(0x95F4D8u);  // 002FB65E mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 002FB664 mov edx, [ecx+eax*4]
    c.eax = R32(c.edx + 0x94u);  // 002FB667 mov eax, [edx+0x94]
    c.ecx = R32(c.eax * 4 + 0x8D237Cu);  // 002FB66D mov ecx, [eax*4+0x8D237C]
    Push(c, c.ecx);  // 002FB674 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 002FB675 mov ecx, [esp+0x08]
    CallAt(c, 0x0011DD20, 0x002FB67E);  // 002FB679 call 0x0011DD20
    return Ret(c);  // 002FB67E ret
}

// Weapon_GetField6D8 (002FB680): a weapon name: the named weapon def's +0x6d8, 0 when no weapon has the name
void Weapon_GetField6D8(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002FB680 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 002FB684 mov eax, [eax]
    if (c.eax == 0) goto loc_002FB6A6;  // 002FB688 jz 0x002FB6A6
    c.edx = c.eax + 0x6u;  // 002FB68A lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002FB6A6;  // 002FB68F jz 0x002FB6A6
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002FB6A6;  // 002FB694 jz 0x002FB6A6
    Push(c, c.esi);  // 002FB696 push esi
    CallAt(c, 0x00292FE0, 0x002FB69C);  // 002FB697 call 0x00292FE0
    c.esi = c.eax;  // 002FB69C mov esi, eax
    CallAt(c, 0x002ACB00, 0x002FB6A3);  // 002FB69E call 0x002ACB00
    c.esi = Pop(c);  // 002FB6A3 pop esi
    goto loc_002FB6A8;  // 002FB6A4 jmp 0x002FB6A8
loc_002FB6A6:
    SetLow8(c.eax, 0u);  // 002FB6A6 xor al, al
loc_002FB6A8:
    c.eax = (c.eax & 0xFF);  // 002FB6A8 movzx eax, al
    if (c.eax == 0) {  // 002FB6AD jnz 0x002FB6B0
        return Ret(c);  // 002FB6AF ret
    }
    c.ecx = R32(0x95F4D8u);  // 002FB6B0 mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 002FB6B6 mov edx, [ecx+eax*4]
    c.eax = R32(c.edx + 0x6D8u);  // 002FB6B9 mov eax, [edx+0x6D8]
    return Ret(c);  // 002FB6BF ret
}

// Weapon_GetField6D4 (002FB6C0): a weapon name: the named weapon def's +0x6d4, 0 when no weapon has the name
void Weapon_GetField6D4(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002FB6C0 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 002FB6C4 mov eax, [eax]
    if (c.eax == 0) goto loc_002FB6E6;  // 002FB6C8 jz 0x002FB6E6
    c.edx = c.eax + 0x6u;  // 002FB6CA lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002FB6E6;  // 002FB6CF jz 0x002FB6E6
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002FB6E6;  // 002FB6D4 jz 0x002FB6E6
    Push(c, c.esi);  // 002FB6D6 push esi
    CallAt(c, 0x00292FE0, 0x002FB6DC);  // 002FB6D7 call 0x00292FE0
    c.esi = c.eax;  // 002FB6DC mov esi, eax
    CallAt(c, 0x002ACB00, 0x002FB6E3);  // 002FB6DE call 0x002ACB00
    c.esi = Pop(c);  // 002FB6E3 pop esi
    goto loc_002FB6E8;  // 002FB6E4 jmp 0x002FB6E8
loc_002FB6E6:
    SetLow8(c.eax, 0u);  // 002FB6E6 xor al, al
loc_002FB6E8:
    c.eax = (c.eax & 0xFF);  // 002FB6E8 movzx eax, al
    if (c.eax == 0) {  // 002FB6ED jnz 0x002FB6F0
        return Ret(c);  // 002FB6EF ret
    }
    c.ecx = R32(0x95F4D8u);  // 002FB6F0 mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 002FB6F6 mov edx, [ecx+eax*4]
    c.eax = R32(c.edx + 0x6D4u);  // 002FB6F9 mov eax, [edx+0x6D4]
    return Ret(c);  // 002FB6FF ret
}

// Weapon_GetAmmoTableValue (002FB700): a weapon name: the word of the table 0x935338 at the named weapon def's +0x5a0, 0 when no weapon has the name
void Weapon_GetAmmoTableValue(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002FB700 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 002FB704 mov eax, [eax]
    if (c.eax == 0) goto loc_002FB726;  // 002FB708 jz 0x002FB726
    c.edx = c.eax + 0x6u;  // 002FB70A lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002FB726;  // 002FB70F jz 0x002FB726
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002FB726;  // 002FB714 jz 0x002FB726
    Push(c, c.esi);  // 002FB716 push esi
    CallAt(c, 0x00292FE0, 0x002FB71C);  // 002FB717 call 0x00292FE0
    c.esi = c.eax;  // 002FB71C mov esi, eax
    CallAt(c, 0x002ACB00, 0x002FB723);  // 002FB71E call 0x002ACB00
    c.esi = Pop(c);  // 002FB723 pop esi
    goto loc_002FB728;  // 002FB724 jmp 0x002FB728
loc_002FB726:
    SetLow8(c.eax, 0u);  // 002FB726 xor al, al
loc_002FB728:
    c.eax = (c.eax & 0xFF);  // 002FB728 movzx eax, al
    if (c.eax == 0) {  // 002FB72D jnz 0x002FB730
        return Ret(c);  // 002FB72F ret
    }
    c.ecx = R32(0x95F4D8u);  // 002FB730 mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 002FB736 mov edx, [ecx+eax*4]
    c.eax = R32(c.edx + 0x5A0u);  // 002FB739 mov eax, [edx+0x5A0]
    c.eax = R32(c.eax * 4 + 0x935338u);  // 002FB73F mov eax, [eax*4+0x935338]
    return Ret(c);  // 002FB746 ret
}

// Weapon_GetTimeSeconds (002FB750): a weapon name: st0 the named weapon def's +0x5dc (milliseconds) times 0x83eb4c, or 0x83eafc when no weapon has the name
void Weapon_GetTimeSeconds(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002FB750 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 002FB754 mov eax, [eax]
    if (c.eax == 0) goto loc_002FB776;  // 002FB758 jz 0x002FB776
    c.edx = c.eax + 0x6u;  // 002FB75A lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002FB776;  // 002FB75F jz 0x002FB776
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002FB776;  // 002FB764 jz 0x002FB776
    Push(c, c.esi);  // 002FB766 push esi
    CallAt(c, 0x00292FE0, 0x002FB76C);  // 002FB767 call 0x00292FE0
    c.esi = c.eax;  // 002FB76C mov esi, eax
    CallAt(c, 0x002ACB00, 0x002FB773);  // 002FB76E call 0x002ACB00
    c.esi = Pop(c);  // 002FB773 pop esi
    goto loc_002FB778;  // 002FB774 jmp 0x002FB778
loc_002FB776:
    SetLow8(c.eax, 0u);  // 002FB776 xor al, al
loc_002FB778:
    c.eax = (c.eax & 0xFF);  // 002FB778 movzx eax, al
    if (c.eax == 0) {  // 002FB77D jnz 0x002FB786
        x87_push(c, double(F(0x83EAFCu)));  // 002FB77F fld [0x0083EAFC]
        return Ret(c);  // 002FB785 ret
    }
    c.ecx = R32(0x95F4D8u);  // 002FB786 mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 002FB78C mov edx, [ecx+eax*4]
    { uint32_t ea = (uint32_t)(c.edx + 0x5DCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002FB78F fild [edx+0x5DC]
    { uint32_t ea = (uint32_t)(0x83EB4Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002FB795 fmul [0x0083EB4C]
    return Ret(c);  // 002FB79B ret
}
}  // namespace
DECOMP_FUNC(002FB620) { decomp::Weapon_GetClassName(ctx); }
DECOMP_FUNC(002FB680) { decomp::Weapon_GetField6D8(ctx); }
DECOMP_FUNC(002FB6C0) { decomp::Weapon_GetField6D4(ctx); }
DECOMP_FUNC(002FB700) { decomp::Weapon_GetAmmoTableValue(ctx); }
DECOMP_FUNC(002FB750) { decomp::Weapon_GetTimeSeconds(ctx); }

// ---- a3 round 3 ----
// Agent 3, round 3: game functions of 0x1E0000 and above: the grenade launcher.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r3.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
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

// weapon_grenadelauncher_fire (0025FF10): fires a grenade launcher: the grenade launched along the aim with the weapon's speed (fire_grenade)
void weapon_grenadelauncher_fire(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x1Cu;  // 0025FF10 sub esp, 0x1C
    c.ecx = R32(c.eax + 0x3Cu);  // 0025FF13 mov ecx, [eax+0x3C]
    c.xmm[1].f[0] = float(int32_t(R32(c.ecx + 0x730u)));  // 0025FF16 cvtsi2ss xmm1, [ecx+0x730]
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 0025FF1E movss xmm2, dword ptr [eax+0x08]
    c.xmm[0] = c.xmm[1];  // 0025FF23 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax);  // 0025FF26 mulss xmm0, [eax]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0025FF2A mulss xmm2, xmm1
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0025FF2E movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0025FF34 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0025FF39 mulss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax));  // 0025FF3D movss xmm1, dword ptr [eax]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0025FF41 movss [esp+0x08], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(c.ecx + 0x734u)));  // 0025FF47 cvtsi2ss xmm0, [ecx+0x734]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0025FF4F addss xmm0, xmm2
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0025FF53 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x8FEFE4u));  // 0025FF59 movss xmm0, dword ptr [0x008FEFE4]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0025FF61 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.eax + 0x24u);  // 0025FF65 addss xmm1, [eax+0x24]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0025FF6A movss [esp+0x10], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 0025FF70 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0025FF75 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.eax + 0x28u);  // 0025FF79 addss xmm1, [eax+0x28]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0025FF7E movss [esp+0x14], xmm1
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 0025FF84 movss xmm1, dword ptr [eax+0x08]
    Push(c, c.esi);  // 0025FF89 push esi
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0025FF8A mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.eax + 0x2Cu);  // 0025FF8E addss xmm1, [eax+0x2C]
    c.eax = c.esp + 0x14u;  // 0025FF93 lea eax, [esp+0x14]
    Push(c, 0x1388u);  // 0025FF97 push 0x1388
    Push(c, c.eax);  // 0025FF9C push eax
    c.eax = R32(c.esp + 0x2Cu);  // 0025FF9D mov eax, [esp+0x2C]
    c.ecx = c.esp + 0x10u;  // 0025FFA1 lea ecx, [esp+0x10]
    c.edx = c.edi;  // 0025FFA5 mov edx, edi
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0025FFA7 movss [esp+0x24], xmm1
    CallAt(c, 0x0025E6E0, 0x0025FFB2);  // 0025FFAD call 0x0025E6E0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0025FFB2 movss xmm0, dword ptr [esp+0x18]
    c.xmm[1] = c.xmm[0];  // 0025FFB8 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0025FFBB mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0025FFBF movss xmm0, dword ptr [esp+0x14]
    c.xmm[2] = c.xmm[0];  // 0025FFC5 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0025FFC8 mulss xmm2, xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0025FFCC movss xmm0, dword ptr [esp+0x10]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 0025FFD2 addss xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 0025FFD6 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0025FFD9 mulss xmm2, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 0025FFDD addss xmm1, xmm2
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0025FFE1 movss [esp+0x0C], xmm1
    x87_push(c, double(F(c.esp + 0xCu)));  // 0025FFE7 fld [esp+0x0C]
    c.esp = c.esp + 0x8u;  // 0025FFEB add esp, 0x08
    c.esi = c.eax;  // 0025FFEE mov esi, eax
    CallAt(c, 0x0033ACF4, 0x0025FFF5);  // 0025FFF0 call 0x0033ACF4
    FstpF(c, c.esp + 0x4u);  // 0025FFF5 fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 0025FFF9 fld [esp+0x04]
    FstpF(c, c.esp + 0x4u);  // 0025FFFD fstp [esp+0x04]
    x87_push(c, double(F(0x83EAFCu)));  // 00260001 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x4u)));  // 00260007 fld [esp+0x04]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0026000B fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0026000D fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 0026000F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00260013 jnp 0x00260040
        LoadSS(c, 0, R32(0x83EB20u));  // 00260015 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x4u);  // 0026001D divss xmm0, [esp+0x04]
        c.xmm[1] = c.xmm[0];  // 00260023 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x8u);  // 00260026 mulss xmm1, [esp+0x08]
        c.xmm[2] = c.xmm[0];  // 0026002C movaps xmm2, xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x10u);  // 0026002F mulss xmm0, [esp+0x10]
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0xCu);  // 00260035 mulss xmm2, [esp+0x0C]
        c.xmm[3] = c.xmm[0];  // 0026003B movaps xmm3, xmm0
        goto loc_00260052;  // 0026003E jmp 0x00260052
    }
    LoadSS(c, 3, R32(c.esp + 0x10u));  // 00260040 movss xmm3, dword ptr [esp+0x10]
    LoadSS(c, 2, R32(c.esp + 0xCu));  // 00260046 movss xmm2, dword ptr [esp+0x0C]
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 0026004C movss xmm1, dword ptr [esp+0x08]
loc_00260052:
    c.eax = R32(c.edi + 0x23Cu);  // 00260052 mov eax, [edi+0x23C]
    LoadSS(c, 0, R32(c.eax + 0x18u));  // 00260058 movss xmm0, dword ptr [eax+0x18]
    LoadSS(c, 4, R32(c.eax + 0x14u));  // 0026005D movss xmm4, dword ptr [eax+0x14]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 00260062 mulss xmm4, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00260066 mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 0026006A addss xmm0, xmm4
    LoadSS(c, 4, R32(c.eax + 0x10u));  // 0026006E movss xmm4, dword ptr [eax+0x10]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00260073 mulss xmm4, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 00260077 addss xmm0, xmm4
    c.xmm[4] = c.xmm[0];  // 0026007B movaps xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0026007E mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + F(c.esi + 0x2Cu);  // 00260082 addss xmm4, [esi+0x2C]
    c.xmm[1] = c.xmm[0];  // 00260087 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 0026008A mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esi + 0x30u);  // 0026008E addss xmm1, [esi+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00260093 mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x34u);  // 00260097 addss xmm0, [esi+0x34]
    W32(c.esi + 0x2Cu, c.xmm[4].u[0]);  // 0026009C movss [esi+0x2C], xmm4
    W32(c.esi + 0x30u, c.xmm[1].u[0]);  // 002600A1 movss [esi+0x30], xmm1
    W32(c.esi + 0x34u, c.xmm[0].u[0]);  // 002600A6 movss [esi+0x34], xmm0
    c.eax = c.esi;  // 002600AB mov eax, esi
    c.esi = Pop(c);  // 002600AD pop esi
    c.esp = c.esp + 0x1Cu;  // 002600AE add esp, 0x1C
    return Ret(c);  // 002600B1 ret
}
}  // namespace decomp

DECOMP_FUNC(0025FF10) { decomp::weapon_grenadelauncher_fire(ctx); }

// ---- a3 round 4 ----
// Agent 3, round 4: game functions of 0x1E0000 and above: cluster fire, the give cheat and dropped items.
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

// Weapon_FireClusterAtTrace (00265A40): fires a cluster weapon: traces the shot with spread and spawns the cluster grenades where it hits
void Weapon_FireClusterAtTrace(X86Context& c) {
    Push(c, c.ebp);  // 00265A40 push ebp
    c.ebp = c.esp;  // 00265A41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00265A43 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x78u;  // 00265A46 sub esp, 0x78
    c.xmm[0] = X86Xmm{};  // 00265A49 xorps xmm0, xmm0
    c.eax = R32(c.ebp + 0xCu);  // 00265A4C mov eax, [ebp+0x0C]
    Push(c, c.esi);  // 00265A4F push esi
    Push(c, c.edi);  // 00265A50 push edi
    Push(c, c.eax);  // 00265A51 push eax
    c.edi = c.ebx;  // 00265A52 mov edi, ebx
    c.esi = c.esp + 0x24u;  // 00265A54 lea esi, [esp+0x24]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00265A58 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00265A5E movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00265A64 movss [esp+0x20], xmm0
    CallAt(c, 0x00253CB0, 0x00265A6F);  // 00265A6A call 0x00253CB0
    c.ecx = R32(0x95F534u);  // 00265A6F mov ecx, [0x0095F534]
    c.edx = R32(c.ecx + 0x8u);  // 00265A75 mov edx, [ecx+0x08]
    c.eax = R32(c.edx + 0x224u);  // 00265A78 mov eax, [edx+0x224]
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 00265A7E movss xmm1, dword ptr [esp+0x2C]
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00265A84 movss xmm0, dword ptr [esp+0x24]
    LoadSS(c, 2, R32(c.ebx + 0x28u));  // 00265A8A movss xmm2, dword ptr [ebx+0x28]
    Push(c, 0x0u);  // 00265A8F push 0x00
    Push(c, 0x8DA6F0u);  // 00265A91 push 0x8DA6F0
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00265A96 movss [esp+0x44], xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00265A9C movss xmm1, dword ptr [esp+0x30]
    Push(c, 0x280E031u);  // 00265AA2 push 0x280E031
    Push(c, c.eax);  // 00265AA7 push eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00265AA8 movss [esp+0x50], xmm0
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 00265AAE movss [esp+0x48], xmm1
    LoadSS(c, 1, R32(c.ebx + 0x2Cu));  // 00265AB4 movss xmm1, dword ptr [ebx+0x2C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00265AB9 movss [esp+0x44], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x44u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00265ABF movaps xmm0, [esp+0x44]
    c.eax = c.esp + 0x34u;  // 00265AC4 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00265AC8 push eax
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00265AC9 movaps [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x24u));  // 00265ACE movss xmm0, dword ptr [ebx+0x24]
    c.ecx = c.esp + 0x48u;  // 00265AD3 lea ecx, [esp+0x48]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00265AD7 movss [esp+0x54], xmm0
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 00265ADD movss [esp+0x50], xmm1
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 00265AE3 movss [esp+0x4C], xmm2
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00265AE9 movss [esp+0x48], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00265AEF movaps xmm0, [esp+0x48]
    Push(c, c.ecx);  // 00265AF4 push ecx
    c.edx = c.esp + 0x5Cu;  // 00265AF5 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00265AF9 push edx
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00265AFA movaps [esp+0x50], xmm0
    CallAt(c, 0x002600C0, 0x00265B04);  // 00265AFF call 0x002600C0
    LoadSS(c, 0, R32(0x83EB20u));  // 00265B04 movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x20u;  // 00265B0C add esp, 0x20
    if (!(c.xmm[0].f[0] > F(c.esp + 0x60u))) goto loc_00265BF1;  // 00265B14 jbe 0x00265BF1
    if ((uint32_t(R8(c.esp + 0x64u)) & 0x4u) != 0) goto loc_00265BF1;  // 00265B1F jnz 0x00265BF1
    c.eax = R32(0x8D5A70u);  // 00265B25 mov eax, [0x008D5A70]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x343FDu));  // 00265B2A imul eax, eax, 0x343FD
    c.eax = c.eax + 0x269EC3u;  // 00265B30 add eax, 0x269EC3
    W32(0x8D5A70u, c.eax);  // 00265B35 mov [0x008D5A70], eax
    c.eax = c.eax >> 17u;  // 00265B3A shr eax, 0x11
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x168u));  // 00265B3D imul eax, eax, 0x168
    c.eax = uint32_t(int32_t(c.eax) >> 15u);  // 00265B43 sar eax, 0x0F
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00265B46 cvtsi2ss xmm0, eax
    c.esi = c.esp + 0x20u;  // 00265B4A lea esi, [esp+0x20]
    c.edi = c.esp + 0x14u;  // 00265B4E lea edi, [esp+0x14]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00265B52 movss [esp+0x18], xmm0
    CallAt(c, 0x00013C60, 0x00265B5D);  // 00265B58 call 0x00013C60
    CallAt(c, 0x001EFCC0, 0x00265B62);  // 00265B5D call 0x001EFCC0
    c.edx = R32(c.ebp + 0x8u);  // 00265B62 mov edx, [ebp+0x08]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00265B65 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EBC8u);  // 00265B69 divss xmm0, [0x0083EBC8]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBA8u);  // 00265B71 mulss xmm0, [0x0083EBA8]
    c.eax = R32(c.ebx + 0x3Cu);  // 00265B79 mov eax, [ebx+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 00265B7C subss xmm0, [0x0083EB20]
    c.xmm[1].f[0] = float(int32_t(R32(c.eax + 0x750u)));  // 00265B84 cvtsi2ss xmm1, [eax+0x750]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83ECA0u);  // 00265B8C mulss xmm1, [0x0083ECA0]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00265B94 mulss xmm0, xmm1
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00265B98 cvttss2si eax, xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00265B9C cvtsi2ss xmm0, eax
    c.xmm[1] = c.xmm[0];  // 00265BA0 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x20u);  // 00265BA3 mulss xmm1, [esp+0x20]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esp + 0x40u);  // 00265BA9 addss xmm1, [esp+0x40]
    c.ecx = c.esp + 0x14u;  // 00265BAF lea ecx, [esp+0x14]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00265BB3 movss [esp+0x14], xmm1
    Push(c, c.ecx);  // 00265BB9 push ecx
    c.xmm[1] = c.xmm[0];  // 00265BBA movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x28u);  // 00265BBD mulss xmm1, [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x2Cu);  // 00265BC3 mulss xmm0, [esp+0x2C]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esp + 0x48u);  // 00265BC9 addss xmm1, [esp+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x4Cu);  // 00265BCF addss xmm0, [esp+0x4C]
    Push(c, c.ebx);  // 00265BD5 push ebx
    Push(c, c.edx);  // 00265BD6 push edx
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00265BD7 movss [esp+0x24], xmm1
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00265BDD movss [esp+0x28], xmm0
    CallAt(c, 0x0025FD40, 0x00265BE8);  // 00265BE3 call 0x0025FD40
    c.esp = c.esp + 0xCu;  // 00265BE8 add esp, 0x0C
    c.edi = Pop(c);  // 00265BEB pop edi
    c.esi = Pop(c);  // 00265BEC pop esi
    c.esp = c.ebp;  // 00265BED mov esp, ebp
    c.ebp = Pop(c);  // 00265BEF pop ebp
    return Ret(c);  // 00265BF0 ret
loc_00265BF1:
    c.eax = R32(c.ebx + 0x3Cu);  // 00265BF1 mov eax, [ebx+0x3C]
    c.ecx = R32(c.eax);  // 00265BF4 mov ecx, [eax]
    c.eax = R32(c.ebp + 0x8u);  // 00265BF6 mov eax, [ebp+0x08]
    Push(c, 0x0u);  // 00265BF9 push 0x00
    Push(c, 0x1u);  // 00265BFB push 0x01
    Push(c, c.ecx);  // 00265BFD push ecx
    CallAt(c, 0x0024E7A0, 0x00265C03);  // 00265BFE call 0x0024E7A0
    c.esp = c.esp + 0xCu;  // 00265C03 add esp, 0x0C
    c.edi = Pop(c);  // 00265C06 pop edi
    c.esi = Pop(c);  // 00265C07 pop esi
    c.esp = c.ebp;  // 00265C08 mov esp, ebp
    c.ebp = Pop(c);  // 00265C0A pop ebp
    return Ret(c);  // 00265C0B ret
}

// Cmd_Give_f (0026D480): the give cheat: a weapon by name, ammo, health or all
void Cmd_Give_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x954F34u);  // 0026D480 mov eax, [0x00954F34]
    c.esp = c.esp - 0xCu;  // 0026D485 sub esp, 0x0C
    ua = c.eax;
    Push(c, c.esi);  // 0026D48A push esi
    if (ua == 0) {  // 0026D48B jnz 0x0026D4AF
        c.eax = R32(c.esp + 0x14u);  // 0026D48D mov eax, [esp+0x14]
        c.esi = R32(c.eax + 0x224u);  // 0026D491 mov esi, [eax+0x224]
        Push(c, 0x83BD78u);  // 0026D497 push 0x83BD78
        CallAt(c, 0x002A93D0, 0x0026D4A1);  // 0026D49C call 0x002A93D0
        Push(c, c.esi);  // 0026D4A1 push esi
        CallAt(c, 0x002BFFD0, 0x0026D4A7);  // 0026D4A2 call 0x002BFFD0
        c.esp = c.esp + 0x8u;  // 0026D4A7 add esp, 0x08
        c.esi = Pop(c);  // 0026D4AA pop esi
        c.esp = c.esp + 0xCu;  // 0026D4AB add esp, 0x0C
        return Ret(c);  // 0026D4AE ret
    }
    Push(c, c.edi);  // 0026D4AF push edi
    c.edi = R32(c.esp + 0x18u);  // 0026D4B0 mov edi, [esp+0x18]
    c.eax = R32(c.edi + 0x350u);  // 0026D4B4 mov eax, [edi+0x350]
    if (int32_t(c.eax) <= 0) {  // 0026D4BC jnle 0x0026D4DD
        c.edi = R32(c.edi + 0x224u);  // 0026D4BE mov edi, [edi+0x224]
        Push(c, 0x83BD58u);  // 0026D4C4 push 0x83BD58
        CallAt(c, 0x002A93D0, 0x0026D4CE);  // 0026D4C9 call 0x002A93D0
        Push(c, c.edi);  // 0026D4CE push edi
        CallAt(c, 0x002BFFD0, 0x0026D4D4);  // 0026D4CF call 0x002BFFD0
        c.esp = c.esp + 0x8u;  // 0026D4D4 add esp, 0x08
        c.edi = Pop(c);  // 0026D4D7 pop edi
        c.esi = Pop(c);  // 0026D4D8 pop esi
        c.esp = c.esp + 0xCu;  // 0026D4D9 add esp, 0x0C
        return Ret(c);  // 0026D4DC ret
    }
    c.ecx = 0x2u;  // 0026D4DD mov ecx, 0x02
    CallAt(c, 0x0024D250, 0x0026D4E7);  // 0026D4E2 call 0x0024D250
    Push(c, c.eax);  // 0026D4E7 push eax
    CallAt(c, 0x001EEB81, 0x0026D4ED);  // 0026D4E8 call 0x001EEB81
    c.esi = c.eax;  // 0026D4ED mov esi, eax
    c.esp = c.esp + 0x4u;  // 0026D4EF add esp, 0x04
    c.ecx = 0x1u;  // 0026D4F2 mov ecx, 0x01
    W32(c.esp + 0x8u, c.esi);  // 0026D4F7 mov [esp+0x08], esi
    CallAt(c, 0x0024D250, 0x0026D500);  // 0026D4FB call 0x0024D250
    c.edx = c.eax;  // 0026D500 mov edx, eax
    ua = c.edx;
    W32(c.esp + 0xCu, c.edx);  // 0026D504 mov [esp+0x0C], edx
    if (ua == 0) goto loc_0026D679;  // 0026D508 jz 0x0026D679
    Push(c, c.ebx);  // 0026D50E push ebx
    c.ebx = c.eax + 0x1u;  // 0026D50F lea ebx, [eax+0x01]
loc_0026D512:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0026D512 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0026D514 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0026D512;  // 0026D517 jnz 0x0026D512
    ua = c.eax; ub = c.ebx;
    c.eax = c.eax - c.ebx;  // 0026D519 sub eax, ebx
    W32(c.esp + 0x14u, c.eax);  // 0026D51B mov [esp+0x14], eax
    if (ua == ub) goto loc_0026D678;  // 0026D51F jz 0x0026D678
    Push(c, 0x1869Fu);  // 0026D525 push 0x1869F
    Push(c, 0x83BD34u);  // 0026D52A push 0x83BD34
    Push(c, c.edx);  // 0026D52F push edx
    CallAt(c, 0x000441C0, 0x0026D535);  // 0026D530 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 0026D535 add esp, 0x0C
    if (c.esi != 0) {  // 0026D53A jz 0x0026D546
        c.eax = R32(c.edi + 0x350u);  // 0026D53C mov eax, [edi+0x350]
        c.eax = c.eax + c.esi;  // 0026D542 add eax, esi
        goto loc_0026D55D;  // 0026D544 jmp 0x0026D55D
    }
    c.ecx = R32(c.edi + 0x23Cu);  // 0026D546 mov ecx, [edi+0x23C]
    c.edx = R32(0x950CECu);  // 0026D54C mov edx, [0x00950CEC]
    W32(c.ecx + 0x108u, c.edx);  // 0026D552 mov [ecx+0x108], edx
    c.eax = R32(0x950CECu);  // 0026D558 mov eax, [0x00950CEC]
loc_0026D55D:
    Push(c, c.ebp);  // 0026D55D push ebp
    c.ebp = R32(0x95F4D4u);  // 0026D55E mov ebp, [0x0095F4D4]
    c.ebx = 0x1u;  // 0026D564 mov ebx, 0x01
    ua = c.ebp; ub = c.ebx;
    W32(c.edi + 0x350u, c.eax);  // 0026D56B mov [edi+0x350], eax
    W32(0x986018u, 0x1u);  // 0026D571 mov dword ptr [0x00986018], 0x01
    if (int32_t(ua) < int32_t(ub)) goto loc_0026D596;  // 0026D57B jl 0x0026D596
    c.ecx = c.ecx;  // 0026D57D lea ecx, [ecx]
loc_0026D580:
    c.esi = R32(c.edi + 0x23Cu);  // 0026D580 mov esi, [edi+0x23C]
    c.eax = c.ebx;  // 0026D586 mov eax, ebx
    CallAt(c, 0x002B5690, 0x0026D58D);  // 0026D588 call 0x002B5690
    c.ebx = c.ebx + 1u;  // 0026D58D inc ebx
    if (int32_t(c.ebx) <= int32_t(c.ebp)) goto loc_0026D580;  // 0026D590 jle 0x0026D580
    c.esi = R32(c.esp + 0x10u);  // 0026D592 mov esi, [esp+0x10]
loc_0026D596:
    ua = c.esi;
    W32(0x986018u, 0x0u);  // 0026D598 mov dword ptr [0x00986018], 0x00
    if (ua != 0) {  // 0026D5A2 jz 0x0026D5C4
        c.ecx = R32(c.edi + 0x23Cu);  // 0026D5A4 mov ecx, [edi+0x23C]
        c.eax = R32(c.ecx + 0x80u);  // 0026D5AA mov eax, [ecx+0x80]
        if (c.eax == 0) goto loc_0026D60B;  // 0026D5B2 jz 0x0026D60B
        Push(c, 0x1u);  // 0026D5B4 push 0x01
        Push(c, c.esi);  // 0026D5B6 push esi
        Push(c, c.eax);  // 0026D5B7 push eax
        c.eax = c.edi;  // 0026D5B8 mov eax, edi
        CallAt(c, 0x0024E7A0, 0x0026D5BF);  // 0026D5BA call 0x0024E7A0
        c.esp = c.esp + 0xCu;  // 0026D5BF add esp, 0x0C
        goto loc_0026D60B;  // 0026D5C2 jmp 0x0026D60B
    }
    c.esi = 0x1u;  // 0026D5C4 mov esi, 0x01
    if (int32_t(c.ebp) < int32_t(c.esi)) goto loc_0026D607;  // 0026D5CB jl 0x0026D607
    c.ecx = c.ecx;  // 0026D5CD lea ecx, [ecx]
loc_0026D5D0:
    c.ecx = c.esi;  // 0026D5D0 mov ecx, esi
    c.ecx = c.ecx & 0x1Fu;  // 0026D5D2 and ecx, 0x1F
    c.edx = 0x1u;  // 0026D5D5 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 0026D5DA shl edx, cl
    c.ecx = R32(c.edi + 0x23Cu);  // 0026D5DC mov ecx, [edi+0x23C]
    c.eax = c.esi;  // 0026D5E2 mov eax, esi
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0026D5E4 sar eax, 0x05
    if ((R32(c.ecx + c.eax * 4 + 0x3F0u) & c.edx) != 0) {  // 0026D5EE jz 0x0026D602
        Push(c, 0x1u);  // 0026D5F0 push 0x01
        Push(c, 0x3E6u);  // 0026D5F2 push 0x3E6
        Push(c, c.esi);  // 0026D5F7 push esi
        c.eax = c.edi;  // 0026D5F8 mov eax, edi
        CallAt(c, 0x0024E7A0, 0x0026D5FF);  // 0026D5FA call 0x0024E7A0
        c.esp = c.esp + 0xCu;  // 0026D5FF add esp, 0x0C
    }
    c.esi = c.esi + 1u;  // 0026D602 inc esi
    if (int32_t(c.esi) <= int32_t(c.ebp)) goto loc_0026D5D0;  // 0026D605 jle 0x0026D5D0
loc_0026D607:
    c.esi = R32(c.esp + 0x10u);  // 0026D607 mov esi, [esp+0x10]
loc_0026D60B:
    c.edx = R32(c.esp + 0x14u);  // 0026D60B mov edx, [esp+0x14]
    Push(c, 0x7u);  // 0026D60F push 0x07
    Push(c, 0x83BD24u);  // 0026D611 push 0x83BD24
    Push(c, c.edx);  // 0026D616 push edx
    CallAt(c, 0x000441C0, 0x0026D61C);  // 0026D617 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 0026D61C add esp, 0x0C
    if (c.eax != 0) goto loc_0026D677;  // 0026D621 jnz 0x0026D677
    if (c.esi == 0) goto loc_0026D677;  // 0026D625 jz 0x0026D677
    c.ebx = R32(0x95F4D4u);  // 0026D627 mov ebx, [0x0095F4D4]
    c.esi = 0x1u;  // 0026D62D mov esi, 0x01
    if (int32_t(c.ebx) < int32_t(c.esi)) goto loc_0026D677;  // 0026D634 jl 0x0026D677
    goto loc_0026D640;  // 0026D636 jmp 0x0026D640
loc_0026D640:
    c.edx = R32(c.edi + 0x23Cu);  // 0026D640 mov edx, [edi+0x23C]
    c.ecx = c.esi;  // 0026D646 mov ecx, esi
    c.ecx = c.ecx & 0x1Fu;  // 0026D648 and ecx, 0x1F
    c.eax = 0x1u;  // 0026D64B mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 0026D650 shl eax, cl
    c.ecx = c.esi;  // 0026D652 mov ecx, esi
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0026D654 sar ecx, 0x05
    if ((R32(c.edx + c.ecx * 4 + 0x3F0u) & c.eax) != 0) {  // 0026D65E jz 0x0026D672
        c.eax = R32(c.esp + 0x10u);  // 0026D660 mov eax, [esp+0x10]
        Push(c, 0x1u);  // 0026D664 push 0x01
        Push(c, c.eax);  // 0026D666 push eax
        Push(c, c.esi);  // 0026D667 push esi
        c.eax = c.edi;  // 0026D668 mov eax, edi
        CallAt(c, 0x0024E7A0, 0x0026D66F);  // 0026D66A call 0x0024E7A0
        c.esp = c.esp + 0xCu;  // 0026D66F add esp, 0x0C
    }
    c.esi = c.esi + 1u;  // 0026D672 inc esi
    if (int32_t(c.esi) <= int32_t(c.ebx)) goto loc_0026D640;  // 0026D675 jle 0x0026D640
loc_0026D677:
    c.ebp = Pop(c);  // 0026D677 pop ebp
loc_0026D678:
    c.ebx = Pop(c);  // 0026D678 pop ebx
loc_0026D679:
    c.edi = Pop(c);  // 0026D679 pop edi
    c.esi = Pop(c);  // 0026D67A pop esi
    c.esp = c.esp + 0xCu;  // 0026D67B add esp, 0x0C
    return Ret(c);  // 0026D67E ret
}

// G_RunItem (0026FB00): moves a dropped item along its trajectory: traces, links, bounces or stops it and runs its think
void G_RunItem(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0026FB00 push ebp
    c.ebp = c.esp;  // 0026FB01 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0026FB03 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 0026FB06 sub esp, 0x54
    Push(c, c.ebx);  // 0026FB09 push ebx
    Push(c, c.esi);  // 0026FB0A push esi
    c.esi = c.eax;  // 0026FB0B mov esi, eax
    c.eax = R32(c.esi + 0xCu);  // 0026FB0D mov eax, [esi+0x0C]
    c.ebx = 0u;  // 0026FB10 xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.edi);  // 0026FB14 push edi
    W32(c.esp + 0x50u, c.ebx);  // 0026FB15 mov [esp+0x50], ebx
    W32(c.esp + 0x54u, c.ebx);  // 0026FB19 mov [esp+0x54], ebx
    if (ua != ub) goto loc_0026FB3F;  // 0026FB1D jnz 0x0026FB3F
    if ((uint32_t(R8(c.esi + 0x2A0u)) & 0x1u) != 0) goto loc_0026FB3F;  // 0026FB26 jnz 0x0026FB3F
    c.ecx = R32(c.esi + 0x14u);  // 0026FB28 mov ecx, [esi+0x14]
    c.eax = 0x5u;  // 0026FB2B mov eax, 0x05
    if (c.ecx == c.eax) goto loc_0026FB3F;  // 0026FB32 jz 0x0026FB3F
    W32(c.esi + 0x14u, c.eax);  // 0026FB34 mov [esi+0x14], eax
    c.eax = R32(0x98540Cu);  // 0026FB37 mov eax, [0x0098540C]
    W32(c.esi + 0x18u, c.eax);  // 0026FB3C mov [esi+0x18], eax
loc_0026FB3F:
    c.eax = R32(c.esi + 0x14u);  // 0026FB3F mov eax, [esi+0x14]
    ua = c.eax; ub = c.ebx;
    c.edi = c.esi + 0x14u;  // 0026FB44 lea edi, [esi+0x14]
    if (ua == ub) goto loc_0026FC91;  // 0026FB47 jz 0x0026FC91
    if (c.eax == 0x8u) goto loc_0026FC91;  // 0026FB50 jz 0x0026FC91
    Push(c, c.esi);  // 0026FB56 push esi
    CallAt(c, 0x002AE8F0, 0x0026FB5C);  // 0026FB57 call 0x002AE8F0
    if ((c.eax & 0xFF) == 0) goto loc_0026FC91;  // 0026FB5E jz 0x0026FC91
    c.eax = R32(0x98540Cu);  // 0026FB64 mov eax, [0x0098540C]
    c.ecx = c.esp + 0x10u;  // 0026FB69 lea ecx, [esp+0x10]
    CallAt(c, 0x002D62C0, 0x0026FB72);  // 0026FB6D call 0x002D62C0
    c.eax = R32(c.esi + 0x2A8u);  // 0026FB72 mov eax, [esi+0x2A8]
    if (c.eax == c.ebx) {  // 0026FB7A jnz 0x0026FB81
        c.eax = 0x491u;  // 0026FB7C mov eax, 0x491
    }
    ua = uint32_t(R8(c.esi + 0x10u)); ub = 0x10u;
    Push(c, c.eax);  // 0026FB85 push eax
    c.ebx = c.esi + 0x140u;  // 0026FB86 lea ebx, [esi+0x140]
    if ((ua & ub) != 0) {  // 0026FB8C jz 0x0026FBB5
        c.ecx = R32(c.esi + 0x1A0u);  // 0026FB8E mov ecx, [esi+0x1A0]
        Push(c, c.ecx);  // 0026FB94 push ecx
        c.edx = c.esp + 0x18u;  // 0026FB95 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0026FB99 push edx
        c.eax = c.esi + 0xF0u;  // 0026FB9A lea eax, [esi+0xF0]
        Push(c, c.eax);  // 0026FBA0 push eax
        c.ecx = c.esi + 0xE0u;  // 0026FBA1 lea ecx, [esi+0xE0]
        Push(c, c.ecx);  // 0026FBA7 push ecx
        c.edx = c.esp + 0x34u;  // 0026FBA8 lea edx, [esp+0x34]
        Push(c, c.ebx);  // 0026FBAC push ebx
        Push(c, c.edx);  // 0026FBAD push edx
        CallAt(c, 0x002601A0, 0x0026FBB3);  // 0026FBAE call 0x002601A0
        goto loc_0026FBDA;  // 0026FBB3 jmp 0x0026FBDA
    }
    c.eax = R32(c.esi + 0x1A0u);  // 0026FBB5 mov eax, [esi+0x1A0]
    Push(c, c.eax);  // 0026FBBB push eax
    c.ecx = c.esp + 0x18u;  // 0026FBBC lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0026FBC0 push ecx
    c.edx = c.esi + 0xF0u;  // 0026FBC1 lea edx, [esi+0xF0]
    Push(c, c.edx);  // 0026FBC7 push edx
    c.eax = c.esi + 0xE0u;  // 0026FBC8 lea eax, [esi+0xE0]
    Push(c, c.eax);  // 0026FBCE push eax
    c.ecx = c.esp + 0x34u;  // 0026FBCF lea ecx, [esp+0x34]
    Push(c, c.ebx);  // 0026FBD3 push ebx
    Push(c, c.ecx);  // 0026FBD4 push ecx
    CallAt(c, 0x002601E0, 0x0026FBDA);  // 0026FBD5 call 0x002601E0
loc_0026FBDA:
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 0026FBDA movss xmm0, dword ptr [esp+0x3C]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x79u)));  // 0026FBE0 mov al, byte ptr [esp+0x79]
    W32(c.ebx, c.xmm[0].u[0]);  // 0026FBE4 movss [ebx], xmm0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 0026FBE8 movss xmm0, dword ptr [esp+0x40]
    W32(c.esi + 0x144u, c.xmm[0].u[0]);  // 0026FBEE movss [esi+0x144], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0026FBF6 movss xmm0, dword ptr [esp+0x44]
    c.esp = c.esp + 0x1Cu;  // 0026FBFC add esp, 0x1C
    ua = (c.eax & 0xFF);
    W32(c.esi + 0x148u, c.xmm[0].u[0]);  // 0026FC01 movss [esi+0x148], xmm0
    if (ua != 0) {  // 0026FC09 jz 0x0026FC14
        c.xmm[0] = X86Xmm{};  // 0026FC0B xorps xmm0, xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0026FC0E movss [esp+0x40], xmm0
    }
    c.edi = c.esi;  // 0026FC14 mov edi, esi
    CallAt(c, 0x002D7FE0, 0x0026FC1B);  // 0026FC16 call 0x002D7FE0
    c.edi = R32(c.ebp + 0x8u);  // 0026FC1B mov edi, [ebp+0x08]
    Push(c, c.edi);  // 0026FC1E push edi
    CallAt(c, 0x0024AC50, 0x0026FC24);  // 0026FC1F call 0x0024AC50
    c.edx = R32(c.esi + 0x224u);  // 0026FC24 mov edx, [esi+0x224]
    c.esp = c.esp + 0x4u;  // 0026FC2A add esp, 0x04
    c.eax = c.esp + 0xCu;  // 0026FC2D lea eax, [esp+0x0C]
    W32(c.esp + 0xCu, c.edx);  // 0026FC31 mov [esp+0x0C], edx
    CallAt(c, 0x00013860, 0x0026FC3A);  // 0026FC35 call 0x00013860
    if (c.eax == 0) goto loc_0026FC9D;  // 0026FC3C jz 0x0026FC9D
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 0026FC3E movss xmm0, dword ptr [esp+0x40]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 0026FC4B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0026FC9D;  // 0026FC4F jnp 0x0026FC9D
    Push(c, 0x80000000u);  // 0026FC51 push 0x80000000
    Push(c, c.ecx);  // 0026FC56 push ecx
    c.eax = c.esp;  // 0026FC57 mov eax, esp
    Push(c, c.ebx);  // 0026FC59 push ebx
    W32(c.eax, 0x0u);  // 0026FC5A mov dword ptr [eax], 0x00
    CallAt(c, 0x002E01A0, 0x0026FC65);  // 0026FC60 call 0x002E01A0
    c.esp = c.esp + 0xCu;  // 0026FC65 add esp, 0x0C
    if (c.eax != 0) {  // 0026FC6A jz 0x0026FC7D
        Push(c, c.edi);  // 0026FC6C push edi
        Push(c, c.esi);  // 0026FC6D push esi
        CallAt(c, 0x002BE420, 0x0026FC73);  // 0026FC6E call 0x002BE420
        c.esp = c.esp + 0x8u;  // 0026FC73 add esp, 0x08
        c.edi = Pop(c);  // 0026FC76 pop edi
        c.esi = Pop(c);  // 0026FC77 pop esi
        c.ebx = Pop(c);  // 0026FC78 pop ebx
        c.esp = c.ebp;  // 0026FC79 mov esp, ebp
        c.ebp = Pop(c);  // 0026FC7B pop ebp
        return Ret(c);  // 0026FC7C ret
    }
    Push(c, c.esi);  // 0026FC7D push esi
    c.eax = c.esp + 0x24u;  // 0026FC7E lea eax, [esp+0x24]
    CallAt(c, 0x0026ECF0, 0x0026FC87);  // 0026FC82 call 0x0026ECF0
    c.esp = c.esp + 0x4u;  // 0026FC87 add esp, 0x04
    c.edi = Pop(c);  // 0026FC8A pop edi
    c.esi = Pop(c);  // 0026FC8B pop esi
    c.ebx = Pop(c);  // 0026FC8C pop ebx
    c.esp = c.ebp;  // 0026FC8D mov esp, ebp
    c.ebp = Pop(c);  // 0026FC8F pop ebp
    return Ret(c);  // 0026FC90 ret
loc_0026FC91:
    c.eax = R32(c.ebp + 0x8u);  // 0026FC91 mov eax, [ebp+0x08]
    Push(c, c.eax);  // 0026FC94 push eax
    CallAt(c, 0x0024AC50, 0x0026FC9A);  // 0026FC95 call 0x0024AC50
    c.esp = c.esp + 0x4u;  // 0026FC9A add esp, 0x04
loc_0026FC9D:
    c.edi = Pop(c);  // 0026FC9D pop edi
    c.esi = Pop(c);  // 0026FC9E pop esi
    c.ebx = Pop(c);  // 0026FC9F pop ebx
    c.esp = c.ebp;  // 0026FCA0 mov esp, ebp
    c.ebp = Pop(c);  // 0026FCA2 pop ebp
    return Ret(c);  // 0026FCA3 ret
}
}  // namespace decomp

DECOMP_FUNC(00265A40) { decomp::Weapon_FireClusterAtTrace(ctx); }
DECOMP_FUNC(0026D480) { decomp::Cmd_Give_f(ctx); }
DECOMP_FUNC(0026FB00) { decomp::G_RunItem(ctx); }
