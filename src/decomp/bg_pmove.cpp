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
constexpr uint32_t kPmlMsec = 0x0095FFA8;       // pml.msec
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

// the player's ammo in the clip of a weapon (ps +0x280 at the def's clip index +0x5a0)
int32_t ClipAmmo(uint32_t ps, uint32_t weapon) {
    const uint32_t def = at<uint32_t>(title_global<uint32_t>(kWeaponDefs), weapon * 4);
    return at<int32_t>(ps, 0x280 + at<uint32_t>(def, 0x5A0) * 4);
}

// the legs to the idle animation unless there is no weapon in the command or they are already in it
void IdleLegs(uint32_t pm, uint32_t ps) {
    if (!at<uint8_t>(pm, 0x0A)) return;
    const uint32_t anim = IdleLegsAnim(ps);
    if ((at<uint32_t>(ps, 0x4EC) & 0xFFFFFDFFu) != anim) CallReg(&X86Context::ecx, anim, kStartLegsAnim, {});
}

// whether the weapon can fire: 1 with ammo in the clip; else 0, and a reload begun when there is ammo left
// (0x002ee940), or else event 0x97 (not for a weapon of class 8), the legs to idle and 500 ms more weapon time
uint32_t PM_WeaponCheckAmmo() {
    const uint32_t pm = Pm();
    const uint32_t ps = at<uint32_t>(pm, 0);
    const uint32_t def = at<uint32_t>(title_global<uint32_t>(kWeaponDefs), at<uint32_t>(ps, 0x80) * 4);
    if (at<int32_t>(ps, 0x280 + at<uint32_t>(def, 0x5A0) * 4) >= 1) return 1;
    if (at<int32_t>(ps, 0x110 + at<uint32_t>(def, 0x598) * 4) >= 1) {
        Call(0x002EE940, {});
        return 0;
    }
    if (at<int32_t>(title_global<uint32_t>(kWeaponDef), 0x98) != 8) AddEvent(ps, 0x97);
    IdleLegs(pm, at<uint32_t>(pm, 0));
    const uint32_t now = at<uint32_t>(pm, 0);
    at<uint32_t>(now, 0x34) = at<uint32_t>(now, 0x34) + 0x1F4;
    return 0;
}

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

// the weapon's time (ps +0x34) and delay (+0x38) counted down by pml.msec; a weapon time run out with the def's
// +0x6d4, fire held on the commanded weapon and ammo in the clip goes on (time 1; state 4 ready, states 3, 0xa and 0xb
// ready with the legs to idle), else is cleared; 1 when the delay ran out this frame
uint32_t PM_UpdateWeaponTimers() {
    const uint32_t pm = Pm();
    uint32_t ps = at<uint32_t>(pm, 0);
    if (at<int32_t>(ps, 0x34) != 0) {
        at<uint32_t>(ps, 0x34) = at<uint32_t>(ps, 0x34) - title_global<uint32_t>(0x0095FFA8);
        ps = at<uint32_t>(pm, 0);
        if (at<int32_t>(ps, 0x34) <= 0) {
            if (at<uint32_t>(title_global<uint32_t>(kWeaponDef), 0x6D4) && (at<uint8_t>(pm, 0x08) & 1) &&
                at<uint32_t>(ps, 0x80) == at<uint8_t>(pm, 0x0A) && ClipAmmo(ps, at<uint32_t>(ps, 0x80)) != 0) {
                at<uint32_t>(ps, 0x34) = 1;
                const uint32_t now = at<uint32_t>(pm, 0);
                const uint32_t state = at<uint32_t>(now, 0x84);
                if (state == 4) {
                    PM_WeaponReady();
                } else if (state == 3 || state == 0x0A || state == 0x0B) {
                    IdleLegs(pm, now);
                    at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 0;
                }
            } else {
                at<uint32_t>(ps, 0x34) = 0;
            }
        }
    }
    ps = at<uint32_t>(pm, 0);
    if (at<int32_t>(ps, 0x38) == 0) return 0;
    at<uint32_t>(ps, 0x38) = at<uint32_t>(ps, 0x38) - title_global<uint32_t>(0x0095FFA8);
    ps = at<uint32_t>(pm, 0);
    if (at<int32_t>(ps, 0x38) > 0) return 0;
    at<uint32_t>(ps, 0x38) = 0;
    return 1;
}

// aiming down the sights: move flag 0x10000 cleared, then set again while the ADS button (8) is held by a living
// player with ps +0x45c above 0 (above 0x0083ec24 to start aiming), move flags 0x23 clear, pm +0x18 or +0x19 set,
// none of eFlags 0x106000, not in the ADS drop (0xd);
// a weapon of def type 1 only when neither fire (button 1) is held nor it is firing (state 3), and not while its
// ps +0x3c counts below the def's +0x618 with the def's +0x6e4 and the weapon's bit set in ps +0x3f0
void PM_UpdateAimDownSightFlag() {
    const uint32_t pm = Pm();
    uint32_t ps = at<uint32_t>(pm, 0);
    const uint32_t flags = at<uint32_t>(ps, 0x2C);
    at<uint32_t>(ps, 0x2C) = flags & 0xFFFEFFFFu;
    const bool was = (flags & 0x10000) != 0;
    ps = at<uint32_t>(pm, 0);
    if (at<int32_t>(ps, 0x24) >= 4) return;
    const uint8_t buttons = at<uint8_t>(pm, 0x08);
    if (!(buttons & 0x08)) return;
    if (0.0f >= at<float>(ps, 0x45C)) return;
    if (!was && g(0x0083EC24) >= at<float>(ps, 0x45C)) return;
    if (at<uint8_t>(ps, 0x2C) & 0x23) return;
    if (!at<uint8_t>(pm, 0x18) && !at<uint8_t>(pm, 0x19)) return;
    if (at<uint32_t>(ps, 0xC0) & 0x106000) return;
    const uint32_t state = at<uint32_t>(ps, 0x84);
    if (state == 0x0D) return;
    const uint32_t def = title_global<uint32_t>(kWeaponDef);
    if (at<int32_t>(def, 0x94) == 1) {
        const int32_t count = at<int32_t>(ps, 0x3C);
        if (at<uint32_t>(def, 0x6E4) && count < at<int32_t>(def, 0x618) && count != 0 &&
            CallReg(&X86Context::edx, at<uint32_t>(ps, 0x80), 0x002A9890, {ps + 0x3F0}))
            return;
        if (buttons & 1) return;
        if (state == 3) return;
    }
    at<uint32_t>(ps, 0x2C) = at<uint32_t>(ps, 0x2C) | 0x10000;
}

// prone: the feet checked at the new origin (BG_CheckProneFeet 0x002dc6f0, 30 units, 60 degrees); where they do not
// fit the origin and velocity are put back from saved_origin and saved_velocity; the check's answer, 1 when not prone
uint32_t PM_ProneUndoBlockedMove(uint32_t saved_origin, uint32_t saved_velocity) {
    const uint32_t pm = Pm();
    const uint32_t ps = at<uint32_t>(pm, 0);
    if (!(at<uint8_t>(ps, 0x2C) & 1)) return 1;
    const uint32_t fits = CallRegs(0x002DC6F0, {{&X86Context::eax, 0}, {&X86Context::edi, saved_origin}},
                                   {at<uint32_t>(ps, 0x7C), ps, 0x41F00000, at<uint32_t>(ps, 0x450), ps + 0x4D8,
                                    ps + 0x4DC, ps + 0x4E0, at<uint32_t>(pm, 0x138), 0x42700000});
    if (fits) return fits;
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(at<uint32_t>(pm, 0), i * 4) = at<uint32_t>(saved_origin, i * 4);
    for (uint32_t i = 0; i < 3; i++)
        at<uint32_t>(at<uint32_t>(pm, 0), 0x10 + i * 4) = at<uint32_t>(saved_velocity, i * 4);
    return 0;
}

// a reload begun: state 0xb (reload) or, with an empty clip and a def of type 0, 0xc (reload from empty, ps +0x8c
// set); the third person reload animation (0xe or 0xf) started on the player's weapon model in place of the last one
// (ps +0x90), the reload's time from the def (+0x5f0, or +0x5f4 from empty) and weapon state 0xe
void PM_StartReload() {
    const uint32_t pm = Pm();
    uint32_t ps = at<uint32_t>(pm, 0);
    const uint32_t kind = ClipAmmo(ps, at<uint32_t>(ps, 0x80)) == 0 &&
                                  at<uint32_t>(title_global<uint32_t>(kWeaponDef), 0x94) == 0
                              ? 0x0C
                              : 0x0B;
    uint32_t anim = 0x0E;
    if (kind == 0x0B) {
        at<uint8_t>(at<uint32_t>(pm, 0), 0x8C) = 0;
    } else {
        at<uint8_t>(at<uint32_t>(pm, 0), 0x8C) = 1;
        anim = 0x0F;
    }
    const uint32_t old = at<uint32_t>(at<uint32_t>(pm, 0), 0x90);
    if (old) CallReg(&X86Context::esi, title_global<uint32_t>(0x0095F5B4), 0x0029B620, {old});
    // the player's weapon model (0x0095f534 +4: its weapon index at +3) and the def's name, the model in eax
    const uint32_t player = at<uint32_t>(title_global<uint32_t>(0x0095F534), 4);
    const uint32_t weapon = at<uint8_t>(player, 3);
    const uint32_t model = at<uint32_t>(at<uint32_t>(title_global<uint32_t>(kWeaponDefs), weapon * 4), 0x08);
    const uint32_t started = CallEax(0x002A63D0, player, {model, anim, 1});
    at<uint32_t>(at<uint32_t>(pm, 0), 0x90) = started;
    ps = at<uint32_t>(pm, 0);
    const uint32_t def = title_global<uint32_t>(kWeaponDef);
    at<uint32_t>(ps, 0x34) = at<uint32_t>(def, at<uint8_t>(ps, 0x8C) ? 0x5F4 : 0x5F0);
    at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 0x0E;
}

// prone (move flag 1): move flag 0x400 set
void PM_SetProneMeleeFlag() {
    const uint32_t ps = Ps();
    if (at<uint8_t>(ps, 0x2C) & 1) at<uint32_t>(ps, 0x2C) = at<uint32_t>(ps, 0x2C) | 0x400;
}

// an owned weapon (its bit in ps +0x3f0) put in an inventory slot (ps +0x3f8 + slot) when its def's slot type
// (+0x9c, 1 to 6) allows it: by the game's jump table 0x002b5518 either slot 1 or 2, or only the slot of its own
// type; 1 when it was put there
uint32_t PM_SetSlotWeapon(uint32_t weapon, uint32_t ps, uint32_t slot) {
    if (!(at<uint32_t>(ps, 0x3F0 + uint32_t(int32_t(weapon) >> 5) * 4) & (1u << (weapon & 0x1F)))) return 0;
    const uint32_t type = at<uint32_t>(at<uint32_t>(title_global<uint32_t>(kWeaponDefs), weapon * 4), 0x9C);
    if (type - 1 > 5) return 0;
    const uint32_t target = title_global<uint32_t>(0x002B5518 + (type - 1) * 4);
    if (target == 0x002B54F8) {
        if (slot != 1 && slot != 2) return 0;
    } else if (slot != type) {
        return 0;
    }
    at<uint8_t>(ps, 0x3F8 + slot) = uint8_t(weapon);
    return 1;
}

// as PM_CancelWeaponState with the legs to the idle animation, and not at all (0) with move flag 0x20 and a weapon
// of class 3
uint32_t PM_CancelWeaponStateToIdle() {
    const uint32_t pm = Pm();
    const uint32_t ps = at<uint32_t>(pm, 0);
    if ((at<uint8_t>(ps, 0x2C) & 0x20) &&
        at<int32_t>(at<uint32_t>(title_global<uint32_t>(kWeaponDefs), at<uint32_t>(ps, 0x80) * 4), 0x98) == 3)
        return 0;
    const uint32_t state = at<uint32_t>(ps, 0x84);
    if (state == 0 || state == 1 || state == 2 || state == 5 || state == 7 || state == 9 || state == 8 ||
        state == 6 || state == 4)
        return 1;
    if (state == 3 || state == 0x0B) return 0;
    at<uint32_t>(ps, 0x34) = 0;
    at<uint32_t>(at<uint32_t>(pm, 0), 0x38) = 0;
    at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 0;
    IdleLegs(pm, at<uint32_t>(pm, 0));
    return 1;
}

// whether the prone feet fit with the body turned to yaw: the yaw moved back toward ps +0xa0 by the part of the turn
// (as a short angle) over 0x0083eed4, normalized to 0..360, and BG_CheckProneFeet (0x002dc6f0, 30 units) with the
// trace argument and an angle limit lerped between 0x0083eb3c and 0x0083ef1c by that part, on the x87
uint32_t PM_CheckProneTurn(uint32_t ps, float yaw, uint32_t trace) {
    const float full = g(0x0083EBCC);
    const float turn = (yaw - at<float>(ps, 0xA0)) * g(0x0083EBD8);
    float delta = float(uint32_t(sse_cvtt(turn)) & 0xFFFF) * g(0x0083EBD4);
    if (delta > g(0x0083EB60)) delta = delta - full;
    const float size = float(std::fabs(double(delta)));
    const float part = float(X87(double(size) / double(g(0x0083EED4))));
    const float rest = g(0x0083EB20) - part;
    const float back = rest * delta;
    float turned = yaw - back;
    if (0.0f > turned) {
        do turned = turned + full;
        while (0.0f > turned);
    } else if (turned >= full) {
        do turned = turned - full;
        while (turned >= full);
    }
    const double a = X87(double(rest) * double(g(0x0083EB3C)));
    const double b = X87(double(part) * double(g(0x0083EF1C)));
    const float limit = float(X87(a + b));
    return CallEax(0x002DC6F0, 0, {at<uint32_t>(ps, 0x7C), ps, 0x41F00000, Bits(turned), ps + 0x4D8, ps + 0x4DC,
                                   ps + 0x4E0, trace, Bits(limit)});
}

// a player's move for one command: with move flag 0x4000 the command's buttons (but the top two of the second byte)
// and moves cleared; commandTime (ps +0x20) brought within a second of the command's time (50 ms with flag 0x40000),
// then PmoveSingle in steps of at most 666 ms (pm +0x12c with pm +0x128) until it is reached, pm +0x1a set to 0x14
// after a step that ends in flag 8; then Player_RecordEyeHistory; pm (0x0092eff4) set for the while
void Pmove(uint32_t pmove, uint32_t arg) {
    uint32_t ps = at<uint32_t>(pmove, 0);
    if (at<uint32_t>(ps, 0x2C) & 0x4000) {
        const uint8_t keep = at<uint8_t>(pmove, 0x09) & 0xC0;
        at<uint8_t>(pmove, 0x18) = 0;
        at<uint8_t>(pmove, 0x19) = 0;
        at<uint8_t>(pmove, 0x1A) = 0;
        at<uint8_t>(pmove, 0x08) = 0;
        at<uint8_t>(pmove, 0x09) = keep;
    }
    const int32_t final_time = at<int32_t>(pmove, 0x04);
    if (final_time < at<int32_t>(ps, 0x20)) return;
    if (final_time > Wrap(at<uint32_t>(ps, 0x20) + 0x3E8)) at<uint32_t>(ps, 0x20) = uint32_t(final_time) - 0x3E8;
    ps = at<uint32_t>(pmove, 0);
    if ((at<uint32_t>(ps, 0x2C) & 0x40000) && Wrap(uint32_t(final_time) - at<uint32_t>(ps, 0x20)) > 0x32)
        at<uint32_t>(ps, 0x20) = uint32_t(final_time) - 0x32;
    at<uint32_t>(pmove, 0x7C) = 0;
    title_global<uint32_t>(kPm) = pmove;
    while (at<int32_t>(at<uint32_t>(pmove, 0), 0x20) != final_time) {
        const uint32_t time = at<uint32_t>(at<uint32_t>(pmove, 0), 0x20);
        int32_t msec = Wrap(uint32_t(final_time) - time);
        if (at<uint32_t>(pmove, 0x128)) {
            if (msec > at<int32_t>(pmove, 0x12C)) msec = at<int32_t>(pmove, 0x12C);
        } else if (msec > 0x29A) {
            msec = 0x29A;
        }
        at<uint32_t>(pmove, 0x04) = time + uint32_t(msec);
        Call(0x002F1590, {pmove, arg});
        if (at<uint8_t>(at<uint32_t>(pmove, 0), 0x2C) & 0x08) at<uint8_t>(pmove, 0x1A) = 0x14;
    }
    Call(0x00207C60, {at<uint32_t>(pmove, 0)});
    title_global<uint32_t>(kPm) = 0;
}

// the melee: with the use button (0x20) the use check first; a weapon with a melee (def +0x5cc), not with move flag
// 0x20, for a def of type 1 neither fire nor ADS held nor firing, nothing in the argument, and the weapon delay
// clear (or a raise/drop/reload state 5 to 9): without the use button move flag 0x1000 cleared; with it (and flags
// 0x11000 clear) flag 0x1000 set and, in the states the jump tables 0x002db7bc/0x002db7b4 let through, the melee
// started: legs animation 8, event 0xa9, and the wind-up (state 0xa, times from the def) or at once the strike
void PM_CheckWeaponMelee(uint32_t busy) {
    uint32_t pm = Pm();
    if (at<uint8_t>(pm, 0x08) & 0x20) {
        if (PM_CheckUseFlag()) return;
        pm = Pm();
    }
    const uint32_t def = title_global<uint32_t>(kWeaponDef);
    if (!at<uint32_t>(def, 0x5CC)) return;
    const uint32_t ps = at<uint32_t>(pm, 0);
    const uint32_t flags = at<uint32_t>(ps, 0x2C);
    if (flags & 0x20) return;
    if (at<int32_t>(def, 0x94) == 1) {
        if (at<uint8_t>(pm, 0x08) & 3) return;
        if (at<uint32_t>(ps, 0x84) == 3) return;
    }
    if (busy) return;
    if (at<uint32_t>(ps, 0x38)) {
        const uint32_t state = at<uint32_t>(ps, 0x84);
        if (state != 5 && state != 7 && state != 9 && state != 8 && state != 6) return;
    }
    if (!(at<uint8_t>(pm, 0x08) & 0x20)) {
        at<uint32_t>(ps, 0x2C) = at<uint32_t>(ps, 0x2C) & 0xFFFFEFFFu;
        return;
    }
    if (flags & 0x11000) return;
    at<uint32_t>(ps, 0x2C) = at<uint32_t>(ps, 0x2C) | 0x1000;
    const uint32_t index = at<uint32_t>(at<uint32_t>(pm, 0), 0x84) - 1;
    if (index <= 0x0A) {
        const uint32_t target = title_global<uint32_t>(0x002DB7B4 + title_global<uint8_t>(0x002DB7BC + index) * 4);
        if (target == 0x002DB709) return;
    }
    CallReg(&X86Context::ecx, 8, kStartLegsAnim, {});
    AddEvent(at<uint32_t>(pm, 0), 0xA9);
    if (at<uint32_t>(title_global<uint32_t>(kWeaponDef), 0x5D8)) {
        at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = at<uint32_t>(title_global<uint32_t>(kWeaponDef), 0x5EC);
        at<uint32_t>(at<uint32_t>(pm, 0), 0x38) = at<uint32_t>(title_global<uint32_t>(kWeaponDef), 0x5D8);
        at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 0x0A;
        PM_SetProneMeleeFlag();
    } else {
        PM_WeaponMeleeStrike();
    }
}

// after a shot: unless held back (the argument), the fire state (3), move flag 0x400 when prone, and the weapon's
// times: a bolt action (def type 1) with no rechamber running takes the def's +0x5e8 delay and, with ammo in the
// clip, starts the rechamber (ps +0x3c from the def's +0x618, legs animation 0x11, the HUD's rechamber bar at
// 0x0095f8f0 +0x34, event 0xa2, delay 10); any other weapon its delay +0x5d4 (with +0x6f4 the unaimed part of
// 1 / +0x868 instead, truncated) and time +0x5dc, and with +0x6d8 its bit in ps +0x400
void PM_SetWeaponFireTimers(uint32_t held) {
    if (held) return;
    const uint32_t pm = Pm();
    uint32_t def = title_global<uint32_t>(kWeaponDef);
    if (at<int32_t>(def, 0x94) == 1) {
        uint32_t ps = at<uint32_t>(pm, 0);
        if (at<uint32_t>(ps, 0x3C) == 0) {
            at<uint32_t>(ps, 0x38) = at<uint32_t>(def, 0x5E8);
            at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = 0;
            ps = at<uint32_t>(pm, 0);
            if (ClipAmmo(ps, at<uint32_t>(ps, 0x80)) != 0) {
                at<uint32_t>(ps, 0x3C) = at<uint32_t>(title_global<uint32_t>(kWeaponDef), 0x618);
                CallReg(&X86Context::ecx, 0x11, kStartLegsAnim, {});
                const float total = float(at<int32_t>(title_global<uint32_t>(kWeaponDef), 0x618));
                const uint32_t bar = at<uint32_t>(title_global<uint32_t>(0x0095F8F0), 0x34);
                if (bar) {
                    at<float>(bar, 0x24) = float(at<int32_t>(at<uint32_t>(pm, 0), 0x3C));
                    at<float>(bar, 0x28) = total;
                }
                AddEvent(at<uint32_t>(pm, 0), 0xA2);
                at<uint32_t>(at<uint32_t>(pm, 0), 0x38) = 0x0A;
            }
        }
    } else {
        at<uint32_t>(at<uint32_t>(pm, 0), 0x38) = at<uint32_t>(def, 0x5D4);
        at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = at<uint32_t>(title_global<uint32_t>(kWeaponDef), 0x5DC);
        def = title_global<uint32_t>(kWeaponDef);
        if (at<uint32_t>(def, 0x6F4)) {
            const uint32_t ps = at<uint32_t>(pm, 0);
            const float inverse = g(0x0083EB20) / at<float>(def, 0x868);
            float unaimed = g(0x0083EB20) - at<float>(ps, 0x88);
            unaimed = unaimed * inverse;
            at<int32_t>(ps, 0x38) = sse_cvtt(unaimed);
            def = title_global<uint32_t>(kWeaponDef);
        }
        if (at<uint32_t>(def, 0x6D8)) {
            const uint32_t ps = at<uint32_t>(pm, 0);
            const uint32_t weapon = at<uint32_t>(ps, 0x80);
            const uint32_t word = ps + 0x400 + uint32_t(int32_t(weapon) >> 5) * 4;
            at<uint32_t>(word, 0) = at<uint32_t>(word, 0) | (1u << (weapon & 0x1F));
        }
    }
    at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 3;
    PM_SetProneMeleeFlag();
}

// the breath event: out of breath (flag 0x20000) event 0x8c every 1.7 s (ps +0x44 the last), else ps +0x44 cleared
// 1.7 s after the last
void PM_UpdateStaminaBreathEvent() {
    const uint32_t pm = Pm();
    const uint32_t ps = at<uint32_t>(pm, 0);
    const int32_t last = at<int32_t>(ps, 0x44);
    if (at<uint32_t>(ps, 0x2C) & 0x20000) {
        if (Wrap(uint32_t(last) + 0x6A4) < at<int32_t>(pm, 0x04)) {
            AddEvent(ps, 0x8C);
            at<uint32_t>(at<uint32_t>(pm, 0), 0x44) = at<uint32_t>(pm, 0x04);
        }
        return;
    }
    if (last > 0 && Wrap(uint32_t(last) + 0x6A4) < at<int32_t>(pm, 0x04)) at<uint32_t>(ps, 0x44) = 0;
}

// the stamina (ps +0x45c, 0 to 1) while aiming (flag 0x10000, not for pm_type 2 nor with 0x0092e79c): drained by
// msec * 0x0083eb4c * 0x0082e908, the time kept in ps +0x460, out of breath (event 0x8c, flag 0x20000) below
// 0x0083eb24; else, without the ADS button, refilled by msec * 0x0083eb4c * 0x0083ed74 from a second after (nothing
// more within that second), out of breath ending at 1; then the breath event
void PM_UpdateStaminaMeter() {
    const uint32_t pm = Pm();
    uint32_t ps = at<uint32_t>(pm, 0);
    if (at<uint32_t>(ps, 0x2C) & 0x10000) {
        if (at<int32_t>(ps, 0x24) == 2) return;
        if (title_global<uint32_t>(0x0092E79C)) return;
        at<uint32_t>(ps, 0x460) = at<uint32_t>(pm, 0x04);
        ps = at<uint32_t>(pm, 0);
        float drain = float(title_global<int32_t>(kPmlMsec)) * g(0x0083EB4C);
        const float stamina = at<float>(ps, 0x45C);
        drain = drain * g(0x0082E908);
        at<float>(ps, 0x45C) = stamina - drain;
        ps = at<uint32_t>(pm, 0);
        if (g(0x0083EB24) > at<float>(ps, 0x45C)) {
            AddEvent(ps, 0x8C);
            at<uint32_t>(at<uint32_t>(pm, 0), 0x2C) = at<uint32_t>(at<uint32_t>(pm, 0), 0x2C) | 0x20000;
        }
        ps = at<uint32_t>(pm, 0);
        if (0.0f > at<float>(ps, 0x45C)) at<float>(ps, 0x45C) = 0.0f;
        return;
    }
    if (!(at<uint8_t>(pm, 0x08) & 0x08)) {
        // as the game has it: within the second after aiming no breath event either
        if (at<int32_t>(pm, 0x04) < Wrap(at<uint32_t>(ps, 0x460) + 0x3E8)) return;
        float fill = float(title_global<int32_t>(kPmlMsec)) * g(0x0083EB4C);
        fill = fill * g(0x0083ED74);
        at<float>(ps, 0x45C) = fill + at<float>(ps, 0x45C);
        ps = at<uint32_t>(pm, 0);
        if (at<float>(ps, 0x45C) >= g(0x0083EB20)) {
            at<float>(ps, 0x45C) = g(0x0083EB20);
            const uint32_t now = at<uint32_t>(pm, 0);
            const uint32_t flags = at<uint32_t>(now, 0x2C);
            if (flags & 0x20000) at<uint32_t>(now, 0x2C) = flags & 0xFFFDFFFFu;
        }
    }
    PM_UpdateStaminaBreathEvent();
}

// walking: the velocity's length (on the x87) less 0x0083eb5c; at or below 0x0083eafc the velocity stopped, else the
// velocity (its four floats ps +0x10..+0x1c) normalized by its SSE length (rsqrtss and one Newton step with the
// constants 0x0082e660/0x0082e670; none when it is 0x0082e680) and scaled back to that speed
void PM_ReduceWalkSpeed() {
    if (!title_global<uint32_t>(0x0095FFAC)) return;
    const uint32_t pm = Pm();
    const uint32_t ps = at<uint32_t>(pm, 0);
    const float x = at<float>(ps, 0x10), y = at<float>(ps, 0x14), z = at<float>(ps, 0x18);
    const double xx = X87(double(x) * double(x));
    const double yy = X87(double(y) * double(y));
    const double xy = X87(xx + yy);
    const double zz = X87(double(z) * double(z));
    const double length = X87(std::sqrt(X87(xy + zz)));
    const double reduced = X87(length - double(g(0x0083EB5C)));
    const float speed = float(reduced);
    if (!(double(g(0x0083EAFC)) < reduced) && !(reduced != reduced)) {
        at<float>(ps, 0x18) = 0.0f;
        at<float>(at<uint32_t>(pm, 0), 0x14) = 0.0f;
        at<float>(at<uint32_t>(pm, 0), 0x10) = 0.0f;
        return;
    }
    const float s0 = x * x, s1 = y * y, s2 = z * z;
    const float s01 = s0 + s1;
    const float sum = s01 + s2;
    float norm = sum;
    if (!(sum == g(0x0082E680) || sum != sum)) {
        const float r = 1.0f / std::sqrt(sum);
        const float a = sum * r;
        const float b = a * r;
        float c = g(0x0082E660) - b;
        c = c * a;
        norm = c * g(0x0082E670);
    }
    if (!(norm == g(0x0083EAFC))) {
        for (uint32_t i = 0; i < 4; i++) at<float>(ps, 0x10 + i * 4) = at<float>(ps, 0x10 + i * 4) / norm;
    }
    uint32_t now = at<uint32_t>(pm, 0);
    at<float>(now, 0x10) = speed * at<float>(now, 0x10);
    now = at<uint32_t>(pm, 0);
    at<float>(now, 0x14) = at<float>(now, 0x14) * speed;
    now = at<uint32_t>(pm, 0);
    at<float>(now, 0x18) = at<float>(now, 0x18) * speed;
}

// the foliage sounds: below bg_foliagesnd_minspeed (0x00927ecc) of the move's speed (pm +0x124) the last one (ps +0x40)
// forgotten after bg_foliagesnd_resetinterval (0x0092f00c); above it, at an interval lerped from the slow
// (0x0092f0ac) to the fast one (0x00929c44) by the speed up to bg_foliagesnd_maxspeed (0x0093e6cc), a trace of the
// player's box (0x0083eb58 of its size, 0x0083ec18 of its height) with contents 2 at the origin, and event 0x8b when
// it starts in foliage
void PM_FoliageSounds() {
    const uint32_t pm = Pm();
    const int32_t low = title_global<int32_t>(0x00927ECC);
    const float min_speed = float(low);
    const float speed = at<float>(pm, 0x124);
    if (min_speed > speed) {
        const uint32_t ps = at<uint32_t>(pm, 0);
        if (Wrap(at<uint32_t>(ps, 0x40) + title_global<uint32_t>(0x0092F00C)) < at<int32_t>(pm, 0x04))
            at<uint32_t>(ps, 0x40) = 0;
        return;
    }
    float frac = (speed - min_speed) / float(Wrap(title_global<uint32_t>(0x0093E6CC) - uint32_t(low)));
    if (frac > g(0x0083EB20)) frac = g(0x0083EB20);
    const int32_t slow = title_global<int32_t>(0x0092F0AC);
    const float span = float(Wrap(title_global<uint32_t>(0x00929C44) - uint32_t(slow))) * frac;
    const float interval = span + float(slow);
    const uint32_t ps = at<uint32_t>(pm, 0);
    if (Wrap(uint32_t(sse_cvtt(interval)) + at<uint32_t>(ps, 0x40)) >= at<int32_t>(pm, 0x04)) return;
    const float scale = g(0x0083EB58);
    GuestArray<float, 3> mins({at<float>(pm, 0x100) * scale, at<float>(pm, 0x104) * scale, at<float>(pm, 0x108) * scale});
    GuestArray<float, 3> maxs({at<float>(pm, 0x110) * scale, at<float>(pm, 0x114) * scale,
                               at<float>(pm, 0x118) * g(0x0083EC18)});
    GuestArray<uint32_t, 16> trace({});
    Call(0x002EA190, {trace.addr(), ps, mins.addr(), maxs.addr(), ps, at<uint32_t>(ps, 0x7C), 2});
    if (at<uint8_t>(trace.addr(), 0x3D) == 0) return;
    AddEvent(at<uint32_t>(pm, 0), 0x8B);
    at<uint32_t>(at<uint32_t>(pm, 0), 0x40) = at<uint32_t>(pm, 0x04);
}

// whether the player owns a weapon (its bit in ps +0x3f0)
bool Owns(uint32_t ps, uint32_t weapon) {
    return (at<uint32_t>(ps, 0x3F0 + uint32_t(int32_t(weapon) >> 5) * 4) & (1u << (weapon & 0x1F))) != 0;
}

// the weapon change asked by the command: none while a bolt action rechambers (def type 1 with +0x6e4, ps +0x3c
// counting below +0x618) an owned weapon, nor while the weapon is busy (time running in a state other than 4 to 9,
// or firing/melee 3, 0xa, 0xb, or with delay running); on a ladder (flag 0x10) or in a vehicle without eFlags
// 0x400000 the weapon put away; else PM_BeginWeaponChange (0x002bc120) to the command's weapon when it is none or
// owned (not with flag 0x4000 while a weapon is held), and a weapon no longer owned put away
void PM_CheckWeaponChange() {
    const uint32_t pm = Pm();
    const uint32_t def = title_global<uint32_t>(kWeaponDef);
    if (at<int32_t>(def, 0x94) == 1 && at<uint32_t>(def, 0x6E4)) {
        const uint32_t ps = at<uint32_t>(pm, 0);
        const int32_t count = at<int32_t>(ps, 0x3C);
        if (count < at<int32_t>(def, 0x618) && count != 0 && Owns(ps, at<uint32_t>(ps, 0x80))) return;
    }
    const uint32_t ps = at<uint32_t>(pm, 0);
    if (at<uint32_t>(ps, 0x34)) {
        const uint32_t state = at<uint32_t>(ps, 0x84);
        if (!(state == 5 || state == 7 || state == 9 || state == 8 || state == 6 || state == 4)) {
            if (state == 3 || state == 0x0A || state == 0x0B) return;
            if (at<uint32_t>(ps, 0x38)) return;
        }
    }
    const uint32_t flags = at<uint32_t>(ps, 0x2C);
    const uint32_t eflags = at<uint32_t>(ps, 0xC0);
    if ((flags & 0x10) || ((eflags & 0x100000) && !(eflags & 0x400000))) {
        const uint32_t weapon = at<uint32_t>(ps, 0x80);
        if (weapon) Call(0x002BC120, {weapon, 0});
        return;
    }
    const uint32_t wanted = at<uint8_t>(pm, 0x0A);
    const uint32_t weapon = at<uint32_t>(ps, 0x80);
    if (weapon != wanted && !((flags & 0x4000) && weapon != 0)) {
        if (wanted == 0 || Owns(ps, wanted)) {
            Call(0x002BC120, {weapon, wanted});
            return;
        }
    }
    if (weapon == 0) return;
    if (!Owns(ps, weapon)) Call(0x002BC120, {weapon, 0});
}

// the start of an ADS raise (state 0xc, legs 0x13, event 0xa0, time def +0x678) or drop (state 0xd, legs 0x14, event
// 0xa1, time +0x67c): not when already in it, nor from the other for a def of class 8; the legs only for a living
// player with a weapon in the command (with the toggle bit flipped unless the def's type is 5)
void PM_BeginAdsChange(uint32_t state, uint32_t other, uint32_t time, uint32_t anim, uint32_t event) {
    const uint32_t pm = Pm();
    const uint32_t ps = at<uint32_t>(pm, 0);
    const uint32_t current = at<uint32_t>(ps, 0x84);
    if (current == other && at<int32_t>(title_global<uint32_t>(kWeaponDef), 0x98) == 8) return;
    if (current == state) return;
    at<uint32_t>(ps, 0x84) = state;
    at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = at<uint32_t>(title_global<uint32_t>(kWeaponDef), time);
    const uint32_t now = at<uint32_t>(pm, 0);
    if (at<int32_t>(now, 0x24) < 4 && at<uint8_t>(pm, 0x0A)) {
        if (at<int32_t>(title_global<uint32_t>(kWeaponDef), 0x94) == 5)
            at<uint32_t>(now, 0x4EC) = anim;
        else
            at<uint32_t>(now, 0x4EC) = (~at<uint32_t>(now, 0x4EC) & 0x200) | anim;
    }
    AddEvent(at<uint32_t>(pm, 0), event);
}

// for a scoped weapon (def class 3 or 8), in the states the jump tables 0x002c267c/0x002c2670 allow: with the ADS
// flag (0x20) and the aim not full, the ADS raise; without it and the aim not 0, the ADS drop
void PM_Weapon_CheckAdsTransition() {
    const int32_t type = at<int32_t>(title_global<uint32_t>(kWeaponDef), 0x98);
    if (type != 3 && type != 8) return;
    const uint32_t ps = Ps();
    const uint32_t state = at<uint32_t>(ps, 0x84);
    if (state - 1 <= 0x0A) {
        const uint32_t target = title_global<uint32_t>(0x002C2670 + title_global<uint8_t>(0x002C267C + state - 1) * 4);
        if (target == 0x002C266C) return;
        if (target == 0x002C261A && (at<uint8_t>(ps, 0x2C) & 0x20)) return;
    }
    const uint32_t ads = at<uint32_t>(ps, 0x2C) & 0x20;
    if (ads && !(at<float>(ps, 0x88) == g(0x0083EB20)) && state != 0x0C) {
        PM_BeginAdsChange(0x0C, 0x0D, 0x678, 0x13, 0xA0);
        return;
    }
    if (ads) return;
    if (!(at<float>(ps, 0x88) == g(0x0083EAFC)) && state != 0x0D) PM_BeginAdsChange(0x0D, 0x0C, 0x67C, 0x14, 0xA1);
}

// the rechamber of a weapon that needs it (def +0x6d8, its bit in ps +0x400): asked to end (the argument) in state 4,
// the bit cleared with event 0xa8 (1 while the weapon time still runs); when the weapon is free, state 4 ends in ready
// and from ready the rechamber starts (state 4, legs 7 aimed or 4, time def +0x5e0, delay +0x5e4 when shorter else
// 1, event 0xa7); 0 otherwise
uint32_t PM_UpdateWeaponRechamber(uint32_t finish) {
    if (!at<uint32_t>(title_global<uint32_t>(kWeaponDef), 0x6D8)) return 0;
    const uint32_t pm = Pm();
    uint32_t ps = at<uint32_t>(pm, 0);
    const uint32_t weapon = at<uint32_t>(ps, 0x80);
    const uint32_t word = ps + 0x400 + uint32_t(int32_t(weapon) >> 5) * 4;
    if (!(at<uint32_t>(word, 0) & (1u << (weapon & 0x1F)))) return 0;
    if (at<uint32_t>(ps, 0x84) == 4 && finish) {
        at<uint32_t>(word, 0) = at<uint32_t>(word, 0) & ~(1u << (weapon & 0x1F));
        AddEvent(at<uint32_t>(pm, 0), 0xA8);
        ps = at<uint32_t>(pm, 0);
        if (at<uint32_t>(ps, 0x34)) return 1;
    } else if (at<uint32_t>(ps, 0x34)) {
        const uint32_t state = at<uint32_t>(ps, 0x84);
        if (state == 3 || state == 4 || state == 0x0A || state == 0x0B) return 0;
        if (at<uint32_t>(ps, 0x38)) return 0;
    }
    const uint32_t state = at<uint32_t>(ps, 0x84);
    if (state == 4) {
        PM_WeaponReady();
        return 0;
    }
    if (state != 0) return 0;
    CallReg(&X86Context::ecx, at<float>(ps, 0x88) > g(0x0083EB58) ? 7 : 4, kStartLegsAnim, {});
    at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 4;
    at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = at<uint32_t>(title_global<uint32_t>(kWeaponDef), 0x5E0);
    const uint32_t def = title_global<uint32_t>(kWeaponDef);
    const int32_t delay = at<int32_t>(def, 0x5E4);
    if (delay != 0 && delay < at<int32_t>(def, 0x5E0))
        at<int32_t>(at<uint32_t>(pm, 0), 0x38) = delay;
    else
        at<uint32_t>(at<uint32_t>(pm, 0), 0x38) = 1;
    AddEvent(at<uint32_t>(pm, 0), 0xA7);
    return 0;
}

// the weapon delay of a reload (ps +0x38): in the reload start and its end states (7, 8) the def's +0x600 (at most
// +0x5fc), else the reload's time (+0x5f0, from empty +0x5f4) or +0x5f8 when shorter; for a weapon that needs
// rechambering (+0x6d8 and its bit in ps +0x400) at most +0x5e4 (the weapon time standing in for none), and 1 for 0;
// left alone at 0 otherwise
void PM_SetReloadDelay() {
    const uint32_t ps = Ps();
    const uint32_t state = at<uint32_t>(ps, 0x84);
    const uint32_t def = title_global<uint32_t>(kWeaponDef);
    int32_t delay;
    if (state == 7 || state == 8) {
        delay = at<int32_t>(def, 0x600);
        if (delay != 0) {
            if (!(delay < at<int32_t>(def, 0x5FC))) delay = at<int32_t>(def, 0x5FC);
        }
    } else {
        const bool empty = ClipAmmo(ps, at<uint32_t>(ps, 0x80)) == 0 && at<uint32_t>(def, 0x94) == 0;
        delay = at<int32_t>(def, empty ? 0x5F4 : 0x5F0);
        const int32_t quick = at<int32_t>(def, 0x5F8);
        if (quick != 0 && quick < delay) delay = quick;
    }
    if (at<uint32_t>(def, 0x6D8)) {
        const uint32_t weapon = at<uint32_t>(ps, 0x80);
        if (at<uint32_t>(ps, 0x400 + uint32_t(int32_t(weapon) >> 5) * 4) & (1u << (weapon & 0x1F))) {
            if (delay == 0) delay = at<int32_t>(ps, 0x34);
            const int32_t rechamber = at<int32_t>(def, 0x5E4);
            if (rechamber < delay) delay = rechamber;
            at<int32_t>(ps, 0x38) = delay == 0 ? 1 : delay;
            return;
        }
    }
    if (delay != 0) at<int32_t>(ps, 0x38) = delay;
}

// a reload begun from ready, firing or rechambering with a real weapon: with a reload start animation (def +0x708
// and +0x5fc) legs 0xd, the start's time, state 7 and event 0x9b, then its delay; else PM_StartReload
void PM_BeginWeaponReload() {
    const uint32_t pm = Pm();
    const uint32_t ps = at<uint32_t>(pm, 0);
    const uint32_t state = at<uint32_t>(ps, 0x84);
    if (state != 0 && state != 3 && state != 4) return;
    const int32_t weapon = at<int32_t>(ps, 0x80);
    if (weapon == 0 || weapon > title_global<int32_t>(0x0095F4D4)) return;
    const uint32_t def = title_global<uint32_t>(kWeaponDef);
    if (!at<uint32_t>(def, 0x708) || !at<uint32_t>(def, 0x5FC)) {
        PM_StartReload();
        return;
    }
    CallReg(&X86Context::ecx, 0x0D, kStartLegsAnim, {});
    at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = at<uint32_t>(title_global<uint32_t>(kWeaponDef), 0x5FC);
    at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 7;
    AddEvent(at<uint32_t>(pm, 0), 0x9B);
    PM_SetReloadDelay();
}

// the jump: half a second after the last landing (ps +0x70), not with move flag 0x800, not heading for the crouched
// or standing view height, not aiming a class 3 weapon, with an up move (pm +0x1a) of 10 or more (cleared instead
// with flag 8): PM_StartJump(39); off a ladder (flag 0x10) the upward speed scaled by 0x0083eb58 and the velocity
// (0x0083ebe8) along the flat forward (pml +0), first pushed off the ladder's plane (ps +0x64) when facing into it;
// the jump event, and ps +0x4f0 raised by 0x00830c1c up to 0x0083eb8c; 1 when jumping
uint32_t PM_CheckJump() {
    const uint32_t pm = Pm();
    uint32_t ps = at<uint32_t>(pm, 0);
    if (Wrap(at<uint32_t>(pm, 0x04) - at<uint32_t>(ps, 0x70)) < 0x1F4) return 0;
    const uint32_t flags = at<uint32_t>(ps, 0x2C);
    if (flags & 0x800) return 0;
    const int32_t height = at<int32_t>(ps, 0xA8);
    if (height == at<int32_t>(ps, 0x424) || height == at<int32_t>(ps, 0x420)) return 0;
    if ((flags & 0x20) &&
        at<int32_t>(at<uint32_t>(title_global<uint32_t>(kWeaponDefs), at<uint32_t>(ps, 0x80) * 4), 0x98) == 3)
        return 0;
    if (at<int8_t>(pm, 0x1A) < 0x0A) return 0;
    if (flags & 0x08) {
        at<uint8_t>(pm, 0x1A) = 0;
        return 0;
    }
    PM_StartJump(std::bit_cast<float>(0x421C0000u));
    ps = at<uint32_t>(pm, 0);
    if (at<uint8_t>(ps, 0x2C) & 0x10) {
        at<float>(ps, 0x18) = at<float>(ps, 0x18) * g(0x0083EB58);
        GuestArray<float, 3> dir({g(0x0095FF80), g(0x0095FF84), 0.0f});
        const uint32_t v = dir.addr();
        CallReg(&X86Context::esi, v, 0x00297770, {});
        ps = at<uint32_t>(pm, 0);
        const float a = at<float>(ps, 0x64) * g(0x0095FF80);
        const float b = at<float>(ps, 0x6C) * g(0x0095FF88);
        const float ab = a + b;
        const float c = at<float>(ps, 0x68) * g(0x0095FF84);
        const float facing = ab + c;
        if (0.0f > facing) {
            const float v0 = at<float>(v, 0), v1 = at<float>(v, 4), v2 = at<float>(v, 8);
            const float p0 = at<float>(ps, 0x64) * v0;
            const float p2 = at<float>(ps, 0x6C) * v2;
            const float p02 = p0 + p2;
            const float p1 = at<float>(ps, 0x68) * v1;
            float into = p02 + p1;
            into = into * g(0x0083EC5C);
            const float d0 = at<float>(ps, 0x64) * into;
            const float d1 = into * at<float>(ps, 0x68);
            const float d2 = into * at<float>(ps, 0x6C);
            at<float>(v, 0) = d0 + v0;
            at<float>(v, 4) = d1 + v1;
            at<float>(v, 8) = d2 + v2;
            CallReg(&X86Context::esi, v, 0x00297770, {});
        }
        const float speed = g(0x0083EBE8);
        at<float>(ps, 0x10) = at<float>(v, 0) * speed;
        at<float>(at<uint32_t>(pm, 0), 0x14) = at<float>(v, 4) * speed;
        const uint32_t now = at<uint32_t>(pm, 0);
        at<uint32_t>(now, 0x2C) = at<uint32_t>(now, 0x2C) & 0xFFFFFFEFu;
    }
    CallReg(&X86Context::ecx, PM_JumpEventForSurface(), 0x002B63F0, {});
    ps = at<uint32_t>(pm, 0);
    at<float>(ps, 0x4F0) = at<float>(ps, 0x4F0) + g(0x00830C1C);
    ps = at<uint32_t>(pm, 0);
    if (at<float>(ps, 0x4F0) > g(0x0083EB8C)) at<float>(ps, 0x4F0) = g(0x0083EB8C);
    return 1;
}

// a weapon change from the current weapon to another (in range, owned unless none), not while already dropping,
// nor from an aimed (flag 0x20, or ps +0x88 above 0x0083ed50) class 3 weapon: delay cleared, state 2 (dropping),
// rechamber count cleared, move flag 0x400 when prone; from a held weapon still owned and not rechambering: to its
// alternate (def +0x718) event 0x9f, legs 0xf, the alternate's time +0x610 and its slot taken over; else, unless
// an empty weapon of def +0x6ec, event 0x9e and legs 9, and the drop time +0x608
void PM_BeginWeaponChange(int32_t from, int32_t to) {
    if (to < 0 || to > title_global<int32_t>(0x0095F4D4)) return;
    const uint32_t pm = Pm();
    if (to != 0 && !Owns(at<uint32_t>(pm, 0), uint32_t(to))) return;
    uint32_t ps = at<uint32_t>(pm, 0);
    if (at<uint32_t>(ps, 0x84) == 2) return;
    if (at<int32_t>(title_global<uint32_t>(kWeaponDef), 0x98) == 3) {
        if (at<uint8_t>(ps, 0x2C) & 0x20) return;
        if (at<float>(ps, 0x88) > g(0x0083ED50)) return;
    }
    at<uint32_t>(ps, 0x38) = 0;
    bool plain = from == 0;
    if (!plain) {
        ps = at<uint32_t>(pm, 0);
        if (!CallReg(&X86Context::edx, uint32_t(from), 0x002A9890, {ps + 0x3F0}) || at<int32_t>(ps, 0x3C) > 0)
            plain = true;
    }
    if (plain) {
        at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = 0;
        at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 2;
        at<uint32_t>(at<uint32_t>(pm, 0), 0x3C) = 0;
        PM_SetProneMeleeFlag();
        return;
    }
    const uint32_t def = at<uint32_t>(title_global<uint32_t>(kWeaponDefs), uint32_t(from) * 4);
    const bool alternate = to != 0 && to == at<int32_t>(def, 0x718);
    const bool shown = !(at<uint32_t>(def, 0x6EC) && at<int32_t>(ps, 0x280 + at<uint32_t>(def, 0x5A0) * 4) == 0);
    at<uint32_t>(ps, 0x3C) = 0;
    if (alternate) {
        AddEvent(at<uint32_t>(pm, 0), 0x9F);
        CallReg(&X86Context::ecx, 0x0F, kStartLegsAnim, {});
    } else if (shown) {
        AddEvent(at<uint32_t>(pm, 0), 0x9E);
        CallReg(&X86Context::ecx, 0x09, kStartLegsAnim, {});
    }
    at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 2;
    PM_SetProneMeleeFlag();
    if (!alternate) {
        at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = at<uint32_t>(def, 0x608);
        return;
    }
    at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = at<uint32_t>(def, 0x610);
    const uint32_t now = at<uint32_t>(pm, 0);
    const uint32_t slot = CallReg(&X86Context::edi, now, 0x002B5400, {uint32_t(from), 1});
    if (slot) PM_SetSlotWeapon(uint32_t(to), now, slot);
}

// the clip refilled from the reserve: as many rounds as it lacks of the clip size (0x00935338 by clip index) and the
// reserve holds, at most the def's +0x70c (+0x710 in the reload start and end states 7 and 8, which need it) when
// that is below the clip size
void PM_ReloadClip() {
    const uint32_t pm = Pm();
    const uint32_t ps = at<uint32_t>(pm, 0);
    const uint32_t state = at<uint32_t>(ps, 0x84);
    const bool ends = state == 7 || state == 8;
    if (ends && !at<uint32_t>(title_global<uint32_t>(kWeaponDef), 0x710)) return;
    const uint32_t def = at<uint32_t>(title_global<uint32_t>(kWeaponDefs), at<uint32_t>(ps, 0x80) * 4);
    const uint32_t ammo = at<uint32_t>(def, 0x598);
    const int32_t reserve = at<int32_t>(ps, 0x110 + ammo * 4);
    const uint32_t clip = at<uint32_t>(def, 0x5A0);
    const int32_t size = title_global<int32_t>(0x00935338 + clip * 4);
    int32_t count = Wrap(uint32_t(size) - at<uint32_t>(ps, 0x280 + clip * 4));
    if (count > reserve) count = reserve;
    const int32_t limit = at<int32_t>(title_global<uint32_t>(kWeaponDef), ends ? 0x710 : 0x70C);
    if ((ends || limit != 0) && limit < size && count > limit) count = limit;
    if (count == 0) return;
    at<uint32_t>(ps, 0x110 + ammo * 4) = at<uint32_t>(ps, 0x110 + ammo * 4) - uint32_t(count);
    const uint32_t now = at<uint32_t>(pm, 0);
    at<uint32_t>(now, 0x280 + clip * 4) = at<uint32_t>(now, 0x280 + clip * 4) + uint32_t(count);
}

// the rounds of a reload put in: for a weapon that needs rechambering (def +0x6d8 and its bit in ps +0x400) the bit
// cleared with event 0xa8 and, while the reload's time runs, the delay set to the reload's time less the def's
// +0x5e4 (or less 1) when that is 1 or more instead; else (and when it is not) the clip refilled; nothing more in
// the reload start or end states without def +0x600
void PM_ReloadAmmoAtTime() {
    const uint32_t pm = Pm();
    uint32_t def = title_global<uint32_t>(kWeaponDef);
    if (at<uint32_t>(def, 0x6D8)) {
        uint32_t ps = at<uint32_t>(pm, 0);
        const uint32_t weapon = at<uint32_t>(ps, 0x80);
        const uint32_t word = ps + 0x400 + uint32_t(int32_t(weapon) >> 5) * 4;
        if (at<uint32_t>(word, 0) & (1u << (weapon & 0x1F))) {
            at<uint32_t>(word, 0) = at<uint32_t>(word, 0) & ~(1u << (weapon & 0x1F));
            AddEvent(at<uint32_t>(pm, 0), 0xA8);
            ps = at<uint32_t>(pm, 0);
            const uint32_t state = at<uint32_t>(ps, 0x84);
            def = title_global<uint32_t>(kWeaponDef);
            const bool ends = state == 7 || state == 8;
            if (ends && !at<uint32_t>(def, 0x600)) return;
            if (at<uint32_t>(ps, 0x34)) {
                int32_t time;
                if (ends) {
                    time = at<int32_t>(def, 0x600);
                    if (!(time < at<int32_t>(def, 0x5FC))) time = at<int32_t>(def, 0x5FC);
                } else {
                    const bool empty = ClipAmmo(ps, at<uint32_t>(ps, 0x80)) == 0 && at<uint32_t>(def, 0x94) == 0;
                    time = at<int32_t>(def, empty ? 0x5F4 : 0x5F0);
                    const int32_t quick = at<int32_t>(def, 0x5F8);
                    if (quick != 0 && quick < time) time = quick;
                }
                int32_t point = at<int32_t>(def, 0x5E4);
                if (!(point < time)) point = 1;
                const int32_t delay = Wrap(uint32_t(time) - uint32_t(point));
                if (delay >= 1) {
                    at<int32_t>(ps, 0x38) = delay;
                    return;
                }
            }
        }
    }
    PM_ReloadClip();
}

// the walk's move scale of a command (Q3 PM_CmdScale for walking): the larger of the forward move (backward ones
// scaled by ps +0x448) and the side move (scaled by ps +0x444), both on the x87; 0 for none; else the speed (ps +0x50)
// times it over the move's length times 0x0083ed88, scaled by the stance speed: ps +0x430 crouched (flag 0x80), with
// ps +0x4c set or in a class 3 weapon's ADS drop, else +0x438 aiming (0x10000) or +0x434; by 0x0083ec9c or 0x0083ecd0
// for pm_type 2 and 3, else by the view height stance (+0x43c standing, +0x440 crouched, lerped while the view
// height changes) and by 1 - pm +0x121 * 0x0083ed74 * 0x0083eb24; and by 0x0083ec44 with the command's 0x400 button
float PM_WalkCmdScale(uint32_t cmd) {
    const uint32_t pm = Pm();
    const int8_t forward = at<int8_t>(cmd, 0x14);
    double f = double(forward);
    if (forward < 0) f = X87(f * double(at<float>(at<uint32_t>(pm, 0), 0x448)));
    const float forward_size = float(std::fabs(f));
    const uint32_t ps = at<uint32_t>(pm, 0);
    const double side = std::fabs(X87(double(at<int8_t>(cmd, 0x15)) * double(at<float>(ps, 0x444))));
    const float largest = double(forward_size) > side ? forward_size : float(side);
    if (largest == 0.0f) return 0.0f;
    const int32_t r = at<int8_t>(cmd, 0x15);
    const double speed = X87(double(at<int32_t>(ps, 0x50)) * double(largest));
    const double ff = X87(double(at<int8_t>(cmd, 0x14)) * double(at<int8_t>(cmd, 0x14)));
    const double length = X87(std::sqrt(X87(double(r * r) + ff)));
    const double down = X87(length * double(g(0x0083ED88)));
    const float scale = float(X87(speed / down));
    const uint32_t flags = at<uint32_t>(ps, 0x2C);
    float stance;
    if ((flags & 0x80) || !(at<float>(ps, 0x4C) == 0.0f) ||
        (at<uint32_t>(ps, 0x84) == 0x0D &&
         at<int32_t>(at<uint32_t>(title_global<uint32_t>(kWeaponDefs), at<uint32_t>(ps, 0x80) * 4), 0x98) == 3))
        stance = at<float>(ps, 0x430);
    else
        stance = at<float>(ps, (flags & 0x10000) ? 0x438 : 0x434);
    float result = stance * scale;
    const int32_t type = at<int32_t>(ps, 0x24);
    if (type == 2) {
        result = result * g(0x0083EC9C);
    } else if (type == 3) {
        result = result * g(0x0083ECD0);
    } else {
        const uint32_t view = PM_ViewHeightStance(ps);
        const int32_t stand = at<int32_t>(ps, 0x420), crouch = at<int32_t>(ps, 0x424);
        bool whole = false;
        const float one = g(0x0083EB20);
        float frac = PM_ViewHeightLerpFrac(crouch, stand, &whole);
        if (!(frac == 0.0f)) {
            const float from = (one - frac) * at<float>(ps, 0x440);
            const float to = at<float>(ps, 0x43C) * frac;
            const float mixed = from + to;
            result = mixed * result;
        } else {
            frac = PM_ViewHeightLerpFrac(stand, crouch, &whole);
            if (!(frac == 0.0f)) {
                const float from = (one - frac) * at<float>(ps, 0x43C);
                const float to = at<float>(ps, 0x440) * frac;
                const float mixed = from + to;
                result = mixed * result;
            } else if (view == 1) {
                result = at<float>(ps, 0x43C) * result;
            } else if (view == 2) {
                result = at<float>(ps, 0x440) * result;
            }
        }
        const uint8_t extra = at<uint8_t>(Pm(), 0x121);
        if (extra) {
            float slow = float(extra) * g(0x0083ED74);
            slow = slow * g(0x0083EB24);
            const float keep = one - slow;
            result = keep * result;
        }
    }
    if (at<uint8_t>(cmd, 0x05) & 0x04) result = result * g(0x0083EC44);
    return result;
}

// after a shot, a weapon of def +0x6ec whose clip and reserve are both empty (not class 8) leaves its slot
// (BG_RemoveWeaponFromSlot 0x002b5530) with event 0x97
void PM_CheckWeaponEmptied() {
    const uint32_t pm = Pm();
    const uint32_t ps = at<uint32_t>(pm, 0);
    const uint32_t weapon = at<uint32_t>(ps, 0x80);
    const uint32_t def = at<uint32_t>(title_global<uint32_t>(kWeaponDefs), weapon * 4);
    if (!at<uint32_t>(def, 0x6EC)) return;
    if (at<int32_t>(title_global<uint32_t>(kWeaponDef), 0x98) == 8) return;
    if (at<int32_t>(ps, 0x280 + at<uint32_t>(def, 0x5A0) * 4) != 0) return;
    if (at<int32_t>(ps, 0x110 + at<uint32_t>(def, 0x598) * 4) != 0) return;
    CallRegs(0x002B5530, {{&X86Context::eax, weapon}, {&X86Context::ecx, ps}}, {});
    AddEvent(at<uint32_t>(pm, 0), 0x97);
}

// a shot: not while aiming in (flag 0x10000), nor for a rechambering weapon part way aimed (between 0x0083eb94 and
// 0x0083ed08), nor a class 8 weapon unless aimed (flag 0x20) with def +0x6f4, nor (with 0x0095f4dc) a class 3 one
// not fully aimed; the fire timers, the ammo check, and with no delay left: a round used (unless the clip is
// endless, -1, or eFlags 0x106000), the weapon time for types 1 and 5, the reload legs, the fire event (0xa6 for
// the last round, else 0xa3), the fire spread and the emptied weapon check
void PM_WeaponFire(uint32_t held) {
    uint32_t pm = Pm();
    uint32_t ps = at<uint32_t>(pm, 0);
    const uint32_t flags = at<uint32_t>(ps, 0x2C);
    if (flags & 0x10000) return;
    uint32_t def = title_global<uint32_t>(kWeaponDef);
    const float aimed = g(0x0083ED08);
    if (at<uint32_t>(def, 0x6D8) && aimed > at<float>(ps, 0x88) && at<float>(ps, 0x88) > g(0x0083EB94)) return;
    const int32_t type = at<int32_t>(def, 0x98);
    if (type == 8) {
        if (!(flags & 0x20)) return;
        if (!at<uint32_t>(def, 0x6F4)) return;
    }
    if (title_global<uint8_t>(0x0095F4DC) && type == 3) {
        if (!(flags & 0x20)) return;
        if (aimed > at<float>(ps, 0x88)) return;
    }
    PM_SetWeaponFireTimers(held);
    if (!PM_WeaponCheckAmmo()) return;
    pm = Pm();
    ps = at<uint32_t>(pm, 0);
    if (at<uint32_t>(ps, 0x38)) return;
    const uint32_t weapon = at<uint32_t>(ps, 0x80);
    if (ClipAmmo(ps, weapon) != -1 && !(at<uint32_t>(ps, 0xC0) & 0x106000))
        CallReg(&X86Context::ecx, weapon, 0x002BC630, {1});
    def = title_global<uint32_t>(kWeaponDef);
    if (at<int32_t>(def, 0x94) == 1) {
        at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = at<uint32_t>(def, 0x5DC);
        def = title_global<uint32_t>(kWeaponDef);
    }
    if (at<int32_t>(def, 0x94) == 5) at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = at<uint32_t>(def, 0x5DC);
    PM_StartReloadLegsAnim();
    ps = at<uint32_t>(pm, 0);
    AddEvent(ps, ClipAmmo(ps, at<uint32_t>(ps, 0x80)) == 0 ? 0xA6 : 0xA3);
    PM_AddFireSpread();
    PM_CheckWeaponEmptied();
}

// whether a grenade is cooking: a def of type 1 with +0x6e4 and ps +0x3c counting below +0x618
bool Cooking(uint32_t def, uint32_t ps) {
    if (at<int32_t>(def, 0x94) != 1 || !at<uint32_t>(def, 0x6E4)) return false;
    const int32_t count = at<int32_t>(ps, 0x3C);
    return count < at<int32_t>(def, 0x618) && count != 0;
}

// the fire button let go (unless held back by the argument), not while cooking: a weapon fired with button 1 (slot
// type not 4) back to ready (legs to idle when it was firing); an offhand (slot type 4) thrown with button 2:
// delay +0x5dc, the ammo check (out of it the weapon leaves its slot), CG_SelectWeapon (0x002cde20) of ps +0x94,
// ready, and for a def of type 1 the HUD's cook bar (0x0095f8f0 +0x34) reset to 0x0083eb34; 1 when handled
uint32_t PM_CheckFireButtonRelease(uint32_t held) {
    uint32_t def = title_global<uint32_t>(kWeaponDef);
    const uint32_t pm = Pm();
    const uint8_t buttons = at<uint8_t>(pm, 0x08);
    const bool fire = (buttons & 1) != 0;
    const bool offhand = at<int32_t>(def, 0x9C) == 4;
    if (!fire && !offhand && Cooking(def, at<uint32_t>(pm, 0))) return 0;
    if (!(buttons & 2) && offhand && Cooking(def, at<uint32_t>(pm, 0))) return 0;
    if (!fire && !offhand && !held) {
        const uint32_t ps = at<uint32_t>(pm, 0);
        if (at<uint32_t>(ps, 0x84) == 3) IdleLegs(pm, ps);
        at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 0;
        return 1;
    }
    if ((buttons & 2) || !offhand || held) return 0;
    const uint32_t ps = at<uint32_t>(pm, 0);
    if (at<uint32_t>(ps, 0x84) == 3) IdleLegs(pm, ps);
    def = title_global<uint32_t>(kWeaponDef);
    at<uint32_t>(at<uint32_t>(pm, 0), 0x38) = at<uint32_t>(def, 0x5DC);
    at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = 0;
    const uint32_t ammo = PM_WeaponCheckAmmo();
    const uint32_t now = Pm();
    if (!ammo) {
        const uint32_t p = at<uint32_t>(now, 0);
        CallRegs(0x002B5530, {{&X86Context::eax, at<uint32_t>(p, 0x80)}, {&X86Context::ecx, p}}, {});
    }
    CallReg(&X86Context::esi, at<uint32_t>(at<uint32_t>(now, 0), 0x94), 0x002CDE20, {});
    at<uint32_t>(at<uint32_t>(Pm(), 0), 0x84) = 0;
    if (at<int32_t>(title_global<uint32_t>(kWeaponDef), 0x94) == 1) {
        const uint32_t bar = at<uint32_t>(title_global<uint32_t>(0x0095F8F0), 0x34);
        if (bar) {
            at<float>(bar, 0x24) = g(0x0083EB34);
            at<float>(bar, 0x28) = g(0x0083EB34);
        }
    }
    return 1;
}

// the reload's end, for states 7 and 8 (a reload's end) and 0xe, 5 and 6 (reloading): ammo due now added with
// refill (PM_ReloadAmmoAtTime), and with time left (ps +0x34) busy (1, or 0 for a reload without refill); else the
// weapon's reload bit (ps +0x400) cleared, a reload begun again when more is due (0x002bbdc0, PM_StartReload), a
// rechamber (state 9, legs 0xe, event 0x9c, def +0x604 long) for a def with one, else ready (state 0, legs 0);
// state 9 goes back to ready (0)
uint32_t PM_UpdateWeaponReload(uint32_t refill) {
    const uint32_t pm = Pm();
    uint32_t ps = at<uint32_t>(pm, 0);
    const uint32_t state = at<uint32_t>(ps, 0x84);
    if (state == 7 || state == 8) {
        if (refill) PM_ReloadAmmoAtTime();
        ps = at<uint32_t>(pm, 0);
        if (at<uint32_t>(ps, 0x34)) return 1;
        bool more = true;
        if (at<uint32_t>(ps, 0x84) == 8) {
            const uint32_t def = at<uint32_t>(title_global<uint32_t>(kWeaponDefs), at<uint32_t>(ps, 0x80) * 4);
            if (at<uint32_t>(ps, 0x280 + at<uint32_t>(def, 0x5A0) * 4)) more = false;
        }
        if (more && Call(0x002BBDC0, {})) {
            PM_StartReload();
            return 1;
        }
        const uint32_t weapon = at<uint32_t>(ps, 0x80);
        const uint32_t word = ps + 0x400 + uint32_t(int32_t(weapon) >> 5) * 4;
        at<uint32_t>(word, 0) = at<uint32_t>(word, 0) & ~(1u << (weapon & 0x1F));
        if (!at<uint32_t>(title_global<uint32_t>(kWeaponDef), 0x604)) {
            at<uint32_t>(ps, 0x84) = 0;
            CallReg(&X86Context::ecx, 0, kStartLegsAnim, {});
            return 0;
        }
        at<uint32_t>(ps, 0x84) = 9;
        ps = at<uint32_t>(pm, 0);
        if (at<int32_t>(ps, 0x24) < 4 && at<uint8_t>(pm, 0x0A) != 0) {
            if (at<uint32_t>(title_global<uint32_t>(kWeaponDef), 0x94) == 5) at<uint32_t>(ps, 0x4EC) = 0x0E;
            else at<uint32_t>(ps, 0x4EC) = (~at<uint32_t>(ps, 0x4EC) & 0x200) | 0x0E;
        }
        at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = at<uint32_t>(title_global<uint32_t>(kWeaponDef), 0x604);
        AddEvent(at<uint32_t>(pm, 0), 0x9C);
        return 1;
    }
    if (state == 9) {
        at<uint32_t>(ps, 0x84) = 0;
        CallReg(&X86Context::ecx, 0, kStartLegsAnim, {});
        return 0;
    }
    if (state != 0x0E && state != 5 && state != 6) return 0;
    if (refill) {
        PM_ReloadAmmoAtTime();
        ps = at<uint32_t>(pm, 0);
        if (at<uint32_t>(ps, 0x34)) return 1;
    } else if (at<uint32_t>(ps, 0x34)) {
        return 0;
    }
    const uint32_t weapon = at<uint32_t>(ps, 0x80);
    const uint32_t word = ps + 0x400 + uint32_t(int32_t(weapon) >> 5) * 4;
    at<uint32_t>(word, 0) = at<uint32_t>(word, 0) & ~(1u << (weapon & 0x1F));
    const uint32_t def = title_global<uint32_t>(kWeaponDef);
    if (!at<uint32_t>(def, 0x708)) {
        at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 0;
    } else {
        ps = at<uint32_t>(pm, 0);
        if (at<uint32_t>(ps, 0x84) != 6 && Call(0x002BBDC0, {})) {
            PM_StartReload();
            return 1;
        }
        if (at<uint32_t>(def, 0x604)) {
            at<uint32_t>(ps, 0x84) = 9;
            CallReg(&X86Context::ecx, 0x0E, kStartLegsAnim, {});
            const uint32_t time = at<uint32_t>(title_global<uint32_t>(kWeaponDef), 0x604);
            at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = time;
            AddEvent(at<uint32_t>(pm, 0), 0x9C);
            return 1;
        }
        at<uint32_t>(ps, 0x84) = 0;
    }
    CallReg(&X86Context::ecx, 0, kStartLegsAnim, {});
    return refill ? 1 : 0;
}

// the torso animation of a weapon just raised or dropped, when not prone (ps +0x24 below 4) with a weapon asked
// (pm +0xa): anim for a def of type 5 (+0x94), else anim with the toggle bit 0x200 flipped
static void SetTorsoAnim(uint32_t pm, uint32_t ps, uint32_t anim) {
    if (at<int32_t>(ps, 0x24) < 4 && at<uint8_t>(pm, 0x0A) != 0) {
        if (at<uint32_t>(title_global<uint32_t>(kWeaponDef), 0x94) == 5) at<uint32_t>(ps, 0x4EC) = anim;
        else at<uint32_t>(ps, 0x4EC) = (~at<uint32_t>(ps, 0x4EC) & 0x200) | anim;
    }
}

// the weapon change's end (state 2): the weapon asked (pm +0xa) when owned, allowed (no 0x10 in ps +0x2c, no
// 0x100000 in ps +0xc0 without 0x400000) and in range, else none; the def set; the same weapon goes back to ready;
// from none a raise (state 1, def +0x60c long, ps +0x4f0 0x0083eb8c, torso 0xa); else the old one kept in ps +0x94
// (not for type 5), a raise with ADS dropped for a type 3, a quick one (def +0x614, legs 0x10) to its alternate
// (+0x718), else event 0x9d and def +0x60c; 1 when done, 0 in another state
uint32_t PM_FinishWeaponChange() {
    const uint32_t pm = Pm();
    uint32_t ps = at<uint32_t>(pm, 0);
    if (at<uint32_t>(ps, 0x84) != 2) return 0;
    uint32_t weapon = at<uint8_t>(pm, 0x0A);
    bool ok = false;
    if (!(at<uint8_t>(ps, 0x2C) & 0x10) && Owns(ps, weapon)) {
        const uint32_t flags = at<uint32_t>(ps, 0xC0);
        if ((!(flags & 0x100000) || (flags & 0x400000)) && int32_t(weapon) <= title_global<int32_t>(0x0095F4D4))
            ok = true;
    }
    if (!ok) weapon = 0;
    if (!Owns(ps, weapon)) weapon = 0;
    const uint32_t old = at<uint32_t>(ps, 0x80);
    at<uint32_t>(ps, 0x80) = weapon & 0xFF;
    const uint32_t defs = title_global<uint32_t>(kWeaponDefs);
    title_global<uint32_t>(kWeaponDef) = at<uint32_t>(defs, at<uint32_t>(at<uint32_t>(pm, 0), 0x80) * 4);
    if (old == weapon) {
        ps = at<uint32_t>(pm, 0);
        at<uint32_t>(ps, 0x84) = 0;
        if (at<int32_t>(ps, 0x24) < 4 && at<uint8_t>(pm, 0x0A) != 0) {
            if (at<uint32_t>(title_global<uint32_t>(kWeaponDef), 0x94) == 5) at<uint32_t>(ps, 0x4EC) = 0;
            else at<uint32_t>(ps, 0x4EC) = (~at<uint32_t>(ps, 0x4EC) & 0x200) | IdleLegsAnim(ps);
        }
        return 1;
    }
    if (old == 0) {
        at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 1;
        at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = at<uint32_t>(at<uint32_t>(defs, weapon * 4), 0x60C);
        at<uint32_t>(at<uint32_t>(pm, 0), 0x4F0) = title_global<uint32_t>(0x0083EB8C);
        SetTorsoAnim(pm, at<uint32_t>(pm, 0), 0x0A);
        ps = at<uint32_t>(pm, 0);
        if (at<uint8_t>(ps, 0x2C) & 1) at<uint32_t>(ps, 0x2C) = at<uint32_t>(ps, 0x2C) | 0x400;
        return 1;
    }
    const uint32_t from = at<uint32_t>(defs, old * 4);
    if (at<uint32_t>(from, 0x98) != 5) at<uint32_t>(at<uint32_t>(pm, 0), 0x94) = old;
    at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 1;
    ps = at<uint32_t>(pm, 0);
    if (at<uint8_t>(ps, 0x2C) & 1) at<uint32_t>(ps, 0x2C) = at<uint32_t>(ps, 0x2C) | 0x400;
    const uint32_t to = at<uint32_t>(defs, weapon * 4);
    if (at<uint32_t>(to, 0x98) == 3) at<float>(at<uint32_t>(pm, 0), 0x88) = 0.0f;
    const bool alternate = weapon != 0 && weapon == at<uint32_t>(from, 0x718);
    uint32_t time;
    if (alternate) {
        time = at<uint32_t>(to, 0x614);
    } else {
        AddEvent(at<uint32_t>(pm, 0), 0x9D);
        time = at<uint32_t>(to, 0x60C);
    }
    at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = time;
    if (alternate) {
        ps = at<uint32_t>(pm, 0);
        if (g(0x0083EBE8) > at<float>(ps, 0x4F0)) at<uint32_t>(ps, 0x4F0) = title_global<uint32_t>(0x0083EBE8);
        CallReg(&X86Context::ecx, 0x10, kStartLegsAnim, {});
        return 1;
    }
    at<uint32_t>(at<uint32_t>(pm, 0), 0x4F0) = title_global<uint32_t>(0x0083EB8C);
    SetTorsoAnim(pm, at<uint32_t>(pm, 0), 0x0A);
    return 1;
}

// the aim down the sights fraction (ps +0x88): 0 for a def without ADS (+0x6dc) outside a scripted view (ps +0xc0
// 0x106000); else aiming wanted with the ADS button (ps +0x2c 0x20) unless reloading or rechambering past the def's
// +0x80c (type 3 defs kept aiming, +0x708 defs blocked in any reload state) or switching (state 4 without +0x6e0),
// or held by a def's +0x6f4 while firing (state 3 with ps +0x38); type 8 defs follow states 0xc (in) and 0xd (out);
// moved to the target: set at once in a scripted view, else by msec times +0x868 in (legs 0x15 leaving 0) or +0x86c
// out (legs 0x16 leaving the top), clamped to 0..0x0083eb20 with torso 0x17 at the top, legs 0 at the bottom
void PM_UpdateAimDownSightFrac() {
    const uint32_t pm = Pm();
    uint32_t def = title_global<uint32_t>(kWeaponDef);
    if (!at<uint32_t>(def, 0x6DC) && !(at<uint32_t>(at<uint32_t>(pm, 0), 0xC0) & 0x106000)) {
        at<float>(at<uint32_t>(pm, 0), 0x88) = 0.0f;
        return;
    }
    const uint32_t ps = at<uint32_t>(pm, 0);
    const uint32_t state = at<uint32_t>(ps, 0x84);
    const bool due = Wrap(at<uint32_t>(ps, 0x34) - at<uint32_t>(def, 0x80C)) > 0;
    bool blocked;
    if (!at<uint32_t>(def, 0x708)) {
        blocked = (state == 5 || state == 0x0E) && due && at<uint32_t>(def, 0x98) != 3;
    } else {
        blocked = at<uint32_t>(def, 0x98) != 3 &&
                  (state == 5 || state == 6 || state == 0x0E || state == 7 || state == 8 || (state == 9 && due));
    }
    bool ads = false;
    if (!blocked && (at<uint32_t>(def, 0x6E0) || state != 4)) ads = (at<uint8_t>(ps, 0x2C) & 0x20) != 0;
    if (at<uint32_t>(def, 0x6F4) && at<uint32_t>(ps, 0x38) && state == 3) ads = true;
    const float top = g(0x0083EB20);
    if (at<uint32_t>(def, 0x98) == 8) {
        if (state == 0x0D) ads = false;
        else if (state == 0x0C) ads = true;
    }
    const float frac = at<float>(ps, 0x88);
    if (frac == (ads ? top : 0.0f)) return;
    if (at<uint32_t>(ps, 0xC0) & 0x106000) {
        if (ads) at<uint32_t>(ps, 0x88) = title_global<uint32_t>(0x0083EB20);
        else at<float>(ps, 0x88) = 0.0f;
    } else if (ads) {
        if (frac == 0.0f) {
            const uint32_t now = at<uint32_t>(ps, 0x84);
            if (now != 7 && now != 0x0E) {
                CallReg(&X86Context::ecx, 0x15, kStartLegsAnim, {});
                def = title_global<uint32_t>(kWeaponDef);
            }
        }
        const uint32_t p = at<uint32_t>(pm, 0);
        const float step = float(title_global<int32_t>(kPmlMsec)) * at<float>(def, 0x868);
        at<float>(p, 0x88) = step + at<float>(p, 0x88);
    } else {
        if (frac == top) {
            if (at<uint32_t>(ps, 0x84) != 7) {
                CallReg(&X86Context::ecx, 0x16, kStartLegsAnim, {});
                def = title_global<uint32_t>(kWeaponDef);
            }
        }
        const uint32_t p = at<uint32_t>(pm, 0);
        const float step = float(title_global<int32_t>(kPmlMsec)) * at<float>(def, 0x86C);
        at<float>(p, 0x88) = at<float>(p, 0x88) - step;
    }
    uint32_t p = at<uint32_t>(pm, 0);
    const float now = at<float>(p, 0x88);
    if (now >= top) {
        at<uint32_t>(p, 0x88) = title_global<uint32_t>(0x0083EB20);
        SetTorsoAnim(pm, at<uint32_t>(pm, 0), 0x17);
        return;
    }
    if (!(0.0f >= at<float>(p, 0x88))) return;
    at<float>(p, 0x88) = 0.0f;
    const uint32_t last = at<uint32_t>(at<uint32_t>(pm, 0), 0x84);
    if (last == 7 || last == 5) return;
    CallReg(&X86Context::ecx, 0, kStartLegsAnim, {});
}

// the C library's sqrt (__CIsqrt, its argument and result on the x87 stack) of a float
static float CrtSqrt(float x) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, double(x));
    Call(0x0033ACF4, {});
    const float result = float(X87_ST(0));
    x87_pop(ctx);
    return result;
}

// a turn in whole degrees clamped to -90..90, as a signed byte
static int32_t ClampMoveDir(int32_t dir) {
    const uint32_t sign = uint32_t(dir >> 31);
    if (int32_t((uint32_t(dir) ^ sign) - sign) > 0x5A) dir = dir > 0 ? 0x5A : -0x5A;
    return int8_t(dir);
}

// the legs' turn from the view (ps +0x78, -90..90): on a ladder (ps +0x2c 1, outside a scripted view) from ps
// +0x450, mantling (0x10) from the velocity's yaw plus 0x0083eb60, as a short angle (0x0083ebd8, 0x0083ebd4);
// else when moving (pm +0x18 or +0x19 set) on the ground (ps +0x60), more than frametime times 0x0083ece8 since
// pml's last origin (0x00960004), the move's yaw from the view (AngleSubtract), turned round 180 for a backward
// move (pm +0x18 below 0); else 0
void PM_SetMovementDir() {
    const uint32_t pm = Pm();
    const uint32_t ps = at<uint32_t>(pm, 0);
    const uint32_t flags = at<uint32_t>(ps, 0x2C);
    float delta;
    const float half = g(0x0083EB60);
    if ((flags & 1) && !(at<uint32_t>(ps, 0xC0) & 0x106000)) {
        const float d = at<float>(ps, 0x450) - at<float>(ps, 0xA0);
        const float turn = d * g(0x0083EBD8);
        delta = float(int32_t(uint32_t(sse_cvtt(turn)) & 0xFFFF)) * g(0x0083EBD4);
    } else if (flags & 0x10) {
        CallReg(&X86Context::ecx, ps + 0x64, 0x002A1830, {});
        const float yaw = t_ctx->xmm[0].f[0];
        const float a = yaw + half;
        const float d = a - at<float>(ps, 0xA0);
        const float turn = d * g(0x0083EBD8);
        delta = float(int32_t(uint32_t(sse_cvtt(turn)) & 0xFFFF)) * g(0x0083EBD4);
    } else {
        GuestArray<float, 6> move({});
        at<float>(move.addr(), 0) = at<float>(ps, 0x00) - title_global<float>(0x00960004);
        at<float>(move.addr(), 4) = at<float>(ps, 0x04) - title_global<float>(0x00960008);
        at<float>(move.addr(), 8) = at<float>(ps, 0x08) - title_global<float>(0x0096000C);
        const int8_t forward = at<int8_t>(pm, 0x18);
        if ((forward == 0 && at<uint8_t>(pm, 0x19) == 0) || !at<uint32_t>(ps, 0x60)) {
            at<uint32_t>(ps, 0x78) = 0;
            return;
        }
        const double zz = X87(double(at<float>(move.addr(), 8)) * double(at<float>(move.addr(), 8)));
        const double yy = X87(double(at<float>(move.addr(), 4)) * double(at<float>(move.addr(), 4)));
        const double s1 = X87(zz + yy);
        const double xx = X87(double(at<float>(move.addr(), 0)) * double(at<float>(move.addr(), 0)));
        const float sum = float(X87(s1 + xx));
        const float len = CrtSqrt(sum);
        if (len == g(0x0083EAFC)) {
            at<uint32_t>(ps, 0x78) = 0;
            return;
        }
        const float least = title_global<float>(0x0095FFA4) * g(0x0083ECE8);
        if (!(len > least)) {
            at<uint32_t>(ps, 0x78) = 0;
            return;
        }
        X86Context& ctx = *t_ctx;
        CallRegs(0x002975C0, {{&X86Context::esi, move.addr()}, {&X86Context::edi, move.addr() + 12}}, {});
        CallRegs(0x002A0850, {{&X86Context::esi, move.addr() + 12}, {&X86Context::edi, move.addr() + 12}}, {});
        ctx.xmm[0].f[0] = at<float>(move.addr(), 16);
        Call(0x0029A020, {at<uint32_t>(ps, 0xA0)});
        int32_t dir = sse_cvtt(ctx.xmm[0].f[0]);
        if (forward < 0) {
            const float back = float(dir) + half;
            ctx.xmm[0].f[0] = back;
            Call(0x00297470, {});
            dir = sse_cvtt(ctx.xmm[0].f[0]);
        }
        at<int32_t>(ps, 0x78) = ClampMoveDir(dir);
        return;
    }
    if (delta > half) delta = delta - g(0x0083EBCC);
    at<int32_t>(ps, 0x78) = ClampMoveDir(sse_cvtt(delta));
}

// a footstep when the bob cycle crosses a half (bit 7 of old + 0x40 and now + 0x40 differ): with pm +0x121 0 on
// the ground (ps +0x60) the surface's step event (0x002b6020) when step is set; in the air while mantling (ps +0x2c
// 0x10) a trace down along the velocity (0x0083f1c0 back) with the box shrunk by 0x0083ecd0 and floored at
// 0x0083ed78, and event 0xe on nothing or no surface, else the surface type plus 1; with pm +0x121 1 or 2 (water)
// event 0x43 on a ladder, 0x2c when the stance moves (ps +0x2c bit 7, or ps +0x4c not 0x0083eafc), else 0x5a
// crouched (0x10000) or 0x15
void PM_FootstepEvent(uint32_t old, uint32_t now, uint32_t step) {
    if (!((uint8_t(old + 0x40) ^ uint8_t(now + 0x40)) & 0x80)) return;
    const uint32_t pm = Pm();
    const uint8_t water = at<uint8_t>(pm, 0x121);
    if (water == 0) {
        const uint32_t ps = at<uint32_t>(pm, 0);
        if (at<uint32_t>(ps, 0x60)) {
            if (!step) return;
            const uint32_t ev = CallReg(&X86Context::edx, at<uint32_t>(ps, 0x2C), 0x002B6020, {});
            CallReg(&X86Context::ecx, ev, 0x002B63F0, {});
            return;
        }
        if (!step || !(at<uint8_t>(ps, 0x2C) & 0x10)) return;
        // the game's own aligned frame (0x80 bytes): the box, end and trace at their places, the trace at its depth
        struct Frame {
            uint32_t entry = t_ctx->esp;
            ~Frame() { t_ctx->esp = entry; }
        } frame;
        const uint32_t base = ((frame.entry - 4) & ~15u) - 0x80;
        t_ctx->esp = base;
        const uint32_t maxs = base + 0x10, mins = base + 0x20, end = base + 0x30, trace = base + 0x40;
        const float shrink = g(0x0083ECD0);
        const float floor = g(0x0083ED78);
        at<uint32_t>(trace, 0x30) = 0;
        at<uint32_t>(trace, 0x34) = 0;
        for (int i = 0; i < 4; i++) at<uint32_t>(mins, i * 4) = at<uint32_t>(pm, 0x100 + i * 4);
        for (int i = 0; i < 4; i++) at<uint32_t>(maxs, i * 4) = at<uint32_t>(pm, 0x110 + i * 4);
        at<float>(mins, 0) = at<float>(mins, 0) + shrink;
        at<float>(mins, 4) = at<float>(mins, 4) + shrink;
        at<float>(maxs, 0) = at<float>(maxs, 0) - shrink;
        at<float>(maxs, 4) = at<float>(maxs, 4) - shrink;
        at<float>(mins, 8) = floor;
        if (floor > at<float>(maxs, 8)) at<float>(maxs, 8) = floor;
        const float back = g(0x0083F1C0);
        for (int i = 0; i < 3; i++) {
            const float v = at<float>(ps, 0x64 + i * 4) * back;
            at<float>(end, i * 4) = at<float>(ps, i * 4) - v;
        }
        const uint32_t mask = at<uint32_t>(pm, 0x5C) & 0xFDFEFFFFu;
        Call(0x002EA190, {trace, ps, mins, maxs, end, at<uint32_t>(ps, 0x7C), mask});
        uint32_t surface = uint32_t(at<int32_t>(trace, 0x24) >> 20) & 0x1F;
        if (at<float>(trace, 0x20) == g(0x0083EB20) || surface == 0) surface = 0x0D;
        CallReg(&X86Context::ecx, surface + 1, 0x002B63F0, {});
        return;
    }
    if (water != 1 && water != 2) return;
    const uint32_t ps = at<uint32_t>(pm, 0);
    const uint32_t flags = at<uint32_t>(ps, 0x2C);
    uint32_t ev;
    if (flags & 1) ev = 0x43;
    else if ((flags & 0x80) || !(at<float>(ps, 0x4C) == g(0x0083EAFC))) ev = 0x2C;
    else ev = (flags & 0x10000) ? 0x5A : 0x15;
    AddEvent(ps, ev);
}

// the C library's fmod (__CIfmod: x and y on the x87 stack, the result there)
static double CrtFmod(double x, double y) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, x);
    x87_push(ctx, y);
    Call(0x0033ACDA, {});
    const double result = X87_ST(0);
    x87_pop(ctx);
    return result;
}

// a command axis's part of the spread: |move| / 0x0083ebe8 as a float
static float MoveSpreadPart(int32_t move) {
    const float m = float(move);
    const float part = float(X87(double(m) / double(g(0x0083EBE8))));
    return float(std::fabs(double(part)));
}

// the weapon's spread (ps +0x4f0, 0..0x0083eb8c): with a def spread rate (+0x65c, scaled in the air by 0x0083eb24,
// crouched (ps +0xc0 0x20) by +0x66c, prone (0x40) by +0x670) recovering at frametime times the rate, unless fully
// aimed (ps +0x88 at 0x0083eb20); grown by the view's turn (pm +0xc against pm +0x38, as short angles, by +0x664 and
// 0x0083eb94 per second) and the larger move axis (by +0x668), twice 0x0083ee78 more in the air
void PM_UpdateWeaponSpread() {
    const uint32_t def = title_global<uint32_t>(kWeaponDef);
    const uint32_t pm = Pm();
    float rate = at<float>(def, 0x65C);
    float grow = 0.0f;
    float decay;
    if (rate == 0.0f) {
        decay = g(0x0083EB20);
    } else {
        const uint32_t ps = at<uint32_t>(pm, 0);
        const uint32_t ground = at<uint32_t>(ps, 0x60);
        if (ground == 0 && at<int32_t>(ps, 0x24) != 1) {
            rate = rate * g(0x0083EB24);
        } else {
            const uint32_t flags = at<uint32_t>(ps, 0xC0);
            if (flags & 0x40) rate = at<float>(def, 0x670) * rate;
            else if (flags & 0x20) rate = at<float>(def, 0x66C) * rate;
        }
        const float frametime = title_global<float>(0x0095FFA4);
        decay = frametime * rate;
        if (!(at<float>(ps, 0x88) == g(0x0083EB20))) {
            float sum = 0.0f;
            if (!(at<float>(def, 0x664) == 0.0f)) {
                for (uint32_t i = 0; i < 2; i++) {
                    const float before = float(at<int32_t>(pm, 0x38 + i * 4));
                    const float old_angle = float(X87(double(before) * double(g(0x0083EBD4))));
                    const float now = float(at<int32_t>(pm, 0x0C + i * 4));
                    const float angle = float(X87(double(now) * double(g(0x0083EBD4))));
                    const double diff = X87(double(angle) - double(old_angle));
                    float turn = float(CrtFmod(diff, title_global<double>(0x0083ED40)));
                    if (turn > g(0x0083EB60)) turn = turn - g(0x0083EBCC);
                    if (g(0x0083EBD0) > turn) turn = turn + g(0x0083EBCC);
                    const float size = float(std::fabs(double(turn)));
                    const double a = X87(double(size) * double(at<float>(def, 0x664)));
                    const double b = X87(a * double(g(0x0083EB94)));
                    const double c = X87(b / double(frametime));
                    sum = float(X87(c + double(sum)));
                }
            }
            if (!(at<float>(def, 0x668) == 0.0f)) {
                const int32_t forward = at<int8_t>(pm, 0x18);
                const int32_t side = at<int8_t>(pm, 0x19);
                const int32_t fa = forward < 0 ? -forward : forward;
                const int32_t sa = side < 0 ? -side : side;
                bool any = true;
                float part = 0.0f;
                if (sa > fa) part = MoveSpreadPart(side);
                else if (forward != 0) part = MoveSpreadPart(forward);
                else any = false;
                if (any) {
                    const double a = X87(double(part) * double(at<float>(def, 0x668)));
                    sum = float(X87(a + double(sum)));
                }
            }
            if (ground == 0 && at<int32_t>(ps, 0x24) != 1) {
                const float edge = g(0x0083EE78);
                float s = sum + edge;
                s = s + edge;
                grow = frametime * s;
            } else {
                grow = frametime * sum;
            }
        }
    }
    const uint32_t ps = at<uint32_t>(pm, 0);
    const float top = g(0x0083EB8C);
    float x = grow - decay;
    x = x * top;
    x = x + at<float>(ps, 0x4F0);
    at<float>(ps, 0x4F0) = x;
    if (0.0f > at<float>(ps, 0x4F0)) {
        at<float>(ps, 0x4F0) = 0.0f;
        return;
    }
    if (at<float>(ps, 0x4F0) > top) at<uint32_t>(ps, 0x4F0) = title_global<uint32_t>(0x0083EB8C);
}

// a grenade (def +0x9c 4) thrown: 1 while the def holds the throw; the attack button (pm +0x8 2) held for a def not
// cooked (+0x94 1) waits; from the raise (state 1) a release starts the wind-up (state 3, def +0x5d4 and +0x5dc),
// holding a cookable one with ammo lights it (ps +0x3c def +0x618, event 0xa2, state 0xf with +0x5e8); a cooked one
// (0xf) winds up on release; at the end of the wind-up (3, ps +0x38 run out) one used (event 0xa3, spread, state
// 0xb); at the end of the throw (0xb) the slot emptied when out of ammo, the last weapon selected, ready; else 0
uint32_t PM_UpdateGrenadeThrow() {
    const uint32_t def = title_global<uint32_t>(kWeaponDef);
    if (at<uint32_t>(def, 0x9C) != 4) return 0;
    const uint32_t pm = Pm();
    const uint8_t attack = at<uint8_t>(pm, 0x08) & 2;
    if (attack && at<uint32_t>(def, 0x94) != 1) return 1;
    const uint32_t ps = at<uint32_t>(pm, 0);
    const uint32_t state = at<uint32_t>(ps, 0x84);
    if (state == 1) {
        if (!attack) {
            at<uint32_t>(ps, 0x3C) = 0;
            at<uint32_t>(at<uint32_t>(pm, 0), 0x38) = at<uint32_t>(title_global<uint32_t>(kWeaponDef), 0x5D4);
            at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = at<uint32_t>(title_global<uint32_t>(kWeaponDef), 0x5DC);
            at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 3;
            PM_StartReloadLegsAnim();
            return 1;
        }
        const uint32_t wdef = at<uint32_t>(title_global<uint32_t>(kWeaponDefs), at<uint32_t>(ps, 0x80) * 4);
        if (at<uint32_t>(ps, 0x280 + at<uint32_t>(wdef, 0x5A0) * 4) && !at<uint32_t>(ps, 0x3C)) {
            at<uint32_t>(ps, 0x3C) = at<uint32_t>(def, 0x618);
            AddEvent(at<uint32_t>(pm, 0), 0xA2);
            at<uint32_t>(at<uint32_t>(pm, 0), 0x38) = at<uint32_t>(title_global<uint32_t>(kWeaponDef), 0x5E8);
            at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = 0;
            at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 0x0F;
        }
        return 1;
    }
    if (state == 0x0F && at<uint32_t>(def, 0x94) == 1) {
        if (!attack) {
            at<uint32_t>(ps, 0x38) = at<uint32_t>(def, 0x5D4);
            at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = at<uint32_t>(title_global<uint32_t>(kWeaponDef), 0x5DC);
            at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 3;
            PM_StartReloadLegsAnim();
        }
        return 1;
    }
    if (state == 3 && at<uint32_t>(def, 0x94) == 1) {
        if (at<int32_t>(ps, 0x38) <= 0) {
            CallReg(&X86Context::ecx, at<uint32_t>(ps, 0x80), 0x002BC630, {1});
            AddEvent(at<uint32_t>(pm, 0), 0xA3);
            PM_AddFireSpread();
            at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 0x0B;
        }
        return 1;
    }
    if (state == 0x0B && at<int32_t>(ps, 0x34) <= 0) {
        at<uint32_t>(ps, 0x38) = at<uint32_t>(def, 0x5DC);
        at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = 0;
        const uint32_t ammo = PM_WeaponCheckAmmo();
        const uint32_t now = Pm();
        if (!ammo) {
            const uint32_t p = at<uint32_t>(now, 0);
            CallRegs(0x002B5530, {{&X86Context::eax, at<uint32_t>(p, 0x80)}, {&X86Context::ecx, p}}, {});
        }
        CallReg(&X86Context::esi, at<uint32_t>(at<uint32_t>(now, 0), 0x94), 0x002CDE20, {});
        const uint32_t after = Pm();
        at<uint32_t>(at<uint32_t>(after, 0), 0x84) = 0;
        const uint32_t bar = at<uint32_t>(title_global<uint32_t>(0x0095F8F0), 0x34);
        if (bar) {
            at<float>(bar, 0x24) = g(0x0083EB34);
            at<float>(bar, 0x28) = g(0x0083EB34);
        }
        at<uint32_t>(at<uint32_t>(after, 0), 0x3C) = 0;
        return 1;
    }
    if (int32_t(at<int8_t>(ps, 0x3FC)) == at<int32_t>(def, 0) && at<uint32_t>(def, 0x94) == 1 && state == 3) return 1;
    return 0;
}

// the aim down the sights button (pm +0x8 0x10) for a standing, crouched or prone player (ps +0x24 below 4): sets
// ps +0x2c 0x20 in a scripted view; with an ADS def (+0x6dc) outside a raise, drop or throw, on the ground or
// prone: a type 3 (bipod) def sets up: a mounted one (ps +0x47c 7) takes the view's yaw (+0x450), 0x20, 2 with ps
// +0x480, clears 1; on a ladder or with the prone feet fitting (BG_CheckProneFeet, 30 and 60 units) 1 and 0x20 (the
// yaw kept from before 0x21); else 0x8000 and event 0x8f (prone) or 0x8e unless the button was held (pm +0x9 2);
// another def aims (0x20, 0x400) on a ladder unless pm +0x34 0x10 with a move, or when not on a ladder; else 0x20
// cleared
void PM_CheckAimDownSight() {
    const uint32_t pm = Pm();
    const uint32_t ps = at<uint32_t>(pm, 0);
    const int32_t stance = at<int32_t>(ps, 0x24);
    if (stance >= 4) {
        at<uint32_t>(ps, 0x2C) = at<uint32_t>(ps, 0x2C) & 0xFFFFFFDFu;
        return;
    }
    const bool button = (at<uint8_t>(pm, 0x08) & 0x10) != 0;
    if (button && (at<uint32_t>(ps, 0xC0) & 0x106000)) {
        at<uint32_t>(ps, 0x2C) = at<uint32_t>(ps, 0x2C) | 0x20;
        return;
    }
    const uint32_t state = at<uint32_t>(ps, 0x84);
    if (!button || !at<uint32_t>(title_global<uint32_t>(kWeaponDef), 0x6DC) || state == 2 || state == 1 ||
        state == 0x0A || state == 0x0B || (title_global<uint32_t>(0x0095FFB0) == 0 && stance != 1)) {
        at<uint32_t>(ps, 0x2C) = at<uint32_t>(ps, 0x2C) & 0xFFFFFFDFu;
        return;
    }
    const uint32_t wdef = at<uint32_t>(title_global<uint32_t>(kWeaponDefs), at<uint32_t>(ps, 0x80) * 4);
    if (at<uint32_t>(wdef, 0x98) != 3) {
        if (!(at<uint8_t>(ps, 0x2C) & 1)) {
            at<uint32_t>(ps, 0x2C) = at<uint32_t>(ps, 0x2C) | 0x20;
            return;
        }
        if ((at<uint8_t>(pm, 0x34) & 0x10) && (at<uint8_t>(pm, 0x18) || at<uint8_t>(pm, 0x19))) return;
        at<uint32_t>(ps, 0x2C) = at<uint32_t>(ps, 0x2C) | 0x20;
        const uint32_t p = at<uint32_t>(pm, 0);
        at<uint32_t>(p, 0x2C) = at<uint32_t>(p, 0x2C) | 0x400;
        return;
    }
    const uint32_t flags = at<uint32_t>(ps, 0x2C);
    if (flags & 0x20) return;
    if (at<uint32_t>(ps, 0x47C) == 7) {
        at<uint32_t>(ps, 0x450) = at<uint32_t>(ps, 0xA0);
        uint32_t p = at<uint32_t>(pm, 0);
        at<uint32_t>(p, 0x2C) = at<uint32_t>(p, 0x2C) | 0x20;
        p = at<uint32_t>(pm, 0);
        if (at<uint32_t>(p, 0x480)) at<uint32_t>(p, 0x2C) = at<uint32_t>(p, 0x2C) | 2;
        else at<uint32_t>(p, 0x2C) = at<uint32_t>(p, 0x2C) & 0xFFFFFFFDu;
        p = at<uint32_t>(pm, 0);
        at<uint32_t>(p, 0x2C) = at<uint32_t>(p, 0x2C) & 0xFFFFFFFEu;
        return;
    }
    bool set = (flags & 1) != 0;
    if (!set && at<uint32_t>(ps, 0x60)) {
        set = CallEax(0x002DC6F0, 0, {at<uint32_t>(ps, 0x7C), ps, 0x41F00000, at<uint32_t>(ps, 0xA0), ps + 0x4D8,
                                      ps + 0x4DC, ps + 0x4E0, at<uint32_t>(pm, 0x138), 0x42700000}) != 0;
    }
    uint32_t p = at<uint32_t>(pm, 0);
    if (set) {
        if (!(at<uint8_t>(p, 0x2C) & 0x21)) at<uint32_t>(p, 0x450) = at<uint32_t>(p, 0xA0);
        p = at<uint32_t>(pm, 0);
        at<uint32_t>(p, 0x2C) = at<uint32_t>(p, 0x2C) | 1;
        p = at<uint32_t>(pm, 0);
        at<uint32_t>(p, 0x2C) = at<uint32_t>(p, 0x2C) | 0x20;
        return;
    }
    if (at<uint8_t>(p, 0x2C) & 1) return;
    at<uint32_t>(p, 0x2C) = at<uint32_t>(p, 0x2C) | 0x8000;
    if (at<uint8_t>(pm, 0x09) & 2) return;
    p = at<uint32_t>(pm, 0);
    AddEvent(p, (at<uint8_t>(p, 0x2C) & 2) ? 0x8F : 0x8E);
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

// a reload's start animation over (0x002c27e0, a part of PM_CheckWeaponReload): when the player's animation (ps
// +0x90) is still listed in 0x0095f5b4 and not done (0x00293410), only the reload time (ps +0x34: def +0x5f4 from
// empty, ps +0x8c, else +0x5f0); else the animation stopped (0x00296ab0), dropped for a def with a start animation
// (+0x708), legs 0xb (0xc from empty), that time, state 5 (6 from state 8) and the reload delay (PM_SetReloadDelay)
void PM_ReloadStartDone() {
    const uint32_t list = title_global<uint32_t>(0x0095F5B4);
    const uint32_t count = at<uint32_t>(list, 0);
    if (count) {
        const uint32_t anim = at<uint32_t>(at<uint32_t>(Pm(), 0), 0x90);
        for (uint32_t i = 0; i < count; i++) {
            if (at<uint32_t>(at<uint32_t>(list, 4 + i * 4), 0x4C) != anim) continue;
            const uint32_t item = at<uint32_t>(list, 4 + i * 4);
            if (item && (CallReg(&X86Context::ebx, item, 0x00293410, {}) & 0xFF) == 0) {
                const uint32_t ps = at<uint32_t>(Pm(), 0);
                const uint32_t def = title_global<uint32_t>(kWeaponDef);
                at<uint32_t>(ps, 0x34) = at<uint32_t>(def, at<uint8_t>(ps, 0x8C) ? 0x5F4 : 0x5F0);
                return;
            }
            break;
        }
    }
    CallRegs(0x00296AB0, {{&X86Context::eax, at<uint32_t>(at<uint32_t>(Pm(), 0), 0x90)}, {&X86Context::ecx, list}}, {});
    uint32_t def = title_global<uint32_t>(kWeaponDef);
    const uint32_t pm = Pm();
    if (at<uint32_t>(def, 0x708)) {
        at<uint32_t>(at<uint32_t>(pm, 0), 0x90) = 0;
        def = title_global<uint32_t>(kWeaponDef);
    }
    const bool empty = at<uint8_t>(at<uint32_t>(pm, 0), 0x8C) != 0;
    const uint32_t time = at<uint32_t>(def, empty ? 0x5F4 : 0x5F0);
    CallReg(&X86Context::ecx, empty ? 0x0C : 0x0B, kStartLegsAnim, {});
    at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = time;
    const uint32_t ps = at<uint32_t>(pm, 0);
    at<uint32_t>(ps, 0x84) = (at<uint32_t>(ps, 0x84) == 8 ? 1 : 0) + 5;
    PM_SetReloadDelay();
}

// the reload button and automatic reloads: with a start animation (def +0x708), the attack button (pm +0x8 1, not
// with pm +0x34 1) in states 7 and 5 asks to stop (8 and 6); none for a bipod weapon (type 3) while 0x0095f4dc is set
// unless set up and aimed (ps +0x2c 0x20, ps +0x88 at least 0x0083ed08), nor with ps +0x2c 0x10000; then by the state
// (the jump tables 0x002f0698 and 0x002f068c): nothing, the start animation's end (PM_ReloadStartDone), or a reload
// begun (PM_BeginWeaponReload) for the reload button (pm +0x9 8) when one is due (0x002bbdc0), or an empty clip with
// ammo left, not firing (state 3), not on a ladder with a move
void PM_CheckWeaponReload() {
    const uint32_t def = title_global<uint32_t>(kWeaponDef);
    const uint32_t pm = Pm();
    const uint32_t button = at<uint8_t>(pm, 0x09) & 8;
    bool reload = false;
    if (at<uint32_t>(def, 0x708)) {
        const uint32_t ps = at<uint32_t>(pm, 0);
        const uint32_t state = at<uint32_t>(ps, 0x84);
        if ((state == 7 || state == 5) && (at<uint8_t>(pm, 0x08) & 1) && !(at<uint8_t>(pm, 0x34) & 1)) {
            at<uint32_t>(ps, 0x84) = state == 7 ? 8 : 6;
        }
    }
    if (title_global<uint8_t>(0x0095F4DC) && at<uint32_t>(title_global<uint32_t>(kWeaponDef), 0x98) == 3) {
        const uint32_t ps = at<uint32_t>(pm, 0);
        if (!(at<uint8_t>(ps, 0x2C) & 0x20)) return;
        if (g(0x0083ED08) > at<float>(ps, 0x88)) return;
    }
    const uint32_t ps = at<uint32_t>(pm, 0);
    const uint32_t flags = at<uint32_t>(ps, 0x2C);
    if (flags & 0x10000) return;
    const uint32_t state = at<uint32_t>(ps, 0x84);
    uint32_t target = 0x002F060D;
    if (state - 1 <= 0x0D) target = title_global<uint32_t>(0x002F068C + title_global<uint8_t>(0x002F0698 + state - 1) * 4);
    if (target == 0x002F0686) return;
    if (target == 0x002F0603) {
        PM_ReloadStartDone();
        return;
    }
    const uint32_t wdef = at<uint32_t>(title_global<uint32_t>(kWeaponDefs), at<uint32_t>(ps, 0x80) * 4);
    const uint32_t ammo_slot = at<uint32_t>(wdef, 0x598);
    const uint32_t clip_slot = at<uint32_t>(wdef, 0x5A0);
    if (button && Call(0x002BBDC0, {})) reload = true;
    if (at<uint32_t>(ps, 0x280 + clip_slot * 4) == 0 && at<uint32_t>(ps, 0x110 + ammo_slot * 4) != 0 && state != 3) {
        if (!(flags & 1) || (at<uint8_t>(pm, 0x18) == 0 && at<uint8_t>(pm, 0x19) == 0)) {
            PM_BeginWeaponReload();
            return;
        }
    }
    if (reload) PM_BeginWeaponReload();
}

// a lean's eye offset (0x002d9cc0): for a lean amount (0x0083eafc none) the point moved sideways from the yaw by
// (0x0083eba8 - |lean|) * lean * dist, with the roll of that times roll (both by 0x0083edd8 into radians, SinCos)
void PM_LeanOffset(uint32_t point, float lean, float yaw, float roll, float dist) {
    if (lean == g(0x0083EAFC)) return;
    const float size = std::bit_cast<float>(Bits(lean) & 0x7FFFFFFFu);
    float t = g(0x0083EBA8) - size;
    t = t * lean;
    const float tilt = t * roll;
    GuestArray<float, 4> sc({});
    const uint32_t a = sc.addr();
    const float yaw_r = yaw * g(0x0083EDD8);
    CallRegs(0x000110F0, {{&X86Context::eax, a}, {&X86Context::ecx, a + 4}}, {Bits(yaw_r)});
    const float tilt_r = tilt * g(0x0083EDD8);
    CallRegs(0x000110F0, {{&X86Context::eax, a + 8}, {&X86Context::ecx, a + 12}}, {Bits(tilt_r)});
    const float sin1 = at<float>(a, 0), cos1 = at<float>(a, 4), sin2 = at<float>(a, 8), cos2 = at<float>(a, 12);
    const float fx = cos2 * sin1;
    const float cc = cos2 * cos1;
    const float fy = 0.0f - cc;
    const float fz = 0.0f - sin2;
    const float s = t * dist;
    const float dx = fx * s;
    const float x = dx + at<float>(point, 0);
    const float dy = fy * s;
    const float y = dy + at<float>(point, 4);
    const float dz = fz * s;
    const float z = dz + at<float>(point, 8);
    at<float>(point, 0) = x;
    at<float>(point, 4) = y;
    at<float>(point, 8) = z;
}

// the lean (ps +0x4c): the command's lean buttons (byte 5: 0x10 left, 0x20 right, not with ps +0x2c 0x400000 or
// 0x800000 for each, 0x4000 for both) standing or crouched on the ground or on a ladder; none in a scripted view or
// a set-up bipod; moved at msec times 0x0083f0a0 out or 0x0083f0a4 back, by 0x0083ec24 standing (else 0x0083eb24)
// up to that; then off a ladder a trace (the function given) from the eye to its lean offset (16, 20) cuts it to
// 1 - sqrt(1 - fraction)
void PM_UpdateLean(uint32_t cmd, uint32_t ps, uint32_t trace_fn) {
    const uint8_t buttons = at<uint8_t>(cmd, 0x05);
    int32_t dir = 0;
    if (buttons & 0x30) {
        const uint32_t flags = at<uint32_t>(ps, 0x2C);
        const int32_t stance = at<int32_t>(ps, 0x24);
        if (!(flags & 0x4000) && stance < 4 && (at<uint32_t>(ps, 0x60) != 0 || stance == 1)) {
            if ((buttons & 0x10) && !(flags & 0x400000)) dir = -1;
            if ((buttons & 0x20) && !(flags & 0x800000)) dir++;
        }
    }
    if (at<uint32_t>(ps, 0xC0) & 0x106000) {
        dir = 0;
    } else if (at<uint8_t>(ps, 0x2C) & 0x20) {
        const uint32_t wdef = at<uint32_t>(title_global<uint32_t>(kWeaponDefs), at<uint32_t>(ps, 0x80) * 4);
        if (at<uint32_t>(wdef, 0x98) == 3) dir = 0;
    }
    const uint32_t height = at<uint32_t>(ps, 0xA8);
    float scale = g(0x0083EB24);
    if (height != at<uint32_t>(ps, 0x424) && height == at<uint32_t>(ps, 0x420)) scale = g(0x0083EC24);
    float lean = at<float>(ps, 0x4C);
    const float msec = float(title_global<int32_t>(kPmlMsec));
    if (dir == 0) {
        if (lean > 0.0f) {
            float step = msec * g(0x0083F0A4);
            step = step * scale;
            lean = lean - step;
            if (0.0f > lean) lean = 0.0f;
        } else if (0.0f > lean) {
            float step = msec * g(0x0083F0A4);
            step = step * scale;
            lean = step + lean;
            if (lean > 0.0f) lean = 0.0f;
        }
    } else if (dir > 0) {
        if (scale > lean) {
            float step = msec * g(0x0083F0A0);
            step = step * scale;
            lean = step + lean;
        }
        if (lean > scale) lean = scale;
    } else {
        const float low = 0.0f - scale;
        if (lean > low) {
            float step = msec * g(0x0083F0A0);
            step = step * scale;
            lean = lean - step;
        }
        if (low > lean) lean = low;
    }
    at<float>(ps, 0x4C) = lean;
    if (lean == 0.0f || at<int32_t>(ps, 0x24) == 1) return;
    const float side = float(1 - (int32_t(Bits(lean)) < 0 ? 2 : 0));
    GuestArray<float, 8> start({});
    GuestArray<float, 4> end({});
    GuestArray<float, 4> mins({});
    GuestArray<float, 4> maxs({});
    GuestArray<uint32_t, 14> trace({});
    at<uint32_t>(trace.addr(), 0x30) = 0;
    at<uint32_t>(trace.addr(), 0x34) = 0;
    const float eye = at<float>(ps, 0xAC) + at<float>(ps, 0x08);
    at<float>(start.addr(), 0) = at<float>(ps, 0);
    at<float>(start.addr(), 4) = at<float>(ps, 4);
    at<float>(start.addr(), 8) = eye;
    at<float>(end.addr(), 0) = at<float>(ps, 0);
    at<float>(end.addr(), 4) = at<float>(ps, 4);
    at<float>(end.addr(), 8) = eye;
    PM_LeanOffset(end.addr(), side, std::bit_cast<float>(at<uint32_t>(ps, 0xA0)), 16.0f, 20.0f);
    at<uint32_t>(start.addr(), 12) = at<uint32_t>(start.addr(), 0);
    at<uint32_t>(end.addr(), 12) = at<uint32_t>(end.addr(), 0);
    for (int i = 0; i < 4; i++) {
        at<uint32_t>(mins.addr(), i * 4) = title_global<uint32_t>(0x003F48AC);
        at<uint32_t>(maxs.addr(), i * 4) = title_global<uint32_t>(0x0083ED78);
    }
    Call(trace_fn, {trace.addr(), start.addr(), mins.addr(), maxs.addr(), end.addr(), at<uint32_t>(ps, 0x7C), 0x0381C011});
    const double gap = X87(double(g(0x0083EB20)) - double(at<float>(trace.addr(), 0x20)));
    const double root = X87(std::sqrt(gap));
    const float most = float(X87(double(g(0x0083EB20)) - root));
    const float size = float(std::fabs(double(at<float>(ps, 0x4C))));
    if (size > most) {
        const float sign = float(1 - (int32_t(at<uint32_t>(ps, 0x4C)) < 0 ? 2 : 0));
        at<float>(ps, 0x4C) = sign * most;
    }
}

// the scale of the velocity after a hard landing: 0x0083eb24 up to 500 ms of slowdown, 0x0083eca0 from 1500, else
// lerped down by (ms - 0x0083ebec) * 0x0083eb4c * 0x0083066c
static float CrashLandScale(int32_t ms, float scale) {
    if (ms >= 0x5DC) return g(0x0083ECA0);
    float x = float(ms) - g(0x0083EBEC);
    x = x * g(0x0083EB4C);
    x = x * g(0x0083066C);
    return scale - x;
}

// a landing (Q3 PM_CrashLand), not underwater (pm +0x121 3): the fall's speed from pml's previous velocity
// (0x00960018), the height fallen (0x0096000c) and gravity (ps +0x48) on the x87, as delta^2 / 2g; damage 0..100
// between the thresholds 0x00934be0 and 0x0092bd68 (none on surface flag 1 or prone, halved at water level 2) and a
// view dip (0..24) above 0x0083eccc; with damage below 100 (not on surface flag 2) a slowdown (ps +0x30, 500 + 35 per
// point up to 2000, flag 0x100) scaling the velocity, else 0x0083ec3c; the fall event 0x74 plus the surface with
// the damage; without damage the step events for falls over 0x0083100c, or the land event with the dip
void PM_CrashLand() {
    const uint32_t pm = Pm();
    const uint8_t water = at<uint8_t>(pm, 0x121);
    if (water == 3) return;
    const float half = g(0x0083EB24);
    const float four = g(0x0083100C);
    const uint32_t ps = at<uint32_t>(pm, 0);
    const float vel = title_global<float>(0x00960018);
    const float gravity = float(at<int32_t>(ps, 0x48));
    const float a = 0.0f - gravity;
    float dist = title_global<float>(0x0096000C) - at<float>(ps, 0x08);
    const float acc = a * half;
    dist = dist * acc;
    float den = vel * vel;
    dist = dist * four;
    den = den - dist;
    if (0.0f > den) return;
    const float low = title_global<float>(0x00934BE0);
    const float high = title_global<float>(0x0092BD68);
    const double neg = -double(vel);
    const double root = X87(std::sqrt(double(den)));
    const double num = X87(neg - root);
    const double twice = X87(double(acc) + double(acc));
    const double t = X87(num / twice);
    const double ta = X87(t * double(a));
    const double v = X87(ta + double(vel));
    const double delta = X87(v * double(g(0x0083EB34)));
    const double sq = X87(delta * delta);
    const double g2 = X87(double(gravity) + double(gravity));
    const float fall = float(X87(sq / g2));
    const uint8_t surface = title_global<uint8_t>(0x0095FFE4);
    int32_t damage = 0;
    if (!(low >= high) && !(0.0f > low) && !(low >= fall) && !(surface & 1) && at<int32_t>(ps, 0x24) < 4) {
        if (fall >= high) {
            damage = 100;
        } else {
            float x = fall - low;
            const float range = high - low;
            x = x / range;
            x = x * g(0x0083EB90);
            damage = sse_cvtt(x);
            if (damage < 0) damage = 0;
            else if (damage > 100) damage = 100;
        }
    }
    if (water == 2) damage = sse_cvtt(float(damage) * half);
    const float dip_at = g(0x0083ECCC);
    int32_t dip = 0;
    if (!(dip_at >= fall)) {
        float s = fall - dip_at;
        s = s * g(0x0083EE7C);
        s = s + g(0x0083EB20);
        s = s * four;
        dip = sse_cvtt(s);
        if (dip > 0x18) dip = 0x18;
    }
    if (damage != 0) {
        if (damage < 100 && !(surface & 2)) {
            int32_t ms = damage * 0x23 + 0x1F4;
            float scale = half;
            if (ms > 0x7D0) {
                scale = g(0x0083ECA0);
                ms = 0x7D0;
            } else if (ms > 0x1F4) {
                scale = CrashLandScale(ms, scale);
            }
            at<int32_t>(ps, 0x30) = ms;
            uint32_t p = at<uint32_t>(pm, 0);
            at<uint32_t>(p, 0x2C) = at<uint32_t>(p, 0x2C) | 0x100;
            for (int i = 0; i < 3; i++) {
                p = at<uint32_t>(pm, 0);
                at<float>(p, 0x10 + i * 4) = at<float>(p, 0x10 + i * 4) * scale;
            }
        } else {
            const float slow = g(0x0083EC3C);
            at<float>(ps, 0x10) = at<float>(ps, 0x10) * slow;
            for (int i = 1; i < 3; i++) {
                const uint32_t p = at<uint32_t>(pm, 0);
                at<float>(p, 0x10 + i * 4) = at<float>(p, 0x10 + i * 4) * slow;
            }
        }
        const uint32_t flags = title_global<uint32_t>(0x0095FFE4);
        const uint32_t ev = 0x74 + ((flags & 0x2000) ? 0 : (uint32_t(int32_t(flags) >> 20) & 0x1F));
        CallRegs(0x002AD700, {{&X86Context::eax, at<uint32_t>(pm, 0)}, {&X86Context::ecx, ev}}, {uint32_t(damage)});
        return;
    }
    if (!(fall > four)) return;
    if (g(0x0083ED78) > fall) {
        CallReg(&X86Context::ecx, Call(0x002B6000, {}), 0x002B63F0, {});
        return;
    }
    if (dip_at > fall) {
        CallReg(&X86Context::ecx, Call(0x002B5FE0, {}), 0x002B63F0, {});
        return;
    }
    const float slow = g(0x0083EC3C);
    at<float>(ps, 0x10) = at<float>(ps, 0x10) * slow;
    for (int i = 1; i < 3; i++) {
        const uint32_t p = at<uint32_t>(pm, 0);
        at<float>(p, 0x10 + i * 4) = at<float>(p, 0x10 + i * 4) * slow;
    }
    const uint32_t ev = Call(0x002B5FC0, {});
    CallRegs(0x002AD700, {{&X86Context::eax, at<uint32_t>(pm, 0)}, {&X86Context::ecx, ev}}, {uint32_t(dip)});
}

// the ground trace's box trace (0x002ea190) from start to end with pm's box and mask, into trace
static void GroundTraceBox(uint32_t pm, uint32_t trace, uint32_t start, uint32_t end, uint32_t mask) {
    Call(0x002EA190, {trace, start, pm + 0x100, pm + 0x110, end, at<uint32_t>(at<uint32_t>(pm, 0), 0x7C), mask});
}

// the start (the origin up by 0x0083ef10) and end (down by 0x0083eb20) of the ground trace, copied from ps
static void GroundTracePoints(uint32_t ps, uint32_t start, uint32_t end) {
    for (int i = 0; i < 4; i++) at<uint32_t>(start, i * 4) = at<uint32_t>(ps, i * 4);
    at<float>(start, 8) = at<float>(start, 8) + g(0x0083EF10);
    for (int i = 0; i < 4; i++) at<uint32_t>(end, i * 4) = at<uint32_t>(ps, i * 4);
    at<float>(end, 8) = at<float>(end, 8) - g(0x0083EB20);
}

// the player in the air: no ground entity (ps +0x60), pml.groundPlane (0x0095ffb0) and pml.walking (0x0095ffac)
static void GroundTraceAir(uint32_t ps, uint32_t plane) {
    at<uint32_t>(ps, 0x60) = 0;
    title_global<uint32_t>(0x0095FFB0) = plane;
    title_global<uint32_t>(0x0095FFAC) = 0;
}

// the ground under the player (Q3 PM_GroundTrace): a trace down from the origin into pml.groundTrace (0x0095ffc0);
// stuck in solid (+0x3c) the player is nudged up (0x002e2f50) by steps of 0x0083eba8 from 0x0083ec78 and traced
// again, given up past 0x0083ebc4 (in the air, flag 0x2000 and ps +0x74 cleared); a trace that starts in solid
// (+0x3d) is retried from 0x0083eba8 above the origin and leaves the player in the air when it still does; nothing
// hit, moving away from a sloped plane (not mantling) or a plane steeper than 0x0083ed28 is the air; else walking,
// a landing (PM_CrashLand) from the air, the ground entity (+0x30) and its touch (0x002bcda0)
void PM_GroundTrace() {
    // the game's own frame (aligned to 16, 0x70 bytes): the trace, its start and end at their places in it and the
    // calls made at its depth, since the traces keep pointers into the frames
    struct Frame {
        uint32_t entry = t_ctx->esp;
        ~Frame() { t_ctx->esp = entry; }
    } frame;
    const uint32_t base = ((frame.entry - 4) & ~15u) - 0x70;
    t_ctx->esp = base;
    const uint32_t start = base + 0x10, end = base + 0x20, trace = base + 0x30;
    const uint32_t pm = Pm();
    const uint32_t mask = at<uint32_t>(pm, 0x5C);
    at<uint32_t>(trace, 0x30) = 0;
    at<uint32_t>(trace, 0x34) = 0;
    GroundTracePoints(at<uint32_t>(pm, 0), start, end);
    GroundTraceBox(pm, trace, start, end, mask);
    auto keep = [&]() {
        for (int i = 0; i < 16; i++) title_global<uint32_t>(0x0095FFC0 + i * 4) = at<uint32_t>(trace, i * 4);
    };
    keep();
    if (at<uint8_t>(trace, 0x3C)) {
        float height = g(0x0083EC78);
        while (true) {
            height = height + g(0x0083EBA8);
            at<float>(base, 0x0C) = height;
            Call(0x002E2F50, {Pm(), Bits(height)});
            const uint32_t p = Pm();
            GroundTracePoints(at<uint32_t>(p, 0), start, end);
            t_ctx->esp = base - 8;  // the nudge's two arguments are still on the stack
            kernel::G<uint32_t>(base - 8) = p;
            kernel::G<uint32_t>(base - 4) = Bits(height);
            GroundTraceBox(p, trace, start, end, mask);
            t_ctx->esp = base;
            keep();
            if (height > g(0x0083EBC4)) {
                const uint32_t q = Pm();
                GroundTraceAir(at<uint32_t>(q, 0), 0);
                at<uint32_t>(at<uint32_t>(q, 0), 0x2C) = at<uint32_t>(at<uint32_t>(q, 0), 0x2C) & 0xFFFFDFFFu;
                at<float>(at<uint32_t>(q, 0), 0x74) = 0.0f;
                break;
            }
            if (!at<uint8_t>(trace, 0x3C)) break;
        }
    }
    const uint32_t p = Pm();
    if (at<uint8_t>(trace, 0x3D)) {
        at<float>(start, 8) = at<float>(at<uint32_t>(p, 0), 0x08) + g(0x0083EBA8);
        GroundTraceBox(p, trace, start, end, at<uint32_t>(p, 0x5C));
        if (at<uint8_t>(trace, 0x3D)) {
            GroundTraceAir(at<uint32_t>(Pm(), 0), 0);
            return;
        }
        keep();
    }
    const uint32_t ps = at<uint32_t>(p, 0);
    if (at<float>(trace, 0x20) == g(0x0083EB20)) {
        GroundTraceAir(ps, 0);
        return;
    }
    const float nz = at<float>(trace, 0x18);
    if (!(at<uint8_t>(ps, 0x2C) & 0x10) && at<float>(ps, 0x18) > g(0x0083EAFC)) {
        float dot = at<float>(ps, 0x10) * at<float>(trace, 0x10);
        const float y = at<float>(ps, 0x14) * at<float>(trace, 0x14);
        dot = dot + y;
        const float z = at<float>(ps, 0x18) * nz;
        dot = dot + z;
        if (dot > g(0x0083EB98)) {
            GroundTraceAir(ps, 0);
            return;
        }
    }
    if (g(0x0083ED28) > nz) {
        GroundTraceAir(ps, 1);
        at<uint32_t>(at<uint32_t>(p, 0), 0x2C) = at<uint32_t>(at<uint32_t>(p, 0), 0x2C) & 0xFFFFDFFFu;
        at<float>(at<uint32_t>(p, 0), 0x74) = 0.0f;
        return;
    }
    title_global<uint32_t>(0x0095FFB0) = 1;
    title_global<uint32_t>(0x0095FFAC) = 1;
    if (at<uint32_t>(at<uint32_t>(p, 0), 0x60) == 0) PM_CrashLand();
    at<uint32_t>(at<uint32_t>(p, 0), 0x60) = at<uint32_t>(trace, 0x30);
    Call(0x002BCDA0, {at<uint32_t>(trace, 0x30)});
}

// the move in the air (Q3 PM_AirMove): friction, the flattened and normalized forward and right of pml (0x0095ff80,
// 0x0095ff8c), the wish direction from the command's moves, its speed by PM_CmdScale (0x002b62f0); accelerated
// toward it (rate at least 0x0083eb90, at most what is missing, on the ground divided by ps +0x478); clipped to the
// ground plane (overbounce 0x0083f1bc) when there is one; then PM_StepSlideMove with gravity, PM_SetMovementDir and
// 0x002e6260
void PM_AirMove() {
    // the calls are made at the game's own stack depth (its frame is 0x64 bytes): the slide move's traces keep
    // pointers into their frames, which must come out the same
    const uint32_t entry = t_ctx->esp;
    GuestArray<uint32_t, 12> cmd({});
    t_ctx->esp = entry - 0x64;
    Call(0x002C2F60, {});
    const uint32_t pm = Pm();
    const float fmove = float(at<int8_t>(pm, 0x18));
    const float smove = float(at<int8_t>(pm, 0x19));
    for (int i = 0; i < 11; i++) at<uint32_t>(cmd.addr(), i * 4) = at<uint32_t>(pm, 4 + i * 4);
    CallReg(&X86Context::eax, cmd.addr(), 0x002B62F0, {});
    const float scale = t_ctx->xmm[0].f[0];
    const float zero = 0.0f;
    title_global<float>(0x0095FF88) = zero;
    title_global<float>(0x0095FF94) = zero;
    {
        const float fy = title_global<float>(0x0095FF84);
        const float fx = title_global<float>(0x0095FF80);
        float sq = fy * fy;
        const float xx = fx * fx;
        sq = sq + xx;
        sq = sq + zero * zero;
        const float len = CrtSqrt(sq);
        if (!(len == g(0x0083EAFC))) {
            const float inv = g(0x0083EB20) / len;
            title_global<float>(0x0095FF80) = title_global<float>(0x0095FF80) * inv;
            const float y = title_global<float>(0x0095FF84) * inv;
            const float z = inv * g(0x0083EAFC);
            title_global<float>(0x0095FF84) = y;
            title_global<float>(0x0095FF88) = z;
        }
    }
    float rx = title_global<float>(0x0095FF8C);
    float ry = title_global<float>(0x0095FF90);
    {
        const double yy = X87(double(ry) * double(ry));
        const double xx = X87(double(rx) * double(rx));
        const double s = X87(yy + xx);
        const float sq = float(X87(s + double(zero * zero)));
        const float len = CrtSqrt(sq);
        if (!(len == g(0x0083EAFC))) {
            const float inv = g(0x0083EB20) / len;
            rx = rx * inv;
            ry = ry * inv;
            const float z = inv * g(0x0083EAFC);
            title_global<float>(0x0095FF8C) = rx;
            title_global<float>(0x0095FF90) = ry;
            title_global<float>(0x0095FF94) = z;
        }
    }
    const float ax = title_global<float>(0x0095FF80) * fmove;  // the forward and right as they now are
    float wx = rx * smove;
    wx = wx + ax;
    const float ay = title_global<float>(0x0095FF84) * fmove;
    float wy = ry * smove;
    wy = wy + ay;
    float sq = wy * wy;
    const float xx = wx * wx;
    sq = sq + xx;
    sq = sq + zero * zero;
    const float wishspeed = CrtSqrt(sq);
    float dx = wx, dy = wy, dz = 0.0f;
    if (!(wishspeed == g(0x0083EAFC))) {
        const float inv = g(0x0083EB20) / wishspeed;
        dx = inv * wx;
        dy = inv * wy;
        dz = inv * 0.0f;
    }
    float wish = wishspeed * scale;
    uint32_t ps = at<uint32_t>(pm, 0);
    const float cy = at<float>(ps, 0x14) * dy;
    float cur = at<float>(ps, 0x18) * dz;
    cur = cur + cy;
    const float cx = at<float>(ps, 0x10) * dx;
    cur = cur + cx;
    const float add = wish - cur;
    if (!(0.0f >= add)) {
        if (g(0x0083EB90) > wish) wish = g(0x0083EB90);
        float accel = title_global<float>(0x0095FFA4) * wish;
        if (accel > add) accel = add;
        if (at<uint32_t>(ps, 0x60)) {
            float k = g(0x0083EB20) / at<float>(ps, 0x478);
            k = k * accel;
            accel = k;
        }
        if (accel > add) accel = add;
        const float mx = accel * dx;
        at<float>(ps, 0x10) = mx + at<float>(ps, 0x10);
        ps = at<uint32_t>(pm, 0);
        const float my = accel * dy;
        at<float>(ps, 0x14) = my + at<float>(ps, 0x14);
        ps = at<uint32_t>(pm, 0);
        const float mz = accel * dz;
        at<float>(ps, 0x18) = mz + at<float>(ps, 0x18);
    }
    if (title_global<uint32_t>(0x0095FFB0)) {
        ps = at<uint32_t>(pm, 0);
        const float nx = title_global<float>(0x0095FFD0);
        const float ny = title_global<float>(0x0095FFD4) * at<float>(ps, 0x14);
        float back = nx * at<float>(ps, 0x10);
        back = back + ny;
        const float nz = title_global<float>(0x0095FFD8) * at<float>(ps, 0x18);
        back = back + nz;
        if (0.0f > back) back = back * g(0x0083F1BC);
        else back = back / g(0x0083F1BC);
        const float bx = nx * back;
        at<float>(ps, 0x10) = at<float>(ps, 0x10) - bx;
        const float by = title_global<float>(0x0095FFD4) * back;
        at<float>(ps, 0x14) = at<float>(ps, 0x14) - by;
        const float bz = title_global<float>(0x0095FFD8) * back;
        at<float>(ps, 0x18) = at<float>(ps, 0x18) - bz;
    }
    Call(0x002EC330, {1});
    PM_SetMovementDir();
    Call(0x002E6260, {});
}

// the view height lerp's fraction between two heights (0x002b5ed0: a in eax, b in ecx)
static float ViewHeightFrac(uint32_t a, uint32_t b) {
    CallRegs(0x002B5ED0, {{&X86Context::eax, a}, {&X86Context::ecx, b}}, {});
    return t_ctx->xmm[0].f[0];
}

// the bob cycle (ps +0x28, a byte) moved on by msec times rate
static uint32_t BobCycle(uint32_t ps, float rate) {
    float x = float(title_global<int32_t>(kPmlMsec));
    x = x * rate;
    const float old = float(at<int32_t>(ps, 0x28));
    x = x + old;
    return uint32_t(sse_cvtt(x)) & 0xFF;
}

// the footsteps (Q3 PM_Footsteps), not for a dead player (ps +0x24 4 or more): the speed along the ground (pm
// +0x124, on the x87); none in a scripted view; mantling in the air the cycle runs from the climb speed, otherwise in
// the air it waits for the stance to change; standing still (below 0x0083eb98) or on a ladder it is cleared below
// 0x0083eb20; else the cycle runs by the speed over the move's speed (strafe and backward scales, the stance's speed
// lerped while the view height moves) by a rate for the stance and crouch, with step events (PM_FootstepEvent)
void PM_Footsteps() {
    // the step events are called at the game's stack depth (its frame and saved registers, 0x14 bytes), as their
    // traces keep pointers into their frames
    struct Frame {
        uint32_t entry = t_ctx->esp;
        ~Frame() { t_ctx->esp = entry; }
    } frame;
    auto step_event = [&](uint32_t old, uint32_t now, uint32_t step) {
        t_ctx->esp = frame.entry - 0x14;
        CallRegs(0x002EBC80, {{&X86Context::eax, old}, {&X86Context::edx, step}}, {now});
        t_ctx->esp = frame.entry;
    };
    uint32_t pm = Pm();
    uint32_t ps = at<uint32_t>(pm, 0);
    if (at<int32_t>(ps, 0x24) >= 4) return;
    {
        const double vy = at<float>(ps, 0x14), vx = at<float>(ps, 0x10);
        const double xx = X87(vx * vx);
        const double yy = X87(vy * vy);
        const double s = X87(xx + yy);
        at<float>(pm, 0x124) = float(X87(std::sqrt(s)));
    }
    if (at<uint32_t>(ps, 0xC0) & 0x106000) return;
    const uint32_t height = at<uint32_t>(ps, 0xA8);
    const uint32_t stance = height == at<uint32_t>(ps, 0x424) ? 2 : (height == at<uint32_t>(ps, 0x420) ? 1 : 0);
    if (at<uint32_t>(ps, 0x60) == 0 && at<int32_t>(ps, 0x24) != 1) {
        const uint32_t flags = at<uint32_t>(ps, 0x2C);
        if (flags & 0x10) {
            if (Wrap(at<uint32_t>(pm, 0x04) - at<uint32_t>(ps, 0x70)) < 0x12C) return;
            const float vz = at<float>(ps, 0x18);
            float rate;
            if (!(flags & 0x80) && at<float>(ps, 0x4C) == g(0x0083EAFC)) {
                const float d = at<float>(ps, 0x434) * g(0x0083F21C);
                rate = vz / d;
                rate = rate * g(0x0083F034);
            } else {
                const float d = at<float>(ps, 0x430) * g(0x0083F21C);
                rate = vz / d;
                rate = rate * g(0x0083F064);
            }
            const uint32_t old = at<uint32_t>(ps, 0x28);
            at<uint32_t>(ps, 0x28) = BobCycle(ps, rate);
            step_event(old, at<uint32_t>(at<uint32_t>(Pm(), 0), 0x28), 1);
            pm = Pm();
        }
        if (stance == (at<uint32_t>(at<uint32_t>(pm, 0), 0x2C) & 3)) return;
    }
    ps = at<uint32_t>(pm, 0);
    const uint32_t flags = at<uint32_t>(ps, 0x2C);
    const uint32_t duck = flags & 0x80;
    const uint32_t prone = flags & 0x10000;
    if (g(0x0083EB98) > at<float>(pm, 0x124) || at<int32_t>(ps, 0x24) == 1) {
        if (g(0x0083EB20) > at<float>(pm, 0x124)) at<uint32_t>(ps, 0x28) = 0;
        return;
    }
    const int8_t fmove = at<int8_t>(pm, 0x18);
    const int8_t smove = at<int8_t>(pm, 0x19);
    float speed = float(at<int32_t>(ps, 0x50));
    const float one = g(0x0083EB20);
    if (fmove != 0) {
        if (smove != 0) {
            const float half = g(0x0083EB24);
            float x = at<float>(ps, 0x444) - one;
            x = x * g(0x0083EB58);
            x = x + one;
            x = x + one;
            x = x * speed;
            x = x * half;
            speed = x;
            if (fmove < 0) {
                float y = at<float>(ps, 0x448) + one;
                y = y * speed;
                y = y * half;
                speed = y;
            }
        } else if (fmove < 0) {
            speed = at<float>(ps, 0x448) * speed;
        }
    } else if (smove != 0) {
        float x = at<float>(ps, 0x444) - one;
        x = x * g(0x0083EB58);
        x = x + one;
        speed = x * speed;
    }
    float scale = at<float>(ps, duck ? 0x430 : (prone ? 0x438 : 0x434));
    scale = scale * speed;
    const uint32_t stand = at<uint32_t>(ps, 0x420), crouch = at<uint32_t>(ps, 0x424);
    const float f1 = ViewHeightFrac(crouch, stand);
    uint32_t kind = stance;  // 1 standing, 2 crouched, else lerping
    if (!(f1 == 0.0f)) {
        float a = one - f1;
        a = a * at<float>(ps, 0x440);
        const float b = at<float>(ps, 0x43C) * f1;
        a = a + b;
        scale = a * scale;
    } else {
        const float f2 = ViewHeightFrac(stand, crouch);
        if (!(f2 == 0.0f)) {
            float a = one - f2;
            a = a * at<float>(ps, 0x43C);
            const float b = at<float>(ps, 0x440) * f2;
            a = a + b;
            scale = a * scale;
        } else if (stance == 1) {
            scale = at<float>(ps, 0x43C) * scale;
        } else if (stance == 2) {
            scale = at<float>(ps, 0x440) * scale;
        }
    }
    float rate = at<float>(pm, 0x124) / scale;
    if (kind == 1) rate = rate * g(duck ? 0x0083F218 : 0x0083EC24);
    else if (kind == 2) rate = rate * g(duck ? 0x0083F214 : 0x0083F0C8);
    else if (at<uint8_t>(ps, 0x2C) & 0x40) rate = rate * g(duck ? 0x0083F210 : 0x0083F20C);
    else rate = rate * g(duck ? 0x0083F208 : 0x0083F204);
    const uint32_t step = Call(0x002B5EA0, {});
    const uint32_t old = at<uint32_t>(ps, 0x28);
    at<uint32_t>(ps, 0x28) = BobCycle(ps, rate);
    if (fmove == 0 && smove == 0) return;
    step_event(old, at<uint32_t>(at<uint32_t>(pm, 0), 0x28), step);
}

// the free fly (Q3 PM_NoclipMove): the view height and its target from 0x009341c4; friction (stopping below
// 0x0083eb20, control at least 0x0083eb90, by 0x0083ef90); the wish velocity from the command's three moves along
// pml's forward and right (unflattened), its speed by PM_CmdScale (0x002b62f0); accelerated (by 0x0083eef8, on the
// ground divided by ps +0x478); the origin moved by the velocity over the frame
void PM_NoclipMove() {
    const uint32_t pm = Pm();
    at<uint32_t>(at<uint32_t>(pm, 0), 0xA8) = title_global<uint32_t>(0x009341C4);
    at<uint32_t>(at<uint32_t>(pm, 0), 0x428) = title_global<uint32_t>(0x009341C4);
    const uint32_t ps = at<uint32_t>(pm, 0);
    {
        float sq = at<float>(ps, 0x10) * at<float>(ps, 0x10);
        const float yy = at<float>(ps, 0x14) * at<float>(ps, 0x14);
        sq = sq + yy;
        const float zz = at<float>(ps, 0x18) * at<float>(ps, 0x18);
        sq = sq + zz;
        const float speed = CrtSqrt(sq);
        if (g(0x0083EB20) > speed) {
            at<float>(ps, 0x10) = 0.0f;
            at<float>(at<uint32_t>(pm, 0), 0x14) = 0.0f;
            at<float>(at<uint32_t>(pm, 0), 0x18) = 0.0f;
        } else {
            float control = g(0x0083EB90);
            if (!(control > speed)) control = speed;
            float drop = title_global<float>(0x0095FFA4) * control;
            drop = drop * g(0x0083EF90);
            drop = drop + 0.0f;
            float now = speed - drop;
            if (0.0f > now) now = 0.0f;
            now = now / speed;
            at<float>(ps, 0x10) = at<float>(ps, 0x10) * now;
            uint32_t p = at<uint32_t>(pm, 0);
            at<float>(p, 0x14) = at<float>(p, 0x14) * now;
            p = at<uint32_t>(pm, 0);
            at<float>(p, 0x18) = at<float>(p, 0x18) * now;
        }
    }
    CallReg(&X86Context::eax, pm + 4, 0x002B62F0, {});
    const float scale = t_ctx->xmm[0].f[0];
    const float f = float(at<int8_t>(pm, 0x18));
    const float r = float(at<int8_t>(pm, 0x19));
    const float u = float(at<int8_t>(pm, 0x1A));
    const float ax = title_global<float>(0x0095FF80) * f;
    float wx = title_global<float>(0x0095FF8C) * r;
    wx = wx + ax;
    const float ay = title_global<float>(0x0095FF84) * f;
    float wy = title_global<float>(0x0095FF90) * r;
    wy = wy + ay;
    float wz = title_global<float>(0x0095FF94) * r;
    const float az = title_global<float>(0x0095FF88) * f;
    wz = wz + az;
    wz = u + wz;
    float sq = wy * wy;
    const float xx = wx * wx;
    sq = sq + xx;
    const float zz = wz * wz;
    sq = sq + zz;
    const float len = CrtSqrt(sq);
    float dx = wx, dy = wy, dz = wz;
    if (!(len == g(0x0083EAFC))) {
        const float inv = g(0x0083EB20) / len;
        dx = inv * wx;
        dy = inv * wy;
        dz = inv * wz;
    }
    float wish = len * scale;
    uint32_t p = at<uint32_t>(pm, 0);
    const float cy = at<float>(p, 0x14) * dy;
    float cur = at<float>(p, 0x18) * dz;
    cur = cur + cy;
    const float cx = at<float>(p, 0x10) * dx;
    cur = cur + cx;
    const float add = wish - cur;
    if (!(0.0f >= add)) {
        if (g(0x0083EB90) > wish) wish = g(0x0083EB90);
        float accel = title_global<float>(0x0095FFA4) * wish;
        accel = accel * g(0x0083EEF8);
        if (accel > add) accel = add;
        if (at<uint32_t>(p, 0x60)) {
            float k = g(0x0083EB20) / at<float>(p, 0x478);
            k = k * accel;
            accel = k;
        }
        if (accel > add) accel = add;
        const float mx = accel * dx;
        at<float>(p, 0x10) = mx + at<float>(p, 0x10);
        p = at<uint32_t>(pm, 0);
        const float my = accel * dy;
        at<float>(p, 0x14) = my + at<float>(p, 0x14);
        p = at<uint32_t>(pm, 0);
        const float mz = accel * dz;
        at<float>(p, 0x18) = mz + at<float>(p, 0x18);
    }
    const float frametime = title_global<float>(0x0095FFA4);
    for (int i = 0; i < 3; i++) {
        p = at<uint32_t>(pm, 0);
        const float step = at<float>(p, 0x10 + i * 4) * frametime;
        at<float>(p, i * 4) = step + at<float>(p, i * 4);
    }
}

// the friction of a free fly: speed slowed by frametime * control (at least 0x0083eb90) * 0x0083ef90
static void FlyFriction(uint32_t pm, float speed, float control) {
    float drop = title_global<float>(0x0095FFA4) * control;
    drop = drop * g(0x0083EF90);
    drop = drop + 0.0f;
    float now = speed - drop;
    if (0.0f > now) now = 0.0f;
    now = now / speed;
    for (int i = 0; i < 3; i++) {
        const uint32_t p = at<uint32_t>(pm, 0);
        at<float>(p, 0x10 + i * 4) = at<float>(p, 0x10 + i * 4) * now;
    }
}

// the flying move (0x002c8110, beside PM_NoclipMove): the view height from 0x009341c4; the jump and crouch
// buttons (pm +0x9 0x10 up, 0x20 down) add +-127 (as bytes) to the up move; still in the plane the velocity is the up
// move alone, slowed as from a speed of 0x0083ed88; else friction as for noclip; the wish velocity from the right
// (0x0095ff8c) and its turn to forward in the plane, the up move by 0x0083eba8; accelerated by 0x0083eef8 (on the
// ground divided by ps +0x478); the origin moved by the velocity over the frame
void PM_FlyMove() {
    const uint32_t pm = Pm();
    at<uint32_t>(at<uint32_t>(pm, 0), 0xA8) = title_global<uint32_t>(0x009341C4);
    at<uint32_t>(at<uint32_t>(pm, 0), 0x428) = title_global<uint32_t>(0x009341C4);
    const uint8_t buttons = at<uint8_t>(pm, 0x09);
    const uint8_t dir = uint8_t((buttons & 0x10) - (buttons & 0x20));
    const uint8_t push = uint8_t(int16_t(int8_t(dir)) * 0x7F);
    const uint8_t up = uint8_t(at<uint8_t>(pm, 0x1A) + push);
    at<uint8_t>(pm, 0x1A) = up;
    if (at<uint8_t>(pm, 0x18) == 0 && at<uint8_t>(pm, 0x19) == 0) {
        if (float(int8_t(up)) == 0.0f) {
            for (int i = 0; i < 3; i++) at<float>(at<uint32_t>(pm, 0), 0x10 + i * 4) = 0.0f;
        } else {
            const float speed = g(0x0083ED88);
            at<float>(at<uint32_t>(pm, 0), 0x14) = 0.0f;
            at<float>(at<uint32_t>(pm, 0), 0x10) = 0.0f;
            at<float>(at<uint32_t>(pm, 0), 0x18) = float(at<int8_t>(pm, 0x1A));
            FlyFriction(pm, speed, speed);
        }
    } else {
        const uint32_t ps = at<uint32_t>(pm, 0);
        float sq = at<float>(ps, 0x10) * at<float>(ps, 0x10);
        const float yy = at<float>(ps, 0x14) * at<float>(ps, 0x14);
        sq = sq + yy;
        const float zz = at<float>(ps, 0x18) * at<float>(ps, 0x18);
        sq = sq + zz;
        const float speed = CrtSqrt(sq);
        if (g(0x0083EB20) > speed) {
            for (int i = 0; i < 3; i++) at<float>(at<uint32_t>(pm, 0), 0x10 + i * 4) = 0.0f;
        } else {
            float control = g(0x0083EB90);
            if (!(control > speed)) control = speed;
            FlyFriction(pm, speed, control);
        }
    }
    CallReg(&X86Context::eax, pm + 4, 0x002B62F0, {});
    const float scale = t_ctx->xmm[0].f[0];
    const float r = float(at<int8_t>(pm, 0x19));
    const float f = float(at<int8_t>(pm, 0x18));
    const int32_t u = at<int8_t>(pm, 0x1A);
    const float rx = title_global<float>(0x0095FF8C);
    const float ry = title_global<float>(0x0095FF90);
    const float rz = title_global<float>(0x0095FF94);
    const float a = rz * 0.0f;
    float ty = a - ry;
    float tx = rx - a;
    const float b = ry * 0.0f;
    ty = ty * f;
    const float c = rx * 0.0f;
    float tz = b - c;
    tz = tz * f;
    float wx = rx * r;
    wx = wx + ty;
    const float zr = rz * r;
    tz = tz + zr;
    tx = tx * f;
    float wz = float(u) * g(0x0083EBA8);
    wz = wz + tz;
    const float yr = ry * r;
    const float wy = tx + yr;
    float sq = wy * wy;
    const float xx = wx * wx;
    sq = sq + xx;
    const float zz = wz * wz;
    sq = sq + zz;
    const float len = CrtSqrt(sq);
    float dx = wx, dy = wy, dz = wz;
    if (!(len == g(0x0083EAFC))) {
        const float inv = g(0x0083EB20) / len;
        dx = inv * wx;
        dy = inv * wy;
        dz = inv * wz;
    }
    const float wish = len * scale;
    uint32_t p = at<uint32_t>(pm, 0);
    const float cy = at<float>(p, 0x14) * dy;
    float cur = at<float>(p, 0x18) * dz;
    cur = cur + cy;
    const float cx = at<float>(p, 0x10) * dx;
    cur = cur + cx;
    const float add = wish - cur;
    if (!(0.0f >= add)) {
        float accel = g(0x0083EB90);
        if (!(accel > wish)) accel = wish;
        accel = accel * title_global<float>(0x0095FFA4);
        accel = accel * g(0x0083EEF8);
        if (accel > add) accel = add;
        if (at<uint32_t>(p, 0x60)) {
            float k = g(0x0083EB20) / at<float>(p, 0x478);
            k = k * accel;
            accel = k;
        }
        if (accel > add) accel = add;
        const float mx = accel * dx;
        at<float>(p, 0x10) = mx + at<float>(p, 0x10);
        p = at<uint32_t>(pm, 0);
        const float my = accel * dy;
        at<float>(p, 0x14) = my + at<float>(p, 0x14);
        p = at<uint32_t>(pm, 0);
        const float mz = accel * dz;
        at<float>(p, 0x18) = mz + at<float>(p, 0x18);
    }
    const float frametime = title_global<float>(0x0095FFA4);
    for (int i = 0; i < 3; i++) {
        p = at<uint32_t>(pm, 0);
        const float step = at<float>(p, 0x10 + i * 4) * frametime;
        at<float>(p, i * 4) = step + at<float>(p, i * 4);
    }
}

// the cooked grenade's bar (0x0095f8f0 +0x34): the time left and the whole fuse, both less 0x008fef44
static void CookBar(uint32_t ps, uint32_t def, int32_t shift) {
    const float whole = float(int32_t(at<uint32_t>(def, 0x618) - uint32_t(shift)));
    const uint32_t bar = at<uint32_t>(title_global<uint32_t>(0x0095F8F0), 0x34);
    if (!bar) return;
    at<float>(bar, 0x24) = float(int32_t(at<uint32_t>(ps, 0x3C) - uint32_t(shift)));
    at<float>(bar, 0x28) = whole;
}

// the weapon for a command (Q3 PM_Weapon), not while ps +0x2c 0x800: none for a dead player; nothing while ps +0xc0
// 0x6000; in a scripted view (0x100000) the ADS fraction and back to ready, the torso to idle; else the ADS fraction,
// the bar's full mark, a cooked grenade's fuse (def +0x94 1 with +0x6e4: event 0xb7 when lit, counting down by msec
// to the throw (ammo used, event 0xc6, PM_CheckWeaponEmptied), the fire time kept with the button held); then the
// state machine: button flag, ADS transition, weapon change, reload, melee, rechamber, full spread while moving on a
// ladder or prone or in states 0xa and 0xb, and the first of reload end, weapon timers, change end, grenade throw,
// three state pieces (0x002b4b30, 0x002b4ab0, 0x002b4a30), fire release, the check 0x002d5ba0 (not with
// 0x0095bf9c) and the fire itself
void PM_Weapon() {
    const uint32_t pm = Pm();
    uint32_t ps = at<uint32_t>(pm, 0);
    if (at<uint32_t>(ps, 0x2C) & 0x800) return;
    const bool no_fire = title_global<uint32_t>(0x0095BF9C) != 0;
    if (at<int32_t>(ps, 0x24) >= 4) {
        at<uint32_t>(ps, 0x80) = 0;
        return;
    }
    const uint32_t view = at<uint32_t>(ps, 0xC0);
    if (view & 0x6000) return;
    if (view & 0x106000) {
        PM_UpdateAimDownSightFrac();
        if (at<uint32_t>(at<uint32_t>(pm, 0), 0x84) != 0) CallReg(&X86Context::ecx, 0, kStartLegsAnim, {});
        at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = 0;
        at<uint32_t>(at<uint32_t>(pm, 0), 0x38) = 0;
        at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 0;
        if (at<uint8_t>(pm, 0x0A) == 0) return;
        const uint32_t p = at<uint32_t>(pm, 0);
        const uint32_t anim = IdleLegsAnim(p);
        if ((at<uint32_t>(p, 0x4EC) & 0xFFFFFDFFu) == anim) return;
        CallReg(&X86Context::ecx, anim, kStartLegsAnim, {});
        return;
    }
    PM_UpdateAimDownSightFrac();
    {
        const uint32_t bar = at<uint32_t>(title_global<uint32_t>(0x0095F8F0), 0x34);
        if (bar) {
            at<float>(bar, 0x24) = g(0x0083EB34);
            at<float>(bar, 0x28) = g(0x0083EB34);
        }
    }
    uint32_t def = title_global<uint32_t>(kWeaponDef);
    if (at<uint32_t>(def, 0x94) == 1) {
        const int32_t shift = title_global<int32_t>(0x008FEF44);
        ps = at<uint32_t>(pm, 0);
        if (at<uint32_t>(def, 0x6E4) && at<int32_t>(ps, 0x3C) >= at<int32_t>(def, 0x618)) {
            at<uint32_t>(ps, 0x3C) = at<uint32_t>(ps, 0x3C) - 10;
            CookBar(at<uint32_t>(pm, 0), title_global<uint32_t>(kWeaponDef), shift);
            AddEvent(at<uint32_t>(pm, 0), 0xB7);
            def = title_global<uint32_t>(kWeaponDef);
        }
        ps = at<uint32_t>(pm, 0);
        const int32_t left = at<int32_t>(ps, 0x3C);
        if (left > 0) {
            if (at<uint32_t>(def, 0x6E4) && left < at<int32_t>(def, 0x618)) {
                at<uint32_t>(ps, 0x3C) = uint32_t(left) - title_global<uint32_t>(kPmlMsec);
                CookBar(at<uint32_t>(pm, 0), title_global<uint32_t>(kWeaponDef), shift);
                def = title_global<uint32_t>(kWeaponDef);
            }
            ps = at<uint32_t>(pm, 0);
            if (at<int32_t>(ps, 0x3C) <= 0) {
                CallReg(&X86Context::ecx, at<uint32_t>(ps, 0x80), 0x002BC630, {1});
                AddEvent(at<uint32_t>(pm, 0), 0xC6);
                at<uint32_t>(at<uint32_t>(pm, 0), 0x38) = 0;
                at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = 0x640;
                PM_CheckWeaponEmptied();
                return;
            }
            if ((at<uint8_t>(pm, 0x08) & 1) && at<uint32_t>(def, 0x9C) != 4) {
                const uint32_t msec = title_global<uint32_t>(kPmlMsec);
                if (Wrap(at<uint32_t>(ps, 0x38) - msec) <= 0) at<uint32_t>(ps, 0x38) = msec + 1;
            }
        }
    }
    const uint32_t held = Call(0x002C24D0, {});
    Call(0x002C25E0, {});
    Call(0x002C2380, {});
    Call(0x002F0530, {});
    Call(0x002DB680, {held});
    if (Call(0x002C28F0, {held})) return;
    const uint32_t now = Pm();
    ps = at<uint32_t>(now, 0);
    const uint32_t flags = at<uint32_t>(ps, 0x2C);
    const bool moving = at<uint8_t>(now, 0x18) != 0 || at<uint8_t>(now, 0x19) != 0;
    const uint32_t state = at<uint32_t>(ps, 0x84);
    if (((flags & 1) && moving) || ((flags & 0x10000) && moving) || state == 0x0A || state == 0x0B)
        at<uint32_t>(ps, 0x4F0) = title_global<uint32_t>(0x0083EB8C);
    if (held == 0 && (at<uint32_t>(ps, 0x34) != 0 || at<uint32_t>(ps, 0x38) != 0)) return;
    if (Call(0x002EE6A0, {held})) return;
    if (Call(0x002C20E0, {})) return;
    if (Call(0x002BBE40, {})) return;
    if (Call(0x002F0AE0, {})) return;
    if (Call(0x002B4B30, {})) return;
    if (Call(0x002B4AB0, {})) return;
    if (Call(0x002B4A30, {})) return;
    if (at<uint32_t>(at<uint32_t>(Pm(), 0), 0x80) == 0) return;
    if (Call(0x002F0EF0, {held})) return;
    if (no_fire) return;
    if (Call(0x002D5BA0, {})) return;
    Call(0x002F0D40, {held});
}
// a bounce off the plane (Q3 PM_ClipVelocity's backoff): the dot product scaled by 0x0083f1bc when below 0, else
// by 0x0083f1b8
static float OverClip(float dot) {
    if (0.0f > dot) return dot * g(0x0083F1BC);
    return dot * g(0x0083F1B8);
}

// the player slid along what it hits in this frame's move (Q3 PM_SlideMove): with gravity the end velocity falls by
// ps +0x48 times pml.frametime (0x0095ffa4) and the velocity by half that, clipped to pml.groundPlane's normal
// (0x0095ffd0); up to 4 traces (0x002ea190) from the origin by velocity times the time left, each touch reported
// (0x002bcda0), each plane hit (up to 8, the first the ground's and the velocity's direction) clipped against in
// turn, a crease of two planes followed along their cross product and a third plane stopping the player; the end
// velocity kept with gravity, the first velocity with a move timer (ps +0x30); nonzero when it hit something
uint32_t PM_SlideMove(uint32_t gravity) {
    // the game's own frame (aligned to 16, 0x164 bytes and three registers): the trace, its end and the planes at
    // their places in it and the calls made at its depth, since the traces keep pointers into the frames
    struct Frame {
        uint32_t entry = t_ctx->esp;
        ~Frame() { t_ctx->esp = entry; }
    } frame;
    const uint32_t base = ((frame.entry - 4) & ~15u) - 0x170;
    t_ctx->esp = base;
    const uint32_t trace = base + 0x90, end = base + 0xD0, planes = base + 0xF0;
    uint32_t pm = Pm();
    at<uint32_t>(trace, 0x30) = 0;
    at<uint32_t>(trace, 0x34) = 0;
    uint32_t ps = at<uint32_t>(pm, 0);
    float primal[3] = {at<float>(ps, 0x10), at<float>(ps, 0x14), at<float>(ps, 0x18)};
    float endv[3] = {0.0f, 0.0f, 0.0f};
    if (gravity) {
        const float fall = float(int32_t(at<uint32_t>(ps, 0x48))) * title_global<float>(0x0095FFA4);
        endv[0] = at<float>(ps, 0x10);
        endv[1] = at<float>(ps, 0x14);
        endv[2] = at<float>(ps, 0x18) - fall;
        const float sum = at<float>(ps, 0x18) + endv[2];
        at<float>(ps, 0x18) = sum * g(0x0083EB24);
        primal[2] = endv[2];
        if (title_global<uint32_t>(0x0095FFB0)) {
            ps = at<uint32_t>(pm, 0);
            const float nx = title_global<float>(0x0095FFD0);
            const float ny = title_global<float>(0x0095FFD4);
            const float nz = title_global<float>(0x0095FFD8);
            const float yy = at<float>(ps, 0x14) * ny;
            const float xx = at<float>(ps, 0x10) * nx;
            const float xy = xx + yy;
            const float zz = at<float>(ps, 0x18) * nz;
            const float back = OverClip(xy + zz);
            const float bx = back * nx;
            at<float>(ps, 0x10) = at<float>(ps, 0x10) - bx;
            const float by = back * ny;
            at<float>(ps, 0x14) = at<float>(ps, 0x14) - by;
            const float bz = back * nz;
            at<float>(ps, 0x18) = at<float>(ps, 0x18) - bz;
        }
    }
    float time_left = title_global<float>(0x0095FFA4);
    int32_t numplanes = 0;
    if (title_global<uint32_t>(0x0095FFB0)) {
        at<float>(planes, 0) = title_global<float>(0x0095FFD0);
        at<float>(planes, 4) = title_global<float>(0x0095FFD4);
        at<float>(planes, 8) = title_global<float>(0x0095FFD8);
        numplanes = 1;
    }
    CallRegs(0x002A3240, {{&X86Context::eax, at<uint32_t>(pm, 0) + 0x10}, {&X86Context::esi, planes + uint32_t(numplanes) * 16}},
             {});
    x87_pop(*t_ctx);
    numplanes++;
    auto plane = [&](int32_t i, uint32_t off) -> float& { return at<float>(planes + uint32_t(i) * 16, off); };
    uint32_t bump = 0;
    for (; bump < 4; bump++) {
        for (uint32_t k = 0; k < 3; k++) {
            ps = at<uint32_t>(pm, 0);
            const float move = at<float>(ps, 0x10 + k * 4) * time_left;
            at<float>(end, k * 4) = move + at<float>(ps, k * 4);
        }
        ps = at<uint32_t>(pm, 0);
        Call(0x002EA190, {trace, ps, pm + 0x100, pm + 0x110, end, at<uint32_t>(ps, 0x7C), at<uint32_t>(pm, 0x5C)});
        if (at<uint8_t>(trace, 0x3C)) {
            at<float>(at<uint32_t>(Pm(), 0), 0x18) = 0.0f;
            return 1;
        }
        pm = Pm();
        if (at<float>(trace, 0x20) > 0.0f) {
            for (uint32_t k = 0; k < 3; k++) at<float>(at<uint32_t>(pm, 0), k * 4) = at<float>(trace, k * 4);
        }
        if (at<float>(trace, 0x20) == g(0x0083EB20)) break;
        Call(0x002BCDA0, {at<uint32_t>(trace, 0x30)});
        const float lost = at<float>(trace, 0x20) * time_left;
        time_left = time_left - lost;
        if (numplanes >= 8) {
            ps = at<uint32_t>(pm, 0);
            at<float>(ps, 0x18) = 0.0f;
            at<float>(at<uint32_t>(pm, 0), 0x14) = 0.0f;
            at<float>(at<uint32_t>(pm, 0), 0x10) = 0.0f;
            return 1;
        }
        const float nx = at<float>(trace, 0x10), ny = at<float>(trace, 0x14), nz = at<float>(trace, 0x18);
        // the same plane hit again: nudged out along its normal
        bool same = false;
        for (int32_t i = 0; i < numplanes; i++) {
            const float a = plane(i, 4) * ny;
            const float b = plane(i, 0) * nx;
            const float ab = b + a;
            const float c = nz * plane(i, 8);
            const float d = ab + c;
            if (d > g(0x0083EE20)) {
                same = true;
                break;
            }
        }
        if (same) {
            ps = at<uint32_t>(pm, 0);
            at<float>(ps, 0x10) = nx + at<float>(ps, 0x10);
            ps = at<uint32_t>(pm, 0);
            at<float>(ps, 0x14) = at<float>(ps, 0x14) + ny;
            ps = at<uint32_t>(pm, 0);
            at<float>(ps, 0x18) = at<float>(ps, 0x18) + nz;
            continue;
        }
        plane(numplanes, 0) = nx;
        plane(numplanes, 4) = ny;
        plane(numplanes, 8) = nz;
        numplanes++;
        ps = at<uint32_t>(pm, 0);
        for (int32_t i = 0; i < numplanes; i++) {
            const double zz = X87(double(plane(i, 8)) * double(at<float>(ps, 0x18)));
            const double xx = X87(double(plane(i, 0)) * double(at<float>(ps, 0x10)));
            const double zx = X87(zz + xx);
            const double yy = X87(double(plane(i, 4)) * double(at<float>(ps, 0x14)));
            const double into = X87(zx + yy);
            if (!(into < title_global<double>(0x0083F1B0) || into != into)) continue;
            const float hit = 0.0f - float(into);
            if (hit > title_global<float>(0x00960000)) title_global<float>(0x00960000) = hit;
            ps = at<uint32_t>(pm, 0);
            const float px = plane(i, 0), py = plane(i, 4), pz = plane(i, 8);
            // the velocity and the end velocity clipped to plane i
            const float vz = at<float>(ps, 0x18) * pz;
            const float vx = at<float>(ps, 0x10) * px;
            const float vzx = vz + vx;
            const float vy = at<float>(ps, 0x14) * py;
            float back = OverClip(vzx + vy);
            const float bx = px * back;
            const float by = back * py;
            const float bz = pz * back;
            float cx = at<float>(ps, 0x10) - bx;
            float cy = at<float>(ps, 0x14) - by;
            float cz = at<float>(ps, 0x18) - bz;
            const float ex0 = endv[0] * px;
            const float ey0 = endv[1] * py;
            const float exy = ex0 + ey0;
            const float ez0 = endv[2] * pz;
            back = OverClip(exy + ez0);
            const float ebx = back * px;
            float ex = endv[0] - ebx;
            const float eby = back * py;
            const float ebz = back * pz;
            float ey = endv[1] - eby;
            float ez = endv[2] - ebz;
            for (int32_t j = 0; j < numplanes; j++) {
                if (j == i) continue;
                const double dx = X87(double(cx) * double(plane(j, 0)));
                const double dy = X87(double(cy) * double(plane(j, 4)));
                const double dxy = X87(dx + dy);
                const double dz = X87(double(cz) * double(plane(j, 8)));
                const double d = X87(dxy + dz);
                if (!(d < title_global<double>(0x0083F1B0) || d != d)) continue;
                const float qx = plane(j, 0), qy = plane(j, 4), qz = plane(j, 8);
                // clipped again to plane j
                const float tx = cx * qx;
                const float ty = cy * qy;
                const float txy = tx + ty;
                const float tz = cz * qz;
                back = OverClip(txy + tz);
                const float cbx = back * qx;
                cx = cx - cbx;
                const float cby = qy * back;
                cy = cy - cby;
                const float cbz = qz * back;
                cz = cz - cbz;
                const float sx = ex * qx;
                const float sy = ey * qy;
                const float sxy = sx + sy;
                const float sz = ez * qz;
                back = OverClip(sxy + sz);
                const float sbx = back * qx;
                ex = ex - sbx;
                const float sbz = back * qz;
                const float sby = back * qy;
                ez = ez - sbz;
                ey = ey - sby;
                // still into plane i: along the crease of the two planes
                const float uy = cy * py;
                const float uz = cz * pz;
                const float uyz = uy + uz;
                const float ux = cx * px;
                const float u = uyz + ux;
                if (u >= 0.0f) continue;
                const float l1a = py * qz, l1b = pz * qy;
                const float l2a = pz * qx, l2b = px * qz;
                const float l0a = px * qy, l0b = py * qx;
                float dirx = l1a - l1b;
                float diry = l2a - l2b;
                float dirz = l0a - l0b;
                const float xx2 = dirx * dirx, yy2 = diry * diry, zz2 = dirz * dirz;
                const float xy2 = xx2 + yy2;
                const float sq = xy2 + zz2;
                float len = sq;
                if (!(sq == g(0x0082E680) || sq != sq)) {
                    // the game's sqrt by rsqrtss and one Newton step; the recompiled rsqrtss is exact, and so is this one
                    const float r = 1.0f / std::sqrt(sq);
                    const float a = sq * r;
                    const float b = a * r;
                    float c = g(0x0082E660) - b;
                    c = c * a;
                    len = c * g(0x0082E670);
                }
                if (!(len == 0.0f)) {
                    dirx = dirx / len;
                    diry = diry / len;
                    dirz = dirz / len;
                }
                ps = at<uint32_t>(pm, 0);
                const float wy = at<float>(ps, 0x14) * diry;
                const float wz = at<float>(ps, 0x18) * dirz;
                const float wyz = wy + wz;
                const float wx = dirx * at<float>(ps, 0x10);
                const float w = wyz + wx;
                cx = dirx * w;
                cy = diry * w;
                cz = dirz * w;
                const float fy = diry * endv[1];
                const float fz = dirz * endv[2];
                const float fyz = fy + fz;
                const float fx = dirx * endv[0];
                const float f = fyz + fx;
                ex = dirx * f;
                ey = diry * f;
                ez = dirz * f;
                // a third plane: stopped
                for (int32_t k = 0; k < numplanes; k++) {
                    if (k == i || k == j) continue;
                    const float kx = plane(k, 0) * cx;
                    const float ky = plane(k, 4) * cy;
                    const float kxy = kx + ky;
                    const float kz = cz * plane(k, 8);
                    const float kd = kxy + kz;
                    if (!(kd >= g(0x0083EBF8))) {
                        ps = at<uint32_t>(pm, 0);
                        at<float>(ps, 0x18) = 0.0f;
                        at<float>(at<uint32_t>(pm, 0), 0x14) = 0.0f;
                        at<float>(at<uint32_t>(pm, 0), 0x10) = 0.0f;
                        return 1;
                    }
                }
            }
            at<float>(at<uint32_t>(pm, 0), 0x10) = cx;
            at<float>(at<uint32_t>(pm, 0), 0x14) = cy;
            at<float>(at<uint32_t>(pm, 0), 0x18) = cz;
            endv[0] = ex;
            endv[1] = ey;
            endv[2] = ez;
            break;
        }
    }
    if (gravity) {
        for (uint32_t k = 0; k < 3; k++) at<float>(at<uint32_t>(pm, 0), 0x10 + k * 4) = endv[k];
    }
    ps = at<uint32_t>(pm, 0);
    if (at<uint32_t>(ps, 0x30)) {
        for (uint32_t k = 0; k < 3; k++) at<float>(at<uint32_t>(pm, 0), 0x10 + k * 4) = primal[k];
    }
    return bump != 0;
}

// a velocity clipped to a trace's plane (+0x10) with PM_ClipVelocity's overclip, the dot product summed x, y, z
static void StepClipXYZ(uint32_t ps, uint32_t trace) {
    const float nx = at<float>(trace, 0x10), ny = at<float>(trace, 0x14), nz = at<float>(trace, 0x18);
    const float yy = ny * at<float>(ps, 0x14);
    const float xx = nx * at<float>(ps, 0x10);
    const float xy = xx + yy;
    const float zz = nz * at<float>(ps, 0x18);
    const float back = OverClip(xy + zz);
    const float bx = nx * back;
    at<float>(ps, 0x10) = at<float>(ps, 0x10) - bx;
    const float by = ny * back;
    at<float>(ps, 0x14) = at<float>(ps, 0x14) - by;
    const float bz = nz * back;
    at<float>(ps, 0x18) = at<float>(ps, 0x18) - bz;
}

// the same, the dot product summed y, z, x
static void StepClipYZX(uint32_t ps, uint32_t trace) {
    const float nx = at<float>(trace, 0x10), ny = at<float>(trace, 0x14), nz = at<float>(trace, 0x18);
    const float yy = ny * at<float>(ps, 0x14);
    const float zz = nz * at<float>(ps, 0x18);
    const float yz = yy + zz;
    const float xx = at<float>(ps, 0x10) * nx;
    const float back = OverClip(yz + xx);
    const float bx = nx * back;
    at<float>(ps, 0x10) = at<float>(ps, 0x10) - bx;
    const float by = ny * back;
    at<float>(ps, 0x14) = at<float>(ps, 0x14) - by;
    const float bz = nz * back;
    at<float>(ps, 0x18) = at<float>(ps, 0x18) - bz;
}

// the move with steps (Q3 PM_StepSlideMove): PM_SlideMove; when it hit something on the ground, or mantling
// (flag 0x2000, up to ps +0x74 plus 0x0083f05c), the move is tried again from a step up (0x0083eb00, 0x0083eb98
// with flag 1) and stepped back down (and 0x0083eef8 more on the ground), kept when it went further (by
// 0x0083eb88) than the plain one or the mantle is not done; a step onto an entity with +0x23c set is undone; a
// mantle's rise is limited to its height (the speed of a jump to it); a step of more than half a unit, unless
// prone or blocked (0x002e2a30), is the event 0x91 with its height clamped to -16..24, slows the velocity and with
// more than 3 units on the ground and a footstep sound advances the bob cycle (ps +0x28) with its footstep event
void PM_StepSlideMove(uint32_t gravity) {
    // the game's own frame (aligned to 16, 0xb4 bytes and three registers): the trace, the points and velocities
    // at their places in it and the calls made at its depth, since the traces keep pointers into the frames
    struct Frame {
        uint32_t entry = t_ctx->esp;
        ~Frame() { t_ctx->esp = entry; }
    } frame;
    const uint32_t base = ((frame.entry - 4) & ~15u) - 0xC0;
    t_ctx->esp = base;
    const uint32_t start_o = base + 0x20, down_o = base + 0x30, down_v = base + 0x40, down = base + 0x50;
    const uint32_t start_v = base + 0x60, trace = base + 0x70, up = base + 0xB0;
    uint32_t pm = Pm();
    uint32_t ps = at<uint32_t>(pm, 0);
    at<uint32_t>(trace, 0x30) = 0;
    at<uint32_t>(trace, 0x34) = 0;
    float delta = 0.0f;
    bool ground;
    const uint32_t flags0 = at<uint32_t>(ps, 0x2C);
    if (flags0 & 0x10) {
        at<uint32_t>(ps, 0x2C) = flags0 & 0xFFFFDFFFu;
        ground = false;
        at<float>(at<uint32_t>(pm, 0), 0x74) = 0.0f;
    } else if (title_global<uint32_t>(0x0095FFB0)) {
        ground = true;
    } else {
        ground = false;
        if ((flags0 & 0x2000) && at<uint32_t>(ps, 0x30)) {
            at<uint32_t>(ps, 0x2C) = at<uint32_t>(ps, 0x2C) & 0xFFFFDFFFu;
            at<float>(at<uint32_t>(pm, 0), 0x74) = 0.0f;
        }
    }
    ps = at<uint32_t>(pm, 0);
    for (int i = 0; i < 3; i++) at<float>(start_o, i * 4) = at<float>(ps, i * 4);
    for (int i = 0; i < 3; i++) at<float>(start_v, i * 4) = at<float>(ps, 0x10 + i * 4);
    const uint32_t hit = Call(0x002EAC90, {gravity});
    pm = Pm();
    ps = at<uint32_t>(pm, 0);
    const uint32_t flags = at<uint32_t>(ps, 0x2C);
    float step_size = (flags & 1) ? g(0x0083EB98) : g(0x0083EB00);
    bool mantle = false;
    const float start_z = at<float>(start_o, 8);
    if (!at<uint32_t>(ps, 0x60)) {
        if ((flags & 0x2000) && at<uint32_t>(ps, 0x30)) {
            at<uint32_t>(ps, 0x2C) = at<uint32_t>(ps, 0x2C) & 0xFFFFDFFFu;
            at<float>(at<uint32_t>(pm, 0), 0x74) = 0.0f;
        }
        bool up_ok = false;
        if (hit) {
            ps = at<uint32_t>(pm, 0);
            if (at<uint32_t>(ps, 0x2C) & 0x2000) {
                const float top = at<float>(ps, 0x74) + g(0x0083F05C);
                if (top > start_z) {
                    const float full = start_z + g(0x0083EB00);
                    step_size = g(0x0083EB00);
                    if (full > top) {
                        step_size = top - start_z;
                        if (g(0x0083EB20) > step_size) return;
                    }
                    mantle = true;
                    up_ok = true;
                }
            }
        }
        if (!up_ok) {
            ps = at<uint32_t>(pm, 0);
            if (!(at<uint8_t>(ps, 0x2C) & 0x10)) return;
            if (!(at<float>(ps, 0x18) > g(0x0083EAFC))) return;
        }
    }
    ps = at<uint32_t>(pm, 0);
    at<float>(down_o, 8) = at<float>(ps, 8);
    for (int i = 0; i < 3; i++) at<float>(down_v, i * 4) = at<float>(ps, 0x10 + i * 4);
    at<float>(down_o, 0) = at<float>(ps, 0);
    at<float>(down_o, 4) = at<float>(ps, 4);
    const float dx = at<float>(ps, 0) - at<float>(start_o, 0);
    const float dy = at<float>(ps, 4) - at<float>(start_o, 4);
    if (hit) {
        const float raised = start_z + step_size;
        at<float>(up, 0) = at<float>(start_o, 0);
        at<float>(up, 4) = at<float>(start_o, 4);
        at<float>(up, 8) = raised + g(0x0083EB20);
        Call(0x002EA190, {trace, start_o, pm + 0x100, pm + 0x110, up, at<uint32_t>(ps, 0x7C), at<uint32_t>(pm, 0x5C)});
        const float one = g(0x0083EB20);
        const float room = step_size + one;
        const float went = room * at<float>(trace, 0x20);
        delta = went - one;
        if (one > delta) {
            delta = 0.0f;
        } else {
            pm = Pm();
            at<float>(at<uint32_t>(pm, 0), 0) = at<float>(up, 0);
            at<float>(at<uint32_t>(pm, 0), 4) = at<float>(up, 4);
            const float z = at<float>(start_o, 8) + delta;
            at<float>(at<uint32_t>(pm, 0), 8) = z;
            for (int i = 0; i < 3; i++) at<float>(at<uint32_t>(pm, 0), 0x10 + i * 4) = at<float>(start_v, i * 4);
            Call(0x002EAC90, {gravity});
        }
        pm = Pm();
    }
    if (ground || !(delta == 0.0f)) {
        at<float>(down, 0) = at<float>(at<uint32_t>(pm, 0), 0);
        at<float>(down, 4) = at<float>(at<uint32_t>(pm, 0), 4);
        float z = at<float>(at<uint32_t>(pm, 0), 8) - delta;
        if (ground) z = z - g(0x0083EEF8);
        at<float>(down, 8) = z;
        ps = at<uint32_t>(pm, 0);
        Call(0x002EA190, {trace, ps, pm + 0x100, pm + 0x110, down, at<uint32_t>(ps, 0x7C), at<uint32_t>(pm, 0x5C)});
        const uint32_t num = at<uint32_t>(trace, 0x30);
        if (num) {
            const uint32_t index = num & 0xFFF;
            uint32_t ent = 0;
            if (int32_t(index) < 0x540 && (num >> 12) == title_global<uint32_t>(0x0097A96C + index * 8))
                ent = title_global<uint32_t>(0x0097A968 + index * 8);
            if (at<uint32_t>(ent, 0x23C)) {
                pm = Pm();
                for (int i = 0; i < 3; i++) at<float>(at<uint32_t>(pm, 0), i * 4) = at<float>(down_o, i * 4);
                for (int i = 0; i < 3; i++) at<float>(at<uint32_t>(pm, 0), 0x10 + i * 4) = at<float>(down_v, i * 4);
                return;
            }
        }
        pm = Pm();
        if (g(0x0083EB20) > at<float>(trace, 0x20)) {
            for (int i = 0; i < 3; i++) at<float>(at<uint32_t>(pm, 0), i * 4) = at<float>(trace, i * 4);
            StepClipXYZ(at<uint32_t>(pm, 0), trace);
        } else if (!(delta == 0.0f)) {
            ps = at<uint32_t>(pm, 0);
            at<float>(ps, 8) = at<float>(ps, 8) - delta;
        }
    }
    ps = at<uint32_t>(pm, 0);
    // the stepped move against the plain one, along the velocity
    const float ox = at<float>(ps, 0) - at<float>(start_o, 0);
    const float oy = at<float>(ps, 4) - at<float>(start_o, 4);
    const float sx = ox * at<float>(ps, 0x10);
    const float sy = at<float>(ps, 0x14) * oy;
    const float stepped = sy + sx;
    const float py = at<float>(ps, 0x14) * dy;
    const float px = dx * at<float>(ps, 0x10);
    const float pxy = py + px;
    const float plain = pxy + g(0x0083EB88);
    bool use_down = plain >= stepped;
    if (!use_down) {
        if (!mantle) goto event;
        const float top = at<float>(ps, 0x74) + g(0x0083F05C);
        use_down = at<float>(ps, 8) >= top;
    }
    if (use_down) {
        for (int i = 0; i < 3; i++) at<float>(at<uint32_t>(pm, 0), i * 4) = at<float>(down_o, i * 4);
        for (int i = 0; i < 3; i++) at<float>(at<uint32_t>(pm, 0), 0x10 + i * 4) = at<float>(down_v, i * 4);
        if (ground) {
            at<float>(down, 0) = at<float>(at<uint32_t>(pm, 0), 0);
            at<float>(down, 4) = at<float>(at<uint32_t>(pm, 0), 4);
            at<float>(down, 8) = at<float>(at<uint32_t>(pm, 0), 8) - g(0x0083EEF8);
            ps = at<uint32_t>(pm, 0);
            Call(0x002EA190, {trace, ps, pm + 0x100, pm + 0x110, down, at<uint32_t>(ps, 0x7C), at<uint32_t>(pm, 0x5C)});
            pm = Pm();
            if (g(0x0083EB20) > at<float>(trace, 0x20)) {
                for (int i = 0; i < 3; i++) at<float>(at<uint32_t>(pm, 0), i * 4) = at<float>(trace, i * 4);
                StepClipYZX(at<uint32_t>(pm, 0), trace);
            }
        }
    }
    if (mantle) {
        ps = at<uint32_t>(pm, 0);
        const float rise = at<float>(ps, 8) - at<float>(down_o, 8);
        if (rise > 0.0f) {
            const float above = at<float>(ps, 0x74) + g(0x0083F05C);
            const float left = above - at<float>(ps, 8);
            if (g(0x0083EBF8) > left) {
                at<float>(ps, 0x18) = 0.0f;
            } else {
                const double grav = double(int32_t(at<uint32_t>(ps, 0x48)));
                const double twice = X87(double(left) + double(left));
                const double product = X87(grav * twice);
                const double speed = X87(std::sqrt(product));
                if (double(at<float>(ps, 0x18)) > speed) at<float>(ps, 0x18) = float(speed);
            }
        }
    }
event:
    if (!ground) return;
    pm = Pm();
    ps = at<uint32_t>(pm, 0);
    if (at<int32_t>(ps, 0x24) >= 4) return;
    if (!CallRegs(0x002E2A30, {{&X86Context::eax, start_o}, {&X86Context::esi, start_v}}, {})) return;
    pm = Pm();
    ps = at<uint32_t>(pm, 0);
    const double rose = X87(double(at<float>(ps, 8)) - double(at<float>(down_o, 8)));
    const float rose_f = float(rose);
    const double size = std::fabs(rose);
    if (!(size > double(g(0x0083EB24)))) return;
    const float rounded = rose_f + g(0x0083EB24);
    int32_t height = sse_cvtt(rounded);
    if (height == 0) return;
    if (height < -16) height = -16;
    else if (height > 24) height = 24;
    const uint32_t slot = at<uint32_t>(ps, 0xC4) & 3;
    at<uint32_t>(ps, 0xC8 + slot * 4) = 0x91;
    at<uint32_t>(ps, 0xD8 + (at<uint32_t>(ps, 0xC4) & 3) * 4) = uint32_t(height + 0x80) & 0xFF;
    at<uint32_t>(ps, 0xC4) = at<uint32_t>(ps, 0xC4) + 1;
    ps = at<uint32_t>(pm, 0);
    const float climbed = at<float>(ps, 8) - at<float>(start_o, 8);
    const float climb = std::bit_cast<float>(std::bit_cast<uint32_t>(climbed) & 0x7FFFFFFFu);
    const float part = climb / step_size;
    float scale = g(0x0083EB20) - part;
    scale = scale * g(0x0083EBC0);
    scale = scale + g(0x0083F200);
    at<float>(ps, 0x10) = scale * at<float>(ps, 0x10);
    ps = at<uint32_t>(pm, 0);
    at<float>(ps, 0x14) = at<float>(ps, 0x14) * scale;
    ps = at<uint32_t>(pm, 0);
    at<float>(ps, 0x18) = at<float>(ps, 0x18) * scale;
    const int32_t steps = height < 0 ? -height : height;
    if (steps <= 3) return;
    ps = at<uint32_t>(pm, 0);
    if (!at<uint32_t>(ps, 0x60)) return;
    if (!Call(0x002B5EA0, {})) return;
    int32_t half = steps / 2;
    if (half > 4) half = 4;
    const int32_t old = at<int32_t>(ps, 0x28);
    float bob = float(half) * g(0x0083F1FC);
    bob = bob + g(0x0083F1F8);
    bob = bob + float(old);
    at<uint32_t>(ps, 0x28) = uint32_t(sse_cvtt(bob)) & 0xFF;
    CallRegs(0x002EBC80, {{&X86Context::eax, uint32_t(old)}, {&X86Context::edx, 1}},
             {at<uint32_t>(at<uint32_t>(Pm(), 0), 0x28)});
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

DECOMP_FUNC(002F0450) {
    ctx.eax = decomp::PM_WeaponCheckAmmo();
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

DECOMP_FUNC(002C24D0) {
    ctx.eax = decomp::PM_UpdateWeaponTimers();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002AD430) {
    decomp::PM_UpdateAimDownSightFlag();
    decomp::ReturnCdecl(ctx);
}

// the saved origin in eax, the saved velocity in esi
DECOMP_FUNC(002E2A30) {
    ctx.eax = decomp::PM_ProneUndoBlockedMove(ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002EC2E0) {
    decomp::PM_StartReload();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002AD580) {
    decomp::PM_SetProneMeleeFlag();
    decomp::ReturnCdecl(ctx);
}

// the weapon in eax, the player state in edi, the slot in esi
DECOMP_FUNC(002B54C0) {
    ctx.eax = decomp::PM_SetSlotWeapon(ctx.eax, ctx.edi, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002B4CB0) {
    ctx.eax = decomp::PM_CancelWeaponStateToIdle();
    decomp::ReturnCdecl(ctx);
}

// the player state in eax, the yaw in xmm0, the trace argument on the stack
DECOMP_FUNC(002E2E40) {
    ctx.eax = decomp::PM_CheckProneTurn(ctx.eax, ctx.xmm[0].f[0], decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the pmove in esi, PmoveSingle's argument on the stack; edi kept on the stack as the game does, so that PmoveSingle
// runs at the game's stack depth (code below it keeps pointers into its frame)
DECOMP_FUNC(002F1C80) {
    const uint32_t arg = decomp::Arg(ctx, 0);
    ctx.esp -= 4;
    kernel::G<uint32_t>(ctx.esp) = ctx.edi;
    decomp::Pmove(ctx.esi, arg);
    ctx.esp += 4;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002DB680) {
    decomp::PM_CheckWeaponMelee(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// held in eax
DECOMP_FUNC(002C21F0) {
    decomp::PM_SetWeaponFireTimers(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C2B40) {
    decomp::PM_UpdateStaminaMeter();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002CDFF0) {
    decomp::PM_ReduceWalkSpeed();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002EBAF0) {
    decomp::PM_FoliageSounds();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C2380) {
    decomp::PM_CheckWeaponChange();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C25E0) {
    decomp::PM_Weapon_CheckAdsTransition();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C28F0) {
    ctx.eax = decomp::PM_UpdateWeaponRechamber(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002EE940) {
    decomp::PM_BeginWeaponReload();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C2C80) {
    ctx.eax = decomp::PM_CheckJump();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002F0D40) {
    decomp::PM_WeaponFire(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002F0EF0) {
    ctx.eax = decomp::PM_CheckFireButtonRelease(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the current and the new weapon on the stack
DECOMP_FUNC(002BC120) {
    decomp::PM_BeginWeaponChange(int32_t(decomp::Arg(ctx, 0)), int32_t(decomp::Arg(ctx, 1)));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C2690) {
    decomp::PM_ReloadAmmoAtTime();
    decomp::ReturnCdecl(ctx);
}

// the command on the stack; the scale in xmm0
DECOMP_FUNC(002B60A0) {
    const float scale = decomp::PM_WalkCmdScale(decomp::Arg(ctx, 0));
    ctx.xmm[0] = {};
    ctx.xmm[0].f[0] = scale;
    decomp::ReturnCdecl(ctx);
}

// refill on the stack; busy in eax
DECOMP_FUNC(002EE6A0) {
    ctx.eax = decomp::PM_UpdateWeaponReload(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002BBE40) {
    ctx.eax = decomp::PM_FinishWeaponChange();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002AC840) {
    decomp::PM_UpdateAimDownSightFrac();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002CE160) {
    decomp::PM_SetMovementDir();
    decomp::ReturnCdecl(ctx);
}

// the old bob cycle in eax, the new one on the stack, step in edx
DECOMP_FUNC(002EBC80) {
    decomp::PM_FootstepEvent(ctx.eax, decomp::Arg(ctx, 0), ctx.edx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002BBA50) {
    decomp::PM_UpdateWeaponSpread();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002F0AE0) {
    ctx.eax = decomp::PM_UpdateGrenadeThrow();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002E27D0) {
    decomp::PM_CheckAimDownSight();
    decomp::ReturnCdecl(ctx);
}

// the weapon in eax, the player state in ecx; 1 when it was owned
DECOMP_FUNC(002B5530) {
    ctx.eax = decomp::BG_RemoveWeaponFromSlot(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002F0530) {
    decomp::PM_CheckWeaponReload();
    decomp::ReturnCdecl(ctx);
}

// the command in eax, the player state in edi, the trace function on the stack
DECOMP_FUNC(002DC3B0) {
    decomp::PM_UpdateLean(ctx.eax, ctx.edi, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the point in esi, the lean in xmm1; the yaw, the roll and the distance on the stack
DECOMP_FUNC(002D9CC0) {
    decomp::PM_LeanOffset(ctx.esi, ctx.xmm[1].f[0], decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1), decomp::ArgF(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002BC990) {
    decomp::PM_CrashLand();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002EBEF0) {
    decomp::PM_GroundTrace();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002ED650) {
    decomp::PM_AirMove();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002ECC80) {
    decomp::PM_Footsteps();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C84E0) {
    decomp::PM_NoclipMove();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C8110) {
    decomp::PM_FlyMove();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002F1220) {
    decomp::PM_Weapon();
    decomp::ReturnCdecl(ctx);
}

// gravity on the stack
DECOMP_FUNC(002EAC90) {
    ctx.eax = decomp::PM_SlideMove(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// gravity on the stack
DECOMP_FUNC(002EC330) {
    decomp::PM_StepSlideMove(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the height on the stack
DECOMP_FUNC(002BCCC0) {
    decomp::PM_StartJump(decomp::ArgF(ctx, 0));
    decomp::ReturnCdecl(ctx);
}
