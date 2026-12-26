// effects / fx_load: decompiled functions of this engine module, gathered from the batches they were done in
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
uint32_t apsMemoryPool_FreeSlots(uint32_t pool);

// a memory pool's (ecx) slot `index`: its address (the pool's base +0x18 plus index times the slot size +0x14)
// when the slot's state (byte +7 of its 8-byte entry in the table +0x1c) is 1 (in use), else 0
uint32_t FxPool_SlotAddress(uint32_t pool, uint32_t index) {
    t_ctx->edx = index;
    if (at<uint8_t>(at<uint32_t>(pool, 0x1C) + index * 8, 7) != 1) return 0;
    return Wrap(at<uint32_t>(pool, 0x14) * index + at<uint32_t>(pool, 0x18));
}

// a memory pool (ecx) set up empty with a slot table (the argument); its free list (+0x20) and +0x10 none
void FxPool_Init(uint32_t pool, uint32_t table) {
    at<uint32_t>(pool, 0) = 0;
    at<uint32_t>(pool, 4) = 0;
    at<uint32_t>(pool, 8) = 0;
    at<uint32_t>(pool, 0x14) = 0;
    at<uint32_t>(pool, 0x18) = 0;
    at<uint32_t>(pool, 0xC) = 0x7FFFFFFF;
    at<uint32_t>(pool, 0x10) = 0xFFFFFFFF;
    at<uint32_t>(pool, 0x1C) = table;
    at<uint16_t>(pool, 0x20) = 0xFFFF;
    t_ctx->ecx = table;
    t_ctx->edx = 0xFFFFFFFF;
}

// ---- effect loading (fx_load) ----

// an effect's flag (+0xc0) cleared or set
void FxEffect_SetFlagC0(uint32_t effect, uint32_t on) { at<uint32_t>(effect, 0xC0) = on; }

// the global pool set (0x909f08) released of a block (0x9bc50); eax what that leaves
uint32_t FxPools_ReleaseGlobal(uint32_t block) {
    const uint32_t pools = title_global<uint32_t>(0x00909F08);
    return CallRegs(0x0009BC50, {{&X86Context::eax, block}, {&X86Context::ecx, pools}}, {block});
}

// a parameter block's (ecx) slot (its array +0xc) set; eax the array, ecx the value, edx the index
void FxParamBlock_SetSlot(uint32_t block, uint32_t index, uint32_t value) {
    X86Context& ctx = *t_ctx;
    const uint32_t array = at<uint32_t>(block, 0xC);
    at<uint32_t>(array, index * 4) = value;
    ctx.eax = array;
    ctx.ecx = value;
    ctx.edx = index;
}

// a system's (ecx) parameter (its table +0x5c, 12 bytes each, the value at +8) set to a float; eax the index
// times 3, ecx the table, xmm0 the value
void FxSystem_SetParamFloat(uint32_t system, uint32_t index, uint32_t value) {
    X86Context& ctx = *t_ctx;
    const uint32_t table = at<uint32_t>(system, 0x5C);
    const uint32_t i3 = index * 3;
    ctx.xmm[0].u[0] = value;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<uint32_t>(table, i3 * 4 + 8) = value;
    ctx.eax = i3;
    ctx.ecx = table;
}

// a vertex format (ecx: its bits +0) given more bits, and its layout worked out again (0xa07f0)
uint32_t FxVertexFormat_Add(uint32_t format, uint32_t bits) {
    const uint32_t v = at<uint32_t>(format, 0) | bits;
    at<uint32_t>(format, 0) = v;
    return CallRegs(0x000A07F0, {{&X86Context::eax, bits}, {&X86Context::ecx, format}, {&X86Context::edx, v}}, {});
}

// an element list (ecx) emptied: data, capacity and count words, and +8; eax the list, ecx 0
void FxElementList_Init(uint32_t list) {
    X86Context& ctx = *t_ctx;
    at<uint32_t>(list, 0) = 0;
    at<uint16_t>(list, 4) = 0;
    at<uint16_t>(list, 6) = 0;
    at<uint32_t>(list, 8) = 0;
    ctx.eax = list;
    ctx.ecx = 0;
}

// a vertex format (ecx) with no bits, its layout worked out (0xa07f0); eax the format
void FxVertexFormat_Init(uint32_t format) {
    StackDepth push_esi(4);
    at<uint32_t>(format, 0) = 0;
    CallRegs(0x000A07F0, {{&X86Context::ecx, format}, {&X86Context::esi, format}}, {});
}

// the simple shader's name: the string `out` given the text at 0x7c6718 (0x11060); eax `out`
void FxSimpleShader_GetName(uint32_t out) {
    StackDepth push_esi(4);
    CallRegs(0x00011060, {{&X86Context::ecx, out}, {&X86Context::esi, out}}, {0x007C6718});
}

// a constant (table 0x7c5af0, its value +4) made from 8 bytes of the allocator (0x8bb760, its table +4); 0 when
// out of memory. xmm0 the value when made
uint32_t FxConst_New(uint32_t value) {
    X86Context& ctx = *t_ctx;
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t p = CallReg(&X86Context::ecx, alloc, at<uint32_t>(at<uint32_t>(alloc, 0), 4), {8, 4});
    if (p == 0) return 0;
    ctx.xmm[0].u[0] = value;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<uint32_t>(p, 0) = 0x007C5AF0;
    at<uint32_t>(p, 4) = value;
    return p;
}

// a system's (ecx) emitter parameter, on the x87 stack: its definition (+0x48) has the parameters (+0x58, 0x2c
// bytes each: stage +0x20, list +0x24, slot +0x28) and the stages (+0x50, 0x3c bytes each, the lists +0x14)
void FxSystem_GetEmitterParam(uint32_t system, uint32_t index) {
    X86Context& ctx = *t_ctx;
    const uint32_t def = at<uint32_t>(system, 0x48);
    const uint32_t param = index * 0x2C + at<uint32_t>(def, 0x58);
    const uint32_t stages = at<uint32_t>(def, 0x50);
    const uint32_t lists = at<uint32_t>(at<uint32_t>(param, 0x20) * 0x3C + stages, 0x14);
    const uint32_t entry = at<uint32_t>(at<uint32_t>(lists, 0), at<uint32_t>(param, 0x24) * 4);
    const uint32_t slot = at<uint32_t>(param, 0x28);
    const uint32_t values = at<uint32_t>(entry, 4);
    ctx.eax = values;
    ctx.ecx = entry;
    ctx.edx = slot;
    x87_push(ctx, double(at<float>(values, slot * 4)));
}

// a stage or emitter added to an effect (ecx): its array (stages +0x50, count +0x56; emitters +0x58, count +0x5e)
// grown by one (0x96df0 / 0x96f00), the most any effect has (0x909b90 / 0x909b94) kept; eax the new one's index
uint32_t FxEffect_AddEntry(uint32_t effect, uint32_t array, uint32_t resize, uint32_t most) {
    StackDepth pushes(8);  // esi, edi
    const uint32_t n = uint32_t(int32_t(at<int16_t>(effect, array + 6)));
    CallRegs(resize, {{&X86Context::eax, n + 1}, {&X86Context::ecx, effect + array}, {&X86Context::esi, effect},
                      {&X86Context::edi, n}},
             {n + 1});
    const uint32_t now = uint32_t(int32_t(at<int16_t>(effect, array + 6)));
    if (int32_t(now) > int32_t(title_global<uint32_t>(most))) title_global<uint32_t>(most) = now;
    return n;
}

// an op's draw: the op (ecx) kept in a local whose address is passed on in ecx to the op kind's draw; ecx what that
// local holds afterwards, eax what the draw leaves
uint32_t FxOp_Draw(uint32_t op, uint32_t draw) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, op);
    StackDepth push_ecx(4);
    const uint32_t r = CallRegs(draw, {{&X86Context::ecx, entry - 4}}, {});
    ctx.ecx = kernel::R32(entry - 4);
    return r;
}

// an op kind's shaders made: the vertex shader (0x761f0 into `vertex`, from the declaration `decl` and the program
// at `vertex_src`) and the pixel shader (0x76210 into `pixel`, from the program at `pixel_src`); the first call's
// arguments stay on the stack under the second's
uint32_t FxOp_InitShaders(uint32_t vertex, uint32_t decl, uint32_t vertex_src, uint32_t pixel, uint32_t pixel_src) {
    const uint32_t v = title_global<uint32_t>(vertex_src);
    const uint32_t r = CallRegs(0x000761F0, {{&X86Context::eax, v}}, {vertex, decl, v});
    StackDepth left(12);
    const uint32_t p = title_global<uint32_t>(pixel_src);
    return CallRegs(0x00076210, {{&X86Context::eax, r}, {&X86Context::ecx, p}}, {pixel, p});
}

// the 0x31 op (ecx, table 0x7c6724) set up from a source's two words (+0 to +0x10, +4 to +0xc); eax the op, ecx and
// edx the words
void FxOp31_Init(uint32_t op, uint32_t src) {
    X86Context& ctx = *t_ctx;
    at<uint32_t>(op, 4) = 0;
    at<uint32_t>(op, 8) = 0;
    at<uint32_t>(op, 0) = 0x007C6724;
    ctx.edx = at<uint32_t>(src, 4);
    at<uint32_t>(op, 0xC) = ctx.edx;
    ctx.ecx = at<uint32_t>(src, 0);
    at<uint32_t>(op, 0x10) = ctx.ecx;
    at<uint32_t>(op, 4) = 0x31;
    ctx.eax = op;
}

// a quad op (ecx) set up by its base (0x9ef00 or the grid's 0x9ed10) from a source, then given its table and its
// kind (+4): `kind`, or `kind_alt` when the source's +0x24 is set; eax the op, ecx the source's +0x24
void FxOp_InitKind(uint32_t op, uint32_t src, uint32_t base, uint32_t table, uint32_t kind, uint32_t kind_alt) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // esi, edi
    CallRegs(base, {{&X86Context::ecx, op}, {&X86Context::esi, op}, {&X86Context::edi, src}}, {src});
    at<uint32_t>(op, 0) = table;
    ctx.ecx = at<uint32_t>(src, 0x24);
    at<uint32_t>(op, 4) = ctx.ecx != 0 ? kind_alt : kind;
    ctx.eax = op;
}

// a range (table `table`, low +4, high +8) made from 12 bytes of the allocator (0x8bb760, its table +4), its two
// ends put in order; 0 when out of memory. xmm0 and xmm1 the two ends as given
uint32_t FxRange_New(uint32_t table, uint32_t a, uint32_t b) {
    X86Context& ctx = *t_ctx;
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t p = CallReg(&X86Context::ecx, alloc, at<uint32_t>(at<uint32_t>(alloc, 0), 4), {12, 4});
    if (p == 0) return 0;
    ctx.xmm[0].u[0] = a;
    ctx.xmm[1].u[0] = b;
    for (int i = 1; i < 4; i++) ctx.xmm[0].u[i] = ctx.xmm[1].u[i] = 0;
    at<uint32_t>(p, 0) = table;
    at<uint32_t>(p, 4) = a;
    at<uint32_t>(p, 8) = b;
    if (std::bit_cast<float>(a) > std::bit_cast<float>(b)) {
        at<uint32_t>(p, 4) = b;
        at<uint32_t>(p, 8) = a;
    }
    return p;
}

// a stage's (ecx) vertex format (+0x18) collected: its actions' (list +0x14, 0x9c9b0), its renderer's (+0x10, its
// +4) and 0x600, each added through 0xa0860; eax what the last add leaves
uint32_t FxEffectStage_CollectFormat(uint32_t stage) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    const uint32_t format = stage + 0x18;
    uint32_t eax = ctx.eax;
    const uint32_t list = at<uint32_t>(stage, 0x14);
    if (list != 0)
        eax = CallRegs(0x0009C9B0, {{&X86Context::eax, format}, {&X86Context::ecx, list}, {&X86Context::esi, stage}},
                       {format});
    eax = at<uint32_t>(stage, 0x10);
    if (eax != 0)
        eax = CallRegs(0x000A0860, {{&X86Context::eax, eax}, {&X86Context::ecx, format}, {&X86Context::esi, stage}},
                       {at<uint32_t>(eax, 4)});
    return CallRegs(0x000A0860, {{&X86Context::eax, eax}, {&X86Context::ecx, format}, {&X86Context::esi, stage}}, {0x600});
}

// an op's (ecx) instance data (+0x70, +0x74, +0x78) set from three values, or all cleared when any is 0
void FxOp_SetInstances(uint32_t op, uint32_t a, uint32_t b, uint32_t c) {
    X86Context& ctx = *t_ctx;
    if (a != 0) {
        ctx.edx = b;
        if (b != 0) {
            ctx.eax = c;
            if (c != 0) {
                at<uint32_t>(op, 0x74) = a;
                at<uint32_t>(op, 0x70) = b;
                at<uint32_t>(op, 0x78) = c;
                return;
            }
        }
    }
    at<uint32_t>(op, 0x74) = 0;
    at<uint32_t>(op, 0x70) = 0;
    at<uint32_t>(op, 0x78) = 0;
}

// an action list's (ecx: actions +0, count word +6) vertex formats (each action's +0x18) added to `format`
// (0xa0860); eax what the last add leaves, or the count
uint32_t FxActionList_CollectFormat(uint32_t list, uint32_t format) {
    StackDepth pushes(8);  // esi, edi
    uint32_t eax = uint32_t(int32_t(at<int16_t>(list, 6)));
    const uint32_t begin = at<uint32_t>(list, 0), end = begin + eax * 4;
    if (begin == end) return eax;
    StackDepth push_ebx(4);
    for (uint32_t p = begin; p != end; p += 4) {
        const uint32_t bits = at<uint32_t>(at<uint32_t>(p, 0), 0x18);
        eax = CallRegs(0x000A0860, {{&X86Context::eax, eax}, {&X86Context::ecx, format}, {&X86Context::edx, bits},
                                    {&X86Context::ebx, format}, {&X86Context::esi, p}, {&X86Context::edi, end}},
                       {bits});
    }
    return eax;
}

// a stage's (ecx) renderer (+0x10: its destructor, table +0, with 0) and action list (+0x14: 0x9ca90) destroyed and
// given back to the allocator (its table +8); eax what the last call leaves
uint32_t FxEffectStage_Release(uint32_t stage) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    uint32_t eax = ctx.eax;
    const uint32_t renderer = at<uint32_t>(stage, 0x10);
    if (renderer != 0) {
        const uint32_t table = at<uint32_t>(renderer, 0);
        CallRegs(at<uint32_t>(table, 0), {{&X86Context::eax, table}, {&X86Context::ecx, renderer}, {&X86Context::esi, stage}},
                 {0});
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        eax = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8),
                       {{&X86Context::eax, at<uint32_t>(stage, 0x10)}, {&X86Context::ecx, alloc},
                        {&X86Context::edx, at<uint32_t>(alloc, 0)}, {&X86Context::esi, stage}},
                       {at<uint32_t>(stage, 0x10)});
    }
    const uint32_t list = at<uint32_t>(stage, 0x14);
    if (list != 0) {
        CallRegs(0x0009CA90, {{&X86Context::eax, eax}, {&X86Context::ecx, list}, {&X86Context::esi, stage}}, {});
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        eax = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8),
                       {{&X86Context::eax, at<uint32_t>(stage, 0x14)}, {&X86Context::ecx, alloc},
                        {&X86Context::edx, at<uint32_t>(alloc, 0)}, {&X86Context::esi, stage}},
                       {at<uint32_t>(stage, 0x14)});
    }
    return eax;
}

// a pool set (ecx) destroyed: cleared (0x9bff0), its array given back to the allocator with the allocator's flag
// (0x909948) off around it, and the global pool set (0x909f08) cleared; eax what the free leaves, or 0
uint32_t FxPools_Destroy(uint32_t set) {
    StackDepth pushes(8);  // esi, edi
    CallRegs(0x0009BFF0, {{&X86Context::ecx, set}, {&X86Context::esi, set}}, {});
    uint32_t eax = at<uint32_t>(set, 0);
    if (eax != 0) {
        StackDepth push_ebx(4);
        const uint32_t flag = title_global<uint32_t>(0x00909948);
        title_global<uint32_t>(0x00909948) = 0;
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        eax = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8),
                       {{&X86Context::eax, at<uint32_t>(alloc, 0)}, {&X86Context::ecx, alloc},
                        {&X86Context::edx, at<uint32_t>(set, 0)}, {&X86Context::ebx, flag}, {&X86Context::esi, set},
                        {&X86Context::edi, 0}},
                       {at<uint32_t>(set, 0)});
        title_global<uint32_t>(0x00909948) = flag;
        at<uint32_t>(set, 0) = 0;
        at<uint16_t>(set, 4) = 0;
        at<uint16_t>(set, 6) = 0;
    }
    title_global<uint32_t>(0x00909F08) = 0;
    return eax;
}

// an object's bounds (+0x60, four lanes) scaled by 0x83eaf4 into `out`, its fourth lane 1 (through a 16-byte aligned
// local); eax and ecx `out`, edx the 1's bits, xmm0 1, xmm1 the scaled lanes
void FxVec3_ScaledHalfExtent(uint32_t out, uint32_t src) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t L = ((entry - 4) & ~15u) - 0x10;
    const float k = g(0x0083EAF4);
    for (uint32_t i = 0; i < 4; i++) {
        float v = at<float>(src, 0x60 + i * 4);
        v = v * k;
        ctx.xmm[1].f[i] = v;
        kernel::W32(L + i * 4, std::bit_cast<uint32_t>(v));
    }
    const uint32_t one = std::bit_cast<uint32_t>(g(0x0083EB20));
    ctx.xmm[0].u[0] = one;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(out, i) = kernel::R32(L + i);
    kernel::W32(L + 0xC, one);
    at<uint32_t>(out, 0xC) = one;
    ctx.eax = ctx.ecx = out;
    ctx.edx = one;
}

// a node added to the scene (0x90259c): with the op's (ecx) +8 negative, to the list +0x304 (count +0x30c) with
// that negated as its +8; else to the list +0x308 (count +0x310) with the depth as its +8
void FxNode_AddToScene(uint32_t op, uint32_t node, uint32_t depth) {
    X86Context& ctx = *t_ctx;
    const int32_t key = int32_t(at<uint32_t>(op, 8));
    if (key < 0) {
        at<uint32_t>(node, 8) = 0u - uint32_t(key);
        ctx.edx = at<uint32_t>(title_global<uint32_t>(0x0090259C), 0x304);
        at<uint32_t>(node, 4) = ctx.edx;
        at<uint32_t>(title_global<uint32_t>(0x0090259C), 0x304) = node;
        at<uint32_t>(title_global<uint32_t>(0x0090259C), 0x30C) += 1;
        ctx.eax = title_global<uint32_t>(0x0090259C);
        ctx.ecx = node;
        return;
    }
    ctx.xmm[0].u[0] = depth;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<uint32_t>(node, 8) = depth;
    ctx.edx = at<uint32_t>(title_global<uint32_t>(0x0090259C), 0x308);
    at<uint32_t>(node, 4) = ctx.edx;
    at<uint32_t>(title_global<uint32_t>(0x0090259C), 0x308) = node;
    at<uint32_t>(title_global<uint32_t>(0x0090259C), 0x310) += 1;
    ctx.eax = ctx.ecx = title_global<uint32_t>(0x0090259C);
}

// a vertex format's (ecx: bits +0) layout: each of its 0x1a parts present gets its offset (byte +8 + part, the sizes
// in 0x8bbbe0), the others 0; the size (+4) rounded up to 16; eax the format, ecx 0x1a, edx the size
void FxVertexFormat_Layout(uint32_t format) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // esi, edi
    uint32_t offset = 0;
    for (uint32_t i = 0; i < 0x1A; i++) {
        if (at<uint32_t>(format, 0) & (1u << i)) {
            at<uint8_t>(format, 8 + i) = uint8_t(offset);
            offset += title_global<uint8_t>(0x008BBBE0 + i);
        } else {
            at<uint8_t>(format, 8 + i) = 0;
        }
    }
    offset = (offset + 0xF) & ~0xFu;
    at<uint32_t>(format, 4) = offset;
    ctx.eax = format;
    ctx.ecx = 0x1A;
    ctx.edx = offset;
}

// whether a value (always the first one) lies within a range's (ecx) lanes (lows from +4, highs `high` further),
// for up to `most` of `count` lanes; 1 or 0. edx the lane reached, xmm0 the last value read
uint32_t FxRange_WithinN(uint32_t range, uint32_t count, uint32_t value, int32_t most, uint32_t high) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    int32_t n = int32_t(count);
    if (n > most) n = most;
    ctx.edx = 0;
    if (n <= 0) return 1;
    ctx.ecx = value;
    auto load = [&](uint32_t bits) {
        ctx.xmm[0].u[0] = bits;
        ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    };
    for (int32_t i = 0; i < n; i++) {
        const uint32_t lo = range + 4 + uint32_t(i) * 4;
        load(at<uint32_t>(lo, 0));
        if (at<float>(lo, 0) > at<float>(value, 0)) return 0;
        load(at<uint32_t>(value, 0));
        if (at<float>(value, 0) > at<float>(lo + high, 0)) return 0;
        ctx.edx = uint32_t(i + 1);
    }
    return 1;
}

// a constant vector (table 0x7c5b08, its three values +4) made from 16 bytes of the allocator (0x8bb760, its table
// +4), the values copied through locals first; 0 when out of memory. xmm0 the third value when made
uint32_t FxConstVector_New(uint32_t v) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    StackDepth locals(0xC);
    const uint32_t L = entry - 0xC;
    kernel::W32(L, at<uint32_t>(v, 0));
    kernel::W32(L + 4, at<uint32_t>(v, 4));
    kernel::W32(L + 8, at<uint32_t>(v, 8));
    ctx.xmm[0].u[0] = kernel::R32(L + 8);
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t p = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4), {{&X86Context::eax, at<uint32_t>(alloc, 0)},
                                                                         {&X86Context::ecx, alloc}},
                                {0x10, 4});
    if (p == 0) return 0;
    ctx.xmm[0].u[0] = kernel::R32(L + 8);
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<uint32_t>(p, 0) = 0x007C5B08;
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(p, 4 + i) = kernel::R32(L + i);
    return p;
}

// `count` systems (0xd0 bytes each) from the allocator (0x8bb760, its table +4) with an alignment, each one's bounds
// set up (0x97500); eax the block
uint32_t FxSystems_New(uint32_t count, uint32_t align) {
    StackDepth pushes(8);  // ebx, edi
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t block = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4),
                                    {{&X86Context::eax, at<uint32_t>(alloc, 0)}, {&X86Context::ecx, alloc},
                                     {&X86Context::edx, count * 0xD0}, {&X86Context::edi, count}},
                                    {count * 0xD0, align});
    if (int32_t(count) <= 0) return block;
    StackDepth push_esi(4);
    uint32_t p = block;
    for (uint32_t i = count; i != 0; i--, p += 0xD0)
        if (p != 0) CallRegs(0x00097500, {{&X86Context::ecx, p}, {&X86Context::ebx, block}, {&X86Context::esi, p},
                                          {&X86Context::edi, i}},
                             {});
    return block;
}

// an array of `capacity` 16-byte entries from the allocator (its table +4, the allocator's flag 0x909948 off around
// it), the first `count` given kind 3 (+0) and 0 (+4); eax the array or 0, ecx and edx its used end
uint32_t FxArray16_New(uint32_t capacity, uint32_t count) {
    X86Context& ctx = *t_ctx;
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t flag = title_global<uint32_t>(0x00909948);
    uint32_t p;
    {
        StackDepth push_esi(4);
        title_global<uint32_t>(0x00909948) = 0;
        p = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4), {{&X86Context::eax, at<uint32_t>(alloc, 0)},
                                                              {&X86Context::ecx, alloc},
                                                              {&X86Context::edx, capacity << 4},
                                                              {&X86Context::esi, flag}},
                     {capacity << 4, 4});
        title_global<uint32_t>(0x00909948) = flag;
    }
    if (p == 0) return 0;
    const uint32_t end = (count << 4) + p;
    uint32_t e = p;
    for (; e != end; e += 0x10)
        if (e != 0) {
            at<uint32_t>(e, 0) = 3;
            at<uint32_t>(e, 4) = 0;
        }
    ctx.ecx = e;
    ctx.edx = end;
    return p;
}

// whether a value (always the first one) equals a constant's (ecx) lanes from +4, for up to `most` of `count`
// lanes; 1 or 0. ecx the lane's address, edx its index, xmm0 the value
uint32_t FxConst_WithinN(uint32_t constant, uint32_t count, uint32_t value, int32_t most) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // esi, edi
    int32_t n = int32_t(count);
    if (n > most) n = most;
    ctx.edx = 0;
    if (n <= 0) return 1;
    uint32_t c = constant + 4;
    for (int32_t i = 0; i < n; i++, c += 4) {
        ctx.ecx = c;
        ctx.xmm[0].u[0] = at<uint32_t>(value, 0);
        ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
        if (!(at<float>(value, 0) == at<float>(c, 0))) return 0;
        ctx.edx = uint32_t(i + 1);
    }
    ctx.ecx = c;
    return 1;
}

// a pool set's (ecx: pools +0, count word +6) stats: each pool's read (0x9b830, into a local block) and the set's
// totals (+8 to +0x14) cleared; eax 0
void FxPools_ResetStats(uint32_t set) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    StackDepth frame(0x48 + 12);  // the locals, then ebx, esi, edi
    const uint32_t begin = at<uint32_t>(set, 0);
    const uint32_t end = begin + uint32_t(int32_t(at<int16_t>(set, 6))) * 4;
    for (uint32_t p = begin; p != end; p += 4)
        CallRegs(0x0009B830, {{&X86Context::ecx, at<uint32_t>(p, 0)}, {&X86Context::ebx, end}, {&X86Context::esi, p},
                              {&X86Context::edi, set}},
                 {entry - 0x48});
    at<uint32_t>(set, 0x14) = 0;
    at<uint32_t>(set, 0xC) = 0;
    at<uint32_t>(set, 0x10) = 0;
    at<uint32_t>(set, 8) = 0;
    ctx.eax = 0;
}

// a shader constant (0x3e7440 on `base` + 0x60 with four values in a 16-byte aligned local) set from x, y, 0, 0
uint32_t FxShader_SetConstant(uint32_t base, float x, float y) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, saved_ebp = ctx.ebp;
    kernel::W32(entry - 4, saved_ebp);
    const uint32_t L = ((entry - 4) & ~15u) - 0x10;
    kernel::W32(L, std::bit_cast<uint32_t>(x));
    kernel::W32(L + 4, std::bit_cast<uint32_t>(y));
    kernel::W32(L + 8, 0);
    kernel::W32(L + 0xC, 0);
    ctx.ebp = entry - 4;
    ctx.esp = L;
    const uint32_t r = CallRegs(0x003E7440, {{&X86Context::ecx, base + 0x60}, {&X86Context::edx, L}}, {});
    ctx.esp = entry;
    ctx.ebp = saved_ebp;
    return r;
}

void SetLane0(X86Xmm& x, float v) {
    x.f[0] = v;
    x.u[1] = x.u[2] = x.u[3] = 0;
}

// a fade constant: with s = ((1 - far alpha) - (1 - near alpha)) / (far - near, or 1 when that is 0), the constant
// (s, (1 - near alpha) - s * near, 0, 0)
uint32_t FxShader_SetFadeConstant(uint32_t base, float near, float far, float near_alpha, float far_alpha) {
    X86Context& ctx = *t_ctx;
    const float one = g(0x0083EB20);
    float span = far;
    span = span - near;
    SetLane0(ctx.xmm[3], 0.0f);
    SetLane0(ctx.xmm[4], one);
    SetLane0(ctx.xmm[5], near);
    float a = one;
    a = a - near_alpha;
    float b = one;
    b = b - far_alpha;
    if (span == 0.0f) span = one;
    SetLane0(ctx.xmm[2], span);
    b = b - a;
    b = b / span;
    const float s = b;
    b = b * near;
    a = a - b;
    SetLane0(ctx.xmm[0], a);
    SetLane0(ctx.xmm[1], b);
    return FxShader_SetConstant(base, s, a);
}

// a depth range constant: near and far scaled by 0x83f2a0, s = 1 / (far - near, or 1 when that is 0), the constant
// (s, 0 - s * near, 0, 0)
uint32_t FxShader_SetDepthRangeConstant(uint32_t base, float near, float far) {
    X86Context& ctx = *t_ctx;
    const float k = g(0x0083F2A0);
    float n = near;
    n = n * k;
    float f = far;
    f = f * k;
    f = f - n;
    SetLane0(ctx.xmm[2], 0.0f);
    if (f == 0.0f) f = g(0x0083EB20);
    float s = g(0x0083EB20);
    s = s / f;
    SetLane0(ctx.xmm[3], s);
    float m = s;
    m = m * n;
    float o = 0.0f;
    o = o - m;
    SetLane0(ctx.xmm[0], m);
    SetLane0(ctx.xmm[1], o);
    return FxShader_SetConstant(base, s, o);
}

// the 0x1d5 op (ecx, table 0x7c70a0) set up from a source: its +0x24 lanes to +0x10, two words (+0, +4) to +0x20,
// and seven half-words (+8 to +0x20, every 4 bytes) to +0x28; eax the op
void FxOp1d5_Init(uint32_t op, uint32_t src) {
    X86Context& ctx = *t_ctx;
    kernel::W32(ctx.esp - 4, ctx.ebp);
    at<uint32_t>(op, 0) = 0x007C70A0;
    at<uint32_t>(op, 4) = 0;
    at<uint32_t>(op, 8) = 0;
    for (uint32_t i = 0; i < 4; i++) {
        ctx.xmm[0].u[i] = at<uint32_t>(src, 0x24 + i * 4);
        at<uint32_t>(op, 0x10 + i * 4) = ctx.xmm[0].u[i];
    }
    at<uint32_t>(op, 0x20) = at<uint32_t>(src, 0);
    ctx.edx = at<uint32_t>(src, 4);
    at<uint32_t>(op, 0x24) = ctx.edx;
    for (uint32_t i = 0; i < 6; i++) {
        const uint16_t w = at<uint16_t>(src, 8 + i * 4);
        ctx.edx = (ctx.edx & 0xFFFF0000u) | w;
        at<uint16_t>(op, 0x28 + i * 2) = w;
    }
    const uint16_t last = at<uint16_t>(src, 0x20);
    ctx.ecx = (src & 0xFFFF0000u) | last;
    at<uint16_t>(op, 0x34) = last;
    at<uint32_t>(op, 4) = 0x1D5;
    ctx.eax = op;
}

// an action (ecx, table 0x7c6220) set up: its two lists (+4, +0xc) filled (0x9c5a0) with `a` and `b` zeros (a local
// float 0, the slot of `a` cleared in between), +0x14 and +0x18 from `c` and `d`, and the first list's first two
// values 0x83ef2c and 0x7c5000; eax the action
void FxAction_Init(uint32_t action, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    StackDepth pushes(12);  // ecx (the local), esi, edi
    const uint32_t local = entry - 4;
    ctx.xmm[0].u[0] = ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<uint32_t>(action, 0) = 0x007C6220;
    kernel::W32(local, 0);
    CallRegs(0x0009C5A0, {{&X86Context::eax, local}, {&X86Context::ecx, action + 4}, {&X86Context::esi, action},
                          {&X86Context::edi, action + 4}},
             {a, local});
    kernel::W32(entry + 4, 0);
    CallRegs(0x0009C5A0, {{&X86Context::eax, b}, {&X86Context::ecx, action + 0xC}, {&X86Context::edx, local},
                          {&X86Context::esi, action}, {&X86Context::edi, action + 4}},
             {b, local});
    at<uint32_t>(action, 0x14) = c;
    at<uint32_t>(action, 0x18) = d;
    const uint32_t list = at<uint32_t>(action, 4);
    at<uint32_t>(list, 0) = title_global<uint32_t>(0x0083EF2C);
    const uint32_t big = title_global<uint32_t>(0x007C5000);
    at<uint32_t>(at<uint32_t>(action, 4), 4) = big;
    ctx.xmm[0].u[0] = big;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.ecx = at<uint32_t>(action, 4);
    ctx.edx = d;
    ctx.eax = action;
}

// the 0x53 quad op (ecx, table 0x7c8490) set up from a source: its +0x14 lanes to +0x20, +0 and +4 to +0x30, +0x28
// and +0x2c to +0x38, its +8 lanes (through a 16-byte aligned local) to +0x10, and its kind (+4) 0x53, or 0x853
// when the source's +0x24 is set; eax the op
void FxOp53_Init(uint32_t op, uint32_t src) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u, L = A - 0x10;
    at<uint32_t>(op, 4) = 0;
    at<uint32_t>(op, 8) = 0;
    at<uint32_t>(op, 0) = 0x007C8490;
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(op, 0x20 + i) = at<uint32_t>(src, 0x14 + i);
    at<uint32_t>(op, 0x30) = at<uint32_t>(src, 0);
    at<uint32_t>(op, 0x34) = at<uint32_t>(src, 4);
    at<uint32_t>(op, 0x38) = at<uint32_t>(src, 0x28);
    at<uint32_t>(op, 0x3C) = at<uint32_t>(src, 0x2C);
    kernel::W32(A - 0x20, ctx.edi);
    for (uint32_t i = 0; i < 4; i++) {
        ctx.xmm[0].u[i] = at<uint32_t>(src, 8 + i * 4);
        kernel::W32(L + i * 4, ctx.xmm[0].u[i]);
    }
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(op, 0x10 + i) = kernel::R32(L + i);
    ctx.edx = 0x53;
    ctx.ecx = src;
    if (at<uint32_t>(src, 0x24) != 0) {
        ctx.ecx = 0x853;
        at<uint32_t>(op, 4) = 0x853;
    } else {
        at<uint32_t>(op, 4) = 0x53;
    }
    ctx.eax = op;
}

// the grid op (ecx, table 0x7c8220) set up as a 0x53 op (0x9ef00), then its columns (source +0x30) and cells less one
// (columns times rows +0x34) as floats (+0x40, +0x44), one over each (+0x48, +0x4c), its +8 lanes again to +0x10
// (through a 16-byte aligned local) and its kind 0x153, or 0x953 when the source's +0x24 is set; eax the op
void FxOpGrid_Init(uint32_t op, uint32_t src) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, saved_ebp = ctx.ebp;
    kernel::W32(entry - 4, saved_ebp);
    const uint32_t A = (entry - 4) & ~15u, L = A - 0x10;
    kernel::W32(A - 0x1C, ctx.esi);
    kernel::W32(A - 0x20, ctx.edi);
    ctx.ebp = entry - 4;
    ctx.esp = A - 0x20;
    CallRegs(0x0009EF00, {{&X86Context::ecx, op}, {&X86Context::esi, op}, {&X86Context::edi, src}}, {src});
    ctx.esp = entry;
    ctx.ebp = saved_ebp;
    at<uint32_t>(op, 0) = 0x007C8220;
    const int32_t cols = int32_t(at<uint32_t>(src, 0x30)), rows = int32_t(at<uint32_t>(src, 0x34));
    ctx.xmm[0].f[0] = float(cols);
    at<float>(op, 0x40) = ctx.xmm[0].f[0];
    const uint32_t cells = at<uint32_t>(src, 0x34) * at<uint32_t>(src, 0x30) - 1;
    ctx.xmm[0].f[0] = float(int32_t(cells));
    at<float>(op, 0x44) = ctx.xmm[0].f[0];
    ctx.xmm[1].f[0] = float(cols);
    const float one = g(0x0083EB20);
    float inv = one;
    inv = inv / ctx.xmm[1].f[0];
    ctx.xmm[2].f[0] = inv;
    ctx.xmm[2].u[1] = ctx.xmm[2].u[2] = ctx.xmm[2].u[3] = 0;
    at<float>(op, 0x48) = inv;
    ctx.xmm[1].f[0] = float(rows);
    float inv2 = one;
    inv2 = inv2 / ctx.xmm[1].f[0];
    at<float>(op, 0x4C) = inv2;
    for (uint32_t i = 0; i < 4; i++) {
        ctx.xmm[0].u[i] = at<uint32_t>(src, 8 + i * 4);
        kernel::W32(L + i * 4, ctx.xmm[0].u[i]);
    }
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(op, 0x10 + i) = kernel::R32(L + i);
    ctx.edx = kernel::R32(L + 8);
    ctx.ecx = at<uint32_t>(src, 0x24);
    at<uint32_t>(op, 4) = ctx.ecx != 0 ? 0x953 : 0x153;
    ctx.eax = op;
}

// a pool slot's (ecx: slot size +0x14, base +0x18, slot table +0x1c, 8 bytes each) tag (low 24 bits of +4) set for
// the slot holding `address`; 0 when the tag is above the slot size or already set, else the address
uint32_t FxPool_SetSlotTag(uint32_t pool, uint32_t address, uint32_t tag) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // esi, edi
    const int32_t size = int32_t(at<uint32_t>(pool, 0x14));
    if (int32_t(tag) > size) return 0;
    StackDepth push_ebx(4);
    const int32_t delta = int32_t(address - at<uint32_t>(pool, 0x18));
    const int32_t index = delta / size;
    const uint32_t slot = at<uint32_t>(pool, 0x1C) + uint32_t(index) * 8;
    ctx.ecx = slot;
    const uint32_t old = at<uint32_t>(slot, 4);
    ctx.edx = uint32_t(int32_t(old << 8) >> 8);
    if (tag == ctx.edx) return 0;
    ctx.edx = ((old ^ tag) & 0xFFFFFF) ^ old;
    at<uint32_t>(slot, 4) = ctx.edx;
    return address;
}

// a pointer array (ecx: data +0, capacity and count words +4, +6) made with `count` copies of a value: the data from
// the allocator (its table +4, the allocator's flag 0x909948 off around it); both words 0 when out of memory; eax
// the array
void FxPtrArray_InitFill(uint32_t array, uint32_t count, uint32_t value) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(12);  // ebx, esi, edi
    const uint32_t flag = title_global<uint32_t>(0x00909948);
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    title_global<uint32_t>(0x00909948) = 0;
    const uint32_t p = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4),
                                {{&X86Context::eax, at<uint32_t>(alloc, 0)}, {&X86Context::ecx, alloc},
                                 {&X86Context::edx, count * 4}, {&X86Context::ebx, flag}, {&X86Context::esi, array},
                                 {&X86Context::edi, count}},
                                {count * 4, 4});
    title_global<uint32_t>(0x00909948) = flag;
    at<uint32_t>(array, 0) = p;
    if (p == 0) {
        at<uint16_t>(array, 6) = 0;
        at<uint16_t>(array, 4) = 0;
        return;
    }
    at<uint16_t>(array, 6) = uint16_t(count);
    at<uint16_t>(array, 4) = uint16_t(count);
    if (int16_t(count) <= 0) return;
    ctx.ecx = value;
    for (int32_t i = 0; i < int32_t(at<int16_t>(array, 6)); i++) {
        at<uint32_t>(at<uint32_t>(array, 0), uint32_t(i) * 4) = at<uint32_t>(value, 0);
        ctx.edx = uint32_t(int32_t(at<int16_t>(array, 6)));
    }
}

// the pool of a pool set (ecx: pools +0, count word +6) that holds `address` (base +0x18 set, the address at most
// (slots +0 - 1) times the slot size +0x14 past it) given the slot's tag (0x9b710); 0 when the address is 0 or no
// pool holds it
uint32_t FxPools_SetSlotTag(uint32_t set, uint32_t address, uint32_t tag) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    if (address == 0) return 0;
    StackDepth pushes(8);  // ebx, edi
    const uint32_t begin = at<uint32_t>(set, 0);
    const uint32_t end = begin + uint32_t(int32_t(at<int16_t>(set, 6))) * 4;
    for (uint32_t p = begin; p != end; p += 4) {
        const uint32_t pool = at<uint32_t>(p, 0);
        const uint32_t base = at<uint32_t>(pool, 0x18);
        ctx.ecx = base;
        ctx.edx = p;
        if (base == 0 || int32_t(address - base) < 0) continue;
        const uint32_t room = (at<uint32_t>(pool, 0) - 1) * at<uint32_t>(pool, 0x14) - address + base;
        if (int32_t(room) < 0) continue;
        return CallRegs(0x0009B710, {{&X86Context::eax, pool}, {&X86Context::ecx, pool}, {&X86Context::edx, p},
                                     {&X86Context::ebx, room}, {&X86Context::esi, address}, {&X86Context::edi, end}},
                        {address, tag});
    }
    return 0;
}

// a vector range (table `table`, lows +4, highs +0x10) made from 0x1c bytes of the allocator (its table +4) from
// two vectors (copied to locals first), each pair of values put in order; 0 when out of memory. xmm0 and xmm1 the
// last pair as given
uint32_t FxVectorRange_New(uint32_t table, uint32_t a, uint32_t b) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t L = entry - 0x18;
    for (uint32_t i = 0; i < 12; i += 4) {
        kernel::W32(L + i, at<uint32_t>(a, i));
        kernel::W32(L + 0xC + i, at<uint32_t>(b, i));
    }
    ctx.xmm[0].u[0] = at<uint32_t>(b, 8);
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    uint32_t p;
    {
        StackDepth locals(0x18);
        p = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4), {{&X86Context::eax, at<uint32_t>(alloc, 0)},
                                                              {&X86Context::ecx, alloc}},
                     {0x1C, 4});
    }
    if (p == 0) return 0;
    at<uint32_t>(p, 0) = table;
    for (uint32_t k = 0; k < 3; k++) {
        const uint32_t x = kernel::R32(L + k * 4), y = kernel::R32(L + 0xC + k * 4);
        ctx.xmm[0].u[0] = x;
        ctx.xmm[1].u[0] = y;
        for (int i = 1; i < 4; i++) ctx.xmm[0].u[i] = ctx.xmm[1].u[i] = 0;
        at<uint32_t>(p, 4 + k * 4) = x;
        at<uint32_t>(p, 0x10 + k * 4) = y;
        if (std::bit_cast<float>(x) > std::bit_cast<float>(y)) {
            at<uint32_t>(p, 4 + k * 4) = y;
            at<uint32_t>(p, 0x10 + k * 4) = x;
        }
    }
    return p;
}

// a block given back to the pool of a pool set (ecx: pools +0, count word +6) that holds it (as in
// FxPools_SetSlotTag): its slot (index (address - base) / slot size) put at the head of the pool's free list
// (+0x20, the slot's word +2 the old head), its owner bits and in-use byte cleared and the use count (+4) lowered;
// 1, or 0 when the address is 0 or no pool holds it
uint32_t FxPools_Release(uint32_t set, uint32_t address) {
    X86Context& ctx = *t_ctx;
    if (address == 0) return 0;
    StackDepth pushes(12);  // ebx, esi, edi
    const uint32_t begin = at<uint32_t>(set, 0);
    const uint32_t end = begin + uint32_t(int32_t(at<int16_t>(set, 6))) * 4;
    for (uint32_t p = begin; p != end; p += 4) {
        const uint32_t pool = at<uint32_t>(p, 0);
        const uint32_t base = at<uint32_t>(pool, 0x18);
        ctx.ecx = pool;
        ctx.edx = p + 4;
        if (base == 0 || int32_t(address - base) < 0) continue;
        const uint32_t room = (at<uint32_t>(pool, 0) - 1) * at<uint32_t>(pool, 0x14) - address + base;
        if (int32_t(room) < 0) continue;
        const int32_t index = int32_t(address - at<uint32_t>(pool, 0x18)) / int32_t(at<uint32_t>(pool, 0x14));
        const uint32_t table = at<uint32_t>(pool, 0x1C);
        at<uint16_t>(table + uint32_t(index) * 8, 2) = at<uint16_t>(pool, 0x20);
        const uint32_t slot = table + uint32_t(index) * 8;
        at<uint16_t>(pool, 0x20) = uint16_t(index);
        at<uint32_t>(slot, 4) &= 0xFF000000u;
        at<uint8_t>(slot, 7) = 0;
        at<uint32_t>(pool, 4) -= 1;
        ctx.edx = slot;
        return 1;
    }
    ctx.edx = end;
    return 0;
}

// the particle library set up: the global pool set (0x1c bytes, 0x909f08: its array reserved for 10 (0x9f4c0) and
// resized to none (0x9c620), its totals cleared), the random state (4 bytes, table 0x7c5fc0, 0x909f04, also kept in
// 0x90993c), the emitter set (0xc bytes, 0x9f250 with the count 0x8bb864) and the system pool (0x951c0 with the
// count 0x8bb866); eax what the last leaves, ecx that count
uint32_t FX_InitParticleLibrary() {
    X86Context& ctx = *t_ctx;
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    uint32_t p2;
    {
        StackDepth pushes(8);  // esi, edi
        const uint32_t set = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4),
                                      {{&X86Context::eax, at<uint32_t>(alloc, 0)}, {&X86Context::ecx, alloc}}, {0x1C, 4});
        if (set != 0) {
            title_global<uint32_t>(0x00909F08) = set;
            at<uint32_t>(set, 0) = 0;
            at<uint16_t>(set, 4) = 0;
            at<uint16_t>(set, 6) = 0;
            CallRegs(0x0009F4C0, {{&X86Context::ecx, set}, {&X86Context::esi, set}, {&X86Context::edi, 0}}, {10});
            CallRegs(0x0009C620, {{&X86Context::ecx, set}, {&X86Context::esi, set}, {&X86Context::edi, 0}}, {0});
            at<uint32_t>(set, 0x18) = 0;
            at<uint32_t>(set, 0x14) = 0;
            at<uint32_t>(set, 0xC) = 0;
            at<uint32_t>(set, 0x10) = 0;
            at<uint32_t>(set, 8) = 0;
        }
        const uint32_t a2 = title_global<uint32_t>(0x008BB760);
        const uint32_t rnd = CallRegs(at<uint32_t>(at<uint32_t>(a2, 0), 4),
                                      {{&X86Context::ecx, a2}, {&X86Context::edx, at<uint32_t>(a2, 0)},
                                       {&X86Context::esi, set}, {&X86Context::edi, 0}},
                                      {4, 4});
        if (rnd != 0) {
            title_global<uint32_t>(0x00909F04) = rnd;
            at<uint32_t>(rnd, 0) = 0x007C5FC0;
        }
        title_global<uint32_t>(0x0090993C) = title_global<uint32_t>(0x00909F04);
        const uint32_t a3 = title_global<uint32_t>(0x008BB760);
        p2 = CallRegs(at<uint32_t>(at<uint32_t>(a3, 0), 4),
                      {{&X86Context::eax, title_global<uint32_t>(0x00909F04)}, {&X86Context::ecx, a3},
                       {&X86Context::edx, at<uint32_t>(a3, 0)}, {&X86Context::esi, set}, {&X86Context::edi, 0}},
                      {0xC, 4});
    }
    if (p2 != 0)
        CallRegs(0x0009F250, {{&X86Context::eax, p2}, {&X86Context::ecx, p2}},
                 {uint32_t(int32_t(title_global<int16_t>(0x008BB864)))});
    const uint32_t n = uint32_t(int32_t(title_global<int16_t>(0x008BB866)));
    const uint32_t r = CallRegs(0x000951C0, {{&X86Context::edx, n}}, {n});
    ctx.ecx = kernel::R32(ctx.esp - 4);
    ctx.edx = n;
    return r;
}

// a log (ecx) set up as the current one (0x909908): no lines (+0), its eight lines (0x104 bytes each, 0x820 bytes of
// the allocator, +4) each with code 0 and empty text; eax the log
void FxLog_Init(uint32_t log) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // ebx, esi
    title_global<uint32_t>(0x00909908) = log;
    at<uint32_t>(log, 0) = 0;
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t lines = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4),
                                    {{&X86Context::eax, at<uint32_t>(alloc, 0)}, {&X86Context::ecx, alloc},
                                     {&X86Context::ebx, 0}, {&X86Context::esi, log}},
                                    {0x820, 4});
    for (uint32_t k = 0; k < 8; k++) {
        const uint32_t e = lines + k * 0x104;
        ctx.ecx = e;
        if (e == 0) continue;
        at<uint32_t>(e, 0) = 0;
        at<uint8_t>(e, 4) = 0;
    }
    at<uint32_t>(log, 4) = lines;
    ctx.eax = log;
}

// a pointer vector (ecx: data +0, capacity and count words +4, +6) given room for `capacity`: a new block from the
// allocator (its table +4, the allocator's flag 0x909948 off around it) with the pointers copied and the old block
// given back; 1, or 0 when out of memory
uint32_t apsPtrVector_Reserve(uint32_t vec, uint32_t capacity) {
    StackDepth push_esi(4);
    if (!(int32_t(capacity) > int32_t(at<int16_t>(vec, 4)))) return 1;
    StackDepth pushes(12);  // ebx, ebp, edi
    const int32_t count = int32_t(at<int16_t>(vec, 6));
    const uint32_t flag = title_global<uint32_t>(0x00909948);
    title_global<uint32_t>(0x00909948) = 0;
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t p = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4),
                                {{&X86Context::eax, capacity << 2}, {&X86Context::ecx, alloc},
                                 {&X86Context::edx, at<uint32_t>(alloc, 0)}, {&X86Context::ebx, uint32_t(count)},
                                 {&X86Context::ebp, flag}, {&X86Context::esi, vec}},
                                {capacity << 2, 4});
    title_global<uint32_t>(0x00909948) = flag;
    if (p == 0) return 0;
    for (int32_t i = 0; i < count; i++) at<uint32_t>(p, uint32_t(i) * 4) = at<uint32_t>(at<uint32_t>(vec, 0), uint32_t(i) * 4);
    if (at<uint32_t>(vec, 0) != 0) {
        const uint32_t f2 = title_global<uint32_t>(0x00909948);
        const uint32_t a2 = title_global<uint32_t>(0x008BB760);
        title_global<uint32_t>(0x00909948) = 0;
        CallRegs(at<uint32_t>(at<uint32_t>(a2, 0), 8), {{&X86Context::eax, at<uint32_t>(a2, 0)}, {&X86Context::ecx, a2},
                                                       {&X86Context::edx, at<uint32_t>(vec, 0)},
                                                       {&X86Context::ebx, uint32_t(count)}, {&X86Context::ebp, f2},
                                                       {&X86Context::esi, vec}, {&X86Context::edi, p}},
                 {at<uint32_t>(vec, 0)});
        title_global<uint32_t>(0x00909948) = f2;
        at<uint32_t>(vec, 0) = 0;
        at<uint16_t>(vec, 4) = 0;
        at<uint16_t>(vec, 6) = 0;
    }
    at<uint16_t>(vec, 4) = uint16_t(capacity);
    at<uint32_t>(vec, 0) = p;
    at<uint16_t>(vec, 6) = uint16_t(count);
    return 1;
}

// an effect definition (ecx) released: each stage's renderer and action list destroyed and given back (as in
// FxEffectStage_Release), then the emitter table (+0x58) and the stage table (+0x50) given back to the allocator
// with its flag (0x909948) off around each and cleared; eax what the last free leaves
uint32_t FxEffectDef_Release(uint32_t def) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    StackDepth pushes(16);  // ecx (the local), ebp, esi, edi
    uint32_t eax = uint32_t(int32_t(at<int16_t>(def, 0x56)));
    if (int32_t(eax) > 0) {
        StackDepth push_ebx(4);
        kernel::W32(entry - 4, eax);
        for (uint32_t off = 0;; off += 0x3C) {
            const uint32_t stage = at<uint32_t>(def, 0x50) + off;
            const uint32_t renderer = at<uint32_t>(stage, 0x10);
            if (renderer != 0) {
                const uint32_t table = at<uint32_t>(renderer, 0);
                CallRegs(at<uint32_t>(table, 0), {{&X86Context::eax, table}, {&X86Context::ecx, renderer},
                                                  {&X86Context::ebx, off}, {&X86Context::ebp, 0},
                                                  {&X86Context::esi, stage}, {&X86Context::edi, def}},
                         {0});
                const uint32_t alloc = title_global<uint32_t>(0x008BB760);
                CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8),
                         {{&X86Context::eax, at<uint32_t>(stage, 0x10)}, {&X86Context::ecx, alloc},
                          {&X86Context::edx, at<uint32_t>(alloc, 0)}, {&X86Context::ebx, off}, {&X86Context::ebp, 0},
                          {&X86Context::esi, stage}, {&X86Context::edi, def}},
                         {at<uint32_t>(stage, 0x10)});
            }
            const uint32_t list = at<uint32_t>(stage, 0x14);
            if (list != 0) {
                CallRegs(0x0009CA90, {{&X86Context::ecx, list}, {&X86Context::ebx, off}, {&X86Context::ebp, 0},
                                      {&X86Context::esi, stage}, {&X86Context::edi, def}},
                         {});
                const uint32_t alloc = title_global<uint32_t>(0x008BB760);
                CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8),
                         {{&X86Context::eax, at<uint32_t>(stage, 0x14)}, {&X86Context::ecx, alloc},
                          {&X86Context::edx, at<uint32_t>(alloc, 0)}, {&X86Context::ebx, off}, {&X86Context::ebp, 0},
                          {&X86Context::esi, stage}, {&X86Context::edi, def}},
                         {at<uint32_t>(stage, 0x14)});
            }
            eax = kernel::R32(entry - 4) - 1;
            kernel::W32(entry - 4, eax);
            if (eax == 0) break;
        }
    }
    for (uint32_t field : {0x58u, 0x50u}) {
        if (at<uint32_t>(def, field) == 0) continue;
        const uint32_t flag = title_global<uint32_t>(0x00909948);
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        title_global<uint32_t>(0x00909948) = 0;
        eax = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8), {{&X86Context::eax, at<uint32_t>(def, field)},
                                                                {&X86Context::ecx, alloc},
                                                                {&X86Context::edx, at<uint32_t>(alloc, 0)},
                                                                {&X86Context::ebp, 0}, {&X86Context::esi, flag},
                                                                {&X86Context::edi, def}},
                       {at<uint32_t>(def, field)});
        title_global<uint32_t>(0x00909948) = flag;
        at<uint32_t>(def, field) = 0;
        at<uint16_t>(def, field + 4) = 0;
        at<uint16_t>(def, field + 6) = 0;
    }
    (void)ctx;
    return eax;
}

// an array of 16-byte entries (ecx: data +0, capacity and count words +4, +6) given room for `capacity`: a new array
// (0x29a40 with the count) with the entries copied and the old data given back to the allocator (its table +8, the
// allocator's flag 0x909948 off around it); 1, or 0 when out of memory. ecx the array when nothing was needed, else
// the count (kept in the slot of the pushed ecx)
uint32_t FxArray16_Reserve(uint32_t array, uint32_t capacity) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    StackDepth pushes(8);  // ecx (the local), esi
    kernel::W32(entry - 4, array);
    if (!(int32_t(capacity) > int32_t(at<int16_t>(array, 4)))) {
        ctx.ecx = kernel::R32(entry - 4);
        return 1;
    }
    StackDepth pushes2(8);  // ebx, edi
    const uint32_t count = uint32_t(int32_t(at<int16_t>(array, 6)));
    kernel::W32(entry - 4, count);
    const uint32_t p = CallRegs(0x00029A40, {{&X86Context::eax, capacity}, {&X86Context::ecx, array},
                                             {&X86Context::ebx, count}, {&X86Context::esi, array}},
                                {capacity, count});
    if (p == 0) {
        ctx.ecx = kernel::R32(entry - 4);
        return 0;
    }
    StackDepth push_ebp(4);
    for (uint32_t i = 0; int32_t(i) < int32_t(count); i++) {
        const uint32_t from = at<uint32_t>(array, 0) + i * 16;  // read once an element
        for (uint32_t k = 0; k < 16; k += 4) at<uint32_t>(p, i * 16 + k) = at<uint32_t>(from, k);
    }
    if (at<uint32_t>(array, 0) != 0) {
        const uint32_t flag = title_global<uint32_t>(0x00909948);
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        title_global<uint32_t>(0x00909948) = 0;
        CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8), {{&X86Context::eax, at<uint32_t>(array, 0)},
                                                          {&X86Context::ecx, alloc},
                                                          {&X86Context::edx, at<uint32_t>(alloc, 0)},
                                                          {&X86Context::ebx, count}, {&X86Context::ebp, flag},
                                                          {&X86Context::esi, array}, {&X86Context::edi, p}},
                 {at<uint32_t>(array, 0)});
        title_global<uint32_t>(0x00909948) = flag;
        at<uint32_t>(array, 0) = 0;
        at<uint16_t>(array, 4) = 0;
        at<uint16_t>(array, 6) = 0;
    }
    at<uint32_t>(array, 0) = p;
    at<uint16_t>(array, 6) = uint16_t(count);
    at<uint16_t>(array, 4) = uint16_t(capacity);
    ctx.ecx = kernel::R32(entry - 4);
    return 1;
}

// an effect's (ecx) view depth, on the x87 stack: its position (+0x50) through the view matrix (0x90259c, rows
// +0x150 to +0x180, through 16-byte aligned locals), the third lane; eax the view's +0x180, ecx and edx its +0x188
// and +0x18c, xmm0 to xmm3 as the code leaves them
void FxEffect_ViewDepth(uint32_t effect) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t L = ((entry - 4) & ~15u) - 0x50;
    const uint32_t view = title_global<uint32_t>(0x0090259C);
    for (uint32_t i = 0; i < 16; i += 4) {
        kernel::W32(L + i, at<uint32_t>(effect, 0x50 + i));
        kernel::W32(L + 0x10 + i, at<uint32_t>(view, 0x150 + i));
        kernel::W32(L + 0x30 + i, at<uint32_t>(view, 0x160 + i));
        kernel::W32(L + 0x40 + i, at<uint32_t>(view, 0x170 + i));
        kernel::W32(L + 0x20 + i, at<uint32_t>(view, 0x180 + i));
    }
    auto lane = [&](uint32_t base, uint32_t i) { return std::bit_cast<float>(kernel::R32(L + base + i * 4)); };
    const float px = lane(0, 0), py = lane(0, 1), pz = lane(0, 2);
    X86Xmm sum, b, c;
    for (uint32_t i = 0; i < 4; i++) {
        float a = lane(0x10, i);
        a = a * px;
        float s = lane(0x20, i);
        s = s + a;
        float y = lane(0x30, i);
        y = y * py;
        float z = lane(0x40, i);
        z = z * pz;
        s = s + y;
        s = s + z;
        sum.f[i] = s;
        b.f[i] = y;
        c.f[i] = z;
    }
    for (uint32_t i = 0; i < 4; i++) kernel::W32(L + 0x40 + i * 4, sum.u[i]);
    ctx.xmm[0] = c;
    ctx.xmm[1] = sum;
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[2].f[i] = pz;
    ctx.xmm[3] = b;
    ctx.eax = view + 0x180;
    ctx.ecx = at<uint32_t>(view, 0x188);
    ctx.edx = at<uint32_t>(view, 0x18C);
    x87_push(ctx, double(sum.f[2]));
}

// the lights of a light set (cdecl `set`) that touch a sphere (x, y, z, radius) linked into the set's list (+0x20,
// the set itself ending it): the set's ring is walked through the link at index (int8)[0x8bb993]-1; a light of kind
// (+0x28) 1 is always linked, one of kind 0 (its point +0x2c: centre +0, radius +0x24) when its distance squared to
// the sphere's centre (through a 16-byte aligned local) is not above the sum of the radii squared. eax the set,
// xmm0 to xmm4 as the code leaves them
uint32_t FxLightSet_SelectObjectLights(uint32_t set, uint32_t sphere) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u, L = A - 0x10;
    StackDepth frame(entry - (A - 0x20));
    const int32_t link = int32_t(int8_t(title_global<uint8_t>(0x008BB993))) - 1;
    at<uint32_t>(set, 0x20) = set;
    uint32_t node = at<uint32_t>(set + uint32_t(link) * 4, 0);
    kernel::W32(L + 0, at<uint32_t>(sphere, 0));
    kernel::W32(L + 4, at<uint32_t>(sphere, 4));
    kernel::W32(L + 8, at<uint32_t>(sphere, 8));
    ctx.xmm[0].u[0] = at<uint32_t>(sphere, 8);
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    if (node == set) return set;
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[2].u[i] = kernel::R32(L + i * 4);
    while (node != set) {
        const uint32_t kind = at<uint32_t>(node, 0x28);
        bool keep = kind == 1;
        if (kind == 0) {
            const uint32_t light = at<uint32_t>(node, 0x2C);
            float r = at<float>(light, 0x24);
            r = r + at<float>(sphere, 0xC);
            X86Xmm d;
            for (uint32_t i = 0; i < 4; i++) {
                float v = at<float>(light, i * 4);
                v = v - ctx.xmm[2].f[i];
                d.f[i] = v;
            }
            for (uint32_t i = 0; i < 4; i++) {
                float v = d.f[i];
                v = v * v;
                d.f[i] = v;
            }
            for (uint32_t i = 0; i < 4; i++) ctx.xmm[3].f[i] = d.f[2];
            for (uint32_t i = 0; i < 4; i++) ctx.xmm[4].f[i] = d.f[1];
            float s = d.f[0];
            s = s + d.f[1];
            s = s + d.f[2];
            d.f[0] = s;
            for (uint32_t i = 0; i < 4; i++) kernel::W32(L + i * 4, d.u[i]);
            float r2 = r;
            r2 = r2 * r;
            ctx.xmm[1].f[0] = r;
            ctx.xmm[0].f[0] = r2;
            for (uint32_t i = 1; i < 4; i++) ctx.xmm[0].u[i] = ctx.xmm[1].u[i] = 0;
            keep = r2 >= s;
        }
        if (keep) {
            at<uint32_t>(node, 0x20) = at<uint32_t>(set, 0x20);
            at<uint32_t>(set, 0x20) = node;
        }
        node = at<uint32_t>(node + uint32_t(link) * 4, 0);
    }
    return set;
}

// the particle buffers set up for `quads` quads (0x909f34): two vertex buffers (12-byte objects of the allocator, +0
// cleared, at 0x909f20; 0x66850 with quads*96 bytes and 0x208; their data +0 at 0x909f18), and an index buffer (a
// 4-byte object, 0x909f28) of quads*12 bytes (0x7a3a0) filled from its start (0x7a400 with 0) with 0, 1, 2, 2, 1, 3
// for each quad, +4 a quad. ecx the index buffer, eax past the last index
uint32_t FxParticleBuffers_Init(uint32_t quads) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(12);  // ebx, esi, edi
    const uint32_t bytes = quads * 96;
    title_global<uint32_t>(0x00909F34) = quads;
    for (uint32_t i = 0; i < 8; i += 4) {
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        uint32_t obj = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4), {{&X86Context::eax, at<uint32_t>(alloc, 0)},
                                                                         {&X86Context::ecx, alloc},
                                                                         {&X86Context::ebx, bytes},
                                                                         {&X86Context::esi, i},
                                                                         {&X86Context::edi, quads}},
                                {0xC, 4});
        if (obj != 0) at<uint32_t>(obj, 0) = 0;
        title_global<uint32_t>(0x00909F20 + i) = obj;
        CallRegs(0x00066850, {{&X86Context::eax, obj}, {&X86Context::ecx, obj}, {&X86Context::ebx, bytes},
                              {&X86Context::esi, i}, {&X86Context::edi, quads}},
                 {bytes, 0x208});
        title_global<uint32_t>(0x00909F18 + i) = at<uint32_t>(title_global<uint32_t>(0x00909F20 + i), 0);
    }
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t ib = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4), {{&X86Context::eax, at<uint32_t>(alloc, 0)},
                                                                          {&X86Context::ecx, alloc},
                                                                          {&X86Context::ebx, bytes},
                                                                          {&X86Context::esi, 8},
                                                                          {&X86Context::edi, quads}},
                                 {4, 4});
    if (ib != 0) at<uint32_t>(ib, 0) = 0;
    const uint32_t size = quads * 12;
    title_global<uint32_t>(0x00909F28) = ib;
    CallRegs(0x0007A3A0, {{&X86Context::eax, ib}, {&X86Context::ecx, ib}, {&X86Context::ebx, bytes},
                          {&X86Context::esi, size}, {&X86Context::edi, quads}},
             {size});
    uint32_t p = CallRegs(0x0007A400, {{&X86Context::ecx, title_global<uint32_t>(0x00909F28)},
                                       {&X86Context::ebx, bytes}, {&X86Context::esi, size},
                                       {&X86Context::edi, quads}},
                          {0, size});
    uint32_t v = 0;
    for (int32_t n = int32_t(quads); n > 0; n--, v += 4) {
        static const uint16_t order[6] = {0, 1, 2, 2, 1, 3};
        for (uint32_t k = 0; k < 6; k++, p += 2) at<uint16_t>(p, 0) = uint16_t(v + order[k]);
        ctx.edx = v + 3;
    }
    ctx.ecx = title_global<uint32_t>(0x00909F28);
    return p;
}

// an effect file read from a stream (eax, ecx: set up in a local by 0x554b0, closed by 0x554e0) by FX_LoadEffectFile
// (with ebx and `name`); when that gives an effect, a slot is made for `name` (0x28eeb0, into a local) in the table
// of `owner` at +0x5c+ebx*4 (0x25150) and the effect stored in it. eax as the close leaves it
uint32_t FX_LoadEffectFromStream(uint32_t owner, uint32_t name) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t eax = ctx.eax, ecx = ctx.ecx, ebx = ctx.ebx;
    StackDepth frame(0x3C);  // 0x34 of locals, esi, edi
    const uint32_t stream = entry - 0x34, key = entry - 0x20;
    CallRegs(0x000554B0, {{&X86Context::ecx, stream}, {&X86Context::edi, name}}, {ecx, eax});
    const uint32_t effect = CallRegs(0x0023E6C0, {{&X86Context::eax, stream}, {&X86Context::edi, name}}, {name, ebx});
    uint32_t eax_left = 0;
    if (effect != 0) {
        CallRegs(0x0028EEB0, {{&X86Context::eax, name}, {&X86Context::esi, effect}, {&X86Context::edi, key}}, {});
        const uint32_t slot = CallRegs(0x00025150, {{&X86Context::eax, entry - 0x1C},
                                                     {&X86Context::ecx, kernel::R32(key)},
                                                     {&X86Context::edx, owner}, {&X86Context::esi, effect},
                                                     {&X86Context::edi, at<uint32_t>(owner + ebx * 4, 0x5C)}},
                                       {});
        at<uint32_t>(slot, 0) = effect;
        eax_left = slot;
    }
    return CallRegs(0x000554E0, {{&X86Context::eax, eax_left}, {&X86Context::ecx, stream}, {&X86Context::esi, effect}},
                    {});
}

// four-lane SSE steps, one float operation per lane and statement
static X86Xmm PsLoad(uint32_t address) {
    X86Xmm r;
    for (uint32_t i = 0; i < 4; i++) r.u[i] = kernel::R32(address + i * 4);
    return r;
}
static X86Xmm PsSplat(const X86Xmm& a, uint32_t lane) {
    X86Xmm r;
    for (uint32_t i = 0; i < 4; i++) r.u[i] = a.u[lane];
    return r;
}
static X86Xmm PsAdd(X86Xmm a, const X86Xmm& b) {
    for (uint32_t i = 0; i < 4; i++) {
        float v = a.f[i];
        v = v + b.f[i];
        a.f[i] = v;
    }
    return a;
}
static X86Xmm PsSub(X86Xmm a, const X86Xmm& b) {
    for (uint32_t i = 0; i < 4; i++) {
        float v = a.f[i];
        v = v - b.f[i];
        a.f[i] = v;
    }
    return a;
}
static X86Xmm PsMul(X86Xmm a, const X86Xmm& b) {
    for (uint32_t i = 0; i < 4; i++) {
        float v = a.f[i];
        v = v * b.f[i];
        a.f[i] = v;
    }
    return a;
}
static X86Xmm PsAndn(X86Xmm a, const X86Xmm& b) {
    for (uint32_t i = 0; i < 4; i++) a.u[i] = ~a.u[i] & b.u[i];
    return a;
}
static X86Xmm PsXor(X86Xmm a, const X86Xmm& b) {
    for (uint32_t i = 0; i < 4; i++) a.u[i] ^= b.u[i];
    return a;
}
static X86Xmm SsScalar(uint32_t bits) {
    X86Xmm r;
    r.u[0] = bits;
    r.u[1] = r.u[2] = r.u[3] = 0;
    return r;
}

// a point in a plane domain's frame (ecx: centre +0x10, axes +0x20 and +0x30) from two coordinates (lanes 0 and 1 of
// `uv`) into `out` with its fourth value kept; xmm0 to xmm2 as the code leaves them
static void FxDomain_PlanePoint(uint32_t domain, uint32_t out, const X86Xmm& uv, bool v_first) {
    X86Context& ctx = *t_ctx;
    const X86Xmm v = PsMul(PsLoad(domain + 0x30), PsSplat(uv, 1));
    const X86Xmm u = PsMul(PsLoad(domain + 0x20), PsSplat(uv, 0));
    X86Xmm p = PsAdd(PsLoad(domain + 0x10), u);
    p = PsAdd(p, v);
    const uint32_t keep = at<uint32_t>(out, 0xC);
    for (uint32_t i = 0; i < 4; i++) kernel::W32(out + i * 4, p.u[i]);
    at<uint32_t>(out, 0xC) = keep;
    ctx.xmm[0] = SsScalar(keep);
    ctx.xmm[v_first ? 1 : 0] = v;
    ctx.xmm[v_first ? 0 : 1] = u;
    ctx.xmm[0] = SsScalar(keep);
    ctx.xmm[2] = p;
    ctx.eax = out;
}

// a point on a circle domain (ecx: centre +0x10, axes +0x20 and +0x30, radius +0x1c): an angle from a random number
// (seed 0x909f6c as FxLineDomain_Generate; its float through a 16-byte aligned local, less 1, times 0x83edac) plus
// the lane offsets 0x7c9290, the sine series of the code (0x7c90c0 to 0x7c9260, 0x8bbc80) on all four lanes, times
// the radius, lanes 0 and 1 along the two axes from the centre; into `out` with its fourth value kept. eax `out`
void FxCircleDomain_Generate(uint32_t domain, uint32_t out) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t L = ((entry - 4) & ~15u) - 0x10;
    const uint32_t mul = title_global<uint32_t>(0x00909F6C) * 0x3E39B193u;
    const uint32_t seed = (0x3039u - mul) & 0x7FFFFFFFu;
    title_global<uint32_t>(0x00909F6C) = seed;
    const uint32_t bits = (seed >> 8) | 0x3F800000u;
    kernel::W32(L + 0xC, bits);
    float f = std::bit_cast<float>(bits);
    f = f - g(0x0083EB20);
    f = f * g(0x0083EDAC);
    X86Xmm x0 = SsScalar(std::bit_cast<uint32_t>(f));
    x0 = PsAdd(PsSplat(x0, 0), PsLoad(0x007C9290));
    const X86Xmm mask = PsLoad(0x007C90C0);
    X86Xmm x2 = PsAndn(mask, x0);
    X86Xmm x1 = PsXor(mask, x2);
    x1 = PsMul(x1, PsLoad(0x007C91F0));
    const X86Xmm magic = PsLoad(0x008BBC80);
    x2 = PsSub(x1, magic);
    x2 = PsAdd(x2, magic);
    x2 = PsSub(x2, x1);
    x2 = PsSub(x2, PsLoad(0x007C9200));
    X86Xmm x = PsAndn(mask, x2);
    x = PsSub(x, PsLoad(0x007C9210));
    const X86Xmm x_2 = PsMul(x, x);
    const X86Xmm x_4 = PsMul(x_2, x_2);
    X86Xmm x_3 = PsMul(x, x_2);
    X86Xmm x_5 = PsMul(x, x_4);
    X86Xmm s = PsMul(x_5, x_4);
    s = PsMul(s, PsLoad(0x007C9260));
    X86Xmm x_7 = PsMul(x_3, x_4);
    x_5 = PsMul(x_5, PsLoad(0x007C9240));
    x_7 = PsMul(x_7, PsLoad(0x007C9250));
    s = PsAdd(s, x_7);
    s = PsAdd(s, x_5);
    x_3 = PsMul(x_3, PsLoad(0x007C9230));
    x = PsMul(x, PsLoad(0x007C9220));
    s = PsAdd(s, x_3);
    s = PsAdd(s, x);
    const X86Xmm r = PsSplat(SsScalar(at<uint32_t>(domain, 0x1C)), 0);
    const X86Xmm uv = PsMul(s, r);
    ctx.xmm[3] = PsLoad(0x007C9240);
    ctx.xmm[4] = s;
    ctx.xmm[5] = PsLoad(0x007C9250);
    ctx.xmm[6] = x_7;
    FxDomain_PlanePoint(domain, out, uv, true);
    ctx.edx = mul;
}

// a point on a disc domain (ecx: centre +0x10, axes +0x20 and +0x30, radius +0x1c): up to 100 tries of two random
// numbers (seed 0x909f6c as FxLineDomain_Generate, stored once at the end) each giving a coordinate in [-r, r)
// (through a 16-byte aligned local starting as 0x7c9120), until one lies within the radius; along the two axes from
// the centre into `out` with its fourth value kept. eax `out`, edx the tries
void FxDiscDomain_Generate(uint32_t domain, uint32_t out) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u, V = A - 0x20, S = A - 0x10, W = A - 0x28, B = A - 0x24;
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(V + i, title_global<uint32_t>(0x007C9120 + i));
    kernel::W32(A - 0x30, ctx.esi);
    const float r = at<float>(domain, 0x1C);
    float lo = 0.0f;
    lo = lo - r;
    float w = r;
    w = w - lo;
    float r2 = r;
    r2 = r2 * r;
    kernel::W32(W, std::bit_cast<uint32_t>(w));
    const float one = g(0x0083EB20);
    uint32_t seed = title_global<uint32_t>(0x00909F6C);
    uint32_t tries = 0;
    X86Xmm vec, sq, x6, x7;
    for (;;) {
        const uint32_t s1 = (0x3039u - seed * 0x3E39B193u) & 0x7FFFFFFFu;
        const uint32_t s2 = (0x3039u - s1 * 0x3E39B193u) & 0x7FFFFFFFu;
        seed = s2;
        const uint32_t b1 = (s1 >> 8) | 0x3F800000u;
        kernel::W32(B, b1);
        float t = std::bit_cast<float>(b1);
        t = t - one;
        float x = r;
        x = x - lo;
        x = x * t;
        x = x + lo;
        kernel::W32(V, std::bit_cast<uint32_t>(x));
        const uint32_t b2 = (s2 >> 8) | 0x3F800000u;
        kernel::W32(B, b2);
        float t2 = std::bit_cast<float>(b2);
        t2 = t2 - one;
        float y = t2;
        y = y * std::bit_cast<float>(kernel::R32(W));
        y = y + lo;
        kernel::W32(V + 4, std::bit_cast<uint32_t>(y));
        vec = PsLoad(V);
        sq = PsMul(vec, vec);
        x6 = PsSplat(sq, 2);
        x7 = PsSplat(sq, 1);
        float d = sq.f[0];
        d = d + x7.f[0];
        d = d + x6.f[0];
        sq.f[0] = d;
        for (uint32_t i = 0; i < 4; i++) kernel::W32(S + i * 4, sq.u[i]);
        if (r2 >= d) break;
        if (++tries >= 100) break;
    }
    title_global<uint32_t>(0x00909F6C) = seed;
    ctx.xmm[3] = SsScalar(std::bit_cast<uint32_t>(one));
    ctx.xmm[4] = SsScalar(std::bit_cast<uint32_t>(r2));
    ctx.xmm[5] = SsScalar(std::bit_cast<uint32_t>(r));
    ctx.xmm[6] = x6;
    ctx.xmm[7] = x7;
    FxDomain_PlanePoint(domain, out, vec, false);
    ctx.edx = tries;
}

// a point in a sphere domain (ecx: centre +0x10, radius +0x1c): up to `tries` tries of three random numbers (seed
// 0x909f6c as FxLineDomain_Generate, stored once at the end), x and one of y, z in [-r, r), the other (lane `half`)
// in [0, r), through a 16-byte aligned local (its fourth value what the stack holds), until one is not outside the
// radius (cmpss: a NaN distance ends the tries too); the centre added, into `out` with its fourth value kept. eax
// `out`, esi the tries, ecx and edx the centre's fourth and second values
static void FxSphereVolume_Generate(uint32_t domain, uint32_t out, uint32_t half, uint32_t tries_max) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u, V = A - 0x20, S = A - 0x10, W = A - 0x28, B = A - 0x24;
    kernel::W32(A - 0x30, ctx.esi);
    const float r = at<float>(domain, 0x1C);
    const float one = g(0x0083EB20);
    float r2 = r;
    r2 = r2 * r;
    float lo = 0.0f;
    lo = lo - r;
    float w = r;
    w = w - lo;
    kernel::W32(W, std::bit_cast<uint32_t>(w));
    uint32_t seed = title_global<uint32_t>(0x00909F6C);
    uint32_t tries = 0;
    X86Xmm vec, x6, x7;
    for (;;) {
        const uint32_t s1 = (0x3039u - seed * 0x3E39B193u) & 0x7FFFFFFFu;
        const uint32_t s2 = (0x3039u - s1 * 0x3E39B193u) & 0x7FFFFFFFu;
        const uint32_t s3 = (0x3039u - s2 * 0x3E39B193u) & 0x7FFFFFFFu;
        seed = s3;
        const uint32_t b1 = (s1 >> 8) | 0x3F800000u, b2 = (s2 >> 8) | 0x3F800000u, b3 = (s3 >> 8) | 0x3F800000u;
        kernel::W32(B, b1);
        float t1 = std::bit_cast<float>(kernel::R32(B));
        t1 = t1 - one;
        float x = r;
        x = x - lo;
        x = x * t1;
        x = x + lo;
        kernel::W32(V, std::bit_cast<uint32_t>(x));
        const uint32_t bits[2] = {b2, b3};
        float c[2];
        for (uint32_t k = 0; k < 2; k++) {
            float t = std::bit_cast<float>(bits[k]);
            t = t - one;
            if (k + 1 == half) {
                t = t * r;
            } else {
                t = t * std::bit_cast<float>(kernel::R32(W));
                t = t + lo;
            }
            c[k] = t;
        }
        kernel::W32(B, b3);
        kernel::W32(V + 4, std::bit_cast<uint32_t>(c[0]));
        kernel::W32(V + 8, std::bit_cast<uint32_t>(c[1]));
        vec = PsLoad(V);
        X86Xmm sq = PsMul(vec, vec);
        x6 = PsSplat(sq, 2);
        x7 = PsSplat(sq, 1);
        float d = sq.f[0];
        d = d + x7.f[0];
        d = d + x6.f[0];
        sq.f[0] = d;
        x6 = PsSplat(SsScalar(std::bit_cast<uint32_t>(r2)), 0);
        x6.u[0] = r2 <= d ? 0xFFFFFFFFu : 0;
        for (uint32_t i = 0; i < 4; i++) kernel::W32(S + i * 4, sq.u[i]);
        kernel::W32(S, x6.u[0]);
        if (!(r2 <= d)) break;
        if (++tries >= tries_max) break;
    }
    title_global<uint32_t>(0x00909F6C) = seed;
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(V + i, at<uint32_t>(domain, 0x10 + i));
    const X86Xmm p = PsAdd(vec, PsLoad(V));
    const uint32_t keep = at<uint32_t>(out, 0xC);
    for (uint32_t i = 0; i < 4; i++) kernel::W32(out + i * 4, p.u[i]);
    at<uint32_t>(out, 0xC) = keep;
    ctx.xmm[0] = SsScalar(keep);
    ctx.xmm[1] = SsScalar(std::bit_cast<uint32_t>(r));
    ctx.xmm[2] = SsScalar(std::bit_cast<uint32_t>(one));
    ctx.xmm[3] = p;
    ctx.xmm[4] = PsSplat(SsScalar(std::bit_cast<uint32_t>(r2)), 0);
    ctx.xmm[5] = SsScalar(std::bit_cast<uint32_t>(lo));
    ctx.xmm[6] = x6;
    ctx.xmm[7] = x7;
    ctx.eax = out;
    ctx.ecx = at<uint32_t>(domain, 0x1C);
    ctx.edx = at<uint32_t>(domain, 0x14);
}

void FxSphereDomain_Generate(uint32_t domain, uint32_t out) { FxSphereVolume_Generate(domain, out, 2, 30); }
void FxZHemisphereDomain_Generate(uint32_t domain, uint32_t out) { FxSphereVolume_Generate(domain, out, 2, 100); }
void FxYHemisphereDomain_Generate(uint32_t domain, uint32_t out) { FxSphereVolume_Generate(domain, out, 1, 100); }

// a 16-byte item (`item`) pushed on an array of them (ecx: data +0, capacity word +4, count word +6); a full array
// first moved to a new block (0x29a40 with the new capacity, the count +4 above 3 or +1, and the count +1; the
// items copied, a stack counter running down; the old block given back with the allocator's flag 0x909948 off
// around it). 1, or 0 when out of memory
uint32_t FxArray16_Push(uint32_t array, uint32_t item) {
    const uint32_t entry = t_ctx->esp;
    StackDepth frame(0xC);  // 8 of locals, esi
    const int16_t count16 = at<int16_t>(array, 6);
    if (count16 < at<int16_t>(array, 4)) {
        const uint32_t d = at<uint32_t>(array, 0) + uint32_t(int32_t(count16)) * 16;
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(d, i) = at<uint32_t>(item, i);
        at<uint16_t>(array, 6) = uint16_t(at<uint16_t>(array, 6) + 1);
        return 1;
    }
    StackDepth push_ebx(4);
    const int32_t count = count16;
    const uint32_t cap = count > 3 ? uint32_t(count + 4) : uint32_t(count + 1);
    kernel::W32(entry - 8, cap);
    StackDepth push_edi(4);
    const uint32_t data = CallRegs(0x00029A40, {{&X86Context::eax, cap}, {&X86Context::ecx, array},
                                                {&X86Context::edx, uint32_t(count + 1)},
                                                {&X86Context::ebx, uint32_t(count)}, {&X86Context::esi, array}},
                                   {cap, uint32_t(count + 1)});
    if (data == 0) return 0;
    StackDepth push_ebp(4);
    if (count > 0) {
        kernel::W32(entry - 4, uint32_t(count));
        for (uint32_t off = 0; kernel::R32(entry - 4) != 0; off += 16) {
            const uint32_t s = at<uint32_t>(array, 0) + off;
            for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(off + data, i) = at<uint32_t>(s, i);
            kernel::W32(entry - 4, kernel::R32(entry - 4) - 1);
        }
    }
    if (at<uint32_t>(array, 0) != 0) {
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        const uint32_t flag = title_global<uint32_t>(0x00909948);
        title_global<uint32_t>(0x00909948) = 0;
        CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8), {{&X86Context::eax, at<uint32_t>(array, 0)},
                                                          {&X86Context::ecx, alloc},
                                                          {&X86Context::edx, at<uint32_t>(alloc, 0)},
                                                          {&X86Context::ebx, uint32_t(count)},
                                                          {&X86Context::ebp, flag}, {&X86Context::esi, array},
                                                          {&X86Context::edi, data}},
                 {at<uint32_t>(array, 0)});
        title_global<uint32_t>(0x00909948) = flag;
        at<uint32_t>(array, 0) = 0;
        at<uint16_t>(array, 4) = 0;
        at<uint16_t>(array, 6) = 0;
    }
    at<uint16_t>(array, 6) = uint16_t(count);
    at<uint32_t>(array, 0) = data;
    at<uint16_t>(array, 4) = uint16_t(kernel::R32(entry - 8));
    const uint32_t d = uint32_t(int32_t(int16_t(count))) * 16 + data;
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(d, i) = at<uint32_t>(item, i);
    at<uint16_t>(array, 6) = uint16_t(at<uint16_t>(array, 6) + 1);
    return 1;
}

// the inverse of a rigid 4x4 matrix (`m`: three axis rows, then the origin) into `out`: the 3x3 part transposed (by
// shufps, the fourth lanes of each new row repeating its third), and the new origin the transposed rows times the
// origin's x, y, z summed (z, y and x products; x + y, then + z), its signs flipped (0x7c8700), all through 16-byte
// aligned locals. eax `out`, xmm0 the unflipped origin
void FxMatrix_RigidInverse(uint32_t out, uint32_t m) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u, E = A - 0xB0;
    kernel::W32(E + 4, ctx.esi);
    kernel::W32(E, ctx.edi);
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(E + 0x30 + i, at<uint32_t>(m, i));
    const X86Xmm r0 = PsLoad(E + 0x30);
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(E + 0x20 + i, at<uint32_t>(m, 0x10 + i));
    const X86Xmm r1 = PsLoad(E + 0x20);
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(E + 0x10 + i, at<uint32_t>(m, 0x20 + i));
    const X86Xmm r2 = PsLoad(E + 0x10);
    X86Xmm cx, cy, cz;
    cx.u[0] = r0.u[0], cx.u[1] = r1.u[0], cx.u[2] = r2.u[0], cx.u[3] = r2.u[0];
    cy.u[0] = r0.u[1], cy.u[1] = r1.u[1], cy.u[2] = r2.u[1], cy.u[3] = r2.u[1];
    cz.u[0] = r0.u[2], cz.u[1] = r1.u[2], cz.u[2] = r2.u[2], cz.u[3] = r2.u[2];
    for (uint32_t i = 0; i < 4; i++) {
        kernel::W32(E + 0x10 + i * 4, cx.u[i]);
        kernel::W32(E + 0x40 + i * 4, cx.u[i]);
    }
    for (uint32_t i = 0; i < 4; i++) {
        kernel::W32(E + 0x30 + i * 4, cy.u[i]);
        kernel::W32(E + 0x50 + i * 4, cy.u[i]);
    }
    for (uint32_t i = 0; i < 4; i++) {
        kernel::W32(E + 0x20 + i * 4, cz.u[i]);
        kernel::W32(E + 0x60 + i * 4, cz.u[i]);
    }
    for (uint32_t i = 0; i < 0x30; i += 4) kernel::W32(E + 0x70 + i, kernel::R32(E + 0x40 + i));
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(E + 0x10 + i, at<uint32_t>(m, 0x30 + i));
    const X86Xmm t = PsLoad(E + 0x10);
    const X86Xmm z = PsMul(PsLoad(E + 0x90), PsSplat(t, 2));
    const X86Xmm y = PsMul(PsLoad(E + 0x80), PsSplat(t, 1));
    X86Xmm s = PsMul(PsLoad(E + 0x70), PsSplat(t, 0));
    s = PsAdd(s, y);
    s = PsAdd(s, z);
    const X86Xmm neg = PsXor(PsLoad(0x007C8700), s);
    for (uint32_t i = 0; i < 4; i++) kernel::W32(E + 0xA0 + i * 4, neg.u[i]);
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(out, i) = kernel::R32(E + 0x70 + i);
    ctx.xmm[0] = s;
    ctx.xmm[1] = neg;
    ctx.xmm[2] = z;
    ctx.xmm[3] = y;
    ctx.xmm[4] = cx;
    ctx.eax = out;
    ctx.ecx = 0;
    ctx.edx = at<uint32_t>(m, 0x38);
}

// a pool's (ecx: slots +0, used +4, +8, lowest +0xc, highest +0x10, slot size +0x14, slot list +0x1c) statistics
// into `stats` (0x48 bytes, cleared first; nothing more for a pool without slots): the counts and their percentages
// of the slots, the bytes used and in all, and the bytes wasted by the used slots (each 8-byte slot entry flagged 1
// in its fourth byte: the slot size less its 24-bit size; the argument slot counting down) and their percentages.
// eax the last percentage
uint32_t FxPool_GetStats(uint32_t pool, uint32_t stats) {
    const uint32_t entry = t_ctx->esp;
    StackDepth pushes(12);  // ebx, esi, edi
    for (uint32_t i = 0; i < 0x48; i += 4) at<uint32_t>(stats, i) = 0;
    const int32_t n = int32_t(at<uint32_t>(pool, 0));
    if (n == 0) return 0;
    StackDepth push_ebp(4);
    at<uint32_t>(stats, 0) = uint32_t(n);
    const int32_t used = int32_t(at<uint32_t>(pool, 4));
    at<uint32_t>(stats, 4) = uint32_t(used);
    at<uint32_t>(stats, 0x2C) = uint32_t(int32_t(uint32_t(used) * 100u) / n);
    const int32_t left = int32_t(at<uint32_t>(pool, 0) - at<uint32_t>(pool, 4));
    at<uint32_t>(stats, 8) = uint32_t(left);
    at<uint32_t>(stats, 0x30) = uint32_t(int32_t(uint32_t(left) * 100u) / n);
    const int32_t third = int32_t(at<uint32_t>(pool, 8));
    at<uint32_t>(stats, 0xC) = uint32_t(third);
    at<uint32_t>(stats, 0x34) = uint32_t(int32_t(uint32_t(third) * 100u) / n);
    at<uint32_t>(stats, 0x10) = at<uint32_t>(pool, 0x14);
    const uint32_t lowest = at<uint32_t>(pool, 0xC);
    at<uint32_t>(stats, 0x14) = lowest == 0x7FFFFFFFu ? 0 : lowest;
    const uint32_t highest = at<uint32_t>(pool, 0x10);
    at<uint32_t>(stats, 0x18) = highest == 0xFFFFFFFFu ? 0 : highest;
    const int32_t bytes_used = int32_t(at<uint32_t>(pool, 0x14) * at<uint32_t>(pool, 4));
    at<uint32_t>(stats, 0x20) = uint32_t(bytes_used);
    const int32_t bytes = int32_t(at<uint32_t>(pool, 0x14) * at<uint32_t>(pool, 0));
    const int32_t q = int32_t(uint32_t(bytes_used) * 100u) / bytes;
    at<uint32_t>(stats, 0x1C) = uint32_t(bytes);
    at<uint32_t>(stats, 0x38) = uint32_t(q);
    const int32_t q2 = int32_t(at<uint32_t>(stats, 0x24) * 100u) / bytes;
    at<uint32_t>(stats, 0x24) = uint32_t(bytes - bytes_used);
    at<uint32_t>(stats, 0x3C) = uint32_t(q2);
    uint32_t waste = 0;
    const int32_t count = int32_t(at<uint32_t>(pool, 0));
    if (count > 0) {
        uint32_t e = at<uint32_t>(pool, 0x1C) + 4;
        kernel::W32(entry + 4, uint32_t(count));
        for (;;) {
            if (at<uint8_t>(e, 3) == 1) waste += at<uint32_t>(pool, 0x14) - uint32_t(int32_t(at<uint32_t>(e, 0) << 8) >> 8);
            e += 8;
            const uint32_t c = kernel::R32(entry + 4) - 1;
            kernel::W32(entry + 4, c);
            if (c == 0) break;
        }
    }
    at<uint32_t>(stats, 0x28) = waste;
    if (bytes_used != 0) at<uint32_t>(stats, 0x40) = uint32_t(int32_t(waste * 100u) / bytes_used);
    else at<uint32_t>(stats, 0x40) = 0;
    const uint32_t last = uint32_t(int32_t(waste * 100u) / int32_t(at<uint32_t>(stats, 0x1C)));
    at<uint32_t>(stats, 0x44) = last;
    return last;
}

// a node's (`node`) object lights: the light set's (`set`) lights touching the sphere (x, y, z, radius) selected
// (FxLightSet_SelectObjectLights), and for each of the first four in its list (+0x20, ending at the set or 0) a light
// made for the sphere's centre (0x70120, the centre through a 16-byte aligned local) and its direction (0x9e0c0 with
// `axis`) put in `out` with its signs flipped (0x7c6bf0), the light's colour (+0x10, +0x14, +0x18) in the columns of
// `lights` (+0, +0x10, +0x20 at the light's index); the slots left zeroed, and the set's ambient (+0x60) to
// `lights` +0x30. eax the ambient's third value
uint32_t FxNode_ComputeObjectLights(uint32_t out, uint32_t lights, uint32_t axis, uint32_t set, uint32_t sphere) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, saved_ebp = ctx.ebp;
    kernel::W32(entry - 4, saved_ebp);
    const uint32_t A = (entry - 4) & ~15u, E = A - 0x60, V = E + 0x20;
    kernel::W32(A - 0x58, ctx.ebx);
    kernel::W32(A - 0x5C, ctx.esi);
    kernel::W32(A - 0x60, ctx.edi);
    ctx.ebp = entry - 4;
    ctx.esp = E;
    CallRegs(0x0009D840, {{&X86Context::esi, sphere}, {&X86Context::edi, set}}, {set, sphere});
    kernel::W32(V, at<uint32_t>(sphere, 0));
    kernel::W32(V + 4, at<uint32_t>(sphere, 4));
    kernel::W32(V + 8, at<uint32_t>(sphere, 8));
    uint32_t node = at<uint32_t>(set, 0x20);
    kernel::W32(E + 0x18, node);
    uint32_t n = 0;
    if (node != 0) {
        kernel::W32(E + 0x1C, out);
        uint32_t column = lights + 0x20;
        uint32_t esi = sphere;
        while (node != set) {
            const uint32_t light = CallRegs(0x00070120, {{&X86Context::eax, E + 0x40}, {&X86Context::edx, V},
                                                         {&X86Context::ebx, n}, {&X86Context::esi, esi},
                                                         {&X86Context::edi, column}},
                                            {E + 0x40, node, V});
            esi = light;
            const uint32_t dir = CallRegs(0x0009E0C0, {{&X86Context::eax, light}, {&X86Context::ecx, axis}, {&X86Context::edx, E + 0x30},
                                                       {&X86Context::ebx, n}, {&X86Context::esi, light},
                                                       {&X86Context::edi, column}},
                                          {E + 0x30, axis, light});
            const X86Xmm d = PsLoad(dir);
            const X86Xmm flipped = PsXor(PsLoad(0x007C6BF0), d);
            const uint32_t o = kernel::R32(E + 0x1C);
            for (uint32_t i = 0; i < 4; i++) kernel::W32(o + i * 4, flipped.u[i]);
            ctx.xmm[0] = d;
            ctx.xmm[1] = flipped;
            at<uint32_t>(column, uint32_t(-0x20)) = at<uint32_t>(light, 0x10);
            at<uint32_t>(column, uint32_t(-0x10)) = at<uint32_t>(light, 0x14);
            at<uint32_t>(column, 0) = at<uint32_t>(light, 0x18);
            n++;
            column += 4;
            kernel::W32(E + 0x1C, o + 16);
            if (n == 4) break;
            node = at<uint32_t>(kernel::R32(E + 0x18), 0x20);
            kernel::W32(E + 0x18, node);
            if (node == 0) break;
        }
    }
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(V + i, 0);
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
    if (int32_t(n) < 4) {
        for (uint32_t k = n; k < 4; k++) {
            for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out + k * 16, i) = kernel::R32(V + i);
            at<uint32_t>(lights, k * 4) = 0;
            at<uint32_t>(lights, 0x10 + k * 4) = 0;
            at<uint32_t>(lights, 0x20 + k * 4) = 0;
        }
        ctx.xmm[1] = SsScalar(0);
        ctx.xmm[2] = SsScalar(0);
    }
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(lights, 0x30 + i) = at<uint32_t>(set, 0x60 + i);
    ctx.esp = entry;
    ctx.ebp = saved_ebp;
    return at<uint32_t>(set, 0x68);
}

// a draw node (`node`) set up for an op (ecx): its texture (+0x70 `a`, +0x74 `b`, +0x78 `c`'s +4; all 0 unless all
// three are set), its sphere (+0x50 from `sphere`), its matrix (+0x10, from `matrix` or the identity 0x1c140), its
// colour (+0x60: the op's +0x20, times 0x9e420 of `scale` for an op of kind (+0x34) 3), and its flags (+0x7c) given 2
// for an op flagged 0x800 (+4), 1 when the op's table +0x10 says so, 8 for an op not of kind 1 or 2 whose sphere's
// far edge (radius plus the view depth, 0x9cf00, stored as a float in a local) lies beyond the scene's limit
// (0x90259c +0x388). The depth is left on the x87 stack; eax the flags
uint32_t FxOp_SetupNode(uint32_t op, uint32_t node, uint32_t a, uint32_t b, uint32_t c, uint32_t sphere,
                        uint32_t matrix, uint32_t scale) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, saved_ebp = ctx.ebp;
    kernel::W32(entry - 4, saved_ebp);
    const uint32_t A = (entry - 4) & ~15u, E = A - 0x30;
    kernel::W32(A - 0x28, ctx.ebx);
    kernel::W32(A - 0x2C, ctx.esi);
    kernel::W32(A - 0x30, ctx.edi);
    ctx.ebp = entry - 4;
    ctx.esp = E;
    const uint32_t c4 = at<uint32_t>(c, 4);
    kernel::W32(E + 0x18, op);
    if (b != 0 && a != 0 && c4 != 0) {
        at<uint32_t>(node, 0x74) = b;
        at<uint32_t>(node, 0x70) = a;
        at<uint32_t>(node, 0x78) = c4;
    } else {
        at<uint32_t>(node, 0x74) = 0;
        at<uint32_t>(node, 0x70) = 0;
        at<uint32_t>(node, 0x78) = 0;
    }
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(node, 0x50 + i) = at<uint32_t>(sphere, i);
    uint32_t esi = matrix, edi = 0;
    if (matrix != 0) {
        for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(node, 0x10 + i) = at<uint32_t>(matrix, i);
        esi = matrix + 0x40;
        edi = node + 0x50;
    } else {
        CallRegs(0x0001C140, {{&X86Context::eax, at<uint32_t>(sphere, 0xC)}, {&X86Context::ecx, node + 0x10},
                              {&X86Context::edx, op}, {&X86Context::ebx, node}, {&X86Context::esi, 0},
                              {&X86Context::edi, 0}},
                 {node + 0x10});
    }
    if (scale != 0 && at<uint32_t>(op, 0x34) == 3) {
        const uint32_t r = CallRegs(0x0009E420, {{&X86Context::eax, scale}, {&X86Context::edx, E + 0x20},
                                                 {&X86Context::ebx, node}, {&X86Context::esi, esi},
                                                 {&X86Context::edi, edi}},
                                    {E + 0x20, scale});
        const X86Xmm colour = PsLoad(op + 0x20);
        const X86Xmm v = PsMul(PsLoad(r), colour);
        for (uint32_t i = 0; i < 4; i++) kernel::W32(E + 0x20 + i * 4, v.u[i]);
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(node, 0x60 + i) = kernel::R32(E + 0x20 + i);
        ctx.xmm[0] = colour;
        ctx.xmm[1] = v;
    } else {
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(node, 0x60 + i) = at<uint32_t>(op, 0x20 + i);
    }
    uint32_t flags = 0;
    if (at<uint32_t>(op, 4) & 0x800) {
        flags = 2;
    } else {
        const uint32_t table = at<uint32_t>(op, 0);
        if (CallRegs(at<uint32_t>(table, 0x10), {{&X86Context::eax, table}, {&X86Context::ecx, op},
                                                 {&X86Context::edx, op}, {&X86Context::ebx, node},
                                                 {&X86Context::esi, 0}, {&X86Context::edi, edi}},
                     {}) != 0)
            flags = 1;
    }
    CallRegs(0x0009CF00, {{&X86Context::ecx, node}, {&X86Context::ebx, node}, {&X86Context::esi, flags},
                          {&X86Context::edi, edi}},
             {});
    const float depth = float(X87_ST(0));
    kernel::W32(E + 0x1C, std::bit_cast<uint32_t>(depth));
    const int32_t kind = int32_t(at<uint32_t>(op, 0x34));
    if (kind <= 0 || kind > 2) {
        float far = at<float>(sphere, 0xC);
        far = far + std::bit_cast<float>(kernel::R32(E + 0x1C));
        ctx.xmm[0] = SsScalar(std::bit_cast<uint32_t>(far));
        if (far > at<float>(title_global<uint32_t>(0x0090259C), 0x388)) flags |= 8;
    }
    const uint32_t r = at<uint32_t>(node, 0x7C) | flags;
    at<uint32_t>(node, 0x7C) = r;
    ctx.esp = entry;
    ctx.ebp = saved_ebp;
    return r;
}

// the 0x31 and 0x1d5 ops' AddToList: when the sphere (copied to a 16-byte aligned local) is in view (0x29200), a node
// (0x90 bytes from the frame's buffer 0x9025a8, aligned 16; table `table`, +0x7c 0, +0x80 the op) given its texture
// (0x9cc50 with `a1`, `a0` and `a2`'s +4), sphere (+0x50), matrix (+0x10, or the identity 0x1c140), its flags as
// FxOp_SetupNode does (8 when the sphere's far edge, the view depth 0x9cf00 plus the radius on the x87 stack, lies
// beyond the scene's limit), and put at the head of a scene list (0x90259c `list`, its count `list`+8). The 0x31 op
// (`own_depth`) needs a buffer (+0xc), keeps `a5` (or 0x902e40) at +0x84 and the depth (a float, also in a local) at
// +8; the 0x1d5 op gets the colour (+0x60) of FxOp_SetupNode from its +0x10, times 0x9e420 of `a5` for an op of kind
// (+0x24) 3, and -1 at +8. 1; 0 out of view, 2 without a buffer or node
static uint32_t FxOp_AddToSceneList(uint32_t op, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t sphere,
                                    uint32_t matrix, uint32_t a5, uint32_t table, uint32_t list, bool own_depth) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, saved_ebp = ctx.ebp;
    kernel::W32(entry - 4, saved_ebp);
    const uint32_t A = (entry - 4) & ~15u, E = A - 0x20, L = A - 0x10;
    kernel::W32(A - 0x18, ctx.ebx);
    kernel::W32(A - 0x1C, ctx.esi);
    kernel::W32(A - 0x20, ctx.edi);
    ctx.ebp = entry - 4;
    ctx.esp = E;
    auto leave = [&](uint32_t r) {
        ctx.esp = entry;
        ctx.ebp = saved_ebp;
        return r;
    };
    if (own_depth) {
        kernel::W32(E + 0xC, op);
        if (at<uint32_t>(op, 0xC) == 0) return leave(2);
    }
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(L + i, at<uint32_t>(sphere, i));
    if (!own_depth) kernel::W32(E + 0xC, op);
    const uint32_t radius = at<uint32_t>(sphere, 0xC);
    const uint32_t seen = CallRegs(0x00029200, {{&X86Context::eax, radius}, {&X86Context::ecx, L},
                                                {&X86Context::edx, radius}, {&X86Context::esi, sphere},
                                                {&X86Context::edi, op}},
                                   {L, radius});
    if ((seen & 0xFF) == 0) return leave(0);
    const uint32_t node = (title_global<uint32_t>(0x009025A8) + 0xF) & ~0xFu;
    title_global<uint32_t>(0x009025A8) = node + 0x90;
    if (node == 0) return leave(2);
    at<uint32_t>(node, 0x7C) = 0;
    at<uint32_t>(node, 0) = table;
    at<uint32_t>(node, 0x80) = op;
    CallRegs(0x0009CC50, {{&X86Context::eax, a1}, {&X86Context::ecx, node}, {&X86Context::edx, a0},
                          {&X86Context::ebx, node}, {&X86Context::esi, sphere}, {&X86Context::edi, op}},
             {a1, a0, at<uint32_t>(a2, 4)});
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(node, 0x50 + i) = at<uint32_t>(sphere, i);
    uint32_t esi = 0;
    if (matrix != 0) {
        for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(node, 0x10 + i) = at<uint32_t>(matrix, i);
        esi = matrix + 0x40;
    } else {
        CallRegs(0x0001C140, {{&X86Context::eax, at<uint32_t>(sphere, 0xC)}, {&X86Context::ecx, node + 0x10},
                              {&X86Context::edx, at<uint32_t>(sphere, 8)}, {&X86Context::ebx, node},
                              {&X86Context::esi, 0}, {&X86Context::edi, op}},
                 {node + 0x10});
    }
    if (own_depth) {
        at<uint32_t>(node, 0x84) = a5 != 0 ? a5 : title_global<uint32_t>(0x00902E40);
    } else if (a5 != 0 && at<uint32_t>(op, 0x24) == 3) {
        const uint32_t r = CallRegs(0x0009E420, {{&X86Context::eax, a5}, {&X86Context::edx, L},
                                                 {&X86Context::ebx, node}, {&X86Context::esi, esi},
                                                 {&X86Context::edi, op}},
                                    {L, a5});
        const X86Xmm colour = PsLoad(op + 0x10);
        const X86Xmm v = PsMul(PsLoad(r), colour);
        for (uint32_t i = 0; i < 4; i++) kernel::W32(L + i * 4, v.u[i]);
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(node, 0x60 + i) = kernel::R32(L + i);
        ctx.xmm[0] = colour;
        ctx.xmm[1] = v;
    } else {
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(node, 0x60 + i) = at<uint32_t>(op, 0x10 + i);
    }
    uint32_t flags = 0;
    if (at<uint32_t>(op, 4) & 0x800) {
        flags = 2;
    } else {
        const uint32_t t = at<uint32_t>(op, 0);
        if (CallRegs(at<uint32_t>(t, 0x10), {{&X86Context::eax, at<uint32_t>(op, 4)}, {&X86Context::ecx, op},
                                             {&X86Context::edx, t}, {&X86Context::ebx, node}, {&X86Context::esi, 0},
                                             {&X86Context::edi, op}},
                     {}) != 0)
            flags = 1;
    }
    CallRegs(0x0009CF00, {{&X86Context::ecx, node}, {&X86Context::ebx, node}, {&X86Context::esi, flags},
                          {&X86Context::edi, op}},
             {});
    const float depth = float(X87_ST(0));
    if (own_depth) kernel::W32(E + 0xC, std::bit_cast<uint32_t>(depth));
    X87_ST(0) = X87(X87_ST(0) + double(at<float>(sphere, 0xC)));
    const double far = X87_ST(0);
    const double limit = double(at<float>(title_global<uint32_t>(0x0090259C), 0x388));
    x87_pop(ctx);
    if (far > limit) flags |= 8;
    if (own_depth) {
        ctx.xmm[0] = SsScalar(std::bit_cast<uint32_t>(depth));
        at<float>(node, 8) = depth;
    } else {
        at<uint32_t>(node, 8) = 0xFFFFFFFF;
    }
    at<uint32_t>(node, 0x7C) = at<uint32_t>(node, 0x7C) | flags;
    const uint32_t scene = title_global<uint32_t>(0x0090259C);
    at<uint32_t>(node, 4) = at<uint32_t>(scene, list);
    at<uint32_t>(title_global<uint32_t>(0x0090259C), list) = node;
    const uint32_t s2 = title_global<uint32_t>(0x0090259C);
    at<uint32_t>(s2, list + 8) = at<uint32_t>(s2, list + 8) + 1;
    return leave(1);
}

uint32_t FxOp31_AddToList(uint32_t op, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t sphere, uint32_t matrix,
                          uint32_t a5) {
    return FxOp_AddToSceneList(op, a0, a1, a2, sphere, matrix, a5, 0x007C6740, 0x308, true);
}

uint32_t FxOp1d5_AddToList(uint32_t op, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t sphere, uint32_t matrix,
                           uint32_t a5) {
    return FxOp_AddToSceneList(op, a0, a1, a2, sphere, matrix, a5, 0x007C70BC, 0x304, false);
}

static X86Xmm PsShuffle(const X86Xmm& a, uint32_t i0, uint32_t i1, uint32_t i2, uint32_t i3) {
    X86Xmm r;
    r.u[0] = a.u[i0], r.u[1] = a.u[i1], r.u[2] = a.u[i2], r.u[3] = a.u[i3];
    return r;
}

// the billboard axes from the view direction (0x90259c +0x260): `forward` that direction, `right` its x and y swapped
// and signed (0x7c6de0) made unit length, scaled by 0x909984, `up` their cross product made unit length (unit
// lengths by rsqrtss and one Newton step, 0x7c6bf0, 0x7c6c30, 0x7c6c40; 0x7c6c70 for a zero length), all through
// 16-byte aligned locals. eax and edx the up axis' fourth and third values, xmm0 to xmm7 as the code leaves them
uint32_t FxCamera_BillboardAxes(uint32_t forward, uint32_t right, uint32_t up) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u, V = A - 0x20, T = A - 0x10;
    kernel::W32(A - 0x28, ctx.ebx);
    kernel::W32(A - 0x2C, ctx.esi);
    kernel::W32(A - 0x30, ctx.edi);
    const uint32_t dir = title_global<uint32_t>(0x0090259C) + 0x260;
    uint32_t d[4];
    for (uint32_t i = 0; i < 4; i++) d[i] = at<uint32_t>(dir, i * 4);
    X86Xmm x0 = PsLoad(0x007C6DE0), x6 = SsScalar(0), x5 = PsLoad(0x007C6C30), x7 = ctx.xmm[7];
    for (uint32_t i = 0; i < 4; i++) kernel::W32(V + i * 4, d[i]);
    X86Xmm x2 = PsLoad(V);
    X86Xmm x1 = PsMul(PsShuffle(x2, 1, 0, 2, 3), x0);
    x0 = PsMul(x1, x1);
    X86Xmm x3 = PsSplat(x0, 2), x4 = PsSplat(x0, 1);
    float s = x0.f[0];
    s = s + x4.f[0];
    x4 = PsLoad(0x007C6BF0);
    s = s + x3.f[0];
    x0.f[0] = s;
    for (uint32_t i = 0; i < 4; i++) kernel::W32(T + i * 4, x0.u[i]);
    x3 = SsScalar(kernel::R32(T));
    uint32_t src = 0x007C6C70;
    if (!(x3.f[0] == 0.0f)) {
        x3 = PsAndn(x4, x0);
        for (uint32_t i = 0; i < 4; i++) kernel::W32(T + i * 4, x3.u[i]);
        float root = std::sqrt(x3.f[0]);
        float rs = 1.0f / root;
        x0.f[0] = rs;
        kernel::W32(T, x0.u[0]);
        x0 = PsLoad(T);
        x7 = x0;
        float e = x7.f[0];
        e = e * x0.f[0];
        e = e * x3.f[0];
        x7.f[0] = e;
        x3 = x5;
        float n = x3.f[0];
        n = n - e;
        n = n * x0.f[0];
        n = n * g(0x007C6C40);
        x3.f[0] = n;
        for (uint32_t i = 0; i < 4; i++) kernel::W32(T + i * 4, x3.u[i]);
        src = T;
    }
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(V + i, kernel::R32(src + i));
    x0 = PsLoad(V);
    x3 = PsSplat(x0, 0);
    x1 = PsMul(x1, x3);
    x3 = PsShuffle(x2, 1, 2, 0, 3);
    x0 = PsMul(PsShuffle(x1, 1, 2, 0, 3), x2);
    x2 = PsMul(x1, x3);
    x2 = PsSub(x2, x0);
    x2 = PsShuffle(x2, 1, 2, 0, 3);
    x0 = PsMul(x2, x2);
    x3 = PsSplat(x0, 2);
    x7 = PsSplat(x0, 1);
    s = x0.f[0];
    s = s + x7.f[0];
    s = s + x3.f[0];
    x0.f[0] = s;
    for (uint32_t i = 0; i < 4; i++) kernel::W32(T + i * 4, x0.u[i]);
    x3 = SsScalar(kernel::R32(T));
    src = 0x007C6C70;
    if (!(x3.f[0] == 0.0f)) {
        x4 = PsAndn(x4, x0);
        x0 = x4;
        for (uint32_t i = 0; i < 4; i++) kernel::W32(T + i * 4, x0.u[i]);
        float root = std::sqrt(x0.f[0]);
        float rs = 1.0f / root;
        x3.f[0] = rs;
        kernel::W32(T, x3.u[0]);
        x3 = PsLoad(T);
        x4 = x3;
        float e = x4.f[0];
        e = e * x3.f[0];
        e = e * x0.f[0];
        x4.f[0] = e;
        float n = x5.f[0];
        n = n - e;
        n = n * x3.f[0];
        n = n * g(0x007C6C40);
        x5.f[0] = n;
        for (uint32_t i = 0; i < 4; i++) kernel::W32(T + i * 4, x5.u[i]);
        src = T;
    }
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(V + i, kernel::R32(src + i));
    x0 = PsLoad(V);
    x3 = PsSplat(x0, 0);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(forward, i * 4) = d[i];
    x0 = PsSplat(SsScalar(title_global<uint32_t>(0x00909984)), 0);
    x1 = PsMul(x1, x0);
    for (uint32_t i = 0; i < 4; i++) kernel::W32(V + i * 4, x1.u[i]);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(right, i) = kernel::R32(V + i);
    x2 = PsMul(x2, x3);
    for (uint32_t i = 0; i < 4; i++) kernel::W32(T + i * 4, x2.u[i]);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(up, i) = kernel::R32(T + i);
    ctx.xmm[0] = x0;
    ctx.xmm[1] = x1;
    ctx.xmm[2] = x2;
    ctx.xmm[3] = x3;
    ctx.xmm[4] = x4;
    ctx.xmm[5] = x5;
    ctx.xmm[6] = x6;
    ctx.xmm[7] = x7;
    ctx.ecx = up;
    ctx.edx = kernel::R32(T + 8);
    return kernel::R32(T + 0xC);
}

// the unit-length step of the domain code: a squared length `s` (sum in lane 0, already stored) made into a factor
// by rsqrtss and one Newton step (sign mask 0x7c90c0, 0x7c9100, 0x7c9110) through 16-byte aligned locals: the
// absolute value and the root in `L1`, the factor in `L2`. Returns where the factor is read from (0x7c9140 for a
// zero length) and the steps' registers
struct FxUnitStep {
    uint32_t src;
    X86Xmm abs, rs, e, n;
};
static FxUnitStep FxDomain_UnitStep(const X86Xmm& s, uint32_t L1, uint32_t L2) {
    FxUnitStep u{};
    u.src = 0x007C9140;
    if (s.f[0] == 0.0f) return u;
    u.abs = PsAndn(PsLoad(0x007C90C0), s);
    for (uint32_t i = 0; i < 4; i++) kernel::W32(L1 + i * 4, u.abs.u[i]);
    X86Xmm r = s;
    float root = std::sqrt(u.abs.f[0]);
    float inv = 1.0f / root;
    r.f[0] = inv;
    kernel::W32(L1, r.u[0]);
    u.rs = PsLoad(L1);
    u.e = u.rs;
    float e = u.e.f[0];
    e = e * u.rs.f[0];
    e = e * u.abs.f[0];
    u.e.f[0] = e;
    u.n = PsLoad(0x007C9100);
    float n = u.n.f[0];
    n = n - e;
    n = n * u.rs.f[0];
    n = n * g(0x007C9110);
    u.n.f[0] = n;
    for (uint32_t i = 0; i < 4; i++) kernel::W32(L2 + i * 4, u.n.u[i]);
    u.src = L2;
    return u;
}

// a squared length as the domain code takes it: the vector squared, lanes 1 and 2 added to lane 0
static X86Xmm FxDomain_LengthSq(const X86Xmm& v, X86Xmm& lane2, X86Xmm& lane1) {
    X86Xmm s = PsMul(v, v);
    lane2 = PsSplat(s, 2);
    lane1 = PsSplat(s, 1);
    float t = s.f[0];
    t = t + lane1.f[0];
    t = t + lane2.f[0];
    s.f[0] = t;
    return s;
}

// a disc or circle domain (ecx, table `table`) set up from a centre (+0x10), a normal and a radius (+0x1c): the
// normal made unit length, the first axis (+0x20) the normal's lanes swapped (0xc6) and signed (0x7c92b0), or, when
// that is shorter than 0x83eca0 squared, its x and y swapped and signed (0x7c92c0), made unit length; the second axis
// (+0x30) their cross product made unit length (as FxDomain_UnitStep), all through 16-byte aligned locals. eax the
// domain
static void FxPlaneDomain_Init(uint32_t domain, uint32_t centre, uint32_t normal, uint32_t radius, uint32_t table) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u, L1 = A - 0x20, L2 = A - 0x10;
    kernel::W32(A - 0x30, ctx.esi);
    at<uint32_t>(domain, 0) = table;
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(L1 + i, at<uint32_t>(centre, i));
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(domain, 0x10 + i) = kernel::R32(L1 + i);
    at<uint32_t>(domain, 0x1C) = radius;
    X86Xmm x0 = PsLoad(normal), x1, x2, x3, x5 = ctx.xmm[5], x6 = ctx.xmm[6];
    X86Xmm x4 = SsScalar(0);
    // the normal
    x1 = FxDomain_LengthSq(x0, x2, x3);
    for (uint32_t i = 0; i < 4; i++) kernel::W32(L1 + i * 4, x1.u[i]);
    FxUnitStep u = FxDomain_UnitStep(x1, L1, L2);
    if (u.src == L2) {
        x2 = u.n;
        x1 = u.rs;
        x5 = u.e;
        x3 = PsLoad(0x007C9110);
    } else {
        x2 = SsScalar(x1.u[0]);
    }
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(L1 + i, kernel::R32(u.src + i));
    x2 = PsSplat(PsLoad(L1), 0);
    x0 = PsMul(x0, x2);
    x2 = PsMul(PsShuffle(x0, 2, 1, 0, 3), PsLoad(0x007C92B0));
    for (uint32_t i = 0; i < 4; i++) kernel::W32(L1 + i * 4, x2.u[i]);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(domain, 0x20 + i) = kernel::R32(L1 + i);
    // the first axis
    x1 = FxDomain_LengthSq(PsLoad(domain + 0x20), x2, x3);
    for (uint32_t i = 0; i < 4; i++) kernel::W32(L2 + i * 4, x1.u[i]);
    x1 = SsScalar(title_global<uint32_t>(0x0083ECA0));
    if (x1.f[0] > std::bit_cast<float>(kernel::R32(L2))) {
        x1 = PsLoad(0x007C92C0);
        x2 = PsMul(PsShuffle(x0, 1, 0, 2, 3), x1);
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(domain, 0x20 + i * 4) = x2.u[i];
    }
    x2 = PsLoad(domain + 0x20);
    x1 = FxDomain_LengthSq(x2, x3, x5);
    for (uint32_t i = 0; i < 4; i++) kernel::W32(L2 + i * 4, x1.u[i]);
    u = FxDomain_UnitStep(x1, L1, L2);
    if (u.src == L2) {
        x3 = u.n;
        x1 = u.rs;
        x6 = u.e;
        x5 = PsLoad(0x007C9110);
    } else {
        x3 = SsScalar(x1.u[0]);
    }
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(L1 + i, kernel::R32(u.src + i));
    x1 = PsLoad(L1);
    x3 = PsSplat(x1, 0);
    x2 = PsMul(x2, x3);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(domain, 0x20 + i * 4) = x2.u[i];
    // the second axis
    x1 = PsLoad(domain + 0x20);
    x2 = PsMul(PsShuffle(x0, 1, 2, 0, 3), x1);
    x3 = PsShuffle(x1, 1, 2, 0, 3);
    x0 = PsMul(x0, x3);
    x0 = PsSub(x0, x2);
    x1 = PsShuffle(x0, 1, 2, 0, 3);
    for (uint32_t i = 0; i < 4; i++) kernel::W32(L1 + i * 4, x1.u[i]);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(domain, 0x30 + i) = kernel::R32(L1 + i);
    x1 = PsLoad(domain + 0x30);
    x0 = FxDomain_LengthSq(x1, x2, x3);
    for (uint32_t i = 0; i < 4; i++) kernel::W32(L2 + i * 4, x0.u[i]);
    u = FxDomain_UnitStep(x0, L1, L2);
    if (u.src == L2) {
        x2 = u.n;
        x0 = u.rs;
        x4 = u.e;
        x3 = PsLoad(0x007C9110);
    } else {
        x2 = SsScalar(x0.u[0]);
    }
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(L1 + i, kernel::R32(u.src + i));
    x0 = PsLoad(L1);
    x2 = PsSplat(x0, 0);
    x1 = PsMul(x1, x2);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(domain, 0x30 + i * 4) = x1.u[i];
    ctx.xmm[0] = x0;
    ctx.xmm[1] = x1;
    ctx.xmm[2] = x2;
    ctx.xmm[3] = x3;
    ctx.xmm[4] = x4;
    ctx.xmm[5] = x5;
    ctx.xmm[6] = x6;
    ctx.eax = domain;
}

void FxDiscDomain_Init(uint32_t domain, uint32_t centre, uint32_t normal, uint32_t radius) {
    FxPlaneDomain_Init(domain, centre, normal, radius, 0x007C93A8);
}
void FxCircleDomain_Init(uint32_t domain, uint32_t centre, uint32_t normal, uint32_t radius) {
    FxPlaneDomain_Init(domain, centre, normal, radius, 0x007C93C0);
}

// an axis frame from a direction (`dir`, 16-byte aligned): `forward` the direction made unit length, `right` the
// cross product with a helper axis (the forward's lanes turned (y, z, x) when its |z| is above 0x83f148, else
// 0x7c6cb0 times 0x7c6c80) made unit length and scaled by 0x909984, `up` their cross product made unit length (unit
// lengths by rsqrtss and one Newton step, 0x7c6bf0, 0x7c6c30, 0x7c6c40; 0x7c6c70 for a length squared equal to
// 0x83eafc), all through 16-byte aligned locals. eax `up`, xmm0 to xmm7 as the code leaves them
uint32_t FxAxis_Frame(uint32_t dir, uint32_t forward, uint32_t right, uint32_t up) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u, P = A - 0x30, Q = A - 0x20, T = A - 0x10;
    const float zero = g(0x0083EAFC);
    X86Xmm x0, x1, x3, x4, x7 = ctx.xmm[7];
    X86Xmm x2 = PsLoad(dir), x5 = PsLoad(0x007C6BF0), x6 = PsLoad(0x007C6C30);
    auto store = [](uint32_t a, const X86Xmm& v) {
        for (uint32_t i = 0; i < 4; i++) kernel::W32(a + i * 4, v.u[i]);
    };
    auto copy = [](uint32_t to, uint32_t from) {
        for (uint32_t i = 0; i < 16; i += 4) kernel::W32(to + i, kernel::R32(from + i));
    };
    // the forward axis
    x0 = FxDomain_LengthSq(x2, x1, x3);
    store(T, x0);
    x1 = SsScalar(kernel::R32(T));
    uint32_t src = 0x007C6C70;
    if (!(x1.f[0] == zero)) {
        x1 = PsAndn(x5, x0);
        store(T, x1);
        float root = std::sqrt(x1.f[0]);
        float rs = 1.0f / root;
        x0.f[0] = rs;
        kernel::W32(T, x0.u[0]);
        x0 = PsLoad(T);
        x3 = x0;
        float e = x3.f[0];
        e = e * x0.f[0];
        e = e * x1.f[0];
        x3.f[0] = e;
        x1 = x6;
        float n = x1.f[0];
        n = n - e;
        n = n * x0.f[0];
        n = n * g(0x007C6C40);
        x1.f[0] = n;
        store(T, x1);
        src = T;
    }
    copy(P, src);
    x0 = PsLoad(P);
    x1 = PsSplat(x0, 0);
    x2 = PsMul(x2, x1);
    // the helper axis
    x0 = PsSplat(x2, 2);
    x1 = PsAndn(x5, x0);
    store(T, x1);
    x0 = SsScalar(kernel::R32(T));
    store(Q, x2);
    if (x0.f[0] > g(0x0083F148)) {
        x0 = PsShuffle(x2, 1, 2, 0, 0);
    } else {
        x1 = PsSplat(PsLoad(0x007C6C80), 0);
        x0 = PsMul(PsLoad(0x007C6CB0), x1);
    }
    // the right axis
    x3 = PsShuffle(x2, 1, 2, 0, 3);
    x4 = PsMul(x3, x0);
    x1 = PsShuffle(x0, 1, 2, 0, 3);
    x0 = PsMul(x2, x1);
    x1 = PsSub(x0, x4);
    x1 = PsShuffle(x1, 1, 2, 0, 3);
    x0 = FxDomain_LengthSq(x1, x4, x7);
    store(T, x0);
    x4 = SsScalar(kernel::R32(T));
    src = 0x007C6C70;
    if (!(x4.f[0] == zero)) {
        x4 = PsAndn(x5, x0);
        store(T, x4);
        float root = std::sqrt(x4.f[0]);
        float rs = 1.0f / root;
        x0.f[0] = rs;
        kernel::W32(T, x0.u[0]);
        x0 = PsLoad(T);
        x7 = x0;
        float e = x7.f[0];
        e = e * x0.f[0];
        e = e * x4.f[0];
        x7.f[0] = e;
        x4 = x6;
        float n = x4.f[0];
        n = n - e;
        n = n * x0.f[0];
        n = n * g(0x007C6C40);
        x4.f[0] = n;
        store(T, x4);
        src = T;
    }
    copy(P, src);
    x0 = PsLoad(P);
    x4 = PsSplat(x0, 0);
    x1 = PsMul(x1, x4);
    // the up axis
    x0 = PsMul(PsShuffle(x1, 1, 2, 0, 3), x2);
    x2 = PsMul(x1, x3);
    x2 = PsSub(x2, x0);
    x2 = PsShuffle(x2, 1, 2, 0, 3);
    x0 = FxDomain_LengthSq(x2, x3, x4);
    store(T, x0);
    x3 = SsScalar(kernel::R32(T));
    src = 0x007C6C70;
    if (!(x3.f[0] == zero)) {
        x5 = PsAndn(x5, x0);
        x0 = x5;
        store(T, x0);
        float root = std::sqrt(x0.f[0]);
        float rs = 1.0f / root;
        x3.f[0] = rs;
        kernel::W32(T, x3.u[0]);
        x3 = PsLoad(T);
        x4 = x3;
        float e = x4.f[0];
        e = e * x3.f[0];
        e = e * x0.f[0];
        x4.f[0] = e;
        float n = x6.f[0];
        n = n - e;
        n = n * x3.f[0];
        n = n * g(0x007C6C40);
        x6.f[0] = n;
        store(T, x6);
        src = T;
    }
    copy(P, src);
    x0 = PsLoad(P);
    x3 = PsSplat(x0, 0);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(forward, i) = kernel::R32(Q + i);
    x0 = PsSplat(SsScalar(title_global<uint32_t>(0x00909984)), 0);
    x1 = PsMul(x1, x0);
    store(P, x1);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(right, i) = kernel::R32(P + i);
    x2 = PsMul(x2, x3);
    store(T, x2);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(up, i) = kernel::R32(T + i);
    ctx.xmm[0] = x0;
    ctx.xmm[1] = x1;
    ctx.xmm[2] = x2;
    ctx.xmm[3] = x3;
    ctx.xmm[4] = x4;
    ctx.xmm[5] = x5;
    ctx.xmm[6] = x6;
    ctx.xmm[7] = x7;
    ctx.ecx = kernel::R32(T + 8);
    ctx.edx = kernel::R32(T + 0xC);
    return up;
}

// the quad op renderers (0x40 bytes of the allocator, aligned 16, set up by `ctor`) and the grid op renderers (0x50
// bytes) from a parameter block (`params`: rows +0 of 16 bytes, count word +6): a description in locals of the rows'
// second values, the third and fourth of one row, four 1s and three slots for up to three optional rows (by the
// count: one row to the first slot; two to the last two; three or four to all three, a fourth row then given by value
// to 0x99100). The compiler's other copies go to locals no result reads. eax the renderer, or 0
static uint32_t FxRenderer_NewDescribed(uint32_t params, uint32_t ctor, bool grid) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t rows = at<uint32_t>(params, 0);
    auto y = [&](uint32_t k) { return at<uint32_t>(rows + k * 16, 4); };
    const uint32_t one = title_global<uint32_t>(0x0083EB20);
    const uint32_t D = grid ? entry - 0x38 : entry - 0x30;
    const uint32_t first = grid ? 5 : 3, axis_row = grid ? 4 : 2;
    StackDepth frame(grid ? 0x54 : 0x48);  // the locals, then esi and edi (and ebx first for a grid)
    kernel::W32(D + 0, y(0));
    kernel::W32(D + 4, y(1));
    for (uint32_t i = 0; i < 3; i++) kernel::W32(D + 8 + i * 4, at<uint32_t>(rows + axis_row * 16, 4 + i * 4));
    for (uint32_t i = 0; i < 4; i++) kernel::W32(D + 0x14 + i * 4, one);
    for (uint32_t i = 0; i < 3; i++) kernel::W32(D + 0x24 + i * 4, 0);
    if (grid) {
        kernel::W32(D + 0x30, y(2));
        kernel::W32(D + 0x34, y(3));
    }
    const uint32_t extra = uint32_t(int32_t(at<int16_t>(params, 6))) - (first + 1);
    X86Xmm x0 = SsScalar(0);
    for (uint32_t i = 1; i < 4; i++) x0.u[i] = 0;
    if (extra == 0) {
        kernel::W32(D + 0x24, y(first));
    } else if (extra == 1) {
        kernel::W32(D + 0x28, y(first));
        kernel::W32(D + 0x2C, y(first + 1));
        x0 = SsScalar(y(first + 1));
    } else if (extra <= 3) {
        kernel::W32(D + 0x24, y(first));
        kernel::W32(D + 0x28, y(first + 1));
        kernel::W32(D + 0x2C, y(first + 2));
        x0 = SsScalar(y(first + 2));
    }
    ctx.xmm[0] = x0;
    ctx.xmm[1] = SsScalar(one);
    if (extra == 3) {
        const uint32_t row = rows + (first + 3) * 16;
        CallRegs(0x00099100, {{&X86Context::eax, at<uint32_t>(row, 0xC)}, {&X86Context::ecx, D},
                              {&X86Context::edx, at<uint32_t>(row, 8)}},
                 {at<uint32_t>(row, 0), at<uint32_t>(row, 4), at<uint32_t>(row, 8), at<uint32_t>(row, 0xC)});
    }
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t r = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4), {{&X86Context::eax, at<uint32_t>(alloc, 0)},
                                                                         {&X86Context::ecx, alloc},
                                                                         {&X86Context::edx, at<uint32_t>(alloc, 0)}},
                                {grid ? 0x50u : 0x40u, 0x10});
    if (r == 0) return 0;
    return CallRegs(ctor, {{&X86Context::eax, r}, {&X86Context::ecx, r}}, {D});
}

uint32_t FxRenderer_NewOp53(uint32_t params) { return FxRenderer_NewDescribed(params, 0x0009EF00, false); }
uint32_t FxRenderer_NewOp5b(uint32_t params) { return FxRenderer_NewDescribed(params, 0x0009EBC0, false); }
uint32_t FxRenderer_NewOpd5(uint32_t params) { return FxRenderer_NewDescribed(params, 0x0009E940, false); }
uint32_t FxRenderer_NewOpdd(uint32_t params) { return FxRenderer_NewDescribed(params, 0x0009E530, false); }
uint32_t FxRenderer_NewOpGrid(uint32_t params) { return FxRenderer_NewDescribed(params, 0x0009ED10, true); }
uint32_t FxRenderer_NewOp15b(uint32_t params) { return FxRenderer_NewDescribed(params, 0x0009EA80, true); }
uint32_t FxRenderer_NewOp9d5(uint32_t params) { return FxRenderer_NewDescribed(params, 0x0009E800, true); }
uint32_t FxRenderer_NewOp1dd(uint32_t params) { return FxRenderer_NewDescribed(params, 0x0009E6C0, true); }

// empty effect stubs (a lone ret)
void FxNop_97190() {}
void FxNop_9B960() {}

namespace {

struct FxActionKind {
    uint32_t id;    // the four-character id the effect files use
    uint32_t name;  // the class name the game compares (length with its terminator)
    uint32_t length;
    // the constructor the game jumps to: FxAction_Init (0x9c520) with these four words, then the action's vtable
    uint32_t floats, words, c, bits, vtable;
};

// in the order the game compares the names
constexpr FxActionKind kFxActions[] = {
    {0x53726341, 0x007C5AB0, 13, 0x3, 0x10, 0, 0x200, 0x007C8DF0},
    {0x42727374, 0x007C5AA4, 12, 0x3, 0x10, 0, 0x200, 0x007C8E08},
    {0x4C696665, 0x007C5A94, 15, 0x2, 0x0, 1, 0x600, 0x007C8E38},
    {0x416C4664, 0x007C5A84, 16, 0x4, 0x0, 1, 0x610, 0x007C8E4C},
    {0x4146494F, 0x007C5A6C, 21, 0x5, 0x0, 1, 0x610, 0x007C8E60},
    {0x5246494F, 0x007C5A50, 27, 0x4, 0x0, 1, 0x1610, 0x007C8E74},
    {0x4C6E5363, 0x007C5A3C, 18, 0x3, 0x0, 1, 0x2, 0x007C8E88},
    {0x45785363, 0x007C5A24, 23, 0x3, 0x0, 1, 0x2, 0x007C8E9C},
    {0x4C536357, 0x007C5A0C, 23, 0x3, 0x0, 1, 0x4, 0x007C8EB0},
    {0x45536357, 0x007C59F0, 28, 0x3, 0x0, 1, 0x4, 0x007C8EC4},
    {0x4C536348, 0x007C59D8, 24, 0x3, 0x0, 1, 0x80, 0x007C8ED8},
    {0x45536348, 0x007C59B8, 29, 0x3, 0x0, 1, 0x80, 0x007C8EEC},
    {0x50734D76, 0x007C59A4, 19, 0x2, 0x0, 1, 0x801, 0x007C8F28},
    {0x4F4D6F76, 0x007C5990, 17, 0x2, 0x0, 1, 0x4821, 0x007C8F14},
    {0x4D6F7665, 0x007C5984, 11, 0x2, 0x0, 1, 0x2840, 0x007C8F00},
    {0x4D467856, 0x007C5968, 26, 0x6, 0x0, 1, 0x1, 0x007C8F3C},
    {0x466F7263, 0x007C595C, 12, 0x6, 0x0, 1, 0x800, 0x007C8F50},
    {0x436C5368, 0x007C5948, 17, 0xA, 0x0, 1, 0x608, 0x007C8F64},
    {0x566C4472, 0x007C5934, 19, 0x3, 0x0, 1, 0x800, 0x007C8F78},
    {0x41564472, 0x007C5918, 26, 0x3, 0x0, 1, 0x2000, 0x007C8F8C},
    {0x56415644, 0x007C58F8, 32, 0x3, 0x0, 1, 0x4000, 0x007C8FA0},
    {0x57505266, 0x007C58DC, 27, 0x9, 0x0, 1, 0x801, 0x007C8FB4},
    {0x55564672, 0x007C58C8, 19, 0x5, 0x0, 1, 0x100, 0x007C8FC8},
    {0x416E6754, 0x007C58AC, 25, 0x2, 0x0, 1, 0x840, 0x007C8FDC},
    {0x41544558, 0x007C5890, 25, 0x2, 0x0, 1, 0x40, 0x007C8FF0},
    {0x41544559, 0x007C5874, 25, 0x2, 0x0, 1, 0x40, 0x007C9004},
    {0x4154455A, 0x007C5858, 25, 0x2, 0x0, 1, 0x40, 0x007C9018},
    {0x50417472, 0x007C5840, 21, 0x6, 0x0, 1, 0x801, 0x007C902C},
    {0x4C417472, 0x007C582C, 20, 0x9, 0x0, 1, 0x801, 0x007C9040},
    {0x444C4174, 0x007C5810, 25, 0x9, 0x0, 1, 0x801, 0x007C9054},
    {0x4B546175, 0x007C5800, 15, 0xB, 0x0, 1, 0xF8800, 0x007C9068},
    {0x53704163, 0x007C57F4, 12, 0x5, 0x0, 1, 0x500001, 0x007C907C},
    {0x53704465, 0x007C57E0, 19, 0x3, 0x0, 1, 0x200001, 0x007C9090},
    {0x5472616A, 0x007C57CC, 17, 0x4, 0x0, 1, 0x3800041, 0x007C90A4},
    {0x5253706E, 0x007C57B8, 18, 0x3, 0x11, 0, 0x200, 0x007C8E20},
};

}  // namespace

}  // namespace

// the pool in ecx, the index on the stack (ret 4); the slot in eax
DECOMP_FUNC(0009B810) {
    ctx.eax = decomp::FxPool_SlotAddress(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the pool in ecx, the table on the stack (ret 4); the pool in eax
DECOMP_FUNC(0009B6E0) {
    const uint32_t pool = ctx.ecx;
    decomp::FxPool_Init(pool, decomp::Arg(ctx, 0));
    ctx.eax = pool;
    ctx.esp += 4 + 4;
}

// the pool in ecx (the same code as 0x9bee0)
DECOMP_FUNC(0009BA60) {
    ctx.eax = decomp::apsMemoryPool_FreeSlots(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the definition in ecx, the key on the stack (ret 4); the index in eax
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// a system definition's (ecx) emitter by its 32-byte key: the index of the first of its emitters (+0x58, 0x2c
// bytes each, count word +0x5e) whose first eight words match, else -1
static void FxSystemDef_FindEmitterByHash(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 000964B0 push ebx
    c.ebx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x5Eu)))));  // 000964B1 movsx ebx, word ptr [ecx+0x5E]
    Push(c, c.ebp);  // 000964B5 push ebp
    Push(c, c.esi);  // 000964B6 push esi
    c.eax = 0u;  // 000964B7 xor eax, eax
    ua = c.ebx;
    Push(c, c.edi);  // 000964BB push edi
    if (int32_t(ua) <= 0) goto loc_000964EF;  // 000964BC jle 0x000964EF
    c.esi = R32(c.ecx + 0x58u);  // 000964BE mov esi, [ecx+0x58]
    c.edi = R32(c.esp + 0x14u);  // 000964C1 mov edi, [esp+0x14]
loc_000964C5:
    c.ecx = 0u;  // 000964C5 xor ecx, ecx
    c.edx = c.esi;  // 000964C7 mov edx, esi
    c.esp = c.esp;  // 000964C9 lea esp, [esp]
loc_000964D0:
    c.ebp = R32(c.edx);  // 000964D0 mov ebp, [edx]
    if (c.ebp == R32(c.edi + c.ecx * 4)) {  // 000964D5 jnz 0x000964E7
        c.ecx = c.ecx + 1u;  // 000964D7 inc ecx
        c.edx = c.edx + 0x4u;  // 000964D8 add edx, 0x04
        if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_000964D0;  // 000964DE jl 0x000964D0
        c.edi = Pop(c);  // 000964E0 pop edi
        c.esi = Pop(c);  // 000964E1 pop esi
        c.ebp = Pop(c);  // 000964E2 pop ebp
        c.ebx = Pop(c);  // 000964E3 pop ebx
        return Ret(c, 0x4);  // 000964E4 ret 0x04
    }
    c.eax = c.eax + 1u;  // 000964E7 inc eax
    c.esi = c.esi + 0x2Cu;  // 000964E8 add esi, 0x2C
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_000964C5;  // 000964ED jl 0x000964C5
loc_000964EF:
    c.edi = Pop(c);  // 000964EF pop edi
    c.esi = Pop(c);  // 000964F0 pop esi
    c.ebp = Pop(c);  // 000964F1 pop ebp
    c.eax = c.eax | 0xFFFFFFFFu;  // 000964F2 or eax, 0xFFFFFFFF
    c.ebx = Pop(c);  // 000964F5 pop ebx
    return Ret(c, 0x4);  // 000964F6 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(000964B0) { decomp::exact::FxSystemDef_FindEmitterByHash(ctx); }

// the effect in ecx
DECOMP_FUNC(00096420) {
    decomp::FxEffect_SetFlagC0(ctx.ecx, 0);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00096430) {
    decomp::FxEffect_SetFlagC0(ctx.ecx, 1);
    decomp::ReturnCdecl(ctx);
}

// the block on the stack
DECOMP_FUNC(0009BEA0) {
    ctx.eax = decomp::FxPools_ReleaseGlobal(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the block in ecx, the index and the value on the stack (ret 8)
DECOMP_FUNC(0009C350) {
    decomp::FxParamBlock_SetSlot(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the system in ecx, the index and the value on the stack (ret 8)
DECOMP_FUNC(00094920) {
    decomp::FxSystem_SetParamFloat(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the format in ecx, the bits on the stack (ret 4)
DECOMP_FUNC(000A0860) {
    ctx.eax = decomp::FxVertexFormat_Add(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the list in ecx
DECOMP_FUNC(0009CA70) {
    decomp::FxElementList_Init(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the format in ecx; eax the format
DECOMP_FUNC(000A0840) {
    const uint32_t format = ctx.ecx;
    decomp::FxVertexFormat_Init(format);
    ctx.eax = format;
    decomp::ReturnCdecl(ctx);
}

// the string on the stack (ret 4); eax the string
DECOMP_FUNC(0009CED0) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::FxSimpleShader_GetName(out);
    ctx.eax = out;
    ctx.esp += 4 + 4;
}

// the effect in ecx, the matrix on the stack (ret 4)
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// an effect's (ecx) matrix (+0, 16 values) copied from `matrix`; ecx 0
static void FxEffect_SetMatrix(X86Context& c) {
    Push(c, c.esi);  // 00096400 push esi
    c.esi = R32(c.esp + 0x8u);  // 00096401 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00096405 push edi
    c.edi = c.ecx;  // 00096406 mov edi, ecx
    c.ecx = 0x10u;  // 00096408 mov ecx, 0x10
    x86_rep_movs(c, kernel::g_base, 4);  // 0009640D rep movsd
    c.edi = Pop(c);  // 0009640F pop edi
    c.esi = Pop(c);  // 00096410 pop esi
    return Ret(c, 0x4);  // 00096411 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00096400) { decomp::exact::FxEffect_SetMatrix(ctx); }

// the effect in ecx, the count on the stack (ret 4)
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// an effect's (ecx) emitter table (+0x58) resized (0x96f00) and the most emitters any effect has (0x909b94) kept;
// eax what the resize leaves
static void FxEffect_SetEmitterCount(X86Context& c) {
    Push(c, c.esi);  // 00096BB0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00096BB1 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00096BB5 push esi
    c.ecx = c.ecx + 0x58u;  // 00096BB6 add ecx, 0x58
    CallAt(c, 0x00096F00, 0x00096BBE);  // 00096BB9 call 0x00096F00
    if (int32_t(c.esi) > int32_t(R32(0x909B94u))) {  // 00096BC4 jle 0x00096BCC
        W32(0x909B94u, c.esi);  // 00096BC6 mov [0x00909B94], esi
    }
    c.esi = Pop(c);  // 00096BCC pop esi
    return Ret(c, 0x4);  // 00096BCD ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00096BB0) { decomp::exact::FxEffect_SetEmitterCount(ctx); }

// the value on the stack
DECOMP_FUNC(0009A3D0) {
    ctx.eax = decomp::FxConst_New(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the output and the source on the stack
namespace decomp::exact {
// three words from `src` + 4 copied to `out`; eax and edx `out`, ecx the last word
static void FxVec3_FromWords1(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00097C90 mov eax, [esp+0x08]
    c.eax = c.eax + 0x4u;  // 00097C94 add eax, 0x04
    c.ecx = c.eax;  // 00097C97 mov ecx, eax
    c.eax = R32(c.esp + 0x4u);  // 00097C99 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00097C9D push esi
    c.esi = R32(c.ecx);  // 00097C9E mov esi, [ecx]
    c.edx = c.eax;  // 00097CA0 mov edx, eax
    W32(c.edx, c.esi);  // 00097CA2 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 00097CA4 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00097CA7 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 00097CAA mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00097CAD mov [edx+0x08], ecx
    c.esi = Pop(c);  // 00097CB0 pop esi
    return Ret(c);  // 00097CB1 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00097C90) { decomp::exact::FxVec3_FromWords1(ctx); }

// the system in ecx, the index on the stack (ret 4); the value on the x87 stack
DECOMP_FUNC(00094960) {
    decomp::FxSystem_GetEmitterParam(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the effect in ecx; eax the new stage's index
DECOMP_FUNC(00096960) {
    ctx.eax = decomp::FxEffect_AddEntry(ctx.ecx, 0x50, 0x00096DF0, 0x00909B90);
    decomp::ReturnCdecl(ctx);
}

// the effect in ecx; eax the new emitter's index
DECOMP_FUNC(00096BD0) {
    ctx.eax = decomp::FxEffect_AddEntry(ctx.ecx, 0x58, 0x00096F00, 0x00909B94);
    decomp::ReturnCdecl(ctx);
}

// the systems in ecx
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// a systems block (ecx: +4) given back to the allocator (its table +8) and the current pool (0x909908) cleared;
// eax what the free leaves, or 0
static void FxSystems_FreeBlock(X86Context& c) {
    Push(c, c.esi);  // 0009D0E0 push esi
    c.esi = c.ecx;  // 0009D0E1 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 0009D0E3 mov eax, [esi+0x04]
    if (c.eax != 0) {  // 0009D0E8 jz 0x0009D0FD
        c.ecx = R32(0x8BB760u);  // 0009D0EA mov ecx, [0x008BB760]
        c.edx = R32(c.ecx);  // 0009D0F0 mov edx, [ecx]
        Push(c, c.eax);  // 0009D0F2 push eax
        CallAt(c, R32(c.edx + 0x8u), 0x0009D0F6);  // 0009D0F3 call [edx+0x08]
        W32(c.esi + 0x4u, 0x0u);  // 0009D0F6 mov dword ptr [esi+0x04], 0x00
    }
    W32(0x909908u, 0x0u);  // 0009D0FD mov dword ptr [0x00909908], 0x00
    c.esi = Pop(c);  // 0009D107 pop esi
    return Ret(c);  // 0009D108 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0009D0E0) { decomp::exact::FxSystems_FreeBlock(ctx); }

// the null query: eax 0 (ret 0xc)
DECOMP_FUNC(00094150) {
    ctx.eax = 0;
    ctx.esp += 4 + 0xC;
}

// settings stored from the stack: a word, three half-words (eax's low half), a word
DECOMP_FUNC(0009B680) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::title_global<uint32_t>(0x008BB860) = ctx.eax;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0009B690) {
    ctx.eax = (ctx.eax & 0xFFFF0000u) | (decomp::Arg(ctx, 0) & 0xFFFFu);
    decomp::title_global<uint16_t>(0x008BB864) = uint16_t(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0009B6A0) {
    ctx.eax = (ctx.eax & 0xFFFF0000u) | (decomp::Arg(ctx, 0) & 0xFFFFu);
    decomp::title_global<uint16_t>(0x008BB866) = uint16_t(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0009B6B0) {
    ctx.eax = (ctx.eax & 0xFFFF0000u) | (decomp::Arg(ctx, 0) & 0xFFFFu);
    decomp::title_global<uint16_t>(0x008BB868) = uint16_t(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0009D5A0) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::title_global<uint32_t>(0x008BB990) = ctx.eax;
    decomp::ReturnCdecl(ctx);
}

// the op in ecx drawn through its kind's draw (FxOpGrid_Draw)
DECOMP_FUNC(000A8DA0) {
    ctx.eax = decomp::FxOp_Draw(ctx.ecx, 0x000A8DB0);
    decomp::ReturnCdecl(ctx);
}

// an op in ecx drawn (FxOp1dd_Draw)
namespace decomp::exact {
static void FxOp_Draw(X86Context& c) {
    Push(c, c.ecx);  // 000A98A0 push ecx
    W32(c.esp, c.ecx);  // 000A98A1 mov [esp], ecx
    c.ecx = c.esp;  // 000A98A4 lea ecx, [esp]
    CallAt(c, 0x000A98B0, 0x000A98AC);  // 000A98A7 call 0x000A98B0
    c.ecx = Pop(c);  // 000A98AC pop ecx
    return Ret(c);  // 000A98AD ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000A98A0) { decomp::exact::FxOp_Draw(ctx); }

// an op in ecx drawn (FxOp9d5_Draw)
namespace decomp::exact {
static void FxOp_Draw_000AA370(X86Context& c) {
    Push(c, c.ecx);  // 000AA370 push ecx
    W32(c.esp, c.ecx);  // 000AA371 mov [esp], ecx
    c.ecx = c.esp;  // 000AA374 lea ecx, [esp]
    CallAt(c, 0x000AA380, 0x000AA37C);  // 000AA377 call 0x000AA380
    c.ecx = Pop(c);  // 000AA37C pop ecx
    return Ret(c);  // 000AA37D ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000AA370) { decomp::exact::FxOp_Draw_000AA370(ctx); }

// an op in ecx drawn (FxOp15b_Draw)
DECOMP_FUNC(000AB8E0) {
    ctx.eax = decomp::FxOp_Draw(ctx.ecx, 0x000AB8F0);
    decomp::ReturnCdecl(ctx);
}

// the FxOp31 shaders made
DECOMP_FUNC(0009CCA0) {
    ctx.eax = decomp::FxOp_InitShaders(0x00909F7C, 0x008BBC90, 0x008BBEB4, 0x00909F84, 0x008BBFA8);
    decomp::ReturnCdecl(ctx);
}

// the FxOp1d5 shaders made
DECOMP_FUNC(0009E190) {
    ctx.eax = decomp::FxOp_InitShaders(0x00909F8C, 0x008BBFE0, 0x008BC1C4, 0x00909F94, 0x008BC2B8);
    decomp::ReturnCdecl(ctx);
}

// the FxOpdd shaders made
DECOMP_FUNC(0009E500) {
    ctx.eax = decomp::FxOp_InitShaders(0x00909FA0, 0x008BBFE0, 0x008BC3D4, 0x00909F9C, 0x008BC4C8);
    decomp::ReturnCdecl(ctx);
}

// the FxOp1dd shaders made
DECOMP_FUNC(0009E690) {
    ctx.eax = decomp::FxOp_InitShaders(0x00909FB0, 0x008BBFE0, 0x008BC614, 0x00909FAC, 0x008BC708);
    decomp::ReturnCdecl(ctx);
}

// the FxOp9d5 shaders made
DECOMP_FUNC(0009E7D0) {
    ctx.eax = decomp::FxOp_InitShaders(0x00909FBC, 0x008BBFE0, 0x008BC854, 0x00909FC4, 0x008BC948);
    decomp::ReturnCdecl(ctx);
}

// the FxOpd5 shaders made
DECOMP_FUNC(0009E910) {
    ctx.eax = decomp::FxOp_InitShaders(0x00909FD0, 0x008BBFE0, 0x008BCA64, 0x00909FCC, 0x008BCB58);
    decomp::ReturnCdecl(ctx);
}

// the FxOp15b shaders made
DECOMP_FUNC(0009EA50) {
    ctx.eax = decomp::FxOp_InitShaders(0x00909FE0, 0x008BBFE0, 0x008BCC74, 0x00909FDC, 0x008BCD68);
    decomp::ReturnCdecl(ctx);
}

// the FxOp5b shaders made
DECOMP_FUNC(0009EB90) {
    ctx.eax = decomp::FxOp_InitShaders(0x00909FF0, 0x008BBFE0, 0x008BCE84, 0x00909FEC, 0x008BCF78);
    decomp::ReturnCdecl(ctx);
}

// the FxOpGrid shaders made
DECOMP_FUNC(0009ECE0) {
    ctx.eax = decomp::FxOp_InitShaders(0x0090A000, 0x008BBFE0, 0x008BD094, 0x00909FFC, 0x008BD188);
    decomp::ReturnCdecl(ctx);
}

// the FxOp53 shaders made
namespace decomp::exact {
static void FxOp_InitShaders(X86Context& c) {
    c.eax = R32(0x8BD274u);  // 0009EED0 mov eax, [0x008BD274]
    Push(c, c.eax);  // 0009EED5 push eax
    Push(c, 0x8BBFE0u);  // 0009EED6 push 0x8BBFE0
    Push(c, 0x90A00Cu);  // 0009EEDB push 0x90A00C
    CallAt(c, 0x000761F0, 0x0009EEE5);  // 0009EEE0 call 0x000761F0
    c.ecx = R32(0x8BD368u);  // 0009EEE5 mov ecx, [0x008BD368]
    Push(c, c.ecx);  // 0009EEEB push ecx
    Push(c, 0x90A014u);  // 0009EEEC push 0x90A014
    CallAt(c, 0x00076210, 0x0009EEF6);  // 0009EEF1 call 0x00076210
    c.esp = c.esp + 0x14u;  // 0009EEF6 add esp, 0x14
    return Ret(c);  // 0009EEF9 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0009EED0) { decomp::exact::FxOp_InitShaders(ctx); }

// the action in ecx, the flags on the stack (ret 4); eax the action
namespace decomp::exact {
// an action (ecx) destroyed (0x9c470) and, with flag 1, freed (0x11050); eax the action
static void FxAction_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 000A4D10 push esi
    c.esi = c.ecx;  // 000A4D11 mov esi, ecx
    CallAt(c, 0x0009C470, 0x000A4D18);  // 000A4D13 call 0x0009C470
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 000A4D1D jz 0x000A4D28
        Push(c, c.esi);  // 000A4D1F push esi
        CallAt(c, 0x00011050, 0x000A4D25);  // 000A4D20 call 0x00011050
        c.esp = c.esp + 0x4u;  // 000A4D25 add esp, 0x04
    }
    c.eax = c.esi;  // 000A4D28 mov eax, esi
    c.esi = Pop(c);  // 000A4D2A pop esi
    return Ret(c, 0x4);  // 000A4D2B ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(000A4D10) { decomp::exact::FxAction_DeletingDtor(ctx); }

// the op in ecx, the source on the stack (ret 4)
DECOMP_FUNC(0009CCD0) {
    decomp::FxOp31_Init(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the FxOpdd op in ecx, the source on the stack (ret 4)
DECOMP_FUNC(0009E530) {
    decomp::FxOp_InitKind(ctx.ecx, decomp::Arg(ctx, 0), 0x0009EF00, 0x007C7320, 0xDD, 0x8DD);
    ctx.esp += 4 + 4;
}

// the FxOp1dd op in ecx, the source on the stack (ret 4)
DECOMP_FUNC(0009E6C0) {
    decomp::FxOp_InitKind(ctx.ecx, decomp::Arg(ctx, 0), 0x0009ED10, 0x007C75A0, 0x1DD, 0x9DD);
    ctx.esp += 4 + 4;
}

// the FxOp9d5 op in ecx, the source on the stack (ret 4)
DECOMP_FUNC(0009E800) {
    decomp::FxOp_InitKind(ctx.ecx, decomp::Arg(ctx, 0), 0x0009ED10, 0x007C7820, 0x1D5, 0x9D5);
    ctx.esp += 4 + 4;
}

// the FxOpd5 op in ecx, the source on the stack (ret 4)
DECOMP_FUNC(0009E940) {
    decomp::FxOp_InitKind(ctx.ecx, decomp::Arg(ctx, 0), 0x0009EF00, 0x007C7AA0, 0xD5, 0x8D5);
    ctx.esp += 4 + 4;
}

// the FxOp15b op in ecx, the source on the stack (ret 4)
DECOMP_FUNC(0009EA80) {
    decomp::FxOp_InitKind(ctx.ecx, decomp::Arg(ctx, 0), 0x0009ED10, 0x007C7D20, 0x15B, 0x95B);
    ctx.esp += 4 + 4;
}

// the FxOp5b op in ecx, the source on the stack (ret 4)
namespace decomp::exact {
static void FxOp_InitKind(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0009EBC0 push esi
    Push(c, c.edi);  // 0009EBC1 push edi
    c.edi = R32(c.esp + 0xCu);  // 0009EBC2 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 0009EBC6 push edi
    c.esi = c.ecx;  // 0009EBC7 mov esi, ecx
    CallAt(c, 0x0009EF00, 0x0009EBCE);  // 0009EBC9 call 0x0009EF00
    W32(c.esi, 0x7C7FA0u);  // 0009EBCE mov dword ptr [esi], 0x7C7FA0
    c.ecx = R32(c.edi + 0x24u);  // 0009EBD4 mov ecx, [edi+0x24]
    ua = c.ecx;
    c.eax = 0x5Bu;  // 0009EBD9 mov eax, 0x5B
    if (ua != 0) {  // 0009EBDE jz 0x0009EBE5
        c.eax = 0x85Bu;  // 0009EBE0 mov eax, 0x85B
    }
    W32(c.esi + 0x4u, c.eax);  // 0009EBE5 mov [esi+0x04], eax
    c.edi = Pop(c);  // 0009EBE8 pop edi
    c.eax = c.esi;  // 0009EBE9 mov eax, esi
    c.esi = Pop(c);  // 0009EBEB pop esi
    return Ret(c, 0x4);  // 0009EBEC ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(0009EBC0) { decomp::exact::FxOp_InitKind(ctx); }

// the vector op in ecx, the vector and the float on the stack (ret 8)
namespace decomp::exact {
// a vector op (ecx) given its table and a vector (three lanes to +0x10, the 16 bytes copied through the stack below
// esp first) and a float (+0x1c); eax the op, ecx the vector, edx the copy, xmm0 the float
static void FxVectorOp_Init(X86Context& c) {
    c.eax = c.ecx;  // 000A4ED0 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 000A4ED2 mov ecx, [esp+0x04]
    W32(c.eax, 0x7C9330u);  // 000A4ED6 mov dword ptr [eax], 0x7C9330
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A4EDC movaps xmm0, [ecx]
    c.edx = c.esp - 0x10u;  // 000A4EDF lea edx, [esp-0x10]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A4EE3 movups [edx], xmm0
    LoadSS(c, 0, R32(c.esp - 0x10u));  // 000A4EE6 movss xmm0, dword ptr [esp-0x10]
    W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 000A4EEC movss [eax+0x10], xmm0
    LoadSS(c, 0, R32(c.esp - 0xCu));  // 000A4EF1 movss xmm0, dword ptr [esp-0x0C]
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 000A4EF7 movss [eax+0x14], xmm0
    LoadSS(c, 0, R32(c.esp - 0x8u));  // 000A4EFC movss xmm0, dword ptr [esp-0x08]
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 000A4F02 movss [eax+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 000A4F07 movss xmm0, dword ptr [esp+0x08]
    c.esp = c.esp - 0x10u;  // 000A4F0D sub esp, 0x10
    W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 000A4F10 movss [eax+0x1C], xmm0
    c.esp = c.esp + 0x10u;  // 000A4F15 add esp, 0x10
    return Ret(c, 0x8);  // 000A4F18 ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(000A4ED0) { decomp::exact::FxVectorOp_Init(ctx); }

// the vector op in ecx, the vector and the float on the stack (ret 8)
namespace decomp::exact {
static void FxVectorOp_Init_000A4FD0(X86Context& c) {
    c.eax = c.ecx;  // 000A4FD0 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 000A4FD2 mov ecx, [esp+0x04]
    W32(c.eax, 0x7C9348u);  // 000A4FD6 mov dword ptr [eax], 0x7C9348
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A4FDC movaps xmm0, [ecx]
    c.edx = c.esp - 0x10u;  // 000A4FDF lea edx, [esp-0x10]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A4FE3 movups [edx], xmm0
    LoadSS(c, 0, R32(c.esp - 0x10u));  // 000A4FE6 movss xmm0, dword ptr [esp-0x10]
    W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 000A4FEC movss [eax+0x10], xmm0
    LoadSS(c, 0, R32(c.esp - 0xCu));  // 000A4FF1 movss xmm0, dword ptr [esp-0x0C]
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 000A4FF7 movss [eax+0x14], xmm0
    LoadSS(c, 0, R32(c.esp - 0x8u));  // 000A4FFC movss xmm0, dword ptr [esp-0x08]
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 000A5002 movss [eax+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 000A5007 movss xmm0, dword ptr [esp+0x08]
    c.esp = c.esp - 0x10u;  // 000A500D sub esp, 0x10
    W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 000A5010 movss [eax+0x1C], xmm0
    c.esp = c.esp + 0x10u;  // 000A5015 add esp, 0x10
    return Ret(c, 0x8);  // 000A5018 ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(000A4FD0) { decomp::exact::FxVectorOp_Init_000A4FD0(ctx); }

// the vector op in ecx, the vector and the float on the stack (ret 8)
namespace decomp::exact {
static void FxVectorOp_Init_000A50E0(X86Context& c) {
    c.eax = c.ecx;  // 000A50E0 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 000A50E2 mov ecx, [esp+0x04]
    W32(c.eax, 0x7C9360u);  // 000A50E6 mov dword ptr [eax], 0x7C9360
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A50EC movaps xmm0, [ecx]
    c.edx = c.esp - 0x10u;  // 000A50EF lea edx, [esp-0x10]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A50F3 movups [edx], xmm0
    LoadSS(c, 0, R32(c.esp - 0x10u));  // 000A50F6 movss xmm0, dword ptr [esp-0x10]
    W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 000A50FC movss [eax+0x10], xmm0
    LoadSS(c, 0, R32(c.esp - 0xCu));  // 000A5101 movss xmm0, dword ptr [esp-0x0C]
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 000A5107 movss [eax+0x14], xmm0
    LoadSS(c, 0, R32(c.esp - 0x8u));  // 000A510C movss xmm0, dword ptr [esp-0x08]
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 000A5112 movss [eax+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 000A5117 movss xmm0, dword ptr [esp+0x08]
    c.esp = c.esp - 0x10u;  // 000A511D sub esp, 0x10
    W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 000A5120 movss [eax+0x1C], xmm0
    c.esp = c.esp + 0x10u;  // 000A5125 add esp, 0x10
    return Ret(c, 0x8);  // 000A5128 ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(000A50E0) { decomp::exact::FxVectorOp_Init_000A50E0(ctx); }

// the vector op in ecx, the vector and the float on the stack (ret 8)
namespace decomp::exact {
static void FxVectorOp_Init_000A51F0(X86Context& c) {
    c.eax = c.ecx;  // 000A51F0 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 000A51F2 mov ecx, [esp+0x04]
    W32(c.eax, 0x7C9378u);  // 000A51F6 mov dword ptr [eax], 0x7C9378
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A51FC movaps xmm0, [ecx]
    c.edx = c.esp - 0x10u;  // 000A51FF lea edx, [esp-0x10]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A5203 movups [edx], xmm0
    LoadSS(c, 0, R32(c.esp - 0x10u));  // 000A5206 movss xmm0, dword ptr [esp-0x10]
    W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 000A520C movss [eax+0x10], xmm0
    LoadSS(c, 0, R32(c.esp - 0xCu));  // 000A5211 movss xmm0, dword ptr [esp-0x0C]
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 000A5217 movss [eax+0x14], xmm0
    LoadSS(c, 0, R32(c.esp - 0x8u));  // 000A521C movss xmm0, dword ptr [esp-0x08]
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 000A5222 movss [eax+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 000A5227 movss xmm0, dword ptr [esp+0x08]
    c.esp = c.esp - 0x10u;  // 000A522D sub esp, 0x10
    W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 000A5230 movss [eax+0x1C], xmm0
    c.esp = c.esp + 0x10u;  // 000A5235 add esp, 0x10
    return Ret(c, 0x8);  // 000A5238 ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(000A51F0) { decomp::exact::FxVectorOp_Init_000A51F0(ctx); }

// the output and the source on the stack
namespace decomp::exact {
// four lanes made from a source's +4, +8, +0xc and +4 again (through a 16-byte aligned local) into `out`; eax `out`,
// xmm0 the lanes, xmm1 the source's +8
static void FxVec4_FromWords1(X86Context& c) {
    Push(c, c.ebp);  // 000990C0 push ebp
    c.ebp = c.esp;  // 000990C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000990C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000990C6 sub esp, 0x10
    c.eax = R32(c.ebp + 0xCu);  // 000990C9 mov eax, [ebp+0x0C]
    LoadSS(c, 1, R32(c.eax + 0xCu));  // 000990CC movss xmm1, dword ptr [eax+0x0C]
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 000990D1 movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 000990D6 movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 000990DC movss xmm1, dword ptr [eax+0x08]
    c.eax = R32(c.ebp + 0x8u);  // 000990E1 mov eax, [ebp+0x08]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000990E4 movss [esp+0x0C], xmm0
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 000990EA movss [esp+0x04], xmm1
    W32(c.esp, c.xmm[0].u[0]);  // 000990F0 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000990F5 movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000990F9 movaps [eax], xmm0
    c.esp = c.ebp;  // 000990FC mov esp, ebp
    c.ebp = Pop(c);  // 000990FE pop ebp
    return Ret(c);  // 000990FF ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000990C0) { decomp::exact::FxVec4_FromWords1(ctx); }

// low and high on the stack; the number on the x87 stack
namespace decomp::exact {
// st(i) of the x87 stack
[[maybe_unused]] static inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// a random number (seed 0x909f6c: 0x3039 - seed * 0x3e39b193, 31 bits) in [low, high), on the x87 stack: its top
// 23 bits as a float in [1, 2), less 1, times high - low, plus low; eax and ecx the float's bits
static void FxRandom_Range(X86Context& c) {
    Push(c, c.ecx);  // 00099290 push ecx
    c.ecx = R32(0x909F6Cu);  // 00099291 mov ecx, [0x00909F6C]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x3E39B193u));  // 00099297 imul ecx, ecx, 0x3E39B193
    c.eax = 0x3039u;  // 0009929D mov eax, 0x3039
    c.eax = c.eax - c.ecx;  // 000992A2 sub eax, ecx
    c.eax = c.eax & 0x7FFFFFFFu;  // 000992A4 and eax, 0x7FFFFFFF
    W32(0x909F6Cu, c.eax);  // 000992A9 mov [0x00909F6C], eax
    c.eax = c.eax >> 8u;  // 000992AE shr eax, 0x08
    c.eax = c.eax | 0x3F800000u;  // 000992B1 or eax, 0x3F800000
    W32(c.esp, c.eax);  // 000992B6 mov [esp], eax
    x87_push(c, double(F(c.esp)));  // 000992B9 fld [esp]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 000992BC fsub [0x0083EB20]
    x87_push(c, double(F(c.esp + 0xCu)));  // 000992C2 fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 000992C6 fsub [esp+0x08]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d * s)); x87_pop(c); }  // 000992CA fmulp st1, st0
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000992CC fadd [esp+0x08]
    c.ecx = Pop(c);  // 000992D0 pop ecx
    return Ret(c);  // 000992D1 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00099290) { decomp::exact::FxRandom_Range(ctx); }

// the two ends on the stack
DECOMP_FUNC(0009A2A0) {
    ctx.eax = decomp::FxRange_New(0x007C5AC0, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0009A470) {
    ctx.eax = decomp::FxRange_New(0x007C5B20, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the stage in ecx
DECOMP_FUNC(000963C0) {
    ctx.eax = decomp::FxEffectStage_CollectFormat(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the op in ecx, three values on the stack (ret 0xc)
DECOMP_FUNC(0009CC50) {
    decomp::FxOp_SetInstances(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}

// the list in ecx, the format on the stack (ret 4)
DECOMP_FUNC(0009C9B0) {
    ctx.eax = decomp::FxActionList_CollectFormat(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the log, the code, the format and its arguments on the stack
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// a log (+0 its line count, at most 8; +4 its lines, 0x104 bytes each: a code then the text) given a line: the code
// and the text formatted (0x1eea95) from the format and the arguments after it; eax what the format leaves, or the
// line count when the log is full
static void apsLog_Printf(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0009D000 mov ecx, [esp+0x04]
    c.eax = R32(c.ecx);  // 0009D004 mov eax, [ecx]
    if (int32_t(c.eax) < int32_t(0x8u)) {  // 0009D009 jnl 0x0009D03C
        c.edx = c.eax + 0x1u;  // 0009D00B lea edx, [eax+0x01]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x104u));  // 0009D00E imul eax, eax, 0x104
        W32(c.ecx, c.edx);  // 0009D014 mov [ecx], edx
        c.edx = R32(c.ecx + 0x4u);  // 0009D016 mov edx, [ecx+0x04]
        Push(c, c.esi);  // 0009D019 push esi
        c.esi = R32(c.esp + 0xCu);  // 0009D01A mov esi, [esp+0x0C]
        W32(c.eax + c.edx * 1, c.esi);  // 0009D01E mov [eax+edx*1], esi
        c.ecx = R32(c.ecx + 0x4u);  // 0009D021 mov ecx, [ecx+0x04]
        c.edx = c.esp + 0x14u;  // 0009D024 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0009D028 push edx
        c.edx = R32(c.esp + 0x14u);  // 0009D029 mov edx, [esp+0x14]
        Push(c, c.edx);  // 0009D02D push edx
        c.edx = c.ecx + c.eax * 1 + 0x4u;  // 0009D02E lea edx, [ecx+eax*1+0x04]
        Push(c, c.edx);  // 0009D032 push edx
        CallAt(c, 0x001EEA95, 0x0009D038);  // 0009D033 call 0x001EEA95
        c.esp = c.esp + 0xCu;  // 0009D038 add esp, 0x0C
        c.esi = Pop(c);  // 0009D03B pop esi
    }
    return Ret(c);  // 0009D03C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0009D000) { decomp::exact::apsLog_Printf(ctx); }

// the range in ecx, the count and the output on the stack (ret 8)
namespace decomp::exact {
// fstp dword [a]: st0 stored as a float and popped
[[maybe_unused]] static inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
// `count` random values (0x99290) into `out`, the i-th between the range's (ecx) +4 + i*4 and the next value; eax
// as the last one leaves it
static void FxRange_SampleN(X86Context& c) {
    Push(c, c.ebx);  // 00099250 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00099251 mov ebx, [esp+0x08]
    if (int32_t(c.ebx) <= 0) goto loc_0009927E;  // 00099257 jle 0x0009927E
    Push(c, c.esi);  // 00099259 push esi
    Push(c, c.edi);  // 0009925A push edi
    c.edi = R32(c.esp + 0x14u);  // 0009925B mov edi, [esp+0x14]
    c.esi = c.ecx + 0x4u;  // 0009925F lea esi, [ecx+0x04]
loc_00099262:
    c.eax = R32(c.esi + 0x4u);  // 00099262 mov eax, [esi+0x04]
    c.ecx = R32(c.esi);  // 00099265 mov ecx, [esi]
    Push(c, c.eax);  // 00099267 push eax
    Push(c, c.ecx);  // 00099268 push ecx
    CallAt(c, 0x00099290, 0x0009926E);  // 00099269 call 0x00099290
    FstpF(c, c.edi);  // 0009926E fstp [edi]
    c.esp = c.esp + 0x8u;  // 00099270 add esp, 0x08
    c.edi = c.edi + 0x4u;  // 00099273 add edi, 0x04
    c.esi = c.esi + 0x4u;  // 00099276 add esi, 0x04
    c.ebx = c.ebx - 1u;  // 00099279 dec ebx
    if (c.ebx != 0) goto loc_00099262;  // 0009927A jnz 0x00099262
    c.edi = Pop(c);  // 0009927C pop edi
    c.esi = Pop(c);  // 0009927D pop esi
loc_0009927E:
    c.ebx = Pop(c);  // 0009927E pop ebx
    return Ret(c, 0x8);  // 0009927F ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(00099250) { decomp::exact::FxRange_SampleN(ctx); }

// the stage in ecx
DECOMP_FUNC(000967C0) {
    ctx.eax = decomp::FxEffectStage_Release(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the pool set in ecx
DECOMP_FUNC(0009C120) {
    ctx.eax = decomp::FxPools_Destroy(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the output and the object on the stack
DECOMP_FUNC(0009E420) {
    decomp::FxVec3_ScaledHalfExtent(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the op in ecx, the node and the depth on the stack (ret 8)
DECOMP_FUNC(0009E490) {
    decomp::FxNode_AddToScene(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the format in ecx
DECOMP_FUNC(000A07F0) {
    decomp::FxVertexFormat_Layout(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the range in ecx, the count and the value on the stack (ret 8); one lane
DECOMP_FUNC(000992E0) {
    ctx.eax = decomp::FxRange_WithinN(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 1, 4);
    ctx.esp += 4 + 8;
}

// the vector range in ecx, the count and the value on the stack (ret 8); three lanes
DECOMP_FUNC(00099C90) {
    ctx.eax = decomp::FxRange_WithinN(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 3, 0xC);
    ctx.esp += 4 + 8;
}

// the vector on the stack
DECOMP_FUNC(0009A400) {
    ctx.eax = decomp::FxConstVector_New(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the count and the alignment on the stack
DECOMP_FUNC(0009F1D0) {
    ctx.eax = decomp::FxSystems_New(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the capacity and the count on the stack (ret 8)
DECOMP_FUNC(00029A40) {
    ctx.eax = decomp::FxArray16_New(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the constant in ecx, the count and the value on the stack (ret 8); one lane
DECOMP_FUNC(00099560) {
    ctx.eax = decomp::FxConst_WithinN(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 1);
    ctx.esp += 4 + 8;
}

// the constant vector in ecx, the count and the value on the stack (ret 8); three lanes
DECOMP_FUNC(00099640) {
    ctx.eax = decomp::FxConst_WithinN(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 3);
    ctx.esp += 4 + 8;
}

// the global pool set's (0x909f08) stats reset: a jump into FxPools_ResetStats (0x9bd40, which has no function of
// its own)
DECOMP_FUNC(0009BD80) {
    ctx.ecx = decomp::title_global<uint32_t>(0x00909F08);
    decomp::FxPools_ResetStats(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the op in ecx, the two points on the stack (ret 8)
namespace decomp::exact {
// a segment op (ecx, table 0x7c9390) from two points: the first (+0x10) and the second less the first (+0x20);
// eax the op, ecx the second point, edx the op +0x10, xmm0 the first, xmm1 the difference
static void FxSegmentOp_Init(X86Context& c) {
    Push(c, c.ebp);  // 000A52F0 push ebp
    c.ebp = c.esp;  // 000A52F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A52F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x8u;  // 000A52F6 sub esp, 0x08
    Push(c, c.esi);  // 000A52F9 push esi
    c.eax = c.ecx;  // 000A52FA mov eax, ecx
    c.ecx = R32(c.ebp + 0x8u);  // 000A52FC mov ecx, [ebp+0x08]
    W32(c.eax, 0x7C9390u);  // 000A52FF mov dword ptr [eax], 0x7C9390
    Push(c, c.edi);  // 000A5305 push edi
    c.esi = c.ecx;  // 000A5306 mov esi, ecx
    c.edi = R32(c.esi);  // 000A5308 mov edi, [esi]
    c.edx = c.eax + 0x10u;  // 000A530A lea edx, [eax+0x10]
    W32(c.edx, c.edi);  // 000A530D mov [edx], edi
    c.edi = R32(c.esi + 0x4u);  // 000A530F mov edi, [esi+0x04]
    W32(c.edx + 0x4u, c.edi);  // 000A5312 mov [edx+0x04], edi
    c.edi = R32(c.esi + 0x8u);  // 000A5315 mov edi, [esi+0x08]
    W32(c.edx + 0x8u, c.edi);  // 000A5318 mov [edx+0x08], edi
    c.esi = R32(c.esi + 0xCu);  // 000A531B mov esi, [esi+0x0C]
    W32(c.edx + 0xCu, c.esi);  // 000A531E mov [edx+0x0C], esi
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A5321 movaps xmm0, [ecx]
    c.ecx = R32(c.ebp + 0xCu);  // 000A5324 mov ecx, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A5327 movaps xmm1, [ecx]
    c.edi = Pop(c);  // 000A532A pop edi
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000A532B subps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A532E movups [eax+0x20], xmm1
    c.esi = Pop(c);  // 000A5332 pop esi
    c.esp = c.ebp;  // 000A5333 mov esp, ebp
    c.ebp = Pop(c);  // 000A5335 pop ebp
    return Ret(c, 0x8);  // 000A5336 ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(000A52F0) { decomp::exact::FxSegmentOp_Init(ctx); }

// the pool in ecx
namespace decomp::exact {
// an effect pool (ecx: systems +0, count +4, its pool set +8) released: the set's tags cleared (0x9ba60), each
// system's stub called (0x97190), the systems given back to the allocator (its table +8), the set released (0x9bee0)
// and the global system pool (0x909f64) cleared; eax what the last call leaves
static void FxEffectPool_Release(X86Context& c) {
    Push(c, c.ebx);  // 0009F660 push ebx
    Push(c, c.ebp);  // 0009F661 push ebp
    Push(c, c.esi);  // 0009F662 push esi
    c.esi = c.ecx;  // 0009F663 mov esi, ecx
    c.ebp = c.esi + 0x8u;  // 0009F665 lea ebp, [esi+0x08]
    c.ecx = c.ebp;  // 0009F668 mov ecx, ebp
    CallAt(c, 0x0009BA60, 0x0009F66F);  // 0009F66A call 0x0009BA60
    c.ebx = R32(c.esi);  // 0009F66F mov ebx, [esi]
    c.esi = R32(c.esi + 0x4u);  // 0009F671 mov esi, [esi+0x04]
    if (int32_t(c.esi) <= 0) goto loc_0009F691;  // 0009F676 jle 0x0009F691
    Push(c, c.edi);  // 0009F678 push edi
    c.edi = c.ebx;  // 0009F679 mov edi, ebx
    goto loc_0009F680;  // 0009F67B jmp 0x0009F680
loc_0009F680:
    c.ecx = c.edi;  // 0009F680 mov ecx, edi
    CallAt(c, 0x00097190, 0x0009F687);  // 0009F682 call 0x00097190
    c.edi = c.edi + 0xD0u;  // 0009F687 add edi, 0xD0
    c.esi = c.esi - 1u;  // 0009F68D dec esi
    if (c.esi != 0) goto loc_0009F680;  // 0009F68E jnz 0x0009F680
    c.edi = Pop(c);  // 0009F690 pop edi
loc_0009F691:
    c.ecx = R32(0x8BB760u);  // 0009F691 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 0009F697 mov eax, [ecx]
    Push(c, c.ebx);  // 0009F699 push ebx
    CallAt(c, R32(c.eax + 0x8u), 0x0009F69D);  // 0009F69A call [eax+0x08]
    c.ecx = c.ebp;  // 0009F69D mov ecx, ebp
    CallAt(c, 0x0009BEE0, 0x0009F6A4);  // 0009F69F call 0x0009BEE0
    c.esi = Pop(c);  // 0009F6A4 pop esi
    c.ebp = Pop(c);  // 0009F6A5 pop ebp
    W32(0x909F64u, 0x0u);  // 0009F6A6 mov dword ptr [0x00909F64], 0x00
    c.ebx = Pop(c);  // 0009F6B0 pop ebx
    return Ret(c);  // 0009F6B1 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0009F660) { decomp::exact::FxEffectPool_Release(ctx); }

// the effect in ecx, the name on the stack (ret 4)
namespace decomp::exact {
// an effect's (ecx) name (+0x6c, 0x40 bytes) copied from a string and the rest zeroed; a name of 0x40 bytes or more
// is cut off unterminated
static void FxEffect_SetName(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x4u);  // 00096370 mov edx, [esp+0x04]
    c.eax = 0u;  // 00096374 xor eax, eax
    ua = c.edx;
    Push(c, c.esi);  // 00096378 push esi
    c.esi = c.ecx;  // 00096379 mov esi, ecx
    if (ua == 0) goto loc_0009639C;  // 0009637B jz 0x0009639C
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_0009639C;  // 00096380 jz 0x0009639C
loc_00096382:
    if (int32_t(c.eax) >= int32_t(0x40u)) goto loc_000963B9;  // 00096385 jnl 0x000963B9
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.edx * 1)));  // 00096387 mov cl, byte ptr [eax+edx*1]
    W8(c.eax + c.esi * 1 + 0x6Cu, uint8_t((c.ecx & 0xFF)));  // 0009638A mov byte ptr [eax+esi*1+0x6C], cl
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.edx * 1 + 0x1u)));  // 0009638E mov cl, byte ptr [eax+edx*1+0x01]
    c.eax = c.eax + 1u;  // 00096392 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00096382;  // 00096395 jnz 0x00096382
    if (int32_t(c.eax) >= int32_t(0x40u)) goto loc_000963B9;  // 0009639A jnl 0x000963B9
loc_0009639C:
    c.ecx = 0x40u;  // 0009639C mov ecx, 0x40
    c.ecx = c.ecx - c.eax;  // 000963A1 sub ecx, eax
    c.edx = c.ecx;  // 000963A3 mov edx, ecx
    Push(c, c.edi);  // 000963A5 push edi
    c.ecx = c.ecx >> 2u;  // 000963A6 shr ecx, 0x02
    c.edi = c.eax + c.esi * 1 + 0x6Cu;  // 000963A9 lea edi, [eax+esi*1+0x6C]
    c.eax = 0u;  // 000963AD xor eax, eax
    x86_rep_stos(c, kernel::g_base, 4);  // 000963AF rep stosd
    c.ecx = c.edx;  // 000963B1 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 000963B3 and ecx, 0x03
    x86_rep_stos(c, kernel::g_base, 1);  // 000963B6 rep stosb
    c.edi = Pop(c);  // 000963B8 pop edi
loc_000963B9:
    c.esi = Pop(c);  // 000963B9 pop esi
    return Ret(c, 0x4);  // 000963BA ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00096370) { decomp::exact::FxEffect_SetName(ctx); }

// the system in ecx
namespace decomp::exact {
// a system's (ecx) bounds made empty: +0x60 the largest float (0x7c5000) in each lane, +0x70 its negation (0x7c52d0),
// through a 16-byte aligned local; its vertex format (+0x84) set up (0xa0840); eax the system
static void FxSystem_InitBounds(X86Context& c) {
    Push(c, c.ebp);  // 00097500 push ebp
    c.ebp = c.esp;  // 00097501 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00097503 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 00097506 sub esp, 0x1C
    LoadSS(c, 0, R32(0x7C5000u));  // 00097509 movss xmm0, dword ptr [0x007C5000]
    Push(c, c.esi);  // 00097511 push esi
    c.esi = c.ecx;  // 00097512 mov esi, ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00097514 movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0009751A movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00097520 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00097526 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0009752C movaps xmm0, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esi + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00097531 movups [esi+0x60], xmm0
    { uint32_t ea = (uint32_t)(0x7C52D0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00097535 movaps xmm1, [0x007C52D0]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 0009753C xorps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0009753F movaps [esp+0x10], xmm1
    c.ecx = R32(c.esp + 0x10u);  // 00097544 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 00097548 mov edx, [esp+0x14]
    c.eax = c.esi + 0x70u;  // 0009754C lea eax, [esi+0x70]
    W32(c.eax, c.ecx);  // 0009754F mov [eax], ecx
    c.ecx = R32(c.esp + 0x18u);  // 00097551 mov ecx, [esp+0x18]
    W32(c.eax + 0x4u, c.edx);  // 00097555 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x1Cu);  // 00097558 mov edx, [esp+0x1C]
    W32(c.eax + 0x8u, c.ecx);  // 0009755C mov [eax+0x08], ecx
    c.ecx = c.esi + 0x84u;  // 0009755F lea ecx, [esi+0x84]
    W32(c.eax + 0xCu, c.edx);  // 00097565 mov [eax+0x0C], edx
    CallAt(c, 0x000A0840, 0x0009756D);  // 00097568 call 0x000A0840
    c.eax = c.esi;  // 0009756D mov eax, esi
    c.esi = Pop(c);  // 0009756F pop esi
    c.esp = c.ebp;  // 00097570 mov esp, ebp
    c.ebp = Pop(c);  // 00097572 pop ebp
    return Ret(c);  // 00097573 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00097500) { decomp::exact::FxSystem_InitBounds(ctx); }

// the base, the near and far distances and their alphas on the stack
DECOMP_FUNC(0009DB30) {
    ctx.eax = decomp::FxShader_SetFadeConstant(decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1), decomp::ArgF(ctx, 2),
                                               decomp::ArgF(ctx, 3), decomp::ArgF(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

// the base, the near and far depths on the stack
DECOMP_FUNC(0009DBB0) {
    ctx.eax = decomp::FxShader_SetDepthRangeConstant(decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1), decomp::ArgF(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the op in ecx, the source on the stack (ret 4)
DECOMP_FUNC(0009E1C0) {
    decomp::FxOp1d5_Init(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the emitter set in ecx
namespace decomp::exact {
// an emitter set (ecx: block +4, its words +8, +0xa) destroyed: its emitters freed (0x9f3c0), the global system pool
// (0x909f64) released (0x9f660) and given back to the allocator (its table +8, with the pointer as it then is), the
// block given back with the allocator's flag (0x909948) off around it, and 0x909f60 cleared; eax what the last
// free leaves
static void FxEmitters_Destroy(X86Context& c) {
    Push(c, c.esi);  // 0009F450 push esi
    Push(c, c.edi);  // 0009F451 push edi
    c.esi = c.ecx;  // 0009F452 mov esi, ecx
    CallAt(c, 0x0009F3C0, 0x0009F459);  // 0009F454 call 0x0009F3C0
    c.ecx = R32(0x909F64u);  // 0009F459 mov ecx, [0x00909F64]
    c.edi = 0u;  // 0009F45F xor edi, edi
    if (c.ecx != c.edi) {  // 0009F463 jz 0x0009F47C
        CallAt(c, 0x0009F660, 0x0009F46A);  // 0009F465 call 0x0009F660
        c.ecx = R32(0x8BB760u);  // 0009F46A mov ecx, [0x008BB760]
        c.edx = R32(0x909F64u);  // 0009F470 mov edx, [0x00909F64]
        c.eax = R32(c.ecx);  // 0009F476 mov eax, [ecx]
        Push(c, c.edx);  // 0009F478 push edx
        CallAt(c, R32(c.eax + 0x8u), 0x0009F47C);  // 0009F479 call [eax+0x08]
    }
    if (R32(c.esi + 0x4u) != c.edi) {  // 0009F47F jz 0x0009F4AF
        c.ecx = R32(0x8BB760u);  // 0009F481 mov ecx, [0x008BB760]
        Push(c, c.ebx);  // 0009F487 push ebx
        c.ebx = R32(0x909948u);  // 0009F488 mov ebx, [0x00909948]
        W32(0x909948u, c.edi);  // 0009F48E mov [0x00909948], edi
        c.edx = R32(c.esi + 0x4u);  // 0009F494 mov edx, [esi+0x04]
        c.eax = R32(c.ecx);  // 0009F497 mov eax, [ecx]
        Push(c, c.edx);  // 0009F499 push edx
        CallAt(c, R32(c.eax + 0x8u), 0x0009F49D);  // 0009F49A call [eax+0x08]
        W32(0x909948u, c.ebx);  // 0009F49D mov [0x00909948], ebx
        W32(c.esi + 0x4u, c.edi);  // 0009F4A3 mov [esi+0x04], edi
        W16(c.esi + 0x8u, uint16_t((c.edi & 0xFFFF)));  // 0009F4A6 mov word ptr [esi+0x08], di
        W16(c.esi + 0xAu, uint16_t((c.edi & 0xFFFF)));  // 0009F4AA mov word ptr [esi+0x0A], di
        c.ebx = Pop(c);  // 0009F4AE pop ebx
    }
    W32(0x909F60u, c.edi);  // 0009F4AF mov [0x00909F60], edi
    c.edi = Pop(c);  // 0009F4B5 pop edi
    c.esi = Pop(c);  // 0009F4B6 pop esi
    return Ret(c);  // 0009F4B7 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0009F450) { decomp::exact::FxEmitters_Destroy(ctx); }

// the effect in ecx; the index, the name and three values on the stack (ret 0x14)
namespace decomp::exact {
// an effect's (ecx) emitter entry (its table +0x58, 0x2c bytes each) set: eight words from `name`, then three
// values (+0x20, +0x24, +0x28); eax the table, ecx the last value, edx the one before
static void FxEffect_SetEmitterEntry(X86Context& c) {
    c.eax = R32(c.ecx + 0x58u);  // 00096500 mov eax, [ecx+0x58]
    c.edx = R32(c.esp + 0x8u);  // 00096503 mov edx, [esp+0x08]
    Push(c, c.esi);  // 00096507 push esi
    c.esi = R32(c.esp + 0x8u);  // 00096508 mov esi, [esp+0x08]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x2Cu));  // 0009650C imul esi, esi, 0x2C
    c.eax = c.eax + c.esi;  // 0009650F add eax, esi
    Push(c, c.edi);  // 00096511 push edi
    c.edi = R32(c.edx);  // 00096512 mov edi, [edx]
    W32(c.eax, c.edi);  // 00096514 mov [eax], edi
    c.edi = R32(c.edx + 0x4u);  // 00096516 mov edi, [edx+0x04]
    W32(c.eax + 0x4u, c.edi);  // 00096519 mov [eax+0x04], edi
    c.edi = R32(c.edx + 0x8u);  // 0009651C mov edi, [edx+0x08]
    W32(c.eax + 0x8u, c.edi);  // 0009651F mov [eax+0x08], edi
    c.edi = R32(c.edx + 0xCu);  // 00096522 mov edi, [edx+0x0C]
    W32(c.eax + 0xCu, c.edi);  // 00096525 mov [eax+0x0C], edi
    c.edi = R32(c.edx + 0x10u);  // 00096528 mov edi, [edx+0x10]
    W32(c.eax + 0x10u, c.edi);  // 0009652B mov [eax+0x10], edi
    c.edi = R32(c.edx + 0x14u);  // 0009652E mov edi, [edx+0x14]
    W32(c.eax + 0x14u, c.edi);  // 00096531 mov [eax+0x14], edi
    c.edi = R32(c.edx + 0x18u);  // 00096534 mov edi, [edx+0x18]
    W32(c.eax + 0x18u, c.edi);  // 00096537 mov [eax+0x18], edi
    c.edx = R32(c.edx + 0x1Cu);  // 0009653A mov edx, [edx+0x1C]
    W32(c.eax + 0x1Cu, c.edx);  // 0009653D mov [eax+0x1C], edx
    c.eax = R32(c.ecx + 0x58u);  // 00096540 mov eax, [ecx+0x58]
    c.edx = R32(c.esp + 0x14u);  // 00096543 mov edx, [esp+0x14]
    W32(c.esi + c.eax * 1 + 0x20u, c.edx);  // 00096547 mov [esi+eax*1+0x20], edx
    c.eax = R32(c.ecx + 0x58u);  // 0009654B mov eax, [ecx+0x58]
    c.edx = R32(c.esp + 0x18u);  // 0009654E mov edx, [esp+0x18]
    W32(c.esi + c.eax * 1 + 0x24u, c.edx);  // 00096552 mov [esi+eax*1+0x24], edx
    c.eax = R32(c.ecx + 0x58u);  // 00096556 mov eax, [ecx+0x58]
    c.ecx = R32(c.esp + 0x1Cu);  // 00096559 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 0009655D pop edi
    W32(c.esi + c.eax * 1 + 0x28u, c.ecx);  // 0009655E mov [esi+eax*1+0x28], ecx
    c.esi = Pop(c);  // 00096562 pop esi
    return Ret(c, 0x14);  // 00096563 ret 0x14
}
}  // namespace decomp::exact
DECOMP_FUNC(00096500) { decomp::exact::FxEffect_SetEmitterEntry(ctx); }

// the action in ecx, four values on the stack (ret 0x10)
DECOMP_FUNC(0009C520) {
    decomp::FxAction_Init(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    ctx.esp += 4 + 0x10;
}

// the domain in ecx; an unused value and the output on the stack (ret 8)
namespace decomp::exact {
// a point on a line domain (ecx: start +0x10, direction +0x20): the start plus the direction times a random number
// (seed 0x909f6c: 0x3039 - seed * 0x3e39b193, 31 bits; its top 23 bits as a float in [1, 2), less 1), four lanes
// through 16-byte aligned locals, into `out` with its fourth value kept; eax `out`
static void FxLineDomain_Generate(X86Context& c) {
    Push(c, c.ebp);  // 000A5340 push ebp
    c.ebp = c.esp;  // 000A5341 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A5343 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 000A5346 sub esp, 0x20
    c.edx = R32(0x909F6Cu);  // 000A5349 mov edx, [0x00909F6C]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x3E39B193u));  // 000A534F imul edx, edx, 0x3E39B193
    c.eax = 0x3039u;  // 000A5355 mov eax, 0x3039
    c.eax = c.eax - c.edx;  // 000A535A sub eax, edx
    c.eax = c.eax & 0x7FFFFFFFu;  // 000A535C and eax, 0x7FFFFFFF
    W32(0x909F6Cu, c.eax);  // 000A5361 mov [0x00909F6C], eax
    { uint32_t ea = (uint32_t)(c.ecx + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A5366 movaps xmm1, [ecx+0x20]
    c.eax = c.eax >> 8u;  // 000A536A shr eax, 0x08
    c.eax = c.eax | 0x3F800000u;  // 000A536D or eax, 0x3F800000
    W32(c.esp + 0xCu, c.eax);  // 000A5372 mov [esp+0x0C], eax
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000A5376 movss xmm0, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 000A537C subss xmm0, [0x0083EB20]
    c.ecx = c.ecx + 0x10u;  // 000A5384 add ecx, 0x10
    c.eax = R32(c.ecx);  // 000A5387 mov eax, [ecx]
    c.edx = R32(c.ecx + 0x4u);  // 000A5389 mov edx, [ecx+0x04]
    W32(c.esp + 0x10u, c.eax);  // 000A538C mov [esp+0x10], eax
    c.eax = R32(c.ecx + 0x8u);  // 000A5390 mov eax, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000A5393 mov ecx, [ecx+0x0C]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000A5396 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A539A mulps xmm1, xmm0
    W32(c.esp + 0x18u, c.eax);  // 000A539D mov [esp+0x18], eax
    c.eax = R32(c.ebp + 0xCu);  // 000A53A1 mov eax, [ebp+0x0C]
    W32(c.esp + 0x14u, c.edx);  // 000A53A4 mov [esp+0x14], edx
    W32(c.esp + 0x1Cu, c.ecx);  // 000A53A8 mov [esp+0x1C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A53AC movaps xmm0, [esp+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000A53B1 addps xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0xCu));  // 000A53B4 movss xmm1, dword ptr [eax+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A53B9 movups [eax], xmm0
    W32(c.eax + 0xCu, c.xmm[1].u[0]);  // 000A53BC movss [eax+0x0C], xmm1
    c.esp = c.ebp;  // 000A53C1 mov esp, ebp
    c.ebp = Pop(c);  // 000A53C3 pop ebp
    return Ret(c, 0x8);  // 000A53C4 ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(000A5340) { decomp::exact::FxLineDomain_Generate(ctx); }

// the op in ecx, the source on the stack (ret 4)
DECOMP_FUNC(0009EF00) {
    decomp::FxOp53_Init(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the op in ecx, the source on the stack (ret 4)
DECOMP_FUNC(0009ED10) {
    decomp::FxOpGrid_Init(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the pool in ecx, the address and the tag on the stack (ret 8)
DECOMP_FUNC(0009B710) {
    ctx.eax = decomp::FxPool_SetSlotTag(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the effect in ecx
namespace decomp::exact {
// an effect's (ecx: stages +0x50, count word +0x56, 0x3c bytes each) stage sizes: each stage's vertex format (+0x18)
// collected as in FxEffectStage_CollectFormat, and the sum of each one's vertex size (+0x1c) times its count (+0)
// kept in +0x64; eax what the last add leaves
static void FxEffect_ComputeStageSizes(X86Context& c) {
    Push(c, c.ebx);  // 00096630 push ebx
    Push(c, c.ebp);  // 00096631 push ebp
    Push(c, c.esi);  // 00096632 push esi
    c.ebp = c.ecx;  // 00096633 mov ebp, ecx
    c.esi = R32(c.ebp + 0x50u);  // 00096635 mov esi, [ebp+0x50]
    Push(c, c.edi);  // 00096638 push edi
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + 0x56u)))));  // 00096639 movsx edi, word ptr [ebp+0x56]
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(0x3Cu));  // 0009663D imul edi, edi, 0x3C
    c.ecx = c.esi;  // 00096640 mov ecx, esi
    c.edi = c.edi + c.ecx;  // 00096642 add edi, ecx
    c.ebx = 0u;  // 00096644 xor ebx, ebx
    if (c.esi == c.edi) goto loc_0009668F;  // 00096648 jz 0x0009668F
    c.ebx = c.ebx;  // 0009664A lea ebx, [ebx]
loc_00096650:
    c.ecx = R32(c.esi + 0x14u);  // 00096650 mov ecx, [esi+0x14]
    if (c.ecx != 0) {  // 00096655 jz 0x00096660
        c.eax = c.esi + 0x18u;  // 00096657 lea eax, [esi+0x18]
        Push(c, c.eax);  // 0009665A push eax
        CallAt(c, 0x0009C9B0, 0x00096660);  // 0009665B call 0x0009C9B0
    }
    c.eax = R32(c.esi + 0x10u);  // 00096660 mov eax, [esi+0x10]
    if (c.eax != 0) {  // 00096665 jz 0x00096673
        c.ecx = R32(c.eax + 0x4u);  // 00096667 mov ecx, [eax+0x04]
        Push(c, c.ecx);  // 0009666A push ecx
        c.ecx = c.esi + 0x18u;  // 0009666B lea ecx, [esi+0x18]
        CallAt(c, 0x000A0860, 0x00096673);  // 0009666E call 0x000A0860
    }
    Push(c, 0x600u);  // 00096673 push 0x600
    c.ecx = c.esi + 0x18u;  // 00096678 lea ecx, [esi+0x18]
    CallAt(c, 0x000A0860, 0x00096680);  // 0009667B call 0x000A0860
    c.edx = R32(c.esi + 0x1Cu);  // 00096680 mov edx, [esi+0x1C]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(R32(c.esi)));  // 00096683 imul edx, [esi]
    c.esi = c.esi + 0x3Cu;  // 00096686 add esi, 0x3C
    c.ebx = c.ebx + c.edx;  // 00096689 add ebx, edx
    if (c.esi != c.edi) goto loc_00096650;  // 0009668D jnz 0x00096650
loc_0009668F:
    c.edi = Pop(c);  // 0009668F pop edi
    c.esi = Pop(c);  // 00096690 pop esi
    W32(c.ebp + 0x64u, c.ebx);  // 00096691 mov [ebp+0x64], ebx
    c.ebp = Pop(c);  // 00096694 pop ebp
    c.ebx = Pop(c);  // 00096695 pop ebx
    return Ret(c);  // 00096696 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00096630) { decomp::exact::FxEffect_ComputeStageSizes(ctx); }

// the array in ecx, the count and the value on the stack (ret 8); eax the array
DECOMP_FUNC(0009C5A0) {
    const uint32_t array = ctx.ecx;
    decomp::FxPtrArray_InitFill(array, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.eax = array;
    ctx.esp += 4 + 8;
}

// the effect in ecx, the name on the stack (ret 4); eax the effect
namespace decomp::exact {
// an effect (ecx) set up: +0x40 the lanes of 0x7c50e0 (through locals) with 1 last, its stage and emitter arrays
// (+0x50, +0x58) and +0x64 cleared, +0x68 0x40, its matrix set up (0x1c140), its name set (0x96370) and +0xac to
// +0xc0 cleared; eax the effect
static void FxEffect_Init(X86Context& c) {
    { uint32_t ea = (uint32_t)(0x7C50E0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00096C20 movaps xmm0, [0x007C50E0]
    c.esp = c.esp - 0x10u;  // 00096C27 sub esp, 0x10
    Push(c, c.esi);  // 00096C2A push esi
    c.esi = c.ecx;  // 00096C2B mov esi, ecx
    c.eax = c.esp + 0x4u;  // 00096C2D lea eax, [esp+0x04]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00096C31 movups [eax], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 00096C34 movss xmm0, dword ptr [esp+0x04]
    W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 00096C3A movss [esi+0x40], xmm0
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00096C3F movss xmm0, dword ptr [esp+0x08]
    W32(c.esi + 0x44u, c.xmm[0].u[0]);  // 00096C45 movss [esi+0x44], xmm0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00096C4A movss xmm0, dword ptr [esp+0x0C]
    W32(c.esi + 0x48u, c.xmm[0].u[0]);  // 00096C50 movss [esi+0x48], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00096C55 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esi + 0x4Cu, c.xmm[0].u[0]);  // 00096C5D movss [esi+0x4C], xmm0
    Push(c, c.edi);  // 00096C62 push edi
    c.edi = 0u;  // 00096C63 xor edi, edi
    W32(c.esi + 0x50u, c.edi);  // 00096C65 mov [esi+0x50], edi
    W16(c.esi + 0x54u, uint16_t((c.edi & 0xFFFF)));  // 00096C68 mov word ptr [esi+0x54], di
    W16(c.esi + 0x56u, uint16_t((c.edi & 0xFFFF)));  // 00096C6C mov word ptr [esi+0x56], di
    W32(c.esi + 0x58u, c.edi);  // 00096C70 mov [esi+0x58], edi
    W16(c.esi + 0x5Cu, uint16_t((c.edi & 0xFFFF)));  // 00096C73 mov word ptr [esi+0x5C], di
    W16(c.esi + 0x5Eu, uint16_t((c.edi & 0xFFFF)));  // 00096C77 mov word ptr [esi+0x5E], di
    Push(c, c.esi);  // 00096C7B push esi
    W32(c.esi + 0x64u, c.edi);  // 00096C7C mov [esi+0x64], edi
    W32(c.esi + 0x68u, 0x40u);  // 00096C7F mov dword ptr [esi+0x68], 0x40
    CallAt(c, 0x0001C140, 0x00096C8B);  // 00096C86 call 0x0001C140
    c.ecx = R32(c.esp + 0x20u);  // 00096C8B mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 00096C8F add esp, 0x04
    Push(c, c.ecx);  // 00096C92 push ecx
    c.ecx = c.esi;  // 00096C93 mov ecx, esi
    CallAt(c, 0x00096370, 0x00096C9A);  // 00096C95 call 0x00096370
    W32(c.esi + 0xACu, c.edi);  // 00096C9A mov [esi+0xAC], edi
    W32(c.esi + 0xB0u, c.edi);  // 00096CA0 mov [esi+0xB0], edi
    W32(c.esi + 0xB4u, c.edi);  // 00096CA6 mov [esi+0xB4], edi
    W32(c.esi + 0xB8u, c.edi);  // 00096CAC mov [esi+0xB8], edi
    W32(c.esi + 0xBCu, c.edi);  // 00096CB2 mov [esi+0xBC], edi
    W32(c.esi + 0xC0u, c.edi);  // 00096CB8 mov [esi+0xC0], edi
    c.edi = Pop(c);  // 00096CBE pop edi
    c.eax = c.esi;  // 00096CBF mov eax, esi
    c.esi = Pop(c);  // 00096CC1 pop esi
    c.esp = c.esp + 0x10u;  // 00096CC2 add esp, 0x10
    return Ret(c, 0x4);  // 00096CC5 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00096C20) { decomp::exact::FxEffect_Init(ctx); }

// the source record's address on the stack
namespace decomp::exact {
// a 0x31 op (0x14 bytes of the allocator, its table +4, aligned 16) made from a source record (the argument points to
// its address): the record's words gathered in a local block as the game's code leaves it (+0 the record's +0x14,
// +4 its +4, ...) and the op set up from it (0x9ccd0); 0 when out of memory
static void FxRenderer_NewOp31(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x18u;  // 000985D0 sub esp, 0x18
    c.eax = R32(c.esp + 0x1Cu);  // 000985D3 mov eax, [esp+0x1C]
    c.eax = R32(c.eax);  // 000985D7 mov eax, [eax]
    W32(c.esp, 0x0u);  // 000985D9 mov dword ptr [esp], 0x00
    W32(c.esp + 0x4u, 0x0u);  // 000985E0 mov dword ptr [esp+0x04], 0x00
    c.edx = c.eax;  // 000985E8 mov edx, eax
    c.ecx = R32(c.edx);  // 000985EA mov ecx, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 000985EC mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000985F0 mov ecx, [edx+0x04]
    Push(c, c.edi);  // 000985F3 push edi
    c.edi = R32(c.edx + 0x8u);  // 000985F4 mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000985F7 mov edx, [edx+0x0C]
    W32(c.esp + 0x8u, c.ecx);  // 000985FA mov [esp+0x08], ecx
    c.eax = c.eax + 0x10u;  // 000985FE add eax, 0x10
    W32(c.esp + 0x18u, c.edx);  // 00098601 mov [esp+0x18], edx
    c.ecx = c.eax;  // 00098605 mov ecx, eax
    c.edx = R32(c.ecx);  // 00098607 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 00098609 mov eax, [ecx+0x04]
    W32(c.esp + 0xCu, c.edx);  // 0009860C mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x8u);  // 00098610 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00098613 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 00098616 mov [esp+0x18], ecx
    c.ecx = R32(0x8BB760u);  // 0009861A mov ecx, [0x008BB760]
    Push(c, 0x10u);  // 00098620 push 0x10
    W32(c.esp + 0x18u, c.edi);  // 00098622 mov [esp+0x18], edi
    W32(c.esp + 0x18u, c.edx);  // 00098626 mov [esp+0x18], edx
    W32(c.esp + 0x8u, c.eax);  // 0009862A mov [esp+0x08], eax
    c.edx = R32(c.ecx);  // 0009862E mov edx, [ecx]
    Push(c, 0x14u);  // 00098630 push 0x14
    CallAt(c, R32(c.edx + 0x4u), 0x00098635);  // 00098632 call [edx+0x04]
    ua = c.eax;
    c.edi = Pop(c);  // 00098637 pop edi
    if (ua != 0) {  // 00098638 jz 0x00098649
        c.ecx = c.esp;  // 0009863A lea ecx, [esp]
        Push(c, c.ecx);  // 0009863D push ecx
        c.ecx = c.eax;  // 0009863E mov ecx, eax
        CallAt(c, 0x0009CCD0, 0x00098645);  // 00098640 call 0x0009CCD0
        c.esp = c.esp + 0x18u;  // 00098645 add esp, 0x18
        return Ret(c);  // 00098648 ret
    }
    c.eax = 0u;  // 00098649 xor eax, eax
    c.esp = c.esp + 0x18u;  // 0009864B add esp, 0x18
    return Ret(c);  // 0009864E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000985D0) { decomp::exact::FxRenderer_NewOp31(ctx); }

// the op in ecx; an unused value, the colour and two unused values on the stack (ret 0x10)
namespace decomp::exact {
// an op's (ecx) colour (four floats at `at`) from a packed colour: each byte as a float divided by 255 (0x83eb8c),
// through a 16-byte aligned local; ecx the colour's address, eax and edx its last two values' bits, xmm0 and xmm2
// 255 in each lane, xmm1 the colour
static void FxOp_SetColor(X86Context& c) {
    Push(c, c.ebp);  // 00099100 push ebp
    c.ebp = c.esp;  // 00099101 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00099103 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00099106 sub esp, 0x10
    c.eax = uint32_t(R8(c.ebp + 0xCu));  // 00099109 movzx eax, byte ptr [ebp+0x0C]
    c.edx = R32(c.ebp + 0xCu);  // 0009910D mov edx, [ebp+0x0C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00099110 cvtsi2ss xmm0, eax
    c.eax = R32(c.ebp + 0xCu);  // 00099114 mov eax, [ebp+0x0C]
    c.edx = c.edx >> 8u;  // 00099117 shr edx, 0x08
    c.edx = (c.edx & 0xFF);  // 0009911A movzx edx, dl
    W32(c.esp, c.xmm[0].u[0]);  // 0009911D movss [esp], xmm0
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00099122 cvtsi2ss xmm0, edx
    c.edx = R32(c.ebp + 0xCu);  // 00099126 mov edx, [ebp+0x0C]
    c.eax = c.eax >> 16u;  // 00099129 shr eax, 0x10
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0009912C movss [esp+0x04], xmm0
    c.eax = (c.eax & 0xFF);  // 00099132 movzx eax, al
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00099135 cvtsi2ss xmm0, eax
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00099139 movss [esp+0x08], xmm0
    c.edx = c.edx >> 24u;  // 0009913F shr edx, 0x18
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00099142 cvtsi2ss xmm0, edx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00099146 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x83EB8Cu));  // 0009914C movss xmm0, dword ptr [0x0083EB8C]
    c.eax = c.esp;  // 00099154 lea eax, [esp]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00099157 movups xmm1, [eax]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0009915A shufps xmm0, xmm0, 0x00
    c.xmm[2] = c.xmm[0];  // 0009915E movaps xmm2, xmm0
    c.edx = c.esp;  // 00099161 lea edx, [esp]
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 00099164 shufps xmm2, xmm0, 0x00
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a / b; } }  // 00099168 divps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0009916B movups [edx], xmm1
    c.eax = R32(c.esp);  // 0009916E mov eax, [esp]
    c.edx = R32(c.esp + 0x4u);  // 00099171 mov edx, [esp+0x04]
    c.ecx = c.ecx + 0x14u;  // 00099175 add ecx, 0x14
    W32(c.ecx, c.eax);  // 00099178 mov [ecx], eax
    c.eax = R32(c.esp + 0x8u);  // 0009917A mov eax, [esp+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0009917E mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0xCu);  // 00099181 mov edx, [esp+0x0C]
    W32(c.ecx + 0x8u, c.eax);  // 00099185 mov [ecx+0x08], eax
    W32(c.ecx + 0xCu, c.edx);  // 00099188 mov [ecx+0x0C], edx
    c.esp = c.ebp;  // 0009918B mov esp, ebp
    c.ebp = Pop(c);  // 0009918D pop ebp
    return Ret(c, 0x10);  // 0009918E ret 0x10
}
}  // namespace decomp::exact
DECOMP_FUNC(00099100) { decomp::exact::FxOp_SetColor(ctx); }

namespace decomp::exact {
static void FxOp_SetColor_000991A0(X86Context& c) {
    Push(c, c.ebp);  // 000991A0 push ebp
    c.ebp = c.esp;  // 000991A1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000991A3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000991A6 sub esp, 0x10
    c.eax = uint32_t(R8(c.ebp + 0xCu));  // 000991A9 movzx eax, byte ptr [ebp+0x0C]
    c.edx = R32(c.ebp + 0xCu);  // 000991AD mov edx, [ebp+0x0C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 000991B0 cvtsi2ss xmm0, eax
    c.eax = R32(c.ebp + 0xCu);  // 000991B4 mov eax, [ebp+0x0C]
    c.edx = c.edx >> 8u;  // 000991B7 shr edx, 0x08
    c.edx = (c.edx & 0xFF);  // 000991BA movzx edx, dl
    W32(c.esp, c.xmm[0].u[0]);  // 000991BD movss [esp], xmm0
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 000991C2 cvtsi2ss xmm0, edx
    c.edx = R32(c.ebp + 0xCu);  // 000991C6 mov edx, [ebp+0x0C]
    c.eax = c.eax >> 16u;  // 000991C9 shr eax, 0x10
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 000991CC movss [esp+0x04], xmm0
    c.eax = (c.eax & 0xFF);  // 000991D2 movzx eax, al
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 000991D5 cvtsi2ss xmm0, eax
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 000991D9 movss [esp+0x08], xmm0
    c.edx = c.edx >> 24u;  // 000991DF shr edx, 0x18
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 000991E2 cvtsi2ss xmm0, edx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000991E6 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x83EB8Cu));  // 000991EC movss xmm0, dword ptr [0x0083EB8C]
    c.eax = c.esp;  // 000991F4 lea eax, [esp]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000991F7 movups xmm1, [eax]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000991FA shufps xmm0, xmm0, 0x00
    c.xmm[2] = c.xmm[0];  // 000991FE movaps xmm2, xmm0
    c.edx = c.esp;  // 00099201 lea edx, [esp]
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 00099204 shufps xmm2, xmm0, 0x00
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a / b; } }  // 00099208 divps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0009920B movups [edx], xmm1
    c.eax = R32(c.esp);  // 0009920E mov eax, [esp]
    c.edx = R32(c.esp + 0x4u);  // 00099211 mov edx, [esp+0x04]
    c.ecx = c.ecx + 0x24u;  // 00099215 add ecx, 0x24
    W32(c.ecx, c.eax);  // 00099218 mov [ecx], eax
    c.eax = R32(c.esp + 0x8u);  // 0009921A mov eax, [esp+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0009921E mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0xCu);  // 00099221 mov edx, [esp+0x0C]
    W32(c.ecx + 0x8u, c.eax);  // 00099225 mov [ecx+0x08], eax
    W32(c.ecx + 0xCu, c.edx);  // 00099228 mov [ecx+0x0C], edx
    c.esp = c.ebp;  // 0009922B mov esp, ebp
    c.ebp = Pop(c);  // 0009922D pop ebp
    return Ret(c, 0x10);  // 0009922E ret 0x10
}
}  // namespace decomp::exact
DECOMP_FUNC(000991A0) { decomp::exact::FxOp_SetColor_000991A0(ctx); }

// the pool set in ecx, the address and the tag on the stack (ret 8)
DECOMP_FUNC(0009BCE0) {
    ctx.eax = decomp::FxPools_SetSlotTag(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the set in ecx, the count on the stack (ret 4); eax the set
namespace decomp::exact {
// an emitter set (ecx) set up for `count` emitters: made the current one (0x909f60), its count (+0) and its pointer
// vector (+4) reserved (0x9f4c0); the global system pool (0x2c bytes of the allocator, 0x909f64) made: its pool
// (+8) set up (0x9b6e0), `count` systems (0x9f1d0, aligned 16; +0, count +4) and their slots (0x9b9d0); eax the set
static void FxEmitters_Init(X86Context& c) {
    Push(c, c.ebx);  // 0009F250 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0009F251 mov ebx, [esp+0x08]
    Push(c, c.ebp);  // 0009F255 push ebp
    Push(c, c.esi);  // 0009F256 push esi
    Push(c, c.edi);  // 0009F257 push edi
    c.edi = c.ecx;  // 0009F258 mov edi, ecx
    W32(0x909F60u, c.edi);  // 0009F25A mov [0x00909F60], edi
    c.ecx = c.edi + 0x4u;  // 0009F260 lea ecx, [edi+0x04]
    c.ebp = 0u;  // 0009F263 xor ebp, ebp
    W32(c.ecx, c.ebp);  // 0009F265 mov [ecx], ebp
    W16(c.ecx + 0x4u, uint16_t((c.ebp & 0xFFFF)));  // 0009F267 mov word ptr [ecx+0x04], bp
    W16(c.ecx + 0x6u, uint16_t((c.ebp & 0xFFFF)));  // 0009F26B mov word ptr [ecx+0x06], bp
    Push(c, c.ebx);  // 0009F26F push ebx
    W32(c.edi, c.ebx);  // 0009F270 mov [edi], ebx
    CallAt(c, 0x0009F4C0, 0x0009F277);  // 0009F272 call 0x0009F4C0
    c.ecx = R32(0x8BB760u);  // 0009F277 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 0009F27D mov eax, [ecx]
    Push(c, 0x4u);  // 0009F27F push 0x04
    Push(c, 0x2Cu);  // 0009F281 push 0x2C
    CallAt(c, R32(c.eax + 0x4u), 0x0009F286);  // 0009F283 call [eax+0x04]
    c.esi = c.eax;  // 0009F286 mov esi, eax
    if (c.esi != c.ebp) {  // 0009F28A jz 0x0009F2BC
        c.ebp = c.esi + 0x8u;  // 0009F28C lea ebp, [esi+0x08]
        Push(c, 0x0u);  // 0009F28F push 0x00
        c.ecx = c.ebp;  // 0009F291 mov ecx, ebp
        W32(0x909F64u, c.esi);  // 0009F293 mov [0x00909F64], esi
        CallAt(c, 0x0009B6E0, 0x0009F29E);  // 0009F299 call 0x0009B6E0
        Push(c, 0x10u);  // 0009F29E push 0x10
        Push(c, c.ebx);  // 0009F2A0 push ebx
        W32(c.esi + 0x4u, c.ebx);  // 0009F2A1 mov [esi+0x04], ebx
        CallAt(c, 0x0009F1D0, 0x0009F2A9);  // 0009F2A4 call 0x0009F1D0
        c.esp = c.esp + 0x8u;  // 0009F2A9 add esp, 0x08
        Push(c, c.eax);  // 0009F2AC push eax
        Push(c, 0xD0u);  // 0009F2AD push 0xD0
        Push(c, c.ebx);  // 0009F2B2 push ebx
        c.ecx = c.ebp;  // 0009F2B3 mov ecx, ebp
        W32(c.esi, c.eax);  // 0009F2B5 mov [esi], eax
        CallAt(c, 0x0009B9D0, 0x0009F2BC);  // 0009F2B7 call 0x0009B9D0
    }
    c.eax = c.edi;  // 0009F2BC mov eax, edi
    c.edi = Pop(c);  // 0009F2BE pop edi
    c.esi = Pop(c);  // 0009F2BF pop esi
    c.ebp = Pop(c);  // 0009F2C0 pop ebp
    c.ebx = Pop(c);  // 0009F2C1 pop ebx
    return Ret(c, 0x4);  // 0009F2C2 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(0009F250) { decomp::exact::FxEmitters_Init(ctx); }

// the vector in ecx
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// a pointer vector (ecx: data +0, words +4, +6) emptied: each object deleted (its table +0xc with 0) and given back
// to the allocator (its table +8), +8 cleared, the data given back with the allocator's flag (0x909948) off around
// it; eax 0
static void apsPtrVector_DeleteAll(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0009CA90 push ebx
    Push(c, c.ebp);  // 0009CA91 push ebp
    c.ebx = c.ecx;  // 0009CA92 mov ebx, ecx
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x6u)))));  // 0009CA94 movsx eax, word ptr [ebx+0x06]
    Push(c, c.esi);  // 0009CA98 push esi
    Push(c, c.edi);  // 0009CA99 push edi
    c.edi = R32(c.ebx);  // 0009CA9A mov edi, [ebx]
    c.ebp = c.edi + c.eax * 4;  // 0009CA9C lea ebp, [edi+eax*4]
    if (c.edi == c.ebp) goto loc_0009CAC5;  // 0009CAA1 jz 0x0009CAC5
loc_0009CAA3:
    c.esi = R32(c.edi);  // 0009CAA3 mov esi, [edi]
    if (c.esi != 0) {  // 0009CAA7 jz 0x0009CABE
        c.edx = R32(c.esi);  // 0009CAA9 mov edx, [esi]
        Push(c, 0x0u);  // 0009CAAB push 0x00
        c.ecx = c.esi;  // 0009CAAD mov ecx, esi
        CallAt(c, R32(c.edx + 0xCu), 0x0009CAB2);  // 0009CAAF call [edx+0x0C]
        c.ecx = R32(0x8BB760u);  // 0009CAB2 mov ecx, [0x008BB760]
        c.eax = R32(c.ecx);  // 0009CAB8 mov eax, [ecx]
        Push(c, c.esi);  // 0009CABA push esi
        CallAt(c, R32(c.eax + 0x8u), 0x0009CABE);  // 0009CABB call [eax+0x08]
    }
    c.edi = c.edi + 0x4u;  // 0009CABE add edi, 0x04
    if (c.edi != c.ebp) goto loc_0009CAA3;  // 0009CAC3 jnz 0x0009CAA3
loc_0009CAC5:
    c.ecx = R32(c.ebx);  // 0009CAC5 mov ecx, [ebx]
    c.eax = 0u;  // 0009CAC7 xor eax, eax
    ua = c.ecx; ub = c.eax;
    W32(c.ebx + 0x8u, c.eax);  // 0009CACB mov [ebx+0x08], eax
    if (ua != ub) {  // 0009CACE jz 0x0009CAFB
        c.esi = R32(0x909948u);  // 0009CAD0 mov esi, [0x00909948]
        c.ecx = R32(0x8BB760u);  // 0009CAD6 mov ecx, [0x008BB760]
        W32(0x909948u, c.eax);  // 0009CADC mov [0x00909948], eax
        c.eax = R32(c.ebx);  // 0009CAE1 mov eax, [ebx]
        c.edx = R32(c.ecx);  // 0009CAE3 mov edx, [ecx]
        Push(c, c.eax);  // 0009CAE5 push eax
        CallAt(c, R32(c.edx + 0x8u), 0x0009CAE9);  // 0009CAE6 call [edx+0x08]
        c.eax = 0u;  // 0009CAE9 xor eax, eax
        W32(0x909948u, c.esi);  // 0009CAEB mov [0x00909948], esi
        W32(c.ebx, c.eax);  // 0009CAF1 mov [ebx], eax
        W16(c.ebx + 0x4u, uint16_t((c.eax & 0xFFFF)));  // 0009CAF3 mov word ptr [ebx+0x04], ax
        W16(c.ebx + 0x6u, uint16_t((c.eax & 0xFFFF)));  // 0009CAF7 mov word ptr [ebx+0x06], ax
    }
    c.edi = Pop(c);  // 0009CAFB pop edi
    c.esi = Pop(c);  // 0009CAFC pop esi
    c.ebp = Pop(c);  // 0009CAFD pop ebp
    c.ebx = Pop(c);  // 0009CAFE pop ebx
    return Ret(c);  // 0009CAFF ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0009CA90) { decomp::exact::apsPtrVector_DeleteAll(ctx); }

// the domain in ecx; an unused value and the point on the stack (ret 8)
namespace decomp::exact {
// whether a point lies inside a sphere domain (ecx: centre +0x10, radius +0x1c): the centre less the point (the point
// with its first value again as the fourth, both through 16-byte aligned locals) squared and summed against the
// radius squared; with `axis` 1 or 2, a point whose centre-to-point difference along y or z is above 0 is outside.
// edx the centre's third value, xmm0 to xmm2 as the code leaves them
static void FxSphereDomain_WithinAxis(X86Context& c) {
    Push(c, c.ebp);  // 000A4F20 push ebp
    c.ebp = c.esp;  // 000A4F21 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A4F23 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 000A4F26 sub esp, 0x20
    c.eax = c.ecx + 0x10u;  // 000A4F29 lea eax, [ecx+0x10]
    c.edx = R32(c.eax);  // 000A4F2C mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 000A4F2E mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x4u);  // 000A4F32 mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 000A4F35 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 000A4F39 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A4F3C mov eax, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 000A4F3F mov [esp+0x1C], eax
    c.eax = R32(c.ebp + 0xCu);  // 000A4F43 mov eax, [ebp+0x0C]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 000A4F46 movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 0, R32(c.eax));  // 000A4F4B movss xmm0, dword ptr [eax]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 000A4F4F movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 000A4F55 movss xmm1, dword ptr [eax+0x04]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000A4F5A movss [esp+0x0C], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 000A4F60 movss [esp], xmm0
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 000A4F65 movss [esp+0x04], xmm1
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A4F6B movaps xmm0, [esp]
    c.xmm[1] = c.xmm[0];  // 000A4F6F movaps xmm1, xmm0
    W32(c.esp + 0x18u, c.edx);  // 000A4F72 mov [esp+0x18], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A4F76 movaps xmm0, [esp+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000A4F7B subps xmm0, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A4F7E mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 000A4F81 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000A4F84 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 000A4F88 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000A4F8B shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A4F8F addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A4F93 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A4F97 movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x1Cu));  // 000A4F9C movss xmm0, dword ptr [ecx+0x1C]
    c.xmm[1] = c.xmm[0];  // 000A4FA1 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000A4FA4 mulss xmm1, xmm0
    if (c.xmm[1].f[0] > F(c.esp + 0x10u)) {  // 000A4FAD jbe 0x000A4FBA
        c.eax = 0x1u;  // 000A4FAF mov eax, 0x01
        c.esp = c.ebp;  // 000A4FB4 mov esp, ebp
        c.ebp = Pop(c);  // 000A4FB6 pop ebp
        return Ret(c, 0x8);  // 000A4FB7 ret 0x08
    }
    c.eax = 0u;  // 000A4FBA xor eax, eax
    c.esp = c.ebp;  // 000A4FBC mov esp, ebp
    c.ebp = Pop(c);  // 000A4FBE pop ebp
    return Ret(c, 0x8);  // 000A4FBF ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(000A4F20) { decomp::exact::FxSphereDomain_WithinAxis(ctx); }

namespace decomp::exact {
static void FxSphereDomain_WithinAxis_000A5240(X86Context& c) {
    Push(c, c.ebp);  // 000A5240 push ebp
    c.ebp = c.esp;  // 000A5241 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A5243 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 000A5246 sub esp, 0x20
    c.eax = c.ecx + 0x10u;  // 000A5249 lea eax, [ecx+0x10]
    c.edx = R32(c.eax);  // 000A524C mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 000A524E mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x4u);  // 000A5252 mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 000A5255 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 000A5259 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A525C mov eax, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 000A525F mov [esp+0x1C], eax
    c.eax = R32(c.ebp + 0xCu);  // 000A5263 mov eax, [ebp+0x0C]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 000A5266 movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 0, R32(c.eax));  // 000A526B movss xmm0, dword ptr [eax]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 000A526F movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 000A5275 movss xmm1, dword ptr [eax+0x04]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000A527A movss [esp+0x0C], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 000A5280 movss [esp], xmm0
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 000A5285 movss [esp+0x04], xmm1
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A528B movaps xmm0, [esp]
    c.xmm[1] = c.xmm[0];  // 000A528F movaps xmm1, xmm0
    W32(c.esp + 0x18u, c.edx);  // 000A5292 mov [esp+0x18], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A5296 movaps xmm0, [esp+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000A529B subps xmm0, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A529E mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 000A52A1 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000A52A4 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 000A52A8 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000A52AB shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A52AF addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A52B3 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A52B7 movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x1Cu));  // 000A52BC movss xmm0, dword ptr [ecx+0x1C]
    c.xmm[1] = c.xmm[0];  // 000A52C1 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000A52C4 mulss xmm1, xmm0
    if (c.xmm[1].f[0] > F(c.esp + 0x10u)) {  // 000A52CD jbe 0x000A52DA
        c.eax = 0x1u;  // 000A52CF mov eax, 0x01
        c.esp = c.ebp;  // 000A52D4 mov esp, ebp
        c.ebp = Pop(c);  // 000A52D6 pop ebp
        return Ret(c, 0x8);  // 000A52D7 ret 0x08
    }
    c.eax = 0u;  // 000A52DA xor eax, eax
    c.esp = c.ebp;  // 000A52DC mov esp, ebp
    c.ebp = Pop(c);  // 000A52DE pop ebp
    return Ret(c, 0x8);  // 000A52DF ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(000A5240) { decomp::exact::FxSphereDomain_WithinAxis_000A5240(ctx); }

// the y and z hemispheres
namespace decomp::exact {
static void FxSphereDomain_WithinAxis_000A5020(X86Context& c) {
    Push(c, c.ebp);  // 000A5020 push ebp
    c.ebp = c.esp;  // 000A5021 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A5023 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 000A5026 sub esp, 0x20
    c.eax = c.ecx + 0x10u;  // 000A5029 lea eax, [ecx+0x10]
    c.edx = R32(c.eax);  // 000A502C mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 000A502E mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x4u);  // 000A5032 mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 000A5035 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 000A5039 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A503C mov eax, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 000A503F mov [esp+0x1C], eax
    c.eax = R32(c.ebp + 0xCu);  // 000A5043 mov eax, [ebp+0x0C]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 000A5046 movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 0, R32(c.eax));  // 000A504B movss xmm0, dword ptr [eax]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 000A504F movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 000A5055 movss xmm1, dword ptr [eax+0x04]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000A505A movss [esp+0x0C], xmm0
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 000A5060 movss [esp+0x04], xmm1
    W32(c.esp, c.xmm[0].u[0]);  // 000A5066 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A506B movaps xmm0, [esp]
    c.xmm[1] = c.xmm[0];  // 000A506F movaps xmm1, xmm0
    W32(c.esp + 0x18u, c.edx);  // 000A5072 mov [esp+0x18], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A5076 movaps xmm0, [esp+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000A507B subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A507E movaps [esp+0x10], xmm0
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 000A5083 movss xmm1, dword ptr [esp+0x14]
    if (c.xmm[1].f[0] > F(0x83EAFCu)) goto loc_000A50CE;  // 000A5090 jnbe 0x000A50CE
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A5092 mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 000A5095 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000A5098 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 000A509C movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000A509F shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A50A3 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A50A7 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A50AB movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x1Cu));  // 000A50B0 movss xmm0, dword ptr [ecx+0x1C]
    c.xmm[1] = c.xmm[0];  // 000A50B5 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000A50B8 mulss xmm1, xmm0
    if (!(c.xmm[1].f[0] > F(c.esp + 0x10u))) goto loc_000A50CE;  // 000A50C1 jbe 0x000A50CE
    c.eax = 0x1u;  // 000A50C3 mov eax, 0x01
    c.esp = c.ebp;  // 000A50C8 mov esp, ebp
    c.ebp = Pop(c);  // 000A50CA pop ebp
    return Ret(c, 0x8);  // 000A50CB ret 0x08
loc_000A50CE:
    c.eax = 0u;  // 000A50CE xor eax, eax
    c.esp = c.ebp;  // 000A50D0 mov esp, ebp
    c.ebp = Pop(c);  // 000A50D2 pop ebp
    return Ret(c, 0x8);  // 000A50D3 ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(000A5020) { decomp::exact::FxSphereDomain_WithinAxis_000A5020(ctx); }

namespace decomp::exact {
static void FxSphereDomain_WithinAxis_000A5130(X86Context& c) {
    Push(c, c.ebp);  // 000A5130 push ebp
    c.ebp = c.esp;  // 000A5131 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A5133 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 000A5136 sub esp, 0x20
    c.eax = c.ecx + 0x10u;  // 000A5139 lea eax, [ecx+0x10]
    c.edx = R32(c.eax);  // 000A513C mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 000A513E mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x4u);  // 000A5142 mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 000A5145 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 000A5149 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A514C mov eax, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 000A514F mov [esp+0x1C], eax
    c.eax = R32(c.ebp + 0xCu);  // 000A5153 mov eax, [ebp+0x0C]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 000A5156 movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 0, R32(c.eax));  // 000A515B movss xmm0, dword ptr [eax]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 000A515F movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 000A5165 movss xmm1, dword ptr [eax+0x04]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000A516A movss [esp+0x0C], xmm0
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 000A5170 movss [esp+0x04], xmm1
    W32(c.esp, c.xmm[0].u[0]);  // 000A5176 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A517B movaps xmm0, [esp]
    c.xmm[1] = c.xmm[0];  // 000A517F movaps xmm1, xmm0
    W32(c.esp + 0x18u, c.edx);  // 000A5182 mov [esp+0x18], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A5186 movaps xmm0, [esp+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000A518B subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A518E movaps [esp+0x10], xmm0
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 000A5193 movss xmm1, dword ptr [esp+0x18]
    if (c.xmm[1].f[0] > F(0x83EAFCu)) goto loc_000A51DE;  // 000A51A0 jnbe 0x000A51DE
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A51A2 mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 000A51A5 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000A51A8 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 000A51AC movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000A51AF shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A51B3 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A51B7 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A51BB movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x1Cu));  // 000A51C0 movss xmm0, dword ptr [ecx+0x1C]
    c.xmm[1] = c.xmm[0];  // 000A51C5 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000A51C8 mulss xmm1, xmm0
    if (!(c.xmm[1].f[0] > F(c.esp + 0x10u))) goto loc_000A51DE;  // 000A51D1 jbe 0x000A51DE
    c.eax = 0x1u;  // 000A51D3 mov eax, 0x01
    c.esp = c.ebp;  // 000A51D8 mov esp, ebp
    c.ebp = Pop(c);  // 000A51DA pop ebp
    return Ret(c, 0x8);  // 000A51DB ret 0x08
loc_000A51DE:
    c.eax = 0u;  // 000A51DE xor eax, eax
    c.esp = c.ebp;  // 000A51E0 mov esp, ebp
    c.ebp = Pop(c);  // 000A51E2 pop ebp
    return Ret(c, 0x8);  // 000A51E3 ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(000A5130) { decomp::exact::FxSphereDomain_WithinAxis_000A5130(ctx); }

// the count on the stack (ret 4)
namespace decomp::exact {
// an emitter table of `count` entries (0x2c bytes each) from the allocator (its table +4, the allocator's flag
// 0x909948 off around it), each entry cleared; 0 when out of memory, ecx and edx the end otherwise
static void FxEmitterTable_New(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x8BB760u);  // 00096D70 mov ecx, [0x008BB760]
    Push(c, c.ebx);  // 00096D76 push ebx
    Push(c, c.esi);  // 00096D77 push esi
    c.esi = R32(c.esp + 0xCu);  // 00096D78 mov esi, [esp+0x0C]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x2Cu));  // 00096D7C imul esi, esi, 0x2C
    Push(c, c.edi);  // 00096D7F push edi
    c.edi = R32(0x909948u);  // 00096D80 mov edi, [0x00909948]
    c.ebx = 0u;  // 00096D86 xor ebx, ebx
    Push(c, 0x4u);  // 00096D88 push 0x04
    W32(0x909948u, c.ebx);  // 00096D8A mov [0x00909948], ebx
    c.eax = R32(c.ecx);  // 00096D90 mov eax, [ecx]
    Push(c, c.esi);  // 00096D92 push esi
    CallAt(c, R32(c.eax + 0x4u), 0x00096D96);  // 00096D93 call [eax+0x04]
    ua = c.eax; ub = c.ebx;
    W32(0x909948u, c.edi);  // 00096D98 mov [0x00909948], edi
    if (ua == ub) {  // 00096D9E jnz 0x00096DA8
        c.edi = Pop(c);  // 00096DA0 pop edi
        c.esi = Pop(c);  // 00096DA1 pop esi
        c.eax = 0u;  // 00096DA2 xor eax, eax
        c.ebx = Pop(c);  // 00096DA4 pop ebx
        return Ret(c, 0x4);  // 00096DA5 ret 0x04
    }
    c.edx = c.esi + c.eax * 1;  // 00096DA8 lea edx, [esi+eax*1]
    ua = c.eax; ub = c.edx;
    c.ecx = c.eax;  // 00096DAD mov ecx, eax
    if (ua == ub) goto loc_00096DE0;  // 00096DAF jz 0x00096DE0
loc_00096DB1:
    if (c.ecx != c.ebx) {  // 00096DB3 jz 0x00096DD9
        c.esi = 0u;  // 00096DB5 xor esi, esi
        c.edi = c.ecx;  // 00096DB7 mov edi, ecx
        W32(c.edi, c.esi);  // 00096DB9 mov [edi], esi
        W32(c.edi + 0x4u, c.esi);  // 00096DBB mov [edi+0x04], esi
        W32(c.edi + 0x8u, c.esi);  // 00096DBE mov [edi+0x08], esi
        W32(c.edi + 0xCu, c.esi);  // 00096DC1 mov [edi+0x0C], esi
        W32(c.edi + 0x10u, c.esi);  // 00096DC4 mov [edi+0x10], esi
        W32(c.edi + 0x14u, c.esi);  // 00096DC7 mov [edi+0x14], esi
        W32(c.edi + 0x18u, c.esi);  // 00096DCA mov [edi+0x18], esi
        W32(c.edi + 0x1Cu, c.esi);  // 00096DCD mov [edi+0x1C], esi
        W32(c.ecx + 0x20u, c.ebx);  // 00096DD0 mov [ecx+0x20], ebx
        W32(c.ecx + 0x24u, c.ebx);  // 00096DD3 mov [ecx+0x24], ebx
        W32(c.ecx + 0x28u, c.ebx);  // 00096DD6 mov [ecx+0x28], ebx
    }
    c.ecx = c.ecx + 0x2Cu;  // 00096DD9 add ecx, 0x2C
    if (c.ecx != c.edx) goto loc_00096DB1;  // 00096DDE jnz 0x00096DB1
loc_00096DE0:
    c.edi = Pop(c);  // 00096DE0 pop edi
    c.esi = Pop(c);  // 00096DE1 pop esi
    c.ebx = Pop(c);  // 00096DE2 pop ebx
    return Ret(c, 0x4);  // 00096DE3 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00096D70) { decomp::exact::FxEmitterTable_New(ctx); }

// the set in ecx
namespace decomp::exact {
// an emitter set's (ecx: emitters +4, count word +0xa) emitters freed, from the first to the end as it was at the
// start: each one stopped (0x971a0 with 0), given back to the global system pool's (0x909f64) slots (0x9b770), its
// index (+0xac) set to -1, the last emitter moved into its index when more than one is left (with that index), and
// the count lowered; eax the end
static void FxEmitters_FreeAll(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0009F3C0 push ecx
    Push(c, c.ebp);  // 0009F3C1 push ebp
    Push(c, c.edi);  // 0009F3C2 push edi
    c.edi = c.ecx;  // 0009F3C3 mov edi, ecx
    c.ebp = R32(c.edi + 0x4u);  // 0009F3C5 mov ebp, [edi+0x04]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0xAu)))));  // 0009F3C8 movsx eax, word ptr [edi+0x0A]
    c.ecx = c.ebp;  // 0009F3CC mov ecx, ebp
    c.eax = c.ecx + c.eax * 4;  // 0009F3CE lea eax, [ecx+eax*4]
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x8u, c.eax);  // 0009F3D3 mov [esp+0x08], eax
    if (ua == ub) goto loc_0009F44C;  // 0009F3D7 jz 0x0009F44C
    Push(c, c.ebx);  // 0009F3D9 push ebx
    Push(c, c.esi);  // 0009F3DA push esi
    goto loc_0009F3E0;  // 0009F3DB jmp 0x0009F3E0
loc_0009F3E0:
    c.esi = R32(c.ebp);  // 0009F3E0 mov esi, [ebp]
    c.ebx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0xACu)))));  // 0009F3E3 movsx ebx, word ptr [esi+0xAC]
    Push(c, 0x0u);  // 0009F3EA push 0x00
    c.ecx = c.esi;  // 0009F3EC mov ecx, esi
    CallAt(c, 0x000971A0, 0x0009F3F3);  // 0009F3EE call 0x000971A0
    c.ecx = R32(0x909F64u);  // 0009F3F3 mov ecx, [0x00909F64]
    Push(c, c.esi);  // 0009F3F9 push esi
    c.ecx = c.ecx + 0x8u;  // 0009F3FA add ecx, 0x08
    CallAt(c, 0x0009B770, 0x0009F402);  // 0009F3FD call 0x0009B770
    W16(c.esi + 0xACu, uint16_t(0xFFFFu));  // 0009F402 mov word ptr [esi+0xAC], 0xFFFF
    if (int16_t(uint32_t(R16(c.edi + 0xAu))) > int16_t(0x1u)) {  // 0009F410 jle 0x0009F42F
        c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0xAu)))));  // 0009F412 movsx edx, word ptr [edi+0x0A]
        c.eax = R32(c.edi + 0x4u);  // 0009F416 mov eax, [edi+0x04]
        c.edx = R32(c.eax + c.edx * 4 - 0x4u);  // 0009F419 mov edx, [eax+edx*4-0x04]
        c.ecx = c.eax;  // 0009F41D mov ecx, eax
        W32(c.ecx + c.ebx * 4, c.edx);  // 0009F41F mov [ecx+ebx*4], edx
        c.eax = R32(c.edi + 0x4u);  // 0009F422 mov eax, [edi+0x04]
        c.ecx = R32(c.eax + c.ebx * 4);  // 0009F425 mov ecx, [eax+ebx*4]
        W16(c.ecx + 0xACu, uint16_t((c.ebx & 0xFFFF)));  // 0009F428 mov word ptr [ecx+0xAC], bx
    }
    c.eax = 0u;  // 0009F42F xor eax, eax
    SetLow16(c.eax, uint32_t(R16(c.edi + 0xAu)));  // 0009F431 mov ax, word ptr [edi+0x0A]
    if ((c.eax & 0xFFFF) != 0) {  // 0009F438 jz 0x0009F43F
        c.eax = c.eax - 1u;  // 0009F43A dec eax
        W16(c.edi + 0xAu, uint16_t((c.eax & 0xFFFF)));  // 0009F43B mov word ptr [edi+0x0A], ax
    }
    c.eax = R32(c.esp + 0x10u);  // 0009F43F mov eax, [esp+0x10]
    c.ebp = c.ebp + 0x4u;  // 0009F443 add ebp, 0x04
    if (c.ebp != c.eax) goto loc_0009F3E0;  // 0009F448 jnz 0x0009F3E0
    c.esi = Pop(c);  // 0009F44A pop esi
    c.ebx = Pop(c);  // 0009F44B pop ebx
loc_0009F44C:
    c.edi = Pop(c);  // 0009F44C pop edi
    c.ebp = Pop(c);  // 0009F44D pop ebp
    c.ecx = Pop(c);  // 0009F44E pop ecx
    return Ret(c);  // 0009F44F ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0009F3C0) { decomp::exact::FxEmitters_FreeAll(ctx); }

// the count on the stack (ret 4)
namespace decomp::exact {
// a stage table of `count` stages (0x3c bytes each) from the allocator (its table +4, the allocator's flag 0x909948
// off around it), each stage set up: +0 0xa, +4 0x83eb34, +8 the largest float (0x7c5000), +0xc 1, +0x10 and +0x14
// 0, its vertex format (+0x18) set up (0xa0840); eax the table or 0
static void FxStageTable_New(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x8BB760u);  // 00096CD0 mov ecx, [0x008BB760]
    Push(c, c.ebx);  // 00096CD6 push ebx
    Push(c, c.ebp);  // 00096CD7 push ebp
    Push(c, c.esi);  // 00096CD8 push esi
    c.esi = R32(c.esp + 0x10u);  // 00096CD9 mov esi, [esp+0x10]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x3Cu));  // 00096CDD imul esi, esi, 0x3C
    Push(c, c.edi);  // 00096CE0 push edi
    c.edi = R32(0x909948u);  // 00096CE1 mov edi, [0x00909948]
    c.ebp = 0u;  // 00096CE7 xor ebp, ebp
    Push(c, 0x4u);  // 00096CE9 push 0x04
    W32(0x909948u, c.ebp);  // 00096CEB mov [0x00909948], ebp
    c.eax = R32(c.ecx);  // 00096CF1 mov eax, [ecx]
    Push(c, c.esi);  // 00096CF3 push esi
    CallAt(c, R32(c.eax + 0x4u), 0x00096CF7);  // 00096CF4 call [eax+0x04]
    c.ebx = c.eax;  // 00096CF7 mov ebx, eax
    ua = c.ebx; ub = c.ebp;
    W32(0x909948u, c.edi);  // 00096CFB mov [0x00909948], edi
    if (ua == ub) {  // 00096D01 jnz 0x00096D0C
        c.edi = Pop(c);  // 00096D03 pop edi
        c.esi = Pop(c);  // 00096D04 pop esi
        c.ebp = Pop(c);  // 00096D05 pop ebp
        c.eax = 0u;  // 00096D06 xor eax, eax
        c.ebx = Pop(c);  // 00096D08 pop ebx
        return Ret(c, 0x4);  // 00096D09 ret 0x04
    }
    c.edi = c.esi + c.ebx * 1;  // 00096D0C lea edi, [esi+ebx*1]
    if (c.ebx == c.edi) goto loc_00096D5C;  // 00096D11 jz 0x00096D5C
    c.esi = c.ebx + 0x8u;  // 00096D13 lea esi, [ebx+0x08]
loc_00096D16:
    c.ecx = c.esi - 0x8u;  // 00096D16 lea ecx, [esi-0x08]
    if (c.ecx != 0) {  // 00096D1B jz 0x00096D52
        LoadSS(c, 0, R32(0x83EB34u));  // 00096D1D movss xmm0, dword ptr [0x0083EB34]
        W32(c.esi - 0x4u, c.xmm[0].u[0]);  // 00096D25 movss [esi-0x04], xmm0
        LoadSS(c, 0, R32(0x7C5000u));  // 00096D2A movss xmm0, dword ptr [0x007C5000]
        c.ecx = c.esi + 0x10u;  // 00096D32 lea ecx, [esi+0x10]
        W32(c.esi - 0x8u, 0xAu);  // 00096D35 mov dword ptr [esi-0x08], 0x0A
        W32(c.esi, c.xmm[0].u[0]);  // 00096D3C movss [esi], xmm0
        W32(c.esi + 0x4u, 0x1u);  // 00096D40 mov dword ptr [esi+0x04], 0x01
        W32(c.esi + 0x8u, c.ebp);  // 00096D47 mov [esi+0x08], ebp
        W32(c.esi + 0xCu, c.ebp);  // 00096D4A mov [esi+0x0C], ebp
        CallAt(c, 0x000A0840, 0x00096D52);  // 00096D4D call 0x000A0840
    }
    c.esi = c.esi + 0x3Cu;  // 00096D52 add esi, 0x3C
    c.edx = c.esi - 0x8u;  // 00096D55 lea edx, [esi-0x08]
    if (c.edx != c.edi) goto loc_00096D16;  // 00096D5A jnz 0x00096D16
loc_00096D5C:
    c.edi = Pop(c);  // 00096D5C pop edi
    c.esi = Pop(c);  // 00096D5D pop esi
    c.ebp = Pop(c);  // 00096D5E pop ebp
    c.eax = c.ebx;  // 00096D5F mov eax, ebx
    c.ebx = Pop(c);  // 00096D61 pop ebx
    return Ret(c, 0x4);  // 00096D62 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00096CD0) { decomp::exact::FxStageTable_New(ctx); }

// the two vectors on the stack
DECOMP_FUNC(0009A2F0) {
    ctx.eax = decomp::FxVectorRange_New(0x007C5AD8, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0009A4C0) {
    ctx.eax = decomp::FxVectorRange_New(0x007C5B38, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the effect in ecx, the count on the stack (ret 4)
namespace decomp::exact {
// an effect's (ecx: stages +0x50, count word +0x56) stage count set: when it shrinks (and there are stages), every
// stage's renderer (+0x10: its destructor, table +0, with 0) and action list (+0x14: 0x9ca90) destroyed and given
// back to the allocator (its table +8); the array resized (0x96df0), the most stages any effect has (0x909b90) kept,
// and the stage sizes worked out again (0x96630); eax what that leaves
static void FxEffect_SetStageCount(X86Context& c) {
    Push(c, c.ebx);  // 000968D0 push ebx
    c.ebx = c.ecx;  // 000968D1 mov ebx, ecx
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x56u)))));  // 000968D3 movsx eax, word ptr [ebx+0x56]
    Push(c, c.esi);  // 000968D7 push esi
    c.esi = R32(c.esp + 0xCu);  // 000968D8 mov esi, [esp+0x0C]
    if (int32_t(c.esi) >= int32_t(c.eax)) goto loc_00096939;  // 000968DE jnl 0x00096939
    if (int32_t(c.eax) <= 0) goto loc_00096939;  // 000968E2 jle 0x00096939
    Push(c, c.ebp);  // 000968E4 push ebp
    Push(c, c.edi);  // 000968E5 push edi
    c.edi = 0u;  // 000968E6 xor edi, edi
    c.ebp = c.eax;  // 000968E8 mov ebp, eax
    c.ebx = c.ebx;  // 000968EA lea ebx, [ebx]
loc_000968F0:
    c.esi = R32(c.ebx + 0x50u);  // 000968F0 mov esi, [ebx+0x50]
    c.ecx = R32(c.esi + c.edi * 1 + 0x10u);  // 000968F3 mov ecx, [esi+edi*1+0x10]
    c.esi = c.esi + c.edi;  // 000968F7 add esi, edi
    if (c.ecx != 0) {  // 000968FB jz 0x00096912
        c.eax = R32(c.ecx);  // 000968FD mov eax, [ecx]
        Push(c, 0x0u);  // 000968FF push 0x00
        CallAt(c, R32(c.eax), 0x00096903);  // 00096901 call [eax]
        c.ecx = R32(0x8BB760u);  // 00096903 mov ecx, [0x008BB760]
        c.eax = R32(c.esi + 0x10u);  // 00096909 mov eax, [esi+0x10]
        c.edx = R32(c.ecx);  // 0009690C mov edx, [ecx]
        Push(c, c.eax);  // 0009690E push eax
        CallAt(c, R32(c.edx + 0x8u), 0x00096912);  // 0009690F call [edx+0x08]
    }
    c.ecx = R32(c.esi + 0x14u);  // 00096912 mov ecx, [esi+0x14]
    if (c.ecx != 0) {  // 00096917 jz 0x0009692D
        CallAt(c, 0x0009CA90, 0x0009691E);  // 00096919 call 0x0009CA90
        c.ecx = R32(0x8BB760u);  // 0009691E mov ecx, [0x008BB760]
        c.eax = R32(c.esi + 0x14u);  // 00096924 mov eax, [esi+0x14]
        c.edx = R32(c.ecx);  // 00096927 mov edx, [ecx]
        Push(c, c.eax);  // 00096929 push eax
        CallAt(c, R32(c.edx + 0x8u), 0x0009692D);  // 0009692A call [edx+0x08]
    }
    c.edi = c.edi + 0x3Cu;  // 0009692D add edi, 0x3C
    c.ebp = c.ebp - 1u;  // 00096930 dec ebp
    if (c.ebp != 0) goto loc_000968F0;  // 00096931 jnz 0x000968F0
    c.esi = R32(c.esp + 0x14u);  // 00096933 mov esi, [esp+0x14]
    c.edi = Pop(c);  // 00096937 pop edi
    c.ebp = Pop(c);  // 00096938 pop ebp
loc_00096939:
    Push(c, c.esi);  // 00096939 push esi
    c.ecx = c.ebx + 0x50u;  // 0009693A lea ecx, [ebx+0x50]
    CallAt(c, 0x00096DF0, 0x00096942);  // 0009693D call 0x00096DF0
    if (int32_t(c.esi) > int32_t(R32(0x909B90u))) {  // 00096948 jle 0x00096950
        W32(0x909B90u, c.esi);  // 0009694A mov [0x00909B90], esi
    }
    c.ecx = c.ebx;  // 00096950 mov ecx, ebx
    CallAt(c, 0x00096630, 0x00096957);  // 00096952 call 0x00096630
    c.esi = Pop(c);  // 00096957 pop esi
    c.ebx = Pop(c);  // 00096958 pop ebx
    return Ret(c, 0x4);  // 00096959 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(000968D0) { decomp::exact::FxEffect_SetStageCount(ctx); }

// the pool set in ecx, the address on the stack (ret 4)
DECOMP_FUNC(0009BC50) {
    ctx.eax = decomp::FxPools_Release(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// no arguments
DECOMP_FUNC(0009C070) {
    ctx.eax = decomp::FX_InitParticleLibrary();
    decomp::ReturnCdecl(ctx);
}

// the log in ecx
DECOMP_FUNC(0009D040) {
    decomp::FxLog_Init(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the action in ecx
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// an action's (ecx) pointer vector (+0xc, count word +0x12) compacted: its non-null entries pushed (0x9f570) onto a
// local vector, the vector emptied (0x9c620 with 0), the kept entries pushed back and the local's data given back to
// the allocator (its table +8, the allocator's flag 0x909948 off around it); eax what the last call leaves
static void FxAction_Compact(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0009C3C0 sub esp, 0x08
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x12u)))));  // 0009C3C3 movsx eax, word ptr [ecx+0x12]
    Push(c, c.ebx);  // 0009C3C7 push ebx
    Push(c, c.ebp);  // 0009C3C8 push ebp
    Push(c, c.esi);  // 0009C3C9 push esi
    c.esi = R32(c.ecx + 0xCu);  // 0009C3CA mov esi, [ecx+0x0C]
    Push(c, c.edi);  // 0009C3CD push edi
    c.edi = c.ecx + 0xCu;  // 0009C3CE lea edi, [ecx+0x0C]
    c.ebx = 0u;  // 0009C3D1 xor ebx, ebx
    c.ecx = c.esi;  // 0009C3D3 mov ecx, esi
    c.ebp = c.ecx + c.eax * 4;  // 0009C3D5 lea ebp, [ecx+eax*4]
    ua = c.esi; ub = c.ebp;
    W32(c.esp + 0x10u, c.ebx);  // 0009C3DA mov [esp+0x10], ebx
    W16(c.esp + 0x14u, uint16_t((c.ebx & 0xFFFF)));  // 0009C3DE mov word ptr [esp+0x14], bx
    W16(c.esp + 0x16u, uint16_t((c.ebx & 0xFFFF)));  // 0009C3E3 mov word ptr [esp+0x16], bx
    if (ua == ub) goto loc_0009C40A;  // 0009C3E8 jz 0x0009C40A
    c.ebx = c.ebx;  // 0009C3EA lea ebx, [ebx]
loc_0009C3F0:
    if (R32(c.esi) != 0x0u) {  // 0009C3F3 jz 0x0009C403
        Push(c, c.esi);  // 0009C3F5 push esi
        c.ecx = c.esp + 0x14u;  // 0009C3F6 lea ecx, [esp+0x14]
        CallAt(c, 0x0009F570, 0x0009C3FF);  // 0009C3FA call 0x0009F570
        c.ebx = R32(c.esp + 0x10u);  // 0009C3FF mov ebx, [esp+0x10]
    }
    c.esi = c.esi + 0x4u;  // 0009C403 add esi, 0x04
    if (c.esi != c.ebp) goto loc_0009C3F0;  // 0009C408 jnz 0x0009C3F0
loc_0009C40A:
    Push(c, 0x0u);  // 0009C40A push 0x00
    c.ecx = c.edi;  // 0009C40C mov ecx, edi
    CallAt(c, 0x0009C620, 0x0009C413);  // 0009C40E call 0x0009C620
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x16u)))));  // 0009C413 movsx edx, word ptr [esp+0x16]
    c.ebp = c.ebx + c.edx * 4;  // 0009C418 lea ebp, [ebx+edx*4]
    ua = c.ebx; ub = c.ebp;
    c.esi = c.ebx;  // 0009C41D mov esi, ebx
    if (ua == ub) goto loc_0009C435;  // 0009C41F jz 0x0009C435
loc_0009C421:
    if (R32(c.esi) != 0x0u) {  // 0009C424 jz 0x0009C42E
        Push(c, c.esi);  // 0009C426 push esi
        c.ecx = c.edi;  // 0009C427 mov ecx, edi
        CallAt(c, 0x0009F570, 0x0009C42E);  // 0009C429 call 0x0009F570
    }
    c.esi = c.esi + 0x4u;  // 0009C42E add esi, 0x04
    if (c.esi != c.ebp) goto loc_0009C421;  // 0009C433 jnz 0x0009C421
loc_0009C435:
    if (c.ebx != 0) {  // 0009C437 jz 0x0009C45B
        c.esi = R32(0x909948u);  // 0009C439 mov esi, [0x00909948]
        c.ecx = R32(0x8BB760u);  // 0009C43F mov ecx, [0x008BB760]
        W32(0x909948u, 0x0u);  // 0009C445 mov dword ptr [0x00909948], 0x00
        c.eax = R32(c.ecx);  // 0009C44F mov eax, [ecx]
        Push(c, c.ebx);  // 0009C451 push ebx
        CallAt(c, R32(c.eax + 0x8u), 0x0009C455);  // 0009C452 call [eax+0x08]
        W32(0x909948u, c.esi);  // 0009C455 mov [0x00909948], esi
    }
    c.edi = Pop(c);  // 0009C45B pop edi
    c.esi = Pop(c);  // 0009C45C pop esi
    c.ebp = Pop(c);  // 0009C45D pop ebp
    c.ebx = Pop(c);  // 0009C45E pop ebx
    c.esp = c.esp + 0x8u;  // 0009C45F add esp, 0x08
    return Ret(c);  // 0009C462 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0009C3C0) { decomp::exact::FxAction_Compact(ctx); }

// the vector in ecx, the capacity on the stack (ret 4)
DECOMP_FUNC(0009F4C0) {
    ctx.eax = decomp::apsPtrVector_Reserve(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the output, the matrix and the vector on the stack
namespace decomp::exact {
// a vector turned by a matrix's three rows (through 16-byte aligned locals): row 0 times x plus row 1 times y plus
// row 2 times z, its fourth lane replaced by the first of 0x7c6c70, into `out`; eax `out`, ecx and edx the third
// row's last two values
static void FxMatrix_RotateVector(X86Context& c) {
    Push(c, c.ebp);  // 0009E0C0 push ebp
    c.ebp = c.esp;  // 0009E0C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009E0C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x30u;  // 0009E0C6 sub esp, 0x30
    c.eax = R32(c.ebp + 0xCu);  // 0009E0C9 mov eax, [ebp+0x0C]
    c.ecx = c.eax;  // 0009E0CC mov ecx, eax
    c.edx = R32(c.ecx);  // 0009E0CE mov edx, [ecx]
    W32(c.esp, c.edx);  // 0009E0D0 mov [esp], edx
    c.edx = R32(c.ecx + 0x4u);  // 0009E0D3 mov edx, [ecx+0x04]
    W32(c.esp + 0x4u, c.edx);  // 0009E0D6 mov [esp+0x04], edx
    c.edx = R32(c.ecx + 0x8u);  // 0009E0DA mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009E0DD mov ecx, [ecx+0x0C]
    W32(c.esp + 0x8u, c.edx);  // 0009E0E0 mov [esp+0x08], edx
    c.edx = c.eax + 0x10u;  // 0009E0E4 lea edx, [eax+0x10]
    W32(c.esp + 0xCu, c.ecx);  // 0009E0E7 mov [esp+0x0C], ecx
    c.ecx = R32(c.edx);  // 0009E0EB mov ecx, [edx]
    W32(c.esp + 0x10u, c.ecx);  // 0009E0ED mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009E0F1 mov ecx, [edx+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 0009E0F4 mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0009E0F8 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009E0FB mov edx, [edx+0x0C]
    c.eax = c.eax + 0x20u;  // 0009E0FE add eax, 0x20
    W32(c.esp + 0x18u, c.ecx);  // 0009E101 mov [esp+0x18], ecx
    c.ecx = R32(c.eax);  // 0009E105 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 0009E107 mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x4u);  // 0009E10B mov edx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0009E10E movaps xmm3, [esp+0x10]
    W32(c.esp + 0x20u, c.ecx);  // 0009E113 mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0009E117 mov ecx, [eax+0x08]
    W32(c.esp + 0x24u, c.edx);  // 0009E11A mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 0009E11E mov edx, [eax+0x0C]
    c.eax = R32(c.ebp + 0x10u);  // 0009E121 mov eax, [ebp+0x10]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0009E124 movaps xmm0, [eax]
    c.eax = R32(c.ebp + 0x8u);  // 0009E127 mov eax, [ebp+0x08]
    c.xmm[1] = c.xmm[0];  // 0009E12A movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0009E12D shufps xmm1, xmm0, 0x00
    c.xmm[2] = c.xmm[1];  // 0009E131 movaps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0009E134 movaps xmm1, [esp]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0009E138 mulps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 0009E13B movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0009E13E shufps xmm2, xmm0, 0x55
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0009E142 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 0009E145 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 0009E148 shufps xmm2, xmm0, 0xAA
    W32(c.esp + 0x28u, c.ecx);  // 0009E14C mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 0009E150 mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0009E154 movaps xmm0, [esp+0x20]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0009E159 mulps xmm0, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0009E15C addps xmm1, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0009E15F addps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 0009E162 movaps xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x7C6C70u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0009E165 movaps xmm1, [0x007C6C70]
    c.xmm[2] = c.xmm[0];  // 0009E16C movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0009E16F shufps xmm2, xmm1, 0x0A
    { X86Xmm a = c.xmm[0], b = c.xmm[2]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[2]; }  // 0009E173 shufps xmm0, xmm2, 0x84
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0009E177 movaps [eax], xmm0
    c.esp = c.ebp;  // 0009E17A mov esp, ebp
    c.ebp = Pop(c);  // 0009E17C pop ebp
    return Ret(c);  // 0009E17D ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0009E0C0) { decomp::exact::FxMatrix_RotateVector(ctx); }

// the effect in ecx; the index, the count, two floats, the renderer, the action list and the flag on the stack
// (ret 0x1c)
namespace decomp::exact {
// a stage of an effect (ecx: stages +0x50, 0x3c bytes each) set: its count (+0), two floats (+4, +8), flag 2 of +0xc
// from `flag`, its renderer (+0x10) and action list (+0x14), the old ones destroyed (the renderer's table +0 with 0,
// 0x9ca90) and given back to the allocator (its table +8); the stage sizes worked out again (0x96630)
static void FxEffect_SetStage(X86Context& c) {
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00096AF0 movss xmm0, dword ptr [esp+0x0C]
    Push(c, c.esi);  // 00096AF6 push esi
    c.esi = R32(c.esp + 0x8u);  // 00096AF7 mov esi, [esp+0x08]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x3Cu));  // 00096AFB imul esi, esi, 0x3C
    Push(c, c.edi);  // 00096AFE push edi
    c.edi = c.ecx;  // 00096AFF mov edi, ecx
    c.eax = R32(c.edi + 0x50u);  // 00096B01 mov eax, [edi+0x50]
    c.ecx = R32(c.esp + 0x10u);  // 00096B04 mov ecx, [esp+0x10]
    W32(c.esi + c.eax * 1, c.ecx);  // 00096B08 mov [esi+eax*1], ecx
    c.edx = R32(c.edi + 0x50u);  // 00096B0B mov edx, [edi+0x50]
    c.ecx = R32(c.esp + 0x24u);  // 00096B0E mov ecx, [esp+0x24]
    W32(c.edx + c.esi * 1 + 0x4u, c.xmm[0].u[0]);  // 00096B12 movss [edx+esi*1+0x04], xmm0
    c.eax = R32(c.edi + 0x50u);  // 00096B18 mov eax, [edi+0x50]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00096B1B movss xmm0, dword ptr [esp+0x18]
    W32(c.eax + c.esi * 1 + 0x8u, c.xmm[0].u[0]);  // 00096B21 movss [eax+esi*1+0x08], xmm0
    c.eax = R32(c.edi + 0x50u);  // 00096B27 mov eax, [edi+0x50]
    c.edx = R32(c.eax + c.esi * 1 + 0xCu);  // 00096B2A mov edx, [eax+esi*1+0x0C]
    c.eax = c.eax + c.esi;  // 00096B2E add eax, esi
    c.ecx = 0u - c.ecx;  // 00096B30 neg ecx
    c.ecx = c.ecx != 0 ? 0xFFFFFFFFu : 0u;  // sbb ecx, ecx
    c.ecx = c.ecx & 0x2u;  // 00096B34 and ecx, 0x02
    c.edx = c.edx & 0xFFFFFFFDu;  // 00096B37 and edx, 0xFFFFFFFD
    c.ecx = c.ecx | c.edx;  // 00096B3A or ecx, edx
    W32(c.eax + 0xCu, c.ecx);  // 00096B3C mov [eax+0x0C], ecx
    c.eax = R32(c.edi + 0x50u);  // 00096B3F mov eax, [edi+0x50]
    c.ecx = R32(c.eax + c.esi * 1 + 0x10u);  // 00096B42 mov ecx, [eax+esi*1+0x10]
    if (c.ecx != 0) {  // 00096B48 jz 0x00096B63
        c.edx = R32(c.ecx);  // 00096B4A mov edx, [ecx]
        Push(c, 0x0u);  // 00096B4C push 0x00
        CallAt(c, R32(c.edx), 0x00096B50);  // 00096B4E call [edx]
        c.edx = R32(c.edi + 0x50u);  // 00096B50 mov edx, [edi+0x50]
        c.ecx = R32(0x8BB760u);  // 00096B53 mov ecx, [0x008BB760]
        c.edx = R32(c.edx + c.esi * 1 + 0x10u);  // 00096B59 mov edx, [edx+esi*1+0x10]
        c.eax = R32(c.ecx);  // 00096B5D mov eax, [ecx]
        Push(c, c.edx);  // 00096B5F push edx
        CallAt(c, R32(c.eax + 0x8u), 0x00096B63);  // 00096B60 call [eax+0x08]
    }
    c.eax = R32(c.edi + 0x50u);  // 00096B63 mov eax, [edi+0x50]
    c.ecx = R32(c.esp + 0x1Cu);  // 00096B66 mov ecx, [esp+0x1C]
    W32(c.eax + c.esi * 1 + 0x10u, c.ecx);  // 00096B6A mov [eax+esi*1+0x10], ecx
    c.edx = R32(c.edi + 0x50u);  // 00096B6E mov edx, [edi+0x50]
    c.eax = R32(c.edx + c.esi * 1 + 0x14u);  // 00096B71 mov eax, [edx+esi*1+0x14]
    if (c.eax != 0) {  // 00096B77 jz 0x00096B97
        c.eax = c.edx;  // 00096B79 mov eax, edx
        c.ecx = R32(c.eax + c.esi * 1 + 0x14u);  // 00096B7B mov ecx, [eax+esi*1+0x14]
        CallAt(c, 0x0009CA90, 0x00096B84);  // 00096B7F call 0x0009CA90
        c.eax = R32(c.edi + 0x50u);  // 00096B84 mov eax, [edi+0x50]
        c.ecx = R32(0x8BB760u);  // 00096B87 mov ecx, [0x008BB760]
        c.eax = R32(c.eax + c.esi * 1 + 0x14u);  // 00096B8D mov eax, [eax+esi*1+0x14]
        c.edx = R32(c.ecx);  // 00096B91 mov edx, [ecx]
        Push(c, c.eax);  // 00096B93 push eax
        CallAt(c, R32(c.edx + 0x8u), 0x00096B97);  // 00096B94 call [edx+0x08]
    }
    c.ecx = R32(c.edi + 0x50u);  // 00096B97 mov ecx, [edi+0x50]
    c.edx = R32(c.esp + 0x20u);  // 00096B9A mov edx, [esp+0x20]
    W32(c.ecx + c.esi * 1 + 0x14u, c.edx);  // 00096B9E mov [ecx+esi*1+0x14], edx
    c.ecx = c.edi;  // 00096BA2 mov ecx, edi
    CallAt(c, 0x00096630, 0x00096BA9);  // 00096BA4 call 0x00096630
    c.edi = Pop(c);  // 00096BA9 pop edi
    c.esi = Pop(c);  // 00096BAA pop esi
    return Ret(c, 0x1C);  // 00096BAB ret 0x1C
}
}  // namespace decomp::exact
DECOMP_FUNC(00096AF0) { decomp::exact::FxEffect_SetStage(ctx); }

// the definition in ecx
DECOMP_FUNC(00096800) {
    ctx.eax = decomp::FxEffectDef_Release(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the array in ecx, the capacity on the stack (ret 4)
DECOMP_FUNC(00029760) {
    ctx.eax = decomp::FxArray16_Reserve(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the effect in ecx; the depth on the x87 stack
DECOMP_FUNC(0009CF00) {
    decomp::FxEffect_ViewDepth(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the action in ecx
namespace decomp::exact {
// an action (ecx) destroyed: its table set to the base one (0x7c6220), each object of its pointer vector (+0xc,
// count word +0x12) destroyed (its table +0 with 0) and given back to the allocator (its table +8); the vector's data
// (+0xc) and then the data at +4 given back with the allocator's flag (0x909948) off around each, their words
// cleared. eax the last free's result, or the vector's end
static void FxAction_Destroy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0009C470 push ecx
    Push(c, c.ebx);  // 0009C471 push ebx
    Push(c, c.ebp);  // 0009C472 push ebp
    Push(c, c.esi);  // 0009C473 push esi
    c.esi = c.ecx;  // 0009C474 mov esi, ecx
    c.ebx = R32(c.esi + 0xCu);  // 0009C476 mov ebx, [esi+0x0C]
    W32(c.esi, 0x7C6220u);  // 0009C479 mov dword ptr [esi], 0x7C6220
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x12u)))));  // 0009C47F movsx eax, word ptr [esi+0x12]
    c.ecx = c.ebx;  // 0009C483 mov ecx, ebx
    c.eax = c.ecx + c.eax * 4;  // 0009C485 lea eax, [ecx+eax*4]
    c.ebp = 0u;  // 0009C488 xor ebp, ebp
    ua = c.ebx; ub = c.eax;
    Push(c, c.edi);  // 0009C48C push edi
    W32(c.esp + 0x10u, c.eax);  // 0009C48D mov [esp+0x10], eax
    if (ua == ub) goto loc_0009C4B7;  // 0009C491 jz 0x0009C4B7
loc_0009C493:
    c.edi = R32(c.ebx);  // 0009C493 mov edi, [ebx]
    if (c.edi != c.ebp) {  // 0009C497 jz 0x0009C4B0
        c.edx = R32(c.edi);  // 0009C499 mov edx, [edi]
        Push(c, c.ebp);  // 0009C49B push ebp
        c.ecx = c.edi;  // 0009C49C mov ecx, edi
        CallAt(c, R32(c.edx), 0x0009C4A0);  // 0009C49E call [edx]
        c.ecx = R32(0x8BB760u);  // 0009C4A0 mov ecx, [0x008BB760]
        c.eax = R32(c.ecx);  // 0009C4A6 mov eax, [ecx]
        Push(c, c.edi);  // 0009C4A8 push edi
        CallAt(c, R32(c.eax + 0x8u), 0x0009C4AC);  // 0009C4A9 call [eax+0x08]
        c.eax = R32(c.esp + 0x10u);  // 0009C4AC mov eax, [esp+0x10]
    }
    c.ebx = c.ebx + 0x4u;  // 0009C4B0 add ebx, 0x04
    if (c.ebx != c.eax) goto loc_0009C493;  // 0009C4B5 jnz 0x0009C493
loc_0009C4B7:
    if (R32(c.esi + 0xCu) != c.ebp) {  // 0009C4BA jz 0x0009C4E8
        c.edi = R32(0x909948u);  // 0009C4BC mov edi, [0x00909948]
        c.ecx = R32(0x8BB760u);  // 0009C4C2 mov ecx, [0x008BB760]
        W32(0x909948u, c.ebp);  // 0009C4C8 mov [0x00909948], ebp
        c.eax = R32(c.esi + 0xCu);  // 0009C4CE mov eax, [esi+0x0C]
        c.edx = R32(c.ecx);  // 0009C4D1 mov edx, [ecx]
        Push(c, c.eax);  // 0009C4D3 push eax
        CallAt(c, R32(c.edx + 0x8u), 0x0009C4D7);  // 0009C4D4 call [edx+0x08]
        W32(0x909948u, c.edi);  // 0009C4D7 mov [0x00909948], edi
        W32(c.esi + 0xCu, c.ebp);  // 0009C4DD mov [esi+0x0C], ebp
        W16(c.esi + 0x10u, uint16_t((c.ebp & 0xFFFF)));  // 0009C4E0 mov word ptr [esi+0x10], bp
        W16(c.esi + 0x12u, uint16_t((c.ebp & 0xFFFF)));  // 0009C4E4 mov word ptr [esi+0x12], bp
    }
    if (R32(c.esi + 0x4u) != c.ebp) {  // 0009C4EB jz 0x0009C519
        c.edi = R32(0x909948u);  // 0009C4ED mov edi, [0x00909948]
        c.ecx = R32(0x8BB760u);  // 0009C4F3 mov ecx, [0x008BB760]
        W32(0x909948u, c.ebp);  // 0009C4F9 mov [0x00909948], ebp
        c.eax = R32(c.esi + 0x4u);  // 0009C4FF mov eax, [esi+0x04]
        c.edx = R32(c.ecx);  // 0009C502 mov edx, [ecx]
        Push(c, c.eax);  // 0009C504 push eax
        CallAt(c, R32(c.edx + 0x8u), 0x0009C508);  // 0009C505 call [edx+0x08]
        W32(0x909948u, c.edi);  // 0009C508 mov [0x00909948], edi
        W32(c.esi + 0x4u, c.ebp);  // 0009C50E mov [esi+0x04], ebp
        W16(c.esi + 0x8u, uint16_t((c.ebp & 0xFFFF)));  // 0009C511 mov word ptr [esi+0x08], bp
        W16(c.esi + 0xAu, uint16_t((c.ebp & 0xFFFF)));  // 0009C515 mov word ptr [esi+0x0A], bp
    }
    c.edi = Pop(c);  // 0009C519 pop edi
    c.esi = Pop(c);  // 0009C51A pop esi
    c.ebp = Pop(c);  // 0009C51B pop ebp
    c.ebx = Pop(c);  // 0009C51C pop ebx
    c.ecx = Pop(c);  // 0009C51D pop ecx
    return Ret(c);  // 0009C51E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0009C470) { decomp::exact::FxAction_Destroy(ctx); }

// cdecl: the light set and the sphere
DECOMP_FUNC(0009D840) {
    ctx.eax = decomp::FxLightSet_SelectObjectLights(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the quad count
DECOMP_FUNC(0009D110) {
    ctx.eax = decomp::FxParticleBuffers_Init(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the stream in eax and ecx, the index in ebx; the owner and the name on the stack (ret 8)
DECOMP_FUNC(00291140) {
    ctx.eax = decomp::FX_LoadEffectFromStream(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the definition in ecx, the other on the stack (ret 4)
namespace decomp::exact {
// whether an effect definition's (ecx) stages can be reused for another's (`other`): each of its stages' sizes
// (+0x1c times +0, its stages +0x50 of 0x3c bytes, count word +0x56) put in a stack array (the stack probe 0x1f0fb0),
// and each stage of `other` given the smallest unused one not below its own size (below 0x40000000; the frame's
// argument slot holds the smallest so far), that one then marked used (-1). 1 when every stage found one, or when
// `other` is the definition itself
static void FxEffectDef_CanReuseStages(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000966E0 push ebp
    c.ebp = c.esp;  // 000966E1 mov ebp, esp
    c.esp = c.esp - 0x8u;  // 000966E3 sub esp, 0x08
    Push(c, c.ebx);  // 000966E6 push ebx
    Push(c, c.esi);  // 000966E7 push esi
    Push(c, c.edi);  // 000966E8 push edi
    c.edi = R32(c.ebp + 0x8u);  // 000966E9 mov edi, [ebp+0x08]
    c.esi = c.ecx;  // 000966EC mov esi, ecx
    if (c.edi == c.esi) goto loc_000967A1;  // 000966F0 jz 0x000967A1
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x56u)))));  // 000966F6 movsx eax, word ptr [esi+0x56]
    c.eax = c.eax << 2u;  // 000966FA shl eax, 0x02
    c.eax = c.eax + 0x3u;  // 000966FD add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 00096700 and eax, 0xFFFFFFFC
    CallAt(c, 0x001F0FB0, 0x00096708);  // 00096703 call 0x001F0FB0
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x56u)))));  // 00096708 movsx ecx, word ptr [esi+0x56]
    c.eax = R32(c.esi + 0x50u);  // 0009670C mov eax, [esi+0x50]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x3Cu));  // 0009670F imul ecx, ecx, 0x3C
    c.ebx = c.eax;  // 00096712 mov ebx, eax
    c.ecx = c.ecx + c.ebx;  // 00096714 add ecx, ebx
    ua = c.eax; ub = c.ecx;
    c.edx = c.esp;  // 00096718 mov edx, esp
    W32(c.ebp - 0x8u, c.edx);  // 0009671A mov [ebp-0x08], edx
    if (ua == ub) goto loc_00096732;  // 0009671D jz 0x00096732
loc_00096720:
    c.ebx = R32(c.eax + 0x1Cu);  // 00096720 mov ebx, [eax+0x1C]
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(R32(c.eax)));  // 00096723 imul ebx, [eax]
    W32(c.edx, c.ebx);  // 00096726 mov [edx], ebx
    c.eax = c.eax + 0x3Cu;  // 00096728 add eax, 0x3C
    c.edx = c.edx + 0x4u;  // 0009672B add edx, 0x04
    if (c.eax != c.ecx) goto loc_00096720;  // 00096730 jnz 0x00096720
loc_00096732:
    c.ebx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x56u)))));  // 00096732 movsx ebx, word ptr [edi+0x56]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x56u)))));  // 00096736 movsx eax, word ptr [esi+0x56]
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(0x3Cu));  // 0009673A imul ebx, ebx, 0x3C
    c.esi = R32(c.edi + 0x50u);  // 0009673D mov esi, [edi+0x50]
    c.ecx = c.esi;  // 00096740 mov ecx, esi
    c.ebx = c.ebx + c.ecx;  // 00096742 add ebx, ecx
    ua = c.esi; ub = c.ebx;
    W32(c.ebp - 0x4u, c.eax);  // 00096746 mov [ebp-0x04], eax
    if (ua == ub) goto loc_000967A1;  // 00096749 jz 0x000967A1
    goto loc_00096750;  // 0009674B jmp 0x00096750
loc_00096750:
    c.edx = R32(c.esi + 0x1Cu);  // 00096750 mov edx, [esi+0x1C]
    c.ecx = R32(c.ebp - 0x4u);  // 00096753 mov ecx, [ebp-0x04]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(R32(c.esi)));  // 00096756 imul edx, [esi]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00096759 or edi, 0xFFFFFFFF
    c.eax = 0u;  // 0009675C xor eax, eax
    ua = c.ecx;
    W32(c.ebp + 0x8u, 0x40000000u);  // 00096760 mov dword ptr [ebp+0x08], 0x40000000
    if (int32_t(ua) <= 0) goto loc_000967B2;  // 00096767 jle 0x000967B2
    c.esp = c.esp;  // 00096769 lea esp, [esp]
loc_00096770:
    c.ecx = R32(c.ebp - 0x8u);  // 00096770 mov ecx, [ebp-0x08]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00096773 mov ecx, [ecx+eax*4]
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_00096784;  // 00096778 jl 0x00096784
    if (int32_t(c.ecx) >= int32_t(R32(c.ebp + 0x8u))) goto loc_00096784;  // 0009677D jnl 0x00096784
    W32(c.ebp + 0x8u, c.ecx);  // 0009677F mov [ebp+0x08], ecx
    c.edi = c.eax;  // 00096782 mov edi, eax
loc_00096784:
    c.ecx = R32(c.ebp - 0x4u);  // 00096784 mov ecx, [ebp-0x04]
    c.eax = c.eax + 1u;  // 00096787 inc eax
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_00096770;  // 0009678A jl 0x00096770
    if (int32_t(c.edi) < 0) goto loc_000967B2;  // 0009678E jl 0x000967B2
    c.edx = R32(c.ebp - 0x8u);  // 00096790 mov edx, [ebp-0x08]
    c.esi = c.esi + 0x3Cu;  // 00096793 add esi, 0x3C
    ua = c.esi; ub = c.ebx;
    W32(c.edx + c.edi * 4, 0xFFFFFFFFu);  // 00096798 mov dword ptr [edx+edi*4], 0xFFFFFFFF
    if (ua != ub) goto loc_00096750;  // 0009679F jnz 0x00096750
loc_000967A1:
    c.eax = 0x1u;  // 000967A1 mov eax, 0x01
    c.esp = c.ebp - 0x14u;  // 000967A6 lea esp, [ebp-0x14]
    c.edi = Pop(c);  // 000967A9 pop edi
    c.esi = Pop(c);  // 000967AA pop esi
    c.ebx = Pop(c);  // 000967AB pop ebx
    c.esp = c.ebp;  // 000967AC mov esp, ebp
    c.ebp = Pop(c);  // 000967AE pop ebp
    return Ret(c, 0x4);  // 000967AF ret 0x04
loc_000967B2:
    c.eax = 0u;  // 000967B2 xor eax, eax
    c.esp = c.ebp - 0x14u;  // 000967B4 lea esp, [ebp-0x14]
    c.edi = Pop(c);  // 000967B7 pop edi
    c.esi = Pop(c);  // 000967B8 pop esi
    c.ebx = Pop(c);  // 000967B9 pop ebx
    c.esp = c.ebp;  // 000967BA mov esp, ebp
    c.ebp = Pop(c);  // 000967BC pop ebp
    return Ret(c, 0x4);  // 000967BD ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(000966E0) { decomp::exact::FxEffectDef_CanReuseStages(ctx); }

// the array in ecx, the count on the stack (ret 4)
namespace decomp::exact {
// a stage array (ecx: data +0 of 0x3c-byte stages, capacity word +4, count word +6) given `count` stages: within its
// capacity, the new stages set up as FxStageTable_New does; above it, a new table (0x96cd0) with the old stages
// copied in, the old data given back with the allocator's flag (0x909948) off around it, and the capacity set too.
// 1, or 0 when out of memory
static void FxStageArray_Resize(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00096DF0 push ebx
    Push(c, c.ebp);  // 00096DF1 push ebp
    c.ebx = c.ecx;  // 00096DF2 mov ebx, ecx
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x4u)))));  // 00096DF4 movsx eax, word ptr [ebx+0x04]
    Push(c, c.esi);  // 00096DF8 push esi
    Push(c, c.edi);  // 00096DF9 push edi
    c.edi = R32(c.esp + 0x14u);  // 00096DFA mov edi, [esp+0x14]
    if (int32_t(c.edi) > int32_t(c.eax)) goto loc_00096E6F;  // 00096E00 jnle 0x00096E6F
    c.esi = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x6u)))));  // 00096E02 movsx esi, word ptr [ebx+0x06]
    ua = c.edi; ub = c.esi;
    c.ebp = 0x1u;  // 00096E08 mov ebp, 0x01
    if (int32_t(ua) <= int32_t(ub)) goto loc_00096E62;  // 00096E0D jle 0x00096E62
    c.eax = R32(c.ebx);  // 00096E0F mov eax, [ebx]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x3Cu));  // 00096E11 imul esi, esi, 0x3C
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(0x3Cu));  // 00096E14 imul edi, edi, 0x3C
    c.esi = c.esi + c.eax;  // 00096E17 add esi, eax
    c.edi = c.edi + c.eax;  // 00096E19 add edi, eax
    if (c.esi == c.edi) goto loc_00096E5E;  // 00096E1D jz 0x00096E5E
loc_00096E20:
    c.eax = 0u;  // 00096E20 xor eax, eax
    if (c.esi != c.eax) {  // 00096E24 jz 0x00096E57
        LoadSS(c, 0, R32(0x83EB34u));  // 00096E26 movss xmm0, dword ptr [0x0083EB34]
        W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 00096E2E movss [esi+0x04], xmm0
        LoadSS(c, 0, R32(0x7C5000u));  // 00096E33 movss xmm0, dword ptr [0x007C5000]
        c.ecx = c.esi + 0x18u;  // 00096E3B lea ecx, [esi+0x18]
        W32(c.esi, 0xAu);  // 00096E3E mov dword ptr [esi], 0x0A
        W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 00096E44 movss [esi+0x08], xmm0
        W32(c.esi + 0xCu, c.ebp);  // 00096E49 mov [esi+0x0C], ebp
        W32(c.esi + 0x10u, c.eax);  // 00096E4C mov [esi+0x10], eax
        W32(c.esi + 0x14u, c.eax);  // 00096E4F mov [esi+0x14], eax
        CallAt(c, 0x000A0840, 0x00096E57);  // 00096E52 call 0x000A0840
    }
    c.esi = c.esi + 0x3Cu;  // 00096E57 add esi, 0x3C
    if (c.esi != c.edi) goto loc_00096E20;  // 00096E5C jnz 0x00096E20
loc_00096E5E:
    c.edi = R32(c.esp + 0x14u);  // 00096E5E mov edi, [esp+0x14]
loc_00096E62:
    W16(c.ebx + 0x6u, uint16_t((c.edi & 0xFFFF)));  // 00096E62 mov word ptr [ebx+0x06], di
    c.edi = Pop(c);  // 00096E66 pop edi
    c.esi = Pop(c);  // 00096E67 pop esi
    c.eax = c.ebp;  // 00096E68 mov eax, ebp
    c.ebp = Pop(c);  // 00096E6A pop ebp
    c.ebx = Pop(c);  // 00096E6B pop ebx
    return Ret(c, 0x4);  // 00096E6C ret 0x04
loc_00096E6F:
    Push(c, c.edi);  // 00096E6F push edi
    c.ecx = c.ebx;  // 00096E70 mov ecx, ebx
    CallAt(c, 0x00096CD0, 0x00096E77);  // 00096E72 call 0x00096CD0
    c.ebp = c.eax;  // 00096E77 mov ebp, eax
    if (c.ebp == 0) goto loc_00096EF0;  // 00096E7B jz 0x00096EF0
    c.edx = 0u;  // 00096E7D xor edx, edx
    if (int16_t(uint32_t(R16(c.ebx + 0x6u))) <= int16_t((c.edx & 0xFFFF))) goto loc_00096EA5;  // 00096E83 jle 0x00096EA5
    c.eax = 0u;  // 00096E85 xor eax, eax
loc_00096E87:
    c.esi = R32(c.ebx);  // 00096E87 mov esi, [ebx]
    c.esi = c.esi + c.eax;  // 00096E89 add esi, eax
    c.edi = c.eax + c.ebp * 1;  // 00096E8B lea edi, [eax+ebp*1]
    c.ecx = 0xFu;  // 00096E8E mov ecx, 0x0F
    x86_rep_movs(c, kernel::g_base, 4);  // 00096E93 rep movsd
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x6u)))));  // 00096E95 movsx ecx, word ptr [ebx+0x06]
    c.edx = c.edx + 1u;  // 00096E99 inc edx
    c.eax = c.eax + 0x3Cu;  // 00096E9A add eax, 0x3C
    if (int32_t(c.edx) < int32_t(c.ecx)) goto loc_00096E87;  // 00096E9F jl 0x00096E87
    c.edi = R32(c.esp + 0x14u);  // 00096EA1 mov edi, [esp+0x14]
loc_00096EA5:
    if (R32(c.ebx) != 0x0u) {  // 00096EA8 jz 0x00096EDA
        c.esi = R32(0x909948u);  // 00096EAA mov esi, [0x00909948]
        c.ecx = R32(0x8BB760u);  // 00096EB0 mov ecx, [0x008BB760]
        W32(0x909948u, 0x0u);  // 00096EB6 mov dword ptr [0x00909948], 0x00
        c.eax = R32(c.ebx);  // 00096EC0 mov eax, [ebx]
        c.edx = R32(c.ecx);  // 00096EC2 mov edx, [ecx]
        Push(c, c.eax);  // 00096EC4 push eax
        CallAt(c, R32(c.edx + 0x8u), 0x00096EC8);  // 00096EC5 call [edx+0x08]
        c.eax = 0u;  // 00096EC8 xor eax, eax
        W32(0x909948u, c.esi);  // 00096ECA mov [0x00909948], esi
        W32(c.ebx, c.eax);  // 00096ED0 mov [ebx], eax
        W16(c.ebx + 0x4u, uint16_t((c.eax & 0xFFFF)));  // 00096ED2 mov word ptr [ebx+0x04], ax
        W16(c.ebx + 0x6u, uint16_t((c.eax & 0xFFFF)));  // 00096ED6 mov word ptr [ebx+0x06], ax
    }
    W16(c.ebx + 0x6u, uint16_t((c.edi & 0xFFFF)));  // 00096EDA mov word ptr [ebx+0x06], di
    W16(c.ebx + 0x4u, uint16_t((c.edi & 0xFFFF)));  // 00096EDE mov word ptr [ebx+0x04], di
    c.edi = Pop(c);  // 00096EE2 pop edi
    c.esi = Pop(c);  // 00096EE3 pop esi
    W32(c.ebx, c.ebp);  // 00096EE4 mov [ebx], ebp
    c.ebp = Pop(c);  // 00096EE6 pop ebp
    c.eax = 0x1u;  // 00096EE7 mov eax, 0x01
    c.ebx = Pop(c);  // 00096EEC pop ebx
    return Ret(c, 0x4);  // 00096EED ret 0x04
loc_00096EF0:
    c.edi = Pop(c);  // 00096EF0 pop edi
    c.esi = Pop(c);  // 00096EF1 pop esi
    c.ebp = Pop(c);  // 00096EF2 pop ebp
    c.eax = 0u;  // 00096EF3 xor eax, eax
    c.ebx = Pop(c);  // 00096EF5 pop ebx
    return Ret(c, 0x4);  // 00096EF6 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00096DF0) { decomp::exact::FxStageArray_Resize(ctx); }

// the domain in ecx; an unused value and the output on the stack (ret 8)
DECOMP_FUNC(000A6250) {
    decomp::FxCircleDomain_Generate(ctx.ecx, decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the domain in ecx; an unused value and the output on the stack (ret 8)
DECOMP_FUNC(000A5DB0) {
    decomp::FxDiscDomain_Generate(ctx.ecx, decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the domain in ecx; an unused value and the output on the stack (ret 8)
DECOMP_FUNC(000A53D0) {
    decomp::FxSphereDomain_Generate(ctx.ecx, decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the domain in ecx; an unused value and the output on the stack (ret 8)
DECOMP_FUNC(000A5710) {
    decomp::FxZHemisphereDomain_Generate(ctx.ecx, decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the domain in ecx; an unused value and the output on the stack (ret 8)
namespace decomp::exact {
static void FxYHemisphereDomain_Generate(X86Context& c) {
    Push(c, c.ebp);  // 000A5570 push ebp
    c.ebp = c.esp;  // 000A5571 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A5573 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2Cu;  // 000A5576 sub esp, 0x2C
    LoadSS(c, 1, R32(c.ecx + 0x1Cu));  // 000A5579 movss xmm1, dword ptr [ecx+0x1C]
    c.xmm[5] = X86Xmm{};  // 000A557E xorps xmm5, xmm5
    LoadSS(c, 2, R32(0x83EB20u));  // 000A5581 movss xmm2, dword ptr [0x0083EB20]
    c.eax = R32(0x909F6Cu);  // 000A5589 mov eax, [0x00909F6C]
    c.xmm[4] = c.xmm[1];  // 000A558E movaps xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 000A5591 mulss xmm4, xmm1
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[1].f[0];  // 000A5595 subss xmm5, xmm1
    c.xmm[0] = c.xmm[5];  // 000A5599 movaps xmm0, xmm5
    c.xmm[3] = c.xmm[1];  // 000A559C movaps xmm3, xmm1
    Push(c, c.esi);  // 000A559F push esi
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 000A55A0 subss xmm3, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[4]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 000A55A4 shufps xmm4, xmm4, 0x00
    c.esi = 0u;  // 000A55A8 xor esi, esi
    W32(c.esp + 0x8u, c.xmm[3].u[0]);  // 000A55AA movss [esp+0x08], xmm3
    goto loc_000A55C0;  // 000A55B0 jmp 0x000A55C0
loc_000A55B2:
    LoadSS(c, 3, R32(c.esp + 0x8u));  // 000A55B2 movss xmm3, dword ptr [esp+0x08]
    goto loc_000A55C0;  // 000A55B8 jmp 0x000A55C0
loc_000A55C0:
    c.edx = c.eax;  // 000A55C0 mov edx, eax
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x3E39B193u));  // 000A55C2 imul edx, edx, 0x3E39B193
    c.eax = 0x3039u;  // 000A55C8 mov eax, 0x3039
    c.eax = c.eax - c.edx;  // 000A55CD sub eax, edx
    c.eax = c.eax & 0x7FFFFFFFu;  // 000A55CF and eax, 0x7FFFFFFF
    c.edx = c.eax;  // 000A55D4 mov edx, eax
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3E39B193u));  // 000A55D6 imul eax, eax, 0x3E39B193
    c.edx = c.edx >> 8u;  // 000A55DC shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 000A55DF or edx, 0x3F800000
    W32(c.esp + 0xCu, c.edx);  // 000A55E5 mov [esp+0x0C], edx
    LoadSS(c, 7, R32(c.esp + 0xCu));  // 000A55E9 movss xmm7, dword ptr [esp+0x0C]
    c.edx = 0x3039u;  // 000A55EF mov edx, 0x3039
    c.edx = c.edx - c.eax;  // 000A55F4 sub edx, eax
    c.edx = c.edx & 0x7FFFFFFFu;  // 000A55F6 and edx, 0x7FFFFFFF
    c.eax = c.edx;  // 000A55FC mov eax, edx
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x3E39B193u));  // 000A55FE imul edx, edx, 0x3E39B193
    c.eax = c.eax >> 8u;  // 000A5604 shr eax, 0x08
    c.eax = c.eax | 0x3F800000u;  // 000A5607 or eax, 0x3F800000
    W32(c.esp + 0xCu, c.eax);  // 000A560C mov [esp+0x0C], eax
    c.eax = 0x3039u;  // 000A5610 mov eax, 0x3039
    c.eax = c.eax - c.edx;  // 000A5615 sub eax, edx
    c.eax = c.eax & 0x7FFFFFFFu;  // 000A5617 and eax, 0x7FFFFFFF
    c.xmm[0] = c.xmm[5];  // 000A561C movaps xmm0, xmm5
    c.xmm[6] = c.xmm[1];  // 000A561F movaps xmm6, xmm1
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[0].f[0];  // 000A5622 subss xmm6, xmm0
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[2].f[0];  // 000A5626 subss xmm7, xmm2
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[7].f[0];  // 000A562A mulss xmm6, xmm7
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[0].f[0];  // 000A562E addss xmm6, xmm0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000A5632 movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[6].u[0]);  // 000A5638 movss [esp+0x10], xmm6
    c.edx = c.eax;  // 000A563E mov edx, eax
    c.edx = c.edx >> 8u;  // 000A5640 shr edx, 0x08
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 000A5643 subss xmm0, xmm2
    c.edx = c.edx | 0x3F800000u;  // 000A5647 or edx, 0x3F800000
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 000A564D mulss xmm0, xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000A5651 movss [esp+0x14], xmm0
    W32(c.esp + 0xCu, c.edx);  // 000A5657 mov [esp+0x0C], edx
    LoadSS(c, 6, R32(c.esp + 0xCu));  // 000A565B movss xmm6, dword ptr [esp+0x0C]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[2].f[0];  // 000A5661 subss xmm6, xmm2
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[3].f[0];  // 000A5665 mulss xmm6, xmm3
    c.xmm[0] = c.xmm[5];  // 000A5669 movaps xmm0, xmm5
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[0].f[0];  // 000A566C addss xmm6, xmm0
    W32(c.esp + 0x18u, c.xmm[6].u[0]);  // 000A5670 movss [esp+0x18], xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000A5676 movaps xmm3, [esp+0x10]
    c.xmm[0] = c.xmm[3];  // 000A567B movaps xmm0, xmm3
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A567E mulps xmm0, xmm3
    c.xmm[6] = c.xmm[0];  // 000A5681 movaps xmm6, xmm0
    { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[2]; c.xmm[6].u[1] = a.u[2]; c.xmm[6].u[2] = b.u[2]; c.xmm[6].u[3] = b.u[2]; }  // 000A5684 shufps xmm6, xmm0, 0xAA
    c.xmm[7] = c.xmm[0];  // 000A5688 movaps xmm7, xmm0
    { X86Xmm a = c.xmm[7], b = c.xmm[0]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[1]; c.xmm[7].u[2] = b.u[1]; c.xmm[7].u[3] = b.u[1]; }  // 000A568B shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 000A568F addss xmm0, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 000A5693 addss xmm0, xmm6
    c.xmm[6] = c.xmm[4];  // 000A5697 movaps xmm6, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A569A movaps [esp+0x20], xmm0
    { c.xmm[6].u[0] = sse_cmp(c.xmm[6].f[0], c.xmm[0].f[0], 2); }  // 000A569F cmpss xmm6, xmm0, 0x02
    W32(c.esp + 0x20u, c.xmm[6].u[0]);  // 000A56A4 movss [esp+0x20], xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A56AA movaps xmm0, [esp+0x20]
    { c.edx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 000A56AF movmskps edx, xmm0
    SetLow8(c.edx, (c.edx & 0xFF) ^ 0xFFu);  // 000A56B2 xor dl, 0xFF
    if (((c.edx & 0xFF) & 0x1u) == 0) {  // 000A56B8 jnz 0x000A56C4
        c.esi = c.esi + 1u;  // 000A56BA inc esi
        if (int32_t(c.esi) < int32_t(0x64u)) goto loc_000A55B2;  // 000A56BE jl 0x000A55B2
    }
    W32(0x909F6Cu, c.eax);  // 000A56C4 mov [0x00909F6C], eax
    c.ecx = c.ecx + 0x10u;  // 000A56C9 add ecx, 0x10
    c.eax = R32(c.ecx);  // 000A56CC mov eax, [ecx]
    c.edx = R32(c.ecx + 0x4u);  // 000A56CE mov edx, [ecx+0x04]
    W32(c.esp + 0x10u, c.eax);  // 000A56D1 mov [esp+0x10], eax
    c.eax = R32(c.ecx + 0x8u);  // 000A56D5 mov eax, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000A56D8 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x18u, c.eax);  // 000A56DB mov [esp+0x18], eax
    c.eax = R32(c.ebp + 0xCu);  // 000A56DF mov eax, [ebp+0x0C]
    W32(c.esp + 0x14u, c.edx);  // 000A56E2 mov [esp+0x14], edx
    W32(c.esp + 0x1Cu, c.ecx);  // 000A56E6 mov [esp+0x1C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A56EA movaps xmm0, [esp+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 000A56EF addps xmm3, xmm0
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 000A56F2 movss xmm0, dword ptr [eax+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 000A56F7 movups [eax], xmm3
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 000A56FA movss [eax+0x0C], xmm0
    c.esi = Pop(c);  // 000A56FF pop esi
    c.esp = c.ebp;  // 000A5700 mov esp, ebp
    c.ebp = Pop(c);  // 000A5702 pop ebp
    return Ret(c, 0x8);  // 000A5703 ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(000A5570) { decomp::exact::FxYHemisphereDomain_Generate(ctx); }

// the domain in ecx; an unused value and the output on the stack (ret 8)
namespace decomp::exact {
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
[[maybe_unused]] static inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
[[maybe_unused]] static inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
// a point on a sphere domain's surface (ecx: centre +0x10, radius +0x1c): three random numbers (seed 0x909f6c as
// FxLineDomain_Generate) each times 0x83eba8 less 1, through 16-byte aligned locals, made unit length by rsqrtss and
// one Newton step (0x7c90c0, 0x7c9100, 0x7c9110; 0x7c9140 when the length squared is 0), times the radius, the centre
// added; into `out` with its fourth value kept. eax `out`, xmm0 the point
static void FxSphereSurfaceDomain_Generate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000A58B0 push ebp
    c.ebp = c.esp;  // 000A58B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A58B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x30u;  // 000A58B6 sub esp, 0x30
    c.edx = R32(0x909F6Cu);  // 000A58B9 mov edx, [0x00909F6C]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x3E39B193u));  // 000A58BF imul edx, edx, 0x3E39B193
    LoadSS(c, 0, R32(0x83EB20u));  // 000A58C5 movss xmm0, dword ptr [0x0083EB20]
    c.eax = 0x3039u;  // 000A58CD mov eax, 0x3039
    c.eax = c.eax - c.edx;  // 000A58D2 sub eax, edx
    c.eax = c.eax & 0x7FFFFFFFu;  // 000A58D4 and eax, 0x7FFFFFFF
    c.edx = c.eax;  // 000A58D9 mov edx, eax
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3E39B193u));  // 000A58DB imul eax, eax, 0x3E39B193
    LoadSS(c, 1, R32(0x83EBA8u));  // 000A58E1 movss xmm1, dword ptr [0x0083EBA8]
    c.edx = c.edx >> 8u;  // 000A58E9 shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 000A58EC or edx, 0x3F800000
    W32(c.esp + 0xCu, c.edx);  // 000A58F2 mov [esp+0x0C], edx
    LoadSS(c, 2, R32(c.esp + 0xCu));  // 000A58F6 movss xmm2, dword ptr [esp+0x0C]
    c.edx = 0x3039u;  // 000A58FC mov edx, 0x3039
    c.edx = c.edx - c.eax;  // 000A5901 sub edx, eax
    c.edx = c.edx & 0x7FFFFFFFu;  // 000A5903 and edx, 0x7FFFFFFF
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 000A5909 subss xmm2, xmm0
    c.eax = c.edx;  // 000A590D mov eax, edx
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x3E39B193u));  // 000A590F imul edx, edx, 0x3E39B193
    c.eax = c.eax >> 8u;  // 000A5915 shr eax, 0x08
    c.eax = c.eax | 0x3F800000u;  // 000A5918 or eax, 0x3F800000
    W32(c.esp + 0xCu, c.eax);  // 000A591D mov [esp+0x0C], eax
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 000A5921 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 000A5925 subss xmm2, xmm0
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 000A5929 movss [esp+0x10], xmm2
    LoadSS(c, 2, R32(c.esp + 0xCu));  // 000A592F movss xmm2, dword ptr [esp+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 000A5935 subss xmm2, xmm0
    c.eax = 0x3039u;  // 000A5939 mov eax, 0x3039
    c.eax = c.eax - c.edx;  // 000A593E sub eax, edx
    c.eax = c.eax & 0x7FFFFFFFu;  // 000A5940 and eax, 0x7FFFFFFF
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 000A5945 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 000A5949 subss xmm2, xmm0
    W32(0x909F6Cu, c.eax);  // 000A594D mov [0x00909F6C], eax
    LoadSS(c, 3, R32(c.ecx + 0x1Cu));  // 000A5952 movss xmm3, dword ptr [ecx+0x1C]
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 000A5957 movss [esp+0x14], xmm2
    c.eax = c.eax >> 8u;  // 000A595D shr eax, 0x08
    c.eax = c.eax | 0x3F800000u;  // 000A5960 or eax, 0x3F800000
    W32(c.esp + 0xCu, c.eax);  // 000A5965 mov [esp+0x0C], eax
    LoadSS(c, 2, R32(c.esp + 0xCu));  // 000A5969 movss xmm2, dword ptr [esp+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 000A596F subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 000A5973 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 000A5977 subss xmm2, xmm0
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 000A597B movss [esp+0x18], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A5981 movaps xmm1, [esp+0x10]
    c.xmm[0] = c.xmm[1];  // 000A5986 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A5989 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000A598C movaps xmm2, xmm0
    c.xmm[4] = c.xmm[0];  // 000A598F movaps xmm4, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000A5992 shufps xmm2, xmm0, 0xAA
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000A5996 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 000A599A addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A599E addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A59A2 movaps [esp+0x10], xmm0
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 000A59A7 movss xmm2, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], F(0x83EAFCu)));  // 000A59B4 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.edx = c.ecx + 0x10u;  // 000A59B8 lea edx, [ecx+0x10]
    if (EvenParity(ua & ub)) {  // 000A59BB jnp 0x000A5A0B
        { uint32_t ea = (uint32_t)(0x7C90C0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A59BD movaps xmm2, [0x007C90C0]
        { uint32_t ea = (uint32_t)(0x7C9110u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000A59C4 movaps xmm4, [0x007C9110]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = ~a & b; } }  // 000A59CB andnps xmm2, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000A59CE movaps [esp+0x10], xmm2
        { float a = c.xmm[0].f[0], b = c.xmm[2].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 000A59D3 rsqrtss xmm0, xmm2
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000A59D7 movss [esp+0x10], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A59DD movaps xmm0, [esp+0x10]
        c.xmm[5] = c.xmm[0];  // 000A59E2 movaps xmm5, xmm0
        c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[0].f[0];  // 000A59E5 mulss xmm5, xmm0
        c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[2].f[0];  // 000A59E9 mulss xmm5, xmm2
        { uint32_t ea = (uint32_t)(0x7C9100u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A59ED movaps xmm2, [0x007C9100]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[5].f[0];  // 000A59F4 subss xmm2, xmm5
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 000A59F8 mulss xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 000A59FC mulss xmm2, xmm4
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000A5A00 movaps [esp+0x20], xmm2
        c.eax = c.esp + 0x20u;  // 000A5A05 lea eax, [esp+0x20]
        goto loc_000A5A10;  // 000A5A09 jmp 0x000A5A10
    }
    c.eax = 0x7C9140u;  // 000A5A0B mov eax, 0x7C9140
loc_000A5A10:
    c.ecx = R32(c.eax);  // 000A5A10 mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 000A5A12 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000A5A16 mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 000A5A19 mov [esp+0x14], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000A5A1D mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A5A20 mov eax, [eax+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 000A5A23 mov [esp+0x18], ecx
    c.ecx = R32(c.edx);  // 000A5A27 mov ecx, [edx]
    W32(c.esp + 0x1Cu, c.eax);  // 000A5A29 mov [esp+0x1C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A5A2D movaps xmm0, [esp+0x10]
    c.eax = R32(c.edx + 0x4u);  // 000A5A32 mov eax, [edx+0x04]
    c.xmm[2] = c.xmm[0];  // 000A5A35 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 000A5A38 shufps xmm2, xmm0, 0x00
    W32(c.esp + 0x10u, c.ecx);  // 000A5A3C mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000A5A40 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000A5A43 mov edx, [edx+0x0C]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A5A46 mulps xmm1, xmm2
    c.xmm[0].u[0] = c.xmm[3].u[0];  // 000A5A49 movss xmm0, xmm3
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000A5A4D shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A5A51 mulps xmm1, xmm0
    W32(c.esp + 0x14u, c.eax);  // 000A5A54 mov [esp+0x14], eax
    c.eax = R32(c.ebp + 0xCu);  // 000A5A58 mov eax, [ebp+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 000A5A5B mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 000A5A5F mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A5A63 movaps xmm0, [esp+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000A5A68 addps xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0xCu));  // 000A5A6B movss xmm1, dword ptr [eax+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A5A70 movups [eax], xmm0
    W32(c.eax + 0xCu, c.xmm[1].u[0]);  // 000A5A73 movss [eax+0x0C], xmm1
    c.esp = c.ebp;  // 000A5A78 mov esp, ebp
    c.ebp = Pop(c);  // 000A5A7A pop ebp
    return Ret(c, 0x8);  // 000A5A7B ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(000A58B0) { decomp::exact::FxSphereSurfaceDomain_Generate(ctx); }

// the array in ecx, the item on the stack (ret 4)
DECOMP_FUNC(00029820) {
    ctx.eax = decomp::FxArray16_Push(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// cdecl: the output and the matrix
DECOMP_FUNC(0009FF50) {
    decomp::FxMatrix_RigidInverse(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the table in ecx, the count on the stack (ret 4)
namespace decomp::exact {
// an emitter table (ecx: data +0 of 0x2c-byte entries, capacity word +4, count word +6) given `count` entries:
// within its capacity, the new entries cleared; above it, a new table (0x96d70) with the old entries copied in, the
// old data given back with the allocator's flag (0x909948) off around it, and the capacity set too. 1, or 0 when out
// of memory
static void FxEmitterTable_Resize(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00096F00 push ebx
    Push(c, c.ebp);  // 00096F01 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00096F02 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00096F06 push esi
    c.esi = c.ecx;  // 00096F07 mov esi, ecx
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x4u)))));  // 00096F09 movsx eax, word ptr [esi+0x04]
    ua = c.ebp; ub = c.eax;
    Push(c, c.edi);  // 00096F0F push edi
    if (int32_t(ua) > int32_t(ub)) goto loc_00096F6F;  // 00096F10 jnle 0x00096F6F
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x6u)))));  // 00096F12 movsx eax, word ptr [esi+0x06]
    if (int32_t(c.ebp) <= int32_t(c.eax)) goto loc_00096F5F;  // 00096F18 jle 0x00096F5F
    c.edx = R32(c.esi);  // 00096F1A mov edx, [esi]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x2Cu));  // 00096F1C imul eax, eax, 0x2C
    c.ecx = c.ebp;  // 00096F1F mov ecx, ebp
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x2Cu));  // 00096F21 imul ecx, ecx, 0x2C
    c.eax = c.eax + c.edx;  // 00096F24 add eax, edx
    c.ecx = c.ecx + c.edx;  // 00096F26 add ecx, edx
    if (c.eax == c.ecx) goto loc_00096F5F;  // 00096F2A jz 0x00096F5F
    c.edx = 0u;  // 00096F2C xor edx, edx
    c.edi = c.edi;  // 00096F2E mov edi, edi
loc_00096F30:
    if (c.eax != c.edx) {  // 00096F32 jz 0x00096F58
        c.edi = 0u;  // 00096F34 xor edi, edi
        c.ebx = c.eax;  // 00096F36 mov ebx, eax
        W32(c.ebx, c.edi);  // 00096F38 mov [ebx], edi
        W32(c.ebx + 0x4u, c.edi);  // 00096F3A mov [ebx+0x04], edi
        W32(c.ebx + 0x8u, c.edi);  // 00096F3D mov [ebx+0x08], edi
        W32(c.ebx + 0xCu, c.edi);  // 00096F40 mov [ebx+0x0C], edi
        W32(c.ebx + 0x10u, c.edi);  // 00096F43 mov [ebx+0x10], edi
        W32(c.ebx + 0x14u, c.edi);  // 00096F46 mov [ebx+0x14], edi
        W32(c.ebx + 0x18u, c.edi);  // 00096F49 mov [ebx+0x18], edi
        W32(c.ebx + 0x1Cu, c.edi);  // 00096F4C mov [ebx+0x1C], edi
        W32(c.eax + 0x20u, c.edx);  // 00096F4F mov [eax+0x20], edx
        W32(c.eax + 0x24u, c.edx);  // 00096F52 mov [eax+0x24], edx
        W32(c.eax + 0x28u, c.edx);  // 00096F55 mov [eax+0x28], edx
    }
    c.eax = c.eax + 0x2Cu;  // 00096F58 add eax, 0x2C
    if (c.eax != c.ecx) goto loc_00096F30;  // 00096F5D jnz 0x00096F30
loc_00096F5F:
    c.edi = Pop(c);  // 00096F5F pop edi
    W16(c.esi + 0x6u, uint16_t((c.ebp & 0xFFFF)));  // 00096F60 mov word ptr [esi+0x06], bp
    c.esi = Pop(c);  // 00096F64 pop esi
    c.ebp = Pop(c);  // 00096F65 pop ebp
    c.eax = 0x1u;  // 00096F66 mov eax, 0x01
    c.ebx = Pop(c);  // 00096F6B pop ebx
    return Ret(c, 0x4);  // 00096F6C ret 0x04
loc_00096F6F:
    Push(c, c.ebp);  // 00096F6F push ebp
    c.ecx = c.esi;  // 00096F70 mov ecx, esi
    CallAt(c, 0x00096D70, 0x00096F77);  // 00096F72 call 0x00096D70
    c.ebx = c.eax;  // 00096F77 mov ebx, eax
    if (c.ebx == 0) goto loc_00097035;  // 00096F7B jz 0x00097035
    c.edx = 0u;  // 00096F81 xor edx, edx
    if (int16_t(uint32_t(R16(c.esi + 0x6u))) <= int16_t((c.edx & 0xFFFF))) goto loc_00096FEA;  // 00096F87 jle 0x00096FEA
    c.edi = 0xFFFFFFF8u;  // 00096F89 mov edi, 0xFFFFFFF8
    c.ecx = c.ebx + 0x8u;  // 00096F8E lea ecx, [ebx+0x08]
    c.edi = c.edi - c.ebx;  // 00096F91 sub edi, ebx
loc_00096F93:
    c.ebp = R32(c.esi);  // 00096F93 mov ebp, [esi]
    c.eax = c.edi + c.ecx * 1;  // 00096F95 lea eax, [edi+ecx*1]
    c.eax = c.eax + c.ebp;  // 00096F98 add eax, ebp
    c.ebp = R32(c.eax);  // 00096F9A mov ebp, [eax]
    W32(c.ecx - 0x8u, c.ebp);  // 00096F9C mov [ecx-0x08], ebp
    c.ebp = R32(c.eax + 0x4u);  // 00096F9F mov ebp, [eax+0x04]
    W32(c.ecx - 0x4u, c.ebp);  // 00096FA2 mov [ecx-0x04], ebp
    c.ebp = R32(c.eax + 0x8u);  // 00096FA5 mov ebp, [eax+0x08]
    W32(c.ecx, c.ebp);  // 00096FA8 mov [ecx], ebp
    c.ebp = R32(c.eax + 0xCu);  // 00096FAA mov ebp, [eax+0x0C]
    W32(c.ecx + 0x4u, c.ebp);  // 00096FAD mov [ecx+0x04], ebp
    c.ebp = R32(c.eax + 0x10u);  // 00096FB0 mov ebp, [eax+0x10]
    W32(c.ecx + 0x8u, c.ebp);  // 00096FB3 mov [ecx+0x08], ebp
    c.ebp = R32(c.eax + 0x14u);  // 00096FB6 mov ebp, [eax+0x14]
    W32(c.ecx + 0xCu, c.ebp);  // 00096FB9 mov [ecx+0x0C], ebp
    c.ebp = R32(c.eax + 0x18u);  // 00096FBC mov ebp, [eax+0x18]
    W32(c.ecx + 0x10u, c.ebp);  // 00096FBF mov [ecx+0x10], ebp
    c.ebp = R32(c.eax + 0x1Cu);  // 00096FC2 mov ebp, [eax+0x1C]
    W32(c.ecx + 0x14u, c.ebp);  // 00096FC5 mov [ecx+0x14], ebp
    c.ebp = R32(c.eax + 0x20u);  // 00096FC8 mov ebp, [eax+0x20]
    W32(c.ecx + 0x18u, c.ebp);  // 00096FCB mov [ecx+0x18], ebp
    c.ebp = R32(c.eax + 0x24u);  // 00096FCE mov ebp, [eax+0x24]
    W32(c.ecx + 0x1Cu, c.ebp);  // 00096FD1 mov [ecx+0x1C], ebp
    c.eax = R32(c.eax + 0x28u);  // 00096FD4 mov eax, [eax+0x28]
    W32(c.ecx + 0x20u, c.eax);  // 00096FD7 mov [ecx+0x20], eax
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x6u)))));  // 00096FDA movsx eax, word ptr [esi+0x06]
    c.edx = c.edx + 1u;  // 00096FDE inc edx
    c.ecx = c.ecx + 0x2Cu;  // 00096FDF add ecx, 0x2C
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_00096F93;  // 00096FE4 jl 0x00096F93
    c.ebp = R32(c.esp + 0x14u);  // 00096FE6 mov ebp, [esp+0x14]
loc_00096FEA:
    if (R32(c.esi) != 0x0u) {  // 00096FED jz 0x0009701F
        c.edi = R32(0x909948u);  // 00096FEF mov edi, [0x00909948]
        c.ecx = R32(0x8BB760u);  // 00096FF5 mov ecx, [0x008BB760]
        W32(0x909948u, 0x0u);  // 00096FFB mov dword ptr [0x00909948], 0x00
        c.eax = R32(c.esi);  // 00097005 mov eax, [esi]
        c.edx = R32(c.ecx);  // 00097007 mov edx, [ecx]
        Push(c, c.eax);  // 00097009 push eax
        CallAt(c, R32(c.edx + 0x8u), 0x0009700D);  // 0009700A call [edx+0x08]
        c.eax = 0u;  // 0009700D xor eax, eax
        W32(0x909948u, c.edi);  // 0009700F mov [0x00909948], edi
        W32(c.esi, c.eax);  // 00097015 mov [esi], eax
        W16(c.esi + 0x4u, uint16_t((c.eax & 0xFFFF)));  // 00097017 mov word ptr [esi+0x04], ax
        W16(c.esi + 0x6u, uint16_t((c.eax & 0xFFFF)));  // 0009701B mov word ptr [esi+0x06], ax
    }
    c.edi = Pop(c);  // 0009701F pop edi
    W32(c.esi, c.ebx);  // 00097020 mov [esi], ebx
    W16(c.esi + 0x6u, uint16_t((c.ebp & 0xFFFF)));  // 00097022 mov word ptr [esi+0x06], bp
    W16(c.esi + 0x4u, uint16_t((c.ebp & 0xFFFF)));  // 00097026 mov word ptr [esi+0x04], bp
    c.esi = Pop(c);  // 0009702A pop esi
    c.ebp = Pop(c);  // 0009702B pop ebp
    c.eax = 0x1u;  // 0009702C mov eax, 0x01
    c.ebx = Pop(c);  // 00097031 pop ebx
    return Ret(c, 0x4);  // 00097032 ret 0x04
loc_00097035:
    c.edi = Pop(c);  // 00097035 pop edi
    c.esi = Pop(c);  // 00097036 pop esi
    c.ebp = Pop(c);  // 00097037 pop ebp
    c.eax = 0u;  // 00097038 xor eax, eax
    c.ebx = Pop(c);  // 0009703A pop ebx
    return Ret(c, 0x4);  // 0009703B ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00096F00) { decomp::exact::FxEmitterTable_Resize(ctx); }

// the pool in ecx, the output on the stack (ret 4)
DECOMP_FUNC(0009B830) {
    ctx.eax = decomp::FxPool_GetStats(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// cdecl: the output, the lights, the axis, the light set and the sphere
DECOMP_FUNC(0009DC30) {
    ctx.eax = decomp::FxNode_ComputeObjectLights(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                 decomp::Arg(ctx, 3), decomp::Arg(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

// the op in ecx; seven arguments on the stack (ret 0x1c); the depth left on the x87 stack
DECOMP_FUNC(0009EF90) {
    ctx.eax = decomp::FxOp_SetupNode(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                     decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5),
                                     decomp::Arg(ctx, 6));
    ctx.esp += 4 + 0x1C;
}

// the op in ecx; six arguments, the fourth the sphere, on the stack (ret 0x18)
DECOMP_FUNC(0009CD30) {
    ctx.eax = decomp::FxOp31_AddToList(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                       decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5));
    ctx.esp += 4 + 0x18;
}

// the op in ecx; six arguments, the fourth the sphere, on the stack (ret 0x18)
DECOMP_FUNC(0009E240) {
    ctx.eax = decomp::FxOp1d5_AddToList(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                        decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5));
    ctx.esp += 4 + 0x18;
}

// cdecl: the parameter block
namespace decomp::exact {
// the "Shmp" renderer (0x40 bytes of the allocator, aligned 16, set up by 0x9e1c0) from a parameter block
// (`params` +0: ten 16-byte rows): a description in locals (the rows' second values, then four 1s) filled by 0x991a0
// with the tenth row passed by value; the locals the compiler used for the copies keep the last row's values. eax
// the renderer, or 0
static void FxRenderer_NewShrimp(X86Context& c) {
    c.esp = c.esp - 0x44u;  // 00098650 sub esp, 0x44
    c.eax = R32(c.esp + 0x48u);  // 00098653 mov eax, [esp+0x48]
    c.eax = R32(c.eax);  // 00098657 mov eax, [eax]
    LoadSS(c, 0, R32(0x83EB20u));  // 00098659 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00098661 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00098667 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0009866D movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00098673 movss [esp+0x40], xmm0
    Push(c, c.esi);  // 00098679 push esi
    c.esi = 0u;  // 0009867A xor esi, esi
    W32(c.esp + 0x14u, c.esi);  // 0009867C mov [esp+0x14], esi
    W32(c.esp + 0x18u, c.esi);  // 00098680 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.esi);  // 00098684 mov [esp+0x1C], esi
    W32(c.esp + 0x20u, c.esi);  // 00098688 mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.esi);  // 0009868C mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.esi);  // 00098690 mov [esp+0x28], esi
    W32(c.esp + 0x2Cu, c.esi);  // 00098694 mov [esp+0x2C], esi
    W32(c.esp + 0x30u, c.esi);  // 00098698 mov [esp+0x30], esi
    W32(c.esp + 0x34u, c.esi);  // 0009869C mov [esp+0x34], esi
    c.edx = c.eax;  // 000986A0 mov edx, eax
    c.ecx = R32(c.edx);  // 000986A2 mov ecx, [edx]
    W32(c.esp + 0x4u, c.ecx);  // 000986A4 mov [esp+0x04], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000986A8 mov ecx, [edx+0x04]
    Push(c, c.edi);  // 000986AB push edi
    c.edi = R32(c.edx + 0x8u);  // 000986AC mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000986AF mov edx, [edx+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 000986B2 mov [esp+0x18], ecx
    W32(c.esp + 0x14u, c.edx);  // 000986B6 mov [esp+0x14], edx
    c.ecx = c.eax + 0x10u;  // 000986BA lea ecx, [eax+0x10]
    c.edx = c.ecx;  // 000986BD mov edx, ecx
    c.ecx = R32(c.edx);  // 000986BF mov ecx, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 000986C1 mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000986C5 mov ecx, [edx+0x04]
    W32(c.esp + 0x10u, c.edi);  // 000986C8 mov [esp+0x10], edi
    c.edi = R32(c.edx + 0x8u);  // 000986CC mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000986CF mov edx, [edx+0x0C]
    W32(c.esp + 0x1Cu, c.ecx);  // 000986D2 mov [esp+0x1C], ecx
    W32(c.esp + 0x14u, c.edx);  // 000986D6 mov [esp+0x14], edx
    c.ecx = c.eax + 0x20u;  // 000986DA lea ecx, [eax+0x20]
    c.edx = c.ecx;  // 000986DD mov edx, ecx
    c.ecx = R32(c.edx);  // 000986DF mov ecx, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 000986E1 mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000986E5 mov ecx, [edx+0x04]
    W32(c.esp + 0x10u, c.edi);  // 000986E8 mov [esp+0x10], edi
    c.edi = R32(c.edx + 0x8u);  // 000986EC mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000986EF mov edx, [edx+0x0C]
    W32(c.esp + 0x20u, c.ecx);  // 000986F2 mov [esp+0x20], ecx
    W32(c.esp + 0x14u, c.edx);  // 000986F6 mov [esp+0x14], edx
    c.ecx = c.eax + 0x30u;  // 000986FA lea ecx, [eax+0x30]
    c.edx = c.ecx;  // 000986FD mov edx, ecx
    c.ecx = R32(c.edx);  // 000986FF mov ecx, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 00098701 mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00098705 mov ecx, [edx+0x04]
    W32(c.esp + 0x10u, c.edi);  // 00098708 mov [esp+0x10], edi
    c.edi = R32(c.edx + 0x8u);  // 0009870C mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009870F mov edx, [edx+0x0C]
    W32(c.esp + 0x24u, c.ecx);  // 00098712 mov [esp+0x24], ecx
    W32(c.esp + 0x14u, c.edx);  // 00098716 mov [esp+0x14], edx
    c.ecx = c.eax + 0x40u;  // 0009871A lea ecx, [eax+0x40]
    c.edx = c.ecx;  // 0009871D mov edx, ecx
    c.ecx = R32(c.edx);  // 0009871F mov ecx, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 00098721 mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00098725 mov ecx, [edx+0x04]
    W32(c.esp + 0x10u, c.edi);  // 00098728 mov [esp+0x10], edi
    c.edi = R32(c.edx + 0x8u);  // 0009872C mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009872F mov edx, [edx+0x0C]
    W32(c.esp + 0x28u, c.ecx);  // 00098732 mov [esp+0x28], ecx
    W32(c.esp + 0x14u, c.edx);  // 00098736 mov [esp+0x14], edx
    c.ecx = c.eax + 0x50u;  // 0009873A lea ecx, [eax+0x50]
    c.edx = c.ecx;  // 0009873D mov edx, ecx
    c.ecx = R32(c.edx);  // 0009873F mov ecx, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 00098741 mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00098745 mov ecx, [edx+0x04]
    W32(c.esp + 0x10u, c.edi);  // 00098748 mov [esp+0x10], edi
    c.edi = R32(c.edx + 0x8u);  // 0009874C mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009874F mov edx, [edx+0x0C]
    W32(c.esp + 0x2Cu, c.ecx);  // 00098752 mov [esp+0x2C], ecx
    c.ecx = c.eax + 0x60u;  // 00098756 lea ecx, [eax+0x60]
    W32(c.esp + 0x14u, c.edx);  // 00098759 mov [esp+0x14], edx
    c.edx = c.ecx;  // 0009875D mov edx, ecx
    c.ecx = R32(c.edx);  // 0009875F mov ecx, [edx]
    W32(c.esp + 0x10u, c.edi);  // 00098761 mov [esp+0x10], edi
    W32(c.esp + 0x8u, c.ecx);  // 00098765 mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00098769 mov ecx, [edx+0x04]
    c.edi = R32(c.edx + 0x8u);  // 0009876C mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009876F mov edx, [edx+0x0C]
    W32(c.esp + 0x30u, c.ecx);  // 00098772 mov [esp+0x30], ecx
    W32(c.esp + 0x14u, c.edx);  // 00098776 mov [esp+0x14], edx
    c.ecx = c.eax + 0x70u;  // 0009877A lea ecx, [eax+0x70]
    c.edx = c.ecx;  // 0009877D mov edx, ecx
    c.ecx = R32(c.edx);  // 0009877F mov ecx, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 00098781 mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00098785 mov ecx, [edx+0x04]
    W32(c.esp + 0x10u, c.edi);  // 00098788 mov [esp+0x10], edi
    c.edi = R32(c.edx + 0x8u);  // 0009878C mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009878F mov edx, [edx+0x0C]
    W32(c.esp + 0x34u, c.ecx);  // 00098792 mov [esp+0x34], ecx
    W32(c.esp + 0x14u, c.edx);  // 00098796 mov [esp+0x14], edx
    c.ecx = c.eax + 0x80u;  // 0009879A lea ecx, [eax+0x80]
    c.edx = c.ecx;  // 000987A0 mov edx, ecx
    c.ecx = R32(c.edx);  // 000987A2 mov ecx, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 000987A4 mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000987A8 mov ecx, [edx+0x04]
    W32(c.esp + 0x10u, c.edi);  // 000987AB mov [esp+0x10], edi
    c.edi = R32(c.edx + 0x8u);  // 000987AF mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000987B2 mov edx, [edx+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 000987B5 mov [esp+0x38], ecx
    c.eax = c.eax + 0x90u;  // 000987B9 add eax, 0x90
    W32(c.esp + 0x14u, c.edx);  // 000987BE mov [esp+0x14], edx
    c.edx = R32(c.eax);  // 000987C2 mov edx, [eax]
    c.esp = c.esp - 0x10u;  // 000987C4 sub esp, 0x10
    c.ecx = c.esp;  // 000987C7 mov ecx, esp
    W32(c.ecx, c.edx);  // 000987C9 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 000987CB mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 000987CE mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 000987D1 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000987D4 mov eax, [eax+0x0C]
    W32(c.ecx + 0x8u, c.edx);  // 000987D7 mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 000987DA mov [ecx+0x0C], eax
    c.ecx = c.esp + 0x28u;  // 000987DD lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, c.edi);  // 000987E1 mov [esp+0x20], edi
    CallAt(c, 0x000991A0, 0x000987EA);  // 000987E5 call 0x000991A0
    c.ecx = R32(0x8BB760u);  // 000987EA mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 000987F0 mov edx, [ecx]
    Push(c, 0x10u);  // 000987F2 push 0x10
    Push(c, 0x40u);  // 000987F4 push 0x40
    CallAt(c, R32(c.edx + 0x4u), 0x000987F9);  // 000987F6 call [edx+0x04]
    if (c.eax != c.esi) {  // 000987FB jz 0x0009880F
        c.ecx = c.esp + 0x18u;  // 000987FD lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00098801 push ecx
        c.ecx = c.eax;  // 00098802 mov ecx, eax
        CallAt(c, 0x0009E1C0, 0x00098809);  // 00098804 call 0x0009E1C0
        c.edi = Pop(c);  // 00098809 pop edi
        c.esi = Pop(c);  // 0009880A pop esi
        c.esp = c.esp + 0x44u;  // 0009880B add esp, 0x44
        return Ret(c);  // 0009880E ret
    }
    c.edi = Pop(c);  // 0009880F pop edi
    c.eax = 0u;  // 00098810 xor eax, eax
    c.esi = Pop(c);  // 00098812 pop esi
    c.esp = c.esp + 0x44u;  // 00098813 add esp, 0x44
    return Ret(c);  // 00098816 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00098650) { decomp::exact::FxRenderer_NewShrimp(ctx); }

// cdecl: the forward, right and up outputs
DECOMP_FUNC(0009D900) {
    ctx.eax = decomp::FxCamera_BillboardAxes(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the name, the id and the parameters
namespace decomp::exact {
// a renderer made from its four-character id (`id` +0, when given and not 0) or its name (`name`, compared byte by
// byte with each renderer's name, the terminator included, as repe cmpsb does), passing `params` on; 0 for an
// unknown one
static void FX_CreateRenderer(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x8u);  // 00098EC0 mov eax, [esp+0x08]
    ua = c.eax;
    Push(c, c.esi);  // 00098EC6 push esi
    Push(c, c.edi);  // 00098EC7 push edi
    if (ua == 0) goto loc_00098F05;  // 00098EC8 jz 0x00098F05
    c.eax = R32(c.eax);  // 00098ECA mov eax, [eax]
    if (c.eax > 0x52656374u) goto loc_00099048;  // 00098ED1 jnbe 0x00099048
    if (c.eax == 0x52656374u) goto loc_00099038;  // 00098ED7 jz 0x00099038
    if (c.eax > 0x43526374u) goto loc_0009901C;  // 00098EE2 jnbe 0x0009901C
    if (c.eax == 0x43526374u) goto loc_0009900C;  // 00098EE8 jz 0x0009900C
    if (c.eax == 0) goto loc_00098F05;  // 00098EF0 jz 0x00098F05
    if (c.eax == 0x426C626Fu) goto loc_00098F1B;  // 00098EF7 jz 0x00098F1B
    if (c.eax == 0x43426C62u) goto loc_00098F3D;  // 00098EFE jz 0x00098F3D
    c.edi = Pop(c);  // 00098F00 pop edi
    c.eax = 0u;  // 00098F01 xor eax, eax
    c.esi = Pop(c);  // 00098F03 pop esi
    return Ret(c);  // 00098F04 ret
loc_00098F05:
    c.eax = R32(c.esp + 0xCu);  // 00098F05 mov eax, [esp+0x0C]
    c.edi = c.eax;  // 00098F09 mov edi, eax
    c.esi = 0x7C5D24u;  // 00098F0B mov esi, 0x7C5D24
    c.ecx = 0x12u;  // 00098F10 mov ecx, 0x12
    c.edx = 0u;  // 00098F15 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua != 0) goto loc_00098F2B;  // 00098F19 jnz 0x00098F2B
loc_00098F1B:
    c.eax = R32(c.esp + 0x14u);  // 00098F1B mov eax, [esp+0x14]
    Push(c, c.eax);  // 00098F1F push eax
    CallAt(c, 0x00099CE0, 0x00098F25);  // 00098F20 call 0x00099CE0
    c.esp = c.esp + 0x4u;  // 00098F25 add esp, 0x04
    c.edi = Pop(c);  // 00098F28 pop edi
    c.esi = Pop(c);  // 00098F29 pop esi
    return Ret(c);  // 00098F2A ret
loc_00098F2B:
    c.edi = c.eax;  // 00098F2B mov edi, eax
    c.esi = 0x7C5D0Cu;  // 00098F2D mov esi, 0x7C5D0C
    c.ecx = 0x17u;  // 00098F32 mov ecx, 0x17
    c.edx = 0u;  // 00098F37 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua != 0) goto loc_00098F4D;  // 00098F3B jnz 0x00098F4D
loc_00098F3D:
    c.eax = R32(c.esp + 0x14u);  // 00098F3D mov eax, [esp+0x14]
    Push(c, c.eax);  // 00098F41 push eax
    CallAt(c, 0x0009A5A0, 0x00098F47);  // 00098F42 call 0x0009A5A0
    c.esp = c.esp + 0x4u;  // 00098F47 add esp, 0x04
    c.edi = Pop(c);  // 00098F4A pop edi
    c.esi = Pop(c);  // 00098F4B pop esi
    return Ret(c);  // 00098F4C ret
loc_00098F4D:
    c.edi = c.eax;  // 00098F4D mov edi, eax
    c.esi = 0x7C5CF8u;  // 00098F4F mov esi, 0x7C5CF8
    c.ecx = 0x12u;  // 00098F54 mov ecx, 0x12
    c.edx = 0u;  // 00098F59 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00099038;  // 00098F5D jz 0x00099038
    c.edi = c.eax;  // 00098F63 mov edi, eax
    c.esi = 0x7C5CE0u;  // 00098F65 mov esi, 0x7C5CE0
    c.ecx = 0x17u;  // 00098F6A mov ecx, 0x17
    c.edx = 0u;  // 00098F6F xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_0009900C;  // 00098F73 jz 0x0009900C
    c.edi = c.eax;  // 00098F79 mov edi, eax
    c.esi = 0x7C5CD4u;  // 00098F7B mov esi, 0x7C5CD4
    c.ecx = 0xCu;  // 00098F80 mov ecx, 0x0C
    c.edx = 0u;  // 00098F85 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_0009907F;  // 00098F89 jz 0x0009907F
    c.edi = c.eax;  // 00098F8F mov edi, eax
    c.esi = 0x7C5CC0u;  // 00098F91 mov esi, 0x7C5CC0
    c.ecx = 0x11u;  // 00098F96 mov ecx, 0x11
    c.edx = 0u;  // 00098F9B xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00099028;  // 00098F9F jz 0x00099028
    c.edi = c.eax;  // 00098FA5 mov edi, eax
    c.esi = 0x7C5CA8u;  // 00098FA7 mov esi, 0x7C5CA8
    c.ecx = 0x15u;  // 00098FAC mov ecx, 0x15
    c.edx = 0u;  // 00098FB1 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_000990AD;  // 00098FB5 jz 0x000990AD
    c.edi = c.eax;  // 00098FBB mov edi, eax
    c.esi = 0x7C5C8Cu;  // 00098FBD mov esi, 0x7C5C8C
    c.ecx = 0x1Au;  // 00098FC2 mov ecx, 0x1A
    c.edx = 0u;  // 00098FC7 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_0009909D;  // 00098FCB jz 0x0009909D
    c.edi = c.eax;  // 00098FD1 mov edi, eax
    c.esi = 0x7C5C78u;  // 00098FD3 mov esi, 0x7C5C78
    c.ecx = 0x13u;  // 00098FD8 mov ecx, 0x13
    c.edx = 0u;  // 00098FDD xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_0009906F;  // 00098FE1 jz 0x0009906F
    c.edi = c.eax;  // 00098FE7 mov edi, eax
    c.esi = 0x7C5C68u;  // 00098FE9 mov esi, 0x7C5C68
    c.ecx = 0xFu;  // 00098FEE mov ecx, 0x0F
    c.edx = 0u;  // 00098FF3 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_0009905F;  // 00098FF7 jz 0x0009905F
    c.edi = c.eax;  // 00098FF9 mov edi, eax
    c.esi = 0x7C5C58u;  // 00098FFB mov esi, 0x7C5C58
    c.ecx = 0xEu;  // 00099000 mov ecx, 0x0E
    c.eax = 0u;  // 00099005 xor eax, eax
    do {  // repe cmpsb (its flags are not looked at)
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    c.edi = Pop(c);  // 00099009 pop edi
    c.esi = Pop(c);  // 0009900A pop esi
    return Ret(c);  // 0009900B ret
loc_0009900C:
    c.ecx = R32(c.esp + 0x14u);  // 0009900C mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 00099010 push ecx
    CallAt(c, 0x0009AB00, 0x00099016);  // 00099011 call 0x0009AB00
    c.esp = c.esp + 0x4u;  // 00099016 add esp, 0x04
    c.edi = Pop(c);  // 00099019 pop edi
    c.esi = Pop(c);  // 0009901A pop esi
    return Ret(c);  // 0009901B ret
loc_0009901C:
    if (c.eax == 0x43555641u) goto loc_00099028;  // 00099021 jz 0x00099028
loc_00099023:
    c.edi = Pop(c);  // 00099023 pop edi
    c.eax = 0u;  // 00099024 xor eax, eax
    c.esi = Pop(c);  // 00099026 pop esi
    return Ret(c);  // 00099027 ret
loc_00099028:
    c.edx = R32(c.esp + 0x14u);  // 00099028 mov edx, [esp+0x14]
    Push(c, c.edx);  // 0009902C push edx
    CallAt(c, 0x0009ADB0, 0x00099032);  // 0009902D call 0x0009ADB0
    c.esp = c.esp + 0x4u;  // 00099032 add esp, 0x04
    c.edi = Pop(c);  // 00099035 pop edi
    c.esi = Pop(c);  // 00099036 pop esi
    return Ret(c);  // 00099037 ret
loc_00099038:
    c.eax = R32(c.esp + 0x14u);  // 00099038 mov eax, [esp+0x14]
    Push(c, c.eax);  // 0009903C push eax
    CallAt(c, 0x0009A850, 0x00099042);  // 0009903D call 0x0009A850
    c.esp = c.esp + 0x4u;  // 00099042 add esp, 0x04
    c.edi = Pop(c);  // 00099045 pop edi
    c.esi = Pop(c);  // 00099046 pop esi
    return Ret(c);  // 00099047 ret
loc_00099048:
    if (c.eax > 0x55564152u) goto loc_0009908F;  // 0009904D jnbe 0x0009908F
    if (c.eax == 0x55564152u) goto loc_0009907F;  // 0009904F jz 0x0009907F
    if (c.eax == 0x534D7368u) goto loc_0009906F;  // 00099056 jz 0x0009906F
    if (c.eax != 0x53686D70u) goto loc_00099023;  // 0009905D jnz 0x00099023
loc_0009905F:
    c.ecx = R32(c.esp + 0x14u);  // 0009905F mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 00099063 push ecx
    CallAt(c, 0x00098650, 0x00099069);  // 00099064 call 0x00098650
    c.esp = c.esp + 0x4u;  // 00099069 add esp, 0x04
    c.edi = Pop(c);  // 0009906C pop edi
    c.esi = Pop(c);  // 0009906D pop esi
    return Ret(c);  // 0009906E ret
loc_0009906F:
    c.edx = R32(c.esp + 0x14u);  // 0009906F mov edx, [esp+0x14]
    Push(c, c.edx);  // 00099073 push edx
    CallAt(c, 0x000985D0, 0x00099079);  // 00099074 call 0x000985D0
    c.esp = c.esp + 0x4u;  // 00099079 add esp, 0x04
    c.edi = Pop(c);  // 0009907C pop edi
    c.esi = Pop(c);  // 0009907D pop esi
    return Ret(c);  // 0009907E ret
loc_0009907F:
    c.eax = R32(c.esp + 0x14u);  // 0009907F mov eax, [esp+0x14]
    Push(c, c.eax);  // 00099083 push eax
    CallAt(c, 0x00099F90, 0x00099089);  // 00099084 call 0x00099F90
    c.esp = c.esp + 0x4u;  // 00099089 add esp, 0x04
    c.edi = Pop(c);  // 0009908C pop edi
    c.esi = Pop(c);  // 0009908D pop esi
    return Ret(c);  // 0009908E ret
loc_0009908F:
    if (c.eax == 0x55565265u) goto loc_000990AD;  // 00099094 jz 0x000990AD
    if (c.eax != 0x63555672u) goto loc_00099023;  // 0009909B jnz 0x00099023
loc_0009909D:
    c.ecx = R32(c.esp + 0x14u);  // 0009909D mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 000990A1 push ecx
    CallAt(c, 0x0009B390, 0x000990A7);  // 000990A2 call 0x0009B390
    c.esp = c.esp + 0x4u;  // 000990A7 add esp, 0x04
    c.edi = Pop(c);  // 000990AA pop edi
    c.esi = Pop(c);  // 000990AB pop esi
    return Ret(c);  // 000990AC ret
loc_000990AD:
    c.edx = R32(c.esp + 0x14u);  // 000990AD mov edx, [esp+0x14]
    Push(c, c.edx);  // 000990B1 push edx
    CallAt(c, 0x0009B0A0, 0x000990B7);  // 000990B2 call 0x0009B0A0
    c.esp = c.esp + 0x4u;  // 000990B7 add esp, 0x04
    c.edi = Pop(c);  // 000990BA pop edi
    c.esi = Pop(c);  // 000990BB pop esi
    return Ret(c);  // 000990BC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00098EC0) { decomp::exact::FX_CreateRenderer(ctx); }

// the domain in ecx; the centre, the normal and the radius on the stack (ret 0xc)
DECOMP_FUNC(000A5A80) {
    decomp::FxDiscDomain_Init(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}

// the domain in ecx; the centre, the normal and the radius on the stack (ret 0xc)
DECOMP_FUNC(000A5F20) {
    decomp::FxCircleDomain_Init(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}

// cdecl: the direction and the forward, right and up outputs
DECOMP_FUNC(0009DDB0) {
    ctx.eax = decomp::FxAxis_Frame(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the parameter block (FxRenderer_NewOp53)
DECOMP_FUNC(00099CE0) {
    ctx.eax = decomp::FxRenderer_NewOp53(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// FxRenderer_NewOp5b
DECOMP_FUNC(0009A5A0) {
    ctx.eax = decomp::FxRenderer_NewOp5b(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// FxRenderer_NewOpd5
DECOMP_FUNC(0009A850) {
    ctx.eax = decomp::FxRenderer_NewOpd5(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// FxRenderer_NewOpdd
DECOMP_FUNC(0009AB00) {
    ctx.eax = decomp::FxRenderer_NewOpdd(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// FxRenderer_NewOpGrid
DECOMP_FUNC(00099F90) {
    ctx.eax = decomp::FxRenderer_NewOpGrid(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// FxRenderer_NewOp15b
DECOMP_FUNC(0009ADB0) {
    ctx.eax = decomp::FxRenderer_NewOp15b(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// FxRenderer_NewOp9d5
DECOMP_FUNC(0009B0A0) {
    ctx.eax = decomp::FxRenderer_NewOp9d5(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// FxRenderer_NewOp1dd
DECOMP_FUNC(0009B390) {
    ctx.eax = decomp::FxRenderer_NewOp1dd(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the name, the id and the parameters
namespace decomp::exact {
// a domain made from its four-character id (`id` +0, when given and not 0) or its name (`name`, compared byte by byte
// with each domain's name, the terminator included, as repe cmpsb does) and a parameter block (`params` +0: values
// +4.. and +0x14.., a radius +0x24): points, lines, boxes, planes, cylinders, discs, circles, spheres, hemispheres,
// sphere surfaces and uniform ranges (0x7c5ac0, its two values in order; 0x7c5af0, one value), their vectors built
// in the frame's 16-byte aligned locals (0x97c90, 0x990c0). eax the domain, or 0 (NULL, unknown, out of memory)
static void FxDomain_Create(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 00098820 push ebp
    c.ebp = c.esp;  // 00098821 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00098823 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x108u;  // 00098826 sub esp, 0x108
    c.eax = R32(c.ebp + 0xCu);  // 0009882C mov eax, [ebp+0x0C]
    ua = c.eax;
    Push(c, c.esi);  // 00098831 push esi
    Push(c, c.edi);  // 00098832 push edi
    if (ua == 0) goto loc_00098881;  // 00098833 jz 0x00098881
    c.eax = R32(c.eax);  // 00098835 mov eax, [eax]
    if (c.eax > 0x4C696E65u) goto loc_00098C68;  // 0009883C jnbe 0x00098C68
    if (c.eax == 0x4C696E65u) goto loc_00098BD3;  // 00098842 jz 0x00098BD3
    if (c.eax > 0x33644275u) goto loc_00098AB3;  // 0009884D jnbe 0x00098AB3
    if (c.eax == 0x33644275u) goto loc_00098A19;  // 00098853 jz 0x00098A19
    if (c.eax > 0x31644278u) goto loc_00098A8B;  // 0009885E jnbe 0x00098A8B
    if (c.eax == 0x31644278u) goto loc_00098A64;  // 00098864 jz 0x00098A64
    if (c.eax == 0) goto loc_00098881;  // 0009886C jz 0x00098881
    if (c.eax == 0x31644275u) goto loc_000989DC;  // 00098873 jz 0x000989DC
loc_00098879:
    c.eax = 0u;  // 00098879 xor eax, eax
loc_0009887B:
    c.edi = Pop(c);  // 0009887B pop edi
    c.esi = Pop(c);  // 0009887C pop esi
    c.esp = c.ebp;  // 0009887D mov esp, ebp
    c.ebp = Pop(c);  // 0009887F pop ebp
    return Ret(c);  // 00098880 ret
loc_00098881:
    c.eax = R32(c.ebp + 0x8u);  // 00098881 mov eax, [ebp+0x08]
    c.edi = c.eax;  // 00098884 mov edi, eax
    c.esi = 0x7C5C4Cu;  // 00098886 mov esi, 0x7C5C4C
    c.ecx = 0xCu;  // 0009888B mov ecx, 0x0C
    c.edx = 0u;  // 00098890 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098879;  // 00098894 jz 0x00098879
    c.edi = c.eax;  // 00098896 mov edi, eax
    c.esi = 0x7C5C40u;  // 00098898 mov esi, 0x7C5C40
    c.ecx = 0xCu;  // 0009889D mov ecx, 0x0C
    c.edx = 0u;  // 000988A2 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098A64;  // 000988A6 jz 0x00098A64
    c.edi = c.eax;  // 000988AC mov edi, eax
    c.esi = 0x7C5C34u;  // 000988AE mov esi, 0x7C5C34
    c.ecx = 0xCu;  // 000988B3 mov ecx, 0x0C
    c.edx = 0u;  // 000988B8 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098AF1;  // 000988BC jz 0x00098AF1
    c.edi = c.eax;  // 000988C2 mov edi, eax
    c.esi = 0x7C5C24u;  // 000988C4 mov esi, 0x7C5C24
    c.ecx = 0xDu;  // 000988C9 mov ecx, 0x0D
    c.edx = 0u;  // 000988CE xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098C9C;  // 000988D2 jz 0x00098C9C
    c.edi = c.eax;  // 000988D8 mov edi, eax
    c.esi = 0x7C5C14u;  // 000988DA mov esi, 0x7C5C14
    c.ecx = 0xEu;  // 000988DF mov ecx, 0x0E
    c.edx = 0u;  // 000988E4 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098D69;  // 000988E8 jz 0x00098D69
    c.edi = c.eax;  // 000988EE mov edi, eax
    c.esi = 0x7C5C04u;  // 000988F0 mov esi, 0x7C5C04
    c.ecx = 0xEu;  // 000988F5 mov ecx, 0x0E
    c.edx = 0u;  // 000988FA xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098A96;  // 000988FE jz 0x00098A96
    c.edi = c.eax;  // 00098904 mov edi, eax
    c.esi = 0x7C5BF4u;  // 00098906 mov esi, 0x7C5BF4
    c.ecx = 0xEu;  // 0009890B mov ecx, 0x0E
    c.edx = 0u;  // 00098910 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098AD2;  // 00098914 jz 0x00098AD2
    c.edi = c.eax;  // 0009891A mov edi, eax
    c.esi = 0x7C5BE8u;  // 0009891C mov esi, 0x7C5BE8
    c.ecx = 0x9u;  // 00098921 mov ecx, 0x09
    c.edx = 0u;  // 00098926 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098E7B;  // 0009892A jz 0x00098E7B
    c.edi = c.eax;  // 00098930 mov edi, eax
    c.esi = 0x7C5BDCu;  // 00098932 mov esi, 0x7C5BDC
    c.ecx = 0xBu;  // 00098937 mov ecx, 0x0B
    c.edx = 0u;  // 0009893C xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098B77;  // 00098940 jz 0x00098B77
    c.edi = c.eax;  // 00098946 mov edi, eax
    c.esi = 0x7C5BCCu;  // 00098948 mov esi, 0x7C5BCC
    c.ecx = 0xDu;  // 0009894D mov ecx, 0x0D
    c.edx = 0u;  // 00098952 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098B10;  // 00098956 jz 0x00098B10
    c.edi = c.eax;  // 0009895C mov edi, eax
    c.esi = 0x7C5BBCu;  // 0009895E mov esi, 0x7C5BBC
    c.ecx = 0xDu;  // 00098963 mov ecx, 0x0D
    c.edx = 0u;  // 00098968 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098D22;  // 0009896C jz 0x00098D22
    c.edi = c.eax;  // 00098972 mov edi, eax
    c.esi = 0x7C5BA8u;  // 00098974 mov esi, 0x7C5BA8
    c.ecx = 0x12u;  // 00098979 mov ecx, 0x12
    c.edx = 0u;  // 0009897E xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098E34;  // 00098982 jz 0x00098E34
    c.edi = c.eax;  // 00098988 mov edi, eax
    c.esi = 0x7C5B94u;  // 0009898A mov esi, 0x7C5B94
    c.ecx = 0x12u;  // 0009898F mov ecx, 0x12
    c.edx = 0u;  // 00098994 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098DED;  // 00098998 jz 0x00098DED
    c.edi = c.eax;  // 0009899E mov edi, eax
    c.esi = 0x7C5B80u;  // 000989A0 mov esi, 0x7C5B80
    c.ecx = 0x14u;  // 000989A5 mov ecx, 0x14
    c.edx = 0u;  // 000989AA xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098CD0;  // 000989AE jz 0x00098CD0
    c.edi = c.eax;  // 000989B4 mov edi, eax
    c.esi = 0x7C5B70u;  // 000989B6 mov esi, 0x7C5B70
    c.ecx = 0xDu;  // 000989BB mov ecx, 0x0D
    c.edx = 0u;  // 000989C0 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098BD3;  // 000989C4 jz 0x00098BD3
    c.edi = c.eax;  // 000989CA mov edi, eax
    c.esi = 0x7C5B60u;  // 000989CC mov esi, 0x7C5B60
    c.ecx = 0xDu;  // 000989D1 mov ecx, 0x0D
    c.edx = 0u;  // 000989D6 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua != 0) goto loc_00098A03;  // 000989DA jnz 0x00098A03
loc_000989DC:
    c.eax = R32(c.ebp + 0x10u);  // 000989DC mov eax, [ebp+0x10]
    c.eax = R32(c.eax);  // 000989DF mov eax, [eax]
    c.ecx = R32(c.eax + 0x14u);  // 000989E1 mov ecx, [eax+0x14]
    c.edx = R32(c.eax + 0x4u);  // 000989E4 mov edx, [eax+0x04]
    c.eax = c.ecx;  // 000989E7 mov eax, ecx
    W32(c.esp + 0x1Cu, c.ecx);  // 000989E9 mov [esp+0x1C], ecx
    Push(c, c.eax);  // 000989ED push eax
    c.ecx = c.edx;  // 000989EE mov ecx, edx
    Push(c, c.ecx);  // 000989F0 push ecx
    W32(c.esp + 0x18u, c.edx);  // 000989F1 mov [esp+0x18], edx
    CallAt(c, 0x0009A470, 0x000989FA);  // 000989F5 call 0x0009A470
    c.esp = c.esp + 0x8u;  // 000989FA add esp, 0x08
    c.edi = Pop(c);  // 000989FD pop edi
    c.esi = Pop(c);  // 000989FE pop esi
    c.esp = c.ebp;  // 000989FF mov esp, ebp
    c.ebp = Pop(c);  // 00098A01 pop ebp
    return Ret(c);  // 00098A02 ret
loc_00098A03:
    c.edi = c.eax;  // 00098A03 mov edi, eax
    c.esi = 0x7C5B50u;  // 00098A05 mov esi, 0x7C5B50
    c.ecx = 0xDu;  // 00098A0A mov ecx, 0x0D
    c.edx = 0u;  // 00098A0F xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua != 0) goto loc_00098879;  // 00098A13 jnz 0x00098879
loc_00098A19:
    c.eax = R32(c.ebp + 0x10u);  // 00098A19 mov eax, [ebp+0x10]
    c.eax = R32(c.eax);  // 00098A1C mov eax, [eax]
    c.ecx = c.eax + 0x14u;  // 00098A1E lea ecx, [eax+0x14]
    c.edx = R32(c.ecx);  // 00098A21 mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 00098A23 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 00098A27 mov edx, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 00098A2A mov ecx, [ecx+0x08]
    c.eax = c.eax + 0x4u;  // 00098A2D add eax, 0x04
    W32(c.esp + 0x14u, c.edx);  // 00098A30 mov [esp+0x14], edx
    c.edx = R32(c.eax);  // 00098A34 mov edx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 00098A36 mov [esp+0x18], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00098A3A mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 00098A3D mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x8u);  // 00098A41 mov edx, [eax+0x08]
    c.eax = c.esp + 0x10u;  // 00098A44 lea eax, [esp+0x10]
    W32(c.esp + 0x24u, c.ecx);  // 00098A48 mov [esp+0x24], ecx
    Push(c, c.eax);  // 00098A4C push eax
    c.ecx = c.esp + 0x24u;  // 00098A4D lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00098A51 push ecx
    W32(c.esp + 0x30u, c.edx);  // 00098A52 mov [esp+0x30], edx
    CallAt(c, 0x0009A4C0, 0x00098A5B);  // 00098A56 call 0x0009A4C0
    c.esp = c.esp + 0x8u;  // 00098A5B add esp, 0x08
    c.edi = Pop(c);  // 00098A5E pop edi
    c.esi = Pop(c);  // 00098A5F pop esi
    c.esp = c.ebp;  // 00098A60 mov esp, ebp
    c.ebp = Pop(c);  // 00098A62 pop ebp
    return Ret(c);  // 00098A63 ret
loc_00098A64:
    c.eax = R32(c.ebp + 0x10u);  // 00098A64 mov eax, [ebp+0x10]
    c.eax = R32(c.eax);  // 00098A67 mov eax, [eax]
    c.ecx = R32(c.eax + 0x14u);  // 00098A69 mov ecx, [eax+0x14]
    c.edx = R32(c.eax + 0x4u);  // 00098A6C mov edx, [eax+0x04]
    c.eax = c.ecx;  // 00098A6F mov eax, ecx
    W32(c.esp + 0x10u, c.ecx);  // 00098A71 mov [esp+0x10], ecx
    Push(c, c.eax);  // 00098A75 push eax
    c.ecx = c.edx;  // 00098A76 mov ecx, edx
    Push(c, c.ecx);  // 00098A78 push ecx
    W32(c.esp + 0x24u, c.edx);  // 00098A79 mov [esp+0x24], edx
    CallAt(c, 0x0009A2A0, 0x00098A82);  // 00098A7D call 0x0009A2A0
    c.esp = c.esp + 0x8u;  // 00098A82 add esp, 0x08
    c.edi = Pop(c);  // 00098A85 pop edi
    c.esi = Pop(c);  // 00098A86 pop esi
    c.esp = c.ebp;  // 00098A87 mov esp, ebp
    c.ebp = Pop(c);  // 00098A89 pop ebp
    return Ret(c);  // 00098A8A ret
loc_00098A8B:
    if (c.eax != 0x31645074u) goto loc_00098879;  // 00098A90 jnz 0x00098879
loc_00098A96:
    c.edx = R32(c.ebp + 0x10u);  // 00098A96 mov edx, [ebp+0x10]
    c.eax = R32(c.edx);  // 00098A99 mov eax, [edx]
    c.ecx = R32(c.eax + 0x4u);  // 00098A9B mov ecx, [eax+0x04]
    c.edx = c.ecx;  // 00098A9E mov edx, ecx
    Push(c, c.edx);  // 00098AA0 push edx
    W32(c.esp + 0x14u, c.ecx);  // 00098AA1 mov [esp+0x14], ecx
    CallAt(c, 0x0009A3D0, 0x00098AAA);  // 00098AA5 call 0x0009A3D0
    c.esp = c.esp + 0x4u;  // 00098AAA add esp, 0x04
    c.edi = Pop(c);  // 00098AAD pop edi
    c.esi = Pop(c);  // 00098AAE pop esi
    c.esp = c.ebp;  // 00098AAF mov esp, ebp
    c.ebp = Pop(c);  // 00098AB1 pop ebp
    return Ret(c);  // 00098AB2 ret
loc_00098AB3:
    if (c.eax > 0x4372636Cu) goto loc_00098B6C;  // 00098AB8 jnbe 0x00098B6C
    if (c.eax == 0x4372636Cu) goto loc_00098B10;  // 00098ABE jz 0x00098B10
    if (c.eax == 0x33644278u) goto loc_00098AF1;  // 00098AC5 jz 0x00098AF1
    if (c.eax != 0x33645074u) goto loc_00098879;  // 00098ACC jnz 0x00098879
loc_00098AD2:
    c.edx = R32(c.ebp + 0x10u);  // 00098AD2 mov edx, [ebp+0x10]
    c.eax = R32(c.edx);  // 00098AD5 mov eax, [edx]
    Push(c, c.eax);  // 00098AD7 push eax
    c.ecx = c.esp + 0x70u;  // 00098AD8 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 00098ADC push ecx
    CallAt(c, 0x00097C90, 0x00098AE2);  // 00098ADD call 0x00097C90
    Push(c, c.eax);  // 00098AE2 push eax
    CallAt(c, 0x0009A400, 0x00098AE8);  // 00098AE3 call 0x0009A400
    c.esp = c.esp + 0xCu;  // 00098AE8 add esp, 0x0C
    c.edi = Pop(c);  // 00098AEB pop edi
    c.esi = Pop(c);  // 00098AEC pop esi
    c.esp = c.ebp;  // 00098AED mov esp, ebp
    c.ebp = Pop(c);  // 00098AEF pop ebp
    return Ret(c);  // 00098AF0 ret
loc_00098AF1:
    c.edx = R32(c.ebp + 0x10u);  // 00098AF1 mov edx, [ebp+0x10]
    c.esi = R32(c.edx);  // 00098AF4 mov esi, [edx]
    c.eax = c.esi + 0x10u;  // 00098AF6 lea eax, [esi+0x10]
    Push(c, c.eax);  // 00098AF9 push eax
    c.ecx = c.esp + 0x7Cu;  // 00098AFA lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 00098AFE push ecx
    CallAt(c, 0x00097C90, 0x00098B04);  // 00098AFF call 0x00097C90
    c.edx = c.esp + 0x8Cu;  // 00098B04 lea edx, [esp+0x8C]
    goto loc_00098CB3;  // 00098B0B jmp 0x00098CB3
loc_00098B10:
    c.ecx = R32(0x8BB760u);  // 00098B10 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 00098B16 mov eax, [ecx]
    Push(c, 0x10u);  // 00098B18 push 0x10
    Push(c, 0x40u);  // 00098B1A push 0x40
    CallAt(c, R32(c.eax + 0x4u), 0x00098B1F);  // 00098B1C call [eax+0x04]
    c.edi = c.eax;  // 00098B1F mov edi, eax
    if (c.edi == 0) goto loc_00098879;  // 00098B23 jz 0x00098879
    c.ecx = R32(c.ebp + 0x10u);  // 00098B29 mov ecx, [ebp+0x10]
    c.esi = R32(c.ecx);  // 00098B2C mov esi, [ecx]
    c.edx = R32(c.esi + 0x24u);  // 00098B2E mov edx, [esi+0x24]
    c.eax = c.edx;  // 00098B31 mov eax, edx
    Push(c, c.eax);  // 00098B33 push eax
    c.ecx = c.esi + 0x10u;  // 00098B34 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, c.edx);  // 00098B37 mov [esp+0x14], edx
    Push(c, c.ecx);  // 00098B3B push ecx
    c.edx = c.esp + 0x98u;  // 00098B3C lea edx, [esp+0x98]
    Push(c, c.edx);  // 00098B43 push edx
    CallAt(c, 0x000990C0, 0x00098B49);  // 00098B44 call 0x000990C0
    c.esp = c.esp + 0x8u;  // 00098B49 add esp, 0x08
    Push(c, c.eax);  // 00098B4C push eax
    c.eax = c.esp + 0xB8u;  // 00098B4D lea eax, [esp+0xB8]
    Push(c, c.esi);  // 00098B54 push esi
    Push(c, c.eax);  // 00098B55 push eax
    CallAt(c, 0x000990C0, 0x00098B5B);  // 00098B56 call 0x000990C0
    c.esp = c.esp + 0x8u;  // 00098B5B add esp, 0x08
    Push(c, c.eax);  // 00098B5E push eax
    c.ecx = c.edi;  // 00098B5F mov ecx, edi
    CallAt(c, 0x000A5F20, 0x00098B66);  // 00098B61 call 0x000A5F20
    c.edi = Pop(c);  // 00098B66 pop edi
    c.esi = Pop(c);  // 00098B67 pop esi
    c.esp = c.ebp;  // 00098B68 mov esp, ebp
    c.ebp = Pop(c);  // 00098B6A pop ebp
    return Ret(c);  // 00098B6B ret
loc_00098B6C:
    if (c.eax != 0x44697363u) goto loc_00098879;  // 00098B71 jnz 0x00098879
loc_00098B77:
    c.ecx = R32(0x8BB760u);  // 00098B77 mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 00098B7D mov edx, [ecx]
    Push(c, 0x10u);  // 00098B7F push 0x10
    Push(c, 0x40u);  // 00098B81 push 0x40
    CallAt(c, R32(c.edx + 0x4u), 0x00098B86);  // 00098B83 call [edx+0x04]
    c.edi = c.eax;  // 00098B86 mov edi, eax
    if (c.edi == 0) goto loc_00098879;  // 00098B8A jz 0x00098879
    c.eax = R32(c.ebp + 0x10u);  // 00098B90 mov eax, [ebp+0x10]
    c.esi = R32(c.eax);  // 00098B93 mov esi, [eax]
    c.ecx = R32(c.esi + 0x24u);  // 00098B95 mov ecx, [esi+0x24]
    c.edx = c.ecx;  // 00098B98 mov edx, ecx
    Push(c, c.edx);  // 00098B9A push edx
    c.eax = c.esi + 0x10u;  // 00098B9B lea eax, [esi+0x10]
    W32(c.esp + 0x14u, c.ecx);  // 00098B9E mov [esp+0x14], ecx
    Push(c, c.eax);  // 00098BA2 push eax
    c.ecx = c.esp + 0xF8u;  // 00098BA3 lea ecx, [esp+0xF8]
    Push(c, c.ecx);  // 00098BAA push ecx
    CallAt(c, 0x000990C0, 0x00098BB0);  // 00098BAB call 0x000990C0
    c.esp = c.esp + 0x8u;  // 00098BB0 add esp, 0x08
    Push(c, c.eax);  // 00098BB3 push eax
    c.edx = c.esp + 0xD8u;  // 00098BB4 lea edx, [esp+0xD8]
    Push(c, c.esi);  // 00098BBB push esi
    Push(c, c.edx);  // 00098BBC push edx
    CallAt(c, 0x000990C0, 0x00098BC2);  // 00098BBD call 0x000990C0
    c.esp = c.esp + 0x8u;  // 00098BC2 add esp, 0x08
    Push(c, c.eax);  // 00098BC5 push eax
    c.ecx = c.edi;  // 00098BC6 mov ecx, edi
    CallAt(c, 0x000A5A80, 0x00098BCD);  // 00098BC8 call 0x000A5A80
    c.edi = Pop(c);  // 00098BCD pop edi
    c.esi = Pop(c);  // 00098BCE pop esi
    c.esp = c.ebp;  // 00098BCF mov esp, ebp
    c.ebp = Pop(c);  // 00098BD1 pop ebp
    return Ret(c);  // 00098BD2 ret
loc_00098BD3:
    c.ecx = R32(0x8BB760u);  // 00098BD3 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 00098BD9 mov eax, [ecx]
    Push(c, 0x10u);  // 00098BDB push 0x10
    Push(c, 0x30u);  // 00098BDD push 0x30
    CallAt(c, R32(c.eax + 0x4u), 0x00098BE2);  // 00098BDF call [eax+0x04]
    if (c.eax == 0) goto loc_00098879;  // 00098BE4 jz 0x00098879
    c.ecx = R32(c.ebp + 0x10u);  // 00098BEA mov ecx, [ebp+0x10]
    c.edx = R32(c.ecx);  // 00098BED mov edx, [ecx]
    LoadSS(c, 1, R32(c.edx + 0x1Cu));  // 00098BEF movss xmm1, dword ptr [edx+0x1C]
    LoadSS(c, 0, R32(c.edx + 0x14u));  // 00098BF4 movss xmm0, dword ptr [edx+0x14]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00098BF9 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.edx + 0x18u));  // 00098BFF movss xmm1, dword ptr [edx+0x18]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00098C04 movss [esp+0x24], xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00098C0A movss [esp+0x2C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00098C10 movss [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00098C16 movaps xmm0, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00098C1B movaps [esp+0x30], xmm0
    LoadSS(c, 1, R32(c.edx + 0xCu));  // 00098C20 movss xmm1, dword ptr [edx+0x0C]
    LoadSS(c, 0, R32(c.edx + 0x4u));  // 00098C25 movss xmm0, dword ptr [edx+0x04]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00098C2A movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.edx + 0x8u));  // 00098C30 movss xmm1, dword ptr [edx+0x08]
    c.edx = c.esp + 0x30u;  // 00098C35 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00098C39 push edx
    c.ecx = c.esp + 0x44u;  // 00098C3A lea ecx, [esp+0x44]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00098C3E movss [esp+0x30], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00098C44 movss [esp+0x28], xmm1
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00098C4A movss [esp+0x24], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00098C50 movaps xmm0, [esp+0x24]
    Push(c, c.ecx);  // 00098C55 push ecx
    c.ecx = c.eax;  // 00098C56 mov ecx, eax
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00098C58 movaps [esp+0x48], xmm0
    CallAt(c, 0x000A52F0, 0x00098C62);  // 00098C5D call 0x000A52F0
    c.edi = Pop(c);  // 00098C62 pop edi
    c.esi = Pop(c);  // 00098C63 pop esi
    c.esp = c.ebp;  // 00098C64 mov esp, ebp
    c.ebp = Pop(c);  // 00098C66 pop ebp
    return Ret(c);  // 00098C67 ret
loc_00098C68:
    if (c.eax > 0x55764652u) goto loc_00098DD0;  // 00098C6D jnbe 0x00098DD0
    if (c.eax == 0x55764652u) goto loc_00098D69;  // 00098C73 jz 0x00098D69
    if (c.eax > 0x53705375u) goto loc_00098D17;  // 00098C7E jnbe 0x00098D17
    if (c.eax == 0x53705375u) goto loc_00098CD0;  // 00098C84 jz 0x00098CD0
    if (c.eax == 0x4E554C4Cu) goto loc_00098879;  // 00098C8B jz 0x00098879
    if (c.eax != 0x52676242u) goto loc_00098879;  // 00098C96 jnz 0x00098879
loc_00098C9C:
    c.edx = R32(c.ebp + 0x10u);  // 00098C9C mov edx, [ebp+0x10]
    c.esi = R32(c.edx);  // 00098C9F mov esi, [edx]
    c.eax = c.esi + 0x10u;  // 00098CA1 lea eax, [esi+0x10]
    Push(c, c.eax);  // 00098CA4 push eax
    c.ecx = c.esp + 0x58u;  // 00098CA5 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00098CA9 push ecx
    CallAt(c, 0x00097C90, 0x00098CAF);  // 00098CAA call 0x00097C90
    c.edx = c.esp + 0x68u;  // 00098CAF lea edx, [esp+0x68]
loc_00098CB3:
    c.esp = c.esp + 0x8u;  // 00098CB3 add esp, 0x08
    Push(c, c.eax);  // 00098CB6 push eax
    Push(c, c.esi);  // 00098CB7 push esi
    Push(c, c.edx);  // 00098CB8 push edx
    CallAt(c, 0x00097C90, 0x00098CBE);  // 00098CB9 call 0x00097C90
    c.esp = c.esp + 0x8u;  // 00098CBE add esp, 0x08
    Push(c, c.eax);  // 00098CC1 push eax
    CallAt(c, 0x0009A2F0, 0x00098CC7);  // 00098CC2 call 0x0009A2F0
    c.esp = c.esp + 0x8u;  // 00098CC7 add esp, 0x08
    c.edi = Pop(c);  // 00098CCA pop edi
    c.esi = Pop(c);  // 00098CCB pop esi
    c.esp = c.ebp;  // 00098CCC mov esp, ebp
    c.ebp = Pop(c);  // 00098CCE pop ebp
    return Ret(c);  // 00098CCF ret
loc_00098CD0:
    c.ecx = R32(0x8BB760u);  // 00098CD0 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 00098CD6 mov eax, [ecx]
    Push(c, 0x10u);  // 00098CD8 push 0x10
    Push(c, 0x20u);  // 00098CDA push 0x20
    CallAt(c, R32(c.eax + 0x4u), 0x00098CDF);  // 00098CDC call [eax+0x04]
    c.esi = c.eax;  // 00098CDF mov esi, eax
    if (c.esi == 0) goto loc_00098879;  // 00098CE3 jz 0x00098879
    c.ecx = R32(c.ebp + 0x10u);  // 00098CE9 mov ecx, [ebp+0x10]
    c.eax = R32(c.ecx);  // 00098CEC mov eax, [ecx]
    c.edx = R32(c.eax + 0x14u);  // 00098CEE mov edx, [eax+0x14]
    c.ecx = c.edx;  // 00098CF1 mov ecx, edx
    Push(c, c.ecx);  // 00098CF3 push ecx
    W32(c.esp + 0x14u, c.edx);  // 00098CF4 mov [esp+0x14], edx
    Push(c, c.eax);  // 00098CF8 push eax
    c.edx = c.esp + 0xA8u;  // 00098CF9 lea edx, [esp+0xA8]
    Push(c, c.edx);  // 00098D00 push edx
    CallAt(c, 0x000990C0, 0x00098D06);  // 00098D01 call 0x000990C0
    c.esp = c.esp + 0x8u;  // 00098D06 add esp, 0x08
    Push(c, c.eax);  // 00098D09 push eax
    c.ecx = c.esi;  // 00098D0A mov ecx, esi
    CallAt(c, 0x000A51F0, 0x00098D11);  // 00098D0C call 0x000A51F0
    c.edi = Pop(c);  // 00098D11 pop edi
    c.esi = Pop(c);  // 00098D12 pop esi
    c.esp = c.ebp;  // 00098D13 mov esp, ebp
    c.ebp = Pop(c);  // 00098D15 pop ebp
    return Ret(c);  // 00098D16 ret
loc_00098D17:
    if (c.eax != 0x53706865u) goto loc_00098879;  // 00098D1C jnz 0x00098879
loc_00098D22:
    c.ecx = R32(0x8BB760u);  // 00098D22 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 00098D28 mov eax, [ecx]
    Push(c, 0x10u);  // 00098D2A push 0x10
    Push(c, 0x20u);  // 00098D2C push 0x20
    CallAt(c, R32(c.eax + 0x4u), 0x00098D31);  // 00098D2E call [eax+0x04]
    c.esi = c.eax;  // 00098D31 mov esi, eax
    if (c.esi == 0) goto loc_00098879;  // 00098D35 jz 0x00098879
    c.ecx = R32(c.ebp + 0x10u);  // 00098D3B mov ecx, [ebp+0x10]
    c.eax = R32(c.ecx);  // 00098D3E mov eax, [ecx]
    c.edx = R32(c.eax + 0x14u);  // 00098D40 mov edx, [eax+0x14]
    c.ecx = c.edx;  // 00098D43 mov ecx, edx
    Push(c, c.ecx);  // 00098D45 push ecx
    W32(c.esp + 0x14u, c.edx);  // 00098D46 mov [esp+0x14], edx
    Push(c, c.eax);  // 00098D4A push eax
    c.edx = c.esp + 0xC8u;  // 00098D4B lea edx, [esp+0xC8]
    Push(c, c.edx);  // 00098D52 push edx
    CallAt(c, 0x000990C0, 0x00098D58);  // 00098D53 call 0x000990C0
    c.esp = c.esp + 0x8u;  // 00098D58 add esp, 0x08
    Push(c, c.eax);  // 00098D5B push eax
    c.ecx = c.esi;  // 00098D5C mov ecx, esi
    CallAt(c, 0x000A4ED0, 0x00098D63);  // 00098D5E call 0x000A4ED0
    c.edi = Pop(c);  // 00098D63 pop edi
    c.esi = Pop(c);  // 00098D64 pop esi
    c.esp = c.ebp;  // 00098D65 mov esp, ebp
    c.ebp = Pop(c);  // 00098D67 pop ebp
    return Ret(c);  // 00098D68 ret
loc_00098D69:
    c.eax = R32(c.ebp + 0x10u);  // 00098D69 mov eax, [ebp+0x10]
    c.eax = R32(c.eax);  // 00098D6C mov eax, [eax]
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x4u)));  // 00098D6E cvtsi2ss xmm0, [eax+0x04]
    c.ecx = R32(0x8BB760u);  // 00098D73 mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 00098D79 mov edx, [ecx]
    Push(c, 0x4u);  // 00098D7B push 0x04
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00098D7D movss [esp+0x14], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x14u)));  // 00098D83 cvtsi2ss xmm0, [eax+0x14]
    Push(c, 0xCu);  // 00098D88 push 0x0C
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00098D8A movss [esp+0x1C], xmm0
    CallAt(c, R32(c.edx + 0x4u), 0x00098D93);  // 00098D90 call [edx+0x04]
    if (c.eax == 0) goto loc_00098879;  // 00098D95 jz 0x00098879
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00098D9B movss xmm0, dword ptr [esp+0x10]
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 00098DA1 movss xmm1, dword ptr [esp+0x14]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.eax, 0x7C5AC0u);  // 00098DAA mov dword ptr [eax], 0x7C5AC0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00098DB0 movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[1].u[0]);  // 00098DB5 movss [eax+0x08], xmm1
    if (!(fa > fb)) goto loc_0009887B;  // 00098DBA jbe 0x0009887B
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 00098DC0 movss [eax+0x04], xmm1
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00098DC5 movss [eax+0x08], xmm0
    c.edi = Pop(c);  // 00098DCA pop edi
    c.esi = Pop(c);  // 00098DCB pop esi
    c.esp = c.ebp;  // 00098DCC mov esp, ebp
    c.ebp = Pop(c);  // 00098DCE pop ebp
    return Ret(c);  // 00098DCF ret
loc_00098DD0:
    if (c.eax == 0x5576466Du) goto loc_00098E7B;  // 00098DD5 jz 0x00098E7B
    if (c.eax == 0x59485370u) goto loc_00098E34;  // 00098DE0 jz 0x00098E34
    if (c.eax != 0x5A485370u) goto loc_00098879;  // 00098DE7 jnz 0x00098879
loc_00098DED:
    c.ecx = R32(0x8BB760u);  // 00098DED mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 00098DF3 mov eax, [ecx]
    Push(c, 0x10u);  // 00098DF5 push 0x10
    Push(c, 0x20u);  // 00098DF7 push 0x20
    CallAt(c, R32(c.eax + 0x4u), 0x00098DFC);  // 00098DF9 call [eax+0x04]
    c.esi = c.eax;  // 00098DFC mov esi, eax
    if (c.esi == 0) goto loc_00098879;  // 00098E00 jz 0x00098879
    c.ecx = R32(c.ebp + 0x10u);  // 00098E06 mov ecx, [ebp+0x10]
    c.eax = R32(c.ecx);  // 00098E09 mov eax, [ecx]
    c.edx = R32(c.eax + 0x14u);  // 00098E0B mov edx, [eax+0x14]
    c.ecx = c.edx;  // 00098E0E mov ecx, edx
    Push(c, c.ecx);  // 00098E10 push ecx
    W32(c.esp + 0x14u, c.edx);  // 00098E11 mov [esp+0x14], edx
    Push(c, c.eax);  // 00098E15 push eax
    c.edx = c.esp + 0xE8u;  // 00098E16 lea edx, [esp+0xE8]
    Push(c, c.edx);  // 00098E1D push edx
    CallAt(c, 0x000990C0, 0x00098E23);  // 00098E1E call 0x000990C0
    c.esp = c.esp + 0x8u;  // 00098E23 add esp, 0x08
    Push(c, c.eax);  // 00098E26 push eax
    c.ecx = c.esi;  // 00098E27 mov ecx, esi
    CallAt(c, 0x000A50E0, 0x00098E2E);  // 00098E29 call 0x000A50E0
    c.edi = Pop(c);  // 00098E2E pop edi
    c.esi = Pop(c);  // 00098E2F pop esi
    c.esp = c.ebp;  // 00098E30 mov esp, ebp
    c.ebp = Pop(c);  // 00098E32 pop ebp
    return Ret(c);  // 00098E33 ret
loc_00098E34:
    c.ecx = R32(0x8BB760u);  // 00098E34 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 00098E3A mov eax, [ecx]
    Push(c, 0x10u);  // 00098E3C push 0x10
    Push(c, 0x20u);  // 00098E3E push 0x20
    CallAt(c, R32(c.eax + 0x4u), 0x00098E43);  // 00098E40 call [eax+0x04]
    c.esi = c.eax;  // 00098E43 mov esi, eax
    if (c.esi == 0) goto loc_00098879;  // 00098E47 jz 0x00098879
    c.ecx = R32(c.ebp + 0x10u);  // 00098E4D mov ecx, [ebp+0x10]
    c.eax = R32(c.ecx);  // 00098E50 mov eax, [ecx]
    c.edx = R32(c.eax + 0x14u);  // 00098E52 mov edx, [eax+0x14]
    c.ecx = c.edx;  // 00098E55 mov ecx, edx
    Push(c, c.ecx);  // 00098E57 push ecx
    W32(c.esp + 0x14u, c.edx);  // 00098E58 mov [esp+0x14], edx
    Push(c, c.eax);  // 00098E5C push eax
    c.edx = c.esp + 0x108u;  // 00098E5D lea edx, [esp+0x108]
    Push(c, c.edx);  // 00098E64 push edx
    CallAt(c, 0x000990C0, 0x00098E6A);  // 00098E65 call 0x000990C0
    c.esp = c.esp + 0x8u;  // 00098E6A add esp, 0x08
    Push(c, c.eax);  // 00098E6D push eax
    c.ecx = c.esi;  // 00098E6E mov ecx, esi
    CallAt(c, 0x000A4FD0, 0x00098E75);  // 00098E70 call 0x000A4FD0
    c.edi = Pop(c);  // 00098E75 pop edi
    c.esi = Pop(c);  // 00098E76 pop esi
    c.esp = c.ebp;  // 00098E77 mov esp, ebp
    c.ebp = Pop(c);  // 00098E79 pop ebp
    return Ret(c);  // 00098E7A ret
loc_00098E7B:
    c.eax = R32(c.ebp + 0x10u);  // 00098E7B mov eax, [ebp+0x10]
    c.ecx = R32(c.eax);  // 00098E7E mov ecx, [eax]
    c.xmm[0].f[0] = float(int32_t(R32(c.ecx + 0x4u)));  // 00098E80 cvtsi2ss xmm0, [ecx+0x04]
    c.ecx = R32(0x8BB760u);  // 00098E85 mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 00098E8B mov edx, [ecx]
    Push(c, 0x4u);  // 00098E8D push 0x04
    Push(c, 0x8u);  // 00098E8F push 0x08
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00098E91 movss [esp+0x18], xmm0
    CallAt(c, R32(c.edx + 0x4u), 0x00098E9A);  // 00098E97 call [edx+0x04]
    if (c.eax == 0) goto loc_00098879;  // 00098E9C jz 0x00098879
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00098EA2 movss xmm0, dword ptr [esp+0x10]
    c.edi = Pop(c);  // 00098EA8 pop edi
    W32(c.eax, 0x7C5AF0u);  // 00098EA9 mov dword ptr [eax], 0x7C5AF0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00098EAF movss [eax+0x04], xmm0
    c.esi = Pop(c);  // 00098EB4 pop esi
    c.esp = c.ebp;  // 00098EB5 mov esp, ebp
    c.ebp = Pop(c);  // 00098EB7 pop ebp
    return Ret(c);  // 00098EB8 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00098820) { decomp::exact::FxDomain_Create(ctx); }

DECOMP_FUNC(00097190) {
    decomp::FxNop_97190();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0009B960) {
    decomp::FxNop_9B960();
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// the effect pools (0x909f08) cleared: a tail jump to 0x9bff0 with the pools in ecx
static void FxPools_Clear(X86Context& c) {
    c.ecx = R32(0x909F08u);  // 0009C180 mov ecx, [0x00909F08]
    return Jump(c, 0x0009BFF0);  // 0009C186 jmp 0x0009BFF0
}
}  // namespace decomp::exact
DECOMP_FUNC(0009C180) { decomp::exact::FxPools_Clear(ctx); }


// thiscall: the op in ecx
namespace decomp::exact {
// an effect op's draw (ecx) passed on as a pointer to a local holding it (the op kind's own draw `fn`). eax as `fn`
// leaves it
static void FxOp_DrawThroughLocal(X86Context& c) {
    Push(c, c.ecx);  // 000A7920 push ecx
    W32(c.esp, c.ecx);  // 000A7921 mov [esp], ecx
    c.ecx = c.esp;  // 000A7924 lea ecx, [esp]
    CallAt(c, 0x000A7930, 0x000A792C);  // 000A7927 call 0x000A7930
    c.ecx = Pop(c);  // 000A792C pop ecx
    return Ret(c);  // 000A792D ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000A7920) { decomp::exact::FxOp_DrawThroughLocal(ctx); }

// cdecl: the name, then the id pointer
namespace decomp::exact {
static void apsParseActions(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x8u);  // 00097CD0 mov eax, [esp+0x08]
    ua = c.eax;
    Push(c, c.esi);  // 00097CD6 push esi
    Push(c, c.edi);  // 00097CD7 push edi
    if (ua == 0) goto loc_00097D30;  // 00097CD8 jz 0x00097D30
    c.eax = R32(c.eax);  // 00097CDA mov eax, [eax]
    if (c.eax > 0x4C536357u) goto loc_00098313;  // 00097CE1 jnbe 0x00098313
    if (c.eax == 0x4C536357u) goto loc_000982F3;  // 00097CE7 jz 0x000982F3
    if (c.eax > 0x436C5368u) goto loc_000981A3;  // 00097CF2 jnbe 0x000981A3
    if (c.eax == 0x436C5368u) goto loc_00098183;  // 00097CF8 jz 0x00098183
    if (c.eax > 0x4154455Au) goto loc_000980DD;  // 00097D03 jnbe 0x000980DD
    if (c.eax == 0x4154455Au) goto loc_000980BD;  // 00097D09 jz 0x000980BD
    if (c.eax > 0x41544558u) goto loc_00098092;  // 00097D14 jnbe 0x00098092
    if (c.eax == 0x41544558u) goto loc_00098072;  // 00097D1A jz 0x00098072
    if (c.eax == 0) goto loc_00097D30;  // 00097D22 jz 0x00097D30
    if (c.eax == 0x4146494Fu) goto loc_00097D9E;  // 00097D29 jz 0x00097D9E
loc_00097D2B:
    c.edi = Pop(c);  // 00097D2B pop edi
    c.eax = 0u;  // 00097D2C xor eax, eax
    c.esi = Pop(c);  // 00097D2E pop esi
    return Ret(c);  // 00097D2F ret
loc_00097D30:
    c.eax = R32(c.esp + 0xCu);  // 00097D30 mov eax, [esp+0x0C]
    c.edi = c.eax;  // 00097D34 mov edi, eax
    c.esi = 0x7C5AB0u;  // 00097D36 mov esi, 0x7C5AB0
    c.ecx = 0xDu;  // 00097D3B mov ecx, 0x0D
    c.edx = 0u;  // 00097D40 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_000984E0;  // 00097D44 jz 0x000984E0
    c.edi = c.eax;  // 00097D4A mov edi, eax
    c.esi = 0x7C5AA4u;  // 00097D4C mov esi, 0x7C5AA4
    c.ecx = 0xCu;  // 00097D51 mov ecx, 0x0C
    c.edx = 0u;  // 00097D56 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098163;  // 00097D5A jz 0x00098163
    c.edi = c.eax;  // 00097D60 mov edi, eax
    c.esi = 0x7C5A94u;  // 00097D62 mov esi, 0x7C5A94
    c.ecx = 0xFu;  // 00097D67 mov ecx, 0x0F
    c.edx = 0u;  // 00097D6C xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098370;  // 00097D70 jz 0x00098370
    c.edi = c.eax;  // 00097D76 mov edi, eax
    c.esi = 0x7C5A84u;  // 00097D78 mov esi, 0x7C5A84
    c.ecx = 0x10u;  // 00097D7D mov ecx, 0x10
    c.edx = 0u;  // 00097D82 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_000980F8;  // 00097D86 jz 0x000980F8
    c.edi = c.eax;  // 00097D8C mov edi, eax
    c.esi = 0x7C5A6Cu;  // 00097D8E mov esi, 0x7C5A6C
    c.ecx = 0x15u;  // 00097D93 mov ecx, 0x15
    c.edx = 0u;  // 00097D98 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua != 0) goto loc_00097DBE;  // 00097D9C jnz 0x00097DBE
loc_00097D9E:
    c.ecx = R32(0x8BB760u);  // 00097D9E mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 00097DA4 mov eax, [ecx]
    Push(c, 0x4u);  // 00097DA6 push 0x04
    Push(c, 0x1Cu);  // 00097DA8 push 0x1C
    CallAt(c, R32(c.eax + 0x4u), 0x00097DAD);  // 00097DAA call [eax+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 00097DAF jz 0x00097D2B
    c.edi = Pop(c);  // 00097DB5 pop edi
    c.ecx = c.eax;  // 00097DB6 mov ecx, eax
    c.esi = Pop(c);  // 00097DB8 pop esi
    goto loc_000A0A60;  // 00097DB9 jmp 0x000A0A60
loc_00097DBE:
    c.edi = c.eax;  // 00097DBE mov edi, eax
    c.esi = 0x7C5A50u;  // 00097DC0 mov esi, 0x7C5A50
    c.ecx = 0x1Bu;  // 00097DC5 mov ecx, 0x1B
    c.edx = 0u;  // 00097DCA xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098414;  // 00097DCE jz 0x00098414
    c.edi = c.eax;  // 00097DD4 mov edi, eax
    c.esi = 0x7C5A3Cu;  // 00097DD6 mov esi, 0x7C5A3C
    c.ecx = 0x12u;  // 00097DDB mov ecx, 0x12
    c.edx = 0u;  // 00097DE0 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098350;  // 00097DE4 jz 0x00098350
    c.edi = c.eax;  // 00097DEA mov edi, eax
    c.esi = 0x7C5A24u;  // 00097DEC mov esi, 0x7C5A24
    c.ecx = 0x17u;  // 00097DF1 mov ecx, 0x17
    c.edx = 0u;  // 00097DF6 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_0009823A;  // 00097DFA jz 0x0009823A
    c.edi = c.eax;  // 00097E00 mov edi, eax
    c.esi = 0x7C5A0Cu;  // 00097E02 mov esi, 0x7C5A0C
    c.ecx = 0x17u;  // 00097E07 mov ecx, 0x17
    c.edx = 0u;  // 00097E0C xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_000982F3;  // 00097E10 jz 0x000982F3
    c.edi = c.eax;  // 00097E16 mov edi, eax
    c.esi = 0x7C59F0u;  // 00097E18 mov esi, 0x7C59F0
    c.ecx = 0x1Cu;  // 00097E1D mov ecx, 0x1C
    c.edx = 0u;  // 00097E22 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_0009820F;  // 00097E26 jz 0x0009820F
    c.edi = c.eax;  // 00097E2C mov edi, eax
    c.esi = 0x7C59D8u;  // 00097E2E mov esi, 0x7C59D8
    c.ecx = 0x18u;  // 00097E33 mov ecx, 0x18
    c.edx = 0u;  // 00097E38 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098293;  // 00097E3C jz 0x00098293
    c.edi = c.eax;  // 00097E42 mov edi, eax
    c.esi = 0x7C59B8u;  // 00097E44 mov esi, 0x7C59B8
    c.ecx = 0x1Du;  // 00097E49 mov ecx, 0x1D
    c.edx = 0u;  // 00097E4E xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_000981CF;  // 00097E52 jz 0x000981CF
    c.edi = c.eax;  // 00097E58 mov edi, eax
    c.esi = 0x7C59A4u;  // 00097E5A mov esi, 0x7C59A4
    c.ecx = 0x13u;  // 00097E5F mov ecx, 0x13
    c.edx = 0u;  // 00097E64 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098434;  // 00097E68 jz 0x00098434
    c.edi = c.eax;  // 00097E6E mov edi, eax
    c.esi = 0x7C5990u;  // 00097E70 mov esi, 0x7C5990
    c.ecx = 0x11u;  // 00097E75 mov ecx, 0x11
    c.edx = 0u;  // 00097E7A xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_000983DB;  // 00097E7E jz 0x000983DB
    c.edi = c.eax;  // 00097E84 mov edi, eax
    c.esi = 0x7C5984u;  // 00097E86 mov esi, 0x7C5984
    c.ecx = 0xBu;  // 00097E8B mov ecx, 0x0B
    c.edx = 0u;  // 00097E90 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_000983BB;  // 00097E94 jz 0x000983BB
    c.edi = c.eax;  // 00097E9A mov edi, eax
    c.esi = 0x7C5968u;  // 00097E9C mov esi, 0x7C5968
    c.ecx = 0x1Au;  // 00097EA1 mov ecx, 0x1A
    c.edx = 0u;  // 00097EA6 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098390;  // 00097EAA jz 0x00098390
    c.edi = c.eax;  // 00097EB0 mov edi, eax
    c.esi = 0x7C595Cu;  // 00097EB2 mov esi, 0x7C595C
    c.ecx = 0xCu;  // 00097EB7 mov ecx, 0x0C
    c.edx = 0u;  // 00097EBC xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_0009825A;  // 00097EC0 jz 0x0009825A
    c.edi = c.eax;  // 00097EC6 mov edi, eax
    c.esi = 0x7C5948u;  // 00097EC8 mov esi, 0x7C5948
    c.ecx = 0x11u;  // 00097ECD mov ecx, 0x11
    c.edx = 0u;  // 00097ED2 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098183;  // 00097ED6 jz 0x00098183
    c.edi = c.eax;  // 00097EDC mov edi, eax
    c.esi = 0x7C5934u;  // 00097EDE mov esi, 0x7C5934
    c.ecx = 0x13u;  // 00097EE3 mov ecx, 0x13
    c.edx = 0u;  // 00097EE8 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098584;  // 00097EEC jz 0x00098584
    c.edi = c.eax;  // 00097EF2 mov edi, eax
    c.esi = 0x7C5918u;  // 00097EF4 mov esi, 0x7C5918
    c.ecx = 0x1Au;  // 00097EF9 mov ecx, 0x1A
    c.edx = 0u;  // 00097EFE xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098118;  // 00097F02 jz 0x00098118
    c.edi = c.eax;  // 00097F08 mov edi, eax
    c.esi = 0x7C58F8u;  // 00097F0A mov esi, 0x7C58F8
    c.ecx = 0x20u;  // 00097F0F mov ecx, 0x20
    c.edx = 0u;  // 00097F14 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_000985A4;  // 00097F18 jz 0x000985A4
    c.edi = c.eax;  // 00097F1E mov edi, eax
    c.esi = 0x7C58DCu;  // 00097F20 mov esi, 0x7C58DC
    c.ecx = 0x1Bu;  // 00097F25 mov ecx, 0x1B
    c.edx = 0u;  // 00097F2A xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098564;  // 00097F2E jz 0x00098564
    c.edi = c.eax;  // 00097F34 mov edi, eax
    c.esi = 0x7C58C8u;  // 00097F36 mov esi, 0x7C58C8
    c.ecx = 0x13u;  // 00097F3B mov ecx, 0x13
    c.edx = 0u;  // 00097F40 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_0009852B;  // 00097F44 jz 0x0009852B
    c.edi = c.eax;  // 00097F4A mov edi, eax
    c.esi = 0x7C58ACu;  // 00097F4C mov esi, 0x7C58AC
    c.ecx = 0x19u;  // 00097F51 mov ecx, 0x19
    c.edx = 0u;  // 00097F56 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098138;  // 00097F5A jz 0x00098138
    c.edi = c.eax;  // 00097F60 mov edi, eax
    c.esi = 0x7C5890u;  // 00097F62 mov esi, 0x7C5890
    c.ecx = 0x19u;  // 00097F67 mov ecx, 0x19
    c.edx = 0u;  // 00097F6C xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098072;  // 00097F70 jz 0x00098072
    c.edi = c.eax;  // 00097F76 mov edi, eax
    c.esi = 0x7C5874u;  // 00097F78 mov esi, 0x7C5874
    c.ecx = 0x19u;  // 00097F7D mov ecx, 0x19
    c.edx = 0u;  // 00097F82 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_0009809D;  // 00097F86 jz 0x0009809D
    c.edi = c.eax;  // 00097F8C mov edi, eax
    c.esi = 0x7C5858u;  // 00097F8E mov esi, 0x7C5858
    c.ecx = 0x19u;  // 00097F93 mov ecx, 0x19
    c.edx = 0u;  // 00097F98 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_000980BD;  // 00097F9C jz 0x000980BD
    c.edi = c.eax;  // 00097FA2 mov edi, eax
    c.esi = 0x7C5840u;  // 00097FA4 mov esi, 0x7C5840
    c.ecx = 0x15u;  // 00097FA9 mov ecx, 0x15
    c.edx = 0u;  // 00097FAE xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_00098454;  // 00097FB2 jz 0x00098454
    c.edi = c.eax;  // 00097FB8 mov edi, eax
    c.esi = 0x7C582Cu;  // 00097FBA mov esi, 0x7C582C
    c.ecx = 0x14u;  // 00097FBF mov ecx, 0x14
    c.edx = 0u;  // 00097FC4 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_000982B3;  // 00097FC8 jz 0x000982B3
    c.edi = c.eax;  // 00097FCE mov edi, eax
    c.esi = 0x7C5810u;  // 00097FD0 mov esi, 0x7C5810
    c.ecx = 0x19u;  // 00097FD5 mov ecx, 0x19
    c.edx = 0u;  // 00097FDA xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_000981EF;  // 00097FDE jz 0x000981EF
    c.edi = c.eax;  // 00097FE4 mov edi, eax
    c.esi = 0x7C5800u;  // 00097FE6 mov esi, 0x7C5800
    c.ecx = 0xFu;  // 00097FEB mov ecx, 0x0F
    c.edx = 0u;  // 00097FF0 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_000982D3;  // 00097FF4 jz 0x000982D3
    c.edi = c.eax;  // 00097FFA mov edi, eax
    c.esi = 0x7C57F4u;  // 00097FFC mov esi, 0x7C57F4
    c.ecx = 0xCu;  // 00098001 mov ecx, 0x0C
    c.edx = 0u;  // 00098006 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_000984C0;  // 0009800A jz 0x000984C0
    c.edi = c.eax;  // 00098010 mov edi, eax
    c.esi = 0x7C57E0u;  // 00098012 mov esi, 0x7C57E0
    c.ecx = 0x13u;  // 00098017 mov ecx, 0x13
    c.edx = 0u;  // 0009801C xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_000984A0;  // 00098020 jz 0x000984A0
    c.edi = c.eax;  // 00098026 mov edi, eax
    c.esi = 0x7C57CCu;  // 00098028 mov esi, 0x7C57CC
    c.ecx = 0x11u;  // 0009802D mov ecx, 0x11
    c.edx = 0u;  // 00098032 xor edx, edx
    ua = c.edx;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua == 0) goto loc_0009850B;  // 00098036 jz 0x0009850B
    c.edi = c.eax;  // 0009803C mov edi, eax
    c.esi = 0x7C57B8u;  // 0009803E mov esi, 0x7C57B8
    c.ecx = 0x12u;  // 00098043 mov ecx, 0x12
    c.eax = 0u;  // 00098048 xor eax, eax
    ua = c.eax;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua != 0) goto loc_00097D2B;  // 0009804C jnz 0x00097D2B
loc_00098052:
    c.ecx = R32(0x8BB760u);  // 00098052 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 00098058 mov eax, [ecx]
    Push(c, 0x4u);  // 0009805A push 0x04
    Push(c, 0x1Cu);  // 0009805C push 0x1C
    CallAt(c, R32(c.eax + 0x4u), 0x00098061);  // 0009805E call [eax+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 00098063 jz 0x00097D2B
    c.edi = Pop(c);  // 00098069 pop edi
    c.ecx = c.eax;  // 0009806A mov ecx, eax
    c.esi = Pop(c);  // 0009806C pop esi
    goto loc_000A0930;  // 0009806D jmp 0x000A0930
loc_00098072:
    c.ecx = R32(0x8BB760u);  // 00098072 mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 00098078 mov edx, [ecx]
    Push(c, 0x4u);  // 0009807A push 0x04
    Push(c, 0x1Cu);  // 0009807C push 0x1C
    CallAt(c, R32(c.edx + 0x4u), 0x00098081);  // 0009807E call [edx+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 00098083 jz 0x00097D2B
    c.edi = Pop(c);  // 00098089 pop edi
    c.ecx = c.eax;  // 0009808A mov ecx, eax
    c.esi = Pop(c);  // 0009808C pop esi
    goto loc_000A0CE0;  // 0009808D jmp 0x000A0CE0
loc_00098092:
    if (c.eax != 0x41544559u) goto loc_00097D2B;  // 00098097 jnz 0x00097D2B
loc_0009809D:
    c.ecx = R32(0x8BB760u);  // 0009809D mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 000980A3 mov eax, [ecx]
    Push(c, 0x4u);  // 000980A5 push 0x04
    Push(c, 0x1Cu);  // 000980A7 push 0x1C
    CallAt(c, R32(c.eax + 0x4u), 0x000980AC);  // 000980A9 call [eax+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 000980AE jz 0x00097D2B
    c.edi = Pop(c);  // 000980B4 pop edi
    c.ecx = c.eax;  // 000980B5 mov ecx, eax
    c.esi = Pop(c);  // 000980B7 pop esi
    goto loc_000A0D00;  // 000980B8 jmp 0x000A0D00
loc_000980BD:
    c.ecx = R32(0x8BB760u);  // 000980BD mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 000980C3 mov edx, [ecx]
    Push(c, 0x4u);  // 000980C5 push 0x04
    Push(c, 0x1Cu);  // 000980C7 push 0x1C
    CallAt(c, R32(c.edx + 0x4u), 0x000980CC);  // 000980C9 call [edx+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 000980CE jz 0x00097D2B
    c.edi = Pop(c);  // 000980D4 pop edi
    c.ecx = c.eax;  // 000980D5 mov ecx, eax
    c.esi = Pop(c);  // 000980D7 pop esi
    goto loc_000A0D20;  // 000980D8 jmp 0x000A0D20
loc_000980DD:
    if (c.eax > 0x416E6754u) goto loc_00098158;  // 000980E2 jnbe 0x00098158
    if (c.eax == 0x416E6754u) goto loc_00098138;  // 000980E4 jz 0x00098138
    if (c.eax == 0x41564472u) goto loc_00098118;  // 000980EB jz 0x00098118
    if (c.eax != 0x416C4664u) goto loc_00097D2B;  // 000980F2 jnz 0x00097D2B
loc_000980F8:
    c.ecx = R32(0x8BB760u);  // 000980F8 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 000980FE mov eax, [ecx]
    Push(c, 0x4u);  // 00098100 push 0x04
    Push(c, 0x1Cu);  // 00098102 push 0x1C
    CallAt(c, R32(c.eax + 0x4u), 0x00098107);  // 00098104 call [eax+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 00098109 jz 0x00097D2B
    c.edi = Pop(c);  // 0009810F pop edi
    c.ecx = c.eax;  // 00098110 mov ecx, eax
    c.esi = Pop(c);  // 00098112 pop esi
    goto loc_000A0A40;  // 00098113 jmp 0x000A0A40
loc_00098118:
    c.ecx = R32(0x8BB760u);  // 00098118 mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 0009811E mov edx, [ecx]
    Push(c, 0x4u);  // 00098120 push 0x04
    Push(c, 0x1Cu);  // 00098122 push 0x1C
    CallAt(c, R32(c.edx + 0x4u), 0x00098127);  // 00098124 call [edx+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 00098129 jz 0x00097D2B
    c.edi = Pop(c);  // 0009812F pop edi
    c.ecx = c.eax;  // 00098130 mov ecx, eax
    c.esi = Pop(c);  // 00098132 pop esi
    goto loc_000A0C40;  // 00098133 jmp 0x000A0C40
loc_00098138:
    c.ecx = R32(0x8BB760u);  // 00098138 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 0009813E mov eax, [ecx]
    Push(c, 0x4u);  // 00098140 push 0x04
    Push(c, 0x1Cu);  // 00098142 push 0x1C
    CallAt(c, R32(c.eax + 0x4u), 0x00098147);  // 00098144 call [eax+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 00098149 jz 0x00097D2B
    c.edi = Pop(c);  // 0009814F pop edi
    c.ecx = c.eax;  // 00098150 mov ecx, eax
    c.esi = Pop(c);  // 00098152 pop esi
    goto loc_000A0CC0;  // 00098153 jmp 0x000A0CC0
loc_00098158:
    if (c.eax != 0x42727374u) goto loc_00097D2B;  // 0009815D jnz 0x00097D2B
loc_00098163:
    c.ecx = R32(0x8BB760u);  // 00098163 mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 00098169 mov edx, [ecx]
    Push(c, 0x4u);  // 0009816B push 0x04
    Push(c, 0x1Cu);  // 0009816D push 0x1C
    CallAt(c, R32(c.edx + 0x4u), 0x00098172);  // 0009816F call [edx+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 00098174 jz 0x00097D2B
    c.edi = Pop(c);  // 0009817A pop edi
    c.ecx = c.eax;  // 0009817B mov ecx, eax
    c.esi = Pop(c);  // 0009817D pop esi
    goto loc_000A0910;  // 0009817E jmp 0x000A0910
loc_00098183:
    c.ecx = R32(0x8BB760u);  // 00098183 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 00098189 mov eax, [ecx]
    Push(c, 0x4u);  // 0009818B push 0x04
    Push(c, 0x1Cu);  // 0009818D push 0x1C
    CallAt(c, R32(c.eax + 0x4u), 0x00098192);  // 0009818F call [eax+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 00098194 jz 0x00097D2B
    c.edi = Pop(c);  // 0009819A pop edi
    c.ecx = c.eax;  // 0009819B mov ecx, eax
    c.esi = Pop(c);  // 0009819D pop esi
    goto loc_000A0C00;  // 0009819E jmp 0x000A0C00
loc_000981A3:
    if (c.eax > 0x466F7263u) goto loc_0009827A;  // 000981A8 jnbe 0x0009827A
    if (c.eax == 0x466F7263u) goto loc_0009825A;  // 000981AE jz 0x0009825A
    if (c.eax > 0x45536357u) goto loc_0009822F;  // 000981B9 jnbe 0x0009822F
    if (c.eax == 0x45536357u) goto loc_0009820F;  // 000981BB jz 0x0009820F
    if (c.eax == 0x444C4174u) goto loc_000981EF;  // 000981C2 jz 0x000981EF
    if (c.eax != 0x45536348u) goto loc_00097D2B;  // 000981C9 jnz 0x00097D2B
loc_000981CF:
    c.ecx = R32(0x8BB760u);  // 000981CF mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 000981D5 mov edx, [ecx]
    Push(c, 0x4u);  // 000981D7 push 0x04
    Push(c, 0x1Cu);  // 000981D9 push 0x1C
    CallAt(c, R32(c.edx + 0x4u), 0x000981DE);  // 000981DB call [edx+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 000981E0 jz 0x00097D2B
    c.edi = Pop(c);  // 000981E6 pop edi
    c.ecx = c.eax;  // 000981E7 mov ecx, eax
    c.esi = Pop(c);  // 000981E9 pop esi
    goto loc_000A0B40;  // 000981EA jmp 0x000A0B40
loc_000981EF:
    c.ecx = R32(0x8BB760u);  // 000981EF mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 000981F5 mov eax, [ecx]
    Push(c, 0x4u);  // 000981F7 push 0x04
    Push(c, 0x1Cu);  // 000981F9 push 0x1C
    CallAt(c, R32(c.eax + 0x4u), 0x000981FE);  // 000981FB call [eax+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 00098200 jz 0x00097D2B
    c.edi = Pop(c);  // 00098206 pop edi
    c.ecx = c.eax;  // 00098207 mov ecx, eax
    c.esi = Pop(c);  // 00098209 pop esi
    goto loc_000A0D80;  // 0009820A jmp 0x000A0D80
loc_0009820F:
    c.ecx = R32(0x8BB760u);  // 0009820F mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 00098215 mov edx, [ecx]
    Push(c, 0x4u);  // 00098217 push 0x04
    Push(c, 0x1Cu);  // 00098219 push 0x1C
    CallAt(c, R32(c.edx + 0x4u), 0x0009821E);  // 0009821B call [edx+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 00098220 jz 0x00097D2B
    c.edi = Pop(c);  // 00098226 pop edi
    c.ecx = c.eax;  // 00098227 mov ecx, eax
    c.esi = Pop(c);  // 00098229 pop esi
    goto loc_000A0B00;  // 0009822A jmp 0x000A0B00
loc_0009822F:
    if (c.eax != 0x45785363u) goto loc_00097D2B;  // 00098234 jnz 0x00097D2B
loc_0009823A:
    c.ecx = R32(0x8BB760u);  // 0009823A mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 00098240 mov eax, [ecx]
    Push(c, 0x4u);  // 00098242 push 0x04
    Push(c, 0x1Cu);  // 00098244 push 0x1C
    CallAt(c, R32(c.eax + 0x4u), 0x00098249);  // 00098246 call [eax+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 0009824B jz 0x00097D2B
    c.edi = Pop(c);  // 00098251 pop edi
    c.ecx = c.eax;  // 00098252 mov ecx, eax
    c.esi = Pop(c);  // 00098254 pop esi
    goto loc_000A0AC0;  // 00098255 jmp 0x000A0AC0
loc_0009825A:
    c.ecx = R32(0x8BB760u);  // 0009825A mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 00098260 mov edx, [ecx]
    Push(c, 0x4u);  // 00098262 push 0x04
    Push(c, 0x1Cu);  // 00098264 push 0x1C
    CallAt(c, R32(c.edx + 0x4u), 0x00098269);  // 00098266 call [edx+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 0009826B jz 0x00097D2B
    c.edi = Pop(c);  // 00098271 pop edi
    c.ecx = c.eax;  // 00098272 mov ecx, eax
    c.esi = Pop(c);  // 00098274 pop esi
    goto loc_000A0BE0;  // 00098275 jmp 0x000A0BE0
loc_0009827A:
    if (c.eax == 0x4B546175u) goto loc_000982D3;  // 0009827F jz 0x000982D3
    if (c.eax == 0x4C417472u) goto loc_000982B3;  // 00098286 jz 0x000982B3
    if (c.eax != 0x4C536348u) goto loc_00097D2B;  // 0009828D jnz 0x00097D2B
loc_00098293:
    c.ecx = R32(0x8BB760u);  // 00098293 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 00098299 mov eax, [ecx]
    Push(c, 0x4u);  // 0009829B push 0x04
    Push(c, 0x1Cu);  // 0009829D push 0x1C
    CallAt(c, R32(c.eax + 0x4u), 0x000982A2);  // 0009829F call [eax+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 000982A4 jz 0x00097D2B
    c.edi = Pop(c);  // 000982AA pop edi
    c.ecx = c.eax;  // 000982AB mov ecx, eax
    c.esi = Pop(c);  // 000982AD pop esi
    goto loc_000A0B20;  // 000982AE jmp 0x000A0B20
loc_000982B3:
    c.ecx = R32(0x8BB760u);  // 000982B3 mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 000982B9 mov edx, [ecx]
    Push(c, 0x4u);  // 000982BB push 0x04
    Push(c, 0x1Cu);  // 000982BD push 0x1C
    CallAt(c, R32(c.edx + 0x4u), 0x000982C2);  // 000982BF call [edx+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 000982C4 jz 0x00097D2B
    c.edi = Pop(c);  // 000982CA pop edi
    c.ecx = c.eax;  // 000982CB mov ecx, eax
    c.esi = Pop(c);  // 000982CD pop esi
    goto loc_000A0D60;  // 000982CE jmp 0x000A0D60
loc_000982D3:
    c.ecx = R32(0x8BB760u);  // 000982D3 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 000982D9 mov eax, [ecx]
    Push(c, 0x4u);  // 000982DB push 0x04
    Push(c, 0x1Cu);  // 000982DD push 0x1C
    CallAt(c, R32(c.eax + 0x4u), 0x000982E2);  // 000982DF call [eax+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 000982E4 jz 0x00097D2B
    c.edi = Pop(c);  // 000982EA pop edi
    c.ecx = c.eax;  // 000982EB mov ecx, eax
    c.esi = Pop(c);  // 000982ED pop esi
    goto loc_000A0DA0;  // 000982EE jmp 0x000A0DA0
loc_000982F3:
    c.ecx = R32(0x8BB760u);  // 000982F3 mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 000982F9 mov edx, [ecx]
    Push(c, 0x4u);  // 000982FB push 0x04
    Push(c, 0x1Cu);  // 000982FD push 0x1C
    CallAt(c, R32(c.edx + 0x4u), 0x00098302);  // 000982FF call [edx+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 00098304 jz 0x00097D2B
    c.edi = Pop(c);  // 0009830A pop edi
    c.ecx = c.eax;  // 0009830B mov ecx, eax
    c.esi = Pop(c);  // 0009830D pop esi
    goto loc_000A0AE0;  // 0009830E jmp 0x000A0AE0
loc_00098313:
    if (c.eax > 0x5253706Eu) goto loc_00098474;  // 00098318 jnbe 0x00098474
    if (c.eax == 0x5253706Eu) goto loc_00098052;  // 0009831E jz 0x00098052
    if (c.eax > 0x4F4D6F76u) goto loc_000983FB;  // 00098329 jnbe 0x000983FB
    if (c.eax == 0x4F4D6F76u) goto loc_000983DB;  // 0009832F jz 0x000983DB
    if (c.eax > 0x4D467856u) goto loc_000983B0;  // 0009833A jnbe 0x000983B0
    if (c.eax == 0x4D467856u) goto loc_00098390;  // 0009833C jz 0x00098390
    if (c.eax == 0x4C696665u) goto loc_00098370;  // 00098343 jz 0x00098370
    if (c.eax != 0x4C6E5363u) goto loc_00097D2B;  // 0009834A jnz 0x00097D2B
loc_00098350:
    c.ecx = R32(0x8BB760u);  // 00098350 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 00098356 mov eax, [ecx]
    Push(c, 0x4u);  // 00098358 push 0x04
    Push(c, 0x1Cu);  // 0009835A push 0x1C
    CallAt(c, R32(c.eax + 0x4u), 0x0009835F);  // 0009835C call [eax+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 00098361 jz 0x00097D2B
    c.edi = Pop(c);  // 00098367 pop edi
    c.ecx = c.eax;  // 00098368 mov ecx, eax
    c.esi = Pop(c);  // 0009836A pop esi
    goto loc_000A0AA0;  // 0009836B jmp 0x000A0AA0
loc_00098370:
    c.ecx = R32(0x8BB760u);  // 00098370 mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 00098376 mov edx, [ecx]
    Push(c, 0x4u);  // 00098378 push 0x04
    Push(c, 0x1Cu);  // 0009837A push 0x1C
    CallAt(c, R32(c.edx + 0x4u), 0x0009837F);  // 0009837C call [edx+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 00098381 jz 0x00097D2B
    c.edi = Pop(c);  // 00098387 pop edi
    c.ecx = c.eax;  // 00098388 mov ecx, eax
    c.esi = Pop(c);  // 0009838A pop esi
    goto loc_000A0950;  // 0009838B jmp 0x000A0950
loc_00098390:
    c.ecx = R32(0x8BB760u);  // 00098390 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 00098396 mov eax, [ecx]
    Push(c, 0x4u);  // 00098398 push 0x04
    Push(c, 0x1Cu);  // 0009839A push 0x1C
    CallAt(c, R32(c.eax + 0x4u), 0x0009839F);  // 0009839C call [eax+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 000983A1 jz 0x00097D2B
    c.edi = Pop(c);  // 000983A7 pop edi
    c.ecx = c.eax;  // 000983A8 mov ecx, eax
    c.esi = Pop(c);  // 000983AA pop esi
    goto loc_000A0BC0;  // 000983AB jmp 0x000A0BC0
loc_000983B0:
    if (c.eax != 0x4D6F7665u) goto loc_00097D2B;  // 000983B5 jnz 0x00097D2B
loc_000983BB:
    c.ecx = R32(0x8BB760u);  // 000983BB mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 000983C1 mov edx, [ecx]
    Push(c, 0x4u);  // 000983C3 push 0x04
    Push(c, 0x1Cu);  // 000983C5 push 0x1C
    CallAt(c, R32(c.edx + 0x4u), 0x000983CA);  // 000983C7 call [edx+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 000983CC jz 0x00097D2B
    c.edi = Pop(c);  // 000983D2 pop edi
    c.ecx = c.eax;  // 000983D3 mov ecx, eax
    c.esi = Pop(c);  // 000983D5 pop esi
    goto loc_000A0B60;  // 000983D6 jmp 0x000A0B60
loc_000983DB:
    c.ecx = R32(0x8BB760u);  // 000983DB mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 000983E1 mov eax, [ecx]
    Push(c, 0x4u);  // 000983E3 push 0x04
    Push(c, 0x1Cu);  // 000983E5 push 0x1C
    CallAt(c, R32(c.eax + 0x4u), 0x000983EA);  // 000983E7 call [eax+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 000983EC jz 0x00097D2B
    c.edi = Pop(c);  // 000983F2 pop edi
    c.ecx = c.eax;  // 000983F3 mov ecx, eax
    c.esi = Pop(c);  // 000983F5 pop esi
    goto loc_000A0B80;  // 000983F6 jmp 0x000A0B80
loc_000983FB:
    if (c.eax == 0x50417472u) goto loc_00098454;  // 00098400 jz 0x00098454
    if (c.eax == 0x50734D76u) goto loc_00098434;  // 00098407 jz 0x00098434
    if (c.eax != 0x5246494Fu) goto loc_00097D2B;  // 0009840E jnz 0x00097D2B
loc_00098414:
    c.ecx = R32(0x8BB760u);  // 00098414 mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 0009841A mov edx, [ecx]
    Push(c, 0x4u);  // 0009841C push 0x04
    Push(c, 0x1Cu);  // 0009841E push 0x1C
    CallAt(c, R32(c.edx + 0x4u), 0x00098423);  // 00098420 call [edx+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 00098425 jz 0x00097D2B
    c.edi = Pop(c);  // 0009842B pop edi
    c.ecx = c.eax;  // 0009842C mov ecx, eax
    c.esi = Pop(c);  // 0009842E pop esi
    goto loc_000A0A80;  // 0009842F jmp 0x000A0A80
loc_00098434:
    c.ecx = R32(0x8BB760u);  // 00098434 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 0009843A mov eax, [ecx]
    Push(c, 0x4u);  // 0009843C push 0x04
    Push(c, 0x1Cu);  // 0009843E push 0x1C
    CallAt(c, R32(c.eax + 0x4u), 0x00098443);  // 00098440 call [eax+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 00098445 jz 0x00097D2B
    c.edi = Pop(c);  // 0009844B pop edi
    c.ecx = c.eax;  // 0009844C mov ecx, eax
    c.esi = Pop(c);  // 0009844E pop esi
    goto loc_000A0BA0;  // 0009844F jmp 0x000A0BA0
loc_00098454:
    c.ecx = R32(0x8BB760u);  // 00098454 mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 0009845A mov edx, [ecx]
    Push(c, 0x4u);  // 0009845C push 0x04
    Push(c, 0x1Cu);  // 0009845E push 0x1C
    CallAt(c, R32(c.edx + 0x4u), 0x00098463);  // 00098460 call [edx+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 00098465 jz 0x00097D2B
    c.edi = Pop(c);  // 0009846B pop edi
    c.ecx = c.eax;  // 0009846C mov ecx, eax
    c.esi = Pop(c);  // 0009846E pop esi
    goto loc_000A0D40;  // 0009846F jmp 0x000A0D40
loc_00098474:
    if (c.eax > 0x55564672u) goto loc_0009854B;  // 00098479 jnbe 0x0009854B
    if (c.eax == 0x55564672u) goto loc_0009852B;  // 0009847F jz 0x0009852B
    if (c.eax > 0x53726341u) goto loc_00098500;  // 0009848A jnbe 0x00098500
    if (c.eax == 0x53726341u) goto loc_000984E0;  // 0009848C jz 0x000984E0
    if (c.eax == 0x53704163u) goto loc_000984C0;  // 00098493 jz 0x000984C0
    if (c.eax != 0x53704465u) goto loc_00097D2B;  // 0009849A jnz 0x00097D2B
loc_000984A0:
    c.ecx = R32(0x8BB760u);  // 000984A0 mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 000984A6 mov edx, [ecx]
    Push(c, 0x4u);  // 000984A8 push 0x04
    Push(c, 0x1Cu);  // 000984AA push 0x1C
    CallAt(c, R32(c.edx + 0x4u), 0x000984AF);  // 000984AC call [edx+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 000984B1 jz 0x00097D2B
    c.edi = Pop(c);  // 000984B7 pop edi
    c.ecx = c.eax;  // 000984B8 mov ecx, eax
    c.esi = Pop(c);  // 000984BA pop esi
    goto loc_000A0DE0;  // 000984BB jmp 0x000A0DE0
loc_000984C0:
    c.ecx = R32(0x8BB760u);  // 000984C0 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 000984C6 mov eax, [ecx]
    Push(c, 0x4u);  // 000984C8 push 0x04
    Push(c, 0x1Cu);  // 000984CA push 0x1C
    CallAt(c, R32(c.eax + 0x4u), 0x000984CF);  // 000984CC call [eax+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 000984D1 jz 0x00097D2B
    c.edi = Pop(c);  // 000984D7 pop edi
    c.ecx = c.eax;  // 000984D8 mov ecx, eax
    c.esi = Pop(c);  // 000984DA pop esi
    goto loc_000A0DC0;  // 000984DB jmp 0x000A0DC0
loc_000984E0:
    c.ecx = R32(0x8BB760u);  // 000984E0 mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 000984E6 mov edx, [ecx]
    Push(c, 0x4u);  // 000984E8 push 0x04
    Push(c, 0x1Cu);  // 000984EA push 0x1C
    CallAt(c, R32(c.edx + 0x4u), 0x000984EF);  // 000984EC call [edx+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 000984F1 jz 0x00097D2B
    c.edi = Pop(c);  // 000984F7 pop edi
    c.ecx = c.eax;  // 000984F8 mov ecx, eax
    c.esi = Pop(c);  // 000984FA pop esi
    goto loc_000A08C0;  // 000984FB jmp 0x000A08C0
loc_00098500:
    if (c.eax != 0x5472616Au) goto loc_00097D2B;  // 00098505 jnz 0x00097D2B
loc_0009850B:
    c.ecx = R32(0x8BB760u);  // 0009850B mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 00098511 mov eax, [ecx]
    Push(c, 0x4u);  // 00098513 push 0x04
    Push(c, 0x1Cu);  // 00098515 push 0x1C
    CallAt(c, R32(c.eax + 0x4u), 0x0009851A);  // 00098517 call [eax+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 0009851C jz 0x00097D2B
    c.edi = Pop(c);  // 00098522 pop edi
    c.ecx = c.eax;  // 00098523 mov ecx, eax
    c.esi = Pop(c);  // 00098525 pop esi
    goto loc_000A0E00;  // 00098526 jmp 0x000A0E00
loc_0009852B:
    c.ecx = R32(0x8BB760u);  // 0009852B mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 00098531 mov edx, [ecx]
    Push(c, 0x4u);  // 00098533 push 0x04
    Push(c, 0x1Cu);  // 00098535 push 0x1C
    CallAt(c, R32(c.edx + 0x4u), 0x0009853A);  // 00098537 call [edx+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 0009853C jz 0x00097D2B
    c.edi = Pop(c);  // 00098542 pop edi
    c.ecx = c.eax;  // 00098543 mov ecx, eax
    c.esi = Pop(c);  // 00098545 pop esi
    goto loc_000A0CA0;  // 00098546 jmp 0x000A0CA0
loc_0009854B:
    if (c.eax == 0x56415644u) goto loc_000985A4;  // 00098550 jz 0x000985A4
    if (c.eax == 0x566C4472u) goto loc_00098584;  // 00098557 jz 0x00098584
    if (c.eax != 0x57505266u) goto loc_00097D2B;  // 0009855E jnz 0x00097D2B
loc_00098564:
    c.ecx = R32(0x8BB760u);  // 00098564 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 0009856A mov eax, [ecx]
    Push(c, 0x4u);  // 0009856C push 0x04
    Push(c, 0x1Cu);  // 0009856E push 0x1C
    CallAt(c, R32(c.eax + 0x4u), 0x00098573);  // 00098570 call [eax+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 00098575 jz 0x00097D2B
    c.edi = Pop(c);  // 0009857B pop edi
    c.ecx = c.eax;  // 0009857C mov ecx, eax
    c.esi = Pop(c);  // 0009857E pop esi
    goto loc_000A0C80;  // 0009857F jmp 0x000A0C80
loc_00098584:
    c.ecx = R32(0x8BB760u);  // 00098584 mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 0009858A mov edx, [ecx]
    Push(c, 0x4u);  // 0009858C push 0x04
    Push(c, 0x1Cu);  // 0009858E push 0x1C
    CallAt(c, R32(c.edx + 0x4u), 0x00098593);  // 00098590 call [edx+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 00098595 jz 0x00097D2B
    c.edi = Pop(c);  // 0009859B pop edi
    c.ecx = c.eax;  // 0009859C mov ecx, eax
    c.esi = Pop(c);  // 0009859E pop esi
    goto loc_000A0C20;  // 0009859F jmp 0x000A0C20
loc_000985A4:
    c.ecx = R32(0x8BB760u);  // 000985A4 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 000985AA mov eax, [ecx]
    Push(c, 0x4u);  // 000985AC push 0x04
    Push(c, 0x1Cu);  // 000985AE push 0x1C
    CallAt(c, R32(c.eax + 0x4u), 0x000985B3);  // 000985B0 call [eax+0x04]
    if (c.eax == 0) goto loc_00097D2B;  // 000985B5 jz 0x00097D2B
    c.edi = Pop(c);  // 000985BB pop edi
    c.ecx = c.eax;  // 000985BC mov ecx, eax
    c.esi = Pop(c);  // 000985BE pop esi
    goto loc_000A0C60;  // 000985BF jmp 0x000A0C60
loc_000A08C0:
    Push(c, c.esi);  // 000A08C0 push esi
    Push(c, 0x200u);  // 000A08C1 push 0x200
    Push(c, 0x0u);  // 000A08C6 push 0x00
    Push(c, 0x10u);  // 000A08C8 push 0x10
    Push(c, 0x3u);  // 000A08CA push 0x03
    c.esi = c.ecx;  // 000A08CC mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A08D3);  // 000A08CE call 0x0009C520
    W32(c.esi, 0x7C8DF0u);  // 000A08D3 mov dword ptr [esi], 0x7C8DF0
    c.eax = c.esi;  // 000A08D9 mov eax, esi
    c.esi = Pop(c);  // 000A08DB pop esi
    return Ret(c);  // 000A08DC ret
loc_000A0910:
    Push(c, c.esi);  // 000A0910 push esi
    Push(c, 0x200u);  // 000A0911 push 0x200
    Push(c, 0x0u);  // 000A0916 push 0x00
    Push(c, 0x10u);  // 000A0918 push 0x10
    Push(c, 0x3u);  // 000A091A push 0x03
    c.esi = c.ecx;  // 000A091C mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0923);  // 000A091E call 0x0009C520
    W32(c.esi, 0x7C8E08u);  // 000A0923 mov dword ptr [esi], 0x7C8E08
    c.eax = c.esi;  // 000A0929 mov eax, esi
    c.esi = Pop(c);  // 000A092B pop esi
    return Ret(c);  // 000A092C ret
loc_000A0930:
    Push(c, c.esi);  // 000A0930 push esi
    Push(c, 0x200u);  // 000A0931 push 0x200
    Push(c, 0x0u);  // 000A0936 push 0x00
    Push(c, 0x11u);  // 000A0938 push 0x11
    Push(c, 0x3u);  // 000A093A push 0x03
    c.esi = c.ecx;  // 000A093C mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0943);  // 000A093E call 0x0009C520
    W32(c.esi, 0x7C8E20u);  // 000A0943 mov dword ptr [esi], 0x7C8E20
    c.eax = c.esi;  // 000A0949 mov eax, esi
    c.esi = Pop(c);  // 000A094B pop esi
    return Ret(c);  // 000A094C ret
loc_000A0950:
    Push(c, c.esi);  // 000A0950 push esi
    Push(c, 0x600u);  // 000A0951 push 0x600
    Push(c, 0x1u);  // 000A0956 push 0x01
    Push(c, 0x0u);  // 000A0958 push 0x00
    Push(c, 0x2u);  // 000A095A push 0x02
    c.esi = c.ecx;  // 000A095C mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0963);  // 000A095E call 0x0009C520
    W32(c.esi, 0x7C8E38u);  // 000A0963 mov dword ptr [esi], 0x7C8E38
    c.eax = c.esi;  // 000A0969 mov eax, esi
    c.esi = Pop(c);  // 000A096B pop esi
    return Ret(c);  // 000A096C ret
loc_000A0A40:
    Push(c, c.esi);  // 000A0A40 push esi
    Push(c, 0x610u);  // 000A0A41 push 0x610
    Push(c, 0x1u);  // 000A0A46 push 0x01
    Push(c, 0x0u);  // 000A0A48 push 0x00
    Push(c, 0x4u);  // 000A0A4A push 0x04
    c.esi = c.ecx;  // 000A0A4C mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0A53);  // 000A0A4E call 0x0009C520
    W32(c.esi, 0x7C8E4Cu);  // 000A0A53 mov dword ptr [esi], 0x7C8E4C
    c.eax = c.esi;  // 000A0A59 mov eax, esi
    c.esi = Pop(c);  // 000A0A5B pop esi
    return Ret(c);  // 000A0A5C ret
loc_000A0A60:
    Push(c, c.esi);  // 000A0A60 push esi
    Push(c, 0x610u);  // 000A0A61 push 0x610
    Push(c, 0x1u);  // 000A0A66 push 0x01
    Push(c, 0x0u);  // 000A0A68 push 0x00
    Push(c, 0x5u);  // 000A0A6A push 0x05
    c.esi = c.ecx;  // 000A0A6C mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0A73);  // 000A0A6E call 0x0009C520
    W32(c.esi, 0x7C8E60u);  // 000A0A73 mov dword ptr [esi], 0x7C8E60
    c.eax = c.esi;  // 000A0A79 mov eax, esi
    c.esi = Pop(c);  // 000A0A7B pop esi
    return Ret(c);  // 000A0A7C ret
loc_000A0A80:
    Push(c, c.esi);  // 000A0A80 push esi
    Push(c, 0x1610u);  // 000A0A81 push 0x1610
    Push(c, 0x1u);  // 000A0A86 push 0x01
    Push(c, 0x0u);  // 000A0A88 push 0x00
    Push(c, 0x4u);  // 000A0A8A push 0x04
    c.esi = c.ecx;  // 000A0A8C mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0A93);  // 000A0A8E call 0x0009C520
    W32(c.esi, 0x7C8E74u);  // 000A0A93 mov dword ptr [esi], 0x7C8E74
    c.eax = c.esi;  // 000A0A99 mov eax, esi
    c.esi = Pop(c);  // 000A0A9B pop esi
    return Ret(c);  // 000A0A9C ret
loc_000A0AA0:
    Push(c, c.esi);  // 000A0AA0 push esi
    Push(c, 0x2u);  // 000A0AA1 push 0x02
    Push(c, 0x1u);  // 000A0AA3 push 0x01
    Push(c, 0x0u);  // 000A0AA5 push 0x00
    Push(c, 0x3u);  // 000A0AA7 push 0x03
    c.esi = c.ecx;  // 000A0AA9 mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0AB0);  // 000A0AAB call 0x0009C520
    W32(c.esi, 0x7C8E88u);  // 000A0AB0 mov dword ptr [esi], 0x7C8E88
    c.eax = c.esi;  // 000A0AB6 mov eax, esi
    c.esi = Pop(c);  // 000A0AB8 pop esi
    return Ret(c);  // 000A0AB9 ret
loc_000A0AC0:
    Push(c, c.esi);  // 000A0AC0 push esi
    Push(c, 0x2u);  // 000A0AC1 push 0x02
    Push(c, 0x1u);  // 000A0AC3 push 0x01
    Push(c, 0x0u);  // 000A0AC5 push 0x00
    Push(c, 0x3u);  // 000A0AC7 push 0x03
    c.esi = c.ecx;  // 000A0AC9 mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0AD0);  // 000A0ACB call 0x0009C520
    W32(c.esi, 0x7C8E9Cu);  // 000A0AD0 mov dword ptr [esi], 0x7C8E9C
    c.eax = c.esi;  // 000A0AD6 mov eax, esi
    c.esi = Pop(c);  // 000A0AD8 pop esi
    return Ret(c);  // 000A0AD9 ret
loc_000A0AE0:
    Push(c, c.esi);  // 000A0AE0 push esi
    Push(c, 0x4u);  // 000A0AE1 push 0x04
    Push(c, 0x1u);  // 000A0AE3 push 0x01
    Push(c, 0x0u);  // 000A0AE5 push 0x00
    Push(c, 0x3u);  // 000A0AE7 push 0x03
    c.esi = c.ecx;  // 000A0AE9 mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0AF0);  // 000A0AEB call 0x0009C520
    W32(c.esi, 0x7C8EB0u);  // 000A0AF0 mov dword ptr [esi], 0x7C8EB0
    c.eax = c.esi;  // 000A0AF6 mov eax, esi
    c.esi = Pop(c);  // 000A0AF8 pop esi
    return Ret(c);  // 000A0AF9 ret
loc_000A0B00:
    Push(c, c.esi);  // 000A0B00 push esi
    Push(c, 0x4u);  // 000A0B01 push 0x04
    Push(c, 0x1u);  // 000A0B03 push 0x01
    Push(c, 0x0u);  // 000A0B05 push 0x00
    Push(c, 0x3u);  // 000A0B07 push 0x03
    c.esi = c.ecx;  // 000A0B09 mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0B10);  // 000A0B0B call 0x0009C520
    W32(c.esi, 0x7C8EC4u);  // 000A0B10 mov dword ptr [esi], 0x7C8EC4
    c.eax = c.esi;  // 000A0B16 mov eax, esi
    c.esi = Pop(c);  // 000A0B18 pop esi
    return Ret(c);  // 000A0B19 ret
loc_000A0B20:
    Push(c, c.esi);  // 000A0B20 push esi
    Push(c, 0x80u);  // 000A0B21 push 0x80
    Push(c, 0x1u);  // 000A0B26 push 0x01
    Push(c, 0x0u);  // 000A0B28 push 0x00
    Push(c, 0x3u);  // 000A0B2A push 0x03
    c.esi = c.ecx;  // 000A0B2C mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0B33);  // 000A0B2E call 0x0009C520
    W32(c.esi, 0x7C8ED8u);  // 000A0B33 mov dword ptr [esi], 0x7C8ED8
    c.eax = c.esi;  // 000A0B39 mov eax, esi
    c.esi = Pop(c);  // 000A0B3B pop esi
    return Ret(c);  // 000A0B3C ret
loc_000A0B40:
    Push(c, c.esi);  // 000A0B40 push esi
    Push(c, 0x80u);  // 000A0B41 push 0x80
    Push(c, 0x1u);  // 000A0B46 push 0x01
    Push(c, 0x0u);  // 000A0B48 push 0x00
    Push(c, 0x3u);  // 000A0B4A push 0x03
    c.esi = c.ecx;  // 000A0B4C mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0B53);  // 000A0B4E call 0x0009C520
    W32(c.esi, 0x7C8EECu);  // 000A0B53 mov dword ptr [esi], 0x7C8EEC
    c.eax = c.esi;  // 000A0B59 mov eax, esi
    c.esi = Pop(c);  // 000A0B5B pop esi
    return Ret(c);  // 000A0B5C ret
loc_000A0B60:
    Push(c, c.esi);  // 000A0B60 push esi
    Push(c, 0x2840u);  // 000A0B61 push 0x2840
    Push(c, 0x1u);  // 000A0B66 push 0x01
    Push(c, 0x0u);  // 000A0B68 push 0x00
    Push(c, 0x2u);  // 000A0B6A push 0x02
    c.esi = c.ecx;  // 000A0B6C mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0B73);  // 000A0B6E call 0x0009C520
    W32(c.esi, 0x7C8F00u);  // 000A0B73 mov dword ptr [esi], 0x7C8F00
    c.eax = c.esi;  // 000A0B79 mov eax, esi
    c.esi = Pop(c);  // 000A0B7B pop esi
    return Ret(c);  // 000A0B7C ret
loc_000A0B80:
    Push(c, c.esi);  // 000A0B80 push esi
    Push(c, 0x4821u);  // 000A0B81 push 0x4821
    Push(c, 0x1u);  // 000A0B86 push 0x01
    Push(c, 0x0u);  // 000A0B88 push 0x00
    Push(c, 0x2u);  // 000A0B8A push 0x02
    c.esi = c.ecx;  // 000A0B8C mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0B93);  // 000A0B8E call 0x0009C520
    W32(c.esi, 0x7C8F14u);  // 000A0B93 mov dword ptr [esi], 0x7C8F14
    c.eax = c.esi;  // 000A0B99 mov eax, esi
    c.esi = Pop(c);  // 000A0B9B pop esi
    return Ret(c);  // 000A0B9C ret
loc_000A0BA0:
    Push(c, c.esi);  // 000A0BA0 push esi
    Push(c, 0x801u);  // 000A0BA1 push 0x801
    Push(c, 0x1u);  // 000A0BA6 push 0x01
    Push(c, 0x0u);  // 000A0BA8 push 0x00
    Push(c, 0x2u);  // 000A0BAA push 0x02
    c.esi = c.ecx;  // 000A0BAC mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0BB3);  // 000A0BAE call 0x0009C520
    W32(c.esi, 0x7C8F28u);  // 000A0BB3 mov dword ptr [esi], 0x7C8F28
    c.eax = c.esi;  // 000A0BB9 mov eax, esi
    c.esi = Pop(c);  // 000A0BBB pop esi
    return Ret(c);  // 000A0BBC ret
loc_000A0BC0:
    Push(c, c.esi);  // 000A0BC0 push esi
    Push(c, 0x1u);  // 000A0BC1 push 0x01
    Push(c, 0x1u);  // 000A0BC3 push 0x01
    Push(c, 0x0u);  // 000A0BC5 push 0x00
    Push(c, 0x6u);  // 000A0BC7 push 0x06
    c.esi = c.ecx;  // 000A0BC9 mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0BD0);  // 000A0BCB call 0x0009C520
    W32(c.esi, 0x7C8F3Cu);  // 000A0BD0 mov dword ptr [esi], 0x7C8F3C
    c.eax = c.esi;  // 000A0BD6 mov eax, esi
    c.esi = Pop(c);  // 000A0BD8 pop esi
    return Ret(c);  // 000A0BD9 ret
loc_000A0BE0:
    Push(c, c.esi);  // 000A0BE0 push esi
    Push(c, 0x800u);  // 000A0BE1 push 0x800
    Push(c, 0x1u);  // 000A0BE6 push 0x01
    Push(c, 0x0u);  // 000A0BE8 push 0x00
    Push(c, 0x6u);  // 000A0BEA push 0x06
    c.esi = c.ecx;  // 000A0BEC mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0BF3);  // 000A0BEE call 0x0009C520
    W32(c.esi, 0x7C8F50u);  // 000A0BF3 mov dword ptr [esi], 0x7C8F50
    c.eax = c.esi;  // 000A0BF9 mov eax, esi
    c.esi = Pop(c);  // 000A0BFB pop esi
    return Ret(c);  // 000A0BFC ret
loc_000A0C00:
    Push(c, c.esi);  // 000A0C00 push esi
    Push(c, 0x608u);  // 000A0C01 push 0x608
    Push(c, 0x1u);  // 000A0C06 push 0x01
    Push(c, 0x0u);  // 000A0C08 push 0x00
    Push(c, 0xAu);  // 000A0C0A push 0x0A
    c.esi = c.ecx;  // 000A0C0C mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0C13);  // 000A0C0E call 0x0009C520
    W32(c.esi, 0x7C8F64u);  // 000A0C13 mov dword ptr [esi], 0x7C8F64
    c.eax = c.esi;  // 000A0C19 mov eax, esi
    c.esi = Pop(c);  // 000A0C1B pop esi
    return Ret(c);  // 000A0C1C ret
loc_000A0C20:
    Push(c, c.esi);  // 000A0C20 push esi
    Push(c, 0x800u);  // 000A0C21 push 0x800
    Push(c, 0x1u);  // 000A0C26 push 0x01
    Push(c, 0x0u);  // 000A0C28 push 0x00
    Push(c, 0x3u);  // 000A0C2A push 0x03
    c.esi = c.ecx;  // 000A0C2C mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0C33);  // 000A0C2E call 0x0009C520
    W32(c.esi, 0x7C8F78u);  // 000A0C33 mov dword ptr [esi], 0x7C8F78
    c.eax = c.esi;  // 000A0C39 mov eax, esi
    c.esi = Pop(c);  // 000A0C3B pop esi
    return Ret(c);  // 000A0C3C ret
loc_000A0C40:
    Push(c, c.esi);  // 000A0C40 push esi
    Push(c, 0x2000u);  // 000A0C41 push 0x2000
    Push(c, 0x1u);  // 000A0C46 push 0x01
    Push(c, 0x0u);  // 000A0C48 push 0x00
    Push(c, 0x3u);  // 000A0C4A push 0x03
    c.esi = c.ecx;  // 000A0C4C mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0C53);  // 000A0C4E call 0x0009C520
    W32(c.esi, 0x7C8F8Cu);  // 000A0C53 mov dword ptr [esi], 0x7C8F8C
    c.eax = c.esi;  // 000A0C59 mov eax, esi
    c.esi = Pop(c);  // 000A0C5B pop esi
    return Ret(c);  // 000A0C5C ret
loc_000A0C60:
    Push(c, c.esi);  // 000A0C60 push esi
    Push(c, 0x4000u);  // 000A0C61 push 0x4000
    Push(c, 0x1u);  // 000A0C66 push 0x01
    Push(c, 0x0u);  // 000A0C68 push 0x00
    Push(c, 0x3u);  // 000A0C6A push 0x03
    c.esi = c.ecx;  // 000A0C6C mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0C73);  // 000A0C6E call 0x0009C520
    W32(c.esi, 0x7C8FA0u);  // 000A0C73 mov dword ptr [esi], 0x7C8FA0
    c.eax = c.esi;  // 000A0C79 mov eax, esi
    c.esi = Pop(c);  // 000A0C7B pop esi
    return Ret(c);  // 000A0C7C ret
loc_000A0C80:
    Push(c, c.esi);  // 000A0C80 push esi
    Push(c, 0x801u);  // 000A0C81 push 0x801
    Push(c, 0x1u);  // 000A0C86 push 0x01
    Push(c, 0x0u);  // 000A0C88 push 0x00
    Push(c, 0x9u);  // 000A0C8A push 0x09
    c.esi = c.ecx;  // 000A0C8C mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0C93);  // 000A0C8E call 0x0009C520
    W32(c.esi, 0x7C8FB4u);  // 000A0C93 mov dword ptr [esi], 0x7C8FB4
    c.eax = c.esi;  // 000A0C99 mov eax, esi
    c.esi = Pop(c);  // 000A0C9B pop esi
    return Ret(c);  // 000A0C9C ret
loc_000A0CA0:
    Push(c, c.esi);  // 000A0CA0 push esi
    Push(c, 0x100u);  // 000A0CA1 push 0x100
    Push(c, 0x1u);  // 000A0CA6 push 0x01
    Push(c, 0x0u);  // 000A0CA8 push 0x00
    Push(c, 0x5u);  // 000A0CAA push 0x05
    c.esi = c.ecx;  // 000A0CAC mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0CB3);  // 000A0CAE call 0x0009C520
    W32(c.esi, 0x7C8FC8u);  // 000A0CB3 mov dword ptr [esi], 0x7C8FC8
    c.eax = c.esi;  // 000A0CB9 mov eax, esi
    c.esi = Pop(c);  // 000A0CBB pop esi
    return Ret(c);  // 000A0CBC ret
loc_000A0CC0:
    Push(c, c.esi);  // 000A0CC0 push esi
    Push(c, 0x840u);  // 000A0CC1 push 0x840
    Push(c, 0x1u);  // 000A0CC6 push 0x01
    Push(c, 0x0u);  // 000A0CC8 push 0x00
    Push(c, 0x2u);  // 000A0CCA push 0x02
    c.esi = c.ecx;  // 000A0CCC mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0CD3);  // 000A0CCE call 0x0009C520
    W32(c.esi, 0x7C8FDCu);  // 000A0CD3 mov dword ptr [esi], 0x7C8FDC
    c.eax = c.esi;  // 000A0CD9 mov eax, esi
    c.esi = Pop(c);  // 000A0CDB pop esi
    return Ret(c);  // 000A0CDC ret
loc_000A0CE0:
    Push(c, c.esi);  // 000A0CE0 push esi
    Push(c, 0x40u);  // 000A0CE1 push 0x40
    Push(c, 0x1u);  // 000A0CE3 push 0x01
    Push(c, 0x0u);  // 000A0CE5 push 0x00
    Push(c, 0x2u);  // 000A0CE7 push 0x02
    c.esi = c.ecx;  // 000A0CE9 mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0CF0);  // 000A0CEB call 0x0009C520
    W32(c.esi, 0x7C8FF0u);  // 000A0CF0 mov dword ptr [esi], 0x7C8FF0
    c.eax = c.esi;  // 000A0CF6 mov eax, esi
    c.esi = Pop(c);  // 000A0CF8 pop esi
    return Ret(c);  // 000A0CF9 ret
loc_000A0D00:
    Push(c, c.esi);  // 000A0D00 push esi
    Push(c, 0x40u);  // 000A0D01 push 0x40
    Push(c, 0x1u);  // 000A0D03 push 0x01
    Push(c, 0x0u);  // 000A0D05 push 0x00
    Push(c, 0x2u);  // 000A0D07 push 0x02
    c.esi = c.ecx;  // 000A0D09 mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0D10);  // 000A0D0B call 0x0009C520
    W32(c.esi, 0x7C9004u);  // 000A0D10 mov dword ptr [esi], 0x7C9004
    c.eax = c.esi;  // 000A0D16 mov eax, esi
    c.esi = Pop(c);  // 000A0D18 pop esi
    return Ret(c);  // 000A0D19 ret
loc_000A0D20:
    Push(c, c.esi);  // 000A0D20 push esi
    Push(c, 0x40u);  // 000A0D21 push 0x40
    Push(c, 0x1u);  // 000A0D23 push 0x01
    Push(c, 0x0u);  // 000A0D25 push 0x00
    Push(c, 0x2u);  // 000A0D27 push 0x02
    c.esi = c.ecx;  // 000A0D29 mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0D30);  // 000A0D2B call 0x0009C520
    W32(c.esi, 0x7C9018u);  // 000A0D30 mov dword ptr [esi], 0x7C9018
    c.eax = c.esi;  // 000A0D36 mov eax, esi
    c.esi = Pop(c);  // 000A0D38 pop esi
    return Ret(c);  // 000A0D39 ret
loc_000A0D40:
    Push(c, c.esi);  // 000A0D40 push esi
    Push(c, 0x801u);  // 000A0D41 push 0x801
    Push(c, 0x1u);  // 000A0D46 push 0x01
    Push(c, 0x0u);  // 000A0D48 push 0x00
    Push(c, 0x6u);  // 000A0D4A push 0x06
    c.esi = c.ecx;  // 000A0D4C mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0D53);  // 000A0D4E call 0x0009C520
    W32(c.esi, 0x7C902Cu);  // 000A0D53 mov dword ptr [esi], 0x7C902C
    c.eax = c.esi;  // 000A0D59 mov eax, esi
    c.esi = Pop(c);  // 000A0D5B pop esi
    return Ret(c);  // 000A0D5C ret
loc_000A0D60:
    Push(c, c.esi);  // 000A0D60 push esi
    Push(c, 0x801u);  // 000A0D61 push 0x801
    Push(c, 0x1u);  // 000A0D66 push 0x01
    Push(c, 0x0u);  // 000A0D68 push 0x00
    Push(c, 0x9u);  // 000A0D6A push 0x09
    c.esi = c.ecx;  // 000A0D6C mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0D73);  // 000A0D6E call 0x0009C520
    W32(c.esi, 0x7C9040u);  // 000A0D73 mov dword ptr [esi], 0x7C9040
    c.eax = c.esi;  // 000A0D79 mov eax, esi
    c.esi = Pop(c);  // 000A0D7B pop esi
    return Ret(c);  // 000A0D7C ret
loc_000A0D80:
    Push(c, c.esi);  // 000A0D80 push esi
    Push(c, 0x801u);  // 000A0D81 push 0x801
    Push(c, 0x1u);  // 000A0D86 push 0x01
    Push(c, 0x0u);  // 000A0D88 push 0x00
    Push(c, 0x9u);  // 000A0D8A push 0x09
    c.esi = c.ecx;  // 000A0D8C mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0D93);  // 000A0D8E call 0x0009C520
    W32(c.esi, 0x7C9054u);  // 000A0D93 mov dword ptr [esi], 0x7C9054
    c.eax = c.esi;  // 000A0D99 mov eax, esi
    c.esi = Pop(c);  // 000A0D9B pop esi
    return Ret(c);  // 000A0D9C ret
loc_000A0DA0:
    Push(c, c.esi);  // 000A0DA0 push esi
    Push(c, 0xF8800u);  // 000A0DA1 push 0xF8800
    Push(c, 0x1u);  // 000A0DA6 push 0x01
    Push(c, 0x0u);  // 000A0DA8 push 0x00
    Push(c, 0xBu);  // 000A0DAA push 0x0B
    c.esi = c.ecx;  // 000A0DAC mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0DB3);  // 000A0DAE call 0x0009C520
    W32(c.esi, 0x7C9068u);  // 000A0DB3 mov dword ptr [esi], 0x7C9068
    c.eax = c.esi;  // 000A0DB9 mov eax, esi
    c.esi = Pop(c);  // 000A0DBB pop esi
    return Ret(c);  // 000A0DBC ret
loc_000A0DC0:
    Push(c, c.esi);  // 000A0DC0 push esi
    Push(c, 0x500001u);  // 000A0DC1 push 0x500001
    Push(c, 0x1u);  // 000A0DC6 push 0x01
    Push(c, 0x0u);  // 000A0DC8 push 0x00
    Push(c, 0x5u);  // 000A0DCA push 0x05
    c.esi = c.ecx;  // 000A0DCC mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0DD3);  // 000A0DCE call 0x0009C520
    W32(c.esi, 0x7C907Cu);  // 000A0DD3 mov dword ptr [esi], 0x7C907C
    c.eax = c.esi;  // 000A0DD9 mov eax, esi
    c.esi = Pop(c);  // 000A0DDB pop esi
    return Ret(c);  // 000A0DDC ret
loc_000A0DE0:
    Push(c, c.esi);  // 000A0DE0 push esi
    Push(c, 0x200001u);  // 000A0DE1 push 0x200001
    Push(c, 0x1u);  // 000A0DE6 push 0x01
    Push(c, 0x0u);  // 000A0DE8 push 0x00
    Push(c, 0x3u);  // 000A0DEA push 0x03
    c.esi = c.ecx;  // 000A0DEC mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0DF3);  // 000A0DEE call 0x0009C520
    W32(c.esi, 0x7C9090u);  // 000A0DF3 mov dword ptr [esi], 0x7C9090
    c.eax = c.esi;  // 000A0DF9 mov eax, esi
    c.esi = Pop(c);  // 000A0DFB pop esi
    return Ret(c);  // 000A0DFC ret
loc_000A0E00:
    Push(c, c.esi);  // 000A0E00 push esi
    Push(c, 0x3800041u);  // 000A0E01 push 0x3800041
    Push(c, 0x1u);  // 000A0E06 push 0x01
    Push(c, 0x0u);  // 000A0E08 push 0x00
    Push(c, 0x4u);  // 000A0E0A push 0x04
    c.esi = c.ecx;  // 000A0E0C mov esi, ecx
    CallAt(c, 0x0009C520, 0x000A0E13);  // 000A0E0E call 0x0009C520
    W32(c.esi, 0x7C90A4u);  // 000A0E13 mov dword ptr [esi], 0x7C90A4
    c.eax = c.esi;  // 000A0E19 mov eax, esi
    c.esi = Pop(c);  // 000A0E1B pop esi
    return Ret(c);  // 000A0E1C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00097CD0) { decomp::exact::apsParseActions(ctx); }

// the stream in eax, the name and the zone on the stack; cdecl
namespace decomp::exact {
// an effect file (FX_LoadEffectFile; the stream in eax, the name and zone on the stack): the effect object (0xd0 bytes,
// 16-aligned, 0x96c20) with its matrix, three floats (+0x40..+0x48) and scale (+0x4c), from version 1.02 on (0x83f000)
// the particle limit (+0x68 its absolute value), then each stage (count, two floats, flag, renderer by id with its
// parameter list, actions by id with their values and domains), then each emitter (name, three words), and 0x96630.
// Returns the effect, or 0 (nothing freed) when an action value has an unknown type.
// Every local lives in the game's frame at the original's offsets (aligned ebp frame, 0x174 bytes, then ebx, esi and
// edi pushed): the parameter buffers keep what earlier parameters left in them, and the word handed to 0x290150 has
// three bytes of whatever its slot held.
static void FX_LoadEffectFile(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 0023E6C0 push ebp
    c.ebp = c.esp;  // 0023E6C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0023E6C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x174u;  // 0023E6C6 sub esp, 0x174
    Push(c, c.ebx);  // 0023E6CC push ebx
    Push(c, c.esi);  // 0023E6CD push esi
    Push(c, c.edi);  // 0023E6CE push edi
    Push(c, 0xD0u);  // 0023E6CF push 0xD0
    Push(c, 0x10u);  // 0023E6D4 push 0x10
    c.edi = c.eax;  // 0023E6D6 mov edi, eax
    CallAt(c, 0x00042C60, 0x0023E6DD);  // 0023E6D8 call 0x00042C60
    c.ebx = 0u;  // 0023E6DD xor ebx, ebx
    c.esp = c.esp + 0x8u;  // 0023E6DF add esp, 0x08
    if (c.eax != c.ebx) {  // 0023E6E4 jz 0x0023E6F7
        c.ecx = R32(c.ebp + 0x8u);  // 0023E6E6 mov ecx, [ebp+0x08]
        Push(c, c.ecx);  // 0023E6E9 push ecx
        c.ecx = c.eax;  // 0023E6EA mov ecx, eax
        CallAt(c, 0x00096C20, 0x0023E6F1);  // 0023E6EC call 0x00096C20
        W32(c.esp + 0x28u, c.eax);  // 0023E6F1 mov [esp+0x28], eax
        goto loc_0023E6FB;  // 0023E6F5 jmp 0x0023E6FB
    }
    W32(c.esp + 0x28u, c.ebx);  // 0023E6F7 mov [esp+0x28], ebx
loc_0023E6FB:
    c.ecx = c.edi;  // 0023E6FB mov ecx, edi
    CallAt(c, 0x000557C0, 0x0023E702);  // 0023E6FD call 0x000557C0
    c.ecx = c.edi;  // 0023E702 mov ecx, edi
    CallAt(c, 0x00055840, 0x0023E709);  // 0023E704 call 0x00055840
    FstpF(c, c.esp + 0x2Cu);  // 0023E709 fstp [esp+0x2C]
    c.esi = c.esp + 0x140u;  // 0023E70D lea esi, [esp+0x140]
    W32(c.esp + 0x18u, 0x4u);  // 0023E714 mov dword ptr [esp+0x18], 0x04
    c.esp = c.esp;  // 0023E71C lea esp, [esp]
loc_0023E720:
    W32(c.esp + 0x1Cu, 0x4u);  // 0023E720 mov dword ptr [esp+0x1C], 0x04
loc_0023E728:
    c.ecx = c.edi;  // 0023E728 mov ecx, edi
    CallAt(c, 0x00055840, 0x0023E72F);  // 0023E72A call 0x00055840
    FstpF(c, c.esi);  // 0023E72F fstp [esi]
    c.eax = R32(c.esp + 0x1Cu);  // 0023E731 mov eax, [esp+0x1C]
    c.esi = c.esi + 0x4u;  // 0023E735 add esi, 0x04
    c.eax = c.eax - 1u;  // 0023E738 dec eax
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.eax);  // 0023E739 mov [esp+0x1C], eax
    if (ua != 0) goto loc_0023E728;  // 0023E73D jnz 0x0023E728
    W32(c.esp + 0x18u, R32(c.esp + 0x18u) - 1u);  // 0023E73F dec [esp+0x18]
    if (R32(c.esp + 0x18u) != 0) goto loc_0023E720;  // 0023E743 jnz 0x0023E720
    c.esi = R32(c.esp + 0x28u);  // 0023E745 mov esi, [esp+0x28]
    c.edx = c.esp + 0x140u;  // 0023E749 lea edx, [esp+0x140]
    Push(c, c.edx);  // 0023E750 push edx
    c.ecx = c.esi;  // 0023E751 mov ecx, esi
    CallAt(c, 0x00096400, 0x0023E758);  // 0023E753 call 0x00096400
    c.ecx = c.edi;  // 0023E758 mov ecx, edi
    CallAt(c, 0x00055840, 0x0023E75F);  // 0023E75A call 0x00055840
    FstpF(c, c.esp + 0x20u);  // 0023E75F fstp [esp+0x20]
    c.ecx = c.edi;  // 0023E763 mov ecx, edi
    CallAt(c, 0x00055840, 0x0023E76A);  // 0023E765 call 0x00055840
    FstpF(c, c.esp + 0x30u);  // 0023E76A fstp [esp+0x30]
    c.ecx = c.edi;  // 0023E76E mov ecx, edi
    CallAt(c, 0x00055840, 0x0023E775);  // 0023E770 call 0x00055840
    FstpF(c, c.esp + 0x24u);  // 0023E775 fstp [esp+0x24]
    c.ecx = c.edi;  // 0023E779 mov ecx, edi
    CallAt(c, 0x00055840, 0x0023E780);  // 0023E77B call 0x00055840
    FstpF(c, c.esi + 0x4Cu);  // 0023E780 fstp [esi+0x4C]
    c.eax = R32(c.esp + 0x20u);  // 0023E783 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x30u);  // 0023E787 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x24u);  // 0023E78B mov edx, [esp+0x24]
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0023E78F movss xmm0, dword ptr [esp+0x2C]
    fa = c.xmm[0].f[0]; fb = F(0x83F000u);
    W32(c.esi + 0x40u, c.eax);  // 0023E79C mov [esi+0x40], eax
    W32(c.esi + 0x44u, c.ecx);  // 0023E79F mov [esi+0x44], ecx
    W32(c.esi + 0x48u, c.edx);  // 0023E7A2 mov [esi+0x48], edx
    W32(c.esp + 0x58u, 0x40u);  // 0023E7A5 mov dword ptr [esp+0x58], 0x40
    if (fa >= fb) {  // 0023E7AD jb 0x0023E7C2
        c.ecx = c.edi;  // 0023E7AF mov ecx, edi
        CallAt(c, 0x000557C0, 0x0023E7B6);  // 0023E7B1 call 0x000557C0
        W32(c.esp + 0x58u, c.eax);  // 0023E7B6 mov [esp+0x58], eax
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0023E7BA cdq
        c.eax = c.eax ^ c.edx;  // 0023E7BB xor eax, edx
        c.eax = c.eax - c.edx;  // 0023E7BD sub eax, edx
        W32(c.esi + 0x68u, c.eax);  // 0023E7BF mov [esi+0x68], eax
    }
    c.ecx = c.edi;  // 0023E7C2 mov ecx, edi
    CallAt(c, 0x000557C0, 0x0023E7C9);  // 0023E7C4 call 0x000557C0
    Push(c, c.eax);  // 0023E7C9 push eax
    c.ecx = c.esi;  // 0023E7CA mov ecx, esi
    W32(c.esp + 0x24u, c.eax);  // 0023E7CC mov [esp+0x24], eax
    CallAt(c, 0x000968D0, 0x0023E7D5);  // 0023E7D0 call 0x000968D0
    ua = R32(c.esp + 0x20u); ub = c.ebx;
    W32(c.esp + 0x30u, c.ebx);  // 0023E7D9 mov [esp+0x30], ebx
    if (int32_t(ua) <= int32_t(ub)) goto loc_0023EB4A;  // 0023E7DD jle 0x0023EB4A
loc_0023E7E3:
    c.ecx = c.edi;  // 0023E7E3 mov ecx, edi
    CallAt(c, 0x000557C0, 0x0023E7EA);  // 0023E7E5 call 0x000557C0
    c.ecx = c.edi;  // 0023E7EA mov ecx, edi
    W32(c.esp + 0x50u, c.eax);  // 0023E7EC mov [esp+0x50], eax
    CallAt(c, 0x00055840, 0x0023E7F5);  // 0023E7F0 call 0x00055840
    FstpF(c, c.esp + 0x48u);  // 0023E7F5 fstp [esp+0x48]
    c.ecx = c.edi;  // 0023E7F9 mov ecx, edi
    CallAt(c, 0x00055840, 0x0023E800);  // 0023E7FB call 0x00055840
    FstpF(c, c.esp + 0x54u);  // 0023E800 fstp [esp+0x54]
    c.ecx = c.edi;  // 0023E804 mov ecx, edi
    CallAt(c, 0x000557C0, 0x0023E80B);  // 0023E806 call 0x000557C0
    c.ecx = c.edi;  // 0023E80B mov ecx, edi
    W32(c.esp + 0x4Cu, c.eax);  // 0023E80D mov [esp+0x4C], eax
    CallAt(c, 0x00055800, 0x0023E816);  // 0023E811 call 0x00055800
    c.ecx = c.edi;  // 0023E816 mov ecx, edi
    W32(c.esp + 0x78u, c.eax);  // 0023E818 mov [esp+0x78], eax
    CallAt(c, 0x00055840, 0x0023E821);  // 0023E81C call 0x00055840
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0023E821 fstp st0
    c.ecx = c.edi;  // 0023E823 mov ecx, edi
    W32(c.esp + 0x34u, c.ebx);  // 0023E825 mov [esp+0x34], ebx
    W16(c.esp + 0x38u, uint16_t((c.ebx & 0xFFFF)));  // 0023E829 mov word ptr [esp+0x38], bx
    W16(c.esp + 0x3Au, uint16_t((c.ebx & 0xFFFF)));  // 0023E82E mov word ptr [esp+0x3A], bx
    CallAt(c, 0x000557C0, 0x0023E838);  // 0023E833 call 0x000557C0
    c.esi = c.eax;  // 0023E838 mov esi, eax
    Push(c, c.esi);  // 0023E83A push esi
    c.ecx = c.esp + 0x38u;  // 0023E83B lea ecx, [esp+0x38]
    CallAt(c, 0x00029760, 0x0023E844);  // 0023E83F call 0x00029760
    if (int32_t(c.esi) <= int32_t(c.ebx)) goto loc_0023E86C;  // 0023E846 jle 0x0023E86C
    W32(c.esp + 0x1Cu, c.esi);  // 0023E848 mov [esp+0x1C], esi
    c.esp = c.esp;  // 0023E84C lea esp, [esp]
loc_0023E850:
    c.esi = c.esp + 0x130u;  // 0023E850 lea esi, [esp+0x130]
    CallAt(c, 0x00238570, 0x0023E85C);  // 0023E857 call 0x00238570
    Push(c, c.eax);  // 0023E85C push eax
    c.ecx = c.esp + 0x38u;  // 0023E85D lea ecx, [esp+0x38]
    CallAt(c, 0x00029820, 0x0023E866);  // 0023E861 call 0x00029820
    W32(c.esp + 0x1Cu, R32(c.esp + 0x1Cu) - 1u);  // 0023E866 dec [esp+0x1C]
    if (R32(c.esp + 0x1Cu) != 0) goto loc_0023E850;  // 0023E86A jnz 0x0023E850
loc_0023E86C:
    c.eax = c.esp + 0x34u;  // 0023E86C lea eax, [esp+0x34]
    Push(c, c.eax);  // 0023E870 push eax
    c.ecx = c.esp + 0x7Cu;  // 0023E871 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 0023E875 push ecx
    Push(c, c.ebx);  // 0023E876 push ebx
    CallAt(c, 0x00098EC0, 0x0023E87C);  // 0023E877 call 0x00098EC0
    c.edx = R32(c.esp + 0x64u);  // 0023E87C mov edx, [esp+0x64]
    c.esi = c.eax;  // 0023E880 mov esi, eax
    W32(c.esi + 0x8u, c.edx);  // 0023E882 mov [esi+0x08], edx
    c.eax = R32(c.esp + 0x40u);  // 0023E885 mov eax, [esp+0x40]
    c.esp = c.esp + 0xCu;  // 0023E889 add esp, 0x0C
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x74u, c.esi);  // 0023E88E mov [esp+0x74], esi
    if (ua != ub) {  // 0023E892 jz 0x0023E8C7
        c.ecx = R32(0x909948u);  // 0023E894 mov ecx, [0x00909948]
        W32(c.esp + 0x24u, c.ecx);  // 0023E89A mov [esp+0x24], ecx
        c.ecx = R32(0x8BB760u);  // 0023E89E mov ecx, [0x008BB760]
        c.edx = R32(c.ecx);  // 0023E8A4 mov edx, [ecx]
        Push(c, c.eax);  // 0023E8A6 push eax
        W32(0x909948u, c.ebx);  // 0023E8A7 mov [0x00909948], ebx
        CallAt(c, R32(c.edx + 0x8u), 0x0023E8B0);  // 0023E8AD call [edx+0x08]
        c.eax = R32(c.esp + 0x24u);  // 0023E8B0 mov eax, [esp+0x24]
        W32(0x909948u, c.eax);  // 0023E8B4 mov [0x00909948], eax
        W32(c.esp + 0x34u, c.ebx);  // 0023E8B9 mov [esp+0x34], ebx
        W16(c.esp + 0x38u, uint16_t((c.ebx & 0xFFFF)));  // 0023E8BD mov word ptr [esp+0x38], bx
        W16(c.esp + 0x3Au, uint16_t((c.ebx & 0xFFFF)));  // 0023E8C2 mov word ptr [esp+0x3A], bx
    }
    Push(c, 0xCu);  // 0023E8C7 push 0x0C
    CallAt(c, 0x00042C10, 0x0023E8CE);  // 0023E8C9 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0023E8CE add esp, 0x04
    if (c.eax != c.ebx) {  // 0023E8D3 jz 0x0023E8E2
        c.ecx = c.eax;  // 0023E8D5 mov ecx, eax
        CallAt(c, 0x0009CA70, 0x0023E8DC);  // 0023E8D7 call 0x0009CA70
        W32(c.esp + 0x1Cu, c.eax);  // 0023E8DC mov [esp+0x1C], eax
        goto loc_0023E8E6;  // 0023E8E0 jmp 0x0023E8E6
    }
    W32(c.esp + 0x1Cu, c.ebx);  // 0023E8E2 mov [esp+0x1C], ebx
loc_0023E8E6:
    c.ecx = c.edi;  // 0023E8E6 mov ecx, edi
    CallAt(c, 0x000557C0, 0x0023E8ED);  // 0023E8E8 call 0x000557C0
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x64u, c.eax);  // 0023E8EF mov [esp+0x64], eax
    W32(c.esp + 0x24u, c.ebx);  // 0023E8F3 mov [esp+0x24], ebx
    if (ua <= ub) goto loc_0023EB06;  // 0023E8F7 jbe 0x0023EB06
    c.ecx = c.ecx;  // 0023E8FD lea ecx, [ecx]
loc_0023E900:
    c.ecx = c.edi;  // 0023E900 mov ecx, edi
    CallAt(c, 0x00055800, 0x0023E907);  // 0023E902 call 0x00055800
    c.ecx = c.edi;  // 0023E907 mov ecx, edi
    W32(c.esp + 0x60u, c.eax);  // 0023E909 mov [esp+0x60], eax
    CallAt(c, 0x00055840, 0x0023E912);  // 0023E90D call 0x00055840
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0023E912 fstp st0
    c.ecx = c.esp + 0x60u;  // 0023E914 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0023E918 push ecx
    Push(c, c.ebx);  // 0023E919 push ebx
    CallAt(c, 0x00097CD0, 0x0023E91F);  // 0023E91A call 0x00097CD0
    c.esi = c.eax;  // 0023E91F mov esi, eax
    c.esp = c.esp + 0x8u;  // 0023E921 add esp, 0x08
    c.ecx = c.edi;  // 0023E924 mov ecx, edi
    W32(c.esp + 0x70u, c.esi);  // 0023E926 mov [esp+0x70], esi
    CallAt(c, 0x000557C0, 0x0023E92F);  // 0023E92A call 0x000557C0
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x44u, c.eax);  // 0023E931 mov [esp+0x44], eax
    W32(c.esp + 0x18u, c.ebx);  // 0023E935 mov [esp+0x18], ebx
    if (int32_t(ua) <= int32_t(ub)) goto loc_0023EA06;  // 0023E939 jle 0x0023EA06
loc_0023E940:
    c.ecx = c.edi;  // 0023E940 mov ecx, edi
    CallAt(c, 0x000557C0, 0x0023E947);  // 0023E942 call 0x000557C0
    ua = c.eax; ub = c.ebx;
    c.eax = c.eax - c.ebx;  // 0023E947 sub eax, ebx
    if (ua != ub) {  // 0023E949 jz 0x0023E9D5
        c.eax = c.eax - 1u;  // 0023E94F dec eax
        if (c.eax != 0) goto loc_0023EC20;  // 0023E950 jnz 0x0023EC20
        Push(c, 0x7Fu);  // 0023E956 push 0x7F
        c.edx = c.esp + 0x70u;  // 0023E958 lea edx, [esp+0x70]
        Push(c, c.edx);  // 0023E95C push edx
        c.eax = c.esp + 0xB8u;  // 0023E95D lea eax, [esp+0xB8]
        Push(c, c.eax);  // 0023E964 push eax
        c.ecx = c.edi;  // 0023E965 mov ecx, edi
        W8(c.esp + 0x13Bu, uint8_t((c.ebx & 0xFF)));  // 0023E967 mov byte ptr [esp+0x13B], bl
        W8(c.esp + 0xBCu, uint8_t((c.ebx & 0xFF)));  // 0023E96E mov byte ptr [esp+0xBC], bl
        CallAt(c, 0x00055880, 0x0023E97A);  // 0023E975 call 0x00055880
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x6Cu)));  // 0023E97A mov al, byte ptr [esp+0x6C]
        c.ecx = (c.eax & 0xFF);  // 0023E97E movzx ecx, al
        W8(c.esp + 0x12Fu, uint8_t((c.eax & 0xFF)));  // 0023E981 mov byte ptr [esp+0x12F], al
        c.edx = c.esp + 0xB0u;  // 0023E988 lea edx, [esp+0xB0]
        W8(c.esp + c.ecx * 1 + 0xB0u, uint8_t((c.ebx & 0xFF)));  // 0023E98F mov byte ptr [esp+ecx*1+0xB0], bl
        Push(c, c.edx);  // 0023E996 push edx
        c.ecx = c.esp + 0x94u;  // 0023E997 lea ecx, [esp+0x94]
        CallAt(c, 0x00011060, 0x0023E9A3);  // 0023E99E call 0x00011060
        c.ecx = R32(c.ebp + 0xCu);  // 0023E9A3 mov ecx, [ebp+0x0C]
        c.edx = R32(0x95F630u);  // 0023E9A6 mov edx, [0x0095F630]
        W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 0023E9AC mov byte ptr [esp+0x7C], bl
        c.eax = R32(c.esp + 0x7Cu);  // 0023E9B0 mov eax, [esp+0x7C]
        Push(c, c.eax);  // 0023E9B4 push eax
        Push(c, c.ebx);  // 0023E9B5 push ebx
        Push(c, c.ecx);  // 0023E9B6 push ecx
        Push(c, c.edx);  // 0023E9B7 push edx
        c.ebx = c.esp + 0xA0u;  // 0023E9B8 lea ebx, [esp+0xA0]
        CallAt(c, 0x00290150, 0x0023E9C4);  // 0023E9BF call 0x00290150
        Push(c, c.eax);  // 0023E9C4 push eax
        c.eax = R32(c.esp + 0x1Cu);  // 0023E9C5 mov eax, [esp+0x1C]
        Push(c, c.eax);  // 0023E9C9 push eax
        c.ecx = c.esi;  // 0023E9CA mov ecx, esi
        CallAt(c, 0x0009C330, 0x0023E9D1);  // 0023E9CC call 0x0009C330
        c.ebx = 0u;  // 0023E9D1 xor ebx, ebx
        goto loc_0023E9F1;  // 0023E9D3 jmp 0x0023E9F1
    }
    c.ecx = c.edi;  // 0023E9D5 mov ecx, edi
    CallAt(c, 0x00055840, 0x0023E9DC);  // 0023E9D7 call 0x00055840
    FstpF(c, c.esp + 0x2Cu);  // 0023E9DC fstp [esp+0x2C]
    c.ecx = R32(c.esp + 0x2Cu);  // 0023E9E0 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x18u);  // 0023E9E4 mov edx, [esp+0x18]
    Push(c, c.ecx);  // 0023E9E8 push ecx
    Push(c, c.edx);  // 0023E9E9 push edx
    c.ecx = c.esi;  // 0023E9EA mov ecx, esi
    CallAt(c, 0x0009C330, 0x0023E9F1);  // 0023E9EC call 0x0009C330
loc_0023E9F1:
    c.eax = R32(c.esp + 0x18u);  // 0023E9F1 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x44u);  // 0023E9F5 mov ecx, [esp+0x44]
    c.eax = c.eax + 1u;  // 0023E9F9 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x18u, c.eax);  // 0023E9FC mov [esp+0x18], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0023E940;  // 0023EA00 jl 0x0023E940
loc_0023EA06:
    c.ecx = c.edi;  // 0023EA06 mov ecx, edi
    CallAt(c, 0x000557C0, 0x0023EA0D);  // 0023EA08 call 0x000557C0
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x68u, c.eax);  // 0023EA0F mov [esp+0x68], eax
    W32(c.esp + 0x18u, c.ebx);  // 0023EA13 mov [esp+0x18], ebx
    if (int32_t(ua) <= int32_t(ub)) goto loc_0023EAE3;  // 0023EA17 jle 0x0023EAE3
    c.ecx = c.ecx;  // 0023EA1D lea ecx, [ecx]
loc_0023EA20:
    c.ecx = c.edi;  // 0023EA20 mov ecx, edi
    CallAt(c, 0x00055800, 0x0023EA27);  // 0023EA22 call 0x00055800
    c.ecx = c.edi;  // 0023EA27 mov ecx, edi
    W32(c.esp + 0x5Cu, c.eax);  // 0023EA29 mov [esp+0x5C], eax
    CallAt(c, 0x00055840, 0x0023EA32);  // 0023EA2D call 0x00055840
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0023EA32 fstp st0
    c.ecx = c.edi;  // 0023EA34 mov ecx, edi
    W32(c.esp + 0x3Cu, c.ebx);  // 0023EA36 mov [esp+0x3C], ebx
    W16(c.esp + 0x40u, uint16_t((c.ebx & 0xFFFF)));  // 0023EA3A mov word ptr [esp+0x40], bx
    W16(c.esp + 0x42u, uint16_t((c.ebx & 0xFFFF)));  // 0023EA3F mov word ptr [esp+0x42], bx
    CallAt(c, 0x000557C0, 0x0023EA49);  // 0023EA44 call 0x000557C0
    if (int32_t(c.eax) <= int32_t(c.ebx)) goto loc_0023EA73;  // 0023EA4B jle 0x0023EA73
    W32(c.esp + 0x2Cu, c.eax);  // 0023EA4D mov [esp+0x2C], eax
loc_0023EA51:
    c.esi = c.esp + 0x80u;  // 0023EA51 lea esi, [esp+0x80]
    CallAt(c, 0x00238570, 0x0023EA5D);  // 0023EA58 call 0x00238570
    c.eax = c.esi;  // 0023EA5D mov eax, esi
    Push(c, c.eax);  // 0023EA5F push eax
    c.ecx = c.esp + 0x40u;  // 0023EA60 lea ecx, [esp+0x40]
    CallAt(c, 0x00029820, 0x0023EA69);  // 0023EA64 call 0x00029820
    W32(c.esp + 0x2Cu, R32(c.esp + 0x2Cu) - 1u);  // 0023EA69 dec [esp+0x2C]
    if (R32(c.esp + 0x2Cu) != 0) goto loc_0023EA51;  // 0023EA6D jnz 0x0023EA51
    c.esi = R32(c.esp + 0x70u);  // 0023EA6F mov esi, [esp+0x70]
loc_0023EA73:
    c.ecx = c.esp + 0x3Cu;  // 0023EA73 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0023EA77 push ecx
    c.edx = c.esp + 0x60u;  // 0023EA78 lea edx, [esp+0x60]
    Push(c, c.edx);  // 0023EA7C push edx
    Push(c, c.ebx);  // 0023EA7D push ebx
    CallAt(c, 0x00098820, 0x0023EA83);  // 0023EA7E call 0x00098820
    c.esp = c.esp + 0xCu;  // 0023EA83 add esp, 0x0C
    Push(c, c.eax);  // 0023EA86 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 0023EA87 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 0023EA8B push eax
    c.ecx = c.esi;  // 0023EA8C mov ecx, esi
    CallAt(c, 0x0009C350, 0x0023EA93);  // 0023EA8E call 0x0009C350
    c.eax = R32(c.esp + 0x3Cu);  // 0023EA93 mov eax, [esp+0x3C]
    if (c.eax != c.ebx) {  // 0023EA99 jz 0x0023EACE
        c.ecx = R32(0x909948u);  // 0023EA9B mov ecx, [0x00909948]
        W32(c.esp + 0x44u, c.ecx);  // 0023EAA1 mov [esp+0x44], ecx
        c.ecx = R32(0x8BB760u);  // 0023EAA5 mov ecx, [0x008BB760]
        c.edx = R32(c.ecx);  // 0023EAAB mov edx, [ecx]
        Push(c, c.eax);  // 0023EAAD push eax
        W32(0x909948u, c.ebx);  // 0023EAAE mov [0x00909948], ebx
        CallAt(c, R32(c.edx + 0x8u), 0x0023EAB7);  // 0023EAB4 call [edx+0x08]
        c.eax = R32(c.esp + 0x44u);  // 0023EAB7 mov eax, [esp+0x44]
        W32(0x909948u, c.eax);  // 0023EABB mov [0x00909948], eax
        W32(c.esp + 0x3Cu, c.ebx);  // 0023EAC0 mov [esp+0x3C], ebx
        W16(c.esp + 0x40u, uint16_t((c.ebx & 0xFFFF)));  // 0023EAC4 mov word ptr [esp+0x40], bx
        W16(c.esp + 0x42u, uint16_t((c.ebx & 0xFFFF)));  // 0023EAC9 mov word ptr [esp+0x42], bx
    }
    c.eax = R32(c.esp + 0x18u);  // 0023EACE mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x68u);  // 0023EAD2 mov ecx, [esp+0x68]
    c.eax = c.eax + 1u;  // 0023EAD6 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x18u, c.eax);  // 0023EAD9 mov [esp+0x18], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0023EA20;  // 0023EADD jl 0x0023EA20
loc_0023EAE3:
    c.ecx = R32(c.esp + 0x1Cu);  // 0023EAE3 mov ecx, [esp+0x1C]
    Push(c, c.esi);  // 0023EAE7 push esi
    CallAt(c, 0x0009CB00, 0x0023EAED);  // 0023EAE8 call 0x0009CB00
    c.eax = R32(c.esp + 0x24u);  // 0023EAED mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x64u);  // 0023EAF1 mov ecx, [esp+0x64]
    c.eax = c.eax + 1u;  // 0023EAF5 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x24u, c.eax);  // 0023EAF8 mov [esp+0x24], eax
    if (ua < ub) goto loc_0023E900;  // 0023EAFC jb 0x0023E900
    c.esi = R32(c.esp + 0x74u);  // 0023EB02 mov esi, [esp+0x74]
loc_0023EB06:
    c.eax = R32(c.esp + 0x4Cu);  // 0023EB06 mov eax, [esp+0x4C]
    c.edx = R32(c.esp + 0x1Cu);  // 0023EB0A mov edx, [esp+0x1C]
    c.ecx = 0u;  // 0023EB0E xor ecx, ecx
    ua = c.eax; ub = c.ebx;
    c.eax = R32(c.esp + 0x54u);  // 0023EB12 mov eax, [esp+0x54]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0023EB16 setnz cl
    Push(c, c.ecx);  // 0023EB19 push ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 0023EB1A mov ecx, [esp+0x4C]
    Push(c, c.edx);  // 0023EB1E push edx
    c.edx = R32(c.esp + 0x58u);  // 0023EB1F mov edx, [esp+0x58]
    Push(c, c.esi);  // 0023EB23 push esi
    c.esi = R32(c.esp + 0x3Cu);  // 0023EB24 mov esi, [esp+0x3C]
    Push(c, c.eax);  // 0023EB28 push eax
    Push(c, c.ecx);  // 0023EB29 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0023EB2A mov ecx, [esp+0x3C]
    Push(c, c.edx);  // 0023EB2E push edx
    Push(c, c.esi);  // 0023EB2F push esi
    CallAt(c, 0x00096AF0, 0x0023EB35);  // 0023EB30 call 0x00096AF0
    c.eax = R32(c.esp + 0x20u);  // 0023EB35 mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 0023EB39 inc esi
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x30u, c.esi);  // 0023EB3C mov [esp+0x30], esi
    if (int32_t(ua) < int32_t(ub)) goto loc_0023E7E3;  // 0023EB40 jl 0x0023E7E3
    c.esi = R32(c.esp + 0x28u);  // 0023EB46 mov esi, [esp+0x28]
loc_0023EB4A:
    c.ecx = c.edi;  // 0023EB4A mov ecx, edi
    CallAt(c, 0x000557C0, 0x0023EB51);  // 0023EB4C call 0x000557C0
    Push(c, c.eax);  // 0023EB51 push eax
    c.ecx = c.esi;  // 0023EB52 mov ecx, esi
    W32(c.esp + 0x24u, c.eax);  // 0023EB54 mov [esp+0x24], eax
    CallAt(c, 0x00096BB0, 0x0023EB5D);  // 0023EB58 call 0x00096BB0
    c.eax = R32(c.esp + 0x20u);  // 0023EB5D mov eax, [esp+0x20]
    c.esi = 0u;  // 0023EB61 xor esi, esi
    if (int32_t(c.eax) <= int32_t(c.ebx)) goto loc_0023EC0C;  // 0023EB65 jle 0x0023EC0C
    goto loc_0023EB70;  // 0023EB6B jmp 0x0023EB70
loc_0023EB70:
    Push(c, 0x7Fu);  // 0023EB70 push 0x7F
    c.eax = c.esp + 0x54u;  // 0023EB72 lea eax, [esp+0x54]
    Push(c, c.eax);  // 0023EB76 push eax
    c.ecx = c.esp + 0xB8u;  // 0023EB77 lea ecx, [esp+0xB8]
    Push(c, c.ecx);  // 0023EB7E push ecx
    c.ecx = c.edi;  // 0023EB7F mov ecx, edi
    W8(c.esp + 0x13Bu, uint8_t((c.ebx & 0xFF)));  // 0023EB81 mov byte ptr [esp+0x13B], bl
    W8(c.esp + 0xBCu, uint8_t((c.ebx & 0xFF)));  // 0023EB88 mov byte ptr [esp+0xBC], bl
    CallAt(c, 0x00055880, 0x0023EB94);  // 0023EB8F call 0x00055880
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x50u)));  // 0023EB94 mov al, byte ptr [esp+0x50]
    c.edx = (c.eax & 0xFF);  // 0023EB98 movzx edx, al
    W8(c.esp + 0x12Fu, uint8_t((c.eax & 0xFF)));  // 0023EB9B mov byte ptr [esp+0x12F], al
    c.ecx = c.edi;  // 0023EBA2 mov ecx, edi
    W8(c.esp + c.edx * 1 + 0xB0u, uint8_t((c.ebx & 0xFF)));  // 0023EBA4 mov byte ptr [esp+edx*1+0xB0], bl
    CallAt(c, 0x000557C0, 0x0023EBB0);  // 0023EBAB call 0x000557C0
    c.ecx = c.edi;  // 0023EBB0 mov ecx, edi
    W32(c.esp + 0x4Cu, c.eax);  // 0023EBB2 mov [esp+0x4C], eax
    CallAt(c, 0x000557C0, 0x0023EBBB);  // 0023EBB6 call 0x000557C0
    c.ecx = c.edi;  // 0023EBBB mov ecx, edi
    W32(c.esp + 0x54u, c.eax);  // 0023EBBD mov [esp+0x54], eax
    CallAt(c, 0x000557C0, 0x0023EBC6);  // 0023EBC1 call 0x000557C0
    W32(c.esp + 0x48u, c.eax);  // 0023EBC6 mov [esp+0x48], eax
    c.eax = c.esp + 0xB0u;  // 0023EBCA lea eax, [esp+0xB0]
    Push(c, c.eax);  // 0023EBD1 push eax
    c.ecx = c.esp + 0x94u;  // 0023EBD2 lea ecx, [esp+0x94]
    CallAt(c, 0x00011060, 0x0023EBDE);  // 0023EBD9 call 0x00011060
    c.ecx = R32(c.esp + 0x48u);  // 0023EBDE mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x54u);  // 0023EBE2 mov edx, [esp+0x54]
    c.eax = R32(c.esp + 0x4Cu);  // 0023EBE6 mov eax, [esp+0x4C]
    Push(c, c.ecx);  // 0023EBEA push ecx
    Push(c, c.edx);  // 0023EBEB push edx
    Push(c, c.eax);  // 0023EBEC push eax
    c.ecx = c.esp + 0x9Cu;  // 0023EBED lea ecx, [esp+0x9C]
    Push(c, c.ecx);  // 0023EBF4 push ecx
    c.ecx = R32(c.esp + 0x38u);  // 0023EBF5 mov ecx, [esp+0x38]
    Push(c, c.esi);  // 0023EBF9 push esi
    CallAt(c, 0x00096500, 0x0023EBFF);  // 0023EBFA call 0x00096500
    c.eax = R32(c.esp + 0x20u);  // 0023EBFF mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 0023EC03 inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0023EB70;  // 0023EC06 jl 0x0023EB70
loc_0023EC0C:
    c.esi = R32(c.esp + 0x28u);  // 0023EC0C mov esi, [esp+0x28]
    c.ecx = c.esi;  // 0023EC10 mov ecx, esi
    CallAt(c, 0x00096630, 0x0023EC17);  // 0023EC12 call 0x00096630
    c.eax = c.esi;  // 0023EC17 mov eax, esi
    c.edi = Pop(c);  // 0023EC19 pop edi
    c.esi = Pop(c);  // 0023EC1A pop esi
    c.ebx = Pop(c);  // 0023EC1B pop ebx
    c.esp = c.ebp;  // 0023EC1C mov esp, ebp
    c.ebp = Pop(c);  // 0023EC1E pop ebp
    return Ret(c);  // 0023EC1F ret
loc_0023EC20:
    c.edi = Pop(c);  // 0023EC20 pop edi
    c.esi = Pop(c);  // 0023EC21 pop esi
    c.eax = 0u;  // 0023EC22 xor eax, eax
    c.ebx = Pop(c);  // 0023EC24 pop ebx
    c.esp = c.ebp;  // 0023EC25 mov esp, ebp
    c.ebp = Pop(c);  // 0023EC27 pop ebp
    return Ret(c);  // 0023EC28 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0023E6C0) { decomp::exact::FX_LoadEffectFile(ctx); }

// ---- from lahf_large.cpp ----
// Larger free functions with ucomiss/fucomip + lahf + test ah + jp compares: the script mover's trajectory setup,
// the effects system's view, the renderer's scene start, an effects draw, the subtitles, the anim parameter
// defaults and a script box test (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's. x87 arithmetic is the game's own, at its precision (x87_prec), one operation a line.
namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// FxOp1d5_Draw: an effects draw op: the quad batch's material (nglQuadBatch_SetMaterial 0x9D5B0), vertex shader constants (0x3E7490) and shaders (0x760C0, 0x760A0) set, then quads reserved (nglQuadBatch_Reserve 0x9D200) and written from the element and the effects view (0x909984), with FastAcos (0xA7570)
void FxOp1d5_Draw(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000A6E40 push ebp
    c.ebp = c.esp;  // 000A6E41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A6E43 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x124u;  // 000A6E46 sub esp, 0x124
    Push(c, c.ebx);  // 000A6E4C push ebx
    Push(c, c.esi);  // 000A6E4D push esi
    Push(c, c.edi);  // 000A6E4E push edi
    c.edi = c.ecx;  // 000A6E4F mov edi, ecx
    c.eax = R32(c.edi + 0x80u);  // 000A6E51 mov eax, [edi+0x80]
    c.ecx = R32(c.eax + 0x24u);  // 000A6E57 mov ecx, [eax+0x24]
    c.edx = R32(c.eax + 0x20u);  // 000A6E5A mov edx, [eax+0x20]
    Push(c, 0x7Fu);  // 000A6E5D push 0x7F
    Push(c, 0x0u);  // 000A6E5F push 0x00
    Push(c, c.ecx);  // 000A6E61 push ecx
    Push(c, c.edx);  // 000A6E62 push edx
    CallAt(c, 0x0009D5B0, 0x000A6E68);  // 000A6E63 call 0x0009D5B0
    c.eax = R32(0x90259Cu);  // 000A6E68 mov eax, [0x0090259C]
    c.eax = c.eax + 0x190u;  // 000A6E6D add eax, 0x190
    c.ecx = c.eax;  // 000A6E72 mov ecx, eax
    c.edx = R32(c.ecx);  // 000A6E74 mov edx, [ecx]
    W32(c.esp + 0x50u, c.edx);  // 000A6E76 mov [esp+0x50], edx
    c.edx = R32(c.ecx + 0x4u);  // 000A6E7A mov edx, [ecx+0x04]
    W32(c.esp + 0x54u, c.edx);  // 000A6E7D mov [esp+0x54], edx
    c.edx = R32(c.ecx + 0x8u);  // 000A6E81 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000A6E84 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x58u, c.edx);  // 000A6E87 mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.ecx);  // 000A6E8B mov [esp+0x5C], ecx
    c.edx = c.eax + 0x10u;  // 000A6E8F lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 000A6E92 mov ecx, [edx]
    W32(c.esp + 0x30u, c.ecx);  // 000A6E94 mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000A6E98 mov ecx, [edx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A6E9B movaps xmm2, [esp+0x50]
    W32(c.esp + 0x34u, c.ecx);  // 000A6EA0 mov [esp+0x34], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000A6EA4 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000A6EA7 mov edx, [edx+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 000A6EAA mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 000A6EAE mov [esp+0x3C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000A6EB2 movaps xmm4, [esp+0x30]
    c.ecx = c.eax + 0x20u;  // 000A6EB7 lea ecx, [eax+0x20]
    c.edx = R32(c.ecx);  // 000A6EBA mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 000A6EBC mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 000A6EC0 mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 000A6EC3 mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 000A6EC7 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000A6ECA mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 000A6ECD mov [esp+0x28], edx
    c.esp = c.esp + 0x10u;  // 000A6ED1 add esp, 0x10
    c.eax = c.eax + 0x30u;  // 000A6ED4 add eax, 0x30
    c.edx = R32(c.eax);  // 000A6ED7 mov edx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 000A6ED9 mov [esp+0x1C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000A6EDD mov ecx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000A6EE0 movaps xmm3, [esp+0x10]
    W32(c.esp + 0x50u, c.edx);  // 000A6EE5 mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x8u);  // 000A6EE9 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A6EEC mov eax, [eax+0x0C]
    W32(c.esp + 0x54u, c.ecx);  // 000A6EEF mov [esp+0x54], ecx
    W32(c.esp + 0x58u, c.edx);  // 000A6EF3 mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.eax);  // 000A6EF7 mov [esp+0x5C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000A6EFB movaps xmm5, [esp+0x50]
    c.xmm[0] = c.xmm[2];  // 000A6F00 movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 000A6F03 shufps xmm0, xmm4, 0x44
    { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 000A6F07 shufps xmm2, xmm4, 0xEE
    c.xmm[4] = c.xmm[0];  // 000A6F0B movaps xmm4, xmm0
    c.xmm[1] = c.xmm[3];  // 000A6F0E movaps xmm1, xmm3
    { X86Xmm a = c.xmm[1], b = c.xmm[5]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[1]; }  // 000A6F11 shufps xmm1, xmm5, 0x44
    { X86Xmm a = c.xmm[4], b = c.xmm[1]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[2]; }  // 000A6F15 shufps xmm4, xmm1, 0x88
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[4]; }  // 000A6F19 movaps [esp+0x10], xmm4
    c.ecx = R32(c.esp + 0x10u);  // 000A6F1E mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 000A6F22 mov edx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 000A6F26 mov eax, [esp+0x18]
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[3]; }  // 000A6F2A shufps xmm0, xmm1, 0xDD
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A6F2E movaps [esp+0x50], xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[5]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[3]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[3]; }  // 000A6F33 shufps xmm3, xmm5, 0xEE
    c.xmm[0] = c.xmm[2];  // 000A6F37 movaps xmm0, xmm2
    W32(c.esp + 0xA0u, c.ecx);  // 000A6F3A mov [esp+0xA0], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 000A6F41 mov ecx, [esp+0x1C]
    W32(c.esp + 0xA4u, c.edx);  // 000A6F45 mov [esp+0xA4], edx
    c.edx = R32(c.esp + 0x50u);  // 000A6F4C mov edx, [esp+0x50]
    { X86Xmm a = c.xmm[0], b = c.xmm[3]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[2]; }  // 000A6F50 shufps xmm0, xmm3, 0x88
    { X86Xmm a = c.xmm[2], b = c.xmm[3]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[3]; }  // 000A6F54 shufps xmm2, xmm3, 0xDD
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A6F58 movaps [esp+0x40], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000A6F5D movaps [esp+0x20], xmm2
    W32(c.esp + 0xA8u, c.eax);  // 000A6F62 mov [esp+0xA8], eax
    W32(c.esp + 0xACu, c.ecx);  // 000A6F69 mov [esp+0xAC], ecx
    W32(c.esp + 0xB0u, c.edx);  // 000A6F70 mov [esp+0xB0], edx
    c.ecx = R32(c.esp + 0x58u);  // 000A6F77 mov ecx, [esp+0x58]
    c.eax = R32(c.esp + 0x54u);  // 000A6F7B mov eax, [esp+0x54]
    c.edx = R32(c.esp + 0x5Cu);  // 000A6F7F mov edx, [esp+0x5C]
    W32(c.esp + 0xB8u, c.ecx);  // 000A6F83 mov [esp+0xB8], ecx
    c.ecx = R32(c.esp + 0x44u);  // 000A6F8A mov ecx, [esp+0x44]
    W32(c.esp + 0xB4u, c.eax);  // 000A6F8E mov [esp+0xB4], eax
    c.eax = R32(c.esp + 0x40u);  // 000A6F95 mov eax, [esp+0x40]
    W32(c.esp + 0xBCu, c.edx);  // 000A6F99 mov [esp+0xBC], edx
    c.edx = R32(c.esp + 0x48u);  // 000A6FA0 mov edx, [esp+0x48]
    W32(c.esp + 0xC4u, c.ecx);  // 000A6FA4 mov [esp+0xC4], ecx
    c.ecx = R32(c.esp + 0x20u);  // 000A6FAB mov ecx, [esp+0x20]
    W32(c.esp + 0xC0u, c.eax);  // 000A6FAF mov [esp+0xC0], eax
    c.eax = R32(c.esp + 0x4Cu);  // 000A6FB6 mov eax, [esp+0x4C]
    W32(c.esp + 0xC8u, c.edx);  // 000A6FBA mov [esp+0xC8], edx
    c.edx = R32(c.esp + 0x24u);  // 000A6FC1 mov edx, [esp+0x24]
    W32(c.esp + 0xD0u, c.ecx);  // 000A6FC5 mov [esp+0xD0], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 000A6FCC mov ecx, [esp+0x2C]
    W32(c.esp + 0xCCu, c.eax);  // 000A6FD0 mov [esp+0xCC], eax
    c.eax = R32(c.esp + 0x28u);  // 000A6FD7 mov eax, [esp+0x28]
    W32(c.esp + 0xD4u, c.edx);  // 000A6FDB mov [esp+0xD4], edx
    W32(c.esp + 0xDCu, c.ecx);  // 000A6FE2 mov [esp+0xDC], ecx
    Push(c, 0x10u);  // 000A6FE9 push 0x10
    c.edx = c.esp + 0xA4u;  // 000A6FEB lea edx, [esp+0xA4]
    c.ecx = 0x6u;  // 000A6FF2 mov ecx, 0x06
    W32(c.esp + 0xDCu, c.eax);  // 000A6FF7 mov [esp+0xDC], eax
    CallAt(c, 0x003E7490, 0x000A7003);  // 000A6FFE call 0x003E7490
    Push(c, 0x909F8Cu);  // 000A7003 push 0x909F8C
    CallAt(c, 0x000760C0, 0x000A700D);  // 000A7008 call 0x000760C0
    Push(c, 0x909F94u);  // 000A700D push 0x909F94
    CallAt(c, 0x000760A0, 0x000A7017);  // 000A7012 call 0x000760A0
    c.ebx = R32(c.edi + 0x74u);  // 000A7017 mov ebx, [edi+0x74]
    c.edx = R32(c.edi + 0x78u);  // 000A701A mov edx, [edi+0x78]
    c.esp = c.esp + 0x8u;  // 000A701D add esp, 0x08
    ua = c.ebx;
    W32(c.esp + 0x88u, c.edx);  // 000A7022 mov [esp+0x88], edx
    if (ua == 0) goto loc_000A755C;  // 000A7029 jz 0x000A755C
    Push(c, c.ebx);  // 000A702F push ebx
    CallAt(c, 0x0009D200, 0x000A7035);  // 000A7030 call 0x0009D200
    c.esi = c.eax;  // 000A7035 mov esi, eax
    c.esp = c.esp + 0x4u;  // 000A7037 add esp, 0x04
    ua = c.esi;
    W32(c.esp + 0x70u, c.esi);  // 000A703C mov [esp+0x70], esi
    if (ua == 0) goto loc_000A755C;  // 000A7040 jz 0x000A755C
    c.eax = R32(c.edi + 0x80u);  // 000A7046 mov eax, [edi+0x80]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x2Cu)))));  // 000A704C movsx ecx, word ptr [eax+0x2C]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x28u)))));  // 000A7050 movsx edx, word ptr [eax+0x28]
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 000A7054 cvtsi2ss xmm0, ecx
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x2Au)))));  // 000A7058 movsx ecx, word ptr [eax+0x2A]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 000A705C movss [esp+0x6C], xmm0
    { uint32_t ea = (uint32_t)(0x7C9DB0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A7062 movaps xmm2, [0x007C9DB0]
    c.xmm[4] = X86Xmm{};  // 000A7069 xorps xmm4, xmm4
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 000A706C cvtsi2ss xmm1, ecx
    W32(c.esp + 0x78u, c.ecx);  // 000A7070 mov [esp+0x78], ecx
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 000A7074 cvtsi2ss xmm0, edx
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x2Eu)))));  // 000A7078 movsx edx, word ptr [eax+0x2E]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000A707C divss xmm0, xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 000A7080 movss xmm1, dword ptr [0x0083EB20]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 000A7088 cvttss2si ecx, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 000A708C divss xmm1, xmm0
    W32(c.esp + 0x80u, c.ecx);  // 000A7090 mov [esp+0x80], ecx
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x32u)))));  // 000A7097 movsx ecx, word ptr [eax+0x32]
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 000A709B cvtsi2ss xmm0, edx
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x30u)))));  // 000A709F movsx edx, word ptr [eax+0x30]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x34u)))));  // 000A70A3 movsx eax, word ptr [eax+0x34]
    W32(c.esp + 0x84u, c.xmm[1].u[0]);  // 000A70A7 movss [esp+0x84], xmm1
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 000A70B0 cvtsi2ss xmm1, ecx
    c.ecx = R32(0x90259Cu);  // 000A70B4 mov ecx, [0x0090259C]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000A70BA divss xmm0, xmm1
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 000A70BE movss [esp+0x90], xmm0
    c.ecx = c.ecx + 0x260u;  // 000A70C7 add ecx, 0x260
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 000A70CD cvtsi2ss xmm0, edx
    c.edx = R32(c.ecx);  // 000A70D1 mov edx, [ecx]
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 000A70D3 cvtsi2ss xmm1, eax
    c.eax = R32(c.ecx + 0x4u);  // 000A70D7 mov eax, [ecx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000A70DA divss xmm0, xmm1
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 000A70DE movss [esp+0x98], xmm0
    { uint32_t ea = (uint32_t)(0x7C9DF0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A70E7 movaps xmm0, [0x007C9DF0]
    W32(c.esp + 0x20u, c.edx);  // 000A70EE mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x8u);  // 000A70F2 mov edx, [ecx+0x08]
    W32(c.esp + 0x24u, c.eax);  // 000A70F5 mov [esp+0x24], eax
    c.eax = R32(c.ecx + 0xCu);  // 000A70F9 mov eax, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 000A70FC mov [esp+0x28], edx
    { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 000A7100 shufps xmm2, xmm2, 0x00
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A7104 mulps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x110u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A7107 movaps [esp+0x110], xmm0
    W32(c.esp + 0x2Cu, c.eax);  // 000A710F mov [esp+0x2C], eax
    W32(c.esp + 0x28u, c.xmm[4].u[0]);  // 000A7113 movss [esp+0x28], xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A7119 movaps xmm1, [esp+0x20]
    c.xmm[0] = c.xmm[1];  // 000A711E movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A7121 mulps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 000A7124 movaps xmm3, xmm0
    c.xmm[5] = c.xmm[0];  // 000A7127 movaps xmm5, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000A712A shufps xmm3, xmm0, 0xAA
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 000A712E shufps xmm5, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 000A7132 addss xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000A7136 addss xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A713A movaps [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83F02Cu));  // 000A713F movss xmm0, dword ptr [0x0083F02C]
    if (c.xmm[0].f[0] > F(c.esp + 0x30u)) {  // 000A714C jbe 0x000A7158
        { uint32_t ea = (uint32_t)(0x7C9DD0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A714E movaps xmm1, [0x007C9DD0]
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A7155 mulps xmm1, xmm2
    }
    c.xmm[0] = c.xmm[1];  // 000A7158 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A715B mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000A715E movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000A7161 shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 000A7165 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000A7168 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000A716C addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A7170 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A7174 movaps [esp+0x30], xmm0
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 000A7179 movss xmm2, dword ptr [esp+0x30]
    fa = c.xmm[2].f[0]; fb = c.xmm[4].f[0];
    { uint32_t ea = (uint32_t)(0x7C9D20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A7182 movaps xmm2, [0x007C9D20]
    SetHigh8(c.eax, LahfOf(fa, fb));  // 000A7189 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A718D jnp 0x000A71D9
        { uint32_t ea = (uint32_t)(0x7C9D70u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000A718F movaps xmm5, [0x007C9D70]
        c.xmm[3] = c.xmm[2];  // 000A7196 movaps xmm3, xmm2
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = ~a & b; } }  // 000A7199 andnps xmm3, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 000A719C movaps [esp+0x30], xmm3
        { float a = c.xmm[0].f[0], b = c.xmm[3].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 000A71A1 rsqrtss xmm0, xmm3
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 000A71A5 movss [esp+0x30], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A71AB movaps xmm0, [esp+0x30]
        c.xmm[6] = c.xmm[0];  // 000A71B0 movaps xmm6, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[0].f[0];  // 000A71B3 mulss xmm6, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[3].f[0];  // 000A71B7 mulss xmm6, xmm3
        { uint32_t ea = (uint32_t)(0x7C9D60u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000A71BB movaps xmm3, [0x007C9D60]
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[6].f[0];  // 000A71C2 subss xmm3, xmm6
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 000A71C6 mulss xmm3, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[5].f[0];  // 000A71CA mulss xmm3, xmm5
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 000A71CE movaps [esp+0x30], xmm3
        c.eax = c.esp + 0x30u;  // 000A71D3 lea eax, [esp+0x30]
        goto loc_000A71DE;  // 000A71D7 jmp 0x000A71DE
    }
    c.eax = 0x7C9DA0u;  // 000A71D9 mov eax, 0x7C9DA0
loc_000A71DE:
    c.ecx = R32(c.eax);  // 000A71DE mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000A71E0 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 000A71E3 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000A71E7 mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 000A71EA mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 000A71EE mov edx, [eax+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 000A71F1 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 000A71F5 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A71F9 movaps xmm0, [esp+0x10]
    c.xmm[3] = c.xmm[0];  // 000A71FE movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 000A7201 shufps xmm3, xmm0, 0x00
    LoadSS(c, 0, R32(0x909984u));  // 000A7205 movss xmm0, dword ptr [0x00909984]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A720D mulps xmm1, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = a ^ b; } }  // 000A7210 xorps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A7213 movaps [esp+0x20], xmm1
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 000A7218 movss xmm1, dword ptr [esp+0x24]
    c.eax = R32(c.esp + 0x20u);  // 000A721E mov eax, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000A7222 movaps [esp+0x30], xmm2
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 000A7227 movss xmm2, dword ptr [esp+0x30]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 000A722D movss [esp+0x1C], xmm1
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 000A7233 movss [esp+0x10], xmm1
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 000A7239 movss [esp+0x18], xmm4
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 000A723F movss [esp+0x14], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A7245 movaps xmm1, [esp+0x10]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000A724A shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A724E mulps xmm1, xmm0
    Push(c, c.eax);  // 000A7251 push eax
    { uint32_t ea = (uint32_t)(c.esp + 0xF4u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A7252 movaps [esp+0xF4], xmm1
    CallAt(c, 0x000A7570, 0x000A725F);  // 000A725A call 0x000A7570
    FstpF(c, c.esp + 0x10u);  // 000A725F fstp [esp+0x10]
    c.xmm[1] = X86Xmm{};  // 000A7263 xorps xmm1, xmm1
    c.esp = c.esp + 0x4u;  // 000A7266 add esp, 0x04
    if (c.xmm[1].f[0] > F(c.esp + 0x24u)) {  // 000A726E jbe 0x000A7280
        LoadSS(c, 0, R32(0x83EDACu));  // 000A7270 movss xmm0, dword ptr [0x0083EDAC]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xCu);  // 000A7278 subss xmm0, [esp+0x0C]
        goto loc_000A7286;  // 000A727E jmp 0x000A7286
    }
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000A7280 movss xmm0, dword ptr [esp+0x0C]
loc_000A7286:
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83F118u);  // 000A7286 mulss xmm0, [0x0083F118]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x909984u);  // 000A728E mulss xmm0, [0x00909984]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 1, R32(0x83EB20u));  // 000A7299 movss xmm1, dword ptr [0x0083EB20]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000A72A1 movss [esp+0x0C], xmm0
    if (fa > fb) {  // 000A72A7 jbe 0x000A72B3
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A72A9 addss xmm0, xmm1
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000A72AD movss [esp+0x0C], xmm0
    }
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) {  // 000A72B6 jb 0x000A72C2
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000A72B8 subss xmm0, xmm1
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000A72BC movss [esp+0x0C], xmm0
    }
    c.eax = R32(c.edi + 0x70u);  // 000A72C2 mov eax, [edi+0x70]
    LoadSS(c, 0, R32(0x83EB24u));  // 000A72C5 movss xmm0, dword ptr [0x0083EB24]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x6Cu);  // 000A72CD divss xmm0, [esp+0x6C]
    c.ecx = c.edi + 0x10u;  // 000A72D3 lea ecx, [edi+0x10]
    c.edi = c.edi + 0x60u;  // 000A72D6 add edi, 0x60
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 000A72D9 movss [esp+0x7C], xmm0
    W32(c.esp + 0x94u, c.ecx);  // 000A72DF mov [esp+0x94], ecx
    W32(c.esp + 0x8Cu, c.edi);  // 000A72E6 mov [esp+0x8C], edi
    c.esi = c.esi + 0x20u;  // 000A72ED add esi, 0x20
    W32(c.esp + 0x74u, c.ebx);  // 000A72F0 mov [esp+0x74], ebx
    goto loc_000A7300;  // 000A72F4 jmp 0x000A7300
loc_000A7300:
    c.ecx = R32(c.esp + 0x88u);  // 000A7300 mov ecx, [esp+0x88]
    c.edi = c.eax;  // 000A7307 mov edi, eax
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A7309 movups xmm0, [edi]
    c.eax = c.eax + c.ecx;  // 000A730C add eax, ecx
    c.edx = c.esp + 0xE0u;  // 000A730E lea edx, [esp+0xE0]
    W32(c.esp + 0x9Cu, c.eax);  // 000A7315 mov [esp+0x9C], eax
    c.eax = R32(c.esp + 0x94u);  // 000A731C mov eax, [esp+0x94]
    Push(c, c.edx);  // 000A7323 push edx
    Push(c, c.eax);  // 000A7324 push eax
    return Jump(c, 0x000A7325);  // 000A7324 runs on into 000A7325
loc_000A755C:
    c.edi = Pop(c);  // 000A755C pop edi
    c.esi = Pop(c);  // 000A755D pop esi
    c.ebx = Pop(c);  // 000A755E pop ebx
    c.esp = c.ebp;  // 000A755F mov esp, ebp
    c.ebp = Pop(c);  // 000A7561 pop ebp
    return Ret(c);  // 000A7562 ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(000A6E40) { FxOp1d5_Draw(ctx); }
