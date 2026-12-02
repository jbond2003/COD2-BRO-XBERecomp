// Water (Graphics; the game's own unless chosen). Reflections: the sea, a river or a pond mirrors what stands over
// it. New: the port's own water is drawn in its place.
//
// The game draws a body of water as one level sheet in the world scene's solid list: a few vertices, no blend, depth
// written, its own pixel shader over an animated picture on stages 0 and 1 (w_l1_0000.dds and on, wave0000.dds and
// on; water_l2_<mission>.dds where the water stands still) and highlights on stage 2 (water_l3_<mission>.dds).
// Nothing of that is changed. The renderer draws the sheet a second time over itself (d3d::Reflections) with what the
// last frame's picture held along each pixel's mirrored line of sight: the sky, the far shore, a ship. It knows the
// sheet by the picture on stage 0, which this file marks (gpu::texture_override's marker): the pictures are files of
// the missions' area packs (D:\sp\<mission>\...\<area>.cod), 128 texels square, and a texture in memory holds the
// file's bytes past its header. The surf's foam strips (water_l3_omaha on stage 0, alpha tested) and the splashes
// (water_wave) are other pictures and stay as they are.
//
// New water is that second draw covering the first: waves that move, the water's own colour darker where it is looked
// down into, the mirror, the sky's colour where the picture has nothing to mirror, and the sun's glint. The renderer
// is told the colours, which are the mission's: the water's is what the game's picture of it averages (the picture
// last put in a texture), the sky's what the mission's dome averages (src/game/sky.cpp), the sun the one the shadows
// fall away from (src/game/shadows.cpp). Far off and in the fog the game's own sheet shows.
//
// And it answers what falls in it. The game's splashes are effects of its own (apsEffect, files *.bpe:
// impact_smg_water, grenade_water, artillery_water and the like), made by one function of the game's (the hook at
// 0x23C1DE, the effect just made: ebx its definition, the name at +0x6C, [esp+0x24] its matrix, the place its fourth
// row). The places of the last few are sent with the frame, each with its kind, and the renderer draws what the water
// does under the game's splash: it is pushed down, waves run out from it, the water is churned white where the game's
// column rose and the spray speckles it as it falls back. How wide and how long is by the kind, from the size and the
// times of the game's own effect (kLife below; the renderer's shader has the rest).
//
// And it is pocked by the rain. The game plays a mission's rain as one more effect of its own, which follows the
// player (rain_heavy_lc.bpe at Eilendorf: the mission's script starts it out of doors and stops it indoors). It is
// one of the client's effects: a slot of 0x1C bytes in the table at [0x95F6E4] (240 of them; +4 the effect, cleared
// when it is stopped), and the slots not in use are listed from 0x988814 (their count at 0x988810, a slot's number
// the high half of an entry). The same hook sees it made (ebp the slot, esi the effect); while that slot still holds
// that effect it rains, and the renderer is told how hard.
//
// The renderer needs the frame's view before the water is drawn: the hook is in nglRenderSceneTree (0x74330) ahead of
// the scene's solid list (the call at 0x743F6; src/game/ambient_occlusion.cpp's comes after it). A scene: +0x10 its
// camera to screen matrix, +0x150 its world to camera matrix (row vectors, the world's up its third row), +0x300 1
// for perspective, +0x30C the solid nodes, +0x3C8 how far it sees.

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cctype>
#include <cstring>
#include <filesystem>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>
#include <utility>
#include <vector>

#include "common/options.h"
#include "core/log.h"
#include "cpu/x86_ops.h"
#include "gpu/texture.h"
#include "gpu/texture_override.h"
#include "kernel/disc.h"
#include "kernel/kernel.h"
#include "xdk/d3d8.h"

namespace game {

std::vector<std::pair<std::string, std::vector<uint8_t>>> ReadPackFiles(const char* pack,
                                                                        const std::vector<std::string>& starts);
bool SkyTone(float tone[3]);     // sky.cpp: the colour of the sky last drawn
bool SunForWater(float way[3]);  // shadows.cpp: the way to the level's sun
uint8_t SkyMarks(const gpu::TextureDesc& d, const uint8_t* guest);  // sky_shader.cpp: the pictures of a mission's sky
void SkyScene();  // sky_shader.cpp: a scene about to be drawn

namespace {

constexpr uint32_t kScene = 0x90259C;
constexpr uint32_t kFrontEnd = 0x95F8F8;
constexpr float kWorldFar = 500.0f;  // a scene that sees less far is not the world's
constexpr float kStrength = 1.0f;    // of the mirror the renderer works out
// new water: how rough each kind is drawn. The sea's frames (w_l1_) at full; the other moving water (wave00) a
// little less; water that stands still in the game (water_l2) calm.
constexpr float kRoughSea = 1.0f, kRoughMoving = 0.75f, kRoughStill = 0.45f;
constexpr float kGlint = 0.9f;       // the sun's glint: this much of the sky's brightness, at most kMostGlint
constexpr float kMostGlint = 0.6f;
constexpr float kEase = 2.0f;        // the colours go to another water's or sky's at this rate a second
// What fell in the water, by the game's effect. The kinds: 1 a rifle's or a submachine gun's round
// (impact_smg_water: spray 50 units high for half a second), 2 a heavy machine gun's (impact_hmg_water: twice that),
// 3 a cannon's (impact_umg_water: a column), 4 a small thing fallen in (water_splash_small: a body, a crate; 50 units
// across), 5 a large one (water_splash_large: 100 across), 6 a grenade (grenade_water: a column 75 high, a ring that
// spreads for 2 s), 7 a tank's shell (tank_water: 300 high), 8 an artillery shell or a bomb (artillery_water: a column
// hundreds of units high, mist for 4 s). How long the water shows each, seconds: the renderer's shader has the same.
constexpr int kKinds = 9;
constexpr float kLife[kKinds] = {0, 3.0f, 3.5f, 4.5f, 4.5f, 5.5f, 5.0f, 6.5f, 10.0f};

// the rain: the client's effect slots, the list of the free ones
constexpr uint32_t kFxSlots = 0x95F6E4, kFxFree = 0x988810, kFxSlotSize = 0x1C, kFxMost = 0xF0;
struct Rain {
    uint32_t table = 0, slot = 0, effect = 0;  // slot 0: none
    float hard = 0;                            // to 1
};
Rain g_rain;  // the game's thread alone

struct Splash {
    float at[3] = {};
    int kind = 0;     // 0 none
    double born = 0;  // Seconds()
};
Splash g_splashes[d3d::kWaterSplashes];  // the game's thread alone

double Seconds() {
    static const auto start = std::chrono::steady_clock::now();
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
}

// How hard it rains now, 0 when it does not: the rain's effect is still in its slot.
float RainNow() {
    using namespace kernel;
    if (!g_rain.slot) return 0;
    bool there = R32(kFxSlots) == g_rain.table && R32(g_rain.slot + 4) == g_rain.effect;
    uint32_t number = (g_rain.slot - g_rain.table) / kFxSlotSize, spare = std::min(R32(kFxFree), kFxMost);
    for (uint32_t i = 0; there && i < spare; i++) there = G<uint16_t>(kFxFree + 6 + i * 4) != number;
    if (!there) g_rain.slot = 0;
    return there ? g_rain.hard : 0.0f;
}

// What kind of splash an effect of that name is (kLife's kinds): 0 none (the bow waves and drips that run on and on
// are not), -1 a water effect this does not know.
constexpr uint32_t kTracePoint = 0x286D00;   // CG_TracePoint: eax mask, ecx end; result, start, mins, maxs, skip
constexpr uint32_t kClientNum = 0x9725CC;
constexpr uint32_t kViewOrigin = 0x95E240;
constexpr uint32_t kViewForward = 0x972BC0;
constexpr uint32_t kWeaponDefs = 0x95F4D8;   // the loaded weapons' definitions, by index (the name at +8)
constexpr uint32_t kWeaponInHand = 0x9725D0;

int SplashKind(const char* name) {
    auto has = [name](const char* part) { return std::strstr(name, part) != nullptr; };
    if (!has("water")) return 0;
    if (has("drip") || has("bow") || has("surf") || has("wheel") || has("waterfall") || has("wake")) return 0;
    if (has("artillery") || has("mortar") || has("bomb") || has("stuka") || has("explo") || has("flak") || has("mine")) return 8;
    if (has("tank") || has("rocket") || has("bazooka") || has("panzer")) return 7;
    if (has("grenade")) return 6;
    if (has("impact")) return has("umg") ? 3 : has("hmg") ? 2 : 1;
    if (has("splash")) return has("small") ? 4 : 5;
    return -1;
}

struct Water {
    uint32_t width = 0, height = 0;
    std::vector<uint8_t> level0;
    float tone[3] = {};  // what the picture averages
    float rough = 1;
};

std::vector<Water> g_waters;          // the sheets' pictures, each once
std::atomic<bool> g_ready{false};     // g_waters is whole
std::atomic<int> g_drawn{-1};         // the one of them last put in a texture: the water of where the player is
std::once_flag g_read;

uint32_t U32(const std::vector<uint8_t>& d, size_t at) {
    uint32_t v = 0;
    if (at + 4 <= d.size()) std::memcpy(&v, d.data() + at, 4);
    return v;
}

bool Ends(const std::string& s, const char* end) {
    size_t n = std::strlen(end);
    return s.size() >= n && s.compare(s.size() - n, n, end) == 0;
}

// what a picture's first level averages, from its blocks' two colours and how many texels take each
void Tone(const std::vector<uint8_t>& level0, bool dxt1, float tone[3]) {
    size_t size = dxt1 ? 8 : 16;
    double sum[3] = {};
    size_t blocks = 0;
    for (size_t at = 0; at + size <= level0.size(); at += size, blocks++) {
        const uint8_t* c = level0.data() + at + (dxt1 ? 0 : 8);
        uint16_t c0 = uint16_t(c[0] | c[1] << 8), c1 = uint16_t(c[2] | c[3] << 8);
        uint32_t bits = uint32_t(c[4]) | uint32_t(c[5]) << 8 | uint32_t(c[6]) << 16 | uint32_t(c[7]) << 24;
        bool four = !dxt1 || c0 > c1;
        // each texel's share of the first colour (the rest is the second's; three colour blocks' fourth is black)
        static constexpr double kFour[4] = {1, 0, 2.0 / 3, 1.0 / 3}, kThree[4] = {1, 0, 0.5, 0};
        double first = 0, second = 0;
        for (int i = 0; i < 16; i++) {
            uint32_t pick = (bits >> (2 * i)) & 3;
            first += four ? kFour[pick] : kThree[pick];
            second += four ? 1 - kFour[pick] : (pick == 3 ? 0 : 1 - kThree[pick]);
        }
        const double a[3] = {double(c0 >> 11) / 31, double((c0 >> 5) & 63) / 63, double(c0 & 31) / 31};
        const double b[3] = {double(c1 >> 11) / 31, double((c1 >> 5) & 63) / 63, double(c1 & 31) / 31};
        for (int k = 0; k < 3; k++) sum[k] += (a[k] * first + b[k] * second) / 16;
    }
    for (int k = 0; k < 3; k++) tone[k] = blocks ? float(sum[k] / double(blocks)) : 0.3f;
}

void WalkDisc(const kernel::Disc::Entry& dir, const std::string& path, std::vector<std::string>& out) {
    for (const kernel::Disc::Entry& e : dir.children) {
        if (e.dir) {
            WalkDisc(e, path + "\\" + e.name, out);
        } else {
            std::string name = e.name;
            for (char& c : name) c = char(std::tolower(static_cast<unsigned char>(c)));
            if (Ends(name, ".cod")) out.push_back(path + "\\" + e.name);
        }
    }
}

// every pack under D:\sp, from the disc image or the folder
std::vector<std::string> Packs() {
    std::vector<std::string> out;
    const std::string root = "D:\\sp";
    if (const kernel::Disc* disc = kernel::MountedDisc()) {
        const kernel::Disc::Entry* sp = disc->Find(std::string_view("sp"));
        if (sp && sp->dir) WalkDisc(*sp, root, out);
        return out;
    }
    std::string host = kernel::ResolvePath(root, 0);
    if (host.empty()) return out;
    namespace fs = std::filesystem;
    std::error_code ec;
    fs::recursive_directory_iterator it(fs::path(host), ec);
    for (; !ec && it != fs::recursive_directory_iterator(); it.increment(ec)) {
        std::error_code is;
        if (!it->is_regular_file(is)) continue;
        std::string ext = it->path().extension().string();
        for (char& c : ext) c = char(std::tolower(static_cast<unsigned char>(c)));
        if (ext != ".cod") continue;
        std::string rel = fs::relative(it->path(), fs::path(host), is).generic_string();
        if (is || rel.empty()) continue;
        for (char& c : rel)
            if (c == '/') c = '\\';
        out.push_back(root + "\\" + rel);
    }
    return out;
}

// off the render thread (some hundreds of packs' directories): then every texture is asked about again
void Read() {
    std::vector<Water> found;
    std::vector<std::string> packs = Packs();
    for (const std::string& pack : packs) {
        for (auto& [name, dds] : ReadPackFiles(pack.c_str(), {"w_l1_", "wave0", "water_l2"})) {
            if (!Ends(name, ".dds") || dds.size() <= 128 || std::memcmp(dds.data(), "DDS ", 4)) continue;
            Water w;
            w.height = U32(dds, 12);
            w.width = U32(dds, 16);
            const char* fourcc = reinterpret_cast<const char*>(dds.data() + 84);
            bool dxt1 = !std::memcmp(fourcc, "DXT1", 4);
            bool dxt35 = !std::memcmp(fourcc, "DXT3", 4) || !std::memcmp(fourcc, "DXT5", 4);
            if ((!dxt1 && !dxt35) || w.width < 16 || w.height < 16 || w.width > 1024 || w.height > 1024 ||
                (w.width & 3) || (w.height & 3))
                continue;
            size_t size = size_t(w.width / 4) * (w.height / 4) * (dxt1 ? 8 : 16);
            if (128 + size > dds.size()) continue;
            w.level0.assign(dds.begin() + 128, dds.begin() + 128 + size);
            Tone(w.level0, dxt1, w.tone);
            w.rough = !name.compare(0, 5, "w_l1_") ? kRoughSea : !name.compare(0, 5, "wave0") ? kRoughMoving : kRoughStill;
            bool have = false;
            for (const Water& o : found) have = have || (o.width == w.width && o.height == w.height && o.level0 == w.level0);
            if (!have) found.push_back(std::move(w));
        }
    }
    LOGR("reflections: %zu pictures of water found in %zu packs", found.size(), packs.size());
    g_waters = std::move(found);
    g_ready.store(true);
    if (!g_waters.empty()) gpu::texture_override::Changed();
}

// render thread: what the renderer is to know of a texture's bytes
uint8_t Mark(const gpu::TextureDesc& d, const uint8_t* guest) {
    std::call_once(g_read, [] { std::thread(Read).detach(); });
    if (uint8_t sky = SkyMarks(d, guest)) return sky;
    // Original: the game's water is left as it is, not even marked
    if (!game::Opt().water || !g_ready.load() || d.cube || d.depth > 1) return 0;
    for (size_t i = 0; i < g_waters.size(); i++) {
        const Water& w = g_waters[i];
        if (w.width == d.width && w.height == d.height && gpu::LevelSize(d, 0) == w.level0.size() &&
            !std::memcmp(guest, w.level0.data(), w.level0.size())) {
            g_drawn.store(int(i), std::memory_order_relaxed);
            return gpu::texture_override::kMirror;
        }
    }
    return 0;
}

// New water's colours for this frame, false while no water's picture is known. They ease to another water's or
// sky's (an area's pictures are put in textures as it comes near, not when its water is first seen).
bool NewWater(const float* fog, d3d::Water& out) {
    int drawn = g_drawn.load(std::memory_order_relaxed);
    if (!g_ready.load() || drawn < 0 || size_t(drawn) >= g_waters.size()) return false;
    const Water& w = g_waters[size_t(drawn)];
    float want[7] = {w.tone[0], w.tone[1], w.tone[2], w.rough};
    // the sky: the mission's dome; without one the scene's fog, which is made to meet it; else an overcast grey
    if (!SkyTone(want + 4)) {
        for (int k = 0; k < 3; k++) want[4 + k] = fog ? fog[k] : 0.6f;
    }
    static float now[7];
    static bool set = false;
    static auto at = std::chrono::steady_clock::now();
    auto time = std::chrono::steady_clock::now();
    float step = std::clamp(std::chrono::duration<float>(time - at).count() * kEase, 0.0f, 1.0f);
    at = time;
    for (int k = 0; k < 7; k++) now[k] = set ? now[k] + (want[k] - now[k]) * step : want[k];
    set = true;
    for (int k = 0; k < 3; k++) out.tone[k] = now[k], out.sky[k] = now[4 + k];
    out.rough = now[3];
    // the glint is the sky's light: dim in a mission at night
    float bright = 0.3f * now[4] + 0.59f * now[5] + 0.11f * now[6];
    out.glint = SunForWater(out.sun) ? std::min(bright * kGlint, kMostGlint) : 0.0f;
    if (!(out.glint > 0)) out.sun[0] = out.sun[1] = 0, out.sun[2] = 1;
    // the rain comes on and goes off over a second or so
    static float rain = 0;
    rain += (RainNow() - rain) * step;
    out.rain = rain > 0.01f ? rain : 0.0f;
    // what fell in it and has not died away
    double seconds = Seconds();
    for (int i = 0; i < d3d::kWaterSplashes; i++) {
        Splash& s = g_splashes[i];
        float age = float(seconds - s.born);
        if (s.kind && !(age >= 0 && age < kLife[s.kind])) s.kind = 0;
        for (int k = 0; k < 3; k++) out.splash[i][k] = s.at[k];
        out.splash[i][3] = s.kind ? age + 16.0f * float(s.kind) : 0.0f;
    }
    return true;
}

// the game's thread: a splash at a place of the world. It takes the place of the one nearest its end.
void AddSplash(const float* at, int kind) {
    double seconds = Seconds();
    int slot = 0;
    float most = -1;
    for (int i = 0; i < d3d::kWaterSplashes; i++) {
        const Splash& s = g_splashes[i];
        // (a round's before a shell's: a burst of fire into the water does not push the large ones out)
        float spent = s.kind ? float(seconds - s.born) / kLife[s.kind] + (s.kind <= 3 ? 0.5f : 0.0f) : 2.0f;
        if (spent > most) most = spent, slot = i;
    }
    // a round's own splash where one was put a moment ago (ShotAtWater's, then the game's for the same round) is one
    if (kind <= 3) {
        for (const Splash& o : g_splashes) {
            float dx = o.at[0] - at[0], dy = o.at[1] - at[1];
            if (o.kind && o.kind <= 3 && seconds - o.born < 0.3 && dx * dx + dy * dy < 50.0f * 50.0f) return;
        }
    }
    Splash& s = g_splashes[slot];
    for (int k = 0; k < 3; k++) s.at[k] = at[k];
    s.kind = kind;
    s.born = seconds;
}

// How far along the line from one place to another the game's own trace stops (CG_TracePoint), 1 when at nothing
float TraceTo(X86Context& ctx, const float* from, const float* to, uint32_t mask) {
    using namespace kernel;
    X86Context kept = ctx;
    uint32_t top = R32(ctx.esp);
    ctx.esp -= 0x80;  // start, end, a point for mins and maxs, the result (0x40)
    uint32_t start = ctx.esp, end = ctx.esp + 0x10, zero = ctx.esp + 0x20, result = ctx.esp + 0x30;
    for (uint32_t i = 0; i < 3; i++) G<float>(start + i * 4) = from[i], G<float>(end + i * 4) = to[i], W32(zero + i * 4, 0);
    W32(result + 0x20, 0x3F800000);
    ctx.eax = mask, ctx.ecx = end;
    CallGuest(ctx, kTracePoint, {result, start, zero, zero, R32(kClientNum)});
    float part = G<float>(result + 0x20);
    ctx = kept;
    W32(ctx.esp, top);
    return part >= 0.0f && part <= 1.0f ? part : 1.0f;
}

// The player has fired (the flash at the muzzle was just made, at this place). The game makes no splash for a round
// of a mounted gun into the sea (the boat's .50 at Gela: no effect at all), so the new water had nothing to answer.
// The round is followed along the view: where it meets the water (the level's water volume answers a trace of
// contents 0x800 and 0x20) before anything solid, a round's splash is put.
void ShotAtWater(X86Context& ctx, const float* flash) {
    using namespace kernel;
    constexpr float kNear = 200.0f;    // a flash this near the eye is the player's own gun's
    constexpr float kReach = 6000.0f;  // how far a round is followed
    X86HostFp host_fp;
    float eye[3], to[3], way[3], far2 = 0, length = 0;
    for (uint32_t i = 0; i < 3; i++) {
        eye[i] = G<float>(kViewOrigin + i * 4);
        way[i] = G<float>(kViewForward + i * 4);
        far2 += (flash[i] - eye[i]) * (flash[i] - eye[i]);
        length += way[i] * way[i];
    }
    if (!(far2 < kNear * kNear) || !(length > 0.9f && length < 1.1f)) return;
    for (int i = 0; i < 3; i++) to[i] = eye[i] + way[i] * kReach;
    float wet = TraceTo(ctx, eye, to, 0x820);
    if (!(wet > 0.0f && wet < 1.0f)) return;
    float solid = TraceTo(ctx, eye, to, 0x11);
    if (solid < wet) return;
    float at[3];
    for (int i = 0; i < 3; i++) at[i] = eye[i] + way[i] * kReach * wet;
    // a machine gun's round (and a mounted gun's, with no gun in hand) throws up more than a rifle's
    uint32_t defs = R32(kWeaponDefs), def = defs ? R32(defs + R32(kWeaponInHand) * 4) : 0, name = def ? R32(def + 8) : 0;
    const char* gun = name ? static_cast<const char*>(HostPtr(name)) : "";
    bool heavy = !*gun || !std::strncmp(gun, "none", 4) || !std::strncmp(gun, "mg", 2) || std::strstr(gun, "cal") ||
                 std::strstr(gun, "lmg") || !std::strncmp(gun, "bar", 3);
    AddSplash(at, heavy ? 2 : 1);
}

}  // namespace

void InitReflections() { gpu::texture_override::SetMarker(Mark); }

}  // namespace game

// nglRenderSceneTree, the scene's solid list about to be drawn
void WaterReflections(X86Context&, uint8_t*) {
    using namespace kernel;
    game::SkyScene();
    if (game::Opt().water == 1) game::Opt().water = 2;  // Reflections is no longer a choice: New in its place
    uint32_t water = game::Opt().water;
    // the water's pictures are marked with Reflections or New alone: every texture is asked again when that changes
    static int marked = -1;
    if (int(water != 0) != marked) {
        if (marked >= 0) gpu::texture_override::Changed();
        marked = int(water != 0);
    }
    if (!water || R32(game::kFrontEnd)) return;
    uint32_t scene = R32(game::kScene);
    X86HostFp host_fp;
    bool solid = scene && R32(scene + 0x300) == 1 && R32(scene + 0x30C);
    // the world's scene, the first of a run of them (as the ambient occlusion tells it)
    static bool sent = false;
    if (!solid || !(G<float>(scene + 0x3C8) > game::kWorldFar)) {
        sent = false;
        return;
    }
    if (sent) return;
    sent = true;
    // the ripples' clock: counted round 64 seconds, which each ripple's turns divide
    double seconds = game::Seconds();
    // new water, once a picture of the mission's water is known; until then (and where none is) the mirror alone
    d3d::Water whole{};
    float fog[3];
    bool fogged = G<uint8_t>(scene + 0x384) != 0;
    for (int k = 0; k < 3; k++) fog[k] = std::clamp(G<float>(scene + 0x3A0 + uint32_t(k) * 4), 0.0f, 1.0f);
    bool is_new = water >= 2 && game::NewWater(fogged ? fog : nullptr, whole);
    d3d::Reflections(&G<float>(scene + 0x10), &G<float>(scene + 0x150), game::kStrength, float(std::fmod(seconds, 64.0)),
                     is_new ? &whole : nullptr);
}

// The game has made an effect: ebx its definition, [esp+0x24] the matrix it is placed by, ebp its slot, esi the
// effect. New water keeps the place of one that is a splash, and knows the rain by its effect.
void WaterSplash(X86Context& ctx, uint8_t*) {
    using namespace kernel;
    uint32_t def = ctx.ebx, matrix = R32(ctx.esp + 0x24), slot = ctx.ebp;
    if (slot && slot == game::g_rain.slot) game::g_rain.slot = 0;  // the rain's slot has another effect now
    if (!def || !matrix) return;
    char name[48];
    size_t n = 0;
    for (; n + 1 < sizeof(name); n++) {
        char c = char(G<uint8_t>(def + 0x6C + uint32_t(n)));
        if (!c) break;
        name[n] = char(std::tolower(static_cast<unsigned char>(c)));
    }
    name[n] = 0;
    if (slot && (!std::strncmp(name, "rain", 4) || std::strstr(name, "_rain"))) {
        if (game::RainNow() > 0) return;  // the one that is playing stays the one that is followed
        float hard = std::strstr(name, "heavy") ? 1.0f : std::strstr(name, "light") ? 0.5f : 0.75f;
        game::g_rain = {R32(game::kFxSlots), slot, ctx.esi, hard};
        static bool told = false;
        if (!told) LOGR("water: it rains (the effect %s)", name);
        told = true;
        return;
    }
    if (game::Opt().water < 2) return;
    if (!std::strncmp(name, "mf_", 3)) {
        game::ShotAtWater(ctx, &G<float>(matrix + 0x30));
        return;
    }
    int kind = game::SplashKind(name);
    if (kind < 0) {
        // told once each, so that a log names the splashes this does not know yet
        static std::vector<std::string> told;
        if (told.size() < 24 && std::find(told.begin(), told.end(), name) == told.end()) {
            told.emplace_back(name);
            LOGR("water: the effect %s is not taken for a splash", name);
        }
        return;
    }
    if (!kind || kind >= game::kKinds) return;
    X86HostFp host_fp;
    float at[3];
    for (uint32_t k = 0; k < 3; k++) at[k] = G<float>(matrix + 0x30 + k * 4);
    game::AddSplash(at, kind);
}
