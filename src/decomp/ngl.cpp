// The NGL renderer's small helpers: a quad's fields, the current scene's settings, textures and fonts found and
// released, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A quad (nglQuad): four vertices of 0x14 bytes (x, y at +0 and +4, u, v at +8 and +0xc, a color at +0x10), its depth
// at +0x50, its flags at +0x54, +0x58 a mode, its texture at +0x60. The current scene is at 0x0090259c: +0x2d0 the
// scene it was pushed over, +0x360 its clear flags, +0x370 its clear color, +0x384 depth enable, +0x385 depth test.
// The texture and font managers (0x009025f0, 0x009028d0) are objects whose methods take their arguments on the stack
// (thiscall).
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kScene = 0x0090259C;          // the current scene
constexpr uint32_t kTextureManager = 0x009025F0;  // the texture manager (vtable +8 find, +0x20 release)
constexpr uint32_t kFontManager = 0x009028D0;     // the font manager (vtable +8 find, +0x1c load)
constexpr uint32_t kProjectPoint = 0x00062310;    // nglProjectPoint (out, point; cdecl; eax the result)

// a quad's vertex (0x14 bytes each)
uint32_t Vertex(uint32_t quad, uint32_t index) { return quad + index * 0x14; }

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
