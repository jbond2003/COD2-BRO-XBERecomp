// The game pads: XInput opened on each of the four ports, polled once a frame into a pad block (0x58 bytes from
// 0x00902400: the buttons word +0x00, the eight analog buttons +0x02, the sticks +0x0a, the previous buttons +0x12,
// the analog buttons held +0x14, the pressed edges +0x1c (word) and +0x1e (bytes), the released edges +0x26 and +0x28,
// the capabilities +0x30, the handle +0x4c, inserted +0x50, removed +0x54), the XInput state (0x16 bytes from
// 0x00902290) and the rumble feedback (0x46 bytes from 0x009022e8), and the button and stick queries the input code
// makes of them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kPads = 0x00902400;        // the pad blocks, 0x58 bytes each
constexpr uint32_t kStates = 0x00902290;      // XINPUT_STATE per port, 0x16 bytes each
constexpr uint32_t kFeedback = 0x009022E8;    // XINPUT_FEEDBACK per port, 0x46 bytes each
constexpr uint32_t kRumble = 0x00902568;      // per port two motors {current, target} words, 8 bytes
constexpr uint32_t kBlocked = 0x00902560;     // byte: pad input taken by the playback object
constexpr uint32_t kPadSystem = 0x00902564;   // the pad system (0x18 bytes) once created
constexpr uint32_t kGamepadType = 0x007A9F78; // XDEVICE_TYPE_GAMEPAD

constexpr uint32_t kXInputOpen = 0x007ABF0D;
constexpr uint32_t kXInputClose = 0x007ABF63;
constexpr uint32_t kXInputGetCapabilities = 0x007ABF6F;
constexpr uint32_t kXInputGetState = 0x007AC147;
constexpr uint32_t kXInputSetState = 0x007AC1BA;
constexpr uint32_t kXInitDevices = 0x007AC24B;
constexpr uint32_t kXGetDevices = 0x007AC250;
constexpr uint32_t kXGetDeviceChanges = 0x007AC272;

uint32_t Pad(uint32_t pad) { return kPads + pad * 0x58; }

// the digital buttons' bits (in the buttons word) and the analog buttons' indices, for buttons 0..15
constexpr uint8_t kDigitalBit[16] = {0x04, 0x02, 0x08, 0x01, 0, 0, 0, 0, 0, 0, 0, 0, 0x80, 0x40, 0x10, 0x20};
constexpr uint8_t kAnalog[16] = {0, 0, 0, 0, 2, 0, 1, 3, 7, 6, 4, 5, 0, 0, 0, 0};
bool IsDigital(uint32_t b) { return b < 4 || b > 11; }

// an analog button counts as held past 0x1e (the triggers, 6 and 7, past 0x80)
bool AnalogHeld(uint32_t k, uint8_t v) { return v > ((k == 6 || k == 7) ? 0x80 : 0x1E); }

// zeroes a port's feedback block (rep stosd 0x11 and a stosw)
void ClearFeedback(uint32_t fb) {
    for (uint32_t i = 0; i < 0x46; i += 2) at<uint16_t>(fb, i) = 0;
}

// the held analog buttons read from a fresh XInput state, and the buttons word as the previous one
void ReadHeld(uint32_t p, uint32_t state) {
    at<uint16_t>(p, 0x12) = at<uint16_t>(state, 4);
    for (uint32_t k = 0; k < 8; k++) at<uint8_t>(p, 0x14 + k) = AnalogHeld(k, at<uint8_t>(state, 6 + k));
}

// a port opened (polling parameters {3, 8, 8, 0} on the stack), its capabilities and first state read
uint32_t OpenPort(uint32_t port) {
    GuestArray<uint8_t, 4> params({3, 8, 8, 0});
    const uint32_t h = Call(kXInputOpen, {kGamepadType, port, 0, params.addr()});
    return h;
}

}  // namespace

// IN_PadConsumePressed and IN_PadConsumeReleased: the edge (pressed edges at +0x1c, released at +0x26) of a button
// taken: 1 when it was set (and is now cleared), else 0; eax keeps what the game's code leaves above al
uint32_t IN_PadConsumeEdge(uint32_t pad, uint32_t button, uint32_t edges) {
    if (button > 15) return button & 0xFFFFFF00u;
    const uint32_t base = Pad(pad) + edges;
    if (IsDigital(button)) {
        const uint32_t word = at<uint16_t>(base, 0);
        if ((word & kDigitalBit[button]) == 0) return word & 0xFF00;
        at<uint16_t>(base, 0) = uint16_t(word & ~uint32_t(kDigitalBit[button]));
        return (word & 0xFF00) | 1;
    }
    const uint32_t a = base + 2 + kAnalog[button];
    if (at<uint8_t>(a, 0) == 0) return a & 0xFFFFFF00u;
    at<uint8_t>(a, 0) = 0;
    return (a & 0xFFFFFF00u) | 1;
}

// IN_PadButtonDown: a button held: 0xff or 0 for a digital one, the analog value for an analog one; 0 while the
// pads are blocked or for a button past 15
uint32_t IN_PadButtonDown(uint32_t pad, uint32_t button) {
    if (title_global<uint8_t>(kBlocked) != 0 || button > 15) return 0;
    const uint32_t p = Pad(pad);
    if (IsDigital(button)) return (at<uint8_t>(p, 0x12) & kDigitalBit[button]) ? 0xFF : 0;
    return at<uint8_t>(p, 2 + kAnalog[button]);
}

// IN_PadButtonPressed: a button's pressed edge (not taken): 1 or 0 for a digital one, the analog edge byte else;
// eax above al as the game's code leaves it (the register that held the index)
uint32_t IN_PadButtonPressed(uint32_t pad, uint32_t button) {
    if (button > 15) return button & 0xFFFFFF00u;
    const uint32_t p = Pad(pad);
    if (IsDigital(button)) return (at<uint8_t>(p, 0x1C) & kDigitalBit[button]) ? 1 : 0;
    const uint32_t v = at<uint8_t>(p, 0x1E + kAnalog[button]);
    if (button == 6 || button == 9) return ((pad * 0x58) & 0xFFFFFF00u) | v;  // the cases indexed through eax
    return v;
}

// IN_PadIsConnected: the port has a handle
uint32_t IN_PadIsConnected(uint32_t pad) {
    const uint32_t off = pad * 0x58;
    return (off & 0xFFFFFF00u) | (at<uint32_t>(kPads, off + 0x4C) != 0 ? 1u : 0u);
}

// IN_PadGetStick: a stick (0 left, 1 right) as its x and minus its y, the high bytes of the XInput shorts; both 0
// while the pads are blocked. eax as the game's code leaves it
uint32_t IN_PadGetStick(uint32_t pad, uint32_t stick, uint32_t x, uint32_t y) {
    if (title_global<uint8_t>(kBlocked) != 0) {
        at<uint32_t>(x, 0) = 0;
        at<uint32_t>(y, 0) = 0;
        return x;
    }
    const uint32_t p = Pad(pad);
    if (stick == 0) {
        at<int32_t>(x, 0) = at<int8_t>(p, 0x0B);
        at<int32_t>(y, 0) = -int32_t(at<int8_t>(p, 0x0D));
        return y;
    }
    at<int32_t>(x, 0) = at<int8_t>(p, 0x0F);
    const int32_t v = -int32_t(at<int8_t>(p, 0x11));
    at<int32_t>(y, 0) = v;
    return uint32_t(v);
}

// IN_PadConsumeAllPressed: every button's pressed edge of the pad taken
uint32_t IN_PadConsumeAllPressed(uint32_t pad) {
    uint32_t r = 0;
    for (uint32_t b = 0; b <= 15; b++) r = IN_PadConsumeEdge(pad, b, 0x1C);
    return r;
}

// IN_JoyApplyThreshold: a stick value (-128..127) past the dead zone (the cvar at 0x00929c30, truncated) scaled to
// [0x0083ebe8] (from the dead zone's edge to 0x80), with its sign; 0 inside the dead zone
uint32_t IN_JoyApplyThreshold(X86Context& ctx, int32_t v) {
    const int32_t dz = sse_cvtt(at<float>(title_global<uint32_t>(0x00929C30), 0x1C));
    const int32_t a = int32_t(uint32_t(v ^ (v >> 31)) - uint32_t(v >> 31));
    if (a < dz) return 0;
    const float num = float(Wrap(uint32_t(a) - uint32_t(dz)));
    const float den = float(Wrap(0x80u - uint32_t(dz)));
    float f = num / den;
    f = f * g(0x0083EBE8);
    ctx.xmm[0].u[0] = Bits(f);
    ctx.xmm[1].u[0] = Bits(den);
    const int32_t sign = v >= 0 ? 1 : -1;
    return uint32_t(sse_cvtt(f)) * uint32_t(sign);
}

// IN_PadInit (this: the pad system): XInput's devices started, every port's blocks cleared and the gamepads
// present opened, their capabilities, first state and feedback set, the held buttons read; the system back
uint32_t IN_PadInit(uint32_t self) {
    Call(kXInitDevices, {0, 0});
    const uint32_t devices = Call(kXGetDevices, {kGamepadType});
    for (uint32_t i = 0; i < 4; i++) {
        const uint32_t state = kStates + i * 0x16, p = Pad(i), fb = kFeedback + i * 0x46;
        for (uint32_t k = 0; k < 0x14; k += 4) at<uint32_t>(state, k) = 0;
        at<uint16_t>(state, 0x14) = 0;
        for (uint32_t k = 0; k < 0x58; k += 4) at<uint32_t>(p, k) = 0;
        ClearFeedback(fb);
        if ((devices & (1u << i)) == 0) continue;
        const uint32_t h = OpenPort(i);
        at<uint32_t>(p, 0x4C) = h;
        Call(kXInputGetCapabilities, {h, p + 0x30});
        Call(kXInputGetState, {at<uint32_t>(p, 0x4C), state});
        Call(kXInputSetState, {at<uint32_t>(p, 0x4C), fb});
        ReadHeld(p, state);
    }
    return self;
}

// IN_PadCheckDeviceChanges: the ports XInput reports removed are closed, the ones inserted opened (their feedback
// cleared, capabilities and state read, held buttons set); a new pad on port 0 handed to 0x001fa100
uint32_t IN_PadCheckDeviceChanges() {
    GuestArray<uint32_t, 2> changes({0, 0});  // removals, insertions
    Call(kXGetDeviceChanges, {kGamepadType, changes.addr() + 4, changes.addr()});
    const uint32_t removals = at<uint32_t>(changes.addr(), 0), insertions = at<uint32_t>(changes.addr(), 4);
    uint32_t eax = 0;  // what the game's code leaves in eax
    for (uint32_t i = 0; i < 4; i++) {
        const uint32_t bit = 1u << i, p = Pad(i);
        const uint32_t removed = (removals & bit) != 0;
        eax = removed;
        at<uint32_t>(p, 0x54) = removed;
        if (removed) {
            eax = at<uint32_t>(p, 0x4C);
            if (eax != 0) eax = Call(kXInputClose, {eax});
            at<uint32_t>(p, 0x4C) = 0;
        }
        const uint32_t inserted = (insertions & bit) != 0;
        at<uint32_t>(p, 0x50) = inserted;
        if (!inserted) continue;
        ClearFeedback(kFeedback + i * 0x46);
        const uint32_t h = OpenPort(i);
        eax = h;
        at<uint32_t>(p, 0x4C) = h;
        if (h == 0) continue;
        Call(kXInputGetCapabilities, {h, p + 0x30});
        const uint32_t state = kStates + i * 0x16;
        Call(kXInputGetState, {at<uint32_t>(p, 0x4C), state});
        ReadHeld(p, state);
        eax = 8;
        if (i == 0) eax = Call(0x001FA100, {title_global<uint32_t>(kPads + 0x4C)});
    }
    return eax;
}

// IN_PadCreate: the pad system made (0x18 bytes from 0x00042c10) and started on first use
uint32_t IN_PadCreate() {
    uint32_t sys = title_global<uint32_t>(kPadSystem);
    if (sys != 0) return sys;
    const uint32_t mem = Call(0x00042C10, {0x18});
    sys = mem != 0 ? IN_PadInit(mem) : 0;
    title_global<uint32_t>(kPadSystem) = sys;
    return sys;
}

// IN_PadUpdate: device changes, then each open port's state polled into its block; unless the playback object
// (0x0095f6fc, when 0x0095f538 is clear and its +0x44cb is set) supplies the port (its method +0x18 says so, and
// the pads count as blocked), the pressed and released edges of the buttons word; the analog buttons' held, pressed
// and released bytes (the edges only while not blocked)
uint32_t IN_PadUpdate() {
    IN_PadCheckDeviceChanges();
    uint32_t eax = 0;
    for (uint32_t i = 0; i < 4; i++) {
        const uint32_t p = Pad(i), state = kStates + i * 0x16;
        eax = at<uint32_t>(p, 0x4C);
        if (eax == 0) continue;
        Call(kXInputGetState, {eax, state});
        for (uint32_t k = 0; k < 0x10; k += 4) at<uint32_t>(p, k) = at<uint32_t>(state, 4 + k);
        at<uint16_t>(p, 0x10) = at<uint16_t>(state, 0x14);
        bool supplied = false;
        const uint32_t obj = title_global<uint32_t>(0x0095F6FC);
        if (title_global<uint8_t>(0x0095F538) == 0 && obj != 0 && at<uint8_t>(obj, 0x44CB) != 0) {
            const uint32_t r = CallReg(&X86Context::ecx, obj, at<uint32_t>(at<uint32_t>(obj, 0), 0x18), {i, state});
            supplied = (r & 0xFF) != 0;
        }
        if (supplied) {
            title_global<uint8_t>(kBlocked) = 1;
        } else {
            const uint32_t cur = at<uint16_t>(p, 0), prev = at<uint16_t>(p, 0x12);
            title_global<uint8_t>(kBlocked) = 0;
            at<uint16_t>(p, 0x1C) = uint16_t(cur & ~prev);
            at<uint16_t>(p, 0x26) = uint16_t(~cur & prev);
        }
        at<uint16_t>(p, 0x12) = at<uint16_t>(p, 0);
        for (uint32_t k = 0; k < 8; k++) {
            const bool held = AnalogHeld(k, at<uint8_t>(p, 2 + k));
            if (title_global<uint8_t>(kBlocked) == 0) {
                const bool was = at<uint8_t>(p, 0x14 + k) != 0;
                at<uint8_t>(p, 0x1E + k) = !was && held;
                at<uint8_t>(p, 0x28 + k) = was && !held;
            }
            at<uint8_t>(p, 0x14 + k) = held;
        }
        eax = 8;
    }
    return eax;
}

// IN_SetRumbleMotor (stdcall: pad, motor, level): a motor's target speed (level times [0x0083eeec]; motor 1 the
// first word pair, any other the second) set; when the port's feedback is not pending, its current speeds are read
// back and, when this motor's differs from its target, the feedback is sent with both targets
uint32_t IN_SetRumbleMotor(uint32_t pad, uint32_t motor, float level) {
    const uint32_t slot = kRumble + ((motor != 1 ? 1u : 0u) + pad * 2) * 4;
    x87_push(*t_ctx, X87(double(level) * double(g(0x0083EEEC))));
    uint32_t eax = Call(0x001F0BF4, {});  // _ftol
    at<uint16_t>(slot, 2) = uint16_t(eax);
    const uint32_t fb = kFeedback + pad * 0x46;
    if (at<uint32_t>(fb, 0) != 0) return eax;
    const uint16_t cur0 = at<uint16_t>(fb, 0x42), cur1 = at<uint16_t>(fb, 0x44);
    at<uint16_t>(kRumble, pad * 8) = cur0;
    at<uint16_t>(kRumble, pad * 8 + 4) = cur1;
    const uint16_t now = at<uint16_t>(slot, 0);
    eax = (eax & 0xFFFF0000u) | now;
    if (now == at<uint16_t>(slot, 2)) return eax;
    ClearFeedback(fb);
    const uint16_t t0 = at<uint16_t>(kRumble, pad * 8 + 2), t1 = at<uint16_t>(kRumble, pad * 8 + 6);
    eax = t1;
    const uint32_t h = at<uint32_t>(kPads, pad * 0x58 + 0x4C);
    at<uint16_t>(fb, 0x42) = t0;
    at<uint16_t>(fb, 0x44) = t1;
    if (h != 0) eax = Call(kXInputSetState, {h, fb});
    return eax;
}

// IN_PadStopAllRumble: every port's feedback not pending is cleared and sent (stopping its motors)
uint32_t IN_PadStopAllRumble(uint32_t eax) {
    for (uint32_t i = 0; i < 4; i++) {
        const uint32_t fb = kFeedback + i * 0x46;
        if (at<uint32_t>(fb, 0) != 0) continue;
        ClearFeedback(fb);
        eax = at<uint32_t>(kPads, i * 0x58 + 0x4C);
        if (eax != 0) eax = Call(kXInputSetState, {eax, fb});
    }
    return eax;
}

}  // namespace decomp

using decomp::Arg;
using decomp::ArgF;

// the pad in edi
DECOMP_FUNC(00011B80) {
    ctx.eax = decomp::IN_PadConsumeAllPressed(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the stick value in esi
DECOMP_FUNC(0001EC70) {
    ctx.eax = decomp::IN_JoyApplyThreshold(ctx, int32_t(ctx.esi));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00055BC0) {
    ctx.eax = decomp::IN_PadCheckDeviceChanges();
    decomp::ReturnCdecl(ctx);
}

// this in ecx
DECOMP_FUNC(00055D10) {
    ctx.eax = decomp::IN_PadInit(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00055E40) {
    ctx.eax = decomp::IN_PadCreate();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00055E70) {
    ctx.eax = decomp::IN_PadUpdate();
    decomp::ReturnCdecl(ctx);
}

// stdcall (pad)
DECOMP_FUNC(000560E0) {
    ctx.eax = decomp::IN_PadIsConnected(Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// stdcall (pad, button)
DECOMP_FUNC(00056100) {
    ctx.eax = decomp::IN_PadButtonDown(Arg(ctx, 0), Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// IN_PadConsumeReleased, stdcall (pad, button)
DECOMP_FUNC(000562D0) {
    ctx.eax = decomp::IN_PadConsumeEdge(Arg(ctx, 0), Arg(ctx, 1), 0x26);
    ctx.esp += 4 + 8;
}

// IN_PadReturnFalse, stdcall (pad, button): al cleared
DECOMP_FUNC(00056570) {
    ctx.eax &= 0xFFFFFF00u;
    ctx.esp += 4 + 8;
}

// stdcall (pad, button)
DECOMP_FUNC(00056580) {
    ctx.eax = decomp::IN_PadButtonPressed(Arg(ctx, 0), Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// IN_PadConsumePressed, stdcall (pad, button)
DECOMP_FUNC(00056720) {
    ctx.eax = decomp::IN_PadConsumeEdge(Arg(ctx, 0), Arg(ctx, 1), 0x1C);
    ctx.esp += 4 + 8;
}

// stdcall (pad, stick, x, y)
DECOMP_FUNC(000569C0) {
    ctx.eax = decomp::IN_PadGetStick(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3));
    ctx.esp += 4 + 0x10;
}

// stdcall (pad, motor, level)
DECOMP_FUNC(00056A30) {
    ctx.eax = decomp::IN_SetRumbleMotor(Arg(ctx, 0), Arg(ctx, 1), ArgF(ctx, 2));
    ctx.esp += 4 + 0xC;
}

DECOMP_FUNC(00056AE0) {
    ctx.eax = decomp::IN_PadStopAllRumble(ctx.eax);
    decomp::ReturnCdecl(ctx);
}
