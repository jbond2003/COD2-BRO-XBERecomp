// anim / dobj: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include "decomp/regs.h"
#include <cmath>
#include "kernel/memory.h"
#include <bit>
#include <vector>

// ---- from anim_misc.cpp ----
// Animation leftovers, decompiled: a model's root transform from its animation tree, and an animation tree's set up
// (its animations registered and reset).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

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
}  // namespace
}  // namespace

// cdecl: the out and the model; xmm0 left 0 and xmm1 the identity rotation, as the game's code leaves them
DECOMP_FUNC(002B7BA0) {
    ctx.eax = decomp::DObj_GetAnimRootTransform(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0, ctx.xmm[1].u[i] = 0;
    ctx.xmm[1].f[3] = decomp::g(0x0083EB20);
    decomp::ReturnCdecl(ctx);
}

// ---- from dobj.cpp ----
// The drawn objects (DObj) and their models (XModel).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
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
uint32_t Bounds_AddPoints8(uint32_t box, uint32_t axis, uint32_t bounds, uint32_t esp);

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

namespace {

// calls made at the game's stack depth (esp as the game has it at the call)
struct GameEsp {
    uint32_t saved;
    explicit GameEsp(uint32_t esp) : saved(t_ctx->esp) { t_ctx->esp = esp; }
    ~GameEsp() { t_ctx->esp = saved; }
    GameEsp(const GameEsp&) = delete;
    GameEsp& operator=(const GameEsp&) = delete;
};

// movss from memory: lane 0 the value, the others 0
void SetScalar(int r, float v) {
    t_ctx->xmm[r].f[0] = v;
    t_ctx->xmm[r].u[1] = t_ctx->xmm[r].u[2] = t_ctx->xmm[r].u[3] = 0;
}

// rows and packed SSE lanes, as the game's matrix code uses them
X86Xmm Row(uint32_t addr) {
    X86Xmm r;
    for (uint32_t l = 0; l < 4; l++) r.u[l] = at<uint32_t>(addr, l * 4);
    return r;
}
X86Xmm Splat(float f) {
    X86Xmm r;
    for (uint32_t l = 0; l < 4; l++) r.f[l] = f;
    return r;
}
void MulPs(X86Xmm& a, const X86Xmm& b) {
    for (uint32_t l = 0; l < 4; l++) a.f[l] = a.f[l] * b.f[l];
}
void AddPs(X86Xmm& a, const X86Xmm& b) {
    for (uint32_t l = 0; l < 4; l++) a.f[l] = a.f[l] + b.f[l];
}
void PutRow(uint32_t addr, const X86Xmm& r) {
    for (uint32_t l = 0; l < 4; l++) at<uint32_t>(addr, l * 4) = r.u[l];
}
}  // namespace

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

// a model's first level's parts (+8 of its first level with parts)
uint32_t XModel_FirstParts(uint32_t model) {
    return at<uint32_t>(at<uint32_t>(model + XModel_FirstLod(model) * 4, 0x24), 8);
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

// XModel_CalcBoneChildrenOrtho (cdecl: model, matrices, parent): XModel_CalcBoneChildren for a skeleton whose
// matrices are full 4x4 (all four lanes): each bone after the parent whose parent it is (the first level's parts'
// +0x14 entries, parent at +8) has its matrix multiplied under the parent's, rows (p0 * x + p1 * y) + p2 * z and the
// translation ((p3 + p0 * x) + p1 * y) + p2 * z in packed SSE, is made orthonormal again (Matrix_Orthonormalize
// 0x2cede0) and has its own children done the same way. eax the parent, xmm0-3 as the game leaves them. esp the
// function's entry esp
uint32_t XModel_CalcBoneChildrenOrtho(uint32_t model, uint32_t matrices, uint32_t parent, uint32_t esp) {
    auto& x = t_ctx->xmm;
    GameEsp ge(((esp - 4) & ~0xFu) - 0x180);
    const uint32_t parts = XModel_FirstParts(model);
    auto Lane = [&](int d, int s, int l) {
        const float v = x[s].f[l];
        x[d] = Splat(v);
    };
    for (int32_t b = int32_t(parent) + 1; b < int32_t(parts != 0 ? at<uint32_t>(parts, 0x10) : 0); b++) {
        const uint32_t i = uint32_t(b) < at<uint32_t>(parts, 0x10) ? uint32_t(b) : 0;
        if (at<uint32_t>(at<uint32_t>(parts, 0x14), i * 12 + 8) != parent) continue;
        const uint32_t pm = (parent << 6) + matrices, cm = matrices + uint32_t(b) * 0x40;
        X86Xmm rows[3];
        for (uint32_t r = 0; r < 3; r++) {
            x[0] = Row(cm + r * 0x10);
            Lane(1, 0, 2), x[2] = Row(pm + 0x20), MulPs(x[2], x[1]);
            Lane(1, 0, 1), x[3] = Row(pm + 0x10), MulPs(x[3], x[1]);
            Lane(1, 0, 0), x[0] = Row(pm), MulPs(x[0], x[1]);
            AddPs(x[0], x[3]), AddPs(x[0], x[2]);
            rows[r] = x[0];
        }
        for (uint32_t r = 0; r < 3; r++) PutRow(cm + r * 0x10, rows[r]);
        x[0] = Row(cm + 0x30);
        Lane(1, 0, 2), x[2] = Row(pm + 0x20), MulPs(x[2], x[1]);
        Lane(1, 0, 1), x[3] = Row(pm + 0x10), MulPs(x[3], x[1]);
        Lane(1, 0, 0), x[0] = Row(pm), MulPs(x[0], x[1]);
        x[1] = Row(pm + 0x30);
        AddPs(x[1], x[0]), AddPs(x[1], x[3]), AddPs(x[1], x[2]);
        PutRow(cm + 0x30, x[1]);
        CallRegs(0x002CEDE0, {{&X86Context::eax, cm + 0x30}, {&X86Context::ecx, cm}}, {});
        Call(0x002D7310, {model, matrices, uint32_t(b)});
    }
    return parent;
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
}  // namespace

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
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// XModelParts_FindBoneByName (parts in edx, name in ebx): the index of the bone (12-byte entries at +0x14, the name
// at +4; +0x10 of them) with that name, or -1
static void XModelParts_FindBoneByName(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000291D0 push ebp
    Push(c, c.esi);  // 000291D1 push esi
    c.esi = R32(c.edx + 0x10u);  // 000291D2 mov esi, [edx+0x10]
    c.eax = 0u;  // 000291D5 xor eax, eax
    ua = c.esi;
    Push(c, c.edi);  // 000291D9 push edi
    if (int32_t(ua) == 0) goto loc_000291F9;  // 000291DA jbe 0x000291F9
    c.edi = c.esi;  // 000291DC mov edi, esi
    c.edi = c.edi;  // 000291DE mov edi, edi
loc_000291E0:
    ua = c.eax; ub = c.edi;
    c.ecx = c.eax;  // 000291E2 mov ecx, eax
    if (ua >= ub) {  // 000291E4 jb 0x000291E8
        c.ecx = 0u;  // 000291E6 xor ecx, ecx
    }
    c.ebp = R32(c.edx + 0x14u);  // 000291E8 mov ebp, [edx+0x14]
    c.ecx = c.ecx + c.ecx * 2;  // 000291EB lea ecx, [ecx+ecx*2]
    if (R32(c.ebp + c.ecx * 4 + 0x4u) == c.ebx) goto loc_000291FC;  // 000291F2 jz 0x000291FC
    c.eax = c.eax + 1u;  // 000291F4 inc eax
    if (c.eax < c.esi) goto loc_000291E0;  // 000291F7 jb 0x000291E0
loc_000291F9:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000291F9 or eax, 0xFFFFFFFF
loc_000291FC:
    c.edi = Pop(c);  // 000291FC pop edi
    c.esi = Pop(c);  // 000291FD pop esi
    c.ebp = Pop(c);  // 000291FE pop ebp
    return Ret(c);  // 000291FF ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000291D0) { decomp::exact::XModelParts_FindBoneByName(ctx); }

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

// the object in eax, the name in esi
DECOMP_FUNC(0023AEA0) {
    ctx.eax = decomp::DObj_GetTagIndex(ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the parts in esi
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
}  // namespace decomp::exact
namespace decomp::exact {
static void XModel_ResolveBoneNames(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (c.esi == 0) goto loc_00241F0A;  // 00241EA2 jz 0x00241F0A
    c.eax = R32(c.esi + 0x14u);  // 00241EA4 mov eax, [esi+0x14]
    c.ecx = R32(c.eax + 0x4u);  // 00241EA7 mov ecx, [eax+0x04]
    if (c.ecx != 0) goto loc_00241F0A;  // 00241EAC jnz 0x00241F0A
    c.eax = R32(c.esi + 0x10u);  // 00241EAE mov eax, [esi+0x10]
    Push(c, c.edi);  // 00241EB1 push edi
    c.edi = 0u;  // 00241EB2 xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_00241F09;  // 00241EB6 jbe 0x00241F09
    Push(c, c.ebx);  // 00241EB8 push ebx
    Push(c, c.ebp);  // 00241EB9 push ebp
    c.ebx = c.ebx;  // 00241EBA lea ebx, [ebx]
loc_00241EC0:
    ua = c.edi; ub = R32(c.esi + 0x10u);
    c.eax = c.edi;  // 00241EC3 mov eax, edi
    if (ua >= ub) {  // 00241EC5 jb 0x00241EC9
        c.eax = 0u;  // 00241EC7 xor eax, eax
    }
    c.edx = R32(c.esi + 0x14u);  // 00241EC9 mov edx, [esi+0x14]
    c.ecx = c.eax + c.eax * 2;  // 00241ECC lea ecx, [eax+eax*2]
    c.ebx = R32(c.edx + c.ecx * 4);  // 00241ECF mov ebx, [edx+ecx*4]
    if (c.ebx != 0) {  // 00241ED4 jz 0x00241EEA
        Push(c, c.ebx);  // 00241ED6 push ebx
        CallAt(c, 0x002F5470, 0x00241EDC);  // 00241ED7 call 0x002F5470
        c.ebp = c.eax;  // 00241EDC mov ebp, eax
        Push(c, c.ebx);  // 00241EDE push ebx
        Push(c, c.ebp);  // 00241EDF push ebp
        CallAt(c, 0x00300B30, 0x00241EE5);  // 00241EE0 call 0x00300B30
        c.esp = c.esp + 0xCu;  // 00241EE5 add esp, 0x0C
        goto loc_00241EEC;  // 00241EE8 jmp 0x00241EEC
    }
    c.ebp = 0u;  // 00241EEA xor ebp, ebp
loc_00241EEC:
    ua = c.edi; ub = R32(c.esi + 0x10u);
    c.eax = c.edi;  // 00241EEF mov eax, edi
    if (ua >= ub) {  // 00241EF1 jb 0x00241EF5
        c.eax = 0u;  // 00241EF3 xor eax, eax
    }
    c.ecx = R32(c.esi + 0x14u);  // 00241EF5 mov ecx, [esi+0x14]
    c.eax = c.eax + c.eax * 2;  // 00241EF8 lea eax, [eax+eax*2]
    W32(c.ecx + c.eax * 4 + 0x4u, c.ebp);  // 00241EFB mov [ecx+eax*4+0x04], ebp
    c.eax = R32(c.esi + 0x10u);  // 00241EFF mov eax, [esi+0x10]
    c.edi = c.edi + 1u;  // 00241F02 inc edi
    if (c.edi < c.eax) goto loc_00241EC0;  // 00241F05 jb 0x00241EC0
    c.ebp = Pop(c);  // 00241F07 pop ebp
    c.ebx = Pop(c);  // 00241F08 pop ebx
loc_00241F09:
    c.edi = Pop(c);  // 00241F09 pop edi
loc_00241F0A:
    return Ret(c);  // 00241F0A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00241EA0) { decomp::exact::XModel_ResolveBoneNames(ctx); }

// the object in edi
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// DObj_Free (object in edi; cdecl: free the trees): the skeleton (+0x20) freed to its memory context (+0x34) or the
// heap, each tree (+0, count +0x2e) cleared and freed when asked, the tree slots emptied, the flags word (+0x2c) to 0
static void DObj_Free(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.edi + 0x34u);  // 00240CE0 mov eax, [edi+0x34]
    ua = c.eax; ub = 0xFFFFFFFFu;
    Push(c, c.ebx);  // 00240CE6 push ebx
    Push(c, c.ebp);  // 00240CE7 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00240CE8 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00240CEC push esi
    c.esi = R32(c.edi + 0x20u);  // 00240CED mov esi, [edi+0x20]
    if (ua == ub) goto loc_00240D15;  // 00240CF0 jz 0x00240D15
    if (int32_t(c.eax) < 0) goto loc_00240D07;  // 00240CF4 jl 0x00240D07
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_00240D07;  // 00240CF9 jnl 0x00240D07
    c.ecx = R32(0x95F638u);  // 00240CFB mov ecx, [0x0095F638]
    c.eax = R32(c.ecx + c.eax * 4 + 0x38u);  // 00240D01 mov eax, [ecx+eax*4+0x38]
    goto loc_00240D09;  // 00240D05 jmp 0x00240D09
loc_00240D07:
    c.eax = 0u;  // 00240D07 xor eax, eax
loc_00240D09:
    Push(c, c.esi);  // 00240D09 push esi
    c.ecx = c.eax;  // 00240D0A mov ecx, eax
    CallAt(c, 0x0028BFC0, 0x00240D11);  // 00240D0C call 0x0028BFC0
    if ((c.eax & 0xFF) != 0) goto loc_00240D1E;  // 00240D13 jnz 0x00240D1E
loc_00240D15:
    Push(c, c.esi);  // 00240D15 push esi
    CallAt(c, 0x000428D0, 0x00240D1B);  // 00240D16 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 00240D1B add esp, 0x04
loc_00240D1E:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x2Eu)));  // 00240D1E mov al, byte ptr [edi+0x2E]
    c.ebx = 0u;  // 00240D21 xor ebx, ebx
    if (int8_t((c.eax & 0xFF)) == 0) goto loc_00240D52;  // 00240D25 jbe 0x00240D52
loc_00240D27:
    c.esi = R32(c.edi + c.ebx * 4);  // 00240D27 mov esi, [edi+ebx*4]
    if (c.esi != 0) {  // 00240D2C jz 0x00240D49
        if (c.ebp != 0) {  // 00240D30 jz 0x00240D42
            Push(c, 0x0u);  // 00240D32 push 0x00
            Push(c, c.esi);  // 00240D34 push esi
            CallAt(c, 0x002C3AE0, 0x00240D3A);  // 00240D35 call 0x002C3AE0
            c.esp = c.esp + 0x8u;  // 00240D3A add esp, 0x08
            CallAt(c, 0x002AF200, 0x00240D42);  // 00240D3D call 0x002AF200
        }
        W32(c.edi + c.ebx * 4, 0x0u);  // 00240D42 mov dword ptr [edi+ebx*4], 0x00
    }
    c.edx = uint32_t(R8(c.edi + 0x2Eu));  // 00240D49 movzx edx, byte ptr [edi+0x2E]
    c.ebx = c.ebx + 1u;  // 00240D4D inc ebx
    if (int32_t(c.ebx) < int32_t(c.edx)) goto loc_00240D27;  // 00240D50 jl 0x00240D27
loc_00240D52:
    ua = uint32_t(R16(c.edi + 0x2Cu)); ub = 0x0u;
    c.esi = Pop(c);  // 00240D57 pop esi
    c.ebp = Pop(c);  // 00240D58 pop ebp
    c.ebx = Pop(c);  // 00240D59 pop ebx
    if (ua != ub) {  // 00240D5A jz 0x00240D62
        W16(c.edi + 0x2Cu, uint16_t(0x0u));  // 00240D5C mov word ptr [edi+0x2C], 0x00
    }
    return Ret(c);  // 00240D62 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00240CE0) { decomp::exact::DObj_Free(ctx); }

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

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// XModel_Free (stdcall: object): its 8 anim states released (the slots kept), its handle (+0x8c) given back to the
// free bits at 0x981370 (generation at 0x98141c bumped, the entry at 0x981418 cleared) when it is still live, +0x88
// marked 0xafafafaf. eax as the game leaves it
static void XModel_Free(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0023CEA0 sub esp, 0x08
    Push(c, c.ebx);  // 0023CEA3 push ebx
    Push(c, c.ebp);  // 0023CEA4 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0023CEA5 mov ebp, [esp+0x14]
    c.ebx = R32(c.ebp + 0x34u);  // 0023CEA9 mov ebx, [ebp+0x34]
    ua = c.ebx; ub = 0xFFFFFFFFu;
    Push(c, c.esi);  // 0023CEAF push esi
    Push(c, c.edi);  // 0023CEB0 push edi
    if (ua != ub) {  // 0023CEB1 jz 0x0023CED7
        SetLow8(c.eax, uint32_t(R8(0x95F5D0u)));  // 0023CEB3 mov al, byte ptr [0x0095F5D0]
        c.esi = R32(0x95F638u);  // 0023CEB8 mov esi, [0x0095F638]
        c.edi = c.ebx;  // 0023CEBE mov edi, ebx
        W8(0x95F5D1u, uint8_t(0x0u));  // 0023CEC0 mov byte ptr [0x0095F5D1], 0x00
        W8(0x95F5D0u, uint8_t(0x1u));  // 0023CEC7 mov byte ptr [0x0095F5D0], 0x01
        W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 0023CECE mov byte ptr [esp+0x14], al
        CallAt(c, 0x0028F6C0, 0x0023CED7);  // 0023CED2 call 0x0028F6C0
    }
    c.ebp = c.ebp + 0x68u;  // 0023CED7 add ebp, 0x68
    c.edi = 0x8u;  // 0023CEDA mov edi, 0x08
loc_0023CEE0:
    c.esi = R32(c.ebp);  // 0023CEE0 mov esi, [ebp]
    if (c.esi != 0) {  // 0023CEE5 jz 0x0023CEF7
        c.ecx = c.esi;  // 0023CEE7 mov ecx, esi
        CallAt(c, 0x00086DA0, 0x0023CEEE);  // 0023CEE9 call 0x00086DA0
        Push(c, c.esi);  // 0023CEEE push esi
        CallAt(c, 0x000939B0, 0x0023CEF4);  // 0023CEEF call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0023CEF4 add esp, 0x04
    }
    c.ebp = c.ebp + 0x4u;  // 0023CEF7 add ebp, 0x04
    c.edi = c.edi - 1u;  // 0023CEFA dec edi
    if (c.edi != 0) goto loc_0023CEE0;  // 0023CEFB jnz 0x0023CEE0
    c.esi = R32(c.esp + 0x1Cu);  // 0023CEFD mov esi, [esp+0x1C]
    c.eax = R32(c.esi + 0x8Cu);  // 0023CF01 mov eax, [esi+0x8C]
    if (c.eax == 0) goto loc_0023CF53;  // 0023CF09 jz 0x0023CF53
    c.edx = c.eax;  // 0023CF0B mov edx, eax
    c.edx = c.edx & 0xFFFu;  // 0023CF0D and edx, 0xFFF
    if (int32_t(c.edx) >= int32_t(0x540u)) goto loc_0023CF53;  // 0023CF19 jnl 0x0023CF53
    c.ecx = R32(c.edx * 8 + 0x98141Cu);  // 0023CF1B mov ecx, [edx*8+0x98141C]
    c.eax = c.eax >> 12u;  // 0023CF22 shr eax, 0x0C
    if (c.ecx != c.eax) goto loc_0023CF53;  // 0023CF27 jnz 0x0023CF53
    c.ecx = c.edx;  // 0023CF29 mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 0023CF2B and ecx, 0x1F
    c.edi = 0x1u;  // 0023CF2E mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 0023CF33 shl edi, cl
    c.eax = c.edx;  // 0023CF35 mov eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0023CF37 sar eax, 0x05
    W32(c.eax * 4 + 0x981370u, R32(c.eax * 4 + 0x981370u) | c.edi);  // 0023CF3A or [eax*4+0x981370], edi
    W32(c.edx * 8 + 0x98141Cu, R32(c.edx * 8 + 0x98141Cu) + 1u);  // 0023CF41 inc [edx*8+0x98141C]
    W32(c.edx * 8 + 0x981418u, 0x0u);  // 0023CF48 mov dword ptr [edx*8+0x981418], 0x00
loc_0023CF53:
    c.edi = Pop(c);  // 0023CF53 pop edi
    W32(c.esi + 0x88u, 0xAFAFAFAFu);  // 0023CF54 mov dword ptr [esi+0x88], 0xAFAFAFAF
    c.esi = Pop(c);  // 0023CF5E pop esi
    c.ebp = Pop(c);  // 0023CF5F pop ebp
    ua = c.ebx; ub = 0xFFFFFFFFu;
    c.ebx = Pop(c);  // 0023CF63 pop ebx
    if (ua != ub) {  // 0023CF64 jz 0x0023CF81
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 0023CF66 mov al, byte ptr [esp+0x04]
        c.edx = R32(0x95F638u);  // 0023CF6A mov edx, [0x0095F638]
        W8(0x95F5D1u, uint8_t(0x0u));  // 0023CF70 mov byte ptr [0x0095F5D1], 0x00
        W8(0x95F5D0u, uint8_t((c.eax & 0xFF)));  // 0023CF77 mov byte ptr [0x0095F5D0], al
        CallAt(c, 0x0028C690, 0x0023CF81);  // 0023CF7C call 0x0028C690
    }
    c.esp = c.esp + 0x8u;  // 0023CF81 add esp, 0x08
    return Ret(c, 0x4);  // 0023CF84 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(0023CEA0) { decomp::exact::XModel_Free(ctx); }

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

namespace decomp::exact {
// DObj_CreateSkeleton (cdecl: object, its slot written): the bone matrices (+0x20: a 0x30-byte header cleared, then
// 0x40 bytes per bone, count +0x2f) from the object's memory context (+0x34, -1 for none) or the heap, 16-aligned,
// then every model's base pose (DObj_CalcBasePose); returns the model count
static void DObj_CreateSkeleton(X86Context& c) {
    Push(c, c.ebx);  // 00240C00 push ebx
    Push(c, c.ebp);  // 00240C01 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00240C02 mov ebp, [esp+0x0C]
    c.eax = R32(c.ebp + 0x34u);  // 00240C06 mov eax, [ebp+0x34]
    Push(c, c.esi);  // 00240C09 push esi
    Push(c, c.edi);  // 00240C0A push edi
    c.edi = uint32_t(R8(c.ebp + 0x2Fu));  // 00240C0B movzx edi, byte ptr [ebp+0x2F]
    c.edi = c.edi << 6u;  // 00240C0F shl edi, 0x06
    c.edi = c.edi + 0x30u;  // 00240C12 add edi, 0x30
    c.ebx = 0u;  // 00240C15 xor ebx, ebx
    if (c.eax == 0xFFFFFFFFu) goto loc_00240C41;  // 00240C1A jz 0x00240C41
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_00240C31;  // 00240C1E jl 0x00240C31
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_00240C31;  // 00240C23 jnl 0x00240C31
    c.ecx = R32(0x95F638u);  // 00240C25 mov ecx, [0x0095F638]
    c.eax = R32(c.ecx + c.eax * 4 + 0x38u);  // 00240C2B mov eax, [ecx+eax*4+0x38]
    goto loc_00240C33;  // 00240C2F jmp 0x00240C33
loc_00240C31:
    c.eax = 0u;  // 00240C31 xor eax, eax
loc_00240C33:
    Push(c, c.edi);  // 00240C33 push edi
    Push(c, 0x20u);  // 00240C34 push 0x20
    c.ecx = c.eax;  // 00240C36 mov ecx, eax
    CallAt(c, 0x0028C0F0, 0x00240C3D);  // 00240C38 call 0x0028C0F0
    if (c.eax != c.ebx) goto loc_00240C4C;  // 00240C3F jnz 0x00240C4C
loc_00240C41:
    Push(c, c.edi);  // 00240C41 push edi
    Push(c, 0x20u);  // 00240C42 push 0x20
    CallAt(c, 0x00042C50, 0x00240C49);  // 00240C44 call 0x00042C50
    c.esp = c.esp + 0x8u;  // 00240C49 add esp, 0x08
loc_00240C4C:
    c.esi = c.eax;  // 00240C4C mov esi, eax
    W32(c.ebp + 0x20u, c.esi);  // 00240C4E mov [ebp+0x20], esi
    W32(c.esi, c.ebx);  // 00240C51 mov [esi], ebx
    W32(c.esi + 0x10u, c.ebx);  // 00240C53 mov [esi+0x10], ebx
    W32(c.esi + 0x20u, c.ebx);  // 00240C56 mov [esi+0x20], ebx
    W32(c.esi + 0x4u, c.ebx);  // 00240C59 mov [esi+0x04], ebx
    W32(c.esi + 0x14u, c.ebx);  // 00240C5C mov [esi+0x14], ebx
    W32(c.esi + 0x24u, c.ebx);  // 00240C5F mov [esi+0x24], ebx
    W32(c.esi + 0x8u, c.ebx);  // 00240C62 mov [esi+0x08], ebx
    W32(c.esi + 0x18u, c.ebx);  // 00240C65 mov [esi+0x18], ebx
    W32(c.esi + 0x28u, c.ebx);  // 00240C68 mov [esi+0x28], ebx
    W32(c.esi + 0xCu, c.ebx);  // 00240C6B mov [esi+0x0C], ebx
    W32(c.esi + 0x1Cu, c.ebx);  // 00240C6E mov [esi+0x1C], ebx
    W32(c.esi + 0x2Cu, c.ebx);  // 00240C71 mov [esi+0x2C], ebx
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x2Eu)));  // 00240C74 mov al, byte ptr [ebp+0x2E]
    if (int8_t((c.eax & 0xFF)) == 0) goto loc_00240CCD;  // 00240C79 jbe 0x00240CCD
    c.eax = 0xFFFFFFA0u;  // 00240C7B mov eax, 0xFFFFFFA0
    c.eax = c.eax - c.ebp;  // 00240C80 sub eax, ebp
    c.edi = c.ebp + 0x60u;  // 00240C82 lea edi, [ebp+0x60]
    c.ebx = c.ebp + 0x38u;  // 00240C85 lea ebx, [ebp+0x38]
    W32(c.esp + 0x14u, c.eax);  // 00240C88 mov [esp+0x14], eax
    c.esp = c.esp;  // 00240C8C lea esp, [esp]
loc_00240C90:
    SetLow8(c.ecx, uint32_t(R8(c.edi - 0x8u)));  // 00240C90 mov cl, byte ptr [edi-0x08]
    c.eax = 0u;  // 00240C93 xor eax, eax
    if ((c.ecx & 0xFF) != 0xFFu) {  // 00240C98 jz 0x00240CA4
        c.edx = (c.ecx & 0xFF);  // 00240C9A movzx edx, cl
        c.edx = c.edx << 6u;  // 00240C9D shl edx, 0x06
        c.eax = c.edx + c.esi * 1 + 0x30u;  // 00240CA0 lea eax, [edx+esi*1+0x30]
    }
    c.edx = R32(c.ebx);  // 00240CA4 mov edx, [ebx]
    Push(c, c.eax);  // 00240CA6 push eax
    c.eax = uint32_t(R8(c.edi));  // 00240CA7 movzx eax, byte ptr [edi]
    c.eax = c.eax << 6u;  // 00240CAA shl eax, 0x06
    c.ecx = c.eax + c.esi * 1 + 0x30u;  // 00240CAD lea ecx, [eax+esi*1+0x30]
    Push(c, c.ecx);  // 00240CB1 push ecx
    Push(c, c.edx);  // 00240CB2 push edx
    CallAt(c, 0x0023DF00, 0x00240CB8);  // 00240CB3 call 0x0023DF00
    c.eax = R32(c.esp + 0x20u);  // 00240CB8 mov eax, [esp+0x20]
    c.ecx = uint32_t(R8(c.ebp + 0x2Eu));  // 00240CBC movzx ecx, byte ptr [ebp+0x2E]
    c.esp = c.esp + 0xCu;  // 00240CC0 add esp, 0x0C
    c.ebx = c.ebx + 0x4u;  // 00240CC3 add ebx, 0x04
    c.edi = c.edi + 1u;  // 00240CC6 inc edi
    c.eax = c.eax + c.edi;  // 00240CC7 add eax, edi
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_00240C90;  // 00240CCB jl 0x00240C90
loc_00240CCD:
    c.edi = Pop(c);  // 00240CCD pop edi
    c.esi = Pop(c);  // 00240CCE pop esi
    c.ebp = Pop(c);  // 00240CCF pop ebp
    c.ebx = Pop(c);  // 00240CD0 pop ebx
    return Ret(c);  // 00240CD1 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00240C00) { decomp::exact::DObj_CreateSkeleton(ctx); }

DECOMP_FUNC(00240D70) {
    ctx.eax = decomp::DObj_UpdateSkeleton(decomp::Arg(ctx, 0), int32_t(decomp::Arg(ctx, 1)));
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
// XModel_TransformBones (cdecl: model, bones, parent): the model's bones (the first level's count, 0x40 bytes each)
// moved under the parent's matrix, row by row in packed SSE: rotation rows (x * p0 + y * p1) + z * p2, the
// translation ((p3 + x * p0) + y * p1) + z * p2; the rows go through BoneMatrix_Load and BoneMatrix_Store
static void XModel_TransformBones(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00242540 push ebp
    c.ebp = c.esp;  // 00242541 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00242543 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xF8u;  // 00242546 sub esp, 0xF8
    c.edx = R32(c.ebp + 0x8u);  // 0024254C mov edx, [ebp+0x08]
    Push(c, c.esi);  // 0024254F push esi
    c.esi = R32(c.edx + 0x24u);  // 00242550 mov esi, [edx+0x24]
    c.ecx = c.edx + 0x24u;  // 00242553 lea ecx, [edx+0x24]
    c.eax = 0u;  // 00242556 xor eax, eax
    ua = c.esi;
    Push(c, c.edi);  // 0024255A push edi
    if (ua != 0) goto loc_0024256B;  // 0024255B jnz 0x0024256B
    c.ecx = c.ecx;  // 0024255D lea ecx, [ecx]
loc_00242560:
    c.esi = R32(c.ecx + 0x4u);  // 00242560 mov esi, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 00242563 add ecx, 0x04
    c.eax = c.eax + 1u;  // 00242566 inc eax
    if (c.esi == 0) goto loc_00242560;  // 00242569 jz 0x00242560
loc_0024256B:
    c.eax = R32(c.edx + c.eax * 4 + 0x24u);  // 0024256B mov eax, [edx+eax*4+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 0024256F mov ecx, [eax+0x08]
    c.edi = R32(c.ecx + 0x10u);  // 00242572 mov edi, [ecx+0x10]
    c.eax = R32(c.ebp + 0x10u);  // 00242575 mov eax, [ebp+0x10]
    c.ecx = c.esp + 0xC0u;  // 00242578 lea ecx, [esp+0xC0]
    CallAt(c, 0x0029C790, 0x00242584);  // 0024257F call 0x0029C790
    if (int32_t(c.edi) <= 0) goto loc_0024271B;  // 00242586 jle 0x0024271B
    c.esi = R32(c.ebp + 0xCu);  // 0024258C mov esi, [ebp+0x0C]
loc_00242590:
    c.eax = c.esi;  // 00242590 mov eax, esi
    c.ecx = c.esp + 0x80u;  // 00242592 lea ecx, [esp+0x80]
    CallAt(c, 0x0029C790, 0x0024259E);  // 00242599 call 0x0029C790
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0024259E movaps xmm0, [esp+0x80]
    c.xmm[1] = c.xmm[0];  // 002425A6 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002425A9 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[1];  // 002425AD movaps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0xE0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002425B0 movaps xmm1, [esp+0xE0]
    c.xmm[3] = c.xmm[1];  // 002425B8 movaps xmm3, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002425BB mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 002425BE movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 002425C1 shufps xmm2, xmm0, 0x55
    c.xmm[4] = c.xmm[2];  // 002425C5 movaps xmm4, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002425C8 movaps xmm2, [esp+0xD0]
    c.xmm[5] = c.xmm[2];  // 002425D0 movaps xmm5, xmm2
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 002425D3 mulps xmm5, xmm4
    c.xmm[4] = c.xmm[0];  // 002425D6 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 002425D9 shufps xmm4, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002425DD movaps xmm0, [esp+0xC0]
    c.xmm[6] = c.xmm[0];  // 002425E5 movaps xmm6, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 002425E8 mulps xmm6, xmm4
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a + b; } }  // 002425EB addps xmm6, xmm5
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a + b; } }  // 002425EE addps xmm6, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002425F1 movaps xmm3, [esp+0x90]
    c.xmm[4] = c.xmm[3];  // 002425F9 movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 002425FC shufps xmm4, xmm3, 0xAA
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[6]; }  // 00242600 movaps [esp+0x30], xmm6
    c.edx = R32(c.esp + 0x30u);  // 00242605 mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 00242609 mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 0024260D mov ecx, [esp+0x38]
    c.xmm[5] = c.xmm[1];  // 00242611 movaps xmm5, xmm1
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 00242614 mulps xmm5, xmm4
    c.xmm[4] = c.xmm[3];  // 00242617 movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 0024261A shufps xmm4, xmm3, 0x55
    c.xmm[6] = c.xmm[2];  // 0024261E movaps xmm6, xmm2
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 00242621 mulps xmm6, xmm4
    c.xmm[4] = c.xmm[3];  // 00242624 movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 00242627 shufps xmm4, xmm3, 0x00
    c.xmm[3] = c.xmm[0];  // 0024262B movaps xmm3, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0024262E mulps xmm3, xmm4
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 00242631 addps xmm3, xmm6
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 00242634 addps xmm3, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 00242637 movaps [esp+0x20], xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0024263C movaps xmm3, [esp+0xA0]
    c.xmm[4] = c.xmm[3];  // 00242644 movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 00242647 shufps xmm4, xmm3, 0xAA
    c.xmm[5] = c.xmm[1];  // 0024264B movaps xmm5, xmm1
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 0024264E mulps xmm5, xmm4
    c.xmm[4] = c.xmm[3];  // 00242651 movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 00242654 shufps xmm4, xmm3, 0x55
    c.xmm[6] = c.xmm[2];  // 00242658 movaps xmm6, xmm2
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 0024265B mulps xmm6, xmm4
    c.xmm[4] = c.xmm[3];  // 0024265E movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 00242661 shufps xmm4, xmm3, 0x00
    W32(c.esp + 0x40u, c.edx);  // 00242665 mov [esp+0x40], edx
    c.edx = R32(c.esp + 0x3Cu);  // 00242669 mov edx, [esp+0x3C]
    W32(c.esp + 0x44u, c.eax);  // 0024266D mov [esp+0x44], eax
    c.eax = R32(c.esp + 0x20u);  // 00242671 mov eax, [esp+0x20]
    W32(c.esp + 0x48u, c.ecx);  // 00242675 mov [esp+0x48], ecx
    c.ecx = R32(c.esp + 0x24u);  // 00242679 mov ecx, [esp+0x24]
    c.xmm[3] = c.xmm[0];  // 0024267D movaps xmm3, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00242680 mulps xmm3, xmm4
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 00242683 addps xmm3, xmm6
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 00242686 addps xmm3, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 00242689 movaps [esp+0x10], xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0024268E movaps xmm3, [esp+0xB0]
    W32(c.esp + 0x4Cu, c.edx);  // 00242696 mov [esp+0x4C], edx
    c.edx = R32(c.esp + 0x28u);  // 0024269A mov edx, [esp+0x28]
    W32(c.esp + 0x50u, c.eax);  // 0024269E mov [esp+0x50], eax
    c.eax = R32(c.esp + 0x2Cu);  // 002426A2 mov eax, [esp+0x2C]
    W32(c.esp + 0x54u, c.ecx);  // 002426A6 mov [esp+0x54], ecx
    c.ecx = R32(c.esp + 0x10u);  // 002426AA mov ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.edx);  // 002426AE mov [esp+0x58], edx
    c.edx = R32(c.esp + 0x14u);  // 002426B2 mov edx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.eax);  // 002426B6 mov [esp+0x5C], eax
    c.eax = R32(c.esp + 0x18u);  // 002426BA mov eax, [esp+0x18]
    W32(c.esp + 0x60u, c.ecx);  // 002426BE mov [esp+0x60], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 002426C2 mov ecx, [esp+0x1C]
    W32(c.esp + 0x64u, c.edx);  // 002426C6 mov [esp+0x64], edx
    W32(c.esp + 0x68u, c.eax);  // 002426CA mov [esp+0x68], eax
    W32(c.esp + 0x6Cu, c.ecx);  // 002426CE mov [esp+0x6C], ecx
    c.xmm[4] = c.xmm[3];  // 002426D2 movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 002426D5 shufps xmm4, xmm3, 0xAA
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002426D9 mulps xmm1, xmm4
    c.xmm[4] = c.xmm[3];  // 002426DC movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002426DF shufps xmm4, xmm3, 0x55
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002426E3 mulps xmm2, xmm4
    c.xmm[4] = c.xmm[3];  // 002426E6 movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 002426E9 shufps xmm4, xmm3, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0xF0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002426ED movaps xmm3, [esp+0xF0]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002426F5 mulps xmm0, xmm4
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 002426F8 addps xmm3, xmm0
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 002426FB addps xmm3, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 002426FE addps xmm3, xmm1
    c.ecx = c.esp + 0x40u;  // 00242701 lea ecx, [esp+0x40]
    c.eax = c.esi;  // 00242705 mov eax, esi
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 00242707 movaps [esp+0x70], xmm3
    CallAt(c, 0x0029C9E0, 0x00242711);  // 0024270C call 0x0029C9E0
    c.esi = c.esi + 0x40u;  // 00242711 add esi, 0x40
    c.edi = c.edi - 1u;  // 00242714 dec edi
    if (c.edi != 0) goto loc_00242590;  // 00242715 jnz 0x00242590
loc_0024271B:
    c.edi = Pop(c);  // 0024271B pop edi
    c.esi = Pop(c);  // 0024271C pop esi
    c.esp = c.ebp;  // 0024271D mov esp, ebp
    c.ebp = Pop(c);  // 0024271F pop ebp
    return Ret(c);  // 00242720 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00242540) { decomp::exact::XModel_TransformBones(ctx); }

DECOMP_FUNC(0023DB60) {
    using decomp::Arg;
    ctx.eax = decomp::XModel_CalcBoneChildren(Arg(ctx, 0), Arg(ctx, 1), int32_t(Arg(ctx, 2)), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
// XModel_CalcSkeleton (cdecl: model, matrices, attach): every bone's matrix (0x40 bytes each) from its base pose under
// its parent's matrix (PoseUnderParent); root bones (parent < 0) under the attach matrix, or without one their pose
// alone (the game runs an empty constructor over three rows first). Returns the bone count. esp the function's
// entry esp
static void XModel_CalcSkeleton(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0023DF00 push ebp
    c.ebp = c.esp;  // 0023DF01 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0023DF03 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x254u;  // 0023DF06 sub esp, 0x254
    c.edx = R32(c.ebp + 0x8u);  // 0023DF0C mov edx, [ebp+0x08]
    Push(c, c.ebx);  // 0023DF0F push ebx
    Push(c, c.esi);  // 0023DF10 push esi
    c.esi = R32(c.edx + 0x24u);  // 0023DF11 mov esi, [edx+0x24]
    c.ecx = c.edx + 0x24u;  // 0023DF14 lea ecx, [edx+0x24]
    c.eax = 0u;  // 0023DF17 xor eax, eax
    ua = c.esi;
    Push(c, c.edi);  // 0023DF1B push edi
    if (ua != 0) goto loc_0023DF2B;  // 0023DF1C jnz 0x0023DF2B
    c.edi = c.edi;  // 0023DF1E mov edi, edi
loc_0023DF20:
    c.esi = R32(c.ecx + 0x4u);  // 0023DF20 mov esi, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 0023DF23 add ecx, 0x04
    c.eax = c.eax + 1u;  // 0023DF26 inc eax
    if (c.esi == 0) goto loc_0023DF20;  // 0023DF29 jz 0x0023DF20
loc_0023DF2B:
    c.eax = R32(c.edx + c.eax * 4 + 0x24u);  // 0023DF2B mov eax, [edx+eax*4+0x24]
    c.esi = R32(c.eax + 0x8u);  // 0023DF2F mov esi, [eax+0x08]
    c.eax = R32(c.esi + 0x10u);  // 0023DF32 mov eax, [esi+0x10]
    c.edi = 0u;  // 0023DF35 xor edi, edi
    ua = c.eax;
    W32(c.esp + 0x5Cu, c.esi);  // 0023DF39 mov [esp+0x5C], esi
    W32(c.esp + 0x34u, c.eax);  // 0023DF3D mov [esp+0x34], eax
    W32(c.esp + 0x18u, c.edi);  // 0023DF41 mov [esp+0x18], edi
    if (int32_t(ua) <= 0) goto loc_0023E502;  // 0023DF45 jle 0x0023E502
    c.ebx = R32(c.ebp + 0xCu);  // 0023DF4B mov ebx, [ebp+0x0C]
    W32(c.esp + 0x14u, c.ebx);  // 0023DF4E mov [esp+0x14], ebx
loc_0023DF52:
    ua = c.edi; ub = R32(c.esi + 0x10u);
    c.eax = c.edi;  // 0023DF55 mov eax, edi
    if (ua >= ub) {  // 0023DF57 jb 0x0023DF5B
        c.eax = 0u;  // 0023DF59 xor eax, eax
    }
    c.edx = R32(c.esi + 0x14u);  // 0023DF5B mov edx, [esi+0x14]
    c.ecx = c.eax + c.eax * 2;  // 0023DF5E lea ecx, [eax+eax*2]
    c.eax = R32(c.edx + c.ecx * 4 + 0x8u);  // 0023DF61 mov eax, [edx+ecx*4+0x08]
    if (int32_t(c.eax) >= 0) {  // 0023DF67 jl 0x0023E1AB
        c.edx = R32(c.ebp + 0xCu);  // 0023DF6D mov edx, [ebp+0x0C]
        c.eax = c.eax << 6u;  // 0023DF70 shl eax, 0x06
        c.eax = c.eax + c.edx;  // 0023DF73 add eax, edx
        c.ecx = c.esp + 0x1E0u;  // 0023DF75 lea ecx, [esp+0x1E0]
        CallAt(c, 0x0029C790, 0x0023DF81);  // 0023DF7C call 0x0029C790
        ua = c.edi; ub = R32(c.esi);
        c.eax = c.edi;  // 0023DF83 mov eax, edi
        if (ua >= ub) {  // 0023DF85 jb 0x0023DF89
            c.eax = 0u;  // 0023DF87 xor eax, eax
        }
        c.ecx = R32(c.esi + 0x4u);  // 0023DF89 mov ecx, [esi+0x04]
        { uint32_t ea = (uint32_t)(c.esp + 0x200u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0023DF8C movaps xmm0, [esp+0x200]
        c.eax = c.eax + c.eax * 2;  // 0023DF94 lea eax, [eax+eax*2]
        c.eax = c.eax << 4u;  // 0023DF97 shl eax, 0x04
        c.eax = c.eax + c.ecx;  // 0023DF9A add eax, ecx
        c.ecx = c.eax;  // 0023DF9C mov ecx, eax
        c.edx = R32(c.ecx);  // 0023DF9E mov edx, [ecx]
        W32(c.esp + 0x1Cu, c.edx);  // 0023DFA0 mov [esp+0x1C], edx
        c.edx = R32(c.ecx + 0x4u);  // 0023DFA4 mov edx, [ecx+0x04]
        c.ecx = R32(c.ecx + 0x8u);  // 0023DFA7 mov ecx, [ecx+0x08]
        W32(c.esp + 0x24u, c.ecx);  // 0023DFAA mov [esp+0x24], ecx
        LoadSS(c, 1, R32(c.esp + 0x24u));  // 0023DFAE movss xmm1, dword ptr [esp+0x24]
        W32(c.esp + 0x20u, c.edx);  // 0023DFB4 mov [esp+0x20], edx
        { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0023DFB8 shufps xmm1, xmm1, 0x00
        c.edx = c.eax + 0xCu;  // 0023DFBC lea edx, [eax+0x0C]
        c.ecx = R32(c.edx);  // 0023DFBF mov ecx, [edx]
        W32(c.esp + 0x44u, c.ecx);  // 0023DFC1 mov [esp+0x44], ecx
        c.ecx = R32(c.edx + 0x4u);  // 0023DFC5 mov ecx, [edx+0x04]
        c.edx = R32(c.edx + 0x8u);  // 0023DFC8 mov edx, [edx+0x08]
        c.xmm[2] = c.xmm[0];  // 0023DFCB movaps xmm2, xmm0
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0023DFCE mulps xmm2, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x1F0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0023DFD1 movaps xmm1, [esp+0x1F0]
        c.xmm[4] = c.xmm[2];  // 0023DFD9 movaps xmm4, xmm2
        LoadSS(c, 2, R32(c.esp + 0x20u));  // 0023DFDC movss xmm2, dword ptr [esp+0x20]
        { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0023DFE2 shufps xmm2, xmm2, 0x00
        c.xmm[3] = c.xmm[1];  // 0023DFE6 movaps xmm3, xmm1
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0023DFE9 mulps xmm3, xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0x1E0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0023DFEC movaps xmm2, [esp+0x1E0]
        c.xmm[5] = c.xmm[3];  // 0023DFF4 movaps xmm5, xmm3
        LoadSS(c, 3, R32(c.esp + 0x1Cu));  // 0023DFF7 movss xmm3, dword ptr [esp+0x1C]
        { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0023DFFD shufps xmm3, xmm3, 0x00
        W32(c.esp + 0x48u, c.ecx);  // 0023E001 mov [esp+0x48], ecx
        W32(c.esp + 0x4Cu, c.edx);  // 0023E005 mov [esp+0x4C], edx
        c.xmm[6] = c.xmm[2];  // 0023E009 movaps xmm6, xmm2
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 0023E00C mulps xmm6, xmm3
        LoadSS(c, 3, R32(c.esp + 0x4Cu));  // 0023E00F movss xmm3, dword ptr [esp+0x4C]
        { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a + b; } }  // 0023E015 addps xmm6, xmm5
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a + b; } }  // 0023E018 addps xmm6, xmm4
        { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0023E01B shufps xmm3, xmm3, 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0xC0u); kernel::G<X86Xmm>(ea) = c.xmm[6]; }  // 0023E01F movaps [esp+0xC0], xmm6
        c.ecx = c.eax + 0x18u;  // 0023E027 lea ecx, [eax+0x18]
        c.edx = R32(c.ecx);  // 0023E02A mov edx, [ecx]
        W32(c.esp + 0x28u, c.edx);  // 0023E02C mov [esp+0x28], edx
        c.edx = R32(c.ecx + 0x4u);  // 0023E030 mov edx, [ecx+0x04]
        c.ecx = R32(c.ecx + 0x8u);  // 0023E033 mov ecx, [ecx+0x08]
        c.xmm[4] = c.xmm[0];  // 0023E036 movaps xmm4, xmm0
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 0023E039 mulps xmm4, xmm3
        LoadSS(c, 3, R32(c.esp + 0x48u));  // 0023E03C movss xmm3, dword ptr [esp+0x48]
        { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0023E042 shufps xmm3, xmm3, 0x00
        c.xmm[5] = c.xmm[1];  // 0023E046 movaps xmm5, xmm1
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 0023E049 mulps xmm5, xmm3
        LoadSS(c, 3, R32(c.esp + 0x44u));  // 0023E04C movss xmm3, dword ptr [esp+0x44]
        { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0023E052 shufps xmm3, xmm3, 0x00
        c.xmm[6] = c.xmm[2];  // 0023E056 movaps xmm6, xmm2
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 0023E059 mulps xmm6, xmm3
        { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a + b; } }  // 0023E05C addps xmm6, xmm5
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a + b; } }  // 0023E05F addps xmm6, xmm4
        W32(c.esp + 0x30u, c.ecx);  // 0023E062 mov [esp+0x30], ecx
        LoadSS(c, 3, R32(c.esp + 0x30u));  // 0023E066 movss xmm3, dword ptr [esp+0x30]
        c.ecx = R32(c.esp + 0xC4u);  // 0023E06C mov ecx, [esp+0xC4]
        { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0023E073 shufps xmm3, xmm3, 0x00
        W32(c.esp + 0x2Cu, c.edx);  // 0023E077 mov [esp+0x2C], edx
        c.edx = R32(c.esp + 0xC0u);  // 0023E07B mov edx, [esp+0xC0]
        c.xmm[4] = c.xmm[0];  // 0023E082 movaps xmm4, xmm0
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 0023E085 mulps xmm4, xmm3
        LoadSS(c, 3, R32(c.esp + 0x2Cu));  // 0023E088 movss xmm3, dword ptr [esp+0x2C]
        { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0023E08E shufps xmm3, xmm3, 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0xB0u); kernel::G<X86Xmm>(ea) = c.xmm[6]; }  // 0023E092 movaps [esp+0xB0], xmm6
        c.xmm[5] = c.xmm[1];  // 0023E09A movaps xmm5, xmm1
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 0023E09D mulps xmm5, xmm3
        LoadSS(c, 3, R32(c.esp + 0x28u));  // 0023E0A0 movss xmm3, dword ptr [esp+0x28]
        { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0023E0A6 shufps xmm3, xmm3, 0x00
        c.xmm[6] = c.xmm[2];  // 0023E0AA movaps xmm6, xmm2
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 0023E0AD mulps xmm6, xmm3
        W32(c.esp + 0x120u, c.edx);  // 0023E0B0 mov [esp+0x120], edx
        c.edx = R32(c.esp + 0xC8u);  // 0023E0B7 mov edx, [esp+0xC8]
        { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a + b; } }  // 0023E0BE addps xmm6, xmm5
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a + b; } }  // 0023E0C1 addps xmm6, xmm4
        { uint32_t ea = (uint32_t)(c.esp + 0xD0u); kernel::G<X86Xmm>(ea) = c.xmm[6]; }  // 0023E0C4 movaps [esp+0xD0], xmm6
        W32(c.esp + 0x124u, c.ecx);  // 0023E0CC mov [esp+0x124], ecx
        W32(c.esp + 0x128u, c.edx);  // 0023E0D3 mov [esp+0x128], edx
        c.ecx = R32(c.esp + 0xCCu);  // 0023E0DA mov ecx, [esp+0xCC]
        LoadSS(c, 3, R32(c.eax + 0x2Cu));  // 0023E0E1 movss xmm3, dword ptr [eax+0x2C]
        c.edx = R32(c.esp + 0xB0u);  // 0023E0E6 mov edx, [esp+0xB0]
        W32(c.esp + 0x12Cu, c.ecx);  // 0023E0ED mov [esp+0x12C], ecx
        c.ecx = R32(c.esp + 0xB4u);  // 0023E0F4 mov ecx, [esp+0xB4]
        W32(c.esp + 0x134u, c.ecx);  // 0023E0FB mov [esp+0x134], ecx
        c.ecx = R32(c.esp + 0xBCu);  // 0023E102 mov ecx, [esp+0xBC]
        { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0023E109 shufps xmm3, xmm3, 0x00
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0023E10D mulps xmm0, xmm3
        c.xmm[3] = c.xmm[0];  // 0023E110 movaps xmm3, xmm0
        LoadSS(c, 0, R32(c.eax + 0x28u));  // 0023E113 movss xmm0, dword ptr [eax+0x28]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0023E118 shufps xmm0, xmm0, 0x00
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0023E11C mulps xmm1, xmm0
        LoadSS(c, 0, R32(c.eax + 0x24u));  // 0023E11F movss xmm0, dword ptr [eax+0x24]
        W32(c.esp + 0x130u, c.edx);  // 0023E124 mov [esp+0x130], edx
        c.edx = R32(c.esp + 0xB8u);  // 0023E12B mov edx, [esp+0xB8]
        W32(c.esp + 0x13Cu, c.ecx);  // 0023E132 mov [esp+0x13C], ecx
        c.ecx = R32(c.esp + 0xD4u);  // 0023E139 mov ecx, [esp+0xD4]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0023E140 shufps xmm0, xmm0, 0x00
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0023E144 mulps xmm2, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x210u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0023E147 movaps xmm0, [esp+0x210]
        W32(c.esp + 0x138u, c.edx);  // 0023E14F mov [esp+0x138], edx
        c.edx = R32(c.esp + 0xD0u);  // 0023E156 mov edx, [esp+0xD0]
        W32(c.esp + 0x144u, c.ecx);  // 0023E15D mov [esp+0x144], ecx
        c.ecx = R32(c.esp + 0xDCu);  // 0023E164 mov ecx, [esp+0xDC]
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0023E16B addps xmm0, xmm2
        W32(c.esp + 0x140u, c.edx);  // 0023E16E mov [esp+0x140], edx
        c.edx = R32(c.esp + 0xD8u);  // 0023E175 mov edx, [esp+0xD8]
        W32(c.esp + 0x14Cu, c.ecx);  // 0023E17C mov [esp+0x14C], ecx
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0023E183 addps xmm0, xmm1
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0023E186 addps xmm0, xmm3
        c.ecx = c.esp + 0x120u;  // 0023E189 lea ecx, [esp+0x120]
        c.eax = c.ebx;  // 0023E190 mov eax, ebx
        W32(c.esp + 0x148u, c.edx);  // 0023E192 mov [esp+0x148], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x150u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0023E199 movaps [esp+0x150], xmm0
        CallAt(c, 0x0029C9E0, 0x0023E1A6);  // 0023E1A1 call 0x0029C9E0
        goto loc_0023E4EA;  // 0023E1A6 jmp 0x0023E4EA
    }
    c.eax = R32(c.ebp + 0x10u);  // 0023E1AB mov eax, [ebp+0x10]
    if (c.eax != 0) {  // 0023E1B0 jz 0x0023E3EC
        c.ecx = c.esp + 0x220u;  // 0023E1B6 lea ecx, [esp+0x220]
        CallAt(c, 0x0029C790, 0x0023E1C2);  // 0023E1BD call 0x0029C790
        ua = c.edi; ub = R32(c.esi);
        c.eax = c.edi;  // 0023E1C4 mov eax, edi
        if (ua >= ub) {  // 0023E1C6 jb 0x0023E1CA
            c.eax = 0u;  // 0023E1C8 xor eax, eax
        }
        c.ecx = R32(c.esi + 0x4u);  // 0023E1CA mov ecx, [esi+0x04]
        { uint32_t ea = (uint32_t)(c.esp + 0x240u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0023E1CD movaps xmm0, [esp+0x240]
        c.eax = c.eax + c.eax * 2;  // 0023E1D5 lea eax, [eax+eax*2]
        c.eax = c.eax << 4u;  // 0023E1D8 shl eax, 0x04
        c.eax = c.eax + c.ecx;  // 0023E1DB add eax, ecx
        c.edx = c.eax;  // 0023E1DD mov edx, eax
        c.ecx = R32(c.edx);  // 0023E1DF mov ecx, [edx]
        W32(c.esp + 0x38u, c.ecx);  // 0023E1E1 mov [esp+0x38], ecx
        c.ecx = R32(c.edx + 0x4u);  // 0023E1E5 mov ecx, [edx+0x04]
        c.edx = R32(c.edx + 0x8u);  // 0023E1E8 mov edx, [edx+0x08]
        W32(c.esp + 0x40u, c.edx);  // 0023E1EB mov [esp+0x40], edx
        LoadSS(c, 1, R32(c.esp + 0x40u));  // 0023E1EF movss xmm1, dword ptr [esp+0x40]
        W32(c.esp + 0x3Cu, c.ecx);  // 0023E1F5 mov [esp+0x3C], ecx
        { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0023E1F9 shufps xmm1, xmm1, 0x00
        c.ecx = c.eax + 0xCu;  // 0023E1FD lea ecx, [eax+0x0C]
        c.edx = R32(c.ecx);  // 0023E200 mov edx, [ecx]
        W32(c.esp + 0x50u, c.edx);  // 0023E202 mov [esp+0x50], edx
        c.edx = R32(c.ecx + 0x4u);  // 0023E206 mov edx, [ecx+0x04]
        c.ecx = R32(c.ecx + 0x8u);  // 0023E209 mov ecx, [ecx+0x08]
        c.xmm[2] = c.xmm[0];  // 0023E20C movaps xmm2, xmm0
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0023E20F mulps xmm2, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x230u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0023E212 movaps xmm1, [esp+0x230]
        c.xmm[4] = c.xmm[2];  // 0023E21A movaps xmm4, xmm2
        LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 0023E21D movss xmm2, dword ptr [esp+0x3C]
        { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0023E223 shufps xmm2, xmm2, 0x00
        c.xmm[3] = c.xmm[1];  // 0023E227 movaps xmm3, xmm1
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0023E22A mulps xmm3, xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0x220u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0023E22D movaps xmm2, [esp+0x220]
        c.xmm[5] = c.xmm[3];  // 0023E235 movaps xmm5, xmm3
        LoadSS(c, 3, R32(c.esp + 0x38u));  // 0023E238 movss xmm3, dword ptr [esp+0x38]
        { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0023E23E shufps xmm3, xmm3, 0x00
        W32(c.esp + 0x54u, c.edx);  // 0023E242 mov [esp+0x54], edx
        W32(c.esp + 0x58u, c.ecx);  // 0023E246 mov [esp+0x58], ecx
        c.xmm[6] = c.xmm[2];  // 0023E24A movaps xmm6, xmm2
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 0023E24D mulps xmm6, xmm3
        LoadSS(c, 3, R32(c.esp + 0x58u));  // 0023E250 movss xmm3, dword ptr [esp+0x58]
        { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a + b; } }  // 0023E256 addps xmm6, xmm5
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a + b; } }  // 0023E259 addps xmm6, xmm4
        { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0023E25C shufps xmm3, xmm3, 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0xA0u); kernel::G<X86Xmm>(ea) = c.xmm[6]; }  // 0023E260 movaps [esp+0xA0], xmm6
        c.edx = c.eax + 0x18u;  // 0023E268 lea edx, [eax+0x18]
        c.ecx = R32(c.edx);  // 0023E26B mov ecx, [edx]
        W32(c.esp + 0x60u, c.ecx);  // 0023E26D mov [esp+0x60], ecx
        c.ecx = R32(c.edx + 0x4u);  // 0023E271 mov ecx, [edx+0x04]
        c.edx = R32(c.edx + 0x8u);  // 0023E274 mov edx, [edx+0x08]
        c.xmm[4] = c.xmm[0];  // 0023E277 movaps xmm4, xmm0
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 0023E27A mulps xmm4, xmm3
        LoadSS(c, 3, R32(c.esp + 0x54u));  // 0023E27D movss xmm3, dword ptr [esp+0x54]
        { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0023E283 shufps xmm3, xmm3, 0x00
        c.xmm[5] = c.xmm[1];  // 0023E287 movaps xmm5, xmm1
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 0023E28A mulps xmm5, xmm3
        LoadSS(c, 3, R32(c.esp + 0x50u));  // 0023E28D movss xmm3, dword ptr [esp+0x50]
        { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0023E293 shufps xmm3, xmm3, 0x00
        c.xmm[6] = c.xmm[2];  // 0023E297 movaps xmm6, xmm2
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 0023E29A mulps xmm6, xmm3
        { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a + b; } }  // 0023E29D addps xmm6, xmm5
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a + b; } }  // 0023E2A0 addps xmm6, xmm4
        W32(c.esp + 0x68u, c.edx);  // 0023E2A3 mov [esp+0x68], edx
        LoadSS(c, 3, R32(c.esp + 0x68u));  // 0023E2A7 movss xmm3, dword ptr [esp+0x68]
        c.edx = R32(c.esp + 0xA4u);  // 0023E2AD mov edx, [esp+0xA4]
        { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0023E2B4 shufps xmm3, xmm3, 0x00
        W32(c.esp + 0x64u, c.ecx);  // 0023E2B8 mov [esp+0x64], ecx
        c.ecx = R32(c.esp + 0xA0u);  // 0023E2BC mov ecx, [esp+0xA0]
        c.xmm[4] = c.xmm[0];  // 0023E2C3 movaps xmm4, xmm0
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 0023E2C6 mulps xmm4, xmm3
        LoadSS(c, 3, R32(c.esp + 0x64u));  // 0023E2C9 movss xmm3, dword ptr [esp+0x64]
        { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0023E2CF shufps xmm3, xmm3, 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0x90u); kernel::G<X86Xmm>(ea) = c.xmm[6]; }  // 0023E2D3 movaps [esp+0x90], xmm6
        c.xmm[5] = c.xmm[1];  // 0023E2DB movaps xmm5, xmm1
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 0023E2DE mulps xmm5, xmm3
        LoadSS(c, 3, R32(c.esp + 0x60u));  // 0023E2E1 movss xmm3, dword ptr [esp+0x60]
        { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0023E2E7 shufps xmm3, xmm3, 0x00
        c.xmm[6] = c.xmm[2];  // 0023E2EB movaps xmm6, xmm2
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 0023E2EE mulps xmm6, xmm3
        W32(c.esp + 0x160u, c.ecx);  // 0023E2F1 mov [esp+0x160], ecx
        c.ecx = R32(c.esp + 0xA8u);  // 0023E2F8 mov ecx, [esp+0xA8]
        { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a + b; } }  // 0023E2FF addps xmm6, xmm5
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a + b; } }  // 0023E302 addps xmm6, xmm4
        { uint32_t ea = (uint32_t)(c.esp + 0xE0u); kernel::G<X86Xmm>(ea) = c.xmm[6]; }  // 0023E305 movaps [esp+0xE0], xmm6
        W32(c.esp + 0x164u, c.edx);  // 0023E30D mov [esp+0x164], edx
        W32(c.esp + 0x168u, c.ecx);  // 0023E314 mov [esp+0x168], ecx
        LoadSS(c, 3, R32(c.eax + 0x2Cu));  // 0023E31B movss xmm3, dword ptr [eax+0x2C]
        c.edx = R32(c.esp + 0xACu);  // 0023E320 mov edx, [esp+0xAC]
        c.ecx = R32(c.esp + 0x90u);  // 0023E327 mov ecx, [esp+0x90]
        W32(c.esp + 0x16Cu, c.edx);  // 0023E32E mov [esp+0x16C], edx
        c.edx = R32(c.esp + 0x94u);  // 0023E335 mov edx, [esp+0x94]
        W32(c.esp + 0x170u, c.ecx);  // 0023E33C mov [esp+0x170], ecx
        c.ecx = R32(c.esp + 0x98u);  // 0023E343 mov ecx, [esp+0x98]
        { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0023E34A shufps xmm3, xmm3, 0x00
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0023E34E mulps xmm0, xmm3
        c.xmm[3] = c.xmm[0];  // 0023E351 movaps xmm3, xmm0
        LoadSS(c, 0, R32(c.eax + 0x28u));  // 0023E354 movss xmm0, dword ptr [eax+0x28]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0023E359 shufps xmm0, xmm0, 0x00
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0023E35D mulps xmm1, xmm0
        LoadSS(c, 0, R32(c.eax + 0x24u));  // 0023E360 movss xmm0, dword ptr [eax+0x24]
        W32(c.esp + 0x174u, c.edx);  // 0023E365 mov [esp+0x174], edx
        c.edx = R32(c.esp + 0x9Cu);  // 0023E36C mov edx, [esp+0x9C]
        W32(c.esp + 0x178u, c.ecx);  // 0023E373 mov [esp+0x178], ecx
        c.ecx = R32(c.esp + 0xE0u);  // 0023E37A mov ecx, [esp+0xE0]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0023E381 shufps xmm0, xmm0, 0x00
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0023E385 mulps xmm2, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x250u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0023E388 movaps xmm0, [esp+0x250]
        W32(c.esp + 0x17Cu, c.edx);  // 0023E390 mov [esp+0x17C], edx
        c.edx = R32(c.esp + 0xE4u);  // 0023E397 mov edx, [esp+0xE4]
        W32(c.esp + 0x180u, c.ecx);  // 0023E39E mov [esp+0x180], ecx
        c.ecx = R32(c.esp + 0xE8u);  // 0023E3A5 mov ecx, [esp+0xE8]
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0023E3AC addps xmm0, xmm2
        W32(c.esp + 0x184u, c.edx);  // 0023E3AF mov [esp+0x184], edx
        c.edx = R32(c.esp + 0xECu);  // 0023E3B6 mov edx, [esp+0xEC]
        W32(c.esp + 0x188u, c.ecx);  // 0023E3BD mov [esp+0x188], ecx
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0023E3C4 addps xmm0, xmm1
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0023E3C7 addps xmm0, xmm3
        c.ecx = c.esp + 0x160u;  // 0023E3CA lea ecx, [esp+0x160]
        c.eax = c.ebx;  // 0023E3D1 mov eax, ebx
        W32(c.esp + 0x18Cu, c.edx);  // 0023E3D3 mov [esp+0x18C], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x190u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0023E3DA movaps [esp+0x190], xmm0
        CallAt(c, 0x0029C9E0, 0x0023E3E7);  // 0023E3E2 call 0x0029C9E0
        goto loc_0023E4EA;  // 0023E3E7 jmp 0x0023E4EA
    }
    ua = c.edi; ub = R32(c.esi);
    c.ebx = c.edi;  // 0023E3EE mov ebx, edi
    if (ua >= ub) {  // 0023E3F0 jb 0x0023E3F4
        c.ebx = 0u;  // 0023E3F2 xor ebx, ebx
    }
    c.eax = R32(c.esi + 0x4u);  // 0023E3F4 mov eax, [esi+0x04]
    Push(c, 0x1B920u);  // 0023E3F7 push 0x1B920
    c.ebx = c.ebx + c.ebx * 2;  // 0023E3FC lea ebx, [ebx+ebx*2]
    Push(c, 0x3u);  // 0023E3FF push 0x03
    c.ebx = c.ebx << 4u;  // 0023E401 shl ebx, 0x04
    c.ebx = c.ebx + c.eax;  // 0023E404 add ebx, eax
    Push(c, 0x10u);  // 0023E406 push 0x10
    c.eax = c.esp + 0x1ACu;  // 0023E408 lea eax, [esp+0x1AC]
    c.ecx = 0x9u;  // 0023E40F mov ecx, 0x09
    c.esi = c.ebx;  // 0023E414 mov esi, ebx
    c.edi = c.esp + 0x108u;  // 0023E416 lea edi, [esp+0x108]
    Push(c, c.eax);  // 0023E41D push eax
    x86_rep_movs(c, kernel::g_base, 4);  // 0023E41E rep movsd
    CallAt(c, 0x00011240, 0x0023E425);  // 0023E420 call 0x00011240
    c.ecx = R32(c.esp + 0xFCu);  // 0023E425 mov ecx, [esp+0xFC]
    c.edx = R32(c.esp + 0x100u);  // 0023E42C mov edx, [esp+0x100]
    c.eax = R32(c.esp + 0x104u);  // 0023E433 mov eax, [esp+0x104]
    W32(c.esp + 0x84u, c.ecx);  // 0023E43A mov [esp+0x84], ecx
    c.ecx = R32(c.esp + 0x108u);  // 0023E441 mov ecx, [esp+0x108]
    W32(c.esp + 0x88u, c.edx);  // 0023E448 mov [esp+0x88], edx
    c.edx = R32(c.esp + 0x10Cu);  // 0023E44F mov edx, [esp+0x10C]
    W32(c.esp + 0x78u, c.ecx);  // 0023E456 mov [esp+0x78], ecx
    c.ecx = R32(c.esp + 0x114u);  // 0023E45A mov ecx, [esp+0x114]
    W32(c.esp + 0x8Cu, c.eax);  // 0023E461 mov [esp+0x8C], eax
    c.eax = R32(c.esp + 0x110u);  // 0023E468 mov eax, [esp+0x110]
    W32(c.esp + 0x7Cu, c.edx);  // 0023E46F mov [esp+0x7C], edx
    c.edx = R32(c.esp + 0x118u);  // 0023E473 mov edx, [esp+0x118]
    W32(c.esp + 0x6Cu, c.ecx);  // 0023E47A mov [esp+0x6C], ecx
    W32(c.esp + 0x80u, c.eax);  // 0023E47E mov [esp+0x80], eax
    c.eax = R32(c.esp + 0x11Cu);  // 0023E485 mov eax, [esp+0x11C]
    W32(c.esp + 0x70u, c.edx);  // 0023E48C mov [esp+0x70], edx
    c.ecx = c.esp + 0x84u;  // 0023E490 lea ecx, [esp+0x84]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0023E497 movups xmm0, [ecx]
    { uint32_t ea = (uint32_t)(c.esp + 0x1A0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0023E49A movaps [esp+0x1A0], xmm0
    W32(c.esp + 0x74u, c.eax);  // 0023E4A2 mov [esp+0x74], eax
    c.edx = c.esp + 0x78u;  // 0023E4A6 lea edx, [esp+0x78]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0023E4AA movups xmm0, [edx]
    { uint32_t ea = (uint32_t)(c.esp + 0x1B0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0023E4AD movaps [esp+0x1B0], xmm0
    c.eax = c.esp + 0x6Cu;  // 0023E4B5 lea eax, [esp+0x6C]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0023E4B9 movups xmm0, [eax]
    c.eax = R32(c.esp + 0x14u);  // 0023E4BC mov eax, [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x1C0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0023E4C0 movaps [esp+0x1C0], xmm0
    { uint32_t ea = (uint32_t)(c.ebx + 0x24u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0023E4C8 movups xmm0, [ebx+0x24]
    c.ecx = c.esp + 0x1A0u;  // 0023E4CC lea ecx, [esp+0x1A0]
    { uint32_t ea = (uint32_t)(c.esp + 0x1D0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0023E4D3 movaps [esp+0x1D0], xmm0
    CallAt(c, 0x0029C9E0, 0x0023E4E0);  // 0023E4DB call 0x0029C9E0
    c.edi = R32(c.esp + 0x18u);  // 0023E4E0 mov edi, [esp+0x18]
    c.esi = R32(c.esp + 0x5Cu);  // 0023E4E4 mov esi, [esp+0x5C]
    c.ebx = c.eax;  // 0023E4E8 mov ebx, eax
loc_0023E4EA:
    c.eax = R32(c.esp + 0x34u);  // 0023E4EA mov eax, [esp+0x34]
    c.edi = c.edi + 1u;  // 0023E4EE inc edi
    c.ebx = c.ebx + 0x40u;  // 0023E4EF add ebx, 0x40
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x18u, c.edi);  // 0023E4F4 mov [esp+0x18], edi
    W32(c.esp + 0x14u, c.ebx);  // 0023E4F8 mov [esp+0x14], ebx
    if (int32_t(ua) < int32_t(ub)) goto loc_0023DF52;  // 0023E4FC jl 0x0023DF52
loc_0023E502:
    c.edi = Pop(c);  // 0023E502 pop edi
    c.esi = Pop(c);  // 0023E503 pop esi
    c.ebx = Pop(c);  // 0023E504 pop ebx
    c.esp = c.ebp;  // 0023E505 mov esp, ebp
    c.ebp = Pop(c);  // 0023E507 pop ebp
    return Ret(c);  // 0023E508 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0023DF00) { decomp::exact::XModel_CalcSkeleton(ctx); }

namespace decomp::exact {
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
static void XModel_TraceParts(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0023D070 push ebp
    c.ebp = c.esp;  // 0023D071 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0023D073 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xC4u;  // 0023D076 sub esp, 0xC4
    c.edx = R32(c.ebp + 0x8u);  // 0023D07C mov edx, [ebp+0x08]
    c.ecx = R32(c.edx + 0x38u);  // 0023D07F mov ecx, [edx+0x38]
    c.eax = c.eax | 0xFFFFFFFFu;  // 0023D082 or eax, 0xFFFFFFFF
    Push(c, c.ebx);  // 0023D085 push ebx
    c.ebx = R32(c.ebp + 0xCu);  // 0023D086 mov ebx, [ebp+0x0C]
    W32(c.esp + 0x24u, c.eax);  // 0023D089 mov [esp+0x24], eax
    W32(c.esp + 0x8u, c.eax);  // 0023D08D mov [esp+0x08], eax
    c.eax = 0u;  // 0023D091 xor eax, eax
    ua = c.ecx;
    Push(c, c.esi);  // 0023D095 push esi
    Push(c, c.edi);  // 0023D096 push edi
    W32(c.esp + 0xCu, c.eax);  // 0023D097 mov [esp+0x0C], eax
    if (int32_t(ua) == 0) goto loc_0023D4FA;  // 0023D09B jbe 0x0023D4FA
loc_0023D0A1:
    ua = c.eax; ub = R32(c.edx + 0x38u);
    c.ecx = c.eax;  // 0023D0A4 mov ecx, eax
    if (ua >= ub) {  // 0023D0A6 jb 0x0023D0AA
        c.ecx = 0u;  // 0023D0A8 xor ecx, ecx
    }
    c.esi = R32(c.edx + 0x3Cu);  // 0023D0AA mov esi, [edx+0x3C]
    c.ecx = R32(c.esi + c.ecx * 4);  // 0023D0AD mov ecx, [esi+ecx*4]
    c.esi = R32(c.ebp + 0x1Cu);  // 0023D0B0 mov esi, [ebp+0x1C]
    ua = R32(c.ecx + 0x2Cu); ub = c.esi;
    W32(c.esp + 0x30u, c.ecx);  // 0023D0B6 mov [esp+0x30], ecx
    if ((ua & ub) == 0) goto loc_0023D4E2;  // 0023D0BA jz 0x0023D4E2
    c.eax = R32(c.ecx + 0x28u);  // 0023D0C0 mov eax, [ecx+0x28]
    if (R32(c.esp + 0x10u) != c.eax) {  // 0023D0C7 jz 0x0023D236
        c.edx = R32(c.ebp + 0x10u);  // 0023D0CD mov edx, [ebp+0x10]
        W32(c.esp + 0x10u, c.eax);  // 0023D0D0 mov [esp+0x10], eax
        c.eax = c.eax << 6u;  // 0023D0D4 shl eax, 0x06
        LoadSS(c, 2, R32(c.eax + c.edx * 1));  // 0023D0D7 movss xmm2, dword ptr [eax+edx*1]
        LoadSS(c, 4, R32(c.eax + c.edx * 1 + 0x8u));  // 0023D0DC movss xmm4, dword ptr [eax+edx*1+0x08]
        c.eax = c.eax + c.edx;  // 0023D0E2 add eax, edx
        c.edx = R32(c.ebp + 0x14u);  // 0023D0E4 mov edx, [ebp+0x14]
        LoadSS(c, 3, R32(c.edx));  // 0023D0E7 movss xmm3, dword ptr [edx]
        c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.eax + 0x30u);  // 0023D0EB subss xmm3, [eax+0x30]
        LoadSS(c, 1, R32(c.edx + 0x8u));  // 0023D0F0 movss xmm1, dword ptr [edx+0x08]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x38u);  // 0023D0F5 subss xmm1, [eax+0x38]
        LoadSS(c, 0, R32(c.edx + 0x4u));  // 0023D0FA movss xmm0, dword ptr [edx+0x04]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x34u);  // 0023D0FF subss xmm0, [eax+0x34]
        LoadSS(c, 5, R32(c.eax + 0x18u));  // 0023D104 movss xmm5, dword ptr [eax+0x18]
        c.edx = R32(c.ebp + 0x18u);  // 0023D109 mov edx, [ebp+0x18]
        LoadSS(c, 6, R32(c.edx));  // 0023D10C movss xmm6, dword ptr [edx]
        c.xmm[6].f[0] = c.xmm[6].f[0] - F(c.eax + 0x30u);  // 0023D110 subss xmm6, [eax+0x30]
        LoadSS(c, 7, R32(c.eax + 0x8u));  // 0023D115 movss xmm7, dword ptr [eax+0x08]
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0023D11A mulss xmm4, xmm1
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 0023D11E mulss xmm2, xmm3
        c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[4].f[0];  // 0023D122 addss xmm2, xmm4
        LoadSS(c, 4, R32(c.eax + 0x4u));  // 0023D126 movss xmm4, dword ptr [eax+0x04]
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 0023D12B mulss xmm4, xmm0
        c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[1].f[0];  // 0023D12F mulss xmm5, xmm1
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x28u);  // 0023D133 mulss xmm1, [eax+0x28]
        c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[4].f[0];  // 0023D138 addss xmm2, xmm4
        LoadSS(c, 4, R32(c.eax + 0x10u));  // 0023D13C movss xmm4, dword ptr [eax+0x10]
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 0023D141 mulss xmm4, xmm3
        c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[5].f[0];  // 0023D145 addss xmm4, xmm5
        LoadSS(c, 5, R32(c.eax + 0x14u));  // 0023D149 movss xmm5, dword ptr [eax+0x14]
        c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[0].f[0];  // 0023D14E mulss xmm5, xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x24u);  // 0023D152 mulss xmm0, [eax+0x24]
        c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[5].f[0];  // 0023D157 addss xmm4, xmm5
        LoadSS(c, 5, R32(c.eax + 0x20u));  // 0023D15B movss xmm5, dword ptr [eax+0x20]
        c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[3].f[0];  // 0023D160 mulss xmm5, xmm3
        LoadSS(c, 3, R32(c.eax));  // 0023D164 movss xmm3, dword ptr [eax]
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[6].f[0];  // 0023D168 mulss xmm3, xmm6
        c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[1].f[0];  // 0023D16C addss xmm5, xmm1
        LoadSS(c, 1, R32(c.edx + 0x8u));  // 0023D170 movss xmm1, dword ptr [edx+0x08]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x38u);  // 0023D175 subss xmm1, [eax+0x38]
        c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[0].f[0];  // 0023D17A addss xmm5, xmm0
        LoadSS(c, 0, R32(c.edx + 0x4u));  // 0023D17E movss xmm0, dword ptr [edx+0x04]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x34u);  // 0023D183 subss xmm0, [eax+0x34]
        c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[1].f[0];  // 0023D188 mulss xmm7, xmm1
        c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[7].f[0];  // 0023D18C addss xmm3, xmm7
        LoadSS(c, 7, R32(c.eax + 0x4u));  // 0023D190 movss xmm7, dword ptr [eax+0x04]
        c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[0].f[0];  // 0023D195 mulss xmm7, xmm0
        W32(c.esp + 0x84u, c.xmm[6].u[0]);  // 0023D199 movss [esp+0x84], xmm6
        c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[7].f[0];  // 0023D1A2 addss xmm3, xmm7
        LoadSS(c, 7, R32(c.eax + 0x10u));  // 0023D1A6 movss xmm7, dword ptr [eax+0x10]
        c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[6].f[0];  // 0023D1AB mulss xmm7, xmm6
        LoadSS(c, 6, R32(c.eax + 0x18u));  // 0023D1AF movss xmm6, dword ptr [eax+0x18]
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[1].f[0];  // 0023D1B4 mulss xmm6, xmm1
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x28u);  // 0023D1B8 mulss xmm1, [eax+0x28]
        c.xmm[7].f[0] = c.xmm[7].f[0] + c.xmm[6].f[0];  // 0023D1BD addss xmm7, xmm6
        LoadSS(c, 6, R32(c.eax + 0x14u));  // 0023D1C1 movss xmm6, dword ptr [eax+0x14]
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[0].f[0];  // 0023D1C6 mulss xmm6, xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x24u);  // 0023D1CA mulss xmm0, [eax+0x24]
        c.xmm[7].f[0] = c.xmm[7].f[0] + c.xmm[6].f[0];  // 0023D1CF addss xmm7, xmm6
        LoadSS(c, 6, R32(c.eax + 0x20u));  // 0023D1D3 movss xmm6, dword ptr [eax+0x20]
        c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0x84u);  // 0023D1D8 mulss xmm6, [esp+0x84]
        c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[1].f[0];  // 0023D1E1 addss xmm6, xmm1
        c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[0].f[0];  // 0023D1E5 addss xmm6, xmm0
        c.xmm[0] = c.xmm[3];  // 0023D1E9 movaps xmm0, xmm3
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0023D1EC subss xmm0, xmm2
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0023D1F0 movss [esp+0x34], xmm0
        c.xmm[0] = c.xmm[7];  // 0023D1F6 movaps xmm0, xmm7
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 0023D1F9 subss xmm0, xmm4
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0023D1FD movss [esp+0x38], xmm0
        c.xmm[0] = c.xmm[6];  // 0023D203 movaps xmm0, xmm6
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];  // 0023D206 subss xmm0, xmm5
        W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0023D20A movss [esp+0x20], xmm2
        W32(c.esp + 0x24u, c.xmm[4].u[0]);  // 0023D210 movss [esp+0x24], xmm4
        W32(c.esp + 0x28u, c.xmm[5].u[0]);  // 0023D216 movss [esp+0x28], xmm5
        W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 0023D21C movss [esp+0x14], xmm3
        W32(c.esp + 0x18u, c.xmm[7].u[0]);  // 0023D222 movss [esp+0x18], xmm7
        W32(c.esp + 0x1Cu, c.xmm[6].u[0]);  // 0023D228 movss [esp+0x1C], xmm6
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0023D22E movss [esp+0x3C], xmm0
        goto loc_0023D254;  // 0023D234 jmp 0x0023D254
    }
    LoadSS(c, 6, R32(c.esp + 0x1Cu));  // 0023D236 movss xmm6, dword ptr [esp+0x1C]
    LoadSS(c, 3, R32(c.esp + 0x14u));  // 0023D23C movss xmm3, dword ptr [esp+0x14]
    LoadSS(c, 5, R32(c.esp + 0x28u));  // 0023D242 movss xmm5, dword ptr [esp+0x28]
    LoadSS(c, 4, R32(c.esp + 0x24u));  // 0023D248 movss xmm4, dword ptr [esp+0x24]
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 0023D24E movss xmm2, dword ptr [esp+0x20]
loc_0023D254:
    LoadSS(c, 1, R32(c.ecx + 0x18u));  // 0023D254 movss xmm1, dword ptr [ecx+0x18]
    LoadSS(c, 0, R32(c.ecx + 0x10u));  // 0023D259 movss xmm0, dword ptr [ecx+0x10]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0023D25E movss [esp+0x4C], xmm0
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0023D264 movss [esp+0x48], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x14u));  // 0023D26A movss xmm1, dword ptr [ecx+0x14]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0023D26F movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0023D275 movss [esp+0x44], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0023D27B movaps xmm0, [esp+0x40]
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 0023D280 movss xmm1, dword ptr [ecx+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0023D285 movaps [esp+0x90], xmm0
    LoadSS(c, 0, R32(c.ecx));  // 0023D28D movss xmm0, dword ptr [ecx]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0023D291 movss [esp+0x5C], xmm0
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 0023D297 movss [esp+0x58], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 0023D29D movss xmm1, dword ptr [ecx+0x04]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0023D2A2 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 0023D2A8 movss [esp+0x54], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0023D2AE movaps xmm0, [esp+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0023D2B3 movaps [esp+0xA0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0023D2BB movss xmm0, dword ptr [esp+0x18]
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0023D2C1 movss [esp+0x74], xmm0
    W32(c.esp + 0x7Cu, c.xmm[3].u[0]);  // 0023D2C7 movss [esp+0x7C], xmm3
    W32(c.esp + 0x78u, c.xmm[6].u[0]);  // 0023D2CD movss [esp+0x78], xmm6
    W32(c.esp + 0x70u, c.xmm[3].u[0]);  // 0023D2D3 movss [esp+0x70], xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0023D2D9 movaps xmm0, [esp+0x70]
    W32(c.esp + 0x64u, c.xmm[4].u[0]);  // 0023D2DE movss [esp+0x64], xmm4
    LoadSS(c, 4, R32(c.ebx + 0x20u));  // 0023D2E4 movss xmm4, dword ptr [ebx+0x20]
    c.eax = c.esp + 0xB0u;  // 0023D2E9 lea eax, [esp+0xB0]
    W32(c.esp + 0x6Cu, c.xmm[2].u[0]);  // 0023D2F0 movss [esp+0x6C], xmm2
    W32(c.esp + 0x68u, c.xmm[5].u[0]);  // 0023D2F6 movss [esp+0x68], xmm5
    W32(c.esp + 0x60u, c.xmm[2].u[0]);  // 0023D2FC movss [esp+0x60], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0023D302 movaps [esp+0xC0], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0023D30A movaps xmm0, [esp+0x60]
    Push(c, c.eax);  // 0023D30F push eax
    c.edi = c.esp + 0x94u;  // 0023D310 lea edi, [esp+0x94]
    c.eax = c.esp + 0xA4u;  // 0023D317 lea eax, [esp+0xA4]
    c.esi = c.esp + 0xC4u;  // 0023D31E lea esi, [esp+0xC4]
    { uint32_t ea = (uint32_t)(c.esp + 0xB4u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0023D325 movaps [esp+0xB4], xmm0
    CallAt(c, 0x002C0F60, 0x0023D332);  // 0023D32D call 0x002C0F60
    c.esp = c.esp + 0x4u;  // 0023D332 add esp, 0x04
    if (c.eax != 0) goto loc_0023D4DB;  // 0023D337 jnz 0x0023D4DB
    c.ecx = R32(c.esp + 0x30u);  // 0023D33D mov ecx, [esp+0x30]
    c.eax = R32(c.ecx + 0x20u);  // 0023D341 mov eax, [ecx+0x20]
    c.edx = 0u;  // 0023D344 xor edx, edx
    if (int32_t(c.eax) == 0) goto loc_0023D4DB;  // 0023D348 jbe 0x0023D4DB
    c.edi = c.edi;  // 0023D34E mov edi, edi
loc_0023D350:
    ua = c.edx; ub = R32(c.ecx + 0x20u);
    c.eax = c.edx;  // 0023D353 mov eax, edx
    if (ua >= ub) {  // 0023D355 jb 0x0023D359
        c.eax = 0u;  // 0023D357 xor eax, eax
    }
    c.esi = R32(c.ecx + 0x24u);  // 0023D359 mov esi, [ecx+0x24]
    c.eax = R32(c.esi + c.eax * 4);  // 0023D35C mov eax, [esi+eax*4]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 0023D35F movss xmm1, dword ptr [eax+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x1Cu);  // 0023D364 mulss xmm1, [esp+0x1C]
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0023D36A movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x18u);  // 0023D36F mulss xmm0, [esp+0x18]
    c.xmm[2] = X86Xmm{};  // 0023D375 xorps xmm2, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 0023D378 addss xmm1, xmm0
    LoadSS(c, 0, R32(c.eax));  // 0023D37C movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x14u);  // 0023D380 mulss xmm0, [esp+0x14]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 0023D386 addss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0xCu);  // 0023D38A subss xmm1, [eax+0x0C]
    if (c.xmm[1].f[0] >= c.xmm[2].f[0]) goto loc_0023D4CF;  // 0023D392 jnb 0x0023D4CF
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0023D398 movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 5, R32(c.esp + 0x28u));  // 0023D39D movss xmm5, dword ptr [esp+0x28]
    LoadSS(c, 3, R32(c.eax + 0x4u));  // 0023D3A3 movss xmm3, dword ptr [eax+0x04]
    LoadSS(c, 4, R32(c.esp + 0x24u));  // 0023D3A8 movss xmm4, dword ptr [esp+0x24]
    LoadSS(c, 6, R32(c.eax));  // 0023D3AE movss xmm6, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];  // 0023D3B2 mulss xmm0, xmm5
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[4].f[0];  // 0023D3B6 mulss xmm3, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0023D3BA addss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + 0x20u));  // 0023D3BE movss xmm3, dword ptr [esp+0x20]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[3].f[0];  // 0023D3C4 mulss xmm6, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 0023D3C8 addss xmm0, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0xCu);  // 0023D3CC subss xmm0, [eax+0x0C]
    if (c.xmm[2].f[0] >= c.xmm[0].f[0]) goto loc_0023D4CF;  // 0023D3D4 jnb 0x0023D4CF
    c.xmm[2] = c.xmm[0];  // 0023D3DA movaps xmm2, xmm0
    c.xmm[6] = c.xmm[0];  // 0023D3DD movaps xmm6, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] - F(0x83EC68u);  // 0023D3E0 subss xmm6, [0x0083EC68]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0023D3E8 subss xmm2, xmm1
    c.xmm[6].f[0] = c.xmm[6].f[0] / c.xmm[2].f[0];  // 0023D3EC divss xmm6, xmm2
    if (c.xmm[6].f[0] >= F(c.ebx + 0x20u)) goto loc_0023D4CF;  // 0023D3F4 jnb 0x0023D4CF
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 0023D3FA divss xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 0023D3FE movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x34u);  // 0023D401 mulss xmm1, [esp+0x34]
    c.xmm[2] = c.xmm[0];  // 0023D407 movaps xmm2, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x3Cu);  // 0023D40A mulss xmm0, [esp+0x3C]
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x38u);  // 0023D410 mulss xmm2, [esp+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 0023D416 addss xmm0, xmm5
    LoadSS(c, 5, R32(0x83EEF4u));  // 0023D41A movss xmm5, dword ptr [0x0083EEF4]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];  // 0023D422 addss xmm1, xmm3
    LoadSS(c, 3, R32(c.eax + 0x14u));  // 0023D426 movss xmm3, dword ptr [eax+0x14]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[4].f[0];  // 0023D42B addss xmm2, xmm4
    c.xmm[4] = c.xmm[0];  // 0023D42F movaps xmm4, xmm0
    LoadSS(c, 0, R32(c.eax + 0x18u));  // 0023D432 movss xmm0, dword ptr [eax+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 0023D437 mulss xmm0, xmm4
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 0023D43B mulss xmm3, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0023D43F addss xmm0, xmm3
    LoadSS(c, 3, R32(c.eax + 0x10u));  // 0023D443 movss xmm3, dword ptr [eax+0x10]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];  // 0023D448 mulss xmm3, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0023D44C addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x1Cu);  // 0023D450 subss xmm0, [eax+0x1C]
    if (c.xmm[5].f[0] > c.xmm[0].f[0]) goto loc_0023D4CF;  // 0023D458 jnbe 0x0023D4CF
    LoadSS(c, 7, R32(0x83EF74u));  // 0023D45A movss xmm7, dword ptr [0x0083EF74]
    if (c.xmm[0].f[0] > c.xmm[7].f[0]) goto loc_0023D4CF;  // 0023D465 jnbe 0x0023D4CF
    LoadSS(c, 3, R32(c.eax + 0x28u));  // 0023D467 movss xmm3, dword ptr [eax+0x28]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[4].f[0];  // 0023D46C mulss xmm3, xmm4
    LoadSS(c, 4, R32(c.eax + 0x24u));  // 0023D470 movss xmm4, dword ptr [eax+0x24]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 0023D475 mulss xmm4, xmm2
    LoadSS(c, 2, R32(c.eax + 0x20u));  // 0023D479 movss xmm2, dword ptr [eax+0x20]
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];  // 0023D47E addss xmm3, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0023D482 mulss xmm2, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 0023D486 addss xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.eax + 0x2Cu);  // 0023D48A subss xmm3, [eax+0x2C]
    if (c.xmm[5].f[0] > c.xmm[3].f[0]) goto loc_0023D4CF;  // 0023D492 jnbe 0x0023D4CF
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[0].f[0];  // 0023D494 addss xmm3, xmm0
    if (c.xmm[3].f[0] > c.xmm[7].f[0]) goto loc_0023D4CF;  // 0023D49B jnbe 0x0023D4CF
    c.esi = R32(c.esp + 0x10u);  // 0023D49D mov esi, [esp+0x10]
    W8(c.ebx + 0x3Du, uint8_t(0x0u));  // 0023D4A1 mov byte ptr [ebx+0x3D], 0x00
    W8(c.ebx + 0x3Cu, uint8_t(0x0u));  // 0023D4A5 mov byte ptr [ebx+0x3C], 0x00
    W32(c.ebx + 0x20u, c.xmm[6].u[0]);  // 0023D4A9 movss [ebx+0x20], xmm6
    W32(c.esp + 0x2Cu, c.esi);  // 0023D4AE mov [esp+0x2C], esi
    c.esi = R32(c.ecx + 0x30u);  // 0023D4B2 mov esi, [ecx+0x30]
    W32(c.ebx + 0x24u, c.esi);  // 0023D4B5 mov [ebx+0x24], esi
    c.esi = R32(c.ecx + 0x2Cu);  // 0023D4B8 mov esi, [ecx+0x2C]
    W32(c.ebx + 0x28u, c.esi);  // 0023D4BB mov [ebx+0x28], esi
    c.esi = R32(c.eax);  // 0023D4BE mov esi, [eax]
    W32(c.ebx + 0x10u, c.esi);  // 0023D4C0 mov [ebx+0x10], esi
    c.esi = R32(c.eax + 0x4u);  // 0023D4C3 mov esi, [eax+0x04]
    W32(c.ebx + 0x14u, c.esi);  // 0023D4C6 mov [ebx+0x14], esi
    c.eax = R32(c.eax + 0x8u);  // 0023D4C9 mov eax, [eax+0x08]
    W32(c.ebx + 0x18u, c.eax);  // 0023D4CC mov [ebx+0x18], eax
loc_0023D4CF:
    c.eax = R32(c.ecx + 0x20u);  // 0023D4CF mov eax, [ecx+0x20]
    c.edx = c.edx + 1u;  // 0023D4D2 inc edx
    if (c.edx < c.eax) goto loc_0023D350;  // 0023D4D5 jb 0x0023D350
loc_0023D4DB:
    c.edx = R32(c.ebp + 0x8u);  // 0023D4DB mov edx, [ebp+0x08]
    c.eax = R32(c.esp + 0xCu);  // 0023D4DE mov eax, [esp+0x0C]
loc_0023D4E2:
    c.ecx = R32(c.edx + 0x38u);  // 0023D4E2 mov ecx, [edx+0x38]
    c.eax = c.eax + 1u;  // 0023D4E5 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0xCu, c.eax);  // 0023D4E8 mov [esp+0x0C], eax
    if (ua < ub) goto loc_0023D0A1;  // 0023D4EC jb 0x0023D0A1
    c.ecx = R32(c.esp + 0x2Cu);  // 0023D4F2 mov ecx, [esp+0x2C]
    if (int32_t(c.ecx) >= 0) goto loc_0023D504;  // 0023D4F8 jnl 0x0023D504
loc_0023D4FA:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0023D4FA or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 0023D4FD pop edi
    c.esi = Pop(c);  // 0023D4FE pop esi
    c.ebx = Pop(c);  // 0023D4FF pop ebx
    c.esp = c.ebp;  // 0023D500 mov esp, ebp
    c.ebp = Pop(c);  // 0023D502 pop ebp
    return Ret(c);  // 0023D503 ret
loc_0023D504:
    LoadSS(c, 4, R32(c.ebx + 0x14u));  // 0023D504 movss xmm4, dword ptr [ebx+0x14]
    LoadSS(c, 5, R32(c.ebx + 0x18u));  // 0023D509 movss xmm5, dword ptr [ebx+0x18]
    c.edx = R32(c.ebp + 0x10u);  // 0023D50E mov edx, [ebp+0x10]
    LoadSS(c, 3, R32(c.ebx + 0x10u));  // 0023D511 movss xmm3, dword ptr [ebx+0x10]
    c.eax = c.ecx;  // 0023D516 mov eax, ecx
    c.eax = c.eax << 6u;  // 0023D518 shl eax, 0x06
    LoadSS(c, 0, R32(c.eax + c.edx * 1 + 0x20u));  // 0023D51B movss xmm0, dword ptr [eax+edx*1+0x20]
    LoadSS(c, 1, R32(c.eax + c.edx * 1 + 0x10u));  // 0023D521 movss xmm1, dword ptr [eax+edx*1+0x10]
    LoadSS(c, 2, R32(c.eax + c.edx * 1 + 0x14u));  // 0023D527 movss xmm2, dword ptr [eax+edx*1+0x14]
    c.eax = c.eax + c.edx;  // 0023D52D add eax, edx
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];  // 0023D52F mulss xmm1, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];  // 0023D533 mulss xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0023D537 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax));  // 0023D53B movss xmm1, dword ptr [eax]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 0023D53F mulss xmm2, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 0023D543 mulss xmm1, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0023D547 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x24u));  // 0023D54B movss xmm1, dword ptr [eax+0x24]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[5].f[0];  // 0023D550 mulss xmm1, xmm5
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 0023D554 addss xmm1, xmm2
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 0023D558 movss xmm2, dword ptr [eax+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 0023D55D mulss xmm2, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 0023D561 addss xmm1, xmm2
    LoadSS(c, 2, R32(c.eax + 0x28u));  // 0023D565 movss xmm2, dword ptr [eax+0x28]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[5].f[0];  // 0023D56A mulss xmm2, xmm5
    LoadSS(c, 5, R32(c.eax + 0x18u));  // 0023D56E movss xmm5, dword ptr [eax+0x18]
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];  // 0023D573 mulss xmm5, xmm4
    LoadSS(c, 4, R32(c.eax + 0x8u));  // 0023D577 movss xmm4, dword ptr [eax+0x08]
    W32(c.ebx + 0x10u, c.xmm[0].u[0]);  // 0023D57C movss [ebx+0x10], xmm0
    c.edi = Pop(c);  // 0023D581 pop edi
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[5].f[0];  // 0023D582 addss xmm2, xmm5
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 0023D586 mulss xmm4, xmm3
    W32(c.ebx + 0x14u, c.xmm[1].u[0]);  // 0023D58A movss [ebx+0x14], xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[4].f[0];  // 0023D58F addss xmm2, xmm4
    c.esi = Pop(c);  // 0023D593 pop esi
    W32(c.ebx + 0x18u, c.xmm[2].u[0]);  // 0023D594 movss [ebx+0x18], xmm2
    c.eax = c.ecx;  // 0023D599 mov eax, ecx
    c.ebx = Pop(c);  // 0023D59B pop ebx
    c.esp = c.ebp;  // 0023D59C mov esp, ebp
    c.ebp = Pop(c);  // 0023D59E pop ebp
    return Ret(c);  // 0023D59F ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0023D070) { decomp::exact::XModel_TraceParts(ctx); }

// the first tree in eax, the flags in cx, the model infos in edx
namespace decomp::exact {
// DObj_Create (first tree in eax, flags in cx, model infos in edx; cdecl: count (a word), object): the object filled
// from up to `count` infos (0x10 bytes: model, the bone name it hangs from (a script string, text at +6), hidden,
// tree), stopping at a null model: models +0x38, parent bone +0x58 (0xff, or the bone's index over all models in the
// first earlier model that has it), first matrix +0x60 (the bones before it), hidden bits +0x30, trees +0 (when set),
// flags +0x28; over 0x7f bones a Com_Error. Then the counts (+0x2e models, +0x2f bones), DObj_CreateSkeleton,
// 0x2df880 and the level of detail (+0x90): 0 when the first model's level 0 exists or its parts' table (+0x38, type
// 0x903fdc) has one level, else the first level it has from 1 (-1 for none). The object argument's slot ends as the
// model count. eax as the game leaves it. esp the function's entry esp
static void DObj_Create(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 00245FF0 sub esp, 0x10
    Push(c, c.ebp);  // 00245FF3 push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 00245FF4 mov ebp, [esp+0x1C]
    W32(c.ebp, c.eax);  // 00245FF8 mov [ebp], eax
    c.eax = uint32_t(R16(c.esp + 0x18u));  // 00245FFB movzx eax, word ptr [esp+0x18]
    Push(c, c.esi);  // 00246000 push esi
    c.esi = 0u;  // 00246001 xor esi, esi
    ua = c.eax; ub = c.esi;
    c.ecx = (c.ecx & 0xFFFF);  // 00246005 movzx ecx, cx
    Push(c, c.edi);  // 00246008 push edi
    W32(c.ebp + 0x20u, c.esi);  // 00246009 mov [ebp+0x20], esi
    W32(c.ebp + 0x28u, c.ecx);  // 0024600C mov [ebp+0x28], ecx
    W16(c.ebp + 0x2Cu, uint16_t((c.esi & 0xFFFF)));  // 0024600F mov word ptr [ebp+0x2C], si
    W32(c.ebp + 0x30u, c.esi);  // 00246013 mov [ebp+0x30], esi
    W32(c.esp + 0x24u, c.esi);  // 00246016 mov [esp+0x24], esi
    W32(c.esp + 0x10u, c.esi);  // 0024601A mov [esp+0x10], esi
    if (int32_t(ua) <= int32_t(ub)) goto loc_002461F6;  // 0024601E jle 0x002461F6
    c.edi = c.edx;  // 00246024 mov edi, edx
    c.edi = c.edi + 0xCu;  // 00246026 add edi, 0x0C
    Push(c, c.ebx);  // 00246029 push ebx
    W32(c.esp + 0x10u, c.edi);  // 0024602A mov [esp+0x10], edi
    c.edi = c.edi;  // 0024602E mov edi, edi
loc_00246030:
    c.ebx = R32(c.edi - 0xCu);  // 00246030 mov ebx, [edi-0x0C]
    ua = c.ebx; ub = c.esi;
    W32(c.esp + 0x18u, c.ebx);  // 00246035 mov [esp+0x18], ebx
    if (ua == ub) goto loc_002461F5;  // 00246039 jz 0x002461F5
    c.ecx = R32(c.esp + 0x28u);  // 0024603F mov ecx, [esp+0x28]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x14u)));  // 00246043 mov dl, byte ptr [esp+0x14]
    c.esi = c.ebp + 0x38u;  // 00246047 lea esi, [ebp+0x38]
    W32(c.esi + c.ecx * 4, c.ebx);  // 0024604A mov [esi+ecx*4], ebx
    W8(c.ecx + c.ebp * 1 + 0x58u, uint8_t(0xFFu));  // 0024604D mov byte ptr [ecx+ebp*1+0x58], 0xFF
    W8(c.ecx + c.ebp * 1 + 0x60u, uint8_t((c.edx & 0xFF)));  // 00246052 mov byte ptr [ecx+ebp*1+0x60], dl
    c.eax = R32(c.edi - 0x4u);  // 00246056 mov eax, [edi-0x04]
    if (c.eax != 0) {  // 0024605B jz 0x0024606C
        c.edx = R32(c.ebp + 0x30u);  // 0024605D mov edx, [ebp+0x30]
        c.eax = 0x1u;  // 00246060 mov eax, 0x01
        c.eax = c.eax << (c.ecx & 31);  // 00246065 shl eax, cl
        c.edx = c.edx | c.eax;  // 00246067 or edx, eax
        W32(c.ebp + 0x30u, c.edx);  // 00246069 mov [ebp+0x30], edx
    }
    c.eax = R32(c.edi);  // 0024606C mov eax, [edi]
    if (c.eax != 0) {  // 00246070 jz 0x00246076
        W32(c.ebp + c.ecx * 4, c.eax);  // 00246072 mov [ebp+ecx*4], eax
    }
    c.edx = R32(c.ebx + 0x24u);  // 00246076 mov edx, [ebx+0x24]
    c.eax = c.ebx + 0x24u;  // 00246079 lea eax, [ebx+0x24]
    c.ecx = 0u;  // 0024607C xor ecx, ecx
    if (c.edx != 0) goto loc_0024608B;  // 00246080 jnz 0x0024608B
loc_00246082:
    c.eax = c.eax + 0x4u;  // 00246082 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 00246085 inc ecx
    if (R32(c.eax) == 0x0u) goto loc_00246082;  // 00246089 jz 0x00246082
loc_0024608B:
    c.ecx = R32(c.ebx + c.ecx * 4 + 0x24u);  // 0024608B mov ecx, [ebx+ecx*4+0x24]
    c.eax = R32(c.ecx + 0x8u);  // 0024608F mov eax, [ecx+0x08]
    if (c.eax == 0) goto loc_002460AA;  // 00246094 jz 0x002460AA
    if (c.edx != 0) goto loc_002460AA;  // 00246098 jnz 0x002460AA
    c.eax = c.ebx + 0x24u;  // 0024609A lea eax, [ebx+0x24]
    c.ecx = c.ecx;  // 0024609D lea ecx, [ecx]
loc_002460A0:
    c.ecx = R32(c.eax + 0x4u);  // 002460A0 mov ecx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 002460A3 add eax, 0x04
    if (c.ecx == 0) goto loc_002460A0;  // 002460A8 jz 0x002460A0
loc_002460AA:
    c.eax = R32(c.edi - 0x8u);  // 002460AA mov eax, [edi-0x08]
    if (c.eax != 0) {  // 002460AF jz 0x002460B6
        c.edx = c.eax + 0x6u;  // 002460B1 lea edx, [eax+0x06]
        goto loc_002460B8;  // 002460B4 jmp 0x002460B8
    }
    c.edx = 0u;  // 002460B6 xor edx, edx
loc_002460B8:
    c.eax = R32(c.esp + 0x28u);  // 002460B8 mov eax, [esp+0x28]
    if (c.eax == 0) goto loc_00246163;  // 002460BE jz 0x00246163
    if (c.edx == 0) goto loc_00246163;  // 002460C6 jz 0x00246163
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_00246163;  // 002460CF jz 0x00246163
    CallAt(c, 0x00292FE0, 0x002460DA);  // 002460D5 call 0x00292FE0
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.eax);  // 002460DC mov [esp+0x1C], eax
    if (ua == 0) goto loc_00246163;  // 002460E0 jz 0x00246163
    c.eax = R32(c.esp + 0x28u);  // 002460E6 mov eax, [esp+0x28]
    c.edi = 0u;  // 002460EA xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_0024615F;  // 002460EE jle 0x0024615F
loc_002460F0:
    c.edx = R32(c.esi);  // 002460F0 mov edx, [esi]
    c.ecx = 0u;  // 002460F2 xor ecx, ecx
    ua = R32(c.edx + 0x24u); ub = c.ecx;
    c.eax = c.edx + 0x24u;  // 002460F7 lea eax, [edx+0x24]
    if (ua != ub) goto loc_00246109;  // 002460FA jnz 0x00246109
    c.esp = c.esp;  // 002460FC lea esp, [esp]
loc_00246100:
    c.eax = c.eax + 0x4u;  // 00246100 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 00246103 inc ecx
    if (R32(c.eax) == 0x0u) goto loc_00246100;  // 00246107 jz 0x00246100
loc_00246109:
    c.eax = R32(c.edx + c.ecx * 4 + 0x24u);  // 00246109 mov eax, [edx+ecx*4+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 0024610D mov ecx, [eax+0x08]
    if (c.ecx == 0) goto loc_0024615F;  // 00246112 jz 0x0024615F
    c.ebx = R32(c.edx + 0x24u);  // 00246114 mov ebx, [edx+0x24]
    c.eax = c.edx + 0x24u;  // 00246117 lea eax, [edx+0x24]
    c.ecx = 0u;  // 0024611A xor ecx, ecx
    if (c.ebx != 0) goto loc_0024612B;  // 0024611E jnz 0x0024612B
loc_00246120:
    c.ebx = R32(c.eax + 0x4u);  // 00246120 mov ebx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 00246123 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 00246126 inc ecx
    if (c.ebx == 0) goto loc_00246120;  // 00246129 jz 0x00246120
loc_0024612B:
    c.ecx = R32(c.edx + c.ecx * 4 + 0x24u);  // 0024612B mov ecx, [edx+ecx*4+0x24]
    c.ebx = R32(c.esp + 0x1Cu);  // 0024612F mov ebx, [esp+0x1C]
    c.edx = R32(c.ecx + 0x8u);  // 00246133 mov edx, [ecx+0x08]
    CallAt(c, 0x000291D0, 0x0024613B);  // 00246136 call 0x000291D0
    ua = c.eax;
    c.ebx = R32(c.esp + 0x18u);  // 0024613D mov ebx, [esp+0x18]
    if (int32_t(ua) < 0) {  // 00246141 jnl 0x00246151
        c.eax = R32(c.esp + 0x28u);  // 00246143 mov eax, [esp+0x28]
        c.edi = c.edi + 1u;  // 00246147 inc edi
        c.esi = c.esi + 0x4u;  // 00246148 add esi, 0x04
        if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002460F0;  // 0024614D jl 0x002460F0
        goto loc_0024615F;  // 0024614F jmp 0x0024615F
    }
    SetLow8(c.edx, uint32_t(R8(c.edi + c.ebp * 1 + 0x60u)));  // 00246151 mov dl, byte ptr [edi+ebp*1+0x60]
    SetLow8(c.edx, (c.edx & 0xFF) + (c.eax & 0xFF));  // 00246155 add dl, al
    c.eax = R32(c.esp + 0x28u);  // 00246157 mov eax, [esp+0x28]
    W8(c.eax + c.ebp * 1 + 0x58u, uint8_t((c.edx & 0xFF)));  // 0024615B mov byte ptr [eax+ebp*1+0x58], dl
loc_0024615F:
    c.edi = R32(c.esp + 0x10u);  // 0024615F mov edi, [esp+0x10]
loc_00246163:
    c.edx = R32(c.ebx + 0x24u);  // 00246163 mov edx, [ebx+0x24]
    c.eax = c.ebx + 0x24u;  // 00246166 lea eax, [ebx+0x24]
    c.ecx = 0u;  // 00246169 xor ecx, ecx
    if (c.edx != 0) goto loc_0024617B;  // 0024616D jnz 0x0024617B
loc_00246170:
    c.esi = R32(c.eax + 0x4u);  // 00246170 mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 00246173 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 00246176 inc ecx
    if (c.esi == 0) goto loc_00246170;  // 00246179 jz 0x00246170
loc_0024617B:
    c.ecx = R32(c.ebx + c.ecx * 4 + 0x24u);  // 0024617B mov ecx, [ebx+ecx*4+0x24]
    c.eax = R32(c.ecx + 0x8u);  // 0024617F mov eax, [ecx+0x08]
    if (c.eax == 0) goto loc_002461A7;  // 00246184 jz 0x002461A7
    c.ecx = 0u;  // 00246186 xor ecx, ecx
    if (c.edx != 0) goto loc_0024619B;  // 0024618A jnz 0x0024619B
    c.eax = c.ebx + 0x24u;  // 0024618C lea eax, [ebx+0x24]
loc_00246190:
    c.edx = R32(c.eax + 0x4u);  // 00246190 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 00246193 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 00246196 inc ecx
    if (c.edx == 0) goto loc_00246190;  // 00246199 jz 0x00246190
loc_0024619B:
    c.edx = R32(c.ebx + c.ecx * 4 + 0x24u);  // 0024619B mov edx, [ebx+ecx*4+0x24]
    c.eax = R32(c.edx + 0x8u);  // 0024619F mov eax, [edx+0x08]
    c.eax = R32(c.eax + 0x10u);  // 002461A2 mov eax, [eax+0x10]
    goto loc_002461A9;  // 002461A5 jmp 0x002461A9
loc_002461A7:
    c.eax = 0u;  // 002461A7 xor eax, eax
loc_002461A9:
    c.ecx = R32(c.esp + 0x14u);  // 002461A9 mov ecx, [esp+0x14]
    c.eax = c.eax + c.ecx;  // 002461AD add eax, ecx
    if (int32_t(c.eax) < int32_t(0x80u)) {  // 002461B4 jnl 0x002461DB
        c.ecx = R32(c.esp + 0x28u);  // 002461B6 mov ecx, [esp+0x28]
        W32(c.esp + 0x14u, c.eax);  // 002461BA mov [esp+0x14], eax
        c.eax = uint32_t(R16(c.esp + 0x24u));  // 002461BE movzx eax, word ptr [esp+0x24]
        c.ecx = c.ecx + 1u;  // 002461C3 inc ecx
        c.edi = c.edi + 0x10u;  // 002461C4 add edi, 0x10
        c.esi = 0u;  // 002461C7 xor esi, esi
        ua = c.ecx; ub = c.eax;
        W32(c.esp + 0x28u, c.ecx);  // 002461CB mov [esp+0x28], ecx
        W32(c.esp + 0x10u, c.edi);  // 002461CF mov [esp+0x10], edi
        if (int32_t(ua) < int32_t(ub)) goto loc_00246030;  // 002461D3 jl 0x00246030
        goto loc_002461F5;  // 002461D9 jmp 0x002461F5
    }
    c.edx = R32(c.ebp + 0x38u);  // 002461DB mov edx, [ebp+0x38]
    c.eax = R32(c.edx + 0x48u);  // 002461DE mov eax, [edx+0x48]
    Push(c, 0x7Fu);  // 002461E1 push 0x7F
    Push(c, c.eax);  // 002461E3 push eax
    Push(c, 0x83C580u);  // 002461E4 push 0x83C580
    Push(c, 0x1u);  // 002461E9 push 0x01
    CallAt(c, 0x002938F0, 0x002461F0);  // 002461EB call 0x002938F0
    c.esp = c.esp + 0x10u;  // 002461F0 add esp, 0x10
    c.esi = 0u;  // 002461F3 xor esi, esi
loc_002461F5:
    c.ebx = Pop(c);  // 002461F5 pop ebx
loc_002461F6:
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x24u)));  // 002461F6 mov cl, byte ptr [esp+0x24]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x10u)));  // 002461FA mov dl, byte ptr [esp+0x10]
    Push(c, c.esi);  // 002461FE push esi
    Push(c, c.ebp);  // 002461FF push ebp
    W8(c.ebp + 0x2Eu, uint8_t((c.ecx & 0xFF)));  // 00246200 mov byte ptr [ebp+0x2E], cl
    W8(c.ebp + 0x2Fu, uint8_t((c.edx & 0xFF)));  // 00246203 mov byte ptr [ebp+0x2F], dl
    CallAt(c, 0x00240C00, 0x0024620B);  // 00246206 call 0x00240C00
    Push(c, c.ebp);  // 0024620B push ebp
    CallAt(c, 0x002DF880, 0x00246211);  // 0024620C call 0x002DF880
    c.ecx = R32(c.ebp + 0x38u);  // 00246211 mov ecx, [ebp+0x38]
    c.esp = c.esp + 0xCu;  // 00246214 add esp, 0x0C
    if (c.ecx == c.esi) goto loc_0024629C;  // 00246219 jz 0x0024629C
    c.edi = R32(c.ecx + 0x24u);  // 0024621F mov edi, [ecx+0x24]
    c.eax = c.ecx + 0x24u;  // 00246222 lea eax, [ecx+0x24]
    c.edx = 0u;  // 00246225 xor edx, edx
    if (c.edi != c.esi) goto loc_0024623B;  // 00246229 jnz 0x0024623B
    goto loc_00246230;  // 0024622B jmp 0x00246230
loc_00246230:
    c.edi = R32(c.eax + 0x4u);  // 00246230 mov edi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 00246233 add eax, 0x04
    c.edx = c.edx + 1u;  // 00246236 inc edx
    if (c.edi == c.esi) goto loc_00246230;  // 00246239 jz 0x00246230
loc_0024623B:
    c.eax = R32(c.ecx + c.edx * 4 + 0x24u);  // 0024623B mov eax, [ecx+edx*4+0x24]
    c.edx = R32(c.eax + 0x8u);  // 0024623F mov edx, [eax+0x08]
    c.eax = R32(c.edx + 0x38u);  // 00246242 mov eax, [edx+0x38]
    if (c.eax == c.esi) goto loc_00246266;  // 00246247 jz 0x00246266
    c.edx = R32(c.eax);  // 00246249 mov edx, [eax]
    if (c.edx != R32(0x903FDCu)) goto loc_00246266;  // 00246251 jnz 0x00246266
    c.eax = R32(c.eax + 0x60u);  // 00246253 mov eax, [eax+0x60]
    c.eax = c.eax - 1u;  // 00246256 dec eax
    if (c.eax != 0) goto loc_00246266;  // 00246257 jnz 0x00246266
loc_00246259:
    c.edi = Pop(c);  // 00246259 pop edi
    W32(c.ebp + 0x90u, c.esi);  // 0024625A mov [ebp+0x90], esi
    c.esi = Pop(c);  // 00246260 pop esi
    c.ebp = Pop(c);  // 00246261 pop ebp
    c.esp = c.esp + 0x10u;  // 00246262 add esp, 0x10
    return Ret(c);  // 00246265 ret
loc_00246266:
    W32(c.ebp + 0x90u, 0xFFFFFFFFu);  // 00246266 mov dword ptr [ebp+0x90], 0xFFFFFFFF
    if (R32(c.ecx + 0x24u) != c.esi) goto loc_00246259;  // 00246273 jnz 0x00246259
    c.eax = 0x1u;  // 00246275 mov eax, 0x01
    c.ecx = c.ecx + 0x28u;  // 0024627A add ecx, 0x28
    if (int32_t(c.eax) >= int32_t(0x5u)) goto loc_00246286;  // 00246280 jnl 0x00246286
loc_00246282:
    if (R32(c.ecx) != c.esi) goto loc_00246296;  // 00246284 jnz 0x00246296
loc_00246286:
    c.eax = c.eax + 1u;  // 00246286 inc eax
    c.ecx = c.ecx + 0x4u;  // 00246287 add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0x5u)) goto loc_00246282;  // 0024628D jl 0x00246282
    c.edi = Pop(c);  // 0024628F pop edi
    c.esi = Pop(c);  // 00246290 pop esi
    c.ebp = Pop(c);  // 00246291 pop ebp
    c.esp = c.esp + 0x10u;  // 00246292 add esp, 0x10
    return Ret(c);  // 00246295 ret
loc_00246296:
    W32(c.ebp + 0x90u, c.eax);  // 00246296 mov [ebp+0x90], eax
loc_0024629C:
    c.edi = Pop(c);  // 0024629C pop edi
    c.esi = Pop(c);  // 0024629D pop esi
    c.ebp = Pop(c);  // 0024629E pop ebp
    c.esp = c.esp + 0x10u;  // 0024629F add esp, 0x10
    return Ret(c);  // 002462A2 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00245FF0) { decomp::exact::DObj_Create(ctx); }

namespace decomp::exact {
static void XModel_CalcBoneChildrenOrtho(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002D7310 push ebp
    c.ebp = c.esp;  // 002D7311 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D7313 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x174u;  // 002D7316 sub esp, 0x174
    Push(c, c.ebx);  // 002D731C push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 002D731D mov ebx, [ebp+0x08]
    c.edx = R32(c.ebx + 0x24u);  // 002D7320 mov edx, [ebx+0x24]
    c.ecx = c.ebx + 0x24u;  // 002D7323 lea ecx, [ebx+0x24]
    Push(c, c.esi);  // 002D7326 push esi
    c.eax = 0u;  // 002D7327 xor eax, eax
    ua = c.edx;
    Push(c, c.edi);  // 002D732B push edi
    if (ua != 0) goto loc_002D733B;  // 002D732C jnz 0x002D733B
    c.edi = c.edi;  // 002D732E mov edi, edi
loc_002D7330:
    c.edx = R32(c.ecx + 0x4u);  // 002D7330 mov edx, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 002D7333 add ecx, 0x04
    c.eax = c.eax + 1u;  // 002D7336 inc eax
    if (c.edx == 0) goto loc_002D7330;  // 002D7339 jz 0x002D7330
loc_002D733B:
    c.eax = R32(c.ebx + c.eax * 4 + 0x24u);  // 002D733B mov eax, [ebx+eax*4+0x24]
    c.eax = R32(c.eax + 0x8u);  // 002D733F mov eax, [eax+0x08]
    c.edx = R32(c.ebp + 0xCu);  // 002D7342 mov edx, [ebp+0x0C]
    c.eax = c.eax + 0x10u;  // 002D7345 add eax, 0x10
    W32(c.esp + 0x1Cu, c.eax);  // 002D7348 mov [esp+0x1C], eax
    c.eax = R32(c.ebp + 0x10u);  // 002D734C mov eax, [ebp+0x10]
    c.ecx = c.eax + 0x1u;  // 002D734F lea ecx, [eax+0x01]
    W32(c.esp + 0x14u, c.ecx);  // 002D7352 mov [esp+0x14], ecx
    c.ecx = c.ecx << 6u;  // 002D7356 shl ecx, 0x06
    c.esi = c.ecx + c.edx * 1 + 0x30u;  // 002D7359 lea esi, [ecx+edx*1+0x30]
loc_002D735D:
    c.edi = R32(c.ebx + 0x24u);  // 002D735D mov edi, [ebx+0x24]
    c.ecx = c.ebx + 0x24u;  // 002D7360 lea ecx, [ebx+0x24]
    c.edx = 0u;  // 002D7363 xor edx, edx
    ua = c.edi;
    W32(c.esp + 0x18u, c.esi);  // 002D7367 mov [esp+0x18], esi
    if (ua != 0) goto loc_002D7379;  // 002D736B jnz 0x002D7379
    c.ecx = c.ecx;  // 002D736D lea ecx, [ecx]
loc_002D7370:
    c.ecx = c.ecx + 0x4u;  // 002D7370 add ecx, 0x04
    c.edx = c.edx + 1u;  // 002D7373 inc edx
    if (R32(c.ecx) == 0x0u) goto loc_002D7370;  // 002D7377 jz 0x002D7370
loc_002D7379:
    c.ecx = R32(c.ebx + c.edx * 4 + 0x24u);  // 002D7379 mov ecx, [ebx+edx*4+0x24]
    c.edx = R32(c.ecx + 0x8u);  // 002D737D mov edx, [ecx+0x08]
    if (c.edx == 0) goto loc_002D73A7;  // 002D7382 jz 0x002D73A7
    c.edx = 0u;  // 002D7384 xor edx, edx
    if (c.edi != 0) goto loc_002D739B;  // 002D7388 jnz 0x002D739B
    c.ecx = c.ebx + 0x24u;  // 002D738A lea ecx, [ebx+0x24]
    c.ecx = c.ecx;  // 002D738D lea ecx, [ecx]
loc_002D7390:
    c.edi = R32(c.ecx + 0x4u);  // 002D7390 mov edi, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 002D7393 add ecx, 0x04
    c.edx = c.edx + 1u;  // 002D7396 inc edx
    if (c.edi == 0) goto loc_002D7390;  // 002D7399 jz 0x002D7390
loc_002D739B:
    c.edx = R32(c.ebx + c.edx * 4 + 0x24u);  // 002D739B mov edx, [ebx+edx*4+0x24]
    c.ecx = R32(c.edx + 0x8u);  // 002D739F mov ecx, [edx+0x08]
    c.ecx = R32(c.ecx + 0x10u);  // 002D73A2 mov ecx, [ecx+0x10]
    goto loc_002D73A9;  // 002D73A5 jmp 0x002D73A9
loc_002D73A7:
    c.ecx = 0u;  // 002D73A7 xor ecx, ecx
loc_002D73A9:
    c.edx = R32(c.esp + 0x14u);  // 002D73A9 mov edx, [esp+0x14]
    if (int32_t(c.edx) < int32_t(c.ecx)) {  // 002D73AF jnl 0x002D783A
        c.edi = R32(c.esp + 0x1Cu);  // 002D73B5 mov edi, [esp+0x1C]
        ua = c.edx; ub = R32(c.edi);
        c.ecx = c.edx;  // 002D73BB mov ecx, edx
        if (ua >= ub) {  // 002D73BD jb 0x002D73C1
            c.ecx = 0u;  // 002D73BF xor ecx, ecx
        }
        c.edi = R32(c.edi + 0x4u);  // 002D73C1 mov edi, [edi+0x04]
        c.ecx = c.ecx + c.ecx * 2;  // 002D73C4 lea ecx, [ecx+ecx*2]
        if (R32(c.edi + c.ecx * 4 + 0x8u) == c.eax) {  // 002D73CB jnz 0x002D782D
            c.edi = R32(c.ebp + 0xCu);  // 002D73D1 mov edi, [ebp+0x0C]
            c.eax = c.eax << 6u;  // 002D73D4 shl eax, 0x06
            c.eax = c.eax + c.edi;  // 002D73D7 add eax, edi
            c.edi = c.esi - 0x30u;  // 002D73D9 lea edi, [esi-0x30]
            c.edx = c.edi;  // 002D73DC mov edx, edi
            c.ecx = R32(c.edx);  // 002D73DE mov ecx, [edx]
            W32(c.esp + 0x100u, c.ecx);  // 002D73E0 mov [esp+0x100], ecx
            c.ecx = R32(c.edx + 0x4u);  // 002D73E7 mov ecx, [edx+0x04]
            W32(c.esp + 0x104u, c.ecx);  // 002D73EA mov [esp+0x104], ecx
            c.ecx = R32(c.edx + 0x8u);  // 002D73F1 mov ecx, [edx+0x08]
            c.edx = R32(c.edx + 0xCu);  // 002D73F4 mov edx, [edx+0x0C]
            W32(c.esp + 0x108u, c.ecx);  // 002D73F7 mov [esp+0x108], ecx
            c.ecx = c.esi - 0x10u;  // 002D73FE lea ecx, [esi-0x10]
            W32(c.esp + 0x10Cu, c.edx);  // 002D7401 mov [esp+0x10C], edx
            c.edx = c.ecx - 0x10u;  // 002D7408 lea edx, [ecx-0x10]
            c.esi = R32(c.edx);  // 002D740B mov esi, [edx]
            W32(c.esp + 0xE0u, c.esi);  // 002D740D mov [esp+0xE0], esi
            c.esi = R32(c.edx + 0x4u);  // 002D7414 mov esi, [edx+0x04]
            W32(c.esp + 0xE4u, c.esi);  // 002D7417 mov [esp+0xE4], esi
            c.esi = R32(c.edx + 0x8u);  // 002D741E mov esi, [edx+0x08]
            c.edx = R32(c.edx + 0xCu);  // 002D7421 mov edx, [edx+0x0C]
            W32(c.esp + 0xECu, c.edx);  // 002D7424 mov [esp+0xEC], edx
            c.edx = R32(c.ecx);  // 002D742B mov edx, [ecx]
            W32(c.esp + 0x20u, c.edx);  // 002D742D mov [esp+0x20], edx
            c.edx = R32(c.ecx + 0x4u);  // 002D7431 mov edx, [ecx+0x04]
            W32(c.esp + 0x24u, c.edx);  // 002D7434 mov [esp+0x24], edx
            c.edx = R32(c.ecx + 0x8u);  // 002D7438 mov edx, [ecx+0x08]
            c.ecx = R32(c.ecx + 0xCu);  // 002D743B mov ecx, [ecx+0x0C]
            W32(c.esp + 0x2Cu, c.ecx);  // 002D743E mov [esp+0x2C], ecx
            W32(c.esp + 0x28u, c.edx);  // 002D7442 mov [esp+0x28], edx
            c.edx = c.eax;  // 002D7446 mov edx, eax
            c.ecx = R32(c.edx);  // 002D7448 mov ecx, [edx]
            W32(c.esp + 0x60u, c.ecx);  // 002D744A mov [esp+0x60], ecx
            c.ecx = R32(c.edx + 0x4u);  // 002D744E mov ecx, [edx+0x04]
            W32(c.esp + 0x64u, c.ecx);  // 002D7451 mov [esp+0x64], ecx
            c.ecx = R32(c.edx + 0x8u);  // 002D7455 mov ecx, [edx+0x08]
            c.edx = R32(c.edx + 0xCu);  // 002D7458 mov edx, [edx+0x0C]
            W32(c.esp + 0x68u, c.ecx);  // 002D745B mov [esp+0x68], ecx
            { uint32_t ea = (uint32_t)(c.esp + 0x100u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D745F movaps xmm0, [esp+0x100]
            W32(c.esp + 0xE8u, c.esi);  // 002D7467 mov [esp+0xE8], esi
            W32(c.esp + 0x6Cu, c.edx);  // 002D746E mov [esp+0x6C], edx
            c.edx = c.eax + 0x10u;  // 002D7472 lea edx, [eax+0x10]
            c.ecx = c.edx;  // 002D7475 mov ecx, edx
            c.esi = R32(c.ecx);  // 002D7477 mov esi, [ecx]
            W32(c.esp + 0x140u, c.esi);  // 002D7479 mov [esp+0x140], esi
            c.esi = R32(c.ecx + 0x4u);  // 002D7480 mov esi, [ecx+0x04]
            W32(c.esp + 0x144u, c.esi);  // 002D7483 mov [esp+0x144], esi
            c.esi = R32(c.ecx + 0x8u);  // 002D748A mov esi, [ecx+0x08]
            c.ecx = R32(c.ecx + 0xCu);  // 002D748D mov ecx, [ecx+0x0C]
            W32(c.esp + 0x14Cu, c.ecx);  // 002D7490 mov [esp+0x14C], ecx
            W32(c.esp + 0x148u, c.esi);  // 002D7497 mov [esp+0x148], esi
            { uint32_t ea = (uint32_t)(c.esp + 0x140u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002D749E movaps xmm3, [esp+0x140]
            c.ebx = c.eax + 0x20u;  // 002D74A6 lea ebx, [eax+0x20]
            c.ecx = c.ebx;  // 002D74A9 mov ecx, ebx
            c.esi = R32(c.ecx);  // 002D74AB mov esi, [ecx]
            W32(c.esp + 0x40u, c.esi);  // 002D74AD mov [esp+0x40], esi
            c.esi = R32(c.ecx + 0x4u);  // 002D74B1 mov esi, [ecx+0x04]
            W32(c.esp + 0x44u, c.esi);  // 002D74B4 mov [esp+0x44], esi
            c.esi = R32(c.ecx + 0x8u);  // 002D74B8 mov esi, [ecx+0x08]
            c.ecx = R32(c.ecx + 0xCu);  // 002D74BB mov ecx, [ecx+0x0C]
            c.xmm[1] = c.xmm[0];  // 002D74BE movaps xmm1, xmm0
            { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002D74C1 shufps xmm1, xmm0, 0xAA
            W32(c.esp + 0x4Cu, c.ecx);  // 002D74C5 mov [esp+0x4C], ecx
            W32(c.esp + 0x48u, c.esi);  // 002D74C9 mov [esp+0x48], esi
            { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002D74CD movaps xmm2, [esp+0x40]
            { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002D74D2 mulps xmm2, xmm1
            c.xmm[1] = c.xmm[0];  // 002D74D5 movaps xmm1, xmm0
            { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 002D74D8 shufps xmm1, xmm0, 0x55
            { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002D74DC mulps xmm3, xmm1
            c.xmm[1] = c.xmm[0];  // 002D74DF movaps xmm1, xmm0
            { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002D74E2 shufps xmm1, xmm0, 0x00
            { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D74E6 movaps xmm0, [esp+0x60]
            c.ecx = c.eax;  // 002D74EB mov ecx, eax
            c.esi = R32(c.ecx);  // 002D74ED mov esi, [ecx]
            { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D74EF mulps xmm0, xmm1
            W32(c.esp + 0xA0u, c.esi);  // 002D74F2 mov [esp+0xA0], esi
            c.esi = R32(c.ecx + 0x4u);  // 002D74F9 mov esi, [ecx+0x04]
            { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002D74FC addps xmm0, xmm3
            { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002D74FF addps xmm0, xmm2
            { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D7502 movaps [esp+0x70], xmm0
            W32(c.esp + 0xA4u, c.esi);  // 002D7507 mov [esp+0xA4], esi
            c.esi = R32(c.ecx + 0x8u);  // 002D750E mov esi, [ecx+0x08]
            c.ecx = R32(c.ecx + 0xCu);  // 002D7511 mov ecx, [ecx+0x0C]
            W32(c.esp + 0xACu, c.ecx);  // 002D7514 mov [esp+0xAC], ecx
            W32(c.esp + 0xA8u, c.esi);  // 002D751B mov [esp+0xA8], esi
            c.ecx = c.edx;  // 002D7522 mov ecx, edx
            c.esi = R32(c.ecx);  // 002D7524 mov esi, [ecx]
            W32(c.esp + 0x120u, c.esi);  // 002D7526 mov [esp+0x120], esi
            c.esi = R32(c.ecx + 0x4u);  // 002D752D mov esi, [ecx+0x04]
            W32(c.esp + 0x124u, c.esi);  // 002D7530 mov [esp+0x124], esi
            c.esi = R32(c.ecx + 0x8u);  // 002D7537 mov esi, [ecx+0x08]
            c.ecx = R32(c.ecx + 0xCu);  // 002D753A mov ecx, [ecx+0x0C]
            W32(c.esp + 0x12Cu, c.ecx);  // 002D753D mov [esp+0x12C], ecx
            W32(c.esp + 0x128u, c.esi);  // 002D7544 mov [esp+0x128], esi
            { uint32_t ea = (uint32_t)(c.esp + 0xE0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D754B movaps xmm0, [esp+0xE0]
            c.ecx = c.ebx;  // 002D7553 mov ecx, ebx
            c.esi = R32(c.ecx);  // 002D7555 mov esi, [ecx]
            W32(c.esp + 0x80u, c.esi);  // 002D7557 mov [esp+0x80], esi
            c.esi = R32(c.ecx + 0x4u);  // 002D755E mov esi, [ecx+0x04]
            W32(c.esp + 0x84u, c.esi);  // 002D7561 mov [esp+0x84], esi
            c.esi = R32(c.ecx + 0x8u);  // 002D7568 mov esi, [ecx+0x08]
            c.ecx = R32(c.ecx + 0xCu);  // 002D756B mov ecx, [ecx+0x0C]
            W32(c.esp + 0x8Cu, c.ecx);  // 002D756E mov [esp+0x8C], ecx
            W32(c.esp + 0x88u, c.esi);  // 002D7575 mov [esp+0x88], esi
            { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002D757C movaps xmm2, [esp+0x80]
            { uint32_t ea = (uint32_t)(c.esp + 0x120u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002D7584 movaps xmm3, [esp+0x120]
            c.ecx = c.eax;  // 002D758C mov ecx, eax
            c.esi = R32(c.ecx);  // 002D758E mov esi, [ecx]
            W32(c.esp + 0x50u, c.esi);  // 002D7590 mov [esp+0x50], esi
            c.esi = R32(c.ecx + 0x4u);  // 002D7594 mov esi, [ecx+0x04]
            W32(c.esp + 0x54u, c.esi);  // 002D7597 mov [esp+0x54], esi
            c.esi = R32(c.ecx + 0x8u);  // 002D759B mov esi, [ecx+0x08]
            c.ecx = R32(c.ecx + 0xCu);  // 002D759E mov ecx, [ecx+0x0C]
            W32(c.esp + 0x5Cu, c.ecx);  // 002D75A1 mov [esp+0x5C], ecx
            W32(c.esp + 0x58u, c.esi);  // 002D75A5 mov [esp+0x58], esi
            c.ecx = c.edx;  // 002D75A9 mov ecx, edx
            c.esi = R32(c.ecx);  // 002D75AB mov esi, [ecx]
            W32(c.esp + 0x30u, c.esi);  // 002D75AD mov [esp+0x30], esi
            c.esi = R32(c.ecx + 0x4u);  // 002D75B1 mov esi, [ecx+0x04]
            c.xmm[1] = c.xmm[0];  // 002D75B4 movaps xmm1, xmm0
            { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002D75B7 shufps xmm1, xmm0, 0xAA
            { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002D75BB mulps xmm2, xmm1
            W32(c.esp + 0x34u, c.esi);  // 002D75BE mov [esp+0x34], esi
            c.esi = R32(c.ecx + 0x8u);  // 002D75C2 mov esi, [ecx+0x08]
            c.ecx = R32(c.ecx + 0xCu);  // 002D75C5 mov ecx, [ecx+0x0C]
            c.xmm[1] = c.xmm[0];  // 002D75C8 movaps xmm1, xmm0
            { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 002D75CB shufps xmm1, xmm0, 0x55
            { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002D75CF mulps xmm3, xmm1
            W32(c.esp + 0x3Cu, c.ecx);  // 002D75D2 mov [esp+0x3C], ecx
            c.xmm[1] = c.xmm[0];  // 002D75D6 movaps xmm1, xmm0
            { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002D75D9 shufps xmm1, xmm0, 0x00
            { uint32_t ea = (uint32_t)(c.esp + 0xA0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D75DD movaps xmm0, [esp+0xA0]
            { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D75E5 mulps xmm0, xmm1
            W32(c.esp + 0x38u, c.esi);  // 002D75E8 mov [esp+0x38], esi
            c.ecx = c.ebx;  // 002D75EC mov ecx, ebx
            c.esi = R32(c.ecx);  // 002D75EE mov esi, [ecx]
            { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002D75F0 addps xmm0, xmm3
            { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002D75F3 movaps xmm3, [esp+0x30]
            { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002D75F8 addps xmm0, xmm2
            W32(c.esp + 0xC0u, c.esi);  // 002D75FB mov [esp+0xC0], esi
            c.esi = R32(c.ecx + 0x4u);  // 002D7602 mov esi, [ecx+0x04]
            { uint32_t ea = (uint32_t)(c.esp + 0x90u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D7605 movaps [esp+0x90], xmm0
            { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D760D movaps xmm0, [esp+0x20]
            W32(c.esp + 0xC4u, c.esi);  // 002D7612 mov [esp+0xC4], esi
            c.esi = R32(c.ecx + 0x8u);  // 002D7619 mov esi, [ecx+0x08]
            c.ecx = R32(c.ecx + 0xCu);  // 002D761C mov ecx, [ecx+0x0C]
            c.xmm[1] = c.xmm[0];  // 002D761F movaps xmm1, xmm0
            { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002D7622 shufps xmm1, xmm0, 0xAA
            W32(c.esp + 0xC8u, c.esi);  // 002D7626 mov [esp+0xC8], esi
            W32(c.esp + 0xCCu, c.ecx);  // 002D762D mov [esp+0xCC], ecx
            { uint32_t ea = (uint32_t)(c.esp + 0xC0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002D7634 movaps xmm2, [esp+0xC0]
            { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002D763C mulps xmm2, xmm1
            c.xmm[1] = c.xmm[0];  // 002D763F movaps xmm1, xmm0
            { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 002D7642 shufps xmm1, xmm0, 0x55
            { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002D7646 mulps xmm3, xmm1
            c.xmm[1] = c.xmm[0];  // 002D7649 movaps xmm1, xmm0
            { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002D764C shufps xmm1, xmm0, 0x00
            { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D7650 movaps xmm0, [esp+0x50]
            { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D7655 mulps xmm0, xmm1
            { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002D7658 addps xmm0, xmm3
            { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002D765B addps xmm0, xmm2
            { uint32_t ea = (uint32_t)(c.esp + 0xB0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D765E movaps [esp+0xB0], xmm0
            c.ecx = R32(c.esp + 0x70u);  // 002D7666 mov ecx, [esp+0x70]
            W32(c.esp + 0x150u, c.ecx);  // 002D766A mov [esp+0x150], ecx
            c.ecx = R32(c.esp + 0x74u);  // 002D7671 mov ecx, [esp+0x74]
            W32(c.esp + 0x154u, c.ecx);  // 002D7675 mov [esp+0x154], ecx
            c.ecx = R32(c.esp + 0x78u);  // 002D767C mov ecx, [esp+0x78]
            W32(c.esp + 0x158u, c.ecx);  // 002D7680 mov [esp+0x158], ecx
            c.ecx = R32(c.esp + 0x7Cu);  // 002D7687 mov ecx, [esp+0x7C]
            W32(c.esp + 0x15Cu, c.ecx);  // 002D768B mov [esp+0x15C], ecx
            c.ecx = R32(c.esp + 0x90u);  // 002D7692 mov ecx, [esp+0x90]
            W32(c.esp + 0x160u, c.ecx);  // 002D7699 mov [esp+0x160], ecx
            c.ecx = R32(c.esp + 0x94u);  // 002D76A0 mov ecx, [esp+0x94]
            W32(c.esp + 0x164u, c.ecx);  // 002D76A7 mov [esp+0x164], ecx
            c.ecx = R32(c.esp + 0x98u);  // 002D76AE mov ecx, [esp+0x98]
            W32(c.esp + 0x168u, c.ecx);  // 002D76B5 mov [esp+0x168], ecx
            c.ecx = R32(c.esp + 0x9Cu);  // 002D76BC mov ecx, [esp+0x9C]
            W32(c.esp + 0x16Cu, c.ecx);  // 002D76C3 mov [esp+0x16C], ecx
            c.ecx = R32(c.esp + 0xB0u);  // 002D76CA mov ecx, [esp+0xB0]
            W32(c.esp + 0x170u, c.ecx);  // 002D76D1 mov [esp+0x170], ecx
            c.ecx = R32(c.esp + 0xB4u);  // 002D76D8 mov ecx, [esp+0xB4]
            W32(c.esp + 0x174u, c.ecx);  // 002D76DF mov [esp+0x174], ecx
            c.ecx = R32(c.esp + 0xB8u);  // 002D76E6 mov ecx, [esp+0xB8]
            W32(c.esp + 0x178u, c.ecx);  // 002D76ED mov [esp+0x178], ecx
            c.ecx = R32(c.esp + 0xBCu);  // 002D76F4 mov ecx, [esp+0xBC]
            W32(c.esp + 0x17Cu, c.ecx);  // 002D76FB mov [esp+0x17C], ecx
            c.ecx = 0xCu;  // 002D7702 mov ecx, 0x0C
            c.esi = c.esp + 0x150u;  // 002D7707 lea esi, [esp+0x150]
            x86_rep_movs(c, kernel::g_base, 4);  // 002D770E rep movsd
            c.ecx = c.eax;  // 002D7710 mov ecx, eax
            c.esi = R32(c.ecx);  // 002D7712 mov esi, [ecx]
            W32(c.esp + 0x110u, c.esi);  // 002D7714 mov [esp+0x110], esi
            c.esi = R32(c.ecx + 0x4u);  // 002D771B mov esi, [ecx+0x04]
            W32(c.esp + 0x114u, c.esi);  // 002D771E mov [esp+0x114], esi
            c.esi = R32(c.ecx + 0x8u);  // 002D7725 mov esi, [ecx+0x08]
            c.ecx = R32(c.ecx + 0xCu);  // 002D7728 mov ecx, [ecx+0x0C]
            W32(c.esp + 0x11Cu, c.ecx);  // 002D772B mov [esp+0x11C], ecx
            c.ecx = R32(c.edx);  // 002D7732 mov ecx, [edx]
            W32(c.esp + 0xF0u, c.ecx);  // 002D7734 mov [esp+0xF0], ecx
            c.ecx = R32(c.edx + 0x4u);  // 002D773B mov ecx, [edx+0x04]
            W32(c.esp + 0xF4u, c.ecx);  // 002D773E mov [esp+0xF4], ecx
            c.ecx = R32(c.edx + 0x8u);  // 002D7745 mov ecx, [edx+0x08]
            c.edx = R32(c.edx + 0xCu);  // 002D7748 mov edx, [edx+0x0C]
            W32(c.esp + 0xF8u, c.ecx);  // 002D774B mov [esp+0xF8], ecx
            c.ecx = R32(c.ebx);  // 002D7752 mov ecx, [ebx]
            W32(c.esp + 0xFCu, c.edx);  // 002D7754 mov [esp+0xFC], edx
            c.edx = R32(c.ebx + 0x4u);  // 002D775B mov edx, [ebx+0x04]
            { uint32_t ea = (uint32_t)(c.esp + 0xF0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002D775E movaps xmm3, [esp+0xF0]
            W32(c.esp + 0xD0u, c.ecx);  // 002D7766 mov [esp+0xD0], ecx
            c.ecx = R32(c.ebx + 0x8u);  // 002D776D mov ecx, [ebx+0x08]
            W32(c.esp + 0xD4u, c.edx);  // 002D7770 mov [esp+0xD4], edx
            c.edx = R32(c.ebx + 0xCu);  // 002D7777 mov edx, [ebx+0x0C]
            c.eax = c.eax + 0x30u;  // 002D777A add eax, 0x30
            W32(c.esp + 0xD8u, c.ecx);  // 002D777D mov [esp+0xD8], ecx
            c.ecx = R32(c.eax);  // 002D7784 mov ecx, [eax]
            W32(c.esp + 0xDCu, c.edx);  // 002D7786 mov [esp+0xDC], edx
            c.edx = R32(c.eax + 0x4u);  // 002D778D mov edx, [eax+0x04]
            { uint32_t ea = (uint32_t)(c.esp + 0xD0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002D7790 movaps xmm2, [esp+0xD0]
            W32(c.esp + 0x130u, c.ecx);  // 002D7798 mov [esp+0x130], ecx
            c.ecx = R32(c.eax + 0x8u);  // 002D779F mov ecx, [eax+0x08]
            W32(c.esp + 0x134u, c.edx);  // 002D77A2 mov [esp+0x134], edx
            c.edx = R32(c.eax + 0xCu);  // 002D77A9 mov edx, [eax+0x0C]
            c.eax = R32(c.esp + 0x18u);  // 002D77AC mov eax, [esp+0x18]
            { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D77B0 movaps xmm0, [eax]
            c.xmm[1] = c.xmm[0];  // 002D77B3 movaps xmm1, xmm0
            { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002D77B6 shufps xmm1, xmm0, 0xAA
            { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002D77BA mulps xmm2, xmm1
            c.xmm[1] = c.xmm[0];  // 002D77BD movaps xmm1, xmm0
            { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 002D77C0 shufps xmm1, xmm0, 0x55
            { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002D77C4 mulps xmm3, xmm1
            c.xmm[1] = c.xmm[0];  // 002D77C7 movaps xmm1, xmm0
            { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002D77CA shufps xmm1, xmm0, 0x00
            W32(c.esp + 0x118u, c.esi);  // 002D77CE mov [esp+0x118], esi
            { uint32_t ea = (uint32_t)(c.esp + 0x110u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D77D5 movaps xmm0, [esp+0x110]
            { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D77DD mulps xmm0, xmm1
            W32(c.esp + 0x138u, c.ecx);  // 002D77E0 mov [esp+0x138], ecx
            W32(c.esp + 0x13Cu, c.edx);  // 002D77E7 mov [esp+0x13C], edx
            { uint32_t ea = (uint32_t)(c.esp + 0x130u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D77EE movaps xmm1, [esp+0x130]
            { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002D77F6 addps xmm1, xmm0
            { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002D77F9 addps xmm1, xmm3
            { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002D77FC addps xmm1, xmm2
            { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002D77FF movups [eax], xmm1
            c.ecx = c.eax - 0x30u;  // 002D7802 lea ecx, [eax-0x30]
            CallAt(c, 0x002CEDE0, 0x002D780A);  // 002D7805 call 0x002CEDE0
            c.eax = R32(c.esp + 0x14u);  // 002D780A mov eax, [esp+0x14]
            c.ecx = R32(c.ebp + 0xCu);  // 002D780E mov ecx, [ebp+0x0C]
            c.edx = R32(c.ebp + 0x8u);  // 002D7811 mov edx, [ebp+0x08]
            Push(c, c.eax);  // 002D7814 push eax
            Push(c, c.ecx);  // 002D7815 push ecx
            Push(c, c.edx);  // 002D7816 push edx
            CallAt(c, 0x002D7310, 0x002D781C);  // 002D7817 call 0x002D7310
            c.eax = R32(c.ebp + 0x10u);  // 002D781C mov eax, [ebp+0x10]
            c.ebx = R32(c.ebp + 0x8u);  // 002D781F mov ebx, [ebp+0x08]
            c.esi = R32(c.esp + 0x24u);  // 002D7822 mov esi, [esp+0x24]
            c.edx = R32(c.esp + 0x20u);  // 002D7826 mov edx, [esp+0x20]
            c.esp = c.esp + 0xCu;  // 002D782A add esp, 0x0C
        }
        c.edx = c.edx + 1u;  // 002D782D inc edx
        W32(c.esp + 0x14u, c.edx);  // 002D782E mov [esp+0x14], edx
        c.esi = c.esi + 0x40u;  // 002D7832 add esi, 0x40
        goto loc_002D735D;  // 002D7835 jmp 0x002D735D
    }
    c.edi = Pop(c);  // 002D783A pop edi
    c.esi = Pop(c);  // 002D783B pop esi
    c.ebx = Pop(c);  // 002D783C pop ebx
    c.esp = c.ebp;  // 002D783D mov esp, ebp
    c.ebp = Pop(c);  // 002D783F pop ebp
    return Ret(c);  // 002D7840 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002D7310) { decomp::exact::XModel_CalcBoneChildrenOrtho(ctx); }

// the object in edi
DECOMP_FUNC(002C9B30) {
    decomp::DObj_DebugDrawAnimTrees(ctx.edi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// ---- from dobj_skel.cpp ----
// Every model's skeleton of an object rebuilt (DObj_UpdateSkeletons, 0x2DF880): a model with an anim tree is posed
// through it into its clip state and the generic NAL pose (moved under the bone it hangs from), a model without one
// takes its base pose (XModel_CalcSkeleton). An owner entity with flag 0x1000000 then takes the root motion: into its
// tag link's local matrix (+0x3cc), straight from the anim tree when the pose changed, accumulated in its record
// (+0x3d4), or applied to its own axis and origin. Written instruction for instruction in the game's frame, with the
// game's registers at every call (the callees read registers and frame slots) and on every exit.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The object: +0 each model's anim tree, +0x20 the bone matrices (0x40 bytes each from +0x30; a model's first is
// +0x60 + model, the bone it hangs from +0x58 + model, 0xff none), +0x2e the model count, +0x34 the clip states'
// owner, +0x38 the models, +0x68 each model's clip state, +0x88 the owner entity, +0x90/+0x94 the level of detail.
// A model: +0x24 its LODs (the first one it has holds the parts at +8: +0x10 the bone count, +0x38 the skeleton
// record, type word [0x903fdc]).
namespace decomp {
namespace {

using namespace decomp::regs;

constexpr uint32_t kSkelType = 0x00903FDC;  // the type word of a valid skeleton record or clip
constexpr uint32_t kCurTree = 0x00928588;   // the anim tree being posed
constexpr uint32_t kOne = 0x0083EB20;       // 1.0
constexpr uint32_t kRsqrtA = 0x0082E660;    // Newton step: (a - x r r) r b
constexpr uint32_t kRsqrtB = 0x0082E670;

constexpr uint32_t kAnimName_Set = 0x00011060;          // ecx the record, the name (ret 4)
constexpr uint32_t kNAL_FindSkeleton = 0x0008E0D0;      // (name record)
constexpr uint32_t kAnim_CreateClipState = 0x0001DB80;  // eax the owner, (skeleton)
constexpr uint32_t kAnimTree_CalcPose = 0x002BEB60;     // (0, tree, clip, 1, 0, lod)
constexpr uint32_t kNAL_EvaluatePose = 0x000886F0;      // ecx the clip's skeleton, (clip, matrices, index), ret 0xc
constexpr uint32_t kXModel_TransformBones = 0x00242540;  // (model, matrices, parent)
constexpr uint32_t kXModel_CalcSkeleton = 0x0023DF00;    // (model, matrices, parent or 0)
constexpr uint32_t kDObj_GetAnimRootTransform = 0x002B7BA0;  // (out, obj)
constexpr uint32_t kQuatPos_ToMatrix = 0x0001CBE0;       // eax out, ecx in
constexpr uint32_t kTransform_Multiply = 0x0001CAE0;     // (out, a, b)
constexpr uint32_t kMat44_Multiply = 0x0001C5B0;         // ecx a, (out, b), ret 8
constexpr uint32_t kTagLink_Matrix = 0x002DF3E0;         // eax the entity, (out)
constexpr uint32_t kMatrixMultiply43 = 0x002954A0;       // eax a, edx out, (b)
constexpr uint32_t kAxisToAngles = 0x002A27F0;           // eax angles, ecx axes (3x3)
constexpr uint32_t kMatrixToAngles = 0x002A26A0;         // eax angles, ecx matrix (4x4)
constexpr uint32_t kAnglesToAxis = 0x002A4610;           // eax angles, (axes)
constexpr uint32_t kG_SetOrigin = 0x002B7730;            // eax the entity, ecx the origin
constexpr uint32_t kG_SetAngle = 0x002B7690;             // eax the entity, ecx the angles

// The frame, from S = esp once ebx, esi and edi are pushed (16-aligned).
constexpr uint32_t kPoseChanged = 0x13;  // byte: AnimTree_CalcPose's al
constexpr uint32_t kModel = 0x14;        // the model's index
constexpr uint32_t kClip = 0x18;         // the model's clip state when valid, else 0
constexpr uint32_t kSlot = 0x1C;         // &obj->models[model]
constexpr uint32_t kBones = 0x20;        // the object's bone matrices
constexpr uint32_t kOrigin = 0x24;
constexpr uint32_t kRoot = 0x30;         // the root motion {quaternion, position}
constexpr uint32_t kAngles = 0x94;
constexpr uint32_t kScratch = 0xA0;      // the normalize's 16 bytes
constexpr uint32_t kName = 0x160;        // the skeleton's name record

}  // namespace

}  // namespace

// the object on the stack (cdecl)
namespace decomp::exact {
// cdecl (obj). Enters with esp at the return address, leaves with it there again (the wrapper's ret).
static void DObj_UpdateSkeletons(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002DF880 push ebp
    c.ebp = c.esp;  // 002DF881 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002DF883 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2E4u;  // 002DF886 sub esp, 0x2E4
    Push(c, c.ebx);  // 002DF88C push ebx
    Push(c, c.esi);  // 002DF88D push esi
    Push(c, c.edi);  // 002DF88E push edi
    c.edi = R32(c.ebp + 0x8u);  // 002DF88F mov edi, [ebp+0x08]
    c.eax = R32(c.edi + 0x20u);  // 002DF892 mov eax, [edi+0x20]
    ua = c.eax;
    W32(c.esp + 0x20u, c.eax);  // 002DF897 mov [esp+0x20], eax
    if (ua == 0) goto loc_002E0192;  // 002DF89B jz 0x002E0192
    c.ebx = R32(c.edi + 0x88u);  // 002DF8A1 mov ebx, [edi+0x88]
    if (c.ebx != 0) {  // 002DF8A9 jz 0x002DF8C9
        if ((R32(c.ebx + 0x2A4u) & 0x80400000u) != 0) goto loc_002E0192;  // 002DF8B5 jnz 0x002E0192
        c.eax = R32(c.ebx + 0x3B0u);  // 002DF8BB mov eax, [ebx+0x3B0]
        if (c.eax != 0) goto loc_002E0192;  // 002DF8C3 jnz 0x002E0192
    }
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x2Eu)));  // 002DF8C9 mov al, byte ptr [edi+0x2E]
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x14u, 0x0u);  // 002DF8CE mov dword ptr [esp+0x14], 0x00
    if (int8_t(ua) == 0) goto loc_002E0192;  // 002DF8D6 jbe 0x002E0192
    c.edi = c.edi + 0x38u;  // 002DF8DC add edi, 0x38
    W32(c.esp + 0x1Cu, c.edi);  // 002DF8DF mov [esp+0x1C], edi
loc_002DF8E3:
    c.edx = R32(c.edi);  // 002DF8E3 mov edx, [edi]
    c.esi = R32(c.edx + 0x24u);  // 002DF8E5 mov esi, [edx+0x24]
    c.eax = c.edx + 0x24u;  // 002DF8E8 lea eax, [edx+0x24]
    c.ecx = 0u;  // 002DF8EB xor ecx, ecx
    if (c.esi != 0) goto loc_002DF8FC;  // 002DF8EF jnz 0x002DF8FC
loc_002DF8F1:
    c.esi = R32(c.eax + 0x4u);  // 002DF8F1 mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 002DF8F4 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 002DF8F7 inc ecx
    if (c.esi == 0) goto loc_002DF8F1;  // 002DF8FA jz 0x002DF8F1
loc_002DF8FC:
    c.eax = R32(c.edx + c.ecx * 4 + 0x24u);  // 002DF8FC mov eax, [edx+ecx*4+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 002DF900 mov ecx, [eax+0x08]
    c.eax = R32(c.ecx + 0x38u);  // 002DF903 mov eax, [ecx+0x38]
    if (c.eax == 0) goto loc_002DF918;  // 002DF908 jz 0x002DF918
    c.edx = R32(c.eax);  // 002DF90A mov edx, [eax]
    if (c.edx != R32(0x903FDCu)) goto loc_002DF918;  // 002DF912 jnz 0x002DF918
    c.esi = c.eax;  // 002DF914 mov esi, eax
    goto loc_002DF91A;  // 002DF916 jmp 0x002DF91A
loc_002DF918:
    c.esi = 0u;  // 002DF918 xor esi, esi
loc_002DF91A:
    c.eax = R32(c.edi - 0x38u);  // 002DF91A mov eax, [edi-0x38]
    if (c.eax == 0) goto loc_002E0136;  // 002DF91F jz 0x002E0136
    if (c.ebx == 0) goto loc_002DF948;  // 002DF927 jz 0x002DF948
    c.ecx = R32(c.ebx + 0x248u);  // 002DF929 mov ecx, [ebx+0x248]
    if (c.ecx == 0) {  // 002DF931 jnz 0x002DF93D
        c.ecx = R32(c.ebx + 0x24Cu);  // 002DF933 mov ecx, [ebx+0x24C]
        if (c.ecx == 0) goto loc_002DF948;  // 002DF93B jz 0x002DF948
    }
    c.ecx = R32(c.eax + 0x14u);  // 002DF93D mov ecx, [eax+0x14]
    if (c.ecx == 0) goto loc_002E0136;  // 002DF942 jz 0x002E0136
loc_002DF948:
    c.ecx = R32(c.eax + 0x14u);  // 002DF948 mov ecx, [eax+0x14]
    if (c.ecx == 0) goto loc_002E0173;  // 002DF94D jz 0x002E0173
    if (c.esi != 0) goto loc_002DF9DC;  // 002DF955 jnz 0x002DF9DC
    Push(c, 0x832A28u);  // 002DF95B push 0x832A28
    c.ecx = c.esp + 0x164u;  // 002DF960 lea ecx, [esp+0x164]
    CallAt(c, 0x00011060, 0x002DF96C);  // 002DF967 call 0x00011060
    c.edx = R32(c.edi);  // 002DF96C mov edx, [edi]
    c.esi = R32(c.edx + 0x24u);  // 002DF96E mov esi, [edx+0x24]
    c.ecx = c.edx + 0x24u;  // 002DF971 lea ecx, [edx+0x24]
    c.eax = 0u;  // 002DF974 xor eax, eax
    if (c.esi != 0) goto loc_002DF98B;  // 002DF978 jnz 0x002DF98B
    c.ebx = c.ebx;  // 002DF97A lea ebx, [ebx]
loc_002DF980:
    c.esi = R32(c.ecx + 0x4u);  // 002DF980 mov esi, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 002DF983 add ecx, 0x04
    c.eax = c.eax + 1u;  // 002DF986 inc eax
    if (c.esi == 0) goto loc_002DF980;  // 002DF989 jz 0x002DF980
loc_002DF98B:
    c.eax = R32(c.edx + c.eax * 4 + 0x24u);  // 002DF98B mov eax, [edx+eax*4+0x24]
    c.esi = R32(c.eax + 0x8u);  // 002DF98F mov esi, [eax+0x08]
    c.ecx = c.esp + 0x160u;  // 002DF992 lea ecx, [esp+0x160]
    Push(c, c.ecx);  // 002DF999 push ecx
    CallAt(c, 0x0008E0D0, 0x002DF99F);  // 002DF99A call 0x0008E0D0
    W32(c.esi + 0x38u, c.eax);  // 002DF99F mov [esi+0x38], eax
    c.edx = R32(c.edi);  // 002DF9A2 mov edx, [edi]
    c.esi = R32(c.edx + 0x24u);  // 002DF9A4 mov esi, [edx+0x24]
    c.ecx = c.edx + 0x24u;  // 002DF9A7 lea ecx, [edx+0x24]
    c.esp = c.esp + 0x4u;  // 002DF9AA add esp, 0x04
    c.eax = 0u;  // 002DF9AD xor eax, eax
    if (c.esi != 0) goto loc_002DF9BE;  // 002DF9B1 jnz 0x002DF9BE
loc_002DF9B3:
    c.esi = R32(c.ecx + 0x4u);  // 002DF9B3 mov esi, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 002DF9B6 add ecx, 0x04
    c.eax = c.eax + 1u;  // 002DF9B9 inc eax
    if (c.esi == 0) goto loc_002DF9B3;  // 002DF9BC jz 0x002DF9B3
loc_002DF9BE:
    c.edx = R32(c.edx + c.eax * 4 + 0x24u);  // 002DF9BE mov edx, [edx+eax*4+0x24]
    c.eax = R32(c.edx + 0x8u);  // 002DF9C2 mov eax, [edx+0x08]
    c.eax = R32(c.eax + 0x38u);  // 002DF9C5 mov eax, [eax+0x38]
    if (c.eax == 0) goto loc_002DF9DA;  // 002DF9CA jz 0x002DF9DA
    c.ecx = R32(0x903FDCu);  // 002DF9CC mov ecx, [0x00903FDC]
    if (R32(c.eax) != c.ecx) goto loc_002DF9DA;  // 002DF9D4 jnz 0x002DF9DA
    c.esi = c.eax;  // 002DF9D6 mov esi, eax
    goto loc_002DF9DC;  // 002DF9D8 jmp 0x002DF9DC
loc_002DF9DA:
    c.esi = 0u;  // 002DF9DA xor esi, esi
loc_002DF9DC:
    c.eax = R32(c.edi + 0x30u);  // 002DF9DC mov eax, [edi+0x30]
    if (c.eax == 0) {  // 002DF9E1 jnz 0x002DF9F5
        c.edx = R32(c.ebp + 0x8u);  // 002DF9E3 mov edx, [ebp+0x08]
        c.eax = R32(c.edx + 0x34u);  // 002DF9E6 mov eax, [edx+0x34]
        Push(c, c.esi);  // 002DF9E9 push esi
        CallAt(c, 0x0001DB80, 0x002DF9EF);  // 002DF9EA call 0x0001DB80
        c.esp = c.esp + 0x4u;  // 002DF9EF add esp, 0x04
        W32(c.edi + 0x30u, c.eax);  // 002DF9F2 mov [edi+0x30], eax
    }
    c.eax = R32(c.edi - 0x38u);  // 002DF9F5 mov eax, [edi-0x38]
    W32(0x928588u, c.eax);  // 002DF9F8 mov [0x00928588], eax
    c.eax = R32(c.edi + 0x30u);  // 002DF9FD mov eax, [edi+0x30]
    if (c.eax == 0) goto loc_002DFA18;  // 002DFA02 jz 0x002DFA18
    c.ecx = R32(c.eax);  // 002DFA04 mov ecx, [eax]
    if (c.ecx == 0) goto loc_002DFA18;  // 002DFA08 jz 0x002DFA18
    c.edx = R32(0x903FDCu);  // 002DFA0A mov edx, [0x00903FDC]
    ua = R32(c.ecx); ub = c.edx;
    W32(c.esp + 0x18u, c.eax);  // 002DFA12 mov [esp+0x18], eax
    if (ua == ub) goto loc_002DFA20;  // 002DFA16 jz 0x002DFA20
loc_002DFA18:
    W32(c.esp + 0x18u, 0x0u);  // 002DFA18 mov dword ptr [esp+0x18], 0x00
loc_002DFA20:
    c.eax = R32(0x928588u);  // 002DFA20 mov eax, [0x00928588]
    ua = c.eax;
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 002DFA27 mov byte ptr [esp+0x13], 0x00
    if (ua != 0) {  // 002DFA2C jz 0x002DFA60
        c.ecx = R32(c.ebp + 0x8u);  // 002DFA2E mov ecx, [ebp+0x08]
        c.eax = R32(c.ecx + 0x94u);  // 002DFA31 mov eax, [ecx+0x94]
        if (int32_t(c.eax) < 0) {  // 002DFA39 jnl 0x002DFA41
            c.eax = R32(c.ecx + 0x90u);  // 002DFA3B mov eax, [ecx+0x90]
        }
        Push(c, c.eax);  // 002DFA41 push eax
        c.eax = R32(c.esp + 0x1Cu);  // 002DFA42 mov eax, [esp+0x1C]
        Push(c, 0x0u);  // 002DFA46 push 0x00
        Push(c, 0x1u);  // 002DFA48 push 0x01
        c.esi = c.esi + 0xC8u;  // 002DFA4A add esi, 0xC8
        Push(c, c.esi);  // 002DFA50 push esi
        Push(c, c.eax);  // 002DFA51 push eax
        Push(c, 0x0u);  // 002DFA52 push 0x00
        CallAt(c, 0x002BEB60, 0x002DFA59);  // 002DFA54 call 0x002BEB60
        c.esp = c.esp + 0x18u;  // 002DFA59 add esp, 0x18
        W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 002DFA5C mov byte ptr [esp+0x13], al
    }
    c.edi = R32(c.edi);  // 002DFA60 mov edi, [edi]
    c.esi = R32(c.edi + 0x24u);  // 002DFA62 mov esi, [edi+0x24]
    c.eax = c.edi + 0x24u;  // 002DFA65 lea eax, [edi+0x24]
    c.edx = 0u;  // 002DFA68 xor edx, edx
    if (c.esi != 0) goto loc_002DFA79;  // 002DFA6C jnz 0x002DFA79
    c.ecx = c.eax;  // 002DFA6E mov ecx, eax
loc_002DFA70:
    c.ecx = c.ecx + 0x4u;  // 002DFA70 add ecx, 0x04
    c.edx = c.edx + 1u;  // 002DFA73 inc edx
    if (R32(c.ecx) == 0x0u) goto loc_002DFA70;  // 002DFA77 jz 0x002DFA70
loc_002DFA79:
    c.ecx = R32(c.edi + c.edx * 4 + 0x24u);  // 002DFA79 mov ecx, [edi+edx*4+0x24]
    c.edx = R32(c.ecx + 0x8u);  // 002DFA7D mov edx, [ecx+0x08]
    if (c.edx == 0) goto loc_002DFAA7;  // 002DFA82 jz 0x002DFAA7
    c.ecx = 0u;  // 002DFA84 xor ecx, ecx
    if (c.esi != 0) goto loc_002DFA9B;  // 002DFA88 jnz 0x002DFA9B
    c.ebx = c.ebx;  // 002DFA8A lea ebx, [ebx]
loc_002DFA90:
    c.edx = R32(c.eax + 0x4u);  // 002DFA90 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 002DFA93 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 002DFA96 inc ecx
    if (c.edx == 0) goto loc_002DFA90;  // 002DFA99 jz 0x002DFA90
loc_002DFA9B:
    c.edx = R32(c.edi + c.ecx * 4 + 0x24u);  // 002DFA9B mov edx, [edi+ecx*4+0x24]
    c.eax = R32(c.edx + 0x8u);  // 002DFA9F mov eax, [edx+0x08]
    c.edx = R32(c.eax + 0x10u);  // 002DFAA2 mov edx, [eax+0x10]
    goto loc_002DFAA9;  // 002DFAA5 jmp 0x002DFAA9
loc_002DFAA7:
    c.edx = 0u;  // 002DFAA7 xor edx, edx
loc_002DFAA9:
    c.ecx = R32(c.esp + 0x18u);  // 002DFAA9 mov ecx, [esp+0x18]
    c.eax = R32(c.esp + 0x18u);  // 002DFAAD mov eax, [esp+0x18]
    c.ecx = R32(c.ecx);  // 002DFAB1 mov ecx, [ecx]
    c.eax = R32(c.eax + 0x4u);  // 002DFAB3 mov eax, [eax+0x04]
    c.edi = R32(c.ecx + 0x64u);  // 002DFAB6 mov edi, [ecx+0x64]
    c.esi = c.eax + c.eax * 4;  // 002DFAB9 lea esi, [eax+eax*4]
    if (c.edx < R32(c.edi + c.esi * 4)) goto loc_002DFB2A;  // 002DFABF jb 0x002DFB2A
    c.edi = R32(c.ebp + 0x8u);  // 002DFAC1 mov edi, [ebp+0x08]
    c.edx = R32(c.esp + 0x14u);  // 002DFAC4 mov edx, [esp+0x14]
    SetLow8(c.edx, uint32_t(R8(c.edx + c.edi * 1 + 0x58u)));  // 002DFAC8 mov dl, byte ptr [edx+edi*1+0x58]
    c.edi = R32(c.esp + 0x20u);  // 002DFACC mov edi, [esp+0x20]
    c.esi = 0u;  // 002DFAD0 xor esi, esi
    if ((c.edx & 0xFF) != 0xFFu) {  // 002DFAD5 jz 0x002DFAE1
        c.edx = (c.edx & 0xFF);  // 002DFAD7 movzx edx, dl
        c.edx = c.edx << 6u;  // 002DFADA shl edx, 0x06
        c.esi = c.edx + c.edi * 1 + 0x30u;  // 002DFADD lea esi, [edx+edi*1+0x30]
    }
    c.edx = R32(c.ebp + 0x8u);  // 002DFAE1 mov edx, [ebp+0x08]
    Push(c, c.eax);  // 002DFAE4 push eax
    c.eax = R32(c.esp + 0x18u);  // 002DFAE5 mov eax, [esp+0x18]
    c.eax = uint32_t(R8(c.eax + c.edx * 1 + 0x60u));  // 002DFAE9 movzx eax, byte ptr [eax+edx*1+0x60]
    c.eax = c.eax << 6u;  // 002DFAEE shl eax, 0x06
    c.edx = c.eax + c.edi * 1 + 0x30u;  // 002DFAF1 lea edx, [eax+edi*1+0x30]
    c.eax = R32(c.esp + 0x1Cu);  // 002DFAF5 mov eax, [esp+0x1C]
    Push(c, c.edx);  // 002DFAF9 push edx
    Push(c, c.eax);  // 002DFAFA push eax
    CallAt(c, 0x000886F0, 0x002DFB00);  // 002DFAFB call 0x000886F0
    if (c.esi == 0) goto loc_002DFB2A;  // 002DFB02 jz 0x002DFB2A
    c.ecx = R32(c.esp + 0x14u);  // 002DFB04 mov ecx, [esp+0x14]
    c.edx = R32(c.ebp + 0x8u);  // 002DFB08 mov edx, [ebp+0x08]
    c.eax = uint32_t(R8(c.ecx + c.edx * 1 + 0x60u));  // 002DFB0B movzx eax, byte ptr [ecx+edx*1+0x60]
    c.eax = c.eax << 6u;  // 002DFB10 shl eax, 0x06
    c.ecx = c.eax + c.edi * 1 + 0x30u;  // 002DFB13 lea ecx, [eax+edi*1+0x30]
    c.edi = R32(c.esp + 0x1Cu);  // 002DFB17 mov edi, [esp+0x1C]
    c.edx = R32(c.edi);  // 002DFB1B mov edx, [edi]
    Push(c, c.esi);  // 002DFB1D push esi
    Push(c, c.ecx);  // 002DFB1E push ecx
    Push(c, c.edx);  // 002DFB1F push edx
    CallAt(c, 0x00242540, 0x002DFB25);  // 002DFB20 call 0x00242540
    c.esp = c.esp + 0xCu;  // 002DFB25 add esp, 0x0C
    goto loc_002DFB2E;  // 002DFB28 jmp 0x002DFB2E
loc_002DFB2A:
    c.edi = R32(c.esp + 0x1Cu);  // 002DFB2A mov edi, [esp+0x1C]
loc_002DFB2E:
    if (c.ebx == 0) goto loc_002E0173;  // 002DFB30 jz 0x002E0173
    if ((R32(c.ebx + 0x2A4u) & 0x1000000u) == 0) goto loc_002E0173;  // 002DFB40 jz 0x002E0173
    c.eax = R32(c.ebx + 0x3CCu);  // 002DFB46 mov eax, [ebx+0x3CC]
    if (c.eax != 0) {  // 002DFB4E jz 0x002DFD8B
        c.eax = R32(c.ebp + 0x8u);  // 002DFB54 mov eax, [ebp+0x08]
        Push(c, c.eax);  // 002DFB57 push eax
        c.ecx = c.esp + 0x34u;  // 002DFB58 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 002DFB5C push ecx
        CallAt(c, 0x002B7BA0, 0x002DFB62);  // 002DFB5D call 0x002B7BA0
        c.esp = c.esp + 0x8u;  // 002DFB62 add esp, 0x08
        c.ecx = c.esp + 0x30u;  // 002DFB65 lea ecx, [esp+0x30]
        c.eax = c.esp + 0x270u;  // 002DFB69 lea eax, [esp+0x270]
        CallAt(c, 0x0001CBE0, 0x002DFB75);  // 002DFB70 call 0x0001CBE0
        c.eax = R32(c.ebx + 0x3CCu);  // 002DFB75 mov eax, [ebx+0x3CC]
        c.xmm[0] = X86Xmm{};  // 002DFB7B xorps xmm0, xmm0
        W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 002DFB7E movss [esp+0x7C], xmm0
        W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 002DFB84 movss [esp+0x6C], xmm0
        W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 002DFB8A movss [esp+0x5C], xmm0
        LoadSS(c, 0, R32(0x83EB20u));  // 002DFB90 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 002DFB98 movss [esp+0x8C], xmm0
        LoadSS(c, 0, R32(c.eax + 0x10u));  // 002DFBA1 movss xmm0, dword ptr [eax+0x10]
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 002DFBA6 movss [esp+0x50], xmm0
        LoadSS(c, 0, R32(c.eax + 0x14u));  // 002DFBAC movss xmm0, dword ptr [eax+0x14]
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 002DFBB1 movss [esp+0x54], xmm0
        LoadSS(c, 0, R32(c.eax + 0x18u));  // 002DFBB7 movss xmm0, dword ptr [eax+0x18]
        W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 002DFBBC movss [esp+0x58], xmm0
        LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 002DFBC2 movss xmm0, dword ptr [eax+0x1C]
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 002DFBC7 movss [esp+0x60], xmm0
        LoadSS(c, 0, R32(c.eax + 0x20u));  // 002DFBCD movss xmm0, dword ptr [eax+0x20]
        W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 002DFBD2 movss [esp+0x64], xmm0
        LoadSS(c, 0, R32(c.eax + 0x24u));  // 002DFBD8 movss xmm0, dword ptr [eax+0x24]
        W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 002DFBDD movss [esp+0x68], xmm0
        LoadSS(c, 0, R32(c.eax + 0x28u));  // 002DFBE3 movss xmm0, dword ptr [eax+0x28]
        W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 002DFBE8 movss [esp+0x70], xmm0
        LoadSS(c, 0, R32(c.eax + 0x2Cu));  // 002DFBEE movss xmm0, dword ptr [eax+0x2C]
        W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 002DFBF3 movss [esp+0x74], xmm0
        LoadSS(c, 0, R32(c.eax + 0x30u));  // 002DFBF9 movss xmm0, dword ptr [eax+0x30]
        W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 002DFBFE movss [esp+0x78], xmm0
        LoadSS(c, 0, R32(c.eax + 0x34u));  // 002DFC04 movss xmm0, dword ptr [eax+0x34]
        W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 002DFC09 movss [esp+0x80], xmm0
        LoadSS(c, 0, R32(c.eax + 0x38u));  // 002DFC12 movss xmm0, dword ptr [eax+0x38]
        W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 002DFC17 movss [esp+0x84], xmm0
        LoadSS(c, 0, R32(c.eax + 0x3Cu));  // 002DFC20 movss xmm0, dword ptr [eax+0x3C]
        c.edx = c.esp + 0x270u;  // 002DFC25 lea edx, [esp+0x270]
        Push(c, c.edx);  // 002DFC2C push edx
        c.eax = c.esp + 0x2B4u;  // 002DFC2D lea eax, [esp+0x2B4]
        Push(c, c.eax);  // 002DFC34 push eax
        c.ecx = c.esp + 0x58u;  // 002DFC35 lea ecx, [esp+0x58]
        W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 002DFC39 movss [esp+0x90], xmm0
        CallAt(c, 0x0001C5B0, 0x002DFC47);  // 002DFC42 call 0x0001C5B0
        c.ecx = R32(c.ebx + 0x3CCu);  // 002DFC47 mov ecx, [ebx+0x3CC]
        LoadSS(c, 0, R32(c.esp + 0x50u));  // 002DFC4D movss xmm0, dword ptr [esp+0x50]
        W32(c.ecx + 0x10u, c.xmm[0].u[0]);  // 002DFC53 movss [ecx+0x10], xmm0
        c.edx = R32(c.ebx + 0x3CCu);  // 002DFC58 mov edx, [ebx+0x3CC]
        LoadSS(c, 0, R32(c.esp + 0x54u));  // 002DFC5E movss xmm0, dword ptr [esp+0x54]
        W32(c.edx + 0x14u, c.xmm[0].u[0]);  // 002DFC64 movss [edx+0x14], xmm0
        c.eax = R32(c.ebx + 0x3CCu);  // 002DFC69 mov eax, [ebx+0x3CC]
        LoadSS(c, 0, R32(c.esp + 0x58u));  // 002DFC6F movss xmm0, dword ptr [esp+0x58]
        W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 002DFC75 movss [eax+0x18], xmm0
        c.ecx = R32(c.ebx + 0x3CCu);  // 002DFC7A mov ecx, [ebx+0x3CC]
        LoadSS(c, 0, R32(c.esp + 0x60u));  // 002DFC80 movss xmm0, dword ptr [esp+0x60]
        W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 002DFC86 movss [ecx+0x1C], xmm0
        c.edx = R32(c.ebx + 0x3CCu);  // 002DFC8B mov edx, [ebx+0x3CC]
        LoadSS(c, 0, R32(c.esp + 0x64u));  // 002DFC91 movss xmm0, dword ptr [esp+0x64]
        W32(c.edx + 0x20u, c.xmm[0].u[0]);  // 002DFC97 movss [edx+0x20], xmm0
        c.eax = R32(c.ebx + 0x3CCu);  // 002DFC9C mov eax, [ebx+0x3CC]
        LoadSS(c, 0, R32(c.esp + 0x68u));  // 002DFCA2 movss xmm0, dword ptr [esp+0x68]
        W32(c.eax + 0x24u, c.xmm[0].u[0]);  // 002DFCA8 movss [eax+0x24], xmm0
        c.ecx = R32(c.ebx + 0x3CCu);  // 002DFCAD mov ecx, [ebx+0x3CC]
        LoadSS(c, 0, R32(c.esp + 0x70u));  // 002DFCB3 movss xmm0, dword ptr [esp+0x70]
        W32(c.ecx + 0x28u, c.xmm[0].u[0]);  // 002DFCB9 movss [ecx+0x28], xmm0
        c.edx = R32(c.ebx + 0x3CCu);  // 002DFCBE mov edx, [ebx+0x3CC]
        LoadSS(c, 0, R32(c.esp + 0x74u));  // 002DFCC4 movss xmm0, dword ptr [esp+0x74]
        W32(c.edx + 0x2Cu, c.xmm[0].u[0]);  // 002DFCCA movss [edx+0x2C], xmm0
        c.eax = R32(c.ebx + 0x3CCu);  // 002DFCCF mov eax, [ebx+0x3CC]
        LoadSS(c, 0, R32(c.esp + 0x78u));  // 002DFCD5 movss xmm0, dword ptr [esp+0x78]
        W32(c.eax + 0x30u, c.xmm[0].u[0]);  // 002DFCDB movss [eax+0x30], xmm0
        c.ecx = R32(c.ebx + 0x3CCu);  // 002DFCE0 mov ecx, [ebx+0x3CC]
        LoadSS(c, 0, R32(c.esp + 0x80u));  // 002DFCE6 movss xmm0, dword ptr [esp+0x80]
        W32(c.ecx + 0x34u, c.xmm[0].u[0]);  // 002DFCEF movss [ecx+0x34], xmm0
        c.edx = R32(c.ebx + 0x3CCu);  // 002DFCF4 mov edx, [ebx+0x3CC]
        LoadSS(c, 0, R32(c.esp + 0x84u));  // 002DFCFA movss xmm0, dword ptr [esp+0x84]
        W32(c.edx + 0x38u, c.xmm[0].u[0]);  // 002DFD03 movss [edx+0x38], xmm0
        c.eax = R32(c.ebx + 0x3CCu);  // 002DFD08 mov eax, [ebx+0x3CC]
        LoadSS(c, 0, R32(c.esp + 0x88u));  // 002DFD0E movss xmm0, dword ptr [esp+0x88]
        c.ecx = c.esp + 0x180u;  // 002DFD17 lea ecx, [esp+0x180]
        W32(c.eax + 0x3Cu, c.xmm[0].u[0]);  // 002DFD1E movss [eax+0x3C], xmm0
        Push(c, c.ecx);  // 002DFD23 push ecx
        c.eax = c.ebx;  // 002DFD24 mov eax, ebx
        CallAt(c, 0x002DF3E0, 0x002DFD2B);  // 002DFD26 call 0x002DF3E0
        c.edx = R32(c.ebx + 0x3CCu);  // 002DFD2B mov edx, [ebx+0x3CC]
        c.edx = c.edx + 0x10u;  // 002DFD31 add edx, 0x10
        Push(c, c.edx);  // 002DFD34 push edx
        c.edx = c.esp + 0xF8u;  // 002DFD35 lea edx, [esp+0xF8]
        c.eax = c.esp + 0x188u;  // 002DFD3C lea eax, [esp+0x188]
        CallAt(c, 0x002954A0, 0x002DFD48);  // 002DFD43 call 0x002954A0
        LoadSS(c, 0, R32(c.esp + 0x11Cu));  // 002DFD48 movss xmm0, dword ptr [esp+0x11C]
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002DFD51 movss [esp+0x2C], xmm0
        LoadSS(c, 0, R32(c.esp + 0x120u));  // 002DFD57 movss xmm0, dword ptr [esp+0x120]
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002DFD60 movss [esp+0x30], xmm0
        LoadSS(c, 0, R32(c.esp + 0x124u));  // 002DFD66 movss xmm0, dword ptr [esp+0x124]
        c.esp = c.esp + 0x8u;  // 002DFD6F add esp, 0x08
        c.eax = c.esp + 0x94u;  // 002DFD72 lea eax, [esp+0x94]
        c.ecx = c.edx;  // 002DFD79 mov ecx, edx
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002DFD7B movss [esp+0x2C], xmm0
        CallAt(c, 0x002A27F0, 0x002DFD86);  // 002DFD81 call 0x002A27F0
        goto loc_002E011D;  // 002DFD86 jmp 0x002E011D
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 002DFD8B mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 002DFD91 jz 0x002DFDDE
        c.eax = R32(c.ebp + 0x8u);  // 002DFD93 mov eax, [ebp+0x08]
        Push(c, c.eax);  // 002DFD96 push eax
        c.ecx = c.esp + 0x34u;  // 002DFD97 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 002DFD9B push ecx
        CallAt(c, 0x002B7BA0, 0x002DFDA1);  // 002DFD9C call 0x002B7BA0
        c.esp = c.esp + 0x8u;  // 002DFDA1 add esp, 0x08
        c.ecx = c.esp + 0x30u;  // 002DFDA4 lea ecx, [esp+0x30]
        c.eax = c.esp + 0x1D0u;  // 002DFDA8 lea eax, [esp+0x1D0]
        CallAt(c, 0x0001CBE0, 0x002DFDB4);  // 002DFDAF call 0x0001CBE0
        LoadSS(c, 0, R32(c.esp + 0x40u));  // 002DFDB4 movss xmm0, dword ptr [esp+0x40]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002DFDBA movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(c.esp + 0x44u));  // 002DFDC0 movss xmm0, dword ptr [esp+0x44]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002DFDC6 movss [esp+0x28], xmm0
        LoadSS(c, 0, R32(c.esp + 0x48u));  // 002DFDCC movss xmm0, dword ptr [esp+0x48]
        c.ecx = c.esp + 0x1D0u;  // 002DFDD2 lea ecx, [esp+0x1D0]
        goto loc_002E010B;  // 002DFDD9 jmp 0x002E010B
    }
    c.eax = R32(c.ebx + 0x3D4u);  // 002DFDDE mov eax, [ebx+0x3D4]
    c.edx = R32(c.ebp + 0x8u);  // 002DFDE4 mov edx, [ebp+0x08]
    ua = c.eax;
    Push(c, c.edx);  // 002DFDE9 push edx
    c.eax = c.esp + 0x34u;  // 002DFDEA lea eax, [esp+0x34]
    Push(c, c.eax);  // 002DFDEE push eax
    if (ua != 0) {  // 002DFDEF jz 0x002DFF8F
        CallAt(c, 0x002B7BA0, 0x002DFDFA);  // 002DFDF5 call 0x002B7BA0
        c.ecx = R32(c.ebx + 0x3D4u);  // 002DFDFA mov ecx, [ebx+0x3D4]
        c.ecx = c.ecx + 0x20u;  // 002DFE00 add ecx, 0x20
        Push(c, c.ecx);  // 002DFE03 push ecx
        c.edx = c.esp + 0x3Cu;  // 002DFE04 lea edx, [esp+0x3C]
        Push(c, c.edx);  // 002DFE08 push edx
        c.eax = c.esp + 0x1C0u;  // 002DFE09 lea eax, [esp+0x1C0]
        Push(c, c.eax);  // 002DFE10 push eax
        CallAt(c, 0x0001CAE0, 0x002DFE16);  // 002DFE11 call 0x0001CAE0
        c.edi = R32(c.ebx + 0x3D4u);  // 002DFE16 mov edi, [ebx+0x3D4]
        c.esi = c.eax;  // 002DFE1C mov esi, eax
        c.edi = c.edi + 0x20u;  // 002DFE1E add edi, 0x20
        c.ecx = 0x8u;  // 002DFE21 mov ecx, 0x08
        x86_rep_movs(c, kernel::g_base, 4);  // 002DFE26 rep movsd
        c.eax = R32(c.ebx + 0x3D4u);  // 002DFE28 mov eax, [ebx+0x3D4]
        { uint32_t ea = (uint32_t)(c.eax + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DFE2E movaps xmm1, [eax+0x20]
        { uint32_t ea = (uint32_t)(0x82E670u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DFE32 movaps xmm3, [0x0082E670]
        c.xmm[0] = c.xmm[1];  // 002DFE39 movaps xmm0, xmm1
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DFE3C mulps xmm0, xmm1
        c.xmm[2] = c.xmm[0];  // 002DFE3F movaps xmm2, xmm0
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002DFE42 shufps xmm2, xmm0, 0x0E
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DFE46 addps xmm0, xmm2
        c.xmm[2] = c.xmm[0];  // 002DFE49 movaps xmm2, xmm0
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002DFE4C shufps xmm2, xmm0, 0x01
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002DFE50 addss xmm0, xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0xB4u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DFE54 movaps [esp+0xB4], xmm0
        { float a = c.xmm[2].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 002DFE5C rsqrtss xmm2, xmm0
        W32(c.esp + 0xB4u, c.xmm[2].u[0]);  // 002DFE60 movss [esp+0xB4], xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0xB4u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002DFE69 movaps xmm2, [esp+0xB4]
        c.xmm[4] = c.xmm[2];  // 002DFE71 movaps xmm4, xmm2
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 002DFE74 mulss xmm4, xmm2
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 002DFE78 mulss xmm4, xmm0
        { uint32_t ea = (uint32_t)(0x82E660u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DFE7C movaps xmm0, [0x0082E660]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002DFE83 subss xmm0, xmm4
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 002DFE87 mulss xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 002DFE8B mulss xmm0, xmm3
        c.xmm[2] = c.xmm[0];  // 002DFE8F movaps xmm2, xmm0
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002DFE92 shufps xmm2, xmm0, 0x00
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002DFE96 mulps xmm1, xmm2
        { uint32_t ea = (uint32_t)(c.eax + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002DFE99 movups [eax+0x20], xmm1
        c.eax = R32(c.ebx + 0x3D4u);  // 002DFE9D mov eax, [ebx+0x3D4]
        Push(c, c.eax);  // 002DFEA3 push eax
        c.eax = c.eax + 0x20u;  // 002DFEA4 add eax, 0x20
        Push(c, c.eax);  // 002DFEA7 push eax
        c.ecx = c.esp + 0x22Cu;  // 002DFEA8 lea ecx, [esp+0x22C]
        Push(c, c.ecx);  // 002DFEAF push ecx
        CallAt(c, 0x0001CAE0, 0x002DFEB5);  // 002DFEB0 call 0x0001CAE0
        { uint32_t ea = (uint32_t)(0x82E670u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DFEB5 movaps xmm3, [0x0082E670]
        c.esi = c.eax;  // 002DFEBC mov esi, eax
        c.ecx = 0x8u;  // 002DFEBE mov ecx, 0x08
        c.edi = c.esp + 0x50u;  // 002DFEC3 lea edi, [esp+0x50]
        x86_rep_movs(c, kernel::g_base, 4);  // 002DFEC7 rep movsd
        { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DFEC9 movaps xmm1, [esp+0x50]
        c.xmm[0] = c.xmm[1];  // 002DFECE movaps xmm0, xmm1
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DFED1 mulps xmm0, xmm1
        c.xmm[2] = c.xmm[0];  // 002DFED4 movaps xmm2, xmm0
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002DFED7 shufps xmm2, xmm0, 0x0E
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DFEDB addps xmm0, xmm2
        c.xmm[2] = c.xmm[0];  // 002DFEDE movaps xmm2, xmm0
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002DFEE1 shufps xmm2, xmm0, 0x01
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002DFEE5 addss xmm0, xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0xC0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DFEE9 movaps [esp+0xC0], xmm0
        { float a = c.xmm[2].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 002DFEF1 rsqrtss xmm2, xmm0
        W32(c.esp + 0xC0u, c.xmm[2].u[0]);  // 002DFEF5 movss [esp+0xC0], xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0xC0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002DFEFE movaps xmm2, [esp+0xC0]
        c.xmm[4] = c.xmm[2];  // 002DFF06 movaps xmm4, xmm2
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 002DFF09 mulss xmm4, xmm2
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 002DFF0D mulss xmm4, xmm0
        { uint32_t ea = (uint32_t)(0x82E660u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DFF11 movaps xmm0, [0x0082E660]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002DFF18 subss xmm0, xmm4
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 002DFF1C mulss xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 002DFF20 mulss xmm0, xmm3
        c.xmm[2] = c.xmm[0];  // 002DFF24 movaps xmm2, xmm0
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002DFF27 shufps xmm2, xmm0, 0x00
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002DFF2B mulps xmm1, xmm2
        c.esp = c.esp + 0x20u;  // 002DFF2E add esp, 0x20
        c.ecx = c.esp + 0x30u;  // 002DFF31 lea ecx, [esp+0x30]
        c.eax = c.esp + 0x120u;  // 002DFF35 lea eax, [esp+0x120]
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002DFF3C movaps [esp+0x30], xmm1
        CallAt(c, 0x0001CBE0, 0x002DFF46);  // 002DFF41 call 0x0001CBE0
        LoadSS(c, 0, R32(c.esp + 0x150u));  // 002DFF46 movss xmm0, dword ptr [esp+0x150]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002DFF4F movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(c.esp + 0x154u));  // 002DFF55 movss xmm0, dword ptr [esp+0x154]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002DFF5E movss [esp+0x28], xmm0
        LoadSS(c, 0, R32(c.esp + 0x158u));  // 002DFF64 movss xmm0, dword ptr [esp+0x158]
        c.eax = c.esp + 0x94u;  // 002DFF6D lea eax, [esp+0x94]
        c.ecx = c.esp + 0x120u;  // 002DFF74 lea ecx, [esp+0x120]
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002DFF7B movss [esp+0x2C], xmm0
        CallAt(c, 0x002A26A0, 0x002DFF86);  // 002DFF81 call 0x002A26A0
        c.edi = R32(c.esp + 0x1Cu);  // 002DFF86 mov edi, [esp+0x1C]
        goto loc_002E011D;  // 002DFF8A jmp 0x002E011D
    }
    CallAt(c, 0x002B7BA0, 0x002DFF94);  // 002DFF8F call 0x002B7BA0
    c.esp = c.esp + 0x8u;  // 002DFF94 add esp, 0x08
    c.ecx = c.esp + 0x30u;  // 002DFF97 lea ecx, [esp+0x30]
    c.eax = c.esp + 0x230u;  // 002DFF9B lea eax, [esp+0x230]
    CallAt(c, 0x0001CBE0, 0x002DFFA7);  // 002DFFA2 call 0x0001CBE0
    c.ecx = c.esp + 0xF0u;  // 002DFFA7 lea ecx, [esp+0xF0]
    Push(c, c.ecx);  // 002DFFAE push ecx
    c.eax = c.ebx + 0x150u;  // 002DFFAF lea eax, [ebx+0x150]
    CallAt(c, 0x002A4610, 0x002DFFBA);  // 002DFFB5 call 0x002A4610
    c.xmm[0] = X86Xmm{};  // 002DFFBA xorps xmm0, xmm0
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 002DFFBD movss [esp+0xE0], xmm0
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 002DFFC6 movss [esp+0xD0], xmm0
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 002DFFCF movss [esp+0xC0], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 002DFFD8 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 002DFFE0 movss [esp+0xF0], xmm0
    LoadSS(c, 0, R32(c.esp + 0xF4u));  // 002DFFE9 movss xmm0, dword ptr [esp+0xF4]
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 002DFFF2 movss [esp+0xB4], xmm0
    LoadSS(c, 0, R32(c.esp + 0xF8u));  // 002DFFFB movss xmm0, dword ptr [esp+0xF8]
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 002E0004 movss [esp+0xB8], xmm0
    LoadSS(c, 0, R32(c.esp + 0xFCu));  // 002E000D movss xmm0, dword ptr [esp+0xFC]
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 002E0016 movss [esp+0xBC], xmm0
    LoadSS(c, 0, R32(c.esp + 0x100u));  // 002E001F movss xmm0, dword ptr [esp+0x100]
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 002E0028 movss [esp+0xC4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x104u));  // 002E0031 movss xmm0, dword ptr [esp+0x104]
    W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 002E003A movss [esp+0xC8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x108u));  // 002E0043 movss xmm0, dword ptr [esp+0x108]
    W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 002E004C movss [esp+0xCC], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10Cu));  // 002E0055 movss xmm0, dword ptr [esp+0x10C]
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 002E005E movss [esp+0xD4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x110u));  // 002E0067 movss xmm0, dword ptr [esp+0x110]
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 002E0070 movss [esp+0xD8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x114u));  // 002E0079 movss xmm0, dword ptr [esp+0x114]
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 002E0082 movss [esp+0xDC], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x140u));  // 002E008B movss xmm0, dword ptr [ebx+0x140]
    c.esp = c.esp + 0x4u;  // 002E0093 add esp, 0x04
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 002E0096 movss [esp+0xE0], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x144u));  // 002E009F movss xmm0, dword ptr [ebx+0x144]
    c.edx = c.esp + 0x230u;  // 002E00A7 lea edx, [esp+0x230]
    Push(c, c.edx);  // 002E00AE push edx
    c.eax = c.esp + 0x2B4u;  // 002E00AF lea eax, [esp+0x2B4]
    W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 002E00B6 movss [esp+0xE8], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x148u));  // 002E00BF movss xmm0, dword ptr [ebx+0x148]
    Push(c, c.eax);  // 002E00C7 push eax
    c.ecx = c.esp + 0xB8u;  // 002E00C8 lea ecx, [esp+0xB8]
    W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 002E00CF movss [esp+0xF0], xmm0
    CallAt(c, 0x0001C5B0, 0x002E00DD);  // 002E00D8 call 0x0001C5B0
    LoadSS(c, 0, R32(c.esp + 0xE0u));  // 002E00DD movss xmm0, dword ptr [esp+0xE0]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002E00E6 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0xE4u));  // 002E00EC movss xmm0, dword ptr [esp+0xE4]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002E00F5 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.esp + 0xE8u));  // 002E00FB movss xmm0, dword ptr [esp+0xE8]
    c.ecx = c.esp + 0xB0u;  // 002E0104 lea ecx, [esp+0xB0]
loc_002E010B:
    c.eax = c.esp + 0x94u;  // 002E010B lea eax, [esp+0x94]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002E0112 movss [esp+0x2C], xmm0
    CallAt(c, 0x002A26A0, 0x002E011D);  // 002E0118 call 0x002A26A0
loc_002E011D:
    c.ecx = c.esp + 0x24u;  // 002E011D lea ecx, [esp+0x24]
    c.eax = c.ebx;  // 002E0121 mov eax, ebx
    CallAt(c, 0x002B7730, 0x002E0128);  // 002E0123 call 0x002B7730
    c.ecx = c.esp + 0x94u;  // 002E0128 lea ecx, [esp+0x94]
    CallAt(c, 0x002B7690, 0x002E0134);  // 002E012F call 0x002B7690
    goto loc_002E0173;  // 002E0134 jmp 0x002E0173
loc_002E0136:
    c.edx = R32(c.esp + 0x14u);  // 002E0136 mov edx, [esp+0x14]
    c.esi = R32(c.ebp + 0x8u);  // 002E013A mov esi, [ebp+0x08]
    SetLow8(c.ecx, uint32_t(R8(c.edx + c.esi * 1 + 0x58u)));  // 002E013D mov cl, byte ptr [edx+esi*1+0x58]
    c.eax = 0u;  // 002E0141 xor eax, eax
    if ((c.ecx & 0xFF) != 0xFFu) {  // 002E0146 jz 0x002E0156
        c.eax = R32(c.esp + 0x20u);  // 002E0148 mov eax, [esp+0x20]
        c.ecx = (c.ecx & 0xFF);  // 002E014C movzx ecx, cl
        c.ecx = c.ecx << 6u;  // 002E014F shl ecx, 0x06
        c.eax = c.ecx + c.eax * 1 + 0x30u;  // 002E0152 lea eax, [ecx+eax*1+0x30]
    }
    c.ecx = uint32_t(R8(c.edx + c.esi * 1 + 0x60u));  // 002E0156 movzx ecx, byte ptr [edx+esi*1+0x60]
    c.edx = R32(c.esp + 0x20u);  // 002E015B mov edx, [esp+0x20]
    Push(c, c.eax);  // 002E015F push eax
    c.ecx = c.ecx << 6u;  // 002E0160 shl ecx, 0x06
    c.eax = c.ecx + c.edx * 1 + 0x30u;  // 002E0163 lea eax, [ecx+edx*1+0x30]
    c.ecx = R32(c.edi);  // 002E0167 mov ecx, [edi]
    Push(c, c.eax);  // 002E0169 push eax
    Push(c, c.ecx);  // 002E016A push ecx
    CallAt(c, 0x0023DF00, 0x002E0170);  // 002E016B call 0x0023DF00
    c.esp = c.esp + 0xCu;  // 002E0170 add esp, 0x0C
loc_002E0173:
    c.edx = R32(c.ebp + 0x8u);  // 002E0173 mov edx, [ebp+0x08]
    c.eax = R32(c.esp + 0x14u);  // 002E0176 mov eax, [esp+0x14]
    c.ecx = uint32_t(R8(c.edx + 0x2Eu));  // 002E017A movzx ecx, byte ptr [edx+0x2E]
    c.eax = c.eax + 1u;  // 002E017E inc eax
    c.edi = c.edi + 0x4u;  // 002E017F add edi, 0x04
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x14u, c.eax);  // 002E0184 mov [esp+0x14], eax
    W32(c.esp + 0x1Cu, c.edi);  // 002E0188 mov [esp+0x1C], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_002DF8E3;  // 002E018C jl 0x002DF8E3
loc_002E0192:
    c.edi = Pop(c);  // 002E0192 pop edi
    c.esi = Pop(c);  // 002E0193 pop esi
    c.ebx = Pop(c);  // 002E0194 pop ebx
    c.esp = c.ebp;  // 002E0195 mov esp, ebp
    c.ebp = Pop(c);  // 002E0197 pop ebp
    return Ret(c);  // 002E0198 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002DF880) { decomp::exact::DObj_UpdateSkeletons(ctx); }

// ---- from dobj_trace.cpp ----
// A trace against the hit boxes of an object's models (DObj_TraceBoneBoxes): the segment start..end, widened by a
// radius, against each visible bone's box. Each bone's hit class ranks by the caller's priority table (class 1 takes
// its parent's class); a box of a higher priority wins whatever its fraction. Per box first its sphere against the
// segment, then the slab test in the bone's space. Written in the game's own frame (every slot as the game writes it)
// with the xmm and x87 registers as the game leaves them, since it is a leaf whose leftovers its caller may see.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The object: +0x20 its bone matrices (0x40 bytes each, the first at +0x30 + 0x40 * the byte at +0x60), +0x2e its
// model count, +0x30 a bit per hidden model, +0x38 its models, +0x58 the bone each model hangs from (0xff none).
// A model: +0x24 its LODs (the first one it has holds the parts at +8). The parts: +8 the box count, +0xc the boxes
// (0x28 bytes: mins, maxs, center, squared radius, 0 for no box), +0x10 the bone count, +0x14 the bones (0xc bytes:
// +4 the name, +8 the parent), +0x18 the class count, +0x1c each bone's class, +0x30 the bones hanging from the
// attach bone. The result: +0 the fraction (in and out), +4 cleared, +8 the normal, +0x14 the bone's name, +0x18
// the class, +0x1c start solid, +0x1d all solid.
namespace decomp {
namespace {

using namespace decomp::regs;
constexpr uint32_t kMinusOne = 0x0083EB34;  // the sign of the first side (the mins)

// The frame, from esp in the loops (fr = entry esp - 0x190, once ebx, edi, ebp and esi are pushed).
constexpr uint32_t kStartsInside = 0x13;  // byte
constexpr uint32_t kBoneInModel = 0x14;
constexpr uint32_t kParts = 0x18;
constexpr uint32_t kBestPriority = 0x1C;  // from 2 up
constexpr uint32_t kPriority = 0x20;
constexpr uint32_t kBone = 0x24;          // over all models
constexpr uint32_t kBoneCount = 0x28;
constexpr uint32_t kModelSlot = 0x2C;     // &obj->models[model]
constexpr uint32_t kModel_dobj_trace = 0x30;
constexpr uint32_t kAttachSlot = 0x34;    // &obj->attach_bones[model]
constexpr uint32_t kClass = 0x38;
constexpr uint32_t kHitAxis = 0x3C;       // the entering plane: kept across boxes and models
constexpr uint32_t kHitSign = 0x40;
constexpr uint32_t kDirX = 0x44;
constexpr uint32_t kDirY = 0x48;
constexpr uint32_t kDirZ = 0x4C;
constexpr uint32_t kInvLenSq = 0x50;
constexpr uint32_t kT = 0x54;             // where the segment passes nearest the box's center
constexpr uint32_t kDepth = 0x58;
constexpr uint32_t kHidden = 0x5C;
constexpr uint32_t kLocal = 0x60;         // start, then end, in the bone's space
constexpr uint32_t kOffZ = 0x80;          // start z - center z
constexpr uint32_t kLocalZ = 0x8C;
constexpr uint32_t kBoneClasses = 0x90;   // a 16-bit class per bone
constexpr uint32_t kObjArg = 0x194;
constexpr uint32_t kStartArg = 0x198;
constexpr uint32_t kEndArg = 0x19C;
constexpr uint32_t kPriorityArg = 0x1A0;
constexpr uint32_t kResultArg = 0x1A4;
constexpr uint32_t kRadiusArg = 0x1A8;

void WF(uint32_t a, float v) { W32(a, Bits(v)); }

// the parts of a model's first LOD (the first non-null entry of +0x24)
uint32_t FirstLod_dobj_trace(uint32_t model) {
    uint32_t k = 0;
    while (R32(model + 0x24 + k * 4) == 0) k++;
    return R32(model + 0x24 + k * 4);
}

void SetXmm(X86Context& ctx, int i, float v) {
    ctx.xmm[i].u[0] = Bits(v);
    ctx.xmm[i].u[1] = ctx.xmm[i].u[2] = ctx.xmm[i].u[3] = 0;
}
}  // namespace

// The registers the game leaves: eax, ecx and edx by exit, the xmm registers it wrote (lanes 1 to 3 zero), the x87
// stack as the priority tie's compare leaves it.
void DObj_TraceBoneBoxes(X86Context& ctx) {
    const uint32_t e = ctx.esp;  // the return address
    const uint32_t fr = e - 0x190;
    float x0, x1, x2, x3 = 0, x4 = 0, x5 = 0, x6, x7;
    bool wrote345 = false;
    uint32_t eax, ecx, edx;

    // the segment's direction and 1 / its squared length
    const uint32_t end0 = R32(e + 0xC);
    const uint32_t start0 = R32(e + 8);
    x1 = F(end0 + 8);
    x1 = x1 - F(start0 + 8);
    x6 = F(end0 + 4);
    x6 = x6 - F(start0 + 4);
    x0 = F(end0);
    x0 = x0 - F(start0);
    uint32_t obj = R32(e + 4);
    const uint32_t matrices = R32(obj + 0x20);
    x2 = x1 * x1;
    WF(fr + kDirZ, x1);
    W32(fr + 0xC, ctx.ebx);  // push ebx
    uint32_t res = R32(e + 0x14);
    x1 = x6 * x6;
    x2 = x2 + x1;
    x1 = x0 * x0;
    W32(fr + 8, ctx.edi);  // push edi
    WF(fr + kDirX, x0);
    x0 = g(kOne);
    x2 = x2 + x1;
    x0 = x0 / x2;
    WF(fr + kDirY, x6);
    WF(fr + kInvLenSq, x0);
    edx = matrices == 0 ? 0 : (uint32_t(R8(obj + 0x60)) << 6) + matrices + 0x30;
    x7 = 0.0f;
    W32(res + 4, 0);
    W8(res + 0x1C, 0);
    W8(res + 0x1D, 0);
    W32(res + 0x14, 0);
    W32(res + 0x18, 0);
    WF(res + 0x10, x7);
    WF(res + 0xC, x7);
    WF(res + 8, x7);
    const uint8_t model_count = R8(obj + 0x2E);
    W32(fr + kBestPriority, 2);
    W32(fr + kBone, 0);
    W32(fr + kHitAxis, 0xFFFFFFFFu);
    WF(fr + kHitSign, x7);
    W32(fr + kModel_dobj_trace, 0);
    if (model_count == 0) {
        eax = matrices & 0xFFFFFF00u;
        ecx = obj;
        goto done;
    }
    W32(fr + 4, ctx.ebp);  // push ebp
    W32(fr, ctx.esi);      // push esi
    W32(fr + kAttachSlot, obj + 0x58);
    W32(fr + kModelSlot, obj + 0x38);

    for (;;) {  // per model
        const uint32_t model = R32(R32(fr + kModelSlot));
        W32(fr + kParts, R32(FirstLod_dobj_trace(model) + 8));
        if (R32(FirstLod_dobj_trace(model) + 8) == 0) {
            W32(fr + kBoneCount, 0);
        } else {
            W32(fr + kBoneCount, R32(R32(FirstLod_dobj_trace(model) + 8) + 0x10));
        }
        const uint32_t hidden = (1u << (R32(fr + kModel_dobj_trace) & 31)) & R32(R32(fr + kObjArg) + 0x30);
        W32(fr + kHidden, hidden);
        uint32_t i = 0;
        W32(fr + kBoneInModel, i);
        if (int32_t(R32(fr + kBoneCount)) > 0) {
            do {  // per bone
                // its hit class and that class's priority; class 1 takes its parent's
                uint32_t parts = R32(fr + kParts);
                uint16_t cls = R8(R32(parts + 0x1C) + (i < R32(parts + 0x18) ? i : 0));
                const uint32_t priority = R32(fr + kPriorityArg);
                W32(fr + kClass, cls);
                const uint32_t prio = R8(cls + priority);
                W32(fr + kPriority, prio);
                if (prio == 1) {
                    const uint32_t roots = R32(parts + 0x30);
                    if (int32_t(i) < int32_t(roots)) {
                        const uint8_t attach = R8(R32(fr + kAttachSlot));
                        cls = attach == 0xFF ? 0 : R16(fr + kBoneClasses + uint32_t(attach) * 2);
                    } else {
                        uint32_t j = i - roots;
                        if (j >= R32(parts + 0x10)) j = 0;
                        const uint32_t parent = R32(R32(parts + 0x14) + j * 12 + 8);
                        cls = R16(fr + kBoneClasses + (R32(fr + kBone) - parent) * 2);
                    }
                    W32(fr + kClass, cls);
                    W32(fr + kPriority, R8(cls + priority));
                }
                W16(fr + kBoneClasses + R32(fr + kBone) * 2, cls);
                if (R32(fr + kHidden) != 0) goto next;

                {
                    parts = R32(fr + kParts);
                    const uint32_t box = R32(parts + 0xC) + (i < R32(parts + 8) ? i : 0) * 40;
                    x0 = F(box + 0x24);
                    if (x0 == x7) goto next;  // no box
                    if (R32(fr + kBestPriority) > R32(fr + kPriority)) goto next;

                    // the box's center in the world
                    const uint32_t m = edx;
                    x5 = F(box + 0x18);
                    x4 = F(box + 0x20);
                    x1 = F(m);
                    x2 = F(m + 0x20);
                    x0 = F(box + 0x1C);
                    x3 = F(m + 0x24);
                    wrote345 = true;
                    const uint32_t start = R32(fr + kStartArg);
                    x2 = x2 * x4;
                    x1 = x1 * x5;
                    x1 = x1 + x2;
                    x2 = F(m + 0x10);
                    x2 = x2 * x0;
                    x3 = x3 * x4;
                    x4 = x4 * F(m + 0x28);
                    const uint32_t end = R32(fr + kEndArg);
                    x1 = x1 + x2;
                    x2 = F(m + 4);
                    x1 = x1 + F(m + 0x30);  // x
                    x2 = x2 * x5;
                    x2 = x2 + x3;
                    x3 = F(m + 0x14);
                    x3 = x3 * x0;
                    x0 = x0 * F(m + 0x18);
                    x2 = x2 + x3;
                    x3 = F(m + 8);
                    x2 = x2 + F(m + 0x34);  // y
                    x3 = x3 * x5;
                    x5 = F(start + 4);
                    x3 = x3 + x4;
                    x4 = F(start);
                    x3 = x3 + x0;
                    x3 = x3 + F(m + 0x38);  // z

                    // t: where the line passes nearest the center
                    x0 = F(start + 8);
                    x0 = x0 - x3;
                    x7 = x0;
                    x7 = x7 * F(fr + kDirZ);
                    WF(fr + kOffZ, x0);
                    x5 = x5 - x2;
                    x0 = x5;
                    x0 = x0 * x6;
                    x6 = F(fr + kDirX);
                    x7 = x7 + x0;
                    x4 = x4 - x1;
                    x0 = x4;
                    x0 = x0 * x6;
                    x7 = x7 + x0;
                    x7 = x7 * F(fr + kInvLenSq);
                    x0 = 0.0f;
                    x0 = x0 - x7;
                    x7 = g(kOne);
                    const bool before_end = x7 > x0;
                    x7 = 0.0f;
                    WF(fr + kT, x0);
                    // the squared distance from the center to the segment
                    if (!before_end) {  // past the end (or NaN): to the end point
                        x4 = F(end);
                        x0 = F(end + 8);
                        x4 = x4 - x1;
                        x1 = F(end + 4);
                        x1 = x1 - x2;
                        x0 = x0 - x3;
                        x2 = x1;
                        x0 = x0 * x0;
                        x2 = x2 * x1;
                        x0 = x0 + x2;
                        x1 = x4;
                        x1 = x1 * x4;
                        x0 = x0 + x1;
                    } else if (!(x0 > x7)) {  // before the start: to the start point
                        x0 = F(fr + kOffZ);
                        x1 = x5;
                        x0 = x0 * x0;
                        x1 = x1 * x5;
                        x0 = x0 + x1;
                        x1 = x4;
                        x1 = x1 * x4;
                        x0 = x0 + x1;
                    } else {
                        x2 = x0;
                        x2 = x2 * F(fr + kDirY);
                        x1 = x0;
                        x0 = x0 * F(fr + kDirZ);
                        x0 = x0 + F(fr + kOffZ);
                        x2 = x2 + x5;
                        x3 = x2;
                        x3 = x3 * x2;
                        x1 = x1 * x6;
                        x1 = x1 + x4;
                        x0 = x0 * x0;
                        x2 = x1;
                        x0 = x0 + x3;
                        x2 = x2 * x1;
                        x0 = x0 + x2;
                    }
                    x1 = F(fr + kRadiusArg);
                    x1 = x1 * x1;
                    x1 = x1 + F(box + 0x24);
                    x1 = x1 - x0;
                    WF(fr + kDepth, x1);
                    if (x7 >= x1) goto skip;  // the sphere misses

                    if (R32(fr + kBestPriority) == R32(fr + kPriority)) {
                        // the sphere's entry, t - sqrt(depth / length^2), not before the best fraction so far
                        x87_push(ctx, double(F(fr + kDepth)));
                        X87_ST(0) = x87_prec(ctx, X87_ST(0) * double(F(fr + kInvLenSq)));
                        X87_ST(0) = x87_prec(ctx, std::sqrt(X87_ST(0)));
                        X87_ST(0) = x87_prec(ctx, double(F(fr + kT)) - X87_ST(0));
                        x87_push(ctx, double(F(res)));
                        const double entry = X87_ST(1);
                        X87_ST(1) = X87_ST(0);
                        X87_ST(0) = entry;
                        const double best = X87_ST(1);
                        x87_pop(ctx);
                        x87_pop(ctx);
                        if (entry >= best) goto skip;
                    }

                    // start and end into the bone's space: (point - origin) times the rows
                    x1 = F(start + 8);
                    x1 = x1 - F(m + 0x38);
                    x2 = F(start + 4);
                    x2 = x2 - F(m + 0x34);
                    x4 = F(m + 4);
                    x0 = F(start);
                    x0 = x0 - F(m + 0x30);
                    x6 = F(m + 4);
                    x4 = x4 * x2;
                    x3 = x1;
                    x3 = x3 * F(m + 8);
                    x3 = x3 + x4;
                    x4 = F(m);
                    x4 = x4 * x0;
                    x5 = x1;
                    x1 = x1 * F(m + 0x28);
                    x5 = x5 * F(m + 0x18);
                    x3 = x3 + x4;
                    x4 = x0;
                    x0 = x0 * F(m + 0x20);
                    x4 = x4 * F(m + 0x10);
                    x0 = x0 + x1;
                    x1 = F(m + 0x24);
                    x1 = x1 * x2;
                    x4 = x4 + x5;
                    x5 = F(m + 0x14);
                    x5 = x5 * x2;
                    x2 = F(end + 8);
                    x2 = x2 - F(m + 0x38);
                    x0 = x0 + x1;
                    x1 = F(end);
                    x1 = x1 - F(m + 0x30);
                    x4 = x4 + x5;
                    WF(fr + kLocalZ, x0);
                    x0 = F(end + 4);
                    x0 = x0 - F(m + 0x34);
                    x6 = x6 * x0;
                    x5 = x2;
                    x5 = x5 * F(m + 8);
                    x5 = x5 + x6;
                    x6 = F(m);
                    x6 = x6 * x1;
                    x5 = x5 + x6;
                    x6 = x1;
                    x6 = x6 * F(m + 0x10);
                    x1 = x1 * F(m + 0x20);
                    x7 = x2;
                    x7 = x7 * F(m + 0x18);
                    x2 = x2 * F(m + 0x28);
                    x6 = x6 + x7;
                    x7 = F(m + 0x14);
                    x1 = x1 + x2;
                    x2 = F(m + 0x24);
                    x7 = x7 * x0;
                    x6 = x6 + x7;
                    x7 = 0.0f;
                    x2 = x2 * x0;
                    x0 = F(fr + kLocalZ);
                    x1 = x1 + x2;
                    WF(fr + kLocal, x3);
                    x3 = g(kMinusOne);
                    WF(fr + kLocal + 4, x4);
                    WF(fr + kLocal + 0xC, x5);
                    x5 = F(res);  // leave
                    WF(fr + kLocal + 8, x0);
                    WF(fr + kLocal + 0x10, x6);
                    WF(fr + kLocal + 0x14, x1);
                    x4 = x7;  // enter
                    W8(fr + kStartsInside, 1);
                    bool ends_inside = true;

                    // the slabs of the box grown by the radius: the mins with sign -1, then the maxs with sign 1
                    uint32_t planes = box;
                    for (;;) {
                        x6 = x3;
                        x6 = x6 * F(fr + kRadiusArg);
                        for (uint32_t axis = 0; axis < 3; axis++) {
                            x0 = F(fr + kLocal + axis * 4);
                            x1 = F(fr + kLocal + 0xC + axis * 4);
                            x2 = F(planes + axis * 4);
                            x2 = x2 + x6;
                            x0 = x0 - x2;
                            x0 = x0 * x3;
                            x1 = x1 - x2;
                            x1 = x1 * x3;
                            if (x0 > x7) {  // the start outside this plane
                                if (x1 > x7) goto skip;
                                res = R32(fr + kResultArg);
                                x2 = x0;
                                x2 = x2 - x1;
                                x1 = x2;
                                x1 = x1 * x4;
                                W8(fr + kStartsInside, 0);
                                if (x0 > x1) {
                                    x0 = x0 / x2;
                                    x4 = x0;
                                    if (x4 >= x5) goto skip;
                                    WF(fr + kHitSign, x3);
                                    W32(fr + kHitAxis, axis);
                                }
                            } else if (x1 > x7) {  // the end outside it
                                x2 = x0;
                                x2 = x2 - x1;
                                x1 = x2;
                                ends_inside = false;
                                x1 = x1 * x5;
                                if (x0 > x1) {
                                    x0 = x0 / x2;
                                    x5 = x0;
                                    if (x4 >= x5) goto skip;
                                }
                            }
                        }
                        x0 = g(kOne);
                        if (x3 == x0) break;
                        x3 = x0;
                        planes += 12;
                    }

                    if (R8(fr + kStartsInside) != 0) {
                        W8(res + 0x1C, 1);
                        if (!ends_inside) goto skip;
                        // all solid: the trace ends here
                        parts = R32(fr + kParts);
                        uint32_t b = R32(fr + kBoneInModel);
                        W8(res + 0x1D, 1);
                        WF(res, x7);
                        if (b >= R32(parts + 0x10)) b = 0;
                        eax = R32(parts + 0x14);
                        ecx = R32(eax + b * 12 + 4);
                        edx = cls;
                        W32(res + 0x14, ecx);
                        W32(res + 0x18, edx);
                        WF(res + 0x10, x7);
                        WF(res + 0xC, x7);
                        WF(res + 8, x7);
                        goto done;
                    }
                    {
                        const uint32_t prio = R32(fr + kPriority);
                        if (R32(fr + kBestPriority) == prio) {
                            if (x4 >= F(res)) goto skip;
                        } else {
                            W32(fr + kBestPriority, prio);
                        }
                    }
                    parts = R32(fr + kParts);
                    uint32_t b = R32(fr + kBoneInModel);
                    WF(res, x4);
                    if (b >= R32(parts + 0x10)) b = 0;
                    const uint32_t bones = R32(parts + 0x14);
                    x0 = F(fr + kHitSign);
                    const uint32_t name = R32(bones + b * 12 + 4);
                    const uint32_t hit_class = R32(fr + kClass);
                    W32(res + 0x14, name);
                    // the entering plane's axis row of the bone matrix (from an earlier box when this one never
                    // moved enter)
                    const uint32_t row = (R32(fr + kHitAxis) << 4) + edx;
                    W32(res + 0x18, hit_class);
                    x1 = F(row);
                    x1 = x1 * x0;
                    WF(res + 8, x1);
                    x1 = F(row + 4);
                    x1 = x1 * x0;
                    WF(res + 0xC, x1);
                    x1 = F(row + 8);
                    x1 = x1 * x0;
                    WF(res + 0x10, x1);
                }
            skip:
                i = R32(fr + kBoneInModel);
            next:
                {
                    uint32_t bone = R32(fr + kBone);
                    const uint32_t count = R32(fr + kBoneCount);
                    x6 = F(fr + kDirY);
                    i++;
                    edx += 0x40;
                    bone++;
                    W32(fr + kBoneInModel, i);
                    W32(fr + kBone, bone);
                    if (!(int32_t(i) < int32_t(count))) break;
                }
            } while (true);
        }
        obj = R32(fr + kObjArg);
        eax = R32(fr + kModel_dobj_trace) + 1;
        const uint32_t slot = R32(fr + kModelSlot) + 4;
        const uint32_t attach = R32(fr + kAttachSlot) + 1;
        ecx = R8(obj + 0x2E);
        W32(fr + kModel_dobj_trace, eax);
        W32(fr + kModelSlot, slot);
        W32(fr + kAttachSlot, attach);
        if (!(int32_t(eax) < int32_t(ecx))) break;
    }

done:
    ctx.eax = eax;
    ctx.ecx = ecx;
    ctx.edx = edx;
    SetXmm(ctx, 0, x0);
    SetXmm(ctx, 1, x1);
    SetXmm(ctx, 2, x2);
    if (wrote345) {
        SetXmm(ctx, 3, x3);
        SetXmm(ctx, 4, x4);
        SetXmm(ctx, 5, x5);
    }
    SetXmm(ctx, 6, x6);
    SetXmm(ctx, 7, x7);
}
}  // namespace

// cdecl (obj, start, end, priority, result, radius)
DECOMP_FUNC(0023A590) {
    decomp::DObj_TraceBoneBoxes(ctx);
    decomp::ReturnCdecl(ctx);
}

// ---- from eng_small5.cpp ----
// Small engine helpers (messages, parsing, keys, client, script, animation and text) in 0x2A0000-0x2F3FFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small5.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// DObj_GetBoneBasePoseForEnt (002AE940): DObj_GetBoneBasePose of the entity's DObj (+0x22C) and bone eax (in: ECX)
void DObj_GetBoneBasePoseForEnt(X86Context& c) {
    c.edx = R32(c.ecx + 0x22Cu);
    Push(c, c.eax);
    Push(c, c.edx);
    CallAt(c, 0x00237CD0, 0x002AE94D);
    return Ret(c);
}

// AnimTree_IsActive (002B7B70): 1 when the node's parents are active and it has an active leaf, else 0 (in: EAX,
// EDI)
void AnimTree_IsActive(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    c.ecx = c.edi;
    CallAt(c, 0x002AEEF0, 0x002B7B7A);
    if ((c.eax & 0xFF) == 0) goto loc_002B7B93;
    Push(c, c.edi);
    Push(c, c.esi);
    CallAt(c, 0x002AEE60, 0x002B7B85);
    c.esp = c.esp + 0x8u;
    if ((c.eax & 0xFF) == 0) goto loc_002B7B93;
    c.eax = 0x1u;
    c.esi = Pop(c);
    return Ret(c);
loc_002B7B93:
    c.eax = 0u;
    c.esi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002AE940) { decomp::DObj_GetBoneBasePoseForEnt(ctx); }
DECOMP_FUNC(002B7B70) { decomp::AnimTree_IsActive(ctx); }

// ---- from g_small5.cpp ----
// Small actor, physics, vehicle, renderer, effects and game entity helpers in 0x200000-0x26FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_small5.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// DObj_GetTagIndexOrNone (0023B5B0): the tag index (DObj_GetTagIndex) for a set eax, else -1 (in: EAX)
void DObj_GetTagIndexOrNone(X86Context& c) {
    if (c.eax != 0) {
        return Jump(c, 0x0023AEA0);
    }
    c.eax = c.eax | 0xFFFFFFFFu;
    return Ret(c);
}

}  // namespace
}  // namespace
DECOMP_FUNC(0023B5B0) { decomp::DObj_GetTagIndexOrNone(ctx); }
namespace decomp::exact {
// DObj_ModelNameForIndex (0023BE80): 0x23B160 of model slot eax (+0x38) of ecx (in: EAX, ECX)
static void DObj_ModelNameForIndex(X86Context& c) {
    c.edx = R32(c.ecx + c.eax * 4 + 0x38u);  // 0023BE80 mov edx, [ecx+eax*4+0x38]
    Push(c, c.edx);  // 0023BE84 push edx
    CallAt(c, 0x0023B160, 0x0023BE8A);  // 0023BE85 call 0x0023B160
    c.esp = c.esp + 0x4u;  // 0023BE8A add esp, 0x04
    return Ret(c);  // 0023BE8D ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0023BE80) { decomp::exact::DObj_ModelNameForIndex(ctx); }
namespace decomp::exact {
// DObj_GetModelBounds (0023BF00): when the first model (+0x38) is set: its mins into edx and its maxs into ecx (in:
// EAX, EDX, ECX)
static void DObj_GetModelBounds(X86Context& c) {
    c.eax = R32(c.eax + 0x38u);  // 0023BF00 mov eax, [eax+0x38]
    if (c.eax != 0) {  // 0023BF05 jz 0x0023BF2A
        Push(c, c.esi);  // 0023BF07 push esi
        c.esi = R32(c.eax);  // 0023BF08 mov esi, [eax]
        W32(c.edx, c.esi);  // 0023BF0A mov [edx], esi
        c.esi = R32(c.eax + 0x4u);  // 0023BF0C mov esi, [eax+0x04]
        W32(c.edx + 0x4u, c.esi);  // 0023BF0F mov [edx+0x04], esi
        c.esi = R32(c.eax + 0x8u);  // 0023BF12 mov esi, [eax+0x08]
        W32(c.edx + 0x8u, c.esi);  // 0023BF15 mov [edx+0x08], esi
        c.edx = R32(c.eax + 0x10u);  // 0023BF18 mov edx, [eax+0x10]
        W32(c.ecx, c.edx);  // 0023BF1B mov [ecx], edx
        c.edx = R32(c.eax + 0x14u);  // 0023BF1D mov edx, [eax+0x14]
        W32(c.ecx + 0x4u, c.edx);  // 0023BF20 mov [ecx+0x04], edx
        c.eax = R32(c.eax + 0x18u);  // 0023BF23 mov eax, [eax+0x18]
        W32(c.ecx + 0x8u, c.eax);  // 0023BF26 mov [ecx+0x08], eax
        c.esi = Pop(c);  // 0023BF29 pop esi
    }
    return Ret(c);  // 0023BF2A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0023BF00) { decomp::exact::DObj_GetModelBounds(ctx); }

// ---- from g_vehicle.cpp ----
// The server game's vehicles: the vehicle slots (0x0095f694, 0x340 bytes each, g_vehicleSlotCount a word at
// 0x00986000), the vehicle defs (0x00950a28, their count a word at 0x0095e228), the physics vehicles' frame, the
// vehicle turrets and the use callback.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

// a call into recompiled code with registers set for it, leaving eax, ecx and edx as the callee leaves them (the
// caller's ebx, esi, edi and ebp kept)
uint32_t CallScratch(uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);  // calls return through the host stack
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

// the first set entry of a model part's level-of-detail list (+0x24): its index
uint32_t FirstLod(uint32_t part) {
    uint32_t k = 0;
    while (at<uint32_t>(part, 0x24 + k * 4) == 0) k++;
    return k;
}

// DObj_FindBoneIndex2: a bone's index in a model by name: each of the model's parts (their count a byte at +0x2e,
// pointers from +0x38) looked up by name (0x00029170: the part's bone names in esi, the name in ebx) in its first
// level of detail; the index in that part plus the bones of the parts before it, or -1. The game keeps the part
// pointer's place in the name's argument slot (name_slot); ecx and edx as the game leaves them
int32_t DObj_FindBoneIndex2(uint32_t model, uint32_t name, uint32_t name_slot) {
    X86Context& c = *t_ctx;
    c.edx = (c.edx & ~0xFFu) | at<uint8_t>(model, 0x2E);
    c.ecx = 0;
    if (at<uint8_t>(model, 0x2E) == 0) return -1;
    uint32_t total = 0;
    uint32_t slot = model + 0x38;
    title_global<uint32_t>(name_slot) = slot;
    for (int32_t i = 0;;) {
        const uint32_t part = at<uint32_t>(slot, 0);
        uint32_t k = FirstLod(part);
        c.ecx = at<uint32_t>(part, 0x24 + k * 4);
        if (k != 0) c.edx = c.ecx;
        const int32_t index = int32_t(CallScratch(0x00029170, {{&X86Context::ecx, c.ecx}, {&X86Context::esi, at<uint32_t>(c.ecx, 8)},
                                                               {&X86Context::ebx, name}, {&X86Context::edi, part + 0x24},
                                                               {&X86Context::ebp, part}, {&X86Context::eax, k}},
                                                  {}));
        if (index >= 0) {
            c.ecx = total;
            return int32_t(uint32_t(index) + total);
        }
        k = FirstLod(part);
        uint32_t bones = 0;
        if (at<uint32_t>(at<uint32_t>(part, 0x24 + k * 4), 8) != 0)
            bones = at<uint32_t>(at<uint32_t>(at<uint32_t>(part, 0x24 + FirstLod(part) * 4), 8), 0x10);
        total += bones;
        slot += 4;
        title_global<uint32_t>(name_slot) = slot;
        i++;
        c.ecx = model;
        c.edx = at<uint8_t>(model, 0x2E);
        if (i >= int32_t(c.edx)) return -1;
    }
}
}  // namespace

// the model and the name on the stack (ret 8)
DECOMP_FUNC(0023A340) {
    ctx.eax = uint32_t(decomp::DObj_FindBoneIndex2(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 8));
    ctx.esp += 12;
}

// ---- from tr_main.cpp ----
// The renderer front end's small functions (the refexport table GetRefAPI fills at 0x0098f220): the scene and frame
// lists cleared, the far cull distance, the world map, entities put on the frame's lists, the stubs this build leaves
// empty, culling against the view and portals, levels of detail, the world's cells, fog, 2D pictures and text, and
// the cached and default lighting, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The frame's back end data (its pointer at 0x008db128) starts with two entity lists, each a count and a list head
// whose first node points back at the head: +0 the count of the scene's entities, +4..+0xc their head (+8 the first
// node, +0xc the last), +0x10 the count of the view model entities, +0x14..+0x1c their head. A reference entity is
// linked through the node 0x80 bytes before it: +0 the next, +4 the previous, +0xec a flag, +0xf0 its cell.
namespace decomp {

}  // namespace

// DObj_GetBounds (model; edx mins, ecx maxs): eax the bounds, xmm0 the last word copied
namespace decomp::exact {
// DObj_GetBounds: a model's bounds (its +0x38: mins at +0, maxs at +0x10) copied out; a model without them leaves
// the three words of the game's frame (`frame`, never written) in both. Returns the bounds and the last word
static void DObj_GetBounds(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0023BE90 mov eax, [esp+0x04]
    c.eax = R32(c.eax + 0x38u);  // 0023BE94 mov eax, [eax+0x38]
    c.esp = c.esp - 0xCu;  // 0023BE97 sub esp, 0x0C
    if (c.eax != 0) {  // 0023BE9C jz 0x0023BEBD
        LoadSS(c, 5, R32(c.eax));  // 0023BE9E movss xmm5, dword ptr [eax]
        LoadSS(c, 4, R32(c.eax + 0x4u));  // 0023BEA2 movss xmm4, dword ptr [eax+0x04]
        LoadSS(c, 3, R32(c.eax + 0x8u));  // 0023BEA7 movss xmm3, dword ptr [eax+0x08]
        LoadSS(c, 2, R32(c.eax + 0x10u));  // 0023BEAC movss xmm2, dword ptr [eax+0x10]
        LoadSS(c, 1, R32(c.eax + 0x14u));  // 0023BEB1 movss xmm1, dword ptr [eax+0x14]
        LoadSS(c, 0, R32(c.eax + 0x18u));  // 0023BEB6 movss xmm0, dword ptr [eax+0x18]
        goto loc_0023BEDF;  // 0023BEBB jmp 0x0023BEDF
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0023BEBD movss xmm0, dword ptr [esp+0x08]
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 0023BEC3 movss xmm1, dword ptr [esp+0x04]
    LoadSS(c, 2, R32(c.esp));  // 0023BEC9 movss xmm2, dword ptr [esp]
    LoadSS(c, 3, R32(c.esp + 0x8u));  // 0023BECE movss xmm3, dword ptr [esp+0x08]
    LoadSS(c, 4, R32(c.esp + 0x4u));  // 0023BED4 movss xmm4, dword ptr [esp+0x04]
    LoadSS(c, 5, R32(c.esp));  // 0023BEDA movss xmm5, dword ptr [esp]
loc_0023BEDF:
    W32(c.edx, c.xmm[5].u[0]);  // 0023BEDF movss [edx], xmm5
    W32(c.edx + 0x4u, c.xmm[4].u[0]);  // 0023BEE3 movss [edx+0x04], xmm4
    W32(c.edx + 0x8u, c.xmm[3].u[0]);  // 0023BEE8 movss [edx+0x08], xmm3
    W32(c.ecx, c.xmm[2].u[0]);  // 0023BEED movss [ecx], xmm2
    W32(c.ecx + 0x4u, c.xmm[1].u[0]);  // 0023BEF1 movss [ecx+0x04], xmm1
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 0023BEF6 movss [ecx+0x08], xmm0
    c.esp = c.esp + 0xCu;  // 0023BEFB add esp, 0x0C
    return Ret(c);  // 0023BEFE ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0023BE90) { decomp::exact::DObj_GetBounds(ctx); }

// ---- from xanim.cpp ----
// The animation trees (AnimTree) and their animations' data (XAnim).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// eax after a compare of a with b and lahf (ah: ZF, PF, bit 1, CF)
uint32_t LahfCompare(uint32_t eax, float a, float b) {
    const bool nan = a != a || b != b;
    const uint32_t ah = ((nan || a == b) ? 0x40u : 0u) | (nan ? 4u : 0u) | 2u | ((nan || a < b) ? 1u : 0u);
    return (eax & 0xFFFF00FFu) | (ah << 8);
}
}  // namespace
uint32_t InfoNode(uint32_t info, uint32_t index);

// AnimTree_Free (tree info in esi): off the live list (0x8ddA40, count 0x8dda3c) when on it, then freed to its memory
// context (+0x10) or the heap
uint32_t AnimTree_Free(uint32_t info) {
    uint32_t ecx = title_global<uint32_t>(0x008DDA40);
    uint32_t eax = at<uint32_t>(ecx, 0);
    while (eax != 0) {
        if (ecx == info) {
            if (at<uint32_t>(info, 0) != 0) {
                at<uint32_t>(at<uint32_t>(info, 0), 4) = at<uint32_t>(info, 4);
                at<uint32_t>(at<uint32_t>(info, 4), 0) = at<uint32_t>(info, 0);
                at<uint32_t>(info, 0) = 0;
                at<uint32_t>(info, 4) = 0;
                title_global<uint32_t>(0x008DDA3C) = title_global<uint32_t>(0x008DDA3C) - 1;
            }
            break;
        }
        ecx = eax;
        eax = at<uint32_t>(eax, 0);
    }
    const uint32_t id = at<uint32_t>(info, 0x10);
    if (id != 0xFFFFFFFF) {
        const bool known = int32_t(id) >= 0 && int32_t(id) < 0x63;
        const uint32_t context = known ? at<uint32_t>(title_global<uint32_t>(0x0095F638) + id * 4, 0x38) : 0;
        eax = CallReg(&X86Context::ecx, context, 0x0028BFC0, {info});
        if ((eax & 0xFF) != 0) return eax;
    }
    return Call(0x000428D0, {info});
}

// AnimTree_CheckNotes_r (cdecl: anim, node; the tree info at 0x928588): xmm0 the smallest time to the next note over
// the node's children with an anim of weight (+0x24) and goal weight (+0x20) other than 0, from 1 (kept in the node's
// argument slot). eax as the game's lahf, loads and calls leave it
uint32_t AnimTree_CheckNotes_r(uint32_t anim, uint32_t node, uint32_t slot) {
    auto& x = t_ctx->xmm;
    uint32_t eax = title_global<uint32_t>(0x0095F51C) != 0 ? anim : 0;
    SetScalar(0, g(0x0083EB20));
    at<uint32_t>(slot, 0) = x[0].u[0];
    for (uint32_t j = 0; j < at<uint16_t>(node, 0x20); j++) {
        const uint32_t child = at<uint16_t>(node, 0x36) + j;
        const uint32_t info = title_global<uint32_t>(0x00928588);
        const uint16_t a = at<uint16_t>(info + child * 2, 0x18);
        eax = (eax & 0xFFFF0000u) | a;
        if (a == 0) continue;
        for (int i = 0; i < 4; i++) x[0].u[i] = 0;
        eax = a;
        const uint32_t e = uint32_t(a) * 0x30 + 0x00965CF0;
        SetScalar(1, at<float>(e, 0x24));
        eax = LahfCompare(eax, x[1].f[0], x[0].f[0]);
        if (x[1].f[0] == x[0].f[0]) continue;
        SetScalar(1, at<float>(e, 0x20));
        eax = LahfCompare(eax, x[1].f[0], x[0].f[0]);
        if (x[1].f[0] == x[0].f[0]) continue;
        const uint32_t child_node = InfoNode(info, child);
        {
            GuestArray<uint32_t, 2> args({e, child_node});
            AnimTree_CheckNotes_r(e, child_node, args.addr() + 4);
        }
        eax = x[0].u[0];
        const float r = x[0].f[0];
        if (at<float>(slot, 0) > r) {
            SetScalar(0, r);
            at<uint32_t>(slot, 0) = eax;
        }
    }
    SetScalar(0, at<float>(slot, 0));
    return eax;
}
namespace {
// a root motion in the game's aligned frame (esp at the call's return address; the calls made below more pushed
// words): a rotation (x, y, z, w) and a translation, from none (0, 0, 0, 1 and 0, 0, 0), filled by the reader
// given; the rotation made a matrix (0x0001c890) whose first row's x and y go to dir, the translation to pos.
// eax and xmm0 as the game leaves them
template <typename Read>
uint32_t RootDeltaFrame(uint32_t dir, uint32_t pos, uint32_t esp, uint32_t below, Read read) {
    const uint32_t frame = ((esp - 4) & ~15u) - 0x60;
    GameEsp game(frame - below);
    at<uint32_t>(frame, 0x0C) = title_global<uint32_t>(0x0083EB20);
    at<float>(frame, 0x08) = 0.0f;
    at<float>(frame, 0x04) = 0.0f;
    at<float>(frame, 0x00) = 0.0f;
    at<float>(frame, 0x10) = 0.0f;
    at<float>(frame, 0x14) = 0.0f;
    at<float>(frame, 0x18) = 0.0f;
    read(frame);
    const uint32_t eax = CallReg(&X86Context::ecx, frame + 0x20, 0x0001C890, {frame});
    at<uint32_t>(dir, 0) = at<uint32_t>(frame, 0x20);
    at<uint32_t>(dir, 4) = at<uint32_t>(frame, 0x24);
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(pos, i) = at<uint32_t>(frame, 0x10 + i);
    SetScalar(0, at<float>(frame, 0x18));
    return eax;
}
}  // namespace

}  // namespace

// the object in eax, dir in ebx, pos in edi
namespace decomp::exact {
// DObj_GetRootAnimDelta: the root motion of the object's (eax) first clip state (+0x68 -> state) as it stands
// (0x00086d30, ecx the state), when the object has a tree (+0x20) and both its first model's parts' anim data (+0x38)
// and the state are generic NAL ones (their first word 0x00903fdc); its direction to dir (ebx), its translation to pos (edi)
static void DObj_GetRootAnimDelta(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002D7E30 push ebp
    c.ebp = c.esp;  // 002D7E31 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D7E33 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x6Cu;  // 002D7E36 sub esp, 0x6C
    LoadSS(c, 0, R32(0x83EB20u));  // 002D7E39 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.esi);  // 002D7E41 push esi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002D7E42 movss [esp+0x1C], xmm0
    c.xmm[0] = X86Xmm{};  // 002D7E48 xorps xmm0, xmm0
    c.esi = c.eax;  // 002D7E4B mov esi, eax
    c.eax = R32(c.esi + 0x20u);  // 002D7E4D mov eax, [esi+0x20]
    ua = c.eax;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002D7E52 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002D7E58 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002D7E5E movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D7E64 movaps xmm1, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002D7E69 movaps [esp+0x10], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002D7E6E movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002D7E74 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002D7E7A movss [esp+0x28], xmm0
    if (ua == 0) goto loc_002D7ECD;  // 002D7E80 jz 0x002D7ECD
    c.edx = R32(c.esi + 0x38u);  // 002D7E82 mov edx, [esi+0x38]
    c.ecx = 0u;  // 002D7E85 xor ecx, ecx
    ua = R32(c.edx + 0x24u); ub = c.ecx;
    c.eax = c.edx + 0x24u;  // 002D7E8A lea eax, [edx+0x24]
    if (ua != ub) goto loc_002D7E99;  // 002D7E8D jnz 0x002D7E99
loc_002D7E90:
    c.eax = c.eax + 0x4u;  // 002D7E90 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 002D7E93 inc ecx
    if (R32(c.eax) == 0x0u) goto loc_002D7E90;  // 002D7E97 jz 0x002D7E90
loc_002D7E99:
    c.eax = R32(c.edx + c.ecx * 4 + 0x24u);  // 002D7E99 mov eax, [edx+ecx*4+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 002D7E9D mov ecx, [eax+0x08]
    c.eax = R32(c.ecx + 0x38u);  // 002D7EA0 mov eax, [ecx+0x38]
    if (c.eax == 0) goto loc_002D7ECD;  // 002D7EA5 jz 0x002D7ECD
    c.edx = R32(0x903FDCu);  // 002D7EA7 mov edx, [0x00903FDC]
    if (R32(c.eax) != c.edx) goto loc_002D7ECD;  // 002D7EAF jnz 0x002D7ECD
    c.eax = R32(c.esi + 0x68u);  // 002D7EB1 mov eax, [esi+0x68]
    if (c.eax == 0) goto loc_002D7ECD;  // 002D7EB6 jz 0x002D7ECD
    c.ecx = R32(c.eax);  // 002D7EB8 mov ecx, [eax]
    if (c.ecx == 0) goto loc_002D7ECD;  // 002D7EBC jz 0x002D7ECD
    if (R32(c.ecx) != c.edx) goto loc_002D7ECD;  // 002D7EC0 jnz 0x002D7ECD
    c.edx = c.esp + 0x10u;  // 002D7EC2 lea edx, [esp+0x10]
    Push(c, c.edx);  // 002D7EC6 push edx
    Push(c, c.eax);  // 002D7EC7 push eax
    CallAt(c, 0x00086D30, 0x002D7ECD);  // 002D7EC8 call 0x00086D30
loc_002D7ECD:
    c.eax = c.esp + 0x10u;  // 002D7ECD lea eax, [esp+0x10]
    Push(c, c.eax);  // 002D7ED1 push eax
    c.ecx = c.esp + 0x34u;  // 002D7ED2 lea ecx, [esp+0x34]
    CallAt(c, 0x0001C890, 0x002D7EDB);  // 002D7ED6 call 0x0001C890
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002D7EDB movss xmm0, dword ptr [esp+0x30]
    W32(c.ebx, c.xmm[0].u[0]);  // 002D7EE1 movss [ebx], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 002D7EE5 movss xmm0, dword ptr [esp+0x34]
    W32(c.ebx + 0x4u, c.xmm[0].u[0]);  // 002D7EEB movss [ebx+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002D7EF0 movss xmm0, dword ptr [esp+0x20]
    W32(c.edi, c.xmm[0].u[0]);  // 002D7EF6 movss [edi], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 002D7EFA movss xmm0, dword ptr [esp+0x24]
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 002D7F00 movss [edi+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002D7F05 movss xmm0, dword ptr [esp+0x28]
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 002D7F0B movss [edi+0x08], xmm0
    c.esi = Pop(c);  // 002D7F10 pop esi
    c.esp = c.ebp;  // 002D7F11 mov esp, ebp
    c.ebp = Pop(c);  // 002D7F13 pop ebp
    return Ret(c);  // 002D7F14 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002D7E30) { decomp::exact::DObj_GetRootAnimDelta(ctx); }

// the tree info in esi
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void AnimTree_Free(X86Context& c) {
    c.ecx = R32(0x8DDA40u);  // 002AF200 mov ecx, [0x008DDA40]
    c.eax = R32(c.ecx);  // 002AF206 mov eax, [ecx]
    if (c.eax == 0) goto loc_002AF244;  // 002AF20A jz 0x002AF244
    c.esp = c.esp;  // 002AF20C lea esp, [esp]
loc_002AF210:
    if (c.ecx != c.esi) {  // 002AF212 jz 0x002AF21E
        c.ecx = c.eax;  // 002AF214 mov ecx, eax
        c.eax = R32(c.eax);  // 002AF216 mov eax, [eax]
        if (c.eax != 0) goto loc_002AF210;  // 002AF21A jnz 0x002AF210
        goto loc_002AF244;  // 002AF21C jmp 0x002AF244
    }
    c.eax = R32(c.esi);  // 002AF21E mov eax, [esi]
    if (c.eax == 0) goto loc_002AF244;  // 002AF222 jz 0x002AF244
    c.ecx = R32(c.esi + 0x4u);  // 002AF224 mov ecx, [esi+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 002AF227 mov [eax+0x04], ecx
    c.eax = R32(c.esi);  // 002AF22A mov eax, [esi]
    c.edx = R32(c.esi + 0x4u);  // 002AF22C mov edx, [esi+0x04]
    W32(c.edx, c.eax);  // 002AF22F mov [edx], eax
    W32(c.esi, 0x0u);  // 002AF231 mov dword ptr [esi], 0x00
    W32(c.esi + 0x4u, 0x0u);  // 002AF237 mov dword ptr [esi+0x04], 0x00
    W32(0x8DDA3Cu, R32(0x8DDA3Cu) - 1u);  // 002AF23E dec [0x008DDA3C]
loc_002AF244:
    c.eax = R32(c.esi + 0x10u);  // 002AF244 mov eax, [esi+0x10]
    if (c.eax == 0xFFFFFFFFu) goto loc_002AF26F;  // 002AF24A jz 0x002AF26F
    if (int32_t(c.eax) < 0) goto loc_002AF261;  // 002AF24E jl 0x002AF261
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_002AF261;  // 002AF253 jnl 0x002AF261
    c.ecx = R32(0x95F638u);  // 002AF255 mov ecx, [0x0095F638]
    c.eax = R32(c.ecx + c.eax * 4 + 0x38u);  // 002AF25B mov eax, [ecx+eax*4+0x38]
    goto loc_002AF263;  // 002AF25F jmp 0x002AF263
loc_002AF261:
    c.eax = 0u;  // 002AF261 xor eax, eax
loc_002AF263:
    Push(c, c.esi);  // 002AF263 push esi
    c.ecx = c.eax;  // 002AF264 mov ecx, eax
    CallAt(c, 0x0028BFC0, 0x002AF26B);  // 002AF266 call 0x0028BFC0
    if ((c.eax & 0xFF) != 0) goto loc_002AF276;  // 002AF26D jnz 0x002AF276
loc_002AF26F:
    Push(c, c.esi);  // 002AF26F push esi
    CallAt(c, 0x000428D0, 0x002AF275);  // 002AF270 call 0x000428D0
    c.ecx = Pop(c);  // 002AF275 pop ecx
loc_002AF276:
    return Ret(c);  // 002AF276 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AF200) { decomp::exact::AnimTree_Free(ctx); }

DECOMP_FUNC(002B7C60) {
    ctx.eax = decomp::AnimTree_CheckNotes_r(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 8);
    decomp::ReturnCdecl(ctx);
}

// ---- from eng_small6.cpp ----
// Small engine helpers (messages, parsing, keys, client, script, animation and text) in 0x2A0000-0x2F3FFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small6.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// AnimTree_ClearGoalWeightAt (002C9B00): the time (the argument, 0 when below 0x83EB4C) passed to
// AnimTree_ClearGoalWeight_r with edx and ecx
void AnimTree_ClearGoalWeightAt(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB4Cu));
    if (c.xmm[0].f[0] > F(c.esp + 0x4u)) {
        c.xmm[0] = X86Xmm{};
        W32(c.esp + 0x4u, c.xmm[0].u[0]);
    }
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x002C3E60, 0x002C9B24);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// DObj_DebugDrawIfModel (002CA180): the model's (eax +0x22C) animation trees drawn (DObj_DebugDrawAnimTrees) when it
// has one (in: EAX)
void DObj_DebugDrawIfModel(X86Context& c) {
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x22Cu);
    if (c.edi != 0) {
        CallAt(c, 0x002C9B30, 0x002CA190);
    }
    c.edi = Pop(c);
    return Ret(c);
}

// DObj_EnsureSkeleton_2CF8A0 (002CF8A0): true when the entity's model has a skeleton; else one allocated and made
// (DObj_CreateSkeleton, line 0x2C7) and false (in: EAX)
void DObj_EnsureSkeleton_2CF8A0(X86Context& c) {
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x22Cu);
    c.eax = R32(c.esi + 0x20u);
    if (c.eax != 0) {
        SetLow8(c.eax, 0x1u);
        c.esi = Pop(c);
        return Ret(c);
    }
    c.eax = uint32_t(R8(c.esi + 0x2Fu));
    Push(c, 0x2C7u);
    c.eax = c.eax << 6u;
    Push(c, 0x832E14u);
    c.eax = c.eax + 0x30u;
    Push(c, 0x83534Cu);
    Push(c, c.eax);
    CallAt(c, 0x00042C20, 0x002CF8D1);
    Push(c, c.eax);
    Push(c, c.esi);
    CallAt(c, 0x00240C00, 0x002CF8D8);
    c.esp = c.esp + 0x18u;
    SetLow8(c.eax, 0u);
    c.esi = Pop(c);
    return Ret(c);
}

// DObj_EnsureSkeleton_2CF8E0 (002CF8E0): true when the entity's model has a skeleton; else one allocated and made
// (DObj_CreateSkeleton, line 0x2AD) and false (in: EAX)
void DObj_EnsureSkeleton_2CF8E0(X86Context& c) {
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x22Cu);
    c.eax = R32(c.esi + 0x20u);
    if (c.eax != 0) {
        SetLow8(c.eax, 0x1u);
        c.esi = Pop(c);
        return Ret(c);
    }
    c.eax = uint32_t(R8(c.esi + 0x2Fu));
    Push(c, 0x2ADu);
    c.eax = c.eax << 6u;
    Push(c, 0x832E14u);
    c.eax = c.eax + 0x30u;
    Push(c, 0x83534Cu);
    Push(c, c.eax);
    CallAt(c, 0x00042C20, 0x002CF911);
    Push(c, c.eax);
    Push(c, c.esi);
    CallAt(c, 0x00240C00, 0x002CF918);
    c.esp = c.esp + 0x18u;
    SetLow8(c.eax, 0u);
    c.esi = Pop(c);
    return Ret(c);
}

// DObj_EnsureSkeleton_2D5970 (002D5970): 1 when the model (esi) has a skeleton; else one allocated and made
// (DObj_CreateSkeleton, line 0x236) and 0 (in: ESI)
void DObj_EnsureSkeleton_2D5970(X86Context& c) {
    c.eax = R32(c.esi + 0x20u);
    if (c.eax != 0) {
        c.eax = 0x1u;
        return Ret(c);
    }
    c.eax = uint32_t(R8(c.esi + 0x2Fu));
    Push(c, 0x236u);
    c.eax = c.eax << 6u;
    Push(c, 0x835354u);
    c.eax = c.eax + 0x30u;
    Push(c, 0x83534Cu);
    Push(c, c.eax);
    CallAt(c, 0x00042C20, 0x002D599C);
    Push(c, c.eax);
    Push(c, c.esi);
    CallAt(c, 0x00240C00, 0x002D59A3);
    c.esp = c.esp + 0x18u;
    c.eax = 0u;
    return Ret(c);
}

// DObj_EnsureSkeleton_2D59B0 (002D59B0): 1 when the model (esi) has a skeleton; else one allocated and made
// (DObj_CreateSkeleton, line 0x21C) and 0 (in: ESI)
void DObj_EnsureSkeleton_2D59B0(X86Context& c) {
    c.eax = R32(c.esi + 0x20u);
    if (c.eax != 0) {
        c.eax = 0x1u;
        return Ret(c);
    }
    c.eax = uint32_t(R8(c.esi + 0x2Fu));
    Push(c, 0x21Cu);
    c.eax = c.eax << 6u;
    Push(c, 0x835354u);
    c.eax = c.eax + 0x30u;
    Push(c, 0x83534Cu);
    Push(c, c.eax);
    CallAt(c, 0x00042C20, 0x002D59DC);
    Push(c, c.eax);
    Push(c, c.esi);
    CallAt(c, 0x00240C00, 0x002D59E3);
    c.esp = c.esp + 0x18u;
    c.eax = 0u;
    return Ret(c);
}

}  // namespace
}  // namespace
DECOMP_FUNC(002C9B00) { decomp::AnimTree_ClearGoalWeightAt(ctx); }
DECOMP_FUNC(002CA180) { decomp::DObj_DebugDrawIfModel(ctx); }
DECOMP_FUNC(002CF8A0) { decomp::DObj_EnsureSkeleton_2CF8A0(ctx); }
DECOMP_FUNC(002CF8E0) { decomp::DObj_EnsureSkeleton_2CF8E0(ctx); }
DECOMP_FUNC(002D5970) { decomp::DObj_EnsureSkeleton_2D5970(ctx); }
DECOMP_FUNC(002D59B0) { decomp::DObj_EnsureSkeleton_2D59B0(ctx); }
namespace decomp::exact {
// AnimTree_AdvanceTimeMs (002DF3B0): when the entity has a model, its animation time advanced by the argument in ms
// times 0x83EB4C; else false (in: EAX)
static void AnimTree_AdvanceTimeMs(X86Context& c) {
    c.eax = R32(c.eax + 0x22Cu);  // 002DF3B0 mov eax, [eax+0x22C]
    if (c.eax == 0) {  // 002DF3B8 jnz 0x002DF3BD
        SetLow8(c.eax, 0u);  // 002DF3BA xor al, al
        return Ret(c);  // 002DF3BC ret
    }
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x4u)));  // 002DF3BD cvtsi2ss xmm0, [esp+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 002DF3C3 mulss xmm0, [0x0083EB4C]
    Push(c, c.esi);  // 002DF3CB push esi
    Push(c, c.ecx);  // 002DF3CC push ecx
    Push(c, c.ecx);  // 002DF3CD push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 002DF3CE movss [esp], xmm0
    Push(c, c.eax);  // 002DF3D3 push eax
    c.esi = 0u;  // 002DF3D4 xor esi, esi
    CallAt(c, 0x002D7F20, 0x002DF3DB);  // 002DF3D6 call 0x002D7F20
    c.esp = c.esp + 0xCu;  // 002DF3DB add esp, 0x0C
    c.esi = Pop(c);  // 002DF3DE pop esi
    return Ret(c);  // 002DF3DF ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002DF3B0) { decomp::exact::AnimTree_AdvanceTimeMs(ctx); }

// ---- from g_small6.cpp ----
// Small actor, physics, vehicle, renderer, effects and game entity helpers in 0x200000-0x26FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_small6.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Res_Destruct_23B0C0 (0023B0C0): the vtable set to 0x83BEA4, then on to ResourceManager_Destruct (in: ECX)
void Res_Destruct_23B0C0(X86Context& c) {
    W32(c.ecx, 0x83BEA4u);
    return Jump(c, 0x0028D7D0);
}

// Res_Construct_23B0D0 (0023B0D0): a resource (edx) registered in the list at 0x9719F8 when it has room (20), its
// 0x63 words cleared and its vtable set to 0x83BEB0; returned (in: EDX)
void Res_Construct_23B0D0(X86Context& c) {
    W32(c.edx, 0x838220u);
    c.eax = R32(0x9719F8u);
    if (int32_t(c.eax) < int32_t(0x14u)) {
        W32(c.eax * 4 + 0x9719FCu, c.edx);
        W32(0x9719F8u, R32(0x9719F8u) + 1u);
    }
    Push(c, c.edi);
    c.eax = 0u;
    c.edi = c.edx + 0x4u;
    c.ecx = 0x63u;
    x86_rep_stos(c, kernel::g_base, 4);
    W32(c.edx, 0x83BEB0u);
    c.eax = c.edx;
    c.edi = Pop(c);
    return Ret(c);
}

// Res_Destruct_23B110 (0023B110): the vtable set to 0x83BE8C, then on to ResourceManager_Destruct (in: ECX)
void Res_Destruct_23B110(X86Context& c) {
    W32(c.ecx, 0x83BE8Cu);
    return Jump(c, 0x0028D7D0);
}

// Res_Construct_23B120 (0023B120): a resource (edx) registered in the list at 0x9719F8 when it has room (20), its
// 0x63 words cleared and its vtable set to 0x83BE98; returned (in: EDX)
void Res_Construct_23B120(X86Context& c) {
    W32(c.edx, 0x838220u);
    c.eax = R32(0x9719F8u);
    if (int32_t(c.eax) < int32_t(0x14u)) {
        W32(c.eax * 4 + 0x9719FCu, c.edx);
        W32(0x9719F8u, R32(0x9719F8u) + 1u);
    }
    Push(c, c.edi);
    c.eax = 0u;
    c.edi = c.edx + 0x4u;
    c.ecx = 0x63u;
    x86_rep_stos(c, kernel::g_base, 4);
    W32(c.edx, 0x83BE98u);
    c.eax = c.edx;
    c.edi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0023B0C0) { decomp::Res_Destruct_23B0C0(ctx); }
DECOMP_FUNC(0023B0D0) { decomp::Res_Construct_23B0D0(ctx); }
DECOMP_FUNC(0023B110) { decomp::Res_Destruct_23B110(ctx); }
DECOMP_FUNC(0023B120) { decomp::Res_Construct_23B120(ctx); }

// ---- a3 round 4 ----
// Agent 3, round 4: game functions of 0x1E0000 and above: entity linking.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r4.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// G_EntLinkTo (002DF740): links an entity to another (or a tag of it): its offset from the parent's tag matrix
void G_EntLinkTo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x30u;  // 002DF740 sub esp, 0x30
    Push(c, c.ebx);  // 002DF743 push ebx
    Push(c, c.ebp);  // 002DF744 push ebp
    c.ebp = R32(c.esp + 0x3Cu);  // 002DF745 mov ebp, [esp+0x3C]
    Push(c, c.esi);  // 002DF749 push esi
    c.ebx = c.eax;  // 002DF74A mov ebx, eax
    Push(c, c.edi);  // 002DF74C push edi
    c.eax = c.ebp;  // 002DF74D mov eax, ebp
    CallAt(c, 0x002B7900, 0x002DF754);  // 002DF74F call 0x002B7900
    c.edx = R32(c.esp + 0x48u);  // 002DF754 mov edx, [esp+0x48]
    if (c.edx == 0) goto loc_002DF789;  // 002DF75A jz 0x002DF789
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002DF789;  // 002DF75F jz 0x002DF789
    c.edi = R32(c.ebx + 0x22Cu);  // 002DF761 mov edi, [ebx+0x22C]
    if (c.edi == 0) goto loc_002DF7A2;  // 002DF769 jz 0x002DF7A2
    CallAt(c, 0x00292FE0, 0x002DF770);  // 002DF76B call 0x00292FE0
    c.esi = c.eax;  // 002DF770 mov esi, eax
    c.eax = c.edi;  // 002DF772 mov eax, edi
    CallAt(c, 0x0023AEA0, 0x002DF779);  // 002DF774 call 0x0023AEA0
    c.edi = c.eax;  // 002DF779 mov edi, eax
    if (int32_t(c.edi) >= 0) goto loc_002DF78C;  // 002DF77D jnl 0x002DF78C
    c.edi = Pop(c);  // 002DF77F pop edi
    c.esi = Pop(c);  // 002DF780 pop esi
    c.ebp = Pop(c);  // 002DF781 pop ebp
    c.eax = 0u;  // 002DF782 xor eax, eax
    c.ebx = Pop(c);  // 002DF784 pop ebx
    c.esp = c.esp + 0x30u;  // 002DF785 add esp, 0x30
    return Ret(c);  // 002DF788 ret
loc_002DF789:
    c.edi = c.edi | 0xFFFFFFFFu;  // 002DF789 or edi, 0xFFFFFFFF
loc_002DF78C:
    ua = c.ebx; ub = c.ebp;
    c.eax = c.ebx;  // 002DF78E mov eax, ebx
    if (ua == ub) goto loc_002DF7A2;  // 002DF790 jz 0x002DF7A2
loc_002DF792:
    c.eax = R32(c.eax + 0x3CCu);  // 002DF792 mov eax, [eax+0x3CC]
    if (c.eax == 0) goto loc_002DF7AC;  // 002DF79A jz 0x002DF7AC
    c.eax = R32(c.eax);  // 002DF79C mov eax, [eax]
    if (c.eax != c.ebp) goto loc_002DF792;  // 002DF7A0 jnz 0x002DF792
loc_002DF7A2:
    c.edi = Pop(c);  // 002DF7A2 pop edi
    c.esi = Pop(c);  // 002DF7A3 pop esi
    c.ebp = Pop(c);  // 002DF7A4 pop ebp
    c.eax = 0u;  // 002DF7A5 xor eax, eax
    c.ebx = Pop(c);  // 002DF7A7 pop ebx
    c.esp = c.esp + 0x30u;  // 002DF7A8 add esp, 0x30
    return Ret(c);  // 002DF7AB ret
loc_002DF7AC:
    c.ecx = R32(0x95F598u);  // 002DF7AC mov ecx, [0x0095F598]
    Push(c, 0x0u);  // 002DF7B2 push 0x00
    Push(c, 0x70u);  // 002DF7B4 push 0x70
    CallAt(c, 0x00044850, 0x002DF7BB);  // 002DF7B6 call 0x00044850
    if (c.eax != 0) {  // 002DF7BD jz 0x002DF7CA
        W32(c.eax + 0x8u, 0x0u);  // 002DF7BF mov dword ptr [eax+0x08], 0x00
        c.esi = c.eax;  // 002DF7C6 mov esi, eax
        goto loc_002DF7CC;  // 002DF7C8 jmp 0x002DF7CC
    }
    c.esi = 0u;  // 002DF7CA xor esi, esi
loc_002DF7CC:
    c.edx = R32(c.esp + 0x48u);  // 002DF7CC mov edx, [esp+0x48]
    ua = c.edx;
    W32(c.esi, c.ebx);  // 002DF7D2 mov [esi], ebx
    if (ua != 0) {  // 002DF7D4 jz 0x002DF7E0
        CallAt(c, 0x00292FE0, 0x002DF7DB);  // 002DF7D6 call 0x00292FE0
        W32(c.esi + 0x8u, c.eax);  // 002DF7DB mov [esi+0x08], eax
        goto loc_002DF7E7;  // 002DF7DE jmp 0x002DF7E7
    }
    W32(c.esi + 0x8u, 0x0u);  // 002DF7E0 mov dword ptr [esi+0x08], 0x00
loc_002DF7E7:
    c.eax = R32(c.ebx + 0x3D0u);  // 002DF7E7 mov eax, [ebx+0x3D0]
    SetLow16(c.ecx, uint32_t(R8(c.esp + 0x4Cu)));  // 002DF7ED movzx cx, byte ptr [esp+0x4C]
    W32(c.esi + 0x4u, c.eax);  // 002DF7F3 mov [esi+0x04], eax
    W16(c.esi + 0xCu, uint16_t((c.edi & 0xFFFF)));  // 002DF7F6 mov word ptr [esi+0x0C], di
    W16(c.esi + 0xEu, uint16_t((c.ecx & 0xFFFF)));  // 002DF7FA mov word ptr [esi+0x0E], cx
    c.eax = 0u;  // 002DF7FE xor eax, eax
    c.ecx = 0xCu;  // 002DF800 mov ecx, 0x0C
    c.edi = c.esi + 0x10u;  // 002DF805 lea edi, [esi+0x10]
    x86_rep_stos(c, kernel::g_base, 4);  // 002DF808 rep stosd
    W32(c.ebx + 0x3D0u, c.ebp);  // 002DF80A mov [ebx+0x3D0], ebp
    c.eax = R32(c.ebp + 0x3D4u);  // 002DF810 mov eax, [ebp+0x3D4]
    ua = c.eax;
    W32(c.ebp + 0x3CCu, c.esi);  // 002DF818 mov [ebp+0x3CC], esi
    if (ua != 0) goto loc_002DF835;  // 002DF81E jnz 0x002DF835
    if (uint32_t(R16(c.esi + 0xEu)) != 0x0u) goto loc_002DF835;  // 002DF825 jnz 0x002DF835
    c.ecx = 0xCu;  // 002DF827 mov ecx, 0x0C
    c.eax = 0u;  // 002DF82C xor eax, eax
    c.edi = c.esi + 0x40u;  // 002DF82E lea edi, [esi+0x40]
    x86_rep_stos(c, kernel::g_base, 4);  // 002DF831 rep stosd
    goto loc_002DF850;  // 002DF833 jmp 0x002DF850
loc_002DF835:
    c.edx = c.esp + 0x10u;  // 002DF835 lea edx, [esp+0x10]
    Push(c, c.edx);  // 002DF839 push edx
    c.eax = c.ebp;  // 002DF83A mov eax, ebp
    CallAt(c, 0x002DF3E0, 0x002DF841);  // 002DF83C call 0x002DF3E0
    c.esp = c.esp + 0x4u;  // 002DF841 add esp, 0x04
    c.eax = c.esi + 0x40u;  // 002DF844 lea eax, [esi+0x40]
    c.ecx = c.esp + 0x10u;  // 002DF847 lea ecx, [esp+0x10]
    CallAt(c, 0x00297500, 0x002DF850);  // 002DF84B call 0x00297500
loc_002DF850:
    c.ecx = R32(c.ebp + 0x23Cu);  // 002DF850 mov ecx, [ebp+0x23C]
    ua = c.ecx;
    c.eax = 0x1u;  // 002DF858 mov eax, 0x01
    if (ua == 0) goto loc_002DF86F;  // 002DF85D jz 0x002DF86F
    c.ebx = R32(c.ebx + 0x248u);  // 002DF85F mov ebx, [ebx+0x248]
    if (c.ebx == 0) goto loc_002DF86F;  // 002DF867 jz 0x002DF86F
    W8(c.ebx + 0x238u, uint8_t((c.eax & 0xFF)));  // 002DF869 mov byte ptr [ebx+0x238], al
loc_002DF86F:
    c.edi = Pop(c);  // 002DF86F pop edi
    c.esi = Pop(c);  // 002DF870 pop esi
    c.ebp = Pop(c);  // 002DF871 pop ebp
    c.ebx = Pop(c);  // 002DF872 pop ebx
    c.esp = c.esp + 0x30u;  // 002DF873 add esp, 0x30
    return Ret(c);  // 002DF876 ret
}
}  // namespace decomp

DECOMP_FUNC(002DF740) { decomp::G_EntLinkTo(ctx); }

// ---- a3 round 5 ----
// Agent 3, round 5: game functions of 0x1E0000 and above: tag parent matrices and bone matrices.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r5.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// DObj_CalcBoneMatrix_r (002D7850): works out a bone's matrix from its parents' matrices
void DObj_CalcBoneMatrix_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002D7850 push ebp
    c.ebp = c.esp;  // 002D7851 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D7853 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x124u;  // 002D7856 sub esp, 0x124
    c.edx = R32(c.ebp + 0x8u);  // 002D785C mov edx, [ebp+0x08]
    Push(c, c.ebx);  // 002D785F push ebx
    Push(c, c.esi);  // 002D7860 push esi
    c.esi = R32(c.edx + 0x24u);  // 002D7861 mov esi, [edx+0x24]
    c.ecx = c.edx + 0x24u;  // 002D7864 lea ecx, [edx+0x24]
    c.eax = 0u;  // 002D7867 xor eax, eax
    ua = c.esi;
    Push(c, c.edi);  // 002D786B push edi
    if (ua != 0) goto loc_002D787B;  // 002D786C jnz 0x002D787B
    c.edi = c.edi;  // 002D786E mov edi, edi
loc_002D7870:
    c.esi = R32(c.ecx + 0x4u);  // 002D7870 mov esi, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 002D7873 add ecx, 0x04
    c.eax = c.eax + 1u;  // 002D7876 inc eax
    if (c.esi == 0) goto loc_002D7870;  // 002D7879 jz 0x002D7870
loc_002D787B:
    c.eax = R32(c.edx + c.eax * 4 + 0x24u);  // 002D787B mov eax, [edx+eax*4+0x24]
    c.eax = R32(c.eax + 0x8u);  // 002D787F mov eax, [eax+0x08]
    c.ebx = R32(c.ebp + 0x10u);  // 002D7882 mov ebx, [ebp+0x10]
    c.esi = R32(c.ebp + 0xCu);  // 002D7885 mov esi, [ebp+0x0C]
    c.eax = c.eax + 0x10u;  // 002D7888 add eax, 0x10
    W32(c.esp + 0x7Cu, c.eax);  // 002D788B mov [esp+0x7C], eax
    c.eax = c.ebx;  // 002D788F mov eax, ebx
    c.eax = c.eax << 6u;  // 002D7891 shl eax, 0x06
    c.eax = c.eax + c.esi;  // 002D7894 add eax, esi
    c.ecx = 0xCu;  // 002D7896 mov ecx, 0x0C
    c.esi = c.eax;  // 002D789B mov esi, eax
    c.edi = c.esp + 0x10u;  // 002D789D lea edi, [esp+0x10]
    x86_rep_movs(c, kernel::g_base, 4);  // 002D78A1 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002D78A3 movaps xmm3, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D78A8 movaps xmm1, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002D78AD movaps xmm2, [esp+0x30]
    c.xmm[0] = c.xmm[1];  // 002D78B2 movaps xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[3]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 002D78B5 shufps xmm0, xmm3, 0x44
    c.xmm[4] = c.xmm[0];  // 002D78B9 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[2]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 002D78BC shufps xmm4, xmm2, 0x08
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[4]; }  // 002D78C0 movaps [esp+0x40], xmm4
    c.ecx = R32(c.esp + 0x40u);  // 002D78C5 mov ecx, [esp+0x40]
    W32(c.esp + 0x10u, c.ecx);  // 002D78C9 mov [esp+0x10], ecx
    c.ecx = R32(c.esp + 0x44u);  // 002D78CD mov ecx, [esp+0x44]
    W32(c.esp + 0x14u, c.ecx);  // 002D78D1 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0x48u);  // 002D78D5 mov ecx, [esp+0x48]
    W32(c.esp + 0x18u, c.ecx);  // 002D78D9 mov [esp+0x18], ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 002D78DD mov ecx, [esp+0x4C]
    W32(c.esp + 0x1Cu, c.ecx);  // 002D78E1 mov [esp+0x1C], ecx
    { X86Xmm a = c.xmm[0], b = c.xmm[2]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 002D78E5 shufps xmm0, xmm2, 0x5D
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D78E9 movaps [esp+0x60], xmm0
    c.ecx = R32(c.esp + 0x60u);  // 002D78EE mov ecx, [esp+0x60]
    W32(c.esp + 0x20u, c.ecx);  // 002D78F2 mov [esp+0x20], ecx
    c.ecx = R32(c.esp + 0x64u);  // 002D78F6 mov ecx, [esp+0x64]
    W32(c.esp + 0x24u, c.ecx);  // 002D78FA mov [esp+0x24], ecx
    c.ecx = R32(c.esp + 0x68u);  // 002D78FE mov ecx, [esp+0x68]
    { uint32_t ea = (uint32_t)(0x82E0B0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D7902 movaps xmm0, [0x0082E0B0]
    W32(c.esp + 0x28u, c.ecx);  // 002D7909 mov [esp+0x28], ecx
    c.ecx = R32(c.esp + 0x6Cu);  // 002D790D mov ecx, [esp+0x6C]
    { X86Xmm a = c.xmm[1], b = c.xmm[3]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[3]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[3]; }  // 002D7911 shufps xmm1, xmm3, 0xEE
    { X86Xmm a = c.xmm[1], b = c.xmm[2]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002D7915 shufps xmm1, xmm2, 0xA8
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002D7919 movaps [esp+0x50], xmm1
    { uint32_t ea = (uint32_t)(c.eax + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D791E movaps xmm1, [eax+0x30]
    W32(c.esp + 0x2Cu, c.ecx);  // 002D7922 mov [esp+0x2C], ecx
    c.ecx = R32(c.esp + 0x50u);  // 002D7926 mov ecx, [esp+0x50]
    W32(c.esp + 0x30u, c.ecx);  // 002D792A mov [esp+0x30], ecx
    c.ecx = R32(c.esp + 0x54u);  // 002D792E mov ecx, [esp+0x54]
    W32(c.esp + 0x34u, c.ecx);  // 002D7932 mov [esp+0x34], ecx
    c.ecx = R32(c.esp + 0x58u);  // 002D7936 mov ecx, [esp+0x58]
    W32(c.esp + 0x38u, c.ecx);  // 002D793A mov [esp+0x38], ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 002D793E mov ecx, [esp+0x5C]
    W32(c.esp + 0x3Cu, c.ecx);  // 002D7942 mov [esp+0x3C], ecx
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a ^ b; } }  // 002D7946 xorps xmm0, xmm1
    c.ecx = 0xCu;  // 002D7949 mov ecx, 0x0C
    c.esi = c.esp + 0x10u;  // 002D794E lea esi, [esp+0x10]
    c.edi = c.esp + 0xF0u;  // 002D7952 lea edi, [esp+0xF0]
    x86_rep_movs(c, kernel::g_base, 4);  // 002D7959 rep movsd
    c.xmm[1] = c.xmm[0];  // 002D795B movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002D795E shufps xmm1, xmm0, 0xAA
    c.ecx = 0xCu;  // 002D7962 mov ecx, 0x0C
    c.esi = c.esp + 0x10u;  // 002D7967 lea esi, [esp+0x10]
    c.edi = c.esp + 0xB0u;  // 002D796B lea edi, [esp+0xB0]
    x86_rep_movs(c, kernel::g_base, 4);  // 002D7972 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002D7974 movaps xmm2, [esp+0xD0]
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002D797C movaps xmm3, [esp+0xC0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002D7984 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002D7987 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 002D798A shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002D798E mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 002D7991 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002D7994 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D7998 movaps xmm0, [esp+0xB0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D79A0 mulps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002D79A3 addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002D79A6 addps xmm0, xmm2
    c.ecx = 0x10u;  // 002D79A9 mov ecx, 0x10
    c.esi = c.esp + 0xF0u;  // 002D79AE lea esi, [esp+0xF0]
    c.edi = c.esp + 0xB0u;  // 002D79B5 lea edi, [esp+0xB0]
    { uint32_t ea = (uint32_t)(c.esp + 0x120u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D79BC movaps [esp+0x120], xmm0
    x86_rep_movs(c, kernel::g_base, 4);  // 002D79C4 rep movsd
    c.esi = c.ebx + 0x1u;  // 002D79C6 lea esi, [ebx+0x01]
    c.ecx = R32(c.ebp + 0xCu);  // 002D79C9 mov ecx, [ebp+0x0C]
    c.eax = c.esi;  // 002D79CC mov eax, esi
    c.eax = c.eax << 6u;  // 002D79CE shl eax, 0x06
    c.ebx = c.eax + c.ecx * 1 + 0x30u;  // 002D79D1 lea ebx, [eax+ecx*1+0x30]
loc_002D79D5:
    c.edi = R32(c.edx + 0x24u);  // 002D79D5 mov edi, [edx+0x24]
    c.eax = c.edx + 0x24u;  // 002D79D8 lea eax, [edx+0x24]
    c.ecx = 0u;  // 002D79DB xor ecx, ecx
    ua = c.edi;
    W32(c.esp + 0xCu, c.esi);  // 002D79DF mov [esp+0x0C], esi
    if (ua != 0) goto loc_002D79EE;  // 002D79E3 jnz 0x002D79EE
loc_002D79E5:
    c.eax = c.eax + 0x4u;  // 002D79E5 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 002D79E8 inc ecx
    if (R32(c.eax) == 0x0u) goto loc_002D79E5;  // 002D79EC jz 0x002D79E5
loc_002D79EE:
    c.eax = R32(c.edx + c.ecx * 4 + 0x24u);  // 002D79EE mov eax, [edx+ecx*4+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 002D79F2 mov ecx, [eax+0x08]
    if (c.ecx == 0) goto loc_002D7A19;  // 002D79F7 jz 0x002D7A19
    c.ecx = 0u;  // 002D79F9 xor ecx, ecx
    if (c.edi != 0) goto loc_002D7A0D;  // 002D79FD jnz 0x002D7A0D
    c.eax = c.edx + 0x24u;  // 002D79FF lea eax, [edx+0x24]
loc_002D7A02:
    c.edi = R32(c.eax + 0x4u);  // 002D7A02 mov edi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 002D7A05 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 002D7A08 inc ecx
    if (c.edi == 0) goto loc_002D7A02;  // 002D7A0B jz 0x002D7A02
loc_002D7A0D:
    c.ecx = R32(c.edx + c.ecx * 4 + 0x24u);  // 002D7A0D mov ecx, [edx+ecx*4+0x24]
    c.eax = R32(c.ecx + 0x8u);  // 002D7A11 mov eax, [ecx+0x08]
    c.eax = R32(c.eax + 0x10u);  // 002D7A14 mov eax, [eax+0x10]
    goto loc_002D7A1B;  // 002D7A17 jmp 0x002D7A1B
loc_002D7A19:
    c.eax = 0u;  // 002D7A19 xor eax, eax
loc_002D7A1B:
    if (int32_t(c.esi) < int32_t(c.eax)) {  // 002D7A1D jnl 0x002D7C50
        c.ecx = R32(c.esp + 0x7Cu);  // 002D7A23 mov ecx, [esp+0x7C]
        ua = c.esi; ub = R32(c.ecx);
        c.eax = c.esi;  // 002D7A29 mov eax, esi
        if (ua >= ub) {  // 002D7A2B jb 0x002D7A2F
            c.eax = 0u;  // 002D7A2D xor eax, eax
        }
        c.ecx = R32(c.ecx + 0x4u);  // 002D7A2F mov ecx, [ecx+0x04]
        c.edi = R32(c.ebp + 0x10u);  // 002D7A32 mov edi, [ebp+0x10]
        c.eax = c.eax + c.eax * 2;  // 002D7A35 lea eax, [eax+eax*2]
        if (R32(c.ecx + c.eax * 4 + 0x8u) == c.edi) {  // 002D7A3C jnz 0x002D7C47
            c.eax = R32(c.ebp + 0xCu);  // 002D7A42 mov eax, [ebp+0x0C]
            Push(c, c.esi);  // 002D7A45 push esi
            Push(c, c.eax);  // 002D7A46 push eax
            Push(c, c.edx);  // 002D7A47 push edx
            CallAt(c, 0x002D7850, 0x002D7A4D);  // 002D7A48 call 0x002D7850
            c.edi = c.ebx - 0x30u;  // 002D7A4D lea edi, [ebx-0x30]
            c.ecx = c.edi;  // 002D7A50 mov ecx, edi
            c.edx = R32(c.ecx);  // 002D7A52 mov edx, [ecx]
            c.eax = R32(c.ecx + 0x4u);  // 002D7A54 mov eax, [ecx+0x04]
            W32(c.esp + 0x5Cu, c.edx);  // 002D7A57 mov [esp+0x5C], edx
            c.edx = R32(c.ecx + 0x8u);  // 002D7A5B mov edx, [ecx+0x08]
            W32(c.esp + 0x60u, c.eax);  // 002D7A5E mov [esp+0x60], eax
            c.eax = R32(c.ecx + 0xCu);  // 002D7A62 mov eax, [ecx+0x0C]
            W32(c.esp + 0x64u, c.edx);  // 002D7A65 mov [esp+0x64], edx
            W32(c.esp + 0x68u, c.eax);  // 002D7A69 mov [esp+0x68], eax
            { uint32_t ea = (uint32_t)(c.esp + 0x5Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D7A6D movaps xmm0, [esp+0x5C]
            c.xmm[1] = c.xmm[0];  // 002D7A72 movaps xmm1, xmm0
            { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002D7A75 shufps xmm1, xmm0, 0xAA
            c.xmm[2] = c.xmm[1];  // 002D7A79 movaps xmm2, xmm1
            { uint32_t ea = (uint32_t)(c.esp + 0xDCu); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D7A7C movaps xmm1, [esp+0xDC]
            c.xmm[3] = c.xmm[1];  // 002D7A84 movaps xmm3, xmm1
            { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002D7A87 mulps xmm3, xmm2
            c.xmm[2] = c.xmm[0];  // 002D7A8A movaps xmm2, xmm0
            { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 002D7A8D shufps xmm2, xmm0, 0x55
            c.xmm[4] = c.xmm[3];  // 002D7A91 movaps xmm4, xmm3
            c.xmm[3] = c.xmm[2];  // 002D7A94 movaps xmm3, xmm2
            { uint32_t ea = (uint32_t)(c.esp + 0xCCu); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002D7A97 movaps xmm2, [esp+0xCC]
            c.ecx = c.ebx - 0x20u;  // 002D7A9F lea ecx, [ebx-0x20]
            c.edx = R32(c.ecx);  // 002D7AA2 mov edx, [ecx]
            c.eax = R32(c.ecx + 0x4u);  // 002D7AA4 mov eax, [ecx+0x04]
            c.xmm[5] = c.xmm[2];  // 002D7AA7 movaps xmm5, xmm2
            { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 002D7AAA mulps xmm5, xmm3
            c.xmm[3] = c.xmm[0];  // 002D7AAD movaps xmm3, xmm0
            { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 002D7AB0 shufps xmm3, xmm0, 0x00
            W32(c.esp + 0x6Cu, c.edx);  // 002D7AB4 mov [esp+0x6C], edx
            c.edx = R32(c.ecx + 0x8u);  // 002D7AB8 mov edx, [ecx+0x08]
            c.xmm[0] = c.xmm[3];  // 002D7ABB movaps xmm0, xmm3
            { uint32_t ea = (uint32_t)(c.esp + 0xBCu); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002D7ABE movaps xmm3, [esp+0xBC]
            W32(c.esp + 0x70u, c.eax);  // 002D7AC6 mov [esp+0x70], eax
            c.eax = R32(c.ecx + 0xCu);  // 002D7ACA mov eax, [ecx+0x0C]
            c.ecx = R32(c.ebx - 0x10u);  // 002D7ACD mov ecx, [ebx-0x10]
            c.xmm[6] = c.xmm[3];  // 002D7AD0 movaps xmm6, xmm3
            { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 002D7AD3 mulps xmm6, xmm0
            { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a + b; } }  // 002D7AD6 addps xmm6, xmm5
            { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a + b; } }  // 002D7AD9 addps xmm6, xmm4
            W32(c.esp + 0x74u, c.edx);  // 002D7ADC mov [esp+0x74], edx
            c.edx = R32(c.ebx - 0xCu);  // 002D7AE0 mov edx, [ebx-0x0C]
            W32(c.esp + 0x78u, c.eax);  // 002D7AE3 mov [esp+0x78], eax
            { uint32_t ea = (uint32_t)(c.esp + 0x6Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D7AE7 movaps xmm0, [esp+0x6C]
            c.eax = R32(c.ebx - 0x8u);  // 002D7AEC mov eax, [ebx-0x08]
            c.xmm[4] = c.xmm[0];  // 002D7AEF movaps xmm4, xmm0
            { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 002D7AF2 shufps xmm4, xmm0, 0xAA
            { uint32_t ea = (uint32_t)(c.esp + 0x8Cu); kernel::G<X86Xmm>(ea) = c.xmm[6]; }  // 002D7AF6 movaps [esp+0x8C], xmm6
            c.xmm[5] = c.xmm[1];  // 002D7AFE movaps xmm5, xmm1
            { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 002D7B01 mulps xmm5, xmm4
            c.xmm[4] = c.xmm[0];  // 002D7B04 movaps xmm4, xmm0
            { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002D7B07 shufps xmm4, xmm0, 0x55
            c.xmm[6] = c.xmm[2];  // 002D7B0B movaps xmm6, xmm2
            { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 002D7B0E mulps xmm6, xmm4
            c.xmm[4] = c.xmm[0];  // 002D7B11 movaps xmm4, xmm0
            { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 002D7B14 shufps xmm4, xmm0, 0x00
            W32(c.esp + 0x4Cu, c.ecx);  // 002D7B18 mov [esp+0x4C], ecx
            c.ecx = R32(c.ebx - 0x4u);  // 002D7B1C mov ecx, [ebx-0x04]
            c.xmm[0] = c.xmm[3];  // 002D7B1F movaps xmm0, xmm3
            { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D7B22 mulps xmm0, xmm4
            { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002D7B25 addps xmm0, xmm6
            { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002D7B28 addps xmm0, xmm5
            W32(c.esp + 0x50u, c.edx);  // 002D7B2B mov [esp+0x50], edx
            W32(c.esp + 0x54u, c.eax);  // 002D7B2F mov [esp+0x54], eax
            W32(c.esp + 0x58u, c.ecx);  // 002D7B33 mov [esp+0x58], ecx
            { uint32_t ea = (uint32_t)(c.esp + 0x9Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D7B37 movaps [esp+0x9C], xmm0
            { uint32_t ea = (uint32_t)(c.esp + 0x4Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D7B3F movaps xmm0, [esp+0x4C]
            c.xmm[4] = c.xmm[0];  // 002D7B44 movaps xmm4, xmm0
            { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 002D7B47 shufps xmm4, xmm0, 0xAA
            c.xmm[5] = c.xmm[1];  // 002D7B4B movaps xmm5, xmm1
            { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 002D7B4E mulps xmm5, xmm4
            c.xmm[4] = c.xmm[0];  // 002D7B51 movaps xmm4, xmm0
            { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002D7B54 shufps xmm4, xmm0, 0x55
            c.xmm[6] = c.xmm[2];  // 002D7B58 movaps xmm6, xmm2
            c.esp = c.esp + 0xCu;  // 002D7B5B add esp, 0x0C
            { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 002D7B5E mulps xmm6, xmm4
            c.ecx = R32(c.esp + 0x88u);  // 002D7B61 mov ecx, [esp+0x88]
            c.edx = R32(c.esp + 0x80u);  // 002D7B68 mov edx, [esp+0x80]
            c.eax = R32(c.esp + 0x84u);  // 002D7B6F mov eax, [esp+0x84]
            c.xmm[4] = c.xmm[0];  // 002D7B76 movaps xmm4, xmm0
            { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 002D7B79 shufps xmm4, xmm0, 0x00
            W32(c.esp + 0x18u, c.ecx);  // 002D7B7D mov [esp+0x18], ecx
            c.ecx = R32(c.esp + 0x94u);  // 002D7B81 mov ecx, [esp+0x94]
            c.xmm[0] = c.xmm[3];  // 002D7B88 movaps xmm0, xmm3
            { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D7B8B mulps xmm0, xmm4
            { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002D7B8E addps xmm0, xmm6
            { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002D7B91 addps xmm0, xmm5
            { uint32_t ea = (uint32_t)(c.esp + 0xA0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D7B94 movaps [esp+0xA0], xmm0
            W32(c.esp + 0x10u, c.edx);  // 002D7B9C mov [esp+0x10], edx
            c.edx = R32(c.esp + 0x8Cu);  // 002D7BA0 mov edx, [esp+0x8C]
            W32(c.esp + 0x14u, c.eax);  // 002D7BA7 mov [esp+0x14], eax
            c.eax = R32(c.esp + 0x90u);  // 002D7BAB mov eax, [esp+0x90]
            W32(c.esp + 0x24u, c.ecx);  // 002D7BB2 mov [esp+0x24], ecx
            c.ecx = R32(c.esp + 0xA0u);  // 002D7BB6 mov ecx, [esp+0xA0]
            W32(c.esp + 0x1Cu, c.edx);  // 002D7BBD mov [esp+0x1C], edx
            c.edx = R32(c.esp + 0x98u);  // 002D7BC1 mov edx, [esp+0x98]
            W32(c.esp + 0x20u, c.eax);  // 002D7BC8 mov [esp+0x20], eax
            c.eax = R32(c.esp + 0x9Cu);  // 002D7BCC mov eax, [esp+0x9C]
            W32(c.esp + 0x30u, c.ecx);  // 002D7BD3 mov [esp+0x30], ecx
            c.ecx = R32(c.esp + 0xACu);  // 002D7BD7 mov ecx, [esp+0xAC]
            W32(c.esp + 0x28u, c.edx);  // 002D7BDE mov [esp+0x28], edx
            c.edx = R32(c.esp + 0xA4u);  // 002D7BE2 mov edx, [esp+0xA4]
            W32(c.esp + 0x2Cu, c.eax);  // 002D7BE9 mov [esp+0x2C], eax
            c.eax = R32(c.esp + 0xA8u);  // 002D7BED mov eax, [esp+0xA8]
            W32(c.esp + 0x3Cu, c.ecx);  // 002D7BF4 mov [esp+0x3C], ecx
            W32(c.esp + 0x34u, c.edx);  // 002D7BF8 mov [esp+0x34], edx
            c.edx = R32(c.ebp + 0x8u);  // 002D7BFC mov edx, [ebp+0x08]
            c.ecx = 0xCu;  // 002D7BFF mov ecx, 0x0C
            c.esi = c.esp + 0x10u;  // 002D7C04 lea esi, [esp+0x10]
            W32(c.esp + 0x38u, c.eax);  // 002D7C08 mov [esp+0x38], eax
            x86_rep_movs(c, kernel::g_base, 4);  // 002D7C0C rep movsd
            { uint32_t ea = (uint32_t)(c.ebx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D7C0E movaps xmm0, [ebx]
            c.esi = R32(c.esp + 0xCu);  // 002D7C11 mov esi, [esp+0x0C]
            c.xmm[4] = c.xmm[0];  // 002D7C15 movaps xmm4, xmm0
            { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 002D7C18 shufps xmm4, xmm0, 0xAA
            { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002D7C1C mulps xmm1, xmm4
            c.xmm[4] = c.xmm[0];  // 002D7C1F movaps xmm4, xmm0
            { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002D7C22 shufps xmm4, xmm0, 0x55
            { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002D7C26 mulps xmm2, xmm4
            c.xmm[4] = c.xmm[0];  // 002D7C29 movaps xmm4, xmm0
            { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 002D7C2C shufps xmm4, xmm0, 0x00
            { uint32_t ea = (uint32_t)(c.esp + 0xE0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D7C30 movaps xmm0, [esp+0xE0]
            { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002D7C38 mulps xmm3, xmm4
            { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002D7C3B addps xmm0, xmm3
            { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002D7C3E addps xmm0, xmm2
            { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002D7C41 addps xmm0, xmm1
            { uint32_t ea = (uint32_t)(c.ebx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D7C44 movups [ebx], xmm0
        }
        c.esi = c.esi + 1u;  // 002D7C47 inc esi
        c.ebx = c.ebx + 0x40u;  // 002D7C48 add ebx, 0x40
        goto loc_002D79D5;  // 002D7C4B jmp 0x002D79D5
    }
    c.edi = Pop(c);  // 002D7C50 pop edi
    c.esi = Pop(c);  // 002D7C51 pop esi
    c.ebx = Pop(c);  // 002D7C52 pop ebx
    c.esp = c.ebp;  // 002D7C53 mov esp, ebp
    c.ebp = Pop(c);  // 002D7C55 pop ebp
    return Ret(c);  // 002D7C56 ret
}

// G_GetTagParentMatrix (002DF3E0): works out a tag's parent matrix of an entity
void G_GetTagParentMatrix(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x40u;  // 002DF3E0 sub esp, 0x40
    c.eax = R32(c.eax + 0x3CCu);  // 002DF3E3 mov eax, [eax+0x3CC]
    Push(c, c.ebx);  // 002DF3E9 push ebx
    c.ebx = R32(c.esp + 0x48u);  // 002DF3EA mov ebx, [esp+0x48]
    Push(c, c.ebp);  // 002DF3EE push ebp
    c.ebp = R32(c.eax);  // 002DF3EF mov ebp, [eax]
    W32(c.esp + 0x8u, c.eax);  // 002DF3F1 mov [esp+0x08], eax
    SetLow16(c.eax, uint32_t(R16(c.eax + 0xCu)));  // 002DF3F5 mov ax, word ptr [eax+0x0C]
    ua = (c.eax & 0xFFFF);
    Push(c, c.esi);  // 002DF3FC push esi
    Push(c, c.edi);  // 002DF3FD push edi
    c.edi = c.esp + 0x14u;  // 002DF3FE lea edi, [esp+0x14]
    if (int16_t(ua) < 0) goto loc_002DF6D4;  // 002DF402 jl 0x002DF6D4
    c.ecx = c.esp + 0x20u;  // 002DF408 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 002DF40C push ecx
    c.edx = c.ebp + 0x150u;  // 002DF40D lea edx, [ebp+0x150]
    Push(c, c.edx);  // 002DF413 push edx
    c.esi = c.esp + 0x40u;  // 002DF414 lea esi, [esp+0x40]
    CallAt(c, 0x002A2AF0, 0x002DF41D);  // 002DF418 call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 002DF41D xorps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002DF420 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x1Cu);  // 002DF423 subss xmm1, [esp+0x1C]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 002DF429 movss [esp+0x34], xmm1
    c.xmm[1] = c.xmm[0];  // 002DF42F movaps xmm1, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 002DF432 subss xmm0, [esp+0x24]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x20u);  // 002DF438 subss xmm1, [esp+0x20]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002DF43E movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x140u));  // 002DF444 movss xmm0, dword ptr [ebp+0x140]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 002DF44C movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x144u));  // 002DF452 movss xmm0, dword ptr [ebp+0x144]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 002DF45A movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x148u));  // 002DF460 movss xmm0, dword ptr [ebp+0x148]
    c.esp = c.esp + 0x8u;  // 002DF468 add esp, 0x08
    c.edi = c.ebp;  // 002DF46B mov edi, ebp
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 002DF46D movss [esp+0x30], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 002DF473 movss [esp+0x4C], xmm0
    CallAt(c, 0x002D7210, 0x002DF47E);  // 002DF479 call 0x002D7210
    c.ebp = R32(c.ebp + 0x22Cu);  // 002DF47E mov ebp, [ebp+0x22C]
    c.eax = R32(c.ebp + 0x20u);  // 002DF484 mov eax, [ebp+0x20]
    if (c.eax == 0) {  // 002DF489 jnz 0x002DF48F
        c.ecx = 0u;  // 002DF48B xor ecx, ecx
        goto loc_002DF49A;  // 002DF48D jmp 0x002DF49A
    }
    c.ecx = uint32_t(R8(c.ebp + 0x60u));  // 002DF48F movzx ecx, byte ptr [ebp+0x60]
    c.ecx = c.ecx << 6u;  // 002DF493 shl ecx, 0x06
    c.ecx = c.ecx + c.eax * 1 + 0x30u;  // 002DF496 lea ecx, [ecx+eax*1+0x30]
loc_002DF49A:
    c.edx = R32(c.esp + 0x10u);  // 002DF49A mov edx, [esp+0x10]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + 0xCu)))));  // 002DF49E movsx eax, word ptr [edx+0x0C]
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 002DF4A2 movss xmm1, dword ptr [esp+0x2C]
    LoadSS(c, 3, R32(c.esp + 0x38u));  // 002DF4A8 movss xmm3, dword ptr [esp+0x38]
    c.eax = c.eax << 6u;  // 002DF4AE shl eax, 0x06
    LoadSS(c, 2, R32(c.eax + c.ecx * 1 + 0x8u));  // 002DF4B1 movss xmm2, dword ptr [eax+ecx*1+0x08]
    LoadSS(c, 0, R32(c.eax + c.ecx * 1 + 0x4u));  // 002DF4B7 movss xmm0, dword ptr [eax+ecx*1+0x04]
    LoadSS(c, 4, R32(c.eax + c.ecx * 1));  // 002DF4BD movss xmm4, dword ptr [eax+ecx*1]
    c.eax = c.eax + c.ecx;  // 002DF4C2 add eax, ecx
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 002DF4C4 mulss xmm2, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002DF4C8 mulss xmm0, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 002DF4CC addss xmm2, xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002DF4D0 movss xmm0, dword ptr [esp+0x20]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 002DF4D6 mulss xmm4, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[4].f[0];  // 002DF4DA addss xmm2, xmm4
    W32(c.ebx, c.xmm[2].u[0]);  // 002DF4DE movss [ebx], xmm2
    LoadSS(c, 2, R32(c.eax + 0x10u));  // 002DF4E2 movss xmm2, dword ptr [eax+0x10]
    LoadSS(c, 4, R32(c.eax + 0x18u));  // 002DF4E7 movss xmm4, dword ptr [eax+0x18]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 002DF4EC mulss xmm4, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 002DF4F0 mulss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[4].f[0];  // 002DF4F4 addss xmm2, xmm4
    LoadSS(c, 4, R32(c.eax + 0x14u));  // 002DF4F8 movss xmm4, dword ptr [eax+0x14]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 002DF4FD mulss xmm4, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[4].f[0];  // 002DF501 addss xmm2, xmm4
    W32(c.ebx + 0xCu, c.xmm[2].u[0]);  // 002DF505 movss [ebx+0x0C], xmm2
    LoadSS(c, 2, R32(c.eax + 0x20u));  // 002DF50A movss xmm2, dword ptr [eax+0x20]
    LoadSS(c, 4, R32(c.eax + 0x28u));  // 002DF50F movss xmm4, dword ptr [eax+0x28]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 002DF514 mulss xmm4, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 002DF518 mulss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[4].f[0];  // 002DF51C addss xmm2, xmm4
    LoadSS(c, 4, R32(c.eax + 0x24u));  // 002DF520 movss xmm4, dword ptr [eax+0x24]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 002DF525 mulss xmm4, xmm1
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 002DF529 movss xmm1, dword ptr [esp+0x24]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[4].f[0];  // 002DF52F addss xmm2, xmm4
    W32(c.ebx + 0x18u, c.xmm[2].u[0]);  // 002DF533 movss [ebx+0x18], xmm2
    LoadSS(c, 5, R32(c.eax + 0x4u));  // 002DF538 movss xmm5, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 002DF53D movss xmm2, dword ptr [esp+0x30]
    LoadSS(c, 6, R32(c.eax + 0x8u));  // 002DF543 movss xmm6, dword ptr [eax+0x08]
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[2].f[0];  // 002DF548 mulss xmm5, xmm2
    c.xmm[4] = c.xmm[1];  // 002DF54C movaps xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.eax);  // 002DF54F mulss xmm4, [eax]
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[4].f[0];  // 002DF553 addss xmm5, xmm4
    LoadSS(c, 4, R32(c.esp + 0x3Cu));  // 002DF557 movss xmm4, dword ptr [esp+0x3C]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[4].f[0];  // 002DF55D mulss xmm6, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];  // 002DF561 addss xmm5, xmm6
    W32(c.ebx + 0x4u, c.xmm[5].u[0]);  // 002DF565 movss [ebx+0x04], xmm5
    LoadSS(c, 5, R32(c.eax + 0x10u));  // 002DF56A movss xmm5, dword ptr [eax+0x10]
    LoadSS(c, 6, R32(c.eax + 0x18u));  // 002DF56F movss xmm6, dword ptr [eax+0x18]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[4].f[0];  // 002DF574 mulss xmm6, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[1].f[0];  // 002DF578 mulss xmm5, xmm1
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];  // 002DF57C addss xmm5, xmm6
    LoadSS(c, 6, R32(c.eax + 0x14u));  // 002DF580 movss xmm6, dword ptr [eax+0x14]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[2].f[0];  // 002DF585 mulss xmm6, xmm2
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];  // 002DF589 addss xmm5, xmm6
    W32(c.ebx + 0x10u, c.xmm[5].u[0]);  // 002DF58D movss [ebx+0x10], xmm5
    LoadSS(c, 5, R32(c.eax + 0x20u));  // 002DF592 movss xmm5, dword ptr [eax+0x20]
    LoadSS(c, 6, R32(c.eax + 0x28u));  // 002DF597 movss xmm6, dword ptr [eax+0x28]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[4].f[0];  // 002DF59C mulss xmm6, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[1].f[0];  // 002DF5A0 mulss xmm5, xmm1
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];  // 002DF5A4 addss xmm5, xmm6
    LoadSS(c, 6, R32(c.eax + 0x24u));  // 002DF5A8 movss xmm6, dword ptr [eax+0x24]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[2].f[0];  // 002DF5AD mulss xmm6, xmm2
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 002DF5B1 movss xmm2, dword ptr [esp+0x28]
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];  // 002DF5B7 addss xmm5, xmm6
    W32(c.ebx + 0x1Cu, c.xmm[5].u[0]);  // 002DF5BB movss [ebx+0x1C], xmm5
    LoadSS(c, 6, R32(c.eax + 0x4u));  // 002DF5C0 movss xmm6, dword ptr [eax+0x04]
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0x34u);  // 002DF5C5 mulss xmm6, [esp+0x34]
    LoadSS(c, 7, R32(c.eax + 0x8u));  // 002DF5CB movss xmm7, dword ptr [eax+0x08]
    c.xmm[5] = c.xmm[2];  // 002DF5D0 movaps xmm5, xmm2
    c.xmm[5].f[0] = c.xmm[5].f[0] * F(c.eax);  // 002DF5D3 mulss xmm5, [eax]
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[5].f[0];  // 002DF5D7 addss xmm6, xmm5
    LoadSS(c, 5, R32(c.esp + 0x40u));  // 002DF5DB movss xmm5, dword ptr [esp+0x40]
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[5].f[0];  // 002DF5E1 mulss xmm7, xmm5
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[7].f[0];  // 002DF5E5 addss xmm6, xmm7
    W32(c.ebx + 0x8u, c.xmm[6].u[0]);  // 002DF5E9 movss [ebx+0x08], xmm6
    LoadSS(c, 6, R32(c.eax + 0x10u));  // 002DF5EE movss xmm6, dword ptr [eax+0x10]
    LoadSS(c, 7, R32(c.eax + 0x18u));  // 002DF5F3 movss xmm7, dword ptr [eax+0x18]
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[5].f[0];  // 002DF5F8 mulss xmm7, xmm5
    LoadSS(c, 5, R32(c.eax + 0x14u));  // 002DF5FC movss xmm5, dword ptr [eax+0x14]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[2].f[0];  // 002DF601 mulss xmm6, xmm2
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[7].f[0];  // 002DF605 addss xmm6, xmm7
    c.xmm[5].f[0] = c.xmm[5].f[0] * F(c.esp + 0x34u);  // 002DF609 mulss xmm5, [esp+0x34]
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[5].f[0];  // 002DF60F addss xmm6, xmm5
    W32(c.ebx + 0x14u, c.xmm[6].u[0]);  // 002DF613 movss [ebx+0x14], xmm6
    LoadSS(c, 6, R32(c.eax + 0x20u));  // 002DF618 movss xmm6, dword ptr [eax+0x20]
    LoadSS(c, 5, R32(c.eax + 0x28u));  // 002DF61D movss xmm5, dword ptr [eax+0x28]
    LoadSS(c, 7, R32(c.eax + 0x24u));  // 002DF622 movss xmm7, dword ptr [eax+0x24]
    c.xmm[5].f[0] = c.xmm[5].f[0] * F(c.esp + 0x40u);  // 002DF627 mulss xmm5, [esp+0x40]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[2].f[0];  // 002DF62D mulss xmm6, xmm2
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[5].f[0];  // 002DF631 addss xmm6, xmm5
    LoadSS(c, 5, R32(c.esp + 0x34u));  // 002DF635 movss xmm5, dword ptr [esp+0x34]
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[5].f[0];  // 002DF63B mulss xmm7, xmm5
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[7].f[0];  // 002DF63F addss xmm6, xmm7
    W32(c.ebx + 0x20u, c.xmm[6].u[0]);  // 002DF643 movss [ebx+0x20], xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x30u);  // 002DF648 mulss xmm0, [eax+0x30]
    LoadSS(c, 6, R32(c.eax + 0x38u));  // 002DF64D movss xmm6, dword ptr [eax+0x38]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[3].f[0];  // 002DF652 mulss xmm6, xmm3
    LoadSS(c, 3, R32(c.eax + 0x34u));  // 002DF656 movss xmm3, dword ptr [eax+0x34]
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.esp + 0x2Cu);  // 002DF65B mulss xmm3, [esp+0x2C]
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[3].f[0];  // 002DF661 addss xmm6, xmm3
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[0].f[0];  // 002DF665 addss xmm6, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] + F(c.esp + 0x44u);  // 002DF669 addss xmm6, [esp+0x44]
    W32(c.ebx + 0x24u, c.xmm[6].u[0]);  // 002DF66F movss [ebx+0x24], xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x30u);  // 002DF674 mulss xmm1, [eax+0x30]
    LoadSS(c, 0, R32(c.eax + 0x34u));  // 002DF679 movss xmm0, dword ptr [eax+0x34]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x30u);  // 002DF67E mulss xmm0, [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002DF684 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x38u));  // 002DF688 movss xmm1, dword ptr [eax+0x38]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];  // 002DF68D mulss xmm1, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002DF691 addss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x48u);  // 002DF695 addss xmm0, [esp+0x48]
    W32(c.ebx + 0x28u, c.xmm[0].u[0]);  // 002DF69B movss [ebx+0x28], xmm0
    LoadSS(c, 0, R32(c.eax + 0x34u));  // 002DF6A0 movss xmm0, dword ptr [eax+0x34]
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x30u);  // 002DF6A5 mulss xmm2, [eax+0x30]
    LoadSS(c, 1, R32(c.eax + 0x38u));  // 002DF6AA movss xmm1, dword ptr [eax+0x38]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x40u);  // 002DF6AF mulss xmm1, [esp+0x40]
    c.edi = Pop(c);  // 002DF6B5 pop edi
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];  // 002DF6B6 mulss xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002DF6BA addss xmm0, xmm2
    c.esi = Pop(c);  // 002DF6BE pop esi
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002DF6BF addss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x44u);  // 002DF6C3 addss xmm0, [esp+0x44]
    c.ebp = Pop(c);  // 002DF6C9 pop ebp
    W32(c.ebx + 0x2Cu, c.xmm[0].u[0]);  // 002DF6CA movss [ebx+0x2C], xmm0
    c.ebx = Pop(c);  // 002DF6CF pop ebx
    c.esp = c.esp + 0x40u;  // 002DF6D0 add esp, 0x40
    return Ret(c);  // 002DF6D3 ret
loc_002DF6D4:
    c.eax = c.ebp + 0x150u;  // 002DF6D4 lea eax, [ebp+0x150]
    Push(c, c.ebx);  // 002DF6DA push ebx
    c.esi = c.ebx + 0x18u;  // 002DF6DB lea esi, [ebx+0x18]
    Push(c, c.eax);  // 002DF6DE push eax
    CallAt(c, 0x002A2AF0, 0x002DF6E4);  // 002DF6DF call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 002DF6E4 xorps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002DF6E7 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x1Cu);  // 002DF6EA subss xmm1, [esp+0x1C]
    W32(c.ebx + 0xCu, c.xmm[1].u[0]);  // 002DF6F0 movss [ebx+0x0C], xmm1
    c.xmm[1] = c.xmm[0];  // 002DF6F5 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x20u);  // 002DF6F8 subss xmm1, [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 002DF6FE subss xmm0, [esp+0x24]
    W32(c.ebx + 0x10u, c.xmm[1].u[0]);  // 002DF704 movss [ebx+0x10], xmm1
    W32(c.ebx + 0x14u, c.xmm[0].u[0]);  // 002DF709 movss [ebx+0x14], xmm0
    c.ecx = R32(c.ebp + 0x140u);  // 002DF70E mov ecx, [ebp+0x140]
    c.esp = c.esp + 0x8u;  // 002DF714 add esp, 0x08
    W32(c.ebx + 0x24u, c.ecx);  // 002DF717 mov [ebx+0x24], ecx
    c.edx = R32(c.ebp + 0x144u);  // 002DF71A mov edx, [ebp+0x144]
    c.edi = Pop(c);  // 002DF720 pop edi
    W32(c.ebx + 0x28u, c.edx);  // 002DF721 mov [ebx+0x28], edx
    c.eax = R32(c.ebp + 0x148u);  // 002DF724 mov eax, [ebp+0x148]
    c.esi = Pop(c);  // 002DF72A pop esi
    c.ebp = Pop(c);  // 002DF72B pop ebp
    W32(c.ebx + 0x2Cu, c.eax);  // 002DF72C mov [ebx+0x2C], eax
    c.ebx = Pop(c);  // 002DF72F pop ebx
    c.esp = c.esp + 0x40u;  // 002DF730 add esp, 0x40
    return Ret(c);  // 002DF733 ret
}
}  // namespace decomp

DECOMP_FUNC(002D7850) { decomp::DObj_CalcBoneMatrix_r(ctx); }
DECOMP_FUNC(002DF3E0) { decomp::G_GetTagParentMatrix(ctx); }

// ---- a3 round 10 ----
// Agent 3, round 10: actor, vehicle, mover, cgame, file system, stream, input and front end functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n10.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// FS_AddGameDirectory (0029CB60): adds a game directory to the search path
void FS_AddGameDirectory(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 0029CB60 mov eax, [esp+0x08]
    c.esp = c.esp - 0x100u;  // 0029CB64 sub esp, 0x100
    Push(c, c.ebx);  // 0029CB6A push ebx
    Push(c, c.ebp);  // 0029CB6B push ebp
    c.ebp = R32(c.esp + 0x10Cu);  // 0029CB6C mov ebp, [esp+0x10C]
    c.ebx = 0u;  // 0029CB73 xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 0029CB77 push esi
    Push(c, c.edi);  // 0029CB78 push edi
    if (ua == ub) goto loc_0029CBB0;  // 0029CB79 jz 0x0029CBB0
    c.eax = R32(c.esp + 0x11Cu);  // 0029CB7B mov eax, [esp+0x11C]
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_0029CB94;  // 0029CB84 jl 0x0029CB94
    if (int32_t(c.eax) >= int32_t(0xEu)) goto loc_0029CB94;  // 0029CB89 jnl 0x0029CB94
    c.eax = R32(c.eax * 8 + 0x8D4CA8u);  // 0029CB8B mov eax, [eax*8+0x8D4CA8]
    goto loc_0029CB99;  // 0029CB92 jmp 0x0029CB99
loc_0029CB94:
    c.eax = R32(0x8D4CA8u);  // 0029CB94 mov eax, [0x008D4CA8]
loc_0029CB99:
    Push(c, c.eax);  // 0029CB99 push eax
    Push(c, c.ecx);  // 0029CB9A push ecx
    Push(c, 0x82D7D0u);  // 0029CB9B push 0x82D7D0
    c.esi = 0x80u;  // 0029CBA0 mov esi, 0x80
    c.edi = c.esp + 0x1Cu;  // 0029CBA5 lea edi, [esp+0x1C]
    CallAt(c, 0x002A9460, 0x0029CBAE);  // 0029CBA9 call 0x002A9460
    goto loc_0029CBC4;  // 0029CBAE jmp 0x0029CBC4
loc_0029CBB0:
    Push(c, 0x7Fu);  // 0029CBB0 push 0x7F
    Push(c, c.ecx);  // 0029CBB2 push ecx
    c.eax = c.esp + 0x18u;  // 0029CBB3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0029CBB7 push eax
    CallAt(c, 0x001EED80, 0x0029CBBD);  // 0029CBB8 call 0x001EED80
    W8(c.esp + 0x9Bu, uint8_t((c.ebx & 0xFF)));  // 0029CBBD mov byte ptr [esp+0x9B], bl
loc_0029CBC4:
    c.esi = R32(0x95F578u);  // 0029CBC4 mov esi, [0x0095F578]
    c.esp = c.esp + 0xCu;  // 0029CBCA add esp, 0x0C
    if (c.esi == c.ebx) goto loc_0029CC1A;  // 0029CBCF jz 0x0029CC1A
loc_0029CBD1:
    c.eax = R32(c.esi + 0x8u);  // 0029CBD1 mov eax, [esi+0x08]
    if (c.eax == c.ebx) goto loc_0029CC14;  // 0029CBD6 jz 0x0029CC14
    if (c.ebp == c.ebx) goto loc_0029CC14;  // 0029CBDA jz 0x0029CC14
    Push(c, 0x1869Fu);  // 0029CBDC push 0x1869F
    Push(c, c.ebp);  // 0029CBE1 push ebp
    Push(c, c.eax);  // 0029CBE2 push eax
    CallAt(c, 0x000441C0, 0x0029CBE8);  // 0029CBE3 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 0029CBE8 add esp, 0x0C
    if (c.eax != c.ebx) goto loc_0029CC14;  // 0029CBED jnz 0x0029CC14
    c.eax = R32(c.esi + 0x8u);  // 0029CBEF mov eax, [esi+0x08]
    c.eax = c.eax + 0x80u;  // 0029CBF2 add eax, 0x80
    if (c.eax == 0) goto loc_0029CC14;  // 0029CBF7 jz 0x0029CC14
    Push(c, 0x1869Fu);  // 0029CBF9 push 0x1869F
    c.ecx = c.esp + 0x14u;  // 0029CBFE lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0029CC02 push ecx
    Push(c, c.eax);  // 0029CC03 push eax
    CallAt(c, 0x000441C0, 0x0029CC09);  // 0029CC04 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 0029CC09 add esp, 0x0C
    if (c.eax == c.ebx) goto loc_0029CD2C;  // 0029CC0E jz 0x0029CD2C
loc_0029CC14:
    c.esi = R32(c.esi);  // 0029CC14 mov esi, [esi]
    if (c.esi != c.ebx) goto loc_0029CBD1;  // 0029CC18 jnz 0x0029CBD1
loc_0029CC1A:
    ua = R32(c.esp + 0x118u); ub = c.ebx;
    c.eax = c.esp + 0x10u;  // 0029CC21 lea eax, [esp+0x10]
    if (ua == ub) goto loc_0029CC76;  // 0029CC25 jz 0x0029CC76
    Push(c, c.ebx);  // 0029CC27 push ebx
    c.edx = c.esp + 0x94u;  // 0029CC28 lea edx, [esp+0x94]
    Push(c, c.edx);  // 0029CC2F push edx
    Push(c, 0x82DFEBu);  // 0029CC30 push 0x82DFEB
    c.ecx = c.ebp;  // 0029CC35 mov ecx, ebp
    CallAt(c, 0x00297EF0, 0x0029CC3C);  // 0029CC37 call 0x00297EF0
    c.eax = c.esp + 0x9Cu;  // 0029CC3C lea eax, [esp+0x9C]
    c.esp = c.esp + 0xCu;  // 0029CC43 add esp, 0x0C
    c.edx = c.eax + 0x1u;  // 0029CC46 lea edx, [eax+0x01]
    c.esp = c.esp;  // 0029CC49 lea esp, [esp]
loc_0029CC50:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0029CC50 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0029CC52 inc eax
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_0029CC50;  // 0029CC55 jnz 0x0029CC50
    c.eax = c.eax - c.edx;  // 0029CC57 sub eax, edx
    W8(c.esp + c.eax * 1 + 0x8Fu, uint8_t((c.ebx & 0xFF)));  // 0029CC59 mov byte ptr [esp+eax*1+0x8F], bl
    c.eax = c.esp + 0x90u;  // 0029CC60 lea eax, [esp+0x90]
    CallAt(c, 0x00223040, 0x0029CC6C);  // 0029CC67 call 0x00223040
    if (c.eax == 0) goto loc_0029CD2C;  // 0029CC6E jz 0x0029CD2C
    goto loc_0029CC8C;  // 0029CC74 jmp 0x0029CC8C
loc_0029CC76:
    Push(c, 0x7Fu);  // 0029CC76 push 0x7F
    Push(c, c.eax);  // 0029CC78 push eax
    Push(c, 0x93FC30u);  // 0029CC79 push 0x93FC30
    CallAt(c, 0x001EED80, 0x0029CC83);  // 0029CC7E call 0x001EED80
    c.esp = c.esp + 0xCu;  // 0029CC83 add esp, 0x0C
    W8(0x93FCAFu, uint8_t((c.ebx & 0xFF)));  // 0029CC86 mov byte ptr [0x0093FCAF], bl
loc_0029CC8C:
    Push(c, 0x14u);  // 0029CC8C push 0x14
    CallAt(c, 0x00042C10, 0x0029CC93);  // 0029CC8E call 0x00042C10
    Push(c, 0x14u);  // 0029CC93 push 0x14
    c.esi = c.eax;  // 0029CC95 mov esi, eax
    Push(c, c.ebx);  // 0029CC97 push ebx
    Push(c, c.esi);  // 0029CC98 push esi
    CallAt(c, 0x002971A0, 0x0029CC9E);  // 0029CC99 call 0x002971A0
    Push(c, 0x100u);  // 0029CC9E push 0x100
    CallAt(c, 0x00042C10, 0x0029CCA8);  // 0029CCA3 call 0x00042C10
    Push(c, 0x100u);  // 0029CCA8 push 0x100
    c.edi = c.eax;  // 0029CCAD mov edi, eax
    Push(c, c.ebx);  // 0029CCAF push ebx
    Push(c, c.edi);  // 0029CCB0 push edi
    CallAt(c, 0x002971A0, 0x0029CCB6);  // 0029CCB1 call 0x002971A0
    Push(c, 0x7Fu);  // 0029CCB6 push 0x7F
    Push(c, c.ebp);  // 0029CCB8 push ebp
    Push(c, c.edi);  // 0029CCB9 push edi
    W32(c.esi + 0x8u, c.edi);  // 0029CCBA mov [esi+0x08], edi
    CallAt(c, 0x001EED80, 0x0029CCC2);  // 0029CCBD call 0x001EED80
    W8(c.edi + 0x7Fu, uint8_t((c.ebx & 0xFF)));  // 0029CCC2 mov byte ptr [edi+0x7F], bl
    c.edi = R32(c.esi + 0x8u);  // 0029CCC5 mov edi, [esi+0x08]
    Push(c, 0x7Fu);  // 0029CCC8 push 0x7F
    c.ecx = c.esp + 0x40u;  // 0029CCCA lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0029CCCE push ecx
    c.edi = c.edi + 0x80u;  // 0029CCCF add edi, 0x80
    Push(c, c.edi);  // 0029CCD5 push edi
    CallAt(c, 0x001EED80, 0x0029CCDB);  // 0029CCD6 call 0x001EED80
    c.eax = R32(c.esp + 0x150u);  // 0029CCDB mov eax, [esp+0x150]
    c.edx = R32(c.esp + 0x154u);  // 0029CCE2 mov edx, [esp+0x154]
    W8(c.edi + 0x7Fu, uint8_t((c.ebx & 0xFF)));  // 0029CCE9 mov byte ptr [edi+0x7F], bl
    c.esp = c.esp + 0x38u;  // 0029CCEC add esp, 0x38
    W32(c.esi + 0xCu, c.eax);  // 0029CCEF mov [esi+0x0C], eax
    ua = c.eax; ub = c.ebx;
    c.eax = R32(0x95F578u);  // 0029CCF4 mov eax, [0x0095F578]
    W32(c.esi + 0x10u, c.edx);  // 0029CCF9 mov [esi+0x10], edx
    if (ua == ub) goto loc_0029CD24;  // 0029CCFC jz 0x0029CD24
    if (c.eax == c.ebx) goto loc_0029CD24;  // 0029CD00 jz 0x0029CD24
    if (R32(c.eax) == c.ebx) goto loc_0029CD13;  // 0029CD04 jz 0x0029CD13
loc_0029CD06:
    c.ecx = R32(c.eax);  // 0029CD06 mov ecx, [eax]
    if (R32(c.ecx + 0xCu) != c.ebx) goto loc_0029CD13;  // 0029CD0B jnz 0x0029CD13
    c.eax = c.ecx;  // 0029CD0D mov eax, ecx
    if (R32(c.eax) != c.ebx) goto loc_0029CD06;  // 0029CD11 jnz 0x0029CD06
loc_0029CD13:
    c.ecx = R32(c.eax);  // 0029CD13 mov ecx, [eax]
    c.edi = Pop(c);  // 0029CD15 pop edi
    W32(c.esi, c.ecx);  // 0029CD16 mov [esi], ecx
    W32(c.eax, c.esi);  // 0029CD18 mov [eax], esi
    c.esi = Pop(c);  // 0029CD1A pop esi
    c.ebp = Pop(c);  // 0029CD1B pop ebp
    c.ebx = Pop(c);  // 0029CD1C pop ebx
    c.esp = c.esp + 0x100u;  // 0029CD1D add esp, 0x100
    return Ret(c);  // 0029CD23 ret
loc_0029CD24:
    W32(c.esi, c.eax);  // 0029CD24 mov [esi], eax
    W32(0x95F578u, c.esi);  // 0029CD26 mov [0x0095F578], esi
loc_0029CD2C:
    c.edi = Pop(c);  // 0029CD2C pop edi
    c.esi = Pop(c);  // 0029CD2D pop esi
    c.ebp = Pop(c);  // 0029CD2E pop ebp
    c.ebx = Pop(c);  // 0029CD2F pop ebx
    c.esp = c.esp + 0x100u;  // 0029CD30 add esp, 0x100
    return Ret(c);  // 0029CD36 ret
}
}  // namespace decomp

DECOMP_FUNC(0029CB60) { decomp::FS_AddGameDirectory(ctx); }
