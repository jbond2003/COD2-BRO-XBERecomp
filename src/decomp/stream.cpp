// The streaming system's small helpers: a point tested against a zone's bounding boxes and the nearest of a volume's
// points, the load progress, the sorted key maps of the zone managers and their empty key, a memory context's stack
// popped, a zone's reference counts over its children, a zone's unloaded child and its priority, a request stepped to
// its next item, the stream memory's slots in use and its free space, a zone record's memory context, ints, floats
// and strings read from a stream in the disc's byte order, and a memory stream's read; also a zone's raw files, the
// search zones' mesh files and +0xa8 maps, and the zones' string maps looked up by name; assets added to the current
// zone's maps (skeletons, clips, anims, mesh files, meshes, textures) and the zone managers' adds, and the pak's zone
// to unload; the pack's relocation chains and tables, a memory context's id push, allocations and frees, the search
// zones listed, and the stream allocation and its free blocks made heaps; the pak's next zone to load, a zone's cell
// meshes released or loaded, a load's progress from its bit masks, the stream memory's use and its n-th block, and
// the pak's load progress passed to its callback, a stream file type's loader, and slots moved between stream
// memories.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kFltMax = 0x0082EED0;     // the largest float
constexpr uint32_t kNoDistance = 0x0083EB34;  // -1: a zone with no distance
constexpr uint32_t kFrame = 0x008D9D38;       // the frame counter zones keep their priority by
constexpr uint32_t kSwapBytes = 0x00902269;   // a byte: ints read from streams are byte-swapped
constexpr uint32_t kBreakOnFail = 0x00901AEC;

// a call into recompiled code with registers set for it, leaving eax, ecx and edx as the callee leaves them (the
// caller's ebx, esi, edi, ebp and esp kept)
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

void Load(X86Xmm& x, uint32_t addr) {
    for (int i = 0; i < 4; i++) x.u[i] = at<uint32_t>(addr, uint32_t(i) * 4);
}

// a movss load: the float in lane 0, the others cleared
void LoadSs(X86Xmm& x, uint32_t bits) {
    x.u[0] = bits;
    x.u[1] = x.u[2] = x.u[3] = 0;
}

// movmskps: the sign bits of the four lanes
uint32_t SignMask(const X86Xmm& x) {
    uint32_t m = 0;
    for (int i = 0; i < 4; i++) m |= (x.u[i] >> 31) << i;
    return m;
}

// cmpps less than, lane by lane: all ones where a < b (false for NaN)
void CmpLt(X86Xmm& a, const X86Xmm& b) {
    for (int i = 0; i < 4; i++) a.u[i] = a.f[i] < b.f[i] ? 0xFFFFFFFFu : 0;
}

}  // namespace

// Stream_BoundsContainPoint: the point p (16 bytes, aligned) inside the box (min at +0, max at +0x10) on x, y and z;
// returns 1 or 0. x is tested with cmpss less-or-equal (so a NaN fails it), y and z with "not below" (a NaN passes).
// edx the first mask, xmm0..xmm2 as the game leaves them
uint32_t Stream_BoundsContainPoint(X86Context& c, uint32_t p, uint32_t box) {
    X86Xmm& x0 = c.xmm[0];
    X86Xmm& x1 = c.xmm[1];
    X86Xmm& x2 = c.xmm[2];
    Load(x0, box);
    Load(x1, p);
    x2 = x1;
    x2.u[0] = x0.f[0] <= x1.f[0] ? 0xFFFFFFFFu : 0;
    c.edx = SignMask(x2);
    if (!(c.edx & 1)) return 0;
    x2 = x1;
    CmpLt(x2, x0);
    if (SignMask(x2) & 6) return 0;
    Load(x0, box + 0x10);
    x2 = x0;
    x2.u[0] = x1.f[0] <= x0.f[0] ? 0xFFFFFFFFu : 0;
    if (!(SignMask(x2) & 1)) return 0;
    CmpLt(x0, x1);
    if (SignMask(x0) & 6) return 0;
    return 1;
}

// Stream_NearestPoint: of the volume's points (count +0x24, their addresses +0x28) the one nearest p (squared
// distance from x, y, z, strictly below the best so far, starting from the largest float); 0 when none is. ecx, edx
// and xmm0..xmm4 as the game leaves them
uint32_t Stream_NearestPoint(X86Context& c, uint32_t volume, uint32_t p) {
    X86Xmm& x0 = c.xmm[0];
    X86Xmm& x1 = c.xmm[1];
    X86Xmm& x2 = c.xmm[2];
    X86Xmm& x3 = c.xmm[3];
    X86Xmm& x4 = c.xmm[4];
    LoadSs(x1, title_global<uint32_t>(kFltMax));
    const uint32_t count = at<uint32_t>(volume, 0x24);
    uint32_t best = 0;
    c.ecx = 0;
    if (count == 0) return best;
    Load(x2, p);
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t index = i < at<uint32_t>(volume, 0x24) ? i : 0;
        const uint32_t point = at<uint32_t>(at<uint32_t>(volume, 0x28), index * 4);
        c.edx = point;
        Load(x0, point);
        for (int k = 0; k < 4; k++) {
            const float d = x0.f[k] - x2.f[k];
            x0.f[k] = d * d;
        }
        for (int k = 0; k < 4; k++) x3.u[k] = x0.u[2], x4.u[k] = x0.u[1];
        const float sum = x0.f[0] + x4.f[0];
        LoadSs(x0, Bits(sum + x3.f[0]));
        if (x1.f[0] > x0.f[0]) {
            x1 = x0;
            best = point;
        }
    }
    c.ecx = count;
    return best;
}

// Stream_PickVolumePoint: of the volumes in the list (count +0x24, their addresses +0x28) the nearest point to p of
// the last volume whose box holds p, else 0. The game keeps the answer in its own argument slot (slot). ecx, edx and
// the xmm registers as its calls leave them
uint32_t Stream_PickVolumePoint(X86Context& c, uint32_t list, uint32_t p, uint32_t slot) {
    c.ecx = at<uint32_t>(list, 0x24);
    at<uint32_t>(slot, 0) = 0;
    if (c.ecx == 0) return 0;
    for (uint32_t i = 0; i < at<uint32_t>(list, 0x24); i++) {
        const uint32_t index = i < at<uint32_t>(list, 0x24) ? i : 0;
        const uint32_t volume = at<uint32_t>(at<uint32_t>(list, 0x28), index * 4);
        c.ecx = volume;
        if (Stream_BoundsContainPoint(c, p, volume) & 0xFF) {
            c.edx = p;
            at<uint32_t>(slot, 0) = Stream_NearestPoint(c, volume, p);
        }
    }
    return at<uint32_t>(slot, 0);
}

// Stream_PointInAnyBox: whether p is inside any of the boxes (count +4, 32-byte boxes from the address at +8); the
// result in al over the last test's eax (or the caller's eax when there are none). ecx and edx as the game leaves them
uint32_t Stream_PointInAnyBox(X86Context& c, uint32_t boxes, uint32_t p) {
    const uint32_t count = at<uint32_t>(boxes, 4);
    uint32_t eax = c.eax;
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t index = i < count ? i : 0;
        c.ecx = index * 32 + at<uint32_t>(boxes, 8);
        eax = Stream_BoundsContainPoint(c, p, c.ecx);
        if (eax & 0xFF) return (eax & ~0xFFu) | 1;
    }
    return eax & ~0xFFu;
}

// Stream_SetLoadProgress: the record's position (+0) set to value, the load progress in KB (record +4 plus value,
// over 1024) at 0x95f61c and its fraction of the span (+0xc minus +8) at 0x95f618, 0 for an empty span (x87 at the
// game's precision; a negative count gets 2^32 added). eax the bytes (ah the compare's flags), edx the KB, xmm0 the
// span and xmm1 0, as the game leaves them
void Stream_SetLoadProgress(X86Context& c, uint32_t record, uint32_t value) {
    const uint32_t bytes = at<uint32_t>(record, 4) + value;
    at<uint32_t>(record, 0) = value;
    const int32_t kb = Wrap(bytes + ((uint32_t(Wrap(bytes) >> 31) & 0x3FF))) >> 10;
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = c.xmm[1].u[i] = 0;
    const float neg = 0.0f - at<float>(record, 8);
    const float span = neg + at<float>(record, 0xC);
    c.xmm[0].f[0] = span;
    title_global<int32_t>(0x0095F61C) = kb;
    if (span == 0.0f) {
        title_global<float>(0x0095F618) = 0.0f;
    } else {
        double v = double(kb);
        if (kb < 0) v = X87(v + double(g(0x0083EB2C)));
        title_global<float>(0x0095F618) = float(X87(v / double(span)));
    }
    // lahf after ucomiss span, 0: ah 0x47 unordered, 0x42 equal, 0x03 less, 0x02 greater
    const uint32_t ah = span != span ? 0x47 : span == 0.0f ? 0x42 : span < 0.0f ? 0x03 : 0x02;
    c.eax = (bytes & 0xFFFF00FFu) | ah << 8, c.edx = uint32_t(kb);
}

// Map_EmptyKey: the shared block of 32 zero bytes the key maps compare their free slots with (cleared on first use);
// a size over 32 breaks into the debugger when that is set
uint32_t Map_EmptyKey(int32_t size) {
    if (size > 0x20) Call(0x00042460, {});
    if (title_global<uint8_t>(0x0090228C) == 0) {
        for (uint32_t a = 0x0090226C; a <= 0x00902288; a += 4) title_global<uint32_t>(a) = 0;
        title_global<uint8_t>(0x0090228C) = 1;
    }
    return 0x0090226C;
}

// UintMap_Find: the value slot of key's entry in the map (count +0, 8-byte entries of key and value from +4, laid out
// as a binary tree in an array: the children of i at 2i+1 and 2i+2, the smaller key to the left); 0 when the search
// meets the end or an empty entry. ecx and edx as the game leaves them
uint32_t UintMap_Find(X86Context& c, uint32_t map, uint32_t key) {
    uint32_t count = at<uint32_t>(map, 0);
    uint32_t i = 0;
    if (count == 0) return 0;
    for (;;) {
        const uint32_t entries = at<uint32_t>(map, 4);
        c.ecx = at<uint32_t>(entries, i * 8);
        c.edx = at<uint32_t>(key, 0);
        if (c.ecx == c.edx) {
            c.ecx = at<uint32_t>(map, 4);
            return c.ecx + i * 8 + 4;
        }
        i = c.ecx < c.edx ? i * 2 + 2 : i * 2 + 1;
        if (i >= count) return 0;
        const uint32_t entry = entries + i * 8;
        const uint32_t empty = Map_EmptyKey(8);
        // repe cmpsd over the entry's two words: ecx the words left, as the game leaves it
        c.ecx = 2;
        bool same = true;
        for (uint32_t k = 0; k < 2 && same; k++) {
            c.ecx--;
            same = at<uint32_t>(entry, k * 4) == at<uint32_t>(empty, k * 4);
        }
        if (same) return 0;
        count = at<uint32_t>(map, 0);
        if (i >= count) return 0;
    }
}

// ZoneTextureMap_Lookup and ZoneMeshFileMap_Lookup: the manager's entry for a name hash (key, or the name's hash
// when key is 0 and there is a name): the address of its record (+4 in the 8-byte records from table, under count)
// or 0; a stored index of -1 is none and an index past the count gives the first. The game keeps the key in its own
// stack slot (slot, below esp). ecx the key and edx as the game leaves them
uint32_t ZoneMap_Lookup(X86Context& c, uint32_t mgr, uint32_t map, uint32_t count, uint32_t table, uint32_t key,
                        uint32_t name, uint32_t slot) {
    if (key == 0 && name != 0) key = CallScratch(0x0001D830, {{&X86Context::eax, name}}, {});
    at<uint32_t>(slot, 0) = key;
    uint32_t r = UintMap_Find(c, mgr + map, slot);
    c.ecx = key;
    if (r == 0) return 0;
    r = at<uint32_t>(r, 0);
    if (r == 0xFFFFFFFFu) return 0;
    if (r >= at<uint32_t>(mgr, count)) r = 0;
    c.ecx = at<uint32_t>(mgr, table);
    const uint32_t result = c.ecx + r * 8 + 4;
    c.ecx = key;
    return result;
}

// MemContext_Pop: the top of the context's stack (count +0x374, entries +0x378) returned; then entries popped down to
// and with the -1 mark below them (the index clamped at 0). ecx the count left, as the game leaves it
uint32_t MemContext_Pop(X86Context& c, uint32_t ctx_) {
    auto clamp = [](uint32_t v) { return Wrap(v) <= 0 ? 0u : v; };
    const uint32_t top = at<uint32_t>(ctx_, 0x378 + clamp(at<uint32_t>(ctx_, 0x374) - 1) * 4);
    uint32_t& count = at<uint32_t>(ctx_, 0x374);
    do {
        if (count) count = count - 1;
    } while (at<uint32_t>(ctx_, 0x378 + clamp(count - 1) * 4) != 0xFFFFFFFFu);
    c.ecx = count;
    if (count) c.ecx = count = count - 1;
    return top;
}

// Zone_Release_r (delta -1) and Zone_AddRef_r (+1): the zone's reference count (+0x2c) changed and its children's in
// turn (count +0x1c, their addresses +0x20). eax the child count, ecx and edx as the innermost call leaves them
void Zone_AdjustRefs_r(X86Context& c, uint32_t zone, uint32_t delta) {
    c.ecx = at<uint32_t>(zone, 0x2C) + delta;
    at<uint32_t>(zone, 0x2C) = c.ecx;
    c.eax = at<uint32_t>(zone, 0x1C);
    for (uint32_t i = 0; i < c.eax; i++) {
        const uint32_t index = i < at<uint32_t>(zone, 0x1C) ? i : 0;
        c.edx = at<uint32_t>(at<uint32_t>(zone, 0x20), index * 4);
        Zone_AdjustRefs_r(c, c.edx, delta);
        c.eax = at<uint32_t>(zone, 0x1C);
    }
    c.eax = at<uint32_t>(zone, 0x1C);
}

// Zone_FindUnloadedChild: the zone's first child (count +0x1c, addresses +0x20) with no pak slot (+0x28 -1), an
// empty slot in the pak (+0x38 by slot) or a slot whose state (+0xdc) is 3; else 0. ecx and edx (the index) as the
// game leaves them
uint32_t Zone_FindUnloadedChild(X86Context& c, uint32_t zone, uint32_t pak) {
    const uint32_t count = at<uint32_t>(zone, 0x1C);
    c.edx = 0;
    for (; c.edx < count; c.edx++) {
        const uint32_t child = at<uint32_t>(at<uint32_t>(zone, 0x20), (c.edx < count ? c.edx : 0) * 4);
        c.ecx = at<uint32_t>(child, 0x28);
        if (c.ecx == 0xFFFFFFFFu) return child;
        c.ecx = at<uint32_t>(pak, c.ecx * 4 + 0x38);
        if (c.ecx == 0) return child;
        const bool loaded = at<uint32_t>(c.ecx, 0xDC) == 3;
        c.ecx = (c.ecx & ~0xFFu) | uint32_t(loaded);
        if (loaded) return child;
    }
    return 0;
}

// Zone_UpdatePriority: the zone's priority, kept per frame (+0x40 the frame, +0x3c the value): the distance (+0x34,
// or +0x30 when that is the largest float); the largest float when +0x34 is -1, or +0x30 is -1 and +0x34 the
// largest; 0 for a zone in a state the game's jump table sends to the slot test (0x28c904, 0x28c8fc) when it has a
// pak slot. eax (ah the last compare's flags), edx and xmm0..xmm3 as the game leaves them
void Zone_UpdatePriority(X86Context& c, uint32_t zone) {
    X86Xmm& x0 = c.xmm[0];
    const uint32_t frame = title_global<uint32_t>(kFrame);
    c.edx = frame;
    if (at<uint32_t>(zone, 0x40) == frame) {
        LoadSs(x0, at<uint32_t>(zone, 0x3C));
        return;
    }
    LoadSs(x0, at<uint32_t>(zone, 0x34));
    LoadSs(c.xmm[2], title_global<uint32_t>(kFltMax));
    if (x0.f[0] == c.xmm[2].f[0]) LoadSs(x0, at<uint32_t>(zone, 0x30));
    LoadSs(c.xmm[3], at<uint32_t>(zone, 0x34));
    LoadSs(c.xmm[1], title_global<uint32_t>(kNoDistance));
    // lahf after each ucomiss: ah 0x42 when the compare that returns the largest float found them equal
    const uint32_t equal_ah = (c.eax & 0xFFFF00FFu) | 0x4200u;
    if (c.xmm[3].f[0] == c.xmm[1].f[0]) {
        x0 = c.xmm[2];
        c.eax = equal_ah;
        return;
    }
    LoadSs(c.xmm[3], at<uint32_t>(zone, 0x30));
    if (c.xmm[3].f[0] == c.xmm[1].f[0]) {
        LoadSs(c.xmm[1], at<uint32_t>(zone, 0x34));
        if (c.xmm[1].f[0] == c.xmm[2].f[0]) {
            x0 = c.xmm[2];
            c.eax = equal_ah;
            return;
        }
    }
    c.eax = at<uint32_t>(zone, 0);
    if (c.eax <= 7) {
        c.eax = title_global<uint8_t>(0x0028C904 + c.eax);
        if (title_global<uint32_t>(0x0028C8FC + c.eax * 4) == 0x0028C8E5 && at<uint32_t>(zone, 0x28) != 0xFFFFFFFFu)
            for (int i = 0; i < 4; i++) x0.u[i] = 0;
    }
    at<uint32_t>(zone, 0x40) = frame;
    at<uint32_t>(zone, 0x3C) = x0.u[0];
}

// Stream_SeekNextItem: the request's place in its file (+0xd8) set to the next item's offset (the item +0xd4 of the
// file's entry +0x80 in the 24-byte entries of +0x7c's +8: the item's 20-byte record and its section's 28-byte base),
// or the request marked done (+0xe0 3, +0xd8 0) past its last item. eax and edx as the game leaves them
void Stream_SeekNextItem(X86Context& c, uint32_t req) {
    const uint32_t off = at<uint32_t>(req, 0x80) * 24;
    const uint32_t item = at<uint32_t>(req, 0xD4);
    const uint32_t file = at<uint32_t>(req, 0x7C);
    if (item == at<uint16_t>(at<uint32_t>(file, 8) + off, 0xE)) {
        at<uint32_t>(req, 0xE0) = 3;
        at<uint32_t>(req, 0xD8) = 0;
        c.eax = off, c.edx = item;
        return;
    }
    const uint32_t entry = at<uint32_t>(file, 8) + off;
    const uint32_t records = at<uint32_t>(entry, 0x14);
    const uint32_t sections = at<uint32_t>(entry, 0x10);
    const uint32_t rec = records + item * 20;
    const uint32_t value = at<uint32_t>(at<uint32_t>(rec, 0xC) * 0x1C + sections, 0x14) + at<uint32_t>(rec, 0x10);
    at<uint32_t>(req, 0xD8) = value;
    c.eax = value, c.edx = rec;
}

// StreamMem_CountUsed: the stream memory's slots (count +0x10) whose bit is set in either of the two bit sets at bits
// (+0 and +8); ecx the last word index and edx the last bit, as the game leaves them
uint32_t StreamMem_CountUsed(X86Context& c, uint32_t mem, uint32_t bits) {
    const uint32_t count = at<uint32_t>(mem, 0x10);
    uint32_t used = 0;
    for (uint32_t i = 0; i < count; i++) {
        c.edx = 1u << (i & 31);
        c.ecx = uint32_t(Wrap(i) >> 5);
        if ((at<uint32_t>(bits, c.ecx * 4) & c.edx) || (at<uint32_t>(bits, c.ecx * 4 + 8) & c.edx)) used++;
    }
    return used;
}

// Stream_ReadInt and Stream_ReadUInt: four bytes read from the stream (its read at vtable +4) into the game's own
// stack slot (slot: the caller's ecx pushed there first, so a short read leaves that), byte-swapped when 0x902269 is
// set. ecx the value and edx as the read and the swap leave them
uint32_t Stream_ReadInt(X86Context& c, uint32_t stream) {
    const uint32_t entry = c.esp;
    const uint32_t slot = entry - 4;
    at<uint32_t>(slot, 0) = c.ecx;
    c.esp = slot;
    CallScratch(at<uint32_t>(at<uint32_t>(stream, 0), 4), {{&X86Context::ecx, stream}}, {slot, 4});
    c.esp = entry;
    if (title_global<uint8_t>(kSwapBytes)) {
        const uint32_t v = at<uint32_t>(slot, 0);
        c.edx = (c.edx & ~0xFFu) | ((v >> 16) & 0xFF);
        at<uint32_t>(slot, 0) = __builtin_bswap32(v);
    }
    c.ecx = at<uint32_t>(slot, 0);
    return c.ecx;
}

// Stream_ReadFloat: as Stream_ReadInt, the four bytes then loaded onto the x87 stack (fld). ecx the bits and edx as
// the read and the swap leave them; returns eax as the game leaves it (the read's, its low byte the swap flag or,
// swapped, the value's second byte)
uint32_t Stream_ReadFloat(X86Context& c, uint32_t stream) {
    const uint32_t entry = c.esp;
    const uint32_t slot = entry - 4;
    at<uint32_t>(slot, 0) = c.ecx;
    c.esp = slot;
    const uint32_t vt = at<uint32_t>(stream, 0);
    uint32_t eax = CallScratch(at<uint32_t>(vt, 4), {{&X86Context::eax, vt}, {&X86Context::ecx, stream}}, {slot, 4});
    c.esp = entry;
    if (title_global<uint8_t>(kSwapBytes)) {
        const uint32_t v = at<uint32_t>(slot, 0);
        c.edx = (c.edx & ~0xFFu) | ((v >> 16) & 0xFF);
        eax = (eax & ~0xFFu) | ((v >> 8) & 0xFF);
        at<uint32_t>(slot, 0) = __builtin_bswap32(v);
    } else {
        eax &= ~0xFFu;
    }
    c.ecx = at<uint32_t>(slot, 0);
    x87_push(c, double(std::bit_cast<float>(c.ecx)));
    return eax;
}

// Stream_ReadString (buf, len, max): a length read as Stream_ReadInt into the game's own slot (e - 4, the caller's
// ecx first) and stored at *len, then that many bytes read one at a time (into the game's argument slot for len,
// e + 8), the first max kept in buf; buf ended with a 0 when there is room. `e` the stack pointer at entry. Returns
// buf when the 0 was written, else the length (as *len holds it after the last read)
uint32_t Stream_ReadString(X86Context& c, uint32_t stream, uint32_t e) {
    const uint32_t slot = e - 4, byte = e + 8;
    const uint32_t buf = at<uint32_t>(e, 4), len = at<uint32_t>(e, 8);
    const int32_t max = int32_t(at<uint32_t>(e, 12));
    at<uint32_t>(slot, 0) = c.ecx;
    c.esp = e - 20;
    const uint32_t vt = at<uint32_t>(stream, 0);
    CallScratch(at<uint32_t>(vt, 4), {{&X86Context::eax, vt}, {&X86Context::ecx, stream}}, {slot, 4});
    if (title_global<uint8_t>(kSwapBytes)) {
        const uint32_t v = at<uint32_t>(slot, 0);
        c.ecx = (c.ecx & ~0xFFu) | ((v >> 16) & 0xFF);
        c.edx = (c.edx & ~0xFFu) | (v >> 24);
        at<uint32_t>(slot, 0) = __builtin_bswap32(v);
    }
    uint32_t eax = at<uint32_t>(slot, 0);
    at<uint32_t>(len, 0) = eax;
    int32_t i = 0;
    if (int32_t(eax) > 0) {
        do {
            const uint32_t table = at<uint32_t>(stream, 0);
            CallScratch(at<uint32_t>(table, 4), {{&X86Context::eax, byte}, {&X86Context::ecx, stream}, {&X86Context::edx, table}},
                        {byte, 1});
            if (i < max) {
                const uint8_t ch = at<uint8_t>(byte, 0);
                c.ecx = (c.ecx & ~0xFFu) | ch;
                c.edx = buf;
                at<uint8_t>(buf + uint32_t(i), 0) = ch;
            }
            eax = at<uint32_t>(len, 0);
            i++;
        } while (i < int32_t(eax));
    }
    if (i < max) {
        eax = buf;
        at<uint8_t>(buf + uint32_t(i), 0) = 0;
    }
    c.esp = e;
    return eax;
}

// MemStream_Read (buf, n): unless the stream says it is at its end (vtable +8, al), n bytes copied from its data (+4)
// at its position (+0xc) when they fit in its size (+8, compared signed), as rep movsd then rep movsb, and the
// position moved on. `e` the stack pointer at entry. Returns eax as the game leaves it (the end test's at the end, n
// after a copy, the position when the bytes do not fit); ecx and edx as the game leaves them
uint32_t MemStream_Read(X86Context& c, uint32_t stream, uint32_t buf, uint32_t n, uint32_t e) {
    c.esp = e - 4;
    const uint32_t vt = at<uint32_t>(stream, 0);
    const uint32_t eax = CallScratch(at<uint32_t>(vt, 8), {{&X86Context::eax, vt}, {&X86Context::ecx, stream}}, {});
    c.esp = e;
    if (eax & 0xFF) return eax;
    const uint32_t pos = at<uint32_t>(stream, 0xC);
    c.edx = n;
    c.ecx = pos + n;
    if (int32_t(pos + n) > int32_t(at<uint32_t>(stream, 8))) return pos;
    uint32_t src = at<uint32_t>(stream, 4) + pos, dst = buf;
    for (uint32_t k = n >> 2; k; k--, src += 4, dst += 4) at<uint32_t>(dst, 0) = at<uint32_t>(src, 0);
    for (uint32_t k = n & 3; k; k--, src++, dst++) at<uint8_t>(dst, 0) = at<uint8_t>(src, 0);
    at<uint32_t>(stream, 0xC) = pos + n;
    c.ecx = 0;
    return n;
}

// ZoneRecord_GetContext: the zone record's memory context (+0x78), looked up first (0x0028e550 on the manager at
// 0x0095f638, by the record's zone id +0x74) and kept there when it has none; eax, ecx and edx as the lookup leaves
// them when it runs
uint32_t ZoneRecord_GetContext(X86Context& c, uint32_t record) {
    if (at<uint32_t>(record, 0x78) == 0) {
        const uint32_t id = at<uint32_t>(record, 0x74);
        const uint32_t mgr = title_global<uint32_t>(0x0095F638);
        at<uint32_t>(record, 0x78) = CallScratch(0x0028E550, {{&X86Context::eax, id}, {&X86Context::ecx, mgr}}, {id});
    }
    return at<uint32_t>(record, 0x78);
}

// StreamMem_HasSpace: the free space of the memory (in edx, passed on) as StreamMem_CountFree (0x0028d150, stdcall)
// writes it into a 16-byte frame local, its +4 compared with the second stack word: the answer in al (0 when the
// size is above it), the rest of eax from the local's address. xmm0 holds the size (movss). The call goes at the
// game's own esp
uint32_t StreamMem_HasSpace(X86Context& c, uint32_t esp0) {
    const uint32_t entry = c.esp;
    c.esp = esp0 - 0x10;
    const uint32_t info = CallScratch(0x0028D150, {}, {esp0 - 0x10});
    c.esp = entry;
    LoadSs(c.xmm[0], kernel::R32(esp0 + 8));
    const bool above = c.xmm[0].f[0] > at<float>(info, 4);
    return (info & ~0xFFu) | (above ? 0u : 1u);
}

// Pack_DecodeRelocWord: a packed relocation word split in two: a negative word is a whole value (bit 30 kept only
// when bit 30 is set) and 0; else its low (31 - bits) bits, sign-extended from their top bit, and the bits above
void Pack_DecodeRelocWord(X86Context& ctx, uint32_t word, uint32_t bits, uint32_t out_low, uint32_t out_high,
                          uint32_t esp0) {
    at<uint32_t>(esp0, -4) = ctx.esi;  // its pushes
    at<uint32_t>(esp0, -8) = ctx.edi;
    const uint32_t shift = 0x1Fu - bits;
    if (int32_t(word) < 0) {
        if (!(word & 0x40000000u)) word &= 0x7FFFFFFFu;
        at<uint32_t>(out_low, 0) = word;
        at<uint32_t>(out_high, 0) = 0;
        ctx.eax = out_low, ctx.ecx = out_high;
        return;
    }
    uint32_t low = ((1u << (shift & 31)) - 1) & word;
    const uint32_t sign = ~((1u << ((shift - 1) & 31)) - 1);
    if (low & sign) low |= sign;
    at<uint32_t>(out_low, 0) = low;
    at<uint32_t>(out_high, 0) = (word & 0x7FFFFFFFu) >> (shift & 31);
    ctx.eax = out_high, ctx.ecx = shift, ctx.edx = out_low;
}

// Zone_SetDistance_r: a zone's distance (+0x30) brought down to dist (only when nearer, unless forced), then its child
// zones (+0x1c count, +0x20 list) given the same distance, forced or not by distance; a distance equal to 0x0083eb34
// is passed to the children as 0x0082eed0. Called at the game's own stack positions (esp0 where the return address
// is), as the game writes the distance over its own force argument and passes that slot on.
void Zone_SetDistance_r(X86Context& ctx, uint32_t pak, uint32_t esp0) {
    const uint32_t zone = kernel::R32(esp0 + 4);
    float dist = std::bit_cast<float>(kernel::R32(esp0 + 8));
    const uint8_t force = at<uint8_t>(esp0 + 12, 0);
    ctx.eax = (ctx.eax & ~0xFFu) | force;
    at<uint32_t>(esp0, -4) = ctx.ebp;  // its pushes of ebp and edi
    at<uint32_t>(esp0, -8) = ctx.edi;
    ctx.xmm[0].f[0] = dist;  // movss loads: the lanes above cleared
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    if (!force && dist > at<float>(zone, 0x30)) return;  // comiss: above
    if (dist > at<float>(zone, 0x30)) dist = at<float>(zone, 0x30);
    at<float>(zone, 0x30) = dist;
    if (dist == g(0x0083EB34)) dist = g(0x0082EED0);  // lahf: equal (not unordered)
    ctx.xmm[0].f[0] = dist;
    at<uint32_t>(esp0, -12) = ctx.esi;
    kernel::W32(esp0 + 12, Bits(dist));
    ctx.eax = at<uint32_t>(zone, 0x1C);
    if (ctx.eax == 0) return;
    at<uint32_t>(esp0, -16) = ctx.ebx;
    const uint32_t child_esp = esp0 - 32;  // its three pushes and the return address
    uint32_t i = 0;
    do {
        const uint32_t index = i < at<uint32_t>(zone, 0x1C) ? i : 0;
        ctx.ecx = at<uint32_t>(zone, 0x20);
        ctx.edx = at<uint32_t>(ctx.ecx, index * 4);
        kernel::W32(child_esp + 12, 0);
        kernel::W32(child_esp + 8, Bits(dist));
        kernel::W32(child_esp + 4, ctx.edx);
        kernel::W32(child_esp, 0x0028CA80);
        ctx.ecx = pak;
        const uint32_t saved[4] = {ctx.ebx, ctx.esi, ctx.edi, ctx.ebp};
        ctx.ebx = Bits(dist), ctx.esi = i, ctx.edi = zone, ctx.ebp = pak;  // the game's registers at its call
        Zone_SetDistance_r(ctx, pak, child_esp);
        ctx.ebx = saved[0], ctx.esi = saved[1], ctx.edi = saved[2], ctx.ebp = saved[3];
        ctx.eax = at<uint32_t>(zone, 0x1C);
        i++;
    } while (i < ctx.eax);
    ctx.ecx = pak;
}

// Pak_ResetZoneDistances: every zone of the pak (in esi; +0x18 its zone list: +0x10 count, +0x14 zones) put back to
// the far distance 0x0082eed0 (+0x30), and its second distance (+0x34) too when asked
void Pak_ResetZoneDistances(X86Context& ctx, uint32_t pak, uint8_t both, uint32_t esp0) {
    at<uint32_t>(esp0, -4) = ctx.ebx;  // its pushes
    uint32_t list = at<uint32_t>(pak, 0x18) + 0x10;
    ctx.edx = at<uint32_t>(list, 0);
    ctx.ecx = list;
    ctx.eax = 0;
    if (int32_t(ctx.edx) <= 0) return;
    at<uint32_t>(esp0, -8) = ctx.edi;
    const uint32_t far = title_global<uint32_t>(0x0082EED0);
    uint32_t i = 0;
    do {
        uint32_t index = i < at<uint32_t>(list, 0) ? i : 0;
        at<uint32_t>(at<uint32_t>(at<uint32_t>(list, 4), index * 4), 0x30) = far;
        if (both) {
            list = at<uint32_t>(pak, 0x18) + 0x10;
            index = i < at<uint32_t>(list, 0) ? i : 0;
            at<uint32_t>(at<uint32_t>(at<uint32_t>(list, 4), index * 4), 0x34) = far;
        }
        list = at<uint32_t>(pak, 0x18) + 0x10;
        ctx.edx = at<uint32_t>(list, 0);
        i++;
    } while (int32_t(i) < int32_t(ctx.edx));
    ctx.eax = i, ctx.ecx = list;
    ctx.xmm[0].u[0] = far, ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
}

// Pak_CountActiveSlots: the stream memory slots in use (StreamMem_CountUsed 0x0028d480 of the slot mask at +0x54,
// over the stream memory 0x0095f62c) summed over the pak's zone records (list at +0x368, its head node +0x36c) whose
// priority (Zone_UpdatePriority 0x0028c870 of the record's memory context +0x78, found by its id +0x74 with
// MemContext_FindById over 0x0095f638 the first time) is not 0x0083eafc; the walk stops at a record with no next.
// The calls go at the game's esp
uint32_t Pak_CountActiveSlots(X86Context& ctx, uint32_t pak, uint32_t esp0) {
    at<uint32_t>(esp0, -4) = ctx.ebx;  // its pushes
    at<uint32_t>(esp0, -8) = ctx.ebp;
    at<uint32_t>(esp0, -12) = ctx.esi;
    uint32_t node = at<uint32_t>(pak, 0x368);
    uint32_t next = node ? at<uint32_t>(node, 0) : 0;
    uint32_t total = 0;
    if (node == pak + 0x36C || next == 0) return 0;
    at<uint32_t>(esp0, -16) = ctx.edi;
    const uint32_t entry = ctx.esp;
    const uint32_t saved[4] = {ctx.ebx, ctx.ebp, ctx.esi, ctx.edi};
    ctx.esp = esp0 - 16;
    for (;;) {
        ctx.ebx = next, ctx.ebp = total, ctx.esi = node;  // the game's registers at its calls
        if (at<uint32_t>(node, 0x78) == 0)
            at<uint32_t>(node, 0x78) = CallScratch(0x0028E550, {{&X86Context::eax, at<uint32_t>(node, 0x74)},
                                                                {&X86Context::ecx, title_global<uint32_t>(0x0095F638)}},
                                                   {at<uint32_t>(node, 0x74)});
        kernel::W32(esp0 - 24, 0x0028E079);  // the return address the game's call leaves there (below its argument)
        CallScratch(0x0028C870, {{&X86Context::ecx, at<uint32_t>(node, 0x78)}}, {});
        kernel::W32(esp0 - 20, 0x0028E084);  // the return address the game's call leaves there
        const float priority = ctx.xmm[0].f[0];
        if (!(priority == g(0x0083EAFC))) {  // lahf: all but equal (a NaN counts)
            ctx.edi = node + 0x54;
            total += CallScratch(0x0028D480, {{&X86Context::ecx, title_global<uint32_t>(0x0095F62C)}}, {});
            kernel::W32(esp0 - 20, 0x0028E09F);
        }
        node = next;
        next = at<uint32_t>(next, 0);
        if (next == 0) break;
    }
    ctx.esp = entry;
    ctx.ebx = saved[0], ctx.ebp = saved[1], ctx.esi = saved[2], ctx.edi = saved[3];
    return total;
}

// Stream_FindZoneRawFile: a raw file of the pak's zone (the zone's record at pak +0x5c + 4 * zone) found by its
// name's hash (0x0001d830 of the name, 0 for no name) in the zone's file map (+0xd8, found by 0x000231f0): its data
// and size (the record's first two words, the record at +0xe4 + 8 * index + 4, index 0 when out of range +0xe0) into
// *data and *size; false (al 0) for none. The hash is kept in the pushed ecx slot, which the game pops back into ecx
uint32_t Stream_FindZoneRawFile(X86Context& ctx, uint32_t name, uint32_t zone, uint32_t pak, uint32_t esp0) {
    const uint32_t slot = esp0 - 4;
    at<uint32_t>(slot, 0) = zone;
    at<uint32_t>(esp0, -8) = ctx.esi;
    uint32_t eax = name;
    auto fail = [&]() {
        ctx.ecx = at<uint32_t>(slot, 0);
        return eax & ~0xFFu;
    };
    if (zone == 0xFFFFFFFFu) return fail();
    const uint32_t rec = at<uint32_t>(pak + zone * 4, 0x5C);
    if (rec == 0) return fail();
    at<uint32_t>(esp0, -0x0C) = ctx.edi;
    at<uint32_t>(slot, 0) = 0;
    const uint32_t map = rec + 0xD8;
    const uint32_t esp = ctx.esp;
    ctx.esp = esp0 - 0x0C;
    if (name != 0) {
        at<uint32_t>(slot, 0) = CallScratch(0x0001D830, {{&X86Context::eax, name}, {&X86Context::esi, rec},
                                                         {&X86Context::edi, map}}, {});
        kernel::W32(esp0 - 0x10, 0x0028EA47);
    }
    eax = CallScratch(0x000231F0, {{&X86Context::esi, rec}, {&X86Context::edi, map}}, {map, slot});
    ctx.esp = esp;
    kernel::W32(esp0 - 0x18, 0x0028EA56);
    if (eax == 0) return fail();
    eax = at<uint32_t>(eax, 0);
    if (eax == 0xFFFFFFFFu) return fail();
    if (!(eax < at<uint32_t>(rec, 0xE0))) eax = 0;
    ctx.ecx = at<uint32_t>(rec, 0xE4);
    eax = ctx.ecx + eax * 8 + 4;
    if (eax == 0) return fail();
    ctx.edx = at<uint32_t>(eax, 0);
    ctx.ecx = at<uint32_t>(ctx.edx, 0);
    ctx.edx = at<uint32_t>(esp0, 4);
    at<uint32_t>(ctx.edx, 0) = ctx.ecx;
    eax = at<uint32_t>(eax, 0);
    ctx.ecx = at<uint32_t>(eax, 4);
    ctx.edx = at<uint32_t>(esp0, 8);
    at<uint32_t>(ctx.edx, 0) = ctx.ecx;
    ctx.ecx = at<uint32_t>(slot, 0);
    return (eax & ~0xFFu) | 1;
}

// Stream_FindMeshFile and Stream_FindMapA8: an asset found by name (ebx: the name's hash +0, its text +4) in the zones
// to search: none while the kind's busy flag is set; the zones listed from the active memory contexts (0x0028ff70, when
// there are any at 0x0095f638) or from the pak's search zones (0x0028fb10 of pak), into the frame's list (its count,
// then up to 0x20 zone ids); then each listed zone's record (zones +0x5c + 4 * id) asked through the kind's finder
// (ecx the hash, eax the text, edi the record). Returns the found entry's first word, or 0; ecx and edx as the game
// leaves them
uint32_t Stream_FindInSearchZones(X86Context& ctx, uint32_t esp0, uint32_t busy, uint32_t finder, uint32_t ret_list,
                                  uint32_t ret_search, uint32_t ret_find) {
    ctx.eax = (ctx.eax & ~0xFFu) | title_global<uint8_t>(busy);
    if (title_global<uint8_t>(busy) != 0) return 0;
    const uint8_t active = at<uint8_t>(esp0, 0x0C);
    ctx.eax = (ctx.eax & ~0xFFu) | active;
    const uint32_t list = esp0 - 0x84;
    at<uint32_t>(esp0, -0x88) = ctx.ebp;
    at<uint32_t>(esp0, -0x8C) = ctx.esi;
    at<uint32_t>(list, 0) = 0;
    int32_t count = 0;
    const uint32_t esp = ctx.esp;
    if (active != 0) {
        ctx.eax = title_global<uint32_t>(0x0095F638);
        if (ctx.eax != 0) {
            ctx.esp = esp0 - 0x8C;
            CallScratch(0x0028FF70, {{&X86Context::ecx, list}, {&X86Context::ebp, 0}}, {list});
            ctx.esp = esp;
            kernel::W32(esp0 - 0x94, ret_list);
            count = at<int32_t>(list, 0);
        }
    } else {
        ctx.esp = esp0 - 0x8C;
        CallScratch(0x0028FB10, {{&X86Context::edx, at<uint32_t>(esp0, 8)}, {&X86Context::esi, list},
                                 {&X86Context::ebp, 0}}, {});
        ctx.esp = esp;
        kernel::W32(esp0 - 0x90, ret_search);
        count = at<int32_t>(list, 0);
    }
    at<uint32_t>(esp0, -0x90) = ctx.edi;
    const uint32_t name = ctx.ebx;
    for (int32_t i = 0; i < count; i++) {
        const uint32_t id = at<uint32_t>(list, 4 + uint32_t(i) * 4);
        if (id == 0xFFFFFFFFu) continue;
        ctx.edx = at<uint32_t>(esp0, 4);
        const uint32_t rec = at<uint32_t>(ctx.edx + id * 4, 0x5C);
        if (rec == 0) continue;
        ctx.ecx = at<uint32_t>(name, 0);
        ctx.esp = esp0 - 0x90;
        const uint32_t found = CallScratch(finder, {{&X86Context::eax, name + 4}, {&X86Context::edi, rec},
                                                    {&X86Context::esi, uint32_t(i)}, {&X86Context::ebp, uint32_t(count)}}, {});
        ctx.esp = esp;
        kernel::W32(esp0 - 0x94, ret_find);
        if (found != 0) return at<uint32_t>(found, 0);
    }
    return 0;
}

// ZoneStringMap_Lookup: a name (the string at key) looked up in the string maps (+8: count, then 8-byte entries of
// name and index; 0x000249a0) of the zones to search from zone (0x0028fb10, into the frame's list); the first found
// gives *out = the record's table (+0x14) at its index (index 0 when out of range +0x10), and *zone_out (when not 0)
// the zone it was found in; else *out = 0. Returns out; ecx and edx as the game leaves them
uint32_t ZoneStringMap_Lookup(X86Context& ctx, uint32_t zone, uint32_t esp0) {
    const uint32_t zones = at<uint32_t>(esp0, 4), out = at<uint32_t>(esp0, 8), zone_out = at<uint32_t>(esp0, 0x14);
    if (zone == 0xFFFFFFFFu) {
        at<uint32_t>(out, 0) = 0;
        return out;
    }
    const uint32_t list = esp0 - 0x84;
    at<uint32_t>(esp0, -0x88) = ctx.ebx;
    at<uint32_t>(esp0, -0x8C) = ctx.ebp;
    at<uint32_t>(esp0, -0x90) = ctx.esi;
    at<uint32_t>(esp0, -0x94) = ctx.edi;
    at<uint32_t>(list, 0) = 0;
    const uint32_t esp = ctx.esp;
    ctx.esp = esp0 - 0x94;
    CallScratch(0x0028FB10, {{&X86Context::esi, list}, {&X86Context::ebp, 0}}, {});
    kernel::W32(esp0 - 0x98, 0x0002BFB4);
    for (int32_t i = 0; i < at<int32_t>(list, 0); i++) {
        const uint32_t id = at<uint32_t>(list, 4 + uint32_t(i) * 4);
        if (id == 0xFFFFFFFFu) continue;
        const uint32_t rec = at<uint32_t>(zones + id * 4, 4);
        if (rec == 0) continue;
        const uint32_t found = CallScratch(0x000249A0, {{&X86Context::eax, zones}, {&X86Context::ecx, esp0 + 0x0C},
                                                        {&X86Context::ebx, rec + 8},
                                                        {&X86Context::esi, rec}, {&X86Context::edi, id},
                                                        {&X86Context::ebp, uint32_t(i)}}, {esp0 + 0x0C});
        kernel::W32(esp0 - 0x9C, 0x0002BFE8);
        if (found != 0) {
            ctx.esp = esp;
            ctx.ecx = zone_out;
            uint32_t index = at<uint32_t>(found, 0);
            if (zone_out != 0) at<uint32_t>(zone_out, 0) = id;
            if (!(index < at<uint32_t>(rec, 0x10))) index = 0;
            ctx.edx = at<uint32_t>(rec, 0x14);
            ctx.ecx = at<uint32_t>(ctx.edx + index * 4, 0);
            at<uint32_t>(out, 0) = ctx.ecx;
            return out;
        }
    }
    ctx.esp = esp;
    at<uint32_t>(out, 0) = 0;
    return out;
}

// the zone the active memory context names (0x0095f638: its stack count +0x374, entries +0x378, the top one with the
// index clamped at 0), or -1 when the stack is empty. edx the clamp's mask, as the game leaves it (unchanged when
// the stack is empty)
uint32_t MemContext_CurrentZone(X86Context& c) {
    const uint32_t mgr = title_global<uint32_t>(0x0095F638);
    if (at<uint32_t>(mgr, 0x374) == 0) return 0xFFFFFFFFu;
    const uint32_t top = at<uint32_t>(mgr, 0x374) - 1;
    c.edx = Wrap(top) <= 0 ? 0 : 0xFFFFFFFFu;
    return at<uint32_t>(mgr, 0x378 + (top & c.edx) * 4);
}

// a zone's asset map entry for a key (the name's hash, computed by 0x0001d830 when key is 0 and there is a name):
// the key kept in the game's stack slot, looked up in the map at rec + map (UintMap_Find), and the address of the
// entry's value (+4 in the 8-byte records from rec + table; an index past rec + count gives the first); 0 when the
// key is missing or its index is -1. ecx and edx as the game leaves them
uint32_t ZoneAsset_Slot(X86Context& c, uint32_t rec, uint32_t map, uint32_t count, uint32_t table, uint32_t key,
                        uint32_t name, uint32_t slot) {
    at<uint32_t>(slot, 0) = key;
    if (key == 0 && name != 0) at<uint32_t>(slot, 0) = CallScratch(0x0001D830, {{&X86Context::eax, name}}, {});
    uint32_t r = UintMap_Find(c, rec + map, slot);
    if (r == 0) return 0;
    r = at<uint32_t>(r, 0);
    if (r == 0xFFFFFFFFu) return 0;
    if (r >= at<uint32_t>(rec, count)) r = 0;
    c.ecx = at<uint32_t>(rec, table) + r * 8 + 4;
    return c.ecx;
}

// Stream_AddSkelToZone, Stream_AddClipToZone, Stream_AddAnimToZone: the asset (key at asset + key, its name right
// after) put in its kind's map of the current zone's record (pak +0x5c by zone) through the kind's finder (ecx the
// key, eax the name, edi the record); returns the entry's old asset. A missing entry gives a write at address 0, as
// in the game. ecx the old asset, edx as the finder leaves it
uint32_t Stream_AddNamedAssetToZone(X86Context& c, uint32_t pak, uint32_t asset, uint32_t key, uint32_t finder) {
    const uint32_t zone = MemContext_CurrentZone(c);
    const uint32_t rec = at<uint32_t>(pak, zone * 4 + 0x5C);
    const uint32_t slot = CallScratch(finder, {{&X86Context::ecx, at<uint32_t>(asset, key)},
                                               {&X86Context::eax, asset + key + 4},
                                               {&X86Context::edi, rec}},
                                      {});
    const uint32_t old = at<uint32_t>(slot, 0);
    at<uint32_t>(slot, 0) = asset;
    c.ecx = old;
    return old;
}

// Stream_AddMeshFileToZone (the asset's key +0, name +4; the map at the record's +0x38), Stream_AddTextureToZone
// (key +0x54, name +0x58; the map at +8) and Stream_AddMeshToZone (the asset by its pointer *ptr, key +0, name +4;
// the map at +0x28): the asset (ptr for a mesh) put in the current zone's map entry, the key kept in the game's
// stack slot; returns the old entry. A missing entry writes at address 0 (a texture just returns 0). ecx the entry
// (0 when missing) and edx as the game leaves them
uint32_t Stream_AddMeshFileToZone(X86Context& c, uint32_t pak, uint32_t asset, uint32_t slot) {
    const uint32_t zone = MemContext_CurrentZone(c);
    const uint32_t rec = at<uint32_t>(pak, zone * 4 + 0x5C);
    const uint32_t entry = ZoneAsset_Slot(c, rec, 0x38, 0x40, 0x44, at<uint32_t>(asset, 0), asset + 4, slot);
    c.ecx = entry;
    const uint32_t old = at<uint32_t>(entry, 0);
    at<uint32_t>(entry, 0) = asset;
    return old;
}

uint32_t Stream_AddTextureToZone(X86Context& c, uint32_t pak, uint32_t asset, uint32_t slot) {
    const uint32_t zone = MemContext_CurrentZone(c);
    const uint32_t rec = at<uint32_t>(pak, zone * 4 + 0x5C);
    const uint32_t entry = ZoneAsset_Slot(c, rec, 0x08, 0x10, 0x14, at<uint32_t>(asset, 0x54), asset + 0x58, slot);
    if (entry == 0) return 0;
    const uint32_t old = at<uint32_t>(entry, 0);
    at<uint32_t>(entry, 0) = asset;
    return old;
}

uint32_t Stream_AddMeshToZone(X86Context& c, uint32_t pak, uint32_t ptr, uint32_t slot) {
    const uint32_t asset = at<uint32_t>(ptr, 0);
    const uint32_t key = at<uint32_t>(asset, 0);
    const uint32_t zone = MemContext_CurrentZone(c);
    const uint32_t rec = at<uint32_t>(pak, zone * 4 + 0x5C);
    const uint32_t entry = ZoneAsset_Slot(c, rec, 0x28, 0x30, 0x34, key, asset + 4, slot);
    c.ecx = entry;
    c.edx = ptr;
    const uint32_t old = at<uint32_t>(entry, 0);
    at<uint32_t>(entry, 0) = ptr;
    return old;
}

// ZoneTextureManager_Add and the other zone managers' Add: the asset returned as it is while the manager (+9) is not
// keeping per-zone lists; with no current zone (an empty memory context stack or a -1 top) passed on to the
// manager's next handler (+4, its vtable +0xc); else added to the current zone of the pak 0x0095f630 by the kind's
// zone add (pak and asset on the stack, or the pak on the stack and the asset in esi). eax, ecx and edx as the game
// leaves them
uint32_t ZoneManager_Add(X86Context& c, uint32_t mgr, uint32_t asset, uint32_t add, bool asset_in_esi) {
    if (at<uint8_t>(mgr, 9) == 0) return asset;
    const uint32_t ctxmgr = title_global<uint32_t>(0x0095F638);
    c.edx = ctxmgr;
    c.eax = at<uint32_t>(ctxmgr, 0x374);
    bool none = c.eax == 0;
    if (!none) {
        c.eax = c.eax - 1;
        c.ecx = Wrap(c.eax) <= 0 ? 0 : 0xFFFFFFFFu;
        c.eax &= c.ecx;
        none = at<uint32_t>(ctxmgr, 0x378 + c.eax * 4) == 0xFFFFFFFFu;
    }
    if (none) {
        const uint32_t next = at<uint32_t>(mgr, 4);
        c.edx = at<uint32_t>(next, 0);
        return CallScratch(at<uint32_t>(c.edx, 0x0C), {{&X86Context::ecx, next}}, {asset});
    }
    const uint32_t pak = title_global<uint32_t>(0x0095F630);
    if (asset_in_esi) {
        c.ecx = pak;
        return CallScratch(add, {{&X86Context::esi, asset}}, {pak});
    }
    c.ecx = asset, c.edx = pak;
    return CallScratch(add, {}, {pak, asset});
}

// Pak_FindZoneToUnload: of the pak's zone records (list at +0x368, its head node +0x36c; the walk stops at a record
// with no next) the memory context (the record's +0x78, found by its id +0x74 with MemContext_FindById over
// 0x0095f638 the first time) of highest priority (Zone_UpdatePriority; 0 for a context with more than one
// reference, +0x2c), above 0; 0 when none. ecx the best priority's bits, edx and xmm0..xmm3 as the last priority leaves
// them
uint32_t Pak_FindZoneToUnload(X86Context& c, uint32_t pak) {
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0;
    float best = 0.0f;
    uint32_t found = 0;
    uint32_t node = at<uint32_t>(pak, 0x368);
    uint32_t next = node ? at<uint32_t>(node, 0) : 0;
    c.ecx = 0;  // the pushed ecx slot holds the best priority, popped back into ecx
    if (node == pak + 0x36C || next == 0) return 0;
    do {
        if (at<uint32_t>(node, 0x78) == 0)
            at<uint32_t>(node, 0x78) = CallScratch(0x0028E550, {{&X86Context::eax, at<uint32_t>(node, 0x74)},
                                                                {&X86Context::ecx, title_global<uint32_t>(0x0095F638)}},
                                                   {at<uint32_t>(node, 0x74)});
        c.ecx = at<uint32_t>(node, 0x78);
        Zone_UpdatePriority(c, c.ecx);
        if (at<uint32_t>(c.ecx, 0x2C) > 1)
            for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0;
        if (c.xmm[0].f[0] > best) {
            best = c.xmm[0].f[0];
            found = c.ecx;
        }
        node = next;
        next = at<uint32_t>(next, 0);
    } while (next != 0);
    c.ecx = Bits(best);
    return found;
}


// ---- the pack's relocation tables, and a memory context's id stack, allocations and frees ----
namespace {

constexpr uint32_t kDecodeRelocWord = 0x00055B40;   // Pack_DecodeRelocWord(word, bits, &offset, &next)
constexpr uint32_t kRelocateChain = 0x00055AB0;
constexpr uint32_t kMemContextFindById = 0x0028E550; // (ecx context; id)
constexpr uint32_t kMemContextActivate = 0x0028BC50; // (ecx context; zone record)
constexpr uint32_t kHeapSetCurrent = 0x00042CA0;
constexpr uint32_t kHeapMallocTagged = 0x00042C50;  // (tag, size) from the current heap
constexpr uint32_t kHeapFreeIn = 0x00042710;        // (heap, block)

// Pack_RelocateChain: a chain of words to relocate, from p (in eax) on: each packed word (bits in ebx) says what to
// add to its own address to make it a pointer, and how far on the next word is (0 ends the chain). The game's two
// words of locals are its frame's, below the return address
void Pack_RelocateChain(X86Context& c, uint32_t p, uint32_t bits) {
    const uint32_t esp0 = c.esp;
    const uint32_t offset = esp0 - 8, next = esp0 - 4;
    c.esp = esp0 - 16;  // sub esp, 8; push esi; push edi
    kernel::W32(esp0 - 12, c.esi);
    kernel::W32(esp0 - 16, c.edi);
    const uint32_t esi = c.esi, edi = c.edi;
    c.edi = 0;
    do {
        c.esi = p;
        kernel::W32(offset, 0);
        kernel::W32(next, 0);
        c.edx = at<uint32_t>(p, 0);
        CallScratch(kDecodeRelocWord, {}, {c.edx, bits, offset, next});
        at<uint32_t>(p, 0) = kernel::R32(offset) + p;
        c.eax = kernel::R32(next);
        p += c.eax;
    } while (c.eax != 0);
    c.esp = esp0;
    c.esi = esi, c.edi = edi;
}

// Pack_RelocateTable: a pack's relocation table (count +0, the table +4) moved by base: its address relocated, then
// each chain after the first word (the bits of the packed words) relocated from base on
void Pack_RelocateTable(X86Context& c, uint32_t table, uint32_t base) {
    c.ecx = at<uint32_t>(table, 4) + base;
    at<uint32_t>(table, 4) = c.ecx;
    const uint32_t bits = at<uint32_t>(c.ecx, 0);
    c.eax = at<uint32_t>(table, 0);
    const uint32_t esp0 = c.esp;
    c.esp = esp0 - 16;  // the game's four pushes, so each chain's locals sit where the game's do
    for (uint32_t i = 1; i < c.eax; i++) {
        c.ecx = at<uint32_t>(table, 4);
        const uint32_t chain = at<uint32_t>(c.ecx, i * 4) + base;
        CallScratch(kRelocateChain, {{&X86Context::eax, chain}, {&X86Context::ebx, bits}}, {});
        c.eax = at<uint32_t>(table, 0);
    }
    c.esp = esp0;
}

// MemContext_Push: an id pushed on a memory context's stack (+0x378, count +0x374, 0x80 at most) after a -1 mark;
// an id not already on the stack, when the context has zones (+0x18), makes the id's zone record current instead
// (0x0028e550 finds it, 0x0028bc50 activates it); returns what the game leaves in eax
uint32_t MemContext_Push(X86Context& c, uint32_t mc, uint32_t id) {
    auto push = [&](uint32_t v) {
        c.eax = at<uint32_t>(mc, 0x374);
        if (int32_t(c.eax) < 0x80) {
            at<uint32_t>(mc, 0x378 + c.eax * 4) = v;
            at<uint32_t>(mc, 0x374)++;
        }
    };
    push(0xFFFFFFFFu);
    c.edx = at<uint32_t>(mc, 0x374);
    c.eax = 0;
    bool found = false;
    if (int32_t(c.edx) > 0) {
        for (c.ecx = mc + 0x378;; c.ecx += 4) {
            if (at<uint32_t>(c.ecx, 0) == id) {
                found = true;
                break;
            }
            c.eax++;
            if (int32_t(c.eax) >= int32_t(c.edx)) {
                c.ecx += 4;
                break;
            }
        }
    }
    if (!found) {
        c.eax = at<uint32_t>(mc, 0x18);
        if (c.eax != 0) {
            c.eax = CallScratch(kMemContextFindById, {{&X86Context::ecx, mc}}, {id});
            if (c.eax == 0) return 0;
            return CallScratch(kMemContextActivate, {{&X86Context::ecx, mc}}, {c.eax});
        }
    }
    push(id);
    return c.eax;
}

// MemContext_Alloc_r: size bytes (-1: 0x400) under a tag from the first of a memory context's heaps (count +0x8c,
// heaps +0x90) with room (each made current for the try), else from its children (count +0xc0, +0xc4) in turn; 0
// when none has room. The game counts its heaps in the size argument's slot
uint32_t MemContext_Alloc_r(X86Context& c, uint32_t mc, uint32_t tag, uint32_t size, uint32_t esp0) {
    const uint32_t ecx0 = c.ecx;
    if (size == 0xFFFFFFFFu) size = 0x400;
    const uint32_t counter = esp0 + 8;
    kernel::W32(counter, 0);
    uint32_t result = 0;
    for (uint32_t i = 0; int32_t(i) < int32_t(at<uint32_t>(mc, 0x8C)); kernel::W32(counter, ++i)) {
        const uint32_t heap = at<uint32_t>(mc, 0x90 + i * 4);
        c.edx = at<uint32_t>(heap, 0x488);
        c.ecx = at<uint32_t>(heap, 0x484);
        if (c.edx + size >= c.ecx || c.ecx == c.edx) continue;
        c.esp = esp0 - 20;  // the game's frame, so the calls' stack sits where the game's does
        const uint32_t old = CallScratch(kHeapSetCurrent, {}, {heap});
        result = CallScratch(kHeapMallocTagged, {}, {tag, size});
        CallScratch(kHeapSetCurrent, {}, {old});
        c.esp = esp0;
        if (result != 0) {
            c.ecx = ecx0;
            return result;
        }
    }
    for (uint32_t i = 0; int32_t(i) < int32_t(at<uint32_t>(mc, 0xC0)); i++) {
        c.edx = tag;
        c.esp = esp0 - 20;
        result = CallScratch(0x0028C0F0, {{&X86Context::ecx, at<uint32_t>(mc, 0xC4 + i * 4)}}, {tag, size});
        c.esp = esp0;
        if (result != 0) {
            c.ecx = ecx0;
            return result;
        }
    }
    c.ecx = ecx0;
    return 0;
}

// MemContext_Free_r: a block freed into the memory context's heap that holds it, else asked of each child in turn;
// al 1 when freed (or the block is 0), else 0
void MemContext_Free_r(X86Context& c, uint32_t mc, uint32_t block, uint32_t esp0) {
    if (block == 0) {
        c.eax = (c.eax & ~0xFFu) | 1;
        return;
    }
    c.ecx = 0;
    for (int32_t i = 0; i < int32_t(at<uint32_t>(mc, 0x8C)); i++) {
        const uint32_t heap = at<uint32_t>(mc, 0x90 + uint32_t(i) * 4);
        c.ecx = uint32_t(i), c.edx = mc + 0x90 + uint32_t(i) * 4;
        if (heap != 0 && block >= at<uint32_t>(heap, 0x474) && block < at<uint32_t>(heap, 0x478)) {
            c.eax = heap;
            c.esp = esp0 - 16;
            c.eax = CallScratch(kHeapFreeIn, {}, {heap, block});
            c.esp = esp0;
            c.eax = (c.eax & ~0xFFu) | 1;
            return;
        }
    }
    if (const int32_t heaps = int32_t(at<uint32_t>(mc, 0x8C)); heaps > 0) {
        c.ecx = uint32_t(heaps);
        c.edx = mc + 0x90 + uint32_t(heaps) * 4;
    }
    c.eax = at<uint32_t>(mc, 0xC0);
    for (int32_t i = 0; i < int32_t(at<uint32_t>(mc, 0xC0)); i++) {
        c.esp = esp0 - 16;
        c.eax = CallScratch(0x0028BFC0, {{&X86Context::ecx, at<uint32_t>(mc, 0xC4 + uint32_t(i) * 4)}}, {block});
        c.esp = esp0;
        if ((c.eax & 0xFF) != 0) return;
        c.eax = at<uint32_t>(mc, 0xC0);
    }
    c.eax &= ~0xFFu;
}

}  // namespace

// Pak_FindNextZoneToLoad: the pak's (ebx) next zone to load from its search list (the pak's +0x18 list +0x10: count,
// addresses): of the zones with no slot, an empty slot or one in state 3, the one of the smallest priority (starting
// from 0x0082eed0; Zone_UpdatePriority); at an equal priority the new zone wins when it is its own first unloaded
// child and the best so far is not. When the best has a slot in state 0 it is the answer, else its first unloaded
// child, or itself when it has none; 0 when there is none. ecx the best (its frame slot popped), eax, edx and
// xmm0..xmm4 as the game leaves them
uint32_t Pak_FindNextZoneToLoad(X86Context& c, uint32_t pak) {
    auto list = [&]() { return at<uint32_t>(pak, 0x18) + 0x10; };
    LoadSs(c.xmm[4], title_global<uint32_t>(0x0082EED0));
    uint32_t best = 0;
    c.ecx = at<uint32_t>(list(), 0);
    if (!c.ecx) return 0;
    auto priority = [&](uint32_t zone) {
        c.ecx = zone;
        Zone_UpdatePriority(c, zone);
        return c.xmm[0].f[0];
    };
    for (uint32_t i = 0; i < c.ecx; c.ecx = at<uint32_t>(list(), 0)) {
        const uint32_t l = list();
        c.ecx = i < at<uint32_t>(l, 0) ? i : 0;
        const uint32_t zone = at<uint32_t>(at<uint32_t>(l, 4), c.ecx * 4);
        c.eax = at<uint32_t>(zone, 0x28);
        bool wanted = true;
        if (c.eax != 0xFFFFFFFFu) {
            c.eax = at<uint32_t>(pak, c.eax * 4 + 0x38);
            if (c.eax) {
                const bool loaded = at<uint32_t>(c.eax, 0xDC) == 3;
                c.eax = (c.eax & ~0xFFu) | uint32_t(loaded);
                wanted = loaded;
            }
        }
        if (wanted) {
            bool take = !best;
            if (!take) {
                const float p = priority(zone);
                const float b = c.xmm[4].f[0];
                if (b > p) {  // comiss: above
                    take = true;
                } else if ((Zone_UpdatePriority(c, c.ecx), c.xmm[0].f[0] == c.xmm[4].f[0])) {  // ucomiss: equal
                    c.eax = Zone_FindUnloadedChild(c, zone, pak);
                    if (c.eax == zone) {
                        c.eax = Zone_FindUnloadedChild(c, best, pak);
                        c.ecx = best;
                        take = c.eax != best;
                    }
                }
            }
            if (take) {
                priority(zone);
                c.xmm[4] = c.xmm[0];
                best = zone;
            }
        }
        c.eax = list();
        i++;
    }
    if (!best) {
        c.ecx = 0;
        return 0;
    }
    struct EcxBest {  // the frame slot of the best (pushed as ecx) popped back into ecx
        X86Context& c;
        uint32_t best;
        ~EcxBest() { c.ecx = best; }
    } pop{c, best};
    c.eax = at<uint32_t>(best, 0x28);
    if (c.eax != 0xFFFFFFFFu) {
        c.eax = at<uint32_t>(pak, c.eax * 4 + 0x38);
        if (c.eax) {
            c.edx = at<uint32_t>(c.eax, 0xDC);
            const bool idle = c.edx == 0;
            c.eax = (c.eax & ~0xFFu) | uint32_t(idle);
            if (idle) return best;
        }
    }
    const uint32_t child = Zone_FindUnloadedChild(c, best, pak);
    return child ? child : best;
}
}  // namespace decomp

// the chain in eax, the bits in ebx
DECOMP_FUNC(00055AB0) {
    decomp::Pack_RelocateChain(ctx, ctx.eax, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the table in ecx, the base on the stack (removed by the function)
DECOMP_FUNC(00055B00) {
    decomp::Pack_RelocateTable(ctx, ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the memory context in esi, the id in edi
DECOMP_FUNC(0028F6C0) {
    ctx.eax = decomp::MemContext_Push(ctx, ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the memory context in ecx; the tag and the size on the stack (removed by the function)
DECOMP_FUNC(0028C0F0) {
    ctx.eax = decomp::MemContext_Alloc_r(ctx, ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    ctx.esp += 12;
}

// the memory context in ecx, the block on the stack (removed by the function)
DECOMP_FUNC(0028BFC0) {
    decomp::MemContext_Free_r(ctx, ctx.ecx, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}

using decomp::Arg;

// the point in eax, the box in ecx
DECOMP_FUNC(00024CB0) {
    ctx.eax = decomp::Stream_BoundsContainPoint(ctx, ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the volume in esi, the point in edx
DECOMP_FUNC(00024D30) {
    ctx.eax = decomp::Stream_NearestPoint(ctx, ctx.esi, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the point in ebx, the list on the stack (removed by the function; the game keeps its answer in that slot)
DECOMP_FUNC(00024DA0) {
    ctx.eax = decomp::Stream_PickVolumePoint(ctx, Arg(ctx, 0), ctx.ebx, ctx.esp + 4);
    ctx.esp += 8;
}

// the boxes in edi, the point on the stack (removed by the function)
DECOMP_FUNC(00024DF0) {
    ctx.eax = decomp::Stream_PointInAnyBox(ctx, ctx.edi, Arg(ctx, 0));
    ctx.esp += 8;
}

// the record in ecx, the value in edx
DECOMP_FUNC(00024E40) {
    decomp::Stream_SetLoadProgress(ctx, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// Map_EmptyKey: the size on the stack
DECOMP_FUNC(00055A60) {
    ctx.eax = decomp::Map_EmptyKey(int32_t(Arg(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

// UintMap_Find: the map and the key's address on the stack (removed by the function)
DECOMP_FUNC(000231F0) {
    ctx.eax = decomp::UintMap_Find(ctx, Arg(ctx, 0), Arg(ctx, 1));
    ctx.esp += 12;
}

// ZoneTextureMap_Lookup: the manager in edi, the key in ecx, the name in eax
DECOMP_FUNC(00024ED0) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0x08, 0x10, 0x14, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}

// ZoneMeshFileMap_Lookup: the manager in edi, the key in ecx, the name in eax
DECOMP_FUNC(00024FC0) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0x38, 0x40, 0x44, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}

// MemContext_Pop: the context in edx
DECOMP_FUNC(0028C690) {
    ctx.eax = decomp::MemContext_Pop(ctx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// Zone_Release_r: ecx passed on to each call, the zone on the stack (removed by the function)
DECOMP_FUNC(0028C780) {
    decomp::Zone_AdjustRefs_r(ctx, Arg(ctx, 0), 0xFFFFFFFFu);
    ctx.esp += 8;
}

// Zone_AddRef_r: ecx passed on to each call, the zone on the stack (removed by the function)
DECOMP_FUNC(0028C7D0) {
    decomp::Zone_AdjustRefs_r(ctx, Arg(ctx, 0), 1);
    ctx.esp += 8;
}

// the zone in esi, the pak on the stack (removed by the function)
DECOMP_FUNC(0028C820) {
    ctx.eax = decomp::Zone_FindUnloadedChild(ctx, ctx.esi, Arg(ctx, 0));
    ctx.esp += 8;
}

// the zone in ecx; the priority in xmm0
DECOMP_FUNC(0028C870) {
    decomp::Zone_UpdatePriority(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the request in ecx
DECOMP_FUNC(0028C240) {
    decomp::Stream_SeekNextItem(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the memory in ecx, the bit sets in edi
DECOMP_FUNC(0028D480) {
    ctx.eax = decomp::StreamMem_CountUsed(ctx, ctx.ecx, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// Stream_ReadInt: the stream in ecx
DECOMP_FUNC(000557C0) {
    ctx.eax = decomp::Stream_ReadInt(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// Stream_ReadFloat: the stream in ecx; the float on the x87 stack
DECOMP_FUNC(00055840) {
    ctx.eax = decomp::Stream_ReadFloat(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// Stream_ReadString: the stream in ecx; buf, len and max on the stack (removed by the function)
DECOMP_FUNC(00055880) {
    ctx.eax = decomp::Stream_ReadString(ctx, ctx.ecx, ctx.esp);
    ctx.esp += 4 + 12;
}

// MemStream_Read: the stream in ecx; buf and n on the stack (removed by the function)
DECOMP_FUNC(00055590) {
    using decomp::Arg;
    ctx.eax = decomp::MemStream_Read(ctx, ctx.ecx, Arg(ctx, 0), Arg(ctx, 1), ctx.esp);
    ctx.esp += 4 + 8;
}

// Stream_ReadUInt: the same code; the stream in ecx
DECOMP_FUNC(00055800) {
    ctx.eax = decomp::Stream_ReadInt(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the zone record in esi
DECOMP_FUNC(0028D8B0) {
    ctx.eax = decomp::ZoneRecord_GetContext(ctx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the memory in edx, four words on the stack (removed by the function)
DECOMP_FUNC(0028D360) {
    ctx.eax = decomp::StreamMem_HasSpace(ctx, ctx.esp);
    ctx.esp += 0x14;
}

// the word, the bit count and the two outputs on the stack
DECOMP_FUNC(00055B40) {
    using decomp::Arg;
    decomp::Pack_DecodeRelocWord(ctx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the pak in ecx; the zone, the distance and the force flag on the stack (removed by the function)
DECOMP_FUNC(0028CA10) {
    decomp::Zone_SetDistance_r(ctx, ctx.ecx, ctx.esp);
    ctx.esp += 16;
}

// the pak in esi, the flag on the stack (removed by the function)
DECOMP_FUNC(0028CA90) {
    decomp::Pak_ResetZoneDistances(ctx, ctx.esi, uint8_t(decomp::Arg(ctx, 0)), ctx.esp);
    ctx.esp += 8;
}

// the pak in eax
DECOMP_FUNC(0028E040) {
    ctx.eax = decomp::Pak_CountActiveSlots(ctx, ctx.eax, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the name in eax, the zone in ecx, the pak in edx, data and size on the stack (removed by the function)
DECOMP_FUNC(0028EA20) {
    ctx.eax = decomp::Stream_FindZoneRawFile(ctx, ctx.eax, ctx.ecx, ctx.edx, ctx.esp);
    ctx.esp += 12;
}
// Stream_FindMeshFile, Stream_FindMapA8: the name in ebx; the zones, the pak and the active flag on the stack (four
// arguments, removed by the function)
DECOMP_FUNC(00290400) {
    ctx.eax = decomp::Stream_FindInSearchZones(ctx, ctx.esp, 0x0095F635, 0x00024FC0, 0x00290440, 0x00290452,
                                               0x00290482);
    ctx.esp += 0x14;
}

DECOMP_FUNC(00290350) {
    ctx.eax = decomp::Stream_FindInSearchZones(ctx, ctx.esp, 0x0095F636, 0x000250B0, 0x00290390, 0x002903A2,
                                               0x002903D2);
    ctx.esp += 0x14;
}
// the zone in edx; the zones, out, the key (by its slot), one more word and the zone out on the stack (removed by
// the function)
DECOMP_FUNC(0002BF80) {
    ctx.eax = decomp::ZoneStringMap_Lookup(ctx, ctx.edx, ctx.esp);
    ctx.esp += 0x18;
}

// Pak_FindZoneToUnload: the pak in eax
DECOMP_FUNC(0028E3E0) {
    ctx.eax = decomp::Pak_FindZoneToUnload(ctx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// Stream_AddSkelToZone: the asset in esi, the pak on the stack (removed by the function)
DECOMP_FUNC(0028E690) {
    ctx.eax = decomp::Stream_AddNamedAssetToZone(ctx, Arg(ctx, 0), ctx.esi, 0x08, 0x00025100);
    ctx.esp += 8;
}

// Stream_AddClipToZone: the asset in esi, the pak on the stack (removed by the function)
DECOMP_FUNC(0028E740) {
    ctx.eax = decomp::Stream_AddNamedAssetToZone(ctx, Arg(ctx, 0), ctx.esi, 0x08, 0x00025060);
    ctx.esp += 8;
}

// Stream_AddAnimToZone: the asset in esi, the pak on the stack (removed by the function)
DECOMP_FUNC(0028E790) {
    ctx.eax = decomp::Stream_AddNamedAssetToZone(ctx, Arg(ctx, 0), ctx.esi, 0x10, 0x00025010);
    ctx.esp += 8;
}

// Stream_AddMeshFileToZone: the pak and the asset on the stack (removed by the function; the key kept in the
// asset's slot)
DECOMP_FUNC(0028E7E0) {
    ctx.eax = decomp::Stream_AddMeshFileToZone(ctx, Arg(ctx, 0), Arg(ctx, 1), ctx.esp + 8);
    ctx.esp += 12;
}

// Stream_AddMeshToZone: the pak and the asset's pointer on the stack (removed by the function; the key kept in the
// pak's slot)
DECOMP_FUNC(0028E880) {
    ctx.eax = decomp::Stream_AddMeshToZone(ctx, Arg(ctx, 0), Arg(ctx, 1), ctx.esp + 4);
    ctx.esp += 12;
}

// Stream_AddTextureToZone: the pak and the asset on the stack (removed by the function; the key kept in the asset's
// slot)
DECOMP_FUNC(0028E930) {
    ctx.eax = decomp::Stream_AddTextureToZone(ctx, Arg(ctx, 0), Arg(ctx, 1), ctx.esp + 8);
    ctx.esp += 12;
}

// ZoneTextureManager_Add, ZoneMeshFileManager_Add, ZoneMeshManager_Add, ZoneClipManager_Add, ZoneAnimManager_Add,
// ZoneSkelManager_Add: the manager in ecx, the asset on the stack
// (removed by the function)
DECOMP_FUNC(00025B50) {
    ctx.eax = decomp::ZoneManager_Add(ctx, ctx.ecx, Arg(ctx, 0), 0x0028E930, false);
    ctx.esp += 8;
}

DECOMP_FUNC(00025BF0) {
    ctx.eax = decomp::ZoneManager_Add(ctx, ctx.ecx, Arg(ctx, 0), 0x0028E7E0, false);
    ctx.esp += 8;
}

DECOMP_FUNC(00025C90) {
    ctx.eax = decomp::ZoneManager_Add(ctx, ctx.ecx, Arg(ctx, 0), 0x0028E880, false);
    ctx.esp += 8;
}

DECOMP_FUNC(00025D30) {
    ctx.eax = decomp::ZoneManager_Add(ctx, ctx.ecx, Arg(ctx, 0), 0x0028E740, true);
    ctx.esp += 8;
}

DECOMP_FUNC(00025E70) {
    ctx.eax = decomp::ZoneManager_Add(ctx, ctx.ecx, Arg(ctx, 0), 0x0028E790, true);
    ctx.esp += 8;
}

DECOMP_FUNC(00025F10) {
    ctx.eax = decomp::ZoneManager_Add(ctx, ctx.ecx, Arg(ctx, 0), 0x0028E690, true);
    ctx.esp += 8;
}

namespace decomp {

// ---- the search zones listed ----
namespace {

constexpr uint32_t kPak = 0x0095F638;                 // the pak (its zone ids +0x28 and +0x2c, -1 for none)
constexpr uint32_t kCollectSearchZones = 0x0028F850;  // Stream_CollectSearchZones_r(zone, list, &seen)

// one of the pak's zone ids added to a list (count +0, 32 ids from +4) unless the 128-bit seen set (on the game's
// frame) has it; ecx and edx as the game leaves them
void AddPakZone(X86Context& c, uint32_t list, uint32_t id, uint32_t seen, uint32_t X86Context::*mask) {
    c.eax = id;
    if (id == 0xFFFFFFFFu) return;
    c.*mask = 1u << (id & 31);
    c.ecx = uint32_t(int32_t(id) >> 5);
    if ((kernel::R32(seen + c.ecx * 4) & (c.*mask)) != 0) return;
    c.ecx = at<uint32_t>(list, 0);
    if (int32_t(c.ecx) >= 0x20) return;
    at<uint32_t>(list, 4 + c.ecx * 4) = id;
    at<uint32_t>(list, 0)++;
}

// Stream_ListSearchZones: the zones to search from a zone (in edx) listed into esi's list: the zone and those it
// reaches (Stream_CollectSearchZones_r), then the pak's two zones unless already seen; without a pak, the zone only
void Stream_ListSearchZones(X86Context& c, uint32_t zone, uint32_t list) {
    const uint32_t esp0 = c.esp;
    c.ecx = title_global<uint32_t>(kPak);
    if (c.ecx == 0) {
        c.eax = at<uint32_t>(list, 0);
        if (int32_t(c.eax) < 0x20) {
            at<uint32_t>(list, 4 + c.eax * 4) = zone;
            at<uint32_t>(list, 0)++;
        }
        return;
    }
    const uint32_t seen = esp0 - 0x10;  // the game's 16 bytes of locals
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(seen + i, 0);
    kernel::W32(esp0 - 0x14, c.edi);  // push edi
    c.esp = esp0 - 0x14;
    c.eax = seen;
    CallScratch(kCollectSearchZones, {}, {zone, list, seen});
    c.esp = esp0;
    const uint32_t edi = c.edi;
    c.edx = title_global<uint32_t>(kPak);
    const uint32_t pak = c.edx;
    AddPakZone(c, list, at<uint32_t>(pak, 0x28), seen, &X86Context::edi);
    c.edi = edi;
    AddPakZone(c, list, at<uint32_t>(pak, 0x2C), seen, &X86Context::edx);
}

}  // namespace
}  // namespace decomp

// the zone in edx, the list in esi
DECOMP_FUNC(0028FB10) {
    decomp::Stream_ListSearchZones(ctx, ctx.edx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

namespace decomp {

// ---- the stream memory's allocations and free blocks ----
namespace {

constexpr uint32_t kHeapSelectByIndex = 0x00042AC0;
constexpr uint32_t kSprintf = 0x001EE901;
constexpr uint32_t kAllocFailedFormat = 0x0083844C;  // the out of memory message's format (the size)
constexpr uint32_t kHeapBreak = 0x00042460;          // an int3 when 0x00901aec is set
constexpr uint32_t kStreamSmallHeap = 0x0095F628;    // the small heap a free block's heap record comes from
constexpr uint32_t kSmallHeapAlloc = 0x00044850;     // SmallHeap_Alloc(ecx; size, flags)
constexpr uint32_t kHeapInit = 0x00042470;           // Heap_Init(heap, start, end, next)

// Stream_Alloc: size bytes (in ebx) under tag 0x1000 from the default heap (made current for it); when there is no
// room, the message formatted (on the game's frame) and the heap break; 0 for 0 bytes
uint32_t Stream_Alloc(X86Context& c, uint32_t size) {
    if (size == 0) return 0;
    const uint32_t esp0 = c.esp;
    c.esp = esp0 - 0x88;  // sub esp, 0x80; push esi; push edi
    const uint32_t old = CallScratch(kHeapSelectByIndex, {}, {0});
    const uint32_t block = CallScratch(kHeapMallocTagged, {}, {0x1000, size});
    CallScratch(kHeapSetCurrent, {}, {old});
    if (block == 0) {
        c.eax = esp0 - 0x80;
        CallScratch(kSprintf, {}, {esp0 - 0x80, kAllocFailedFormat, size});
        CallScratch(kHeapBreak, {}, {});
    }
    c.esp = esp0;
    return block;
}

// Stream_AddFreeBlock: a free block (start in eax, size on the stack) of more than 0x2000 bytes made a heap of the
// memory context (in esi) while it has fewer than 11: its record from the small heap, its region aligned to 32 bytes
// at the start; 0 back
void Stream_AddFreeBlock(X86Context& c, uint32_t mc, uint32_t start, uint32_t size) {
    c.eax = 0;
    if (size <= 0x2000 || int32_t(at<uint32_t>(mc, 0x8C)) >= 0x0B) return;
    const uint32_t heap = CallScratch(kSmallHeapAlloc, {{&X86Context::ecx, title_global<uint32_t>(kStreamSmallHeap)}},
                                      {0x494, 0});
    c.eax = start + size;
    CallScratch(kHeapInit, {}, {heap, (start + 0x1F) & ~0x1Fu, start + size, 0});
    c.eax = at<uint32_t>(mc, 0x8C);
    if (int32_t(c.eax) < 0x0C) {
        at<uint32_t>(mc, 0x90 + c.eax * 4) = heap;
        at<uint32_t>(mc, 0x8C)++;
    }
    c.eax = 0;
}

}  // namespace

// Pak_ReleaseCellMeshesForZone / Pak_LoadCellMeshesForZone: every search zone list of the pak (from +0x1cc, each
// list at +4 by its number, the next number at the list's +0x3c, -1 ends) walked, and for each zone (list +0x10
// count, +0x14 addresses) whose record (+0x24) has the zone id at +0x28, each of its cell meshes (+0x30 count, +0x34
// addresses) has its mesh (+0x20) passed to 0x240750 with the flag (1 release, 0 load). eax and ecx -1, edx
// the last list number (as it came when there was none)
void Pak_SetCellMeshesForZone(X86Context& c, uint32_t pak, uint32_t zone_id, uint32_t flag) {
    uint32_t cur = at<uint32_t>(pak, 0x1CC);
    c.eax = cur;
    if (cur == 0xFFFFFFFFu) {
        c.ecx = cur;
        return;
    }
    do {
        const uint32_t list = at<uint32_t>(pak, cur * 4 + 4);
        for (uint32_t i = 0; i < at<uint32_t>(list, 0x10); i++) {
            const uint32_t zone = at<uint32_t>(at<uint32_t>(list, 0x14), (i < at<uint32_t>(list, 0x10) ? i : 0) * 4);
            if (at<uint32_t>(at<uint32_t>(zone, 0x24), 0x28) != zone_id) continue;
            for (uint32_t j = 0; j < at<uint32_t>(zone, 0x30); j++) {
                const uint32_t cell = at<uint32_t>(at<uint32_t>(zone, 0x34), (j < at<uint32_t>(zone, 0x30) ? j : 0) * 4);
                CallScratch(0x00240750, {}, {at<uint32_t>(cell, 0x20), flag});
            }
        }
        c.edx = cur;
        cur = at<uint32_t>(at<uint32_t>(pak, cur * 4 + 4), 0x3C);
    } while (cur != 0xFFFFFFFFu);
    c.eax = cur;
    c.ecx = cur;  // its frame slot (pushed as ecx) popped
}

// LoadBits_Progress: a load's progress from its two 64-bit masks (eax: words +0/+4 and +8/+0xc): 0x83eb24 (one half)
// added in xmm0 for each bit set in either, bit by bit from 0 to 63, first mask then second. xmm1 the half, ecx 64,
// edx 66 as the game's unrolled loop leaves them
void LoadBits_Progress(X86Context& c, uint32_t bits) {
    const float half = g(0x0083EB24);
    float sum = 0.0f;
    for (uint32_t b = 0; b < 64; b++) {
        const uint32_t word = (b >> 5) * 4, mask = 1u << (b & 31);
        if (at<uint32_t>(bits, word) & mask) sum = sum + half;
        if (at<uint32_t>(bits, word + 8) & mask) sum = sum + half;
    }
    for (int i = 1; i < 4; i++) c.xmm[0].u[i] = c.xmm[1].u[i] = 0;
    c.xmm[0].f[0] = sum;
    c.xmm[1].f[0] = half;
    c.ecx = 0x40, c.edx = 0x42;
}

// StreamMem_CountFree: the stream memory's use (edx: the two bit sets +0 and +8, the slot count +0x10) as four floats
// in out: +4 one per slot set in both sets plus one half for the first slot set in only one; +0, +8 and +0xc 0 (the
// game's frame words). eax and ecx out, edx 0, xmm0 the count, xmm1 1 and xmm2 the half
void StreamMem_CountFree(X86Context& c, uint32_t mem, uint32_t out) {
    const float one = g(0x0083EB20), half = g(0x0083EB24);
    float sum = 0.0f;
    bool halved = false;
    const uint32_t count = at<uint32_t>(mem, 0x10);
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t word = uint32_t(int32_t(i) >> 5) * 4, bit = 1u << (i & 31);
        const bool a = (at<uint32_t>(mem, word) & bit) != 0, b = (at<uint32_t>(mem, word + 8) & bit) != 0;
        if (a && b) {
            sum = sum + one;
        } else if (a != b && !halved) {
            halved = true;
            sum = sum + half;
        }
    }
    at<uint32_t>(out, 0) = 0;
    at<float>(out, 4) = sum;
    at<uint32_t>(out, 8) = 0;
    at<uint32_t>(out, 0xC) = 0;
    for (int i = 1; i < 4; i++) c.xmm[0].u[i] = c.xmm[1].u[i] = c.xmm[2].u[i] = 0;
    c.xmm[0].f[0] = sum, c.xmm[1].f[0] = one, c.xmm[2].f[0] = half;
    c.eax = out, c.ecx = out, c.edx = 0;
}

// StreamMem_GetBlock: the n-th block of the stream memory (mem: slot size +0x14, base +0x18, count +0x10; bits in edi:
// sets +0 and +8): counting first the slots set in both sets, then those set in only one; past them all the count
// itself is taken. out gets its address (base + slot * size, plus half a slot when the first set's bit is clear) and
// its size (halved when only one set has the bit). The n argument's slot keeps the half offset. eax out, ecx the
// halving shift, edx the address
void StreamMem_GetBlock(X86Context& c, uint32_t mem, uint32_t out, uint32_t n_slot, uint32_t bits) {
    const uint32_t count = at<uint32_t>(mem, 0x10), n = at<uint32_t>(n_slot, 0);
    auto bit = [&](uint32_t i, uint32_t set) {
        return (at<uint32_t>(bits, uint32_t(int32_t(i) >> 5) * 4 + set) & (1u << (i & 31))) != 0;
    };
    uint32_t slot = 0xFFFFFFFFu;
    bool found = false;
    for (uint32_t i = 0; i < count && !found; i++)
        if (bit(i, 0) && bit(i, 8) && ++slot == n) slot = i, found = true;
    for (uint32_t i = 0; i < count && !found; i++)
        if (bit(i, 8) != bit(i, 0) && ++slot == n) slot = i, found = true;
    const uint32_t word = uint32_t(int32_t(slot) >> 5) * 4, mask = 1u << (slot & 31);
    const bool first = (at<uint32_t>(bits, word) & mask) != 0;
    at<uint32_t>(n_slot, 0) = first ? 0 : at<uint32_t>(mem, 0x14) >> 1;
    const uint32_t size = at<uint32_t>(mem, 0x14);
    c.edx = size * slot + at<uint32_t>(mem, 0x18) + at<uint32_t>(n_slot, 0);
    const bool second = (at<uint32_t>(bits, word + 8) & mask) != 0;
    c.ecx = second != first ? 1 : 0;
    at<uint32_t>(out, 0) = c.edx;
    at<uint32_t>(out, 4) = size >> c.ecx;
    c.eax = out;
}

// Pak_UpdateLoadProgress: the pak's (edx) load progress passed to its callback (+0x35c, none: nothing): over its
// requests (from +0x368 linked by +0, the list's own head +0x36c meaning none; the last one is not counted), a request
// not in state 1 (+0xdc) counts its load bits (LoadBits_Progress of +0x54); one in state 1 reading (+0xe0 2 or 3)
// counts its file entry's items (the 24-byte entry +0x80 of +0x7c's +8: count +0xc, 28-byte items +0x10) flagged 4
// whose size (+0x18) is the stream memory's slot size (0x95f62c +0x14, 1) or half of it (one half). The total over
// the slot count (+0x10, unsigned, x87) times 1 - 0x8d9d3c - 0x8d9d40 is the callback's argument. The registers as the
// callback leaves them
void Pak_UpdateLoadProgress(X86Context& c, uint32_t pak, uint32_t entry) {
    const uint32_t callback = at<uint32_t>(pak, 0x35C);
    if (!callback) return;
    const uint32_t mem = title_global<uint32_t>(0x0095F62C);
    double slots = double(at<int32_t>(mem, 0x10));
    if (at<int32_t>(mem, 0x10) < 0) slots = X87(slots + double(g(0x0083EB2C)));
    const float total = float(slots);
    float sum = 0.0f;
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0;
    uint32_t node = at<uint32_t>(pak, 0x368);
    uint32_t next = node ? at<uint32_t>(node, 0) : 0;
    c.edx = pak + 0x36C;
    if (node == c.edx) next = 0, node = 0;
    while (next) {
        if (at<uint32_t>(node, 0xDC) != 1) {
            LoadBits_Progress(c, node + 0x54);
            sum = c.xmm[0].f[0] + sum;
            c.xmm[0].f[0] = sum;
        } else if (at<uint32_t>(node, 0xE0) == 2 || at<uint32_t>(node, 0xE0) == 3) {
            const uint32_t file_entry = at<uint32_t>(at<uint32_t>(node, 0x7C), 8) + at<uint32_t>(node, 0x80) * 24;
            const uint32_t count = at<uint16_t>(file_entry, 0xC);
            const uint32_t items = at<uint32_t>(file_entry, 0x10);
            const uint32_t grouped = count >= 4 ? ((count - 4) / 4 + 1) * 4 : 0;  // the game's unrolled part
            c.edx = 0;
            for (uint32_t i = 0; i < count; i++) {
                const uint32_t item = items + i * 0x1C;
                if (i == grouped && grouped) c.edx = grouped;
                if (!(at<uint8_t>(item, 0xC) & 4)) continue;
                const uint32_t size = at<uint32_t>(mem, 0x14);
                c.edx = at<uint32_t>(item, 0x18);
                if (c.edx == size) sum = sum + g(0x0083EB20);
                else if (c.edx == size >> 1) sum = sum + g(0x0083EB24);
            }
            if (grouped && grouped == count) c.edx = grouped;
            if (count >= 4) {
                for (int k = 1; k < 4; k++) c.xmm[1].u[k] = c.xmm[2].u[k] = 0;
                c.xmm[1].f[0] = g(0x0083EB24), c.xmm[2].f[0] = g(0x0083EB20);
            }
            c.xmm[0].f[0] = sum;
        }
        node = next;
        next = at<uint32_t>(node, 0);
    }
    c.eax = node, c.ecx = 0;
    float scale = g(0x0083EB20) - g(0x008D9D3C);
    scale = scale - g(0x008D9D40);
    const float part = c.xmm[0].f[0] / total;
    scale = scale * part;
    c.xmm[0].f[0] = part;
    c.xmm[1].f[0] = scale;
    c.xmm[1].u[1] = c.xmm[1].u[2] = c.xmm[1].u[3] = 0;
    {
        const uint32_t saved = c.esp;
        c.esp = entry - 0x24;
        CallScratch(callback, {{&X86Context::ebx, mem}, {&X86Context::esi, callback}}, {Bits(scale)});
        c.esp = saved;
    }
}

// Stream_GetLoadHandler: the loader of a stream file type: the type's name (eax) hashed into a key on the frame
// (0x11060, ecx the key), whose hash picks the loader by the game's compare tree; 0 for none. ecx and edx as the
// hash leaves them
uint32_t Stream_GetLoadHandler(X86Context& c, uint32_t name, uint32_t entry) {
    static const uint32_t kLoaders[][2] = {
        {0x00000D42, 0x0028EE50}, {0x00000CE2, 0x0028EE20}, {0x00000C07, 0x002D0D40}, {0x00018665, 0x002911C0},
        {0x000186F2, 0x0023A1B0}, {0x000194E6, 0x0028FC60}, {0x000195E9, 0x0028E030}, {0x00019C07, 0x002CABA0},
        {0x00019CF3, 0x00290E50}, {0x00019DE7, 0x00299250}, {0x0001A8AC, 0x00290E10}, {0x0001C00E, 0x002EE680},
        {0x0001C267, 0x002B7010}, {0x0001C2E2, 0x0028EE00}, {0x0001E422, 0x00291920}, {0x0001EDC2, 0x00290730},
        {0x00312AE2, 0x0028D120}, {0x00315E22, 0x002AEB70}, {0x0037CEE8, 0x002906F0}, {0x003CCEE8, 0x00290DF0},
        {0x003DBA62, 0x00291300}, {0x06172A73, 0x0028EE80}, {0x0673C1D0, 0x00290E30}, {0x06F24544, 0x0028D0E0},
        {0x07098805, 0x0028BEA0}, {0x073134CC, 0x003393F0}, {0xC05242F2, 0x00298570}, {0xF61019EC, 0x00290920},
        {0xF611354D, 0x00290760}, {0xF6171A08, 0x00290920}, {0xF61820CC, 0x002907F0},
    };
    const uint32_t key = entry - 0x20;
    uint32_t hash;
    {
        const uint32_t esp = c.esp;
        c.esp = entry - 0x20;
        hash = at<uint32_t>(CallScratch(0x00011060, {{&X86Context::ecx, key}}, {name}), 0);
        c.esp = esp;
    }
    for (const auto& l : kLoaders)
        if (l[0] == hash) return l[1];
    return 0;
}

// StreamMem_MoveSlots: slots moved from one stream memory's bit sets (edx: +0, +8) to another's (dst; its slot count
// +0x10): with n -1 all of them, else only the n-th counted; first the slots set in both sets (both bits moved), and
// when none of those was the one, the slots set in only one (that bit moved). The flag of a move, then each slot's
// second bit, is kept in the low byte of dst's own argument slot as the game does. eax as the game leaves it, ecx the
// count (the frame slot pushed as ecx)
void StreamMem_MoveSlots(X86Context& c, uint32_t src, uint32_t dst, uint32_t n, uint32_t entry) {
    const uint32_t flag = entry + 4;  // dst's argument slot, its low byte reused
    auto word = [](uint32_t i) { return uint32_t(int32_t(i) >> 5) * 4; };
    uint32_t counter = 0;
    at<uint8_t>(flag, 0) = 0;
    c.eax = at<uint32_t>(dst, 0x10);
    bool second = c.eax != 0;
    if (c.eax) {
        for (uint32_t i = 0; i < at<uint32_t>(dst, 0x10); i++) {
            const uint32_t w = word(i), bit = 1u << (i & 31);
            if (!(at<uint32_t>(src, w) & bit) || !(at<uint32_t>(src, w + 8) & bit)) continue;
            if (n == 0xFFFFFFFFu || counter == n) {
                at<uint32_t>(src, w) &= ~bit;
                at<uint32_t>(dst, w) |= bit;
                at<uint32_t>(src, w + 8) &= ~bit;
                at<uint32_t>(dst, w + 8) |= bit;
                at<uint8_t>(flag, 0) = 1;
            }
            counter++;
        }
        c.eax = at<uint32_t>(dst, 0x10);
        if (at<uint8_t>(flag, 0) && n != 0xFFFFFFFFu) {
            c.eax = (c.eax & ~0xFFu) | 1;
            second = false;
        }
    }
    if (second) {
        for (uint32_t i = 0; i < at<uint32_t>(dst, 0x10); i++) {
            const uint32_t w = word(i), bit = 1u << (i & 31);
            const bool a = (at<uint32_t>(src, w) & bit) != 0, b = (at<uint32_t>(src, w + 8) & bit) != 0;
            at<uint8_t>(flag, 0) = b;
            if (a == b) continue;
            if (n == 0xFFFFFFFFu || counter == n) {
                if (a) {
                    at<uint32_t>(src, w) &= ~bit;
                    at<uint32_t>(dst, w) |= bit;
                }
                if (b) {
                    at<uint32_t>(src, w + 8) &= ~bit;
                    at<uint32_t>(dst, w + 8) |= bit;
                }
            }
            counter++;
        }
        c.eax = at<uint32_t>(dst, 0x10);
    }
    c.ecx = counter;
}
}  // namespace decomp

// the size in ebx
DECOMP_FUNC(0028BEB0) {
    ctx.eax = decomp::Stream_Alloc(ctx, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the memory context in esi, the block's start in eax, its size on the stack (removed by the function)
DECOMP_FUNC(0028C1C0) {
    decomp::Stream_AddFreeBlock(ctx, ctx.esi, ctx.eax, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the pak in ebx; the zone in eax
DECOMP_FUNC(0028E460) {
    ctx.eax = decomp::Pak_FindNextZoneToLoad(ctx, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the pak and the zone id on the stack, removed by the function
DECOMP_FUNC(00290FE0) {
    decomp::Pak_SetCellMeshesForZone(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 1);
    ctx.esp += 4 + 8;
}
DECOMP_FUNC(00291090) {
    decomp::Pak_SetCellMeshesForZone(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0);
    ctx.esp += 4 + 8;
}

// the masks in eax; the progress in xmm0
DECOMP_FUNC(00024A30) {
    decomp::LoadBits_Progress(ctx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the memory in edx; out on the stack, removed by the function
DECOMP_FUNC(0028D150) {
    decomp::StreamMem_CountFree(ctx, ctx.edx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the bits in edi; the memory, out and n on the stack, removed by the function
DECOMP_FUNC(0028D390) {
    decomp::StreamMem_GetBlock(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 12, ctx.edi);
    ctx.esp += 4 + 12;
}

// the pak in edx
DECOMP_FUNC(0028E180) {
    decomp::Pak_UpdateLoadProgress(ctx, ctx.edx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the type's name in eax; the loader in eax
DECOMP_FUNC(00292420) {
    ctx.eax = decomp::Stream_GetLoadHandler(ctx, ctx.eax, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the source in edx; the destination and n on the stack, removed by the function
DECOMP_FUNC(0028D4C0) {
    decomp::StreamMem_MoveSlots(ctx, ctx.edx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    ctx.esp += 4 + 8;
}
