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
