// effects / param_set: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include <cmath>
#include "decomp/regs.h"

// ---- from fx.cpp ----
// The effects system: effect definitions and systems, their emitters and particle pools, random numbers and the
// effects the game plays.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// the game's stack depth for the life of the scope (its pushes, or a call's return address)
struct StackDepth {
    uint32_t saved;
    explicit StackDepth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~StackDepth() { t_ctx->esp = saved; }
};
}  // namespace

// a parameter list (eax) emptied: its values (+8, count +4) and its 18 fields from +0x208 cleared
void ParamList_Clear(uint32_t list) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    uint32_t i = 0;
    ctx.edx = at<uint32_t>(list, 4);
    if (at<uint32_t>(list, 4) != 0) {
        StackDepth push_edi(4);
        do {
            at<uint32_t>(list, 8 + i * 4) = 0;
            i++;
        } while (i < at<uint32_t>(list, 4));
        ctx.edx = list + 8 + i * 4;
    }
    ctx.ecx = i;
    at<uint32_t>(list, 4) = 0;
    for (uint32_t k = 0x208; k <= 0x24C; k += 4) at<uint32_t>(list, k) = 0;
}

// a parameter list (eax) set up empty (its table 0x8376c0)
void ParamList_Init(uint32_t list) {
    at<uint32_t>(list, 0) = 0x008376C0;
    at<uint32_t>(list, 4) = 0;
    for (uint32_t k = 0x208; k <= 0x24C; k += 4) at<uint32_t>(list, k) = 0;
    t_ctx->ecx = 0;
}

// a parameter choice (edi: its values +0, its parameter list +4) for the parameter named by the word in bx: the
// list's entry (+0x20, count word +0x1e) with that name, and the value the choice picks in it (+8 of the entry,
// the choice's word for it); 0 when the name or the choice is missing
uint32_t ParamChoice_GetValue(uint32_t choice, uint16_t name) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // ebp, esi
    const uint32_t list = at<uint32_t>(choice, 4);
    const uint32_t count = at<uint16_t>(list, 0x1E);
    ctx.ecx = count;
    uint32_t i = 0;
    bool found = false;
    if (count != 0) {
        const uint32_t names = at<uint32_t>(list, 0x20);
        for (; i < count; i++) {
            ctx.edx = names + i * 4;
            if (at<uint16_t>(at<uint32_t>(names, i * 4), 0) == name) {
                found = true;
                break;
            }
        }
    }
    const int32_t index = found ? int32_t(int16_t(i)) : -1;
    if (index == -1) return 0;
    const int32_t pick = at<int16_t>(at<uint32_t>(choice, 0) + uint32_t(index) * 2, 0);
    ctx.ecx = uint32_t(pick);
    if (pick == -1) return 0;
    const uint32_t entry = at<uint32_t>(at<uint32_t>(list, 0x20), (uint32_t(index) & 0xFFFF) * 4);
    ctx.edx = entry;
    ctx.ecx = at<uint32_t>(entry, 8);
    return Wrap(ctx.ecx + (uint32_t(pick) & 0xFFFF) * 4);
}
}  // namespace

// the list in eax, left there
DECOMP_FUNC(000237B0) {
    decomp::ParamList_Clear(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the set in ecx
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// a parameter set (ecx) destroyed: its table 0x8376b8, +0x45c and +0x258 cleared, its list (+8) emptied, given
// back its own table (0x8376c0) and emptied again; eax the list
static void ParamSet_Destruct(X86Context& c) {
    Push(c, c.esi);  // 00023870 push esi
    c.esi = c.ecx;  // 00023871 mov esi, ecx
    Push(c, c.edi);  // 00023873 push edi
    c.edi = c.esi + 0x8u;  // 00023874 lea edi, [esi+0x08]
    c.eax = c.edi;  // 00023877 mov eax, edi
    W32(c.esi, 0x8376B8u);  // 00023879 mov dword ptr [esi], 0x8376B8
    W32(c.esi + 0x45Cu, 0x0u);  // 0002387F mov dword ptr [esi+0x45C], 0x00
    CallAt(c, 0x000237B0, 0x0002388E);  // 00023889 call 0x000237B0
    W8(c.esi + 0x258u, uint8_t(0x0u));  // 0002388E mov byte ptr [esi+0x258], 0x00
    W32(c.edi, 0x8376C0u);  // 00023895 mov dword ptr [edi], 0x8376C0
    c.eax = c.edi;  // 0002389B mov eax, edi
    c.edi = Pop(c);  // 0002389D pop edi
    c.esi = Pop(c);  // 0002389E pop esi
    return Jump(c, 0x000237B0);  // 0002389F jmp 0x000237B0
}
}  // namespace decomp::exact
DECOMP_FUNC(00023870) { decomp::exact::ParamSet_Destruct(ctx); }

// the list in eax, left there
DECOMP_FUNC(00023690) {
    decomp::ParamList_Init(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the choice in edi, the name in bx; the value's address in eax
DECOMP_FUNC(00024940) {
    ctx.eax = decomp::ParamChoice_GetValue(ctx.edi, uint16_t(ctx.ebx));
    decomp::ReturnCdecl(ctx);
}

// ---- from param_set.cpp ----
// The effects' parameter sets: a list of up to 64 parameter nodes (count +4, the nodes from +8, a byte per parameter
// id at +0x108 with the node's place, and bit fields by id at +0x208, +0x228 and +0x230), and a set (a list at +8
// with the nodes' own storage from +0x259, its fill +0x45c and a full flag +0x258) filled from a definition (+4).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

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
}  // namespace

// the list in eax (left there), the node in esi, the flag in cl
DECOMP_FUNC(00023710) {
    decomp::ParamList_Add(ctx.eax, ctx.esi, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// thiscall: the list in ecx, the flags (ret 4)
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// a parameter list (ecx) destroyed (its table 0x8376c0, emptied) and freed when the flag's bit 0 is set; returns it
static void ParamList_Delete(X86Context& c) {
    Push(c, c.esi);  // 00023840 push esi
    c.esi = c.ecx;  // 00023841 mov esi, ecx
    c.eax = c.esi;  // 00023843 mov eax, esi
    W32(c.esi, 0x8376C0u);  // 00023845 mov dword ptr [esi], 0x8376C0
    CallAt(c, 0x000237B0, 0x00023850);  // 0002384B call 0x000237B0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00023855 jz 0x00023860
        Push(c, c.esi);  // 00023857 push esi
        CallAt(c, 0x000428D0, 0x0002385D);  // 00023858 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0002385D add esp, 0x04
    }
    c.eax = c.esi;  // 00023860 mov eax, esi
    c.esi = Pop(c);  // 00023862 pop esi
    return Ret(c, 0x4);  // 00023863 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00023840) { decomp::exact::ParamList_Delete(ctx); }

// thiscall: the set in ecx, the flags (ret 4)
namespace decomp::exact {
// a parameter set (ecx) destroyed as ParamSet_Destruct does and freed when the flag's bit 0 is set; returns it
static void ParamSet_Delete(X86Context& c) {
    Push(c, c.esi);  // 000238B0 push esi
    c.esi = c.ecx;  // 000238B1 mov esi, ecx
    Push(c, c.edi);  // 000238B3 push edi
    c.edi = c.esi + 0x8u;  // 000238B4 lea edi, [esi+0x08]
    c.eax = c.edi;  // 000238B7 mov eax, edi
    W32(c.esi, 0x8376B8u);  // 000238B9 mov dword ptr [esi], 0x8376B8
    W32(c.esi + 0x45Cu, 0x0u);  // 000238BF mov dword ptr [esi+0x45C], 0x00
    CallAt(c, 0x000237B0, 0x000238CE);  // 000238C9 call 0x000237B0
    W8(c.esi + 0x258u, uint8_t(0x0u));  // 000238CE mov byte ptr [esi+0x258], 0x00
    c.eax = c.edi;  // 000238D5 mov eax, edi
    W32(c.edi, 0x8376C0u);  // 000238D7 mov dword ptr [edi], 0x8376C0
    CallAt(c, 0x000237B0, 0x000238E2);  // 000238DD call 0x000237B0
    if ((uint32_t(R8(c.esp + 0xCu)) & 0x1u) != 0) {  // 000238E7 jz 0x000238F2
        Push(c, c.esi);  // 000238E9 push esi
        CallAt(c, 0x000428D0, 0x000238EF);  // 000238EA call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000238EF add esp, 0x04
    }
    c.edi = Pop(c);  // 000238F2 pop edi
    c.eax = c.esi;  // 000238F3 mov eax, esi
    c.esi = Pop(c);  // 000238F5 pop esi
    return Ret(c, 0x4);  // 000238F6 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(000238B0) { decomp::exact::ParamSet_Delete(ctx); }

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

// ---- from qcommon_core.cpp ----
// The common engine's memory: the zone heaps (aligned allocations, frees, the current heap, its fallbacks and the level
// heaps), the handle pools (fixed arrays of items handed out by handle), and the open files' and file requests'
// records looked up by handle (a file's record, driver data, size and device bit, a request's status), the file
// devices by bit, a string appended within a bound and the forward vector of angles; also the std library's fill,
// copy and erase of words, a 256-handle table's free, a name map's node, the string-keyed maps' lower and upper
// bounds, a block's tail cleared and a vector turned by a physics body; a heap set up (also over zone memory) and its
// region detached, the small heaps' setup, free and destroy, the aligned allocator's hooks, a colour scaled,
// clamped and packed, and the current heap's summary.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// the heaps: 8 of 0x494 bytes from 0x008ff638 (the first is the default heap), the current one's address at
// 0x00901ae8; a heap's region is [+0x474, +0x478), its break +0x47c, bytes in use +0x488, their peak +0x48c and the
// heap to try next +0x490
constexpr uint32_t kHeaps = 0x008FF638;
constexpr uint32_t kHeapSize = 0x494;
constexpr uint32_t kCurrentHeap = 0x00901AE8;
constexpr uint32_t kDefaultInUse = 0x008FFABC;  // the default heap's +0x484: 0 before it is set up
constexpr uint32_t kLevelHeapCount = 0x008FF5A8;
constexpr uint32_t kLevelHeaps = 0x008FF4A8;    // the level heaps' addresses
constexpr uint32_t kBreakOnFail = 0x00901AEC;   // a byte: an int3 when an allocation fails or a free is bad
constexpr uint32_t kHeapFreeBlock = 0x00043260;

uint32_t& CurrentHeap() { return title_global<uint32_t>(kCurrentHeap); }

// the default heap when it is set up, else 0 (the game's neg, sbb, and)
uint32_t DefaultHeap() { return title_global<uint32_t>(kDefaultInUse) != 0 ? kHeaps : 0; }

// a block's size from the word before it (its low two bits are flags)
uint32_t BlockSize(uint32_t block) { return at<uint32_t>(block, uint32_t(-4)) & ~3u; }

// a jump to fn at the game's esp (esp0, where the return address is): fn gets the overridden function's own
// arguments in place, as the game's tail jump gives them (and may change them there); callee-saved registers kept
uint32_t TailJump(uint32_t fn, uint32_t esp0) {
    X86Context& c = *t_ctx;
    const uint32_t saved[4] = {c.ebx, c.esi, c.edi, c.ebp};
    const uint32_t ret = kernel::R32(esp0);  // the caller's return address, kept
    c.esp = esp0;
    kernel::W32(c.esp, 0xFFFFFFF0u);  // calls return through the host stack
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = esp0;
    kernel::W32(esp0, ret);
    return c.eax;
}
}  // namespace
uint32_t Heap_Free(uint32_t block, uint32_t tail_esp = 0);
void Heap_FreeIn(uint32_t heap, uint32_t block);
uint32_t Heap_FreeFromOwner(uint32_t heap, uint32_t block, uint32_t entry);

// Z_Free: a block freed into the level heap that holds it (0x008ff4a8), else the heap whose region holds it (made
// current for the free), else the current heap when its region holds it; nothing for a null block
void Z_Free(uint32_t block) {
    if (block == 0) return;
    for (int32_t i = 0; i < int32_t(title_global<uint32_t>(kLevelHeapCount)); i++) {
        if (Heap_FreeFromOwner(title_global<uint32_t>(kLevelHeaps + uint32_t(i) * 4), block, 0) & 0xFF) return;
    }
    for (uint32_t i = 0; i < 8; i++) {
        const uint32_t heap = kHeaps + i * kHeapSize;
        if (at<uint32_t>(heap, 0x484) != 0 && block >= at<uint32_t>(heap, 0x474) && block < at<uint32_t>(heap, 0x478)) {
            Heap_FreeIn(heap, block);
            return;
        }
    }
    const uint32_t heap = CurrentHeap();
    if (block >= at<uint32_t>(heap, 0x474) && block < at<uint32_t>(heap, 0x478)) Heap_Free(block);
}
}  // namespace

// the block on the stack
DECOMP_FUNC(000428D0) {
    decomp::Z_Free(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// ---- from qcom_small6.cpp ----
// Small memory context, stream, common, math and cvar helpers in 0x28C000-0x29FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/qcom_small6.h, autotest.py) and in play.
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

// Res_Construct_296DF0 (00296DF0): a resource (edx) registered in the list at 0x9719F8 when it has room (20), its
// vtable set to 0x837728 and its 0x63 words cleared; returned (in: EDX)
void Res_Construct_296DF0(X86Context& c) {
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
    W32(c.edx, 0x837728u);
    x86_rep_stos(c, kernel::g_base, 4);
    c.eax = c.edx;
    c.edi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00296DF0) { decomp::Res_Construct_296DF0(ctx); }
