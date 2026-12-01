// Field of view (the F10 panel). cg_fov (vmCvar value at 0x94C3E8; 70 by default, horizontal degrees on a 4:3
// picture) is set through Cvar_SetValue (0x29FDD0, cdecl name, float) once a frame from the client frame, again when a
// level start put the default back. The gun has a scene of its own set up with the view's fov_y (R_RenderView loads
// viewParms fov_y at 0x2475DE): at a wider fov it would shrink and show what the game's 70 keeps off screen, so its
// fov_y is narrowed back by the fov's factor at the hip, blended to the view's own while aiming down the sights.
// The gun's own setting (View Model Field of View) takes the game's 70's place there, from the hip only: aimed, the
// gun is drawn as the game draws it, which is what its sights are lined up for.
//
// Aiming narrows the view to the weapon's own angle whatever cg_fov is (CG_GetViewFov 0x27A7B0: cg_fov less a share
// of its way to the weapon's adsZoomFov, def +0x624), so at 110 a rifle's 50 is over twice the zoom the game meant.
// With Aim Down Sights Zoom scaled, the function is asked for the game's 70 and its answer is widened by the chosen
// field of view over 70 (the tangents'), so every view between the hip and the sights is as much wider as the hip's.
// A weapon that keeps a view of its own from the hip (def +0x848: a tank's gun, a mounted one) is left as it is.
//
// The gun's scene has a near plane of half a unit (nglSetPerspective 0x61CE0: fov_y, near, far, from 0x2475EF). The
// arms and the stock reach nearer the eye than that, and what the plane cuts off them is out of the picture at 70; a
// wider view of the gun brought the cut into the picture. The plane is brought nearer by as much as the gun's view
// is wider, which leaves the cut where it was on the screen. Down the sights it is the game's own again.
// Addresses after CoD2-BRO-Native-Loader (GPL-2.0-or-later, THIRD_PARTY_NOTICES.md).

#include <algorithm>
#include <cmath>
#include <cstring>

#include "common/options.h"
#include "cpu/x86_ops.h"
#include "game/ultrawide.h"
#include "gpu/backend.h"
#include "kernel/kernel.h"

namespace {

constexpr uint32_t kFovValue = 0x94C3E8;    // cg_fov's vmCvar value
constexpr uint32_t kCvarSetValue = 0x29FDD0;
constexpr uint32_t kFovName = 0x8398C8;     // "cg_fov" in the image
constexpr uint32_t kRefdefFovY = 0x972BA4;  // cg.refdef fov_y
constexpr uint32_t kZoom = 0x9725D8;        // 0 at the hip to 1 down the sights
constexpr uint32_t kEngineFrame = 0x9028E0;
constexpr float kGameFov = 70.0f;
constexpr float kHalfRadians = 3.14159265f / 360.0f;

float F(uint32_t a) { return kernel::G<float>(a); }

uint32_t g_set_frame = 0;
float g_view_fov = 0.0f;   // the view's field of view as CG_GetViewFov last gave it (0: not yet)
float g_aim_wider = 1.0f;  // how much wider than the game's own the view has been made while aiming (1: not)

constexpr uint32_t kViewWeapon = 0x2BC750;  // the def of the weapon the view is of (the player's, a turret's)
constexpr uint32_t kDefOwnFov = 0x848;      // the field of view it keeps from the hip, 0 for cg_fov

// tangent of a field of view's half angle over that of the game's 70
float Widen(float degrees) { return std::tan(degrees * kHalfRadians) / std::tan(kGameFov * kHalfRadians); }

constexpr uint32_t kGunPerspectiveReturn = 0x2475F4;  // R_RenderView, back from giving the gun's scene its view
constexpr float kGunNear = 0.5f;

// how much nearer than the game's own the gun scene's near plane is (1: where it was)
float GunNearer() {
    float wider = std::max(Widen(float(game::ClampGunFov(game::Opt().gun_fov))), 1.0f);
    float zoom = std::clamp(F(kZoom), 0.0f, 1.0f);
    if (!std::isfinite(zoom)) zoom = 0.0f;
    return 1.0f + (wider - 1.0f) * (1.0f - zoom);
}

void ApplyFov(X86Context& ctx) {
    float wanted = float(game::ClampFov(game::Opt().fov));
    float current = F(kFovValue);
    uint32_t frame = kernel::R32(kEngineFrame);
    // cgame is up (its vmCvar has a value) and has had a few frames to pick up the last set
    if (current > 0 && current != wanted && frame - g_set_frame > 10) {
        uint32_t bits;
        std::memcpy(&bits, &wanted, 4);
        kernel::CallGuest(ctx, kCvarSetValue, {kFovName, bits});
        g_set_frame = frame;
    }
}

}  // namespace

X86_EXTERN_FUNC(__imp__sub_002F1E60);

namespace game {
void UpdatePrompts();  // src/game/prompts.cpp
void UpdateHints(X86Context& ctx);  // src/game/hints.cpp
void RunCommands(X86Context& ctx);  // src/game/pad_layout.cpp
void UpdatePcSettings(X86Context& ctx);  // src/game/pc_settings.cpp
void UpdateGameOptions(X86Context& ctx);  // src/game/game_options.cpp
float GunBlurEnd();  // src/game/sights.cpp
float GunBlurClear();
}

// the client frame, once a frame from the main loop, in menus and in play
X86_FUNC(sub_002F1E60) {
    game::WideNextFrame();
    __imp__sub_002F1E60(ctx, base);
    X86HostFp host_fp;
    ApplyFov(ctx);
    // the renderer puts what is around the sight picture out of focus by how far the player aims down the sights
    // (gpu::g_dof), and the gun nearest the eye by the same (gpu::g_gun_blur)
    float aim = std::clamp(F(kZoom), 0.0f, 1.0f);
    if (!std::isfinite(aim)) aim = 0.0f;
    gpu::g_dof.store(game::Opt().ads_dof ? aim : 0.0f, std::memory_order_relaxed);
    gpu::g_gun_blur.store(game::Opt().gun_blur ? aim : 0.0f, std::memory_order_relaxed);
    // (the blur's end is in near planes of the gun's scene, 30 unless the gun has its own, and counts on the game's
    // plane)
    float reach = game::GunBlurEnd(), nearer = GunNearer();
    if (nearer != 1.0f) reach = (reach > 0 ? reach : 30.0f) * nearer;
    gpu::g_gun_reach.store(reach, std::memory_order_relaxed);
    gpu::g_gun_clear.store(game::GunBlurClear(), std::memory_order_relaxed);
    // no SMAA over the front end ([0x95F8F8], null in a level): it softened the menus' sharp text
    gpu::g_smaa_off.store(kernel::R32(0x95F8F8) != 0, std::memory_order_relaxed);
    game::UpdatePrompts();
    game::UpdateHints(ctx);
    game::UpdatePcSettings(ctx);
    game::UpdateGameOptions(ctx);
    game::RunCommands(ctx);
}

// CG_GetViewFov: the view's field of view, in xmm0
X86_EXTERN_FUNC(__imp__sub_0027A7B0);
X86_FUNC(sub_0027A7B0) {
    float wanted = F(kFovValue);
    bool scaled = game::Opt().ads_fov_scaled && wanted > 0 && wanted != kGameFov;
    g_aim_wider = 1.0f;
    if (!scaled) {
        __imp__sub_0027A7B0(ctx, base);
        g_view_fov = ctx.xmm[0].f[0];
        return;
    }
    kernel::G<float>(kFovValue) = kGameFov;
    __imp__sub_0027A7B0(ctx, base);
    kernel::G<float>(kFovValue) = wanted;
    float own = ctx.xmm[0].f[0];
    X86HostFp host_fp;
    uint32_t def = kernel::CallGuest(ctx, kViewWeapon, {});
    float wider = Widen(wanted);
    bool keeps = def && F(def + kDefOwnFov) > 0;
    float fov = std::atan(std::tan(own * kHalfRadians) * wider) / kHalfRadians;
    if (keeps || !std::isfinite(fov) || !(own > 0 && own < 179.0f)) fov = own;
    else {
        // (At rest the answer is the game's 70. It is so for the first half of the way into an aim too, the view
        // narrowing only from halfway: the gun's scene is told of the widening there as well, or it was drawn by the
        // whole wide view until halfway and jumped, small then growing back on the way out: a player's report.)
        if (own == kGameFov) fov = wanted;
        g_aim_wider = wider;
    }
    ctx.xmm[0].f[0] = fov;
    g_view_fov = fov;
}

// nglSetPerspective: the view of the scene being set up
X86_EXTERN_FUNC(__imp__sub_00061CE0);
X86_FUNC(sub_00061CE0) {
    if (kernel::R32(ctx.esp) == kGunPerspectiveReturn) {
        X86HostFp host_fp;
        float& near_plane = kernel::G<float>(ctx.esp + 8);
        if (near_plane == kGunNear) near_plane = kGunNear / GunNearer();
    }
    __imp__sub_00061CE0(ctx, base);
}

// R_RenderView, the gun scene's fov_y just loaded into ecx
void GunFov(X86Context& ctx, uint8_t*) {
    game::WideScene();  // (its scene has the frame's shape on a window wider than 16:9: src/game/ultrawide.cpp)
    float wanted = float(game::ClampFov(game::Opt().fov));
    float gun = float(game::ClampGunFov(game::Opt().gun_fov));
    if (wanted == kGameFov && gun == kGameFov) return;
    X86HostFp host_fp;
    float zoom = std::clamp(F(kZoom), 0.0f, 1.0f);
    float view = std::tan(F(kRefdefFovY) * kHalfRadians);
    // From the hip the gun's own setting, whatever the view's; down the sights the view the game aims with. The hip's
    // is taken from the view as it is now, not as it is at rest: between an aim and rest the view is narrower than at
    // rest, and by the resting view the gun was drawn too large for that moment (a player's report).
    float now = g_view_fov > 1.0f && g_view_fov < 179.0f ? g_view_fov : wanted;
    float hip = view / Widen(now) * Widen(gun), aimed = view / g_aim_wider;
    float fov_y = std::atan(hip * (1.0f - zoom) + aimed * zoom) / kHalfRadians;
    if (!std::isfinite(fov_y) || fov_y <= 0) return;
    std::memcpy(&ctx.ecx, &fov_y, 4);
}
