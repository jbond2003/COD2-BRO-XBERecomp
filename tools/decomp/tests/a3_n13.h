// cases for agent 3 round 13: the script runtime's containers (0x1E59F0-0x1E6A00: a vector of 0x1C-byte elements,
// the hash map's insert) built by hand as valid objects, and a UI rotation matrix (0x32F9F0).
#include <algorithm>
DT_FN(001E59F0) DT_FN(001E5BC0) DT_FN(001E6A00) DT_FN(0032F9F0)

namespace a3_n13 {
using namespace dt;

// a vector {first, capacity, count} of `cap` elements of `size` bytes (first 0 sometimes when cap is 0)
inline uint32_t Vec3(uint32_t size, uint32_t cap, uint32_t count) {
    const uint32_t v = Buf(12);
    W32(v, cap || Rand() % 2 ? Buf(cap * size + 16) : 0), W32(v + 4, cap), W32(v + 8, count);
    return v;
}

// the hash bucket of a key in a map of `n` buckets under `mask`
inline uint32_t Bucket(uint32_t key, uint32_t mask, uint32_t n) {
    uint32_t h = (key ^ 0xDEADBEEFu) & mask;
    if (h >= n) h -= (mask >> 1) + 1;
    return h;
}

// a valid hash map (Dinkumware hash_map: +8 the list's head node, +0xC its size, +0x14/+0x18/+0x1C the bucket
// vector's first, last and end, +0x20 the mask, +0x24 the bucket count): its nodes (next, prev, key, value) in one
// list by bucket and, in a bucket, by key (signed); the vector's entry b the first node of bucket b or, when empty,
// of the next bucket with one (the head past the last); `keys` gets the keys put in
inline uint32_t HashMap(std::vector<uint32_t>& keys) {
    const uint32_t m = Rand() % 4 ? 1 + Rand() % 6 : 1 + Rand() % 16;
    uint32_t mask = 1;
    while (mask + 1 < m) mask = mask * 2 + 1;
    // around the growth threshold (four entries a bucket) half the time
    const uint32_t n = Rand() % 2 ? Rand() % (4 * m + 2) : 4 * m - 1 + Rand() % 3;
    keys.clear();
    for (uint32_t i = 0; i < n && i < 40; i++) {
        const uint32_t k = Rand() % 3 ? Rand() % 64 : Rand() % 2 ? uint32_t(-int(Rand() % 64)) : Rand();
        if (std::find(keys.begin(), keys.end(), k) == keys.end()) keys.push_back(k);
    }
    std::sort(keys.begin(), keys.end(), [&](uint32_t a, uint32_t b) {
        const uint32_t ba = Bucket(a, mask, m), bb = Bucket(b, mask, m);
        return ba != bb ? ba < bb : int32_t(a) < int32_t(b);
    });
    const uint32_t map = Buf(0x28), head = Buf(0x10);
    std::vector<uint32_t> nodes;
    for (uint32_t k : keys) {
        const uint32_t nd = Buf(0x10);
        W32(nd + 8, k);
        nodes.push_back(nd);
    }
    // link head -> nodes -> head
    uint32_t prev = head;
    for (uint32_t nd : nodes) W32(prev, nd), W32(nd + 4, prev), prev = nd;
    W32(prev, head), W32(head + 4, prev);
    const uint32_t extra = Pick({0u, 0u, 1u, 2u, 5u}), sz = m + 1 + extra, room = sz + 8;
    const uint32_t vec = Buf(room * 4);
    for (uint32_t b = 0; b < room; b++) {
        uint32_t first = head;
        if (b < m)
            for (size_t i = 0; i < keys.size(); i++)
                if (Bucket(keys[i], mask, m) >= b) {
                    first = nodes[i];
                    break;
                }
        W32(vec + b * 4, first);
    }
    W32(map + 8, head), W32(map + 0xC, uint32_t(keys.size()));
    W32(map + 0x14, vec), W32(map + 0x18, vec + sz * 4), W32(map + 0x1C, vec + room * 4);
    W32(map + 0x20, mask), W32(map + 0x24, m);
    return map;
}
}  // namespace a3_n13

DT_SUITE(a3_n13) {
    using namespace dt;
    using namespace a3_n13;
    X86Context c;

    for (int k = 0; k < 300; k++) {
        // DynArray_Reserve28: a vector of up to 8 elements of 0x1C bytes; the new size below, at or above the count,
        // within the capacity or past it (then the new block from the stand-in of 0x45C120)
        Reset();
        const uint32_t cap = Rand() % 6 ? Rand() % 8 : 0, cnt = cap ? Rand() % (cap + 1) : 0;
        const uint32_t v = Vec3(0x1C, cap, cnt);
        const uint32_t n = Pick({0u, cnt, cnt + 1, cap, cap + 1, Rand() % 10});
        const uint32_t ncap = n + Rand() % 3;
        g_force = true, g_force_eax = Buf(ncap * 0x1C + 16);
        Frame(c, live, {n, ncap});
        c.ecx = v;
        DT_CASE(c, base, 001E59F0);
        g_force = false;
    }

    for (int k = 0; k < 300; k++) {
        // DynArray_PushBack28: full (moved into the block from the stand-in of 0x1E58A0) or with room; up to 8
        // elements, the element to copy random
        Reset();
        const uint32_t cap = Rand() % 6 ? Rand() % 8 : 0, cnt = Rand() % 2 ? cap : cap ? Rand() % cap : 0;
        const uint32_t v = Vec3(0x1C, cap, cnt), el = Buf(0x1C);
        g_force = true, g_force_eax = Buf((cnt + 5) * 0x1C);
        Frame(c, live, {el});
        c.ecx = v;
        DT_CASE(c, base, 001E5BC0);
        g_force = false;
    }

    for (int k = 0; k < 400; k++) {
        // HashMap_Insert_11: a valid map of 1 to 16 buckets and up to 40 entries, the key new or one already in
        // (then the node found is returned); the new node from the stand-in of 0x1E63D0 (its previous link a
        // scratch word)
        Reset();
        std::vector<uint32_t> keys;
        const uint32_t map = HashMap(keys);
        const uint32_t out = Buf(8), val = Buf(0x10);
        W32(val, !keys.empty() && Rand() % 3 == 0 ? keys[Rand() % keys.size()]
                                                  : Rand() % 2 ? Rand() % 64 : uint32_t(-int(Rand() % 64)));
        const uint32_t node = Buf(0x10);
        W32(node + 4, Buf(8));
        g_force = true, g_force_eax = node;
        Frame(c, live, {out, val});
        c.ecx = map;
        DT_CASE(c, base, 001E6A00);
        g_force = false;
    }

    for (int k = 0; k < 200; k++) {
        // UI_AnglesToMatrix44: three angles (eax), the matrix out (edx)
        Reset();
        const uint32_t ang = Buf(12), out = Buf(64);
        for (uint32_t o = 0; o < 12; o += 4) WF(ang + o, Rand() % 8 ? RandF(-7, 7) : Rand() % 2 ? 0.0f : OddFloat());
        Frame(c, live, {});
        c.eax = ang, c.edx = out;
        DT_CASE(c, base, 0032F9F0);
    }
}
