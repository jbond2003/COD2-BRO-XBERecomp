// The server (Q3's sv_*.c): the game module's frames and shutdown, the skill settings, the clip handles of entities,
// the world sectors and area queries, configstrings, and server commands to and from the client. The game
// module is a VM record at 0x0095f50c (gvm), called through VM_Call (0x002a84e0, the record in edx); 0x00927e8c is
// the server static.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {

constexpr uint32_t kGvm = 0x0095F50C;          // the game module's VM record
constexpr uint32_t kServerStatic = 0x00927E8C;
constexpr uint32_t kVmCall = 0x002A84E0;       // VM_Call(edx vm; command, arguments...)
constexpr uint32_t kCvarSet = 0x0029C030;      // Cvar_Set2(name, value, force)
constexpr uint32_t kVa = 0x002A93D0;           // va(format, ...)
constexpr uint32_t kComError = 0x002938F0;     // Com_Error(level, format, ...)
constexpr uint32_t kStrncpy = 0x001EED80;      // the C library's strncpy
constexpr uint32_t kGameFrameSeq = 0x0093FC28; // counts the game module's frames (never 0)
constexpr uint32_t kInGameCall = 0x0095F510;   // 1 while the server runs a game module frame
constexpr uint32_t kSendServerCommand = 0x002BFD10;
constexpr uint32_t kConfigstrings = 0x00964CE0; // the 0x400 configstrings' records (the text at +6)
constexpr uint32_t kPercentS = 0x0082DDD4;      // "%s"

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

// words the game pushes (its saved registers) before the calls in a scope, so those calls run at the game's esp
struct GuestPush {
    uint32_t entry;
    GuestPush(std::initializer_list<uint32_t> words) : entry(t_ctx->esp) {
        for (uint32_t w : words) {
            t_ctx->esp -= 4;
            kernel::W32(t_ctx->esp, w);
        }
    }
    ~GuestPush() { t_ctx->esp = entry; }
    GuestPush(const GuestPush&) = delete;
    GuestPush& operator=(const GuestPush&) = delete;
};

// the game module's frame count stepped (0 skipped) and the in-game-call flag set
void BeginGameCall() {
    uint32_t& seq = title_global<uint32_t>(kGameFrameSeq);
    if (++seq == 0) seq = 1;
    title_global<uint32_t>(kInGameCall) = 1;
}

}  // namespace

// SV_EndGameFrame: with a server static, VM_Call(gvm, 0x15), SV_SendClientMessages (0x002e4750, the static in
// ebx), 0x0092f548 = 0. eax as the game leaves it
uint32_t SV_EndGameFrame() {
    if (!title_global<uint32_t>(kServerStatic)) return 0;
    // the game saves ebx first: VM_Call sees it above its command, and SV_SendClientMessages runs below it
    struct EspGuard {
        uint32_t entry = t_ctx->esp;
        ~EspGuard() { t_ctx->esp = entry; }
    } keep;
    t_ctx->esp -= 4;
    at<uint32_t>(t_ctx->esp, 0) = t_ctx->ebx;
    CallReg(&X86Context::edx, title_global<uint32_t>(kGvm), kVmCall, {0x15});
    const uint32_t r = CallReg(&X86Context::ebx, title_global<uint32_t>(kServerStatic), 0x002E4750, {});
    title_global<uint32_t>(0x0092F548) = 0;
    return r;
}

// the skill settings: g_player_maxhealth (0x00832ff8) and g_gameskill (0x00832fec, va("%i") 0x008325b8), and
// 0x0082c89c set to "2" while the 0x0093f800 cvar is on. eax as the game leaves it
static uint32_t SetSkill(uint32_t health, uint32_t skill) {
    Call(kCvarSet, {0x00832FF8, health, 1});
    uint32_t r = Call(kCvarSet, {0x00832FEC, Call(kVa, {0x008325B8, skill}), 1});
    r = title_global<uint32_t>(0x0093F800);
    if (at<uint32_t>(r, 0x20)) r = Call(kCvarSet, {0x0082C89C, Call(kVa, {0x008325B8, 2}), 1});
    return r;
}

// SV_ClipHandleForEntity: the entity's clip model (+0xdc), else the temporary box model of its bounds (+0xe0
// mins, +0xf0 maxs, contents +0x134; a capsule when +0xd4 has 0x200)
uint32_t SV_ClipHandleForEntity(uint32_t ent) {
    const uint32_t model = at<uint32_t>(ent, 0xDC);
    if (model) return model;
    const uint32_t capsule = (at<uint32_t>(ent, 0xD4) & 0x200) ? 1u : 0u;
    return CallRegs(0x002CCC50, {{&X86Context::eax, ent + 0xF0}, {&X86Context::edx, capsule}},
                    {ent + 0xE0, at<uint32_t>(ent, 0x134)});
}

// SV_RunGameFrame: the game module's frame (G_RunFrame 0x00274660) run for time with the in-game-call flag set; eax
// as G_RunFrame leaves it
uint32_t SV_RunGameFrame(uint32_t time) {
    BeginGameCall();
    const uint32_t r = CallScratch(0x00274660, {}, {time});
    title_global<uint32_t>(kInGameCall) = 0;
    return r;
}

// SV_GameRestartFrame: the game module told of a restart (VM_Call 8 with arg and 0x00964cd0) under the in-game-call
// flag, then asked for its restart state (VM_Call 0x13, kept at 0x0092f094 and returned). The game's second call
// finds the first call's arguments still on the stack after its own
uint32_t SV_GameRestartFrame(uint32_t arg) {
    BeginGameCall();
    const uint32_t vm = title_global<uint32_t>(kGvm);
    const uint32_t time = title_global<uint32_t>(0x00964CD0);
    CallReg(&X86Context::edx, vm, kVmCall, {8, arg, time});
    title_global<uint32_t>(kInGameCall) = 0;
    const uint32_t r = CallReg(&X86Context::edx, title_global<uint32_t>(kGvm), kVmCall, {0x13, 8, arg, time});
    title_global<uint32_t>(0x0092F094) = r;
    return r;
}

// SV_ShutdownGameProgs: with a game module, VM_Call(gvm, 1, 0), its record cleared (Com_Memset 0x8c bytes) and
// 0x0095f514 and gvm set to 0; eax as the game leaves it (the caller's eax when there is none)
uint32_t SV_ShutdownGameProgs(uint32_t eax) {
    if (!title_global<uint32_t>(kGvm)) return eax;
    CallReg(&X86Context::edx, title_global<uint32_t>(kGvm), kVmCall, {1, 0});
    // the clear's arguments are pushed above the VM_Call's, which the game removes together after
    const uint32_t r = CallScratch(0x002971A0, {}, {title_global<uint32_t>(kGvm), 0, 0x8C, 1, 0});
    title_global<uint32_t>(0x0095F514) = 0;
    title_global<uint32_t>(kGvm) = 0;
    return r;
}

// SV_UpdateInfoConfigstrings: 0x002ab560(1), then the server info (Cvar_InfoString 0x00299630 of the cvars with flag
// 4) into configstring 0 and the system info (Cvar_InfoString_Big 0x002995f0, flag 8) into configstring 1
// (SV_SetConfigstring 0x002bfd80) when 0x009403ec (cvar_modifiedFlags) has those flags, each flag cleared after;
// then VM_Call(gvm, 0xa, arg). eax as VM_Call leaves it
uint32_t SV_UpdateInfoConfigstrings(uint32_t arg) {
    Call(0x002AB560, {1});
    uint32_t& modified = title_global<uint32_t>(0x009403EC);
    if (title_global<uint8_t>(0x009403EC) & 4) {
        Call(0x002BFD80, {0, CallReg(&X86Context::edi, 4, 0x00299630, {})});
        modified &= ~4u;
    }
    if (title_global<uint8_t>(0x009403EC) & 8) {
        Call(0x002BFD80, {1, CallReg(&X86Context::edi, 8, 0x002995F0, {})});
        modified &= ~8u;
    }
    return CallReg(&X86Context::edx, title_global<uint32_t>(kGvm), kVmCall, {0x0A, arg});
}

// SV_GetConfigstring: configstring index (0 to 0x3ff) copied into buffer, at most size - 1 characters and a 0 (from
// a null text when it is not set); errors (Com_Error) for a size below 1 or an index out of range. eax as strncpy
// leaves it
uint32_t SV_GetConfigstring(int32_t index, int32_t size, uint32_t buffer) {
    if (size < 1) Call(kComError, {1, 0x00832D58, uint32_t(size)});
    if (index < 0 || index >= 0x400) Call(kComError, {1, 0x00832D34, uint32_t(index)});
    const uint32_t cs = title_global<uint32_t>(kConfigstrings + uint32_t(index) * 4);
    const uint32_t r = CallScratch(kStrncpy, {}, {buffer, cs ? cs + 6 : 0u, uint32_t(size - 1)});
    at<uint8_t>(buffer, uint32_t(size - 1)) = 0;
    return r;
}

// SV_SendServerCommand: the command printed (vsprintf 0x001eea95) into a 0x800-byte buffer on the stack and added to
// the client's reliable commands (SV_AddServerCommand 0x002af3d0, the client in eax, its sequence +0x18 stepped and
// taken modulo 0x40); a null client sends it to the server static's client when that is active (its +0 is 1).
// entry is the game's esp at the call (the format and its arguments above it). eax as the game leaves it
uint32_t SV_SendServerCommand(uint32_t client, uint32_t entry) {
    struct EspGuard {
        uint32_t esp = t_ctx->esp;
        ~EspGuard() { t_ctx->esp = esp; }
    } keep;
    t_ctx->esp = entry - 0x800;
    const uint32_t buffer = t_ctx->esp;
    CallScratch(0x001EEA95, {}, {buffer, kernel::R32(entry + 4), entry + 8});
    if (!client) {
        client = title_global<uint32_t>(kServerStatic);
        if (at<uint32_t>(client, 0) != 1) return client;
    }
    const uint32_t seq = at<uint32_t>(client, 0x18) + 1;
    at<uint32_t>(client, 0x18) = seq;
    return CallScratch(0x002AF3D0, {{&X86Context::eax, client}}, {seq & 0x3F, buffer});
}

// SV_GameSendServerCommand: text sent ("%s") to every client for client number 0, else to the client the handle
// names (index the low 12 bits, below 0x540, in the table at 0x0097a968 of {client, serial}, serial the high bits)
// when that client's +0x23c is set; that send goes to the server static's client. eax as the game leaves it
uint32_t SV_GameSendServerCommand(uint32_t text, uint32_t handle) {
    X86Context& c = *t_ctx;
    GuestPush saved({c.esi});
    if (handle == 0) return CallScratch(kSendServerCommand, {{&X86Context::esi, 0}}, {kPercentS, text});
    const uint32_t index = handle & 0xFFF;
    uint32_t client = 0;
    if (int32_t(index) < 0x540 && (handle >> 12) == title_global<uint32_t>(0x0097A96C + index * 8))
        client = title_global<uint32_t>(0x0097A968 + index * 8);
    const uint32_t active = at<uint32_t>(client, 0x23C);
    if (!active) return active;
    return CallScratch(kSendServerCommand, {{&X86Context::esi, title_global<uint32_t>(kServerStatic)}},
                       {kPercentS, text});
}

// SV_ClientCommand: a client's command read from the message (its sequence, MSG_ReadLong, and its text,
// MSG_ReadString); when the sequence is newer than the client's last (+0x60), the game module runs it in single
// player (0x00964cd4 = 2: Cmd_TokenizeString 0x002aa8b0, then VM_Call(gvm, 5, client number +0x164)), and the
// sequence and text (+0x64, 0x100 bytes, Com_sprintf "%s") are kept. Returns 1
uint32_t SV_ClientCommand(uint32_t msg, uint32_t client) {
    X86Context& c = *t_ctx;
    GuestPush saved({c.ebx, c.esi, c.edi});
    const uint32_t seq = CallEax(0x002AA5B0, msg, {});
    const uint32_t s = CallReg(&X86Context::edi, msg, 0x002AA4F0, {});
    if (int32_t(at<uint32_t>(client, 0x60)) >= int32_t(seq)) return 1;
    if (title_global<uint32_t>(0x00964CD4) == 2) {
        GuestPush arg({0});  // Cmd_TokenizeString's argument, left on the stack under VM_Call's
        CallEax(0x002AA8B0, s, {});
        CallReg(&X86Context::edx, title_global<uint32_t>(kGvm), kVmCall, {5, at<uint32_t>(client, 0x164)});
    }
    at<uint32_t>(client, 0x60) = seq;
    CallRegs(0x002A9460, {{&X86Context::ebx, seq}, {&X86Context::esi, 0x100}, {&X86Context::edi, client + 0x64}},
             {kPercentS, s});
    return 1;
}

// SV_AllocSector: a world sector taken from the free list (0x00935688, linked through +0x18) for the box mins to
// maxs: split on its longer axis (x unless y is at least as long; +0) at the box's middle (+0xc, the sum times 0.5),
// its entity lists (+0x1c, +0x20) set to the empty node 0x0093568c. None (0) when the list is empty or that side is
// not longer than 0x0083ebf4. ecx as the game leaves it
uint32_t SV_AllocSector(uint32_t mins, uint32_t maxs) {
    X86Context& c = *t_ctx;
    const uint32_t sector = title_global<uint32_t>(0x00935688);
    if (!sector) return 0;
    float size[2];
    size[0] = at<float>(maxs, 0) - at<float>(mins, 0);
    size[1] = at<float>(maxs, 4) - at<float>(mins, 4);
    const uint32_t axis = size[1] >= size[0] ? 1u : 0u;  // comiss: an unordered compare takes x
    c.ecx = axis;
    for (int i = 1; i < 4; i++) c.xmm[1].u[i] = 0;  // movss loads
    c.xmm[1].f[0] = size[1];
    for (int i = 1; i < 4; i++) c.xmm[0].u[i] = 0;
    c.xmm[0].f[0] = g(0x0083EBF4);
    if (g(0x0083EBF4) >= size[axis]) return 0;
    title_global<uint32_t>(0x00935688) = at<uint32_t>(sector, 0x18);
    at<uint32_t>(sector, 0) = axis;
    float dist = at<float>(mins, axis * 4) + at<float>(maxs, axis * 4);
    dist = dist * g(0x0083EB24);
    at<float>(sector, 0x0C) = dist;
    c.xmm[0].f[0] = dist;
    c.ecx = 0x0093568C;
    at<uint32_t>(sector, 0x1C) = 0x0093568C;
    at<uint32_t>(sector, 0x20) = 0x0093568C;
    return sector;
}

// SV_AreaEntities: the entities in the box mins to maxs (4 floats each) whose contents match contentmask, at most
// maxcount into list, gathered by SV_AreaEntities_r (0x002c72e0) from the sector tree at 0x00935664; returns their
// count. The query record is 16-aligned on the stack: mins +0x10, maxs +0x20, list +0x30, count +0x34, maxcount
// +0x38, contentmask +0x3c
uint32_t SV_AreaEntities(uint32_t mins, uint32_t maxs, uint32_t list, uint32_t maxcount, uint32_t contentmask) {
    GuestArray<uint32_t, 0x10> parms({});
    const uint32_t p = parms.addr();
    for (uint32_t i = 0; i < 4; i++) {
        at<uint32_t>(p, 0x10 + i * 4) = at<uint32_t>(mins, i * 4);
        at<uint32_t>(p, 0x20 + i * 4) = at<uint32_t>(maxs, i * 4);
    }
    at<uint32_t>(p, 0x30) = list;
    at<uint32_t>(p, 0x34) = 0;
    at<uint32_t>(p, 0x38) = maxcount;
    at<uint32_t>(p, 0x3C) = contentmask;
    Call(0x002C72E0, {0x00935664, p});
    return at<uint32_t>(p, 0x34);
}

}  // namespace decomp

DECOMP_FUNC(002E6D80) {
    ctx.eax = decomp::SV_EndGameFrame();
    decomp::ReturnCdecl(ctx);
}

// easy, medium, hard
DECOMP_FUNC(002C5140) {
    ctx.eax = decomp::SetSkill(0x00832FE0, 2);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C51A0) {
    ctx.eax = decomp::SetSkill(0x00832FE4, 1);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C5200) {
    ctx.eax = decomp::SetSkill(0x0083300C, 0);
    decomp::ReturnCdecl(ctx);
}

// the entity in ecx
DECOMP_FUNC(002CF830) {
    ctx.eax = decomp::SV_ClipHandleForEntity(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the time on the stack
DECOMP_FUNC(002F2E40) {
    ctx.eax = decomp::SV_RunGameFrame(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the argument in ecx
DECOMP_FUNC(002A86E0) {
    ctx.eax = decomp::SV_GameRestartFrame(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002AF5E0) {
    ctx.eax = decomp::SV_ShutdownGameProgs(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the argument on the stack
DECOMP_FUNC(002C4E50) {
    ctx.eax = decomp::SV_UpdateInfoConfigstrings(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the index in eax, the size in esi, the buffer in edi
DECOMP_FUNC(002B8390) {
    ctx.eax = decomp::SV_GetConfigstring(int32_t(ctx.eax), int32_t(ctx.esi), ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the client in esi, the format and its arguments on the stack
DECOMP_FUNC(002BFD10) {
    ctx.eax = decomp::SV_SendServerCommand(ctx.esi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the text in eax, the client handle on the stack
DECOMP_FUNC(002BFFD0) {
    ctx.eax = decomp::SV_GameSendServerCommand(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the message in eax, the client in ecx
DECOMP_FUNC(002C0040) {
    ctx.eax = decomp::SV_ClientCommand(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the mins in esi, the maxs in edx
DECOMP_FUNC(002AAE40) {
    ctx.eax = decomp::SV_AllocSector(ctx.esi, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the mins in ecx, the maxs in eax, the list, its size and the content mask on the stack
DECOMP_FUNC(002CC400) {
    using decomp::Arg;
    ctx.eax = decomp::SV_AreaEntities(ctx.ecx, ctx.eax, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}
