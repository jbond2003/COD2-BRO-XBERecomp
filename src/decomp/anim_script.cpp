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
