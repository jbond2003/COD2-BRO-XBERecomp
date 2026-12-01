// Soldiers' weapons in their shadows.
//
// R_AddDObjSurfaces (0x244020) adds each part of a model to the scene and, for one that casts a shadow, a copy to
// the shadow picture's scene ([0x95F6CC]). A skinned part's copy takes the model's matrix, which is right: its bones
// go with it. A rigid part (the rifle in a soldier's hands, a jeep's wheels) is placed by its bone: the scene's copy gets the
// bone's matrix times the model's (the call at 0x245399), but the shadow's copy is given the model's matrix alone
// (0x24558D pushes it), so a rifle's shadow lies at the soldier's feet (some 45 units below his hands, measured in the
// prologue) and none shows where the rifle is. Here the shadow's copy takes the matrix the scene's copy had.

#include "cpu/x86_ops.h"
#include "gpu/backend.h"
#include "kernel/kernel.h"

// the model's matrix just pushed for nglListAddMesh ([esp]); the part's own, bone and all, is at the frame's +0xA0,
// which is esp + 0xAC after the call's three pushes so far
void RigidShadowMatrix(X86Context& ctx, uint8_t*) {
    kernel::W32(ctx.esp, ctx.esp + 0xAC);
}

// Shadows that fall away from the sun.
//
// The game's shadows are one picture (512 x 512, 700 units across) of the silhouettes of the soldiers and vehicles
// near the camera, seen from straight above and laid on the world straight down (R_RenderTestShadow 0x241290): every
// shadow is a blot under its owner, whatever the light. The picture's camera (16 floats at 0x988730: across, up,
// the way it looks, where it is) is used both to draw the picture and to lay it on the world, so turning it turns
// both. Here it looks along the level's sun instead, just before the function uses it (0x241636).
//
// The sun is in the level's light grid (R_GetCellLighting 0x23E510: position in eax, returns the grid of its cell):
// lights of 0x1C bytes (the way the light travels, +0xC 0 for a directional one, colour), samples that name up to
// three lights each with a weight, in areas (0x20 bytes: origin, cell size, width and height in samples, the first
// sample). The directional light with the most weight at the camera is the sun. Where none reaches (indoors)
// the shadows ease back to straight down. Graphics, Sun Shadows: off unless chosen, on in the Remastered preset.

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <unordered_map>

#include "common/options.h"
#include "xdk/d3d8.h"

namespace {

using namespace kernel;

constexpr uint32_t kShadowCamera = 0x988730;
constexpr uint32_t kViewOrigin = 0x95E240;
constexpr uint32_t kCellLighting = 0x23E510;
constexpr uint32_t kShadowLift = 0x8DB1A0;   // the camera's height over the eye, 100
constexpr uint32_t kShadowWidth = 0x8DB19C;  // the picture's width in the world, 700 (a level's script can set it)
constexpr uint32_t kAhead = 0x83F034;        // 0.45
constexpr uint32_t kShadowDepth = 0x8DB1A4;  // how far along its look the picture is laid on the world, 500
constexpr float kOwnDepth = 500.0f;
constexpr uint32_t kBandAbove = 0x8DB120;   // and how far over it, 40
constexpr uint32_t kBandBelow = 0x8DB124;   // how far under the camera a thing not animated still casts a shadow, 100
constexpr uint32_t kTakeAll = 0x95F6D1;    // not 0: every piece of ground takes the picture, however far from its camera
constexpr uint32_t kTracePoint = 0x286D00;   // CG_TracePoint: eax mask, ecx end; result, start, mins, maxs, skip
constexpr uint32_t kClientNum = 0x9725CC;
constexpr float kShadowReach = 700.0f;  // parts this near the camera cast a shadow though out of the view
constexpr float kLeastDrop = 0.6f;  // the sun is taken no lower than this (37 degrees up): longer shadows leave the picture

struct {
    float sun[3] = {};  // the way its light travels (down: z below 0), 0 while none is known
    uint32_t grid = 0;  // the grid it was read from: another level's is another sun
    float lean = 0;     // 0 straight down (the game's own), 1 along the sun
    float show = 0;     // how much of the sun's shadows is drawn, 0 to 1: they fade out before they go straight down
    bool fresh = true;  // a mission may have begun: the next cell with a sun says which sun it is
    float open = 1;     // 0 where no sun reaches the player (indoors) to 1 in it, eased
    std::chrono::steady_clock::time_point at;
    float height = 60;  // the eye over the ground, eased
} g_sun;
float g_own_width = 0;  // the picture's width as the game or its level has it
float g_laid = 0;  // how deep along its look the turned picture is laid on the world (0: the game's own 500)
float g_own_lift = 0;  // the picture's camera over the eye as the game has it, 100
float g_down = 500;  // how deep the picture is laid when it looks straight down: to the ground and under it
bool g_turned = false;  // this frame's picture looks along the sun

// The picture's camera held between frames (SunShadowCamera): where it is along its look, across and up, how wide
// and deep its box, and the number the renderer keeps the level's part of its picture by.
struct Held {
    bool set = false;
    float look[3] = {}, across[3] = {}, up[3] = {};
    float at[3] = {};  // its place along across, up and look
    float width = 0, laid = 0;
    int id = 0;
    std::chrono::steady_clock::time_point since;  // when its part of the level was begun
};
Held g_held;                      // the one whose part the renderer has whole
Held g_next;                      // the one whose part is being drawn, a share a frame, while g_building
bool g_building = false;
// where the level's meshes go on in the next share (LevelInPicture), and how many of their pieces this frame may add
// (0: all that are left); the pieces the last whole part came to
struct {
    uint32_t world = 0, cell = 0, mesh = 0, pieces = 0, meshes = 0;
} g_share;
uint32_t g_share_most = 0;
uint32_t g_level_pieces = 400;
int g_ids = 0;                    // the last number given
gpu::SunKeep g_keep = gpu::kSunWhole;  // what this frame's draws into the picture are
bool g_still_last = false;        // the frame before drew the level's part
uint32_t g_lost_seen = 0;         // gpu::g_sun_static_lost as last read
float g_want[3] = {};             // where this frame's camera would be were it not held
uint32_t g_frame = 0;             // counted by the frame's world (0x246FA0)
uint32_t g_read_frame = 0;        // the frame the renderer's picture was last said to be read in (SunDepth)
bool g_read_set = false;
bool g_level_adding = false;      // LevelInPicture is adding the level's meshes

// Shadow Distance (Graphics): the picture's width times this
float Farther() {
    uint32_t d = game::Opt().shadow_distance;
    return d == 1 ? 3.0f : d >= 2 ? 6.0f : 1.0f;
}

// A cell's sun: of the directional lights in its light grid the one with the most weight over the whole of it; false
// where it has none. (It used to be the heaviest one in the sample at the player, found again every frame.)
bool CellSun(uint32_t grid, float* sun) {
    uint32_t lights = R32(grid), samples = R32(grid + 8), refs = R32(grid + 0x10), areas = R32(grid + 0x18);
    uint32_t count = R32(grid + 0x1C);
    if (!lights || !samples || !refs || !areas || count > 4096) return false;
    std::unordered_map<uint32_t, uint64_t> total;
    uint64_t seen = 0;
    for (uint32_t i = 0; i < count; i++) {
        uint32_t a = areas + i * 0x20;
        uint32_t w = G<uint16_t>(a + 0x14), h = G<uint16_t>(a + 0x16), first_sample = R32(a + 0x18);
        if (!(G<float>(a + 0xC) > 0) || !(G<float>(a + 0x10) > 0) || !w || !h) continue;
        if ((seen += uint64_t(w) * h) > (16u << 20)) break;  // (no level's grid is near this)
        for (uint32_t j = 0; j < w * h; j++) {
            uint32_t sample = R32(samples + (first_sample + j) * 4);
            uint32_t n = (sample >> 15) & 3, first = sample >> 17;
            for (uint32_t r = 0; r < n; r++) {
                uint32_t index = G<uint16_t>(refs + (first + r) * 4), light = lights + index * 0x1C;
                if (G<float>(light + 0xC) != 0 || !(G<float>(light + 8) < 0)) continue;
                total[index] += G<uint16_t>(refs + (first + r) * 4 + 2);
            }
        }
    }
    uint64_t best = 0;
    for (const auto& [index, weight] : total) {
        uint32_t light = lights + index * 0x1C;
        float x = G<float>(light), y = G<float>(light + 4), z = G<float>(light + 8);
        float len = std::sqrt(x * x + y * y + z * z);
        if (weight <= best || !(len > 0.001f)) continue;
        best = weight;
        sun[0] = x / len, sun[1] = y / len, sun[2] = z / len;
    }
    return best != 0;
}

// whether a directional light reaches the sample nearest the point: the player stands in the level's sunlight
bool FindSun(uint32_t grid, const float* at) {
    uint32_t lights = R32(grid), samples = R32(grid + 8), refs = R32(grid + 0x10), areas = R32(grid + 0x18);
    uint32_t count = R32(grid + 0x1C);
    if (!lights || !samples || !refs || !areas || count > 4096) return false;
    for (uint32_t i = 0; i < count; i++) {
        uint32_t a = areas + i * 0x20;
        float sx = G<float>(a + 0xC), sy = G<float>(a + 0x10);
        uint32_t w = G<uint16_t>(a + 0x14), h = G<uint16_t>(a + 0x16);
        if (!(sx > 0) || !(sy > 0) || !w || !h) continue;
        float fx = (at[0] - G<float>(a)) / sx, fy = (at[1] - G<float>(a + 4)) / sy;
        if (fx < 0 || fy < 0 || fx > float(w - 1) || fy > float(h - 1)) continue;
        uint32_t sample = R32(samples + (R32(a + 0x18) + uint32_t(fy + 0.5f) * w + uint32_t(fx + 0.5f)) * 4);
        uint32_t n = (sample >> 15) & 3, first = sample >> 17;
        for (uint32_t r = 0; r < n; r++) {
            uint32_t light = lights + G<uint16_t>(refs + (first + r) * 4) * 0x1C;
            if (G<float>(light + 0xC) == 0 && G<float>(light + 8) < 0 && G<uint16_t>(refs + (first + r) * 4 + 2)) return true;
        }
    }
    return false;
}

}  // namespace

// R_RenderTestShadow, its camera just worked out
void SunShadowCamera(X86Context& ctx, uint8_t*) {
    X86HostFp host_fp;
    uint32_t grid;
    {
        // every register as it was after: the function goes on with what it has in them
        X86Context kept = ctx;
        uint32_t top = R32(ctx.esp);
        ctx.eax = kViewOrigin, ctx.ecx = 0;
        grid = CallGuest(ctx, kCellLighting, {});
        ctx = kept;
        W32(ctx.esp, top);
    }
    // The mission's sun. R_GetCellLighting gives the light grid of the CELL the eye is in, and every cell of a level
    // has its own: all that is known of the sun used to be dropped whenever that pointer changed, so the shadows went
    // straight down and came back each time the player crossed from one cell into the next (his "when leaving or
    // entering an area the shadow position will reset itself", and "the shadow reset still happens"). Now the first
    // cell with a sun gives the mission's, and it is kept through every cell after. Another mission is told by the
    // seconds without a frame of the world before it; a pause is such a gap too, and changes nothing where the cell
    // has the sun already known.
    auto now = std::chrono::steady_clock::now();
    {
        static std::unordered_map<uint32_t, std::array<float, 4>> cells;  // by grid: its sun, [3] 1 if it has one
        constexpr float kGap = 3.0f;
        if (std::chrono::duration<float>(now - g_sun.at).count() > kGap) g_sun.fresh = true, cells.clear();
        if (grid && grid != g_sun.grid) {
            auto [it, made] = cells.try_emplace(grid);
            if (made) it->second[3] = CellSun(grid, it->second.data()) ? 1.0f : 0.0f;
            const float* c = it->second.data();
            if (c[3] > 0) {
                float same = c[0] * g_sun.sun[0] + c[1] * g_sun.sun[1] + c[2] * g_sun.sun[2];
                if (!(g_sun.sun[2] < 0) || (g_sun.fresh && same < 0.9998f)) {
                    for (int k = 0; k < 3; k++) g_sun.sun[k] = c[k];
                    g_sun.lean = g_sun.show = 0;
                    g_held.set = false;
                    LOGR("shadows: the mission's sun is at %.2f %.2f %.2f", -c[0], -c[1], -c[2]);
                }
                g_sun.fresh = false;
            }
        }
        g_sun.grid = grid;
    }
    g_keep = gpu::kSunWhole;
    // the width for the frames to come (this one has used it already), and the game's own depth unless leaning
    float used = G<float>(kShadowWidth);  // what this frame's camera was placed by
    if (g_own_width == 0) g_own_width = used;
    float farther = Farther();
    // the picture (512 across) spread over that much more ground showed its squares: the renderer makes it larger
    gpu::g_boost_size.store(512, std::memory_order_relaxed);
    gpu::g_boost.store(farther, std::memory_order_relaxed);
    if (g_own_width > 0) G<float>(kShadowWidth) = g_own_width * farther;
    G<float>(kShadowDepth) = kOwnDepth;
    // (new water wants the sun too, for its glint: SunForWater)
    // (and so do the clouds' shadows, to be fainter indoors: SunOnPlayer)
    bool wanted = game::Opt().sun_shadows || game::Opt().water >= 2 || (game::Opt().sky && game::Opt().cloud_shadows);
    bool known = g_sun.sun[2] < 0;
    bool found = wanted && grid && known && FindSun(grid, &G<float>(kViewOrigin));
    float passed = std::clamp(std::chrono::duration<float>(now - g_sun.at).count(), 0.0f, 0.1f);
    g_sun.at = now;
    // The shadows stay along the mission's sun wherever the player is, indoors and in a hill's shade too: going
    // straight down where the level's light has no sun, and back, was each time a change he saw ("the shadow reset
    // still happens"). Only the setting turns them, with a short fade.
    constexpr float kFade = 4.0f;
    bool along = game::Opt().sun_shadows && known;
    if (g_sun.lean > 0) {
        g_sun.show = std::clamp(g_sun.show + (along ? passed : -passed) * kFade, 0.0f, 1.0f);
        if (!along && g_sun.show <= 0) g_sun.lean = 0;
    } else if (along) {
        g_sun.lean = 1.0f, g_sun.show = 0;
    }
    g_sun.open += std::clamp((found || !wanted ? 1.0f : 0.0f) - g_sun.open, -passed * 0.5f, passed * 0.5f);
    // How high the eye is over the ground (a soldier's 60 units, a tank's camera a few hundred, more over a slope):
    // a trace straight down from it, eased so that a wall's top passing under the eye does not make the shadows jump.
    {
        constexpr float kDown = 2000.0f;
        X86Context kept = ctx;
        uint32_t top = R32(ctx.esp);
        ctx.esp -= 0x80;  // start, end, a point for mins and maxs, the result (0x40)
        uint32_t start = ctx.esp, end = ctx.esp + 0x10, zero = ctx.esp + 0x20, result = ctx.esp + 0x30;
        const float* eye = &G<float>(kViewOrigin);
        for (int i = 0; i < 3; i++) G<float>(start + i * 4) = G<float>(end + i * 4) = eye[i], W32(zero + i * 4, 0);
        G<float>(end + 8) = eye[2] - kDown;
        W32(result + 0x20, 0x3F800000);
        ctx.eax = 0x11, ctx.ecx = end;
        CallGuest(ctx, kTracePoint, {result, start, zero, zero, R32(kClientNum)});
        float part = G<float>(result + 0x20);
        ctx = kept;
        W32(ctx.esp, top);
        float height = part > 0.0f && part < 1.0f ? part * kDown : 60.0f;
        g_sun.height += std::clamp(height - g_sun.height, -passed * 400.0f, passed * 400.0f);
    }
    // A thing that is not animated (a wreck, a crate, a body that has come to rest) casts a shadow only within a band
    // of heights about the camera, 100 units under it to 40 over (0x8DB124, 0x8DB120, read by R_AddDObjSurfaces at
    // 0x24442A): right for a soldier's eye, but a tank's camera is higher over the ground than that, and nothing
    // lying on it cast a shadow. The band goes down to as far under the ground as it did from a soldier's eye.
    G<float>(kBandBelow) = std::max(100.0f, g_sun.height + 40.0f * farther);
    // A cutscene's camera can be several hundred units over the ground: the game's 500 from 100 over the eye then
    // ended above the ground and nothing on it had a shadow. The picture reaches as far under the ground as it did
    // from a soldier's eye.
    // The game's camera for the picture is 100 units over the eye, and what stands higher than the camera is not in
    // the picture: a soldier on a rise above the player had no shadow. With the sun's shadows or the further ones
    // it is 400 higher (from the next frame: this one's is placed).
    if (g_own_lift == 0) g_own_lift = G<float>(kShadowLift);
    constexpr float kHigher = 400.0f;
    bool further = game::Opt().sun_shadows || game::Opt().shadow_distance;
    G<float>(kShadowLift) = g_own_lift + (further ? kHigher : 0.0f);
    // and the band of heights for a thing not animated (a body at rest, a wreck) goes as far up: the game's ends 40
    // units over the eye
    G<float>(kBandAbove) = 40.0f + (further ? kHigher : 0.0f);
    g_down = std::max(kOwnDepth, G<float>(kShadowLift) + g_sun.height + (kOwnDepth - 160.0f));
    G<float>(kShadowDepth) = g_down;
    g_laid = 0;
    // A piece of ground takes the picture only when it is within the picture's width, level, of the picture's camera
    // (0x51E0B and 0x53740: the piece's middle less the projector's place, heights left out, against its radius plus
    // 0x8DB19C; the byte at 0x95F6D1 leaves the test out). That holds for a camera over the picture's middle. Along
    // the sun the camera stands thousands of units back from it, and by where the player looked the ground about him
    // was further from it than that: a vehicle's shadow went piece by piece as he turned. A turned picture is taken
    // by every piece; outside it there is nothing in it.
    static bool took_all = false;
    bool turned = g_sun.sun[2] < 0 && g_sun.lean > 0;
    g_turned = turned;
    if (turned != took_all) *static_cast<uint8_t*>(HostPtr(kTakeAll)) = turned, took_all = turned;
    if (!turned) return;  // straight down, as the game has it
    // the way the light travels, no flatter than kLeastDrop
    float lx = g_sun.sun[0], ly = g_sun.sun[1], lz = g_sun.sun[2];
    if (lz > -kLeastDrop) {
        float flat = std::sqrt(lx * lx + ly * ly), most = std::sqrt(1 - kLeastDrop * kLeastDrop);
        lx *= most / flat, ly *= most / flat, lz = -kLeastDrop;
    }
    lx *= g_sun.lean, ly *= g_sun.lean;
    float unit = std::sqrt(lx * lx + ly * ly + lz * lz);
    lx /= unit, ly /= unit, lz /= unit;
    float* cam = &G<float>(kShadowCamera);
    float ux = cam[4], uy = cam[5];  // the picture's up: level, by the view
    // The level's part of the picture (its houses, trees, walls: LevelInPicture) is some hundreds of draws and does
    // not move. With the picture's depth kept by the renderer, the camera is held where it is while the player stays
    // near (below), the level's part is drawn once for it and the renderer keeps that between frames. For that the
    // picture must not turn with the view: its up is level along the light instead.
    bool keep = game::g_shadow_cache && g_sun.lean >= 1.0f && g_read_set && g_read_frame + 1 == g_frame &&
                gpu::g_sun_depth_ok.load(std::memory_order_relaxed);
    // The game puts the camera, the picture's middle, ahead of the eye: kAhead of the width along its up and as far
    // back along its across, which is the way the player looks. The eye is then just inside the picture's corner.
    // A turned picture covers the ground as a slanted shape that the eye is not always in (near shadows went as the
    // player turned), but always the circle of the width about its middle: so the middle is put less far ahead, by
    // how far the picture is turned, and the eye is well inside that circle.
    constexpr float kTurnedAhead = 0.4f;
    float game_ahead = G<float>(kAhead) * 1.41421356f;
    float fx = ux - cam[0], fy = uy - cam[1];
    float flen = std::sqrt(fx * fx + fy * fy);
    if (!(flen > 0.001f)) return;
    float pull = (kTurnedAhead - game_ahead) * g_sun.lean * used / flen;
    cam[12] += fx * pull, cam[13] += fy * pull;
    if (keep) {
        float flat = std::sqrt(lx * lx + ly * ly);
        ux = 0, uy = 1;
        if (flat > 0.01f) ux = lx / flat, uy = ly / flat;
    }
    // across = up x look, up = look x across: as the game builds them for a look straight down
    float ax = uy * lz, ay = -ux * lz, az = ux * ly - uy * lx;
    float len = std::sqrt(ax * ax + ay * ay + az * az);
    if (!(len > 0.001f)) return;
    ax /= len, ay /= len, az /= len;
    float vx = ly * az - lz * ay, vy = lz * ax - lx * az, vz = lx * ay - ly * ax;
    // The picture is laid on the world as a box from the camera along its look. Level ground under a turned
    // picture is nearer the camera at the edge towards the sun and further at the other, by "edge" along the look: so
    // the camera goes back along the light from the ground under the picture's middle by that much and the eye's
    // height, with some to spare for ground that rises towards the sun, and the box is as deep again on the far side
    // (g_laid; the game's own is 500 deep whatever the width, which with the light's slant left shadows only on a
    // strip of ground through the picture's middle: they came and went as the player turned).
    constexpr float kOver = 200.0f, kUnder = kOwnDepth - 160.0f;  // ground higher, and lower, than under the eye
    float lift = G<float>(kShadowLift);
    float edge = 0.5f * used * (std::fabs(az) + std::fabs(vz)) / -lz;
    float back = (lift + g_sun.height + kOver) / -lz + edge;
    cam[12] -= lx * back, cam[13] -= ly * back;
    cam[14] += kOver - lz * edge;
    g_laid = back + edge + kUnder / -lz;
    for (int i = 0; i < 3; i++) g_want[i] = cam[12 + i];
    float look[3] = {lx, ly, lz}, across[3] = {ax, ay, az}, up[3] = {vx, vy, vz};
    if (!keep) {
        g_held.set = false;
        g_building = false;
        g_still_last = false;
    } else {
        // The held camera does for this frame while it looks the same way over the same width, the place the camera
        // would have now is within kHeldSlack of the width from it across and up (the shadows end that much inside
        // the picture, SunDepth, so the square they end at follows the player though the picture stays), and the box
        // that would be laid now is inside the held one along the look.
        // Well before that (kHeldSoon, kHeldDeepSoon), and once in kHeldLongest whatever (so nothing a level changes
        // in itself stays wrong in the kept part for longer), the next one is begun: a camera where it would be now,
        // on whole texels of the picture so that the level's shadows do not shift by a part of one, and the level's
        // part drawn for it a share a frame (g_share_most: more shares at a higher frame rate, the rest at once if
        // the held one stops doing first), so no one frame carries all of it. A frame that draws a share draws only
        // that, with the next camera, its world reading the picture the last frame left (SunDepth); the frames
        // between go on with the held camera and its part, and never two shares in a row, so what moves is in the
        // picture at least every other frame. When the part is whole the next camera is the held one.
        // With no held camera to go on with (the first, another sun or width, the renderer lost its part) the whole
        // part is one frame's.
        constexpr float kHeldSlack = 0.06f, kHeldSoon = 0.035f, kHeldDeep = 250.0f, kHeldDeepSoon = 100.0f;
        constexpr float kHeldStep = 64.0f;
        constexpr auto kHeldLongest = std::chrono::seconds(1);
        auto along = [&](const float* axis) { return cam[12] * axis[0] + cam[13] * axis[1] + cam[14] * axis[2]; };
        bool same = g_held.set && g_held.width == used &&
                    g_held.look[0] * lx + g_held.look[1] * ly + g_held.look[2] * lz > 0.999999f;
        float at[3] = {along(same ? g_held.across : across), along(same ? g_held.up : up),
                       along(same ? g_held.look : look)};
        auto within = [&](float side, float deep) {
            return same && std::fabs(at[0] - g_held.at[0]) <= side * used && std::fabs(at[1] - g_held.at[1]) <= side * used &&
                   at[2] >= g_held.at[2] + deep && at[2] + g_laid <= g_held.at[2] + g_held.laid - deep;
        };
        bool inside = within(kHeldSlack, 0), well = within(kHeldSoon, kHeldDeepSoon);
        uint32_t lost = gpu::g_sun_static_lost.load(std::memory_order_relaxed);
        bool gone = lost != g_lost_seen;  // the renderer no longer has the kept part
        g_lost_seen = lost;
        bool whole = !same || gone;
        if (whole) g_building = false;
        if (!g_building && (whole || !well || now - g_held.since > kHeldLongest)) {
            float step = used / kHeldStep;  // 64 texels of a picture 4096 across, whole texels of a smaller one
            g_next.set = true;
            g_next.width = used;
            for (int i = 0; i < 3; i++) {
                g_next.look[i] = same ? g_held.look[i] : look[i];
                g_next.across[i] = same ? g_held.across[i] : across[i];
                g_next.up[i] = same ? g_held.up[i] : up[i];
            }
            g_next.at[0] = std::round(at[0] / step) * step;
            g_next.at[1] = std::round(at[1] / step) * step;
            g_next.at[2] = std::floor((at[2] - kHeldDeep) / kHeldStep) * kHeldStep;
            g_next.laid = std::ceil((at[2] + g_laid + kHeldDeep - g_next.at[2]) / kHeldStep) * kHeldStep;
            g_next.id = ++g_ids;
            g_next.since = now;
            g_building = true;
            g_share = {};
        }
        bool still = g_building && (whole || !g_still_last);
        if (still) {
            // a share for each frame of a fifteenth of a second, six at most
            uint32_t shares = uint32_t(std::clamp(1.0f / (15.0f * std::max(passed, 0.001f)), 1.0f, 6.0f));
            g_share_most = whole || !inside || shares < 2 ? 0 : std::max(32u, g_level_pieces / shares + 1);
        }
        g_still_last = still;
        g_keep = still ? gpu::kSunStill : gpu::kSunMoving;
        const Held& h = still ? g_next : g_held;
        for (int i = 0; i < 3; i++) {
            look[i] = h.look[i], across[i] = h.across[i], up[i] = h.up[i];
            cam[12 + i] = across[i] * h.at[0] + up[i] * h.at[1] + look[i] * h.at[2];
        }
        g_laid = h.laid;
    }
    cam[0] = across[0], cam[1] = across[1], cam[2] = across[2], cam[3] = 0;
    cam[4] = up[0], cam[5] = up[1], cam[6] = up[2], cam[7] = up[0];
    cam[8] = look[0], cam[9] = look[1], cam[10] = look[2], cam[11] = 0;
    G<float>(kShadowDepth) = g_laid;
}

// nglAddShadowProjector: a light's number, the camera, the box (width, minus the height, the depth, the width), ...
// R_RenderTestShadow passes 500 for the depth.
//
// The projector it makes (0x140 bytes from the frame's store, [0x9025A8] brought up to 16) starts with the matrix
// that gives a point of the world its place in the picture, four numbers: across and up (0 to 1 over the width),
// and two that grow with the depth from the camera along its look, one by the box's depth and one from a half by
// the box's last width. For the game's own picture, straight down from 100 units over the eye, those two are a
// point's height under the camera: 0.32 and 0.73 on the ground a soldier stands on, the same wherever he looks.
// For a picture turned to the sun, or a wider one, they were neither: the ground under the player came out
// anywhere from near the camera to well past the box's end as he turned, and the shadows on it went with the
// headings that put it far. Here the two are given back their meaning, height: what the game has on the ground
// under the eye, changing with the height above or below it, a quarter as fast or less.
// Shadows from everything in the picture, the level's own houses, trees, walls and fences with what stands among them.
//
// The picture holds silhouettes: whatever is in it shadows whatever it is laid on, so the ground itself could never
// be in it. With the picture's depth kept as well (d3d::SunShadows, the renderer's), a point of the world is in shadow
// only where the picture holds something nearer the sun than it, and the level's meshes go in the picture with the
// soldiers and vehicles (LevelInPicture below). The world reads the picture through the projector's matrix: across,
// up and the height column (the projector's first three outputs, which hold the place of a point in the picture and
// its height), and the depth along the picture's camera is worked out from those three here, for the renderer.
//
// What the picture's depth adds to a surface is darkened by no more than down to the level's own shade: its baked light
// (the stage before the picture's, in both of the world's shaders) is about 0.9 in the sun and 0.2 in shade (measured:
// Piano Lupo), so what is shade already is not darkened again (the baked shadows of the same houses and trees lie
// where the new ones do), and a shadow on sunlit ground is about as dark as the level's own. The world's shaders take
// the picture's alpha times 0.3 on level ground (less on a slope, none on a wall: the game's weighting by the
// normal), so it is handed over times 1 / 0.3.
constexpr float kSunShade = 0.35f;   // baked light this low counts as shade
constexpr float kSunWeight = 0.3f;   // what the world's shaders weigh the picture by on level ground (c-81.x)
constexpr float kSunBias = 1.5f;     // units a surface may lie behind what the picture holds and still be lit
constexpr float kSunSlope = 4.0f;    // the steepest a surface is taken to slant away from the sun, depth per unit

// The picture the renderer has for the world to read, from a point of the world: u, v and depth, rows of four
// (x, y, z, 1), with its depth's scale and its width. This frame's own, but in a frame that draws only the level's part
// (gpu::kSunStill) the last frame's, whose camera may have been another. g_sun_rows_set while SunShadows was sent
// this frame (SunForOcclusion).
static float g_sun_rows[12];
static bool g_sun_rows_set = false;
static float g_sun_p10 = 0, g_sun_width = 0;
// the renderer was asked for this frame's picture by its depth (SunDepth): the level's meshes may go in it
static bool g_sun_sent = false;

// projector: the record nglAddShadowProjector made, its matrix (rows x, y, z, 1) at the start
void SunDepth(uint32_t projector) {
    g_sun_rows_set = false;
    g_sun_sent = false;
    if (!g_turned || !game::Opt().sun_shadows) return;
    uint32_t scene = R32(0x95F6CC);
    if (!scene) return;
    X86HostFp host_fp;
    const float* m = &G<float>(projector);
    const float* cam = &G<float>(kShadowCamera);
    float p10 = G<float>(scene + 0x10 + 10 * 4), p14 = G<float>(scene + 0x10 + 14 * 4);  // the picture's own depth
    // the stage's u, v, s from a point: t = R p + r0, R[j][i] = m[i][j]
    double r[3][3], r0[3];
    for (int j = 0; j < 3; j++) {
        for (int i = 0; i < 3; i++) r[j][i] = m[i * 4 + j];
        r0[j] = m[12 + j];
    }
    double det = r[0][0] * (r[1][1] * r[2][2] - r[1][2] * r[2][1]) - r[0][1] * (r[1][0] * r[2][2] - r[1][2] * r[2][0]) +
                 r[0][2] * (r[1][0] * r[2][1] - r[1][1] * r[2][0]);
    if (!(std::fabs(det) > 1e-30) || !(p10 > 0)) return;
    double inv[3][3];
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) {
            int i1 = (i + 1) % 3, i2 = (i + 2) % 3, j1 = (j + 1) % 3, j2 = (j + 2) % 3;
            inv[j][i] = (r[i1][j1] * r[i2][j2] - r[i1][j2] * r[i2][j1]) / det;
        }
    // a row of the world, w . p + w0, from the stage's coordinates: w . R^-1 (t - r0) + w0
    auto staged = [&](const float* w, float* out) {
        double k0 = w[3];
        for (int j = 0; j < 3; j++) {
            double k = w[0] * inv[0][j] + w[1] * inv[1][j] + w[2] * inv[2][j];
            out[j] = float(k);
            k0 -= k * r0[j];
        }
        out[3] = float(k0);
    };
    d3d::SunPicture sun;
    sun.keep = g_keep;
    sun.id = g_keep == gpu::kSunStill ? g_next.id : g_held.id;
    if (g_keep == gpu::kSunStill && g_read_set) {
        // the world reads the picture the last frame left, by that frame's rows
        staged(g_sun_rows, sun.across);
        staged(g_sun_rows + 4, sun.up);
    } else {
        // this frame's camera: u and v are the projector's own, depth along the camera's look
        for (int j = 0; j < 2; j++) {
            for (int i = 0; i < 4; i++) g_sun_rows[j * 4 + i] = m[i * 4 + j];
        }
        for (int i = 0; i < 3; i++) g_sun_rows[8 + i] = float(cam[8 + i] * p10);
        g_sun_rows[11] = float(-(double(cam[12]) * cam[8] + double(cam[13]) * cam[9] + double(cam[14]) * cam[10]) * p10 + p14);
        g_sun_p10 = p10;
        g_sun_width = G<float>(kShadowWidth);
    }
    staged(g_sun_rows + 8, sun.from);
    sun.gain = g_sun.show / kSunWeight;
    sun.shade = kSunShade;
    sun.bias = kSunBias * g_sun_p10;
    sun.slope = kSunSlope * g_sun_width * g_sun_p10;
    // The shadows end at the square the picture would cover with its camera where it would be now (g_want), not at the
    // held picture's own edge, and kHeldEdge of the width inside it, which the held picture always covers.
    constexpr float kHeldEdge = 0.07f;
    for (int j = 0; j < 2; j++) {
        const float* w = g_sun_rows + j * 4;
        sun.fade[j] = 0.5f - (w[0] * g_want[0] + w[1] * g_want[1] + w[2] * g_want[2] + w[3]);
    }
    sun.fade[2] = g_keep == gpu::kSunWhole ? 0.0f : kHeldEdge;
    d3d::SunShadows(sun);
    g_sun_rows_set = true;
    g_sun_sent = true;
    g_read_set = true;
    g_read_frame = g_frame;
}

// The shade where surfaces meet (ambient_occlusion.cpp) takes away ambient light, which in the sun is a small part of
// what lights a surface: under a soldier standing in the sun it made a dark clump that his shadow, cast aside by the
// sun, did not match. The renderer tells sun from shade by the picture's depth, given where the scene's view lies in
// the picture: the view's matrix (the scene's +0x150, rows x, y, z, place: view = (point, 1) times it) undone and the
// picture's rows applied. In the sun kSunKeep of the shade is left.
constexpr float kSunKeep = 0.3f;
constexpr float kSunShadeBias = 6.0f;  // units: the view's depth read back is rougher than the world's own

namespace game {
void SkyClouds(uint32_t mesh);  // sky_shader.cpp

// the way to the level's sun, the one last found (src/game/reflections.cpp: its glint in the water); false before any
bool SunForWater(float way[3]) {
    if (!(g_sun.sun[2] < 0)) return false;
    for (int k = 0; k < 3; k++) way[k] = -g_sun.sun[k];
    return true;
}

float SunOnPlayer() { return std::clamp(g_sun.open, 0.0f, 1.0f); }

void SunForOcclusion(uint32_t scene) {
    if (!g_sun_rows_set || !scene || !gpu::g_sun_depth_ok.load(std::memory_order_relaxed)) return;
    g_sun_rows_set = false;
    X86HostFp host_fp;
    const float* vm = &G<float>(scene + 0x150);
    double a[3][3], t[3];
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) a[r][c] = vm[r * 4 + c];
        t[r] = vm[12 + r];
    }
    double det = a[0][0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1]) - a[0][1] * (a[1][0] * a[2][2] - a[1][2] * a[2][0]) +
                 a[0][2] * (a[1][0] * a[2][1] - a[1][1] * a[2][0]);
    if (!(std::fabs(det) > 1e-12)) return;
    double inv[3][3];
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) {
            int i1 = (i + 1) % 3, i2 = (i + 2) % 3, j1 = (j + 1) % 3, j2 = (j + 2) % 3;
            inv[j][i] = (a[i1][j1] * a[i2][j2] - a[i1][j2] * a[i2][j1]) / det;
        }
    // point = (view - t) inv, so a row w . point + w0 is k . view + (w0 - k . t) with k[c] = sum over r of inv[c][r] w[r]
    float rows[12];
    for (int j = 0; j < 3; j++) {
        const float* w = &g_sun_rows[j * 4];
        double off = w[3];
        for (int c = 0; c < 3; c++) {
            double k = inv[c][0] * w[0] + inv[c][1] * w[1] + inv[c][2] * w[2];
            rows[j * 4 + c] = float(k);
            off -= k * t[c];
        }
        rows[j * 4 + 3] = float(off);
    }
    d3d::SunOcclusion(rows, kSunKeep, kSunShadeBias * g_sun_p10);
}
}  // namespace game

X86_EXTERN_FUNC(__imp__sub_000704F0);
X86_FUNC(sub_000704F0) {
    bool ours = R32(ctx.esp) == 0x241849;
    uint32_t box = ours ? R32(ctx.esp + 0xC) : 0;
    uint32_t projector = (R32(0x9025A8) + 15) & ~15u;
    if (box) {
        X86HostFp host_fp;
        G<float>(box + 8) = g_laid > 0 ? g_laid : g_down;
    }
    __imp__sub_000704F0(ctx, base);
    float farther = Farther();
    if (!box || !projector || !(g_own_width > 0) || (!(g_laid > 0) && farther == 1.0f && g_down == kOwnDepth)) return;
    X86HostFp host_fp;
    float under = 160.0f;  // the game's camera over the ground a soldier stands on: 100 over an eye 60 high
    float ground = G<float>(kViewOrigin + 8) - g_sun.height;  // the ground under the eye
    float slow = std::max(farther, 4.0f);  // the game's own rate lost the shadows 160 units over the player
    float by[2] = {kOwnDepth * slow, g_own_width * slow};
    float at[2] = {under / kOwnDepth, 0.5f + under / g_own_width};
    for (uint32_t i = 0; i < 2; i++) {
        uint32_t column = projector + 8 + i * 4;
        G<float>(column) = 0, G<float>(column + 0x10) = 0;
        G<float>(column + 0x20) = -1.0f / by[i];
        G<float>(column + 0x30) = at[i] + ground / by[i];
    }
    SunDepth(projector);
}

// Tanks and trucks. The game adds a vehicle to the scene (0x246F67) with "casts no shadow" (the last of
// R_AddDObjSurfaces' six arguments, pushed as 0): under a blot laid straight down a tank hid its own. With the
// shadows falling away from the sun, or reaching further than the game's own, a vehicle casts one like a soldier.
void VehicleShadow(X86Context& ctx, uint8_t*) {
    if (game::Opt().sun_shadows || game::Opt().shadow_distance) W32(ctx.esp + 0x14, 1);
}

// A thing its level's maker marked as casting no shadow (the map's entity has the key for it: 0x2EE284 sets bit 2 of
// the byte at +0xED, and 0x245BDA passes "casts no shadow" for it). With the shadows falling away from the sun, or
// reaching further than the game's own, it casts one like anything else: R_AddDObjSurfaces about to be called for a
// thing that is not a vehicle (0x245BFD), its arguments pushed.
//
// What else has no shadow cannot be given one by the picture of silhouettes the game's shadows are:
// - the level itself, houses, trees, fences and walls with it: each cell's meshes (0x23FEE0), the ground among them,
//   which the picture is laid on. Their shadows are in the level's own lighting.
// - the grass (0x46560) and the sky (0x2474E7)
// - the models of effects, fire and the like (a cell's list at +0x34, 0x2438B0): the picture's scene draws a part by
//   the texture at its material's +0x1C (0x4D74E) and some of these have none (tried: the game stops at 0x6A765)
// - the player, who has no body, and the gun in hand, which is drawn in a scene of its own
void MarkedShadow(X86Context& ctx, uint8_t*) {
    if (!(game::Opt().sun_shadows || game::Opt().shadow_distance) || R32(ctx.esp + 0x14)) return;
    W32(ctx.esp + 0x14, 1);
    static bool told = false;
    if (!told) told = true, LOGR("shadows: a thing its level marks as casting none casts one");
}

// A thing that is not animated and about to cast a shadow (R_AddDObjSurfaces at 0x244415: the cast flag is the byte at
// [ebp+0x1C], its matrix [ebp+0x10], the place at +0x30). A body that has sunk into the ground or fallen through it
// lies under the surface, and along the sun its shadow came up through the ground well away from anything (his
// picture, The Great Crusade: a soldier's shadow alone on the sand). With ground over it, from 40 units above its
// place up to 300, and no floor under it down to 120 below its place (a body in a house has both), it casts none.
// Asked a few times a second for each, by traces.
void BuriedShadow(X86Context& ctx, uint8_t*) {
    if (!game::Opt().sun_shadows && !game::Opt().shadow_distance) return;
    struct Known {
        int64_t at_ms;
        bool buried;
    };
    static std::unordered_map<uint32_t, Known> known;
    uint32_t dobj = R32(ctx.ebp + 8), matrix = R32(ctx.ebp + 0x10);
    if (!dobj || !matrix) return;
    int64_t now = std::chrono::duration_cast<std::chrono::milliseconds>(g_sun.at.time_since_epoch()).count();
    if (known.size() > 2048) known.clear();
    Known& k = known[dobj];
    if (k.at_ms == 0 || now - k.at_ms > 300 || now < k.at_ms) {
        constexpr float kOver = 40.0f, kHigh = 300.0f;
        float place[3] = {G<float>(matrix + 0x30), G<float>(matrix + 0x34), G<float>(matrix + 0x38)};
        X86Context kept = ctx;
        uint32_t top = R32(ctx.esp);
        ctx.esp -= 0x80;
        uint32_t start = ctx.esp, end = ctx.esp + 0x10, zero = ctx.esp + 0x20, result = ctx.esp + 0x30;
        for (int i = 0; i < 3; i++) G<float>(start + i * 4) = G<float>(end + i * 4) = place[i], W32(zero + i * 4, 0);
        G<float>(start + 8) = place[2] + kHigh, G<float>(end + 8) = place[2] + kOver;
        W32(result + 0x20, 0x3F800000);
        ctx.eax = 0x11, ctx.ecx = end;
        CallGuest(ctx, kTracePoint, {result, start, zero, zero, R32(kClientNum)});
        float part = G<float>(result + 0x20);
        bool buried = part > 0.0f && part < 1.0f;
        if (buried) {
            // under a roof it has a floor right under it and is not buried: a body in a house keeps its shadow
            constexpr float kFloor = 160.0f;
            G<float>(start + 8) = place[2] + kOver, G<float>(end + 8) = place[2] + kOver - kFloor;
            W32(result + 0x20, 0x3F800000);
            ctx.eax = 0x11, ctx.ecx = end;
            CallGuest(ctx, kTracePoint, {result, start, zero, zero, R32(kClientNum)});
            float floor = G<float>(result + 0x20);
            if (floor > 0.0f && floor < 1.0f) buried = false;
        }
        ctx = kept;
        W32(ctx.esp, top);
        static int told = 0;
        if (buried && !k.buried && told < 20) {
            told++;
            LOGR("shadows: a thing at %.0f %.0f %.0f has ground %.0f over it, it casts none", place[0], place[1], place[2],
                 kHigh - part * (kHigh - kOver));
        }
        k = {now ? now : 1, buried};
    }
    if (k.buried) *static_cast<uint8_t*>(HostPtr(ctx.ebp + 0x1C)) = 0;
}

// a level's script sets the picture's width (GScr slot 129)
X86_EXTERN_FUNC(__imp__sub_002F4BE0);
X86_FUNC(sub_002F4BE0) {
    {
        X86HostFp host_fp;
        float width = G<float>(ctx.esp + 4);
        if (width > 0) g_own_width = width;
    }
    __imp__sub_002F4BE0(ctx, base);
}

// Shadows in the shape of what casts them.
//
// The game makes the shadow's copy of a model from its coarsest level of detail (DObj_GetCoarsestLod 0x29520 for a
// skinned part, called at 0x2447E2; DObj_SetForcedLod 0x14610 with 4 for a rigid one, at 0x24551E): a few dozen
// triangles, which pass for a soldier as a blot under his feet and not as a shadow lying beside him. And it makes
// the copy only of a part it has just put in the view (nglListAddMesh 0x68850 at 0x244663 and 0x245399 returning
// above 0), so a tank half out of the picture casts half a shadow and a soldier just off screen none.
// With Sun Shadows on the copy is of the level of detail being drawn, and a part out of the view but near the
// camera counts as added, so the function goes on to its shadow.

X86_EXTERN_FUNC(__imp__sub_00029520);
X86_EXTERN_FUNC(__imp__sub_00014610);
X86_EXTERN_FUNC(__imp__sub_00068850);

// Past g_shadow_lod_distance from the eye the copy is the game's own again: a soldier's shadow that far off is a few
// pixels of the screen, and its fewer triangles pass for it. The model being added is R_AddDObjSurfaces' third
// argument, its matrix ([ebp+0x10], the place at +0x30).
static bool NearCaster(const X86Context& ctx) {
    float reach = game::g_shadow_lod_distance;
    uint32_t matrix = R32(ctx.ebp + 0x10);
    if (!(reach > 0) || !matrix) return true;
    X86HostFp host_fp;
    const float* at = &G<float>(matrix + 0x30);
    const float* eye = &G<float>(kViewOrigin);
    float x = at[0] - eye[0], y = at[1] - eye[1], z = at[2] - eye[2];
    return x * x + y * y + z * z < reach * reach;
}

X86_FUNC(sub_00029520) {
    uint32_t dobj = ctx.edx;
    if (game::Opt().sun_shadows && R32(ctx.esp) == 0x2447E7 && dobj && NearCaster(ctx)) {
        int32_t forced = int32_t(R32(dobj + 0x94)), least = int32_t(R32(dobj + 0x98)), lod = int32_t(R32(dobj + 0x90));
        int32_t drawn = forced >= 0 ? forced : least >= 0 ? least : lod;
        if (drawn >= 0 && drawn < 5) {
            ctx.eax = uint32_t(drawn);
            ctx.esp += 4;  // the return
            return;
        }
    }
    __imp__sub_00029520(ctx, base);
}

X86_FUNC(sub_00014610) {
    if (game::Opt().sun_shadows && R32(ctx.esp) == 0x245523 && ctx.eax == 4 && NearCaster(ctx)) {
        ctx.esp += 4;  // not forced: the copy is of the level being drawn
        return;
    }
    __imp__sub_00014610(ctx, base);
}

X86_FUNC(sub_00068850) {
    uint32_t back = R32(ctx.esp), mesh = R32(ctx.esp + 4), matrix = R32(ctx.esp + 8);
    // A frame that draws only the level's part of the shadow picture, for the renderer to keep (SunShadowCamera):
    // nothing that moves goes in the picture's scene, or it would stay in the kept part where it stood.
    if (g_keep == gpu::kSunStill && !g_level_adding && R32(0x95F6CC) && R32(0x90259C) == R32(0x95F6CC)) {
        ctx.eax = 0;
        ctx.esp += 4;  // the return
        return;
    }
    if (back == 0x2474EC) game::SkyClouds(mesh);  // R_RenderView, the mission's sky going into its scene
    __imp__sub_00068850(ctx, base);
    if ((back != 0x244668 && back != 0x24539E) || int32_t(ctx.eax) > 0 || !mesh || !matrix) return;
    if (!game::Opt().sun_shadows) return;
    X86HostFp host_fp;
    const float* at = &G<float>(matrix + 0x30);
    const float* eye = &G<float>(kViewOrigin);
    float x = at[0] - eye[0], y = at[1] - eye[1], z = at[2] - eye[2];
    float reach = kShadowReach * Farther();
    if (x * x + y * y + z * z < reach * reach) ctx.eax = 1;
}

// The level's meshes in the shadow picture (see SunDepth): each of the world's cells, its meshes as 0x23FEE0 adds them
// to the view (the world's matrix from the constants it builds it from), added to the picture's scene ([0x95F6CC],
// chosen around them as R_AddDObjSurfaces does for a model's copy), right after the frame's own world (0x246FA0 called
// at 0x247571, after R_RenderTestShadow made this frame's scene). Only while the renderer keeps the picture's depth: in
// a picture of silhouettes the ground would shadow all it is laid on. The scene's own test keeps out what lies
// outside the picture. A mesh with a part whose material has no texture is left out: the picture's draw binds it
// (0x4D74E) and stops the game without one.
// Not every frame: while the picture's camera is held (SunShadowCamera) the renderer keeps the level's part from the
// frame that drew it, and the frames between put only what moves in the picture.
namespace {
constexpr uint32_t kShadowScene = 0x95F6CC, kShadowsOn = 0x95E700, kPlainShadows = 0x95F6B4;
constexpr uint32_t kSelectScene = 0x5E750, kAddMesh = 0x68850, kWorld = 0x95E608;

// most: the pieces (a mesh's parts, a draw each) this call may add, going on from where the last one stopped
// (g_share), 0 for all that are left. True when the last of the level's meshes has been seen.
bool LevelInPicture(X86Context& ctx, uint32_t most) {
    uint32_t on = R32(kShadowsOn), scene = R32(kShadowScene);
    if (!on || !R32(on + 0x20) || G<uint8_t>(kPlainShadows) || !scene) return false;
    uint32_t world = R32(kWorld);
    world = world ? R32(world + 0x100) : 0;
    if (!world) return false;
    uint32_t count = R32(world + 0x18), cells = R32(world + 0x1C);
    if (!cells || count > 0x4000) return false;
    if (g_share.world != world) g_share = {}, g_share.world = world;
    X86Context kept = ctx;
    ctx.esp = (ctx.esp - 0x100) & ~15u;
    uint32_t matrix = ctx.esp + 0x40;
    {
        X86HostFp host_fp;
        float scale = G<float>(0x82E140);
        for (uint32_t r = 0; r < 3; r++)
            for (uint32_t c = 0; c < 4; c++) G<float>(matrix + r * 16 + c * 4) = G<float>(0x82E160 + r * 16 + c * 4) * scale;
        for (uint32_t c = 0; c < 4; c++) W32(matrix + 48 + c * 4, R32(0x82E290 + c * 4));
    }
    uint32_t before = CallGuest(ctx, kSelectScene, {scene});
    uint32_t added = 0;
    bool done = true;
    for (uint32_t i = g_share.cell; i < count && done; i++) {
        uint32_t cell = cells + i * 0x50, n = R32(cell + 0x40), list = R32(cell + 0x44);
        uint32_t first = i == g_share.cell ? g_share.mesh : 0;
        if (!list || n > 0x1000) continue;
        for (uint32_t m = first; m < n; m++) {
            if (most && added >= most) {
                g_share.cell = i, g_share.mesh = m;  // the next share starts here
                done = false;
                break;
            }
            uint32_t mesh = R32(list + m * 4), sections = mesh ? R32(mesh + 8) : 0, parts = mesh ? R32(mesh + 0xC) : 0;
            if (!mesh || !parts || sections > 256) continue;
            bool bare = false;
            for (uint32_t s = 0; s < sections && !bare; s++) {
                uint32_t section = R32(parts + s * 8 + 4), material = section ? R32(section + 4) : 0;
                bare = !material || !R32(material + 0x1C);
            }
            if (!bare && int32_t(CallGuest(ctx, kAddMesh, {mesh, matrix, 0, 0})) > 0) added += sections, g_share.meshes++;
        }
    }
    CallGuest(ctx, kSelectScene, {before});
    ctx = kept;
    g_share.pieces += added;
    if (!done) return false;
    static bool told = false;
    if (g_share.meshes && !told) {
        told = true;
        LOGR("shadows: the level's meshes are in the shadow picture (%u of them here)", g_share.meshes);
    }
    return true;
}
}  // namespace

X86_EXTERN_FUNC(__imp__sub_00246FA0);
X86_FUNC(sub_00246FA0) {
    bool frame = R32(ctx.esp) == 0x247576;
    __imp__sub_00246FA0(ctx, base);
    if (!frame) return;
    // only in a frame whose picture the renderer was told to read by its depth, and once it has said that works
    // and not in one that draws what moves over the level's part the renderer kept
    bool sent = g_sun_sent;
    g_sun_sent = false;
    g_frame++;
    if (sent && g_keep != gpu::kSunMoving && gpu::g_sun_depth_ok.load(std::memory_order_relaxed)) {
        bool share = g_keep == gpu::kSunStill;
        if (!share) g_share = {};  // all of it, from the first
        uint32_t world = g_share.world;
        g_level_adding = true;
        bool done = LevelInPicture(ctx, share ? g_share_most : 0);
        g_level_adding = false;
        if (!share) return;
        if (world && world != g_share.world) {
            // another level's meshes under a part half drawn: begun again, whole
            g_building = false;
            g_held.set = false;
        } else if (done) {
            // the part is whole: its camera is the held one from the next frame
            g_level_pieces = std::max(g_share.pieces, 1u);
            g_held = g_next;
            g_building = false;
        }
    }
}
