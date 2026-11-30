// A window wider than 16:9 (a 21:9 or a 32:9 monitor) filled in a level.
//
// The console draws a 640 by 480 frame for a 4:3 or a 16:9 TV, and the port showed it as a 16:9 picture: on a wider
// window black was left at both sides. In a level the frame is now drawn for the window's own shape and shown over
// all of it (the toolkit's app::g_frame_shape):
//  - the view sees more at the sides, as much above and below as ever. CG_CalcFov's fov_x, just before it is kept
//    (0x284A26, xmm0 in degrees; what is in view is told by it), and the shape the renderer makes the view's
//    projection with: R_RenderView hands it 16:9 or 4:3 (nglSetAspectRatio 0x61CC0 from 0x2473C6, the scene's
//    +0x3BC), and the gun's scene begins with the same by default (set where src/game/fov.cpp's hook is);
//  - what is drawn flat over it (the HUD, the pause menu, every text) keeps its shape and stays in the 16:9 middle
//    of the picture, where the pointer already takes it to be: the x of its vertices is drawn in toward the middle
//    as they are written (the runs src/game/mirror_hud.cpp tells of). A picture that goes from one side of the
//    frame to the other (a fade, a cutscene's bar, a flash) still does; one as tall as the frame that reaches a
//    side (the black beside a scope) keeps that side.
// Out of a level (the menus, a movie, a loading screen, a mission's start screen) nothing changes: 16:9 as before.

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdlib>

#include "app/app.h"
#include "common/options.h"
#include "cpu/x86_ops.h"
#include "game/ultrawide.h"
#include "kernel/kernel.h"

namespace game {

namespace {

constexpr uint32_t kScene = 0x90259C;        // the scene being set up; +0x3BC its shape, +0x3B8 its projection is to be made
constexpr float kWide = 16.0f / 9.0f, kMost = 32.0f / 9.0f;
constexpr float kLeast = 1.01f;  // of 16:9: a window that is 16:9 but for a pixel stays as it was
constexpr float kMiddle = 320.0f, kWidth = 640.0f, kHeight = 480.0f;
constexpr uint32_t kVertexWords = 6, kQuadWords = kVertexWords * 4;

std::atomic<float> g_factor{1.0f};    // how much wider than 16:9 the level's frame is drawn
std::atomic<uint32_t> g_count{2};     // the client's frames
std::atomic<uint32_t> g_frame{0};     // the one in which a level's view was last set up
std::atomic<uint32_t> g_held{0};      // the one in which a mission's start screen was last up

// how much wider than 16:9 a level's frame is to be drawn now
float Wanted() {
    static const float test = [] {  // the harness has no window
        const char* e = std::getenv("COD2_SHAPE");
        return e ? float(std::atof(e)) : 0.0f;
    }();
    float shape = test > 0 ? test : app::g_window_shape.load(std::memory_order_relaxed);
    if (!Opt().ultrawide || !app::Widescreen() || !std::isfinite(shape)) return 1.0f;
    float factor = std::min(shape, kMost) / kWide;
    if (factor < kLeast) return 1.0f;
    if (g_count.load(std::memory_order_relaxed) - g_held.load(std::memory_order_relaxed) <= 1) return 1.0f;
    return factor;
}

}  // namespace

void WideHold() { g_held.store(g_count.load(std::memory_order_relaxed), std::memory_order_relaxed); }

void WideNextFrame() { g_count.fetch_add(1, std::memory_order_relaxed); }

// (the flat things of a frame are written after its view is set up, some of them in the next frame's beginning)
float WideFactor() {
    uint32_t since = g_count.load(std::memory_order_relaxed) - g_frame.load(std::memory_order_relaxed);
    return since <= 1 ? g_factor.load(std::memory_order_relaxed) : 1.0f;
}

void UpdateWideFrame() {
    float factor = WideFactor();
    app::g_frame_shape.store(factor > 1 ? factor * kWide : 0.0f, std::memory_order_relaxed);
}

void WideScene() {
    float factor = WideFactor();
    uint32_t scene = kernel::R32(kScene);
    if (!(factor > 1) || !scene) return;
    kernel::G<float>(scene + 0x3BC) *= factor;
    kernel::G<uint8_t>(scene + 0x3B8) = 1;
}

void WideFlat(uint32_t start, uint32_t end, bool text) {
    float factor = WideFactor();
    if (!(factor > 1) || !start || end <= start || end - start > (1u << 20)) return;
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
    if (!(factor > 1)) return;
    constexpr float kHalfRadians = 3.14159265f / 360.0f;
    float fov_x = ctx.xmm[0].f[0];
    if (!std::isfinite(fov_x) || fov_x <= 1.0f || fov_x >= 179.0f) return;
    float wider = std::atan(std::tan(fov_x * kHalfRadians) * factor) / kHalfRadians;
    if (std::isfinite(wider)) ctx.xmm[0].f[0] = std::min(wider, 179.0f);
}

// R_RenderView, the view's scene just given its shape
void WideView(X86Context&, uint8_t*) { game::WideScene(); }
