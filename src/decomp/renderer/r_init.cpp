// renderer / r_init: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include <vector>

// ---- from anim_script.cpp ----
// The AI's animation scripts: the per-script weight tables, the script objects and their teardown, the name hash,
// the clip channel lookups and the small containers around them, and the animscript event builder and starter.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kFree = 0x000428D0;      // the game's operator delete (cdecl)
constexpr uint32_t kBaseDtor = 0x0028D7D0;  // the base class destructor (ecx this)

// the end of a deleting destructor: frees this when bit 0 of flags is set; this in eax
uint32_t DeleteIf(uint32_t self, uint32_t flags) {
    if (flags & 1) Call(kFree, {self});
    return self;
}
}  // namespace

// deleting destructors that only put the base back (vtable 0x00832634 and 0x0083261c); this in eax
uint32_t AnimScriptNode_DeletingDtor(uint32_t self, uint32_t vtable, uint32_t flags) {
    at<uint32_t>(self, 0) = vtable;
    CallRegs(kBaseDtor, {{&X86Context::ecx, self}, {&X86Context::esi, self}}, {});
    return DeleteIf(self, flags);
}
}  // namespace

// this in ecx, the flags popped by the callee
DECOMP_FUNC(0001D880) {
    ctx.eax = decomp::AnimScriptNode_DeletingDtor(ctx.ecx, 0x00832634, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// ---- from r_init.cpp ----
// The renderer's setup: the refexport table handed to the client, and the resource manager built (put on the registry
// of managers, its sub-managers made current) or taken off that registry, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

// GetRefAPI: the client's imports (eax, 0x22 words) kept at 0x95e630 and the export table 0x98f220 (0x28 words)
// cleared; for the API version 14 (edx) the table filled with the renderer's functions and returned, else the
// mismatch printed through the imports' Printf and 0 returned
uint32_t GetRefAPI(uint32_t imports, uint32_t version) {
    for (uint32_t i = 0; i < 0x22; i++) title_global<uint32_t>(0x0095E630 + i * 4) = at<uint32_t>(imports, i * 4);
    for (uint32_t i = 0; i < 0x28; i++) title_global<uint32_t>(0x0098F220 + i * 4) = 0;
    if (version != 0xE) {
        Call(title_global<uint32_t>(0x0095E630), {0, 0x0083BF5C, 0xE, version});
        return 0;
    }
    static constexpr uint32_t kTable[][2] = {
        {0x0098F220, 0x002372E0}, {0x0098F224, 0x0023F0C0}, {0x0098F228, 0x00243FB0}, {0x0098F234, 0x00236230},
        {0x0098F248, 0x0023BA80}, {0x0098F244, 0x00235E90}, {0x0098F280, 0x0023BD90}, {0x0098F284, 0x00235FE0},
        {0x0098F288, 0x00235FD0}, {0x0098F24C, 0x00234CC0}, {0x0098F250, 0x0023EE60}, {0x0098F258, 0x00235DC0},
        {0x0098F25C, 0x002476B0}, {0x0098F264, 0x002361A0}, {0x0098F268, 0x002360F0}, {0x0098F270, 0x00240590},
        {0x0098F274, 0x00235FF0}, {0x0098F298, 0x00235C60}, {0x0098F29C, 0x00235C50}, {0x0098F2A0, 0x00235F70},
        {0x0098F2A4, 0x00235F60}, {0x0098F2A8, 0x0023FC70}, {0x0098F2AC, 0x00237770}, {0x0098F2B0, 0x0023FC30},
        {0x0098F2B4, 0x00241A30}, {0x0098F2B8, 0x00241860}, {0x0098F2BC, 0x0023F570},
    };
    for (const auto& e : kTable) title_global<uint32_t>(e[0]) = e[1];
    return 0x0098F220;
}

// ResourceManager_Destruct: the manager (ecx) given the base vtable 0x838220 and taken off the registry of managers
// (0x9719f8 the count, 0x9719fc the slots): its slot given the last one's manager and the count less one. eax the
// slot's index, or the end of the slots searched when it is not there
uint32_t ResourceManager_Destruct(uint32_t self) {
    constexpr uint32_t kSlots = 0x009719FC;
    at<uint32_t>(self, 0) = 0x00838220;
    uint32_t count = title_global<uint32_t>(0x009719F8);
    const uint32_t end = count * 4 + kSlots;
    uint32_t p = kSlots;
    if (end == p) return p;
    while (title_global<uint32_t>(p) != self) {
        p += 4;
        if (p == end) return p;
    }
    const uint32_t index = (p - kSlots) >> 2;
    if (Wrap(count) > 1 && Wrap(index) < Wrap(count)) {
        const int32_t last = Wrap(count - 1);
        title_global<uint32_t>(kSlots + index * 4) = title_global<uint32_t>(kSlots + uint32_t(last <= 0 ? 0 : last) * 4);
        count = title_global<uint32_t>(0x009719F8);
    }
    if (count) title_global<uint32_t>(0x009719F8) = count - 1;
    return index;
}

// ResourceManager_Construct: the manager (esi) put on the registry (when it has room for 20), its vtable 0x838300;
// its three sub-managers (+4, +0x10, +0x1c) made the current texture, mesh and font managers (0x9025f0, 0x902a84,
// 0x902a80), each keeping the one before; four more lists' heads (+0x28, +0x34, +0x40, +0x4c) pushed onto the lists
// at 0x909830, 0x909828, 0x90982c and 0x909838; +0x58 and the 0x63 words after it cleared. eax the manager
uint32_t ResourceManager_Construct(uint32_t self) {
    at<uint32_t>(self, 0) = 0x00838220;
    const uint32_t count = title_global<uint32_t>(0x009719F8);
    if (Wrap(count) < 0x14) {
        title_global<uint32_t>(count * 4 + 0x009719FC) = self;
        title_global<uint32_t>(0x009719F8) += 1;
    }
    at<uint32_t>(self, 0) = 0x00838300;
    auto sub = [&](uint32_t off, uint32_t vtable, uint32_t current) {
        const uint32_t s = self + off;
        at<uint32_t>(s, 0) = vtable;
        at<uint8_t>(s, 8) = 0, at<uint8_t>(s, 9) = 1, at<uint8_t>(s, 0xA) = 0;
        at<uint32_t>(s, 4) = title_global<uint32_t>(current);
        title_global<uint32_t>(current) = s;
    };
    sub(4, 0x0083813C, 0x009025F0);
    sub(0x10, 0x00838184, 0x00902A84);
    sub(0x1C, 0x008382B8, 0x00902A80);
    auto link = [&](uint32_t off, uint32_t vtable, uint32_t head) {
        const uint32_t s = self + off;
        at<uint32_t>(s, 0) = vtable;
        at<uint8_t>(s, 8) = 0, at<uint8_t>(s, 9) = 1, at<uint8_t>(s, 0xA) = 0;
        at<uint32_t>(s, 4) = title_global<uint32_t>(head);
        title_global<uint32_t>(head) = s;
    };
    link(0x28, 0x0083824C, 0x00909830);
    link(0x34, 0x00838118, 0x00909828);
    link(0x40, 0x008382DC, 0x0090982C);
    link(0x4C, 0x008381A8, 0x00909838);
    at<uint32_t>(self, 0x58) = 0;
    for (uint32_t i = 0; i < 0x63; i++) at<uint32_t>(self, 0x5C + i * 4) = 0;
    return self;
}
}  // namespace

// GetRefAPI (eax the imports, edx the version): eax the table or 0
DECOMP_FUNC(00247980) {
    ctx.eax = decomp::GetRefAPI(ctx.eax, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// ResourceManager_Destruct (ecx the manager): eax the index
DECOMP_FUNC(0028D7D0) {
    ctx.eax = decomp::ResourceManager_Destruct(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// ResourceManager_Construct (esi the manager): eax the manager
DECOMP_FUNC(0028EC30) {
    ctx.eax = decomp::ResourceManager_Construct(ctx.esi);
    decomp::ReturnCdecl(ctx);
}
