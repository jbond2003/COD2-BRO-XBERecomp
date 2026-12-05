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

// the height on the stack
DECOMP_FUNC(002BCCC0) {
    decomp::PM_StartJump(decomp::ArgF(ctx, 0));
    decomp::ReturnCdecl(ctx);
}
