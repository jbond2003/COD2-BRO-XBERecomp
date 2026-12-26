// Reference only, not compiled: the readable versions of functions of src/decomp/anim/dobj.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

// DObj_GetAnimRootTransform (cdecl: the 8-float out, the model): out set to the identity rotation (0, 0, 0, 1) and no
// move, its last float the word the game's frame never wrote (its copy reads one word past its locals); then when
// the model has an animation tree (+0x20) whose first used part's (+0x38, slots from +0x24) model (+8, +0x38) and
// the tree's own (+0x68) are both of the root type 0x903fdc, the tree's root transform copied (0x86d30, the tree in ecx). eax as the
// game's code leaves it
uint32_t DObj_GetAnimRootTransform(uint32_t out, uint32_t obj) {
    const uint32_t entry = t_ctx->esp;
    const uint32_t frame = ((entry - 4) & 0xFFFFFFF0u) - 0x24;  // the game's aligned frame
    const uint32_t unwritten = kernel::R32(frame + 0x20);
    at<float>(out, 0) = 0.0f;
    at<float>(out, 4) = 0.0f;
    at<float>(out, 8) = 0.0f;
    at<float>(out, 0x0C) = g(0x0083EB20);
    at<float>(out, 0x10) = 0.0f;
    at<float>(out, 0x14) = 0.0f;
    at<float>(out, 0x18) = 0.0f;
    at<uint32_t>(out, 0x1C) = unwritten;
    uint32_t eax = at<uint32_t>(obj, 0x20);
    if (eax == 0) return eax;
    const uint32_t parts = at<uint32_t>(obj, 0x38);
    uint32_t i = 0;
    while (at<uint32_t>(parts, 0x24 + i * 4) == 0) i++;
    eax = at<uint32_t>(at<uint32_t>(at<uint32_t>(parts, 0x24 + i * 4), 8), 0x38);
    if (eax == 0) return eax;
    const uint32_t root = title_global<uint32_t>(0x00903FDC);
    if (at<uint32_t>(eax, 0) != root) return eax;
    eax = at<uint32_t>(obj, 0x68);
    if (eax == 0) return eax;
    const uint32_t tree = at<uint32_t>(eax, 0);
    if (tree == 0 || at<uint32_t>(tree, 0) != root) return eax;
    // the game's pushes (ebx, esi, edi) below its aligned frame
    t_ctx->esp = frame - 12;
    const uint32_t r = CallRegs(0x00086D30, {{&X86Context::ecx, tree}, {&X86Context::edx, out}}, {eax, out});
    t_ctx->esp = entry;
    return r;
}

// cdecl: the out and the model; xmm0 left 0 and xmm1 the identity rotation, as the game's code leaves them
DECOMP_FUNC(002B7BA0) {
    ctx.eax = decomp::DObj_GetAnimRootTransform(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0, ctx.xmm[1].u[i] = 0;
    ctx.xmm[1].f[3] = decomp::g(0x0083EB20);
    decomp::ReturnCdecl(ctx);
}

// XModel_GetBoneCount (cdecl: model): the bone count (+0x10) of the first level's parts' skeleton (+8), 0 without one
uint32_t XModel_GetBoneCount(uint32_t model) {
    const uint32_t k = XModel_FirstLod(model);
    if (at<uint32_t>(at<uint32_t>(model + k * 4, 0x24), 8) == 0) return 0;
    return at<uint32_t>(at<uint32_t>(at<uint32_t>(model + k * 4, 0x24), 8), 0x10);
}

// XModelParts_FindBoneByName (parts in edx, name in ebx): the index of the bone (12-byte entries at +0x14, the name
// at +4; +0x10 of them) with that name, or -1
uint32_t XModelParts_FindBoneByName(uint32_t parts, uint32_t name) {
    const uint32_t n = at<uint32_t>(parts, 0x10);
    for (uint32_t i = 0; i < n; i++)
        if (at<uint32_t>(at<uint32_t>(parts, 0x14) + i * 12, 4) == name) return i;
    return 0xFFFFFFFF;
}

// XModelParts_FindBone (name in ebx, parts in esi): the index of the bone (12-byte entries at +0x14, the name text
// at +0; +0x10 of them) whose name is the text, any case (_stricmp), or -1; none for a null text
uint32_t XModelParts_FindBone(uint32_t name, uint32_t parts) {
    if (name == 0) return 0xFFFFFFFF;
    for (uint32_t i = 0; i < at<uint32_t>(parts, 0x10); i++) {
        const uint32_t k = i < at<uint32_t>(parts, 0x10) ? i : 0;
        const uint32_t text = at<uint32_t>(at<uint32_t>(parts, 0x14) + k * 12, 0);
        if (text != 0 && Call(0x001F1443, {text, name}) == 0) return i;
    }
    return 0xFFFFFFFF;
}

// DObj_GetTagIndex (object in eax, name in esi): the bone index of the name, or -1; 0 for the "tag_origin" name
// (hashed once into 0x98b83c, guard bit 0 of 0x98b840) when the object has no such bone
uint32_t DObj_GetTagIndex(uint32_t obj, uint32_t name) {
    const uint32_t index = name != 0 ? CallEax(0x0023A440, obj, {name}) : 0xFFFFFFFF;
    if ((title_global<uint8_t>(0x0098B840) & 1) == 0) {
        const uint32_t guard = title_global<uint32_t>(0x0098B840) | 1;
        title_global<uint32_t>(0x0098B840) = guard;
        title_global<uint32_t>(0x0098B83C) = CallRegs(0x00292FE0,
                                                      {{&X86Context::eax, 1},
                                                       {&X86Context::ecx, guard},
                                                       {&X86Context::edx, 0x00832B04},
                                                       {&X86Context::edi, index}},
                                                      {});
    }
    if (int32_t(index) < 0 && name == title_global<uint32_t>(0x0098B83C)) return 0;
    return index;
}

// XModel_ResolveBoneNames (parts in esi): once (the first bone's +4 still 0), each bone's name (12-byte entries at
// +0x14, +0x10 of them) looked up (0x2f5470) and added to the name map (0x300b30), the result in its +4. eax as the
// game leaves it
uint32_t XModel_ResolveBoneNames(uint32_t parts, uint32_t eax, uint32_t esp) {
    if (parts == 0) return eax;
    eax = at<uint32_t>(parts, 0x14);
    if (at<uint32_t>(eax, 4) != 0) return eax;
    eax = at<uint32_t>(parts, 0x10);
    if (eax == 0) return eax;
    const uint32_t saved = t_ctx->esp;
    t_ctx->esp = esp - 0x0C;
    for (uint32_t i = 0; i < at<uint32_t>(parts, 0x10); i++) {
        const uint32_t k = i < at<uint32_t>(parts, 0x10) ? i : 0;
        const uint32_t name = at<uint32_t>(at<uint32_t>(parts, 0x14) + k * 12, 0);
        uint32_t v = 0;
        if (name != 0) {
            v = Call(0x002F5470, {name});
            // the name's first push stays under the call's two arguments
            Call(0x00300B30, {v, name, name});
        }
        const uint32_t k2 = i < at<uint32_t>(parts, 0x10) ? i : 0;
        at<uint32_t>(at<uint32_t>(parts, 0x14) + k2 * 12, 4) = v;
    }
    t_ctx->esp = saved;
    return at<uint32_t>(parts, 0x10);
}

// DObj_Free (object in edi; cdecl: free the trees): the skeleton (+0x20) freed to its memory context (+0x34) or the
// heap, each tree (+0, count +0x2e) cleared and freed when asked, the tree slots emptied, the flags word (+0x2c) to 0
uint32_t DObj_Free(uint32_t obj, uint32_t free_trees, uint32_t esp) {
    const uint32_t saved = t_ctx->esp;
    t_ctx->esp = esp - 0x0C;
    const uint32_t id = at<uint32_t>(obj, 0x34);
    const uint32_t bones = at<uint32_t>(obj, 0x20);
    uint32_t eax = 0;
    bool freed = false;
    if (id != 0xFFFFFFFF) {
        const bool known = int32_t(id) >= 0 && int32_t(id) < 0x63;
        const uint32_t context = known ? at<uint32_t>(title_global<uint32_t>(0x0095F638) + id * 4, 0x38) : 0;
        eax = CallRegs(0x0028BFC0, {{&X86Context::ecx, context}, {&X86Context::esi, bones}}, {bones});
        freed = (eax & 0xFF) != 0;
    }
    if (!freed) eax = CallReg(&X86Context::esi, bones, 0x000428D0, {bones});
    const uint8_t n = at<uint8_t>(obj, 0x2E);
    eax = (eax & ~0xFFu) | n;
    if (n != 0) {
        int32_t i = 0;
        do {
            const uint32_t tree = at<uint32_t>(obj + uint32_t(i) * 4, 0);
            if (tree != 0) {
                if (free_trees != 0) {
                    CallReg(&X86Context::esi, tree, 0x002C3AE0, {tree, 0});
                    eax = CallReg(&X86Context::esi, tree, 0x002AF200, {});
                }
                at<uint32_t>(obj + uint32_t(i) * 4, 0) = 0;
            }
            i++;
        } while (i < int32_t(at<uint8_t>(obj, 0x2E)));
    }
    if (at<uint16_t>(obj, 0x2C) != 0) at<uint16_t>(obj, 0x2C) = 0;
    t_ctx->esp = saved;
    return eax;
}

// DObj_Ctor (object in esi, memory context in eax): the object's fields cleared, the levels (+0x94, +0x98) to -1,
// a handle (+0x8c) taken from the free bits at 0x981370 (0x27f30, into the game's local) and the object registered
// under it at 0x981418. eax the object
uint32_t DObj_Ctor(uint32_t obj, uint32_t context, uint32_t esp) {
    at<uint32_t>(obj, 0x34) = context;
    for (uint32_t o = 0x38; o <= 0x54; o += 4) at<uint32_t>(obj, o) = 0;
    at<uint32_t>(obj, 0x88) = 0;
    at<uint32_t>(obj, 0x8C) = 0;
    at<uint32_t>(obj, 0x94) = 0xFFFFFFFF;
    at<uint32_t>(obj, 0x98) = 0xFFFFFFFF;
    at<uint32_t>(obj, 0x90) = 0;
    at<uint32_t>(obj, 0x9C) = 0;
    const uint32_t local = esp - 4;
    const uint32_t saved = t_ctx->esp;
    t_ctx->esp = esp - 0x0C;
    const uint32_t r = CallRegs(0x00027F30, {{&X86Context::eax, 0x00981370}, {&X86Context::ebx, local}}, {});
    t_ctx->esp = saved;
    const uint32_t handle = at<uint32_t>(r, 0);
    at<uint32_t>(obj, 0x8C) = handle;
    if (int32_t(handle & 0xFFF) < 0x540) at<uint32_t>((handle & 0xFFF) * 8, 0x00981418) = obj;
    for (uint32_t o = 0; o < 0x20; o += 4) {
        at<uint32_t>(obj, o) = 0;
        at<uint32_t>(obj, 0x68 + o) = 0;
    }
    return obj;
}

// DObj_GetBoneBasePose (stdcall: object, bone): the bone's base pose (0x30 bytes each at parts +4, count +0; an
// index out of range taken as 0); past the last bone the first model's skeleton's (+0x20) +4
uint32_t DObj_GetBoneBasePose(uint32_t obj, uint32_t bone, uint32_t slot) {
    uint32_t parts = 0, base = 0, model = 0;
    if (!DObj_FindBoneModel(obj, bone, slot, parts, base, model))
        return at<uint32_t>(at<uint32_t>(at<uint32_t>(obj, 0x38), 0x20), 4);
    uint32_t i = bone - base;
    if (i >= at<uint32_t>(parts, 0)) i = 0;
    return i * 0x30 + at<uint32_t>(parts, 4);
}

// XModel_Free (stdcall: object): its 8 anim states released (the slots kept), its handle (+0x8c) given back to the
// free bits at 0x981370 (generation at 0x98141c bumped, the entry at 0x981418 cleared) when it is still live, +0x88
// marked 0xafafafaf. eax as the game leaves it
uint32_t XModel_Free(uint32_t obj) {
    const InContext context(at<uint32_t>(obj, 0x34));
    for (uint32_t k = 0; k < 8; k++) {
        const uint32_t state = at<uint32_t>(obj + k * 4, 0x68);
        if (state != 0) ReleaseAnimState(state);
    }
    const uint32_t handle = at<uint32_t>(obj, 0x8C);
    uint32_t eax = handle;
    if (handle != 0) {
        const uint32_t slot = handle & 0xFFF;
        if (int32_t(slot) < 0x540) {
            eax = handle >> 12;
            if (at<uint32_t>(slot * 8, 0x0098141C) == eax) {
                at<uint32_t>((slot >> 5) * 4, 0x00981370) |= 1u << (slot & 0x1F);
                at<uint32_t>(slot * 8, 0x0098141C) += 1;
                at<uint32_t>(slot * 8, 0x00981418) = 0;
                eax = slot >> 5;
            }
        }
    }
    at<uint32_t>(obj, 0x88) = 0xAFAFAFAF;
    return context.Leave(eax);
}

// XModel_FreeAnimStates (object in ebx): its anim states (+0x68 on, count +0x2e) released and their slots emptied,
// in its memory context. eax as the game leaves it
uint32_t XModel_FreeAnimStates(uint32_t obj, uint32_t eax) {
    const InContext context(at<uint32_t>(obj, 0x34));
    if (context.id != 0xFFFFFFFF) eax = context.pushed;
    const uint8_t n = at<uint8_t>(obj, 0x2E);
    eax = (eax & ~0xFFu) | n;
    for (int32_t i = 0; i < int32_t(at<uint8_t>(obj, 0x2E)); i++) {
        const uint32_t state = at<uint32_t>(obj + uint32_t(i) * 4, 0x68);
        if (state != 0) {
            ReleaseAnimState(state);
            at<uint32_t>(obj + uint32_t(i) * 4, 0x68) = 0;
        }
        eax = at<uint8_t>(obj, 0x2E);
    }
    return context.Leave(eax);
}

// DObj_GetTransformedBounds (axis in eax; cdecl: object, &mins, &maxs): the bounds, from 0x82eed0 / 0x83ef2c, of
// each model's box (+0x38 on, count +0x2e; the box at the model's start) turned by the axis, in the game's aligned
// frame. eax maxs
uint32_t DObj_GetTransformedBounds(uint32_t axis, uint32_t obj, uint32_t mins, uint32_t maxs, uint32_t esp) {
    const uint32_t frame = (esp - 4) & ~0x0Fu;
    const uint32_t bounds = frame - 0x20;
    for (uint32_t k = 0; k < 4; k++) {
        at<uint32_t>(bounds, k * 4) = title_global<uint32_t>(0x0082EED0);
        at<uint32_t>(bounds, 0x10 + k * 4) = title_global<uint32_t>(0x0083EF2C);
    }
    for (int32_t i = 0; i < int32_t(at<uint8_t>(obj, 0x2E)); i++)
        Bounds_AddPoints8(at<uint32_t>(obj + uint32_t(i) * 4, 0x38), axis, bounds, frame - 0x44);
    for (uint32_t k = 0; k < 3; k++) {
        at<uint32_t>(mins, k * 4) = at<uint32_t>(bounds, k * 4);
        at<uint32_t>(maxs, k * 4) = at<uint32_t>(bounds, 0x10 + k * 4);
    }
    auto& x = t_ctx->xmm[0];
    x.u[0] = at<uint32_t>(bounds, 0x18);
    x.u[1] = x.u[2] = x.u[3] = 0;
    return maxs;
}

// DObj_CreateSkeleton (cdecl: object, its slot written): the bone matrices (+0x20: a 0x30-byte header cleared, then
// 0x40 bytes per bone, count +0x2f) from the object's memory context (+0x34, -1 for none) or the heap, 16-aligned,
// then every model's base pose (DObj_CalcBasePose); returns the model count
uint32_t DObj_CreateSkeleton(uint32_t obj, uint32_t slot) {
    const uint32_t id = at<uint32_t>(obj, 0x34);
    const uint32_t size = (uint32_t(at<uint8_t>(obj, 0x2F)) << 6) + 0x30;
    uint32_t mem = 0;
    if (id != 0xFFFFFFFF) {
        const bool known = int32_t(id) >= 0 && int32_t(id) < 0x63;
        const uint32_t context = known ? at<uint32_t>(title_global<uint32_t>(0x0095F638) + id * 4, 0x38) : 0;
        mem = CallRegs(0x0028C0F0, {{&X86Context::eax, context}, {&X86Context::ecx, context}}, {0x20, size});
    }
    if (mem == 0) mem = Call(0x00042C50, {0x20, size});
    at<uint32_t>(obj, 0x20) = mem;
    for (uint32_t k = 0; k < 12; k++) at<uint32_t>(mem, k * 4) = 0;
    // the game counts the models in eax
    int32_t calls = 0;
    const uint32_t eax = DObj_CalcBasePose(obj, slot, mem, &calls);
    return calls == 0 ? eax : uint32_t(calls);
}

// DObj_UpdateSkeleton (cdecl: object, bone): the skeleton again after a bone (counted over all models) changed. The
// bone's model (one past the last counts as model 0) has the bone's descendants recomputed (0x23db60, with the
// bone's index in that model), the models after it their whole skeletons (0x23df00), each hanging from its parent
// bone (+0x58, 0xff none) of the matrices (+0x20, 0x40 bytes each from +0x30). eax as the game leaves it
uint32_t DObj_UpdateSkeleton(uint32_t obj, int32_t bone) {
    const uint32_t bones = at<uint32_t>(obj, 0x20);
    const int32_t n = at<uint8_t>(obj, 0x2E);
    if (n <= 0) return 0;
    int32_t m = 0;
    int32_t base = 0;
    for (int32_t i = 0; i < n; i++) {
        const int32_t count = int32_t(XModel_GetBoneCount(at<uint32_t>(obj + uint32_t(i) * 4, 0x38)));
        if (bone < base + count) {
            m = i;
            break;
        }
        base += count;
    }
    // the calls at the game's stack depth
    const uint32_t saved = t_ctx->esp;
    t_ctx->esp = saved - 0x20;
    for (int32_t j = m; j < int32_t(at<uint8_t>(obj, 0x2E)); j++) {
        const uint8_t p = at<uint8_t>(obj + uint32_t(j), 0x58);
        const uint32_t attach = p == 0xFF ? 0 : (uint32_t(p) << 6) + bones + 0x30;
        const uint32_t matrices = (uint32_t(at<uint8_t>(obj + uint32_t(j), 0x60)) << 6) + bones + 0x30;
        const uint32_t model = at<uint32_t>(obj + uint32_t(j) * 4, 0x38);
        if (j == m) Call(0x0023DB60, {model, matrices, uint32_t(bone - base)});
        else Call(0x0023DF00, {model, matrices, attach});
    }
    t_ctx->esp = saved;
    return obj;
}

// a bone's matrix rows (out, 16 bytes each) from its base pose (0x30 bytes: rotation rows, translation) under the
// parent's rows (pr, from BoneMatrix_Load): rows (p0 * x + p1 * y) + p2 * z, the translation ((p3 + p0 * x) + p1 * y)
// + p2 * z, in packed SSE in the game's register order (xmm0-6 left as the game leaves them)
void PoseUnderParent(uint32_t pr, uint32_t pose, uint32_t out) {
    auto& x = t_ctx->xmm;
    auto B = [&](uint32_t k) { return Splat(at<float>(pose, k * 4)); };
    x[0] = Row(pr + 0x20);
    x[1] = B(2);
    x[2] = x[0], MulPs(x[2], x[1]);
    x[1] = Row(pr + 0x10);
    x[4] = x[2];
    x[2] = B(1);
    x[3] = x[1], MulPs(x[3], x[2]);
    x[2] = Row(pr);
    x[5] = x[3];
    x[3] = B(0);
    x[6] = x[2], MulPs(x[6], x[3]);
    AddPs(x[6], x[5]), AddPs(x[6], x[4]);
    PutRow(out, x[6]);
    for (uint32_t r = 1; r < 3; r++) {
        x[3] = B(r * 3 + 2), x[4] = x[0], MulPs(x[4], x[3]);
        x[3] = B(r * 3 + 1), x[5] = x[1], MulPs(x[5], x[3]);
        x[3] = B(r * 3), x[6] = x[2], MulPs(x[6], x[3]);
        AddPs(x[6], x[5]), AddPs(x[6], x[4]);
        PutRow(out + r * 0x10, x[6]);
    }
    x[3] = B(11), MulPs(x[0], x[3]), x[3] = x[0];
    x[0] = B(10), MulPs(x[1], x[0]);
    x[0] = B(9), MulPs(x[2], x[0]);
    x[0] = Row(pr + 0x30);
    AddPs(x[0], x[2]), AddPs(x[0], x[1]), AddPs(x[0], x[3]);
    PutRow(out + 0x30, x[0]);
}

// a root bone's rows (out) from its base pose alone (the rows' fourth words, which BoneMatrix_Store leaves, are not
// set but the translation's)
void PoseAlone(uint32_t pose, uint32_t out) {
    for (uint32_t r = 0; r < 3; r++)
        for (uint32_t k = 0; k < 3; k++) at<uint32_t>(out, r * 0x10 + k * 4) = at<uint32_t>(pose, r * 0x0C + k * 4);
    PutRow(out + 0x30, Row(pose + 0x24));
}

// XModel_CalcBoneChildren (cdecl: model, matrices, parent): every bone after the parent (the first level's parts' +8
// skeleton: count +0x10, 12-byte entries from +0x14 with the parent at +8) whose parent it is gets its matrix (0x40
// bytes each) from its base pose (0x30 bytes each from the parts' +4, count +0) under the parent's matrix
// (PoseUnderParent through BoneMatrix_Load and BoneMatrix_Store), then its own children the same way; with parent -1
// the root bones take their pose alone. Returns the bone count. esp the function's entry esp
uint32_t XModel_CalcBoneChildren(uint32_t model, uint32_t matrices, int32_t parent, uint32_t esp) {
    // the game's frame (16-aligned), where its rows are kept
    const uint32_t frame = ((esp - 4) & ~0xFu) - 0x180;
    GameEsp ge(frame);
    const uint32_t parts = XModel_FirstParts(model);
    const int32_t count = at<int32_t>(parts, 0x10);
    for (int32_t b = parent + 1; b < count; b++) {
        const uint32_t dst = matrices + uint32_t(b) * 0x40;
        const uint32_t i = uint32_t(b) < at<uint32_t>(parts, 0x10) ? uint32_t(b) : 0;
        const int32_t p = at<int32_t>(at<uint32_t>(parts, 0x14), i * 12 + 8);
        if (p != parent) continue;
        const uint32_t j = uint32_t(b) < at<uint32_t>(parts, 0) ? uint32_t(b) : 0;
        const uint32_t pose = at<uint32_t>(parts, 4) + j * 0x30;
        if (p < 0) {
            PoseAlone(pose, frame + 0x140);
            BoneMatrix_Store(dst, frame + 0x140);
            continue;
        }
        BoneMatrix_Load(matrices + uint32_t(p) * 0x40, frame + 0x100);
        PoseUnderParent(frame + 0x100, pose, frame + 0xC0);
        BoneMatrix_Store(dst, frame + 0xC0);
        Call(0x0023DB60, {model, matrices, uint32_t(b)});
    }
    return uint32_t(count);
}

// XModel_CalcSkeleton (cdecl: model, matrices, attach): every bone's matrix (0x40 bytes each) from its base pose under
// its parent's matrix (PoseUnderParent); root bones (parent < 0) under the attach matrix, or without one their pose
// alone (the game runs an empty constructor over three rows first). Returns the bone count. esp the function's
// entry esp
uint32_t XModel_CalcSkeleton(uint32_t model, uint32_t matrices, uint32_t attach, uint32_t esp) {
    const uint32_t frame = ((esp - 4) & ~0xFu) - 0x260;
    GameEsp ge(frame);
    const uint32_t parts = XModel_FirstParts(model);
    const int32_t count = at<int32_t>(parts, 0x10);
    for (int32_t b = 0; b < count; b++) {
        const uint32_t dst = matrices + uint32_t(b) * 0x40;
        const uint32_t i = uint32_t(b) < at<uint32_t>(parts, 0x10) ? uint32_t(b) : 0;
        const int32_t p = at<int32_t>(at<uint32_t>(parts, 0x14), i * 12 + 8);
        const uint32_t j = uint32_t(b) < at<uint32_t>(parts, 0) ? uint32_t(b) : 0;
        const uint32_t pose = at<uint32_t>(parts, 4) + j * 0x30;
        if (p < 0 && attach == 0) {
            PoseAlone(pose, frame + 0x1A0);
            BoneMatrix_Store(dst, frame + 0x1A0);
            continue;
        }
        const uint32_t pr = p >= 0 ? frame + 0x1E0 : frame + 0x220, out = p >= 0 ? frame + 0x120 : frame + 0x160;
        BoneMatrix_Load(p >= 0 ? matrices + uint32_t(p) * 0x40 : attach, pr);
        PoseUnderParent(pr, pose, out);
        BoneMatrix_Store(dst, out);
    }
    return uint32_t(count);
}

// XModel_TraceParts (cdecl: model, trace, skeleton, start, end, contents): the segment start-end against the model's
// collision parts (count +0x38, pointers from +0x3c; each: bounds +0/+0x10, planes count +0x20 and pointers +0x24,
// bone +0x28, contents +0x2c, surface flags +0x30). A part whose contents match has the segment taken into its
// bone's space (the matrix's transposed rotation, 0x40 bytes per bone, kept from the part before when the bone is
// the same) and tested against its bounds (0x2c0f60, the trace's fraction +0x20 in xmm4); then each triangle
// (normal +0, dist +0xc, edge rows +0x10 and +0x20 with offsets +0x1c and +0x2c): a crossing from the front pulled
// back by 0x83ec68 and before the trace's fraction, within 0x83eef4 .. 0x83ef74 of the edges, becomes the hit
// (fraction +0x20, normal +0x10, surface flags +0x24, contents +0x28, +0x3c and +0x3d cleared). Returns the hit's bone
// with the normal rotated out of its space, or -1. Registers (xmm0-7) as the game leaves them. esp the function's
// entry esp
uint32_t XModel_TraceParts(uint32_t model, uint32_t trace, uint32_t skeleton, uint32_t start, uint32_t end,
                           uint32_t contents, uint32_t esp) {
    auto& x = t_ctx->xmm;
    // the game's frame (16-aligned): its locals stay there, as the next part may use them
    const uint32_t f = ((esp - 4) & ~0xFu) - 0xD0;
    GameEsp ge(f);
    auto L = [&](int r, uint32_t a) { SetScalar(r, at<float>(a, 0)); };
    auto S = [&](uint32_t a, int r) { at<float>(a, 0) = x[r].f[0]; };
    auto Sub = [&](int r, float v) { x[r].f[0] = x[r].f[0] - v; };
    auto Mul = [&](int r, float v) { x[r].f[0] = x[r].f[0] * v; };
    auto Add = [&](int r, float v) { x[r].f[0] = x[r].f[0] + v; };
    auto F = [&](int r) { return x[r].f[0]; };
    at<uint32_t>(f, 0x2C) = 0xFFFFFFFFu;  // the hit's bone
    at<uint32_t>(f, 0x10) = 0xFFFFFFFFu;  // the bone of the segment kept in its space
    for (uint32_t k = 0; k < at<uint32_t>(model, 0x38); k++) {
        const uint32_t part = at<uint32_t>(at<uint32_t>(model, 0x3C), (k < at<uint32_t>(model, 0x38) ? k : 0) * 4);
        if ((at<uint32_t>(part, 0x2C) & contents) == 0) continue;
        const uint32_t bone = at<uint32_t>(part, 0x28);
        if (at<uint32_t>(f, 0x10) != bone) {
            at<uint32_t>(f, 0x10) = bone;
            const uint32_t m = (bone << 6) + skeleton;
            L(2, m), L(4, m + 8);
            L(3, start), Sub(3, at<float>(m, 0x30));
            L(1, start + 8), Sub(1, at<float>(m, 0x38));
            L(0, start + 4), Sub(0, at<float>(m, 0x34));
            L(5, m + 0x18);
            L(6, end), Sub(6, at<float>(m, 0x30));
            L(7, m + 8);
            Mul(4, F(1)), Mul(2, F(3)), Add(2, F(4));
            L(4, m + 4), Mul(4, F(0));
            Mul(5, F(1)), Mul(1, at<float>(m, 0x28));
            Add(2, F(4));
            L(4, m + 0x10), Mul(4, F(3)), Add(4, F(5));
            L(5, m + 0x14), Mul(5, F(0)), Mul(0, at<float>(m, 0x24));
            Add(4, F(5));
            L(5, m + 0x20), Mul(5, F(3));
            L(3, m), Mul(3, F(6));
            Add(5, F(1));
            L(1, end + 8), Sub(1, at<float>(m, 0x38));
            Add(5, F(0));
            L(0, end + 4), Sub(0, at<float>(m, 0x34));
            Mul(7, F(1)), Add(3, F(7));
            L(7, m + 4), Mul(7, F(0));
            S(f + 0x84, 6);
            Add(3, F(7));
            L(7, m + 0x10), Mul(7, F(6));
            L(6, m + 0x18), Mul(6, F(1));
            Mul(1, at<float>(m, 0x28));
            Add(7, F(6));
            L(6, m + 0x14), Mul(6, F(0));
            Mul(0, at<float>(m, 0x24));
            Add(7, F(6));
            L(6, m + 0x20), Mul(6, at<float>(f, 0x84));
            Add(6, F(1)), Add(6, F(0));
            x[0] = x[3], Sub(0, F(2)), S(f + 0x34, 0);
            x[0] = x[7], Sub(0, F(4)), S(f + 0x38, 0);
            x[0] = x[6], Sub(0, F(5));
            S(f + 0x20, 2), S(f + 0x24, 4), S(f + 0x28, 5);
            S(f + 0x14, 3), S(f + 0x18, 7), S(f + 0x1C, 6);
            S(f + 0x3C, 0);
        } else {
            L(6, f + 0x1C), L(3, f + 0x14), L(5, f + 0x28), L(4, f + 0x24), L(2, f + 0x20);
        }
        // the rows for the bounds test: maxs, mins, end and start, each {x, y, z, x}
        L(1, part + 0x18), L(0, part + 0x10);
        S(f + 0x4C, 0), S(f + 0x48, 1);
        L(1, part + 0x14);
        S(f + 0x40, 0), S(f + 0x44, 1);
        for (uint32_t l = 0; l < 4; l++) x[0].u[l] = at<uint32_t>(f + 0x40, l * 4);
        for (uint32_t l = 0; l < 4; l++) at<uint32_t>(f + 0x90, l * 4) = x[0].u[l];
        L(1, part + 8), L(0, part);
        S(f + 0x5C, 0), S(f + 0x58, 1);
        L(1, part + 4);
        S(f + 0x50, 0), S(f + 0x54, 1);
        for (uint32_t l = 0; l < 4; l++) x[0].u[l] = at<uint32_t>(f + 0x50, l * 4);
        for (uint32_t l = 0; l < 4; l++) at<uint32_t>(f + 0xA0, l * 4) = x[0].u[l];
        L(0, f + 0x18);
        S(f + 0x74, 0), S(f + 0x7C, 3), S(f + 0x78, 6), S(f + 0x70, 3);
        for (uint32_t l = 0; l < 4; l++) x[0].u[l] = at<uint32_t>(f + 0x70, l * 4);
        S(f + 0x64, 4);
        L(4, trace + 0x20);
        S(f + 0x6C, 2), S(f + 0x68, 5), S(f + 0x60, 2);
        for (uint32_t l = 0; l < 4; l++) at<uint32_t>(f + 0xC0, l * 4) = x[0].u[l];
        for (uint32_t l = 0; l < 4; l++) x[0].u[l] = at<uint32_t>(f + 0x60, l * 4);
        for (uint32_t l = 0; l < 4; l++) at<uint32_t>(f + 0xB0, l * 4) = x[0].u[l];
        const uint32_t missed = CallRegs(0x002C0F60,
                                         {{&X86Context::eax, f + 0xA0}, {&X86Context::ecx, part},
                                          {&X86Context::ebx, trace}, {&X86Context::esi, f + 0xC0},
                                          {&X86Context::edi, f + 0x90}},
                                         {f + 0xB0});
        if (missed != 0) continue;
        for (uint32_t j = 0; j < at<uint32_t>(part, 0x20); j++) {
            const uint32_t p = at<uint32_t>(at<uint32_t>(part, 0x24), (j < at<uint32_t>(part, 0x20) ? j : 0) * 4);
            L(1, p + 8), Mul(1, at<float>(f, 0x1C));
            L(0, p + 4), Mul(0, at<float>(f, 0x18));
            for (int l = 0; l < 4; l++) x[2].u[l] = 0;
            Add(1, F(0));
            L(0, p), Mul(0, at<float>(f, 0x14));
            Add(1, F(0));
            Sub(1, at<float>(p, 0x0C));
            if (F(1) >= F(2)) continue;
            L(0, p + 8), L(5, f + 0x28), L(3, p + 4), L(4, f + 0x24), L(6, p);
            Mul(0, F(5)), Mul(3, F(4)), Add(0, F(3));
            L(3, f + 0x20), Mul(6, F(3)), Add(0, F(6));
            Sub(0, at<float>(p, 0x0C));
            if (F(2) >= F(0)) continue;
            x[2] = x[0], x[6] = x[0];
            Sub(6, g(0x0083EC68));
            Sub(2, F(1));
            x[6].f[0] = x[6].f[0] / x[2].f[0];
            if (F(6) >= at<float>(trace, 0x20)) continue;
            x[0].f[0] = x[0].f[0] / x[2].f[0];
            x[1] = x[0], Mul(1, at<float>(f, 0x34));
            x[2] = x[0];
            Mul(0, at<float>(f, 0x3C));
            Mul(2, at<float>(f, 0x38));
            Add(0, F(5));
            L(5, 0x0083EEF4);
            Add(1, F(3));
            L(3, p + 0x14);
            Add(2, F(4));
            x[4] = x[0];
            L(0, p + 0x18), Mul(0, F(4));
            Mul(3, F(2)), Add(0, F(3));
            L(3, p + 0x10), Mul(3, F(1)), Add(0, F(3));
            Sub(0, at<float>(p, 0x1C));
            if (F(5) > F(0)) continue;
            L(7, 0x0083EF74);
            if (F(0) > F(7)) continue;
            L(3, p + 0x28), Mul(3, F(4));
            L(4, p + 0x24), Mul(4, F(2));
            L(2, p + 0x20);
            Add(3, F(4));
            Mul(2, F(1));
            Add(3, F(2));
            Sub(3, at<float>(p, 0x2C));
            if (F(5) > F(3)) continue;
            Add(3, F(0));
            if (F(3) > F(7)) continue;
            at<uint8_t>(trace, 0x3D) = 0;
            at<uint8_t>(trace, 0x3C) = 0;
            S(trace + 0x20, 6);
            at<uint32_t>(f, 0x2C) = at<uint32_t>(f, 0x10);
            at<uint32_t>(trace, 0x24) = at<uint32_t>(part, 0x30);
            at<uint32_t>(trace, 0x28) = at<uint32_t>(part, 0x2C);
            at<uint32_t>(trace, 0x10) = at<uint32_t>(p, 0);
            at<uint32_t>(trace, 0x14) = at<uint32_t>(p, 4);
            at<uint32_t>(trace, 0x18) = at<uint32_t>(p, 8);
        }
    }
    const int32_t hit = at<int32_t>(f, 0x2C);
    if (hit < 0) return 0xFFFFFFFFu;
    // the normal out of the bone's space
    const uint32_t m = (uint32_t(hit) << 6) + skeleton;
    L(4, trace + 0x14), L(5, trace + 0x18), L(3, trace + 0x10);
    L(0, m + 0x20), L(1, m + 0x10), L(2, m + 0x14);
    Mul(1, F(4)), Mul(0, F(5)), Add(0, F(1));
    L(1, m), Mul(2, F(4)), Mul(1, F(3)), Add(0, F(1));
    L(1, m + 0x24), Mul(1, F(5)), Add(1, F(2));
    L(2, m + 4), Mul(2, F(3)), Add(1, F(2));
    L(2, m + 0x28), Mul(2, F(5));
    L(5, m + 0x18), Mul(5, F(4));
    L(4, m + 8);
    S(trace + 0x10, 0);
    Add(2, F(5)), Mul(4, F(3));
    S(trace + 0x14, 1);
    Add(2, F(4));
    S(trace + 0x18, 2);
    return uint32_t(hit);
}

// DObj_Create (first tree in eax, flags in cx, model infos in edx; cdecl: count (a word), object): the object filled
// from up to `count` infos (0x10 bytes: model, the bone name it hangs from (a script string, text at +6), hidden,
// tree), stopping at a null model: models +0x38, parent bone +0x58 (0xff, or the bone's index over all models in the
// first earlier model that has it), first matrix +0x60 (the bones before it), hidden bits +0x30, trees +0 (when set),
// flags +0x28; over 0x7f bones a Com_Error. Then the counts (+0x2e models, +0x2f bones), DObj_CreateSkeleton,
// 0x2df880 and the level of detail (+0x90): 0 when the first model's level 0 exists or its parts' table (+0x38, type
// 0x903fdc) has one level, else the first level it has from 1 (-1 for none). The object argument's slot ends as the
// model count. eax as the game leaves it. esp the function's entry esp
uint32_t DObj_Create(uint32_t tree0, uint32_t flags, uint32_t infos, uint32_t esp) {
    const uint32_t obj = at<uint32_t>(esp, 8);
    const uint32_t count = at<uint16_t>(esp, 4);
    at<uint32_t>(obj, 0) = tree0;
    at<uint32_t>(obj, 0x20) = 0;
    at<uint32_t>(obj, 0x28) = flags & 0xFFFF;
    at<uint16_t>(obj, 0x2C) = 0;
    at<uint32_t>(obj, 0x30) = 0;
    uint32_t& i = at<uint32_t>(esp, 8);  // the game counts the models in the object's argument slot
    i = 0;
    uint32_t total = 0;
    for (; int32_t(i) < int32_t(count); i++) {
        const uint32_t info = infos + i * 0x10;
        const uint32_t model = at<uint32_t>(info, 0);
        if (model == 0) break;
        at<uint32_t>(obj + i * 4, 0x38) = model;
        at<uint8_t>(obj + i, 0x58) = 0xFF;
        at<uint8_t>(obj + i, 0x60) = uint8_t(total);
        if (at<uint32_t>(info, 8) != 0) at<uint32_t>(obj, 0x30) |= 1u << (i & 31);
        if (at<uint32_t>(info, 0x0C) != 0) at<uint32_t>(obj + i * 4, 0) = at<uint32_t>(info, 0x0C);
        const uint32_t bone = at<uint32_t>(info, 4);
        const uint32_t text = bone != 0 ? bone + 6 : 0;
        if (i != 0 && text != 0 && at<uint8_t>(text, 0) != 0) {
            uint32_t name;
            {
                GameEsp ge(esp - 0x20);
                name = CallRegs(0x00292FE0, {{&X86Context::edx, text}}, {});
            }
            if (name != 0) {
                for (uint32_t j = 0; j < i; j++) {
                    const uint32_t m = at<uint32_t>(obj + j * 4, 0x38);
                    const uint32_t parts = at<uint32_t>(at<uint32_t>(m + XModel_FirstLod(m) * 4, 0x24), 8);
                    if (parts == 0) break;
                    const uint32_t b = XModelParts_FindBoneByName(parts, name);
                    if (int32_t(b) >= 0) {
                        at<uint8_t>(obj + i, 0x58) = uint8_t(at<uint8_t>(obj + j, 0x60) + uint8_t(b));
                        break;
                    }
                }
            }
        }
        const uint32_t parts = at<uint32_t>(at<uint32_t>(model + XModel_FirstLod(model) * 4, 0x24), 8);
        const uint32_t sum = (parts != 0 ? at<uint32_t>(parts, 0x10) : 0) + total;
        if (int32_t(sum) >= 0x80) {
            GameEsp ge(esp - 0x20);
            Call(0x002938F0, {1, 0x0083C580, at<uint32_t>(at<uint32_t>(obj, 0x38), 0x48), 0x7F});
            break;
        }
        total = sum;
    }
    at<uint8_t>(obj, 0x2E) = uint8_t(i);
    at<uint8_t>(obj, 0x2F) = uint8_t(total);
    uint32_t eax;
    {
        GameEsp ge(esp - 0x1C);
        Call(0x00240C00, {obj, 0});
    }
    {
        GameEsp ge(esp - 0x24);
        eax = Call(0x002DF880, {obj});
    }
    const uint32_t model = at<uint32_t>(obj, 0x38);
    if (model == 0) return eax;
    const uint32_t lods = model + 0x24;
    const uint32_t table = at<uint32_t>(at<uint32_t>(lods, XModel_FirstLod(model) * 4), 8);
    eax = at<uint32_t>(table, 0x38);
    if (eax != 0 && at<uint32_t>(eax, 0) == title_global<uint32_t>(0x00903FDC)) {
        eax = at<uint32_t>(eax, 0x60) - 1;
        if (eax == 0) {
            at<uint32_t>(obj, 0x90) = 0;
            return eax;
        }
    }
    at<uint32_t>(obj, 0x90) = 0xFFFFFFFFu;
    if (at<uint32_t>(lods, 0) != 0) {
        at<uint32_t>(obj, 0x90) = 0;
        return eax;
    }
    for (eax = 1; eax < 5; eax++) {
        if (at<uint32_t>(lods, eax * 4) != 0) {
            at<uint32_t>(obj, 0x90) = eax;
            return eax;
        }
    }
    return eax;
}

// DObj_DebugDrawAnimTrees: an object's (edi) anim trees printed to the console: with its first slot set, the print
// (0x2ab560) started, then each set tree (the object's +0, as many as the byte +0x2e) dumped (0x2c4310) with a line count
// kept in the game's own frame
void DObj_DebugDrawAnimTrees(uint32_t obj, uint32_t entry_esp) {
    if (at<uint32_t>(obj, 0) == 0) return;
    X86Context& ctx = *t_ctx;
    const uint32_t count = entry_esp - 4;  // the game's one local
    ctx.esp = entry_esp - 8;
    Call(0x002AB560, {0});
    at<uint32_t>(count, 0) = 0;
    for (uint32_t i = 0; i < at<uint8_t>(obj, 0x2E); i++) {
        const uint32_t tree = at<uint32_t>(obj, i * 4);
        if (tree != 0) Call(0x002C4310, {tree, 0, 0, count});
    }
    ctx.esp = entry_esp;
}

// the object in edi, the level in esi
DECOMP_FUNC(00029170) {
    ctx.eax = decomp::XModelParts_FindBone(ctx.ebx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0001D0F0) {
    decomp::DObj_SetLod(ctx.edi, ctx.esi, ctx.eax, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0023B1E0) {
    ctx.eax = decomp::XModel_GetBoneCount(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the level in eax, the model in edx
DECOMP_FUNC(00014260) {
    ctx.eax = decomp::XModel_GetLodParts(ctx.edx, int32_t(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// the parts in edx, the name in ebx
DECOMP_FUNC(000291D0) {
    ctx.eax = decomp::XModelParts_FindBoneByName(ctx.edx, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00240F00) {
    ctx.eax = decomp::DObj_CalcBasePose(decomp::Arg(ctx, 0), ctx.esp + 4, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the level in eax, the object in edx
DECOMP_FUNC(00029490) {
    ctx.eax = decomp::DObj_SetMinLod(ctx.edx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the object in eax, the name in esi
DECOMP_FUNC(0023AEA0) {
    ctx.eax = decomp::DObj_GetTagIndex(ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the parts in esi
DECOMP_FUNC(00241EA0) {
    ctx.eax = decomp::XModel_ResolveBoneNames(ctx.esi, ctx.eax, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the object in edi
DECOMP_FUNC(00240CE0) {
    ctx.eax = decomp::DObj_Free(ctx.edi, decomp::Arg(ctx, 0), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the object in esi, the memory context in eax
DECOMP_FUNC(0023AFF0) {
    ctx.eax = decomp::DObj_Ctor(ctx.esi, ctx.eax, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00237CD0) {
    ctx.eax = decomp::DObj_GetBoneBasePose(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 8);
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(0023CEA0) {
    ctx.eax = decomp::XModel_Free(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the object in ebx
DECOMP_FUNC(002BE7C0) {
    ctx.eax = decomp::XModel_FreeAnimStates(ctx.ebx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the axis in eax
DECOMP_FUNC(0023D7B0) {
    ctx.eax = decomp::DObj_GetTransformedBounds(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the object in eax
DECOMP_FUNC(0023A440) {
    ctx.eax = decomp::DObj_GetBoneIndex(ctx.eax, decomp::Arg(ctx, 0), ctx.esp + 4);
    ctx.esp += 4 + 4;
}

// the source in eax, the destination in ecx
DECOMP_FUNC(0029C790) {
    decomp::BoneMatrix_Load(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the destination in eax (returned), the source in ecx
DECOMP_FUNC(0029C9E0) {
    decomp::BoneMatrix_Store(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00240C00) {
    ctx.eax = decomp::DObj_CreateSkeleton(decomp::Arg(ctx, 0), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00240D70) {
    ctx.eax = decomp::DObj_UpdateSkeleton(decomp::Arg(ctx, 0), int32_t(decomp::Arg(ctx, 1)));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00242540) {
    decomp::XModel_TransformBones(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0023DB60) {
    using decomp::Arg;
    ctx.eax = decomp::XModel_CalcBoneChildren(Arg(ctx, 0), Arg(ctx, 1), int32_t(Arg(ctx, 2)), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0023DF00) {
    using decomp::Arg;
    ctx.eax = decomp::XModel_CalcSkeleton(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0023D070) {
    using decomp::Arg;
    ctx.eax = decomp::XModel_TraceParts(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4), Arg(ctx, 5), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the first tree in eax, the flags in cx, the model infos in edx
DECOMP_FUNC(00245FF0) {
    ctx.eax = decomp::DObj_Create(ctx.eax, ctx.ecx, ctx.edx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002D7310) {
    using decomp::Arg;
    ctx.eax = decomp::XModel_CalcBoneChildrenOrtho(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the object in edi
DECOMP_FUNC(002C9B30) {
    decomp::DObj_DebugDrawAnimTrees(ctx.edi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

X86Xmm Load128(uint32_t a) {
    X86Xmm v;
    std::memcpy(&v, kernel::g_base + a, 16);
    return v;
}

void Store128(uint32_t a, const X86Xmm& v) { std::memcpy(kernel::g_base + a, &v, 16); }

// the first LOD a model has (model +0x24 on): `val` its entry, `ptr` where the scan stopped, `idx` its index
void ScanLods(uint32_t base, uint32_t& val, uint32_t& ptr, uint32_t& idx) {
    val = R32(base + 0x24);
    ptr = base + 0x24;
    idx = 0;
    while (val == 0) {
        val = R32(ptr + 4);
        ptr += 4;
        idx++;
    }
}

// a quaternion (xmm1, 4 lanes) scaled to unit length by one Newton step on rsqrt; the sum of squares kept in the
// frame's scratch (`slot`) as the game does. Leaves xmm0, xmm2, xmm4 as the game's code does.
void NormalizeQuat(X86Context& c, uint32_t slot) {
    X86Xmm& x0 = c.xmm[0];
    X86Xmm& x1 = c.xmm[1];
    X86Xmm& x2 = c.xmm[2];
    X86Xmm& x4 = c.xmm[4];
    x0 = x1;
    for (int i = 0; i < 4; i++) x0.f[i] = x0.f[i] * x1.f[i];
    x2 = x0;
    {
        const X86Xmm a = x2, b = x0;  // shufps 0x0e
        x2.u[0] = a.u[2], x2.u[1] = a.u[3], x2.u[2] = b.u[0], x2.u[3] = b.u[0];
    }
    for (int i = 0; i < 4; i++) x0.f[i] = x0.f[i] + x2.f[i];
    x2 = x0;
    {
        const X86Xmm a = x2, b = x0;  // shufps 0x01
        x2.u[0] = a.u[1], x2.u[1] = a.u[0], x2.u[2] = b.u[0], x2.u[3] = b.u[0];
    }
    x0.f[0] = x0.f[0] + x2.f[0];
    Store128(slot, x0);
    x2.f[0] = 1.0f / std::sqrt(x0.f[0]);  // rsqrtss, as the recompiled code computes it
    W32(slot, x2.u[0]);
    x2 = Load128(slot);
    x4 = x2;
    x4.f[0] = x4.f[0] * x2.f[0];
    x4.f[0] = x4.f[0] * x0.f[0];
    x0 = Load128(kRsqrtA);
    x0.f[0] = x0.f[0] - x4.f[0];
    x0.f[0] = x0.f[0] * x2.f[0];
    x0.f[0] = x0.f[0] * c.xmm[3].f[0];
    x2 = x0;
    x2.u[1] = x2.u[2] = x2.u[3] = x2.u[0];  // shufps 0x00
    for (int i = 0; i < 4; i++) x1.f[i] = x1.f[i] * x2.f[i];
}

// the low lane of xmm0 stored
void StoreX0(X86Context& c, uint32_t a) { W32(a, c.xmm[0].u[0]); }

// the object on the stack (cdecl)
DECOMP_FUNC(002DF880) {
    decomp::DObj_UpdateSkeletons(ctx);
    decomp::ReturnCdecl(ctx);
}

// cdecl (obj, start, end, priority, result, radius)
DECOMP_FUNC(0023A590) {
    decomp::DObj_TraceBoneBoxes(ctx);
    decomp::ReturnCdecl(ctx);
}

// the first set entry of a model part's level-of-detail list (+0x24): its index
uint32_t FirstLod(uint32_t part) {
    uint32_t k = 0;
    while (at<uint32_t>(part, 0x24 + k * 4) == 0) k++;
    return k;
}

// the model and the name on the stack (ret 8)
DECOMP_FUNC(0023A340) {
    ctx.eax = uint32_t(decomp::DObj_FindBoneIndex2(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 8));
    ctx.esp += 12;
}

// DObj_GetBounds: a model's bounds (its +0x38: mins at +0, maxs at +0x10) copied out; a model without them leaves
// the three words of the game's frame (`frame`, never written) in both. Returns the bounds and the last word
uint32_t DObj_GetBounds(uint32_t model, uint32_t mins, uint32_t maxs, uint32_t frame, uint32_t& last) {
    const uint32_t bounds = at<uint32_t>(model, 0x38);
    uint32_t lo[3], hi[3];
    for (uint32_t i = 0; i < 3; i++) {
        lo[i] = bounds ? at<uint32_t>(bounds, i * 4) : at<uint32_t>(frame, i * 4);
        hi[i] = bounds ? at<uint32_t>(bounds, 0x10 + i * 4) : at<uint32_t>(frame, i * 4);
    }
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(mins, i * 4) = lo[i];
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(maxs, i * 4) = hi[i];
    last = hi[2];
    return bounds;
}

// DObj_GetBounds (model; edx mins, ecx maxs): eax the bounds, xmm0 the last word copied
DECOMP_FUNC(0023BE90) {
    uint32_t last = 0;
    ctx.eax = decomp::DObj_GetBounds(decomp::Arg(ctx, 0), ctx.edx, ctx.ecx, ctx.esp - 0xC, last);
    ctx.xmm[0].u[0] = last, ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// DObj_GetRootAnimDelta: the root motion of the object's (eax) first clip state (+0x68 -> state) as it stands
// (0x00086d30, ecx the state), when the object has a tree (+0x20) and both its first model's parts' anim data (+0x38)
// and the state are generic NAL ones (their first word 0x00903fdc); its direction to dir (ebx), its translation to pos (edi)
uint32_t DObj_GetRootAnimDelta(uint32_t obj, uint32_t dir, uint32_t pos, uint32_t esp) {
    return RootDeltaFrame(dir, pos, esp, 0x10, [obj](uint32_t frame) {
        if (at<uint32_t>(obj, 0x20) == 0) return;
        const uint32_t models = at<uint32_t>(obj, 0x38);
        uint32_t i = 0;
        while (at<uint32_t>(models, 0x24 + i * 4) == 0) i++;
        const uint32_t data = at<uint32_t>(at<uint32_t>(at<uint32_t>(models, 0x24 + i * 4), 8), 0x38);
        const uint32_t type = title_global<uint32_t>(0x00903FDC);
        if (data == 0 || at<uint32_t>(data, 0) != type) return;
        const uint32_t tree = at<uint32_t>(obj, 0x68);
        if (tree == 0) return;
        const uint32_t first = at<uint32_t>(tree, 0);
        if (first == 0 || at<uint32_t>(first, 0) != type) return;
        CallReg(&X86Context::ecx, first, 0x00086D30, {tree, frame});
    });
}

// the object in eax, dir in ebx, pos in edi
DECOMP_FUNC(002D7E30) {
    ctx.eax = decomp::DObj_GetRootAnimDelta(ctx.eax, ctx.ebx, ctx.edi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the tree info in esi
DECOMP_FUNC(002AF200) {
    ctx.eax = decomp::AnimTree_Free(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002B7C60) {
    ctx.eax = decomp::AnimTree_CheckNotes_r(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 8);
    decomp::ReturnCdecl(ctx);
}
