// game / g_weapon: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include <cmath>
#include "decomp/fpu.h"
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

}  // namespace
}  // namespace
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// Bullet_Fire (0026F670): (fire in EAX, attacker in EBX; cdecl target, spread, damage, flags): dead.
static void Bullet_Fire(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0026F670 sub esp, 0x0C
    Push(c, c.esi);  // 0026F673 push esi
    Push(c, c.edi);  // 0026F674 push edi
    c.edi = c.eax;  // 0026F675 mov edi, eax
    c.eax = R32(c.esp + 0x1Cu);  // 0026F677 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 0026F67B push eax
    c.esi = c.esp + 0xCu;  // 0026F67C lea esi, [esp+0x0C]
    CallAt(c, 0x00253CB0, 0x0026F685);  // 0026F680 call 0x00253CB0
    c.esp = c.esp + 0x4u;  // 0026F685 add esp, 0x04
    if (c.ebx == 0) {  // 0026F68A jnz 0x0026F69D
        c.ecx = R32(0x95F534u);  // 0026F68C mov ecx, [0x0095F534]
        c.edx = R32(c.ecx + 0x8u);  // 0026F692 mov edx, [ecx+0x08]
        c.eax = R32(c.edx + 0x224u);  // 0026F695 mov eax, [edx+0x224]
        goto loc_0026F6A3;  // 0026F69B jmp 0x0026F6A3
    }
    c.eax = R32(c.ebx + 0x224u);  // 0026F69D mov eax, [ebx+0x224]
loc_0026F6A3:
    c.ecx = R32(c.esp + 0x24u);  // 0026F6A3 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x20u);  // 0026F6A7 mov edx, [esp+0x20]
    Push(c, c.ecx);  // 0026F6AB push ecx
    Push(c, c.eax);  // 0026F6AC push eax
    Push(c, c.edi);  // 0026F6AD push edi
    Push(c, 0x0u);  // 0026F6AE push 0x00
    Push(c, c.edx);  // 0026F6B0 push edx
    c.edx = R32(c.esp + 0x2Cu);  // 0026F6B1 mov edx, [esp+0x2C]
    c.ecx = c.esp + 0x1Cu;  // 0026F6B5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0026F6B9 push ecx
    c.edi = c.edi + 0x24u;  // 0026F6BA add edi, 0x24
    Push(c, c.edi);  // 0026F6BD push edi
    Push(c, c.edx);  // 0026F6BE push edx
    Push(c, c.eax);  // 0026F6BF push eax
    CallAt(c, 0x0026F0A0, 0x0026F6C5);  // 0026F6C0 call 0x0026F0A0
    c.esp = c.esp + 0x24u;  // 0026F6C5 add esp, 0x24
    c.edi = Pop(c);  // 0026F6C8 pop edi
    c.esi = Pop(c);  // 0026F6C9 pop esi
    c.esp = c.esp + 0xCu;  // 0026F6CA add esp, 0x0C
    return Ret(c);  // 0026F6CD ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0026F670) { decomp::exact::Bullet_Fire(ctx); }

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

}  // namespace
}  // namespace

namespace decomp::exact {
// Weapon_FireBullet (002704C0): one bullet: its random spread applied to the aim and the bullet trace run (in: EAX)
static void Weapon_FireBullet(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 002704C0 sub esp, 0x0C
    Push(c, c.ebx);  // 002704C3 push ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 002704C4 mov ebx, [esp+0x1C]
    Push(c, c.ebp);  // 002704C8 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 002704C9 mov ebp, [esp+0x18]
    Push(c, c.esi);  // 002704CD push esi
    Push(c, c.edi);  // 002704CE push edi
    c.edi = c.eax;  // 002704CF mov edi, eax
    c.eax = R32(c.esp + 0x24u);  // 002704D1 mov eax, [esp+0x24]
    Push(c, c.eax);  // 002704D5 push eax
    c.esi = c.esp + 0x14u;  // 002704D6 lea esi, [esp+0x14]
    CallAt(c, 0x00253CB0, 0x002704DF);  // 002704DA call 0x00253CB0
    c.eax = R32(c.ebp + 0x240u);  // 002704DF mov eax, [ebp+0x240]
    c.esp = c.esp + 0x4u;  // 002704E5 add esp, 0x04
    if (c.eax == 0) goto loc_00270510;  // 002704EA jz 0x00270510
    c.eax = R32(c.edi + 0x3Cu);  // 002704EC mov eax, [edi+0x3C]
    LoadSS(c, 0, R32(c.eax + 0x808u));  // 002704EF movss xmm0, dword ptr [eax+0x808]
    if (!(c.xmm[0].f[0] > F(0x83EAFCu))) goto loc_00270510;  // 002704FE jbe 0x00270510
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 00270500 cvtsi2ss xmm0, ebx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x808u));  // 00270504 mulss xmm0, [eax+0x808]
    c.ebx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0027050C cvttss2si ebx, xmm0
loc_00270510:
    c.eax = R32(c.esp + 0x2Cu);  // 00270510 mov eax, [esp+0x2C]
    if (c.eax == 0) {  // 00270516 jnz 0x00270529
        c.ecx = R32(0x95F534u);  // 00270518 mov ecx, [0x0095F534]
        c.edx = R32(c.ecx + 0x8u);  // 0027051E mov edx, [ecx+0x08]
        c.eax = R32(c.edx + 0x224u);  // 00270521 mov eax, [edx+0x224]
        goto loc_0027052F;  // 00270527 jmp 0x0027052F
    }
    c.eax = R32(c.eax + 0x224u);  // 00270529 mov eax, [eax+0x224]
loc_0027052F:
    c.ecx = R32(c.esp + 0x30u);  // 0027052F mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 00270533 push ecx
    Push(c, c.eax);  // 00270534 push eax
    Push(c, c.edi);  // 00270535 push edi
    Push(c, 0x0u);  // 00270536 push 0x00
    Push(c, c.ebx);  // 00270538 push ebx
    c.edx = c.esp + 0x24u;  // 00270539 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0027053D push edx
    c.edi = c.edi + 0x24u;  // 0027053E add edi, 0x24
    Push(c, c.edi);  // 00270541 push edi
    Push(c, c.ebp);  // 00270542 push ebp
    Push(c, c.eax);  // 00270543 push eax
    CallAt(c, 0x0026FCB0, 0x00270549);  // 00270544 call 0x0026FCB0
    c.esp = c.esp + 0x24u;  // 00270549 add esp, 0x24
    c.edi = Pop(c);  // 0027054C pop edi
    c.esi = Pop(c);  // 0027054D pop esi
    c.ebp = Pop(c);  // 0027054E pop ebp
    c.ebx = Pop(c);  // 0027054F pop ebx
    c.esp = c.esp + 0xCu;  // 00270550 add esp, 0x0C
    return Ret(c);  // 00270553 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002704C0) { decomp::exact::Weapon_FireBullet(ctx); }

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
namespace decomp::exact {
static void Weapon_BulletTrace_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 0026FCB0 push ebp
    c.ebp = c.esp;  // 0026FCB1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0026FCB3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x174u;  // 0026FCB6 sub esp, 0x174
    Push(c, c.ebx);  // 0026FCBC push ebx
    c.ebx = R32(c.ebp + 0x10u);  // 0026FCBD mov ebx, [ebp+0x10]
    Push(c, c.esi);  // 0026FCC0 push esi
    Push(c, c.edi);  // 0026FCC1 push edi
loc_0026FCC2:
    c.eax = R32(c.ebp + 0x1Cu);  // 0026FCC2 mov eax, [ebp+0x1C]
    c.ecx = 0u;  // 0026FCC5 xor ecx, ecx
    ua = c.eax; ub = 0xCu;
    W32(c.esp + 0x70u, c.ecx);  // 0026FCCA mov [esp+0x70], ecx
    W32(c.esp + 0x74u, c.ecx);  // 0026FCCE mov [esp+0x74], ecx
    W32(c.esp + 0x38u, c.ecx);  // 0026FCD2 mov [esp+0x38], ecx
    if (int32_t(ua) > int32_t(ub)) goto loc_002704AB;  // 0026FCD6 jnle 0x002704AB
    c.eax = R32(c.ebp + 0x20u);  // 0026FCDC mov eax, [ebp+0x20]
    c.edx = R32(c.eax + 0x3Cu);  // 0026FCDF mov edx, [eax+0x3C]
    c.eax = R32(c.edx + 0x6D0u);  // 0026FCE2 mov eax, [edx+0x6D0]
    if (c.eax != c.ecx) {  // 0026FCEA jz 0x0026FCFE
        W32(c.esp + 0x3Cu, 0x2u);  // 0026FCEC mov dword ptr [esp+0x3C], 0x02
        W32(c.esp + 0x38u, 0x40u);  // 0026FCF4 mov dword ptr [esp+0x38], 0x40
        goto loc_0026FD06;  // 0026FCFC jmp 0x0026FD06
    }
    W32(c.esp + 0x3Cu, 0x1u);  // 0026FCFE mov dword ptr [esp+0x3C], 0x01
loc_0026FD06:
    ua = c.eax; ub = c.ecx;
    c.eax = 0x8DA704u;  // 0026FD08 mov eax, 0x8DA704
    if (ua == ub) {  // 0026FD0D jnz 0x0026FD14
        c.eax = 0x8DA6F0u;  // 0026FD0F mov eax, 0x8DA6F0
    }
    c.ecx = R32(c.ebp + 0x28u);  // 0026FD14 mov ecx, [ebp+0x28]
    c.esi = R32(c.ebp + 0x14u);  // 0026FD17 mov esi, [ebp+0x14]
    LoadSS(c, 0, R32(c.esi));  // 0026FD1A movss xmm0, dword ptr [esi]
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 0026FD1E movss xmm1, dword ptr [esi+0x08]
    LoadSS(c, 2, R32(c.esi + 0x4u));  // 0026FD23 movss xmm2, dword ptr [esi+0x04]
    c.edx = R32(c.ebp + 0x8u);  // 0026FD28 mov edx, [ebp+0x08]
    Push(c, c.ecx);  // 0026FD2B push ecx
    Push(c, c.eax);  // 0026FD2C push eax
    Push(c, 0x280E031u);  // 0026FD2D push 0x280E031
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 0026FD32 movss [esp+0xD8], xmm0
    W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 0026FD3B movss [esp+0xCC], xmm0
    Push(c, c.edx);  // 0026FD44 push edx
    W32(c.esp + 0xD8u, c.xmm[1].u[0]);  // 0026FD45 movss [esp+0xD8], xmm1
    LoadSS(c, 1, R32(c.ebx + 0x8u));  // 0026FD4E movss xmm1, dword ptr [ebx+0x08]
    W32(c.esp + 0xD4u, c.xmm[2].u[0]);  // 0026FD53 movss [esp+0xD4], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0026FD5C movaps xmm0, [esp+0xD0]
    LoadSS(c, 2, R32(c.ebx + 0x4u));  // 0026FD64 movss xmm2, dword ptr [ebx+0x04]
    c.eax = c.esp + 0x160u;  // 0026FD69 lea eax, [esp+0x160]
    { uint32_t ea = (uint32_t)(c.esp + 0x160u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0026FD70 movaps [esp+0x160], xmm0
    LoadSS(c, 0, R32(c.ebx));  // 0026FD78 movss xmm0, dword ptr [ebx]
    Push(c, c.eax);  // 0026FD7C push eax
    c.ecx = c.esp + 0x124u;  // 0026FD7D lea ecx, [esp+0x124]
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 0026FD84 movss [esp+0xC0], xmm0
    W32(c.esp + 0xBCu, c.xmm[1].u[0]);  // 0026FD8D movss [esp+0xBC], xmm1
    W32(c.esp + 0xB8u, c.xmm[2].u[0]);  // 0026FD96 movss [esp+0xB8], xmm2
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 0026FD9F movss [esp+0xB4], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0xB4u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0026FDA8 movaps xmm0, [esp+0xB4]
    Push(c, c.ecx);  // 0026FDB0 push ecx
    c.edx = c.esp + 0x58u;  // 0026FDB1 lea edx, [esp+0x58]
    Push(c, c.edx);  // 0026FDB5 push edx
    { uint32_t ea = (uint32_t)(c.esp + 0x12Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0026FDB6 movaps [esp+0x12C], xmm0
    CallAt(c, 0x002600C0, 0x0026FDC3);  // 0026FDBE call 0x002600C0
    c.edi = R32(c.ebp + 0xCu);  // 0026FDC3 mov edi, [ebp+0x0C]
    c.ecx = 0u;  // 0026FDC6 xor ecx, ecx
    c.esp = c.esp + 0x1Cu;  // 0026FDC8 add esp, 0x1C
    if (c.edi == c.ecx) goto loc_0026FEA8;  // 0026FDCD jz 0x0026FEA8
    c.eax = R32(c.edi + 0x244u);  // 0026FDD3 mov eax, [edi+0x244]
    if (c.eax == c.ecx) goto loc_0026FEA8;  // 0026FDDB jz 0x0026FEA8
    c.eax = R32(c.eax + 0x4u);  // 0026FDE1 mov eax, [eax+0x04]
    LoadSS(c, 0, R32(c.ebx));  // 0026FDE4 movss xmm0, dword ptr [ebx]
    LoadSS(c, 1, R32(c.ebx + 0x8u));  // 0026FDE8 movss xmm1, dword ptr [ebx+0x08]
    LoadSS(c, 2, R32(c.ebx + 0x4u));  // 0026FDED movss xmm2, dword ptr [ebx+0x04]
    c.esi = 0x1u;  // 0026FDF2 mov esi, 0x01
    W32(c.esp + 0xFCu, c.ecx);  // 0026FDF7 mov [esp+0xFC], ecx
    W32(c.esp + 0x108u, c.ecx);  // 0026FDFE mov [esp+0x108], ecx
    W32(c.esp + 0x10Cu, c.ecx);  // 0026FE05 mov [esp+0x10C], ecx
    W32(c.esp + 0x104u, c.esi);  // 0026FE0C mov [esp+0x104], esi
    W32(c.esp + 0x100u, 0x2u);  // 0026FE13 mov dword ptr [esp+0x100], 0x02
    c.ecx = R32(c.esp + c.eax * 4 + 0xFCu);  // 0026FE1E mov ecx, [esp+eax*4+0xFC]
    c.esi = c.esi << (c.ecx & 31);  // 0026FE25 shl esi, cl
    Push(c, 0x0u);  // 0026FE27 push 0x00
    c.ecx = c.esp + 0x174u;  // 0026FE29 lea ecx, [esp+0x174]
    Push(c, c.ecx);  // 0026FE30 push ecx
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 0026FE31 movss [esp+0xE4], xmm0
    W32(c.esp + 0xE0u, c.xmm[1].u[0]);  // 0026FE3A movss [esp+0xE0], xmm1
    W32(c.esp + 0xDCu, c.xmm[2].u[0]);  // 0026FE43 movss [esp+0xDC], xmm2
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 0026FE4C movss [esp+0xD8], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0xD8u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0026FE55 movaps xmm0, [esp+0xD8]
    Push(c, 0xAu);  // 0026FE5D push 0x0A
    Push(c, c.edi);  // 0026FE5F push edi
    c.eax = c.esi;  // 0026FE60 mov eax, esi
    { uint32_t ea = (uint32_t)(c.esp + 0x180u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0026FE62 movaps [esp+0x180], xmm0
    CallAt(c, 0x00214A90, 0x0026FE6F);  // 0026FE6A call 0x00214A90
    c.eax = R32(c.edi + 0x23Cu);  // 0026FE6F mov eax, [edi+0x23C]
    ua = c.eax;
    Push(c, 0x0u);  // 0026FE77 push 0x00
    if (ua != 0) {  // 0026FE79 jz 0x0026FE96
        c.eax = R32(c.edi + 0x244u);  // 0026FE7B mov eax, [edi+0x244]
        c.ecx = R32(c.eax + 0x4u);  // 0026FE81 mov ecx, [eax+0x04]
        c.edx = c.esp + 0x44u;  // 0026FE84 lea edx, [esp+0x44]
        Push(c, c.edx);  // 0026FE88 push edx
        c.edx = 0x1u;  // 0026FE89 mov edx, 0x01
        c.edx = c.edx << (c.ecx & 31);  // 0026FE8E shl edx, cl
        Push(c, c.ebx);  // 0026FE90 push ebx
        c.edx = c.edx | c.esi;  // 0026FE91 or edx, esi
        Push(c, c.edx);  // 0026FE93 push edx
        goto loc_0026FE9D;  // 0026FE94 jmp 0x0026FE9D
    }
    c.eax = c.esp + 0x44u;  // 0026FE96 lea eax, [esp+0x44]
    Push(c, c.eax);  // 0026FE9A push eax
    Push(c, c.ebx);  // 0026FE9B push ebx
    Push(c, c.esi);  // 0026FE9C push esi
loc_0026FE9D:
    Push(c, 0x10u);  // 0026FE9D push 0x10
    Push(c, c.edi);  // 0026FE9F push edi
    CallAt(c, 0x00204390, 0x0026FEA5);  // 0026FEA0 call 0x00204390
    c.esi = R32(c.ebp + 0x14u);  // 0026FEA5 mov esi, [ebp+0x14]
loc_0026FEA8:
    c.ecx = R32(c.esp + 0x3Cu);  // 0026FEA8 mov ecx, [esp+0x3C]
    c.edx = R32(c.ebp + 0x18u);  // 0026FEAC mov edx, [ebp+0x18]
    LoadSS(c, 0, R32(c.ebx));  // 0026FEAF movss xmm0, dword ptr [ebx]
    LoadSS(c, 1, R32(c.ebx + 0x8u));  // 0026FEB3 movss xmm1, dword ptr [ebx+0x08]
    LoadSS(c, 2, R32(c.ebx + 0x4u));  // 0026FEB8 movss xmm2, dword ptr [ebx+0x04]
    Push(c, c.ecx);  // 0026FEBD push ecx
    Push(c, c.edx);  // 0026FEBE push edx
    c.eax = c.esp + 0x48u;  // 0026FEBF lea eax, [esp+0x48]
    Push(c, c.eax);  // 0026FEC3 push eax
    c.ecx = c.esp + 0x16Cu;  // 0026FEC4 lea ecx, [esp+0x16C]
    W32(c.esp + 0xF8u, c.xmm[0].u[0]);  // 0026FECB movss [esp+0xF8], xmm0
    W32(c.esp + 0xF4u, c.xmm[1].u[0]);  // 0026FED4 movss [esp+0xF4], xmm1
    W32(c.esp + 0xF0u, c.xmm[2].u[0]);  // 0026FEDD movss [esp+0xF0], xmm2
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 0026FEE6 movss [esp+0xEC], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0xECu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0026FEEF movaps xmm0, [esp+0xEC]
    Push(c, c.ecx);  // 0026FEF7 push ecx
    Push(c, c.edi);  // 0026FEF8 push edi
    { uint32_t ea = (uint32_t)(c.esp + 0x174u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0026FEF9 movaps [esp+0x174], xmm0
    CallAt(c, 0x0025D960, 0x0026FF06);  // 0026FF01 call 0x0025D960
    c.ecx = R32(c.esp + 0x84u);  // 0026FF06 mov ecx, [esp+0x84]
    c.eax = c.ecx;  // 0026FF0D mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0026FF0F and eax, 0xFFF
    c.esp = c.esp + 0x14u;  // 0026FF14 add esp, 0x14
    ua = c.eax; ub = 0x540u;
    W32(c.esp + 0x24u, 0x0u);  // 0026FF1C mov dword ptr [esp+0x24], 0x00
    if (int32_t(ua) >= int32_t(ub)) goto loc_0026FF3F;  // 0026FF24 jnl 0x0026FF3F
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0026FF26 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0026FF2D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0026FF3F;  // 0026FF32 jnz 0x0026FF3F
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 0026FF34 mov edx, [eax*8+0x97A968]
    W32(c.esp + 0x24u, c.edx);  // 0026FF3B mov [esp+0x24], edx
loc_0026FF3F:
    LoadSS(c, 0, R32(0x83EB20u));  // 0026FF3F movss xmm0, dword ptr [0x0083EB20]
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x60u);
    LoadSS(c, 0, R32(c.esi));  // 0026FF4C movss xmm0, dword ptr [esi]
    if (!(fa > fb)) goto loc_00270112;  // 0026FF50 jbe 0x00270112
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx);  // 0026FF56 subss xmm0, [ebx]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0026FF5A movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 0026FF60 movss xmm0, dword ptr [esi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x4u);  // 0026FF65 subss xmm0, [ebx+0x04]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0026FF6A movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 0026FF70 movss xmm0, dword ptr [esi+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x8u);  // 0026FF75 subss xmm0, [ebx+0x08]
    c.esi = c.esp + 0x28u;  // 0026FF7A lea esi, [esp+0x28]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0026FF7E movss [esp+0x30], xmm0
    CallAt(c, 0x00297770, 0x0026FF89);  // 0026FF84 call 0x00297770
    LoadSS(c, 6, R32(c.esp + 0x58u));  // 0026FF89 movss xmm6, dword ptr [esp+0x58]
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0026FF8F movss xmm1, dword ptr [esp+0x30]
    LoadSS(c, 5, R32(c.esp + 0x54u));  // 0026FF95 movss xmm5, dword ptr [esp+0x54]
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 0026FF9B movss xmm2, dword ptr [esp+0x2C]
    LoadSS(c, 4, R32(c.esp + 0x50u));  // 0026FFA1 movss xmm4, dword ptr [esp+0x50]
    ua = uint32_t(R8(c.esp + 0x64u)); ub = 0x4u;
    c.xmm[0] = c.xmm[6];  // 0026FFAC movaps xmm0, xmm6
    c.xmm[3] = c.xmm[5];  // 0026FFAF movaps xmm3, xmm5
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0026FFB2 mulss xmm0, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0026FFB6 mulss xmm3, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0026FFBA addss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + 0x28u));  // 0026FFBE movss xmm3, dword ptr [esp+0x28]
    c.xmm[7] = c.xmm[4];  // 0026FFC4 movaps xmm7, xmm4
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[3].f[0]);  // 0026FFC7 mulss xmm7, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 0026FFCB addss xmm0, xmm7
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC5Cu));  // 0026FFCF mulss xmm0, [0x0083EC5C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0026FFD7 mulss xmm4, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 0026FFDB mulss xmm5, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 0026FFDF mulss xmm6, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 0026FFE3 addss xmm4, xmm3
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[2].f[0]);  // 0026FFE7 addss xmm5, xmm2
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 0026FFEB addss xmm6, xmm1
    W32(c.esp + 0x28u, c.xmm[4].u[0]);  // 0026FFEF movss [esp+0x28], xmm4
    W32(c.esp + 0x2Cu, c.xmm[5].u[0]);  // 0026FFF5 movss [esp+0x2C], xmm5
    W32(c.esp + 0x30u, c.xmm[6].u[0]);  // 0026FFFB movss [esp+0x30], xmm6
    if ((ua & ub) != 0) goto loc_002700B6;  // 00270001 jnz 0x002700B6
    c.esi = R32(c.esp + 0x24u);  // 00270007 mov esi, [esp+0x24]
    if (c.esi == 0) goto loc_0027007E;  // 0027000D jz 0x0027007E
    c.eax = R32(c.esi + 0x244u);  // 0027000F mov eax, [esi+0x244]
    if (c.eax == 0) goto loc_00270035;  // 00270017 jz 0x00270035
    c.ecx = R32(c.edi + 0x240u);  // 00270019 mov ecx, [edi+0x240]
    if (c.ecx == 0) goto loc_00270035;  // 00270021 jz 0x00270035
    c.ecx = R32(c.edi + 0x244u);  // 00270023 mov ecx, [edi+0x244]
    c.edx = R32(c.eax + 0x4u);  // 00270029 mov edx, [eax+0x04]
    if (c.edx == R32(c.ecx + 0x4u)) goto loc_002700B6;  // 0027002F jz 0x002700B6
loc_00270035:
    c.ecx = R32(c.esi + 0x23Cu);  // 00270035 mov ecx, [esi+0x23C]
    if (c.ecx == 0) {  // 0027003D jnz 0x0027004B
        if (c.eax == 0) goto loc_00270070;  // 00270041 jz 0x00270070
        c.eax = R32(c.esp + 0x64u);  // 00270043 mov eax, [esp+0x64]
        if (c.eax != 0) goto loc_00270070;  // 00270049 jnz 0x00270070
    }
    c.ecx = c.esi;  // 0027004B mov ecx, esi
    CallAt(c, 0x0024BAD0, 0x00270052);  // 0027004D call 0x0024BAD0
    if (c.eax != 0) goto loc_002701B6;  // 00270054 jnz 0x002701B6
    c.eax = R32(c.esi + 0x29Cu);  // 0027005A mov eax, [esi+0x29C]
    if (c.eax == 0) goto loc_002701B6;  // 00270062 jz 0x002701B6
    W32(c.esp + 0x64u, 0x700000u);  // 00270068 mov dword ptr [esp+0x64], 0x700000
loc_00270070:
    c.eax = R32(c.esi + 0x23Cu);  // 00270070 mov eax, [esi+0x23C]
    if (c.eax != 0) goto loc_002701B6;  // 00270078 jnz 0x002701B6
loc_0027007E:
    c.eax = c.ebp + 0x8u;  // 0027007E lea eax, [ebp+0x08]
    CallAt(c, 0x00013860, 0x00270086);  // 00270081 call 0x00013860
    c.ecx = c.eax;  // 00270086 mov ecx, eax
    c.eax = R32(c.esp + 0x64u);  // 00270088 mov eax, [esp+0x64]
    if (c.ecx == 0) c.ecx = c.edi;  // 0027008E cmovz ecx, edi
    c.eax = uint32_t(int32_t(c.eax) >> 20u);  // 00270091 sar eax, 0x14
    c.eax = c.eax & 0x1Fu;  // 00270094 and eax, 0x1F
    Push(c, c.eax);  // 00270097 push eax
    c.eax = R32(c.ebp + 0x20u);  // 00270098 mov eax, [ebp+0x20]
    c.edx = R32(c.eax + 0x3Cu);  // 0027009B mov edx, [eax+0x3C]
    c.edi = R32(c.edx);  // 0027009E mov edi, [edx]
    c.eax = c.esp + 0x44u;  // 002700A0 lea eax, [esp+0x44]
    Push(c, c.eax);  // 002700A4 push eax
    c.eax = c.esp + 0x58u;  // 002700A5 lea eax, [esp+0x58]
    CallAt(c, 0x0028A370, 0x002700AE);  // 002700A9 call 0x0028A370
    c.edi = R32(c.ebp + 0xCu);  // 002700AE mov edi, [ebp+0x0C]
    goto loc_002701AF;  // 002700B1 jmp 0x002701AF
loc_002700B6:
    LoadSS(c, 0, R32(c.ebx));  // 002700B6 movss xmm0, dword ptr [ebx]
    c.ecx = R32(c.ebp + 0x20u);  // 002700BA mov ecx, [ebp+0x20]
    LoadSS(c, 1, R32(c.ebx + 0x8u));  // 002700BD movss xmm1, dword ptr [ebx+0x08]
    LoadSS(c, 2, R32(c.ebx + 0x4u));  // 002700C2 movss xmm2, dword ptr [ebx+0x04]
    c.edx = R32(c.ecx + 0x3Cu);  // 002700C7 mov edx, [ecx+0x3C]
    c.esi = R32(c.edx);  // 002700CA mov esi, [edx]
    c.eax = c.esp + 0x40u;  // 002700CC lea eax, [esp+0x40]
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 002700D0 movss [esp+0x8C], xmm0
    W32(c.esp + 0x88u, c.xmm[1].u[0]);  // 002700D9 movss [esp+0x88], xmm1
    W32(c.esp + 0x84u, c.xmm[2].u[0]);  // 002700E2 movss [esp+0x84], xmm2
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 002700EB movss [esp+0x80], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002700F4 movaps xmm0, [esp+0x80]
    Push(c, c.eax);  // 002700FC push eax
    c.ecx = c.esp + 0x144u;  // 002700FD lea ecx, [esp+0x144]
    { uint32_t ea = (uint32_t)(c.esp + 0x144u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00270104 movaps [esp+0x144], xmm0
    Push(c, c.ecx);  // 0027010C push ecx
    goto loc_002701AA;  // 0027010D jmp 0x002701AA
loc_00270112:
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 00270112 movss xmm1, dword ptr [esi+0x08]
    LoadSS(c, 2, R32(c.esi + 0x4u));  // 00270117 movss xmm2, dword ptr [esi+0x04]
    c.edx = R32(c.ebp + 0x20u);  // 0027011C mov edx, [ebp+0x20]
    c.eax = R32(c.edx + 0x3Cu);  // 0027011F mov eax, [edx+0x3C]
    c.esi = R32(c.eax);  // 00270122 mov esi, [eax]
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 00270124 movss [esp+0x9C], xmm0
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0027012D movss [esp+0x90], xmm0
    W32(c.esp + 0x98u, c.xmm[1].u[0]);  // 00270136 movss [esp+0x98], xmm1
    LoadSS(c, 1, R32(c.ebx + 0x8u));  // 0027013F movss xmm1, dword ptr [ebx+0x08]
    W32(c.esp + 0x94u, c.xmm[2].u[0]);  // 00270144 movss [esp+0x94], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0027014D movaps xmm0, [esp+0x90]
    LoadSS(c, 2, R32(c.ebx + 0x4u));  // 00270155 movss xmm2, dword ptr [ebx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x120u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0027015A movaps [esp+0x120], xmm0
    LoadSS(c, 0, R32(c.ebx));  // 00270162 movss xmm0, dword ptr [ebx]
    c.ecx = c.esp + 0x120u;  // 00270166 lea ecx, [esp+0x120]
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 0027016D movss [esp+0xBC], xmm0
    W32(c.esp + 0xB8u, c.xmm[1].u[0]);  // 00270176 movss [esp+0xB8], xmm1
    W32(c.esp + 0xB4u, c.xmm[2].u[0]);  // 0027017F movss [esp+0xB4], xmm2
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 00270188 movss [esp+0xB0], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00270191 movaps xmm0, [esp+0xB0]
    Push(c, c.ecx);  // 00270199 push ecx
    c.edx = c.esp + 0x134u;  // 0027019A lea edx, [esp+0x134]
    { uint32_t ea = (uint32_t)(c.esp + 0x134u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002701A1 movaps [esp+0x134], xmm0
    Push(c, c.edx);  // 002701A9 push edx
loc_002701AA:
    CallAt(c, 0x0027AB40, 0x002701AF);  // 002701AA call 0x0027AB40
loc_002701AF:
    c.esi = R32(c.esp + 0x2Cu);  // 002701AF mov esi, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 002701B3 add esp, 0x08
loc_002701B6:
    if ((uint32_t(R8(c.esp + 0x68u)) & 0x10u) == 0) goto loc_0027029A;  // 002701BB jz 0x0027029A
    c.eax = R32(c.ebp + 0x14u);  // 002701C1 mov eax, [ebp+0x14]
    LoadSS(c, 0, R32(c.eax));  // 002701C4 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx);  // 002701C8 subss xmm0, [ebx]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002701CC movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 002701D2 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x4u);  // 002701D7 subss xmm0, [ebx+0x04]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002701DC movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 002701E2 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x8u);  // 002701E7 subss xmm0, [ebx+0x08]
    c.esi = c.esp + 0x18u;  // 002701EC lea esi, [esp+0x18]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002701F0 movss [esp+0x20], xmm0
    CallAt(c, 0x00297770, 0x002701FB);  // 002701F6 call 0x00297770
    LoadSS(c, 3, R32(c.esp + 0x20u));  // 002701FB movss xmm3, dword ptr [esp+0x20]
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 00270201 movss xmm0, dword ptr [esp+0x58]
    LoadSS(c, 4, R32(c.esp + 0x1Cu));  // 00270207 movss xmm4, dword ptr [esp+0x1C]
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 0027020D movss xmm1, dword ptr [esp+0x54]
    LoadSS(c, 5, R32(c.esp + 0x18u));  // 00270213 movss xmm5, dword ptr [esp+0x18]
    c.xmm[2] = X86Xmm{};  // 00270219 xorps xmm2, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 0027021C mulss xmm1, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00270220 mulss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00270224 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 00270228 movss xmm1, dword ptr [esp+0x50]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0027022E mulss xmm1, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00270232 addss xmm0, xmm1
    c.xmm[1] = c.xmm[2];  // 00270236 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00270239 subss xmm1, xmm0
    if (c.xmm[1].f[0] >= F(0x83EC68u)) {  // 00270244 jb 0x00270254
        LoadSS(c, 0, R32(0x83EC24u));  // 00270246 movss xmm0, dword ptr [0x0083EC24]
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0027024E divss xmm0, xmm1
        goto loc_00270257;  // 00270252 jmp 0x00270257
    }
    c.xmm[0] = c.xmm[2];  // 00270254 movaps xmm0, xmm2
loc_00270257:
    c.eax = R32(c.ebp + 0x1Cu);  // 00270257 mov eax, [ebp+0x1C]
    c.xmm[1] = c.xmm[0];  // 0027025A movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0027025D mulss xmm1, xmm5
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x40u));  // 00270261 addss xmm1, [esp+0x40]
    W32(c.ebx, c.xmm[1].u[0]);  // 00270267 movss [ebx], xmm1
    c.xmm[1] = c.xmm[0];  // 0027026B movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 0027026E mulss xmm1, xmm4
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x44u));  // 00270272 addss xmm1, [esp+0x44]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00270278 mulss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x48u));  // 0027027C addss xmm0, [esp+0x48]
    c.eax = c.eax + 1u;  // 00270282 inc eax
    W32(c.ebx + 0x4u, c.xmm[1].u[0]);  // 00270283 movss [ebx+0x04], xmm1
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 00270288 movss [ebx+0x08], xmm0
    W32(c.ebp + 0x28u, c.xmm[2].u[0]);  // 0027028D movss [ebp+0x28], xmm2
    W32(c.ebp + 0x1Cu, c.eax);  // 00270292 mov [ebp+0x1C], eax
    goto loc_0026FCC2;  // 00270295 jmp 0x0026FCC2
loc_0027029A:
    if (c.esi == 0) goto loc_002704AB;  // 0027029C jz 0x002704AB
    c.eax = R32(c.esi + 0x29Cu);  // 002702A2 mov eax, [esi+0x29C]
    if (c.eax == 0) goto loc_002704AB;  // 002702AA jz 0x002704AB
    c.ecx = R32(c.edi + 0x240u);  // 002702B0 mov ecx, [edi+0x240]
    if (c.ecx == 0) goto loc_002702C8;  // 002702B8 jz 0x002702C8
    c.eax = R32(c.edi + 0x3CCu);  // 002702BA mov eax, [edi+0x3CC]
    if (c.eax == 0) goto loc_002702C8;  // 002702C2 jz 0x002702C8
    if (R32(c.eax) == c.esi) goto loc_002702E4;  // 002702C6 jz 0x002702E4
loc_002702C8:
    c.eax = R32(c.esi + 0x244u);  // 002702C8 mov eax, [esi+0x244]
    if (c.eax == 0) goto loc_00270305;  // 002702D0 jz 0x00270305
    if (c.ecx == 0) goto loc_00270305;  // 002702D4 jz 0x00270305
    c.ecx = R32(c.edi + 0x244u);  // 002702D6 mov ecx, [edi+0x244]
    c.edx = R32(c.eax + 0x4u);  // 002702DC mov edx, [eax+0x04]
    if (c.edx != R32(c.ecx + 0x4u)) goto loc_00270305;  // 002702E2 jnz 0x00270305
loc_002702E4:
    c.eax = R32(c.ebp + 0x24u);  // 002702E4 mov eax, [ebp+0x24]
    c.ecx = R32(c.ebp + 0x20u);  // 002702E7 mov ecx, [ebp+0x20]
    c.edx = R32(c.ebp + 0x1Cu);  // 002702EA mov edx, [ebp+0x1C]
    Push(c, 0x0u);  // 002702ED push 0x00
    Push(c, c.eax);  // 002702EF push eax
    c.eax = R32(c.ebp + 0x18u);  // 002702F0 mov eax, [ebp+0x18]
    Push(c, c.ecx);  // 002702F3 push ecx
    c.ecx = R32(c.ebp + 0x14u);  // 002702F4 mov ecx, [ebp+0x14]
    c.edx = c.edx + 1u;  // 002702F7 inc edx
    Push(c, c.edx);  // 002702F8 push edx
    Push(c, c.eax);  // 002702F9 push eax
    Push(c, c.ecx);  // 002702FA push ecx
    c.edx = c.esp + 0x30u;  // 002702FB lea edx, [esp+0x30]
    Push(c, c.edx);  // 002702FF push edx
    goto loc_00270477;  // 00270300 jmp 0x00270477
loc_00270305:
    c.ebx = R32(c.esi + 0x23Cu);  // 00270305 mov ebx, [esi+0x23C]
    if (c.ebx == 0) goto loc_00270418;  // 0027030D jz 0x00270418
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00270313 movss xmm0, dword ptr [esp+0x40]
    c.eax = R32(c.ebp + 0x20u);  // 00270319 mov eax, [ebp+0x20]
    c.esi = c.ebx;  // 0027031C mov esi, ebx
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi);  // 0027031E subss xmm0, [esi]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00270322 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 00270328 movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x4u);  // 0027032E subss xmm0, [esi+0x04]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00270333 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 00270339 movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x8u);  // 0027033F subss xmm0, [esi+0x08]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00270344 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0027034A movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0027034F movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 00270355 xorps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 00270358 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax);  // 0027035B subss xmm1, [eax]
    c.esi = c.esp + 0x18u;  // 0027035F lea esi, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00270363 movss [esp+0x1C], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00270369 movss [esp+0x20], xmm0
    CallAt(c, 0x00297770, 0x00270374);  // 0027036F call 0x00297770
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00270374 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 0027037A mulss xmm0, [esp+0x30]
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 00270380 movss xmm1, dword ptr [esp+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x2Cu));  // 00270386 mulss xmm1, [esp+0x2C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0027038C addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00270390 movss xmm1, dword ptr [esp+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x28u));  // 00270396 mulss xmm1, [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0027039C addss xmm0, xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002703A0 movss [esp+0x34], xmm0
    c.eax = R32(c.esp + 0x34u);  // 002703A6 mov eax, [esp+0x34]
    c.eax = c.eax & 0x7FFFFFFFu;  // 002703AA and eax, 0x7FFFFFFF
    W32(c.esp + 0x34u, c.eax);  // 002703AF mov [esp+0x34], eax
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 002703B3 movss xmm0, dword ptr [esp+0x34]
    if (c.xmm[0].f[0] > F(0x83ED78u)) {  // 002703C0 jbe 0x002703EF
        c.ecx = R32(c.esp + 0x24u);  // 002703C2 mov ecx, [esp+0x24]
        c.eax = R32(c.ecx + 0x224u);  // 002703C6 mov eax, [ecx+0x224]
        c.edx = R32(c.ebp + 0x24u);  // 002703CC mov edx, [ebp+0x24]
        c.ecx = R32(c.ebp + 0x20u);  // 002703CF mov ecx, [ebp+0x20]
        Push(c, 0x0u);  // 002703D2 push 0x00
        Push(c, c.edx);  // 002703D4 push edx
        c.edx = R32(c.ebp + 0x1Cu);  // 002703D5 mov edx, [ebp+0x1C]
        Push(c, c.ecx);  // 002703D8 push ecx
        c.ecx = R32(c.ebp + 0x18u);  // 002703D9 mov ecx, [ebp+0x18]
        c.edx = c.edx + 1u;  // 002703DC inc edx
        Push(c, c.edx);  // 002703DD push edx
        c.edx = R32(c.ebp + 0x14u);  // 002703DE mov edx, [ebp+0x14]
        Push(c, c.ecx);  // 002703E1 push ecx
        Push(c, c.edx);  // 002703E2 push edx
        c.ecx = c.esp + 0x30u;  // 002703E3 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 002703E7 push ecx
        Push(c, c.edi);  // 002703E8 push edi
        Push(c, c.eax);  // 002703E9 push eax
        goto loc_0027047F;  // 002703EA jmp 0x0027047F
    }
    ua = c.ebx;
    c.esi = R32(c.esp + 0x24u);  // 002703F1 mov esi, [esp+0x24]
    if (ua == 0) goto loc_00270418;  // 002703F5 jz 0x00270418
    c.ebx = R32(c.ebp + 0x20u);  // 002703F7 mov ebx, [ebp+0x20]
    c.edx = R32(c.ebx + 0x3Cu);  // 002703FA mov edx, [ebx+0x3C]
    c.eax = R32(c.edx);  // 002703FD mov eax, [edx]
    c.edx = R32(c.ebp + 0x8u);  // 002703FF mov edx, [ebp+0x08]
    Push(c, c.eax);  // 00270402 push eax
    c.eax = R32(0x8DA6E0u);  // 00270403 mov eax, [0x008DA6E0]
    c.ecx = c.esp + 0x44u;  // 00270408 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0027040C push ecx
    Push(c, c.edx);  // 0027040D push edx
    CallAt(c, 0x00289270, 0x00270413);  // 0027040E call 0x00289270
    c.esp = c.esp + 0xCu;  // 00270413 add esp, 0x0C
    goto loc_0027041B;  // 00270416 jmp 0x0027041B
loc_00270418:
    c.ebx = R32(c.ebp + 0x20u);  // 00270418 mov ebx, [ebp+0x20]
loc_0027041B:
    c.eax = R32(c.ebx + 0x3Cu);  // 0027041B mov eax, [ebx+0x3C]
    c.ecx = R32(c.eax);  // 0027041E mov ecx, [eax]
    c.edx = R32(c.esp + 0x78u);  // 00270420 mov edx, [esp+0x78]
    c.eax = R32(c.esp + 0x3Cu);  // 00270424 mov eax, [esp+0x3C]
    Push(c, c.ecx);  // 00270428 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00270429 mov ecx, [esp+0x3C]
    Push(c, c.edx);  // 0027042D push edx
    c.edx = R32(c.ebp + 0x18u);  // 0027042E mov edx, [ebp+0x18]
    Push(c, c.eax);  // 00270431 push eax
    Push(c, c.ecx);  // 00270432 push ecx
    Push(c, c.edx);  // 00270433 push edx
    Push(c, c.ebx);  // 00270434 push ebx
    Push(c, c.edi);  // 00270435 push edi
    Push(c, c.edi);  // 00270436 push edi
    Push(c, c.esi);  // 00270437 push esi
    c.eax = c.esp + 0x64u;  // 00270438 lea eax, [esp+0x64]
    CallAt(c, 0x00250340, 0x00270441);  // 0027043C call 0x00250340
    c.eax = R32(c.esi + 0x244u);  // 00270441 mov eax, [esi+0x244]
    c.esp = c.esp + 0x24u;  // 00270447 add esp, 0x24
    if (c.eax == 0) goto loc_002704AB;  // 0027044C jz 0x002704AB
    if ((uint32_t(R8(c.esp + 0x38u)) & 0x40u) == 0) goto loc_002704AB;  // 00270453 jz 0x002704AB
    c.eax = R32(c.ebp + 0x18u);  // 00270455 mov eax, [ebp+0x18]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00270458 cdq
    c.eax = c.eax - c.edx;  // 00270459 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 0027045B sar eax, 0x01
    if (int32_t(c.eax) <= 0) goto loc_002704AB;  // 0027045F jle 0x002704AB
    c.ecx = R32(c.ebp + 0x24u);  // 00270461 mov ecx, [ebp+0x24]
    c.edx = R32(c.ebp + 0x1Cu);  // 00270464 mov edx, [ebp+0x1C]
    Push(c, 0x0u);  // 00270467 push 0x00
    Push(c, c.ecx);  // 00270469 push ecx
    Push(c, c.ebx);  // 0027046A push ebx
    c.edx = c.edx + 1u;  // 0027046B inc edx
    Push(c, c.edx);  // 0027046C push edx
    Push(c, c.eax);  // 0027046D push eax
    c.eax = R32(c.ebp + 0x14u);  // 0027046E mov eax, [ebp+0x14]
    Push(c, c.eax);  // 00270471 push eax
    c.ecx = c.esp + 0x30u;  // 00270472 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00270476 push ecx
loc_00270477:
    c.esi = R32(c.esi + 0x224u);  // 00270477 mov esi, [esi+0x224]
    Push(c, c.edi);  // 0027047D push edi
    Push(c, c.esi);  // 0027047E push esi
loc_0027047F:
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 0027047F movss xmm0, dword ptr [esp+0x64]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00270485 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 0027048B movss xmm0, dword ptr [esp+0x68]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00270491 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 00270497 movss xmm0, dword ptr [esp+0x6C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0027049D movss [esp+0x44], xmm0
    CallAt(c, 0x0026FCB0, 0x002704A8);  // 002704A3 call 0x0026FCB0
    c.esp = c.esp + 0x24u;  // 002704A8 add esp, 0x24
loc_002704AB:
    c.edi = Pop(c);  // 002704AB pop edi
    c.esi = Pop(c);  // 002704AC pop esi
    c.ebx = Pop(c);  // 002704AD pop ebx
    c.esp = c.ebp;  // 002704AE mov esp, ebp
    c.ebp = Pop(c);  // 002704B0 pop ebp
    return Ret(c);  // 002704B1 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0026FCB0) { decomp::exact::Weapon_BulletTrace_r(ctx); }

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
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x343FDu));
    c.edi = R32(c.edx + 0x3Cu);
    c.eax = c.eax + 0x269EC3u;
    W32(0x8D5A70u, c.eax);
    c.eax = c.eax >> 17u;
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x168u));
    c.eax = uint32_t(int32_t(c.eax) >> 15u);
    W32(c.esp + c.esi * 1 + 0x68u, c.eax);
    CallAt(c, 0x001EFCC0, 0x0025FD9F);
    c.xmm[1].f[0] = float(int32_t(R32(c.edi + 0x750u)));
    c.ecx = R32(c.edi + 0x758u);
    c.edx = R32(c.edi + 0x75Cu);
    c.xmm[0].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EBC8u);
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBA8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    W32(c.esp + c.esi * 1 + 0x2Cu, c.eax);
    c.eax = R32(0x8D5A70u);
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x343FDu));
    c.eax = c.eax + 0x269EC3u;
    c.edx = c.edx - c.ecx;
    c.edi = c.eax;
    c.edi = c.edi >> 17u;
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(c.edi));
    c.edx = uint32_t(int32_t(c.edx) >> 15u);
    c.edx = c.edx + c.ecx;
    W32(c.esp + c.esi * 1 + 0xA4u, c.edx);
    c.esi = c.esi + 0x4u;
    ua = c.esi; ub = 0x3Cu;
    W32(0x8D5A70u, c.eax);
    if (int32_t(ua) < int32_t(ub)) goto loc_0025FD70;
    c.xmm[0] = X86Xmm{};
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    c.edi = R32(c.esp + 0x10u);
    c.esi = 0u;
    c.esp = c.esp;
loc_0025FE30:
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + c.esi * 1 + 0x68u)));
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));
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
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x20u));
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x24u));
    c.xmm[4] = c.xmm[0];
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + c.esi * 1 + 0x34u)));
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ebp));
    c.xmm[2] = c.xmm[0];
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));
    c.xmm[1].f[0] = float(int32_t(c.eax));
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.ebp + 0x4u));
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebp + 0x8u));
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
    { uint32_t ea = (uint32_t)(0x83EB4Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002FB795 fmul [0x0083EB4C]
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
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax));  // 0025FF26 mulss xmm0, [eax]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0025FF2A mulss xmm2, xmm1
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0025FF2E movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0025FF34 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0025FF39 mulss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax));  // 0025FF3D movss xmm1, dword ptr [eax]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0025FF41 movss [esp+0x08], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(c.ecx + 0x734u)));  // 0025FF47 cvtsi2ss xmm0, [ecx+0x734]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0025FF4F addss xmm0, xmm2
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0025FF53 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x8FEFE4u));  // 0025FF59 movss xmm0, dword ptr [0x008FEFE4]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0025FF61 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x24u));  // 0025FF65 addss xmm1, [eax+0x24]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0025FF6A movss [esp+0x10], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 0025FF70 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0025FF75 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x28u));  // 0025FF79 addss xmm1, [eax+0x28]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0025FF7E movss [esp+0x14], xmm1
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 0025FF84 movss xmm1, dword ptr [eax+0x08]
    Push(c, c.esi);  // 0025FF89 push esi
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0025FF8A mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x2Cu));  // 0025FF8E addss xmm1, [eax+0x2C]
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
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0025FFBB mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0025FFBF movss xmm0, dword ptr [esp+0x14]
    c.xmm[2] = c.xmm[0];  // 0025FFC5 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0025FFC8 mulss xmm2, xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0025FFCC movss xmm0, dword ptr [esp+0x10]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0025FFD2 addss xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 0025FFD6 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0025FFD9 mulss xmm2, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0025FFDD addss xmm1, xmm2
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
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x8u));  // 00260026 mulss xmm1, [esp+0x08]
        c.xmm[2] = c.xmm[0];  // 0026002C movaps xmm2, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 0026002F mulss xmm0, [esp+0x10]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0xCu));  // 00260035 mulss xmm2, [esp+0x0C]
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
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 00260062 mulss xmm4, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00260066 mulss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0026006A addss xmm0, xmm4
    LoadSS(c, 4, R32(c.eax + 0x10u));  // 0026006E movss xmm4, dword ptr [eax+0x10]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00260073 mulss xmm4, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00260077 addss xmm0, xmm4
    c.xmm[4] = c.xmm[0];  // 0026007B movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 0026007E mulss xmm4, xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(c.esi + 0x2Cu));  // 00260082 addss xmm4, [esi+0x2C]
    c.xmm[1] = c.xmm[0];  // 00260087 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0026008A mulss xmm1, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esi + 0x30u));  // 0026008E addss xmm1, [esi+0x30]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00260093 mulss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x34u));  // 00260097 addss xmm0, [esi+0x34]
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
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x343FDu));  // 00265B2A imul eax, eax, 0x343FD
    c.eax = c.eax + 0x269EC3u;  // 00265B30 add eax, 0x269EC3
    W32(0x8D5A70u, c.eax);  // 00265B35 mov [0x008D5A70], eax
    c.eax = c.eax >> 17u;  // 00265B3A shr eax, 0x11
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x168u));  // 00265B3D imul eax, eax, 0x168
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
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBA8u));  // 00265B71 mulss xmm0, [0x0083EBA8]
    c.eax = R32(c.ebx + 0x3Cu);  // 00265B79 mov eax, [ebx+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 00265B7C subss xmm0, [0x0083EB20]
    c.xmm[1].f[0] = float(int32_t(R32(c.eax + 0x750u)));  // 00265B84 cvtsi2ss xmm1, [eax+0x750]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ECA0u));  // 00265B8C mulss xmm1, [0x0083ECA0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00265B94 mulss xmm0, xmm1
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00265B98 cvttss2si eax, xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00265B9C cvtsi2ss xmm0, eax
    c.xmm[1] = c.xmm[0];  // 00265BA0 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x20u));  // 00265BA3 mulss xmm1, [esp+0x20]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x40u));  // 00265BA9 addss xmm1, [esp+0x40]
    c.ecx = c.esp + 0x14u;  // 00265BAF lea ecx, [esp+0x14]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00265BB3 movss [esp+0x14], xmm1
    Push(c, c.ecx);  // 00265BB9 push ecx
    c.xmm[1] = c.xmm[0];  // 00265BBA movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x28u));  // 00265BBD mulss xmm1, [esp+0x28]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 00265BC3 mulss xmm0, [esp+0x2C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x48u));  // 00265BC9 addss xmm1, [esp+0x48]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x4Cu));  // 00265BCF addss xmm0, [esp+0x4C]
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

// ---- a3 round 5 ----
// Agent 3, round 5: game functions of 0x1E0000 and above: mover teams, grenade paths, turret targets, item bounces and vehicle turret fire.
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

// Vehicle_ThinkInit (0026E1B0): a vehicle's first think: wheel bones, physics and placement
void Vehicle_ThinkInit(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0026E1B0 push ebp
    c.ebp = c.esp;  // 0026E1B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0026E1B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x74u;  // 0026E1B6 sub esp, 0x74
    Push(c, c.ebx);  // 0026E1B9 push ebx
    Push(c, c.esi);  // 0026E1BA push esi
    c.esi = R32(c.ebp + 0x8u);  // 0026E1BB mov esi, [ebp+0x08]
    c.ecx = R32(c.esi + 0x248u);  // 0026E1BE mov ecx, [esi+0x248]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x178u)))));  // 0026E1C4 movsx eax, word ptr [ecx+0x178]
    c.edx = R32(c.eax * 4 + 0x950A28u);  // 0026E1CB mov edx, [eax*4+0x950A28]
    ua = uint32_t(R8(c.esi + 0x297u)); ub = 0x2u;
    Push(c, c.edi);  // 0026E1D9 push edi
    W32(c.esp + 0x20u, c.ecx);  // 0026E1DA mov [esp+0x20], ecx
    c.edi = c.ecx + 0xC0u;  // 0026E1DE lea edi, [ecx+0xC0]
    W32(c.esp + 0x24u, c.edx);  // 0026E1E4 mov [esp+0x24], edx
    if (ua != ub) goto loc_0026E205;  // 0026E1E8 jnz 0x0026E205
    c.eax = R32(0x95F684u);  // 0026E1EA mov eax, [0x0095F684]
    if (c.eax != 0) goto loc_0026E205;  // 0026E1F1 jnz 0x0026E205
    c.eax = R32(0x98540Cu);  // 0026E1F3 mov eax, [0x0098540C]
    W32(c.esi + 0x328u, c.eax);  // 0026E1F8 mov [esi+0x328], eax
    c.edi = Pop(c);  // 0026E1FE pop edi
    c.esi = Pop(c);  // 0026E1FF pop esi
    c.ebx = Pop(c);  // 0026E200 pop ebx
    c.esp = c.ebp;  // 0026E201 mov esp, ebp
    c.ebp = Pop(c);  // 0026E203 pop ebp
    return Ret(c);  // 0026E204 ret
loc_0026E205:
    c.ecx = c.ecx + 0x21Cu;  // 0026E205 add ecx, 0x21C
    W32(c.esp + 0x1Cu, c.ecx);  // 0026E20B mov [esp+0x1C], ecx
    c.eax = 0x9886F8u;  // 0026E20F mov eax, 0x9886F8
    c.ecx = c.edi + 0x78u;  // 0026E214 lea ecx, [edi+0x78]
    W32(c.esp + 0x18u, c.eax);  // 0026E217 mov [esp+0x18], eax
    W32(c.esp + 0x10u, c.ecx);  // 0026E21B mov [esp+0x10], ecx
loc_0026E220:
    c.ebx = R32(c.eax);  // 0026E220 mov ebx, [eax]
    c.eax = R32(c.esi + 0x22Cu);  // 0026E222 mov eax, [esi+0x22C]
    if (c.eax == 0) goto loc_0026E27D;  // 0026E22A jz 0x0026E27D
    if (c.ebx != 0) {  // 0026E22E jz 0x0026E23C
        Push(c, c.ebx);  // 0026E230 push ebx
        CallAt(c, 0x0023A440, 0x0026E236);  // 0026E231 call 0x0023A440
        W32(c.esp + 0x14u, c.eax);  // 0026E236 mov [esp+0x14], eax
        goto loc_0026E244;  // 0026E23A jmp 0x0026E244
    }
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0026E23C mov dword ptr [esp+0x14], 0xFFFFFFFF
loc_0026E244:
    if ((uint32_t(R8(0x98B840u)) & 0x1u) == 0) {  // 0026E24B jnz 0x0026E269
        c.eax = R32(0x98B840u);  // 0026E24D mov eax, [0x0098B840]
        c.eax = c.eax | 0x1u;  // 0026E252 or eax, 0x01
        c.edx = 0x832B04u;  // 0026E255 mov edx, 0x832B04
        W32(0x98B840u, c.eax);  // 0026E25A mov [0x0098B840], eax
        CallAt(c, 0x00292FE0, 0x0026E264);  // 0026E25F call 0x00292FE0
        W32(0x98B83Cu, c.eax);  // 0026E264 mov [0x0098B83C], eax
    }
    c.eax = R32(c.esp + 0x14u);  // 0026E269 mov eax, [esp+0x14]
    if (int32_t(c.eax) >= 0) goto loc_0026E284;  // 0026E26F jnl 0x0026E284
    if (c.ebx != R32(0x98B83Cu)) goto loc_0026E280;  // 0026E277 jnz 0x0026E280
    c.eax = 0u;  // 0026E279 xor eax, eax
    goto loc_0026E280;  // 0026E27B jmp 0x0026E280
loc_0026E27D:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0026E27D or eax, 0xFFFFFFFF
loc_0026E280:
    if (int32_t(c.eax) < 0) goto loc_0026E2A4;  // 0026E282 jl 0x0026E2A4
loc_0026E284:
    c.edx = c.esp + 0x40u;  // 0026E284 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0026E288 push edx
    Push(c, c.eax);  // 0026E289 push eax
    Push(c, c.esi);  // 0026E28A push esi
    CallAt(c, 0x002E3780, 0x0026E290);  // 0026E28B call 0x002E3780
    c.eax = R32(c.esp + 0x1Cu);  // 0026E290 mov eax, [esp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x84u));  // 0026E294 movss xmm0, dword ptr [esp+0x84]
    c.esp = c.esp + 0xCu;  // 0026E29D add esp, 0x0C
    W32(c.eax, c.xmm[0].u[0]);  // 0026E2A0 movss [eax], xmm0
loc_0026E2A4:
    c.ecx = R32(c.esp + 0x1Cu);  // 0026E2A4 mov ecx, [esp+0x1C]
    c.eax = R32(c.esp + 0x18u);  // 0026E2A8 mov eax, [esp+0x18]
    c.ebx = R32(c.esp + 0x10u);  // 0026E2AC mov ebx, [esp+0x10]
    c.eax = c.eax + 0x4u;  // 0026E2B0 add eax, 0x04
    W32(c.ecx, 0xFFFFFFFFu);  // 0026E2B3 mov dword ptr [ecx], 0xFFFFFFFF
    c.ebx = c.ebx + 0x4u;  // 0026E2B9 add ebx, 0x04
    c.ecx = c.ecx + 0x4u;  // 0026E2BC add ecx, 0x04
    ua = c.eax; ub = 0x988710u;
    W32(c.esp + 0x18u, c.eax);  // 0026E2C4 mov [esp+0x18], eax
    W32(c.esp + 0x10u, c.ebx);  // 0026E2C8 mov [esp+0x10], ebx
    W32(c.esp + 0x1Cu, c.ecx);  // 0026E2CC mov [esp+0x1C], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_0026E220;  // 0026E2D0 jl 0x0026E220
    c.ecx = R32(c.esp + 0x20u);  // 0026E2D6 mov ecx, [esp+0x20]
    c.eax = R32(c.ecx + 0x2CCu);  // 0026E2DA mov eax, [ecx+0x2CC]
    if (int32_t(c.eax) < 0) goto loc_0026E38E;  // 0026E2E2 jl 0x0026E38E
    c.edx = c.esp + 0x40u;  // 0026E2E8 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0026E2EC push edx
    Push(c, c.eax);  // 0026E2ED push eax
    Push(c, c.esi);  // 0026E2EE push esi
    CallAt(c, 0x002E3780, 0x0026E2F4);  // 0026E2EF call 0x002E3780
    LoadSS(c, 0, R32(c.esp + 0x7Cu));  // 0026E2F4 movss xmm0, dword ptr [esp+0x7C]
    c.ebx = R32(c.esp + 0x2Cu);  // 0026E2FA mov ebx, [esp+0x2C]
    c.eax = R32(c.ebx + 0x2C4u);  // 0026E2FE mov eax, [ebx+0x2C4]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0026E304 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.esp + 0x80u));  // 0026E30A movss xmm0, dword ptr [esp+0x80]
    c.esp = c.esp + 0xCu;  // 0026E313 add esp, 0x0C
    ua = c.eax;
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0026E318 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 0026E31E movss xmm0, dword ptr [esp+0x78]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0026E324 movss [esp+0x3C], xmm0
    if (int32_t(ua) < 0) goto loc_0026E38E;  // 0026E32A jl 0x0026E38E
    c.ecx = c.esp + 0x40u;  // 0026E32C lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0026E330 push ecx
    Push(c, c.eax);  // 0026E331 push eax
    Push(c, c.esi);  // 0026E332 push esi
    CallAt(c, 0x002E3780, 0x0026E338);  // 0026E333 call 0x002E3780
    x87_push(c, double(F(c.esp + 0x40u)));  // 0026E338 fld [esp+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x7Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0026E33C fsub [esp+0x7C]
    c.esp = c.esp + 0xCu;  // 0026E340 add esp, 0x0C
    FstpF(c, c.esp + 0x28u);  // 0026E343 fstp [esp+0x28]
    x87_push(c, double(F(c.esp + 0x38u)));  // 0026E347 fld [esp+0x38]
    { uint32_t ea = (uint32_t)(c.esp + 0x74u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0026E34B fsub [esp+0x74]
    FstpF(c, c.esp + 0x2Cu);  // 0026E34F fstp [esp+0x2C]
    x87_push(c, double(F(c.esp + 0x3Cu)));  // 0026E353 fld [esp+0x3C]
    { uint32_t ea = (uint32_t)(c.esp + 0x78u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0026E357 fsub [esp+0x78]
    FstpF(c, c.esp + 0x30u);  // 0026E35B fstp [esp+0x30]
    x87_push(c, double(F(c.esp + 0x30u)));  // 0026E35F fld [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0026E363 fmul [esp+0x30]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 0026E367 fld [esp+0x2C]
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0026E36B fmul [esp+0x2C]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0026E36F faddp st1, st0
    x87_push(c, double(F(c.esp + 0x28u)));  // 0026E371 fld [esp+0x28]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0026E375 fmul [esp+0x28]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0026E379 faddp st1, st0
    CallAt(c, 0x0033ACF4, 0x0026E380);  // 0026E37B call 0x0033ACF4
    FstpF(c, c.esp + 0x20u);  // 0026E380 fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 0026E384 fld [esp+0x20]
    FstpF(c, c.ebx + 0x1A8u);  // 0026E388 fstp [ebx+0x1A8]
loc_0026E38E:
    c.edx = R32(c.esp + 0x24u);  // 0026E38E mov edx, [esp+0x24]
    SetLow16(c.eax, uint32_t(R16(c.edx + 0x20u)));  // 0026E392 mov ax, word ptr [edx+0x20]
    if ((c.eax & 0xFFFF) != 0x1u) {  // 0026E39A jz 0x0026E3A2
        if ((c.eax & 0xFFFF) != 0x2u) goto loc_0026E3EA;  // 0026E3A0 jnz 0x0026E3EA
    }
    c.eax = R32(0x95BF0Cu);  // 0026E3A2 mov eax, [0x0095BF0C]
    if (c.eax == 0) {  // 0026E3A9 jnz 0x0026E3D8
        c.eax = R32(c.esi + 0x458u);  // 0026E3AB mov eax, [esi+0x458]
        if (int32_t(c.eax) < 0) goto loc_0026E3EA;  // 0026E3B3 jl 0x0026E3EA
        c.ecx = R32(0x95F6B8u);  // 0026E3B5 mov ecx, [0x0095F6B8]
        if (c.eax >= R32(c.ecx + 0x18u)) {  // 0026E3BE jb 0x0026E3C2
            c.eax = 0u;  // 0026E3C0 xor eax, eax
        }
        c.ecx = R32(c.ecx + 0x1Cu);  // 0026E3C2 mov ecx, [ecx+0x1C]
        c.eax = c.eax + c.eax * 4;  // 0026E3C5 lea eax, [eax+eax*4]
        c.eax = c.eax << 4u;  // 0026E3C8 shl eax, 0x04
        c.edx = R32(c.eax + c.ecx * 1 + 0x3Cu);  // 0026E3CB mov edx, [eax+ecx*1+0x3C]
        SetLow8(c.eax, (c.edx != 0) ? 1u : 0u);  // 0026E3D1 setnz al
        if ((c.eax & 0xFF) == 0) goto loc_0026E3EA;  // 0026E3D6 jz 0x0026E3EA
    }
    c.edx = R32(0x8DDA9Cu);  // 0026E3D8 mov edx, [0x008DDA9C]
    Push(c, c.edx);  // 0026E3DE push edx
    Push(c, 0x0u);  // 0026E3DF push 0x00
    Push(c, c.esi);  // 0026E3E1 push esi
    CallAt(c, 0x0026A3C0, 0x0026E3E7);  // 0026E3E2 call 0x0026A3C0
    c.esp = c.esp + 0xCu;  // 0026E3E7 add esp, 0x0C
loc_0026E3EA:
    c.ebx = c.edi + 0x20u;  // 0026E3EA lea ebx, [edi+0x20]
    Push(c, c.ebx);  // 0026E3ED push ebx
    Push(c, c.edi);  // 0026E3EE push edi
    c.eax = c.esi;  // 0026E3EF mov eax, esi
    CallAt(c, 0x00255220, 0x0026E3F6);  // 0026E3F1 call 0x00255220
    c.eax = R32(c.edi);  // 0026E3F6 mov eax, [edi]
    W32(c.edi + 0x10u, c.eax);  // 0026E3F8 mov [edi+0x10], eax
    c.ecx = R32(c.edi + 0x4u);  // 0026E3FB mov ecx, [edi+0x04]
    W32(c.edi + 0x14u, c.ecx);  // 0026E3FE mov [edi+0x14], ecx
    c.edx = R32(c.edi + 0x8u);  // 0026E401 mov edx, [edi+0x08]
    W32(c.edi + 0x18u, c.edx);  // 0026E404 mov [edi+0x18], edx
    c.eax = R32(c.ebx);  // 0026E407 mov eax, [ebx]
    W32(c.edi + 0x30u, c.eax);  // 0026E409 mov [edi+0x30], eax
    c.ecx = R32(c.edi + 0x24u);  // 0026E40C mov ecx, [edi+0x24]
    W32(c.edi + 0x34u, c.ecx);  // 0026E40F mov [edi+0x34], ecx
    c.edx = R32(c.edi + 0x28u);  // 0026E412 mov edx, [edi+0x28]
    Push(c, 0x0u);  // 0026E415 push 0x00
    c.ecx = c.esi + 0x140u;  // 0026E417 lea ecx, [esi+0x140]
    Push(c, c.esi);  // 0026E41D push esi
    W32(c.edi + 0x38u, c.edx);  // 0026E41E mov [edi+0x38], edx
    CallAt(c, 0x0025D230, 0x0026E426);  // 0026E421 call 0x0025D230
    c.esp = c.esp + 0x10u;  // 0026E426 add esp, 0x10
    W32(c.esi + 0x32Cu, 0x18u);  // 0026E429 mov dword ptr [esi+0x32C], 0x18
    c.eax = R32(0x98540Cu);  // 0026E433 mov eax, [0x0098540C]
    c.eax = c.eax + 1u;  // 0026E438 inc eax
    c.edi = Pop(c);  // 0026E439 pop edi
    W32(c.esi + 0x328u, c.eax);  // 0026E43A mov [esi+0x328], eax
    c.esi = Pop(c);  // 0026E440 pop esi
    c.ebx = Pop(c);  // 0026E441 pop ebx
    c.esp = c.ebp;  // 0026E442 mov esp, ebp
    c.ebp = Pop(c);  // 0026E444 pop ebp
    return Ret(c);  // 0026E445 ret
}

// G_MoverTeam (0026E450): moves a mover team and pushes what it hits
void G_MoverTeam(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0026E450 push ebp
    c.ebp = c.esp;  // 0026E451 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0026E453 and esp, 0xFFFFFFF0
    c.eax = 0x2A44u;  // 0026E456 mov eax, 0x2A44
    CallAt(c, 0x001F0FB0, 0x0026E460);  // 0026E45B call 0x001F0FB0
    Push(c, c.ebx);  // 0026E460 push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0026E461 mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0026E464 push esi
    Push(c, c.edi);  // 0026E465 push edi
    c.eax = 0u;  // 0026E466 xor eax, eax
    ua = c.ebx;
    c.ecx = 0x540u;  // 0026E46A mov ecx, 0x540
    c.edi = c.esp + 0x1550u;  // 0026E46F lea edi, [esp+0x1550]
    x86_rep_stos(c, kernel::g_base, 4);  // 0026E476 rep stosd
    c.ecx = 0x540u;  // 0026E478 mov ecx, 0x540
    c.edi = c.esp + 0x50u;  // 0026E47D lea edi, [esp+0x50]
    x86_rep_stos(c, kernel::g_base, 4);  // 0026E481 rep stosd
    W32(c.esp + 0x10u, c.eax);  // 0026E483 mov [esp+0x10], eax
    W32(0x95BEF8u, 0x955298u);  // 0026E487 mov dword ptr [0x0095BEF8], 0x955298
    c.esi = c.ebx;  // 0026E491 mov esi, ebx
    if (ua == 0) goto loc_0026E576;  // 0026E493 jz 0x0026E576
    c.esp = c.esp;  // 0026E499 lea esp, [esp]
loc_0026E4A0:
    c.eax = R32(0x98540Cu);  // 0026E4A0 mov eax, [0x0098540C]
    c.edi = c.esi + 0x14u;  // 0026E4A5 lea edi, [esi+0x14]
    c.ecx = c.esp + 0x40u;  // 0026E4A8 lea ecx, [esp+0x40]
    CallAt(c, 0x002D62C0, 0x0026E4B1);  // 0026E4AC call 0x002D62C0
    c.eax = R32(0x98540Cu);  // 0026E4B1 mov eax, [0x0098540C]
    c.edi = c.esi + 0x38u;  // 0026E4B6 lea edi, [esi+0x38]
    c.ecx = c.esp + 0x30u;  // 0026E4B9 lea ecx, [esp+0x30]
    CallAt(c, 0x002D62C0, 0x0026E4C2);  // 0026E4BD call 0x002D62C0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 0026E4C2 movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x140u);  // 0026E4C8 subss xmm0, [esi+0x140]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0026E4D0 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0026E4D6 movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x144u);  // 0026E4DC subss xmm0, [esi+0x144]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0026E4E4 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0026E4EA movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x148u);  // 0026E4F0 subss xmm0, [esi+0x148]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0026E4F8 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0026E4FE movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x150u);  // 0026E504 subss xmm0, [esi+0x150]
    c.eax = c.esp + 0x50u;  // 0026E50C lea eax, [esp+0x50]
    Push(c, c.eax);  // 0026E510 push eax
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0026E511 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0026E517 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x154u);  // 0026E51D subss xmm0, [esi+0x154]
    c.ecx = c.esp + 0x1554u;  // 0026E525 lea ecx, [esp+0x1554]
    Push(c, c.ecx);  // 0026E52C push ecx
    c.edx = c.esp + 0x18u;  // 0026E52D lea edx, [esp+0x18]
    Push(c, c.edx);  // 0026E531 push edx
    c.eax = c.esp + 0x30u;  // 0026E532 lea eax, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0026E536 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0026E53C movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x158u);  // 0026E542 subss xmm0, [esi+0x158]
    Push(c, c.eax);  // 0026E54A push eax
    c.ecx = c.esp + 0x28u;  // 0026E54B lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0026E54F push ecx
    c.eax = c.esi;  // 0026E550 mov eax, esi
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0026E552 movss [esp+0x40], xmm0
    CallAt(c, 0x0026B960, 0x0026E55D);  // 0026E558 call 0x0026B960
    c.esp = c.esp + 0x14u;  // 0026E55D add esp, 0x14
    if (c.eax == 0) goto loc_0026E660;  // 0026E562 jz 0x0026E660
    c.esi = R32(c.esi + 0x37Cu);  // 0026E568 mov esi, [esi+0x37C]
    if (c.esi != 0) goto loc_0026E4A0;  // 0026E570 jnz 0x0026E4A0
loc_0026E576:
    c.eax = R32(0x95BEF8u);  // 0026E576 mov eax, [0x0095BEF8]
    c.eax = c.eax + 0xFFFFFFECu;  // 0026E57B add eax, 0xFFFFFFEC
    ua = c.eax; ub = 0x955298u;
    W32(c.esp + 0x10u, c.eax);  // 0026E583 mov [esp+0x10], eax
    if (ua < ub) goto loc_0026E5EE;  // 0026E587 jb 0x0026E5EE
    c.esp = c.esp;  // 0026E589 lea esp, [esp]
loc_0026E590:
    c.ecx = R32(c.eax);  // 0026E590 mov ecx, [eax]
    c.edi = R32(c.ecx + 0x240u);  // 0026E592 mov edi, [ecx+0x240]
    ua = c.edi;
    W32(c.esp + 0x14u, c.ecx);  // 0026E59A mov [esp+0x14], ecx
    if (ua != 0) {  // 0026E59E jz 0x0026E5E0
        c.ebx = R32(c.edi);  // 0026E5A0 mov ebx, [edi]
        c.esi = c.edi + 0x3C0u;  // 0026E5A2 lea esi, [edi+0x3C0]
        c.ebx = c.ebx + 0x140u;  // 0026E5A8 add ebx, 0x140
        CallAt(c, 0x001FEE70, 0x0026E5B3);  // 0026E5AE call 0x001FEE70
        c.ecx = R32(c.esp + 0x14u);  // 0026E5B3 mov ecx, [esp+0x14]
        c.ebx = R32(c.ebp + 0x8u);  // 0026E5B7 mov ebx, [ebp+0x08]
        c.eax = 0u;  // 0026E5BA xor eax, eax
        W16(c.esi + 0x380u, uint16_t((c.eax & 0xFFFF)));  // 0026E5BC mov word ptr [esi+0x380], ax
        W16(c.esi + 0x382u, uint16_t((c.eax & 0xFFFF)));  // 0026E5C3 mov word ptr [esi+0x382], ax
        W32(c.edi + 0x7C4u, c.eax);  // 0026E5CA mov [edi+0x7C4], eax
        c.edx = R32(c.ecx + 0x240u);  // 0026E5D0 mov edx, [ecx+0x240]
        c.ecx = R32(c.edx + 0x4u);  // 0026E5D6 mov ecx, [edx+0x04]
        W8(c.ecx + 0x5Au, uint8_t((c.eax & 0xFF)));  // 0026E5D9 mov byte ptr [ecx+0x5A], al
        c.eax = R32(c.esp + 0x10u);  // 0026E5DC mov eax, [esp+0x10]
    }
    c.eax = c.eax - 0x14u;  // 0026E5E0 sub eax, 0x14
    ua = c.eax; ub = 0x955298u;
    W32(c.esp + 0x10u, c.eax);  // 0026E5E8 mov [esp+0x10], eax
    if (ua >= ub) goto loc_0026E590;  // 0026E5EC jnb 0x0026E590
loc_0026E5EE:
    ua = c.ebx;
    c.esi = c.ebx;  // 0026E5F0 mov esi, ebx
    if (ua == 0) goto loc_0026E659;  // 0026E5F2 jz 0x0026E659
loc_0026E5F4:
    c.eax = R32(c.esi + 0x14u);  // 0026E5F4 mov eax, [esi+0x14]
    if (c.eax == 0) goto loc_0026E621;  // 0026E5F9 jz 0x0026E621
    c.edx = R32(c.esi + 0x1Cu);  // 0026E5FB mov edx, [esi+0x1C]
    c.ecx = R32(c.esi + 0x18u);  // 0026E5FE mov ecx, [esi+0x18]
    c.eax = R32(0x98540Cu);  // 0026E601 mov eax, [0x0098540C]
    c.edx = c.edx + c.ecx;  // 0026E606 add edx, ecx
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_0026E621;  // 0026E60A jl 0x0026E621
    c.eax = R32(c.esi + 0x330u);  // 0026E60C mov eax, [esi+0x330]
    if (c.eax == 0) goto loc_0026E621;  // 0026E614 jz 0x0026E621
    Push(c, c.esi);  // 0026E616 push esi
    CallAt(c, R32(c.eax * 4 + 0x8DA7FCu), 0x0026E61E);  // 0026E617 call [eax*4+0x8DA7FC]
    c.esp = c.esp + 0x4u;  // 0026E61E add esp, 0x04
loc_0026E621:
    c.eax = R32(c.esi + 0x38u);  // 0026E621 mov eax, [esi+0x38]
    if (c.eax == 0) goto loc_0026E64F;  // 0026E626 jz 0x0026E64F
    c.eax = R32(c.esi + 0x40u);  // 0026E628 mov eax, [esi+0x40]
    c.edx = R32(c.esi + 0x3Cu);  // 0026E62B mov edx, [esi+0x3C]
    c.ecx = R32(0x98540Cu);  // 0026E62E mov ecx, [0x0098540C]
    c.eax = c.eax + c.edx;  // 0026E634 add eax, edx
    if (int32_t(c.ecx) < int32_t(c.eax)) goto loc_0026E64F;  // 0026E638 jl 0x0026E64F
    c.eax = R32(c.esi + 0x330u);  // 0026E63A mov eax, [esi+0x330]
    if (c.eax == 0) goto loc_0026E64F;  // 0026E642 jz 0x0026E64F
    Push(c, c.esi);  // 0026E644 push esi
    CallAt(c, R32(c.eax * 4 + 0x8DA7FCu), 0x0026E64C);  // 0026E645 call [eax*4+0x8DA7FC]
    c.esp = c.esp + 0x4u;  // 0026E64C add esp, 0x04
loc_0026E64F:
    c.esi = R32(c.esi + 0x37Cu);  // 0026E64F mov esi, [esi+0x37C]
    if (c.esi != 0) goto loc_0026E5F4;  // 0026E657 jnz 0x0026E5F4
loc_0026E659:
    c.edi = Pop(c);  // 0026E659 pop edi
    c.esi = Pop(c);  // 0026E65A pop esi
    c.ebx = Pop(c);  // 0026E65B pop ebx
    c.esp = c.ebp;  // 0026E65C mov esp, ebp
    c.ebp = Pop(c);  // 0026E65E pop ebp
    return Ret(c);  // 0026E65F ret
loc_0026E660:
    c.esi = R32(0x95BEF8u);  // 0026E660 mov esi, [0x0095BEF8]
    c.esi = c.esi + 0xFFFFFFECu;  // 0026E666 add esi, 0xFFFFFFEC
    if (c.esi < 0x955298u) goto loc_0026E77C;  // 0026E66F jb 0x0026E77C
loc_0026E675:
    c.edi = R32(c.esi);  // 0026E675 mov edi, [esi]
    c.edx = R32(c.esi + 0x4u);  // 0026E677 mov edx, [esi+0x04]
    W32(c.edi + 0x140u, c.edx);  // 0026E67A mov [edi+0x140], edx
    c.eax = R32(c.esi + 0x8u);  // 0026E680 mov eax, [esi+0x08]
    W32(c.edi + 0x144u, c.eax);  // 0026E683 mov [edi+0x144], eax
    c.ecx = R32(c.esi + 0xCu);  // 0026E689 mov ecx, [esi+0x0C]
    W32(c.edi + 0x148u, c.ecx);  // 0026E68C mov [edi+0x148], ecx
    c.edx = R32(c.esi + 0x4u);  // 0026E692 mov edx, [esi+0x04]
    W32(c.edi + 0x20u, c.edx);  // 0026E695 mov [edi+0x20], edx
    c.eax = R32(c.esi + 0x8u);  // 0026E698 mov eax, [esi+0x08]
    W32(c.edi + 0x24u, c.eax);  // 0026E69B mov [edi+0x24], eax
    c.eax = R32(c.edi + 0x23Cu);  // 0026E69E mov eax, [edi+0x23C]
    ua = c.eax;
    c.ecx = R32(c.esi + 0xCu);  // 0026E6A6 mov ecx, [esi+0x0C]
    W32(c.edi + 0x28u, c.ecx);  // 0026E6A9 mov [edi+0x28], ecx
    if (ua != 0) {  // 0026E6AC jz 0x0026E6F2
        LoadSS(c, 0, R32(c.esi + 0x10u));  // 0026E6AE movss xmm0, dword ptr [esi+0x10]
        c.ecx = R32(c.eax + 0x58u);  // 0026E6B3 mov ecx, [eax+0x58]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD8u));  // 0026E6B6 mulss xmm0, [0x0083EBD8]
        c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0026E6BE cvttss2si edx, xmm0
        c.edx = c.edx & 0xFFFFu;  // 0026E6C2 and edx, 0xFFFF
        c.ecx = c.ecx - c.edx;  // 0026E6C8 sub ecx, edx
        W32(c.eax + 0x58u, c.ecx);  // 0026E6CA mov [eax+0x58], ecx
        c.eax = R32(c.edi + 0x23Cu);  // 0026E6CD mov eax, [edi+0x23C]
        c.ecx = R32(c.esi + 0x4u);  // 0026E6D3 mov ecx, [esi+0x04]
        W32(c.eax, c.ecx);  // 0026E6D6 mov [eax], ecx
        c.edx = R32(c.edi + 0x23Cu);  // 0026E6D8 mov edx, [edi+0x23C]
        c.eax = R32(c.esi + 0x8u);  // 0026E6DE mov eax, [esi+0x08]
        W32(c.edx + 0x4u, c.eax);  // 0026E6E1 mov [edx+0x04], eax
        c.ecx = R32(c.edi + 0x23Cu);  // 0026E6E4 mov ecx, [edi+0x23C]
        c.edx = R32(c.esi + 0xCu);  // 0026E6EA mov edx, [esi+0x0C]
        W32(c.ecx + 0x8u, c.edx);  // 0026E6ED mov [ecx+0x08], edx
        goto loc_0026E768;  // 0026E6F0 jmp 0x0026E768
    }
    c.eax = R32(c.edi + 0x240u);  // 0026E6F2 mov eax, [edi+0x240]
    if (c.eax == 0) goto loc_0026E768;  // 0026E6FA jz 0x0026E768
    LoadSS(c, 0, R32(c.eax + 0x138u));  // 0026E6FC movss xmm0, dword ptr [eax+0x138]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x10u);  // 0026E704 subss xmm0, [esi+0x10]
    LoadSS(c, 1, R32(0x83EBD8u));  // 0026E709 movss xmm1, dword ptr [0x0083EBD8]
    LoadSS(c, 2, R32(0x83EBD4u));  // 0026E711 movss xmm2, dword ptr [0x0083EBD4]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0026E719 mulss xmm0, xmm1
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0026E71D cvttss2si ecx, xmm0
    c.ecx = c.ecx & 0xFFFFu;  // 0026E721 and ecx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0026E727 cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0026E72B mulss xmm0, xmm2
    W32(c.eax + 0x138u, c.xmm[0].u[0]);  // 0026E72F movss [eax+0x138], xmm0
    c.eax = R32(c.edi + 0x240u);  // 0026E737 mov eax, [edi+0x240]
    LoadSS(c, 0, R32(c.eax + 0x14Cu));  // 0026E73D movss xmm0, dword ptr [eax+0x14C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x10u);  // 0026E745 subss xmm0, [esi+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0026E74A mulss xmm0, xmm1
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0026E74E cvttss2si edx, xmm0
    c.edx = c.edx & 0xFFFFu;  // 0026E752 and edx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 0026E758 cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0026E75C mulss xmm0, xmm2
    W32(c.eax + 0x14Cu, c.xmm[0].u[0]);  // 0026E760 movss [eax+0x14C], xmm0
loc_0026E768:
    CallAt(c, 0x002D7FE0, 0x0026E76D);  // 0026E768 call 0x002D7FE0
    c.esi = c.esi - 0x14u;  // 0026E76D sub esi, 0x14
    if (c.esi >= 0x955298u) goto loc_0026E675;  // 0026E776 jnb 0x0026E675
loc_0026E77C:
    c.esi = c.ebx;  // 0026E77C mov esi, ebx
    c.edi = c.edi;  // 0026E77E mov edi, edi
loc_0026E780:
    c.edx = R32(0x985410u);  // 0026E780 mov edx, [0x00985410]
    c.eax = R32(0x98540Cu);  // 0026E786 mov eax, [0x0098540C]
    c.ecx = R32(c.esi + 0x18u);  // 0026E78B mov ecx, [esi+0x18]
    c.eax = c.eax - c.edx;  // 0026E78E sub eax, edx
    c.edx = R32(c.esi + 0x3Cu);  // 0026E790 mov edx, [esi+0x3C]
    c.ecx = c.ecx + c.eax;  // 0026E793 add ecx, eax
    W32(c.esi + 0x18u, c.ecx);  // 0026E795 mov [esi+0x18], ecx
    c.edi = R32(0x985410u);  // 0026E798 mov edi, [0x00985410]
    c.ecx = R32(0x98540Cu);  // 0026E79E mov ecx, [0x0098540C]
    c.ecx = c.ecx - c.edi;  // 0026E7A4 sub ecx, edi
    c.edx = c.edx + c.ecx;  // 0026E7A6 add edx, ecx
    W32(c.esi + 0x3Cu, c.edx);  // 0026E7A8 mov [esi+0x3C], edx
    c.eax = R32(0x98540Cu);  // 0026E7AB mov eax, [0x0098540C]
    c.ecx = c.esi + 0x140u;  // 0026E7B0 lea ecx, [esi+0x140]
    c.edi = c.esi + 0x14u;  // 0026E7B6 lea edi, [esi+0x14]
    CallAt(c, 0x002D62C0, 0x0026E7BE);  // 0026E7B9 call 0x002D62C0
    c.eax = R32(0x98540Cu);  // 0026E7BE mov eax, [0x0098540C]
    c.ecx = c.esi + 0x150u;  // 0026E7C3 lea ecx, [esi+0x150]
    c.edi = c.esi + 0x38u;  // 0026E7C9 lea edi, [esi+0x38]
    CallAt(c, 0x002D62C0, 0x0026E7D1);  // 0026E7CC call 0x002D62C0
    c.edi = c.esi;  // 0026E7D1 mov edi, esi
    CallAt(c, 0x002D7FE0, 0x0026E7D8);  // 0026E7D3 call 0x002D7FE0
    c.esi = R32(c.esi + 0x37Cu);  // 0026E7D8 mov esi, [esi+0x37C]
    if (c.esi != 0) goto loc_0026E780;  // 0026E7E0 jnz 0x0026E780
    c.eax = R32(c.ebx + 0x334u);  // 0026E7E2 mov eax, [ebx+0x334]
    if (c.eax == 0) goto loc_0026E659;  // 0026E7EA jz 0x0026E659
    c.edx = R32(c.esp + 0x10u);  // 0026E7F0 mov edx, [esp+0x10]
    Push(c, c.edx);  // 0026E7F4 push edx
    Push(c, c.ebx);  // 0026E7F5 push ebx
    CallAt(c, R32(c.eax * 4 + 0x8DA808u), 0x0026E7FD);  // 0026E7F6 call [eax*4+0x8DA808]
    c.esp = c.esp + 0x8u;  // 0026E7FD add esp, 0x08
    c.edi = Pop(c);  // 0026E800 pop edi
    c.esi = Pop(c);  // 0026E801 pop esi
    c.ebx = Pop(c);  // 0026E802 pop ebx
    c.esp = c.ebp;  // 0026E803 mov esp, ebp
    c.ebp = Pop(c);  // 0026E805 pop ebp
    return Ret(c);  // 0026E806 ret
}

// G_SimulateGrenadePath (0026E810): simulates a grenade's path with bounces
void G_SimulateGrenadePath(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0026E810 push ebp
    c.ebp = c.esp;  // 0026E811 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0026E813 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x4F4u;  // 0026E816 sub esp, 0x4F4
    Push(c, c.ebx);  // 0026E81C push ebx
    Push(c, c.esi);  // 0026E81D push esi
    c.ebx = c.eax;  // 0026E81E mov ebx, eax
    c.eax = 0u;  // 0026E820 xor eax, eax
    Push(c, c.edi);  // 0026E822 push edi
    W32(c.esp + 0x60u, c.eax);  // 0026E823 mov [esp+0x60], eax
    W32(c.esp + 0x64u, c.eax);  // 0026E827 mov [esp+0x64], eax
    Push(c, 0xFFFFFFFFu);  // 0026E82B push 0xFFFFFFFF
    c.eax = c.esp + 0xA4u;  // 0026E82D lea eax, [esp+0xA4]
    CallAt(c, 0x002D6BA0, 0x0026E839);  // 0026E834 call 0x002D6BA0
    c.eax = R32(0x98540Cu);  // 0026E839 mov eax, [0x0098540C]
    c.esi = c.ebx + 0x14u;  // 0026E83E lea esi, [ebx+0x14]
    c.ecx = 0x9u;  // 0026E841 mov ecx, 0x09
    c.edi = c.esp + 0x7Cu;  // 0026E846 lea edi, [esp+0x7C]
    x86_rep_movs(c, kernel::g_base, 4);  // 0026E84A rep movsd
    c.ecx = c.esp + 0x10u;  // 0026E84C lea ecx, [esp+0x10]
    c.edi = c.esp + 0x7Cu;  // 0026E850 lea edi, [esp+0x7C]
    CallAt(c, 0x002D62C0, 0x0026E859);  // 0026E854 call 0x002D62C0
    c.eax = R32(c.ebx + 0x328u);  // 0026E859 mov eax, [ebx+0x328]
    c.ecx = R32(c.ebp + 0x14u);  // 0026E85F mov ecx, [ebp+0x14]
    c.edx = R32(c.ebp + 0x8u);  // 0026E862 mov edx, [ebp+0x08]
    W32(c.ecx, c.eax);  // 0026E865 mov [ecx], eax
    c.eax = R32(0x98540Cu);  // 0026E867 mov eax, [0x0098540C]
    c.esi = c.eax + 0x64u;  // 0026E86C lea esi, [eax+0x64]
    c.eax = c.eax + c.edx;  // 0026E86F add eax, edx
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0xCu, c.esi);  // 0026E873 mov [esp+0x0C], esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0026EA45;  // 0026E877 jnl 0x0026EA45
    c.ecx = c.ecx;  // 0026E87D lea ecx, [ecx]
loc_0026E880:
    c.ecx = c.esp + 0x20u;  // 0026E880 lea ecx, [esp+0x20]
    c.eax = c.esi;  // 0026E884 mov eax, esi
    c.edi = c.esp + 0x7Cu;  // 0026E886 lea edi, [esp+0x7C]
    CallAt(c, 0x002D62C0, 0x0026E88F);  // 0026E88A call 0x002D62C0
    c.eax = R32(c.ebx + 0x1A0u);  // 0026E88F mov eax, [ebx+0x1A0]
    Push(c, c.eax);  // 0026E895 push eax
    c.ecx = c.esp + 0x14u;  // 0026E896 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0026E89A push ecx
    c.ecx = R32(c.ebx + 0x2A8u);  // 0026E89B mov ecx, [ebx+0x2A8]
    c.edx = c.esp + 0x38u;  // 0026E8A1 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0026E8A5 push edx
    c.eax = 0x8DA6F0u;  // 0026E8A6 mov eax, 0x8DA6F0
    c.edi = c.esp + 0x2Cu;  // 0026E8AB lea edi, [esp+0x2C]
    CallAt(c, 0x00262CE0, 0x0026E8B4);  // 0026E8AF call 0x00262CE0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x79u)));  // 0026E8B4 mov al, byte ptr [esp+0x79]
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 0026E8B8 movss xmm2, dword ptr [esp+0x3C]
    LoadSS(c, 3, R32(c.esp + 0x40u));  // 0026E8BE movss xmm3, dword ptr [esp+0x40]
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0026E8C4 movss xmm0, dword ptr [esp+0x44]
    c.esp = c.esp + 0xCu;  // 0026E8CA add esp, 0x0C
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0026E8CF movss [esp+0x10], xmm2
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 0026E8D5 movss [esp+0x14], xmm3
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0026E8DB movss [esp+0x18], xmm0
    if (ua != 0) goto loc_0026EA2B;  // 0026E8E1 jnz 0x0026EA2B
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 0026E8E7 movss xmm1, dword ptr [esp+0x50]
    LoadSS(c, 4, R32(0x83EB20u));  // 0026E8ED movss xmm4, dword ptr [0x0083EB20]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[4].f[0]));  // 0026E8F8 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0026E8FC jnp 0x0026E91A
        if (!(c.xmm[4].f[0] > c.xmm[1].f[0])) goto loc_0026E9BA;  // 0026E901 jbe 0x0026E9BA
        LoadSS(c, 4, R32(c.esp + 0x48u));  // 0026E907 movss xmm4, dword ptr [esp+0x48]
        if (!(c.xmm[4].f[0] > F(0x83ED28u))) goto loc_0026E9BA;  // 0026E914 jbe 0x0026E9BA
    }
    c.eax = R32(c.ebx + 0x1A0u);  // 0026E91A mov eax, [ebx+0x1A0]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EAF4u);  // 0026E920 subss xmm0, [0x0083EAF4]
    Push(c, c.eax);  // 0026E928 push eax
    c.ecx = c.esp + 0x14u;  // 0026E929 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0026E92D push ecx
    c.ecx = R32(c.ebx + 0x2A8u);  // 0026E92E mov ecx, [ebx+0x2A8]
    c.edx = c.esp + 0x38u;  // 0026E934 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0026E938 push edx
    c.eax = 0x8DA6F0u;  // 0026E939 mov eax, 0x8DA6F0
    c.edi = c.esp + 0x2Cu;  // 0026E93E lea edi, [esp+0x2C]
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0026E942 movss [esp+0x2C], xmm2
    W32(c.esp + 0x30u, c.xmm[3].u[0]);  // 0026E948 movss [esp+0x30], xmm3
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0026E94E movss [esp+0x34], xmm0
    CallAt(c, 0x00262CE0, 0x0026E959);  // 0026E954 call 0x00262CE0
    LoadSS(c, 1, R32(c.esp + 0x5Cu));  // 0026E959 movss xmm1, dword ptr [esp+0x5C]
    c.esp = c.esp + 0xCu;  // 0026E95F add esp, 0x0C
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], F(0x83EB20u)));  // 0026E969 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0026EA0F;  // 0026E96D jnp 0x0026EA0F
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0026E973 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EAF4u));  // 0026E979 addss xmm0, [0x0083EAF4]
    c.xmm[2] = c.xmm[0];  // 0026E981 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x18u);  // 0026E984 subss xmm2, [esp+0x18]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x90u));  // 0026E98A addss xmm2, [esp+0x90]
    W32(c.esp + 0x90u, c.xmm[2].u[0]);  // 0026E993 movss [esp+0x90], xmm2
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 0026E99C movss xmm2, dword ptr [esp+0x30]
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0026E9A2 movss [esp+0x10], xmm2
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 0026E9A8 movss xmm2, dword ptr [esp+0x34]
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 0026E9AE movss [esp+0x14], xmm2
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0026E9B4 movss [esp+0x18], xmm0
loc_0026E9BA:
    if ((uint32_t(R8(c.esp + 0x54u)) & 0x10u) != 0) goto loc_0026EA2B;  // 0026E9BF jnz 0x0026EA2B
    c.eax = R32(c.ebp + 0x10u);  // 0026E9C1 mov eax, [ebp+0x10]
    if (c.eax == 0) goto loc_0026EA40;  // 0026E9C6 jz 0x0026EA40
    if ((R32(c.ebx + 0x10u) & 0x3000000u) == 0) goto loc_0026EA40;  // 0026E9CF jz 0x0026EA40
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB38u));  // 0026E9D1 mulss xmm1, [0x0083EB38]
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 0026E9D9 cvttss2si eax, xmm1
    c.esi = c.esi - c.eax;  // 0026E9DD sub esi, eax
    c.esi = c.esi - 0x64u;  // 0026E9DF sub esi, 0x64
    Push(c, c.esi);  // 0026E9E2 push esi
    Push(c, c.ebx);  // 0026E9E3 push ebx
    c.esi = c.esp + 0x38u;  // 0026E9E4 lea esi, [esp+0x38]
    c.eax = c.esp + 0x84u;  // 0026E9E8 lea eax, [esp+0x84]
    CallAt(c, 0x00254A10, 0x0026E9F4);  // 0026E9EF call 0x00254A10
    c.ecx = R32(c.esp + 0x14u);  // 0026E9F4 mov ecx, [esp+0x14]
    c.eax = R32(c.esp + 0x84u);  // 0026E9F8 mov eax, [esp+0x84]
    c.esp = c.esp + 0x8u;  // 0026E9FF add esp, 0x08
    ua = c.eax;
    W32(c.esp + 0x80u, c.ecx);  // 0026EA04 mov [esp+0x80], ecx
    c.esi = c.ecx;  // 0026EA0B mov esi, ecx
    if (ua == 0) goto loc_0026EA40;  // 0026EA0D jz 0x0026EA40
loc_0026EA0F:
    c.edx = R32(0x98540Cu);  // 0026EA0F mov edx, [0x0098540C]
    c.eax = R32(c.ebp + 0x8u);  // 0026EA15 mov eax, [ebp+0x08]
    c.esi = c.esi + 0x64u;  // 0026EA18 add esi, 0x64
    c.edx = c.edx + c.eax;  // 0026EA1B add edx, eax
    ua = c.esi; ub = c.edx;
    W32(c.esp + 0xCu, c.esi);  // 0026EA1F mov [esp+0x0C], esi
    if (int32_t(ua) < int32_t(ub)) goto loc_0026E880;  // 0026EA23 jl 0x0026E880
    goto loc_0026EA45;  // 0026EA29 jmp 0x0026EA45
loc_0026EA2B:
    c.ecx = c.esp + 0xA0u;  // 0026EA2B lea ecx, [esp+0xA0]
    CallAt(c, 0x002EDA30, 0x0026EA37);  // 0026EA32 call 0x002EDA30
    c.eax = 0u;  // 0026EA37 xor eax, eax
    c.edi = Pop(c);  // 0026EA39 pop edi
    c.esi = Pop(c);  // 0026EA3A pop esi
    c.ebx = Pop(c);  // 0026EA3B pop ebx
    c.esp = c.ebp;  // 0026EA3C mov esp, ebp
    c.ebp = Pop(c);  // 0026EA3E pop ebp
    return Ret(c);  // 0026EA3F ret
loc_0026EA40:
    c.ecx = R32(c.ebp + 0x14u);  // 0026EA40 mov ecx, [ebp+0x14]
    W32(c.ecx, c.esi);  // 0026EA43 mov [ecx], esi
loc_0026EA45:
    c.eax = R32(c.ebp + 0xCu);  // 0026EA45 mov eax, [ebp+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0026EA48 movss xmm0, dword ptr [esp+0x10]
    W32(c.eax, c.xmm[0].u[0]);  // 0026EA4E movss [eax], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0026EA52 movss xmm0, dword ptr [esp+0x14]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0026EA58 movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0026EA5D movss xmm0, dword ptr [esp+0x18]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0026EA63 movss [eax+0x08], xmm0
    c.eax = R32(c.ebp + 0x10u);  // 0026EA68 mov eax, [ebp+0x10]
    if (c.eax == 0) goto loc_0026EA93;  // 0026EA6D jz 0x0026EA93
    if ((R32(c.ebx + 0x10u) & 0x3000000u) == 0) goto loc_0026EA93;  // 0026EA76 jz 0x0026EA93
    c.ebx = R32(c.ebx + 0x328u);  // 0026EA78 mov ebx, [ebx+0x328]
    c.ecx = c.esp + 0xA0u;  // 0026EA7E lea ecx, [esp+0xA0]
    CallAt(c, 0x002EDA30, 0x0026EA8A);  // 0026EA85 call 0x002EDA30
    c.eax = c.ebx;  // 0026EA8A mov eax, ebx
    c.edi = Pop(c);  // 0026EA8C pop edi
    c.esi = Pop(c);  // 0026EA8D pop esi
    c.ebx = Pop(c);  // 0026EA8E pop ebx
    c.esp = c.ebp;  // 0026EA8F mov esp, ebp
    c.ebp = Pop(c);  // 0026EA91 pop ebp
    return Ret(c);  // 0026EA92 ret
loc_0026EA93:
    c.ecx = c.esp + 0xA0u;  // 0026EA93 lea ecx, [esp+0xA0]
    CallAt(c, 0x002EDA30, 0x0026EA9F);  // 0026EA9A call 0x002EDA30
    c.edi = Pop(c);  // 0026EA9F pop edi
    c.eax = c.esi;  // 0026EAA0 mov eax, esi
    c.esi = Pop(c);  // 0026EAA2 pop esi
    c.ebx = Pop(c);  // 0026EAA3 pop ebx
    c.esp = c.ebp;  // 0026EAA4 mov esp, ebp
    c.ebp = Pop(c);  // 0026EAA6 pop ebp
    return Ret(c);  // 0026EAA7 ret
}

// Turret_UpdateTargetInRange (0026EAB0): updates a turret's target while it is within range
void Turret_UpdateTargetInRange(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0026EAB0 push ebp
    c.ebp = c.esp;  // 0026EAB1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0026EAB3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 0026EAB6 sub esp, 0x14
    c.ecx = R32(c.ebp + 0x8u);  // 0026EAB9 mov ecx, [ebp+0x08]
    ua = c.ecx;
    Push(c, c.ebx);  // 0026EABE push ebx
    Push(c, c.esi);  // 0026EABF push esi
    Push(c, c.edi);  // 0026EAC0 push edi
    c.edi = c.eax;  // 0026EAC1 mov edi, eax
    c.esi = R32(c.edi + 0x24Cu);  // 0026EAC3 mov esi, [edi+0x24C]
    if (ua == 0) goto loc_0026EBFB;  // 0026EAC9 jz 0x0026EBFB
    SetLow16(c.edx, uint32_t(R16(c.esi + 0x2u)));  // 0026EACF mov dx, word ptr [esi+0x02]
    if (((c.edx & 0xFF) & 0x20u) == 0) {  // 0026EAD6 jnz 0x0026EB0A
        LoadSS(c, 0, R32(c.esi + 0x3Cu));  // 0026EAD8 movss xmm0, dword ptr [esi+0x3C]
        c.eax = c.esp + 0x10u;  // 0026EADD lea eax, [esp+0x10]
        Push(c, c.eax);  // 0026EAE1 push eax
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0026EAE2 movss [esp+0x14], xmm0
        LoadSS(c, 0, R32(c.esi + 0x40u));  // 0026EAE8 movss xmm0, dword ptr [esi+0x40]
        Push(c, c.edi);  // 0026EAED push edi
        c.edx = 0u;  // 0026EAEE xor edx, edx
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0026EAF0 movss [esp+0x1C], xmm0
        CallAt(c, 0x0024E300, 0x0026EAFB);  // 0026EAF6 call 0x0024E300
        c.esp = c.esp + 0x8u;  // 0026EAFB add esp, 0x08
        c.eax = 0x1u;  // 0026EAFE mov eax, 0x01
        c.edi = Pop(c);  // 0026EB03 pop edi
        c.esi = Pop(c);  // 0026EB04 pop esi
        c.ebx = Pop(c);  // 0026EB05 pop ebx
        c.esp = c.ebp;  // 0026EB06 mov esp, ebp
        c.ebp = Pop(c);  // 0026EB08 pop ebp
        return Ret(c);  // 0026EB09 ret
    }
    c.eax = R32(c.esi + 0x4Cu);  // 0026EB0A mov eax, [esi+0x4C]
    if (c.eax == 0) {  // 0026EB0F jnz 0x0026EB9F
        c.eax = R32(c.ecx + 0x4u);  // 0026EB15 mov eax, [ecx+0x04]
        c.eax = R32(c.eax + 0x3Cu);  // 0026EB18 mov eax, [eax+0x3C]
        if (c.eax == 0) goto loc_0026EBB0;  // 0026EB1D jz 0x0026EBB0
        c.ebx = R32(c.eax);  // 0026EB23 mov ebx, [eax]
        { uint32_t ea = (uint32_t)(c.ebx + 0x140u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0026EB25 movaps xmm1, [ebx+0x140]
        { uint32_t ea = (uint32_t)(c.edi + 0x140u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0026EB2C movaps xmm2, [edi+0x140]
        c.xmm[0] = c.xmm[1];  // 0026EB33 movaps xmm0, xmm1
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0026EB36 subps xmm0, xmm2
        MulPS(c.xmm[0], c.xmm[0]);  // 0026EB39 mulps xmm0, xmm0
        c.xmm[2] = c.xmm[0];  // 0026EB3C movaps xmm2, xmm0
        c.xmm[3] = c.xmm[0];  // 0026EB3F movaps xmm3, xmm0
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 0026EB42 shufps xmm2, xmm0, 0xAA
        { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 0026EB46 shufps xmm3, xmm0, 0x55
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0026EB4A addss xmm0, xmm3
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0026EB4E addss xmm0, xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0026EB52 movaps [esp+0x10], xmm0
        LoadSS(c, 0, R32(c.esi + 0x48u));  // 0026EB57 movss xmm0, dword ptr [esi+0x48]
        if (!(c.xmm[0].f[0] > F(c.esp + 0x10u))) goto loc_0026EBB0;  // 0026EB61 jbe 0x0026EBB0
        c.ebx = R32(c.ecx);  // 0026EB63 mov ebx, [ecx]
        { uint32_t ea = (uint32_t)(c.ebx + 0x140u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0026EB65 movaps xmm0, [ebx+0x140]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 0026EB6C subps xmm1, xmm0
        c.xmm[0] = c.xmm[1];  // 0026EB6F movaps xmm0, xmm1
        MulPS(c.xmm[0], c.xmm[0]);  // 0026EB72 mulps xmm0, xmm0
        c.xmm[1] = c.xmm[0];  // 0026EB75 movaps xmm1, xmm0
        c.xmm[2] = c.xmm[0];  // 0026EB78 movaps xmm2, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0026EB7B shufps xmm1, xmm0, 0xAA
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0026EB7F shufps xmm2, xmm0, 0x55
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0026EB83 addss xmm0, xmm2
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0026EB87 addss xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0026EB8B movaps [esp+0x10], xmm0
        LoadSS(c, 0, R32(0x83EB40u));  // 0026EB90 movss xmm0, dword ptr [0x0083EB40]
        if (!(c.xmm[0].f[0] > F(c.esp + 0x10u))) goto loc_0026EBB0;  // 0026EB9D jbe 0x0026EBB0
    }
    Push(c, c.ecx);  // 0026EB9F push ecx
    Push(c, c.edi);  // 0026EBA0 push edi
    CallAt(c, 0x0026C550, 0x0026EBA6);  // 0026EBA1 call 0x0026C550
    c.esp = c.esp + 0x8u;  // 0026EBA6 add esp, 0x08
    c.edi = Pop(c);  // 0026EBA9 pop edi
    c.esi = Pop(c);  // 0026EBAA pop esi
    c.ebx = Pop(c);  // 0026EBAB pop ebx
    c.esp = c.ebp;  // 0026EBAC mov esp, ebp
    c.ebp = Pop(c);  // 0026EBAE pop ebp
    return Ret(c);  // 0026EBAF ret
loc_0026EBB0:
    c.edx = c.edx & 0xFFEFu;  // 0026EBB0 and edx, 0xFFEF
    ua = c.eax;
    W16(c.esi + 0x2u, uint16_t((c.edx & 0xFFFF)));  // 0026EBB8 mov word ptr [esi+0x02], dx
    if (ua == 0) {  // 0026EBBC jnz 0x0026EBC9
        Push(c, c.ecx);  // 0026EBBE push ecx
        CallAt(c, 0x001FC360, 0x0026EBC4);  // 0026EBBF call 0x001FC360
        c.ecx = R32(c.ebp + 0x8u);  // 0026EBC4 mov ecx, [ebp+0x08]
        goto loc_0026EBFB;  // 0026EBC7 jmp 0x0026EBFB
    }
    c.edx = R32(0x98540Cu);  // 0026EBC9 mov edx, [0x0098540C]
    c.ebx = c.edx + 0x7D0u;  // 0026EBCF lea ebx, [edx+0x7D0]
    c.eax = c.eax - R32(0x985378u);  // 0026EBD5 sub eax, [0x00985378]
    c.edx = c.eax;  // 0026EBDB mov edx, eax
    c.eax = 0x2AAAAAABu;  // 0026EBDD mov eax, 0x2AAAAAAB
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0026EBE2 imul edx
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 0026EBE4 sar edx, 0x04
    c.eax = c.edx;  // 0026EBE7 mov eax, edx
    c.eax = c.eax >> 31u;  // 0026EBE9 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0026EBEC add eax, edx
    c.eax = c.eax + c.eax * 4;  // 0026EBEE lea eax, [eax+eax*4]
    c.eax = c.eax << 4u;  // 0026EBF1 shl eax, 0x04
    W32(c.eax + c.ecx * 1 + 0x86Cu, c.ebx);  // 0026EBF4 mov [eax+ecx*1+0x86C], ebx
loc_0026EBFB:
    c.ebx = R32(c.esi + 0x8u);  // 0026EBFB mov ebx, [esi+0x08]
    c.edx = 0u;  // 0026EBFE xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x2u)));  // 0026EC00 mov dl, byte ptr [esi+0x02]
    c.edx = c.edx >> 2u;  // 0026EC03 shr edx, 0x02
    c.edx = c.edx & 0x1u;  // 0026EC06 and edx, 0x01
    if (c.ebx == 0) goto loc_0026EC7D;  // 0026EC0B jz 0x0026EC7D
    { uint32_t ea = (uint32_t)(c.ebx + 0x140u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0026EC0D movaps xmm1, [ebx+0x140]
    { uint32_t ea = (uint32_t)(c.edi + 0x140u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0026EC14 movaps xmm0, [edi+0x140]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0026EC1B subps xmm0, xmm1
    MulPS(c.xmm[0], c.xmm[0]);  // 0026EC1E mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 0026EC21 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 0026EC24 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0026EC27 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0026EC2B shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0026EC2F addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0026EC33 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0026EC37 movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esi + 0x48u));  // 0026EC3C movss xmm0, dword ptr [esi+0x48]
    if (!(c.xmm[0].f[0] > F(c.esp + 0x10u))) goto loc_0026EC7D;  // 0026EC46 jbe 0x0026EC7D
    c.eax = R32(c.ebx + 0x244u);  // 0026EC48 mov eax, [ebx+0x244]
    if (c.eax == 0) {  // 0026EC50 jnz 0x0026EC6B
        Push(c, c.edx);  // 0026EC52 push edx
        c.ecx = c.ebx;  // 0026EC53 mov ecx, ebx
        c.eax = c.edi;  // 0026EC55 mov eax, edi
        CallAt(c, 0x0025F290, 0x0026EC5C);  // 0026EC57 call 0x0025F290
        c.esp = c.esp + 0x4u;  // 0026EC5C add esp, 0x04
        c.eax = 0x1u;  // 0026EC5F mov eax, 0x01
        c.edi = Pop(c);  // 0026EC64 pop edi
        c.esi = Pop(c);  // 0026EC65 pop esi
        c.ebx = Pop(c);  // 0026EC66 pop ebx
        c.esp = c.ebp;  // 0026EC67 mov esp, ebp
        c.ebp = Pop(c);  // 0026EC69 pop ebp
        return Ret(c);  // 0026EC6A ret
    }
    Push(c, c.eax);  // 0026EC6B push eax
    c.ecx = 0u;  // 0026EC6C xor ecx, ecx
    CallAt(c, 0x00267C30, 0x0026EC73);  // 0026EC6E call 0x00267C30
    c.esp = c.esp + 0x4u;  // 0026EC73 add esp, 0x04
    if (c.eax != 0) goto loc_0026ECE3;  // 0026EC78 jnz 0x0026ECE3
    c.ecx = R32(c.ebp + 0x8u);  // 0026EC7A mov ecx, [ebp+0x08]
loc_0026EC7D:
    if (c.ecx == 0) goto loc_0026ECB3;  // 0026EC7F jz 0x0026ECB3
    if (c.ebx == 0) goto loc_0026ECB3;  // 0026EC83 jz 0x0026ECB3
    c.xmm[0] = X86Xmm{};  // 0026EC85 xorps xmm0, xmm0
    c.ecx = c.esp + 0x10u;  // 0026EC88 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0026EC8C push ecx
    Push(c, c.edi);  // 0026EC8D push edi
    c.edx = 0x1u;  // 0026EC8E mov edx, 0x01
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0026EC93 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0026EC99 movss [esp+0x1C], xmm0
    CallAt(c, 0x0024E300, 0x0026ECA4);  // 0026EC9F call 0x0024E300
    c.esp = c.esp + 0x8u;  // 0026ECA4 add esp, 0x08
    c.eax = 0x1u;  // 0026ECA7 mov eax, 0x01
    c.edi = Pop(c);  // 0026ECAC pop edi
    c.esi = Pop(c);  // 0026ECAD pop esi
    c.ebx = Pop(c);  // 0026ECAE pop ebx
    c.esp = c.ebp;  // 0026ECAF mov esp, ebp
    c.ebp = Pop(c);  // 0026ECB1 pop ebp
    return Ret(c);  // 0026ECB2 ret
loc_0026ECB3:
    c.eax = R32(c.edi + 0x24Cu);  // 0026ECB3 mov eax, [edi+0x24C]
    W8(c.eax + 0x2u, uint8_t(uint32_t(R8(c.eax + 0x2u)) & 0xB7u));  // 0026ECB9 and byte ptr [eax+0x02], 0xB7
    W32(c.eax + 0xCu, 0x0u);  // 0026ECBD mov dword ptr [eax+0x0C], 0x00
    c.ebx = R32(c.edi + 0x24Cu);  // 0026ECC4 mov ebx, [edi+0x24C]
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x1u)));  // 0026ECCA mov al, byte ptr [ebx+0x01]
    if ((c.eax & 0xFF) != 0) {  // 0026ECCF jz 0x0026ECDF
        c.edx = R32(0x97A860u);  // 0026ECD1 mov edx, [0x0097A860]
        Push(c, c.edx);  // 0026ECD7 push edx
        c.esi = c.edi;  // 0026ECD8 mov esi, edi
        CallAt(c, 0x002B75C0, 0x0026ECDF);  // 0026ECDA call 0x002B75C0
    }
    W8(c.ebx + 0x1u, uint8_t(0x0u));  // 0026ECDF mov byte ptr [ebx+0x01], 0x00
loc_0026ECE3:
    c.edi = Pop(c);  // 0026ECE3 pop edi
    c.esi = Pop(c);  // 0026ECE4 pop esi
    c.eax = 0x1u;  // 0026ECE5 mov eax, 0x01
    c.ebx = Pop(c);  // 0026ECEA pop ebx
    c.esp = c.ebp;  // 0026ECEB mov esp, ebp
    c.ebp = Pop(c);  // 0026ECED pop ebp
    return Ret(c);  // 0026ECEE ret
}

// G_BounceItem (0026ECF0): bounces a dropped item and settles it on the ground
void G_BounceItem(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0026ECF0 push ebp
    c.ebp = c.esp;  // 0026ECF1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0026ECF3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 0026ECF6 sub esp, 0x54
    c.ecx = R32(0x98540Cu);  // 0026ECF9 mov ecx, [0x0098540C]
    Push(c, c.ebx);  // 0026ECFF push ebx
    Push(c, c.esi);  // 0026ED00 push esi
    c.esi = c.eax;  // 0026ED01 mov esi, eax
    c.eax = R32(0x985410u);  // 0026ED03 mov eax, [0x00985410]
    c.ecx = c.ecx - c.eax;  // 0026ED08 sub ecx, eax
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0026ED0A cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x20u));  // 0026ED0E mulss xmm0, [esi+0x20]
    Push(c, c.edi);  // 0026ED13 push edi
    c.edi = R32(c.ebp + 0x8u);  // 0026ED14 mov edi, [ebp+0x08]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0026ED17 cvttss2si edx, xmm0
    c.edx = c.edx + c.eax;  // 0026ED1B add edx, eax
    c.eax = c.edi + 0x14u;  // 0026ED1D lea eax, [edi+0x14]
    Push(c, c.eax);  // 0026ED20 push eax
    c.ecx = c.esp + 0x14u;  // 0026ED21 lea ecx, [esp+0x14]
    CallAt(c, 0x002B6710, 0x0026ED2A);  // 0026ED25 call 0x002B6710
    LoadSS(c, 0, R32(c.esi + 0x10u));  // 0026ED2A movss xmm0, dword ptr [esi+0x10]
    LoadSS(c, 3, R32(c.esi + 0x18u));  // 0026ED2F movss xmm3, dword ptr [esi+0x18]
    LoadSS(c, 4, R32(c.esi + 0x14u));  // 0026ED34 movss xmm4, dword ptr [esi+0x14]
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 0026ED39 movss xmm1, dword ptr [esp+0x14]
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 0026ED3F movss xmm2, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0026ED45 mulss xmm0, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0026ED49 mulss xmm3, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0026ED4D addss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + 0x18u));  // 0026ED51 movss xmm3, dword ptr [esp+0x18]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 0026ED57 mulss xmm4, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0026ED5B addss xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC5Cu));  // 0026ED5F mulss xmm0, [0x0083EC5C]
    c.xmm[4] = c.xmm[0];  // 0026ED67 movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esi + 0x10u));  // 0026ED6A mulss xmm4, [esi+0x10]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 0026ED6F addss xmm4, xmm1
    W32(c.edi + 0x2Cu, c.xmm[4].u[0]);  // 0026ED73 movss [edi+0x2C], xmm4
    c.xmm[1] = c.xmm[0];  // 0026ED78 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi + 0x14u));  // 0026ED7B mulss xmm1, [esi+0x14]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0026ED80 addss xmm1, xmm3
    W32(c.edi + 0x30u, c.xmm[1].u[0]);  // 0026ED84 movss [edi+0x30], xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x18u));  // 0026ED89 mulss xmm0, [esi+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0026ED8E addss xmm0, xmm2
    W32(c.edi + 0x34u, c.xmm[0].u[0]);  // 0026ED92 movss [edi+0x34], xmm0
    c.xmm[0] = X86Xmm{};  // 0026ED97 xorps xmm0, xmm0
    c.xmm[1] = c.xmm[4];  // 0026ED9A movaps xmm1, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0026ED9D mulss xmm1, xmm0
    W32(c.edi + 0x2Cu, c.xmm[1].u[0]);  // 0026EDA1 movss [edi+0x2C], xmm1
    LoadSS(c, 1, R32(c.edi + 0x30u));  // 0026EDA6 movss xmm1, dword ptr [edi+0x30]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0026EDAB mulss xmm1, xmm0
    W32(c.edi + 0x30u, c.xmm[1].u[0]);  // 0026EDAF movss [edi+0x30], xmm1
    LoadSS(c, 1, R32(c.edi + 0x34u));  // 0026EDB4 movss xmm1, dword ptr [edi+0x34]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0026EDB9 mulss xmm1, xmm0
    W32(c.edi + 0x34u, c.xmm[1].u[0]);  // 0026EDBD movss [edi+0x34], xmm1
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x3Du)));  // 0026EDC2 mov al, byte ptr [esi+0x3D]
    c.esp = c.esp + 0x4u;  // 0026EDC5 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_0026EE88;  // 0026EDCA jz 0x0026EE88
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x10u)));  // 0026EDD0 mov al, byte ptr [edi+0x10]
    W32(c.edi + 0x34u, c.xmm[0].u[0]);  // 0026EDD3 movss [edi+0x34], xmm0
    W32(c.edi + 0x30u, c.xmm[0].u[0]);  // 0026EDD8 movss [edi+0x30], xmm0
    W32(c.edi + 0x2Cu, c.xmm[0].u[0]);  // 0026EDDD movss [edi+0x2C], xmm0
    LoadSS(c, 0, R32(c.edi + 0x140u));  // 0026EDE2 movss xmm0, dword ptr [edi+0x140]
    LoadSS(c, 1, R32(c.edi + 0x140u));  // 0026EDEA movss xmm1, dword ptr [edi+0x140]
    c.ebx = c.edi + 0x140u;  // 0026EDF2 lea ebx, [edi+0x140]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0026EDF8 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.edi + 0x144u));  // 0026EDFE movss xmm0, dword ptr [edi+0x144]
    Push(c, 0x0u);  // 0026EE06 push 0x00
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0026EE08 movss [esp+0x24], xmm1
    LoadSS(c, 1, R32(c.edi + 0x144u));  // 0026EE0E movss xmm1, dword ptr [edi+0x144]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0026EE16 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.edi + 0x148u));  // 0026EE1C movss xmm0, dword ptr [edi+0x148]
    Push(c, 0x0u);  // 0026EE24 push 0x00
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0026EE26 movss [esp+0x2C], xmm1
    c.xmm[1] = c.xmm[0];  // 0026EE2C movaps xmm1, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBE8u);  // 0026EE2F subss xmm0, [0x0083EBE8]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x830C1Cu));  // 0026EE37 addss xmm1, [0x00830C1C]
    Push(c, 0x0u);  // 0026EE3F push 0x00
    ua = (c.eax & 0xFF); ub = 0x10u;
    c.eax = R32(c.edi + 0x224u);  // 0026EE43 mov eax, [edi+0x224]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0026EE49 movss [esp+0x24], xmm0
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0026EE4F movss [esp+0x34], xmm1
    c.edx = c.edi + 0xF0u;  // 0026EE55 lea edx, [edi+0xF0]
    c.ecx = c.esp + 0x1Cu;  // 0026EE5B lea ecx, [esp+0x1C]
    Push(c, 0x0u);  // 0026EE5F push 0x00
    if ((ua & ub) != 0) {  // 0026EE61 jz 0x0026EE6B
        Push(c, 0x1u);  // 0026EE63 push 0x01
        c.ebx = c.esp + 0x34u;  // 0026EE65 lea ebx, [esp+0x34]
        goto loc_0026EE6D;  // 0026EE69 jmp 0x0026EE6D
    }
    Push(c, 0x0u);  // 0026EE6B push 0x00
loc_0026EE6D:
    Push(c, 0x411u);  // 0026EE6D push 0x411
    Push(c, c.eax);  // 0026EE72 push eax
    Push(c, c.ecx);  // 0026EE73 push ecx
    Push(c, c.edx);  // 0026EE74 push edx
    c.eax = c.edi + 0xE0u;  // 0026EE75 lea eax, [edi+0xE0]
    Push(c, c.eax);  // 0026EE7B push eax
    Push(c, c.esi);  // 0026EE7C push esi
    CallAt(c, 0x002E9AF0, 0x0026EE82);  // 0026EE7D call 0x002E9AF0
    c.xmm[0] = X86Xmm{};  // 0026EE82 xorps xmm0, xmm0
    c.esp = c.esp + 0x2Cu;  // 0026EE85 add esp, 0x2C
loc_0026EE88:
    LoadSS(c, 1, R32(c.esi + 0x18u));  // 0026EE88 movss xmm1, dword ptr [esi+0x18]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0026F027;  // 0026EE90 jbe 0x0026F027
    LoadSS(c, 0, R32(0x83EC84u));  // 0026EE96 movss xmm0, dword ptr [0x0083EC84]
    if (!(c.xmm[0].f[0] > F(c.edi + 0x34u))) goto loc_0026F027;  // 0026EEA2 jbe 0x0026F027
    if (uint32_t(R8(c.edi)) == 0xDu) {  // 0026EEAB jnz 0x0026EED2
        c.ecx = c.esi;  // 0026EEAD mov ecx, esi
        c.eax = c.edi;  // 0026EEAF mov eax, edi
        CallAt(c, 0x002B76E0, 0x0026EEB6);  // 0026EEB1 call 0x002B76E0
        c.ecx = R32(c.esi + 0x30u);  // 0026EEB6 mov ecx, [esi+0x30]
        Push(c, 0x0u);  // 0026EEB9 push 0x00
        W32(c.edi + 0xCu, c.ecx);  // 0026EEBB mov [edi+0x0C], ecx
        CallAt(c, 0x00211DB0, 0x0026EEC3);  // 0026EEBE call 0x00211DB0
        c.esp = c.esp + 0x4u;  // 0026EEC3 add esp, 0x04
        CallAt(c, 0x002D7FE0, 0x0026EECB);  // 0026EEC6 call 0x002D7FE0
        c.edi = Pop(c);  // 0026EECB pop edi
        c.esi = Pop(c);  // 0026EECC pop esi
        c.ebx = Pop(c);  // 0026EECD pop ebx
        c.esp = c.ebp;  // 0026EECE mov esp, ebp
        c.ebp = Pop(c);  // 0026EED0 pop ebp
        return Ret(c);  // 0026EED1 ret
    }
    CallAt(c, 0x001EFCC0, 0x0026EED7);  // 0026EED2 call 0x001EFCC0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0026EED7 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EBC8u);  // 0026EEDB divss xmm0, [0x0083EBC8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB20u));  // 0026EEE3 addss xmm0, [0x0083EB20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 0026EEEB mulss xmm0, [0x0083EB24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x8u));  // 0026EEF3 addss xmm0, [esi+0x08]
    c.ecx = c.esi;  // 0026EEF8 mov ecx, esi
    c.eax = c.edi;  // 0026EEFA mov eax, edi
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 0026EEFC movss [esi+0x08], xmm0
    CallAt(c, 0x002B76E0, 0x0026EF06);  // 0026EF01 call 0x002B76E0
    c.edx = R32(c.esi + 0x30u);  // 0026EF06 mov edx, [esi+0x30]
    W32(c.edi + 0xCu, c.edx);  // 0026EF09 mov [edi+0x0C], edx
    LoadSS(c, 0, R32(c.esi + 0x10u));  // 0026EF0C movss xmm0, dword ptr [esi+0x10]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0026EF11 movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(c.esi + 0x14u));  // 0026EF17 movss xmm0, dword ptr [esi+0x14]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0026EF1C movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(c.esi + 0x18u));  // 0026EF22 movss xmm0, dword ptr [esi+0x18]
    c.edi = c.edi + 0x150u;  // 0026EF27 add edi, 0x150
    c.esi = c.esp + 0x3Cu;  // 0026EF2D lea esi, [esp+0x3C]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0026EF31 movss [esp+0x5C], xmm0
    CallAt(c, 0x00013C60, 0x0026EF3C);  // 0026EF37 call 0x00013C60
    LoadSS(c, 3, R32(c.esp + 0x44u));  // 0026EF3C movss xmm3, dword ptr [esp+0x44]
    LoadSS(c, 4, R32(c.esp + 0x58u));  // 0026EF42 movss xmm4, dword ptr [esp+0x58]
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 0026EF48 movss xmm2, dword ptr [esp+0x40]
    LoadSS(c, 5, R32(c.esp + 0x5Cu));  // 0026EF4E movss xmm5, dword ptr [esp+0x5C]
    LoadSS(c, 6, R32(c.esp + 0x3Cu));  // 0026EF54 movss xmm6, dword ptr [esp+0x3C]
    LoadSS(c, 7, R32(c.esp + 0x54u));  // 0026EF5A movss xmm7, dword ptr [esp+0x54]
    c.xmm[0] = c.xmm[3];  // 0026EF60 movaps xmm0, xmm3
    c.xmm[1] = c.xmm[2];  // 0026EF63 movaps xmm1, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0026EF66 mulss xmm1, xmm5
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0026EF6A mulss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0026EF6E subss xmm0, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[7].f[0]);  // 0026EF72 mulss xmm3, xmm7
    c.xmm[1] = c.xmm[6];  // 0026EF76 movaps xmm1, xmm6
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[7].f[0]);  // 0026EF79 mulss xmm2, xmm7
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 0026EF7D mulss xmm6, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[6].f[0];  // 0026EF81 subss xmm2, xmm6
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0026EF85 mulss xmm1, xmm5
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 0026EF89 subss xmm1, xmm3
    c.xmm[6] = c.xmm[2];  // 0026EF8D movaps xmm6, xmm2
    c.xmm[3] = c.xmm[1];  // 0026EF90 movaps xmm3, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 0026EF93 mulss xmm3, xmm5
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 0026EF97 mulss xmm6, xmm4
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[6].f[0];  // 0026EF9B subss xmm3, xmm6
    W32(c.esp + 0x3Cu, c.xmm[3].u[0]);  // 0026EF9F movss [esp+0x3C], xmm3
    c.xmm[3] = c.xmm[0];  // 0026EFA5 movaps xmm3, xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0026EFA8 movss [esp+0x48], xmm0
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 0026EFAE movss [esp+0x50], xmm2
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 0026EFB4 movss [esp+0x4C], xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[7].f[0]);  // 0026EFBA mulss xmm2, xmm7
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 0026EFBE mulss xmm3, xmm5
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0026EFC2 mulss xmm0, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[7].f[0]);  // 0026EFC6 mulss xmm1, xmm7
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 0026EFCA subss xmm2, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0026EFCE subss xmm0, xmm1
    c.eax = c.esp + 0x10u;  // 0026EFD2 lea eax, [esp+0x10]
    c.ecx = c.esi;  // 0026EFD6 mov ecx, esi
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 0026EFD8 movss [esp+0x40], xmm2
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0026EFDE movss [esp+0x44], xmm0
    CallAt(c, 0x002A27F0, 0x0026EFE9);  // 0026EFE4 call 0x002A27F0
    c.eax = R32(c.ebp + 0x8u);  // 0026EFE9 mov eax, [ebp+0x08]
    c.ecx = uint32_t(R16(c.eax + 0x6u));  // 0026EFEC movzx ecx, word ptr [eax+0x06]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x34u));  // 0026EFF0 imul ecx, ecx, 0x34
    if (R32(c.ecx + 0x96BD34u) == 0x1u) {  // 0026EFFA jnz 0x0026F010
        LoadSS(c, 0, R32(c.esp + 0x18u));  // 0026EFFC movss xmm0, dword ptr [esp+0x18]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB64u));  // 0026F002 addss xmm0, [0x0083EB64]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0026F00A movss [esp+0x18], xmm0
    }
    c.ecx = c.esp + 0x10u;  // 0026F010 lea ecx, [esp+0x10]
    CallAt(c, 0x002B7690, 0x0026F019);  // 0026F014 call 0x002B7690
    c.edi = c.eax;  // 0026F019 mov edi, eax
    CallAt(c, 0x002D7FE0, 0x0026F020);  // 0026F01B call 0x002D7FE0
    c.edi = Pop(c);  // 0026F020 pop edi
    c.esi = Pop(c);  // 0026F021 pop esi
    c.ebx = Pop(c);  // 0026F022 pop ebx
    c.esp = c.ebp;  // 0026F023 mov esp, ebp
    c.ebp = Pop(c);  // 0026F025 pop ebp
    return Ret(c);  // 0026F026 ret
loc_0026F027:
    LoadSS(c, 0, R32(c.esi + 0x10u));  // 0026F027 movss xmm0, dword ptr [esi+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edi + 0x140u));  // 0026F02C addss xmm0, [edi+0x140]
    W32(c.edi + 0x140u, c.xmm[0].u[0]);  // 0026F034 movss [edi+0x140], xmm0
    LoadSS(c, 0, R32(c.edi + 0x144u));  // 0026F03C movss xmm0, dword ptr [edi+0x144]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x14u));  // 0026F044 addss xmm0, [esi+0x14]
    W32(c.edi + 0x144u, c.xmm[0].u[0]);  // 0026F049 movss [edi+0x144], xmm0
    LoadSS(c, 0, R32(c.edi + 0x148u));  // 0026F051 movss xmm0, dword ptr [edi+0x148]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x18u));  // 0026F059 addss xmm0, [esi+0x18]
    W32(c.edi + 0x148u, c.xmm[0].u[0]);  // 0026F05E movss [edi+0x148], xmm0
    c.edx = R32(c.edi + 0x140u);  // 0026F066 mov edx, [edi+0x140]
    W32(c.edi + 0x20u, c.edx);  // 0026F06C mov [edi+0x20], edx
    c.eax = R32(c.edi + 0x144u);  // 0026F06F mov eax, [edi+0x144]
    W32(c.edi + 0x24u, c.eax);  // 0026F075 mov [edi+0x24], eax
    c.ecx = R32(c.edi + 0x148u);  // 0026F078 mov ecx, [edi+0x148]
    W32(c.edi + 0x28u, c.ecx);  // 0026F07E mov [edi+0x28], ecx
    c.edx = R32(0x98540Cu);  // 0026F081 mov edx, [0x0098540C]
    W32(c.edi + 0x18u, c.edx);  // 0026F087 mov [edi+0x18], edx
    c.edi = Pop(c);  // 0026F08A pop edi
    c.esi = Pop(c);  // 0026F08B pop esi
    c.ebx = Pop(c);  // 0026F08C pop ebx
    c.esp = c.ebp;  // 0026F08D mov esp, ebp
    c.ebp = Pop(c);  // 0026F08F pop ebp
    return Ret(c);  // 0026F090 ret
}

// Vehicle_FireTurretWeapon (00270560): fires a vehicle turret's weapon: bullet or projectile
void Vehicle_FireTurretWeapon(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00270560 push ebp
    c.ebp = c.esp;  // 00270561 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00270563 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xD4u;  // 00270566 sub esp, 0xD4
    c.ecx = R32(0x95F4D8u);  // 0027056C mov ecx, [0x0095F4D8]
    Push(c, c.ebx);  // 00270572 push ebx
    Push(c, c.esi);  // 00270573 push esi
    Push(c, c.edi);  // 00270574 push edi
    c.edi = R32(c.ebp + 0x8u);  // 00270575 mov edi, [ebp+0x08]
    c.ebx = R32(c.edi + 0x248u);  // 00270578 mov ebx, [edi+0x248]
    c.eax = R32(c.ebx + 0x1A4u);  // 0027057E mov eax, [ebx+0x1A4]
    c.esi = R32(c.ecx + c.eax * 4);  // 00270584 mov esi, [ecx+eax*4]
    c.edx = R32(c.esi + 0x5DCu);  // 00270587 mov edx, [esi+0x5DC]
    W32(c.ebx + 0x184u, c.edx);  // 0027058D mov [ebx+0x184], edx
    W32(c.esp + 0x6Cu, c.esi);  // 00270593 mov [esp+0x6C], esi
    c.eax = R32(c.ebx + 0x2C8u);  // 00270597 mov eax, [ebx+0x2C8]
    ua = c.eax;
    W32(c.esp + 0x70u, c.esi);  // 0027059F mov [esp+0x70], esi
    if (int32_t(ua) < 0) {  // 002705A3 jnl 0x002705AB
        c.eax = R32(c.ebx + 0x2CCu);  // 002705A5 mov eax, [ebx+0x2CC]
    }
    c.ecx = c.esp + 0x80u;  // 002705AB lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 002705B2 push ecx
    Push(c, c.eax);  // 002705B3 push eax
    Push(c, c.edi);  // 002705B4 push edi
    CallAt(c, 0x002E3780, 0x002705BA);  // 002705B5 call 0x002E3780
    c.eax = R32(c.edi + 0x1A0u);  // 002705BA mov eax, [edi+0x1A0]
    LoadSS(c, 1, R32(c.esp + 0xBCu));  // 002705C0 movss xmm1, dword ptr [esp+0xBC]
    LoadSS(c, 2, R32(c.esp + 0xC0u));  // 002705C9 movss xmm2, dword ptr [esp+0xC0]
    LoadSS(c, 3, R32(c.esp + 0xC4u));  // 002705D2 movss xmm3, dword ptr [esp+0xC4]
    c.esp = c.esp + 0xCu;  // 002705DB add esp, 0x0C
    ua = c.eax;
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 002705E0 movss [esp+0x54], xmm1
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 002705E6 movss [esp+0x58], xmm2
    W32(c.esp + 0x5Cu, c.xmm[3].u[0]);  // 002705EC movss [esp+0x5C], xmm3
    if (ua == 0) goto loc_00270800;  // 002705F2 jz 0x00270800
    c.eax = R32(c.ebx + 0x1ACu);  // 002705F8 mov eax, [ebx+0x1AC]
    if (c.eax != 0) goto loc_00270800;  // 00270600 jnz 0x00270800
    LoadSS(c, 4, R32(c.ebx + 0x1D0u));  // 00270606 movss xmm4, dword ptr [ebx+0x1D0]
    c.xmm[0] = X86Xmm{};  // 0027060E xorps xmm0, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[0].f[0]));  // 00270614 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00270640;  // 00270618 jp 0x00270640
    LoadSS(c, 4, R32(c.ebx + 0x1D4u));  // 0027061A movss xmm4, dword ptr [ebx+0x1D4]
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[0].f[0]));  // 00270625 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00270640;  // 00270629 jp 0x00270640
    LoadSS(c, 4, R32(c.ebx + 0x1D8u));  // 0027062B movss xmm4, dword ptr [ebx+0x1D8]
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[0].f[0]));  // 00270636 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00270803;  // 0027063A jnp 0x00270803
loc_00270640:
    LoadSS(c, 0, R32(c.ebx + 0x1D0u));  // 00270640 movss xmm0, dword ptr [ebx+0x1D0]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00270648 subss xmm0, xmm1
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0027064C movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x1D4u));  // 00270652 movss xmm0, dword ptr [ebx+0x1D4]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0027065A subss xmm0, xmm2
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0027065E movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x1D8u));  // 00270664 movss xmm0, dword ptr [ebx+0x1D8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0027066C subss xmm0, xmm3
    c.esi = c.esp + 0x60u;  // 00270670 lea esi, [esp+0x60]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00270674 movss [esp+0x68], xmm0
    CallAt(c, 0x00297770, 0x0027067F);  // 0027067A call 0x00297770
    c.edi = c.esp + 0x74u;  // 0027067F lea edi, [esp+0x74]
    c.esi = c.esp + 0x80u;  // 00270683 lea esi, [esp+0x80]
    CallAt(c, 0x002A0850, 0x0027068F);  // 0027068A call 0x002A0850
    c.edi = c.esp + 0x24u;  // 0027068F lea edi, [esp+0x24]
    c.esi = c.esp + 0x60u;  // 00270693 lea esi, [esp+0x60]
    CallAt(c, 0x002A0850, 0x0027069C);  // 00270697 call 0x002A0850
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0027069C movss xmm1, dword ptr [esp+0x2C]
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 002706A2 movss xmm0, dword ptr [esp+0x24]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002706A8 movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 002706AE movss xmm1, dword ptr [esp+0x28]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002706B4 movss [esp+0x14], xmm1
    LoadSS(c, 1, R32(c.esp + 0x7Cu));  // 002706BA movss xmm1, dword ptr [esp+0x7C]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002706C0 movss [esp+0x1C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002706C6 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002706CC movaps xmm0, [esp+0x10]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002706D1 movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.esp + 0x78u));  // 002706D7 movss xmm1, dword ptr [esp+0x78]
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002706DD movaps [esp+0xC0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 002706E5 movss xmm0, dword ptr [esp+0x74]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002706EB movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002706F1 movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002706F7 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002706FD movaps xmm0, [esp+0x10]
    c.edx = c.esp + 0x24u;  // 00270702 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00270706 push edx
    c.esi = c.esp + 0xC4u;  // 00270707 lea esi, [esp+0xC4]
    c.edi = c.esp + 0x14u;  // 0027070E lea edi, [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0xD4u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00270712 movaps [esp+0xD4], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0027071A movaps [esp+0x14], xmm0
    CallAt(c, 0x0029A060, 0x00270724);  // 0027071F call 0x0029A060
    LoadSS(c, 2, R32(0x83ED10u));  // 00270724 movss xmm2, dword ptr [0x0083ED10]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0027072C movss xmm0, dword ptr [esp+0x28]
    LoadSS(c, 3, R32(0x83EB98u));  // 00270732 movss xmm3, dword ptr [0x0083EB98]
    c.esp = c.esp + 0x4u;  // 0027073A add esp, 0x04
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 00270740 jbe 0x00270747
        c.xmm[0] = c.xmm[2];  // 00270742 movaps xmm0, xmm2
        goto loc_0027074F;  // 00270745 jmp 0x0027074F
    }
    if (!(c.xmm[0].f[0] > c.xmm[3].f[0])) goto loc_0027074F;  // 0027074A jbe 0x0027074F
    c.xmm[0] = c.xmm[3];  // 0027074C movaps xmm0, xmm3
loc_0027074F:
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 0027074F movss xmm1, dword ptr [esp+0x28]
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) {  // 00270758 jbe 0x0027075F
        c.xmm[1] = c.xmm[2];  // 0027075A movaps xmm1, xmm2
        goto loc_00270767;  // 0027075D jmp 0x00270767
    }
    if (!(c.xmm[1].f[0] > c.xmm[3].f[0])) goto loc_00270767;  // 00270762 jbe 0x00270767
    c.xmm[1] = c.xmm[3];  // 00270764 movaps xmm1, xmm3
loc_00270767:
    c.xmm[2] = X86Xmm{};  // 00270767 xorps xmm2, xmm2
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0027076A movss [esp+0x1C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00270770 movss [esp+0x10], xmm0
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 00270776 movss [esp+0x18], xmm2
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0027077C movss [esp+0x14], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00270782 movaps xmm0, [esp+0x10]
    c.eax = c.esp + 0x74u;  // 00270787 lea eax, [esp+0x74]
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0027078B movaps [esp+0xC0], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00270793 movaps xmm0, [esp+0xD0]
    Push(c, c.eax);  // 0027079B push eax
    c.esi = c.esp + 0xC4u;  // 0027079C lea esi, [esp+0xC4]
    c.edi = c.esp + 0xD4u;  // 002707A3 lea edi, [esp+0xD4]
    { uint32_t ea = (uint32_t)(c.esp + 0xD4u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002707AA movaps [esp+0xD4], xmm0
    CallAt(c, 0x0029A060, 0x002707B7);  // 002707B2 call 0x0029A060
    c.esp = c.esp + 0x4u;  // 002707B7 add esp, 0x04
    c.esi = c.esp + 0x60u;  // 002707BA lea esi, [esp+0x60]
    c.edi = c.esp + 0x74u;  // 002707BE lea edi, [esp+0x74]
    CallAt(c, 0x00013C60, 0x002707C7);  // 002707C2 call 0x00013C60
    LoadSS(c, 6, R32(c.esp + 0x68u));  // 002707C7 movss xmm6, dword ptr [esp+0x68]
    LoadSS(c, 5, R32(c.esp + 0x64u));  // 002707CD movss xmm5, dword ptr [esp+0x64]
    LoadSS(c, 4, R32(c.esp + 0x60u));  // 002707D3 movss xmm4, dword ptr [esp+0x60]
    LoadSS(c, 3, R32(c.esp + 0xB8u));  // 002707D9 movss xmm3, dword ptr [esp+0xB8]
    LoadSS(c, 2, R32(c.esp + 0xB4u));  // 002707E2 movss xmm2, dword ptr [esp+0xB4]
    LoadSS(c, 1, R32(c.esp + 0xB0u));  // 002707EB movss xmm1, dword ptr [esp+0xB0]
    c.xmm[0] = X86Xmm{};  // 002707F4 xorps xmm0, xmm0
    c.esi = R32(c.esp + 0x70u);  // 002707F7 mov esi, [esp+0x70]
    c.edi = R32(c.ebp + 0x8u);  // 002707FB mov edi, [ebp+0x08]
    goto loc_00270830;  // 002707FE jmp 0x00270830
loc_00270800:
    c.xmm[0] = X86Xmm{};  // 00270800 xorps xmm0, xmm0
loc_00270803:
    LoadSS(c, 4, R32(c.esp + 0x80u));  // 00270803 movss xmm4, dword ptr [esp+0x80]
    LoadSS(c, 5, R32(c.esp + 0x84u));  // 0027080C movss xmm5, dword ptr [esp+0x84]
    LoadSS(c, 6, R32(c.esp + 0x88u));  // 00270815 movss xmm6, dword ptr [esp+0x88]
    W32(c.esp + 0x60u, c.xmm[4].u[0]);  // 0027081E movss [esp+0x60], xmm4
    W32(c.esp + 0x64u, c.xmm[5].u[0]);  // 00270824 movss [esp+0x64], xmm5
    W32(c.esp + 0x68u, c.xmm[6].u[0]);  // 0027082A movss [esp+0x68], xmm6
loc_00270830:
    LoadSS(c, 7, R32(c.esp + 0x90u));  // 00270830 movss xmm7, dword ptr [esp+0x90]
    W32(c.esp + 0x3Cu, c.xmm[7].u[0]);  // 00270839 movss [esp+0x3C], xmm7
    LoadSS(c, 7, R32(c.esp + 0x94u));  // 0027083F movss xmm7, dword ptr [esp+0x94]
    W32(c.esp + 0x40u, c.xmm[7].u[0]);  // 00270848 movss [esp+0x40], xmm7
    LoadSS(c, 7, R32(c.esp + 0x98u));  // 0027084E movss xmm7, dword ptr [esp+0x98]
    W32(c.esp + 0x44u, c.xmm[7].u[0]);  // 00270857 movss [esp+0x44], xmm7
    LoadSS(c, 7, R32(c.esp + 0xA0u));  // 0027085D movss xmm7, dword ptr [esp+0xA0]
    W32(c.esp + 0x48u, c.xmm[7].u[0]);  // 00270866 movss [esp+0x48], xmm7
    LoadSS(c, 7, R32(c.esp + 0xA4u));  // 0027086C movss xmm7, dword ptr [esp+0xA4]
    W32(c.esp + 0x4Cu, c.xmm[7].u[0]);  // 00270875 movss [esp+0x4C], xmm7
    LoadSS(c, 7, R32(c.esp + 0xA8u));  // 0027087B movss xmm7, dword ptr [esp+0xA8]
    W32(c.esp + 0x30u, c.xmm[4].u[0]);  // 00270884 movss [esp+0x30], xmm4
    W32(c.esp + 0x34u, c.xmm[5].u[0]);  // 0027088A movss [esp+0x34], xmm5
    W32(c.esp + 0x38u, c.xmm[6].u[0]);  // 00270890 movss [esp+0x38], xmm6
    W32(c.esp + 0x50u, c.xmm[7].u[0]);  // 00270896 movss [esp+0x50], xmm7
    c.eax = R32(c.ebx + 0x1ACu);  // 0027089C mov eax, [ebx+0x1AC]
    if (c.eax != 0) {  // 002708A4 jz 0x002708F0
        c.xmm[7] = c.xmm[0];  // 002708A6 movaps xmm7, xmm0
        c.xmm[7].f[0] = c.xmm[7].f[0] - F(c.ebx + 0x1A8u);  // 002708A9 subss xmm7, [ebx+0x1A8]
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 002708B1 mulss xmm7, xmm4
        c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 002708B5 addss xmm7, xmm1
        c.xmm[1] = c.xmm[0];  // 002708B9 movaps xmm1, xmm0
        W32(c.esp + 0x54u, c.xmm[7].u[0]);  // 002708BC movss [esp+0x54], xmm7
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx + 0x1A8u);  // 002708C2 subss xmm1, [ebx+0x1A8]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 002708CA mulss xmm1, xmm5
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002708CE addss xmm1, xmm2
        W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 002708D2 movss [esp+0x58], xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x1A8u);  // 002708D8 subss xmm0, [ebx+0x1A8]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002708E0 mulss xmm0, xmm6
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002708E4 addss xmm0, xmm3
        W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 002708E8 movss [esp+0x5C], xmm0
        goto loc_00270902;  // 002708EE jmp 0x00270902
    }
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 002708F0 movss [esp+0x54], xmm1
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 002708F6 movss [esp+0x58], xmm2
    W32(c.esp + 0x5Cu, c.xmm[3].u[0]);  // 002708FC movss [esp+0x5C], xmm3
loc_00270902:
    c.ecx = R32(c.esp + 0x6Cu);  // 00270902 mov ecx, [esp+0x6C]
    c.eax = R32(c.ecx + 0x94u);  // 00270906 mov eax, [ecx+0x94]
    if (c.eax == 0) {  // 0027090E jnz 0x0027096C
        c.edx = R32(c.esi + 0x5B8u);  // 00270910 mov edx, [esi+0x5B8]
        c.eax = R32(0x8FEFF0u);  // 00270916 mov eax, [0x008FEFF0]
        Push(c, 0x0u);  // 0027091B push 0x00
        Push(c, c.edi);  // 0027091D push edi
        Push(c, c.edx);  // 0027091E push edx
        Push(c, c.eax);  // 0027091F push eax
        Push(c, c.edi);  // 00270920 push edi
        c.eax = c.esp + 0x44u;  // 00270921 lea eax, [esp+0x44]
        CallAt(c, 0x002704C0, 0x0027092A);  // 00270925 call 0x002704C0
        Push(c, 0x0u);  // 0027092A push 0x00
        Push(c, 0xA4u);  // 0027092C push 0xA4
        c.eax = c.edi;  // 00270931 mov eax, edi
        c.ecx = c.edi;  // 00270933 mov ecx, edi
        CallAt(c, 0x002893B0, 0x0027093A);  // 00270935 call 0x002893B0
        c.xmm[0].f[0] = float(int32_t(R32(c.esi + 0x5DCu)));  // 0027093A cvtsi2ss xmm0, [esi+0x5DC]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x84Cu));  // 00270942 mulss xmm0, [esi+0x84C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 0027094A mulss xmm0, [0x0083EB4C]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0x198u));  // 00270952 addss xmm0, [ebx+0x198]
        c.esp = c.esp + 0x1Cu;  // 0027095A add esp, 0x1C
        W32(c.ebx + 0x198u, c.xmm[0].u[0]);  // 0027095D movss [ebx+0x198], xmm0
        c.edi = Pop(c);  // 00270965 pop edi
        c.esi = Pop(c);  // 00270966 pop esi
        c.ebx = Pop(c);  // 00270967 pop ebx
        c.esp = c.ebp;  // 00270968 mov esp, ebp
        c.ebp = Pop(c);  // 0027096A pop ebp
        return Ret(c);  // 0027096B ret
    }
    Push(c, 0x1u);  // 0027096C push 0x01
    Push(c, 0x41200000u);  // 0027096E push 0x41200000
    Push(c, 0x0u);  // 00270973 push 0x00
    c.esi = c.esp + 0x3Cu;  // 00270975 lea esi, [esp+0x3C]
    c.eax = c.edi;  // 00270979 mov eax, edi
    CallAt(c, 0x00269A30, 0x00270980);  // 0027097B call 0x00269A30
    c.esp = c.esp + 0xCu;  // 00270980 add esp, 0x0C
    c.edi = Pop(c);  // 00270983 pop edi
    c.esi = Pop(c);  // 00270984 pop esi
    c.ebx = Pop(c);  // 00270985 pop ebx
    c.esp = c.ebp;  // 00270986 mov esp, ebp
    c.ebp = Pop(c);  // 00270988 pop ebp
    return Ret(c);  // 00270989 ret
}
}  // namespace decomp

DECOMP_FUNC(0026E1B0) { decomp::Vehicle_ThinkInit(ctx); }
DECOMP_FUNC(0026E450) { decomp::G_MoverTeam(ctx); }
DECOMP_FUNC(0026E810) { decomp::G_SimulateGrenadePath(ctx); }
DECOMP_FUNC(0026EAB0) { decomp::Turret_UpdateTargetInRange(ctx); }
DECOMP_FUNC(0026ECF0) { decomp::G_BounceItem(ctx); }
DECOMP_FUNC(00270560) { decomp::Vehicle_FireTurretWeapon(ctx); }

// ---- a3 large ----
// Agent 3, the large functions of 0x1E0000 and above (300+ instructions), one at a time.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked in play and with hand-written cases (tools/decomp/tests/a3_large.h) and the branch search (autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// G_ExplodeMissile (0026C010): cdecl, the missile entity: its explosion. The attacker is its owner (+0x2B0, a handle
// checked against the entity table at 0x97A968), or the owner's driver (+0x1A0) when the owner is a vehicle (type 10).
// Stuck to an entity (+0x378 with a model, flag 1 of +0xD4), its position comes from the parent's tag (the name
// 0x831E14 registered once into 0x98F20C, 0x292FE0; the tag matrix 0x2E3780) and it is attached again (G_EntAttach, the
// def's model +0x57C); else its position is its trajectory at the level time (0x2D62C0) and the trajectory stops. Then
// 0x1FD260, the entity becomes an event entity (flags of +0x10, +0xD4, +0x2A4), a capsule trace down (0x2E9AF0) gives
// the surface's normal, turned into the nearest of the 0xA2 byte directions (0x8D52E0) for the explosion event 0xBA
// (G_AddEvent 0x2A80B0); +5 from the weapon def's +0x73C (the def of weapon +3 in 0x95F4D8), the surface (+2) 0x14 in
// water (0x2E01A0) or the trace's surface type; the origin snapped to whole units; with splash damage (+0x35C) a trace
// up and the radius damage (G_RadiusDamage 0x268E60); and the entity linked (SV_LinkEntity 0x2D7FE0).
void G_ExplodeMissile(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0026C010 push ebp
    c.ebp = c.esp;  // 0026C011 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0026C013 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xC4u;  // 0026C016 sub esp, 0xC4
    Push(c, c.ebx);  // 0026C01C push ebx
    Push(c, c.esi);  // 0026C01D push esi
    c.esi = R32(c.ebp + 0x8u);  // 0026C01E mov esi, [ebp+0x08]
    c.ecx = R32(c.esi + 0x2B0u);  // 0026C021 mov ecx, [esi+0x2B0]
    c.ebx = 0u;  // 0026C027 xor ebx, ebx
    c.eax = c.ecx;  // 0026C029 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0026C02B and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 0026C035 push edi
    W32(c.esp + 0x80u, c.ebx);  // 0026C036 mov [esp+0x80], ebx
    W32(c.esp + 0x84u, c.ebx);  // 0026C03D mov [esp+0x84], ebx
    W32(c.esp + 0xCu, c.ebx);  // 0026C044 mov [esp+0x0C], ebx
    if (int32_t(ua) >= int32_t(ub)) goto loc_0026C084;  // 0026C048 jnl 0x0026C084
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0026C04A mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0026C051 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0026C084;  // 0026C056 jnz 0x0026C084
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0026C058 mov eax, [eax*8+0x97A968]
    if (c.eax == c.ebx) goto loc_0026C084;  // 0026C061 jz 0x0026C084
    ua = uint32_t(R8(c.eax)); ub = 0xAu;
    W32(c.esp + 0xCu, c.eax);  // 0026C066 mov [esp+0x0C], eax
    if (ua != ub) goto loc_0026C084;  // 0026C06A jnz 0x0026C084
    c.ecx = R32(c.eax + 0x1A0u);  // 0026C06C mov ecx, [eax+0x1A0]
    c.eax = c.eax + 0x1A0u;  // 0026C072 add eax, 0x1A0
    if (c.ecx == c.ebx) goto loc_0026C084;  // 0026C079 jz 0x0026C084
    CallAt(c, 0x00013860, 0x0026C080);  // 0026C07B call 0x00013860
    W32(c.esp + 0xCu, c.eax);  // 0026C080 mov [esp+0x0C], eax
loc_0026C084:
    c.eax = uint32_t(R8(c.esi + 0x3u));  // 0026C084 movzx eax, byte ptr [esi+0x03]
    c.ecx = R32(0x95F4D8u);  // 0026C088 mov ecx, [0x0095F4D8]
    c.edi = R32(c.esi + 0x378u);  // 0026C08E mov edi, [esi+0x378]
    ua = c.edi; ub = c.ebx;
    c.edx = R32(c.ecx + c.eax * 4);  // 0026C096 mov edx, [ecx+eax*4]
    W32(c.esp + 0x2Cu, c.edx);  // 0026C099 mov [esp+0x2C], edx
    if (ua == ub) goto loc_0026C153;  // 0026C09D jz 0x0026C153
    if (R32(c.edi + 0x240u) == c.ebx) goto loc_0026C153;  // 0026C0A9 jz 0x0026C153
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0xD4u)));  // 0026C0AF mov cl, byte ptr [esi+0xD4]
    c.eax = 0x1u;  // 0026C0B5 mov eax, 0x01
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) goto loc_0026C153;  // 0026C0BC jz 0x0026C153
    if ((uint32_t(R8(0x98F210u)) & (c.eax & 0xFF)) == 0) {  // 0026C0C8 jnz 0x0026C0E7
        c.ecx = R32(0x98F210u);  // 0026C0CA mov ecx, [0x0098F210]
        c.ecx = c.ecx | c.eax;  // 0026C0D0 or ecx, eax
        c.edx = 0x831E14u;  // 0026C0D2 mov edx, 0x831E14
        W32(0x98F210u, c.ecx);  // 0026C0D7 mov [0x0098F210], ecx
        CallAt(c, 0x00292FE0, 0x0026C0E2);  // 0026C0DD call 0x00292FE0
        W32(0x98F20Cu, c.eax);  // 0026C0E2 mov [0x0098F20C], eax
    }
    c.eax = R32(c.edi + 0x22Cu);  // 0026C0E7 mov eax, [edi+0x22C]
    if (c.eax != c.ebx) {  // 0026C0EF jz 0x0026C115
        c.esi = R32(0x98F20Cu);  // 0026C0F1 mov esi, [0x0098F20C]
        CallAt(c, 0x0023AEA0, 0x0026C0FC);  // 0026C0F7 call 0x0023AEA0
        if (int32_t(c.eax) >= int32_t(c.ebx)) {  // 0026C0FE jl 0x0026C112
            c.ecx = c.esp + 0x90u;  // 0026C100 lea ecx, [esp+0x90]
            Push(c, c.ecx);  // 0026C107 push ecx
            Push(c, c.eax);  // 0026C108 push eax
            Push(c, c.edi);  // 0026C109 push edi
            CallAt(c, 0x002E3780, 0x0026C10F);  // 0026C10A call 0x002E3780
            c.esp = c.esp + 0xCu;  // 0026C10F add esp, 0x0C
        }
        c.esi = R32(c.ebp + 0x8u);  // 0026C112 mov esi, [ebp+0x08]
    }
    c.ecx = c.esp + 0xC0u;  // 0026C115 lea ecx, [esp+0xC0]
    c.eax = c.esi;  // 0026C11C mov eax, esi
    CallAt(c, 0x002B7730, 0x0026C123);  // 0026C11E call 0x002B7730
    c.ecx = R32(c.esi + 0xD4u);  // 0026C123 mov ecx, [esi+0xD4]
    c.edx = R32(c.esp + 0x2Cu);  // 0026C129 mov edx, [esp+0x2C]
    c.ecx = c.ecx & 0xFFFFFFFEu;  // 0026C12D and ecx, 0xFFFFFFFE
    W32(c.esi + 0xD4u, c.ecx);  // 0026C130 mov [esi+0xD4], ecx
    c.eax = R32(c.edx + 0x57Cu);  // 0026C136 mov eax, [edx+0x57C]
    c.ecx = R32(c.esi + 0x378u);  // 0026C13C mov ecx, [esi+0x378]
    Push(c, 0x831E14u);  // 0026C142 push 0x831E14
    Push(c, c.eax);  // 0026C147 push eax
    Push(c, c.ecx);  // 0026C148 push ecx
    CallAt(c, 0x002E9230, 0x0026C14E);  // 0026C149 call 0x002E9230
    c.esp = c.esp + 0xCu;  // 0026C14E add esp, 0x0C
    goto loc_0026C1B7;  // 0026C151 jmp 0x0026C1B7
loc_0026C153:
    c.eax = R32(0x98540Cu);  // 0026C153 mov eax, [0x0098540C]
    c.edi = c.esi + 0x14u;  // 0026C158 lea edi, [esi+0x14]
    c.ecx = c.esp + 0x10u;  // 0026C15B lea ecx, [esp+0x10]
    CallAt(c, 0x002D62C0, 0x0026C164);  // 0026C15F call 0x002D62C0
    c.xmm[0] = X86Xmm{};  // 0026C164 xorps xmm0, xmm0
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 0026C167 movss xmm1, dword ptr [esp+0x10]
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 0026C16D movss xmm2, dword ptr [esp+0x14]
    LoadSS(c, 3, R32(c.esp + 0x18u));  // 0026C173 movss xmm3, dword ptr [esp+0x18]
    W32(c.esi + 0x20u, c.xmm[1].u[0]);  // 0026C179 movss [esi+0x20], xmm1
    W32(c.esi + 0x24u, c.xmm[2].u[0]);  // 0026C17E movss [esi+0x24], xmm2
    W32(c.esi + 0x28u, c.xmm[3].u[0]);  // 0026C183 movss [esi+0x28], xmm3
    W32(c.edi, c.ebx);  // 0026C188 mov [edi], ebx
    W32(c.esi + 0x18u, c.ebx);  // 0026C18A mov [esi+0x18], ebx
    W32(c.esi + 0x1Cu, c.ebx);  // 0026C18D mov [esi+0x1C], ebx
    W32(c.esi + 0x34u, c.xmm[0].u[0]);  // 0026C190 movss [esi+0x34], xmm0
    W32(c.esi + 0x30u, c.xmm[0].u[0]);  // 0026C195 movss [esi+0x30], xmm0
    W32(c.esi + 0x2Cu, c.xmm[0].u[0]);  // 0026C19A movss [esi+0x2C], xmm0
    W32(c.esi + 0x140u, c.xmm[1].u[0]);  // 0026C19F movss [esi+0x140], xmm1
    W32(c.esi + 0x144u, c.xmm[2].u[0]);  // 0026C1A7 movss [esi+0x144], xmm2
    W32(c.esi + 0x148u, c.xmm[3].u[0]);  // 0026C1AF movss [esi+0x148], xmm3
loc_0026C1B7:
    c.edi = c.esi;  // 0026C1B7 mov edi, esi
    CallAt(c, 0x001FD260, 0x0026C1BE);  // 0026C1B9 call 0x001FD260
    c.edi = R32(c.esi + 0x2A4u);  // 0026C1BE mov edi, [esi+0x2A4]
    c.edx = R32(c.esi + 0xD4u);  // 0026C1C4 mov edx, [esi+0xD4]
    LoadSS(c, 0, R32(c.esi + 0x140u));  // 0026C1CA movss xmm0, dword ptr [esi+0x140]
    Push(c, 0x0u);  // 0026C1D2 push 0x00
    W8(c.esi, uint8_t((c.ebx & 0xFF)));  // 0026C1D4 mov byte ptr [esi], bl
    c.ebx = R32(c.esi + 0x10u);  // 0026C1D6 mov ebx, [esi+0x10]
    Push(c, 0x0u);  // 0026C1D9 push 0x00
    Push(c, 0x0u);  // 0026C1DB push 0x00
    c.edx = c.edx | 0x20u;  // 0026C1DD or edx, 0x20
    W32(c.esi + 0xD4u, c.edx);  // 0026C1E0 mov [esi+0xD4], edx
    Push(c, 0x0u);  // 0026C1E6 push 0x00
    c.ebx = c.ebx | 0x80u;  // 0026C1E8 or ebx, 0x80
    W32(c.esi + 0x10u, c.ebx);  // 0026C1EE mov [esi+0x10], ebx
    c.edi = c.edi | 0x400u;  // 0026C1F1 or edi, 0x400
    W32(c.esi + 0x2A4u, c.edi);  // 0026C1F7 mov [esi+0x2A4], edi
    c.eax = R32(0x82E290u);  // 0026C1FD mov eax, [0x0082E290]
    c.edx = R32(0x82E298u);  // 0026C202 mov edx, [0x0082E298]
    c.ecx = R32(0x82E294u);  // 0026C208 mov ecx, [0x0082E294]
    c.ebx = R32(0x82E29Cu);  // 0026C20E mov ebx, [0x0082E29C]
    Push(c, 0x0u);  // 0026C214 push 0x00
    Push(c, 0x11u);  // 0026C216 push 0x11
    W32(c.esp + 0x48u, c.eax);  // 0026C218 mov [esp+0x48], eax
    W32(c.esp + 0x58u, c.eax);  // 0026C21C mov [esp+0x58], eax
    c.eax = R32(c.esi + 0x224u);  // 0026C220 mov eax, [esi+0x224]
    Push(c, c.eax);  // 0026C226 push eax
    W32(c.esp + 0x54u, c.edx);  // 0026C227 mov [esp+0x54], edx
    W32(c.esp + 0x64u, c.edx);  // 0026C22B mov [esp+0x64], edx
    c.edx = c.esp + 0x2Cu;  // 0026C22F lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0026C233 push edx
    c.edi = c.esi + 0x140u;  // 0026C234 lea edi, [esi+0x140]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0026C23A movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esi + 0x144u));  // 0026C240 movss xmm0, dword ptr [esi+0x144]
    c.eax = c.esp + 0x50u;  // 0026C248 lea eax, [esp+0x50]
    W32(c.esp + 0x54u, c.ecx);  // 0026C24C mov [esp+0x54], ecx
    W32(c.esp + 0x64u, c.ecx);  // 0026C250 mov [esp+0x64], ecx
    Push(c, c.eax);  // 0026C254 push eax
    c.ecx = c.esp + 0x64u;  // 0026C255 lea ecx, [esp+0x64]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0026C259 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.esi + 0x148u));  // 0026C25F movss xmm0, dword ptr [esi+0x148]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBB8u);  // 0026C267 subss xmm0, [0x0083EBB8]
    Push(c, c.ecx);  // 0026C26F push ecx
    c.edx = c.esp + 0x78u;  // 0026C270 lea edx, [esp+0x78]
    W32(c.esp + 0x64u, c.ebx);  // 0026C274 mov [esp+0x64], ebx
    W32(c.esp + 0x74u, c.ebx);  // 0026C278 mov [esp+0x74], ebx
    Push(c, c.edx);  // 0026C27C push edx
    c.ebx = c.edi;  // 0026C27D mov ebx, edi
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0026C27F movss [esp+0x44], xmm0
    CallAt(c, 0x002E9AF0, 0x0026C28A);  // 0026C285 call 0x002E9AF0
    c.xmm[1] = X86Xmm{};  // 0026C28A xorps xmm1, xmm1
    LoadSS(c, 2, R32(c.esp + 0x94u));  // 0026C28D movss xmm2, dword ptr [esp+0x94]
    LoadSS(c, 3, R32(c.esp + 0x8Cu));  // 0026C296 movss xmm3, dword ptr [esp+0x8C]
    LoadSS(c, 4, R32(c.esp + 0x90u));  // 0026C29F movss xmm4, dword ptr [esp+0x90]
    c.esp = c.esp + 0x2Cu;  // 0026C2A8 add esp, 0x2C
    c.ebx = 0u;  // 0026C2AB xor ebx, ebx
    SetLow8(c.edx, 0u);  // 0026C2AD xor dl, dl
    SetLow8(c.eax, 0u);  // 0026C2AF xor al, al
    c.ecx = 0x8D52E0u;  // 0026C2B1 mov ecx, 0x8D52E0
    goto loc_0026C2C0;  // 0026C2B6 jmp 0x0026C2C0
loc_0026C2C0:
    LoadSS(c, 0, R32(c.ecx - 0x4u));  // 0026C2C0 movss xmm0, dword ptr [ecx-0x04]
    LoadSS(c, 5, R32(c.ecx - 0x8u));  // 0026C2C5 movss xmm5, dword ptr [ecx-0x08]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 0026C2CA mulss xmm5, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0026C2CE mulss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 0026C2D2 addss xmm0, xmm5
    c.xmm[5] = c.xmm[2];  // 0026C2D6 movaps xmm5, xmm2
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.ecx));  // 0026C2D9 mulss xmm5, [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 0026C2DD addss xmm0, xmm5
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 0026C2E4 jbe 0x0026C2EB
        c.xmm[1] = c.xmm[0];  // 0026C2E6 movaps xmm1, xmm0
        SetLow8(c.edx, (c.eax & 0xFF));  // 0026C2E9 mov dl, al
    }
    SetLow8(c.eax, (c.eax & 0xFF) + 1u);  // 0026C2EB inc al
    c.ecx = c.ecx + 0xCu;  // 0026C2ED add ecx, 0x0C
    if ((c.eax & 0xFF) < 0xA2u) goto loc_0026C2C0;  // 0026C2F2 jb 0x0026C2C0
    c.eax = (c.edx & 0xFF);  // 0026C2F4 movzx eax, dl
    Push(c, c.eax);  // 0026C2F7 push eax
    Push(c, 0xBAu);  // 0026C2F8 push 0xBA
    c.eax = c.esi;  // 0026C2FD mov eax, esi
    CallAt(c, 0x002A80B0, 0x0026C304);  // 0026C2FF call 0x002A80B0
    c.ecx = R32(c.esp + 0x34u);  // 0026C304 mov ecx, [esp+0x34]
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x73Cu)));  // 0026C308 mov dl, byte ptr [ecx+0x73C]
    c.esp = c.esp + 0x8u;  // 0026C30E add esp, 0x08
    Push(c, 0x20u);  // 0026C311 push 0x20
    Push(c, c.ecx);  // 0026C313 push ecx
    c.eax = c.esp;  // 0026C314 mov eax, esp
    W8(c.esi + 0x5u, uint8_t((c.edx & 0xFF)));  // 0026C316 mov byte ptr [esi+0x05], dl
    Push(c, c.edi);  // 0026C319 push edi
    W32(c.eax, c.ebx);  // 0026C31A mov [eax], ebx
    CallAt(c, 0x002E01A0, 0x0026C321);  // 0026C31C call 0x002E01A0
    c.esp = c.esp + 0xCu;  // 0026C321 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0026C326 jz 0x0026C32E
        W8(c.esi + 0x2u, uint8_t(0x14u));  // 0026C328 mov byte ptr [esi+0x02], 0x14
        goto loc_0026C33A;  // 0026C32C jmp 0x0026C33A
    }
    c.eax = R32(c.esp + 0x74u);  // 0026C32E mov eax, [esp+0x74]
    c.eax = uint32_t(int32_t(c.eax) >> 20u);  // 0026C332 sar eax, 0x14
    SetLow8(c.eax, (c.eax & 0xFF) & 0x1Fu);  // 0026C335 and al, 0x1F
    W8(c.esi + 0x2u, uint8_t((c.eax & 0xFF)));  // 0026C337 mov byte ptr [esi+0x02], al
loc_0026C33A:
    c.ecx = R32(c.esi + 0x1A4u);  // 0026C33A mov ecx, [esi+0x1A4]
    c.edx = uint32_t(sse_cvtt(F(c.esp + 0x54u)));  // 0026C340 cvttss2si edx, [esp+0x54]
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x58u)));  // 0026C346 cvttss2si eax, [esp+0x58]
    c.xmm[3] = X86Xmm{};  // 0026C34C xorps xmm3, xmm3
    c.ecx = c.ecx | 0x1u;  // 0026C34F or ecx, 0x01
    W32(c.esi + 0x1A4u, c.ecx);  // 0026C352 mov [esi+0x1A4], ecx
    c.ecx = uint32_t(sse_cvtt(F(c.esp + 0x50u)));  // 0026C358 cvttss2si ecx, [esp+0x50]
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0026C35E cvtsi2ss xmm0, ecx
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 0026C362 cvtsi2ss xmm2, eax
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 0026C366 cvtsi2ss xmm1, edx
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 0026C36A movss [esi+0x20], xmm0
    W32(c.esi + 0x24u, c.xmm[1].u[0]);  // 0026C36F movss [esi+0x24], xmm1
    W32(c.esi + 0x28u, c.xmm[2].u[0]);  // 0026C374 movss [esi+0x28], xmm2
    W32(c.esi + 0x14u, c.ebx);  // 0026C379 mov [esi+0x14], ebx
    W32(c.esi + 0x18u, c.ebx);  // 0026C37C mov [esi+0x18], ebx
    W32(c.esi + 0x1Cu, c.ebx);  // 0026C37F mov [esi+0x1C], ebx
    W32(c.esi + 0x34u, c.xmm[3].u[0]);  // 0026C382 movss [esi+0x34], xmm3
    W32(c.esi + 0x30u, c.xmm[3].u[0]);  // 0026C387 movss [esi+0x30], xmm3
    W32(c.esi + 0x2Cu, c.xmm[3].u[0]);  // 0026C38C movss [esi+0x2C], xmm3
    W32(c.edi, c.xmm[0].u[0]);  // 0026C391 movss [edi], xmm0
    W32(c.esi + 0x144u, c.xmm[1].u[0]);  // 0026C395 movss [esi+0x144], xmm1
    W32(c.esi + 0x148u, c.xmm[2].u[0]);  // 0026C39D movss [esi+0x148], xmm2
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0026C3A5 movss [esp+0x50], xmm0
    c.edx = R32(c.esp + 0x50u);  // 0026C3AB mov edx, [esp+0x50]
    c.ecx = c.esi + 0x60u;  // 0026C3AF lea ecx, [esi+0x60]
    W32(c.ecx, c.edx);  // 0026C3B2 mov [ecx], edx
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 0026C3B4 movss [esp+0x54], xmm1
    c.eax = R32(c.esp + 0x54u);  // 0026C3BA mov eax, [esp+0x54]
    W32(c.ecx + 0x4u, c.eax);  // 0026C3BE mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x5Cu);  // 0026C3C1 mov eax, [esp+0x5C]
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 0026C3C5 movss [esp+0x58], xmm2
    c.edx = R32(c.esp + 0x58u);  // 0026C3CB mov edx, [esp+0x58]
    W32(c.ecx + 0x8u, c.edx);  // 0026C3CF mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 0026C3D2 mov [ecx+0x0C], eax
    if (R32(c.esi + 0x35Cu) != c.ebx) {  // 0026C3DB jz 0x0026C4C1
        c.ebx = R32(0x82E29Cu);  // 0026C3E1 mov ebx, [0x0082E29C]
        Push(c, 0x0u);  // 0026C3E7 push 0x00
        Push(c, 0x0u);  // 0026C3E9 push 0x00
        c.ecx = c.edi;  // 0026C3EB mov ecx, edi
        c.edx = R32(c.ecx);  // 0026C3ED mov edx, [ecx]
        c.eax = R32(c.ecx + 0x4u);  // 0026C3EF mov eax, [ecx+0x04]
        Push(c, 0x0u);  // 0026C3F2 push 0x00
        W32(c.esp + 0x3Cu, c.edx);  // 0026C3F4 mov [esp+0x3C], edx
        c.edx = R32(c.ecx + 0x8u);  // 0026C3F8 mov edx, [ecx+0x08]
        W32(c.esp + 0x40u, c.eax);  // 0026C3FB mov [esp+0x40], eax
        c.eax = R32(c.ecx + 0xCu);  // 0026C3FF mov eax, [ecx+0x0C]
        c.ecx = R32(0x82E294u);  // 0026C402 mov ecx, [0x0082E294]
        Push(c, 0x0u);  // 0026C408 push 0x00
        W32(c.esp + 0x4Cu, c.eax);  // 0026C40A mov [esp+0x4C], eax
        c.eax = R32(0x82E290u);  // 0026C40E mov eax, [0x0082E290]
        Push(c, 0x0u);  // 0026C413 push 0x00
        W32(c.esp + 0x4Cu, c.edx);  // 0026C415 mov [esp+0x4C], edx
        c.edx = R32(0x82E298u);  // 0026C419 mov edx, [0x0082E298]
        LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0026C41F movss xmm0, dword ptr [esp+0x4C]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB98u));  // 0026C425 addss xmm0, [0x0083EB98]
        Push(c, 0x11u);  // 0026C42D push 0x11
        W32(c.esp + 0x58u, c.eax);  // 0026C42F mov [esp+0x58], eax
        W32(c.esp + 0x28u, c.eax);  // 0026C433 mov [esp+0x28], eax
        c.eax = R32(c.esi + 0x224u);  // 0026C437 mov eax, [esi+0x224]
        Push(c, c.eax);  // 0026C43D push eax
        W32(c.esp + 0x60u, c.ecx);  // 0026C43E mov [esp+0x60], ecx
        W32(c.esp + 0x30u, c.ecx);  // 0026C442 mov [esp+0x30], ecx
        c.ecx = c.esp + 0x4Cu;  // 0026C446 lea ecx, [esp+0x4C]
        Push(c, c.ecx);  // 0026C44A push ecx
        W32(c.esp + 0x68u, c.edx);  // 0026C44B mov [esp+0x68], edx
        W32(c.esp + 0x38u, c.edx);  // 0026C44F mov [esp+0x38], edx
        c.edx = c.esp + 0x60u;  // 0026C453 lea edx, [esp+0x60]
        Push(c, c.edx);  // 0026C457 push edx
        c.eax = c.esp + 0x34u;  // 0026C458 lea eax, [esp+0x34]
        Push(c, c.eax);  // 0026C45C push eax
        c.ecx = c.esp + 0x78u;  // 0026C45D lea ecx, [esp+0x78]
        W32(c.esp + 0x74u, c.ebx);  // 0026C461 mov [esp+0x74], ebx
        W32(c.esp + 0x44u, c.ebx);  // 0026C465 mov [esp+0x44], ebx
        Push(c, c.ecx);  // 0026C469 push ecx
        c.ebx = c.edi;  // 0026C46A mov ebx, edi
        W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0026C46C movss [esp+0x64], xmm0
        CallAt(c, 0x002E9AF0, 0x0026C477);  // 0026C472 call 0x002E9AF0
        c.edx = R32(c.esi + 0x36Cu);  // 0026C477 mov edx, [esi+0x36C]
        c.xmm[0].f[0] = float(int32_t(R32(c.esi + 0x364u)));  // 0026C47D cvtsi2ss xmm0, [esi+0x364]
        c.eax = R32(c.esp + 0x38u);  // 0026C485 mov eax, [esp+0x38]
        c.esp = c.esp + 0x2Cu;  // 0026C489 add esp, 0x2C
        Push(c, c.edx);  // 0026C48C push edx
        Push(c, c.esi);  // 0026C48D push esi
        c.esp = c.esp - 0xCu;  // 0026C48E sub esp, 0x0C
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0026C491 movss [esp+0x08], xmm0
        c.xmm[0].f[0] = float(int32_t(R32(c.esi + 0x360u)));  // 0026C497 cvtsi2ss xmm0, [esi+0x360]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0026C49F movss [esp+0x04], xmm0
        c.xmm[0].f[0] = float(int32_t(R32(c.esi + 0x35Cu)));  // 0026C4A5 cvtsi2ss xmm0, [esi+0x35C]
        W32(c.esp, c.xmm[0].u[0]);  // 0026C4AD movss [esp], xmm0
        Push(c, c.eax);  // 0026C4B2 push eax
        c.ecx = c.esp + 0x68u;  // 0026C4B3 lea ecx, [esp+0x68]
        Push(c, c.esi);  // 0026C4B7 push esi
        Push(c, c.ecx);  // 0026C4B8 push ecx
        CallAt(c, 0x00268E60, 0x0026C4BE);  // 0026C4B9 call 0x00268E60
        c.esp = c.esp + 0x20u;  // 0026C4BE add esp, 0x20
    }
    c.edi = c.esi;  // 0026C4C1 mov edi, esi
    CallAt(c, 0x002D7FE0, 0x0026C4C8);  // 0026C4C3 call 0x002D7FE0
    c.edi = Pop(c);  // 0026C4C8 pop edi
    c.esi = Pop(c);  // 0026C4C9 pop esi
    c.ebx = Pop(c);  // 0026C4CA pop ebx
    c.esp = c.ebp;  // 0026C4CB mov esp, ebp
    c.ebp = Pop(c);  // 0026C4CD pop ebp
    return Ret(c);  // 0026C4CE ret
}
}  // namespace decomp

DECOMP_FUNC(0026C010) { decomp::G_ExplodeMissile(ctx); }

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
inline uint32_t LahfOf_a3r10(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity_a3r10(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return (v & 1) == 0;
}
}  // namespace

// Use_BinaryMover (00270990): handles a use of a binary mover
void Use_BinaryMover(X86Context& c) {
    uint32_t jt = 0;
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00270990 sub esp, 0x08
    Push(c, c.ebx);  // 00270993 push ebx
    Push(c, c.ebp);  // 00270994 push ebp
    Push(c, c.esi);  // 00270995 push esi
    c.esi = R32(c.esp + 0x18u);  // 00270996 mov esi, [esp+0x18]
    Push(c, c.edi);  // 0027099A push edi
    c.ecx = 0x100u;  // 0027099B mov ecx, 0x100
loc_002709A0:
    c.eax = R32(c.esi + 0x2A4u);  // 002709A0 mov eax, [esi+0x2A4]
    c.ebx = 0u;  // 002709A6 xor ebx, ebx
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x10u, c.ebx);  // 002709AA mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 002709AE mov [esp+0x14], ebx
    if ((ua & ub) != 0) {  // 002709B2 jz 0x002709BC
        W32(c.esp + 0x10u, 0x1u);  // 002709B4 mov dword ptr [esp+0x10], 0x01
    }
    if ((((c.eax >> 8) & 0xFF) & 0x8u) != 0) {  // 002709BF jz 0x002709C5
        W32(c.esp + 0x10u, c.ebx);  // 002709C1 mov [esp+0x10], ebx
    }
    c.edi = R32(0x98540Cu);  // 002709C5 mov edi, [0x0098540C]
    if (int32_t(c.edi) <= int32_t(0xFA0u)) {  // 002709D1 jnle 0x002709DB
        W32(c.esp + 0x14u, 0x1u);  // 002709D3 mov dword ptr [esp+0x14], 0x01
    }
    if (((c.eax & 0xFF) & 0x10u) != 0) {  // 002709DD jz 0x002709F9
        if (R32(c.esp + 0x10u) != c.ebx) {  // 002709E3 jz 0x002709F1
            c.eax = R32(c.esi + 0x380u);  // 002709E5 mov eax, [esi+0x380]
            W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) | c.ecx);  // 002709EB or [eax+0x2A4], ecx
        }
        c.esi = R32(c.esi + 0x380u);  // 002709F1 mov esi, [esi+0x380]
        goto loc_002709A0;  // 002709F7 jmp 0x002709A0
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x298u)));  // 002709F9 mov al, byte ptr [esi+0x298]
    ua = (c.eax & 0xFF); ub = (c.ebx & 0xFF);
    c.ebp = R32(c.esp + 0x24u);  // 00270A01 mov ebp, [esp+0x24]
    W8(c.esp + 0x1Cu, uint8_t((c.eax & 0xFF)));  // 00270A05 mov byte ptr [esp+0x1C], al
    if (ua != ub) {  // 00270A09 jz 0x00270A0F
        if ((c.eax & 0xFF) != 0x7u) goto loc_00270A72;  // 00270A0D jnz 0x00270A72
    }
    Push(c, c.ebp);  // 00270A0F push ebp
    c.ebx = c.esi;  // 00270A10 mov ebx, esi
    CallAt(c, 0x00254800, 0x00270A17);  // 00270A12 call 0x00254800
    c.esp = c.esp + 0x4u;  // 00270A17 add esp, 0x04
    if (c.eax == 0) goto loc_00270A6C;  // 00270A1C jz 0x00270A6C
    c.ebx = c.edi + 0x32u;  // 00270A1E lea ebx, [edi+0x32]
    Push(c, 0x9u);  // 00270A21 push 0x09
    c.edi = c.esi;  // 00270A23 mov edi, esi
    CallAt(c, 0x00262B40, 0x00270A2A);  // 00270A25 call 0x00262B40
    c.eax = R32(c.esp + 0x18u);  // 00270A2A mov eax, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 00270A2E add esp, 0x04
    if (c.eax != 0) goto loc_00270A5E;  // 00270A33 jnz 0x00270A5E
    c.eax = R32(c.esp + 0x10u);  // 00270A35 mov eax, [esp+0x10]
    if (c.eax != 0) goto loc_00270A5E;  // 00270A3B jnz 0x00270A5E
    if (c.ebp == 0) goto loc_00270A5E;  // 00270A3F jz 0x00270A5E
    c.eax = R32(c.ebp + 0x244u);  // 00270A41 mov eax, [ebp+0x244]
    if (c.eax == 0) goto loc_00270A5E;  // 00270A49 jz 0x00270A5E
    Push(c, 0x0u);  // 00270A4B push 0x00
    c.eax = c.esi + 0x140u;  // 00270A4D lea eax, [esi+0x140]
    Push(c, c.eax);  // 00270A53 push eax
    Push(c, 0xCu);  // 00270A54 push 0x0C
    Push(c, c.ebp);  // 00270A56 push ebp
    c.eax = 0u;  // 00270A57 xor eax, eax
    CallAt(c, 0x00214A90, 0x00270A5E);  // 00270A59 call 0x00214A90
loc_00270A5E:
    c.eax = R32(c.esi + 0x380u);  // 00270A5E mov eax, [esi+0x380]
    if (c.eax == c.esi) goto loc_00270AA4;  // 00270A66 jz 0x00270AA4
    jt = c.eax;  // 00270A68 test eax, eax
    goto loc_00270A9E;  // 00270A6A jmp 0x00270A9E
loc_00270A6C:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Cu)));  // 00270A6C mov al, byte ptr [esp+0x1C]
    c.ebx = 0u;  // 00270A70 xor ebx, ebx
loc_00270A72:
    ua = (c.eax & 0xFF); ub = (c.ebx & 0xFF);
    W32(c.esi + 0x378u, c.ebp);  // 00270A74 mov [esi+0x378], ebp
    if (ua != ub) goto loc_00270ACB;  // 00270A7A jnz 0x00270ACB
    c.ecx = R32(0x98540Cu);  // 00270A7C mov ecx, [0x0098540C]
    c.ecx = c.ecx + 0x32u;  // 00270A82 add ecx, 0x32
    Push(c, c.ecx);  // 00270A85 push ecx
    Push(c, 0x3u);  // 00270A86 push 0x03
    c.edi = c.esi;  // 00270A88 mov edi, esi
    CallAt(c, 0x00262BA0, 0x00270A8F);  // 00270A8A call 0x00262BA0
    c.eax = R32(c.esi + 0x380u);  // 00270A8F mov eax, [esi+0x380]
    c.esp = c.esp + 0x8u;  // 00270A95 add esp, 0x08
    if (c.eax == c.esi) goto loc_00270AA4;  // 00270A9A jz 0x00270AA4
    jt = c.eax ^ c.ebx;  // 00270A9C cmp eax, ebx (0 when equal)
loc_00270A9E:
    if (jt != 0) goto loc_00270BFA;  // 00270A9E jnz 0x00270BFA (on the cmp or test of either path)
loc_00270AA4:
    c.edi = R32(c.esi + 0x200u);  // 00270AA4 mov edi, [esi+0x200]
    if (c.edi == 0xFFFFFFFFu) goto loc_00270BFA;  // 00270AAD jz 0x00270BFA
    c.edx = R32(c.esi + 0x1FCu);  // 00270AB3 mov edx, [esi+0x1FC]
    Push(c, 0x1u);  // 00270AB9 push 0x01
    CallAt(c, 0x002BAB30, 0x00270AC0);  // 00270ABB call 0x002BAB30
    c.esp = c.esp + 0x4u;  // 00270AC0 add esp, 0x04
    c.edi = Pop(c);  // 00270AC3 pop edi
    c.esi = Pop(c);  // 00270AC4 pop esi
    c.ebp = Pop(c);  // 00270AC5 pop ebp
    c.ebx = Pop(c);  // 00270AC6 pop ebx
    c.esp = c.esp + 0x8u;  // 00270AC7 add esp, 0x08
    return Ret(c);  // 00270ACA ret
loc_00270ACB:
    if ((c.eax & 0xFF) != 0x7u) goto loc_00270B36;  // 00270ACD jnz 0x00270B36
    c.edx = R32(0x98540Cu);  // 00270ACF mov edx, [0x0098540C]
    c.edx = c.edx + 0x32u;  // 00270AD5 add edx, 0x32
    Push(c, c.edx);  // 00270AD8 push edx
    Push(c, 0x9u);  // 00270AD9 push 0x09
    c.edi = c.esi;  // 00270ADB mov edi, esi
    CallAt(c, 0x00262BA0, 0x00270AE2);  // 00270ADD call 0x00262BA0
    c.eax = R32(c.esp + 0x1Cu);  // 00270AE2 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 00270AE6 add esp, 0x08
    if (c.eax != c.ebx) goto loc_00270B11;  // 00270AEB jnz 0x00270B11
    if (R32(c.esp + 0x10u) != c.ebx) goto loc_00270B11;  // 00270AF1 jnz 0x00270B11
    if (c.ebp == c.ebx) goto loc_00270B11;  // 00270AF5 jz 0x00270B11
    if (R32(c.ebp + 0x244u) == c.ebx) goto loc_00270B11;  // 00270AFD jz 0x00270B11
    Push(c, c.ebx);  // 00270AFF push ebx
    c.eax = c.esi + 0x140u;  // 00270B00 lea eax, [esi+0x140]
    Push(c, c.eax);  // 00270B06 push eax
    Push(c, 0xCu);  // 00270B07 push 0x0C
    Push(c, c.ebp);  // 00270B09 push ebp
    c.eax = 0u;  // 00270B0A xor eax, eax
    CallAt(c, 0x00214A90, 0x00270B11);  // 00270B0C call 0x00214A90
loc_00270B11:
    c.eax = R32(c.esi + 0x380u);  // 00270B11 mov eax, [esi+0x380]
    if (c.eax != c.esi) {  // 00270B19 jz 0x00270B23
        if (c.eax != c.ebx) goto loc_00270BFA;  // 00270B1D jnz 0x00270BFA
    }
    c.edi = Pop(c);  // 00270B23 pop edi
    c.eax = c.esi;  // 00270B24 mov eax, esi
    c.esi = Pop(c);  // 00270B26 pop esi
    c.ebp = Pop(c);  // 00270B27 pop ebp
    c.ecx = 0x1u;  // 00270B28 mov ecx, 0x01
    c.ebx = Pop(c);  // 00270B2D pop ebx
    c.esp = c.esp + 0x8u;  // 00270B2E add esp, 0x08
    goto loc_002BFFB0;  // 00270B31 jmp 0x002BFFB0
loc_00270B36:
    if ((c.eax & 0xFF) == 0x1u) {  // 00270B38 jnz 0x00270B8D
        SetLow8(c.eax, uint32_t(R8(c.esi + 0x2A4u)));  // 00270B3A mov al, byte ptr [esi+0x2A4]
        if (int8_t((c.eax & 0xFF)) < 0) {  // 00270B42 jns 0x00270B5B
            c.ecx = R32(0x98540Cu);  // 00270B44 mov ecx, [0x0098540C]
            c.edi = Pop(c);  // 00270B4A pop edi
            c.ecx = c.ecx + 0x32u;  // 00270B4B add ecx, 0x32
            W32(c.esi + 0x328u, c.ecx);  // 00270B4E mov [esi+0x328], ecx
            c.esi = Pop(c);  // 00270B54 pop esi
            c.ebp = Pop(c);  // 00270B55 pop ebp
            c.ebx = Pop(c);  // 00270B56 pop ebx
            c.esp = c.esp + 0x8u;  // 00270B57 add esp, 0x08
            return Ret(c);  // 00270B5A ret
        }
        LoadSS(c, 0, R32(c.esi + 0x384u));  // 00270B5B movss xmm0, dword ptr [esi+0x384]
        SetHigh8(c.eax, LahfOf_a3r10(c.xmm[0].f[0], F(0x83EC74u)));  // 00270B6A lahf
        if (!EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00270BFA;  // 00270B6E jnp 0x00270BFA
        c.eax = R32(0x98540Cu);  // 00270B74 mov eax, [0x0098540C]
        c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00270B79 cvttss2si edx, xmm0
        c.edi = Pop(c);  // 00270B7D pop edi
        c.edx = c.edx + c.eax;  // 00270B7E add edx, eax
        W32(c.esi + 0x328u, c.edx);  // 00270B80 mov [esi+0x328], edx
        c.esi = Pop(c);  // 00270B86 pop esi
        c.ebp = Pop(c);  // 00270B87 pop ebp
        c.ebx = Pop(c);  // 00270B88 pop ebx
        c.esp = c.esp + 0x8u;  // 00270B89 add esp, 0x08
        return Ret(c);  // 00270B8C ret
    }
    if ((c.eax & 0xFF) == 0x8u) {  // 00270B8F jnz 0x00270BCE
        SetLow8(c.eax, uint32_t(R8(c.esi + 0x2A4u)));  // 00270B91 mov al, byte ptr [esi+0x2A4]
        if (int8_t((c.eax & 0xFF)) < 0) {  // 00270B99 jns 0x00270BB1
            c.eax = R32(0x98540Cu);  // 00270B9B mov eax, [0x0098540C]
            c.edi = Pop(c);  // 00270BA0 pop edi
            c.eax = c.eax + 0x32u;  // 00270BA1 add eax, 0x32
            W32(c.esi + 0x328u, c.eax);  // 00270BA4 mov [esi+0x328], eax
            c.esi = Pop(c);  // 00270BAA pop esi
            c.ebp = Pop(c);  // 00270BAB pop ebp
            c.ebx = Pop(c);  // 00270BAC pop ebx
            c.esp = c.esp + 0x8u;  // 00270BAD add esp, 0x08
            return Ret(c);  // 00270BB0 ret
        }
        c.eax = R32(0x98540Cu);  // 00270BB1 mov eax, [0x0098540C]
        c.ecx = uint32_t(sse_cvtt(F(c.esi + 0x384u)));  // 00270BB6 cvttss2si ecx, [esi+0x384]
        c.edi = Pop(c);  // 00270BBE pop edi
        c.ecx = c.ecx + c.eax;  // 00270BBF add ecx, eax
        W32(c.esi + 0x328u, c.ecx);  // 00270BC1 mov [esi+0x328], ecx
        c.esi = Pop(c);  // 00270BC7 pop esi
        c.ebp = Pop(c);  // 00270BC8 pop ebp
        c.ebx = Pop(c);  // 00270BC9 pop ebx
        c.esp = c.esp + 0x8u;  // 00270BCA add esp, 0x08
        return Ret(c);  // 00270BCD ret
    }
    if ((c.eax & 0xFF) != 0x4u) {  // 00270BD0 jz 0x00270BD6
        if ((c.eax & 0xFF) != 0x3u) goto loc_00270BE8;  // 00270BD4 jnz 0x00270BE8
    }
    Push(c, c.ebx);  // 00270BD6 push ebx
    Push(c, c.esi);  // 00270BD7 push esi
    CallAt(c, 0x00262430, 0x00270BDD);  // 00270BD8 call 0x00262430
    c.esp = c.esp + 0x8u;  // 00270BDD add esp, 0x08
    c.edi = Pop(c);  // 00270BE0 pop edi
    c.esi = Pop(c);  // 00270BE1 pop esi
    c.ebp = Pop(c);  // 00270BE2 pop ebp
    c.ebx = Pop(c);  // 00270BE3 pop ebx
    c.esp = c.esp + 0x8u;  // 00270BE4 add esp, 0x08
    return Ret(c);  // 00270BE7 ret
loc_00270BE8:
    if ((c.eax & 0xFF) != 0xAu) {  // 00270BEA jz 0x00270BF0
        if ((c.eax & 0xFF) != 0x9u) goto loc_00270BFA;  // 00270BEE jnz 0x00270BFA
    }
    Push(c, c.ebx);  // 00270BF0 push ebx
    Push(c, c.esi);  // 00270BF1 push esi
    CallAt(c, 0x00262130, 0x00270BF7);  // 00270BF2 call 0x00262130
    c.esp = c.esp + 0x8u;  // 00270BF7 add esp, 0x08
loc_00270BFA:
    c.edi = Pop(c);  // 00270BFA pop edi
    c.esi = Pop(c);  // 00270BFB pop esi
    c.ebp = Pop(c);  // 00270BFC pop ebp
    c.ebx = Pop(c);  // 00270BFD pop ebx
    c.esp = c.esp + 0x8u;  // 00270BFE add esp, 0x08
    return Ret(c);  // 00270C01 ret
loc_002BFFB0:
    Push(c, c.edi);  // 002BFFB0 push edi
    c.edi = R32(c.eax + 0x200u);  // 002BFFB1 mov edi, [eax+0x200]
    if (c.edi != 0xFFFFFFFFu) {  // 002BFFBA jz 0x002BFFCB
        c.edx = R32(c.eax + 0x1FCu);  // 002BFFBC mov edx, [eax+0x1FC]
        Push(c, c.ecx);  // 002BFFC2 push ecx
        CallAt(c, 0x002BAB30, 0x002BFFC8);  // 002BFFC3 call 0x002BAB30
        c.esp = c.esp + 0x4u;  // 002BFFC8 add esp, 0x04
    }
    c.edi = Pop(c);  // 002BFFCB pop edi
    return Ret(c);  // 002BFFCC ret
}
}  // namespace decomp

DECOMP_FUNC(00270990) { decomp::Use_BinaryMover(ctx); }
