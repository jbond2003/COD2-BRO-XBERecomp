// The NGL renderer's small helpers: a quad's fields, the current scene's settings, textures and fonts found and
// released, the managers, index buffers, palettes and shader programs, the lights and light sets, scenes pushed,
// text measured, and the state cache's render states and shaders, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A quad (nglQuad): four vertices of 0x14 bytes (x, y at +0 and +4, u, v at +8 and +0xc, a color at +0x10), its depth
// at +0x50, its flags at +0x54, +0x58 a mode, its texture at +0x60. The current scene is at 0x0090259c: +0x2d0 the
// scene it was pushed over, +0x360 its clear flags, +0x370 its clear color, +0x384 depth enable, +0x385 depth test.
// The texture and font managers (0x009025f0, 0x009028d0) are objects whose methods take their arguments on the stack
// (thiscall).
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {
namespace {

constexpr uint32_t kScene = 0x0090259C;          // the current scene
constexpr uint32_t kTextureManager = 0x009025F0;  // the texture manager (vtable +8 find, +0x20 release)
constexpr uint32_t kFontManager = 0x009028D0;     // the font manager (vtable +8 find, +0x1c load)
constexpr uint32_t kProjectPoint = 0x00062310;    // nglProjectPoint (out, point; cdecl; eax the result)

// a quad's vertex (0x14 bytes each)
uint32_t Vertex(uint32_t quad, uint32_t index) { return quad + index * 0x14; }

// a manager's deleting destructor (the NGL and animation managers: thiscall, the flags on the stack): its tree at +4
// destroyed (`tree_dtor`, ecx the tree), its vtable set back to its base class's, and the manager itself freed
// (Mem_AlignedFree 0x939b0, cdecl) when bit 0 of the flags is set. Returns the manager
uint32_t Manager_DeletingDtor(uint32_t self, uint32_t flags, uint32_t tree_dtor, uint32_t base_vtable) {
    CallRegs(tree_dtor, {{&X86Context::ecx, self + 4}, {&X86Context::esi, self}}, {});
    at<uint32_t>(self, 0) = base_vtable;
    if (flags & 1) CallReg(&X86Context::esi, self, 0x000939B0, {self});
    return self;
}

}  // namespace

// a reference count raised (the count at the pointer)
void nglAddRef(uint32_t count) { at<uint32_t>(count, 0) += 1; }

// a quad's texture
void nglSetQuadTexture(uint32_t quad, uint32_t texture) { at<uint32_t>(quad, 0x60) = texture; }

// a quad's flags
void nglSetQuadFlags(uint32_t quad, uint32_t flags) { at<uint32_t>(quad, 0x54) = flags; }

// a quad's depth
void nglSetQuadZ(uint32_t quad, uint32_t z) { at<uint32_t>(quad, 0x50) = z; }

// the current scene's clear flags, depth enable and depth test
void nglSetClearFlags(uint32_t flags) { at<uint32_t>(title_global<uint32_t>(kScene), 0x360) = flags; }
void nglSetSceneDepthEnable(uint8_t on) { at<uint8_t>(title_global<uint32_t>(kScene), 0x384) = on; }
void nglSetSceneDepthTest(uint8_t on) { at<uint8_t>(title_global<uint32_t>(kScene), 0x385) = on; }

// the current scene popped: the one it was pushed over becomes current. Returns the popped scene
uint32_t nglPopScene() {
    const uint32_t scene = title_global<uint32_t>(kScene);
    title_global<uint32_t>(kScene) = at<uint32_t>(scene, 0x2D0);
    return scene;
}

// the callback run at the end of a frame and its argument
void nglSetEndFrameCallback(uint32_t callback, uint32_t data) {
    title_global<uint32_t>(0x009025C8) = callback;
    title_global<uint32_t>(0x009025CC) = data;
}

// one vertex's color, and every vertex's
void nglSetQuadVertexColor(uint32_t quad, uint32_t index, uint32_t color) { at<uint32_t>(Vertex(quad, index), 0x10) = color; }
void nglSetQuadColor(uint32_t quad, uint32_t color) {
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(Vertex(quad, i), 0x10) = color;
}

// one vertex's position, and its texture coordinates
void nglSetQuadVertexPos(uint32_t quad, uint32_t index, uint32_t x, uint32_t y) {
    at<uint32_t>(Vertex(quad, index), 0) = x;
    at<uint32_t>(Vertex(quad, index), 4) = y;
}
void nglSetQuadVertexUV(uint32_t quad, uint32_t index, uint32_t u, uint32_t v) {
    at<uint32_t>(Vertex(quad, index), 8) = u;
    at<uint32_t>(Vertex(quad, index), 0xC) = v;
}

// a quad's corners from a rectangle: vertex 0 top left, 1 top right, 2 bottom left, 3 bottom right
void nglSetQuadRect(uint32_t quad, uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1) {
    at<uint32_t>(quad, 0x00) = x0;
    at<uint32_t>(quad, 0x28) = x0;
    at<uint32_t>(quad, 0x04) = y0;
    at<uint32_t>(quad, 0x14) = x1;
    at<uint32_t>(quad, 0x18) = y0;
    at<uint32_t>(quad, 0x2C) = y1;
    at<uint32_t>(quad, 0x3C) = x1;
    at<uint32_t>(quad, 0x40) = y1;
}

// a quad cleared: its first 0x64 bytes zero, every vertex white, texture coordinates (0,0) (1,0) (0,1) (1,1), flags
// 0xc2 and mode 2
void nglInitQuad(uint32_t quad) {
    std::memset(kernel::HostPtr(quad), 0, 0x19 * 4);
    nglSetQuadColor(quad, 0xFFFFFFFF);
    const float one = g(0x0083EB20);
    for (uint32_t i = 0; i < 4; i++) {
        at<float>(Vertex(quad, i), 8) = (i & 1) ? one : 0.0f;
        at<float>(Vertex(quad, i), 0xC) = (i & 2) ? one : 0.0f;
    }
    at<uint32_t>(quad, 0x54) = 0xC2;
    at<uint32_t>(quad, 0x58) = 2;
}

// the current scene's clear color (r, g, b, a)
void nglSetClearColor(uint32_t r, uint32_t gr, uint32_t b, uint32_t a) {
    const uint32_t color = title_global<uint32_t>(kScene) + 0x370;
    at<uint32_t>(color, 0) = r;
    at<uint32_t>(color, 4) = gr;
    at<uint32_t>(color, 8) = b;
    at<uint32_t>(color, 0xC) = a;
}

// a texture by name, from the texture manager (vtable +8)
uint32_t nglFindTexture(uint32_t name) {
    const uint32_t manager = title_global<uint32_t>(kTextureManager);
    const uint32_t vtable = at<uint32_t>(manager, 0);
    return CallRegs(at<uint32_t>(vtable, 8), {{&X86Context::ecx, manager}, {&X86Context::eax, vtable}, {&X86Context::edx, name}}, {name});
}

// a texture released by the texture manager (vtable +0x20, (texture, 0, 0))
uint32_t nglReleaseTexture(uint32_t texture) {
    const uint32_t manager = title_global<uint32_t>(kTextureManager);
    const uint32_t vtable = at<uint32_t>(manager, 0);
    return CallRegs(at<uint32_t>(vtable, 0x20), {{&X86Context::ecx, manager}, {&X86Context::eax, vtable}, {&X86Context::edx, texture}},
                    {texture, 0, 0});
}

// a font by name with its reference count (+0x20) raised; a font not loaded yet is loaded (vtable +0x1c)
uint32_t nglFindFontAddRef(uint32_t name) {
    uint32_t manager = title_global<uint32_t>(kFontManager);
    uint32_t vtable = at<uint32_t>(manager, 0);
    const uint32_t font = CallRegs(at<uint32_t>(vtable, 8), {{&X86Context::ecx, manager}, {&X86Context::eax, vtable}}, {name});
    if (font) {
        at<uint32_t>(font, 0x20) += 1;
        return font;
    }
    manager = title_global<uint32_t>(kFontManager);
    vtable = at<uint32_t>(manager, 0);
    return CallRegs(at<uint32_t>(vtable, 0x1C), {{&X86Context::ecx, manager}, {&X86Context::eax, font}, {&X86Context::edx, vtable}}, {name});
}

// the device's bindings reset: the three bound values cleared, then the device's stream (0x3e75e0, (0, 0, 0)), the
// renderer's state (0x6a6c0) and the device's pixel shader (0x3e6200) reset; the state counter +2. eax the last
// call's
uint32_t nglResetDeviceBindings() {
    title_global<uint32_t>(0x00903C88) = 0;
    title_global<uint32_t>(0x00903C8C) = 0;
    title_global<uint32_t>(0x00903C90) = 0;
    uint32_t eax = CallEax(0x003E75E0, 0, {0, 0, 0});
    eax = CallEax(0x0006A6C0, eax, {});
    eax = CallEax(0x003E6200, eax, {});
    title_global<uint32_t>(0x009028E0) += 2;
    return eax;
}

// a texture locked (the D3D surface +0x30 locked into +0x1c with the given flags); a swizzled texture (+4 bit 8)
// also has its size (+0x10, +0x14) handed to the swizzler at 0x902b38. al 1; eax's upper bytes as the game's code
// leaves them
uint32_t nglTexture_Lock(uint32_t texture, uint32_t flags) {
    CallRegs(0x003EBD40, {{&X86Context::eax, flags}, {&X86Context::ecx, texture + 0x1C}, {&X86Context::edx, at<uint32_t>(texture, 0x30)}},
                            {at<uint32_t>(texture, 0x30), 0, texture + 0x1C, 0, flags});
    uint32_t eax = at<uint32_t>(texture, 4);
    if (eax & 0x100) {
        eax = CallRegs(0x003F9A3E, {{&X86Context::ecx, 0x00902B38}, {&X86Context::eax, at<uint32_t>(texture, 0x14)}},
                       {at<uint32_t>(texture, 0x10), at<uint32_t>(texture, 0x14), 0});
    }
    return (eax & ~0xFFu) | 1;
}

// the renderer's managers (texture 0x009025f0, mesh file 0x00902a84, mesh 0x00902a80), kept and handed out
uint32_t& nglTextureManagerPtr() { return title_global<uint32_t>(kTextureManager); }
uint32_t& nglMeshFileManagerPtr() { return title_global<uint32_t>(0x00902A84); }
uint32_t& nglMeshManagerPtr() { return title_global<uint32_t>(0x00902A80); }

// the current scene's clear depth (+0x364), time (+0x3cc), color write mask (+0x380), light set (+0x314) and flags
// (+4)
void nglSetClearDepth(uint32_t depth) { at<uint32_t>(title_global<uint32_t>(kScene), 0x364) = depth; }
void nglSetSceneTime(uint32_t time) { at<uint32_t>(title_global<uint32_t>(kScene), 0x3CC) = time; }
void nglSetColorWriteMask(uint32_t mask) { at<uint32_t>(title_global<uint32_t>(kScene), 0x380) = mask; }
void nglSetSceneLightSet(uint32_t set) { at<uint32_t>(title_global<uint32_t>(kScene), 0x314) = set; }
void nglSetSceneFlags(uint32_t flags) { at<uint32_t>(title_global<uint32_t>(kScene), 4) = flags; }

// the current scene's render target (+0x2f8); the scene's kind (+8) becomes 6, a scene drawn into a target
void nglSetRenderTarget(uint32_t target) {
    at<uint32_t>(title_global<uint32_t>(kScene), 0x2F8) = target;
    at<uint32_t>(title_global<uint32_t>(kScene), 8) = 6;
}

// a scene made current. Returns the one it replaces
uint32_t nglSetCurrentScene(uint32_t scene) {
    const uint32_t old = title_global<uint32_t>(kScene);
    title_global<uint32_t>(kScene) = scene;
    return old;
}

// the callback run before the buffers are swapped and its argument
void nglSetPreSwapCallback(uint32_t callback, uint32_t data) {
    title_global<uint32_t>(0x009025C0) = callback;
    title_global<uint32_t>(0x009025C4) = data;
}

// a quad's blend mode (+0x58) and its parameter (+0x5c)
void nglSetQuadBlend(uint32_t quad, uint32_t mode, uint32_t param) {
    at<uint32_t>(quad, 0x58) = mode;
    at<uint32_t>(quad, 0x5C) = param;
}

// whether the video mode (0x009028bc) is PAL 50 Hz (1)
uint32_t nglIsPAL50() { return title_global<uint8_t>(0x009028BC) == 1 ? 1 : 0; }

// the next mesh of a mesh file's list (+0x38), and a mesh file's first (+0x138); none for none
uint32_t nglMeshNext(uint32_t mesh) { return mesh ? at<uint32_t>(mesh, 0x38) : 0; }
uint32_t nglMeshFileFirstMesh(uint32_t file) { return file ? at<uint32_t>(file, 0x138) : 0; }

// a node put at the head of the current scene's translucent list (+0x308, its link +4); the count (+0x310) raised
void nglListAddTranslucent(uint32_t node) {
    at<uint32_t>(node, 4) = at<uint32_t>(title_global<uint32_t>(kScene), 0x308);
    at<uint32_t>(title_global<uint32_t>(kScene), 0x308) = node;
    at<uint32_t>(title_global<uint32_t>(kScene), 0x310) += 1;
}

// a shader's program: a pixel shader is its program; a vertex shader its program and its declaration
void nglPixelShader_Init(uint32_t shader, uint32_t program) { at<uint32_t>(shader, 0) = program; }
void nglVertexShader_Init(uint32_t shader, uint32_t declaration, uint32_t program) {
    at<uint32_t>(shader, 0) = program;
    at<uint32_t>(shader, 4) = declaration;
}

// an index buffer (its memory at +0): set, cleared, and locked at a byte offset (the address of that index)
void nglIndexBuffer_Init(uint32_t buffer, uint32_t memory) { at<uint32_t>(buffer, 0) = memory; }
void nglIndexBuffer_Clear(uint32_t buffer) { at<uint32_t>(buffer, 0) = 0; }
uint32_t nglIndexBuffer_Lock(uint32_t buffer, uint32_t offset) { return (offset >> 1) + at<uint32_t>(buffer, 0); }

// a palette's (its entries at +0) entry set
void nglPaletteSetEntry(uint32_t palette, uint32_t index, uint32_t color) { at<uint32_t>(at<uint32_t>(palette, 0), index * 4) = color; }

// the state cache's (ecx) fog enable (+0x8b): when it changes, D3D's fog render state (0x003f8498) is set and its
// dirty bit (0x2000 of 0x003f8320) raised. Returns whether it changed
bool nglStateCache_SetFogEnable(uint32_t cache, uint8_t enable) {
    if (at<uint8_t>(cache, 0x8B) == enable) return false;
    title_global<uint32_t>(0x003F8320) |= 0x2000;
    title_global<uint32_t>(0x003F8498) = enable;
    at<uint8_t>(cache, 0x8B) = enable;
    return true;
}

// a material's texture pointer (+0x18) moved by delta when it is set (a loaded material relocated). Returns it
uint32_t nglMaterial_Relocate(uint32_t material, uint32_t delta) {
    uint32_t texture = at<uint32_t>(material, 0x18);
    if (texture) {
        texture += delta;
        at<uint32_t>(material, 0x18) = texture;
    }
    return texture;
}

// a sphere (its center, three floats, and radius) against the current scene's six frustum planes (+0x270, 16 bytes
// each: the normal and its distance at +0xc): out as soon as it lies wholly behind one. Returns the planes it passed
// (6: in view), and in `last` the last plane's signed distance plus the radius
uint32_t nglSphereInFrustum(const float center[3], float radius, float& last) {
    const uint32_t planes = title_global<uint32_t>(kScene) + 0x270;
    uint32_t i = 0;
    for (; i < 6; i++) {
        const uint32_t plane = planes + i * 0x10;
        const float x = center[0] * at<float>(plane, 0);
        const float y = center[1] * at<float>(plane, 4);
        const float z = center[2] * at<float>(plane, 8);
        float d = x + y;
        d = d + z;
        d = d - at<float>(plane, 0xC);
        d = d + radius;
        last = d;
        if (0.0f > d) break;
    }
    return i;
}

// the scene's matrices marked for working out again (nglUpdateMatrices 0x5fc90 with 1 only sets the scene's +0x3b8),
// or worked out now when marked (with 0)
constexpr uint32_t kUpdateMatrices = 0x0005FC90;

// the current scene's aspect ratio (+0x3bc)
void nglSetAspect(uint32_t aspect) {
    at<uint32_t>(title_global<uint32_t>(kScene), 0x3BC) = aspect;
    Call(kUpdateMatrices, {1});
}

// the current scene's view matrix (+0xd0), worked out first when marked
uint32_t nglGetViewMatrix() {
    if (at<uint8_t>(title_global<uint32_t>(kScene), 0x3B8)) Call(kUpdateMatrices, {0});
    return title_global<uint32_t>(kScene) + 0xD0;
}

// the current scene's camera matrix (+0x150, 16 floats) set
void nglSetViewMatrix(uint32_t matrix) {
    const uint32_t scene = title_global<uint32_t>(kScene);
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(scene, 0x150 + i) = at<uint32_t>(matrix, i);
    Call(kUpdateMatrices, {1});
}

// a quad's texture coordinates: u0, v0 (top left), u1, v1 (bottom right) on its four vertices
void nglSetQuadUV(uint32_t quad, uint32_t u0, uint32_t v0, uint32_t u1, uint32_t v1) {
    at<uint32_t>(quad, 0x08) = u0;
    at<uint32_t>(quad, 0x30) = u0;
    at<uint32_t>(quad, 0x0C) = v0;
    at<uint32_t>(quad, 0x1C) = u1;
    at<uint32_t>(quad, 0x20) = v0;
    at<uint32_t>(quad, 0x34) = v1;
    at<uint32_t>(quad, 0x44) = u1;
    at<uint32_t>(quad, 0x48) = v1;
}

// the current scene's projection made orthographic (+0x300 0, +0x3c0 0) with its near and far planes
void nglSetOrthographic(uint32_t near_plane, uint32_t far_plane) {
    at<uint32_t>(title_global<uint32_t>(kScene), 0x300) = 0;
    at<float>(title_global<uint32_t>(kScene), 0x3C0) = 0.0f;
    at<uint32_t>(title_global<uint32_t>(kScene), 0x3C4) = near_plane;
    at<uint32_t>(title_global<uint32_t>(kScene), 0x3C8) = far_plane;
    Call(kUpdateMatrices, {1});
}

// the current scene's fog: its start (+0x388, at least the near plane +0x3c4), end and two more values
void nglSetFog(float start, uint32_t end, uint32_t b, uint32_t c) {
    const uint32_t scene = title_global<uint32_t>(kScene);
    const float near_plane = at<float>(scene, 0x3C4);
    at<float>(scene, 0x388) = start > near_plane ? start : near_plane;
    at<uint32_t>(title_global<uint32_t>(kScene), 0x38C) = end;
    at<uint32_t>(title_global<uint32_t>(kScene), 0x390) = b;
    at<uint32_t>(title_global<uint32_t>(kScene), 0x394) = c;
}

// the current scene's viewport rectangle (+0x328, four floats)
void nglSetSceneViewportRect(uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1) {
    at<uint32_t>(title_global<uint32_t>(kScene), 0x328) = x0;
    at<uint32_t>(title_global<uint32_t>(kScene), 0x32C) = y0;
    at<uint32_t>(title_global<uint32_t>(kScene), 0x330) = x1;
    at<uint32_t>(title_global<uint32_t>(kScene), 0x334) = y1;
    Call(kUpdateMatrices, {1});
}

// the shaders' clock (0x00901e90) moved on by `dt` (x87), the frame's four shader constants (0x00901ea0) set, and the
// clock made the scene's time. Returns the clock's bits
uint32_t nglAdvanceShaderTime(uint32_t constants, float dt) {
    const float time = float(X87(double(title_global<float>(0x00901E90)) + double(dt)));
    title_global<float>(0x00901E90) = time;
    for (uint32_t i = 0; i < 0x10; i += 4) title_global<uint32_t>(0x00901EA0 + i) = at<uint32_t>(constants, i);
    const uint32_t bits = title_global<uint32_t>(0x00901E90);
    nglSetSceneTime(bits);
    return bits;
}

// a palette's red and blue swapped in each of its `count` 4-byte entries
void nglSwapRedBlue(uint32_t entries, uint32_t count) {
    for (uint32_t i = 0; i < count; i++) {
        const uint8_t r = at<uint8_t>(entries, i * 4);
        at<uint8_t>(entries, i * 4) = at<uint8_t>(entries, i * 4 + 2);
        at<uint8_t>(entries, i * 4 + 2) = r;
    }
}

// the current scene's fog color (+0x3a0, four floats), kept at 0x00901eb0 and copied to `out`. Returns `out`
uint32_t nglGetSceneFogColor(uint32_t out) {
    const uint32_t color = title_global<uint32_t>(kScene) + 0x3A0;
    for (uint32_t i = 0; i < 0x10; i += 4) title_global<uint32_t>(0x00901EB0 + i) = at<uint32_t>(color, i);
    for (uint32_t i = 0; i < 0x10; i += 4) at<uint32_t>(out, i) = title_global<uint32_t>(0x00901EB0 + i);
    return out;
}

// one of the current scene's matrices (nglGetMatrix 0x61f30: a 16-aligned scratch matrix in the game's frame, the
// matrix's number) copied to `out`. Returns the matrix nglGetMatrix gave
uint32_t nglGetMatrixCopy(uint32_t out, uint32_t which) {
    GuestArray<uint32_t, 16> scratch({});
    const uint32_t matrix = Call(0x00061F30, {scratch.addr(), which});
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(out, i) = at<uint32_t>(matrix, i);
    return matrix;
}

// whether a texture is out of date: its frame stamp (+0x2c; for a type 0x10 texture its base's, +0x4c) plus one is
// below the texture manager's frame (0x009028e0, signed). Returns the stamp plus one in `stamp`
bool nglTextureIsStale(uint32_t texture, uint32_t& stamp) {
    if (at<uint8_t>(texture, 4) == 0x10) texture = at<uint32_t>(texture, 0x4C);
    stamp = at<uint32_t>(texture, 0x2C) + 1;
    return int32_t(stamp) < title_global<int32_t>(0x009028E0);
}

// a quad's four vertices turned by `angle` (radians) about (cx, cy): its positions (`field` 0) or texture coordinates
// (8). The sine and cosine are the x87's, stored as floats. Returns the last vertex's c * dy (the game's xmm0)
float nglRotateQuadField(uint32_t quad, uint32_t field, float cx, float cy, float angle) {
    const float s = float(std::sin(double(angle)));
    const float c = float(std::cos(double(angle)));
    float last = 0;
    for (uint32_t i = 0; i < 4; i++) {
        const uint32_t v = quad + i * 0x14 + field;
        const float dx = at<float>(v, 0) - cx;
        const float dy = at<float>(v, 4) - cy;
        float a = c * dx;
        float b = s * dy;
        a = a - b;
        at<float>(v, 0) = a + cx;
        a = s * dx;
        last = c * dy;
        a = a + last;
        at<float>(v, 4) = a + cy;
    }
    return last;
}

// the current scene's fog color (+0x3a0): r, g, b and alpha 1 (the constant at 0x0083eb20)
void nglSetFogColor(uint32_t r, uint32_t g, uint32_t b) {
    const uint32_t color = title_global<uint32_t>(kScene) + 0x3A0;
    at<uint32_t>(color, 0) = r;
    at<uint32_t>(color, 4) = g;
    at<uint32_t>(color, 8) = b;
    at<uint32_t>(color, 0xC) = title_global<uint32_t>(0x0083EB20);
}

// one of the current scene's three callbacks (0 at +0x2e0, 1 at +0x2e8, 2 at +0x2f0) and its argument; any other
// number is ignored
void nglSetSceneCallback(uint32_t which, uint32_t callback, uint32_t data) {
    if (which > 2) return;
    at<uint32_t>(title_global<uint32_t>(kScene), 0x2E0 + which * 8) = callback;
    at<uint32_t>(title_global<uint32_t>(kScene), 0x2E4 + which * 8) = data;
}

// a material's four texture pointers (+0x1c, +0x24, +0x2c, +0x34) moved by delta where set (a loaded material
// relocated). Returns the last
uint32_t nglMaterial_Relocate4(uint32_t material, uint32_t delta) {
    uint32_t p = 0;
    for (uint32_t off = 0x1C; off <= 0x34; off += 8) {
        p = at<uint32_t>(material, off);
        if (p) {
            p += delta;
            at<uint32_t>(material, off) = p;
        }
    }
    return p;
}

// the scene's ambient color (the light state at 0x00902e44, +0x60): r, g, b and alpha the constant at 0x007beb50,
// each clamped between the vectors at 0x007beb20 and 0x007beae0 (maxps, minps). Returns the stored vector
X86Xmm nglSetAmbientColor(uint32_t r, uint32_t gr, uint32_t b) {
    const uint32_t lo = 0x007BEB20, hi = 0x007BEAE0;
    const uint32_t in[4] = {r, gr, b, title_global<uint32_t>(0x007BEB50)};
    X86Xmm v;
    for (uint32_t i = 0; i < 4; i++) {
        const float f = std::bit_cast<float>(in[i]);
        v.f[i] = sse_min(sse_max(f, at<float>(lo, i * 4)), at<float>(hi, i * 4));
    }
    const uint32_t out = title_global<uint32_t>(0x00902E44) + 0x60;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, i * 4) = v.u[i];
    return v;
}

// a directional light added to a light set: 0x20 bytes of the frame's scratch memory (0x009025a8, 16-aligned): its
// direction (16 bytes copied) and its color with the alpha the constant at 0x007beb50, handed to
// nglLightSetAddLight (0x6f580, type 1). Returns the light (0 when the scratch pointer was 0: nothing added) and the
// eax the game's code leaves in `eax`
uint32_t nglAddDirectionalLight(uint32_t set, uint32_t dir, uint32_t color, uint32_t& eax) {
    X86Context& ctx = *t_ctx;
    const uint32_t light = (title_global<uint32_t>(0x009025A8) + 0xF) & ~0xFu;
    title_global<uint32_t>(0x009025A8) = light + 0x20;
    eax = light;
    if (!light) return 0;
    for (uint32_t i = 0; i < 0x10; i += 4) at<uint32_t>(light, i) = at<uint32_t>(dir, i);
    X86Xmm c;
    for (uint32_t i = 0; i < 4; i++) c.u[i] = at<uint32_t>(color, i * 4);
    const uint32_t alpha = title_global<uint32_t>(0x007BEB50);
    // xmm2: (b, b, alpha, alpha); xmm0: (r, g, b, alpha)
    ctx.xmm[2].u[0] = c.u[2], ctx.xmm[2].u[1] = c.u[2], ctx.xmm[2].u[2] = alpha, ctx.xmm[2].u[3] = alpha;
    c.u[3] = alpha;
    ctx.xmm[0] = c;
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[1].u[i] = title_global<uint32_t>(0x007BEB50 + i * 4);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(light, 0x10 + i * 4) = c.u[i];
    const uint32_t frame = (ctx.esp - 4) & ~15u;
    const uint32_t saved = ctx.esp;
    ctx.esp = frame - 0x20;
    ctx.ecx = at<uint32_t>(color, 0xC), ctx.edx = set;
    eax = Call(0x0006F580, {1, light, set});
    ctx.esp = saved;
    return light;
}

// a packed color (a8r8g8b8) as four floats r, g, b, a, each byte through the x87 times the constant at 0x0083eb30
// (1/255). `out` the four floats (unaligned). Returns the vector (the game's xmm1)
X86Xmm nglColorToVec4(uint32_t out, uint32_t argb) {
    const float scale = g(0x0083EB30);
    const uint32_t bytes[4] = {(argb >> 16) & 0xFF, (argb >> 8) & 0xFF, argb & 0xFF, argb >> 24};
    X86Xmm v;
    for (uint32_t i = 0; i < 4; i++) {
        const float f = float(X87(double(int32_t(bytes[i]))));
        v.f[i] = f * scale;
    }
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, i * 4) = v.u[i];
    return v;
}

// a view depth as the depth buffer's value: clamped to the current scene's near and far planes (+0x3c4, +0x3c8),
// projected by its projection matrix's third and fourth columns (+0x130 the depth's factors, +0x140 the constants),
// z over w, then held between 0 (the constant at 0x0083eafc) and the one at 0x0083eee8. The result is the x87's
float nglDepthToZValue(float depth) {
    const uint32_t scene = title_global<uint32_t>(kScene);
    float d = depth;
    if (at<float>(scene, 0x3C4) > d) d = at<float>(scene, 0x3C4);
    if (d > at<float>(scene, 0x3C8)) d = at<float>(scene, 0x3C8);
    float z = at<float>(scene, 0x138) * d;
    float w = at<float>(scene, 0x13C) * d;
    z = z + at<float>(scene, 0x148);
    w = w + at<float>(scene, 0x14C);
    z = z / w;
    if (0.0f > z) return g(0x0083EAFC);
    if (z > g(0x0083EEE8)) return g(0x0083EEE8);
    return z;
}

// text measured at a size: formatted into 0x400 bytes of the game's frame (vsprintf 0x1eea95, the arguments after
// `fmt` at `va`), then by nglGetTextExtent (0x65f00: font, text, width out, height out, x and y scale). Returns its eax
uint32_t nglMeasureText(uint32_t font, uint32_t w, uint32_t h, uint32_t sx, uint32_t sy, uint32_t fmt, uint32_t va,
                        bool size_order) {
    X86Context& ctx = *t_ctx;
    const uint32_t buf = ctx.esp - 0x400;
    const uint32_t saved = ctx.esp;
    ctx.esp = buf;
    ctx.eax = va, ctx.ecx = fmt, ctx.edx = buf;
    Call(0x001EEA95, {buf, fmt, va});
    ctx.esp = buf - 0xC;
    if (size_order) ctx.eax = w, ctx.ecx = buf, ctx.edx = font;
    else ctx.eax = font, ctx.ecx = w, ctx.edx = buf;
    const uint32_t r = Call(0x00065F00, {font, buf, w, h, sx, sy});
    ctx.esp = saved;
    return r;
}

// a light put on the current light set's lists (0x00902e44: eight list heads): a 0x30-byte node from the frame's
// scratch memory (0x009025a8, 16-aligned; nothing added when the pointer was 0) with the light's type (+0x28), the
// light (+0x2c) and its mask (+0x24); for each of the mask's bits 24 to 31 it goes first on that list (its link at
// +4*i). Returns the node; `edx` the edx the game's code leaves
uint32_t nglLightSetAddLight(uint32_t type, uint32_t light, uint32_t mask, uint32_t& edx) {
    const uint32_t node = (title_global<uint32_t>(0x009025A8) + 0xF) & ~0xFu;
    title_global<uint32_t>(0x009025A8) = node + 0x30;
    if (!node) return 0;
    at<uint32_t>(node, 0x2C) = light;
    at<uint32_t>(node, 0x28) = type;
    at<uint32_t>(node, 0x24) = mask;
    for (uint32_t i = 0; i < 8; i++) {
        if (!(mask & (0x01000000u << i))) continue;
        const uint32_t head = at<uint32_t>(title_global<uint32_t>(0x00902E44), i * 4);
        at<uint32_t>(node, i * 4) = head;
        // edx the set, but the old head for the last list (the game's code loads it in edx there)
        edx = i == 7 ? head : title_global<uint32_t>(0x00902E44);
        at<uint32_t>(title_global<uint32_t>(0x00902E44), i * 4) = node;
    }
    return node;
}

// a new light set made current (0x00902e44): 0x70 bytes of the frame's scratch memory (16-aligned; none when the
// pointer was 0) cleared, its eight list heads (+0) pointing at itself, +0x30..+0x4c all pointing at +0x30, its
// ambient color (+0x60) the vector at 0x007beae0. Returns the set
uint32_t nglCreateLightSet() {
    const uint32_t set = (title_global<uint32_t>(0x009025A8) + 0xF) & ~0xFu;
    title_global<uint32_t>(0x009025A8) = set + 0x70;
    if (!set) return 0;
    std::memset(kernel::HostPtr(set), 0, 0x70);
    for (uint32_t i = 0; i < 8; i++) at<uint32_t>(set, 0x30 + i * 4) = set + 0x30;
    for (uint32_t i = 0; i < 8; i++) at<uint32_t>(set, i * 4) = set;
    for (uint32_t i = 0; i < 0x10; i += 4) at<uint32_t>(set, 0x60 + i) = title_global<uint32_t>(0x007BEAE0 + i);
    title_global<uint32_t>(0x00902E44) = set;
    return set;
}

// a light's vector at a world position: a directional light (type 0, +0x28) is its own data (+0x2c, returned, out
// untouched); a point light (type 1) gives out the position minus its data's direction times the constant at
// 0x007bed14, +0x10 the data's next 16 bytes and +0x20, +0x24 the constant at 0x007bed10 (returns out); any other
// type 0
uint32_t nglLightVectorWorld(uint32_t out, uint32_t light, uint32_t pos) {
    const uint32_t type = at<uint32_t>(light, 0x28);
    if (type == 0) return at<uint32_t>(light, 0x2C);
    if (type != 1) return 0;
    const uint32_t data = at<uint32_t>(light, 0x2C);
    const float scale = g(0x007BED14);
    for (uint32_t i = 0; i < 4; i++) {
        const float d = at<float>(data, i * 4) * scale;
        at<float>(out, i * 4) = at<float>(pos, i * 4) - d;
    }
    at<uint32_t>(out, 0x24) = title_global<uint32_t>(0x007BED10);
    at<uint32_t>(out, 0x20) = title_global<uint32_t>(0x007BED10);
    for (uint32_t i = 0; i < 0x10; i += 4) at<uint32_t>(out, 0x10 + i) = at<uint32_t>(data, 0x10 + i);
    return out;
}

// a point light added to a light set when its sphere (position, radius) is in view (0x29200): 0x30 bytes of the
// frame's scratch memory (16-aligned; none when the pointer was 0): its position (16 bytes copied), its color with
// the alpha the constant at 0x007beb50, its range (+0x20) and radius (+0x24), handed to nglLightSetAddLight (type 0).
// Returns the light, 0 when none was added; `eax` the eax the game's code leaves, `ecx_zero` whether ecx is left
// as the empty scratch pointer's 0x30
uint32_t nglAddPointLight(uint32_t set, uint32_t pos, uint32_t range, uint32_t radius, uint32_t color, uint32_t& eax,
                          bool& ecx_zero) {
    X86Context& ctx = *t_ctx;
    const uint32_t frame = (ctx.esp - 4) & ~15u;
    const uint32_t saved = ctx.esp;
    ecx_zero = false;
    ctx.esp = frame - 0x20;
    eax = CallRegs(0x00029200, {{&X86Context::eax, radius}, {&X86Context::esi, pos}}, {pos, radius});
    ctx.esp = saved;
    if (!(eax & 0xFF)) return 0;
    const uint32_t light = (title_global<uint32_t>(0x009025A8) + 0xF) & ~0xFu;
    title_global<uint32_t>(0x009025A8) = light + 0x30;
    eax = light;
    if (!light) {
        ecx_zero = true;
        return 0;
    }
    for (uint32_t i = 0; i < 0x10; i += 4) at<uint32_t>(light, i) = at<uint32_t>(pos, i);
    X86Xmm c;
    for (uint32_t i = 0; i < 4; i++) c.u[i] = at<uint32_t>(color, i * 4);
    const uint32_t alpha = title_global<uint32_t>(0x007BEB50);
    ctx.xmm[2].u[0] = c.u[2], ctx.xmm[2].u[1] = c.u[2], ctx.xmm[2].u[2] = alpha, ctx.xmm[2].u[3] = alpha;
    c.u[3] = alpha;
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[1].u[i] = title_global<uint32_t>(0x007BEB50 + i * 4);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(light, 0x10 + i * 4) = c.u[i];
    at<uint32_t>(light, 0x20) = range;
    at<uint32_t>(light, 0x24) = radius;
    ctx.xmm[0].u[0] = radius;
    for (uint32_t i = 1; i < 4; i++) ctx.xmm[0].u[i] = 0;
    ctx.esp = frame - 0x20;
    ctx.ecx = set, ctx.edx = at<uint32_t>(color, 0xC);
    eax = Call(0x0006F580, {0, light, set});
    ctx.esp = saved;
    return light;
}

// a custom node (vtable 0x007bc6a0) put on the current scene's lists: the scene's matrices worked out first
// (nglUpdateMatrices 0x5fc90 with 0), 0x20 bytes of the frame's scratch memory (16-aligned; none when the pointer was
// 0): +0xc 1, +0x10 the draw function, +0x14 its argument, +0x18 and +0x1c the two words at `sort` (the sort key),
// handed to nglListAddNode (0x46cd0). Returns the eax the game's code leaves; `node` the node
uint32_t nglListAddCustomNode(uint32_t fn, uint32_t data, uint32_t sort, uint32_t& node) {
    Call(0x0005FC90, {0});
    node = (title_global<uint32_t>(0x009025A8) + 0xF) & ~0xFu;
    title_global<uint32_t>(0x009025A8) = node + 0x20;
    if (!node) return 0;
    at<uint32_t>(node, 0) = 0x007BC6A0;
    at<uint32_t>(node, 0x18) = at<uint32_t>(sort, 0);
    at<uint32_t>(node, 0x1C) = at<uint32_t>(sort, 4);
    at<uint32_t>(node, 0xC) = 1;
    at<uint32_t>(node, 0x10) = fn;
    at<uint32_t>(node, 0x14) = data;
    X86Context& ctx = *t_ctx;
    ctx.eax = node, ctx.ecx = data, ctx.edx = fn;
    return Call(0x00046CD0, {node});
}

// a new scene pushed: 0x3e0 bytes of the frame's scratch memory (16-aligned; none when the pointer was 0), then its
// node list (+0x3d8, 8-aligned after it: two words cleared and a word per list, the count at 0x00902900); linked as
// the current scene's last child (+0x2d8 the first, +0x2dc the last, a child's +0x2d4 the next), or made the root
// (0x009025a0) with no current scene; then set up by nglInitScene (0x62df0, with `kind`). Returns the scene
uint32_t nglPushScene(uint32_t kind) {
    X86Context& ctx = *t_ctx;
    const uint32_t scene = (title_global<uint32_t>(0x009025A8) + 0xF) & ~0xFu;
    title_global<uint32_t>(0x009025A8) = scene + 0x3E0;
    if (!scene) return 0;
    const uint32_t list = (scene + 0x3E0 + 7) & ~7u;
    const uint32_t end = list + title_global<uint32_t>(0x00902900) * 4 + 8;
    title_global<uint32_t>(0x009025A8) = end;
    at<uint32_t>(scene, 0x3D8) = list;
    at<uint32_t>(list, 0) = 0;
    at<uint32_t>(list, 4) = 0;
    const uint32_t cur = title_global<uint32_t>(kScene);
    if (cur) {
        const uint32_t last = at<uint32_t>(cur, 0x2DC);
        if (last) at<uint32_t>(last, 0x2D4) = scene;
        else at<uint32_t>(cur, 0x2D8) = scene;
        ctx.eax = title_global<uint32_t>(kScene);
        at<uint32_t>(ctx.eax, 0x2DC) = scene;
    } else {
        ctx.eax = list;
        title_global<uint32_t>(0x009025A0) = scene;
    }
    ctx.ecx = kind, ctx.edx = end;
    const uint32_t saved = ctx.esp;
    ctx.esp -= 4;
    Call(0x00062DF0, {scene, kind});
    ctx.esp = saved;
    return scene;
}

// a point projected (nglProjectPoint 0x62310, into 16 bytes of the game's frame) and its four words copied to `out`.
// Returns the fourth word
uint32_t nglProjectPointCopy(uint32_t out, uint32_t point) {
    X86Context& ctx = *t_ctx;
    const uint32_t local = ((ctx.esp - 4) & ~15u) - 0x10;
    const uint32_t saved = ctx.esp;
    ctx.esp = local;
    ctx.eax = point, ctx.ecx = local;
    const uint32_t p = Call(0x00062310, {local, point});
    ctx.esp = saved;
    for (uint32_t i = 0; i < 0x10; i += 4) at<uint32_t>(out, i) = at<uint32_t>(p, i);
    return at<uint32_t>(p, 0xC);
}

// the current scene's render target's scale (+0x2f8): its sample scale (nglGetTargetSampleScale 0x73c20, into the
// game's frame) handed with the target to 0x73ce0, which fills `out`. Returns out
uint32_t nglGetSceneTargetScale(uint32_t out) {
    X86Context& ctx = *t_ctx;
    const uint32_t frame = (ctx.esp - 4) & ~15u;
    const uint32_t scene = title_global<uint32_t>(kScene);
    const uint32_t saved = ctx.esp;
    ctx.esp = frame - 0x20;
    ctx.eax = at<uint32_t>(scene, 0x2F8), ctx.ecx = frame - 0x10;
    const uint32_t scale = Call(0x00073C20, {frame - 0x10, ctx.eax});
    ctx.esp = frame - 0x28;
    ctx.eax = scale, ctx.edx = at<uint32_t>(scene, 0x2F8);
    Call(0x00073CE0, {out, ctx.edx, scale});
    ctx.esp = saved;
    return out;
}

// a render state the state cache (thiscall, ecx) keeps at +off (a byte or a word): when the new value differs it is
// put in the push buffer (D3DDevice_SetRenderState_Simple 0x3e89f0: ecx the state's push buffer method, edx the
// value) and kept. Returns whether it changed; `eax` the eax the push leaves
bool nglStateCache_Set(uint32_t cache, uint32_t off, uint32_t method, uint32_t value, bool byte, uint32_t& eax) {
    if (byte ? at<uint8_t>(cache, off) == uint8_t(value) : at<uint32_t>(cache, off) == value) return false;
    const uint32_t v = byte ? uint8_t(value) : value;
    eax = CallRegs(0x003E89F0, {{&X86Context::ecx, method}, {&X86Context::edx, v}}, {});
    if (byte) at<uint8_t>(cache, off) = uint8_t(value);
    else at<uint32_t>(cache, off) = value;
    return true;
}

// a shader's pixel shader program (its first word) set on the device (D3DDevice_SetPixelShader 0x3e77e0, stdcall)
// unless it is the one set last (0x00903c10). Returns the program
uint32_t nglSetPixelShaderProgramCached(uint32_t shader) {
    const uint32_t program = at<uint32_t>(shader, 0);
    if (program == title_global<uint32_t>(0x00903C10)) return program;
    CallEax(0x003E77E0, program, {program});
    title_global<uint32_t>(0x00903C10) = at<uint32_t>(shader, 0);
    return at<uint32_t>(shader, 0);
}

// a shader's vertex shader (+0) and its declaration (+4) set on the device (0x3e6ea0 and 0x3e6f40, stdcall) unless
// both are the ones set last (0x00903c08, 0x00903c0c); the declaration is set again (as 0) when it is the same.
// Returns the vertex shader; `same` whether nothing was set
uint32_t nglSetVertexShaderCached(uint32_t shader, bool& same) {
    const uint32_t vs = at<uint32_t>(shader, 0);
    same = vs == title_global<uint32_t>(0x00903C08) && at<uint32_t>(shader, 4) == title_global<uint32_t>(0x00903C0C);
    if (same) return vs;
    CallEax(0x003E6EA0, vs, {vs, 0});
    const uint32_t decl = at<uint32_t>(shader, 4);
    if (decl == title_global<uint32_t>(0x00903C0C)) {
        CallEax(0x003E6F40, decl, {0, 0});
    } else {
        CallEax(0x003E6F40, decl, {decl, 0});
        title_global<uint32_t>(0x00903C0C) = at<uint32_t>(shader, 4);
    }
    title_global<uint32_t>(0x00903C08) = at<uint32_t>(shader, 0);
    return at<uint32_t>(shader, 0);
}

}  // namespace decomp

// the cdecl ones: the arguments on the stack; eax, ecx and edx as the game's code leaves them
DECOMP_FUNC(00063520) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::nglAddRef(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005DE20) {
    ctx.eax = decomp::Arg(ctx, 1), ctx.ecx = decomp::Arg(ctx, 0);
    decomp::nglSetQuadTexture(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005DE30) {
    ctx.eax = decomp::Arg(ctx, 1), ctx.ecx = decomp::Arg(ctx, 0);
    decomp::nglSetQuadFlags(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005DF20) {
    ctx.eax = decomp::Arg(ctx, 0);
    ctx.xmm[0].u[0] = decomp::Arg(ctx, 1), ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    decomp::nglSetQuadZ(ctx.eax, decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005E430) {
    ctx.eax = decomp::Arg(ctx, 0), ctx.ecx = decomp::title_global<uint32_t>(0x0090259C);
    decomp::nglSetClearFlags(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005E490) {
    ctx.eax = (ctx.eax & ~0xFFu) | (decomp::Arg(ctx, 0) & 0xFF), ctx.ecx = decomp::title_global<uint32_t>(0x0090259C);
    decomp::nglSetSceneDepthEnable(uint8_t(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005E4B0) {
    ctx.eax = (ctx.eax & ~0xFFu) | (decomp::Arg(ctx, 0) & 0xFF), ctx.ecx = decomp::title_global<uint32_t>(0x0090259C);
    decomp::nglSetSceneDepthTest(uint8_t(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005E730) {
    ctx.eax = decomp::nglPopScene();
    ctx.ecx = decomp::title_global<uint32_t>(0x0090259C);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005E670) {
    ctx.eax = decomp::Arg(ctx, 0), ctx.ecx = decomp::Arg(ctx, 1);
    decomp::nglSetEndFrameCallback(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005DF90) {
    ctx.eax = decomp::Arg(ctx, 1) * 5, ctx.ecx = decomp::Arg(ctx, 2), ctx.edx = decomp::Arg(ctx, 0);
    decomp::nglSetQuadVertexColor(ctx.edx, decomp::Arg(ctx, 1), ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005DEB0) {
    ctx.eax = decomp::Arg(ctx, 1), ctx.ecx = decomp::Arg(ctx, 0);
    decomp::nglSetQuadColor(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005DF30) {
    ctx.ecx = decomp::Arg(ctx, 0), ctx.eax = ctx.ecx + decomp::Arg(ctx, 1) * 0x14;
    ctx.xmm[0].u[0] = decomp::Arg(ctx, 3), ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    decomp::nglSetQuadVertexPos(ctx.ecx, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005DF60) {
    ctx.ecx = decomp::Arg(ctx, 0), ctx.eax = ctx.ecx + decomp::Arg(ctx, 1) * 0x14;
    ctx.xmm[0].u[0] = decomp::Arg(ctx, 3), ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    decomp::nglSetQuadVertexUV(ctx.ecx, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005DED0) {
    ctx.eax = decomp::Arg(ctx, 0);
    ctx.xmm[0].u[0] = decomp::Arg(ctx, 4), ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.xmm[1].u[0] = decomp::Arg(ctx, 2), ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    ctx.xmm[2].u[0] = decomp::Arg(ctx, 3), ctx.xmm[2].u[1] = ctx.xmm[2].u[2] = ctx.xmm[2].u[3] = 0;
    decomp::nglSetQuadRect(ctx.eax, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3), decomp::Arg(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005DDB0) {
    ctx.edx = decomp::Arg(ctx, 0);
    decomp::nglInitQuad(ctx.edx);
    ctx.eax = 0xFFFFFFFF, ctx.ecx = 0;
    ctx.xmm[0] = {};
    ctx.xmm[1].u[0] = decomp::title_global<uint32_t>(0x0083EB20), ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005EAA0) {
    decomp::nglSetClearColor(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    ctx.eax = decomp::title_global<uint32_t>(0x0090259C) + 0x370, ctx.ecx = decomp::Arg(ctx, 2), ctx.edx = decomp::Arg(ctx, 3);
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].u[i] = decomp::Arg(ctx, i);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00063530) {
    ctx.eax = decomp::nglFindTexture(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00063630) {
    ctx.eax = decomp::nglReleaseTexture(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000658C0) {
    ctx.eax = decomp::nglFindFontAddRef(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00064660) {
    ctx.eax = decomp::nglResetDeviceBindings();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0006A820) {
    ctx.eax = decomp::nglTexture_Lock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// a texture unlocked: nothing to do on this build
DECOMP_FUNC(0006A860) { decomp::ReturnCdecl(ctx); }

// nothing to do on this build: the renderer's shutdown, the vertex, index and palette buffers' unlocks, the scene
// update and frame begin, and a shader's per-object hook (ret 4)
DECOMP_FUNC(00064570) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00066960) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00073AD0) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(000794A0) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(0007A410) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(0007B1A0) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00080060) { ctx.esp += 4 + 4; }

// the screen's size (640 x 480), and an output wait that is always done (1)
DECOMP_FUNC(00064640) {
    ctx.eax = 0x280;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00064650) {
    ctx.eax = 0x1E0;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0007BE10) {
    ctx.eax = 1;
    decomp::ReturnCdecl(ctx);
}

// the managers: the getters return them in eax; the setters take them on the stack, eax the value
DECOMP_FUNC(000633C0) {
    ctx.eax = decomp::nglTextureManagerPtr();
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000673D0) {
    ctx.eax = decomp::nglMeshFileManagerPtr();
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000673F0) {
    ctx.eax = decomp::nglMeshManagerPtr();
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000633B0) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::nglTextureManagerPtr() = ctx.eax;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000673C0) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::nglMeshFileManagerPtr() = ctx.eax;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000673E0) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::nglMeshManagerPtr() = ctx.eax;
    decomp::ReturnCdecl(ctx);
}

// the scene's float settings: eax the scene, xmm0 the value as movss leaves it
DECOMP_FUNC(0005E450) {
    ctx.eax = decomp::title_global<uint32_t>(0x0090259C);
    ctx.xmm[0].u[0] = decomp::Arg(ctx, 0), ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    decomp::nglSetClearDepth(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0005E550) {
    ctx.eax = decomp::title_global<uint32_t>(0x0090259C);
    ctx.xmm[0].u[0] = decomp::Arg(ctx, 0), ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    decomp::nglSetSceneTime(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the scene's other settings: eax the value, ecx the scene
DECOMP_FUNC(0005E470) {
    ctx.eax = decomp::Arg(ctx, 0), ctx.ecx = decomp::title_global<uint32_t>(0x0090259C);
    decomp::nglSetColorWriteMask(ctx.eax);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0006F550) {
    ctx.eax = decomp::Arg(ctx, 0), ctx.ecx = decomp::title_global<uint32_t>(0x0090259C);
    decomp::nglSetSceneLightSet(ctx.eax);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00073AE0) {
    ctx.eax = decomp::Arg(ctx, 0), ctx.ecx = decomp::title_global<uint32_t>(0x0090259C);
    decomp::nglSetSceneFlags(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// eax and edx the scene, ecx the target
DECOMP_FUNC(00073A70) {
    ctx.eax = ctx.edx = decomp::title_global<uint32_t>(0x0090259C), ctx.ecx = decomp::Arg(ctx, 0);
    decomp::nglSetRenderTarget(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// ecx the new scene; eax the old one
DECOMP_FUNC(0005E750) {
    ctx.ecx = decomp::Arg(ctx, 0);
    ctx.eax = decomp::nglSetCurrentScene(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// eax the callback, ecx its argument
DECOMP_FUNC(0005E650) {
    ctx.eax = decomp::Arg(ctx, 0), ctx.ecx = decomp::Arg(ctx, 1);
    decomp::nglSetPreSwapCallback(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// eax the quad, ecx the mode, edx the parameter
DECOMP_FUNC(0005DE40) {
    ctx.eax = decomp::Arg(ctx, 0), ctx.ecx = decomp::Arg(ctx, 1), ctx.edx = decomp::Arg(ctx, 2);
    decomp::nglSetQuadBlend(ctx.eax, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00064560) {
    ctx.eax = decomp::nglIsPAL50();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000674B0) {
    ctx.eax = decomp::nglMeshNext(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00067470) {
    ctx.eax = decomp::nglMeshFileFirstMesh(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// eax the scene, ecx the old head, edx the scene
DECOMP_FUNC(00046CA0) {
    const uint32_t node = decomp::Arg(ctx, 0);
    ctx.ecx = decomp::at<uint32_t>(decomp::title_global<uint32_t>(0x0090259C), 0x308);
    decomp::nglListAddTranslucent(node);
    ctx.eax = ctx.edx = decomp::title_global<uint32_t>(0x0090259C);
    decomp::ReturnCdecl(ctx);
}

// eax the program, ecx the shader
DECOMP_FUNC(00076210) {
    ctx.eax = decomp::Arg(ctx, 1), ctx.ecx = decomp::Arg(ctx, 0);
    decomp::nglPixelShader_Init(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}
// eax the shader, ecx the program, edx the declaration
DECOMP_FUNC(000761F0) {
    ctx.eax = decomp::Arg(ctx, 0), ctx.ecx = decomp::Arg(ctx, 2), ctx.edx = decomp::Arg(ctx, 1);
    decomp::nglVertexShader_Init(ctx.eax, ctx.edx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the index buffer in ecx. Init (memory, size; ret 8): al 1 over the memory's upper bytes; Clear; Lock (offset,
// flags; ret 8): eax the address, edx the memory
DECOMP_FUNC(0007A3C0) {
    ctx.eax = (decomp::Arg(ctx, 0) & ~0xFFu) | 1;
    decomp::nglIndexBuffer_Init(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 8;
}
DECOMP_FUNC(0007A3F0) {
    decomp::nglIndexBuffer_Clear(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0007A400) {
    ctx.edx = decomp::at<uint32_t>(ctx.ecx, 0);
    ctx.eax = decomp::nglIndexBuffer_Lock(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 8;
}

// the palette in ecx, (index, color; ret 8): eax the entries, ecx the color, edx the index
DECOMP_FUNC(0007B1B0) {
    const uint32_t palette = ctx.ecx;
    ctx.eax = decomp::at<uint32_t>(palette, 0), ctx.ecx = decomp::Arg(ctx, 1), ctx.edx = decomp::Arg(ctx, 0);
    decomp::nglPaletteSetEntry(palette, ctx.edx, ctx.ecx);
    ctx.esp += 4 + 8;
}

// the cache in ecx, the flag on the stack (ret 4): al the flag, edx the flag widened when it changed
DECOMP_FUNC(00046D50) {
    const uint8_t enable = uint8_t(decomp::Arg(ctx, 0));
    ctx.eax = (ctx.eax & ~0xFFu) | enable;
    if (decomp::nglStateCache_SetFogEnable(ctx.ecx, enable)) ctx.edx = enable;
    ctx.esp += 4 + 4;
}

// (material, delta; ret 8): ecx the material, eax the pointer, edx the delta when it was moved
DECOMP_FUNC(0004DFB0) {
    ctx.ecx = decomp::Arg(ctx, 0);
    if (decomp::at<uint32_t>(ctx.ecx, 0x18)) ctx.edx = decomp::Arg(ctx, 1);
    ctx.eax = decomp::nglMaterial_Relocate(ctx.ecx, decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the vertex buffer in ecx: its D3D buffer (+8)
DECOMP_FUNC(00066A10) {
    ctx.eax = decomp::at<uint32_t>(ctx.ecx, 8);
    decomp::ReturnCdecl(ctx);
}

// (center, radius; cdecl): al whether in view (eax 0 or 1), ecx the last plane's distance, edx the center's z,
// xmm0 the last distance plus the radius
DECOMP_FUNC(00029200) {
    const uint32_t center = decomp::Arg(ctx, 0);
    const float c[3] = {decomp::at<float>(center, 0), decomp::at<float>(center, 4), decomp::at<float>(center, 8)};
    float last = 0;
    const uint32_t passed = decomp::nglSphereInFrustum(c, decomp::ArgF(ctx, 1), last);
    ctx.eax = passed == 6 ? 1 : 0;
    ctx.ecx = decomp::title_global<uint32_t>(0x0090259C) + 0x27C + passed * 0x10;
    ctx.edx = decomp::at<uint32_t>(center, 8);
    ctx.xmm[0].u[0] = decomp::Bits(last), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// the managers' deleting destructors: the manager in ecx, the flags on the stack (ret 4); eax the manager
DECOMP_FUNC(000641A0) {  // nglTextureManager_DeletingDtor
    ctx.eax = decomp::Manager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x00063D60, 0x008381CC);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(000641D0) {  // nglPaletteManager_DeletingDtor
    ctx.eax = decomp::Manager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x00069C60, 0x007BC91C);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(000667A0) {  // nglFontManager_DeletingDtor
    ctx.eax = decomp::Manager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x00069C60, 0x007BD0D4);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0006A220) {  // nglMeshFileManager_DeletingDtor
    ctx.eax = decomp::Manager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x00069C60, 0x00838270);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0006A250) {  // nglMeshManager_DeletingDtor
    ctx.eax = decomp::Manager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x00069CA0, 0x00838228);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0006A280) {  // nglSection3Manager_DeletingDtor
    ctx.eax = decomp::Manager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x00069CA0, 0x007BDF30);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0007AF30) {  // nglMeshFileCache_DeletingDtor
    ctx.eax = decomp::Manager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x00069C60, 0x007C1260);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00085A10) {  // AnimManager2c9c_DeletingDtor
    ctx.eax = decomp::Manager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x00083C60, 0x008381F0);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00085A40) {  // AnimManager2ce8_DeletingDtor
    ctx.eax = decomp::Manager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x00083CA0, 0x00838160);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00085A70) {  // AnimManager2d34_DeletingDtor
    ctx.eax = decomp::Manager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x00083C60, 0x008380F4);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00085AA0) {  // AnimManager2d80_DeletingDtor
    ctx.eax = decomp::Manager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x00083CA0, 0x00838294);
    ctx.esp += 4 + 4;
}

// the scene setters ending in nglUpdateMatrices(1): the game jumps there with its argument slot made 1; eax the scene
DECOMP_FUNC(00061CC0) {  // nglSetAspect (aspect; cdecl)
    const uint32_t aspect = decomp::Arg(ctx, 0);
    kernel::W32(ctx.esp + 4, 1);
    decomp::nglSetAspect(aspect);
    ctx.eax = decomp::title_global<uint32_t>(0x0090259C);
    ctx.xmm[0].u[0] = aspect, ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00061D90) {  // nglSetViewMatrix (matrix; cdecl): ecx 0 after the copy
    const uint32_t matrix = decomp::Arg(ctx, 0);
    kernel::W32(ctx.esp + 4, 1);
    decomp::nglSetViewMatrix(matrix);
    ctx.eax = decomp::title_global<uint32_t>(0x0090259C), ctx.ecx = 0;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00061D40) {  // nglSetOrthographic (near, far; cdecl): ecx 1 (its pop), xmm0 the far plane
    decomp::nglSetOrthographic(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.eax = decomp::title_global<uint32_t>(0x0090259C), ctx.ecx = 1;
    ctx.edx = ctx.eax;
    ctx.xmm[0].u[0] = decomp::Arg(ctx, 1), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00061940) {  // nglSetSceneViewportRect (x0, y0, x1, y1; cdecl): ecx 1, edx the scene, xmm0 y1
    decomp::nglSetSceneViewportRect(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    ctx.eax = decomp::title_global<uint32_t>(0x0090259C), ctx.ecx = 1, ctx.edx = ctx.eax;
    ctx.xmm[0].u[0] = decomp::Arg(ctx, 3), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// nglGetViewMatrix: eax the matrix
DECOMP_FUNC(00062250) {
    ctx.eax = decomp::nglGetViewMatrix();
    decomp::ReturnCdecl(ctx);
}

// nglSetQuadUV (quad, u0, v0, u1, v1; cdecl): eax the quad, xmm0 v1, xmm1 v0, xmm2 u1
DECOMP_FUNC(0005DE60) {
    decomp::nglSetQuadUV(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3), decomp::Arg(ctx, 4));
    ctx.eax = decomp::Arg(ctx, 0);
    const uint32_t lanes[3] = {decomp::Arg(ctx, 4), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3)};
    for (int r = 0; r < 3; r++) ctx.xmm[r].u[0] = lanes[r], ctx.xmm[r].u[1] = 0, ctx.xmm[r].u[2] = 0, ctx.xmm[r].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// nglSetFog (start, end, b, c; cdecl): eax, ecx and edx the scene, xmm0 c
DECOMP_FUNC(0005E4D0) {
    decomp::nglSetFog(decomp::ArgF(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    ctx.eax = ctx.ecx = ctx.edx = decomp::title_global<uint32_t>(0x0090259C);
    ctx.xmm[0].u[0] = decomp::Arg(ctx, 3), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// nglAdvanceShaderTime (constants, dt; cdecl): ecx the clock's bits (its pop), eax the scene and xmm0 the clock (as
// nglSetSceneTime leaves them), edx the last constant
DECOMP_FUNC(00045640) {
    const uint32_t constants = decomp::Arg(ctx, 0);
    const uint32_t bits = decomp::nglAdvanceShaderTime(constants, decomp::ArgF(ctx, 1));
    ctx.eax = decomp::title_global<uint32_t>(0x0090259C), ctx.ecx = bits, ctx.edx = decomp::at<uint32_t>(constants, 0xC);
    ctx.xmm[0].u[0] = bits, ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// nglSwapRedBlue (entries, count; cdecl): eax the count (0 when none), ecx the entries, dl the last red
DECOMP_FUNC(0007B220) {
    const uint32_t entries = decomp::Arg(ctx, 0), count = decomp::Arg(ctx, 1);
    decomp::nglSwapRedBlue(entries, count);
    ctx.eax = count;
    if (count) {
        ctx.ecx = entries;
        ctx.edx = (ctx.edx & ~0xFFu) | decomp::at<uint8_t>(entries, (count - 1) * 4 + 2);
    }
    decomp::ReturnCdecl(ctx);
}

// nglGetSceneFogColor (out; cdecl): eax and edx `out`, ecx the last value
DECOMP_FUNC(000456F0) {
    ctx.eax = ctx.edx = decomp::nglGetSceneFogColor(decomp::Arg(ctx, 0));
    ctx.ecx = decomp::title_global<uint32_t>(0x00901EBC);
    decomp::ReturnCdecl(ctx);
}

// nglGetMatrixCopy (out, which; cdecl): eax the matrix copied, ecx 0
DECOMP_FUNC(00062D80) {
    ctx.eax = decomp::nglGetMatrixCopy(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.ecx = 0;
    decomp::ReturnCdecl(ctx);
}

// nglTextureIsStale (texture; cdecl): al the answer over the stamp plus one, ecx the answer, edx the manager's frame
DECOMP_FUNC(00063600) {
    uint32_t stamp = 0;
    const bool stale = decomp::nglTextureIsStale(decomp::Arg(ctx, 0), stamp);
    ctx.eax = (stamp & ~0xFFu) | (stale ? 1u : 0u);
    ctx.ecx = stale ? 1 : 0;
    ctx.edx = decomp::title_global<uint32_t>(0x009028E0);
    decomp::ReturnCdecl(ctx);
}

// nglRotateQuadVerts and nglRotateQuad (quad, cx, cy, angle; cdecl): eax past the last vertex's field, ecx 0, xmm0
// the last c * dy
static void RotateQuadWrapper(X86Context& ctx, uint32_t field) {
    const uint32_t quad = decomp::Arg(ctx, 0);
    const float last = decomp::nglRotateQuadField(quad, field, decomp::ArgF(ctx, 1), decomp::ArgF(ctx, 2), decomp::ArgF(ctx, 3));
    ctx.eax = quad + 4 * 0x14 + (field ? field + 4 : 0), ctx.ecx = 0;
    ctx.xmm[0].u[0] = decomp::Bits(last), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0005DFB0) { RotateQuadWrapper(ctx, 0); }
DECOMP_FUNC(0005E110) { RotateQuadWrapper(ctx, 8); }

// nglSetFogColor (r, g, b; cdecl): eax the color, ecx b, edx alpha, xmm0 the four
DECOMP_FUNC(0005EB60) {
    decomp::nglSetFogColor(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.eax = decomp::title_global<uint32_t>(0x0090259C) + 0x3A0;
    ctx.ecx = decomp::Arg(ctx, 2), ctx.edx = decomp::title_global<uint32_t>(0x0083EB20);
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = decomp::at<uint32_t>(ctx.eax, i * 4);
    decomp::ReturnCdecl(ctx);
}

// nglSetSceneCallback (which, callback, data; cdecl): the registers as each case leaves them; eax which - 2 when ignored
DECOMP_FUNC(0005E5C0) {
    const uint32_t which = decomp::Arg(ctx, 0), callback = decomp::Arg(ctx, 1), data = decomp::Arg(ctx, 2);
    decomp::nglSetSceneCallback(which, callback, data);
    const uint32_t scene = decomp::title_global<uint32_t>(0x0090259C);
    if (which == 0) ctx.edx = scene, ctx.eax = callback, ctx.ecx = data;
    else if (which == 1) ctx.ecx = scene, ctx.edx = callback, ctx.eax = data;
    else if (which == 2) ctx.eax = scene, ctx.ecx = callback, ctx.edx = data;
    else ctx.eax = which - 2;
    decomp::ReturnCdecl(ctx);
}

// nglMaterial_Relocate4 (ecx the material, delta; ret 4): eax the last pointer, edx the delta
DECOMP_FUNC(0004EA50) {
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.eax = decomp::nglMaterial_Relocate4(ctx.ecx, ctx.edx);
    ctx.esp += 4 + 4;
}

// nglSetAmbientColor (r, g, b; cdecl): eax the stored color, ecx and edx its last two lanes, xmm0 the color, xmm1
// the upper bound, xmm2 (b, b, alpha, alpha)
DECOMP_FUNC(0006F8D0) {
    const uint32_t b = decomp::Arg(ctx, 2);
    const X86Xmm v = decomp::nglSetAmbientColor(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), b);
    ctx.eax = decomp::title_global<uint32_t>(0x00902E44) + 0x60;
    ctx.ecx = v.u[2], ctx.edx = v.u[3];
    ctx.xmm[0] = v;
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[1].u[i] = decomp::title_global<uint32_t>(0x007BEAE0 + i * 4);
    const uint32_t alpha = decomp::title_global<uint32_t>(0x007BEB50);
    ctx.xmm[2].u[0] = b, ctx.xmm[2].u[1] = b, ctx.xmm[2].u[2] = alpha, ctx.xmm[2].u[3] = alpha;
    decomp::ReturnCdecl(ctx);
}

// nglAddDirectionalLight (set, direction, color; cdecl): eax as the game's code leaves it
DECOMP_FUNC(0006F960) {
    uint32_t eax = 0;
    if (!decomp::nglAddDirectionalLight(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), eax)) ctx.ecx = 0x20;
    ctx.eax = eax;
    decomp::ReturnCdecl(ctx);
}

// nglColorToVec4 (out, color; cdecl): eax the out, ecx and edx the green and blue bytes, xmm0 the scale, xmm1 the
// vector
DECOMP_FUNC(0006E780) {
    const uint32_t out = decomp::Arg(ctx, 0), argb = decomp::Arg(ctx, 1);
    ctx.xmm[1] = decomp::nglColorToVec4(out, argb);
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].u[i] = decomp::title_global<uint32_t>(0x0083EB30);
    ctx.eax = out, ctx.ecx = (argb >> 8) & 0xFF, ctx.edx = argb & 0xFF;
    decomp::ReturnCdecl(ctx);
}

// nglDepthToZValue (depth; cdecl): the result on the x87 stack; eax the scene, xmm0 z over w, xmm1 0
DECOMP_FUNC(0006E860) {
    using decomp::at;
    const float z = decomp::nglDepthToZValue(decomp::ArgF(ctx, 0));
    ctx.eax = decomp::title_global<uint32_t>(0x0090259C);
    float d = decomp::ArgF(ctx, 0);
    if (at<float>(ctx.eax, 0x3C4) > d) d = at<float>(ctx.eax, 0x3C4);
    if (d > at<float>(ctx.eax, 0x3C8)) d = at<float>(ctx.eax, 0x3C8);
    float pz = at<float>(ctx.eax, 0x138) * d;
    float pw = at<float>(ctx.eax, 0x13C) * d;
    pz = pz + at<float>(ctx.eax, 0x148);
    pw = pw + at<float>(ctx.eax, 0x14C);
    ctx.xmm[0].f[0] = pz / pw, ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[1].u[i] = 0;
    x87_push(ctx, z);
    decomp::ReturnCdecl(ctx);
}

// nglGetTextExtentf (font, width out, height out, fmt, ...; cdecl) at scale 1: eax as nglGetTextExtent leaves it
DECOMP_FUNC(000662C0) {
    using decomp::Arg;
    ctx.eax = decomp::nglMeasureText(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), 0x3F800000, 0x3F800000, Arg(ctx, 3), ctx.esp + 0x14,
                                     false);
    decomp::ReturnCdecl(ctx);
}

// nglGetTextSizef (font, width out, height out, x scale, y scale, fmt, ...; cdecl): eax as nglGetTextExtent leaves it
DECOMP_FUNC(00066310) {
    using decomp::Arg;
    ctx.eax = decomp::nglMeasureText(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4), Arg(ctx, 5), ctx.esp + 0x1C,
                                     true);
    decomp::ReturnCdecl(ctx);
}

// nglLightSetAddLight (type, light, mask; cdecl): eax the node, ecx the mask (the light set when bit 31 is set; 0x30
// with no node)
DECOMP_FUNC(0006F580) {
    const uint32_t mask = decomp::Arg(ctx, 2);
    uint32_t edx = decomp::Arg(ctx, 0);
    ctx.eax = decomp::nglLightSetAddLight(edx, decomp::Arg(ctx, 1), mask, edx);
    if (ctx.eax) {
        ctx.ecx = (mask & 0x80000000u) ? decomp::title_global<uint32_t>(0x00902E44) : mask;
        ctx.edx = edx;
    } else {
        ctx.ecx = 0x30;
    }
    decomp::ReturnCdecl(ctx);
}

// nglCreateLightSet: eax and edx the set; ecx the ambient color's second lane (unchanged with none)
DECOMP_FUNC(0006F7C0) {
    ctx.eax = decomp::nglCreateLightSet();
    ctx.edx = ctx.eax;
    if (ctx.eax) ctx.ecx = decomp::title_global<uint32_t>(0x007BEAE4);
    decomp::ReturnCdecl(ctx);
}

// nglLightVectorWorld (out, light, position; cdecl): for a point light ecx its data's last word, edx out + 0x10, xmm0
// the constant at 0x007bed10 and xmm1 the scaled direction
DECOMP_FUNC(0006F850) {
    using decomp::at;
    const uint32_t out = decomp::Arg(ctx, 0), light = decomp::Arg(ctx, 1);
    const uint32_t type = at<uint32_t>(light, 0x28);
    ctx.ecx = light;
    ctx.eax = decomp::nglLightVectorWorld(out, light, decomp::Arg(ctx, 2));
    if (type == 1) {
        const uint32_t data = at<uint32_t>(light, 0x2C);
        for (uint32_t i = 0; i < 4; i++) ctx.xmm[1].f[i] = at<float>(data, i * 4) * decomp::g(0x007BED14);
        ctx.xmm[0].u[0] = decomp::title_global<uint32_t>(0x007BED10), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
        ctx.ecx = at<uint32_t>(data, 0x1C);
        ctx.edx = out + 0x10;
    }
    decomp::ReturnCdecl(ctx);
}

// nglAddPointLight (set, position, range, radius, color; cdecl): eax as the game's code leaves it
DECOMP_FUNC(0006F9F0) {
    using decomp::Arg;
    uint32_t eax = 0;
    bool ecx_zero = false;
    decomp::nglAddPointLight(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4), eax, ecx_zero);
    if (ecx_zero) ctx.ecx = 0x30;
    ctx.eax = eax;
    decomp::ReturnCdecl(ctx);
}

// nglListAddCustomNode (draw function, argument, sort key; cdecl): eax as nglListAddNode leaves it (0 with no node,
// ecx 0x20); ecx the node
DECOMP_FUNC(00062A10) {
    using decomp::Arg;
    uint32_t node = 0;
    ctx.eax = decomp::nglListAddCustomNode(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), node);
    ctx.ecx = node ? node : 0x20;
    decomp::ReturnCdecl(ctx);
}

// nglPushScene (kind; cdecl): eax the scene (0 with none)
DECOMP_FUNC(00062FC0) {
    ctx.eax = decomp::nglPushScene(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// nglProjectPointCopy (out, point; cdecl): eax the fourth word, edx out
DECOMP_FUNC(00062DB0) {
    const uint32_t out = decomp::Arg(ctx, 0);
    ctx.eax = decomp::nglProjectPointCopy(out, decomp::Arg(ctx, 1));
    ctx.edx = out;
    decomp::ReturnCdecl(ctx);
}

// nglGetSceneTargetScale (out; cdecl): eax out
DECOMP_FUNC(00073E90) {
    ctx.eax = decomp::nglGetSceneTargetScale(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

namespace {
// a state cache setter (thiscall, the value on the stack, ret 4): changed, ecx the method and edx the value pushed and
// eax the push's; unchanged, a word setter leaves the kept value in eax
void StateCacheSetter(X86Context& ctx, uint32_t off, uint32_t method, bool byte) {
    const uint32_t value = decomp::Arg(ctx, 0);
    uint32_t eax = ctx.eax;
    if (decomp::nglStateCache_Set(ctx.ecx, off, method, value, byte, eax)) {
        ctx.ecx = method;
        ctx.edx = byte ? uint8_t(value) : value;
    } else if (!byte) {
        eax = value;
    }
    ctx.eax = eax;
    ctx.esp += 4 + 4;
}
}  // namespace

// nglStateCache_SetAlphaTestEnable, SetAlphaFunc, SetAlphaRef, SetBlendEnable, SetSrcBlend, SetDestBlend, SetBlendOp
DECOMP_FUNC(00047DC0) { StateCacheSetter(ctx, 0x50, 0x40300, true); }
DECOMP_FUNC(00047DF0) { StateCacheSetter(ctx, 0x54, 0x4033C, false); }
DECOMP_FUNC(00047E20) { StateCacheSetter(ctx, 0x58, 0x40340, false); }
DECOMP_FUNC(00047E50) { StateCacheSetter(ctx, 0x5C, 0x40304, true); }
DECOMP_FUNC(00048FD0) { StateCacheSetter(ctx, 0x60, 0x40344, false); }
DECOMP_FUNC(00049000) { StateCacheSetter(ctx, 0x64, 0x40348, false); }
DECOMP_FUNC(00049030) { StateCacheSetter(ctx, 0x70, 0x40350, false); }

// nglStateCache_SetBlendColor (thiscall, the color on the stack): also kept at 0x003f8454 when it changes; eax
// unchanged when it does not
DECOMP_FUNC(00076050) {
    const uint32_t value = decomp::Arg(ctx, 0);
    uint32_t eax = ctx.eax;
    if (decomp::nglStateCache_Set(ctx.ecx, 0x6C, 0x4034C, value, false, eax)) {
        decomp::title_global<uint32_t>(0x003F8454) = value;
        ctx.ecx = 0x4034C;
        ctx.edx = value;
    }
    ctx.eax = eax;
    ctx.esp += 4 + 4;
}

// nglSetPixelShaderProgramCached (shader; cdecl): eax the program; ecx the one set last when unchanged
DECOMP_FUNC(000760A0) {
    const uint32_t last = decomp::title_global<uint32_t>(0x00903C10);
    const bool same = decomp::at<uint32_t>(decomp::Arg(ctx, 0), 0) == last;
    ctx.eax = decomp::nglSetPixelShaderProgramCached(decomp::Arg(ctx, 0));
    if (same) ctx.ecx = last;
    decomp::ReturnCdecl(ctx);
}

// nglSetVertexShaderCached (shader; cdecl): eax the vertex shader; ecx the declaration when nothing was set
DECOMP_FUNC(000760C0) {
    bool same = false;
    const uint32_t shader = decomp::Arg(ctx, 0);
    ctx.eax = decomp::nglSetVertexShaderCached(shader, same);
    if (same) ctx.ecx = decomp::at<uint32_t>(shader, 4);
    decomp::ReturnCdecl(ctx);
}

// The frame arenas, the dynamic vertex buffer's frame end, the quad batch, index buffer writes
// and the light evaluation.
namespace decomp {
namespace {

// a call that leaves eax, ecx and edx as the callee leaves them (the game's code hands them on); esp put back, so a
// callee that removes its own arguments (stdcall) is called the same way
uint32_t CallLeave(uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

constexpr uint32_t kVertexBufferUnlock = 0x00066960;  // a dynamic vertex buffer's unlock (thiscall; empty here)

}  // namespace

// a bump allocation from one of the renderer's arenas (its next free address kept at `next`): the address rounded
// up to `align` (a power of two), the arena moved past `size` bytes. Returns the address
uint32_t nglArenaAlloc(uint32_t next, uint32_t size, uint32_t align) {
    const uint32_t p = (title_global<uint32_t>(next) + align - 1) & ~(align - 1);
    title_global<uint32_t>(next) = p + size;
    return p;
}

// the dynamic vertex buffer's frame end (ecx the buffer): its counts (+0x20..+0x2c) cleared, its half (+0x30)
// flipped, and the buffer at +0x38 unlocked
void nglDynamicVB_EndFrame(uint32_t vb) {
    at<uint32_t>(vb, 0x24) = 0;
    at<uint32_t>(vb, 0x28) = 0;
    at<uint32_t>(vb, 0x20) = 0;
    at<uint32_t>(vb, 0x2C) = 0;
    at<uint32_t>(vb, 0x30) ^= 1;
    CallReg(&X86Context::ecx, vb + 0x38, kVertexBufferUnlock, {});
}

// room for `count` more quads in the quad batch (used 0x00909f48, room 0x00909f34): with no room the current vertex
// buffer (0x00909f20, by 0x00909f2c) is unlocked, the batch marked full (0x00909f44) and 0 returned; otherwise the
// count is kept (0x00909f30) and the write pointer (0x00909f3c) returned
uint32_t nglQuadBatch_Reserve(uint32_t count) {
    if (int32_t(title_global<uint32_t>(0x00909F48) + count) > title_global<int32_t>(0x00909F34)) {
        const uint32_t vb = title_global<uint32_t>(0x00909F20 + title_global<uint32_t>(0x00909F2C) * 4);
        CallReg(&X86Context::ecx, vb, kVertexBufferUnlock, {});
        title_global<uint32_t>(0x00909F44) = 1;
        return 0;
    }
    title_global<uint32_t>(0x00909F30) = count;
    return title_global<uint32_t>(0x00909F3C);
}

// `size` bytes copied into an index buffer (its memory at +0) at byte offset `offset` / 2, words first, then the
// last bytes (forward, as rep movsd and rep movsb)
void nglIndexBuffer_Write(uint32_t buffer, uint32_t src, uint32_t size, uint32_t offset) {
    uint32_t dst = (offset >> 1) + at<uint32_t>(buffer, 0);
    for (uint32_t i = size >> 2; i; i--, src += 4, dst += 4) at<uint32_t>(dst, 0) = at<uint32_t>(src, 0);
    for (uint32_t i = size & 3; i; i--, src++, dst++) at<uint8_t>(dst, 0) = at<uint8_t>(src, 0);
}

// a light's value at a position (its type at +0x28, data at +0x2c): a point light (type 0) evaluated into `out` by
// nglEvalPointLight (0x6ffc0, cdecl (out, data, position)) and `out` returned; a constant light (type 1) its data;
// any other 0
uint32_t nglEvalLight(uint32_t out, uint32_t light, uint32_t position) {
    const uint32_t type = at<uint32_t>(light, 0x28);
    if (type == 0) {
        CallLeave(0x0006FFC0, {}, {out, at<uint32_t>(light, 0x2C), position});
        return out;
    }
    if (type == 1) return at<uint32_t>(light, 0x2C);
    return 0;
}

}  // namespace decomp

// the arenas' allocations (size, align; cdecl): the scene arena 0x009025a8, the GPU frame arena 0x00903c50, the
// scratch frame arena 0x00903c34. eax the address, ecx the size, edx the arena's new next
static void ArenaAllocWrapper(X86Context& ctx, uint32_t next) {
    const uint32_t size = decomp::Arg(ctx, 0);
    ctx.eax = decomp::nglArenaAlloc(next, size, decomp::Arg(ctx, 1));
    ctx.ecx = size, ctx.edx = ctx.eax + size;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0001B930) { ArenaAllocWrapper(ctx, 0x009025A8); }  // nglAllocSceneMemory
DECOMP_FUNC(00066AD0) { ArenaAllocWrapper(ctx, 0x00903C50); }  // nglAllocFrameGpu
DECOMP_FUNC(00077B30) { ArenaAllocWrapper(ctx, 0x00903C34); }  // nglAllocFrameScratch

// nglDynamicVB_EndFrame (ecx the buffer): eax 0, ecx the buffer + 0x38
DECOMP_FUNC(00066F20) {
    const uint32_t vb = ctx.ecx;
    decomp::nglDynamicVB_EndFrame(vb);
    ctx.eax = 0, ctx.ecx = vb + 0x38;
    decomp::ReturnCdecl(ctx);
}

// nglQuadBatch_Reserve (count; cdecl): eax the write pointer or 0; ecx and edx as each path leaves them
DECOMP_FUNC(0009D200) {
    const uint32_t count = decomp::Arg(ctx, 0);
    const uint32_t used = decomp::title_global<uint32_t>(0x00909F48) + count, room = decomp::title_global<uint32_t>(0x00909F34);
    const uint32_t which = decomp::title_global<uint32_t>(0x00909F2C);
    ctx.eax = decomp::nglQuadBatch_Reserve(count);
    if (int32_t(used) > int32_t(room)) {
        ctx.ecx = decomp::title_global<uint32_t>(0x00909F20 + which * 4), ctx.edx = which;
    } else {
        ctx.ecx = used, ctx.edx = room;
    }
    decomp::ReturnCdecl(ctx);
}

// nglIndexBuffer_Write (ecx the buffer; src, size, offset; ret 0xc): eax the size, ecx 0, edx the buffer's memory
DECOMP_FUNC(0007A420) {
    const uint32_t buffer = ctx.ecx, size = decomp::Arg(ctx, 1);
    decomp::nglIndexBuffer_Write(buffer, decomp::Arg(ctx, 0), size, decomp::Arg(ctx, 2));
    ctx.eax = size, ctx.ecx = 0, ctx.edx = decomp::at<uint32_t>(buffer, 0);
    ctx.esp += 4 + 0xC;
}

// nglEvalLight (out, light, position; cdecl): ecx the light unless a point light was evaluated (then as
// nglEvalPointLight leaves ecx and edx)
DECOMP_FUNC(00070120) {
    const uint32_t light = decomp::Arg(ctx, 1);
    ctx.ecx = light;
    ctx.eax = decomp::nglEvalLight(decomp::Arg(ctx, 0), light, decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// A quad scaled, the mesh builder's bounds, vertex buffers locked and their writers, the skip lists' random levels
// and the frame statistics reset.
namespace decomp {

// a quad's four vertex positions scaled about (cx, cy) by (sx, sy): x = (x - cx) * sx + cx, y likewise
void nglScaleQuadVerts(uint32_t quad, float cx, float cy, float sx, float sy) {
    for (uint32_t i = 0; i < 4; i++) {
        float x = at<float>(quad, i * 0x14) - cx;
        x = x * sx;
        at<float>(quad, i * 0x14) = x + cx;
        float y = at<float>(quad, i * 0x14 + 4) - cy;
        y = y * sy;
        at<float>(quad, i * 0x14 + 4) = y + cy;
    }
}

// the mesh being built's (0x00902920) bounding sphere: its center (four words) at +0x20 and radius at +0x30, and
// the same into each of its sections (+8 the count, +0xc the list of 8-byte entries, the section at +4: center at
// +0x10, radius at +0x20). Returns the count of sections
uint32_t nglMeshBuilder_SetBounds(uint32_t sphere, uint32_t radius) {
    uint32_t mesh = title_global<uint32_t>(0x00902920);
    for (uint32_t i = 0; i < 0x10; i += 4) at<uint32_t>(mesh, 0x20 + i) = at<uint32_t>(sphere, i);
    at<uint32_t>(title_global<uint32_t>(0x00902920), 0x30) = radius;
    uint32_t i = 0;
    for (; i < at<uint32_t>(title_global<uint32_t>(0x00902920), 8); i++) {
        mesh = title_global<uint32_t>(0x00902920);
        const uint32_t section = at<uint32_t>(at<uint32_t>(mesh, 0xC), i * 8 + 4);
        for (uint32_t k = 0; k < 0x10; k += 4) at<uint32_t>(section, 0x10 + k) = at<uint32_t>(sphere, k);
        at<uint32_t>(at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x00902920), 0xC), i * 8 + 4), 0x20) = radius;
    }
    return i;
}

// a vertex buffer (ecx; its D3D buffer at +8) locked (0x3ebb30, stdcall (buffer, 0x20)). Returns the address of
// byte `offset`
uint32_t nglLockVertexBuffer(uint32_t vb, uint32_t offset) {
    return CallLeave(0x003EBB30, {}, {at<uint32_t>(vb, 8), 0x20}) + offset;
}

// a vertex writer (esi) set up on a mesh's section (edi; its vertex data at +4): the data's vertex buffer (+0x44)
// locked first unless its flags (+0x24) have 0x40000 (already memory); the writer's vtable 0x0083273c, its count 0
// and its section. Returns the writer
uint32_t nglVertexWriter_Init(uint32_t writer, uint32_t section) {
    const uint32_t data = at<uint32_t>(section, 4);
    if (!(at<uint32_t>(data, 0x24) & 0x40000)) {
        const uint32_t p = CallLeave(0x00066940, {{&X86Context::ecx, data + 0x44}}, {0, 0});
        t_ctx->ecx = at<uint32_t>(section, 4);
        at<uint32_t>(t_ctx->ecx, 0x44) = p;
    }
    at<uint32_t>(writer, 4) = 0;
    at<uint32_t>(writer, 8) = section;
    at<uint32_t>(writer, 0) = 0x0083273C;
    return writer;
}

// a skip list's random level (its random bits at `bits`, the pairs left in them at `left`): one level more for each
// pair of zero bits taken from the bottom, new bits (rand 0x1efcc0, 7 pairs) when they run out; at most 15
uint32_t nglSkipList_RandomLevel(uint32_t bits, uint32_t left) {
    uint32_t level = 0;
    uint32_t pair;
    do {
        const int32_t v = at<int32_t>(bits, 0);
        pair = uint32_t(v) & 3;
        if (pair == 0) level++;
        at<int32_t>(bits, 0) = v >> 2;
        if (--at<uint32_t>(left, 0) == 0) {
            at<uint32_t>(bits, 0) = CallLeave(0x001EFCC0, {}, {});
            at<uint32_t>(left, 0) = 7;
        }
    } while (pair == 0);
    return int32_t(level) > 0xF ? 0xF : level;
}

// the frame statistics (0x00902b60..0x00902c90) cleared; +4 of them 0xff00
void nglResetFrameStats() {
    title_global<uint32_t>(0x00902B70) = 0;
    title_global<uint32_t>(0x00902C08) = 0;
    title_global<uint32_t>(0x00902BFC) = 0;
    for (uint32_t i = 0; i < 0x80; i += 4) title_global<uint32_t>(0x00902B78 + i) = 0;
    for (uint32_t i = 0; i < 0x80; i += 4) title_global<uint32_t>(0x00902C10 + i) = 0;
    title_global<uint32_t>(0x00902B6C) = 0;
    title_global<uint32_t>(0x00902C04) = 0;
    title_global<uint32_t>(0x00902B74) = 0;
    title_global<uint32_t>(0x00902B60) = 0;
    title_global<uint32_t>(0x00902B68) = 0;
    title_global<uint32_t>(0x00902BF8) = 0;
    title_global<uint32_t>(0x00902C00) = 0;
    title_global<uint32_t>(0x00902C0C) = 0;
    title_global<uint32_t>(0x00902B64) = 0xFF00;
}

}  // namespace decomp

namespace {
void Scalar(X86Xmm& x, uint32_t v) { x.u[0] = v, x.u[1] = x.u[2] = x.u[3] = 0; }
}  // namespace

// nglScaleQuadVerts (quad, cx, cy, sx, sy; cdecl): eax the quad, xmm0 the last y, xmm1 cy, xmm2 sx, xmm3 sy, xmm4 the
// last x
DECOMP_FUNC(0005E040) {
    using decomp::Arg;
    const uint32_t quad = Arg(ctx, 0);
    decomp::nglScaleQuadVerts(quad, decomp::ArgF(ctx, 1), decomp::ArgF(ctx, 2), decomp::ArgF(ctx, 3), decomp::ArgF(ctx, 4));
    ctx.eax = quad;
    Scalar(ctx.xmm[0], decomp::at<uint32_t>(quad, 0x40));
    Scalar(ctx.xmm[1], Arg(ctx, 2));
    Scalar(ctx.xmm[2], Arg(ctx, 3));
    Scalar(ctx.xmm[3], Arg(ctx, 4));
    Scalar(ctx.xmm[4], decomp::at<uint32_t>(quad, 0x3C));
    decomp::ReturnCdecl(ctx);
}

// nglMeshBuilder_SetBounds (sphere, radius; cdecl): eax the sections' count, ecx the mesh, edx the sphere, xmm0 the
// radius
DECOMP_FUNC(00066A40) {
    const uint32_t sphere = decomp::Arg(ctx, 0), radius = decomp::Arg(ctx, 1);
    ctx.eax = decomp::nglMeshBuilder_SetBounds(sphere, radius);
    ctx.ecx = decomp::title_global<uint32_t>(0x00902920), ctx.edx = sphere;
    Scalar(ctx.xmm[0], radius);
    decomp::ReturnCdecl(ctx);
}

// nglLockVertexBuffer (ecx the buffer; offset, flags; ret 8): ecx and edx as the lock leaves them
DECOMP_FUNC(00066940) {
    ctx.eax = decomp::nglLockVertexBuffer(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 8;
}

// nglVertexWriter_Init (esi the writer, edi the section): eax the writer
DECOMP_FUNC(0001F0B0) {
    ctx.eax = decomp::nglVertexWriter_Init(ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// nglSkipList_RandomLevel (ecx the list: bits +0, pairs left +4): eax the level
DECOMP_FUNC(00064040) {
    ctx.eax = decomp::nglSkipList_RandomLevel(ctx.ecx, ctx.ecx + 4);
    decomp::ReturnCdecl(ctx);
}

// nglResetFrameStats: eax, ecx and edx 0
DECOMP_FUNC(0006BAD0) {
    decomp::nglResetFrameStats();
    ctx.eax = ctx.ecx = ctx.edx = 0;
    decomp::ReturnCdecl(ctx);
}

// Meshes found, render targets added to the scene, the vblank mode, video modes filled in and copied, and a mesh
// section's and a material's pointers relocated.
namespace decomp {

// a mesh by name, from the mesh manager (0x00902a80, vtable +8)
uint32_t nglFindMesh(uint32_t name) {
    const uint32_t manager = title_global<uint32_t>(0x00902A80);
    const uint32_t vtable = at<uint32_t>(manager, 0);
    return CallRegs(at<uint32_t>(vtable, 8), {{&X86Context::ecx, manager}, {&X86Context::eax, vtable}, {&X86Context::edx, name}}, {name});
}

// a render target texture (one of type 0x10 stands for the texture at its +0x4c) pushed on the current scene's list
// (+0, nodes of {texture, next} from the scene arena 0x009025a8), when its flags (+4) have bit 0x400. Returns the
// node, 0 when there is none
uint32_t nglSceneAddRenderTarget(uint32_t texture) {
    const uint32_t flags = at<uint32_t>(texture, 4);
    if (!(flags & 0x400)) return 0;
    if ((flags & 0xFF) == 0x10) texture = at<uint32_t>(texture, 0x4C);
    const uint32_t node = (title_global<uint32_t>(0x009025A8) + 0xF) & ~0xFu;
    title_global<uint32_t>(0x009025A8) = node + 8;
    if (!node) return 0;
    at<uint32_t>(node, 0) = texture;
    at<uint32_t>(node, 4) = at<uint32_t>(title_global<uint32_t>(kScene), 0);
    at<uint32_t>(title_global<uint32_t>(kScene), 0) = node;
    return node;
}

// the vblank mode (0 .. 4): the interval (0x008a2cb0: 0, 1, 2, 1, 2) and whether to wait for it (0x00902878: 0, 0,
// 0, 1, 1); any other mode is ignored
void nglSetVBlankMode(uint32_t mode) {
    static const uint32_t interval[5] = {0, 1, 2, 1, 2};
    if (mode > 4) return;
    title_global<uint32_t>(0x008A2CB0) = interval[mode];
    title_global<uint32_t>(0x00902878) = mode >= 3 ? 1 : 0;
}

// a mesh of a mesh file by its 32-byte key: the file's mesh list (+0x13c, each node's key at its +0, the next at
// +0xc) searched. Returns the node, 0 when none matches
uint32_t nglMeshFileFindMesh(uint32_t key, uint32_t file) {
    for (uint32_t node = at<uint32_t>(file, 0x13C); node; node = at<uint32_t>(node, 0xC)) {
        const uint32_t k = at<uint32_t>(node, 0);
        uint32_t i = 0;
        while (i < 8 && at<uint32_t>(k, i * 4) == at<uint32_t>(key, i * 4)) i++;
        if (i == 8) return node;
    }
    return 0;
}

// a video mode (0x3c bytes: words at +0, +4, +0xc .. +0x2c, +0x34, +0x38, bytes at +8 .. +0xb and +0x30) copied
// field by field
void nglVideoMode_Copy(uint32_t dst, uint32_t src) {
    for (uint32_t off : {0u, 4u}) at<uint32_t>(dst, off) = at<uint32_t>(src, off);
    for (uint32_t off = 8; off < 0xC; off++) at<uint8_t>(dst, off) = at<uint8_t>(src, off);
    for (uint32_t off = 0xC; off < 0x30; off += 4) at<uint32_t>(dst, off) = at<uint32_t>(src, off);
    at<uint8_t>(dst, 0x30) = at<uint8_t>(src, 0x30);
    at<uint32_t>(dst, 0x34) = at<uint32_t>(src, 0x34);
    at<uint32_t>(dst, 0x38) = at<uint32_t>(src, 0x38);
}

// a video mode filled in from its 14 arguments: words a0 a1 at +0 and +4, bytes a2 a3 a4 at +8 .. +0xa and 0 at +0xb,
// words a5 .. a13 at +0xc .. +0x2c, 0 at +0x30 and 1.0 (0x0083eb20) at +0x34 and +0x38
void nglVideoMode_Init(uint32_t mode, const uint32_t a[14]) {
    for (uint32_t off = 0xC; off < 0x2C; off += 4) at<uint32_t>(mode, off) = 0;
    at<uint32_t>(mode, 0) = a[0];
    at<uint32_t>(mode, 4) = a[1];
    at<uint8_t>(mode, 8) = uint8_t(a[2]);
    at<uint8_t>(mode, 9) = uint8_t(a[3]);
    at<uint8_t>(mode, 0xA) = uint8_t(a[4]);
    at<uint8_t>(mode, 0xB) = 0;
    for (uint32_t i = 5; i < 14; i++) at<uint32_t>(mode, 0xC + (i - 5) * 4) = a[i];
    at<uint8_t>(mode, 0x30) = 0;
    at<float>(mode, 0x34) = g(0x0083EB20);
    at<float>(mode, 0x38) = g(0x0083EB20);
}

// a mesh section's pointers moved from one base to another (each field not 0 gets new - old added: +0xc, +0x44,
// +0x30, +0x38, +4, +0x5c, and the word +0x5c points at). Returns the delta
uint32_t nglRelocateMeshSection(uint32_t new_base, uint32_t old_base, uint32_t section) {
    const uint32_t delta = new_base - old_base;
    for (uint32_t off : {0xCu, 0x44u, 0x30u, 0x38u, 4u, 0x5Cu}) {
        if (at<uint32_t>(section, off)) at<uint32_t>(section, off) += delta;
    }
    const uint32_t p = at<uint32_t>(section, 0x5C);
    if (p && at<uint32_t>(p, 0)) at<uint32_t>(p, 0) += delta;
    return delta;
}

// a material's two texture pointers (+0x18, +0x20) moved by a delta, each when not 0
void nglMaterial_Relocate2(uint32_t material, uint32_t delta) {
    if (at<uint32_t>(material, 0x18)) at<uint32_t>(material, 0x18) += delta;
    if (at<uint32_t>(material, 0x20)) at<uint32_t>(material, 0x20) += delta;
}

}  // namespace decomp

// nglFindMesh (name; cdecl): eax the mesh
DECOMP_FUNC(00067450) {
    ctx.eax = decomp::nglFindMesh(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// nglSceneAddRenderTarget (texture; cdecl): eax the flags when the texture is no render target, else the node; ecx
// the texture, or the scene when one was added; edx 8 when the arena gave 0, the old head when one was added
DECOMP_FUNC(0005E3F0) {
    const uint32_t arg = decomp::Arg(ctx, 0), flags = decomp::at<uint32_t>(arg, 4);
    const uint32_t texture = (flags & 0xFF) == 0x10 ? decomp::at<uint32_t>(arg, 0x4C) : arg;
    const uint32_t head = decomp::at<uint32_t>(decomp::title_global<uint32_t>(0x0090259C), 0);
    const uint32_t node = decomp::nglSceneAddRenderTarget(arg);
    if (!(flags & 0x400)) {
        ctx.eax = flags, ctx.ecx = arg;
    } else if (!node) {
        ctx.eax = 0, ctx.ecx = texture, ctx.edx = 8;
    } else {
        ctx.eax = node, ctx.ecx = decomp::title_global<uint32_t>(0x0090259C), ctx.edx = head;
    }
    decomp::ReturnCdecl(ctx);
}

// nglSetVBlankMode (mode; cdecl): eax the mode, 1 for mode 3
DECOMP_FUNC(000645C0) {
    const uint32_t mode = decomp::Arg(ctx, 0);
    decomp::nglSetVBlankMode(mode);
    ctx.eax = mode == 3 ? 1 : mode;
    decomp::ReturnCdecl(ctx);
}

// nglMeshFileFindMesh (key, file; cdecl): eax the node or 0
DECOMP_FUNC(00067510) {
    ctx.eax = decomp::nglMeshFileFindMesh(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// nglVideoMode_Copy (ecx the destination; source; ret 4): eax the destination, ecx the source's +0x38, edx its +0x34
DECOMP_FUNC(00065420) {
    const uint32_t dst = ctx.ecx, src = decomp::Arg(ctx, 0);
    decomp::nglVideoMode_Copy(dst, src);
    ctx.eax = dst, ctx.ecx = decomp::at<uint32_t>(src, 0x38), ctx.edx = decomp::at<uint32_t>(src, 0x34);
    ctx.esp += 4 + 4;
}

// nglVideoMode_Init (ecx the mode; 14 arguments; ret 0x38): eax the mode, ecx 0, edx the last argument, xmm0 1.0
DECOMP_FUNC(00065380) {
    uint32_t a[14];
    for (uint32_t i = 0; i < 14; i++) a[i] = decomp::Arg(ctx, i);
    const uint32_t mode = ctx.ecx;
    decomp::nglVideoMode_Init(mode, a);
    ctx.eax = mode, ctx.ecx = 0, ctx.edx = a[13];
    ctx.xmm[0].u[0] = decomp::title_global<uint32_t>(0x0083EB20), ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.esp += 4 + 0x38;
}

// nglRelocateMeshSection (new base, old base, section; cdecl): eax the section's +0x5c, ecx the delta, edx the last
// field read
DECOMP_FUNC(0007A450) {
    const uint32_t section = decomp::Arg(ctx, 2);
    ctx.ecx = decomp::nglRelocateMeshSection(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), section);
    ctx.eax = decomp::at<uint32_t>(section, 0x5C);
    ctx.edx = ctx.eax ? decomp::at<uint32_t>(ctx.eax, 0) : decomp::at<uint32_t>(section, 0x5C);
    decomp::ReturnCdecl(ctx);
}

// nglMaterial_Relocate2 (material, delta; ret 8): eax the material, ecx its +0x20, edx the delta
DECOMP_FUNC(0004D0B0) {
    const uint32_t material = decomp::Arg(ctx, 0), delta = decomp::Arg(ctx, 1);
    decomp::nglMaterial_Relocate2(material, delta);
    ctx.eax = material, ctx.ecx = decomp::at<uint32_t>(material, 0x20), ctx.edx = delta;
    ctx.esp += 4 + 8;
}

// The render lists' sorts: the C++ library's introsort (heaps, median of three, insertion sort, rotate and the
// partition) over arrays of {node, key} pairs (8 bytes). The opaque list sorts its unsigned keys (+4) ascending; the
// translucent list its float keys (+4) descending, equal (or unordered) keys by node (+0) ascending. Positions in
// the heap functions are element indexes, the others take element addresses.
namespace decomp {
namespace {

// a pair's node and key
uint32_t PairNode(uint32_t p) { return at<uint32_t>(p, 0); }
uint32_t PairKey(uint32_t p) { return at<uint32_t>(p, 4); }

// whether pair a goes before pair b (a node and key given directly for a value held apart)
bool OpaqueLess(uint32_t, uint32_t a_key, uint32_t, uint32_t b_key) { return a_key < b_key; }
bool TranslucentLess(uint32_t a_node, uint32_t a_key, uint32_t b_node, uint32_t b_key) {
    const float a = std::bit_cast<float>(a_key), b = std::bit_cast<float>(b_key);
    if (a > b) return true;
    if (b > a) return false;
    return a_node < b_node;
}
using PairLess = bool (*)(uint32_t, uint32_t, uint32_t, uint32_t);
bool Less(PairLess less, uint32_t a, uint32_t b) { return less(PairNode(a), PairKey(a), PairNode(b), PairKey(b)); }

// pair `to` set from pair `from`, and two pairs swapped (node, then key)
void CopyPair(uint32_t to, uint32_t from) {
    at<uint32_t>(to, 0) = at<uint32_t>(from, 0);
    at<uint32_t>(to, 4) = at<uint32_t>(from, 4);
}
void SwapPair(uint32_t a, uint32_t b) {
    for (uint32_t off : {0u, 4u}) {
        const uint32_t t = at<uint32_t>(a, off);
        at<uint32_t>(a, off) = at<uint32_t>(b, off);
        at<uint32_t>(b, off) = t;
    }
}

uint32_t Elem(uint32_t first, int32_t i) { return first + uint32_t(i) * 8; }
int32_t Count(uint32_t first, uint32_t last) { return int32_t(last - first) >> 3; }

// std::_Push_heap: the value moved up from `hole` while its parent goes after it, no higher than `top`
void PushHeap(PairLess less, uint32_t first, int32_t hole, int32_t top, uint32_t node, uint32_t key) {
    for (int32_t parent = (hole - 1) / 2; top < hole && less(PairNode(Elem(first, parent)), PairKey(Elem(first, parent)), node, key);
         parent = (hole - 1) / 2) {
        CopyPair(Elem(first, hole), Elem(first, parent));
        hole = parent;
    }
    at<uint32_t>(Elem(first, hole), 0) = node;
    at<uint32_t>(Elem(first, hole), 4) = key;
}

// std::_Adjust_heap: the hole moved down to a leaf along the larger children, then the value pushed up from it
void AdjustHeap(PairLess less, uint32_t first, int32_t hole, int32_t len, uint32_t node, uint32_t key) {
    const int32_t top = hole;
    int32_t child = Wrap(uint32_t(hole) * 2 + 2);
    for (; child < len; child = Wrap(uint32_t(child) * 2 + 2)) {
        if (Less(less, Elem(first, child), Elem(first, child - 1))) child--;
        CopyPair(Elem(first, hole), Elem(first, child));
        hole = child;
    }
    if (child == len) {
        CopyPair(Elem(first, hole), Elem(first, len - 1));
        hole = len - 1;
    }
    PushHeap(less, first, hole, top, node, key);
}

// std::make_heap
void MakeHeap(PairLess less, uint32_t first, uint32_t last) {
    const int32_t n = Count(first, last);
    for (int32_t parent = n / 2; parent > 0;) {
        parent--;
        AdjustHeap(less, first, parent, n, PairNode(Elem(first, parent)), PairKey(Elem(first, parent)));
    }
}

// std::sort_heap
void SortHeap(PairLess less, uint32_t first, uint32_t last) {
    for (int32_t bytes = int32_t(last - first); (bytes >> 3) > 1; bytes -= 8) {
        const uint32_t end = first + uint32_t(bytes) - 8;
        const uint32_t node = PairNode(end), key = PairKey(end);
        CopyPair(end, first);
        AdjustHeap(less, first, 0, (bytes - 8) >> 3, node, key);
    }
}

// std::_Med3: the three pairs put in order
void Med3(PairLess less, uint32_t a, uint32_t b, uint32_t c) {
    if (Less(less, b, a)) SwapPair(a, b);
    if (Less(less, c, b)) SwapPair(b, c);
    if (Less(less, b, a)) SwapPair(a, b);
}

// std::_Median: the median of three, of nine (Tukey's ninther) past 40 elements. `slots` are the caller's argument
// words (first, last) the game's code reuses: first + step and last - step are left in them
void Median(PairLess less, uint32_t first, uint32_t mid, uint32_t last, uint32_t slots) {
    const int32_t n = Count(first, last);
    if (n <= 40) {
        Med3(less, first, mid, last);
        return;
    }
    const uint32_t step = uint32_t((n + 1) / 8) * 8;
    if (slots) at<uint32_t>(slots, 0) = first + step;
    Med3(less, first, first + step, first + step * 2);
    Med3(less, mid - step, mid, mid + step);
    if (slots) at<uint32_t>(slots, 8) = last - step;
    Med3(less, last - step * 2, last - step, last);
    Med3(less, first + step, mid, last - step);
}

}  // namespace

// std::_Rotate over the pairs [first, last) so that mid comes first, by cycles (gcd of the length and the shift).
// `slot` is the caller's argument word (mid) the game's code counts the cycles down in: 0 when cycles were run
void std_Rotate_NodeKeys(uint32_t first, uint32_t mid, uint32_t last, uint32_t slot) {
    const int32_t shift = Count(first, mid), count = Count(first, last);
    int32_t cycles = count;
    for (int32_t a = count, b = shift; b != 0;) {
        const int32_t r = a % b;
        a = b, b = r;
        cycles = a;
    }
    if (cycles >= count || cycles <= 0) return;
    uint32_t hole = Elem(first, cycles);
    for (; cycles != 0; cycles--, hole -= 8) {
        if (slot) at<uint32_t>(slot, 0) = uint32_t(cycles);
        const uint32_t node = PairNode(hole), key = PairKey(hole);
        uint32_t to = hole;
        uint32_t from = hole + uint32_t(shift) * 8;
        if (from == last) from = first;
        while (from != hole) {
            CopyPair(to, from);
            to = from;
            const int32_t left = Count(from, last);
            from = shift < left ? from + uint32_t(shift) * 8 : Elem(first, shift - left);
        }
        at<uint32_t>(to, 4) = key;
        at<uint32_t>(to, 0) = node;
    }
    if (slot) at<uint32_t>(slot, 0) = 0;
}

namespace {

// std::_Insertion_sort: each pair rotated into place behind the ones before it
void InsertionSort(PairLess less, uint32_t first, uint32_t last) {
    if (first == last) return;
    for (uint32_t i = first + 8; i != last; i += 8) {
        if (Less(less, i, first)) {
            std_Rotate_NodeKeys(first, i, i + 8, 0);
            continue;
        }
        uint32_t to = i;
        for (uint32_t prev = i - 8; Less(less, i, prev); prev -= 8) to = prev;
        if (to != i) std_Rotate_NodeKeys(to, i, i + 8, 0);
    }
}

// whether neither pair goes before the other
bool Equiv(PairLess less, uint32_t a, uint32_t b) { return !Less(less, a, b) && !Less(less, b, a); }

// std::_Unguarded_partition: the pairs around a median split into those before, equal to and after it. Returns the
// equal range's first and last pairs. The translucent build (`unrolled`) scans the run equal to the median upward
// four pairs at a time while four are left (its end compared signed), then one at a time
void UnguardedPartition(PairLess less, bool unrolled, uint32_t first, uint32_t last, uint32_t& out_first,
                        uint32_t& out_last) {
    const uint32_t mid = Elem(first, Count(first, last) / 2);
    Median(less, first, mid, last - 8, 0);
    uint32_t pfirst = mid, plast = mid + 8;
    while (first < pfirst && Equiv(less, pfirst - 8, pfirst)) pfirst -= 8;
    bool scanned = false;
    if (unrolled && int32_t(last - plast + 7) / 8 >= 4) {
        do {
            uint32_t k = 0;
            while (k < 4 && Equiv(less, plast + k * 8, pfirst)) k++;
            if (k < 4) {
                plast += k * 8;
                scanned = true;
                break;
            }
            plast += 32;
        } while (int32_t(plast) < int32_t(last - 24));
    }
    if (!scanned)
        while (plast < last && Equiv(less, plast, pfirst)) plast += 8;
    uint32_t gfirst = plast, glast = pfirst;
    for (;;) {
        for (; gfirst < last; gfirst += 8) {
            if (Less(less, pfirst, gfirst)) continue;
            if (Less(less, gfirst, pfirst)) break;
            SwapPair(plast, gfirst);
            plast += 8;
        }
        for (; first < glast; glast -= 8) {
            if (Less(less, glast - 8, pfirst)) continue;
            if (Less(less, pfirst, glast - 8)) break;
            pfirst -= 8;
            SwapPair(pfirst, glast - 8);
        }
        if (glast == first && gfirst == last) break;
        if (glast == first) {
            if (plast != gfirst) SwapPair(pfirst, plast);
            plast += 8;
            SwapPair(pfirst, gfirst);
            pfirst += 8;
            gfirst += 8;
        } else if (gfirst == last) {
            glast -= 8;
            pfirst -= 8;
            if (glast != pfirst) SwapPair(glast, pfirst);
            plast -= 8;
            SwapPair(pfirst, plast);
        } else {
            glast -= 8;
            SwapPair(gfirst, glast);
            gfirst += 8;
        }
    }
    out_first = pfirst, out_last = plast;
}

// std::_Sort: partitions while more than 32 pairs are left and the depth budget lasts (the smaller side by
// recursion), a heap sort when it runs out, an insertion sort at the end
void SortNodes(bool opaque, uint32_t first, uint32_t last, int32_t ideal, uint32_t pred) {
    const PairLess less = opaque ? OpaqueLess : TranslucentLess;
    int32_t n = Count(first, last);
    for (; n > 32; n = Count(first, last)) {
        if (ideal <= 0) {
            if (int32_t((last - first) & ~7u) > 8) MakeHeap(less, first, last);
            SortHeap(less, first, last);
            return;
        }
        uint32_t pf, pl;
        UnguardedPartition(less, !opaque, first, last, pf, pl);
        ideal = ideal / 2 + (ideal / 2) / 2;
        if (int32_t((pf - first) & ~7u) < int32_t((last - pl) & ~7u)) {
            SortNodes(opaque, first, pf, ideal, pred);
            first = pl;
        } else {
            SortNodes(opaque, pl, last, ideal, pred);
            last = pf;
        }
    }
    if (n > 1) InsertionSort(less, first, last);
}

}  // namespace
}  // namespace decomp

namespace {
using decomp::Arg;

// std::_Push_heap / std::_Adjust_heap (first, hole, top or length, node, key, pred; cdecl)
void PushHeapWrapper(X86Context& ctx, decomp::PairLess less) {
    decomp::PushHeap(less, Arg(ctx, 0), int32_t(Arg(ctx, 1)), int32_t(Arg(ctx, 2)), Arg(ctx, 3), Arg(ctx, 4));
    decomp::ReturnCdecl(ctx);
}
void AdjustHeapWrapper(X86Context& ctx, decomp::PairLess less) {
    decomp::AdjustHeap(less, Arg(ctx, 0), int32_t(Arg(ctx, 1)), int32_t(Arg(ctx, 2)), Arg(ctx, 3), Arg(ctx, 4));
    decomp::ReturnCdecl(ctx);
}
// std::make_heap / std::sort_heap / std::_Insertion_sort (first, last, pred; cdecl)
void MakeHeapWrapper(X86Context& ctx, decomp::PairLess less) {
    decomp::MakeHeap(less, Arg(ctx, 0), Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}
void SortHeapWrapper(X86Context& ctx, decomp::PairLess less) {
    decomp::SortHeap(less, Arg(ctx, 0), Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}
void InsertionSortWrapper(X86Context& ctx, decomp::PairLess less) {
    decomp::InsertionSort(less, Arg(ctx, 0), Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}
// std::_Med3 (a, b, c, pred; cdecl)
void Med3Wrapper(X86Context& ctx, decomp::PairLess less) {
    decomp::Med3(less, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}
// std::_Median (first, mid, last, pred; cdecl): its first and last argument words reused
void MedianWrapper(X86Context& ctx, decomp::PairLess less) {
    decomp::Median(less, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}
// the introsort's loop (first, last, ideal, pred; cdecl)
void SortWrapper(X86Context& ctx, bool opaque) {
    decomp::SortNodes(opaque, Arg(ctx, 0), Arg(ctx, 1), int32_t(Arg(ctx, 2)), Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}
}  // namespace

DECOMP_FUNC(000744F0) { PushHeapWrapper(ctx, decomp::OpaqueLess); }          // std_PushHeap_OpaqueNodes
DECOMP_FUNC(00074600) { PushHeapWrapper(ctx, decomp::TranslucentLess); }     // std_PushHeap_TranslucentNodes
DECOMP_FUNC(00074670) { AdjustHeapWrapper(ctx, decomp::OpaqueLess); }        // std_AdjustHeap_OpaqueNodes
DECOMP_FUNC(000746F0) { AdjustHeapWrapper(ctx, decomp::TranslucentLess); }   // std_AdjustHeap_TranslucentNodes
DECOMP_FUNC(00074790) { MakeHeapWrapper(ctx, decomp::OpaqueLess); }          // std_MakeHeap_OpaqueNodes
DECOMP_FUNC(000747E0) { MakeHeapWrapper(ctx, decomp::TranslucentLess); }     // std_MakeHeap_TranslucentNodes
DECOMP_FUNC(00074A90) { SortHeapWrapper(ctx, decomp::OpaqueLess); }          // std_SortHeap_OpaqueNodes
DECOMP_FUNC(00074AF0) { SortHeapWrapper(ctx, decomp::TranslucentLess); }     // std_SortHeap_TranslucentNodes
DECOMP_FUNC(00074970) { Med3Wrapper(ctx, decomp::OpaqueLess); }              // std_Med3_OpaqueNodes
DECOMP_FUNC(000749E0) { Med3Wrapper(ctx, decomp::TranslucentLess); }         // std_Med3_TranslucentNodes
DECOMP_FUNC(00074B50) { MedianWrapper(ctx, decomp::OpaqueLess); }            // std_Median_OpaqueNodes
DECOMP_FUNC(00074BF0) { MedianWrapper(ctx, decomp::TranslucentLess); }       // std_Median_TranslucentNodes
DECOMP_FUNC(00074830) { InsertionSortWrapper(ctx, decomp::OpaqueLess); }     // std_InsertionSort_OpaqueNodes
DECOMP_FUNC(000748B0) { InsertionSortWrapper(ctx, decomp::TranslucentLess); }  // std_InsertionSort_TranslucentNodes
DECOMP_FUNC(00075280) { SortWrapper(ctx, true); }                            // nglSortOpaqueNodes_r
DECOMP_FUNC(00075370) { SortWrapper(ctx, false); }                           // nglSortTranslucentNodes_r

// std_Rotate_NodeKeys (first, mid, last, pred, 0; cdecl): its mid argument word counts the cycles down
DECOMP_FUNC(00074540) {
    decomp::std_Rotate_NodeKeys(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.esp + 8);
    decomp::ReturnCdecl(ctx);
}

// std_UnguardedPartition_OpaqueNodes / _TranslucentNodes (pair out, first, last, pred; cdecl): eax the pair out
namespace {
void PartitionWrapper(X86Context& ctx, bool opaque) {
    uint32_t pf = 0, pl = 0;
    decomp::UnguardedPartition(opaque ? decomp::OpaqueLess : decomp::TranslucentLess, !opaque, Arg(ctx, 1), Arg(ctx, 2),
                               pf, pl);
    const uint32_t out = Arg(ctx, 0);
    decomp::at<uint32_t>(out, 4) = pl;
    decomp::at<uint32_t>(out, 0) = pf;
    ctx.eax = out;
    decomp::ReturnCdecl(ctx);
}
}  // namespace
DECOMP_FUNC(00074C90) { PartitionWrapper(ctx, true); }   // std_UnguardedPartition_OpaqueNodes
DECOMP_FUNC(00074E50) { PartitionWrapper(ctx, false); }  // std_UnguardedPartition_TranslucentNodes

// A point light evaluated at a position, the first object light, and a poly builder's vertex.
namespace decomp {
namespace {

void Vec4(X86Xmm& x, float a, float b, float c, float d) { x.f[0] = a, x.f[1] = b, x.f[2] = c, x.f[3] = d; }
void Splat(X86Xmm& x, float v) { Vec4(x, v, v, v, v); }

// the light toward a position too close to measure (closer than 0x0083f02c): straight up ({0, 1, 0, 0} by
// 0x007beb80 times the 1.0 of 0x007beb50); xmm0 and xmm1 as the game's code leaves them
void UpVector(X86Context& ctx, uint32_t out) {
    const float one = g(0x007BEB50);
    Vec4(ctx.xmm[1], one, one, one, one);
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].f[i] = title_global<float>(0x007BEB80 + i * 4) * one;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, i * 4) = ctx.xmm[0].u[i];
}

}  // namespace

// a point light (data: its position +0, colour +0x10, near +0x20 and far +0x24 distances) at a position: `out` +0
// the unit direction from the light (xyzw, by rsqrtss and one Newton step), +0x10 the colour scaled by the falloff
// 1 - (distance - near) / (far - near) clamped to 0 .. 1. Returns whether the falloff was above 0 (a position at
// the light: its colour unscaled, the direction up, and false). The registers are left as the game's code leaves them
bool nglEvalPointLight(X86Context& ctx, uint32_t out, uint32_t data, uint32_t pos) {
    float diff[4], sq[4];
    for (uint32_t i = 0; i < 4; i++) {
        diff[i] = at<float>(pos, i * 4) - at<float>(data, i * 4);
        sq[i] = diff[i] * diff[i];
    }
    float d = sq[0] + sq[1];
    d = d + sq[2];
    Vec4(ctx.xmm[2], diff[0], diff[1], diff[2], diff[3]);
    Splat(ctx.xmm[3], sq[1]);
    if (g(0x0083F02C) > d) {
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, 0x10 + i * 4) = at<uint32_t>(data, 0x10 + i * 4);
        UpVector(ctx, out);
        ctx.ecx = at<uint32_t>(data, 0x1C), ctx.edx = out + 0x10;
        ctx.eax = out & ~0xFFu;
        return false;
    }
    const float three = g(0x007BEB00), half = g(0x007BEB10);
    const float r = 1.0f / std::sqrt(d);
    float rrd = r * r;
    rrd = rrd * d;
    const float n = three - rrd;
    const float nr = n * r;
    const float inv = nr * half;
    const float dist = d * inv;
    float t = dist - at<float>(data, 0x20);
    const float range = at<float>(data, 0x24) - at<float>(data, 0x20);
    t = t / range;
    float v = g(0x0083EB20) - t;
    bool lit = true;
    if (0.0f > v) v = 0.0f, lit = false;
    else if (v > g(0x0083EB20)) v = g(0x0083EB20);
    float color[4];
    for (uint32_t i = 0; i < 4; i++) color[i] = at<float>(data, 0x10 + i * 4) * v;
    for (uint32_t i = 0; i < 4; i++) at<float>(out, 0x10 + i * 4) = color[i];
    for (uint32_t i = 0; i < 4; i++) at<float>(out, i * 4) = diff[i] * inv;
    Splat(ctx.xmm[0], inv);
    Vec4(ctx.xmm[1], inv, three, three, three);
    Vec4(ctx.xmm[2], diff[0] * inv, diff[1] * inv, diff[2] * inv, diff[3] * inv);
    Vec4(ctx.xmm[3], color[0], color[1], color[2], color[3]);
    Vec4(ctx.xmm[4], 0.0f, 0.0f, 0.0f, 0.0f);
    Vec4(ctx.xmm[5], n, three, three, three);
    ctx.ecx = out, ctx.edx = out + 0x10;
    ctx.eax = (pos & ~0xFFu) | (lit ? 1 : 0);
    return lit;
}

// the first light of the object light list (0x00902e44, its first light at +0x20, the list itself when empty) at a
// position, as nglEvalLight: an empty list gives the default ambient (0x007beb20) from straight up. Returns `out`, a
// constant light's data, or 0
uint32_t nglEvalFirstObjectLight(X86Context& ctx, uint32_t out, uint32_t pos) {
    const uint32_t list = title_global<uint32_t>(0x00902E44);
    const uint32_t light = at<uint32_t>(list, 0x20);
    if (light == list) {
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, 0x10 + i * 4) = title_global<uint32_t>(0x007BEB20 + i * 4);
        UpVector(ctx, out);
        ctx.ecx = out + 0x10, ctx.edx = title_global<uint32_t>(0x007BEB2C);
        return out;
    }
    const uint32_t type = at<uint32_t>(light, 0x28);
    if (type == 0) {
        CallLeave(0x0006FFC0, {}, {out, at<uint32_t>(light, 0x2C), pos});
        return out;
    }
    ctx.ecx = type - 1;
    return type == 1 ? at<uint32_t>(light, 0x2C) : 0;
}

// a poly builder's current vertex (the builder's +4 points at an object whose +4 is the mesh: vertices of 0x18 bytes
// at its +0x54 plus +0x44, the builder's +8 the index): x, y, z at +0, +4, +8, the colour at +0x14, u, v at +0xc and
// +0x10 (the address worked out again before each group, as the game's code does). Returns the vertex
uint32_t nglPolyBuilder_SetVertex(uint32_t builder, float x, float y, float z, uint32_t color, float u, float v) {
    auto vertex = [&] {
        const uint32_t mesh = at<uint32_t>(at<uint32_t>(builder, 4), 4);
        return at<uint32_t>(mesh, 0x54) + at<uint32_t>(builder, 8) * 0x18 + at<uint32_t>(mesh, 0x44);
    };
    uint32_t p = vertex();
    at<float>(p, 0) = x;
    at<float>(p, 4) = y;
    at<float>(p, 8) = z;
    p = vertex();
    at<uint32_t>(p, 0x14) = color;
    p = vertex();
    at<float>(p, 0xC) = u;
    at<float>(p, 0x10) = v;
    return p;
}

}  // namespace decomp

// nglEvalPointLight (out, data, position; cdecl): al whether lit (eax's other bits the position's, or out's at the
// light), ecx, edx and xmm0 .. xmm5 as the game's code leaves them
DECOMP_FUNC(0006FFC0) {
    decomp::nglEvalPointLight(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// nglEvalFirstObjectLight (out, position; cdecl): eax the result
DECOMP_FUNC(00070160) {
    ctx.eax = decomp::nglEvalFirstObjectLight(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// nglPolyBuilder_SetVertex (eax the builder, xmm0 x; y, z, colour, u, v; ret 0x14): eax the vertex, ecx the mesh,
// edx the index times 3, xmm0 v
DECOMP_FUNC(000295D0) {
    using decomp::Arg;
    const uint32_t builder = ctx.eax;
    ctx.eax = decomp::nglPolyBuilder_SetVertex(builder, ctx.xmm[0].f[0], decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1), Arg(ctx, 2),
                                               decomp::ArgF(ctx, 3), decomp::ArgF(ctx, 4));
    ctx.ecx = decomp::at<uint32_t>(decomp::at<uint32_t>(builder, 4), 4);
    ctx.edx = decomp::at<uint32_t>(builder, 8) * 3;
    ctx.xmm[0].u[0] = Arg(ctx, 4), ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.esp += 4 + 0x14;
}

// The shader constant table filled in, and a render target's sample scale.
namespace decomp {

// the shader constant table (0x00903c9c ..): each entry the address or the first word of one of the game's shader
// constant blocks (0x008a3xxx ..), a few 0
void nglInitShaderConstantTable() {
    static const uint32_t copies[][2] = {
        {0x00903C9C, 0x008A362C}, {0x00903CD0, 0x008A36AC}, {0x00903CA8, 0x008A3664}, {0x00903CBC, 0x008A3714},
        {0x00903CE8, 0x008A3C14}, {0x00903CF0, 0x008A3C18}, {0x00903CF8, 0x008A3C1C}, {0x00903D00, 0x008A3C20},
        {0x00903CC4, 0x008A3D18}, {0x00903CB4, 0x008A3E10}, {0x00903D08, 0x008A3F08}, {0x00903CD8, 0x008A45B8},
        {0x00903CDC, 0x008A45BC}, {0x00903CE0, 0x008A45C0}, {0x00903CE4, 0x008A45C4}, {0x00903CB0, 0x008A4000},
        {0x00903CB8, 0x008A40F8}, {0x00903CA4, 0x008A41F0},
    };
    for (const auto& c : copies) title_global<uint32_t>(c[0]) = title_global<uint32_t>(c[1]);
    title_global<uint32_t>(0x00903CD4) = 0x008A33A0;
    title_global<uint32_t>(0x00903CAC) = 0x008A33A0;
    title_global<uint32_t>(0x00903CA0) = 0x008A32A0;
    title_global<uint32_t>(0x00903CC0) = 0x008A31A0;
    for (uint32_t a : {0x00903CECu, 0x00903CF4u, 0x00903CFCu, 0x00903D04u}) title_global<uint32_t>(a) = 0;
}

// a render target's sample scale (four floats): a multisampled one's (+0x28 bit 4) the one at 0x00903c70, any other
// the default (0x00902ef0, set once (guard bit 1 of 0x00902f00) to {1, 1, 0x007bf1c0, 0}). Returns true when the
// default was set up now
bool nglGetTargetSampleScale(uint32_t out, uint32_t target) {
    bool init = false;
    if (!(title_global<uint8_t>(0x00902F00) & 1)) {
        title_global<uint32_t>(0x00902F00) |= 1;
        title_global<float>(0x00902EF0) = g(0x0083EB20);
        title_global<float>(0x00902EF4) = g(0x0083EB20);
        title_global<float>(0x00902EF8) = g(0x007BF1C0);
        title_global<float>(0x00902EFC) = 0.0f;
        init = true;
    }
    const uint32_t from = (at<uint8_t>(target, 0x28) & 4) ? 0x00903C70 : 0x00902EF0;
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, i) = title_global<uint32_t>(from + i);
    return init;
}

}  // namespace decomp

// nglInitShaderConstantTable: eax, ecx, edx the last three words read
DECOMP_FUNC(00076360) {
    decomp::nglInitShaderConstantTable();
    ctx.eax = decomp::title_global<uint32_t>(0x008A41F0);
    ctx.ecx = decomp::title_global<uint32_t>(0x008A4000);
    ctx.edx = decomp::title_global<uint32_t>(0x008A40F8);
    decomp::ReturnCdecl(ctx);
}

// nglGetTargetSampleScale (out, target; cdecl): eax and ecx out, edx the last word copied, xmm0 the default when it
// was set up now
DECOMP_FUNC(00073C20) {
    const uint32_t out = decomp::Arg(ctx, 0);
    if (decomp::nglGetTargetSampleScale(out, decomp::Arg(ctx, 1))) {
        for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].u[i] = decomp::title_global<uint32_t>(0x00902EF0 + i * 4);
    }
    ctx.eax = ctx.ecx = out, ctx.edx = decomp::at<uint32_t>(out, 0xC);
    decomp::ReturnCdecl(ctx);
}
