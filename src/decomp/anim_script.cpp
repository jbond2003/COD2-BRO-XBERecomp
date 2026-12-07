// The AI's animation scripts: the per-script weight tables, the script objects and their teardown, the name hash,
// the clip channel lookups and the small containers around them, and the animscript event builder and starter.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

#include <vector>

namespace decomp {
namespace {

constexpr uint32_t kFree = 0x000428D0;      // the game's operator delete (cdecl)
constexpr uint32_t kAlloc = 0x00093950;     // an aligned allocation (size, alignment, flags; cdecl)
constexpr uint32_t kFreeAligned = 0x000939B0;  // its free (cdecl)
constexpr uint32_t kBaseDtor = 0x0028D7D0;  // the base class destructor (ecx this)
constexpr uint32_t kSetRef = 0x0011D5D0;    // a script reference set to the argument (ecx the slot; ret 4)

// the end of a deleting destructor: frees this when bit 0 of flags is set; this in eax
uint32_t DeleteIf(uint32_t self, uint32_t flags) {
    if (flags & 1) Call(kFree, {self});
    return self;
}


// packed SSE values as the game's code handles them, lane by lane, with the instructions it uses
struct V4 {
    uint32_t u[4] = {};
    float f(int i) const { return std::bit_cast<float>(u[i]); }
    static V4 Load(uint32_t addr) {
        V4 v;
        for (int i = 0; i < 4; i++) v.u[i] = at<uint32_t>(addr, uint32_t(i) * 4);
        return v;
    }
    static V4 Reg(int r) {
        V4 v;
        for (int i = 0; i < 4; i++) v.u[i] = t_ctx->xmm[r].u[i];
        return v;
    }
    void Store(uint32_t addr) const {
        for (int i = 0; i < 4; i++) at<uint32_t>(addr, uint32_t(i) * 4) = u[i];
    }
    void ToReg(int r) const {
        for (int i = 0; i < 4; i++) t_ctx->xmm[r].u[i] = u[i];
    }
};
V4 Scalar(float x) {
    V4 v;
    v.u[0] = Bits(x);
    return v;
}
V4 Shufps(const V4& d, const V4& s, uint32_t imm) {
    V4 r;
    r.u[0] = d.u[imm & 3];
    r.u[1] = d.u[(imm >> 2) & 3];
    r.u[2] = s.u[(imm >> 4) & 3];
    r.u[3] = s.u[(imm >> 6) & 3];
    return r;
}
V4 Addps(const V4& a, const V4& b) {
    V4 r;
    for (int i = 0; i < 4; i++) {
        const float x = a.f(i) + b.f(i);
        r.u[i] = Bits(x);
    }
    return r;
}
V4 Subps(const V4& a, const V4& b) {
    V4 r;
    for (int i = 0; i < 4; i++) {
        const float x = a.f(i) - b.f(i);
        r.u[i] = Bits(x);
    }
    return r;
}
V4 Mulps(const V4& a, const V4& b) {
    V4 r;
    for (int i = 0; i < 4; i++) {
        const float x = a.f(i) * b.f(i);
        r.u[i] = Bits(x);
    }
    return r;
}
V4 Xorps(const V4& a, const V4& b) {
    V4 r;
    for (int i = 0; i < 4; i++) r.u[i] = a.u[i] ^ b.u[i];
    return r;
}

}  // namespace

// AnimWeights_Construct: the weights (esi) for the anim tree (eax): its count (+0x7c) of zeroed floats, allocated
// 4-aligned at +8; this in eax
uint32_t AnimWeights_Construct(uint32_t self, uint32_t tree) {
    at<uint32_t>(self, 4) = tree;
    at<uint32_t>(self, 0) = 0x00832758;
    const uint32_t weights =
        CallRegs(kAlloc, {{&X86Context::esi, self}}, {at<uint32_t>(tree, 0x7C) << 2, 4, 0});
    at<uint32_t>(self, 8) = weights;
    const uint32_t bytes = at<uint32_t>(at<uint32_t>(self, 4), 0x7C) << 2;
    for (uint32_t i = 0; i < bytes; i++) at<uint8_t>(weights, i) = 0;
    return self;
}

// AnimWeights_SetAll: every weight of the weights (ecx) to value (xmm0); eax ends at the count
uint32_t AnimWeights_SetAll(uint32_t self, float value) {
    uint32_t i = 0;
    for (; int32_t(i) < at<int32_t>(at<uint32_t>(self, 4), 0x7C); i++) at<float>(at<uint32_t>(self, 8), i * 4) = value;
    return i;
}

// the weights' deleting destructor: frees the weights (+8); this in eax
uint32_t AnimWeights_DeletingDtor(uint32_t self, uint32_t flags) {
    at<uint32_t>(self, 0) = 0x00832758;
    CallRegs(kFreeAligned, {{&X86Context::esi, self}}, {at<uint32_t>(self, 8)});
    return DeleteIf(self, flags);
}

// clears the first dword of the object
void AnimScript_ClearFirst(uint32_t self) { at<uint32_t>(self, 0) = 0; }

// a stored offset made a pointer: *slot += **slot; the old pointer in eax, the new in edx
uint32_t AnimScript_FixupOffset(uint32_t slot, uint32_t& edx) {
    const uint32_t p = at<uint32_t>(slot, 0);
    edx = at<uint32_t>(p, 0) + p;
    at<uint32_t>(slot, 0) = edx;
    return p;
}

// a script reference (ecx) cleared to none; this in eax
uint32_t AnimScriptRef_Construct(uint32_t self) {
    CallRegs(kSetRef, {{&X86Context::ecx, self}, {&X86Context::esi, self}}, {0});
    return self;
}

// deleting destructors that only put the base back (vtable 0x00832634 and 0x0083261c); this in eax
uint32_t AnimScriptNode_DeletingDtor(uint32_t self, uint32_t vtable, uint32_t flags) {
    at<uint32_t>(self, 0) = vtable;
    CallRegs(kBaseDtor, {{&X86Context::ecx, self}, {&X86Context::esi, self}}, {});
    return DeleteIf(self, flags);
}

// the command handler's deleting destructor: removes its console command (0x00833520) first; this in eax
uint32_t AnimScriptCmd_DeletingDtor(uint32_t self, uint32_t flags) {
    at<uint32_t>(self, 0) = 0x00832788;
    CallRegs(0x002B1DC0, {{&X86Context::esi, self}}, {0x00833520});
    CallRegs(kBaseDtor, {{&X86Context::ecx, self}, {&X86Context::esi, self}}, {});
    return DeleteIf(self, flags);
}

// the manager's deleting destructor: empties its list at +0x190 (0x0001fda0) first; this in eax
uint32_t AnimScriptManager_DeletingDtor(uint32_t self, uint32_t flags) {
    at<uint32_t>(self, 0) = 0x00832734;
    CallRegs(0x0001FDA0, {{&X86Context::esi, self + 0x190}, {&X86Context::edi, self}}, {});
    CallRegs(kBaseDtor, {{&X86Context::ecx, self}, {&X86Context::esi, self + 0x190}, {&X86Context::edi, self}}, {});
    return DeleteIf(self, flags);
}

// NAL_AsGenericClip: the clip when its type (+0) is the generic one (0x00903fdc), else 0
uint32_t NAL_AsGenericClip(uint32_t clip) {
    if (clip != 0 && at<uint32_t>(clip, 0) == title_global<uint32_t>(0x00903FDC)) return clip;
    return 0;
}

// AnimWeightRef_GetA/B: the weight slot a reference points at in the weights: for an empty reference the shared
// default (0x0098ad20 or 0x0098ad1c), else weights +8 indexed by the tree's base (+0x24) plus the reference's +8
uint32_t AnimWeightRef_Get(uint32_t ref, uint32_t weights, uint32_t fallback) {
    if (at<uint32_t>(ref, 0) == 0) return fallback;
    const uint32_t index = at<uint32_t>(at<uint32_t>(ref, 4), 0x24) + at<uint32_t>(ref, 8);
    return at<uint32_t>(weights, 8) + index * 4;
}

// the case-folded hash of a name: h = rotl(h, 5) ^ c for each character, upper case folded through the C library
uint32_t AnimScript_HashName(uint32_t name) {
    uint32_t h = 0;
    for (uint32_t p = name; at<uint8_t>(p, 0) != 0; p++) {
        const int32_t c = at<int8_t>(p, 0);
        int8_t folded = int8_t(c);
        if (Call(0x001EEF49, {uint32_t(c)}) != 0) folded = int8_t(Call(0x001EED48, {uint32_t(c)}));
        h = ((h >> 27) | (h << 5)) ^ uint32_t(int32_t(folded));
    }
    return h;
}

// the entry (0x50 bytes) of the table (ecx: count, entries) whose +0x48 is key (edi), or 0
uint32_t AnimScript_FindEntry(uint32_t table, uint32_t key) {
    const uint32_t count = at<uint32_t>(table, 0);
    const uint32_t entries = at<uint32_t>(table, 4);
    for (uint32_t i = 0; i < count; i++)
        if (at<uint32_t>(entries + i * 0x50, 0x48) == key) return entries + i * 0x50;
    return 0;
}

// appends count consecutive indices from base to the word list at 0x00902964's count; eax ends at count
uint32_t AnimScript_AppendIndices(uint32_t list, uint32_t count, uint32_t base) {
    uint32_t i = 0;
    for (; i < count; i++) {
        at<uint16_t>(list, title_global<uint32_t>(0x00902964) * 2) = uint16_t(base + i);
        title_global<uint32_t>(0x00902964) += 1;
    }
    return i;
}

// clears the script state (esi): its counts and the 0x400 script references from +0x558; this in eax
uint32_t AnimScriptState_Clear(uint32_t self) {
    at<uint32_t>(self, 0x80) = 0;
    at<uint32_t>(self, 0x9C) = 0;
    at<uint32_t>(self, 0xB8) = 0;
    at<uint32_t>(self, 0x488) = 0;
    at<uint32_t>(self, 0x4E0) = 0;
    at<uint32_t>(self, 0x4E4) = 0;
    at<uint32_t>(self, 0x524) = 0;
    for (uint32_t i = 0; i < 0x400; i++)
        CallRegs(kSetRef, {{&X86Context::ecx, self + 0x558 + i * 4}, {&X86Context::ebx, self + 0x558 + i * 4},
                           {&X86Context::ebp, 0x400 - i}, {&X86Context::edi, 0}},
                 {0});
    at<uint32_t>(self, 0x21F0) = 0;
    at<uint32_t>(self, 0x220C) = 0;
    at<uint32_t>(self, 0x2228) = 0;
    at<uint32_t>(self, 0x25F8) = 0;
    at<uint32_t>(self, 0x2650) = 0;
    at<uint32_t>(self, 0x2654) = 0;
    at<uint32_t>(self, 0x2694) = 0;
    return self;
}

// empties the two short strings of the object (esi; at +4 and +0x20, freed when they were on the heap)
void AnimScriptNames_Clear(uint32_t self) {
    if (at<uint32_t>(self, 0x34) >= 0x10) Call(kFree, {at<uint32_t>(self, 0x20)});
    at<uint32_t>(self, 0x34) = 0x0F;
    at<uint32_t>(self, 0x30) = 0;
    at<uint8_t>(self, 0x20) = 0;
    if (at<uint32_t>(self, 0x18) >= 0x10) Call(kFree, {at<uint32_t>(self, 4)});
    at<uint32_t>(self, 0x14) = 0;
    at<uint32_t>(self, 0x18) = 0x0F;
    at<uint8_t>(self, 4) = 0;
}

// the script object (esi): four empty short strings, two empty lists (0x00021a00 and 0x00021ee0, each its own
// sentinel) and the rest cleared, then 0x002c5ac0; this in eax
uint32_t AnimScriptObject_Construct(uint32_t self) {
    for (uint32_t s = 0; s < 4; s++) {
        at<uint32_t>(self, 0x1C + s * 0x1C) = 0x0F;
        at<uint32_t>(self, 0x18 + s * 0x1C) = 0;
        at<uint8_t>(self, 0x08 + s * 0x1C) = 0;
    }
    uint32_t list = CallRegs(0x00021A00, {{&X86Context::esi, self}, {&X86Context::ebx, 0}}, {});
    at<uint32_t>(self, 0x7C) = list;
    at<uint8_t>(list, 0x65) = 1;
    at<uint32_t>(at<uint32_t>(self, 0x7C), 4) = at<uint32_t>(self, 0x7C);
    at<uint32_t>(at<uint32_t>(self, 0x7C), 0) = at<uint32_t>(self, 0x7C);
    at<uint32_t>(at<uint32_t>(self, 0x7C), 8) = at<uint32_t>(self, 0x7C);
    at<uint32_t>(self, 0x80) = 0;
    at<uint32_t>(self, 0x8C) = 0;
    at<uint32_t>(self, 0x90) = 0;
    at<uint32_t>(self, 0x94) = 0;
    list = CallRegs(0x00021EE0, {{&X86Context::esi, self}, {&X86Context::ebx, 0}}, {});
    at<uint32_t>(self, 0x9C) = list;
    at<uint8_t>(list, 0x2D) = 1;
    at<uint32_t>(at<uint32_t>(self, 0x9C), 4) = at<uint32_t>(self, 0x9C);
    at<uint32_t>(at<uint32_t>(self, 0x9C), 0) = at<uint32_t>(self, 0x9C);
    at<uint32_t>(at<uint32_t>(self, 0x9C), 8) = at<uint32_t>(self, 0x9C);
    at<uint32_t>(self, 0xA0) = 0;
    CallRegs(0x002C5AC0, {{&X86Context::ebx, self}, {&X86Context::esi, self}}, {0});
    return self;
}

// AnimScript_Destroy: the script (ecx): deletes its handler (+0xc8, virtual deleting destructor), clears the
// script flags of its entity (+0x2c handle) in +0x2a4, destroys its references (+0x30, a counted array of 0xc
// bytes) and frees it; eax as the free leaves it
uint32_t AnimScript_Destroy(uint32_t self) {
    const uint32_t handler = at<uint32_t>(self, 0xC8);
    if (handler != 0)
        CallRegs(at<uint32_t>(at<uint32_t>(handler, 0), 4), {{&X86Context::ecx, handler}, {&X86Context::ebx, self}}, {1});
    const uint32_t handle = at<uint32_t>(self, 0x2C);
    const uint32_t slot = handle & 0xFFF;
    if (int32_t(slot) < 0x540 && (handle >> 12) == title_global<uint32_t>(0x0097A96C + slot * 8)) {
        const uint32_t ent = title_global<uint32_t>(0x0097A968 + slot * 8);
        if (ent != 0) at<uint32_t>(ent, 0x2A4) &= 0x3BFFFFFFu;
    }
    const uint32_t refs = at<uint32_t>(self, 0x30);
    if (refs != 0) {
        const int32_t n = at<int32_t>(refs, uint32_t(-4));
        uint32_t ref = refs + uint32_t(n) * 0xC;
        for (int32_t i = n; i > 0; i--) {
            ref -= 0xC;
            CallRegs(0x0011D640, {{&X86Context::ecx, ref}, {&X86Context::ebx, self}, {&X86Context::esi, ref},
                                  {&X86Context::ebp, refs - 4}, {&X86Context::edi, uint32_t(i)}},
                     {});
        }
        Call(kFree, {refs - 4});
    }
    at<uint32_t>(self, 0x30) = 0;
    return Call(kFree, {self});
}

// NAL_Clip_FindPosOriChannel / NAL_Clip_FindFloat3Channel: the channel of the clip (esi) whose names match (the
// bone name, 8 dwords, against the channel's +0; the parent name against the clip's name table +0x74 by the
// channel's +0x20) and whose group's object is of the type (0x00909824 or 0x00909820). out gets {clip, group, index
// in the group, ...}; the last three words start as what lies on the stack below the call, as in the game, and the
// game returns the last of them when found; else eax ends at the group count
uint32_t NAL_Clip_FindChannel(uint32_t clip, uint32_t out, uint32_t parent, uint32_t bone, uint32_t type) {
    X86Context& ctx = *t_ctx;
    const uint32_t e = ctx.esp;
    const uint32_t stale0 = title_global<uint32_t>(e - 0xC), stale1 = title_global<uint32_t>(e - 8),
                   stale2 = title_global<uint32_t>(e - 4);
    at<uint32_t>(out, 0) = 0;
    at<uint32_t>(out, 4) = stale0;
    at<uint32_t>(out, 8) = stale1;
    at<uint32_t>(out, 0xC) = stale2;
    const int32_t groups = at<int32_t>(clip, 0x84);
    if (groups <= 0) return 0;
    uint32_t channel = 0;
    int32_t i = 0;
    for (; i < groups; i++) {
        const uint32_t group = at<uint32_t>(clip, 0x88) + uint32_t(i) * 0x30;
        for (int32_t k = 0; k < at<int32_t>(group, 0x28); k++, channel++) {
            const uint32_t ch = at<uint32_t>(clip, 0x80) + channel * 0x28;
            bool same = true;
            for (uint32_t w = 0; w < 8 && same; w++) same = at<uint32_t>(bone, w * 4) == at<uint32_t>(ch, w * 4);
            if (!same) continue;
            const uint32_t name = at<uint32_t>(clip, 0x74) + at<uint32_t>(ch, 0x20) * 0x30;
            for (uint32_t w = 0; w < 8 && same; w++) same = at<uint32_t>(parent, w * 4) == at<uint32_t>(name, w * 4);
            if (!same) continue;
            const uint32_t object = at<uint32_t>(group, 0x20);
            if (CallRegs(at<uint32_t>(at<uint32_t>(object, 0), 0), {{&X86Context::ecx, object}, {&X86Context::esi, clip}}, {}) != type)
                continue;
            at<uint32_t>(out, 0) = clip;
            at<uint32_t>(out, 4) = at<uint32_t>(clip, 0x88) + uint32_t(i) * 0x30;
            at<uint32_t>(out, 8) = uint32_t(k);
            at<uint32_t>(out, 0xC) = stale2;
            return stale2;
        }
    }
    return uint32_t(i);
}

// the right-most node of a tree below node (the +8 links until a nil node, flag +0x29)
uint32_t AnimTree_Rightmost(uint32_t node) {
    while (at<uint8_t>(at<uint32_t>(node, 8), 0x29) == 0) node = at<uint32_t>(node, 8);
    return node;
}

// the left-most node of a tree below node (the +0 links until a nil node, flag +0x29)
uint32_t AnimTree_Leftmost(uint32_t node) {
    while (at<uint8_t>(at<uint32_t>(node, 0), 0x29) == 0) node = at<uint32_t>(node, 0);
    return node;
}

// a map node (esi) with links (eax, ecx, edx), a value copied from value (0x00022900) and its colour; the node in eax
uint32_t AnimMapNode_Construct(uint32_t node, uint32_t left, uint32_t parent, uint32_t right, uint32_t value, uint8_t colour) {
    at<uint32_t>(node, 0) = left;
    at<uint32_t>(node, 4) = parent;
    at<uint32_t>(node, 8) = right;
    CallRegs(0x00022900, {{&X86Context::eax, value}, {&X86Context::edi, node + 0xC}, {&X86Context::esi, node}}, {});
    at<uint8_t>(node, 0x64) = colour;
    at<uint8_t>(node, 0x65) = 0;
    return node;
}

// a string-keyed map node (esi) with links (eax, ecx, edx), the key copied from key with its +0x1c, and its colour;
// the node in eax
uint32_t AnimNameNode_Construct(uint32_t node, uint32_t left, uint32_t parent, uint32_t right, uint32_t key, uint8_t colour) {
    at<uint32_t>(node, 4) = parent;
    at<uint32_t>(node, 0) = left;
    at<uint32_t>(node, 8) = right;
    const uint32_t str = node + 0xC;
    at<uint32_t>(str, 0x18) = 0x0F;
    at<uint32_t>(str, 0x14) = 0;
    at<uint8_t>(str, 4) = 0;
    CallRegs(0x00014CE0, {{&X86Context::ecx, str}, {&X86Context::edi, str}, {&X86Context::esi, node}, {&X86Context::ebp, key}},
             {key, 0, 0xFFFFFFFFu});
    at<uint32_t>(str, 0x1C) = at<uint32_t>(key, 0x1C);
    at<uint8_t>(node, 0x2C) = colour;
    at<uint8_t>(node, 0x2D) = 0;
    return node;
}

// fills the dwords from first up to last with *value; eax ends at last
uint32_t AnimFill32(uint32_t first, uint32_t last, uint32_t value) {
    for (; first != last; first += 4) at<uint32_t>(first, 0) = at<uint32_t>(value, 0);
    return first;
}

// the strings (0x1c bytes) from first (eax) up to last (edi) each assigned from source (ebx); eax as the last
// assignment leaves it
uint32_t AnimStrings_FillFrom(uint32_t first, uint32_t last, uint32_t source) {
    uint32_t eax = first;
    for (uint32_t s = first; s != last; s += 0x1C)
        eax = CallRegs(0x00014CE0, {{&X86Context::ecx, s}, {&X86Context::esi, s}}, {source, 0, 0xFFFFFFFFu});
    return eax;
}

// copies the strings (0x1c bytes) of [first (ebx), last (eax)) backward to end at dest (ecx); the new start in eax
uint32_t AnimStrings_CopyBackward(uint32_t first, uint32_t last, uint32_t dest) {
    while (first != last) {
        last -= 0x1C;
        dest -= 0x1C;
        CallRegs(0x00014CE0, {{&X86Context::ecx, dest}, {&X86Context::esi, last}, {&X86Context::edi, dest}}, {last, 0, 0xFFFFFFFFu});
    }
    return dest;
}

// releases an anim object (edi) with its slot index (esi): 0x0023cea0, then back to its pool (0x0028bfc0, the pool
// of slot esi below 0x63 at 0x0095f638 +0x38) or, when that refuses or there is no slot, freed; eax as the last
// call leaves it
uint32_t AnimObject_Release(uint32_t object, uint32_t slot, uint32_t eax) {
    if (object == 0) return eax;
    eax = CallRegs(0x0023CEA0, {{&X86Context::edi, object}, {&X86Context::esi, slot}}, {object});
    if (slot != 0xFFFFFFFFu) {
        const uint32_t pool = (int32_t(slot) >= 0 && int32_t(slot) < 0x63) ? at<uint32_t>(title_global<uint32_t>(0x0095F638), 0x38 + slot * 4) : 0;
        eax = CallRegs(0x0028BFC0, {{&X86Context::ecx, pool}, {&X86Context::edi, object}, {&X86Context::esi, slot}}, {object});
        if (eax & 0xFF) return eax;
    }
    return CallRegs(kFree, {{&X86Context::edi, object}, {&X86Context::esi, slot}}, {object});
}

// the next node of a tree iterator (edx): the left-most below the right child, else up past the parents it is the
// right child of; nothing for the nil node. eax as the walk leaves it (the nil node reached, or the new node)
uint32_t AnimTreeIter_Next(uint32_t it) {
    uint32_t node = at<uint32_t>(it, 0);
    if (at<uint8_t>(node, 0x29) != 0) return node;
    uint32_t right = at<uint32_t>(node, 8);
    if (at<uint8_t>(right, 0x29) == 0) {
        uint32_t left = at<uint32_t>(right, 0);
        while (at<uint8_t>(left, 0x29) == 0) {
            right = left;
            left = at<uint32_t>(right, 0);
        }
        at<uint32_t>(it, 0) = right;
        return left;
    }
    uint32_t parent = at<uint32_t>(node, 4);
    while (at<uint8_t>(parent, 0x29) == 0 && at<uint32_t>(it, 0) == at<uint32_t>(parent, 8)) {
        at<uint32_t>(it, 0) = parent;
        parent = at<uint32_t>(parent, 4);
    }
    at<uint32_t>(it, 0) = parent;
    return parent;
}

// a map value (edi) copied from another (eax): its three short strings (+0, +0x1c, +0x38) and +0x54; dst in eax
uint32_t AnimMapValue_Copy(uint32_t dst, uint32_t src) {
    for (uint32_t k = 0; k < 3; k++) {
        const uint32_t str = dst + k * 0x1C;
        at<uint32_t>(str, 0x18) = 0x0F;
        at<uint32_t>(str, 0x14) = 0;
        at<uint8_t>(str, 4) = 0;
        CallRegs(0x00014CE0, {{&X86Context::ecx, str}, {&X86Context::ebx, 0}, {&X86Context::edi, dst},
                              {&X86Context::esi, k == 0 ? src : dst + 0x1C}, {&X86Context::ebp, src + 0x1C}},
                 {src + k * 0x1C, 0, 0xFFFFFFFFu});
    }
    at<uint32_t>(dst + 0x1C, 0x38) = at<uint32_t>(src + 0x1C, 0x38);
    return dst;
}

// fixes up the stored offsets a loader (the argument: +0 the owner with its bit set at +0x54, +4 the block with
// its first bit +0x24 and count +0x28, +0xc the cursor) reaches: the cursor 4-aligned, then for each of the
// block's bits that is set the cursor follows its stored offset; eax ends at the block
uint32_t AnimLoader_SkipOffsets(uint32_t loader) {
    const uint32_t cursor = at<uint32_t>(loader, 0xC);
    at<uint32_t>(cursor, 0) = (at<uint32_t>(cursor, 0) + 3) & ~3u;
    uint32_t block = at<uint32_t>(loader, 4);
    for (int32_t i = 0; i < at<int32_t>(block, 0x28); i++) {
        const int32_t bit = at<int32_t>(block, 0x24) + i;
        const uint32_t word = at<uint32_t>(at<uint32_t>(at<uint32_t>(loader, 0), 0x54), uint32_t(bit / 32) * 4);
        if (word & (1u << (uint32_t(bit) & 0x1F))) {
            const uint32_t p = at<uint32_t>(cursor, 0);
            at<uint32_t>(cursor, 0) = at<uint32_t>(p, 0) + p;
        }
        block = at<uint32_t>(loader, 4);
    }
    return block;
}

namespace {
// the anim name hash with ASCII-only folding (A-Z to lower case, as the notetrack loader inlines it)
uint32_t HashNameAscii(uint32_t s) {
    uint32_t h = 0;
    if (s == 0) return 0;
    for (; at<uint8_t>(s, 0) != 0; s++) {
        int8_t c = at<int8_t>(s, 0);
        if (c >= 0x41 && c <= 0x5A) c = int8_t(c + 0x20);
        h = ((h >> 27) | (h << 5)) ^ uint32_t(int32_t(c));
    }
    return h;
}

// a 32-byte anim name built from a string (0x00011060)
void MakeName(uint32_t dst, uint32_t str) { CallRegs(0x00011060, {{&X86Context::ecx, dst}}, {str}); }
}  // namespace

// AnimScript_LoadNotetracks: the script's (ecx) notetrack references (+0x30, a counted array of 0xc bytes) rebuilt
// from the clip (the argument, when it is of type 0x00903f98): the notetracks of its "notetrack" channel (0x00022be0,
// then 0x00022d10) by name hash and time over the clip's frame count (+0x44), or two empty ones; then the "end"
// note at 1.0 and a terminator at 0x0083ee54, with the allocator's flags (0x0095f5d0) off meanwhile. The clip's
// player (0x00087dd0, 0x30 bytes) in eax, or 0
uint32_t AnimScript_LoadNotetracks(uint32_t self, uint32_t arg) {
    const uint8_t saved = title_global<uint8_t>(0x0095F5D0);
    title_global<uint8_t>(0x0095F5D1) = 0;
    title_global<uint8_t>(0x0095F5D0) = 0;
    const uint32_t clip = (arg != 0 && at<uint32_t>(arg, 0) == title_global<uint32_t>(0x00903F98)) ? arg : 0;
    const uint32_t old = at<uint32_t>(self, 0x30);
    if (old != 0) {
        const int32_t n = at<int32_t>(old, uint32_t(-4));
        uint32_t ref = old + uint32_t(n) * 0xC;
        for (int32_t i = n; i > 0; i--) {
            ref -= 0xC;
            CallRegs(0x0011D640, {{&X86Context::ecx, ref}, {&X86Context::esi, ref}, {&X86Context::ebx, old - 4},
                                  {&X86Context::ebp, self}, {&X86Context::edi, uint32_t(i)}},
                     {});
        }
        Call(kFree, {old - 4});
    }
    at<uint32_t>(self, 0x30) = 0;
    uint32_t refs = 0, cursor = 0;
    uint32_t notes = 0;
    bool timed = false;
    float frames = 0.0f, last = 0.0f;
    {
        GuestArray<uint32_t, 8> a({}), b({});
        GuestArray<uint32_t, 4> record({});
        MakeName(a.addr(), 0x00832B1C);
        MakeName(b.addr(), 0x00832B10);
        CallRegs(0x00022BE0, {{&X86Context::edi, at<uint32_t>(clip, 0x30)}, {&X86Context::ebp, self}},
                 {record.addr(), b.addr(), a.addr()});
        if (at<uint32_t>(record.addr(), 0) == 0) {
            MakeName(b.addr(), 0x00832B1C);
            MakeName(a.addr(), 0x00832B04);
            CallRegs(0x00022BE0, {{&X86Context::edi, at<uint32_t>(clip, 0x30)}, {&X86Context::ebp, self}},
                     {record.addr(), a.addr(), b.addr()});
        }
        if (at<uint32_t>(record.addr(), 0) != 0)
            notes = CallRegs(0x00022D10, {{&X86Context::ebx, clip}, {&X86Context::ebp, self}}, {record.addr()});
    }
    if (notes != 0) {
        const int32_t strings = at<int32_t>(notes, 8);
        std::vector<uint32_t> names(strings > 0 ? size_t(strings) : 0);
        uint32_t str = notes + at<uint32_t>(notes, 4) * 8 + 0xC;
        for (int32_t i = 0; i < strings; i++) {
            names[size_t(i)] = str;
            uint32_t len = 0;
            while (at<uint8_t>(str, len) != 0) len++;
            str += len + 1;
        }
        const uint32_t m = at<uint32_t>(notes, 4) + 2;
        const uint32_t block = Call(0x00042C30, {m * 12 + 4});
        if (block != 0) {
            at<uint32_t>(block, 0) = m;
            for (uint32_t k = 0; k < m; k++)
                CallRegs(kSetRef, {{&X86Context::ecx, block + 4 + k * 0xC}, {&X86Context::esi, block + 4 + k * 0xC},
                                   {&X86Context::ebx, notes}, {&X86Context::ebp, block + 4}, {&X86Context::edi, m - k}},
                         {0});
            refs = block + 4;
        }
        at<uint32_t>(self, 0x30) = refs;
        cursor = refs;
        if (at<uint32_t>(notes, 8) != 0) {
            for (int32_t j = 0; j < at<int32_t>(notes, 4); j++) {
                const uint32_t idx = at<uint32_t>(notes, 0xC + uint32_t(j) * 8);
                const uint32_t name = idx < names.size() ? names[idx] : 0;
                CallRegs(0x0011DD20, {{&X86Context::ecx, cursor}, {&X86Context::esi, cursor}, {&X86Context::ebx, notes},
                                      {&X86Context::edi, uint32_t(j)}},
                         {name});
                at<uint32_t>(cursor, 4) = HashNameAscii(name);
                const float t = float(at<int32_t>(notes, 0x10 + uint32_t(j) * 8));
                frames = float(at<int32_t>(clip, 0x44));
                last = t / frames;
                timed = true;
                at<float>(cursor, 8) = last;
                cursor += 0xC;
            }
        }
    } else {
        const uint32_t block = Call(0x00042C30, {0x1C});
        if (block != 0) {
            at<uint32_t>(block, 0) = 2;
            refs = block + 4;
            CallRegs(0x00011240, {{&X86Context::esi, refs}, {&X86Context::ebp, self}}, {refs, 0x0C, 2, 0x0001DC00});
        }
        at<uint32_t>(self, 0x30) = refs;
        cursor = refs;
    }
    CallRegs(0x0011DD20, {{&X86Context::ecx, cursor}, {&X86Context::esi, cursor}}, {0x00832B28});
    if (!(title_global<uint8_t>(0x0098BB70) & 1)) {
        title_global<uint32_t>(0x0098BB70) |= 1;
        title_global<uint32_t>(0x0098BB6C) = HashNameAscii(0x00832B28);
    }
    at<uint32_t>(cursor, 4) = title_global<uint32_t>(0x0098BB6C);
    at<float>(cursor, 8) = g(0x0083EB20);
    const uint32_t name = at<uint32_t>(cursor, 0xC);
    cursor += 0xC;
    if (name != 0) {
        CallRegs(0x0011D5B0, {{&X86Context::ecx, name}, {&X86Context::esi, cursor}}, {});
        at<uint32_t>(cursor, 0) = 0;
    }
    at<uint32_t>(cursor, 4) = 0;
    at<float>(cursor, 8) = g(0x0083EE54);
    X86Context& ctx = *t_ctx;
    const X86Xmm zero{};
    ctx.xmm[0] = zero;
    ctx.xmm[0].u[0] = Bits(g(0x0083EE54));
    if (timed) {
        ctx.xmm[1] = zero;
        ctx.xmm[1].u[0] = Bits(frames);
    }
    const uint32_t data = at<uint32_t>(clip, 0x30);
    uint32_t eax = 0;
    const uint32_t player = CallRegs(kAlloc, {{&X86Context::esi, data}, {&X86Context::edi, clip}}, {0x30, 4, 0});
    if (player != 0)
        eax = CallRegs(0x00087DD0, {{&X86Context::ecx, player}, {&X86Context::esi, data}, {&X86Context::edi, clip}}, {clip, data});
    title_global<uint8_t>(0x0095F5D1) = 0;
    title_global<uint8_t>(0x0095F5D0) = saved;
    return eax;
}

namespace {

// the rotation rows of a unit quaternion (16-byte aligned: x, y, z, w) into m +0, +0x10, +0x20, the shared SSE
// steps of 0x1C890 and 0x1CBE0; xmm0..xmm7 as the game leaves them
void QuatRows(uint32_t m, uint32_t quat) {
    V4 x0 = V4::Load(quat);
    V4 x5 = V4::Load(0x0082E6B0);
    V4 x1 = Addps(x0, x0);
    V4 x2 = Shufps(x1, x1, 0xFF);
    V4 x3 = x2;
    x2 = Mulps(x0, x3);
    x3 = Xorps(V4::Load(0x0082E0B0), x2);
    V4 x4 = Shufps(x2, x2, 0xFF);
    x4 = Subps(x4, x5);
    V4 x6 = Shufps(x0, x0, 0x00);
    V4 x7 = Mulps(x1, x6);
    x5 = Shufps(x4, x3, 0x20);
    x5 = Shufps(x5, x2, 0x58);
    x5 = Addps(x5, x7);
    const V4 row0tmp = x5;
    x5 = Shufps(x2, x4, 0x02);
    x6 = Shufps(x5, x3, 0x08);
    x3 = Shufps(x3, x2, 0x01);
    x2 = Shufps(x0, x0, 0xAA);
    x5 = Shufps(x0, x0, 0x55);
    x0 = row0tmp;
    x7 = x1;
    x1 = Mulps(x1, x2);
    x2 = x0;
    x3 = Shufps(x3, x4, 0x08);
    x3 = Addps(x3, x1);
    x1 = V4::Load(0x0082E6A0);
    x2 = Shufps(x2, x1, 0x0A);
    x0 = Shufps(x0, x2, 0x84);
    x0.Store(m);
    x7 = Mulps(x7, x5);
    x6 = Addps(x6, x7);
    x0 = Shufps(x6, x1, 0x0A);
    x6 = Shufps(x6, x0, 0x84);
    x6.Store(m + 0x10);
    x0 = Shufps(x3, x1, 0x0A);
    x3 = Shufps(x3, x0, 0x84);
    x3.Store(m + 0x20);
    x0.ToReg(0), x1.ToReg(1), x2.ToReg(2), x3.ToReg(3), x4.ToReg(4), x5.ToReg(5), x6.ToReg(6), x7.ToReg(7);
}

}  // namespace

// a unit quaternion (the argument, 16-byte aligned: x, y, z, w) as the rows of a 3x4 matrix (ecx; rows 16 bytes,
// the fourth column 0 and +0x3c 1), in the game's SSE steps
void AnimQuat_ToMatrix(uint32_t m, uint32_t quat) {
    at<float>(m, 0x1C) = 0.0f;
    at<float>(m, 0x0C) = 0.0f;
    at<float>(m, 0x38) = 0.0f;
    at<float>(m, 0x34) = 0.0f;
    at<float>(m, 0x30) = 0.0f;
    at<float>(m, 0x2C) = 0.0f;
    at<float>(m, 0x3C) = g(0x0083EB20);
    QuatRows(m, quat);
}

// a rotation (quaternion at src) and translation (src+0x10, 3 floats) as a 3x4 matrix (out, the fourth column 0
// and +0x3c 1)
void AnimQuatPos_ToMatrix(uint32_t out, uint32_t src) {
    at<float>(out, 0x1C) = 0.0f;
    at<float>(out, 0x0C) = 0.0f;
    at<float>(out, 0x2C) = 0.0f;
    at<float>(out, 0x3C) = g(0x0083EB20);
    QuatRows(out, src);
    at<uint32_t>(out, 0x30) = at<uint32_t>(src, 0x10);
    at<uint32_t>(out, 0x34) = at<uint32_t>(src, 0x14);
    at<uint32_t>(out, 0x38) = at<uint32_t>(src, 0x18);
}

// the point (second argument, 4 floats) through the matrix (third argument: rows at +0, +0x10, +0x20, the
// translation at +0x30) into out (first argument, 3 floats); xmm0..xmm3 as the game leaves them
void AnimMatrix_TransformPoint(uint32_t out, uint32_t point, uint32_t m) {
    V4 x0 = V4::Load(point);
    V4 x2 = V4::Load(m);
    V4 x3 = V4::Load(m + 0x10);
    V4 x1 = Shufps(x0, x0, 0x00);
    x2 = Mulps(x2, x1);
    x1 = Addps(V4::Load(m + 0x30), x2);
    x2 = Shufps(x0, x0, 0x55);
    x3 = Mulps(x3, x2);
    x2 = Shufps(x0, x0, 0xAA);
    x0 = Mulps(V4::Load(m + 0x20), x2);
    x1 = Addps(x1, x3);
    x1 = Addps(x1, x0);
    at<uint32_t>(out, 0) = x1.u[0];
    at<uint32_t>(out, 4) = x1.u[1];
    at<uint32_t>(out, 8) = x1.u[2];
    Scalar(x1.f(2)).ToReg(0);
    x1.ToReg(1), x2.ToReg(2), x3.ToReg(3);
}


// two rotation+translation transforms (16-byte aligned quaternion, then translation at +0x10) combined into out:
// the quaternion product of a and b, and a's translation turned by b's rotation plus b's translation
void AnimTransform_Multiply(uint32_t out, uint32_t a, uint32_t b) {
    const V4 x0in = V4::Load(b);
    const V4 x1 = V4::Load(a);
    V4 x2 = Mulps(x1, x0in);
    V4 x3 = Shufps(x2, x2, 0x4E);
    x3 = Addps(x3, x2);
    x2 = Shufps(x1, x1, 0xC9);
    const V4 x4a = Mulps(x2, x0in);
    x2 = Shufps(x0in, x0in, 0xC9);
    V4 x5 = Mulps(x1, x2);
    x2 = Subps(x5, x4a);
    V4 x4 = V4::Load(0x008375D0);
    x5 = Shufps(x3, x3, 0x11);
    x5 = Addps(x5, x3);
    x3 = Shufps(x2, x2, 0xC9);
    x2 = Shufps(x0in, x0in, 0xFF);
    x5 = Mulps(x5, x4);
    x4 = Mulps(x1, x2);
    x2 = Shufps(x1, x1, 0xFF);
    V4 x0 = Mulps(x0in, x2);
    x0 = Addps(x0, x4);
    x0 = Addps(x0, x3);
    x0 = Subps(x0, x5);
    GuestArray<uint32_t, 4> quat({x0.u[0], x0.u[1], x0.u[2], x0.u[3]});
    GuestArray<uint32_t, 16> matrix({});
    GuestArray<uint32_t, 4> point({});
    AnimQuat_ToMatrix(matrix.addr(), b);
    AnimMatrix_TransformPoint(point.addr(), a + 0x10, matrix.addr());
    float s0 = at<float>(point.addr(), 0);
    float s1 = at<float>(point.addr(), 4);
    float s2 = at<float>(point.addr(), 8);
    s0 = s0 + at<float>(b, 0x10);
    s1 = s1 + at<float>(b, 0x14);
    s2 = s2 + at<float>(b, 0x18);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, i * 4) = at<uint32_t>(quat.addr(), i * 4);
    at<float>(out, 0x10) = s0;
    at<float>(out, 0x14) = s1;
    at<float>(out, 0x18) = s2;
    Scalar(s0).ToReg(0), Scalar(s1).ToReg(1), Scalar(s2).ToReg(2);
}


// Mat44_MultiplyInPlace: m (ecx; four rows of 4 floats, the last the translation) times b (second argument): each
// row of m becomes x * b0 + y * b1 + z * b2 (the last also + b3), written back to m and copied to out (first
// argument); xmm0..xmm6 as the game leaves them
void Mat44_MultiplyInPlace(uint32_t out, uint32_t b, uint32_t m) {
    const V4 b0 = V4::Load(b);
    const V4 b1 = V4::Load(b + 0x10);
    const V4 b2 = V4::Load(b + 0x20);
    const V4 m0 = V4::Load(m);
    const V4 m1 = V4::Load(m + 0x10);
    const V4 m2 = V4::Load(m + 0x20);
    const V4 m3 = V4::Load(m + 0x30);
    V4 row[3];
    V4 x5, x6;
    const V4* in[3] = {&m0, &m1, &m2};
    for (int i = 0; i < 3; i++) {
        V4 r = Mulps(b0, Shufps(*in[i], *in[i], 0x00));
        x6 = Mulps(b1, Shufps(*in[i], *in[i], 0x55));
        r = Addps(r, x6);
        x5 = Shufps(*in[i], *in[i], 0xAA);
        r = Addps(r, Mulps(b2, x5));
        row[i] = r;
    }
    const V4 b3 = V4::Load(b + 0x30);
    V4 x1 = Mulps(b0, Shufps(m3, m3, 0x00));
    x1 = Addps(b3, x1);
    const V4 x4 = Shufps(m3, m3, 0x55);
    x1 = Addps(x1, Mulps(b1, x4));
    const V4 x3 = Shufps(m3, m3, 0xAA);
    const V4 x0 = Mulps(b2, x3);
    x1 = Addps(x1, x0);
    row[0].Store(m);
    row[1].Store(m + 0x10);
    row[2].Store(m + 0x20);
    x1.Store(m + 0x30);
    row[0].Store(out);
    row[1].Store(out + 0x10);
    row[2].Store(out + 0x20);
    x1.Store(out + 0x30);
    x0.ToReg(0), x1.ToReg(1), m3.ToReg(2), x3.ToReg(3), x4.ToReg(4), x5.ToReg(5), x6.ToReg(6);
}

// Anim_CreateClipState: a clip's state object (0x10 bytes, NAL_AnimState_Init with the clip), allocated in the
// client's memory context (index, -1 for the current one); the state, or 0
uint32_t Anim_CreateClipState(uint32_t context, uint32_t clip) {
    uint8_t saved = 0;
    if (context != 0xFFFFFFFFu) {
        saved = title_global<uint8_t>(0x0095F5D0);
        const uint32_t stack = title_global<uint32_t>(0x0095F638);
        title_global<uint8_t>(0x0095F5D1) = 0;
        title_global<uint8_t>(0x0095F5D0) = 1;
        CallRegs(0x0028F6C0, {{&X86Context::esi, stack}, {&X86Context::edi, context}}, {});
    }
    const uint32_t p = Call(kAlloc, {0x10, 4, 0});
    const uint32_t state = p != 0 ? CallRegs(0x00087AD0, {{&X86Context::ecx, p}}, {clip, 0}) : 0;
    if (context != 0xFFFFFFFFu) {
        const uint32_t stack = title_global<uint32_t>(0x0095F638);
        title_global<uint8_t>(0x0095F5D1) = 0;
        title_global<uint8_t>(0x0095F5D0) = saved;
        CallRegs(0x0028C690, {{&X86Context::edx, stack}, {&X86Context::edi, context}}, {});
    }
    return state;
}

// Quat_Slerp (cdecl): out (unaligned) the blend of the aligned quaternions a and b at t: weights (1-t, t), or
// (1-t, -t) when their dot is negative; away from a dot of 1 ([0x0083efd8]) each weight w becomes sin(w*angle) /
// sin(angle) from a polynomial for the angle (two ranges split at [0x0083eb24], the upper one through an x87 sqrt)
// and a packed sine polynomial ([0x0082e850]); xmm0-xmm7 as the game leaves them
void Quat_Slerp(uint32_t out, uint32_t qa, uint32_t qb, float t) {
    V4 x[8];
    for (int r = 0; r < 8; r++) x[r] = V4::Reg(r);
    auto ss = [&](int d, char op, float s) {
        const float a = x[d].f(0);
        const float r = op == '+' ? a + s : op == '-' ? a - s : op == '*' ? a * s : a / s;
        x[d].u[0] = Bits(r);
    };
    x[7] = V4::Load(qa);
    x[6] = V4::Load(qb);
    x[0] = Mulps(x[7], x[6]);
    x[1] = Shufps(x[0], x[0], 0x0E);
    x[0] = Addps(x[0], x[1]);
    x[1] = Shufps(x[0], x[0], 0x01);
    ss(0, '+', x[1].f(0));
    x[1] = V4{};
    const float dot = x[0].f(0);
    x[4] = Scalar(dot);
    const float one = g(0x0083EB20);
    x[0] = Scalar(one);
    V4 w;
    if (0.0f > dot) {
        x[2] = Scalar(t);
        w.u[3] = x[1].u[0];
        x[3] = x[1];
        ss(0, '-', x[2].f(0));
        ss(3, '-', x[2].f(0));
        ss(1, '-', x[4].f(0));
        w.u[2] = Bits(one);
        w.u[1] = x[3].u[0];
        w.u[0] = x[0].u[0];
        x[4] = x[1];
    } else {
        w.u[3] = x[1].u[0];
        x[1] = Scalar(t);
        w.u[2] = x[0].u[0];
        ss(0, '-', x[1].f(0));
        w.u[1] = x[1].u[0];
        w.u[0] = x[0].u[0];
    }
    x[0] = w;
    x[1] = Scalar(g(0x0083EFD8));
    if (x[1].f(0) > x[4].f(0)) {
        x[1] = Scalar(g(0x0083EB24));
        if (x[1].f(0) > x[4].f(0)) {
            x[5] = x[4];
            ss(5, '*', x[4].f(0));
            x[2] = x[5];
            ss(2, '*', x[4].f(0));
            x[3] = x[2];
            ss(2, '*', g(0x0083EE9C));
            ss(3, '*', x[5].f(0));
            x[1] = x[3];
            ss(3, '*', g(0x0083EE98));
            ss(1, '*', x[5].f(0));
            ss(1, '*', g(0x0083EFD4));
            ss(1, '-', x[3].f(0));
            ss(1, '-', x[2].f(0));
            ss(1, '-', x[4].f(0));
            ss(1, '+', g(0x0083EE88));
        } else {
            const double d = X87(double(one) - double(x[4].f(0)));
            const double m = X87(d * double(g(0x0083EB24)));
            const float r = float(X87(std::sqrt(m)));
            x[4] = Scalar(r);
            x[5] = x[4];
            ss(5, '*', x[4].f(0));
            x[2] = x[5];
            ss(2, '*', x[4].f(0));
            ss(4, '*', g(0x0083EBA8));
            x[3] = x[2];
            ss(2, '*', g(0x0083EE90));
            ss(3, '*', x[5].f(0));
            x[1] = x[3];
            ss(3, '*', g(0x0083ED2C));
            ss(1, '*', x[5].f(0));
            ss(1, '*', g(0x0083EFD0));
            ss(1, '+', x[3].f(0));
            ss(1, '+', x[2].f(0));
            ss(1, '+', x[4].f(0));
        }
        x[4] = V4::Load(0x0082E850);
        x[1] = Shufps(x[1], x[1], 0x00);
        x[0] = Mulps(x[0], x[1]);
        x[1] = Mulps(x[0], x[0]);
        x[2] = x[1];
        x[3] = x[1];
        x[2] = Mulps(x[2], x[0]);
        x[3] = Mulps(x[3], x[2]);
        x[1] = Mulps(x[1], x[3]);
        x[5] = Shufps(x[4], x[4], 0xAA);
        x[1] = Mulps(x[1], x[5]);
        x[0] = Addps(x[0], x[1]);
        x[1] = Shufps(x[4], x[4], 0x55);
        x[3] = Mulps(x[3], x[1]);
        x[1] = Shufps(x[4], x[4], 0x00);
        x[2] = Mulps(x[2], x[1]);
        x[0] = Addps(x[0], x[3]);
        x[0] = Addps(x[0], x[2]);
        x[1] = Shufps(x[0], x[0], 0xAA);
        for (int i = 0; i < 4; i++) {
            const float q = x[0].f(i) / x[1].f(i);
            x[0].u[i] = Bits(q);
        }
    }
    x[1] = Shufps(x[0], x[0], 0x00);
    x[7] = Mulps(x[7], x[1]);
    x[2] = Shufps(x[0], x[0], 0x55);
    x[1] = x[7];
    x[6] = Mulps(x[6], x[2]);
    x[1] = Addps(x[1], x[6]);
    x[1].Store(out);
    for (int r = 0; r < 8; r++) x[r].ToReg(r);
}

// Quat_FromAxis3 (cdecl): out (aligned) the quaternion of the rotation matrix m (three aligned rows), from its
// trace past [0x0083efb8] or else its largest diagonal element: the root of 1 plus that sum (x87), the
// differences and sums of the off-diagonal pairs scaled by [0x0083eb24] over the root; xmm0-xmm5 as the game
// leaves them
void Quat_FromAxis3(uint32_t out, uint32_t m) {
    V4 x[6];
    for (int r = 0; r < 6; r++) x[r] = V4::Reg(r);
    auto ss = [&](int d, char op, float s) {
        const float a = x[d].f(0);
        const float r = op == '+' ? a + s : a - s;
        x[d].u[0] = Bits(r);
    };
    auto root = [&](float v) {
        const double sq = X87(std::sqrt(double(v)));
        return float(X87(double(g(0x0083EB24)) / sq));
    };
    const float one = g(0x0083EB20);
    x[2] = Scalar(at<float>(m, 0x28));
    x[1] = Scalar(at<float>(m, 0x14));
    x[0] = Scalar(at<float>(m, 0x00));
    x[3] = x[2];
    ss(3, '+', x[1].f(0));
    ss(3, '+', x[0].f(0));
    // comiss/jb: a NaN takes the diagonal branches
    const float trace = x[3].f(0), bound = g(0x0083EFB8);
    const bool by_trace = !(trace < bound) && trace == trace && bound == bound;
    if (by_trace) {
        ss(3, '+', one);
        const float r = root(x[3].f(0));
        x[1] = V4::Load(m);
        x[4] = V4::Load(m + 0x10);
        x[0] = Shufps(x[1], x[1], 0x55);
        x[2] = x[0];
        x[5] = Shufps(x[1], x[1], 0xAA);
        x[0] = Subps(x[4], x[2]);
        x[2] = V4::Load(m + 0x20);
        x[1] = Subps(x[5], x[2]);
        x[5] = Shufps(x[4], x[4], 0xAA);
        x[2] = Subps(x[2], x[5]);
        x[3] = Shufps(x[3], x[3], 0x00);
        x[2] = Shufps(x[2], x[1], 0x01);
        x[0] = Shufps(x[0], x[3], 0x00);
        x[2] = Shufps(x[2], x[0], 0x88);
        x[4] = Scalar(r);
        x[4] = Shufps(x[4], x[4], 0x00);
        x[2] = Mulps(x[2], x[4]);
        x[2].Store(out);
        for (int i = 0; i < 6; i++) x[i].ToReg(i);
        return;
    }
    if (x[1].f(0) > x[0].f(0) && x[1].f(0) > x[2].f(0)) {
        ss(1, '-', x[0].f(0));
        ss(1, '-', x[2].f(0));
        ss(1, '+', one);
        const float r = root(x[1].f(0));
        x[3] = V4::Load(m);
        x[2] = V4::Load(m + 0x20);
        x[0] = Shufps(x[3], x[3], 0xAA);
        x[4] = x[0];
        x[0] = V4::Load(m + 0x10);
        x[5] = Shufps(x[0], x[0], 0xAA);
        x[4] = Subps(x[4], x[2]);
        x[2] = Addps(x[2], x[5]);
        x[5] = Shufps(x[3], x[3], 0x55);
        x[0] = Addps(x[0], x[5]);
        x[2] = Shufps(x[2], x[4], 0x01);
        x[1] = Shufps(x[1], x[1], 0x00);
        x[3] = Scalar(r);
    } else if (!(x[1].f(0) > x[0].f(0)) && x[0].f(0) > x[2].f(0)) {
        ss(0, '-', x[1].f(0));
        ss(0, '-', x[2].f(0));
        ss(0, '+', one);
        const float r = root(x[0].f(0));
        x[1] = V4::Load(m + 0x10);
        x[2] = V4::Load(m + 0x20);
        x[3] = Shufps(x[1], x[1], 0xAA);
        x[4] = Subps(x[2], x[3]);
        x[3] = V4::Load(m);
        x[5] = Shufps(x[3], x[3], 0xAA);
        x[2] = Addps(x[2], x[5]);
        x[5] = Shufps(x[3], x[3], 0x55);
        x[1] = Addps(x[1], x[5]);
        x[2] = Shufps(x[2], x[4], 0x10);
        x[0] = Shufps(x[0], x[0], 0x00);
        x[3] = Scalar(r);
    } else {
        ss(2, '-', x[0].f(0));
        ss(2, '-', x[1].f(0));
        ss(2, '+', one);
        x[0] = x[2];
        const float r = root(x[0].f(0));
        x[1] = V4::Load(m);
        x[4] = V4::Load(m + 0x10);
        x[3] = V4::Load(m + 0x20);
        x[2] = Shufps(x[1], x[1], 0x55);
        x[5] = Subps(x[4], x[2]);
        x[2] = Shufps(x[4], x[4], 0xAA);
        x[4] = Addps(x[3], x[2]);
        x[2] = Shufps(x[1], x[1], 0xAA);
        x[3] = Addps(x[3], x[2]);
        x[0] = Shufps(x[0], x[0], 0x00);
        x[3] = Shufps(x[3], x[4], 0x10);
        x[0] = Shufps(x[0], x[5], 0x00);
        x[3] = Shufps(x[3], x[0], 0x88);
        x[1] = Scalar(r);
        x[1] = Shufps(x[1], x[1], 0x00);
        x[3] = Mulps(x[3], x[1]);
        x[3].Store(out);
        for (int i = 0; i < 6; i++) x[i].ToReg(i);
        return;
    }
    x[0] = Shufps(x[0], x[1], 0x00);
    x[3] = Shufps(x[3], x[3], 0x00);
    x[0] = Shufps(x[0], x[2], 0x88);
    x[0] = Mulps(x[0], x[3]);
    x[0].Store(out);
    for (int i = 0; i < 6; i++) x[i].ToReg(i);
}

namespace {

// a call made where the game's code makes it: its arguments pushed below the game's esp, the game's return address,
// the registers given; esp put back to `esp` after (cdecl or not), the result in eax
uint32_t CallAt(uint32_t esp, uint32_t ret, uint32_t fn, std::initializer_list<uint32_t> args,
                std::initializer_list<RegArg> regs = {}) {
    X86Context& ctx = *t_ctx;
    ctx.esp = esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        ctx.esp -= 4;
        kernel::W32(ctx.esp, *--p);
    }
    ctx.esp -= 4;
    kernel::W32(ctx.esp, ret);
    for (const RegArg& r : regs) ctx.*r.reg = r.value;
    {
        X86GuestFp guest_fp(ctx);
        x86_icall(ctx, kernel::g_base, fn);
    }
    ctx.esp = esp;
    return ctx.eax;
}

constexpr uint32_t kGetValue = 0x00024940;  // ParamChoice_GetValue (choice in edi, id in bx): the value's address or 0
constexpr uint32_t kHash = 0x00292FE0;      // Com_HashKeyNoCase (name in edx)
constexpr uint32_t kStrCtor = 0x0011EB50;   // a script string made from a C string (ecx the string; ret 4)
constexpr uint32_t kStrRelease = 0x0011D640;  // a script string released (ecx)
constexpr uint32_t kDefaultName = 0x0083A894;  // the name a choice without parameter 3 gets
constexpr uint32_t kHashInit = 0x0098BC0C;  // the bits of the hashes below made once

// a game import (0x95f49c) by its offset
uint32_t Import(uint32_t off) { return at<uint32_t>(title_global<uint32_t>(0x0095F49C), off); }

}  // namespace

// the animscript event (+8 the entity's handle, +0xc the anim, +0x10 failed, +0x14 the parameter definition, +0x18 the
// event's name, +0x1c the choice index) built: a parameter set (0x8376b8) on the stack gets the entity's anim script
// name (entity +0x264, past its 6-byte header) as parameter 0, the event name as 1 and the anim (when set) as 2, and
// is resolved into two choice lists. With no choice, or none past +0x1c (which is advanced), the event fails.
// Otherwise the choice's parameters are applied: 2 the anim (when the event has none), 4 an anim hashed and announced
// (import +0x854) with 3 (the tree, default 0x83a894); 7 and 8 an entity found by name (import +0x84, field
// 0x98a4d4) and a tag whose origin and angles (+0x4dc, +0x4e0) replace the entity's (+0x140, +0x150); with 4 the anim
// played there (+0x380); 5 a sound (+0xcc); 6 an anim of the default tree blended in (+0x4a0: 1, 0.1, 1, 1). The
// frame is the game's own (0x710 bytes, ebx, esi, ebp, edi saved): the set, the lists and the name buffer are passed
// by address, and every call is made at the game's esp with its return address
void AnimScript_BuildEvent(uint32_t event) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, ebx0 = ctx.ebx, esi0 = ctx.esi, ebp0 = ctx.ebp, edi0 = ctx.edi;
    const uint32_t frame = entry - 0x718, f4 = entry - 0x720, l = entry - 0x710;
    kernel::W32(entry - 0x714, ebx0);
    kernel::W32(entry - 0x718, esi0);
    const uint32_t name = l + 0x24, out = l + 0xA4, set = l + 0x2B0;
    at<uint32_t>(set, 4) = at<uint32_t>(event, 0x14);
    at<uint8_t>(event, 0x10) = 0;
    at<uint32_t>(out, 0) = 0;          // list 0 count
    at<uint32_t>(out, 0x104) = 0;      // list 1 count
    at<uint32_t>(out, 0x208) = 0;      // the best priority
    at<uint32_t>(set, 0) = 0x008376B8;
    CallAt(frame, 0x0020049A, 0x00023690, {}, {{&X86Context::eax, set + 8}});  // ParamList_Init
    const uint32_t handle = at<uint32_t>(event, 8), slot = handle & 0xFFF;
    at<uint8_t>(set, 0x258) = 0;
    at<uint32_t>(set, 0x45C) = 0;
    at<uint32_t>(l, 0) = 0;
    if (slot < 0x540 && (handle >> 12) == title_global<uint32_t>(0x0097A96C + slot * 8))
        at<uint32_t>(l, 0) = title_global<uint32_t>(0x0097A968 + slot * 8);
    const uint32_t script = at<uint32_t>(at<uint32_t>(l, 0), 0x264);
    // parameters 0, 1 and 2: copied into the name buffer (strncpy, 127 bytes and a 0), added with the flag set
    auto add = [&](uint32_t id, uint32_t text, uint32_t ret_copy, uint32_t ret_add) {
        CallAt(frame, ret_copy, 0x001EED80, {name, text, 0x7F});
        at<uint8_t>(name, 0x7F) = 0;
        CallAt(frame, ret_add, 0x00024630, {id, name, 1}, {{&X86Context::edx, set}});
    };
    add(0, script ? script + 6 : 0, 0x002004F8, 0x00200516);
    add(1, at<uint32_t>(event, 0x18), 0x00200526, 0x00200545);
    if (at<uint32_t>(event, 0x0C) != 0) add(2, at<uint32_t>(event, 0x0C), 0x00200559, 0x00200578);
    CallAt(frame, 0x00200591, at<uint32_t>(at<uint32_t>(set, 0), 4), {out}, {{&X86Context::ecx, set}});  // resolved
    const uint32_t count = at<uint32_t>(out, 0);
    auto restore = [&]() {
        ctx.esp = entry;
        ctx.ebx = ebx0, ctx.esi = esi0, ctx.ebp = ebp0, ctx.edi = edi0;
    };
    if (count == 0) {
        at<uint8_t>(event, 0x10) = 1;
        return restore();
    }
    kernel::W32(entry - 0x71C, ebp0);
    const uint32_t index = at<uint32_t>(event, 0x1C) + 1;
    at<uint32_t>(event, 0x1C) = index;
    if (count < index + 1) {
        at<uint8_t>(event, 0x10) = 1;
        return restore();
    }
    kernel::W32(entry - 0x720, edi0);
    const uint32_t choice = at<uint32_t>(out, 0x108 + index * 4);  // list 1, by an index checked against list 0
    // the value (its first word) of the choice's parameter id, or 0
    auto value = [&](uint32_t id, uint32_t ret) {
        const uint32_t p = CallAt(f4, ret, kGetValue, {}, {{&X86Context::ebx, id}, {&X86Context::edi, choice}});
        return p ? at<uint32_t>(p, 0) : 0;
    };
    auto hash = [&](uint32_t esp, uint32_t ret, uint32_t text) {
        return CallAt(esp, ret, kHash, {}, {{&X86Context::edx, text}});
    };
    auto tree = [&](uint32_t ret) {
        const uint32_t p = CallAt(f4, ret, kGetValue, {}, {{&X86Context::ebx, 3}, {&X86Context::edi, choice}});
        return p ? at<uint32_t>(p, 0) : kDefaultName;
    };
    if (at<uint32_t>(event, 0x0C) == 0) at<uint32_t>(event, 0x0C) = value(2, 0x002005E3);
    const uint32_t anim = hash(f4, 0x00200609, value(4, 0x002005FA));
    {
        const uint32_t tree_name = tree(0x00200615);
        kernel::W32(f4 - 4, anim);
        const uint32_t tree_hash = hash(f4 - 4, 0x0020062A, tree_name);
        CallAt(f4 - 4, 0x00200636, Import(0x854), {tree_hash});
    }
    at<uint32_t>(l, 4) = value(5, 0x00200643);  // a sound
    at<uint32_t>(l, 8) = hash(f4, 0x00200670, value(6, 0x00200661));  // an anim of the default tree
    const uint32_t target = value(7, 0x0020067E);
    const uint32_t tag = value(8, 0x00200692);
    const uint32_t ent = at<uint32_t>(l, 0);
    const uint32_t origin = l + 0x18, angles = l + 0x0C;
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(origin, i) = at<uint32_t>(ent, 0x140 + i);
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(angles, i) = at<uint32_t>(ent, 0x150 + i);
    if (target != 0) {
        CallAt(f4, 0x00200706, kStrCtor, {target}, {{&X86Context::ecx, l}});
        const uint32_t found = CallAt(f4, 0x00200724, Import(0x84), {l, title_global<uint32_t>(0x0098A4D4), 0, 0, 0});
        CallAt(f4, 0x00200732, kStrRelease, {}, {{&X86Context::ecx, l}});
        if (found != 0 && tag != 0) {
            CallAt(f4, 0x00200744, kStrCtor, {tag}, {{&X86Context::ecx, l}});
            CallAt(f4, 0x0020075B, Import(0x4DC), {found, origin, l});
            CallAt(f4, 0x00200767, kStrRelease, {}, {{&X86Context::ecx, l}});
            CallAt(f4, 0x00200771, kStrCtor, {tag}, {{&X86Context::ecx, l}});
            CallAt(f4, 0x00200788, Import(0x4E0), {found, angles, l});
            CallAt(f4, 0x00200794, kStrRelease, {}, {{&X86Context::ecx, l}});
        }
    }
    if (anim != 0) {
        const uint32_t tree_hash = hash(f4, 0x002007B8, tree(0x002007A6));
        const uint32_t clip = CallAt(f4, 0x002007C6, Import(0x854), {tree_hash, anim});
        if (!(title_global<uint8_t>(kHashInit) & 1)) {
            title_global<uint32_t>(kHashInit) = title_global<uint32_t>(kHashInit) | 1;
            title_global<uint32_t>(0x0098BC08) = hash(f4, 0x002007F2, 0x0083CE88);
        }
        CallAt(f4, 0x00200820, Import(0x380),
               {at<uint32_t>(event, 8), title_global<uint32_t>(0x0098BC08), origin, angles, clip});
    }
    const uint32_t sound = at<uint32_t>(l, 4);
    if (sound != 0) {
        if (!(title_global<uint8_t>(kHashInit) & 2)) {
            title_global<uint32_t>(kHashInit) = title_global<uint32_t>(kHashInit) | 2;
            title_global<uint32_t>(0x0098BC04) = hash(f4, 0x0020085B, 0x0083CE70);
        }
        CallAt(f4, 0x0020086A, kStrCtor, {sound}, {{&X86Context::ecx, l + 4}});
        CallAt(f4, 0x00200888, Import(0xCC), {at<uint32_t>(event, 8), l + 4, title_global<uint32_t>(0x0098BC04), 0});
        CallAt(f4, 0x00200894, kStrRelease, {}, {{&X86Context::ecx, l + 4}});
    }
    const uint32_t blend = at<uint32_t>(l, 8);
    if (blend != 0) {
        const uint32_t tree_hash = hash(f4, 0x002008BE, tree(0x002008AA));
        uint32_t made = title_global<uint32_t>(kHashInit);
        if (!(made & 4)) {
            made |= 4;
            title_global<uint32_t>(kHashInit) = made;
            title_global<uint32_t>(0x0098BC00) = hash(f4, 0x002008DE, kDefaultName);
        }
        if (!(made & 8)) {
            made |= 8;
            title_global<uint32_t>(kHashInit) = made;
            title_global<uint32_t>(0x0098BBFC) = hash(f4, 0x002008FB, 0x0083CE5C);
        }
        if (tree_hash == title_global<uint32_t>(0x0098BC00)) {
            const uint32_t clip = CallAt(f4, 0x0020091A, Import(0x854), {tree_hash, at<uint32_t>(l, 8)});
            CallAt(f4 - 8, 0x00200943, Import(0x4A0),
                   {at<uint32_t>(event, 8), title_global<uint32_t>(0x0098BBFC), clip, 0x3F800000, 0x3DCCCCCD,
                    0x3F800000, 1});
        }
    }
    restore();
}

namespace {
constexpr uint32_t kEventDone = 0x001FDDA0;  // the event (edi) marked failed (+0x10) and its end announced
constexpr uint32_t kMapHas = 0x00013DF0;     // a hash map (edx) holds the key (by address; ret 4): al
}  // namespace

// AnimScript_StartEvent: the anim script event (eax; +8 the entity's handle, +0xc the anim, +0x14 the parameter
// definition) started. With no entity behind the handle the event is done (failed) at once. The entity's anim map
// (+0x230) must hold the name hash 0x98bcfc (0x83ce88), else nothing happens; when it also holds 0x98bd04
// (0x832b28) or 0x98bd00 (0x83ce54) the event is done and rebuilt (AnimScript_BuildEvent). Then a parameter set
// (0x8376b8) on the stack gets the anim as parameter 2 and is resolved; for each choice, its parameter 1 (an anim
// name) found in the map gives a waiter (0x20 bytes, 0x2028a0) for the entity named by its parameter 0 (import
// +0x84, field 0x98a4d4), appended to the list at 0x8feba8. The three name hashes are made once (bits of 0x98bd08).
// The frame is the game's own (0x6fc bytes, esi, edi, ebx, ebp saved), every call is made at the game's esp with its
// return address and the registers the game's code has there
void AnimScript_StartEvent(uint32_t event) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, esi0 = ctx.esi, edi0 = ctx.edi, ebx0 = ctx.ebx, ebp0 = ctx.ebp;
    kernel::W32(entry - 0x700, esi0);
    kernel::W32(entry - 0x704, edi0);
    auto restore = [&]() {
        ctx.esp = entry;
        ctx.esi = esi0, ctx.edi = edi0, ctx.ebx = ebx0, ctx.ebp = ebp0;
    };
    ctx.edi = event;
    const uint32_t handle = at<uint32_t>(event, 8), slot = handle & 0xFFF;
    ctx.ecx = handle;
    ctx.eax = slot;
    uint32_t ent = 0;
    if (slot < 0x540) {
        ctx.edx = title_global<uint32_t>(0x0097A96C + slot * 8);
        ctx.ecx = handle >> 12;
        if (ctx.ecx == ctx.edx) {
            ent = title_global<uint32_t>(0x0097A968 + slot * 8);
            ctx.eax = ent;
            ctx.esi = 0;
        }
    }
    if (ent == 0) {
        CallAt(entry - 0x704, 0x002032BB, kEventDone, {});
        return restore();
    }
    kernel::W32(entry - 0x708, ebx0);
    kernel::W32(entry - 0x70C, ebp0);
    const uint32_t frame = entry - 0x70C, key = entry - 0x6FC, index = key, cursor = entry - 0x6F8;
    const uint32_t str = entry - 0x6F4, map_slot = entry - 0x6F0, name = entry - 0x6EC;
    const uint32_t out = entry - 0x66C, set = entry - 0x460;
    uint32_t made = title_global<uint32_t>(0x0098BD08);
    ctx.ebx = made;
    const uint32_t map = at<uint32_t>(ent, 0x230);
    ctx.ebp = map;
    kernel::W32(map_slot, map);
    // the name hashes, made once
    auto once = [&](uint32_t bit, uint32_t text, uint32_t global, uint32_t ret) {
        if (made & bit) return;
        made |= bit;
        ctx.ebx = made;
        ctx.edx = text;
        title_global<uint32_t>(0x0098BD08) = made;
        title_global<uint32_t>(global) = CallAt(frame, ret, kHash, {});
    };
    once(1, 0x00832B28, 0x0098BD04, 0x002032EE);
    once(2, 0x0083CE54, 0x0098BD00, 0x0020330B);
    once(4, 0x0083CE88, 0x0098BCFC, 0x00203328);
    if (map == 0) {
        return restore();
    }
    // the map holds the hash (stored in the key slot)
    auto has = [&](uint32_t global, uint32_t ret) {
        kernel::W32(key, title_global<uint32_t>(global));
        return uint8_t(CallAt(frame, ret, kMapHas, {key}, {{&X86Context::edx, map}})) != 0;
    };
    ctx.eax = title_global<uint32_t>(0x0098BCFC);
    ctx.ecx = key;
    if (!has(0x0098BCFC, 0x0020334A)) {
        return restore();
    }
    ctx.eax = key;
    bool again = has(0x0098BD04, 0x00203368);
    if (!again) {
        ctx.ecx = title_global<uint32_t>(0x0098BD00);
        again = has(0x0098BD00, 0x00203382);
    }
    if (again) {
        CallAt(frame, 0x0020338B, kEventDone, {});
        CallAt(frame, 0x00203391, 0x00200450, {event});  // AnimScript_BuildEvent
    }
    // the parameter set: the anim as parameter 2, resolved into two choice lists
    at<uint32_t>(set, 4) = at<uint32_t>(event, 0x14);
    at<uint32_t>(out, 0) = 0;      // list 0 count
    at<uint32_t>(out, 0x104) = 0;  // list 1 count
    at<uint32_t>(out, 0x208) = 0;  // the best priority
    at<uint32_t>(set, 0) = 0x008376B8;
    CallAt(frame, 0x002033C7, 0x00023690, {}, {{&X86Context::eax, set + 8}});  // ParamList_Init
    const uint32_t anim = at<uint32_t>(event, 0x0C);
    at<uint8_t>(set, 0x258) = 0;
    at<uint32_t>(set, 0x45C) = 0;
    CallAt(frame, 0x002033E6, 0x001EED80, {name, anim, 0x7F}, {{&X86Context::ecx, anim}, {&X86Context::edx, name}});
    at<uint8_t>(name, 0x7F) = 0;
    CallAt(frame, 0x00203406, 0x00024630, {2, name, 1}, {{&X86Context::eax, name}, {&X86Context::edx, set}});
    const uint32_t vtable = at<uint32_t>(set, 0);
    CallAt(frame, 0x0020341F, at<uint32_t>(vtable, 4), {out}, {{&X86Context::ecx, set}, {&X86Context::edx, vtable}});
    kernel::W32(index, 0);
    if (at<int32_t>(out, 0) <= 0) {
        return restore();
    }
    ctx.eax = out + 0x108;
    kernel::W32(cursor, out + 0x108);  // list 1
    do {
        const uint32_t choice = at<uint32_t>(kernel::R32(cursor), 0);
        ctx.ecx = kernel::R32(cursor);
        ctx.edi = choice;
        ctx.ebx = 1;
        const uint32_t p = CallAt(frame, 0x00203450, kGetValue, {});
        const uint32_t anim_name = p ? at<uint32_t>(p, 0) : 0;
        ctx.ebp = anim_name;
        ctx.edx = anim_name;
        const uint32_t hash = CallAt(frame, 0x00203461, kHash, {});
        // the map's entries (+0x10, up to the end at +0x14), each tested only while it has a next one
        const uint32_t end = kernel::R32(map_slot) + 0x14;
        uint32_t node = at<uint32_t>(kernel::R32(map_slot), 0x10);
        uint32_t next = node ? at<uint32_t>(node, 0) : 0;
        ctx.esi = end;
        bool found = false;
        if (node != end && next != 0) {
            for (;;) {
                if (at<uint32_t>(node, 8) == hash) {
                    found = true;
                    break;
                }
                node = next;
                next = at<uint32_t>(next, 0);
                if (next == 0) break;
            }
        }
        ctx.ecx = next;
        ctx.edx = node;
        if (found) {
            ctx.ebx = 0;
            const uint32_t q = CallAt(frame, 0x0020349E, kGetValue, {});
            const uint32_t target = q ? at<uint32_t>(q, 0) : 0;
            CallAt(frame, 0x002034B2, kStrCtor, {target}, {{&X86Context::eax, target}, {&X86Context::ecx, str}});
            const uint32_t field = title_global<uint32_t>(0x0098A4D4);
            const uint32_t who = CallAt(frame, 0x002034D0, Import(0x84), {str, field, 0, 0, 0},
                                        {{&X86Context::eax, str},
                                         {&X86Context::ecx, title_global<uint32_t>(0x0095F49C)},
                                         {&X86Context::edx, field}});
            ctx.esi = who;
            CallAt(frame, 0x002034DE, kStrRelease, {}, {{&X86Context::ecx, str}});
            uint32_t waiter = CallAt(frame, 0x002034E5, 0x00042C10, {0x20});
            if (waiter != 0) {
                waiter = CallAt(frame, 0x002034F6, 0x002028A0, {who},
                                {{&X86Context::ecx, anim_name}, {&X86Context::edi, waiter}});
            }
            at<uint32_t>(waiter, 0) = 0x008FEBA8;
            const uint32_t tail = title_global<uint32_t>(0x008FEBAC);
            at<uint32_t>(waiter, 4) = tail;
            at<uint32_t>(tail, 0) = waiter;
            title_global<uint32_t>(0x008FEBAC) = waiter;
            title_global<uint32_t>(0x008FEBA0) = title_global<uint32_t>(0x008FEBA0) + 1;
            ctx.eax = waiter;
            ctx.ecx = tail;
            ctx.edx = tail;
        }
        const uint32_t i = kernel::R32(index) + 1;
        const uint32_t c = kernel::R32(cursor) + 4;
        const uint32_t count = at<uint32_t>(out, 0);
        kernel::W32(index, i);
        kernel::W32(cursor, c);
        ctx.eax = i;
        ctx.edx = c;
        ctx.ecx = count;
        if (int32_t(i) >= int32_t(count)) break;
    } while (true);
    restore();
}

}  // namespace decomp

// the weights in esi, the tree in eax; this in eax
DECOMP_FUNC(0001CD80) {
    ctx.eax = decomp::AnimWeights_Construct(ctx.esi, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the weights in ecx, the value in xmm0
DECOMP_FUNC(0001CDC0) {
    ctx.eax = decomp::AnimWeights_SetAll(ctx.ecx, std::bit_cast<float>(ctx.xmm[0].u[0]));
    decomp::ReturnCdecl(ctx);
}

// this in ecx, the flags popped by the callee
DECOMP_FUNC(0001CE00) {
    ctx.eax = decomp::AnimWeights_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// this in ecx
DECOMP_FUNC(0001D0E0) {
    decomp::AnimScript_ClearFirst(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the slot on the stack, popped by the callee
DECOMP_FUNC(0001DB70) {
    uint32_t edx = 0;
    ctx.ecx = decomp::Arg(ctx, 0);
    ctx.eax = decomp::AnimScript_FixupOffset(ctx.ecx, edx);
    ctx.edx = edx;
    ctx.esp += 8;
}

// this in ecx
DECOMP_FUNC(0001DC00) {
    ctx.eax = decomp::AnimScriptRef_Construct(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// this in ecx, the flags popped by the callee
DECOMP_FUNC(0001D880) {
    ctx.eax = decomp::AnimScriptNode_DeletingDtor(ctx.ecx, 0x00832634, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// this in ecx, the flags popped by the callee
DECOMP_FUNC(0001EBD0) {
    ctx.eax = decomp::AnimScriptNode_DeletingDtor(ctx.ecx, 0x0083261C, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// this in ecx, the flags popped by the callee
DECOMP_FUNC(0001D8F0) {
    ctx.eax = decomp::AnimScriptCmd_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// this in ecx, the flags popped by the callee
DECOMP_FUNC(0001D8B0) {
    ctx.eax = decomp::AnimScriptManager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the clip in eax; the answer in eax
DECOMP_FUNC(000229D0) {
    const uint32_t clip = ctx.eax;
    if (clip != 0) ctx.ecx = decomp::at<uint32_t>(clip, 0);
    ctx.eax = decomp::NAL_AsGenericClip(clip);
    decomp::ReturnCdecl(ctx);
}

// the reference in eax, the weights popped by the callee
DECOMP_FUNC(00023150) {
    ctx.eax = decomp::AnimWeightRef_Get(ctx.eax, decomp::Arg(ctx, 0), 0x0098AD20);
    ctx.esp += 8;
}

// the reference in eax, the weights popped by the callee
DECOMP_FUNC(00023180) {
    ctx.eax = decomp::AnimWeightRef_Get(ctx.eax, decomp::Arg(ctx, 0), 0x0098AD1C);
    ctx.esp += 8;
}

// the name in eax; the hash in eax
DECOMP_FUNC(0001D830) {
    ctx.eax = decomp::AnimScript_HashName(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the table in ecx, the key in edi; the entry in eax
DECOMP_FUNC(0001CFC0) {
    ctx.eax = decomp::AnimScript_FindEntry(ctx.ecx, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the list, count and base on the stack
DECOMP_FUNC(0001D230) {
    ctx.eax = decomp::AnimScript_AppendIndices(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// this in esi; this in eax
DECOMP_FUNC(0001D1B0) {
    ctx.eax = decomp::AnimScriptState_Clear(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// this in esi
DECOMP_FUNC(0001DAF0) {
    decomp::AnimScriptNames_Clear(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// this in esi; this in eax
DECOMP_FUNC(0001D930) {
    ctx.eax = decomp::AnimScriptObject_Construct(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the script in ecx
DECOMP_FUNC(0001EB40) {
    ctx.eax = decomp::AnimScript_Destroy(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the clip in esi; out, the parent and bone names popped by the callee
DECOMP_FUNC(00022EB0) {
    ctx.eax = decomp::NAL_Clip_FindChannel(ctx.esi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 0x00909824);
    ctx.esp += 16;
}

// the clip in esi; out, the parent and bone names popped by the callee
DECOMP_FUNC(00023000) {
    ctx.eax = decomp::NAL_Clip_FindChannel(ctx.esi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 0x00909820);
    ctx.esp += 16;
}

// the node in eax; the right-most in eax
DECOMP_FUNC(00022840) {
    ctx.eax = decomp::AnimTree_Rightmost(ctx.eax);
    ctx.ecx = decomp::at<uint32_t>(ctx.eax, 8);
    decomp::ReturnCdecl(ctx);
}

// the node in eax; the left-most in eax
DECOMP_FUNC(00022860) {
    ctx.eax = decomp::AnimTree_Leftmost(ctx.eax);
    ctx.ecx = decomp::at<uint32_t>(ctx.eax, 0);
    decomp::ReturnCdecl(ctx);
}

// the node in esi, links in eax, ecx, edx; the value and colour popped by the callee
DECOMP_FUNC(00022880) {
    ctx.eax = decomp::AnimMapNode_Construct(ctx.esi, ctx.eax, ctx.ecx, ctx.edx, decomp::Arg(ctx, 0), uint8_t(decomp::Arg(ctx, 1)));
    ctx.esp += 12;
}

// the node in esi, links in eax, ecx, edx; the key and colour popped by the callee
DECOMP_FUNC(000228B0) {
    ctx.eax = decomp::AnimNameNode_Construct(ctx.esi, ctx.eax, ctx.ecx, ctx.edx, decomp::Arg(ctx, 0), uint8_t(decomp::Arg(ctx, 1)));
    ctx.ecx = (ctx.ecx & ~0xFFu) | uint8_t(decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

// first and last on the stack, the value in edx
DECOMP_FUNC(00023290) {
    ctx.eax = decomp::AnimFill32(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// first in eax, last in edi, the source in ebx
DECOMP_FUNC(000232D0) {
    ctx.eax = decomp::AnimStrings_FillFrom(ctx.eax, ctx.edi, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// first in ebx, last in eax, the destination's end in ecx; the new start in eax
DECOMP_FUNC(000232F0) {
    ctx.eax = decomp::AnimStrings_CopyBackward(ctx.ebx, ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the object in edi, its slot in esi
DECOMP_FUNC(000231B0) {
    ctx.eax = decomp::AnimObject_Release(ctx.edi, ctx.esi, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the iterator in edx
DECOMP_FUNC(00022970) {
    ctx.eax = decomp::AnimTreeIter_Next(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// dst in edi, src in eax; dst in eax
DECOMP_FUNC(00022900) {
    ctx.eax = decomp::AnimMapValue_Copy(ctx.edi, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the loader and three more arguments popped by the callee
DECOMP_FUNC(00022A00) {
    ctx.eax = decomp::AnimLoader_SkipOffsets(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 0x10;
}

// the loader and six more arguments popped by the callee
DECOMP_FUNC(00022A60) {
    ctx.eax = decomp::AnimLoader_SkipOffsets(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 0x1C;
}

// the script in ecx, the clip popped by the callee; the player in eax
DECOMP_FUNC(0001DE20) {
    ctx.eax = decomp::AnimScript_LoadNotetracks(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the matrix in ecx, the quaternion popped by the callee
DECOMP_FUNC(0001C890) {
    decomp::AnimQuat_ToMatrix(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.eax = ctx.ecx;
    ctx.ecx = decomp::at<uint32_t>(ctx.eax, 0x2C);
    ctx.edx = ctx.eax + 0x20;
    ctx.esp += 8;
}

// out, the point and the matrix on the stack; out in eax
DECOMP_FUNC(0001C9F0) {
    decomp::AnimMatrix_TransformPoint(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::ReturnCdecl(ctx);
}

// out in eax, the source in ecx
DECOMP_FUNC(0001CBE0) {
    decomp::AnimQuatPos_ToMatrix(ctx.eax, ctx.ecx);
    const uint32_t src = ctx.ecx;
    ctx.ecx = decomp::at<uint32_t>(src, 0x18);
    ctx.edx = decomp::at<uint32_t>(src, 0x14);
    decomp::ReturnCdecl(ctx);
}

// out, a and b on the stack; out in eax
DECOMP_FUNC(0001CAE0) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::AnimTransform_Multiply(out, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.eax = out;
    ctx.ecx = out;
    ctx.edx = decomp::at<uint32_t>(out, 0x0C);
    decomp::ReturnCdecl(ctx);
}

// the memory context in eax, the clip on the stack
DECOMP_FUNC(0001DB80) {
    ctx.eax = decomp::Anim_CreateClipState(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the matrix in ecx; out and b popped by the callee; out in eax
DECOMP_FUNC(0001C5B0) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::Mat44_MultiplyInPlace(out, decomp::Arg(ctx, 1), ctx.ecx);
    ctx.eax = out;
    ctx.ecx = out + 0x30;
    ctx.edx = decomp::at<uint32_t>(out, 0x3C);
    ctx.esp += 12;
}

// out, a, b and t on the stack (cdecl); eax out, ecx a
DECOMP_FUNC(0001C3B0) {
    decomp::Quat_Slerp(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::ArgF(ctx, 3));
    ctx.ecx = decomp::Arg(ctx, 1);
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::ReturnCdecl(ctx);
}

// out and the matrix on the stack (cdecl); eax out
DECOMP_FUNC(000262A0) {
    decomp::Quat_FromAxis3(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::ReturnCdecl(ctx);
}

// the event on the stack (ret 4)
DECOMP_FUNC(00200450) {
    decomp::AnimScript_BuildEvent(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the event in eax
DECOMP_FUNC(00203280) {
    decomp::AnimScript_StartEvent(ctx.eax);
    decomp::ReturnCdecl(ctx);
}
