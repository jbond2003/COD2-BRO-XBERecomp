// anim / anim_script: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include "decomp/regs.h"
#include <vector>

// ---- from anim_script.cpp ----
// The AI's animation scripts: the per-script weight tables, the script objects and their teardown, the name hash,
// the clip channel lookups and the small containers around them, and the animscript event builder and starter.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kFree = 0x000428D0;      // the game's operator delete (cdecl)
constexpr uint32_t kAlloc = 0x00093950;     // an aligned allocation (size, alignment, flags; cdecl)
constexpr uint32_t kSetRef = 0x0011D5D0;    // a script reference set to the argument (ecx the slot; ret 4)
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

// clears the first dword of the object
void AnimScript_ClearFirst(uint32_t self) { at<uint32_t>(self, 0) = 0; }

// AnimWeightRef_GetA/B: the weight slot a reference points at in the weights: for an empty reference the shared
// default (0x0098ad20 or 0x0098ad1c), else weights +8 indexed by the tree's base (+0x24) plus the reference's +8
uint32_t AnimWeightRef_Get(uint32_t ref, uint32_t weights, uint32_t fallback) {
    if (at<uint32_t>(ref, 0) == 0) return fallback;
    const uint32_t index = at<uint32_t>(at<uint32_t>(ref, 4), 0x24) + at<uint32_t>(ref, 8);
    return at<uint32_t>(weights, 8) + index * 4;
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
            for (uint32_t k = 0; int32_t(m - 1) >= 0 && k < m; k++)  // none for a count of 0 or less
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
}  // namespace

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

// this in ecx
DECOMP_FUNC(0001D0E0) {
    decomp::AnimScript_ClearFirst(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the clip in eax; the answer in eax
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// NAL_AsGenericClip: the clip when its type (+0) is the generic one (0x00903fdc), else 0
static void NAL_AsGenericClip(X86Context& c) {
    if (c.eax != 0) {  // 000229D2 jz 0x000229DE
        c.ecx = R32(c.eax);  // 000229D4 mov ecx, [eax]
        if (c.ecx == R32(0x903FDCu)) goto loc_000229E0;  // 000229DC jz 0x000229E0
    }
    c.eax = 0u;  // 000229DE xor eax, eax
loc_000229E0:
    return Ret(c);  // 000229E0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000229D0) { decomp::exact::NAL_AsGenericClip(ctx); }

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

// the script in ecx, the clip popped by the callee; the player in eax
DECOMP_FUNC(0001DE20) {
    ctx.eax = decomp::AnimScript_LoadNotetracks(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the event on the stack (ret 4)
DECOMP_FUNC(00200450) {
    decomp::AnimScript_BuildEvent(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}
