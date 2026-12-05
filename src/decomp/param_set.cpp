// The effects' parameter sets: a list of up to 64 parameter nodes (count +4, the nodes from +8, a byte per parameter
// id at +0x108 with the node's place, and bit fields by id at +0x208, +0x228 and +0x230), and a set (a list at +8
// with the nodes' own storage from +0x259, its fill +0x45c and a full flag +0x258) filled from a definition (+4).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {
namespace {

// the game's stack depth for the life of the scope (its pushes, or a call's return address)
struct StackDepth {
    uint32_t saved;
    explicit StackDepth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~StackDepth() { t_ctx->esp = saved; }
};

constexpr uint32_t kListClear = 0x000237B0;  // ParamList_Clear (the list in eax)
constexpr uint32_t kListAdd = 0x00023710;    // ParamList_Add (the list in eax, the node in esi, the flag in cl)
constexpr uint32_t kZFree = 0x000428D0;      // Z_Free (cdecl)

// a bit (index, a signed shift by 5 for the word) of a bit field set or cleared
void SetBit(uint32_t field, uint32_t index, bool on) {
    const uint32_t word = field + uint32_t(int32_t(index) >> 5) * 4;
    const uint32_t bit = 1u << (index & 0x1F);
    at<uint32_t>(word, 0) = on ? at<uint32_t>(word, 0) | bit : at<uint32_t>(word, 0) & ~bit;
}

}  // namespace

// a node (esi) added to a parameter list (eax) with a flag (cl): the flag kept by the node's place (+0x228) and by its
// id (+2, at +0x230), the id marked present (+0x208), its place kept by id (+0x108) and the node stored
void ParamList_Add(uint32_t list, uint32_t node, uint32_t flag) {
    const bool on = uint8_t(flag) != 0;
    SetBit(list + 0x228, at<uint32_t>(list, 4), on);
    SetBit(list + 0x230, at<uint16_t>(node, 2), on);
    SetBit(list + 0x208, at<uint16_t>(node, 2), true);
    at<uint8_t>(list + at<uint16_t>(node, 2), 0x108) = at<uint8_t>(list, 4);
    at<uint32_t>(list + at<uint32_t>(list, 4) * 4, 8) = node;
    at<uint32_t>(list, 4) = at<uint32_t>(list, 4) + 1;
}

// a parameter list (ecx) destroyed (its table 0x8376c0, emptied) and freed when the flag's bit 0 is set; returns it
uint32_t ParamList_Delete(uint32_t list, uint32_t flags) {
    StackDepth pushes(4);  // esi
    at<uint32_t>(list, 0) = 0x008376C0;
    CallEax(kListClear, list, {});
    if (flags & 1) Call(kZFree, {list});
    return list;
}

// a parameter set (ecx) destroyed as ParamSet_Destruct does and freed when the flag's bit 0 is set; returns it
uint32_t ParamSet_Delete(uint32_t set, uint32_t flags) {
    StackDepth pushes(8);  // esi, edi
    const uint32_t list = set + 8;
    at<uint32_t>(set, 0) = 0x008376B8;
    at<uint32_t>(set, 0x45C) = 0;
    CallEax(kListClear, list, {});
    at<uint8_t>(set, 0x258) = 0;
    at<uint32_t>(list, 0) = 0x008376C0;
    CallEax(kListClear, list, {});
    if (flags & 1) Call(kZFree, {set});
    return set;
}

// a node list's (ecx: the nodes +0, their count a short +4) nodes gathered into a choice (eax): every node (up to 64,
// count +0, from +4), and those of the highest priority (a short at the node's +0xa; up to 64 at +0x108, their count
// +0x104, the priority +0x208)
void ParamNode_CollectChoices(uint32_t nodes, uint32_t out) {
    const uint32_t n = at<uint16_t>(nodes, 4);
    const uint32_t arr = at<uint32_t>(nodes, 0);
    for (uint32_t i = 0; i < n; i++) {
        const int32_t pri = at<int16_t>(at<uint32_t>(arr + i * 4, 0), 0xA);
        const int32_t best = at<int32_t>(out, 0x208);
        if (pri >= best) {
            if (pri > best) {
                at<int32_t>(out, 0x208) = pri;
                at<uint32_t>(out, 0x104) = 0;
            }
            const int32_t k = at<int32_t>(out, 0x104);
            if (k < 0x40) {
                at<uint32_t>(out + uint32_t(k) * 4, 0x108) = at<uint32_t>(arr + i * 4, 0);
                at<uint32_t>(out, 0x104) = at<uint32_t>(out, 0x104) + 1;
            }
        }
        const int32_t c = at<int32_t>(out, 0);
        if (c < 0x40) {
            at<uint32_t>(out + uint32_t(c) * 4, 4) = at<uint32_t>(arr + i * 4, 0);
            at<uint32_t>(out, 0) = at<uint32_t>(out, 0) + 1;
        }
    }
}

// a parameter (by id, the definition's +0x20 list of +0x1e entries) added to a set (edx) with its own node from the
// set's storage (4-aligned at +0x259 plus the fill +0x45c, which grows by `size`): its two type bytes (the
// definition's +0x30 tables +4 and +8 by id), the id, and the value (`copy`); an unknown id marks the set full
// (+0x258) unless the flag is set. eax as the code leaves it
uint32_t ParamSet_AddNode(uint32_t set, uint32_t id, uint32_t value, uint32_t flag, uint32_t size,
                          void (*copy)(uint32_t node, uint32_t value)) {
    X86Context& ctx = *t_ctx;
    if (at<uint8_t>(set, 0x258) != 0) return (ctx.eax & ~0xFFu) | at<uint8_t>(set, 0x258);
    StackDepth pushes(16);  // ebx, ebp, esi, edi
    const uint32_t def = at<uint32_t>(set, 4);
    const uint32_t n = at<uint16_t>(def, 0x1E);
    const uint32_t types = at<uint32_t>(def, 0x30);
    uint32_t eax = def;
    uint32_t i = 0;
    bool found = false;
    if (n != 0) {
        eax = at<uint32_t>(def, 0x20);
        for (; i < n; i++, eax += 4) {
            if (at<uint16_t>(at<uint32_t>(eax, 0), 0) == uint16_t(id)) {
                found = uint16_t(i) != 0xFFFF;
                break;
            }
        }
    }
    if (!found) {
        eax = (eax & ~0xFFu) | (flag & 0xFF);
        if (uint8_t(flag) == 0) at<uint8_t>(set, 0x258) = 1;
        return eax;
    }
    uint32_t fill = at<uint32_t>(set, 0x45C);
    if ((fill + set + 1) & 3) {
        do fill++;
        while ((fill + set + 1) & 3);
        at<uint32_t>(set, 0x45C) = fill;
    }
    fill = at<uint32_t>(set, 0x45C);
    const uint32_t node = fill + set + 0x259;
    at<uint32_t>(set, 0x45C) = fill + size;
    if (node != 0) {
        const uint32_t k = uint16_t(id);
        at<uint8_t>(node, 0) = at<uint8_t>(at<uint32_t>(types, 4) + k, 0);
        at<uint8_t>(node, 1) = at<uint8_t>(at<uint32_t>(types, 8) + k, 0);
        at<uint16_t>(node, 2) = uint16_t(id);
        copy(node, value);
    }
    CallRegs(kListAdd, {{&X86Context::eax, set + 8}, {&X86Context::esi, node}, {&X86Context::ecx, flag & 0xFF}}, {});
    return set + 8;
}

// a string parameter (0x80 bytes) added to a set (edx)
uint32_t ParamSet_AddString(uint32_t set, uint32_t id, uint32_t text, uint32_t flag) {
    return ParamSet_AddNode(set, id, text, flag, 0x84, [](uint32_t node, uint32_t v) {
        for (uint32_t i = 0; i < 0x80; i += 4) at<uint32_t>(node, 4 + i) = at<uint32_t>(v, i);
    });
}

// a value parameter (a dword) added to a set (edx)
uint32_t ParamSet_AddValue(uint32_t set, uint32_t id, uint32_t value, uint32_t flag) {
    return ParamSet_AddNode(set, id, value, flag, 8,
                            [](uint32_t node, uint32_t v) { at<uint32_t>(node, 4) = at<uint32_t>(v, 0); });
}

namespace {
// a parameter's node in a set's list (eax: the place by id +0x110, the nodes +0x10)
uint32_t NodeOf(uint32_t list, uint32_t id) {
    return at<uint32_t>(list + uint32_t(at<uint8_t>(list + id, 0x110)) * 4, 0x10);
}

// the game's inline strcmp (two bytes a step): 0 equal, else -1 or 1 by the first differing byte (unsigned) as the
// code's sbb pair gives it
int32_t InlineStrcmp(uint32_t a, uint32_t b) {
    for (;;) {
        const uint8_t x = at<uint8_t>(a, 0), y = at<uint8_t>(b, 0);
        if (x != y) return x < y ? -1 : 1;
        if (x == 0) return 0;
        a++, b++;
    }
}

// xmm0 as movss leaves it
void SetXmm0(float f) {
    X86Context& ctx = *t_ctx;
    ctx.xmm[0].f[0] = f;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
}

// ah as lahf leaves it after a ucomiss of a against b
uint32_t LahfUcomiss(float a, float b) {
    if (a != a || b != b) return 0x47;
    if (a < b) return 0x03;
    if (a == b) return 0x42;
    return 0x02;
}
}  // namespace

// a parameter's value (eax: the set's list, edx: the id) compared with a value (ecx: its address) by the node's type
// (its jump table 0x2995c0/0x2995b0): integers and floats -1, 0 or 1 (the node's less than the value: -1 for
// floats, the value's less: -1 for integers), strings by strcmp negated (stricmp, 0x1f1443, for subtype 9); any
// other type a debug break (0x42460) and 0
uint32_t ParamSet_CompareValue(uint32_t list, uint32_t id, uint32_t value) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(4);  // esi
    const uint32_t node = NodeOf(list, id);
    const uint32_t type = at<uint8_t>(node, 0);
    const uint32_t sub = at<uint8_t>(node, 1);
    uint32_t target = 0x002995A5;
    if (type <= 0xB) target = title_global<uint32_t>(0x002995B0 + uint32_t(title_global<uint8_t>(0x002995C0 + type)) * 4);
    switch (target) {
    case 0x0029951B: {
        const float v = at<float>(value, 0), r = at<float>(node, 4);
        SetXmm0(v);
        ctx.xmm[1].f[0] = r;
        ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
        if (r > v) return 0xFFFFFFFFu;
        return v > r ? 1 : 0;
    }
    case 0x00299535: {
        const int32_t v = at<int32_t>(value, 0), r = at<int32_t>(node, 4);
        if (v < r) return 0xFFFFFFFFu;
        return v > r ? 1 : 0;
    }
    case 0x0029954E:
        if (sub == 9) return 0u - Call(0x001F1443, {node + 4, at<uint32_t>(value, 0)});
        return uint32_t(-InlineStrcmp(node + 4, at<uint32_t>(value, 0)));
    default:
        Call(0x00042460, {});
        return 0;
    }
}

// whether a parameter's value (eax: the set's list, edx: the id) meets a value (ecx: its address) by the node's type
// (0x299498/0x299484) and its comparison (the subtype; integers 0x2994a4, floats 0x2994c8): equal, less, greater and
// so on, a plain equality, or strings equal (strcmp, or stricmp 0x1f1443 for subtype 9). eax as the code leaves it,
// the answer in al
uint32_t ParamSet_TestCondition(uint32_t list, uint32_t id, uint32_t value) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(4);  // esi
    const uint32_t node = NodeOf(list, id);
    const uint32_t sub = at<uint8_t>(node, 1);
    const uint32_t type = at<uint8_t>(node, 0);
    auto al = [](uint32_t eax, bool b) { return (eax & ~0xFFu) | (b ? 1u : 0u); };
    uint32_t target = 0x0029947B;
    if (type <= 0xB) target = title_global<uint32_t>(0x00299484 + uint32_t(title_global<uint8_t>(0x00299498 + type)) * 4);
    switch (target) {
    case 0x0029933B: {
        if (sub > 8) return al(node, false);
        const uint32_t op = title_global<uint32_t>(0x002994A4 + sub * 4);
        const int32_t r = at<int32_t>(node, 4), v = at<int32_t>(value, 0);
        switch (op) {
        case 0x0029934B: return al(uint32_t(r), r == v);
        case 0x00299355: return al(node, r < v);
        case 0x0029935F: return al(uint32_t(r), r > v);
        case 0x00299369: return al(node, r <= v);
        case 0x00299373: return al(uint32_t(r), r >= v);
        case 0x0029937D: return al(node, r != v);
        default: return al(node, false);
        }
    }
    case 0x00299387: {
        if (sub > 8) return al(node, false);
        const uint32_t op = title_global<uint32_t>(0x002994C8 + sub * 4);
        const float r = at<float>(node, 4), v = at<float>(value, 0);
        switch (op) {
        case 0x00299397: {
            SetXmm0(r);
            const uint32_t ah = LahfUcomiss(r, v);
            return al((node & ~0xFF00u) | (ah << 8), ah == 0x42);
        }
        case 0x002993AD: SetXmm0(v); return al(node, v > r);
        case 0x002993BF: SetXmm0(r); return al(node, r > v);
        case 0x002993D1: SetXmm0(v); return al(node, v >= r);
        case 0x002993E3: SetXmm0(r); return al(node, r >= v);
        case 0x002993F5: {
            SetXmm0(r);
            const uint32_t ah = LahfUcomiss(r, v);
            return al((node & ~0xFF00u) | (ah << 8), ah != 0x42);
        }
        default: return al(node, false);
        }
    }
    case 0x00299407:
        if (sub != 0) return al(node, false);
        return al(node, at<uint32_t>(node, 4) == at<uint32_t>(value, 0));
    case 0x00299417: {
        const uint32_t text = node + 4;
        if (sub == 0) {
            const int32_t r = InlineStrcmp(text, at<uint32_t>(value, 0));
            return al(uint32_t(r), r == 0);
        }
        if (sub != 9) return al(text, false);
        const uint32_t r = 0u - Call(0x001F1443, {text, at<uint32_t>(value, 0)});
        return al(r, r == 0);
    }
    default: {
        const uint32_t eax = Call(0x00042460, {});
        (void)ctx;
        return al(eax, false);
    }
    }
}

// an effect's parameter overrides (eax: a mask +0, the flags +0xc, the values from +0x18) added to a set (edi): each
// parameter whose mask bit is set, as a string (ParamSet_AddString) or a value (ParamSet_AddValue) with the same bit
// of the flags. eax as the code leaves it
uint32_t ParamSet_AddFxOverrides(uint32_t over, uint32_t set) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(4);  // esi
    struct Override {
        uint32_t bit, offset;
        bool text;
    };
    static constexpr Override kOverrides[10] = {{7, 0x18, true},   {4, 0x98, false},  {5, 0x9C, false},
                                                 {11, 0xA0, false}, {2, 0xA4, false},  {8, 0xA8, true},
                                                 {9, 0x128, false}, {10, 0x12C, false}, {1, 0x130, false},
                                                 {6, 0x134, true}};
    uint32_t eax = ctx.eax;
    auto add = [&](uint32_t fn, uint32_t eax_in, uint32_t id, uint32_t offset, uint32_t flag) {
        return CallRegs(fn, {{&X86Context::eax, eax_in}, {&X86Context::edx, set}}, {id, over + offset, flag});
    };
    for (const Override& o : kOverrides) {
        eax = at<uint32_t>(over, 0) >> o.bit;
        if (eax & 1)
            eax = add(o.text ? 0x00024630 : 0x00024730, eax, o.bit, o.offset,
                      (at<uint32_t>(over, 0xC) >> o.bit) & 0xFFFFFF01u);
    }
    if (at<uint8_t>(over, 0) & 1) {
        eax = at<uint8_t>(over, 0xC) & 1;
        eax = add(0x00024730, eax, 0, 0x1B4, eax);
    }
    if ((at<uint32_t>(over, 0) >> 3) & 1) {
        eax = (at<uint32_t>(over, 0xC) >> 3) & 0xFFFFFF01u;
        eax = add(0x00024730, eax, 3, 0x1B8, eax);
    }
    return eax;
}

namespace {
// the value slot of a node's value `vi` (a short index; -1 none): the definition's entry for the node's id (found by
// its short +0 among the +0x1e entries at +0x20, or the entry before the first when missing), its stride +4 times the
// index plus its base +8
uint32_t ResolveValueAddress(uint32_t def, uint32_t id_word, uint32_t vi) {
    const uint32_t n = at<uint16_t>(def, 0x1E);
    const uint32_t arr = at<uint32_t>(def, 0x20);
    int32_t j = -1;
    for (uint32_t k = 0; k < n; k++)
        if (at<uint16_t>(at<uint32_t>(arr + k * 4, 0), 0) == uint16_t(id_word)) {
            j = int32_t(k);
            break;
        }
    const uint32_t ent = at<uint32_t>(arr + uint32_t(int32_t(int16_t(j))) * 4, 0);
    return uint16_t(vi) * at<uint32_t>(ent, 4) + at<uint32_t>(ent, 8);
}
}  // namespace

// a parameter set (ecx) resolved against its definition's decision tree (+4, root +0x2c) into a choice (`out`): a
// stack of up to 0x80 nodes (locals of the game's frame) walked from the root; a leaf (its +0xc short with bit 15)
// has its choices gathered (ParamNode_CollectChoices); a branch on a parameter (the short's low 15 bits) the set does
// not hold takes all its children; otherwise each child (+4 children at +0, their value indexes at +8) is tested:
// for a parameter of kind 0 or 9 (the definition's +0x30 table +8) by a binary search with ParamSet_CompareValue (the
// one equal taken), else each by ParamSet_TestCondition (taken when it holds, a child with no value taken when the
// set's +0x238 bit for the parameter is clear). The child states are the game's own frame locals, kept from earlier
// calls where the search leaves them. eax as the code leaves it
uint32_t ParamSet_Resolve(uint32_t set, uint32_t out) {
    X86Context& ctx = *t_ctx;
    if (at<uint8_t>(set, 0x258) != 0) return (ctx.eax & ~0xFFu) | at<uint8_t>(set, 0x258);
    StackDepth frame(0x638);  // the 0x628 locals and ebx, ebp, esi, edi
    const uint32_t P = ctx.esp;
    const uint32_t stack = P + 0x38;
    const uint32_t state = P + 0x238;
    auto St = [&](uint32_t i) -> uint32_t& { return at<uint32_t>(state + i * 4, 0); };
    at<uint32_t>(stack, 0) = at<uint32_t>(at<uint32_t>(set, 4), 0x2C);
    uint32_t depth = 1;
    uint32_t esi = 1;
    uint32_t eax = 0;
    do {
        const int32_t top = int32_t(esi - 1);
        const uint32_t node = at<uint32_t>(stack + uint32_t(top > 0 ? top : 0) * 4, 0);
        if (esi != 0) depth = uint32_t(top);
        const uint32_t w = at<uint16_t>(node, 0xC);
        if (w & 0x8000) {
            eax = CallRegs(0x00296E50, {{&X86Context::eax, out}, {&X86Context::ecx, node}}, {});
            esi = depth;
            continue;
        }
        const uint32_t id = w & 0x7FFF;
        const uint32_t bit = 1u << (id & 0x1F);
        const uint32_t word = uint32_t(int32_t(id) >> 5) * 4;
        bool untested = false;
        if ((at<uint32_t>(set + word, 0x210) & bit) == 0) {
            untested = true;
        } else {
            const uint32_t count = at<uint16_t>(node, 4);
            if (count != 0) {
                const uint32_t def = at<uint32_t>(set, 4);
                const uint32_t values = at<uint32_t>(node, 8);
                uint32_t i = 0;
                uint32_t k = 0;
                do {
                    const uint32_t vi = uint32_t(int32_t(at<int16_t>(values + (i & 0xFFFF) * 2, 0)));
                    bool live = false;
                    if (uint16_t(vi) != 0xFFFF) live = ResolveValueAddress(def, w, vi) != 0;
                    if (live) St(k) = 2;
                    else St(k) = (at<uint32_t>(set + word, 0x238) & bit) != 0 ? 0 : 1;
                    i++;
                    k = uint32_t(int32_t(int16_t(i)));
                } while (int32_t(k) < int32_t(count));
            }
            const uint32_t kind = at<uint8_t>(at<uint32_t>(at<uint32_t>(at<uint32_t>(set, 4), 0x30), 8) + id, 0);
            if (kind == 0 || kind == 9) {
                uint32_t low = 0, high = count;
                uint32_t mid = uint32_t(int32_t(count) / 2);
                if (mid != 0xFFFFFFFFu) {
                    for (;;) {
                        const uint32_t def = at<uint32_t>(set, 4);
                        const uint32_t vi =
                            uint32_t(int32_t(at<int16_t>(at<uint32_t>(node, 8) + (mid & 0xFFFF) * 2, 0)));
                        bool done = false;
                        uint32_t v = 0;
                        if (uint16_t(vi) != 0xFFFF) v = ResolveValueAddress(def, at<uint16_t>(node, 0xC), vi);
                        if (v == 0) {
                            high--;
                        } else {
                            const uint32_t r = CallRegs(0x002994F0,
                                                        {{&X86Context::eax, set},
                                                         {&X86Context::edx, at<uint16_t>(node, 0xC) & 0x7FFFu},
                                                         {&X86Context::ecx, v}},
                                                        {});
                            if (r == 0) {
                                St(mid) = 0;
                                done = true;
                            } else if (int32_t(r) > 0) {
                                high = mid;
                            } else {
                                low = mid;
                            }
                        }
                        if (done) break;
                        const uint32_t next = uint32_t(int32_t(high + low) / 2);
                        if (next == mid) break;
                        mid = next;
                    }
                }
            } else {
                for (uint32_t k = 0; k < count; k = k + 1) {
                    if (St(k) == 2) {
                        const uint32_t vw = at<uint16_t>(at<uint32_t>(node, 8) + (k & 0xFFFF) * 2, 0);
                        const uint32_t v =
                            vw == 0xFFFF ? 0 : ResolveValueAddress(at<uint32_t>(set, 4), at<uint16_t>(node, 0xC), vw);
                        const uint32_t r = CallRegs(0x00299310,
                                                    {{&X86Context::eax, set},
                                                     {&X86Context::edx, at<uint16_t>(node, 0xC) & 0x7FFFu},
                                                     {&X86Context::ecx, v}},
                                                    {});
                        St(k) = uint8_t(r) != 0 ? 0 : 1;
                    }
                    if (k + 1 >= at<uint16_t>(node, 4)) break;
                }
            }
        }
        const uint32_t n = at<uint16_t>(node, 4);
        eax = 0;
        esi = depth;
        for (uint32_t i = 0; i < n; i++) {
            eax = i + 1;
            if (!untested && St(i) != 0) continue;
            if (int32_t(esi) < 0x80) {
                at<uint32_t>(stack + esi * 4, 0) = at<uint32_t>(at<uint32_t>(node, 0) + (i & 0xFFFF) * 4, 0);
                depth = depth + 1;
                esi = depth;
            }
        }
        eax = n;
    } while (esi != 0);
    return eax;
}

}  // namespace decomp

// the list in eax (left there), the node in esi, the flag in cl
DECOMP_FUNC(00023710) {
    decomp::ParamList_Add(ctx.eax, ctx.esi, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// thiscall: the list in ecx, the flags (ret 4)
DECOMP_FUNC(00023840) {
    ctx.eax = decomp::ParamList_Delete(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// thiscall: the set in ecx, the flags (ret 4)
DECOMP_FUNC(000238B0) {
    ctx.eax = decomp::ParamSet_Delete(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the node list in ecx, the choice in eax (left there)
DECOMP_FUNC(00296E50) {
    decomp::ParamNode_CollectChoices(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the set in edx; the id, the text and the flag (ret 12)
DECOMP_FUNC(00024630) {
    ctx.eax = decomp::ParamSet_AddString(ctx.edx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 12;
}

// the set in edx; the id, the value's address and the flag (ret 12)
DECOMP_FUNC(00024730) {
    ctx.eax = decomp::ParamSet_AddValue(ctx.edx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 12;
}

// the set's list in eax, the id in edx, the value's address in ecx; cdecl
DECOMP_FUNC(002994F0) {
    ctx.eax = decomp::ParamSet_CompareValue(ctx.eax, ctx.edx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the set's list in eax, the id in edx, the value's address in ecx; cdecl
DECOMP_FUNC(00299310) {
    ctx.eax = decomp::ParamSet_TestCondition(ctx.eax, ctx.edx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the overrides in eax, the set in edi
DECOMP_FUNC(00023B20) {
    ctx.eax = decomp::ParamSet_AddFxOverrides(ctx.eax, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// thiscall: the set in ecx, the choice (ret 4)
DECOMP_FUNC(0029B9F0) {
    ctx.eax = decomp::ParamSet_Resolve(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}
