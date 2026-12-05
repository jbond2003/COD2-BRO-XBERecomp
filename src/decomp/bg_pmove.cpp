// Player movement (Pmove), shared by the game and the client's prediction: pm at 0x0092eff4 (+0 the player state,
// +4 the user command: +8 its buttons, +0xa its weapon), pml at 0x0095ff80 (the move's locals: +0x2c/+0x30 the
// ground flags, +0x40 the ground trace, whose +0x24 holds the surface flags), the current weapon def at 0x00960020.
// The view height and stance, the surface events of steps, jumps and landings, the weapon state's legs animations,
// the jump and the move flags set each frame.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {
namespace {

constexpr uint32_t kPm = 0x0092EFF4;            // pm: +0 the player state, +8 the buttons, +0xa the weapon
constexpr uint32_t kSurfaceFlags = 0x0095FFE4;  // pml.groundTrace +0x24: the ground's surface flags
constexpr uint32_t kWeaponDef = 0x00960020;     // the current weapon's def
constexpr uint32_t kWeaponDefs = 0x0095F4D8;    // bg_weaponDefs: the weapon defs' pointers
constexpr uint32_t kStartLegsAnim = 0x002AC7E0; // PM_StartLegsAnim(ecx anim)

uint32_t Pm() { return title_global<uint32_t>(kPm); }
uint32_t Ps() { return at<uint32_t>(Pm(), 0); }

// the ground's surface type (bits 20 to 24 of its flags), 0 when the flags carry 0x2000 (no surface sounds)
uint32_t SurfaceType() {
    const uint32_t flags = title_global<uint32_t>(kSurfaceFlags);
    if (flags & 0x2000) return 0;
    return uint32_t(int32_t(flags) >> 20) & 0x1F;
}

// an event with no parameter into the player state's four event slots (BG_AddPredictableEventToPlayerstate inlined)
void AddEvent(uint32_t ps, uint32_t event) {
    at<uint32_t>(ps, 0xC8 + (at<uint32_t>(ps, 0xC4) & 3) * 4) = event;
    at<uint32_t>(ps, 0xD8 + (at<uint32_t>(ps, 0xC4) & 3) * 4) = 0;
    at<uint32_t>(ps, 0xC4) = at<uint32_t>(ps, 0xC4) + 1;
}

// the legs animation of a weapon held still: 0x17 when aiming down the sights (ps +0x88 above 0x0083ec18), else 0
uint32_t IdleLegsAnim(uint32_t ps) { return at<float>(ps, 0x88) > g(0x0083EC18) ? 0x17 : 0; }

}  // namespace

// how long the view takes to reach a height: 400 ms to the standing height (ps +0x420), to the crouched one (+0x424)
// 400 ms, or 200 with fast set, any other 200 ms
uint32_t PM_ViewHeightLerpTime(uint32_t ps, int32_t height, uint32_t fast) {
    if (height == at<int32_t>(ps, 0x420)) return 0x190;
    if (height == at<int32_t>(ps, 0x424)) return fast ? 0xC8 : 0x190;
    return 0xC8;
}

// the stance of the view height the player is heading for (ps +0xa8): 2 crouched, 1 standing, else 0
uint32_t PM_ViewHeightStance(uint32_t ps) {
    const int32_t target = at<int32_t>(ps, 0xA8);
    if (target == at<int32_t>(ps, 0x424)) return 2;
    return target == at<int32_t>(ps, 0x420) ? 1 : 0;
}

// the footstep scale's stance test, which comes out 1 whatever the stance (the game compares and drops the result)
uint32_t PM_FootstepStanceScale() { return 1; }

// the event of a hard landing on the ground's surface (0x5d plus the surface type)
uint32_t PM_LandEventForSurface() { return SurfaceType() + 0x5D; }

// the run step event of the ground's surface (its type plus 1), 0 with no surface
uint32_t PM_RunStepEventForSurface() {
    const uint32_t type = SurfaceType();
    return type ? type + 1 : 0;
}

// the walk step event of the ground's surface (its type plus 0x18), 0 with no surface
uint32_t PM_WalkStepEventForSurface() {
    const uint32_t type = SurfaceType();
    return type ? type + 0x18 : 0;
}

// a footstep's event on the ground's surface by the move flags: prone (bit 1) +0x2f, 0x10000 +0x46, crouched (0x80)
// +0x18, standing +1 unless ps +0x4c is not 0x0083eafc (then +0x18); 0 with no surface
uint32_t PM_FootstepEventForSurface(uint32_t flags) {
    const uint32_t type = SurfaceType();
    if (!type) return 0;
    if (flags & 1) return type + 0x2F;
    if (flags & 0x10000) return type + 0x46;
    if (flags & 0x80) return type + 0x18;
    if (!(at<float>(Ps(), 0x4C) == g(0x0083EAFC))) return type + 0x18;
    return type + 1;
}

// the jump's event: 0x53 on a ladder (move flag 0x10), else the ground's surface type plus 0x46, 0 with no surface
uint32_t PM_JumpEventForSurface() {
    if (at<uint8_t>(Ps(), 0x2C) & 0x10) return 0x53;
    const uint32_t type = SurfaceType();
    return type ? type + 0x46 : 0;
}

// after a shot fired not fully aimed (ps +0x88 not 1): the weapon's kick per shot (def +0x660 times 0x0083eb8c) added
// to ps +0x4f0, which stops at 0x0083eb8c
void PM_AddFireSpread() {
    const uint32_t ps = Ps();
    if (at<float>(ps, 0x88) == g(0x0083EB20)) return;
    const float limit = g(0x0083EB8C);
    const float add = at<float>(title_global<uint32_t>(kWeaponDef), 0x660) * limit;
    at<float>(ps, 0x4F0) = add + at<float>(ps, 0x4F0);
    if (at<float>(ps, 0x4F0) > limit) at<float>(ps, 0x4F0) = limit;
}

// move flag 0x80 cleared, then set again while the button 0x10 is held, the player is alive (pm_type below 4), not
// prone (flag 1), flag 0x20 is set, not in a vehicle (eFlags 0x100000) and the weapon state is not 5 to 9
void PM_UpdateButtonFlag() {
    const uint32_t pm = Pm();
    uint32_t ps = at<uint32_t>(pm, 0);
    at<uint32_t>(ps, 0x2C) = at<uint32_t>(ps, 0x2C) & 0xFFFFFF7Fu;
    ps = at<uint32_t>(pm, 0);
    if (at<int32_t>(ps, 0x24) >= 4) return;
    if (!(at<uint8_t>(pm, 0x08) & 0x10)) return;
    const uint32_t flags = at<uint32_t>(ps, 0x2C);
    if (flags & 1) return;
    if (!(flags & 0x20)) return;
    if (at<uint32_t>(ps, 0xC0) & 0x100000) return;
    const uint32_t state = at<uint32_t>(ps, 0x84);
    if (state == 5 || state == 7 || state == 9 || state == 8 || state == 6) return;
    at<uint32_t>(ps, 0x2C) = at<uint32_t>(ps, 0x2C) | 0x80;
}

// the weapon state (ps +0x84) back to ready; with a weapon in the command the legs go to the idle animation first
// (only when they are not already in it)
void PM_WeaponReady() {
    const uint32_t pm = Pm();
    if (at<uint8_t>(pm, 0x0A)) {
        const uint32_t ps = at<uint32_t>(pm, 0);
        const uint32_t anim = IdleLegsAnim(ps);
        if ((at<uint32_t>(ps, 0x4EC) & 0xFFFFFDFFu) != anim) CallReg(&X86Context::ecx, anim, kStartLegsAnim, {});
    }
    at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 0;
}

// the legs animation of a reload: aimed (ps +0x88 above 0x0083ed08) 5, or 6 with an empty clip; unaimed (below
// 0x0083eb94) 2, or 3 with an empty clip; between the two none
void PM_StartReloadLegsAnim() {
    const uint32_t ps = Ps();
    const float ads = at<float>(ps, 0x88);
    const auto empty = [ps] {
        const uint32_t def = at<uint32_t>(title_global<uint32_t>(kWeaponDefs), at<uint32_t>(ps, 0x80) * 4);
        return at<int32_t>(ps, 0x280 + at<uint32_t>(def, 0x5A0) * 4) == 0;
    };
    if (ads > g(0x0083ED08)) {
        CallReg(&X86Context::ecx, empty() ? 6 : 5, kStartLegsAnim, {});
    } else if (g(0x0083EB94) > ads) {
        CallReg(&X86Context::ecx, empty() ? 3 : 2, kStartLegsAnim, {});
    }
}

// the end of a weapon state (raise 1, ADS raise 0xc, ADS drop 0xd): back to ready (0), and the legs, unless dead or
// with no weapon in the command, to the idle animation (none when the weapon def +0x94 is 5) with the animation's
// toggle bit 0x200 flipped; 1 when the state was the one asked, else 0
uint32_t PM_FinishWeaponState(uint32_t state) {
    const uint32_t pm = Pm();
    uint32_t ps = at<uint32_t>(pm, 0);
    if (at<uint32_t>(ps, 0x84) != state) return 0;
    at<uint32_t>(ps, 0x84) = 0;
    ps = at<uint32_t>(pm, 0);
    if (at<int32_t>(ps, 0x24) >= 4 || at<uint8_t>(pm, 0x0A) == 0) return 1;
    if (at<int32_t>(title_global<uint32_t>(kWeaponDef), 0x94) == 5) {
        at<uint32_t>(ps, 0x4EC) = 0;
        return 1;
    }
    const uint32_t anim = IdleLegsAnim(ps);
    at<uint32_t>(ps, 0x4EC) = (~at<uint32_t>(ps, 0x4EC) & 0x200) | anim;
    return 1;
}

// the events of the flag at pm +0x121 against 0x0096001c: event 0x92 when the flag is set and 0x0096001c is 0, event
// 0x93 when the flag is clear and 0x0096001c is not
void PM_UpdateFlagEvents() {
    const uint32_t pm = Pm();
    if (title_global<uint32_t>(0x0096001C) == 0) {
        if (at<uint8_t>(pm, 0x121) == 0) return;
        AddEvent(at<uint32_t>(pm, 0), 0x92);
        if (title_global<uint32_t>(0x0096001C) == 0) return;
    }
    if (at<uint8_t>(pm, 0x121) != 0) return;
    AddEvent(at<uint32_t>(pm, 0), 0x93);
}

// with move flag 0x1000000: unless ps +0x3c is set and the weapon (def +0x94) is of type 1, ps +0x3c cleared and
// 0x002531b0 called on the player state, 1; else 0
uint32_t PM_CheckUseFlag() {
    const uint32_t pm = Pm();
    const uint32_t ps = at<uint32_t>(pm, 0);
    if (!(at<uint32_t>(ps, 0x2C) & 0x1000000)) return 0;
    if (at<uint32_t>(ps, 0x3C) != 0) {
        const uint32_t def = at<uint32_t>(title_global<uint32_t>(kWeaponDefs), at<uint32_t>(ps, 0x80) * 4);
        if (at<int32_t>(def, 0x94) == 1) return 0;
    }
    at<uint32_t>(ps, 0x3C) = 0;
    CallEax(0x002531B0, at<uint32_t>(pm, 0), {});
    return 1;
}

// a jump of the given height: off the ground (pml +0x2c/+0x30 and ps +0x60 cleared), the upward speed
// sqrt(2 * height * gravity) (ps +0x48) on the x87, move flags 0x2008, the move timer cleared and the jump's start
// height (ps +0x74) the origin's z
void PM_StartJump(float height) {
    const uint32_t pm = Pm();
    title_global<uint32_t>(0x0095FFB0) = 0;
    title_global<uint32_t>(0x0095FFAC) = 0;
    at<uint32_t>(at<uint32_t>(pm, 0), 0x60) = 0;
    uint32_t ps = at<uint32_t>(pm, 0);
    const double twice = X87(double(height) + double(height));
    const double speed2 = X87(double(at<int32_t>(ps, 0x48)) * twice);
    at<float>(ps, 0x18) = float(X87(std::sqrt(speed2)));
    ps = at<uint32_t>(pm, 0);
    at<uint32_t>(ps, 0x2C) = at<uint32_t>(ps, 0x2C) | 0x2008;
    at<uint32_t>(at<uint32_t>(pm, 0), 0x30) = 0;
    ps = at<uint32_t>(pm, 0);
    at<uint32_t>(ps, 0x74) = at<uint32_t>(ps, 0x08);
}


// the velocity (ps +0x10) pushed toward wishdir: what is missing of wishspeed (by the velocity along wishdir), at most
// accel * frametime (pml +0x24) * wishspeed (at least 0x0083eb90), on the ground divided by ps +0x478
void PM_Accelerate(uint32_t wishdir, float wishspeed, float accel) {
    const uint32_t pm = Pm();
    uint32_t ps = at<uint32_t>(pm, 0);
    const float z = at<float>(ps, 0x18) * at<float>(wishdir, 8);
    const float y = at<float>(ps, 0x14) * at<float>(wishdir, 4);
    const float x = at<float>(wishdir, 0) * at<float>(ps, 0x10);
    const float zy = z + y;
    const float current = zy + x;
    const float add = wishspeed - current;
    if (0.0f >= add) return;
    const float scale = g(0x0083EB90) > wishspeed ? g(0x0083EB90) : wishspeed;
    float speed = g(0x0095FFA4) * scale;
    speed = speed * accel;
    if (speed > add) speed = add;
    if (at<uint32_t>(ps, 0x60)) {
        const float inverse = g(0x0083EB20) / at<float>(ps, 0x478);
        speed = inverse * speed;
    }
    if (speed > add) speed = add;
    const float dx = at<float>(wishdir, 0) * speed;
    at<float>(ps, 0x10) = dx + at<float>(ps, 0x10);
    ps = at<uint32_t>(pm, 0);
    const float dy = speed * at<float>(wishdir, 4);
    at<float>(ps, 0x14) = dy + at<float>(ps, 0x14);
    ps = at<uint32_t>(pm, 0);
    const float dz = at<float>(wishdir, 8) * speed;
    at<float>(ps, 0x18) = dz + at<float>(ps, 0x18);
}

// the velocity (ps +0x10) slowed: below a speed of 1 (its length on the x87, without z when walking) stopped; else
// on the ground (pm +0x121 at most 1, walking, no surface flag 2, no move flag 0x200) by frametime * max(speed,
// 0x0083eb90) * 0x0082e8f8 (that speed scaled by 0x0083066c with move flag 0x100), plus pm +0x121 * frametime * speed
void PM_Friction() {
    const uint32_t pm = Pm();
    const uint32_t ps = at<uint32_t>(pm, 0);
    const uint32_t walking = title_global<uint32_t>(0x0095FFAC);
    const float vx = at<float>(ps, 0x10), vy = at<float>(ps, 0x14);
    const float vz = walking ? 0.0f : at<float>(ps, 0x18);
    const double zz = X87(double(vz) * double(vz));
    const double yy = X87(double(vy) * double(vy));
    const double zy = X87(zz + yy);
    const double xx = X87(double(vx) * double(vx));
    const double length = X87(std::sqrt(X87(zy + xx)));
    if (double(g(0x0083EB20)) > length) {
        at<float>(ps, 0x18) = 0.0f;
        at<float>(ps, 0x14) = 0.0f;
        at<float>(ps, 0x10) = 0.0f;
        return;
    }
    const uint8_t extra = at<uint8_t>(pm, 0x121);
    const float speed = float(length);
    const float frametime = g(0x0095FFA4);
    float drop = 0.0f;
    const uint32_t flags = at<uint32_t>(ps, 0x2C);
    if (extra <= 1 && walking && !(title_global<uint8_t>(0x0095FFE4) & 2) && !(flags & 0x200)) {
        float control = g(0x0083EB90) > speed ? g(0x0083EB90) : speed;
        if (flags & 0x100) control = control * g(0x0083066C);
        drop = frametime * control;
        drop = drop * g(0x0082E8F8);
    }
    if (extra) {
        float more = float(extra) * frametime;
        more = more * speed;
        drop = more + drop;
    }
    float scale = speed - drop;
    if (0.0f > scale) scale = 0.0f;
    scale = scale / speed;
    at<float>(ps, 0x10) = at<float>(ps, 0x10) * scale;
    at<float>(ps, 0x14) = at<float>(ps, 0x14) * scale;
    at<float>(ps, 0x18) = scale * at<float>(ps, 0x18);
}

// a value read off a curve of rows {time, value, height} (12 bytes, ended by time -1) at time t: the height (as a
// float) into out and the value returned, both straight from the row of that time or lerped between the rows around
// it; t 0, or a t past the last row, gives the first row
float PM_EvalLerpCurve(int32_t t, uint32_t table, uint32_t out) {
    uint32_t row = table;
    if (t != 0) {
        // as the game has it: the second row is compared before the end mark is looked for
        uint32_t n = 1;
        for (uint32_t r = table + 0x0C;; r += 0x0C, n++) {
            if (n > 1 && at<int32_t>(r, 0) == -1) break;
            const int32_t time = at<int32_t>(r, 0);
            if (time == t) {
                row = r;
                break;
            }
            if (time > t) {
                const uint32_t prev = table + (n - 1) * 0x0C;
                const int32_t start = at<int32_t>(prev, 0);
                const float frac = float(Wrap(uint32_t(t) - uint32_t(start))) /
                                   float(Wrap(uint32_t(time) - uint32_t(start)));
                const int32_t low = at<int32_t>(prev, 8);
                const float rise = float(Wrap(uint32_t(at<int32_t>(r, 8)) - uint32_t(low))) * frac;
                at<float>(out, 0) = rise + float(low);
                const float step = at<float>(r, 4) - at<float>(prev, 4);
                const float part = step * frac;
                return part + at<float>(prev, 4);
            }
        }
    }
    at<float>(out, 0) = float(at<int32_t>(row, 8));
    return at<float>(row, 4);
}

// the melee strike: the weapon's time at least the def's +0x5ec less +0x5d8, event 0xaa, weapon state 0xb (the
// strike's recovery), and move flag 0x400 when prone
void PM_WeaponMeleeStrike() {
    const uint32_t def = title_global<uint32_t>(kWeaponDef);
    const int32_t time = Wrap(at<uint32_t>(def, 0x5EC) - at<uint32_t>(def, 0x5D8));
    const uint32_t pm = Pm();
    if (at<int32_t>(at<uint32_t>(pm, 0), 0x34) < time) at<int32_t>(at<uint32_t>(pm, 0), 0x34) = time;
    AddEvent(at<uint32_t>(pm, 0), 0xAA);
    at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 0x0B;
    const uint32_t ps = at<uint32_t>(pm, 0);
    if (at<uint8_t>(ps, 0x2C) & 1) at<uint32_t>(ps, 0x2C) = at<uint32_t>(ps, 0x2C) | 0x400;
}

// the melee's states (not for a weapon of def type 1): the wind-up (0xa) strikes, the recovery (0xb) ends in ready
// with the legs to the idle animation; 1 when one of them was handled
uint32_t PM_FinishWeaponMelee() {
    if (at<int32_t>(title_global<uint32_t>(kWeaponDef), 0x94) == 1) return 0;
    const uint32_t pm = Pm();
    const uint32_t ps = at<uint32_t>(pm, 0);
    const uint32_t state = at<uint32_t>(ps, 0x84);
    if (state == 0x0A) {
        PM_WeaponMeleeStrike();
        return 1;
    }
    if (state != 0x0B) return 0;
    if (at<uint8_t>(pm, 0x0A)) {
        const uint32_t anim = IdleLegsAnim(ps);
        if ((at<uint32_t>(ps, 0x4EC) & 0xFFFFFDFFu) != anim) CallReg(&X86Context::ecx, anim, kStartLegsAnim, {});
    }
    at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 0;
    return 1;
}

// with move flag 0x10000: a weapon state other than ready, raising, dropping, firing (3), 4 to 9 and 0xb is ended
// (weapon times cleared, ready, legs to animation 0xa); 0 in states 3 and 0xb, else 1
uint32_t PM_CancelWeaponState() {
    const uint32_t pm = Pm();
    const uint32_t ps = at<uint32_t>(pm, 0);
    const uint32_t state = at<uint32_t>(ps, 0x84);
    if (state == 0 || state == 1 || state == 2 || state == 5 || state == 7 || state == 9 || state == 8 ||
        state == 6 || state == 4)
        return 1;
    if (state == 3 || state == 0x0B) return 0;
    at<uint32_t>(ps, 0x34) = 0;
    at<uint32_t>(at<uint32_t>(pm, 0), 0x38) = 0;
    at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 0;
    if (at<uint8_t>(pm, 0x0A) && (at<uint32_t>(at<uint32_t>(pm, 0), 0x4EC) & 0xFFFFFDFFu) != 0x0A)
        CallReg(&X86Context::ecx, 0x0A, kStartLegsAnim, {});
    return 1;
}
}  // namespace decomp

// the player state in ecx, the height in eax, fast on the stack
DECOMP_FUNC(002AD680) {
    ctx.eax = decomp::PM_ViewHeightLerpTime(ctx.ecx, int32_t(ctx.eax), decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the player state in eax
DECOMP_FUNC(002AD6D0) {
    ctx.eax = decomp::PM_ViewHeightStance(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002B5EA0) {
    ctx.eax = decomp::PM_FootstepStanceScale();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002B5FC0) {
    ctx.eax = decomp::PM_LandEventForSurface();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002B5FE0) {
    ctx.eax = decomp::PM_RunStepEventForSurface();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002B6000) {
    ctx.eax = decomp::PM_WalkStepEventForSurface();
    decomp::ReturnCdecl(ctx);
}

// the move flags in edx
DECOMP_FUNC(002B6020) {
    ctx.eax = decomp::PM_FootstepEventForSurface(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002B6070) {
    ctx.eax = decomp::PM_JumpEventForSurface();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002AC770) {
    decomp::PM_AddFireSpread();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002AD520) {
    decomp::PM_UpdateButtonFlag();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002BC570) {
    decomp::PM_WeaponReady();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C2170) {
    decomp::PM_StartReloadLegsAnim();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002B4A30) {
    ctx.eax = decomp::PM_FinishWeaponState(0x0D);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002B4AB0) {
    ctx.eax = decomp::PM_FinishWeaponState(0x0C);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002B4B30) {
    ctx.eax = decomp::PM_FinishWeaponState(0x01);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002BC8E0) {
    decomp::PM_UpdateFlagEvents();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002D5BA0) {
    ctx.eax = decomp::PM_CheckUseFlag();
    decomp::ReturnCdecl(ctx);
}

// wishdir in ecx, wishspeed and accel on the stack
DECOMP_FUNC(002C2E80) {
    decomp::PM_Accelerate(ctx.ecx, decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C2F60) {
    decomp::PM_Friction();
    decomp::ReturnCdecl(ctx);
}

// t in eax, the table in edi, out in ebx; the value in xmm0
DECOMP_FUNC(002AD5E0) {
    const float value = decomp::PM_EvalLerpCurve(int32_t(ctx.eax), ctx.edi, ctx.ebx);
    ctx.xmm[0] = {};
    ctx.xmm[0].f[0] = value;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002BB9E0) {
    decomp::PM_WeaponMeleeStrike();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C20E0) {
    ctx.eax = decomp::PM_FinishWeaponMelee();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002B4C20) {
    ctx.eax = decomp::PM_CancelWeaponState();
    decomp::ReturnCdecl(ctx);
}

// the height on the stack
DECOMP_FUNC(002BCCC0) {
    decomp::PM_StartJump(decomp::ArgF(ctx, 0));
    decomp::ReturnCdecl(ctx);
}
