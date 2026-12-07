// The common engine's command line and commands: the command line split into lines, its "set" lines run as cvars
// and the rest added to the command buffer, the safe-mode lines, the cvar restart, the event queue's push, a file
// name's base, the vstr command, the parser's next token on the line, and the server's cheat commands (god, noclip,
// notarget, ufo, where, setspawnpt); the command, cvar, network channel and localization setup, and a file list
// freed.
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

// the game's esp for calls made below a frame of the game's own size
struct GameEsp {
    uint32_t saved;
    explicit GameEsp(uint32_t esp) : saved(t_ctx->esp) { t_ctx->esp = esp; }
    ~GameEsp() { t_ctx->esp = saved; }
    GameEsp(const GameEsp&) = delete;
    GameEsp& operator=(const GameEsp&) = delete;
};

constexpr uint32_t kPathBaseName = 0x00044500;   // Path_BaseName(dest, length out, path, size, strip)
constexpr uint32_t kFixedStrCopy = 0x00044370;   // FixedStr_Copy(dest, length out, max, src, length)
constexpr uint32_t kZFree = 0x000428D0;          // Z_Free(block)
constexpr uint32_t kStricmpn = 0x000441C0;       // Q_stricmpn(a, b, n)
constexpr uint32_t kAtoi = 0x001EEB81;           // the C library's atoi
constexpr uint32_t kStrncpy = 0x001EED80;        // the C library's strncpy
constexpr uint32_t kCvarFindVar = 0x00299710;    // Cvar_FindVar(name)
constexpr uint32_t kCvarSet2 = 0x0029C030;       // Cvar_Set2(name, value, force)
constexpr uint32_t kCvarGet = 0x0029C2D0;        // Cvar_Get(name, default, flags)
constexpr uint32_t kVa = 0x002A93D0;             // va(format, ...)
constexpr uint32_t kTokenize = 0x002AA8B0;       // Cmd_TokenizeString(eax text; 0)
constexpr uint32_t kCbufInsertText = 0x002AAB40; // Cbuf_InsertText(eax text)
constexpr uint32_t kComParseExt = 0x002B0250;    // COM_ParseExt(data_p, allowLineBreaks)
constexpr uint32_t kVtos = 0x002B78B0;           // vtos(eax vector)
constexpr uint32_t kSendServerCommand = 0x002BFFD0;  // SV_GameSendServerCommand(eax text; client)

constexpr uint32_t kEmpty = 0x0082DFEB;          // ""
constexpr uint32_t kSet = 0x00837D70;            // "set"
constexpr uint32_t kSafe = 0x00837D84;           // "safe"
constexpr uint32_t kCvarRestart = 0x00837D74;    // "cvar_restart"
constexpr uint32_t kNewline = 0x0082D288;        // "\n"

constexpr uint32_t kConsoleLines = 0x0093FCF8;   // com_consoleLines: 0x20 line pointers
constexpr uint32_t kNumConsoleLines = 0x009403E0;
constexpr uint32_t kCmdArgc = 0x00934248;
constexpr uint32_t kCmdArgv = 0x0092DF90;
constexpr uint32_t kCmdTextData = 0x00935328;    // cmd_text: data, maxsize, cursize
constexpr uint32_t kCmdTextMax = 0x0093532C;
constexpr uint32_t kCmdTextSize = 0x00935330;
constexpr uint32_t kCvarVars = 0x0093FCEC;       // cvar_vars: the first cvar (next at +0x24)
constexpr uint32_t kSafeModeDefault = 0x0095F594;
constexpr uint32_t kEventQueue = 0x00940400;     // com_pushedEvents: 0x40 events of 0x18 bytes
constexpr uint32_t kEventHead = 0x0095F588;
constexpr uint32_t kEventTail = 0x0095F58C;
constexpr uint32_t kEventOverflowed = 0x0098AD44;
constexpr uint32_t kCheats = 0x00954F34;         // whether cheats are allowed
constexpr uint32_t kParseInfo = 0x008D4CA0;      // the parser's current state

uint32_t Argv(uint32_t i) { return title_global<uint32_t>(kCmdArgv + i * 4); }
uint32_t Argc() { return title_global<uint32_t>(kCmdArgc); }
uint32_t Lo8(uint32_t reg, uint8_t b) { return (reg & ~0xFFu) | b; }

// a server command (a print) sent to an entity's client: va(format, arg), then SV_GameSendServerCommand
void SendPrint(uint32_t client, uint32_t format, uint32_t arg, bool has_arg) {
    const uint32_t text = has_arg ? CallScratch(kVa, {}, {format, arg}) : CallScratch(kVa, {}, {format});
    CallScratch(kSendServerCommand, {{&X86Context::eax, text}}, {client});
}

}  // namespace

// FixedStr_BaseName: the base name of a 0x80-byte fixed string (its length in its last byte) into another one (the
// extension stripped when strip is set), through Path_BaseName and FixedStr_Copy into a stem in the game's frame;
// returns dest. ecx as the copy leaves it, edx's low byte the copied length
uint32_t FixedStr_BaseName(uint32_t src, uint32_t dest, uint32_t strip, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t frame = entry - 0x88;  // copied length at +0, stem length at +4, the stem at +8
    at<uint8_t>(frame, 0x87) = 0;
    at<uint8_t>(frame, 0x08) = 0;
    {
        GameEsp esp(frame);
        CallScratch(kPathBaseName, {}, {frame + 8, frame + 4, src, at<uint8_t>(src, 0x7F), strip});
    }
    const uint8_t length = at<uint8_t>(frame, 4);
    at<uint8_t>(frame, 0x87) = length;
    {
        GameEsp esp(frame - 0x14);
        CallScratch(kFixedStrCopy, {}, {dest, frame, 0x7F, frame + 8, length});
    }
    ctx.edx = Lo8(ctx.edx, at<uint8_t>(frame, 0));
    at<uint8_t>(dest, 0x7F) = uint8_t(ctx.edx);
    return dest;
}

// Com_ParseCommandLine: the command line split into console lines at each '+' or newline (each made a 0 and the
// next line starting after it), at most 0x20 lines. eax, ecx and edx as the game's loop leaves them
void Com_ParseCommandLine(uint32_t line) {
    X86Context& ctx = *t_ctx;
    uint32_t eax = line, ecx = ctx.ecx, edx = 1;
    title_global<uint32_t>(kConsoleLines) = eax;
    title_global<uint32_t>(kNumConsoleLines) = edx;
    if (at<uint8_t>(eax, 0) != 0) {
        ecx = Lo8(ecx, at<uint8_t>(eax, 0));
        for (;;) {
            const uint8_t c = uint8_t(ecx);
            if (c == '+' || c == '\n') {
                if (edx == 0x20) break;
                ecx = eax + 1;
                title_global<uint32_t>(kConsoleLines + edx * 4) = ecx;
                edx++;
                at<uint8_t>(eax, 0) = 0;
            }
            ecx = Lo8(ecx, at<uint8_t>(eax, 1));
            eax++;
            if (uint8_t(ecx) == 0) break;
        }
        title_global<uint32_t>(kNumConsoleLines) = edx;
    }
    ctx.eax = eax, ctx.ecx = ecx, ctx.edx = edx;
}

// Com_AddStartupCommands: every console line that is not empty added to the command buffer with a newline (each
// part only when it fits); returns whether any of them is not a "set" line. ecx and edx as the game leaves them
uint32_t Com_AddStartupCommands() {
    X86Context& ctx = *t_ctx;
    uint32_t ecx = title_global<uint32_t>(kNumConsoleLines), edx = ctx.edx;
    uint32_t added = 0;
    for (uint32_t i = 0; int32_t(i) < int32_t(title_global<uint32_t>(kNumConsoleLines)); i++) {
        const uint32_t line = title_global<uint32_t>(kConsoleLines + i * 4);
        if (line == 0 || at<uint8_t>(line, 0) == 0) continue;
        if (CallScratch(kStricmpn, {}, {line, kSet, 3}) != 0) added = 1;
        uint32_t len = 0;
        while (at<uint8_t>(line + len, 0)) len++;
        const uint32_t data = title_global<uint32_t>(kCmdTextData);
        edx = title_global<uint32_t>(kCmdTextSize);
        if (int32_t(edx + len) < int32_t(title_global<uint32_t>(kCmdTextMax))) {
            for (uint32_t k = 0; k < len; k++) at<uint8_t>(data + edx, k) = at<uint8_t>(line, k);
            edx += len;
            title_global<uint32_t>(kCmdTextSize) = edx;
        }
        ecx = title_global<uint32_t>(kCmdTextMax);
        if (int32_t(edx + 1) < int32_t(ecx)) {
            ecx = Lo8(ecx, title_global<uint8_t>(kNewline));
            at<uint8_t>(data + edx, 0) = uint8_t(ecx);
            title_global<uint32_t>(kCmdTextSize) = edx + 1;
        }
    }
    ctx.ecx = ecx, ctx.edx = edx;
    return added;
}

// Com_PushEvent: an event (0x18 bytes) copied into the pushed-event queue; when the queue is full the oldest is
// dropped (its data freed) and the overflow flag set, else the flag is cleared. eax the new head, ecx and edx the
// event's last two words
void Com_PushEvent(uint32_t event) {
    X86Context& ctx = *t_ctx;
    const uint32_t head = title_global<uint32_t>(kEventHead);
    const uint32_t slot = kEventQueue + (head & 0x3F) * 0x18;
    if (int32_t(head - title_global<uint32_t>(kEventTail)) >= 0x40) {
        if (title_global<uint32_t>(kEventOverflowed) == 0) title_global<uint32_t>(kEventOverflowed) = 1;
        if (const uint32_t data = at<uint32_t>(slot, 0x14)) CallScratch(kZFree, {}, {data});
        title_global<uint32_t>(kEventTail)++;
    } else {
        title_global<uint32_t>(kEventOverflowed) = 0;
    }
    for (uint32_t o = 0; o < 0x18; o += 4) at<uint32_t>(slot, o) = at<uint32_t>(event, o);
    ctx.ecx = at<uint32_t>(event, 0x10);
    ctx.edx = at<uint32_t>(event, 0x14);
    ctx.eax = title_global<uint32_t>(kEventHead) + 1;
    title_global<uint32_t>(kEventHead) = ctx.eax;
}

// Com_SafeMode: whether a console line's command is "safe" or "cvar_restart" (that line then emptied, 1 returned),
// else the default. ecx and edx as the game leaves them
uint32_t Com_SafeMode() {
    X86Context& ctx = *t_ctx;
    for (uint32_t i = 0; int32_t(i) < int32_t(title_global<uint32_t>(kNumConsoleLines)); i++) {
        CallScratch(kTokenize, {{&X86Context::eax, title_global<uint32_t>(kConsoleLines + i * 4)}}, {0});
        uint32_t cmd = Argc() == 0 ? kEmpty : Argv(0);
        if (cmd != 0) {
            if (CallScratch(kStricmpn, {}, {cmd, kSafe, 0x1869F}) == 0) goto found;
            cmd = Argv(0);
        }
        ctx.ecx = Argc();
        if (ctx.ecx == 0) cmd = kEmpty;
        if (cmd != 0 && CallScratch(kStricmpn, {}, {cmd, kCvarRestart, 0x1869F}) == 0) goto found;
        continue;
    found:
        at<uint8_t>(title_global<uint32_t>(kConsoleLines + i * 4), 0) = 0;
        return 1;
    }
    return title_global<uint32_t>(kSafeModeDefault);
}

// Com_StartupVariable: every "set name value" console line run as Cvar_Set2 (forced), its cvar then flagged as
// set by the user (0x80); with a name to match, only that cvar's lines. eax the line count, ecx and edx as the
// game's compares and calls leave them
void Com_StartupVariable(uint32_t match) {
    X86Context& ctx = *t_ctx;
    for (uint32_t i = 0; int32_t(i) < int32_t(title_global<uint32_t>(kNumConsoleLines)); i++) {
        CallScratch(kTokenize, {{&X86Context::eax, title_global<uint32_t>(kConsoleLines + i * 4)}}, {0});
        const uint32_t argc = Argc();
        const uint32_t cmd = argc == 0 ? kEmpty : Argv(0);
        // repe cmpsb over the 4 bytes of "set"
        uint32_t ecx = 4;
        bool equal = true;
        for (uint32_t k = 0; ecx != 0;) {
            const uint8_t a = at<uint8_t>(cmd, k), b = title_global<uint8_t>(kSet + k);
            ecx--, k++;
            if (a != b) { equal = false; break; }
        }
        ctx.ecx = ecx;
        if (equal) {
            const uint32_t name = argc <= 1 ? kEmpty : Argv(1);
            bool run = true;
            if (match != 0) {
                uint32_t edx = ctx.edx;
                int32_t diff = 0;
                for (uint32_t k = 0;; k += 2) {
                    uint8_t a = at<uint8_t>(name, k);
                    edx = Lo8(edx, a), ecx = Lo8(ecx, a);
                    if (a != at<uint8_t>(match, k)) { diff = a < at<uint8_t>(match, k) ? -1 : 1; break; }
                    if (a == 0) break;
                    a = at<uint8_t>(name, k + 1);
                    edx = Lo8(edx, a), ecx = Lo8(ecx, a);
                    if (a != at<uint8_t>(match, k + 1)) { diff = a < at<uint8_t>(match, k + 1) ? -1 : 1; break; }
                    if (a == 0) break;
                }
                ctx.ecx = ecx, ctx.edx = edx;
                run = diff == 0;
            }
            if (run) {
                const uint32_t value = argc <= 2 ? kEmpty : Argv(2);
                CallScratch(kCvarSet2, {}, {name, value, 1});
                const uint32_t var = CallScratch(kCvarGet, {}, {name, kEmpty, 0});
                ctx.ecx = at<uint32_t>(var, 0x10) | 0x80;
                at<uint32_t>(var, 0x10) = ctx.ecx;
            }
        }
        ctx.eax = title_global<uint32_t>(kNumConsoleLines);
    }
    ctx.eax = title_global<uint32_t>(kNumConsoleLines);
}

// Cvar_Restart_f: every cvar not flagged 0x450 reset: one the user created (0x80) unlinked and its name, value,
// latched and reset strings freed (its name cleared), any other set back to its reset value (forced). eax, ecx and
// edx as the game leaves them
void Cvar_Restart_f() {
    X86Context& ctx = *t_ctx;
    uint32_t prev = kCvarVars;
    for (uint32_t var = title_global<uint32_t>(kCvarVars); var != 0; var = at<uint32_t>(prev, 0)) {
        ctx.eax = at<uint32_t>(var, 0x10);
        if (ctx.eax & 0x450) {
            prev = var + 0x24;
        } else if (ctx.eax & 0x80) {
            at<uint32_t>(prev, 0) = at<uint32_t>(var, 0x24);
            for (const uint32_t o : {0x00u, 0x04u, 0x0Cu, 0x08u}) {
                ctx.eax = at<uint32_t>(var, o);
                if (ctx.eax) CallScratch(kZFree, {}, {ctx.eax});
            }
            at<uint32_t>(var, 0) = 0;
        } else {
            ctx.ecx = at<uint32_t>(var, 0x08);
            ctx.edx = at<uint32_t>(var, 0x00);
            CallScratch(kCvarSet2, {}, {ctx.edx, ctx.ecx, 1});
            prev = var + 0x24;
        }
    }
}

// Cmd_Vstr_f: "vstr name": the cvar's value (empty when there is none) with a newline put in front of the command
// buffer
void Cmd_Vstr_f() {
    if (Argc() != 2) return;
    const uint32_t var = CallScratch(kCvarFindVar, {}, {Argv(1)});
    const uint32_t text = CallScratch(kVa, {}, {0x008325CC, var == 0 ? kEmpty : at<uint32_t>(var, 4)});
    CallScratch(kCbufInsertText, {{&X86Context::eax, text}}, {});
}

// Com_ParseOnLine: the parser's next token on this line: a token put back is given again (its position restored
// when it was saved), else COM_ParseExt without line breaks
uint32_t Com_ParseOnLine(uint32_t data_p) {
    X86Context& ctx = *t_ctx;
    const uint32_t pi = title_global<uint32_t>(kParseInfo);
    ctx.edx = at<uint32_t>(pi, 0x84);
    if (ctx.edx != 0) {
        ctx.edx = at<uint32_t>(pi, 0x88);
        at<uint32_t>(pi, 0x84) = 0;
        if (ctx.edx == 0) return pi;
        ctx.edx = at<uint32_t>(pi, 0x98);
        at<uint32_t>(data_p, 0) = ctx.edx;
        ctx.edx = at<uint32_t>(pi, 0x94);
        at<uint32_t>(pi, 0x80) = ctx.edx;
    }
    return CallScratch(kComParseExt, {}, {data_p, 0});
}

// Cmd_SetSpawnPt_f: "setspawnpt n": the argument copied (0x7f characters at most) into the game's frame and read as
// a number, which nothing keeps
void Cmd_SetSpawnPt_f(uint32_t entry) {
    if (Argc() != 2) {
        t_ctx->eax = Argc();
        return;
    }
    const uint32_t buf = entry - 0x80;
    GameEsp esp(buf);
    CallScratch(kStrncpy, {}, {buf, Argv(1), 0x7F});
    t_ctx->esp = buf - 0x0C;
    at<uint8_t>(buf, 0x7F) = 0;
    CallScratch(kAtoi, {}, {buf});
}

// Cmd_Where_f: the player's origin sent to its client and kept as text (in single player only)
void Cmd_Where_f(uint32_t ent) {
    X86Context& ctx = *t_ctx;
    ctx.eax = title_global<uint32_t>(0x0093FCD8);
    ctx.ecx = at<uint32_t>(ctx.eax, 0x20);
    if (ctx.ecx != 0) return;
    ctx.eax = at<uint32_t>(ent, 0x23C);
    if (ctx.eax == 0) return;
    const uint32_t client = at<uint32_t>(ent, 0x224);
    const uint32_t text = CallScratch(kVtos, {{&X86Context::eax, ctx.eax}}, {});
    SendPrint(client, 0x0083BCBC, text, true);
    uint32_t src = CallScratch(kVtos, {{&X86Context::eax, at<uint32_t>(ent, 0x23C)}}, {});
    uint32_t dst = 0x00947F18;
    for (;;) {
        const uint8_t c = at<uint8_t>(src, 0);
        ctx.ecx = Lo8(ctx.ecx, c);
        src++;
        at<uint8_t>(dst, 0) = c;
        dst++;
        if (c == 0) break;
    }
    ctx.eax = src, ctx.edx = dst;
}

namespace {
// the cheat commands' common check: cheats allowed and the player alive, else a message why not
bool CheatAllowed(uint32_t ent) {
    if (title_global<uint32_t>(kCheats) == 0) {
        SendPrint(at<uint32_t>(ent, 0x224), 0x0083BD78, 0, false);
        return false;
    }
    if (int32_t(at<uint32_t>(ent, 0x350)) <= 0) {
        SendPrint(at<uint32_t>(ent, 0x224), 0x0083BD58, 0, false);
        return false;
    }
    return true;
}
}  // namespace

// Cmd_UFO_f: the client's ufo flag toggled, with its message
void Cmd_UFO_f(uint32_t ent) {
    if (!CheatAllowed(ent)) return;
    const uint32_t client = at<uint32_t>(ent, 0x23C);
    const uint32_t on = at<uint32_t>(client, 0x588);
    at<uint32_t>(client, 0x588) = on == 0;
    SendPrint(at<uint32_t>(ent, 0x224), 0x00831D5C, on ? 0x0083BCD4 : 0x0083BCC8, true);
}

// Cmd_Noclip_f: the client's noclip flag toggled, the global noclip byte set to match, with its message
void Cmd_Noclip_f(uint32_t ent) {
    if (!CheatAllowed(ent)) return;
    const uint32_t client = at<uint32_t>(ent, 0x23C);
    const uint32_t on = at<uint32_t>(client, 0x584);
    title_global<uint8_t>(0x0095F679) = on ? 0 : 1;
    at<uint32_t>(client, 0x584) = on == 0;
    SendPrint(at<uint32_t>(ent, 0x224), 0x00831D5C, on ? 0x00831D78 : 0x00831D68, true);
}

// Cmd_Notarget_f: the entity's notarget flag (2) toggled, the global notarget byte set to match, with its message
void Cmd_Notarget_f(uint32_t ent) {
    if (!CheatAllowed(ent)) return;
    const uint32_t flags = at<uint32_t>(ent, 0x2A4) ^ 2;
    at<uint32_t>(ent, 0x2A4) = flags;
    title_global<uint8_t>(0x0095F67A) = (flags & 2) ? 1 : 0;
    SendPrint(at<uint32_t>(ent, 0x224), 0x00831D5C, (flags & 2) ? 0x0083BCE0 : 0x0083BCF0, true);
}

// Cmd_God_f: the entity's god flag (1) toggled, the global god byte set to match, with its message
void Cmd_God_f(uint32_t ent) {
    if (!CheatAllowed(ent)) return;
    const uint32_t flags = at<uint32_t>(ent, 0x2A4) ^ 1;
    at<uint32_t>(ent, 0x2A4) = flags;
    title_global<uint8_t>(0x0095F678) = (flags & 1) ? 1 : 0;
    SendPrint(at<uint32_t>(ent, 0x224), 0x00831D5C, (flags & 1) ? 0x0083BD04 : 0x0083BD14, true);
}

namespace {
constexpr uint32_t kCmdAddCommand = 0x002BA5C0;  // Cmd_AddCommand(name, function)
}  // namespace

// Cmd_Init: the command system's own commands (cmdlist, exec, vstr, echo, wait)
void Cmd_Init() {
    CallScratch(kCmdAddCommand, {}, {0x00833CA8, 0x002AA870});
    CallScratch(kCmdAddCommand, {}, {0x00833CA0, 0x002CAE20});
    CallScratch(kCmdAddCommand, {}, {0x00833C98, 0x002C0D30});
    CallScratch(kCmdAddCommand, {}, {0x00833C90, 0x002AAAD0});
    CallScratch(kCmdAddCommand, {}, {0x00833C88, 0x002AAC40});
}

// Cvar_Init: the cvar commands (toggle, set, sets, seta, reset, cvarlist, cvar_restart)
void Cvar_Init() {
    CallScratch(kCmdAddCommand, {}, {0x00837A64, 0x0029E4D0});
    CallScratch(kCmdAddCommand, {}, {kSet, 0x0029E3D0});
    CallScratch(kCmdAddCommand, {}, {0x00837A5C, 0x0029FD20});
    CallScratch(kCmdAddCommand, {}, {0x00837A54, 0x0029FCE0});
    CallScratch(kCmdAddCommand, {}, {0x00837A48, 0x0029E380});
    CallScratch(kCmdAddCommand, {}, {0x00837A40, 0x0029FCC0});
    CallScratch(kCmdAddCommand, {}, {kCvarRestart, 0x0029FC30});
}

// Netchan_Init: the two network cvars made (flags 0x100) and the channel state (0x49e words) cleared. eax and ecx
// 0 as the clear leaves them
void Netchan_Init() {
    X86Context& ctx = *t_ctx;
    title_global<uint32_t>(0x00927C30) = CallScratch(kCvarGet, {}, {0x00833C5C, 0x0082E098, 0x100});
    title_global<uint32_t>(0x00935118) = CallScratch(kCvarGet, {}, {0x00833C50, 0x0082E098, 0x100});
    for (uint32_t i = 0; i < 0x49E; i++) title_global<uint32_t>(0x00928590 + i * 4) = 0;
    ctx.eax = 0, ctx.ecx = 0;
}

// FS_FreeFileList: a file list's names freed, then the list
void FS_FreeFileList(uint32_t list) {
    if (list == 0) return;
    for (uint32_t p = list; at<uint32_t>(p, 0) != 0; p += 4) CallScratch(kZFree, {}, {at<uint32_t>(p, 0)});
    CallScratch(kZFree, {}, {list});
}

// Loc_Init: the localization cvar made, the language flag set for languages 8 to 12, the language cvar set, then
// the localized strings loaded (0x2ca5e0)
void Loc_Init() {
    CallScratch(kCvarGet, {}, {0x0083349C, 0x0082E098, 0x21});
    const int32_t lang = int32_t(at<uint32_t>(title_global<uint32_t>(0x0093F7FC), 0x20));
    title_global<uint32_t>(0x0093E750) = lang >= 8 && lang <= 12 ? 1 : 0;
    CallScratch(kCvarSet2, {}, {0x00833484, 0x0082E058, 1});
    CallScratch(0x002CA5E0, {}, {});
}

}  // namespace decomp

// the source in eax, the destination in esi, the strip flag on the stack (removed on return)
DECOMP_FUNC(0001F040) {
    ctx.eax = decomp::FixedStr_BaseName(ctx.eax, ctx.esi, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}

// the command line in eax
DECOMP_FUNC(002938A0) {
    decomp::Com_ParseCommandLine(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002970C0) {
    ctx.eax = decomp::Com_AddStartupCommands();
    decomp::ReturnCdecl(ctx);
}

// the event in edi
DECOMP_FUNC(00299800) {
    decomp::Com_PushEvent(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002999E0) {
    ctx.eax = decomp::Com_SafeMode();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0029E930) {
    decomp::Com_StartupVariable(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0029FC30) {
    decomp::Cvar_Restart_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C0D30) {
    decomp::Cmd_Vstr_f();
    decomp::ReturnCdecl(ctx);
}

// the text pointer in ecx
DECOMP_FUNC(002B9080) {
    ctx.eax = decomp::Com_ParseOnLine(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0024D200) {
    decomp::Cmd_SetSpawnPt_f(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00250A10) {
    decomp::Cmd_Where_f(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00251450) {
    decomp::Cmd_UFO_f(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002514F0) {
    decomp::Cmd_Noclip_f(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002515A0) {
    decomp::Cmd_Notarget_f(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00251640) {
    decomp::Cmd_God_f(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002D1460) {
    decomp::Cmd_Init();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002A23B0) {
    decomp::Cvar_Init();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C0CE0) {
    decomp::Netchan_Init();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002979F0) {
    decomp::FS_FreeFileList(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002CA9E0) {
    decomp::Loc_Init();
    decomp::ReturnCdecl(ctx);
}
