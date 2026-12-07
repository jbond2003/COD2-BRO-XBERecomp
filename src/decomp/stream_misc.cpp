// The streaming system's smaller pieces: loaders of a zone's sprite groups, skeletons, animations, meshes, textures
// and fonts (each made in its zone), anim trees relocated and a zone's records turned back into offsets, a stream
// memory context's free blocks, a fixed string's base name, and a sound bank slot's copy.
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

// the game's esp for the calls of a function with a frame of its own, so its locals sit where the game's do
struct GameEsp {
    uint32_t saved;
    explicit GameEsp(uint32_t esp) : saved(t_ctx->esp) { t_ctx->esp = esp; }
    ~GameEsp() { t_ctx->esp = saved; }
    GameEsp(const GameEsp&) = delete;
    GameEsp& operator=(const GameEsp&) = delete;
};

constexpr uint32_t kRelocateTable = 0x00055B00;  // PtrTable_Relocate(ecx table; base), removing its argument
constexpr uint32_t kAssert = 0x00042460;         // the game's assert: int3 when the debug byte is set
constexpr uint32_t kZoneManager = 0x0095F638;

// the zone on top of a zone manager's stack of zones (count +0x374, entries +0x378): the last entry (the first when
// the count is 0 or less after the decrement); ecx and edx as the game's index masking leaves them
uint32_t ZoneStackTop(uint32_t mgr, uint32_t count_off, uint32_t& mask) {
    int32_t i = int32_t(at<uint32_t>(mgr, count_off)) - 1;
    mask = (i <= 0) ? 0u : 0xFFFFFFFFu;
    i &= int32_t(mask);
    return at<uint32_t>(mgr, count_off + 4 + uint32_t(i) * 4);
}

}  // namespace

// Stream_LoadSpg: a sprite group put in the first free one of the 32 entries (12 bytes from +4, -1 free) of its
// table: the slot and the group kept, the group's pointer table (+0x18) relocated against it. With none free the
// game asserts and writes through a null entry
void Stream_LoadSpg(uint32_t data, uint32_t slot) {
    X86Context& ctx = *t_ctx;
    const uint32_t table = title_global<uint32_t>(0x0095F564);
    uint32_t entry = 0;
    uint32_t i = 0;
    for (; int32_t(i) < 0x20; i++) {
        if (at<uint32_t>(table + 4 + i * 12, 0) == 0xFFFFFFFFu) break;
    }
    if (i < 0x20) {
        entry = table + 4 + i * 12;
    } else {
        CallScratch(kAssert, {{&X86Context::eax, i}, {&X86Context::ecx, table + 4 + i * 12}, {&X86Context::edx, table}},
                    {});
        entry = 0;
    }
    at<uint32_t>(entry, 0) = slot;
    at<uint32_t>(entry, 8) = data;
    const uint32_t ptrs = at<uint32_t>(data, 0x18) + data;
    at<uint32_t>(data, 0x18) = ptrs;
    ctx.eax = CallScratch(kRelocateTable, {{&X86Context::eax, data}, {&X86Context::ecx, ptrs}, {&X86Context::edx, ptrs}},
                          {data});
}

// MemContext_AddFreeBlock: a block handed to the context's free list (0x28c1c0, which may make a block record but answers 0);
// the record made is linked after the context's last block record (+0x490 the next) when there is one. The answer the
// new record (eax)
uint32_t MemContext_AddFreeBlock(uint32_t context, uint32_t block, uint32_t edx) {
    X86Context& ctx = *t_ctx;
    uint32_t last = 0;
    uint32_t ecx = ctx.ecx;
    if (at<uint32_t>(context, 0x8C)) last = ZoneStackTop(context, 0x8C, ecx);
    const uint32_t rec = CallScratch(0x0028C1C0, {{&X86Context::eax, block}, {&X86Context::ecx, ecx},
                                                  {&X86Context::edx, edx}, {&X86Context::esi, context},
                                                  {&X86Context::edi, last}}, {edx});
    if (rec && last) {
        ctx.ecx = at<uint32_t>(last, 0x490);
        at<uint32_t>(rec, 0x490) = ctx.ecx;
        at<uint32_t>(last, 0x490) = rec;
    }
    return rec;
}

// FixedStr512_BaseName: a path's base name (0x44500, into a 512-byte string on the stack) copied into the fixed
// string in esi (0x44370, its length word at +0x1fe); the answer esi
uint32_t FixedStr512_BaseName(uint32_t dst, uint32_t src, uint32_t arg, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t frame = entry - 0x208;
    GameEsp esp(frame);
    at<uint16_t>(frame, 0x206) = 0;
    at<uint8_t>(frame, 8) = 0;
    CallScratch(0x00044500, {{&X86Context::eax, frame + 4}, {&X86Context::ecx, frame + 8},
                             {&X86Context::edx, at<uint16_t>(src, 0x1FE)}},
                {frame + 8, frame + 4, src, at<uint16_t>(src, 0x1FE), arg});
    const uint32_t len = at<uint32_t>(frame, 4);
    at<uint16_t>(frame, 0x206) = uint16_t(len);
    CallScratch(0x00044370, {{&X86Context::eax, frame + 8}, {&X86Context::ecx, frame}, {&X86Context::edx, len & 0xFFFF}},
                {dst, frame, 0x1FE, frame + 8, len & 0xFFFF});
    const uint16_t n = at<uint16_t>(frame, 0);
    ctx.edx = (ctx.edx & 0xFFFF0000u) | n;
    at<uint16_t>(dst, 0x1FE) = n;
    return dst;
}


namespace {
// the zone a loader works in made current (esp the game's at the call): the loading flags (0x95f5d0, 0x95f5d1) set
// and the zone pushed on the zone manager's stack (0x28f6c0: the manager in esi, the zone in edi); the old flag byte
// is the answer, eax's low byte as the game's byte load leaves it
uint8_t ZoneBegin(uint32_t esp, uint32_t zone, uint32_t ebx, bool byte_in_ebx) {
    X86Context& ctx = *t_ctx;
    const uint8_t old = title_global<uint8_t>(0x0095F5D0);
    title_global<uint8_t>(0x0095F5D1) = 0;
    title_global<uint8_t>(0x0095F5D0) = 1;
    if (byte_in_ebx) ebx = (ebx & ~0xFFu) | old;
    GameEsp game(esp);
    CallScratch(0x0028F6C0, {{&X86Context::eax, (ctx.eax & ~0xFFu) | old}, {&X86Context::ebx, ebx},
                             {&X86Context::esi, title_global<uint32_t>(kZoneManager)}, {&X86Context::edi, zone}}, {});
    return old;
}

// the loader's zone popped again (0x28c690: the manager in edx) with the flag byte put back
void ZoneEnd(uint32_t esp, uint8_t old, std::initializer_list<RegArg> regs) {
    X86Context& ctx = *t_ctx;
    ctx.edx = title_global<uint32_t>(kZoneManager);
    title_global<uint8_t>(0x0095F5D1) = 0;
    title_global<uint8_t>(0x0095F5D0) = old;
    GameEsp game(esp);
    CallScratch(0x0028C690, regs, {});
}
}  // namespace

// Stream_LoadXbskel: a skeleton file loaded (0x8e130), in its zone when it has one (not -1). Without a zone the game
// reads a never-written byte of its frame for the flag byte it then does not use
void Stream_LoadXbskel(uint32_t data, uint32_t zone, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    uint32_t ebx = ctx.ebx;
    if (zone != 0xFFFFFFFFu) {
        ebx = (ebx & ~0xFFu) | ZoneBegin(entry - 0x14, zone, ebx, true);
    } else {
        ebx = (ebx & ~0xFFu) | at<uint8_t>(entry - 4, 0);
    }
    {
        GameEsp game(entry - 0x10);
        CallScratch(0x0008E130, {{&X86Context::eax, data}, {&X86Context::ebx, ebx}, {&X86Context::edi, zone}}, {data});
    }
    if (zone != 0xFFFFFFFFu) ZoneEnd(entry, uint8_t(ebx), {});
}

// Stream_LoadXbanim: an animation file loaded (0x8dbb0) under its name (0x28eeb0 into a string on the frame), the
// load counter 0x8d508c counted up; in its zone when it has one
void Stream_LoadXbanim(uint32_t name, uint32_t data, uint32_t zone, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    uint32_t ebx = ctx.ebx;
    if (zone != 0xFFFFFFFFu) {
        ebx = (ebx & ~0xFFu) | ZoneBegin(entry - 0x38, zone, ebx, true);
    } else {
        ebx = (ebx & ~0xFFu) | at<uint8_t>(entry - 0x24, 0);
    }
    const uint32_t buf = entry - 0x20;
    const uint32_t count = title_global<uint32_t>(0x008D508C) + 1;
    title_global<uint32_t>(0x008D508C) = count;
    {
        GameEsp game(entry - 0x34);
        CallScratch(0x0028EEB0, {{&X86Context::eax, name}, {&X86Context::ebx, ebx}, {&X86Context::ebp, zone},
                                 {&X86Context::edi, buf}}, {});
        CallScratch(0x0008DBB0, {{&X86Context::eax, data}, {&X86Context::ecx, buf}, {&X86Context::ebx, ebx},
                                 {&X86Context::ebp, zone}, {&X86Context::edi, buf}}, {buf, data});
    }
    if (zone != 0xFFFFFFFFu)
        ZoneEnd(entry - 0x34, uint8_t(ebx), {{&X86Context::ebx, ebx}, {&X86Context::ebp, zone}, {&X86Context::edi, buf}});
}

// Stream_LoadMeshFile: a mesh file loaded (0x68230) under its name after its data is made read only (0x1e76aa); its
// meshes (+0x138, linked by +0x38) flagged 0x1000000; in its zone when it has one
void Stream_LoadMeshFile(uint32_t name, uint32_t data, uint32_t size, uint32_t zone, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    if (zone != 0xFFFFFFFFu) {
        at<uint8_t>(entry - 0x24, 0) = title_global<uint8_t>(0x0095F5D0);
        ZoneBegin(entry - 0x34, zone, ctx.ebx, false);
    }
    const uint32_t buf = entry - 0x20;
    uint32_t mesh;
    {
        GameEsp game(entry - 0x34);
        CallScratch(0x0028EEB0, {{&X86Context::eax, name}, {&X86Context::ebp, zone}, {&X86Context::edi, buf}}, {});
        CallScratch(0x001E76AA, {{&X86Context::eax, size}, {&X86Context::esi, data}, {&X86Context::ebp, zone}, {&X86Context::edi, buf}},
                    {data, size, 0x400});
        const uint32_t file = CallScratch(0x00068230, {{&X86Context::ecx, buf}, {&X86Context::esi, data},
                                                       {&X86Context::ebp, zone}, {&X86Context::edi, buf}}, {buf, data});
        mesh = at<uint32_t>(file, 0x138);
    }
    ctx.eax = mesh;
    if (mesh) {
        ctx.ecx = 0x1000000;
        for (; mesh; mesh = at<uint32_t>(mesh, 0x38)) at<uint32_t>(mesh, 4) |= 0x1000000;
        ctx.eax = 0;
    }
    if (zone != 0xFFFFFFFFu) {
        const uint8_t old = at<uint8_t>(entry - 0x24, 0);
        ctx.edx = (ctx.edx & ~0xFFu) | old;
        ZoneEnd(entry - 0x28, old, {});
    }
}

// Stream_LoadTexture: a texture loaded (0x635a0) under its name (ebx; a name starting with the three characters at
// 0x83843c gets a 'p' first), the static default name string (0x98bc98) made once; in its zone when it has one
void Stream_LoadTexture(uint32_t zone_arg, uint32_t data, uint32_t zone, uint32_t slot, uint32_t name, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    if (zone != 0xFFFFFFFFu) {
        at<uint8_t>(entry - 0x24, 0) = title_global<uint8_t>(0x0095F5D0);
        ZoneBegin(entry - 0x34, zone, ctx.ebx, false);
    }
    const uint32_t buf = entry - 0x20;
    {
        GameEsp game(entry - 0x30);
        if (!CallScratch(0x001EEAF0, {{&X86Context::ebp, zone}}, {name, 0x0083843C, 3})) at<uint8_t>(name, 0) = 0x70;
        CallScratch(0x0028EEB0, {{&X86Context::eax, name}, {&X86Context::ebp, zone}, {&X86Context::edi, buf}}, {});
        if (!(title_global<uint32_t>(0x0098BCB8) & 1)) {
            title_global<uint32_t>(0x0098BCB8) |= 1;
            CallScratch(0x00011060, {{&X86Context::ecx, 0x0098BC98}, {&X86Context::ebp, zone}, {&X86Context::edi, buf}},
                        {0x00838434});
        }
        CallScratch(0x000635A0, {{&X86Context::eax, buf}, {&X86Context::ecx, zone_arg}, {&X86Context::edx, slot},
                                 {&X86Context::ebp, zone}, {&X86Context::edi, buf}}, {buf, slot, zone_arg, data});
    }
    if (zone != 0xFFFFFFFFu) {
        const uint8_t old = at<uint8_t>(entry - 0x24, 0);
        ctx.ecx = (ctx.ecx & ~0xFFu) | old;
        ZoneEnd(entry - 0x28, old, {});
    }
}

// Stream_RegisterFont: a font file loaded (0x658f0) under the zone's name (ebx; 0x28eeb0 into a string on the frame)
// and kept in the texture manager's record of its slot (0x24f20); its name (31 characters) found among the 8 font
// names (0x30f2b0), the font put in that table slot (0x95f8d4) marked loaded (0x95f90c)
uint32_t Stream_RegisterFont(uint32_t manager, uint32_t data, uint32_t slot, uint32_t zone, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t frame = entry - 0x48;
    GameEsp game(frame);
    const uint32_t buf = frame + 8;
    CallScratch(0x0028EEB0, {{&X86Context::eax, zone}, {&X86Context::edi, buf}}, {});
    const uint32_t font = CallScratch(0x000658F0, {{&X86Context::eax, data}, {&X86Context::ecx, buf}, {&X86Context::edi, buf}},
                                      {buf, data});
    if (!font) return 0;
    const uint32_t rec = at<uint32_t>(manager + slot * 4, 0x5C);
    const uint32_t ptr = CallScratch(0x00024F20, {{&X86Context::eax, frame + 0xC}, {&X86Context::ecx, at<uint32_t>(frame, 8)}, {&X86Context::edx, manager},
                                                  {&X86Context::esi, font}, {&X86Context::edi, rec}}, {});
    at<uint32_t>(ptr, 0) = font;
    const uint32_t name = frame + 0x28;
    CallScratch(0x001EED80, {{&X86Context::eax, ptr}, {&X86Context::ecx, name}, {&X86Context::esi, font},
                             {&X86Context::edi, rec}}, {name, zone, 0x1F});
    at<uint8_t>(frame, 0x47) = 0;
    const uint32_t i = CallScratch(0x0030F2B0, {{&X86Context::eax, name}, {&X86Context::esi, font}, {&X86Context::edi, rec}},
                                   {1});
    if (i != 8) {
        title_global<uint32_t>(0x0095F8D4 + i * 4) = font;
        title_global<uint8_t>(0x0095F90C + i) = 1;
    }
    return i;
}

// Stream_RelocateAnimTrees: an anim tree file (esi): its table (+8) relocated, the file kept at +4 of the given
// record, and every tree's (12 bytes from +4: count +4, nodes +8) nodes (0x38 bytes) given clear +0x24 and +0x28
void Stream_RelocateAnimTrees(uint32_t file, uint32_t rec) {
    X86Context& ctx = *t_ctx;
    const uint32_t table = at<uint32_t>(file, 8) + file;
    at<uint32_t>(file, 8) = table;
    CallScratch(kRelocateTable, {{&X86Context::ecx, table}, {&X86Context::edx, table}}, {file});
    ctx.eax = rec;
    at<uint32_t>(rec, 4) = file;
    ctx.ecx = at<uint32_t>(file, 0);
    for (uint32_t i = 0; i < ctx.ecx; i++) {
        const uint32_t tree = at<uint32_t>(file, 4) + i * 12;
        ctx.edx = tree;
        ctx.eax = at<uint32_t>(tree, 4);
        ctx.ecx = 0;
        for (; ctx.ecx < ctx.eax; ctx.ecx++) {
            const uint32_t node = ctx.ecx * 0x38 + at<uint32_t>(tree, 8);
            at<uint32_t>(node, 0x28) = 0;
            at<uint32_t>(node, 0x24) = 0;
            ctx.eax = at<uint32_t>(tree, 4);
        }
        ctx.ecx = at<uint32_t>(file, 0);
    }
}

// Stream_UnrelocateZone: a zone's records (count +0xc, 0x18 bytes from +8) turned back into offsets from the zone:
// each record's entries (count the word +0xe, 0x14 bytes from +0x14; their second pointer kept 0 when 0) and its two
// pointers +0x10 and +0x14, then the records' own pointer. eax and ecx the count of records
void Stream_UnrelocateZone(uint32_t zone) {
    X86Context& ctx = *t_ctx;
    uint32_t k = 0;
    if (at<uint32_t>(zone, 0x0C)) {
        do {
            const uint32_t rec = at<uint32_t>(zone, 8) + k * 0x18;
            for (int32_t n = 0; n < int32_t(at<uint16_t>(rec, 0x0E)); n++) {
                const uint32_t e = at<uint32_t>(rec, 0x14) + uint32_t(n) * 0x14;
                at<uint32_t>(e, 0) = at<uint32_t>(e, 0) - zone;
                uint32_t p = at<uint32_t>(e, 4);
                p = p ? p - zone : 0;
                ctx.edx = p;
                at<uint32_t>(e, 4) = p;
            }
            at<uint32_t>(rec, 0x10) = at<uint32_t>(rec, 0x10) - zone;
            at<uint32_t>(rec, 0x14) = at<uint32_t>(rec, 0x14) - zone;
            k++;
        } while (k < at<uint32_t>(zone, 0x0C));
    }
    at<uint32_t>(zone, 8) = at<uint32_t>(zone, 8) - zone;
    ctx.eax = k;
    ctx.ecx = k;
}

}  // namespace decomp

// the loaders' arguments on the stack: the zone, the file's data, its size and its slot
DECOMP_FUNC(002B7010) {
    decomp::Stream_LoadSpg(decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// the context in eax, a value in edx (pushed for the callee), the block on the stack (the function pops it)
DECOMP_FUNC(0028D860) {
    ctx.eax = decomp::MemContext_AddFreeBlock(ctx.eax, decomp::Arg(ctx, 0), ctx.edx);
    ctx.esp += 8;
}

// the source in eax, the destination in esi, one more argument on the stack (the function pops it)
DECOMP_FUNC(00025330) {
    ctx.eax = decomp::FixedStr512_BaseName(ctx.esi, ctx.eax, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}

// SoundBankSlot_Copy: a 0x84-byte slot copied (eax the destination, ecx the source), word by word
DECOMP_FUNC(0001F740) {
    for (uint32_t i = 0; i < 0x80; i += 4) {
        ctx.edx = decomp::at<uint32_t>(ctx.ecx, i);
        decomp::at<uint32_t>(ctx.eax, i) = ctx.edx;
    }
    ctx.ecx = decomp::at<uint32_t>(ctx.ecx, 0x80);
    decomp::at<uint32_t>(ctx.eax, 0x80) = ctx.ecx;
    decomp::ReturnCdecl(ctx);
}

// the loaders' arguments on the stack: the zone, the file's data, its size and its slot (the zone they are loaded
// in, or -1)
DECOMP_FUNC(002907F0) {
    decomp::Stream_LoadXbskel(decomp::Arg(ctx, 1), decomp::Arg(ctx, 3), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00290760) {
    decomp::Stream_LoadXbanim(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 3), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00290920) {
    decomp::Stream_LoadMeshFile(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the name in ebx, four arguments on the stack (the third the zone)
DECOMP_FUNC(00290860) {
    using decomp::Arg;
    decomp::Stream_LoadTexture(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), ctx.ebx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the zone in ebx; the texture manager, the font's data and its slot on the stack (the function pops them)
DECOMP_FUNC(0028FBE0) {
    using decomp::Arg;
    ctx.eax = decomp::Stream_RegisterFont(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.ebx, ctx.esp);
    ctx.esp += 16;
}

// the file in esi, the record on the stack (the function pops it)
DECOMP_FUNC(002AEAB0) {
    decomp::Stream_RelocateAnimTrees(ctx.esi, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the zone in esi
DECOMP_FUNC(00024B90) {
    decomp::Stream_UnrelocateZone(ctx.esi);
    decomp::ReturnCdecl(ctx);
}
