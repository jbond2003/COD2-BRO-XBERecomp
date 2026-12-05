// The AI's animation scripts: the per-script weight tables, the script objects and their teardown, the name hash,
// the clip channel lookups and the small containers around them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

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
