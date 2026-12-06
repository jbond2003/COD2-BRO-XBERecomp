// The client's input commands: the key buttons (kbutton_t: two keys holding it down, the down time, the milliseconds
// held, active, was pressed) set by the +command and -command pairs, and the stance commands that set cl_stance and
// cl_stanceTemp.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kCmdArgc = 0x00934248;      // the command's argument count
constexpr uint32_t kCmdArgv1 = 0x0092DF94;     // its first argument (the key number)
constexpr uint32_t kCmdArgv2 = 0x0092DF98;     // its second (the time)
constexpr uint32_t kEmpty = 0x0082DFEB;        // ""
constexpr uint32_t kAtoi = 0x001EEB81;
constexpr uint32_t kCvarSet = 0x0029C030;      // Cvar_Set(name, value, 1)
constexpr uint32_t kStance = 0x008351C0;       // "cl_stance"
constexpr uint32_t kStanceTemp = 0x008351CC;   // "cl_stanceTemp"
constexpr uint32_t kZero = 0x0082E098, kOne = 0x0082E058, kTwo = 0x008351BC;  // "0", "1", "2"
constexpr uint32_t kUp = 0x00934008;           // the move up (jump) button
constexpr uint32_t kDown = 0x00933FF0;         // the move down button
constexpr uint32_t kProne = 0x00934170;        // the prone button
constexpr uint32_t kJump = 0x00933FD8;         // the button +moveup holds when standing

// the stance cvar's integer value (cl_stance, its cvar at 0x00927b20)
int32_t StanceValue() { return at<int32_t>(title_global<uint32_t>(0x00927B20), 0x20); }

// the stance commands do nothing while the prone or move down button is held (their active words)
bool StanceFree() { return title_global<uint32_t>(0x00934180) == 0 && title_global<uint32_t>(0x00934000) == 0; }

void SetCvar(uint32_t name, uint32_t value) { Call(kCvarSet, {name, value, 1}); }

// the time argument of a key command (the second argument, "" without one) as a number
int32_t KeyTime() { return int32_t(Call(kAtoi, {title_global<uint32_t>(kCmdArgc) > 2 ? title_global<uint32_t>(kCmdArgv2) : kEmpty})); }

// the mouse look's pitch drift stopped: unless the look cvars (0x0093f808, 0x00929c28) are set, the pitch delta
// 0x00961798 = -(m_pitch angle 0x009601d4 times [0x0083ebd4])
void CenterView() {
    const float m = float(title_global<int32_t>(0x009601D4)) * g(0x0083EBD4);
    title_global<float>(0x00961798) = 0.0f - m;
}

}  // namespace

// IN_KeyDown: a key (the first argument; -1 when typed without one) holds the button (esi) down: it takes the
// first free key slot unless it is there already or both are taken; a button not yet active becomes active and
// pressed, its down time the second argument
void IN_KeyDown(uint32_t b) {
    int32_t k = -1;
    if (title_global<uint32_t>(kCmdArgc) > 1) {
        const uint32_t argv1 = title_global<uint32_t>(kCmdArgv1);
        if (at<uint8_t>(argv1, 0) != 0) k = int32_t(Call(kAtoi, {argv1}));
    }
    const int32_t d0 = at<int32_t>(b, 0), d1 = at<int32_t>(b, 4);
    if (k == d0 || k == d1) return;
    if (d0 == 0) at<int32_t>(b, 0) = k;
    else if (d1 == 0) at<int32_t>(b, 4) = k;
    else return;
    if (at<uint32_t>(b, 0x10) != 0) return;
    at<int32_t>(b, 8) = KeyTime();
    at<uint32_t>(b, 0x10) = 1;
    at<uint32_t>(b, 0x14) = 1;
}

// IN_KeyUp: a key lets the button (esi) go; typed without a key both slots and active are cleared. When no key holds
// it any more it stops being active and the time it was held (the up time less the down time, or half the frame
// time 0x0092f130 without an up time) is added to its milliseconds (+0xc)
void IN_KeyUp(uint32_t b) {
    if (title_global<uint32_t>(kCmdArgc) <= 1 || at<uint8_t>(title_global<uint32_t>(kCmdArgv1), 0) == 0) {
        at<uint32_t>(b, 4) = 0;
        at<uint32_t>(b, 0) = 0;
        at<uint32_t>(b, 0x10) = 0;
        return;
    }
    const int32_t k = int32_t(Call(kAtoi, {title_global<uint32_t>(kCmdArgv1)}));
    const int32_t d0 = at<int32_t>(b, 0);
    if (d0 == k) {
        at<uint32_t>(b, 0) = 0;
    } else if (at<int32_t>(b, 4) == k) {
        at<uint32_t>(b, 4) = 0;
        if (d0 != 0) return;
    } else {
        return;
    }
    if (at<uint32_t>(b, 4) != 0) return;
    at<uint32_t>(b, 0x10) = 0;
    const int32_t up = KeyTime();
    uint32_t msec = at<uint32_t>(b, 0x0C);
    if (up != 0) msec += uint32_t(up) - at<uint32_t>(b, 8);
    else msec += title_global<uint32_t>(0x0092F130) >> 1;
    at<uint32_t>(b, 0x10) = 0;
    at<uint32_t>(b, 0x0C) = msec;
}

// +moveup: the up button down; then, the stance commands allowed, crouched (1) stands (0) and prone (2) crouches,
// standing holds the jump button down too
void IN_UpDown() {
    IN_KeyDown(kUp);
    if (!StanceFree()) return;
    const int32_t s = StanceValue();
    if (s > 1) SetCvar(kStance, kOne);
    else if (s > 0) SetCvar(kStance, kZero);
    else IN_KeyDown(kJump);
}

// -moveup (and -gostand): the up and jump buttons up
void IN_UpUp() {
    IN_KeyUp(kUp);
    IN_KeyUp(kJump);
}

// a hold button for a temporary stance (move down, prone) changed: cl_stanceTemp 1 while either is held, else 0
void IN_StanceTempKey(uint32_t button, bool down) {
    if (down) IN_KeyDown(button);
    else IN_KeyUp(button);
    SetCvar(kStanceTemp, StanceFree() ? kZero : kOne);
}

// lowerstance: standing crouches, crouched goes prone
void CL_LowerStance() {
    if (!StanceFree()) return;
    const int32_t s = StanceValue();
    if (s < 1) SetCvar(kStance, kOne);
    else if (s < 2) SetCvar(kStance, kTwo);
}

// raisestance: prone crouches, crouched stands
void CL_RaiseStance() {
    if (!StanceFree()) return;
    const int32_t s = StanceValue();
    if (s > 1) SetCvar(kStance, kOne);
    else if (s > 0) SetCvar(kStance, kZero);
}

// togglecrouch and toggleprone: the stance (1 or 2) or standing when already in it; goprone and gocrouch: that stance
void CL_ToggleStance(int32_t stance, uint32_t value) {
    if (!StanceFree()) return;
    SetCvar(kStance, StanceValue() == stance ? kZero : value);
}
void CL_GoStance(uint32_t value) {
    if (StanceFree()) SetCvar(kStance, value);
}

// +gostand: the up button down; standing already, or a second press within the double press time (the cvar
// 0x00927ddc; the last press 0x0098ad34, the time now 0x00947710), holds the jump button down and forgets the press;
// otherwise the press is kept and the stance set to standing (the stance commands allowed)
void IN_GoStandDown() {
    IN_KeyDown(kUp);
    const int32_t window = at<int32_t>(title_global<uint32_t>(0x00927DDC), 0x20);
    const int32_t now = title_global<int32_t>(0x00947710);
    bool jump;
    if (window > 0) jump = int32_t(uint32_t(now) - title_global<uint32_t>(0x0098AD34)) < window;
    else jump = StanceValue() == 0;
    if (jump) {
        IN_KeyDown(kJump);
        title_global<uint32_t>(0x0098AD34) = 0;
        return;
    }
    title_global<int32_t>(0x0098AD34) = now;
    if (StanceFree()) SetCvar(kStance, kZero);
}

// -mlook: the mouse look off (0x009341b0), the view centered unless freelook (0x0093f808) or the look cvar is set
void IN_MLookUp() {
    title_global<uint32_t>(0x009341B0) = 0;
    if (at<uint32_t>(title_global<uint32_t>(0x0093F808), 0x20) != 0) return;
    if (at<uint32_t>(title_global<uint32_t>(0x00929C28), 0x20) != 0) return;
    CenterView();
}

// centerview: as -mlook without the mouse look
void IN_CenterView() {
    if (at<uint32_t>(title_global<uint32_t>(0x00929C28), 0x20) == 0) CenterView();
}

}  // namespace decomp

// the key commands: each sets one button (esi in the game) going down or up
#define KEY_COMMAND(addr, button, fn)  \
    DECOMP_FUNC(addr) {                \
        decomp::fn(button);            \
        decomp::ReturnCdecl(ctx);      \
    }
KEY_COMMAND(002B4690, 0x00934128, IN_KeyUp)  // IN_ReloadUp
KEY_COMMAND(002B46A0, 0x00934128, IN_KeyDown)  // IN_ReloadDown
KEY_COMMAND(002B46B0, 0x00934110, IN_KeyUp)  // IN_Button934110Up
KEY_COMMAND(002B46C0, 0x00934110, IN_KeyDown)  // IN_Button934110Down
KEY_COMMAND(002B46D0, 0x009340e0, IN_KeyUp)  // IN_Button9340E0Up
KEY_COMMAND(002B46E0, 0x009340e0, IN_KeyDown)  // IN_Button9340E0Down
KEY_COMMAND(002B46F0, 0x009340b0, IN_KeyUp)  // IN_ActivateUp
KEY_COMMAND(002B4700, 0x009340b0, IN_KeyDown)  // IN_ActivateDown
KEY_COMMAND(002B4710, 0x00934098, IN_KeyUp)  // IN_MeleeUp
KEY_COMMAND(002B4720, 0x00934098, IN_KeyDown)  // IN_MeleeDown
KEY_COMMAND(002B4730, 0x00934080, IN_KeyUp)  // IN_Button934080Up
KEY_COMMAND(002B4740, 0x00934080, IN_KeyDown)  // IN_Button934080Down
KEY_COMMAND(002B4750, 0x00934050, IN_KeyUp)  // IN_Button934050Up
KEY_COMMAND(002B4760, 0x00934050, IN_KeyDown)  // IN_Button934050Down
KEY_COMMAND(002B4770, 0x00934038, IN_KeyUp)  // IN_Button934038Up
KEY_COMMAND(002B4780, 0x00934038, IN_KeyDown)  // IN_Button934038Down
KEY_COMMAND(002B4790, 0x00934020, IN_KeyUp)  // IN_Button0Up
KEY_COMMAND(002B47A0, 0x00934020, IN_KeyDown)  // IN_Button0Down
KEY_COMMAND(002B47B0, 0x00933fa8, IN_KeyUp)  // IN_StrafeUp
KEY_COMMAND(002B47C0, 0x00933fa8, IN_KeyDown)  // IN_StrafeDown
KEY_COMMAND(002B47D0, 0x00933fc0, IN_KeyUp)  // IN_SpeedUp
KEY_COMMAND(002B47E0, 0x00933fc0, IN_KeyDown)  // IN_SpeedDown
KEY_COMMAND(002B47F0, 0x00933f90, IN_KeyUp)  // IN_MoverightUp
KEY_COMMAND(002B4800, 0x00933f90, IN_KeyDown)  // IN_MoverightDown
KEY_COMMAND(002B4810, 0x00933f78, IN_KeyUp)  // IN_MoveleftUp
KEY_COMMAND(002B4820, 0x00933f78, IN_KeyDown)  // IN_MoveleftDown
KEY_COMMAND(002B4830, 0x00933f60, IN_KeyUp)  // IN_LookdownUp
KEY_COMMAND(002B4840, 0x00933f60, IN_KeyDown)  // IN_LookdownDown
KEY_COMMAND(002B4850, 0x00933f48, IN_KeyUp)  // IN_LookupUp
KEY_COMMAND(002B4860, 0x00933f48, IN_KeyDown)  // IN_LookupDown
KEY_COMMAND(002B4870, 0x00933f30, IN_KeyUp)  // IN_BackUp
KEY_COMMAND(002B4880, 0x00933f30, IN_KeyDown)  // IN_BackDown
KEY_COMMAND(002B4890, 0x00933f18, IN_KeyUp)  // IN_ForwardUp
KEY_COMMAND(002B48A0, 0x00933f18, IN_KeyDown)  // IN_ForwardDown
KEY_COMMAND(002B48B0, 0x00933f00, IN_KeyUp)  // IN_RightUp
KEY_COMMAND(002B48C0, 0x00933f00, IN_KeyDown)  // IN_RightDown
KEY_COMMAND(002B48D0, 0x00933ee8, IN_KeyUp)  // IN_LeftUp
KEY_COMMAND(002B48E0, 0x00933ee8, IN_KeyDown)  // IN_LeftDown

// IN_KeyDown and IN_KeyUp: the button in esi
DECOMP_FUNC(002ABFE0) {
    decomp::IN_KeyDown(ctx.esi);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002ABF50) {
    decomp::IN_KeyUp(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

#define CL_COMMAND(addr, ...)       \
    DECOMP_FUNC(addr) {             \
        decomp::__VA_ARGS__;        \
        decomp::ReturnCdecl(ctx);   \
    }
CL_COMMAND(002C7DE0, IN_UpDown())                               // +moveup
CL_COMMAND(002B48F0, IN_UpUp())                                 // -moveup
CL_COMMAND(002B45F0, IN_UpUp())                                 // -gostand
CL_COMMAND(002CD640, IN_StanceTempKey(0x00933FF0, true))        // +movedown
CL_COMMAND(002CD5F0, IN_StanceTempKey(0x00933FF0, false))       // -movedown
CL_COMMAND(002CD5A0, IN_StanceTempKey(0x00934170, true))        // +prone
CL_COMMAND(002CD550, IN_StanceTempKey(0x00934170, false))       // -prone
CL_COMMAND(002C7D90, CL_LowerStance())                          // lowerstance
CL_COMMAND(002C7D40, CL_RaiseStance())                          // raisestance
CL_COMMAND(002C7CF0, CL_ToggleStance(1, 0x0082E058))            // togglecrouch
CL_COMMAND(002C7CA0, CL_ToggleStance(2, 0x008351BC))            // toggleprone
CL_COMMAND(002C7C70, CL_GoStance(0x008351BC))                   // goprone
CL_COMMAND(002C7C40, CL_GoStance(0x0082E058))                   // gocrouch
CL_COMMAND(002C7BC0, IN_GoStandDown())                          // +gostand
CL_COMMAND(002AC060, IN_MLookUp())                              // -mlook
CL_COMMAND(002ABE80, IN_CenterView())                           // centerview

// +mlook: the mouse look on
DECOMP_FUNC(002AC0B0) {
    decomp::title_global<uint32_t>(0x009341B0) = 1;
    decomp::ReturnCdecl(ctx);
}
