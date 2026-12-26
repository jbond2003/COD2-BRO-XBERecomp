// Reference only, not compiled: the readable versions of functions of src/decomp/renderer/shaders.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

// cdSimpleInstance_AddInstance: a record (0x80 bytes) put last on a simple instance list (ecx: +0xc the count, +0x10
// the records): the matrix's 16 words, its third row replaced by the cross product of the first two (the game's
// shuffled SSE form), +0x40 the scale, +0x50 the colour, +0x60 the frame's first row and +0x70 its last row plus its
// second and third rows times 0x83ec24
void cdSimpleInstance_AddInstance(uint32_t list, uint32_t m, float scale, uint32_t color, uint32_t frame) {
    const uint32_t rec = (at<uint32_t>(list, 0xC) << 7) + at<uint32_t>(list, 0x10);
    for (uint32_t i = 0; i < 16; i++) at<uint32_t>(rec, i * 4) = at<uint32_t>(m, i * 4);
    float a[4], b[4];
    for (uint32_t i = 0; i < 4; i++) a[i] = at<float>(m, i * 4), b[i] = at<float>(m, 0x10 + i * 4);
    static constexpr int kShuf[4] = {1, 2, 0, 3};  // shufps 0xc9
    float c[4];
    for (int i = 0; i < 4; i++) {
        const float p = a[kShuf[i]] * b[i];
        const float q = a[i] * b[kShuf[i]];
        c[i] = q - p;
    }
    for (int i = 0; i < 4; i++) at<float>(rec, 0x20 + i * 4) = c[kShuf[i]];
    at<float>(rec, 0x40) = scale;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(rec, 0x50 + i * 4) = at<uint32_t>(color, i * 4);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(rec, 0x60 + i * 4) = at<uint32_t>(frame, i * 4);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(rec, 0x70 + i * 4) = at<uint32_t>(frame, 0x30 + i * 4);
    const float k = g(0x0083EC24);
    for (uint32_t i = 0; i < 4; i++) {
        const float t = at<float>(frame, 0x20 + i * 4) * k;
        at<float>(rec, 0x70 + i * 4) = at<float>(rec, 0x70 + i * 4) + t;
    }
    for (uint32_t i = 0; i < 4; i++) {
        const float t = at<float>(frame, 0x10 + i * 4) * k;
        at<float>(rec, 0x70 + i * 4) = at<float>(rec, 0x70 + i * 4) + t;
    }
    at<uint32_t>(list, 0xC) += 1;
}

// cdSimpleInstance_AddInstance (ecx the list; matrix, scale, colour, frame; ret 0x10): eax the list
DECOMP_FUNC(000463C0) {
    decomp::cdSimpleInstance_AddInstance(ctx.ecx, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1), decomp::Arg(ctx, 2),
                                         decomp::Arg(ctx, 3));
    ctx.eax = ctx.ecx;
    ctx.esp += 4 + 0x10;
}

// the copies: start, then the class's vtable, name, creator, globals and constants
DECOMP_FUNC(00046900) { cd_Register2(ctx, 0x00046900, {0x008996E4, 0x00897AD0, 0x00901F88, 0x008997D8, 0x00901F90}); }  // cdDebug_Register

DECOMP_FUNC(00047230) { cd_Register2(ctx, 0x00047230, {0x008998D4, 0x00897C00, 0x00901F98, 0x008999C8, 0x00901FA0}); }  // ShaderPCUV_Register

DECOMP_FUNC(00047A50) { cd_Register3(ctx, 0x00047A50, {0x00899B44, 0x00897D30, 0x00901FAC, 0x00899C38, 0x00901FB4, 0x00899D30, 0x00901FA8}); }  // cdGunSight_Register

DECOMP_FUNC(00047AD0) { cd_Init(ctx, 0x00047AD0, 0x007B43EC, 0x00901E8D, 0x000000FD, 0x00901ED4); }  // cdGunSight_Init

DECOMP_FUNC(00047D70) { cd_Construct(ctx, 0x00047D70, 0x007B441C); }  // cdGunSight_Draw

DECOMP_FUNC(00047D80) { cd_RegisterName(ctx, 0x00047D80, 0x007B4410, 0x00047D70); }  // cdGunSight_Draw

DECOMP_FUNC(0004BC40) { cd_Register3(ctx, 0x0004BC40, {0x0089BAA4, 0x008984B0, 0x00902054, 0x0089BB98, 0x0090204C, 0x0089BC90, 0x00902050}); }  // cdChar_Register

DECOMP_FUNC(0004BCC0) { cd_Init(ctx, 0x0004BCC0, 0x007B54F8, 0x00901E8C, 0x000000FB, 0x00901F08); }  // cdChar_Init

DECOMP_FUNC(0004BF60) { cd_Construct(ctx, 0x0004BF60, 0x007B551C); }  // cdChar_Draw

DECOMP_FUNC(0004BF70) { cd_RegisterName(ctx, 0x0004BF70, 0x008329A0, 0x0004BF60); }  // cdChar_Draw

DECOMP_FUNC(0004C410) { cd_Init(ctx, 0x0004C410, 0x007B57C8, 0x00901E8D, 0x000000DF, 0x00901F10); }  // cdPrelit_Init

DECOMP_FUNC(0004C690) { cd_RegisterName(ctx, 0x0004C690, 0x007B57EC, 0x0004C680); }  // cdPrelit_Draw

DECOMP_FUNC(0004CAF0) { cd_Register3(ctx, 0x0004CAF0, {0x0089C2A4, 0x00898730, 0x00902080, 0x0089C398, 0x00902078, 0x0089C490, 0x0090207C}); }  // cdAirplaneMetal_Register

DECOMP_FUNC(0004CB70) { cd_Init(ctx, 0x0004CB70, 0x007B5A98, 0x00901E8C, 0x000000FE, 0x00901F18); }  // cdAirplaneMetal_Init

DECOMP_FUNC(0004CBC0) { cd_RegisterName(ctx, 0x0004CBC0, 0x007B5ABC, 0x0004CBB0); }  // cdAirplaneMetal_Init

DECOMP_FUNC(0004D400) { cd_Register3(ctx, 0x0004D400, {0x0089C624, 0x00898870, 0x00902090, 0x0089C718, 0x0090208C, 0x0089C810, 0x00902098}); }  // cdSimpleUVAnim_Register

DECOMP_FUNC(0004D520) { cd_Init(ctx, 0x0004D520, 0x007B5D78, 0x00901E8E, 0x000000F7, 0x00901F20); }  // cdSimpleUVAnim_Init

DECOMP_FUNC(0004D880) { cd_Construct(ctx, 0x0004D880, 0x007B5DAC); }  // cdSimpleUVAnim_Draw

DECOMP_FUNC(0004D890) { cd_RegisterName(ctx, 0x0004D890, 0x007B5D9C, 0x0004D880); }  // cdSimpleUVAnim_Draw

DECOMP_FUNC(0004DCA0) { cd_Register2(ctx, 0x0004DCA0, {0x0089C914, 0x008989B0, 0x009020A4, 0x0089CA08, 0x009020A0}); }  // cdSimplePrelit_Register

DECOMP_FUNC(0004DD10) { cd_Init(ctx, 0x0004DD10, 0x007B6058, 0x00901E8E, 0x000000FB, 0x00901F28); }  // cdSimplePrelit_Init

DECOMP_FUNC(0004DF50) { cd_Construct(ctx, 0x0004DF50, 0x007B608C); }  // cdSimplePrelit_Draw

DECOMP_FUNC(0004DF60) { cd_RegisterName(ctx, 0x0004DF60, 0x007B607C, 0x0004DF50); }  // cdSimplePrelit_Draw

DECOMP_FUNC(0004E390) { cd_Register3(ctx, 0x0004E390, {0x0089CB84, 0x00898AF0, 0x009020B8, 0x0089CC78, 0x009020B4, 0x0089CD70, 0x009020B0}); }  // cdSimple_Register

DECOMP_FUNC(0004E410) { cd_Init(ctx, 0x0004E410, 0x007B6338, 0x00901E8D, 0x0000007F, 0x00901F30); }  // cdSimple_Init

DECOMP_FUNC(0004E6B0) { cd_Construct(ctx, 0x0004E6B0, 0x007B6368); }  // cdSimple_Draw

DECOMP_FUNC(0004E6C0) { cd_RegisterName(ctx, 0x0004E6C0, 0x007B635C, 0x0004E6B0); }  // cdSimple_Draw

DECOMP_FUNC(0004E9D0) { cd_Construct(ctx, 0x0004E9D0, 0x007B6690); }  // cdRiver_Init

DECOMP_FUNC(0004E9E0) { cd_RegisterName(ctx, 0x0004E9E0, 0x007B6688, 0x0004E9D0); }  // cdRiver_Init

DECOMP_FUNC(00051100) { cd_Register3(ctx, 0x00051100, {0x0089E7F4, 0x00898EB0, 0x009021A4, 0x0089E8E8, 0x009021A0, 0x0089E9E0, 0x009021AC}); }  // cdWater_Register

DECOMP_FUNC(00051180) { cd_Init(ctx, 0x00051180, 0x007B6BD8, 0x00901E8E, 0x000000DF, 0x00901F48); }  // cdWater_Init

DECOMP_FUNC(000514C0) { cd_RegisterName(ctx, 0x000514C0, 0x007B6BFC, 0x000514B0); }  // cdWater_Draw

DECOMP_FUNC(00051910) { cd_Init(ctx, 0x00051910, 0x007B6EA8, 0x00901E8E, 0x000000BF, 0x00901F50); }  // cdWorldBlend_Init

DECOMP_FUNC(00051AD0) { cd_Construct(ctx, 0x00051AD0, 0x007B6EDC); }  // cdWorldBlend_AddToList

DECOMP_FUNC(00051AE0) { cd_RegisterName(ctx, 0x00051AE0, 0x007B6ECC, 0x00051AD0); }  // cdWorldBlend_AddToList

DECOMP_FUNC(00052B90) { cd_Register3(ctx, 0x00052B90, {0x0089F834, 0x00899130, 0x009021F8, 0x0089F928, 0x00902200, 0x0089FA20, 0x009021F4}); }  // cdWorldVertexLit_Register

DECOMP_FUNC(00052C10) { cd_Init(ctx, 0x00052C10, 0x007B7198, 0x00901E8F, 0x000000FE, 0x00901F60); }  // cdWorldVertexLit_Init

DECOMP_FUNC(00052E50) { cd_RegisterName(ctx, 0x00052E50, 0x007B71BC, 0x00052E40); }  // cdWorldVertexLit_Draw

DECOMP_FUNC(00053240) { cd_Init(ctx, 0x00053240, 0x007B7478, 0x00901E8E, 0x0000007F, 0x00901F68); }  // cdWorld_Init

DECOMP_FUNC(00053400) { cd_Construct(ctx, 0x00053400, 0x007B74A4); }  // cdWorld_AddToList

DECOMP_FUNC(00053410) { cd_RegisterName(ctx, 0x00053410, 0x007B749C, 0x00053400); }  // cdWorld_AddToList

DECOMP_FUNC(000543E0) { cd_Register3(ctx, 0x000543E0, {0x008A0844, 0x008993B0, 0x0090224C, 0x008A0938, 0x00902248, 0x008A0A30, 0x00902254}); }  // cdBackground_Register

DECOMP_FUNC(00054460) { cd_Init(ctx, 0x00054460, 0x007B7748, 0x00901E8C, 0x000000FD, 0x00901F78); }  // cdBackground_Init

DECOMP_FUNC(000546B0) { cd_RegisterName(ctx, 0x000546B0, 0x007B776C, 0x000546A0); }  // cdBackground_Draw

DECOMP_FUNC(00054A20) { cd_Register2(ctx, 0x00054A20, {0x008A0AE4, 0x008994F0, 0x0090225C, 0x008A0BD8, 0x00902264}); }  // cdSky_Register

DECOMP_FUNC(00054A90) { cd_Init(ctx, 0x00054A90, 0x007B7A20, 0x00901E8E, 0x000000EF, 0x00901F80); }  // cdSky_Init

DECOMP_FUNC(000552D0) { cd_Construct(ctx, 0x000552D0, 0x007B7A58); }  // cdSky_Draw

DECOMP_FUNC(000552E0) { cd_RegisterName(ctx, 0x000552E0, 0x007B7A48, 0x000552D0); }  // cdSky_Draw

DECOMP_FUNC(0007B600) { cd_Register2(ctx, 0x0007B600, {0x008BAEB4, 0x008BAFE0, 0x00903D68, 0x008BAFA8, 0x00903D64}); }  // nglSwizzleTextureLevels

DECOMP_FUNC(0007B920) { cd_RegisterName(ctx, 0x0007B920, 0x007C19E4, 0x0007B910); }  // a shader class at the end of the ngl code

void nglPixelShader_Init(uint32_t shader, uint32_t program);                           // ngl.cpp

void nglVertexShader_Init(uint32_t shader, uint32_t declaration, uint32_t program);  // ngl.cpp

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

void Movss(X86Context& ctx, uint32_t value) { ctx.xmm[0].u[0] = value, ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0; }

void OceanWave(X86Context& ctx, uint32_t table) {
    ctx.ecx = decomp::Arg(ctx, 1);
    ctx.eax = decomp::Arg(ctx, 0) * 0x34 + ctx.ecx;
    Movss(ctx, decomp::Arg(ctx, 2));
    decomp::cdOcean_SetWaveValue(table, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
}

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

// rcpps, as the recompiler gives it (an exact 1 / x)
X86Xmm Rcp(const X86Xmm& a) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = 1.0f / a.f[i];
    return r;
}

X86Xmm AndNot(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.u[i] = ~a.u[i] & b.u[i];
    return r;
}

X86Xmm Xor(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.u[i] = a.u[i] ^ b.u[i];
    return r;
}

Sine SinPoly(const X86Xmm& v, const X86Xmm& sign) {
    const X86Xmm turns = Mul(Xor(sign, AndNot(sign, v)), Load(kInv2Pi));  // -|v| / 2 pi
    X86Xmm w = Sub(turns, Load(kRound));
    w = Add(w, Load(kRound));
    w = Sub(w, turns);
    w = Sub(w, Load(kHalf));
    Sine s;
    s.u = Sub(AndNot(sign, w), Load(kQuarter));
    const X86Xmm u2 = Mul(s.u, s.u);
    s.u4 = Mul(u2, u2);
    const X86Xmm u3 = Mul(s.u, u2);
    const X86Xmm u5 = Mul(s.u, s.u4);
    const X86Xmm u9 = Mul(u5, s.u4);
    const X86Xmm u7 = Mul(u3, s.u4);
    s.u3c = Mul(u3, Load(kSin3));
    s.u7c = Mul(u7, Load(kSin7));
    s.sum = Add(Mul(u9, Load(kSin9)), s.u7c);
    s.sum = Add(s.sum, Mul(u5, Load(kSin5)));
    s.sum = Add(s.sum, s.u3c);
    return s;
}

// Water_GetHeight: the height of wave set `index`'s ocean at (x, y): its base height plus, for each of the four waves,
// amplitude (kept only where the amplitude rounds to 1 or more) * (1 - min(1, distance / max(1, falloff))) *
// sin(pi * 2 * (phase - (speed * time - round(speed)) + distance / max(1, length))), where distance is how far (x, y)
// lies from the wave's origin along its direction. Returns the set's address (the game's eax) and fills `frame` and
// `regs` with what the game's registers and aligned frame hold at its end.
float Water_GetHeight(uint32_t index, uint32_t x, uint32_t y, Frame& f, X86Xmm regs[8], uint32_t& set_out) {
    const uint32_t set = index * 0xD0u + kWaveSets;
    set_out = set;
    const X86Xmm sign = Load(kSignMask);
    f.time = Splat(g(kWaveTime));
    f.pi = Splat(g(kPi));
    const X86Xmm radians = Div(Mul(at<X86Xmm>(set, 0x70), f.pi), Splat(g(k180)));

    // the four directions' (sin(a + 3 pi / 2), sin(a)) pairs: waves 0 and 1, then 2 and 3
    const float c = g(k3PiOver2);
    const X86Xmm quarter = X86Xmm{.f = {c, 0.0f, c, 0.0f}};
    const X86Xmm r01 = Shuf(Shuf(radians, radians, 0x00), Shuf(radians, radians, 0x11), 0x88);
    const Sine sa = SinPoly(Add(r01, quarter), sign);
    const X86Xmm r23 = Shuf(Shuf(radians, radians, 0x22), Shuf(radians, radians, 0x33), 0x88);
    const Sine sb = SinPoly(Add(r23, quarter), sign);

    const X86Xmm one = Splat(g(kOne));
    f.length = Max(one, at<X86Xmm>(set, 0x90));
    const X86Xmm falloff_max = Max(one, at<X86Xmm>(set, 0x80));
    f.rcp_falloff = Rcp(falloff_max);
    f.rcp_length = Rcp(f.length);
    const X86Xmm zero = Splat(g(kZero));
    const X86Xmm amplitude = at<X86Xmm>(set, 0xA0);
    const X86Xmm amp_rounded = Sub(Add(amplitude, Load(kRound)), Load(kRound));
    f.amp = Mul(amplitude, Min(one, Max(zero, amp_rounded)));

    // distance along each direction: (x - ox) * sin(a + 3 pi / 2) + (y - oy) * sin(a)
    const X86Xmm xy = X86Xmm{.u = {x, y, x, y}};
    const X86Xmm dirs_a = Add(sa.sum, Mul(sa.u, Load(kSin1)));
    const X86Xmm dirs_b = Add(sb.sum, Mul(sb.u, Load(kSin1)));
    const X86Xmm pa = Mul(Sub(xy, at<X86Xmm>(set, 0x50)), dirs_a);
    const X86Xmm pb = Mul(Sub(xy, at<X86Xmm>(set, 0x60)), dirs_b);
    const X86Xmm pb3 = Add(pb, Shuf(pb, pb, 0xFF));
    const X86Xmm pb1 = Add(pb, Shuf(pb, pb, 0x55));
    const X86Xmm pa3 = Add(pa, Shuf(pa, pa, 0xFF));
    const X86Xmm pa1 = Add(pa, Shuf(pa, pa, 0x55));
    const X86Xmm db = Shuf(pb1, pb3, 0x20);
    const X86Xmm dist = Shuf(Shuf(pa1, pa3, 0x20), db, 0x88);  // a0 + a1, a2 + a3, b0 + b1, b2 + b3
    f.dist = AndNot(sign, dist);
    f.speed = at<X86Xmm>(set, 0xC0);
    f.two = Splat(g(kTwo));

    // 1 / max(1, length) with one Newton step, then the wave's phase
    const X86Xmm length_nr = Mul(f.rcp_length, f.length);
    const X86Xmm inv_length = Mul(Sub(Load(kTwos), length_nr), f.rcp_length);
    const X86Xmm along = Mul(f.dist, inv_length);
    const X86Xmm speed_rounded = Sub(Add(f.speed, Load(kRound)), Load(kRound));
    const X86Xmm cycles = Sub(Mul(f.speed, Shuf(f.time, f.time, 0x00)), speed_rounded);
    X86Xmm phase = Sub(at<X86Xmm>(set, 0xB0), cycles);
    phase = Add(phase, along);
    phase = Mul(phase, f.two);
    phase = Mul(phase, f.pi);
    const Sine sw = SinPoly(phase, sign);
    const X86Xmm sw_u1 = Mul(sw.u, Load(kSin1));
    const X86Xmm wave = Add(sw.sum, sw_u1);

    // the falloff: 1 - clamp(distance / max(1, falloff), 0, 1), with the same Newton step
    const X86Xmm falloff_nr = Mul(f.rcp_falloff, falloff_max);
    const X86Xmm inv_falloff = Mul(Sub(Load(kTwos), falloff_nr), f.rcp_falloff);
    const X86Xmm ratio = Min(one, Mul(f.dist, inv_falloff));
    const X86Xmm clamped = Max(zero, ratio);
    const X86Xmm scale = Mul(Sub(Load(kOnes), clamped), f.amp);
    const X86Xmm heights = Mul(wave, scale);

    // (h0 + h2) + (h1 + h3), then the base height
    X86Xmm sum = Add(heights, Shuf(heights, heights, 0x0E));
    const X86Xmm sum1 = Shuf(sum, sum, 0x01);
    sum.f[0] = sum.f[0] + sum1.f[0];
    const X86Xmm base = at<X86Xmm>(set, 0x00);
    sum.f[0] = sum.f[0] + base.f[0];
    f.result = sum;

    regs[0] = sum;
    regs[1] = base;
    regs[2] = scale;
    regs[3] = ratio;
    regs[4] = falloff_nr;
    regs[5] = wave;
    regs[6] = zero;
    regs[7] = sw.u7c;
    return sum.f[0];
}

// (index, x, y) on the stack; the height on the x87 stack. The game's aligned frame below its saved ebp and its
// registers (eax the wave set, ecx and edx the amplitude row's last two words, xmm0-7) are left as it leaves them.
DECOMP_FUNC(00044EE0) {
    decomp::Frame f;
    X86Xmm regs[8];
    uint32_t set = 0;
    const float h = decomp::Water_GetHeight(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), f, regs, set);
    const uint32_t ebp = ctx.esp - 4;
    kernel::W32(ebp, ctx.ebp);
    const uint32_t frame = (ebp & 0xFFFFFFF0u) - 0xA0u;
    const X86Xmm* rows[10] = {&f.amp, &f.speed, &f.dist, &f.two, &f.result,
                              &f.rcp_length, &f.pi, &f.rcp_falloff, &f.time, &f.length};
    for (uint32_t i = 0; i < 10; i++) kernel::G<X86Xmm>(frame + i * 0x10) = *rows[i];
    for (int i = 0; i < 8; i++) ctx.xmm[i] = regs[i];
    ctx.eax = set;
    ctx.edx = decomp::at<uint32_t>(set, 0xA8);
    ctx.ecx = decomp::at<uint32_t>(set, 0xAC);
    x87_push(ctx, double(h));
    decomp::ReturnCdecl(ctx);
}
