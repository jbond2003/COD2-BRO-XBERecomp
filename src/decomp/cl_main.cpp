// The client's small pieces: its snapshot and user command queries for the cgame, the reliable commands, the
// configstrings cleared, the key states, screen coordinates from 640x480, the cgame's VM shut down, the input cvars,
// the anim weight commands and the rumble stopped.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kVmCall = 0x002A84E0;       // VM_Call(edx vm; command, arguments...)
constexpr uint32_t kCgvm = 0x0093F7F8;         // the cgame's VM
constexpr uint32_t kComError = 0x002938F0;     // Com_Error(level, format, ...)
constexpr uint32_t kCvarGet = 0x0029C2D0;      // Cvar_Get(name, value, flags)
constexpr uint32_t kCvarSetValue = 0x0029FDD0; // Cvar_SetValue(name, value)
constexpr uint32_t kConfigStrings = 0x009606B8;  // the 0x400 configstrings, script strings (4 bytes each)
constexpr uint32_t kEmpty = 0x0082DFEB;        // ""

uint32_t VmCall(std::initializer_list<uint32_t> args) {
    return CallReg(&X86Context::edx, title_global<uint32_t>(kCgvm), kVmCall, args);
}

void CopyWords(uint32_t dst, uint32_t src, uint32_t n) {
    for (uint32_t i = 0; i < n; i++) at<uint32_t>(dst, i * 4) = at<uint32_t>(src, i * 4);
}

// the scale of the anim weight commands: [0x0092be90] (the frame msec) over the timescale cvar (0x0093fce4) times
// [0x0083ec1c]
float AnimWeightStep(float timescale) {
    float t = float(title_global<int32_t>(0x0092BE90));
    t = t / timescale;
    return t * g(0x0083EC1C);
}

// an xmm register as a movss load from memory leaves it: the value, the upper lanes zero
void SetLow(X86Context& ctx, int r, float v) {
    ctx.xmm[r].u[0] = Bits(v);
    ctx.xmm[r].u[1] = ctx.xmm[r].u[2] = ctx.xmm[r].u[3] = 0;
}

}  // namespace

// Char_IsDigit: '0'..'9'
uint32_t Char_IsDigit(int32_t c) { return c >= 0x30 && c <= 0x39 ? 1 : 0; }

// CL_RefCM_GetEntry: the 16-byte entry of the map's table (0x0095f6b8: count +0x10, entries +0x14); the first one
// for an index out of range
uint32_t CL_RefCM_GetEntry(uint32_t index) {
    const uint32_t t = title_global<uint32_t>(0x0095F6B8);
    if (index >= at<uint32_t>(t, 0x10)) index = 0;
    return at<uint32_t>(t, 0x14) + (index << 4);
}

// SCR_AdjustFrom640: the x and width scaled by the screen width (0x0092bf3c) times [0x0083ec14], the y and height by
// the height (0x0092bf40) times [0x0083ec10]; a null pointer left out. xmm0..2 and eax as the game's code leaves them
void SCR_AdjustFrom640(X86Context& ctx, uint32_t x, uint32_t y, uint32_t w, uint32_t h) {
    float xs = float(title_global<int32_t>(0x0092BF3C));
    float ys = float(title_global<int32_t>(0x0092BF40));
    xs = xs * g(0x0083EC14);
    ys = ys * g(0x0083EC10);
    ctx.xmm[0].u[0] = Bits(xs);
    ctx.xmm[1].u[0] = Bits(ys);
    if (x != 0) {
        const float v = at<float>(x, 0) * xs;
        at<float>(x, 0) = v;
        SetLow(ctx, 2, v);
    }
    if (y != 0) {
        const float v = at<float>(y, 0) * ys;
        at<float>(y, 0) = v;
        SetLow(ctx, 2, v);
    }
    if (w != 0) {
        const float v = at<float>(w, 0) * xs;
        at<float>(w, 0) = v;
        SetLow(ctx, 2, v);
    }
    if (h != 0) {
        const float v = at<float>(h, 0) * ys;
        at<float>(h, 0) = v;
        SetLow(ctx, 0, v);
    }
    ctx.eax = h;
}

// CL_CGameCall8: the cgame's VM command 8 with a short argument (sign extended)
uint32_t CL_CGameCall8(int16_t arg) { return VmCall({8, uint32_t(int32_t(arg))}); }

// CL_AddReliableCommand: the command copied (at most 0x7f characters) into the next of the 64 reliable command
// slots (0x80 bytes each from 0x0092f5fc; the sequence 0x0092f5f4)
uint32_t CL_AddReliableCommand(uint32_t cmd) {
    const uint32_t seq = title_global<uint32_t>(0x0092F5F4) + 1;
    title_global<uint32_t>(0x0092F5F4) = seq;
    const uint32_t dst = 0x0092F5FC + ((seq & 0x3F) << 7);
    const uint32_t r = Call(0x001EED80, {dst, cmd, 0x7F});  // strncpy
    at<uint8_t>(dst, 0x7F) = 0;
    return r;
}

// CL_KeyState: the fraction of the frame (0x0092f130 ms) a key button was held: its held milliseconds (taken and
// cleared), plus, while it is still down, the time since its down time (now 0x00947710; all of it when the down
// time is 0), the down time moved to now; clamped to [0x0083eafc, 0x0083eb20] (0 and 1). xmm0 (and xmm1) as the
// game's code leaves them
void CL_KeyState(X86Context& ctx, uint32_t b) {
    int32_t msec = at<int32_t>(b, 0x0C);
    at<int32_t>(b, 0x0C) = 0;
    if (at<uint32_t>(b, 0x10) != 0) {
        const uint32_t down = at<uint32_t>(b, 0x08), now = title_global<uint32_t>(0x00947710);
        if (down == 0) msec = int32_t(now);
        else msec = Wrap(uint32_t(msec) + (now - down));
        at<uint32_t>(b, 0x08) = now;
    }
    const int32_t frame = title_global<int32_t>(0x0092F130);
    double f = double(frame);
    if (frame < 0) f = X87(f + double(g(0x0083EB2C)));
    const double q = X87(double(msec) / f);
    for (int j = 0; j < 4; j++) ctx.xmm[0].u[j] = 0;
    if (double(g(0x0083EAFC)) > q) return;
    const float v = float(q);
    ctx.xmm[1].u[0] = Bits(v);
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    const float one = g(0x0083EB20);
    ctx.xmm[0].u[0] = Bits(v > one ? one : v);
}

// CL_ClearConfigstrings: every configstring set to "", then the cgame's VM told (command 0x14)
uint32_t CL_ClearConfigstrings() {
    for (uint32_t s = kConfigStrings; s < kConfigStrings + 0x1000; s += 4) CallReg(&X86Context::ecx, s, 0x0011DD20, {kEmpty});
    return VmCall({0x14});
}

// CL_GetSnapshot (the number in ecx, out in edx): only the current snapshot (0x0096016c) while it is valid
// (0x009622d0) and its entities not yet overwritten (0x00961738 against 0x00962814, 0x800): its server time, flags,
// entity count and 0x520 bytes of player state and data copied out; a number past the current one is an error
uint32_t CL_GetSnapshot(int32_t num, uint32_t out) {
    int32_t cur = title_global<int32_t>(0x0096016C);
    if (num > cur) {
        Call(kComError, {1, 0x00835310});
        cur = title_global<int32_t>(0x0096016C);
    }
    if (Wrap(uint32_t(cur) - uint32_t(num)) >= 1 || title_global<uint32_t>(0x009622D0) == 0) return 0;
    if (Wrap(title_global<uint32_t>(0x00961738) - title_global<uint32_t>(0x00962814)) >= 0x800) return 0;
    at<uint32_t>(out, 0) = title_global<uint32_t>(0x009622D4);
    at<uint32_t>(out, 0x538) = title_global<uint32_t>(0x00962818);
    at<uint32_t>(out, 4) = title_global<uint32_t>(0x009622D8);
    CopyWords(out + 0x10, 0x009622F0, 0x148);
    return 1;
}

// CL_GetUserCmd (the number in eax, out in edx): one of the last 64 user commands (0x2c bytes each from 0x009617ac;
// the newest 0x009622ac) copied out; 0 for one too old or not positive; a number past the newest is an error
uint32_t CL_GetUserCmd(int32_t num, uint32_t out) {
    int32_t cur = title_global<int32_t>(0x009622AC);
    if (num > cur) {
        Call(kComError, {1, 0x00835374, uint32_t(num), uint32_t(cur)});
        cur = title_global<int32_t>(0x009622AC);
    }
    if (num <= Wrap(uint32_t(cur) - 0x40) || num <= 0) return 0;
    CopyWords(out, 0x009617AC + (uint32_t(num) & 0x3F) * 0x2C, 0x0B);
    return 1;
}

// CL_RefGetFont: the font of the language (0x0030f2b0 on "..." 0x0082d248) from the table at 0x0095f8d4; none for 7
// and 8
uint32_t CL_RefGetFont() {
    const uint32_t i = CallEax(0x0030F2B0, 0x0082D248, {0});
    if (i == 7 || i == 8) return 0;
    return title_global<uint32_t>(0x0095F8D4 + i * 4);
}

// CL_InitRenderer: the renderer started (the import at 0x009284ec on 0x0092beb8) and its two fonts registered
// (0x0023ec30 with the name in edx) into 0x0092bf58 and 0x0092bf5c; 0x0092e848 set
uint32_t CL_InitRenderer() {
    Call(title_global<uint32_t>(0x009284EC), {0x0092BEB8});
    title_global<uint32_t>(0x0092BF58) = CallReg(&X86Context::edx, 0x00834470, 0x0023EC30, {});
    const uint32_t font = CallReg(&X86Context::edx, 0x00834468, 0x0023EC30, {});
    title_global<uint32_t>(0x0092BF5C) = font;
    title_global<uint32_t>(0x0092E848) = 1;
    return font;
}

// CL_ShutdownCGame: the cgame-running flag (8 in 0x0092bdf4) cleared; a running cgame VM told to shut down
// (command 1), its 0x8c bytes cleared, 0x0095f514 and the VM pointer zeroed. eax as the game's code leaves it
uint32_t CL_ShutdownCGame(uint32_t eax) {
    title_global<uint32_t>(0x0092BDF4) &= 0xFFFFFFF7u;
    if (title_global<uint32_t>(kCgvm) == 0) return eax;
    VmCall({1});
    eax = Call(0x002971A0, {title_global<uint32_t>(kCgvm), 0, 0x8C});
    title_global<uint32_t>(0x0095F514) = 0;
    title_global<uint32_t>(kCgvm) = 0;
    return eax;
}

// IN_InitCvars: the input cvars registered
uint32_t IN_InitCvars() {
    title_global<uint32_t>(0x00927C34) = Call(kCvarGet, {0x0083282C, 0x0082E098, 0x21});
    title_global<uint32_t>(0x009284DC) = Call(kCvarGet, {0x00832820, 0x0082E058, 0x21});
    title_global<uint32_t>(0x00929B54) = Call(kCvarGet, {0x00832808, 0x00832818, 1});
    title_global<uint32_t>(0x00929B18) = Call(kCvarGet, {0x008327F4, 0x0082E098, 0x100});
    const uint32_t r = Call(kCvarGet, {0x008327E0, 0x008327F0, 1});
    title_global<uint32_t>(0x00929C30) = r;
    return r;
}

// CL_DecAnimWeight_f: the anim weight cvar (0x00929b0c) lowered by a frame's step, not below 0 (a timescale of 0
// counts as 1)
uint32_t CL_DecAnimWeight_f() {
    float ts = at<float>(title_global<uint32_t>(0x0093FCE4), 0x1C);
    if (ts == 0.0f) ts = g(0x0083EB20);
    const float w = at<float>(title_global<uint32_t>(0x00929B0C), 0x1C);
    float v = w - AnimWeightStep(ts);
    if (0.0f > v) v = 0.0f;
    return Call(kCvarSetValue, {0x0083441C, Bits(v)});
}

// CL_IncAnimWeight_f: the anim weight cvar raised by a frame's step, not above 1 (a timescale equal to
// [0x0083eafc] counts as 1)
uint32_t CL_IncAnimWeight_f() {
    const float ts = at<float>(title_global<uint32_t>(0x0093FCE4), 0x1C);
    const float w = at<float>(title_global<uint32_t>(0x00929B0C), 0x1C);
    const float one = g(0x0083EB20);
    const float scale = ts == g(0x0083EAFC) ? one : ts;
    float v = AnimWeightStep(scale) + w;
    if (v > one) v = one;
    return Call(kCvarSetValue, {0x0083441C, Bits(v)});
}

// CL_StopAllRumble (the client's rumble state in eax): both motors of the active pad (0x008dcf18, unless -1) set to
// 0, and each of the two rumble lists (+8 and +0x18, a head and its end sentinel) freed through 0x000248f0; its
// last argument is the caller's ecx with the low byte cleared (a stack word the game's code writes only a byte of)
uint32_t CL_StopAllRumble(uint32_t state, uint32_t ecx) {
    const uint32_t flag = ecx & 0xFFFFFF00u;
    uint32_t eax = 0;
    for (uint32_t i = 0; i < 2; i++) {
        const uint32_t list = state + 8 + i * 0x10;
        const uint32_t pad = title_global<uint32_t>(0x008DCF18);
        if (pad != 0xFFFFFFFFu) {
            const uint32_t sys = Call(0x00055E40, {});  // IN_PadCreate
            CallReg(&X86Context::ecx, sys, 0x00056A30, {pad, i, 0});  // IN_SetRumbleMotor
        }
        uint32_t head = at<uint32_t>(list, 0), first = head != 0 ? at<uint32_t>(head, 0) : 0;
        const uint32_t end = list + 4;
        if (head == end) head = 0, first = 0;
        eax = CallEax(0x000248F0, head, {head, first, end, 0, flag});  // eax: the head, as the game's code leaves it
    }
    return eax;
}

}  // namespace decomp

using decomp::Arg;

// the character in eax
DECOMP_FUNC(002A9610) {
    ctx.eax = decomp::Char_IsDigit(int32_t(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002AAC90) {
    ctx.eax = decomp::CL_RefCM_GetEntry(Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002AB470) {
    decomp::SCR_AdjustFrom640(ctx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002AB710) {
    ctx.eax = decomp::CL_CGameCall8(int16_t(Arg(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002AB8D0) {
    ctx.eax = decomp::CL_AddReliableCommand(Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the button in eax (kept there); the result in xmm0
DECOMP_FUNC(002ABED0) {
    decomp::CL_KeyState(ctx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002AC450) {
    ctx.eax = decomp::CL_ClearConfigstrings();
    decomp::ReturnCdecl(ctx);
}

// the snapshot number in ecx, out in edx
DECOMP_FUNC(002AC510) {
    ctx.eax = decomp::CL_GetSnapshot(int32_t(ctx.ecx), ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the command number in eax, out in edx
DECOMP_FUNC(002AC630) {
    ctx.eax = decomp::CL_GetUserCmd(int32_t(ctx.eax), ctx.edx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002BB7C0) {
    ctx.eax = decomp::CL_RefGetFont();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002D5650) {
    ctx.eax = decomp::CL_InitRenderer();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002B4910) {
    ctx.eax = decomp::CL_ShutdownCGame(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002BE180) {
    ctx.eax = decomp::IN_InitCvars();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002CCF40) {
    ctx.eax = decomp::CL_DecAnimWeight_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002CCFB0) {
    ctx.eax = decomp::CL_IncAnimWeight_f();
    decomp::ReturnCdecl(ctx);
}

// the rumble state in eax
DECOMP_FUNC(00298D30) {
    ctx.eax = decomp::CL_StopAllRumble(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}
