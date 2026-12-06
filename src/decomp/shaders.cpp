// The NGL shader classes' small methods: their names, their on/off switches, their draws onto the frame's draw lists,
// their vertex iterators, their shader tables, the ocean's wave tables and the debug view mode, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Each shader class (cdSimple, cdWorld, cdGun, ...) has one bit in the four switch bytes at 0x00901e8c..0x00901e8f:
// set, the class draws nothing (its AddToList returns at once). A class's name is a hashed name (0x11060 builds it
// from text into a 32-byte string). The ocean keeps four wave sets of 0xd0 bytes at 0x00901b30: +0 the base height,
// +4 a pair, then from +0x70 six tables of four waves (direction, falloff, length, amplitude, phase, speed).
#include "decomp/decomp.h"

namespace decomp {

void nglPixelShader_Init(uint32_t shader, uint32_t program);                           // ngl.cpp
void nglVertexShader_Init(uint32_t shader, uint32_t declaration, uint32_t program);  // ngl.cpp
uint32_t nglSphereInFrustum(const float center[3], float radius, float& last);           // ngl.cpp

namespace {

constexpr uint32_t kMakeName = 0x00011060;  // a hashed name from text (ecx the name, the text on the stack; ret 4)

// the game's stack depth for the life of the scope (its pushes before a call)
struct StackDepth {
    uint32_t saved;
    explicit StackDepth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~StackDepth() { t_ctx->esp = saved; }
};

// a register's low byte set, its upper bytes kept
void SetLowByte(uint32_t& reg, uint8_t value) { reg = (reg & ~0xFFu) | value; }

}  // namespace

// a shader class's name: `out` made the hashed name of the text. Returns `out`
uint32_t Shader_GetName(uint32_t out, uint32_t text) {
    StackDepth push_esi(4);
    CallRegs(kMakeName, {{&X86Context::ecx, out}, {&X86Context::esi, out}}, {text});
    return out;
}

// a shader class switched on or off: its bit of a switch byte flipped. Returns the new switch byte
uint8_t Shader_Toggle(uint32_t flags, uint8_t bit) {
    title_global<uint8_t>(flags) ^= bit;
    return title_global<uint8_t>(flags);
}

// the ocean's wave set `set`: its base height, its pair at +4, and one value of a wave (`table` one of the six wave
// tables, as an address)
constexpr uint32_t kWaveSets = 0x00901B30;
void cdOcean_SetBaseHeight(uint32_t set, uint32_t height) { at<uint32_t>(kWaveSets, set * 0xD0) = height; }
void cdOcean_SetWaveSetVec04(uint32_t set, uint32_t x, uint32_t y) {
    at<uint32_t>(kWaveSets + 4, set * 0xD0) = x;
    at<uint32_t>(kWaveSets + 8, set * 0xD0) = y;
}
void cdOcean_SetWaveValue(uint32_t table, uint32_t set, uint32_t wave, uint32_t value) {
    at<uint32_t>(table, (set * 0x34 + wave) * 4) = value;
}

// the renderer's debug view mode and texture mip level
void R_SetDebugViewMode(uint32_t mode) { title_global<uint32_t>(0x00901E94) = mode; }
uint32_t R_GetDebugViewMode() { return title_global<uint32_t>(0x00901E94); }
void R_SetTextureMip(uint32_t mip) { title_global<uint32_t>(0x00897964) = mip; }

// the frame's draw lists. A draw node (0x18 bytes, 0x60 for the UV-animated class) is taken from the frame's scene
// memory (0x009025a8, 16-aligned): +0 its vtable, +4 the next node, +8 its sort key, +0xc the mesh node, +0x10 the
// section, +0x14 the material. The game's code fills a node only when the aligned pointer is not 0 (it is never 0 in
// play)
constexpr uint32_t kScene = 0x0090259C;
constexpr uint32_t kSceneMemory = 0x009025A8;
uint32_t NewDrawNode(uint32_t vtable, uint32_t mesh_node, uint32_t section, uint32_t material, uint32_t size = 0x18) {
    const uint32_t node = (title_global<uint32_t>(kSceneMemory) + 0xF) & ~0xFu;
    title_global<uint32_t>(kSceneMemory) = node + size;
    if (node) {
        at<uint32_t>(node, 0xC) = mesh_node;
        at<uint32_t>(node, 0x10) = section;
        at<uint32_t>(node, 0) = vtable;
        at<uint32_t>(node, 0x14) = material;
    }
    return node;
}

// a node put at the head of the current scene's opaque list (+0x304, its count +0x30c) or translucent list (+0x308,
// its count +0x310). Returns the old head
uint32_t PushDrawNode(uint32_t node, uint32_t list, uint32_t count) {
    const uint32_t head = at<uint32_t>(title_global<uint32_t>(kScene), list);
    at<uint32_t>(node, 4) = head;
    at<uint32_t>(title_global<uint32_t>(kScene), list) = node;
    at<uint32_t>(title_global<uint32_t>(kScene), count) += 1;
    return head;
}
uint32_t PushOpaque(uint32_t node) { return PushDrawNode(node, 0x304, 0x30C); }
uint32_t PushTranslucent(uint32_t node) { return PushDrawNode(node, 0x308, 0x310); }

// a node's depth for the translucent sort (0x46df0, ecx the node: its center through the mesh node's matrix and the
// scene's view, left on the x87 stack), stored as a float in its key. The game's call is one push deeper
void SetDepthKey(uint32_t node) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    CallRegs(0x00046DF0, {{&X86Context::ecx, node}, {&X86Context::esi, node}}, {});
    at<float>(node, 8) = float(X87_ST(0));
    x87_pop(ctx);
}

// a shader class's draw: unless the class is switched off (bit of a switch byte), a node of its vtable for the mesh
// node, section and material, sorted by the class's number (its class object's +8, with the top bit set for decals)
// on the opaque list
void Shader_AddOpaqueByClass(uint32_t flags, uint8_t bit, uint32_t vtable, uint32_t size, uint32_t klass, uint32_t key_bits,
                             uint32_t mesh_node, uint32_t section, uint32_t material) {
    if (title_global<uint8_t>(flags) & bit) return;
    const uint32_t node = NewDrawNode(vtable, mesh_node, section, material, size);
    at<uint32_t>(node, 8) = at<uint32_t>(title_global<uint32_t>(klass), 8) | key_bits;
    PushOpaque(node);
}

// the water classes: sorted by a fixed key (-2 the river and the ocean, -1 the water), drawn before every class
void Shader_AddOpaqueWater(uint32_t flags, uint8_t bit, uint32_t vtable, uint32_t key, uint32_t mesh_node, uint32_t section,
                           uint32_t material) {
    if (title_global<uint8_t>(flags) & bit) return;
    const uint32_t node = NewDrawNode(vtable, mesh_node, section, material);
    at<uint32_t>(node, 8) = key;
    PushOpaque(node);
}

// the blended classes (simple alpha, propeller): sorted by depth on the translucent list
void Shader_AddTranslucent(uint32_t flags, uint8_t bit, uint32_t vtable, uint32_t mesh_node, uint32_t section, uint32_t material) {
    if (title_global<uint8_t>(flags) & bit) return;
    const uint32_t node = NewDrawNode(vtable, mesh_node, section, material);
    SetDepthKey(node);
    PushTranslucent(node);
}

// a section of a mesh node in view: its bounding sphere (the center +0x10 through the node's matrix, the radius
// +0x20) inside the current scene's frustum
bool Section_InView(uint32_t mesh_node, uint32_t section) {
    float center[3];
    for (uint32_t i = 0; i < 3; i++) {
        float c = at<float>(mesh_node, 0x30 + i * 4);
        float t = at<float>(mesh_node, i * 4) * at<float>(section, 0x10);
        c = c + t;
        t = at<float>(mesh_node, 0x10 + i * 4) * at<float>(section, 0x14);
        c = c + t;
        t = at<float>(mesh_node, 0x20 + i * 4) * at<float>(section, 0x18);
        c = c + t;
        center[i] = c;
    }
    float last;
    return nglSphereInFrustum(center, at<float>(section, 0x20), last) == 6;
}

// the world classes: a section in view, on the opaque list by the class's number. The blended world's node is 0x18
// bytes, the world's 0x1c (+0x18 cleared)
void cdWorldBlend_AddToList(uint32_t mesh_node, uint32_t section, uint32_t material) {
    if (title_global<uint8_t>(0x00901E8E) & 0x40) return;
    if (!Section_InView(mesh_node, section)) return;
    const uint32_t node = NewDrawNode(0x007B6EA0, mesh_node, section, material);
    at<uint32_t>(node, 8) = at<uint32_t>(title_global<uint32_t>(0x00901F50), 8);
    PushOpaque(node);
}
void cdWorld_AddToList(uint32_t mesh_node, uint32_t section, uint32_t material) {
    if (title_global<uint8_t>(0x00901E8E) & 0x80) return;
    if (!Section_InView(mesh_node, section)) return;
    const uint32_t node = NewDrawNode(0x007B7470, mesh_node, section, material, 0x1C);
    at<uint32_t>(node, 0x18) = 0;
    at<uint32_t>(node, 8) = at<uint32_t>(title_global<uint32_t>(0x00901F68), 8);
    PushOpaque(node);
}

// glass: as the blended classes, but nothing while the scene draws into the glass's own target (0x0095f6c8)
void cdGlass_AddToList(uint32_t mesh_node, uint32_t section, uint32_t material) {
    if (at<uint32_t>(title_global<uint32_t>(kScene), 0x2F8) == title_global<uint32_t>(0x0095F6C8)) return;
    Shader_AddTranslucent(0x00901E8C, 0x40, 0x007B49BC, mesh_node, section, material);
}

// the sky: on the translucent list, its layers in order (the key 1 minus the material's layer, +0x30)
void cdSky_AddToList(uint32_t mesh_node, uint32_t section, uint32_t material) {
    if (title_global<uint8_t>(0x00901E8E) & 0x10) return;
    const uint32_t node = NewDrawNode(0x007B7A50, mesh_node, section, material);
    const float layer = float(at<int32_t>(material, 0x30));
    at<float>(node, 8) = g(0x0083EB9C) - layer;
    PushTranslucent(node);
}

// the position-color-UV class: a material blended (its blend mode +0x20 other than 0 and 1) sorted by depth on the
// translucent list, an opaque one by the class's number
void ShaderPCUV_AddToList(uint32_t mesh_node, uint32_t section, uint32_t material) {
    const uint32_t node = NewDrawNode(0x007B4154, mesh_node, section, material);
    const uint32_t blend = at<uint32_t>(material, 0x20);
    if (blend != 0 && blend != 1) {
        SetDepthKey(node);
        PushTranslucent(node);
        return;
    }
    at<uint32_t>(node, 8) = at<uint32_t>(title_global<uint32_t>(0x00901ECC), 8);
    PushOpaque(node);
}

// a node on the list its sort key asks for: the node's vtable +4 (ecx the node, ret 4) fills a pair (where, key) in
// the game's frame; where 1 the translucent list, else the opaque one; the key stored at +8. Called with the game's
// stack as at its entry
void nglListAddNode(uint32_t node) {
    const uint32_t pair = t_ctx->esp - 8;  // the game's sub esp, 8
    {
        StackDepth frame(0xC);  // and its push esi
        const uint32_t vtable = at<uint32_t>(node, 0);
        CallRegs(at<uint32_t>(vtable, 4), {{&X86Context::ecx, node}, {&X86Context::eax, vtable}, {&X86Context::esi, node}}, {pair});
    }
    const uint32_t where = at<uint32_t>(pair, 0);
    at<uint32_t>(node, 8) = at<uint32_t>(pair, 4);
    if (where == 1) PushTranslucent(node);
    else PushOpaque(node);
}

// the debug class: its nodes placed by nglListAddNode
void cdDebug_AddToList(uint32_t mesh_node, uint32_t section, uint32_t material) {
    if (title_global<uint8_t>(0x00901E8C) & 0x08) return;
    const uint32_t node = NewDrawNode(0x007B3EC4, mesh_node, section, material);
    StackDepth call(8);  // the game's push and call
    kernel::W32(t_ctx->esp + 4, node);
    nglListAddNode(node);
}

// a vertex iterator (12 bytes: its vtable, the mesh, a position) copied into new memory (`alloc`, the game's
// operator new, one push deeper): first its base class's vtable, then its own. Returns the copy, 0 when out of memory
uint32_t VertexIter_Clone(uint32_t iter, uint32_t alloc, uint32_t base_vtable, uint32_t vtable) {
    uint32_t copy;
    {
        StackDepth push_esi(4);
        copy = Call(alloc, {0xC});
    }
    if (!copy) return 0;
    at<uint32_t>(copy, 0) = base_vtable;
    at<uint32_t>(copy, 4) = at<uint32_t>(iter, 4);
    at<uint32_t>(copy, 8) = at<uint32_t>(iter, 8);
    at<uint32_t>(copy, 0) = vtable;
    return copy;
}

// a shader class's new vertex iterator over a mesh: an iterator (vtable, mesh, 0) built in the game's frame
// and copied by its vtable's +4 (Clone, ecx the iterator), the copy stored at `out`. Returns `out`. The position
// material's vertex writer has the two swapped (vtable, 0, mesh): `mesh_at` 8
uint32_t Shader_NewVertexIter(uint32_t out, uint32_t mesh, uint32_t vtable, uint32_t mesh_at = 4) {
    const uint32_t iter = t_ctx->esp - 0xC;  // the game's sub esp, 0xc
    at<uint32_t>(iter, mesh_at) = mesh;
    at<uint32_t>(iter, 12 - mesh_at) = 0;
    at<uint32_t>(iter, 0) = vtable;
    StackDepth frame(0xC);
    at<uint32_t>(out, 0) = CallRegs(title_global<uint32_t>(vtable + 4), {{&X86Context::ecx, iter}}, {});
    return out;
}

// a class's shaders made from its programs: `count` pixel shaders (4 bytes each), or vertex shaders (8 bytes each,
// with the vertex declaration)
void Shader_InitPixelShaders(uint32_t shaders, uint32_t programs, uint32_t count) {
    for (uint32_t i = 0; i < count; i++) nglPixelShader_Init(shaders + i * 4, at<uint32_t>(programs, i * 4));
}
void Shader_InitVertexShaders(uint32_t shaders, uint32_t programs, uint32_t count, uint32_t declaration) {
    for (uint32_t i = 0; i < count; i++) nglVertexShader_Init(shaders + i * 8, declaration, at<uint32_t>(programs, i * 4));
}

}  // namespace decomp

// the simple instance shader's init: nothing on this build
DECOMP_FUNC(000462F0) { decomp::ReturnCdecl(ctx); }

// the debug view mode and mip level: cdecl; eax the value
DECOMP_FUNC(00045610) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::R_SetDebugViewMode(ctx.eax);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00045620) {
    ctx.eax = decomp::R_GetDebugViewMode();
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00045630) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::R_SetTextureMip(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the ocean's setters: cdecl (set, value) or (set, x, y) or (set, wave, value); eax the set's offset (or its wave's
// index), ecx the wave, xmm0 the last value as the game's movss leaves it
namespace {
void Movss(X86Context& ctx, uint32_t value) { ctx.xmm[0].u[0] = value, ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0; }
void OceanWave(X86Context& ctx, uint32_t table) {
    ctx.ecx = decomp::Arg(ctx, 1);
    ctx.eax = decomp::Arg(ctx, 0) * 0x34 + ctx.ecx;
    Movss(ctx, decomp::Arg(ctx, 2));
    decomp::cdOcean_SetWaveValue(table, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
}
}  // namespace
DECOMP_FUNC(00044BC0) {
    ctx.eax = decomp::Arg(ctx, 0) * 0xD0;
    Movss(ctx, decomp::Arg(ctx, 1));
    decomp::cdOcean_SetBaseHeight(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00044BE0) {
    ctx.eax = decomp::Arg(ctx, 0) * 0xD0;
    Movss(ctx, decomp::Arg(ctx, 2));
    decomp::cdOcean_SetWaveSetVec04(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00044DF0) {  // cdOcean_SetWaveDirection
    OceanWave(ctx, 0x00901BA0);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00044E10) {  // cdOcean_SetWaveFalloff
    OceanWave(ctx, 0x00901BB0);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00044E30) {  // cdOcean_SetWaveLength
    OceanWave(ctx, 0x00901BC0);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00044E50) {  // cdOcean_SetWaveAmplitude
    OceanWave(ctx, 0x00901BD0);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00044E70) {  // cdOcean_SetWavePhase
    OceanWave(ctx, 0x00901BE0);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00044E90) {  // cdOcean_SetWaveSpeed
    OceanWave(ctx, 0x00901BF0);
    decomp::ReturnCdecl(ctx);
}

// the shader names: the string on the stack (ret 4) given its text; eax the string
DECOMP_FUNC(00046DD0) {  // cdDebug_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B3EF0);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00047650) {  // ShaderPCUV_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B4188);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00047E80) {  // cdGunSight_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B4410);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(000485C0) {  // cdGun_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B46EC);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(000490D0) {  // cdGlass_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B49B4);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004A940) {  // cdSimpleAlpha_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B4C9C);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004B0C0) {  // cdPropeller_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B4F7C);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004B880) {  // cdDecal_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B524C);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004BFA0) {  // cdChar_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x008329A0);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004C6C0) {  // cdPrelit_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B57EC);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004D090) {  // cdAirplaneMetal_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B5ABC);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004D8C0) {  // cdSimpleUVAnim_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B5D9C);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004DF90) {  // cdSimplePrelit_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B607C);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004E6F0) {  // cdSimple_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B635C);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004EA10) {  // cdOcean_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B665C);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004EB60) {  // cdRiver_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B6688);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(000514F0) {  // cdWater_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B6BFC);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(000526E0) {  // cdWorldBlend_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B6ECC);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00052E80) {  // cdWorldVertexLit_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B71BC);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00054000) {  // cdWorld_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B749C);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(000546E0) {  // cdBackground_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B776C);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00055310) {  // cdSky_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B7A48);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00069B00) {  // nglEmpty_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007BDF78);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0007B780) {  // nglDebugShader_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007C19E4);
    ctx.esp += 4 + 4;
}

// the shaders' switches: al and cl as the game's code leaves them
DECOMP_FUNC(00046300) {  // cdSimpleInstance_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8E, 0x02)), decomp::SetLowByte(ctx.ecx, 0x02);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00046890) {  // cdDebug_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8C, 0x08)), decomp::SetLowByte(ctx.ecx, 0x08);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00047A30) {  // cdGunSight_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8D, 0x02)), decomp::SetLowByte(ctx.ecx, 0x02);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00048240) {  // cdGun_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8D, 0x01)), decomp::SetLowByte(ctx.ecx, 0x01);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00048900) {  // cdGlass_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8C, 0x40)), decomp::SetLowByte(ctx.ecx, 0x40);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00049B70) {  // cdSimpleAlpha_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8E, 0x01)), decomp::SetLowByte(ctx.ecx, 0x01);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004AC80) {  // cdPropeller_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8D, 0x40)), decomp::SetLowByte(ctx.ecx, 0x40);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004B400) {  // cdDecal_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8C, 0x10)), decomp::SetLowByte(ctx.ecx, 0x10);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004BBA0) {  // cdChar_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8C, 0x04)), decomp::SetLowByte(ctx.ecx, 0x04);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004C2E0) {  // cdPrelit_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8D, 0x20)), decomp::SetLowByte(ctx.ecx, 0x20);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004CA50) {  // cdAirplaneMetal_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8C, 0x01)), decomp::SetLowByte(ctx.ecx, 0x01);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004D3E0) {  // cdSimpleUVAnim_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8E, 0x08)), decomp::SetLowByte(ctx.ecx, 0x08);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004DC00) {  // cdSimplePrelit_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8E, 0x04)), decomp::SetLowByte(ctx.ecx, 0x04);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004E2F0) {  // cdSimple_Toggle
    const uint8_t flags = decomp::Shader_Toggle(0x00901E8D, 0x80);  // al the old flags inverted, cl the new
    decomp::SetLowByte(ctx.eax, uint8_t(~(flags ^ 0x80))), decomp::SetLowByte(ctx.ecx, flags);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004E880) {  // cdRiver_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8D, 0x10)), decomp::SetLowByte(ctx.ecx, 0x10);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004EF60) {  // cdOcean_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8D, 0x04)), decomp::SetLowByte(ctx.ecx, 0x04);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000510E0) {  // cdWater_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8E, 0x20)), decomp::SetLowByte(ctx.ecx, 0x20);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00051870) {  // cdWorldBlend_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8E, 0x40)), decomp::SetLowByte(ctx.ecx, 0x40);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00052AF0) {  // cdWorldVertexLit_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8F, 0x01)), decomp::SetLowByte(ctx.ecx, 0x01);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000531A0) {  // cdWorld_Toggle
    const uint8_t flags = decomp::Shader_Toggle(0x00901E8E, 0x80);  // al the old flags inverted, cl the new
    decomp::SetLowByte(ctx.eax, uint8_t(~(flags ^ 0x80))), decomp::SetLowByte(ctx.ecx, flags);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00054340) {  // cdBackground_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8C, 0x02)), decomp::SetLowByte(ctx.ecx, 0x02);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00054A00) {  // cdSky_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8E, 0x10)), decomp::SetLowByte(ctx.ecx, 0x10);
    decomp::ReturnCdecl(ctx);
}

// the shader classes' draws: the class in ecx (unused), (mesh node, section, material) on the stack (ret 0xc)
DECOMP_FUNC(000468B0) {  // cdDebug_AddToList
    decomp::cdDebug_AddToList(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(000474E0) {  // ShaderPCUV_AddToList
    decomp::ShaderPCUV_AddToList(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(000479B0) {  // cdGunSight_AddToList
    decomp::Shader_AddOpaqueByClass(0x00901E8D, 0x02, 0x007B43E4, 0x18, 0x00901ED4, 0, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(000481C0) {  // cdGun_AddToList
    decomp::Shader_AddOpaqueByClass(0x00901E8D, 0x01, 0x007B46C0, 0x18, 0x00901EDC, 0, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(00049150) {  // cdGlass_AddToList
    decomp::cdGlass_AddToList(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(0004A7E0) {  // cdSimpleAlpha_AddToList
    decomp::Shader_AddTranslucent(0x00901E8E, 0x01, 0x007B4C70, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(0004B000) {  // cdPropeller_AddToList
    decomp::Shader_AddTranslucent(0x00901E8D, 0x40, 0x007B4F50, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(0004B420) {  // cdDecal_AddToList
    decomp::Shader_AddOpaqueByClass(0x00901E8C, 0x10, 0x007B5220, 0x18, 0x00901F00, 0x80000000, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(0004BBC0) {  // cdChar_AddToList
    decomp::Shader_AddOpaqueByClass(0x00901E8C, 0x04, 0x007B54F0, 0x18, 0x00901F08, 0, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(0004C300) {  // cdPrelit_AddToList
    decomp::Shader_AddOpaqueByClass(0x00901E8D, 0x20, 0x007B57C0, 0x18, 0x00901F10, 0, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(0004CA70) {  // cdAirplaneMetal_AddToList
    decomp::Shader_AddOpaqueByClass(0x00901E8C, 0x01, 0x007B5A90, 0x18, 0x00901F18, 0, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(0004D4A0) {  // cdSimpleUVAnim_AddToList
    decomp::Shader_AddOpaqueByClass(0x00901E8E, 0x08, 0x007B5D70, 0x60, 0x00901F20, 0, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(0004DC20) {  // cdSimplePrelit_AddToList
    decomp::Shader_AddOpaqueByClass(0x00901E8E, 0x04, 0x007B6050, 0x18, 0x00901F28, 0, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(0004E310) {  // cdSimple_AddToList
    decomp::Shader_AddOpaqueByClass(0x00901E8D, 0x80, 0x007B6330, 0x18, 0x00901F30, 0, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(0004E810) {  // cdRiver_AddToList
    decomp::Shader_AddOpaqueWater(0x00901E8D, 0x10, 0x007B661C, 0xFFFFFFFE, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(0004EEF0) {  // cdOcean_AddToList
    decomp::Shader_AddOpaqueWater(0x00901E8D, 0x04, 0x007B6600, 0xFFFFFFFE, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(00051070) {  // cdWater_AddToList
    decomp::Shader_AddOpaqueWater(0x00901E8E, 0x20, 0x007B6BD0, 0xFFFFFFFF, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(00051970) {  // cdWorldBlend_AddToList
    decomp::cdWorldBlend_AddToList(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(000532A0) {  // cdWorld_AddToList
    decomp::cdWorld_AddToList(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(00052B10) {  // cdWorldVertexLit_AddToList
    decomp::Shader_AddOpaqueByClass(0x00901E8F, 0x01, 0x007B7190, 0x18, 0x00901F60, 0, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(00054360) {  // cdBackground_AddToList
    decomp::Shader_AddOpaqueByClass(0x00901E8C, 0x02, 0x007B7740, 0x18, 0x00901F78, 0, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(00055330) {  // cdSky_AddToList
    decomp::cdSky_AddToList(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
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
DECOMP_FUNC(00047ED0) {  // cdGunSightVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B444C, 0x007B4430);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00048630) {  // cdGunVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B4724, 0x007B4708);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00049220) {  // cdGlassVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B49F4, 0x007B49D8);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004A990) {  // cdSimpleAlphaVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B4CDC, 0x007B4CC0);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004B110) {  // cdPropellerVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B4FB8, 0x007B4F9C);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004B8D0) {  // cdDecalVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B5284, 0x007B5268);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004C010) {  // cdCharVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B554C, 0x007B5530);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004C780) {  // cdPrelitVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B5828, 0x007B580C);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004D110) {  // cdAirplaneMetalVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B5AFC, 0x007B5AE0);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004D910) {  // cdSimpleUVAnimVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B5DDC, 0x007B5DC0);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004E000) {  // cdSimplePrelitVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B60BC, 0x007B60A0);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004E760) {  // cdSimpleVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B6398, 0x007B637C);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004EBB0) {  // cdRiverVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B66C0, 0x007B66A4);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00050D80) {  // cdOceanVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B6960, 0x007B6944);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000515A0) {  // cdWaterVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B6C34, 0x007B6C18);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000527E0) {  // cdWorldBlendVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B6F0C, 0x007B6EF0);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00052ED0) {  // cdWorldVertexLitVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B7200, 0x007B71E4);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00054050) {  // cdWorldVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B74D4, 0x007B74B8);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00054730) {  // cdBackgroundVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B77AC, 0x007B7790);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00055400) {  // cdSkyVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B7A88, 0x007B7A6C);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0006E920) {  // nglDebugMeshVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00011040, 0x007BE7C0, 0x007BE7D8);
    decomp::ReturnCdecl(ctx);
}

// the classes' new vertex iterators: ecx the mesh, the iterator pointer's address on the stack (ret 4); eax that address
DECOMP_FUNC(0001F0F0) {  // nglPosMaterial_CreateVertexWriter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x0083273C, 8);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00047EA0) {  // cdGunSight_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B4430);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00048600) {  // cdGun_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B4708);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(000491F0) {  // cdGlass_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B49D8);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004A960) {  // cdSimpleAlpha_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B4CC0);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004B0E0) {  // cdPropeller_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B4F9C);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004B8A0) {  // cdDecal_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B5268);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004BFE0) {  // cdChar_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B5530);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004C750) {  // cdPrelit_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B580C);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004D0E0) {  // cdAirplaneMetal_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B5AE0);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004D8E0) {  // cdSimpleUVAnim_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B5DC0);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004DFD0) {  // cdSimplePrelit_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B60A0);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004E730) {  // cdSimple_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B637C);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004EB80) {  // cdRiver_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B66A4);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00051570) {  // cdWater_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B6C18);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(000527B0) {  // cdWorldBlend_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B6EF0);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00052EA0) {  // cdWorldVertexLit_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B71E4);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00054020) {  // cdWorld_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B74B8);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00054700) {  // cdBackground_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B7790);
    ctx.esp += 4 + 4;
}

// the classes' shader tables filled from their program tables (cdecl; the vertex ones take the declaration);
// eax and ecx (and edx) as the last nglPixelShader_Init or nglVertexShader_Init leaves them
DECOMP_FUNC(00049060) {  // cdGlass_InitVertexShaders
    const uint32_t declaration = decomp::Arg(ctx, 0);
    decomp::Shader_InitVertexShaders(0x00901FD8, 0x0089A6DC, 4, declaration);
    ctx.eax = 0x00901FF0, ctx.ecx = decomp::title_global<uint32_t>(0x0089A6E8), ctx.edx = declaration;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000490A0) {  // cdGlass_InitPixelShaders
    decomp::Shader_InitPixelShaders(0x00901FD0, 0x0089A8D0, 2);
    ctx.eax = decomp::title_global<uint32_t>(0x0089A8D4), ctx.ecx = 0x00901FD4;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004A8A0) {  // cdSimpleAlpha_InitVertexShaders
    const uint32_t declaration = decomp::Arg(ctx, 0);
    decomp::Shader_InitVertexShaders(0x00902000, 0x0089ABDC, 2, declaration);
    ctx.eax = 0x00902008, ctx.ecx = decomp::title_global<uint32_t>(0x0089ABE0), ctx.edx = declaration;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004A8E0) {  // cdSimpleAlpha_InitPixelShaders
    decomp::Shader_InitPixelShaders(0x00902010, 0x0089ADC8, 2);
    ctx.eax = decomp::title_global<uint32_t>(0x0089ADCC), ctx.ecx = 0x00902014;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004A910) {  // cdSimpleAlpha_InitPixelShaders2
    decomp::Shader_InitPixelShaders(0x00902018, 0x0089AFB0, 2);
    ctx.eax = decomp::title_global<uint32_t>(0x0089AFB4), ctx.ecx = 0x0090201C;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004E7C0) {  // cdRiver_InitPixelShaders
    decomp::Shader_InitPixelShaders(0x009020C8, 0x0089D8F8, 8);
    ctx.eax = decomp::title_global<uint32_t>(0x0089D914), ctx.ecx = 0x009020E4;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000508E0) {  // cdOcean_InitPixelShaders
    decomp::Shader_InitPixelShaders(0x009020F4, 0x0089E588, 8);
    ctx.eax = decomp::title_global<uint32_t>(0x0089E5A4), ctx.ecx = 0x00902110;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00052600) {  // cdWorldBlend_InitVertexShaders
    const uint32_t declaration = decomp::Arg(ctx, 0);
    decomp::Shader_InitVertexShaders(0x009021B4, 0x0089EC3C, 2, declaration);
    ctx.eax = 0x009021BC, ctx.ecx = decomp::title_global<uint32_t>(0x0089EC40), ctx.edx = declaration;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00052640) {  // cdWorldBlend_InitVertexShaders2
    const uint32_t declaration = decomp::Arg(ctx, 0);
    decomp::Shader_InitVertexShaders(0x009021C4, 0x0089F084, 2, declaration);
    ctx.eax = 0x009021CC, ctx.ecx = decomp::title_global<uint32_t>(0x0089F088), ctx.edx = declaration;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00052680) {  // cdWorldBlend_InitPixelShaders
    decomp::Shader_InitPixelShaders(0x009021D4, 0x0089F450, 4);
    ctx.eax = decomp::title_global<uint32_t>(0x0089F45C), ctx.ecx = 0x009021E0;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000526B0) {  // cdWorldBlend_InitPixelShaders2
    decomp::Shader_InitPixelShaders(0x009021E4, 0x0089F640, 2);
    ctx.eax = decomp::title_global<uint32_t>(0x0089F644), ctx.ecx = 0x009021E8;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00053F20) {  // cdWorld_InitVertexShaders
    const uint32_t declaration = decomp::Arg(ctx, 0);
    decomp::Shader_InitVertexShaders(0x00902208, 0x0089FC4C, 2, declaration);
    ctx.eax = 0x00902210, ctx.ecx = decomp::title_global<uint32_t>(0x0089FC50), ctx.edx = declaration;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00053F60) {  // cdWorld_InitVertexShaders2
    const uint32_t declaration = decomp::Arg(ctx, 0);
    decomp::Shader_InitVertexShaders(0x0090221C, 0x008A0094, 2, declaration);
    ctx.eax = 0x00902224, ctx.ecx = decomp::title_global<uint32_t>(0x008A0098), ctx.edx = declaration;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00053FA0) {  // cdWorld_InitPixelShaders
    decomp::Shader_InitPixelShaders(0x0090222C, 0x008A0460, 4);
    ctx.eax = decomp::title_global<uint32_t>(0x008A046C), ctx.ecx = 0x00902238;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00053FD0) {  // cdWorld_InitPixelShaders2
    decomp::Shader_InitPixelShaders(0x0090223C, 0x008A0650, 2);
    ctx.eax = decomp::title_global<uint32_t>(0x008A0654), ctx.ecx = 0x00902240;
    decomp::ReturnCdecl(ctx);
}

// The ocean's wave set defaults and resets, its vector setters, and a length-bounded string compare.
namespace decomp {

// an ocean wave set (ecx) given its defaults: +0 (0, c, c, 0) with c the constant at 0x0083eb24; the 4-float
// vectors at +0x10, +0x20, +0x50, +0x60, +0x70, +0xa0, +0xb0, +0xc0 the vector at 0x007b32d0; +0x80 and +0x90 the
// one at 0x007b3290; +0x30 and +0x40 four copies of the constant at 0x0083f194
void cdOcean_WaveSet_SetDefaults(uint32_t set) {
    const uint32_t c = title_global<uint32_t>(0x0083EB24);
    at<uint32_t>(set, 0) = 0;
    at<uint32_t>(set, 4) = c;
    at<uint32_t>(set, 8) = c;
    at<uint32_t>(set, 0xC) = 0;
    const uint32_t splat = title_global<uint32_t>(0x0083F194);
    const uint32_t from[12] = {0x007B32D0, 0x007B32D0, 0, 0, 0x007B32D0, 0x007B32D0, 0x007B32D0, 0x007B3290, 0x007B3290,
                               0x007B32D0, 0x007B32D0, 0x007B32D0};
    for (uint32_t v = 0; v < 12; v++) {
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(set, 0x10 + v * 0x10 + i * 4) = from[v] ? title_global<uint32_t>(from[v] + i * 4) : splat;
    }
}

// the ocean's four wave sets (0x00901b30, 0xd0 bytes each) given their defaults
void cdOcean_ResetWaveSets() {
    for (uint32_t set = kWaveSets; set < 0x00901E70; set += 0xD0) cdOcean_WaveSet_SetDefaults(set);
}

// a wave set's pair of floats at `base` + which * 8 (which 0..count-1; any other is ignored). Returns whether set
bool cdOcean_SetWaveSetPair(uint32_t base, uint32_t count, uint32_t set, uint32_t which, uint32_t x, uint32_t y) {
    if (which >= count) return false;
    at<uint32_t>(base + which * 8, set * 0xD0) = x;
    at<uint32_t>(base + which * 8 + 4, set * 0xD0) = y;
    return true;
}

// whether two strings with lengths match: lengths equal (or the second negative, unknown) and the first `len_a`
// bytes the same
bool Str_EqualN(uint32_t a, int32_t len_a, uint32_t b, int32_t len_b) {
    if (len_a != len_b && len_b >= 0) return false;
    for (uint32_t i = 0, n = uint32_t(len_a); n != 0; i++, n--) {
        if (at<uint8_t>(a, i) != at<uint8_t>(b, i)) return false;
    }
    return true;
}

}  // namespace decomp

// cdOcean_WaveSet_SetDefaults (ecx the set): eax and edx the last two words of 0x007b32d0, ecx the set + 0xc0, xmm0
// four copies of 0x0083f194, xmm1 0x0083eb24
static void WaveSetDefaultsRegs(X86Context& ctx, uint32_t set) {
    ctx.eax = decomp::title_global<uint32_t>(0x007B32D8), ctx.edx = decomp::title_global<uint32_t>(0x007B32DC);
    ctx.ecx = set + 0xC0;
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = decomp::title_global<uint32_t>(0x0083F194);
    ctx.xmm[1].u[0] = decomp::title_global<uint32_t>(0x0083EB24), ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
}
DECOMP_FUNC(000449B0) {
    const uint32_t set = ctx.ecx;
    decomp::cdOcean_WaveSet_SetDefaults(set);
    WaveSetDefaultsRegs(ctx, set);
    decomp::ReturnCdecl(ctx);
}

// cdOcean_ResetWaveSets: the registers as the last set's defaults leave them
DECOMP_FUNC(00044EB0) {
    decomp::cdOcean_ResetWaveSets();
    WaveSetDefaultsRegs(ctx, 0x00901E70 - 0xD0);
    decomp::ReturnCdecl(ctx);
}

// the ocean's pair setters (set, which, x, y; cdecl): set, eax the set's offset and xmm0 y; ignored, eax which - 2
// (the three-way ones, as their switch leaves it) or which, xmm0 unchanged
static void OceanPair(X86Context& ctx, uint32_t base, uint32_t count) {
    const uint32_t set = decomp::Arg(ctx, 0), which = decomp::Arg(ctx, 1), y = decomp::Arg(ctx, 3);
    if (decomp::cdOcean_SetWaveSetPair(base, count, set, which, decomp::Arg(ctx, 2), y)) {
        ctx.eax = set * 0xD0;
        ctx.xmm[0].u[0] = y, ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    } else {
        ctx.eax = count == 3 ? which - 2 : which;
    }
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00044C10) { OceanPair(ctx, 0x00901B40, 3); }  // cdOcean_SetWaveSetVec10
DECOMP_FUNC(00044CA0) { OceanPair(ctx, 0x00901B60, 3); }  // cdOcean_SetWaveSetVec30
DECOMP_FUNC(00044D30) { OceanPair(ctx, 0x00901B80, 4); }  // cdOcean_SetWaveOrigin

// Str_EqualN (a, len_a, b, len_b; cdecl): al the answer; eax's upper bytes those of len_b (lengths differ) or of the
// pointer past the last byte compared, cl and dl the last bytes compared
DECOMP_FUNC(000442A0) {
    using decomp::Arg;
    const uint32_t a = Arg(ctx, 0), b = Arg(ctx, 2);
    const int32_t len_a = int32_t(Arg(ctx, 1)), len_b = int32_t(Arg(ctx, 3));
    const bool equal = decomp::Str_EqualN(a, len_a, b, len_b);
    if (len_a != len_b && len_b >= 0) {
        ctx.eax = uint32_t(len_b) & ~0xFFu;
    } else {
        uint32_t i = 0;
        if (len_a != 0) {
            // the bytes compared up to and with the first that differs (all of them when none does)
            do {
                ctx.ecx = (ctx.ecx & ~0xFFu) | decomp::at<uint8_t>(a, i);
                ctx.edx = (ctx.edx & ~0xFFu) | decomp::at<uint8_t>(b, i);
                i++;
            } while (uint8_t(ctx.ecx) == uint8_t(ctx.edx) && uint32_t(len_a) - i != 0);
        }
        ctx.eax = ((a + i) & ~0xFFu) | (equal ? 1 : 0);
    }
    decomp::ReturnCdecl(ctx);
}

// The shader cache's random level and cdSimpleAlpha's debug pulse colour clamp.
namespace decomp {

uint32_t nglSkipList_RandomLevel(uint32_t bits, uint32_t left);  // ngl.cpp

// cdSimpleAlpha's debug pulse colour (four floats at 0x0089b020) each clamped to 0 .. the constant at 0x007b4c68
// (a NaN kept). Returns the four
void cdSimpleAlpha_ClampDebugPulse(float out[4]) {
    const float top = g(0x007B4C68);
    for (uint32_t i = 0; i < 4; i++) {
        float v = title_global<float>(0x0089B020 + i * 4);
        if (0.0f > v) v = 0.0f;
        else if (v > top) v = top;
        out[i] = v;
    }
    for (uint32_t i = 0; i < 4; i++) title_global<float>(0x0089B020 + i * 4) = out[i];
}

}  // namespace decomp

// ShaderCache_RandomLevel (ecx the cache: pairs left +8, bits +0xc): eax the level
DECOMP_FUNC(00093C30) {
    ctx.eax = decomp::nglSkipList_RandomLevel(ctx.ecx + 0xC, ctx.ecx + 8);
    decomp::ReturnCdecl(ctx);
}

// cdSimpleAlpha_ClampDebugPulse: xmm0 the fourth, xmm1 0, xmm2 the first, xmm5 the second, xmm4 the third, xmm3 the
// fourth as it was
DECOMP_FUNC(00049C30) {
    const uint32_t fourth = decomp::title_global<uint32_t>(0x0089B02C);
    float v[4];
    decomp::cdSimpleAlpha_ClampDebugPulse(v);
    X86Xmm* const regs[4] = {&ctx.xmm[2], &ctx.xmm[5], &ctx.xmm[4], &ctx.xmm[0]};
    for (int i = 0; i < 4; i++) regs[i]->u[0] = decomp::Bits(v[i]), regs[i]->u[1] = regs[i]->u[2] = regs[i]->u[3] = 0;
    for (int i = 0; i < 4; i++) ctx.xmm[1].u[i] = 0;
    ctx.xmm[3].u[0] = fourth, ctx.xmm[3].u[1] = ctx.xmm[3].u[2] = ctx.xmm[3].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// Two shaders' materials set up: cdDebug's and ShaderPCUV's.
namespace decomp {

// a cdDebug material: its shader (+4) the cdDebug shader (0x00901ec4), its other words (+0, +8 .. +0x14) 0
void cdDebug_InitMaterial(uint32_t material) {
    at<uint32_t>(material, 0) = 0;
    at<uint32_t>(material, 4) = title_global<uint32_t>(0x00901EC4);
    for (uint32_t off = 8; off <= 0x14; off += 4) at<uint32_t>(material, off) = 0;
}

// a ShaderPCUV material: its three parameters at +0x1c, +0x20, +0x24 and its shader (+4) ShaderPCUV's (0x00901ecc)
void ShaderPCUV_InitMaterial(uint32_t material, uint32_t a, uint32_t b, uint32_t c) {
    at<uint32_t>(material, 0x1C) = a;
    at<uint32_t>(material, 0x20) = b;
    at<uint32_t>(material, 0x24) = c;
    at<uint32_t>(material, 4) = title_global<uint32_t>(0x00901ECC);
}

}  // namespace decomp

// cdDebug_InitMaterial (ecx the material): eax the material, ecx 0, edx the shader
DECOMP_FUNC(00046870) {
    const uint32_t material = ctx.ecx;
    decomp::cdDebug_InitMaterial(material);
    ctx.eax = material, ctx.ecx = 0, ctx.edx = decomp::at<uint32_t>(material, 4);
    decomp::ReturnCdecl(ctx);
}

// ShaderPCUV_InitMaterial (ecx the material; a, b, c; ret 0xc): eax the material, ecx c, edx the shader
DECOMP_FUNC(00047200) {
    const uint32_t material = ctx.ecx, c = decomp::Arg(ctx, 2);
    decomp::ShaderPCUV_InitMaterial(material, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), c);
    ctx.eax = material, ctx.ecx = c, ctx.edx = decomp::at<uint32_t>(material, 4);
    ctx.esp += 4 + 0xC;
}

// An animated texture's frame picked for the current frame.
namespace decomp {

// the texture frame (0x009026fc) of a shader's material (`self` +0xc; its frame set at +0x8c: a 64-bit mask of the
// frames it has, then the frames from +8): the one for the frame index at 0x00902918 when the mask has it (the
// index's bit as the game's code tests it: 1 << (index & 31) sign-extended to 64 bits), else the current scene's
// default texture (+0x3d4)
uint32_t nglSetTextureAnimFrame(uint32_t self) {
    const uint32_t set = at<uint32_t>(at<uint32_t>(self, 0xC), 0x8C);
    const uint32_t index = title_global<uint32_t>(0x00902918);
    const uint32_t lo = 1u << (index & 31), hi = int32_t(lo) < 0 ? 0xFFFFFFFFu : 0;
    uint32_t frame;
    if ((at<uint32_t>(set, 0) & lo) == lo && (at<uint32_t>(set, 4) & hi) == hi) {
        frame = at<uint32_t>(set, 8 + index * 4);
    } else {
        frame = at<uint32_t>(title_global<uint32_t>(0x0090259C), 0x3D4);
    }
    title_global<uint32_t>(0x009026FC) = frame;
    return frame;
}

}  // namespace decomp

// nglSetTextureAnimFrame (ecx the shader): with the frame: eax the frame, ecx the index, edx the mask's high word;
// without: eax the mask's low word, ecx the scene, edx the texture
DECOMP_FUNC(000476B0) {
    const uint32_t index = decomp::title_global<uint32_t>(0x00902918);
    const uint32_t lo = 1u << (index & 31), hi = int32_t(lo) < 0 ? 0xFFFFFFFFu : 0;
    const uint32_t set = decomp::at<uint32_t>(decomp::at<uint32_t>(ctx.ecx, 0xC), 0x8C);
    const bool has = (decomp::at<uint32_t>(set, 0) & lo) == lo && (decomp::at<uint32_t>(set, 4) & hi) == hi;
    const uint32_t frame = decomp::nglSetTextureAnimFrame(ctx.ecx);
    if (has) ctx.eax = frame, ctx.ecx = index, ctx.edx = hi;
    else ctx.eax = lo, ctx.ecx = decomp::title_global<uint32_t>(0x0090259C), ctx.edx = frame;
    decomp::ReturnCdecl(ctx);
}

// A shader's per-scene parameters: the material (+0xc) has at +0x8c a table: two mask words, then one entry per scene
// index (0x00902908); an entry is used when the index's bit is set in the mask (the bit as a 64-bit sign-extended pair).
namespace decomp {
namespace {

// the parameter entry of a shader (`self`) for the current scene index; `found` whether its bit is set. (The game's
// second test, a repeat of the first, falls back to the shader itself.)
uint32_t SceneParam(uint32_t self, bool& found, uint32_t& lo, uint32_t& hi) {
    const uint32_t set = at<uint32_t>(at<uint32_t>(self, 0xC), 0x8C);
    const uint32_t index = title_global<uint32_t>(0x00902908);
    lo = 1u << (index & 31), hi = int32_t(lo) < 0 ? 0xFFFFFFFFu : 0;
    found = (at<uint32_t>(set, 0) & lo) == lo && (at<uint32_t>(set, 4) & hi) == hi;
    return found ? at<uint32_t>(set, 8 + index * 4) : 0;
}

}  // namespace

// cdSimpleUVAnim_GetUVParams: the UV animation's four parameters (the entry's +0x30) into `out`, the defaults at
// 0x007b5b80 without an entry. Returns the last word copied
uint32_t cdSimpleUVAnim_GetUVParams(uint32_t self, uint32_t out) {
    bool found;
    uint32_t lo, hi;
    const uint32_t entry = SceneParam(self, found, lo, hi);
    const uint32_t src = found && entry ? entry + 0x30 : 0x007B5B80;
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, i) = at<uint32_t>(src, i);
    return at<uint32_t>(src, 0xC);
}

// cdDebug_GetSortInfo: how a debug-shaded node sorts (out: +0 translucent, +4 the key): its colour (the entry's four
// floats, white without one) opaque (alpha 1): the opaque list's key (0x00901ec4 +8); else translucent at its view
// depth (nglNode_ViewDepth 0x46df0). eax, ecx and edx as the game leaves them on the opaque path
void cdDebug_GetSortInfo(uint32_t self, uint32_t out, uint32_t& eax, uint32_t& ecx, uint32_t& edx) {
    X86Context& ctx = *t_ctx;
    bool found;
    uint32_t lo, hi;
    const uint32_t entry = SceneParam(self, found, lo, hi);
    const float alpha = found ? at<float>(entry, 0xC) : g(0x0083EB20);
    if (alpha == g(0x0083EB20)) {
        at<uint32_t>(out, 0) = 0;
        ecx = title_global<uint32_t>(0x00901EC4);
        edx = at<uint32_t>(ecx, 8);
        at<uint32_t>(out, 4) = edx;
        eax = out;
    } else {
        at<uint32_t>(out, 0) = 1;
        CallReg(&X86Context::ecx, self, 0x00046DF0, {});
        at<float>(out, 4) = float(ctx.st[ctx.top & 7]);
        x87_pop(ctx);
    }
}

// cdSimpleAlpha_PulseColor: a colour (ecx) pulsed by a sine (the time in xmm1, times the rate and 0x0083edac, through
// the game's SSE sine polynomial): p = (sin + 1) / 2; the rgb blended toward white by 1 - v (v from `rgb_lo` to
// `rgb_hi` by p, clamped to 0..1) and the alpha scaled by w (from `a_lo` to `a_hi`, clamped), into `out` (eax)
void cdSimpleAlpha_PulseColor(uint32_t out, uint32_t color, float time, float rgb_lo, float rgb_hi, float a_lo,
                              float a_hi, float rate) {
    auto c = [](uint32_t a) { return title_global<float>(a); };
    auto bits = [](uint32_t a) { return title_global<uint32_t>(a); };
    float x = time * rate;
    x = x * c(0x0083EDAC);
    // the sine polynomial, lane 0
    const uint32_t mask = bits(0x007B4A10);
    float y = std::bit_cast<float>(mask ^ (Bits(x) & ~mask));
    y = y * c(0x007B4B40);
    float r = y - c(0x00898220);
    r = r + c(0x00898220);
    r = r - y;
    r = r - c(0x007B4B50);
    float t = std::bit_cast<float>(Bits(r) & ~mask);
    t = t - c(0x007B4B60);
    const float t2 = t * t;
    const float t4 = t2 * t2;
    const float t3 = t * t2;
    const float t5 = t * t4;
    float s = t5 * t4;
    s = s * c(0x007B4BB0);
    float u = t3 * t4;
    u = u * c(0x007B4BA0);
    s = s + u;
    u = t5 * c(0x007B4B90);
    s = s + u;
    u = t3 * c(0x007B4B80);
    s = s + u;
    u = t * c(0x007B4B70);
    s = s + u;
    const float one = c(0x007B4C68);
    float p = s + one;
    p = p * c(0x0083EB24);
    auto blend = [&](float lo, float hi) {
        float v = hi - lo;
        v = v * p;
        v = v + lo;
        if (0.0f > v) v = 0.0f;
        else if (v > one) v = one;
        return v;
    };
    const float v = blend(rgb_lo, rgb_hi);
    const float inv = one - v;
    float rgb[3];
    for (int i = 0; i < 3; i++) {
        const float m = v * at<float>(color, i * 4);
        rgb[i] = m + inv;
    }
    const float w = blend(a_lo, a_hi);
    const float a = w * at<float>(color, 0xC);
    for (int i = 0; i < 3; i++) at<float>(out, i * 4) = rgb[i];
    at<float>(out, 0xC) = a;
}

// cdOcean_LoadWaveSet: the wave set (eax, 0xd0 bytes each from 0x901b30) copied into the ocean's live parameters:
// each word of the set to its own global (the game's table of 47 moves, in its order)
void cdOcean_LoadWaveSet(uint32_t index) {
    static constexpr uint32_t kMoves[47][2] = {
        {0x00, 0x00902134}, {0x04, 0x0089E6DC}, {0x08, 0x0089E6E0}, {0x10, 0x00902138}, {0x14, 0x0090213C},
        {0x18, 0x00902140}, {0x1C, 0x00902144}, {0x20, 0x00902148}, {0x24, 0x0090214C}, {0x30, 0x0089E6E4},
        {0x34, 0x0089E6E8}, {0x38, 0x0089E6EC}, {0x3C, 0x0089E6F0}, {0x40, 0x0089E6F4}, {0x44, 0x0089E6F8},
        {0x50, 0x00902150}, {0x54, 0x00902154}, {0x58, 0x00902158}, {0x5C, 0x0090215C}, {0x60, 0x00902160},
        {0x64, 0x00902164}, {0x68, 0x00902168}, {0x6C, 0x0090216C}, {0x70, 0x00902170}, {0x74, 0x00902174},
        {0x78, 0x00902178}, {0x7C, 0x0090217C}, {0x80, 0x0089E6FC}, {0x84, 0x0089E700}, {0x88, 0x0089E704},
        {0x8C, 0x0089E708}, {0x90, 0x0089E70C}, {0x94, 0x0089E710}, {0x98, 0x0089E714}, {0x9C, 0x0089E718},
        {0xA0, 0x00902180}, {0xA4, 0x00902184}, {0xA8, 0x00902188}, {0xAC, 0x0090218C}, {0xB0, 0x00902190},
        {0xB4, 0x00902194}, {0xB8, 0x00902198}, {0xBC, 0x0090219C}, {0xC0, 0x0089E71C}, {0xC4, 0x0089E720},
        {0xC8, 0x0089E724}, {0xCC, 0x0089E728},
    };
    const uint32_t set = index * 0xD0 + 0x00901B30;
    for (const auto& m : kMoves) title_global<uint32_t>(m[1]) = at<uint32_t>(set, m[0]);
}

}  // namespace decomp

// cdSimpleUVAnim_GetUVParams (ecx the shader, out; ret 4): eax the last word copied
DECOMP_FUNC(0004D560) {
    ctx.eax = decomp::cdSimpleUVAnim_GetUVParams(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// cdDebug_GetSortInfo (ecx the node, out; ret 4)
DECOMP_FUNC(00046BB0) {
    decomp::cdDebug_GetSortInfo(ctx.ecx, decomp::Arg(ctx, 0), ctx.eax, ctx.ecx, ctx.edx);
    ctx.esp += 4 + 4;
}

// cdSimpleAlpha_PulseColor (eax the out, ecx the colour, xmm1 the time; rgb_lo, rgb_hi, a_lo, a_hi, rate; cdecl)
DECOMP_FUNC(00049CD0) {
    using decomp::ArgF;
    decomp::cdSimpleAlpha_PulseColor(ctx.eax, ctx.ecx, ctx.xmm[1].f[0], ArgF(ctx, 0), ArgF(ctx, 1), ArgF(ctx, 2),
                                     ArgF(ctx, 3), ArgF(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

// cdOcean_LoadWaveSet (eax the set): eax the set's address, xmm0 its last word
DECOMP_FUNC(0004EF90) {
    decomp::cdOcean_LoadWaveSet(ctx.eax);
    ctx.eax = ctx.eax * 0xD0 + 0x00901B30;
    ctx.xmm[0].u[0] = decomp::at<uint32_t>(ctx.eax, 0xCC), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}
