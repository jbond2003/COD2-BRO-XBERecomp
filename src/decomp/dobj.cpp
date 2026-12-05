// The drawn objects (DObj) and their models (XModel).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {

// DObj_SetLod: the object's (edi) level of detail (+0x90) set to lod (esi) when its first model has that level, the
// nearest lower one it has otherwise, then the nearest higher one; the model's own last level when its first part's
// table says so. eax, ecx and edx as the game leaves them
void DObj_SetLod(uint32_t obj, uint32_t lod, uint32_t& eax, uint32_t& ecx, uint32_t& edx) {
    edx = at<uint32_t>(obj, 0x38);
    if (edx == 0) return;
    eax = edx + 0x24;
    uint32_t ebx = at<uint32_t>(eax, 0);
    ecx = 0;
    while (ebx == 0) {
        ebx = at<uint32_t>(eax, 4);
        eax += 4;
        ecx++;
    }
    eax = at<uint32_t>(edx, ecx * 4 + 0x24);
    ecx = at<uint32_t>(eax, 8);
    eax = at<uint32_t>(ecx, 0x38);
    if (eax != 0) {
        ecx = at<uint32_t>(eax, 0);
        if (ecx == title_global<uint32_t>(0x00903FDC)) {
            eax = at<uint32_t>(eax, 0x60) - 1;
            if (lod == eax) {
                at<uint32_t>(obj, 0x90) = lod;
                return;
            }
        }
    }
    at<uint32_t>(obj, 0x90) = 0xFFFFFFFFu;
    if (int32_t(lod) < 5) {
        eax = at<uint32_t>(edx, lod * 4 + 0x24);
        if (eax != 0) {
            at<uint32_t>(obj, 0x90) = lod;
            return;
        }
    }
    eax = lod - 1;
    if (int32_t(eax) >= 0) {
        ecx = edx + eax * 4 + 0x24;
        do {
            if (int32_t(eax) < 5 && at<uint32_t>(ecx, 0) != 0) {
                at<uint32_t>(obj, 0x90) = eax;
                return;
            }
            eax--;
            ecx -= 4;
        } while (int32_t(eax) >= 0);
    }
    eax = lod + 1;
    if (int32_t(eax) >= 5) return;
    ecx = edx + eax * 4 + 0x24;
    do {
        if (at<uint32_t>(ecx, 0) != 0) {
            at<uint32_t>(obj, 0x90) = eax;
            return;
        }
        eax++;
        ecx += 4;
    } while (int32_t(eax) < 5);
}

// a model's first level of detail with parts (+0x24 on), from the first
uint32_t XModel_FirstLod(uint32_t model) {
    uint32_t k = 0;
    while (at<uint32_t>(model + k * 4, 0x24) == 0) k++;
    return k;
}

// XModel_GetBoneCount (cdecl: model): the bone count (+0x10) of the first level's parts' skeleton (+8), 0 without one
uint32_t XModel_GetBoneCount(uint32_t model) {
    const uint32_t k = XModel_FirstLod(model);
    if (at<uint32_t>(at<uint32_t>(model + k * 4, 0x24), 8) == 0) return 0;
    return at<uint32_t>(at<uint32_t>(at<uint32_t>(model + k * 4, 0x24), 8), 0x10);
}

// XModel_GetLodParts (level in eax, model in edx): the parts (+8) of that level, or of the first one with parts for a
// negative level
uint32_t XModel_GetLodParts(uint32_t model, int32_t lod) {
    const uint32_t k = lod >= 0 ? uint32_t(lod) : XModel_FirstLod(model);
    return at<uint32_t>(at<uint32_t>(model + k * 4, 0x24), 8);
}

// XModelParts_FindBoneByName (parts in edx, name in ebx): the index of the bone (12-byte entries at +0x14, the name
// at +4; +0x10 of them) with that name, or -1
uint32_t XModelParts_FindBoneByName(uint32_t parts, uint32_t name) {
    const uint32_t n = at<uint32_t>(parts, 0x10);
    for (uint32_t i = 0; i < n; i++)
        if (at<uint32_t>(at<uint32_t>(parts, 0x14) + i * 12, 4) == name) return i;
    return 0xFFFFFFFF;
}

// DObj_AnyModelHasFlags (object in ecx, flags in edi): 1 when any of its models (+0x38, count +0x2e) has one of the
// flags (+0x40)
uint32_t DObj_AnyModelHasFlags(uint32_t obj, uint32_t flags) {
    const uint32_t n = at<uint8_t>(obj, 0x2E);
    for (uint32_t i = 0; i < n; i++)
        if ((at<uint32_t>(at<uint32_t>(obj + i * 4, 0x38), 0x40) & flags) != 0) return 1;
    return 0;
}

// DObj_CalcBasePose (cdecl: object, its slot written): each model's (+0x38, count +0x2e) base pose through
// 0x23df00, from its bone (+0x60, 0x40 bytes each from +0x20's +0x30) and its parent's (+0x58, 0xff none)
uint32_t DObj_CalcBasePose(uint32_t obj, uint32_t slot, uint32_t eax, int32_t* calls = nullptr) {
    const uint8_t n = at<uint8_t>(obj, 0x2E);
    const uint32_t bones = at<uint32_t>(obj, 0x20);
    if (n == 0) return eax & ~0xFFu;
    // the game keeps -0x60 - object in the argument's slot (its loop counter's base)
    at<uint32_t>(slot, 0) = 0xFFFFFFA0u - obj;
    // the calls at the game's stack depth
    const uint32_t saved = t_ctx->esp;
    t_ctx->esp = saved - 0x10;
    int32_t i = 0;
    do {
        const uint8_t p = at<uint8_t>(obj + uint32_t(i), 0x58);
        const uint32_t parent = p == 0xFF ? 0 : (uint32_t(p) << 6) + bones + 0x30;
        const uint32_t bone = (uint32_t(at<uint8_t>(obj + uint32_t(i), 0x60)) << 6) + bones + 0x30;
        eax = Call(0x0023DF00, {at<uint32_t>(obj + uint32_t(i) * 4, 0x38), bone, parent});
        i++;
    } while (i < int32_t(at<uint8_t>(obj, 0x2E)));
    t_ctx->esp = saved;
    if (calls != nullptr) *calls = i;
    return eax;
}

// DObj_SetMinLod (level in eax, object in edx): the object's lowest level (+0x98) to that level when its model
// (+0x38) has it, else the nearest above, else the nearest below, else -1. eax as the game leaves it
uint32_t DObj_SetMinLod(uint32_t obj, uint32_t lod) {
    at<uint32_t>(obj, 0x98) = 0xFFFFFFFF;
    if (int32_t(lod) < 5) {
        const uint32_t model = at<uint32_t>(obj, 0x38);
        if (at<uint32_t>(model + lod * 4, 0x24) != 0) {
            at<uint32_t>(obj, 0x98) = lod;
            return model;
        }
    }
    uint32_t c = lod + 1;
    if (int32_t(c) < 5) {
        uint32_t off = c * 4 + 0x24;
        while (int32_t(off) < 0x38) {
            if (at<uint32_t>(off + at<uint32_t>(obj, 0x38), 0) != 0) {
                at<uint32_t>(obj, 0x98) = c;
                return off;
            }
            off += 4;
            c++;
        }
    }
    uint32_t e = lod - 1;
    if (int32_t(e) < 0) return e;
    uint32_t off = e * 4 + 0x24;
    do {
        if (int32_t(e) < 5 && at<uint32_t>(off + at<uint32_t>(obj, 0x38), 0) != 0) {
            at<uint32_t>(obj, 0x98) = e;
            return e;
        }
        e--;
        off -= 4;
    } while (int32_t(e) >= 0);
    return e;
}

// Bounds_AddPoints8 (box in edi: min +0, max +0x10; axis in esi; cdecl: bounds): the box's 8 corners turned by the
// axis, each added to the bounds through 0x29380 from the game's aligned frame. xmm3 and xmm4 as the game leaves them
uint32_t Bounds_AddPoints8(uint32_t box, uint32_t axis, uint32_t bounds, uint32_t esp) {
    auto& x = t_ctx->xmm;
    const uint32_t frame = (esp - 4) & ~0x0Fu;
    const uint32_t point = frame - 0x10;
    uint32_t eax = bounds;
    for (uint32_t k = 0; k < 8; k++) {
        const float x2 = at<float>(box, (k & 4) != 0 ? 0x00 : 0x10);
        const float x0 = at<float>(box, (k & 2) != 0 ? 0x04 : 0x14);
        const float x1 = at<float>(box, (k & 1) != 0 ? 0x08 : 0x18);
        float t = at<float>(axis, 0x00) * x2;
        float u = x1 * at<float>(axis, 0x18);
        t = t + u;
        u = x0 * at<float>(axis, 0x0C);
        t = t + u;
        at<float>(point, 0) = t;
        t = at<float>(axis, 0x10) * x0;
        const float x0b = x0 * at<float>(axis, 0x14);
        u = at<float>(axis, 0x1C) * x1;
        t = t + u;
        u = at<float>(axis, 0x04) * x2;
        t = t + u;
        at<float>(point, 4) = t;
        t = at<float>(axis, 0x20) * x1;
        const float x1b = at<float>(axis, 0x08) * x2;
        t = t + x1b;
        t = t + x0b;
        at<float>(point, 8) = t;
        x[3].f[0] = t;
        x[3].u[1] = x[3].u[2] = x[3].u[3] = 0;
        x[4].f[0] = u;
        x[4].u[1] = x[4].u[2] = x[4].u[3] = 0;
        const uint32_t saved = t_ctx->esp;
        t_ctx->esp = frame - 0x20;
        eax = CallRegs(0x00029380, {{&X86Context::eax, bounds}, {&X86Context::ecx, point}}, {});
        t_ctx->esp = saved;
    }
    return eax;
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

// the model of the object's bone (bone indices run on through the models, +0x38, count +0x2e): its parts, and the
// bone's index in them; false past the last. The count is written to the bone's argument slot, as the game does
bool DObj_FindBoneModel(uint32_t obj, uint32_t bone, uint32_t slot, uint32_t& parts, uint32_t& base, uint32_t& model) {
    const uint32_t n = at<uint8_t>(obj, 0x2E);
    at<uint32_t>(slot, 0) = n;
    base = 0;
    for (model = 0; int32_t(model) < int32_t(at<uint32_t>(slot, 0)); model++) {
        const uint32_t m = at<uint32_t>(obj + model * 4, 0x38);
        parts = at<uint32_t>(at<uint32_t>(m + XModel_FirstLod(m) * 4, 0x24), 8);
        const uint32_t count = at<uint32_t>(parts, 0x10);
        if (int32_t(bone - base) < int32_t(count)) return true;
        base += count;
    }
    return false;
}

// DObj_GetBoneParent (stdcall: object, bone): the bone's parent: for a later model's first bone the model's parent
// bone (+0x58), else the bone's own (+8 of its 12-byte entry at parts +0x14; an index out of range taken as 0); -1
// past the last bone
uint32_t DObj_GetBoneParent(uint32_t obj, uint32_t bone, uint32_t slot) {
    uint32_t parts = 0, base = 0, model = 0;
    if (!DObj_FindBoneModel(obj, bone, slot, parts, base, model)) return 0xFFFFFFFF;
    if (int32_t(model) > 0 && bone == base) return at<uint8_t>(model + obj, 0x58);
    uint32_t i = bone - base;
    if (i >= at<uint32_t>(parts, 0x10)) i = 0;
    return at<uint32_t>(at<uint32_t>(parts, 0x14) + i * 12, 8);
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

// the release of an object's anim states (+0x68 on, 0x86da0 then 0x939b0), in its memory context (+0x34 unless -1;
// 0x95f5d0 kept in the game's local)
struct InContext {
    uint32_t id;
    uint8_t saved = 0;
    uint32_t pushed = 0;  // MemContext_Push's eax
    explicit InContext(uint32_t context) : id(context) {
        if (id == 0xFFFFFFFF) return;
        saved = title_global<uint8_t>(0x0095F5D0);
        title_global<uint8_t>(0x0095F5D1) = 0;
        title_global<uint8_t>(0x0095F5D0) = 1;
        pushed =
            CallRegs(0x0028F6C0, {{&X86Context::esi, title_global<uint32_t>(0x0095F638)}, {&X86Context::edi, id}}, {});
    }
    // MemContext_Pop's eax, or eax as given
    uint32_t Leave(uint32_t eax) const {
        if (id == 0xFFFFFFFF) return eax;
        title_global<uint8_t>(0x0095F5D1) = 0;
        title_global<uint8_t>(0x0095F5D0) = saved;
        return CallReg(&X86Context::edx, title_global<uint32_t>(0x0095F638), 0x0028C690, {});
    }
};

void ReleaseAnimState(uint32_t state) {
    CallReg(&X86Context::ecx, state, 0x00086DA0, {});
    Call(0x000939B0, {state});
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

// DObj_GetBoneIndex (object in eax; stdcall: name): the index, run on through the models (+0x38, count +0x2e), of
// the first bone with that name (12-byte entries at parts +0x14, the name at +4), or -1. The game keeps its model
// pointer in the name's argument slot
uint32_t DObj_GetBoneIndex(uint32_t obj, uint32_t name, uint32_t slot) {
    const int32_t n = at<uint8_t>(obj, 0x2E);
    if (n <= 0) return 0xFFFFFFFF;
    uint32_t base = 0;
    uint32_t models = obj + 0x38;
    at<uint32_t>(slot, 0) = models;
    for (int32_t i = 0; i < n; i++) {
        const uint32_t model = at<uint32_t>(models, 0);
        const uint32_t parts = at<uint32_t>(at<uint32_t>(model + XModel_FirstLod(model) * 4, 0x24), 8);
        const uint32_t count = at<uint32_t>(parts, 0x10);
        for (uint32_t j = 0; j < count; j++) {
            const uint32_t k = j < count ? j : 0;
            if (at<uint32_t>(at<uint32_t>(parts, 0x14) + k * 12, 4) == name) {
                if (int32_t(j) >= 0) return base + j;
                break;
            }
        }
        const uint32_t lod = at<uint32_t>(model + XModel_FirstLod(model) * 4, 0x24);
        if (at<uint32_t>(lod, 8) != 0) base += at<uint32_t>(at<uint32_t>(lod, 8), 0x10);
        models += 4;
        at<uint32_t>(slot, 0) = models;
    }
    return 0xFFFFFFFF;
}

// BoneMatrix_Load (source in eax, destination in ecx): the four rows of a bone matrix (x y z, 16 bytes apart) into
// four 16-byte rows {x, y, z, x}. The game leaves the last row in xmm0, its z and y in xmm1 and xmm2, its z in eax,
// its x in edx and the last row's address in ecx
void BoneMatrix_Load(uint32_t src, uint32_t dst) {
    for (uint32_t r = 0; r < 4; r++) {
        const uint32_t x = at<uint32_t>(src, r * 0x10);
        const uint32_t y = at<uint32_t>(src, r * 0x10 + 4);
        const uint32_t z = at<uint32_t>(src, r * 0x10 + 8);
        at<uint32_t>(dst, r * 0x10) = x;
        at<uint32_t>(dst, r * 0x10 + 4) = y;
        at<uint32_t>(dst, r * 0x10 + 8) = z;
        at<uint32_t>(dst, r * 0x10 + 12) = x;
    }
    auto& c = *t_ctx;
    for (uint32_t k = 0; k < 4; k++) c.xmm[0].u[k] = at<uint32_t>(dst, 0x30 + k * 4);
    c.xmm[1].u[0] = at<uint32_t>(src, 0x38);
    c.xmm[2].u[0] = at<uint32_t>(src, 0x34);
    for (uint32_t k = 1; k < 4; k++) c.xmm[1].u[k] = c.xmm[2].u[k] = 0;
    c.eax = at<uint32_t>(src, 0x38);
    c.edx = at<uint32_t>(src, 0x30);
    c.ecx = dst + 0x30;
}

// BoneMatrix_Store (destination in eax, source in ecx): x y z of four 16-byte rows into a bone matrix, the fourth
// dwords left. The game leaves the last row's z in xmm0 and edx, its w in ecx, {z, z, k, k} in xmm2 and k (16 bytes
// at 0x82ecb0) in xmm1
void BoneMatrix_Store(uint32_t dst, uint32_t src) {
    for (uint32_t r = 0; r < 4; r++)
        for (uint32_t k = 0; k < 3; k++) at<uint32_t>(dst, r * 0x10 + k * 4) = at<uint32_t>(src, r * 0x10 + k * 4);
    auto& c = *t_ctx;
    const uint32_t z = at<uint32_t>(src, 0x38);
    for (uint32_t k = 0; k < 4; k++) c.xmm[1].u[k] = title_global<uint32_t>(0x0082ECB0 + k * 4);
    c.xmm[2].u[0] = c.xmm[2].u[1] = z;
    c.xmm[2].u[2] = c.xmm[2].u[3] = c.xmm[1].u[0];
    c.xmm[0].u[0] = z;
    c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
    c.edx = z;
    c.ecx = at<uint32_t>(src, 0x3C);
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

// XModel_TransformBones (cdecl: model, bones, parent): the model's bones (the first level's count, 0x40 bytes each)
// moved under the parent's matrix, row by row in packed SSE: rotation rows (x * p0 + y * p1) + z * p2, the
// translation ((p3 + x * p0) + y * p1) + z * p2; the rows go through BoneMatrix_Load and BoneMatrix_Store
void XModel_TransformBones(uint32_t model, uint32_t bones, uint32_t parent) {
    const uint32_t k = XModel_FirstLod(model);
    const int32_t n = int32_t(at<uint32_t>(at<uint32_t>(at<uint32_t>(model + k * 4, 0x24), 8), 0x10));
    GuestArray<uint32_t, 48> rows({});
    const uint32_t p = rows.addr(), b = p + 0x40, out = p + 0x80;
    BoneMatrix_Load(parent, p);
    for (int32_t i = 0; i < n; i++) {
        const uint32_t bone = bones + uint32_t(i) * 0x40;
        BoneMatrix_Load(bone, b);
        for (uint32_t r = 0; r < 4; r++) {
            const float x = at<float>(b, r * 0x10);
            const float y = at<float>(b, r * 0x10 + 4);
            const float z = at<float>(b, r * 0x10 + 8);
            for (uint32_t l = 0; l < 4; l++) {
                const float px = at<float>(p, l * 4) * x;
                const float py = at<float>(p, 0x10 + l * 4) * y;
                const float pz = at<float>(p, 0x20 + l * 4) * z;
                float v;
                if (r < 3) {
                    v = px + py;
                } else {
                    v = at<float>(p, 0x30 + l * 4) + px;
                    v = v + py;
                }
                v = v + pz;
                at<float>(out, r * 0x10 + l * 4) = v;
            }
        }
        BoneMatrix_Store(bone, out);
        // the registers the game leaves: eax the bone, xmm3 the last row, xmm4 its x, xmm5 and xmm6 the third row's
        // z and y terms
        auto& c = *t_ctx;
        c.eax = bone;
        for (uint32_t l = 0; l < 4; l++) {
            c.xmm[3].u[l] = at<uint32_t>(out, 0x30 + l * 4);
            c.xmm[4].u[l] = at<uint32_t>(b, 0x30);
            c.xmm[5].f[l] = at<float>(p, 0x20 + l * 4) * at<float>(b, 0x28);
            c.xmm[6].f[l] = at<float>(p, 0x10 + l * 4) * at<float>(b, 0x24);
        }
    }
}

}  // namespace decomp

// the object in edi, the level in esi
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

// the object in ecx, the flags in edi
DECOMP_FUNC(0023A560) {
    ctx.eax = decomp::DObj_AnyModelHasFlags(ctx.ecx, ctx.edi);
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

// the box in edi, the axis in esi
DECOMP_FUNC(0023C400) {
    ctx.eax = decomp::Bounds_AddPoints8(ctx.edi, ctx.esi, decomp::Arg(ctx, 0), ctx.esp);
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

DECOMP_FUNC(0023A2A0) {
    ctx.eax = decomp::DObj_GetBoneParent(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 8);
    ctx.esp += 4 + 8;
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
