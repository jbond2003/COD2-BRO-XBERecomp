// The client's keys, decompiled: the "bind" command sets a key's binding, and the movement keys' states become a user
// command's moves.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kEmpty = 0x0082DFEB;     // ""
constexpr uint32_t kSpace = 0x0082D6E4;     // " "
constexpr uint32_t kArgc = 0x00934248;      // the command's argument count
constexpr uint32_t kArgv = 0x0092DF90;      // its arguments
constexpr uint32_t kBindings = 0x0093425C;  // the keys' binding strings (8 bytes a key)

uint32_t Argv(uint32_t i) { return i < title_global<uint32_t>(kArgc) ? title_global<uint32_t>(kArgv + i * 4) : kEmpty; }

uint32_t StrEnd(uint32_t s) {
    while (kernel::G<uint8_t>(s) != 0) s++;
    return s;
}

// strcat as the game inlines it (the terminator copied too)
void StrCat(uint32_t to, uint32_t from) {
    uint32_t end = StrEnd(to);
    for (;;) {
        const uint8_t ch = kernel::G<uint8_t>(from++);
        kernel::G<uint8_t>(end++) = ch;
        if (ch == 0) return;
    }
}

// CL_KeyState (0x2ABED0, the button in eax): the fraction of the frame a button was held, in xmm0
float KeyState(uint32_t button) {
    CallEax(0x002ABED0, button, {});
    return std::bit_cast<float>(t_ctx->xmm[0].u[0]);
}

int32_t KeyMove(uint32_t button, float scale) { return sse_cvtt(KeyState(button) * scale); }

// a move clamped to a signed byte
uint8_t ClampChar(int32_t v) { return v < -128 ? 0x80 : v > 127 ? 0x7F : uint8_t(v); }

}  // namespace

// CL_KeyMove: a user command's (cmd) stance bits (+5: 0x40 crouch, 0x80 prone, from the held keys 0x934180 and
// 0x934000, else from the stance cvar 0x927B20; bit 2 set by a held key) and walk bit (+4 0x10, from cl_run 0x929C04,
// or the run key 0x934C70 against 0x933FD0), and its forward, side and up moves (+0x14..+0x16, signed bytes) from
// the movement buttons' held fractions scaled by 0x83ED88 (moves) and 0x83ED84 (strafes); up from the jump buttons
// only while connected (0x9601A4 2 or 3) or with the 0x960240 flags allowing it; down by crouch or prone. Nothing
// written to the moves while the player flags have 0x6000
void CL_KeyMove(uint32_t cmd) {
    uint8_t stance;
    if (title_global<uint32_t>(0x00934180) != 0) {
        at<uint8_t>(cmd, 5) = (at<uint8_t>(cmd, 5) & 0x3F) | 0x40;
        stance = at<uint8_t>(cmd, 5) | 2;
    } else if (title_global<uint32_t>(0x00934000) != 0) {
        at<uint8_t>(cmd, 5) = (at<uint8_t>(cmd, 5) & 0x3F) | 0x80;
        stance = at<uint8_t>(cmd, 5) | 2;
    } else {
        const int32_t mode = at<int32_t>(title_global<uint32_t>(0x00927B20), 0x20);
        uint8_t b = at<uint8_t>(cmd, 5) & 0x3F;
        if (mode == 1) b |= 0x80;
        else if (mode == 2) b |= 0x40;
        at<uint8_t>(cmd, 5) = b;
        stance = b & 0xFD;
    }
    at<uint8_t>(cmd, 5) = stance;
    const int32_t run = at<int32_t>(title_global<uint32_t>(0x00929C04), 0x20);
    bool walk;
    if (run == 1) walk = false;
    else if (run == 2) walk = true;
    else walk = (at<uint32_t>(title_global<uint32_t>(0x00934C70), 0x20) ^ title_global<uint32_t>(0x00933FD0)) == 0;
    at<uint8_t>(cmd, 4) = walk ? at<uint8_t>(cmd, 4) | 0x10 : at<uint8_t>(cmd, 4) & 0xEF;
    const float move = g(0x0083ED88), strafe = g(0x0083ED84);
    int32_t side = 0, up = 0;
    if (title_global<uint32_t>(0x00933FB8) != 0) {
        side = KeyMove(0x00933F00, move);
        side = Wrap(uint32_t(side) + uint32_t(KeyMove(0x00933EE8, strafe)));
    }
    side = Wrap(uint32_t(side) + uint32_t(KeyMove(0x00933F90, move)));
    side = Wrap(uint32_t(side) + uint32_t(KeyMove(0x00933F78, strafe)));
    const int32_t state = title_global<int32_t>(0x009601A4);
    const uint32_t flags = title_global<uint32_t>(0x00960240);
    if (state == 2 || state == 3 || ((flags & 0x100000) && !(flags & 0x400000))) up = KeyMove(0x00934008, move);
    up = Wrap(uint32_t(up) + uint32_t(KeyMove(0x00933FD8, move)));
    const uint8_t b5 = at<uint8_t>(cmd, 5);
    if (b5 & 0x80) {
        if (title_global<uint32_t>(0x00934000) != 0) up = Wrap(uint32_t(up) + uint32_t(KeyMove(0x00933FF0, strafe)));
        else up -= 0x7F;
    } else if (b5 & 0x40) {
        up -= 0x7F;
    }
    int32_t forward = KeyMove(0x00933F18, move);
    forward = Wrap(uint32_t(forward) + uint32_t(KeyMove(0x00933F30, strafe)));
    if (flags & 0x6000) return;
    at<uint8_t>(cmd, 0x14) = ClampChar(forward);
    at<uint8_t>(cmd, 0x15) = ClampChar(side);
    at<uint8_t>(cmd, 0x16) = ClampChar(up);
}

// Key_Bind_f: "bind key command...": nothing with fewer than two arguments, nor for an unknown key
// (Key_StringToKeynum 0x2B3490), nor with no command; else the rest of the arguments joined with spaces (the
// command's own buffer) become the key's binding (its number lower-cased first; the old one freed, the bindings
// marked changed). With 0x8DCE70 set, a command holding 0x82DFA8 is replaced by 0x82DFB0 (via "%s" 0x82DDD4)
void Key_Bind_f() {
    const uint32_t argc = title_global<uint32_t>(kArgc);
    if (int32_t(argc) < 2) return;
    const uint32_t name = argc > 1 ? title_global<uint32_t>(kArgv + 4) : kEmpty;
    const uint32_t key = CallReg(&X86Context::edi, name, 0x002B3490, {});
    if (key == 0xFFFFFFFF) return;
    const uint32_t keynum = Call(0x001EED48, {key});  // tolower
    if (argc == 2) return;
    // the game's 0x400-byte buffer, in its frame (esp+0x18 under its four pushes)
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    const uint32_t buffer = entry - 0x400;
    c.esp = entry - 0x418;
    kernel::G<uint8_t>(buffer) = 0;
    for (uint32_t i = 2; int32_t(i) < int32_t(argc); i++) {
        StrCat(buffer, Argv(i));
        if (i != argc - 1) StrCat(buffer, kSpace);
    }
    if (title_global<uint8_t>(0x008DCE70) != 0 && Call(0x001EFB10, {buffer, 0x0082DFA8}) != 0)
        Call(0x001EE901, {buffer, 0x0082DDD4, 0x0082DFB0});
    if (keynum != 0xFFFFFFFF) {
        const uint32_t old = title_global<uint32_t>(kBindings + keynum * 8);
        if (old != 0) Call(0x000428D0, {old});
        title_global<uint32_t>(kBindings + keynum * 8) = CallReg(&X86Context::ebx, buffer, 0x00299C80, {});
        title_global<uint32_t>(0x009403EC) |= 1;
    }
    c.esp = entry;
}

}  // namespace decomp

// the command in esi
DECOMP_FUNC(002B3F40) {
    decomp::CL_KeyMove(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C1C20) {
    decomp::Key_Bind_f();
    decomp::ReturnCdecl(ctx);
}
