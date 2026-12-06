// The client's server message parse and its configstrings, decompiled: a server message's commands read in turn,
// the configstrings refreshed after a game state, one configstring changed by a "cs" command, and the system info
// read again after either.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kEmpty = 0x0082DFEB;          // ""
constexpr uint32_t kComError = 0x002938F0;       // Com_Error(code, format, ...)
constexpr uint32_t kAtoi = 0x001EEB81;           // atoi
constexpr uint32_t kStrncpy = 0x001EED80;        // strncpy
constexpr uint32_t kInfoValueForKey = 0x002B8F50;  // Info_ValueForKey(ecx info, edi key)
constexpr uint32_t kMsgReadLong = 0x002AA5B0;    // MSG_ReadLong(eax msg)
constexpr uint32_t kMsgReadString = 0x002AA4F0;  // MSG_ReadString(edi msg)
constexpr uint32_t kParseSnapshot = 0x002CCE80;  // CL_ParseSnapshot(eax msg)
constexpr uint32_t kVmCall = 0x002A84E0;         // VM_Call(edx vm, command, ...): sixteen stack words passed on
constexpr uint32_t kConfigstrings = 0x009606B8;  // the configstrings' script strings (1024, 4 bytes each)
constexpr uint32_t kCgameRunning = 0x0093F7F8;   // the client game is loaded
constexpr uint32_t kArgc = 0x00934248;           // the command's argument count
constexpr uint32_t kArgv1 = 0x0092DF94;          // its first argument
constexpr uint32_t kArgv2 = 0x0092DF98;          // its second

// a configstring's text: its script string's characters (+6), or none
uint32_t ConfigstringText(uint32_t index) {
    const uint32_t s = title_global<uint32_t>(kConfigstrings + index * 4);
    return s != 0 ? s + 6 : 0;
}

uint32_t InfoValueForKey(uint32_t info, uint32_t key) {
    return CallRegs(kInfoValueForKey, {{&X86Context::ecx, info}, {&X86Context::edi, key}}, {});
}

// the client game told of something (VM_Call on cgvm 0x93F7F8, in edx); it passes on the caller's stack words
// past its arguments, so it is called at the game's depth with the game's pushes in place
uint32_t CgameCall(uint32_t command, uint32_t arg) {
    return CallReg(&X86Context::edx, title_global<uint32_t>(kCgameRunning), kVmCall, {command, arg});
}

// the game's pushes for the life of the scope (the calls made meanwhile run as deep as the game's own)
struct Pushes {
    uint32_t saved;
    Pushes(std::initializer_list<uint32_t> values) : saved(t_ctx->esp) {
        for (uint32_t v : values) {
            t_ctx->esp -= 4;
            kernel::W32(t_ctx->esp, v);
        }
    }
    ~Pushes() { t_ctx->esp = saved; }
};

}  // namespace

// CL_SystemInfoChanged (inlined at the end of both callers, 0x2CCE00): the system info (configstring 1) read
// again: 0x9617A4 from its first key (0x8340DC); without its second (0x8340D0) 0x29FD60 runs; four more keys are
// looked up and their values left unused (eax the last one's)
uint32_t CL_SystemInfoChanged() {
    const uint32_t info = ConfigstringText(1);
    title_global<int32_t>(0x009617A4) = int32_t(Call(kAtoi, {InfoValueForKey(info, 0x008340DC)}));
    if (Call(kAtoi, {InfoValueForKey(info, 0x008340D0)}) == 0) Call(0x0029FD60, {});
    uint32_t value = 0;
    for (uint32_t key : {0x008340C8u, 0x008340BCu, 0x008340A8u, 0x00834090u}) value = InfoValueForKey(info, key);
    return value;
}

// CL_ParseServerMessage: the reliable acknowledge read (0x92F5F8, not below the reliable sequence 0x92F5F4 less
// 64), then the message's commands until svc_EOF (8): 1 nothing, 5 a server command (its sequence, then its text
// kept in the 64-slot ring 0x931608 when newer than 0x931600), 7 a snapshot; anything else is an error. A read past
// the message's end reads as -1 (0xff for the command byte)
void CL_ParseServerMessage(uint32_t msg) {
    const int32_t ack = int32_t(CallEax(kMsgReadLong, msg, {}));
    const int32_t sequence = title_global<int32_t>(0x0092F5F4);
    title_global<int32_t>(0x0092F5F8) = ack < sequence - 0x40 ? sequence : ack;
    for (;;) {
        if (at<int32_t>(msg, 0x10) > at<int32_t>(msg, 0xC)) Call(kComError, {1, 0x00834058});
        const uint32_t data = at<uint32_t>(msg, 4);
        int32_t count = at<int32_t>(msg, 0x10);
        uint8_t command = kernel::G<uint8_t>(data + uint32_t(count));
        count++;
        at<int32_t>(msg, 0x10) = count;
        if (count > at<int32_t>(msg, 0xC)) command = 0xFF;
        if (command == 8) return;
        if (command == 1) continue;
        if (command == 7) {
            CallEax(kParseSnapshot, msg, {});
            continue;
        }
        if (command != 5) {
            Call(kComError, {1, 0x00834020, command});
            continue;
        }
        // the server command's sequence: a long read in place, -1 past the end
        uint32_t value = 0;
        for (uint32_t i = 0; i < 4; i++) {
            value |= uint32_t(kernel::G<uint8_t>(data + uint32_t(count))) << (i * 8);
            count++;
            at<int32_t>(msg, 0x10) = count;
        }
        const int32_t command_sequence = count > at<int32_t>(msg, 0xC) ? -1 : int32_t(value);
        const uint32_t text = CallReg(&X86Context::edi, msg, kMsgReadString, {});
        if (title_global<int32_t>(0x00931600) >= command_sequence) continue;
        title_global<int32_t>(0x00931600) = command_sequence;
        const uint32_t slot = 0x00931608 + (uint32_t(command_sequence) & 0x3F) * 0x80;
        Call(kStrncpy, {slot, text, 0x7F});
        kernel::G<uint8_t>(slot + 0x7F) = 0;
    }
}

// CL_RefreshConfigstrings: after a game state, each configstring (1024) that is empty or differs from the old one
// (old, an array of script strings beside it) set from it (0x11D600), the client game told of each one changed (0x15)
// and of the refresh first (0x16, with 0x92F094); then the system info read again
void CL_RefreshConfigstrings(uint32_t old) {
    if (title_global<uint32_t>(kCgameRunning) != 0) CgameCall(0x16, title_global<uint32_t>(0x0092F094));
    {
        const X86Context& c = *t_ctx;
        Pushes frame{c.ebx, c.esi, c.edi};
        for (uint32_t i = 0; i < 0x400; i++) {
            const uint32_t slot = kConfigstrings + i * 4;
            const uint32_t old_slot = old + i * 4;
            if (title_global<uint32_t>(slot) != 0 && (Call(0x0011D820, {slot, old_slot}) & 0xFF) != 0) continue;
            CallReg(&X86Context::ecx, slot, 0x0011D600, {old_slot});
            if (title_global<uint32_t>(kCgameRunning) != 0) CgameCall(0x15, i);
        }
    }
    CL_SystemInfoChanged();
}

// CL_ConfigstringModified: the "cs" command: configstring argv(1) (an error unless 0..1023) set to argv(2) when it
// differs (0x11DD20); the system info read again when it was configstring 1. eax as the game leaves it: 0 when
// unchanged, else the setter's
uint32_t CL_ConfigstringModified() {
    const uint32_t argc = title_global<uint32_t>(kArgc);
    const int32_t index = int32_t(Call(kAtoi, {argc > 1 ? title_global<uint32_t>(kArgv1) : kEmpty}));
    if (index < 0 || index >= 0x400) Call(kComError, {1, 0x008352EC});
    const uint32_t text = title_global<uint32_t>(kArgc) > 2 ? title_global<uint32_t>(kArgv2) : kEmpty;
    // the inlined strcmp against the old text (from address 0 when there is none)
    uint32_t a = ConfigstringText(uint32_t(index)), b = text;
    for (;;) {
        const uint8_t ca = kernel::G<uint8_t>(a), cb = kernel::G<uint8_t>(b);
        if (ca != cb) break;
        if (ca == 0) return 0;
        a++, b++;
    }
    const uint32_t result = CallReg(&X86Context::ecx, kConfigstrings + uint32_t(index) * 4, 0x0011DD20, {text});
    if (index != 1) return result;
    return CL_SystemInfoChanged();
}

}  // namespace decomp

// the message in eax
DECOMP_FUNC(002D54C0) {
    decomp::CL_ParseServerMessage(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002D55D0) {
    decomp::CL_RefreshConfigstrings(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002CD690) {
    ctx.eax = decomp::CL_ConfigstringModified();
    decomp::ReturnCdecl(ctx);
}
