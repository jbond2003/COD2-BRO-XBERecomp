// Small engine-core functions that hand their work on: three of the stream's zone loaders (anim trees, dcg, the
// world's collision tree), an allocation from a zone's memory context or the
// heap, a memory context scope entered, the stream memory's slots checked and its table freed, printf into the
// game's fixed strings, a block prefetched, the search path's pack list freed, the skill's cvars from a profile, and
// zlib's init wrappers and its allocator.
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

// CallScratch with its arguments pushed from esp, the game's own stack position at that call
uint32_t CallAt(uint32_t esp, uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved = c.esp;
    c.esp = esp;
    const uint32_t r = CallScratch(fn, regs, args);
    c.esp = saved;
    return r;
}

constexpr uint32_t kZFree = 0x000428D0;               // Z_Free(block)
constexpr uint32_t kZMalloc = 0x00042C50;             // Z_Malloc(tag, size)
constexpr uint32_t kBreakIfSet = 0x00042460;          // a debug break when the break-on-failure flag is set
constexpr uint32_t kMemContextAlloc = 0x0028C0F0;     // MemContext_Alloc(ecx context; tag, size)
constexpr uint32_t kMemContextPush = 0x0028F6C0;      // MemContext_Push(esi context, edi id)
constexpr uint32_t kRelocateAnimTrees = 0x002AEAB0;   // Stream_RelocateAnimTrees(esi data; manager)
constexpr uint32_t kRelocateDcg = 0x002CAA40;         // Stream_RelocateDcg(eax data; table, zone)
constexpr uint32_t kLoadWorldTree = 0x002D0C60;       // CM_LoadWorldTree(ebx manager, edi data; zone)
constexpr uint32_t kVsprintf = 0x001EEA95;            // the C library's vsprintf
constexpr uint32_t kMalloc = 0x001F0D14;              // the C library's malloc
constexpr uint32_t kInflateInit2 = 0x00057F00;        // inflateInit2_(strm, windowBits, version, stream_size)
constexpr uint32_t kDeflateInit2 = 0x00059DF0;        // deflateInit2_(strm, level, method, windowBits, memLevel, ...)
constexpr uint32_t kSkillEasy = 0x002C5200;           // the skill cvars set for each difficulty
constexpr uint32_t kSkillNormal = 0x002C51A0;
constexpr uint32_t kSkillHard = 0x002C5140;

constexpr uint32_t kAnimTreeManager = 0x0095F524;
constexpr uint32_t kDcgTable = 0x0095F500;
constexpr uint32_t kWorldTreeManager = 0x0095F4FC;
constexpr uint32_t kZoneMemContexts = 0x0095F638;     // the zones' memory contexts
constexpr uint32_t kScopeFlag = 0x0095F5D0;           // whether allocations go to a memory context
constexpr uint32_t kScopeFlagNext = 0x0095F5D1;

uint32_t Lo8(uint32_t reg, uint8_t b) { return (reg & ~0xFFu) | b; }

// a fixed string's printf: its length byte and first byte cleared, vsprintf into it, its length kept in its last
// byte. eax the string, ecx's low byte 0 as the length loop leaves it, edx the string + 1
void FixedStr_Printf(uint32_t entry, uint32_t dest, uint32_t length_at) {
    X86Context& ctx = *t_ctx;
    const uint32_t format = kernel::R32(entry + 4);
    at<uint8_t>(dest, length_at) = 0;
    at<uint8_t>(dest, 0) = 0;
    CallAt(entry, kVsprintf, {{&X86Context::eax, entry + 8}, {&X86Context::ecx, format}}, {dest, format, entry + 8});
    uint32_t end = dest;
    while (at<uint8_t>(end, 0) != 0) end++;
    at<uint8_t>(dest, length_at) = uint8_t(end - dest);
    ctx.eax = dest, ctx.ecx = Lo8(ctx.ecx, 0), ctx.edx = dest + 1;
}

}  // namespace

// MemContext_AllocOrHeap: a block from the zone's memory context (id -1 for none; an id outside 0..0x62 asks a null
// context) or, when that gives nothing, from the zone heap. Returns the block; ecx and edx as the last call leaves
// them
uint32_t MemContext_AllocOrHeap(uint32_t entry, uint32_t id, uint32_t contexts, uint32_t tag, uint32_t size) {
    if (id != 0xFFFFFFFFu) {
        const uint32_t context = int32_t(id) >= 0 && int32_t(id) < 0x63 ? at<uint32_t>(contexts, 0x38 + id * 4) : 0;
        if (CallAt(entry, kMemContextAlloc, {{&X86Context::ecx, context}}, {tag, size}) != 0) return t_ctx->eax;
    }
    return CallAt(entry, kZMalloc, {}, {tag, size});
}

// MemContextScope_Enter: a scope's memory context id kept, and unless it is -1, the scope flag's next value set,
// the old flag kept in the scope and the flag set while the zone's context is pushed. Returns the scope
uint32_t MemContextScope_Enter(uint32_t entry, uint32_t scope, uint32_t id, uint8_t flag) {
    X86Context& ctx = *t_ctx;
    at<uint32_t>(scope, 0) = id;
    if (id != 0xFFFFFFFFu) {
        title_global<uint8_t>(kScopeFlagNext) = flag;
        const uint8_t old = title_global<uint8_t>(kScopeFlag);
        const uint32_t contexts = title_global<uint32_t>(kZoneMemContexts);
        title_global<uint8_t>(kScopeFlag) = 1;
        at<uint8_t>(scope, 4) = old;
        CallAt(entry - 0x0C, kMemContextPush,
               {{&X86Context::eax, Lo8(ctx.eax, old)}, {&X86Context::ebx, scope}, {&X86Context::esi, contexts},
                {&X86Context::edi, id}},
               {});
    }
    return scope;
}

// StreamMem_Free: each of the stream memory's slots checked (a debug break for a slot not in use, or one in use and
// marked in the second map), then its table freed. eax the slot count read last (Z_Free's when it ran), ecx the last
// slot's word index
void StreamMem_Free(uint32_t entry, uint32_t mem) {
    X86Context& ctx = *t_ctx;
    ctx.eax = at<uint32_t>(mem, 0x10);
    for (uint32_t i = 0; i < ctx.eax; ) {
        const uint32_t bit = 1u << (i & 0x1F);
        const uint32_t word = uint32_t(int32_t(i) >> 5);
        ctx.ecx = word;
        if ((at<uint32_t>(mem, word * 4) & bit) == 0 || (at<uint32_t>(mem, word * 4 + 8) & bit) != 0)
            CallAt(entry - 8, kBreakIfSet, {{&X86Context::eax, bit}, {&X86Context::esi, i}, {&X86Context::edi, mem}}, {});
        ctx.eax = at<uint32_t>(mem, 0x10);
        i++;
    }
    const uint32_t table = at<uint32_t>(mem, 0x18);
    if (table != 0) CallAt(entry - 8, kZFree, {}, {table});
}

// Com_Prefetch: for the read modes (0 and 2), a block of up to 0x1000 bytes touched one 0x20-byte line at a time (the
// reads only warm the cache, so nothing is read here). eax 0 for those modes, else mode - 2; ecx 0 after the loop
void Com_Prefetch(uint32_t mode) {
    X86Context& ctx = *t_ctx;
    if (mode != 0 && mode != 2) {
        ctx.eax = mode - 2;
        return;
    }
    ctx.eax = 0;
    ctx.ecx = 0;
}

// FS_FreePackList: each pack of the list freed with its hash table at +0x8c, following +0x90
void FS_FreePackList(uint32_t entry, uint32_t pack) {
    while (pack != 0) {
        const uint32_t hash = at<uint32_t>(pack, 0x8C), next = at<uint32_t>(pack, 0x90);
        CallAt(entry - 8, kZFree, {{&X86Context::eax, hash}}, {hash});
        CallAt(entry - 0x0C, kZFree, {}, {pack});
        pack = next;
    }
}

// Profile_ApplySkill: the skill cvars of the profile's difficulty (+0x20: 0, 1 or 2) set, the difficulty read again
// after each
void Profile_ApplySkill(uint32_t entry, uint32_t profile) {
    X86Context& ctx = *t_ctx;
    ctx.eax = at<uint32_t>(profile, 0x20);
    if (ctx.eax == 0) CallAt(entry, kSkillEasy, {}, {});
    if (at<uint32_t>(profile, 0x20) == 1) CallAt(entry, kSkillNormal, {}, {});
    if (at<uint32_t>(profile, 0x20) == 2) CallAt(entry, kSkillHard, {}, {});
}

}  // namespace decomp

using decomp::Arg;

// Stream_LoadAtrb: (name, data, size, zone): the anim trees relocated into their manager
DECOMP_FUNC(002AEB70) {
    const uint32_t manager = decomp::title_global<uint32_t>(decomp::kAnimTreeManager);
    decomp::CallAt(ctx.esp - 4, decomp::kRelocateAnimTrees, {{&X86Context::eax, manager}, {&X86Context::esi, Arg(ctx, 1)}},
                   {manager});
    decomp::ReturnCdecl(ctx);
}

// Stream_LoadDcg: (name, data, size, zone): the dcg relocated into its table at the zone
DECOMP_FUNC(002CABA0) {
    const uint32_t table = decomp::title_global<uint32_t>(decomp::kDcgTable);
    decomp::CallAt(ctx.esp, decomp::kRelocateDcg, {{&X86Context::eax, Arg(ctx, 1)}, {&X86Context::ecx, table}},
                   {table, Arg(ctx, 3)});
    decomp::ReturnCdecl(ctx);
}

// Stream_LoadCg: (name, data, size, zone): the world's collision tree loaded for the zone
DECOMP_FUNC(002D0D40) {
    decomp::CallAt(ctx.esp - 8, decomp::kLoadWorldTree,
                   {{&X86Context::eax, Arg(ctx, 3)}, {&X86Context::ebx, decomp::title_global<uint32_t>(decomp::kWorldTreeManager)},
                    {&X86Context::edi, Arg(ctx, 1)}},
                   {Arg(ctx, 3)});
    decomp::ReturnCdecl(ctx);
}

// MemContext_AllocOrHeap: the id in eax, the contexts in ecx, the tag in edi, the size in esi
DECOMP_FUNC(0028C560) {
    ctx.eax = decomp::MemContext_AllocOrHeap(ctx.esp, ctx.eax, ctx.ecx, ctx.edi, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// MemContextScope_Enter: the flag in al, the id in ecx, the scope on the stack (removed by the function)
DECOMP_FUNC(0028FCC0) {
    ctx.eax = decomp::MemContextScope_Enter(ctx.esp, Arg(ctx, 0), ctx.ecx, uint8_t(ctx.eax));
    ctx.esp += 8;
}

// StreamMem_Free: the stream memory in eax
DECOMP_FUNC(0028EF40) {
    decomp::StreamMem_Free(ctx.esp, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// ShortString_Printf: the 0x80-byte string in esi; the format and its arguments on the stack
DECOMP_FUNC(00013940) {
    decomp::FixedStr_Printf(ctx.esp, ctx.esi, 0x7F);
    decomp::ReturnCdecl(ctx);
}

// FixedStr64_Printf: the 0x40-byte string in esi; the format and its arguments on the stack
DECOMP_FUNC(00029680) {
    decomp::FixedStr_Printf(ctx.esp, ctx.esi, 0x3F);
    decomp::ReturnCdecl(ctx);
}

// Com_Prefetch: the mode in eax; the block and its size on the stack
DECOMP_FUNC(002939D0) {
    decomp::Com_Prefetch(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// FS_FreePackList: the first pack in eax
DECOMP_FUNC(00297950) {
    decomp::FS_FreePackList(ctx.esp, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// Profile_ApplySkill: the profile in esi
DECOMP_FUNC(003304F0) {
    decomp::Profile_ApplySkill(ctx.esp, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// zcalloc: (opaque, items, size): malloc of items * size
DECOMP_FUNC(0005AF00) {
    const uint32_t bytes = Arg(ctx, 1) * Arg(ctx, 2);
    decomp::CallAt(ctx.esp, decomp::kMalloc, {{&X86Context::eax, bytes}}, {bytes});
    decomp::ReturnCdecl(ctx);
}

// inflateInit_: (strm, version, stream_size): inflateInit2_ with a 15-bit window
DECOMP_FUNC(00058000) {
    const uint32_t strm = Arg(ctx, 0), version = Arg(ctx, 1), size = Arg(ctx, 2);
    decomp::CallAt(ctx.esp, decomp::kInflateInit2,
                   {{&X86Context::eax, size}, {&X86Context::ecx, version}, {&X86Context::edx, strm}},
                   {strm, 0x0F, version, size});
    decomp::ReturnCdecl(ctx);
}

// deflateInit_: (strm, level, version, stream_size): deflateInit2_ with deflate (8), a 15-bit window, memory level 8
// and the default strategy
DECOMP_FUNC(00059FE0) {
    const uint32_t strm = Arg(ctx, 0), level = Arg(ctx, 1), version = Arg(ctx, 2), size = Arg(ctx, 3);
    decomp::CallAt(ctx.esp, decomp::kDeflateInit2,
                   {{&X86Context::eax, strm}, {&X86Context::ecx, version}, {&X86Context::edx, level}},
                   {strm, level, 8, 0x0F, 8, 0, version, size});
    decomp::ReturnCdecl(ctx);
}
