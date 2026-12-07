// The server (Q3's sv_*.c): the game module's frames and shutdown, the skill settings, the clip handles of entities,
// the world sectors (made, split) and area queries, configstrings, and server commands to and from the client. The game
// module is a VM record at 0x0095f50c (gvm), called through VM_Call (0x002a84e0, the record in edx); 0x00927e8c is
// the server static. Also a segment tested against a box, and a client's snapshot frames allocated and freed.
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

// SV_ClearAcknowledgedCommands: a client's reliable commands (texts +0xc, lengths +0x10, 0x40 of them) cleared
// back from the one before its sequence (+0x1c) until the sequence's own slot or an empty one: each text's bytes
// zeroed and its pointer and length set to 0. Nothing when the client has none (+4). eax as the game leaves it
uint32_t SV_ClearAcknowledgedCommands(uint32_t client) {
    if (!at<uint32_t>(client, 4)) return 0;
    const uint32_t seq = at<uint32_t>(client, 0x1C);
    const int32_t stop = int32_t(seq & 0x3F);
    int32_t i = int32_t((seq - 1) & 0x3F);
    uint32_t texts = at<uint32_t>(client, 0x0C);
    uint32_t text = at<uint32_t>(texts, uint32_t(i) * 4);
    while (text) {
        const uint32_t len = at<uint32_t>(at<uint32_t>(client, 0x10), uint32_t(i) * 4);
        for (uint32_t n = 0; n < len; n++) at<uint8_t>(text, n) = 0;
        texts = at<uint32_t>(client, 0x0C);
        at<uint32_t>(texts, uint32_t(i) * 4) = 0;
        at<uint32_t>(at<uint32_t>(client, 0x10), uint32_t(i) * 4) = 0;
        if (--i < 0) i = 0x3F;
        if (i == stop) break;
        texts = at<uint32_t>(client, 0x0C);
        text = at<uint32_t>(texts, uint32_t(i) * 4);
    }
    return texts;
}

// SV_WriteSnapshotToClient: the snapshot written to the message (data +4, its write count +0xc): the byte 7, the
// game module's restart state (VM_Call(gvm, 0x13), 4 bytes, low first) and the byte at 0x00927e88. eax the last
// byte's place, as the game leaves it
uint32_t SV_WriteSnapshotToClient(uint32_t msg) {
    auto put = [&](uint8_t b) {
        const uint32_t n = at<uint32_t>(msg, 0x0C);
        at<uint8_t>(at<uint32_t>(msg, 4), n) = b;
        at<uint32_t>(msg, 0x0C) = n + 1;
        return n;
    };
    put(7);
    const uint32_t state = CallReg(&X86Context::edx, title_global<uint32_t>(kGvm), kVmCall, {0x13});
    put(uint8_t(state));
    put(uint8_t(state >> 8));
    put(uint8_t(state >> 16));
    put(uint8_t(state >> 24));
    return put(title_global<uint8_t>(0x00927E88));
}

// SV_SetBrushModel: an entity's brush model by its index (+6, a word): none for 0, the world's (0x0095f504) for
// 0x1fe and 0x1ff, else the index looked up in the model handle +0x220 (or the level's, 0x0095f638 +0x34, for -1)
// by 0x002afb10 (the table 0x0095f500 in ebx); its bounds (CM_ModelBounds 0x002b2790) become the entity's mins
// +0xe0 and maxs +0xf0, the model +0xdc, the contents +0x134 -1, then SV_LinkEntity (0x002d7fe0, the entity in edi).
// The index is a word, so the game's error for a negative one never runs. eax as SV_LinkEntity leaves it
uint32_t SV_SetBrushModel(uint32_t ent) {
    uint32_t handle = at<uint32_t>(ent, 0x220);
    const uint32_t index = at<uint16_t>(ent, 6);
    if (handle == 0xFFFFFFFFu) handle = at<uint32_t>(title_global<uint32_t>(0x0095F638), 0x34);
    uint32_t model;
    if (index == 0) model = 0;
    else if (index == 0x1FF || index == 0x1FE) model = title_global<uint32_t>(0x0095F504);
    else
        model = CallRegs(0x002AFB10, {{&X86Context::ebx, title_global<uint32_t>(0x0095F500)},
                                      {&X86Context::ecx, handle}, {&X86Context::eax, index}}, {});
    CallRegs(0x002B2790, {{&X86Context::eax, ent + 0xF0}, {&X86Context::ecx, ent + 0xE0}, {&X86Context::edx, model}},
             {});
    at<uint32_t>(ent, 0xDC) = model;
    at<uint32_t>(ent, 0x134) = 0xFFFFFFFFu;
    return CallScratch(0x002D7FE0, {{&X86Context::edi, ent}}, {});
}

// SV_UnlinkEntity: an entity taken out of its world sector's list (+0xdc the sector, +0xe0 the next entity; the
// sector's list +0x10). A sector left with no entities, no static models (+0x14) and two empty children (+0x1c, +0x20
// the empty node 0x0093568c) goes back on the free list (0x00935688, through +0x18) and its parent's link to it is
// made empty, up the tree while that holds; then the contents (+8) of every sector up from there are recomputed: its
// children's contents or'ed with its entities' (+0x64). eax 0 at the end, as the game leaves it
uint32_t SV_UnlinkEntity(uint32_t ent) {
    constexpr uint32_t kEmpty = 0x0093568C;
    uint32_t sector = at<uint32_t>(ent, 0xDC);
    if (!sector) return 0;
    at<uint32_t>(ent, 0xDC) = 0;
    uint32_t e = at<uint32_t>(sector, 0x10);
    if (e == ent) {
        at<uint32_t>(sector, 0x10) = at<uint32_t>(ent, 0xE0);
    } else {
        for (; e; e = at<uint32_t>(e, 0xE0)) {
            if (at<uint32_t>(e, 0xE0) == ent) {
                at<uint32_t>(e, 0xE0) = at<uint32_t>(ent, 0xE0);
                break;
            }
        }
    }
    if (!at<uint32_t>(sector, 0x10)) {
        for (;;) {
            if (at<uint32_t>(sector, 0x14) || at<uint32_t>(sector, 0x1C) != kEmpty ||
                at<uint32_t>(sector, 0x20) != kEmpty)
                break;
            const uint32_t parent = at<uint32_t>(sector, 0x18);
            at<uint32_t>(sector, 8) = 0;
            if (!parent) break;
            at<uint32_t>(sector, 0x18) = title_global<uint32_t>(0x00935688);
            title_global<uint32_t>(0x00935688) = sector;
            if (at<uint32_t>(parent, 0x1C) == sector) at<uint32_t>(parent, 0x1C) = kEmpty;
            else at<uint32_t>(parent, 0x20) = kEmpty;
            const uint32_t list = at<uint32_t>(parent, 0x10);
            sector = parent;
            if (list) break;
        }
    }
    X86Context& c = *t_ctx;
    do {
        uint32_t contents = 0;
        if (const uint32_t a = at<uint32_t>(sector, 0x1C)) contents = at<uint32_t>(a, 8);
        if (const uint32_t b = at<uint32_t>(sector, 0x20)) contents |= at<uint32_t>(b, 8);
        for (uint32_t x = at<uint32_t>(sector, 0x10); x; x = at<uint32_t>(x, 0xE0)) contents |= at<uint32_t>(x, 0x64);
        at<uint32_t>(sector, 8) = contents;
        c.edx = contents;
        sector = at<uint32_t>(sector, 0x18);
    } while (sector);
    return 0;
}

// SV_LinkStaticModelToSector: a static model linked into the world sector that holds it (its list +0x14, the
// model's next +0xdc), walking down from the root sector (0x00935664) while the model's bounds (mins +0xa0, maxs
// +0xac) lie on one side of a sector's split (axis +0, distance +0xc): every sector passed gets the model's contents
// (+0x68 then +0x40) or'ed into its own (+4), and the world's bounds in x and y (0x0095f6b8 +0x64 mins, +0x70 maxs)
// are cut down to the side taken. Then 0x002b1f70 (the sector in edi) gets those mins and maxs. eax as it leaves it
uint32_t SV_LinkStaticModelToSector(uint32_t model) {
    constexpr uint32_t kEmpty = 0x0093568C;
    const uint32_t world = title_global<uint32_t>(0x0095F6B8);
    const uint32_t contents = at<uint32_t>(at<uint32_t>(model, 0x68), 0x40);
    // maxs x, y then mins x, y, as the game's frame holds them
    GuestArray<float, 4> box({at<float>(world, 0x70), at<float>(world, 0x74), at<float>(world, 0x64),
                              at<float>(world, 0x68)});
    const uint32_t maxs = box.addr(), mins = box.addr() + 8;
    uint32_t sector = 0x00935664;
    for (;;) {
        at<uint32_t>(sector, 4) |= contents;
        const float dist = at<float>(sector, 0x0C);
        const uint32_t axis = at<uint32_t>(sector, 0);
        uint32_t next;
        if (at<float>(model, 0xA0 + axis * 4) > dist) {
            at<float>(mins, axis * 4) = dist;
            next = at<uint32_t>(sector, 0x1C);
        } else if (dist > at<float>(model, 0xAC + axis * 4)) {
            at<float>(maxs, axis * 4) = dist;
            next = at<uint32_t>(sector, 0x20);
        } else {
            break;
        }
        if (next == kEmpty) break;
        sector = next;
    }
    at<uint32_t>(model, 0xDC) = at<uint32_t>(sector, 0x14);
    at<uint32_t>(sector, 0x14) = model;
    return CallReg(&X86Context::edi, sector, 0x002B1F70, {mins, maxs});
}

// SV_UpdateServerCommandsToClient: the reliable commands the client has not acknowledged (+0x1c) up to its last
// (+0x18) written to the message: for each the byte 5, its sequence (4 bytes, low first) and its text
// (MSG_WriteString 0x002b1b60, the string in eax and the message in ebx; the text +0xc of its slot modulo 0x40, or
// the empty string at 0x008fef0c when the client has no commands +4 or the slot's length +0x10 is 0); then the last
// sent (+0x20) is the last. eax as the game leaves it
uint32_t SV_UpdateServerCommandsToClient(uint32_t msg, uint32_t client) {
    uint32_t i = at<uint32_t>(client, 0x1C) + 1;
    if (int32_t(i) > int32_t(at<uint32_t>(client, 0x18))) {
        at<uint32_t>(client, 0x20) = at<uint32_t>(client, 0x18);
        return i;
    }
    X86Context& c = *t_ctx;
    GuestPush saved({i, c.ebx, c.ebp, c.edi});  // the sequence's slot and the saved registers
    const uint32_t none = title_global<uint32_t>(0x008FEF0C);
    auto put = [&](uint8_t b) {
        const uint32_t n = at<uint32_t>(msg, 0x0C);
        at<uint8_t>(at<uint32_t>(msg, 4), n) = b;
        at<uint32_t>(msg, 0x0C) = n + 1;
    };
    do {
        put(5);
        put(uint8_t(i));
        put(uint8_t(i >> 8));
        put(uint8_t(i >> 16));
        put(uint8_t(i >> 24));
        const uint32_t slot = i & 0x3F;
        uint32_t text = none;
        if (at<uint32_t>(client, 4) && at<uint32_t>(at<uint32_t>(client, 0x10), slot * 4))
            text = at<uint32_t>(at<uint32_t>(client, 0x0C), slot * 4);
        CallRegs(0x002B1B60, {{&X86Context::eax, text}, {&X86Context::ebx, msg}, {&X86Context::ebp, none}}, {});
        i++;
    } while (int32_t(i) <= int32_t(at<uint32_t>(client, 0x18)));
    const uint32_t last = at<uint32_t>(client, 0x18);
    at<uint32_t>(client, 0x20) = last;
    return last;
}

// SV_BuildClientSnapshot: the client's entity (the handle +0x164: index the low 12 bits, below 0x540, in the table
// at 0x0097a968 of {entity, serial}) has its player state (+0x23c, 0x520 bytes) copied into the client (+0x170);
// an error (Com_Error) when that state has no +0x7c. Its eye (origin +0, +4, +8 plus the view height +0xac) goes
// through 0x002d9cc0 (the eye in esi, the lean +0x4c in xmm1, the z in xmm0, +0xa0, 16 and 20 on the stack), then the
// entities seen from it are gathered (0x002c1060, eax 0, the eye in edx) and sent (0x002c4c50) for the entity's
// +0x224. eax as the game leaves it (the index when there is no entity)
uint32_t SV_BuildClientSnapshot(uint32_t client) {
    X86Context& c = *t_ctx;
    const uint32_t handle = at<uint32_t>(client, 0x164);
    const uint32_t index = handle & 0xFFF;
    if (int32_t(index) >= 0x540) return index;
    if ((handle >> 12) != title_global<uint32_t>(0x0097A96C + index * 8)) return index;
    const uint32_t ent = title_global<uint32_t>(0x0097A968 + index * 8);
    if (!ent) return index;
    const uint32_t ps = at<uint32_t>(ent, 0x23C);
    const uint32_t copy = client + 0x170;
    for (uint32_t i = 0; i < 0x148; i++) at<uint32_t>(copy, i * 4) = at<uint32_t>(ps, i * 4);
    if (!at<uint32_t>(copy, 0x7C)) Call(kComError, {1, 0x00832B64});
    // the game's frame: 12 bytes for the eye, then the saved esi and ebx
    struct EspGuard {
        uint32_t esp = t_ctx->esp;
        ~EspGuard() { t_ctx->esp = esp; }
    } keep;
    const uint32_t entry = c.esp;
    const uint32_t eye = entry - 0x0C;
    kernel::W32(entry - 0x10, c.esi);
    kernel::W32(entry - 0x14, c.ebx);
    c.esp = entry - 0x14;
    at<float>(eye, 0) = at<float>(copy, 0);
    at<float>(eye, 4) = at<float>(copy, 4);
    const float z = at<float>(copy, 0xAC) + at<float>(copy, 8);
    at<float>(eye, 8) = z;
    c.xmm[1].f[0] = at<float>(copy, 0x4C);
    for (int i = 1; i < 4; i++) c.xmm[1].u[i] = 0;
    c.xmm[0].f[0] = z;
    for (int i = 1; i < 4; i++) c.xmm[0].u[i] = 0;
    const uint32_t lean = at<uint32_t>(copy, 0xA0);
    CallRegs(0x002D9CC0, {{&X86Context::esi, eye}, {&X86Context::ecx, lean}, {&X86Context::eax, copy},
                          {&X86Context::ebx, ent}, {&X86Context::edx, client}},
             {lean, 0x41800000, 0x41A00000});
    const uint32_t other = at<uint32_t>(ent, 0x224);
    kernel::W32(entry - 0x18, other);  // its slot stays for both calls
    c.esp = entry - 0x18;
    const uint32_t list = CallRegs(0x002C1060, {{&X86Context::eax, 0}, {&X86Context::edx, eye}, {&X86Context::esi, eye},
                                                {&X86Context::ebx, other}}, {});
    // the game calls on with the same argument slot, as the first call left it
    return CallRegs(0x002C4C50, {{&X86Context::edx, list}, {&X86Context::esi, eye}, {&X86Context::ebx, other}}, {});
}

// SV_SendClientMessages: the client's snapshot built (SV_BuildClientSnapshot 0x002e02c0, the client in edx) and its
// message made in a zeroed 0x800-byte buffer on the stack (the record: +0 0, +4 the buffer, +8 0x800, +0xc the size,
// +0x10 0, +0x14 the client's +0x60): that value (4 bytes), the reliable commands (0x002b80f0), the snapshot header
// (0x002af350) and the byte 8; 0x0093e6b8 = 0x00947b0c, then the message sent through the client's netchan (+0x690,
// 0x002b1480, with the size and the buffer). The frame is the game's: 8-aligned below the saved ebp, 0x820 bytes, then
// the saved esi and edi. eax as the game leaves it
uint32_t SV_SendClientMessages(uint32_t client) {
    X86Context& c = *t_ctx;
    struct EspGuard {
        uint32_t esp = t_ctx->esp;
        ~EspGuard() { t_ctx->esp = esp; }
    } keep;
    const uint32_t entry = c.esp;
    kernel::W32(entry - 4, c.ebp);
    const uint32_t frame = ((entry - 4) & ~7u) - 0x820 - 8;
    kernel::W32(frame + 4, c.esi);
    kernel::W32(frame, c.edi);
    c.esp = frame;
    const uint32_t ebp = entry - 4;  // the game's frame pointer while it calls
    CallRegs(0x002E02C0, {{&X86Context::edx, client}, {&X86Context::ebp, ebp}}, {});
    const uint32_t msg = frame + 0x0C;
    const uint32_t buffer = frame + 0x28;
    at<uint32_t>(msg, 0) = 0;
    at<uint32_t>(msg, 4) = 0;
    at<uint32_t>(msg, 8) = 0;
    at<uint32_t>(msg, 4) = buffer;
    at<uint32_t>(msg, 0x10) = 0;
    for (uint32_t i = 0; i < 0x800; i += 4) at<uint32_t>(buffer, i) = 0;
    const uint32_t seq = at<uint32_t>(client, 0x60);
    at<uint8_t>(buffer, 0) = uint8_t(seq);
    at<uint8_t>(buffer, 1) = uint8_t(seq >> 8);
    at<uint32_t>(msg, 0x14) = seq;
    at<uint8_t>(buffer, 2) = uint8_t(seq >> 16);
    at<uint8_t>(buffer, 3) = uint8_t(seq >> 24);
    at<uint32_t>(msg, 8) = 0x800;
    at<uint32_t>(msg, 0x0C) = 4;
    CallRegs(0x002B80F0, {{&X86Context::eax, msg}, {&X86Context::esi, client}, {&X86Context::ebx, client},
                          {&X86Context::ebp, ebp}}, {});
    CallRegs(0x002AF350, {{&X86Context::esi, msg}, {&X86Context::ebx, client}, {&X86Context::ebp, ebp}}, {});
    const uint32_t data = at<uint32_t>(msg, 4);
    const uint32_t size = at<uint32_t>(msg, 0x0C);
    at<uint8_t>(data, size) = 8;
    title_global<uint32_t>(0x0093E6B8) = title_global<uint32_t>(0x00947B0C);
    return CallRegs(0x002B1480, {{&X86Context::eax, client + 0x690}, {&X86Context::ebx, client}, {&X86Context::ebp, ebp}},
                    {size + 1, data});
}

// SV_AreaEntities_r: the entities of a sector and the sectors below it gathered into the query record (see
// SV_AreaEntities) when their contents (+8 a sector's, +0x64 an entity's) meet its mask (+0x3c): an entity whose
// bounds (+0x30 mins, +0x40 maxs) overlap the query's box, every one of x, y and z by more than 0x0082e3c0 (packed:
// the larger of the two gaps compared below it), has its number (+0x154) added to the list until it is full; then
// the child +0x1c when the box reaches above the split (axis +0, distance +0xc), and the child +0x20 when it reaches
// below, by a loop
void SV_AreaEntities_r(uint32_t node, uint32_t parms) {
    const uint32_t mask = at<uint32_t>(parms, 0x3C);
    if (!(mask & at<uint32_t>(node, 8))) return;
    for (;;) {
        for (uint32_t e = at<uint32_t>(node, 0x10); e; e = at<uint32_t>(e, 0xE0)) {
            if (!(at<uint32_t>(e, 0x64) & at<uint32_t>(parms, 0x3C))) continue;
            uint32_t lanes = 0;
            for (uint32_t i = 0; i < 3; i++) {
                const float above = at<float>(e, 0x30 + i * 4) - at<float>(parms, 0x20 + i * 4);
                const float below = at<float>(parms, 0x10 + i * 4) - at<float>(e, 0x40 + i * 4);
                const float gap = below > above ? below : above;  // maxps: the second operand unless the first is greater
                if (gap < title_global<float>(0x0082E3C0 + i * 4)) lanes |= 1u << i;
            }
            if (lanes != 7) continue;
            const uint32_t count = at<uint32_t>(parms, 0x34);
            if (count == at<uint32_t>(parms, 0x38)) return;
            at<uint32_t>(at<uint32_t>(parms, 0x30), count * 4) = at<uint32_t>(e, 0x154);
            at<uint32_t>(parms, 0x34) = count + 1;
        }
        const uint32_t axis = at<uint32_t>(node, 0);
        if (at<float>(parms, 0x20 + axis * 4) > at<float>(node, 0x0C)) SV_AreaEntities_r(at<uint32_t>(node, 0x1C), parms);
        const uint32_t axis2 = at<uint32_t>(node, 0);
        if (!(at<float>(node, 0x0C) > at<float>(parms, 0x10 + axis2 * 4))) return;
        node = at<uint32_t>(node, 0x20);
        if (!(at<uint32_t>(node, 8) & at<uint32_t>(parms, 0x3C))) return;
    }
}

// SV_PointContents: the world's contents at a point (CM_PointContents 0x002cc480, the point in eax, model 0 in ecx)
// or'ed with those of every entity there but passEntityNum (SV_AreaEntities 0x002cc400 into a zeroed list of 0x540 on
// the stack; each entity's clip model or a temporary box, as in SV_ClipHandleForEntity, then
// CM_TransformedPointContents 0x002db500: origin +0x140 in eax, angles +0x150 in edx, the model in ebx, the point on
// the stack), masked by contentmask. The frame is the game's (8-aligned below the saved ebp, 0x150c bytes, then the
// saved ebx, esi, edi; the list at +0x18). ecx the mask, as the game leaves it
uint32_t SV_PointContents(uint32_t p, uint32_t passEntityNum, uint32_t contentmask) {
    X86Context& c = *t_ctx;
    struct EspGuard {
        uint32_t esp = t_ctx->esp;
        ~EspGuard() { t_ctx->esp = esp; }
    } keep;
    const uint32_t entry = c.esp;
    const uint32_t ebp = entry - 4;
    kernel::W32(ebp, c.ebp);
    const uint32_t frame = (ebp & ~7u) - 0x150C - 12;
    kernel::W32(frame + 8, c.ebx);
    kernel::W32(frame + 4, c.esi);
    kernel::W32(frame, c.edi);
    c.esp = frame;
    const uint32_t list = frame + 0x18;
    for (uint32_t i = 0; i < 0x540; i++) at<uint32_t>(list, i * 4) = 0;
    uint32_t contents =
        CallRegs(0x002CC480, {{&X86Context::eax, p}, {&X86Context::ecx, 0}, {&X86Context::edi, p}, {&X86Context::ebp, ebp}}, {});
    const int32_t num = int32_t(CallRegs(0x002CC400, {{&X86Context::eax, p}, {&X86Context::ecx, p}, {&X86Context::edi, p},
                                                      {&X86Context::ebp, ebp}},
                                         {list, 0x540, contentmask}));
    for (int32_t i = 0; i < num; i++) {
        const uint32_t handle = at<uint32_t>(list, uint32_t(i) * 4);
        if (handle == passEntityNum) continue;
        const uint32_t index = handle & 0xFFF;
        uint32_t ent = 0;
        if (int32_t(index) < 0x540 && (handle >> 12) == title_global<uint32_t>(0x0097A96C + index * 8))
            ent = title_global<uint32_t>(0x0097A968 + index * 8);
        uint32_t model = at<uint32_t>(ent, 0xDC);
        if (!model) {
            const uint32_t capsule = (at<uint32_t>(ent, 0xD4) & 0x200) ? 1u : 0u;
            model = CallRegs(0x002CCC50, {{&X86Context::eax, ent + 0xF0}, {&X86Context::edx, capsule},
                                          {&X86Context::esi, ent}, {&X86Context::edi, p}, {&X86Context::ebp, ebp}},
                             {ent + 0xE0, at<uint32_t>(ent, 0x134)});
        }
        contents |= CallRegs(0x002DB500, {{&X86Context::eax, ent + 0x140}, {&X86Context::edx, ent + 0x150},
                                          {&X86Context::ebx, model}, {&X86Context::esi, ent}, {&X86Context::edi, p},
                                          {&X86Context::ebp, ebp}},
                             {p});
    }
    c.ecx = contentmask;
    return contents & contentmask;
}

// SV_LinkToSector: an entity linked into the world sector that holds its box (mins, maxs), walking down from the
// root sector (0x00935664) while the box lies on one side of a sector's split (axis +0, distance +0xc): every
// sector passed gets the entity's contents (+0x64) or'ed into its own (+8), and the world's bounds in x and y
// (0x0095f6b8 +0x64 mins, +0x70 maxs) are cut down to the side taken. When the entity is already in that sector
// (+0xdc) and its linked contents (+0x134) hold no bits beyond the new ones, only the contents and the box's x and y
// (+0x138 mins, +0x140 maxs) are kept; in another sector it is unlinked (SV_UnlinkEntity 0x002aacb0) and the walk
// starts over; else it goes first in the sector's list (+0x10, the entity's next +0xe0), the contents and box are
// kept and 0x002b1f70 (the sector in edi) gets the cut-down bounds. The frame is the game's (0x10 bytes of bounds,
// maxs then mins, then the saved ebx, ebp, edi). eax as the game leaves it
uint32_t SV_LinkToSector(uint32_t ent, uint32_t mins, uint32_t maxs) {
    constexpr uint32_t kEmpty = 0x0093568C;
    X86Context& c = *t_ctx;
    struct EspGuard {
        uint32_t esp = t_ctx->esp;
        ~EspGuard() { t_ctx->esp = esp; }
    } keep;
    const uint32_t entry = c.esp;
    const uint32_t box_maxs = entry - 0x10, box_mins = entry - 8;
    kernel::W32(entry - 0x14, c.ebx);
    kernel::W32(entry - 0x18, c.ebp);
    kernel::W32(entry - 0x1C, c.edi);
    c.esp = entry - 0x1C;
    const uint32_t contents = at<uint32_t>(ent, 0x64);
    auto keep_box = [&]() {
        at<uint32_t>(ent, 0x134) = contents;
        at<uint32_t>(ent, 0x138) = at<uint32_t>(mins, 0);
        at<uint32_t>(ent, 0x13C) = at<uint32_t>(mins, 4);
        at<uint32_t>(ent, 0x140) = at<uint32_t>(maxs, 0);
        at<uint32_t>(ent, 0x144) = at<uint32_t>(maxs, 4);
    };
    for (;;) {
        const uint32_t world = title_global<uint32_t>(0x0095F6B8);
        at<float>(box_mins, 0) = at<float>(world, 0x64);
        at<float>(box_mins, 4) = at<float>(world, 0x68);
        at<float>(box_maxs, 0) = at<float>(world, 0x70);
        at<float>(box_maxs, 4) = at<float>(world, 0x74);
        uint32_t sector = 0x00935664;
        for (;;) {
            at<uint32_t>(sector, 8) |= contents;
            const float dist = at<float>(sector, 0x0C);
            for (int i = 1; i < 4; i++) c.xmm[0].u[i] = 0;
            c.xmm[0].f[0] = dist;
            const uint32_t axis = at<uint32_t>(sector, 0);
            uint32_t next;
            if (at<float>(mins, axis * 4) > dist) {
                at<float>(box_mins, axis * 4) = dist;
                next = at<uint32_t>(sector, 0x1C);
            } else if (dist > at<float>(maxs, axis * 4)) {
                at<float>(box_maxs, axis * 4) = dist;
                next = at<uint32_t>(sector, 0x20);
            } else {
                if (sector == at<uint32_t>(ent, 0xDC) && !(~contents & at<uint32_t>(ent, 0x134))) {
                    keep_box();
                    c.ecx = at<uint32_t>(maxs, 4);
                    return at<uint32_t>(maxs, 0);
                }
                break;
            }
            if (next == kEmpty) break;
            sector = next;
        }
        const uint32_t current = at<uint32_t>(ent, 0xDC);
        if (current) {
            if (sector == current && !(~contents & at<uint32_t>(ent, 0x134))) {
                keep_box();
                return CallRegs(0x002B1F70, {{&X86Context::edi, sector}, {&X86Context::ebx, contents},
                                             {&X86Context::ebp, mins}},
                                {box_mins, box_maxs});
            }
            CallRegs(0x002AACB0, {{&X86Context::eax, ent}, {&X86Context::edi, sector}, {&X86Context::ebx, contents},
                                  {&X86Context::ebp, mins}},
                     {});
            continue;
        }
        at<uint32_t>(ent, 0xDC) = sector;
        at<uint32_t>(ent, 0xE0) = at<uint32_t>(sector, 0x10);
        at<uint32_t>(sector, 0x10) = ent;
        keep_box();
        return CallRegs(0x002B1F70, {{&X86Context::edi, sector}, {&X86Context::ebx, contents}, {&X86Context::ebp, mins}},
                        {box_mins, box_maxs});
    }
}

// SegmentMissesBounds: whether the segment from start (esi) to end misses the box [mins (eax), maxs (edi)]: each
// axis clips the entry and exit fractions, first against mins with its distances times 0x0083eb34, then against maxs
// (times 1); true as soon as both ends lie outside one plane or the entry passes the exit. The exit fraction starts
// as the caller's xmm4. The bounds go through the aligned frame; ecx, edx and xmm0 to xmm7 as the game leaves them
uint32_t SegmentMissesBounds(X86Context& ctx, uint32_t mins, uint32_t maxs, uint32_t start, uint32_t esp0) {
    X86Xmm* x = ctx.xmm;
    auto ss = [&](int r, float v) {
        x[r].f[0] = v;
        x[r].u[1] = x[r].u[2] = x[r].u[3] = 0;
    };
    at<uint32_t>(esp0, -4) = ctx.ebp;
    const uint32_t p = ((esp0 - 4) & ~15u) - 0x10;  // the bounds being clipped against
    const uint32_t end = at<uint32_t>(esp0, 4);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(p, i * 4) = at<uint32_t>(mins, i * 4);
    for (int i = 0; i < 4; i++) x[6].u[i] = 0;
    ss(5, g(0x0083EB34));
    ss(7, g(0x0083EC68));
    x[3] = x[6];
    ctx.edx = end - start;
    for (;;) {
        for (uint32_t i = 0; i < 3; i++) {
            ss(1, at<float>(start, i * 4));
            x[1].f[0] = x[1].f[0] - at<float>(p, i * 4);
            ctx.ecx = start + i * 4;
            ss(0, at<float>(end, i * 4));
            x[0].f[0] = x[0].f[0] - at<float>(p, i * 4);
            x[0].f[0] = x[0].f[0] * x[5].f[0];
            const bool out_end = x[0].f[0] > x[6].f[0];
            x[1].f[0] = x[1].f[0] * x[5].f[0];
            const bool out_start = x[1].f[0] > x[6].f[0];
            if (out_end) {
                if (out_start) return 1;
                x[2] = x[0];
                x[2].f[0] = x[2].f[0] - x[1].f[0];
                x[1] = x[2];
                x[0].f[0] = x[0].f[0] - x[7].f[0];
                x[1].f[0] = x[1].f[0] * x[3].f[0];
                if (!(x[0].f[0] > x[1].f[0])) continue;
                x[0].f[0] = x[0].f[0] / x[2].f[0];
                x[3] = x[0];
            } else {
                if (!out_start) continue;
                x[2] = x[0];
                x[2].f[0] = x[2].f[0] - x[1].f[0];
                x[1] = x[2];
                x[1].f[0] = x[1].f[0] * x[4].f[0];
                if (!(x[0].f[0] > x[1].f[0])) continue;
                x[0].f[0] = x[0].f[0] / x[2].f[0];
                x[4] = x[0];
            }
            if (x[3].f[0] >= x[4].f[0]) return 1;
        }
        ss(0, g(0x0083EB20));
        if (x[5].f[0] == x[0].f[0]) return 0;
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(p, i * 4) = at<uint32_t>(maxs, i * 4);
        x[5] = x[0];
    }
}


// SV_SplitSector: a world sector (edi: axis +0, split +0xc, entities +0x10 linked by +0xe0, static models +0x14
// linked by +0xdc, children +0x1c/+0x20, the empty node 0x0093568c for none) whose box is mins to maxs, split: each
// entity wholly above the split (its absmin +0x138 by axis) or below it (absmax +0x140) moved into that child (made
// from the free list as SV_AllocSector does it, the parent kept at the child's +0x18), the child's contents (+8)
// taking the entity's (+0x64); then the static models likewise (bounds +0xa0, +0xac; children made by SV_AllocSector;
// the child's +4 taking the model's contents, its record +0x68's +0x40). Stops when no child can be made. eax, ecx,
// edx and xmm0..xmm4 as the game leaves them
void SV_SplitSector(uint32_t node, uint32_t mins, uint32_t maxs) {
    X86Context& c = *t_ctx;
    const uint32_t axis = at<uint32_t>(node, 0);
    c.eax = axis;
    c.edx = at<uint32_t>(node, 0x10);
    const float dist = at<float>(node, 0xC);
    auto ss = [&](int r, float v) {
        c.xmm[r].f[0] = v;
        c.xmm[r].u[1] = c.xmm[r].u[2] = c.xmm[r].u[3] = 0;
    };
    ss(2, dist);
    uint32_t prev = 0;
    if (c.edx) {
        ss(3, g(0x0083EBF4));
        ss(4, g(0x0083EB24));
    }
    while (c.edx) {
        const uint32_t ent = c.edx;
        uint32_t side;
        c.xmm[0].f[0] = at<float>(ent, axis * 4 + 0x138);
        for (int i = 1; i < 4; i++) c.xmm[0].u[i] = 0;
        if (c.xmm[0].f[0] > dist) side = 0x1C;
        else if (dist > at<float>(ent, axis * 4 + 0x140)) side = 0x20;
        else {
            prev = ent;
            c.edx = at<uint32_t>(ent, 0xE0);
            continue;
        }
        c.eax = at<uint32_t>(node, side);
        if (c.eax == 0x0093568C) {
            // the child made in place (SV_AllocSector inlined)
            c.eax = title_global<uint32_t>(0x00935688);
            if (!c.eax) return;
            const float sx = at<float>(maxs, 0) - at<float>(mins, 0);
            const float sy = at<float>(maxs, 4) - at<float>(mins, 4);
            ss(0, sx);
            ss(1, sy);
            c.ecx = sy >= sx ? 1u : 0u;
            if (c.xmm[3].f[0] >= (c.ecx ? sy : sx)) return;
            title_global<uint32_t>(0x00935688) = at<uint32_t>(c.eax, 0x18);
            at<uint32_t>(c.eax, 0) = c.ecx;
            float mid = at<float>(mins, c.ecx * 4) + at<float>(maxs, c.ecx * 4);
            mid = mid * c.xmm[4].f[0];
            c.xmm[0].f[0] = mid;
            at<float>(c.eax, 0xC) = mid;
            c.ecx = 0x0093568C;
            at<uint32_t>(c.eax, 0x1C) = 0x0093568C;
            at<uint32_t>(c.eax, 0x20) = 0x0093568C;
            at<uint32_t>(node, side) = c.eax;
            at<uint32_t>(c.eax, 0x18) = node;
        }
        const uint32_t child = c.eax;
        c.ecx = at<uint32_t>(ent, 0xE0);
        at<uint32_t>(ent, 0xDC) = child;
        at<uint32_t>(ent, 0xE0) = at<uint32_t>(child, 0x10);
        at<uint32_t>(child, 0x10) = ent;
        at<uint32_t>(child, 8) |= at<uint32_t>(ent, 0x64);
        if (!prev) at<uint32_t>(node, 0x10) = c.ecx;
        else at<uint32_t>(prev, 0xE0) = c.ecx;
        c.eax = axis;
        c.edx = c.ecx;
    }
    prev = 0;
    uint32_t model = at<uint32_t>(node, 0x14);
    while (model) {
        uint32_t side;
        c.xmm[0].f[0] = at<float>(model, axis * 4 + 0xA0);
        for (int i = 1; i < 4; i++) c.xmm[0].u[i] = 0;
        if (c.xmm[0].f[0] > dist) side = 0x1C;
        else if (dist > at<float>(model, axis * 4 + 0xAC)) side = 0x20;
        else {
            prev = model;
            model = at<uint32_t>(model, 0xDC);
            continue;
        }
        c.eax = at<uint32_t>(node, side);
        if (c.eax == 0x0093568C) {
            c.edx = maxs;
            c.eax = CallScratch(0x002AAE40, {{&X86Context::esi, mins}, {&X86Context::edx, maxs}, {&X86Context::edi, node},
                                             {&X86Context::ebx, model}}, {});
            if (!c.eax) return;
            at<uint32_t>(node, side) = c.eax;
            at<uint32_t>(c.eax, 0x18) = node;
        }
        const uint32_t child = c.eax;
        c.ecx = at<uint32_t>(model, 0xDC);
        at<uint32_t>(model, 0xDC) = at<uint32_t>(child, 0x14);
        at<uint32_t>(child, 0x14) = model;
        c.edx = at<uint32_t>(at<uint32_t>(model, 0x68), 0x40);
        at<uint32_t>(child, 4) |= c.edx;
        if (!prev) at<uint32_t>(node, 0x14) = c.ecx;
        else at<uint32_t>(prev, 0xDC) = c.ecx;
        c.eax = axis;
        model = c.ecx;
    }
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

// the client in esi
DECOMP_FUNC(002A8610) {
    ctx.eax = decomp::SV_ClearAcknowledgedCommands(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the message in esi
DECOMP_FUNC(002AF350) {
    ctx.eax = decomp::SV_WriteSnapshotToClient(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax
DECOMP_FUNC(002D87A0) {
    ctx.eax = decomp::SV_SetBrushModel(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax
DECOMP_FUNC(002AACB0) {
    ctx.eax = decomp::SV_UnlinkEntity(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the static model in ecx
DECOMP_FUNC(002BA910) {
    ctx.eax = decomp::SV_LinkStaticModelToSector(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the message in eax, the client in esi
DECOMP_FUNC(002B80F0) {
    ctx.eax = decomp::SV_UpdateServerCommandsToClient(ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the client in edx
DECOMP_FUNC(002E02C0) {
    ctx.eax = decomp::SV_BuildClientSnapshot(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the client in ebx
DECOMP_FUNC(002E4750) {
    ctx.eax = decomp::SV_SendClientMessages(ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the sector and the query record on the stack
DECOMP_FUNC(002C72E0) {
    decomp::SV_AreaEntities_r(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the point, passEntityNum and contentmask on the stack
DECOMP_FUNC(002E01A0) {
    using decomp::Arg;
    ctx.eax = decomp::SV_PointContents(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the entity in esi, its mins and maxs on the stack
DECOMP_FUNC(002BA9D0) {
    ctx.eax = decomp::SV_LinkToSector(ctx.esi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// mins in eax, maxs in edi, start in esi, end on the stack; the exit fraction starts as xmm4
DECOMP_FUNC(002C0F60) {
    ctx.eax = decomp::SegmentMissesBounds(ctx, ctx.eax, ctx.edi, ctx.esi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

namespace decomp {

// ---- a client's snapshot frames allocated and freed ----
namespace {

constexpr uint32_t kZMallocThunk = 0x00042C10;
constexpr uint32_t kZFree = 0x000428D0;
constexpr uint32_t kComMemset = 0x002971A0;

// a block of size bytes from the zone heaps, cleared
uint32_t ZMallocCleared(uint32_t size) {
    const uint32_t block = CallScratch(kZMallocThunk, {}, {size});
    CallScratch(kComMemset, {}, {block, 0, size});
    return block;
}

// SV_AllocClientFrames: a client's frame records (in esi): count (in eax) frames of 0x180 bytes (+8, the size +4,
// the current frame +0x14 at the first) and two arrays of count words (+0x10, +0xc), all cleared
uint32_t SV_AllocClientFrames(X86Context& c, uint32_t frames, uint32_t count) {
    at<uint32_t>(frames, 4) = count * 0x180;
    at<uint32_t>(frames, 8) = ZMallocCleared(count * 0x180);
    at<uint32_t>(frames, 0x10) = ZMallocCleared(count * 4);
    const uint32_t third = ZMallocCleared(count * 4);
    (void)c;
    at<uint32_t>(frames, 0x0C) = third;
    at<uint32_t>(frames, 0x14) = at<uint32_t>(frames, 8);
    return at<uint32_t>(frames, 8);
}

// SV_FreeClientFrames: a client's frame records (in esi) freed when it has any, and its size (+4) cleared
void SV_FreeClientFrames(X86Context& c, uint32_t frames) {
    c.eax = at<uint32_t>(frames, 4);
    if (c.eax == 0) return;
    c.eax = at<uint32_t>(frames, 8);
    CallScratch(kZFree, {}, {c.eax});
    c.ecx = at<uint32_t>(frames, 0x10);
    CallScratch(kZFree, {}, {c.ecx});
    c.edx = at<uint32_t>(frames, 0x0C);
    CallScratch(kZFree, {}, {c.edx});
    at<uint32_t>(frames, 4) = 0;  // the game's inline memset of the word
    c.eax = 0, c.ecx = 0, c.edx = frames + 8;
}

}  // namespace
}  // namespace decomp

// the frames in esi, the count in eax
DECOMP_FUNC(002AF580) {
    ctx.eax = decomp::SV_AllocClientFrames(ctx, ctx.esi, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the frames in esi
DECOMP_FUNC(002AF4F0) {
    decomp::SV_FreeClientFrames(ctx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the sector in edi; the mins and maxs on the stack
DECOMP_FUNC(002B1F70) {
    decomp::SV_SplitSector(ctx.edi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}
