// The streaming system's loaders of a zone's small files: each file's offsets turned into addresses (relocated
// against the file's own start), its pointer table fixed up, its parts resolved and the file put in its manager's
// slot; and the zone list file (.fli), the bounding boxes (.zbb), the font (.fdf) and the path (.zpth) handed on.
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

constexpr uint32_t kRelocateTable = 0x00055B00;  // PtrTable_Relocate(ecx table; base), removing its argument
uint32_t Reloc(uint32_t data, uint32_t off) {
    const uint32_t v = at<uint32_t>(data, off) + data;
    at<uint32_t>(data, off) = v;
    return v;
}

// a file whose pointer table's offset is at +off: the table relocated against the file
void RelocateTable(uint32_t data, uint32_t off) {
    const uint32_t table = Reloc(data, off);
    CallScratch(kRelocateTable, {{&X86Context::ecx, table}}, {data});
}

}  // namespace

// Stream_LoadLgrid: a light grid's four offsets relocated, the grid put in its manager's slot. eax the grid, ecx
// the slot, edx the manager
void Stream_LoadLgrid(uint32_t data, uint32_t slot) {
    X86Context& ctx = *t_ctx;
    Reloc(data, 0x00);
    Reloc(data, 0x08);
    Reloc(data, 0x10);
    Reloc(data, 0x18);
    ctx.edx = title_global<uint32_t>(0x0095F6A0);
    ctx.ecx = slot;
    at<uint32_t>(ctx.edx, 4 + slot * 4) = data;
    ctx.eax = data;
}

// a file with a pointer table at +0x18 put in slot +4 of a manager (Stream_LoadAitb, Stream_LoadDb). eax the slot
void Stream_LoadTabled(uint32_t manager_va, uint32_t data, uint32_t slot) {
    const uint32_t manager = title_global<uint32_t>(manager_va);
    RelocateTable(data, 0x18);
    t_ctx->eax = slot;
    at<uint32_t>(manager, 4 + slot * 4) = data;
}

// Stream_LoadIb: an index buffer (pointer table at +0xe8) put in the texture manager's slot +0x5c. eax the slot
void Stream_LoadIb(uint32_t data, uint32_t slot) {
    const uint32_t manager = title_global<uint32_t>(0x0095F630);
    RelocateTable(data, 0xE8);
    t_ctx->eax = slot;
    at<uint32_t>(manager, 0x5C + slot * 4) = data;
}

// Stream_LoadBmips: the mip bank (pointer table at +0x14) given its slot (+8) and made the texture manager's
// (+0x58). eax the slot
void Stream_LoadBmips(uint32_t data, uint32_t slot) {
    const uint32_t manager = title_global<uint32_t>(0x0095F630);
    RelocateTable(data, 0x14);
    t_ctx->eax = slot;
    at<uint32_t>(data, 0x08) = slot;
    at<uint32_t>(manager, 0x58) = data;
}

// Stream_LoadLpth: a path file's four offsets relocated; a type 9 file is made the game's level path (+0x194 of
// the level) and the level's path set up. eax the file (or the setup's result), ecx its type, edx the last offset
void Stream_LoadLpth(uint32_t data) {
    X86Context& ctx = *t_ctx;
    Reloc(data, 0x14);
    Reloc(data, 0x10);
    Reloc(data, 0x18);
    ctx.edx = Reloc(data, 0x1C);
    ctx.ecx = at<uint32_t>(data, 0);
    ctx.eax = data;
    if (ctx.ecx == 9) {
        const uint32_t level = title_global<uint32_t>(0x0095F4F4);
        at<uint32_t>(level, 0x194) = data;
        CallScratch(0x002C0B80, {{&X86Context::eax, data}, {&X86Context::esi, level}}, {});
    }
}

// Stream_LoadXmb: a model's table (+0x18) relocated, its parts resolved (Stream_ResolveXmbParts, the model in ebx),
// the model put in its manager's slot
void Stream_LoadXmb(uint32_t data, uint32_t slot) {
    const uint32_t manager = title_global<uint32_t>(0x0095F6AC);
    const uint32_t table = Reloc(data, 0x18);
    CallScratch(kRelocateTable, {{&X86Context::ecx, table}, {&X86Context::edx, table}}, {data});
    CallScratch(0x0023CFB0, {{&X86Context::ebx, data}, {&X86Context::esi, manager}, {&X86Context::edi, slot}}, {slot});
    at<uint32_t>(manager, 4 + slot * 4) = data;
}

// Stream_LoadXmpb: a skinned model's table (+0x18) relocated, its skeletons resolved (Stream_ResolveXmpbSkeletons),
// the model put in its manager's slot
void Stream_LoadXmpb(uint32_t data, uint32_t slot) {
    const uint32_t manager = title_global<uint32_t>(0x0095F6B0);
    const uint32_t table = Reloc(data, 0x18);
    CallScratch(kRelocateTable, {{&X86Context::ecx, table}, {&X86Context::ebx, table}, {&X86Context::esi, data},
                                 {&X86Context::edi, manager}}, {data});
    CallScratch(0x00241D00, {{&X86Context::ebx, slot}, {&X86Context::esi, data}, {&X86Context::edi, manager}},
                {data, slot});
    at<uint32_t>(manager, 4 + slot * 4) = data;
}

}  // namespace decomp

// the loaders' arguments on the stack: the zone, the file's data, its size and its slot

DECOMP_FUNC(0028D0E0) {
    decomp::Stream_LoadLgrid(decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0028D120) {
    decomp::Stream_LoadTabled(0x0095F718, decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// Stream_LoadFli: the list file read for the zone manager (Pak_ParseFli: the file in eax, the zone manager in ecx)
DECOMP_FUNC(0028E030) {
    decomp::CallScratch(0x0028CBD0, {{&X86Context::eax, decomp::Arg(ctx, 1)},
                                     {&X86Context::ecx, decomp::title_global<uint32_t>(0x0095F638)}}, {});
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0028EE20) {
    decomp::Stream_LoadTabled(0x0095F5A8, decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0028EE50) {
    decomp::Stream_LoadIb(decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0028EE80) {
    decomp::Stream_LoadBmips(decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// Stream_LoadFdf: the font registered with the texture manager (Stream_RegisterFont, the zone in ebx)
DECOMP_FUNC(0028FC60) {
    using decomp::Arg;
    ctx.eax = decomp::CallScratch(0x0028FBE0, {{&X86Context::eax, Arg(ctx, 3)}, {&X86Context::ecx, Arg(ctx, 1)}, {&X86Context::edx, decomp::title_global<uint32_t>(0x0095F630)}, {&X86Context::ebx, Arg(ctx, 0)}},
                                  {decomp::title_global<uint32_t>(0x0095F630), Arg(ctx, 1), Arg(ctx, 3)});
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002906F0) {
    decomp::Stream_LoadLpth(decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00290730) {
    decomp::Stream_LoadXmb(decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// Stream_LoadZpth: the zone's path file handed to the level (0x2c6030: the file in eax, the size in ebx)
DECOMP_FUNC(00290DF0) {
    using decomp::Arg;
    decomp::CallScratch(0x002C6030, {{&X86Context::eax, Arg(ctx, 0)}, {&X86Context::ebx, Arg(ctx, 1)}},
                        {decomp::title_global<uint32_t>(0x0095F4F4)});
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00291300) {
    decomp::Stream_LoadXmpb(decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// Stream_LoadZbb: the zone's bounding boxes parsed (Stream_ParseZbb, removing its arguments)
DECOMP_FUNC(00291920) {
    using decomp::Arg;
    ctx.eax = decomp::CallScratch(0x00291610, {{&X86Context::eax, Arg(ctx, 3)}, {&X86Context::ecx, Arg(ctx, 1)}, {&X86Context::edx, decomp::title_global<uint32_t>(0x0095F640)}}, {decomp::title_global<uint32_t>(0x0095F640), Arg(ctx, 1), Arg(ctx, 3)});
    decomp::ReturnCdecl(ctx);
}

// Stream_LoadCfgstr and Stream_LoadDlg: config strings and dialogs, a pointer table at +0x18, put in their managers'
// slots
DECOMP_FUNC(00298570) {
    decomp::Stream_LoadTabled(0x0095F5D4, decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00299250) {
    decomp::Stream_LoadTabled(0x0095F5AC, decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}
