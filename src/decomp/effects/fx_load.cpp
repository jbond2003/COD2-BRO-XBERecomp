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

// a system definition's (ecx) emitter by its 32-byte key: the index of the first of its emitters (+0x58, 0x2c
// bytes each, count word +0x5e) whose first eight words match, else -1
uint32_t FxSystemDef_FindEmitterByHash(uint32_t definition, uint32_t key) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(16);  // ebx, ebp, esi, edi
    const int32_t count = at<int16_t>(definition, 0x5E);
    uint32_t entry = at<uint32_t>(definition, 0x58);
    for (int32_t i = 0; i < count; i++, entry += 0x2C) {
        uint32_t k = 0;
        while (k < 8 && at<uint32_t>(entry, k * 4) == at<uint32_t>(key, k * 4)) k++;
        ctx.ecx = k;
        ctx.edx = entry + k * 4;
        if (k == 8) return uint32_t(i);
    }
    return 0xFFFFFFFF;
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

// an effect's (ecx) matrix (+0, 16 values) copied from `matrix`; ecx 0
void FxEffect_SetMatrix(uint32_t effect, uint32_t matrix) {
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(effect, i) = at<uint32_t>(matrix, i);
    t_ctx->ecx = 0;
}

// an effect's (ecx) emitter table (+0x58) resized (0x96f00) and the most emitters any effect has (0x909b94) kept;
// eax what the resize leaves
uint32_t FxEffect_SetEmitterCount(uint32_t effect, uint32_t count) {
    StackDepth push_esi(4);
    const uint32_t r = CallRegs(0x00096F00, {{&X86Context::ecx, effect + 0x58}, {&X86Context::esi, count}}, {count});
    if (int32_t(count) > int32_t(title_global<uint32_t>(0x00909B94))) title_global<uint32_t>(0x00909B94) = count;
    return r;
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

// three words from `src` + 4 copied to `out`; eax and edx `out`, ecx the last word
void FxVec3_FromWords1(uint32_t out, uint32_t src) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    at<uint32_t>(out, 0) = at<uint32_t>(src, 4);
    at<uint32_t>(out, 4) = at<uint32_t>(src, 8);
    ctx.ecx = at<uint32_t>(src, 0xC);
    at<uint32_t>(out, 8) = ctx.ecx;
    ctx.eax = ctx.edx = out;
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

// a vector op (ecx) given its table and a vector (three lanes to +0x10, the 16 bytes copied through the stack below
// esp first) and a float (+0x1c); eax the op, ecx the vector, edx the copy, xmm0 the float
void FxVectorOp_Init(uint32_t op, uint32_t vec, uint32_t value, uint32_t table) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    at<uint32_t>(op, 0) = table;
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(entry - 0x10 + i, at<uint32_t>(vec, i));
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(op, 0x10 + i) = kernel::R32(entry - 0x10 + i);
    ctx.xmm[0].u[0] = value;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<uint32_t>(op, 0x1C) = value;
    ctx.eax = op;
    ctx.ecx = vec;
    ctx.edx = entry - 0x10;
}

// four lanes made from a source's +4, +8, +0xc and +4 again (through a 16-byte aligned local) into `out`; eax `out`,
// xmm0 the lanes, xmm1 the source's +8
void FxVec4_FromWords1(uint32_t out, uint32_t src) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u, L = A - 0x10;
    const uint32_t w1 = at<uint32_t>(src, 4), w2 = at<uint32_t>(src, 8), w3 = at<uint32_t>(src, 0xC);
    kernel::W32(L + 8, w3);
    kernel::W32(L + 0xC, w1);
    kernel::W32(L + 4, w2);
    kernel::W32(L + 0, w1);
    for (uint32_t i = 0; i < 4; i++) {
        ctx.xmm[0].u[i] = kernel::R32(L + i * 4);
        at<uint32_t>(out, i * 4) = ctx.xmm[0].u[i];
    }
    ctx.xmm[1].u[0] = w2;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    ctx.eax = out;
}

// a random number (seed 0x909f6c: 0x3039 - seed * 0x3e39b193, 31 bits) in [low, high), on the x87 stack: its top
// 23 bits as a float in [1, 2), less 1, times high - low, plus low; eax and ecx the float's bits
void FxRandom_Range(uint32_t low, uint32_t high) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t seed = (0x3039u - title_global<uint32_t>(0x00909F6C) * 0x3E39B193u) & 0x7FFFFFFFu;
    title_global<uint32_t>(0x00909F6C) = seed;
    const uint32_t bits = (seed >> 8) | 0x3F800000u;
    kernel::W32(entry - 4, bits);
    const double f = X87(double(std::bit_cast<float>(bits)) - double(g(0x0083EB20)));
    const double span = X87(double(std::bit_cast<float>(high)) - double(std::bit_cast<float>(low)));
    const double m = X87(f * span);
    x87_push(ctx, X87(m + double(std::bit_cast<float>(low))));
    ctx.eax = bits;
    ctx.ecx = bits;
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

// `count` random values (0x99290) into `out`, the i-th between the range's (ecx) +4 + i*4 and the next value; eax
// as the last one leaves it
void FxRange_SampleN(uint32_t range, uint32_t count, uint32_t out) {
    X86Context& ctx = *t_ctx;
    StackDepth push_ebx(4);
    if (int32_t(count) <= 0) return;
    StackDepth pushes(8);  // esi, edi
    uint32_t p = range + 4;
    for (uint32_t i = count; i != 0; i--, p += 4, out += 4) {
        const uint32_t low = at<uint32_t>(p, 0), high = at<uint32_t>(p, 4);
        ctx.eax = CallRegs(0x00099290, {{&X86Context::eax, high}, {&X86Context::ecx, low}, {&X86Context::ebx, i},
                                        {&X86Context::esi, p}, {&X86Context::edi, out}},
                           {low, high});
        at<float>(out, 0) = float(X87_ST(0));
        x87_pop(ctx);
    }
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

// a segment op (ecx, table 0x7c9390) from two points: the first (+0x10) and the second less the first (+0x20);
// eax the op, ecx the second point, edx the op +0x10, xmm0 the first, xmm1 the difference
void FxSegmentOp_Init(uint32_t op, uint32_t a, uint32_t b) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u;
    kernel::W32(A - 0xC, ctx.esi);
    kernel::W32(A - 0x10, ctx.edi);
    at<uint32_t>(op, 0) = 0x007C9390;
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(op, 0x10 + i) = at<uint32_t>(a, i);
    for (uint32_t i = 0; i < 4; i++) {
        ctx.xmm[0].u[i] = at<uint32_t>(a, i * 4);
        float d = at<float>(b, i * 4);
        d = d - ctx.xmm[0].f[i];
        ctx.xmm[1].f[i] = d;
        at<float>(op, 0x20 + i * 4) = d;
    }
    ctx.eax = op;
    ctx.ecx = b;
    ctx.edx = op + 0x10;
}

// an effect's (ecx) name (+0x6c, 0x40 bytes) copied from a string and the rest zeroed; a name of 0x40 bytes or more
// is cut off unterminated
void FxEffect_SetName(uint32_t effect, uint32_t name) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    uint32_t i = 0;
    if (name != 0 && at<uint8_t>(name, 0) != 0) {
        for (;;) {
            if (int32_t(i) >= 0x40) {
                ctx.eax = i;
                ctx.edx = name;
                return;
            }
            const uint8_t c = at<uint8_t>(name, i);
            at<uint8_t>(effect, 0x6C + i) = c;
            const uint8_t next = at<uint8_t>(name, i + 1);
            ctx.ecx = (ctx.ecx & ~0xFFu) | next;
            i++;
            if (next == 0) break;
        }
        if (int32_t(i) >= 0x40) {
            ctx.eax = i;
            ctx.edx = name;
            return;
        }
    }
    for (uint32_t k = i; k < 0x40; k++) at<uint8_t>(effect, 0x6C + k) = 0;
    ctx.eax = 0;
    ctx.ecx = 0;
    ctx.edx = 0x40 - i;
}

// a system's (ecx) bounds made empty: +0x60 the largest float (0x7c5000) in each lane, +0x70 its negation (0x7c52d0),
// through a 16-byte aligned local; its vertex format (+0x84) set up (0xa0840); eax the system
void FxSystem_InitBounds(uint32_t system) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, saved_ebp = ctx.ebp;
    kernel::W32(entry - 4, saved_ebp);
    const uint32_t A = (entry - 4) & ~15u, L = A - 0x10;
    kernel::W32(A - 0x20, ctx.esi);
    const uint32_t big = std::bit_cast<uint32_t>(g(0x007C5000));
    for (uint32_t i = 0; i < 4; i++) {
        kernel::W32(L + i * 4, big);
        ctx.xmm[0].u[i] = big;
        at<uint32_t>(system, 0x60 + i * 4) = big;
    }
    for (uint32_t i = 0; i < 4; i++) {
        ctx.xmm[1].u[i] = title_global<uint32_t>(0x007C52D0 + i * 4) ^ big;
        kernel::W32(L + i * 4, ctx.xmm[1].u[i]);
        at<uint32_t>(system, 0x70 + i * 4) = ctx.xmm[1].u[i];
    }
    ctx.ebp = entry - 4;
    ctx.esp = A - 0x20;
    CallRegs(0x000A0840, {{&X86Context::eax, system + 0x70}, {&X86Context::ecx, system + 0x84},
                          {&X86Context::edx, ctx.xmm[1].u[3]}, {&X86Context::esi, system}},
             {});
    ctx.esp = entry;
    ctx.ebp = saved_ebp;
    ctx.eax = system;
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

// an effect's (ecx) emitter entry (its table +0x58, 0x2c bytes each) set: eight words from `name`, then three
// values (+0x20, +0x24, +0x28); eax the table, ecx the last value, edx the one before
void FxEffect_SetEmitterEntry(uint32_t effect, uint32_t index, uint32_t name, uint32_t a, uint32_t b, uint32_t c) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // esi, edi
    const uint32_t off = index * 0x2C;
    const uint32_t e = at<uint32_t>(effect, 0x58) + off;
    for (uint32_t i = 0; i < 0x20; i += 4) at<uint32_t>(e, i) = at<uint32_t>(name, i);
    at<uint32_t>(at<uint32_t>(effect, 0x58) + off, 0x20) = a;
    at<uint32_t>(at<uint32_t>(effect, 0x58) + off, 0x24) = b;
    ctx.eax = at<uint32_t>(effect, 0x58);
    at<uint32_t>(ctx.eax + off, 0x28) = c;
    ctx.ecx = c;
    ctx.edx = b;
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

// a point on a line domain (ecx: start +0x10, direction +0x20): the start plus the direction times a random number
// (seed 0x909f6c: 0x3039 - seed * 0x3e39b193, 31 bits; its top 23 bits as a float in [1, 2), less 1), four lanes
// through 16-byte aligned locals, into `out` with its fourth value kept; eax `out`
void FxLineDomain_Generate(uint32_t domain, uint32_t out) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t L = ((entry - 4) & ~15u) - 0x20;
    const uint32_t seed = (0x3039u - title_global<uint32_t>(0x00909F6C) * 0x3E39B193u) & 0x7FFFFFFFu;
    title_global<uint32_t>(0x00909F6C) = seed;
    const uint32_t bits = (seed >> 8) | 0x3F800000u;
    kernel::W32(L + 0xC, bits);
    float f = std::bit_cast<float>(bits);
    f = f - g(0x0083EB20);
    for (uint32_t i = 0; i < 4; i++) {
        ctx.xmm[0].f[i] = f;
        kernel::W32(L + 0x10 + i * 4, at<uint32_t>(domain, 0x10 + i * 4));
    }
    X86Xmm sum;
    for (uint32_t i = 0; i < 4; i++) {
        float d = at<float>(domain, 0x20 + i * 4);
        d = d * f;
        float s = std::bit_cast<float>(kernel::R32(L + 0x10 + i * 4));
        s = s + d;
        sum.f[i] = s;
    }
    const uint32_t keep = at<uint32_t>(out, 0xC);
    for (uint32_t i = 0; i < 4; i++) at<float>(out, i * 4) = sum.f[i];
    at<uint32_t>(out, 0xC) = keep;
    ctx.xmm[0] = sum;
    ctx.xmm[1].u[0] = keep;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    ctx.eax = out;
    ctx.ecx = at<uint32_t>(domain, 0x1C);
    ctx.edx = at<uint32_t>(domain, 0x14);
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

// an effect's (ecx: stages +0x50, count word +0x56, 0x3c bytes each) stage sizes: each stage's vertex format (+0x18)
// collected as in FxEffectStage_CollectFormat, and the sum of each one's vertex size (+0x1c) times its count (+0)
// kept in +0x64; eax what the last add leaves
uint32_t FxEffect_ComputeStageSizes(uint32_t effect) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(16);  // ebx, ebp, esi, edi
    const uint32_t begin = at<uint32_t>(effect, 0x50);
    const uint32_t end = uint32_t(int32_t(at<int16_t>(effect, 0x56))) * 0x3C + begin;
    uint32_t total = 0, eax = ctx.eax;
    ctx.ecx = begin;
    for (uint32_t s = begin; s != end; s += 0x3C) {
        const uint32_t format = s + 0x18;
        const uint32_t list = at<uint32_t>(s, 0x14);
        if (list != 0)
            CallRegs(0x0009C9B0, {{&X86Context::eax, format}, {&X86Context::ecx, list}, {&X86Context::ebx, total},
                                  {&X86Context::ebp, effect}, {&X86Context::esi, s}, {&X86Context::edi, end}},
                     {format});
        eax = at<uint32_t>(s, 0x10);
        if (eax != 0)
            eax = CallRegs(0x000A0860, {{&X86Context::eax, eax}, {&X86Context::ecx, format}, {&X86Context::ebx, total},
                                        {&X86Context::ebp, effect}, {&X86Context::esi, s}, {&X86Context::edi, end}},
                           {at<uint32_t>(eax, 4)});
        eax = CallRegs(0x000A0860, {{&X86Context::eax, eax}, {&X86Context::ecx, format}, {&X86Context::ebx, total},
                                    {&X86Context::ebp, effect}, {&X86Context::esi, s}, {&X86Context::edi, end}},
                       {0x600});
        ctx.edx = at<uint32_t>(s, 0x1C) * at<uint32_t>(s, 0);
        total += ctx.edx;
    }
    at<uint32_t>(effect, 0x64) = total;
    return eax;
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

// an effect (ecx) set up: +0x40 the lanes of 0x7c50e0 (through locals) with 1 last, its stage and emitter arrays
// (+0x50, +0x58) and +0x64 cleared, +0x68 0x40, its matrix set up (0x1c140), its name set (0x96370) and +0xac to
// +0xc0 cleared; eax the effect
void FxEffect_Init(uint32_t effect, uint32_t name) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t L = entry - 0x10;
    StackDepth frame(0x18);  // the locals, esi, edi
    for (uint32_t i = 0; i < 4; i++) {
        ctx.xmm[0].u[i] = title_global<uint32_t>(0x007C50E0 + i * 4);
        kernel::W32(L + i * 4, ctx.xmm[0].u[i]);
    }
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(effect, 0x40 + i) = kernel::R32(L + i);
    at<float>(effect, 0x4C) = g(0x0083EB20);
    ctx.xmm[0].f[0] = g(0x0083EB20);
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<uint32_t>(effect, 0x50) = 0;
    at<uint16_t>(effect, 0x54) = 0;
    at<uint16_t>(effect, 0x56) = 0;
    at<uint32_t>(effect, 0x58) = 0;
    at<uint16_t>(effect, 0x5C) = 0;
    at<uint16_t>(effect, 0x5E) = 0;
    at<uint32_t>(effect, 0x64) = 0;
    at<uint32_t>(effect, 0x68) = 0x40;
    CallRegs(0x0001C140, {{&X86Context::eax, L}, {&X86Context::esi, effect}, {&X86Context::edi, 0}}, {effect});
    CallRegs(0x00096370, {{&X86Context::ecx, effect}, {&X86Context::esi, effect}, {&X86Context::edi, 0}}, {name});
    for (uint32_t i = 0; i < 0x18; i += 4) at<uint32_t>(effect, 0xAC + i) = 0;
    ctx.eax = effect;
}

// a 0x31 op (0x14 bytes of the allocator, its table +4, aligned 16) made from a source record (the argument points to
// its address): the record's words gathered in a local block as the game's code leaves it (+0 the record's +0x14,
// +4 its +4, ...) and the op set up from it (0x9ccd0); 0 when out of memory
uint32_t FxRenderer_NewOp31(uint32_t source_ref) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t L = entry - 0x18;
    const uint32_t src = at<uint32_t>(source_ref, 0);
    kernel::W32(L + 0, at<uint32_t>(src, 0x14));
    kernel::W32(L + 4, at<uint32_t>(src, 4));
    kernel::W32(L + 8, at<uint32_t>(src, 0x10));
    kernel::W32(L + 0x10, at<uint32_t>(src, 0x18));
    kernel::W32(L + 0x14, at<uint32_t>(src, 0x1C));
    kernel::W32(entry - 0x1C, ctx.edi);
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    uint32_t p;
    {
        StackDepth frame(0x1C);  // the locals, edi
        p = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4),
                     {{&X86Context::eax, at<uint32_t>(src, 0x14)}, {&X86Context::ecx, alloc},
                      {&X86Context::edx, at<uint32_t>(alloc, 0)}, {&X86Context::edi, at<uint32_t>(src, 8)}},
                     {0x14, 0x10});
    }
    if (p == 0) return 0;
    StackDepth locals(0x18);
    return CallRegs(0x0009CCD0, {{&X86Context::eax, p}, {&X86Context::ecx, p}}, {L});
}

// an op's (ecx) colour (four floats at `at`) from a packed colour: each byte as a float divided by 255 (0x83eb8c),
// through a 16-byte aligned local; ecx the colour's address, eax and edx its last two values' bits, xmm0 and xmm2
// 255 in each lane, xmm1 the colour
void FxOp_SetColor(uint32_t op, uint32_t color, uint32_t offset) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t L = ((entry - 4) & ~15u) - 0x10;
    for (uint32_t i = 0; i < 4; i++) kernel::W32(L + i * 4, std::bit_cast<uint32_t>(float(int32_t((color >> (i * 8)) & 0xFF))));
    const float k = g(0x0083EB8C);
    for (uint32_t i = 0; i < 4; i++) {
        float v = std::bit_cast<float>(kernel::R32(L + i * 4));
        v = v / k;
        ctx.xmm[1].f[i] = v;
        ctx.xmm[0].f[i] = k;
        ctx.xmm[2].f[i] = k;
        kernel::W32(L + i * 4, std::bit_cast<uint32_t>(v));
    }
    const uint32_t dst = op + offset;
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(dst, i) = kernel::R32(L + i);
    ctx.eax = kernel::R32(L + 8);
    ctx.edx = kernel::R32(L + 0xC);
    ctx.ecx = dst;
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

// whether a point lies inside a sphere domain (ecx: centre +0x10, radius +0x1c): the centre less the point (the point
// with its first value again as the fourth, both through 16-byte aligned locals) squared and summed against the
// radius squared; with `axis` 1 or 2, a point whose centre-to-point difference along y or z is above 0 is outside.
// edx the centre's third value, xmm0 to xmm2 as the code leaves them
uint32_t FxSphereDomain_WithinAxis(uint32_t domain, uint32_t point, int axis) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u, Lp = A - 0x20, Lc = A - 0x10;
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(Lc + i, at<uint32_t>(domain, 0x10 + i));
    kernel::W32(Lp + 8, at<uint32_t>(point, 8));
    kernel::W32(Lp + 0xC, at<uint32_t>(point, 0));
    kernel::W32(Lp + 4, at<uint32_t>(point, 4));
    kernel::W32(Lp + 0, at<uint32_t>(point, 0));
    ctx.edx = at<uint32_t>(domain, 0x18);
    X86Xmm d;
    for (uint32_t i = 0; i < 4; i++) {
        ctx.xmm[1].u[i] = kernel::R32(Lp + i * 4);
        float v = std::bit_cast<float>(kernel::R32(Lc + i * 4));
        v = v - ctx.xmm[1].f[i];
        d.f[i] = v;
    }
    if (axis != 0) {
        for (uint32_t i = 0; i < 4; i++) kernel::W32(Lc + i * 4, d.u[i]);
        ctx.xmm[1].f[0] = d.f[axis];
        ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
        if (d.f[axis] > g(0x0083EAFC)) {
            ctx.xmm[0] = d;
            return 0;
        }
    }
    for (uint32_t i = 0; i < 4; i++) {
        float v = d.f[i];
        v = v * v;
        d.f[i] = v;
    }
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[2].f[i] = d.f[1];
    float s = d.f[0];
    s = s + d.f[1];
    s = s + d.f[2];
    d.f[0] = s;
    for (uint32_t i = 0; i < 4; i++) kernel::W32(Lc + i * 4, d.u[i]);
    const float r = at<float>(domain, 0x1C);
    float r2 = r;
    r2 = r2 * r;
    ctx.xmm[0].f[0] = r;
    ctx.xmm[1].f[0] = r2;
    for (uint32_t i = 1; i < 4; i++) ctx.xmm[0].u[i] = ctx.xmm[1].u[i] = 0;
    return r2 > s ? 1 : 0;
}

// an emitter table of `count` entries (0x2c bytes each) from the allocator (its table +4, the allocator's flag
// 0x909948 off around it), each entry cleared; 0 when out of memory, ecx and edx the end otherwise
uint32_t FxEmitterTable_New(uint32_t count) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(12);  // ebx, esi, edi
    const uint32_t size = count * 0x2C;
    const uint32_t flag = title_global<uint32_t>(0x00909948);
    title_global<uint32_t>(0x00909948) = 0;
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t p = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4), {{&X86Context::eax, at<uint32_t>(alloc, 0)},
                                                                         {&X86Context::ecx, alloc},
                                                                         {&X86Context::ebx, 0},
                                                                         {&X86Context::esi, size},
                                                                         {&X86Context::edi, flag}},
                                {size, 4});
    title_global<uint32_t>(0x00909948) = flag;
    if (p == 0) return 0;
    const uint32_t end = size + p;
    uint32_t e = p;
    for (; e != end; e += 0x2C)
        if (e != 0)
            for (uint32_t i = 0; i < 0x2C; i += 4) at<uint32_t>(e, i) = 0;
    ctx.ecx = e;
    ctx.edx = end;
    return p;
}

// a stage table of `count` stages (0x3c bytes each) from the allocator (its table +4, the allocator's flag 0x909948
// off around it), each stage set up: +0 0xa, +4 0x83eb34, +8 the largest float (0x7c5000), +0xc 1, +0x10 and +0x14
// 0, its vertex format (+0x18) set up (0xa0840); eax the table or 0
uint32_t FxStageTable_New(uint32_t count) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(16);  // ebx, ebp, esi, edi
    const uint32_t size = count * 0x3C;
    const uint32_t flag = title_global<uint32_t>(0x00909948);
    title_global<uint32_t>(0x00909948) = 0;
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t p = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4), {{&X86Context::eax, at<uint32_t>(alloc, 0)},
                                                                         {&X86Context::ecx, alloc},
                                                                         {&X86Context::ebp, 0},
                                                                         {&X86Context::esi, size},
                                                                         {&X86Context::edi, flag}},
                                {size, 4});
    title_global<uint32_t>(0x00909948) = flag;
    if (p == 0) return 0;
    const uint32_t end = size + p;
    for (uint32_t e = p; e != end; e += 0x3C) {
        ctx.edx = e + 0x3C;
        if (e == 0) continue;
        at<float>(e, 4) = g(0x0083EB34);
        ctx.xmm[0].f[0] = g(0x007C5000);
        ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
        at<uint32_t>(e, 0) = 0xA;
        at<float>(e, 8) = ctx.xmm[0].f[0];
        at<uint32_t>(e, 0xC) = 1;
        at<uint32_t>(e, 0x10) = 0;
        at<uint32_t>(e, 0x14) = 0;
        CallRegs(0x000A0840, {{&X86Context::ecx, e + 0x18}, {&X86Context::ebx, p}, {&X86Context::ebp, 0},
                              {&X86Context::esi, e + 8}, {&X86Context::edi, end}},
                 {});
    }
    ctx.edx = end;
    return p;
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

// an effect's (ecx: stages +0x50, count word +0x56) stage count set: when it shrinks (and there are stages), every
// stage's renderer (+0x10: its destructor, table +0, with 0) and action list (+0x14: 0x9ca90) destroyed and given
// back to the allocator (its table +8); the array resized (0x96df0), the most stages any effect has (0x909b90) kept,
// and the stage sizes worked out again (0x96630); eax what that leaves
uint32_t FxEffect_SetStageCount(uint32_t effect, uint32_t count) {
    StackDepth pushes(8);  // ebx, esi
    const int32_t n = int32_t(at<int16_t>(effect, 0x56));
    if (int32_t(count) < n && n > 0) {
        StackDepth pushes2(8);  // ebp, edi
        uint32_t off = 0;
        for (int32_t left = n; left != 0; left--, off += 0x3C) {
            const uint32_t stage = at<uint32_t>(effect, 0x50) + off;
            const uint32_t renderer = at<uint32_t>(stage, 0x10);
            if (renderer != 0) {
                const uint32_t table = at<uint32_t>(renderer, 0);
                CallRegs(at<uint32_t>(table, 0), {{&X86Context::eax, table}, {&X86Context::ecx, renderer},
                                                  {&X86Context::ebx, effect}, {&X86Context::ebp, uint32_t(left)},
                                                  {&X86Context::esi, stage}, {&X86Context::edi, off}},
                         {0});
                const uint32_t alloc = title_global<uint32_t>(0x008BB760);
                CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8),
                         {{&X86Context::eax, at<uint32_t>(stage, 0x10)}, {&X86Context::ecx, alloc},
                          {&X86Context::edx, at<uint32_t>(alloc, 0)}, {&X86Context::ebx, effect},
                          {&X86Context::ebp, uint32_t(left)}, {&X86Context::esi, stage}, {&X86Context::edi, off}},
                         {at<uint32_t>(stage, 0x10)});
            }
            const uint32_t list = at<uint32_t>(stage, 0x14);
            if (list != 0) {
                CallRegs(0x0009CA90, {{&X86Context::ecx, list}, {&X86Context::ebx, effect},
                                      {&X86Context::ebp, uint32_t(left)}, {&X86Context::esi, stage},
                                      {&X86Context::edi, off}},
                         {});
                const uint32_t alloc = title_global<uint32_t>(0x008BB760);
                CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8),
                         {{&X86Context::eax, at<uint32_t>(stage, 0x14)}, {&X86Context::ecx, alloc},
                          {&X86Context::edx, at<uint32_t>(alloc, 0)}, {&X86Context::ebx, effect},
                          {&X86Context::ebp, uint32_t(left)}, {&X86Context::esi, stage}, {&X86Context::edi, off}},
                         {at<uint32_t>(stage, 0x14)});
            }
        }
    }
    CallRegs(0x00096DF0, {{&X86Context::ecx, effect + 0x50}, {&X86Context::ebx, effect}, {&X86Context::esi, count}},
             {count});
    if (int32_t(count) > int32_t(title_global<uint32_t>(0x00909B90))) title_global<uint32_t>(0x00909B90) = count;
    return CallRegs(0x00096630, {{&X86Context::ecx, effect}, {&X86Context::ebx, effect}, {&X86Context::esi, count}}, {});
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

// a vector turned by a matrix's three rows (through 16-byte aligned locals): row 0 times x plus row 1 times y plus
// row 2 times z, its fourth lane replaced by the first of 0x7c6c70, into `out`; eax `out`, ecx and edx the third
// row's last two values
void FxMatrix_RotateVector(uint32_t out, uint32_t m, uint32_t v) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t L = ((entry - 4) & ~15u) - 0x30;
    for (uint32_t i = 0; i < 0x30; i += 4) kernel::W32(L + i, at<uint32_t>(m, i));
    X86Xmm r, y;
    const float vx = at<float>(v, 0), vy = at<float>(v, 4), vz = at<float>(v, 8);
    for (uint32_t i = 0; i < 4; i++) {
        float a = std::bit_cast<float>(kernel::R32(L + i * 4));
        a = a * vx;
        float b = std::bit_cast<float>(kernel::R32(L + 0x10 + i * 4));
        b = b * vy;
        float c = std::bit_cast<float>(kernel::R32(L + 0x20 + i * 4));
        c = c * vz;
        y.f[i] = b;
        a = a + b;
        a = a + c;
        r.f[i] = a;
    }
    const uint32_t c0 = title_global<uint32_t>(0x007C6C70);
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[1].u[i] = title_global<uint32_t>(0x007C6C70 + i * 4);
    ctx.xmm[2].u[0] = r.u[2];
    ctx.xmm[2].u[1] = r.u[2];
    ctx.xmm[2].u[2] = c0;
    ctx.xmm[2].u[3] = c0;
    ctx.xmm[3] = y;
    r.u[3] = c0;
    ctx.xmm[0] = r;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, i * 4) = r.u[i];
    ctx.eax = out;
    ctx.ecx = at<uint32_t>(m, 0x28);
    ctx.edx = at<uint32_t>(m, 0x2C);
}

// a stage of an effect (ecx: stages +0x50, 0x3c bytes each) set: its count (+0), two floats (+4, +8), flag 2 of +0xc
// from `flag`, its renderer (+0x10) and action list (+0x14), the old ones destroyed (the renderer's table +0 with 0,
// 0x9ca90) and given back to the allocator (its table +8); the stage sizes worked out again (0x96630)
uint32_t FxEffect_SetStage(uint32_t effect, uint32_t index, uint32_t count, uint32_t a, uint32_t b, uint32_t renderer,
                           uint32_t list, uint32_t flag) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // esi, edi
    const uint32_t off = index * 0x3C;
    at<uint32_t>(at<uint32_t>(effect, 0x50) + off, 0) = count;
    at<uint32_t>(at<uint32_t>(effect, 0x50) + off, 4) = a;
    ctx.xmm[0].u[0] = b;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<uint32_t>(at<uint32_t>(effect, 0x50) + off, 8) = b;
    const uint32_t s = at<uint32_t>(effect, 0x50) + off;
    at<uint32_t>(s, 0xC) = (flag != 0 ? 2u : 0u) | (at<uint32_t>(s, 0xC) & ~2u);
    const uint32_t old = at<uint32_t>(at<uint32_t>(effect, 0x50) + off, 0x10);
    if (old != 0) {
        const uint32_t table = at<uint32_t>(old, 0);
        CallRegs(at<uint32_t>(table, 0), {{&X86Context::ecx, old}, {&X86Context::edx, table}, {&X86Context::esi, off},
                                          {&X86Context::edi, effect}},
                 {0});
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        const uint32_t r = at<uint32_t>(at<uint32_t>(effect, 0x50) + off, 0x10);
        CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8), {{&X86Context::eax, at<uint32_t>(alloc, 0)},
                                                          {&X86Context::ecx, alloc}, {&X86Context::edx, r},
                                                          {&X86Context::esi, off}, {&X86Context::edi, effect}},
                 {r});
    }
    at<uint32_t>(at<uint32_t>(effect, 0x50) + off, 0x10) = renderer;
    const uint32_t stages = at<uint32_t>(effect, 0x50);
    if (at<uint32_t>(stages + off, 0x14) != 0) {
        CallRegs(0x0009CA90, {{&X86Context::eax, stages}, {&X86Context::ecx, at<uint32_t>(stages + off, 0x14)},
                              {&X86Context::edx, stages}, {&X86Context::esi, off}, {&X86Context::edi, effect}},
                 {});
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        const uint32_t l = at<uint32_t>(at<uint32_t>(effect, 0x50) + off, 0x14);
        CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8), {{&X86Context::eax, l}, {&X86Context::ecx, alloc},
                                                          {&X86Context::edx, at<uint32_t>(alloc, 0)},
                                                          {&X86Context::esi, off}, {&X86Context::edi, effect}},
                 {l});
    }
    at<uint32_t>(at<uint32_t>(effect, 0x50) + off, 0x14) = list;
    return CallRegs(0x00096630, {{&X86Context::ecx, effect}, {&X86Context::esi, off}, {&X86Context::edi, effect}}, {});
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

// whether an effect definition's (ecx) stages can be reused for another's (`other`): each of its stages' sizes
// (+0x1c times +0, its stages +0x50 of 0x3c bytes, count word +0x56) put in a stack array (the stack probe 0x1f0fb0),
// and each stage of `other` given the smallest unused one not below its own size (below 0x40000000; the frame's
// argument slot holds the smallest so far), that one then marked used (-1). 1 when every stage found one, or when
// `other` is the definition itself
uint32_t FxEffectDef_CanReuseStages(uint32_t def, uint32_t other) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    if (other == def) return 1;
    const uint32_t size = (uint32_t(int32_t(at<int16_t>(def, 0x56))) * 4 + 3) & ~3u;
    const uint32_t below = entry - 0x18;  // ebp, 8 of locals, ebx, esi, edi
    kernel::W32(below - 4, 0x00096708);
    const uint32_t buf = below - size;
    if (size != 0) kernel::W32(buf - 4, 0x00096708);
    const uint32_t frame = entry - 4;
    {
        const uint32_t base = at<uint32_t>(def, 0x50);
        const uint32_t end = uint32_t(int32_t(at<int16_t>(def, 0x56))) * 0x3C + base;
        kernel::W32(frame - 8, buf);
        uint32_t d = buf;
        for (uint32_t s = base; s != end; s += 0x3C, d += 4) kernel::W32(d, at<uint32_t>(s, 0x1C) * at<uint32_t>(s, 0));
    }
    const int32_t n = int32_t(at<int16_t>(def, 0x56));
    const uint32_t base = at<uint32_t>(other, 0x50);
    const uint32_t end = uint32_t(int32_t(at<int16_t>(other, 0x56))) * 0x3C + base;
    kernel::W32(frame - 4, uint32_t(n));
    for (uint32_t s = base; s != end; s += 0x3C) {
        const int32_t need = int32_t(at<uint32_t>(s, 0x1C) * at<uint32_t>(s, 0));
        int32_t best = -1;
        kernel::W32(frame + 8, 0x40000000);
        if (n <= 0) return 0;
        for (int32_t i = 0; i < n; i++) {
            const int32_t v = int32_t(kernel::R32(buf + uint32_t(i) * 4));
            if (v < need || v >= int32_t(kernel::R32(frame + 8))) continue;
            kernel::W32(frame + 8, uint32_t(v));
            best = i;
        }
        if (best < 0) return 0;
        kernel::W32(buf + uint32_t(best) * 4, 0xFFFFFFFF);
    }
    return 1;
}

// a stage array (ecx: data +0 of 0x3c-byte stages, capacity word +4, count word +6) given `count` stages: within its
// capacity, the new stages set up as FxStageTable_New does; above it, a new table (0x96cd0) with the old stages
// copied in, the old data given back with the allocator's flag (0x909948) off around it, and the capacity set too.
// 1, or 0 when out of memory
uint32_t FxStageArray_Resize(uint32_t array, uint32_t count) {
    StackDepth pushes(16);  // ebx, ebp, esi, edi
    if (int32_t(count) <= int32_t(at<int16_t>(array, 4))) {
        const int32_t old = int32_t(at<int16_t>(array, 6));
        if (int32_t(count) > old) {
            const uint32_t data = at<uint32_t>(array, 0);
            const uint32_t end = count * 0x3C + data;
            for (uint32_t e = uint32_t(old) * 0x3C + data; e != end; e += 0x3C) {
                if (e == 0) continue;
                at<float>(e, 4) = g(0x0083EB34);
                t_ctx->xmm[0].f[0] = g(0x007C5000);
                t_ctx->xmm[0].u[1] = t_ctx->xmm[0].u[2] = t_ctx->xmm[0].u[3] = 0;
                at<uint32_t>(e, 0) = 0xA;
                at<float>(e, 8) = t_ctx->xmm[0].f[0];
                at<uint32_t>(e, 0xC) = 1;
                at<uint32_t>(e, 0x10) = 0;
                at<uint32_t>(e, 0x14) = 0;
                CallRegs(0x000A0840, {{&X86Context::eax, 0}, {&X86Context::ecx, e + 0x18}, {&X86Context::ebx, array},
                                      {&X86Context::ebp, 1}, {&X86Context::esi, e}, {&X86Context::edi, end}},
                         {});
            }
        }
        at<uint16_t>(array, 6) = uint16_t(count);
        return 1;
    }
    const uint32_t table = CallRegs(0x00096CD0, {{&X86Context::eax, uint32_t(int32_t(at<int16_t>(array, 4)))},
                                                 {&X86Context::ecx, array}, {&X86Context::ebx, array},
                                                 {&X86Context::edi, count}},
                                    {count});
    if (table == 0) return 0;
    for (int32_t i = 0; i < int32_t(at<int16_t>(array, 6)); i++)
        for (uint32_t k = 0; k < 0x3C; k += 4)
            at<uint32_t>(table + uint32_t(i) * 0x3C, k) = at<uint32_t>(at<uint32_t>(array, 0) + uint32_t(i) * 0x3C, k);
    if (at<uint32_t>(array, 0) != 0) {
        const uint32_t flag = title_global<uint32_t>(0x00909948);
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        title_global<uint32_t>(0x00909948) = 0;
        CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8), {{&X86Context::eax, at<uint32_t>(array, 0)},
                                                          {&X86Context::ecx, alloc},
                                                          {&X86Context::edx, at<uint32_t>(alloc, 0)},
                                                          {&X86Context::ebx, array}, {&X86Context::ebp, table},
                                                          {&X86Context::esi, flag}, {&X86Context::edi, count}},
                 {at<uint32_t>(array, 0)});
        title_global<uint32_t>(0x00909948) = flag;
        at<uint32_t>(array, 0) = 0;
        at<uint16_t>(array, 4) = 0;
        at<uint16_t>(array, 6) = 0;
    }
    at<uint16_t>(array, 6) = uint16_t(count);
    at<uint16_t>(array, 4) = uint16_t(count);
    at<uint32_t>(array, 0) = table;
    return 1;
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

// a point on a sphere domain's surface (ecx: centre +0x10, radius +0x1c): three random numbers (seed 0x909f6c as
// FxLineDomain_Generate) each times 0x83eba8 less 1, through 16-byte aligned locals, made unit length by rsqrtss and
// one Newton step (0x7c90c0, 0x7c9100, 0x7c9110; 0x7c9140 when the length squared is 0), times the radius, the centre
// added; into `out` with its fourth value kept. eax `out`, xmm0 the point
void FxSphereSurfaceDomain_Generate(uint32_t domain, uint32_t out) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u, V = A - 0x20, T = A - 0x10, B = A - 0x24;
    const float one = g(0x0083EB20), scale = g(0x0083EBA8);
    uint32_t seed = title_global<uint32_t>(0x00909F6C);
    for (uint32_t k = 0; k < 3; k++) {
        seed = (0x3039u - seed * 0x3E39B193u) & 0x7FFFFFFFu;
        if (k == 2) title_global<uint32_t>(0x00909F6C) = seed;
        const uint32_t b = (seed >> 8) | 0x3F800000u;
        kernel::W32(B, b);
        float v = std::bit_cast<float>(b);
        v = v - one;
        v = v * scale;
        v = v - one;
        kernel::W32(V + k * 4, std::bit_cast<uint32_t>(v));
    }
    const float r = at<float>(domain, 0x1C);
    const X86Xmm vec = PsLoad(V);
    X86Xmm sq = PsMul(vec, vec);
    X86Xmm x2 = PsSplat(sq, 2);
    X86Xmm x4 = PsSplat(sq, 1);
    float d = sq.f[0];
    d = d + x4.f[0];
    d = d + x2.f[0];
    sq.f[0] = d;
    for (uint32_t i = 0; i < 4; i++) kernel::W32(V + i * 4, sq.u[i]);
    uint32_t src = 0x007C9140;
    if (!(d == g(0x0083EAFC))) {
        x2 = PsAndn(PsLoad(0x007C90C0), sq);
        x4 = PsLoad(0x007C9110);
        for (uint32_t i = 0; i < 4; i++) kernel::W32(V + i * 4, x2.u[i]);
        float root = std::sqrt(x2.f[0]);
        float rs = 1.0f / root;
        kernel::W32(V, std::bit_cast<uint32_t>(rs));
        const X86Xmm x0 = PsLoad(V);
        X86Xmm x5 = x0;
        float e = x5.f[0];
        e = e * x0.f[0];
        e = e * x2.f[0];
        x5.f[0] = e;
        x2 = PsLoad(0x007C9100);
        float n = x2.f[0];
        n = n - e;
        n = n * x0.f[0];
        n = n * x4.f[0];
        x2.f[0] = n;
        for (uint32_t i = 0; i < 4; i++) kernel::W32(T + i * 4, x2.u[i]);
        ctx.xmm[5] = x5;
        src = T;
    }
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(V + i, kernel::R32(src + i));
    x2 = PsSplat(PsLoad(V), 0);
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(V + i, at<uint32_t>(domain, 0x10 + i));
    X86Xmm x1 = PsMul(vec, x2);
    x1 = PsMul(x1, PsSplat(SsScalar(std::bit_cast<uint32_t>(r)), 0));
    const X86Xmm p = PsAdd(PsLoad(V), x1);
    const uint32_t keep = at<uint32_t>(out, 0xC);
    for (uint32_t i = 0; i < 4; i++) kernel::W32(out + i * 4, p.u[i]);
    at<uint32_t>(out, 0xC) = keep;
    ctx.xmm[0] = p;
    ctx.xmm[1] = SsScalar(keep);
    ctx.xmm[2] = x2;
    ctx.xmm[3] = SsScalar(std::bit_cast<uint32_t>(r));
    ctx.xmm[4] = x4;
    ctx.eax = out;
    ctx.ecx = at<uint32_t>(domain, 0x18);
    ctx.edx = at<uint32_t>(domain, 0x1C);
}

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

// an emitter table (ecx: data +0 of 0x2c-byte entries, capacity word +4, count word +6) given `count` entries:
// within its capacity, the new entries cleared; above it, a new table (0x96d70) with the old entries copied in, the
// old data given back with the allocator's flag (0x909948) off around it, and the capacity set too. 1, or 0 when out
// of memory
uint32_t FxEmitterTable_Resize(uint32_t table, uint32_t count) {
    StackDepth pushes(16);  // ebx, ebp, esi, edi
    if (int32_t(count) <= int32_t(at<int16_t>(table, 4))) {
        const int32_t old = int32_t(at<int16_t>(table, 6));
        if (int32_t(count) > old) {
            const uint32_t data = at<uint32_t>(table, 0);
            const uint32_t end = count * 0x2C + data;
            for (uint32_t e = uint32_t(old) * 0x2C + data; e != end; e += 0x2C)
                if (e != 0)
                    for (uint32_t i = 0; i < 0x2C; i += 4) at<uint32_t>(e, i) = 0;
        }
        at<uint16_t>(table, 6) = uint16_t(count);
        return 1;
    }
    const uint32_t fresh = CallRegs(0x00096D70, {{&X86Context::eax, uint32_t(int32_t(at<int16_t>(table, 4)))},
                                                 {&X86Context::ecx, table}, {&X86Context::ebp, count},
                                                 {&X86Context::esi, table}},
                                    {count});
    if (fresh == 0) return 0;
    for (int32_t i = 0; i < int32_t(at<int16_t>(table, 6)); i++)
        for (uint32_t k = 0; k < 0x2C; k += 4)
            at<uint32_t>(fresh + uint32_t(i) * 0x2C, k) = at<uint32_t>(at<uint32_t>(table, 0) + uint32_t(i) * 0x2C, k);
    if (at<uint32_t>(table, 0) != 0) {
        const uint32_t flag = title_global<uint32_t>(0x00909948);
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        title_global<uint32_t>(0x00909948) = 0;
        CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8), {{&X86Context::eax, at<uint32_t>(table, 0)},
                                                          {&X86Context::ecx, alloc},
                                                          {&X86Context::edx, at<uint32_t>(alloc, 0)},
                                                          {&X86Context::ebx, fresh}, {&X86Context::ebp, count},
                                                          {&X86Context::esi, table}, {&X86Context::edi, flag}},
                 {at<uint32_t>(table, 0)});
        title_global<uint32_t>(0x00909948) = flag;
        at<uint32_t>(table, 0) = 0;
        at<uint16_t>(table, 4) = 0;
        at<uint16_t>(table, 6) = 0;
    }
    at<uint32_t>(table, 0) = fresh;
    at<uint16_t>(table, 6) = uint16_t(count);
    at<uint16_t>(table, 4) = uint16_t(count);
    return 1;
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

// the "Shmp" renderer (0x40 bytes of the allocator, aligned 16, set up by 0x9e1c0) from a parameter block
// (`params` +0: ten 16-byte rows): a description in locals (the rows' second values, then four 1s) filled by 0x991a0
// with the tenth row passed by value; the locals the compiler used for the copies keep the last row's values. eax
// the renderer, or 0
uint32_t FxRenderer_NewShrimp(uint32_t params) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t src = at<uint32_t>(params, 0);
    const uint32_t one = title_global<uint32_t>(0x0083EB20);
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(entry - 0x10 + i, one);
    StackDepth frame(0x4C);  // 0x44 of locals, esi, edi
    for (uint32_t i = 0; i < 0x24; i += 4) kernel::W32(entry - 0x34 + i, 0);
    for (uint32_t k = 0; k < 9; k++) {
        const uint32_t row = src + k * 0x10;
        kernel::W32(entry - 0x44, at<uint32_t>(row, 0));
        kernel::W32(entry - 0x34 + k * 4, at<uint32_t>(row, 4));
        if (k != 0) kernel::W32(entry - 0x3C, at<uint32_t>(row - 0x10, 8));
        kernel::W32(entry - 0x38, at<uint32_t>(row, 0xC));
    }
    const uint32_t last = src + 0x90;
    kernel::W32(entry - 0x3C, at<uint32_t>(src + 0x80, 8));
    CallRegs(0x000991A0, {{&X86Context::eax, at<uint32_t>(last, 0xC)}, {&X86Context::ecx, entry - 0x34},
                          {&X86Context::edx, at<uint32_t>(last, 8)}, {&X86Context::esi, 0},
                          {&X86Context::edi, at<uint32_t>(src + 0x80, 8)}},
             {at<uint32_t>(last, 0), at<uint32_t>(last, 4), at<uint32_t>(last, 8), at<uint32_t>(last, 0xC)});
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t r = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4), {{&X86Context::eax, at<uint32_t>(alloc, 0)},
                                                                         {&X86Context::ecx, alloc},
                                                                         {&X86Context::edx, at<uint32_t>(alloc, 0)},
                                                                         {&X86Context::esi, 0},
                                                                         {&X86Context::edi, at<uint32_t>(src + 0x80, 8)}},
                                {0x40, 0x10});
    if (r == 0) return 0;
    return CallRegs(0x0009E1C0, {{&X86Context::eax, r}, {&X86Context::ecx, r}, {&X86Context::esi, 0},
                                 {&X86Context::edi, at<uint32_t>(src + 0x80, 8)}},
                    {entry - 0x34});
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

// a renderer made from its four-character id (`id` +0, when given and not 0) or its name (`name`, compared byte by
// byte with each renderer's name, the terminator included, as repe cmpsb does), passing `params` on; 0 for an
// unknown one
uint32_t FX_CreateRenderer(uint32_t name, uint32_t id, uint32_t params) {
    StackDepth pushes(8);  // esi, edi
    auto make = [&](uint32_t fn) { return Call(fn, {params}); };
    if (id != 0) {
        const uint32_t four = at<uint32_t>(id, 0);
        switch (four) {
        case 0x52656374u: return make(0x0009A850);
        case 0x43526374u: return make(0x0009AB00);
        case 0x426C626Fu: return make(0x00099CE0);
        case 0x43426C62u: return make(0x0009A5A0);
        case 0x43555641u: return make(0x0009ADB0);
        case 0x55564152u: return make(0x00099F90);
        case 0x534D7368u: return make(0x000985D0);
        case 0x53686D70u: return make(0x00098650);
        case 0x55565265u: return make(0x0009B0A0);
        case 0x63555672u: return make(0x0009B390);
        case 0: break;
        default: return 0;
        }
    }
    auto same = [&](uint32_t text, uint32_t n) {
        for (uint32_t i = 0; i < n; i++)
            if (at<uint8_t>(name, i) != title_global<uint8_t>(text + i)) return false;
        return true;
    };
    if (same(0x007C5D24, 0x12)) return make(0x00099CE0);
    if (same(0x007C5D0C, 0x17)) return make(0x0009A5A0);
    if (same(0x007C5CF8, 0x12)) return make(0x0009A850);
    if (same(0x007C5CE0, 0x17)) return make(0x0009AB00);
    if (same(0x007C5CD4, 0x0C)) return make(0x00099F90);
    if (same(0x007C5CC0, 0x11)) return make(0x0009ADB0);
    if (same(0x007C5CA8, 0x15)) return make(0x0009B0A0);
    if (same(0x007C5C8C, 0x1A)) return make(0x0009B390);
    if (same(0x007C5C78, 0x13)) return make(0x000985D0);
    if (same(0x007C5C68, 0x0F)) return make(0x00098650);
    return 0;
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

// a domain made from its four-character id (`id` +0, when given and not 0) or its name (`name`, compared byte by byte
// with each domain's name, the terminator included, as repe cmpsb does) and a parameter block (`params` +0: values
// +4.. and +0x14.., a radius +0x24): points, lines, boxes, planes, cylinders, discs, circles, spheres, hemispheres,
// sphere surfaces and uniform ranges (0x7c5ac0, its two values in order; 0x7c5af0, one value), their vectors built
// in the frame's 16-byte aligned locals (0x97c90, 0x990c0). eax the domain, or 0 (NULL, unknown, out of memory)
uint32_t FxDomain_Create(uint32_t name, uint32_t id, uint32_t params) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, saved_ebp = ctx.ebp;
    kernel::W32(entry - 4, saved_ebp);
    const uint32_t A = (entry - 4) & ~15u, E = A - 0x110;
    kernel::W32(A - 0x10C, ctx.esi);
    kernel::W32(A - 0x110, ctx.edi);
    ctx.ebp = entry - 4;
    ctx.esp = E;
    auto leave = [&](uint32_t r) {
        ctx.esp = entry;
        ctx.ebp = saved_ebp;
        return r;
    };
    auto alloc = [&](uint32_t size, uint32_t align) {
        const uint32_t a = title_global<uint32_t>(0x008BB760);
        return CallRegs(at<uint32_t>(at<uint32_t>(a, 0), 4), {{&X86Context::eax, at<uint32_t>(a, 0)},
                                                             {&X86Context::ecx, a}},
                        {size, align});
    };
    enum Kind { kNone, kPoint1, kPoint3, kBox1, kBox3, kPlane1, kPlane3, kCyl, kUniRange, kUniValue, kDisc, kCircle,
                kSphere, kYHemi, kZHemi, kSurface, kLine };
    Kind kind = kNone;
    const uint32_t four = id != 0 ? at<uint32_t>(id, 0) : 0;
    if (four != 0) {
        switch (four) {
        case 0x31644275u: kind = kPoint1; break;
        case 0x33644275u: kind = kPoint3; break;
        case 0x31644278u: kind = kBox1; break;
        case 0x33644278u: kind = kBox3; break;
        case 0x31645074u: kind = kPlane1; break;
        case 0x33645074u: kind = kPlane3; break;
        case 0x52676242u: kind = kCyl; break;
        case 0x55764652u: kind = kUniRange; break;
        case 0x5576466Du: kind = kUniValue; break;
        case 0x44697363u: kind = kDisc; break;
        case 0x4372636Cu: kind = kCircle; break;
        case 0x53706865u: kind = kSphere; break;
        case 0x59485370u: kind = kYHemi; break;
        case 0x5A485370u: kind = kZHemi; break;
        case 0x53705375u: kind = kSurface; break;
        case 0x4C696E65u: kind = kLine; break;
        default: return leave(0);
        }
    } else {
        auto same = [&](uint32_t text, uint32_t n) {
            for (uint32_t i = 0; i < n; i++)
                if (at<uint8_t>(name, i) != title_global<uint8_t>(text + i)) return false;
            return true;
        };
        static const struct { uint32_t text, n; Kind kind; } names[] = {
            {0x007C5C4C, 0x0C, kNone},    {0x007C5C40, 0x0C, kBox1},     {0x007C5C34, 0x0C, kBox3},
            {0x007C5C24, 0x0D, kCyl},     {0x007C5C14, 0x0E, kUniRange}, {0x007C5C04, 0x0E, kPlane1},
            {0x007C5BF4, 0x0E, kPlane3},  {0x007C5BE8, 0x09, kUniValue}, {0x007C5BDC, 0x0B, kDisc},
            {0x007C5BCC, 0x0D, kCircle},  {0x007C5BBC, 0x0D, kSphere},   {0x007C5BA8, 0x12, kYHemi},
            {0x007C5B94, 0x12, kZHemi},   {0x007C5B80, 0x14, kSurface},  {0x007C5B70, 0x0D, kLine},
            {0x007C5B60, 0x0D, kPoint1},  {0x007C5B50, 0x0D, kPoint3},
        };
        for (const auto& n : names)
            if (same(n.text, n.n)) {
                kind = n.kind;
                break;
            }
    }
    if (kind == kNone) return leave(0);
    const uint32_t b = at<uint32_t>(params, 0);
    auto copy3 = [&](uint32_t out, uint32_t in) { return Call(0x00097C90, {out, in}); };
    auto vec4 = [&](uint32_t out, uint32_t in) { return Call(0x000990C0, {out, in}); };
    switch (kind) {
    case kPoint1: return leave(Call(0x0009A470, {at<uint32_t>(b, 4), at<uint32_t>(b, 0x14)}));
    case kBox1: return leave(Call(0x0009A2A0, {at<uint32_t>(b, 4), at<uint32_t>(b, 0x14)}));
    case kPlane1: return leave(Call(0x0009A3D0, {at<uint32_t>(b, 4)}));
    case kPoint3:
        for (uint32_t i = 0; i < 12; i += 4) {
            kernel::W32(E + 0x10 + i, at<uint32_t>(b, 0x14 + i));
            kernel::W32(E + 0x20 + i, at<uint32_t>(b, 4 + i));
        }
        return leave(Call(0x0009A4C0, {E + 0x20, E + 0x10}));
    case kPlane3: return leave(Call(0x0009A400, {copy3(E + 0x6C, b)}));
    case kBox3:
    case kCyl: {
        const bool box = kind == kBox3;
        const uint32_t r1 = copy3(box ? E + 0x78 : E + 0x54, b + 0x10);
        const uint32_t r2 = copy3(box ? E + 0x84 : E + 0x60, b);
        return leave(Call(0x0009A2F0, {r2, r1}));
    }
    case kDisc:
    case kCircle: {
        const bool disc = kind == kDisc;
        const uint32_t obj = alloc(0x40, 0x10);
        if (obj == 0) return leave(0);
        const uint32_t radius = at<uint32_t>(b, 0x24);
        const uint32_t r1 = vec4(disc ? E + 0xF0 : E + 0x90, b + 0x10);
        const uint32_t r2 = vec4(disc ? E + 0xD0 : E + 0xB0, b);
        return leave(CallRegs(disc ? 0x000A5A80 : 0x000A5F20, {{&X86Context::ecx, obj}, {&X86Context::esi, b},
                                                               {&X86Context::edi, obj}},
                              {r2, r1, radius}));
    }
    case kSphere:
    case kYHemi:
    case kZHemi:
    case kSurface: {
        const uint32_t local = kind == kSphere ? E + 0xC0 : kind == kYHemi ? E + 0x100 : kind == kZHemi ? E + 0xE0
                                                                                                       : E + 0xA0;
        const uint32_t init = kind == kSphere ? 0x000A4ED0 : kind == kYHemi ? 0x000A4FD0 : kind == kZHemi
                                                                                         ? 0x000A50E0
                                                                                         : 0x000A51F0;
        const uint32_t obj = alloc(0x20, 0x10);
        if (obj == 0) return leave(0);
        const uint32_t radius = at<uint32_t>(b, 0x14);
        const uint32_t r = vec4(local, b);
        return leave(CallRegs(init, {{&X86Context::ecx, obj}, {&X86Context::esi, obj}}, {r, radius}));
    }
    case kLine: {
        const uint32_t obj = alloc(0x30, 0x10);
        if (obj == 0) return leave(0);
        for (uint32_t i = 0; i < 3; i++) kernel::W32(E + 0x30 + i * 4, at<uint32_t>(b, 0x14 + i * 4));
        kernel::W32(E + 0x3C, at<uint32_t>(b, 0x14));
        for (uint32_t i = 0; i < 3; i++) kernel::W32(E + 0x40 + i * 4, at<uint32_t>(b, 4 + i * 4));
        kernel::W32(E + 0x4C, at<uint32_t>(b, 4));
        ctx.xmm[0] = PsLoad(E + 0x40);
        ctx.xmm[1] = SsScalar(at<uint32_t>(b, 8));
        return leave(CallRegs(0x000A52F0, {{&X86Context::ecx, obj}}, {E + 0x40, E + 0x30}));
    }
    case kUniRange:
    case kUniValue: {
        const bool range = kind == kUniRange;
        const float lo = float(int32_t(at<uint32_t>(b, 4)));
        kernel::W32(E + 0x10, std::bit_cast<uint32_t>(lo));
        float hi = 0.0f;
        if (range) {
            hi = float(int32_t(at<uint32_t>(b, 0x14)));
            kernel::W32(E + 0x14, std::bit_cast<uint32_t>(hi));
        }
        ctx.xmm[0].f[0] = range ? hi : lo;
        const uint32_t obj = alloc(range ? 0xC : 8, 4);
        if (obj == 0) return leave(0);
        ctx.xmm[0] = SsScalar(std::bit_cast<uint32_t>(lo));
        at<uint32_t>(obj, 0) = range ? 0x007C5AC0 : 0x007C5AF0;
        at<float>(obj, 4) = lo;
        if (range) {
            ctx.xmm[1] = SsScalar(std::bit_cast<uint32_t>(hi));
            at<float>(obj, 8) = hi;
            if (lo > hi) {
                at<float>(obj, 4) = hi;
                at<float>(obj, 8) = lo;
            }
        }
        return leave(obj);
    }
    default: return leave(0);
    }
}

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

// repe cmpsb over `length` bytes: equal when every byte is
bool FxNameIs(uint32_t name, uint32_t text, uint32_t length) {
    for (uint32_t i = 0; i < length; i++) {
        if (at<uint8_t>(name, i) != at<uint8_t>(text, i)) return false;
    }
    return true;
}
}  // namespace

uint32_t apsParseActions(uint32_t name, uint32_t id_ptr) {
    X86Context& ctx = *t_ctx;
    const uint32_t E = ctx.esp;
    kernel::W32(E - 4, ctx.esi);
    kernel::W32(E - 8, ctx.edi);
    const uint32_t id = id_ptr != 0 ? at<uint32_t>(id_ptr, 0) : 0;
    const FxActionKind* found = nullptr;
    for (const FxActionKind& kind : kFxActions) {
        if (id != 0 ? kind.id == id : FxNameIs(name, kind.name, kind.length)) {
            found = &kind;
            break;
        }
    }
    if (found == nullptr) return 0;
    uint32_t object = 0;
    {
        StackDepth pushes(8);
        const uint32_t allocator = title_global<uint32_t>(0x008BB760);
        object = CallReg(&X86Context::ecx, allocator, at<uint32_t>(at<uint32_t>(allocator, 0), 4), {0x1C, 4});
    }
    if (object == 0) return 0;
    // the constructor (reached by a jump, so at the caller's depth): esi pushed, FxAction_Init, the vtable
    kernel::W32(E - 4, ctx.esi);
    {
        StackDepth push_esi(4);
        CallRegs(0x0009C520, {{&X86Context::ecx, object}, {&X86Context::esi, object}},
                 {found->floats, found->words, found->c, found->bits});
    }
    at<uint32_t>(object, 0) = found->vtable;
    return object;
}

// an effect file (FX_LoadEffectFile; the stream in eax, the name and zone on the stack): the effect object (0xd0 bytes,
// 16-aligned, 0x96c20) with its matrix, three floats (+0x40..+0x48) and scale (+0x4c), from version 1.02 on (0x83f000)
// the particle limit (+0x68 its absolute value), then each stage (count, two floats, flag, renderer by id with its
// parameter list, actions by id with their values and domains), then each emitter (name, three words), and 0x96630.
// Returns the effect, or 0 (nothing freed) when an action value has an unknown type.
// Every local lives in the game's frame at the original's offsets (aligned ebp frame, 0x174 bytes, then ebx, esi and
// edi pushed): the parameter buffers keep what earlier parameters left in them, and the word handed to 0x290150 has
// three bytes of whatever its slot held.
uint32_t FX_LoadEffectFile(uint32_t stream, uint32_t name, uint32_t zone) {
    X86Context& ctx = *t_ctx;
    using R = X86Context;
    const uint32_t E = ctx.esp;
    const uint32_t saved_ebp = ctx.ebp, saved_ebx = ctx.ebx, saved_esi = ctx.esi, saved_edi = ctx.edi;
    const uint32_t F = E - 4;
    kernel::W32(F, saved_ebp);
    ctx.ebp = F;
    const uint32_t B = (F & ~15u) - 0x174 - 12;
    kernel::W32(B + 8, saved_ebx);
    kernel::W32(B + 4, saved_esi);
    kernel::W32(B, saved_edi);
    ctx.esp = B;
    ctx.edi = stream;
    ctx.ebx = 0;
    auto V = [B](uint32_t off) -> uint32_t& { return at<uint32_t>(B, off); };
    auto H = [B](uint32_t off) -> uint16_t& { return at<uint16_t>(B, off); };
    auto ReadInt = [&]() { return CallReg(&R::ecx, stream, 0x000557C0, {}); };
    auto ReadUInt = [&]() { return CallReg(&R::ecx, stream, 0x00055800, {}); };
    auto ReadFloat = [&]() {
        CallReg(&R::ecx, stream, 0x00055840, {});
        const uint32_t bits = Bits(float(X87_ST(0)));
        x87_pop(ctx);
        return bits;
    };
    auto SkipFloat = [&]() {
        CallReg(&R::ecx, stream, 0x00055840, {});
        x87_pop(ctx);
    };
    auto Finish = [&](uint32_t eax) {
        ctx.ebx = saved_ebx, ctx.esi = saved_esi, ctx.edi = saved_edi;
        ctx.esp = E;
        ctx.ebp = saved_ebp;
        return eax;
    };
    // an emitter's or a value's name: at most 0x7f characters into +0xb0, the length (word at len_off) kept as a byte
    // at +0x12f, then terminated
    auto ReadName = [&](uint32_t len_off) {
        at<uint8_t>(B, 0x12F) = 0;
        at<uint8_t>(B, 0xB0) = 0;
        CallReg(&R::ecx, stream, 0x00055880, {B + 0xB0, B + len_off, 0x7F});
        const uint8_t length = at<uint8_t>(B, len_off);
        at<uint8_t>(B, 0x12F) = length;
        at<uint8_t>(B, 0xB0 + length) = 0;
    };
    // a parameter list (+off: data, short capacity, short count) given back to the effect allocator, 0x909948 cleared
    // around the call (kept at +save)
    auto FreeList = [&](uint32_t off, uint32_t save) {
        const uint32_t data = V(off);
        if (data == 0) return;
        V(save) = title_global<uint32_t>(0x00909948);
        const uint32_t allocator = title_global<uint32_t>(0x008BB760);
        title_global<uint32_t>(0x00909948) = 0;
        CallReg(&R::ecx, allocator, at<uint32_t>(at<uint32_t>(allocator, 0), 8), {data});
        title_global<uint32_t>(0x00909948) = V(save);
        V(off) = 0;
        H(off + 4) = 0;
        H(off + 6) = 0;
    };

    const uint32_t memory = Call(0x00042C60, {0x10, 0xD0});
    V(0x28) = memory != 0 ? CallReg(&R::ecx, memory, 0x00096C20, {name}) : 0;
    ReadInt();
    V(0x2C) = ReadFloat();
    ctx.esi = B + 0x140;
    for (V(0x18) = 4; V(0x18) != 0; V(0x18)--) {
        for (V(0x1C) = 4; V(0x1C) != 0; V(0x1C)--) {
            V(ctx.esi - B) = ReadFloat();
            ctx.esi += 4;
        }
    }
    const uint32_t effect = V(0x28);
    ctx.esi = effect;
    CallReg(&R::ecx, effect, 0x00096400, {B + 0x140});
    V(0x20) = ReadFloat();
    V(0x30) = ReadFloat();
    V(0x24) = ReadFloat();
    at<uint32_t>(effect, 0x4C) = ReadFloat();
    const float version = std::bit_cast<float>(V(0x2C));
    ctx.xmm[0].u[0] = V(0x2C), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    at<uint32_t>(effect, 0x40) = V(0x20);
    at<uint32_t>(effect, 0x44) = V(0x30);
    at<uint32_t>(effect, 0x48) = V(0x24);
    V(0x58) = 0x40;
    if (version >= g(0x0083F000)) {
        const uint32_t limit = ReadInt();
        V(0x58) = limit;
        at<uint32_t>(effect, 0x68) = int32_t(limit) < 0 ? 0u - limit : limit;
    }
    V(0x20) = ReadInt();
    CallReg(&R::ecx, effect, 0x000968D0, {V(0x20)});
    V(0x30) = 0;
    for (; int32_t(V(0x30)) < int32_t(V(0x20)); V(0x30)++) {
        V(0x50) = ReadInt();
        V(0x48) = ReadFloat();
        V(0x54) = ReadFloat();
        V(0x4C) = ReadInt();
        V(0x78) = ReadUInt();
        SkipFloat();
        V(0x34) = 0;
        H(0x38) = 0;
        H(0x3A) = 0;
        const uint32_t parameters = ReadInt();
        ctx.esi = parameters;
        CallReg(&R::ecx, B + 0x34, 0x00029760, {parameters});
        if (int32_t(parameters) > 0) {
            ctx.esi = B + 0x130;
            for (V(0x1C) = parameters; V(0x1C) != 0; V(0x1C)--) {
                const uint32_t parameter = Call(0x00238570, {});
                CallReg(&R::ecx, B + 0x34, 0x00029820, {parameter});
            }
        }
        const uint32_t renderer = Call(0x00098EC0, {0, B + 0x78, B + 0x34});
        ctx.esi = renderer;
        at<uint32_t>(renderer, 8) = V(0x58);
        V(0x74) = renderer;
        FreeList(0x34, 0x24);
        const uint32_t list_memory = Call(0x00042C10, {0x0C});
        V(0x1C) = list_memory != 0 ? CallReg(&R::ecx, list_memory, 0x0009CA70, {}) : 0;
        V(0x64) = ReadInt();
        V(0x24) = 0;
        if (V(0x64) != 0) {
            do {
                V(0x60) = ReadUInt();
                SkipFloat();
                const uint32_t action = Call(0x00097CD0, {0, B + 0x60});
                ctx.esi = action;
                V(0x70) = action;
                V(0x44) = ReadInt();
                for (V(0x18) = 0; int32_t(V(0x18)) < int32_t(V(0x44)); V(0x18)++) {
                    const uint32_t type = ReadInt();
                    if (type == 0) {
                        V(0x2C) = ReadFloat();
                        CallReg(&R::ecx, action, 0x0009C330, {V(0x18), V(0x2C)});
                    } else if (type == 1) {
                        ReadName(0x6C);
                        CallReg(&R::ecx, B + 0x90, 0x00011060, {B + 0xB0});
                        at<uint8_t>(B, 0x7C) = 0;
                        const uint32_t found = CallReg(&R::ebx, B + 0x90, 0x00290150,
                                                       {title_global<uint32_t>(0x0095F630), zone, 0, V(0x7C)});
                        CallReg(&R::ecx, action, 0x0009C330, {V(0x18), found});
                    } else {
                        return Finish(0);
                    }
                }
                V(0x68) = ReadInt();
                for (V(0x18) = 0; int32_t(V(0x18)) < int32_t(V(0x68)); V(0x18)++) {
                    V(0x5C) = ReadUInt();
                    SkipFloat();
                    V(0x3C) = 0;
                    H(0x40) = 0;
                    H(0x42) = 0;
                    const uint32_t n = ReadInt();
                    if (int32_t(n) > 0) {
                        ctx.esi = B + 0x80;
                        for (V(0x2C) = n; V(0x2C) != 0; V(0x2C)--) {
                            Call(0x00238570, {});
                            CallReg(&R::ecx, B + 0x3C, 0x00029820, {B + 0x80});
                        }
                        ctx.esi = action;
                    }
                    const uint32_t domain = Call(0x00098820, {0, B + 0x5C, B + 0x3C});
                    CallReg(&R::ecx, action, 0x0009C350, {V(0x18), domain});
                    FreeList(0x3C, 0x44);
                }
                CallReg(&R::ecx, V(0x1C), 0x0009CB00, {action});
                V(0x24)++;
            } while (V(0x24) < V(0x64));
            ctx.esi = V(0x74);
        }
        CallReg(&R::ecx, effect, 0x00096AF0,
                {V(0x30), V(0x50), V(0x48), V(0x54), ctx.esi, V(0x1C), V(0x4C) != 0 ? 1u : 0u});
    }
    ctx.esi = effect;
    V(0x20) = ReadInt();
    CallReg(&R::ecx, effect, 0x00096BB0, {V(0x20)});
    for (uint32_t i = 0; int32_t(i) < int32_t(V(0x20)); i++) {
        ctx.esi = i;
        ReadName(0x50);
        V(0x4C) = ReadInt();
        V(0x54) = ReadInt();
        V(0x48) = ReadInt();
        CallReg(&R::ecx, B + 0x90, 0x00011060, {B + 0xB0});
        CallReg(&R::ecx, effect, 0x00096500, {i, B + 0x90, V(0x4C), V(0x54), V(0x48)});
    }
    ctx.esi = effect;
    CallReg(&R::ecx, effect, 0x00096630, {});
    return Finish(effect);
}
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
DECOMP_FUNC(000964B0) {
    ctx.eax = decomp::FxSystemDef_FindEmitterByHash(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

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
DECOMP_FUNC(00096400) {
    decomp::FxEffect_SetMatrix(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the effect in ecx, the count on the stack (ret 4)
DECOMP_FUNC(00096BB0) {
    ctx.eax = decomp::FxEffect_SetEmitterCount(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the value on the stack
DECOMP_FUNC(0009A3D0) {
    ctx.eax = decomp::FxConst_New(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the output and the source on the stack
DECOMP_FUNC(00097C90) {
    decomp::FxVec3_FromWords1(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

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
DECOMP_FUNC(000A4ED0) {
    decomp::FxVectorOp_Init(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x007C9330);
    ctx.esp += 4 + 8;
}

// the vector op in ecx, the vector and the float on the stack (ret 8)
DECOMP_FUNC(000A4FD0) {
    decomp::FxVectorOp_Init(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x007C9348);
    ctx.esp += 4 + 8;
}

// the vector op in ecx, the vector and the float on the stack (ret 8)
DECOMP_FUNC(000A50E0) {
    decomp::FxVectorOp_Init(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x007C9360);
    ctx.esp += 4 + 8;
}

// the vector op in ecx, the vector and the float on the stack (ret 8)
DECOMP_FUNC(000A51F0) {
    decomp::FxVectorOp_Init(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x007C9378);
    ctx.esp += 4 + 8;
}

// the output and the source on the stack
DECOMP_FUNC(000990C0) {
    decomp::FxVec4_FromWords1(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// low and high on the stack; the number on the x87 stack
DECOMP_FUNC(00099290) {
    decomp::FxRandom_Range(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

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
DECOMP_FUNC(00099250) {
    decomp::FxRange_SampleN(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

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
DECOMP_FUNC(000A52F0) {
    decomp::FxSegmentOp_Init(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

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
DECOMP_FUNC(00096370) {
    decomp::FxEffect_SetName(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the system in ecx
DECOMP_FUNC(00097500) {
    decomp::FxSystem_InitBounds(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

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
DECOMP_FUNC(00096500) {
    decomp::FxEffect_SetEmitterEntry(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                     decomp::Arg(ctx, 3), decomp::Arg(ctx, 4));
    ctx.esp += 4 + 0x14;
}

// the action in ecx, four values on the stack (ret 0x10)
DECOMP_FUNC(0009C520) {
    decomp::FxAction_Init(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    ctx.esp += 4 + 0x10;
}

// the domain in ecx; an unused value and the output on the stack (ret 8)
DECOMP_FUNC(000A5340) {
    decomp::FxLineDomain_Generate(ctx.ecx, decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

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
DECOMP_FUNC(00096630) {
    ctx.eax = decomp::FxEffect_ComputeStageSizes(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the array in ecx, the count and the value on the stack (ret 8); eax the array
DECOMP_FUNC(0009C5A0) {
    const uint32_t array = ctx.ecx;
    decomp::FxPtrArray_InitFill(array, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.eax = array;
    ctx.esp += 4 + 8;
}

// the effect in ecx, the name on the stack (ret 4); eax the effect
DECOMP_FUNC(00096C20) {
    decomp::FxEffect_Init(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the source record's address on the stack
DECOMP_FUNC(000985D0) {
    ctx.eax = decomp::FxRenderer_NewOp31(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the op in ecx; an unused value, the colour and two unused values on the stack (ret 0x10)
DECOMP_FUNC(00099100) {
    decomp::FxOp_SetColor(ctx.ecx, decomp::Arg(ctx, 1), 0x14);
    ctx.esp += 4 + 0x10;
}

DECOMP_FUNC(000991A0) {
    decomp::FxOp_SetColor(ctx.ecx, decomp::Arg(ctx, 1), 0x24);
    ctx.esp += 4 + 0x10;
}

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
DECOMP_FUNC(000A4F20) {
    ctx.eax = decomp::FxSphereDomain_WithinAxis(ctx.ecx, decomp::Arg(ctx, 1), 0);
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(000A5240) {
    ctx.eax = decomp::FxSphereDomain_WithinAxis(ctx.ecx, decomp::Arg(ctx, 1), 0);
    ctx.esp += 4 + 8;
}

// the y and z hemispheres
DECOMP_FUNC(000A5020) {
    ctx.eax = decomp::FxSphereDomain_WithinAxis(ctx.ecx, decomp::Arg(ctx, 1), 1);
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(000A5130) {
    ctx.eax = decomp::FxSphereDomain_WithinAxis(ctx.ecx, decomp::Arg(ctx, 1), 2);
    ctx.esp += 4 + 8;
}

// the count on the stack (ret 4)
DECOMP_FUNC(00096D70) {
    ctx.eax = decomp::FxEmitterTable_New(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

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
DECOMP_FUNC(00096CD0) {
    ctx.eax = decomp::FxStageTable_New(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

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
DECOMP_FUNC(000968D0) {
    ctx.eax = decomp::FxEffect_SetStageCount(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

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
DECOMP_FUNC(0009E0C0) {
    decomp::FxMatrix_RotateVector(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the effect in ecx; the index, the count, two floats, the renderer, the action list and the flag on the stack
// (ret 0x1c)
DECOMP_FUNC(00096AF0) {
    ctx.eax = decomp::FxEffect_SetStage(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                        decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5),
                                        decomp::Arg(ctx, 6));
    ctx.esp += 4 + 0x1C;
}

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
DECOMP_FUNC(000966E0) {
    ctx.eax = decomp::FxEffectDef_CanReuseStages(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the array in ecx, the count on the stack (ret 4)
DECOMP_FUNC(00096DF0) {
    ctx.eax = decomp::FxStageArray_Resize(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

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
DECOMP_FUNC(000A5570) {
    decomp::FxYHemisphereDomain_Generate(ctx.ecx, decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the domain in ecx; an unused value and the output on the stack (ret 8)
DECOMP_FUNC(000A58B0) {
    decomp::FxSphereSurfaceDomain_Generate(ctx.ecx, decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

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
DECOMP_FUNC(00096F00) {
    ctx.eax = decomp::FxEmitterTable_Resize(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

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
DECOMP_FUNC(00098650) {
    ctx.eax = decomp::FxRenderer_NewShrimp(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the forward, right and up outputs
DECOMP_FUNC(0009D900) {
    ctx.eax = decomp::FxCamera_BillboardAxes(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the name, the id and the parameters
DECOMP_FUNC(00098EC0) {
    ctx.eax = decomp::FX_CreateRenderer(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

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
DECOMP_FUNC(00098820) {
    ctx.eax = decomp::FxDomain_Create(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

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
DECOMP_FUNC(00097CD0) {
    ctx.eax = decomp::apsParseActions(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the stream in eax, the name and the zone on the stack; cdecl
DECOMP_FUNC(0023E6C0) {
    ctx.eax = decomp::FX_LoadEffectFile(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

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
