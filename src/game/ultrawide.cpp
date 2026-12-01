// A level's picture drawn for the window's own shape, or for the one picked in the settings (Aspect Ratio).
//
// The console draws a 640 by 480 frame for a 4:3 or a 16:9 TV, and the port showed it as a 16:9 picture: on a wider
// window black was left at both sides, on a 16:10 one above and below. In a level the frame is now drawn for the
// picture's shape, from 16:10 to 32:9, and shown as a picture of it (the toolkit's app::g_frame_shape):
//  - the view sees more at the sides on a wider picture and less on a narrower one, as much above and below as ever.
//    CG_CalcFov's fov_x, just before it is kept (0x284A26, xmm0 in degrees; what is in view is told by it), and the
//    shape the renderer makes the view's projection with: R_RenderView hands it 16:9 or 4:3 (nglSetAspectRatio 0x61CC0
//    from 0x2473C6, the scene's +0x3BC), and the gun's scene, made after it, begins with the shape the world's
//    scene has by then (set again where src/game/fov.cpp's hook is);
//  - what is drawn flat over it (the HUD, the pause menu, every text) keeps its shape: the x of its vertices is
//    drawn in toward the middle (out from it on a narrower picture) as they are written (the runs
//    src/game/mirror_hud.cpp tells of), which leaves it in a 16:9 block in the middle of the picture. A picture that
//    goes from one side of the frame to the other (a fade, a cutscene's bar, a flash) still does; one as tall as the
//    frame that reaches a side (the black beside a scope) keeps that side;
//  - the HUD's own things (the compass, the stance, the ammunition, the lines at the top left) are as far from the
//    screen's sides as on a 16:9 one: each of its widgets that lies in the left or the right part of the frame is
//    drawn that much further out to begin with (WideEdgeShift, from src/game/menu_mouse.cpp's draws). The ones in
//    the middle (a hint, a prompt) stay in the middle.
// Out of a level (the menus, a movie, a loading screen, a mission's start screen) the picture is a 16:9 one as before.
// With 4:3 picked the console is told it has a 4:3 TV (app::g_asked_shape) and everything is its own 4:3 picture.

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdlib>
#include <iterator>

#include "app/app.h"
#include "common/options.h"
#include "cpu/x86_ops.h"
#include "game/ultrawide.h"
#include "kernel/kernel.h"

namespace game {

namespace {

constexpr uint32_t kScene = 0x90259C;        // the scene being set up; +0x3BC its shape, +0x3B8 its projection is to be made
constexpr uint32_t kWideTv = 0x948F64;      // not 0: the game draws for a 16:9 TV (the view's shape, a few of the HUD's places)
constexpr float kWide = 16.0f / 9.0f, kLeast = 16.0f / 10.0f, kMost = 32.0f / 9.0f;
// Options::aspect's shapes, 0 the window's own (21:9 is a 3440 by 1440 monitor's)
constexpr float kShapes[] = {0.0f, 4.0f / 3.0f, 16.0f / 10.0f, 16.0f / 9.0f, 43.0f / 18.0f, 32.0f / 9.0f};
constexpr float kSame = 0.04f;   // a window this near the shape picked (2560 by 1080 with 21:9) is filled
constexpr float kNone = 0.01f;   // of 16:9: a picture that is 16:9 but for a pixel stays as it was
constexpr float kMiddle = 320.0f, kWidth = 640.0f, kHeight = 480.0f;
constexpr uint32_t kVertexWords = 6, kQuadWords = kVertexWords * 4;

std::atomic<float> g_factor{1.0f};    // how much wider than 16:9 the level's frame is drawn
std::atomic<uint32_t> g_count{2};     // the client's frames
std::atomic<uint32_t> g_frame{0};     // the one in which a level's view was last set up
std::atomic<uint32_t> g_held{0};      // the one in which a mission's start screen was last up

float Picked() { return kShapes[std::min<uint32_t>(Opt().aspect, uint32_t(std::size(kShapes)) - 1)]; }

// how much wider than 16:9 a level's frame is to be drawn now (less than 1: narrower)
float Wanted() {
    static const float test = [] {  // the harness has no window
        const char* e = std::getenv("COD2_SHAPE");
        return e ? float(std::atof(e)) : 0.0f;
    }();
    float window = test > 0 ? test : app::g_window_shape.load(std::memory_order_relaxed);
    float shape = Picked();
    if (!(shape > 0) || (window > 0 && std::fabs(window / shape - 1.0f) < kSame)) shape = window;
    if (!app::Widescreen() || !std::isfinite(shape) || !(shape > 0)) return 1.0f;
    float factor = std::clamp(shape, kLeast, kMost) / kWide;
    if (std::fabs(factor - 1.0f) < kNone) return 1.0f;
    if (g_count.load(std::memory_order_relaxed) - g_held.load(std::memory_order_relaxed) <= 1) return 1.0f;
    return factor;
}

}  // namespace

void WideHold() { g_held.store(g_count.load(std::memory_order_relaxed), std::memory_order_relaxed); }

void WideNextFrame() {
    g_count.fetch_add(1, std::memory_order_relaxed);
    // the shape picked, told to the toolkit; and the game, which asked the console for its TV's shape once at its
    // start, is told again whenever the answer is another
    app::g_asked_shape.store(Picked(), std::memory_order_relaxed);
    bool wide = app::Widescreen();
    if ((kernel::R32(kWideTv) != 0) != wide) kernel::G<uint32_t>(kWideTv) = wide ? 1 : 0;
}

// (the flat things of a frame are written after its view is set up, some of them in the next frame's beginning)
float WideFactor() {
    uint32_t since = g_count.load(std::memory_order_relaxed) - g_frame.load(std::memory_order_relaxed);
    return since <= 1 ? g_factor.load(std::memory_order_relaxed) : 1.0f;
}

void UpdateWideFrame() {
    float factor = WideFactor();
    app::g_frame_shape.store(factor != 1 ? factor * kWide : 0.0f, std::memory_order_relaxed);
}

void WideScene() {
    float factor = WideFactor();
    uint32_t scene = kernel::R32(kScene);
    if (factor == 1 || !scene) return;
    // (set, not multiplied: the gun's scene begins with the shape the world's scene was left with, not with 16:9
    // anew, and multiplied a second time its gun was drawn too narrow)
    kernel::G<float>(scene + 0x3BC) = kWide * factor;
    kernel::G<uint8_t>(scene + 0x3B8) = 1;
}

float WideEdgeShift(float left, float right) {
    // (WideFlat draws x in to the middle by 1 / factor: moved out by this first, a thing comes to rest as far from
    // the picture's side as it is from a 16:9 picture's)
    constexpr float kLeftPart = 256.0f, kRightPart = kWidth - kLeftPart;
    float factor = WideFactor();
    if (factor == 1 || !(right >= left)) return 0.0f;
    float out = kMiddle * (factor - 1);
    return right <= kLeftPart ? -out : left >= kRightPart ? out : 0.0f;
}

float WideLineShift(float left, float right) {
    constexpr float kSame = 4.0f, kLeftMost = 128.0f, kRightLeast = kWidth - kLeftMost;
    float factor = WideFactor();
    if (factor == 1 || !(right >= left)) return 0.0f;
    float middle = (left + right) / 2, out = kMiddle * (factor - 1);
    if (std::fabs(middle - kMiddle) <= kSame) return 0.0f;  // a centred line
    return middle < kMiddle && left <= kLeftMost ? -out : middle > kMiddle && right >= kRightLeast ? out : 0.0f;
}

void WideFlat(uint32_t start, uint32_t end, bool text) {
    float factor = WideFactor();
    if (factor == 1 || !start || end <= start || end - start > (1u << 20)) return;
    float k = 1.0f / factor;
    uint32_t words = (end - start) / 4;
    for (uint32_t i = 0; i < words;) {
        uint32_t head = kernel::R32(start + i * 4), count = head >> 18 & 0x7FF;
        if ((head & 0xFFFF) == 0x1818 && count % kQuadWords == 0 && i + 1 + count <= words) {
            for (uint32_t q = 0; q < count; q += kQuadWords) {
                uint32_t quad = start + (i + 1 + q) * 4;
                float left = 1e9f, right = -1e9f, top = 1e9f, bottom = -1e9f;
                for (uint32_t v = 0; v < 4; v++) {
                    float x = kernel::G<float>(quad + v * kVertexWords * 4);
                    float y = kernel::G<float>(quad + v * kVertexWords * 4 + 4);
                    left = std::min(left, x), right = std::max(right, x);
                    top = std::min(top, y), bottom = std::max(bottom, y);
                }
                bool at_left = left <= 1.0f, at_right = right >= kWidth - 1.0f;
                if (!text && at_left && at_right) continue;  // from side to side
                bool keep_side = !text && (at_left || at_right) && bottom - top >= kHeight - 80.0f;
                for (uint32_t v = 0; v < 4; v++) {
                    float& x = kernel::G<float>(quad + v * kVertexWords * 4);
                    if (keep_side && (x <= 1.0f || x >= kWidth - 1.0f)) continue;
                    x = kMiddle + (x - kMiddle) * k;
                }
            }
        }
        i += 1 + count;
    }
}

}  // namespace game

// CG_CalcFov, the view's fov_x (xmm0, degrees) about to be kept: the frame is a level's
void WideFov(X86Context& ctx, uint8_t*) {
    X86HostFp host_fp;
    float factor = game::Wanted();
    game::g_factor.store(factor, std::memory_order_relaxed);
    game::g_frame.store(game::g_count.load(std::memory_order_relaxed), std::memory_order_relaxed);
    if (factor == 1) return;
    constexpr float kHalfRadians = 3.14159265f / 360.0f;
    float fov_x = ctx.xmm[0].f[0];
    if (!std::isfinite(fov_x) || fov_x <= 1.0f || fov_x >= 179.0f) return;
    float wider = std::atan(std::tan(fov_x * kHalfRadians) * factor) / kHalfRadians;
    if (std::isfinite(wider)) ctx.xmm[0].f[0] = std::min(wider, 179.0f);
}

// R_RenderView, the view's scene just given its shape
void WideView(X86Context&, uint8_t*) { game::WideScene(); }

// The renderer takes the view's four edge planes for what it leaves out (R_SetupFrustum's copy of them, 0x95E518 on,
// 0x14 bytes each: a normal pointing into the view and its distance). The game makes the two at the sides from a
// fov_x it holds to 121.3 degrees, and the picture is wider than that from a field of view of about 105 on 16:9 (133
// degrees at 120): walls and things near the left and right edges were left out as the player turned. The side planes
// are turned out to where the picture ends, by the planes above and below (which are right) and the picture's shape.
X86_EXTERN_FUNC(__imp__sub_00237940);
X86_FUNC(sub_00237940) {
    {
        X86HostFp host_fp;
        constexpr uint32_t kOrigin = 0x95E3A0, kForward = 0x95E3AC, kLeft = 0x95E3B8, kPlanes = 0x95E518;
        constexpr float kMargin = 0.035f;  // radians over the edge (2 degrees)
        constexpr float kMost = 1.48f;     // 85 degrees
        const float* o = &kernel::G<float>(kOrigin);
        const float* f = &kernel::G<float>(kForward);
        const float* l = &kernel::G<float>(kLeft);
        auto dot = [](const float* a, const float* b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; };
        // the half angle up and down: from a plane with nothing of the view's left in its normal
        float half_y = 0;
        for (int i = 0; i < 4; i++) {
            const float* n = &kernel::G<float>(kPlanes + i * 0x14);
            float s = dot(n, f);
            if (std::fabs(dot(n, l)) < 0.05f && s > 0.01f && s < 0.999f) half_y = std::max(half_y, std::asin(s));
        }
        float shape = kernel::R32(0x948F64) ? 16.0f / 9.0f * game::WideFactor() : 4.0f / 3.0f;
        if (half_y > 0 && std::isfinite(shape)) {
            float half_x = std::min(std::atan(std::tan(half_y) * shape) + kMargin, kMost);
            for (int i = 0; i < 4; i++) {
                float* n = &kernel::G<float>(kPlanes + i * 0x14);
                float s = dot(n, f), side = dot(n, l);
                if (std::fabs(side) < 0.2f || !(s > 0.01f) || !(s < 0.999f) || std::asin(s) >= half_x) continue;
                // the part of the normal across the view, kept; more of the view's forward in it
                float across[3], len = 0;
                for (int k = 0; k < 3; k++) across[k] = n[k] - s * f[k], len += across[k] * across[k];
                len = std::sqrt(len);
                if (!(len > 0.001f)) continue;
                float c = std::cos(half_x), sn = std::sin(half_x);
                for (int k = 0; k < 3; k++) n[k] = across[k] / len * c + f[k] * sn;
                n[3] = dot(n, o);
            }
        }
    }
    __imp__sub_00237940(ctx, base);
}
