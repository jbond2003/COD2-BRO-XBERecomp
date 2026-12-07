// The common engine's small pieces: a file path's check before its folders are made, named cvars' values written
// out as text, the script's dynamic arrays of 12, 24 and 52-byte slots (filled allocations and pushes), and a value put
// in the global name map.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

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

// the game's esp for the calls of a function that pushed registers first, so its callees' frames sit where the
// game's do
struct GameEsp {
    uint32_t saved;
    explicit GameEsp(uint32_t esp) : saved(t_ctx->esp) { t_ctx->esp = esp; }
    ~GameEsp() { t_ctx->esp = saved; }
    GameEsp(const GameEsp&) = delete;
    GameEsp& operator=(const GameEsp&) = delete;
};

constexpr uint32_t kStrstr = 0x001EFB10;
constexpr uint32_t kSnprintf = 0x001EEBFF;
constexpr uint32_t kCvarFindVar = 0x00299710;

}  // namespace

// FS_CreatePath: 1 when the path holds either of the two strings at 0x8380a4 and 0x8380a0 (".." and "::"), which the
// game refuses; else the path walked from its second character (each '\\' written back as it is) and 0
uint32_t FS_CreatePath(uint32_t path) {
    X86Context& ctx = *t_ctx;
    if (CallScratch(kStrstr, {}, {path, 0x008380A4})) return 1;
    if (CallScratch(kStrstr, {}, {path, 0x008380A0})) return 1;
    uint8_t c = at<uint8_t>(path, 1);
    ctx.ecx = (ctx.ecx & ~0xFFu) | c;
    for (uint32_t p = path + 1; c; p++) {
        if (at<uint8_t>(p, 0) == 0x5C) at<uint8_t>(p, 0) = 0x5C;
        c = at<uint8_t>(p, 1);
        ctx.ecx = (ctx.ecx & ~0xFFu) | c;
    }
    return 0;
}

// Cvar_WriteNamedValues: "name value" lines (the format at 0x834544) of each named cvar into a buffer, a missing
// cvar's value the empty string 0x82dfeb; 0 when the buffer runs out (_snprintf below 0), else 1
uint32_t Cvar_WriteNamedValues(uint32_t names, int32_t count, uint32_t buf, uint32_t size, uint32_t entry) {
    GameEsp game(entry - 0x10);
    for (int32_t i = 0; i < count; i++) {
        const uint32_t var = CallScratch(kCvarFindVar, {}, {at<uint32_t>(names + uint32_t(i) * 4, 0)});
        const uint32_t value = var ? at<uint32_t>(var, 4) : 0x0082DFEBu;
        const int32_t n = int32_t(CallScratch(kSnprintf, {{&X86Context::eax, value}},
                                              {buf, size, 0x00834544, at<uint32_t>(names + uint32_t(i) * 4, 0), value}));
        if (n < 0) return 0;
        buf += uint32_t(n);
        size -= uint32_t(n);
    }
    return 1;
}


// the dynamic arrays (data +0, capacity +4, count +8) of 12, 24 and 52-byte slots from the script heap: their filled
// allocations (each slot's words the undefined values at 0x922ec0, 0x922eb4, 0x922eac and 0x922eb8) and their push
// at the end, grown by 4 slots first when full (the old slots copied, the old data given back to Scr_Free)
constexpr uint32_t kScrAlloc = 0x002FB3D0;
constexpr uint32_t kScrFree = 0x002F5E10;
constexpr uint32_t kUndefWord = 0x00922EC0;
constexpr uint32_t kUndefWord2 = 0x00922EB4;
constexpr uint32_t kUndefFloat = 0x00922EAC;
constexpr uint32_t kUndefFloat2 = 0x00922EB8;

void LoadFloat(uint32_t va) {
    X86Context& c = *t_ctx;
    c.xmm[0].u[0] = title_global<uint32_t>(va);
    c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
}

// DynArray_Alloc12_FillUndefined: count 12-byte slots, each {undefined, undefined, 0}
uint32_t Alloc12Fill(uint32_t count, uint32_t entry) {
    X86Context& c = *t_ctx;
    const uint32_t size = count * 12;
    uint32_t p;
    {
        GameEsp game(entry - 4);
        p = CallScratch(kScrAlloc, {}, {size, 4});
    }
    c.edx = p + size;
    for (c.ecx = p; c.ecx != c.edx; c.ecx += 12) {
        if (c.ecx) {
            at<uint32_t>(c.ecx, 0) = title_global<uint32_t>(kUndefWord);
            at<uint32_t>(c.ecx, 4) = title_global<uint32_t>(kUndefWord);
            at<uint32_t>(c.ecx, 8) = 0;
        }
    }
    return p;
}

// DynArray_Alloc24_FillUndefined_2: count 24-byte slots, each three undefined words, two undefined floats and an
// undefined word
uint32_t Alloc24Fill2(uint32_t count, uint32_t entry) {
    X86Context& c = *t_ctx;
    const uint32_t size = count * 24;
    uint32_t p;
    {
        GameEsp game(entry - 4);
        p = CallScratch(kScrAlloc, {}, {size, 4});
    }
    c.edx = p + size;
    if (p == c.edx) return p;
    for (c.ecx = p + 8;; c.ecx += 0x18) {
        const uint32_t slot = c.ecx - 8;
        if (slot == c.edx) break;
        if (slot) {
            at<uint32_t>(slot, 0) = title_global<uint32_t>(kUndefWord2);
            at<uint32_t>(slot, 4) = title_global<uint32_t>(kUndefWord2);
            at<uint32_t>(slot, 8) = title_global<uint32_t>(kUndefWord2);
            LoadFloat(kUndefFloat);
            at<uint32_t>(slot, 0xC) = c.xmm[0].u[0];
            at<uint32_t>(slot, 0x10) = c.xmm[0].u[0];
            at<uint32_t>(slot, 0x14) = title_global<uint32_t>(kUndefWord);
        }
    }
    return p;
}

// DynArray_Alloc52_FillUndefined: count 52-byte slots, each an undefined word, two zeros, an undefined word, three
// undefined floats and six of the second undefined float
uint32_t Alloc52Fill(uint32_t count, uint32_t entry) {
    X86Context& c = *t_ctx;
    const uint32_t size = count * 0x34;
    uint32_t p;
    {
        GameEsp game(entry - 4);
        p = CallScratch(kScrAlloc, {}, {size, 4});
    }
    c.edx = p + size;
    if (p == c.edx) return p;
    for (c.ecx = p + 0x24;; c.ecx += 0x34) {
        const uint32_t slot = c.ecx - 0x24;
        if (slot == c.edx) break;
        if (slot) {
            at<uint32_t>(slot, 0) = title_global<uint32_t>(kUndefWord);
            at<uint32_t>(slot, 4) = 0;
            at<uint32_t>(slot, 8) = 0;
            at<uint32_t>(slot, 0xC) = title_global<uint32_t>(kUndefWord2);
            LoadFloat(kUndefFloat);
            for (uint32_t o = 0x10; o < 0x1C; o += 4) at<uint32_t>(slot, o) = c.xmm[0].u[0];
            LoadFloat(kUndefFloat2);
            for (uint32_t o = 0x1C; o < 0x34; o += 4) at<uint32_t>(slot, o) = c.xmm[0].u[0];
        }
    }
    return p;
}

// DynArray_PushBack12_2, DynArray_PushBack24, DynArray_PushBack24_2: a slot of n words copied in at the end (eax, ecx
// as the game leaves them: the slot's last word, the new capacity when it grew or else the array)
void PushBackWords(uint32_t array, uint32_t value, uint32_t n, uint32_t alloc, uint32_t entry) {
    X86Context& c = *t_ctx;
    uint32_t local = array;
    if (at<uint32_t>(array, 8) >= at<uint32_t>(array, 4)) {
        const uint32_t count = at<uint32_t>(array, 8);
        const uint32_t cap = count + 4;
        local = cap;
        uint32_t fresh;
        {
            GameEsp game(entry - 0x10);
            fresh = CallScratch(alloc, {{&X86Context::eax, count + 1}, {&X86Context::ecx, array}, {&X86Context::ebx, cap},
                                        {&X86Context::esi, array}}, {cap, count + 1});
        }
        c.ecx = 0;
        c.eax = at<uint32_t>(array, 8);
        if (c.eax) {
            c.eax = 0;
            for (; c.ecx < at<uint32_t>(array, 8); c.ecx++, c.eax += n * 4) {
                for (uint32_t w = 0; w < n; w++) at<uint32_t>(fresh + c.eax, w * 4) = at<uint32_t>(at<uint32_t>(array, 0) + c.eax, w * 4);
                c.edx = at<uint32_t>(array, 8);
            }
        }
        const uint32_t old = at<uint32_t>(array, 0);
        if (old) {
            GameEsp game(entry - 0x10);
            CallScratch(kScrFree, {{&X86Context::eax, old}, {&X86Context::ebx, cap}, {&X86Context::esi, array},
                                   {&X86Context::edi, fresh}}, {old});
        }
        at<uint32_t>(array, 0) = fresh;
        at<uint32_t>(array, 4) = cap;
    }
    c.edx = at<uint32_t>(array, 0) + at<uint32_t>(array, 8) * n * 4;
    for (uint32_t w = 0; w + 1 < n; w++) at<uint32_t>(c.edx, w * 4) = at<uint32_t>(value, w * 4);
    c.eax = at<uint32_t>(value, (n - 1) * 4);
    at<uint32_t>(c.edx, (n - 1) * 4) = c.eax;
    at<uint32_t>(array, 8) += 1;
    c.ecx = local;
}

// DynArray_Push52: a 52-byte slot copied in at the end; eax the new count, ecx as PushBackWords
void Push52(uint32_t array, uint32_t value, uint32_t entry) {
    X86Context& c = *t_ctx;
    uint32_t local = array;
    if (at<uint32_t>(array, 8) >= at<uint32_t>(array, 4)) {
        const uint32_t count = at<uint32_t>(array, 8);
        const uint32_t cap = count + 4;
        local = cap;
        uint32_t fresh;
        {
            GameEsp game(entry - 0x14);
            fresh = CallScratch(0x001E5920, {{&X86Context::eax, count + 1}, {&X86Context::ecx, array}, {&X86Context::ebx, array},
                                             {&X86Context::esi, cap}}, {cap, count + 1});
        }
        c.edx = 0;
        if (at<uint32_t>(array, 8)) {
            for (uint32_t off = 0; c.edx < at<uint32_t>(array, 8); c.edx++, off += 0x34)
                for (uint32_t w = 0; w < 0x34; w += 4) at<uint32_t>(fresh + off, w) = at<uint32_t>(at<uint32_t>(array, 0) + off, w);
            c.ecx = at<uint32_t>(array, 8);
            c.eax = c.edx * 0x34;
        } else {
            c.eax = 0;
        }
        const uint32_t old = at<uint32_t>(array, 0);
        if (old) {
            GameEsp game(entry - 0x14);
            CallScratch(kScrFree, {{&X86Context::eax, old}, {&X86Context::ebx, array}, {&X86Context::esi, cap},
                                   {&X86Context::ebp, fresh}}, {old});
        }
        at<uint32_t>(array, 0) = fresh;
        at<uint32_t>(array, 4) = cap;
    }
    const uint32_t slot = at<uint32_t>(array, 8) * 0x34 + at<uint32_t>(array, 0);
    for (uint32_t w = 0; w < 0x34; w += 4) at<uint32_t>(slot, w) = at<uint32_t>(value, w);
    c.eax = at<uint32_t>(array, 8) + 1;
    at<uint32_t>(array, 8) = c.eax;
    c.ecx = local;
}


// NameMap_Insert: a value put in the global name map (0x95fe00, std::map of 32-character names) under a name: the
// name cut to 31 characters into a fixed string on the frame, copied into the pair (value, name) beside it (its
// length written over the caller's value argument, as the game does), and the pair inserted (0x148b0)
uint32_t NameMap_Insert(uint32_t value, uint32_t name, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t len = entry - 0x4C, buf = entry - 0x44, pair = entry - 0x24, key = entry - 0x20;
    {
        GameEsp game(entry - 0x50);
        CallScratch(0x000442E0, {{&X86Context::eax, name}, {&X86Context::ecx, len}, {&X86Context::edx, buf}},
                    {buf, len, 0x1F, name});
    }
    const uint8_t n = at<uint8_t>(len, 0);
    at<uint8_t>(buf, 0x1F) = n;
    at<uint32_t>(pair, 0) = value;
    {
        GameEsp game(entry - 0x60);
        CallScratch(0x00044370, {{&X86Context::eax, buf}, {&X86Context::ecx, entry + 4}, {&X86Context::edx, key}},
                    {key, entry + 4, 0x1F, buf, n});
    }
    const uint8_t n2 = at<uint8_t>(entry + 4, 0);
    ctx.eax = (ctx.eax & ~0xFFu) | n2;
    at<uint8_t>(key, 0x1F) = n2;
    GameEsp game(entry - 0x50);
    return CallScratch(0x000148B0, {{&X86Context::ecx, pair}, {&X86Context::edx, len}, {&X86Context::esi, 0x0095FE00}},
                       {len, pair});
}

}  // namespace decomp

// the path in esi; the answer in eax
DECOMP_FUNC(00295EB0) {
    ctx.eax = decomp::FS_CreatePath(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the names, their count, the buffer and its size on the stack; the answer in eax
DECOMP_FUNC(0029C4F0) {
    using decomp::Arg;
    ctx.eax = decomp::Cvar_WriteNamedValues(Arg(ctx, 0), int32_t(Arg(ctx, 1)), Arg(ctx, 2), Arg(ctx, 3), ctx.esp);
    decomp::ReturnCdecl(ctx);
}
// the filled allocations: the count and an unused word on the stack (stdcall)
DECOMP_FUNC(001E4520) {
    ctx.eax = decomp::Alloc12Fill(decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 12;
}

DECOMP_FUNC(001E4570) {
    ctx.eax = decomp::Alloc24Fill2(decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 12;
}

DECOMP_FUNC(001E5920) {
    ctx.eax = decomp::Alloc52Fill(decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 12;
}

// the pushes: the array in ecx, the slot's value on the stack (the function pops it)
DECOMP_FUNC(001E47E0) {
    decomp::PushBackWords(ctx.ecx, decomp::Arg(ctx, 0), 3, 0x001E4520, ctx.esp);
    ctx.esp += 8;
}

DECOMP_FUNC(0017BE80) {
    decomp::PushBackWords(ctx.ecx, decomp::Arg(ctx, 0), 6, 0x0017AB70, ctx.esp);
    ctx.esp += 8;
}

DECOMP_FUNC(001E48F0) {
    decomp::PushBackWords(ctx.ecx, decomp::Arg(ctx, 0), 6, 0x001E4570, ctx.esp);
    ctx.esp += 8;
}

DECOMP_FUNC(001E5E30) {
    decomp::Push52(ctx.ecx, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}
// the value and the name on the stack; the answer in eax
DECOMP_FUNC(00300B30) {
    ctx.eax = decomp::NameMap_Insert(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

