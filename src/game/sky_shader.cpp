// The sky's clouds (Graphics, Sky: New).
//
// A mission's sky is one model, drawn first in the frame in a scene of its own, centred on the player
// (R_RenderView adds it at 0x2474E7: nglListAddMesh of [[0x95E608] + 0x108], scaled, at the view's place). Its parts
// are drawn in a set order, each a picture laid on a few triangles: the dome (sky_<mission>_bkgd, not blended), then
// blended over it the sun's glow (_glow, one square towards the sun; Gela's moon is _moonglow), a haze round the
// horizon (_horizon), sheets and strips of painted cloud that slide (_cl_top, _cl_btm, _cl_s, _cloud_btm and the
// like), and what a mission adds of its own (Gela's burning city). The pictures are small, and the clouds are the
// same few texels sliding by.
//
// With Sky set to New the renderer draws the clouds (d3d::Clouds, told as the sky's scene is drawn): two sheets that drift, lit from the sun's side,
// the sun and its glow, by night the stars and the moon's glow through the cloud gathered over it. It draws them over
// the dome as the game drew it, and leaves out the game's parts they stand in for: the painted clouds, the glow's
// square and the moon. The horizon's haze and a mission's own parts are drawn as before. Nothing is made up about the
// mission: where the sun or the moon stands is where the game's model has its glow, the glow's colour is its
// picture's, the clouds' three colours are taken from the mission's cloud pictures (the darkest of them, the mean,
// the lightest), how much cloud from how much of those pictures is cloud, the drift from how fast the game slides
// them, and night from how dark the dome is.
//
// The renderer knows the parts by their pictures (gpu::texture_override's marker, asked on the render thread): each
// picture's texels are hashed here, from the game's memory, when a mission's sky is first seen.
//
// The renderer also lays the clouds' shadows on the world (Graphics, Cloud Shadows; d3d::CloudShade, sent from the
// ambient occlusion's place in the frame: after a scene's solid things, before the see-through ones): the sky's
// first sheet of cloud laid over the ground, kShadowSize a patch, drifting the way the sky's clouds do. In that same
// draw shade takes a little of the sky's colour: the clouds' shade and the ambient occlusion's. The gun's scene gets
// the shade of the place the player stands at.
//
// A mesh: +8 how many parts, +0xC their table (8 bytes a part, the part at +4). A part: +4 its material, +0x10 the
// centre of the sphere round it, +0x40 how many vertices, +0x44 the vertices (24 bytes: the place, the picture's
// coordinates, the colour as B G R A). A material: +0x18 the picture's name (a hash, then the text), +0x1C the
// picture, +0x24 and +0x28 how fast it slides. A picture: +0x10 its width, +0x14 its height, +0x24 its texels, +0x84
// its format in the second byte (0x0C DXT1, 0x0E DXT3, 0x0F DXT5, 0x06 four bytes a texel).

#include <algorithm>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

#include "common/options.h"
#include "core/log.h"
#include "cpu/x86_ops.h"
#include "gpu/shaders.h"
#include "gpu/texture.h"
#include "gpu/texture_override.h"
#include "kernel/kernel.h"
#include "kernel/memory.h"
#include "xdk/d3d8.h"

namespace game {

float SunOnPlayer();  // shadows.cpp: 0 where the level's sun does not reach the player to 1 in it

namespace {

using kernel::G;
using kernel::R32;

constexpr uint32_t kWorld = 0x95E608, kWorldSky = 0x108, kScene = 0x90259C;
constexpr uint32_t kMostParts = 32, kMostVertices = 4096;
// The shadows are small for clouds and dark, with a clear edge: at a cloud's own size (a few thousand units) one
// shadow covered all that is in view, and soft at 30% they could not be told from no shadows at all (his word on the
// first preview). Patches of sun and shade a few steps across can be seen moving.
constexpr float kShadowSize = 160.0f;    // about the width of a patch of shade (the game's units are about an inch)
constexpr float kShadowSoft = 0.36f;     // how far a patch fades from its edge to its dark middle, in the cloud's thickness
constexpr float kShadowDrift = 10.0f;    // the shadows' sheets drifted for each of the sky's: about 2 feet to 8 a second
constexpr float kCloudsMost = 0.45f;     // how much a cloud's shadow darkens the ground in the open
constexpr float kTintMost = 0.6f;        // how much of the sky's colour a full shade takes
constexpr float kNightBelow = 0.19f, kNightOver = 0.07f;  // a dome this dark on the whole is a night's, all of it at 0.12

enum Kind { kOther, kDome, kGlow, kMoon, kCloud, kStrip };

struct Marked {
    uint32_t size = 0;
    uint64_t hash = 0;
    uint8_t mark = 0;
};
std::mutex g_lock;
std::vector<Marked> g_marked;  // the pictures of the sky last seen, for the render thread

struct Known {
    uint32_t mesh = 0, texels = 0;  // what it is of: the mesh, and its first picture's texels
    bool ok = false;
    bool sun = false;                // it has a sun by day
    float tint[3] = {1, 1, 1};       // the dome's colour with its brightness taken out, made stronger
    d3d::Sky sky{};
};
Known g_known;       // the game's thread alone
uint32_t g_scene = 0;  // the sky's scene of the frame being put together, until it is drawn
bool g_sent = false;   // the renderer was told of this frame's sky (SkyScene)
float g_drift[2] = {};  // how far the shadows' sheet had drifted then

bool There(uint32_t va, uint32_t size) {
    return va >= 0x10000 && size && va + size > va && mem::IsCommitted(va) && mem::IsCommitted(va + size - 1);
}

Kind KindOf(const std::string& name, uint32_t vertices) {
    auto has = [&](const char* part) { return name.find(part) != std::string::npos; };
    auto ends = [&](const char* end) {
        size_t n = std::strlen(end);
        return name.size() >= n && name.compare(name.size() - n, n, end) == 0;
    };
    if (ends("_bkgd")) return kDome;
    if (has("fire")) return kOther;
    if (has("moon")) return kMoon;
    if (has("_cl_s")) return kStrip;
    if (has("_cl_") || has("cloud")) return kCloud;
    // (a glow of several squares is not the sun's: Gela's, round its fires)
    if (ends("_glow")) return vertices == 4 ? kGlow : kStrip;
    return kOther;
}

struct Texel {
    float rgb[3], a;
};

// a picture's texels, in no order (only what they add up to is asked of them); empty for a format not known
std::vector<Texel> Texels(uint32_t picture) {
    std::vector<Texel> out;
    uint32_t w = R32(picture + 0x10), h = R32(picture + 0x14), data = R32(picture + 0x24);
    uint32_t format = (R32(picture + 0x84) >> 8) & 0xFF;
    if (!w || !h || w > 1024 || h > 1024 || (w & 3) || (h & 3)) return out;
    if (format == 0x06) {
        if (!There(data, w * h * 4)) return out;
        out.resize(size_t(w) * h);
        const uint8_t* p = &G<uint8_t>(data);
        for (size_t i = 0; i < out.size(); i++, p += 4) out[i] = {{p[2] / 255.0f, p[1] / 255.0f, p[0] / 255.0f}, p[3] / 255.0f};
        return out;
    }
    bool dxt1 = format == 0x0C, dxt3 = format == 0x0E, dxt5 = format == 0x0F;
    if (!dxt1 && !dxt3 && !dxt5) return out;
    uint32_t block_bytes = dxt1 ? 8 : 16, blocks = (w / 4) * (h / 4);
    if (!There(data, blocks * block_bytes)) return out;
    out.reserve(size_t(w) * h);
    const uint8_t* block = &G<uint8_t>(data);
    for (uint32_t b = 0; b < blocks; b++, block += block_bytes) {
        const uint8_t* colour = block + (dxt1 ? 0 : 8);
        uint16_t c0 = uint16_t(colour[0] | colour[1] << 8), c1 = uint16_t(colour[2] | colour[3] << 8);
        float pal[4][3];
        auto rgb = [](uint16_t c, float* o) {
            o[0] = float(c >> 11) / 31.0f;
            o[1] = float((c >> 5) & 63) / 63.0f;
            o[2] = float(c & 31) / 31.0f;
        };
        rgb(c0, pal[0]);
        rgb(c1, pal[1]);
        bool four = !dxt1 || c0 > c1;
        for (int k = 0; k < 3; k++) {
            pal[2][k] = four ? (2 * pal[0][k] + pal[1][k]) / 3 : (pal[0][k] + pal[1][k]) / 2;
            pal[3][k] = four ? (pal[0][k] + 2 * pal[1][k]) / 3 : 0.0f;
        }
        float alpha[8] = {1, 1, 1, 1, 1, 1, 1, 1};
        uint64_t alpha_bits = 0;
        if (dxt5) {
            int a0 = block[0], a1 = block[1];
            alpha[0] = float(a0) / 255.0f;
            alpha[1] = float(a1) / 255.0f;
            for (int k = 2; k < 8; k++) {
                if (a0 > a1) alpha[k] = float((8 - k) * a0 + (k - 1) * a1) / (7.0f * 255.0f);
                else alpha[k] = k < 6 ? float((6 - k) * a0 + (k - 1) * a1) / (5.0f * 255.0f) : (k == 6 ? 0.0f : 1.0f);
            }
            for (int k = 0; k < 6; k++) alpha_bits |= uint64_t(block[2 + k]) << (8 * k);
        } else if (dxt3) {
            std::memcpy(&alpha_bits, block, 8);
        }
        uint32_t bits = uint32_t(colour[4]) | uint32_t(colour[5]) << 8 | uint32_t(colour[6]) << 16 | uint32_t(colour[7]) << 24;
        for (int i = 0; i < 16; i++) {
            const float* p = pal[(bits >> (2 * i)) & 3];
            float a = dxt5 ? alpha[(alpha_bits >> (3 * i)) & 7] : dxt3 ? float((alpha_bits >> (4 * i)) & 15) / 15.0f : 1.0f;
            out.push_back({{p[0], p[1], p[2]}, a});
        }
    }
    return out;
}

uint32_t Bytes(uint32_t picture) {
    uint32_t w = R32(picture + 0x10), h = R32(picture + 0x14), format = (R32(picture + 0x84) >> 8) & 0xFF;
    if (!w || !h || w > 1024 || h > 1024) return 0;
    if (format == 0x06) return w * h * 4;
    if (format == 0x0C) return (w / 4) * (h / 4) * 8;
    if (format == 0x0E || format == 0x0F) return (w / 4) * (h / 4) * 16;
    return 0;
}

float Bright(const float* rgb) { return (rgb[0] + rgb[1] + rgb[2]) / 3; }

// What the renderer is told of the mission's sky, from the model: false when it is not one this knows its way round.
bool Read(uint32_t mesh, Known& out, std::vector<Marked>& marked) {
    out = {};
    out.mesh = mesh;
    if (!There(mesh, 0x10)) return false;
    uint32_t parts = R32(mesh + 8), table = R32(mesh + 0xC);
    if (!parts || parts > kMostParts || !There(table, parts * 8)) return false;
    d3d::Sky& sky = out.sky;
    bool dome = false, sun = false, moon = false;
    float dome_bright = 0.5f, dome_colour[3] = {0.5f, 0.5f, 0.5f}, sun_way[3] = {}, moon_way[3] = {};
    struct Sample {
        float bright, rgb[3], weight;
    };
    std::vector<Sample> cloud;
    double cover_sum = 0;
    int cover_n = 0;
    float slide[2] = {};
    for (uint32_t i = 0; i < parts; i++) {
        uint32_t part = R32(table + i * 8 + 4);
        if (!There(part, 0x60)) return false;
        uint32_t material = R32(part + 4), count = R32(part + 0x40), vertices = R32(part + 0x44);
        if (!There(material, 0x40) || !count || count > kMostVertices || !There(vertices, count * 24)) continue;
        uint32_t name_at = R32(material + 0x18), picture = R32(material + 0x1C);
        if (!There(name_at, 0x20) || !There(picture, 0x90)) continue;
        char text[29] = {};
        std::memcpy(text, &G<char>(name_at + 4), 28);
        std::string name(text);
        for (char& c : name) c = char(std::tolower(static_cast<unsigned char>(c)));
        Kind kind = KindOf(name, count);
        uint32_t bytes = Bytes(picture), data = R32(picture + 0x24);
        if (!bytes || !There(data, bytes)) continue;
        if (!out.texels) out.texels = data;
        uint8_t mark = kind == kDome ? gpu::texture_override::kSky
                       : (kind == kGlow || kind == kMoon || kind == kCloud || kind == kStrip) ? gpu::texture_override::kSkyLayer
                       : 0;
        if (mark) marked.push_back({bytes, gpu::Hash(&G<uint8_t>(data), bytes), mark});
        if (kind == kOther || kind == kStrip) continue;
        // the vertices' colour on the whole, and the most any of them shows of the picture
        float tint[3] = {}, most = 0;
        for (uint32_t v = 0; v < count; v++) {
            const uint8_t* c = &G<uint8_t>(vertices + v * 24 + 20);
            tint[0] += c[2] / 255.0f, tint[1] += c[1] / 255.0f, tint[2] += c[0] / 255.0f;
            most = std::max(most, c[3] / 255.0f);
        }
        for (float& t : tint) t /= float(count);
        std::vector<Texel> texels = Texels(picture);
        if (texels.empty()) continue;
        double sum[3] = {}, weight = 0, alpha = 0;
        for (const Texel& t : texels) {
            for (int k = 0; k < 3; k++) sum[k] += double(t.rgb[k]) * t.a;
            weight += t.a;
            alpha += t.a;
        }
        float mean[3] = {0.5f, 0.5f, 0.5f};
        if (weight > 1e-3)
            for (int k = 0; k < 3; k++) mean[k] = float(sum[k] / weight) * tint[k];
        float shows = float(alpha / double(texels.size()));
        const float* centre = &G<float>(part + 0x10);
        float away = std::sqrt(centre[0] * centre[0] + centre[1] * centre[1] + centre[2] * centre[2]);
        if (kind == kDome) {
            dome = true;
            dome_bright = Bright(mean);
            for (int k = 0; k < 3; k++) dome_colour[k] = mean[k];
        } else if (kind == kGlow || kind == kMoon) {
            if (!(away > 1)) continue;
            float* way = kind == kGlow ? sun_way : moon_way;
            for (int k = 0; k < 3; k++) way[k] = centre[k] / away;
            (kind == kGlow ? sun : moon) = true;
            if (kind == kGlow) {
                // the square's half width, from its corners
                float reach = 0;
                for (uint32_t v = 0; v < count; v++) {
                    const float* p = &G<float>(vertices + v * 24);
                    float dx = p[0] - centre[0], dy = p[1] - centre[1], dz = p[2] - centre[2];
                    reach = std::max(reach, std::sqrt(dx * dx + dy * dy + dz * dz));
                }
                sky.reach = std::clamp(reach * 0.7071f / away, 0.05f, 4.0f);
                for (int k = 0; k < 3; k++) sky.glow[k] = std::clamp(mean[k], 0.0f, 1.0f);
                // (a little under the picture's own: the sun's glare is drawn on top of it)
                sky.glow_most = std::clamp(0.76f * most, 0.0f, 1.0f);
            }
        } else if (kind == kCloud) {
            // (every fourth texel says as much)
            for (size_t t = 0; t < texels.size(); t += 4) {
                if (texels[t].a < 0.05f) continue;
                Sample s;
                for (int k = 0; k < 3; k++) s.rgb[k] = texels[t].rgb[k] * tint[k];
                s.bright = Bright(s.rgb);
                s.weight = texels[t].a;
                cloud.push_back(s);
            }
            cover_sum += double(shows) * most;
            cover_n++;
            float sx = G<float>(material + 0x24), sy = G<float>(material + 0x28);
            if (!slide[0] && !slide[1] && std::isfinite(sx) && std::isfinite(sy)) slide[0] = sx, slide[1] = sy;
        }
    }
    if (!dome) return false;
    sky.night = std::clamp((kNightBelow - dome_bright) / kNightOver, 0.0f, 1.0f);
    out.sun = sun && sky.night <= 0.5f;
    for (int k = 0; k < 3; k++) {
        out.tint[k] = std::clamp(std::pow(std::max(dome_colour[k], 0.004f) / std::max(dome_bright, 0.004f), 2.5f), 0.8f, 1.25f);
    }
    const float* way = sky.night > 0.5f ? (moon ? moon_way : nullptr) : (sun ? sun_way : nullptr);
    if (way) {
        for (int k = 0; k < 3; k++) sky.sun[k] = way[k];
    }
    if (!sun) {
        sky.reach = 0.5f;
        sky.glow_most = 0;
        sky.glow[0] = sky.glow[1] = sky.glow[2] = 1;
    }
    // the clouds' colours: the mean of the mission's cloud pictures, of their darkest quarter and of their lightest
    // eighth (by how much of each texel is cloud)
    float mid[3] = {0.6f, 0.6f, 0.6f}, dark[3] = {0.4f, 0.4f, 0.4f}, light[3] = {0.85f, 0.85f, 0.85f};
    if (cloud.size() >= 64) {
        std::sort(cloud.begin(), cloud.end(), [](const Sample& a, const Sample& b) { return a.bright < b.bright; });
        double all = 0;
        for (const Sample& s : cloud) all += s.weight;
        auto mean_of = [&](double from, double to, float* o) {
            double sum[3] = {}, weight = 0, at = 0;
            for (const Sample& s : cloud) {
                double next = at + s.weight;
                double part = std::max(0.0, std::min(next, to * all) - std::max(at, from * all));
                for (int k = 0; k < 3; k++) sum[k] += s.rgb[k] * part;
                weight += part;
                at = next;
            }
            if (weight > 1e-6)
                for (int k = 0; k < 3; k++) o[k] = float(sum[k] / weight);
        };
        mean_of(0, 1, mid);
        mean_of(0, 0.25, dark);
        mean_of(0.875, 1, light);
    }
    for (int k = 0; k < 3; k++) {
        // lit cloud takes some of the sun's glow; by night it is the moon's, colder
        float lit = sky.night > 0.5f ? light[k] : sun ? light[k] * 0.75f + sky.glow[k] * 0.25f : light[k];
        sky.dark[k] = std::clamp(dark[k], 0.0f, 1.0f);
        sky.mid[k] = std::clamp(mid[k], 0.0f, 1.0f);
        sky.light[k] = std::clamp(lit, 0.0f, 1.0f);
    }
    float much = cover_n ? float(cover_sum / cover_n) : 0.35f;
    sky.cover = std::clamp(0.52f - 0.2f * much, 0.40f, 0.52f);
    float fast = std::sqrt(slide[0] * slide[0] + slide[1] * slide[1]);
    if (fast > 1e-5f) {
        float drift = std::clamp(fast, 0.004f, 0.02f);
        sky.wind[0] = slide[0] / fast * drift;
        sky.wind[1] = slide[1] / fast * drift;
    } else {
        sky.wind[0] = 0.008f;
        sky.wind[1] = 0.006f;
    }
    out.ok = true;
    return true;
}

double Clock() {
    static const auto start = std::chrono::steady_clock::now();
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
}

}  // namespace

// render thread: what the renderer is to know of a texture's bytes, for the sky
uint8_t SkyMarks(const gpu::TextureDesc& d, const uint8_t* guest) {
    if (!Opt().sky || d.cube || d.depth > 1) return 0;  // Original: the game's sky is left as it is
    std::lock_guard lock(g_lock);
    if (g_marked.empty()) return 0;
    uint32_t size = uint32_t(gpu::LevelSize(d, 0));
    uint64_t hash = 0;
    bool hashed = false;
    for (const Marked& m : g_marked) {
        if (m.size != size) continue;
        if (!hashed) hash = gpu::Hash(guest, size), hashed = true;
        if (m.hash == hash) return m.mark;
    }
    return 0;
}

// The game's thread, as R_RenderView adds the sky's model to the sky's scene: the model is read when it is a new one.
void SkyClouds(uint32_t mesh) {
    uint32_t world = R32(kWorld);
    if (!mesh || !world || R32(world + kWorldSky) != mesh) return;
    X86HostFp host_fp;
    uint32_t first = 0;
    {
        // (the same model with other pictures is another mission's)
        uint32_t table = There(mesh, 0x10) ? R32(mesh + 0xC) : 0;
        uint32_t part = There(table, 8) ? R32(table + 4) : 0;
        uint32_t material = There(part, 0x60) ? R32(part + 4) : 0;
        uint32_t picture = There(material, 0x40) ? R32(material + 0x1C) : 0;
        first = There(picture, 0x90) ? R32(picture + 0x24) : 0;
    }
    if (g_known.mesh != mesh || g_known.texels != first) {
        std::vector<Marked> marked;
        Known known;
        bool ok = Read(mesh, known, marked);
        known.mesh = mesh;
        known.texels = first;
        g_known = known;
        {
            std::lock_guard lock(g_lock);
            g_marked = std::move(marked);
        }
        gpu::texture_override::Changed();  // every texture is asked again: these may have been asked before
        const d3d::Sky& s = known.sky;
        if (ok) {
            LOGR("sky: a mission's sky read for its clouds: %s, the %s at %.2f %.2f %.2f, cloud %.2f, colours %.2f %.2f %.2f / "
                 "%.2f %.2f %.2f / %.2f %.2f %.2f",
                 s.night > 0.5f ? "night" : "day", s.night > 0.5f ? "moon" : "sun", s.sun[0], s.sun[1], s.sun[2], s.cover,
                 s.dark[0], s.dark[1], s.dark[2], s.mid[0], s.mid[1], s.mid[2], s.light[0], s.light[1], s.light[2]);
        } else {
            LOGR("sky: this mission's sky is not one the clouds can be drawn for: it is the game's own");
        }
    }
    // its scene is this one: what the camera shows of it is known once the scene is drawn (SkyScene)
    // (the log says each time the setting turns it on or off in a mission)
    static int said = -1;
    // the sky's pictures are drawn smooth with New alone (sky.cpp): every texture is asked again when it changes
    static uint32_t smooth = UINT32_MAX;
    if (Opt().sky != smooth) {
        if (smooth != UINT32_MAX) gpu::texture_override::Changed();
        smooth = Opt().sky;
    }
    int on = g_known.ok && Opt().sky ? 1 : 0;
    if (on != said) said = on, LOGR(on ? "sky: the new sky is drawn" : "sky: the game's own sky is drawn");
    g_scene = g_known.ok && Opt().sky ? R32(kScene) : 0;
}

// The game's thread, a scene about to be drawn (nglRenderSceneTree, src/game/reflections.cpp's hook): the sky's scene
// has its projection by now, and the renderer is told of the sky before the dome's draw.
void SkyScene() {
    uint32_t scene = R32(kScene);
    if (!g_scene || scene != g_scene) return;
    g_scene = 0;
    if (!g_known.ok || R32(scene + 0x300) != 1) return;
    X86HostFp host_fp;
    d3d::Sky sky = g_known.sky;
    sky.seconds = float(std::fmod(Clock(), 16384.0));
    d3d::Clouds(&G<float>(scene + 0x10), &G<float>(scene + 0x150), sky);
    g_sent = true;
    for (int k = 0; k < 2; k++) g_drift[k] = sky.wind[k] * sky.seconds * kShadowDrift;
}

// The game's thread, a scene's solid things just drawn (src/game/ambient_occlusion.cpp's hook): the clouds' shadows
// and the sky's colour in the shade. fog: as the ambient occlusion takes it; occluded: it was laid just before; gun:
// the scene is the gun's, after the world's.
void SkyShade(uint32_t scene, const float fog[3], bool occluded, bool gun) {
    static bool world = false;  // this frame's world got it: its gun does too
    static float view[16];      // the world's view: where the eye stands (the gun's scene has a view of its own)
    if (!gun) {
        world = g_sent;
        g_sent = false;
        if (scene) std::memcpy(view, &G<float>(scene + 0x150), sizeof(view));
    }
    bool go = world;
    if (gun) world = false;
    if (!go || !g_known.ok || !Opt().sky || !scene) return;
    const d3d::Sky& sky = g_known.sky;
    d3d::Shade shade{};
    // by night there are none; a sky with no sun shades less, and so does one the player is out of (indoors the light
    // comes in from outside)
    if (Opt().cloud_shadows) {
        shade.clouds = kCloudsMost * (1 - sky.night) * (g_known.sun ? 1.0f : 0.5f) * (0.3f + 0.7f * SunOnPlayer());
    }
    shade.size = kShadowSize;
    shade.cover = sky.cover;
    shade.soft = kShadowSoft;
    for (int k = 0; k < 2; k++) shade.drift[k] = g_drift[k];
    for (int k = 0; k < 3; k++) {
        shade.sun[k] = g_known.sun ? sky.sun[k] : 0;
        shade.tint[k] = g_known.tint[k];
        shade.fog[k] = fog[k];
    }
    shade.tint_most = kTintMost;
    shade.occlusion = occluded;
    shade.at_eye = gun;
    d3d::CloudShade(&G<float>(scene + 0x10), view, shade);
}

}  // namespace game
