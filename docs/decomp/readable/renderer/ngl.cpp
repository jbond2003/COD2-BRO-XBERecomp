// Reference only, not compiled: the readable versions of functions of src/decomp/renderer/ngl.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

// fills the dwords from first up to last with *value; eax ends at last
uint32_t AnimFill32(uint32_t first, uint32_t last, uint32_t value) {
    for (; first != last; first += 4) at<uint32_t>(first, 0) = at<uint32_t>(value, 0);
    return first;
}

// first and last on the stack, the value in edx
DECOMP_FUNC(00023290) {
    ctx.eax = decomp::AnimFill32(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// a reference count raised (the count at the pointer)
void nglAddRef(uint32_t count) { at<uint32_t>(count, 0) += 1; }

// the current scene popped: the one it was pushed over becomes current. Returns the popped scene
uint32_t nglPopScene() {
    const uint32_t scene = title_global<uint32_t>(kScene);
    title_global<uint32_t>(kScene) = at<uint32_t>(scene, 0x2D0);
    return scene;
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

// the current scene's render target (+0x2f8); the scene's kind (+8) becomes 6, a scene drawn into a target
void nglSetRenderTarget(uint32_t target) {
    at<uint32_t>(title_global<uint32_t>(kScene), 0x2F8) = target;
    at<uint32_t>(title_global<uint32_t>(kScene), 8) = 6;
}

// the callback run before the buffers are swapped and its argument
void nglSetPreSwapCallback(uint32_t callback, uint32_t data) {
    title_global<uint32_t>(0x009025C0) = callback;
    title_global<uint32_t>(0x009025C4) = data;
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

// the current scene's fog color (+0x3a0): r, g, b and alpha 1 (the constant at 0x0083eb20)
void nglSetFogColor(uint32_t r, uint32_t g, uint32_t b) {
    const uint32_t color = title_global<uint32_t>(kScene) + 0x3A0;
    at<uint32_t>(color, 0) = r;
    at<uint32_t>(color, 4) = g;
    at<uint32_t>(color, 8) = b;
    at<uint32_t>(color, 0xC) = title_global<uint32_t>(0x0083EB20);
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

// the cdecl ones: the arguments on the stack; eax, ecx and edx as the game's code leaves them
DECOMP_FUNC(00063520) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::nglAddRef(ctx.eax);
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

DECOMP_FUNC(000673D0) {
    ctx.eax = decomp::nglMeshFileManagerPtr();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000673F0) {
    ctx.eax = decomp::nglMeshManagerPtr();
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

DECOMP_FUNC(00074C90) { PartitionWrapper(ctx, true); }   // std_UnguardedPartition_OpaqueNodes

DECOMP_FUNC(00074E50) { PartitionWrapper(ctx, false); }  // std_UnguardedPartition_TranslucentNodes

void Splat(X86Xmm& x, float v) { Vec4(x, v, v, v, v); }

// the light toward a position too close to measure (closer than 0x0083f02c): straight up ({0, 1, 0, 0} by
// 0x007beb80 times the 1.0 of 0x007beb50); xmm0 and xmm1 as the game's code leaves them
void UpVector(X86Context& ctx, uint32_t out) {
    const float one = g(0x007BEB50);
    Vec4(ctx.xmm[1], one, one, one, one);
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].f[i] = title_global<float>(0x007BEB80 + i * 4) * one;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, i * 4) = ctx.xmm[0].u[i];
}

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

// nglFlushDebugLineBatch: the debug line batch being filled (0x00902ca0) put on the current scene's list of batches
// (+0x304, counted at +0x30c), the scene brought up to date first when stale (+0x3b8, nglUpdateScene 0x5fc90): its
// +0x14 the line count (0x00902ca4), +0x18 and +0x1c the batch's material and flags (0x008a2f08, 0x008a2f0c), +8
// -1; then no batch. Returns the scene (0 without a batch); `old` the list's head before
uint32_t nglFlushDebugLineBatch(uint32_t& old) {
    uint32_t batch = title_global<uint32_t>(0x00902CA0);
    if (!batch) return 0;
    if (at<uint8_t>(title_global<uint32_t>(0x0090259C), 0x3B8)) {
        Call(0x0005FC90, {0});
        batch = title_global<uint32_t>(0x00902CA0);
    }
    const uint32_t count = title_global<uint32_t>(0x00902CA4), material = title_global<uint32_t>(0x008A2F08);
    at<uint32_t>(batch, 0x14) = count;
    const uint32_t flags = title_global<uint32_t>(0x008A2F0C);
    at<uint32_t>(batch, 0x18) = material;
    at<uint32_t>(batch, 0x1C) = flags;
    at<uint32_t>(batch, 8) = 0xFFFFFFFF;
    old = at<uint32_t>(title_global<uint32_t>(0x0090259C), 0x304);
    at<uint32_t>(batch, 4) = old;
    at<uint32_t>(title_global<uint32_t>(0x0090259C), 0x304) = batch;
    const uint32_t scene = title_global<uint32_t>(0x0090259C);
    at<uint32_t>(scene, 0x30C) += 1;
    title_global<uint32_t>(0x00902CA0) = 0;
    title_global<uint32_t>(0x00902CA4) = 0;
    return scene;
}

// nglFlushDebugLineBatch: eax the scene (0 without a batch), ecx the scene and edx the old list head
DECOMP_FUNC(0006BF70) {
    uint32_t old = 0;
    const uint32_t scene = decomp::nglFlushDebugLineBatch(old);
    ctx.eax = scene;
    if (scene) ctx.ecx = scene, ctx.edx = old;
    decomp::ReturnCdecl(ctx);
}

// nglLightSetAddProjector: a projector (0x30 bytes of frame memory, 16-aligned: +0x24 its flags, +0x28 and +0x2c
// the two values given) put at the head of the current set's projector list of each group whose bit (24 + group) is
// set in its flags. eax the projector (0 when frame memory ran out at address 0)
uint32_t nglLightSetAddProjector(uint32_t a, uint32_t b, uint32_t flags) {
    const uint32_t p = (title_global<uint32_t>(kFrameMemory) + 0xF) & ~0xFu;
    title_global<uint32_t>(kFrameMemory) = p + 0x30;
    if (!p) return 0;
    at<uint32_t>(p, 0x2C) = b;
    at<uint32_t>(p, 0x28) = a;
    at<uint32_t>(p, 0x24) = flags;
    for (uint32_t k = 0; k < 8; k++) {
        if (!(flags & (0x1000000u << k))) continue;
        const uint32_t set = title_global<uint32_t>(kLightSet);
        at<uint32_t>(p, k * 4) = at<uint32_t>(set, 0x30 + k * 4);
        at<uint32_t>(title_global<uint32_t>(kLightSet), 0x30 + k * 4) = p;
    }
    return p;
}

// nglSelectMeshLightSet: the light set for a mesh node (its 64-bit light mask at +0x8c: its own set at +8 + index
// when the mask has the current index's bit 0x902914, else the scene's +0x314), made current with its mesh list
// empty; then each light of the node's group (the mesh +0x88, its byte +7 less one) put on that list when it is
// directional, or a point light whose radius plus the mesh's (+0x30) reaches the mesh's centre (+0x20) moved by the
// node's matrix
void nglSelectMeshLightSet(uint32_t node) {
    const uint32_t shift = title_global<uint32_t>(0x00902914);
    const uint32_t lo = 1u << (shift & 31), hi = (lo & 0x80000000u) ? 0xFFFFFFFFu : 0;
    const uint32_t mask = at<uint32_t>(node, 0x8C);
    uint32_t set;
    if ((at<uint32_t>(mask, 0) & lo) == lo && (at<uint32_t>(mask, 4) & hi) == hi)
        set = at<uint32_t>(mask + shift * 4, 8);
    else
        set = at<uint32_t>(title_global<uint32_t>(0x0090259C), 0x314);
    title_global<uint32_t>(kLightSet) = set;
    at<uint32_t>(set, 0x20) = set;
    const uint32_t mesh = at<uint32_t>(node, 0x88);
    const uint32_t group = uint32_t(at<uint8_t>(mesh, 7)) - 1;
    if (group == 0xFFFFFFFF) return;
    const float x = at<float>(mesh, 0x20), y = at<float>(mesh, 0x24), z = at<float>(mesh, 0x28);
    float p[4];
    for (uint32_t i = 0; i < 4; i++) {
        const float tx = at<float>(node, i * 4) * x;
        float s = at<float>(node, 0x30 + i * 4) + tx;
        const float ty = at<float>(node, 0x10 + i * 4) * y;
        s = s + ty;
        const float tz = at<float>(node, 0x20 + i * 4) * z;
        s = s + tz;
        p[i] = s;
    }
    uint32_t head = title_global<uint32_t>(kLightSet);
    for (uint32_t light = at<uint32_t>(head, group * 4); light != head; light = at<uint32_t>(light, group * 4)) {
        const uint32_t kind = at<uint32_t>(light, 0x28);
        if (kind == 0) {
            const uint32_t c = at<uint32_t>(light, 0x2C);
            float d[3];
            for (uint32_t i = 0; i < 3; i++) {
                const float t = at<float>(c, i * 4) - p[i];
                d[i] = t * t;
            }
            float dist = d[0] + d[1];
            dist = dist + d[2];
            const float r = at<float>(c, 0x24) + at<float>(mesh, 0x30);
            const float rr = r * r;
            if (!(rr >= dist)) continue;
        } else if (kind != 1) {
            continue;
        }
        at<uint32_t>(light, 0x20) = at<uint32_t>(head, 0x20);
        at<uint32_t>(title_global<uint32_t>(kLightSet), 0x20) = light;
        head = title_global<uint32_t>(kLightSet);
    }
}

// the cross product in the game's shuffled form: t = a * b.yzxw - a.yzxw * b, then t.yzxw (lane 3 a.w b.w - a.w b.w)
Lanes Cross(const Lanes& a, const Lanes& b) {
    static constexpr int kShuf[4] = {1, 2, 0, 3};  // shufps 0xc9
    float t[4];
    for (int i = 0; i < 4; i++) {
        const float q = a.v[i] * b.v[kShuf[i]];
        const float p = a.v[kShuf[i]] * b.v[i];
        t[i] = q - p;
    }
    Lanes r;
    for (int i = 0; i < 4; i++) r.v[i] = t[kShuf[i]];
    return r;
}

// lanes 0 to 2 of a times b, summed ((x + y) + z)
float Dot3(const Lanes& a, const Lanes& b) {
    float s = a.v[0] * b.v[0];
    const float y = a.v[1] * b.v[1];
    const float z = a.v[2] * b.v[2];
    s = s + y;
    s = s + z;
    return s;
}

// one over the length of a's first three lanes: 0x7beb40 when their square is 0, else rsqrtss of the square's
// absolute value (mask 0x7beac0) and one Newton step ((0x7beb00 - (r r) |sq|) r) 0x7beb10
float InverseLength(const Lanes& a) {
    const float sq = Dot3(a, a);
    if (sq == 0.0f) return g(0x007BEB40);
    const float m = std::bit_cast<float>(~title_global<uint32_t>(0x007BEAC0) & Bits(sq));
    const float r = 1.0f / std::sqrt(m);  // rsqrtss, exact as recompiled
    float e = r * r;
    e = e * m;
    float n = g(0x007BEB00) - e;
    n = n * r;
    n = n * g(0x007BEB10);
    return n;
}

// one pair of planes from an edge's raw normal: n the normal made unit, the plane (n.xyz, w 0x7beb40) - K (n . corner)
// and its opposite, the plane's lanes with their bits flipped by the mask 0x7beac0, plus K (n . far); K at 0x7beba0
void PlanePair(const Lanes& raw, const Lanes& corner, const Lanes& far, Lanes& plane, Lanes& opposite) {
    const float s = InverseLength(raw);
    Lanes n;
    for (int i = 0; i < 4; i++) n.v[i] = raw.v[i] * s;
    const float d = Dot3(n, corner);
    const float e = Dot3(n, far);
    const float base[4] = {n.v[0], n.v[1], n.v[2], g(0x007BEB40)};
    for (uint32_t i = 0; i < 4; i++) {
        const float k = g(0x007BEBA0 + i * 4);
        const float kd = k * d;
        plane.v[i] = base[i] - kd;
        const float neg = std::bit_cast<float>(title_global<uint32_t>(0x007BEAC0 + i * 4) ^ Bits(plane.v[i]));
        const float ke = k * e;
        opposite.v[i] = neg + ke;
    }
}

// nglBuildProjectorPlanes: a projector's box as six planes (out, 0x60 bytes) from its frame (in: three axis rows and
// the corner at +0x30). Each pair of axes gives a normal (row 0 x row 1, row 1 x row 2, row 2 x row 0) made unit; its
// plane goes through the corner and the opposite one through the corner moved along the third axis: +0x40/+0x50
// from rows 0 and 1, +0x20/+0x30 from rows 1 and 2, +0x10/+0x00 from rows 2 and 0
void nglBuildProjectorPlanes(uint32_t out, uint32_t in) {
    const Lanes r0 = Load(in), r1 = Load(in + 0x10), r2 = Load(in + 0x20), r3 = Load(in + 0x30);
    Lanes p01, q01, p12, q12, p20, q20;
    PlanePair(Cross(r0, r1), r3, r2, p01, q01);
    PlanePair(Cross(r1, r2), r3, r0, p12, q12);
    PlanePair(Cross(r2, r0), r3, r1, p20, q20);
    Store(out + 0x40, p01);
    Store(out + 0x50, q01);
    Store(out + 0x20, p12);
    Store(out + 0x30, q12);
    Store(out, q20);
    Store(out + 0x10, p20);
}

// nglLightSetAddProjector (a, b, flags; cdecl): eax the projector
DECOMP_FUNC(0006F6A0) {
    ctx.eax = decomp::nglLightSetAddProjector(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// nglSelectMeshLightSet (node; cdecl)
DECOMP_FUNC(0006FE00) {
    decomp::nglSelectMeshLightSet(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// nglBuildProjectorPlanes (out, frame; cdecl): eax out + 0x10
DECOMP_FUNC(00070B00) {
    decomp::nglBuildProjectorPlanes(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.eax = decomp::Arg(ctx, 0) + 0x10;
    decomp::ReturnCdecl(ctx);
}

// nglFindMeshPreferFile: a mesh by its 32-byte name (`key`): first among the file's meshes (+0x138, each +0 its name,
// +0x38 the next), else from the mesh manager (0x00902a80, its vtable +8 find, thiscall). Returns the mesh
uint32_t nglFindMeshPreferFile(uint32_t key, uint32_t file) {
    for (uint32_t m = at<uint32_t>(file, 0x138); m; m = at<uint32_t>(m, 0x38)) {
        const uint32_t name = at<uint32_t>(m, 0);
        uint32_t i = 0;
        while (i < 8 && at<uint32_t>(name, i * 4) == at<uint32_t>(key, i * 4)) i++;
        if (i == 8) return m;
    }
    const uint32_t manager = title_global<uint32_t>(0x00902A80);
    return CallReg(&X86Context::ecx, manager, at<uint32_t>(at<uint32_t>(manager, 0), 8), {key});
}

// nglListAddQuad (quad; cdecl)
DECOMP_FUNC(0005E270) {
    decomp::nglListAddQuad(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// nglFindMeshPreferFile (key, file; cdecl): eax the mesh
DECOMP_FUNC(000674C0) {
    ctx.eax = decomp::nglFindMeshPreferFile(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// nglTextureSetPixel (texture, x, y, value; cdecl)
DECOMP_FUNC(0006A900) {
    using decomp::Arg;
    decomp::nglTextureSetPixel(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), uint8_t(Arg(ctx, 3)), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// a render target's width or height as the game reads it: an unsigned value through the x87 (fild, 2^32 added when
// it reads negative), the result as a float
double TargetSize(uint32_t value) {
    double d = double(int32_t(value));
    if (int32_t(value) < 0) d = X87(d + double(g(0x0083EB2C)));
    return d;
}

// a value clamped to -1 (0x0083eb34) .. 1 as the game compares (a NaN kept)
float ClampUnit(float v) {
    if (g(0x0083EB34) > v) return g(0x0083EB34);
    return v > g(kOne) ? g(kOne) : v;
}

// the current scene's target size as floats: the back buffer's from nglGetScreenWidth and nglGetScreenHeight
// (0x64640, 0x64650), any other's from its fields through the x87
void SceneTargetSize(float& w, float& h) {
    const uint32_t target = at<uint32_t>(title_global<uint32_t>(kScene), 0x2F8);
    if (at<uint8_t>(target, 0x28) & 4) {
        w = float(int32_t(Call(0x00064640, {})));
        h = float(int32_t(Call(0x00064650, {})));
    } else {
        w = float(TargetSize(at<uint32_t>(target, 0x10)));
        h = float(TargetSize(at<uint32_t>(target, 0x14)));
    }
}

// nglMatrixOrtho: an orthographic projection with x and y scales and the depth range near..far mapped to 0..1
uint32_t nglMatrixOrtho(uint32_t out, float x_scale, float y_scale, float near_z, float far_z) {
    const float one = g(kOne);
    const float depth = far_z - near_z;
    const float a = one / depth;
    const float an = a * near_z;
    const float b = 0.0f - an;
    Row(out, 0, x_scale, 0.0f, 0.0f, 0.0f);
    Row(out, 1, 0.0f, y_scale, 0.0f, 0.0f);
    Row(out, 2, 0.0f, 0.0f, a, 0.0f);
    Row(out, 3, 0.0f, 0.0f, b, one);
    return out;
}

// nglMatrixOrthoOffCenter: the rectangle left..right, bottom..top mapped to -1..1 (the scale 2 at 0x0083eba8)
uint32_t nglMatrixOrthoOffCenter(uint32_t out, float left, float bottom, float right, float top) {
    const float one = g(kOne);
    const float height = top - bottom;
    const float ysum = bottom + top;
    const float yoff = ysum / height;
    const float width = right - left;
    const float ty = 0.0f - yoff;
    const float xsum = left + right;
    const float xoff = xsum / width;
    const float tx = 0.0f - xoff;
    const float two = g(0x0083EBA8);
    const float sy = two / height;
    const float sx = two / width;
    Row(out, 0, sx, 0.0f, 0.0f, 0.0f);
    Row(out, 1, 0.0f, sy, 0.0f, 0.0f);
    Row(out, 2, 0.0f, 0.0f, one, 0.0f);
    Row(out, 3, tx, ty, 0.0f, one);
    return out;
}

// nglMatrixViewport: clip space onto the rectangle x0..x1, y0..y1 (y down). The game's own rows: the x scale is also
// in row 0's w and the x centre in row 3's w (not 1)
uint32_t nglMatrixViewport(uint32_t out, float x0, float y0, float x1, float y1) {
    const float half = g(kHalf);
    const float xs = x0 + x1;
    const float cx = xs * half;
    const float ys = y0 + y1;
    const float cy = ys * half;
    const float one = g(kOne);
    const float yd = y0 - y1;
    const float sy = yd * half;
    const float xd = x1 - x0;
    const float sx = xd * half;
    Row(out, 0, sx, 0.0f, 0.0f, sx);
    Row(out, 1, 0.0f, sy, 0.0f, 0.0f);
    Row(out, 2, 0.0f, 0.0f, one, 0.0f);
    Row(out, 3, cx, cy, 0.0f, cx);
    return out;
}

// nglMatrixScreenToClip: screen pixels to clip space for the current scene's target: half its size (the back buffer's
// fixed half size at 0x0083ec64 and 0x0083eed4), the offset at 0x0083eb34 (-1)
uint32_t nglMatrixScreenToClip(uint32_t out) {
    const uint32_t target = at<uint32_t>(title_global<uint32_t>(kScene), 0x2F8);
    float hw, hh;
    if (at<uint8_t>(target, 0x28) & 4) {
        hw = g(0x0083EC64);
        hh = g(0x0083EED4);
    } else {
        hw = float(X87(TargetSize(at<uint32_t>(target, 0x10)) * double(g(kHalf))));
        hh = float(X87(TargetSize(at<uint32_t>(target, 0x14)) * double(g(kHalf))));
    }
    const float one = g(kOne);
    const float off = g(0x0083EB34);
    const float sy = one / hh;
    const float sx = one / hw;
    Row(out, 0, sx, 0.0f, 0.0f, 0.0f);
    Row(out, 1, 0.0f, sy, 0.0f, 0.0f);
    Row(out, 2, 0.0f, 0.0f, one, 0.0f);
    Row(out, 3, off, off, 0.0f, one);
    return out;
}

// nglMatrixTargetScale: a target's half size times a scale (x, y; z the offset added to both), the back buffer's
// size from nglGetScreenWidth and nglGetScreenHeight (0x64640, 0x64650). Row 2's z is 0x0083eee8
uint32_t nglMatrixTargetScale(uint32_t out, uint32_t target, uint32_t scale) {
    float w, h;
    if (at<uint8_t>(target, 0x28) & 4) {
        w = float(int32_t(Call(0x00064640, {})));
        h = float(int32_t(Call(0x00064650, {})));
    } else {
        w = float(TargetSize(at<uint32_t>(target, 0x10)));
        h = float(TargetSize(at<uint32_t>(target, 0x14)));
    }
    const float half = g(kHalf);
    float sx = at<float>(scale, 0) * w;
    float sy = at<float>(scale, 4) * h;
    sy = sy * half;
    const float ty = at<float>(scale, 8) + sy;
    sx = sx * half;
    const float tx = at<float>(scale, 8) + sx;
    Row(out, 0, sx, 0.0f, 0.0f, 0.0f);
    Row(out, 1, 0.0f, sy, 0.0f, 0.0f);
    Row(out, 2, 0.0f, 0.0f, g(0x0083EEE8), 0.0f);
    Row(out, 3, tx, ty, 0.0f, g(kOne));
    return out;
}

// nglNode_CalcWorldMatrix: a mesh node's world matrix (the node's first 0x40 bytes) into `out`; a node whose
// instance (+0x90) has bit 1 set has its scale (the instance's +0x10) divided out of rows 0..2 (the reciprocal
// refined once: (2 - r * s) * r, the 2s at 0x007b4770). Returns out
uint32_t nglNode_CalcWorldMatrix(uint32_t node, uint32_t out) {
    const uint32_t inst = at<uint32_t>(node, 0x90);
    uint32_t m[16];
    if (at<uint8_t>(inst, 0) & 2) {
        const Vec4_ngl_matrix s = Load_ngl_matrix(inst + 0x10), two = Load_ngl_matrix(0x007B4770);
        Vec4_ngl_matrix inv;
        for (int i = 0; i < 4; i++) {
            const float r = 1.0f / s.v[i];
            const float rs = r * s.v[i];
            const float d = two.v[i] - rs;
            inv.v[i] = d * r;
        }
        for (int row = 0; row < 3; row++) {
            const Vec4_ngl_matrix v = Mul(Load_ngl_matrix(node + row * 16), inv.v[row]);
            for (int i = 0; i < 4; i++) m[row * 4 + i] = Bits(v.v[i]);
        }
        for (int i = 0; i < 4; i++) m[12 + i] = at<uint32_t>(node, 0x30 + i * 4);
    } else {
        for (int i = 0; i < 16; i++) m[i] = at<uint32_t>(node, i * 4);
    }
    for (int i = 0; i < 16; i++) at<uint32_t>(out, i * 4) = m[i];
    return out;
}

// nglNode_GetWorldInverse: a mesh node's world inverse into `out`, made once a frame and kept at +0x80 (0x40 bytes
// from the frame memory at 0x009025a8, 64-aligned; the sign mask 0x007b4740). Returns out
uint32_t nglNode_GetWorldInverse(uint32_t node, uint32_t out) {
    if (at<uint32_t>(node, 0x80) == 0) {
        const uint32_t p = (title_global<uint32_t>(0x009025A8) + 0x3F) & 0xFFFFFFC0u;
        title_global<uint32_t>(0x009025A8) = p + 0x40;
        at<uint32_t>(node, 0x80) = p;
        uint32_t world[16];
        {
            GuestArray<uint32_t, 16> tmp({});
            nglNode_CalcWorldMatrix(node, tmp.addr());
            for (int i = 0; i < 16; i++) world[i] = at<uint32_t>(tmp.addr(), i * 4);
        }
        RigidInverse(world, 0x007B4740, at<uint32_t>(node, 0x80));
    }
    const uint32_t src = at<uint32_t>(node, 0x80);
    for (int i = 0; i < 16; i++) at<uint32_t>(out, i * 4) = at<uint32_t>(src, i * 4);
    return out;
}

// nglNode_ViewDepth: a node's (ecx) view depth: its position (+0x10's +0x10) through its matrix (+0xc), then the
// scene's view matrix, the z plus its radius (+0x10's +0x20), on the x87 stack. eax, ecx and edx as the game leaves
// them
double nglNode_ViewDepth(uint32_t node, uint32_t& eax, uint32_t& ecx, uint32_t& edx) {
    const uint32_t m = at<uint32_t>(node, 0xC);
    const uint32_t p = at<uint32_t>(node, 0x10);
    const Vec4_ngl_matrix v = Load_ngl_matrix(p + 0x10);
    Vec4_ngl_matrix w = Add(Load_ngl_matrix(m + 0x30), Mul(Load_ngl_matrix(m), v.v[0]));
    w = Add(w, Mul(Load_ngl_matrix(m + 0x10), v.v[1]));
    w = Add(w, Mul(Load_ngl_matrix(m + 0x20), v.v[2]));
    const uint32_t view = title_global<uint32_t>(kScene) + 0x150;
    Vec4_ngl_matrix s = Add(Load_ngl_matrix(view + 0x30), Mul(Load_ngl_matrix(view), w.v[0]));
    s = Add(s, Mul(Load_ngl_matrix(view + 0x10), w.v[1]));
    s = Add(s, Mul(Load_ngl_matrix(view + 0x20), w.v[2]));
    eax = at<uint32_t>(view, 0x3C), ecx = p, edx = at<uint32_t>(view, 0x38);
    return X87(double(s.v[2]) + double(at<float>(p, 0x20)));
}

// nglVec4ToColor: a colour (ecx, r g b a floats) packed as A8R8G8B8: each 255 at 1 or above, 0 at 0 or below, else
// times 255 (0x0083eb8c) plus 0.5 through the C library's _ftol
uint32_t nglVec4ToColor(uint32_t color) {
    X86Context& ctx = *t_ctx;
    uint32_t c[4];
    const uint32_t order[4] = {0, 4, 8, 0xC};
    for (int i = 0; i < 4; i++) {
        const float v = at<float>(color, order[i]);
        if (v >= g(kOne)) {
            c[i] = 0xFF;
        } else if (0.0f >= v) {
            c[i] = 0;
        } else {
            const double x = X87(double(v) * double(g(0x0083EB8C)));
            x87_push(ctx, X87(x + double(g(kHalf))));
            c[i] = Call(0x001F0BF4, {});  // _ftol
        }
    }
    return (((((c[3] << 8) | c[0]) << 8) | c[1]) << 8) | c[2];
}

// nglSetCameraMatrix: the current scene's view matrix (+0x150) the inverse of the camera's (the sign mask
// 0x007bc420), then the scene updated (nglUpdateScene 0x5fc90, 1)
void nglSetCameraMatrix(uint32_t m) {
    uint32_t world[16];
    for (int i = 0; i < 16; i++) world[i] = at<uint32_t>(m, i * 4);
    RigidInverse(world, 0x007BC420, title_global<uint32_t>(kScene) + 0x150);
    Call(0x0005FC90, {1});
}

// nglSetViewportNormalized: the current scene's viewport from -1..1 coordinates: each clamped into +0x338..+0x344,
// the pixel rectangle (+0x318 x0, +0x31c y0, +0x320 x1, +0x324 y1) from the unclamped ones ((v + 1) / 2 times the
// target's size, plus 0.5, truncated), then the scene updated. The game's x87 path leaves the height (a float) in
// the first argument's slot (`arg0`)
void nglSetViewportNormalized(float x0, float y0, float x1, float y1, uint32_t arg0) {
    at<float>(title_global<uint32_t>(kScene), 0x338) = ClampUnit(x0);
    at<float>(title_global<uint32_t>(kScene), 0x33C) = ClampUnit(y0);
    at<float>(title_global<uint32_t>(kScene), 0x340) = ClampUnit(x1);
    at<float>(title_global<uint32_t>(kScene), 0x344) = ClampUnit(y1);
    const uint32_t target = at<uint32_t>(title_global<uint32_t>(kScene), 0x2F8);
    float w, h;
    SceneTargetSize(w, h);
    if (!(at<uint8_t>(target, 0x28) & 4)) at<float>(arg0, 0) = h;
    const float one = g(kOne), half = g(kHalf);
    auto pixel = [&](float v, float size) {
        float r = v + one;
        r = r * half;
        r = r * size;
        r = r + half;
        return sse_cvtt(r);
    };
    const uint32_t scene = title_global<uint32_t>(kScene);
    at<int32_t>(scene, 0x318) = pixel(x0, w);
    at<int32_t>(scene, 0x320) = pixel(x1, w);
    at<int32_t>(scene, 0x31C) = pixel(y0, h);
    at<int32_t>(scene, 0x324) = pixel(y1, h);
    Call(0x0005FC90, {1});
}

// nglSetViewportRect: the current scene's viewport from a pixel rectangle: each edge mapped to -1..1 by the target's
// size (into +0x328..+0x334), the scene updated, then nglSetViewportNormalized on them. The game leaves the mapped
// y1, y0 and x1 in its first three argument slots (`args`)
void nglSetViewportRect(float x0, float y0, float x1, float y1, uint32_t args) {
    float w, h;
    SceneTargetSize(w, h);
    const float one = g(kOne), two = g(0x0083EBA8);
    const float iw = one / w;
    float a = iw * x0;
    float c = x1 + one;
    c = c * iw;
    const float ih = one / h;
    a = a * two;
    a = a - one;
    at<float>(title_global<uint32_t>(kScene), 0x328) = a;
    float b = ih * y0;
    b = b * two;
    b = b - one;
    at<float>(title_global<uint32_t>(kScene), 0x32C) = b;
    float d = y1 + one;
    c = c * two;
    c = c - one;
    d = d * ih;
    at<float>(title_global<uint32_t>(kScene), 0x330) = c;
    d = d * two;
    d = d - one;
    at<float>(args, 0) = d;
    at<float>(args, 4) = b;
    at<float>(args, 8) = c;
    at<float>(title_global<uint32_t>(kScene), 0x334) = d;
    Call(0x0005FC90, {1});
    Call(0x000619A0, {Bits(a), Bits(b), Bits(c), Bits(d)});
}

// the matrices: cdecl, eax the matrix
DECOMP_FUNC(0005ED60) {
    using decomp::ArgF;
    ctx.eax = decomp::nglMatrixOrtho(decomp::Arg(ctx, 0), ArgF(ctx, 1), ArgF(ctx, 2), ArgF(ctx, 3), ArgF(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005EEA0) {
    using decomp::ArgF;
    ctx.eax = decomp::nglMatrixOrthoOffCenter(decomp::Arg(ctx, 0), ArgF(ctx, 1), ArgF(ctx, 2), ArgF(ctx, 3), ArgF(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005F1B0) {
    using decomp::ArgF;
    ctx.eax = decomp::nglMatrixViewport(decomp::Arg(ctx, 0), ArgF(ctx, 1), ArgF(ctx, 2), ArgF(ctx, 3), ArgF(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005F010) {
    ctx.eax = decomp::nglMatrixScreenToClip(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00073CE0) {
    using decomp::Arg;
    ctx.eax = decomp::nglMatrixTargetScale(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// nglNode_CalcWorldMatrix (ecx the node, out; ret 4): eax out, ecx 0 after the copy
DECOMP_FUNC(000495D0) {
    ctx.eax = decomp::nglNode_CalcWorldMatrix(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.ecx = 0;
    ctx.esp += 4 + 4;
}

// nglNode_GetWorldInverse (ecx the node, out; ret 4): eax out, ecx 0 after the copy
DECOMP_FUNC(00049750) {
    ctx.eax = decomp::nglNode_GetWorldInverse(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.ecx = 0;
    ctx.esp += 4 + 4;
}

// nglNode_ViewDepth (ecx the node): the depth on the x87 stack
DECOMP_FUNC(00046DF0) {
    const double depth = decomp::nglNode_ViewDepth(ctx.ecx, ctx.eax, ctx.ecx, ctx.edx);
    x87_push(ctx, depth);
    decomp::ReturnCdecl(ctx);
}

// nglVec4ToColor (ecx the colour): eax the packed colour
DECOMP_FUNC(00073750) {
    ctx.eax = decomp::nglVec4ToColor(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// nglSetCameraMatrix (matrix; cdecl)
DECOMP_FUNC(00061DC0) {
    decomp::nglSetCameraMatrix(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// nglSetViewportNormalized and nglSetViewportRect (x0, y0, x1, y1; cdecl)
DECOMP_FUNC(000619A0) {
    using decomp::ArgF;
    decomp::nglSetViewportNormalized(ArgF(ctx, 0), ArgF(ctx, 1), ArgF(ctx, 2), ArgF(ctx, 3), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00061B70) {
    using decomp::ArgF;
    decomp::nglSetViewportRect(ArgF(ctx, 0), ArgF(ctx, 1), ArgF(ctx, 2), ArgF(ctx, 3), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// nglGetMatrix: one of the current scene's matrices copied out, the scene brought up to date first when stale
// (+0x3b8, nglUpdateScene 0x5fc90): 0 its +0xd0 and 2 its +0x150 (the view) as affine matrices (each row's w from
// 0x007bc4a0, the last row's from 0x007bc4b0), 1 its +0x110 and 3 its +0x190 as they are; any other the identity
// (0x007bc4d0..0x007bc4f0 times 1, the last row 0x007bc600). xmm0 left as the game leaves it (the last row moved
// through it)
void nglGetMatrix(uint32_t out, uint32_t which, X86Context& ctx) {
    uint32_t scene = title_global<uint32_t>(kScene);
    if (at<uint8_t>(scene, 0x3B8)) {
        Call(0x0005FC90, {0});
        scene = title_global<uint32_t>(kScene);
    }
    if (which == 0 || which == 2) {
        const uint32_t m = scene + (which == 0 ? 0xD0 : 0x150);
        uint32_t rows[16];
        for (uint32_t i = 0; i < 16; i++) rows[i] = at<uint32_t>(m, i * 4);
        for (uint32_t r = 0; r < 4; r++) {
            for (uint32_t i = 0; i < 3; i++) at<uint32_t>(out, r * 16 + i * 4) = rows[r * 4 + i];
            at<uint32_t>(out, r * 16 + 12) = title_global<uint32_t>(r < 3 ? 0x007BC4A0 : 0x007BC4B0);
        }
        for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].u[i] = at<uint32_t>(out, 0x30 + i * 4);
    } else if (which == 1 || which == 3) {
        const uint32_t m = scene + (which == 1 ? 0x110 : 0x190);
        for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(out, i) = at<uint32_t>(m, i);
    } else {
        const uint32_t rows[3] = {0x007BC4D0, 0x007BC4E0, 0x007BC4F0};
        for (uint32_t r = 0; r < 3; r++) {
            const float one = g(0x007BC4B0);
            float v[4];
            for (uint32_t i = 0; i < 4; i++) v[i] = g(rows[r] + i * 4) * one;
            for (uint32_t i = 0; i < 4; i++) at<float>(out, r * 16 + i * 4) = v[i];
            for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].u[i] = Bits(v[i]);
        }
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, 0x30 + i) = title_global<uint32_t>(0x007BC600 + i);
    }
}

// nglGetMatrix (out, which; cdecl): eax the matrix
DECOMP_FUNC(00061F30) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::nglGetMatrix(out, decomp::Arg(ctx, 1), ctx);
    ctx.eax = out;
    decomp::ReturnCdecl(ctx);
}

// nglMeshBuilder_AddStrip: a strip of count indices (first argument) from the builder's next vertex (its vertex
// count divided by the stride, second argument), appended by nglMeshBuilder_AddIndexRun (0x1D230, in anim_script.cpp
// as AnimScript_AppendIndices); after the first strip, joined to the last one by repeated indices (two, or three to
// keep the winding). The count's stack slot ends as the indices added; eax and ecx as the game leaves them
void nglMeshBuilder_AddStrip(uint32_t count, uint32_t stride, uint32_t count_slot, uint32_t& eax, uint32_t& ecx) {
    eax = title_global<uint32_t>(0x00902960) / stride;
    const uint32_t buf = title_global<uint32_t>(0x0090296C);
    const uint32_t mesh = title_global<uint32_t>(0x00902930);
    eax += at<uint32_t>(mesh, 0x40);
    uint32_t added = count;
    if (at<uint32_t>(mesh, 0x2C) != 0) {
        const bool even = (~title_global<uint8_t>(0x00902958) & 1) != 0;
        at<uint32_t>(count_slot, 0) = even ? count + 2 : count + 3;
        uint32_t n = title_global<uint32_t>(0x00902964);
        at<uint16_t>(buf, n * 2) = at<uint16_t>(buf, n * 2 - 2);
        n = title_global<uint32_t>(0x00902964) + 1;
        title_global<uint32_t>(0x00902964) = n;
        at<uint16_t>(buf, n * 2) = uint16_t(eax);
        n = title_global<uint32_t>(0x00902964) + 1;
        title_global<uint32_t>(0x00902964) = n;
        if (!even) {
            at<uint16_t>(buf, n * 2) = uint16_t(eax);
            title_global<uint32_t>(0x00902964) += 1;
        }
        AnimScript_AppendIndices(buf, count, eax);
        added = at<uint32_t>(count_slot, 0);
    } else {
        AnimScript_AppendIndices(buf, count, eax);
    }
    title_global<uint32_t>(0x00902958) = count;
    ecx = at<uint32_t>(mesh, 0x2C) + added;
    eax = at<uint32_t>(mesh, 0x40) + count;
    at<uint32_t>(mesh, 0x2C) = ecx;
    at<uint32_t>(mesh, 0x40) = eax;
}

// four lanes of a row times a scalar, plus a row, the game's SSE order: row3 + row0*x, + row1*y, + row2*z
void TransformPoint(uint32_t m0, uint32_t m1, uint32_t m2, uint32_t m3, const float v[3], float out[4]) {
    for (uint32_t i = 0; i < 4; i++) {
        const float a = at<float>(m0, i * 4) * v[0];
        float s = at<float>(m3, i * 4) + a;
        const float b = at<float>(m1, i * 4) * v[1];
        s = s + b;
        const float c = at<float>(m2, i * 4) * v[2];
        s = s + c;
        out[i] = s;
    }
}

// nglSelectMeshLodWithMatrix: the mesh's centre (+0x20) through the matrix and then the scene's view (+0x150); the
// level of detail is one past the last of the mesh's levels (+0x18 their count, +0x1c 8 bytes each, +4 the distance)
// whose distance the view depth is beyond, 0 when none
uint32_t nglSelectMeshLodWithMatrix(uint32_t mesh, uint32_t m) {
    const float c[3] = {at<float>(mesh, 0x20), at<float>(mesh, 0x24), at<float>(mesh, 0x28)};
    float p[4], q[4];
    TransformPoint(m, m + 0x10, m + 0x20, m + 0x30, c, p);
    const uint32_t view = title_global<uint32_t>(0x0090259C) + 0x150;
    TransformPoint(view, view + 0x10, view + 0x20, view + 0x30, p, q);
    const float depth = q[2];
    for (int32_t i = Wrap(at<uint32_t>(mesh, 0x18) - 1); i >= 0; i--)
        if (depth > at<float>(at<uint32_t>(mesh, 0x1C) + uint32_t(i) * 8, 4)) return uint32_t(i) + 1;
    return 0;
}

// nglScaleMeshMatrix: the largest of the scale's (+0x10 of the second matrix) absolute x, y, z (by the game's maxps
// order) to *out, and the static matrix 0x902af0 (its guard bit at 0x902b30) the first matrix with its rows times the
// scale's x, y and z, its last row kept; eax the static matrix
uint32_t nglScaleMeshMatrix(uint32_t m, uint32_t scaled, uint32_t out) {
    uint32_t sb[4];
    float s[4], a[4];
    for (uint32_t i = 0; i < 4; i++) {
        sb[i] = at<uint32_t>(scaled, 0x10 + i * 4);
        s[i] = std::bit_cast<float>(sb[i]);
        a[i] = std::bit_cast<float>(~title_global<uint32_t>(0x007BDCE0 + i * 4) & sb[i]);
    }
    const float zy = a[2] > a[1] ? a[2] : a[1];  // maxps: the second operand when not greater (or NaN)
    const float big = zy > a[0] ? zy : a[0];
    at<float>(out, 0) = big;
    if (!(title_global<uint8_t>(0x00902B30) & 1)) title_global<uint32_t>(0x00902B30) |= 1;
    for (uint32_t r = 0; r < 3; r++)
        for (uint32_t i = 0; i < 4; i++) {
            const float v = at<float>(m, r * 0x10 + i * 4) * s[r];
            title_global<float>(0x00902AF0 + r * 0x10 + i * 4) = v;
        }
    for (uint32_t i = 0; i < 4; i++) title_global<uint32_t>(0x00902B20 + i * 4) = at<uint32_t>(m, 0x30 + i * 4);
    return 0x00902AF0;
}

// the count and the stride on the stack
DECOMP_FUNC(0001D280) {
    decomp::nglMeshBuilder_AddStrip(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 4, ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// nglSelectMeshLodWithMatrix (mesh, matrix; cdecl): eax the level
DECOMP_FUNC(000683A0) {
    ctx.eax = decomp::nglSelectMeshLodWithMatrix(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// nglScaleMeshMatrix (matrix, scaled, out; cdecl): eax the static matrix
DECOMP_FUNC(00068680) {
    ctx.eax = decomp::nglScaleMeshMatrix(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// movaps from / to guest memory, dword by dword in address order
X86Xmm LoadX(uint32_t a) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.u[i] = R32(a + i * 4);
    return v;
}

void StoreX(uint32_t a, const X86Xmm& v) {
    for (int i = 0; i < 4; i++) W32(a + i * 4, v.u[i]);
}

X86Xmm LoadSSX(uint32_t bits) {
    X86Xmm v{};
    v.u[0] = bits;
    return v;
}

X86Xmm Splat_ngl_parsemesh(uint32_t bits) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.u[i] = bits;
    return v;
}

// minps / maxps: the second operand unless the first is smaller (larger), so the second on a NaN
X86Xmm MinPs(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = sse_min(a.f[i], b.f[i]);
    return r;
}

X86Xmm MaxPs(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = sse_max(a.f[i], b.f[i]);
    return r;
}

X86Xmm XorPs(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.u[i] = a.u[i] ^ b.u[i];
    return r;
}

DECOMP_FUNC(00067950) {
    decomp::nglParseMesh(ctx);
    decomp::ReturnCdecl(ctx);
}

uint32_t PushDrawNode(uint32_t node, uint32_t list, uint32_t count);

uint32_t PushOpaque(uint32_t node);

uint32_t PushTranslucent(uint32_t node);

void nglListAddNode(uint32_t node);

uint32_t VertexIter_Clone(uint32_t iter, uint32_t alloc, uint32_t base_vtable, uint32_t vtable);

uint32_t Shader_NewVertexIter(uint32_t out, uint32_t mesh, uint32_t vtable, uint32_t mesh_at = 4);

DECOMP_FUNC(00069B00) {  // nglEmpty_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007BDF78);
    ctx.esp += 4 + 4;
}

// a node (cdecl) on the list its sort key asks for
DECOMP_FUNC(00046CD0) {
    decomp::nglListAddNode(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the vertex iterators' copies: ecx the iterator; eax the copy (0 when out of memory)
DECOMP_FUNC(0001F1A0) {  // nglVertexWriter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x00832790, 0x0083273C);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00029710) {  // nglPolyVertexWriter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x0083BE58, 0x0083BE3C);
    decomp::ReturnCdecl(ctx);
}

// the classes' new vertex iterators: ecx the mesh, the iterator pointer's address on the stack (ret 4); eax that address
DECOMP_FUNC(0001F0F0) {  // nglPosMaterial_CreateVertexWriter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x0083273C, 8);
    ctx.esp += 4 + 4;
}

// Map_EmptyKey: the size on the stack
DECOMP_FUNC(00055A60) {
    ctx.eax = decomp::Map_EmptyKey(int32_t(Arg(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

// UintMap_Find: the map and the key's address on the stack (removed by the function)
DECOMP_FUNC(000231F0) {
    ctx.eax = decomp::UintMap_Find(ctx, Arg(ctx, 0), Arg(ctx, 1));
    ctx.esp += 12;
}

// nglTextCursor_NextToken: the cursor (ecx: +0 where it is, +4 the text, +8 its length) moved past spaces (not past
// a newline), the word up to the next space copied to out (at most size - 1 characters) and ended; eax its length
uint32_t nglTextCursor_NextToken(uint32_t cursor, uint32_t out, uint32_t size) {
    auto in_text = [&] { return Wrap(at<uint32_t>(cursor, 0) - at<uint32_t>(cursor, 4)) < int32_t(at<uint32_t>(cursor, 8)); };
    while (in_text()) {
        const uint32_t p = at<uint32_t>(cursor, 0);
        if (!Call(kIsSpace, {uint32_t(int32_t(at<int8_t>(p, 0)))})) break;
        if (at<uint8_t>(p, 0) == '\n') break;
        at<uint32_t>(cursor, 0) = p + 1;
    }
    const uint32_t start = at<uint32_t>(cursor, 0);
    while (in_text()) {
        const uint32_t p = at<uint32_t>(cursor, 0);
        if (Call(kIsSpace, {uint32_t(int32_t(at<int8_t>(p, 0)))})) break;
        at<uint32_t>(cursor, 0) = p + 1;
    }
    int32_t n = Wrap(at<uint32_t>(cursor, 0) - start);
    const int32_t max = Wrap(size - 1);
    if (n >= max) n = max;
    Call(kStrncpy, {out, start, uint32_t(n)});
    at<uint8_t>(uint32_t(n) + out, 0) = 0;
    return uint32_t(n);
}

// nglFontParseKeyInt: the text (*cursor, edx) searched for the key (eax); found, the cursor moved past it and the
// number after it read by strtol (the cursor its end, in the given base); eax 0 when the key is not there
uint32_t nglFontParseKeyInt(uint32_t key, uint32_t cursor, uint32_t base) {
    uint32_t len = 0;
    while (at<uint8_t>(key, len)) len++;
    if (!at<uint8_t>(at<uint32_t>(cursor, 0), 0)) return 0;
    for (;;) {
        uint32_t i = 0;
        const uint32_t s = at<uint32_t>(cursor, 0);
        while (i < len) {
            const uint8_t c = at<uint8_t>(s, i);
            if (!c || c != at<uint8_t>(key, i)) break;
            i++;
        }
        if (i == len) {
            const uint32_t p = at<uint32_t>(cursor, 0) + len;
            at<uint32_t>(cursor, 0) = p;
            return Call(kStrtol, {p, cursor, base});
        }
        const uint32_t p = at<uint32_t>(cursor, 0) + 1;
        at<uint32_t>(cursor, 0) = p;
        if (!at<uint8_t>(p, 0)) return 0;
    }
}

// nglGetTextExtent: a text's width and height in a font (+0x28 the glyphs, 0x1c bytes each from the first character
// +0x38: +8 the left, +0x10 the right, +0x18 the advance; +0x30 the line height), as _ftol'd integers to *width and
// *height when given. Glyph advances times the character scale add up at the x87's precision (unsigned); a tab is
// four spaces; a line ends with its last glyph's overhang and takes the largest width; code 1 skips a hex colour
// (strtol base 16), code 2 a scale (strtod) for both scales, code 3 two (the character and the line's), a line as
// high as its largest line scale. The cursor, both scales and the width go through the argument slots as the game
// leaves them. eax as the game's code leaves it
uint32_t nglGetTextExtent(uint32_t a, uint32_t eax_in) {
    X86Context& ctx = *t_ctx;
    const uint32_t font = at<uint32_t>(a, 0);
    uint32_t p = at<uint32_t>(a, 4);
    float line_scale = at<float>(a, 0x14), w = 0.0f, maxw = 0.0f, h = 0.0f;
    uint8_t last = 0;
    uint32_t eax = (eax_in & ~0xFFu) | at<uint8_t>(p, 0);
    auto glyph = [&](uint32_t c) { return (c - at<uint32_t>(font, 0x38)) * 0x1C + at<uint32_t>(font, 0x28); };
    auto overhang = [&] {
        const uint32_t gl = glyph(last);
        const int32_t d = Wrap(at<uint32_t>(gl, 0x10) - at<uint32_t>(gl, 0x18) + at<uint32_t>(gl, 8));
        const float t = float(d) * at<float>(a, 0x10);
        w = t + w;
        eax = gl;
    };
    auto strtod = [&](uint32_t s) {
        const uint32_t r = Call(0x001F0EFD, {s, a + 4});
        const float v = float(ctx.st[ctx.top]);
        x87_pop(ctx);
        return std::pair<float, uint32_t>(v, r);
    };
    if (at<uint8_t>(p, 0)) {
        do {
            const uint8_t c = at<uint8_t>(p, 0);
            p++;
            at<uint32_t>(a, 4) = p;
            eax = c;
            if (c == 1) {
                p++;
                at<uint32_t>(a, 4) = p;
                eax = Call(0x001F0EE6, {p, a + 4, 0x10});
                p = at<uint32_t>(a, 4) + 1;
                at<uint32_t>(a, 4) = p;
            } else if (c == 2) {
                p++;
                at<uint32_t>(a, 4) = p;
                const float v = strtod(p).first;
                at<float>(a, 0x10) = v;
                p = at<uint32_t>(a, 4) + 1;
                at<uint32_t>(a, 4) = p;
                at<float>(a, 0x14) = v;
                eax = Bits(v);
                if (v > line_scale) line_scale = v;
            } else if (c == 3) {
                p++;
                at<uint32_t>(a, 4) = p;
                at<float>(a, 0x10) = strtod(p).first;
                p = at<uint32_t>(a, 4) + 1;
                at<uint32_t>(a, 4) = p;
                const auto v2 = strtod(p);
                eax = v2.second;
                at<float>(a, 0x14) = v2.first;
                p = at<uint32_t>(a, 4) + 1;
                at<uint32_t>(a, 4) = p;
                if (v2.first > line_scale) line_scale = v2.first;
            } else if (c == 10) {
                if (last) overhang();
                if (w > maxw) maxw = w;
                const float t = float(Wrap(at<uint32_t>(font, 0x30))) * line_scale;
                h = t + h;
                line_scale = at<float>(a, 0x14);
                w = 0.0f;
                last = 0;
            } else {
                double x;
                if (c == 9) {
                    const uint32_t t = at<uint32_t>(at<uint32_t>(font, 0x28) - at<uint32_t>(font, 0x38) * 0x1C, 0x398);
                    eax = t;
                    x = X87(double(t) * double(at<float>(a, 0x10)));
                    x = X87(x * double(g(0x007BD0C8)));
                    last = 0x20;
                } else {
                    const uint32_t t = at<uint32_t>(glyph(c), 0x18);
                    eax = t;
                    x = X87(double(t) * double(at<float>(a, 0x10)));
                    last = c;
                }
                w = float(X87(x + double(w)));
            }
        } while (at<uint8_t>(p, 0));
        if (last) overhang();
    }
    if (const uint32_t out_w = at<uint32_t>(a, 8)) {
        const float v = w > maxw ? w : maxw;
        at<float>(a, 0x14) = v;
        x87_push(ctx, double(v));
        eax = Call(kFtol, {});
        at<uint32_t>(out_w, 0) = eax;
    }
    if (const uint32_t out_h = at<uint32_t>(a, 0xC)) {
        const double t = X87(double(Wrap(at<uint32_t>(font, 0x30))) * double(line_scale));
        x87_push(ctx, X87(t + double(h)));
        eax = Call(kFtol, {});
        at<uint32_t>(out_h, 0) = eax;
    }
    return eax;
}

// nglTextCursor_NextToken (ecx the cursor; out, size; ret 8): eax the length
DECOMP_FUNC(00063B80) {
    ctx.eax = decomp::nglTextCursor_NextToken(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// nglFontParseKeyInt (eax the key, edx the cursor; base; cdecl): eax the number, 0 when not found
DECOMP_FUNC(000654E0) {
    ctx.eax = decomp::nglFontParseKeyInt(ctx.eax, ctx.edx, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// nglListAddTextf (font, x, y, ..., format, ...; cdecl)
DECOMP_FUNC(00066490) {
    ctx.eax = decomp::nglListAddTextf(ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// nglGetTextExtent (font, text, width, height, char scale, scale; cdecl): eax as the game leaves it
DECOMP_FUNC(00065F00) {
    ctx.eax = decomp::nglGetTextExtent(ctx.esp + 4, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

constexpr uint32_t kMatrices = 0x00903000;         // 64 bones x 3 rows of 4 floats (a function static)

constexpr uint32_t kConstructed = 0x00903C00;      // bit 1: the array constructed

constexpr uint32_t kInfoX = 0x007BF6D4;            // constant 0's x

constexpr uint32_t kInfoZ = 0x00903C70;            // constant 0's z and w

constexpr uint32_t kInfoW = 0x00903C74;

constexpr uint32_t kIdentityScale = 0x007BF4B0;    // its x scales the identity rows

constexpr uint32_t kIdentityRows = 0x007BF4D0;     // three rows of 4 floats

constexpr uint32_t kGetWorldInverse = 0x00049750;  // nglNode_GetWorldInverse (ecx node, out; ret 4): eax the inverse

constexpr uint32_t kSetConstant = 0x003E7440;      // one vertex shader constant (ecx register, edx 4 floats)

constexpr uint32_t kSetConstants = 0x003E7490;     // (ecx register, edx floats, dword count; ret 4)

// the frame, from S = esp once ebx, esi and edi are pushed (entry esp - 4, 16-aligned, - 0x2A0)
constexpr uint32_t kCountPtr = 0x10;   // &section->bone_count

constexpr uint32_t kIndex = 0x14;      // the bone counter (paths 4 and 8)

constexpr uint32_t kOut = 0x18;        // the next 3 rows (paths 4 and 8)

constexpr uint32_t kMeshBones = 0x1C;  // the mesh's bones (path 0x10: the next 3 rows)

constexpr uint32_t kInfoCopy = 0x20;   // constant 0 as sent (later scratch)

constexpr uint32_t kA = 0x44;          // this bone's mesh matrix

constexpr uint32_t kB = 0x48;          // this bone's instance matrix (path 4)

constexpr uint32_t kInstanceBones = 0x4C;

constexpr uint32_t kInfo = 0x50;       // constant 0 built

constexpr uint32_t kArray = 0x70;      // the 3 rows of a bone, constructed (paths 8 and 0x10)

constexpr uint32_t kBuffer = 0x260;    // the world inverse's buffer (path 4), the copy of the instance bone (0x10)

V Load4(uint32_t a) {
    V v;
    for (uint32_t i = 0; i < 4; i++) v.u[i] = R32(a + i * 4);
    return v;
}

void Store4(uint32_t a, const V& v) {
    for (uint32_t i = 0; i < 4; i++) W32(a + i * 4, v.u[i]);
}

// mulps / addps a, b: a is the destination, so a NaN in both lanes comes from a (the host compiler must not swap
// them)
V Mul_ngl_skinning(V a, const V& b) {
    __m128 x, y;
    std::memcpy(&x, &a, 16);
    std::memcpy(&y, &b, 16);
    __asm__("mulps %1, %0" : "+x"(x) : "x"(y));
    std::memcpy(&a, &x, 16);
    return a;
}

V Add_ngl_skinning(V a, const V& b) {
    __m128 x, y;
    std::memcpy(&x, &a, 16);
    std::memcpy(&y, &b, 16);
    __asm__("addps %1, %0" : "+x"(x) : "x"(y));
    std::memcpy(&a, &x, 16);
    return a;
}

// m (rows m[0..2]) times the point p, without the translation: ((m0 * p.x + m1 * p.y) + m2 * p.z)
V Rotate(const V m[4], const V& p) {
    const V z = Mul_ngl_skinning(m[2], Lane(p, 2));
    const V y = Mul_ngl_skinning(m[1], Lane(p, 1));
    const V x = Mul_ngl_skinning(m[0], Lane(p, 0));
    return Add_ngl_skinning(Add_ngl_skinning(x, y), z);
}

// with the translation first: ((m3 + m0 * p.x) + m1 * p.y) + m2 * p.z
V Transform(const V m[4], const V& p) {
    const V z = Mul_ngl_skinning(m[2], Lane(p, 2));
    const V y = Mul_ngl_skinning(m[1], Lane(p, 1));
    const V x = Mul_ngl_skinning(m[0], Lane(p, 0));
    return Add_ngl_skinning(Add_ngl_skinning(Add_ngl_skinning(m[3], x), y), z);
}

// the 3 rows of the 3x4 transposed from 4 rows (the columns x, y and z), with the registers the game builds them in:
// lo = (r0.x r0.y r1.x r1.y), hi = (r2.x r2.y r3.x r3.y), zlo = (r0.z r0.z r1.z r1.z), zhi = (r2.z r2.z r3.z r3.z)
struct Transposed {
    V xs, ys, zs, lo, hi, zlo, zhi;
};

Transposed Transpose(const V& r0, const V& r1, const V& r2, const V& r3) {
    Transposed t;
    t.lo = Shuf_ngl_skinning(r0, r1, 0x44);
    t.hi = Shuf_ngl_skinning(r2, r3, 0x44);
    t.xs = Shuf_ngl_skinning(t.lo, t.hi, 0x88);
    t.ys = Shuf_ngl_skinning(t.lo, t.hi, 0xDD);
    t.zhi = Shuf_ngl_skinning(r2, r3, 0xAA);
    t.zlo = Shuf_ngl_skinning(r0, r1, 0xAA);
    t.zs = Shuf_ngl_skinning(t.zlo, t.zhi, 0x88);
    return t;
}

void StoreRows(uint32_t out, const Transposed& t) {
    Store4(out, t.xs);
    Store4(out + 0x10, t.ys);
    Store4(out + 0x20, t.zs);
}

// VectorConstruct(array, 0x10, 3, Vec4 ctor): the 3 rows of a bone constructed
void Construct(X86Context& c, uint32_t array, uint32_t ret) {
    Push(c, kVec4Ctor);
    Push(c, 3);
    Push(c, 0x10);
    Push(c, array);
    CallAt(c, kVectorConstruct, ret);
}

// the arguments, read from their stack slots each time the game reads them (after its callees)
uint32_t Node(const X86Context& c) { return R32(c.ebp + 0xC); }

uint32_t Section(const X86Context& c) { return R32(c.ebp + 0x10); }

// bone i's index into the mesh's and the instance's bones, times 0x40
uint32_t BoneOffset(uint32_t bones, uint32_t i) { return uint32_t(R16(bones + i * 2)) << 6; }
